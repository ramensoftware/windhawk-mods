// ==WindhawkMod==
// @id              taskbar-vertical
// @name            Vertical Taskbar for Windows 11
// @description     Finally, the missing vertical taskbar option for Windows 11! Move the taskbar to the left or right side of the screen.
// @version         1.5.1
// @author          m417z
// @github          https://github.com/m417z
// @twitter         https://twitter.com/m417z
// @homepage        https://m417z.com/
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lole32 -loleaut32 -lruntimeobject -lshcore -lversion
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// For bug reports and feature requests, please open an issue here:
// https://github.com/ramensoftware/windhawk-mods/issues
//
// For pull requests, development takes place here:
// https://github.com/m417z/my-windhawk-mods

// ==WindhawkModReadme==
/*
# Vertical Taskbar for Windows 11

Finally, the missing vertical taskbar option for Windows 11!

The taskbar can be placed on the left or on the right, and a custom width can be
set in the mod settings.

## Compatibility

Some of the other taskbar mods, such as [Multirow taskbar for Windows
11](https://windhawk.net/mods/taskbar-multirow), aren't compatible with this
mod.

## Notes

* To have multiple columns of tray icons with the non-native vertical taskbar,
  use the [Taskbar tray icon spacing and
  grid](https://windhawk.net/mods/taskbar-notification-icon-spacing) mod.

## Known limitations

* After disabling the mod, some leftover artifacts might stay, such as
  incorrectly rotated icons. Restarting explorer.exe will clear all such
  leftovers.

## Funding

The development of this mod was funded by [AuthLite LLC](https://authlite.com/).
Thank you for contributing and allowing all Windhawk users to enjoy it!

![Screenshot](https://i.imgur.com/RBK5Mv9.png)

With labels:

![Screenshot with labels](https://i.imgur.com/JloORIB.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- taskbarLocation: left
  $name: Taskbar location
  $options:
  - left: Left
  - right: Right
- TaskbarWidth: 80
  $name: Taskbar width
  $description: >-
    The width, in pixels, of the taskbar.

    Default Windows 11 width: 48 without labels, 160 with labels.

    Note: If the clock is too wide for the taskbar width you prefer, you can use
    the "Taskbar Clock Customization" mod to customize the taskbar clock format.
- taskbarLocationSecondary: sameAsPrimary
  $name: Taskbar location on secondary monitors
  $description: >-
    Top and bottom are only supported with the native taskbar, otherwise the
    taskbar location on the primary monitor is used.
  $options:
  - sameAsPrimary: Same as on primary monitor
  - left: Left
  - right: Right
  - top: Top
  - bottom: Bottom
- jumpListAlignment: top
  $name: Jump list vertical alignment
  $description: >-
    The vertical alignment of jump lists when right-clicking on taskbar items.
  $options:
  - top: Top
  - center: Center
  - bottom: Bottom
- startMenuAlignment: windowsDefault
  $name: Start menu vertical alignment
  $options:
  - windowsDefault: Windows default
  - top: Top
  - center: Center
  - bottom: Bottom
- startMenuAnimationAdjust: false
  $name: Adjust Start menu animation
  $description: >-
    Adjust the Start menu opening animation to match the vertical taskbar
    position, e.g. sliding in from the left when the taskbar is on the left side
    of the screen. The redesigned Start menu animation is always adjusted, so
    this option only affects the classic Start menu. This option might not work
    with the Phone Link sidebar and with some Start Menu Styler themes.
- clockContainerHeight: 0
  $name: Clock container height
  $description: >-
    Set to zero to use the default height value, setting a custom height can be
    useful for a customized clock with a non-standard size. Not used with the
    native vertical taskbar.
- useNativeTaskbar: true
  $name: Use the native taskbar when possible
  $description: >-
    Newer Windows 11 builds include a native vertical taskbar. If disabled, the
    mod's own implementation is used instead, and the taskbar position in
    Windows settings should be kept at Bottom.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <initguid.h>  // must come before uiautomation.h

#include <dwmapi.h>
#include <roapi.h>
#include <shellscalingapi.h>
#include <uiautomation.h>
#include <windowsx.h>
#include <winstring.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <functional>
#include <limits>
#include <list>
#include <mutex>
#include <optional>
#include <regex>
#include <unordered_set>
#include <vector>

using namespace winrt::Windows::UI::Xaml;

enum class TaskbarLocation {
    left,
    right,
    top,
    bottom,
};

enum class JumpListAlignment {
    top,
    center,
    bottom,
};

enum class StartMenuAlignment {
    // Left to Windows with the native vertical taskbar, top otherwise.
    windowsDefault,
    top,
    center,
    bottom,
};

struct {
    TaskbarLocation taskbarLocation;
    TaskbarLocation taskbarLocationSecondary;
    int taskbarWidth;
    JumpListAlignment jumpListAlignment;
    StartMenuAlignment startMenuAlignment;
    bool startMenuAnimationAdjust;
    int clockContainerHeight;
    bool useNativeTaskbar;
} g_settings;

constexpr int kDefaultClockContainerHeight = 40;

enum class Target {
    Explorer,
    StartMenuExperienceHost,
    ShellExperienceHost,
    ShellHost,  // From Win11 24H2.
};

Target g_target;

// Builds with the native vertical taskbar lay the taskbar out for the location
// they read from the registry. The mod overrides that location instead of
// rotating a horizontal taskbar.
bool g_hasNativeVerticalTaskbar;

// Defines data shared by all instances of the library, even across processes
// and sessions.
#define SHARED_SECTION __attribute__((section(".shared")))
asm(".section .shared,\"dws\"\n");

enum class NativeVerticalTaskbar : char {
    unknown,
    unavailable,
    available,
};

// Detected in explorer.exe and shared with the other processes of its session,
// since it depends on per-user settings. Indexed by session id.
volatile NativeVerticalTaskbar g_nativeVerticalTaskbar[1024] SHARED_SECTION =
    {};

// Null if the session id is out of range, the state is then unknown.
volatile NativeVerticalTaskbar* g_sessionNativeVerticalTaskbar;

NativeVerticalTaskbar GetNativeVerticalTaskbar() {
    if (g_target == Target::Explorer) {
        return g_hasNativeVerticalTaskbar ? NativeVerticalTaskbar::available
                                          : NativeVerticalTaskbar::unavailable;
    }

    if (!g_sessionNativeVerticalTaskbar) {
        return NativeVerticalTaskbar::unknown;
    }

    return *g_sessionNativeVerticalTaskbar;
}

// Auto-hide trigger width in pixels. You must approach within this many pixels
// of the monitor edge to show the taskbar when hidden.
constexpr int kAutoHideTriggerWidth = 2;

std::atomic<bool> g_systemTrayModuleHooked;
std::atomic<bool> g_taskbarViewDllLoaded;
std::atomic<bool> g_applyingSettings;
std::atomic<bool> g_pendingMeasureOverride;
std::atomic<bool> g_unloading;
std::atomic<int> g_hookCallCounter;

int g_originalTaskbarHeight;
bool g_inSystemTrayController_UpdateFrameSize;
bool g_inAugmentedEntryPointButton_UpdateButtonPadding;
bool g_inCTaskListThumbnailWnd_DisplayUI;
bool g_inCTaskListThumbnailWnd_LayoutThumbnails;
bool g_inOverflowFlyoutModel_Show;
thread_local void* g_flyoutFrame_UpdateFlyoutPosition_pThis;
bool g_inHoverFlyoutController_UpdateFlyoutWindowPosition;
HWND g_notificationCenterWnd;

std::vector<winrt::weak_ref<XamlRoot>> g_notifyIconsUpdated;

// XamlRoots (taskbars) that already have a deferred ApplyStyle queued, used to
// coalesce redundant applies.
std::vector<winrt::weak_ref<XamlRoot>> g_applyStyleQueued;

std::atomic<int> g_queuedApplyStyleCount;

using FrameworkElementLoadedEventRevoker = winrt::impl::event_revoker<
    IFrameworkElement,
    &winrt::impl::abi<IFrameworkElement>::type::remove_Loaded>;

using FrameworkElementLayoutUpdatedEventRevoker = winrt::impl::event_revoker<
    IFrameworkElement,
    &winrt::impl::abi<IFrameworkElement>::type::remove_LayoutUpdated>;

// Only accessed from the taskbar thread, which is also where they're released
// on unload, rather than by the destructor at process exit.
[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLoadedEventRevoker>>
    g_notifyIconAutoRevokerList{std::in_place};

int g_copilotPosTimerCounter;
UINT_PTR g_copilotPosTimer;

const UINT g_settingsChangedTaskbarMessage =
    RegisterWindowMessage(L"Windhawk_SettingsChangedTaskbarMessage_" WH_MOD_ID);

// Private API for window band (z-order band).
// https://blog.adeltax.com/window-z-order-in-windows-10/
using GetWindowBand_t = BOOL(WINAPI*)(HWND hWnd, PDWORD pdwBand);
GetWindowBand_t pGetWindowBand;

constexpr DWORD ZBID_SYSTEM_TOOLS = 16;

std::wstring GetThreadDescriptionAsString(HANDLE thread) {
    std::wstring result;

    PWSTR threadDescription;
    HRESULT hr = GetThreadDescription(thread, &threadDescription);
    if (SUCCEEDED(hr)) {
        result = threadDescription;
        LocalFree(threadDescription);
    }

    return result;
}

std::wstring GetThreadIdDescriptionAsString(DWORD threadId) {
    std::wstring result;

    HANDLE thread =
        OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, threadId);
    if (thread) {
        result = GetThreadDescriptionAsString(thread);
        CloseHandle(thread);
    }

    return result;
}

bool GetMonitorRect(HMONITOR monitor, RECT* rc) {
    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    return GetMonitorInfo(monitor, &monitorInfo) &&
           CopyRect(rc, &monitorInfo.rcMonitor);
}

bool IsTaskbarAutoHideEnabled() {
    APPBARDATA abd = {sizeof(APPBARDATA)};
    UINT state = (UINT)SHAppBarMessage(ABM_GETSTATE, &abd);
    return (state & ABS_AUTOHIDE) != 0;
}

// Returns the left edge of a taskbar on the left or on the right of the
// monitor. Only the trigger strip of an auto-hidden taskbar stays on the
// monitor.
int GetTaskbarLeft(TaskbarLocation taskbarLocation,
                   const RECT& monitorRect,
                   UINT monitorDpiX,
                   int taskbarWidth,
                   bool autoHidden) {
    int visibleWidth = autoHidden
                           ? MulDiv(kAutoHideTriggerWidth, monitorDpiX, 96)
                           : taskbarWidth;

    return taskbarLocation == TaskbarLocation::right
               ? monitorRect.right - visibleWidth
               : monitorRect.left + visibleWidth - taskbarWidth;
}

bool GetMonitorRectDpiUnscaled(HMONITOR monitor, RECT* rc) {
    if (!GetMonitorRect(monitor, rc)) {
        return false;
    }

    UINT monitorDpiX = 96;
    UINT monitorDpiY = 96;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);

    rc->left = MulDiv(rc->left, 96, monitorDpiX);
    rc->top = MulDiv(rc->top, 96, monitorDpiY);
    rc->right = MulDiv(rc->right, 96, monitorDpiX);
    rc->bottom = MulDiv(rc->bottom, 96, monitorDpiY);
    return true;
}

// The primary taskbar isn't necessarily on the primary monitor, e.g. with the
// "Primary taskbar on secondary monitor" mod. The taskbar window property is
// set when the taskbar moves to a monitor, before it's laid out there. It might
// hold a monitor that was just disconnected.
HMONITOR GetPrimaryTaskbarMonitor() {
    if (HWND hTaskbarWnd = FindWindow(L"Shell_TrayWnd", nullptr)) {
        if (auto monitor = (HMONITOR)GetProp(hTaskbarWnd, L"TaskbarMonitor")) {
            MONITORINFO monitorInfo{
                .cbSize = sizeof(MONITORINFO),
            };
            if (GetMonitorInfo(monitor, &monitorInfo)) {
                return monitor;
            }
        }
    }

    return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

int GetPrimaryTaskbarMonitorHeightDpiUnscaled() {
    RECT monitorRect;
    if (!GetMonitorRectDpiUnscaled(GetPrimaryTaskbarMonitor(), &monitorRect)) {
        return 0;
    }

    return monitorRect.bottom - monitorRect.top;
}

bool IsChildOfElementByName(FrameworkElement element, PCWSTR name) {
    auto parent = element;
    while (true) {
        parent = Media::VisualTreeHelper::GetParent(parent)
                     .try_as<FrameworkElement>();
        if (!parent) {
            return false;
        }

        if (parent.Name() == name) {
            return true;
        }
    }
}

bool IsChildOfElementByClassName(FrameworkElement element, PCWSTR className) {
    auto parent = element;
    while (true) {
        parent = Media::VisualTreeHelper::GetParent(parent)
                     .try_as<FrameworkElement>();
        if (!parent) {
            return false;
        }

        if (winrt::get_class_name(parent) == className) {
            return true;
        }
    }
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

// Newer C++/WinRT versions call property setters through consume_general, which
// is passed the ABI method as a pointer to a member function, i.e. a thunk
// which loads the method from the vtable. Returns the thunk's vtable offset, or
// 0 if the thunk isn't recognized.
size_t GetVcallThunkVtableOffset(void* thunk) {
#if defined(_M_X64)
    // mov rax, [rcx]
    // mov rax, [rax+0x90]
    static const std::regex regex(R"(mov \w+, \[\w+\+0x([0-9a-f]+)\])",
                                  std::regex_constants::icase);
#elif defined(_M_ARM64)
    // ldr x16, [x0]
    // ldr x16, [x16, #0x90]
    static const std::regex regex(R"(ldr\s+x\d+, \[x\d+, #0x([0-9a-f]+)\])",
                                  std::regex_constants::icase);
#else
#error "Unsupported architecture"
#endif

    BYTE* p = (BYTE*)thunk;
    for (int i = 0; i < 2; i++) {
        WH_DISASM_RESULT result;
        if (!Wh_Disasm(p, &result)) {
            break;
        }

        p += result.length;

        std::string_view s = result.text;
        std::match_results<std::string_view::const_iterator> match;
        if (std::regex_match(s.begin(), s.end(), match, regex)) {
            return std::stoull(match[1], nullptr, 16);
        }
    }

    return 0;
}

// IFrameworkElement vtable offsets, past the 6 IInspectable methods.
constexpr size_t kFrameworkElementPutWidthOffset = (6 + 10) * sizeof(void*);
constexpr size_t kFrameworkElementPutHeightOffset = (6 + 12) * sizeof(void*);

using FrameworkElement_SetDouble_t = void(WINAPI*)(void* pThis,
                                                   void* method,
                                                   double* value);

bool IsHorizontalTaskbarLocation(TaskbarLocation taskbarLocation) {
    return taskbarLocation == TaskbarLocation::top ||
           taskbarLocation == TaskbarLocation::bottom;
}

// Top and bottom are only supported with the native vertical taskbar.
TaskbarLocation GetTaskbarLocationSecondary() {
    if (IsHorizontalTaskbarLocation(g_settings.taskbarLocationSecondary) &&
        GetNativeVerticalTaskbar() != NativeVerticalTaskbar::available) {
        return g_settings.taskbarLocation;
    }

    return g_settings.taskbarLocationSecondary;
}

TaskbarLocation GetTaskbarLocationForMonitor(HMONITOR monitor) {
    TaskbarLocation taskbarLocationSecondary = GetTaskbarLocationSecondary();
    if (g_settings.taskbarLocation == taskbarLocationSecondary) {
        return g_settings.taskbarLocation;
    }

    return monitor == GetPrimaryTaskbarMonitor() ? g_settings.taskbarLocation
                                                 : taskbarLocationSecondary;
}

using IconContainer_IsStorageRecreationRequired_t = bool(WINAPI*)(void* pThis,
                                                                  void* param1,
                                                                  int flags);
IconContainer_IsStorageRecreationRequired_t
    IconContainer_IsStorageRecreationRequired_Original;
bool WINAPI IconContainer_IsStorageRecreationRequired_Hook(void* pThis,
                                                           void* param1,
                                                           int flags) {
    if (g_applyingSettings) {
        return true;
    }

    return IconContainer_IsStorageRecreationRequired_Original(pThis, param1,
                                                              flags);
}

using TrayUI_GetMinSize_t = void(WINAPI*)(void* pThis,
                                          HMONITOR monitor,
                                          SIZE* size);
TrayUI_GetMinSize_t TrayUI_GetMinSize_Original;
void WINAPI TrayUI_GetMinSize_Hook(void* pThis, HMONITOR monitor, SIZE* size) {
    Wh_Log(L">");

    TrayUI_GetMinSize_Original(pThis, monitor, size);

    if (!g_hasNativeVerticalTaskbar && !g_unloading) {
        // Reassign min height to fix displaced secondary taskbar when auto-hide
        // is enabled.
        RECT monitorRect;
        GetMonitorRect(monitor, &monitorRect);
        size->cy = monitorRect.bottom - monitorRect.top;
    }
}

using TrayUI_GetStuckRectForMonitor_t = bool(WINAPI*)(void* pThis,
                                                      HMONITOR hMonitor,
                                                      RECT* rect);
TrayUI_GetStuckRectForMonitor_t TrayUI_GetStuckRectForMonitor_Original;

using TrayUI__StuckTrayChange_t = void(WINAPI*)(void* pThis);
TrayUI__StuckTrayChange_t TrayUI__StuckTrayChange_Original;

using TrayUI__HandleSettingChange_t = void(WINAPI*)(void* pThis,
                                                    void* param1,
                                                    void* param2,
                                                    void* param3,
                                                    void* param4);
TrayUI__HandleSettingChange_t TrayUI__HandleSettingChange_Original;
void WINAPI TrayUI__HandleSettingChange_Hook(void* pThis,
                                             void* param1,
                                             void* param2,
                                             void* param3,
                                             void* param4) {
    Wh_Log(L">");

    TrayUI__HandleSettingChange_Original(pThis, param1, param2, param3, param4);

    if (g_applyingSettings) {
        TrayUI__StuckTrayChange_Original(pThis);
    }
}

// Moves a taskbar rect that Windows computes for the bottom of the monitor to
// the side of the monitor.
void MoveTaskbarRectToSide(RECT* rect) {
    // The top edge stays on the monitor when the taskbar is auto-hidden.
    HMONITOR monitor = MonitorFromPoint(
        {(rect->left + rect->right) / 2, rect->top}, MONITOR_DEFAULTTONEAREST);

    RECT monitorRect;
    GetMonitorRect(monitor, &monitorRect);

    UINT monitorDpiX = 96;
    UINT monitorDpiY = 96;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);

    int taskbarWidthScaled = MulDiv(g_settings.taskbarWidth, monitorDpiX, 96);

    // The rect of an auto-hidden taskbar is mostly below the monitor. Move it
    // to the hidden position on the side, which Windows slides the taskbar to
    // and derives the window's clip region from.
    bool autoHidden = rect->bottom > monitorRect.bottom;
    if (autoHidden) {
        rect->bottom = monitorRect.top + (rect->bottom - rect->top);
    }

    rect->top = monitorRect.top;

    TaskbarLocation taskbarLocation = GetTaskbarLocationForMonitor(monitor);
    switch (taskbarLocation) {
        case TaskbarLocation::left:
        case TaskbarLocation::right:
            rect->left =
                GetTaskbarLeft(taskbarLocation, monitorRect, monitorDpiX,
                               taskbarWidthScaled, autoHidden);
            rect->right = rect->left + taskbarWidthScaled;
            break;

        case TaskbarLocation::top:
        case TaskbarLocation::bottom:
            break;
    }
}

using TrayUI_GetDockedRect_t = DWORD(WINAPI*)(void* pThis,
                                              RECT* rect,
                                              BOOL param2);
TrayUI_GetDockedRect_t TrayUI_GetDockedRect_Original;
DWORD WINAPI TrayUI_GetDockedRect_Hook(void* pThis, RECT* rect, BOOL param2) {
    Wh_Log(L">");

    DWORD ret = TrayUI_GetDockedRect_Original(pThis, rect, param2);

    if (g_hasNativeVerticalTaskbar) {
        return ret;
    }

    if (!g_unloading) {
        MoveTaskbarRectToSide(rect);
        return ret;
    }

    HMONITOR monitor = MonitorFromRect(rect, MONITOR_DEFAULTTONEAREST);

    RECT monitorRect;
    GetMonitorRect(monitor, &monitorRect);

    UINT monitorDpiX = 96;
    UINT monitorDpiY = 96;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);

    int taskbarOriginalHeightScaled =
        MulDiv(g_originalTaskbarHeight, monitorDpiY, 96);

    rect->top = rect->bottom - taskbarOriginalHeightScaled;
    rect->left = monitorRect.left;
    rect->right = monitorRect.right;

    return ret;
}

using CSecondaryTray__ComputeHiddenRect_t = void(WINAPI*)(void* pThis,
                                                          RECT* rect);
CSecondaryTray__ComputeHiddenRect_t CSecondaryTray__ComputeHiddenRect_Original;
void WINAPI CSecondaryTray__ComputeHiddenRect_Hook(void* pThis, RECT* rect) {
    Wh_Log(L">");

    CSecondaryTray__ComputeHiddenRect_Original(pThis, rect);

    if (!g_hasNativeVerticalTaskbar && !g_unloading) {
        MoveTaskbarRectToSide(rect);
    }
}

// While this feature is enabled, the native primary taskbar doesn't auto-hide
// when it's not on the bottom. The rest of its auto-hide handles all edges.
using WilFeatureImpl_61970341_IsEnabled_t = bool(WINAPI*)(void* pThis);
WilFeatureImpl_61970341_IsEnabled_t WilFeatureImpl_61970341_IsEnabled_Original;
bool WINAPI WilFeatureImpl_61970341_IsEnabled_Hook(void* pThis) {
    if (g_hasNativeVerticalTaskbar && !g_unloading) {
        return false;
    }

    return WilFeatureImpl_61970341_IsEnabled_Original(pThis);
}

using TrayUI_MakeStuckRect_t = void(WINAPI*)(void* pThis,
                                             RECT* rect,
                                             RECT* param2,
                                             SIZE param3,
                                             DWORD taskbarPos);
TrayUI_MakeStuckRect_t TrayUI_MakeStuckRect_Original;
void WINAPI TrayUI_MakeStuckRect_Hook(void* pThis,
                                      RECT* rect,
                                      RECT* param2,
                                      SIZE param3,
                                      DWORD taskbarPos) {
    Wh_Log(L">");

    TrayUI_MakeStuckRect_Original(pThis, rect, param2, param3, taskbarPos);

    if (g_hasNativeVerticalTaskbar || taskbarPos != ABE_BOTTOM) {
        return;
    }

    HMONITOR monitor = MonitorFromRect(rect, MONITOR_DEFAULTTONEAREST);

    RECT monitorRect;
    GetMonitorRect(monitor, &monitorRect);

    UINT monitorDpiX = 96;
    UINT monitorDpiY = 96;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);

    if (!g_unloading) {
        int taskbarWidthScaled =
            MulDiv(g_settings.taskbarWidth, monitorDpiX, 96);

        rect->top = monitorRect.top;

        switch (GetTaskbarLocationForMonitor(monitor)) {
            case TaskbarLocation::left:
                rect->left = monitorRect.left;
                rect->right = rect->left + taskbarWidthScaled;
                break;

            case TaskbarLocation::right:
                rect->right = monitorRect.right;
                rect->left = rect->right - taskbarWidthScaled;
                break;

            case TaskbarLocation::top:
            case TaskbarLocation::bottom:
                break;
        }
    } else {
        int taskbarOriginalHeightScaled =
            MulDiv(g_originalTaskbarHeight, monitorDpiY, 96);

        rect->top = rect->bottom - taskbarOriginalHeightScaled;
        rect->left = monitorRect.left;
        rect->right = monitorRect.right;
    }
}

using TrayUI_GetStuckInfo_t = void(WINAPI*)(void* pThis,
                                            RECT* rect,
                                            DWORD* taskbarPos);
TrayUI_GetStuckInfo_t TrayUI_GetStuckInfo_Original;
void WINAPI TrayUI_GetStuckInfo_Hook(void* pThis,
                                     RECT* rect,
                                     DWORD* taskbarPos) {
    Wh_Log(L">");

    TrayUI_GetStuckInfo_Original(pThis, rect, taskbarPos);

    if (g_hasNativeVerticalTaskbar) {
        return;
    }

    switch (g_settings.taskbarLocation) {
        case TaskbarLocation::left:
            *taskbarPos = ABE_LEFT;
            break;

        case TaskbarLocation::right:
            *taskbarPos = ABE_RIGHT;
            break;

        case TaskbarLocation::top:
        case TaskbarLocation::bottom:
            break;
    }
}

DWORD TaskbarLocationToEdge(TaskbarLocation taskbarLocation) {
    switch (taskbarLocation) {
        case TaskbarLocation::left:
            return ABE_LEFT;

        case TaskbarLocation::right:
            return ABE_RIGHT;

        case TaskbarLocation::top:
            return ABE_TOP;

        case TaskbarLocation::bottom:
            return ABE_BOTTOM;
    }

    return ABE_LEFT;
}

constexpr WCHAR kTaskbarSettingsSubKey[] =
    LR"(SOFTWARE\Microsoft\Windows\CurrentVersion\Explorer\Advanced)";
// The native taskbar location, stored as a screen edge (ABE_*).
constexpr WCHAR kTaskbarLocationValueName[] = L"TaskbarLocation";
// Whether the taskbar is shown on all displays.
constexpr WCHAR kMultiMonTaskbarValueName[] = L"MMTaskbarEnabled";

// Makes explorer.exe read that the taskbar isn't shown on all displays.
std::atomic<bool> g_hidingSecondaryTaskbars;

// The taskbar windows read the location from the registry, the primary one
// when it's created, and the secondary ones for themselves. Other readers in
// explorer.exe, such as the taskbar settings, get the stored location, which is
// what's restored when the mod is unloaded.
thread_local bool g_inTrayUI__GetSaveStateAndInitRects;
thread_local bool g_inCSecondaryTray__LoadSettings;

using TrayUI__GetSaveStateAndInitRects_t = void(WINAPI*)(void* pThis);
TrayUI__GetSaveStateAndInitRects_t TrayUI__GetSaveStateAndInitRects_Original;
void WINAPI TrayUI__GetSaveStateAndInitRects_Hook(void* pThis) {
    Wh_Log(L">");

    g_inTrayUI__GetSaveStateAndInitRects = true;

    TrayUI__GetSaveStateAndInitRects_Original(pThis);

    g_inTrayUI__GetSaveStateAndInitRects = false;
}

using CSecondaryTray__LoadSettings_t = HRESULT(WINAPI*)(void* pThis);
CSecondaryTray__LoadSettings_t CSecondaryTray__LoadSettings_Original;
HRESULT WINAPI CSecondaryTray__LoadSettings_Hook(void* pThis) {
    Wh_Log(L">");

    g_inCSecondaryTray__LoadSettings = true;

    HRESULT ret = CSecondaryTray__LoadSettings_Original(pThis);

    g_inCSecondaryTray__LoadSettings = false;

    return ret;
}

bool ShouldOverrideTaskbarLocation() {
    // Quick Settings and the notification center, in other processes, read the
    // primary taskbar location from the registry too.
    if (g_target != Target::Explorer) {
        return GetNativeVerticalTaskbar() == NativeVerticalTaskbar::available;
    }

    return g_inTrayUI__GetSaveStateAndInitRects ||
           g_inCSecondaryTray__LoadSettings;
}

using RegGetValueW_t = decltype(&RegGetValueW);
RegGetValueW_t RegGetValueW_Original;
LONG WINAPI RegGetValueW_Hook(HKEY hkey,
                              LPCWSTR lpSubKey,
                              LPCWSTR lpValue,
                              DWORD dwFlags,
                              LPDWORD pdwType,
                              PVOID pvData,
                              LPDWORD pcbData) {
    DWORD cbData = pcbData ? *pcbData : 0;

    LONG ret = RegGetValueW_Original(hkey, lpSubKey, lpValue, dwFlags, pdwType,
                                     pvData, pcbData);

    if (!lpSubKey || _wcsicmp(lpSubKey, kTaskbarSettingsSubKey) != 0 ||
        !lpValue || !(dwFlags & RRF_RT_REG_DWORD) || !pvData ||
        cbData < sizeof(DWORD)) {
        return ret;
    }

    DWORD value;
    if (g_hidingSecondaryTaskbars &&
        _wcsicmp(lpValue, kMultiMonTaskbarValueName) == 0) {
        value = 0;
    } else if (!g_unloading && ShouldOverrideTaskbarLocation() &&
               hkey == HKEY_CURRENT_USER &&
               _wcsicmp(lpValue, kTaskbarLocationValueName) == 0) {
        TaskbarLocation taskbarLocation = g_inCSecondaryTray__LoadSettings
                                              ? GetTaskbarLocationSecondary()
                                              : g_settings.taskbarLocation;
        value = TaskbarLocationToEdge(taskbarLocation);
    } else {
        return ret;
    }

    if (ret == ERROR_SUCCESS) {
        Wh_Log(L"Overriding %s: %u->%u", lpValue, *(DWORD*)pvData, value);
    } else {
        Wh_Log(L"Overriding %s: %u", lpValue, value);
    }

    *(DWORD*)pvData = value;
    *pcbData = sizeof(DWORD);
    if (pdwType) {
        *pdwType = REG_DWORD;
    }

    return ERROR_SUCCESS;
}

void HookRegGetValueW() {
    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseRegGetValueW = (decltype(&RegGetValueW))GetProcAddress(
        kernelBaseModule, "RegGetValueW");
    WindhawkUtils::SetFunctionHook(pKernelBaseRegGetValueW, RegGetValueW_Hook,
                                   &RegGetValueW_Original);
}

DWORD GetStoredTaskbarLocation() {
    DWORD edge = ABE_BOTTOM;
    DWORD size = sizeof(edge);
    if (RegGetValueW_Original(HKEY_CURRENT_USER, kTaskbarSettingsSubKey,
                              kTaskbarLocationValueName, RRF_RT_REG_DWORD,
                              nullptr, &edge, &size) != ERROR_SUCCESS ||
        edge > ABE_BOTTOM) {
        edge = ABE_BOTTOM;
    }

    return edge;
}

// Each taskbar has its own settings, which natively all return the same
// location. The settings of secondary taskbars are identified when they're
// created, so ones created before the mod was loaded aren't included. Destroyed
// settings aren't removed, since an address is classified again when new
// settings reuse it.
std::mutex g_secondaryTaskbarSettingsMutex;
std::unordered_set<void*> g_secondaryTaskbarSettings;
// The location the secondary taskbars are laid out for, unknown for ones
// created before the mod was loaded.
std::optional<TaskbarLocation> g_secondaryTaskbarsLocation;

bool IsSecondaryTaskListWndSite(IUnknown* taskListWndSite) {
    winrt::com_ptr<IUnknown> site;
    site.copy_from(taskListWndSite);

    auto oleWindow = site.try_as<IOleWindow>();
    HWND hWnd;
    if (!oleWindow || FAILED(oleWindow->GetWindow(&hWnd))) {
        return false;
    }

    WCHAR szClassName[32];
    return GetClassName(GetAncestor(hWnd, GA_ROOT), szClassName,
                        ARRAYSIZE(szClassName)) &&
           _wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0;
}

using TaskbarSettings_TaskbarSettings_t = void*(
    WINAPI*)(void* pThis, void* trayComponentHost, IUnknown* taskListWndSite);
TaskbarSettings_TaskbarSettings_t TaskbarSettings_TaskbarSettings_Original;
void* WINAPI TaskbarSettings_TaskbarSettings_Hook(void* pThis,
                                                  void* trayComponentHost,
                                                  IUnknown* taskListWndSite) {
    Wh_Log(L">");

    void* ret = TaskbarSettings_TaskbarSettings_Original(
        pThis, trayComponentHost, taskListWndSite);

    bool secondary =
        taskListWndSite && IsSecondaryTaskListWndSite(taskListWndSite);
    Wh_Log(L"Secondary taskbar settings: %d", secondary);

    std::lock_guard<std::mutex> guard(g_secondaryTaskbarSettingsMutex);
    if (secondary) {
        g_secondaryTaskbarSettings.insert(pThis);
        g_secondaryTaskbarsLocation = GetTaskbarLocationSecondary();
    } else {
        g_secondaryTaskbarSettings.erase(pThis);
    }

    return ret;
}

// Returns the previous location.
std::optional<TaskbarLocation> SetSecondaryTaskbarsLocation(
    TaskbarLocation taskbarLocation) {
    std::lock_guard<std::mutex> guard(g_secondaryTaskbarSettingsMutex);
    return std::exchange(g_secondaryTaskbarsLocation, taskbarLocation);
}

bool IsSecondaryTaskbarSettings(void* taskbarSettings) {
    std::lock_guard<std::mutex> guard(g_secondaryTaskbarSettingsMutex);
    return g_secondaryTaskbarSettings.contains(taskbarSettings);
}

// The location the taskbar content is laid out for, which it reads again
// whenever the taskbar settings change. The TaskbarLocation values match the
// screen edges.
using TaskbarSettings_Location_t = int(WINAPI*)(void* pThis);
TaskbarSettings_Location_t TaskbarSettings_Location_Original;
int WINAPI TaskbarSettings_Location_Hook(void* pThis) {
    if (!g_hasNativeVerticalTaskbar || g_unloading) {
        return TaskbarSettings_Location_Original(pThis);
    }

    TaskbarLocation taskbarLocation = IsSecondaryTaskbarSettings(pThis)
                                          ? GetTaskbarLocationSecondary()
                                          : g_settings.taskbarLocation;
    return TaskbarLocationToEdge(taskbarLocation);
}

void TaskbarWndProcPreProcess(HWND hWnd,
                              UINT Msg,
                              WPARAM* wParam,
                              LPARAM* lParam) {
    switch (Msg) {
        case 0x5C3: {
            // The taskbar location that affects the jump list animations.
            if (!g_hasNativeVerticalTaskbar && !g_unloading &&
                *wParam == ABE_BOTTOM) {
                HMONITOR monitor = (HMONITOR)*lParam;
                switch (GetTaskbarLocationForMonitor(monitor)) {
                    case TaskbarLocation::left:
                        *wParam = ABE_LEFT;
                        break;

                    case TaskbarLocation::right:
                        *wParam = ABE_RIGHT;
                        break;

                    case TaskbarLocation::top:
                    case TaskbarLocation::bottom:
                        break;
                }
            }
            break;
        }

        case 0x5CA: {
            // A taskbar setting change, 6 being the location, which the
            // Settings app sends along with storing the location it's set to.
            if (g_hasNativeVerticalTaskbar && !g_unloading && *wParam == 6) {
                *lParam = TaskbarLocationToEdge(g_settings.taskbarLocation);
            }
            break;
        }
    }
}

using GetWindowRect_t = decltype(&GetWindowRect);
GetWindowRect_t GetWindowRect_Original;

bool IsTaskbarWindow(HWND hWnd) {
    WCHAR szClassName[32];
    if (!GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName))) {
        return false;
    }

    return _wcsicmp(szClassName, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0;
}

bool UpdateNotifyIcons(XamlRoot xamlRoot);
bool UpdateNotifyIconsIfNeeded(XamlRoot xamlRoot);
bool ApplyStyleIfNeeded(XamlRoot xamlRoot);

HWND FindCurrentProcessWindow(PCWSTR className) {
    struct ENUM_WINDOWS_PARAM {
        PCWSTR className;
        HWND hWnd;
    };

    ENUM_WINDOWS_PARAM param = {className, nullptr};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& param = *reinterpret_cast<ENUM_WINDOWS_PARAM*>(lParam);
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, param.className) == 0) {
                param.hWnd = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&param));

    return param.hWnd;
}

HWND FindCurrentProcessTaskbarWnd() {
    return FindCurrentProcessWindow(L"Shell_TrayWnd");
}

static const UINT g_getTaskbarRectRegisteredMsg =
    RegisterWindowMessage(L"Windhawk_GetTaskbarRect_" WH_MOD_ID);

bool GetTaskbarRectForMonitor(HMONITOR monitor, RECT* rect) {
    SetRectEmpty(rect);

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return false;
    }

    SendMessage(hTaskbarWnd, g_getTaskbarRectRegisteredMsg, (WPARAM)monitor,
                (LPARAM)rect);
    return true;
}

// The work area includes an auto-hidden taskbar.
bool GetMonitorWorkAreaWithoutTaskbar(HMONITOR monitor, RECT* rc) {
    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    if (!GetMonitorInfo(monitor, &monitorInfo)) {
        SetRectEmpty(rc);
        return false;
    }

    RECT taskbarRect;
    if (!GetTaskbarRectForMonitor(monitor, &taskbarRect)) {
        return CopyRect(rc, &monitorInfo.rcWork);
    }

    return SubtractRect(rc, &monitorInfo.rcWork, &taskbarRect);
}

LRESULT TaskbarWndProcPostProcess(HWND hWnd,
                                  UINT Msg,
                                  WPARAM wParam,
                                  LPARAM lParam,
                                  bool secondaryTaskbar,
                                  LRESULT result) {
    switch (Msg) {
        case WM_SIZING: {
            Wh_Log(L"WM_SIZING: %08X", (DWORD)(ULONG_PTR)hWnd);

            if (!g_unloading) {
                RECT* rect = (RECT*)lParam;

                HMONITOR monitor =
                    MonitorFromRect(rect, MONITOR_DEFAULTTONEAREST);

                RECT monitorRect;
                GetMonitorRect(monitor, &monitorRect);

                int taskbarWidthScaled =
                    MulDiv(g_settings.taskbarWidth, GetDpiForWindow(hWnd), 96);

                rect->top = monitorRect.top;

                switch (GetTaskbarLocationForMonitor(monitor)) {
                    case TaskbarLocation::left:
                        rect->left = monitorRect.left;
                        rect->right = rect->left + taskbarWidthScaled;
                        break;

                    case TaskbarLocation::right:
                        rect->right = monitorRect.right;
                        rect->left = rect->right - taskbarWidthScaled;
                        break;

                    case TaskbarLocation::top:
                    case TaskbarLocation::bottom:
                        break;
                }
            }
            break;
        }

        case WM_WINDOWPOSCHANGING: {
            auto* windowpos = (WINDOWPOS*)lParam;
            if ((windowpos->flags & (SWP_NOSIZE | SWP_NOMOVE)) !=
                (SWP_NOSIZE | SWP_NOMOVE)) {
                Wh_Log(L"WM_WINDOWPOSCHANGING (size or move): %08X",
                       (DWORD)(ULONG_PTR)hWnd);

                if (!g_unloading) {
                    if (!(windowpos->flags & SWP_NOSIZE)) {
                        int taskbarWidthScaled = MulDiv(
                            g_settings.taskbarWidth, GetDpiForWindow(hWnd), 96);

                        windowpos->cx = taskbarWidthScaled;
                    }

                    HMONITOR monitor =
                        (HMONITOR)GetProp(hWnd, L"TaskbarMonitor");
                    RECT monitorRect;
                    if (!(windowpos->flags & SWP_NOMOVE) && monitor &&
                        GetMonitorRect(monitor, &monitorRect)) {
                        int width = windowpos->cx;

                        // cx isn't set with SWP_NOSIZE.
                        if (windowpos->flags & SWP_NOSIZE) {
                            RECT currentRect;
                            GetWindowRect_Original(hWnd, &currentRect);
                            width = currentRect.right - currentRect.left;
                        }

                        TaskbarLocation taskbarLocation =
                            GetTaskbarLocationForMonitor(monitor);

                        // Auto-hide positioning: Windows slides the taskbar
                        // between the shown position and the hidden one from
                        // TrayUI_GetDockedRect_Hook, or from
                        // CSecondaryTray__ComputeHiddenRect_Hook for secondary
                        // taskbars, which hide below the monitor without it.
                        if ((!secondaryTaskbar ||
                             CSecondaryTray__ComputeHiddenRect_Original) &&
                            IsTaskbarAutoHideEnabled()) {
                            UINT monitorDpiX = 96;
                            UINT monitorDpiY = 96;
                            GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX,
                                             &monitorDpiY);
                            int shownLeft = GetTaskbarLeft(
                                taskbarLocation, monitorRect, monitorDpiX,
                                width, /*autoHidden=*/false);
                            int hiddenLeft = GetTaskbarLeft(
                                taskbarLocation, monitorRect, monitorDpiX,
                                width, /*autoHidden=*/true);

                            windowpos->x = std::clamp(
                                windowpos->x, std::min(shownLeft, hiddenLeft),
                                std::max(shownLeft, hiddenLeft));
                            windowpos->y = monitorRect.top;
                        } else if (taskbarLocation == TaskbarLocation::right) {
                            windowpos->x = monitorRect.right - width;
                        }
                    }
                }
            }
            break;
        }

        case WM_PAINT:
        case WM_ERASEBKGND: {
            Wh_Log(L"%04X: %08X", Msg, (DWORD)(ULONG_PTR)hWnd);

            // Calling CreateRectRgn posts window size change events which cause
            // element sizes and positions to be recalculated.
            SetWindowRgn(hWnd, nullptr, TRUE);
            break;
        }

        default:
            if (Msg == g_settingsChangedTaskbarMessage) {
                for (const auto& xamlRootRef : g_notifyIconsUpdated) {
                    if (auto xamlRoot = xamlRootRef.get()) {
                        UpdateNotifyIcons(xamlRoot);
                    }
                }
            }
            break;
    }

    return result;
}

using TrayUI_WndProc_t = LRESULT(WINAPI*)(void* pThis,
                                          HWND hWnd,
                                          UINT Msg,
                                          WPARAM wParam,
                                          LPARAM lParam,
                                          bool* flag);
TrayUI_WndProc_t TrayUI_WndProc_Original;
LRESULT WINAPI TrayUI_WndProc_Hook(void* pThis,
                                   HWND hWnd,
                                   UINT Msg,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   bool* flag) {
    if (Msg == g_getTaskbarRectRegisteredMsg) {
        HMONITOR monitor = (HMONITOR)wParam;
        RECT* rect = (RECT*)lParam;
        if (!TrayUI_GetStuckRectForMonitor_Original(pThis, monitor, rect)) {
            SetRectEmpty(rect);
        }
        return 0;
    }

    g_hookCallCounter++;

    TaskbarWndProcPreProcess(hWnd, Msg, &wParam, &lParam);

    LRESULT ret =
        TrayUI_WndProc_Original(pThis, hWnd, Msg, wParam, lParam, flag);

    if (!g_hasNativeVerticalTaskbar) {
        ret = TaskbarWndProcPostProcess(hWnd, Msg, wParam, lParam,
                                        /*secondaryTaskbar=*/false, ret);
    }

    g_hookCallCounter--;

    return ret;
}

using CSecondaryTray_v_WndProc_t = LRESULT(
    WINAPI*)(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
CSecondaryTray_v_WndProc_t CSecondaryTray_v_WndProc_Original;
LRESULT WINAPI CSecondaryTray_v_WndProc_Hook(void* pThis,
                                             HWND hWnd,
                                             UINT Msg,
                                             WPARAM wParam,
                                             LPARAM lParam) {
    g_hookCallCounter++;

    TaskbarWndProcPreProcess(hWnd, Msg, &wParam, &lParam);

    LRESULT ret =
        CSecondaryTray_v_WndProc_Original(pThis, hWnd, Msg, wParam, lParam);

    if (!g_hasNativeVerticalTaskbar) {
        ret = TaskbarWndProcPostProcess(hWnd, Msg, wParam, lParam,
                                        /*secondaryTaskbar=*/true, ret);
    }

    g_hookCallCounter--;

    return ret;
}

// The taskbar button that a jump list was last shown for, in raw pixels.
std::atomic<LONG> g_jumpListButtonTop;
std::atomic<LONG> g_jumpListButtonBottom;

thread_local bool g_inCTaskListWnd_ComputeJumpViewPosition;

using ToRawPixelsInDesktopCoordinates_t = RECT(
    WINAPI*)(const winrt::Windows::Foundation::Rect& rect, UINT dpi, HWND hWnd);
ToRawPixelsInDesktopCoordinates_t ToRawPixelsInDesktopCoordinates_Original;
RECT WINAPI ToRawPixelsInDesktopCoordinates_Hook(
    const winrt::Windows::Foundation::Rect& rect,
    UINT dpi,
    HWND hWnd) {
    RECT result = ToRawPixelsInDesktopCoordinates_Original(rect, dpi, hWnd);

    // The rectangle of the button that a jump list is shown for.
    if (g_inCTaskListWnd_ComputeJumpViewPosition) {
        g_jumpListButtonTop = result.top;
        g_jumpListButtonBottom = result.bottom;
    }

    return result;
}

using CTaskListWnd_ComputeJumpViewPosition_t =
    HRESULT(WINAPI*)(void* pThis,
                     void* taskBtnGroup,
                     int param2,
                     winrt::Windows::Foundation::Point* point,
                     HorizontalAlignment* horizontalAlignment,
                     VerticalAlignment* verticalAlignment);
CTaskListWnd_ComputeJumpViewPosition_t
    CTaskListWnd_ComputeJumpViewPosition_Original;
HRESULT WINAPI CTaskListWnd_ComputeJumpViewPosition_Hook(
    void* pThis,
    void* taskBtnGroup,
    int param2,
    winrt::Windows::Foundation::Point* point,
    HorizontalAlignment* horizontalAlignment,
    VerticalAlignment* verticalAlignment) {
    Wh_Log(L">");

    if (g_hasNativeVerticalTaskbar) {
        g_jumpListButtonTop = 0;
        g_jumpListButtonBottom = 0;

        g_inCTaskListWnd_ComputeJumpViewPosition = true;

        HRESULT ret = CTaskListWnd_ComputeJumpViewPosition_Original(
            pThis, taskBtnGroup, param2, point, horizontalAlignment,
            verticalAlignment);

        g_inCTaskListWnd_ComputeJumpViewPosition = false;

        return ret;
    }

    HRESULT ret = CTaskListWnd_ComputeJumpViewPosition_Original(
        pThis, taskBtnGroup, param2, point, horizontalAlignment,
        verticalAlignment);

    DWORD messagePos = GetMessagePos();
    POINT pt{
        GET_X_LPARAM(messagePos),
        GET_Y_LPARAM(messagePos),
    };

    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    GetMonitorInfo(monitor, &monitorInfo);

    // Place at the bottom center of the monitor, will reposition later in
    // SetWindowPos. Use a different x value each time to force position
    // recalculation.
    static int counter;
    counter = (counter + 1) % 2;
    int x = monitorInfo.rcWork.left +
            (monitorInfo.rcWork.right - monitorInfo.rcWork.left) / 2 + counter;
    point->X = x;
    point->Y = monitorInfo.rcWork.bottom - 1;

    return ret;
}

using CTaskListThumbnailWnd_DisplayUI_t = void*(WINAPI*)(void* pThis,
                                                         void* param1,
                                                         void* param2,
                                                         void* param3,
                                                         void* param4);
CTaskListThumbnailWnd_DisplayUI_t CTaskListThumbnailWnd_DisplayUI_Original;
void* WINAPI CTaskListThumbnailWnd_DisplayUI_Hook(void* pThis,
                                                  void* param1,
                                                  void* param2,
                                                  void* param3,
                                                  void* param4) {
    Wh_Log(L">");

    g_inCTaskListThumbnailWnd_DisplayUI = true;

    void* ret = CTaskListThumbnailWnd_DisplayUI_Original(pThis, param1, param2,
                                                         param3, param4);

    g_inCTaskListThumbnailWnd_DisplayUI = false;

    return ret;
}

using CTaskListThumbnailWnd_LayoutThumbnails_t = void(WINAPI*)(void* pThis);
CTaskListThumbnailWnd_LayoutThumbnails_t
    CTaskListThumbnailWnd_LayoutThumbnails_Original;
void WINAPI CTaskListThumbnailWnd_LayoutThumbnails_Hook(void* pThis) {
    Wh_Log(L">");

    g_inCTaskListThumbnailWnd_LayoutThumbnails = true;

    CTaskListThumbnailWnd_LayoutThumbnails_Original(pThis);

    g_inCTaskListThumbnailWnd_LayoutThumbnails = false;
}

// This hook is unnecessary with XAML refresh (new thumbnails and other UI
// updates). Instead, look for the other location that checks for
// g_inOverflowFlyoutModel_Show.
using XamlExplorerHostWindow_XamlExplorerHostWindow_t =
    void*(WINAPI*)(void* pThis,
                   unsigned int param1,
                   winrt::Windows::Foundation::Rect* rect,
                   unsigned int param3);
XamlExplorerHostWindow_XamlExplorerHostWindow_t
    XamlExplorerHostWindow_XamlExplorerHostWindow_Original;
void* WINAPI XamlExplorerHostWindow_XamlExplorerHostWindow_Hook(
    void* pThis,
    unsigned int param1,
    winrt::Windows::Foundation::Rect* rect,
    unsigned int param3) {
    Wh_Log(L">");

    if (g_inOverflowFlyoutModel_Show) {
        RECT rc{
            .left = static_cast<LONG>(rect->X),
            .top = static_cast<LONG>(rect->Y),
            .right = static_cast<LONG>(rect->X + rect->Width),
            .bottom = static_cast<LONG>(rect->Y + rect->Height),
        };

        HMONITOR monitor = MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST);

        RECT workAreaRect;
        GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

        UINT monitorDpiX = 96;
        UINT monitorDpiY = 96;
        GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);

        winrt::Windows::Foundation::Rect rectNew = *rect;
        rectNew.Width = MulDiv(72, monitorDpiX, 96);

        switch (GetTaskbarLocationForMonitor(monitor)) {
            case TaskbarLocation::left:
                rectNew.X = workAreaRect.left;
                break;

            case TaskbarLocation::right:
                rectNew.X = workAreaRect.right - rectNew.Width;
                break;

            case TaskbarLocation::top:
            case TaskbarLocation::bottom:
                break;
        }

        int maxHeight = MulDiv(314, monitorDpiX, 96);
        if (rectNew.Height > maxHeight) {
            rectNew.Height = maxHeight;
        }

        DWORD messagePos = GetMessagePos();
        POINT pt{
            GET_X_LPARAM(messagePos),
            GET_Y_LPARAM(messagePos),
        };

        rectNew.Y = pt.y - rectNew.Height / 2;

        if (rectNew.Y < workAreaRect.top) {
            rectNew.Y = workAreaRect.top;
        } else if (rectNew.Y > workAreaRect.bottom - rectNew.Height) {
            rectNew.Y = workAreaRect.bottom - rectNew.Height;
        }

        return XamlExplorerHostWindow_XamlExplorerHostWindow_Original(
            pThis, param1, &rectNew, param3);
    }

    return XamlExplorerHostWindow_XamlExplorerHostWindow_Original(pThis, param1,
                                                                  rect, param3);
}

using ResourceDictionary_Lookup_t = winrt::Windows::Foundation::IInspectable*(
    WINAPI*)(void* pThis,
             void** result,
             winrt::Windows::Foundation::IInspectable* key);
ResourceDictionary_Lookup_t ResourceDictionary_Lookup_Original;
winrt::Windows::Foundation::IInspectable* WINAPI
ResourceDictionary_Lookup_Hook(void* pThis,
                               void** result,
                               winrt::Windows::Foundation::IInspectable* key) {
    // Wh_Log(L">");

    auto ret = ResourceDictionary_Lookup_Original(pThis, result, key);
    if (!*ret) {
        return ret;
    }

    auto keyString = key->try_as<winrt::hstring>();
    if (!keyString || keyString != L"TaskbarContextMenuMargin") {
        return ret;
    }

    auto valueThickness = ret->try_as<Thickness>();
    if (!valueThickness) {
        return ret;
    }

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return ret;
    }

    RECT rc;
    if (!GetWindowRect_Original(hTaskbarWnd, &rc)) {
        return ret;
    }

    // TODO: Handle secondary taskbars.
    switch (g_settings.taskbarLocation) {
        case TaskbarLocation::left:
            valueThickness->Bottom -=
                MulDiv(rc.bottom - rc.top, 96, GetDpiForWindow(hTaskbarWnd));
            valueThickness->Bottom += g_settings.taskbarWidth;
            break;

        case TaskbarLocation::right:
            valueThickness->Bottom -=
                MulDiv(rc.bottom - rc.top, 96, GetDpiForWindow(hTaskbarWnd));
            valueThickness->Bottom -= 230;
            break;

        case TaskbarLocation::top:
        case TaskbarLocation::bottom:
            break;
    }

    Wh_Log(L"Overriding value %s", keyString->c_str());
    *ret = winrt::box_value(*valueThickness);

    return ret;
}

using SystemTrayController_GetFrameSize_t =
    double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTrayController_GetFrameSize_t SystemTrayController_GetFrameSize_Original;
double WINAPI SystemTrayController_GetFrameSize_Hook(void* pThis,
                                                     int enumTaskbarSize) {
    Wh_Log(L">");

    if ((enumTaskbarSize == 1 || enumTaskbarSize == 2) && !g_unloading) {
        return GetPrimaryTaskbarMonitorHeightDpiUnscaled();
    }

    return SystemTrayController_GetFrameSize_Original(pThis, enumTaskbarSize);
}

using SystemTraySecondaryController_GetFrameSize_t =
    double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTraySecondaryController_GetFrameSize_t
    SystemTraySecondaryController_GetFrameSize_Original;
double WINAPI
SystemTraySecondaryController_GetFrameSize_Hook(void* pThis,
                                                int enumTaskbarSize) {
    Wh_Log(L">");

    if ((enumTaskbarSize == 1 || enumTaskbarSize == 2) && !g_unloading) {
        return GetPrimaryTaskbarMonitorHeightDpiUnscaled();
    }

    return SystemTraySecondaryController_GetFrameSize_Original(pThis,
                                                               enumTaskbarSize);
}

using TaskbarConfiguration_GetFrameSize_t =
    double(WINAPI*)(int enumTaskbarSize);
TaskbarConfiguration_GetFrameSize_t TaskbarConfiguration_GetFrameSize_Original;
double WINAPI TaskbarConfiguration_GetFrameSize_Hook(int enumTaskbarSize) {
    Wh_Log(L">");

    if ((enumTaskbarSize == 1 || enumTaskbarSize == 2) && !g_unloading) {
        if (!g_originalTaskbarHeight) {
            g_originalTaskbarHeight =
                TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
        }

        return GetPrimaryTaskbarMonitorHeightDpiUnscaled();
    }

    return TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
}

#ifdef _M_ARM64
thread_local double* g_TaskbarConfiguration_UpdateFrameSize_frameSize;

using TaskbarConfiguration_UpdateFrameSize_t = void(WINAPI*)(void* pThis);
TaskbarConfiguration_UpdateFrameSize_t
    TaskbarConfiguration_UpdateFrameSize_SymbolAddress;
TaskbarConfiguration_UpdateFrameSize_t
    TaskbarConfiguration_UpdateFrameSize_Original;
void WINAPI TaskbarConfiguration_UpdateFrameSize_Hook(void* pThis) {
    Wh_Log(L">");

    static LONG frameSizeOffset = []() -> LONG {
        if (!TaskbarConfiguration_UpdateFrameSize_SymbolAddress) {
            Wh_Log(
                L"Error: TaskbarConfiguration_UpdateFrameSize_SymbolAddress is "
                L"null");
            return 0;
        }

        // Find the offset to the frame size.
        // str d16, [x19, #0x50]
        const DWORD* start =
            (const DWORD*)TaskbarConfiguration_UpdateFrameSize_SymbolAddress;
        const DWORD* end = start + 0x80;
        std::regex regex1(R"(str\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }

            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }

            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }

            // Wh_Log(L"%S", result1.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"frameSizeOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }

        Wh_Log(L"frameSizeOffset not found");
        return 0;
    }();

    if (!frameSizeOffset) {
        Wh_Log(L"Error: frameSizeOffset is invalid");
        TaskbarConfiguration_UpdateFrameSize_Original(pThis);
        return;
    }

    g_TaskbarConfiguration_UpdateFrameSize_frameSize =
        (double*)((BYTE*)pThis + frameSizeOffset);

    TaskbarConfiguration_UpdateFrameSize_Original(pThis);

    g_TaskbarConfiguration_UpdateFrameSize_frameSize = nullptr;
}

using Event_operator_call_t = void(WINAPI*)(void* pThis);
Event_operator_call_t Event_operator_call_Original;
void WINAPI Event_operator_call_Hook(void* pThis) {
    Wh_Log(L">");

    if (g_TaskbarConfiguration_UpdateFrameSize_frameSize && !g_unloading) {
        if (!g_originalTaskbarHeight) {
            g_originalTaskbarHeight =
                *g_TaskbarConfiguration_UpdateFrameSize_frameSize;
        }

        *g_TaskbarConfiguration_UpdateFrameSize_frameSize =
            GetPrimaryTaskbarMonitorHeightDpiUnscaled();
    }

    Event_operator_call_Original(pThis);
}
#endif  // _M_ARM64

using SystemTrayController_UpdateFrameSize_t = void(WINAPI*)(void* pThis);
SystemTrayController_UpdateFrameSize_t
    SystemTrayController_UpdateFrameSize_SymbolAddress;
SystemTrayController_UpdateFrameSize_t
    SystemTrayController_UpdateFrameSize_Original;
void WINAPI SystemTrayController_UpdateFrameSize_Hook(void* pThis) {
    Wh_Log(L">");

    static LONG lastHeightOffset = []() -> LONG {
        if (!SystemTrayController_UpdateFrameSize_SymbolAddress) {
            Wh_Log(
                L"Error: SystemTrayController_UpdateFrameSize_SymbolAddress is "
                L"null");
            return 0;
        }

        // Find the last height offset to reset the height value.
#if defined(_M_X64)
        // 66 0f 2e b3 b0 00 00 00 UCOMISD    uVar4,qword ptr [RBX + 0xb0]
        // 7a 4c                   JP         LAB_180075641
        // 75 4a                   JNZ        LAB_180075641
        //
        // Newer insider builds (first seen in 2126.5501.20.6000):
        // 660f2e87b0000000 ucomisd xmm0, mmword ptr [rdi+0B0h]
        // 7a02             jp      18006c931
        // 7410             je      18006c941
        //
        // Newer insider builds (first seen in 2604.8002.400.0):
        // 66 0f 2e b7 b0 00 00 00   UCOMISD    XMM6,qword ptr [RDI + 0xb0]
        // 7a 06                     JP         LAB_1800828e3
        // 0f 84 84 00 00 00         JZ         LAB_180082967
        const BYTE* start =
            (const BYTE*)SystemTrayController_UpdateFrameSize_SymbolAddress;
        const BYTE* end = start + 0x400;
        for (const BYTE* p = start; p != end; p++) {
            if (p[0] == 0x66 && p[1] == 0x0F && p[2] == 0x2E &&
                (p[3] & 0xC0) == 0x80 && p[8] == 0x7A &&
                (p[10] == 0x74 || p[10] == 0x75 ||
                 (p[10] == 0x0F && (p[11] == 0x84 || p[11] == 0x85)))) {
                LONG offset = *(LONG*)(p + 4);
                Wh_Log(L"lastHeightOffset=0x%X", offset);
                return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
            }
        }
#elif defined(_M_ARM64)
        // fd405a70 ldr  d16,[x19,#0xB0]
        // 1e702000 fcmp d0,d16
        // 54000080 beq  [...]::UpdateFrameSize+0x6c
        const DWORD* start =
            (const DWORD*)SystemTrayController_UpdateFrameSize_SymbolAddress;
        const DWORD* end = start + 0x100;
        std::regex regex1(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])");
        std::regex regex2(R"(fcmp\s+d\d+, d\d+)");
        std::regex regex3(R"(b\.eq\s+0x[0-9a-f]+)");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }

            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }

            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }

            WH_DISASM_RESULT result2;
            if (!Wh_Disasm((void*)(p + 1), &result2)) {
                break;
            }
            std::string_view s2 = result2.text;
            if (!std::regex_match(s2.begin(), s2.end(), regex2)) {
                continue;
            }
            WH_DISASM_RESULT result3;
            if (!Wh_Disasm((void*)(p + 2), &result3)) {
                break;
            }
            std::string_view s3 = result3.text;
            if (!std::regex_match(s3.begin(), s3.end(), regex3)) {
                continue;
            }

            // Wh_Log(L"%S", result1.text);
            // Wh_Log(L"%S", result2.text);
            // Wh_Log(L"%S", result3.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"lastHeightOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#else
#error "Unsupported architecture"
#endif

        Wh_Log(L"lastHeightOffset not found");
        return 0;
    }();

    if (lastHeightOffset) {
        *(double*)((BYTE*)pThis + lastHeightOffset) = 0;
    } else {
        Wh_Log(L"Error: lastHeightOffset is invalid");
    }

    g_inSystemTrayController_UpdateFrameSize = true;

    SystemTrayController_UpdateFrameSize_Original(pThis);

    g_inSystemTrayController_UpdateFrameSize = false;
}

void* TaskbarController_OnGroupingModeChanged_Original;

FrameworkElement GetTaskbarFrameElement(void* taskbarController) {
    static LONG taskbarFrameOffset = []() -> LONG {
        if (!TaskbarController_OnGroupingModeChanged_Original) {
            Wh_Log(
                L"Error: TaskbarController_OnGroupingModeChanged_Original is "
                L"null");
            return 0;
        }

#if defined(_M_X64)
        // 48:83EC 28               | sub rsp,28
        // 48:8B81 88020000         | mov rax,qword ptr ds:[rcx+288]
        // or
        // 4C:8B81 80020000         | mov r8,qword ptr ds:[rcx+280]
        const BYTE* p =
            (const BYTE*)TaskbarController_OnGroupingModeChanged_Original;
        if (p && p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xEC &&
            (p[4] == 0x48 || p[4] == 0x4C) && p[5] == 0x8B &&
            (p[6] & 0xC0) == 0x80) {
            LONG offset = *(LONG*)(p + 7);
            Wh_Log(L"taskbarFrameOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#elif defined(_M_ARM64)
        // 00000001`806b1810 a9bf7bfd stp fp,lr,[sp,#-0x10]!
        // 00000001`806b1814 910003fd mov fp,sp
        // 00000001`806b1818 aa0003e8 mov x8,x0
        // 00000001`806b181c f9414500 ldr x0,[x8,#0x288]
        const DWORD* start =
            (const DWORD*)TaskbarController_OnGroupingModeChanged_Original;
        const DWORD* end = start + 10;
        std::regex regex1(R"(ldr\s+x\d+, \[x\d+, #0x([0-9a-f]+)\])");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }

            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }

            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }

            // Wh_Log(L"%S", result1.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"taskbarFrameOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#else
#error "Unsupported architecture"
#endif

        Wh_Log(L"taskbarFrameOffset not found");
        return 0;
    }();

    if (!taskbarFrameOffset) {
        Wh_Log(L"Error: taskbarFrameOffset is invalid");
        return nullptr;
    }

    void* taskbarFrame =
        *(void**)((BYTE*)taskbarController + taskbarFrameOffset);
    if (!taskbarFrame) {
        Wh_Log(L"Error: taskbarFrame is null");
        return nullptr;
    }

    FrameworkElement taskbarFrameElement = nullptr;
    ((IUnknown**)taskbarFrame)[1]->QueryInterface(
        winrt::guid_of<FrameworkElement>(),
        winrt::put_abi(taskbarFrameElement));
    if (!taskbarFrameElement) {
        Wh_Log(L"Error: taskbarFrameElement is null");
        return nullptr;
    }

    return taskbarFrameElement;
}

// Removes the items whose element was destroyed, and finds the item of the
// given element.
template <typename T>
auto FindTrackedElement(std::vector<T>& items, FrameworkElement element) {
    std::erase_if(items, [](const T& item) { return !item.element.get(); });
    return std::find_if(items.begin(), items.end(), [&element](const T& item) {
        return item.element.get() == element;
    });
}

// Frames the custom width was applied to, with the width the taskbar gave them.
struct NativeFrame {
    winrt::weak_ref<FrameworkElement> element;
    double width;
};

void TrackNativeFrameWidth(std::vector<NativeFrame>& frames,
                           FrameworkElement element,
                           double width) {
    auto it = FindTrackedElement(frames, element);
    if (it != frames.end()) {
        it->width = width;
    } else {
        frames.push_back({
            .element = winrt::make_weak(element),
            .width = width,
        });
    }
}

void UpdateNativeFrameWidths(const std::vector<NativeFrame>& frames) {
    for (const auto& frame : frames) {
        if (auto element = frame.element.get()) {
            element.Width(g_unloading ? frame.width : g_settings.taskbarWidth);
        }
    }
}

std::vector<NativeFrame> g_nativeTaskbarFrames;

void ApplyNativeTaskbarFrameWidth(FrameworkElement taskbarFrameElement) {
    // A vertical frame is given a width, and a horizontal one a height.
    double width = taskbarFrameElement.Width();
    if (std::isnan(width) || !std::isnan(taskbarFrameElement.Height())) {
        auto it =
            FindTrackedElement(g_nativeTaskbarFrames, taskbarFrameElement);
        if (it != g_nativeTaskbarFrames.end()) {
            g_nativeTaskbarFrames.erase(it);
        }
        return;
    }

    TrackNativeFrameWidth(g_nativeTaskbarFrames, taskbarFrameElement, width);

    if (!g_unloading) {
        Wh_Log(L"Setting width: %f->%d", width, g_settings.taskbarWidth);
        taskbarFrameElement.Width(g_settings.taskbarWidth);
    }
}

// Buttons in the overflow flyout and on horizontal taskbars aren't sized by the
// taskbar width.
bool IsVerticalTaskbarFrameButton(FrameworkElement element) {
    auto repeater =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (!repeater || repeater.Name() != L"TaskbarFrameRepeater") {
        return false;
    }

    auto rootGrid =
        Media::VisualTreeHelper::GetParent(repeater).try_as<FrameworkElement>();
    auto taskbarFrame = rootGrid ? Media::VisualTreeHelper::GetParent(rootGrid)
                                       .try_as<FrameworkElement>()
                                 : nullptr;

    // A horizontal frame is given a height.
    return !taskbarFrame || std::isnan(taskbarFrame.Height());
}

// Buttons give their label a fixed maximum width when they first show it,
// which is the same for all buttons. The taskbar width is used instead, so that
// labels fill the button like the Start button label.
double g_nativeTaskListButtonLabelMaxWidth =
    std::numeric_limits<double>::quiet_NaN();

void UpdateNativeTaskListButtonLabelMaxWidth(FrameworkElement taskListButton) {
    auto iconPanel = FindChildByName(taskListButton, L"IconPanel");
    if (!iconPanel) {
        return;
    }

    auto label = FindChildByName(iconPanel, L"LabelControl");
    if (!label) {
        return;
    }

    // The maximum width is infinite until the button shows a label.
    double maxWidth = label.MaxWidth();
    if (std::isinf(maxWidth)) {
        return;
    }

    // No label is changed before the native maximum width is known.
    if (std::isnan(g_nativeTaskListButtonLabelMaxWidth)) {
        g_nativeTaskListButtonLabelMaxWidth = maxWidth;
    }

    label.MaxWidth(g_unloading ? g_nativeTaskListButtonLabelMaxWidth
                               : g_settings.taskbarWidth);
}

// Taskbar buttons the custom width was applied to. A vertical taskbar sizes
// buttons without a label to the frame size, and buttons with a label to the
// taskbar width.
struct NativeTaskListButton {
    winrt::weak_ref<FrameworkElement> element;
    // Valid as long as the element is alive.
    void* taskListButton;
};

std::vector<NativeTaskListButton> g_nativeTaskListButtons;

// The frame size the taskbar gives buttons, which is the same for all of them.
// Buttons without a label have an icon panel of that width.
double g_nativeTaskListButtonFrameSize =
    std::numeric_limits<double>::quiet_NaN();

using TaskListButton_TaskbarFrameSize_t = void(WINAPI*)(void* pThis,
                                                        double frameSize);
TaskListButton_TaskbarFrameSize_t TaskListButton_TaskbarFrameSize_Original;

FrameworkElement GetTaskListButtonElement(void* taskListButton) {
    winrt::Windows::Foundation::IUnknown taskListButtonIUnknown;
    winrt::copy_from_abi(taskListButtonIUnknown, (void**)taskListButton + 3);
    return taskListButtonIUnknown.try_as<FrameworkElement>();
}

void TrackNativeTaskListButton(void* taskListButton, FrameworkElement element) {
    if (FindTrackedElement(g_nativeTaskListButtons, element) ==
        g_nativeTaskListButtons.end()) {
        g_nativeTaskListButtons.push_back({
            .element = winrt::make_weak(element),
            .taskListButton = taskListButton,
        });
    }
}

double GetNativeTaskListButtonFrameSize(void* taskListButton,
                                        double frameSize) {
    auto element = GetTaskListButtonElement(taskListButton);
    if (!element || !IsVerticalTaskbarFrameButton(element)) {
        return frameSize;
    }

    g_nativeTaskListButtonFrameSize = frameSize;
    TrackNativeTaskListButton(taskListButton, element);

    return g_unloading ? frameSize : g_settings.taskbarWidth;
}

// The taskbar gives buttons the frame size when they're created, so buttons
// that existed before the mod was loaded get the custom width when they update
// their visual states.
void ApplyNativeTaskListButtonFrameSize(void* taskListButton,
                                        FrameworkElement element) {
    if (FindTrackedElement(g_nativeTaskListButtons, element) !=
        g_nativeTaskListButtons.end()) {
        return;
    }

    if (std::isnan(g_nativeTaskListButtonFrameSize)) {
        if (auto iconPanel = FindChildByName(element, L"IconPanel")) {
            g_nativeTaskListButtonFrameSize = iconPanel.Width();
        }
    }

    TrackNativeTaskListButton(taskListButton, element);

    Wh_Log(L"Applying the custom width to a button");

    TaskListButton_TaskbarFrameSize_Original(taskListButton,
                                             g_settings.taskbarWidth);
}

// Buttons update their visual states when their size changes. The icon panel
// of buttons without a label has the width of the frame size, and resizing it
// makes existing buttons get the custom width right away.
void ResizeNativeTaskListButtonIconPanels(
    FrameworkElement taskbarFrameElement) {
    auto rootGrid = FindChildByName(taskbarFrameElement, L"RootGrid");
    if (!rootGrid) {
        return;
    }

    auto repeater = FindChildByName(rootGrid, L"TaskbarFrameRepeater");
    if (!repeater) {
        return;
    }

    EnumChildElements(repeater, [](FrameworkElement child) {
        if (winrt::get_class_name(child) != L"Taskbar.TaskListButton" ||
            FindTrackedElement(g_nativeTaskListButtons, child) !=
                g_nativeTaskListButtons.end()) {
            return false;
        }

        auto iconPanel = FindChildByName(child, L"IconPanel");
        if (!iconPanel) {
            return false;
        }

        // Buttons with a label have an Auto (NaN) icon panel width.
        double width = iconPanel.Width();
        if (std::isnan(width) || width == g_settings.taskbarWidth) {
            return false;
        }

        if (std::isnan(g_nativeTaskListButtonFrameSize)) {
            g_nativeTaskListButtonFrameSize = width;
        }

        iconPanel.Width(g_settings.taskbarWidth);
        return false;
    });
}

void WINAPI TaskListButton_TaskbarFrameSize_Hook(void* pThis,
                                                 double frameSize) {
    Wh_Log(L"> %f", frameSize);

    try {
        frameSize = GetNativeTaskListButtonFrameSize(pThis, frameSize);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }

    TaskListButton_TaskbarFrameSize_Original(pThis, frameSize);
}

void UpdateNativeTaskListButtonFrameSizes() {
    double frameSize =
        g_unloading ? g_nativeTaskListButtonFrameSize : g_settings.taskbarWidth;

    for (const auto& nativeTaskListButton : g_nativeTaskListButtons) {
        auto element = nativeTaskListButton.element.get();
        if (!element) {
            continue;
        }

        UpdateNativeTaskListButtonLabelMaxWidth(element);

        if (!std::isnan(frameSize)) {
            TaskListButton_TaskbarFrameSize_Original(
                nativeTaskListButton.taskListButton, frameSize);
        }
    }
}

using TaskbarController_UpdateFrameHeight_t = void(WINAPI*)(void* pThis);
TaskbarController_UpdateFrameHeight_t
    TaskbarController_UpdateFrameHeight_Original;
void WINAPI TaskbarController_UpdateFrameHeight_Hook(void* pThis) {
    Wh_Log(L">");

    if (g_hasNativeVerticalTaskbar) {
        TaskbarController_UpdateFrameHeight_Original(pThis);

        try {
            if (auto taskbarFrameElement = GetTaskbarFrameElement(pThis)) {
                ApplyNativeTaskbarFrameWidth(taskbarFrameElement);

                // A vertical frame is given a width.
                if (!g_unloading && !std::isnan(taskbarFrameElement.Width())) {
                    ResizeNativeTaskListButtonIconPanels(taskbarFrameElement);
                }
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
        return;
    }

    if (g_unloading) {
        return TaskbarController_UpdateFrameHeight_Original(pThis);
    }

    FrameworkElement taskbarFrameElement = GetTaskbarFrameElement(pThis);
    if (!taskbarFrameElement) {
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }

    // Skip calling original, which sets a different height and causes troubles.

    taskbarFrameElement.MaxHeight(std::numeric_limits<double>::infinity());

    // Set the width to NaN (Auto) to always match the parent. Height will be
    // set in TaskbarFrame_MeasureOverride_Hook.
    taskbarFrameElement.Width(std::numeric_limits<double>::quiet_NaN());

    // Adjust parent grid height too, for compatibility with some tablet or
    // touch-optimized mode.
    auto contentGrid = Media::VisualTreeHelper::GetParent(taskbarFrameElement)
                           .try_as<Controls::Grid>();
    if (contentGrid) {
        contentGrid.Height(std::numeric_limits<double>::quiet_NaN());
    }
}

using SystemTraySecondaryController_UpdateFrameSize_t =
    void(WINAPI*)(void* pThis);
SystemTraySecondaryController_UpdateFrameSize_t
    SystemTraySecondaryController_UpdateFrameSize_Original;
void WINAPI SystemTraySecondaryController_UpdateFrameSize_Hook(void* pThis) {
    Wh_Log(L">");

    g_inSystemTrayController_UpdateFrameSize = true;

    SystemTraySecondaryController_UpdateFrameSize_Original(pThis);

    g_inSystemTrayController_UpdateFrameSize = false;
}

using SystemTrayFrame_Height_t = void(WINAPI*)(void* pThis, double value);
SystemTrayFrame_Height_t SystemTrayFrame_Height_Original;
void WINAPI SystemTrayFrame_Height_Hook(void* pThis, double value) {
    // Wh_Log(L">");

    if (g_inSystemTrayController_UpdateFrameSize) {
        Wh_Log(L">");
        // Set the system tray height to NaN, otherwise it may not match the
        // custom taskbar height.
        value = std::numeric_limits<double>::quiet_NaN();
    }

    SystemTrayFrame_Height_Original(pThis, value);
}

// The height setter in builds with newer C++/WinRT versions.
FrameworkElement_SetDouble_t SystemTrayFrame_SetDouble_Height_Original;
void WINAPI SystemTrayFrame_SetDouble_Height_Hook(void* pThis,
                                                  void* method,
                                                  double* value) {
    // Wh_Log(L">");

    if (g_inSystemTrayController_UpdateFrameSize &&
        GetVcallThunkVtableOffset(method) == kFrameworkElementPutHeightOffset) {
        Wh_Log(L">");
        double height = std::numeric_limits<double>::quiet_NaN();
        SystemTrayFrame_SetDouble_Height_Original(pThis, method, &height);
        return;
    }

    SystemTrayFrame_SetDouble_Height_Original(pThis, method, value);
}

std::vector<NativeFrame> g_nativeSystemTrayFrames;

// The detailed layout gives the clock button and the button next to it fixed
// heights. They're made minimum heights instead, so that the buttons fit their
// content like in the compact layout.
void UpdateNativeTrayButtonHeights(FrameworkElement systemTrayFrame) {
    auto grid = FindChildByName(systemTrayFrame, L"SystemTrayFrameGrid");
    if (!grid) {
        return;
    }

    PCWSTR fromProperty = g_unloading ? L"MinHeight" : L"Height";
    PCWSTR toProperty = g_unloading ? L"Height" : L"MinHeight";

    for (const auto& group : VisualStateManager::GetVisualStateGroups(grid)) {
        if (group.Name() != L"LayoutStates") {
            continue;
        }

        for (const auto& state : group.States()) {
            if (state.Name() != L"VerticalLayout") {
                continue;
            }

            // Setters from markup keep their target as a name, which isn't
            // exposed, so only the property of the target path is replaced.
            std::vector<TargetPropertyPath> targetPaths;
            for (const auto& setterBase : state.Setters()) {
                auto setter = setterBase.try_as<Setter>();
                if (!setter) {
                    continue;
                }

                auto targetPath = setter.Target();
                if (targetPath && targetPath.Path() &&
                    targetPath.Path().Path() == fromProperty) {
                    targetPaths.push_back(targetPath);
                }
            }

            if (targetPaths.empty()) {
                continue;
            }

            // The setters of a state are unapplied with the property they
            // target, so an applied state is left before it's changed.
            auto currentState = group.CurrentState();
            auto control = systemTrayFrame.as<Controls::Control>();
            bool isCurrentState =
                currentState && currentState.Name() == L"VerticalLayout";
            if (isCurrentState) {
                VisualStateManager::GoToState(control, L"NormalLayout", false);
            }

            Wh_Log(L"Replacing %zu %s setters with %s", targetPaths.size(),
                   fromProperty, toProperty);

            for (const auto& targetPath : targetPaths) {
                targetPath.Path(PropertyPath(toProperty));
            }

            if (isCurrentState) {
                VisualStateManager::GoToState(control, L"VerticalLayout",
                                              false);
            }
        }
    }
}

using SystemTrayFrame_UpdateLayoutState_t = void(WINAPI*)(void* pThis);
SystemTrayFrame_UpdateLayoutState_t SystemTrayFrame_UpdateLayoutState_Original;
void WINAPI SystemTrayFrame_UpdateLayoutState_Hook(void* pThis) {
    Wh_Log(L">");

    try {
        FrameworkElement systemTrayFrame = nullptr;
        ((IUnknown**)pThis)[1]->QueryInterface(
            winrt::guid_of<FrameworkElement>(),
            winrt::put_abi(systemTrayFrame));
        if (systemTrayFrame) {
            UpdateNativeTrayButtonHeights(systemTrayFrame);
        }
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }

    SystemTrayFrame_UpdateLayoutState_Original(pThis);
}

// The width of the native vertical taskbar without labels, which fits a single
// column of tray icons.
constexpr double kTrayIconMinColumnWidth = 48;

// The tray uses the detailed layout, which arranges icons in grids, for the
// grouping modes that show labels, and the compact layout, which arranges them
// in a single column, for the one that doesn't. The layout follows the taskbar
// width instead, with the detailed one used if two columns fit.
using TaskbarSettings_GroupingMode_t = int(WINAPI*)(void* pThis);
TaskbarSettings_GroupingMode_t TaskbarSettings_GroupingMode_Original;
int WINAPI TaskbarSettings_GroupingMode_Hook(void* pThis) {
    int groupingMode = TaskbarSettings_GroupingMode_Original(pThis);
    if (g_unloading) {
        return groupingMode;
    }

    // Grouping mode 0 always combines buttons and hides labels.
    if (g_settings.taskbarWidth < kTrayIconMinColumnWidth * 2) {
        return 0;
    }

    return groupingMode != 0 ? groupingMode : 1;
}

template <typename T>
T FindDescendant(DependencyObject element) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        if (auto result = child.try_as<T>()) {
            return result;
        }

        if (auto result = FindDescendant<T>(child)) {
            return result;
        }
    }

    return nullptr;
}

// Arranges the items in as many columns as fit the taskbar width, but not more
// than there are items. Like in the native layout, the columns split the
// taskbar width, which aligns the columns of all the grids.
void ConfigureNativeTrayIconGrid(DependencyObject itemsHost,
                                 unsigned int itemCount) {
    auto wrapGrid = FindDescendant<Controls::WrapGrid>(itemsHost);
    if (!wrapGrid) {
        return;
    }

    double width = g_settings.taskbarWidth;
    int maxColumns = std::max(1, (int)(width / kTrayIconMinColumnWidth));
    int columns = std::clamp((int)itemCount, 1, maxColumns);

    double scale = 1;
    if (auto xamlRoot = wrapGrid.XamlRoot()) {
        scale = xamlRoot.RasterizationScale();
    }

    double itemWidth = std::floor(width / columns * scale) / scale;

    wrapGrid.MaximumRowsOrColumns(columns);
    wrapGrid.ItemWidth(std::max(1.0, itemWidth));
}

// The detailed layout arranges tray icons in up to three columns that fill the
// default width.
using SystemTrayFrame_ConfigureWrapGridColumns_t =
    void(WINAPI*)(void* itemsHost, unsigned int itemCount, double width);
SystemTrayFrame_ConfigureWrapGridColumns_t
    SystemTrayFrame_ConfigureWrapGridColumns_Original;
void WINAPI
SystemTrayFrame_ConfigureWrapGridColumns_Hook(void* itemsHost,
                                              unsigned int itemCount,
                                              double width) {
    Wh_Log(L"> %u %f", itemCount, width);

    SystemTrayFrame_ConfigureWrapGridColumns_Original(itemsHost, itemCount,
                                                      width);

    if (g_unloading) {
        return;
    }

    try {
        DependencyObject itemsHostObject = nullptr;
        winrt::copy_from_abi(itemsHostObject, *(void**)itemsHost);
        if (itemsHostObject) {
            ConfigureNativeTrayIconGrid(itemsHostObject, itemCount);
        }
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }
}

FrameworkElement FindDescendantByName(DependencyObject element, PCWSTR name) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        auto childElement = child.try_as<FrameworkElement>();
        if (childElement && childElement.Name() == name) {
            return childElement;
        }

        if (auto result = FindDescendantByName(child, name)) {
            return result;
        }
    }

    return nullptr;
}

// Like the native layout, insets the first and last icons of each row from the
// taskbar edges, but for the columns of the grid instead of the default ones.
bool ApplyNativeTrayIconGridEdgePadding(Controls::ItemsControl itemsControl,
                                        unsigned int itemCount) {
    auto wrapGrid = itemsControl.ItemsPanelRoot().try_as<Controls::WrapGrid>();
    if (!wrapGrid) {
        return false;
    }

    double width = g_settings.taskbarWidth;
    double itemWidth = wrapGrid.ItemWidth();
    int maximumColumns = wrapGrid.MaximumRowsOrColumns();
    if (!(itemWidth > 0) || maximumColumns < 1) {
        return false;
    }

    constexpr double kInset = 4;
    unsigned int columns = maximumColumns;
    unsigned int rows = (itemCount + columns - 1) / columns;
    double leftover = std::max(width - itemWidth * columns, 0.0);

    for (unsigned int i = 0; i < itemCount; i++) {
        auto container = itemsControl.ContainerFromIndex(static_cast<int>(i));
        if (!container) {
            continue;
        }

        auto control = FindDescendant<Controls::Control>(container);
        if (!control) {
            continue;
        }

        unsigned int row = i / columns;
        unsigned int column = i % columns;
        unsigned int rowItemCount =
            row == rows - 1 ? itemCount - row * columns : columns;

        Thickness padding{};
        if (column == 0) {
            padding.Left = kInset;
        }

        if (column == rowItemCount - 1) {
            double rowLeftover = rowItemCount == columns ? leftover : 0;
            padding.Right = std::max(kInset - rowLeftover, 0.0);
        }

        control.Padding(padding);

        // The content of icons with a background is inset with the background.
        auto contentGrid = FindDescendantByName(control, L"ContentGrid");
        if (!contentGrid) {
            continue;
        }

        if (FindDescendantByName(control, L"BackgroundBorder")) {
            contentGrid.Margin(padding);
        } else {
            contentGrid.as<DependencyObject>().ClearValue(
                FrameworkElement::MarginProperty());
        }
    }

    return true;
}

// The native layout computes the edge padding of tray icons for up to three
// columns that fill the default width.
using SystemTrayFrame_ApplyPositionAwareHorizontalPadding_t =
    void(WINAPI*)(void* itemsControl, unsigned int itemCount);
SystemTrayFrame_ApplyPositionAwareHorizontalPadding_t
    SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Original;
void WINAPI SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Hook(
    void* itemsControl,
    unsigned int itemCount) {
    Wh_Log(L"> %u", itemCount);

    if (!g_unloading) {
        try {
            Controls::ItemsControl itemsControlObject = nullptr;
            winrt::copy_from_abi(itemsControlObject, *(void**)itemsControl);
            if (itemsControlObject && ApplyNativeTrayIconGridEdgePadding(
                                          itemsControlObject, itemCount)) {
                return;
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Original(itemsControl,
                                                                 itemCount);
}

double GetNativeSystemTrayFrameWidth(FrameworkElement systemTrayFrame,
                                     double width) {
    TrackNativeFrameWidth(g_nativeSystemTrayFrames, systemTrayFrame, width);
    UpdateNativeTrayButtonHeights(systemTrayFrame);

    return g_unloading ? width : g_settings.taskbarWidth;
}

double OverrideNativeSystemTrayFrameWidth(void* pThis, double value) {
    // The frame of a vertical taskbar is given a width, and the frame of a
    // horizontal one a height, with an Auto (NaN) width.
    if (!g_inSystemTrayController_UpdateFrameSize || std::isnan(value)) {
        return value;
    }

    Wh_Log(L"> %f", value);

    try {
        FrameworkElement systemTrayFrame = nullptr;
        (*(IUnknown**)pThis)
            ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                             winrt::put_abi(systemTrayFrame));
        if (systemTrayFrame && winrt::get_class_name(systemTrayFrame) ==
                                   L"SystemTray.SystemTrayFrame") {
            value = GetNativeSystemTrayFrameWidth(systemTrayFrame, value);
        }
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }

    return value;
}

using SystemTrayFrame_Width_t = void(WINAPI*)(void* pThis, double value);
SystemTrayFrame_Width_t SystemTrayFrame_Width_Original;
void WINAPI SystemTrayFrame_Width_Hook(void* pThis, double value) {
    SystemTrayFrame_Width_Original(
        pThis, OverrideNativeSystemTrayFrameWidth(pThis, value));
}

// The width setter in builds with newer C++/WinRT versions.
FrameworkElement_SetDouble_t SystemTrayFrame_SetDouble_Width_Original;
void WINAPI SystemTrayFrame_SetDouble_Width_Hook(void* pThis,
                                                 void* method,
                                                 double* value) {
    if (g_inSystemTrayController_UpdateFrameSize &&
        GetVcallThunkVtableOffset(method) == kFrameworkElementPutWidthOffset) {
        double width = OverrideNativeSystemTrayFrameWidth(pThis, *value);
        SystemTrayFrame_SetDouble_Width_Original(pThis, method, &width);
        return;
    }

    SystemTrayFrame_SetDouble_Width_Original(pThis, method, value);
}

void UpdateNativeSystemTrayFrameWidths() {
    UpdateNativeFrameWidths(g_nativeSystemTrayFrames);

    for (const auto& nativeFrame : g_nativeSystemTrayFrames) {
        if (auto element = nativeFrame.element.get()) {
            UpdateNativeTrayButtonHeights(element);
        }
    }
}

// The taskbar content is either a grid with the taskbar frame and the tray
// frame, or the taskbar frame itself, with the tray frame as an item of its
// repeater.
FrameworkElement FindTaskbarFrame(FrameworkElement content) {
    if (content && winrt::get_class_name(content) == L"Taskbar.TaskbarFrame") {
        return content;
    }

    return FindChildByName(content, L"TaskbarFrame");
}

// The item of the taskbar frame repeater which holds the tray on newer builds.
Controls::ContentControl FindSystemTrayItem(FrameworkElement taskbarFrame) {
    FrameworkElement repeater = taskbarFrame;
    if (!(repeater = FindChildByName(repeater, L"RootGrid")) ||
        !(repeater = FindChildByName(repeater, L"TaskbarFrameRepeater"))) {
        return nullptr;
    }

    Controls::ContentControl systemTrayItem = nullptr;
    EnumChildElements(repeater, [&systemTrayItem](FrameworkElement child) {
        if (winrt::get_class_name(child) !=
            L"Taskbar.TaskbarExtensionElement") {
            return false;
        }

        auto extensionElement = child.try_as<Controls::ContentControl>();
        if (!extensionElement) {
            return false;
        }

        auto content = extensionElement.Content().try_as<FrameworkElement>();
        if (!content ||
            winrt::get_class_name(content) != L"SystemTray.SystemTrayFrame") {
            return false;
        }

        systemTrayItem = extensionElement;
        return true;
    });

    return systemTrayItem;
}

FrameworkElement FindSystemTrayFrame(FrameworkElement content) {
    auto taskbarFrame = FindTaskbarFrame(content);
    if (taskbarFrame != content) {
        return FindChildByClassName(content, L"SystemTray.SystemTrayFrame");
    }

    auto systemTrayItem = FindSystemTrayItem(taskbarFrame);
    return systemTrayItem ? systemTrayItem.Content().as<FrameworkElement>()
                          : nullptr;
}

// The taskbar makes the transform of the tray's item relative to the taskbar
// frame whenever the item is prepared. That skips the root grid margin, drawing
// the tray away from where it's laid out, so the item's ParentForTransform is
// cleared after each layout pass and restored on unload.
struct SystemTrayItemTaskbarFrame {
    winrt::weak_ref<FrameworkElement> taskbarFrame;
    FrameworkElementLayoutUpdatedEventRevoker layoutUpdatedRevoker;
};

[[clang::no_destroy]] std::optional<std::list<SystemTrayItemTaskbarFrame>>
    g_systemTrayItemTaskbarFrames{std::in_place};

void ClearSystemTrayItemParentForTransform(FrameworkElement taskbarFrame) {
    auto systemTrayItem = FindSystemTrayItem(taskbarFrame);
    if (!systemTrayItem) {
        return;
    }

    auto visual =
        Hosting::ElementCompositionPreview::GetElementVisual(systemTrayItem);
    if (visual.ParentForTransform()) {
        visual.ParentForTransform(nullptr);
    }
}

void TrackSystemTrayItemParentForTransform(FrameworkElement taskbarFrame) {
    g_systemTrayItemTaskbarFrames->remove_if(
        [](const auto& entry) { return !entry.taskbarFrame.get(); });

    if (std::any_of(g_systemTrayItemTaskbarFrames->begin(),
                    g_systemTrayItemTaskbarFrames->end(),
                    [&taskbarFrame](const auto& entry) {
                        return entry.taskbarFrame.get() == taskbarFrame;
                    })) {
        return;
    }

    auto& entry = g_systemTrayItemTaskbarFrames->emplace_back();
    entry.taskbarFrame = winrt::make_weak(taskbarFrame);
    entry.layoutUpdatedRevoker = taskbarFrame.LayoutUpdated(
        winrt::auto_revoke_t{},
        [taskbarFrameWeak = entry.taskbarFrame](
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Windows::Foundation::IInspectable const& e) {
            auto taskbarFrame = taskbarFrameWeak.get();
            if (!taskbarFrame) {
                return;
            }

            try {
                ClearSystemTrayItemParentForTransform(taskbarFrame);
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }
        });

    ClearSystemTrayItemParentForTransform(taskbarFrame);
}

// Revokes the LayoutUpdated handlers, so it has to run on the taskbar thread.
void RestoreSystemTrayItemsParentForTransform() {
    for (const auto& entry : *g_systemTrayItemTaskbarFrames) {
        auto taskbarFrame = entry.taskbarFrame.get();
        if (!taskbarFrame) {
            continue;
        }

        try {
            if (auto systemTrayItem = FindSystemTrayItem(taskbarFrame)) {
                Hosting::ElementCompositionPreview::GetElementVisual(
                    systemTrayItem)
                    .ParentForTransform(
                        Hosting::ElementCompositionPreview::GetElementVisual(
                            taskbarFrame));
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    g_systemTrayItemTaskbarFrames.reset();
}

bool IsSecondaryTaskbar(XamlRoot xamlRoot) {
    FrameworkElement systemIconsPresenter = nullptr;

    FrameworkElement child = xamlRoot.Content().try_as<FrameworkElement>();
    if (child && (child = FindSystemTrayFrame(child)) &&
        (child = FindChildByName(child, L"SystemTrayFrameGrid")) &&
        (child = FindChildByName(child, L"ControlCenterButton")) &&
        (child =
             FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter"))) {
        systemIconsPresenter = child;
    }

    if (!systemIconsPresenter) {
        return false;
    }

    // Secondary taskbars have no system icons. The presenter is either left
    // without any children, or has an empty panel.
    if (Media::VisualTreeHelper::GetChildrenCount(systemIconsPresenter) == 0) {
        return true;
    }

    auto systemIconsPanel =
        EnumChildElements(systemIconsPresenter, [](FrameworkElement child) {
            return !!child.try_as<Controls::Panel>();
        });
    return systemIconsPanel &&
           Media::VisualTreeHelper::GetChildrenCount(systemIconsPanel) == 0;
}

bool ApplyStyle(XamlRoot xamlRoot) {
    FrameworkElement contentGrid =
        xamlRoot.Content().try_as<FrameworkElement>();

    auto taskbarFrame = FindTaskbarFrame(contentGrid);
    if (!taskbarFrame) {
        return false;
    }

    bool taskbarFrameIsContent = taskbarFrame == contentGrid;
    if (!taskbarFrameIsContent) {
        contentGrid = contentGrid.as<Controls::Grid>();
    }

    auto border =
        Media::VisualTreeHelper::GetParent(contentGrid).as<FrameworkElement>();

    double angle = g_unloading ? 0 : 90;
    Media::RotateTransform transform;
    transform.Angle(angle);
    contentGrid.RenderTransform(transform);

    float origin = g_unloading ? 0 : 0.5;
    contentGrid.RenderTransformOrigin({origin, origin});

    // The taskbar host sets the frame width to the taskbar window width
    // whenever the window width changes, which might not be followed by
    // TaskbarController_UpdateFrameHeight_Hook.
    if (!g_unloading && !std::isnan(taskbarFrame.Width())) {
        taskbarFrame.Width(std::numeric_limits<double>::quiet_NaN());
    }

    // A whole number of pixels. Otherwise, the layout rounding of the edge
    // margins and of the background stroke margin might not cancel out,
    // leaving a gap between the stroke and the edge.
    double scale = xamlRoot.RasterizationScale();
    double edgeOffset = std::ceil(scale) / scale;

    double borderHeight = border.Height();
    Thickness margin{};
    if (!g_unloading && borderHeight > 0) {
        taskbarFrame.Height(borderHeight);

        double marginValue = borderHeight - g_settings.taskbarWidth;
        if (marginValue > 0) {
            margin.Top = marginValue;
        }

        // Fix the edge of the taskbar being non-clickable by moving the edge
        // pixels out of the screen.
        margin.Left -= edgeOffset;
        margin.Top -= edgeOffset;
        margin.Right -= edgeOffset;
        margin.Bottom -= edgeOffset;
    }

    if (auto rootGrid = FindChildByName(taskbarFrame, L"RootGrid")) {
        rootGrid.Margin(margin);
    }

    if (taskbarFrameIsContent && !g_unloading) {
        TrackSystemTrayItemParentForTransform(taskbarFrame);
    }

    if (auto systemTrayFrame = FindSystemTrayFrame(contentGrid)) {
        // It's usually Stretch already, but it might be Bottom in some tablet
        // or touch-optimized mode.
        systemTrayFrame.VerticalAlignment(VerticalAlignment::Stretch);

        // A tray frame inside the taskbar frame gets the root grid margin.
        if (!taskbarFrameIsContent) {
            if (auto systemTrayFrameGrid =
                    FindChildByName(systemTrayFrame, L"SystemTrayFrameGrid")) {
                systemTrayFrameGrid.Margin(margin);
            }
        }
    }

    bool isSecondaryTaskbar = IsSecondaryTaskbar(xamlRoot);
    TaskbarLocation taskbarLocation = isSecondaryTaskbar
                                          ? GetTaskbarLocationSecondary()
                                          : g_settings.taskbarLocation;

    FrameworkElement child = taskbarFrame;
    if ((child = FindChildByName(child, L"RootGrid")) &&
        (child = FindChildByName(child, L"BackgroundControl")) &&
        (child =
             FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid")) &&
        (child = FindChildByName(child, L"BackgroundStroke"))) {
        if (g_unloading) {
            child.VerticalAlignment(VerticalAlignment::Top);
            child.Margin(Thickness{});
        } else {
            switch (taskbarLocation) {
                case TaskbarLocation::left:
                    child.VerticalAlignment(VerticalAlignment::Top);
                    // Account for the extra margin above.
                    child.Margin(Thickness{0, edgeOffset, 0, 0});
                    break;

                case TaskbarLocation::right:
                    child.VerticalAlignment(VerticalAlignment::Bottom);
                    // Account for the extra margin above.
                    child.Margin(Thickness{0, 0, 0, edgeOffset});
                    break;

                case TaskbarLocation::top:
                case TaskbarLocation::bottom:
                    break;
            }
        }
    }

    try {
        UpdateNotifyIconsIfNeeded(xamlRoot);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }

    return true;
}

void RemoveExpiredQueuedApplyStyles() {
    g_applyStyleQueued.erase(
        std::remove_if(
            g_applyStyleQueued.begin(), g_applyStyleQueued.end(),
            [](const auto& xamlRootRef) { return !xamlRootRef.get(); }),
        g_applyStyleQueued.end());
}

void RemoveQueuedApplyStyle(XamlRoot xamlRoot) {
    g_applyStyleQueued.erase(
        std::remove_if(g_applyStyleQueued.begin(), g_applyStyleQueued.end(),
                       [&xamlRoot](const auto& queuedXamlRootRef) {
                           auto queuedXamlRoot = queuedXamlRootRef.get();
                           return !queuedXamlRoot || queuedXamlRoot == xamlRoot;
                       }),
        g_applyStyleQueued.end());
}

// Counts the live copies of a queued callback, so the count drops to zero once
// the dispatcher has run or dropped it.
struct QueuedApplyStyleGuard {
    QueuedApplyStyleGuard() { g_queuedApplyStyleCount++; }
    QueuedApplyStyleGuard(const QueuedApplyStyleGuard&) {
        g_queuedApplyStyleCount++;
    }
    ~QueuedApplyStyleGuard() { g_queuedApplyStyleCount--; }
};

// Applies the style asynchronously, outside the measure pass that triggered it.
// Mutating layout properties from within MeasureOverride can cause an
// AG_E_LAYOUT_CYCLE fail-fast on some Taskbar.View.dll builds. At most one
// apply is queued per XamlRoot (taskbar) at a time, otherwise every measure
// pass of the taskbar and system tray frames would queue a redundant one.
void QueueApplyStyle(FrameworkElement element) {
    auto xamlRoot = element.XamlRoot();
    if (!xamlRoot) {
        return;
    }

    RemoveExpiredQueuedApplyStyles();

    if (std::find_if(g_applyStyleQueued.begin(), g_applyStyleQueued.end(),
                     [&xamlRoot](const auto& queuedXamlRootRef) {
                         auto queuedXamlRoot = queuedXamlRootRef.get();
                         return queuedXamlRoot && queuedXamlRoot == xamlRoot;
                     }) != g_applyStyleQueued.end()) {
        return;
    }

    auto xamlRootWeak = winrt::make_weak(xamlRoot);
    g_applyStyleQueued.push_back(xamlRootWeak);

    try {
        auto asyncOperation = element.Dispatcher().TryRunAsync(
            winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
            [xamlRootWeak, guard = QueuedApplyStyleGuard{}]() {
                auto xamlRoot = xamlRootWeak.get();
                if (!xamlRoot) {
                    RemoveExpiredQueuedApplyStyles();
                    return;
                }

                RemoveQueuedApplyStyle(xamlRoot);

                try {
                    ApplyStyleIfNeeded(xamlRoot);
                } catch (...) {
                    HRESULT hr = winrt::to_hresult();
                    Wh_Log(L"Error %08X", hr);
                }
            });

        if (asyncOperation.Status() ==
                winrt::Windows::Foundation::AsyncStatus::Completed &&
            !asyncOperation.GetResults()) {
            if (auto queuedXamlRoot = xamlRootWeak.get()) {
                RemoveQueuedApplyStyle(queuedXamlRoot);
            } else {
                RemoveExpiredQueuedApplyStyles();
            }
        }
    } catch (...) {
        RemoveQueuedApplyStyle(xamlRoot);
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }
}

using TaskbarFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original;
int WINAPI TaskbarFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    g_hookCallCounter++;

    Wh_Log(L">");

    FrameworkElement taskbarFrame = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(taskbarFrame));
    if (taskbarFrame) {
        QueueApplyStyle(taskbarFrame);
    }

    int ret = TaskbarFrame_MeasureOverride_Original(pThis, size, resultSize);

    g_pendingMeasureOverride = false;

    g_hookCallCounter--;

    return ret;
}

using SystemTrayFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
SystemTrayFrame_MeasureOverride_t SystemTrayFrame_MeasureOverride_Original;
int WINAPI SystemTrayFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    g_hookCallCounter++;

    Wh_Log(L">");

    FrameworkElement systemTrayFrame = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(systemTrayFrame));
    if (systemTrayFrame) {
        QueueApplyStyle(systemTrayFrame);
    }

    int ret = SystemTrayFrame_MeasureOverride_Original(pThis, size, resultSize);

    g_hookCallCounter--;

    return ret;
}

using AugmentedEntryPointButton_UpdateButtonPadding_t =
    void(WINAPI*)(void* pThis);
AugmentedEntryPointButton_UpdateButtonPadding_t
    AugmentedEntryPointButton_UpdateButtonPadding_Original;
void WINAPI AugmentedEntryPointButton_UpdateButtonPadding_Hook(void* pThis) {
    Wh_Log(L">");

    g_inAugmentedEntryPointButton_UpdateButtonPadding = true;

    AugmentedEntryPointButton_UpdateButtonPadding_Original(pThis);

    g_inAugmentedEntryPointButton_UpdateButtonPadding = false;
}

void ApplyAugmentedEntryPointButtonStyle(void* pThis) {
    FrameworkElement button = nullptr;
    (*(IUnknown**)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(button));
    if (!button) {
        return;
    }

    FrameworkElement augmentedEntryPointContentGrid =
        FindChildByName(button, L"AugmentedEntryPointContentGrid");
    if (!augmentedEntryPointContentGrid) {
        return;
    }

    EnumChildElements(augmentedEntryPointContentGrid, [](FrameworkElement
                                                             child) {
        if (winrt::get_class_name(child) != L"Windows.UI.Xaml.Controls.Grid") {
            return false;
        }

        FrameworkElement panelGrid =
            FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid");
        if (!panelGrid) {
            return false;
        }

        FrameworkElement panel = FindChildByClassName(
            panelGrid, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel");
        if (!panel) {
            return false;
        }

        Wh_Log(L"Processing %f x %f widget", panelGrid.Width(),
               panelGrid.Height());

        bool widePanel = panelGrid.Width() > panelGrid.Height();
        if (!widePanel) {
            double angle = g_unloading ? 0 : -90;

            Wh_Log(L"Setting angle=%f for child", angle);

            Media::RotateTransform transform;
            transform.Angle(angle);
            child.RenderTransform(transform);

            float origin = g_unloading ? 0 : 0.5;
            child.RenderTransformOrigin({origin, origin});

            return false;
        }

        FrameworkElement tickerGrid = panel;
        if ((tickerGrid = FindChildByClassName(
                 tickerGrid, L"Windows.UI.Xaml.Controls.Border")) &&
            (tickerGrid = FindChildByClassName(
                 tickerGrid, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (tickerGrid = FindChildByClassName(
                 tickerGrid, L"Windows.UI.Xaml.Controls.Grid"))) {
            // OK.
        } else {
            return false;
        }

        FrameworkElement badgeSmall = tickerGrid;
        if ((badgeSmall = FindChildByName(badgeSmall, L"SmallTicker1")) &&
            (badgeSmall = FindChildByClassName(
                 badgeSmall, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (badgeSmall =
                 FindChildByName(badgeSmall, L"BadgeAnchorSmallTicker"))) {
            double angle = g_unloading ? 0 : -90;

            Wh_Log(L"Setting angle=%f for small badge", angle);

            Media::RotateTransform transform;
            transform.Angle(angle);
            badgeSmall.RenderTransform(transform);

            float origin = g_unloading ? 0 : 0.5;
            badgeSmall.RenderTransformOrigin({origin, origin});
        }

        FrameworkElement badgeLarge = tickerGrid;
        if ((badgeLarge = FindChildByName(badgeLarge, L"LargeTicker1")) &&
            (badgeLarge = FindChildByClassName(
                 badgeLarge, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (badgeLarge =
                 FindChildByName(badgeLarge, L"BadgeAnchorLargeTicker"))) {
            double angle = g_unloading ? 0 : -90;

            Wh_Log(L"Setting angle=%f for small badge", angle);

            Media::RotateTransform transform;
            transform.Angle(angle);
            badgeLarge.RenderTransform(transform);

            float origin = g_unloading ? 0 : 0.5;
            badgeLarge.RenderTransformOrigin({origin, origin});
        }

        return false;
    });
}

using RepeatButton_Width_t = void(WINAPI*)(void* pThis, double width);
RepeatButton_Width_t RepeatButton_Width_Original;
void WINAPI RepeatButton_Width_Hook(void* pThis, double width) {
    Wh_Log(L">");

    RepeatButton_Width_Original(pThis, width);

    if (g_inAugmentedEntryPointButton_UpdateButtonPadding) {
        ApplyAugmentedEntryPointButtonStyle(pThis);
    }
}

// The width setter in builds with newer C++/WinRT versions.
FrameworkElement_SetDouble_t RepeatButton_SetDouble_Original;
void WINAPI RepeatButton_SetDouble_Hook(void* pThis,
                                        void* method,
                                        double* value) {
    RepeatButton_SetDouble_Original(pThis, method, value);

    if (g_inAugmentedEntryPointButton_UpdateButtonPadding &&
        GetVcallThunkVtableOffset(method) == kFrameworkElementPutWidthOffset) {
        Wh_Log(L">");
        ApplyAugmentedEntryPointButtonStyle(pThis);
    }
}

void ApplyNotifyIconViewStyle(FrameworkElement notifyIconViewElement) {
    FrameworkElement child = notifyIconViewElement;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByName(child, L"ContentGrid")) &&
        (child = FindChildByClassName(child, L"SystemTray.ImageIconContent")) &&
        (child = FindChildByName(child, L"ContainerGrid")) &&
        (child =
             FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Image"))) {
        double angle = g_unloading ? 0 : -90;
        Media::RotateTransform transform;
        transform.Angle(angle);
        child.RenderTransform(transform);

        float origin = g_unloading ? 0 : 0.5;
        child.RenderTransformOrigin({origin, origin});
    }
}

enum class SystemTrayIconType {
    DateTime,
    Battery,
    Other,
};

void ApplySystemTrayIconContentStyle(FrameworkElement iconContent,
                                     SystemTrayIconType iconType) {
    double angle = g_unloading ? 0 : -90;
    Media::RotateTransform transform;
    transform.Angle(angle);
    iconContent.RenderTransform(transform);

    float origin = g_unloading ? 0 : 0.5;
    iconContent.RenderTransformOrigin({origin, origin});

    int clockContainerHeight = g_settings.clockContainerHeight;
    if (clockContainerHeight <= 0) {
        clockContainerHeight = kDefaultClockContainerHeight;
    }

    if (g_unloading) {
        iconContent.as<DependencyObject>().ClearValue(
            FrameworkElement::MaxHeightProperty());
    } else {
        iconContent.MaxHeight(iconType == SystemTrayIconType::DateTime
                                  ? clockContainerHeight
                                  : iconContent.ActualWidth());
    }

    if (iconType == SystemTrayIconType::DateTime) {
        if (g_unloading) {
            iconContent.as<DependencyObject>().ClearValue(
                FrameworkElement::WidthProperty());
            iconContent.as<DependencyObject>().ClearValue(
                FrameworkElement::HeightProperty());
            iconContent.as<DependencyObject>().ClearValue(
                FrameworkElement::MarginProperty());
        } else {
            double width = g_settings.taskbarWidth - 4;
            double height = clockContainerHeight;
            iconContent.Width(width);
            iconContent.Height(height);
            double marginValue = (width - height) / 2;

            iconContent.Margin(Thickness{-marginValue, marginValue,
                                         -marginValue, marginValue});
        }

        FrameworkElement stackPanel = nullptr;

        FrameworkElement child = iconContent;
        if ((child = FindChildByName(child, L"ContainerGrid")) &&
            (child = FindChildByClassName(
                 child, L"Windows.UI.Xaml.Controls.StackPanel"))) {
            stackPanel = child;
        }

        Controls::TextBlock dateInnerTextBlock =
            stackPanel ? FindChildByName(stackPanel, L"DateInnerTextBlock")
                             .try_as<Controls::TextBlock>()
                       : nullptr;
        Controls::TextBlock timeInnerTextBlock =
            stackPanel ? FindChildByName(stackPanel, L"TimeInnerTextBlock")
                             .try_as<Controls::TextBlock>()
                       : nullptr;

        if (dateInnerTextBlock) {
            dateInnerTextBlock.TextAlignment(
                g_unloading ? TextAlignment::End : TextAlignment::Center);
        }

        if (timeInnerTextBlock) {
            timeInnerTextBlock.TextAlignment(
                g_unloading ? TextAlignment::End : TextAlignment::Center);
        }
    } else if (iconType == SystemTrayIconType::Battery) {
        auto iconContentContainerGrid =
            FindChildByName(iconContent, L"ContainerGrid");
        if (!iconContentContainerGrid) {
            return;
        }

        auto iconContentStackPanel =
            FindChildByClassName(iconContentContainerGrid,
                                 L"Windows.UI.Xaml.Controls.StackPanel")
                .try_as<Controls::StackPanel>();
        if (!iconContentStackPanel) {
            return;
        }

        auto iconContentGrid =
            FindChildByClassName(iconContentStackPanel,
                                 L"Windows.UI.Xaml.Controls.Grid")
                .try_as<Controls::Grid>();
        if (!iconContentGrid) {
            return;
        }

        auto batteryTextBlock =
            FindChildByName(iconContentStackPanel, L"BatteryTextBlock")
                .try_as<Controls::TextBlock>();
        if (!batteryTextBlock ||
            batteryTextBlock.Visibility() != Visibility::Visible) {
            return;
        }

        if (g_unloading) {
            iconContent.as<DependencyObject>().ClearValue(
                FrameworkElement::WidthProperty());
        } else {
            iconContent.Width(42);
        }

        iconContentStackPanel.Orientation(
            g_unloading ? Controls::Orientation::Horizontal
                        : Controls::Orientation::Vertical);

        if (g_unloading) {
            iconContentStackPanel.as<DependencyObject>().ClearValue(
                FrameworkElement::VerticalAlignmentProperty());
        } else {
            iconContentStackPanel.VerticalAlignment(VerticalAlignment::Center);
        }

        iconContentStackPanel.HorizontalAlignment(
            g_unloading ? HorizontalAlignment::Left
                        : HorizontalAlignment::Center);

        if (g_unloading) {
            iconContentGrid.as<DependencyObject>().ClearValue(
                FrameworkElement::HorizontalAlignmentProperty());
        } else {
            iconContentGrid.HorizontalAlignment(HorizontalAlignment::Center);
        }

        if (g_unloading) {
            iconContentGrid.as<DependencyObject>().ClearValue(
                FrameworkElement::HorizontalAlignmentProperty());
        } else {
            iconContentGrid.HorizontalAlignment(HorizontalAlignment::Center);
        }

        Thickness margin = batteryTextBlock.Margin();
        margin.Left = g_unloading ? 3 : 0;
        batteryTextBlock.Margin(margin);
    }
}

void ApplySystemTrayIconStyle(FrameworkElement systemTrayIconElement) {
    auto containerGrid =
        FindChildByName(systemTrayIconElement, L"ContainerGrid");
    if (!containerGrid) {
        return;
    }

    auto contentGrid = FindChildByName(containerGrid, L"ContentGrid");
    if (!contentGrid) {
        auto contentPresenter =
            FindChildByName(containerGrid, L"ContentPresenter");
        if (!contentPresenter) {
            return;
        }

        contentGrid = FindChildByName(contentPresenter, L"ContentGrid");
        if (!contentGrid) {
            return;
        }
    }

    static const struct {
        PCWSTR className;
        SystemTrayIconType iconType;
    } iconContentTypes[] = {
        {L"SystemTray.TextIconContent", SystemTrayIconType::Other},
        {L"SystemTray.BatteryIconContent", SystemTrayIconType::Battery},
        {L"SystemTray.DateTimeIconContent", SystemTrayIconType::DateTime},
        // Language bar main icon.
        {L"SystemTray.LanguageTextIconContent", SystemTrayIconType::Other},
        {L"SystemTray.LanguageImageIconContent", SystemTrayIconType::Other},
        // Language bar supplementary icon.
        {L"SystemTray.ImageIconContent", SystemTrayIconType::Other},
    };

    FrameworkElement iconContent = nullptr;
    SystemTrayIconType iconType = SystemTrayIconType::Other;
    for (const auto& [className, type] : iconContentTypes) {
        iconContent = FindChildByClassName(contentGrid, className);
        if (iconContent) {
            iconType = type;
            break;
        }
    }

    if (!iconContent) {
        return;
    }

    ApplySystemTrayIconContentStyle(iconContent, iconType);
}

void ApplySystemTrayChevronIconViewStyle(
    FrameworkElement systemTrayChevronIconViewElement) {
    FrameworkElement baseTextBlock = nullptr;

    FrameworkElement child = systemTrayChevronIconViewElement;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByName(child, L"ContentGrid")) &&
        (child = FindChildByClassName(child, L"SystemTray.TextIconContent")) &&
        (child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"Base"))) {
        baseTextBlock = child;
    }

    if (!baseTextBlock) {
        return;
    }

    bool shouldRotate =
        !g_unloading && g_settings.taskbarLocation == TaskbarLocation::right;

    double angle = shouldRotate ? 180 : 0;
    Media::RotateTransform transform;
    transform.Angle(angle);
    baseTextBlock.RenderTransform(transform);

    float origin = shouldRotate ? 0.5 : 0;
    baseTextBlock.RenderTransformOrigin({origin, origin});
}

using IconView_IconView_t = void*(WINAPI*)(PVOID pThis);
IconView_IconView_t IconView_IconView_Original;
void* WINAPI IconView_IconView_Hook(PVOID pThis) {
    Wh_Log(L">");

    void* ret = IconView_IconView_Original(pThis);

    FrameworkElement iconView = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(iconView));
    if (!iconView || g_unloading) {
        return ret;
    }

    g_notifyIconAutoRevokerList->emplace_back();
    auto autoRevokerIt = g_notifyIconAutoRevokerList->end();
    --autoRevokerIt;

    *autoRevokerIt = iconView.Loaded(
        winrt::auto_revoke_t{},
        [autoRevokerIt](winrt::Windows::Foundation::IInspectable const& sender,
                        RoutedEventArgs const& e) {
            Wh_Log(L">");

            g_notifyIconAutoRevokerList->erase(autoRevokerIt);

            auto iconView = sender.try_as<FrameworkElement>();
            if (!iconView) {
                return;
            }

            auto className = winrt::get_class_name(iconView);
            Wh_Log(L"className: %s", className.c_str());

            if (className == L"SystemTray.NotifyIconView") {
                if (!IsChildOfElementByClassName(
                        iconView, L"SystemTray.NotificationAreaOverflow")) {
                    ApplyNotifyIconViewStyle(iconView);
                }
            } else if (className == L"SystemTray.IconView") {
                if (iconView.Name() == L"SystemTrayIcon" &&
                    (IsChildOfElementByName(iconView, L"MainStack") ||
                     IsChildOfElementByName(iconView, L"NonActivatableStack") ||
                     IsChildOfElementByName(iconView, L"SecondaryClockStack") ||
                     IsChildOfElementByName(iconView, L"ControlCenterButton") ||
                     IsChildOfElementByName(iconView,
                                            L"NotificationCenterButton"))) {
                    ApplySystemTrayIconStyle(iconView);
                }
            } else if (className == L"SystemTray.ChevronIconView") {
                if (IsChildOfElementByName(iconView, L"NotifyIconStack")) {
                    ApplySystemTrayChevronIconViewStyle(iconView);
                }
            }
        });

    return ret;
}

using DateTimeIconContent_OnApplyTemplate_t = void(WINAPI*)(void* pThis);
DateTimeIconContent_OnApplyTemplate_t
    DateTimeIconContent_OnApplyTemplate_Original;
void WINAPI DateTimeIconContent_OnApplyTemplate_Hook(void* pThis) {
    Wh_Log(L">");

    DateTimeIconContent_OnApplyTemplate_Original(pThis);

    FrameworkElement dateTimeIconContent = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(dateTimeIconContent));
    if (!dateTimeIconContent) {
        return;
    }

    try {
        ApplySystemTrayIconContentStyle(dateTimeIconContent,
                                        SystemTrayIconType::DateTime);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }
}

bool ApplyStyleIfNeeded(XamlRoot xamlRoot) {
    FrameworkElement contentGrid =
        xamlRoot.Content().try_as<FrameworkElement>();

    auto taskbarFrame = FindTaskbarFrame(contentGrid);
    if (!taskbarFrame) {
        return true;
    }

    FrameworkElement rootGrid = FindChildByName(taskbarFrame, L"RootGrid");
    if (!rootGrid) {
        return true;
    }

    if (rootGrid.ActualHeight() == g_settings.taskbarWidth &&
        std::isnan(taskbarFrame.Width())) {
        return true;
    }

    return ApplyStyle(xamlRoot);
}

bool UpdateNotifyIcons(XamlRoot xamlRoot) {
    FrameworkElement rootGrid = xamlRoot.Content().try_as<FrameworkElement>();

    FrameworkElement systemTrayFrameGrid = nullptr;

    FrameworkElement child = rootGrid;
    if (child && (child = FindSystemTrayFrame(child)) &&
        (child = FindChildByName(child, L"SystemTrayFrameGrid"))) {
        systemTrayFrameGrid = child;
    }

    if (!systemTrayFrameGrid) {
        return false;
    }

    // Copy margin from TaskbarFrame root. It's done in ApplyStyle as well, but
    // SystemTrayFrameGrid might not exist yet at that point. A tray frame
    // inside the taskbar frame gets the root grid margin.
    auto taskbarFrame = FindTaskbarFrame(rootGrid);
    if (taskbarFrame && taskbarFrame != rootGrid) {
        if (auto taskbarRootGrid = FindChildByName(taskbarFrame, L"RootGrid")) {
            systemTrayFrameGrid.Margin(taskbarRootGrid.Margin());
        }
    }

    FrameworkElement notificationAreaIcons =
        FindChildByName(systemTrayFrameGrid, L"NotificationAreaIcons");
    if (notificationAreaIcons) {
        FrameworkElement stackPanel = nullptr;

        FrameworkElement child = notificationAreaIcons;
        if ((child = FindChildByClassName(
                 child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
            (child = FindChildByClassName(
                 child, L"Windows.UI.Xaml.Controls.StackPanel"))) {
            stackPanel = child;
        }

        if (stackPanel) {
            EnumChildElements(stackPanel, [](FrameworkElement child) {
                auto childClassName = winrt::get_class_name(child);
                if (childClassName !=
                    L"Windows.UI.Xaml.Controls.ContentPresenter") {
                    Wh_Log(L"Unsupported class name %s of child",
                           childClassName.c_str());
                    return false;
                }

                FrameworkElement notifyIconViewElement =
                    FindChildByName(child, L"NotifyItemIcon");
                if (!notifyIconViewElement) {
                    Wh_Log(L"Failed to get notifyIconViewElement of child");
                    return false;
                }

                ApplyNotifyIconViewStyle(notifyIconViewElement);
                return false;
            });
        }
    }

    for (PCWSTR containerName :
         {L"NotifyIconStack", L"MainStack", L"NonActivatableStack",
          L"SecondaryClockStack", L"ControlCenterButton",
          L"NotificationCenterButton"}) {
        FrameworkElement container =
            FindChildByName(systemTrayFrameGrid, containerName);
        if (!container) {
            continue;
        }

        FrameworkElement stackPanel = nullptr;

        if (wcscmp(containerName, L"ControlCenterButton") == 0 ||
            wcscmp(containerName, L"NotificationCenterButton") == 0) {
            FrameworkElement child = container;
            if ((child = FindChildByClassName(
                     child, L"Windows.UI.Xaml.Controls.Grid")) &&
                (child = FindChildByName(child, L"ContentPresenter")) &&
                (child = FindChildByClassName(
                     child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
                (child = FindChildByClassName(
                     child, L"Windows.UI.Xaml.Controls.StackPanel"))) {
                stackPanel = child;
            }
        } else {
            FrameworkElement child = container;
            if ((child = FindChildByName(child, L"Content")) &&
                (child = FindChildByName(child, L"IconStack")) &&
                (child = FindChildByClassName(
                     child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
                (child = FindChildByClassName(
                     child, L"Windows.UI.Xaml.Controls.StackPanel"))) {
                stackPanel = child;
            }
        }

        if (!stackPanel) {
            continue;
        }

        EnumChildElements(stackPanel, [containerName](FrameworkElement child) {
            auto childClassName = winrt::get_class_name(child);
            if (childClassName !=
                L"Windows.UI.Xaml.Controls.ContentPresenter") {
                Wh_Log(L"Unsupported class name %s of child",
                       childClassName.c_str());
                return false;
            }

            if (wcscmp(containerName, L"NotifyIconStack") == 0) {
                FrameworkElement systemTrayChevronIconViewElement =
                    FindChildByClassName(child, L"SystemTray.ChevronIconView");
                if (!systemTrayChevronIconViewElement) {
                    Wh_Log(
                        L"Failed to get SystemTray.ChevronIconView of child");
                    return false;
                }

                ApplySystemTrayChevronIconViewStyle(
                    systemTrayChevronIconViewElement);
            } else {
                FrameworkElement systemTrayIconElement =
                    FindChildByName(child, L"SystemTrayIcon");
                if (!systemTrayIconElement) {
                    Wh_Log(L"Failed to get SystemTrayIcon of child");
                    return false;
                }

                ApplySystemTrayIconStyle(systemTrayIconElement);
            }

            return false;
        });
    }

    return true;
}

bool UpdateNotifyIconsIfNeeded(XamlRoot xamlRoot) {
    bool notifyIconsUpdated =
        std::find_if(g_notifyIconsUpdated.begin(), g_notifyIconsUpdated.end(),
                     [&xamlRoot](auto x) {
                         auto element = x.get();
                         return element && element == xamlRoot;
                     }) != g_notifyIconsUpdated.end();

    if (!g_unloading) {
        if (notifyIconsUpdated) {
            return true;
        }

        if (!UpdateNotifyIcons(xamlRoot)) {
            return false;
        }

        g_notifyIconsUpdated.push_back(winrt::make_weak(xamlRoot));
        return true;
    } else {
        if (!notifyIconsUpdated) {
            return true;
        }

        if (!UpdateNotifyIcons(xamlRoot)) {
            return false;
        }

        g_notifyIconsUpdated.erase(
            std::remove_if(g_notifyIconsUpdated.begin(),
                           g_notifyIconsUpdated.end(),
                           [&xamlRoot](auto x) {
                               auto element = x.get();
                               return element && element == xamlRoot;
                           }),
            g_notifyIconsUpdated.end());
        return true;
    }
}

void UpdateTaskListButton(FrameworkElement taskListButtonElement) {
    auto iconPanelElement =
        FindChildByName(taskListButtonElement, L"IconPanel");
    if (!iconPanelElement) {
        return;
    }

    auto iconElement = FindChildByName(iconPanelElement, L"Icon");
    if (!iconElement) {
        return;
    }

    // For some reason, translation is being set to a NaN.
    iconElement.Translation(
        winrt::Windows::Foundation::Numerics::float3::zero());

    double angle = g_unloading ? 0 : -90;
    Media::RotateTransform transform;
    transform.Angle(angle);
    iconElement.RenderTransform(transform);

    float origin = g_unloading ? 0 : 0.5;
    iconElement.RenderTransformOrigin({origin, origin});

    auto labelControlElement =
        FindChildByName(iconPanelElement, L"LabelControl");
    if (labelControlElement) {
        double angle = g_unloading ? 0 : -90;
        Media::RotateTransform transform;
        transform.Angle(angle);
        labelControlElement.RenderTransform(transform);

        float origin = g_unloading ? 0 : 0.5;
        labelControlElement.RenderTransformOrigin({origin, origin});

        Controls::Grid::SetColumn(labelControlElement, g_unloading ? 1 : 0);

        double iconWidth = iconElement.ActualWidth();

        // TaskListLabeledButtonPanel arranges the label to the right of the
        // icon column regardless of Grid.Column, so shift it back by the icon
        // column width. A plain Grid arranges it in the icon column cell, where
        // symmetric margins keep it centered.
        double labelShift = 0;
        if (winrt::get_class_name(iconPanelElement) ==
            L"Taskbar.TaskListLabeledButtonPanel") {
            labelShift = iconWidth + 16;
        }

        Thickness margin{};
        if (!g_unloading) {
            margin.Left = -labelShift - g_settings.taskbarWidth / 2.0;
            margin.Top = 0;
            margin.Right = -g_settings.taskbarWidth / 2.0;
            margin.Bottom = iconWidth + 20;
        }
        labelControlElement.Margin(margin);

        auto width = g_settings.taskbarWidth - iconElement.ActualWidth() - 20;

        labelControlElement.MinWidth(g_unloading ? 0 : width);
        labelControlElement.MaxWidth(g_unloading ? 136 : width);
    }

    Thickness margin{};
    if (!g_unloading && labelControlElement) {
        margin.Top = g_settings.taskbarWidth - iconElement.ActualWidth() - 24;
    }
    iconElement.Margin(margin);

    for (PCWSTR badgeElementName : {
             // Badge for non-UWP apps.
             L"OverlayIcon",
             // Badge for UWP apps.
             L"BadgeControl",
         }) {
        auto badgeElement = FindChildByName(iconPanelElement, badgeElementName);
        if (badgeElement) {
            // The badge is rotated back around its center, and its center is
            // moved to the top-right corner of the icon, which is the top-left
            // corner before the taskbar rotation. Until the badge is laid out,
            // it's only rotated.
            Media::CompositeTransform transform;
            if (!g_unloading) {
                transform.Rotation(-90);

                double badgeWidth = badgeElement.ActualWidth();
                double badgeHeight = badgeElement.ActualHeight();
                if (badgeWidth > 0 && badgeHeight > 0) {
                    auto badgeOffset = badgeElement.ActualOffset();
                    auto iconOffset = iconElement.ActualOffset();
                    transform.TranslateX(iconOffset.x -
                                         (badgeOffset.x + badgeWidth / 2));
                    transform.TranslateY(iconOffset.y -
                                         (badgeOffset.y + badgeHeight / 2));
                }
            }

            badgeElement.RenderTransform(transform);

            float origin = g_unloading ? 0 : 0.5;
            badgeElement.RenderTransformOrigin({origin, origin});

            badgeElement.Margin(margin);
        }
    }

    // Fix rotation for number overlays (from the Taskbar Numberer mod).
    if (auto numberOverlay =
            FindChildByName(iconPanelElement, L"WindhawkNumberOverlay")) {
        double angle = g_unloading ? 0 : -90;
        Media::RotateTransform transform;
        transform.Angle(angle);
        numberOverlay.RenderTransform(transform);

        float origin = g_unloading ? 0 : 0.5;
        numberOverlay.RenderTransformOrigin({origin, origin});
    }

    bool indicatorsOnTop = false;
    if (!g_unloading) {
        auto taskbarFrameRepeaterElement =
            Media::VisualTreeHelper::GetParent(taskListButtonElement)
                .as<FrameworkElement>();

        bool isSecondaryTaskbar = false;
        if (!taskbarFrameRepeaterElement ||
            taskbarFrameRepeaterElement.Name() != L"TaskbarFrameRepeater") {
            // TODO: Can also be "OverflowFlyoutListRepeater".
        } else {
            isSecondaryTaskbar =
                IsSecondaryTaskbar(taskListButtonElement.XamlRoot());
        }

        TaskbarLocation taskbarLocation = isSecondaryTaskbar
                                              ? GetTaskbarLocationSecondary()
                                              : g_settings.taskbarLocation;
        if (taskbarLocation == TaskbarLocation::right) {
            indicatorsOnTop = true;
        }
    }

    PCWSTR indicatorClassNames[] = {
        L"RunningIndicator",
        L"ProgressIndicator",
    };
    for (auto indicatorClassName : indicatorClassNames) {
        auto indicatorElement =
            FindChildByName(iconPanelElement, indicatorClassName);
        if (!indicatorElement) {
            continue;
        }

        indicatorElement.VerticalAlignment(indicatorsOnTop
                                               ? VerticalAlignment::Top
                                               : VerticalAlignment::Bottom);
    }
}

using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original;
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    Wh_Log(L">");

    if (g_hasNativeVerticalTaskbar) {
        FrameworkElement element = nullptr;
        if (!g_unloading) {
            try {
                element = GetTaskListButtonElement(pThis);
                if (element && IsVerticalTaskbarFrameButton(element)) {
                    ApplyNativeTaskListButtonFrameSize(pThis, element);
                } else {
                    element = nullptr;
                }
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }
        }

        TaskListButton_UpdateVisualStates_Original(pThis);

        // Buttons set the maximum width of their label when they update their
        // visual states.
        if (element) {
            try {
                UpdateNativeTaskListButtonLabelMaxWidth(element);
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }
        }
        return;
    }

    TaskListButton_UpdateVisualStates_Original(pThis);

    void* taskListButtonIUnknownPtr = (void**)pThis + 3;
    winrt::Windows::Foundation::IUnknown taskListButtonIUnknown;
    winrt::copy_from_abi(taskListButtonIUnknown, taskListButtonIUnknownPtr);

    auto taskListButtonElement = taskListButtonIUnknown.as<FrameworkElement>();

    try {
        UpdateTaskListButton(taskListButtonElement);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }

    auto taskbarFrameRepeaterElement =
        Media::VisualTreeHelper::GetParent(taskListButtonElement)
            .try_as<FrameworkElement>();
    if (taskbarFrameRepeaterElement &&
        taskbarFrameRepeaterElement.Name() == L"TaskbarFrameRepeater") {
        // Can also be "OverflowFlyoutListRepeater".
        auto xamlRoot = taskListButtonElement.XamlRoot();
        if (xamlRoot) {
            try {
                ApplyStyleIfNeeded(xamlRoot);
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }

            try {
                UpdateNotifyIconsIfNeeded(xamlRoot);
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }
        }
    }
}

// With the native vertical taskbar, taskbar backgrounds lay out their stroke
// for the location they get from their taskbar. Secondary taskbars created
// before the mod was loaded pass the primary taskbar location, so secondary
// taskbar backgrounds get their own location instead. The backgrounds are kept
// to be updated when the settings are applied, since only a change of the
// taskbar location updates them.
struct NativeTaskbarBackground {
    winrt::weak_ref<FrameworkElement> element;
    // Valid as long as the element is alive.
    void* taskbarBackground;
    // The location the taskbar gave the background.
    int location;
};

std::vector<NativeTaskbarBackground> g_nativeTaskbarBackgrounds;

[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLoadedEventRevoker>>
    g_nativeTaskbarBackgroundAutoRevokerList{std::in_place};

[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLayoutUpdatedEventRevoker>>
    g_nativeTaskbarBackgroundLayoutUpdatedAutoRevokerList{std::in_place};

using TaskbarBackground_Location_t = void(WINAPI*)(void* pThis, int location);
TaskbarBackground_Location_t TaskbarBackground_Location_Original;

int GetNativeTaskbarBackgroundLocation(FrameworkElement element, int location) {
    if (g_unloading) {
        return location;
    }

    auto xamlRoot = element.XamlRoot();
    if (!xamlRoot || !IsSecondaryTaskbar(xamlRoot)) {
        return location;
    }

    return TaskbarLocationToEdge(GetTaskbarLocationSecondary());
}

void UpdateNativeTaskbarBackground(const NativeTaskbarBackground& background) {
    if (auto element = background.element.get()) {
        TaskbarBackground_Location_Original(
            background.taskbarBackground,
            GetNativeTaskbarBackgroundLocation(element, background.location));
    }
}

void UpdateNativeTaskbarBackgrounds() {
    for (const auto& background : g_nativeTaskbarBackgrounds) {
        UpdateNativeTaskbarBackground(background);
    }
}

void UpdateNativeTaskbarBackgroundWhenLoaded(FrameworkElement element);

// A tray frame which is an item of the taskbar frame repeater can be added
// after the background is loaded.
void UpdateNativeTaskbarBackgroundWhenTrayAdded(FrameworkElement element) {
    if (g_unloading) {
        return;
    }

    g_nativeTaskbarBackgroundLayoutUpdatedAutoRevokerList->emplace_back();
    auto autoRevokerIt =
        g_nativeTaskbarBackgroundLayoutUpdatedAutoRevokerList->end();
    --autoRevokerIt;

    *autoRevokerIt = element.LayoutUpdated(
        winrt::auto_revoke_t{},
        [autoRevokerIt, elementWeak = winrt::make_weak(element)](
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Windows::Foundation::IInspectable const& e) {
            auto element = elementWeak.get();

            try {
                auto xamlRoot = element ? element.XamlRoot() : nullptr;
                auto content =
                    xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>()
                             : nullptr;
                if (content && !FindSystemTrayFrame(content)) {
                    return;
                }
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }

            Wh_Log(L">");

            g_nativeTaskbarBackgroundLayoutUpdatedAutoRevokerList->erase(
                autoRevokerIt);

            if (!element) {
                return;
            }

            try {
                auto it =
                    FindTrackedElement(g_nativeTaskbarBackgrounds, element);
                if (it != g_nativeTaskbarBackgrounds.end()) {
                    UpdateNativeTaskbarBackground(*it);
                }

                UpdateNativeTaskbarBackgroundWhenLoaded(element);
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }
        });
}

// A secondary taskbar is detected by its system tray, which can be loaded after
// the background gets its location.
void UpdateNativeTaskbarBackgroundWhenLoaded(FrameworkElement element) {
    if (g_unloading) {
        return;
    }

    FrameworkElement pendingElement = element;
    if (element.IsLoaded()) {
        auto xamlRoot = element.XamlRoot();
        auto content =
            xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>() : nullptr;
        pendingElement = content ? FindSystemTrayFrame(content) : nullptr;
        if (!pendingElement && content &&
            FindTaskbarFrame(content) == content) {
            UpdateNativeTaskbarBackgroundWhenTrayAdded(element);
            return;
        }

        if (!pendingElement || pendingElement.IsLoaded()) {
            return;
        }
    }

    g_nativeTaskbarBackgroundAutoRevokerList->emplace_back();
    auto autoRevokerIt = g_nativeTaskbarBackgroundAutoRevokerList->end();
    --autoRevokerIt;

    *autoRevokerIt = pendingElement.Loaded(
        winrt::auto_revoke_t{},
        [autoRevokerIt, elementWeak = winrt::make_weak(element)](
            winrt::Windows::Foundation::IInspectable const& sender,
            RoutedEventArgs const& e) {
            Wh_Log(L">");

            auto element = elementWeak.get();

            g_nativeTaskbarBackgroundAutoRevokerList->erase(autoRevokerIt);

            if (!element) {
                return;
            }

            try {
                auto it =
                    FindTrackedElement(g_nativeTaskbarBackgrounds, element);
                if (it != g_nativeTaskbarBackgrounds.end()) {
                    UpdateNativeTaskbarBackground(*it);
                }

                UpdateNativeTaskbarBackgroundWhenLoaded(element);
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }
        });
}

int TrackNativeTaskbarBackground(void* taskbarBackground, int location) {
    void* taskbarBackgroundIUnknownPtr = (void**)taskbarBackground + 3;
    winrt::Windows::Foundation::IUnknown taskbarBackgroundIUnknown;
    winrt::copy_from_abi(taskbarBackgroundIUnknown,
                         taskbarBackgroundIUnknownPtr);

    auto element = taskbarBackgroundIUnknown.try_as<FrameworkElement>();
    if (!element) {
        return location;
    }

    auto it = FindTrackedElement(g_nativeTaskbarBackgrounds, element);
    if (it != g_nativeTaskbarBackgrounds.end()) {
        it->location = location;
        return GetNativeTaskbarBackgroundLocation(element, location);
    }

    g_nativeTaskbarBackgrounds.push_back({
        .element = winrt::make_weak(element),
        .taskbarBackground = taskbarBackground,
        .location = location,
    });

    UpdateNativeTaskbarBackgroundWhenLoaded(element);

    return GetNativeTaskbarBackgroundLocation(element, location);
}

void WINAPI TaskbarBackground_Location_Hook(void* pThis, int location) {
    Wh_Log(L"> %d", location);

    try {
        location = TrackNativeTaskbarBackground(pThis, location);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }

    TaskbarBackground_Location_Original(pThis, location);
}

using TaskListButton_UpdateBadge_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateBadge_t TaskListButton_UpdateBadge_Original;
void WINAPI TaskListButton_UpdateBadge_Hook(void* pThis) {
    Wh_Log(L">");

    TaskListButton_UpdateBadge_Original(pThis);

    void* taskListButtonIUnknownPtr = (void**)pThis + 3;
    winrt::Windows::Foundation::IUnknown taskListButtonIUnknown;
    winrt::copy_from_abi(taskListButtonIUnknown, taskListButtonIUnknownPtr);

    auto taskListButtonElement = taskListButtonIUnknown.as<FrameworkElement>();

    try {
        UpdateTaskListButton(taskListButtonElement);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }
}

void ApplyExperienceButtonStyle(FrameworkElement toggleButtonElement) {
    auto panelElement = FindChildByName(toggleButtonElement,
                                        L"ExperienceToggleButtonRootPanel");
    if (!panelElement) {
        return;
    }

    auto iconElement = FindChildByName(panelElement, L"Icon");
    if (!iconElement) {
        return;
    }

    double angle = g_unloading ? 0 : -90;
    Media::RotateTransform transform;
    transform.Angle(angle);
    iconElement.RenderTransform(transform);

    float origin = g_unloading ? 0 : 0.5;
    iconElement.RenderTransformOrigin({origin, origin});

    auto xamlRoot = toggleButtonElement.XamlRoot();
    if (xamlRoot) {
        try {
            ApplyStyleIfNeeded(xamlRoot);
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }

        try {
            UpdateNotifyIconsIfNeeded(xamlRoot);
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
}

using ExperienceToggleButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
ExperienceToggleButton_UpdateVisualStates_t
    ExperienceToggleButton_UpdateVisualStates_Original;
void WINAPI ExperienceToggleButton_UpdateVisualStates_Hook(void* pThis) {
    Wh_Log(L">");

    ExperienceToggleButton_UpdateVisualStates_Original(pThis);

    void* toggleButtonIUnknownPtr = (void**)pThis + 2;
    winrt::Windows::Foundation::IUnknown toggleButtonIUnknown;
    winrt::copy_from_abi(toggleButtonIUnknown, toggleButtonIUnknownPtr);

    auto toggleButtonElement = toggleButtonIUnknown.as<FrameworkElement>();
    ApplyExperienceButtonStyle(toggleButtonElement);
}

using SearchBoxButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
SearchBoxButton_UpdateVisualStates_t
    SearchBoxButton_UpdateVisualStates_Original;
void WINAPI SearchBoxButton_UpdateVisualStates_Hook(void* pThis) {
    Wh_Log(L">");

    SearchBoxButton_UpdateVisualStates_Original(pThis);

    void* toggleButtonIUnknownPtr = (void**)pThis + 2;
    winrt::Windows::Foundation::IUnknown toggleButtonIUnknown;
    winrt::copy_from_abi(toggleButtonIUnknown, toggleButtonIUnknownPtr);

    auto toggleButtonElement = toggleButtonIUnknown.as<FrameworkElement>();
    ApplyExperienceButtonStyle(toggleButtonElement);
}

using OverflowFlyoutList_OnApplyTemplate_t = void(WINAPI*)(LPVOID pThis);
OverflowFlyoutList_OnApplyTemplate_t
    OverflowFlyoutList_OnApplyTemplate_Original;
void WINAPI OverflowFlyoutList_OnApplyTemplate_Hook(LPVOID pThis) {
    Wh_Log(L">");

    OverflowFlyoutList_OnApplyTemplate_Original(pThis);

    IUnknown* elementIUnknownPtr = *((IUnknown**)pThis + 1);
    if (!elementIUnknownPtr) {
        return;
    }

    FrameworkElement element = nullptr;
    elementIUnknownPtr->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                       winrt::put_abi(element));
    if (!element) {
        return;
    }

    Controls::ScrollViewer overflowScrollView =
        FindChildByName(element, L"OverflowScrollView")
            .try_as<Controls::ScrollViewer>();
    if (!overflowScrollView) {
        return;
    }

    FrameworkElement contentElement =
        overflowScrollView.Content().try_as<FrameworkElement>();
    if (!contentElement) {
        return;
    }

    auto hoverFlyoutContent =
        Media::VisualTreeHelper::GetParent(element).as<FrameworkElement>();
    if (!hoverFlyoutContent) {
        return;
    }

    auto hoverFlyoutGrid =
        Media::VisualTreeHelper::GetParent(hoverFlyoutContent)
            .as<FrameworkElement>();
    if (!hoverFlyoutGrid) {
        return;
    }

    Media::RotateTransform transform;
    transform.Angle(90);
    element.RenderTransform(transform);

    float origin = 0.5;
    element.RenderTransformOrigin({origin, origin});

    double desiredSize = 300;

    element.MaxHeight(desiredSize);
    element.MaxWidth(desiredSize);
    element.MinHeight(desiredSize);
    element.MinWidth(desiredSize);

    {
        auto margin = element.Margin();
        margin.Left -= (desiredSize - 48) / 2;
        margin.Right += (desiredSize - 48) / 2;
        element.Margin(margin);
    }

    hoverFlyoutContent.MaxHeight(desiredSize);
    hoverFlyoutContent.MaxWidth(desiredSize);
    hoverFlyoutContent.MinHeight(desiredSize);
    hoverFlyoutContent.MinWidth(desiredSize);

    hoverFlyoutGrid.MaxWidth(54);

    double contentElementExtraHeight = contentElement.Height() - desiredSize;
    if (contentElementExtraHeight > 0) {
        auto margin = contentElement.Margin();
        margin.Top -= contentElementExtraHeight / 2;
        contentElement.Margin(margin);
    }
}

using CopilotIcon_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
CopilotIcon_UpdateVisualStates_t CopilotIcon_UpdateVisualStates_Original;
void WINAPI CopilotIcon_UpdateVisualStates_Hook(void* pThis) {
    Wh_Log(L">");

    CopilotIcon_UpdateVisualStates_Original(pThis);

    FrameworkElement copilotIcon = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(copilotIcon));
    if (!copilotIcon) {
        return;
    }

    FrameworkElement child = copilotIcon;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByName(child, L"ContentGrid")) &&
        (child = FindChildByName(child, L"LottieIcon"))) {
        double angle = g_unloading ? 0 : -90;
        Media::RotateTransform transform;
        transform.Angle(angle);
        child.RenderTransform(transform);

        float origin = g_unloading ? 0 : 0.5;
        child.RenderTransformOrigin({origin, origin});
    }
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

    PCWSTR processFileName = wcsrchr(processPath, L'\\');
    if (!processFileName) {
        return std::wstring{};
    }

    processFileName++;
    return processFileName;
}

bool UpdateCopilotPosition() {
    bool updatedPosition = false;

    auto enumWindowProc = [&](HWND hWnd, LPARAM lParam) -> BOOL {
        DWORD style = GetWindowStyle(hWnd);
        if (style & WS_CAPTION) {
            return TRUE;
        }

        DWORD exStyle = GetWindowExStyle(hWnd);
        if (!(exStyle & WS_EX_TOOLWINDOW)) {
            return TRUE;
        }

        DWORD dwProcessId = 0;
        if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
            _wcsicmp(GetProcessFileName(dwProcessId).c_str(), L"msedge.exe") !=
                0) {
            return TRUE;
        }

        RECT rc{};
        GetWindowRect_Original(hWnd, &rc);

        HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);

        MONITORINFO monitorInfo{
            .cbSize = sizeof(MONITORINFO),
        };
        GetMonitorInfo(monitor, &monitorInfo);

        if (rc.top != monitorInfo.rcWork.top ||
            rc.bottom != monitorInfo.rcWork.bottom ||
            rc.right != monitorInfo.rcMonitor.right) {
            return TRUE;
        }

        RECT workAreaRect;
        GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

        if (workAreaRect.right != monitorInfo.rcMonitor.right) {
            int x = rc.left - monitorInfo.rcMonitor.right + workAreaRect.right;
            int y = rc.top;
            SetWindowPos(hWnd, nullptr, x, y, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        }

        updatedPosition = true;
        return FALSE;
    };

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& proc = *reinterpret_cast<decltype(enumWindowProc)*>(lParam);
            return proc(hWnd, lParam);
        },
        reinterpret_cast<LPARAM>(&enumWindowProc));

    return updatedPosition;
}

using CopilotIcon_ToggleEdgeCopilot_t = void(WINAPI*)(void* pThis);
CopilotIcon_ToggleEdgeCopilot_t CopilotIcon_ToggleEdgeCopilot_Original;
void WINAPI CopilotIcon_ToggleEdgeCopilot_Hook(void* pThis) {
    Wh_Log(L">");

    CopilotIcon_ToggleEdgeCopilot_Original(pThis);

    if (g_settings.taskbarLocation != TaskbarLocation::right) {
        return;
    }

    g_copilotPosTimerCounter = 0;
    g_copilotPosTimer = SetTimer(
        nullptr, g_copilotPosTimer, 100,
        [](HWND hwnd,         // handle of window for timer messages
           UINT uMsg,         // WM_TIMER message
           UINT_PTR idEvent,  // timer identifier
           DWORD dwTime       // current system time
        ) {
            g_copilotPosTimerCounter++;
            if (UpdateCopilotPosition() || g_copilotPosTimerCounter >= 10) {
                KillTimer(nullptr, g_copilotPosTimer);
                g_copilotPosTimer = 0;
            }
        });
}

using OverflowFlyoutModel_Show_t = void(WINAPI*)(void* pThis);
OverflowFlyoutModel_Show_t OverflowFlyoutModel_Show_Original;
void WINAPI OverflowFlyoutModel_Show_Hook(void* pThis) {
    Wh_Log(L">");

    g_inOverflowFlyoutModel_Show = true;

    OverflowFlyoutModel_Show_Original(pThis);

    g_inOverflowFlyoutModel_Show = false;
}

using NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_t =
    winrt::Windows::Foundation::Point*(
        WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Point* pointResult,
                 const winrt::Windows::Foundation::Point* point);
NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_t
    NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Original;
winrt::Windows::Foundation::Point* WINAPI
NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Hook(
    void* pThis,
    winrt::Windows::Foundation::Point* pointResult,
    const winrt::Windows::Foundation::Point* point) {
    Wh_Log(L">");

    auto original = [=]() {
        return NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Original(
            pThis, pointResult, point);
    };

    DWORD messagePos = GetMessagePos();
    POINT pt{
        GET_X_LPARAM(messagePos),
        GET_Y_LPARAM(messagePos),
    };

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd || WindowFromPoint(pt) != hTaskbarWnd) {
        return original();
    }

    RECT taskbarRectNative;
    if (!GetWindowRect_Original(hTaskbarWnd, &taskbarRectNative)) {
        return original();
    }

    UINT taskbarDpi = GetDpiForWindow(hTaskbarWnd);

    int taskbarHeight = MulDiv(taskbarRectNative.bottom - taskbarRectNative.top,
                               96, taskbarDpi);

    // Adjust to account for the taskbar rotation. Used for tray icon events.
    auto pointNew = winrt::Windows::Foundation::Point{
        taskbarHeight - point->Y,
        point->X,
    };

    auto* ret =
        NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Original(
            pThis, pointResult, &pointNew);

    return ret;
}

using DragDropManager_ElementPointToScreenPoint_t =
    POINT*(WINAPI*)(void* pThis,
                    POINT* pt,
                    void* notifyIconView,
                    HWND hWnd,
                    void* pointerRoutedEventArgs);
DragDropManager_ElementPointToScreenPoint_t
    DragDropManager_ElementPointToScreenPoint_Original;
POINT* WINAPI
DragDropManager_ElementPointToScreenPoint_Hook(void* pThis,
                                               POINT* pt,
                                               void* notifyIconView,
                                               HWND hWnd,
                                               void* pointerRoutedEventArgs) {
    Wh_Log(L">");

    POINT* ret = DragDropManager_ElementPointToScreenPoint_Original(
        pThis, pt, notifyIconView, hWnd, pointerRoutedEventArgs);

    if (g_unloading) {
        return ret;
    }

    if (!IsTaskbarWindow(hWnd)) {
        return ret;
    }

    HWND hTaskbarWnd = hWnd;
    RECT taskbarRectNative;
    if (!GetWindowRect_Original(hTaskbarWnd, &taskbarRectNative)) {
        return ret;
    }

    // Adjust to account for the taskbar rotation.
    *ret = POINT{
        taskbarRectNative.left + taskbarRectNative.bottom - ret->y,
        taskbarRectNative.top + ret->x - taskbarRectNative.left,
    };

    return ret;
}

using DragDropManager_ScreenRectForElement_t =
    RECT*(WINAPI*)(void* pThis, RECT* rc, void* frameworkElement, HWND hWnd);
DragDropManager_ScreenRectForElement_t
    DragDropManager_ScreenRectForElement_Original;
RECT* WINAPI DragDropManager_ScreenRectForElement_Hook(void* pThis,
                                                       RECT* rc,
                                                       void* frameworkElement,
                                                       HWND hWnd) {
    Wh_Log(L">");

    RECT* ret = DragDropManager_ScreenRectForElement_Original(
        pThis, rc, frameworkElement, hWnd);

    if (g_unloading) {
        return ret;
    }

    if (!IsTaskbarWindow(hWnd)) {
        return ret;
    }

    HWND hTaskbarWnd = hWnd;
    RECT taskbarRectNative;
    if (!GetWindowRect_Original(hTaskbarWnd, &taskbarRectNative)) {
        return ret;
    }

    // Adjust to account for the taskbar rotation.
    *ret = RECT{
        taskbarRectNative.left + taskbarRectNative.bottom - ret->bottom,
        taskbarRectNative.top + ret->left - taskbarRectNative.left,
        taskbarRectNative.left + taskbarRectNative.bottom - ret->top,
        taskbarRectNative.top + ret->right - taskbarRectNative.left,
    };

    return ret;
}

using FlyoutFrame_UpdateFlyoutPosition_t = void(WINAPI*)(void* pThis);
FlyoutFrame_UpdateFlyoutPosition_t FlyoutFrame_UpdateFlyoutPosition_Original;
void WINAPI FlyoutFrame_UpdateFlyoutPosition_Hook(void* pThis) {
    Wh_Log(L">");

    g_flyoutFrame_UpdateFlyoutPosition_pThis = pThis;

    FlyoutFrame_UpdateFlyoutPosition_Original(pThis);

    g_flyoutFrame_UpdateFlyoutPosition_pThis = nullptr;
}

using HoverFlyoutController_UpdateFlyoutWindowPosition_t =
    void(WINAPI*)(void* pThis);
HoverFlyoutController_UpdateFlyoutWindowPosition_t
    HoverFlyoutController_UpdateFlyoutWindowPosition_Original;
void WINAPI HoverFlyoutController_UpdateFlyoutWindowPosition_Hook(void* pThis) {
    Wh_Log(L">");

    g_inHoverFlyoutController_UpdateFlyoutWindowPosition = true;

    HoverFlyoutController_UpdateFlyoutWindowPosition_Original(pThis);

    g_inHoverFlyoutController_UpdateFlyoutWindowPosition = false;
}

BOOL WINAPI GetWindowRect_Hook(HWND hWnd, LPRECT lpRect) {
    BOOL ret = GetWindowRect_Original(hWnd, lpRect);
    if (ret && !g_unloading &&
        (g_inCTaskListThumbnailWnd_DisplayUI ||
         g_inCTaskListThumbnailWnd_LayoutThumbnails) &&
        IsTaskbarWindow(hWnd) &&
        GetCurrentThreadId() == GetWindowThreadProcessId(hWnd, nullptr)) {
        Wh_Log(L"Adjusting taskbar rect for TaskListThumbnailWnd");

        // Fix thumbnails always displaying as list.
        HMONITOR monitor = MonitorFromRect(lpRect, MONITOR_DEFAULTTONEAREST);

        MONITORINFO monitorInfo{
            .cbSize = sizeof(MONITORINFO),
        };
        GetMonitorInfo(monitor, &monitorInfo);

        CopyRect(lpRect, &monitorInfo.rcWork);
    }

    return ret;
}

std::optional<CONTROLTYPEID> GetAutomationControlTypeFromXamlPopupWindow(
    HWND hWnd) {
    CO_MTA_USAGE_COOKIE cookie;
    bool mtaUsageIncreased = SUCCEEDED(CoIncrementMTAUsage(&cookie));

    std::optional<CONTROLTYPEID> result =
        [hWnd]() -> std::optional<CONTROLTYPEID> {
        winrt::com_ptr<IUIAutomation> automation =
            winrt::try_create_instance<IUIAutomation>(CLSID_CUIAutomation);
        if (!automation) {
            return std::nullopt;
        }

        winrt::com_ptr<IUIAutomationElement> element;
        HRESULT hr = automation->ElementFromHandle(hWnd, element.put());
        if (FAILED(hr)) {
            return std::nullopt;
        }

        winrt::com_ptr<IUIAutomationCondition> trueCondition;
        hr = automation->CreateTrueCondition(trueCondition.put());
        if (FAILED(hr)) {
            return std::nullopt;
        }

        winrt::com_ptr<IUIAutomationElement> firstChildElement;
        hr = element->FindFirst(TreeScope_Children, trueCondition.get(),
                                firstChildElement.put());
        if (FAILED(hr) || !firstChildElement) {
            return std::nullopt;
        }

        winrt::com_ptr<IUIAutomationElement> secondChildElement;
        hr = firstChildElement->FindFirst(
            TreeScope_Children, trueCondition.get(), secondChildElement.put());
        if (FAILED(hr) || !secondChildElement) {
            return std::nullopt;
        }

        CONTROLTYPEID controlType;
        hr = secondChildElement->get_CurrentControlType(&controlType);
        if (FAILED(hr)) {
            return std::nullopt;
        }

        return controlType;
    }();

    if (mtaUsageIncreased) {
        CoDecrementMTAUsage(cookie);
    }

    return result;
}

bool IsJumpViewWindow(HWND hWnd) {
    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    return threadId &&
           GetThreadIdDescriptionAsString(threadId) == L"JumpViewUI";
}

// Aligns a jump list of the given height to the center or the bottom of a
// button, within the work area.
int GetButtonAlignedJumpListY(LONG buttonTop,
                              LONG buttonBottom,
                              int cy,
                              const RECT& workArea) {
    int y = g_settings.jumpListAlignment == JumpListAlignment::center
                ? (buttonTop + buttonBottom - cy) / 2
                : buttonBottom - cy;

    if (y < workArea.top) {
        y = workArea.top;
    } else if (y > workArea.bottom - cy) {
        y = workArea.bottom - cy;
    }

    return y;
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;
BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    auto original = [=]() {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    };

    WCHAR szClassName[64];
    if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
        return original();
    }

    if (g_hasNativeVerticalTaskbar) {
        // The native vertical taskbar places its windows next to it, and only
        // the vertical alignment of jump lists is customized. It aligns jump
        // lists to the top of their button.
        if (g_settings.jumpListAlignment == JumpListAlignment::top ||
            (uFlags & SWP_NOMOVE) ||
            _wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") != 0 ||
            !IsJumpViewWindow(hWnd)) {
            return original();
        }

        LONG buttonTop = g_jumpListButtonTop;
        LONG buttonBottom = g_jumpListButtonBottom;
        if (buttonTop >= buttonBottom) {
            return original();
        }

        POINT buttonPoint{X, (buttonTop + buttonBottom) / 2};
        HMONITOR monitor =
            MonitorFromPoint(buttonPoint, MONITOR_DEFAULTTONEAREST);
        if (IsHorizontalTaskbarLocation(
                GetTaskbarLocationForMonitor(monitor))) {
            return original();
        }

        MONITORINFO monitorInfo{
            .cbSize = sizeof(MONITORINFO),
        };
        GetMonitorInfo(monitor, &monitorInfo);

        Y = GetButtonAlignedJumpListY(buttonTop, buttonBottom, cy,
                                      monitorInfo.rcWork);

        Wh_Log(L"Adjusting pos for %s: %dx%d, %dx%d", szClassName, X, Y, X + cx,
               Y + cy);

        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    }

    if (_wcsicmp(szClassName, L"TaskListThumbnailWnd") == 0) {
        if (uFlags & (SWP_NOSIZE | SWP_NOMOVE)) {
            return original();
        }

        if (!g_inCTaskListThumbnailWnd_DisplayUI &&
            !g_inCTaskListThumbnailWnd_LayoutThumbnails) {
            return original();
        }

        DWORD messagePos = GetMessagePos();
        POINT pt{
            GET_X_LPARAM(messagePos),
            GET_Y_LPARAM(messagePos),
        };

        HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

        RECT rc{};
        if (g_inCTaskListThumbnailWnd_DisplayUI) {
            const int distance = MulDiv(12, GetDpiForWindow(hWnd), 96);

            SIZE sz{
                .cx = cx + distance * 2,
                .cy = cy + distance * 2,
            };

            UINT alignment;
            switch (GetTaskbarLocationForMonitor(monitor)) {
                case TaskbarLocation::left:
                    alignment = TPM_LEFTALIGN;
                    break;

                case TaskbarLocation::right:
                    alignment = TPM_RIGHTALIGN;
                    break;

                case TaskbarLocation::top:
                case TaskbarLocation::bottom:
                    alignment = TPM_CENTERALIGN;
                    break;
            }

            // TPM_WORKAREA doesn't keep the window off an auto-hidden taskbar.
            RECT workAreaRect;
            GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);
            POINT anchorPt{
                std::clamp(pt.x, workAreaRect.left, workAreaRect.right),
                pt.y,
            };

            CalculatePopupWindowPosition(
                &anchorPt, &sz, alignment | TPM_VCENTERALIGN | TPM_WORKAREA,
                nullptr, &rc);

            rc.left += distance;
            rc.right -= distance;
            rc.top += distance;
            rc.bottom -= distance;
        } else {
            // Keep current position.
            GetWindowRect_Original(hWnd, &rc);
            rc.bottom = rc.top + cy;

            switch (GetTaskbarLocationForMonitor(monitor)) {
                case TaskbarLocation::left:
                    rc.right = rc.left + cx;
                    break;

                case TaskbarLocation::right:
                    rc.left = rc.right - cx;
                    break;

                case TaskbarLocation::top:
                case TaskbarLocation::bottom:
                    break;
            }
        }

        X = rc.left;
        Y = rc.top;
        cx = rc.right - rc.left;
        cy = rc.bottom - rc.top;
    } else if (_wcsicmp(szClassName, L"TopLevelWindowForOverflowXamlIsland") ==
               0) {
        if (uFlags & (SWP_NOMOVE | SWP_NOSIZE)) {
            return original();
        }

        DWORD messagePos = GetMessagePos();
        POINT pt{
            GET_X_LPARAM(messagePos),
            GET_Y_LPARAM(messagePos),
        };

        HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

        RECT workAreaRect;
        GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

        switch (GetTaskbarLocationForMonitor(monitor)) {
            case TaskbarLocation::left:
                X = workAreaRect.left;
                break;

            case TaskbarLocation::right:
                X = workAreaRect.right - cx;
                break;

            case TaskbarLocation::top:
            case TaskbarLocation::bottom:
                break;
        }

        if (!IsWindowVisible(hWnd)) {
            Y = pt.y - cy / 2;
        } else {
            // Keep current position.
            RECT rc;
            GetWindowRect_Original(hWnd, &rc);
            int prevCenterY = rc.top + (rc.bottom - rc.top) / 2;
            Y = prevCenterY - cy / 2;
        }

        if (Y < workAreaRect.top) {
            Y = workAreaRect.top;
        } else if (Y > workAreaRect.bottom - cy) {
            Y = workAreaRect.bottom - cy;
        }
    } else if (_wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") == 0) {
        if (uFlags & SWP_NOMOVE) {
            return original();
        }

        DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
        if (!threadId) {
            return original();
        }

        std::wstring threadDescription =
            GetThreadIdDescriptionAsString(threadId);

        if (threadDescription == L"JumpViewUI") {
            POINT pt;
            GetCursorPos(&pt);

            HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

            RECT workAreaRect;
            GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

            switch (GetTaskbarLocationForMonitor(monitor)) {
                case TaskbarLocation::left:
                    X = workAreaRect.left;
                    break;

                case TaskbarLocation::right:
                    X = workAreaRect.right - cx;
                    break;

                case TaskbarLocation::top:
                case TaskbarLocation::bottom:
                    break;
            }

            switch (g_settings.jumpListAlignment) {
                case JumpListAlignment::top:
                    Y = pt.y - 32;
                    break;

                case JumpListAlignment::center:
                    Y = pt.y - cy / 2;
                    break;

                case JumpListAlignment::bottom:
                    Y = pt.y - cy + 32;
                    break;
            }

            if (Y < workAreaRect.top) {
                Y = workAreaRect.top;
            } else if (Y > workAreaRect.bottom - cy) {
                Y = workAreaRect.bottom - cy;
            }

            // If hovering over the overflow window, exclude it.
            HWND windowFromPoint = WindowFromPoint(pt);
            if (windowFromPoint &&
                GetWindowThreadProcessId(windowFromPoint, nullptr) ==
                    GetWindowThreadProcessId(FindCurrentProcessTaskbarWnd(),
                                             nullptr)) {
                WCHAR szClassNameFromPoint[64];
                if (GetClassName(windowFromPoint, szClassNameFromPoint,
                                 ARRAYSIZE(szClassNameFromPoint)) &&
                    _wcsicmp(szClassNameFromPoint,
                             L"XamlExplorerHostIslandWindow") == 0) {
                    UINT monitorDpiX = 96;
                    UINT monitorDpiY = 96;
                    GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX,
                                     &monitorDpiY);

                    int overflowWidth = MulDiv(54 + 12, monitorDpiX, 96);

                    switch (GetTaskbarLocationForMonitor(monitor)) {
                        case TaskbarLocation::left:
                            X += overflowWidth;
                            break;

                        case TaskbarLocation::right:
                            X -= overflowWidth;
                            break;

                        case TaskbarLocation::top:
                        case TaskbarLocation::bottom:
                            break;
                    }
                }
            }
        } else if (threadDescription == L"ActionCenter") {
            RECT rect{
                .left = X,
                .top = Y,
                .right = X + cx,
                .bottom = Y + cy,
            };
            HMONITOR monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);

            RECT workAreaRect;
            GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

            switch (GetTaskbarLocationForMonitor(monitor)) {
                case TaskbarLocation::left:
                    X = workAreaRect.left;
                    break;

                case TaskbarLocation::right:
                    X = workAreaRect.right - cx;
                    break;

                case TaskbarLocation::top:
                case TaskbarLocation::bottom:
                    break;
            }
        } else {
            return original();
        }
    } else if (_wcsicmp(szClassName, L"Xaml_WindowedPopupClass") == 0) {
        if (uFlags & (SWP_NOMOVE | SWP_NOSIZE)) {
            return original();
        }

        // Make sure taskbar tooltips don't overlap with the taskbar.
        if (!IsTaskbarWindow(GetAncestor(hWnd, GA_ROOTOWNER))) {
            return original();
        }

        // Is this a tooltip? Use prop for cache.
        constexpr WCHAR kIsTooltipPropName[] = L"IsTooltip_Windhawk_" WH_MOD_ID;
        PCWSTR kIsTooltipPropYes = L"y";
        PCWSTR kIsTooltipPropNo = L"n";
        PCWSTR isTooltipPropValue = (PCWSTR)GetProp(hWnd, kIsTooltipPropName);
        bool isTooltip = false;
        if (!isTooltipPropValue) {
            isTooltip = GetAutomationControlTypeFromXamlPopupWindow(hWnd) ==
                        UIA_ToolTipControlTypeId;
            isTooltipPropValue =
                isTooltip ? kIsTooltipPropYes : kIsTooltipPropNo;
            SetProp(hWnd, kIsTooltipPropName, (HANDLE)isTooltipPropValue);
        } else if (isTooltipPropValue == kIsTooltipPropYes) {
            isTooltip = true;
        }

        if (!isTooltip) {
            return original();
        }

        DWORD messagePos = GetMessagePos();
        POINT pt{
            GET_X_LPARAM(messagePos),
            GET_Y_LPARAM(messagePos),
        };

        // Keep Y coordinate in prop.
        constexpr WCHAR kPtPropName[] = L"Pt_Windhawk_" WH_MOD_ID;
        DWORD_PTR originMessagePos = (DWORD_PTR)GetProp(hWnd, kPtPropName);
        if (!originMessagePos) {
            originMessagePos = messagePos;
            SetProp(hWnd, kPtPropName,
                    (HANDLE)(originMessagePos | 0x100000000));
        }

        HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

        RECT workAreaRect;
        GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

        if (X < workAreaRect.left) {
            X = workAreaRect.left;
        } else if (X > workAreaRect.right - cx) {
            X = workAreaRect.right - cx;
        }

        // Also adjust the tooltip vertically.
        Y = GET_Y_LPARAM(originMessagePos) - cy / 2;

        if (Y < workAreaRect.top) {
            Y = workAreaRect.top;
        } else if (Y > workAreaRect.bottom - cy) {
            Y = workAreaRect.bottom - cy;
        }
    } else if (_wcsicmp(szClassName, L"XamlExplorerHostIslandWindow") == 0 &&
               g_inHoverFlyoutController_UpdateFlyoutWindowPosition) {
        if (uFlags & (SWP_NOMOVE | SWP_NOSIZE)) {
            return original();
        }

        DWORD messagePos = GetMessagePos();
        POINT pt{
            GET_X_LPARAM(messagePos),
            GET_Y_LPARAM(messagePos),
        };

        HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

        RECT workAreaRect;
        GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

        X = workAreaRect.left;
        cx = workAreaRect.right - workAreaRect.left;

        // If hovering over the overflow window, exclude it.
        HWND windowFromPoint = WindowFromPoint(pt);
        if (windowFromPoint &&
            GetWindowThreadProcessId(windowFromPoint, nullptr) ==
                GetWindowThreadProcessId(hWnd, nullptr)) {
            WCHAR szClassNameFromPoint[64];
            if (GetClassName(windowFromPoint, szClassNameFromPoint,
                             ARRAYSIZE(szClassNameFromPoint)) &&
                _wcsicmp(szClassNameFromPoint,
                         L"XamlExplorerHostIslandWindow") == 0) {
                UINT monitorDpiX = 96;
                UINT monitorDpiY = 96;
                GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX,
                                 &monitorDpiY);

                int overflowWidth = MulDiv(54 + 12, monitorDpiX, 96);

                switch (GetTaskbarLocationForMonitor(monitor)) {
                    case TaskbarLocation::left:
                        if (overflowWidth > 0 && overflowWidth < cx) {
                            X += overflowWidth;
                            cx -= overflowWidth;
                        }
                        break;

                    case TaskbarLocation::right:
                        if (overflowWidth > 0 && overflowWidth < cx) {
                            cx -= overflowWidth;
                        }
                        break;

                    case TaskbarLocation::top:
                    case TaskbarLocation::bottom:
                        break;
                }
            }
        }
    } else if (_wcsicmp(szClassName, L"XamlExplorerHostIslandWindow") == 0 &&
               g_inOverflowFlyoutModel_Show) {
        // This flow is only called with XAML refresh. For code that took care
        // of it before XAML refresh, see the other code that checks for
        // g_inOverflowFlyoutModel_Show.
        if (uFlags & (SWP_NOMOVE | SWP_NOSIZE)) {
            return original();
        }

        DWORD messagePos = GetMessagePos();
        POINT pt{
            GET_X_LPARAM(messagePos),
            GET_Y_LPARAM(messagePos),
        };

        HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

        RECT workAreaRect;
        GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

        if (X < workAreaRect.left) {
            X = workAreaRect.left;
        } else if (X > workAreaRect.right - cx) {
            X = workAreaRect.right - cx;
        }

        if (cx > workAreaRect.right - workAreaRect.left) {
            cx = workAreaRect.right - workAreaRect.left;
        }
    } else {
        return original();
    }

    Wh_Log(L"Adjusting pos for %s: %dx%d, %dx%d", szClassName, X, Y, X + cx,
           Y + cy);

    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

using MoveWindow_t = decltype(&MoveWindow);
MoveWindow_t MoveWindow_Original;
BOOL WINAPI MoveWindow_Hook(HWND hWnd,
                            int X,
                            int Y,
                            int nWidth,
                            int nHeight,
                            BOOL bRepaint) {
    auto original = [=]() {
        return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
    };

    if (g_unloading) {
        return original();
    }

    WCHAR szClassName[64];
    if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
        return original();
    }

    if (_wcsicmp(szClassName,
                 L"Windows.UI.Composition.DesktopWindowContentBridge") == 0) {
        if (!IsTaskbarWindow(GetAncestor(hWnd, GA_ROOT))) {
            return original();
        }

        nWidth = nHeight;
    } else if (_wcsicmp(szClassName, L"XamlExplorerHostIslandWindow") == 0) {
        DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
        if (!threadId) {
            return original();
        }

        if (GetThreadIdDescriptionAsString(threadId) != L"MultitaskingView") {
            return original();
        }

        // The Alt+Tab window uses band ZBID_SYSTEM_TOOLS. The virtual desktop
        // switcher (which we don't want) uses band ZBID_IMMERSIVE_EDGY.
        DWORD band = 0;
        bool isAltTabWindow = pGetWindowBand && pGetWindowBand(hWnd, &band) &&
                              band == ZBID_SYSTEM_TOOLS;

        RECT rect{
            .left = X,
            .top = Y,
            .right = X + nWidth,
            .bottom = Y + nHeight,
        };

        HMONITOR monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);

        RECT workAreaRect;
        GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

        if (isAltTabWindow) {
            // Make sure the Alt+Tab window doesn't overlap with the taskbar.
            // This function seems to only be called for Alt+Tab. Win+Tab is
            // created by CreateWindowInBand, and an inner child window is
            // positioned with SetWindowPos. It'd be nice to handle that case
            // too, maybe one day...
            if (X < workAreaRect.left) {
                X = workAreaRect.left;
            } else if (X > workAreaRect.right - nWidth) {
                X = workAreaRect.right - nWidth;
            }

            if (nWidth > workAreaRect.right - workAreaRect.left) {
                nWidth = workAreaRect.right - workAreaRect.left;
            }
        } else {
            // Handle the virtual desktop switcher, which shows up when hovering
            // over the task view button in the taskbar. Note that X is still
            // buggy, especially when the taskbar is on the right.
            UINT monitorDpiX = 96;
            UINT monitorDpiY = 96;
            GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);

            DWORD messagePos = GetMessagePos();
            POINT pt{
                GET_X_LPARAM(messagePos),
                GET_Y_LPARAM(messagePos),
            };

            int marginY = MulDiv(12, monitorDpiY, 96);

            Y = pt.y - nHeight / 2;
            if (Y < workAreaRect.top + marginY) {
                Y = workAreaRect.top + marginY;
            } else if (Y > workAreaRect.bottom - nHeight - marginY) {
                Y = workAreaRect.bottom - nHeight - marginY;
            }
        }
    } else {
        return original();
    }

    Wh_Log(L"Adjusting pos for %s: %dx%d, %dx%d", szClassName, X, Y, X + nWidth,
           Y + nHeight);

    return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
}

using MapWindowPoints_t = decltype(&MapWindowPoints);
MapWindowPoints_t MapWindowPoints_Original;
int WINAPI MapWindowPoints_Hook(HWND hWndFrom,
                                HWND hWndTo,
                                LPPOINT lpPoints,
                                UINT cPoints) {
    int ret = MapWindowPoints_Original(hWndFrom, hWndTo, lpPoints, cPoints);

    if (!g_flyoutFrame_UpdateFlyoutPosition_pThis || cPoints != 1) {
        return ret;
    }

    Wh_Log(L">");

    // For build 26120.4733 or newer with the 56848060 feature flag which
    // enables thumbnail transition animations.
    FrameworkElement flyoutElement = nullptr;
    ((IUnknown*)g_flyoutFrame_UpdateFlyoutPosition_pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(flyoutElement));
    if (!flyoutElement) {
        // For previous builds.
        ((IUnknown**)g_flyoutFrame_UpdateFlyoutPosition_pThis)[1]
            ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                             winrt::put_abi(flyoutElement));
        if (!flyoutElement) {
            Wh_Log(L"Error: Flyout element not found");
            return ret;
        }
    }

    auto hoverFlyoutCanvas =
        FindChildByName(flyoutElement, L"HoverFlyoutCanvas");
    if (!hoverFlyoutCanvas) {
        Wh_Log(L"Error: HoverFlyoutCanvas not found");
        return ret;
    }

    FrameworkElement hoverFlyoutGrid =
        FindChildByName(hoverFlyoutCanvas, L"HoverFlyoutGrid");
    if (!hoverFlyoutGrid) {
        Wh_Log(L"Error: HoverFlyoutGrid not found");
        return ret;
    }

    FrameworkElement hoverFlyoutContent =
        FindChildByName(hoverFlyoutGrid, L"HoverFlyoutContent");
    if (!hoverFlyoutContent) {
        Wh_Log(L"Error: HoverFlyoutContent not found");
        return ret;
    }

    bool isList = !!FindChildByClassName(
        hoverFlyoutContent, L"Taskbar.TaskItemThumbnailScrollableList");

    DWORD messagePos = GetMessagePos();
    POINT pt{
        GET_X_LPARAM(messagePos),
        GET_Y_LPARAM(messagePos),
    };

    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    GetMonitorInfo(monitor, &monitorInfo);

    UINT monitorDpiX = 96;
    UINT monitorDpiY = 96;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);

    int flyoutHeight = MulDiv(hoverFlyoutGrid.ActualHeight(), monitorDpiY, 96);

    int offsetToAdd = 0;

    if (isList) {
        // Align to bottom.
        offsetToAdd = flyoutHeight;
    } else {
        // Center vertically.
        offsetToAdd = flyoutHeight / 2;

        // Center vertically for taskbar button.
        offsetToAdd += MulDiv(56 / 2, monitorDpiY, 96);
    }

    lpPoints->y +=
        std::min(offsetToAdd, (int)(monitorInfo.rcWork.bottom - pt.y));

    return ret;
}

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                          DWORD dwAttribute,
                                          LPCVOID pvAttribute,
                                          DWORD cbAttribute) {
    auto original = [=]() {
        return DwmSetWindowAttribute_Original(hwnd, dwAttribute, pvAttribute,
                                              cbAttribute);
    };

    if (dwAttribute != DWMWA_CLOAK || cbAttribute != sizeof(BOOL)) {
        return original();
    }

    BOOL cloak = *(BOOL*)pvAttribute;
    if (cloak) {
        return original();
    }

    Wh_Log(L"> %08X", (DWORD)(DWORD_PTR)hwnd);

    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(hwnd, &processId);
    if (!processId || !threadId) {
        return original();
    }

    std::wstring processFileName = GetProcessFileName(processId);

    enum class DwmTarget {
        StartMenu,
        SearchHost,
        ShellExperienceHost,
    };
    DwmTarget target;

    if (_wcsicmp(processFileName.c_str(), L"StartMenuExperienceHost.exe") ==
        0) {
        target = DwmTarget::StartMenu;
    } else if (_wcsicmp(processFileName.c_str(), L"SearchHost.exe") == 0) {
        target = DwmTarget::SearchHost;
    } else if (!g_hasNativeVerticalTaskbar &&
               _wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") ==
                   0) {
        std::wstring threadDescription =
            GetThreadIdDescriptionAsString(threadId);
        if (threadDescription != L"ActionCenter") {
            return original();
        }

        target = DwmTarget::ShellExperienceHost;
    } else {
        return original();
    }

    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    TaskbarLocation taskbarLocation = GetTaskbarLocationForMonitor(monitor);

    // Windows places the Start menu for the primary taskbar location.
    if (g_hasNativeVerticalTaskbar &&
        g_settings.startMenuAlignment == StartMenuAlignment::windowsDefault &&
        (target == DwmTarget::SearchHost ||
         (target == DwmTarget::StartMenu &&
          taskbarLocation == g_settings.taskbarLocation))) {
        return original();
    }

    // The search window is only aligned next to vertical taskbars.
    if (target == DwmTarget::SearchHost &&
        IsHorizontalTaskbarLocation(taskbarLocation)) {
        return original();
    }

    RECT workAreaRect;
    GetMonitorWorkAreaWithoutTaskbar(monitor, &workAreaRect);

    RECT targetRect;
    if (!GetWindowRect(hwnd, &targetRect)) {
        return original();
    }

    int x = targetRect.left;
    int y = targetRect.top;
    int cx = targetRect.right - targetRect.left;
    int cy = targetRect.bottom - targetRect.top;

    if (target == DwmTarget::StartMenu) {
        // By default, for some reason, the start menu window occupies the whole
        // monitor width. We avoid resizing it because it was causing glitches.
        int xNew = x;
        int yNew = y;
        switch (taskbarLocation) {
            case TaskbarLocation::left:
                xNew = workAreaRect.left;
                break;

            case TaskbarLocation::right:
                xNew = workAreaRect.right - cx;
                break;

            case TaskbarLocation::top:
                yNew = workAreaRect.top;
                break;

            case TaskbarLocation::bottom:
                yNew = workAreaRect.bottom - cy;
                break;
        }

        if (xNew == x && yNew == y) {
            return original();
        }

        x = xNew;
        y = yNew;
    } else if (target == DwmTarget::SearchHost) {
        int xNew = x;
        switch (taskbarLocation) {
            case TaskbarLocation::left:
                xNew = workAreaRect.left;
                break;

            case TaskbarLocation::right:
                xNew = workAreaRect.right - cx;
                break;

            case TaskbarLocation::top:
            case TaskbarLocation::bottom:
                break;
        }

        int yNew;
        switch (g_settings.startMenuAlignment) {
            case StartMenuAlignment::windowsDefault:
            case StartMenuAlignment::top:
                yNew = workAreaRect.top;
                break;

            case StartMenuAlignment::center:
                yNew = workAreaRect.top +
                       (workAreaRect.bottom - workAreaRect.top - cy) / 2;
                break;

            case StartMenuAlignment::bottom:
                yNew = workAreaRect.bottom - cy;
                break;
        }

        if (xNew == x && yNew == y) {
            return original();
        }

        x = xNew;
        y = yNew;
    } else if (target == DwmTarget::ShellExperienceHost) {
        int xNew = x;
        switch (taskbarLocation) {
            case TaskbarLocation::left:
                xNew = workAreaRect.left;
                break;

            case TaskbarLocation::right:
                xNew = workAreaRect.right - cx;
                break;

            case TaskbarLocation::top:
            case TaskbarLocation::bottom:
                break;
        }

        if (xNew == x) {
            return original();
        }

        x = xNew;
        g_notificationCenterWnd = hwnd;
    }

    SetWindowPos_Original(hwnd, nullptr, x, y, cx, cy,
                          SWP_NOZORDER | SWP_NOACTIVATE);

    return original();
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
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

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

namespace StartMenuUI {

// Overrides a property's local value, keeping the latest local value set by
// Windows to restore it, or to clear the property if there's none.
template <typename T>
class PropertyOverride {
   public:
    using PropertyGetter = DependencyProperty (*)();

    explicit PropertyOverride(PropertyGetter property) : m_property(property) {}

    void Set(DependencyObject element, T value) {
        auto property = m_property();
        auto localValue = element.ReadLocalValue(property).try_as<T>();
        if (m_element.get() != element || localValue != m_value) {
            m_element = element;
            m_windowsValue = localValue;
        }

        m_value = value;
        element.SetValue(property, winrt::box_value(value));
    }

    void Restore() {
        auto element = m_element.get();
        m_element = nullptr;
        if (!element) {
            return;
        }

        auto property = m_property();
        if (element.ReadLocalValue(property).try_as<T>() != m_value) {
            return;
        }

        if (m_windowsValue) {
            element.SetValue(property, winrt::box_value(*m_windowsValue));
        } else {
            element.ClearValue(property);
        }
    }

   private:
    PropertyGetter m_property;
    winrt::weak_ref<DependencyObject> m_element;
    std::optional<T> m_windowsValue;
    T m_value{};
};

bool g_inApplyStyle;
bool g_startMenuAnimationAdjusted;
PropertyOverride<double> g_canvasTopOverride{&Controls::Canvas::TopProperty};
PropertyOverride<double> g_canvasLeftOverride{&Controls::Canvas::LeftProperty};
PropertyOverride<VerticalAlignment> g_verticalAlignmentOverride{
    &FrameworkElement::VerticalAlignmentProperty};
PropertyOverride<HorizontalAlignment> g_horizontalAlignmentOverride{
    &FrameworkElement::HorizontalAlignmentProperty};
PropertyOverride<Thickness> g_marginOverride{&FrameworkElement::MarginProperty};
winrt::weak_ref<DependencyObject> g_startSizingFrameWeakRef;
int64_t g_canvasTopPropertyChangedToken;
int64_t g_canvasLeftPropertyChangedToken;
winrt::weak_ref<DependencyObject> g_frameRootWeakRef;
int64_t g_verticalAlignmentPropertyChangedToken;
int64_t g_horizontalAlignmentPropertyChangedToken;
winrt::event_token g_visibilityChangedToken;

HWND GetCoreWnd() {
    struct ENUM_WINDOWS_PARAM {
        HWND* hWnd;
    };

    HWND hWnd = nullptr;
    ENUM_WINDOWS_PARAM param = {&hWnd};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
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

            if (_wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") == 0) {
                *param.hWnd = hWnd;
                return FALSE;
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnd;
}

void ApplyStyle();

// The part of the Start menu placement set by the mod, the rest is left to
// Windows. The full adjustment also covers the alignment and the animation.
enum class StartMenuAdjustment {
    none,
    position,
    full,
};

// Horizontal taskbars have the Start menu next to them, and vertical ones only
// get a vertical alignment with the full adjustment.
std::optional<StartMenuAlignment> GetStartMenuVerticalAlignment(
    TaskbarLocation taskbarLocation,
    StartMenuAdjustment adjustment) {
    switch (taskbarLocation) {
        case TaskbarLocation::left:
        case TaskbarLocation::right:
            break;

        case TaskbarLocation::top:
            return StartMenuAlignment::top;

        case TaskbarLocation::bottom:
            return StartMenuAlignment::bottom;
    }

    if (adjustment != StartMenuAdjustment::full) {
        return std::nullopt;
    }

    return g_settings.startMenuAlignment;
}

void ApplyStyleClassicStartMenu(FrameworkElement content,
                                TaskbarLocation taskbarLocation,
                                HMONITOR monitor,
                                StartMenuAdjustment adjustment) {
    FrameworkElement startSizingFrame =
        FindChildByClassName(content, L"StartDocked.StartSizingFrame");
    if (!startSizingFrame) {
        Wh_Log(L"Failed to find StartDocked.StartSizingFrame");
        return;
    }

    bool adjustAnimation = adjustment == StartMenuAdjustment::full &&
                           g_settings.startMenuAnimationAdjust;
    if (adjustAnimation || g_startMenuAnimationAdjusted) {
        g_startMenuAnimationAdjusted = adjustAnimation;

        FrameworkElement child = startSizingFrame;
        if ((child = FindChildByClassName(
                 child, L"StartDocked.StartSizingFramePanel")) &&
            (child = FindChildByClassName(
                 child, L"Windows.UI.Xaml.Controls.ContentPresenter")) &&
            (child = FindChildByClassName(child,
                                          L"Windows.UI.Xaml.Controls.Frame")) &&
            (child = FindChildByClassName(
                 child, L"Windows.UI.Xaml.Controls.ContentPresenter")) &&
            (child =
                 FindChildByClassName(child, L"StartDocked.LauncherFrame"))) {
            auto launcherFrame = child;

            FrameworkElement rootGridContent = nullptr;
            if ((child = FindChildByName(launcherFrame, L"RootPanel")) &&
                (child = FindChildByName(child, L"RootGrid")) &&
                (child = FindChildByName(child, L"RootContent"))) {
                rootGridContent = child;
            } else if ((child = FindChildByName(launcherFrame, L"RootGrid")) &&
                       (child = FindChildByName(child, L"RootContent"))) {
                rootGridContent = child;
            }

            if (rootGridContent) {
                FrameworkElement rootGridShadow = nullptr;
                if ((child = FindChildByName(launcherFrame, L"RootPanel")) &&
                    (child = FindChildByName(child, L"RootGridDropShadow"))) {
                    rootGridShadow = child;
                } else if ((child = FindChildByClassName(
                                startSizingFrame,
                                L"StartDocked.StartSizingFramePanel")) &&
                           (child = FindChildByName(child, L"DropShadow"))) {
                    rootGridShadow = child;
                }

                double angle = 0;
                if (adjustAnimation) {
                    switch (taskbarLocation) {
                        case TaskbarLocation::left:
                            angle = 90;
                            break;

                        case TaskbarLocation::right:
                            angle = -90;
                            break;

                        case TaskbarLocation::top:
                        case TaskbarLocation::bottom:
                            break;
                    }
                }

                Media::RotateTransform transform;
                transform.Angle(angle);
                startSizingFrame.RenderTransform(transform);
                Media::RotateTransform transform2;
                transform2.Angle(-angle);
                rootGridContent.RenderTransform(transform2);
                if (rootGridShadow) {
                    Media::RotateTransform transform3;
                    transform3.Angle(-angle);
                    rootGridShadow.RenderTransform(transform3);
                }

                auto origin = adjustAnimation
                                  ? winrt::Windows::Foundation::Point{0.5, 0.5}
                                  : winrt::Windows::Foundation::Point{};
                startSizingFrame.RenderTransformOrigin(origin);
                rootGridContent.RenderTransformOrigin(origin);
                if (rootGridShadow) {
                    rootGridShadow.RenderTransformOrigin(origin);
                }
            }
        }
    }

    Wh_Log(L"Invalidating measure");
    startSizingFrame.InvalidateMeasure();

    if (adjustment == StartMenuAdjustment::none) {
        g_canvasTopOverride.Restore();
        g_canvasLeftOverride.Restore();
    } else {
        MONITORINFO monitorInfo{
            .cbSize = sizeof(MONITORINFO),
        };
        GetMonitorInfo(monitor, &monitorInfo);

        double canvasWidth = content.ActualWidth();
        double canvasHeight = content.ActualHeight();

        constexpr int kStartMenuMargin = 12;

        if (auto alignment =
                GetStartMenuVerticalAlignment(taskbarLocation, adjustment)) {
            double newTop;
            switch (*alignment) {
                case StartMenuAlignment::windowsDefault:
                case StartMenuAlignment::top:
                    newTop = kStartMenuMargin;
                    break;

                case StartMenuAlignment::center:
                    newTop =
                        (canvasHeight - startSizingFrame.ActualHeight()) / 2;
                    break;

                case StartMenuAlignment::bottom:
                    newTop = canvasHeight - startSizingFrame.ActualHeight() -
                             kStartMenuMargin;
                    break;
            }

            Wh_Log(L"Setting Canvas.Top to %f", newTop);
            g_canvasTopOverride.Set(startSizingFrame, newTop);
        } else {
            g_canvasTopOverride.Restore();
        }

        std::optional<double> newLeft;
        switch (taskbarLocation) {
            case TaskbarLocation::left:
                newLeft = kStartMenuMargin;
                break;

            case TaskbarLocation::right:
                newLeft = canvasWidth - startSizingFrame.ActualWidth() -
                          kStartMenuMargin;
                break;

            case TaskbarLocation::top:
            case TaskbarLocation::bottom:
                break;
        }

        if (newLeft) {
            Wh_Log(L"Setting Canvas.Left to %f", *newLeft);
            g_canvasLeftOverride.Set(startSizingFrame, *newLeft);
        } else {
            g_canvasLeftOverride.Restore();
        }

        // Subscribe to Canvas.Top and Canvas.Left property changes to apply
        // custom styles right when that happens. Without it, the start menu may
        // end up truncated. A simple reproduction is to open the start menu on
        // different monitors, each with a different resolution/DPI/taskbar
        // side.
        if (!g_startSizingFrameWeakRef.get()) {
            auto startSizingFrameDo = startSizingFrame.as<DependencyObject>();

            g_startSizingFrameWeakRef = startSizingFrameDo;

            g_canvasTopPropertyChangedToken =
                startSizingFrameDo.RegisterPropertyChangedCallback(
                    Controls::Canvas::TopProperty(),
                    [](DependencyObject sender, DependencyProperty property) {
                        double top = Controls::Canvas::GetTop(
                            sender.as<FrameworkElement>());
                        Wh_Log(L"Canvas.Top changed to %f", top);
                        if (!g_inApplyStyle) {
                            ApplyStyle();
                        }
                    });

            g_canvasLeftPropertyChangedToken =
                startSizingFrameDo.RegisterPropertyChangedCallback(
                    Controls::Canvas::LeftProperty(),
                    [](DependencyObject sender, DependencyProperty property) {
                        double left = Controls::Canvas::GetLeft(
                            sender.as<FrameworkElement>());
                        Wh_Log(L"Canvas.Left changed to %f", left);
                        if (!g_inApplyStyle) {
                            ApplyStyle();
                        }
                    });
        }
    }
}

void ApplyStyleRedesignedStartMenu(FrameworkElement content,
                                   TaskbarLocation taskbarLocation,
                                   StartMenuAdjustment adjustment) {
    if (adjustment == StartMenuAdjustment::none) {
        g_verticalAlignmentOverride.Restore();
        g_horizontalAlignmentOverride.Restore();
        g_marginOverride.Restore();
        return;
    }

    FrameworkElement frameRoot = FindChildByName(content, L"FrameRoot");
    if (!frameRoot) {
        Wh_Log(L"Failed to find Start menu frame root");
        return;
    }

    // Adjust the margin set by Windows.
    g_marginOverride.Restore();
    auto margin = frameRoot.Margin();

    if (auto alignment =
            GetStartMenuVerticalAlignment(taskbarLocation, adjustment)) {
        auto marginVertical = margin.Top + margin.Bottom;

        VerticalAlignment verticalAlignment;
        switch (*alignment) {
            case StartMenuAlignment::windowsDefault:
            case StartMenuAlignment::top:
                verticalAlignment = VerticalAlignment::Top;
                margin.Top = 0;
                margin.Bottom = marginVertical;
                break;

            case StartMenuAlignment::center:
                verticalAlignment = VerticalAlignment::Center;
                margin.Top = marginVertical / 2;
                margin.Bottom = marginVertical / 2;
                break;

            case StartMenuAlignment::bottom:
                verticalAlignment = VerticalAlignment::Bottom;
                margin.Top = marginVertical;
                margin.Bottom = 0;
                break;
        }

        g_verticalAlignmentOverride.Set(frameRoot, verticalAlignment);
    } else {
        g_verticalAlignmentOverride.Restore();
    }

    std::optional<HorizontalAlignment> horizontalAlignment;
    switch (taskbarLocation) {
        case TaskbarLocation::left:
            horizontalAlignment = HorizontalAlignment::Left;
            break;

        case TaskbarLocation::right:
            horizontalAlignment = HorizontalAlignment::Right;
            break;

        case TaskbarLocation::top:
        case TaskbarLocation::bottom:
            break;
    }

    if (horizontalAlignment) {
        margin.Left = 0;
        margin.Right = 0;
        g_horizontalAlignmentOverride.Set(frameRoot, *horizontalAlignment);
    } else {
        g_horizontalAlignmentOverride.Restore();
    }

    g_marginOverride.Set(frameRoot, margin);

    if (!g_frameRootWeakRef.get()) {
        auto frameRootDo = frameRoot.as<DependencyObject>();

        g_frameRootWeakRef = frameRootDo;

        g_verticalAlignmentPropertyChangedToken =
            frameRootDo.RegisterPropertyChangedCallback(
                FrameworkElement::VerticalAlignmentProperty(),
                [](DependencyObject sender, DependencyProperty property) {
                    auto alignment =
                        sender.as<FrameworkElement>().VerticalAlignment();
                    Wh_Log(L"FrameRoot VerticalAlignment changed to %d",
                           static_cast<int>(alignment));
                    if (!g_inApplyStyle) {
                        ApplyStyle();
                    }
                });

        g_horizontalAlignmentPropertyChangedToken =
            frameRootDo.RegisterPropertyChangedCallback(
                FrameworkElement::HorizontalAlignmentProperty(),
                [](DependencyObject sender, DependencyProperty property) {
                    auto alignment =
                        sender.as<FrameworkElement>().HorizontalAlignment();
                    Wh_Log(L"FrameRoot HorizontalAlignment changed to %d",
                           static_cast<int>(alignment));
                    if (!g_inApplyStyle) {
                        ApplyStyle();
                    }
                });
    }
}

StartMenuAdjustment GetStartMenuAdjustment(TaskbarLocation taskbarLocation) {
    if (g_unloading) {
        return StartMenuAdjustment::none;
    }

    if (g_settings.startMenuAlignment != StartMenuAlignment::windowsDefault) {
        return StartMenuAdjustment::full;
    }

    // The Windows default alignment leaves the Start menu to Windows with the
    // native vertical taskbar, and until explorer.exe determines whether it's
    // available. Windows places it for the primary taskbar location, so it's
    // moved on monitors with a different location.
    switch (GetNativeVerticalTaskbar()) {
        case NativeVerticalTaskbar::unknown:
            return StartMenuAdjustment::none;

        case NativeVerticalTaskbar::unavailable:
            return StartMenuAdjustment::full;

        case NativeVerticalTaskbar::available:
            return taskbarLocation == g_settings.taskbarLocation
                       ? StartMenuAdjustment::none
                       : StartMenuAdjustment::position;
    }

    return StartMenuAdjustment::none;
}

void ApplyStyle() {
    g_inApplyStyle = true;

    HWND coreWnd = GetCoreWnd();
    HMONITOR monitor = MonitorFromWindow(coreWnd, MONITOR_DEFAULTTONEAREST);

    Wh_Log(L"Applying Start menu style for monitor %p", monitor);

    TaskbarLocation taskbarLocation = GetTaskbarLocationForMonitor(monitor);
    StartMenuAdjustment adjustment = GetStartMenuAdjustment(taskbarLocation);

    auto window = Window::Current();
    FrameworkElement content = window.Content().as<FrameworkElement>();

    winrt::hstring contentClassName = winrt::get_class_name(content);
    Wh_Log(L"Start menu content class name: %s", contentClassName.c_str());

    if (contentClassName == L"Windows.UI.Xaml.Controls.Canvas") {
        ApplyStyleClassicStartMenu(content, taskbarLocation, monitor,
                                   adjustment);
    } else if (contentClassName == L"StartMenu.StartBlendedFlexFrame") {
        ApplyStyleRedesignedStartMenu(content, taskbarLocation, adjustment);
    } else {
        Wh_Log(L"Error: Unsupported Start menu content class name");
    }

    g_inApplyStyle = false;
}

void Init() {
    if (g_visibilityChangedToken) {
        return;
    }

    auto window = Window::Current();
    if (!window) {
        return;
    }

    g_visibilityChangedToken = window.VisibilityChanged(
        [](winrt::Windows::Foundation::IInspectable const& sender,
           winrt::Windows::UI::Core::VisibilityChangedEventArgs const& args) {
            Wh_Log(L"Window visibility changed: %d", args.Visible());
            if (args.Visible()) {
                ApplyStyle();
            }
        });

    ApplyStyle();
}

void Uninit() {
    if (!g_visibilityChangedToken) {
        return;
    }

    auto window = Window::Current();
    if (!window) {
        return;
    }

    window.VisibilityChanged(g_visibilityChangedToken);
    g_visibilityChangedToken = {};

    auto startSizingFrameDo = g_startSizingFrameWeakRef.get();
    if (startSizingFrameDo) {
        if (g_canvasTopPropertyChangedToken) {
            startSizingFrameDo.UnregisterPropertyChangedCallback(
                Controls::Canvas::TopProperty(),
                g_canvasTopPropertyChangedToken);
            g_canvasTopPropertyChangedToken = 0;
        }

        if (g_canvasLeftPropertyChangedToken) {
            startSizingFrameDo.UnregisterPropertyChangedCallback(
                Controls::Canvas::LeftProperty(),
                g_canvasLeftPropertyChangedToken);
            g_canvasLeftPropertyChangedToken = 0;
        }
    }

    g_startSizingFrameWeakRef = nullptr;

    auto frameRootDo = g_frameRootWeakRef.get();
    if (frameRootDo) {
        if (g_verticalAlignmentPropertyChangedToken) {
            frameRootDo.UnregisterPropertyChangedCallback(
                FrameworkElement::VerticalAlignmentProperty(),
                g_verticalAlignmentPropertyChangedToken);
            g_verticalAlignmentPropertyChangedToken = 0;
        }

        if (g_horizontalAlignmentPropertyChangedToken) {
            frameRootDo.UnregisterPropertyChangedCallback(
                FrameworkElement::HorizontalAlignmentProperty(),
                g_horizontalAlignmentPropertyChangedToken);
            g_horizontalAlignmentPropertyChangedToken = 0;
        }
    }

    g_frameRootWeakRef = nullptr;

    ApplyStyle();
}

void SettingsChanged() {
    ApplyStyle();
}

// The redesigned Start menu (StartMenu.dll) has entrance and dismiss
// animations for each taskbar edge. All of them get the edge from
// GetCurrentTaskbarEdge, which is replaced with the taskbar location of the
// Start menu monitor.
enum class StartMenuTaskbarEdge {
    left = 0,
    top = 1,
    right = 2,
    bottom = 3,
};

std::atomic<bool> g_startMenuDllHooked;

StartMenuTaskbarEdge GetStartMenuTaskbarEdge(StartMenuTaskbarEdge edge) {
    if (g_unloading) {
        return edge;
    }

    // The Start menu is left to Windows, see GetStartMenuAdjustment.
    if (g_settings.startMenuAlignment == StartMenuAlignment::windowsDefault &&
        GetNativeVerticalTaskbar() == NativeVerticalTaskbar::unknown) {
        return edge;
    }

    HMONITOR monitor =
        MonitorFromWindow(GetCoreWnd(), MONITOR_DEFAULTTONEAREST);
    switch (GetTaskbarLocationForMonitor(monitor)) {
        case TaskbarLocation::left:
            return StartMenuTaskbarEdge::left;
        case TaskbarLocation::right:
            return StartMenuTaskbarEdge::right;
        case TaskbarLocation::top:
            return StartMenuTaskbarEdge::top;
        case TaskbarLocation::bottom:
            return StartMenuTaskbarEdge::bottom;
    }

    return edge;
}

using StartBlendedFlexFrame_GetCurrentTaskbarEdge_t =
    StartMenuTaskbarEdge(WINAPI*)(void* pThis, StartMenuTaskbarEdge edge);
StartBlendedFlexFrame_GetCurrentTaskbarEdge_t
    StartBlendedFlexFrame_GetCurrentTaskbarEdge_Original;
StartMenuTaskbarEdge WINAPI
StartBlendedFlexFrame_GetCurrentTaskbarEdge_Hook(void* pThis,
                                                 StartMenuTaskbarEdge edge) {
    StartMenuTaskbarEdge ret =
        StartBlendedFlexFrame_GetCurrentTaskbarEdge_Original(pThis, edge);
    StartMenuTaskbarEdge newEdge = GetStartMenuTaskbarEdge(ret);
    Wh_Log(L"> %d->%d", static_cast<int>(ret), static_cast<int>(newEdge));
    return newEdge;
}

bool HookStartMenuDllSymbols(HMODULE module) {
    // StartMenu.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(private: enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge __cdecl winrt::StartMenu::implementation::StartBlendedFlexFrame::GetCurrentTaskbarEdge(enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge))"},
            &StartBlendedFlexFrame_GetCurrentTaskbarEdge_Original,
            StartBlendedFlexFrame_GetCurrentTaskbarEdge_Hook,
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

HMODULE GetStartMenuModuleHandle() {
    return GetModuleHandle(L"StartMenu.dll");
}

void HandleLoadedModuleIfStartMenu(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_startMenuDllHooked && GetStartMenuModuleHandle() == module &&
        !g_startMenuDllHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookStartMenuDllSymbols(module)) {
            Wh_ApplyHookOperations();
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
        HandleLoadedModuleIfStartMenu(module, lpLibFileName);
    }

    return module;
}

void HookStartMenuAnimation() {
    if (HMODULE startMenuModule = GetStartMenuModuleHandle()) {
        g_startMenuDllHooked = true;
        HookStartMenuDllSymbols(startMenuModule);
        return;
    }

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseLoadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
        kernelBaseModule, "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                   LoadLibraryExW_Hook,
                                   &LoadLibraryExW_Original);
}

using RoGetActivationFactory_t = decltype(&RoGetActivationFactory);
RoGetActivationFactory_t RoGetActivationFactory_Original;
HRESULT WINAPI RoGetActivationFactory_Hook(HSTRING activatableClassId,
                                           REFIID iid,
                                           void** factory) {
    thread_local static bool isInHook;

    if (isInHook) {
        return RoGetActivationFactory_Original(activatableClassId, iid,
                                               factory);
    }

    isInHook = true;

    if (wcscmp(WindowsGetStringRawBuffer(activatableClassId, nullptr),
               L"Windows.UI.Xaml.Hosting.XamlIsland") == 0) {
        try {
            Init();
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    HRESULT ret =
        RoGetActivationFactory_Original(activatableClassId, iid, factory);

    isInHook = false;

    return ret;
}

}  // namespace StartMenuUI

namespace CoreWindowUI {

// Windows positions the windows for the native vertical taskbar. They're also
// left alone until explorer.exe determines whether it's available.
bool ShouldAdjustCoreWindows() {
    return GetNativeVerticalTaskbar() == NativeVerticalTaskbar::unavailable;
}

bool IsTargetCoreWindow(HWND hWnd, int* extraXAdjustment) {
    DWORD threadId = 0;
    DWORD processId = 0;
    if (!hWnd || !(threadId = GetWindowThreadProcessId(hWnd, &processId)) ||
        processId != GetCurrentProcessId()) {
        return false;
    }

    WCHAR szClassName[32];
    if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
        return false;
    }

    if (g_target == Target::ShellHost) {
        if (_wcsicmp(szClassName, L"ControlCenterWindow") != 0) {
            return false;
        }
    } else {
        if (_wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") != 0) {
            return false;
        }
    }

    if (g_target == Target::ShellExperienceHost) {
        std::wstring threadDescription =
            GetThreadIdDescriptionAsString(threadId);

        Wh_Log(L"%s", threadDescription.c_str());

        if (threadDescription == L"QuickActions") {
            if (extraXAdjustment &&
                g_settings.taskbarLocation == TaskbarLocation::left) {
                *extraXAdjustment = MulDiv(-29, GetDpiForWindow(hWnd), 96);
            }
        } else {
            return false;
        }
    }

    return true;
}

std::vector<HWND> GetCoreWindows() {
    struct ENUM_WINDOWS_PARAM {
        std::vector<HWND>* hWnds;
    };

    std::vector<HWND> hWnds;
    ENUM_WINDOWS_PARAM param = {&hWnds};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            if (IsTargetCoreWindow(hWnd, nullptr)) {
                param.hWnds->push_back(hWnd);
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnds;
}

void AdjustCoreWindowSize(int x, int y, int* width, int* height) {
    return;
}

void AdjustCoreWindowPos(int* x, int* y, int width, int height) {
    RECT rc{
        .left = *x,
        .top = *y,
        .right = *x + width,
        .bottom = *y + height,
    };
    HMONITOR monitor = MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST);

    UINT monitorDpiX = 96;
    UINT monitorDpiY = 96;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);

    if (!GetMonitorRect(monitor, &rc)) {
        return;
    }

    if (g_unloading) {
        *x = rc.right - width;
        return;
    }

    int taskbarWidthScaled = MulDiv(g_settings.taskbarWidth, monitorDpiX, 96);

    switch (GetTaskbarLocationForMonitor(monitor)) {
        case TaskbarLocation::left:
            *x = rc.left + taskbarWidthScaled;
            break;

        case TaskbarLocation::right:
            *x = rc.right - width - taskbarWidthScaled;
            break;

        case TaskbarLocation::top:
        case TaskbarLocation::bottom:
            break;
    }
}

void ApplySettings() {
    if (!ShouldAdjustCoreWindows()) {
        return;
    }

    for (HWND hCoreWnd : GetCoreWindows()) {
        Wh_Log(L"Adjusting core window %08X", (DWORD)(ULONG_PTR)hCoreWnd);

        RECT rc;
        if (!GetWindowRect(hCoreWnd, &rc)) {
            continue;
        }

        int x = rc.left;
        int y = rc.top;
        int cx = rc.right - rc.left;
        int cy = rc.bottom - rc.top;

        AdjustCoreWindowSize(x, y, &cx, &cy);
        AdjustCoreWindowPos(&x, &y, cx, cy);

        SetWindowPos_Original(hCoreWnd, nullptr, x, y, cx, cy,
                              SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    auto original = [=]() {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    };

    int extraXAdjustment = 0;
    if (!ShouldAdjustCoreWindows() ||
        !IsTargetCoreWindow(hWnd, &extraXAdjustment)) {
        return original();
    }

    Wh_Log(L"%08X %08X", (DWORD)(ULONG_PTR)hWnd, uFlags);

    if ((uFlags & (SWP_NOSIZE | SWP_NOMOVE)) == (SWP_NOSIZE | SWP_NOMOVE)) {
        return original();
    }

    RECT rc{};
    GetWindowRect(hWnd, &rc);

    // SearchHost is being moved by explorer.exe, then the size is adjusted
    // by SearchHost itself. Make SearchHost adjust the position too. A
    // similar workaround is needed for other windows.
    if (uFlags & SWP_NOMOVE) {
        uFlags &= ~SWP_NOMOVE;
        X = rc.left;
        Y = rc.top;
    }

    int width;
    int height;
    if (uFlags & SWP_NOSIZE) {
        width = rc.right - rc.left;
        height = rc.bottom - rc.top;
        AdjustCoreWindowSize(X, Y, &width, &height);
    } else {
        AdjustCoreWindowSize(X, Y, &cx, &cy);
        width = cx;
        height = cy;
    }

    if (!(uFlags & SWP_NOMOVE)) {
        AdjustCoreWindowPos(&X, &Y, width, height);
    }

    X += extraXAdjustment;

    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

}  // namespace CoreWindowUI

void LoadSettings() {
    PCWSTR taskbarLocation = Wh_GetStringSetting(L"taskbarLocation");
    g_settings.taskbarLocation = TaskbarLocation::left;
    if (wcscmp(taskbarLocation, L"right") == 0) {
        g_settings.taskbarLocation = TaskbarLocation::right;
    }
    Wh_FreeStringSetting(taskbarLocation);

    PCWSTR taskbarLocationSecondary =
        Wh_GetStringSetting(L"taskbarLocationSecondary");
    g_settings.taskbarLocationSecondary = g_settings.taskbarLocation;
    if (wcscmp(taskbarLocationSecondary, L"left") == 0) {
        g_settings.taskbarLocationSecondary = TaskbarLocation::left;
    } else if (wcscmp(taskbarLocationSecondary, L"right") == 0) {
        g_settings.taskbarLocationSecondary = TaskbarLocation::right;
    } else if (wcscmp(taskbarLocationSecondary, L"top") == 0) {
        g_settings.taskbarLocationSecondary = TaskbarLocation::top;
    } else if (wcscmp(taskbarLocationSecondary, L"bottom") == 0) {
        g_settings.taskbarLocationSecondary = TaskbarLocation::bottom;
    }
    Wh_FreeStringSetting(taskbarLocationSecondary);

    g_settings.taskbarWidth = Wh_GetIntSetting(L"TaskbarWidth");
    if (g_settings.taskbarWidth < 8) {
        g_settings.taskbarWidth = 8;
    } else if (g_settings.taskbarWidth > 800) {
        g_settings.taskbarWidth = 800;
    }

    PCWSTR jumpListAlignment = Wh_GetStringSetting(L"jumpListAlignment");
    g_settings.jumpListAlignment = JumpListAlignment::top;
    if (wcscmp(jumpListAlignment, L"center") == 0) {
        g_settings.jumpListAlignment = JumpListAlignment::center;
    } else if (wcscmp(jumpListAlignment, L"bottom") == 0) {
        g_settings.jumpListAlignment = JumpListAlignment::bottom;
    }
    Wh_FreeStringSetting(jumpListAlignment);

    PCWSTR startMenuAlignment = Wh_GetStringSetting(L"startMenuAlignment");
    g_settings.startMenuAlignment = StartMenuAlignment::windowsDefault;
    if (wcscmp(startMenuAlignment, L"top") == 0) {
        g_settings.startMenuAlignment = StartMenuAlignment::top;
    } else if (wcscmp(startMenuAlignment, L"center") == 0) {
        g_settings.startMenuAlignment = StartMenuAlignment::center;
    } else if (wcscmp(startMenuAlignment, L"bottom") == 0) {
        g_settings.startMenuAlignment = StartMenuAlignment::bottom;
    }
    Wh_FreeStringSetting(startMenuAlignment);

    g_settings.startMenuAnimationAdjust =
        Wh_GetIntSetting(L"startMenuAnimationAdjust");

    g_settings.clockContainerHeight = Wh_GetIntSetting(L"clockContainerHeight");

    g_settings.useNativeTaskbar = Wh_GetIntSetting(L"useNativeTaskbar");
}

// Explorer destroys the secondary taskbars when it reads that the taskbar isn't
// shown on all displays, and creates them again when it reads that it is. The
// Settings app has it read the value with the same setting change.
void RecreateSecondaryTaskbars(HWND hTaskbarWnd) {
    if (!FindCurrentProcessWindow(L"Shell_SecondaryTrayWnd")) {
        return;
    }

    Wh_Log(L"Recreating secondary taskbars");

    g_hidingSecondaryTaskbars = true;
    SendMessage(hTaskbarWnd, WM_SETTINGCHANGE, 0, (LPARAM)L"TraySettings");

    // They might be destroyed asynchronously.
    for (int i = 0;
         i < 100 && FindCurrentProcessWindow(L"Shell_SecondaryTrayWnd"); i++) {
        Sleep(20);
    }

    g_hidingSecondaryTaskbars = false;
    SendMessage(hTaskbarWnd, WM_SETTINGCHANGE, 0, (LPARAM)L"TraySettings");
}

void ApplySettingsNative(HWND hTaskbarWnd) {
    RunFromWindowThread(
        hTaskbarWnd,
        [](PVOID) {
            try {
                UpdateNativeFrameWidths(g_nativeTaskbarFrames);
                UpdateNativeTaskListButtonFrameSizes();
                UpdateNativeSystemTrayFrameWidths();
                UpdateNativeTaskbarBackgrounds();
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }
        },
        nullptr);

    // Move the primary taskbar with the message the Settings app sends, which
    // also has the taskbar content read the location again.
    DWORD edge = g_unloading
                     ? GetStoredTaskbarLocation()
                     : TaskbarLocationToEdge(g_settings.taskbarLocation);
    SendMessage(hTaskbarWnd, 0x5CA, 6, edge);

    // Make the secondary taskbars reload their location.
    SendMessage(hTaskbarWnd, WM_SETTINGCHANGE, 0, (LPARAM)L"TraySettings");

    // Secondary taskbars only get a vertical layout when they're created. A
    // horizontal layout needs their settings to be identified, which also only
    // happens when they're created.
    TaskbarLocation taskbarLocationSecondary = GetTaskbarLocationSecondary();
    auto previousTaskbarLocationSecondary =
        SetSecondaryTaskbarsLocation(taskbarLocationSecondary);
    if (!g_unloading &&
        previousTaskbarLocationSecondary != taskbarLocationSecondary &&
        (IsHorizontalTaskbarLocation(taskbarLocationSecondary) ||
         (previousTaskbarLocationSecondary &&
          IsHorizontalTaskbarLocation(*previousTaskbarLocationSecondary)))) {
        RecreateSecondaryTaskbars(hTaskbarWnd);
    }
}

void ApplySettings(bool settingsChanged = false) {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return;
    }

    if (g_hasNativeVerticalTaskbar) {
        ApplySettingsNative(hTaskbarWnd);
        return;
    }

    g_applyingSettings = true;

    if (!settingsChanged) {
        g_pendingMeasureOverride = true;
    }

    // Trigger TrayUI::_HandleSettingChange.
    SendMessage(hTaskbarWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0);

    if (!settingsChanged) {
        // Wait for the change to apply.
        for (int i = 0; i < 100; i++) {
            if (!g_pendingMeasureOverride) {
                break;
            }

            Sleep(100);
        }
    }

    HWND hReBarWindow32 =
        FindWindowEx(hTaskbarWnd, nullptr, L"ReBarWindow32", nullptr);
    if (hReBarWindow32) {
        HWND hMSTaskSwWClass =
            FindWindowEx(hReBarWindow32, nullptr, L"MSTaskSwWClass", nullptr);
        if (hMSTaskSwWClass) {
            // Trigger CTaskBand::_HandleSyncDisplayChange.
            SendMessage(hMSTaskSwWClass, 0x452, 3, 0);
        }
    }

    // Calling CreateRectRgn posts window size change events which cause element
    // sizes and positions to be recalculated.
    EnumThreadWindows(
        GetWindowThreadProcessId(hTaskbarWnd, nullptr),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            if (IsTaskbarWindow(hWnd)) {
                SetWindowRgn(hWnd, nullptr, TRUE);
            }

            return TRUE;
        },
        0);

    g_applyingSettings = false;

    // Update the taskbar location that affects the jump list animations.
    auto monitorEnumProc = [hTaskbarWnd](HMONITOR hMonitor) -> BOOL {
        PostMessage(hTaskbarWnd, 0x5C3, ABE_BOTTOM, (WPARAM)hMonitor);
        return TRUE;
    };

    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hMonitor, HDC hdc, LPRECT lprcMonitor,
           LPARAM dwData) -> BOOL {
            auto& proc = *reinterpret_cast<decltype(monitorEnumProc)*>(dwData);
            return proc(hMonitor);
        },
        reinterpret_cast<LPARAM>(&monitorEnumProc));

    if (settingsChanged) {
        PostMessage(hTaskbarWnd, g_settingsChangedTaskbarMessage, 0, 0);
    }
}

bool HookSystemTraySymbolsNative(HMODULE module) {
    // SystemTray.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_SymbolAddress,
            nullptr,  // Hooked manually, we need the symbol address.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Width(double)const )"},
            &SystemTrayFrame_Width_Original,
            SystemTrayFrame_Width_Hook,
            true,  // Gone in SystemTray.dll 2609.4001.0.6000.
        },
        {
            {LR"(void __cdecl winrt::impl::consume_general<struct winrt::Windows::UI::Xaml::IFrameworkElement,struct winrt::SystemTray::SystemTrayFrame,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &>(struct winrt::SystemTray::SystemTrayFrame const *,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &))"},
            &SystemTrayFrame_SetDouble_Width_Original,
            SystemTrayFrame_SetDouble_Width_Hook,
            true,  // From SystemTray.dll 2609.4001.0.6000.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::UpdateLayoutState(void))"},
            &SystemTrayFrame_UpdateLayoutState_Original,
            SystemTrayFrame_UpdateLayoutState_Hook,
        },
        {
            {LR"(private: static void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::ConfigureWrapGridColumns(struct winrt::Windows::UI::Xaml::DependencyObject const &,unsigned int,double))"},
            &SystemTrayFrame_ConfigureWrapGridColumns_Original,
            SystemTrayFrame_ConfigureWrapGridColumns_Hook,
        },
        {
            {LR"(private: static void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::ApplyPositionAwareHorizontalPadding(struct winrt::Windows::UI::Xaml::Controls::ItemsControl const &,unsigned int))"},
            &SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Original,
            SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Hook,
            true,  // Only affects the icon edge insets.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings5<struct winrt::WindowsUdk::UI::Shell::TaskbarSettings>::GroupingMode(void)const )"},
            &TaskbarSettings_GroupingMode_Original,
            TaskbarSettings_GroupingMode_Hook,
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    if (!SystemTrayFrame_Width_Original &&
        !SystemTrayFrame_SetDouble_Width_Original) {
        Wh_Log(L"Error: Missing system tray frame width setter");
        return false;
    }

    if (SystemTrayController_UpdateFrameSize_SymbolAddress) {
        WindhawkUtils::SetFunctionHook(
            SystemTrayController_UpdateFrameSize_SymbolAddress,
            SystemTrayController_UpdateFrameSize_Hook,
            &SystemTrayController_UpdateFrameSize_Original);
    }

    return true;
}

bool HookSystemTraySymbols(HMODULE module) {
    if (g_hasNativeVerticalTaskbar) {
        return HookSystemTraySymbolsNative(module);
    }

    // SystemTray.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTrayController_GetFrameSize_Original,
            SystemTrayController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2, inlined sometimes.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTraySecondaryController_GetFrameSize_Original,
            SystemTraySecondaryController_GetFrameSize_Hook,
            true,  // Missing in very old build (end of 2023).
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_SymbolAddress,
            nullptr,  // Hooked manually, we need the symbol address.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Height(double)const )"},
            &SystemTrayFrame_Height_Original,
            SystemTrayFrame_Height_Hook,
            true,  // Gone in SystemTray.dll 2609.4001.0.6000.
        },
        {
            {LR"(void __cdecl winrt::impl::consume_general<struct winrt::Windows::UI::Xaml::IFrameworkElement,struct winrt::SystemTray::SystemTrayFrame,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &>(struct winrt::SystemTray::SystemTrayFrame const *,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &))"},
            &SystemTrayFrame_SetDouble_Height_Original,
            SystemTrayFrame_SetDouble_Height_Hook,
            true,  // From SystemTray.dll 2609.4001.0.6000.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
        },
        {
            {LR"(public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void))"},
            &IconView_IconView_Original,
            IconView_IconView_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))"},
            &DateTimeIconContent_OnApplyTemplate_Original,
            DateTimeIconContent_OnApplyTemplate_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::CopilotIcon::UpdateVisualStates(void))"},
            &CopilotIcon_UpdateVisualStates_Original,
            CopilotIcon_UpdateVisualStates_Hook,
            true,  // Removed in insider builds around KB5046756.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::CopilotIcon::ToggleEdgeCopilot(void))"},
            &CopilotIcon_ToggleEdgeCopilot_Original,
            CopilotIcon_ToggleEdgeCopilot_Hook,
            true,  // Removed in insider builds around KB5046756.
        },
        {
            {LR"(private: struct winrt::Windows::Foundation::Point __cdecl winrt::SystemTray::implementation::NotificationAreaIconsDataModel::GetInvocationPointRelativeToScreen(struct winrt::Windows::Foundation::Point const &))"},
            &NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Original,
            NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Hook,
        },
        {
            {LR"(private: struct tagPOINT __cdecl winrt::SystemTray::implementation::DragDropManager::ElementPointToScreenPoint(struct winrt::SystemTray::implementation::NotifyIconView const &,struct HWND__ *,struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))"},
            &DragDropManager_ElementPointToScreenPoint_Original,
            DragDropManager_ElementPointToScreenPoint_Hook,
        },
        {
            {LR"(private: struct tagRECT __cdecl winrt::SystemTray::implementation::DragDropManager::ScreenRectForElement(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct HWND__ *))"},
            &DragDropManager_ScreenRectForElement_Original,
            DragDropManager_ScreenRectForElement_Hook,
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    if (!SystemTrayFrame_Height_Original &&
        !SystemTrayFrame_SetDouble_Height_Original) {
        Wh_Log(L"Error: Missing system tray frame height setter");
        return false;
    }

    if (SystemTrayController_UpdateFrameSize_SymbolAddress) {
        WindhawkUtils::SetFunctionHook(
            SystemTrayController_UpdateFrameSize_SymbolAddress,
            SystemTrayController_UpdateFrameSize_Hook,
            &SystemTrayController_UpdateFrameSize_Original);
    }

    return true;
}

bool HookTaskbarViewDllSymbolsNative(HMODULE module) {
    // Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnGroupingModeChanged(void))"},
            &TaskbarController_OnGroupingModeChanged_Original,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::UpdateFrameHeight(void))"},
            &TaskbarController_UpdateFrameHeight_Original,
            TaskbarController_UpdateFrameHeight_Hook,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::TaskbarFrameSize(double))"},
            &TaskListButton_TaskbarFrameSize_Original,
            TaskListButton_TaskbarFrameSize_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
            &TaskListButton_UpdateVisualStates_Original,
            TaskListButton_UpdateVisualStates_Hook,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskbarBackground::Location(enum winrt::WindowsUdk::UI::Shell::TaskbarLocation))"},
            &TaskbarBackground_Location_Original,
            TaskbarBackground_Location_Hook,
            true,  // Inlined in newer Windows 11 builds.
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

bool HookTaskbarViewDllSymbols(HMODULE module,
                               bool hookSystemTraySymbolsInline) {
    if (g_hasNativeVerticalTaskbar) {
        return HookTaskbarViewDllSymbolsNative(module);
    }

    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] =  //
        {
            {
                {LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )"},
                &ResourceDictionary_Lookup_Original,
                ResourceDictionary_Lookup_Hook,
            },
            {
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                &TaskbarConfiguration_GetFrameSize_Original,
                TaskbarConfiguration_GetFrameSize_Hook,
            },
#ifdef _M_ARM64
            // In ARM64, the TaskbarConfiguration::GetFrameSize function is
            // inlined. As a workaround, hook
            // TaskbarConfiguration::UpdateFrameSize which its inlined in and do
            // some ugly assembly tinkering.
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::UpdateFrameSize(void))"},
                &TaskbarConfiguration_UpdateFrameSize_SymbolAddress,
                nullptr,  // Hooked manually, we need the symbol address.
            },
            {
                {LR"(public: void __cdecl winrt::event<struct winrt::delegate<> >::operator()<>(void))"},
                &Event_operator_call_Original,
                Event_operator_call_Hook,
            },
#endif
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnGroupingModeChanged(void))"},
                &TaskbarController_OnGroupingModeChanged_Original,
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::UpdateFrameHeight(void))"},
                &TaskbarController_UpdateFrameHeight_Original,
                TaskbarController_UpdateFrameHeight_Hook,
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
                &TaskbarFrame_MeasureOverride_Original,
                TaskbarFrame_MeasureOverride_Hook,
            },
            {
                {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::AugmentedEntryPointButton::UpdateButtonPadding(void))"},
                &AugmentedEntryPointButton_UpdateButtonPadding_Original,
                AugmentedEntryPointButton_UpdateButtonPadding_Hook,
            },
            {
                {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Windows::UI::Xaml::Controls::Primitives::RepeatButton>::Width(double)const )"},
                &RepeatButton_Width_Original,
                RepeatButton_Width_Hook,
                true,  // Replaced by consume_general in Taskbar.View.dll 2609.
            },
            {
                {LR"(void __cdecl winrt::impl::consume_general<struct winrt::Windows::UI::Xaml::IFrameworkElement,struct winrt::Windows::UI::Xaml::Controls::Primitives::RepeatButton,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &>(struct winrt::Windows::UI::Xaml::Controls::Primitives::RepeatButton const *,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &))"},
                &RepeatButton_SetDouble_Original,
                RepeatButton_SetDouble_Hook,
                true,  // From Taskbar.View.dll 2609.10000.100.6000.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
                &TaskListButton_UpdateVisualStates_Original,
                TaskListButton_UpdateVisualStates_Hook,
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateBadge(void))"},
                &TaskListButton_UpdateBadge_Original,
                TaskListButton_UpdateBadge_Hook,
            },
            {
                {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateVisualStates(void))"},
                &ExperienceToggleButton_UpdateVisualStates_Original,
                ExperienceToggleButton_UpdateVisualStates_Hook,
            },
            {
                {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::SearchBoxButton::UpdateVisualStates(void))"},
                &SearchBoxButton_UpdateVisualStates_Original,
                SearchBoxButton_UpdateVisualStates_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::OverflowFlyoutList::OnApplyTemplate(void))"},
                &OverflowFlyoutList_OnApplyTemplate_Original,
                OverflowFlyoutList_OnApplyTemplate_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::OverflowFlyoutModel::Show(void))"},
                &OverflowFlyoutModel_Show_Original,
                OverflowFlyoutModel_Show_Hook,
                true,  // Missing in newer Windows 11 builds.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::FlyoutFrame::UpdateFlyoutPosition(void))"},
                &FlyoutFrame_UpdateFlyoutPosition_Original,
                FlyoutFrame_UpdateFlyoutPosition_Hook,
                true,  // New XAML thumbnails, enabled in late Windows 11 24H2.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::UpdateFlyoutWindowPosition(void))"},
                &HoverFlyoutController_UpdateFlyoutWindowPosition_Original,
                HoverFlyoutController_UpdateFlyoutWindowPosition_Hook,
                true,  // New XAML thumbnails, enabled in late Windows 11 24H2.
            },
    };

    // On older Taskbar.View.dll versions (before the SystemTray types moved out
    // into SystemTray.dll), these SystemTray symbols live in Taskbar.View.dll
    // itself, so include them in the same hook batch when
    // hookSystemTraySymbolsInline is set.

    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooksSystemTray[] = {
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTrayController_GetFrameSize_Original,
            SystemTrayController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2, inlined sometimes.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTraySecondaryController_GetFrameSize_Original,
            SystemTraySecondaryController_GetFrameSize_Hook,
            true,  // Missing in very old build (end of 2023).
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_SymbolAddress,
            nullptr,  // Hooked manually, we need the symbol address.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Height(double)const )"},
            &SystemTrayFrame_Height_Original,
            SystemTrayFrame_Height_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
        },
        {
            {LR"(public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void))"},
            &IconView_IconView_Original,
            IconView_IconView_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))"},
            &DateTimeIconContent_OnApplyTemplate_Original,
            DateTimeIconContent_OnApplyTemplate_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::CopilotIcon::UpdateVisualStates(void))"},
            &CopilotIcon_UpdateVisualStates_Original,
            CopilotIcon_UpdateVisualStates_Hook,
            true,  // Removed in insider builds around KB5046756.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::CopilotIcon::ToggleEdgeCopilot(void))"},
            &CopilotIcon_ToggleEdgeCopilot_Original,
            CopilotIcon_ToggleEdgeCopilot_Hook,
            true,  // Removed in insider builds around KB5046756.
        },
        {
            {LR"(private: struct winrt::Windows::Foundation::Point __cdecl winrt::SystemTray::implementation::NotificationAreaIconsDataModel::GetInvocationPointRelativeToScreen(struct winrt::Windows::Foundation::Point const &))"},
            &NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Original,
            NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Hook,
        },
        {
            {LR"(private: struct tagPOINT __cdecl winrt::SystemTray::implementation::DragDropManager::ElementPointToScreenPoint(struct winrt::SystemTray::implementation::NotifyIconView const &,struct HWND__ *,struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))"},
            &DragDropManager_ElementPointToScreenPoint_Original,
            DragDropManager_ElementPointToScreenPoint_Hook,
        },
        {
            {LR"(private: struct tagRECT __cdecl winrt::SystemTray::implementation::DragDropManager::ScreenRectForElement(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct HWND__ *))"},
            &DragDropManager_ScreenRectForElement_Original,
            DragDropManager_ScreenRectForElement_Hook,
        },
    };

    // Alias for the extract_mod_symbols.py script.
    using COMBINED_SH = WindhawkUtils::SYMBOL_HOOK;
    COMBINED_SH allHooks[  //
        ARRAYSIZE(symbolHooks) + ARRAYSIZE(symbolHooksSystemTray)];
    int index = 0;

    for (auto& hook : symbolHooks) {
        allHooks[index++] = std::move(hook);
    }

    if (hookSystemTraySymbolsInline) {
        for (auto& hook : symbolHooksSystemTray) {
            allHooks[index++] = std::move(hook);
        }
    }

    if (!HookSymbols(module, allHooks, index)) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    if (!RepeatButton_Width_Original && !RepeatButton_SetDouble_Original) {
        Wh_Log(L"Error: Missing repeat button width setter");
        return false;
    }

#ifdef _M_ARM64
    if (TaskbarConfiguration_UpdateFrameSize_SymbolAddress) {
        WindhawkUtils::SetFunctionHook(
            TaskbarConfiguration_UpdateFrameSize_SymbolAddress,
            TaskbarConfiguration_UpdateFrameSize_Hook,
            &TaskbarConfiguration_UpdateFrameSize_Original);
    }
#endif

    if (hookSystemTraySymbolsInline &&
        SystemTrayController_UpdateFrameSize_SymbolAddress) {
        WindhawkUtils::SetFunctionHook(
            SystemTrayController_UpdateFrameSize_SymbolAddress,
            SystemTrayController_UpdateFrameSize_Hook,
            &SystemTrayController_UpdateFrameSize_Original);
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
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
            // Starting with Taskbar.View.dll 2604.8002.200.6000, the SystemTray
            // types moved out of Taskbar.View.dll into SystemTray.dll, so don't
            // treat Taskbar.View.dll as the host at this version and above.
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

void HandleLoadedModuleIfSystemTrayOrTaskbarView(HMODULE module,
                                                 LPCWSTR lpLibFileName) {
    // SystemTray.dll - skipped here when the resolved module is actually an
    // older Taskbar.View.dll (the block below hooks both in a single batch).
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        module != GetTaskbarViewModuleHandle() &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSystemTraySymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }

    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        // If SystemTray.dll wasn't loaded above and this Taskbar.View.dll is an
        // older version that hosts SystemTray symbols inline, hook them in the
        // same batch.
        bool hookSystemTraySymbolsInline =
            !g_systemTrayModuleHooked &&
            GetSystemTrayModuleHandle() == module &&
            !g_systemTrayModuleHooked.exchange(true);

        if (HookTaskbarViewDllSymbols(module, hookSystemTraySymbolsInline)) {
            Wh_ApplyHookOperations();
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
        HandleLoadedModuleIfSystemTrayOrTaskbarView(module, lpLibFileName);
    }

    return module;
}

void* wil_Feature_59213768_GetImpl_impl;

using WilFeatureImpl_IsEnabled_t = bool(WINAPI*)(void* pThis,
                                                 int reportingKind);
WilFeatureImpl_IsEnabled_t WilFeatureImpl_59213768_IsEnabled;

void* TrayUI_VerifySize_WithoutMonitor;
void* TrayUI__HandleSizing_WithoutMonitor;

bool IsNativeVerticalTaskbarEnabled() {
    if (wil_Feature_59213768_GetImpl_impl &&
        WilFeatureImpl_59213768_IsEnabled) {
        constexpr int kReportingKindNone = 0;
        return WilFeatureImpl_59213768_IsEnabled(
            wil_Feature_59213768_GetImpl_impl, kReportingKindNone);
    }

    // The feature added a monitor parameter to these functions, so builds
    // without the flag and without the old overloads always have the feature.
    return !TrayUI_VerifySize_WithoutMonitor &&
           !TrayUI__HandleSizing_WithoutMonitor;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    // Hooks for both taskbar implementations are set, since the symbols of the
    // module are looked up in a single call. Hooks that would change the other
    // implementation pass through for it.
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] =  //
        {
            {
                {LR"(public: virtual bool __cdecl IconContainer::IsStorageRecreationRequired(class CCoSimpleArray<unsigned int,4294967294,class CSimpleArrayStandardCompareHelper<unsigned int> > const &,enum IconContainerFlags))"},
                &IconContainer_IsStorageRecreationRequired_Original,
                IconContainer_IsStorageRecreationRequired_Hook,
            },
            {
                {LR"(public: virtual void __cdecl TrayUI::GetMinSize(struct HMONITOR__ *,struct tagSIZE *))"},
                &TrayUI_GetMinSize_Original,
                TrayUI_GetMinSize_Hook,
            },
            {
                {LR"(public: virtual bool __cdecl TrayUI::GetStuckRectForMonitor(struct HMONITOR__ *,struct tagRECT *))"},
                &TrayUI_GetStuckRectForMonitor_Original,
            },
            {
                {LR"(public: void __cdecl TrayUI::_StuckTrayChange(void))"},
                &TrayUI__StuckTrayChange_Original,
            },
            {
                {LR"(public: void __cdecl TrayUI::_HandleSettingChange(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
                &TrayUI__HandleSettingChange_Original,
                TrayUI__HandleSettingChange_Hook,
            },
            {
                {LR"(public: virtual unsigned int __cdecl TrayUI::GetDockedRect(struct tagRECT *,int))"},
                &TrayUI_GetDockedRect_Original,
                TrayUI_GetDockedRect_Hook,
            },
            {
                {LR"(public: virtual void __cdecl TrayUI::MakeStuckRect(struct tagRECT *,struct tagRECT const *,struct tagSIZE,unsigned int))"},
                &TrayUI_MakeStuckRect_Original,
                TrayUI_MakeStuckRect_Hook,
            },
            {
                {LR"(public: virtual void __cdecl TrayUI::GetStuckInfo(struct tagRECT *,unsigned int *))"},
                &TrayUI_GetStuckInfo_Original,
                TrayUI_GetStuckInfo_Hook,
            },
            {
                {LR"(public: virtual __int64 __cdecl TrayUI::WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64,bool *))"},
                &TrayUI_WndProc_Original,
                TrayUI_WndProc_Hook,
            },
            {
                {LR"(private: virtual __int64 __cdecl CSecondaryTray::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
                &CSecondaryTray_v_WndProc_Original,
                CSecondaryTray_v_WndProc_Hook,
            },
            {
                {LR"(private: void __cdecl CSecondaryTray::_ComputeHiddenRect(struct tagRECT *))"},
                &CSecondaryTray__ComputeHiddenRect_Original,
                CSecondaryTray__ComputeHiddenRect_Hook,
                true,  // Only needed for auto-hide on secondary monitors.
            },
            {
                {LR"(protected: long __cdecl CTaskListWnd::_ComputeJumpViewPosition(struct ITaskBtnGroup *,int,struct Windows::Foundation::Point &,enum Windows::UI::Xaml::HorizontalAlignment &,enum Windows::UI::Xaml::VerticalAlignment &)const )"},
                &CTaskListWnd_ComputeJumpViewPosition_Original,
                CTaskListWnd_ComputeJumpViewPosition_Hook,
            },
            {
                {LR"(public: virtual int __cdecl CTaskListThumbnailWnd::DisplayUI(struct ITaskBtnGroup *,struct ITaskItem *,struct ITaskItem *,unsigned long))"},
                &CTaskListThumbnailWnd_DisplayUI_Original,
                CTaskListThumbnailWnd_DisplayUI_Hook,
                true,  // Classic thumbnails, removed in or
                       // near 10.0.26100.8491.
            },
            {
                {LR"(public: virtual void __cdecl CTaskListThumbnailWnd::LayoutThumbnails(void))"},
                &CTaskListThumbnailWnd_LayoutThumbnails_Original,
                CTaskListThumbnailWnd_LayoutThumbnails_Hook,
                true,  // Classic thumbnails, removed in or
                       // near 10.0.26100.8491.
            },
            {
                {LR"(public: __cdecl winrt::Windows::Internal::Shell::XamlExplorerHost::XamlExplorerHostWindow::XamlExplorerHostWindow(unsigned int,struct winrt::Windows::Foundation::Rect const &,unsigned int))"},
                &XamlExplorerHostWindow_XamlExplorerHostWindow_Original,
                XamlExplorerHostWindow_XamlExplorerHostWindow_Hook,
                true,  // Inlined and no longer needed in or
                       // near 10.0.26100.8491.
            },
            {
                {
                    LR"(class wil::details::FeatureImpl<struct __WilFeatureTraits_Feature_59213768> `private: static class wil::details::FeatureImpl<struct __WilFeatureTraits_Feature_59213768> & __cdecl wil::Feature<struct __WilFeatureTraits_Feature_59213768>::GetImpl(void)'::`2'::impl)",
                    LR"(class wil::details::FeatureImpl<struct __WilExternalFeatureTraits_Feature_59213768> `private: static class wil::details::FeatureImpl<struct __WilExternalFeatureTraits_Feature_59213768> & __cdecl wil::Feature<struct __WilExternalFeatureTraits_Feature_59213768>::GetImpl(void)'::`2'::impl)",
                },
                &wil_Feature_59213768_GetImpl_impl,
                nullptr,
                true,
            },
            {
                {
                    LR"(public: bool __cdecl wil::details::FeatureImpl<struct __WilFeatureTraits_Feature_59213768>::__private_IsEnabled(enum wil::ReportingKind))",
                    LR"(public: bool __cdecl wil::details::FeatureImpl<struct __WilExternalFeatureTraits_Feature_59213768>::__private_IsEnabled(enum wil::ReportingKind))",
                },
                &WilFeatureImpl_59213768_IsEnabled,
                nullptr,
                true,
            },
            {
                {LR"(public: virtual void __cdecl TrayUI::VerifySize(bool,bool))"},
                &TrayUI_VerifySize_WithoutMonitor,
                nullptr,
                true,  // Only in builds from before the native vertical
                       // taskbar.
            },
            {
                {LR"(public: int __cdecl TrayUI::_HandleSizing(unsigned __int64,struct tagRECT *,unsigned int,bool))"},
                &TrayUI__HandleSizing_WithoutMonitor,
                nullptr,
                true,  // Only in builds from before the native vertical
                       // taskbar.
            },
            {
                {LR"(public: void __cdecl TrayUI::_GetSaveStateAndInitRects(void))"},
                &TrayUI__GetSaveStateAndInitRects_Original,
                TrayUI__GetSaveStateAndInitRects_Hook,
                true,  // Only needed for the native vertical taskbar.
            },
            {
                {LR"(private: long __cdecl CSecondaryTray::_LoadSettings(void))"},
                &CSecondaryTray__LoadSettings_Original,
                CSecondaryTray__LoadSettings_Hook,
                true,  // Only needed for the native vertical taskbar.
            },
            {
                {LR"(public: enum winrt::WindowsUdk::UI::Shell::TaskbarLocation __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings::Location(void))"},
                &TaskbarSettings_Location_Original,
                TaskbarSettings_Location_Hook,
                true,  // Only needed for the native vertical taskbar.
            },
            {
                {LR"(public: __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings::TaskbarSettings(struct ITrayComponentHost *,struct ITaskListWndSite *))"},
                &TaskbarSettings_TaskbarSettings_Original,
                TaskbarSettings_TaskbarSettings_Hook,
                true,  // Only needed for the native vertical taskbar.
            },
            {
                {LR"(public: bool __cdecl wil::details::FeatureImpl<struct __WilFeatureTraits_Feature_61970341>::__private_IsEnabled(void))"},
                &WilFeatureImpl_61970341_IsEnabled_Original,
                WilFeatureImpl_61970341_IsEnabled_Hook,
                true,  // Only needed for auto-hide with the native vertical
                       // taskbar.
            },
            {
                {LR"(struct tagRECT __cdecl ToRawPixelsInDesktopCoordinates(struct winrt::Windows::Foundation::Rect const &,unsigned int,struct HWND__ *))"},
                &ToRawPixelsInDesktopCoordinates_Original,
                ToRawPixelsInDesktopCoordinates_Hook,
                true,  // Only used for the native jump list alignment.
            },
    };

    if (!HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    g_hasNativeVerticalTaskbar = IsNativeVerticalTaskbarEnabled();
    Wh_Log(L"Native vertical taskbar: %d", g_hasNativeVerticalTaskbar);

    if (g_hasNativeVerticalTaskbar && !g_settings.useNativeTaskbar) {
        Wh_Log(L"Not using native vertical taskbar due to settings");
        g_hasNativeVerticalTaskbar = false;
    }

    if (g_hasNativeVerticalTaskbar &&
        (!TrayUI__GetSaveStateAndInitRects_Original ||
         !CSecondaryTray__LoadSettings_Original ||
         !TaskbarSettings_Location_Original)) {
        Wh_Log(L"Error: Missing native vertical taskbar symbols");
        return false;
    }

    if (g_sessionNativeVerticalTaskbar) {
        *g_sessionNativeVerticalTaskbar =
            g_hasNativeVerticalTaskbar ? NativeVerticalTaskbar::available
                                       : NativeVerticalTaskbar::unavailable;
    }

    return true;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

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
                if (_wcsicmp(moduleFileName, L"StartMenuExperienceHost.exe") ==
                    0) {
                    g_target = Target::StartMenuExperienceHost;
                } else if (_wcsicmp(moduleFileName,
                                    L"ShellExperienceHost.exe") == 0) {
                    g_target = Target::ShellExperienceHost;
                } else if (_wcsicmp(moduleFileName, L"ShellHost.exe") == 0) {
                    g_target = Target::ShellHost;
                }
            } else {
                Wh_Log(L"GetModuleFileName returned an unsupported path");
                return FALSE;
            }
            break;
    }

    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId < ARRAYSIZE(g_nativeVerticalTaskbar)) {
        g_sessionNativeVerticalTaskbar = &g_nativeVerticalTaskbar[sessionId];
    } else {
        Wh_Log(L"No shared native vertical taskbar state for this session");
    }

    if (g_target == Target::StartMenuExperienceHost) {
        HMODULE winrtModule =
            GetModuleHandle(L"api-ms-win-core-winrt-l1-1-0.dll");
        auto pRoGetActivationFactory =
            (decltype(&RoGetActivationFactory))GetProcAddress(
                winrtModule, "RoGetActivationFactory");
        WindhawkUtils::SetFunctionHook(
            pRoGetActivationFactory, StartMenuUI::RoGetActivationFactory_Hook,
            &StartMenuUI::RoGetActivationFactory_Original);

        StartMenuUI::HookStartMenuAnimation();

        return TRUE;
    }

    if (g_target == Target::ShellExperienceHost ||
        g_target == Target::ShellHost) {
        WindhawkUtils::SetFunctionHook(SetWindowPos,
                                       CoreWindowUI::SetWindowPos_Hook,
                                       &SetWindowPos_Original);
        HookRegGetValueW();
        return TRUE;
    }

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        // For older Taskbar.View.dll builds the resolved module is the same
        // Taskbar.View.dll handle - in that case, defer hooking SystemTray
        // symbols until HookTaskbarViewDllSymbols runs below so it can do them
        // in a single HookSymbols batch.
        if (systemTrayModule != GetTaskbarViewModuleHandle()) {
            g_systemTrayModuleHooked = true;
            if (!HookSystemTraySymbols(systemTrayModule)) {
                return FALSE;
            }
        }
    }

    bool delayLoadingNeeded = false;

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        bool hookSystemTraySymbolsInline =
            !g_systemTrayModuleHooked &&
            GetSystemTrayModuleHandle() == taskbarViewModule;
        if (hookSystemTraySymbolsInline) {
            g_systemTrayModuleHooked = true;
        }
        if (!HookTaskbarViewDllSymbols(taskbarViewModule,
                                       hookSystemTraySymbolsInline)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Taskbar view module not loaded yet");
        delayLoadingNeeded = true;
    }

    // SystemTray.dll may load after Taskbar.View.dll on newer Windows 11
    // builds, so make sure the LoadLibraryExW hook is installed to catch it.
    if (!g_systemTrayModuleHooked) {
        delayLoadingNeeded = true;
    }

    if (delayLoadingNeeded) {
        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    if (g_hasNativeVerticalTaskbar) {
        HookRegGetValueW();
    } else {
        if (HMODULE user32Module = LoadLibraryEx(
                L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
            pGetWindowBand =
                (GetWindowBand_t)GetProcAddress(user32Module, "GetWindowBand");
        }

        WindhawkUtils::SetFunctionHook(GetWindowRect, GetWindowRect_Hook,
                                       &GetWindowRect_Original);

        WindhawkUtils::SetFunctionHook(MoveWindow, MoveWindow_Hook,
                                       &MoveWindow_Original);

        WindhawkUtils::SetFunctionHook(MapWindowPoints, MapWindowPoints_Hook,
                                       &MapWindowPoints_Original);
    }

    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                   &SetWindowPos_Original);

    HMODULE dwmapiModule =
        LoadLibraryEx(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (dwmapiModule) {
        auto pDwmSetWindowAttribute =
            (decltype(&DwmSetWindowAttribute))GetProcAddress(
                dwmapiModule, "DwmSetWindowAttribute");
        if (pDwmSetWindowAttribute) {
            WindhawkUtils::SetFunctionHook(pDwmSetWindowAttribute,
                                           DwmSetWindowAttribute_Hook,
                                           &DwmSetWindowAttribute_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_target == Target::Explorer) {
        if (!g_systemTrayModuleHooked) {
            if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
                if (systemTrayModule != GetTaskbarViewModuleHandle() &&
                    !g_systemTrayModuleHooked.exchange(true)) {
                    Wh_Log(L"Got system tray module");

                    if (HookSystemTraySymbols(systemTrayModule)) {
                        Wh_ApplyHookOperations();
                    }
                }
            }
        }

        if (!g_taskbarViewDllLoaded) {
            if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
                if (!g_taskbarViewDllLoaded.exchange(true)) {
                    Wh_Log(L"Got Taskbar.View.dll");

                    bool hookSystemTraySymbolsInline =
                        !g_systemTrayModuleHooked &&
                        GetSystemTrayModuleHandle() == taskbarViewModule &&
                        !g_systemTrayModuleHooked.exchange(true);

                    if (HookTaskbarViewDllSymbols(
                            taskbarViewModule, hookSystemTraySymbolsInline)) {
                        Wh_ApplyHookOperations();
                    }
                }
            }
        }

        ApplySettings();
    } else if (g_target == Target::StartMenuExperienceHost) {
        if (HMODULE startMenuModule = StartMenuUI::GetStartMenuModuleHandle()) {
            StartMenuUI::HandleLoadedModuleIfStartMenu(startMenuModule,
                                                       L"StartMenu.dll");
        }

        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Initializing - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::Init(); }, nullptr);
        }
    } else if (g_target == Target::ShellExperienceHost ||
               g_target == Target::ShellHost) {
        CoreWindowUI::ApplySettings();
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    if (g_target == Target::Explorer) {
        // Restore notification center x position.
        if (g_notificationCenterWnd) {
            HMONITOR monitor = MonitorFromWindow(g_notificationCenterWnd,
                                                 MONITOR_DEFAULTTONEAREST);

            MONITORINFO monitorInfo{
                .cbSize = sizeof(MONITORINFO),
            };
            GetMonitorInfo(monitor, &monitorInfo);

            RECT rect;
            if (GetWindowRect(g_notificationCenterWnd, &rect) &&
                rect.right != monitorInfo.rcWork.right) {
                int cx = rect.right - rect.left;
                int cy = rect.bottom - rect.top;
                int x = monitorInfo.rcWork.right - cx;
                int y = rect.top;

                SetWindowPos_Original(g_notificationCenterWnd, nullptr, x, y,
                                      cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }

        ApplySettings();

        // This is required to give time for taskbar buttons of UWP apps to
        // update the layout.
        Sleep(400);

        if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
            RunFromWindowThread(
                hTaskbarWnd,
                [](PVOID) {
                    RestoreSystemTrayItemsParentForTransform();
                    g_notifyIconAutoRevokerList.reset();
                    g_nativeTaskbarBackgroundAutoRevokerList.reset();
                    g_nativeTaskbarBackgroundLayoutUpdatedAutoRevokerList
                        .reset();
                },
                nullptr);
        }
    } else if (g_target == Target::StartMenuExperienceHost) {
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Uninitializing - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::Uninit(); }, nullptr);
        }
    } else if (g_target == Target::ShellExperienceHost ||
               g_target == Target::ShellHost) {
        CoreWindowUI::ApplySettings();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    while (g_hookCallCounter > 0) {
        Sleep(100);
    }

    // The hooks are removed, so no more callbacks can be queued.
    while (g_queuedApplyStyleCount > 0) {
        Sleep(100);
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L">");

    bool prevUseNativeTaskbar = g_settings.useNativeTaskbar;

    LoadSettings();

    if (g_target == Target::Explorer) {
        // The taskbar implementation is chosen when the mod is initialized.
        if (g_settings.useNativeTaskbar != prevUseNativeTaskbar) {
            *bReload = TRUE;
            return TRUE;
        }

        ApplySettings(/*settingsChanged=*/true);
    } else if (g_target == Target::StartMenuExperienceHost) {
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Applying settings - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::SettingsChanged(); },
                nullptr);
        }
    } else if (g_target == Target::ShellExperienceHost ||
               g_target == Target::ShellHost) {
        CoreWindowUI::ApplySettings();
    }

    return TRUE;
}
