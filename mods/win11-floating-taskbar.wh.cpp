// ==WindhawkMod==
// @id              win11-floating-taskbar
// @name            Win11 Floating Taskbar
// @description     Makes the taskbar float and hide automatically, with Widgets, apps, tray and clock on one rounded background
// @version         1.0
// @author          Daniel
// @github          https://github.com/dpnnl
// @include         explorer.exe
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @include         windhawk-mod-uiaccess.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -ldwmapi -lshcore -lshell32 -lgdi32 -ladvapi32
// ==/WindhawkMod==

// Credits: getting the taskbar XamlRoot (CTaskBand -> TaskbarHost) and the
// signature of the hidden icons popup positioning function were adapted from
// "Taskbar multi-tray", Copyright (c) EDM115, MIT license
// (https://github.com/ramensoftware/windhawk-mods), which in turn credits
// https://github.com/m417z/my-windhawk-mods.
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
# Win11 Floating Taskbar

Widgets (weather), Start, apps, tray icons and clock sit on one floating bar,
and the taskbar always hides automatically. It works with the taskbar at the
bottom or at the top. From Windows build 26340 it also works on the left or
right side, in a simpler form (see below); before that build, where Windows
doesn't hide such a taskbar, the mod does nothing until it is horizontal again.

![Screenshot](https://raw.githubusercontent.com/dpnnl/win11-floating-taskbar/main/screenshot.png)

## How it differs from similar mods

[Floating Taskbar](https://windhawk.net/mods/floating-taskbar) also makes the
taskbar a floating rounded bar, and offers colors, gradient, blur and corner
radius. This mod has none of those appearance options. It is about an
auto-hiding bar: it always hides without changing the Windows option, waits
before hiding and hides at once on a click outside, can stay shown on the empty
desktop, takes its width as a percentage of the screen, also works with the
taskbar at the top, and places the Widgets board and the calendar next to the
bar.

## Details

The "Width" setting is the width of the bar, as a percentage of the width of its
monitor:

- **0** (default): as wide as its content, centred.
- **1 to 100**: that percentage of the screen, centred, with at least 6 px left on
  each side (100 spans the screen). The Widgets button goes to the left end of the
  bar and the tray to the right end, while the buttons follow the Windows taskbar
  alignment (centre or left), moving aside only as needed to fit. If the
  percentage is too small for the content, the bar is as wide as its content.

The bar has a background with rounded corners, a border on all four sides and a
gap to the screen edge. So that the spacing around the buttons is equal on all
four sides, the taskbar grows from 48 to 64 px (only with the normal button
size; restored when the mod is disabled). This also applies to secondary
monitors, each with the percentage of its own screen.

Quick Settings, the calendar/notifications, the hidden icons menu and the Widgets
board open next to the bar, with the same 6 px margin as the bar. Except for the
hidden icons menu, this applies to the primary monitor only.

A hidden bar is revealed by pushing the mouse against the screen edge right under
(or over) the bar, not along the whole edge.

The Windows auto-hide option is not changed: it keeps your choice, which applies
again when the mod is disabled.

When the mouse leaves the bar, it only hides after "Hide delay" (1 second by
default). If the mouse comes back before that, the bar stays shown, and a click
outside it hides it right away.

Explorer can't see clicks on apps running as administrator. With Windhawk 2.0, a
small process of the mod with UIAccess, without administrator rights, watches
for them: it only tells Explorer where each click landed. With older versions,
on those apps the bar hides after the delay.

With "Show and hide animation" set to "Elastic bounce", the bar jumps in and out
with a springy motion of its own instead of the Windows slide. It only goes a few
pixels past its place, as that is what fits in the taskbar window.

With "Show the taskbar on the empty desktop", a monitor without visible app
windows keeps its taskbar shown.

On the left or right side the bar is as thick as at the bottom, the buttons,
Widgets and tray stay where Windows puts them along it, and "Width" is a percentage
of the height of the screen. The elastic bounce moves towards that side, and
Quick Settings, the hidden icons menu and the Widgets board open beside the bar.
The calendar/notifications is left where Windows puts it.

Don't enable it together with another floating taskbar mod.

**Safety:** the mod starts along with Explorer. If Explorer closes unexpectedly
while the mod is being set up (until about 10 seconds after it takes effect),
the mod does nothing from the next Explorer start on. This prevents a crash loop.
To try again, disable and enable the mod, or change one of its settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- width: 0
  $name: Width
  $description: >-
    Width of the floating bar, as a percentage of the screen width (1-100), or
    of its height with the taskbar on a side. 0 is as wide as its content.
- showTaskbarOnDesktop: false
  $name: Show the taskbar on the empty desktop
  $description: On a monitor without visible app windows, the taskbar stays shown.
- hideDelayMs: 1000
  $name: Hide delay (ms)
  $description: >-
    Time the taskbar stays shown after the mouse leaves it, in milliseconds
    (0-10000). 1000 is 1 second; 0 hides it right away.
- animation: windows
  $name: Show and hide animation
  $description: How the taskbar comes in and goes away.
  $options:
  - windows: Windows slide
  - bounce: Elastic bounce
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

// Windhawk 2.0: the mod also runs in a process of its own (see "Clicks on
// elevated apps").
#if __has_include(<windhawk_tool_mod.h>)
#define WH_TOOL_MOD_HYBRID
#include <windhawk_tool_mod.h>
#endif

#include <dwmapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <unknwn.h>

#include <winrt/base.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>

namespace wf = winrt::Windows::Foundation;
namespace wuc = winrt::Windows::UI::Composition;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

////////////////////////////////////////////////////////////////////////////////
// Constants and state

constexpr WCHAR kHostClassName[] = L"Daniel.Taskbar." WH_MOD_ID;
constexpr WCHAR kAppBarClassName[] = L"Daniel.AppBar." WH_MOD_ID;
constexpr WCHAR kTrayFrameClass[] = L"SystemTray.SystemTrayFrame";

// Messages of the hidden host window (taskbar thread).
constexpr UINT WM_HOST_SETUP = WM_APP + 1;
constexpr UINT WM_HOST_TEARDOWN = WM_APP + 2;
constexpr UINT WM_HOST_AUTOHIDE = WM_APP + 3;
constexpr UINT WM_HOST_WINDOWS = WM_APP + 4;
constexpr UINT WM_HOST_CLICK = WM_APP + 5;

// AppBar window message (its own thread).
constexpr UINT WM_APPBAR_CALLBACK = WM_APP + 1;

constexpr UINT_PTR kTimerVerify = 1;
constexpr UINT_PTR kTimerDock = 2;
constexpr UINT_PTR kTimerWindows = 3;
constexpr UINT_PTR kTimerPanel = 4;
constexpr UINT_PTR kTimerSetup = 5;
constexpr UINT_PTR kTimerSettled = 6;
constexpr UINT_PTR kTimerHide = 7;
// How often the mouse is looked for while a hide is pending.
constexpr UINT kHidePollMs = 50;
// At sign-in the taskbar window exists long before its content, and right after
// a reload it may not be laid out yet. So the first phase waits for it, for up
// to two minutes. Errors get fewer attempts.
constexpr UINT kSetupRetryMs = 500;
constexpr int kSetupMaxAttempts = 240;
constexpr int kSetupMaxErrors = 20;
// The second phase also waits for layout.
constexpr UINT kVerifyDelayMs = 2000;
constexpr int kVerifyMaxAttempts = 10;
// How long the mod must run before the setup counts as survived. Covers the
// first changes to the taskbar, which come after the tray is verified.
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
// TaskbarExpandCollapseReason: pointer-over state changed.
constexpr int kReasonPointerOverChanged = 7;
// Right after a click elsewhere, Windows asks for a moment to keep the taskbar.
constexpr ULONGLONG kClickHideMs = 500;
// Window events are gathered for this long before the windows are looked at.
constexpr UINT kWindowSyncDelayMs = 200;
constexpr UINT kDockSyncMs = 1000;
constexpr int kDockMaxFailures = 3;
constexpr int kDockMaxAttempts = 15;
// Floating taskbar, in DIPs. The gap above and below the background is the
// same, so the content is not shifted vertically: when auto-hidden, only the
// window's last rows stay on screen, and without content there the screen edge
// does not detect the mouse. The smaller gap is for a taskbar that keeps its native height.
constexpr double kDockGap = 6;
constexpr double kDockNativeGap = 3;
constexpr double kDockPadding = 4;
// The least space between a background of set width and the sides of the screen.
constexpr double kDockSideMargin = 6;
// The panels sit as far from the sides of the screen and from the floating
// background as the background sits from the sides. Their windows are larger
// than what is drawn by these insets; the Widgets board also has an invisible
// border.
constexpr int kFlyoutInset = 13;
constexpr int kBoardInset = 17;
// The empty space Windows leaves between the highlight and the outer edge of the
// Widgets button and of the tray (which includes the show desktop strip). Taken
// off so that the highlights sit as far from the sides of the background as from
// its top and bottom.
constexpr double kDockWidgetsTrim = 10;
constexpr double kDockTrayTrim = 10;
// Without the show desktop strip, as on secondary monitors, the tray ends
// closer to its last button.
constexpr double kDockTrayTrimNoStrip = 2;
// Button highlight and the native inset between it and the item's side edge.
constexpr double kDockHighlight = 40;
constexpr double kDockItemInset = 2;
// Height that gives the highlight the same spacing above and below as on the
// sides.
constexpr double kNativeTaskbarHeight = 48;
constexpr double kDockTaskbarHeight =
    2 * kDockGap + kDockHighlight + 2 * (kDockPadding + kDockItemInset);
constexpr int kDockMaxResizeAttempts = 4;
constexpr double kDockRadius = 8;
// From this build on, Windows auto-hides a vertical taskbar. Before it, a
// vertical taskbar froze with auto-hide forced.
constexpr DWORD kVerticalAutoHideBuild = 26340;
// The "Elastic bounce" animation. The bar goes past its place by 1 DIP less than
// the gap around the background, as the window clips whatever leaves it.
constexpr UINT kBounceShowMs = 433;
constexpr UINT kBounceHideMs = 173;
// Once hidden, the bar holds still until the Windows slide is over, so that
// removing our offset changes nothing.
constexpr UINT kBounceHideTotalMs = 550;
constexpr double kBounceOvershoot = kDockGap - 1;
// Each swing back when showing, as a share of the one before.
constexpr float kBounceRebound = 0.4f;

struct SavedValue {
    wux::DependencyObject object{nullptr};
    wux::DependencyProperty property{nullptr};
    wf::IInspectable value{nullptr};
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
    // Scalars "left", "right", "height" and the fallback timer "t". On a
    // vertical taskbar, "left" and "right" are the top and bottom ends, and
    // "height" is the thickness.
    wuc::CompositionPropertySet ends{nullptr};
    std::vector<DockItem> items;
    // Position of the repeater's parent, and widths reserved for Widgets and
    // for the tray.
    float origin = 0;
    float widgetsWidth = 0;
    float trayWidth = 0;
    // Final ends, and the span covered while getting there.
    float left = 0;
    float right = 0;
    float heldLeft = 0;
    float heldRight = 0;
    ULONGLONG changed = 0;
};

// The mod's own show or hide motion, while it runs.
struct DockBounce {
    // The translated element, an ancestor of everything on the bar.
    wux::UIElement element{nullptr};
    // Scalar "y", the offset from the shown position: horizontal on a
    // vertical taskbar.
    wuc::CompositionPropertySet offset{nullptr};
    wuc::CompositionScopedBatch batch{nullptr};
    // Revoked by token: the batch has no weak references, which auto_revoke
    // needs.
    winrt::event_token completed{};
    // Explorer's collapsed rows wait until the bar is out of view.
    bool hiding = false;
};

struct Dock {
    HWND window = nullptr;
    bool primary = false;
    // Made for a taskbar at the left or right side.
    bool vertical = false;
    wux::FrameworkElement content{nullptr};
    wux::FrameworkElement frame{nullptr};
    wux::FrameworkElement root{nullptr};
    wux::FrameworkElement repeater{nullptr};
    wux::Shapes::Rectangle fill{nullptr};
    wux::Shapes::Shape stroke{nullptr};
    // The tray's content.
    wux::FrameworkElement tray{nullptr};
    // Its show desktop strip, which secondary monitors don't have.
    wux::FrameworkElement showDesktop{nullptr};
    // The SystemTrayFrame whose animations are stopped.
    wux::FrameworkElement trayFrame{nullptr};
    void* trayImpl = nullptr;
    std::vector<SavedValue> saved;
    std::vector<DockShift> shifts;
    // Elements that move with an end of the background (FollowDockEnd).
    std::vector<wux::UIElement> followers;
    // Background tied to the icons' slide, and the native clips that were
    // removed.
    wuc::Visual slide{nullptr};
    std::vector<std::pair<wuc::Visual, wuc::CompositionClip>> clips;
    wux::FrameworkElement::LayoutUpdated_revoker layout;
    bool tall = false;
    int failures = 0;
    // Span along the taskbar, in window pixels, that the window region is
    // limited to.
    int regionStart = 0;
    int regionEnd = 0;
    DockShape shape;
    DockBounce bounce;
    // Explorer's own region, to clip and later to give back.
    bool hasNativeRegion = false;
    RECT nativeRegion{};
};

// Expansion of one taskbar, to delay hiding it.
struct HideState {
    HWND taskbar = nullptr;
    void* coordinator = nullptr;
    // The last decision given to Windows.
    bool expanded = false;
    // When the pending hide takes effect; 0 if none is pending.
    ULONGLONG deadline = 0;
    // After a click outside, stays hidden until then.
    ULONGLONG clickedUntil = 0;
};

struct ModState {
    // The primary taskbar's SystemTrayFrame, checked once after layout.
    wux::FrameworkElement tray{nullptr};

    std::vector<std::unique_ptr<Dock>> docks;
    // Failures per window, to give up on an unsupported taskbar.
    std::vector<std::pair<HWND, int>> dockAttempts;
    // Ticks in which the window did not follow the new height.
    int resizeAttempts = 0;
    bool resizeFailed = false;
    // Taskbar alignment.
    bool leftAligned = false;
    // Taskbars kept expanded because their monitor has no app window, and the
    // ViewCoordinator seen for each taskbar.
    std::vector<HWND> desktopTaskbars;
    std::vector<std::pair<HWND, void*>> coordinators;
    std::vector<HideState> hideStates;
    // The last decision for each taskbar, to bounce only when it changes.
    std::vector<std::pair<HWND, bool>> expansions;
    // The taskbar is at the left or right side.
    bool vertical = false;
    // It is, and Windows can't hide it there: everything is undone until it
    // isn't.
    bool suspended = false;
};

// Only accessed on the taskbar thread. A raw pointer so that no global
// destructor runs on DLL unload or at process exit.
ModState* g_state = nullptr;

std::atomic<HWND> g_taskbarWnd{nullptr};
// Never shown: it only runs the timers and messages.
std::atomic<HWND> g_hostWnd{nullptr};
std::atomic<bool> g_unloading{false};
// Width of the background, in percent of the screen; 0 fits the content.
int g_width = 0;
bool g_showTaskbarOnDesktop = false;
// How long the taskbar stays shown after the mouse leaves it.
int g_hideDelayMs = 0;
// Show and hide with the mod's animation instead of the Windows slide.
bool g_bounceAnimation = false;
// Internal SystemTrayFrame objects whose collapse animations are stopped.
// Taskbar thread only.
std::vector<void*> g_dockTrayImpls;
std::atomic<bool> g_autoHideActive{false};

HANDLE g_teardownDoneEvent = nullptr;
HANDLE g_appBarStopEvent = nullptr;
std::atomic<HANDLE> g_appBarThread{nullptr};
// Set once the SystemTray.dll hooks, without which nothing may be changed, are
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

using ShowAndPositionOverflow_t = void(WINAPI*)(void* pThis, POINT point);
ShowAndPositionOverflow_t ShowAndPositionOverflow_Original;

void* SystemTrayFrame_vftable;

using InitializeExpandCollapseAnimation_t = void(WINAPI*)(void* pThis);
InitializeExpandCollapseAnimation_t InitializeExpandCollapseAnimation_Original;

using SystemTrayInCollapsedTaskbarAnimation_t = void(WINAPI*)(void* pThis);
SystemTrayInCollapsedTaskbarAnimation_t
    SystemTrayInCollapsedTaskbarAnimation_Original;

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
    // 32-bit builds only run in Windhawk's own processes, without a taskbar.
    size_t elementOffset = 0;
    return nullptr;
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

// When the taskbar collapses, two expression animations on the
// SystemTrayFrame's Visual, tied to the taskbar's progress, set its opacity to
// 0 and push it down. They are stopped: the slide of the repeater already
// carries the tray with the buttons. InitializeExpandCollapseAnimation
// recreates them.
bool IsStoppedTrayImpl(void* impl) {
    return std::find(g_dockTrayImpls.begin(), g_dockTrayImpls.end(), impl) !=
           g_dockTrayImpls.end();
}

void WINAPI InitializeExpandCollapseAnimation_Hook(void* pThis) {
    if (IsStoppedTrayImpl(pThis)) {
        return;
    }
    InitializeExpandCollapseAnimation_Original(pThis);
}

// On collapse, Windows also replaces the opacity expression with a key frame
// animation that keeps the tray invisible until near its end.
void WINAPI SystemTrayInCollapsedTaskbarAnimation_Hook(void* pThis) {
    if (IsStoppedTrayImpl(pThis)) {
        return;
    }
    SystemTrayInCollapsedTaskbarAnimation_Original(pThis);
}

// Returns the internal object of a SystemTrayFrame, or nullptr if unknown.
void* TrayFrameImpl(wux::FrameworkElement const& tray) {
    if (!SystemTrayFrame_vftable || !InitializeExpandCollapseAnimation_Original) {
        return nullptr;
    }
    // The identity interface is at +0x18 in the object (vtable, inner XAML
    // object, counter). The vtable confirms the layout.
    auto identity = tray.as<wf::IUnknown>();
    void** impl = static_cast<void**>(winrt::get_abi(identity)) - 3;
    return *impl == SystemTrayFrame_vftable ? impl : nullptr;
}

void ShowTrayFrame(wux::FrameworkElement const& tray) {
    auto visual = wuxh::ElementCompositionPreview::GetElementVisual(tray);
    visual.StopAnimation(L"Opacity");
    visual.StopAnimation(L"TransformMatrix");
    visual.Opacity(1);
    visual.TransformMatrix(wf::Numerics::float4x4::identity());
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
// A hidden AppBar that takes no screen space, registered to be told when the
// auto-hide state changes. SHAppBarMessage sends synchronous messages to the
// taskbar; using another thread avoids reentrancy on the taskbar's thread.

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
                PostMessageW(g_hostWnd, WM_HOST_WINDOWS, 0, 0);
            }
            return 0;

        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

DWORD WINAPI AppBarThreadProc(void*) {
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
        // Also gives the hook the object that ForceAutoHide needs.
        ReadAutoHideState();
        PostMessageW(g_hostWnd, WM_HOST_AUTOHIDE, 0, 0);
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

    g_autoHideActive = false;
    if (registered) {
        APPBARDATA removeData{.cbSize = sizeof(removeData), .hWnd = hWnd};
        SHAppBarMessage(ABM_REMOVE, &removeData);
    }
    DestroyWindow(hWnd);
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Bottom taskbar height
//
// Only the normal size (48) changes. The new height is set directly on the
// TaskbarFrame, where taskbar.dll takes the window height from, and
// GetFrameSize keeps it when Windows recalculates. If the window does not
// follow, everything reverts to 48. A taskbar at a side gets the same as its
// width.

std::atomic<bool> g_tallTaskbar{false};

// At the left or right side of the screen.
bool IsTaskbarVertical() {
    RECT rect{};
    return GetWindowRect(g_taskbarWnd, &rect) &&
           rect.bottom - rect.top > rect.right - rect.left;
}

bool IsTaskbarAtTop() {
    RECT rect{};
    MONITORINFO info{.cbSize = sizeof(info)};
    return !IsTaskbarVertical() && GetWindowRect(g_taskbarWnd, &rect) &&
           GetMonitorInfoW(
               MonitorFromWindow(g_taskbarWnd, MONITOR_DEFAULTTONEAREST),
               &info) &&
           rect.top + rect.bottom < info.rcMonitor.top + info.rcMonitor.bottom;
}

// The primary taskbar is on the primary monitor. Its window is not asked for the
// monitor: while collapsed, most of it may be on the one next to it.
bool IsTaskbarAtLeft() {
    RECT rect{};
    MONITORINFO info{.cbSize = sizeof(info)};
    return IsTaskbarVertical() && GetWindowRect(g_taskbarWnd, &rect) &&
           GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY),
                           &info) &&
           rect.left + rect.right < info.rcMonitor.left + info.rcMonitor.right;
}

bool CanHideVerticalTaskbar() {
    static const bool supported = [] {
        // Not subject to the manifest of the process, unlike GetVersionEx.
        using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
        auto rtlGetVersion = reinterpret_cast<RtlGetVersion_t>(GetProcAddress(
            GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
        OSVERSIONINFOW version{.dwOSVersionInfoSize = sizeof(version)};
        return rtlGetVersion && rtlGetVersion(&version) == 0 &&
               version.dwBuildNumber >= kVerticalAutoHideBuild;
    }();
    return supported;
}

int TallDockHeight() {
    return static_cast<int>(g_tallTaskbar ? kDockTaskbarHeight
                                          : kNativeTaskbarHeight);
}

// Distance from the taskbar's screen edge to the nearest side of a panel window
// with this inset, in DIPs.
int FlyoutWindowBottom(int inset) {
    double gap = g_tallTaskbar ? kDockGap : kDockNativeGap;
    return TallDockHeight() + static_cast<int>(kDockSideMargin - gap) - inset;
}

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
    if (!g_tallTaskbar) {
        return;
    }
    // The thickness is cy, or cx at a side.
    bool vertical = IsTaskbarVertical();
    LONG& thickness = vertical ? size->cx : size->cy;
    UINT dpi = vertical ? dpiX : dpiY;
    if (thickness == MulDiv(static_cast<int>(kNativeTaskbarHeight), dpi, 96)) {
        thickness = MulDiv(static_cast<int>(kDockTaskbarHeight), dpi, 96);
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

// The height, or the width of a taskbar at a side.
bool HasTaskbarThickness(HWND window, double thickness) {
    RECT rect{};
    return GetWindowRect(window, &rect) &&
           std::min(rect.bottom - rect.top, rect.right - rect.left) ==
               MulDiv(static_cast<int>(thickness), GetDpiForWindow(window), 96);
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
// rounded rectangle, with a border in the color of the native top line
// (BackgroundStroke, which is made invisible). Every changed value is saved and
// restored.
//
// Centering the buttons is left to Windows: shifting the content to correct it
// made the taskbar jump while the icons were being rearranged. The background
// also holds the Widgets button and the tray, shifted next to the buttons
// (width 0) or at the ends of a background of set width. The group as wide as
// its content is centered by shifting the RootGrid, which keeps still while
// Windows keeps the buttons centered. TaskbarFrameRepeater must not get a RenderTransform: Windows
// animates the TransformMatrix of its Visual when collapsing and showing the
// taskbar, and XAML would overwrite that animation.
//
// On a vertical taskbar the margins are at the sides and nothing moves along it:
// the background covers the buttons, Widgets and the tray where Windows puts
// them. Across it, the RootGrid is shifted to center them.

using SetWindowRgn_t = decltype(&SetWindowRgn);
SetWindowRgn_t SetWindowRgn_Original;

// The mouse only reaches the taskbar where it is drawn: its window region is cut
// to the current length of the background, so the rest of the screen edge neither
// reveals it nor blocks clicks. Only the span along the taskbar is ours; across
// it, the region is whatever Explorer set.
HRGN CreateDockRegion(Dock const& dock) {
    RECT rect = dock.vertical
                    ? RECT{0, dock.regionStart, SHRT_MAX, dock.regionEnd}
                    : RECT{dock.regionStart, 0, dock.regionEnd, SHRT_MAX};
    if (dock.hasNativeRegion) {
        RECT native = dock.nativeRegion;
        if (dock.vertical) {
            rect.top = std::max(rect.top, native.top);
            rect.bottom = std::min(rect.bottom, native.bottom);
            if (!dock.bounce.hiding) {
                rect.left = native.left;
                rect.right = native.right;
            }
        } else {
            rect.left = std::max(rect.left, native.left);
            rect.right = std::min(rect.right, native.right);
            if (!dock.bounce.hiding) {
                rect.top = native.top;
                rect.bottom = native.bottom;
            }
        }
    }
    return CreateRectRgnIndirect(&rect);
}

void ApplyDockRegion(Dock& dock, int start, int end) {
    if (!SetWindowRgn_Original || end <= start ||
        (start == dock.regionStart && end == dock.regionEnd)) {
        return;
    }
    if (dock.regionEnd == 0) {
        int kind = GetWindowRgnBox(dock.window, &dock.nativeRegion);
        dock.hasNativeRegion = kind != ERROR;
    }
    dock.regionStart = start;
    dock.regionEnd = end;
    SetWindowRgn_Original(dock.window, CreateDockRegion(dock), TRUE);
}

void RestoreDockRegion(Dock& dock) noexcept {
    if (std::exchange(dock.regionEnd, 0) == 0) {
        return;
    }
    dock.regionStart = 0;
    SetWindowRgn_Original(dock.window,
                          dock.hasNativeRegion
                              ? CreateRectRgnIndirect(&dock.nativeRegion)
                              : nullptr,
                          TRUE);
}

// Explorer sets the region too: remember its own and keep ours applied.
int WINAPI SetWindowRgn_Hook(HWND hWnd, HRGN hRgn, BOOL bRedraw) {
    // g_state belongs to the taskbar thread.
    if (g_state &&
        GetWindowThreadProcessId(g_taskbarWnd, nullptr) ==
            GetCurrentThreadId()) {
        for (auto& dock : g_state->docks) {
            if (dock->window != hWnd || dock->regionEnd == 0) {
                continue;
            }
            dock->hasNativeRegion =
                hRgn && GetRgnBox(hRgn, &dock->nativeRegion) != ERROR;
            HRGN clipped = CreateDockRegion(*dock);
            if (!hRgn) {
                return SetWindowRgn_Original(hWnd, clipped, bRedraw);
            }
            if (dock->bounce.hiding) {
                // Its rows (columns at a side) are applied when the bounce
                // ends.
                CombineRgn(hRgn, clipped, nullptr, RGN_COPY);
            } else {
                CombineRgn(hRgn, hRgn, clipped, RGN_AND);
            }
            DeleteObject(clipped);
            break;
        }
    }
    return SetWindowRgn_Original(hWnd, hRgn, bRedraw);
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

// Position in the window, without the element's own shift.
wf::Point LayoutPosition(wux::UIElement const& element) {
    auto parent =
        wuxm::VisualTreeHelper::GetParent(element).as<wux::UIElement>();
    auto offset = element.ActualOffset();
    return parent.TransformToVisual(nullptr).TransformPoint(
        {offset.x, offset.y});
}

// Shifts the element to start at x. A child of the repeater keeps the height
// Windows gave it, the same as the buttons'. The tray draws at the native height
// from its top, whatever height it reports: that top goes where the buttons' is,
// around centerY.
void PlaceOnDock(Dock& dock,
                 wux::FrameworkElement const& element,
                 double x,
                 double centerY) {
    auto position = LayoutPosition(element);
    double y = IsDescendantOf(element, dock.repeater)
                   ? 0
                   : std::round(centerY - kNativeTaskbarHeight / 2 - position.Y);
    SetShift(dock, element, std::round(x - position.X), y);
}

// The tray is in the repeater, but Windows keeps it still while the buttons
// slide, and above them when the taskbar is taller than native. It goes on the
// tray's content, as Windows rewrites the SystemTrayFrame's Visual. What holds
// it still also cancels the offset of its ancestors, so during a bounce it takes
// that offset itself.
void SetTraySlide(Dock& dock, wuc::CompositionPropertySet const& bounce) {
    auto visual =
        wuxh::ElementCompositionPreview::GetElementVisual(dock.tray);
    if (dock.vertical) {
        // The slide is assumed to be sideways; both axes, in case it isn't.
        auto icons =
            wuxh::ElementCompositionPreview::GetElementVisual(dock.repeater);
        auto slide = visual.Compositor().CreateExpressionAnimation(
            bounce ? L"bounce.y + ends.lift"
                   : L"icons.TransformMatrix._41 + ends.lift");
        if (bounce) {
            slide.SetReferenceParameter(L"bounce", bounce);
        } else {
            slide.SetReferenceParameter(L"icons", icons);
        }
        slide.SetReferenceParameter(L"ends", dock.shape.ends);
        visual.StartAnimation(L"Translation.X", slide);
        slide.Expression(bounce ? L"0" : L"icons.TransformMatrix._42");
        visual.StartAnimation(L"Translation.Y", slide);
        return;
    }
    auto slide = visual.Compositor().CreateExpressionAnimation(
        bounce ? L"bounce.y + ends.lift"
               : L"icons.TransformMatrix._42 + ends.lift");
    if (bounce) {
        slide.SetReferenceParameter(L"bounce", bounce);
    } else {
        slide.SetReferenceParameter(
            L"icons",
            wuxh::ElementCompositionPreview::GetElementVisual(dock.repeater));
    }
    slide.SetReferenceParameter(L"ends", dock.shape.ends);
    visual.StartAnimation(L"Translation.Y", slide);
}

bool IsTrayFollowing(Dock const& dock) {
    return dock.tray && std::find(dock.followers.begin(), dock.followers.end(),
                                  dock.tray) != dock.followers.end();
}

// While Windows animates the buttons, moves an element with its end of the
// background. The left one, a child of the repeater, also cancels the animation
// Windows runs on its own position. Only the drawing moves: the mouse reaches the
// element at its final place.
void FollowDockEnd(Dock& dock, wux::UIElement const& element, bool left) {
    if (std::find(dock.followers.begin(), dock.followers.end(), element) !=
        dock.followers.end()) {
        return;
    }
    wuxh::ElementCompositionPreview::SetIsTranslationEnabled(element, true);
    auto visual = wuxh::ElementCompositionPreview::GetElementVisual(element);
    auto animation = visual.Compositor().CreateExpressionAnimation(
        left ? L"ends.left - ends.leftGoal + ends.leftOffset - self.Offset.X"
             : L"ends.right - ends.rightGoal");
    animation.SetReferenceParameter(L"ends", dock.shape.ends);
    animation.SetReferenceParameter(L"self", visual);
    dock.followers.push_back(element);
    visual.StartAnimation(L"Translation.X", animation);

    if (element == dock.tray) {
        SetTraySlide(dock, nullptr);
    }
}

// On a vertical taskbar the tray stays where Windows puts it, and only has to
// slide with the buttons.
void FollowTraySlide(Dock& dock) {
    if (IsTrayFollowing(dock)) {
        return;
    }
    wuxh::ElementCompositionPreview::SetIsTranslationEnabled(dock.tray, true);
    dock.followers.push_back(dock.tray);
    SetTraySlide(dock, nullptr);
}

void RestoreDockFollowers(Dock& dock) noexcept {
    for (auto const& element : dock.followers) {
        try {
            auto visual =
                wuxh::ElementCompositionPreview::GetElementVisual(element);
            visual.StopAnimation(L"Translation.X");
            visual.StopAnimation(L"Translation.Y");
            visual.Properties().InsertVector3(L"Translation", {});
            wuxh::ElementCompositionPreview::SetIsTranslationEnabled(element,
                                                                     false);
        } catch (...) {
        }
    }
    dock.followers.clear();
}

// Ties the position of a visual to the slide of the buttons: down or up, or
// sideways on a vertical taskbar. The latter is an assumption, so both axes are
// followed there.
void FollowIconsSlide(Dock& dock, wuc::Visual const& visual) {
    auto animation = visual.Compositor().CreateExpressionAnimation(
        dock.vertical ? L"Matrix4x4.CreateFromTranslation(Vector3("
                        L"icons.TransformMatrix._41, "
                        L"icons.TransformMatrix._42, 0))"
                      : L"Matrix4x4.CreateFromTranslation("
                        L"Vector3(0, icons.TransformMatrix._42, 0))");
    animation.SetReferenceParameter(
        L"icons",
        wuxh::ElementCompositionPreview::GetElementVisual(dock.repeater));
    visual.StartAnimation(L"TransformMatrix", animation);
}

// The tray's own animations are stopped: it slides with the buttons instead,
// like the background.
void ResumeDockTrayCollapse(Dock& dock) noexcept {
    auto frame = std::exchange(dock.trayFrame, nullptr);
    void* impl = std::exchange(dock.trayImpl, nullptr);
    if (!impl) {
        return;
    }
    std::erase(g_dockTrayImpls, impl);
    try {
        if (frame.IsLoaded()) {
            auto visual =
                wuxh::ElementCompositionPreview::GetElementVisual(frame);
            visual.StopAnimation(L"TransformMatrix");
            visual.TransformMatrix(wf::Numerics::float4x4::identity());
            InitializeExpandCollapseAnimation_Original(impl);
        }
    } catch (...) {
    }
}

void StopDockTrayCollapse(Dock& dock, wux::FrameworkElement const& frame) {
    if (dock.trayFrame == frame) {
        return;
    }
    ResumeDockTrayCollapse(dock);
    void* impl = TrayFrameImpl(frame);
    if (!impl) {
        return;
    }
    dock.trayFrame = frame;
    dock.trayImpl = impl;
    g_dockTrayImpls.push_back(impl);
    ShowTrayFrame(frame);
}

bool IsTaskbarLeftAligned() {
    DWORD value = 1, size = sizeof(value);
    return RegGetValueW(
               HKEY_CURRENT_USER,
               L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\"
               L"Advanced",
               L"TaskbarAl", RRF_RT_REG_DWORD, nullptr, &value,
               &size) == ERROR_SUCCESS &&
           value == 0;
}

bool IsShown(wux::FrameworkElement const& element) {
    return element && element.Visibility() == wux::Visibility::Visible &&
           element.ActualWidth() > 0;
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

void SetWidth(wux::FrameworkElement const& element, double width) {
    if (element.Width() != width) {
        element.Width(width);
    }
}

void SetFrameWidth(Dock& dock, double width) {
    SetWidth(dock.frame, width);
    auto parent = wuxm::VisualTreeHelper::GetParent(dock.frame)
                      .try_as<wux::FrameworkElement>();
    if (parent && parent.Width() > 0) {
        SetWidth(parent, width);
    }
}

// The same for a taskbar at a side, where the thickness is the width.
void ApplyDockWidth(Dock& dock) {
    if (dock.repeater.Width() != kNativeTaskbarHeight) {
        SaveValue(dock, dock.repeater, wux::FrameworkElement::WidthProperty());
        dock.repeater.Width(kNativeTaskbarHeight);
    }
    if (dock.frame.MaxWidth() < kDockTaskbarHeight) {
        SaveValue(dock, dock.frame,
                  wux::FrameworkElement::MaxWidthProperty());
        dock.frame.MaxWidth(kDockTaskbarHeight);
    }
    dock.tall = true;
    SetFrameWidth(dock, kDockTaskbarHeight);
}

void ApplyDockHeight(Dock& dock) {
    if (dock.vertical) {
        ApplyDockWidth(dock);
        return;
    }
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
        // Unset, the frame fills the window: for a side, and for a horizontal
        // frame whose taskbar has just moved to one.
        if (dock.vertical) {
            SetFrameWidth(dock, NAN);
        } else {
            SetFrameHeight(dock,
                           IsTaskbarVertical() && CanHideVerticalTaskbar()
                               ? NAN
                               : kNativeTaskbarHeight);
        }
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
    FollowIconsSlide(dock, visual);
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

// Ends our motion: the bar is where Windows puts it again, and gets the rows
// Explorer asked for meanwhile.
void RestoreDockBounce(Dock& dock) noexcept {
    DockBounce bounce = std::exchange(dock.bounce, {});
    if (!bounce.element) {
        return;
    }
    try {
        if (bounce.batch) {
            bounce.batch.Completed(bounce.completed);
        }
        auto visual = wuxh::ElementCompositionPreview::GetElementVisual(
            bounce.element);
        visual.StopAnimation(L"Translation.X");
        visual.StopAnimation(L"Translation.Y");
        visual.Properties().InsertVector3(L"Translation", {});
        wuxh::ElementCompositionPreview::SetIsTranslationEnabled(bounce.element,
                                                                 false);
        if (IsTrayFollowing(dock)) {
            SetTraySlide(dock, nullptr);
        }
    } catch (...) {
    }
    if (bounce.hiding && dock.regionEnd != 0) {
        SetWindowRgn_Original(dock.window, CreateDockRegion(dock), TRUE);
    }
}

void OnBounceEnd(HWND window) noexcept {
    if (!g_state || g_unloading) {
        return;
    }
    for (auto& dock : g_state->docks) {
        if (dock->window == window) {
            RestoreDockBounce(*dock);
        }
    }
}

// Shows or hides the bar with a springy motion, in place of the Windows slide.
// The slide still runs on the repeater, and the background and the tray follow
// it: it is subtracted from their common ancestor, which gets our offset. At the
// end the translation is removed, so both resting states are Windows' own.
void BounceDock(Dock& dock, bool show) {
    DockBounce& bounce = dock.bounce;
    float thickness = static_cast<float>(
        dock.vertical ? dock.frame.ActualWidth() : dock.frame.ActualHeight());
    // Towards the screen edge: down, up at the top, or to the side.
    bool backwards = dock.vertical ? IsTaskbarAtLeft() : IsTaskbarAtTop();
    float hidden = backwards ? -thickness : thickness;

    // A bounce that is still running is turned around from where it is.
    if (!bounce.element) {
        wux::UIElement element = dock.root;
        if (dock.tray && !IsDescendantOf(dock.tray, dock.root)) {
            element = dock.content;
        }
        wuxh::ElementCompositionPreview::SetIsTranslationEnabled(element, true);
        bounce.element = element;
        auto visual =
            wuxh::ElementCompositionPreview::GetElementVisual(element);
        bounce.offset = visual.Compositor().CreatePropertySet();
        bounce.offset.InsertScalar(L"y", show ? hidden : 0);
        auto animation = visual.Compositor().CreateExpressionAnimation(
            dock.vertical ? L"bounce.y - icons.TransformMatrix._41"
                          : L"bounce.y - icons.TransformMatrix._42");
        animation.SetReferenceParameter(L"bounce", bounce.offset);
        animation.SetReferenceParameter(
            L"icons",
            wuxh::ElementCompositionPreview::GetElementVisual(dock.repeater));
        visual.StartAnimation(
            dock.vertical ? L"Translation.X" : L"Translation.Y", animation);
        if (dock.vertical) {
            // In case the slide has a part along the bar (see SetTraySlide).
            animation.Expression(L"-icons.TransformMatrix._42");
            visual.StartAnimation(L"Translation.Y", animation);
        }
    }
    // Every time: the tray may have been set up again since the bounce began.
    if (IsTrayFollowing(dock)) {
        SetTraySlide(dock, bounce.offset);
    }

    auto compositor = bounce.offset.Compositor();
    double gap = g_tallTaskbar ? kDockGap : kDockNativeGap;
    // Past the shown position, away from the screen edge.
    float overshoot =
        static_cast<float>(std::min(kBounceOvershoot, gap - 1)) *
        (hidden > 0 ? -1 : 1);
    auto smooth = compositor.CreateCubicBezierEasingFunction({0.37f, 0.0f},
                                                             {0.63f, 1.0f});
    auto slide = compositor.CreateScalarKeyFrameAnimation();
    UINT duration = kBounceShowMs;
    if (show) {
        slide.InsertKeyFrame(
            0.46f, overshoot,
            compositor.CreateCubicBezierEasingFunction({0.25f, 0.6f},
                                                       {0.45f, 1.0f}));
        slide.InsertKeyFrame(0.68f, -overshoot * kBounceRebound, smooth);
        slide.InsertKeyFrame(0.86f, overshoot * kBounceRebound * kBounceRebound,
                             smooth);
        slide.InsertKeyFrame(1, 0, smooth);
    } else {
        duration = kBounceHideTotalMs;
        // The part of the animation in which the bar moves.
        float motion = static_cast<float>(kBounceHideMs) / duration;
        // A small jump before leaving.
        slide.InsertKeyFrame(0.3f * motion, overshoot, smooth);
        slide.InsertKeyFrame(
            motion, hidden,
            compositor.CreateCubicBezierEasingFunction({0.5f, 0.0f},
                                                       {0.75f, 0.5f}));
        slide.InsertKeyFrame(1, hidden);
    }
    slide.Duration(std::chrono::milliseconds(duration));

    if (bounce.batch) {
        bounce.batch.Completed(std::exchange(bounce.completed, {}));
    }
    bounce.batch =
        compositor.CreateScopedBatch(wuc::CompositionBatchTypes::Animation);
    bounce.offset.StartAnimation(L"y", slide);
    bounce.batch.End();
    HWND window = dock.window;
    bounce.completed = bounce.batch.Completed(
        [window](auto&&, auto&&) { OnBounceEnd(window); });
    bounce.hiding = !show;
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
                     float widgetsWidth,
                     float trayWidth) {
    DockShape& shape = dock.shape;
    float padding = static_cast<float>(kDockPadding);
    auto [newMin, newMax] = DockExtent(items);
    float left = newMin - padding - widgetsWidth;
    float right = newMax + padding + trayWidth;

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
            rightExtra0, rightExtra1, padding + trayWidth, shape.heldRight);

    shape.items = std::move(items);
    shape.origin = origin;
    shape.widgetsWidth = widgetsWidth;
    shape.trayWidth = trayWidth;
    shape.left = left;
    shape.right = right;
    shape.changed = GetTickCount64();
}

DockShape CreateDockShape(wuc::Compositor const& compositor, bool vertical) {
    DockShape shape;
    shape.ends = compositor.CreatePropertySet();
    for (PCWSTR name : {L"left", L"right", L"height", L"leftGoal", L"rightGoal",
                        L"leftOffset", L"lift"}) {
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
        static_cast<float>(kDockRadius),
        vertical ? L"Vector2(0, ends.left)" : L"Vector2(ends.left, 0)",
        vertical ? L"Vector2(ends.height, Max(ends.right - ends.left, 0))"
                 : L"Vector2(Max(ends.right - ends.left, 0), ends.height)"));

    // The stroke is centered on its line: inset by half to stay inside the clip.
    auto line = compositor.CreateSpriteShape(createRectangle(
        static_cast<float>(kDockRadius - 0.5),
        vertical ? L"Vector2(0.5, ends.left + 0.5)"
                 : L"Vector2(ends.left + 0.5, 0.5)",
        vertical ? L"Vector2(Max(ends.height - 1, 0), "
                   L"Max(ends.right - ends.left - 1, 0))"
                 : L"Vector2(Max(ends.right - ends.left - 1, 0), "
                   L"Max(ends.height - 1, 0))"));
    shape.brush = compositor.CreateColorBrush();
    line.StrokeBrush(shape.brush);
    line.StrokeThickness(1);
    shape.border = compositor.CreateShapeVisual();
    shape.border.Shapes().Append(line);
    return shape;
}

// Clips BackgroundFill, of size `width` by `height`, to the floating shape around
// `items`, or between `fixedEnds`, and draws its border. The border is a child of the same Visual, so it follows the slide.
void SyncDockShape(Dock& dock,
                   std::vector<DockItem> items,
                   float origin,
                   float widgetsWidth,
                   float trayWidth,
                   std::optional<std::pair<float, float>> fixedEnds,
                   float width,
                   float height) {
    auto visual =
        wuxh::ElementCompositionPreview::GetElementVisual(dock.fill);
    DockShape& shape = dock.shape;
    if (!shape.clip) {
        auto created = CreateDockShape(visual.Compositor(), dock.vertical);
        wuxh::ElementCompositionPreview::SetElementChildVisual(dock.fill,
                                                               created.border);
        shape = std::move(created);
    }
    if (visual.Clip() != shape.clip) {
        visual.Clip(shape.clip);
    }
    shape.ends.InsertScalar(L"height", dock.vertical ? width : height);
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
    if (fixedEnds) {
        // The content may have just outgrown, or fit again in, the set width:
        // drop what follows the buttons, and place them anew afterwards.
        if (!shape.items.empty()) {
            shape.ends.StopAnimation(L"left");
            shape.ends.StopAnimation(L"right");
            shape.ends.StopAnimation(L"t");
            shape.items.clear();
        }
        shape.left = fixedEnds->first;
        shape.right = fixedEnds->second;
        shape.heldLeft = shape.left;
        shape.heldRight = shape.right;
        shape.ends.InsertScalar(L"left", shape.left);
        shape.ends.InsertScalar(L"right", shape.right);
    } else if (!SameDockItems(shape.items, items) ||
               std::abs(shape.origin - origin) > 0.5f ||
               std::abs(shape.widgetsWidth - widgetsWidth) > 0.5f ||
               std::abs(shape.trayWidth - trayWidth) > 0.5f) {
        AnimateDockEnds(dock, std::move(items), origin, widgetsWidth,
                        trayWidth);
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

// Gives BackgroundFill the gap to the edges and hides the native line.
void SetDockMargin(Dock& dock, wux::Thickness const& margin) {
    if (dock.fill.Margin() != margin) {
        SaveValue(dock, dock.fill, wux::FrameworkElement::MarginProperty());
        dock.fill.Margin(margin);
    }

    if (dock.stroke.Opacity() != 0) {
        SaveValue(dock, dock.stroke, wux::UIElement::OpacityProperty());
        dock.stroke.Opacity(0);
    }
}

// A taskbar at the left or right side keeps Windows' own places for everything
// along it. The background reaches from the first element of the
// repeater to the last, the tray included, or further for a set width, which is
// a percentage of the height of the screen.
void UpdateVerticalDock(Dock& dock) {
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

    // Layout positions in the window, without the slide.
    double repeaterY = LayoutPosition(dock.repeater).Y;
    double start = height;
    double end = 0;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(dock.repeater);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(dock.repeater, i)
                         .try_as<wux::FrameworkElement>();
        if (!IsShown(child)) {
            continue;
        }
        auto offset = child.ActualOffset();
        // Recycled items are parked far off screen.
        if (offset.x < -1000 || offset.y < -1000 || offset.y > height + 100) {
            continue;
        }
        double y = repeaterY + offset.y;
        start = std::min(start, y);
        end = std::max(end, y + child.ActualHeight());
    }
    if (end <= start) {
        return;
    }
    start -= kDockPadding;
    end += kDockPadding;

    double screenHeight = dock.content.ActualHeight();
    if (g_width > 0) {
        double length = std::min(screenHeight * g_width / 100,
                                 screenHeight - 2 * kDockSideMargin);
        start = std::min(start, (screenHeight - length) / 2);
        end = std::max(end, (screenHeight + length) / 2);
    }
    start = std::max(start, kDockSideMargin);
    end = std::min(end, screenHeight - kDockSideMargin);

    // Windows puts the buttons off center, by the native line. The background is
    // moved back by as much.
    double gap = g_tallTaskbar ? kDockGap : kDockNativeGap;
    double shift = std::round(dock.root.ActualWidth() / 2 -
                              (dock.repeater.ActualOffset().x +
                               dock.repeater.ActualWidth() / 2));
    SetShift(dock, dock.root, shift, 0);
    SetDockMargin(dock, {gap - shift, 0, gap + shift, 0});
    SyncDockSlide(dock);
    double fillY = LayoutPosition(dock.fill).Y;
    SyncDockShape(dock, {}, 0, 0, 0,
                  std::pair{static_cast<float>(start - fillY),
                            static_cast<float>(end - fillY)},
                  static_cast<float>(std::max(width - 2 * gap, 0.0)),
                  static_cast<float>(height));
    // Windows draws the tray without the repeater's centering, as on a
    // horizontal taskbar.
    dock.shape.ends.InsertScalar(
        L"lift",
        g_tallTaskbar ? static_cast<float>(
                            (kDockTaskbarHeight - kNativeTaskbarHeight) / 2)
                      : 0.0f);
    if (IsShown(dock.tray)) {
        FollowTraySlide(dock);
    }

    double scale = GetDpiForWindow(dock.window) / 96.0;
    ApplyDockRegion(dock, static_cast<int>(std::floor(start * scale)),
                    static_cast<int>(std::ceil(end * scale)));
}

void UpdateDock(Dock& dock) {
    if (dock.vertical) {
        UpdateVerticalDock(dock);
        return;
    }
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

    // Everything below is in BackgroundFill coordinates, before the RootGrid's
    // shift.
    double fillX = XRelativeTo(dock.fill, host);
    double repeaterX = XRelativeTo(dock.repeater, host) - fillX;

    std::vector<DockItem> items;
    wux::FrameworkElement widgets{nullptr};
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
            widgets = child;
            continue;
        }
        items.push_back({child, static_cast<float>(repeaterX + x),
                         static_cast<float>(child.ActualWidth())});
    }
    if (items.empty()) {
        return;
    }

    double widgetsWidth =
        widgets ? widgets.ActualWidth() - kDockWidgetsTrim : 0;
    // The tray is on the background too.
    wux::FrameworkElement tray{nullptr};
    if (IsShown(dock.tray)) {
        tray = dock.tray;
    }
    double trayWidth = 0;
    if (tray) {
        trayWidth = tray.ActualWidth() - (IsShown(dock.showDesktop)
                                              ? kDockTrayTrim
                                              : kDockTrayTrimNoStrip);
    }
    auto [itemsLeft, itemsRight] = DockExtent(items);
    double left = itemsLeft - widgetsWidth - kDockPadding;
    double right = itemsRight + trayWidth + kDockPadding;
    double gap = g_tallTaskbar ? kDockGap : kDockNativeGap;

    double shiftX = 0;
    std::optional<std::pair<float, float>> fixedEnds;
    // BackgroundFill's position in the window, before the shift.
    double fillStart =
        LayoutPosition(dock.root).X + XRelativeTo(dock.fill, dock.root);
    double screenWidth = dock.content.ActualWidth();
    double maxWidth = screenWidth - 2 * kDockSideMargin;
    double barWidth = std::min(screenWidth * g_width / 100, maxWidth);
    // At the limit of the screen, the sides are kept even by wider content.
    bool acrossScreen = g_width > 0 && barWidth >= maxWidth;
    if (!acrossScreen && barWidth <= right - left) {
        shiftX =
            std::round(screenWidth / 2 - fillStart - (left + right) / 2);
    } else {
        double barLeft = (screenWidth - barWidth) / 2;
        // The repeater must not move within its parent (a layout margin
        // would): Windows draws the tray without that offset, away from where
        // it receives the mouse.
        if (!acrossScreen) {
            // Widgets and the tray go to the ends of the background: move the
            // buttons only as far as needed to leave room for them.
            double minShift = barLeft - fillStart - left;
            double maxShift = minShift + barWidth - (right - left);
            shiftX = std::round(std::clamp(0.0, minShift, maxShift));
        } else if (g_state->leftAligned) {
            // Left aligned buttons make room for the side and the Widgets
            // button.
            shiftX = std::round(kDockSideMargin + kDockPadding + widgetsWidth);
        }
        fixedEnds.emplace(
            static_cast<float>(barLeft - fillStart - shiftX),
            static_cast<float>(barLeft + barWidth - fillStart - shiftX));
    }

    SetShift(dock, dock.root, shiftX, 0);
    // The width is left whole and clipped, so that no layout pass is needed while
    // the ends move.
    SetDockMargin(dock, {0, gap, 0, gap});
    SyncDockSlide(dock);
    SyncDockShape(
        dock, std::move(items),
        static_cast<float>(repeaterX - dock.repeater.ActualOffset().x),
        static_cast<float>(widgetsWidth), static_cast<float>(trayWidth),
        fixedEnds, static_cast<float>(width),
        static_cast<float>(
            std::max(height - 2 * gap, 0.0)));

    auto start = host.TransformToVisual(nullptr).TransformPoint(
        {static_cast<float>(fillX), static_cast<float>(height / 2)});
    DockShape& shape = dock.shape;
    if (widgets) {
        PlaceOnDock(dock, widgets,
                    start.X + shape.left + kDockPadding - kDockWidgetsTrim,
                    start.Y);
        shape.ends.InsertScalar(L"leftGoal", shape.left);
        shape.ends.InsertScalar(L"leftOffset", widgets.ActualOffset().x);
        FollowDockEnd(dock, widgets, true);
    }
    if (tray) {
        PlaceOnDock(dock, tray,
                    start.X + shape.right - kDockPadding - trayWidth, start.Y);
        shape.ends.InsertScalar(L"rightGoal", shape.right);
        // Changes after the follower is set up, when the taskbar grows.
        shape.ends.InsertScalar(
            L"lift", g_tallTaskbar
                         ? static_cast<float>((kDockTaskbarHeight -
                                               kNativeTaskbarHeight) /
                                              2)
                         : 0.0f);
        FollowDockEnd(dock, tray, false);
    }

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
    RestoreDockBounce(dock);
    RestoreDockFollowers(dock);
    ResumeDockTrayCollapse(dock);
    RestoreDockShape(dock);
    RestoreDockSlide(dock);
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

void DisableTallTaskbar(ModState& state) noexcept {
    if (!g_tallTaskbar.exchange(false)) {
        return;
    }
    for (auto& dock : state.docks) {
        RestoreDockHeight(*dock);
    }
    RefreshTaskbarSize();
}

void SyncTaskbarHeight(ModState& state) {
    HWND taskbar = g_taskbarWnd;
    bool primaryDock =
        std::any_of(state.docks.begin(), state.docks.end(),
                    [](auto const& dock) { return dock->primary; });
    if (!g_tallTaskbar) {
        if (state.resizeFailed || !primaryDock || !CanResizeTaskbar() ||
            !HasTaskbarThickness(taskbar, kNativeTaskbarHeight)) {
            return;
        }
        g_tallTaskbar = true;
        state.resizeAttempts = 0;
        for (auto& dock : state.docks) {
            ApplyDockHeight(*dock);
        }
        RefreshTaskbarSize();
    }

    if (HasTaskbarThickness(taskbar, kDockTaskbarHeight)) {
        state.resizeAttempts = 0;
    } else if (++state.resizeAttempts < kDockMaxResizeAttempts) {
        RefreshTaskbarSize();
    } else {
        Wh_Log(L"Taskbar did not resize, giving up");
        state.resizeFailed = true;
        DisableTallTaskbar(state);
    }
}

void DestroyDocks(ModState& state) noexcept {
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

int& DockAttempts(ModState& state, HWND window) {
    for (auto& entry : state.dockAttempts) {
        if (entry.first == window) {
            return entry.second;
        }
    }
    return state.dockAttempts.emplace_back(window, 0).second;
}

void CreateDock(ModState& state, HWND window, bool primary) {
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
    dock->vertical = state.vertical;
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
    ModState& state = *g_state;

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
        std::erase_if(state.expansions, [](auto const& entry) {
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

        state.leftAligned = IsTaskbarLeftAligned();
        for (auto& dock : state.docks) {
            try {
                if (!(dock->tray && dock->tray.IsLoaded())) {
                    auto tray =
                        FindDescendantByClass(dock->content, kTrayFrameClass);
                    // Move the content: the SystemTrayFrame itself has system
                    // transform animations.
                    dock->tray =
                        tray && wuxm::VisualTreeHelper::GetChildrenCount(tray)
                            ? wuxm::VisualTreeHelper::GetChild(tray, 0)
                                  .try_as<wux::FrameworkElement>()
                            : wux::FrameworkElement{nullptr};
                    if (tray) {
                        StopDockTrayCollapse(*dock, tray);
                    }
                }
                // Looked for here and not in UpdateDock, which runs on every
                // layout pass.
                if (dock->tray &&
                    !(dock->showDesktop && dock->showDesktop.IsLoaded())) {
                    dock->showDesktop = FindDescendantByClass(
                        dock->tray, L"SystemTray.ShowDesktopButton");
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

// Taskbar thread only.
void* g_viewCoordinator = nullptr;

using ViewCoordinator_ShouldTaskbarBeExpanded_t = bool(WINAPI*)(void* pThis,
                                                                HWND hWnd,
                                                                bool expanded);
ViewCoordinator_ShouldTaskbarBeExpanded_t
    ViewCoordinator_ShouldTaskbarBeExpanded_Original;

using ViewCoordinator_UpdateIsExpanded_t = void(WINAPI*)(void* pThis,
                                                         HWND hWnd,
                                                         int reason);
ViewCoordinator_UpdateIsExpanded_t ViewCoordinator_UpdateIsExpanded_Original;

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

// Reason of the decision Windows is making, or -1. Taskbar thread only.
int g_expandReason = -1;

void WINAPI ViewCoordinator_UpdateIsExpanded_Hook(void* pThis,
                                                  HWND hWnd,
                                                  int reason) {
    bool taskbarThread = GetWindowThreadProcessId(g_taskbarWnd, nullptr) ==
                         GetCurrentThreadId();
    int previous = g_expandReason;
    if (taskbarThread) {
        g_expandReason = reason;
    }
    ViewCoordinator_UpdateIsExpanded_Original(pThis, hWnd, reason);
    if (taskbarThread) {
        g_expandReason = previous;
    }
}

bool IsCursorOver(HWND window) {
    POINT point{};
    return GetCursorPos(&point) &&
           GetAncestor(WindowFromPoint(point), GA_ROOT) == window;
}

// Clicks anywhere are watched while a taskbar is shown. A low-level mouse hook
// delays the mouse of the whole system while its thread is busy, so it has a
// thread that does nothing else.
constexpr UINT WM_MOUSE_WATCH = WM_APP + 1;
// Only accessed on the taskbar thread.
HANDLE g_mouseThread = nullptr;
DWORD g_mouseThreadId = 0;
bool g_watchingClicks = false;

LRESULT CALLBACK MouseHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION &&
        (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN ||
         wParam == WM_MBUTTONDOWN)) {
        POINT point = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam)->pt;
        PostMessageW(g_hostWnd, WM_HOST_CLICK, point.x, point.y);
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// The hook is called while this thread waits for messages.
DWORD WINAPI MouseThreadProc(void* readyEvent) {
    MSG msg;
    // Creates the message queue before anything is posted to it.
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(readyEvent);
    HHOOK hook = nullptr;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message != WM_MOUSE_WATCH) {
            continue;
        }
        if (msg.wParam && !hook) {
            hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc, ThisModule(),
                                     0);
            if (!hook) {
                Wh_Log(L"Failed to watch clicks: %u", GetLastError());
            }
        } else if (!msg.wParam && hook) {
            UnhookWindowsHookEx(std::exchange(hook, nullptr));
        }
    }
    if (hook) {
        UnhookWindowsHookEx(hook);
    }
    return 0;
}

void WatchClicks() {
    if (g_watchingClicks) {
        return;
    }
    if (!g_mouseThread) {
        HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!ready) {
            return;
        }
        g_mouseThread = CreateThread(nullptr, 0, MouseThreadProc, ready, 0,
                                     &g_mouseThreadId);
        if (g_mouseThread) {
            WaitForSingleObject(ready, INFINITE);
        }
        CloseHandle(ready);
    }
    if (g_mouseThread) {
        g_watchingClicks =
            PostThreadMessageW(g_mouseThreadId, WM_MOUSE_WATCH, TRUE, 0);
    }
}

void StopWatchingClicks() {
    g_watchingClicks = false;
    if (g_mouseThread) {
        PostThreadMessageW(g_mouseThreadId, WM_MOUSE_WATCH, FALSE, 0);
    }
}

// Before the mod unloads.
void StopMouseThread() {
    g_watchingClicks = false;
    if (g_mouseThread) {
        PostThreadMessageW(g_mouseThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_mouseThread, INFINITE);
        CloseHandle(std::exchange(g_mouseThread, nullptr));
    }
}

bool IsKeptOnDesktop(HWND taskbar) {
    auto const& kept = g_state->desktopTaskbars;
    return std::find(kept.begin(), kept.end(), taskbar) != kept.end();
}

void SyncClickWatch() {
    auto const& states = g_state->hideStates;
    if (std::any_of(states.begin(), states.end(), [](HideState const& item) {
            return item.expanded && !IsKeptOnDesktop(item.taskbar);
        })) {
        WatchClicks();
    } else {
        StopWatchingClicks();
    }
}

// Returns whether the taskbar is to be expanded. A hide caused by the mouse
// leaving is held until the mouse has been away for the delay, when the decision
// is made again. A click elsewhere ends it at once. `keep` is set on the empty
// desktop, where the taskbar stays anyway.
bool DelayHide(HWND taskbar, void* coordinator, bool expand, bool keep) {
    HWND hostWnd = g_hostWnd;
    // g_state belongs to the taskbar thread.
    if (g_unloading || !g_state || !hostWnd ||
        !ViewCoordinator_UpdateIsExpanded_Original ||
        GetWindowThreadProcessId(g_taskbarWnd, nullptr) !=
            GetCurrentThreadId() ||
        g_state->suspended) {
        return expand;
    }

    auto& states = g_state->hideStates;
    auto entry = std::find_if(
        states.begin(), states.end(),
        [&](HideState const& item) { return item.taskbar == taskbar; });
    if (entry == states.end()) {
        entry = states.insert(states.end(), HideState{taskbar});
    }
    entry->coordinator = coordinator;
    ULONGLONG now = GetTickCount64();
    if (!keep && now < entry->clickedUntil && !IsCursorOver(taskbar)) {
        entry->expanded = false;
        entry->deadline = 0;
        SyncClickWatch();
        return false;
    }

    if (expand) {
        entry->expanded = true;
        entry->deadline = 0;
        SyncClickWatch();
        return true;
    }

    if (g_hideDelayMs > 0 && !entry->deadline && entry->expanded &&
        g_expandReason == kReasonPointerOverChanged &&
        SetTimer(hostWnd, kTimerHide,
                 std::min(kHidePollMs, static_cast<UINT>(g_hideDelayMs)),
                 nullptr)) {
        entry->deadline = now + g_hideDelayMs;
    }
    if (entry->deadline &&
        (now < entry->deadline || IsCursorOver(taskbar))) {
        return true;
    }
    entry->expanded = false;
    entry->deadline = 0;
    SyncClickWatch();
    return false;
}

// Restarts the delay of the taskbars under the mouse, and makes the decisions
// whose delay is over.
void ApplyPendingHides(HWND hostWnd) {
    if (g_unloading || !g_state) {
        KillTimer(hostWnd, kTimerHide);
        StopWatchingClicks();
        return;
    }
    ULONGLONG now = GetTickCount64();
    std::vector<std::pair<HWND, void*>> due;
    bool pending = false;
    for (auto& item : g_state->hideStates) {
        if (!item.deadline || !IsWindow(item.taskbar)) {
            continue;
        }
        if (IsCursorOver(item.taskbar)) {
            item.deadline = now + g_hideDelayMs;
            pending = true;
        } else if (item.deadline <= now) {
            due.emplace_back(item.taskbar, item.coordinator);
        } else {
            pending = true;
        }
    }
    if (!pending) {
        KillTimer(hostWnd, kTimerHide);
    }
    // Last, as the hook changes the list.
    for (auto const& [taskbar, coordinator] : due) {
        ViewCoordinator_UpdateIsExpanded_Original(coordinator, taskbar,
                                                  kReasonPointerOverChanged);
    }
}

// The decision is made over and over: the bar bounces only when it changes.
void FollowExpansion(HWND taskbar, bool expand) {
    // g_state belongs to the taskbar thread.
    if (!g_bounceAnimation || g_unloading || !g_state ||
        GetWindowThreadProcessId(g_taskbarWnd, nullptr) !=
            GetCurrentThreadId()) {
        return;
    }

    auto& expansions = g_state->expansions;
    auto entry = std::find_if(
        expansions.begin(), expansions.end(),
        [&](auto const& item) { return item.first == taskbar; });
    if (entry == expansions.end()) {
        // Nothing known to move from.
        expansions.emplace_back(taskbar, expand);
        return;
    }
    if (entry->second == expand) {
        return;
    }
    entry->second = expand;

    for (auto& dock : g_state->docks) {
        // Only once the bar is set up, for the side the taskbar is at.
        if (dock->window != taskbar || !dock->slide ||
            dock->vertical != IsTaskbarVertical()) {
            continue;
        }
        try {
            BounceDock(*dock, expand);
        } catch (...) {
            RestoreDockBounce(*dock);
            Wh_Log(L"Bounce animation failed");
        }
    }
}

bool WINAPI ViewCoordinator_ShouldTaskbarBeExpanded_Hook(void* pThis,
                                                         HWND hWnd,
                                                         bool expanded) {
    bool result =
        ViewCoordinator_ShouldTaskbarBeExpanded_Original(pThis, hWnd, expanded);
    bool onDesktop = TrackDesktopTaskbar(hWnd, pThis);
    if (hWnd == g_taskbarWnd) {
        g_viewCoordinator = pThis;
    }
    bool expand = DelayHide(hWnd, pThis, result || onDesktop, onDesktop);
    FollowExpansion(hWnd, expand);
    return expand;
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

// A click outside the taskbar hides it at once, whether or not a delayed hide
// is pending. Clicks on menus and panels of the shell are left to Windows.
void OnClickElsewhere(POINT point) {
    if (g_unloading || !g_state || g_state->suspended) {
        return;
    }
    HWND window = GetAncestor(WindowFromPoint(point), GA_ROOT);
    WCHAR className[64]{};
    GetClassNameW(window, className, ARRAYSIZE(className));
    bool desktop = !wcscmp(className, L"Progman") ||
                   !wcscmp(className, L"WorkerW");
    bool shell = !desktop && IsShellSurface(window);
    if (shell) {
        return;
    }

    std::vector<std::pair<HWND, void*>> hide;
    ULONGLONG now = GetTickCount64();
    for (auto& item : g_state->hideStates) {
        if (item.expanded && item.taskbar != window && item.coordinator &&
            !IsKeptOnDesktop(item.taskbar)) {
            item.clickedUntil = now + kClickHideMs;
            hide.emplace_back(item.taskbar, item.coordinator);
        }
    }
    // Last, as the hook changes the list.
    for (auto const& [taskbar, coordinator] : hide) {
        ViewCoordinator_UpdateIsExpanded_Original(coordinator, taskbar,
                                                  kReasonPointerOverChanged);
    }
}

// Monitors with at least one visible app window.
std::vector<HMONITOR> FindOccupiedMonitors() {
    std::vector<HMONITOR> monitors;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) CALLBACK -> BOOL {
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
bool ReevaluateTaskbar(ModState const& state, HWND taskbar) {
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

void SetDesktopTaskbars(ModState& state, std::vector<HWND> taskbars) {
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

void SyncDesktop(ModState& state) noexcept {
    if (!g_showTaskbarOnDesktop) {
        return;
    }
    try {
        auto occupied = FindOccupiedMonitors();
        auto isEmpty = [&](HMONITOR monitor) {
            return std::find(occupied.begin(), occupied.end(), monitor) ==
                   occupied.end();
        };
        std::vector<HWND> taskbars;
        // Empty until auto-hide is on, so that turning it on asks again.
        if (g_autoHideActive) {
            bool vertical = IsTaskbarVertical();
            bool atTop = IsTaskbarAtTop();
            bool atLeft = IsTaskbarAtLeft();
            for (HWND taskbar : FindTaskbarWindows()) {
                RECT rect{};
                if (!GetWindowRect(taskbar, &rect)) {
                    continue;
                }
                // A collapsed taskbar is mostly off screen: its inner row or
                // column still tells the monitor.
                POINT inner =
                    vertical ? POINT{atLeft ? rect.right - 1 : rect.left,
                                     (rect.top + rect.bottom) / 2}
                             : POINT{(rect.left + rect.right) / 2,
                                     atTop ? rect.bottom - 1 : rect.top};
                if (isEmpty(
                        MonitorFromPoint(inner, MONITOR_DEFAULTTONEAREST))) {
                    taskbars.push_back(taskbar);
                }
            }
        }
        SetDesktopTaskbars(state, std::move(taskbars));
    } catch (...) {
    }
}

////////////////////////////////////////////////////////////////////////////////
// Panels above the floating taskbar

// Panel windows without a region of their own, clipped by us. Taskbar thread
// only.
std::vector<HWND> g_clippedPanels;

// Panels are above the taskbar in z-order, and their windows reach past what is
// drawn. `target` is where the window is going to be. "Above" is beside, for a
// taskbar at a side.
void ClipPanelAboveDock(HWND hWnd, RECT const& target) {
    MONITORINFO info{.cbSize = sizeof(info)};
    if (!SetWindowRgn_Original ||
        !GetMonitorInfoW(MonitorFromRect(&target, MONITOR_DEFAULTTONEAREST),
                         &info)) {
        return;
    }
    double gap = g_tallTaskbar ? kDockGap : kDockNativeGap;
    LONG barSize = MulDiv(TallDockHeight() - static_cast<int>(gap),
                          GetDpiForWindow(g_taskbarWnd), 96);
    bool vertical = IsTaskbarVertical();
    bool atLeft = IsTaskbarAtLeft();
    bool atTop = IsTaskbarAtTop();
    RECT clip{0, 0, target.right - target.left, target.bottom - target.top};
    if (atLeft) {
        clip.left =
            std::max<LONG>(info.rcMonitor.left + barSize - target.left, 0);
    } else if (vertical) {
        clip.right = info.rcMonitor.right - barSize - target.left;
    } else if (atTop) {
        clip.top = std::max<LONG>(info.rcMonitor.top + barSize - target.top, 0);
    } else {
        clip.bottom = info.rcMonitor.bottom - barSize - target.top;
    }
    if (IsRectEmpty(&clip)) {
        return;
    }

    // A closed window's handle may be reused by another one.
    std::erase_if(g_clippedPanels,
                  [](HWND panel) { return !IsWindow(panel); });
    RECT box{};
    int kind = GetWindowRgnBox(hWnd, &box);
    bool ours = std::find(g_clippedPanels.begin(), g_clippedPanels.end(),
                          hWnd) != g_clippedPanels.end();
    if (kind == ERROR && !ours) {
        g_clippedPanels.push_back(hWnd);
        ours = true;
    }
    // Ours follows the window, which may grow. One set by Windows is only cut.
    bool cut = atLeft     ? box.left >= clip.left
               : vertical ? box.right <= clip.right
               : atTop    ? box.top >= clip.top
                          : box.bottom <= clip.bottom;
    if (ours ? kind != ERROR && EqualRect(&box, &clip) : cut) {
        return;
    }
    HRGN region = CreateRectRgnIndirect(&clip);
    if (!ours) {
        HRGN native = CreateRectRgn(0, 0, 0, 0);
        if (GetWindowRgn(hWnd, native) != ERROR) {
            CombineRgn(region, region, native, RGN_AND);
        }
        DeleteObject(native);
    }
    if (!SetWindowRgn_Original(hWnd, region, TRUE)) {
        DeleteObject(region);
    }
}

void RestoreClippedPanels() {
    for (HWND hWnd : g_clippedPanels) {
        if (IsWindow(hWnd)) {
            SetWindowRgn_Original(hWnd, nullptr, TRUE);
        }
    }
    g_clippedPanels.clear();
}

// The hidden icons popup opens above the taskbar, at the native taskbar height:
// end it above ours, keeping its horizontal position. At a side, the same goes
// for beside and vertical.
void WINAPI ShowAndPositionOverflow_Hook(void* pThis, POINT point) {
    ShowAndPositionOverflow_Original(pThis, point);

    // Only while the floating bar is in place. g_state belongs to the taskbar
    // thread.
    if (g_unloading ||
        GetWindowThreadProcessId(g_taskbarWnd, nullptr) !=
            GetCurrentThreadId() ||
        !g_state || g_state->docks.empty()) {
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

    RECT overflow{};
    if (!overflowWnd || !GetWindowRect(overflowWnd, &overflow)) {
        return;
    }

    MONITORINFO info{.cbSize = sizeof(info)};
    if (!GetMonitorInfoW(
            MonitorFromWindow(overflowWnd, MONITOR_DEFAULTTONEAREST), &info)) {
        return;
    }
    LONG distance = MulDiv(FlyoutWindowBottom(kFlyoutInset),
                           GetDpiForWindow(g_taskbarWnd), 96);
    RECT target = overflow;
    if (IsTaskbarVertical()) {
        OffsetRect(&target,
                   IsTaskbarAtLeft()
                       ? info.rcMonitor.left + distance - overflow.left
                       : info.rcMonitor.right - distance - overflow.right,
                   0);
    } else {
        OffsetRect(&target, 0,
                   IsTaskbarAtTop()
                       ? info.rcMonitor.top + distance - overflow.top
                       : info.rcMonitor.bottom - distance - overflow.bottom);
    }
    if (!EqualRect(&target, &overflow)) {
        SetWindowPos(overflowWnd, nullptr, target.left, target.top, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    ClipPanelAboveDock(overflowWnd, target);
}

// The calendar/notifications window.
bool IsNotificationCenterWindow(HWND hWnd) {
    WCHAR className[64];
    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className)) ||
        wcscmp(className, L"Windows.UI.Core.CoreWindow") != 0) {
        return false;
    }

    if (_wcsicmp(GetWindowProcessName(hWnd).c_str(),
                 L"ShellExperienceHost.exe") != 0) {
        return false;
    }

    // The same process has other CoreWindows (jump lists, toasts).
    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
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

// Windows places the Widgets board for the native taskbar and with wider margins
// than the floating bar's.
// Its content only follows a change of size made after it is laid out, not the
// one made while it opens: `relayout` changes the size again, by one pixel,
// which the next call undoes.
void PlaceBoardAboveDock(HWND hWnd, bool relayout = false) {
    WCHAR className[64]{};
    MONITORINFO info{.cbSize = sizeof(info)};
    HMONITOR primary = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    RECT window{};
    // The board opened by hovering the button does not take the foreground.
    bool vertical = IsTaskbarVertical();
    if (g_unloading || (vertical && !CanHideVerticalTaskbar()) ||
        !IsWindowVisible(hWnd) ||
        !GetClassNameW(hWnd, className, ARRAYSIZE(className)) ||
        wcscmp(className, L"WindowsDashboard") != 0 ||
        MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST) != primary ||
        !GetMonitorInfoW(primary, &info) || !GetWindowRect(hWnd, &window)) {
        return;
    }
    UINT dpi = GetDpiForWindow(g_taskbarWnd);
    LONG margin = MulDiv(static_cast<int>(kDockSideMargin) - kBoardInset, dpi,
                         96);
    LONG distance = MulDiv(FlyoutWindowBottom(kBoardInset), dpi, 96);
    LONG width = window.right - window.left;
    LONG left = info.rcMonitor.left + margin;
    LONG top = info.rcMonitor.top + margin;
    LONG bottom = info.rcMonitor.bottom - margin;
    if (vertical) {
        left = IsTaskbarAtLeft() ? info.rcMonitor.left + distance
                                 : info.rcMonitor.right - distance - width;
    } else if (IsTaskbarAtTop()) {
        top = info.rcMonitor.top + distance;
    } else {
        bottom = info.rcMonitor.bottom - distance;
    }
    ClipPanelAboveDock(hWnd, {left, top, left + width, bottom});
    if (window.left == left && window.top == top && window.bottom == bottom) {
        if (!relayout) {
            return;
        }
        bottom--;
    }
    // Asynchronous: the owning process may be suspended.
    SetWindowPos(hWnd, nullptr, left, top, width, bottom - top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
}

// While the calendar opens, its region changes on every frame: returns true once
// it has kept the same top for a moment. Taskbar thread only.
bool IsCalendarRegionSettled(LONG top) {
    static LONG lastTop = 0;
    static ULONGLONG since = 0;
    ULONGLONG now = GetTickCount64();
    if (top != lastTop) {
        lastTop = top;
        since = now;
    }
    return now - since >= kPanelCheckMs / 2;
}

// The same for Quick Settings and the calendar/notifications, which open at the
// right. Only the foreground window is looked at. Quick Settings ends at the
// taskbar; the calendar window spans the screen and keeps the taskbar height
// free inside, so it only moves down. With the taskbar at a side, Quick Settings
// goes beside it, at the bottom like the tray; the calendar's layout there is
// unknown, so it is left to Windows.
void PlaceFlyoutByDock(HWND hWnd) {
    MONITORINFO info{.cbSize = sizeof(info)};
    HMONITOR primary = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    RECT window{};
    WCHAR className[64]{};
    bool vertical = IsTaskbarVertical();
    if (g_unloading || (vertical && !CanHideVerticalTaskbar()) ||
        hWnd != GetForegroundWindow() ||
        !IsWindowVisible(hWnd) ||
        !GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
        return;
    }
    bool quickSettings = !wcscmp(className, L"ControlCenterWindow");
    if ((!quickSettings && !IsNotificationCenterWindow(hWnd)) ||
        MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST) != primary ||
        !GetMonitorInfoW(primary, &info) || !GetWindowRect(hWnd, &window)) {
        return;
    }
    UINT dpi = GetDpiForWindow(g_taskbarWnd);
    LONG width = window.right - window.left;
    LONG height = window.bottom - window.top;
    // Notification toasts use this thread too, and before its first layout the
    // window is tiny: only the panel, as tall as the screen, is moved. Moving
    // the others sent toasts to the top and left the panel unable to open.
    if (!quickSettings &&
        (height < (info.rcMonitor.bottom - info.rcMonitor.top) * 3 / 4 ||
         width < MulDiv(300, dpi, 96))) {
        return;
    }
    // How far the window reaches past the screen for its content to sit at the
    // margin of the bar.
    LONG overhang =
        MulDiv(kFlyoutInset - static_cast<int>(kDockSideMargin), dpi, 96);
    if (vertical) {
        if (!quickSettings) {
            return;
        }
        LONG distance = MulDiv(FlyoutWindowBottom(kFlyoutInset), dpi, 96);
        LONG x = IsTaskbarAtLeft() ? info.rcMonitor.left + distance
                                   : info.rcMonitor.right - distance - width;
        LONG y = info.rcMonitor.bottom - height + overhang;
        ClipPanelAboveDock(hWnd, {x, y, x + width, y + height});
        if (window.left != x || window.top != y) {
            SetWindowPos(
                hWnd, nullptr, x, y, 0, 0,
                SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
        }
        return;
    }
    // With a monitor to the right, the calendar's opening animation would show
    // there: its window is made narrower instead, which cuts only its empty
    // right side, as the content is laid out from the left.
    bool narrow = !quickSettings &&
                  MonitorFromPoint(
                      {info.rcMonitor.right, info.rcMonitor.bottom - 1},
                      MONITOR_DEFAULTTONULL);
    // The width last given to it, to tell it apart from the full one.
    static LONG narrowedWidth = 0;
    if (narrow && width == narrowedWidth) {
        width += overhang;
    }
    LONG x = info.rcMonitor.right - width + overhang;
    if (narrow) {
        width -= overhang;
        narrowedWidth = width;
    }
    LONG bottom = info.rcMonitor.bottom -
                  MulDiv(FlyoutWindowBottom(kFlyoutInset), dpi, 96);
    LONG y = quickSettings
                 ? bottom - height
                 : info.rcMonitor.top + bottom - info.rcMonitor.bottom +
                       MulDiv(TallDockHeight(), dpi, 96);
    bool atTop = IsTaskbarAtTop();
    if (atTop) {
        LONG distance = info.rcMonitor.bottom - bottom;
        y = info.rcMonitor.top + distance;
        if (!quickSettings) {
            // The calendar stays at the end of its window even with the taskbar
            // at the top. Its own region tells where it starts: move the window
            // up by that much. Until there is one, leave the window alone.
            RECT box{};
            if (GetWindowRgnBox(hWnd, &box) == ERROR || box.top <= 0 ||
                !IsCalendarRegionSettled(box.top)) {
                return;
            }
            y += MulDiv(kFlyoutInset, dpi, 96) - box.top;
        }
    }
    // Clipping the calendar at the top would replace the region read above.
    if (!atTop || quickSettings) {
        ClipPanelAboveDock(hWnd, {x, y, x + width, y + height});
    }
    if (window.left == x && window.top == y &&
        window.right - window.left == width) {
        return;
    }
    // Asynchronous: the owning process may be suspended.
    SetWindowPos(hWnd, nullptr, x, y, width, height,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
}

////////////////////////////////////////////////////////////////////////////////
// Window events
//
// The empty desktop and the placement of the panels depend on the windows on
// screen, which are only looked at when one of them changes. The hooks are set,
// called and removed on the taskbar thread.

HWINEVENTHOOK g_windowHooks[5]{};
bool g_watchingWindows = false;
bool g_windowSyncPending = false;

// A pending request is not postponed: a window being dragged sends events
// without pause.
void RequestWindowSync() {
    HWND hostWnd = g_hostWnd;
    if (g_watchingWindows && !g_windowSyncPending && hostWnd) {
        g_windowSyncPending = SetTimer(hostWnd, kTimerWindows,
                                       kWindowSyncDelayMs, nullptr) != 0;
    }
}

// Checks left after the last change of the foreground window.
int g_panelChecks = 0;

// A screen sharing border is an overlay the size of the monitor that lets the
// mouse through, but Windows takes it for a full screen app and puts the
// taskbar behind the other windows. NonRudeHWND tells it to ignore a window.
void IgnoreFullScreenOverlay(HWND hWnd) {
    constexpr LONG_PTR kOverlayStyle =
        WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED;
    constexpr WCHAR kNonRudeProp[] = L"NonRudeHWND";
    RECT rect{};
    MONITORINFO info{.cbSize = sizeof(info)};
    if ((GetWindowLongPtrW(hWnd, GWL_EXSTYLE) & kOverlayStyle) !=
            kOverlayStyle ||
        !IsWindowVisible(hWnd) || GetPropW(hWnd, kNonRudeProp) ||
        !GetWindowRect(hWnd, &rect) ||
        !GetMonitorInfoW(MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST),
                         &info) ||
        rect.left > info.rcMonitor.left || rect.top > info.rcMonitor.top ||
        rect.right < info.rcMonitor.right ||
        rect.bottom < info.rcMonitor.bottom) {
        return;
    }
    if (!SetPropW(hWnd, kNonRudeProp, reinterpret_cast<HANDLE>(TRUE))) {
        Wh_Log(L"Failed to mark an overlay: %u", GetLastError());
        return;
    }
    // Windows only looks again when the window changes size. Asynchronous: the
    // owning process may be busy.
    LONG width = rect.right - rect.left;
    LONG height = rect.bottom - rect.top;
    for (LONG cut : {1, 0}) {
        SetWindowPos(hWnd, nullptr, 0, 0, width, height - cut,
                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_ASYNCWINDOWPOS);
    }
}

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

    if (!g_watchingWindows) {
        return;
    }
    if (event == EVENT_SYSTEM_FOREGROUND || event == EVENT_OBJECT_SHOW ||
        event == EVENT_OBJECT_LOCATIONCHANGE ||
        event == EVENT_OBJECT_UNCLOAKED) {
        PlaceBoardAboveDock(hWnd);
        PlaceFlyoutByDock(hWnd);
        IgnoreFullScreenOverlay(hWnd);
    }
    if (g_hostWnd && (event == EVENT_SYSTEM_FOREGROUND ||
                      event == EVENT_OBJECT_UNCLOAKED)) {
        g_panelChecks = kPanelChecks;
        SetTimer(g_hostWnd, kTimerPanel, kPanelCheckMs, nullptr);
    }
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
    EnumWindows(
        [](HWND hWnd, LPARAM) CALLBACK -> BOOL {
            IgnoreFullScreenOverlay(hWnd);
            return TRUE;
        },
        0);
    RequestWindowSync();
}

void StopWindowWatch() {
    RestoreClippedPanels();
    g_watchingWindows = false;
    g_windowSyncPending = false;
    for (auto& hook : g_windowHooks) {
        if (hook) {
            UnhookWinEvent(std::exchange(hook, nullptr));
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Setup (taskbar thread)

// Phase 1: validate the taskbar and find its tray. Nothing is changed.
bool CheckTaskbar() {
    HWND taskbarWnd = g_taskbarWnd;

    auto xamlRoot = GetTaskbarXamlRoot(taskbarWnd);
    auto content = xamlRoot ? xamlRoot.Content().try_as<wux::FrameworkElement>()
                            : wux::FrameworkElement{nullptr};
    if (!content) {
        Wh_Log(L"Taskbar XAML content not found");
        return false;
    }

    auto frame = winrt::get_class_name(content) == L"Taskbar.TaskbarFrame"
                     ? content
                     : FindDescendantByClass(content, L"Taskbar.TaskbarFrame", 3);
    g_state->tray = FindDescendantByClass(content, kTrayFrameClass);
    if (!frame || !g_state->tray) {
        Wh_Log(L"TaskbarFrame or tray not found");
        return false;
    }
    return true;
}

void DestroyState() noexcept {
    if (!g_state) {
        return;
    }

    ModState& state = *g_state;
    try {
        SetDesktopTaskbars(state, {});
    } catch (...) {
    }
    DestroyDocks(state);

    try {
        delete std::exchange(g_state, nullptr);
    } catch (...) {
    }
}

// Crash protection
//
// The marker is stored before the taskbar is touched and cleared once the mod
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

// Undo everything except the host window, which stays until the mod unloads.
void Abort(HWND hWnd) noexcept {
    KillTimer(hWnd, kTimerVerify);
    KillTimer(hWnd, kTimerDock);
    KillTimer(hWnd, kTimerWindows);
    KillTimer(hWnd, kTimerSettled);
    StopMouseThread();
    StopWindowWatch();
    DestroyState();
    ReleaseAutoHide();
    SetEvent(g_appBarStopEvent);
    MarkSetup(false);
}

// Phase 2: the tray must still be there after layout. Returns false while
// waiting for the next tick, and after giving up, which undoes everything.
bool VerifyTray(HWND hWnd) noexcept {
    static int attempts = 0;
    bool ok = false;
    bool threw = false;
    try {
        auto const& tray = g_state->tray;
        ok = tray.IsLoaded() && tray.ActualWidth() > 0 &&
             tray.ActualHeight() > 0;
    } catch (...) {
        threw = true;
    }
    if (!ok && !threw && ++attempts < kVerifyMaxAttempts) {
        return false;
    }
    attempts = 0;
    KillTimer(hWnd, kTimerVerify);
    if (!ok) {
        Wh_Log(L"Tray verification failed, aborting");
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
        g_state = new ModState();
        ok = CheckTaskbar();
    } catch (...) {
        errors++;
    }
    if (ok) {
        attempts = 0;
        SetTimer(hWnd, kTimerVerify, kVerifyDelayMs, nullptr);
    } else if (++attempts < kSetupMaxAttempts && errors < kSetupMaxErrors) {
        Wh_Log(L"Setup attempt %d failed, retrying", attempts);
        DestroyState();
        SetTimer(hWnd, kTimerSetup, kSetupRetryMs, nullptr);
    } else {
        Wh_Log(L"Setup failed after %d attempts, aborting", attempts);
        Abort(hWnd);
    }
}

// The floating bar is made for one axis, so it is made anew when the taskbar
// changes between horizontal and vertical. Where Windows can't hide a vertical
// taskbar, the mod steps aside until it is horizontal again.
void SyncPosition(ModState& state) noexcept {
    bool vertical = IsTaskbarVertical();
    if (vertical == state.vertical) {
        return;
    }
    state.vertical = vertical;
    state.suspended = vertical && !CanHideVerticalTaskbar();
    try {
        state.hideStates.clear();
        StopWatchingClicks();
        state.expansions.clear();
        state.dockAttempts.clear();
        state.resizeAttempts = 0;
        state.resizeFailed = false;
        if (state.suspended) {
            StopWindowWatch();
            SetDesktopTaskbars(state, {});
            DestroyDocks(state);
            ReleaseAutoHide();
        } else {
            DestroyDocks(state);
            // Clips made for the other position.
            RestoreClippedPanels();
            ForceAutoHide();
            if (!g_watchingWindows) {
                StartWindowWatch();
            }
        }
    } catch (...) {
        Wh_Log(L"Failed to follow the taskbar position");
    }
}

LRESULT CALLBACK HostWndProc(HWND hWnd,
                             UINT msg,
                             WPARAM wParam,
                             LPARAM lParam) {
    switch (msg) {
        case WM_HOST_SETUP:
            TrySetup(hWnd);
            return 0;

        case WM_TIMER:
            if (wParam == kTimerSetup) {
                KillTimer(hWnd, kTimerSetup);
                TrySetup(hWnd);
                return 0;
            }
            if (wParam == kTimerSettled) {
                KillTimer(hWnd, kTimerSettled);
                MarkSetup(false);
                return 0;
            }
            if (wParam == kTimerVerify) {
                if (g_unloading || !g_state) {
                    KillTimer(hWnd, kTimerVerify);
                    return 0;
                }
                if (VerifyTray(hWnd)) {
                    SetTimer(hWnd, kTimerSettled, kSetupSettleMs, nullptr);
                    g_appBarThread = CreateThread(nullptr, 0, AppBarThreadProc,
                                                  nullptr, 0, nullptr);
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
                }
                return 0;
            }
            if (wParam == kTimerHide) {
                ApplyPendingHides(hWnd);
                return 0;
            }
            if (wParam == kTimerPanel) {
                // At the top, the calendar is placed by its content, which
                // changes size while open: keep looking.
                if (g_unloading || !g_state ||
                    (--g_panelChecks <= 0 &&
                     !(IsTaskbarAtTop() &&
                       IsNotificationCenterWindow(GetForegroundWindow())))) {
                    KillTimer(hWnd, kTimerPanel);
                }
                // Every check, so that the content follows as soon as it is
                // laid out, still during the opening animation.
                PlaceBoardAboveDock(FindWindowW(L"WindowsDashboard", nullptr),
                                    true);
                PlaceFlyoutByDock(GetForegroundWindow());
                return 0;
            }
            if (wParam == kTimerDock) {
                if (g_unloading || !g_state) {
                    KillTimer(hWnd, kTimerDock);
                } else {
                    SyncPosition(*g_state);
                    if (!g_state->suspended) {
                        SyncDocks();
                    }
                }
                return 0;
            }
            break;

        case WM_HOST_TEARDOWN:
            KillTimer(hWnd, kTimerSetup);
            KillTimer(hWnd, kTimerVerify);
            KillTimer(hWnd, kTimerDock);
            KillTimer(hWnd, kTimerWindows);
            KillTimer(hWnd, kTimerSettled);
            StopMouseThread();
            StopWindowWatch();
            DestroyState();
            ReleaseAutoHide();
            MarkSetup(false);
            g_hostWnd = nullptr;
            DestroyWindow(hWnd);
            SetEvent(g_teardownDoneEvent);
            return 0;

        case WM_HOST_AUTOHIDE:
            if (!g_unloading && g_state &&
                (!IsTaskbarVertical() || CanHideVerticalTaskbar())) {
                ForceAutoHide();
                RequestWindowSync();
            }
            return 0;

        case WM_HOST_CLICK:
            OnClickElsewhere({static_cast<LONG>(wParam),
                              static_cast<LONG>(lParam)});
            return 0;

        // The auto-hide state changed.
        case WM_HOST_WINDOWS:
            RequestWindowSync();
            return 0;
        // Signing out during the setup is not a crash.
        case WM_ENDSESSION:
            if (wParam) {
                // A new attempt would store the marker again.
                KillTimer(hWnd, kTimerSetup);
                MarkSetup(false);
            }
            break;

        // Another primary monitor, or one more or less.
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            RequestWindowSync();
            break;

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
        [](int code, WPARAM wParam, LPARAM lParam) CALLBACK -> LRESULT {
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
void WINAPI CreateHostWindow(void*) {
    if (g_unloading) {
        return;
    }
    // The window procedure runs with this awareness, which the panel placement
    // needs.
    auto previousContext = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    // Top-level, to receive the broadcast messages.
    HWND hWnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                kHostClassName, nullptr, WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, ThisModule(), nullptr);
    if (previousContext) {
        SetThreadDpiAwarenessContext(previousContext);
    }
    if (!hWnd) {
        Wh_Log(L"Failed to create the host window");
        return;
    }
    g_hostWnd = hWnd;
    PostMessageW(hWnd, WM_HOST_SETUP, 0, 0);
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

// Creates the host window as soon as there is a taskbar. When Explorer is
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
    if (!RunFromWindowThread(taskbarWnd, CreateHostWindow, nullptr)) {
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

// Optional: without it, the taskbar stays at the native height, is not kept
// shown on the empty desktop and slides the Windows way.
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
            ViewCoordinator_UpdateIsExpanded_Hook,
            true,
        },
        {
            {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &TaskbarConfiguration_GetFrameSize_Original,
            TaskbarConfiguration_GetFrameSize_Hook,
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
    WindhawkUtils::SYMBOL_HOOK systemTrayDllHooks[] = {
        {
            {LR"(private: void __cdecl winrt::SystemTray::OverflowXamlIslandManager::ShowAndPositionOverflow(struct tagPOINT))"},
            &ShowAndPositionOverflow_Original,
            ShowAndPositionOverflow_Hook,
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
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::SystemTrayInCollapsedTaskbarAnimation(void))"},
            &SystemTrayInCollapsedTaskbarAnimation_Original,
            SystemTrayInCollapsedTaskbarAnimation_Hook,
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
    WNDCLASSEXW hostClass{.cbSize = sizeof(hostClass),
                          .lpfnWndProc = HostWndProc,
                          .hInstance = ThisModule(),
                          .lpszClassName = kHostClassName};
    WNDCLASSEXW appBarClass{.cbSize = sizeof(appBarClass),
                            .lpfnWndProc = AppBarWndProc,
                            .hInstance = ThisModule(),
                            .lpszClassName = kAppBarClassName};
    return RegisterClassExW(&hostClass) && RegisterClassExW(&appBarClass);
}

void ReleaseGlobals() {
    UnregisterClassW(kHostClassName, ThisModule());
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
// Modules loaded after the mod

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_unloading) {
        DWORD error = GetLastError();
        // Hooking takes a while, and none may be applied after the unload.
        if (HookTaskbarModulesIfLoaded() && !g_unloading) {
            ApplyTaskbarModuleHooks();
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

////////////////////////////////////////////////////////////////////////////////
// Clicks on elevated apps
//
// Explorer's mouse hook gets no clicks on windows of a higher integrity level.
// A process with UIAccess does, without running elevated. It forwards them to
// the host window, where a click seen twice changes nothing the second time.

#ifdef WH_TOOL_MOD_HYBRID

HANDLE g_forwardThread = nullptr;
DWORD g_forwardThreadId = 0;

LRESULT CALLBACK ForwardClickProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION &&
        (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN ||
         wParam == WM_MBUTTONDOWN)) {
        POINT point = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam)->pt;
        PostThreadMessageW(g_forwardThreadId, WM_MOUSE_WATCH, point.x, point.y);
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// The hook only posts to this thread, which does the rest outside of it.
DWORD WINAPI ForwardThreadProc(void* readyEvent) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(readyEvent);
    HHOOK hook =
        SetWindowsHookExW(WH_MOUSE_LL, ForwardClickProc, ThisModule(), 0);
    if (!hook) {
        Wh_Log(L"Failed to watch clicks: %u", GetLastError());
    }
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message != WM_MOUSE_WATCH) {
            continue;
        }
        HWND hostWnd = nullptr;
        while ((hostWnd = FindWindowExW(nullptr, hostWnd, kHostClassName,
                                        nullptr))) {
            PostMessageW(hostWnd, WM_HOST_CLICK, msg.wParam, msg.lParam);
        }
    }
    if (hook) {
        UnhookWindowsHookEx(hook);
    }
    return 0;
}

BOOL WhTool_ModInit() {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) {
        return FALSE;
    }
    g_forwardThread = CreateThread(nullptr, 0, ForwardThreadProc, ready, 0,
                                   &g_forwardThreadId);
    if (g_forwardThread) {
        WaitForSingleObject(ready, INFINITE);
    }
    CloseHandle(ready);
    return g_forwardThread != nullptr;
}

void WhTool_ModUninit() {
    PostThreadMessageW(g_forwardThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_forwardThread, INFINITE);
    CloseHandle(std::exchange(g_forwardThread, nullptr));
}

#endif  // WH_TOOL_MOD_HYBRID

////////////////////////////////////////////////////////////////////////////////
// Windhawk

// Settings are applied when the mod loads, so reloading it is simplest.
BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = TRUE;
    return TRUE;
}

BOOL Wh_ModInit() {
    g_width = std::clamp(Wh_GetIntSetting(L"width"), 0, 100);
    g_showTaskbarOnDesktop = Wh_GetIntSetting(L"showTaskbarOnDesktop");
    g_hideDelayMs = std::clamp(Wh_GetIntSetting(L"hideDelayMs"), 0, 10000);
    PCWSTR animation = Wh_GetStringSetting(L"animation");
    g_bounceAnimation = std::wstring_view(animation) == L"bounce";
    Wh_FreeStringSetting(animation);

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

    WindhawkUtils::SetFunctionHook(SetWindowRgn, SetWindowRgn_Hook,
                                   &SetWindowRgn_Original);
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
    if (HookTaskbarModulesIfLoaded()) {
        ApplyTaskbarModuleHooks();
    }

    g_startThread =
        CreateThread(nullptr, 0, StartThreadProc, nullptr, 0, nullptr);
    if (!g_startThread) {
        Wh_Log(L"Failed to create the start thread");
    }
}

// The hooks are still active here, until everything is back.
void Wh_ModBeforeUninit() {
    g_unloading = true;
    if (g_inert) {
        return;
    }

    // First, so that no host window is created from here on.
    SetEvent(g_unloadEvent);
    if (g_startThread) {
        WaitForSingleObject(g_startThread, INFINITE);
        CloseHandle(std::exchange(g_startThread, nullptr));
    }

    if (HWND hostWnd = g_hostWnd) {
        // Posted, not sent, so that XAML runs outside a SendMessage.
        PostMessageW(hostWnd, WM_HOST_TEARDOWN, 0, 0);
        while (WaitForSingleObject(g_teardownDoneEvent, 100) == WAIT_TIMEOUT) {
            if (!IsWindow(hostWnd)) {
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
    } else {
        ReleaseGlobals();
    }
}
