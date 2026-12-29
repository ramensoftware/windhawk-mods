// ==WindhawkMod==
// @id              daniel-topbar
// @name            Windows 11 topbar + floating taskbar
// @description     Moves the system tray (clock, network, volume, icons) to a Fluent bar at the top of the primary monitor and makes the taskbar float and auto-hide
// @version         0.1.0
// @author          Daniel
// @github          https://github.com/dpnnl
// @include         explorer.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @license         MIT
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -ldwmapi -lshcore -lshell32 -lgdi32 -ladvapi32
// ==/WindhawkMod==

// Credits: getting the taskbar XamlRoot (CTaskBand -> TaskbarHost), the "proxy
// menu" technique for MenuFlyouts bound to another XamlRoot and the signatures
// of the tray coordinate functions were adapted from "Taskbar multi-tray",
// Copyright (c) EDM115, MIT license
// (https://github.com/ramensoftware/windhawk-mods), which in turn credits
// https://github.com/m417z/my-windhawk-mods.
//
// Menu placement: that Windows flyouts query the taskbar's screen edge was
// observed in "Taskbar on top for Windows 11" (m417z, GPL-3.0); repositioning
// the notification center by its visible region follows the idea of
// "Notification Center Follows Taskbar" (Asteski). No code was copied from
// these two mods.
//
// Bottom taskbar expansion: the ViewCoordinator entry points were observed in
// "Taskbar auto-hide fine tuning" (m417z, GPL-3.0). No code was copied.
//
// Bottom taskbar auto-hide: that taskbar.dll reads the state through
// TrayUI::GetAutoHideFlags was observed in "Taskbar auto-hide per monitor"
// (m417z, GPL-3.0) and "Hide Taskbar Only on Desktop" (Sahil Dashoni, GPL-3.0).
// Hooking the taskbar modules as they load follows the idea of "Taskbar Labels
// for Windows 11" (m417z, GPL-3.0). No code was copied.
//
// Floating taskbar: the taskbar background elements (BackgroundFill and
// BackgroundStroke) were observed in "Windows 11 Taskbar Styler" (m417z,
// GPL-3.0); no code was copied from it. Access to the taskbars of secondary
// monitors (CSecondaryTaskBand) follows "Taskbar multi-tray" (EDM115, MIT).
//
// Bottom taskbar height: the approach through
// TaskbarConfiguration::GetFrameSize, TrayUI::GetMinSize and _StuckTrayChange
// after WM_SETTINGCHANGE was observed in "Taskbar height and icon size"
// (m417z, GPL-3.0). No code was copied.
//
// MIT license notice for the code adapted from "Taskbar multi-tray":
//
// Copyright (c) EDM115
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

// ==WindhawkModReadme==
/*
# Windows 11 topbar + floating taskbar

Adds a bar at the top of the primary monitor (an AppBar, so it reserves screen
space) and moves the real XAML element of the system tray into it. Disabling the
mod puts the tray back where it was.

## Screenshots

**Floating taskbar and smaller top bar**

![Empty desktop with the smaller top bar and the floating taskbar](https://raw.githubusercontent.com/dpnnl/win11_topbar_floating_taskbar/main/screenshot_1.png)

**Maximized window: Mica top bar, taskbar hidden**

![Maximized window with the Mica top bar](https://raw.githubusercontent.com/dpnnl/win11_topbar_floating_taskbar/main/screenshot_2.png)

**Taskbar revealed over a maximized window**

![Floating taskbar revealed over a maximized window](https://raw.githubusercontent.com/dpnnl/win11_topbar_floating_taskbar/main/screenshot_3.png)

**No maximized window: transparent top bar**

![Empty desktop with a transparent top bar](https://raw.githubusercontent.com/dpnnl/win11_topbar_floating_taskbar/main/screenshot_4.png)

**Normal-size top bar**

![Top bar at the normal size, with the weather description and the date](https://raw.githubusercontent.com/dpnnl/win11_topbar_floating_taskbar/main/screenshot_5.png)

## How it differs from similar mods

The point of this mod is moving the real Windows system tray into a top bar, so
clock, network, volume and tray icons keep their native behavior and flyouts.
Top Bar for Windows and Mac OS 27 Finder Bar draw their own bar contents, and
Taskbar on top moves the whole taskbar. The floating bottom taskbar overlaps
with Floating Taskbar: here it is part of the same layout, where the taskbar
keeps only Start, search and apps while the tray lives at the top. Don't enable
both floating styles at the same time.

## Details

The Widgets (weather) button also shows at the left end of the top bar. The
original stays in the taskbar, only invisible; the top bar shows a live mirror of
it, and clicking it opens the Widgets panel as usual.

With no maximized window on the primary monitor, the top bar background is
transparent; when a window is maximized, the Mica material fades in. A top bar
that hides automatically always has the Mica background.

The notification center/calendar and Quick Settings of the primary monitor open
at the top, next to the bar.

Right-clicking an empty area of the top bar opens a menu with Task Manager and
Taskbar settings. The native menu of the primary monitor's bottom taskbar no
longer opens.

The bottom taskbar hides automatically, on all monitors. The Windows option is
not changed: it keeps your choice, which applies again when the mod is disabled.
The taskbar also gets a floating style: a background only as wide as its content,
rounded corners, a border on all four sides and a gap to the screen edge. This
also applies to secondary monitors, where it shows only Start, search and apps,
without clock, bell or weather. So that the spacing around the buttons is equal
on all four sides, the taskbar grows from 48 to 58 px (only with the normal
button size; restored when the mod is disabled).

The "Smaller top bar" setting reduces only the top bar from 48 to 32 px, and the
Widgets button then shows just the icon and temperature, without the description.

The "Automatically hide the top bar" setting makes the top bar stop reserving
screen space. It stays hidden, slides in when the mouse touches the top edge of
the primary monitor and stays while the mouse or a panel opened from it is there.

With "Show the taskbar on the empty desktop", a monitor without visible app
windows keeps its bottom taskbar shown. On the primary monitor, the top bar also
gets the Mica background and, if set to hide automatically, stays visible.

Panels opened from the top bar do not bring the bottom taskbar up; moving the
mouse to the bottom edge and the Windows key still work.

**Safety:** the mod starts along with Explorer. If Explorer closes unexpectedly
while the mod is being set up (until about 10 seconds after the top bar appears),
the mod does nothing from the next Explorer start on. This prevents a crash loop.
To try again, disable and enable the mod, or change one of its settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- smallTopBar: false
  $name: Smaller top bar
  $description: Makes the top bar 32 px tall, like the Windows 11 small taskbar buttons style. The bottom taskbar is not affected.
- autoHideTopBar: false
  $name: Automatically hide the top bar
  $description: The top bar reserves no screen space and only appears when the mouse touches the top edge of the primary monitor, or while a panel opened from it is open.
- showTaskbarOnDesktop: false
  $name: Show the taskbar on the empty desktop
  $description: On a monitor without visible app windows, the bottom taskbar stays shown. On the primary monitor, the top bar also gets its background and stays visible.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dwmapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <unknwn.h>

#include <winrt/base.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>

#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>

namespace wf = winrt::Windows::Foundation;
namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxa = winrt::Windows::UI::Xaml::Automation;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxcp = winrt::Windows::UI::Xaml::Controls::Primitives;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

////////////////////////////////////////////////////////////////////////////////
// Constants and state

constexpr WCHAR kBarClassName[] = L"Daniel.TopBar." WH_MOD_ID;
constexpr WCHAR kAppBarClassName[] = L"Daniel.AppBar." WH_MOD_ID;
constexpr WCHAR kTrayFrameClass[] = L"SystemTray.SystemTrayFrame";

// Bar window messages (taskbar thread).
constexpr UINT WM_BAR_SETUP = WM_APP + 1;
constexpr UINT WM_BAR_TEARDOWN = WM_APP + 2;
constexpr UINT WM_BAR_REPOSITION = WM_APP + 3;
constexpr UINT WM_BAR_FULLSCREEN = WM_APP + 4;
constexpr UINT WM_BAR_AUTOHIDE = WM_APP + 5;
constexpr UINT WM_BAR_WINDOWS = WM_APP + 6;

// AppBar window messages (its own thread).
constexpr UINT WM_APPBAR_CALLBACK = WM_APP + 1;
constexpr UINT WM_APPBAR_REPOSITION = WM_APP + 2;

constexpr UINT_PTR kTimerMoveTray = 1;
constexpr UINT_PTR kTimerVerify = 2;
constexpr UINT_PTR kTimerWidgets = 3;
constexpr UINT_PTR kTimerMaterial = 4;
constexpr UINT_PTR kTimerDock = 5;
constexpr UINT_PTR kTimerWindows = 6;
constexpr UINT_PTR kTimerTopBar = 7;
constexpr UINT_PTR kTimerPanel = 8;
constexpr UINT_PTR kTimerSetup = 9;
constexpr UINT_PTR kTimerSettled = 10;
// At sign-in the taskbar window exists long before its content, and right after
// a reload the tray that was just given back may not be laid out yet. So the
// first phase waits for them, for up to two minutes. Errors get fewer attempts.
constexpr UINT kSetupRetryMs = 500;
constexpr int kSetupMaxAttempts = 240;
constexpr int kSetupMaxErrors = 20;
// The next phases also wait for layout.
constexpr int kStepMaxAttempts = 10;
// How long the bar must run before the setup counts as survived. Covers the
// first changes to the bottom taskbar, which come after the tray is verified.
constexpr UINT kSetupSettleMs = 10 * 1000;
// Only while the taskbar window does not exist yet.
constexpr DWORD kTaskbarWaitMs = 500;
// The background follows the animation Windows runs on the icons (see
// AnimateDockEnds). These apply only when no icon moves along with its ends.
constexpr ULONGLONG kDockGlideMs = 250;
constexpr ULONGLONG kDockShrinkHoldMs = 350;
// After a change, how long the mouse region also covers where the background
// was.
constexpr ULONGLONG kDockSettleMs = 1000;
// A panel may still be settling when its events arrive: look at it again.
constexpr UINT kPanelCheckMs = 100;
constexpr int kPanelChecks = 15;
// While the mouse or a menu keeps the auto-hidden bar shown.
constexpr UINT kTopBarWatchMs = 250;
// Rows left of the hidden bar, at the screen edge, to receive the mouse.
constexpr int kTopBarStripPx = 2;
constexpr ULONGLONG kTopBarHideDelayMs = 350;
constexpr int kTopBarShowMs = 250;
constexpr int kTopBarHideMs = 200;
// TaskbarExpandCollapseReason: pointer-over state changed.
constexpr int kReasonPointerOverChanged = 7;
// Window events are gathered for this long before the windows are looked at.
constexpr UINT kWindowSyncDelayMs = 200;
constexpr int kBackdropFadeMs = 250;
constexpr UINT kDockSyncMs = 1000;
constexpr int kDockMaxFailures = 3;
constexpr int kDockMaxAttempts = 15;
// Floating taskbar, in DIPs. The gaps must be equal so the content is not
// shifted vertically. When auto-hidden, only the window's last rows stay on
// screen, and without content there the screen edge does not detect the mouse.
constexpr double kDockTopGap = 3;
constexpr double kDockBottomGap = 3;
constexpr double kDockPadding = 4;
// Button highlight and the native inset between it and the item's side edge.
constexpr double kDockHighlight = 40;
constexpr double kDockItemInset = 2;
// Height that gives the highlight the same spacing above and below as on the
// sides.
constexpr double kNativeTaskbarHeight = 48;
constexpr double kDockTaskbarHeight =
    kDockTopGap + kDockBottomGap + kDockHighlight +
    2 * (kDockPadding + kDockItemInset);
constexpr int kDockMaxResizeAttempts = 4;
constexpr double kDockRadius = 8;
constexpr UINT kMoveTrayDelayMs = 500;
constexpr UINT kVerifyDelayMs = 1500;
constexpr UINT kWidgetsSyncMs = 1000;
constexpr int kWidgetsMaxFailures = 3;
constexpr int kWidgetsMaxUnusableTicks = 3;
constexpr UINT kMaterialDelayMs = 500;

// Where the SystemTrayFrame was, to put it back in the same place.
struct TraySlot {
    wuxc::Panel panel{nullptr};
    uint32_t index = 0;
    wuxc::ContentControl contentControl{nullptr};

    explicit operator bool() const { return panel || contentControl; }
};

struct SavedValue {
    wux::DependencyObject object{nullptr};
    wux::DependencyProperty property{nullptr};
    wf::IInspectable value{nullptr};
};

struct WidgetsMirror {
    // Original, in the taskbar. Null while there is no button to mirror.
    wux::FrameworkElement button{nullptr};
    wux::FrameworkElement panel{nullptr};
    wf::IInspectable savedHitTest{nullptr};

    // Ours, in the top bar.
    wuxc::Grid host{nullptr};
    wuc::CompositionVisualSurface surface{nullptr};
    wuc::SpriteVisual sprite{nullptr};
    wux::UIElement::PointerEntered_revoker entered;
    wux::UIElement::PointerExited_revoker exited;
    wux::UIElement::PointerPressed_revoker pressed;
    wux::UIElement::PointerReleased_revoker released;
    wux::UIElement::PointerCanceled_revoker canceled;
    wux::UIElement::Tapped_revoker tapped;

    std::vector<SavedValue> trimmed;
    wux::FrameworkElement::LayoutUpdated_revoker layout;
    // Position of the original in the bottom taskbar, when last seen.
    float buttonX = 0;
    // Vertical middle of icon and temperature within the button; 0 if unknown.
    float contentCenter = 0;
    // Left edge of the icon as drawn, within the button; 0 if unknown.
    float contentLeft = 0;
    // Right edge of the highlight, tight to the content; 0 uses the whole
    // button.
    float contentRight = 0;

    int failures = 0;
    // Consecutive ticks without a usable original while the taskbar is
    // expanded.
    int unusableTicks = 0;
};

struct DockShift {
    wux::UIElement element{nullptr};
    wuxm::TranslateTransform transform{nullptr};
};

// A button on the floating background, in BackgroundFill coordinates.
struct DockItem {
    wux::FrameworkElement element{nullptr};
    float x = 0;
    float width = 0;
};

// The visible part of the background: a rounded clip and its border, both moved
// by the compositor.
struct DockShape {
    wuc::CompositionClip clip{nullptr};
    wuc::ShapeVisual border{nullptr};
    wuc::CompositionColorBrush brush{nullptr};
    // Scalars "left", "right", "height" and the fallback timer "t".
    wuc::CompositionPropertySet ends{nullptr};
    std::vector<DockItem> items;
    // Position of the repeater's parent, and width reserved for Widgets.
    float origin = 0;
    float widgetsWidth = 0;
    // Final ends, and the span covered while getting there.
    float left = 0;
    float right = 0;
    float heldLeft = 0;
    float heldRight = 0;
    ULONGLONG changed = 0;
};

struct Dock {
    HWND window = nullptr;
    bool primary = false;
    wux::FrameworkElement content{nullptr};
    wux::FrameworkElement frame{nullptr};
    wux::FrameworkElement root{nullptr};
    wux::FrameworkElement repeater{nullptr};
    wux::Shapes::Rectangle fill{nullptr};
    wux::Shapes::Shape stroke{nullptr};
    // Secondary monitors only (the primary one's tray is at the top).
    wux::FrameworkElement tray{nullptr};
    std::vector<wux::FrameworkElement> hidden;
    std::vector<SavedValue> saved;
    std::vector<DockShift> shifts;
    // Background tied to the icons' slide, and the native clips that were
    // removed.
    wuc::Visual slide{nullptr};
    std::vector<std::pair<wuc::Visual, wuc::CompositionClip>> clips;
    wux::FrameworkElement::LayoutUpdated_revoker layout;
    bool tall = false;
    int failures = 0;
    // Horizontal span, in window pixels, that the window region is limited to.
    int regionLeft = 0;
    int regionRight = 0;
    DockShape shape;
    // Explorer's own region, to clip and later to give back.
    bool hasNativeRegion = false;
    RECT nativeRegion{};
};

// Only accessed on the taskbar thread. A raw pointer so that no global
// destructor runs on DLL unload or at process exit.
struct BarState {
    wux::FrameworkElement taskbarFrame{nullptr};
    wux::FrameworkElement tray{nullptr};
    TraySlot slot;
    bool trayMoved = false;
    // Small bar only: the height Windows gave the tray, to restore it.
    double nativeTrayHeight = 0;
    int64_t trayHeightToken = 0;

    wuxh::DesktopWindowXamlSource source{nullptr};
    HWND islandWnd = nullptr;
    wuxc::Grid root{nullptr};
    wuxc::Grid material{nullptr};
    wuxc::Border background{nullptr};
    wuxc::Grid trayHost{nullptr};
    winrt::event_token themeToken{};
    // Visible backdrop: -1 undecided, 0 transparent, 1 with material.
    int backdropShown = -1;

    wuxc::MenuFlyout proxyMenu{nullptr};
    wuxc::MenuFlyout proxyMenuOwner{nullptr};

    WidgetsMirror widgets;

    wuxc::MenuFlyout barMenu{nullptr};
    wux::UIElement::RightTapped_revoker rightTapped;

    std::vector<std::unique_ptr<Dock>> docks;
    // Failures per window, to give up on an unsupported taskbar.
    std::vector<std::pair<HWND, int>> dockAttempts;
    // Ticks in which the window did not follow the new height.
    int resizeAttempts = 0;
    bool resizeFailed = false;

    // A fullscreen app is on the primary monitor.
    bool fullscreen = false;
    // Auto-hidden top bar.
    ULONGLONG topBarWantedTick = 0;
    ULONGLONG topBarHiddenTick = 0;
    bool topBarClipped = false;
    // No app window on the primary monitor.
    bool emptyDesktop = false;
    // Taskbars kept expanded because their monitor has no app window, and the
    // ViewCoordinator seen for each taskbar.
    std::vector<HWND> desktopTaskbars;
    std::vector<std::pair<HWND, void*>> coordinators;
};

BarState* g_state = nullptr;

std::atomic<HWND> g_taskbarWnd{nullptr};
std::atomic<HWND> g_barWnd{nullptr};
std::atomic<HWND> g_appBarWnd{nullptr};
std::atomic<bool> g_unloading{false};
// In ShellHost.exe the mod only changes the edge Quick Settings opens from.
bool g_isShellHost = false;
// The tray is in our bar: the coordinate fixes apply.
std::atomic<bool> g_trayOnTop{false};
std::atomic<int> g_barHeightDip{48};
// Tray height with small buttons, the same SystemTray.dll uses.
constexpr int kSmallBarHeightDip = 32;
// Widgets button hover highlight that fits in the small bar.
constexpr double kSmallHighlightDip = 28;
// The weather icon is 24 px; in the small bar it is drawn at 20.
constexpr double kSmallWidgetsIconScale = 20.0 / 24;
// Weather icon distance from the left edge, matching the bell's on the right.
constexpr float kSmallWidgetsEdgeMargin = 16;
bool g_smallTopBar = false;
bool g_autoHideTopBar = false;
bool g_showTaskbarOnDesktop = false;
std::atomic<bool> g_topBarHidden{false};
// The tray does not hide along with the bottom taskbar. Without this, the
// taskbar is not auto-hidden.
std::atomic<bool> g_trayStaysVisible{false};
// Internal SystemTrayFrame object whose collapse animations are stopped.
void* g_trayFrameImpl = nullptr;
std::atomic<bool> g_autoHideActive{false};
// Last expand decision for the primary bottom taskbar: -1 unknown, 0 or 1.
std::atomic<int> g_taskbarExpanded{-1};

HANDLE g_teardownDoneEvent = nullptr;
HANDLE g_appBarStopEvent = nullptr;
std::atomic<HANDLE> g_appBarThread{nullptr};
// Set once the SystemTray.dll hooks, without which nothing may be moved, are
// active.
HANDLE g_systemTrayReadyEvent = nullptr;
HANDLE g_unloadEvent = nullptr;
HANDLE g_startThread = nullptr;

HINSTANCE ThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&g_state), &module);
    return module;
}

////////////////////////////////////////////////////////////////////////////////
// Symbols

void* CTaskBand_ITaskListWndSite_vftable;

void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

CTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

// WinRT "const&" parameters arrive as a pointer to the ABI pointer.
using FlyoutBase5_ShowAt_t = void(WINAPI*)(void* const* pThis,
                                           void* const* target,
                                           void* const* options);
FlyoutBase5_ShowAt_t FlyoutBase5_ShowAt_Original;

using FlyoutBase_ShowAttachedFlyout_t = void(WINAPI*)(void* const* element);
FlyoutBase_ShowAttachedFlyout_t FlyoutBase_ShowAttachedFlyout_Original;

using GetInvocationPointRelativeToScreen_t =
    wf::Point*(WINAPI*)(void* pThis, wf::Point* result, const wf::Point* point);
GetInvocationPointRelativeToScreen_t
    GetInvocationPointRelativeToScreen_Original;

using GetIconBoundsRelativeToScreen_t =
    wf::Rect*(WINAPI*)(void* pThis, wf::Rect* result, const wf::Rect* rect);
GetIconBoundsRelativeToScreen_t GetIconBoundsRelativeToScreen_Original;

using GetScreenRectFromXamlElement_t = RECT(WINAPI*)(void** element, HWND hWnd);
GetScreenRectFromXamlElement_t GetScreenRectFromXamlElement_Original;

using ScreenRectForElement_t = RECT*(WINAPI*)(void* pThis,
                                              RECT* result,
                                              void* const* element,
                                              HWND hWnd);
ScreenRectForElement_t ScreenRectForElement_Original;

using ElementPointToScreenPoint_t = POINT*(WINAPI*)(void* pThis,
                                                    POINT* result,
                                                    void* notifyIconView,
                                                    HWND hWnd,
                                                    void* const* args);
ElementPointToScreenPoint_t ElementPointToScreenPoint_Original;

using ShowAndPositionOverflow_t = void(WINAPI*)(void* pThis, POINT point);
ShowAndPositionOverflow_t ShowAndPositionOverflow_Original;

// float3 (x, y, z) returned through a hidden pointer.
using GetHiddenOffset_t = float*(WINAPI*)(void* pThis, float* result);
GetHiddenOffset_t GetHiddenOffset_Original;

void* SystemTrayFrame_vftable;

using InitializeExpandCollapseAnimation_t = void(WINAPI*)(void* pThis);
InitializeExpandCollapseAnimation_t InitializeExpandCollapseAnimation_Original;

////////////////////////////////////////////////////////////////////////////////
// Coordinate fixes
//
// SystemTray.dll always converts island coordinates to screen coordinates using
// the taskbar window. Both bars share the X origin and scale (same monitor), so
// it is enough to move whatever landed inside the taskbar to the top bar. The
// hidden icons popup is unaffected, as it lies outside the taskbar rectangle.

bool GetTrayShift(double x, double y, LONG* dx, LONG* dy) {
    if (!g_trayOnTop) {
        return false;
    }

    RECT taskbar{}, bar{};
    if (!GetWindowRect(g_taskbarWnd, &taskbar) ||
        !GetWindowRect(g_barWnd, &bar)) {
        return false;
    }

    if (x < taskbar.left - 1 || x > taskbar.right + 1 || y < taskbar.top - 1 ||
        y > taskbar.bottom + 1) {
        return false;
    }

    *dx = bar.left - taskbar.left;
    *dy = bar.top - taskbar.top;
    return true;
}

void ShiftRect(RECT* rect) {
    LONG dx, dy;
    if (!IsRectEmpty(rect) && GetTrayShift(rect->left, rect->top, &dx, &dy)) {
        OffsetRect(rect, dx, dy);
    }
}

wf::Point* WINAPI
GetInvocationPointRelativeToScreen_Hook(void* pThis,
                                        wf::Point* result,
                                        const wf::Point* point) {
    wf::Point* ret =
        GetInvocationPointRelativeToScreen_Original(pThis, result, point);
    LONG dx, dy;
    if (ret && GetTrayShift(ret->X, ret->Y, &dx, &dy)) {
        ret->X += dx;
        ret->Y += dy;
    }
    return ret;
}

wf::Rect* WINAPI GetIconBoundsRelativeToScreen_Hook(void* pThis,
                                                    wf::Rect* result,
                                                    const wf::Rect* rect) {
    wf::Rect* ret = GetIconBoundsRelativeToScreen_Original(pThis, result, rect);
    LONG dx, dy;
    if (ret && GetTrayShift(ret->X, ret->Y, &dx, &dy)) {
        ret->X += dx;
        ret->Y += dy;
    }
    return ret;
}

RECT WINAPI GetScreenRectFromXamlElement_Hook(void** element, HWND hWnd) {
    RECT rect = GetScreenRectFromXamlElement_Original(element, hWnd);
    ShiftRect(&rect);
    return rect;
}

RECT* WINAPI ScreenRectForElement_Hook(void* pThis,
                                       RECT* result,
                                       void* const* element,
                                       HWND hWnd) {
    RECT* ret = ScreenRectForElement_Original(pThis, result, element, hWnd);
    if (ret) {
        ShiftRect(ret);
    }
    return ret;
}

POINT* WINAPI ElementPointToScreenPoint_Hook(void* pThis,
                                             POINT* result,
                                             void* notifyIconView,
                                             HWND hWnd,
                                             void* const* args) {
    POINT* ret = ElementPointToScreenPoint_Original(pThis, result,
                                                    notifyIconView, hWnd, args);
    LONG dx, dy;
    if (ret && GetTrayShift(ret->x, ret->y, &dx, &dy)) {
        ret->x += dx;
        ret->y += dy;
    }
    return ret;
}

// The hidden icons popup opens above the taskbar. Move it below the top bar,
// keeping its horizontal position.
void WINAPI ShowAndPositionOverflow_Hook(void* pThis, POINT point) {
    ShowAndPositionOverflow_Original(pThis, point);

    if (!g_trayOnTop) {
        return;
    }

    HWND overflowWnd = nullptr;
    while ((overflowWnd = FindWindowExW(
                nullptr, overflowWnd, L"TopLevelWindowForOverflowXamlIsland",
                nullptr)) != nullptr) {
        if (GetWindowThreadProcessId(overflowWnd, nullptr) ==
            GetCurrentThreadId()) {
            break;
        }
    }

    RECT overflow{}, bar{};
    if (!overflowWnd || !GetWindowRect(overflowWnd, &overflow) ||
        !GetWindowRect(g_barWnd, &bar)) {
        return;
    }

    LONG width = overflow.right - overflow.left;
    LONG x = std::max(bar.left, std::min(overflow.left, bar.right - width));
    LONG y = bar.bottom + MulDiv(4, GetDpiForWindow(g_barWnd), 96);
    SetWindowPos(overflowWnd, nullptr, x, y, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

// Start/end offset of the popup animation: natively it comes from below
// (+height). Negated, it slides down from the top bar.
float* WINAPI GetHiddenOffset_Hook(void* pThis, float* result) {
    float* ret = GetHiddenOffset_Original(pThis, result);
    if (g_trayOnTop && ret && ret[1] > 0) {
        ret[1] = -ret[1];
    }
    return ret;
}

////////////////////////////////////////////////////////////////////////////////
// Tray context menus (network, volume, battery, clock)
//
// A FlyoutBase is bound forever to the XamlRoot it was first opened in; opening
// it over an element of another XamlRoot returns an error, which is fatal in
// Explorer. So the original menu is NEVER opened in our island: its items are
// lent to a MenuFlyout of our own, created on each opening. The menus thus stay
// valid when the tray returns to the taskbar and the mod unloads.

void ReturnProxyMenuItems() noexcept {
    if (!g_state || !g_state->proxyMenu) {
        return;
    }

    auto proxy = std::exchange(g_state->proxyMenu, nullptr);
    auto owner = std::exchange(g_state->proxyMenuOwner, nullptr);

    try {
        proxy.Hide();
    } catch (...) {
    }

    try {
        std::vector<wuxc::MenuFlyoutItemBase> items;
        for (auto const& item : proxy.Items()) {
            items.push_back(item);
        }
        proxy.Items().Clear();

        // If Explorer already recreated the menu items, do not duplicate them.
        if (owner && owner.Items().Size() == 0) {
            for (auto const& item : items) {
                owner.Items().Append(item);
            }
        }
    } catch (...) {
    }
}

bool IsInsideBar(wux::DependencyObject element) {
    if (!g_state || !g_state->trayMoved || !element) {
        return false;
    }
    for (int i = 0; element && i < 64; i++) {
        if (element == g_state->root) {
            return true;
        }
        element = wuxm::VisualTreeHelper::GetParent(element);
    }
    return false;
}

// Returns true if the native opening must be suppressed.
bool HandleFlyoutShow(void* flyoutAbi, void* targetAbi) noexcept {
    HWND barWnd = g_barWnd;
    if (!g_trayOnTop || !targetAbi || !barWnd ||
        GetWindowThreadProcessId(barWnd, nullptr) != GetCurrentThreadId()) {
        return false;
    }

    bool insideBar = false;
    try {
        wf::IInspectable targetObj{nullptr};
        winrt::copy_from_abi(targetObj, targetAbi);
        auto target = targetObj.try_as<wux::FrameworkElement>();
        if (!target || !IsInsideBar(target)) {
            return false;
        }
        insideBar = true;

        wuxcp::FlyoutBase flyout{nullptr};
        if (flyoutAbi) {
            wf::IInspectable flyoutObj{nullptr};
            winrt::copy_from_abi(flyoutObj, flyoutAbi);
            flyout = flyoutObj.try_as<wuxcp::FlyoutBase>();
        } else {
            flyout = wuxcp::FlyoutBase::GetAttachedFlyout(target);
        }

        ReturnProxyMenuItems();

        auto menu =
            flyout ? flyout.try_as<wuxc::MenuFlyout>() : wuxc::MenuFlyout{nullptr};
        if (!menu) {
            return true;
        }

        std::vector<wuxc::MenuFlyoutItemBase> items;
        for (auto const& item : menu.Items()) {
            items.push_back(item);
        }
        if (items.empty()) {
            return true;
        }

        wuxc::MenuFlyout proxy;
        proxy.XamlRoot(target.XamlRoot());
        // The island is only as tall as the bar; the menu needs its own window.
        proxy.ShouldConstrainToRootBounds(false);
        if (auto style = menu.MenuFlyoutPresenterStyle()) {
            proxy.MenuFlyoutPresenterStyle(style);
        }

        // Record the loan before moving, so that a failure halfway through is
        // undone by ReturnProxyMenuItems.
        g_state->proxyMenu = proxy;
        g_state->proxyMenuOwner = menu;

        menu.Items().Clear();
        for (auto const& item : items) {
            proxy.Items().Append(item);
        }

        wuxcp::FlyoutShowOptions options;
        options.Placement(wuxcp::FlyoutPlacementMode::Bottom);
        proxy.ShowAt(target, options);
        return true;
    } catch (...) {
    }

    if (insideBar) {
        ReturnProxyMenuItems();
    }
    return insideBar;
}

void WINAPI FlyoutBase5_ShowAt_Hook(void* const* pThis,
                                    void* const* target,
                                    void* const* options) {
    if (pThis && *pThis && target && HandleFlyoutShow(*pThis, *target)) {
        return;
    }
    FlyoutBase5_ShowAt_Original(pThis, target, options);
}

void WINAPI FlyoutBase_ShowAttachedFlyout_Hook(void* const* element) {
    if (element && HandleFlyoutShow(nullptr, *element)) {
        return;
    }
    FlyoutBase_ShowAttachedFlyout_Original(element);
}

////////////////////////////////////////////////////////////////////////////////
// Taskbar XAML tree

wux::XamlRoot GetTaskbarXamlRoot(HWND taskbarWnd) {
    WCHAR windowClass[32]{};
    GetClassNameW(taskbarWnd, windowClass, ARRAYSIZE(windowClass));
    bool secondary = !wcscmp(windowClass, L"Shell_SecondaryTrayWnd");
    void* vftable = secondary ? CSecondaryTaskBand_ITaskListWndSite_vftable
                              : CTaskBand_ITaskListWndSite_vftable;
    auto getTaskbarHost = secondary
                              ? CSecondaryTaskBand_GetTaskbarHost_Original
                              : CTaskBand_GetTaskbarHost_Original;
    if (!vftable || !getTaskbarHost) {
        Wh_Log(L"Missing taskbar symbols");
        return nullptr;
    }

    HWND taskSwWnd =
        secondary
            ? FindWindowExW(taskbarWnd, nullptr, L"WorkerW", nullptr)
            : reinterpret_cast<HWND>(GetPropW(taskbarWnd, L"TaskbandHWND"));
    if (!taskSwWnd) {
        Wh_Log(L"Task switch window not found");
        return nullptr;
    }

    // Check the prologue before trusting the element offset.
#if defined(_M_X64)
    // 48:83EC 28 | sub rsp,28
    // 48:83C1 10 | add rcx,10
    const BYTE* b = static_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
    if (!(b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
          b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F)) {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        return nullptr;
    }
    size_t elementOffset = b[7];
#elif defined(_M_ARM64)
    // D503237F | pacibsp
    // ...
    // F8410C08 | ldr x8,[x0,#0x10]!
    const DWORD* code =
        static_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
    size_t elementOffset = 0;
    if (code[0] == 0xD503237F) {
        for (int i = 1; i <= 4; i++) {
            // ldr x8,[x0,#imm]! with a positive immediate.
            if ((code[i] & 0xFFF00FFF) == 0xF8400C08) {
                elementOffset = (code[i] >> 12) & 0xFF;
                break;
            }
        }
    }
    if (!elementOffset) {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        return nullptr;
    }
#else
#error "Unsupported architecture"
#endif

    void** site = reinterpret_cast<void**>(GetWindowLongPtrW(taskSwWnd, 0));
    if (!site) {
        Wh_Log(L"Task band not found");
        return nullptr;
    }
    for (int i = 0; *site != vftable; i++) {
        if (i == 20) {
            Wh_Log(L"ITaskListWndSite vftable not found");
            return nullptr;
        }
        site++;
    }

    void* taskbarHost[2]{};  // std::shared_ptr<TaskbarHost>
    getTaskbarHost(site, taskbarHost);
    if (!taskbarHost[0]) {
        Wh_Log(L"TaskbarHost not available");
        return nullptr;
    }

    wux::XamlRoot result{nullptr};
    try {
        auto* unknown = *reinterpret_cast<IUnknown**>(
            static_cast<BYTE*>(taskbarHost[0]) + elementOffset);
        wux::FrameworkElement element{nullptr};
        if (unknown) {
            unknown->QueryInterface(winrt::guid_of<wux::FrameworkElement>(),
                                    winrt::put_abi(element));
        }
        if (element) {
            result = element.XamlRoot();
        }
    } catch (...) {
    }
    if (!result) {
        Wh_Log(L"Taskbar XamlRoot not found");
    }

    if (taskbarHost[1]) {
        std__Ref_count_base__Decref_Original(taskbarHost[1]);
    }
    return result;
}

template <typename Predicate>
wux::FrameworkElement FindDescendant(wux::DependencyObject const& parent,
                                     Predicate const& predicate,
                                     int maxDepth) {
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        if (!child) {
            continue;
        }
        if (auto element = child.try_as<wux::FrameworkElement>();
            element && predicate(element)) {
            return element;
        }
        if (maxDepth > 0) {
            if (auto found = FindDescendant(child, predicate, maxDepth - 1)) {
                return found;
            }
        }
    }
    return nullptr;
}

wux::FrameworkElement FindDescendantByClass(wux::DependencyObject const& parent,
                                            std::wstring_view className,
                                            int maxDepth = 12) {
    return FindDescendant(
        parent,
        [&](wux::FrameworkElement const& element) {
            return winrt::get_class_name(element) == className;
        },
        maxDepth);
}

// Rotate the hidden icons chevron to point down, or restore it. Approach from
// the "Taskbar on top" mod (m417z, ramensoftware/windhawk-mods).
void SetChevronFlipped(wux::FrameworkElement const& tray, bool flipped) noexcept {
    try {
        auto chevron =
            FindDescendantByClass(tray, L"SystemTray.ChevronIconView");
        if (!chevron) {
            return;
        }
        auto glyph = FindDescendant(
            chevron,
            [](wux::FrameworkElement const& element) {
                return element.Name() == L"Base";
            },
            8);
        if (!glyph) {
            return;
        }

        if (!flipped) {
            glyph.ClearValue(wux::UIElement::RenderTransformProperty());
            glyph.ClearValue(wux::UIElement::RenderTransformOriginProperty());
            return;
        }

        auto current = glyph.RenderTransform().try_as<wuxm::RotateTransform>();
        if (current && current.Angle() == 180) {
            return;
        }
        wuxm::RotateTransform transform;
        transform.Angle(180);
        glyph.RenderTransformOrigin({0.5f, 0.5f});
        glyph.RenderTransform(transform);
    } catch (...) {
    }
}

// When the taskbar collapses, two expression animations on the
// SystemTrayFrame's Visual, tied to the taskbar's progress, set its opacity to
// 0 and push it down. They would follow the tray to the top bar, so they are
// stopped while it is there. InitializeExpandCollapseAnimation recreates them.
void WINAPI InitializeExpandCollapseAnimation_Hook(void* pThis) {
    if (g_trayFrameImpl && pThis == g_trayFrameImpl) {
        return;
    }
    InitializeExpandCollapseAnimation_Original(pThis);
}

// A failure here does not affect the tray: the bottom taskbar is just not
// hidden.
void StopTrayCollapse(wux::FrameworkElement const& tray) noexcept {
    try {
        if (!SystemTrayFrame_vftable ||
            !InitializeExpandCollapseAnimation_Original) {
            return;
        }
        // The identity interface is at +0x18 in the object (vtable, inner XAML
        // object, counter). The vtable confirms the layout.
        auto identity = tray.as<wf::IUnknown>();
        void** impl = static_cast<void**>(winrt::get_abi(identity)) - 3;
        if (*impl != SystemTrayFrame_vftable) {
            return;
        }

        auto visual = wuxh::ElementCompositionPreview::GetElementVisual(tray);
        g_trayFrameImpl = impl;
        visual.StopAnimation(L"Opacity");
        visual.StopAnimation(L"TransformMatrix");
        visual.Opacity(1);
        visual.TransformMatrix(wf::Numerics::float4x4::identity());
        g_trayStaysVisible = true;
    } catch (...) {
    }
}

void ResumeTrayCollapse() noexcept {
    g_trayStaysVisible = false;
    if (void* impl = std::exchange(g_trayFrameImpl, nullptr)) {
        InitializeExpandCollapseAnimation_Original(impl);
    }
}

TraySlot FindTraySlot(wux::FrameworkElement const& tray) {
    TraySlot slot;
    wux::DependencyObject current = tray;

    for (int level = 0; level < 4; level++) {
        auto parent = wuxm::VisualTreeHelper::GetParent(current);
        if (!parent) {
            break;
        }

        std::wstring className{winrt::get_class_name(parent)};

        if (level == 0 && className.find(L"ItemsRepeater") == className.npos) {
            if (auto panel = parent.try_as<wuxc::Panel>()) {
                uint32_t index;
                if (panel.Children().IndexOf(tray, index)) {
                    slot.panel = panel;
                    slot.index = index;
                    return slot;
                }
            }
        }

        // Taskbar.TaskbarExtensionElement > ContentPresenter > SystemTrayFrame
        if (auto control = parent.try_as<wuxc::ContentControl>()) {
            if (control.Content() == tray) {
                slot.contentControl = control;
            }
            return slot;
        }

        current = parent;
    }

    return slot;
}

void DetachFromSlot(BarState& state) {
    if (state.slot.panel) {
        auto children = state.slot.panel.Children();
        // The index may have changed since validation.
        uint32_t index;
        if (!children.IndexOf(state.tray, index)) {
            throw winrt::hresult_error(E_UNEXPECTED);
        }
        state.slot.index = index;
        children.RemoveAt(index);
    } else {
        state.slot.contentControl.Content(nullptr);
    }
}

void AttachToSlot(BarState& state) {
    if (state.slot.panel) {
        auto children = state.slot.panel.Children();
        uint32_t index;
        if (!children.IndexOf(state.tray, index)) {
            children.InsertAt(std::min(state.slot.index, children.Size()),
                              state.tray);
        }
    } else if (state.slot.contentControl.Content() != state.tray) {
        state.slot.contentControl.Content(state.tray);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Bottom taskbar and flyouts
//
// With auto-hide on, Windows expands the bottom taskbar while a system panel is
// open. For panels opened from the top bar this is suppressed in two places:
// the "tray flyout" notification (taskbar.dll) and the ViewCoordinator's expand
// decision (Taskbar.View.dll). Only the primary taskbar is affected, and never
// while the mouse is over it.

bool IsNotificationCenterWindow(HWND hWnd);
void AdjustNotificationCenter(HWND hWnd, HRGN region);

// Taskbar thread only.
void* g_viewCoordinator = nullptr;
HWINEVENTHOOK g_foregroundHook = nullptr;
int g_blockedTrayFlyouts = 0;

using ViewCoordinator_ShouldTaskbarBeExpanded_t = bool(WINAPI*)(void* pThis,
                                                                HWND hWnd,
                                                                bool expanded);
ViewCoordinator_ShouldTaskbarBeExpanded_t
    ViewCoordinator_ShouldTaskbarBeExpanded_Original;

using ViewCoordinator_UpdateIsExpanded_t = void(WINAPI*)(void* pThis,
                                                         HWND hWnd,
                                                         int reason);
ViewCoordinator_UpdateIsExpanded_t ViewCoordinator_UpdateIsExpanded_Original;

using TrayUI_HandleTrayFlyoutVisibilityChange_t = void(WINAPI*)(void* pThis,
                                                                bool visible);
TrayUI_HandleTrayFlyoutVisibilityChange_t
    TrayUI_HandleTrayFlyoutVisibilityChange_Original;

bool IsCursorOverWindow(HWND hWnd) {
    POINT point;
    RECT rect;
    return hWnd && GetCursorPos(&point) && GetWindowRect(hWnd, &rect) &&
           PtInRect(&rect, point);
}

// Over the primary bottom taskbar, or at the edge that reveals it (when
// collapsed, the window may be entirely off screen).
bool IsCursorAtBottomTaskbar() {
    if (IsCursorOverWindow(g_taskbarWnd)) {
        return true;
    }
    POINT point;
    MONITORINFO info{.cbSize = sizeof(info)};
    return GetCursorPos(&point) &&
           GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY),
                           &info) &&
           point.x >= info.rcMonitor.left && point.x < info.rcMonitor.right &&
           point.y >= info.rcMonitor.bottom - 2 &&
           point.y < info.rcMonitor.bottom;
}

std::wstring GetWindowProcessName(HWND hWnd) {
    DWORD processId = 0;
    if (!hWnd || !GetWindowThreadProcessId(hWnd, &processId)) {
        return {};
    }
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return {};
    }
    WCHAR path[MAX_PATH];
    DWORD length = ARRAYSIZE(path);
    BOOL queried = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    PCWSTR name = queried ? wcsrchr(path, L'\\') : nullptr;
    return name ? name + 1 : L"";
}

// Did what is happening now come from the top bar? When in doubt, no: the
// bottom taskbar keeps the Windows behavior.
bool IsTopFlyoutContext() {
    HWND foreground = GetForegroundWindow();
    WCHAR className[64]{};
    if (foreground) {
        GetClassNameW(foreground, className, ARRAYSIZE(className));
    }
    std::wstring process = GetWindowProcessName(foreground);
    PCWSTR name = process.c_str();

    bool result = false;
    if (!_wcsicmp(name, L"StartMenuExperienceHost.exe") ||
        !_wcsicmp(name, L"SearchHost.exe")) {
        result = false;
    } else if ((foreground && foreground == g_barWnd) ||
               !wcscmp(className, L"TopLevelWindowForOverflowXamlIsland") ||
               !_wcsicmp(name, L"ShellHost.exe") ||
               !_wcsicmp(name, L"Widgets.exe") ||
               !_wcsicmp(name, L"WidgetBoard.exe") ||
               (foreground && IsNotificationCenterWindow(foreground))) {
        result = true;
    } else {
        // Menu just opened with the mouse on the top bar.
        result = !g_topBarHidden && IsCursorOverWindow(g_barWnd) &&
                 GetAsyncKeyState(VK_LWIN) >= 0 &&
                 GetAsyncKeyState(VK_RWIN) >= 0;
    }

    return result;
}

bool ShouldKeepTaskbarHidden() {
    return g_trayOnTop && !g_unloading && g_autoHideActive &&
           !IsCursorAtBottomTaskbar() && IsTopFlyoutContext();
}

// Remembers the coordinator of each taskbar, to request new decisions later.
// Returns true if the taskbar must stay expanded on an empty desktop.
bool TrackDesktopTaskbar(HWND taskbar, void* coordinator) {
    // g_state belongs to the taskbar thread.
    if (!g_showTaskbarOnDesktop || g_unloading || !g_state ||
        GetWindowThreadProcessId(g_taskbarWnd, nullptr) !=
            GetCurrentThreadId()) {
        return false;
    }

    auto& coordinators = g_state->coordinators;
    auto entry = std::find_if(
        coordinators.begin(), coordinators.end(),
        [&](auto const& item) { return item.first == taskbar; });
    if (entry == coordinators.end()) {
        coordinators.emplace_back(taskbar, coordinator);
    } else {
        entry->second = coordinator;
    }

    auto const& kept = g_state->desktopTaskbars;
    return std::find(kept.begin(), kept.end(), taskbar) != kept.end();
}

bool WINAPI ViewCoordinator_ShouldTaskbarBeExpanded_Hook(void* pThis,
                                                         HWND hWnd,
                                                         bool expanded) {
    bool result =
        ViewCoordinator_ShouldTaskbarBeExpanded_Original(pThis, hWnd, expanded);
    bool onDesktop = TrackDesktopTaskbar(hWnd, pThis);
    if (hWnd != g_taskbarWnd) {
        return result || onDesktop;
    }

    g_viewCoordinator = pThis;
    if (onDesktop) {
        result = true;
    } else if (result && ShouldKeepTaskbarHidden()) {
        result = false;
    }
    g_taskbarExpanded = result;
    return result;
}

// Tray flyout count: while positive, the taskbar stays shown. For each ignored
// opening, the matching close is ignored too.
void WINAPI TrayUI_HandleTrayFlyoutVisibilityChange_Hook(void* pThis,
                                                          bool visible) {
    bool block = false;
    if (visible) {
        block = g_trayOnTop && !g_unloading && g_autoHideActive &&
                !IsCursorAtBottomTaskbar();
        g_blockedTrayFlyouts += block;
    } else if (g_blockedTrayFlyouts > 0) {
        g_blockedTrayFlyouts--;
        block = true;
    }
    if (!block) {
        TrayUI_HandleTrayFlyoutVisibilityChange_Original(pThis, visible);
    }
}

// The panel may get focus after the taskbar was already expanded for it:
// request a new decision.
void CALLBACK ForegroundEventProc(HWINEVENTHOOK,
                                  DWORD,
                                  HWND,
                                  LONG,
                                  LONG,
                                  DWORD,
                                  DWORD) {
    if (g_viewCoordinator && ViewCoordinator_UpdateIsExpanded_Original &&
        g_taskbarExpanded == 1 && ShouldKeepTaskbarHidden()) {
        ViewCoordinator_UpdateIsExpanded_Original(
            g_viewCoordinator, g_taskbarWnd, kReasonPointerOverChanged);
    }
}

void StartForegroundWatch() {
    g_foregroundHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        ForegroundEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
}

void StopForegroundWatch() {
    if (g_foregroundHook) {
        UnhookWinEvent(std::exchange(g_foregroundHook, nullptr));
    }
}

////////////////////////////////////////////////////////////////////////////////
// Bottom taskbar auto-hide
//
// The taskbar acts auto-hidden on all monitors without the Windows option being
// written. In taskbar.dll a single flag is both the state in effect and the
// user's option, which Explorer saves from time to time: SetAutoHideFlags stores
// it, and everything reads it through GetAutoHideFlags, including Explorer when
// it computes the work area. While auto-hide is forced, the stored flag stays
// the user's option and the reported one is ours.
//
// SetAutoHideState is what Windows calls when the option changes: it registers
// the taskbar with the edge, collapses or shows it and recomputes the work area.
// Calling it applies the forced state, and later reverts it.

using TrayUI_GetAutoHideFlags_t = UINT(WINAPI*)(void* pThis);
TrayUI_GetAutoHideFlags_t TrayUI_GetAutoHideFlags_Original;

using TrayUI_SetAutoHideFlags_t = void(WINAPI*)(void* pThis, UINT flags);
TrayUI_SetAutoHideFlags_t TrayUI_SetAutoHideFlags_Original;

using TrayUI_SetAutoHideState_t = LONG(WINAPI*)(void* pThis, int autoHide);
TrayUI_SetAutoHideState_t TrayUI_SetAutoHideState_Original;

// The interface pointer that both GetAutoHideFlags and SetAutoHideState take.
// The object lives as long as Explorer.
std::atomic<void*> g_trayUI{nullptr};
std::atomic<bool> g_autoHideForced{false};
// ABS_AUTOHIDE or 0. Only meaningful while forced.
std::atomic<UINT> g_userAutoHide{0};
std::atomic<UINT> g_reportedAutoHide{0};

UINT WINAPI TrayUI_GetAutoHideFlags_Hook(void* pThis) {
    g_trayUI = pThis;
    UINT flags = TrayUI_GetAutoHideFlags_Original(pThis);
    if (g_autoHideForced) {
        // The other flag tells whether the taskbar is collapsed.
        flags = (flags & ~ABS_AUTOHIDE) | g_reportedAutoHide;
    }
    return flags;
}

void WINAPI TrayUI_SetAutoHideFlags_Hook(void* pThis, UINT flags) {
    if (g_autoHideForced) {
        g_reportedAutoHide = flags & ABS_AUTOHIDE;
        flags = (flags & ~ABS_AUTOHIDE) | g_userAutoHide;
    }
    TrayUI_SetAutoHideFlags_Original(pThis, flags);
}

LONG WINAPI TrayUI_SetAutoHideState_Hook(void* pThis, int autoHide) {
    if (g_autoHideForced) {
        // The user changed the option: remember it, but stay hidden.
        g_userAutoHide = autoHide ? ABS_AUTOHIDE : 0;
        autoHide = TRUE;
    }
    return TrayUI_SetAutoHideState_Original(pThis, autoHide);
}

// Taskbar thread only, with the DPI awareness the taskbar's own messages have.
void ApplyAutoHideState(bool autoHide) {
    auto previousContext = SetThreadDpiAwarenessContext(
        GetWindowDpiAwarenessContext(g_taskbarWnd));
    TrayUI_SetAutoHideState_Original(g_trayUI, autoHide);
    if (previousContext) {
        SetThreadDpiAwarenessContext(previousContext);
    }
}

void ForceAutoHide() {
    if (g_autoHideForced) {
        return;
    }
    // Without all three, the option itself would change.
    if (!g_trayUI || !TrayUI_SetAutoHideFlags_Original ||
        !TrayUI_SetAutoHideState_Original) {
        Wh_Log(L"Taskbar auto-hide is not supported");
        return;
    }

    UINT user = TrayUI_GetAutoHideFlags_Original(g_trayUI) & ABS_AUTOHIDE;
    g_userAutoHide = user;
    // Becomes ABS_AUTOHIDE when Windows accepts the change, through
    // SetAutoHideFlags.
    g_reportedAutoHide = user;
    g_autoHideForced = true;
    ApplyAutoHideState(true);
    g_autoHideActive = g_reportedAutoHide != 0;
}

void ReleaseAutoHide() {
    g_autoHideActive = false;
    if (!g_autoHideForced) {
        return;
    }
    // Still forced during the call, so that Windows sees a change.
    ApplyAutoHideState(g_userAutoHide != 0);
    g_autoHideForced = false;
}

////////////////////////////////////////////////////////////////////////////////
// AppBar (own thread)
//
// SHAppBarMessage sends synchronous messages to the taskbar. Using another
// thread avoids reentrancy on the taskbar's thread. The AppBar is a hidden
// window that only reserves the space.

RECT ComputeBarRect() {
    HMONITOR monitor = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO info{.cbSize = sizeof(info)};
    GetMonitorInfoW(monitor, &info);
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);

    RECT rect = info.rcMonitor;
    rect.bottom = rect.top + MulDiv(g_barHeightDip, dpiY, 96);
    return rect;
}

void ReserveAppBarSpace(HWND hWnd) {
    APPBARDATA data{.cbSize = sizeof(data), .hWnd = hWnd, .uEdge = ABE_TOP};
    data.rc = ComputeBarRect();
    LONG height = data.rc.bottom - data.rc.top;
    // The auto-hidden bar stays registered, for the fullscreen and auto-hide
    // notifications, but takes no work area.
    LONG reserved = g_autoHideTopBar ? 0 : height;
    SHAppBarMessage(ABM_QUERYPOS, &data);
    data.rc.bottom = data.rc.top + reserved;
    SHAppBarMessage(ABM_SETPOS, &data);

    if (HWND barWnd = g_barWnd) {
        PostMessageW(barWnd, WM_BAR_REPOSITION,
                     MAKEWPARAM(data.rc.left, data.rc.top),
                     MAKELPARAM(data.rc.right, data.rc.top + height));
    }
}

void ReadAutoHideState() {
    APPBARDATA data{.cbSize = sizeof(data)};
    g_autoHideActive =
        (SHAppBarMessage(ABM_GETSTATE, &data) & ABS_AUTOHIDE) != 0;
}

LRESULT CALLBACK AppBarWndProc(HWND hWnd,
                               UINT msg,
                               WPARAM wParam,
                               LPARAM lParam) {
    switch (msg) {
        case WM_APPBAR_CALLBACK:
            if (wParam == ABN_STATECHANGE) {
                ReadAutoHideState();
                PostMessageW(g_barWnd, WM_BAR_WINDOWS, 0, 0);
            } else if (wParam == ABN_POSCHANGED) {
                ReserveAppBarSpace(hWnd);
            } else if (wParam == ABN_FULLSCREENAPP) {
                bool fullscreen = lParam != 0;
                HMONITOR primary =
                    MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
                if (fullscreen &&
                    MonitorFromWindow(GetForegroundWindow(),
                                      MONITOR_DEFAULTTONULL) != primary) {
                    fullscreen = false;
                }
                PostMessageW(g_barWnd, WM_BAR_FULLSCREEN, fullscreen, 0);
            }
            return 0;

        case WM_APPBAR_REPOSITION:
            ReserveAppBarSpace(hWnd);
            return 0;

        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

DWORD WINAPI AppBarThreadProc(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    HWND hWnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                kAppBarClassName, nullptr, WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, ThisModule(), nullptr);
    if (!hWnd) {
        return 0;
    }

    APPBARDATA data{.cbSize = sizeof(data),
                    .hWnd = hWnd,
                    .uCallbackMessage = WM_APPBAR_CALLBACK};
    bool registered = SHAppBarMessage(ABM_NEW, &data) != 0;
    if (registered) {
        g_appBarWnd = hWnd;
        ReserveAppBarSpace(hWnd);
        // Also gives the hook the object that ForceAutoHide needs.
        ReadAutoHideState();
        PostMessageW(g_barWnd, WM_BAR_AUTOHIDE, 0, 0);
    }

    bool stop = false;
    while (!stop) {
        DWORD wait = MsgWaitForMultipleObjects(1, &g_appBarStopEvent, FALSE,
                                               INFINITE, QS_ALLINPUT);
        if (wait != WAIT_OBJECT_0 + 1) {
            break;
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                stop = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    g_appBarWnd = nullptr;
    g_autoHideActive = false;
    if (registered) {
        APPBARDATA removeData{.cbSize = sizeof(removeData), .hWnd = hWnd};
        SHAppBarMessage(ABM_REMOVE, &removeData);
    }
    DestroyWindow(hWnd);
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Top bar (taskbar thread)

// Backdrop material
//
// The XAML AcrylicBrush turns into a solid color when the window is inactive,
// and the bar is never activated. So the same effect is built directly in
// composition, with values read from the taskbar: what is behind the window
// (already blurred by DWM) goes through a luminosity blend and a color blend,
// as in WinUI's AcrylicBrush (MIT). The 2% noise layer is omitted.

// The Windhawk headers do not include this effect interface.
struct IEffectInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR,
                                                              UINT*,
                                                              UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT*) = 0;
};

template <>
inline constexpr winrt::guid winrt::impl::guid_v<IEffectInterop>{
    0x2FC57384, 0xA068, 0x44D7,
    {0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77}};

struct BlendEffect : winrt::implements<BlendEffect,
                                       wge::IGraphicsEffect,
                                       wge::IGraphicsEffectSource,
                                       IEffectInterop> {
    uint32_t mode;  // D2D1_BLEND_MODE
    wge::IGraphicsEffectSource background;
    wge::IGraphicsEffectSource foreground;
    winrt::hstring name;

    BlendEffect(uint32_t mode,
                wge::IGraphicsEffectSource const& background,
                wge::IGraphicsEffectSource const& foreground)
        : mode(mode), background(background), foreground(foreground) {}

    winrt::hstring Name() { return name; }
    void Name(winrt::hstring const& value) { name = value; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        // CLSID_D2D1Blend
        *id = {0x81C5B77B, 0x13F8, 0x4CDD,
               {0xAD, 0x20, 0xC8, 0x90, 0x54, 0x7A, 0xC6, 0x5D}};
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR,
                                                      UINT*,
                                                      UINT*) noexcept override {
        return E_INVALIDARG;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        *count = 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index,
                                          void** value) noexcept override {
        if (index != 0) {
            return E_INVALIDARG;
        }
        try {
            *value = winrt::detach_abi(wf::PropertyValue::CreateUInt32(mode)
                                           .as<wf::IPropertyValue>());
            return S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index,
                                        void** source) noexcept override {
        if (index > 1) {
            return E_INVALIDARG;
        }
        winrt::copy_to_abi(index ? foreground : background, *source);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        *count = 2;
        return S_OK;
    }
};

// With transparency off, high contrast or battery saver, the XAML brush already
// shows the right solid color.
bool TransparencyAllowed() {
    HIGHCONTRASTW contrast{.cbSize = sizeof(contrast)};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast,
                              0) &&
        (contrast.dwFlags & HCF_HIGHCONTRASTON)) {
        return false;
    }
    SYSTEM_POWER_STATUS power{};
    if (GetSystemPowerStatus(&power) && power.SystemStatusFlag == 1) {
        return false;
    }
    return winrt::Windows::UI::ViewManagement::UISettings()
        .AdvancedEffectsEnabled();
}

wuc::CompositionBrush CreateMaterialBrush(wuc::Compositor const& compositor,
                                          wuxm::AcrylicBrush const& acrylic,
                                          wuc::CompositionBrush const& backdrop) {
    auto tint = acrylic.TintColor();
    double tintOpacity = std::clamp(acrylic.TintOpacity(), 0.0, 1.0);
    auto luminosityValue = acrylic.TintLuminosityOpacity();
    double luminosityOpacity = std::clamp(
        luminosityValue ? luminosityValue.Value()
                        : 0.15 + 0.88 * tintOpacity * tint.A / 255.0,
        0.0, 1.0);

    auto luminosityColor = tint;
    luminosityColor.A =
        static_cast<uint8_t>(std::lround(255 * luminosityOpacity));
    tint.A = static_cast<uint8_t>(std::lround(tint.A * tintOpacity));

    // Composition swaps the mode names: 22 (Color) applies the luminosity and
    // 23 (Luminosity) applies the color.
    auto luminosityBlend = winrt::make<BlendEffect>(
        22, wuc::CompositionEffectSourceParameter(L"Backdrop"),
        wuc::CompositionEffectSourceParameter(L"Luminosity"));
    auto colorBlend = winrt::make<BlendEffect>(
        23, luminosityBlend.as<wge::IGraphicsEffectSource>(),
        wuc::CompositionEffectSourceParameter(L"Tint"));

    auto brush = compositor.CreateEffectFactory(colorBlend).CreateBrush();
    brush.SetSourceParameter(L"Backdrop", backdrop);
    brush.SetSourceParameter(L"Luminosity",
                             compositor.CreateColorBrush(luminosityColor));
    brush.SetSourceParameter(L"Tint", compositor.CreateColorBrush(tint));
    return brush;
}

// Returns false when the background should be the XAML brush itself.
bool SetMaterial(BarState& state, wuxm::Brush const& xamlBrush) noexcept {
    try {
        wuc::SpriteVisual sprite{nullptr};
        auto acrylic = xamlBrush.try_as<wuxm::AcrylicBrush>();
        if (acrylic && TransparencyAllowed()) {
            auto compositor = wuxh::ElementCompositionPreview::GetElementVisual(
                                  state.material)
                                  .Compositor();
            sprite = compositor.CreateSpriteVisual();
            sprite.RelativeSizeAdjustment({1.0f, 1.0f});
            // Mica: the blurred wallpaper with the WinUI colors. Without
            // support, the taskbar acrylic is used.
            wuc::CompositionBrush backdrop{nullptr};
            try {
                backdrop = compositor.TryCreateBlurredWallpaperBackdropBrush();
            } catch (...) {
            }
            auto source = acrylic;
            if (backdrop) {
                bool light = state.root.RequestedTheme() ==
                             wux::ElementTheme::Light;
                source = wuxm::AcrylicBrush();
                source.TintColor(
                    light ? winrt::Windows::UI::Color{255, 0xF3, 0xF3, 0xF3}
                          : winrt::Windows::UI::Color{255, 0x20, 0x20, 0x20});
                source.TintOpacity(light ? 0.5 : 0.8);
                source.TintLuminosityOpacity(
                    winrt::box_value(1.0).as<wf::IReference<double>>());
            } else {
                backdrop = compositor.CreateHostBackdropBrush();
            }
            sprite.Brush(CreateMaterialBrush(compositor, source, backdrop));
        }
        wuxh::ElementCompositionPreview::SetElementChildVisual(state.material,
                                                               sprite);
        return sprite != nullptr;
    } catch (...) {
        return false;
    }
}

wuxm::Brush CreateBackgroundBrush(BarState const& state, bool light) {
    // Values close to the Windows 11 taskbar's, used if the actual fill cannot
    // be read.
    winrt::Windows::UI::Color tint =
        light ? winrt::Windows::UI::Color{255, 0xEE, 0xEE, 0xEE}
              : winrt::Windows::UI::Color{255, 0x1C, 0x1C, 0x1C};

    try {
        auto fill = FindDescendant(
            state.taskbarFrame,
            [](wux::FrameworkElement const& element) {
                return element.Name() == L"BackgroundFill";
            },
            8);
        auto shape = fill ? fill.try_as<wux::Shapes::Shape>()
                          : wux::Shapes::Shape{nullptr};
        auto source = shape ? shape.Fill() : wuxm::Brush{nullptr};

        if (source) {
            if (auto acrylic = source.try_as<wuxm::AcrylicBrush>()) {
                wuxm::AcrylicBrush brush;
                brush.BackgroundSource(
                    wuxm::AcrylicBackgroundSource::HostBackdrop);
                brush.TintColor(acrylic.TintColor());
                brush.TintOpacity(acrylic.TintOpacity());
                brush.TintLuminosityOpacity(acrylic.TintLuminosityOpacity());
                brush.FallbackColor(acrylic.FallbackColor());
                return brush;
            }
            if (auto solid = source.try_as<wuxm::SolidColorBrush>();
                solid && solid.Color().A == 255 && solid.Opacity() == 1.0) {
                return wuxm::SolidColorBrush(solid.Color());
            }
        }
    } catch (...) {
    }

    wuxm::AcrylicBrush brush;
    brush.BackgroundSource(wuxm::AcrylicBackgroundSource::HostBackdrop);
    brush.TintColor(tint);
    brush.TintOpacity(0.5);
    brush.TintLuminosityOpacity(0.85);
    brush.FallbackColor(tint);
    return brush;
}

void ApplyTheme(BarState& state) {
    auto theme = state.taskbarFrame.ActualTheme();
    bool light = theme == wux::ElementTheme::Light;

    state.root.RequestedTheme(theme);
    // The material sits under the Border, which then only draws the bottom
    // line.
    auto brush = CreateBackgroundBrush(state, light);
    if (SetMaterial(state, brush)) {
        brush = wuxm::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0});
    }
    state.background.Background(brush);
    state.background.BorderBrush(wuxm::SolidColorBrush(
        light ? winrt::Windows::UI::Color{0x18, 0, 0, 0}
              : winrt::Windows::UI::Color{0x18, 255, 255, 255}));
}

void PlaceBar(HWND hWnd, RECT const& rect) {
    SetWindowPos(hWnd, HWND_TOPMOST, rect.left, rect.top,
                 rect.right - rect.left, rect.bottom - rect.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

////////////////////////////////////////////////////////////////////////////////
// Bar menu
//
// The menu of the taskbar's empty area moves to the top bar. The bottom one
// (primary monitor only) no longer opens.

using ShowTaskbarSettingsContextMenu_t = void(WINAPI*)(void* const* element,
                                                       void* const* settings,
                                                       void* const* args,
                                                       UINT64 window);
ShowTaskbarSettingsContextMenu_t ShowTaskbarSettingsContextMenu_Original;

void WINAPI ShowTaskbarSettingsContextMenu_Hook(void* const* element,
                                                void* const* settings,
                                                void* const* args,
                                                UINT64 window) {
    try {
        // Without the top bar, or on another monitor, keep the native menu.
        if (g_trayOnTop && !g_unloading && g_state && element && *element &&
            args && *args) {
            wux::FrameworkElement target{nullptr};
            winrt::copy_from_abi(target, *element);
            if (target.XamlRoot() == g_state->taskbarFrame.XamlRoot()) {
                wux::Input::ContextRequestedEventArgs event{nullptr};
                winrt::copy_from_abi(event, *args);
                event.Handled(true);
                return;
            }
        }
    } catch (...) {
    }
    ShowTaskbarSettingsContextMenu_Original(element, settings, args, window);
}

void OpenFromShell(PCWSTR target) noexcept {
    ShellExecuteW(nullptr, L"open", target, nullptr, nullptr, SW_SHOWNORMAL);
}

wuxc::MenuFlyout CreateBarMenu() {
    wuxc::MenuFlyout menu;
    auto add = [&](PCWSTR text, PCWSTR glyph, PCWSTR target) {
        wuxc::FontIcon icon;
        icon.Glyph(glyph);
        wuxc::MenuFlyoutItem item;
        item.Text(text);
        item.Icon(icon);
        item.Click(
            [target](auto&&, auto&&) { OpenFromShell(target); });
        menu.Items().Append(item);
    };
    add(L"Task Manager", L"\xE9D9", L"taskmgr.exe");
    add(L"Taskbar settings", L"\xE713",
        L"ms-settings:taskbar");
    // The island is only as tall as the bar; the menu needs its own window.
    menu.ShouldConstrainToRootBounds(false);
    return menu;
}

void ShowBarMenu(wux::Input::RightTappedRoutedEventArgs const& args) noexcept {
    if (!g_state || g_unloading || !g_state->barMenu) {
        return;
    }
    try {
        wuxcp::FlyoutShowOptions options;
        options.Position(args.GetPosition(g_state->background));
        g_state->barMenu.ShowAt(g_state->background, options);
        args.Handled(true);
    } catch (...) {
    }
}

////////////////////////////////////////////////////////////////////////////////
// Backdrop: a fixed bar only has it with a maximized window

bool HasMaximizedWindow() {
    bool found = false;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD cloaked = 0;
            if (IsWindowVisible(hWnd) && IsZoomed(hWnd) && !IsIconic(hWnd) &&
                MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL) ==
                    MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY) &&
                // Windows on other virtual desktops are cloaked.
                SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                                sizeof(cloaked))) &&
                !cloaked) {
                *reinterpret_cast<bool*>(lParam) = true;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found;
}

void FadeTo(wux::UIElement const& element, float opacity) {
    auto visual = wuxh::ElementCompositionPreview::GetElementVisual(element);
    auto animation = visual.Compositor().CreateScalarKeyFrameAnimation();
    animation.InsertKeyFrame(1.0f, opacity);
    animation.Duration(std::chrono::milliseconds(kBackdropFadeMs));
    visual.StartAnimation(L"Opacity", animation);
}

// The elements keep receiving the mouse, so the bar menu is unaffected.
void SyncBackdrop(BarState& state) noexcept {
    try {
        // The auto-hidden bar slides over whatever is there: always opaque.
        int shown =
            g_autoHideTopBar || state.emptyDesktop || HasMaximizedWindow();
        if (shown == state.backdropShown) {
            return;
        }
        FadeTo(state.material, static_cast<float>(shown));
        FadeTo(state.background, static_cast<float>(shown));
        state.backdropShown = shown;
    } catch (...) {
    }
}

// Phase 1: validate the taskbar and create the empty island. The tray is
// untouched.
bool SetupIsland(HWND hWnd) {
    HWND taskbarWnd = g_taskbarWnd;

    RECT taskbarRect{};
    MONITORINFO info{.cbSize = sizeof(info)};
    if (!GetWindowRect(taskbarWnd, &taskbarRect) ||
        !GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY),
                         &info)) {
        Wh_Log(L"Taskbar or monitor rectangle not available");
        return false;
    }
    if (taskbarRect.right - taskbarRect.left <=
            taskbarRect.bottom - taskbarRect.top ||
        taskbarRect.top <
            (info.rcMonitor.top + info.rcMonitor.bottom) / 2) {
        Wh_Log(L"Taskbar is not horizontal at the bottom");
        return false;
    }

    auto xamlRoot = GetTaskbarXamlRoot(taskbarWnd);
    auto content = xamlRoot ? xamlRoot.Content().try_as<wux::FrameworkElement>()
                            : wux::FrameworkElement{nullptr};
    if (!content) {
        Wh_Log(L"Taskbar XAML content not found");
        return false;
    }

    BarState& state = *g_state;
    state.taskbarFrame =
        winrt::get_class_name(content) == L"Taskbar.TaskbarFrame"
            ? content
            : FindDescendantByClass(content, L"Taskbar.TaskbarFrame", 3);
    state.tray = FindDescendantByClass(content, kTrayFrameClass);
    if (!state.taskbarFrame || !state.tray) {
        Wh_Log(L"TaskbarFrame or tray not found");
        return false;
    }

    state.slot = FindTraySlot(state.tray);
    if (!state.slot) {
        Wh_Log(L"Tray slot not found");
        return false;
    }

    double trayHeight = state.tray.ActualHeight();
    if (!(state.tray.ActualWidth() > 0) || !(trayHeight > 0)) {
        Wh_Log(L"Tray has no size yet");
        return false;
    }
    g_barHeightDip =
        g_smallTopBar
            ? kSmallBarHeightDip
            : std::clamp(static_cast<int>(std::lround(trayHeight)), 32, 96);

    state.source = wuxh::DesktopWindowXamlSource();
    auto native = state.source.as<IDesktopWindowXamlSourceNative>();
    winrt::check_hresult(native->AttachToWindow(hWnd));
    winrt::check_hresult(native->get_WindowHandle(&state.islandWnd));

    // Lets the island's acrylic sample what is behind the window.
    BOOL useHostBackdrop = TRUE;
    DwmSetWindowAttribute(hWnd, DWMWA_USE_HOSTBACKDROPBRUSH, &useHostBackdrop,
                          sizeof(useHostBackdrop));
    DwmSetWindowAttribute(state.islandWnd, DWMWA_USE_HOSTBACKDROPBRUSH,
                          &useHostBackdrop, sizeof(useHostBackdrop));

    state.root = wuxc::Grid();
    state.background = wuxc::Border();
    state.background.BorderThickness({0, 0, 0, 1});
    // Without this the background stops short of the border, which is
    // translucent, and the wallpaper shows as a line between the bar and a
    // maximized window.
    state.background.BackgroundSizing(wuxc::BackgroundSizing::OuterBorderEdge);
    // Right alignment is done by this container. On the SystemTrayFrame only
    // the height changes, and only with the small bar.
    state.trayHost = wuxc::Grid();
    state.trayHost.HorizontalAlignment(wux::HorizontalAlignment::Right);
    state.material = wuxc::Grid();
    state.root.Children().Append(state.material);
    state.root.Children().Append(state.background);
    state.root.Children().Append(state.trayHost);
    // On the background, not the root: clicks on the tray do not get here.
    state.barMenu = CreateBarMenu();
    state.rightTapped = state.background.RightTapped(
        winrt::auto_revoke,
        [](auto&&, wux::Input::RightTappedRoutedEventArgs const& args) {
            ShowBarMenu(args);
        });
    ApplyTheme(state);
    state.source.Content(state.root);

    state.themeToken = state.taskbarFrame.ActualThemeChanged(
        [](wux::FrameworkElement const&, wf::IInspectable const&) {
            try {
                if (g_state && g_state->root) {
                    ApplyTheme(*g_state);
                }
            } catch (...) {
            }
        });

    PlaceBar(hWnd, ComputeBarRect());
    RECT client{};
    GetClientRect(hWnd, &client);
    SetWindowPos(state.islandWnd, nullptr, 0, 0, client.right, client.bottom,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    return true;
}

// Windows only rewrites the height when its own computed value changes (button
// size, taskbar expansion). When it does, store the new value and reapply.
void ShrinkTray(BarState& state) {
    state.nativeTrayHeight = state.tray.Height();
    state.tray.Height(kSmallBarHeightDip);
    state.trayHeightToken = state.tray.RegisterPropertyChangedCallback(
        wux::FrameworkElement::HeightProperty(),
        [](wux::DependencyObject const&, wux::DependencyProperty const&) {
            try {
                if (!g_state || !g_state->trayHeightToken) {
                    return;
                }
                double height = g_state->tray.Height();
                if (height != kSmallBarHeightDip) {
                    g_state->nativeTrayHeight = height;
                    g_state->tray.Height(kSmallBarHeightDip);
                }
            } catch (...) {
            }
        });
}

void UnshrinkTray(BarState& state) noexcept {
    if (!state.trayHeightToken) {
        return;
    }
    try {
        state.tray.UnregisterPropertyChangedCallback(
            wux::FrameworkElement::HeightProperty(),
            std::exchange(state.trayHeightToken, 0));
        state.tray.Height(state.nativeTrayHeight);
    } catch (...) {
    }
}

// Puts the tray back in its original position. Safe to call in any phase.
void RestoreTray() noexcept {
    if (!g_state) {
        return;
    }

    BarState& state = *g_state;
    g_trayOnTop = false;
    ReturnProxyMenuItems();

    if (!state.trayMoved) {
        return;
    }
    state.trayMoved = false;
    SetChevronFlipped(state.tray, false);
    UnshrinkTray(state);

    try {
        if (auto root = state.root.XamlRoot()) {
            for (auto const& popup :
                 wuxm::VisualTreeHelper::GetOpenPopupsForXamlRoot(root)) {
                popup.IsOpen(false);
            }
        }
    } catch (...) {
    }

    try {
        uint32_t index;
        if (state.trayHost.Children().IndexOf(state.tray, index)) {
            state.trayHost.Children().RemoveAt(index);
        }
    } catch (...) {
    }

    try {
        AttachToSlot(state);
    } catch (...) {
    }
    ResumeTrayCollapse();
}

// Phase 2: with the island up, move the tray.
bool MoveTray() {
    BarState& state = *g_state;

    if (!state.root.XamlRoot() || !(state.root.ActualWidth() > 100) ||
        !(state.root.ActualHeight() > 0)) {
        Wh_Log(L"Island is not laid out yet");
        return false;
    }

    // Revalidate: nothing may have changed since phase 1.
    state.slot = FindTraySlot(state.tray);
    if (!state.slot) {
        Wh_Log(L"Tray slot not found before moving");
        return false;
    }

    // From here on RestoreTray undoes any intermediate state, even if the tray
    // has not left its original position yet.
    state.trayMoved = true;
    DetachFromSlot(state);
    state.trayHost.Children().Append(state.tray);
    g_trayOnTop = true;
    SetChevronFlipped(state.tray, true);
    StopTrayCollapse(state.tray);
    if (g_smallTopBar) {
        ShrinkTray(state);
    }
    return true;
}

// Phase 3: check the result after layout.
bool VerifyTray() {
    BarState& state = *g_state;
    return state.tray.IsLoaded() && state.tray.ActualWidth() > 0 &&
           state.tray.ActualHeight() > 0;
}

////////////////////////////////////////////////////////////////////////////////
// Widgets (weather) button
//
// The button is a child of an ItemsRepeater, which creates, measures, recycles
// and repositions its own children: removing it would corrupt the taskbar's
// state. So the original never moves. Only its composition Visual is made
// invisible (UIElement.Opacity = 0 will not do: XAML stops drawing the content
// and the mirror goes empty), and the top bar shows a CompositionVisualSurface
// of the content, which follows the animated icon, text, theme and states by
// itself. Clicking the mirror sends Win+W.

void SetWidgetsVisualState(PCWSTR pointerState) noexcept {
    if (!g_state || !g_state->widgets.button) {
        return;
    }
    try {
        auto toggle = g_state->widgets.button.try_as<wuxcp::ToggleButton>();
        if (!toggle) {
            return;
        }
        auto checked = toggle.IsChecked();
        std::wstring name =
            checked && checked.Value() ? L"Active" : L"Inactive";
        name += pointerState;
        wux::VisualStateManager::GoToState(toggle, name, true);
    } catch (...) {
    }
}

bool SendWinW() {
    INPUT inputs[4]{};
    for (auto& input : inputs) {
        input.type = INPUT_KEYBOARD;
    }
    inputs[0].ki.wVk = inputs[3].ki.wVk = VK_LWIN;
    inputs[1].ki.wVk = inputs[2].ki.wVk = 'W';
    inputs[2].ki.dwFlags = inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
    return SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT)) ==
           ARRAYSIZE(inputs);
}

// Open and close the panel with the Windows shortcut. The original button is
// not invoked: with the bottom taskbar collapsed it may be out of use, and an
// automation click then does nothing without reporting an error.
void InvokeWidgets() noexcept {
    if (!g_state) {
        return;
    }
    SendWinW();
}

// A recycled child stays in the repeater but is placed off screen.
bool IsWidgetsButtonUsable(BarState const& state,
                           wux::FrameworkElement const& button,
                           wf::Point* position) {
    if (!button.IsLoaded() || button.Visibility() != wux::Visibility::Visible ||
        !(button.ActualWidth() > 0) || !(button.ActualHeight() > 0) ||
        wuxm::VisualTreeHelper::GetChildrenCount(button) == 0) {
        return false;
    }
    *position =
        button.TransformToVisual(state.taskbarFrame).TransformPoint({0, 0});
    return position->X > -100 &&
           position->X < state.taskbarFrame.ActualWidth() &&
           position->Y > -100 &&
           position->Y < state.taskbarFrame.ActualHeight();
}

wux::FrameworkElement FindWidgetsButton(BarState const& state,
                                        wf::Point* position) {
    auto repeater = FindDescendant(
        state.taskbarFrame,
        [](wux::FrameworkElement const& element) {
            return element.Name() == L"TaskbarFrameRepeater";
        },
        4);
    if (!repeater) {
        return nullptr;
    }
    return FindDescendant(
        repeater,
        [&](wux::FrameworkElement const& element) {
            if (winrt::get_class_name(element) !=
                L"Taskbar.AugmentedEntryPointButton") {
                return false;
            }
            auto id = wuxa::AutomationProperties::GetAutomationId(element);
            return (id.empty() || id == L"WidgetsButton") &&
                   IsWidgetsButtonUsable(state, element, position);
        },
        0);
}

void CreateWidgetsHost(BarState& state) {
    WidgetsMirror& widgets = state.widgets;

    wuxc::Grid host;
    host.HorizontalAlignment(wux::HorizontalAlignment::Left);
    host.Visibility(wux::Visibility::Collapsed);
    // Transparent but not null, so that it receives the mouse.
    host.Background(
        wuxm::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));

    auto compositor =
        wuxh::ElementCompositionPreview::GetElementVisual(host).Compositor();
    auto surface = compositor.CreateVisualSurface();
    auto brush = compositor.CreateSurfaceBrush(surface);
    brush.Stretch(wuc::CompositionStretch::None);
    brush.HorizontalAlignmentRatio(0);
    brush.VerticalAlignmentRatio(0);
    auto sprite = compositor.CreateSpriteVisual();
    sprite.Brush(brush);
    wuxh::ElementCompositionPreview::SetElementChildVisual(host, sprite);

    widgets.entered = host.PointerEntered(
        winrt::auto_revoke,
        [](auto&&, auto&&) { SetWidgetsVisualState(L"PointerOver"); });
    widgets.exited = host.PointerExited(
        winrt::auto_revoke,
        [](auto&&, auto&&) { SetWidgetsVisualState(L"Normal"); });
    widgets.pressed = host.PointerPressed(
        winrt::auto_revoke,
        [](auto&&, auto&&) { SetWidgetsVisualState(L"Pressed"); });
    widgets.released = host.PointerReleased(
        winrt::auto_revoke,
        [](auto&&, auto&&) { SetWidgetsVisualState(L"PointerOver"); });
    widgets.canceled = host.PointerCanceled(
        winrt::auto_revoke,
        [](auto&&, auto&&) { SetWidgetsVisualState(L"Normal"); });
    widgets.tapped = host.Tapped(winrt::auto_revoke,
                                 [](auto&&, auto&&) { InvokeWidgets(); });

    // Right below the tray in Z order (if space runs short, the tray wins) and
    // above the background, which would capture the click even while
    // transparent.
    state.root.Children().InsertAt(state.root.Children().Size() - 1, host);
    widgets.surface = surface;
    widgets.sprite = sprite;
    widgets.host = host;
}

// With the small bar, the weather takes a single row, like the button does on
// the Windows small taskbar: texts after the first are hidden, the temperature
// is centered beside the icon and the icon is scaled down. The highlight is
// shrunk to fit the bar and centered on the content, which sits above the
// button's middle. The button is redrawn on every update, so this is reapplied
// on every layout.
void SetTrimmed(WidgetsMirror& widgets,
                wux::DependencyObject const& object,
                wux::DependencyProperty const& property,
                wf::IInspectable const& value) {
    bool saved = std::any_of(
        widgets.trimmed.begin(), widgets.trimmed.end(), [&](auto const& entry) {
            return entry.object == object && entry.property == property;
        });
    if (!saved) {
        widgets.trimmed.push_back(
            {object, property, object.ReadLocalValue(property)});
    }
    object.SetValue(property, value);
}

void TrimWidgetsText(WidgetsMirror& widgets,
                     wux::DependencyObject const& element,
                     bool insideTicker,
                     int* texts,
                     wux::FrameworkElement* ticker,
                     wux::FrameworkElement* highlight,
                     wux::FrameworkElement* icon,
                     wux::FrameworkElement* text) {
    if (auto fe = element.try_as<wux::FrameworkElement>()) {
        if (fe.Name() == L"BackgroundElement") {
            *highlight = fe;
        }
        if (fe.Name() == L"BadgeAnchorLargeTicker" && fe.ActualWidth() > 0) {
            *icon = fe;
        }
        // Only the drawing shrinks: layout and the icon's center do not change.
        if (fe.Name() == L"BadgeAnchorLargeTicker" &&
            !fe.RenderTransform().try_as<wuxm::ScaleTransform>()) {
            wuxm::ScaleTransform scale;
            scale.ScaleX(kSmallWidgetsIconScale);
            scale.ScaleY(kSmallWidgetsIconScale);
            SetTrimmed(widgets, fe,
                       wux::UIElement::RenderTransformOriginProperty(),
                       winrt::box_value(wf::Point{0.5f, 0.5f}));
            SetTrimmed(widgets, fe, wux::UIElement::RenderTransformProperty(),
                       scale);
        }
        if (fe.Name() == L"LargeTicker2") {
            if (fe.ActualHeight() > 0) {
                *ticker = fe;
            }
            insideTicker = true;
            *texts = 0;
            if (fe.VerticalAlignment() != wux::VerticalAlignment::Center) {
                SetTrimmed(widgets, fe,
                           wux::FrameworkElement::VerticalAlignmentProperty(),
                           winrt::box_value(wux::VerticalAlignment::Center));
            }
        }
        if (insideTicker && fe.try_as<wuxc::TextBlock>()) {
            if (++*texts == 1) {
                if (fe.ActualWidth() > 0) {
                    *text = fe;
                }
            } else if (fe.Visibility() != wux::Visibility::Collapsed) {
                SetTrimmed(widgets, fe, wux::UIElement::VisibilityProperty(),
                           winrt::box_value(wux::Visibility::Collapsed));
            }
        }
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        TrimWidgetsText(widgets,
                        wuxm::VisualTreeHelper::GetChild(element, i),
                        insideTicker, texts, ticker, highlight, icon, text);
    }
}

void ApplyWidgetsTrim() noexcept {
    if (!g_state || g_unloading || !g_smallTopBar ||
        !g_state->widgets.button) {
        return;
    }
    try {
        WidgetsMirror& widgets = g_state->widgets;
        int texts = 0;
        wux::FrameworkElement ticker{nullptr}, highlight{nullptr},
            icon{nullptr}, text{nullptr};
        TrimWidgetsText(widgets, widgets.button, false, &texts, &ticker,
                        &highlight, &icon, &text);
        widgets.contentCenter = 0;
        widgets.contentLeft = 0;
        widgets.contentRight = 0;
        if (!ticker || !highlight) {
            return;
        }
        auto panel = wuxm::VisualTreeHelper::GetChild(widgets.button, 0)
                         .as<wux::FrameworkElement>();
        float center =
            ticker.TransformToVisual(panel).TransformPoint({0, 0}).Y +
            static_cast<float>(ticker.ActualHeight()) / 2;
        widgets.contentCenter = center;
        if (icon) {
            widgets.contentLeft =
                icon.TransformToVisual(panel).TransformPoint({0, 0}).X;
        }

        if (highlight.Height() != kSmallHighlightDip) {
            SetTrimmed(widgets, highlight,
                       wux::FrameworkElement::HeightProperty(),
                       winrt::box_value(kSmallHighlightDip));
        }
        // With a fixed height, the highlight is centered in the space the
        // margins leave: the bottom margin moves that center onto the
        // content's.
        auto margin = highlight.Margin();
        double bottom = std::max(panel.ActualHeight() - 2 * center, 0.0);
        // Horizontally, the highlight ends past the temperature with the same
        // padding it has before the icon.
        double right = margin.Right;
        auto area = wuxm::VisualTreeHelper::GetParent(highlight)
                        .try_as<wux::FrameworkElement>();
        if (icon && text && area && highlight.ActualWidth() > 0) {
            auto x = [&](wux::FrameworkElement const& element) {
                return element.TransformToVisual(panel)
                    .TransformPoint({0, 0})
                    .X;
            };
            float start = x(highlight);
            auto textMargin = text.Margin();
            double textWidth = std::min(
                text.ActualWidth(), text.DesiredSize().Width -
                                        textMargin.Left - textMargin.Right);
            float padding =
                std::clamp(widgets.contentLeft - start, 4.0f, 12.0f);
            widgets.contentRight =
                std::ceil(x(text) + static_cast<float>(textWidth) + padding);
            // Measured from the container, so it does not depend on the current
            // margin, which may not have gone through layout yet.
            right = std::max(x(area) + area.ActualWidth() -
                                 widgets.contentRight,
                             0.0);
        }
        if (margin.Top != 0 || std::abs(margin.Bottom - bottom) > 0.5 ||
            std::abs(margin.Right - right) > 0.5) {
            margin.Top = 0;
            margin.Bottom = bottom;
            margin.Right = right;
            SetTrimmed(widgets, highlight,
                       wux::FrameworkElement::MarginProperty(),
                       winrt::box_value(margin));
        }
    } catch (...) {
    }
}

void RestoreWidgetsTrim(WidgetsMirror& widgets) noexcept {
    widgets.layout.revoke();
    for (auto const& entry : widgets.trimmed) {
        try {
            if (!entry.value ||
                entry.value == wux::DependencyProperty::UnsetValue()) {
                entry.object.ClearValue(entry.property);
            } else {
                entry.object.SetValue(entry.property, entry.value);
            }
        } catch (...) {
        }
    }
    widgets.trimmed.clear();
    widgets.contentCenter = 0;
    widgets.contentLeft = 0;
    widgets.contentRight = 0;
}

void ReleaseWidgetsButton(BarState& state) noexcept {
    WidgetsMirror& widgets = state.widgets;
    if (!widgets.button) {
        return;
    }

    SetWidgetsVisualState(L"Normal");
    RestoreWidgetsTrim(widgets);
    auto button = std::exchange(widgets.button, nullptr);
    auto hitTest = std::exchange(widgets.savedHitTest, nullptr);
    widgets.panel = nullptr;

    try {
        wuxh::ElementCompositionPreview::GetElementVisual(button).IsVisible(
            true);
    } catch (...) {
    }
    try {
        auto property = wux::UIElement::IsHitTestVisibleProperty();
        if (!hitTest || hitTest == wux::DependencyProperty::UnsetValue()) {
            button.ClearValue(property);
        } else {
            button.SetValue(property, hitTest);
        }
    } catch (...) {
    }
    try {
        widgets.host.Visibility(wux::Visibility::Collapsed);
        widgets.surface.SourceVisual(nullptr);
    } catch (...) {
    }
}

bool WidgetsDisabledByUser() {
    auto isZero = [](HKEY root, PCWSTR key, PCWSTR name) {
        DWORD value = 1, size = sizeof(value);
        return RegGetValueW(root, key, name, RRF_RT_REG_DWORD, nullptr, &value,
                            &size) == ERROR_SUCCESS &&
               value == 0;
    };
    return isZero(HKEY_CURRENT_USER,
                  L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\"
                  L"Advanced",
                  L"TaskbarDa") ||
           isZero(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Policies\\Microsoft\\Dsh",
                  L"AllowNewsAndInterests");
}

void SetOriginalWidgetsHidden(wux::FrameworkElement const& button) {
    wuxh::ElementCompositionPreview::GetElementVisual(button).IsVisible(false);
    button.IsHitTestVisible(false);
}

void UpdateWidgetsSource(WidgetsMirror& widgets,
                         wux::FrameworkElement const& panel) {
    if (panel != widgets.panel) {
        widgets.surface.SourceVisual(
            wuxh::ElementCompositionPreview::GetElementVisual(panel));
        widgets.panel = panel;
    }
}

void PlaceWidgetsMirror(BarState& state,
                        wux::FrameworkElement const& panel) {
    WidgetsMirror& widgets = state.widgets;

    // The mirror ignores the panel's own offset within the button. In the small
    // bar the content keeps its natural size, with icon and temperature at the
    // bar's middle, since the button is as tall as the bottom taskbar.
    auto offset = panel.ActualOffset();
    float center = widgets.contentCenter > 0
                       ? widgets.contentCenter
                       : static_cast<float>(panel.ActualHeight()) / 2;
    float top = g_smallTopBar
                    ? std::round(static_cast<float>(state.root.ActualHeight()) /
                                     2 -
                                 center)
                    : offset.y;
    // In the small bar, the margin is measured to the icon, not to the button.
    float left = widgets.contentLeft > 0
                     ? std::round(kSmallWidgetsEdgeMargin - offset.x -
                                  widgets.contentLeft)
                     : std::clamp(widgets.buttonX, 0.0f, 16.0f);
    float available = static_cast<float>(state.root.ActualWidth() -
                                         state.trayHost.ActualWidth()) -
                      left;
    float full = widgets.contentRight > 0
                     ? offset.x + widgets.contentRight
                     : static_cast<float>(widgets.button.ActualWidth());
    float width = std::min(full, std::max(available, 0.0f));
    winrt::Windows::Foundation::Numerics::float2 size{
        std::clamp(width - offset.x, 0.0f,
                   static_cast<float>(panel.ActualWidth())),
        static_cast<float>(panel.ActualHeight())};
    widgets.surface.SourceSize(size);
    widgets.sprite.Size(size);
    widgets.sprite.Offset({offset.x, top, 0});
    widgets.host.Margin({left, 0, 0, 0});
    widgets.host.Width(width);
    widgets.host.Visibility(wux::Visibility::Visible);
}

// The first measurement happens before XAML rearranges the content: without
// this the mirror stays off until the next tick. Reposition only if it changed.
void OnWidgetsLayout() noexcept {
    if (!g_state || g_unloading) {
        return;
    }
    WidgetsMirror& widgets = g_state->widgets;
    float center = widgets.contentCenter;
    float left = widgets.contentLeft;
    float right = widgets.contentRight;
    ApplyWidgetsTrim();
    if (!widgets.panel || (center == widgets.contentCenter &&
                           left == widgets.contentLeft &&
                           right == widgets.contentRight)) {
        return;
    }
    try {
        PlaceWidgetsMirror(*g_state, widgets.panel);
    } catch (...) {
    }
}

void UpdateWidgets(BarState& state) {
    WidgetsMirror& widgets = state.widgets;

    if (WidgetsDisabledByUser()) {
        ReleaseWidgetsButton(state);
        return;
    }

    // Collapsing the bottom taskbar may make the original momentarily fail the
    // checks. Releasing it then would make the button vanish from the top and
    // reappear below, so it is released only if another one took its place or
    // if it stays unusable with the taskbar expanded.
    wf::Point position{};
    if (widgets.button &&
        !IsWidgetsButtonUsable(state, widgets.button, &position)) {
        if (!FindWidgetsButton(state, &position)) {
            widgets.unusableTicks =
                g_taskbarExpanded == 1 ? widgets.unusableTicks + 1 : 0;
            if (widgets.unusableTicks < kWidgetsMaxUnusableTicks) {
                if (wuxm::VisualTreeHelper::GetChildrenCount(widgets.button)) {
                    auto panel =
                        wuxm::VisualTreeHelper::GetChild(widgets.button, 0)
                            .as<wux::FrameworkElement>();
                    UpdateWidgetsSource(widgets, panel);
                    PlaceWidgetsMirror(state, panel);
                }
                SetOriginalWidgetsHidden(widgets.button);
                return;
            }
        }
        ReleaseWidgetsButton(state);
    }
    widgets.unusableTicks = 0;
    if (!widgets.button) {
        auto button = FindWidgetsButton(state, &position);
        if (!button) {
            return;
        }
        if (!widgets.host) {
            CreateWidgetsHost(state);
        }
        widgets.savedHitTest = button.ReadLocalValue(
            wux::UIElement::IsHitTestVisibleProperty());
        // From here on ReleaseWidgetsButton undoes everything.
        widgets.button = button;
        if (g_smallTopBar) {
            widgets.layout = button.LayoutUpdated(
                winrt::auto_revoke,
                [](auto&&, auto&&) { OnWidgetsLayout(); });
        }
    }
    ApplyWidgetsTrim();

    auto panel = wuxm::VisualTreeHelper::GetChild(widgets.button, 0)
                     .as<wux::FrameworkElement>();
    UpdateWidgetsSource(widgets, panel);

    widgets.buttonX = position.X;
    PlaceWidgetsMirror(state, panel);

    // Hide it below only once the mirror is ready.
    SetOriginalWidgetsHidden(widgets.button);
}

// A failure here only disables this feature; the tray is not affected.
void SyncWidgets(HWND hWnd) noexcept {
    try {
        UpdateWidgets(*g_state);
    } catch (...) {
        ReleaseWidgetsButton(*g_state);
        if (++g_state->widgets.failures >= kWidgetsMaxFailures) {
            KillTimer(hWnd, kTimerWidgets);
        }
    }
}

void DestroyWidgets(BarState& state) noexcept {
    ReleaseWidgetsButton(state);

    WidgetsMirror& widgets = state.widgets;
    widgets.entered.revoke();
    widgets.exited.revoke();
    widgets.pressed.revoke();
    widgets.released.revoke();
    widgets.canceled.revoke();
    widgets.tapped.revoke();
    try {
        if (widgets.host) {
            wuxh::ElementCompositionPreview::SetElementChildVisual(widgets.host,
                                                                   nullptr);
        }
    } catch (...) {
    }
}

////////////////////////////////////////////////////////////////////////////////
// Bottom taskbar height
//
// Only the normal size (48) changes. The new height is set directly on the
// TaskbarFrame, where taskbar.dll takes the window height from, and
// GetFrameSize keeps it when Windows recalculates. If the window does not
// follow, everything reverts to 48.

std::atomic<bool> g_tallTaskbar{false};
// Taskbar thread only.
bool g_resizingTaskbar = false;

using TaskbarConfiguration_GetFrameSize_t = double(WINAPI*)(int size);
TaskbarConfiguration_GetFrameSize_t TaskbarConfiguration_GetFrameSize_Original;

using TrayUI_GetMinSize_t = void(WINAPI*)(void* pThis,
                                          HMONITOR monitor,
                                          SIZE* size);
TrayUI_GetMinSize_t TrayUI_GetMinSize_Original;

using TrayUI_StuckTrayChange_t = void(WINAPI*)(void* pThis);
TrayUI_StuckTrayChange_t TrayUI_StuckTrayChange_Original;

using TrayUI_HandleSettingChange_t = void(WINAPI*)(void* pThis,
                                                   HWND hWnd,
                                                   UINT msg,
                                                   WPARAM wParam,
                                                   LPARAM lParam);
TrayUI_HandleSettingChange_t TrayUI_HandleSettingChange_Original;

double WINAPI TaskbarConfiguration_GetFrameSize_Hook(int size) {
    // 1 is the normal size (TaskbarSize).
    if (size == 1 && g_tallTaskbar) {
        return kDockTaskbarHeight;
    }
    return TaskbarConfiguration_GetFrameSize_Original(size);
}

void WINAPI TrayUI_GetMinSize_Hook(void* pThis,
                                   HMONITOR monitor,
                                   SIZE* size) {
    TrayUI_GetMinSize_Original(pThis, monitor, size);
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    if (g_tallTaskbar &&
        size->cy == MulDiv(static_cast<int>(kNativeTaskbarHeight), dpiY, 96)) {
        size->cy = MulDiv(static_cast<int>(kDockTaskbarHeight), dpiY, 96);
    }
}

void WINAPI TrayUI_HandleSettingChange_Hook(void* pThis,
                                            HWND hWnd,
                                            UINT msg,
                                            WPARAM wParam,
                                            LPARAM lParam) {
    TrayUI_HandleSettingChange_Original(pThis, hWnd, msg, wParam, lParam);
    if (g_resizingTaskbar) {
        TrayUI_StuckTrayChange_Original(pThis);
    }
}

bool CanResizeTaskbar() {
    return TaskbarConfiguration_GetFrameSize_Original &&
           TrayUI_GetMinSize_Original && TrayUI_StuckTrayChange_Original &&
           TrayUI_HandleSettingChange_Original;
}

bool HasTaskbarHeight(HWND window, double height) {
    RECT rect{};
    return GetWindowRect(window, &rect) &&
           rect.bottom - rect.top == MulDiv(static_cast<int>(height),
                                            GetDpiForWindow(window), 96);
}

// Makes the taskbar read the height again and resize its windows.
void RefreshTaskbarSize() {
    constexpr WPARAM kSpiSetLogicalDpiOverride = 0x009F;
    g_resizingTaskbar = true;
    SendMessageW(g_taskbarWnd, WM_SETTINGCHANGE, kSpiSetLogicalDpiOverride, 0);
    g_resizingTaskbar = false;
}

////////////////////////////////////////////////////////////////////////////////
// Floating taskbar
//
// The background (BackgroundFill) gets vertical margins and is clipped to a
// rounded rectangle as wide as the content, with a border in the color of the
// native top line (BackgroundStroke, which is made invisible). Every changed
// value is saved and restored.
//
// Horizontal centering is left to Windows: shifting the content to correct it
// made the taskbar jump while the icons were being rearranged. The Widgets
// button gets its own shift only when it is not mirrored. TaskbarFrameRepeater
// must not get a RenderTransform: Windows animates the TransformMatrix of its
// Visual when collapsing and showing the taskbar, and XAML would overwrite that
// animation.

using SetWindowRgn_t = decltype(&SetWindowRgn);
SetWindowRgn_t SetWindowRgn_Original;

// The mouse only reaches the taskbar where it is drawn: its window region is cut
// to the current width of the background, so the rest of the screen edge neither
// reveals it nor blocks clicks. Only the horizontal span is ours; the rows are
// whatever Explorer set.
HRGN CreateDockRegion(Dock const& dock) {
    RECT rect{dock.regionLeft, 0, dock.regionRight, SHRT_MAX};
    if (dock.hasNativeRegion) {
        RECT native = dock.nativeRegion;
        rect.left = std::max(rect.left, native.left);
        rect.right = std::min(rect.right, native.right);
        rect.top = native.top;
        rect.bottom = native.bottom;
    }
    return CreateRectRgnIndirect(&rect);
}

void ApplyDockRegion(Dock& dock, int left, int right) {
    if (!SetWindowRgn_Original || right <= left ||
        (left == dock.regionLeft && right == dock.regionRight)) {
        return;
    }
    if (dock.regionRight == 0) {
        int kind = GetWindowRgnBox(dock.window, &dock.nativeRegion);
        dock.hasNativeRegion = kind != ERROR;
    }
    dock.regionLeft = left;
    dock.regionRight = right;
    SetWindowRgn_Original(dock.window, CreateDockRegion(dock), TRUE);
}

void RestoreDockRegion(Dock& dock) noexcept {
    if (std::exchange(dock.regionRight, 0) == 0) {
        return;
    }
    dock.regionLeft = 0;
    SetWindowRgn_Original(dock.window,
                          dock.hasNativeRegion
                              ? CreateRectRgnIndirect(&dock.nativeRegion)
                              : nullptr,
                          TRUE);
}

void SaveValue(Dock& dock,
               wux::DependencyObject const& object,
               wux::DependencyProperty const& property) {
    for (auto const& saved : dock.saved) {
        if (saved.object == object && saved.property == property) {
            return;
        }
    }
    dock.saved.push_back({object, property, object.ReadLocalValue(property)});
}

void SetShift(Dock& dock, wux::UIElement const& element, double x, double y) {
    wuxm::TranslateTransform transform{nullptr};
    for (auto const& shift : dock.shifts) {
        if (shift.element == element) {
            transform = shift.transform;
            break;
        }
    }
    if (!transform) {
        SaveValue(dock, element, wux::UIElement::RenderTransformProperty());
        transform = wuxm::TranslateTransform();
        dock.shifts.push_back({element, transform});
    }
    if (element.RenderTransform() != transform) {
        element.RenderTransform(transform);
    }
    if (transform.X() != x) {
        transform.X(x);
    }
    if (transform.Y() != y) {
        transform.Y(y);
    }
}

double XRelativeTo(wux::UIElement const& element, wux::UIElement const& other) {
    return element.TransformToVisual(other).TransformPoint({0, 0}).X;
}

bool IsShown(wux::FrameworkElement const& element) {
    return element && element.Visibility() == wux::Visibility::Visible &&
           element.ActualWidth() > 0;
}

bool IsDescendantOf(wux::DependencyObject const& element,
                    wux::DependencyObject const& ancestor) {
    for (wux::DependencyObject parent = element; parent;
         parent = wuxm::VisualTreeHelper::GetParent(parent)) {
        if (parent == ancestor) {
            return true;
        }
    }
    return false;
}

void SetHeight(wux::FrameworkElement const& element, double height) {
    if (element.Height() != height) {
        element.Height(height);
    }
}

// The Grid containing the TaskbarFrame, if it has a fixed height, follows it.
void SetFrameHeight(Dock& dock, double height) {
    SetHeight(dock.frame, height);
    auto parent = wuxm::VisualTreeHelper::GetParent(dock.frame)
                      .try_as<wux::FrameworkElement>();
    if (parent && parent.Height() > 0) {
        SetHeight(parent, height);
    }
}

void ApplyDockHeight(Dock& dock) {
    // The buttons keep the native height, centered.
    if (dock.repeater.Height() != kNativeTaskbarHeight) {
        SaveValue(dock, dock.repeater,
                  wux::FrameworkElement::HeightProperty());
        dock.repeater.Height(kNativeTaskbarHeight);
    }
    if (dock.frame.MaxHeight() < kDockTaskbarHeight) {
        SaveValue(dock, dock.frame,
                  wux::FrameworkElement::MaxHeightProperty());
        dock.frame.MaxHeight(kDockTaskbarHeight);
    }
    dock.tall = true;
    SetFrameHeight(dock, kDockTaskbarHeight);
}

// The native value is fixed; one read from the element could already be ours.
void RestoreDockHeight(Dock& dock) noexcept {
    if (!std::exchange(dock.tall, false)) {
        return;
    }
    try {
        SetFrameHeight(dock, kNativeTaskbarHeight);
    } catch (...) {
    }
}

// On collapse, Windows slides the icons (the repeater's TransformMatrix) but
// only clips the background from the top, which would eat the rounded border.
// The clip is removed, keeping its animation intact for restoring, and the
// background follows the icons' slide instead.
void SyncDockSlide(Dock& dock) {
    // Windows may recreate the clip (position or template change).
    for (wux::DependencyObject current = dock.fill; current;
         current = wuxm::VisualTreeHelper::GetParent(current)) {
        auto element = current.as<wux::UIElement>();
        auto visual =
            wuxh::ElementCompositionPreview::GetElementVisual(element);
        if (auto clip = visual.Clip(); clip && clip != dock.shape.clip) {
            dock.clips.emplace_back(visual, clip);
            visual.Clip(nullptr);
        }
        if (winrt::get_class_name(current) == L"Taskbar.TaskbarBackground") {
            break;
        }
    }

    if (dock.slide) {
        return;
    }
    auto visual =
        wuxh::ElementCompositionPreview::GetElementVisual(dock.fill);
    auto animation = visual.Compositor().CreateExpressionAnimation(
        L"Matrix4x4.CreateFromTranslation("
        L"Vector3(0, icons.TransformMatrix._42, 0))");
    animation.SetReferenceParameter(
        L"icons",
        wuxh::ElementCompositionPreview::GetElementVisual(dock.repeater));
    visual.StartAnimation(L"TransformMatrix", animation);
    dock.slide = visual;
}

void RestoreDockSlide(Dock& dock) noexcept {
    try {
        if (auto visual = std::exchange(dock.slide, nullptr)) {
            visual.StopAnimation(L"TransformMatrix");
            visual.TransformMatrix(wf::Numerics::float4x4::identity());
        }
        // Last to first, so the oldest saved clip of each visual wins.
        for (auto it = dock.clips.rbegin(); it != dock.clips.rend(); ++it) {
            it->first.Clip(it->second);
        }
        dock.clips.clear();
    } catch (...) {
    }
}

// Removed from drawing and mouse input without leaving the Windows layout.
void HideOnDock(Dock& dock, wux::FrameworkElement const& element) {
    SaveValue(dock, element, wux::UIElement::IsHitTestVisibleProperty());
    if (std::find(dock.hidden.begin(), dock.hidden.end(), element) ==
        dock.hidden.end()) {
        dock.hidden.push_back(element);
    }
    wuxh::ElementCompositionPreview::GetElementVisual(element).IsVisible(false);
    element.IsHitTestVisible(false);
}

// Leftmost and rightmost edges of the buttons, which must not be empty.
std::pair<float, float> DockExtent(std::vector<DockItem> const& items) {
    float left = items.front().x;
    float right = left;
    for (auto const& item : items) {
        left = std::min(left, item.x);
        right = std::max(right, item.x + item.width);
    }
    return {left, right};
}

const DockItem* FindDockItem(std::vector<DockItem> const& items,
                             wux::FrameworkElement const& element) {
    for (auto const& item : items) {
        if (item.element == element) {
            return &item;
        }
    }
    return nullptr;
}

bool SameDockItems(std::vector<DockItem> const& a,
                   std::vector<DockItem> const& b) {
    return a.size() == b.size() &&
           std::all_of(a.begin(), a.end(), [&b](DockItem const& item) {
               auto other = FindDockItem(b, item.element);
               return other && std::abs(other->x - item.x) <= 0.5f &&
                      std::abs(other->width - item.width) <= 0.5f;
           });
}

// Nests Min or Max, which take only two arguments, as a balanced tree.
std::wstring NestExpression(std::wstring const& function,
                            std::vector<std::wstring> terms) {
    while (terms.size() > 1) {
        size_t next = 0;
        for (size_t i = 0; i < terms.size(); i += 2) {
            terms[next++] = i + 1 < terms.size()
                                ? function + L"(" + terms[i] + L", " +
                                      terms[i + 1] + L")"
                                : std::move(terms[i]);
        }
        terms.resize(next);
    }
    return terms.front();
}

// Ties the ends of the background to the Visual offsets of the buttons. Windows
// moves them with implicit animations, which only the compositor can see. A
// button that appears or disappears at an end has no movement to follow, so its
// width is added or removed at the pace of the button that travels farthest.
void AnimateDockEnds(Dock& dock,
                     std::vector<DockItem> items,
                     float origin,
                     float widgetsWidth) {
    DockShape& shape = dock.shape;
    float padding = static_cast<float>(kDockPadding);
    auto [newMin, newMax] = DockExtent(items);
    float left = newMin - padding - widgetsWidth;
    float right = newMax + padding;

    // Buttons present before and after the change, at both positions.
    std::vector<DockItem> kept;
    std::vector<DockItem> before;
    DockItem lead;
    float travel = 0;
    for (auto const& item : items) {
        if (auto old = FindDockItem(shape.items, item.element)) {
            kept.push_back(item);
            before.push_back({item.element, old->x, item.width});
            if (std::abs(item.x - old->x) > std::max(travel, 1.0f)) {
                travel = std::abs(item.x - old->x);
                lead = item;
            }
        }
    }

    // How far each end reaches beyond the kept buttons, before and after. With
    // none kept (first placement), the background is just placed.
    float leftExtra0 = 0, leftExtra1 = 0, rightExtra0 = 0, rightExtra1 = 0;
    if (kept.empty()) {
        kept = items;
    } else {
        auto [oldMin, oldMax] = DockExtent(shape.items);
        auto [beforeMin, beforeMax] = DockExtent(before);
        auto [keptMin, keptMax] = DockExtent(kept);
        leftExtra0 = beforeMin - oldMin;
        leftExtra1 = keptMin - newMin;
        rightExtra0 = oldMax - beforeMax;
        rightExtra1 = newMax - keptMax;
    }

    if (shape.items.empty()) {
        shape.heldLeft = left;
        shape.heldRight = right;
    } else {
        shape.heldLeft = std::min(shape.heldLeft, left);
        shape.heldRight = std::max(shape.heldRight, right);
    }

    auto compositor = shape.ends.Compositor();
    std::wstring progress = L"ends.t";
    if (lead.element) {
        progress =
            L"Clamp(1 - Abs(rep.Offset.X + lead.Offset.X - goal) / travel, "
            L"0, 1)";
    } else {
        // No button moves: nothing of Windows' to follow.
        auto timer = compositor.CreateScalarKeyFrameAnimation();
        timer.InsertKeyFrame(
            1, 1,
            compositor.CreateCubicBezierEasingFunction({0.33f, 1.0f},
                                                       {0.68f, 1.0f}));
        timer.Duration(std::chrono::milliseconds(kDockGlideMs));
        if (leftExtra1 + rightExtra1 < leftExtra0 + rightExtra0) {
            timer.DelayTime(std::chrono::milliseconds(kDockShrinkHoldMs));
        }
        shape.ends.InsertScalar(L"t", 0);
        shape.ends.StartAnimation(L"t", timer);
    }

    std::vector<std::wstring> lefts;
    std::vector<std::wstring> rights;
    for (size_t i = 0; i < kept.size(); i++) {
        auto index = std::to_wstring(i);
        lefts.push_back(L"b" + index + L".Offset.X");
        rights.push_back(L"(b" + index + L".Offset.X + w" + index + L")");
    }

    auto repeater =
        wuxh::ElementCompositionPreview::GetElementVisual(dock.repeater);
    auto animate = [&](PCWSTR property, std::wstring const& expression,
                       float extra0, float extra1, float inset, float limit) {
        auto animation = compositor.CreateExpressionAnimation(expression);
        animation.SetReferenceParameter(L"ends", shape.ends);
        animation.SetReferenceParameter(L"rep", repeater);
        for (size_t i = 0; i < kept.size(); i++) {
            auto index = std::to_wstring(i);
            animation.SetReferenceParameter(
                L"b" + index,
                wuxh::ElementCompositionPreview::GetElementVisual(
                    kept[i].element));
            animation.SetScalarParameter(L"w" + index, kept[i].width);
        }
        if (lead.element) {
            animation.SetReferenceParameter(
                L"lead", wuxh::ElementCompositionPreview::GetElementVisual(
                             lead.element));
            animation.SetScalarParameter(L"goal", lead.x - origin);
            animation.SetScalarParameter(L"travel", travel);
        }
        animation.SetScalarParameter(L"origin", origin);
        animation.SetScalarParameter(L"extra0", extra0);
        animation.SetScalarParameter(L"extra1", extra1);
        animation.SetScalarParameter(L"inset", inset);
        animation.SetScalarParameter(L"limit", limit);
        shape.ends.StartAnimation(property, animation);
    };
    std::wstring extra = L"(extra0 + (extra1 - extra0) * " + progress + L")";
    // The limits keep a stray offset from stretching the background.
    animate(L"left",
            L"Max(origin + rep.Offset.X + " + NestExpression(L"Min", lefts) +
                L" - " + extra + L" - inset, limit)",
            leftExtra0, leftExtra1, padding + widgetsWidth, shape.heldLeft);
    animate(L"right",
            L"Min(origin + rep.Offset.X + " + NestExpression(L"Max", rights) +
                L" + " + extra + L" + inset, limit)",
            rightExtra0, rightExtra1, padding, shape.heldRight);

    shape.items = std::move(items);
    shape.origin = origin;
    shape.widgetsWidth = widgetsWidth;
    shape.left = left;
    shape.right = right;
    shape.changed = GetTickCount64();
}

DockShape CreateDockShape(wuc::Compositor const& compositor) {
    DockShape shape;
    shape.ends = compositor.CreatePropertySet();
    for (PCWSTR name : {L"left", L"right", L"height"}) {
        shape.ends.InsertScalar(name, 0);
    }

    auto createRectangle = [&](float radius, PCWSTR offset, PCWSTR size) {
        auto geometry = compositor.CreateRoundedRectangleGeometry();
        geometry.CornerRadius({radius, radius});
        auto animation = compositor.CreateExpressionAnimation(offset);
        animation.SetReferenceParameter(L"ends", shape.ends);
        geometry.StartAnimation(L"Offset", animation);
        animation.Expression(size);
        geometry.StartAnimation(L"Size", animation);
        return geometry;
    };
    shape.clip = compositor.CreateGeometricClip(createRectangle(
        static_cast<float>(kDockRadius), L"Vector2(ends.left, 0)",
        L"Vector2(Max(ends.right - ends.left, 0), ends.height)"));

    // The stroke is centered on its line: inset by half to stay inside the clip.
    auto line = compositor.CreateSpriteShape(createRectangle(
        static_cast<float>(kDockRadius - 0.5),
        L"Vector2(ends.left + 0.5, 0.5)",
        L"Vector2(Max(ends.right - ends.left - 1, 0), "
        L"Max(ends.height - 1, 0))"));
    shape.brush = compositor.CreateColorBrush();
    line.StrokeBrush(shape.brush);
    line.StrokeThickness(1);
    shape.border = compositor.CreateShapeVisual();
    shape.border.Shapes().Append(line);
    return shape;
}

// Clips BackgroundFill to the floating shape around `items` and draws its
// border. The border is a child of the same Visual, so it follows the slide.
void SyncDockShape(Dock& dock,
                   std::vector<DockItem> items,
                   float origin,
                   float widgetsWidth,
                   float width,
                   float height) {
    auto visual =
        wuxh::ElementCompositionPreview::GetElementVisual(dock.fill);
    DockShape& shape = dock.shape;
    if (!shape.clip) {
        auto created = CreateDockShape(visual.Compositor());
        wuxh::ElementCompositionPreview::SetElementChildVisual(dock.fill,
                                                               created.border);
        shape = std::move(created);
    }
    if (visual.Clip() != shape.clip) {
        visual.Clip(shape.clip);
    }
    shape.ends.InsertScalar(L"height", height);
    shape.border.Size({width, height});

    // The brush changes with the theme; follow the native line's.
    winrt::Windows::UI::Color color{};
    if (auto solid = dock.stroke.Fill().try_as<wuxm::SolidColorBrush>()) {
        color = solid.Color();
        color.A = static_cast<uint8_t>(color.A * solid.Opacity());
    }
    if (shape.brush.Color() != color) {
        shape.brush.Color(color);
    }

    if (GetTickCount64() - shape.changed >= kDockSettleMs) {
        shape.heldLeft = shape.left;
        shape.heldRight = shape.right;
    }
    if (!SameDockItems(shape.items, items) ||
        std::abs(shape.origin - origin) > 0.5f ||
        std::abs(shape.widgetsWidth - widgetsWidth) > 0.5f) {
        AnimateDockEnds(dock, std::move(items), origin, widgetsWidth);
    }
}

void RestoreDockShape(Dock& dock) noexcept {
    try {
        DockShape shape = std::exchange(dock.shape, {});
        if (!shape.clip) {
            return;
        }
        auto visual =
            wuxh::ElementCompositionPreview::GetElementVisual(dock.fill);
        if (visual.Clip() == shape.clip) {
            visual.Clip(nullptr);
        }
        wuxh::ElementCompositionPreview::SetElementChildVisual(dock.fill,
                                                               nullptr);
        shape.ends.StopAnimation(L"left");
        shape.ends.StopAnimation(L"right");
        shape.ends.StopAnimation(L"t");
    } catch (...) {
    }
}

void UpdateDock(Dock& dock) {
    if (g_tallTaskbar) {
        ApplyDockHeight(dock);
    }
    auto host = wuxm::VisualTreeHelper::GetParent(dock.fill)
                    .as<wux::FrameworkElement>();
    double width = host.ActualWidth();
    double height = host.ActualHeight();
    if (!(width > 0) || !(height > 0)) {
        return;
    }

    // Secondary taskbars keep only Start, search and apps.
    if (dock.tray) {
        HideOnDock(dock, dock.tray);
    }

    // Everything below is in BackgroundFill coordinates, before the RootGrid's
    // shift.
    double fillX = XRelativeTo(dock.fill, host);
    double repeaterX = XRelativeTo(dock.repeater, host) - fillX;

    std::vector<DockItem> items;
    wux::FrameworkElement widgets{nullptr};
    double widgetsX = 0;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(dock.repeater);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(dock.repeater, i)
                         .try_as<wux::FrameworkElement>();
        if (!IsShown(child)) {
            continue;
        }
        // Layout position, the target of the Visual's Offset.
        auto offset = child.ActualOffset();
        double x = offset.x;
        // Recycled items are parked far off screen.
        if (x < -1000 || x > width + 100 || offset.y < -1000) {
            continue;
        }
        auto className = winrt::get_class_name(child);
        if (className == L"Taskbar.TaskbarExtensionElement") {
            continue;
        }
        if (className == L"Taskbar.AugmentedEntryPointButton") {
            // On the primary taskbar the original is already invisible
            // (mirrored at the top), unless the mirror was disabled after
            // repeated failures.
            if (!dock.primary) {
                HideOnDock(dock, child);
            } else if (g_state->widgets.failures >= kWidgetsMaxFailures) {
                widgets = child;
                widgetsX = x;
            }
            continue;
        }
        items.push_back({child, static_cast<float>(repeaterX + x),
                         static_cast<float>(child.ActualWidth())});
    }
    if (items.empty()) {
        return;
    }

    double widgetsWidth = widgets ? widgets.ActualWidth() : 0;
    double left = DockExtent(items).first - widgetsWidth - kDockPadding;
    constexpr double kShiftY = (kDockTopGap - kDockBottomGap) / 2;

    SetShift(dock, dock.root, 0, kShiftY);
    if (widgets) {
        SetShift(dock, widgets,
                 std::round(left + kDockPadding - (repeaterX + widgetsX)),
                 0);
    }
    // Compensate for the RootGrid's vertical shift. The width is left whole and
    // clipped, so that no layout pass is needed while the ends move.
    wux::Thickness margin{0, kDockTopGap - kShiftY, 0,
                          kDockBottomGap + kShiftY};
    if (dock.fill.Margin() != margin) {
        SaveValue(dock, dock.fill, wux::FrameworkElement::MarginProperty());
        dock.fill.Margin(margin);
    }

    if (dock.stroke.Opacity() != 0) {
        SaveValue(dock, dock.stroke, wux::UIElement::OpacityProperty());
        dock.stroke.Opacity(0);
    }
    SyncDockSlide(dock);
    SyncDockShape(
        dock, std::move(items),
        static_cast<float>(repeaterX - dock.repeater.ActualOffset().x),
        static_cast<float>(widgetsWidth), static_cast<float>(width),
        static_cast<float>(
            std::max(height - kDockTopGap - kDockBottomGap, 0.0)));

    double x = host.TransformToVisual(nullptr)
                   .TransformPoint(
                       {static_cast<float>(fillX) + dock.shape.heldLeft, 0})
                   .X;
    double scale = GetDpiForWindow(dock.window) / 96.0;
    ApplyDockRegion(
        dock, static_cast<int>(std::floor(x * scale)),
        static_cast<int>(std::ceil(
            (x + dock.shape.heldRight - dock.shape.heldLeft) * scale)));
}

void RestoreDock(Dock& dock) noexcept {
    dock.layout.revoke();
    RestoreDockRegion(dock);
    RestoreDockShape(dock);
    RestoreDockSlide(dock);
    for (auto const& element : dock.hidden) {
        try {
            wuxh::ElementCompositionPreview::GetElementVisual(element)
                .IsVisible(true);
        } catch (...) {
        }
    }
    dock.hidden.clear();
    for (auto it = dock.saved.rbegin(); it != dock.saved.rend(); ++it) {
        try {
            if (!it->value ||
                it->value == wux::DependencyProperty::UnsetValue()) {
                it->object.ClearValue(it->property);
            } else {
                it->object.SetValue(it->property, it->value);
            }
        } catch (...) {
        }
    }
    dock.saved.clear();
    dock.shifts.clear();
    RestoreDockHeight(dock);
}

void DisableTallTaskbar(BarState& state) noexcept {
    if (!g_tallTaskbar.exchange(false)) {
        return;
    }
    for (auto& dock : state.docks) {
        RestoreDockHeight(*dock);
    }
    RefreshTaskbarSize();
}

void SyncTaskbarHeight(BarState& state) {
    HWND taskbar = g_taskbarWnd;
    bool primaryDock =
        std::any_of(state.docks.begin(), state.docks.end(),
                    [](auto const& dock) { return dock->primary; });
    if (!g_tallTaskbar) {
        if (state.resizeFailed || !primaryDock || !CanResizeTaskbar() ||
            !HasTaskbarHeight(taskbar, kNativeTaskbarHeight)) {
            return;
        }
        g_tallTaskbar = true;
        state.resizeAttempts = 0;
        for (auto& dock : state.docks) {
            ApplyDockHeight(*dock);
        }
        RefreshTaskbarSize();
    }

    if (HasTaskbarHeight(taskbar, kDockTaskbarHeight)) {
        state.resizeAttempts = 0;
    } else if (++state.resizeAttempts < kDockMaxResizeAttempts) {
        RefreshTaskbarSize();
    } else {
        Wh_Log(L"Taskbar did not resize, giving up");
        state.resizeFailed = true;
        DisableTallTaskbar(state);
    }
}

void DestroyDocks(BarState& state) noexcept {
    bool tall = g_tallTaskbar.exchange(false);
    for (auto& dock : state.docks) {
        RestoreDock(*dock);
    }
    if (tall) {
        RefreshTaskbarSize();
    }
    state.docks.clear();
}

void OnDockLayout(HWND window) noexcept {
    if (!g_state || g_unloading) {
        return;
    }
    for (auto& dock : g_state->docks) {
        if (dock->window == window && dock->failures < kDockMaxFailures) {
            try {
                UpdateDock(*dock);
            } catch (...) {
                dock->failures++;
                Wh_Log(L"Dock layout update failed");
            }
        }
    }
}

int& DockAttempts(BarState& state, HWND window) {
    for (auto& entry : state.dockAttempts) {
        if (entry.first == window) {
            return entry.second;
        }
    }
    return state.dockAttempts.emplace_back(window, 0).second;
}

void CreateDock(BarState& state, HWND window, bool primary) {
    auto xamlRoot = GetTaskbarXamlRoot(window);
    auto content = xamlRoot ? xamlRoot.Content().try_as<wux::FrameworkElement>()
                            : wux::FrameworkElement{nullptr};
    if (!content) {
        Wh_Log(L"Dock: taskbar XAML content not found");
        return;
    }
    auto frame = winrt::get_class_name(content) == L"Taskbar.TaskbarFrame"
                     ? content
                     : FindDescendantByClass(content, L"Taskbar.TaskbarFrame", 6);
    if (!frame || !frame.IsLoaded()) {
        Wh_Log(L"Dock: TaskbarFrame not ready");
        return;
    }

    auto byName = [](wux::DependencyObject const& parent, PCWSTR name) {
        return FindDescendant(
            parent,
            [name](wux::FrameworkElement const& element) {
                return element.Name() == name;
            },
            6);
    };
    // There is another TaskbarBackground, used by the previews: leave it alone.
    auto background = FindDescendant(
        frame,
        [](wux::FrameworkElement const& element) {
            return winrt::get_class_name(element) ==
                       L"Taskbar.TaskbarBackground" &&
                   element.Name() != L"HoverFlyoutBackgroundControl";
        },
        4);
    auto fill = background ? byName(background, L"BackgroundFill")
                           : wux::FrameworkElement{nullptr};
    auto stroke = background ? byName(background, L"BackgroundStroke")
                             : wux::FrameworkElement{nullptr};

    auto dock = std::make_unique<Dock>();
    dock->window = window;
    dock->primary = primary;
    dock->content = content;
    dock->frame = frame;
    dock->root = byName(frame, L"RootGrid");
    dock->repeater = byName(frame, L"TaskbarFrameRepeater");
    dock->fill = fill ? fill.try_as<wux::Shapes::Rectangle>()
                      : wux::Shapes::Rectangle{nullptr};
    dock->stroke = stroke ? stroke.try_as<wux::Shapes::Shape>()
                          : wux::Shapes::Shape{nullptr};
    if (!dock->root || !dock->repeater || !dock->fill || !dock->stroke ||
        !dock->stroke.Fill() || !IsDescendantOf(dock->repeater, dock->root) ||
        !IsDescendantOf(dock->fill, dock->root)) {
        Wh_Log(L"Dock: expected taskbar elements not found");
        return;
    }

    Dock& added = *state.docks.emplace_back(std::move(dock));

    // With a narrower background, the gaps must still receive the pointer, or
    // auto-hide would think it left the taskbar.
    if (auto panel = added.root.try_as<wuxc::Panel>();
        panel && !panel.Background()) {
        SaveValue(added, panel, wuxc::Panel::BackgroundProperty());
        panel.Background(
            wuxm::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));
    }
    added.layout = frame.LayoutUpdated(
        winrt::auto_revoke,
        [window](auto&&, auto&&) { OnDockLayout(window); });
}

// The primary taskbar and the secondary ones. Taskbar thread only.
std::vector<HWND> FindTaskbarWindows() {
    std::vector<HWND> windows{g_taskbarWnd.load()};
    HWND window = nullptr;
    while ((window = FindWindowExW(nullptr, window, L"Shell_SecondaryTrayWnd",
                                   nullptr))) {
        if (GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId()) {
            windows.push_back(window);
        }
    }
    return windows;
}

// Creates, updates and discards the floating taskbars. Monitors connected later
// are picked up on the next tick. Failures here do not affect the rest of the
// mod.
void SyncDocks() noexcept {
    if (!g_state || g_unloading) {
        return;
    }
    BarState& state = *g_state;

    try {
        std::erase_if(state.docks, [&](std::unique_ptr<Dock> const& dock) {
            bool gone = !IsWindow(dock->window) || !dock->frame.IsLoaded();
            bool broken = dock->failures >= kDockMaxFailures;
            if (!gone && !broken) {
                return false;
            }
            RestoreDock(*dock);
            if (broken) {
                Wh_Log(L"Dock disabled after repeated failures");
                DockAttempts(state, dock->window) = kDockMaxAttempts;
                if (dock->primary) {
                    state.resizeFailed = true;
                }
            }
            return true;
        });
        std::erase_if(state.dockAttempts, [](auto const& entry) {
            return !IsWindow(entry.first);
        });
        std::erase_if(state.coordinators, [](auto const& entry) {
            return !IsWindow(entry.first);
        });

        for (HWND taskbar : FindTaskbarWindows()) {
            bool exists = std::any_of(
                state.docks.begin(), state.docks.end(),
                [&](auto const& dock) { return dock->window == taskbar; });
            if (exists || DockAttempts(state, taskbar) >= kDockMaxAttempts) {
                continue;
            }
            DockAttempts(state, taskbar)++;
            try {
                CreateDock(state, taskbar, taskbar == g_taskbarWnd);
            } catch (...) {
                Wh_Log(L"Dock creation failed");
            }
        }

        for (auto& dock : state.docks) {
            try {
                if (!dock->primary && !(dock->tray && dock->tray.IsLoaded())) {
                    auto tray =
                        FindDescendantByClass(dock->content, kTrayFrameClass);
                    // Move the content: the SystemTrayFrame itself has system
                    // transform animations.
                    dock->tray =
                        tray && wuxm::VisualTreeHelper::GetChildrenCount(tray)
                            ? wuxm::VisualTreeHelper::GetChild(tray, 0)
                                  .try_as<wux::FrameworkElement>()
                            : wux::FrameworkElement{nullptr};
                }
                UpdateDock(*dock);
                dock->failures = 0;
                DockAttempts(state, dock->window) = 0;
            } catch (...) {
                dock->failures++;
                Wh_Log(L"Dock update failed");
            }
        }
        if (state.resizeFailed) {
            DisableTallTaskbar(state);
        }
        SyncTaskbarHeight(state);
    } catch (...) {
        Wh_Log(L"Dock sync failed");
    }
}

////////////////////////////////////////////////////////////////////////////////
// Empty desktop

// Windows of the desktop and of the shell UI, which are not open apps.
bool IsShellSurface(HWND hWnd) {
    WCHAR className[64]{};
    GetClassNameW(hWnd, className, ARRAYSIZE(className));
    for (PCWSTR ignored :
         {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
          L"TopLevelWindowForOverflowXamlIsland",
          L"XamlExplorerHostIslandWindow", L"Xaml_WindowedPopupClass",
          L"Microsoft.UI.Content.PopupWindowSiteBridge", L"#32768"}) {
        if (!wcscmp(className, ignored)) {
            return true;
        }
    }

    std::wstring process = GetWindowProcessName(hWnd);
    for (PCWSTR ignored :
         {L"StartMenuExperienceHost.exe", L"SearchHost.exe", L"SearchApp.exe",
          L"ShellExperienceHost.exe", L"ShellHost.exe", L"TextInputHost.exe",
          L"Widgets.exe", L"WidgetBoard.exe"}) {
        if (!_wcsicmp(process.c_str(), ignored)) {
            return true;
        }
    }
    return false;
}

// Monitors with at least one visible app window.
std::vector<HMONITOR> FindOccupiedMonitors() {
    std::vector<HMONITOR> monitors;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& found = *reinterpret_cast<std::vector<HMONITOR>*>(lParam);
            if (!IsWindowVisible(hWnd) || IsIconic(hWnd)) {
                return TRUE;
            }
            LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
            // Tool windows and overlays that let the mouse through.
            if ((style & (WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT)) ||
                ((style & WS_EX_NOACTIVATE) && !(style & WS_EX_APPWINDOW))) {
                return TRUE;
            }
            DWORD cloaked = 0;
            RECT rect{};
            if (FAILED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                             sizeof(cloaked))) ||
                cloaked || !GetWindowRect(hWnd, &rect) || IsRectEmpty(&rect)) {
                return TRUE;
            }
            HMONITOR monitor =
                MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL);
            // The process query is the costly part: skip it when it cannot
            // change the answer.
            if (monitor &&
                std::find(found.begin(), found.end(), monitor) == found.end() &&
                !IsShellSurface(hWnd)) {
                found.push_back(monitor);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&monitors));
    return monitors;
}

// Returns false if no coordinator has been seen for this taskbar yet.
bool ReevaluateTaskbar(BarState const& state, HWND taskbar) {
    void* coordinator = taskbar == g_taskbarWnd ? g_viewCoordinator : nullptr;
    for (auto const& entry : state.coordinators) {
        if (entry.first == taskbar) {
            coordinator = entry.second;
        }
    }
    if (!coordinator || !ViewCoordinator_UpdateIsExpanded_Original ||
        !IsWindow(taskbar)) {
        return false;
    }
    ViewCoordinator_UpdateIsExpanded_Original(coordinator, taskbar,
                                              kReasonPointerOverChanged);
    return true;
}

void SetDesktopTaskbars(BarState& state, std::vector<HWND> taskbars) {
    if (taskbars == state.desktopTaskbars) {
        return;
    }
    // Stored first: the new decisions read it.
    auto previous =
        std::exchange(state.desktopTaskbars, std::move(taskbars));
    auto const current = state.desktopTaskbars;

    for (HWND taskbar : previous) {
        if (std::find(current.begin(), current.end(), taskbar) ==
            current.end()) {
            ReevaluateTaskbar(state, taskbar);
        }
    }
    bool unseen = false;
    for (HWND taskbar : current) {
        if (std::find(previous.begin(), previous.end(), taskbar) ==
                previous.end() &&
            !ReevaluateTaskbar(state, taskbar)) {
            unseen = true;
        }
    }
    // Windows has not asked for a decision yet, so there is nothing to call:
    // make the taskbar go through its settings again.
    if (unseen && CanResizeTaskbar()) {
        RefreshTaskbarSize();
    }
}

void SyncDesktop(BarState& state) noexcept {
    if (!g_showTaskbarOnDesktop) {
        return;
    }
    try {
        auto occupied = FindOccupiedMonitors();
        auto isEmpty = [&](HMONITOR monitor) {
            return std::find(occupied.begin(), occupied.end(), monitor) ==
                   occupied.end();
        };
        state.emptyDesktop =
            isEmpty(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY));

        std::vector<HWND> taskbars;
        // Empty until auto-hide is on, so that turning it on asks again.
        if (g_autoHideActive) {
            for (HWND taskbar : FindTaskbarWindows()) {
                RECT rect{};
                // A collapsed taskbar is mostly off screen: its top row still
                // tells the monitor.
                if (GetWindowRect(taskbar, &rect) &&
                    isEmpty(MonitorFromPoint(
                        {(rect.left + rect.right) / 2, rect.top},
                        MONITOR_DEFAULTTONEAREST))) {
                    taskbars.push_back(taskbar);
                }
            }
        }
        SetDesktopTaskbars(state, std::move(taskbars));
    } catch (...) {
    }
}

////////////////////////////////////////////////////////////////////////////////
// Auto-hidden top bar
//
// The content slides out of the window, whose region is then cut to the rows at
// the screen edge: it stays visible (Quick Settings checks that), lets the mouse
// through everywhere else and still notices it at the edge.

bool IsCursorAtTopEdge() {
    POINT point;
    MONITORINFO info{.cbSize = sizeof(info)};
    return GetCursorPos(&point) &&
           GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY),
                           &info) &&
           point.x >= info.rcMonitor.left && point.x < info.rcMonitor.right &&
           point.y >= info.rcMonitor.top &&
           point.y < info.rcMonitor.top + kTopBarStripPx;
}

// Is a panel that opens next to the top bar in the foreground?
bool IsTopPanelOpen() {
    HWND foreground = GetForegroundWindow();
    DWORD cloaked = 0;
    if (!foreground || !IsWindowVisible(foreground) ||
        (SUCCEEDED(DwmGetWindowAttribute(foreground, DWMWA_CLOAKED, &cloaked,
                                         sizeof(cloaked))) &&
         cloaked)) {
        return false;
    }
    WCHAR className[64]{};
    GetClassNameW(foreground, className, ARRAYSIZE(className));
    if (!wcscmp(className, L"TopLevelWindowForOverflowXamlIsland") ||
        IsNotificationCenterWindow(foreground)) {
        return true;
    }
    std::wstring process = GetWindowProcessName(foreground);
    PCWSTR name = process.c_str();
    return !_wcsicmp(name, L"ShellHost.exe") ||
           !_wcsicmp(name, L"Widgets.exe") ||
           !_wcsicmp(name, L"WidgetBoard.exe");
}

// Menus opened from the bar: ours and the tray's XAML popups, or the classic
// menu of a tray icon.
bool IsBarMenuOpen(BarState const& state) {
    HWND menu = FindWindowW(L"#32768", nullptr);
    if (menu && IsWindowVisible(menu)) {
        return true;
    }
    auto root = state.root.XamlRoot();
    if (!root) {
        return false;
    }
    for (auto const& popup :
         wuxm::VisualTreeHelper::GetOpenPopupsForXamlRoot(root)) {
        // Tooltips may outlive the pointer.
        if (!popup.Child().try_as<wuxc::ToolTip>()) {
            return true;
        }
    }
    return false;
}

// The remaining rows are taken from the island too, so that the mouse there
// reaches the bar's own window procedure and not XAML's child windows.
void ClipBar(HWND hWnd, HWND islandWnd, bool clipped) {
    auto setWindowRgn =
        SetWindowRgn_Original ? SetWindowRgn_Original : SetWindowRgn;
    setWindowRgn(
        hWnd,
        clipped ? CreateRectRgn(0, 0, SHRT_MAX, kTopBarStripPx) : nullptr,
        TRUE);
    setWindowRgn(
        islandWnd,
        clipped ? CreateRectRgn(0, kTopBarStripPx, SHRT_MAX, SHRT_MAX)
                : nullptr,
        TRUE);
}

void SlideTopBar(BarState& state, bool hide) {
    wuxh::ElementCompositionPreview::SetIsTranslationEnabled(state.root, true);
    auto visual =
        wuxh::ElementCompositionPreview::GetElementVisual(state.root);
    auto compositor = visual.Compositor();
    // Fluent accelerate and decelerate curves.
    auto easing = hide ? compositor.CreateCubicBezierEasingFunction(
                             {0.7f, 0.0f}, {1.0f, 0.5f})
                       : compositor.CreateCubicBezierEasingFunction(
                             {0.1f, 0.9f}, {0.2f, 1.0f});
    auto animation = compositor.CreateScalarKeyFrameAnimation();
    // No first key frame: an interrupted slide continues from where it is.
    animation.InsertKeyFrame(
        1.0f,
        hide ? -static_cast<float>(state.root.ActualHeight()) : 0.0f, easing);
    animation.Duration(
        std::chrono::milliseconds(hide ? kTopBarHideMs : kTopBarShowMs));
    visual.StartAnimation(L"Translation.Y", animation);
}

// Runs on events: the mouse at the screen edge, foreground and window changes,
// fullscreen. kTimerTopBar only continues what is in progress (hide delay, slide)
// and, as neither the mouse leaving the island's child windows nor a menu closing
// is notified, checks again while one of them keeps the bar shown. Once the bar
// is hidden, or while only an event can hide it, no timer runs.
void SyncTopBar(HWND hWnd, BarState& state) noexcept {
    UINT next = 0;
    try {
        ULONGLONG now = GetTickCount64();
        // The bar's own area and menus only keep it shown; they do not reveal
        // it.
        bool mouseOrMenu =
            IsCursorAtTopEdge() ||
            (!g_topBarHidden &&
             (IsCursorOverWindow(hWnd) || IsBarMenuOpen(state)));
        bool wanted = !state.fullscreen &&
                      (mouseOrMenu || state.emptyDesktop || IsTopPanelOpen());

        if (wanted) {
            state.topBarWantedTick = now;
            if (g_topBarHidden) {
                if (std::exchange(state.topBarClipped, false)) {
                    ClipBar(hWnd, state.islandWnd, false);
                }
                SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                g_topBarHidden = false;
                SlideTopBar(state, false);
            }
            if (mouseOrMenu) {
                next = kTopBarWatchMs;
            }
        } else if (!g_topBarHidden) {
            ULONGLONG unwanted = now - state.topBarWantedTick;
            if (state.fullscreen || unwanted >= kTopBarHideDelayMs) {
                SlideTopBar(state, true);
                g_topBarHidden = true;
                state.topBarHiddenTick = now;
                next = kTopBarHideMs;
            } else {
                next = static_cast<UINT>(kTopBarHideDelayMs - unwanted);
            }
        } else if (!state.topBarClipped) {
            ULONGLONG hidden = now - state.topBarHiddenTick;
            if (hidden >= kTopBarHideMs) {
                ClipBar(hWnd, state.islandWnd, true);
                state.topBarClipped = true;
                // The mouse may have reached the edge during the slide.
                next = USER_TIMER_MINIMUM;
            } else {
                next = static_cast<UINT>(kTopBarHideMs - hidden);
            }
        }
    } catch (...) {
        next = kTopBarWatchMs;
    }

    if (next) {
        SetTimer(hWnd, kTimerTopBar, next, nullptr);
    } else {
        KillTimer(hWnd, kTimerTopBar);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Window events
//
// The background, the empty desktop and the auto-hidden top bar depend on the
// windows on screen, which are only looked at when one of them changes. The
// hooks are set, called and removed on the taskbar thread.

HWINEVENTHOOK g_windowHooks[5]{};
bool g_watchingWindows = false;
bool g_windowSyncPending = false;

// A pending request is not postponed: a window being dragged sends events
// without pause.
void RequestWindowSync() {
    HWND barWnd = g_barWnd;
    if (g_watchingWindows && !g_windowSyncPending && barWnd) {
        g_windowSyncPending = SetTimer(barWnd, kTimerWindows,
                                       kWindowSyncDelayMs, nullptr) != 0;
    }
}

// The auto-hidden bar takes no work area, so Windows opens the panels at the top
// of the screen, over it. Moves them below. Only the foreground window is
// looked at, and it is only moved while out of place.
void PlaceTopPanel(HWND hWnd) {
    HWND barWnd = g_barWnd;
    if (!g_trayOnTop || g_unloading || !barWnd || hWnd != GetForegroundWindow() ||
        !IsWindowVisible(hWnd) ||
        MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST) !=
            MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY)) {
        return;
    }

    WCHAR className[64]{};
    GetClassNameW(hWnd, className, ARRAYSIZE(className));
    bool quickSettings = !wcscmp(className, L"ControlCenterWindow");
    bool widgets = !wcscmp(className, L"WindowsDashboard");
    if (!quickSettings && !widgets) {
        // Its visible part is a region that changes size: adjusted both ways.
        if (IsNotificationCenterWindow(hWnd)) {
            if (HRGN region = CreateRectRgn(0, 0, 0, 0)) {
                if (GetWindowRgn(hWnd, region) != ERROR) {
                    AdjustNotificationCenter(hWnd, region);
                }
                DeleteObject(region);
            }
        }
        return;
    }

    RECT window{}, bar{};
    if (!GetWindowRect(hWnd, &window) || !GetWindowRect(barWnd, &bar)) {
        return;
    }
    LONG top = bar.bottom;
    LONG bottom = window.bottom;
    if (widgets) {
        MONITORINFO info{.cbSize = sizeof(info)};
        if (!GetMonitorInfoW(MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST),
                             &info)) {
            return;
        }
        // The widgets board has an invisible border around it. It may also
        // resize itself after being moved, leaving its end off screen.
        LONG border = std::max(info.rcMonitor.left - window.left, 0L);
        top = std::max(window.top, bar.bottom - border);
        bottom = std::min(window.bottom, info.rcWork.bottom + border);
        if (top == window.top && bottom == window.bottom) {
            return;
        }
    } else if (window.top >= top) {
        return;
    }
    // Asynchronous: the owning process may be suspended.
    SetWindowPos(hWnd, nullptr, window.left, top, window.right - window.left,
                 bottom - top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS |
                     (widgets ? 0 : SWP_NOSIZE));
}

// Checks left after the last change of the foreground window.
int g_panelChecks = 0;

void CALLBACK WindowEventProc(HWINEVENTHOOK,
                              DWORD event,
                              HWND hWnd,
                              LONG idObject,
                              LONG idChild,
                              DWORD,
                              DWORD) {
    // Only top-level windows. A destroyed one can no longer be checked.
    if (!hWnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF ||
        (IsWindow(hWnd) && GetAncestor(hWnd, GA_ROOT) != hWnd)) {
        return;
    }

    RequestWindowSync();

    if (g_autoHideTopBar && g_watchingWindows &&
        (event == EVENT_SYSTEM_FOREGROUND || event == EVENT_OBJECT_SHOW ||
         event == EVENT_OBJECT_LOCATIONCHANGE ||
         event == EVENT_OBJECT_UNCLOAKED)) {
        PlaceTopPanel(hWnd);
    }
    if (g_autoHideTopBar && g_watchingWindows && g_barWnd &&
        (event == EVENT_SYSTEM_FOREGROUND ||
         (event == EVENT_OBJECT_UNCLOAKED && hWnd == GetForegroundWindow()))) {
        g_panelChecks = kPanelChecks;
        SetTimer(g_barWnd, kTimerPanel, kPanelCheckMs, nullptr);
    }

    // A panel opening or closing should move the top bar without the delay.
    HWND barWnd = g_barWnd;
    if (!g_autoHideTopBar || !g_watchingWindows || !g_state || !barWnd ||
        (event != EVENT_SYSTEM_FOREGROUND && event != EVENT_OBJECT_CLOAKED &&
         event != EVENT_OBJECT_UNCLOAKED)) {
        return;
    }
    // Stay above windows made topmost since, or the edge gets no mouse.
    if (event == EVENT_SYSTEM_FOREGROUND && g_topBarHidden &&
        !g_state->fullscreen) {
        SetWindowPos(barWnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    SetTimer(barWnd, kTimerTopBar, USER_TIMER_MINIMUM, nullptr);
}

void StartWindowWatch() {
    constexpr std::pair<DWORD, DWORD> kEvents[] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        // Destroy, show and hide.
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED},
    };
    static_assert(ARRAYSIZE(kEvents) == ARRAYSIZE(g_windowHooks));
    for (size_t i = 0; i < ARRAYSIZE(kEvents); i++) {
        g_windowHooks[i] = SetWinEventHook(
            kEvents[i].first, kEvents[i].second, nullptr, WindowEventProc, 0, 0,
            WINEVENT_OUTOFCONTEXT);
        if (!g_windowHooks[i]) {
            Wh_Log(L"Failed to watch window events %u", kEvents[i].first);
        }
    }
    g_watchingWindows = true;
    // The windows already there.
    RequestWindowSync();
}

void StopWindowWatch() {
    g_watchingWindows = false;
    g_windowSyncPending = false;
    for (auto& hook : g_windowHooks) {
        if (hook) {
            UnhookWinEvent(std::exchange(hook, nullptr));
        }
    }
}

void DestroyIsland() noexcept {
    if (!g_state) {
        return;
    }

    BarState& state = *g_state;
    try {
        SetDesktopTaskbars(state, {});
    } catch (...) {
    }
    g_topBarHidden = false;
    DestroyDocks(state);
    DestroyWidgets(state);
    state.rightTapped.revoke();
    try {
        if (state.barMenu) {
            state.barMenu.Hide();
        }
    } catch (...) {
    }
    try {
        if (state.themeToken) {
            state.taskbarFrame.ActualThemeChanged(state.themeToken);
            state.themeToken = {};
        }
    } catch (...) {
    }

    if (state.source) {
        try {
            state.source.Content(nullptr);
        } catch (...) {
        }
        try {
            state.source.Close();
        } catch (...) {
        }
    }

    try {
        delete std::exchange(g_state, nullptr);
    } catch (...) {
    }
}

// Crash protection
//
// The marker is stored before the taskbar is touched and cleared once the bar
// has been running for a while, or after everything was undone. If Explorer
// crashes in between, it stays, and from the next start on the mod does nothing.
// Then only a clean unload clears it, which a crash never reaches: disabling the
// mod, or changing a setting.
constexpr WCHAR kSetupInProgress[] = L"setupInProgress";
std::atomic<bool> g_setupMarked{false};
// The marker was found at startup.
bool g_inert = false;

void MarkSetup(bool inProgress) {
    if (g_setupMarked.exchange(inProgress) == inProgress) {
        return;
    }
    if (inProgress) {
        Wh_SetIntValue(kSetupInProgress, 1);
    } else {
        Wh_DeleteValue(kSetupInProgress);
    }
}

// Undo everything except the window, which stays hidden until the mod unloads.
void Abort(HWND hWnd) noexcept {
    KillTimer(hWnd, kTimerMoveTray);
    KillTimer(hWnd, kTimerVerify);
    KillTimer(hWnd, kTimerWidgets);
    KillTimer(hWnd, kTimerDock);
    KillTimer(hWnd, kTimerWindows);
    KillTimer(hWnd, kTimerTopBar);
    KillTimer(hWnd, kTimerSettled);
    StopForegroundWatch();
    StopWindowWatch();
    RestoreTray();
    DestroyIsland();
    ReleaseAutoHide();
    SetEvent(g_appBarStopEvent);
    ShowWindow(hWnd, SW_HIDE);
    MarkSetup(false);
}

// A step that returns false has changed nothing, and runs again on the next tick
// of its timer. One that throws, or keeps returning false, is undone.
template <typename Step>
bool RunStep(HWND hWnd, UINT_PTR timer, Step step) noexcept {
    static int attempts = 0;
    bool ok = false;
    bool threw = false;
    try {
        ok = step();
    } catch (...) {
        threw = true;
    }
    if (!ok && !threw && ++attempts < kStepMaxAttempts) {
        return false;
    }
    attempts = 0;
    KillTimer(hWnd, timer);
    if (!ok) {
        Wh_Log(L"Tray step failed, aborting");
        Abort(hWnd);
    }
    return ok;
}

// Phase 1 with retries. Each failed attempt is fully undone.
void TrySetup(HWND hWnd) noexcept {
    static int attempts = 0;
    static int errors = 0;
    if (g_unloading || g_state) {
        return;
    }
    MarkSetup(true);
    bool ok = false;
    try {
        g_state = new BarState();
        ok = SetupIsland(hWnd);
    } catch (...) {
        errors++;
    }
    if (ok) {
        attempts = 0;
        StartForegroundWatch();
        SetTimer(hWnd, kTimerMoveTray, kMoveTrayDelayMs, nullptr);
    } else if (++attempts < kSetupMaxAttempts && errors < kSetupMaxErrors) {
        Wh_Log(L"Setup attempt %d failed, retrying", attempts);
        DestroyIsland();
        ShowWindow(hWnd, SW_HIDE);
        SetTimer(hWnd, kTimerSetup, kSetupRetryMs, nullptr);
    } else {
        Wh_Log(L"Setup failed after %d attempts, aborting", attempts);
        Abort(hWnd);
    }
}

LRESULT CALLBACK BarWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_BAR_SETUP:
            TrySetup(hWnd);
            return 0;

        // Transparency, high contrast, battery saver and colors. The background
        // is rebuilt later, outside the notification's SendMessage.
        case WM_SETTINGCHANGE:
        case WM_POWERBROADCAST:
            if (g_state) {
                SetTimer(hWnd, kTimerMaterial, kMaterialDelayMs, nullptr);
            }
            break;

        case WM_TIMER:
            if (wParam == kTimerSetup) {
                KillTimer(hWnd, kTimerSetup);
                TrySetup(hWnd);
                return 0;
            }
            if (wParam == kTimerMaterial) {
                KillTimer(hWnd, kTimerMaterial);
                if (!g_unloading && g_state && g_state->root) {
                    try {
                        ApplyTheme(*g_state);
                    } catch (...) {
                    }
                }
                return 0;
            }
            if (wParam == kTimerSettled) {
                KillTimer(hWnd, kTimerSettled);
                MarkSetup(false);
                return 0;
            }
            if (wParam == kTimerMoveTray) {
                if (g_unloading || !g_state) {
                    KillTimer(hWnd, kTimerMoveTray);
                    return 0;
                }
                if (RunStep(hWnd, kTimerMoveTray, MoveTray)) {
                    SetTimer(hWnd, kTimerVerify, kVerifyDelayMs, nullptr);
                }
                return 0;
            }
            if (wParam == kTimerVerify) {
                if (g_unloading || !g_state) {
                    KillTimer(hWnd, kTimerVerify);
                    return 0;
                }
                if (RunStep(hWnd, kTimerVerify, VerifyTray)) {
                    SetTimer(hWnd, kTimerSettled, kSetupSettleMs, nullptr);
                    // Before the bottom taskbar auto-hides: once collapsed, the
                    // Widgets button is only found when it reappears.
                    SyncWidgets(hWnd);
                    HANDLE thread = CreateThread(nullptr, 0, AppBarThreadProc,
                                                 nullptr, 0, nullptr);
                    g_appBarThread = thread;
                    SetTimer(hWnd, kTimerWidgets, kWidgetsSyncMs, nullptr);
                    SetTimer(hWnd, kTimerDock, kDockSyncMs, nullptr);
                    StartWindowWatch();
                }
                return 0;
            }
            if (wParam == kTimerWindows) {
                KillTimer(hWnd, kTimerWindows);
                g_windowSyncPending = false;
                if (!g_unloading && g_state) {
                    SyncDesktop(*g_state);
                    SyncBackdrop(*g_state);
                    if (g_autoHideTopBar) {
                        SyncTopBar(hWnd, *g_state);
                    }
                }
                return 0;
            }
            if (wParam == kTimerPanel) {
                if (g_unloading || !g_state || --g_panelChecks <= 0) {
                    KillTimer(hWnd, kTimerPanel);
                }
                PlaceTopPanel(GetForegroundWindow());
                return 0;
            }
            if (wParam == kTimerTopBar) {
                KillTimer(hWnd, kTimerTopBar);
                if (!g_unloading && g_state) {
                    SyncTopBar(hWnd, *g_state);
                }
                return 0;
            }
            if (wParam == kTimerDock) {
                if (g_unloading || !g_state) {
                    KillTimer(hWnd, kTimerDock);
                } else {
                    SyncDocks();
                }
                return 0;
            }
            if (wParam == kTimerWidgets) {
                if (g_unloading || !g_state) {
                    KillTimer(hWnd, kTimerWidgets);
                } else {
                    SyncWidgets(hWnd);
                    // The chevron may appear or be recreated later.
                    if (g_state && g_state->trayMoved) {
                        SetChevronFlipped(g_state->tray, true);
                    }
                }
                return 0;
            }
            break;

        case WM_BAR_TEARDOWN:
            KillTimer(hWnd, kTimerSetup);
            KillTimer(hWnd, kTimerMoveTray);
            KillTimer(hWnd, kTimerVerify);
            KillTimer(hWnd, kTimerWidgets);
            KillTimer(hWnd, kTimerDock);
            KillTimer(hWnd, kTimerWindows);
            KillTimer(hWnd, kTimerTopBar);
            KillTimer(hWnd, kTimerSettled);
            StopForegroundWatch();
            StopWindowWatch();
            RestoreTray();
            DestroyIsland();
            ReleaseAutoHide();
            MarkSetup(false);
            g_barWnd = nullptr;
            DestroyWindow(hWnd);
            SetEvent(g_teardownDoneEvent);
            return 0;

        case WM_BAR_REPOSITION:
            if (g_state) {
                RECT rect{static_cast<short>(LOWORD(wParam)),
                          static_cast<short>(HIWORD(wParam)),
                          static_cast<short>(LOWORD(lParam)),
                          static_cast<short>(HIWORD(lParam))};
                PlaceBar(hWnd, rect);
            }
            return 0;

        case WM_BAR_FULLSCREEN:
            if (g_state) {
                g_state->fullscreen = wParam != 0;
                SetWindowPos(hWnd, wParam ? HWND_BOTTOM : HWND_TOPMOST, 0, 0, 0,
                             0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                if (g_autoHideTopBar && g_watchingWindows) {
                    SyncTopBar(hWnd, *g_state);
                }
            }
            return 0;

        case WM_BAR_AUTOHIDE:
            if (!g_unloading && g_state && g_trayStaysVisible) {
                ForceAutoHide();
                RequestWindowSync();
            }
            return 0;

        // The auto-hide state changed.
        case WM_BAR_WINDOWS:
            RequestWindowSync();
            return 0;

        // Hidden, only the rows at the screen edge reach this window.
        case WM_MOUSEMOVE:
            if (g_autoHideTopBar && g_watchingWindows && g_topBarHidden &&
                !g_unloading && g_state) {
                SyncTopBar(hWnd, *g_state);
            }
            return 0;

        // Signing out during the setup is not a crash.
        case WM_ENDSESSION:
            if (wParam) {
                // A new attempt would store the marker again.
                KillTimer(hWnd, kTimerSetup);
                MarkSetup(false);
            }
            break;

        case WM_DISPLAYCHANGE:
            if (g_state) {
                if (HWND appBarWnd = g_appBarWnd) {
                    PostMessageW(appBarWnd, WM_APPBAR_REPOSITION, 0, 0);
                } else {
                    PlaceBar(hWnd, ComputeBarRect());
                }
                // Another primary monitor, or one more or less.
                RequestWindowSync();
            }
            break;

        case WM_DPICHANGED:
            if (g_state) {
                PlaceBar(hWnd, ComputeBarRect());
                if (HWND appBarWnd = g_appBarWnd) {
                    PostMessageW(appBarWnd, WM_APPBAR_REPOSITION, 0, 0);
                }
                RequestWindowSync();
            }
            return 0;

        case WM_SIZE:
            if (g_state && g_state->islandWnd) {
                SetWindowPos(g_state->islandWnd, nullptr, 0, 0, LOWORD(lParam),
                             HIWORD(lParam), SWP_NOZORDER | SWP_NOACTIVATE);
            }
            return 0;

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_ERASEBKGND:
            return 1;

        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Running on the taskbar thread

using RunFromWindowThreadProc_t = void(WINAPI*)(void* param);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct Param {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (!threadId) {
        return false;
    }
    if (threadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runMsg) {
                    auto* param = reinterpret_cast<Param*>(cwp->lParam);
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }

    Param param{proc, procParam};
    SendMessageW(hWnd, runMsg, 0, reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

// Only create the window; the XAML work runs later, from a posted message,
// outside the context of a cross-thread SendMessage.
void WINAPI CreateBarWindow(void*) {
    if (g_unloading) {
        return;
    }
    auto previousContext = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HWND hWnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE |
            WS_EX_NOREDIRECTIONBITMAP,
        kBarClassName, L"Daniel Topbar", WS_POPUP | WS_CLIPCHILDREN, 0, 0, 0,
        0, nullptr, nullptr, ThisModule(), nullptr);
    if (previousContext) {
        SetThreadDpiAwarenessContext(previousContext);
    }
    if (!hWnd) {
        Wh_Log(L"Failed to create the bar window");
        return;
    }
    g_barWnd = hWnd;
    PostMessageW(hWnd, WM_BAR_SETUP, 0, 0);
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hWnd = nullptr;
    while ((hWnd = FindWindowExW(nullptr, hWnd, L"Shell_TrayWnd", nullptr))) {
        DWORD processId = 0;
        if (GetWindowThreadProcessId(hWnd, &processId) &&
            processId == GetCurrentProcessId()) {
            return hWnd;
        }
    }
    return nullptr;
}

// Only one explorer.exe is the shell; others may exist for folder windows.
bool IsAnotherExplorerTheShell() {
    HWND hWnd = nullptr;
    while ((hWnd = FindWindowExW(nullptr, hWnd, L"Shell_TrayWnd", nullptr))) {
        DWORD processId = 0;
        if (GetWindowThreadProcessId(hWnd, &processId) &&
            processId != GetCurrentProcessId() &&
            !_wcsicmp(GetWindowProcessName(hWnd).c_str(), L"explorer.exe")) {
            return true;
        }
    }
    return false;
}

// Creates the bar window as soon as there is a taskbar. When Explorer is
// starting, SystemTray.dll loads along with the taskbar's content; in a process
// without a taskbar it never does, and this only waits for the unload.
DWORD WINAPI StartThreadProc(void*) {
    HANDLE events[] = {g_unloadEvent, g_systemTrayReadyEvent};
    if (WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE, INFINITE) !=
        WAIT_OBJECT_0 + 1) {
        return 0;
    }

    HWND taskbarWnd;
    while (!(taskbarWnd = FindCurrentProcessTaskbarWnd())) {
        if (WaitForSingleObject(g_unloadEvent, kTaskbarWaitMs) !=
            WAIT_TIMEOUT) {
            return 0;
        }
    }
    g_taskbarWnd = taskbarWnd;
    if (!RunFromWindowThread(taskbarWnd, CreateBarWindow, nullptr)) {
        Wh_Log(L"Failed to run on the taskbar thread");
    }
    return 0;
}

bool HookTaskbarSymbols() {
    // Explorer may be starting and not have loaded it yet.
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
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
            {LR"(public: void __cdecl TrayUI::HandleTrayFlyoutVisibilityChange(bool))"},
            &TrayUI_HandleTrayFlyoutVisibilityChange_Original,
            TrayUI_HandleTrayFlyoutVisibilityChange_Hook,
            true,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::GetMinSize(struct HMONITOR__ *,struct tagSIZE *))"},
            &TrayUI_GetMinSize_Original,
            TrayUI_GetMinSize_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl TrayUI::_StuckTrayChange(void))"},
            &TrayUI_StuckTrayChange_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl TrayUI::_HandleSettingChange(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &TrayUI_HandleSettingChange_Original,
            TrayUI_HandleSettingChange_Hook,
            true,
        },
        {
            {LR"(public: virtual unsigned int __cdecl TrayUI::GetAutoHideFlags(void))"},
            &TrayUI_GetAutoHideFlags_Original,
            TrayUI_GetAutoHideFlags_Hook,
            true,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::SetAutoHideFlags(unsigned int))"},
            &TrayUI_SetAutoHideFlags_Original,
            TrayUI_SetAutoHideFlags_Hook,
            true,
        },
        {
            {LR"(public: virtual long __cdecl TrayUI::SetAutoHideState(int))"},
            &TrayUI_SetAutoHideState_Original,
            TrayUI_SetAutoHideState_Hook,
            true,
        },
    };
    if (!HookSymbols(module, taskbarDllHooks,
                     ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"Failed to hook taskbar.dll symbols");
        return false;
    }
    return true;
}

HMODULE GetTaskbarViewModule() {
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    return module ? module : GetModuleHandleW(L"ExplorerExtensions.dll");
}

// Optional: without it, system panels may expand the bottom taskbar, and it
// stays at the native height.
bool HookTaskbarViewSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {
            {LR"(public: bool __cdecl winrt::Taskbar::implementation::ViewCoordinator::ShouldTaskbarBeExpanded(unsigned __int64,bool))"},
            &ViewCoordinator_ShouldTaskbarBeExpanded_Original,
            ViewCoordinator_ShouldTaskbarBeExpanded_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::ViewCoordinator::UpdateIsExpanded(unsigned __int64,enum TaskbarTipTest::TaskbarExpandCollapseReason))"},
            &ViewCoordinator_UpdateIsExpanded_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &TaskbarConfiguration_GetFrameSize_Original,
            TaskbarConfiguration_GetFrameSize_Hook,
            true,
        },
        {
            {LR"(void __cdecl winrt::Taskbar::implementation::ContextMenus::ShowTaskbarSettingsContextMenu(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct winrt::WindowsUdk::UI::Shell::TaskbarSettings const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &,unsigned __int64))"},
            &ShowTaskbarSettingsContextMenu_Original,
            ShowTaskbarSettingsContextMenu_Hook,
            true,
        },
    };
    if (!HookSymbols(module, taskbarViewHooks, ARRAYSIZE(taskbarViewHooks))) {
        Wh_Log(L"Failed to hook taskbar view symbols");
        return false;
    }
    return true;
}

bool HookSystemTraySymbols(HMODULE module) {
    // The first two are mandatory: without them, a right-click on the moved
    // tray would crash Explorer. The others only fix positions.
    WindhawkUtils::SYMBOL_HOOK systemTrayDllHooks[] = {
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_Controls_Primitives_IFlyoutBase5<struct winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutBase>::ShowAt(struct winrt::Windows::UI::Xaml::DependencyObject const &,struct winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutShowOptions const &)const )"},
            &FlyoutBase5_ShowAt_Original,
            FlyoutBase5_ShowAt_Hook,
        },
        {
            {LR"(public: static __cdecl winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutBase::ShowAttachedFlyout(struct winrt::Windows::UI::Xaml::FrameworkElement const &))"},
            &FlyoutBase_ShowAttachedFlyout_Original,
            FlyoutBase_ShowAttachedFlyout_Hook,
        },
        {
            {LR"(private: struct winrt::Windows::Foundation::Point __cdecl winrt::SystemTray::implementation::NotificationAreaIconsDataModel::GetInvocationPointRelativeToScreen(struct winrt::Windows::Foundation::Point const &))"},
            &GetInvocationPointRelativeToScreen_Original,
            GetInvocationPointRelativeToScreen_Hook,
            true,
        },
        {
            {LR"(private: struct winrt::Windows::Foundation::Rect __cdecl winrt::SystemTray::implementation::NotificationAreaIconsDataModel::GetIconBoundsRelativeToScreen(struct winrt::Windows::Foundation::Rect const &))"},
            &GetIconBoundsRelativeToScreen_Original,
            GetIconBoundsRelativeToScreen_Hook,
            true,
        },
        {
            {LR"(struct tagRECT __cdecl GetScreenRectFromXamlElement(struct winrt::Windows::UI::Xaml::FrameworkElement,struct HWND__ *))"},
            &GetScreenRectFromXamlElement_Original,
            GetScreenRectFromXamlElement_Hook,
            true,
        },
        {
            {LR"(private: struct tagRECT __cdecl winrt::SystemTray::implementation::DragDropManager::ScreenRectForElement(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct HWND__ *))"},
            &ScreenRectForElement_Original,
            ScreenRectForElement_Hook,
            true,
        },
        {
            {LR"(private: struct tagPOINT __cdecl winrt::SystemTray::implementation::DragDropManager::ElementPointToScreenPoint(struct winrt::SystemTray::implementation::NotifyIconView const &,struct HWND__ *,struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))"},
            &ElementPointToScreenPoint_Original,
            ElementPointToScreenPoint_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::OverflowXamlIslandManager::ShowAndPositionOverflow(struct tagPOINT))"},
            &ShowAndPositionOverflow_Original,
            ShowAndPositionOverflow_Hook,
            true,
        },
        {
            {LR"(private: struct winrt::Windows::Foundation::Numerics::float3 __cdecl winrt::SystemTray::OverflowXamlIslandManager::GetHiddenOffset(void))"},
            &GetHiddenOffset_Original,
            GetHiddenOffset_Hook,
            true,
        },
        {
            {LR"(const winrt::impl::heap_implements<struct winrt::SystemTray::implementation::SystemTrayFrame>::`vftable')"},
            &SystemTrayFrame_vftable,
            nullptr,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::InitializeExpandCollapseAnimation(void))"},
            &InitializeExpandCollapseAnimation_Original,
            InitializeExpandCollapseAnimation_Hook,
            true,
        },
    };
    if (!HookSymbols(module, systemTrayDllHooks,
                     ARRAYSIZE(systemTrayDllHooks))) {
        Wh_Log(L"Failed to hook SystemTray.dll symbols");
        return false;
    }
    return true;
}

// Each module is tried only once.
std::atomic<bool> g_taskbarViewTried{false};
std::atomic<bool> g_systemTrayTried{false};
std::atomic<bool> g_systemTrayHooked{false};

// Returns true if there are hooks to apply.
bool HookTaskbarModulesIfLoaded() {
    bool hooked = false;
    if (!g_systemTrayTried) {
        HMODULE module = GetModuleHandleW(L"SystemTray.dll");
        if (module && !g_systemTrayTried.exchange(true) &&
            HookSystemTraySymbols(module)) {
            g_systemTrayHooked = true;
            hooked = true;
        }
    }
    if (!g_taskbarViewTried) {
        HMODULE module = GetTaskbarViewModule();
        if (module && !g_taskbarViewTried.exchange(true) &&
            HookTaskbarViewSymbols(module)) {
            hooked = true;
        }
    }
    return hooked;
}

// Applying covers what other threads have hooked so far, so the setup can start.
void ApplyTaskbarModuleHooks() {
    bool systemTrayHooked = g_systemTrayHooked;
    Wh_ApplyHookOperations();
    if (systemTrayHooked) {
        SetEvent(g_systemTrayReadyEvent);
    }
}

bool RegisterWindowClasses() {
    WNDCLASSEXW barClass{.cbSize = sizeof(barClass),
                         .lpfnWndProc = BarWndProc,
                         .hInstance = ThisModule(),
                         .hCursor = LoadCursorW(nullptr, IDC_ARROW),
                         .lpszClassName = kBarClassName};
    WNDCLASSEXW appBarClass{.cbSize = sizeof(appBarClass),
                            .lpfnWndProc = AppBarWndProc,
                            .hInstance = ThisModule(),
                            .lpszClassName = kAppBarClassName};
    return RegisterClassExW(&barClass) && RegisterClassExW(&appBarClass);
}

void ReleaseGlobals() {
    UnregisterClassW(kBarClassName, ThisModule());
    UnregisterClassW(kAppBarClassName, ThisModule());
    if (g_teardownDoneEvent) {
        CloseHandle(std::exchange(g_teardownDoneEvent, nullptr));
    }
    if (g_appBarStopEvent) {
        CloseHandle(std::exchange(g_appBarStopEvent, nullptr));
    }
    if (g_systemTrayReadyEvent) {
        CloseHandle(std::exchange(g_systemTrayReadyEvent, nullptr));
    }
    if (g_unloadEvent) {
        CloseHandle(std::exchange(g_unloadEvent, nullptr));
    }
}

////////////////////////////////////////////////////////////////////////////////
// Notification center and calendar (explorer.exe)
//
// The window belongs to ShellExperienceHost, but explorer sets its position and
// region. It spans the whole work area height, with the content clipped at the
// bottom by a region; moving the window up until the visible region is right
// below the top bar is enough.

std::atomic<HWND> g_notificationCenterWnd{nullptr};
std::atomic<LONG> g_notificationCenterNativeTop{0};
std::atomic<LONG> g_notificationCenterAppliedTop{LONG_MIN};

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;


using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;

bool IsNotificationCenterWindow(HWND hWnd) {
    WCHAR className[64];
    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className)) ||
        wcscmp(className, L"Windows.UI.Core.CoreWindow") != 0) {
        return false;
    }

    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(hWnd, &processId);
    if (!threadId) {
        return false;
    }

    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return false;
    }
    WCHAR path[MAX_PATH];
    DWORD length = ARRAYSIZE(path);
    BOOL queried = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    PCWSTR name = queried ? wcsrchr(path, L'\\') : nullptr;
    if (!name || _wcsicmp(name + 1, L"ShellExperienceHost.exe") != 0) {
        return false;
    }

    // The same process has other CoreWindows (jump lists, toasts).
    HANDLE thread =
        OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, threadId);
    if (!thread) {
        return false;
    }
    PWSTR description = nullptr;
    bool matches = SUCCEEDED(GetThreadDescription(thread, &description)) &&
                   description && wcscmp(description, L"ActionCenter") == 0;
    LocalFree(description);
    CloseHandle(thread);
    return matches;
}

// window: screen rectangle; visible: region box, relative to the window.
bool GetNotificationCenterTop(RECT const& window,
                              RECT const& visible,
                              LONG* top) {
    HWND barWnd = g_barWnd;
    if (!g_trayOnTop || g_unloading || !barWnd ||
        window.bottom - window.top <= 1 || visible.bottom - visible.top <= 1) {
        return false;
    }

    HMONITOR primary = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO info{.cbSize = sizeof(info)};
    RECT bar{};
    if (MonitorFromRect(&window, MONITOR_DEFAULTTONEAREST) != primary ||
        !GetMonitorInfoW(primary, &info) || !GetWindowRect(barWnd, &bar)) {
        return false;
    }

    *top = std::max(info.rcWork.top, bar.bottom) +
           MulDiv(12, GetDpiForWindow(barWnd), 96) - visible.top;
    return true;
}

void MoveNotificationCenter(HWND hWnd, LONG x, LONG y) {
    // Asynchronous: the owning process may be suspended.
    auto setWindowPos =
        SetWindowPos_Original ? SetWindowPos_Original : SetWindowPos;
    setWindowPos(
        hWnd, nullptr, x, y, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
}

void AdjustNotificationCenter(HWND hWnd, HRGN region) {
    RECT visible{}, window{};
    int kind = GetRgnBox(region, &visible);
    LONG top;
    if (kind == ERROR || kind == NULLREGION || !GetWindowRect(hWnd, &window) ||
        !GetNotificationCenterTop(window, visible, &top)) {
        return;
    }

    g_notificationCenterWnd = hWnd;
    if (window.top == top) {
        return;
    }
    if (window.top != g_notificationCenterAppliedTop) {
        g_notificationCenterNativeTop = window.top;
    }
    g_notificationCenterAppliedTop = top;
    MoveNotificationCenter(hWnd, window.left, top);
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    // Explorer repositions the already known window: keep it at the top.
    if (hWnd && hWnd == g_notificationCenterWnd && !(uFlags & SWP_NOMOVE)) {
        RECT visible{}, current{};
        int kind = GetWindowRgnBox(hWnd, &visible);
        if (kind != ERROR && kind != NULLREGION &&
            GetWindowRect(hWnd, &current)) {
            bool noSize = uFlags & SWP_NOSIZE;
            int width = noSize ? current.right - current.left : cx;
            int height = noSize ? current.bottom - current.top : cy;
            RECT requested{X, Y, X + width, Y + height};
            LONG top;
            if (GetNotificationCenterTop(requested, visible, &top)) {
                g_notificationCenterNativeTop = Y;
                g_notificationCenterAppliedTop = top;
                Y = top;
            }
        }
    }
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

int WINAPI SetWindowRgn_Hook(HWND hWnd, HRGN hRgn, BOOL bRedraw) {
    // g_state belongs to the taskbar thread.
    if (g_state &&
        GetWindowThreadProcessId(g_taskbarWnd, nullptr) ==
            GetCurrentThreadId()) {
        for (auto& dock : g_state->docks) {
            if (dock->window != hWnd || dock->regionRight == 0) {
                continue;
            }
            dock->hasNativeRegion =
                hRgn && GetRgnBox(hRgn, &dock->nativeRegion) != ERROR;
            HRGN clipped = CreateDockRegion(*dock);
            if (!hRgn) {
                return SetWindowRgn_Original(hWnd, clipped, bRedraw);
            }
            CombineRgn(hRgn, hRgn, clipped, RGN_AND);
            DeleteObject(clipped);
            break;
        }
    }
    // Before the original call: afterwards the region belongs to the system.
    if (hRgn && g_trayOnTop && IsNotificationCenterWindow(hWnd)) {
        AdjustNotificationCenter(hWnd, hRgn);
    }
    return SetWindowRgn_Original(hWnd, hRgn, bRedraw);
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                          DWORD dwAttribute,
                                          LPCVOID pvAttribute,
                                          DWORD cbAttribute) {
    // On show, if the region did not change, adjust using the current one.
    if (dwAttribute == DWMWA_CLOAK && pvAttribute &&
        cbAttribute == sizeof(BOOL) &&
        !*static_cast<const BOOL*>(pvAttribute) && g_trayOnTop &&
        IsNotificationCenterWindow(hwnd)) {
        if (HRGN region = CreateRectRgn(0, 0, 0, 0)) {
            if (GetWindowRgn(hwnd, region) != ERROR) {
                AdjustNotificationCenter(hwnd, region);
            }
            DeleteObject(region);
        }
    }
    return DwmSetWindowAttribute_Original(hwnd, dwAttribute, pvAttribute,
                                          cbAttribute);
}

void HookNotificationCenter() {
    // Each hook is only set if the previous ones succeeded.
    if (WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                       &SetWindowPos_Original) &&
        WindhawkUtils::SetFunctionHook(SetWindowRgn, SetWindowRgn_Hook,
                                       &SetWindowRgn_Original)) {
        WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                       DwmSetWindowAttribute_Hook,
                                       &DwmSetWindowAttribute_Original);
    }
}

void RestoreNotificationCenter() {
    HWND hWnd = g_notificationCenterWnd.exchange(nullptr);
    RECT window{};
    if (hWnd && GetWindowRect(hWnd, &window) &&
        window.top == g_notificationCenterAppliedTop) {
        MoveNotificationCenter(hWnd, window.left, g_notificationCenterNativeTop);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Quick Settings (ShellHost.exe)
//
// ControlCenter.dll asks which edge the primary taskbar is on and positions,
// aligns and animates the panel accordingly (native support for a top taskbar).
// Only that answer changes, and only while the top bar is visible. The panel is
// always laid out on the primary monitor.

// TaskbarLocation uses the same values as ABE_*.
using GetPrimaryMonitorTaskbarLocation_t = int(WINAPI*)();
GetPrimaryMonitorTaskbarLocation_t GetPrimaryMonitorTaskbarLocation_Original;
std::atomic<bool> g_controlCenterHooked{false};

int WINAPI GetPrimaryMonitorTaskbarLocation_Hook() {
    int location = GetPrimaryMonitorTaskbarLocation_Original();
    HWND barWnd = FindWindowW(kBarClassName, nullptr);
    if (location == ABE_BOTTOM && barWnd && IsWindowVisible(barWnd)) {
        return ABE_TOP;
    }
    return location;
}

// Returns true if the hooks need to be applied.
bool HookControlCenterIfLoaded() {
    if (g_controlCenterHooked) {
        return false;
    }
    HMODULE module = GetModuleHandleW(L"ControlCenter.dll");
    if (!module || g_controlCenterHooked.exchange(true)) {
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK controlCenterDllHooks[] = {
        {
            {LR"(enum winrt::WindowsUdk::UI::Shell::TaskbarLocation __cdecl GetPrimaryMonitorTaskbarLocation(void))"},
            &GetPrimaryMonitorTaskbarLocation_Original,
            GetPrimaryMonitorTaskbarLocation_Hook,
        },
    };
    if (!HookSymbols(module, controlCenterDllHooks,
                     ARRAYSIZE(controlCenterDllHooks))) {
        Wh_Log(L"Failed to hook ControlCenter.dll symbols");
        return false;
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Modules loaded after the mod

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_unloading) {
        DWORD error = GetLastError();
        bool hooked = g_isShellHost ? HookControlCenterIfLoaded()
                                    : HookTaskbarModulesIfLoaded();
        // Hooking takes a while, and none may be applied after the unload.
        if (hooked && !g_unloading) {
            if (g_isShellHost) {
                Wh_ApplyHookOperations();
            } else {
                ApplyTaskbarModuleHooks();
            }
        }
        SetLastError(error);
    }
    return module;
}

void HookLoadLibrary() {
    auto loadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(
        GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW"));
    if (loadLibraryExW) {
        WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    } else {
        Wh_Log(L"LoadLibraryExW not found");
    }
}

bool IsShellHostProcess() {
    WCHAR path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) {
        return false;
    }
    PCWSTR name = wcsrchr(path, L'\\');
    return name && _wcsicmp(name + 1, L"ShellHost.exe") == 0;
}

void InitShellHost() {
    HookControlCenterIfLoaded();
    if (g_controlCenterHooked) {
        return;
    }

    HookLoadLibrary();
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk

// Settings are applied when the bar is created, so reloading the mod is
// simplest.
BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = TRUE;
    return TRUE;
}

BOOL Wh_ModInit() {
    g_smallTopBar = Wh_GetIntSetting(L"smallTopBar");
    g_autoHideTopBar = Wh_GetIntSetting(L"autoHideTopBar");
    g_showTaskbarOnDesktop = Wh_GetIntSetting(L"showTaskbarOnDesktop");
    g_isShellHost = IsShellHostProcess();
    if (g_isShellHost) {
        InitShellHost();
        return TRUE;
    }

    if (!FindCurrentProcessTaskbarWnd() && IsAnotherExplorerTheShell()) {
        Wh_Log(L"This process is not the shell");
        return FALSE;
    }

    // Stays loaded, so that disabling the mod or changing a setting reaches
    // Wh_ModUninit, which clears the marker.
    if (Wh_GetIntValue(kSetupInProgress, 0)) {
        Wh_Log(L"Explorer closed during the last setup, doing nothing. Disable "
               L"and enable the mod, or change a setting, to try again");
        g_inert = true;
        return TRUE;
    }

    if (!HookTaskbarSymbols()) {
        return FALSE;
    }
    HookTaskbarModulesIfLoaded();
    if (g_systemTrayTried && !g_systemTrayHooked) {
        return FALSE;
    }

    g_teardownDoneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_appBarStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_systemTrayReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_unloadEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_teardownDoneEvent || !g_appBarStopEvent || !g_systemTrayReadyEvent ||
        !g_unloadEvent || !RegisterWindowClasses()) {
        Wh_Log(L"Failed to create events or window classes");
        ReleaseGlobals();
        return FALSE;
    }

    if (g_systemTrayHooked) {
        // The start thread only runs after Windhawk applies the hooks.
        SetEvent(g_systemTrayReadyEvent);
    }

    HookNotificationCenter();
    if (!g_systemTrayTried || !g_taskbarViewTried) {
        HookLoadLibrary();
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_inert) {
        return;
    }

    // The modules may have been loaded during initialization.
    if (g_isShellHost) {
        if (HookControlCenterIfLoaded()) {
            Wh_ApplyHookOperations();
        }
        return;
    }
    if (HookTaskbarModulesIfLoaded()) {
        ApplyTaskbarModuleHooks();
    }

    g_startThread =
        CreateThread(nullptr, 0, StartThreadProc, nullptr, 0, nullptr);
    if (!g_startThread) {
        Wh_Log(L"Failed to create the start thread");
    }
}

// The hooks are still active here, which keeps the menus protected until the
// tray is back.
void Wh_ModBeforeUninit() {
    g_unloading = true;
    if (g_isShellHost || g_inert) {
        return;
    }

    // First, so that no bar window is created from here on.
    SetEvent(g_unloadEvent);
    if (g_startThread) {
        WaitForSingleObject(g_startThread, INFINITE);
        CloseHandle(std::exchange(g_startThread, nullptr));
    }

    RestoreNotificationCenter();

    if (HWND barWnd = g_barWnd) {
        // Posted, not sent, so that XAML runs outside a SendMessage.
        PostMessageW(barWnd, WM_BAR_TEARDOWN, 0, 0);
        while (WaitForSingleObject(g_teardownDoneEvent, 100) == WAIT_TIMEOUT) {
            if (!IsWindow(barWnd)) {
                break;
            }
        }
        // Returns only once the thread is back in its message loop, i.e. out of
        // this DLL's code.
        SendMessageW(g_taskbarWnd, WM_NULL, 0, 0);
    }

    SetEvent(g_appBarStopEvent);
    if (HANDLE thread = g_appBarThread.exchange(nullptr)) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
}

void Wh_ModUninit() {
    if (g_inert) {
        Wh_DeleteValue(kSetupInProgress);
    } else if (!g_isShellHost) {
        ReleaseGlobals();
    }
}
