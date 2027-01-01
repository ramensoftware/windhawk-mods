// ==WindhawkMod==
// @id              hide-taskbar-only-on-desktop
// @name            Hide Taskbar Only on Desktop
// @description     Per-display taskbar positioning, desktop hiding, and optional maximized-window hiding
// @version         8.5.2
// @author          Sahil Dashoni
// @license         GPL-3.0-only
// @github          https://github.com/Sahil-Dashoni
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -ldwmapi -luuid
// ==/WindhawkMod==

// Explorer positioning incorporates techniques from m417z's Taskbar on top
// for Windows 11 and Vertical Taskbar for Windows 11, published under GPLv3.
// https://github.com/m417z/my-windhawk-mods
// License text: https://www.gnu.org/licenses/gpl-3.0.html

// ==WindhawkModReadme==
/*
# Hide Taskbar Only on Desktop

Hide the taskbar on a display when it shows the desktop. Open a window there
and its taskbar returns. Each display is evaluated separately, so minimizing
the last app on one monitor can hide its taskbar while the taskbar on another
monitor stays visible.

You can also choose a different taskbar edge for each display, use positioning
on its own, or hide the taskbar when an app is maximized.

## Demo

### Multiple Displays

![Multiple Display](https://raw.githubusercontent.com/Sahil-Dashoni/Hide-Taskbar-Only-on-Desktop-Windhawk-Mod/refs/heads/main/Assets/multiple-display.gif)

### Single Display

![Single Display](https://raw.githubusercontent.com/Sahil-Dashoni/Hide-Taskbar-Only-on-Desktop-Windhawk-Mod/refs/heads/main/Assets/single-display.gif)

### Example layout

With **Display 1** docked at the bottom, **Display 2** docked on the right,
and maximized hiding enabled only for Display 2, Display 1 keeps its taskbar visible while Display 2 gives the app
the full work area.

```text
Display 1 · windowed app      Display 2 · maximized app
┌──────────────────────┐      ┌────────────────────────┐
│                      │      │                        │
│      App window      │      │ App fills the display  │ ← hover here
│                      │      │                        │   to reveal
├──────────────────────┤      │                        │   the taskbar
│       Taskbar        │      │                        │
└──────────────────────┘      └────────────────────────┘
```

## Settings

### Taskbar position

- **Select taskbar position** — On Windows 11 with native four-edge taskbar layout enabled, choose **Add new item**, select a **Display**, and set **Taskbar position** to **Bottom**, **Top**, **Left**, or **Right**. Add a row for each display you want to change, then save. For example, you can keep the primary taskbar at the bottom and put a secondary taskbar on the right. Displays without a position entry use the Windows setting.
- **Taskbar positioning only** — Turn this on to apply just the per-display positions and let Windows manage visibility and window sizing. Turn it off to resume your saved hiding and hover settings. Off by default.

### Hiding and hover

- **Taskbars to hide on desktop** — Choose **All displays** (the default) or select individual display slots.
- **Hide taskbar when a window is maximized** — Hide the taskbar when the frontmost app on a selected display is maximized. Bring a windowed app in front of it and the taskbar returns. While this setting is on, supported versions of Explorer include the taskbar strip in the work area, so maximized and snapped windows can use that space. Hover can reveal the taskbar over a maximized app. Off by default.
- **Displays for maximized-window hiding** — Defaults to **Follow desktop hiding selection**. To apply maximized hiding independently, replace that entry with **All displays** or individual slots. For example, choose **Display 1** to hide its taskbar when an app is maximized while keeping **Display 2** taskbar still visible when an app is maximized in **Display 2**.
- **Reveal taskbar on taskbar-edge hover** — Choose the displays where moving the pointer to the docked edge reveals a taskbar hidden on the desktop or while an app is maximized. Defaults to **All displays**.
- **Extra hover margin (px)** — Distance in pixels from the docked screen edge that reveals a hidden taskbar. At **0** (or less), the taskbar reveals only when the cursor touches an outer screen edge itself. Values of **1** or more extend the reveal area that many pixels inward from the edge (scaled for display DPI; defaults to 0 px). On any portion of an edge shared with another display where the pointer does not stop, the reveal area keeps the full taskbar thickness plus this margin so hover reveal remains reliable. Once revealed by hover, the taskbar stays visible while the cursor moves across it.
- **Auto-hide delay after hover (ms)** — Set how long the taskbar stays visible after the pointer leaves the revealed taskbar. Defaults to 700 ms.

### Display mapping

**Stable monitor interface names** pins a display slot to a physical monitor so
its position, hiding, and hover selections follow it when Windows changes the
display order. Choose a slot from **Display 1** through **Display 16** and paste
the monitor’s interface name. Unpinned monitors fill the remaining slots in
their current order.

Run this PowerShell snippet to find a monitor’s interface name. Copy the full
value on its `Interface` line into **Monitor interface name**.

```powershell
Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class DisplayDevices2 {
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    public struct DISPLAY_DEVICE {
        public int cb;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 32)] public string DeviceName;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 128)] public string DeviceString;
        public int StateFlags;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 128)] public string DeviceID;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 128)] public string DeviceKey;
    }
    [DllImport("user32.dll", CharSet = CharSet.Unicode, EntryPoint = "EnumDisplayDevicesW")]
    public static extern bool EnumDisplayDevices(string lpDevice, uint iDevNum, ref DISPLAY_DEVICE lpDisplayDevice, uint dwFlags);
}
'@
for ($i = 1; $i -le 16; $i++) {
    $m = New-Object DisplayDevices2+DISPLAY_DEVICE
    $m.cb = [Runtime.InteropServices.Marshal]::SizeOf($m)
    if ([DisplayDevices2]::EnumDisplayDevices("\\.\DISPLAY$i", 0, [ref]$m, 1)) {
        Write-Host "Display $i : $($m.DeviceString)"
        Write-Host "Interface : $($m.DeviceID)"
        Write-Host ""
    }
}
```

## Window and keyboard behavior

A window that spans two displays can keep both taskbars visible. The mod also
tracks borderless fullscreen apps per display and hides the corresponding
taskbar. Opening Start or Search reveals the taskbar on that display. **Win+T**
and **Win+B** reveal the taskbar when it receives focus. **Tab** and **F6**
can also move focus from the desktop to the taskbar.

While taskbar visibility is enabled, the Windhawk tool process receives background
keyboard input to recognize navigation shortcuts and Escape. It does not record
typed text or log keystrokes. Positioning-only mode does not register for keyboard
input.

When the **Windows Animations** Windhawk mod is present, the mod recognizes
its animation windows during app transitions. For example, when an app closes
on one display, the mod filters temporary animation and shell windows to help keep
the taskbar on another desktop-only display hidden.

## Compatibility and recovery

**Positioning.** Taskbar on top for Windows 11 and Vertical Taskbar for Windows
11 use the same Explorer layout hooks. Use one mod to control placement. Here,
each secondary display can use its own edge, and the same monitor mapping
controls placement, desktop hiding, and hover. [Taskbar on top](https://windhawk.net/mods/taskbar-on-top) · [Vertical Taskbar](https://windhawk.net/mods/taskbar-vertical)

**Visibility.** Taskbar auto-hide when maximized controls Windows auto-hide.
Taskbar auto-hide per monitor also changes how Explorer calculates work areas.
Use one mod to manage this behavior on a given display. This mod hides by
transparency and lets you choose separate displays for desktop and maximized
hiding. Leave native auto-hide off to use these visibility rules. [Taskbar
auto-hide when maximized](https://windhawk.net/mods/taskbar-auto-hide-when-maximized) · [Taskbar auto-hide per monitor](https://windhawk.net/mods/taskbar-auto-hide-per-monitor)

A visible taskbar can cover the edge of a snapped window or a background
maximized window on a display with expanded work areas. Explorer keeps its
normal work area on builds where the mod cannot refresh it reliably.

**Transparency and recovery.** Taskbar Fade and other mods that change taskbar
opacity can overwrite the visibility set by this mod. Flashing buttons and
notification icons are invisible while the taskbar is transparent. If the
tool process stops and leaves a taskbar hidden, disable and re-enable this mod
in Windhawk. Restarting Windows Explorer also recreates the taskbar. [Taskbar Fade](https://windhawk.net/mods/taskbar-fade)
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- positionOnly: false
  $name: Taskbar positioning only
  $description: >-
    Apply the per-display taskbar positions. Leave visibility, hover and window
    sizing to Windows. Other mod settings are saved for when this is turned off.
- hoverRevealDepthPx: 0
  $name: Extra hover margin (px)
  $description: >-
    Distance in pixels from the docked screen edge that reveals a hidden
    taskbar on hover. A value of 0 or less reveals the taskbar only when
    the cursor touches an outer screen edge itself. Values of 1 or more
    extend the reveal zone that many pixels inward from the edge (scaled
    for the display DPI, so 1 corresponds to 1 pixel inward from the edge
    at 100% scaling). On any portion of an edge shared with another
    display where the cursor does not stop, the full taskbar thickness
    plus this margin is used. Once revealed, the taskbar stays visible
    while the cursor is over it. Default 0px.
- autoHideDelayMs: 700
  $name: Auto-hide delay after hover (ms)
  $description: >-
    How long to wait, after moving the mouse away from the revealed
    taskbar, before the taskbar hides again. Only applies to that case
    - other hides (e.g. minimizing the last window) are instant.
    Default 700ms.
- monitorInterfaceMappings:
  - - display: none
      $name: Display
      $options:
      - none: No display selected
      - monitor1: Display 1
      - monitor2: Display 2
      - monitor3: Display 3
      - monitor4: Display 4
      - monitor5: Display 5
      - monitor6: Display 6
      - monitor7: Display 7
      - monitor8: Display 8
      - monitor9: Display 9
      - monitor10: Display 10
      - monitor11: Display 11
      - monitor12: Display 12
      - monitor13: Display 13
      - monitor14: Display 14
      - monitor15: Display 15
      - monitor16: Display 16
    - interfaceName: ""
      $name: Monitor interface name
      $description: >-
        Paste the full value after "Interface :" from EnumDisplayDevicesW
        with EDD_GET_DEVICE_INTERFACE_NAME.
  $name: Stable monitor interface names
  $description: >-
    Optional mappings that pin a display slot to a specific physical monitor.
- taskbarPositions:
  - - display: none
      $name: Display
      $options:
      - none: No display selected
      - monitor1: Display 1
      - monitor2: Display 2
      - monitor3: Display 3
      - monitor4: Display 4
      - monitor5: Display 5
      - monitor6: Display 6
      - monitor7: Display 7
      - monitor8: Display 8
      - monitor9: Display 9
      - monitor10: Display 10
      - monitor11: Display 11
      - monitor12: Display 12
      - monitor13: Display 13
      - monitor14: Display 14
      - monitor15: Display 15
      - monitor16: Display 16
    - position: bottom
      $name: Taskbar position
      $options:
      - bottom: Bottom
      - top: Top
      - left: Left
      - right: Right
  $name: Select taskbar position
  $description: >-
    Select a display and its docked edge. Requires Windows 11 with native
    four-edge taskbar layout enabled. Save settings to apply the position and refresh secondary taskbars.
    Displays without an entry use Windows settings.
- hideWhenMaximized: false
  $name: Hide taskbar when a window is maximized
  $description: >-
    On selected displays, hide while the frontmost application is maximized.
    Maximized and snapped windows can use the taskbar strip while enabled.
    Use the hover display selection below to reveal it at its docked edge.
- maximizedOnMonitors: ["desktop"]
  $name: Displays for maximized-window hiding
  $description: >-
    Follow the desktop hiding selection, or replace it with All displays or
    individual displays. Applies when Hide taskbar when a window is maximized is on.
  $options:
  - desktop: Follow desktop hiding selection
  - all: All displays
  - monitor1: Display 1
  - monitor2: Display 2
  - monitor3: Display 3
  - monitor4: Display 4
  - monitor5: Display 5
  - monitor6: Display 6
  - monitor7: Display 7
  - monitor8: Display 8
  - monitor9: Display 9
  - monitor10: Display 10
  - monitor11: Display 11
  - monitor12: Display 12
  - monitor13: Display 13
  - monitor14: Display 14
  - monitor15: Display 15
  - monitor16: Display 16
- hoverRevealOnMonitors: ["all"]
  $name: Reveal taskbar on taskbar-edge hover
  $description: >-
    Select the displays where taskbar-edge hovering should reveal the taskbar.
    Select the display slots (Display 1, Display 2, and so on).
    An optional stable interface name can be configured in Stable monitor interface names.
    Select All displays to enable it everywhere, or replace
    it with individual displays.
  $options:
  - all: All displays
  - monitor1: Display 1
  - monitor2: Display 2
  - monitor3: Display 3
  - monitor4: Display 4
  - monitor5: Display 5
  - monitor6: Display 6
  - monitor7: Display 7
  - monitor8: Display 8
  - monitor9: Display 9
  - monitor10: Display 10
  - monitor11: Display 11
  - monitor12: Display 12
  - monitor13: Display 13
  - monitor14: Display 14
  - monitor15: Display 15
  - monitor16: Display 16
- hideOnMonitors: ["all"]
  $name: Taskbars to hide on desktop
  $description: >-
    Select one or more display slots (Display 1, Display 2, and so on).
    Stable monitor interface names can optionally be assigned in the
    Stable monitor interface names setting so a display slot can stay attached
    to the same physical monitor when the logical display order changes.
    Choose All displays to hide every connected display. Use Add to select multiple display slots.
  $options:
  - all: All displays
  - monitor1: Display 1
  - monitor2: Display 2
  - monitor3: Display 3
  - monitor4: Display 4
  - monitor5: Display 5
  - monitor6: Display 6
  - monitor7: Display 7
  - monitor8: Display 8
  - monitor9: Display 9
  - monitor10: Display 10
  - monitor11: Display 11
  - monitor12: Display 12
  - monitor13: Display 13
  - monitor14: Display 14
  - monitor15: Display 15
  - monitor16: Display 16
*/
// ==/WindhawkModSettings==
#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <windhawk_utils.h>
#include <wchar.h>
#include <cstdlib>
#include <algorithm>
#include <atomic>
#include <shobjidl.h>
#include <mutex>
#include <unordered_map>
constexpr size_t kMaxMonitorNumbers = 16;
constexpr size_t kMonitorInterfaceNameLength = 128;
constexpr size_t kMaxTaskbars = 16;
constexpr UINT WM_APP_REFRESH = WM_APP + 1;
constexpr UINT WM_APP_SETTINGS = WM_APP + 2;
constexpr UINT_PTR kHoverExpireTimerId = 2;
constexpr UINT_PTR kPostMinimizeReassertTimerId = 3;
constexpr UINT_PTR kFullscreenValidationTimerId = 4;
constexpr UINT_PTR kKeyboardTaskbarReleaseTimerId = 5;
constexpr UINT_PTR kWindowTransitionValidationTimerId = 6;
constexpr UINT_PTR kTaskbarIntegrityTimerId = 7;
constexpr UINT_PTR kWindowsAnimationsCloseProbeTimerId = 8;
constexpr DWORD kWindowsAnimationsCloseProbeIntervalMs = 16;
constexpr DWORD kWindowsAnimationsCloseProbeBurstMs = 750;
constexpr DWORD kWindowsAnimationsCloseGuardGraceMs = 250;
constexpr DWORD kTaskbarIntegrityGuardMs = 1200;
constexpr DWORD kTaskbarIntegrityGuardIntervalMs = 16;
constexpr DWORD kKeyboardTaskbarReleaseDelayMs = 350;
constexpr UINT kTaskbarFrameChangeFlags =
    SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
    SWP_FRAMECHANGED | SWP_ASYNCWINDOWPOS;
struct MonitorInterfaceMapping {
    int monitorNumber;
    WCHAR interfaceName[kMonitorInterfaceNameLength];
};
struct {
    int hoverRevealDepthPx;
    DWORD autoHideDelayMs;
    bool positionOnly;
    bool hideWhenMaximized;
    bool maximizedMonitor[kMaxMonitorNumbers + 1];
    int position[kMaxMonitorNumbers + 1];
    bool hideAllMonitors;
    bool hideMonitor[kMaxMonitorNumbers + 1];
    MonitorInterfaceMapping monitorInterfaceMappings[kMaxMonitorNumbers];
    size_t monitorInterfaceMappingCount;
    bool hoverAllMonitors;
    bool hoverMonitor[kMaxMonitorNumbers + 1];
} g_settings = {};
struct MonitorEntry {
    HMONITOR monitor;
    RECT rect;
};
struct MonitorList {
    MonitorEntry entries[kMaxMonitorNumbers];
    size_t count;
};
struct TaskbarMonitorState {
    HWND hwnd;
    HMONITOR monitor;
    int monitorNumber;
    bool hideForWindowState;
    bool hiddenByMod;
};
struct WindowScanResult {
    bool maximizedOnMonitor[kMaxMonitorNumbers];
    HWND applicationOnMonitor[kMaxMonitorNumbers];
    bool fullscreenOnMonitor[kMaxMonitorNumbers];
    HWND shellSurfaceOnMonitor[kMaxMonitorNumbers];
    HMONITOR activeShellMonitor;
    bool launcherOnMonitor[kMaxMonitorNumbers];
};
HWINEVENTHOOK g_foregroundHook = nullptr;
HWINEVENTHOOK g_minimizeHook = nullptr;
HWINEVENTHOOK g_moveHook = nullptr;
HWINEVENTHOOK g_fullscreenLocationHooks[kMaxMonitorNumbers] = {};
HWINEVENTHOOK g_shellSurfaceHook = nullptr;
HWINEVENTHOOK g_shellSurfaceCloakHook = nullptr;
HWINEVENTHOOK g_taskbarFocusHook = nullptr;
HWINEVENTHOOK g_windowDestroyHook = nullptr;
HWINEVENTHOOK g_foregroundLocationHook = nullptr;
HWND g_foregroundLocationWindow = nullptr;
HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
HANDLE g_workerReadyEvent = nullptr;
LONG g_workerInitializationResult = 0;
HANDLE g_cursorThread = nullptr;
HANDLE g_cursorStopEvent = nullptr;
struct HoverRevealZone {
    RECT baseRect;
    RECT sharedRects[kMaxMonitorNumbers];
    size_t sharedRectCount;
};

bool PtInHoverRevealZone(const HoverRevealZone& zone, POINT pt) {
    if (PtInRect(&zone.baseRect, pt)) return true;
    for (size_t i = 0; i < zone.sharedRectCount; ++i) {
        if (PtInRect(&zone.sharedRects[i], pt)) return true;
    }
    return false;
}

struct CursorHoverSnapshot {
    HMONITOR monitor;
    HoverRevealZone revealZone;
    RECT keepAliveRect;
};
CursorHoverSnapshot g_cursorHoverSnapshots[kMaxTaskbars] = {};
size_t g_cursorHoverSnapshotCount = 0;
SRWLOCK g_cursorHoverSnapshotLock = SRWLOCK_INIT;
constexpr ULONGLONG kPendingHoverRevealWindowMs = 150;
SRWLOCK g_pendingHoverRevealLock = SRWLOCK_INIT;
HMONITOR g_pendingHoverRevealMonitor = nullptr;
ULONGLONG g_pendingHoverRevealTick = 0;

void SetPendingHoverReveal(HMONITOR monitor, ULONGLONG tick) {
    AcquireSRWLockExclusive(&g_pendingHoverRevealLock);
    g_pendingHoverRevealMonitor = monitor;
    g_pendingHoverRevealTick = tick;
    ReleaseSRWLockExclusive(&g_pendingHoverRevealLock);
}

void ClearPendingHoverReveal() {
    SetPendingHoverReveal(nullptr, 0);
}

void TakePendingHoverReveal(HMONITOR& monitor, ULONGLONG& tick) {
    AcquireSRWLockExclusive(&g_pendingHoverRevealLock);
    monitor = g_pendingHoverRevealMonitor;
    tick = g_pendingHoverRevealTick;
    g_pendingHoverRevealMonitor = nullptr;
    g_pendingHoverRevealTick = 0;
    ReleaseSRWLockExclusive(&g_pendingHoverRevealLock);
}
constexpr wchar_t kTaskbarOwnershipProp[] = L"windhawk-hide-taskbar-only-on-desktop-ownership";
constexpr wchar_t kTaskbarOriginalExStyleProp[] = L"windhawk-hide-taskbar-only-on-desktop-original-exstyle";
constexpr wchar_t kTaskbarOriginalLayeredColorKeyProp[] = L"windhawk-hide-taskbar-only-on-desktop-original-color-key";
constexpr wchar_t kTaskbarOriginalLayeredAlphaProp[] = L"windhawk-hide-taskbar-only-on-desktop-original-alpha";
constexpr wchar_t kTaskbarOriginalLayeredFlagsProp[] = L"windhawk-hide-taskbar-only-on-desktop-original-layered-flags";
constexpr wchar_t kTaskbarOriginalLayeredAttributesValidProp[] =
    L"windhawk-hide-taskbar-only-on-desktop-original-layered-valid";
constexpr LONG_PTR kModTaskbarExStyleBits = WS_EX_LAYERED | WS_EX_TRANSPARENT;

bool GetWindowExStyle(HWND hwnd, LONG_PTR* exStyle) {
    if (!hwnd || !exStyle) return false;
    SetLastError(ERROR_SUCCESS);
    *exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    return *exStyle != 0 || GetLastError() == ERROR_SUCCESS;
}

bool GetWindowUlongPtrProp(HWND hwnd, const wchar_t* name, ULONG_PTR* value) {
    if (!hwnd || !name || !value) return false;
    HANDLE prop = GetPropW(hwnd, name);
    if (!prop) return false;
    *value = reinterpret_cast<ULONG_PTR>(prop) - 1;
    return true;
}

bool SetWindowUlongPtrProp(HWND hwnd, const wchar_t* name, ULONG_PTR value) {
    return SetPropW(hwnd, name, reinterpret_cast<HANDLE>(value + 1)) != 0;
}

void RemoveTaskbarOwnershipProperties(HWND hwnd) {
    if (!hwnd) return;
    RemovePropW(hwnd, kTaskbarOwnershipProp);
    RemovePropW(hwnd, kTaskbarOriginalExStyleProp);
    RemovePropW(hwnd, kTaskbarOriginalLayeredColorKeyProp);
    RemovePropW(hwnd, kTaskbarOriginalLayeredAlphaProp);
    RemovePropW(hwnd, kTaskbarOriginalLayeredFlagsProp);
    RemovePropW(hwnd, kTaskbarOriginalLayeredAttributesValidProp);
}

bool DropStaleTaskbarOwnership(HWND hwnd, LONG_PTR currentExStyle) {
    if (!hwnd) return false;
    ULONG_PTR originalExStyleValue = 0;
    const bool haveOriginalExStyle = GetWindowUlongPtrProp(
        hwnd, kTaskbarOriginalExStyleProp, &originalExStyleValue);
    const LONG_PTR originalExStyle = static_cast<LONG_PTR>(originalExStyleValue);
    const LONG_PTR bitsToStrip =
        haveOriginalExStyle
            ? kModTaskbarExStyleBits & ~originalExStyle
            : kModTaskbarExStyleBits;
    const LONG_PTR restoredExStyle = currentExStyle & ~bitsToStrip;
    if (restoredExStyle != currentExStyle) {
        SetLastError(ERROR_SUCCESS);
        const LONG_PTR previousExStyle = SetWindowLongPtrW(
            hwnd, GWL_EXSTYLE, restoredExStyle);
        if (previousExStyle == 0 && GetLastError() != ERROR_SUCCESS) {
            return false;
        }
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, kTaskbarFrameChangeFlags);
    }
    RemoveTaskbarOwnershipProperties(hwnd);
    return true;
}

bool ForceRestoreTaskbar(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    // Handles can be reused after Explorer recreates a taskbar.
    if (!GetPropW(hwnd, kTaskbarOwnershipProp)) return true;
    if (!SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA)) {
        Wh_Log(L"Failed to force taskbar alpha visible for %p", hwnd);
    }
    LONG_PTR exStyle = 0;
    if (!GetWindowExStyle(hwnd, &exStyle)) return false;
    return DropStaleTaskbarOwnership(hwnd, exStyle);
}

bool MakeTaskbarTransparent(HWND hwnd, bool hide) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    LONG_PTR exStyle = 0;
    if (!GetWindowExStyle(hwnd, &exStyle)) return false;
    if (hide) {
        const bool ownedByMod = GetPropW(hwnd, kTaskbarOwnershipProp) != nullptr;
        if (ownedByMod && (exStyle & WS_EX_LAYERED) == 0) {
            if (!DropStaleTaskbarOwnership(hwnd, exStyle)) return false;
            if (!GetWindowExStyle(hwnd, &exStyle)) return false;
        } else if (ownedByMod) {
            COLORREF currentColorKey = 0;
            BYTE currentAlpha = 255;
            DWORD currentLayeredFlags = 0;
            const bool layeredAttributesValid =
                GetLayeredWindowAttributes(
                    hwnd, &currentColorKey, &currentAlpha, &currentLayeredFlags) != FALSE;
            if (!layeredAttributesValid || !(currentLayeredFlags & LWA_ALPHA) || currentAlpha != 0) {
                if (!SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA)) return false;
            }
            if ((exStyle & WS_EX_TRANSPARENT) == 0) {
                SetLastError(ERROR_SUCCESS);
                LONG_PTR previousExStyle = SetWindowLongPtrW(
                    hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED | WS_EX_TRANSPARENT);
                if (previousExStyle == 0 && GetLastError() != ERROR_SUCCESS) {
                    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
                    return false;
                }
                SetWindowPos( hwnd, nullptr, 0, 0, 0, 0, kTaskbarFrameChangeFlags );
            }
            return true;
        }
        COLORREF colorKey = 0;
        BYTE alpha = 255;
        DWORD layeredFlags = 0;
        const bool originalLayered = (exStyle & WS_EX_LAYERED) != 0;
        const bool originalLayeredAttributesValid =
            originalLayered &&
            GetLayeredWindowAttributes(hwnd, &colorKey, &alpha, &layeredFlags) != FALSE;
        if (originalLayeredAttributesValid && (layeredFlags & LWA_ALPHA) && alpha == 0) return false;
        if (!SetWindowUlongPtrProp( hwnd, kTaskbarOriginalExStyleProp, static_cast<ULONG_PTR>(exStyle))) return false;
        if (!SetWindowUlongPtrProp(
                hwnd, kTaskbarOriginalLayeredColorKeyProp,
                static_cast<ULONG_PTR>(colorKey)) ||
            !SetWindowUlongPtrProp(
                hwnd, kTaskbarOriginalLayeredAlphaProp,
                static_cast<ULONG_PTR>(alpha)) ||
            !SetWindowUlongPtrProp(
                hwnd, kTaskbarOriginalLayeredFlagsProp,
                static_cast<ULONG_PTR>(layeredFlags)) ||
            !SetWindowUlongPtrProp(
                hwnd, kTaskbarOriginalLayeredAttributesValidProp,
                originalLayeredAttributesValid ? 1 : 0)) {
            RemoveTaskbarOwnershipProperties(hwnd);
            return false;
        }
        if (!SetPropW(hwnd, kTaskbarOwnershipProp, reinterpret_cast<HANDLE>(1))) {
            RemoveTaskbarOwnershipProperties(hwnd);
            return false;
        }
        // Make the taskbar layered first, but keep it input-enabled while it
        // is still visible. Apply alpha=0 before adding WS_EX_TRANSPARENT so
        // there is no interval where an opaque taskbar is click-through.
        SetLastError(ERROR_SUCCESS);
        LONG_PTR previousExStyle = SetWindowLongPtrW( hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED );
        if (previousExStyle == 0 && GetLastError() != ERROR_SUCCESS) {
            RemoveTaskbarOwnershipProperties(hwnd);
            return false;
        }
        if (!SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA)) {
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle);
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, kTaskbarFrameChangeFlags);
            RemoveTaskbarOwnershipProperties(hwnd);
            return false;
        }
        SetLastError(ERROR_SUCCESS);
        previousExStyle = SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED | WS_EX_TRANSPARENT);
        if (previousExStyle == 0 && GetLastError() != ERROR_SUCCESS) {
            if (originalLayeredAttributesValid) {
                SetLayeredWindowAttributes(hwnd, colorKey, alpha, layeredFlags);
            } else {
                SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
            }
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle);
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, kTaskbarFrameChangeFlags);
            RemoveTaskbarOwnershipProperties(hwnd);
            return false;
        }
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, kTaskbarFrameChangeFlags);
        return true;
    }
    if (GetPropW(hwnd, kTaskbarOwnershipProp) == nullptr) return false;
    if ((exStyle & WS_EX_LAYERED) == 0) return DropStaleTaskbarOwnership(hwnd, exStyle);
    ULONG_PTR originalExStyleValue = 0;
    ULONG_PTR originalColorKeyValue = 0;
    ULONG_PTR originalAlphaValue = 255;
    ULONG_PTR originalFlagsValue = 0;
    ULONG_PTR originalLayeredAttributesValidValue = 0;
    const bool haveOriginalExStyle = GetWindowUlongPtrProp( hwnd, kTaskbarOriginalExStyleProp, &originalExStyleValue );
    const bool haveOriginalColorKey = GetWindowUlongPtrProp(
        hwnd, kTaskbarOriginalLayeredColorKeyProp, &originalColorKeyValue);
    const bool haveOriginalAlpha = GetWindowUlongPtrProp( hwnd, kTaskbarOriginalLayeredAlphaProp, &originalAlphaValue );
    const bool haveOriginalFlags = GetWindowUlongPtrProp( hwnd, kTaskbarOriginalLayeredFlagsProp, &originalFlagsValue );
    const bool haveOriginalLayeredValid = GetWindowUlongPtrProp(
        hwnd, kTaskbarOriginalLayeredAttributesValidProp,
        &originalLayeredAttributesValidValue);
    if (!haveOriginalExStyle) return false;
    const LONG_PTR originalExStyle = static_cast<LONG_PTR>(originalExStyleValue);
    const bool originalLayered = (originalExStyle & WS_EX_LAYERED) != 0;
    const bool originalAttributesValid =
        haveOriginalLayeredValid && originalLayeredAttributesValidValue != 0 &&
        haveOriginalColorKey && haveOriginalAlpha && haveOriginalFlags;
    LONG_PTR currentExStyle = 0;
    if (!GetWindowExStyle(hwnd, &currentExStyle)) return false;
    SetLastError(ERROR_SUCCESS);
    const LONG_PTR inputEnabledExStyle = currentExStyle & ~WS_EX_TRANSPARENT;
    LONG_PTR previousExStyle = SetWindowLongPtrW( hwnd, GWL_EXSTYLE, inputEnabledExStyle );
    if (previousExStyle == 0 && GetLastError() != ERROR_SUCCESS) return false;
    const bool restoreOriginal = originalLayered && originalAttributesValid;
    if (!SetLayeredWindowAttributes(hwnd,
            restoreOriginal ? static_cast<COLORREF>(originalColorKeyValue) : 0,
            restoreOriginal ? static_cast<BYTE>(originalAlphaValue) : 255,
            restoreOriginal ? static_cast<DWORD>(originalFlagsValue) : LWA_ALPHA)) return false;
    SetLastError(ERROR_SUCCESS);
    const LONG_PTR restoredExStyle =
        (inputEnabledExStyle & ~(WS_EX_LAYERED | WS_EX_TRANSPARENT)) |
        (originalExStyle & (WS_EX_LAYERED | WS_EX_TRANSPARENT));
    if (restoredExStyle != inputEnabledExStyle) {
        previousExStyle = SetWindowLongPtrW(hwnd, GWL_EXSTYLE, restoredExStyle);
        if (previousExStyle == 0 && GetLastError() != ERROR_SUCCESS) return false;
    }
    SetWindowPos( hwnd, nullptr, 0, 0, 0, 0, kTaskbarFrameChangeFlags );
    RemoveTaskbarOwnershipProperties(hwnd);
    return true;
}
HWND g_workerMessageWindow = nullptr;
ATOM g_workerWindowClassAtom = 0;
UINT g_taskbarCreatedMessage = 0;
TaskbarMonitorState g_taskbarStates[kMaxTaskbars] = {};
size_t g_taskbarStateCount = 0;
bool g_nativeAutoHideEnabled = false;
bool g_hoverActive = false;
HMONITOR g_hoverMonitor = nullptr;
ULONGLONG g_hoverDeadline = 0;
LONG g_refreshPosted = 0;
LONG g_settingsReloadPending = 0;
UINT g_fullscreenValidationAttempt = 0;
UINT g_windowTransitionValidationAttempt = 0;
ULONGLONG g_taskbarIntegrityDeadline = 0;
HWND g_taskbarIntegrityProtected[kMaxTaskbars] = {};
size_t g_taskbarIntegrityProtectedCount = 0;
bool g_windowsAnimationsCloseActive = false;
HMONITOR g_windowsAnimationsCloseMonitors[kMaxTaskbars] = {};
size_t g_windowsAnimationsCloseMonitorCount = 0;
ULONGLONG g_windowsAnimationsCloseLastSeenTick = 0;
ULONGLONG g_windowsAnimationsCloseProbeDeadline = 0;
HWND g_foregroundTransitionWindow = nullptr;
HMONITOR g_foregroundTransitionMonitor = nullptr;
ULONGLONG g_foregroundTransitionDeadline = 0;
// Close/restore transitions can make the foreground jump through shell windows.
// Keep a short-lived application history so those handoffs don't reveal a
// taskbar that was supposed to remain hidden.
HWND g_lastForegroundApplicationWindow = nullptr;
HMONITOR g_lastForegroundApplicationMonitor = nullptr;
HWND g_previousForegroundApplicationWindow = nullptr;
HMONITOR g_previousForegroundApplicationMonitor = nullptr;
// Worker-thread state. Only a navigation command can start a keyboard reveal.
constexpr DWORD kTaskbarShortcutGraceMs = 650;
ULONGLONG g_taskbarShortcutDeadline = 0;
// Allow a quick queued chord even if the physical Win key is already up.
constexpr DWORD kWinChordGraceMs = 250;
ULONGLONG g_winChordDeadline = 0;
bool g_taskbarForegroundKeyboardActivated = false;
HWND g_keyboardTaskbarWindow = nullptr;
bool g_startMenuSessionActive = false;
HWND g_startMenuSessionWindow = nullptr;
ULONGLONG g_lastMinimizeTransitionTick = 0;
HWND g_restoringWindow = nullptr;
ULONGLONG g_restoreDeadline = 0;
ULONGLONG g_launcherProbeDeadline = 0;
HWND g_minimizingWindow = nullptr;
bool g_minimizeInProgress = false;
struct FullscreenMonitorOwner {
    HMONITOR monitor;
    HWND hwnd;
};
FullscreenMonitorOwner g_fullscreenOwners[kMaxMonitorNumbers] = {};

void LoadSettings();
void ApplyPendingSettings();
void WhTool_ModUninit();
BOOL CALLBACK RestoreMarkedTaskbarProc(HWND hwnd, LPARAM lParam);
void ArmHoverExpireTimer(DWORD delayMs);
void CancelHoverExpireTimer();
void CancelKeyboardTaskbarReleaseTimer();
void RestoreAllTaskbars();
bool WaitForThreadWithTimeout(HANDLE thread, DWORD timeoutMs, const wchar_t* threadName);
void SafeUnhookWinEvent(HWINEVENTHOOK& hook);
void ArmTaskbarIntegrityGuard(DWORD durationMs = kTaskbarIntegrityGuardMs);
void ArmWindowsAnimationsCloseProbeTimer(
    DWORD durationMs = kWindowsAnimationsCloseProbeBurstMs);
void CALLBACK WinEventProc( HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD);

bool IsShellChromeClass(const WCHAR* className) {
    if (!className) return false;
    static const WCHAR* kClasses[] = {
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"TaskListThumbnailWnd",
        L"SysShadow",
        L"tooltips_class32",
        L"MSCTFIME UI",
        L"IME",
    };
    for (const WCHAR* shellClass : kClasses) {
        if (wcscmp(className, shellClass) == 0) return true;
    }
    return false;
}

bool IsDesktopInfrastructureWindow(HWND hwnd, const WCHAR* className) {
    if (!hwnd || !className) return false;
    if ( wcscmp(className, L"Progman") == 0 || wcscmp(className, L"WorkerW") == 0 ) return true;
    if (wcscmp(className, L"XamlExplorerHostIslandWindow_WASDK") == 0) {
        RECT rect = {};
        if (GetWindowRect(hwnd, &rect) && rect.left == rect.right && rect.top == rect.bottom) return true;
    }
    HWND shellWindow = GetShellWindow();
    if (shellWindow && shellWindow == hwnd) return true;
    return false;
}

BOOL CALLBACK CollectMonitorProc(HMONITOR monitor, HDC, LPRECT, LPARAM lParam) {
    MonitorList* list = reinterpret_cast<MonitorList*>(lParam);
    if (!list || list->count >= kMaxMonitorNumbers) return TRUE;
    MONITORINFOEXW info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) return TRUE;
    MonitorEntry& entry = list->entries[list->count++];
    entry.monitor = monitor;
    entry.rect = info.rcMonitor;
    return TRUE;
}

MonitorList GetCurrentMonitors() {
    MonitorList list = {};
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitorProc, reinterpret_cast<LPARAM>(&list));
    return list;
}

bool GetMonitorInterfaceName(HMONITOR monitor, WCHAR* output, size_t outputCount) {
    if (!monitor || !output || outputCount == 0) return false;
    output[0] = L'\0';
    MONITORINFOEXW info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) return false;
    DISPLAY_DEVICEW device = {};
    device.cb = sizeof(device);
    if (!EnumDisplayDevicesW( info.szDevice, 0, &device, EDD_GET_DEVICE_INTERFACE_NAME )) return false;
    if (!device.DeviceID[0]) return false;
    wcsncpy_s(output, outputCount, device.DeviceID, _TRUNCATE);
    return output[0] != L'\0';
}
void BuildMonitorSelectionSlots(
    const MonitorList& monitors, int* selectionSlotForMonitor) {
    if (!selectionSlotForMonitor) return;
    for (size_t i = 0; i < monitors.count; ++i) {
        selectionSlotForMonitor[i] = 0;
    }
    if (monitors.count == 0) return;
    if (g_settings.monitorInterfaceMappingCount == 0) {
        for (size_t i = 0; i < monitors.count; ++i) {
            selectionSlotForMonitor[i] = static_cast<int>(i) + 1;
        }
        return;
    }
    WCHAR interfaceNames[kMaxMonitorNumbers][kMonitorInterfaceNameLength] = {};
    bool haveInterfaceName[kMaxMonitorNumbers] = {};
    for (size_t i = 0; i < monitors.count; ++i) {
        haveInterfaceName[i] = GetMonitorInterfaceName(
            monitors.entries[i].monitor, interfaceNames[i],
            ARRAYSIZE(interfaceNames[i]));
    }
    int targetMonitor[kMaxMonitorNumbers + 1] = {};
    int pinnedSlotForMonitor[kMaxMonitorNumbers] = {};
    for (size_t i = 0; i < g_settings.monitorInterfaceMappingCount; ++i) {
        const MonitorInterfaceMapping& mapping =
            g_settings.monitorInterfaceMappings[i];
        if (mapping.monitorNumber < 1 ||
            mapping.monitorNumber > static_cast<int>(kMaxMonitorNumbers) ||
            !mapping.interfaceName[0]) {
            continue;
        }
        int matchedMonitor = -1;
        for (size_t monitorIndex = 0; monitorIndex < monitors.count;
             ++monitorIndex) {
            if (haveInterfaceName[monitorIndex] &&
                _wcsicmp(interfaceNames[monitorIndex], mapping.interfaceName) ==
                    0) {
                matchedMonitor = static_cast<int>(monitorIndex);
                break;
            }
        }
        if (matchedMonitor < 0) continue;
        const int slot = mapping.monitorNumber;
        const int previousMonitor = targetMonitor[slot];
        if (previousMonitor > 0 &&
            previousMonitor <= static_cast<int>(monitors.count)) {
            pinnedSlotForMonitor[previousMonitor - 1] = 0;
        }
        const int previousSlot = pinnedSlotForMonitor[matchedMonitor];
        if (previousSlot > 0 &&
            previousSlot <= static_cast<int>(kMaxMonitorNumbers)) {
            targetMonitor[previousSlot] = 0;
        }
        targetMonitor[slot] = matchedMonitor + 1;
        pinnedSlotForMonitor[matchedMonitor] = slot;
    }
    bool slotOccupied[kMaxMonitorNumbers + 1] = {};
    for (int slot = 1; slot <= static_cast<int>(kMaxMonitorNumbers); ++slot) {
        const int monitorNumber = targetMonitor[slot];
        if (monitorNumber < 1 ||
            monitorNumber > static_cast<int>(monitors.count)) {
            continue;
        }
        const int monitorIndex = monitorNumber - 1;
        selectionSlotForMonitor[monitorIndex] = slot;
        slotOccupied[slot] = true;
    }
    int nextSlot = 1;
    for (size_t monitorIndex = 0; monitorIndex < monitors.count;
         ++monitorIndex) {
        if (selectionSlotForMonitor[monitorIndex] != 0) continue;
        while (nextSlot <= static_cast<int>(kMaxMonitorNumbers) &&
               slotOccupied[nextSlot]) {
            ++nextSlot;
        }
        if (nextSlot > static_cast<int>(kMaxMonitorNumbers)) break;
        selectionSlotForMonitor[monitorIndex] = nextSlot;
        slotOccupied[nextSlot] = true;
        ++nextSlot;
    }
}

bool GetTaskbarHoverRect(HWND taskbar, HMONITOR monitor, HoverRevealZone* zone, RECT* taskbarZone = nullptr);

int FindMonitorIndex(const MonitorList& monitors, HMONITOR monitor);

int ParseMonitorNumber(const WCHAR* value) {
    if (!value || wcsncmp(value, L"monitor", 7) != 0) return 0;
    wchar_t* endNumber = nullptr;
    long number = wcstol(value + 7, &endNumber, 10);
    return endNumber && *endNumber == L'\0' && number >= 1 && number <= static_cast<long>(kMaxMonitorNumbers)
               ? static_cast<int>(number)
               : 0;
}

bool IsMonitorSelected( int monitorNumber, const bool* selected ) {
    if (!selected || monitorNumber < 1 || monitorNumber > static_cast<int>(kMaxMonitorNumbers)) return false;
    return selected[monitorNumber];
}

bool ShouldHideMonitor(const TaskbarMonitorState& state) {
    return
        g_settings.hideAllMonitors || IsMonitorSelected(state.monitorNumber, g_settings.hideMonitor);
}

bool HideMaximizedOnSlot(int slot) {
    return g_settings.hideWhenMaximized && IsMonitorSelected(slot, g_settings.maximizedMonitor);
}

bool ShouldRevealOnHover(const TaskbarMonitorState& state) {
    return
        g_settings.hoverAllMonitors || IsMonitorSelected(state.monitorNumber, g_settings.hoverMonitor);
}

enum class ShellProcessKind {
    None, Explorer, KnownShell, StartMenu, Search, };

ShellProcessKind ShellProcessKindFromPath(const wchar_t* imagePath) {
    const wchar_t* baseName = wcsrchr(imagePath, L'\\');
    baseName = baseName ? baseName + 1 : imagePath;
    if (_wcsicmp(baseName, L"explorer.exe") == 0) return ShellProcessKind::Explorer;
    if (_wcsicmp(baseName, L"StartMenuExperienceHost.exe") == 0) {
        return ShellProcessKind::StartMenu;
    }
    if (_wcsicmp(baseName, L"SearchHost.exe") == 0 || _wcsicmp(baseName, L"SearchApp.exe") == 0 ||
        _wcsicmp(baseName, L"SearchUI.exe") == 0) return ShellProcessKind::Search;
    static const wchar_t* kKnownShellProcesses[] = {
        L"ShellExperienceHost.exe",
        L"ShellHost.exe",
    };
    for (const wchar_t* name : kKnownShellProcesses) {
        if (_wcsicmp(baseName, name) == 0) return ShellProcessKind::KnownShell;
    }
    return ShellProcessKind::None;
}

bool ClassifyShellProcess(HANDLE process, ShellProcessKind& kind) {
    wchar_t imagePath[MAX_PATH] = {};
    DWORD size = ARRAYSIZE(imagePath);
    if (!QueryFullProcessImageNameW(process, 0, imagePath, &size)) return false;
    kind = ShellProcessKindFromPath(imagePath);
    return true;
}
constexpr size_t kMaxShellProcessCacheEntries = 64;
struct ShellProcessKindCache {
    DWORD pids[kMaxShellProcessCacheEntries] = {};
    ShellProcessKind kinds[kMaxShellProcessCacheEntries] = {};
    size_t count = 0;
};

ShellProcessKind GetShellProcessKindCached( ShellProcessKindCache& cache, DWORD pid ) {
    if (!pid) return ShellProcessKind::None;
    for (size_t i = 0; i < cache.count; ++i) {
        if (cache.pids[i] == pid) return cache.kinds[i];
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    ShellProcessKind kind = ShellProcessKind::None;
    if (process) {
        ClassifyShellProcess(process, kind);
        CloseHandle(process);
    }
    if (cache.count < kMaxShellProcessCacheEntries) {
        cache.pids[cache.count] = pid;
        cache.kinds[cache.count] = kind;
        ++cache.count;
    }
    return kind;
}

// Worker-thread only. Child-window lifecycle events can be the only signal
// that a hosted Search panel closed. Reuse process lookups across those events.
struct EventProcessEntry {
    DWORD pid;
    HANDLE process;
    ShellProcessKind kind;
};
EventProcessEntry g_eventProcesses[8]{};
size_t g_nextEventProcess = 0;

ShellProcessKind EventShellProcessKind(DWORD pid) {
    if (!pid) return ShellProcessKind::None;
    for (auto& entry : g_eventProcesses) {
        if (entry.pid != pid) continue;
        if (WaitForSingleObject(entry.process, 0) == WAIT_TIMEOUT) return entry.kind;
        CloseHandle(entry.process);
        entry = {};
        break;
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, pid);
    const bool canWait = process != nullptr;
    if (!canWait) {
        // Some processes grant image queries without granting wait access.
        process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!process) return ShellProcessKind::None;
    }
    ShellProcessKind kind = ShellProcessKind::None;
    if (!ClassifyShellProcess(process, kind) || !canWait) {
        CloseHandle(process);
        return kind;
    }
    auto& entry = g_eventProcesses[g_nextEventProcess];
    if (entry.process) CloseHandle(entry.process);
    entry = {pid, process, kind};
    g_nextEventProcess = (g_nextEventProcess + 1) % ARRAYSIZE(g_eventProcesses);
    return entry.kind;
}

bool IsWindowCloaked(HWND hwnd) {
    BOOL cloaked = FALSE;
    return
        SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked;
}

bool IsTaskbarPopupClass(const WCHAR* className) {
    if (!className) return false;
    static const WCHAR* kClasses[] = {
        L"#32768",
        L"#32771",
        L"Xaml_WindowedPopupClass",
        L"TopLevelWindowForOverflowXamlIsland",
        L"NotifyIconOverflowWindow",
        L"TaskbarOverflowWnd",
    };
    for (const WCHAR* shellClass : kClasses) {
        if (wcscmp(className, shellClass) == 0) return true;
    }
    return false;
}

bool IsAltTabClass(const WCHAR* className) {
    if (!className) return false;
    static const WCHAR* kClasses[] = {
        L"MultitaskingViewFrame", L"TaskSwitcherWnd", L"TaskSwitcherOverlayWnd", L"ForegroundStaging", };
    for (const WCHAR* shellClass : kClasses) {
        if (wcscmp(className, shellClass) == 0) return true;
    }
    return false;
}

bool IsTaskbarWindow(HWND hwnd);

bool IsPopupOwnedByTaskbar(HWND hwnd);

bool IsStartMenuShellWindow(HWND hwnd, const WCHAR* className,
                             ShellProcessKind processKind) {
    if (!hwnd || !className || processKind != ShellProcessKind::StartMenu) {
        return false;
    }
    return !IsDesktopInfrastructureWindow(hwnd, className) &&
           !IsTaskbarWindow(hwnd);
}
bool IsLauncherProcess(ShellProcessKind kind) {
    return kind == ShellProcessKind::StartMenu || kind == ShellProcessKind::Search;
}

// Start and Search can use non-activating windows. A background host can
// also stay mapped after dismissal, so WS_VISIBLE alone isn't sufficient.
HMONITOR VisibleLauncherMonitor(HWND hwnd, ShellProcessKind kind) {
    if (!IsLauncherProcess(kind) || !IsWindowVisible(hwnd) || IsIconic(hwnd) || IsWindowCloaked(hwnd))
        return nullptr;
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    RECT rect{}, panel{};
    if (!monitor || !GetMonitorInfoW(monitor, &info) || !GetWindowRect(hwnd, &rect) ||
        !IntersectRect(&panel, &rect, &info.rcMonitor)) return nullptr;
    const LONG w = panel.right - panel.left, h = panel.bottom - panel.top;
    if (w < 2 || h < 2) return nullptr;
    auto belongs = [hwnd](HWND window) {
        return window && (window == hwnd || GetAncestor(window, GA_ROOT) == hwnd ||
                          GetAncestor(window, GA_ROOTOWNER) == hwnd);
    };
    if (belongs(GetForegroundWindow())) return monitor;
    GUITHREADINFO input{};
    input.cbSize = sizeof(input);
    if (GetGUIThreadInfo(0, &input) && belongs(input.hwndFocus)) return monitor;
    const LONG x = panel.left + w / 2, y = panel.top + h / 2;
    const POINT probes[] = {{x,y}, {x - w/4,y}, {x + w/4,y}, {x,y - h/4}, {x,y + h/4}};
    for (POINT point : probes) {
        if (belongs(WindowFromPoint(point))) return monitor;
    }
    return nullptr;
}

bool IsShellSurfaceEventWindow(HWND hwnd, const WCHAR* className,
                               ShellProcessKind processKind) {
    if (!hwnd || !className) return false;
    if (IsLauncherProcess(processKind)) return true;
    const bool isShellProcess =
        processKind == ShellProcessKind::Explorer ||
        processKind == ShellProcessKind::KnownShell;
    if (!isShellProcess) return false;
    if (IsTaskbarPopupClass(className)) {
        const bool genericPopup =
            wcscmp(className, L"#32768") == 0 ||
            wcscmp(className, L"#32771") == 0 ||
            wcscmp(className, L"Xaml_WindowedPopupClass") == 0;
        return !genericPopup || IsPopupOwnedByTaskbar(hwnd);
    }
    if (IsAltTabClass(className)) return true;
    if (wcsncmp(className, L"XamlExplorerHostIslandWindow",
                wcslen(L"XamlExplorerHostIslandWindow")) == 0) {
        if (wcscmp(className, L"XamlExplorerHostIslandWindow") == 0) {
            return true;
        }
        RECT rect = {};
        return
            GetWindowRect(hwnd, &rect) &&
            rect.right > rect.left && rect.bottom > rect.top;
    }
    return wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0 &&
           processKind == ShellProcessKind::KnownShell;
}
bool IsShellSurfaceWindow(HWND hwnd, const WCHAR* className,
                           ShellProcessKind processKind) {
    return hwnd && className && IsWindowVisible(hwnd) &&
           IsShellSurfaceEventWindow(hwnd, className, processKind);
}

bool IsPopupOwnedByTaskbar(HWND hwnd) {
    HWND owner = GetWindow(hwnd, GW_OWNER);
    while (owner) {
        if (IsTaskbarWindow(GetAncestor(owner, GA_ROOT))) return true;
        owner = GetWindow(owner, GW_OWNER);
    }
    return false;
}
bool MarkShellSurfaceOnMonitors(HWND hwnd, const WCHAR* className,
                                 ShellProcessKind processKind,
                                 const MonitorList& monitors,
                                 HWND* shellSurfaceOnMonitor) {
    if (!shellSurfaceOnMonitor || !IsShellSurfaceEventWindow(hwnd, className, processKind)) return false;
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || IsWindowCloaked(hwnd)) return true;
    // Search and Explorer's XAML islands can stay mapped after their UI is dismissed.
    // Only the active surface (or its owned popup) represents interaction.
    if (processKind == ShellProcessKind::Explorer &&
         wcsncmp(className, L"XamlExplorerHostIslandWindow", wcslen(L"XamlExplorerHostIslandWindow")) == 0) {
        HWND foreground = GetForegroundWindow();
        if (!foreground || (foreground != hwnd && GetAncestor(foreground, GA_ROOTOWNER) != hwnd))
            return true;
    }
    RECT rect = {};
    if (!GetWindowRect(hwnd, &rect)) return true;
    for (size_t i = 0; i < monitors.count; ++i) {
        RECT intersection = {};
        if (IntersectRect( &intersection, &rect, &monitors.entries[i].rect )) shellSurfaceOnMonitor[i] = hwnd;
    }
    return true;
}
bool IsApplicationWindowCandidate(
    HWND hwnd,
    const WCHAR* className,
    ShellProcessKind processKind,
    bool allowCloaked = false) {
    if ( !hwnd || !className || !IsWindowVisible(hwnd) || IsIconic(hwnd) ) return false;
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ( GetWindow(hwnd, GW_OWNER) != nullptr && !(exStyle & WS_EX_APPWINDOW) ) return false;
    if (IsDesktopInfrastructureWindow( hwnd, className )) return false;
    if (IsShellSurfaceWindow( hwnd, className, processKind ) || IsTaskbarPopupClass(className)) return false;
    if (IsShellChromeClass(className) || IsTaskbarWindow(hwnd)) return false;
    if (exStyle & WS_EX_TOOLWINDOW) return false;
    return allowCloaked || !IsWindowCloaked(hwnd);
}
constexpr wchar_t kWindowsAnimationsSessionProp[] =
    L"windows-animations.AnimationSessionV1";
constexpr wchar_t kWindowsAnimationsClosedProp[] =
    L"windows-animations.Closed";
constexpr wchar_t kWindowsAnimationsCloseBypassProp[] =
    L"windows-animations.CloseBypass";
constexpr wchar_t kWindowsAnimationsAnimationGhostProp[] =
    L"windows-animations.AnimationGhostV1";

bool HasWindowsAnimationsAnimationSession(HWND hwnd) {
    return hwnd &&
           GetPropW(hwnd, kWindowsAnimationsSessionProp) != nullptr;
}

bool IsWindowsAnimationsCloseSession(HWND hwnd) {
    if (!hwnd) return false;
    return
        GetPropW(hwnd, kWindowsAnimationsClosedProp) != nullptr ||
        GetPropW(hwnd, kWindowsAnimationsCloseBypassProp) != nullptr;
}
bool IsWindowsAnimationsMinimizeSuppressedWindow(HWND hwnd) {
    if (!hwnd || !g_minimizingWindow) return false;
    const bool minimizeTransitionActive =
        g_minimizeInProgress ||
        (g_lastMinimizeTransitionTick != 0 &&
         GetTickCount64() - g_lastMinimizeTransitionTick <
             kTaskbarIntegrityGuardMs);
    if (!minimizeTransitionActive) return false;
    if (hwnd == g_minimizingWindow) return true;
    const HANDLE ghostTarget =
        GetPropW(hwnd, kWindowsAnimationsAnimationGhostProp);
    return ghostTarget &&
           reinterpret_cast<HWND>(ghostTarget) == g_minimizingWindow;
}

bool IsWindowsAnimationsActiveSessionCandidate(
    HWND hwnd, const WCHAR* className, ShellProcessKind processKind) {
    if (!hwnd || !className || !HasWindowsAnimationsAnimationSession(hwnd)) {
        return false;
    }
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (GetWindow(hwnd, GW_OWNER) != nullptr && !(exStyle & WS_EX_APPWINDOW)) return false;
    if (IsDesktopInfrastructureWindow(hwnd, className)) return false;
    if (IsShellSurfaceWindow(hwnd, className, processKind) ||
        IsTaskbarPopupClass(className)) return false;
    if (IsShellChromeClass(className) || IsTaskbarWindow(hwnd)) return false;
    if (exStyle & WS_EX_TOOLWINDOW) return false;
    return true;
}
struct WindowsAnimationsCloseScanContext {
    HMONITOR* closingMonitors;
    size_t* closingMonitorCount;
};
bool AddWindowsAnimationsCloseMonitor(HWND target,
                                       HMONITOR* closingMonitors,
                                       size_t* closingMonitorCount) {
    if (!target || !closingMonitors || !closingMonitorCount ||
        !HasWindowsAnimationsAnimationSession(target) ||
        !IsWindowsAnimationsCloseSession(target)) {
        return false;
    }
    const HMONITOR monitor =
        MonitorFromWindow(target, MONITOR_DEFAULTTONEAREST);
    if (!monitor) return false;
    for (size_t i = 0; i < *closingMonitorCount; ++i) {
        if (closingMonitors[i] == monitor) return true;
    }
    if (*closingMonitorCount >= kMaxTaskbars) return false;
    closingMonitors[(*closingMonitorCount)++] = monitor;
    return true;
}

BOOL CALLBACK ScanWindowsAnimationsCloseProc(HWND hwnd, LPARAM lParam) {
    auto* context =
        reinterpret_cast<WindowsAnimationsCloseScanContext*>(lParam);
    if (!context || !context->closingMonitors ||
        !context->closingMonitorCount || !hwnd) {
        return TRUE;
    }
    AddWindowsAnimationsCloseMonitor(
        hwnd, context->closingMonitors, context->closingMonitorCount);
    const HANDLE ghostTarget =
        GetPropW(hwnd, kWindowsAnimationsAnimationGhostProp);
    if (ghostTarget) {
        HWND target = reinterpret_cast<HWND>(ghostTarget);
        if (target && IsWindow(target)) {
            AddWindowsAnimationsCloseMonitor(
                target, context->closingMonitors,
                context->closingMonitorCount);
        }
    }
    return TRUE;
}
bool ScanWindowsAnimationsCloseOnce(HMONITOR* closingMonitors,
                                    size_t* closingMonitorCount) {
    if (!closingMonitors || !closingMonitorCount) return false;
    *closingMonitorCount = 0;
    for (size_t i = 0; i < kMaxTaskbars; ++i) closingMonitors[i] = nullptr;
    WindowsAnimationsCloseScanContext context = {
        closingMonitors, closingMonitorCount};
    EnumWindows(ScanWindowsAnimationsCloseProc, reinterpret_cast<LPARAM>(&context));
    return *closingMonitorCount != 0;
}

bool IsMonitorInWindowsAnimationsCloseGuard(HMONITOR monitor) {
    if (!monitor || !g_windowsAnimationsCloseActive) return false;
    for (size_t i = 0; i < g_windowsAnimationsCloseMonitorCount; ++i) {
        if (g_windowsAnimationsCloseMonitors[i] == monitor) return true;
    }
    return false;
}

// The close-session scan is intentionally burst-based: a SHOW of an animation
// ghost arms it, and the grace period keeps it alive until the close settles.
bool RefreshWindowsAnimationsCloseGuard() {
    HMONITOR closingMonitors[kMaxTaskbars] = {};
    size_t closingMonitorCount = 0;
    const bool active = ScanWindowsAnimationsCloseOnce(
        closingMonitors, &closingMonitorCount);
    const ULONGLONG now = GetTickCount64();
    if (active) {
        g_windowsAnimationsCloseActive = true;
        g_windowsAnimationsCloseMonitorCount = closingMonitorCount;
        for (size_t i = 0; i < kMaxTaskbars; ++i) {
            g_windowsAnimationsCloseMonitors[i] =
                i < closingMonitorCount ? closingMonitors[i] : nullptr;
        }
        g_windowsAnimationsCloseLastSeenTick = now;
        ArmTaskbarIntegrityGuard();
        const ULONGLONG probeDeadline =
            now + kWindowsAnimationsCloseProbeBurstMs;
        if (probeDeadline > g_windowsAnimationsCloseProbeDeadline) {
            g_windowsAnimationsCloseProbeDeadline = probeDeadline;
        }
        return true;
    }
    if (g_windowsAnimationsCloseActive &&
        g_windowsAnimationsCloseLastSeenTick != 0 &&
        now - g_windowsAnimationsCloseLastSeenTick <
            kWindowsAnimationsCloseGuardGraceMs) {
        return true;
    }
    if (g_windowsAnimationsCloseActive) {
        g_windowsAnimationsCloseActive = false;
        g_windowsAnimationsCloseMonitorCount = 0;
        for (size_t i = 0; i < kMaxTaskbars; ++i) {
            g_windowsAnimationsCloseMonitors[i] = nullptr;
        }
        g_windowsAnimationsCloseLastSeenTick = 0;
    }
    return false;
}
struct ScanContext {
    const MonitorList* monitors;
    WindowScanResult* result;
    ShellProcessKindCache* processCache;
};

bool IsFullscreenGeometryForMonitor(HWND hwnd, const MonitorEntry& monitorEntry) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    // A borderless maximized app can fill the monitor after reclaiming the strip.
    // It still participates in maximized hover reveal.
    if (g_settings.hideWhenMaximized && IsZoomed(hwnd)) {
        for (size_t i = 0; i < g_taskbarStateCount; ++i) {
            const auto& state = g_taskbarStates[i];
            if (state.monitor == monitorEntry.monitor && HideMaximizedOnSlot(state.monitorNumber))
                return false;
        }
    }
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_CAPTION) != 0 || (style & WS_THICKFRAME) != 0) return false;
    RECT rect = {};
    if (!GetWindowRect(hwnd, &rect) || rect.right <= rect.left ||
        rect.bottom <= rect.top) {
        return false;
    }
    constexpr LONG kFullscreenTolerance = 2;
    return abs(rect.left - monitorEntry.rect.left) <= kFullscreenTolerance &&
           abs(rect.top - monitorEntry.rect.top) <= kFullscreenTolerance &&
           abs(rect.right - monitorEntry.rect.right) <= kFullscreenTolerance &&
           abs(rect.bottom - monitorEntry.rect.bottom) <= kFullscreenTolerance;
}

bool IsFullscreenWindowForMonitor( HWND hwnd, const MonitorEntry& monitorEntry, ShellProcessKind processKind ) {
    if ( !hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd) ) return false;
    WCHAR className[256] = {};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) == 0) return false;
    if (IsDesktopInfrastructureWindow(hwnd, className) ||
        IsShellChromeClass(className) ||
        IsShellSurfaceWindow(hwnd, className, processKind) ||
        IsTaskbarWindow(hwnd)) {
        return false;
    }
    return IsFullscreenGeometryForMonitor(hwnd, monitorEntry);
}

int FindFullscreenOwnerIndex(HMONITOR monitor) {
    if (!monitor) return -1;
    for (size_t i = 0; i < kMaxMonitorNumbers; ++i) {
        if (g_fullscreenOwners[i].monitor == monitor) return static_cast<int>(i);
    }
    return -1;
}

bool IsFullscreenOwnerOnSameMonitor(HWND hwnd, HMONITOR monitor) {
    if (!hwnd || !IsWindow(hwnd) || !monitor) return false;
    return MonitorFromWindow( hwnd, MONITOR_DEFAULTTONEAREST ) == monitor;
}

bool IsFullscreenOwnerActive(HMONITOR monitor) {
    const int index = FindFullscreenOwnerIndex(monitor);
    if (index < 0 || !g_fullscreenOwners[index].hwnd) return false;
    HWND owner = g_fullscreenOwners[index].hwnd;
    if (!IsFullscreenOwnerOnSameMonitor(owner, monitor) || IsIconic(owner)) return false;
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(monitor, &mi)) return false;
    MonitorEntry monitorEntry = { monitor, mi.rcMonitor };
    return IsFullscreenGeometryForMonitor(owner, monitorEntry);
}

void ClearFullscreenOwnerAtIndex(size_t index) {
    if (index >= kMaxMonitorNumbers) return;
    HWINEVENTHOOK hook = g_fullscreenLocationHooks[index];
    g_fullscreenLocationHooks[index] = nullptr;
    g_fullscreenOwners[index] = {};
    if (hook) UnhookWinEvent(hook);
}

void InstallFullscreenLocationHook(size_t index) {
    if (index >= kMaxMonitorNumbers || !g_fullscreenOwners[index].hwnd) return;
    SafeUnhookWinEvent(g_fullscreenLocationHooks[index]);
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId( g_fullscreenOwners[index].hwnd, &processId );
    if (!processId || !threadId) return;
    g_fullscreenLocationHooks[index] = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
        WinEventProc, processId, threadId, WINEVENT_OUTOFCONTEXT);
    if (!g_fullscreenLocationHooks[index]) {
        Wh_Log(L"Failed to install fullscreen location WinEvent hook for owner %p",
               g_fullscreenOwners[index].hwnd);
    }
}

void SetFullscreenOwner(HMONITOR monitor, HWND hwnd) {
    if (!monitor || !hwnd) return;
    int index = FindFullscreenOwnerIndex(monitor);
    if (index < 0) {
        for (size_t i = 0; i < kMaxMonitorNumbers; ++i) {
            if (!g_fullscreenOwners[i].monitor) {
                index = static_cast<int>(i);
                break;
            }
        }
    }
    if (index >= 0) {
        if (g_fullscreenOwners[index].hwnd != hwnd) SafeUnhookWinEvent(g_fullscreenLocationHooks[index]);
        g_fullscreenOwners[index].monitor = monitor;
        g_fullscreenOwners[index].hwnd = hwnd;
        if (!g_fullscreenLocationHooks[index]) InstallFullscreenLocationHook(static_cast<size_t>(index));
    }
}

void ClearFullscreenOwnersForWindow(HWND hwnd) {
    if (!hwnd) return;
    for (size_t i = 0; i < kMaxMonitorNumbers; ++i) {
        if (g_fullscreenOwners[i].hwnd == hwnd) ClearFullscreenOwnerAtIndex(i);
    }
}
void ValidateFullscreenOwnerForMonitor(
    HMONITOR monitor, const MonitorList& monitors,
    ShellProcessKindCache& processCache) {
    const int index = FindFullscreenOwnerIndex(monitor);
    if (index < 0 || !g_fullscreenOwners[index].hwnd) return;
    HWND owner = g_fullscreenOwners[index].hwnd;
    if (!IsFullscreenOwnerOnSameMonitor(owner, monitor)) {
        ClearFullscreenOwnerAtIndex(static_cast<size_t>(index));
        return;
    }
    HWND foreground = GetForegroundWindow();
    if (foreground != owner) {
        return;
    }
    for (size_t monitorIndex = 0; monitorIndex < monitors.count; ++monitorIndex) {
        if (monitors.entries[monitorIndex].monitor != monitor) continue;
        DWORD pid = 0;
        GetWindowThreadProcessId(owner, &pid);
        if (!IsFullscreenWindowForMonitor(
                owner, monitors.entries[monitorIndex],
                GetShellProcessKindCached(processCache, pid))) {
            ClearFullscreenOwnerAtIndex(static_cast<size_t>(index));
        }
        break;
    }
}

void ClearInvalidFullscreenWindowCache(const MonitorList& monitors) {
    for (size_t i = 0; i < kMaxMonitorNumbers; ++i) {
        if (!g_fullscreenOwners[i].monitor) continue;
        HMONITOR monitor = g_fullscreenOwners[i].monitor;
        HWND owner = g_fullscreenOwners[i].hwnd;
        bool monitorStillPresent = false;
        for (size_t monitorIndex = 0; monitorIndex < monitors.count; ++monitorIndex) {
            if (monitors.entries[monitorIndex].monitor == monitor) {
                monitorStillPresent = true;
                break;
            }
        }
        if (!monitorStillPresent || !IsFullscreenOwnerOnSameMonitor(owner, monitor)) ClearFullscreenOwnerAtIndex(i);
    }
}

bool IsTaskbarWindow(HWND hwnd) {
    if (!hwnd) return false;
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        if (g_taskbarStates[i].hwnd == hwnd) return true;
    }
    WCHAR className[256] = {};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) == 0) return false;
    return
        wcscmp(className, L"Shell_TrayWnd") == 0 || wcscmp(className, L"Shell_SecondaryTrayWnd") == 0;
}
void ClearFullscreenOwnerForForegroundApplication(
    HWND hwnd,
    ShellProcessKindCache& processCache) {
    WCHAR className[256] = {};
    DWORD pid = 0;
    if ( !hwnd || GetClassNameW(hwnd, className, ARRAYSIZE(className)) == 0 ) return;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!IsApplicationWindowCandidate( hwnd, className, GetShellProcessKindCached(processCache, pid) )) return;
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    const int ownerIndex = FindFullscreenOwnerIndex(monitor);
    if (ownerIndex < 0 || g_fullscreenOwners[ownerIndex].hwnd == hwnd) return;
    ClearFullscreenOwnerAtIndex(static_cast<size_t>(ownerIndex));
}

void NoteForegroundFullscreenWindow( const MonitorList& monitors, HWND hwnd, ShellProcessKindCache& processCache ) {
    if (!hwnd || !IsWindow(hwnd)) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    const ShellProcessKind processKind = GetShellProcessKindCached(processCache, pid);
    for (size_t i = 0; i < monitors.count; ++i) {
        if (IsFullscreenWindowForMonitor(hwnd, monitors.entries[i], processKind)) {
            SetFullscreenOwner(monitors.entries[i].monitor, hwnd);
        }
    }
}

void RefreshFullscreenWindowCache( const MonitorList& monitors, ShellProcessKindCache& processCache ) {
    ClearInvalidFullscreenWindowCache(monitors);
    HWND foreground = GetForegroundWindow();
    ClearFullscreenOwnerForForegroundApplication(foreground, processCache);
    if (foreground) {
        HMONITOR foregroundMonitor = MonitorFromWindow( foreground, MONITOR_DEFAULTTONEAREST );
        ValidateFullscreenOwnerForMonitor( foregroundMonitor, monitors, processCache );
    }
    NoteForegroundFullscreenWindow( monitors, foreground, processCache );
}
bool IsMeaningfulMonitorIntersection(const RECT& windowRect,
                                      const RECT& monitorRect) {
    RECT intersection = {};
    if (!IntersectRect(&intersection, &windowRect, &monitorRect)) {
        return false;
    }
    const LONG width = intersection.right - intersection.left;
    const LONG height = intersection.bottom - intersection.top;
    if (width <= 0 || height <= 0) {
        return false;
    }
    constexpr LONG kMinCrossMonitorDimension = 24;
    constexpr unsigned long long kMinWindowCoveragePercent = 5;
    const unsigned long long windowWidth =
        static_cast<unsigned long long>(windowRect.right - windowRect.left);
    const unsigned long long windowHeight =
        static_cast<unsigned long long>(windowRect.bottom - windowRect.top);
    const unsigned long long windowArea = windowWidth * windowHeight;
    const unsigned long long intersectionArea =
        static_cast<unsigned long long>(width) *
        static_cast<unsigned long long>(height);
    return
        width >= kMinCrossMonitorDimension &&
        height >= kMinCrossMonitorDimension &&
        windowArea != 0 &&
        intersectionArea * 100 >= windowArea * kMinWindowCoveragePercent;
}

BOOL CALLBACK ScanWindowsWithMonitorsProc(HWND hwnd, LPARAM lParam) {
    ScanContext* context = reinterpret_cast<ScanContext*>(lParam);
    if ( !context || !context->monitors || !context->result ) return TRUE;
    if (!IsWindowVisible(hwnd) && !HasWindowsAnimationsAnimationSession(hwnd)) return TRUE;
    WCHAR className[256] = {};
    if ( GetClassNameW(hwnd, className, ARRAYSIZE(className)) == 0 ) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    const ShellProcessKind processKind = GetShellProcessKindCached(*context->processCache, pid);
    if (IsLauncherProcess(processKind)) {
        HMONITOR monitor = VisibleLauncherMonitor(hwnd, processKind);
        const int index = FindMonitorIndex(*context->monitors, monitor);
        if (index >= 0) {
            context->result->launcherOnMonitor[index] = true;
            context->result->shellSurfaceOnMonitor[index] = hwnd;
        }
        return TRUE;
    }
    if (MarkShellSurfaceOnMonitors(
            hwnd, className, processKind, *context->monitors,
            context->result->shellSurfaceOnMonitor)) {
        return TRUE;
    }
    if (IsWindowsAnimationsMinimizeSuppressedWindow(hwnd)) {
        return TRUE;
    }
    if (IsWindowsAnimationsCloseSession(hwnd)) return TRUE;
    if (IsWindowsAnimationsActiveSessionCandidate(hwnd, className, processKind)) {
        RECT sessionRect = {};
        if (GetWindowRect(hwnd, &sessionRect) &&
            sessionRect.right > sessionRect.left &&
            sessionRect.bottom > sessionRect.top) {
            for (size_t i = 0; i < context->monitors->count; ++i) {
                if (IsMeaningfulMonitorIntersection(
                        sessionRect, context->monitors->entries[i].rect)) {
                    context->result->applicationOnMonitor[i] = hwnd;
                }
            }
            if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || IsWindowCloaked(hwnd)) {
                const HMONITOR sessionMonitor =
                    MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
                for (size_t i = 0; i < context->monitors->count; ++i) {
                    if (context->monitors->entries[i].monitor == sessionMonitor) {
                        context->result->applicationOnMonitor[i] = hwnd;
                        break;
                    }
                }
            }
            return TRUE;
        }
    }
    if (!IsApplicationWindowCandidate(hwnd, className, processKind)) {
        return TRUE;
    }
    RECT rect = {};
    if ( !GetWindowRect( hwnd, &rect ) || rect.right <= rect.left || rect.bottom <= rect.top ) return TRUE;
    WINDOWPLACEMENT placement = {};
    placement.length = sizeof(placement);
    if ( GetWindowPlacement(hwnd, &placement) && placement.showCmd == SW_SHOWMAXIMIZED ) {
        HMONITOR windowMonitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        for ( size_t i = 0; i < context->monitors->count; ++i ) {
            if ( context->monitors->entries[i].monitor == windowMonitor ) {
                if (!context->result->applicationOnMonitor[i])
                    context->result->maximizedOnMonitor[i] = true;
                context->result->applicationOnMonitor[i] = hwnd;
                return TRUE;
            }
        }
        return TRUE;
    }
    for ( size_t i = 0; i < context->monitors->count; ++i ) {
        if (IsMeaningfulMonitorIntersection(
                rect, context->monitors->entries[i].rect)) {
            context->result->applicationOnMonitor[i] = hwnd;
        }
    }
    return TRUE;
}

void ScanWindowsOnce(const MonitorList& monitors, WindowScanResult& result) {
    result = {};
    ShellProcessKindCache processCache = {};
    RefreshFullscreenWindowCache(monitors, processCache);
    for (size_t i = 0; i < monitors.count; ++i) {
        result.fullscreenOnMonitor[i] =
            IsFullscreenOwnerActive(monitors.entries[i].monitor);
    }
    ScanContext context = {
        &monitors, &result, &processCache
    };
    EnumWindows(ScanWindowsWithMonitorsProc, reinterpret_cast<LPARAM>(&context));
    // Some builds put keyboard focus in a launcher child while Explorer
    // owns the top-level frame. Attribute that panel to the child's display.
    GUITHREADINFO input{};
    input.cbSize = sizeof(input);
    if (GetGUIThreadInfo(0, &input) && input.hwndFocus && IsWindowVisible(input.hwndFocus)) {
        DWORD focusPid = 0;
        GetWindowThreadProcessId(input.hwndFocus, &focusPid);
        const auto kind = GetShellProcessKindCached(processCache, focusPid);
        if (IsLauncherProcess(kind)) {
            HWND frame = GetAncestor(input.hwndFocus, GA_ROOT);
            if (frame && IsWindowVisible(frame) && !IsIconic(frame) && !IsWindowCloaked(frame)) {
                const int index = FindMonitorIndex(monitors, MonitorFromWindow(input.hwndFocus, MONITOR_DEFAULTTONULL));
                if (index >= 0) {
                    result.launcherOnMonitor[index] = true;
                    result.shellSurfaceOnMonitor[index] = input.hwndFocus;
                }
            }
        }
    }
    HWND foreground = GetForegroundWindow();
    WCHAR foregroundClassName[256] = {};
    if (!foreground || !GetClassNameW(foreground, foregroundClassName, ARRAYSIZE(foregroundClassName))) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(foreground, &pid);
    const auto kind = GetShellProcessKindCached(processCache, pid);
    if (IsShellSurfaceEventWindow(foreground, foregroundClassName, kind)) {
        if (IsWindowVisible(foreground) && !IsIconic(foreground) && !IsWindowCloaked(foreground))
            result.activeShellMonitor = MonitorFromWindow(foreground, MONITOR_DEFAULTTONULL);
        return;
    }
    if (IsWindowsAnimationsCloseSession(foreground) ||
        IsWindowsAnimationsMinimizeSuppressedWindow(foreground) ||
        !IsApplicationWindowCandidate(foreground, foregroundClassName, kind)) return;
    const int index = FindMonitorIndex(monitors, MonitorFromWindow(foreground, MONITOR_DEFAULTTONEAREST));
    if (index >= 0 && !result.fullscreenOnMonitor[index]) {
        result.applicationOnMonitor[index] = foreground;
        result.maximizedOnMonitor[index] = IsZoomed(foreground) != FALSE;
    }
}

void RefreshTaskbarMonitorStates(const MonitorList& monitors) {
    int selectionSlots[kMaxMonitorNumbers] = {};
    BuildMonitorSelectionSlots(monitors, selectionSlots);
    TaskbarMonitorState oldStates[kMaxTaskbars] = {};
    const size_t oldCount = g_taskbarStateCount;
    for (size_t i = 0; i < oldCount; ++i) oldStates[i] = g_taskbarStates[i];
    g_taskbarStateCount = 0;
    auto addTaskbar = [&](HWND hwnd) {
        if ( !hwnd || g_taskbarStateCount >= kMaxTaskbars ) return;
        HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        TaskbarMonitorState state = {};
        state.hwnd = hwnd;
        state.monitor = monitor;
        const int logicalMonitorIndex = FindMonitorIndex(monitors, monitor);
        state.monitorNumber = logicalMonitorIndex >= 0
                ? selectionSlots[logicalMonitorIndex]
                : 0;
        for (size_t i = 0; i < oldCount; ++i) {
            if (oldStates[i].hwnd == hwnd) {
                state.hideForWindowState = oldStates[i].hideForWindowState;
                state.hiddenByMod = oldStates[i].hiddenByMod;
                break;
            }
        }
        g_taskbarStates[ g_taskbarStateCount++ ] = state;
    };
    HWND primary = nullptr;
    while ( (primary = FindWindowExW( nullptr, primary, L"Shell_TrayWnd", nullptr )) != nullptr ) addTaskbar(primary);
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(
                nullptr, secondary, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr) {
        addTaskbar(secondary);
    }
    if (g_keyboardTaskbarWindow) {
        bool keyboardTaskbarStillExists = false;
        for (size_t i = 0; i < g_taskbarStateCount; ++i) {
            if (g_taskbarStates[i].hwnd == g_keyboardTaskbarWindow) {
                keyboardTaskbarStillExists = true;
                break;
            }
        }
        if (!keyboardTaskbarStillExists) {
            g_keyboardTaskbarWindow = nullptr;
            g_taskbarForegroundKeyboardActivated = false;
        }
    }
    for (size_t i = 0; i < oldCount; ++i) {
        if (!oldStates[i].hiddenByMod || !oldStates[i].hwnd || !IsWindow(oldStates[i].hwnd)) continue;
        bool rediscovered = false;
        for (size_t j = 0; j < g_taskbarStateCount; ++j) {
            if (g_taskbarStates[j].hwnd == oldStates[i].hwnd) {
                rediscovered = true;
                break;
            }
        }
        if (!rediscovered) {
            if (!MakeTaskbarTransparent(oldStates[i].hwnd, false)) {
                Wh_Log(L"Undiscovered taskbar restore failed for %p", oldStates[i].hwnd);
                ForceRestoreTaskbar(oldStates[i].hwnd);
            }
        }
    }
}

bool IsNativeAutoHideEnabled() {
    APPBARDATA data = {};
    data.cbSize = sizeof(data);
    return (SHAppBarMessage(ABM_GETSTATE, &data) & ABS_AUTOHIDE) != 0;
}

void RefreshNativeAutoHideState() {
    g_nativeAutoHideEnabled = IsNativeAutoHideEnabled();
}

bool ShouldHideTaskbar(const TaskbarMonitorState& state) {
    return
        !g_settings.positionOnly && state.hwnd && state.monitor && (ShouldHideMonitor(state) || HideMaximizedOnSlot(state.monitorNumber)) &&
        GetTaskbarHoverRect(state.hwnd, state.monitor, nullptr) &&
        !g_nativeAutoHideEnabled;
}

void SetTaskbarState(TaskbarMonitorState& state, bool show) {
    if (!state.hwnd || !IsWindow(state.hwnd)) return;
    if (show) {
        if (!state.hiddenByMod) return;
        if (MakeTaskbarTransparent(state.hwnd, false) ||
            ForceRestoreTaskbar(state.hwnd)) {
            state.hiddenByMod = false;
        } else {
            Wh_Log(L"Taskbar restore failed for %p", state.hwnd);
        }
        return;
    }
    if (!state.hiddenByMod && !IsWindowVisible(state.hwnd)) return;
    if (MakeTaskbarTransparent(state.hwnd, true)) {
        state.hiddenByMod = true;
    } else {
        Wh_Log(L"Taskbar hide failed for %p", state.hwnd);
        if (state.hiddenByMod && ForceRestoreTaskbar(state.hwnd)) {
            state.hiddenByMod = false;
        }
    }
}
struct ShellPopupScanResult {
    bool visibleOnMonitor[kMaxMonitorNumbers];
};
struct PopupScanContext {
    const MonitorList* monitors;
    ShellPopupScanResult* result;
    ShellProcessKindCache* processCache;
};

BOOL CALLBACK ScanVisibleShellPopupsProc(HWND hwnd, LPARAM lParam) {
    auto* context = reinterpret_cast<PopupScanContext*>(lParam);
    if (!context || !context->monitors || !context->result || !IsWindowVisible(hwnd)) return TRUE;
    WCHAR className[256] = {};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) == 0 || !IsTaskbarPopupClass(className)) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (GetShellProcessKindCached(*context->processCache, pid) == ShellProcessKind::None) return TRUE;
    if (IsWindowCloaked(hwnd)) return TRUE;
    const bool genericPopup =
        wcscmp(className, L"#32768") == 0 ||
        wcscmp(className, L"#32771") == 0 ||
        wcscmp(className, L"Xaml_WindowedPopupClass") == 0;
    if (genericPopup && !IsPopupOwnedByTaskbar(hwnd)) return TRUE;
    RECT rect = {};
    if (!GetWindowRect(hwnd, &rect)) return TRUE;
    for (size_t i = 0; i < context->monitors->count; ++i) {
        RECT intersection = {};
        if (IntersectRect(&intersection, &rect,
                          &context->monitors->entries[i].rect)) {
            context->result->visibleOnMonitor[i] = true;
        }
    }
    return TRUE;
}

void ScanVisibleShellPopupsOnce(const MonitorList& monitors, ShellPopupScanResult& result) {
    result = {};
    ShellProcessKindCache processCache = {};
    PopupScanContext context = {&monitors, &result, &processCache};
    EnumWindows(ScanVisibleShellPopupsProc, reinterpret_cast<LPARAM>(&context));
}

int FindMonitorIndex(const MonitorList& monitors, HMONITOR monitor) {
    if (!monitor) return -1;
    for (size_t i = 0; i < monitors.count; ++i) {
        if (monitors.entries[i].monitor == monitor) return static_cast<int>(i);
    }
    return -1;
}

struct SharedEdgeContext {
    HMONITOR self;
    RECT screen;
    RECT probe;
    int edge;
    LONG deepDepth;
    HoverRevealZone* zone;
};

BOOL CALLBACK CollectSharedEdgeProc(HMONITOR m, HDC, LPRECT, LPARAM lp) {
    auto* ctx = reinterpret_cast<SharedEdgeContext*>(lp);
    if (!ctx || m == ctx->self ||
        ctx->zone->sharedRectCount >= kMaxMonitorNumbers) {
        return TRUE;
    }
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    RECT overlap{};
    if (!GetMonitorInfoW(m, &info) ||
        !IntersectRect(&overlap, &info.rcMonitor, &ctx->probe)) {
        return TRUE;
    }
    RECT deep{};
    switch (ctx->edge) {
        case ABE_LEFT:
            deep = {ctx->screen.left, overlap.top,
                    (std::min)(ctx->screen.right, ctx->screen.left + ctx->deepDepth),
                    overlap.bottom};
            break;
        case ABE_RIGHT:
            deep = {(std::max)(ctx->screen.left, ctx->screen.right - ctx->deepDepth),
                    overlap.top, ctx->screen.right, overlap.bottom};
            break;
        case ABE_TOP:
            deep = {overlap.left, ctx->screen.top, overlap.right,
                    (std::min)(ctx->screen.bottom, ctx->screen.top + ctx->deepDepth)};
            break;
        case ABE_BOTTOM:
            deep = {overlap.left,
                    (std::max)(ctx->screen.top, ctx->screen.bottom - ctx->deepDepth),
                    overlap.right, ctx->screen.bottom};
            break;
        default:
            return FALSE;
    }
    if (!IsRectEmpty(&deep)) {
        ctx->zone->sharedRects[ctx->zone->sharedRectCount++] = deep;
    }
    return TRUE;
}

// Collect deeper reveal rectangles only for the portions of the docked edge
// shared with another display, where the pointer does not stop at the last pixel.
// EnumDisplayMonitors is used instead of MonitorFromRect so partial and
// multi-monitor overlaps keep the exact span per neighbor.
void CollectSharedEdgeRevealRects(HMONITOR monitor, const RECT& screen,
                                  int edge, LONG deepDepth,
                                  HoverRevealZone* zone) {
    if (!zone) return;
    zone->sharedRectCount = 0;
    RECT probe = zone->baseRect;
    switch (edge) {
        case ABE_LEFT:   probe.left = screen.left - 1; probe.right = screen.left; break;
        case ABE_TOP:    probe.top = screen.top - 1;   probe.bottom = screen.top; break;
        case ABE_RIGHT:  probe.left = screen.right;    probe.right = screen.right + 1; break;
        case ABE_BOTTOM: probe.top = screen.bottom;    probe.bottom = screen.bottom + 1; break;
        default: return;
    }
    SharedEdgeContext ctx{monitor, screen, probe, edge, deepDepth, zone};
    EnumDisplayMonitors(nullptr, nullptr, CollectSharedEdgeProc,
                        reinterpret_cast<LPARAM>(&ctx));
}

bool GetTaskbarHoverRect(HWND taskbar, HMONITOR monitor, HoverRevealZone* zone, RECT* taskbarZone) {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    RECT bar{}, clipped{};
    if (!GetMonitorInfoW(monitor, &info) || !GetWindowRect(taskbar, &bar) ||
        !IntersectRect(&clipped, &bar, &info.rcMonitor)) return false;
    const RECT& screen = info.rcMonitor;
    const LONG width = clipped.right - clipped.left;
    const LONG height = clipped.bottom - clipped.top;
    UINT dpi = GetDpiForWindow(taskbar);
    if (!dpi) dpi = 96;
    const LONG tolerance = MulDiv(4, dpi, 96);
    const LONG margin = MulDiv(g_settings.hoverRevealDepthPx, dpi, 96);
    const LONG thinDepth = 1 + margin;
    auto fillZone = [&](const RECT& baseRect, int edge, LONG thickness,
                        const RECT& keepAliveRect) {
        if (zone) {
            zone->baseRect = baseRect;
            zone->sharedRectCount = 0;
            CollectSharedEdgeRevealRects(monitor, screen, edge,
                                         thickness + margin, zone);
        }
        if (taskbarZone) *taskbarZone = keepAliveRect;
    };
    // Explorer can report a short vertical window while rebuilding a
    // secondary tray. A configured side uses that monitor's entire edge.
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        const auto& state = g_taskbarStates[i];
        if (state.hwnd != taskbar || state.monitor != monitor || state.monitorNumber < 1 ||
            state.monitorNumber > static_cast<int>(kMaxMonitorNumbers)) continue;
        const int edge = g_settings.position[state.monitorNumber];
        if (edge != ABE_LEFT && edge != ABE_RIGHT) break;
        if (width >= (screen.right - screen.left) / 2 ||
            (edge == ABE_LEFT ? clipped.left - screen.left : screen.right - clipped.right) > tolerance)
            break; // Use the observed edge when Explorer uses another layout.
        RECT strip = screen;
        RECT keepAlive = screen;
        if (edge == ABE_LEFT) {
            strip.right = (std::min)(screen.right, screen.left + thinDepth);
            keepAlive.right = clipped.right;
        } else {
            strip.left = (std::max)(screen.left, screen.right - thinDepth);
            keepAlive.left = clipped.left;
        }
        fillZone(strip, edge, width, keepAlive);
        return true;
    }
    RECT strip = clipped;
    int edge = -1;
    LONG thickness = 0;
    if (width >= (screen.right - screen.left) / 2 &&
        height < (screen.bottom - screen.top) / 2 && width > height) {
        thickness = height;
        if (clipped.top - screen.top <= tolerance) {
            edge = ABE_TOP;
            strip.top = screen.top;
            strip.bottom = (std::min)(screen.bottom, screen.top + thinDepth);
        } else if (screen.bottom - clipped.bottom <= tolerance) {
            edge = ABE_BOTTOM;
            strip.bottom = screen.bottom;
            strip.top = (std::max)(screen.top, screen.bottom - thinDepth);
        } else return false;
    } else if (height >= (screen.bottom - screen.top) / 2 &&
               width < (screen.right - screen.left) / 2 && height > width) {
        thickness = width;
        if (clipped.left - screen.left <= tolerance) {
            edge = ABE_LEFT;
            strip.left = screen.left;
            strip.right = (std::min)(screen.right, screen.left + thinDepth);
        } else if (screen.right - clipped.right <= tolerance) {
            edge = ABE_RIGHT;
            strip.right = screen.right;
            strip.left = (std::max)(screen.left, screen.right - thinDepth);
        } else return false;
    } else return false;
    fillZone(strip, edge, thickness, clipped);
    return true;
}

bool IsPointNearTaskbarEdge(HWND taskbar, HMONITOR monitor, POINT pt) {
    HoverRevealZone zone{};
    return GetTaskbarHoverRect(taskbar, monitor, &zone) && PtInHoverRevealZone(zone, pt);
}

void UpdateCursorHoverSnapshot() {
    CursorHoverSnapshot snapshots[kMaxTaskbars] = {};
    size_t snapshotCount = 0;
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        if (snapshotCount >= kMaxTaskbars) break;
        const TaskbarMonitorState& state = g_taskbarStates[i];
        if (!ShouldRevealOnHover(state) || !state.hideForWindowState ||
            !ShouldHideTaskbar(state) ||
            IsFullscreenOwnerActive(state.monitor)) {
            continue;
        }
        CursorHoverSnapshot& snapshot = snapshots[snapshotCount++];
        snapshot.monitor = state.monitor;
        RECT taskbarRect = {};
        if (!GetTaskbarHoverRect(state.hwnd, state.monitor, &snapshot.revealZone, &taskbarRect)) {
            --snapshotCount;
            continue;
        }
        if (g_hoverActive && g_hoverMonitor == state.monitor) {
            snapshot.keepAliveRect = taskbarRect;
        }
    }
    AcquireSRWLockExclusive(&g_cursorHoverSnapshotLock);
    for (size_t i = 0; i < snapshotCount; ++i) g_cursorHoverSnapshots[i] = snapshots[i];
    g_cursorHoverSnapshotCount = snapshotCount;
    ReleaseSRWLockExclusive(&g_cursorHoverSnapshotLock);
}

bool IsCursorInConfiguredHoverZoneAtSnapshot(POINT pt, HMONITOR cursorMonitor,
                                             bool* inRevealRect = nullptr) {
    if (inRevealRect) *inRevealRect = false;
    if (!cursorMonitor) return false;
    AcquireSRWLockShared(&g_cursorHoverSnapshotLock);
    bool result = false;
    for ( size_t i = 0; i < g_cursorHoverSnapshotCount; ++i ) {
        const CursorHoverSnapshot& snapshot = g_cursorHoverSnapshots[i];
        if (snapshot.monitor != cursorMonitor) continue;
        const bool inReveal = PtInHoverRevealZone(snapshot.revealZone, pt);
        const bool inKeepAlive = !IsRectEmpty(&snapshot.keepAliveRect) &&
                                 PtInRect(&snapshot.keepAliveRect, pt) != FALSE;
        if (inRevealRect) *inRevealRect = inReveal;
        result = inReveal || inKeepAlive;
        break;
    }
    ReleaseSRWLockShared(&g_cursorHoverSnapshotLock);
    return result;
}

bool IsForegroundTransitionHoldActive(HMONITOR monitor) {
    if (!monitor || !g_foregroundTransitionMonitor ||
        g_foregroundTransitionDeadline == 0) {
        return false;
    }
    const ULONGLONG now = GetTickCount64();
    if (now >= g_foregroundTransitionDeadline) {
        g_foregroundTransitionWindow = nullptr;
        g_foregroundTransitionMonitor = nullptr;
        g_foregroundTransitionDeadline = 0;
        return false;
    }
    if (g_foregroundTransitionMonitor != monitor) return false;
    return true;
}

bool IsTrackedTaskbar(HWND hwnd, size_t* indexOut = nullptr) {
    if (!hwnd) return false;
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        if (g_taskbarStates[i].hwnd == hwnd) {
            if (indexOut) *indexOut = i;
            return true;
        }
    }
    return false;
}

bool IsTaskbarIntegrityProtected(HWND hwnd) {
    if (!hwnd) return false;
    for (size_t i = 0; i < g_taskbarIntegrityProtectedCount; ++i) {
        if (g_taskbarIntegrityProtected[i] == hwnd) return true;
    }
    return false;
}

void CaptureHiddenTaskbarsForIntegrityGuard() {
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        const TaskbarMonitorState& state = g_taskbarStates[i];
        if (!state.hwnd || !state.hiddenByMod ||
            !ShouldHideTaskbar(state)) {
            continue;
        }
        if (IsTaskbarIntegrityProtected(state.hwnd)) continue;
        if (g_taskbarIntegrityProtectedCount >= kMaxTaskbars) break;
        g_taskbarIntegrityProtected[g_taskbarIntegrityProtectedCount++] = state.hwnd;
    }
}

bool IsTaskbarInHoverRevealZone(const TaskbarMonitorState& state) {
    if (!ShouldRevealOnHover(state) || !state.hideForWindowState ||
        IsFullscreenOwnerActive(state.monitor)) {
        return false;
    }
    POINT cursorPoint = {};
    if (!GetCursorPos(&cursorPoint)) return false;
    const HMONITOR cursorMonitor =
        MonitorFromPoint(cursorPoint, MONITOR_DEFAULTTONEAREST);
    if (cursorMonitor != state.monitor) return false;
    return IsPointNearTaskbarEdge(state.hwnd, state.monitor, cursorPoint);
}

void RemoveTaskbarIntegrityProtection(HWND hwnd) {
    if (!hwnd) return;
    for (size_t i = 0; i < g_taskbarIntegrityProtectedCount; ++i) {
        if (g_taskbarIntegrityProtected[i] != hwnd) continue;
        for (size_t j = i + 1; j < g_taskbarIntegrityProtectedCount; ++j) {
            g_taskbarIntegrityProtected[j - 1] =
                g_taskbarIntegrityProtected[j];
        }
        --g_taskbarIntegrityProtectedCount;
        g_taskbarIntegrityProtected[g_taskbarIntegrityProtectedCount] = nullptr;
        break;
    }
}

void UpdateTaskbarIntegritySnapshot() {
    CaptureHiddenTaskbarsForIntegrityGuard();
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        TaskbarMonitorState& state = g_taskbarStates[i];
        if (!IsTaskbarIntegrityProtected(state.hwnd)) continue;
        if (!ShouldHideTaskbar(state) || IsTaskbarInHoverRevealZone(state)) {
            RemoveTaskbarIntegrityProtection(state.hwnd);
            continue;
        }
        if (!state.hiddenByMod &&
            (!ShouldHideMonitor(state) || !g_windowsAnimationsCloseActive ||
             IsMonitorInWindowsAnimationsCloseGuard(state.monitor))) {
            RemoveTaskbarIntegrityProtection(state.hwnd);
            continue;
        }
        if (MakeTaskbarTransparent(state.hwnd, true)) {
            state.hiddenByMod = true;
        } else if (!state.hiddenByMod) {
            RemoveTaskbarIntegrityProtection(state.hwnd);
        }
    }
}

void ArmTaskbarIntegrityGuard(DWORD durationMs) {
    if (!g_workerMessageWindow) return;
    const DWORD duration = durationMs == 0 ? 1 : durationMs;
    const ULONGLONG deadline = GetTickCount64() + duration;
    if (deadline > g_taskbarIntegrityDeadline) {
        g_taskbarIntegrityDeadline = deadline;
    }
    CaptureHiddenTaskbarsForIntegrityGuard();
    if (!SetTimer(g_workerMessageWindow, kTaskbarIntegrityTimerId,
                  kTaskbarIntegrityGuardIntervalMs, nullptr)) {
        Wh_Log(L"Taskbar integrity timer could not be armed");
    }
}

void CancelTaskbarIntegrityGuard() {
    g_taskbarIntegrityDeadline = 0;
    g_taskbarIntegrityProtectedCount = 0;
    for (size_t i = 0; i < kMaxTaskbars; ++i) {
        g_taskbarIntegrityProtected[i] = nullptr;
    }
    if (g_workerMessageWindow) {
        KillTimer(g_workerMessageWindow, kTaskbarIntegrityTimerId);
    }
}

HWND FocusedTaskbar() {
    GUITHREADINFO info{};
    info.cbSize = sizeof(info);
    HWND focus = GetGUIThreadInfo(0, &info) ? info.hwndFocus : nullptr;
    HWND root = focus ? GetAncestor(focus, GA_ROOT) : nullptr;
    if (root && IsTrackedTaskbar(root)) return root;
    HWND foreground = GetForegroundWindow();
    return IsTrackedTaskbar(foreground) ? foreground : nullptr;
}

void EndTaskbarKeyboardSession() {
    g_taskbarShortcutDeadline = 0;
    g_taskbarForegroundKeyboardActivated = false;
    g_keyboardTaskbarWindow = nullptr;
    CancelKeyboardTaskbarReleaseTimer();
}

bool AcceptTaskbarKeyboardFocus(HWND root) {
    if (!root) return false;
    if (g_taskbarForegroundKeyboardActivated && g_keyboardTaskbarWindow == root) return true;
    if (!g_taskbarShortcutDeadline || GetTickCount64() > g_taskbarShortcutDeadline) {
        const bool winDown = (GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000;
        if (!winDown || !((GetAsyncKeyState('T') | GetAsyncKeyState('B')) & 0x8000)) return false;
    }
    g_taskbarForegroundKeyboardActivated = true;
    g_keyboardTaskbarWindow = root;
    g_taskbarShortcutDeadline = 0;
    return true;
}

// WPF_RESTORETOMAXIMIZED carries the destination while IsZoomed still
// describes the old, minimized state.
bool RestoringToMaximized(HWND hwnd) {
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    return IsZoomed(hwnd) || (GetWindowPlacement(hwnd, &placement) &&
        (placement.showCmd == SW_SHOWMAXIMIZED ||
         (IsIconic(hwnd) && (placement.flags & WPF_RESTORETOMAXIMIZED))));
}

void UpdateTaskbarState() {
    ApplyPendingSettings();
    MonitorList monitors = GetCurrentMonitors();
    RefreshTaskbarMonitorStates(monitors);
    if (!g_settings.hideWhenMaximized && !g_settings.hideAllMonitors &&
        std::find(std::begin(g_settings.hideMonitor) + 1, std::end(g_settings.hideMonitor), true) ==
            std::end(g_settings.hideMonitor)) {
        g_hoverActive = false;
        g_hoverMonitor = nullptr;
        g_hoverDeadline = 0;
        ClearPendingHoverReveal();
        CancelHoverExpireTimer();
        for (size_t i = 0; i < g_taskbarStateCount; ++i)
            SetTaskbarState(g_taskbarStates[i], true);
        UpdateCursorHoverSnapshot();
        return;
    }
    WindowScanResult scan = {};
    ScanWindowsOnce(monitors, scan);
    const bool windowsAnimationsCloseActive =
        RefreshWindowsAnimationsCloseGuard();
    const auto& startMenuVisibleOnMonitor = scan.launcherOnMonitor;
    g_startMenuSessionActive = std::any_of(startMenuVisibleOnMonitor,
        startMenuVisibleOnMonitor + monitors.count, [](bool visible) { return visible; });
    if (!g_startMenuSessionActive) g_startMenuSessionWindow = nullptr;
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        TaskbarMonitorState& state = g_taskbarStates[i];
        const int index = FindMonitorIndex(monitors, state.monitor);
        state.hideForWindowState = index >= 0 && 
            ((ShouldHideMonitor(state) && (scan.fullscreenOnMonitor[index] || !scan.applicationOnMonitor[index])) ||
             (HideMaximizedOnSlot(state.monitorNumber) && scan.maximizedOnMonitor[index]));
    }
    if (g_restoringWindow && (GetTickCount64() >= g_restoreDeadline || !IsWindow(g_restoringWindow)))
        g_restoringWindow = nullptr;
    HMONITOR restoreMonitor = g_restoringWindow ?
        MonitorFromWindow(g_restoringWindow, MONITOR_DEFAULTTONEAREST) : nullptr;
    if (g_foregroundTransitionWindow) {
        const HMONITOR transitionMonitor = g_foregroundTransitionMonitor;
        if (IsForegroundTransitionHoldActive(transitionMonitor)) {
            const int transitionIndex =
                FindMonitorIndex(monitors, transitionMonitor);
            if (transitionIndex >= 0 &&
                !scan.fullscreenOnMonitor[transitionIndex]) {
                for (size_t i = 0; i < g_taskbarStateCount; ++i) {
                    if (g_taskbarStates[i].monitor == transitionMonitor &&
                        !(HideMaximizedOnSlot(g_taskbarStates[i].monitorNumber) &&
                          (scan.maximizedOnMonitor[transitionIndex] || RestoringToMaximized(g_foregroundTransitionWindow)))) {
                        g_taskbarStates[i].hideForWindowState = false;
                        break;
                    }
                }
            }
        }
    }
    const bool postMinimizeTaskbarForeground =
        g_lastMinimizeTransitionTick != 0 &&
        GetTickCount64() - g_lastMinimizeTransitionTick < 1000;
    if (g_lastMinimizeTransitionTick != 0 && !postMinimizeTaskbarForeground) {
        g_lastMinimizeTransitionTick = 0;
    }
    POINT cursorPoint = {};
    HMONITOR cursorMonitor = nullptr;
    if (GetCursorPos(&cursorPoint)) {
        cursorMonitor =
            MonitorFromPoint(cursorPoint, MONITOR_DEFAULTTONEAREST);
    }
    if (g_taskbarForegroundKeyboardActivated && FocusedTaskbar() != g_keyboardTaskbarWindow)
        EndTaskbarKeyboardSession();
    if (g_taskbarForegroundKeyboardActivated && g_keyboardTaskbarWindow) {
        for (size_t i = 0; i < g_taskbarStateCount; ++i) {
            if (g_taskbarStates[i].hwnd != g_keyboardTaskbarWindow) continue;
            g_taskbarStates[i].hideForWindowState = false;
            break;
        }
    }
    auto IsMonitorFullscreen = [&](HMONITOR monitor) {
        const int index = FindMonitorIndex(monitors, monitor);
        return index >= 0 && scan.fullscreenOnMonitor[index];
    };
    HMONITOR hoverMonitorBeforeRefresh = g_hoverMonitor;
    const bool hoverMonitorFullscreen =
        g_hoverActive && IsMonitorFullscreen(hoverMonitorBeforeRefresh);
    if (hoverMonitorFullscreen) {
        g_hoverActive = false;
        g_hoverMonitor = nullptr;
        g_hoverDeadline = 0;
        ClearPendingHoverReveal();
        CancelHoverExpireTimer();
    }
    HWND cursorTaskbar = nullptr;
    bool cursorHoverConfigured = false;
    bool cursorMonitorFullscreen = IsMonitorFullscreen(cursorMonitor);
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        const TaskbarMonitorState& state = g_taskbarStates[i];
        if (state.monitor != cursorMonitor || !state.hideForWindowState ||
            !ShouldHideTaskbar(state)) {
            continue;
        }
        cursorTaskbar = state.hwnd;
        cursorHoverConfigured = ShouldRevealOnHover(state);
        break;
    }
    HMONITOR pendingHoverMonitor = nullptr;
    ULONGLONG pendingHoverTick = 0;
    TakePendingHoverReveal(pendingHoverMonitor, pendingHoverTick);
    const ULONGLONG hoverNow = GetTickCount64();
    const bool recentEdgeHit =
        pendingHoverTick != 0 &&
        pendingHoverMonitor == cursorMonitor &&
        hoverNow >= pendingHoverTick &&
        hoverNow - pendingHoverTick <= kPendingHoverRevealWindowMs;
    HoverRevealZone hoverZone = {};
    RECT taskbarZone = {};
    const bool haveHoverZones =
        cursorTaskbar && cursorMonitor && cursorHoverConfigured &&
        !cursorMonitorFullscreen &&
        GetTaskbarHoverRect(cursorTaskbar, cursorMonitor, &hoverZone, &taskbarZone);
    const bool inRevealEdge =
        haveHoverZones &&
        (PtInHoverRevealZone(hoverZone, cursorPoint) ||
         (recentEdgeHit && PtInRect(&taskbarZone, cursorPoint)));
    const bool onRevealedTaskbar =
        haveHoverZones && g_hoverActive && g_hoverMonitor == cursorMonitor &&
        PtInRect(&taskbarZone, cursorPoint);
    const bool hovering = inRevealEdge || onRevealedTaskbar;
    bool shellPopupKeepAlive = false;
    ShellPopupScanResult shellPopups = {};
    if (hovering) {
        g_hoverActive = true;
        g_hoverMonitor = cursorMonitor;
        g_hoverDeadline = 0;
        CancelHoverExpireTimer();
        RemoveTaskbarIntegrityProtection(cursorTaskbar);
    } else if (g_hoverActive) {
        const ULONGLONG now = GetTickCount64();
        if (g_hoverDeadline == 0) {
            g_hoverDeadline = now + g_settings.autoHideDelayMs;
            if (g_settings.autoHideDelayMs > 0) {
                ArmHoverExpireTimer(g_settings.autoHideDelayMs);
            }
        }
        if (now >= g_hoverDeadline) {
            const bool ignorePostMinimizeShellPopup =
                g_lastMinimizeTransitionTick != 0 &&
                GetTickCount64() - g_lastMinimizeTransitionTick < 1000;
            if (!ignorePostMinimizeShellPopup) {
                ScanVisibleShellPopupsOnce(monitors, shellPopups);
            }
            const int hoverMonitorIndex =
                FindMonitorIndex(monitors, g_hoverMonitor);
            shellPopupKeepAlive =
                hoverMonitorIndex >= 0 &&
                shellPopups.visibleOnMonitor[hoverMonitorIndex];
            if (shellPopupKeepAlive) {
                g_hoverDeadline = now + 250;
                ArmHoverExpireTimer(250);
            } else {
                g_hoverActive = false;
                g_hoverMonitor = nullptr;
                g_hoverDeadline = 0;
                CancelHoverExpireTimer();
            }
        }
    }
    const HMONITOR revealMonitor = g_hoverActive ? g_hoverMonitor : nullptr;
    const bool transitionHoldForCrossMonitor =
        IsForegroundTransitionHoldActive(g_foregroundTransitionMonitor);
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        TaskbarMonitorState& state = g_taskbarStates[i];
        const int monitorIndex = FindMonitorIndex(monitors, state.monitor);
        const bool shellSurface =
            monitorIndex >= 0 && (scan.shellSurfaceOnMonitor[monitorIndex] || startMenuVisibleOnMonitor[monitorIndex]);
        const bool popupKeepsVisible =
            shellPopupKeepAlive && monitorIndex >= 0 &&
            shellPopups.visibleOnMonitor[monitorIndex] &&
            !scan.fullscreenOnMonitor[monitorIndex];
        const bool hoverKeepsVisible =
            state.monitor == revealMonitor &&
            !IsMonitorFullscreen(state.monitor);
        const bool startMenuKeepsVisible =
            monitorIndex >= 0 && startMenuVisibleOnMonitor[monitorIndex];
        const bool secondaryMonitorHasRealActivity =
            monitorIndex >= 0 &&
            (scan.applicationOnMonitor[monitorIndex] ||
             scan.fullscreenOnMonitor[monitorIndex]);
        const bool restoreKeepsVisible = restoreMonitor && state.monitor == restoreMonitor &&
            !IsMonitorFullscreen(state.monitor) &&
            !(HideMaximizedOnSlot(state.monitorNumber) &&
              ((monitorIndex >= 0 && scan.maximizedOnMonitor[monitorIndex]) || RestoringToMaximized(g_restoringWindow)));
        const bool keyboardTaskbarKeepsVisible =
            g_taskbarForegroundKeyboardActivated &&
            g_keyboardTaskbarWindow == state.hwnd;
        const bool closeGuardKeepsSecondaryHidden =
            windowsAnimationsCloseActive &&
            monitorIndex >= 0 &&
            !IsMonitorInWindowsAnimationsCloseGuard(state.monitor) &&
            !scan.applicationOnMonitor[monitorIndex] &&
            !scan.fullscreenOnMonitor[monitorIndex] &&
            ShouldHideMonitor(state) && ShouldHideTaskbar(state) &&
            !hoverKeepsVisible &&
            state.monitor != scan.activeShellMonitor && !startMenuKeepsVisible &&
            !keyboardTaskbarKeepsVisible && !restoreKeepsVisible;
        if (closeGuardKeepsSecondaryHidden) {
            state.hideForWindowState = true;
        }
        // A transition on the primary display must not override the
        // independent state of another display that still has a real app or
        // fullscreen owner. The integrity hold is only for a genuinely
        // desktop-only secondary monitor.
        const bool transitionKeepsSecondaryHidden =
            transitionHoldForCrossMonitor &&
            state.monitor != g_foregroundTransitionMonitor &&
            !secondaryMonitorHasRealActivity &&
            ShouldHideMonitor(state) && ShouldHideTaskbar(state) &&
            !hoverKeepsVisible &&
            state.monitor != scan.activeShellMonitor && !startMenuKeepsVisible &&
            !keyboardTaskbarKeepsVisible && !restoreKeepsVisible;
        if (transitionKeepsSecondaryHidden) {
            state.hideForWindowState = true;
        }
        const bool eligible = ShouldHideTaskbar(state);
        bool show =
            !state.hideForWindowState || !eligible || shellSurface ||
            hoverKeepsVisible || popupKeepsVisible || restoreKeepsVisible;
        if (transitionKeepsSecondaryHidden || closeGuardKeepsSecondaryHidden) {
            show = false;
        }
        if (show) {
            RemoveTaskbarIntegrityProtection(state.hwnd);
        }
        SetTaskbarState(state, show);
    }
    UpdateCursorHoverSnapshot();
}

void ArmWindowsAnimationsCloseProbeTimer(DWORD durationMs) {
    if (!g_workerMessageWindow) return;
    const DWORD duration = durationMs == 0 ? 1 : durationMs;
    const ULONGLONG deadline = GetTickCount64() + duration;
    if (deadline > g_windowsAnimationsCloseProbeDeadline) {
        g_windowsAnimationsCloseProbeDeadline = deadline;
    }
    if (!SetTimer(g_workerMessageWindow, kWindowsAnimationsCloseProbeTimerId,
                  kWindowsAnimationsCloseProbeIntervalMs, nullptr)) {
        Wh_Log(L"Windows animations close probe timer could not be armed");
    }
}

void CancelWindowsAnimationsCloseProbeTimer() {
    g_windowsAnimationsCloseProbeDeadline = 0;
    if (g_workerMessageWindow) {
        KillTimer(g_workerMessageWindow, kWindowsAnimationsCloseProbeTimerId);
    }
}

// Keep validation tied to an actual/recent transition. Outside these short
// windows a full UpdateTaskbarState() pass is unnecessary and expensive.
bool IsWindowTransitionValidationActive() {
    const ULONGLONG now = GetTickCount64();
    return
        IsForegroundTransitionHoldActive(g_foregroundTransitionMonitor) ||
        now < g_launcherProbeDeadline || (g_restoringWindow && now < g_restoreDeadline) ||
        g_windowsAnimationsCloseActive || g_minimizeInProgress ||
        (g_lastMinimizeTransitionTick != 0 &&
         now - g_lastMinimizeTransitionTick < 1000);
}

void ArmWindowTransitionValidation() {
    if (!g_workerMessageWindow) return;
    if (!IsWindowTransitionValidationActive()) {
        g_windowTransitionValidationAttempt = 0;
        KillTimer(g_workerMessageWindow, kWindowTransitionValidationTimerId);
        return;
    }
    static constexpr UINT kValidationDelaysMs[] = {16, 64, 128, 256, 512, 1000};
    if (g_windowTransitionValidationAttempt >= ARRAYSIZE(kValidationDelaysMs)) {
        g_windowTransitionValidationAttempt = 0;
        return;
    }
    const UINT delay =
        kValidationDelaysMs[g_windowTransitionValidationAttempt++];
    if (!SetTimer(
            g_workerMessageWindow, kWindowTransitionValidationTimerId,
            delay, nullptr)) {
        Wh_Log(L"Window transition validation timer could not be armed");
        g_windowTransitionValidationAttempt = 0;
    }
}

void ArmHoverExpireTimer(DWORD delayMs) {
    if (!g_workerMessageWindow) return;
    UINT delay = delayMs == 0 ? 1 : delayMs;
    if (!SetTimer(g_workerMessageWindow, kHoverExpireTimerId, delay, nullptr)) {
        Wh_Log(L"Hover expiry timer could not be armed");
    }
}

void CancelHoverExpireTimer() {
    if (g_workerMessageWindow) KillTimer(g_workerMessageWindow, kHoverExpireTimerId);
}

void ArmKeyboardTaskbarReleaseTimer() {
    if (!g_workerMessageWindow) return;
    if (!SetTimer(g_workerMessageWindow, kKeyboardTaskbarReleaseTimerId,
                  kKeyboardTaskbarReleaseDelayMs, nullptr)) {
        Wh_Log(L"Keyboard taskbar release timer could not be armed");
    }
}

void CancelKeyboardTaskbarReleaseTimer() {
    if (g_workerMessageWindow) {
        KillTimer(g_workerMessageWindow, kKeyboardTaskbarReleaseTimerId);
    }
}

HINSTANCE GetWorkerWindowModuleInstance() {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&GetWorkerWindowModuleInstance), &module)) {
        return nullptr;
    }
    return reinterpret_cast<HINSTANCE>(module);
}

void SafeUnhookWinEvent(HWINEVENTHOOK& hook) {
    if (hook) {
        UnhookWinEvent(hook);
        hook = nullptr;
    }
}

void InstallShellSurfaceHook() {
    SafeUnhookWinEvent(g_shellSurfaceHook);
    SafeUnhookWinEvent(g_shellSurfaceCloakHook);
    g_shellSurfaceHook = SetWinEventHook(
        EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE, nullptr, WinEventProc,
        0, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_shellSurfaceHook) {
        Wh_Log(L"Failed to install global shell surface WinEvent hook");
    }
    g_shellSurfaceCloakHook = SetWinEventHook(
        EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, WinEventProc,
        0, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_shellSurfaceCloakHook) {
        Wh_Log(L"Failed to install global shell surface cloak WinEvent hook");
    }
}

void InstallTaskbarFocusHook() {
    SafeUnhookWinEvent(g_taskbarFocusHook);
    g_taskbarFocusHook = SetWinEventHook(
        EVENT_OBJECT_FOCUS, EVENT_OBJECT_FOCUS, nullptr, WinEventProc,
        0, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_taskbarFocusHook) {
        Wh_Log(L"Failed to install global taskbar focus WinEvent hook");
    }
}

void InstallWindowDestroyHook() {
    SafeUnhookWinEvent(g_windowDestroyHook);
    g_windowDestroyHook = SetWinEventHook(
        EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY, nullptr, WinEventProc,
        0, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_windowDestroyHook) {
        Wh_Log(L"Failed to install global window-destroy WinEvent hook");
    }
}

void InstallForegroundLocationHook(HWND hwnd) {
    SafeUnhookWinEvent(g_foregroundLocationHook);
    g_foregroundLocationWindow = nullptr;
    if (!hwnd) return;
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(hwnd, &processId);
    if (!processId || !threadId) return;
    g_foregroundLocationHook = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
        WinEventProc, processId, threadId, WINEVENT_OUTOFCONTEXT);
    if (!g_foregroundLocationHook) {
        Wh_Log(L"Failed to install foreground location WinEvent hook for %p",
               hwnd);
        return;
    }
    g_foregroundLocationWindow = hwnd;
}

void SafeCloseHandle(HANDLE& handle) {
    if (handle) {
        CloseHandle(handle);
        handle = nullptr;
    }
}

void PostRefresh() {
    if (InterlockedExchange(&g_refreshPosted, 1) != 0) return;
    if (!PostThreadMessageW( g_workerThreadId, WM_APP_REFRESH, 0, 0 )) {
        InterlockedExchange(&g_refreshPosted, 0);
        Wh_Log(L"Failed to post refresh message to worker thread");
    }
}

bool HasHoverSnapshots() {
    AcquireSRWLockShared(&g_cursorHoverSnapshotLock);
    const bool result = g_cursorHoverSnapshotCount != 0;
    ReleaseSRWLockShared(&g_cursorHoverSnapshotLock);
    return result;
}

DWORD WINAPI CursorSamplingThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    bool lastHoverZone = false;
    bool lastInRevealRect = false;
    HMONITOR lastMonitor = nullptr;
    int cursorPositionFailures = 0;
    for (;;) {
        const bool hoverTrackingActive = HasHoverSnapshots();
        DWORD waitMs = hoverTrackingActive
                ? 50
                : 250;
        if (cursorPositionFailures >= 3) waitMs = 1000;
        DWORD waitResult = WaitForSingleObject(g_cursorStopEvent, waitMs);
        if (waitResult == WAIT_OBJECT_0) break;
        if (waitResult == WAIT_FAILED) {
            Wh_Log(L"Cursor sampler wait failed: %lu", GetLastError());
            break;
        }
        POINT pt = {};
        if (!GetCursorPos(&pt)) {
            ++cursorPositionFailures;
            continue;
        }
        cursorPositionFailures = 0;
        HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        bool inRevealRect = false;
        const bool hoverZone =
            IsCursorInConfiguredHoverZoneAtSnapshot(pt, monitor, &inRevealRect);
        if (inRevealRect && monitor &&
            (!lastInRevealRect || monitor != lastMonitor)) {
            SetPendingHoverReveal(monitor, GetTickCount64());
        }
        const bool changed = hoverZone != lastHoverZone || (hoverZone && monitor != lastMonitor);
        lastHoverZone = hoverZone;
        lastInRevealRect = inRevealRect;
        lastMonitor = monitor;
        if (changed) PostRefresh();
    }
    return 0;
}

bool IsAnyMouseButtonDown() {
    return
        (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0 ||
        (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0 ||
        (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
}

bool IsTaskbarMouseActivated(HWND hwnd) {
    if (!hwnd) return false;
    POINT cursorPoint = {};
    bool cursorOverTaskbar = false;
    if (GetCursorPos(&cursorPoint)) {
        HWND hit = WindowFromPoint(cursorPoint);
        cursorOverTaskbar = hit && GetAncestor(hit, GA_ROOT) == hwnd;
        if (!cursorOverTaskbar) {
            RECT taskbarRect = {};
            if (GetWindowRect(hwnd, &taskbarRect)) {
                cursorOverTaskbar = PtInRect(&taskbarRect, cursorPoint) != FALSE;
            }
        }
    }
    return cursorOverTaskbar || IsAnyMouseButtonDown();
}

// Use the input timestamp so dispatching a backlog after unlock cannot renew a shortcut.
ULONGLONG InputMessageTick() {
    const ULONGLONG now = GetTickCount64();
    const DWORD age = static_cast<DWORD>(now) - static_cast<DWORD>(GetMessageTime());
    return now - age;
}

// Observe taskbar navigation without registering or consuming Windows hotkeys.
// No key history or text is retained. Runs only in the active visibility worker.
void HandleNavigationKey(USHORT key, bool released) {
    if (key == VK_LWIN || key == VK_RWIN) {
        g_winChordDeadline = released ? 0 : InputMessageTick() + kWinChordGraceMs;
        return;
    }
    if (released) return;
    const bool recentWinPress = g_winChordDeadline && InputMessageTick() <= g_winChordDeadline;
    g_winChordDeadline = 0;
    if (key == VK_ESCAPE) {
        if (!g_taskbarForegroundKeyboardActivated && !g_taskbarShortcutDeadline) return;
        EndTaskbarKeyboardSession();
        PostRefresh();
        return;
    }
    const bool shortcut = (key == 'T' || key == 'B') && (recentWinPress ||
        ((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000));
    if (!shortcut && key != VK_TAB && key != VK_F6) {
        g_taskbarShortcutDeadline = 0;
        return;
    }
    HWND root = FocusedTaskbar();
    if (!shortcut && !root) {
        HWND foreground = GetForegroundWindow();
        WCHAR name[128]{};
        if (!foreground || !GetClassNameW(foreground, name, ARRAYSIZE(name)) ||
            !IsDesktopInfrastructureWindow(foreground, name)) return;
    }
    g_taskbarShortcutDeadline = InputMessageTick() + kTaskbarShortcutGraceMs;
    if (AcceptTaskbarKeyboardFocus(root)) {
        g_taskbarShortcutDeadline = 0;
        PostRefresh();
    }
}

bool IsShellSurfaceLifecycleEvent(DWORD event) {
    return event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_HIDE ||
           event == EVENT_OBJECT_CLOAKED || event == EVENT_OBJECT_UNCLOAKED;
}

bool IsShellSurfaceLifecycleShowEvent(DWORD event) {
    return event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_UNCLOAKED;
}

void CompleteMinimizeTransitionForWindow(HWND hwnd) {
    if (!hwnd || hwnd != g_minimizingWindow || !g_minimizeInProgress ||
        !IsIconic(hwnd)) {
        return;
    }

    // MINIMIZEEND is the restore event, not the completion of minimizing.
    // Mark the minimize transition complete as soon as the target is actually
    // minimized so keyboard taskbar navigation is not blocked until restore.
    g_minimizeInProgress = false;
    g_lastMinimizeTransitionTick = GetTickCount64();
    if (g_workerMessageWindow) {
        SetTimer(g_workerMessageWindow, kPostMinimizeReassertTimerId, 1200,
                 nullptr);
    }
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG idChild, DWORD, DWORD) {
    if (event == EVENT_OBJECT_FOCUS) {
        if (!hwnd) return;
        HWND root = GetAncestor(hwnd, GA_ROOT);
        if (!root) return;
        bool taskbarRoot = false;
        for (size_t i = 0; i < g_taskbarStateCount; ++i) {
            if (g_taskbarStates[i].hwnd == root) {
                taskbarRoot = true;
                break;
            }
        }
        if (!taskbarRoot && !IsTaskbarWindow(root)) {
            if (g_keyboardTaskbarWindow && !g_minimizeInProgress) {
                ArmKeyboardTaskbarReleaseTimer();
            } else {
                g_keyboardTaskbarWindow = nullptr;
                g_taskbarForegroundKeyboardActivated = false;
            }
            return;
        }
        if (!taskbarRoot) return;
        if (root == hwnd && idObject == OBJID_WINDOW && idChild == CHILDID_SELF) return;
        if (g_minimizeInProgress || IsAnyMouseButtonDown()) return;
        if (g_startMenuSessionActive) return;
        if (!AcceptTaskbarKeyboardFocus(root)) return;
        CancelKeyboardTaskbarReleaseTimer();
        PostRefresh();
        return;
    }
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF) return;
    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        if (!hwnd) return;
        MonitorList monitors = {};
        bool haveMonitors = false;
        bool ownerFound = false;
        for (size_t i = 0; i < kMaxMonitorNumbers; ++i) {
            if (g_fullscreenOwners[i].hwnd != hwnd) continue;
            ownerFound = true;
            if (!haveMonitors) {
                monitors = GetCurrentMonitors();
                haveMonitors = true;
            }
            const HMONITOR monitor = g_fullscreenOwners[i].monitor;
            const int monitorIndex = FindMonitorIndex(monitors, monitor);
            if (monitorIndex < 0 ||
                !IsFullscreenOwnerOnSameMonitor(hwnd, monitor) ||
                !IsFullscreenGeometryForMonitor(hwnd, monitors.entries[monitorIndex])) {
                ClearFullscreenOwnerAtIndex(i);
            }
        }
        const bool foregroundLocationEvent =
            hwnd == g_foregroundLocationWindow && hwnd == GetForegroundWindow();
        const bool minimizeTransitionActive =
            g_minimizeInProgress ||
            (g_lastMinimizeTransitionTick != 0 &&
             GetTickCount64() - g_lastMinimizeTransitionTick < 1000);
        if (foregroundLocationEvent && !minimizeTransitionActive) {
            g_foregroundTransitionWindow = hwnd;
            g_foregroundTransitionMonitor =
                MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            g_foregroundTransitionDeadline =
                GetTickCount64() + kTaskbarIntegrityGuardMs;
            ArmTaskbarIntegrityGuard();
        }
        if (ownerFound || foregroundLocationEvent) PostRefresh();
        return;
    }
    // Shell surfaces may transition through visibility or DWM cloak state.
    // Treat both forms as lifecycle changes so Start/Search can close without
    // waiting for an unrelated foreground or safety-poll event.
    if (IsShellSurfaceLifecycleEvent(event) && IsTaskbarWindow(hwnd)) {
        if (IsShellSurfaceLifecycleShowEvent(event)) {
            RefreshWindowsAnimationsCloseGuard();
            size_t taskbarIndex = 0;
            if (IsTrackedTaskbar(hwnd, &taskbarIndex) &&
                g_taskbarStates[taskbarIndex].hiddenByMod) {
                MakeTaskbarTransparent(hwnd, true);
                ArmTaskbarIntegrityGuard();
            }
        }
        PostRefresh();
        return;
    }
    if (IsShellSurfaceLifecycleEvent(event)) {
        if (event == EVENT_OBJECT_HIDE && hwnd &&
            hwnd == g_minimizingWindow && IsIconic(hwnd)) {
            CompleteMinimizeTransitionForWindow(hwnd);
        }
        if (event == EVENT_OBJECT_SHOW && hwnd &&
            GetPropW(hwnd, kWindowsAnimationsAnimationGhostProp)) {
            ArmWindowsAnimationsCloseProbeTimer();
        }
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        const ShellProcessKind processKind = EventShellProcessKind(pid);
        if (processKind == ShellProcessKind::None) return;
        WCHAR className[256] = {};
        if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) return;
        const bool isStartMenu =
            IsStartMenuShellWindow(hwnd, className, processKind);
        if (!isStartMenu &&
            !IsShellSurfaceEventWindow(hwnd, className, processKind)) {
            return;
        }
        if (IsLauncherProcess(processKind)) {
            // DWM layout and input routing may settle after SHOW/UNCLOAK.
            g_launcherProbeDeadline = GetTickCount64() + 650;
            g_windowTransitionValidationAttempt = 0;
            ArmWindowTransitionValidation();
        }
        const bool showLikeEvent = IsShellSurfaceLifecycleShowEvent(event);
        if (isStartMenu) {
            if (showLikeEvent) {
                g_startMenuSessionActive = true;
                g_startMenuSessionWindow = hwnd;
                g_taskbarForegroundKeyboardActivated = false;
                g_keyboardTaskbarWindow = nullptr;
                CancelKeyboardTaskbarReleaseTimer();
                g_lastMinimizeTransitionTick = 0;
            } else {
                if (!g_startMenuSessionWindow ||
                    g_startMenuSessionWindow == hwnd) {
                    g_startMenuSessionActive = false;
                    g_startMenuSessionWindow = nullptr;
                }
                g_taskbarForegroundKeyboardActivated = false;
                g_keyboardTaskbarWindow = nullptr;
                CancelKeyboardTaskbarReleaseTimer();
                g_lastMinimizeTransitionTick = 0;
                g_windowTransitionValidationAttempt = 0;
                ArmWindowTransitionValidation();
            }
            PostRefresh();
            return;
        }
        PostRefresh();
        return;
    }
    if (event == EVENT_OBJECT_DESTROY &&
        idObject == OBJID_WINDOW && idChild == CHILDID_SELF) {
        // A minimize target can disappear before the post-minimize guard
        // expires. Clear the stored HWND at destruction time so Windows HWND
        // reuse cannot make an unrelated new window inherit the suppression.
        if (hwnd == g_restoringWindow) g_restoringWindow = nullptr;
        if (hwnd == g_minimizingWindow) {
            g_minimizingWindow = nullptr;
        }
        bool isFullscreenOwner = false;
        for (size_t i = 0; i < kMaxMonitorNumbers; ++i) {
            if (g_fullscreenOwners[i].hwnd == hwnd) {
                isFullscreenOwner = true;
                break;
            }
        }
        const bool isLastForegroundApplication =
            hwnd && hwnd == g_lastForegroundApplicationWindow;
        const bool isPreviousForegroundApplication =
            hwnd && hwnd == g_previousForegroundApplicationWindow;
        const bool isKeyboardTaskbar = hwnd && hwnd == g_keyboardTaskbarWindow;
        const bool isTrackedTaskbar = hwnd && IsTrackedTaskbar(hwnd);
        const bool isStartMenuSessionWindow =
            hwnd && hwnd == g_startMenuSessionWindow;
        HMONITOR destroyedApplicationMonitor = nullptr;
        if (isLastForegroundApplication) {
            destroyedApplicationMonitor = g_lastForegroundApplicationMonitor;
        } else if (isPreviousForegroundApplication) {
            destroyedApplicationMonitor = g_previousForegroundApplicationMonitor;
        }
        if (hwnd == g_foregroundTransitionWindow) {
            g_foregroundTransitionWindow = nullptr;
        }
        if (!destroyedApplicationMonitor && !isKeyboardTaskbar &&
            !isTrackedTaskbar && !isStartMenuSessionWindow &&
            !isFullscreenOwner) {
            return;
        }
        if (isFullscreenOwner) {
            ClearFullscreenOwnersForWindow(hwnd);
        }
        if (hwnd == g_foregroundLocationWindow) {
            InstallForegroundLocationHook(nullptr);
        }
        if (destroyedApplicationMonitor) {
            g_foregroundTransitionWindow = nullptr;
            g_foregroundTransitionMonitor = destroyedApplicationMonitor;
            g_foregroundTransitionDeadline =
                GetTickCount64() + kTaskbarIntegrityGuardMs;
            ArmTaskbarIntegrityGuard();
        }
        if (isLastForegroundApplication) {
            g_lastForegroundApplicationWindow =
                g_previousForegroundApplicationWindow;
            g_lastForegroundApplicationMonitor =
                g_previousForegroundApplicationMonitor;
            g_previousForegroundApplicationWindow = nullptr;
            g_previousForegroundApplicationMonitor = nullptr;
        } else if (isPreviousForegroundApplication) {
            g_previousForegroundApplicationWindow = nullptr;
            g_previousForegroundApplicationMonitor = nullptr;
        }
        if (isStartMenuSessionWindow) {
            g_startMenuSessionActive = false;
            g_startMenuSessionWindow = nullptr;
        }
        if (isKeyboardTaskbar) {
            g_taskbarForegroundKeyboardActivated = false;
            g_keyboardTaskbarWindow = nullptr;
            CancelKeyboardTaskbarReleaseTimer();
        }
        if (isTrackedTaskbar) {
            g_hoverActive = false;
            g_hoverMonitor = nullptr;
            g_hoverDeadline = 0;
            ClearPendingHoverReveal();
            CancelHoverExpireTimer();
        }
        g_windowTransitionValidationAttempt = 0;
        ArmTaskbarIntegrityGuard();
        ArmWindowTransitionValidation();
        PostRefresh();
        return;
    }
    if (event == EVENT_SYSTEM_FOREGROUND) {
        WCHAR foregroundClassName[256] = {};
        if (hwnd) GetClassNameW(hwnd, foregroundClassName, ARRAYSIZE(foregroundClassName));
        if (g_minimizeInProgress && g_minimizingWindow) {
            if (hwnd == g_minimizingWindow && !IsIconic(hwnd)) {
                // The minimize target regained focus before becoming iconic.
                g_minimizeInProgress = false;
                g_lastMinimizeTransitionTick = GetTickCount64();
                if (g_workerMessageWindow) {
                    SetTimer(g_workerMessageWindow, kPostMinimizeReassertTimerId,
                             1200, nullptr);
                }
            } else if (hwnd != g_minimizingWindow && IsIconic(g_minimizingWindow)) {
                CompleteMinimizeTransitionForWindow(g_minimizingWindow);
            }
        }
        const bool postMinimizeTaskbarForeground =
            g_lastMinimizeTransitionTick != 0 &&
            GetTickCount64() - g_lastMinimizeTransitionTick < 1000;
        const bool minimizeTransitionActive =
            g_minimizeInProgress || postMinimizeTaskbarForeground;
        bool isTaskbarForeground = false;
        if (hwnd) {
            for (size_t i = 0; i < g_taskbarStateCount; ++i) {
                if (g_taskbarStates[i].hwnd == hwnd) {
                    isTaskbarForeground = true;
                    break;
                }
            }
        }
        if (!isTaskbarForeground) {
            if (hwnd == GetForegroundWindow() && g_taskbarForegroundKeyboardActivated && !FocusedTaskbar())
                EndTaskbarKeyboardSession();
            if (g_keyboardTaskbarWindow && !g_minimizeInProgress &&
                !postMinimizeTaskbarForeground) {
                ArmKeyboardTaskbarReleaseTimer();
            } else {
                g_taskbarForegroundKeyboardActivated = false;
                g_keyboardTaskbarWindow = nullptr;
            }
            DWORD pid = 0;
            if (hwnd) GetWindowThreadProcessId(hwnd, &pid);
            ShellProcessKindCache processCache = {};
            const ShellProcessKind foregroundProcessKind =
                GetShellProcessKindCached(processCache, pid);
            if (IsLauncherProcess(foregroundProcessKind)) g_launcherProbeDeadline = GetTickCount64() + 650;
            const bool foregroundIsShellSurface =
                hwnd && foregroundClassName[0] &&
                IsShellSurfaceWindow(
                    hwnd, foregroundClassName, foregroundProcessKind);
            const bool foregroundIsApplication =
                hwnd && foregroundClassName[0] &&
                !IsDesktopInfrastructureWindow(hwnd, foregroundClassName) &&
                !foregroundIsShellSurface &&
                !IsShellChromeClass(foregroundClassName) &&
                !IsTaskbarPopupClass(foregroundClassName) &&
                !IsTaskbarWindow(hwnd) &&
                IsApplicationWindowCandidate(
                    hwnd, foregroundClassName, foregroundProcessKind, true);
            if (foregroundIsApplication && hwnd == g_minimizingWindow &&
                !IsIconic(hwnd)) {
                g_minimizingWindow = nullptr;
            }
            if (foregroundIsApplication &&
                hwnd != g_lastForegroundApplicationWindow) {
                g_previousForegroundApplicationWindow =
                    g_lastForegroundApplicationWindow;
                g_previousForegroundApplicationMonitor =
                    g_lastForegroundApplicationMonitor;
                g_lastForegroundApplicationWindow = hwnd;
                g_lastForegroundApplicationMonitor =
                    MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            }
            if (hwnd && IsStartMenuShellWindow(
                    hwnd, foregroundClassName, foregroundProcessKind)) {
                g_startMenuSessionActive = true;
                g_startMenuSessionWindow = hwnd;
            }
            const HMONITOR foregroundMonitor = hwnd
                    ? MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST)
                    : nullptr;
            const int fullscreenOwnerIndex = FindFullscreenOwnerIndex(foregroundMonitor);
            const bool hasFullscreenLocationHook =
                fullscreenOwnerIndex >= 0 &&
                g_fullscreenOwners[fullscreenOwnerIndex].hwnd == hwnd;
            InstallForegroundLocationHook(
                foregroundIsApplication && !hasFullscreenLocationHook ? hwnd : nullptr);
            if (g_workerMessageWindow && fullscreenOwnerIndex >= 0 &&
                g_fullscreenOwners[fullscreenOwnerIndex].hwnd == hwnd) {
                g_fullscreenValidationAttempt = 0;
                if (!SetTimer(g_workerMessageWindow, kFullscreenValidationTimerId, 16,
                              nullptr)) {
                    Wh_Log(L"Fullscreen validation timer could not be armed");
                }
            }
            const bool transitionAlreadyActive =
                IsForegroundTransitionHoldActive(g_foregroundTransitionMonitor);
            const bool isDesktopInfrastructure =
                hwnd && foregroundClassName[0] &&
                IsDesktopInfrastructureWindow(hwnd, foregroundClassName);
            if (foregroundIsApplication && hwnd && !minimizeTransitionActive) {
                g_foregroundTransitionWindow = hwnd;
                g_foregroundTransitionMonitor =
                    MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
                g_foregroundTransitionDeadline =
                    GetTickCount64() + kTaskbarIntegrityGuardMs;
                ArmTaskbarIntegrityGuard();
            } else if (isDesktopInfrastructure ||
                       !transitionAlreadyActive || minimizeTransitionActive) {
                g_foregroundTransitionWindow = nullptr;
                g_foregroundTransitionMonitor = nullptr;
                g_foregroundTransitionDeadline = 0;
            }
            g_windowTransitionValidationAttempt = 0;
            ArmWindowTransitionValidation();
            PostRefresh();
            return;
        }
        InstallForegroundLocationHook(nullptr);
        const bool mouseActivated = IsTaskbarMouseActivated(hwnd);
        if (IsAnyMouseButtonDown()) EndTaskbarKeyboardSession();
        if (hwnd == GetForegroundWindow() && AcceptTaskbarKeyboardFocus(hwnd))
            CancelKeyboardTaskbarReleaseTimer();
        if (mouseActivated) {
            const HMONITOR taskbarMonitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            if (taskbarMonitor) {
                g_hoverActive = true;
                g_hoverMonitor = taskbarMonitor;
                g_hoverDeadline = 0;
                CancelHoverExpireTimer();
            }
        }
        g_windowTransitionValidationAttempt = 0;
        ArmWindowTransitionValidation();
        PostRefresh();
        return;
    }
    if (event == EVENT_SYSTEM_MINIMIZESTART) {
        if (hwnd == g_restoringWindow) g_restoringWindow = nullptr;
        if (hwnd && hwnd == g_foregroundTransitionWindow) {
            g_foregroundTransitionWindow = nullptr;
        }
        ArmTaskbarIntegrityGuard();
        g_minimizeInProgress = true;
        g_minimizingWindow = hwnd;
        g_lastMinimizeTransitionTick = GetTickCount64();
        CancelKeyboardTaskbarReleaseTimer();
        g_taskbarForegroundKeyboardActivated = false;
        g_keyboardTaskbarWindow = nullptr;
        g_hoverActive = false;
        g_hoverMonitor = nullptr;
        g_hoverDeadline = 0;
        ClearPendingHoverReveal();
        CancelHoverExpireTimer();
        if (g_workerMessageWindow) {
            SetTimer(g_workerMessageWindow, kPostMinimizeReassertTimerId, 2000, nullptr);
        }
        PostRefresh();
        return;
    }
    if (event == EVENT_SYSTEM_MINIMIZEEND) {
        // MINIMIZEEND announces restoration. The window may still be iconic
        // or cloaked until the animation finishes; it is no longer minimizing.
        g_minimizeInProgress = false;
        g_minimizingWindow = nullptr;
        g_lastMinimizeTransitionTick = 0;
        if (g_workerMessageWindow) KillTimer(g_workerMessageWindow, kPostMinimizeReassertTimerId);
        g_restoringWindow = hwnd;
        g_restoreDeadline = GetTickCount64() + kTaskbarIntegrityGuardMs;
        if (hwnd && IsIconic(hwnd)) ClearFullscreenOwnersForWindow(hwnd);
        g_windowTransitionValidationAttempt = 0;
        ArmWindowTransitionValidation();
        PostRefresh();
        UpdateCursorHoverSnapshot();
        return;
    }
    if (event == EVENT_SYSTEM_MOVESIZESTART) {
        if (hwnd && hwnd == GetForegroundWindow()) {
            ArmTaskbarIntegrityGuard();
            g_foregroundTransitionWindow = hwnd;
            g_foregroundTransitionMonitor =
                MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            g_foregroundTransitionDeadline =
                GetTickCount64() + kTaskbarIntegrityGuardMs;
            PostRefresh();
        }
        return;
    }
    if (event == EVENT_SYSTEM_MOVESIZEEND) {
        if (hwnd && hwnd == GetForegroundWindow()) {
            ArmTaskbarIntegrityGuard();
        }
        MonitorList monitors = GetCurrentMonitors();
        ShellProcessKindCache processCache = {};
        if (hwnd) {
            for (size_t i = 0; i < kMaxMonitorNumbers; ++i) {
                if (g_fullscreenOwners[i].hwnd != hwnd) continue;
                if (!IsFullscreenOwnerOnSameMonitor(hwnd, g_fullscreenOwners[i].monitor)) {
                    ClearFullscreenOwnerAtIndex(i);
                } else {
                    ValidateFullscreenOwnerForMonitor( g_fullscreenOwners[i].monitor, monitors, processCache );
                }
            }
        }
        ClearInvalidFullscreenWindowCache(monitors);
        PostRefresh();
        return;
    }
}

LRESULT CALLBACK WorkerMessageWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_INPUT) {
        RAWINPUT input{};
        UINT size = sizeof(input);
        const UINT bytes = GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT,
                                           &input, &size, sizeof(RAWINPUTHEADER));
        if (bytes != UINT(-1) && bytes >= sizeof(RAWINPUTHEADER) + sizeof(RAWKEYBOARD) &&
            input.header.dwType == RIM_TYPEKEYBOARD) {
            HandleNavigationKey(input.data.keyboard.VKey, (input.data.keyboard.Flags & RI_KEY_BREAK) != 0);
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    if (message == WM_TIMER && wParam == kHoverExpireTimerId) {
        KillTimer(hwnd, kHoverExpireTimerId);
        PostRefresh();
        return 0;
    }
    if (message == WM_TIMER && wParam == kPostMinimizeReassertTimerId) {
        KillTimer(hwnd, kPostMinimizeReassertTimerId);
        g_lastMinimizeTransitionTick = 0;
        g_minimizingWindow = nullptr;
        g_minimizeInProgress = false;
        UpdateTaskbarState();
        return 0;
    }
    if (message == WM_TIMER && wParam == kWindowsAnimationsCloseProbeTimerId) {
        const bool wasActive = g_windowsAnimationsCloseActive;
        const bool closeActive = RefreshWindowsAnimationsCloseGuard();
        if (closeActive != wasActive) {
            UpdateTaskbarState();
        }
        const ULONGLONG now = GetTickCount64();
        const bool closeGuardGraceActive =
            g_windowsAnimationsCloseActive &&
            g_windowsAnimationsCloseLastSeenTick != 0 &&
            now - g_windowsAnimationsCloseLastSeenTick <
                kWindowsAnimationsCloseGuardGraceMs;
        const bool keepProbeRunning =
            closeGuardGraceActive ||
            (g_windowsAnimationsCloseProbeDeadline != 0 &&
             now < g_windowsAnimationsCloseProbeDeadline);
        if (!keepProbeRunning) {
            CancelWindowsAnimationsCloseProbeTimer();
        }
        return 0;
    }
    if (message == WM_TIMER && wParam == kTaskbarIntegrityTimerId) {
        const ULONGLONG now = GetTickCount64();
        if (g_taskbarIntegrityDeadline == 0 ||
            now >= g_taskbarIntegrityDeadline) {
            CancelTaskbarIntegrityGuard();
            return 0;
        }
        UpdateTaskbarIntegritySnapshot();
        if (g_taskbarIntegrityProtectedCount == 0) {
            CancelTaskbarIntegrityGuard();
            return 0;
        }
        return 0;
    }
    if (message == WM_TIMER && wParam == kWindowTransitionValidationTimerId) {
        KillTimer(hwnd, kWindowTransitionValidationTimerId);
        UpdateTaskbarState();
        if (IsWindowTransitionValidationActive()) {
            ArmWindowTransitionValidation();
        } else {
            g_windowTransitionValidationAttempt = 0;
        }
        return 0;
    }
    if (message == WM_TIMER && wParam == kKeyboardTaskbarReleaseTimerId) {
        KillTimer(hwnd, kKeyboardTaskbarReleaseTimerId);
        if (FocusedTaskbar() != g_keyboardTaskbarWindow) {
            EndTaskbarKeyboardSession();
            PostRefresh();
        }
        return 0;
    }
    if (message == WM_TIMER && wParam == kFullscreenValidationTimerId) {
        KillTimer(hwnd, kFullscreenValidationTimerId);
        MonitorList monitors = GetCurrentMonitors();
        ShellProcessKindCache processCache = {};
        RefreshFullscreenWindowCache(monitors, processCache);
        UpdateTaskbarState();
        HWND foreground = GetForegroundWindow();
        HMONITOR monitor = foreground
            ? MonitorFromWindow(foreground, MONITOR_DEFAULTTONEAREST)
            : nullptr;
        const int index = FindFullscreenOwnerIndex(monitor);
        const bool ownerStillFullscreen =
            index >= 0 && g_fullscreenOwners[index].hwnd == foreground &&
            IsFullscreenOwnerActive(monitor);
        static constexpr UINT kValidationDelaysMs[] = {16, 64};
        if (ownerStillFullscreen && g_fullscreenValidationAttempt < ARRAYSIZE(kValidationDelaysMs)) {
            if (!SetTimer(
                    hwnd, kFullscreenValidationTimerId,
                    kValidationDelaysMs[g_fullscreenValidationAttempt++],
                    nullptr)) {
                Wh_Log(L"Fullscreen validation timer could not be armed");
                g_fullscreenValidationAttempt = 0;
            }
        } else {
            g_fullscreenValidationAttempt = 0;
        }
        return 0;
    }
    if (message == g_taskbarCreatedMessage || message == WM_DISPLAYCHANGE ||
        message == WM_SETTINGCHANGE || message == WM_THEMECHANGED) {
        if (message == g_taskbarCreatedMessage) {
            InstallShellSurfaceHook();
            InstallTaskbarFocusHook();
            RefreshNativeAutoHideState();
        } else if (message == WM_SETTINGCHANGE) {
            RefreshNativeAutoHideState();
        }
        PostRefresh();
        return 0;
    }
    return DefWindowProcW( hwnd, message, wParam, lParam );
}

void SeedForegroundApplicationHistory() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd) return;
    WCHAR className[256] = {};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) == 0) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    ShellProcessKindCache processCache = {};
    const ShellProcessKind processKind =
        GetShellProcessKindCached(processCache, pid);
    const bool shellSurface =
        IsShellSurfaceWindow(hwnd, className, processKind);
    if (shellSurface || IsDesktopInfrastructureWindow(hwnd, className) ||
        IsShellChromeClass(className) || IsTaskbarPopupClass(className) ||
        IsTaskbarWindow(hwnd)) {
        return;
    }
    if (IsApplicationWindowCandidate(hwnd, className, processKind, true)) {
        g_lastForegroundApplicationWindow = hwnd;
        g_lastForegroundApplicationMonitor =
            MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        InstallForegroundLocationHook(hwnd);
    }
}

bool CreateWorkerMessageWindow() {
    g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    if (!g_taskbarCreatedMessage) return false;
    const wchar_t* kClassName = L"WindhawkHideTaskbarOnlyOnDesktopMessageWindow";
    HINSTANCE instance = GetWorkerWindowModuleInstance();
    if (!instance) return false;
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.hInstance = instance;
    wc.lpfnWndProc = WorkerMessageWindowProc;
    wc.lpszClassName = kClassName;
    g_workerWindowClassAtom = RegisterClassExW(&wc);
    if (!g_workerWindowClassAtom) return false;
    g_workerMessageWindow = CreateWindowExW(
        WS_EX_TOOLWINDOW, kClassName, L"", WS_POPUP,
        0, 0, 0, 0, nullptr, nullptr, instance, nullptr);
    if (!g_workerMessageWindow) {
        UnregisterClassW(kClassName, instance);
        g_workerWindowClassAtom = 0;
        return false;
    }
    return true;
}

void DestroyWorkerMessageWindow() {
    if (g_workerMessageWindow) {
        DestroyWindow(g_workerMessageWindow);
        g_workerMessageWindow = nullptr;
    }
    if (g_workerWindowClassAtom) {
        const wchar_t* kClassName = L"WindhawkHideTaskbarOnlyOnDesktopMessageWindow";
        UnregisterClassW(kClassName, GetWorkerWindowModuleInstance());
        g_workerWindowClassAtom = 0;
    }
    g_taskbarCreatedMessage = 0;
}

DWORD WINAPI WorkerThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG msg = {};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    if (g_settings.positionOnly) {
        // Keep the tool host alive without installing visibility hooks or sampling the cursor.
        InterlockedExchange(&g_workerInitializationResult, 1);
        SetEvent(g_workerReadyEvent);
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        return 0;
    }
    if (!CreateWorkerMessageWindow()) {
        Wh_Log(L"Failed to create worker message window");
        InterlockedExchange(&g_workerInitializationResult, -1);
        DestroyWorkerMessageWindow();
        if (g_workerReadyEvent) SetEvent(g_workerReadyEvent);
        return 0;
    }
    g_winChordDeadline = 0;
    RAWINPUTDEVICE keyboard{1, 6, RIDEV_INPUTSINK, g_workerMessageWindow};
    if (!RegisterRawInputDevices(&keyboard, 1, sizeof(keyboard)))
        Wh_Log(L"Taskbar shortcut input unavailable (%lu)", GetLastError());
    InterlockedExchange(&g_workerInitializationResult, 1);
    if (g_workerReadyEvent) SetEvent(g_workerReadyEvent);
    g_foregroundHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_foregroundHook) Wh_Log(L"Failed to install foreground WinEvent hook");
    g_minimizeHook = SetWinEventHook(
        EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_minimizeHook) Wh_Log(L"Failed to install minimize WinEvent hook");
    g_moveHook = SetWinEventHook(
        EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_moveHook) Wh_Log(L"Failed to install move/size WinEvent hook");
    InstallShellSurfaceHook();
    InstallTaskbarFocusHook();
    InstallWindowDestroyHook();
    SeedForegroundApplicationHistory();
    UpdateTaskbarState();
    constexpr UINT kSafetyPollIntervalMs = 5000;
    UINT_PTR timerId = SetTimer(nullptr, 0, kSafetyPollIntervalMs, nullptr);
    if (!timerId) Wh_Log(L"Safety timer could not be armed");
    for (;;) {
        BOOL result = GetMessageW(&msg, nullptr, 0, 0);
        if (result <= 0) break;
        if (msg.message == WM_TIMER) {
            if (msg.hwnd && msg.hwnd == g_workerMessageWindow) {
                DispatchMessageW(&msg);
                continue;
            }
            if (msg.wParam == timerId) {
                RefreshNativeAutoHideState();
                UpdateTaskbarState();
            }
            continue;
        }
        if (msg.message == WM_APP_REFRESH) {
            InterlockedExchange(&g_refreshPosted, 0);
            UpdateTaskbarState();
            continue;
        }
        if (msg.message == WM_APP_SETTINGS) {
            UpdateTaskbarState();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (timerId) KillTimer(nullptr, timerId);
    if (g_workerMessageWindow) {
        KillTimer(g_workerMessageWindow, kFullscreenValidationTimerId);
        KillTimer(g_workerMessageWindow, kWindowTransitionValidationTimerId);
        KillTimer(g_workerMessageWindow, kWindowsAnimationsCloseProbeTimerId);
    }
    CancelTaskbarIntegrityGuard();
    g_foregroundTransitionWindow = nullptr;
    g_foregroundTransitionMonitor = nullptr;
    g_foregroundTransitionDeadline = 0;
    g_windowsAnimationsCloseActive = false;
    g_windowsAnimationsCloseMonitorCount = 0;
    g_windowsAnimationsCloseLastSeenTick = 0;
    g_windowsAnimationsCloseProbeDeadline = 0;
    for (size_t i = 0; i < kMaxTaskbars; ++i) {
        g_windowsAnimationsCloseMonitors[i] = nullptr;
    }
    g_restoringWindow = nullptr;
    g_launcherProbeDeadline = 0;
    g_lastForegroundApplicationWindow = nullptr;
    g_lastForegroundApplicationMonitor = nullptr;
    EndTaskbarKeyboardSession();
    g_previousForegroundApplicationWindow = nullptr;
    g_previousForegroundApplicationMonitor = nullptr;
    g_fullscreenValidationAttempt = 0;
    g_windowTransitionValidationAttempt = 0;
    g_startMenuSessionActive = false;
    g_startMenuSessionWindow = nullptr;
    g_minimizingWindow = nullptr;
    g_minimizeInProgress = false;
    CancelHoverExpireTimer();
    SafeUnhookWinEvent(g_foregroundHook);
    SafeUnhookWinEvent(g_minimizeHook);
    SafeUnhookWinEvent(g_moveHook);
    for (size_t i = 0; i < kMaxMonitorNumbers; ++i) SafeUnhookWinEvent(g_fullscreenLocationHooks[i]);
    SafeUnhookWinEvent(g_shellSurfaceHook);
    SafeUnhookWinEvent(g_shellSurfaceCloakHook);
    SafeUnhookWinEvent(g_taskbarFocusHook);
    SafeUnhookWinEvent(g_windowDestroyHook);
    SafeUnhookWinEvent(g_foregroundLocationHook);
    g_foregroundLocationWindow = nullptr;
    for (auto& entry : g_eventProcesses) {
        if (entry.process) CloseHandle(entry.process);
        entry = {};
    }
    RAWINPUTDEVICE removeKeyboard{1, 6, RIDEV_REMOVE, nullptr};
    RegisterRawInputDevices(&removeKeyboard, 1, sizeof(removeKeyboard));
    DestroyWorkerMessageWindow();
    return 0;
}

void ApplyPendingSettings() {
    while (InterlockedExchange(&g_settingsReloadPending, 0) != 0) {
        LoadSettings();
        RefreshNativeAutoHideState();
    }
}

void LoadSettings() {
    g_settings.positionOnly = Wh_GetIntSetting(L"positionOnly") != 0;
    g_settings.hideWhenMaximized = Wh_GetIntSetting(L"hideWhenMaximized") != 0;
    for (int& edge : g_settings.position) edge = -1;
    for (int i = 0; i < static_cast<int>(kMaxMonitorNumbers); ++i) {
        auto display = WindhawkUtils::StringSetting::make(L"taskbarPositions[%d].display", i);
        auto position = WindhawkUtils::StringSetting::make(L"taskbarPositions[%d].position", i);
        int slot = ParseMonitorNumber(display.get());
        if (!slot) continue;
        const wchar_t* edges[] = {L"left", L"top", L"right", L"bottom"};
        for (int edge = 0; edge < 4; ++edge)
            if (wcscmp(position.get(), edges[edge]) == 0) g_settings.position[slot] = edge;
    }
    g_settings.hoverRevealDepthPx = std::clamp(Wh_GetIntSetting(L"hoverRevealDepthPx"), 0, 200);
    g_settings.autoHideDelayMs = std::clamp(Wh_GetIntSetting(L"autoHideDelayMs"), 0, 10000);
    g_settings.hideAllMonitors = false;
    g_settings.hoverAllMonitors = false;
    g_settings.monitorInterfaceMappingCount = 0;
    for ( size_t i = 1; i <= kMaxMonitorNumbers; ++i ) {
        g_settings.hideMonitor[i] = false;
        g_settings.hoverMonitor[i] = false;
    }
    for ( size_t i = 0; i < kMaxMonitorNumbers; ++i ) {
        auto display = WindhawkUtils::StringSetting::make(
            L"monitorInterfaceMappings[%d].display", static_cast<int>(i));
        auto interfaceName = WindhawkUtils::StringSetting::make(
            L"monitorInterfaceMappings[%d].interfaceName", static_cast<int>(i));
        const int displayNumber = ParseMonitorNumber(display.get());
        if (displayNumber == 0 || !*interfaceName) continue;
        MonitorInterfaceMapping& mapping =
            g_settings.monitorInterfaceMappings[g_settings.monitorInterfaceMappingCount++];
        mapping.monitorNumber = displayNumber;
        wcsncpy_s( mapping.interfaceName, ARRAYSIZE(mapping.interfaceName), interfaceName.get(), _TRUNCATE );
    }
    for ( size_t i = 0; i < kMaxMonitorNumbers; ++i ) {
        auto value = WindhawkUtils::StringSetting::make(L"hideOnMonitors[%d]", static_cast<int>(i));
        if (!*value) continue;
        if (wcscmp(value, L"all") == 0) {
            g_settings.hideAllMonitors = true;
        } else {
            const int number = ParseMonitorNumber(value);
            if (number > 0) g_settings.hideMonitor[number] = true;
        }
    }
    auto& maximized = g_settings.maximizedMonitor;
    std::fill(std::begin(maximized), std::end(maximized), false);
    for (int i = 0; i < static_cast<int>(kMaxMonitorNumbers); ++i) {
        auto value = WindhawkUtils::StringSetting::make(L"maximizedOnMonitors[%d]", i);
        if (!*value) break;
        if (wcscmp(value, L"all") == 0) {
            std::fill(std::begin(maximized) + 1, std::end(maximized), true);
            break;
        }
        if (wcscmp(value, L"desktop") == 0) {
            for (size_t slot = 1; slot <= kMaxMonitorNumbers; ++slot)
                maximized[slot] |= g_settings.hideAllMonitors || g_settings.hideMonitor[slot];
        } else {
            int slot = ParseMonitorNumber(value);
            if (slot) maximized[slot] = true;
        }
    }
    for ( size_t i = 0; i < kMaxMonitorNumbers; ++i ) {
        auto value = WindhawkUtils::StringSetting::make(L"hoverRevealOnMonitors[%d]", static_cast<int>(i));
        if (!*value) continue;
        if (wcscmp(value, L"all") == 0) {
            g_settings.hoverAllMonitors = true;
        } else {
            const int number = ParseMonitorNumber(value);
            if (number > 0) g_settings.hoverMonitor[number] = true;
        }
    }
}

BOOL WhTool_ModInit() {
    LoadSettings();
    RefreshNativeAutoHideState();
    RestoreAllTaskbars();
    g_workerReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerReadyEvent) {
        Wh_Log(L"CreateEvent for worker readiness failed");
        return FALSE;
    }
    InterlockedExchange(&g_workerInitializationResult, 0);
    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, &g_workerThreadId);
    if (!g_workerThread) {
        SafeCloseHandle(g_workerReadyEvent);
        return FALSE;
    }
    DWORD readyResult = WaitForSingleObject(g_workerReadyEvent, 5000);
    const LONG workerInitializationResult = InterlockedCompareExchange(&g_workerInitializationResult, 0, 0);
    if (readyResult != WAIT_OBJECT_0) {
        EnumWindows(RestoreMarkedTaskbarProc, 0);
        if (g_workerThread) {
            if (!PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0)) {
                Wh_Log(L"Failed to stop worker after readiness timeout");
            }
        }
        if (!WaitForThreadWithTimeout( g_workerThread, 5000, L"worker" )) ExitProcess(1);
        SafeCloseHandle(g_workerThread);
        SafeCloseHandle(g_workerReadyEvent);
        return FALSE;
    }
    if (workerInitializationResult != 1) {
        EnumWindows(RestoreMarkedTaskbarProc, 0);
        if (g_workerThread && !WaitForThreadWithTimeout(g_workerThread, 5000, L"worker")) ExitProcess(1);
        SafeCloseHandle(g_workerThread);
        SafeCloseHandle(g_workerReadyEvent);
        return FALSE;
    }
    if (g_settings.positionOnly) return TRUE;
    g_cursorStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_cursorStopEvent) {
        Wh_Log(L"CreateEvent for cursor sampler failed");
        WhTool_ModUninit();
        return FALSE;
    }
    g_cursorThread = CreateThread(nullptr, 0, CursorSamplingThread, nullptr, 0, nullptr);
    if (!g_cursorThread) {
        Wh_Log(L"Failed to create cursor sampler thread");
        SafeCloseHandle(g_cursorStopEvent);
        WhTool_ModUninit();
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    const bool positionOnly = Wh_GetIntSetting(L"positionOnly") != 0;
    const bool workerIsIdle = g_cursorThread == nullptr;
    if (!g_workerThread || positionOnly != workerIsIdle) {
        WhTool_ModUninit();
        if (!WhTool_ModInit()) Wh_Log(L"Could not restart the taskbar worker");
        return;
    }
    if (positionOnly) return;
    InterlockedExchange(&g_settingsReloadPending, 1);
    if (g_workerThread &&
        !PostThreadMessageW(g_workerThreadId, WM_APP_SETTINGS, 0, 0)) {
        Wh_Log(L"Failed to post settings message to worker thread; "
               L"settings reload remains pending");
    }
}

BOOL CALLBACK RestoreMarkedTaskbarProc(HWND hwnd, LPARAM) {
    if (!hwnd || GetPropW(hwnd, kTaskbarOwnershipProp) == nullptr) return TRUE;
    if (!MakeTaskbarTransparent(hwnd, false)) {
        Wh_Log(L"Orphaned taskbar restore failed for %p, forcing visible", hwnd);
        if (!ForceRestoreTaskbar(hwnd)) Wh_Log(L"Orphaned taskbar force-restore failed for %p", hwnd);
    }
    return TRUE;
}

void RestoreAllTaskbars() {
    for (size_t i = 0; i < g_taskbarStateCount; ++i) {
        TaskbarMonitorState& state = g_taskbarStates[i];
        if (!state.hwnd || !state.hiddenByMod) continue;
        if (MakeTaskbarTransparent(state.hwnd, false)) {
            state.hiddenByMod = false;
        } else {
            Wh_Log(L"Taskbar restore during recovery failed for %p", state.hwnd);
            if (ForceRestoreTaskbar(state.hwnd)) {
                state.hiddenByMod = false;
            } else {
                Wh_Log(L"Taskbar force-restore during recovery failed for %p", state.hwnd);
            }
        }
    }
    EnumWindows(RestoreMarkedTaskbarProc, 0);
}

bool WaitForThreadWithTimeout(HANDLE thread, DWORD timeoutMs, const wchar_t* threadName) {
    DWORD result = WaitForSingleObject(thread, timeoutMs);
    if (result == WAIT_OBJECT_0) return true;
    if (result == WAIT_TIMEOUT) {
        Wh_Log(L"%s thread did not exit within %lu ms", threadName, timeoutMs);
    } else {
        Wh_Log(L"WaitForSingleObject failed for %s thread: %lu", threadName, GetLastError());
    }
    return false;
}

void WhTool_ModUninit() {
    if (g_cursorStopEvent) SetEvent(g_cursorStopEvent);
    if (g_cursorThread) {
        if (!WaitForThreadWithTimeout( g_cursorThread, 3000, L"cursor sampler" )) {
            EnumWindows(RestoreMarkedTaskbarProc, 0);
            ExitProcess(1);
        }
        SafeCloseHandle(g_cursorThread);
    }
    if (g_workerThread) {
        if (!PostThreadMessageW( g_workerThreadId, WM_QUIT, 0, 0 )) Wh_Log(L"Failed to post worker shutdown message");
        if (!WaitForThreadWithTimeout( g_workerThread, 5000, L"worker" )) {
            EnumWindows(RestoreMarkedTaskbarProc, 0);
            ExitProcess(1);
        }
        SafeCloseHandle(g_workerThread);
    }
    SafeCloseHandle(g_cursorStopEvent);
    SafeCloseHandle(g_workerReadyEvent);
    RestoreAllTaskbars();
    g_taskbarStateCount = 0;
    g_cursorHoverSnapshotCount = 0; // Both threads have stopped.
    g_hoverActive = false;
    g_hoverMonitor = nullptr;
    g_hoverDeadline = 0;
    ClearPendingHoverReveal();
    g_lastMinimizeTransitionTick = 0;
    for (auto& owner : g_fullscreenOwners) owner = {};
    InterlockedExchange(&g_refreshPosted, 0);
    InterlockedExchange(&g_settingsReloadPending, 0);
}
// Native taskbar layout. The shell entry points and location message are
// documented in m417z's Vertical Taskbar for Windows 11:
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-vertical.wh.cpp
namespace {
bool explorerHost;
std::mutex positionMutex;
struct TaskbarLayoutSite {
    HWND root;
    HMONITOR secondaryMonitor;
    bool secondary;
    void* owner;
};
std::unordered_map<void*, TaskbarLayoutSite> settingsWindows;
bool positioningReady;
std::atomic<bool> releasingPositions;
std::atomic<bool> primaryOverrideApplied;
std::atomic<bool> rebuildingSecondaryTaskbars;
thread_local HWND secondaryWindow;
thread_local void* currentSecondaryTray;
UINT finishSecondaryMessage;
thread_local int trayReadEdge = -1;
thread_local void* secondarySettingsReader;

int PositionForMonitor(HMONITOR monitor) {
    if (!monitor || releasingPositions.load()) return -1;
    std::lock_guard lock(positionMutex);
    MonitorList monitors = GetCurrentMonitors();
    int slots[kMaxMonitorNumbers]{};
    BuildMonitorSelectionSlots(monitors, slots);
    for (size_t i = 0; i < monitors.count; ++i) {
        if (monitors.entries[i].monitor != monitor) continue;
        return g_settings.position[slots[i]];
    }
    return -1;
}

bool ReloadPositions(bool* areaChanged = nullptr) {
    std::lock_guard lock(positionMutex);
    const auto before = g_settings;
    LoadSettings();
    bool mappingsChanged = before.monitorInterfaceMappingCount != g_settings.monitorInterfaceMappingCount ||
        !std::equal(before.monitorInterfaceMappings,
                    before.monitorInterfaceMappings + before.monitorInterfaceMappingCount,
                    g_settings.monitorInterfaceMappings, [](const auto& a, const auto& b) {
                        return a.monitorNumber == b.monitorNumber && wcscmp(a.interfaceName, b.interfaceName) == 0;
                    });
    bool wasEnabled = before.hideWhenMaximized && !before.positionOnly;
    bool enabled = g_settings.hideWhenMaximized && !g_settings.positionOnly;
    if (areaChanged) *areaChanged = wasEnabled != enabled || (enabled &&
        (mappingsChanged ||
         !std::equal(std::begin(before.maximizedMonitor), std::end(before.maximizedMonitor), g_settings.maximizedMonitor)));
    return mappingsChanged ||
        !std::equal(std::begin(before.position), std::end(before.position), g_settings.position);

}

HMONITOR PrimaryMonitor() {
    return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

void (WINAPI* primaryLoad)(void*);
void WINAPI PrimaryLoadHook(void* tray) {
    if (!positioningReady) return primaryLoad(tray);
    const int previous = trayReadEdge;
    trayReadEdge = PositionForMonitor(PrimaryMonitor());
    if (trayReadEdge >= 0) primaryOverrideApplied = true;
    primaryLoad(tray);
    trayReadEdge = previous;
}

// Explorer computes the work area itself. This flag is visible only inside
// one monitor's native calculation; it doesn't change Windows auto-hide.
thread_local bool calculatingExpandedArea;
bool nativeAreasReady;
UINT refreshAreasMessage;
void* trayStatic;
void (WINAPI* recalcAllAreas)(void*);
int (WINAPI* recalcArea)(void*, HMONITOR, RECT*);
DWORD (WINAPI* autoHideFlags)(void*);

bool UseExpandedArea(HMONITOR monitor) {
    if (!nativeAreasReady || !monitor || releasingPositions.load()) return false;
    std::lock_guard lock(positionMutex);
    if (!g_settings.hideWhenMaximized || g_settings.positionOnly) return false;
    if (std::all_of(std::begin(g_settings.maximizedMonitor) + 1, std::end(g_settings.maximizedMonitor),
                    [](bool selected) { return selected; })) return true;
    const auto monitors = GetCurrentMonitors();
    int slots[kMaxMonitorNumbers]{};
    BuildMonitorSelectionSlots(monitors, slots);
    int index = FindMonitorIndex(monitors, monitor);
    return index >= 0 && HideMaximizedOnSlot(slots[index]);
}

void* WorkAreaInterface();
std::atomic<void*> workAreaOwner;
std::atomic<bool> triedWorkAreaLookup;

void* ResolveWorkAreaOwner(bool retry) {
    // c_trayStatic is an Explorer singleton. Keep the validated subobject
    // for restoration, and retry a failed lookup on explicit refresh.
    void* owner = workAreaOwner.load();
    if (!owner && (!triedWorkAreaLookup.exchange(true) || retry)) {
        owner = WorkAreaInterface();
        if (owner) workAreaOwner.store(owner);
    }
    return owner;
}

int WINAPI RecalcAreaHook(void* tray, HMONITOR monitor, RECT* area) {
    bool previous = calculatingExpandedArea;
    calculatingExpandedArea = UseExpandedArea(monitor) && ResolveWorkAreaOwner(false);
    int result = recalcArea(tray, monitor, area);
    calculatingExpandedArea = previous;
    return result;
}

DWORD WINAPI AutoHideFlagsHook(void* tray) {
    DWORD flags = autoHideFlags(tray);
    return calculatingExpandedArea ? flags | ABS_AUTOHIDE : flags;
}

// Resolve the native work-area interface of Explorer's c_trayStatic. Compare
// published function addresses and stop at the next subobject's vtable.
void* WorkAreaInterface() {
    if (!trayStatic || !recalcAllAreas) return nullptr;
    auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    uintptr_t end = base + nt->OptionalHeader.SizeOfImage;
    uintptr_t tables[32]{};
    if (!ReadProcessMemory(GetCurrentProcess(), trayStatic, tables, sizeof(tables), nullptr))
        return nullptr;
    for (size_t i = 0; i < ARRAYSIZE(tables); ++i) {
        auto start = tables[i];
        if (start < base || start >= end || start % sizeof(void*)) continue;
        auto limit = (std::min)(end, start + 512 * sizeof(void*));
        for (auto table : tables)
            if (table > start && table < limit) limit = table;
        uintptr_t methods[512]{};
        size_t bytes = limit - start;
        if (!ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<void*>(start),
                               methods, bytes, nullptr)) continue;
        for (size_t j = 0; j < bytes / sizeof(void*); ++j) {
            if (methods[j] == reinterpret_cast<uintptr_t>(recalcAllAreas))
                return static_cast<void**>(trayStatic) + i;
            if (methods[j] < base || methods[j] >= end) break;
        }
    }
    return nullptr;
}

void RefreshWorkAreas() {
    if (!nativeAreasReady) return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    GetWindowThreadProcessId(tray, &pid);
    if (tray && pid == GetCurrentProcessId())
        SendMessageTimeoutW(tray, refreshAreasMessage, 0, 0, SMTO_ABORTIFHUNG, 2000, nullptr);
}

LRESULT (WINAPI* primaryProc)(void*, HWND, UINT, WPARAM, LPARAM, bool*);
LRESULT WINAPI PrimaryProcHook(void* tray, HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, bool* handled) {
    if (nativeAreasReady && msg == refreshAreasMessage) {
        if (void* owner = ResolveWorkAreaOwner(true)) {
            recalcAllAreas(owner);
        } else {
            Wh_Log(L"Native work-area refresh unavailable for this Explorer build");
        }
        if (handled) *handled = true;
        return 0;
    }
    if (positioningReady && msg == 0x5CA && wp == 6) {
        int edge = PositionForMonitor(PrimaryMonitor());
        if (edge >= 0) lp = edge;
    }
    return primaryProc(tray, hwnd, msg, wp, lp, handled);
}

// Some shell builds load tray settings before assigning the monitor. Defer
// only that read; a normal, resolved creation needs no second layout pass.
struct SecondaryBinding {
    HMONITOR monitor{};
    bool needsLoad{};
    bool posted{};
};
std::unordered_map<void*, SecondaryBinding> secondaryBindings;
HRESULT (WINAPI* secondaryLoad)(void*);
void FinishPendingSecondaryLoad(void* tray, HMONITOR monitor) {
    if (!monitor || monitor == PrimaryMonitor()) return;
    {
        std::lock_guard lock(positionMutex);
        auto& binding = secondaryBindings[tray];
        binding.monitor = monitor;
        binding.posted = false;
        if (!binding.needsLoad) return;
        binding.needsLoad = false;
    }
    const int edge = PositionForMonitor(monitor);
    if (edge < 0) return;
    const int previous = trayReadEdge;
    trayReadEdge = edge;
    secondaryLoad(tray);
    trayReadEdge = previous;
}

LRESULT (WINAPI* secondaryProc)(void*, HWND, UINT, WPARAM, LPARAM);
LRESULT WINAPI SecondaryProcHook(void* tray, HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (!positioningReady) return secondaryProc(tray, hwnd, msg, wp, lp);
    HWND previous = secondaryWindow;
    void* previousTray = currentSecondaryTray;
    secondaryWindow = hwnd;
    currentSecondaryTray = tray;
    if (finishSecondaryMessage && msg == finishSecondaryMessage) {
        {
            std::lock_guard lock(positionMutex);
            secondaryBindings[tray].posted = false;
        }
        FinishPendingSecondaryLoad(tray, MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL));
        currentSecondaryTray = previousTray;
        secondaryWindow = previous;
        return 0;
    }
    const HMONITOR movedMonitor = msg == WM_WINDOWPOSCHANGED ?
        MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL) : nullptr;
    if (movedMonitor && movedMonitor != PrimaryMonitor()) {
        std::lock_guard lock(positionMutex);
        auto& binding = secondaryBindings[tray];
        binding.monitor = movedMonitor;
        if (binding.needsLoad && !binding.posted && finishSecondaryMessage)
            binding.posted = PostMessageW(hwnd, finishSecondaryMessage, 0, 0) != FALSE;
    }
    LRESULT result = secondaryProc(tray, hwnd, msg, wp, lp);
    if (msg == WM_NCDESTROY) {
        std::lock_guard lock(positionMutex);
        secondaryBindings.erase(tray);
        for (auto it = settingsWindows.begin(); it != settingsWindows.end();) {
            if (it->second.root == hwnd || it->second.owner == tray) it = settingsWindows.erase(it);
            else ++it;
        }
    }
    currentSecondaryTray = previousTray;
    secondaryWindow = previous;
    return result;
}

// Explorer supplies the CSecondaryTray object directly to _LoadSettings.
// This is the same GetMonitor call used in taskbar-auto-hide-per-monitor.
HMONITOR (WINAPI* secondaryMonitor)(void*);
HWND (WINAPI* secondaryTrayWindow)(void*);
thread_local HMONITOR secondaryLayoutMonitor;
thread_local bool creatingSecondaryHost;

HMONITOR MonitorForSecondaryTray(void* tray) {
    HMONITOR monitor = secondaryMonitor ? secondaryMonitor(tray) : nullptr;
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (monitor && GetMonitorInfoW(monitor, &info) && !(info.dwFlags & MONITORINFOF_PRIMARY))
        return monitor;
    HWND hwnd = secondaryWindow ? secondaryWindow :
        (secondaryTrayWindow ? secondaryTrayWindow(tray) : nullptr);
    monitor = hwnd ? MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL) : nullptr;
    if (monitor && GetMonitorInfoW(monitor, &info) && !(info.dwFlags & MONITORINFOF_PRIMARY))
        return monitor;

    {
        std::lock_guard lock(positionMutex);
        auto it = secondaryBindings.find(tray);
        if (it != secondaryBindings.end() && it->second.monitor &&
            GetMonitorInfoW(it->second.monitor, &info) && !(info.dwFlags & MONITORINFOF_PRIMARY))
            return it->second.monitor;
    }
    // During initial creation the HWND can still have an empty rectangle.
    // In a two-display setup the non-primary monitor is unambiguous.
    HMONITOR onlySecondary = nullptr;
    MonitorList monitors = GetCurrentMonitors();
    for (size_t i = 0; i < monitors.count; ++i) {
        if (monitors.entries[i].monitor == PrimaryMonitor()) continue;
        if (onlySecondary) return nullptr;
        onlySecondary = monitors.entries[i].monitor;
    }
    return onlySecondary;
}

void (WINAPI* initSecondaryHost)(void*, void*);
void WINAPI InitSecondaryHostHook(void* tray, void* model) {
    if (!positioningReady) return initSecondaryHost(tray, model);
    HMONITOR previous = secondaryLayoutMonitor;
    bool wasCreating = creatingSecondaryHost;
    creatingSecondaryHost = true;
    void* previousTray = currentSecondaryTray;
    currentSecondaryTray = tray;
    secondaryLayoutMonitor = MonitorForSecondaryTray(tray);
    FinishPendingSecondaryLoad(tray, secondaryLayoutMonitor);
    initSecondaryHost(tray, model);
    secondaryLayoutMonitor = previous;
    currentSecondaryTray = previousTray;
    creatingSecondaryHost = wasCreating;
}

HRESULT WINAPI SecondaryLoadHook(void* tray) {
    if (!positioningReady) return secondaryLoad(tray);
    int previous = trayReadEdge;
    HMONITOR monitor = MonitorForSecondaryTray(tray);
    trayReadEdge = PositionForMonitor(monitor);
    {
        std::lock_guard lock(positionMutex);
        auto& binding = secondaryBindings[tray];
        if (monitor) binding.monitor = monitor;
        binding.needsLoad = !monitor;
    }
    void* previousReader = secondarySettingsReader;
    secondarySettingsReader = tray;
    HRESULT result = secondaryLoad(tray);
    secondarySettingsReader = previousReader;
    trayReadEdge = previous;
    return result;
}

decltype(&RegGetValueW) readValue;
LSTATUS WINAPI ReadValueHook(HKEY key, LPCWSTR subkey, LPCWSTR name, DWORD flags,
                             DWORD* type, void* data, DWORD* size) {
    const bool duringRecreation = rebuildingSecondaryTaskbars.load();
    if (trayReadEdge < 0 && !duringRecreation && !secondarySettingsReader)
        return readValue(key, subkey, name, flags, type, data, size);
    const bool traySetting = subkey && name && size &&
        (flags & RRF_RT_REG_DWORD) &&
        _wcsicmp(subkey, LR"(SOFTWARE\Microsoft\Windows\CurrentVersion\Explorer\Advanced)") == 0;
    const bool hideSecondary = traySetting && duringRecreation &&
        _wcsicmp(name, L"MMTaskbarEnabled") == 0;
    bool locationRead = traySetting && key == HKEY_CURRENT_USER && _wcsicmp(name, L"TaskbarLocation") == 0;
    int requestedEdge = trayReadEdge;
    if (locationRead && requestedEdge < 0 && secondarySettingsReader) {
        // Creation can discover the monitor while the original _LoadSettings
        // is still on the stack. Honor that binding on its remaining reads.
        HMONITOR monitor = nullptr;
        {
            std::lock_guard lock(positionMutex);
            auto it = secondaryBindings.find(secondarySettingsReader);
            if (it != secondaryBindings.end()) monitor = it->second.monitor;
        }
        if (monitor) requestedEdge = PositionForMonitor(monitor);
    }
    if (hideSecondary || (locationRead && requestedEdge >= 0)) {
        DWORD capacity = data ? *size : 0;
        *size = sizeof(DWORD);
        if (type) *type = REG_DWORD;
        if (data) {
            if (capacity < sizeof(DWORD)) return ERROR_MORE_DATA;
            DWORD edge = hideSecondary ? 0 : requestedEdge;
            memcpy(data, &edge, sizeof(edge));
        }
        return ERROR_SUCCESS;
    }
    return readValue(key, subkey, name, flags, type, data, size);
}

// Each taskbar has a separate XAML settings instance. Resolve its window
// through the task-list site so secondary monitors can use different edges.
void* (WINAPI* constructSettings)(void*, void*, IUnknown*);
void* WINAPI ConstructSettingsHook(void* self, void* host, IUnknown* site) {
    if (!positioningReady) return constructSettings(self, host, site);
    {
        std::lock_guard lock(positionMutex);
        settingsWindows.erase(self);
    }
    void* result = constructSettings(self, host, site);
    HWND root = nullptr;
    IOleWindow* window = nullptr;
    if (site && SUCCEEDED(site->QueryInterface(IID_PPV_ARGS(&window)))) {
        HWND hwnd = nullptr;
        if (SUCCEEDED(window->GetWindow(&hwnd))) root = GetAncestor(hwnd, GA_ROOT);
        window->Release();
    }
    {
        std::lock_guard lock(positionMutex);
        settingsWindows[self] = {root, secondaryLayoutMonitor, creatingSecondaryHost || secondaryWindow != nullptr, currentSecondaryTray};
    }
    return result;
}

int (WINAPI* layoutLocation)(void*);
int WINAPI LayoutLocationHook(void* self) {
    if (!positioningReady) return layoutLocation(self);
    TaskbarLayoutSite site{};
    {
        std::lock_guard lock(positionMutex);
        auto it = settingsWindows.find(self);
        if (it != settingsWindows.end()) site = it->second;
        auto binding = secondaryBindings.find(site.owner ? site.owner : currentSecondaryTray);
        if (binding != secondaryBindings.end() && binding->second.monitor)
            site.secondaryMonitor = binding->second.monitor;
    }
    HMONITOR monitor = secondaryLayoutMonitor;
    if (!monitor && site.root && IsWindow(site.root))
        monitor = MonitorFromWindow(site.root, MONITOR_DEFAULTTONULL);
    if (site.secondaryMonitor && (!monitor || monitor == PrimaryMonitor()))
        monitor = site.secondaryMonitor;
    if (!monitor && secondaryWindow)
        monitor = MonitorFromWindow(secondaryWindow, MONITOR_DEFAULTTONULL);
    if ((creatingSecondaryHost || site.secondary || secondaryWindow) &&
        (!monitor || monitor == PrimaryMonitor())) return layoutLocation(self);
    if (!monitor) monitor = PrimaryMonitor();
    int edge = PositionForMonitor(monitor);
    return edge < 0 ? layoutLocation(self) : edge;
}

// Ask the native shell to re-read placement. A secondary taskbar that changes
// between horizontal and vertical can require recreation by Explorer.
bool HasPositionOverrides() {
    std::lock_guard lock(positionMutex);
    for (int edge : g_settings.position) if (edge >= 0) return true;
    return false;
}

int WindowsTaskbarEdge() {
    DWORD stored = ABE_BOTTOM, bytes = sizeof(stored);
    if (RegGetValueW(HKEY_CURRENT_USER,
            LR"(SOFTWARE\Microsoft\Windows\CurrentVersion\Explorer\Advanced)",
            L"TaskbarLocation", RRF_RT_REG_DWORD, nullptr, &stored, &bytes) != ERROR_SUCCESS ||
        stored > ABE_BOTTOM) return ABE_BOTTOM;
    return static_cast<int>(stored);
}

bool SecondaryRebuildNeeded(int defaultEdge, int primaryEdge) {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(nullptr, hwnd, L"Shell_SecondaryTrayWnd", nullptr))) {
        HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
        RECT rect{};
        if (!monitor || !GetWindowRect(hwnd, &rect) || IsRectEmpty(&rect)) return true;
        int edge = PositionForMonitor(monitor);
        if (edge < 0) edge = defaultEdge;
        const bool vertical = edge == ABE_LEFT || edge == ABE_RIGHT;
        if (vertical != (rect.bottom - rect.top > rect.right - rect.left)) return true;
        // A XAML settings object created before our hooks were installed
        // has no monitor binding. Recreate it once if its edge must differ.
        if (edge != primaryEdge) {
            std::lock_guard lock(positionMutex);
            const bool bound = std::any_of(settingsWindows.begin(), settingsWindows.end(),
                [&](const auto& entry) {
                    const auto& site = entry.second;
                    if (site.root == hwnd || site.secondaryMonitor == monitor) return true;
                    auto binding = secondaryBindings.find(site.owner);
                    return binding != secondaryBindings.end() && binding->second.monitor == monitor;
                });
            if (!bound) return true;
        }
    }
    return false;
}

void RefreshNativePositions() {
    if (!positioningReady) return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    DWORD trayThread = GetWindowThreadProcessId(tray, &pid);
    if (!tray || pid != GetCurrentProcessId()) return;
    const int defaultEdge = WindowsTaskbarEdge();
    int edge = PositionForMonitor(PrimaryMonitor());
    const bool rebuildSecondary = SecondaryRebuildNeeded(defaultEdge, edge < 0 ? defaultEdge : edge);
    if (edge >= 0 || primaryOverrideApplied.load()) {
        if (edge < 0) {
            edge = defaultEdge;
            primaryOverrideApplied = false;
        } else {
            primaryOverrideApplied = true;
        }
        SendMessageTimeoutW(tray, 0x5CA, 6, edge, SMTO_ABORTIFHUNG, 2000, nullptr);
    }
    // Horizontal/vertical secondary layout is chosen at creation time.
    // Temporarily report the multi-monitor setting as off inside Explorer
    // during this reload. The next reload reads the user's actual value.
    if (rebuildSecondary) {
        rebuildingSecondaryTaskbars = true;
        SendMessageTimeoutW(tray, WM_SETTINGCHANGE, 0,
            reinterpret_cast<LPARAM>(L"TraySettings"), SMTO_ABORTIFHUNG, 2000, nullptr);
        if (trayThread != GetCurrentThreadId()) {
            for (int i = 0; i < 100 && FindWindowW(L"Shell_SecondaryTrayWnd", nullptr); ++i)
                Sleep(20);
        }
        rebuildingSecondaryTaskbars = false;
    }
    SendMessageTimeoutW(tray, WM_SETTINGCHANGE, 0,
        reinterpret_cast<LPARAM>(L"TraySettings"), SMTO_ABORTIFHUNG, 2000, nullptr);
}

BOOL PositioningInit() {
    ReloadPositions();
    if (!HasPositionOverrides() && !(g_settings.hideWhenMaximized && !g_settings.positionOnly)) return FALSE;
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return FALSE;
    finishSecondaryMessage = RegisterWindowMessageW(L"Windhawk.SecondaryPosition." WH_MOD_ID);
    refreshAreasMessage = RegisterWindowMessageW(L"Windhawk.RefreshWorkAreas." WH_MOD_ID);
    // explorer.exe
    WindhawkUtils::SYMBOL_HOOK areaShell[] = {
        {{LR"(private: int __cdecl CTray::RecomputeWorkArea(struct HMONITOR__ *,struct tagRECT *))"}, &recalcArea, RecalcAreaHook},
        {{LR"(public: virtual void __cdecl CTray::RecomputeAllWorkareas(void))"}, &recalcAllAreas},
        {{LR"(struct CTrayStatic c_trayStatic)"}, &trayStatic},
    };

    // Older builds have the legacy sizing overloads. Transitional builds expose a feature switch.
    void* legacyVerify = nullptr;
    void* legacySizing = nullptr;
    void* featureImpl = nullptr;
    bool (WINAPI* featureEnabled)(void*, int) = nullptr;

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(public: virtual unsigned int __cdecl TrayUI::GetAutoHideFlags(void))"}, &autoHideFlags, AutoHideFlagsHook, true},
        {{LR"(public: virtual __int64 __cdecl TrayUI::WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64,bool *))"}, &primaryProc, PrimaryProcHook, true},
        {{LR"(public: virtual void __cdecl TrayUI::VerifySize(bool,bool))"}, &legacyVerify, nullptr, true},
        {{LR"(public: int __cdecl TrayUI::_HandleSizing(unsigned __int64,struct tagRECT *,unsigned int,bool))"}, &legacySizing, nullptr, true},
        {{LR"(class wil::details::FeatureImpl<struct __WilFeatureTraits_Feature_59213768> `private: static class wil::details::FeatureImpl<struct __WilFeatureTraits_Feature_59213768> & __cdecl wil::Feature<struct __WilFeatureTraits_Feature_59213768>::GetImpl(void)'::`2'::impl)",
          LR"(class wil::details::FeatureImpl<struct __WilExternalFeatureTraits_Feature_59213768> `private: static class wil::details::FeatureImpl<struct __WilExternalFeatureTraits_Feature_59213768> & __cdecl wil::Feature<struct __WilExternalFeatureTraits_Feature_59213768>::GetImpl(void)'::`2'::impl)"}, &featureImpl, nullptr, true},
        {{LR"(public: bool __cdecl wil::details::FeatureImpl<struct __WilFeatureTraits_Feature_59213768>::__private_IsEnabled(enum wil::ReportingKind))",
          LR"(public: bool __cdecl wil::details::FeatureImpl<struct __WilExternalFeatureTraits_Feature_59213768>::__private_IsEnabled(enum wil::ReportingKind))"}, &featureEnabled, nullptr, true},
        {{LR"(public: virtual struct HMONITOR__ * __cdecl CSecondaryTray::GetMonitor(void))"}, &secondaryMonitor, nullptr, true},
        {{LR"(public: virtual struct HWND__ * __cdecl CSecondaryTray::GetTrayWindow(void))"}, &secondaryTrayWindow, nullptr, true},
        {{LR"(public: virtual void __cdecl CSecondaryTray::InitModelAndHost(struct winrt::WindowsUdk::UI::Shell::TaskbarModel))"}, &initSecondaryHost, InitSecondaryHostHook, true},
        {{LR"(public: void __cdecl TrayUI::_GetSaveStateAndInitRects(void))"}, &primaryLoad, PrimaryLoadHook, true},
        {{LR"(private: long __cdecl CSecondaryTray::_LoadSettings(void))"}, &secondaryLoad, SecondaryLoadHook, true},
        {{LR"(private: virtual __int64 __cdecl CSecondaryTray::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"}, &secondaryProc, SecondaryProcHook, true},
        {{LR"(public: __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings::TaskbarSettings(struct ITrayComponentHost *,struct ITaskListWndSite *))"}, &constructSettings, ConstructSettingsHook, true},
        {{LR"(public: enum winrt::WindowsUdk::UI::Shell::TaskbarLocation __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings::Location(void))"}, &layoutLocation, LayoutLocationHook, true}
    };
    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) return FALSE;
    nativeAreasReady = primaryProc && autoHideFlags && refreshAreasMessage &&
        WindhawkUtils::HookSymbols(GetModuleHandleW(nullptr), areaShell, ARRAYSIZE(areaShell));
    if (!nativeAreasReady) Wh_Log(L"Native maximized work-area support unavailable");
    const bool fourEdges = (featureImpl || featureEnabled)
        ? featureImpl && featureEnabled && featureEnabled(featureImpl, 0)
        : !legacyVerify && !legacySizing;
    if (fourEdges && primaryProc && primaryLoad && secondaryMonitor && secondaryLoad &&
        secondaryProc && constructSettings && layoutLocation && finishSecondaryMessage) {
        auto reg = reinterpret_cast<decltype(&RegGetValueW)>(
            GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "RegGetValueW"));
        positioningReady = reg && WindhawkUtils::SetFunctionHook(reg, ReadValueHook, &readValue);
    }
    if (!positioningReady) Wh_Log(L"Native taskbar positioning unavailable");
    return positioningReady || nativeAreasReady;
}
}  // namespace

// Note: explorer.exe runs the native layout/work-area hooks directly
// (using Wh_ModSettingsChanged(BOOL*) and Wh_ModBeforeUninit()), while
// windhawk.exe uses the tool-mod boilerplate below.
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
    WCHAR hostPath[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, hostPath, ARRAYSIZE(hostPath));
    if (!length || length >= ARRAYSIZE(hostPath)) return FALSE;
    const WCHAR* name = wcsrchr(hostPath, L'\\');
    name = name ? name + 1 : hostPath;
    explorerHost = _wcsicmp(name, L"explorer.exe") == 0;
    if (explorerHost) return PositioningInit();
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
    if (explorerHost) {
        if (HasPositionOverrides()) RefreshNativePositions();
        if (g_settings.hideWhenMaximized && !g_settings.positionOnly) RefreshWorkAreas();
        return;
    }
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

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    if (explorerHost) {
        bool hadOverrides = HasPositionOverrides();
        bool areaChanged = false;
        if (ReloadPositions(&areaChanged) && (hadOverrides || HasPositionOverrides())) RefreshNativePositions();
        if (areaChanged) RefreshWorkAreas();
        if (!HasPositionOverrides() && !(g_settings.hideWhenMaximized && !g_settings.positionOnly))
            *reload = TRUE;
        return TRUE;
    }
    if (!g_isToolModProcessLauncher) WhTool_ModSettingsChanged();
    return TRUE;
}

void Wh_ModBeforeUninit() {
    if (explorerHost) {
        releasingPositions = true;
        if (g_settings.hideWhenMaximized && !g_settings.positionOnly) RefreshWorkAreas();
        if (HasPositionOverrides() || primaryOverrideApplied.load()) RefreshNativePositions();
    }
}

void Wh_ModUninit() {
    if (explorerHost) return;
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
