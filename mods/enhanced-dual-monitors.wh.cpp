// ==WindhawkMod==
// @id              enhanced-dual-monitors
// @name            Enhanced Dual Monitors
// @description     True dual-primary desktop mode: native System Tray & Action Center on secondary taskbars, independent per-monitor pins/windows, per-monitor app launch, flyouts, Alt+Tab, and Win+D.
// @version         2.0.2
// @author          Cleh-Jr
// @github          https://github.com/Cleh-Jr
// @license         MIT
// @include         explorer.exe
// @include         RuntimeBroker.exe
// @include         sihost.exe
// @include         StartMenuExperienceHost.exe
// @include         ShellExperienceHost.exe
// @include         SearchApp.exe
// @include         SearchHost.exe
// @include         ShellHost.exe
// @include         Taskmgr.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshell32 -luuid -lpsapi -lruntimeobject -lgdi32 -lshcore -ldwmapi -lcomctl32 -luser32 -lversion -ladvapi32 -luxtheme -lmsimg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Enhanced Dual Monitors

Transforms Windows extended multi-monitor mode into a true **dual-primary desktop experience** — each display gets its own complete taskbar controls, independent app launching/minimizing, active-display shell flyouts, per-monitor `Alt+Tab`, and per-monitor `Win+D`.

## Key Features

1. **Native Secondary Taskbar System Tray & Action Center**:
   - Embeds real native Win32 `WS_CHILD` controls directly inside secondary taskbars (`Shell_SecondaryTrayWnd`) while leaving native Start, Search, Task View, and Clock intact.
   - **Left of Clock**: Overflow chevron (`^`) + live promoted & system tray icons (Ethernet, Volume, Steam, EarTrumpet, etc.) with native hover highlights, per-monitor tooltips on the secondary display, and zero-warp click & rect routing.
   - **Right of Clock**: **Action Center** button (with unread / Focus Assist indicator) and **Show Desktop** edge strip.
   - Cleanly adjusts `WorkerW` without overlapping buttons and respects fullscreen apps/games.

2. **Independent Taskbar per Monitor**:
   - Separates running window buttons, pinned apps (mirrored everywhere or independent per monitor), custom button order, per-monitor `.lnk` shortcut properties, and drag-and-drop pinning across monitors.
   - `focusScope: thisMonitor` by default so each monitor activates, minimizes, restores, and launches its own app instances independently.

3. **Per-Monitor App Launch & Isolation**:
   - Multi-slot launch tracking routes apps opened from taskbar pins, Start Menu, Search, or taskbar context menus (including elevated **Task Manager** / `Ctrl+Shift+Esc`) directly onto the monitor where they were invoked, with automatic resolution & DPI work-area clamping.

4. **Active-Display Shell Flyouts**:
   - **Start Menu** (`Win`), **Search** (`Win+S`), **Action Center** (`Win+A` and the secondary tray button), **Project** (`Win+P`), **Connect** (`Win+K`), **Tray Overflow** (`^`), and system/tray flyouts open on the active monitor with full resolution scaling across mixed displays and negative monitor coordinates.

5. **Per-Monitor `Alt+Tab` & `Win+Alt+Tab`**:
   - `Alt+Tab` shows windows belonging to the active monitor (including minimized windows), while `Win+Alt+Tab` offers a configurable overview across all displays.

6. **Per-Monitor `Win+D` (Show Desktop)**:
   - `Win+D` and the secondary Show Desktop strip minimize/restore only windows on the active monitor while preserving `WS_EX_TOPMOST` overlays and supporting custom ignore rules.

## Compatibility

- **TaskbarX**: Compatible — preserves the native `WorkerW` / `MSTaskListWClass` structure on secondary taskbars and trims only its right edge cleanly for the added tray controls, so TaskbarX icon centering and taskbar styling continue working smoothly alongside this mod.
- **EarTrumpet**: Full dual-monitor support — EarTrumpet's tray icon renders live with tooltips and zero-warp clicks on secondary taskbars, and its volume flyout opens and docks cleanly above the taskbar on whichever monitor you click (both expanded and compact views).
- **Taskbar Clock Customization**: Compatible — the native secondary `ClockButton` is preserved (never hidden or mirrored), so custom clock formats continue working natively on every display.
- **Overlapping Windhawk Mods**: Disable standalone overlapping mods (`taskbar-independent-per-monitor`, `taskbar-primary-on-secondary-monitor`, `start-menu-open-location`, `action-center-active-display`, `alt-tab-per-monitor`, `win-d-per-monitor`) when using Enhanced Dual Monitors to avoid hook conflicts.

## Requirements & Setup

- 64-bit Windows 10 (built and verified on Build 19045 / 22H2) or Windows 11.
- Enable **Settings -> Personalization -> Taskbar -> Multiple displays -> Show taskbar on all displays**.

## Why This Mod Exists

While standalone mods handle individual dual-monitor pieces separately, running several of them together often causes hook collisions, missing tray controls on secondary monitors, or broken flyout sizing across mixed resolutions. **Enhanced Dual Monitors** introduces capabilities that do not exist together in standalone mods and coordinates all dual-monitor behavior in one unified codebase:

- **Original Native `WS_CHILD` Secondary Tray & Zero-Warp Engine**: Inserts real Win32 child controls for the overflow chevron (`^`), promoted/system tray icons (with per-monitor hover & tooltips), Action Center, and Show Desktop directly inside `Shell_SecondaryTrayWnd` without hiding the native Clock/Start/Search/Task View, without DWM visual-mirror hacks, and without cursor warping.
- **Native Action Center Height & EarTrumpet Multi-Monitor Support**: Hooks `CActionCenterExperienceManager::GetViewPosition` so Action Center reflows to the active display's height, and docks **EarTrumpet** cleanly above the clicked taskbar in both expanded and compact states.
- **TaskbarX & Native Clock Compatibility + Elevated Task Manager Launch**: Keeps `WorkerW`/`MSTaskListWClass` and `ClockButton` intact for TaskbarX and clock customization mods, and places elevated **Task Manager** (`Taskmgr.exe`) windows on the active monitor via in-process launch tracking.
- **Unified, Conflict-Free Integration**: Combines independent per-monitor taskbars, active-display shell flyouts, per-monitor `Alt+Tab`, and per-monitor `Win+D` with shared state so taskbar clicks, Start/Search launches, and flyout positioning stay synchronized.

## Credits & Acknowledgments

Enhanced Dual Monitors gratefully acknowledges and adapts concepts/implementations from these MIT-licensed open-source Windhawk mods, alongside newly developed native secondary tray, flyout scaling, EarTrumpet, and launch-isolation components:

- **[Independent taskbar per monitor](https://github.com/2ndSky95)** (`taskbar-independent-per-monitor`) by **[2ndSky95](https://github.com/2ndSky95)** — MIT License
- **[Alt+Tab per monitor](https://github.com/L3r0yThingz)** (`alt-tab-per-monitor`) by **[L3r0y](https://github.com/L3r0yThingz)** — MIT License
- **[Win+D per monitor (show desktop)](https://github.com/easyatm)** (`win-d-per-monitor`) by **[easyatm](https://github.com/easyatm)** — MIT License
- **[Start menu open location](https://github.com/m417z)** (`start-menu-open-location`) by **[m417z](https://github.com/m417z)** — MIT License
- **[Action Center on Active Display](https://github.com/ereinaimer)** (`action-center-active-display`) by **[ereinaimer](https://github.com/ereinaimer)** — MIT License
- **[Primary taskbar on secondary monitor](https://github.com/m417z)** (`taskbar-primary-on-secondary-monitor`) by **[m417z](https://github.com/m417z)** — MIT License (architectural inspiration)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableSecondaryTaskbarClone: true
  $name: Add native System Tray & Action Center to secondary taskbars
  $description: Embeds native System Tray (^ + system/promoted icons), Action Center, and Show Desktop controls on secondary taskbars while preserving native Start, Search, Task View, and Clock.
- cloneSystemTray: true
  $name: Show System Tray icons & overflow (^) on secondary taskbars
  $description: Adds the overflow chevron (^) and live system/app tray icons (Ethernet, EarTrumpet, Steam, etc.) with native tooltips to the left of the secondary Clock.
- showActionCenterOnSecondary: true
  $name: Show Action Center & Show Desktop on secondary taskbars
  $description: Adds the Action Center button and Show Desktop edge strip to the right of the secondary Clock.
- enableIndependentTaskbar: true
  $name: Independent taskbar per monitor (buttons, pins & order)
  $description: Separates running windows, pinned apps, and icon ordering per monitor.
- windowMode: monitor
  $name: Taskbar window display mode
  $options:
  - monitor: Only windows on that monitor
  - primaryAll: Primary shows all, secondary shows own monitor
  - all: All taskbars show all windows
- pinMode: everywhere
  $name: Pinned apps mode
  $options:
  - everywhere: Same pins on every monitor
  - perTaskbar: Independent pins per monitor
- unassignedPins: all
  $name: Unassigned pins appear on
  $options:
  - all: All monitors
  - primary: Primary monitor only
- alwaysOnAllTaskbars:
  - ""
  $name: Processes always shown on all taskbars
  $description: Process names (e.g. discord.exe) or full paths shown on every taskbar.
- showAppsOnAllTaskbars: true
  $name: Enforce "Show taskbar buttons on all taskbars" internally
  $description: Allows per-monitor filtering to override Windows taskbar mode without changing system settings.
- foregroundFix: true
  $name: Click pin to focus/restore existing window
  $description: Clicking a pinned app activates an existing instance instead of launching another (Shift+Click still opens a new instance).
- focusScope: thisMonitor
  $name: Pin click focus scope
  $options:
  - thisMonitor: Only match windows on the clicked monitor (Dual-Primary mode)
  - anyMonitor: Match windows across any monitor
- launchOnClickedMonitor: true
  $name: Launch pinned apps on clicked monitor
  $description: Moves newly launched windows from a taskbar pin onto the monitor where the pin was clicked.
- launchFromStartSearchOnActiveMonitor: true
  $name: Launch apps from Start/Search on active monitor
  $description: Places newly opened windows launched via Start Menu or Search onto the monitor where Start/Search was opened.
- slideAnimation: true
  $name: Windows 11 slide-in animation
  $description: Slide animation on Windows 11 when moving windows between monitors.
- enablePerMonitorFlyouts: true
  $name: Open Start, Search, Action Center & Tray flyouts on active monitor
  $description: Redirects Start Menu, Search, Action Center, Tray Overflow, and Clock/Volume/Network popups to the active display.
- startMenuLocation: cursor
  $name: Start Menu location
  $options:
  - cursor: Monitor where cursor / taskbar click occurred
  - primary: Primary monitor
- enablePerMonitorAltTab: true
  $name: Per-monitor Alt+Tab switcher
  $description: Shows Alt+Tab switcher and filters windows per monitor.
- altTabLocation: cursor
  $name: "Alt+Tab: Display location"
  $options:
  - cursor: Monitor under cursor
  - primary: Primary monitor
- altTabWindows: cursorMonitor
  $name: "Alt+Tab: Windows to show"
  $options:
  - cursorMonitor: Windows on cursor monitor
  - allMonitors: Windows from all monitors
  - cursorMonitorExceptPrimary: Cursor monitor (all windows when on primary)
- winAltTabLocation: primary
  $name: "Win+Alt+Tab: Display location"
  $options:
  - primary: Primary monitor
  - cursor: Monitor under cursor
- winAltTabWindows: allMonitors
  $name: "Win+Alt+Tab: Windows to show"
  $options:
  - allMonitors: Windows from all monitors
  - cursorMonitor: Windows on cursor monitor
  - cursorMonitorExceptPrimary: Cursor monitor (all windows when on primary)
- enablePerMonitorWinD: true
  $name: Per-monitor Win+D (Show Desktop)
  $description: Win+D and secondary Show Desktop button minimize/restore only windows on the active monitor.
- winDIgnoreTopmostNoTitleBar: true
  $name: "Win+D: Ignore topmost captionless tool windows"
  $description: Skips overlays and floating toolbars without title bars during Win+D.
- winDMinWindowSize: 100
  $name: "Win+D: Minimum window size (px)"
  $description: Windows smaller than this width/height are ignored by Win+D.
- ignoreRules:
  - - title: ""
      $name: Window title
      $description: Exact window title to ignore (optional)
    - className: ""
      $name: Window class name
      $description: Exact window class name to ignore (optional)
  $name: "Win+D: Ignored windows"
  $description: Custom list of windows to exclude from Win+D minimize/restore.
*/
// ==/WindhawkModSettings==

// >>> BEGIN src/common/edm_common.hpp <<<

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WINVER
#define WINVER 0x0A00
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#ifndef NTDDI_VERSION
#define NTDDI_VERSION 0x0A00000B
#endif

#ifndef EDM_UNIT_TEST
#include <windhawk_utils.h>
#endif

#include <windows.h>

#ifndef EDM_UNIT_TEST
#include <commctrl.h>
#include <dwmapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <propsys.h>
#include <psapi.h>
#include <appmodel.h>
#include <uiautomation.h>
#include <shellscalingapi.h>
#include <servprov.h>
#include <uxtheme.h>
#include <wtsapi32.h>
#endif

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <list>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#ifndef EDM_UNIT_TEST
#undef GetCurrentTime
#include <winrt/base.h>
#include <winrt/Windows.UI.Xaml.h>
#endif

namespace edm {

// ============================================================================
// Pure Geometry & Layout Helpers (Unit-Testable without Windhawk)
// ============================================================================
namespace geom {

struct WorkerWLayout {
    int searchX = 0;
    int searchW = 0;
    int workerX = 0;
    int workerW = 0;
    int trayX = 0;
    int trayW = 0;
};

struct SecondaryNativeLayout {
    int workerX = 0;
    int workerW = 0;
    int trayIconsX = 0;
    int trayIconsW = 0;
    int clockX = 0;
    int clockW = 0;
    int actionAreaX = 0;
    int actionAreaW = 0;
};

inline int ScaleByDpi(int value, UINT srcDpi, UINT dstDpi) {
    if (srcDpi == 0 || dstDpi == 0 || srcDpi == dstDpi) {
        return value;
    }
    return MulDiv(value, static_cast<int>(dstDpi), static_cast<int>(srcDpi));
}

inline RECT ComputeFlyoutRect(
    const RECT& reqRect,
    const RECT& srcWork,
    UINT srcDpiX,
    UINT srcDpiY,
    const RECT& dstWork,
    UINT dstDpiX,
    UINT dstDpiY,
    bool isLeftAnchored,
    bool allowFullHeight) {
    const int srcWorkH = std::max<int>(1, srcWork.bottom - srcWork.top);
    const int dstWorkW = std::max<int>(1, dstWork.right - dstWork.left);
    const int dstWorkH = std::max<int>(1, dstWork.bottom - dstWork.top);

    const int reqW = std::max<int>(1, reqRect.right - reqRect.left);
    const int reqH = std::max<int>(1, reqRect.bottom - reqRect.top);

    const bool isFullHeight = allowFullHeight && (reqH >= srcWorkH - 16);

    int targetW = std::clamp(ScaleByDpi(reqW, srcDpiX, dstDpiX), 1, dstWorkW);
    int targetH = isFullHeight
        ? dstWorkH
        : std::clamp(ScaleByDpi(reqH, srcDpiY, dstDpiY), 1, dstWorkH);

    int targetX = dstWork.left;
    if (isLeftAnchored) {
        int leftOffset = std::max<int>(0, reqRect.left - srcWork.left);
        int scaledLeftOffset = ScaleByDpi(leftOffset, srcDpiX, dstDpiX);
        targetX = dstWork.left + scaledLeftOffset;
    } else {
        int rightOffset = std::max<int>(0, srcWork.right - reqRect.right);
        int scaledRightOffset = ScaleByDpi(rightOffset, srcDpiX, dstDpiX);
        targetX = dstWork.right - scaledRightOffset - targetW;
    }
    targetX = std::clamp<int>(targetX, dstWork.left, dstWork.right - targetW);

    int targetY = dstWork.top;
    if (!isFullHeight) {
        int bottomOffset = std::max<int>(0, srcWork.bottom - reqRect.bottom);
        int scaledBottomOffset = ScaleByDpi(bottomOffset, srcDpiY, dstDpiY);
        targetY = dstWork.bottom - scaledBottomOffset - targetH;
        targetY = std::clamp<int>(targetY, dstWork.top, dstWork.bottom - targetH);
    }

    RECT out{};
    out.left = targetX;
    out.top = targetY;
    out.right = targetX + targetW;
    out.bottom = targetY + targetH;
    return out;
}

inline POINT MapMirrorPointToSource(
    int localX,
    int localY,
    int dstW,
    int dstH,
    const RECT& srcRect) {
    const int srcW = std::max<int>(1, srcRect.right - srcRect.left);
    const int srcH = std::max<int>(1, srcRect.bottom - srcRect.top);
    if (dstW <= 0 || dstH <= 0) {
        return {srcRect.left, srcRect.top};
    }
    int clampedX = std::clamp(localX, 0, dstW - 1);
    int clampedY = std::clamp(localY, 0, dstH - 1);
    int sx = srcRect.left + MulDiv(clampedX, srcW, dstW);
    int sy = srcRect.top + MulDiv(clampedY, srcH, dstH);
    sx = std::clamp<int>(sx, srcRect.left, srcRect.right - 1);
    sy = std::clamp<int>(sy, srcRect.top, srcRect.bottom - 1);
    return {sx, sy};
}

inline WorkerWLayout ComputeWorkerWLayout(
    int secW,
    int /*secH*/,
    int startRight,
    int desiredLeftW,
    int desiredRightW,
    int maxLeftPct,
    int minWorkerW) {
    WorkerWLayout layout{};
    startRight = std::clamp(startRight, 0, std::max(0, secW));
    const int available = std::max(0, secW - startRight);
    const int effectiveMinWorker = std::min(std::max(0, minWorkerW), available);

    int trayW = std::max(0, desiredRightW);
    int capLeftW = (maxLeftPct > 0 && secW > 0)
        ? std::max(0, (secW * std::clamp(maxLeftPct, 0, 60)) / 100)
        : 0;
    int searchW = std::clamp(desiredLeftW, 0, capLeftW);

    // Ensure WorkerW retains at least effectiveMinWorker; shrink Search first, then Tray.
    int maxUsedByClones = std::max(0, available - effectiveMinWorker);
    if (searchW + trayW > maxUsedByClones) {
        int excess = (searchW + trayW) - maxUsedByClones;
        int shrinkSearch = std::min(searchW, excess);
        searchW -= shrinkSearch;
        excess -= shrinkSearch;
        if (excess > 0) {
            int shrinkTray = std::min(trayW, excess);
            trayW -= shrinkTray;
        }
    }

    layout.searchX = startRight;
    layout.searchW = searchW;
    layout.workerX = startRight + searchW;
    layout.trayW = trayW;
    layout.trayX = secW - trayW;
    layout.workerW = std::max(0, layout.trayX - layout.workerX);
    return layout;
}

inline RECT ClampWindowRectToWorkArea(
    const RECT& winRect,
    const RECT& srcWork,
    const RECT& dstWork,
    UINT srcDpi,
    UINT dstDpi,
    bool scaleByDpi = true) {
    const int srcWorkW = std::max<int>(1, srcWork.right - srcWork.left);
    const int srcWorkH = std::max<int>(1, srcWork.bottom - srcWork.top);
    const int dstWorkW = std::max<int>(1, dstWork.right - dstWork.left);
    const int dstWorkH = std::max<int>(1, dstWork.bottom - dstWork.top);

    const int rawW = std::max<int>(120, winRect.right - winRect.left);
    const int rawH = std::max<int>(90, winRect.bottom - winRect.top);

    const int scaledW = scaleByDpi ? ScaleByDpi(rawW, srcDpi, dstDpi) : rawW;
    const int scaledH = scaleByDpi ? ScaleByDpi(rawH, srcDpi, dstDpi) : rawH;
    int newW = std::clamp(scaledW, 120, dstWorkW);
    int newH = std::clamp(scaledH, 90, dstWorkH);

    // Map relative center proportionally onto dstWork, then clamp strictly inside dstWork.
    int srcRelCenterX = ((winRect.left + winRect.right) / 2) - srcWork.left;
    int srcRelCenterY = ((winRect.top + winRect.bottom) / 2) - srcWork.top;
    int dstCenterX = dstWork.left + MulDiv(srcRelCenterX, dstWorkW, srcWorkW);
    int dstCenterY = dstWork.top + MulDiv(srcRelCenterY, dstWorkH, srcWorkH);

    int newX = std::clamp<int>(dstCenterX - newW / 2, dstWork.left, dstWork.right - newW);
    int newY = std::clamp<int>(dstCenterY - newH / 2, dstWork.top, dstWork.bottom - newH);

    RECT out{};
    out.left = newX;
    out.top = newY;
    out.right = newX + newW;
    out.bottom = newY + newH;
    return out;
}

inline POINT ScreenPointToVirtualDeskNormalized(POINT pt, int vx, int vy, int vw, int vh) {
    if (vw <= 1 || vh <= 1) {
        return {0, 0};
    }
    int dx = std::clamp(static_cast<int>(pt.x) - vx, 0, vw - 1);
    int dy = std::clamp(static_cast<int>(pt.y) - vy, 0, vh - 1);
    int nx = MulDiv(dx, 65535, vw - 1);
    int ny = MulDiv(dy, 65535, vh - 1);
    return {std::clamp(nx, 0, 65535), std::clamp(ny, 0, 65535)};
}

inline RECT MapPrimaryRectToMirrorRect(
    const RECT& itemRect,
    const RECT& priTrayRect,
    const RECT& mirrorRect) {
    const int priW = std::max<int>(1, priTrayRect.right - priTrayRect.left);
    const int priH = std::max<int>(1, priTrayRect.bottom - priTrayRect.top);
    const int mirW = std::max<int>(1, mirrorRect.right - mirrorRect.left);
    const int mirH = std::max<int>(1, mirrorRect.bottom - mirrorRect.top);
    RECT out{};
    out.left   = mirrorRect.left + MulDiv(itemRect.left   - priTrayRect.left, mirW, priW);
    out.right  = mirrorRect.left + MulDiv(itemRect.right  - priTrayRect.left, mirW, priW);
    out.top    = mirrorRect.top  + MulDiv(itemRect.top    - priTrayRect.top,  mirH, priH);
    out.bottom = mirrorRect.top  + MulDiv(itemRect.bottom - priTrayRect.top,  mirH, priH);
    out.left   = std::clamp<LONG>(out.left,   mirrorRect.left, mirrorRect.right);
    out.right  = std::clamp<LONG>(out.right,  out.left,        mirrorRect.right);
    out.top    = std::clamp<LONG>(out.top,    mirrorRect.top,  mirrorRect.bottom);
    out.bottom = std::clamp<LONG>(out.bottom, out.top,         mirrorRect.bottom);
    return out;
}

inline SecondaryNativeLayout ComputeSecondaryNativeLayout(
    int secW,
    int workerLeft,
    int nativeClockW,
    int desiredTrayIconsW,
    int desiredActionAreaW,
    int minWorkerW = 120) {
    SecondaryNativeLayout layout{};
    secW = std::max(0, secW);
    workerLeft = std::clamp(workerLeft, 0, secW);
    const int available = std::max(0, secW - workerLeft);
    const int effectiveMinWorker = std::min(std::max(0, minWorkerW), available);
    const int maxRight = std::max(0, available - effectiveMinWorker);

    int clockW = std::max(0, nativeClockW);
    if (clockW > maxRight) {
        clockW = maxRight;
    }
    int actionW = std::max(0, desiredActionAreaW);
    int trayW = std::max(0, desiredTrayIconsW);

    if (trayW + clockW + actionW > maxRight) {
        int excess = (trayW + clockW + actionW) - maxRight;
        int shrinkTray = std::min(trayW, excess);
        trayW -= shrinkTray;
        excess -= shrinkTray;
        if (excess > 0) {
            int shrinkAction = std::min(actionW, excess);
            actionW -= shrinkAction;
        }
    }

    layout.actionAreaW = actionW;
    layout.actionAreaX = secW - actionW;
    layout.clockW = clockW;
    layout.clockX = layout.actionAreaX - clockW;
    layout.trayIconsW = trayW;
    layout.trayIconsX = layout.clockX - trayW;
    layout.workerX = workerLeft;
    layout.workerW = std::max(0, layout.trayIconsX - workerLeft);
    return layout;
}

inline RECT ClampFlyoutToWorkArea(
    const RECT& curRect,
    const RECT& dstWork,
    bool anchorRight,
    bool treatTallAsFullHeight) {
    const int dstW = std::max<int>(1, dstWork.right - dstWork.left);
    const int dstH = std::max<int>(1, dstWork.bottom - dstWork.top);

    const int rawW = std::max<int>(1, curRect.right - curRect.left);
    const int rawH = std::max<int>(1, curRect.bottom - curRect.top);
    const int w = std::clamp(rawW, 1, dstW);
    const bool fullH = treatTallAsFullHeight && (rawH >= dstH - 16);
    const int h = fullH ? dstH : std::clamp(rawH, 1, dstH);

    int x = dstWork.left;
    if (anchorRight) {
        if (fullH || curRect.right > dstWork.right || curRect.left < dstWork.left) {
            x = dstWork.right - w;
        } else {
            const int rightOffset = std::max<int>(0, dstWork.right - curRect.right);
            x = std::clamp<int>(dstWork.right - rightOffset - w, dstWork.left, dstWork.right - w);
        }
    } else {
        x = std::clamp<int>(curRect.left, dstWork.left, dstWork.right - w);
    }

    const int y = fullH
        ? dstWork.top
        : std::clamp<int>(curRect.top, dstWork.top, dstWork.bottom - h);

    RECT out{};
    out.left = x;
    out.top = y;
    out.right = x + w;
    out.bottom = y + h;
    return out;
}

}  // namespace geom

// ============================================================================
// Pure Multi-Slot Launch Queue (Unit-Testable)
// ============================================================================
struct LaunchEntry {
    std::wstring appKey;
    uintptr_t targetMon = 0;
    ULONGLONG expireTick = 0;
    bool anyApp = false;
};

class LaunchQueueModel {
public:
    static constexpr size_t kMaxEntries = 16;

    void Push(const std::wstring& appKeyLower, uintptr_t targetMon, ULONGLONG nowTick, ULONGLONG ttlMs, bool anyApp) {
        if (targetMon == 0) return;
        PruneExpired(nowTick);
        // Replace existing matching key or identical anyApp arm so rapid repeats stay fresh.
        for (auto& e : m_entries) {
            if (e.anyApp == anyApp && e.appKey == appKeyLower) {
                e.targetMon = targetMon;
                e.expireTick = nowTick + ttlMs;
                return;
            }
        }
        if (m_entries.size() >= kMaxEntries) {
            m_entries.erase(m_entries.begin());
        }
        m_entries.push_back(LaunchEntry{appKeyLower, targetMon, nowTick + ttlMs, anyApp});
    }

    uintptr_t ConsumeMatch(const std::wstring& appKeyLower, ULONGLONG nowTick, bool removeSpecific, bool consumeAnyApp = false) {
        PruneExpired(nowTick);
        // Prefer exact appKey match (most recent first).
        if (!appKeyLower.empty()) {
            for (auto it = m_entries.rbegin(); it != m_entries.rend(); ++it) {
                if (!it->anyApp && !it->appKey.empty() && it->appKey == appKeyLower) {
                    uintptr_t mon = it->targetMon;
                    if (removeSpecific) {
                        m_entries.erase(std::next(it).base());
                    }
                    return mon;
                }
            }
        }
        // Fallback to most recent armed shell launch (Start/Search).
        for (auto it = m_entries.rbegin(); it != m_entries.rend(); ++it) {
            if (it->anyApp) {
                uintptr_t mon = it->targetMon;
                if (consumeAnyApp) {
                    m_entries.erase(std::next(it).base());
                }
                return mon;
            }
        }
        return 0;
    }

    uintptr_t PeekSpecificMatch(const std::wstring& appKeyLower, ULONGLONG nowTick) {
        PruneExpired(nowTick);
        if (appKeyLower.empty()) return 0;
        for (auto it = m_entries.rbegin(); it != m_entries.rend(); ++it) {
            if (!it->anyApp && !it->appKey.empty() && it->appKey == appKeyLower) {
                return it->targetMon;
            }
        }
        return 0;
    }

    uintptr_t ConsumeAnyAppMatch(ULONGLONG nowTick, bool remove = true) {
        PruneExpired(nowTick);
        for (auto it = m_entries.rbegin(); it != m_entries.rend(); ++it) {
            if (it->anyApp) {
                uintptr_t mon = it->targetMon;
                if (remove) {
                    m_entries.erase(std::next(it).base());
                }
                return mon;
            }
        }
        return 0;
    }

    uintptr_t PeekMatch(const std::wstring& appKeyLower, ULONGLONG nowTick) {
        return ConsumeMatch(appKeyLower, nowTick, false);
    }

    void Clear() { m_entries.clear(); }
    size_t Size() const { return m_entries.size(); }

private:
    void PruneExpired(ULONGLONG nowTick) {
        m_entries.erase(
            std::remove_if(m_entries.begin(), m_entries.end(),
                [nowTick](const LaunchEntry& e) { return nowTick >= e.expireTick; }),
            m_entries.end());
    }

    std::vector<LaunchEntry> m_entries;
};

#ifndef EDM_UNIT_TEST

// ============================================================================
// Runtime Process, OS Detection, Settings, Shared State & Module Bridges
// ============================================================================

enum class TargetProcess {
    Unknown = 0,
    Explorer,
    RuntimeBroker,
    Sihost,
    StartMenuExperienceHost,
    ShellExperienceHost,
    SearchApp,
    SearchHost,
    ShellHost,
    EarTrumpet,
    Taskmgr,
};

struct OsVersionInfo {
    DWORD major = 0;
    DWORD minor = 0;
    DWORD build = 0;
    bool isWin10 = false;
    bool isWin11 = false;
};

inline TargetProcess g_process = TargetProcess::Unknown;
inline OsVersionInfo g_os{};
inline std::atomic<bool> g_unloading{false};

inline std::wstring ToLower(std::wstring s) {
    for (auto& c : s) {
        c = static_cast<wchar_t>(towlower(c));
    }
    return s;
}

inline void DetectProcessAndOs() {
    wchar_t exePath[MAX_PATH]{};
    DWORD len = GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    if (len > 0 && len < MAX_PATH) {
        const wchar_t* name = wcsrchr(exePath, L'\\');
        name = name ? name + 1 : exePath;
        if (_wcsicmp(name, L"explorer.exe") == 0) g_process = TargetProcess::Explorer;
        else if (_wcsicmp(name, L"RuntimeBroker.exe") == 0) g_process = TargetProcess::RuntimeBroker;
        else if (_wcsicmp(name, L"sihost.exe") == 0) g_process = TargetProcess::Sihost;
        else if (_wcsicmp(name, L"StartMenuExperienceHost.exe") == 0) g_process = TargetProcess::StartMenuExperienceHost;
        else if (_wcsicmp(name, L"ShellExperienceHost.exe") == 0) g_process = TargetProcess::ShellExperienceHost;
        else if (_wcsicmp(name, L"SearchApp.exe") == 0) g_process = TargetProcess::SearchApp;
        else if (_wcsicmp(name, L"SearchHost.exe") == 0) g_process = TargetProcess::SearchHost;
        else if (_wcsicmp(name, L"ShellHost.exe") == 0) g_process = TargetProcess::ShellHost;
        else if (_wcsicmp(name, L"Taskmgr.exe") == 0) g_process = TargetProcess::Taskmgr;
    }

    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto* pRtlGetVersion = reinterpret_cast<RtlGetVersion_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    if (pRtlGetVersion) {
        OSVERSIONINFOW osv{};
        osv.dwOSVersionInfoSize = sizeof(osv);
        if (pRtlGetVersion(&osv) == 0) {
            g_os.major = osv.dwMajorVersion;
            g_os.minor = osv.dwMinorVersion;
            g_os.build = osv.dwBuildNumber;
            g_os.isWin10 = (osv.dwMajorVersion == 10 && osv.dwBuildNumber < 22000);
            g_os.isWin11 = (osv.dwMajorVersion == 10 && osv.dwBuildNumber >= 22000);
        }
    }
}

struct Settings {
    // Secondary taskbar native controls
    bool enableSecondaryTaskbarClone = true;
    bool cloneSearchBar = false;
    bool cloneSystemTray = true;
    bool showActionCenterOnSecondary = true;
    int maxSearchBarWidthPercent = 22;

    // Independent taskbar per monitor
    bool enableIndependentTaskbar = true;
    int windowMode = 0;         // 0 = monitor, 1 = primaryAll, 2 = all
    bool pinsEverywhere = true; // pinMode: perTaskbar(false), everywhere(true)
    bool pinsOnAll = true;      // unassignedPins: primary(false), all(true)
    std::vector<std::wstring> alwaysAll;
    bool showAppsOnAllTaskbars = true;
    bool foregroundFix = true;
    bool focusThisMonitor = true; // focusScope: thisMonitor(true), anyMonitor(false)
    bool launchOnClickedMonitor = true;
    bool launchFromStartSearchOnActiveMonitor = true;
    bool slideAnimation = true;

    // Flyouts (Start, Search, Action Center, Tray Flyouts, Overflow)
    bool enablePerMonitorFlyouts = true;
    int startMenuLocation = 0; // 0 = cursor, 1 = primary

    // Alt+Tab per monitor
    bool enablePerMonitorAltTab = true;
    int altTabLocation = 0;    // 0 = cursor, 1 = primary
    int altTabWindows = 0;     // 0 = cursorMonitor, 1 = allMonitors, 2 = cursorMonitorExceptPrimary
    int winAltTabLocation = 1; // 0 = cursor, 1 = primary
    int winAltTabWindows = 1;  // 0 = cursorMonitor, 1 = allMonitors, 2 = cursorMonitorExceptPrimary

    // Win+D per monitor
    bool enablePerMonitorWinD = true;
    bool winDIgnoreTopmostNoTitleBar = true;
    int winDMinWindowSize = 100;
};

inline Settings g_settings{};
inline SRWLOCK g_settingsLock = SRWLOCK_INIT;

inline Settings GetSettingsCopy() {
    AcquireSRWLockShared(&g_settingsLock);
    Settings copy = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return copy;
}

inline int ParseLocationStr(PCWSTR s, int def) {
    if (!s || !*s) return def;
    if (wcscmp(s, L"cursor") == 0) return 0;
    if (wcscmp(s, L"primary") == 0) return 1;
    return def;
}

inline int ParseWindowsScopeStr(PCWSTR s, int def) {
    if (!s || !*s) return def;
    if (wcscmp(s, L"cursorMonitor") == 0) return 0;
    if (wcscmp(s, L"allMonitors") == 0) return 1;
    if (wcscmp(s, L"cursorMonitorExceptPrimary") == 0) return 2;
    return def;
}

inline void LoadUnifiedSettings() {
    Settings next{};
    next.enableSecondaryTaskbarClone = Wh_GetIntSetting(L"enableSecondaryTaskbarClone") != 0;
    next.cloneSearchBar = false;
    next.cloneSystemTray = Wh_GetIntSetting(L"cloneSystemTray") != 0;
    next.showActionCenterOnSecondary = Wh_GetIntSetting(L"showActionCenterOnSecondary") != 0;
    next.maxSearchBarWidthPercent = 22;

    next.enableIndependentTaskbar = Wh_GetIntSetting(L"enableIndependentTaskbar") != 0;
    if (PCWSTR s = Wh_GetStringSetting(L"windowMode")) {
        if (wcscmp(s, L"primaryAll") == 0) next.windowMode = 1;
        else if (wcscmp(s, L"all") == 0) next.windowMode = 2;
        else next.windowMode = 0;
        Wh_FreeStringSetting(s);
    }
    next.pinsEverywhere = true;
    if (PCWSTR s = Wh_GetStringSetting(L"pinMode")) {
        if (wcscmp(s, L"perTaskbar") == 0) next.pinsEverywhere = false;
        Wh_FreeStringSetting(s);
    }
    next.pinsOnAll = true;
    if (PCWSTR s = Wh_GetStringSetting(L"unassignedPins")) {
        if (wcscmp(s, L"primary") == 0) next.pinsOnAll = false;
        Wh_FreeStringSetting(s);
    }
    for (int i = 0; i < 100; ++i) {
        PCWSTR raw = Wh_GetStringSetting(L"alwaysOnAllTaskbars[%d]", i);
        if (!raw) break;
        std::wstring entry = ToLower(raw);
        Wh_FreeStringSetting(raw);
        if (!entry.empty()) {
            if (entry.find(L'.') == std::wstring::npos &&
                entry.find(L'\\') == std::wstring::npos) {
                entry += L".exe";
            }
            next.alwaysAll.push_back(std::move(entry));
        }
    }
    next.showAppsOnAllTaskbars = Wh_GetIntSetting(L"showAppsOnAllTaskbars") != 0;
    next.foregroundFix = Wh_GetIntSetting(L"foregroundFix") != 0;
    if (PCWSTR s = Wh_GetStringSetting(L"focusScope")) {
        next.focusThisMonitor = (wcscmp(s, L"anyMonitor") != 0);
        Wh_FreeStringSetting(s);
    }
    next.launchOnClickedMonitor = Wh_GetIntSetting(L"launchOnClickedMonitor") != 0;
    next.launchFromStartSearchOnActiveMonitor = Wh_GetIntSetting(L"launchFromStartSearchOnActiveMonitor") != 0;
    next.slideAnimation = Wh_GetIntSetting(L"slideAnimation") != 0;

    next.enablePerMonitorFlyouts = Wh_GetIntSetting(L"enablePerMonitorFlyouts") != 0;
    if (PCWSTR s = Wh_GetStringSetting(L"startMenuLocation")) {
        next.startMenuLocation = ParseLocationStr(s, 0);
        Wh_FreeStringSetting(s);
    }

    next.enablePerMonitorAltTab = Wh_GetIntSetting(L"enablePerMonitorAltTab") != 0;
    if (PCWSTR s = Wh_GetStringSetting(L"altTabLocation")) {
        next.altTabLocation = ParseLocationStr(s, 0);
        Wh_FreeStringSetting(s);
    }
    if (PCWSTR s = Wh_GetStringSetting(L"altTabWindows")) {
        next.altTabWindows = ParseWindowsScopeStr(s, 0);
        Wh_FreeStringSetting(s);
    }
    if (PCWSTR s = Wh_GetStringSetting(L"winAltTabLocation")) {
        next.winAltTabLocation = ParseLocationStr(s, 1);
        Wh_FreeStringSetting(s);
    }
    if (PCWSTR s = Wh_GetStringSetting(L"winAltTabWindows")) {
        next.winAltTabWindows = ParseWindowsScopeStr(s, 1);
        Wh_FreeStringSetting(s);
    }

    next.enablePerMonitorWinD = Wh_GetIntSetting(L"enablePerMonitorWinD") != 0;
    next.winDIgnoreTopmostNoTitleBar = Wh_GetIntSetting(L"winDIgnoreTopmostNoTitleBar") != 0;
    int minSz = Wh_GetIntSetting(L"winDMinWindowSize");
    next.winDMinWindowSize = std::max(0, minSz);

    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = std::move(next);
    ReleaseSRWLockExclusive(&g_settingsLock);
}

// ============================================================================
// Cross-Process Shared Flyout State (.shared PE Section)
// ============================================================================
namespace shared {

enum FlyoutKind : uint32_t {
    FK_None = 0,
    FK_Start = 1,
    FK_Search = 2,
    FK_ActionCenter = 3,
    FK_TrayFlyout = 4,
    FK_Overflow = 5,
};

struct SharedFlyoutState {
    volatile uintptr_t flyoutTargetMonitor;
    volatile LONG anchorLeft;
    volatile LONG anchorTop;
    volatile LONG anchorRight;
    volatile LONG anchorBottom;
    volatile ULONGLONG flyoutTimestamp;
    volatile uint32_t flyoutKind;
    volatile uintptr_t launchTargetMonitor;
    volatile ULONGLONG launchTargetTick;
};

#define EDM_SHARED_SECTION __attribute__((section(".shared")))
asm(".section .shared,\"dws\"\n");

inline SharedFlyoutState g_sharedState EDM_SHARED_SECTION = {0, 0, 0, 0, 0, 0, 0, 0, 0};

inline HMONITOR GetCursorMonitor() {
    POINT pt{};
    GetCursorPos(&pt);
    return MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
}

inline HMONITOR GetPrimaryMonitor() {
    HMONITOR best = nullptr;
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hMon, HDC, LPRECT, LPARAM lp) -> BOOL {
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(hMon, &mi) && (mi.dwFlags & MONITORINFOF_PRIMARY)) {
                *reinterpret_cast<HMONITOR*>(lp) = hMon;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&best));
    if (!best) {
        best = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    }
    return best;
}

inline void SetSharedFlyoutTarget(HMONITOR mon, const RECT* anchor, uint32_t kind) {
    g_sharedState.flyoutTargetMonitor = reinterpret_cast<uintptr_t>(mon);
    if (anchor) {
        g_sharedState.anchorLeft = anchor->left;
        g_sharedState.anchorTop = anchor->top;
        g_sharedState.anchorRight = anchor->right;
        g_sharedState.anchorBottom = anchor->bottom;
    } else {
        g_sharedState.anchorLeft = 0;
        g_sharedState.anchorTop = 0;
        g_sharedState.anchorRight = 0;
        g_sharedState.anchorBottom = 0;
    }
    g_sharedState.flyoutKind = kind;
    MemoryBarrier();
    g_sharedState.flyoutTimestamp = GetTickCount64();
}

inline void ClearSharedFlyoutTarget() {
    g_sharedState.flyoutTargetMonitor = 0;
    g_sharedState.flyoutKind = FK_None;
    MemoryBarrier();
    g_sharedState.flyoutTimestamp = 0;
}

inline void SetSharedLaunchMonitor(HMONITOR mon) {
    g_sharedState.launchTargetMonitor = reinterpret_cast<uintptr_t>(mon);
    MemoryBarrier();
    g_sharedState.launchTargetTick = GetTickCount64();
}

inline HMONITOR GetSharedLaunchMonitor(ULONGLONG maxAgeMs = 10000) {
    const ULONGLONG ts = g_sharedState.launchTargetTick;
    const ULONGLONG now = GetTickCount64();
    const uintptr_t rawMon = g_sharedState.launchTargetMonitor;
    if (rawMon != 0 && now >= ts && (now - ts) <= maxAgeMs) {
        HMONITOR mon = reinterpret_cast<HMONITOR>(rawMon);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, &mi)) {
            return mon;
        }
    }
    return nullptr;
}

inline HMONITOR ResolveFlyoutTargetMonitor(
    ULONGLONG maxAgeMs = 2500,
    RECT* outAnchor = nullptr,
    uint32_t* outKind = nullptr,
    uint32_t expectedKindMask = 0,
    bool consume = false) {
    ULONGLONG ts = g_sharedState.flyoutTimestamp;
    ULONGLONG now = GetTickCount64();
    uintptr_t rawMon = g_sharedState.flyoutTargetMonitor;
    uint32_t kind = g_sharedState.flyoutKind;
    if (rawMon != 0 && now >= ts && (now - ts) <= maxAgeMs) {
        if (expectedKindMask != 0 && kind != FK_None && ((expectedKindMask & (1u << kind)) == 0)) {
            if (outAnchor) SetRectEmpty(outAnchor);
            if (outKind) *outKind = FK_None;
            return GetCursorMonitor();
        }
        HMONITOR mon = reinterpret_cast<HMONITOR>(rawMon);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, &mi)) {
            if (outAnchor) {
                outAnchor->left = g_sharedState.anchorLeft;
                outAnchor->top = g_sharedState.anchorTop;
                outAnchor->right = g_sharedState.anchorRight;
                outAnchor->bottom = g_sharedState.anchorBottom;
            }
            if (outKind) {
                *outKind = kind;
            }
            if (consume) {
                ClearSharedFlyoutTarget();
            }
            return mon;
        }
    }
    if (outAnchor) SetRectEmpty(outAnchor);
    if (outKind) *outKind = FK_None;
    return GetCursorMonitor();
}

inline HMONITOR GetWindowMonitorSafe(HWND h) {
    if (!h) return nullptr;
    if (!IsIconic(h)) {
        HMONITOR m = MonitorFromWindow(h, MONITOR_DEFAULTTONULL);
        if (m) return m;
    }
    RECT r{};
    if (IsIconic(h) || (GetWindowRect(h, &r) && (r.left <= -30000 || r.top <= -30000))) {
        WINDOWPLACEMENT wp{};
        wp.length = sizeof(wp);
        if (GetWindowPlacement(h, &wp)) {
            RECT rcNorm = wp.rcNormalPosition;
            if (!(GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)) {
                if (HMONITOR prim = GetPrimaryMonitor()) {
                    MONITORINFO pmi{};
                    pmi.cbSize = sizeof(pmi);
                    if (GetMonitorInfoW(prim, &pmi)) {
                        OffsetRect(&rcNorm, pmi.rcWork.left, pmi.rcWork.top);
                    }
                }
            }
            if (!IsRectEmpty(&rcNorm) && rcNorm.left > -30000 && rcNorm.top > -30000) {
                if (HMONITOR nm = MonitorFromRect(&rcNorm, MONITOR_DEFAULTTONEAREST)) {
                    return nm;
                }
            }
        }
    }
    return MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);
}

// {C2F03A33-21F5-47FA-B4BB-156362A2F239}
inline constexpr CLSID kClsidImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
// {47094E3A-0CF2-430F-806F-CF9E4F0F12DD}
inline constexpr GUID kSidIImmersiveMonitorService = {
    0x47094E3A, 0x0CF2, 0x430F, {0x80, 0x6F, 0xCF, 0x9E, 0x4F, 0x0F, 0x12, 0xDD}};
// {4D4C1E64-E410-4FAA-BAFA-59CA069BFEC2}
inline constexpr IID kIidIImmersiveMonitorManager = {
    0x4D4C1E64, 0xE410, 0x4FAA, {0xBA, 0xFA, 0x59, 0xCA, 0x06, 0x9B, 0xFE, 0xC2}};

struct IImmersiveMonitorManager : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetConnectedCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAt(UINT index, IUnknown** monitor) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetFromHandle(HMONITOR monitorHandle, IUnknown** monitor) = 0;
};

inline winrt::com_ptr<IUnknown> GetImmersiveMonitorFromHandle(HMONITOR monitorHandle) {
    if (!monitorHandle) return nullptr;
    winrt::com_ptr<IServiceProvider> serviceProvider;
    HRESULT hr = CoCreateInstance(
        kClsidImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
        IID_PPV_ARGS(serviceProvider.put()));
    if (FAILED(hr)) return nullptr;

    winrt::com_ptr<IImmersiveMonitorManager> monitorManager;
    hr = serviceProvider->QueryService(
        kSidIImmersiveMonitorService, kIidIImmersiveMonitorManager,
        monitorManager.put_void());
    if (FAILED(hr)) return nullptr;

    winrt::com_ptr<IUnknown> monitor;
    hr = monitorManager->GetFromHandle(monitorHandle, monitor.put());
    if (FAILED(hr)) return nullptr;
    return monitor;
}

inline void GetMonitorEffectiveDpi(HMONITOR mon, UINT* dpiX, UINT* dpiY) {
    UINT dx = 96, dy = 96;
    if (mon) {
        if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy)) || dx == 0 || dy == 0) {
            dx = dy = 96;
        }
    }
    if (dpiX) *dpiX = dx;
    if (dpiY) *dpiY = dy;
}

}  // namespace shared

// ============================================================================
// Centralized Late-Module Callback Registry (Single LoadLibraryExW Hook)
// ============================================================================
using LateModuleCallback = void (*)(HMODULE mod, PCWSTR libFileName);

inline std::vector<LateModuleCallback>& GetLateModuleCallbacks() {
    static std::vector<LateModuleCallback> cbs;
    return cbs;
}

inline void RegisterLateModuleCallback(LateModuleCallback cb) {
    if (cb) {
        GetLateModuleCallbacks().push_back(cb);
    }
}

// ============================================================================
// Forward Cross-Module Bridges (Defined by their Respective Modules)
// ============================================================================
namespace win_d {
inline bool (*g_toggleDesktopOnMonitorFn)(HMONITOR targetMon) = nullptr;
inline bool ToggleDesktopOnMonitor(HMONITOR targetMon) {
    return g_toggleDesktopOnMonitorFn ? g_toggleDesktopOnMonitorFn(targetMon) : false;
}
}  // namespace win_d

namespace isolation {
inline void (*g_registerPendingLaunchFn)(const std::wstring& appKey, HMONITOR targetMon, ULONGLONG ttlMs) = nullptr;
inline void (*g_armShellLaunchMonitorFn)(HMONITOR targetMon, ULONGLONG ttlMs) = nullptr;
inline void (*g_onTaskbarWindowCreatedFn)(HWND hwnd, const std::wstring& appKey) = nullptr;
inline HMONITOR (*g_consumeLaunchMonitorForWindowFn)(HWND hwnd, const std::wstring& appKey) = nullptr;

inline void RegisterPendingLaunch(const std::wstring& appKey, HMONITOR targetMon, ULONGLONG ttlMs = 12000) {
    if (g_registerPendingLaunchFn) g_registerPendingLaunchFn(appKey, targetMon, ttlMs);
}
inline void ArmShellLaunchMonitor(HMONITOR targetMon, ULONGLONG ttlMs = 6000) {
    if (g_armShellLaunchMonitorFn) g_armShellLaunchMonitorFn(targetMon, ttlMs);
}
inline void OnTaskbarWindowCreated(HWND hwnd, const std::wstring& appKey) {
    if (g_onTaskbarWindowCreatedFn) g_onTaskbarWindowCreatedFn(hwnd, appKey);
}
inline HMONITOR ConsumeLaunchMonitorForWindow(HWND hwnd, const std::wstring& appKey) {
    return g_consumeLaunchMonitorForWindowFn ? g_consumeLaunchMonitorForWindowFn(hwnd, appKey) : nullptr;
}
}  // namespace isolation

namespace flyouts {
inline void (*g_noteExplorerFlyoutTargetFn)(HMONITOR mon, const RECT* anchor, uint32_t kind) = nullptr;
inline void NoteExplorerFlyoutTarget(HMONITOR mon, const RECT* anchor, uint32_t kind) {
    if (g_noteExplorerFlyoutTargetFn) g_noteExplorerFlyoutTargetFn(mon, anchor, kind);
}
}  // namespace flyouts

namespace clone {
inline bool (*g_getMirrorRectForMonitorFn)(HMONITOR mon, bool isSearch, RECT* outRect) = nullptr;
inline bool (*g_isOwnMirrorWindowFn)(HWND hwnd) = nullptr;
inline bool (*g_isCloneActiveFn)() = nullptr;
inline void (*g_notifyDisplayOrSettingsChangedFn)() = nullptr;

inline bool GetMirrorRectForMonitor(HMONITOR mon, bool isSearch, RECT* outRect) {
    return g_getMirrorRectForMonitorFn ? g_getMirrorRectForMonitorFn(mon, isSearch, outRect) : false;
}
inline bool IsOwnMirrorWindow(HWND hwnd) {
    return g_isOwnMirrorWindowFn ? g_isOwnMirrorWindowFn(hwnd) : false;
}
inline bool IsCloneActive() {
    return g_isCloneActiveFn ? g_isCloneActiveFn() : false;
}
inline void NotifyDisplayOrSettingsChanged() {
    if (g_notifyDisplayOrSettingsChangedFn) g_notifyDisplayOrSettingsChangedFn();
}
}  // namespace clone

#endif  // !EDM_UNIT_TEST

}  // namespace edm
// <<< END src/common/edm_common.hpp <<<
// >>> BEGIN src/modules/win_d_per_monitor.hpp <<<

// >>> BEGIN src/common/edm_common.hpp <<<
// <<< END src/common/edm_common.hpp <<<

namespace edm::win_d {

// ============================================================================
// Module 5: Per-Monitor Win+D / Show Desktop (Explorer.exe only)
// ============================================================================

struct IgnoreRule {
    std::wstring title;
    std::wstring className;
};

struct WndState {
    HWND hwnd = nullptr;
    std::wstring cls;
    HWND ownerWnd = nullptr;
    std::wstring title;
    bool wasTopmost = false;
    bool confirmedMinimized = false;
};

inline SRWLOCK g_stateLock = SRWLOCK_INIT;
inline SRWLOCK g_rulesLock = SRWLOCK_INIT;
inline SRWLOCK g_debounceLock = SRWLOCK_INIT;

inline std::vector<IgnoreRule> g_ignoreRules;
inline std::map<HMONITOR, std::list<WndState>> g_mapWnd;
inline std::map<HMONITOR, std::set<HWND>> g_failedMinimizeByMon;

inline void LoadIgnoreRules() {
    std::vector<IgnoreRule> rules;
    for (int i = 0; i < 100; ++i) {
        PCWSTR rawTitle = Wh_GetStringSetting(L"ignoreRules[%d].title", i);
        PCWSTR rawClass = Wh_GetStringSetting(L"ignoreRules[%d].className", i);

        std::wstring title = rawTitle ? rawTitle : L"";
        std::wstring cls = rawClass ? rawClass : L"";

        if (rawTitle) Wh_FreeStringSetting(rawTitle);
        if (rawClass) Wh_FreeStringSetting(rawClass);

        if (title.empty() && cls.empty()) {
            break;
        }
        rules.push_back(IgnoreRule{std::move(title), std::move(cls)});
    }

    AcquireSRWLockExclusive(&g_rulesLock);
    g_ignoreRules = std::move(rules);
    ReleaseSRWLockExclusive(&g_rulesLock);
}

inline DWORD GetCurrentProcessIntegrityRid() {
    static const DWORD s_rid = []() -> DWORD {
        HANDLE hToken = nullptr;
        if (!::OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
            return SECURITY_MANDATORY_MEDIUM_RID;
        }
        DWORD needed = 0;
        ::GetTokenInformation(hToken, TokenIntegrityLevel, nullptr, 0, &needed);
        DWORD rid = SECURITY_MANDATORY_MEDIUM_RID;
        if (needed > 0) {
            std::vector<BYTE> buf(needed);
            if (::GetTokenInformation(hToken, TokenIntegrityLevel, buf.data(), needed, &needed)) {
                auto* til = reinterpret_cast<TOKEN_MANDATORY_LABEL*>(buf.data());
                if (til->Label.Sid) {
                    const PUCHAR subCount = ::GetSidSubAuthorityCount(til->Label.Sid);
                    if (subCount && *subCount > 0) {
                        rid = *::GetSidSubAuthority(til->Label.Sid, static_cast<DWORD>(*subCount - 1));
                    }
                }
            }
        }
        ::CloseHandle(hToken);
        return rid;
    }();
    return s_rid;
}

inline bool IsUipiBlocked(HWND hwnd) {
    DWORD pid = 0;
    ::GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0) {
        return true;
    }
    if (pid == ::GetCurrentProcessId()) {
        return false;
    }

    HANDLE hProc = ::OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) {
        const DWORD err = ::GetLastError();
        return err == ERROR_ACCESS_DENIED;
    }

    bool blocked = false;
    HANDLE hToken = nullptr;
    if (!::OpenProcessToken(hProc, TOKEN_QUERY, &hToken)) {
        if (::GetLastError() == ERROR_ACCESS_DENIED) {
            blocked = true;
        }
    } else {
        DWORD needed = 0;
        ::GetTokenInformation(hToken, TokenIntegrityLevel, nullptr, 0, &needed);
        if (needed > 0) {
            std::vector<BYTE> buf(needed);
            if (::GetTokenInformation(hToken, TokenIntegrityLevel, buf.data(), needed, &needed)) {
                auto* til = reinterpret_cast<TOKEN_MANDATORY_LABEL*>(buf.data());
                if (til->Label.Sid) {
                    const PUCHAR subCount = ::GetSidSubAuthorityCount(til->Label.Sid);
                    if (subCount && *subCount > 0) {
                        const DWORD targetRid =
                            *::GetSidSubAuthority(til->Label.Sid, static_cast<DWORD>(*subCount - 1));
                        if (targetRid > GetCurrentProcessIntegrityRid()) {
                            blocked = true;
                        }
                    }
                }
            }
        }
        ::CloseHandle(hToken);
    }

    ::CloseHandle(hProc);
    return blocked;
}

inline void ActivateWnd(HWND hWnd) {
    if (!hWnd || !::IsWindow(hWnd)) {
        return;
    }

    HWND hForeWnd = ::GetForegroundWindow();
    const DWORD dwCurId = ::GetCurrentThreadId();
    const DWORD dwForeId = hForeWnd ? ::GetWindowThreadProcessId(hForeWnd, nullptr) : 0;

    bool attached = false;
    if (hForeWnd && dwForeId != 0 && dwCurId != dwForeId) {
        attached = (::AttachThreadInput(dwCurId, dwForeId, TRUE) != FALSE);
    }

    ::SetForegroundWindow(hWnd);

    if (attached) {
        ::AttachThreadInput(dwCurId, dwForeId, FALSE);
    }
}

inline HWND GetDesktopWnd() {
    HWND hProgman = ::FindWindowW(L"Progman", L"Program Manager");
    if (hProgman && ::FindWindowExW(hProgman, nullptr, L"SHELLDLL_DefView", nullptr) != nullptr) {
        return hProgman;
    }

    HWND hWorker = nullptr;
    while ((hWorker = ::FindWindowExW(nullptr, hWorker, L"WorkerW", nullptr)) != nullptr) {
        if (::FindWindowExW(hWorker, nullptr, L"SHELLDLL_DefView", nullptr) != nullptr) {
            return hWorker;
        }
    }

    return hProgman;
}

inline bool IsCloakedWindow(HWND hwnd) {
    DWORD cloakedVal = 0;
    const HRESULT hr = ::DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloakedVal, sizeof(cloakedVal));
    return SUCCEEDED(hr) && cloakedVal != 0;
}

inline std::wstring GetWindowClassNameW(HWND hwnd) {
    wchar_t className[256]{};
    const int len = ::GetClassNameW(hwnd, className, ARRAYSIZE(className));
    return len > 0 ? std::wstring(className, len) : std::wstring();
}

inline std::wstring GetWindowTitleW(HWND hwnd) {
    wchar_t title[256]{};
    const int len = ::GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    return len > 0 ? std::wstring(title, len) : std::wstring();
}

inline bool ControlWindow(HWND hwnd, bool restore) {
    if (!::IsWindow(hwnd)) {
        return false;
    }
    if (::IsWindowEnabled(hwnd)) {
        if (!restore) {
            DWORD_PTR res = 0;
            if (::SendMessageTimeoutW(
                    hwnd, WM_SYSCOMMAND, SC_MINIMIZE, 0,
                    SMTO_ABORTIFHUNG | SMTO_NORMAL, 40, &res)) {
                return true;
            }
            const DWORD err = ::GetLastError();
            if (err == ERROR_ACCESS_DENIED) {
                Wh_Log(L"[win_d] SendMessageTimeoutW(SC_MINIMIZE) access denied for 0x%p",
                       reinterpret_cast<void*>(hwnd));
                return false;
            }
            // Timed out (or hung): fall back to async ShowWindowAsync.
            return ::ShowWindowAsync(hwnd, SW_MINIMIZE) != FALSE;
        }
        if (::PostMessageW(hwnd, WM_SYSCOMMAND, SC_RESTORE, 0)) {
            return true;
        }
        Wh_Log(L"[win_d] PostMessageW(SC_RESTORE) failed for 0x%p (err=%lu)",
               reinterpret_cast<void*>(hwnd), ::GetLastError());
        return false;
    }

    if (::ShowWindowAsync(hwnd, restore ? SW_RESTORE : SW_MINIMIZE)) {
        return true;
    }

    Wh_Log(L"[win_d] ShowWindowAsync failed for 0x%p, falling back to PostMessageW",
           reinterpret_cast<void*>(hwnd));
    return ::PostMessageW(hwnd, WM_SYSCOMMAND, restore ? SC_RESTORE : SC_MINIMIZE, 0) != FALSE;
}

inline bool IgnoreTopmostNoTitleBarWindow(HWND hwnd, const Settings& s) {
    if (!s.winDIgnoreTopmostNoTitleBar) {
        return false;
    }
    const LONG_PTR exStyle = ::GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_TOPMOST) == 0) {
        return false;
    }
    const LONG_PTR style = ::GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_CAPTION) != 0) {
        return false;
    }
    if ((exStyle & WS_EX_TOOLWINDOW) == 0) {
        return false;
    }
    return true;
}

inline bool IgnoreByCustomRule(const std::wstring& title, const std::wstring& className) {
    AcquireSRWLockShared(&g_rulesLock);
    bool matched = false;
    for (const auto& rule : g_ignoreRules) {
        const bool titleMatch = rule.title.empty() || title == rule.title;
        const bool classMatch = rule.className.empty() || className == rule.className;
        if (titleMatch && classMatch) {
            matched = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_rulesLock);
    return matched;
}

inline bool IsIgnoredShellOrMirrorClass(const std::wstring& wndClass) {
    static const std::set<std::wstring> kIgnoredClasses = {
        L"Shell_SecondaryTrayWnd",
        L"Shell_TrayWnd",
        L"Progman",
        L"WorkerW",
        L"SysShadow",
        L"TaskListThumbnailWnd",
        L"Windows.UI.Core.CoreWindow",
        L"NotifyIconOverflowWindow",
        L"EDM_TrayMirrorWnd",
        L"EDM_SearchMirrorWnd",
        L"TaskbarIndependentPerMonitorDragImage",
        L"EDM_DragImageWnd",
    };
    return kIgnoredClasses.find(wndClass) != kIgnoredClasses.end();
}

inline std::vector<WndState> EnumMonitorWindows(HWND hDesktop,
                                                HMONITOR targetMon,
                                                const Settings& s,
                                                const std::set<HWND>& failedSet) {
    std::vector<WndState> vec;
    HWND hWndCcc = hDesktop;
    const int64_t minSizeSq = static_cast<int64_t>(s.winDMinWindowSize) * s.winDMinWindowSize;
    const DWORD selfTid = ::GetCurrentThreadId();

    int zOrderGuard = 0;
    while (hWndCcc && ++zOrderGuard < 8192) {
        hWndCcc = ::GetNextWindow(hWndCcc, GW_HWNDPREV);
        if (!hWndCcc) {
            break;
        }

        if (!::IsWindowVisible(hWndCcc) || ::IsIconic(hWndCcc) || IsCloakedWindow(hWndCcc)) {
            continue;
        }

        if (failedSet.find(hWndCcc) != failedSet.end()) {
            continue;
        }

        if (edm::clone::IsOwnMirrorWindow(hWndCcc)) {
            continue;
        }

        if (IgnoreTopmostNoTitleBarWindow(hWndCcc, s)) {
            continue;
        }

        const std::wstring wndClass = GetWindowClassNameW(hWndCcc);
        if (IsIgnoredShellOrMirrorClass(wndClass)) {
            continue;
        }

        const std::wstring windowTitle = GetWindowTitleW(hWndCcc);
        if (IgnoreByCustomRule(windowTitle, wndClass)) {
            Wh_Log(L"[win_d] Skipping window by custom rule: title='%ls' class='%ls'",
                   windowTitle.c_str(), wndClass.c_str());
            continue;
        }

        const HWND ownerWnd = ::GetWindow(hWndCcc, GW_OWNER);
        const LONG_PTR style = ::GetWindowLongPtrW(hWndCcc, GWL_STYLE);
        const LONG_PTR exStyle = ::GetWindowLongPtrW(hWndCcc, GWL_EXSTYLE);
        const bool wasTopmost = (exStyle & WS_EX_TOPMOST) != 0;

        // Guard against non-minimizable windows so they don't permanently block restore.
        // Note: ShowOwnedPopups only operates on windows owned by the calling thread.
        const bool canControlOwned =
            (ownerWnd != nullptr && ::GetWindowThreadProcessId(ownerWnd, nullptr) == selfTid);
        if ((style & WS_MINIMIZEBOX) == 0 && !canControlOwned) {
            continue;
        }

        RECT rct{};
        if (!::GetWindowRect(hWndCcc, &rct)) {
            continue;
        }

        if (::MonitorFromRect(&rct, MONITOR_DEFAULTTONEAREST) != targetMon) {
            continue;
        }

        const int width = rct.right - rct.left;
        const int height = rct.bottom - rct.top;
        if (width < s.winDMinWindowSize || height < s.winDMinWindowSize ||
            static_cast<int64_t>(width) * height < minSizeSq) {
            continue;
        }

        if (IsUipiBlocked(hWndCcc)) {
            Wh_Log(L"[win_d] Skipping UIPI/elevated window 0x%p class='%ls'",
                   reinterpret_cast<void*>(hWndCcc), wndClass.c_str());
            continue;
        }

        vec.push_back(WndState{
            hWndCcc,
            wndClass,
            canControlOwned ? ownerWnd : nullptr,
            windowTitle,
            wasTopmost,
        });
    }

    return vec;
}

inline bool ToggleDesktopOnMonitorImpl(HMONITOR targetMon) {
    if (!targetMon) {
        targetMon = edm::shared::GetCursorMonitor();
    }
    if (!targetMon) {
        return false;
    }

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!::GetMonitorInfoW(targetMon, &mi)) {
        return false;
    }

    HWND hDesktop = GetDesktopWnd();
    if (!hDesktop) {
        Wh_Log(L"[win_d] Failed to locate desktop window");
        return false;
    }

    const Settings s = edm::GetSettingsCopy();

    std::set<HWND> failedSnapshot;
    {
        AcquireSRWLockExclusive(&g_stateLock);
        auto& failedSet = g_failedMinimizeByMon[targetMon];
        for (auto it = failedSet.begin(); it != failedSet.end();) {
            if (!::IsWindow(*it) || ::IsIconic(*it) || !::IsWindowVisible(*it)) {
                it = failedSet.erase(it);
            } else {
                ++it;
            }
        }
        failedSnapshot = failedSet;
        ReleaseSRWLockExclusive(&g_stateLock);
    }

    auto vecCur = EnumMonitorWindows(hDesktop, targetMon, s, failedSnapshot);

    // Filter out any window that we ALREADY attempted to minimize in the previous pass
    // and that refused to become iconic (e.g., intercepted WM_SYSCOMMAND) so it cannot
    // permanently trap the restore toggle.
    {
        AcquireSRWLockExclusive(&g_stateLock);
        auto& listWnd = g_mapWnd[targetMon];
        auto& failedSet = g_failedMinimizeByMon[targetMon];
        if (!vecCur.empty() && !listWnd.empty()) {
            std::vector<WndState> filteredCur;
            filteredCur.reserve(vecCur.size());
            for (auto& cand : vecCur) {
                bool wasStubbornLastPass = false;
                for (auto it = listWnd.begin(); it != listWnd.end(); ++it) {
                    if (it->hwnd == cand.hwnd) {
                        if (!it->confirmedMinimized) {
                            wasStubbornLastPass = true;
                            listWnd.erase(it);
                        }
                        break;
                    }
                }
                if (wasStubbornLastPass) {
                    failedSet.insert(cand.hwnd);
                    Wh_Log(L"[win_d] Window 0x%p ('%ls') ignored minimize; excluding from pass",
                           reinterpret_cast<void*>(cand.hwnd), cand.cls.c_str());
                } else {
                    filteredCur.push_back(std::move(cand));
                }
            }
            vecCur = std::move(filteredCur);
        }
        ReleaseSRWLockExclusive(&g_stateLock);
    }

    ::AllowSetForegroundWindow(ASFW_ANY);

    if (!vecCur.empty()) {
        Wh_Log(L"[win_d] Minimizing %zu window(s) on monitor %p",
               vecCur.size(), reinterpret_cast<void*>(targetMon));

        std::list<WndState> newlyMinimized;
        std::vector<HWND> failedThisPass;

        for (auto& rc : vecCur) {
            if (!::IsWindowVisible(rc.hwnd) || ::IsIconic(rc.hwnd)) {
                continue;
            }

            bool ok = false;
            if (rc.ownerWnd) {
                ok = (::ShowOwnedPopups(rc.ownerWnd, FALSE) != FALSE);
            } else {
                ok = ControlWindow(rc.hwnd, false);
            }

            if (ok) {
                rc.confirmedMinimized = (::IsIconic(rc.hwnd) != FALSE || !::IsWindowVisible(rc.hwnd));
                newlyMinimized.push_back(std::move(rc));
            } else {
                failedThisPass.push_back(rc.hwnd);
            }
        }

        if (!failedThisPass.empty()) {
            AcquireSRWLockExclusive(&g_stateLock);
            auto& failedSet = g_failedMinimizeByMon[targetMon];
            for (HWND fh : failedThisPass) {
                failedSet.insert(fh);
            }
            ReleaseSRWLockExclusive(&g_stateLock);
        }

        if (!newlyMinimized.empty()) {
            AcquireSRWLockExclusive(&g_stateLock);
            auto& listWnd = g_mapWnd[targetMon];
            for (auto it = listWnd.begin(); it != listWnd.end();) {
                if (!it->ownerWnd) {
                    it = listWnd.erase(it);
                } else {
                    ++it;
                }
            }
            listWnd.splice(listWnd.end(), newlyMinimized);
            ReleaseSRWLockExclusive(&g_stateLock);

            ActivateWnd(hDesktop);
            return true;
        }
    }

    // Restore path (either vecCur was empty or every window in vecCur failed to minimize)
    std::list<WndState> toRestore;
    {
        AcquireSRWLockExclusive(&g_stateLock);
        auto it = g_mapWnd.find(targetMon);
        if (it != g_mapWnd.end()) {
            toRestore = std::move(it->second);
            it->second.clear();
        }
        g_failedMinimizeByMon.erase(targetMon);
        ReleaseSRWLockExclusive(&g_stateLock);
    }

    if (toRestore.empty()) {
        return true;
    }

    Wh_Log(L"[win_d] Restoring %zu window(s) on monitor %p",
           toRestore.size(), reinterpret_cast<void*>(targetMon));

    HWND hLastWnd = nullptr;
    for (const auto& rc : toRestore) {
        if (!::IsWindow(rc.hwnd)) {
            continue;
        }

        if (rc.ownerWnd) {
            ::ShowOwnedPopups(rc.ownerWnd, TRUE);
        } else {
            ControlWindow(rc.hwnd, true);
            hLastWnd = rc.hwnd;
        }

        ::SetWindowPos(
            rc.hwnd,
            rc.wasTopmost ? HWND_TOPMOST : HWND_TOP,
            0, 0, 0, 0,
            SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    }

    if (hLastWnd) {
        ActivateWnd(hLastWnd);
    }
    return true;
}

// ============================================================================
// CTray::_RaiseDesktop Hook
// ============================================================================

inline void(__cdecl* RaiseDesktop_Original)(void* pThis, int flags) = nullptr;

inline void __cdecl RaiseDesktop_Hook(void* pThis, int flags) {
    if (flags == 2 || flags == 3) {
        const Settings s = edm::GetSettingsCopy();
        if (s.enablePerMonitorWinD) {
            bool shouldRun = false;
            AcquireSRWLockExclusive(&g_debounceLock);
            static ULONGLONG s_lastTick = 0;
            const ULONGLONG now = ::GetTickCount64();
            if (s_lastTick == 0 || (now >= s_lastTick && (now - s_lastTick) > 200)) {
                s_lastTick = now;
                shouldRun = true;
            }
            ReleaseSRWLockExclusive(&g_debounceLock);

            if (shouldRun) {
                Wh_Log(L"[win_d] _RaiseDesktop intercepted (flags=%d, tid=%lu)",
                       flags, ::GetCurrentThreadId());
                edm::win_d::ToggleDesktopOnMonitor(edm::shared::GetCursorMonitor());

                AcquireSRWLockExclusive(&g_debounceLock);
                s_lastTick = ::GetTickCount64();
                ReleaseSRWLockExclusive(&g_debounceLock);
            }
            return;
        }
    }

    if (RaiseDesktop_Original) {
        RaiseDesktop_Original(pThis, flags);
    }
}

// ============================================================================
// Lifecycle
// ============================================================================

inline bool Init() {
    if (edm::g_process != edm::TargetProcess::Explorer) {
        return true;
    }

    edm::win_d::g_toggleDesktopOnMonitorFn = &ToggleDesktopOnMonitorImpl;
    LoadIgnoreRules();

    HMODULE hExplorer = ::GetModuleHandleW(nullptr);
    if (!hExplorer) {
        Wh_Log(L"[win_d] GetModuleHandleW(nullptr) failed: %lu", ::GetLastError());
        return true;
    }

    // explorer.exe
    WindhawkUtils::SYMBOL_HOOK explorerExeHooks[] = {
        {
            {LR"(protected: void __cdecl CTray::_RaiseDesktop(enum RAISEDESKTOPFLAGS))"},
            &RaiseDesktop_Original,
            RaiseDesktop_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(hExplorer, explorerExeHooks, ARRAYSIZE(explorerExeHooks))) {
        Wh_Log(L"[win_d] HookSymbols for CTray::_RaiseDesktop failed; hotkey hook inactive");
    } else {
        Wh_Log(L"[win_d] CTray::_RaiseDesktop hook=%p",
               reinterpret_cast<void*>(RaiseDesktop_Original));
    }

    return true;
}

inline void OnSettingsChanged() {
    if (edm::g_process != edm::TargetProcess::Explorer) {
        return;
    }
    LoadIgnoreRules();
}

inline void Uninit() {
    if (edm::g_process != edm::TargetProcess::Explorer) {
        return;
    }

    edm::win_d::g_toggleDesktopOnMonitorFn = nullptr;

    AcquireSRWLockExclusive(&g_stateLock);
    g_mapWnd.clear();
    g_failedMinimizeByMon.clear();
    ReleaseSRWLockExclusive(&g_stateLock);

    AcquireSRWLockExclusive(&g_rulesLock);
    g_ignoreRules.clear();
    ReleaseSRWLockExclusive(&g_rulesLock);
}

}  // namespace edm::win_d
// <<< END src/modules/win_d_per_monitor.hpp <<<
// >>> BEGIN src/modules/window_desktop_isolation.hpp <<<

// >>> BEGIN src/common/edm_common.hpp <<<
// <<< END src/common/edm_common.hpp <<<

namespace edm::isolation {

// ============================================================================
// Module 6: Window Desktop Isolation & Per-Monitor Launch Placement
// (Explorer.exe only)
// ============================================================================

struct SeenWindowEntry {
    HWND hwnd = nullptr;
    DWORD pid = 0;
    ULONGLONG firstSeenTick = 0;
    HMONITOR claimedMon = nullptr;
    bool handled = false;
    bool consumedByCaller = false;
};

inline constexpr size_t kMaxSeenWindows = 2048;
inline constexpr ULONGLONG kNewlyShownTaskbarWindowGraceMs = 3000;

inline SRWLOCK g_lock = SRWLOCK_INIT;
inline LaunchQueueModel g_queue;
inline std::list<SeenWindowEntry> g_seenLru;
inline std::map<HWND, std::list<SeenWindowEntry>::iterator> g_seenMap;

inline std::atomic<bool> g_stopping{false};
inline std::atomic<HWINEVENTHOOK> g_winEventHook{nullptr};
inline std::atomic<HWINEVENTHOOK> g_uncloakEventHook{nullptr};
inline std::atomic<HWINEVENTHOOK> g_fgEventHook{nullptr};
inline HWND g_msgWnd = nullptr;
inline wchar_t g_msgWndClass[64]{};
inline bool g_msgWndClassRegistered = false;
inline HANDLE g_bootstrapThread = nullptr;
inline std::atomic<UINT> g_trayRunMsg{0};

inline constexpr DWORD kEventObjectUncloaked = 0x8018;

inline HMONITOR g_lastLauncherMon = nullptr;
inline ULONGLONG g_lastLauncherTick = 0;
inline bool g_lastFgWasShellLauncher = false;

inline HMODULE GetOwnModuleHandle() {
    HMODULE mod = nullptr;
    ::GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<PCWSTR>(&GetOwnModuleHandle),
        &mod);
    return mod;
}

inline bool IsShellOrMirrorWindow(HWND hwnd) {
    if (edm::clone::IsOwnMirrorWindow(hwnd)) {
        return true;
    }
    wchar_t cls[256]{};
    const int len = ::GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    if (len <= 0) {
        return true;
    }
    if (wcsncmp(cls, L"EDM_", 4) == 0) {
        return true;
    }
    return wcscmp(cls, L"Shell_TrayWnd") == 0 ||
           wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
           wcscmp(cls, L"Progman") == 0 ||
           wcscmp(cls, L"WorkerW") == 0 ||
           wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
           wcscmp(cls, L"NotifyIconOverflowWindow") == 0 ||
           wcscmp(cls, L"TaskListThumbnailWnd") == 0 ||
           wcscmp(cls, L"SysShadow") == 0 ||
           wcscmp(cls, L"TaskbarIndependentPerMonitorDragImage") == 0;
}

inline bool IsEligibleAppWindow(HWND hwnd) {
    if (!hwnd || !::IsWindow(hwnd)) {
        return false;
    }
    if (::GetAncestor(hwnd, GA_ROOT) != hwnd) {
        return false;
    }
    if (::GetWindow(hwnd, GW_OWNER) != nullptr) {
        return false;
    }
    if (!::IsWindowVisible(hwnd)) {
        return false;
    }

    const LONG_PTR exStyle = ::GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0) {
        return false;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(::DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
        cloaked != 0) {
        return false;
    }

    RECT rc{};
    if (!::GetWindowRect(hwnd, &rc)) {
        return false;
    }
    if ((rc.right - rc.left) < 80 || (rc.bottom - rc.top) < 60) {
        return false;
    }

    if (IsShellOrMirrorWindow(hwnd)) {
        return false;
    }

    return true;
}

inline void PruneSeenLocked() {
    if (g_seenMap.size() < kMaxSeenWindows) {
        return;
    }

    // First evict dead HWNDs from the tail of the LRU.
    for (auto it = g_seenMap.begin(); it != g_seenMap.end() && g_seenMap.size() >= kMaxSeenWindows;) {
        if (!::IsWindow(it->first)) {
            g_seenLru.erase(it->second);
            it = g_seenMap.erase(it);
        } else {
            ++it;
        }
    }

    while (g_seenMap.size() >= kMaxSeenWindows && !g_seenLru.empty()) {
        const HWND oldest = g_seenLru.back().hwnd;
        g_seenLru.pop_back();
        g_seenMap.erase(oldest);
    }
}

inline void CollectWindowAppKeys(HWND hwnd, std::vector<std::wstring>& outKeys) {
    auto addKey = [&outKeys](std::wstring key) {
        key = edm::ToLower(std::move(key));
        if (key.empty()) {
            return;
        }
        for (const auto& existing : outKeys) {
            if (existing == key) {
                return;
            }
        }
        outKeys.push_back(std::move(key));
    };

    // 1. Window's explicit System.AppUserModel.ID property.
    static constexpr PROPERTYKEY kAumidKey = {
        {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
        5,
    };
    winrt::com_ptr<IPropertyStore> ps;
    if (SUCCEEDED(::SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(ps.put()))) && ps) {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        if (SUCCEEDED(ps->GetValue(kAumidKey, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) {
            addKey(pv.pwszVal);
        }
        PropVariantClear(&pv);
    }

    // 2. Process AUMID and full image path (also checking child CoreWindow for UWP ApplicationFrameWindow).
    DWORD pid = 0;
    wchar_t cls[64]{};
    if (::GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0 &&
        wcscmp(cls, L"ApplicationFrameWindow") == 0) {
        if (HWND coreWnd = ::FindWindowExW(hwnd, nullptr, L"Windows.UI.Core.CoreWindow", nullptr)) {
            ::GetWindowThreadProcessId(coreWnd, &pid);
        }
    }
    if (pid == 0) {
        ::GetWindowThreadProcessId(hwnd, &pid);
    }
    if (pid != 0) {
        HANDLE hProc = ::OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (hProc) {
            wchar_t aumidBuf[512]{};
            UINT32 aumidLen = ARRAYSIZE(aumidBuf);
            if (::GetApplicationUserModelId(hProc, &aumidLen, aumidBuf) == ERROR_SUCCESS &&
                aumidBuf[0] != L'\0') {
                addKey(aumidBuf);
            }

            wchar_t pathBuf[MAX_PATH * 2]{};
            DWORD pathLen = ARRAYSIZE(pathBuf);
            if (::QueryFullProcessImageNameW(hProc, 0, pathBuf, &pathLen) && pathLen > 0) {
                std::wstring fullPath(pathBuf, pathLen);
                addKey(fullPath);
                const size_t slash = fullPath.find_last_of(L"\\/");
                if (slash != std::wstring::npos && slash + 1 < fullPath.size()) {
                    addKey(fullPath.substr(slash + 1));
                }
            }
            ::CloseHandle(hProc);
        }
    }
}

inline void MoveWindowToMonitor(HWND hwnd, HMONITOR targetMon) {
    if (!hwnd || !targetMon || !::IsWindow(hwnd) || ::IsIconic(hwnd)) {
        return;
    }

    const HMONITOR curMon = ::MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!curMon || curMon == targetMon) {
        return;
    }

    MONITORINFO dstMi{};
    dstMi.cbSize = sizeof(dstMi);
    if (!::GetMonitorInfoW(targetMon, &dstMi)) {
        return;
    }

    WINDOWPLACEMENT wp{};
    wp.length = sizeof(wp);
    const bool gotWp = (::GetWindowPlacement(hwnd, &wp) != FALSE);
    const bool wasMax = gotWp && (wp.showCmd == SW_SHOWMAXIMIZED);

    RECT srcRect{};
    HMONITOR srcMon = curMon;

    if (wasMax) {
        srcRect = wp.rcNormalPosition;
        if ((::GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) == 0) {
            if (HMONITOR primaryMon = edm::shared::GetPrimaryMonitor()) {
                MONITORINFO primaryMi{};
                primaryMi.cbSize = sizeof(primaryMi);
                if (::GetMonitorInfoW(primaryMon, &primaryMi)) {
                    ::OffsetRect(&srcRect, primaryMi.rcWork.left, primaryMi.rcWork.top);
                }
            }
        }
        if (::IsRectEmpty(&srcRect)) {
            if (!::GetWindowRect(hwnd, &srcRect)) {
                return;
            }
        }
        if (HMONITOR normMon = ::MonitorFromRect(&srcRect, MONITOR_DEFAULTTONEAREST)) {
            srcMon = normMon;
        }
    } else {
        if (!::GetWindowRect(hwnd, &srcRect)) {
            return;
        }
    }

    MONITORINFO srcMi{};
    srcMi.cbSize = sizeof(srcMi);
    if (!::GetMonitorInfoW(srcMon, &srcMi)) {
        return;
    }

    const bool perMonitorAware =
        ::GetAwarenessFromDpiAwarenessContext(::GetWindowDpiAwarenessContext(hwnd)) ==
        DPI_AWARENESS_PER_MONITOR_AWARE;

    UINT srcDpiX = 96, srcDpiY = 96;
    UINT dstDpiX = 96, dstDpiY = 96;
    if (!perMonitorAware) {
        edm::shared::GetMonitorEffectiveDpi(srcMon, &srcDpiX, &srcDpiY);
        edm::shared::GetMonitorEffectiveDpi(targetMon, &dstDpiX, &dstDpiY);
    }

    const RECT newRect = edm::geom::ClampWindowRectToWorkArea(
        srcRect, srcMi.rcWork, dstMi.rcWork, srcDpiX, dstDpiX, !perMonitorAware);

    const int newW = std::max<int>(1, newRect.right - newRect.left);
    const int newH = std::max<int>(1, newRect.bottom - newRect.top);

    if (wasMax) {
        ::ShowWindowAsync(hwnd, SW_SHOWNORMAL);
        ::SetWindowPos(
            hwnd, nullptr,
            newRect.left, newRect.top, newW, newH,
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
        ::ShowWindowAsync(hwnd, SW_MAXIMIZE);
    } else {
        ::SetWindowPos(
            hwnd, nullptr,
            newRect.left, newRect.top, newW, newH,
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    }

    Wh_Log(L"[isolation] Placed window 0x%p onto monitor %p (%d,%d %dx%d, wasMax=%d)",
           reinterpret_cast<void*>(hwnd), reinterpret_cast<void*>(targetMon),
           newRect.left, newRect.top, newW, newH, wasMax ? 1 : 0);
}

struct EnforceJob {
    HWND hwnd = nullptr;
    HMONITOR targetMon = nullptr;
};

inline DWORD WINAPI EnforceWindowMonitorThread(LPVOID param) {
    EnforceJob job = *static_cast<EnforceJob*>(param);
    delete static_cast<EnforceJob*>(param);

    for (int i = 0; i < 25; ++i) {
        ::Sleep(100);
        if (edm::g_unloading.load(std::memory_order_acquire) ||
            g_stopping.load(std::memory_order_acquire) ||
            !::IsWindow(job.hwnd) ||
            !::IsWindowVisible(job.hwnd) ||
            ::IsIconic(job.hwnd) ||
            ::IsHungAppWindow(job.hwnd)) {
            break;
        }
        if ((::GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) {
            break;
        }
        if (::MonitorFromWindow(job.hwnd, MONITOR_DEFAULTTONEAREST) != job.targetMon) {
            MoveWindowToMonitor(job.hwnd, job.targetMon);
        }
    }
    return 0;
}

inline void SpawnMonitorEnforcer(HWND hwnd, HMONITOR targetMon) {
    if (!hwnd || !targetMon) return;
    auto* job = new EnforceJob{hwnd, targetMon};
    HANDLE hThread = ::CreateThread(nullptr, 0, EnforceWindowMonitorThread, job, 0, nullptr);
    if (hThread) {
        ::CloseHandle(hThread);
    } else {
        delete job;
    }
}

// ============================================================================
// Bridge API Implementations (Wired into edm::isolation::g_*Fn)
// ============================================================================

inline void EnsureHookInstalledIfNeeded();

inline void RegisterPendingLaunchImpl(const std::wstring& appKey,
                                      HMONITOR targetMon,
                                      ULONGLONG ttlMs) {
    if (edm::g_unloading.load(std::memory_order_acquire) ||
        g_stopping.load(std::memory_order_acquire)) {
        return;
    }
    if (!targetMon) {
        return;
    }
    const Settings s = edm::GetSettingsCopy();
    if (!s.launchOnClickedMonitor) {
        return;
    }

    EnsureHookInstalledIfNeeded();

    const std::wstring lowerKey = edm::ToLower(appKey);
    const ULONGLONG now = ::GetTickCount64();

    AcquireSRWLockExclusive(&g_lock);
    g_queue.Push(lowerKey, reinterpret_cast<uintptr_t>(targetMon), now, ttlMs, false);
    ReleaseSRWLockExclusive(&g_lock);
    edm::shared::SetSharedLaunchMonitor(targetMon);
}

inline void ArmShellLaunchMonitorImpl(HMONITOR targetMon, ULONGLONG ttlMs) {
    if (edm::g_unloading.load(std::memory_order_acquire) ||
        g_stopping.load(std::memory_order_acquire)) {
        return;
    }
    if (!targetMon) {
        return;
    }
    const Settings s = edm::GetSettingsCopy();
    if (!s.launchFromStartSearchOnActiveMonitor) {
        return;
    }

    EnsureHookInstalledIfNeeded();

    const ULONGLONG now = ::GetTickCount64();

    AcquireSRWLockExclusive(&g_lock);
    g_queue.Push(L"", reinterpret_cast<uintptr_t>(targetMon), now, ttlMs, true);
    ReleaseSRWLockExclusive(&g_lock);
    edm::shared::SetSharedLaunchMonitor(targetMon);
}

inline std::vector<std::wstring> BuildAppKeyCandidates(HWND hwnd, const std::wstring& appKey) {
    std::vector<std::wstring> candidates;
    if (!appKey.empty()) {
        candidates.push_back(edm::ToLower(appKey));
    }
    if (hwnd && ::IsWindow(hwnd)) {
        CollectWindowAppKeys(hwnd, candidates);
    }
    return candidates;
}

inline HMONITOR MatchLaunchQueueLocked(const std::vector<std::wstring>& candidates,
                                       const Settings& s,
                                       ULONGLONG now,
                                       bool removeSpecific) {
    uintptr_t matchedMon = 0;

    // Always match & consume specific pin entries first across ALL candidates,
    // even when Start/Search recently armed an anyApp monitor.
    if (s.launchOnClickedMonitor) {
        for (const auto& cand : candidates) {
            if (cand.empty()) {
                continue;
            }
            if (g_queue.PeekSpecificMatch(cand, now) != 0) {
                matchedMon = g_queue.ConsumeMatch(cand, now, removeSpecific, false);
                if (matchedMon != 0) {
                    return reinterpret_cast<HMONITOR>(matchedMon);
                }
            }
        }
    }

    if (s.launchFromStartSearchOnActiveMonitor) {
        matchedMon = g_queue.ConsumeAnyAppMatch(now, removeSpecific);
    }

    return reinterpret_cast<HMONITOR>(matchedMon);
}

inline bool IsValidConnectedMonitor(HMONITOR mon) {
    if (!mon) {
        return false;
    }
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    return ::GetMonitorInfoW(mon, &mi) != FALSE;
}

inline HMONITOR ConsumeLaunchMonitorForWindowImpl(HWND hwnd, const std::wstring& appKey) {
    if (edm::g_unloading.load(std::memory_order_acquire) ||
        g_stopping.load(std::memory_order_acquire)) {
        return nullptr;
    }

    const Settings s = edm::GetSettingsCopy();
    if (!s.launchOnClickedMonitor && !s.launchFromStartSearchOnActiveMonitor) {
        return nullptr;
    }

    const std::vector<std::wstring> candidates = BuildAppKeyCandidates(hwnd, appKey);
    const ULONGLONG now = ::GetTickCount64();
    DWORD curPid = 0;
    if (hwnd && ::IsWindow(hwnd)) {
        ::GetWindowThreadProcessId(hwnd, &curPid);
    }

    HMONITOR resultMon = nullptr;
    AcquireSRWLockExclusive(&g_lock);
    auto it = (hwnd != nullptr) ? g_seenMap.find(hwnd) : g_seenMap.end();
    if (it != g_seenMap.end() && it->second->pid == curPid && curPid != 0) {
        if (it->second->claimedMon != nullptr) {
            if (!it->second->consumedByCaller) {
                it->second->consumedByCaller = true;
                resultMon = it->second->claimedMon;
            }
        } else if (!it->second->handled &&
                   now >= it->second->firstSeenTick &&
                   (now - it->second->firstSeenTick) <= kNewlyShownTaskbarWindowGraceMs) {
            if (HMONITOR mon = MatchLaunchQueueLocked(candidates, s, now, true)) {
                it->second->handled = true;
                it->second->claimedMon = mon;
                it->second->consumedByCaller = true;
                resultMon = mon;
            }
        }
    } else {
        if (it != g_seenMap.end()) {
            g_seenLru.erase(it->second);
            g_seenMap.erase(it);
        }
        if (HMONITOR mon = MatchLaunchQueueLocked(candidates, s, now, true)) {
            if (hwnd && ::IsWindow(hwnd)) {
                PruneSeenLocked();
                g_seenLru.push_front(SeenWindowEntry{hwnd, curPid, now, mon, true, true});
                g_seenMap[hwnd] = g_seenLru.begin();
            }
            resultMon = mon;
        }
    }
    ReleaseSRWLockExclusive(&g_lock);

    return IsValidConnectedMonitor(resultMon) ? resultMon : nullptr;
}

inline void OnTaskbarWindowCreatedImpl(HWND hwnd, const std::wstring& appKey) {
    if (edm::g_unloading.load(std::memory_order_acquire) ||
        g_stopping.load(std::memory_order_acquire)) {
        return;
    }
    if (!hwnd || !::IsWindow(hwnd)) {
        return;
    }

    EnsureHookInstalledIfNeeded();

    const Settings s = edm::GetSettingsCopy();
    if (!s.launchOnClickedMonitor && !s.launchFromStartSearchOnActiveMonitor) {
        return;
    }

    if (!IsEligibleAppWindow(hwnd)) {
        return;
    }

    const std::vector<std::wstring> candidates = BuildAppKeyCandidates(hwnd, appKey);
    const ULONGLONG now = ::GetTickCount64();
    DWORD curPid = 0;
    ::GetWindowThreadProcessId(hwnd, &curPid);

    HMONITOR newlyClaimedMon = nullptr;
    AcquireSRWLockExclusive(&g_lock);
    auto it = g_seenMap.find(hwnd);
    if (it != g_seenMap.end() && it->second->pid == curPid && curPid != 0) {
        g_seenLru.splice(g_seenLru.begin(), g_seenLru, it->second);
        if (it->second->claimedMon == nullptr &&
            !it->second->handled &&
            now >= it->second->firstSeenTick &&
            (now - it->second->firstSeenTick) <= kNewlyShownTaskbarWindowGraceMs) {
            if (HMONITOR mon = MatchLaunchQueueLocked(candidates, s, now, true)) {
                it->second->handled = true;
                it->second->claimedMon = mon;
                newlyClaimedMon = mon;
            }
        }
    } else {
        if (it != g_seenMap.end()) {
            g_seenLru.erase(it->second);
            g_seenMap.erase(it);
        }
        PruneSeenLocked();
        g_seenLru.push_front(SeenWindowEntry{hwnd, curPid, now, nullptr, false, false});
        auto inserted = g_seenLru.begin();
        g_seenMap[hwnd] = inserted;

        if (HMONITOR mon = MatchLaunchQueueLocked(candidates, s, now, true)) {
            inserted->handled = true;
            inserted->claimedMon = mon;
            newlyClaimedMon = mon;
        }
    }
    ReleaseSRWLockExclusive(&g_lock);

    if (IsValidConnectedMonitor(newlyClaimedMon)) {
        MoveWindowToMonitor(hwnd, newlyClaimedMon);
        SpawnMonitorEnforcer(hwnd, newlyClaimedMon);
    }
}

// ============================================================================
// WinEvent Hook & Tray-Thread Message Window
// ============================================================================

inline bool IdentifyShellLauncher(HWND hwnd, HMONITOR* outMon) {
    if (!hwnd || !::IsWindow(hwnd)) return false;

    wchar_t cls[64]{};
    if (::GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0) {
            *outMon = edm::shared::GetCursorMonitor();
            return true;
        }
        if (wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
            *outMon = ::MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            return true;
        }
    }

    DWORD pid = 0;
    ::GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) return false;

    bool isLauncher = false;
    HANDLE hProc = ::OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (hProc) {
        wchar_t path[MAX_PATH * 2]{};
        DWORD len = ARRAYSIZE(path);
        if (::QueryFullProcessImageNameW(hProc, 0, path, &len) && len > 0) {
            const wchar_t* slash = wcsrchr(path, L'\\');
            const wchar_t* name = slash ? slash + 1 : path;
            if (_wcsicmp(name, L"StartMenuExperienceHost.exe") == 0 ||
                _wcsicmp(name, L"SearchApp.exe") == 0 ||
                _wcsicmp(name, L"SearchHost.exe") == 0) {
                isLauncher = true;
            }
        }
        ::CloseHandle(hProc);
    }
    if (isLauncher) {
        HMONITOR winMon = ::MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
        *outMon = winMon ? winMon : edm::shared::GetCursorMonitor();
    }
    return isLauncher;
}

inline void HandleForegroundLauncherEvent(HWND hwnd) {
    const Settings s = edm::GetSettingsCopy();
    if (!s.launchFromStartSearchOnActiveMonitor) {
        return;
    }

    HMONITOR launcherMon = nullptr;
    const bool isLauncher = IdentifyShellLauncher(hwnd, &launcherMon);
    const ULONGLONG now = ::GetTickCount64();

    if (isLauncher && launcherMon) {
        AcquireSRWLockExclusive(&g_lock);
        g_lastLauncherMon = launcherMon;
        g_lastLauncherTick = now;
        g_lastFgWasShellLauncher = true;
        g_queue.Push(L"", reinterpret_cast<uintptr_t>(launcherMon), now, 10000, true);
        ReleaseSRWLockExclusive(&g_lock);
        edm::shared::SetSharedLaunchMonitor(launcherMon);
    } else {
        bool shouldRearm = false;
        HMONITOR prevMon = nullptr;
        AcquireSRWLockExclusive(&g_lock);
        if (g_lastFgWasShellLauncher && g_lastLauncherMon &&
            now >= g_lastLauncherTick && (now - g_lastLauncherTick) <= 60000) {
            shouldRearm = true;
            prevMon = g_lastLauncherMon;
            g_queue.Push(L"", reinterpret_cast<uintptr_t>(prevMon), now, 10000, true);
        }
        g_lastFgWasShellLauncher = false;
        ReleaseSRWLockExclusive(&g_lock);
        if (shouldRearm) {
            edm::shared::SetSharedLaunchMonitor(prevMon);
            Wh_Log(L"[isolation] Launcher closed -> armed monitor %p for 10s",
                   reinterpret_cast<void*>(prevMon));
        }
    }
}

inline void CALLBACK WinEventProc(HWINEVENTHOOK /*hWinEventHook*/,
                                  DWORD event,
                                  HWND hwnd,
                                  LONG idObject,
                                  LONG idChild,
                                  DWORD /*idEventThread*/,
                                  DWORD /*dwmsEventTime*/) {
    if (edm::g_unloading.load(std::memory_order_acquire) ||
        g_stopping.load(std::memory_order_acquire)) {
        return;
    }
    if (event == EVENT_SYSTEM_FOREGROUND) {
        if (idObject == OBJID_WINDOW && hwnd) {
            HandleForegroundLauncherEvent(hwnd);
        }
        return;
    }
    if ((event != EVENT_OBJECT_SHOW && event != kEventObjectUncloaked) ||
        idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) {
        return;
    }
    if (!IsEligibleAppWindow(hwnd)) {
        return;
    }

    const ULONGLONG now = ::GetTickCount64();
    DWORD curPid = 0;
    ::GetWindowThreadProcessId(hwnd, &curPid);

    AcquireSRWLockExclusive(&g_lock);
    auto it = g_seenMap.find(hwnd);
    if (it != g_seenMap.end()) {
        if (it->second->pid == curPid && curPid != 0) {
            g_seenLru.splice(g_seenLru.begin(), g_seenLru, it->second);
            ReleaseSRWLockExclusive(&g_lock);
            return;
        }
        g_seenLru.erase(it->second);
        g_seenMap.erase(it);
    }
    PruneSeenLocked();
    g_seenLru.push_front(SeenWindowEntry{hwnd, curPid, now, nullptr, false, false});
    g_seenMap[hwnd] = g_seenLru.begin();
    ReleaseSRWLockExclusive(&g_lock);

    const Settings s = edm::GetSettingsCopy();
    if (!s.launchOnClickedMonitor && !s.launchFromStartSearchOnActiveMonitor) {
        return;
    }

    const std::vector<std::wstring> candidates = BuildAppKeyCandidates(hwnd, L"");
    HMONITOR claimedMon = nullptr;
    AcquireSRWLockExclusive(&g_lock);
    auto sit = g_seenMap.find(hwnd);
    if (sit != g_seenMap.end() &&
        sit->second->pid == curPid &&
        !sit->second->handled &&
        sit->second->claimedMon == nullptr) {
        if (HMONITOR mon = MatchLaunchQueueLocked(candidates, s, now, true)) {
            sit->second->handled = true;
            sit->second->claimedMon = mon;
            claimedMon = mon;
        }
    }
    ReleaseSRWLockExclusive(&g_lock);

    if (IsValidConnectedMonitor(claimedMon)) {
        MoveWindowToMonitor(hwnd, claimedMon);
        SpawnMonitorEnforcer(hwnd, claimedMon);
    }
}

inline LRESULT CALLBACK IsolationMsgWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    return ::DefWindowProcW(hwnd, msg, wp, lp);
}

inline void InstallOnTrayThread() {
    if (edm::g_unloading.load(std::memory_order_acquire) ||
        g_stopping.load(std::memory_order_acquire)) {
        return;
    }
    if (g_winEventHook.load(std::memory_order_acquire) != nullptr) {
        return;
    }

    HMODULE hMod = GetOwnModuleHandle();
    if (!g_msgWnd) {
        swprintf_s(g_msgWndClass, L"EDM_IsolationMsgWnd_%p", reinterpret_cast<void*>(hMod));
        WNDCLASSW wc{};
        wc.lpfnWndProc = IsolationMsgWndProc;
        wc.hInstance = hMod;
        wc.lpszClassName = g_msgWndClass;
        if (::RegisterClassW(&wc) || ::GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
            g_msgWndClassRegistered = true;
            g_msgWnd = ::CreateWindowExW(
                0, g_msgWndClass, L"", 0, 0, 0, 0, 0,
                HWND_MESSAGE, nullptr, hMod, nullptr);
        }
    }

    HWINEVENTHOOK hook = ::SetWinEventHook(
        EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_winEventHook.store(hook, std::memory_order_release);

    HWINEVENTHOOK hookUncloak = ::SetWinEventHook(
        kEventObjectUncloaked, kEventObjectUncloaked, nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_uncloakEventHook.store(hookUncloak, std::memory_order_release);

    HWINEVENTHOOK hookFg = ::SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_fgEventHook.store(hookFg, std::memory_order_release);

    if (hook) {
        Wh_Log(L"[isolation] WinEvent hooks (show/uncloak/fg) installed on tray tid=%lu (msgWnd=%p)",
               ::GetCurrentThreadId(), reinterpret_cast<void*>(g_msgWnd));
    } else {
        Wh_Log(L"[isolation] SetWinEventHook failed: %lu", ::GetLastError());
    }
}

inline void UninstallOnTrayThread() {
    if (HWINEVENTHOOK hook = g_winEventHook.exchange(nullptr, std::memory_order_acq_rel)) {
        ::UnhookWinEvent(hook);
    }
    if (HWINEVENTHOOK hook = g_uncloakEventHook.exchange(nullptr, std::memory_order_acq_rel)) {
        ::UnhookWinEvent(hook);
    }
    if (HWINEVENTHOOK hook = g_fgEventHook.exchange(nullptr, std::memory_order_acq_rel)) {
        ::UnhookWinEvent(hook);
    }
    if (g_msgWnd) {
        ::DestroyWindow(g_msgWnd);
        g_msgWnd = nullptr;
    }
    if (g_msgWndClassRegistered) {
        ::UnregisterClassW(g_msgWndClass, GetOwnModuleHandle());
        g_msgWndClassRegistered = false;
    }
}

inline LRESULT CALLBACK TrayThreadCallWndProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        const UINT msg = g_trayRunMsg.load(std::memory_order_acquire);
        if (cwp && msg && cwp->message == msg && cwp->lParam == 0x45444D36) {
            auto fn = reinterpret_cast<void (*)()>(cwp->wParam);
            if (fn) {
                fn();
            }
        }
    }
    return ::CallNextHookEx(nullptr, nCode, wParam, lParam);
}

inline bool RunOnTrayThread(void (*fn)()) {
    HWND tray = ::FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray) {
        return false;
    }
    DWORD pid = 0;
    const DWORD tid = ::GetWindowThreadProcessId(tray, &pid);
    if (!tid || pid != ::GetCurrentProcessId()) {
        return false;
    }
    if (tid == ::GetCurrentThreadId()) {
        fn();
        return true;
    }
    UINT msg = g_trayRunMsg.load(std::memory_order_acquire);
    if (!msg) {
        msg = ::RegisterWindowMessageW(L"EDM_IsolationTrayRun");
        g_trayRunMsg.store(msg, std::memory_order_release);
    }
    HHOOK hk = ::SetWindowsHookExW(WH_CALLWNDPROC, TrayThreadCallWndProc, GetOwnModuleHandle(), tid);
    if (!hk) {
        return false;
    }
    DWORD_PTR res = 0;
    LRESULT sent = ::SendMessageTimeoutW(
        tray, msg, reinterpret_cast<WPARAM>(fn), 0x45444D36,
        SMTO_ABORTIFHUNG | SMTO_BLOCK, 2000, &res);
    ::UnhookWindowsHookEx(hk);
    return sent != 0;
}

inline void EnsureHookInstalledIfNeeded() {
    if (g_winEventHook.load(std::memory_order_acquire) != nullptr ||
        edm::g_unloading.load(std::memory_order_acquire) ||
        g_stopping.load(std::memory_order_acquire)) {
        return;
    }
    RunOnTrayThread(&InstallOnTrayThread);
}

inline DWORD WINAPI BootstrapTrayHookThread(LPVOID /*param*/) {
    for (int i = 0; i < 150; ++i) {
        if (edm::g_unloading.load(std::memory_order_acquire) ||
            g_stopping.load(std::memory_order_acquire) ||
            g_winEventHook.load(std::memory_order_acquire) != nullptr) {
            return 0;
        }
        if (RunOnTrayThread(&InstallOnTrayThread) &&
            g_winEventHook.load(std::memory_order_acquire) != nullptr) {
            return 0;
        }
        ::Sleep(100);
    }
    return 0;
}

inline BOOL CALLBACK SeedWindowProc(HWND hwnd, LPARAM /*lp*/) {
    if (!hwnd || !::IsWindow(hwnd)) {
        return TRUE;
    }
    if (::GetAncestor(hwnd, GA_ROOT) != hwnd || ::GetWindow(hwnd, GW_OWNER) != nullptr) {
        return TRUE;
    }
    if (IsShellOrMirrorWindow(hwnd)) {
        return TRUE;
    }

    DWORD pid = 0;
    ::GetWindowThreadProcessId(hwnd, &pid);
    const ULONGLONG now = ::GetTickCount64();

    AcquireSRWLockExclusive(&g_lock);
    if (g_seenMap.find(hwnd) == g_seenMap.end()) {
        PruneSeenLocked();
        g_seenLru.push_front(SeenWindowEntry{hwnd, pid, now, nullptr, true, true});
        g_seenMap[hwnd] = g_seenLru.begin();
    }
    ReleaseSRWLockExclusive(&g_lock);
    return TRUE;
}

// ============================================================================
// In-Process Taskmgr.exe Per-Monitor Launch Placement (High-IL / UIPI safe)
// ============================================================================
namespace taskmgr_detail {

using ShowWindow_t = decltype(&ShowWindow);
using SetWindowPlacement_t = decltype(&SetWindowPlacement);
inline ShowWindow_t ShowWindow_Original = nullptr;
inline SetWindowPlacement_t SetWindowPlacement_Original = nullptr;
inline thread_local bool t_inPlacement = false;

inline bool IsTaskManagerTopWindow(HWND hWnd) {
    if (!hWnd || !::IsWindow(hWnd)) return false;
    DWORD pid = 0;
    ::GetWindowThreadProcessId(hWnd, &pid);
    if (pid != ::GetCurrentProcessId()) return false;
    if (::GetAncestor(hWnd, GA_ROOT) != hWnd || ::GetWindow(hWnd, GW_OWNER) != nullptr) {
        return false;
    }
    wchar_t cls[64]{};
    return (::GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) > 0 &&
            _wcsicmp(cls, L"TaskManagerWindow") == 0);
}

inline HMONITOR ResolveTaskmgrTargetMonitor(bool wasVisible) {
    static HMONITOR s_launchMon = nullptr;
    static ULONGLONG s_launchTick = 0;
    const ULONGLONG now = ::GetTickCount64();
    if (!wasVisible) {
        HMONITOR mon = edm::shared::GetSharedLaunchMonitor(10000);
        if (!mon) {
            mon = edm::shared::GetCursorMonitor();
        }
        s_launchMon = mon;
        s_launchTick = now;
        return mon;
    }
    if (s_launchMon && now >= s_launchTick && (now - s_launchTick) <= 1200) {
        return s_launchMon;
    }
    return nullptr;
}

inline void EnsureTaskmgrOnTargetMonitor(HWND hWnd, HMONITOR targetMon) {
    if (!IsValidConnectedMonitor(targetMon) || !::IsWindowVisible(hWnd) || ::IsIconic(hWnd)) {
        return;
    }
    if (::MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST) != targetMon) {
        MoveWindowToMonitor(hWnd, targetMon);
    }
}

inline BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (edm::g_unloading.load(std::memory_order_relaxed) ||
        t_inPlacement ||
        nCmdShow == SW_HIDE ||
        nCmdShow == SW_MINIMIZE ||
        nCmdShow == SW_SHOWMINIMIZED ||
        nCmdShow == SW_FORCEMINIMIZE ||
        !IsTaskManagerTopWindow(hWnd)) {
        return ShowWindow_Original(hWnd, nCmdShow);
    }

    const Settings s = edm::GetSettingsCopy();
    if (!s.launchFromStartSearchOnActiveMonitor && !s.launchOnClickedMonitor) {
        return ShowWindow_Original(hWnd, nCmdShow);
    }

    const bool wasVisible = (::IsWindowVisible(hWnd) != FALSE);
    const HMONITOR targetMon = ResolveTaskmgrTargetMonitor(wasVisible);

    t_inPlacement = true;
    BOOL ok = ShowWindow_Original(hWnd, nCmdShow);
    if (targetMon) {
        EnsureTaskmgrOnTargetMonitor(hWnd, targetMon);
    }
    t_inPlacement = false;
    return ok;
}

inline BOOL WINAPI SetWindowPlacement_Hook(HWND hWnd, const WINDOWPLACEMENT* lpwndpl) {
    if (edm::g_unloading.load(std::memory_order_relaxed) ||
        t_inPlacement ||
        !lpwndpl ||
        lpwndpl->showCmd == SW_HIDE ||
        lpwndpl->showCmd == SW_SHOWMINIMIZED ||
        lpwndpl->showCmd == SW_MINIMIZE ||
        !IsTaskManagerTopWindow(hWnd)) {
        return SetWindowPlacement_Original(hWnd, lpwndpl);
    }

    const Settings s = edm::GetSettingsCopy();
    if (!s.launchFromStartSearchOnActiveMonitor && !s.launchOnClickedMonitor) {
        return SetWindowPlacement_Original(hWnd, lpwndpl);
    }

    const bool wasVisible = (::IsWindowVisible(hWnd) != FALSE);
    const HMONITOR targetMon = ResolveTaskmgrTargetMonitor(wasVisible);

    t_inPlacement = true;
    BOOL ok = SetWindowPlacement_Original(hWnd, lpwndpl);
    if (targetMon) {
        EnsureTaskmgrOnTargetMonitor(hWnd, targetMon);
    }
    t_inPlacement = false;
    return ok;
}

}  // namespace taskmgr_detail

// ============================================================================
// Lifecycle
// ============================================================================

inline bool Init() {
    if (edm::g_process == edm::TargetProcess::Taskmgr) {
        WindhawkUtils::SetFunctionHook(
            ShowWindow, taskmgr_detail::ShowWindow_Hook, &taskmgr_detail::ShowWindow_Original);
        WindhawkUtils::SetFunctionHook(
            SetWindowPlacement, taskmgr_detail::SetWindowPlacement_Hook, &taskmgr_detail::SetWindowPlacement_Original);
        return true;
    }

    if (edm::g_process != edm::TargetProcess::Explorer) {
        return true;
    }

    g_stopping.store(false, std::memory_order_release);
    if (!g_trayRunMsg.load(std::memory_order_acquire)) {
        g_trayRunMsg.store(::RegisterWindowMessageW(L"EDM_IsolationTrayRun"), std::memory_order_release);
    }

    edm::isolation::g_registerPendingLaunchFn = &RegisterPendingLaunchImpl;
    edm::isolation::g_armShellLaunchMonitorFn = &ArmShellLaunchMonitorImpl;
    edm::isolation::g_onTaskbarWindowCreatedFn = &OnTaskbarWindowCreatedImpl;
    edm::isolation::g_consumeLaunchMonitorForWindowFn = &ConsumeLaunchMonitorForWindowImpl;

    // Seed pre-existing top-level windows so restoring minimized apps never triggers placement.
    ::EnumWindows(SeedWindowProc, 0);

    if (!RunOnTrayThread(&InstallOnTrayThread) ||
        g_winEventHook.load(std::memory_order_acquire) == nullptr) {
        g_bootstrapThread = ::CreateThread(nullptr, 0, BootstrapTrayHookThread, nullptr, 0, nullptr);
    }

    return true;
}

inline void OnSettingsChanged() {
    if (edm::g_process != edm::TargetProcess::Explorer) {
        return;
    }

    const Settings s = edm::GetSettingsCopy();
    if (!s.launchOnClickedMonitor && !s.launchFromStartSearchOnActiveMonitor) {
        AcquireSRWLockExclusive(&g_lock);
        g_queue.Clear();
        ReleaseSRWLockExclusive(&g_lock);
    }
}

inline void Uninit() {
    if (edm::g_process != edm::TargetProcess::Explorer) {
        return;
    }

    g_stopping.store(true, std::memory_order_release);

    edm::isolation::g_registerPendingLaunchFn = nullptr;
    edm::isolation::g_armShellLaunchMonitorFn = nullptr;
    edm::isolation::g_onTaskbarWindowCreatedFn = nullptr;
    edm::isolation::g_consumeLaunchMonitorForWindowFn = nullptr;

    if (g_bootstrapThread) {
        ::WaitForSingleObject(g_bootstrapThread, 2000);
        ::CloseHandle(g_bootstrapThread);
        g_bootstrapThread = nullptr;
    }

    if (!RunOnTrayThread(&UninstallOnTrayThread)) {
        if (HWINEVENTHOOK hook = g_winEventHook.exchange(nullptr, std::memory_order_acq_rel)) {
            ::UnhookWinEvent(hook);
        }
        if (HWINEVENTHOOK hook = g_uncloakEventHook.exchange(nullptr, std::memory_order_acq_rel)) {
            ::UnhookWinEvent(hook);
        }
        if (HWINEVENTHOOK hook = g_fgEventHook.exchange(nullptr, std::memory_order_acq_rel)) {
            ::UnhookWinEvent(hook);
        }
        if (g_msgWnd && ::IsWindow(g_msgWnd)) {
            ::PostMessageW(g_msgWnd, WM_CLOSE, 0, 0);
        }
        g_msgWnd = nullptr;
    }

    AcquireSRWLockExclusive(&g_lock);
    g_queue.Clear();
    g_seenMap.clear();
    g_seenLru.clear();
    ReleaseSRWLockExclusive(&g_lock);
}

}  // namespace edm::isolation
// <<< END src/modules/window_desktop_isolation.hpp <<<
// >>> BEGIN src/modules/secondary_taskbar_clone.hpp <<<

// >>> BEGIN src/common/edm_common.hpp <<<
// <<< END src/common/edm_common.hpp <<<

#include <unordered_map>

namespace edm::clone {

namespace detail {

constexpr UINT_PTR kSecTraySubclassId = 0x45444D01ULL;
constexpr UINT_PTR kWorkerWSubclassId = 0x45444D02ULL;
constexpr UINT_PTR kClockSubclassId = 0x45444D03ULL;

constexpr UINT_PTR kSyncTimerId = 0x4544;
constexpr UINT kSyncTimerIntervalMs = 450;

constexpr UINT kMsgSync = WM_APP + 0x101;
constexpr UINT kMsgCleanup = WM_APP + 0x102;
constexpr UINT kMsgRefreshIcons = WM_APP + 0x103;
constexpr UINT kMsgTriggerWinA = WM_APP + 0x104;

constexpr wchar_t kTrayIconsClass[] = L"EDM_SecTrayIconsWnd";
constexpr wchar_t kActionCenterClass[] = L"EDM_SecActionCenterWnd";
constexpr wchar_t kMsgWndClass[] = L"EDM_SecTrayMsgWnd";

struct TraySlot {
    bool isChevron = false;
    HWND hSrcToolbar = nullptr;
    HWND hSrcChevron = nullptr;
    int srcBtnIndex = -1;
    int cmdId = 0;
    int iBitmap = -1;
    HIMAGELIST himl = nullptr;
    RECT srcClientRect{};
    RECT srcScreenRect{};
    RECT secClientRect{};
    RECT secScreenRect{};
    std::wstring tooltip;
};

struct SecondaryBarState {
    HWND hSecTray = nullptr;
    HWND hWorkerW = nullptr;
    HWND hClockBtn = nullptr;

    bool secTraySubclassed = false;
    bool workerWSubclassed = false;
    bool clockSubclassed = false;

    HMONITOR monitor = nullptr;

    HWND hTrayIconsWnd = nullptr;
    HWND hTrayTooltip = nullptr;
    HWND hActionCenterWnd = nullptr;
    HWND hActionTooltip = nullptr;

    int lastClockNaturalW = 0;
    int lastWorkerNaturalLeft = 0;
    geom::SecondaryNativeLayout lastLayout{};

    std::vector<TraySlot> traySlots;
    std::vector<std::wstring> syncedTrayTooltips;
    std::vector<RECT> syncedTrayToolRects;

    int hotTrayIdx = -1;
    int pressedTrayIdx = -1;
    bool trackingTrayMouse = false;
    bool overflowWasVisibleOnDown = false;

    int hotActionZone = -1;      // 0 = Action Center, 1 = Show Desktop
    int pressedActionZone = -1;  // 0 = Action Center, 1 = Show Desktop
    bool trackingActionMouse = false;
    RECT actionBtnClientRect{};
    RECT showDesktopClientRect{};
    RECT actionBtnScreenRect{};
    std::wstring actionCenterTooltip;
    std::vector<std::wstring> syncedActionTooltips;
    std::vector<RECT> syncedActionToolRects;
    bool actionCenterHasUnread = false;
    bool actionCenterQuietHours = false;
};

struct OwnWindowSnapshot {
    HMONITOR monitor = nullptr;
    HWND trayIconsWnd = nullptr;
    HWND actionCenterWnd = nullptr;
    HWND trayTooltip = nullptr;
    HWND actionTooltip = nullptr;
    RECT trayScreenRect{};
    bool trayActive = false;
    std::vector<TraySlot> traySlots;
};

struct LastTrayClickContext {
    HMONITOR targetMon = nullptr;
    RECT secBtnScreenRect{};
    RECT priBtnScreenRect{};
    POINT realCursorPt{};
    ULONGLONG tick = 0;
};

inline HMODULE g_selfModule = nullptr;
inline HWND g_msgWnd = nullptr;
inline DWORD g_trayThreadId = 0;
inline HMONITOR g_lastPrimaryMon = nullptr;
inline bool g_classesRegistered = false;
inline bool g_bufferedPaintInit = false;
inline bool g_initialized = false;
inline std::atomic<bool> g_beforeUninitDone{false};
inline std::atomic<bool> g_trayBootstrapped{false};
inline std::atomic<bool> g_refreshPending{false};
inline UINT g_unsubclassSelfMsg = 0;
inline std::atomic<UINT_PTR> g_bootstrapTimerId{0};
inline std::atomic<bool> g_cloneActive{false};
inline std::atomic<bool> g_cloneEnabledFast{true};

inline SRWLOCK g_snapshotLock = SRWLOCK_INIT;
inline std::vector<OwnWindowSnapshot> g_snapshots;
inline HWND g_msgWndSnapshot = nullptr;
inline LastTrayClickContext g_lastTrayClick{};

inline std::unordered_map<HWND, SecondaryBarState> g_bars;
inline bool g_inSyncLayout = false;

inline UINT g_runOnTrayMsg = 0;
inline void (*g_pendingTrayTask)() = nullptr;

using SetWindowPos_t = decltype(&SetWindowPos);
inline SetWindowPos_t SetWindowPos_Original = nullptr;

// Native Win10 Tray instances & symbols (Zero-Warp Tray Engine)
inline void* g_pTrayNotify = nullptr;
inline std::atomic<bool> g_traySymbolsHooked{false};

inline thread_local bool t_inSecondaryTrayDispatch = false;
inline thread_local HMONITOR t_secondaryClickMon = nullptr;
inline thread_local POINT t_secondaryClickScreenPt{};
inline thread_local RECT t_secondaryBtnScreenRect{};
inline thread_local RECT t_primaryBtnScreenRect{};
inline thread_local bool t_toolbarMouseEventSeen = false;

inline HMONITOR g_overflowTargetMon = nullptr;
inline RECT g_overflowAnchorRect{};
inline ULONGLONG g_overflowClickTick = 0;
inline thread_local HMONITOR t_overflowTargetMon = nullptr;
inline thread_local RECT t_overflowAnchorRect{};

using CSecondaryTray_ResizeChildControls_t = void(__cdecl*)(void* pThis, WINDOWPOS* pwp);
inline CSecondaryTray_ResizeChildControls_t CSecondaryTray_ResizeChildControls_Orig = nullptr;

using CTrayNotify_v_WndProc_t = LRESULT(__cdecl*)(void* pThis, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
inline CTrayNotify_v_WndProc_t CTrayNotify_v_WndProc_Orig = nullptr;

using CTrayNotify_OnToolbarMouseEvent_t = LRESULT(__cdecl*)(
    void* pThis, HWND hToolbar, UINT uMsg, WPARAM wParam, LPARAM lParam);
inline CTrayNotify_OnToolbarMouseEvent_t CTrayNotify_OnToolbarMouseEvent_Orig = nullptr;

using CTrayNotify_HandleNotifyIcon_MouseEvent_t = void(__cdecl*)(
    void* pThis, const void* trayItem, const void* itemMgr, HWND hWnd,
    int param4, UINT uMsg, POINT pt, int deviceType);
inline CTrayNotify_HandleNotifyIcon_MouseEvent_t CTrayNotify_HandleNotifyIcon_MouseEvent_Orig = nullptr;

using CTrayNotify_CalcAnchorWparam_t = WPARAM(__cdecl*)(
    void* pThis, DWORD flags, HWND hWnd, int iconIndex);
inline CTrayNotify_CalcAnchorWparam_t CTrayNotify_CalcAnchorWparam_Orig = nullptr;

using CTrayNotify_InsertNotify_t = HRESULT(__cdecl*)(void* pThis, void* pNotifyData);
inline CTrayNotify_InsertNotify_t CTrayNotify_InsertNotify_Orig = nullptr;

using CTrayNotify_ModifyNotify_t = HRESULT(__cdecl*)(void* pThis, void* pNotifyData);
inline CTrayNotify_ModifyNotify_t CTrayNotify_ModifyNotify_Orig = nullptr;

using CTrayNotify_DeleteNotify_t = void(__cdecl*)(void* pThis, void* pNotifyData);
inline CTrayNotify_DeleteNotify_t CTrayNotify_DeleteNotify_Orig = nullptr;

using CTrayNotify_PlaceItem_t = void(__cdecl*)(void* pThis, void* a, void* b, int c, int d);
inline CTrayNotify_PlaceItem_t CTrayNotify_PlaceItem_Orig = nullptr;

using CTrayItemController_GetTrayItemRect_t = HRESULT(__cdecl*)(
    void* pThis, void* identity, RECT* pRect);
inline CTrayItemController_GetTrayItemRect_t CTrayItemController_GetTrayItemRect_Orig = nullptr;

using CTrayOverflow_PositionWindow_t = void(__cdecl*)(void* pThis);
inline CTrayOverflow_PositionWindow_t CTrayOverflow_PositionWindow_Orig = nullptr;

// Forward declarations
inline void SyncMonitorLayout();
inline void CleanupOnTrayThread();
inline void RemoveBarSubclasses(SecondaryBarState& bar, bool restoreNative);
inline LRESULT CALLBACK SecTraySubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData);
inline LRESULT CALLBACK WorkerWSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData);
inline LRESULT CALLBACK ClockSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData);
inline LRESULT CALLBACK TrayIconsWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
inline LRESULT CALLBACK ActionCenterWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
inline LRESULT CALLBACK MsgWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

inline HMODULE GetSelfModuleHandle() {
    if (g_selfModule) {
        return g_selfModule;
    }
    HMODULE mod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<PCWSTR>(&TrayIconsWndProc),
        &mod);
    g_selfModule = mod ? mod : GetModuleHandleW(nullptr);
    return g_selfModule;
}

inline bool RectsEqual(const RECT& a, const RECT& b) {
    return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom;
}

inline bool HasClassName(HWND hwnd, PCWSTR expected) {
    if (!hwnd) return false;
    wchar_t cls[128]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, expected) == 0;
}

inline bool ContainsInsensitive(std::wstring_view haystack, std::wstring_view needle) {
    if (needle.empty() || haystack.size() < needle.size()) {
        return false;
    }
    auto it = std::search(
        haystack.begin(), haystack.end(),
        needle.begin(), needle.end(),
        [](wchar_t a, wchar_t b) { return towlower(a) == towlower(b); });
    return it != haystack.end();
}

inline bool IsWindowVisibleWithArea(HWND hwnd, RECT* outRect = nullptr) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd)) {
        return false;
    }
    RECT rc{};
    if (!GetWindowRect(hwnd, &rc)) {
        return false;
    }
    if ((rc.right - rc.left) <= 0 || (rc.bottom - rc.top) <= 0) {
        return false;
    }
    if (outRect) {
        *outRect = rc;
    }
    return true;
}

inline UINT GetWindowDpiSafe(HWND hwnd) {
    if (hwnd && IsWindow(hwnd)) {
        UINT dpi = GetDpiForWindow(hwnd);
        if (dpi > 0) return dpi;
    }
    return 96;
}

inline bool IsLightTaskbarTheme() {
    DWORD val = 0;
    DWORD cb = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"SystemUsesLightTheme",
            RRF_RT_REG_DWORD,
            nullptr,
            &val,
            &cb) == ERROR_SUCCESS) {
        return val == 1;
    }
    return false;
}

inline void ScheduleCoalescedRefresh() {
    if (g_unloading.load(std::memory_order_relaxed) || !g_cloneEnabledFast.load(std::memory_order_relaxed)) {
        return;
    }
    HWND hMsg = g_msgWnd;
    if (!hMsg || !IsWindow(hMsg)) {
        return;
    }
    if (!g_refreshPending.exchange(true, std::memory_order_acq_rel)) {
        PostMessageW(hMsg, kMsgRefreshIcons, 0, 0);
    }
}

inline HWND FindPrimaryTrayWnd() {
    const DWORD pid = GetCurrentProcessId();
    HWND hTray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (hTray) {
        DWORD wndPid = 0;
        GetWindowThreadProcessId(hTray, &wndPid);
        if (wndPid == pid) {
            return hTray;
        }
    }

    struct EnumCtx {
        DWORD pid;
        HWND found;
    } ctx{pid, nullptr};

    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto* c = reinterpret_cast<EnumCtx*>(lp);
            DWORD wndPid = 0;
            GetWindowThreadProcessId(hwnd, &wndPid);
            if (wndPid == c->pid && HasClassName(hwnd, L"Shell_TrayWnd")) {
                c->found = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return ctx.found;
}

inline HWND FindSecondaryWorkerW(HWND hSecTray) {
    HWND fallback = nullptr;
    for (HWND hWorker = FindWindowExW(hSecTray, nullptr, L"WorkerW", nullptr);
         hWorker != nullptr;
         hWorker = FindWindowExW(hSecTray, hWorker, L"WorkerW", nullptr)) {
        if (!fallback) {
            fallback = hWorker;
        }
        if (FindWindowExW(hWorker, nullptr, L"MSTaskListWClass", nullptr)) {
            return hWorker;
        }
    }
    return fallback;
}

inline HWND FindPrimaryActionCenterButton(HWND hPrimaryTray) {
    HWND hPriNotify = hPrimaryTray ? FindWindowExW(hPrimaryTray, nullptr, L"TrayNotifyWnd", nullptr) : nullptr;
    if (!hPriNotify) return nullptr;

    HWND bestBtn = nullptr;
    LONG bestRight = LONG_MIN;
    for (HWND hBtn = FindWindowExW(hPriNotify, nullptr, L"TrayButton", nullptr);
         hBtn != nullptr;
         hBtn = FindWindowExW(hPriNotify, hBtn, L"TrayButton", nullptr)) {
        RECT rc{};
        if (!IsWindowVisibleWithArea(hBtn, &rc)) {
            continue;
        }
        if (rc.right > bestRight) {
            bestRight = rc.right;
            bestBtn = hBtn;
        }
    }
    return bestBtn;
}

inline std::vector<HWND> EnumSecondaryTaskbars() {
    std::vector<HWND> result;
    struct EnumCtx {
        DWORD pid;
        std::vector<HWND>* out;
    } ctx{GetCurrentProcessId(), &result};

    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto* c = reinterpret_cast<EnumCtx*>(lp);
            DWORD wndPid = 0;
            GetWindowThreadProcessId(hwnd, &wndPid);
            if (wndPid == c->pid && HasClassName(hwnd, L"Shell_SecondaryTrayWnd")) {
                c->out->push_back(hwnd);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return result;
}

inline bool IsOwnWindowUnsafeOrLocked(HWND hwnd) {
    if (!hwnd) return false;
    AcquireSRWLockShared(&g_snapshotLock);
    bool match = (hwnd == g_msgWndSnapshot);
    if (!match) {
        for (const auto& s : g_snapshots) {
            if (hwnd == s.trayIconsWnd || hwnd == s.actionCenterWnd ||
                hwnd == s.trayTooltip || hwnd == s.actionTooltip) {
                match = true;
                break;
            }
        }
    }
    ReleaseSRWLockShared(&g_snapshotLock);
    return match;
}

inline void CollectPrimaryTrayIcons(HWND hPrimaryTray, std::vector<TraySlot>& outSlots) {
    outSlots.clear();
    if (!hPrimaryTray || !IsWindow(hPrimaryTray)) {
        return;
    }

    HWND hPriNotify = FindWindowExW(hPrimaryTray, nullptr, L"TrayNotifyWnd", nullptr);
    if (!hPriNotify) {
        return;
    }

    // 1. Overflow chevron button ("^") if visible
    for (HWND hChevron = FindWindowExW(hPriNotify, nullptr, L"Button", nullptr);
         hChevron != nullptr;
         hChevron = FindWindowExW(hPriNotify, hChevron, L"Button", nullptr)) {
        RECT rcChevron{};
        if (!IsWindowVisibleWithArea(hChevron, &rcChevron)) {
            continue;
        }
        TraySlot slot{};
        slot.isChevron = true;
        slot.hSrcChevron = hChevron;
        slot.srcScreenRect = rcChevron;
        slot.srcClientRect = rcChevron;
        MapWindowPoints(HWND_DESKTOP, hChevron, reinterpret_cast<LPPOINT>(&slot.srcClientRect), 2);
        wchar_t tipBuf[256]{};
        GetWindowTextW(hChevron, tipBuf, ARRAYSIZE(tipBuf));
        slot.tooltip = (tipBuf[0] != L'\0') ? tipBuf : L"Mostrar \u00EDcones ocultos";
        outSlots.push_back(std::move(slot));
        break;
    }

    // 2. Collect visible ToolbarWindow32 containers sorted left-to-right
    struct ToolbarCandidate {
        HWND hwnd = nullptr;
        LONG left = 0;
    };
    std::vector<ToolbarCandidate> toolbars;

    if (HWND hSysPager = FindWindowExW(hPriNotify, nullptr, L"SysPager", nullptr)) {
        for (HWND hTb = FindWindowExW(hSysPager, nullptr, L"ToolbarWindow32", nullptr);
             hTb != nullptr;
             hTb = FindWindowExW(hSysPager, hTb, L"ToolbarWindow32", nullptr)) {
            RECT rcTb{};
            if (IsWindowVisibleWithArea(hTb, &rcTb)) {
                toolbars.push_back(ToolbarCandidate{hTb, rcTb.left});
            }
        }
    }
    for (HWND hTb = FindWindowExW(hPriNotify, nullptr, L"ToolbarWindow32", nullptr);
         hTb != nullptr;
         hTb = FindWindowExW(hPriNotify, hTb, L"ToolbarWindow32", nullptr)) {
        RECT rcTb{};
        if (IsWindowVisibleWithArea(hTb, &rcTb)) {
            toolbars.push_back(ToolbarCandidate{hTb, rcTb.left});
        }
    }

    std::sort(toolbars.begin(), toolbars.end(), [](const ToolbarCandidate& a, const ToolbarCandidate& b) {
        return a.left < b.left;
    });

    for (const auto& tb : toolbars) {
        HIMAGELIST himl = reinterpret_cast<HIMAGELIST>(SendMessageW(tb.hwnd, TB_GETIMAGELIST, 0, 0));
        const int btnCount = static_cast<int>(SendMessageW(tb.hwnd, TB_BUTTONCOUNT, 0, 0));
        if (btnCount <= 0 || btnCount > 128) {
            continue;
        }

        // Preserve exact visual left-to-right ordering inside each ToolbarWindow32.
        std::vector<TraySlot> tbSlots;
        tbSlots.reserve(static_cast<size_t>(btnCount));

        for (int idx = 0; idx < btnCount; ++idx) {
            TBBUTTON btn{};
            if (!SendMessageW(tb.hwnd, TB_GETBUTTON, idx, reinterpret_cast<LPARAM>(&btn))) {
                continue;
            }
            if ((btn.fsState & TBSTATE_HIDDEN) != 0 || (btn.fsStyle & BTNS_SEP) != 0) {
                continue;
            }
            RECT rcItem{};
            if (!SendMessageW(tb.hwnd, TB_GETITEMRECT, idx, reinterpret_cast<LPARAM>(&rcItem))) {
                continue;
            }
            if (rcItem.right <= rcItem.left || rcItem.bottom <= rcItem.top) {
                continue;
            }

            TraySlot slot{};
            slot.isChevron = false;
            slot.hSrcToolbar = tb.hwnd;
            slot.srcBtnIndex = idx;
            slot.cmdId = btn.idCommand;
            slot.iBitmap = btn.iBitmap;
            slot.himl = himl;
            slot.srcClientRect = rcItem;
            slot.srcScreenRect = rcItem;
            MapWindowPoints(tb.hwnd, HWND_DESKTOP, reinterpret_cast<LPPOINT>(&slot.srcScreenRect), 2);

            LRESULT txtLen = SendMessageW(tb.hwnd, TB_GETBUTTONTEXTW, static_cast<WPARAM>(btn.idCommand), 0);
            if (txtLen > 0 && txtLen < 512) {
                std::wstring txt(static_cast<size_t>(txtLen) + 1, L'\0');
                LRESULT got = SendMessageW(
                    tb.hwnd, TB_GETBUTTONTEXTW, static_cast<WPARAM>(btn.idCommand),
                    reinterpret_cast<LPARAM>(txt.data()));
                if (got > 0) {
                    txt.resize(static_cast<size_t>(got));
                    slot.tooltip = std::move(txt);
                }
            }

            tbSlots.push_back(std::move(slot));
        }

        std::sort(tbSlots.begin(), tbSlots.end(), [](const TraySlot& a, const TraySlot& b) {
            return a.srcScreenRect.left < b.srcScreenRect.left;
        });
        for (auto& s : tbSlots) {
            outSlots.push_back(std::move(s));
        }
    }
}

inline void ReadPrimaryActionCenterState(
    HWND hPrimaryTray,
    UINT secDpi,
    std::wstring* outTooltip,
    int* outWidth,
    bool* outHasUnread,
    bool* outQuietHours) {
    HWND hBtn = FindPrimaryActionCenterButton(hPrimaryTray);
    std::wstring tip;
    int btnW = MulDiv(40, static_cast<int>(secDpi), 96);

    if (hBtn) {
        wchar_t buf[256]{};
        GetWindowTextW(hBtn, buf, ARRAYSIZE(buf));
        tip = buf;

        RECT rcBtn{};
        if (GetWindowRect(hBtn, &rcBtn) && (rcBtn.right > rcBtn.left)) {
            const UINT priDpi = GetWindowDpiSafe(hPrimaryTray);
            const int scaledW = MulDiv(rcBtn.right - rcBtn.left, static_cast<int>(secDpi), static_cast<int>(priDpi));
            btnW = std::clamp(scaledW, MulDiv(34, static_cast<int>(secDpi), 96), MulDiv(48, static_cast<int>(secDpi), 96));
        }
    }

    if (tip.empty()) {
        tip = L"Central de A\u00E7\u00F5es";
    }

    const bool quiet =
        ContainsInsensitive(tip, L"foco") ||
        ContainsInsensitive(tip, L"focus") ||
        ContainsInsensitive(tip, L"prioridade") ||
        ContainsInsensitive(tip, L"priority") ||
        ContainsInsensitive(tip, L"alarme") ||
        ContainsInsensitive(tip, L"alarm") ||
        ContainsInsensitive(tip, L"quiet");
    const bool unread = (!tip.empty() && tip[0] >= L'1' && tip[0] <= L'9');

    if (outTooltip) *outTooltip = std::move(tip);
    if (outWidth) *outWidth = btnW;
    if (outHasUnread) *outHasUnread = unread;
    if (outQuietHours) *outQuietHours = quiet;
}

inline void PublishSnapshots(const Settings& settings) {
    std::vector<OwnWindowSnapshot> next;
    next.reserve(g_bars.size());
    bool anyActive = false;

    for (const auto& [hSecTray, bar] : g_bars) {
        OwnWindowSnapshot snap{};
        snap.monitor = bar.monitor;
        snap.trayIconsWnd = bar.hTrayIconsWnd;
        snap.actionCenterWnd = bar.hActionCenterWnd;
        snap.trayTooltip = bar.hTrayTooltip;
        snap.actionTooltip = bar.hActionTooltip;
        snap.trayActive = (bar.hTrayIconsWnd && IsWindow(bar.hTrayIconsWnd) && IsWindowVisible(bar.hTrayIconsWnd));
        if (snap.trayActive) {
            GetWindowRect(bar.hTrayIconsWnd, &snap.trayScreenRect);
            snap.traySlots = bar.traySlots;
            anyActive = true;
        }
        if (bar.hActionCenterWnd && IsWindow(bar.hActionCenterWnd) && IsWindowVisible(bar.hActionCenterWnd)) {
            anyActive = true;
        }
        next.push_back(std::move(snap));
    }

    AcquireSRWLockExclusive(&g_snapshotLock);
    g_snapshots = std::move(next);
    g_msgWndSnapshot = g_msgWnd;
    ReleaseSRWLockExclusive(&g_snapshotLock);

    g_cloneActive.store(
        anyActive && settings.enableSecondaryTaskbarClone && !g_unloading.load(std::memory_order_relaxed),
        std::memory_order_release);
}

inline SecondaryBarState* FindBarByChildHwnd(HWND hwnd, bool* outIsTrayWnd = nullptr) {
    for (auto& [hSecTray, bar] : g_bars) {
        if (bar.hTrayIconsWnd == hwnd) {
            if (outIsTrayWnd) *outIsTrayWnd = true;
            return &bar;
        }
        if (bar.hActionCenterWnd == hwnd) {
            if (outIsTrayWnd) *outIsTrayWnd = false;
            return &bar;
        }
    }
    return nullptr;
}

inline void SyncTooltipControl(
    HWND hToolTip,
    HWND hOwnerWnd,
    const std::vector<RECT>& newRects,
    const std::vector<std::wstring>& newTips,
    std::vector<RECT>& cachedRects,
    std::vector<std::wstring>& cachedTips) {
    if (!hToolTip || !IsWindow(hToolTip) || !hOwnerWnd || !IsWindow(hOwnerWnd)) {
        return;
    }

    bool same = (newRects.size() == cachedRects.size() && newTips.size() == cachedTips.size() &&
                 newRects.size() == newTips.size());
    if (same) {
        for (size_t i = 0; i < newRects.size(); ++i) {
            if (!RectsEqual(newRects[i], cachedRects[i]) || newTips[i] != cachedTips[i]) {
                same = false;
                break;
            }
        }
    }
    if (same) {
        return;
    }

    const int existingCount = static_cast<int>(SendMessageW(hToolTip, TTM_GETTOOLCOUNT, 0, 0));
    for (int i = existingCount - 1; i >= 0; --i) {
        TOOLINFOW ti{};
        ti.cbSize = sizeof(ti);
        ti.hwnd = hOwnerWnd;
        ti.uId = static_cast<UINT_PTR>(i);
        SendMessageW(hToolTip, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
    }

    const size_t count = std::min(newRects.size(), newTips.size());
    for (size_t i = 0; i < count; ++i) {
        if (newRects[i].right <= newRects[i].left || newRects[i].bottom <= newRects[i].top) {
            continue;
        }
        TOOLINFOW ti{};
        ti.cbSize = sizeof(ti);
        ti.uFlags = TTF_SUBCLASS;
        ti.hwnd = hOwnerWnd;
        ti.uId = static_cast<UINT_PTR>(i);
        ti.rect = newRects[i];
        std::wstring tipCopy = newTips[i];
        ti.lpszText = tipCopy.empty() ? const_cast<wchar_t*>(L"") : tipCopy.data();
        SendMessageW(hToolTip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
    }

    cachedRects = newRects;
    cachedTips = newTips;
}

inline void EnsureChildControlsForBar(SecondaryBarState& bar) {
    if (!g_classesRegistered) {
        return;
    }
    HMODULE hMod = GetSelfModuleHandle();

    if ((!bar.hTrayIconsWnd || !IsWindow(bar.hTrayIconsWnd)) && bar.hSecTray && IsWindow(bar.hSecTray)) {
        bar.hTrayIconsWnd = CreateWindowExW(
            0,
            kTrayIconsClass,
            L"",
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
            0, 0, 0, 0,
            bar.hSecTray,
            nullptr,
            hMod,
            nullptr);
        if (bar.hTrayIconsWnd) {
            bar.hTrayTooltip = CreateWindowExW(
                WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                TOOLTIPS_CLASSW,
                nullptr,
                WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX,
                CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                bar.hTrayIconsWnd,
                nullptr,
                hMod,
                nullptr);
            if (bar.hTrayTooltip) {
                SendMessageW(bar.hTrayTooltip, TTM_SETMAXTIPWIDTH, 0, 360);
                SendMessageW(bar.hTrayTooltip, TTM_ACTIVATE, TRUE, 0);
            }
        }
    }

    if ((!bar.hActionCenterWnd || !IsWindow(bar.hActionCenterWnd)) && bar.hSecTray && IsWindow(bar.hSecTray)) {
        bar.hActionCenterWnd = CreateWindowExW(
            0,
            kActionCenterClass,
            L"",
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
            0, 0, 0, 0,
            bar.hSecTray,
            nullptr,
            hMod,
            nullptr);
        if (bar.hActionCenterWnd) {
            bar.hActionTooltip = CreateWindowExW(
                WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                TOOLTIPS_CLASSW,
                nullptr,
                WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX,
                CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                bar.hActionCenterWnd,
                nullptr,
                hMod,
                nullptr);
            if (bar.hActionTooltip) {
                SendMessageW(bar.hActionTooltip, TTM_SETMAXTIPWIDTH, 0, 360);
                SendMessageW(bar.hActionTooltip, TTM_ACTIVATE, TRUE, 0);
            }
        }
    }
}

inline void DestroyChildControlsForBar(SecondaryBarState& bar) {
    if (bar.hTrayTooltip && IsWindow(bar.hTrayTooltip)) {
        DestroyWindow(bar.hTrayTooltip);
    }
    bar.hTrayTooltip = nullptr;
    bar.syncedTrayTooltips.clear();
    bar.syncedTrayToolRects.clear();

    if (bar.hTrayIconsWnd && IsWindow(bar.hTrayIconsWnd)) {
        DestroyWindow(bar.hTrayIconsWnd);
    }
    bar.hTrayIconsWnd = nullptr;

    if (bar.hActionTooltip && IsWindow(bar.hActionTooltip)) {
        DestroyWindow(bar.hActionTooltip);
    }
    bar.hActionTooltip = nullptr;
    bar.syncedActionTooltips.clear();
    bar.syncedActionToolRects.clear();

    if (bar.hActionCenterWnd && IsWindow(bar.hActionCenterWnd)) {
        DestroyWindow(bar.hActionCenterWnd);
    }
    bar.hActionCenterWnd = nullptr;

    bar.traySlots.clear();
    bar.hotTrayIdx = -1;
    bar.pressedTrayIdx = -1;
    bar.trackingTrayMouse = false;
    bar.hotActionZone = -1;
    bar.pressedActionZone = -1;
    bar.trackingActionMouse = false;
}

inline void EnsureBarChildrenAndSubclasses(SecondaryBarState& bar) {
    if (!g_unsubclassSelfMsg) {
        g_unsubclassSelfMsg = RegisterWindowMessageW(L"EDM_CloneUnsubclassSelf");
    }
    if (!bar.hWorkerW || !IsWindow(bar.hWorkerW)) {
        bar.hWorkerW = FindSecondaryWorkerW(bar.hSecTray);
        bar.workerWSubclassed = false;
    }
    if (!bar.hClockBtn || !IsWindow(bar.hClockBtn)) {
        bar.hClockBtn = FindWindowExW(bar.hSecTray, nullptr, L"ClockButton", nullptr);
        bar.clockSubclassed = false;
    }

    if (!bar.secTraySubclassed && bar.hSecTray && IsWindow(bar.hSecTray)) {
        bar.secTraySubclassed = SetWindowSubclass(
            bar.hSecTray, SecTraySubclassProc, kSecTraySubclassId, 0) != FALSE;
    }
    if (!bar.workerWSubclassed && bar.hWorkerW && IsWindow(bar.hWorkerW)) {
        bar.workerWSubclassed = SetWindowSubclass(
            bar.hWorkerW, WorkerWSubclassProc, kWorkerWSubclassId, reinterpret_cast<DWORD_PTR>(bar.hSecTray)) != FALSE;
    }
    if (!bar.clockSubclassed && bar.hClockBtn && IsWindow(bar.hClockBtn)) {
        bar.clockSubclassed = SetWindowSubclass(
            bar.hClockBtn, ClockSubclassProc, kClockSubclassId, reinterpret_cast<DWORD_PTR>(bar.hSecTray)) != FALSE;
    }
}

inline void RemoveBarSubclasses(SecondaryBarState& bar, bool restoreNative) {
    if (bar.secTraySubclassed && bar.hSecTray && IsWindow(bar.hSecTray)) {
        RemoveWindowSubclass(bar.hSecTray, SecTraySubclassProc, kSecTraySubclassId);
    }
    bar.secTraySubclassed = false;

    if (bar.workerWSubclassed && bar.hWorkerW && IsWindow(bar.hWorkerW)) {
        RemoveWindowSubclass(bar.hWorkerW, WorkerWSubclassProc, kWorkerWSubclassId);
    }
    bar.workerWSubclassed = false;

    if (bar.clockSubclassed && bar.hClockBtn && IsWindow(bar.hClockBtn)) {
        RemoveWindowSubclass(bar.hClockBtn, ClockSubclassProc, kClockSubclassId);
    }
    bar.clockSubclassed = false;

    if (restoreNative && bar.hSecTray && IsWindow(bar.hSecTray)) {
        RECT rcSec{};
        if (GetWindowRect(bar.hSecTray, &rcSec)) {
            const int secW = rcSec.right - rcSec.left;
            const int secH = rcSec.bottom - rcSec.top;
            if (secW > secH) {
                int clockW = 0;
                if (bar.hClockBtn && IsWindow(bar.hClockBtn)) {
                    ShowWindow(bar.hClockBtn, SW_SHOW);
                    RECT rcClock{};
                    if (GetWindowRect(bar.hClockBtn, &rcClock)) {
                        clockW = std::max<int>(0, rcClock.right - rcClock.left);
                        MapWindowPoints(HWND_DESKTOP, bar.hSecTray, reinterpret_cast<LPPOINT>(&rcClock), 2);
                        SetWindowPos(
                            bar.hClockBtn, nullptr,
                            secW - clockW, rcClock.top, clockW, rcClock.bottom - rcClock.top,
                            SWP_NOZORDER | SWP_NOACTIVATE);
                    }
                }
                if (bar.hWorkerW && IsWindow(bar.hWorkerW)) {
                    RECT rcWorker{};
                    if (GetWindowRect(bar.hWorkerW, &rcWorker)) {
                        MapWindowPoints(HWND_DESKTOP, bar.hSecTray, reinterpret_cast<LPPOINT>(&rcWorker), 2);
                        const int workerLeft = (bar.lastWorkerNaturalLeft > 0)
                            ? bar.lastWorkerNaturalLeft
                            : std::max<int>(0, rcWorker.left);
                        const int restoredW = std::max<int>(0, secW - workerLeft - clockW);
                        SetWindowPos(
                            bar.hWorkerW, nullptr,
                            workerLeft, rcWorker.top, restoredW, rcWorker.bottom - rcWorker.top,
                            SWP_NOZORDER | SWP_NOACTIVATE);
                    }
                }
            }
            SetWindowPos(bar.hSecTray, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
    }
}

inline bool ComputeNativeLayoutForBar(
    SecondaryBarState& bar,
    HWND hPrimaryTray,
    const Settings& settings,
    const std::vector<TraySlot>& primarySlots,
    const std::wstring& actionTip,
    int actionBtnW,
    bool actionHasUnread,
    bool actionQuietHours,
    geom::SecondaryNativeLayout* outLayout,
    RECT* outSecRect,
    int* outSecHeight) {
    if (!bar.hSecTray || !IsWindow(bar.hSecTray)) {
        return false;
    }

    RECT rcSec{};
    if (!GetWindowRect(bar.hSecTray, &rcSec)) {
        return false;
    }
    const int secW = rcSec.right - rcSec.left;
    const int secH = rcSec.bottom - rcSec.top;
    if (secW <= secH || secW <= 0 || secH <= 0) {
        return false;
    }

    const UINT secDpi = GetWindowDpiSafe(bar.hSecTray);

    // Preserve WorkerW's native left edge (so native Start, Search, and Task View stay 100% intact).
    int workerLeft = bar.lastWorkerNaturalLeft;
    if (bar.hWorkerW && IsWindow(bar.hWorkerW)) {
        RECT rcWorker{};
        if (GetWindowRect(bar.hWorkerW, &rcWorker)) {
            MapWindowPoints(HWND_DESKTOP, bar.hSecTray, reinterpret_cast<LPPOINT>(&rcWorker), 2);
            if (rcWorker.left >= 0) {
                workerLeft = rcWorker.left;
                bar.lastWorkerNaturalLeft = workerLeft;
            }
        }
    }

    // Never hide ClockButton — read its live width so custom clock mods work intact.
    int clockW = bar.lastClockNaturalW;
    if (bar.hClockBtn && IsWindow(bar.hClockBtn) && IsWindowVisible(bar.hClockBtn)) {
        RECT rcClock{};
        if (GetWindowRect(bar.hClockBtn, &rcClock) && (rcClock.right > rcClock.left)) {
            clockW = rcClock.right - rcClock.left;
            bar.lastClockNaturalW = clockW;
        }
    }

    int desiredTrayIconsW = 0;
    if (settings.cloneSystemTray && hPrimaryTray && !primarySlots.empty()) {
        const int chevronW = MulDiv(24, static_cast<int>(secDpi), 96);
        const int iconW = MulDiv(24, static_cast<int>(secDpi), 96);
        const int padEnd = MulDiv(4, static_cast<int>(secDpi), 96);
        for (const auto& s : primarySlots) {
            desiredTrayIconsW += s.isChevron ? chevronW : iconW;
        }
        desiredTrayIconsW += padEnd;
    }

    int desiredActionAreaW = 0;
    if (settings.showActionCenterOnSecondary) {
        const int showDesktopW = MulDiv(8, static_cast<int>(secDpi), 96);
        desiredActionAreaW = actionBtnW + showDesktopW;
    }

    bar.traySlots = primarySlots;
    bar.actionCenterTooltip = actionTip;
    bar.actionCenterHasUnread = actionHasUnread;
    bar.actionCenterQuietHours = actionQuietHours;

    *outLayout = geom::ComputeSecondaryNativeLayout(
        secW, workerLeft, clockW, desiredTrayIconsW, desiredActionAreaW, 120);
    bar.lastLayout = *outLayout;
    *outSecRect = rcSec;
    *outSecHeight = secH;
    return true;
}

inline void ApplyLayoutToBar(
    SecondaryBarState& bar,
    const geom::SecondaryNativeLayout& layout,
    const RECT& rcSec,
    int secH) {
    const UINT secDpi = GetWindowDpiSafe(bar.hSecTray);

    // 1. Action Center + Show Desktop native WS_CHILD on the far right
    if (bar.hActionCenterWnd && IsWindow(bar.hActionCenterWnd)) {
        if (layout.actionAreaW > 0) {
            const int showDesktopW = std::min<int>(
                layout.actionAreaW, MulDiv(8, static_cast<int>(secDpi), 96));
            const int btnW = std::max<int>(0, layout.actionAreaW - showDesktopW);
            bar.actionBtnClientRect = {0, 0, btnW, secH};
            bar.showDesktopClientRect = {btnW, 0, layout.actionAreaW, secH};
            bar.actionBtnScreenRect = {
                rcSec.left + layout.actionAreaX,
                rcSec.top,
                rcSec.left + layout.actionAreaX + btnW,
                rcSec.bottom};

            SetWindowPos(
                bar.hActionCenterWnd,
                HWND_TOP,
                layout.actionAreaX,
                0,
                layout.actionAreaW,
                secH,
                SWP_NOACTIVATE | SWP_SHOWWINDOW);

            std::vector<RECT> rects;
            std::vector<std::wstring> tips;
            if (btnW > 0) {
                rects.push_back(bar.actionBtnClientRect);
                tips.push_back(bar.actionCenterTooltip);
            }
            if (showDesktopW > 0) {
                rects.push_back(bar.showDesktopClientRect);
                tips.push_back(L"Mostrar \u00E1rea de trabalho");
            }
            SyncTooltipControl(
                bar.hActionTooltip, bar.hActionCenterWnd,
                rects, tips, bar.syncedActionToolRects, bar.syncedActionTooltips);
        } else {
            SetRectEmpty(&bar.actionBtnClientRect);
            SetRectEmpty(&bar.showDesktopClientRect);
            SetRectEmpty(&bar.actionBtnScreenRect);
            if (IsWindowVisible(bar.hActionCenterWnd)) {
                ShowWindow(bar.hActionCenterWnd, SW_HIDE);
            }
        }
    }

    // 2. Native ClockButton: keep visible, shift left by actionAreaW
    if (bar.hClockBtn && IsWindow(bar.hClockBtn)) {
        if (!IsWindowVisible(bar.hClockBtn)) {
            ShowWindow(bar.hClockBtn, SW_SHOW);
        }
        RECT rcClock{};
        if (GetWindowRect(bar.hClockBtn, &rcClock)) {
            MapWindowPoints(HWND_DESKTOP, bar.hSecTray, reinterpret_cast<LPPOINT>(&rcClock), 2);
            const int curW = rcClock.right - rcClock.left;
            const int curH = rcClock.bottom - rcClock.top;
            if (rcClock.left != layout.clockX || curW != layout.clockW) {
                SetWindowPos(
                    bar.hClockBtn,
                    nullptr,
                    layout.clockX,
                    rcClock.top,
                    layout.clockW > 0 ? layout.clockW : curW,
                    curH,
                    SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
    }

    // 3. Tray Icons + Overflow Chevron WS_CHILD to the left of ClockButton
    if (bar.hTrayIconsWnd && IsWindow(bar.hTrayIconsWnd)) {
        if (layout.trayIconsW > 0 && !bar.traySlots.empty()) {
            const int chevronW = MulDiv(24, static_cast<int>(secDpi), 96);
            const int iconW = MulDiv(24, static_cast<int>(secDpi), 96);

            int totalDesired = 0;
            for (const auto& s : bar.traySlots) {
                totalDesired += s.isChevron ? chevronW : iconW;
            }
            const bool shrinkSlots = (totalDesired > layout.trayIconsW && !bar.traySlots.empty());
            const int slotFallbackW = shrinkSlots
                ? std::max<int>(12, layout.trayIconsW / static_cast<int>(bar.traySlots.size()))
                : iconW;

            int x = 0;
            std::vector<RECT> tipRects;
            std::vector<std::wstring> tipTexts;
            tipRects.reserve(bar.traySlots.size());
            tipTexts.reserve(bar.traySlots.size());

            for (auto& slot : bar.traySlots) {
                int w = shrinkSlots ? slotFallbackW : (slot.isChevron ? chevronW : iconW);
                if (x + w > layout.trayIconsW) {
                    w = std::max<int>(0, layout.trayIconsW - x);
                }
                slot.secClientRect = {x, 0, x + w, secH};
                slot.secScreenRect = {
                    rcSec.left + layout.trayIconsX + x,
                    rcSec.top,
                    rcSec.left + layout.trayIconsX + x + w,
                    rcSec.bottom};
                x += w;
                tipRects.push_back(slot.secClientRect);
                tipTexts.push_back(slot.tooltip);
            }

            SetWindowPos(
                bar.hTrayIconsWnd,
                HWND_TOP,
                layout.trayIconsX,
                0,
                layout.trayIconsW,
                secH,
                SWP_NOACTIVATE | SWP_SHOWWINDOW);

            SyncTooltipControl(
                bar.hTrayTooltip, bar.hTrayIconsWnd,
                tipRects, tipTexts, bar.syncedTrayToolRects, bar.syncedTrayTooltips);
        } else {
            bar.traySlots.clear();
            if (IsWindowVisible(bar.hTrayIconsWnd)) {
                ShowWindow(bar.hTrayIconsWnd, SW_HIDE);
            }
        }
    }

    // 4. Shrink only WorkerW's right edge while keeping Start/Search/Task View untouched on the left
    if (bar.hWorkerW && IsWindow(bar.hWorkerW)) {
        RECT rcWorker{};
        if (GetWindowRect(bar.hWorkerW, &rcWorker)) {
            MapWindowPoints(HWND_DESKTOP, bar.hSecTray, reinterpret_cast<LPPOINT>(&rcWorker), 2);
            if (rcWorker.left != layout.workerX || (rcWorker.right - rcWorker.left) != layout.workerW) {
                SetWindowPos(
                    bar.hWorkerW,
                    nullptr,
                    layout.workerX,
                    rcWorker.top,
                    layout.workerW,
                    rcWorker.bottom - rcWorker.top,
                    SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
    }
}

inline void SyncMonitorLayout() {
    if (g_inSyncLayout) {
        return;
    }
    g_inSyncLayout = true;

    const Settings settings = GetSettingsCopy();
    const bool unloading = g_unloading.load(std::memory_order_relaxed);
    g_cloneEnabledFast.store(!unloading && settings.enableSecondaryTaskbarClone, std::memory_order_relaxed);

    if (unloading || !settings.enableSecondaryTaskbarClone) {
        for (auto& [hSecTray, bar] : g_bars) {
            DestroyChildControlsForBar(bar);
            RemoveBarSubclasses(bar, true);
        }
        g_bars.clear();
        PublishSnapshots(settings);
        g_inSyncLayout = false;
        return;
    }

    HWND hPrimaryTray = FindPrimaryTrayWnd();
    if (!hPrimaryTray) {
        for (auto& [hSecTray, bar] : g_bars) {
            if (bar.hTrayIconsWnd && IsWindowVisible(bar.hTrayIconsWnd)) ShowWindow(bar.hTrayIconsWnd, SW_HIDE);
            if (bar.hActionCenterWnd && IsWindowVisible(bar.hActionCenterWnd)) ShowWindow(bar.hActionCenterWnd, SW_HIDE);
        }
        PublishSnapshots(settings);
        g_inSyncLayout = false;
        return;
    }

    g_lastPrimaryMon = MonitorFromWindow(hPrimaryTray, MONITOR_DEFAULTTOPRIMARY);
    std::vector<HWND> liveSecTrays = EnumSecondaryTaskbars();

    for (auto it = g_bars.begin(); it != g_bars.end();) {
        if (!IsWindow(it->first) ||
            std::find(liveSecTrays.begin(), liveSecTrays.end(), it->first) == liveSecTrays.end()) {
            DestroyChildControlsForBar(it->second);
            RemoveBarSubclasses(it->second, false);
            it = g_bars.erase(it);
        } else {
            ++it;
        }
    }

    std::vector<TraySlot> primarySlots;
    if (settings.cloneSystemTray) {
        CollectPrimaryTrayIcons(hPrimaryTray, primarySlots);
    }

    for (HWND hSecTray : liveSecTrays) {
        auto& bar = g_bars[hSecTray];
        bar.hSecTray = hSecTray;
        bar.monitor = MonitorFromWindow(hSecTray, MONITOR_DEFAULTTONEAREST);

        RECT rcSec{};
        if (!GetWindowRect(hSecTray, &rcSec)) {
            continue;
        }
        const int secW = rcSec.right - rcSec.left;
        const int secH = rcSec.bottom - rcSec.top;
        if (secW <= secH) {
            DestroyChildControlsForBar(bar);
            RemoveBarSubclasses(bar, true);
            continue;
        }

        EnsureBarChildrenAndSubclasses(bar);
        EnsureChildControlsForBar(bar);

        std::wstring actionTip;
        int actionBtnW = 0;
        bool actionUnread = false;
        bool actionQuiet = false;
        if (settings.showActionCenterOnSecondary) {
            ReadPrimaryActionCenterState(
                hPrimaryTray, GetWindowDpiSafe(hSecTray),
                &actionTip, &actionBtnW, &actionUnread, &actionQuiet);
        }

        geom::SecondaryNativeLayout layout{};
        RECT secRect{};
        int heightPx = secH;
        if (ComputeNativeLayoutForBar(
                bar, hPrimaryTray, settings, primarySlots,
                actionTip, actionBtnW, actionUnread, actionQuiet,
                &layout, &secRect, &heightPx)) {
            ApplyLayoutToBar(bar, layout, secRect, heightPx);
            if (bar.hTrayIconsWnd && IsWindowVisible(bar.hTrayIconsWnd)) {
                InvalidateRect(bar.hTrayIconsWnd, nullptr, FALSE);
            }
            if (bar.hActionCenterWnd && IsWindowVisible(bar.hActionCenterWnd)) {
                InvalidateRect(bar.hActionCenterWnd, nullptr, FALSE);
            }
        }
    }

    PublishSnapshots(settings);
    g_inSyncLayout = false;
}

// ============================================================================
// Native Alpha-Aware Painting Helpers (Segoe MDL2 Assets + Live HICONs)
// ============================================================================
inline HBITMAP CreateTopDown32BppDib(int w, int h, void** outBits) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    return CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, outBits, nullptr, 0);
}

inline void FillAlphaRect(HDC hdcDest, const RECT& rc, BYTE r, BYTE g, BYTE b, BYTE a) {
    const int w = rc.right - rc.left;
    const int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0 || a == 0) return;

    void* bits = nullptr;
    HBITMAP hbm = CreateTopDown32BppDib(1, 1, &bits);
    if (!hbm || !bits) {
        if (hbm) DeleteObject(hbm);
        return;
    }

    const BYTE pr = static_cast<BYTE>((static_cast<UINT>(r) * a) / 255);
    const BYTE pg = static_cast<BYTE>((static_cast<UINT>(g) * a) / 255);
    const BYTE pb = static_cast<BYTE>((static_cast<UINT>(b) * a) / 255);
    *static_cast<uint32_t*>(bits) =
        (static_cast<uint32_t>(a) << 24) |
        (static_cast<uint32_t>(pr) << 16) |
        (static_cast<uint32_t>(pg) << 8) |
        static_cast<uint32_t>(pb);

    HDC hdcSrc = CreateCompatibleDC(hdcDest);
    HGDIOBJ oldBm = SelectObject(hdcSrc, hbm);
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    AlphaBlend(hdcDest, rc.left, rc.top, w, h, hdcSrc, 0, 0, 1, 1, bf);
    SelectObject(hdcSrc, oldBm);
    DeleteDC(hdcSrc);
    DeleteObject(hbm);
}

inline void DrawCompositedGlyph(
    HWND hWnd,
    HDC hdcMem,
    const RECT& rc,
    PCWSTR glyph,
    int fontPx,
    COLORREF color,
    UINT dtFlags = DT_CENTER | DT_VCENTER | DT_SINGLELINE) {
    HFONT hFont = CreateFontW(
        -std::max<int>(8, fontPx), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe MDL2 Assets");
    HGDIOBJ oldFont = hFont ? SelectObject(hdcMem, hFont) : nullptr;

    RECT rcCopy = rc;
    HTHEME hTheme = OpenThemeData(hWnd, L"TEXTSTYLE");
    if (hTheme) {
        DTTOPTS opts{};
        opts.dwSize = sizeof(opts);
        opts.dwFlags = DTT_COMPOSITED | DTT_TEXTCOLOR;
        opts.crText = color;
        DrawThemeTextEx(hTheme, hdcMem, 0, 0, glyph, -1, dtFlags, &rcCopy, &opts);
        CloseThemeData(hTheme);
    } else {
        SetBkMode(hdcMem, TRANSPARENT);
        SetTextColor(hdcMem, color);
        DrawTextW(hdcMem, glyph, -1, &rcCopy, dtFlags);
    }

    if (oldFont) SelectObject(hdcMem, oldFont);
    if (hFont) DeleteObject(hFont);
}

inline void DrawTrayIconComposited(HDC hdcDest, HIMAGELIST himl, int iBitmap, int x, int y, int iconPx) {
    if (!himl || iBitmap < 0 || iconPx <= 0) return;

    HICON hIcon = ImageList_GetIcon(himl, iBitmap, ILD_TRANSPARENT);
    if (!hIcon) return;

    void* colorBits = nullptr;
    HBITMAP hbmColor = CreateTopDown32BppDib(iconPx, iconPx, &colorBits);
    if (!hbmColor || !colorBits) {
        if (hbmColor) DeleteObject(hbmColor);
        DestroyIcon(hIcon);
        return;
    }

    const size_t pxCount = static_cast<size_t>(iconPx) * static_cast<size_t>(iconPx);
    std::memset(colorBits, 0, pxCount * 4);

    HDC hdcIcon = CreateCompatibleDC(hdcDest);
    HGDIOBJ oldColor = SelectObject(hdcIcon, hbmColor);
    DrawIconEx(hdcIcon, 0, 0, hIcon, iconPx, iconPx, 0, nullptr, DI_NORMAL);

    auto* pixels = static_cast<uint32_t*>(colorBits);
    bool hasAlpha = false;
    for (size_t i = 0; i < pxCount; ++i) {
        if ((pixels[i] >> 24) != 0) {
            hasAlpha = true;
            break;
        }
    }

    if (hasAlpha) {
        // Clamp RGB <= A for valid premultiplied ARGB
        for (size_t i = 0; i < pxCount; ++i) {
            uint32_t px = pixels[i];
            uint32_t a = (px >> 24) & 0xFFu;
            uint32_t r = std::min<uint32_t>((px >> 16) & 0xFFu, a);
            uint32_t g = std::min<uint32_t>((px >> 8) & 0xFFu, a);
            uint32_t b = std::min<uint32_t>(px & 0xFFu, a);
            pixels[i] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    } else {
        // Legacy non-32bpp icon: derive crisp 0/255 alpha from DI_MASK
        void* maskBits = nullptr;
        HBITMAP hbmMask = CreateTopDown32BppDib(iconPx, iconPx, &maskBits);
        if (hbmMask && maskBits) {
            std::memset(maskBits, 0, pxCount * 4);
            HDC hdcMask = CreateCompatibleDC(hdcDest);
            HGDIOBJ oldMask = SelectObject(hdcMask, hbmMask);
            DrawIconEx(hdcMask, 0, 0, hIcon, iconPx, iconPx, 0, nullptr, DI_MASK);
            auto* mpx = static_cast<const uint32_t*>(maskBits);
            for (size_t i = 0; i < pxCount; ++i) {
                const bool opaque = ((mpx[i] & 0x00FFFFFFu) == 0);
                if (opaque) {
                    pixels[i] = (pixels[i] & 0x00FFFFFFu) | 0xFF000000u;
                } else {
                    pixels[i] = 0;
                }
            }
            SelectObject(hdcMask, oldMask);
            DeleteDC(hdcMask);
            DeleteObject(hbmMask);
        }
    }

    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    AlphaBlend(hdcDest, x, y, iconPx, iconPx, hdcIcon, 0, 0, iconPx, iconPx, bf);

    SelectObject(hdcIcon, oldColor);
    DeleteDC(hdcIcon);
    DeleteObject(hbmColor);
    DestroyIcon(hIcon);
}

// ============================================================================
// Overflow & Zero-Warp Tray Dispatch Helpers
// ============================================================================
inline bool BridgeGetMirrorRectForMonitor(HMONITOR mon, bool isSearch, RECT* outRect);

inline bool ComputeOverflowRectForMonitor(
    const RECT& reqRect,
    HMONITOR currentMon,
    HMONITOR targetMon,
    const RECT* anchorRect,
    RECT* outRect) {
    if (!currentMon || !targetMon || !outRect) {
        return false;
    }
    MONITORINFO dstMi{};
    dstMi.cbSize = sizeof(dstMi);
    if (!GetMonitorInfoW(targetMon, &dstMi)) {
        return false;
    }

    RECT dstRect = reqRect;
    if (currentMon != targetMon) {
        MONITORINFO srcMi{};
        srcMi.cbSize = sizeof(srcMi);
        if (!GetMonitorInfoW(currentMon, &srcMi)) {
            return false;
        }
        UINT srcDpiX = 96, srcDpiY = 96, dstDpiX = 96, dstDpiY = 96;
        shared::GetMonitorEffectiveDpi(currentMon, &srcDpiX, &srcDpiY);
        shared::GetMonitorEffectiveDpi(targetMon, &dstDpiX, &dstDpiY);

        dstRect = geom::ComputeFlyoutRect(
            reqRect, srcMi.rcWork, srcDpiX, srcDpiY,
            dstMi.rcWork, dstDpiX, dstDpiY, false, false);
    }

    RECT refRect{};
    bool hasRef = (anchorRect && (anchorRect->right > anchorRect->left));
    if (hasRef) {
        refRect = *anchorRect;
    } else {
        hasRef = BridgeGetMirrorRectForMonitor(targetMon, false, &refRect);
    }

    if (hasRef) {
        const int w = std::max<int>(1, dstRect.right - dstRect.left);
        const int h = std::max<int>(1, dstRect.bottom - dstRect.top);
        const int centerX = (refRect.left + refRect.right) / 2;
        dstRect.left = centerX - (w / 2);
        if (refRect.top >= dstMi.rcWork.bottom - 8) {
            dstRect.bottom = dstMi.rcWork.bottom - 4;
            dstRect.top = std::max<int>(dstMi.rcWork.top, dstRect.bottom - h);
            dstRect.bottom = dstRect.top + h;
        } else if (refRect.bottom <= dstMi.rcWork.top + 8) {
            dstRect.top = dstMi.rcWork.top + 4;
            dstRect.bottom = std::min<int>(dstMi.rcWork.bottom, dstRect.top + h);
        }
        dstRect.left = std::clamp<int>(
            dstRect.left, dstMi.rcWork.left, std::max<int>(dstMi.rcWork.left, dstMi.rcWork.right - w));
        dstRect.right = dstRect.left + w;
    }

    *outRect = dstRect;
    return true;
}

inline int HitTestTraySlot(const SecondaryBarState& bar, POINT ptClient) {
    for (size_t i = 0; i < bar.traySlots.size(); ++i) {
        if (PtInRect(&bar.traySlots[i].secClientRect, ptClient)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

inline int HitTestActionZone(const SecondaryBarState& bar, POINT ptClient) {
    if (PtInRect(&bar.actionBtnClientRect, ptClient)) return 0;
    if (PtInRect(&bar.showDesktopClientRect, ptClient)) return 1;
    return -1;
}

inline void DispatchToolbarSlotClick(
    const TraySlot& slot,
    HMONITOR hSecMon,
    UINT downMsg,
    UINT upMsg,
    WPARAM downWp,
    WPARAM upWp,
    POINT realCursorPt,
    bool isDblClick) {
    if (!slot.hSrcToolbar || !IsWindow(slot.hSrcToolbar)) {
        return;
    }

    int liveIdx = slot.srcBtnIndex;
    if (slot.cmdId != 0) {
        int mapped = static_cast<int>(SendMessageW(slot.hSrcToolbar, TB_COMMANDTOINDEX, static_cast<WPARAM>(slot.cmdId), 0));
        if (mapped >= 0) {
            liveIdx = mapped;
        }
    }

    RECT freshClient = slot.srcClientRect;
    if (liveIdx >= 0) {
        RECT r{};
        if (SendMessageW(slot.hSrcToolbar, TB_GETITEMRECT, liveIdx, reinterpret_cast<LPARAM>(&r)) &&
            r.right > r.left && r.bottom > r.top) {
            freshClient = r;
        }
    }

    RECT freshPriScreen = freshClient;
    MapWindowPoints(slot.hSrcToolbar, HWND_DESKTOP, reinterpret_cast<LPPOINT>(&freshPriScreen), 2);

    const POINT ptItemCenter{
        (freshClient.left + freshClient.right) / 2,
        (freshClient.top + freshClient.bottom) / 2};
    const LPARAM childLp = MAKELPARAM(ptItemCenter.x, ptItemCenter.y);

    {
        AcquireSRWLockExclusive(&g_snapshotLock);
        g_lastTrayClick = LastTrayClickContext{
            hSecMon, slot.secScreenRect, freshPriScreen, realCursorPt, GetTickCount64()};
        ReleaseSRWLockExclusive(&g_snapshotLock);
    }

    shared::SetSharedFlyoutTarget(hSecMon, &slot.secScreenRect, shared::FK_TrayFlyout);
    flyouts::NoteExplorerFlyoutTarget(hSecMon, &slot.secScreenRect, shared::FK_TrayFlyout);

    const Settings settings = GetSettingsCopy();
    if (settings.launchFromStartSearchOnActiveMonitor) {
        isolation::ArmShellLaunchMonitor(hSecMon, 10000);
    }

    if (!g_pTrayNotify) {
        HWND hPrimaryTray = FindPrimaryTrayWnd();
        if (HWND hPriNotify = hPrimaryTray ? FindWindowExW(hPrimaryTray, nullptr, L"TrayNotifyWnd", nullptr) : nullptr) {
            SendMessageW(hPriNotify, WM_NULL, 0, 0);
        }
    }

    AllowSetForegroundWindow(ASFW_ANY);

    t_inSecondaryTrayDispatch = true;
    t_secondaryClickMon = hSecMon;
    t_secondaryClickScreenPt = realCursorPt;
    t_secondaryBtnScreenRect = slot.secScreenRect;
    t_primaryBtnScreenRect = freshPriScreen;
    t_toolbarMouseEventSeen = false;

    if (isDblClick) {
        SendMessageW(slot.hSrcToolbar, downMsg, downWp, childLp);
        if (GetCapture() == slot.hSrcToolbar) ReleaseCapture();
        if (upMsg) {
            SendMessageW(slot.hSrcToolbar, upMsg, upWp, childLp);
        }
    } else {
        SendMessageW(slot.hSrcToolbar, downMsg, downWp, childLp);
        if (GetCapture() == slot.hSrcToolbar) ReleaseCapture();
        SendMessageW(slot.hSrcToolbar, upMsg, upWp, childLp);
    }

    if (!t_toolbarMouseEventSeen && g_pTrayNotify && CTrayNotify_OnToolbarMouseEvent_Orig) {
        CTrayNotify_OnToolbarMouseEvent_Orig(g_pTrayNotify, slot.hSrcToolbar, downMsg, downWp, childLp);
        if (upMsg) {
            CTrayNotify_OnToolbarMouseEvent_Orig(g_pTrayNotify, slot.hSrcToolbar, upMsg, upWp, childLp);
        }
    }

    t_inSecondaryTrayDispatch = false;
    t_secondaryClickMon = nullptr;
    SetRectEmpty(&t_secondaryBtnScreenRect);
    SetRectEmpty(&t_primaryBtnScreenRect);

    Wh_Log(L"[sec_tray] Zero-warp tray click cmd=%d down=0x%X up=0x%X mon=%p sec=(%d,%d)-(%d,%d) seen=%d",
           slot.cmdId, downMsg, upMsg, reinterpret_cast<void*>(hSecMon),
           slot.secScreenRect.left, slot.secScreenRect.top,
           slot.secScreenRect.right, slot.secScreenRect.bottom,
           t_toolbarMouseEventSeen ? 1 : 0);
}

inline void TriggerOverflowFromChevron(const TraySlot& slot, HMONITOR hSecMon) {
    shared::SetSharedFlyoutTarget(hSecMon, &slot.secScreenRect, shared::FK_Overflow);
    flyouts::NoteExplorerFlyoutTarget(hSecMon, &slot.secScreenRect, shared::FK_Overflow);

    {
        AcquireSRWLockExclusive(&g_snapshotLock);
        g_overflowTargetMon = hSecMon;
        g_overflowAnchorRect = slot.secScreenRect;
        g_overflowClickTick = GetTickCount64();
        ReleaseSRWLockExclusive(&g_snapshotLock);
    }

    HWND hPrimaryTray = FindPrimaryTrayWnd();
    HWND hPriNotify = hPrimaryTray ? FindWindowExW(hPrimaryTray, nullptr, L"TrayNotifyWnd", nullptr) : nullptr;
    HWND hChevron = (slot.hSrcChevron && IsWindow(slot.hSrcChevron))
        ? slot.hSrcChevron
        : (hPriNotify ? FindWindowExW(hPriNotify, nullptr, L"Button", nullptr) : nullptr);

    if (hPriNotify && hChevron) {
        AllowSetForegroundWindow(ASFW_ANY);
        PostMessageW(
            hPriNotify, WM_COMMAND,
            MAKEWPARAM(GetDlgCtrlID(hChevron), BN_CLICKED),
            reinterpret_cast<LPARAM>(hChevron));
        Wh_Log(L"[sec_tray] Overflow BN_CLICKED posted on mon=%p anchor=(%d,%d)-(%d,%d)",
               reinterpret_cast<void*>(hSecMon),
               slot.secScreenRect.left, slot.secScreenRect.top,
               slot.secScreenRect.right, slot.secScreenRect.bottom);
    }
}

inline void SendWinKeyCombo(WORD vk, bool withAlt = false) {
    AllowSetForegroundWindow(ASFW_ANY);

    INPUT inputs[6]{};
    UINT n = 0;

    auto pushKey = [&](WORD k, DWORD flags) {
        inputs[n].type = INPUT_KEYBOARD;
        inputs[n].ki.wVk = k;
        inputs[n].ki.dwFlags = flags;
        inputs[n].ki.dwExtraInfo = 0x45444D32ULL;
        ++n;
    };

    pushKey(VK_LWIN, 0);
    if (withAlt) pushKey(VK_LMENU, 0);
    pushKey(vk, 0);
    pushKey(vk, KEYEVENTF_KEYUP);
    if (withAlt) pushKey(VK_LMENU, KEYEVENTF_KEYUP);
    pushKey(VK_LWIN, KEYEVENTF_KEYUP);

    SendInput(n, inputs, sizeof(INPUT));
}

inline void TriggerActionCenterFromBar(const SecondaryBarState& bar, HMONITOR hSecMon, bool rightClick, POINT cursorPt) {
    shared::SetSharedFlyoutTarget(hSecMon, &bar.actionBtnScreenRect, shared::FK_ActionCenter);
    flyouts::NoteExplorerFlyoutTarget(hSecMon, &bar.actionBtnScreenRect, shared::FK_ActionCenter);

    HWND hPrimaryTray = FindPrimaryTrayWnd();
    HWND hPriBtn = FindPrimaryActionCenterButton(hPrimaryTray);

    if (rightClick) {
        if (hPriBtn) {
            PostMessageW(hPriBtn, WM_CONTEXTMENU, reinterpret_cast<WPARAM>(hPriBtn),
                         MAKELPARAM(cursorPt.x, cursorPt.y));
        }
        return;
    }

    AllowSetForegroundWindow(ASFW_ANY);
    if (hPriBtn) {
        RECT rc{};
        GetClientRect(hPriBtn, &rc);
        LPARAM centerLp = MAKELPARAM((rc.left + rc.right) / 2, (rc.top + rc.bottom) / 2);
        SendMessageW(hPriBtn, WM_LBUTTONDOWN, MK_LBUTTON, centerLp);
        if (GetCapture() == hPriBtn) ReleaseCapture();
        SendMessageW(hPriBtn, WM_LBUTTONUP, 0, centerLp);
        Wh_Log(L"[sec_tray] Action Center clicked on mon=%p via hPriBtn=%p",
               reinterpret_cast<void*>(hSecMon), reinterpret_cast<void*>(hPriBtn));
    } else if (g_msgWnd && IsWindow(g_msgWnd)) {
        PostMessageW(g_msgWnd, kMsgTriggerWinA, 0, 0);
        Wh_Log(L"[sec_tray] Action Center queued Win+A fallback on mon=%p", reinterpret_cast<void*>(hSecMon));
    }
}

// ============================================================================
// Native Child Window Procedures (EDM_SecTrayIconsWnd & EDM_SecActionCenterWnd)
// ============================================================================
inline LRESULT CALLBACK TrayIconsWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_ERASEBKGND:
            return 1;

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hWnd, &ps);
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);

            RECT rcClient{};
            GetClientRect(hWnd, &rcClient);
            if (!bar || rcClient.right <= rcClient.left || rcClient.bottom <= rcClient.top) {
                EndPaint(hWnd, &ps);
                return 0;
            }

            BP_PAINTPARAMS bpParams{};
            bpParams.cbSize = sizeof(bpParams);
            bpParams.dwFlags = BPPF_ERASE;

            HDC hdcMem = nullptr;
            HPAINTBUFFER hBP = BeginBufferedPaint(hdc, &rcClient, BPBF_TOPDOWNDIB, &bpParams, &hdcMem);
            if (hBP && hdcMem) {
                const UINT dpi = GetWindowDpiSafe(hWnd);
                const bool lightTheme = IsLightTaskbarTheme();
                const COLORREF glyphColor = lightTheme ? RGB(0, 0, 0) : RGB(255, 255, 255);
                const BYTE hoverRgb = lightTheme ? 0 : 255;
                const int iconPx = MulDiv(16, static_cast<int>(dpi), 96);
                const int chevronFontPx = MulDiv(12, static_cast<int>(dpi), 96);

                for (size_t i = 0; i < bar->traySlots.size(); ++i) {
                    const auto& slot = bar->traySlots[i];
                    const int idx = static_cast<int>(i);
                    const int slotW = slot.secClientRect.right - slot.secClientRect.left;
                    const int slotH = slot.secClientRect.bottom - slot.secClientRect.top;
                    if (slotW <= 0 || slotH <= 0) continue;

                    if (bar->pressedTrayIdx == idx) {
                        FillAlphaRect(hdcMem, slot.secClientRect, hoverRgb, hoverRgb, hoverRgb, lightTheme ? 42 : 48);
                    } else if (bar->hotTrayIdx == idx) {
                        FillAlphaRect(hdcMem, slot.secClientRect, hoverRgb, hoverRgb, hoverRgb, lightTheme ? 24 : 28);
                    }

                    if (slot.isChevron) {
                        DrawCompositedGlyph(hWnd, hdcMem, slot.secClientRect, L"\uE70E", chevronFontPx, glyphColor);
                    } else {
                        const int drawSize = std::min<int>({iconPx, slotW - 2, slotH - 2});
                        if (drawSize > 4) {
                            const int ix = slot.secClientRect.left + (slotW - drawSize) / 2;
                            const int iy = slot.secClientRect.top + (slotH - drawSize) / 2;
                            DrawTrayIconComposited(hdcMem, slot.himl, slot.iBitmap, ix, iy, drawSize);
                        }
                    }
                }

                EndBufferedPaint(hBP, TRUE);
            }

            EndPaint(hWnd, &ps);
            return 0;
        }

        case WM_MOUSEMOVE: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (!bar) break;

            if (!bar->trackingTrayMouse) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
                bar->trackingTrayMouse = (TrackMouseEvent(&tme) != FALSE);
            }
            const POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int hit = HitTestTraySlot(*bar, pt);
            if (hit != bar->hotTrayIdx) {
                bar->hotTrayIdx = hit;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (bar) {
                bar->trackingTrayMouse = false;
                if (bar->hotTrayIdx != -1) {
                    bar->hotTrayIdx = -1;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            }
            return 0;
        }

        case WM_CAPTURECHANGED: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (bar && bar->pressedTrayIdx != -1) {
                bar->pressedTrayIdx = -1;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (!bar) return 0;
            const POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int hit = HitTestTraySlot(*bar, pt);
            if (hit >= 0) {
                if (uMsg == WM_LBUTTONDOWN &&
                    static_cast<size_t>(hit) < bar->traySlots.size() &&
                    bar->traySlots[static_cast<size_t>(hit)].isChevron) {
                    const HMONITOR hSecMon = bar->hSecTray
                        ? MonitorFromWindow(bar->hSecTray, MONITOR_DEFAULTTONEAREST)
                        : bar->monitor;
                    HWND hOverflow = FindWindowW(L"NotifyIconOverflowWindow", nullptr);
                    bar->overflowWasVisibleOnDown =
                        (hOverflow && IsWindowVisible(hOverflow) &&
                         MonitorFromWindow(hOverflow, MONITOR_DEFAULTTONEAREST) == hSecMon);
                } else {
                    bar->overflowWasVisibleOnDown = false;
                }
                bar->pressedTrayIdx = hit;
                SetCapture(hWnd);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        case WM_MBUTTONUP: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (!bar) return 0;
            const int pressedIdx = bar->pressedTrayIdx;
            const bool wasOverflowVisible = bar->overflowWasVisibleOnDown;
            bar->pressedTrayIdx = -1;
            bar->overflowWasVisibleOnDown = false;
            if (GetCapture() == hWnd) ReleaseCapture();
            InvalidateRect(hWnd, nullptr, FALSE);

            const POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int hit = HitTestTraySlot(*bar, pt);
            if (hit < 0 || hit != pressedIdx || static_cast<size_t>(hit) >= bar->traySlots.size()) {
                return 0;
            }

            const TraySlot slot = bar->traySlots[static_cast<size_t>(hit)];
            const HMONITOR hSecMon = bar->hSecTray
                ? MonitorFromWindow(bar->hSecTray, MONITOR_DEFAULTTONEAREST)
                : bar->monitor;
            POINT cursorPt = pt;
            ClientToScreen(hWnd, &cursorPt);

            if (slot.isChevron) {
                if (uMsg == WM_LBUTTONUP) {
                    if (wasOverflowVisible) {
                        HWND hOverflow = FindWindowW(L"NotifyIconOverflowWindow", nullptr);
                        if (!hOverflow || !IsWindowVisible(hOverflow)) {
                            return 0;
                        }
                    }
                    TriggerOverflowFromChevron(slot, hSecMon);
                }
                return 0;
            }

            UINT downMsg = WM_LBUTTONDOWN;
            WPARAM downWp = MK_LBUTTON;
            if (uMsg == WM_RBUTTONUP) {
                downMsg = WM_RBUTTONDOWN;
                downWp = MK_RBUTTON;
            } else if (uMsg == WM_MBUTTONUP) {
                downMsg = WM_MBUTTONDOWN;
                downWp = MK_MBUTTON;
            }
            DispatchToolbarSlotClick(slot, hSecMon, downMsg, uMsg, downWp, 0, cursorPt, false);
            return 0;
        }

        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDBLCLK:
        case WM_MBUTTONDBLCLK: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (!bar) return 0;
            const POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int hit = HitTestTraySlot(*bar, pt);
            if (hit < 0 || static_cast<size_t>(hit) >= bar->traySlots.size()) {
                return 0;
            }

            const TraySlot slot = bar->traySlots[static_cast<size_t>(hit)];
            if (slot.isChevron) return 0;

            const HMONITOR hSecMon = bar->hSecTray
                ? MonitorFromWindow(bar->hSecTray, MONITOR_DEFAULTTONEAREST)
                : bar->monitor;
            POINT cursorPt = pt;
            ClientToScreen(hWnd, &cursorPt);

            UINT upMsg = WM_LBUTTONUP;
            WPARAM downWp = MK_LBUTTON;
            if (uMsg == WM_RBUTTONDBLCLK) {
                upMsg = WM_RBUTTONUP;
                downWp = MK_RBUTTON;
            } else if (uMsg == WM_MBUTTONDBLCLK) {
                upMsg = WM_MBUTTONUP;
                downWp = MK_MBUTTON;
            }
            DispatchToolbarSlotClick(slot, hSecMon, uMsg, upMsg, downWp, 0, cursorPt, true);
            return 0;
        }

        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (!bar) return 0;
            POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            ScreenToClient(hWnd, &pt);
            const int hit = HitTestTraySlot(*bar, pt);
            if (hit < 0 || static_cast<size_t>(hit) >= bar->traySlots.size()) {
                return 0;
            }
            const TraySlot& slot = bar->traySlots[static_cast<size_t>(hit)];
            if (!slot.isChevron && slot.hSrcToolbar && IsWindow(slot.hSrcToolbar)) {
                POINT ptScreen{
                    (slot.srcScreenRect.left + slot.srcScreenRect.right) / 2,
                    (slot.srcScreenRect.top + slot.srcScreenRect.bottom) / 2};
                PostMessageW(slot.hSrcToolbar, uMsg, wParam, MAKELPARAM(ptScreen.x, ptScreen.y));
            }
            return 0;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

inline LRESULT CALLBACK ActionCenterWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_ERASEBKGND:
            return 1;

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hWnd, &ps);
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);

            RECT rcClient{};
            GetClientRect(hWnd, &rcClient);
            if (!bar || rcClient.right <= rcClient.left || rcClient.bottom <= rcClient.top) {
                EndPaint(hWnd, &ps);
                return 0;
            }

            BP_PAINTPARAMS bpParams{};
            bpParams.cbSize = sizeof(bpParams);
            bpParams.dwFlags = BPPF_ERASE;

            HDC hdcMem = nullptr;
            HPAINTBUFFER hBP = BeginBufferedPaint(hdc, &rcClient, BPBF_TOPDOWNDIB, &bpParams, &hdcMem);
            if (hBP && hdcMem) {
                const UINT dpi = GetWindowDpiSafe(hWnd);
                const bool lightTheme = IsLightTaskbarTheme();
                const COLORREF glyphColor = lightTheme ? RGB(0, 0, 0) : RGB(255, 255, 255);
                const BYTE hoverRgb = lightTheme ? 0 : 255;

                // Zone 0: Action Center button
                if (bar->actionBtnClientRect.right > bar->actionBtnClientRect.left) {
                    if (bar->pressedActionZone == 0) {
                        FillAlphaRect(hdcMem, bar->actionBtnClientRect, hoverRgb, hoverRgb, hoverRgb, lightTheme ? 42 : 48);
                    } else if (bar->hotActionZone == 0) {
                        FillAlphaRect(hdcMem, bar->actionBtnClientRect, hoverRgb, hoverRgb, hoverRgb, lightTheme ? 24 : 28);
                    }

                    const PCWSTR mainGlyph = bar->actionCenterHasUnread ? L"\uE7E7" : L"\uE91C";
                    DrawCompositedGlyph(
                        hWnd, hdcMem, bar->actionBtnClientRect,
                        mainGlyph, MulDiv(16, static_cast<int>(dpi), 96), glyphColor);

                    if (bar->actionCenterQuietHours) {
                        const int cx = (bar->actionBtnClientRect.left + bar->actionBtnClientRect.right) / 2;
                        const int cy = (bar->actionBtnClientRect.top + bar->actionBtnClientRect.bottom) / 2;
                        const int off = MulDiv(2, static_cast<int>(dpi), 96);
                        const int badgeSz = MulDiv(10, static_cast<int>(dpi), 96);
                        RECT rcCrescent{cx, cy + off, cx + badgeSz + off, cy + off + badgeSz};
                        DrawCompositedGlyph(
                            hWnd, hdcMem, rcCrescent,
                            L"\uE708", MulDiv(8, static_cast<int>(dpi), 96), glyphColor);
                    }
                }

                // Zone 1: Show Desktop sliver + subtle 1px vertical separator
                if (bar->showDesktopClientRect.right > bar->showDesktopClientRect.left) {
                    if (bar->pressedActionZone == 1) {
                        FillAlphaRect(hdcMem, bar->showDesktopClientRect, hoverRgb, hoverRgb, hoverRgb, lightTheme ? 42 : 48);
                    } else if (bar->hotActionZone == 1) {
                        FillAlphaRect(hdcMem, bar->showDesktopClientRect, hoverRgb, hoverRgb, hoverRgb, lightTheme ? 24 : 28);
                    }

                    const int divPadY = MulDiv(2, static_cast<int>(dpi), 96);
                    RECT rcDiv{
                        bar->showDesktopClientRect.left,
                        bar->showDesktopClientRect.top + divPadY,
                        bar->showDesktopClientRect.left + 1,
                        bar->showDesktopClientRect.bottom - divPadY};
                    FillAlphaRect(hdcMem, rcDiv, hoverRgb, hoverRgb, hoverRgb, lightTheme ? 65 : 72);
                }

                EndBufferedPaint(hBP, TRUE);
            }

            EndPaint(hWnd, &ps);
            return 0;
        }

        case WM_MOUSEMOVE: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (!bar) break;

            if (!bar->trackingActionMouse) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
                bar->trackingActionMouse = (TrackMouseEvent(&tme) != FALSE);
            }
            const POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int zone = HitTestActionZone(*bar, pt);
            if (zone != bar->hotActionZone) {
                bar->hotActionZone = zone;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (bar) {
                bar->trackingActionMouse = false;
                if (bar->hotActionZone != -1) {
                    bar->hotActionZone = -1;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            }
            return 0;
        }

        case WM_CAPTURECHANGED: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (bar && bar->pressedActionZone != -1) {
                bar->pressedActionZone = -1;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (!bar) return 0;
            const POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int zone = HitTestActionZone(*bar, pt);
            if (zone >= 0) {
                bar->pressedActionZone = zone;
                SetCapture(hWnd);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONUP:
        case WM_RBUTTONUP: {
            SecondaryBarState* bar = FindBarByChildHwnd(hWnd);
            if (!bar) return 0;
            const int pressed = bar->pressedActionZone;
            bar->pressedActionZone = -1;
            if (GetCapture() == hWnd) ReleaseCapture();
            InvalidateRect(hWnd, nullptr, FALSE);

            const POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int zone = HitTestActionZone(*bar, pt);
            if (zone < 0 || zone != pressed) {
                return 0;
            }

            const HMONITOR hSecMon = bar->hSecTray
                ? MonitorFromWindow(bar->hSecTray, MONITOR_DEFAULTTONEAREST)
                : bar->monitor;
            POINT cursorPt = pt;
            ClientToScreen(hWnd, &cursorPt);

            if (zone == 0) {
                TriggerActionCenterFromBar(*bar, hSecMon, (uMsg == WM_RBUTTONUP), cursorPt);
            } else if (zone == 1 && uMsg == WM_LBUTTONUP) {
                Wh_Log(L"[sec_tray] Show Desktop toggled on mon=%p", reinterpret_cast<void*>(hSecMon));
                win_d::ToggleDesktopOnMonitor(hSecMon);
            }
            return 0;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

// ============================================================================
// Explorer Symbol Hooks (Layout + Zero-Warp Mouse & Rect Routing)
// ============================================================================
inline void __cdecl CSecondaryTray_ResizeChildControls_Hook(void* pThis, WINDOWPOS* pwp) {
    CSecondaryTray_ResizeChildControls_Orig(pThis, pwp);
    if (!g_inSyncLayout && !g_unloading.load(std::memory_order_relaxed) &&
        g_cloneEnabledFast.load(std::memory_order_relaxed)) {
        if (g_trayThreadId && GetCurrentThreadId() == g_trayThreadId) {
            SyncMonitorLayout();
        } else if (g_msgWnd && IsWindow(g_msgWnd)) {
            PostMessageW(g_msgWnd, kMsgSync, 0, 0);
        }
    }
}

inline LRESULT __cdecl CTrayNotify_v_WndProc_Hook(
    void* pThis, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    LRESULT res = CTrayNotify_v_WndProc_Orig(pThis, hWnd, uMsg, wParam, lParam);
    if (uMsg == WM_COPYDATA || uMsg == WM_SETTINGCHANGE || uMsg == WM_THEMECHANGED || uMsg == WM_DPICHANGED) {
        ScheduleCoalescedRefresh();
    }
    return res;
}

inline LRESULT __cdecl CTrayNotify_OnToolbarMouseEvent_Hook(
    void* pThis, HWND hToolbar, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (pThis && !g_pTrayNotify) {
        g_pTrayNotify = pThis;
    }
    if (t_inSecondaryTrayDispatch) {
        t_toolbarMouseEventSeen = true;
    }
    return CTrayNotify_OnToolbarMouseEvent_Orig(pThis, hToolbar, uMsg, wParam, lParam);
}

inline void __cdecl CTrayNotify_HandleNotifyIcon_MouseEvent_Hook(
    void* pThis, const void* trayItem, const void* itemMgr, HWND hWnd,
    int param4, UINT uMsg, POINT pt, int deviceType) {
    if (t_inSecondaryTrayDispatch) {
        pt = t_secondaryClickScreenPt;
    }
    CTrayNotify_HandleNotifyIcon_MouseEvent_Orig(
        pThis, trayItem, itemMgr, hWnd, param4, uMsg, pt, deviceType);
}

inline bool TryMapPrimaryRectToExactSlot(const RECT& priRect, HMONITOR targetMon, RECT* outSecRect) {
    if (!targetMon || !outSecRect) return false;
    const POINT priCenter{(priRect.left + priRect.right) / 2, (priRect.top + priRect.bottom) / 2};

    AcquireSRWLockShared(&g_snapshotLock);
    for (const auto& snap : g_snapshots) {
        if (snap.monitor != targetMon || !snap.trayActive) continue;
        for (const auto& slot : snap.traySlots) {
            if (slot.isChevron) continue;
            RECT expanded = slot.srcScreenRect;
            InflateRect(&expanded, 6, 6);
            if (PtInRect(&expanded, priCenter)) {
                *outSecRect = slot.secScreenRect;
                ReleaseSRWLockShared(&g_snapshotLock);
                return true;
            }
        }
    }
    ReleaseSRWLockShared(&g_snapshotLock);
    return false;
}

inline WPARAM __cdecl CTrayNotify_CalcAnchorWparam_Hook(
    void* pThis, DWORD flags, HWND hWnd, int iconIndex) {
    WPARAM res = CTrayNotify_CalcAnchorWparam_Orig(pThis, flags, hWnd, iconIndex);
    if (!res || g_unloading.load(std::memory_order_relaxed) || !g_cloneActive.load(std::memory_order_acquire)) {
        return res;
    }

    if (t_inSecondaryTrayDispatch &&
        t_secondaryBtnScreenRect.right > t_secondaryBtnScreenRect.left) {
        return MAKEWPARAM(
            static_cast<WORD>(static_cast<SHORT>((t_secondaryBtnScreenRect.left + t_secondaryBtnScreenRect.right) / 2)),
            static_cast<WORD>(static_cast<SHORT>((t_secondaryBtnScreenRect.top + t_secondaryBtnScreenRect.bottom) / 2)));
    }

    const HMONITOR primaryMon = shared::GetPrimaryMonitor();
    HMONITOR targetMon = t_inSecondaryTrayDispatch ? t_secondaryClickMon : shared::GetCursorMonitor();
    if (!targetMon || !primaryMon || targetMon == primaryMon) {
        return res;
    }

    HWND hPrimaryTray = FindPrimaryTrayWnd();
    HWND hPriNotify = hPrimaryTray ? FindWindowExW(hPrimaryTray, nullptr, L"TrayNotifyWnd", nullptr) : nullptr;
    RECT rcPriNotify{};
    if (!hPriNotify || !GetWindowRect(hPriNotify, &rcPriNotify)) {
        return res;
    }

    const int ax = static_cast<short>(LOWORD(res));
    const int ay = static_cast<short>(HIWORD(res));
    if (!PtInRect(&rcPriNotify, POINT{ax, ay})) {
        return res;
    }

    {
        const ULONGLONG now = GetTickCount64();
        AcquireSRWLockShared(&g_snapshotLock);
        if (g_lastTrayClick.targetMon == targetMon &&
            now >= g_lastTrayClick.tick && (now - g_lastTrayClick.tick) <= 1500 &&
            g_lastTrayClick.secBtnScreenRect.right > g_lastTrayClick.secBtnScreenRect.left) {
            const RECT r = g_lastTrayClick.secBtnScreenRect;
            ReleaseSRWLockShared(&g_snapshotLock);
            return MAKEWPARAM(
                static_cast<WORD>(static_cast<SHORT>((r.left + r.right) / 2)),
                static_cast<WORD>(static_cast<SHORT>((r.top + r.bottom) / 2)));
        }
        ReleaseSRWLockShared(&g_snapshotLock);
    }

    RECT itemRect{ax, ay, ax + 1, ay + 1};
    RECT mapped{};
    if (TryMapPrimaryRectToExactSlot(itemRect, targetMon, &mapped)) {
        return MAKEWPARAM(
            static_cast<WORD>(static_cast<SHORT>((mapped.left + mapped.right) / 2)),
            static_cast<WORD>(static_cast<SHORT>((mapped.top + mapped.bottom) / 2)));
    }

    RECT secBarRect{};
    if (BridgeGetMirrorRectForMonitor(targetMon, false, &secBarRect)) {
        mapped = geom::MapPrimaryRectToMirrorRect(itemRect, rcPriNotify, secBarRect);
        return MAKEWPARAM(
            static_cast<WORD>(static_cast<SHORT>(mapped.left)),
            static_cast<WORD>(static_cast<SHORT>(mapped.top)));
    }
    return res;
}

inline HRESULT __cdecl CTrayItemController_GetTrayItemRect_Hook(
    void* pThis, void* identity, RECT* pRect) {
    HRESULT hr = CTrayItemController_GetTrayItemRect_Orig(pThis, identity, pRect);
    if (FAILED(hr) || !pRect ||
        g_unloading.load(std::memory_order_relaxed) ||
        !g_cloneActive.load(std::memory_order_acquire)) {
        return hr;
    }

    if (t_inSecondaryTrayDispatch &&
        t_secondaryBtnScreenRect.right > t_secondaryBtnScreenRect.left) {
        *pRect = t_secondaryBtnScreenRect;
        return hr;
    }

    const HMONITOR primaryMon = shared::GetPrimaryMonitor();
    HMONITOR targetMon = t_inSecondaryTrayDispatch ? t_secondaryClickMon : shared::GetCursorMonitor();

    // Check recent tray click context first (handles async post-click Shell_NotifyIconGetRect calls like EarTrumpet)
    {
        const ULONGLONG now = GetTickCount64();
        AcquireSRWLockShared(&g_snapshotLock);
        const LastTrayClickContext ctx = g_lastTrayClick;
        ReleaseSRWLockShared(&g_snapshotLock);

        if (ctx.targetMon && ctx.targetMon != primaryMon &&
            now >= ctx.tick && (now - ctx.tick) <= 1500 &&
            ctx.secBtnScreenRect.right > ctx.secBtnScreenRect.left) {
            const POINT c{(pRect->left + pRect->right) / 2, (pRect->top + pRect->bottom) / 2};
            RECT priExp = ctx.priBtnScreenRect;
            InflateRect(&priExp, 6, 6);
            if (PtInRect(&priExp, c)) {
                *pRect = ctx.secBtnScreenRect;
                return hr;
            }
        }
    }

    if (!targetMon || !primaryMon || targetMon == primaryMon) {
        return hr;
    }

    HWND hPrimaryTray = FindPrimaryTrayWnd();
    HWND hPriNotify = hPrimaryTray ? FindWindowExW(hPrimaryTray, nullptr, L"TrayNotifyWnd", nullptr) : nullptr;
    RECT rcPriNotify{};
    if (!hPriNotify || !GetWindowRect(hPriNotify, &rcPriNotify)) {
        return hr;
    }

    const POINT center{(pRect->left + pRect->right) / 2, (pRect->top + pRect->bottom) / 2};
    if (!PtInRect(&rcPriNotify, center)) {
        return hr;
    }

    RECT exactRect{};
    if (TryMapPrimaryRectToExactSlot(*pRect, targetMon, &exactRect)) {
        *pRect = exactRect;
        return hr;
    }

    RECT secBarRect{};
    if (BridgeGetMirrorRectForMonitor(targetMon, false, &secBarRect)) {
        *pRect = geom::MapPrimaryRectToMirrorRect(*pRect, rcPriNotify, secBarRect);
    }
    return hr;
}

inline HRESULT __cdecl CTrayNotify_InsertNotify_Hook(void* pThis, void* pNotifyData) {
    HRESULT hr = CTrayNotify_InsertNotify_Orig(pThis, pNotifyData);
    ScheduleCoalescedRefresh();
    return hr;
}

inline HRESULT __cdecl CTrayNotify_ModifyNotify_Hook(void* pThis, void* pNotifyData) {
    HRESULT hr = CTrayNotify_ModifyNotify_Orig(pThis, pNotifyData);
    ScheduleCoalescedRefresh();
    return hr;
}

inline void __cdecl CTrayNotify_DeleteNotify_Hook(void* pThis, void* pNotifyData) {
    CTrayNotify_DeleteNotify_Orig(pThis, pNotifyData);
    ScheduleCoalescedRefresh();
}

inline void __cdecl CTrayNotify_PlaceItem_Hook(void* pThis, void* a, void* b, int c, int d) {
    CTrayNotify_PlaceItem_Orig(pThis, a, b, c, d);
    ScheduleCoalescedRefresh();
}

inline bool ResolveActiveOverflowTarget(HMONITOR* outMon, RECT* outAnchor) {
    if (t_overflowTargetMon) {
        if (outMon) *outMon = t_overflowTargetMon;
        if (outAnchor) *outAnchor = t_overflowAnchorRect;
        return true;
    }

    {
        const ULONGLONG now = GetTickCount64();
        AcquireSRWLockShared(&g_snapshotLock);
        if (g_overflowTargetMon && now >= g_overflowClickTick && (now - g_overflowClickTick) <= 2000) {
            if (outMon) *outMon = g_overflowTargetMon;
            if (outAnchor) *outAnchor = g_overflowAnchorRect;
            ReleaseSRWLockShared(&g_snapshotLock);
            return true;
        }
        ReleaseSRWLockShared(&g_snapshotLock);
    }

    RECT anchor{};
    uint32_t kind = shared::FK_None;
    HMONITOR mon = shared::ResolveFlyoutTargetMonitor(2500, &anchor, &kind, (1u << shared::FK_Overflow), false);
    if (mon) {
        if (outMon) *outMon = mon;
        if (outAnchor) *outAnchor = anchor;
        return true;
    }
    return false;
}

inline void __cdecl CTrayOverflow_PositionWindow_Hook(void* pThis) {
    CTrayOverflow_PositionWindow_Orig(pThis);
    if (g_unloading.load(std::memory_order_relaxed) || !g_cloneActive.load(std::memory_order_acquire)) {
        return;
    }
    HWND hOverflow = FindWindowW(L"NotifyIconOverflowWindow", nullptr);
    if (!hOverflow) {
        return;
    }

    RECT curRc{};
    if (!GetWindowRect(hOverflow, &curRc)) {
        return;
    }

    HMONITOR targetMon = nullptr;
    RECT anchorRect{};
    ResolveActiveOverflowTarget(&targetMon, &anchorRect);
    HMONITOR primaryMon = shared::GetPrimaryMonitor();
    HMONITOR currentMon = MonitorFromRect(&curRc, MONITOR_DEFAULTTONEAREST);
    if (!targetMon || !primaryMon || targetMon == primaryMon || !currentMon) {
        return;
    }

    RECT dstRect{};
    if (ComputeOverflowRectForMonitor(curRc, currentMon, targetMon, &anchorRect, &dstRect)) {
        SetWindowPos_t fnSetPos = SetWindowPos_Original ? SetWindowPos_Original : SetWindowPos;
        fnSetPos(
            hOverflow, HWND_TOPMOST,
            dstRect.left, dstRect.top,
            dstRect.right - dstRect.left,
            dstRect.bottom - dstRect.top,
            SWP_NOACTIVATE);
    }
}

inline void HookWin10TraySymbols() {
    if (!g_os.isWin10 || g_traySymbolsHooked.exchange(true)) {
        return;
    }
    HMODULE hExplorer = GetModuleHandleW(nullptr);
    if (!hExplorer) return;

    // explorer.exe
    WindhawkUtils::SYMBOL_HOOK explorerExeHooks[] = {
        {
            {
                LR"(private: void __cdecl CSecondaryTray::_ResizeAndPositionChildControls(struct tagWINDOWPOS *))",
                LR"(?_ResizeAndPositionChildControls@CSecondaryTray@@AEAAXPEAUtagWINDOWPOS@@@Z)",
            },
            &CSecondaryTray_ResizeChildControls_Orig,
            CSecondaryTray_ResizeChildControls_Hook,
            true,
        },
        {
            {
                LR"(protected: virtual __int64 __cdecl CTrayNotify::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))",
                LR"(?v_WndProc@CTrayNotify@@MEAA_JPEAUHWND__@@I_K_J@Z)",
            },
            &CTrayNotify_v_WndProc_Orig,
            CTrayNotify_v_WndProc_Hook,
            true,
        },
        {
            {
                LR"(protected: __int64 __cdecl CTrayNotify::_OnNotifyIconToolbarMouseEvent(struct HWND__ * const,unsigned int,unsigned __int64,__int64))",
                LR"(?_OnNotifyIconToolbarMouseEvent@CTrayNotify@@IEAA_JQEAUHWND__@@I_K_J@Z)",
            },
            &CTrayNotify_OnToolbarMouseEvent_Orig,
            CTrayNotify_OnToolbarMouseEvent_Hook,
            true,
        },
        {
            {
                LR"(private: void __cdecl CTrayNotify::_HandleNotifyIcon_MouseEvent(class CTrayItem const *,class CTrayItemManager const *,struct HWND__ * const,int,unsigned int,struct tagPOINT,enum tagINPUT_MESSAGE_DEVICE_TYPE))",
                LR"(?_HandleNotifyIcon_MouseEvent@CTrayNotify@@AEAAXPEBVCTrayItem@@PEBVCTrayItemManager@@QEAUHWND__@@HIUtagPOINT@@W4tagINPUT_MESSAGE_DEVICE_TYPE@@@Z)",
            },
            &CTrayNotify_HandleNotifyIcon_MouseEvent_Orig,
            CTrayNotify_HandleNotifyIcon_MouseEvent_Hook,
            true,
        },
        {
            {
                LR"(private: unsigned __int64 __cdecl CTrayNotify::_CalculateAnchorPointWPARAMIfNecessary(unsigned long,struct HWND__ * const,int))",
                LR"(?_CalculateAnchorPointWPARAMIfNecessary@CTrayNotify@@AEAA_KKQEAUHWND__@@H@Z)",
            },
            &CTrayNotify_CalcAnchorWparam_Orig,
            CTrayNotify_CalcAnchorWparam_Hook,
            true,
        },
        {
            {
                LR"(public: long __cdecl CTrayItemController::GetTrayItemRect(class CTrayItemIdentity *,struct tagRECT *))",
                LR"(?GetTrayItemRect@CTrayItemController@@QEAAJPEAVCTrayItemIdentity@@PEAUtagRECT@@@Z)",
            },
            &CTrayItemController_GetTrayItemRect_Orig,
            CTrayItemController_GetTrayItemRect_Hook,
            true,
        },
        {
            {
                LR"(protected: long __cdecl CTrayNotify::_InsertNotify(struct _TRAYNOTIFYDATAW * const))",
                LR"(?_InsertNotify@CTrayNotify@@IEAAJQEAU_TRAYNOTIFYDATAW@@@Z)",
            },
            &CTrayNotify_InsertNotify_Orig,
            CTrayNotify_InsertNotify_Hook,
            true,
        },
        {
            {LR"(CTrayNotify::_ModifyNotify)"},
            &CTrayNotify_ModifyNotify_Orig,
            CTrayNotify_ModifyNotify_Hook,
            true,
        },
        {
            {LR"(CTrayNotify::_DeleteNotify)"},
            &CTrayNotify_DeleteNotify_Orig,
            CTrayNotify_DeleteNotify_Hook,
            true,
        },
        {
            {LR"(CTrayNotify::_PlaceItem)"},
            &CTrayNotify_PlaceItem_Orig,
            CTrayNotify_PlaceItem_Hook,
            true,
        },
        {
            {
                LR"(private: void __cdecl CTrayOverflow::_PositionWindow(void))",
                LR"(?_PositionWindow@CTrayOverflow@@AEAAXXZ)",
            },
            &CTrayOverflow_PositionWindow_Orig,
            CTrayOverflow_PositionWindow_Hook,
            true,
        },
    };

    WindhawkUtils::HookSymbols(hExplorer, explorerExeHooks, ARRAYSIZE(explorerExeHooks));
    Wh_Log(L"[sec_tray] Explorer hooks: resize=%p vWndProc=%p toolbarMouse=%p handleMouse=%p calcAnchor=%p getItemRect=%p overflowPos=%p",
           reinterpret_cast<void*>(CSecondaryTray_ResizeChildControls_Orig),
           reinterpret_cast<void*>(CTrayNotify_v_WndProc_Orig),
           reinterpret_cast<void*>(CTrayNotify_OnToolbarMouseEvent_Orig),
           reinterpret_cast<void*>(CTrayNotify_HandleNotifyIcon_MouseEvent_Orig),
           reinterpret_cast<void*>(CTrayNotify_CalcAnchorWparam_Orig),
           reinterpret_cast<void*>(CTrayItemController_GetTrayItemRect_Orig),
           reinterpret_cast<void*>(CTrayOverflow_PositionWindow_Orig));
}

// ============================================================================
// Native Secondary Taskbar Subclasses (Never Hide Native Start / Search / Clock!)
// ============================================================================
inline void ArmLaunchMonitorFromTaskbarWnd(HWND hWnd) {
    if (g_unloading.load(std::memory_order_relaxed) || !hWnd) return;
    const Settings settings = GetSettingsCopy();
    if (settings.launchFromStartSearchOnActiveMonitor) {
        if (HMONITOR hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST)) {
            isolation::ArmShellLaunchMonitor(hMon, 10000);
        }
    }
}

inline LRESULT CALLBACK SecTraySubclassProc(
    HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
    UINT_PTR uIdSubclass, DWORD_PTR /*dwRefData*/) {
    if ((g_unsubclassSelfMsg && uMsg == g_unsubclassSelfMsg) ||
        g_unloading.load(std::memory_order_relaxed)) {
        RemoveWindowSubclass(hWnd, SecTraySubclassProc, uIdSubclass);
        if (auto it = g_bars.find(hWnd); it != g_bars.end()) {
            it->second.secTraySubclassed = false;
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }
    switch (uMsg) {
        case WM_NCDESTROY:
            RemoveWindowSubclass(hWnd, SecTraySubclassProc, uIdSubclass);
            if (auto it = g_bars.find(hWnd); it != g_bars.end()) {
                it->second.secTraySubclassed = false;
            }
            break;

        case WM_CONTEXTMENU:
        case WM_RBUTTONUP:
        case WM_INITMENUPOPUP:
        case WM_EXITMENULOOP:
            ArmLaunchMonitorFromTaskbarWnd(hWnd);
            break;

        case WM_WINDOWPOSCHANGED:
        case WM_SIZE:
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            if (!g_inSyncLayout && !g_unloading.load(std::memory_order_relaxed)) {
                SyncMonitorLayout();
            }
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

inline LRESULT CALLBACK WorkerWSubclassProc(
    HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
    UINT_PTR uIdSubclass, DWORD_PTR dwRefData) {
    HWND hSecTray = reinterpret_cast<HWND>(dwRefData);
    if ((g_unsubclassSelfMsg && uMsg == g_unsubclassSelfMsg) ||
        g_unloading.load(std::memory_order_relaxed)) {
        RemoveWindowSubclass(hWnd, WorkerWSubclassProc, uIdSubclass);
        if (auto it = g_bars.find(hSecTray); it != g_bars.end()) {
            it->second.workerWSubclassed = false;
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    switch (uMsg) {
        case WM_NCDESTROY:
            RemoveWindowSubclass(hWnd, WorkerWSubclassProc, uIdSubclass);
            if (auto it = g_bars.find(hSecTray); it != g_bars.end()) {
                it->second.workerWSubclassed = false;
                it->second.hWorkerW = nullptr;
            }
            break;

        case WM_WINDOWPOSCHANGING: {
            const Settings settings = GetSettingsCopy();
            if (!g_unloading.load(std::memory_order_relaxed) &&
                !g_inSyncLayout &&
                settings.enableSecondaryTaskbarClone) {
                auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
                if ((wp->flags & (SWP_NOMOVE | SWP_NOSIZE)) != (SWP_NOMOVE | SWP_NOSIZE)) {
                    if (auto it = g_bars.find(hSecTray); it != g_bars.end()) {
                        SecondaryBarState& bar = it->second;
                        if (!(wp->flags & SWP_NOMOVE) && wp->x >= 0) {
                            bar.lastWorkerNaturalLeft = wp->x;
                        }
                        if (bar.lastLayout.trayIconsX > 0) {
                            RECT rcCur{};
                            if ((wp->flags & SWP_NOMOVE) || (wp->flags & SWP_NOSIZE)) {
                                GetWindowRect(hWnd, &rcCur);
                                MapWindowPoints(HWND_DESKTOP, hSecTray, reinterpret_cast<LPPOINT>(&rcCur), 2);
                            }
                            const int curLeft = (wp->flags & SWP_NOMOVE) ? rcCur.left : wp->x;
                            if (!(wp->flags & SWP_NOSIZE)) {
                                const int maxW = std::max<int>(0, bar.lastLayout.trayIconsX - curLeft);
                                if (wp->cx > maxW) {
                                    wp->cx = maxW;
                                }
                            }
                        }
                    }
                }
            }
            break;
        }

        case WM_WINDOWPOSCHANGED:
            if (!g_inSyncLayout && !g_unloading.load(std::memory_order_relaxed)) {
                if (g_msgWnd && IsWindow(g_msgWnd)) {
                    PostMessageW(g_msgWnd, kMsgSync, 0, 0);
                }
            }
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

inline LRESULT CALLBACK ClockSubclassProc(
    HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
    UINT_PTR uIdSubclass, DWORD_PTR dwRefData) {
    HWND hSecTray = reinterpret_cast<HWND>(dwRefData);
    if ((g_unsubclassSelfMsg && uMsg == g_unsubclassSelfMsg) ||
        g_unloading.load(std::memory_order_relaxed)) {
        RemoveWindowSubclass(hWnd, ClockSubclassProc, uIdSubclass);
        if (auto it = g_bars.find(hSecTray); it != g_bars.end()) {
            it->second.clockSubclassed = false;
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    switch (uMsg) {
        case WM_NCDESTROY:
            RemoveWindowSubclass(hWnd, ClockSubclassProc, uIdSubclass);
            if (auto it = g_bars.find(hSecTray); it != g_bars.end()) {
                it->second.clockSubclassed = false;
                it->second.hClockBtn = nullptr;
            }
            break;

        case WM_WINDOWPOSCHANGING: {
            const Settings settings = GetSettingsCopy();
            if (!g_unloading.load(std::memory_order_relaxed) &&
                !g_inSyncLayout &&
                settings.enableSecondaryTaskbarClone &&
                settings.showActionCenterOnSecondary) {
                auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
                if (auto it = g_bars.find(hSecTray); it != g_bars.end()) {
                    SecondaryBarState& bar = it->second;
                    if (!(wp->flags & SWP_NOSIZE) && wp->cx > 0) {
                        bar.lastClockNaturalW = wp->cx;
                    }
                    if (!(wp->flags & SWP_NOMOVE) && bar.lastLayout.clockW > 0) {
                        wp->x = bar.lastLayout.clockX;
                    }
                }
            }
            break;
        }

        case WM_WINDOWPOSCHANGED:
            if (!g_inSyncLayout && !g_unloading.load(std::memory_order_relaxed)) {
                if (g_msgWnd && IsWindow(g_msgWnd)) {
                    PostMessageW(g_msgWnd, kMsgSync, 0, 0);
                }
            }
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// ============================================================================
// Lifecycle, Thread Plumbing, & Window Classes
// ============================================================================
inline void EnsureWindowClasses() {
    if (g_classesRegistered) return;

    HMODULE hMod = GetSelfModuleHandle();
    HCURSOR hArrow = LoadCursorW(nullptr, IDC_ARROW);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = TrayIconsWndProc;
    wc.hInstance = hMod;
    wc.hCursor = hArrow;
    wc.hbrBackground = nullptr;
    wc.lpszClassName = kTrayIconsClass;
    RegisterClassExW(&wc);

    wc.lpfnWndProc = ActionCenterWndProc;
    wc.lpszClassName = kActionCenterClass;
    RegisterClassExW(&wc);

    WNDCLASSEXW msgWc{};
    msgWc.cbSize = sizeof(msgWc);
    msgWc.lpfnWndProc = MsgWndProc;
    msgWc.hInstance = hMod;
    msgWc.lpszClassName = kMsgWndClass;
    RegisterClassExW(&msgWc);

    g_classesRegistered = true;
}

inline void UnregisterWindowClasses() {
    if (!g_classesRegistered) return;
    HMODULE hMod = GetSelfModuleHandle();
    UnregisterClassW(kTrayIconsClass, hMod);
    UnregisterClassW(kActionCenterClass, hMod);
    UnregisterClassW(kMsgWndClass, hMod);
    g_classesRegistered = false;
}

inline void CleanupOnTrayThread() {
    if (UINT_PTR timerId = g_bootstrapTimerId.exchange(0)) {
        KillTimer(nullptr, timerId);
    }
    for (auto& [hSecTray, bar] : g_bars) {
        DestroyChildControlsForBar(bar);
        RemoveBarSubclasses(bar, true);
    }
    g_bars.clear();

    if (g_msgWnd && IsWindow(g_msgWnd)) {
        KillTimer(g_msgWnd, kSyncTimerId);
        DestroyWindow(g_msgWnd);
    }
    g_msgWnd = nullptr;
    g_trayBootstrapped.store(false, std::memory_order_release);

    if (g_bufferedPaintInit) {
        BufferedPaintUnInit();
        g_bufferedPaintInit = false;
    }

    const Settings settings = GetSettingsCopy();
    PublishSnapshots(settings);
    UnregisterWindowClasses();
}

inline LRESULT CALLBACK MsgWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_TIMER:
            if (wParam == kSyncTimerId) {
                SyncMonitorLayout();
                return 0;
            }
            break;

        case kMsgRefreshIcons:
            g_refreshPending.store(false, std::memory_order_release);
            SyncMonitorLayout();
            return 0;

        case kMsgSync:
            SyncMonitorLayout();
            return 0;

        case kMsgTriggerWinA:
            SendWinKeyCombo('A', false);
            return 0;

        case kMsgCleanup:
            CleanupOnTrayThread();
            return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

inline void InitOnTrayThread() {
    if (UINT_PTR timerId = g_bootstrapTimerId.exchange(0)) {
        KillTimer(nullptr, timerId);
    }
    g_trayThreadId = GetCurrentThreadId();
    if (!g_bufferedPaintInit) {
        g_bufferedPaintInit = SUCCEEDED(BufferedPaintInit());
    }
    EnsureWindowClasses();

    if (!g_msgWnd || !IsWindow(g_msgWnd)) {
        g_msgWnd = CreateWindowExW(
            0, kMsgWndClass, L"", 0,
            0, 0, 0, 0,
            HWND_MESSAGE, nullptr, GetSelfModuleHandle(), nullptr);
        if (g_msgWnd) {
            SetTimer(g_msgWnd, kSyncTimerId, kSyncTimerIntervalMs, nullptr);
        }
    }

    g_trayBootstrapped.store(true, std::memory_order_release);
    SyncMonitorLayout();
    Wh_Log(L"[sec_tray] Native secondary WS_CHILD engine ready (tid=%lu, bars=%zu, pTray=%p)",
           g_trayThreadId, g_bars.size(), g_pTrayNotify);
}

inline void CALLBACK ColdStartBootstrapTimerProc(HWND, UINT, UINT_PTR idEvent, DWORD) {
    KillTimer(nullptr, idEvent);
    g_bootstrapTimerId.store(0, std::memory_order_relaxed);
    if (!g_unloading.load(std::memory_order_relaxed) && !g_trayBootstrapped.load(std::memory_order_acquire)) {
        if (FindPrimaryTrayWnd()) {
            InitOnTrayThread();
        }
    }
}

inline volatile bool g_pendingTrayExecuted = false;

inline LRESULT CALLBACK BootstrapCallWndProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp && cwp->message == g_runOnTrayMsg && g_pendingTrayTask) {
            auto task = g_pendingTrayTask;
            g_pendingTrayTask = nullptr;
            task();
            g_pendingTrayExecuted = true;
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

inline bool RunOnTrayThread(void (*task)()) {
    if (!task) return false;

    if (g_msgWnd && IsWindow(g_msgWnd)) {
        if (GetCurrentThreadId() == g_trayThreadId) {
            task();
            return true;
        }
        DWORD_PTR res = 0;
        const UINT msg = (task == CleanupOnTrayThread) ? kMsgCleanup : kMsgSync;
        if (SendMessageTimeoutW(g_msgWnd, msg, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 2500, &res)) {
            return true;
        }
    }

    HWND hPrimaryTray = FindPrimaryTrayWnd();
    if (!hPrimaryTray) {
        return false;
    }

    DWORD trayTid = GetWindowThreadProcessId(hPrimaryTray, nullptr);
    if (!trayTid) {
        return false;
    }
    if (trayTid == GetCurrentThreadId()) {
        task();
        return true;
    }

    if (!g_runOnTrayMsg) {
        g_runOnTrayMsg = RegisterWindowMessageW(L"EDM_CloneRunOnTrayThread");
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, BootstrapCallWndProc, nullptr, trayTid);
    if (!hook) {
        return false;
    }
    g_pendingTrayExecuted = false;
    g_pendingTrayTask = task;
    DWORD_PTR res = 0;
    LRESULT sent = SendMessageTimeoutW(
        hPrimaryTray, g_runOnTrayMsg, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 2500, &res);
    const bool ok = (sent != 0) && g_pendingTrayExecuted;
    g_pendingTrayTask = nullptr;
    UnhookWindowsHookEx(hook);
    return ok;
}

inline void EmergencyCrossThreadCleanup() {
    if (UINT_PTR timerId = g_bootstrapTimerId.exchange(0)) {
        KillTimer(nullptr, timerId);
    }
    for (auto& [hSecTray, bar] : g_bars) {
        if (bar.hTrayTooltip && IsWindow(bar.hTrayTooltip)) PostMessageW(bar.hTrayTooltip, WM_CLOSE, 0, 0);
        if (bar.hTrayIconsWnd && IsWindow(bar.hTrayIconsWnd)) PostMessageW(bar.hTrayIconsWnd, WM_CLOSE, 0, 0);
        if (bar.hActionTooltip && IsWindow(bar.hActionTooltip)) PostMessageW(bar.hActionTooltip, WM_CLOSE, 0, 0);
        if (bar.hActionCenterWnd && IsWindow(bar.hActionCenterWnd)) PostMessageW(bar.hActionCenterWnd, WM_CLOSE, 0, 0);
        if (bar.secTraySubclassed && bar.hSecTray && IsWindow(bar.hSecTray)) {
            if (g_unsubclassSelfMsg) SendNotifyMessageW(bar.hSecTray, g_unsubclassSelfMsg, 0, 0);
            bar.secTraySubclassed = false;
        }
        if (bar.workerWSubclassed && bar.hWorkerW && IsWindow(bar.hWorkerW)) {
            if (g_unsubclassSelfMsg) SendNotifyMessageW(bar.hWorkerW, g_unsubclassSelfMsg, 0, 0);
            bar.workerWSubclassed = false;
        }
        if (bar.clockSubclassed && bar.hClockBtn && IsWindow(bar.hClockBtn)) {
            if (g_unsubclassSelfMsg) SendNotifyMessageW(bar.hClockBtn, g_unsubclassSelfMsg, 0, 0);
            bar.clockSubclassed = false;
            ShowWindowAsync(bar.hClockBtn, SW_SHOW);
        }
    }
    g_bars.clear();
    if (g_msgWnd && IsWindow(g_msgWnd)) {
        PostMessageW(g_msgWnd, WM_CLOSE, 0, 0);
    }
    g_msgWnd = nullptr;
    g_trayBootstrapped.store(false, std::memory_order_release);
    PublishSnapshots(GetSettingsCopy());
}

inline BOOL WINAPI SetWindowPos_Hook(
    HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (g_unloading.load(std::memory_order_relaxed)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    if (!g_trayBootstrapped.load(std::memory_order_acquire) &&
        g_bootstrapTimerId.load(std::memory_order_relaxed) == 0 &&
        (HasClassName(hWnd, L"Shell_TrayWnd") || HasClassName(hWnd, L"Shell_SecondaryTrayWnd"))) {
        DWORD pid = 0;
        if (GetWindowThreadProcessId(hWnd, &pid) && pid == GetCurrentProcessId()) {
            HWND hPri = FindPrimaryTrayWnd();
            if (hPri && GetWindowThreadProcessId(hPri, nullptr) == GetCurrentThreadId()) {
                UINT_PTR tid = SetTimer(nullptr, 0, 50, ColdStartBootstrapTimerProc);
                if (tid) {
                    g_bootstrapTimerId.store(tid, std::memory_order_relaxed);
                }
            }
        }
    }

    if (!g_cloneEnabledFast.load(std::memory_order_relaxed) ||
        (uFlags & SWP_HIDEWINDOW)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    if (!(uFlags & SWP_NOMOVE)) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hWnd, &pid);
        if (pid == GetCurrentProcessId() && HasClassName(hWnd, L"NotifyIconOverflowWindow")) {
            RECT curRc{};
            if (uFlags & SWP_NOSIZE) {
                GetWindowRect(hWnd, &curRc);
            }
            const int reqW = (uFlags & SWP_NOSIZE) ? (curRc.right - curRc.left) : cx;
            const int reqH = (uFlags & SWP_NOSIZE) ? (curRc.bottom - curRc.top) : cy;
            if (reqW > 0 && reqH > 0) {
                HMONITOR targetMon = nullptr;
                RECT anchorRect{};
                ResolveActiveOverflowTarget(&targetMon, &anchorRect);
                HMONITOR primaryMon = shared::GetPrimaryMonitor();
                RECT reqRect{X, Y, X + reqW, Y + reqH};
                HMONITOR currentMon = MonitorFromRect(&reqRect, MONITOR_DEFAULTTONEAREST);

                if (targetMon && primaryMon && targetMon != primaryMon && currentMon) {
                    RECT dstRect{};
                    if (ComputeOverflowRectForMonitor(reqRect, currentMon, targetMon, &anchorRect, &dstRect)) {
                        return SetWindowPos_Original(
                            hWnd, hWndInsertAfter,
                            dstRect.left, dstRect.top,
                            dstRect.right - dstRect.left,
                            dstRect.bottom - dstRect.top,
                            uFlags & ~(SWP_NOMOVE | SWP_NOSIZE));
                    }
                }
            }
        }
    }

    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

inline bool BridgeGetMirrorRectForMonitor(HMONITOR mon, bool isSearch, RECT* outRect) {
    if (isSearch || !mon || !outRect) return false;
    AcquireSRWLockShared(&g_snapshotLock);
    for (const auto& s : g_snapshots) {
        if (s.monitor == mon && s.trayActive) {
            *outRect = s.trayScreenRect;
            ReleaseSRWLockShared(&g_snapshotLock);
            return true;
        }
    }
    ReleaseSRWLockShared(&g_snapshotLock);
    return false;
}

inline bool BridgeIsOwnMirrorWindow(HWND hwnd) {
    return IsOwnWindowUnsafeOrLocked(hwnd);
}

inline bool BridgeIsCloneActive() {
    return g_cloneActive.load(std::memory_order_acquire) && !g_unloading.load(std::memory_order_relaxed);
}

inline void BridgeNotifyDisplayOrSettingsChanged() {
    if (g_unloading.load(std::memory_order_relaxed)) return;
    if (g_msgWnd && IsWindow(g_msgWnd)) {
        if (GetCurrentThreadId() == g_trayThreadId) {
            SyncMonitorLayout();
        } else {
            PostMessageW(g_msgWnd, kMsgSync, 0, 0);
        }
    } else {
        RunOnTrayThread(InitOnTrayThread);
    }
}

}  // namespace detail

inline bool Init() {
    if (g_process != TargetProcess::Explorer) {
        return true;
    }

    detail::GetSelfModuleHandle();
    detail::g_beforeUninitDone.store(false, std::memory_order_release);

    g_getMirrorRectForMonitorFn = detail::BridgeGetMirrorRectForMonitor;
    g_isOwnMirrorWindowFn = detail::BridgeIsOwnMirrorWindow;
    g_isCloneActiveFn = detail::BridgeIsCloneActive;
    g_notifyDisplayOrSettingsChangedFn = detail::BridgeNotifyDisplayOrSettingsChanged;

    if (!detail::SetWindowPos_Original) {
        WindhawkUtils::SetFunctionHook(
            SetWindowPos, detail::SetWindowPos_Hook, &detail::SetWindowPos_Original);
    }
    detail::HookWin10TraySymbols();

    const Settings settings = GetSettingsCopy();
    detail::g_cloneEnabledFast.store(settings.enableSecondaryTaskbarClone, std::memory_order_relaxed);

    detail::RunOnTrayThread(detail::InitOnTrayThread);
    detail::g_initialized = true;
    return true;
}

inline void AfterInit() {
    if (g_process != TargetProcess::Explorer) {
        return;
    }
    if (detail::g_msgWnd && IsWindow(detail::g_msgWnd)) {
        detail::BridgeNotifyDisplayOrSettingsChanged();
    } else {
        detail::RunOnTrayThread(detail::InitOnTrayThread);
    }
}

inline void OnSettingsChanged() {
    if (g_process != TargetProcess::Explorer) {
        return;
    }
    const Settings settings = GetSettingsCopy();
    detail::g_cloneEnabledFast.store(
        !g_unloading.load(std::memory_order_relaxed) && settings.enableSecondaryTaskbarClone,
        std::memory_order_relaxed);
    detail::BridgeNotifyDisplayOrSettingsChanged();
}

inline void BeforeUninit() {
    if (g_process != TargetProcess::Explorer) {
        return;
    }
    if (detail::g_beforeUninitDone.exchange(true)) {
        return;
    }
    detail::g_cloneEnabledFast.store(false, std::memory_order_relaxed);
    detail::g_cloneActive.store(false, std::memory_order_release);
    if (!detail::RunOnTrayThread(detail::CleanupOnTrayThread)) {
        detail::EmergencyCrossThreadCleanup();
    }
}

inline void Uninit() {
    if (g_process != TargetProcess::Explorer) {
        return;
    }
    BeforeUninit();

    g_getMirrorRectForMonitorFn = nullptr;
    g_isOwnMirrorWindowFn = nullptr;
    g_isCloneActiveFn = nullptr;
    g_notifyDisplayOrSettingsChangedFn = nullptr;
    detail::g_initialized = false;
}

}  // namespace edm::clone
// <<< END src/modules/secondary_taskbar_clone.hpp <<<
// >>> BEGIN src/modules/shell_flyouts.hpp <<<

// >>> BEGIN src/common/edm_common.hpp <<<
// <<< END src/common/edm_common.hpp <<<

#include <unordered_map>

namespace edm::flyouts {

namespace detail {

// Explorer (Start Menu positioning via twinui.pcshell.dll)
using ImmersiveMonitorHelper_ConnectToMonitor_Win10_t = bool(WINAPI*)(void* pThis, IUnknown* pMonitor);
inline ImmersiveMonitorHelper_ConnectToMonitor_Win10_t ImmersiveMonitorHelper_ConnectToMonitor_Win10_Original = nullptr;

using ImmersiveMonitorHelper_ConnectToMonitor_Win11_t = bool(WINAPI*)(void* pThis, HWND hWnd, POINT point);
inline ImmersiveMonitorHelper_ConnectToMonitor_Win11_t ImmersiveMonitorHelper_ConnectToMonitor_Win11_Original = nullptr;

using XamlLauncher_ShowStartView_t = HRESULT(WINAPI*)(void* pThis, int immersiveLauncherShowMethod, int immersiveLauncherShowFlags);
inline XamlLauncher_ShowStartView_t XamlLauncher_ShowStartView_Original = nullptr;

using ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_t = HRESULT(WINAPI*)(void* pThis);
inline ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_t ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original = nullptr;

using CActionCenterExperienceManager_GetViewPosition_t = HRESULT(__cdecl*)(void* pThis, RECT* pRect);
inline CActionCenterExperienceManager_GetViewPosition_t CActionCenterExperienceManager_GetViewPosition_Original = nullptr;

inline std::atomic<bool> g_twinUiHooked{false};
inline thread_local bool t_inShowStartView = false;
inline thread_local HMONITOR t_startDestMonitor = nullptr;

// Out-of-proc flyout positioning (StartMenuExperienceHost, ShellExperienceHost, ShellHost, SearchApp, SearchHost)
using SetWindowPos_t = decltype(&SetWindowPos);
inline SetWindowPos_t SetWindowPos_Original = nullptr;

using MonitorFromWindow_t = decltype(&MonitorFromWindow);
inline MonitorFromWindow_t MonitorFromWindow_Original = nullptr;

inline WCHAR g_windowsDir[MAX_PATH]{};
inline UINT g_windowsDirLen = 0;

struct CachedFlyoutSize {
    HMONITOR targetMon = nullptr;
    HMONITOR srcMon = nullptr;
    int lastSrcW = 0;
    int lastSrcH = 0;
    ULONGLONG lastTick = 0;
};

inline std::mutex g_flyoutCacheMutex;
inline std::unordered_map<HWND, CachedFlyoutSize> g_flyoutCache;

inline bool HasClassName(HWND hwnd, PCWSTR expected) {
    if (!hwnd) return false;
    wchar_t cls[128]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, expected) == 0;
}

inline HMODULE GetModuleFromAddress(void* address) {
    HMODULE mod = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            static_cast<PCWSTR>(address),
            &mod)) {
        return nullptr;
    }
    return mod;
}

inline std::wstring GetModulePath(HMODULE mod) {
    if (!mod) return {};
    std::wstring path(MAX_PATH, L'\0');
    while (true) {
        DWORD len = GetModuleFileNameW(mod, path.data(), static_cast<DWORD>(path.size()));
        if (len == 0) return {};
        if (len == path.size()) {
            path.resize(len * 2);
            continue;
        }
        path.resize(len);
        return path;
    }
}

inline bool IsSystemModulePath(PCWSTR path) {
    return path && g_windowsDirLen > 0 &&
           _wcsnicmp(path, g_windowsDir, g_windowsDirLen) == 0 &&
           path[g_windowsDirLen] == L'\\';
}

template <typename... ModuleNames>
[[clang::noinline]] inline bool IsHookCallerFromModule(void* retAddress, ModuleNames... moduleNames) {
    HMODULE expectedModules[] = {GetModuleHandleW(moduleNames)...};
    if (std::all_of(std::begin(expectedModules), std::end(expectedModules),
                    [](HMODULE m) { return m == nullptr; })) {
        return false;
    }

    auto isExpected = [&expectedModules](HMODULE m) {
        return m != nullptr &&
               std::find(std::begin(expectedModules), std::end(expectedModules), m) != std::end(expectedModules);
    };

    HMODULE callerMod = GetModuleFromAddress(retAddress);
    if (isExpected(callerMod)) {
        return true;
    }

    std::wstring callerPath = GetModulePath(callerMod);
    if (!callerPath.empty() && IsSystemModulePath(callerPath.c_str())) {
        return false;
    }

    void* frames[4]{};
    WORD count = CaptureStackBackTrace(3, ARRAYSIZE(frames), frames, nullptr);
    for (WORD i = 0; i < count; ++i) {
        HMODULE mod = GetModuleFromAddress(frames[i]);
        if (isExpected(mod)) {
            return true;
        }
        std::wstring modPath = GetModulePath(mod);
        if (!modPath.empty() && IsSystemModulePath(modPath.c_str())) {
            return false;
        }
    }
    return false;
}

inline HMONITOR ResolveStartMenuDestination(const Settings& settings) {
    return (settings.startMenuLocation == 1)
        ? shared::GetPrimaryMonitor()
        : shared::GetCursorMonitor();
}

inline HRESULT WINAPI XamlLauncher_ShowStartView_Hook(
    void* pThis, int immersiveLauncherShowMethod, int immersiveLauncherShowFlags) {
    const Settings settings = GetSettingsCopy();
    if (!g_unloading.load(std::memory_order_relaxed) && settings.enablePerMonitorFlyouts) {
        HMONITOR destMon = ResolveStartMenuDestination(settings);
        if (destMon) {
            shared::SetSharedFlyoutTarget(destMon, nullptr, shared::FK_Start);
            if (settings.launchFromStartSearchOnActiveMonitor) {
                isolation::ArmShellLaunchMonitor(destMon, 6000);
            }
        }
        t_startDestMonitor = destMon;
    } else {
        t_startDestMonitor = nullptr;
    }

    t_inShowStartView = true;
    HRESULT hr = XamlLauncher_ShowStartView_Original(
        pThis, immersiveLauncherShowMethod, immersiveLauncherShowFlags);
    t_inShowStartView = false;
    t_startDestMonitor = nullptr;
    return hr;
}

inline HRESULT WINAPI ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Hook(void* pThis) {
    auto callOriginal = [pThis]() {
        return ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original(pThis);
    };

    if (!t_inShowStartView || g_unloading.load(std::memory_order_relaxed)) {
        return callOriginal();
    }

    const Settings settings = GetSettingsCopy();
    const bool hasConnect = g_os.isWin10
        ? (ImmersiveMonitorHelper_ConnectToMonitor_Win10_Original != nullptr)
        : (ImmersiveMonitorHelper_ConnectToMonitor_Win11_Original != nullptr);
    if (!settings.enablePerMonitorFlyouts || !hasConnect) {
        return callOriginal();
    }

    HMONITOR destMon = t_startDestMonitor ? t_startDestMonitor : ResolveStartMenuDestination(settings);
    if (!destMon) {
        return callOriginal();
    }

    if (g_os.isWin10) {
        winrt::com_ptr<IUnknown> immMon = shared::GetImmersiveMonitorFromHandle(destMon);
        if (immMon && ImmersiveMonitorHelper_ConnectToMonitor_Win10_Original(pThis, immMon.get())) {
            return S_OK;
        }
        return callOriginal();
    }

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(destMon, &mi)) {
        return callOriginal();
    }

    POINT pt{
        mi.rcMonitor.left + (mi.rcMonitor.right - mi.rcMonitor.left) / 2,
        mi.rcMonitor.top + (mi.rcMonitor.bottom - mi.rcMonitor.top) / 2};
    ImmersiveMonitorHelper_ConnectToMonitor_Win11_Original(pThis, nullptr, pt);
    return S_OK;
}

inline HRESULT __cdecl CActionCenterExperienceManager_GetViewPosition_Hook(void* pThis, RECT* pRect) {
    HRESULT hr = CActionCenterExperienceManager_GetViewPosition_Original(pThis, pRect);
    if (FAILED(hr) || !pRect || g_unloading.load(std::memory_order_relaxed)) {
        return hr;
    }

    const Settings settings = GetSettingsCopy();
    if (!settings.enablePerMonitorFlyouts) {
        return hr;
    }

    HMONITOR targetMon = shared::ResolveFlyoutTargetMonitor(
        2500, nullptr, nullptr, (1u << shared::FK_ActionCenter), true);
    HMONITOR primaryMon = shared::GetPrimaryMonitor();
    HMONITOR currentMon = MonitorFromRect(pRect, MONITOR_DEFAULTTONEAREST);
    if (!targetMon || !primaryMon || !currentMon) {
        return hr;
    }

    MONITORINFO dstMi{};
    dstMi.cbSize = sizeof(dstMi);
    if (!GetMonitorInfoW(targetMon, &dstMi)) {
        return hr;
    }

    if (targetMon == currentMon) {
        const int dstWorkH = std::max<int>(1, dstMi.rcWork.bottom - dstMi.rcWork.top);
        const int rectH = pRect->bottom - pRect->top;
        if (rectH < dstWorkH - 16) {
            pRect->top = dstMi.rcWork.top;
            pRect->bottom = dstMi.rcWork.bottom;
            Wh_Log(L"[flyouts] CActionCenterExperienceManager::GetViewPosition expanded -> (%d,%d)-(%d,%d) on mon=%p",
                   pRect->left, pRect->top, pRect->right, pRect->bottom, reinterpret_cast<void*>(targetMon));
        }
        return hr;
    }

    MONITORINFO srcMi{};
    srcMi.cbSize = sizeof(srcMi);
    if (!GetMonitorInfoW(currentMon, &srcMi)) {
        return hr;
    }

    UINT srcDpiX = 96, srcDpiY = 96, dstDpiX = 96, dstDpiY = 96;
    shared::GetMonitorEffectiveDpi(currentMon, &srcDpiX, &srcDpiY);
    shared::GetMonitorEffectiveDpi(targetMon, &dstDpiX, &dstDpiY);

    *pRect = geom::ComputeFlyoutRect(
        *pRect, srcMi.rcWork, srcDpiX, srcDpiY,
        dstMi.rcWork, dstDpiX, dstDpiY, false, true);

    Wh_Log(L"[flyouts] CActionCenterExperienceManager::GetViewPosition -> (%d,%d)-(%d,%d) on mon=%p",
           pRect->left, pRect->top, pRect->right, pRect->bottom, reinterpret_cast<void*>(targetMon));
    return hr;
}

inline bool HookTwinUiPcShell(HMODULE mod, bool applyNow) {
    if (!mod || g_twinUiHooked.exchange(true)) {
        return true;
    }

    if (g_os.isWin10) {
        // twinui.pcshell.dll
        WindhawkUtils::SYMBOL_HOOK twinuiPcshellDllHooks[] = {
            {
                {LR"(public: bool __cdecl ImmersiveMonitorHelper::ConnectToMonitor(struct IImmersiveMonitor *))"},
                &ImmersiveMonitorHelper_ConnectToMonitor_Win10_Original,
                nullptr,
                true,
            },
            {
                {LR"(public: virtual long __cdecl XamlLauncher::ShowStartView(enum IMMERSIVELAUNCHERSHOWMETHOD,enum IMMERSIVELAUNCHERSHOWFLAGS))"},
                &XamlLauncher_ShowStartView_Original,
                XamlLauncher_ShowStartView_Hook,
                true,
            },
            {
                {LR"(public: long __cdecl ImmersiveMonitorHelper::AdjustMonitorConnectedIfNeeded(void))"},
                &ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original,
                ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Hook,
                true,
            },
            {
                {
                    LR"(private: long __cdecl CActionCenterExperienceManager::GetViewPosition(struct tagRECT &))",
                    LR"(?GetViewPosition@CActionCenterExperienceManager@@AEAAJAEAUtagRECT@@@Z)",
                },
                &CActionCenterExperienceManager_GetViewPosition_Original,
                CActionCenterExperienceManager_GetViewPosition_Hook,
                true,
            },
        };
        if (!WindhawkUtils::HookSymbols(mod, twinuiPcshellDllHooks, ARRAYSIZE(twinuiPcshellDllHooks))) {
            Wh_Log(L"HookSymbols (Win10) failed for twinui.pcshell.dll");
            return false;
        }
    } else {
        // twinui.pcshell.dll
        WindhawkUtils::SYMBOL_HOOK twinuiPcshellDllHooks[] = {
            {
                {LR"(public: bool __cdecl ImmersiveMonitorHelper::ConnectToMonitor(struct HWND__ *,struct tagPOINT))"},
                &ImmersiveMonitorHelper_ConnectToMonitor_Win11_Original,
                nullptr,
                true,
            },
            {
                {LR"(public: virtual long __cdecl XamlLauncher::ShowStartView(enum IMMERSIVELAUNCHERSHOWMETHOD,enum IMMERSIVELAUNCHERSHOWFLAGS))"},
                &XamlLauncher_ShowStartView_Original,
                XamlLauncher_ShowStartView_Hook,
                true,
            },
            {
                {LR"(public: long __cdecl ImmersiveMonitorHelper::AdjustMonitorConnectedIfNeeded(void))"},
                &ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original,
                ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Hook,
                true,
            },
            {
                {
                    LR"(private: long __cdecl CActionCenterExperienceManager::GetViewPosition(struct tagRECT &))",
                    LR"(?GetViewPosition@CActionCenterExperienceManager@@AEAAJAEAUtagRECT@@@Z)",
                },
                &CActionCenterExperienceManager_GetViewPosition_Original,
                CActionCenterExperienceManager_GetViewPosition_Hook,
                true,
            },
        };
        if (!WindhawkUtils::HookSymbols(mod, twinuiPcshellDllHooks, ARRAYSIZE(twinuiPcshellDllHooks))) {
            Wh_Log(L"HookSymbols (Win11) failed for twinui.pcshell.dll");
            return false;
        }
    }

    if (applyNow) {
        Wh_ApplyHookOperations();
    }
    return true;
}

inline void RecordFlyoutSrcSize(HWND hWnd, HMONITOR targetMon, HMONITOR srcMon, int srcW, int srcH) {
    const ULONGLONG now = GetTickCount64();
    std::lock_guard<std::mutex> lock(g_flyoutCacheMutex);
    for (auto it = g_flyoutCache.begin(); it != g_flyoutCache.end();) {
        if (!IsWindow(it->first) || (now - it->second.lastTick) > 60000) {
            it = g_flyoutCache.erase(it);
        } else {
            ++it;
        }
    }
    g_flyoutCache[hWnd] = CachedFlyoutSize{targetMon, srcMon, srcW, srcH, now};
}

inline bool LookupFlyoutCache(HWND hWnd, HMONITOR targetMon, CachedFlyoutSize* outEntry) {
    std::lock_guard<std::mutex> lock(g_flyoutCacheMutex);
    auto it = g_flyoutCache.find(hWnd);
    if (it == g_flyoutCache.end() || it->second.targetMon != targetMon) {
        return false;
    }
    *outEntry = it->second;
    return (outEntry->lastSrcW > 0 && outEntry->lastSrcH > 0);
}

inline bool IsShellExperienceFlyoutThread(HWND hWnd) {
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return true;
    HANDLE hThread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
    if (!hThread) return true;
    PWSTR desc = nullptr;
    bool allow = true;
    if (SUCCEEDED(GetThreadDescription(hThread, &desc)) && desc) {
        if (wcsstr(desc, L"JumpView") != nullptr || wcsstr(desc, L"Toast") != nullptr) {
            allow = false;
        }
        LocalFree(desc);
    }
    CloseHandle(hThread);
    return allow;
}

inline bool IsFullHeightSidebarThread(HWND hWnd) {
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    HANDLE hThread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
    if (!hThread) return false;
    PWSTR desc = nullptr;
    bool isSidebar = false;
    if (SUCCEEDED(GetThreadDescription(hThread, &desc)) && desc) {
        auto containsI = [desc](PCWSTR sub) {
            const size_t slen = wcslen(desc);
            const size_t nlen = wcslen(sub);
            if (slen < nlen) return false;
            for (size_t i = 0; i <= slen - nlen; ++i) {
                if (_wcsnicmp(desc + i, sub, nlen) == 0) return true;
            }
            return false;
        };
        isSidebar = containsI(L"QuickActions") ||
                    containsI(L"ActionCenter") ||
                    containsI(L"NotificationCenter") ||
                    containsI(L"Connect") ||
                    containsI(L"Cast") ||
                    containsI(L"Project") ||
                    containsI(L"Display");
        LocalFree(desc);
    }
    CloseHandle(hThread);
    return isSidebar;
}

inline BOOL RepositionFlyoutSetWindowPos(
    HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags,
    int minW, int minH, bool isLeftAnchored, bool allowFullHeight, HMONITOR targetMon,
    bool allowFromSecondary) {
    RECT curRc{};
    if ((uFlags & SWP_NOMOVE) || (uFlags & SWP_NOSIZE)) {
        if (!GetWindowRect(hWnd, &curRc)) {
            return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
        }
    }

    CachedFlyoutSize cached{};
    const bool hasCached = LookupFlyoutCache(hWnd, targetMon, &cached);

    const int reqX = (uFlags & SWP_NOMOVE) ? curRc.left : X;
    const int reqY = (uFlags & SWP_NOMOVE) ? curRc.top : Y;

    int reqW = 0;
    int reqH = 0;
    if (uFlags & SWP_NOSIZE) {
        if (hasCached) {
            reqW = cached.lastSrcW;
            reqH = cached.lastSrcH;
        } else {
            reqW = curRc.right - curRc.left;
            reqH = curRc.bottom - curRc.top;
        }
    } else {
        reqW = cx;
        reqH = cy;
    }

    if (reqW < minW || reqH < minH) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    const RECT reqRect{reqX, reqY, reqX + reqW, reqY + reqH};
    const HMONITOR primaryMon = shared::GetPrimaryMonitor();
    HMONITOR currentMon = MonitorFromRect(&reqRect, MONITOR_DEFAULTTONEAREST);

    const bool isTargetFollowupResize =
        hasCached && (uFlags & SWP_NOMOVE) && !(uFlags & SWP_NOSIZE) && currentMon == targetMon;
    if (isTargetFollowupResize && cached.srcMon) {
        currentMon = cached.srcMon;
    }

    if (!targetMon || !primaryMon) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    MONITORINFO dstMi{};
    dstMi.cbSize = sizeof(dstMi);
    if (!GetMonitorInfoW(targetMon, &dstMi)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    if (!isTargetFollowupResize) {
        if (currentMon == targetMon) {
            if (allowFullHeight) {
                const int dstWorkW = std::max<int>(1, dstMi.rcWork.right - dstMi.rcWork.left);
                const int dstWorkH = std::max<int>(1, dstMi.rcWork.bottom - dstMi.rcWork.top);
                const bool overflows =
                    reqW > dstWorkW || reqH > dstWorkH ||
                    reqRect.left < dstMi.rcWork.left || reqRect.top < dstMi.rcWork.top ||
                    reqRect.right > dstMi.rcWork.right || reqRect.bottom > dstMi.rcWork.bottom;
                const bool isSidebar = IsFullHeightSidebarThread(hWnd) ||
                    (reqRect.top <= dstMi.rcWork.top + 8 && reqH >= 500 && reqRect.bottom < dstMi.rcWork.bottom - 16);
                const bool sidebarNeedsExpand = isSidebar &&
                    (std::abs(reqRect.top - dstMi.rcWork.top) > 2 ||
                     std::abs(reqRect.bottom - dstMi.rcWork.bottom) > 2);
                if (overflows || sidebarNeedsExpand) {
                    const RECT clamped = isSidebar
                        ? RECT{dstMi.rcWork.right - std::min<int>(reqW, dstWorkW),
                               dstMi.rcWork.top,
                               dstMi.rcWork.right,
                               dstMi.rcWork.bottom}
                        : geom::ClampFlyoutToWorkArea(
                              reqRect, dstMi.rcWork, !isLeftAnchored, allowFullHeight);
                    return SetWindowPos_Original(
                        hWnd,
                        hWndInsertAfter,
                        clamped.left,
                        clamped.top,
                        clamped.right - clamped.left,
                        clamped.bottom - clamped.top,
                        uFlags & ~(SWP_NOSIZE | SWP_NOMOVE));
                }
            }
            return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
        }
        if (!allowFromSecondary && currentMon != primaryMon) {
            return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
        }
    }

    MONITORINFO srcMi{};
    srcMi.cbSize = sizeof(srcMi);
    if (!GetMonitorInfoW(currentMon, &srcMi)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    UINT srcDpiX = 96, srcDpiY = 96, dstDpiX = 96, dstDpiY = 96;
    shared::GetMonitorEffectiveDpi(currentMon, &srcDpiX, &srcDpiY);
    shared::GetMonitorEffectiveDpi(targetMon, &dstDpiX, &dstDpiY);

    RECT effectiveReqRect = reqRect;
    if (isTargetFollowupResize) {
        // Anchor follow-up resize logically at srcWork edge so ComputeFlyoutRect scales & docks to dstWork.
        const int srcWorkW = std::max<int>(1, srcMi.rcWork.right - srcMi.rcWork.left);
        const int clampedW = std::min<int>(reqW, srcWorkW);
        effectiveReqRect.left = isLeftAnchored ? srcMi.rcWork.left : (srcMi.rcWork.right - clampedW);
        effectiveReqRect.right = effectiveReqRect.left + clampedW;
        effectiveReqRect.bottom = srcMi.rcWork.bottom;
        effectiveReqRect.top = srcMi.rcWork.bottom - reqH;
    }

    const RECT dstRect = geom::ComputeFlyoutRect(
        effectiveReqRect, srcMi.rcWork, srcDpiX, srcDpiY,
        dstMi.rcWork, dstDpiX, dstDpiY,
        isLeftAnchored, allowFullHeight);

    if (!(uFlags & SWP_NOSIZE)) {
        RecordFlyoutSrcSize(hWnd, targetMon, currentMon, reqW, reqH);
    }

    return SetWindowPos_Original(
        hWnd,
        hWndInsertAfter,
        dstRect.left,
        dstRect.top,
        dstRect.right - dstRect.left,
        dstRect.bottom - dstRect.top,
        uFlags & ~(SWP_NOSIZE | SWP_NOMOVE));
}

inline BOOL WINAPI SetWindowPos_Hook(
    HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (g_unloading.load(std::memory_order_relaxed) ||
        (uFlags & SWP_HIDEWINDOW) ||
        (uFlags & (SWP_NOMOVE | SWP_NOSIZE)) == (SWP_NOMOVE | SWP_NOSIZE)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    const Settings settings = GetSettingsCopy();
    if (!settings.enablePerMonitorFlyouts) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != GetCurrentProcessId()) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    if (g_process == TargetProcess::StartMenuExperienceHost) {
        if (HasClassName(hWnd, L"Windows.UI.Core.CoreWindow")) {
            uint32_t kind = shared::FK_None;
            HMONITOR targetMon = shared::ResolveFlyoutTargetMonitor(
                2500, nullptr, &kind, (1u << shared::FK_Start));
            if (kind != shared::FK_Start && settings.startMenuLocation == 1) {
                targetMon = shared::GetPrimaryMonitor();
            }
            return RepositionFlyoutSetWindowPos(
                hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags,
                150, 150, true, false, targetMon, settings.startMenuLocation == 1);
        }
    } else if (g_process == TargetProcess::ShellExperienceHost ||
               g_process == TargetProcess::ShellHost) {
        if ((HasClassName(hWnd, L"ControlCenterWindow") ||
             HasClassName(hWnd, L"Windows.UI.Core.CoreWindow")) &&
            IsShellExperienceFlyoutThread(hWnd)) {
            constexpr uint32_t kShellMask =
                (1u << shared::FK_ActionCenter) | (1u << shared::FK_TrayFlyout);
            HMONITOR targetMon = shared::ResolveFlyoutTargetMonitor(
                2500, nullptr, nullptr, kShellMask);
            return RepositionFlyoutSetWindowPos(
                hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags,
                120, 80, false, true, targetMon, false);
        }
    } else if (g_process == TargetProcess::SearchApp ||
               g_process == TargetProcess::SearchHost) {
        if (HasClassName(hWnd, L"Windows.UI.Core.CoreWindow")) {
            HMONITOR targetMon = shared::ResolveFlyoutTargetMonitor(
                2500, nullptr, nullptr, (1u << shared::FK_Search));
            return RepositionFlyoutSetWindowPos(
                hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags,
                200, 200, true, false, targetMon, false);
        }
    }

    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

inline HMONITOR WINAPI MonitorFromWindow_Hook(HWND hWnd, DWORD dwFlags) {
    auto callOriginal = [=]() { return MonitorFromWindow_Original(hWnd, dwFlags); };

    if (dwFlags != MONITOR_DEFAULTTOPRIMARY || g_unloading.load(std::memory_order_relaxed)) {
        return callOriginal();
    }

    const Settings settings = GetSettingsCopy();
    if (!settings.enablePerMonitorFlyouts) {
        return callOriginal();
    }

    if (!IsHookCallerFromModule(__builtin_return_address(0), L"StartMenu.dll", L"StartDocked.dll")) {
        return callOriginal();
    }

    uint32_t kind = shared::FK_None;
    HMONITOR targetMon = shared::ResolveFlyoutTargetMonitor(
        2500, nullptr, &kind, (1u << shared::FK_Start));
    if (kind != shared::FK_Start && settings.startMenuLocation == 1) {
        targetMon = shared::GetPrimaryMonitor();
    }

    HMONITOR primaryMon = shared::GetPrimaryMonitor();
    if (!targetMon || !primaryMon || targetMon == primaryMon) {
        return callOriginal();
    }
    return targetMon;
}

}  // namespace detail

namespace oop_detail {

constexpr DWORD kEventObjectUncloaked = 0x8018;

struct ExeCacheEntry {
    TargetProcess proc = TargetProcess::Unknown;
    ULONGLONG tick = 0;
};

struct OopRepositionEntry {
    HMONITOR targetMon = nullptr;
    RECT lastDstRect{};
    ULONGLONG lastApplyTick = 0;
    uint32_t burstCount = 0;
};

inline SRWLOCK g_oopLock = SRWLOCK_INIT;
inline HMONITOR g_clickTargetMon = nullptr;
inline RECT g_clickTargetAnchor{};
inline uint32_t g_clickTargetKind = shared::FK_None;
inline ULONGLONG g_clickTargetTick = 0;

inline std::unordered_map<DWORD, ExeCacheEntry> g_pidCache;
inline std::unordered_map<HWND, OopRepositionEntry> g_oopRepositioned;
inline std::unordered_set<HWND> g_knownFullHeightSidebars;

inline bool IsFullHeightSidebarWindow(HWND hwnd, const RECT& curRc, const RECT& workRc) {
    if (detail::IsFullHeightSidebarThread(hwnd)) {
        return true;
    }
    bool known = false;
    {
        AcquireSRWLockShared(&g_oopLock);
        known = (g_knownFullHeightSidebars.find(hwnd) != g_knownFullHeightSidebars.end());
        ReleaseSRWLockShared(&g_oopLock);
    }
    if (known) {
        return true;
    }
    return (curRc.top <= workRc.top + 8 &&
            (curRc.bottom - curRc.top) >= 500 &&
            curRc.bottom < workRc.bottom - 16);
}

inline std::atomic<bool> g_oopStopping{false};
inline std::atomic<HWINEVENTHOOK> g_hookShow{nullptr};
inline std::atomic<HWINEVENTHOOK> g_hookUncloak{nullptr};
inline std::atomic<HWINEVENTHOOK> g_hookLoc{nullptr};
inline std::atomic<HWINEVENTHOOK> g_hookFg{nullptr};
inline HWND g_oopMsgWnd = nullptr;
inline wchar_t g_oopMsgWndClass[64]{};
inline bool g_oopClassRegistered = false;
inline HANDLE g_oopBootstrapThread = nullptr;
inline std::atomic<UINT> g_oopTrayRunMsg{0};

inline HMODULE GetOwnModule() {
    HMODULE mod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<PCWSTR>(&GetOwnModule),
        &mod);
    return mod;
}

inline void NoteExplorerFlyoutTargetImpl(HMONITOR mon, const RECT* anchor, uint32_t kind) {
    AcquireSRWLockExclusive(&g_oopLock);
    g_clickTargetMon = mon;
    if (anchor) g_clickTargetAnchor = *anchor;
    else SetRectEmpty(&g_clickTargetAnchor);
    g_clickTargetKind = kind;
    g_clickTargetTick = GetTickCount64();
    ReleaseSRWLockExclusive(&g_oopLock);
}

inline TargetProcess ClassifyProcessByPid(DWORD pid) {
    if (!pid || pid == GetCurrentProcessId()) {
        return TargetProcess::Unknown;
    }
    const ULONGLONG now = GetTickCount64();
    {
        AcquireSRWLockShared(&g_oopLock);
        auto it = g_pidCache.find(pid);
        if (it != g_pidCache.end() && (now - it->second.tick) < 15000) {
            TargetProcess p = it->second.proc;
            ReleaseSRWLockShared(&g_oopLock);
            return p;
        }
        ReleaseSRWLockShared(&g_oopLock);
    }

    TargetProcess detected = TargetProcess::Unknown;
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (hProc) {
        wchar_t path[MAX_PATH * 2]{};
        DWORD len = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(hProc, 0, path, &len) && len > 0) {
            const wchar_t* slash = wcsrchr(path, L'\\');
            const wchar_t* name = slash ? slash + 1 : path;
            if (_wcsicmp(name, L"ShellExperienceHost.exe") == 0) detected = TargetProcess::ShellExperienceHost;
            else if (_wcsicmp(name, L"ShellHost.exe") == 0) detected = TargetProcess::ShellHost;
            else if (_wcsicmp(name, L"SearchApp.exe") == 0) detected = TargetProcess::SearchApp;
            else if (_wcsicmp(name, L"SearchHost.exe") == 0) detected = TargetProcess::SearchHost;
            else if (_wcsicmp(name, L"StartMenuExperienceHost.exe") == 0) detected = TargetProcess::StartMenuExperienceHost;
            else if (_wcsicmp(name, L"EarTrumpet.exe") == 0) detected = TargetProcess::EarTrumpet;
        }
        CloseHandle(hProc);
    }

    AcquireSRWLockExclusive(&g_oopLock);
    if (g_pidCache.size() > 256) {
        for (auto it = g_pidCache.begin(); it != g_pidCache.end();) {
            if ((now - it->second.tick) > 15000) it = g_pidCache.erase(it);
            else ++it;
        }
        if (g_pidCache.size() > 256) g_pidCache.clear();
    }
    g_pidCache[pid] = ExeCacheEntry{detected, now};
    ReleaseSRWLockExclusive(&g_oopLock);
    return detected;
}

inline HMONITOR ResolveOopFlyoutTarget(TargetProcess hostProc, const Settings& settings) {
    if (hostProc == TargetProcess::StartMenuExperienceHost && settings.startMenuLocation == 1) {
        return shared::GetPrimaryMonitor();
    }

    uint32_t allowedMask = 0;
    if (hostProc == TargetProcess::ShellExperienceHost || hostProc == TargetProcess::ShellHost) {
        allowedMask = (1u << shared::FK_ActionCenter) | (1u << shared::FK_TrayFlyout);
    } else if (hostProc == TargetProcess::SearchApp || hostProc == TargetProcess::SearchHost) {
        allowedMask = (1u << shared::FK_Search);
    } else if (hostProc == TargetProcess::StartMenuExperienceHost) {
        allowedMask = (1u << shared::FK_Start);
    } else if (hostProc == TargetProcess::EarTrumpet) {
        allowedMask = (1u << shared::FK_TrayFlyout);
    }

    const ULONGLONG now = GetTickCount64();
    HMONITOR clickMon = nullptr;
    AcquireSRWLockShared(&g_oopLock);
    if (g_clickTargetMon != nullptr &&
        now >= g_clickTargetTick &&
        (now - g_clickTargetTick) <= 1500 &&
        (allowedMask & (1u << g_clickTargetKind)) != 0) {
        clickMon = g_clickTargetMon;
    }
    ReleaseSRWLockShared(&g_oopLock);

    if (clickMon) {
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(clickMon, &mi)) {
            return clickMon;
        }
    }
    return shared::GetCursorMonitor();
}

inline void HandleOopFlyoutWindow(HWND hwnd, DWORD event) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd)) {
        return;
    }

    const Settings settings = GetSettingsCopy();
    if (!settings.enablePerMonitorFlyouts) {
        return;
    }

    wchar_t cls[128]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        return;
    }
    const bool isCoreWnd = (_wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0);
    const bool isCtrlCenter = (_wcsicmp(cls, L"ControlCenterWindow") == 0);
    const bool isEarTrumpetClass = (_wcsnicmp(cls, L"HwndWrapper[EarTrumpet", 22) == 0);
    if (!isCoreWnd && !isCtrlCenter && !isEarTrumpetClass) {
        return;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    const TargetProcess hostProc = ClassifyProcessByPid(pid);
    if (hostProc == TargetProcess::Unknown) {
        return;
    }
    if (hostProc == TargetProcess::EarTrumpet && !isEarTrumpetClass) {
        return;
    }
    if (hostProc != TargetProcess::EarTrumpet && isEarTrumpetClass) {
        return;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return;
    }

    if ((hostProc == TargetProcess::ShellExperienceHost || hostProc == TargetProcess::ShellHost) &&
        !detail::IsShellExperienceFlyoutThread(hwnd)) {
        return;
    }

    RECT curRc{};
    if (!GetWindowRect(hwnd, &curRc)) {
        return;
    }
    const int curW = curRc.right - curRc.left;
    const int curH = curRc.bottom - curRc.top;

    if (hostProc == TargetProcess::EarTrumpet) {
        // Skip titled EarTrumpet Settings window; only reposition compact borderless tray flyouts.
        if ((GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CAPTION) != 0) {
            return;
        }
        if (curW < 200 || curW > 700 || curH < 80 || curH > 950) {
            return;
        }
    } else {
        const int minW = (hostProc == TargetProcess::SearchApp || hostProc == TargetProcess::SearchHost) ? 200 : 120;
        const int minH = (hostProc == TargetProcess::SearchApp || hostProc == TargetProcess::SearchHost) ? 200 : 80;
        if (curW < minW || curH < minH) {
            return;
        }
    }

    const HMONITOR currentMon = MonitorFromRect(&curRc, MONITOR_DEFAULTTONEAREST);
    const HMONITOR targetMon = ResolveOopFlyoutTarget(hostProc, settings);
    if (!currentMon || !targetMon) {
        return;
    }

    MONITORINFO dstMi{};
    dstMi.cbSize = sizeof(dstMi);
    if (!GetMonitorInfoW(targetMon, &dstMi)) {
        return;
    }

    MONITORINFO curMonMi{};
    curMonMi.cbSize = sizeof(curMonMi);
    if ((hostProc == TargetProcess::ShellExperienceHost || hostProc == TargetProcess::ShellHost) &&
        GetMonitorInfoW(currentMon, &curMonMi)) {
        const int curWorkH = std::max<int>(1, curMonMi.rcWork.bottom - curMonMi.rcWork.top);
        if (curRc.top <= curMonMi.rcWork.top + 12 && curH >= curWorkH - 24) {
            AcquireSRWLockExclusive(&g_oopLock);
            g_knownFullHeightSidebars.insert(hwnd);
            ReleaseSRWLockExclusive(&g_oopLock);
        }
    }

    const HMONITOR primaryMon = shared::GetPrimaryMonitor();
    const bool isSameMonClamp = (currentMon == targetMon);
    bool isSidebarSameMonExpand = false;
    if (isSameMonClamp) {
        if (hostProc != TargetProcess::ShellExperienceHost &&
            hostProc != TargetProcess::ShellHost &&
            hostProc != TargetProcess::EarTrumpet) {
            return;
        }
        const int dstWorkW = std::max<int>(1, dstMi.rcWork.right - dstMi.rcWork.left);
        const int dstWorkH = std::max<int>(1, dstMi.rcWork.bottom - dstMi.rcWork.top);
        const bool overflows =
            curW > dstWorkW || curH > dstWorkH ||
            curRc.left < dstMi.rcWork.left || curRc.top < dstMi.rcWork.top ||
            curRc.right > dstMi.rcWork.right || curRc.bottom > dstMi.rcWork.bottom;

        if (hostProc == TargetProcess::EarTrumpet) {
            bool misaligned = false;
            if (primaryMon && targetMon != primaryMon) {
                const bool topTaskbar = (dstMi.rcWork.top > dstMi.rcMonitor.top);
                misaligned =
                    std::abs(curRc.right - dstMi.rcWork.right) > 2 ||
                    (topTaskbar ? (std::abs(curRc.top - dstMi.rcWork.top) > 2)
                                : (std::abs(curRc.bottom - dstMi.rcWork.bottom) > 2));
            }
            if (!overflows && !misaligned) {
                return;
            }
        } else {
            const bool isSidebar = IsFullHeightSidebarWindow(hwnd, curRc, dstMi.rcWork);
            const bool sidebarNeedsExpand = isSidebar &&
                (std::abs(curRc.top - dstMi.rcWork.top) > 2 ||
                 std::abs(curRc.bottom - dstMi.rcWork.bottom) > 2 ||
                 std::abs(curRc.right - dstMi.rcWork.right) > 2);
            if (!overflows && !sidebarNeedsExpand) {
                return;
            }
            isSidebarSameMonExpand = isSidebar;
        }
    }

    const ULONGLONG now = GetTickCount64();
    {
        AcquireSRWLockExclusive(&g_oopLock);
        for (auto it = g_oopRepositioned.begin(); it != g_oopRepositioned.end();) {
            if (!IsWindow(it->first) || (now - it->second.lastApplyTick) > 60000) {
                it = g_oopRepositioned.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = g_knownFullHeightSidebars.begin(); it != g_knownFullHeightSidebars.end();) {
            if (!IsWindow(*it)) {
                it = g_knownFullHeightSidebars.erase(it);
            } else {
                ++it;
            }
        }
        auto it = g_oopRepositioned.find(hwnd);
        if (it != g_oopRepositioned.end()) {
            if ((now - it->second.lastApplyTick) < 15) {
                ReleaseSRWLockExclusive(&g_oopLock);
                return;
            }
            if ((now - it->second.lastApplyTick) < 1000 && it->second.burstCount >= 8) {
                ReleaseSRWLockExclusive(&g_oopLock);
                return;
            }
        }
        ReleaseSRWLockExclusive(&g_oopLock);
    }

    RECT dstRect{};
    if (hostProc == TargetProcess::EarTrumpet) {
        const int dstWorkW = std::max<int>(1, dstMi.rcWork.right - dstMi.rcWork.left);
        const int dstWorkH = std::max<int>(1, dstMi.rcWork.bottom - dstMi.rcWork.top);
        const int clampedW = std::min<int>(curW, dstWorkW);
        const int clampedH = std::min<int>(curH, dstWorkH);
        const bool topTaskbar = (dstMi.rcWork.top > dstMi.rcMonitor.top);
        const int dstX = dstMi.rcWork.right - clampedW;
        const int dstY = topTaskbar ? dstMi.rcWork.top : (dstMi.rcWork.bottom - clampedH);
        dstRect = {dstX, dstY, dstX + clampedW, dstY + clampedH};
    } else if (isSameMonClamp) {
        if (isSidebarSameMonExpand) {
            const int dstWorkW = std::max<int>(1, dstMi.rcWork.right - dstMi.rcWork.left);
            const int clampedW = std::min<int>(curW, dstWorkW);
            dstRect = {dstMi.rcWork.right - clampedW, dstMi.rcWork.top, dstMi.rcWork.right, dstMi.rcWork.bottom};
        } else {
            dstRect = geom::ClampFlyoutToWorkArea(curRc, dstMi.rcWork, true, true);
        }
    } else {
        MONITORINFO srcMi{};
        srcMi.cbSize = sizeof(srcMi);
        if (!GetMonitorInfoW(currentMon, &srcMi)) {
            return;
        }

        UINT srcDpiX = 96, srcDpiY = 96, dstDpiX = 96, dstDpiY = 96;
        shared::GetMonitorEffectiveDpi(currentMon, &srcDpiX, &srcDpiY);
        shared::GetMonitorEffectiveDpi(targetMon, &dstDpiX, &dstDpiY);

        const bool isLeftAnchored =
            (hostProc == TargetProcess::SearchApp ||
             hostProc == TargetProcess::SearchHost ||
             hostProc == TargetProcess::StartMenuExperienceHost);
        const bool allowFullHeight =
            (hostProc == TargetProcess::ShellExperienceHost ||
             hostProc == TargetProcess::ShellHost);

        dstRect = geom::ComputeFlyoutRect(
            curRc, srcMi.rcWork, srcDpiX, srcDpiY,
            dstMi.rcWork, dstDpiX, dstDpiY,
            isLeftAnchored, allowFullHeight);
    }

    const int dstW = std::max<int>(1, dstRect.right - dstRect.left);
    const int dstH = std::max<int>(1, dstRect.bottom - dstRect.top);

    {
        AcquireSRWLockExclusive(&g_oopLock);
        auto& entry = g_oopRepositioned[hwnd];
        if ((now - entry.lastApplyTick) > 1000 || entry.targetMon != targetMon) {
            entry.burstCount = 0;
        }
        entry.targetMon = targetMon;
        entry.lastDstRect = dstRect;
        entry.lastApplyTick = now;
        entry.burstCount++;
        ReleaseSRWLockExclusive(&g_oopLock);
    }

    SetWindowPos(
        hwnd,
        nullptr,
        dstRect.left,
        dstRect.top,
        dstW,
        dstH,
        SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);

    Wh_Log(L"[flyouts] Repositioned proc=%d hwnd=%p evt=0x%X mon %p -> %p (%d,%d %dx%d)%ls",
           static_cast<int>(hostProc), reinterpret_cast<void*>(hwnd), event,
           reinterpret_cast<void*>(currentMon), reinterpret_cast<void*>(targetMon),
           dstRect.left, dstRect.top, dstW, dstH,
           isSameMonClamp ? L" [clamped]" : L"");
}

inline void CALLBACK OopWinEventProc(
    HWINEVENTHOOK /*hHook*/, DWORD event, HWND hwnd,
    LONG idObject, LONG idChild, DWORD /*idThread*/, DWORD /*time*/) {
    if (g_unloading.load(std::memory_order_acquire) ||
        g_oopStopping.load(std::memory_order_acquire)) {
        return;
    }
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) {
        return;
    }
    HandleOopFlyoutWindow(hwnd, event);
}

inline LRESULT CALLBACK OopMsgWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    return DefWindowProcW(hwnd, msg, wp, lp);
}

inline void InstallOopHooksOnTrayThread() {
    if (g_unloading.load(std::memory_order_acquire) ||
        g_oopStopping.load(std::memory_order_acquire)) {
        return;
    }
    if (g_hookShow.load(std::memory_order_acquire) != nullptr) {
        return;
    }

    HMODULE hMod = GetOwnModule();
    if (!g_oopMsgWnd) {
        swprintf_s(g_oopMsgWndClass, L"EDM_FlyoutOopMsgWnd_%p", reinterpret_cast<void*>(hMod));
        WNDCLASSW wc{};
        wc.lpfnWndProc = OopMsgWndProc;
        wc.hInstance = hMod;
        wc.lpszClassName = g_oopMsgWndClass;
        if (RegisterClassW(&wc) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
            g_oopClassRegistered = true;
            g_oopMsgWnd = CreateWindowExW(
                0, g_oopMsgWndClass, L"", 0, 0, 0, 0, 0,
                HWND_MESSAGE, nullptr, hMod, nullptr);
        }
    }

    auto installOne = [](DWORD eMin, DWORD eMax) -> HWINEVENTHOOK {
        return SetWinEventHook(eMin, eMax, nullptr, OopWinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    };
    g_hookShow.store(installOne(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW), std::memory_order_release);
    g_hookUncloak.store(installOne(kEventObjectUncloaked, kEventObjectUncloaked), std::memory_order_release);
    g_hookLoc.store(installOne(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE), std::memory_order_release);
    g_hookFg.store(installOne(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND), std::memory_order_release);

    Wh_Log(L"[flyouts] Explorer OOP WinEvent repositioner installed on tray tid=%lu (show=%p uncloak=%p loc=%p fg=%p)",
           GetCurrentThreadId(),
           reinterpret_cast<void*>(g_hookShow.load()),
           reinterpret_cast<void*>(g_hookUncloak.load()),
           reinterpret_cast<void*>(g_hookLoc.load()),
           reinterpret_cast<void*>(g_hookFg.load()));
}

inline void UninstallOopHooksOnTrayThread() {
    if (HWINEVENTHOOK h = g_hookShow.exchange(nullptr, std::memory_order_acq_rel)) UnhookWinEvent(h);
    if (HWINEVENTHOOK h = g_hookUncloak.exchange(nullptr, std::memory_order_acq_rel)) UnhookWinEvent(h);
    if (HWINEVENTHOOK h = g_hookLoc.exchange(nullptr, std::memory_order_acq_rel)) UnhookWinEvent(h);
    if (HWINEVENTHOOK h = g_hookFg.exchange(nullptr, std::memory_order_acq_rel)) UnhookWinEvent(h);

    if (g_oopMsgWnd) {
        DestroyWindow(g_oopMsgWnd);
        g_oopMsgWnd = nullptr;
    }
    if (g_oopClassRegistered) {
        UnregisterClassW(g_oopMsgWndClass, GetOwnModule());
        g_oopClassRegistered = false;
    }
}

inline LRESULT CALLBACK OopTrayCallWndProc(int nCode, WPARAM wp, LPARAM lp) {
    if (nCode == HC_ACTION) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lp);
        const UINT msg = g_oopTrayRunMsg.load(std::memory_order_acquire);
        if (cwp && msg && cwp->message == msg && cwp->lParam == 0x45444D33) {
            auto fn = reinterpret_cast<void (*)()>(cwp->wParam);
            if (fn) fn();
        }
    }
    return CallNextHookEx(nullptr, nCode, wp, lp);
}

inline bool RunOnTrayThread(void (*fn)()) {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray) return false;
    DWORD pid = 0;
    const DWORD tid = GetWindowThreadProcessId(tray, &pid);
    if (!tid || pid != GetCurrentProcessId()) return false;
    if (tid == GetCurrentThreadId()) {
        fn();
        return true;
    }
    UINT msg = g_oopTrayRunMsg.load(std::memory_order_acquire);
    if (!msg) {
        msg = RegisterWindowMessageW(L"EDM_FlyoutOopTrayRun");
        g_oopTrayRunMsg.store(msg, std::memory_order_release);
    }
    HHOOK hk = SetWindowsHookExW(WH_CALLWNDPROC, OopTrayCallWndProc, GetOwnModule(), tid);
    if (!hk) return false;
    DWORD_PTR res = 0;
    LRESULT sent = SendMessageTimeoutW(
        tray, msg, reinterpret_cast<WPARAM>(fn), 0x45444D33,
        SMTO_ABORTIFHUNG | SMTO_BLOCK, 2000, &res);
    UnhookWindowsHookEx(hk);
    return sent != 0;
}

inline DWORD WINAPI BootstrapOopThread(LPVOID) {
    for (int i = 0; i < 150; ++i) {
        if (g_unloading.load(std::memory_order_acquire) ||
            g_oopStopping.load(std::memory_order_acquire) ||
            g_hookShow.load(std::memory_order_acquire) != nullptr) {
            return 0;
        }
        if (RunOnTrayThread(&InstallOopHooksOnTrayThread) &&
            g_hookShow.load(std::memory_order_acquire) != nullptr) {
            return 0;
        }
        Sleep(100);
    }
    return 0;
}

}  // namespace oop_detail

inline void OnLateModuleLoaded(HMODULE mod, PCWSTR libFileName) {
    if (g_process != TargetProcess::Explorer || !mod || (reinterpret_cast<ULONG_PTR>(mod) & 3)) {
        return;
    }
    if (detail::g_twinUiHooked.load(std::memory_order_relaxed)) {
        return;
    }

    bool match = (mod == GetModuleHandleW(L"twinui.pcshell.dll"));
    if (!match && libFileName) {
        const wchar_t* slash = wcsrchr(libFileName, L'\\');
        const wchar_t* base = slash ? slash + 1 : libFileName;
        match = (_wcsicmp(base, L"twinui.pcshell.dll") == 0);
    }

    if (match) {
        detail::HookTwinUiPcShell(mod, true);
    }
}

inline bool Init() {
    if (g_process == TargetProcess::Explorer) {
        oop_detail::g_oopStopping.store(false, std::memory_order_release);
        if (!oop_detail::g_oopTrayRunMsg.load(std::memory_order_acquire)) {
            oop_detail::g_oopTrayRunMsg.store(
                RegisterWindowMessageW(L"EDM_FlyoutOopTrayRun"), std::memory_order_release);
        }
        g_noteExplorerFlyoutTargetFn = &oop_detail::NoteExplorerFlyoutTargetImpl;

        RegisterLateModuleCallback(OnLateModuleLoaded);
        if (HMODULE hTwinUi = GetModuleHandleW(L"twinui.pcshell.dll")) {
            detail::HookTwinUiPcShell(hTwinUi, false);
        }

        if (!oop_detail::RunOnTrayThread(&oop_detail::InstallOopHooksOnTrayThread) ||
            oop_detail::g_hookShow.load(std::memory_order_acquire) == nullptr) {
            oop_detail::g_oopBootstrapThread = CreateThread(
                nullptr, 0, oop_detail::BootstrapOopThread, nullptr, 0, nullptr);
        }
        return true;
    }

    if (g_process == TargetProcess::StartMenuExperienceHost) {
        detail::g_windowsDirLen = GetSystemWindowsDirectoryW(
            detail::g_windowsDir, ARRAYSIZE(detail::g_windowsDir));
        if (detail::g_windowsDirLen >= ARRAYSIZE(detail::g_windowsDir)) {
            detail::g_windowsDirLen = 0;
        }
        WindhawkUtils::SetFunctionHook(
            SetWindowPos, detail::SetWindowPos_Hook, &detail::SetWindowPos_Original);
        WindhawkUtils::SetFunctionHook(
            MonitorFromWindow, detail::MonitorFromWindow_Hook, &detail::MonitorFromWindow_Original);
        return true;
    }

    if (g_process == TargetProcess::ShellExperienceHost ||
        g_process == TargetProcess::ShellHost ||
        g_process == TargetProcess::SearchApp ||
        g_process == TargetProcess::SearchHost) {
        WindhawkUtils::SetFunctionHook(
            SetWindowPos, detail::SetWindowPos_Hook, &detail::SetWindowPos_Original);
        return true;
    }

    return true;
}

inline void AfterInit() {
    if (g_process == TargetProcess::Explorer && !detail::g_twinUiHooked.load(std::memory_order_relaxed)) {
        if (HMODULE hTwinUi = GetModuleHandleW(L"twinui.pcshell.dll")) {
            detail::HookTwinUiPcShell(hTwinUi, true);
        }
    }
}

inline void OnSettingsChanged() {}

inline void BeforeUninit() {
    if (g_process == TargetProcess::Explorer) {
        oop_detail::g_oopStopping.store(true, std::memory_order_release);
        g_noteExplorerFlyoutTargetFn = nullptr;
        if (oop_detail::g_oopBootstrapThread) {
            WaitForSingleObject(oop_detail::g_oopBootstrapThread, 2000);
            CloseHandle(oop_detail::g_oopBootstrapThread);
            oop_detail::g_oopBootstrapThread = nullptr;
        }
        if (!oop_detail::RunOnTrayThread(&oop_detail::UninstallOopHooksOnTrayThread)) {
            if (HWINEVENTHOOK h = oop_detail::g_hookShow.exchange(nullptr, std::memory_order_acq_rel)) UnhookWinEvent(h);
            if (HWINEVENTHOOK h = oop_detail::g_hookUncloak.exchange(nullptr, std::memory_order_acq_rel)) UnhookWinEvent(h);
            if (HWINEVENTHOOK h = oop_detail::g_hookLoc.exchange(nullptr, std::memory_order_acq_rel)) UnhookWinEvent(h);
            if (HWINEVENTHOOK h = oop_detail::g_hookFg.exchange(nullptr, std::memory_order_acq_rel)) UnhookWinEvent(h);
            if (oop_detail::g_oopMsgWnd && IsWindow(oop_detail::g_oopMsgWnd)) {
                PostMessageW(oop_detail::g_oopMsgWnd, WM_CLOSE, 0, 0);
            }
            oop_detail::g_oopMsgWnd = nullptr;
        }
        AcquireSRWLockExclusive(&oop_detail::g_oopLock);
        oop_detail::g_pidCache.clear();
        oop_detail::g_oopRepositioned.clear();
        oop_detail::g_knownFullHeightSidebars.clear();
        ReleaseSRWLockExclusive(&oop_detail::g_oopLock);
    }

    std::lock_guard<std::mutex> lock(detail::g_flyoutCacheMutex);
    detail::g_flyoutCache.clear();
}

inline void Uninit() {
    BeforeUninit();
}

}  // namespace edm::flyouts
// <<< END src/modules/shell_flyouts.hpp <<<
// >>> BEGIN src/modules/alt_tab_per_monitor.hpp <<<

// >>> BEGIN src/common/edm_common.hpp <<<
// <<< END src/common/edm_common.hpp <<<

namespace edm::alt_tab {

// ============================================================================
// Module 4: Per-Monitor Alt+Tab (Explorer.exe only, twinui.pcshell.dll)
// ============================================================================

inline constexpr ULONGLONG kDeltaThreshold = 80;

inline std::atomic<DWORD> g_threadIdForAltTabCreateFrame{0};
inline std::atomic<DWORD> g_threadIdForAltTabCreateInstance{0};
inline std::atomic<DWORD> g_threadIdForAltTabShow{0};
inline std::atomic<DWORD> g_lastThreadIdForAltTab{0};
inline std::atomic<ULONGLONG> g_altTabTickCount{0};
inline std::atomic<HMONITOR> g_snapshotTargetMonitor{nullptr};
inline std::atomic<HMONITOR> g_snapshotLocationMonitor{nullptr};

inline std::atomic<bool> g_hooksAttempted{false};

inline void* g_win32AppViewVtable = nullptr;
inline void* g_winRTAppViewVtable = nullptr;

using AppViewGetNativeWindow_t = HRESULT(__cdecl*)(void* pThis, HWND* windowHandle);
inline AppViewGetNativeWindow_t g_win32AppViewGetNativeWindow = nullptr;
inline AppViewGetNativeWindow_t g_winRTAppViewGetNativeWindow = nullptr;

inline bool IsWinKeyPressed() {
    return (::GetAsyncKeyState(VK_LWIN) & 0x8000) != 0 ||
           (::GetAsyncKeyState(VK_RWIN) & 0x8000) != 0;
}

inline HMONITOR SnapshotCursorMonitor() {
    POINT pt{};
    if (!::GetCursorPos(&pt)) {
        return nullptr;
    }
    return ::MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
}

inline bool IsPrimaryMonitor(HMONITOR hMon) {
    if (!hMon) {
        return false;
    }
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    return ::GetMonitorInfoW(hMon, &mi) && (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
}

inline bool ShouldFilterAltTabWindows(const Settings& s, HMONITOR snapshotMon) {
    if (!s.enablePerMonitorAltTab || !snapshotMon) {
        return false;
    }
    const int windowsScope = IsWinKeyPressed() ? s.winAltTabWindows : s.altTabWindows;
    if (windowsScope == 1) {  // allMonitors
        return false;
    }
    if (windowsScope == 2 && IsPrimaryMonitor(snapshotMon)) {  // cursorMonitorExceptPrimary
        return false;
    }
    return true;
}

inline HRESULT GetWindowHandleFromApplicationView(void* applicationView,
                                                  HWND* windowHandle) {
    if (!applicationView || !windowHandle) {
        return E_INVALIDARG;
    }
    *windowHandle = nullptr;
    void* vtable = *reinterpret_cast<void**>(applicationView);
    if (!vtable) {
        return E_FAIL;
    }
    if (vtable == g_win32AppViewVtable && g_win32AppViewGetNativeWindow) {
        return g_win32AppViewGetNativeWindow(applicationView, windowHandle);
    }
    if (vtable == g_winRTAppViewVtable && g_winRTAppViewGetNativeWindow) {
        return g_winRTAppViewGetNativeWindow(applicationView, windowHandle);
    }
    return E_FAIL;
}

inline winrt::com_ptr<IUnknown> GetImmersiveMonitorFromHandle(HMONITOR monitorHandle) {
    return edm::shared::GetImmersiveMonitorFromHandle(monitorHandle);
}

// ============================================================================
// Hooks
// ============================================================================

using CVirtualDesktop_IsViewVisible_t = HRESULT(__cdecl*)(void* pThis,
                                                          void* applicationView,
                                                          BOOL* isVisible);
inline CVirtualDesktop_IsViewVisible_t CVirtualDesktop_IsViewVisible_Original = nullptr;

inline HRESULT __cdecl CVirtualDesktop_IsViewVisible_Hook(void* pThis,
                                                          void* applicationView,
                                                          BOOL* isVisible) {
    const HRESULT ret = CVirtualDesktop_IsViewVisible_Original(pThis, applicationView, isVisible);
    if (FAILED(ret) || !isVisible || !*isVisible) {
        return ret;
    }

    const DWORD tid = ::GetCurrentThreadId();
    const bool inCreateInstance =
        g_threadIdForAltTabCreateInstance.load(std::memory_order_acquire) == tid;
    const bool inShow =
        g_threadIdForAltTabShow.load(std::memory_order_acquire) == tid;

    if (!inCreateInstance && !inShow) {
        const ULONGLONG now = ::GetTickCount64();
        const ULONGLONG startTick = g_altTabTickCount.load(std::memory_order_acquire);
        if (g_lastThreadIdForAltTab.load(std::memory_order_acquire) != tid ||
            now < startTick ||
            (now - startTick) > kDeltaThreshold) {
            return ret;
        }
    }

    const HMONITOR targetMon = g_snapshotTargetMonitor.load(std::memory_order_acquire);
    if (!targetMon) {
        return ret;
    }

    HWND windowHandle = nullptr;
    if (FAILED(GetWindowHandleFromApplicationView(applicationView, &windowHandle)) ||
        !windowHandle) {
        return ret;
    }

    const HMONITOR windowMon = edm::shared::GetWindowMonitorSafe(windowHandle);
    if (windowMon != targetMon) {
        *isVisible = FALSE;
    }
    return ret;
}

using XamlAltTabViewHost_Show_t = HRESULT(__cdecl*)(void* pThis,
                                                   void* monitor,
                                                   int flags,
                                                   void* applicationView);
inline XamlAltTabViewHost_Show_t XamlAltTabViewHost_Show_Original = nullptr;

inline HRESULT __cdecl XamlAltTabViewHost_Show_Hook(void* pThis,
                                                    void* monitor,
                                                    int flags,
                                                    void* applicationView) {
    const Settings s = edm::GetSettingsCopy();
    const DWORD tid = ::GetCurrentThreadId();

    if (!s.enablePerMonitorAltTab) {
        if (g_lastThreadIdForAltTab.load(std::memory_order_acquire) == tid) {
            g_lastThreadIdForAltTab.store(0, std::memory_order_release);
        }
        return XamlAltTabViewHost_Show_Original(pThis, monitor, flags, applicationView);
    }

    const HMONITOR cursorMon = SnapshotCursorMonitor();
    const bool isWin = IsWinKeyPressed();
    const int location = isWin ? s.winAltTabLocation : s.altTabLocation;

    winrt::com_ptr<IUnknown> targetMonitor;
    if (location == 0 && cursorMon) {  // 0 = cursor
        targetMonitor = GetImmersiveMonitorFromHandle(cursorMon);
    }

    if (ShouldFilterAltTabWindows(s, cursorMon)) {
        g_snapshotTargetMonitor.store(cursorMon, std::memory_order_release);
        g_threadIdForAltTabShow.store(tid, std::memory_order_release);
        g_lastThreadIdForAltTab.store(tid, std::memory_order_release);
        g_altTabTickCount.store(::GetTickCount64(), std::memory_order_release);
    } else {
        g_snapshotTargetMonitor.store(nullptr, std::memory_order_release);
        if (g_lastThreadIdForAltTab.load(std::memory_order_acquire) == tid) {
            g_lastThreadIdForAltTab.store(0, std::memory_order_release);
        }
    }

    const HRESULT ret = XamlAltTabViewHost_Show_Original(
        pThis, targetMonitor ? targetMonitor.get() : monitor, flags, applicationView);

    if (g_threadIdForAltTabShow.load(std::memory_order_acquire) == tid) {
        g_threadIdForAltTabShow.store(0, std::memory_order_release);
    }
    return ret;
}

using CAltTabViewHost_Show_t = HRESULT(__cdecl*)(void* pThis,
                                                void* param1,
                                                int param2,
                                                void* param3);
inline CAltTabViewHost_Show_t CAltTabViewHost_Show_Original = nullptr;

inline HRESULT __cdecl CAltTabViewHost_Show_Hook(void* pThis,
                                                 void* param1,
                                                 int param2,
                                                 void* param3) {
    const Settings s = edm::GetSettingsCopy();
    const DWORD tid = ::GetCurrentThreadId();

    if (!s.enablePerMonitorAltTab) {
        if (g_lastThreadIdForAltTab.load(std::memory_order_acquire) == tid) {
            g_lastThreadIdForAltTab.store(0, std::memory_order_release);
        }
        return CAltTabViewHost_Show_Original(pThis, param1, param2, param3);
    }

    const HMONITOR cursorMon = SnapshotCursorMonitor();
    const bool isWin = IsWinKeyPressed();
    const int location = isWin ? s.winAltTabLocation : s.altTabLocation;

    if (location == 0 && cursorMon) {  // 0 = cursor
        g_snapshotLocationMonitor.store(cursorMon, std::memory_order_release);
        g_threadIdForAltTabCreateFrame.store(tid, std::memory_order_release);
    } else {
        g_snapshotLocationMonitor.store(nullptr, std::memory_order_release);
    }

    if (ShouldFilterAltTabWindows(s, cursorMon)) {
        g_snapshotTargetMonitor.store(cursorMon, std::memory_order_release);
        g_threadIdForAltTabShow.store(tid, std::memory_order_release);
        g_lastThreadIdForAltTab.store(tid, std::memory_order_release);
        g_altTabTickCount.store(::GetTickCount64(), std::memory_order_release);
    } else {
        g_snapshotTargetMonitor.store(nullptr, std::memory_order_release);
        if (g_lastThreadIdForAltTab.load(std::memory_order_acquire) == tid) {
            g_lastThreadIdForAltTab.store(0, std::memory_order_release);
        }
    }

    const HRESULT ret = CAltTabViewHost_Show_Original(pThis, param1, param2, param3);

    if (g_threadIdForAltTabCreateFrame.load(std::memory_order_acquire) == tid) {
        g_threadIdForAltTabCreateFrame.store(0, std::memory_order_release);
    }
    if (g_threadIdForAltTabShow.load(std::memory_order_acquire) == tid) {
        g_threadIdForAltTabShow.store(0, std::memory_order_release);
    }
    return ret;
}

using CMultitaskingViewFrame_CreateFrame_t = HRESULT(__cdecl*)(void* pThis,
                                                               RECT* rect,
                                                               void* param2);
inline CMultitaskingViewFrame_CreateFrame_t CMultitaskingViewFrame_CreateFrame_Original = nullptr;

inline HRESULT __cdecl CMultitaskingViewFrame_CreateFrame_Hook(void* pThis,
                                                               RECT* rect,
                                                               void* param2) {
    const DWORD tid = ::GetCurrentThreadId();
    if (g_threadIdForAltTabCreateFrame.load(std::memory_order_acquire) != tid) {
        return CMultitaskingViewFrame_CreateFrame_Original(pThis, rect, param2);
    }
    g_threadIdForAltTabCreateFrame.store(0, std::memory_order_release);

    const HMONITOR targetMon = g_snapshotLocationMonitor.load(std::memory_order_acquire);
    MONITORINFO monInfo{};
    monInfo.cbSize = sizeof(monInfo);
    if (!targetMon || !::GetMonitorInfoW(targetMon, &monInfo)) {
        return CMultitaskingViewFrame_CreateFrame_Original(pThis, rect, param2);
    }

    RECT newRect = monInfo.rcWork;
    return CMultitaskingViewFrame_CreateFrame_Original(pThis, &newRect, param2);
}

template <typename OriginalFn>
inline HRESULT RunCreateInstanceHook(OriginalFn&& original) {
    const Settings s = edm::GetSettingsCopy();
    const DWORD tid = ::GetCurrentThreadId();

    if (!s.enablePerMonitorAltTab) {
        return original();
    }

    const HMONITOR cursorMon = SnapshotCursorMonitor();
    if (!ShouldFilterAltTabWindows(s, cursorMon)) {
        g_snapshotTargetMonitor.store(nullptr, std::memory_order_release);
        if (g_lastThreadIdForAltTab.load(std::memory_order_acquire) == tid) {
            g_lastThreadIdForAltTab.store(0, std::memory_order_release);
        }
        return original();
    }

    g_snapshotTargetMonitor.store(cursorMon, std::memory_order_release);
    g_threadIdForAltTabCreateInstance.store(tid, std::memory_order_release);
    g_lastThreadIdForAltTab.store(tid, std::memory_order_release);
    g_altTabTickCount.store(::GetTickCount64(), std::memory_order_release);

    const HRESULT ret = original();

    g_threadIdForAltTabCreateInstance.store(0, std::memory_order_release);
    return ret;
}

// Free __cdecl factory functions (NO pThis parameter)
using XamlAltTabViewHost_CreateInstance_t = HRESULT(__cdecl*)(void* p1,
                                                               const GUID& riid,
                                                               void** ppv);
inline XamlAltTabViewHost_CreateInstance_t XamlAltTabViewHost_CreateInstance_Original = nullptr;

inline HRESULT __cdecl XamlAltTabViewHost_CreateInstance_Hook(void* p1,
                                                               const GUID& riid,
                                                               void** ppv) {
    return RunCreateInstanceHook([&]() {
        return XamlAltTabViewHost_CreateInstance_Original(p1, riid, ppv);
    });
}

using CAltTabViewHost_CreateInstance_t = HRESULT(__cdecl*)(void* p1,
                                                           void* p2,
                                                           void* p3,
                                                           void* p4,
                                                           void* p5,
                                                           void* p6,
                                                           void* p7,
                                                           void* p8,
                                                           void* p9,
                                                           const GUID& riid,
                                                           void** ppv);
inline CAltTabViewHost_CreateInstance_t CAltTabViewHost_CreateInstance_Original = nullptr;

inline HRESULT __cdecl CAltTabViewHost_CreateInstance_Hook(void* p1,
                                                           void* p2,
                                                           void* p3,
                                                           void* p4,
                                                           void* p5,
                                                           void* p6,
                                                           void* p7,
                                                           void* p8,
                                                           void* p9,
                                                           const GUID& riid,
                                                           void** ppv) {
    return RunCreateInstanceHook([&]() {
        return CAltTabViewHost_CreateInstance_Original(
            p1, p2, p3, p4, p5, p6, p7, p8, p9, riid, ppv);
    });
}

using CAltTabViewHost_CreateInstance_Win11_t = HRESULT(__cdecl*)(void* p1,
                                                                 void* p2,
                                                                 void* p3,
                                                                 void* p4,
                                                                 void* p5,
                                                                 void* p6,
                                                                 void* p7,
                                                                 void* p8,
                                                                 const GUID& riid,
                                                                 void** ppv);
inline CAltTabViewHost_CreateInstance_Win11_t CAltTabViewHost_CreateInstance_Win11_Original = nullptr;

inline HRESULT __cdecl CAltTabViewHost_CreateInstance_Win11_Hook(void* p1,
                                                                 void* p2,
                                                                 void* p3,
                                                                 void* p4,
                                                                 void* p5,
                                                                 void* p6,
                                                                 void* p7,
                                                                 void* p8,
                                                                 const GUID& riid,
                                                                 void** ppv) {
    return RunCreateInstanceHook([&]() {
        return CAltTabViewHost_CreateInstance_Win11_Original(
            p1, p2, p3, p4, p5, p6, p7, p8, riid, ppv);
    });
}

// ============================================================================
// Symbol Installation & Lifecycle
// ============================================================================

inline bool TryHookTwinuiPcshell(HMODULE twinuiMod, bool applyImmediately) {
    if (!twinuiMod) {
        return false;
    }
    if (g_hooksAttempted.exchange(true, std::memory_order_acq_rel)) {
        return true;
    }

    bool ok = false;
    if (edm::g_os.isWin11) {
        // twinui.pcshell.dll
        WindhawkUtils::SYMBOL_HOOK twinuiPcshellDllHooks[] = {
            {
                {LR"(public: virtual long __cdecl CVirtualDesktop::IsViewVisible(struct IApplicationView *,int *))"},
                &CVirtualDesktop_IsViewVisible_Original,
                CVirtualDesktop_IsViewVisible_Hook,
                true,
            },
            {
                {LR"(const CWin32ApplicationView::`vftable'{for `IApplicationView'})"},
                &g_win32AppViewVtable,
                nullptr,
                true,
            },
            {
                {LR"(private: virtual long __cdecl CWin32ApplicationView::v_GetNativeWindow(struct HWND__ * *))"},
                &g_win32AppViewGetNativeWindow,
                nullptr,
                true,
            },
            {
                {LR"(const CWinRTApplicationView::`vftable'{for `IApplicationView'})"},
                &g_winRTAppViewVtable,
                nullptr,
                true,
            },
            {
                {LR"(private: virtual long __cdecl CWinRTApplicationView::v_GetNativeWindow(struct HWND__ * *))"},
                &g_winRTAppViewGetNativeWindow,
                nullptr,
                true,
            },
            {
                {LR"(public: virtual long __cdecl XamlAltTabViewHost::Show(struct IImmersiveMonitor *,enum ALT_TAB_VIEW_FLAGS,struct IApplicationView *))"},
                &XamlAltTabViewHost_Show_Original,
                XamlAltTabViewHost_Show_Hook,
                true,
            },
            {
                {LR"(long __cdecl XamlAltTabViewHost_CreateInstance(struct XamlViewHostInitializeArgs const &,struct _GUID const &,void * *))"},
                &XamlAltTabViewHost_CreateInstance_Original,
                XamlAltTabViewHost_CreateInstance_Hook,
                true,
            },
            // Legacy non-XAML Alt+Tab on Win11 (e.g., ExplorerPatcher)
            {
                {LR"(public: virtual long __cdecl CAltTabViewHost::Show(struct IImmersiveMonitor *,enum ALT_TAB_VIEW_FLAGS,struct IApplicationView *))"},
                &CAltTabViewHost_Show_Original,
                CAltTabViewHost_Show_Hook,
                true,
            },
            {
                {LR"(public: virtual long __cdecl CMultitaskingViewFrame::CreateFrame(struct Geometry::CRect const &,enum MultitaskingViewZOrder))"},
                &CMultitaskingViewFrame_CreateFrame_Original,
                CMultitaskingViewFrame_CreateFrame_Hook,
                true,
            },
            {
                {LR"(long __cdecl CAltTabViewHost_CreateInstance(struct IMultitaskingData *,struct IMultitaskingViewManagerInternal *,struct IApplicationViewSwitcher *,struct IImmersiveAppCrusher *,struct IMultitaskingViewVisibilityServiceInternal *,struct IMultitaskingViewGestureState *,struct IApplicationViewCollection *,struct ITouchGestureSettings *,struct _GUID const &,void * *))"},
                &CAltTabViewHost_CreateInstance_Win11_Original,
                CAltTabViewHost_CreateInstance_Win11_Hook,
                true,
            },
        };
        ok = WindhawkUtils::HookSymbols(twinuiMod, twinuiPcshellDllHooks, ARRAYSIZE(twinuiPcshellDllHooks));
    } else if (edm::g_os.isWin10) {
        // twinui.pcshell.dll
        WindhawkUtils::SYMBOL_HOOK twinuiPcshellDllHooks[] = {
            {
                {LR"(public: virtual long __cdecl CVirtualDesktop::IsViewVisible(struct IApplicationView *,int *))"},
                &CVirtualDesktop_IsViewVisible_Original,
                CVirtualDesktop_IsViewVisible_Hook,
                true,
            },
            {
                {LR"(const CWin32ApplicationView::`vftable'{for `IApplicationView'})"},
                &g_win32AppViewVtable,
                nullptr,
                true,
            },
            {
                {LR"(private: virtual long __cdecl CWin32ApplicationView::v_GetNativeWindow(struct HWND__ * *))"},
                &g_win32AppViewGetNativeWindow,
                nullptr,
                true,
            },
            {
                {LR"(const CWinRTApplicationView::`vftable'{for `IApplicationView'})"},
                &g_winRTAppViewVtable,
                nullptr,
                true,
            },
            {
                {LR"(private: virtual long __cdecl CWinRTApplicationView::v_GetNativeWindow(struct HWND__ * *))"},
                &g_winRTAppViewGetNativeWindow,
                nullptr,
                true,
            },
            {
                {LR"(public: virtual long __cdecl CAltTabViewHost::Show(struct IImmersiveMonitor *,enum ALT_TAB_VIEW_FLAGS,struct IApplicationView *))"},
                &CAltTabViewHost_Show_Original,
                CAltTabViewHost_Show_Hook,
                true,
            },
            {
                {LR"(public: virtual long __cdecl CMultitaskingViewFrame::CreateFrame(struct Geometry::CRect const &,enum MultitaskingViewZOrder))"},
                &CMultitaskingViewFrame_CreateFrame_Original,
                CMultitaskingViewFrame_CreateFrame_Hook,
                true,
            },
            {
                {LR"(long __cdecl CAltTabViewHost_CreateInstance(struct IMultitaskingData *,struct IMultitaskingViewManagerInternal *,struct IApplicationViewSwitcher *,struct IImmersiveAppCrusher *,struct IMultitaskingViewVisibilityServiceInternal *,struct IMultitaskingViewGestureState *,struct IApplicationViewCollection *,struct Windows::Internal::ComposableShell::Tabs::ITabController *,struct ITabViewManager *,struct _GUID const &,void * *))"},
                &CAltTabViewHost_CreateInstance_Original,
                CAltTabViewHost_CreateInstance_Hook,
                true,
            },
        };
        ok = WindhawkUtils::HookSymbols(twinuiMod, twinuiPcshellDllHooks, ARRAYSIZE(twinuiPcshellDllHooks));
    }

    if (!ok) {
        Wh_Log(L"[alt_tab] HookSymbols on twinui.pcshell.dll failed or skipped; continuing with degraded Alt+Tab support");
        return false;
    }

    if (applyImmediately) {
        Wh_ApplyHookOperations();
    }

    Wh_Log(L"[alt_tab] twinui.pcshell.dll hooks active (IsViewVisible=%p, XamlShow=%p, ClassicShow=%p)",
           reinterpret_cast<void*>(CVirtualDesktop_IsViewVisible_Original),
           reinterpret_cast<void*>(XamlAltTabViewHost_Show_Original),
           reinterpret_cast<void*>(CAltTabViewHost_Show_Original));
    return true;
}

inline void OnLateModuleLoaded(HMODULE mod, PCWSTR libFileName) {
    if (edm::g_process != edm::TargetProcess::Explorer || !mod) {
        return;
    }
    if (g_hooksAttempted.load(std::memory_order_acquire)) {
        return;
    }
    if (!edm::g_os.isWin10 && !edm::g_os.isWin11) {
        return;
    }

    bool isTwinui = false;
    if (libFileName && *libFileName) {
        const wchar_t* slash = wcsrchr(libFileName, L'\\');
        const wchar_t* fslash = wcsrchr(libFileName, L'/');
        const wchar_t* base = libFileName;
        if (slash && slash + 1 > base) base = slash + 1;
        if (fslash && fslash + 1 > base) base = fslash + 1;
        isTwinui = (_wcsicmp(base, L"twinui.pcshell.dll") == 0);
    }
    if (!isTwinui) {
        isTwinui = (::GetModuleHandleW(L"twinui.pcshell.dll") == mod);
    }

    if (isTwinui) {
        TryHookTwinuiPcshell(mod, true);
    }
}

inline bool Init() {
    if (edm::g_process != edm::TargetProcess::Explorer) {
        return true;
    }

    if (!edm::g_os.isWin10 && !edm::g_os.isWin11) {
        Wh_Log(L"[alt_tab] Unsupported OS version (%lu.%lu.%lu); Alt+Tab module disabled",
               edm::g_os.major, edm::g_os.minor, edm::g_os.build);
        return true;
    }

    edm::RegisterLateModuleCallback(&OnLateModuleLoaded);

    if (HMODULE twinuiMod = ::GetModuleHandleW(L"twinui.pcshell.dll")) {
        TryHookTwinuiPcshell(twinuiMod, false);
    } else {
        Wh_Log(L"[alt_tab] twinui.pcshell.dll not yet loaded; waiting for AfterInit / OnLateModuleLoaded");
    }

    return true;
}

inline void AfterInit() {
    if (edm::g_process != edm::TargetProcess::Explorer ||
        g_hooksAttempted.load(std::memory_order_acquire) ||
        (!edm::g_os.isWin10 && !edm::g_os.isWin11)) {
        return;
    }
    HMODULE twinuiMod = ::GetModuleHandleW(L"twinui.pcshell.dll");
    if (!twinuiMod) {
        twinuiMod = ::LoadLibraryExW(L"twinui.pcshell.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (twinuiMod && !g_hooksAttempted.load(std::memory_order_acquire)) {
        TryHookTwinuiPcshell(twinuiMod, true);
    }
}

inline void OnSettingsChanged() {
    // Settings are read dynamically via edm::GetSettingsCopy().
}

inline void Uninit() {
    if (edm::g_process != edm::TargetProcess::Explorer) {
        return;
    }

    g_threadIdForAltTabCreateFrame.store(0, std::memory_order_release);
    g_threadIdForAltTabCreateInstance.store(0, std::memory_order_release);
    g_threadIdForAltTabShow.store(0, std::memory_order_release);
    g_lastThreadIdForAltTab.store(0, std::memory_order_release);
    g_altTabTickCount.store(0, std::memory_order_release);
    g_snapshotTargetMonitor.store(nullptr, std::memory_order_release);
    g_snapshotLocationMonitor.store(nullptr, std::memory_order_release);
    g_hooksAttempted.store(false, std::memory_order_release);
}

}  // namespace edm::alt_tab
// <<< END src/modules/alt_tab_per_monitor.hpp <<<
// >>> BEGIN src/modules/taskbar_independent.hpp <<<

// >>> BEGIN src/common/edm_common.hpp <<<
// <<< END src/common/edm_common.hpp <<<

namespace edm::taskbar_indep {

// ============================================================================
// Settings, Pin Rules & Runtime State
// ============================================================================

struct PinRule {
    std::wstring app;  // lowercase base app ID
    unsigned mask;     // Bit 0 = Monitor 1, Bit 1 = Monitor 2, ...
};

struct RuntimeSettings {
    std::atomic<bool> enableIndependentTaskbar{true};
    std::atomic<bool> foregroundFix{true};
    std::atomic<bool> slideAnimation{true};
    std::atomic<bool> pinsOnAll{false};           // unassigned pins on all taskbars
    std::atomic<bool> pinsEverywhere{false};      // every pin on every taskbar (no per-taskbar pins)
    std::atomic<int> windowMode{0};               // 0 = own monitor only, 1 = primary shows all, 2 = all taskbars
    std::atomic<bool> focusThisMonitor{true};     // bring to front only windows on clicked taskbar's monitor
    std::atomic<bool> launchOnClickedMonitor{true};
    std::atomic<bool> showAppsOnAllTaskbars{true};
    std::vector<std::wstring> alwaysAll;          // lowercase exe names or paths shown on all taskbars
    std::vector<PinRule> rules;
};

inline RuntimeSettings g_s{};
inline std::mutex g_rulesMx;

inline bool g_isExplorer = false;
inline bool g_win10 = false;
inline std::atomic<bool> g_unloading{false};
inline std::atomic<bool> g_hooksInstalled{false};
inline std::atomic<bool> g_afterInitDone{false};
inline std::atomic<bool> g_pendingApplyHooks{false};
inline std::atomic<bool> g_lateCbRegistered{false};

inline bool IsUnloading() {
    return g_unloading.load(std::memory_order_acquire) ||
           edm::g_unloading.load(std::memory_order_acquire);
}

// ============================================================================
// Callable Taskbar Functions (Resolved Only, Not Hooked)
// ============================================================================

inline PCWSTR (*pGroupGetAppID)(void*) = nullptr;
inline DWORD (*pGroupGetFlags)(void*) = nullptr;
inline PCIDLIST_ABSOLUTE (*pGroupGetShortcutIDList)(void*) = nullptr;
inline HRESULT (*pGroupUpdateFlags)(void*, DWORD, DWORD) = nullptr;
inline HWND (*pItemGetWindow)(void*) = nullptr;            // CWindowTaskItem::GetWindow
inline void* pWindowItemVft = nullptr;                     // CWindowTaskItem identity
inline HWND (*pImmersiveItemGetWindow)(void*) = nullptr;   // CImmersiveTaskItem::GetWindow
inline void* pImmersiveItemVft = nullptr;                  // CImmersiveTaskItem identity
inline HRESULT (*pGroupItemFromWindow)(void*, HWND, void**) = nullptr;  // CTaskGroup::GetItemFromWindow
inline HRESULT (*pGroupSetShortcut)(void*, PCIDLIST_ABSOLUTE) = nullptr; // CTaskGroup::SetShortcutIDList
inline void* (*pGetTBGroup)(void*, void*, int*) = nullptr; // CTaskListWnd::_GetTBGroupFromGroup
inline int (*pBtnGetNumItems)(void*) = nullptr;            // CTaskBtnGroup::GetNumItems
inline void* (*pBtnGetTaskItem)(void*, int) = nullptr;     // CTaskBtnGroup::GetTaskItem
inline int (*pTaskIndexHitTest)(void*, const POINT*) = nullptr; // CTaskListWnd::TaskIndexHitTest
inline int (*pPositionInSet)(void*) = nullptr;             // TaskListButton::GetPositionInSet
inline HRESULT (*pGetAppIDForPinned)(void*, PCIDLIST_ABSOLUTE, PWSTR*) = nullptr;

// ============================================================================
// Forward Declarations
// ============================================================================

inline void ForgetMonitor(int n);
inline void ForgetMonitorLater(int n);
inline bool ShouldShow(void* tl, void* g, void* item);
inline bool Pinned(void* g);
inline bool IsNewPin(void* g);
inline void QueueReeval(HWND h);
inline void QueueApply(void* g);
inline void EnsureMsgWnd();
inline bool OnTrayThread();
inline bool AddBar(void* tl);
inline void* BarOf(void* self);
inline void* BarOnMonitor(HMONITOR m);
inline void RefreshBars();
inline void ReleasePending();
inline void ReleasePrune();
inline void ReleasePruneFor(const std::set<void*>& live);
inline void SetFakeGroup(void* g);
inline void SetJumpGroup(void* g);
inline LRESULT HandleUnpinOne(const wchar_t* app);
inline bool HandleExtraPin(const wchar_t* app, const wchar_t* path);
inline const wchar_t* AppOf(void* g);
inline std::wstring KeyOf(void* g);
inline std::wstring BaseKeyOf(void* g);
inline std::wstring GroupLinkPath(void* g);
inline unsigned MaskOf(void* g);
inline void SetRule(const std::wstring& key, unsigned m);
inline int OrderedPos(void* tl, void* g, int pos);
inline bool RecentPinEvent();
inline void ReadButtonsAsync(HWND tray);
inline int ButtonIndexAt(HWND tray, POINT pt);
inline void DestroyDragImage();
inline void CreateDragImage(void* g, HMONITOR from);
inline void NoteDragInput();
inline void DragImageTimerProc();
inline void OrderTimerProc();
inline void OrderSaveTimerProc();
inline void SaveOrderOnUnload();
inline void SyncTimerProc();
inline void SyncAll();
inline void ApplyTimerProc();
inline void CheckLaunched(HWND h, void* g);
inline void LoadSettings();
inline void LoadRules();
inline bool Readable(const void* p, size_t n);
inline void RemovePinButton(void* tl, void* g);
inline bool OtherWindowOnBar(void* tl, void* g, HWND exclude);

// ============================================================================
// Helpers
// ============================================================================

inline std::wstring Lower(std::wstring s) {
    return edm::ToLower(std::move(s));
}

inline bool IsProtectedMirrorOrTrayWindow(HWND h) {
    if (!h) return false;
    if (edm::clone::IsOwnMirrorWindow(h)) return true;
    wchar_t cls[64]{};
    if (GetClassNameW(h, cls, ARRAYSIZE(cls))) {
        if (_wcsicmp(cls, L"EDM_TrayMirrorWnd") == 0 ||
            _wcsicmp(cls, L"EDM_SearchMirrorWnd") == 0 ||
            _wcsicmp(cls, L"TrayNotifyWnd") == 0) {
            return true;
        }
    }
    return false;
}

inline bool IsShellOrMirrorWindow(HWND h) {
    if (IsProtectedMirrorOrTrayWindow(h)) return true;
    wchar_t cls[64]{};
    if (GetClassNameW(h, cls, ARRAYSIZE(cls))) {
        if (_wcsicmp(cls, L"EDM_TaskbarMsgWnd") == 0 ||
            _wcsicmp(cls, L"EDM_DragImageWnd") == 0 ||
            _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            _wcsicmp(cls, L"Progman") == 0 ||
            _wcsicmp(cls, L"WorkerW") == 0 ||
            _wcsicmp(cls, L"MSTaskListWClass") == 0 ||
            _wcsicmp(cls, L"TaskListThumbnailWnd") == 0 ||
            _wcsicmp(cls, L"NotifyIconOverflowWindow") == 0 ||
            _wcsicmp(cls, L"MultitaskingViewFrame") == 0 ||
            _wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0) {
            return true;
        }
    }
    return false;
}

// ============================================================================
// Monitor Numbers (monitorSlots)
// ============================================================================

constexpr int kMaxMon = 32;

struct MonSlot {
    int n;
    unsigned seq;  // last seen (higher = more recent)
};

inline std::mutex g_slotMx;
inline std::map<std::wstring, MonSlot> g_slots;
inline std::set<std::wstring> g_connected;
inline unsigned g_slotSeq = 0;
inline bool g_slotsLoaded = false;
inline std::map<HMONITOR, std::pair<RECT, int>> g_slotCache;
inline DWORD g_slotCacheTick = 0;

inline BOOL CALLBACK MonEnum(HMONITOR m, HDC, LPRECT r, LPARAM lp) {
    auto* v = reinterpret_cast<std::vector<std::pair<LONG, HMONITOR>>*>(lp);
    v->push_back({r->left, m});
    return TRUE;
}

inline std::wstring MonitorId(HMONITOR m) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(m, &mi)) return L"";
    DISPLAY_DEVICEW dd{};
    dd.cb = sizeof(dd);
    if (EnumDisplayDevicesW(mi.szDevice, 0, &dd, EDD_GET_DEVICE_INTERFACE_NAME) && dd.DeviceID[0]) {
        return Lower(dd.DeviceID);
    }
    return Lower(mi.szDevice);
}

// "id|number|seq;..."
inline void LoadSlots() {
    std::vector<wchar_t> buf(16384);
    Wh_GetStringValue(L"monitorSlots", buf.data(), buf.size());
    std::wstring s = buf.data();
    for (size_t pos = 0; pos < s.size();) {
        size_t end = s.find(L';', pos);
        if (end == std::wstring::npos) end = s.size();
        std::wstring e = s.substr(pos, end - pos);
        pos = end + 1;
        size_t b2 = e.rfind(L'|');
        if (b2 == std::wstring::npos || b2 == 0) continue;
        size_t b1 = e.rfind(L'|', b2 - 1);
        if (b1 == std::wstring::npos) continue;
        int n = _wtoi(e.c_str() + b1 + 1);
        unsigned seq = wcstoul(e.c_str() + b2 + 1, nullptr, 10);
        if (n < 1 || n > kMaxMon) continue;
        g_slots[e.substr(0, b1)] = {n, seq};
        g_slotSeq = std::max(g_slotSeq, seq + 1);
    }
}

inline std::set<std::wstring> ConnectedIds() {
    std::vector<std::pair<LONG, HMONITOR>> v;
    EnumDisplayMonitors(nullptr, nullptr, MonEnum, reinterpret_cast<LPARAM>(&v));
    std::set<std::wstring> r;
    for (auto& [x, hm] : v) r.insert(MonitorId(hm));
    return r;
}

inline void TouchSlots(const std::set<std::wstring>& connected) {
    for (auto& id : connected) {
        auto i = g_slots.find(id);
        if (i != g_slots.end()) i->second.seq = g_slotSeq++;
    }
}

inline void SaveSlots() {
    std::wstring out;
    for (auto& [id, s] : g_slots) {
        out += id + L"|" + std::to_wstring(s.n) + L"|" + std::to_wstring(s.seq) + L";";
    }
    Wh_SetStringValue(L"monitorSlots", out.c_str());
}

inline void UpdateConnected() {
    std::set<std::wstring> cur = ConnectedIds();
    if (cur == g_connected) return;
    TouchSlots(g_connected);
    TouchSlots(cur);
    g_connected = std::move(cur);
    SaveSlots();
}

inline int MonNumberLocked(HMONITOR m, const MONITORINFO& mi, std::vector<int>& freed) {
    DWORD now = GetTickCount();
    if (!g_slotsLoaded) {
        g_slotsLoaded = true;
        LoadSlots();
    }
    if (now - g_slotCacheTick > 2000) {
        g_slotCache.clear();
        g_slotCacheTick = now;
        UpdateConnected();
    }
    auto c = g_slotCache.find(m);
    if (c != g_slotCache.end() && EqualRect(&c->second.first, &mi.rcMonitor)) return c->second.second;

    std::wstring id = MonitorId(m);
    auto it = id.empty() ? g_slots.end() : g_slots.find(id);
    if (!id.empty() && it == g_slots.end()) {
        std::vector<std::pair<LONG, HMONITOR>> v;
        EnumDisplayMonitors(nullptr, nullptr, MonEnum, reinterpret_cast<LPARAM>(&v));
        std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        UpdateConnected();
        for (auto& [x, hm] : v) {
            std::wstring vid = MonitorId(hm);
            if (vid.empty() || g_slots.count(vid)) continue;
            std::set<int> used;
            for (auto& [k, s] : g_slots) used.insert(s.n);
            int n = 1;
            while (n <= kMaxMon && used.count(n)) n++;
            if (n > kMaxMon) {
                auto old = g_slots.end();
                for (auto i = g_slots.begin(); i != g_slots.end(); ++i) {
                    if (!g_connected.count(i->first) &&
                        (old == g_slots.end() || i->second.seq < old->second.seq)) {
                        old = i;
                    }
                }
                if (old == g_slots.end()) break;
                n = old->second.n;
                g_slots.erase(old);
                freed.push_back(n);
            }
            g_slots[vid] = {n, g_slotSeq++};
        }
        SaveSlots();
        it = g_slots.find(id);
    }
    int n = (it != g_slots.end()) ? it->second.n : 0;
    g_slotCache[m] = {mi.rcMonitor, n};
    return n;
}

inline int MonNumber(HMONITOR m) {
    if (!m) return 0;
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(m, &mi)) return 0;
    std::vector<int> freed;
    int n = 0;
    {
        std::lock_guard<std::mutex> l(g_slotMx);
        n = MonNumberLocked(m, mi, freed);
    }
    for (int f : freed) ForgetMonitorLater(f);
    return n;
}

inline bool MonIsPrimary(HMONITOR m) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    return m && GetMonitorInfoW(m, &mi) && (mi.dwFlags & MONITORINFOF_PRIMARY);
}

inline bool InMask(unsigned mask, int mon) {
    return mon >= 1 && mon <= kMaxMon && (mask & (1u << (mon - 1)));
}

// "Disable grouping on the taskbar" (taskbar-grouping) gives window groups their own app ID:
// original app ID + "~Wh~" + type letter + 8 hex digits.
inline size_t BaseAppIdLen(PCWSTR id) {
    if (!id) return 0;
    size_t n = wcslen(id);
    if (n <= 13) return n;
    PCWSTR s = id + n - 13;
    if (s[0] != L'~' || s[1] != L'W' || s[2] != L'h' || s[3] != L'~') return n;
    for (int i = 5; i < 13; i++) {
        wchar_t c = s[i];
        if (!((c >= L'0' && c <= L'9') || (c >= L'A' && c <= L'F'))) return n;
    }
    return n - 13;
}

inline unsigned AssignedMonitor(void* g) {
    if (!g || !pGroupGetFlags || !pGroupGetAppID) return 0;
    if (!(pGroupGetFlags(g) & 0x1)) return 0;
    PCWSTR id = pGroupGetAppID(g);
    if (!id) return 0;
    std::wstring lid = Lower(std::wstring(id, BaseAppIdLen(id)));
    std::lock_guard<std::mutex> l(g_rulesMx);
    for (auto& r : g_s.rules) {
        if (r.app == lid) return r.mask;
    }
    return 0;
}

inline std::wstring ProcPath(DWORD pid) {
    std::wstring r;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (h) {
        wchar_t p[MAX_PATH * 2];
        DWORD len = ARRAYSIZE(p);
        if (QueryFullProcessImageNameW(h, 0, p, &len)) r.assign(p, len);
        CloseHandle(h);
    }
    return Lower(std::move(r));
}

inline constexpr PROPERTYKEY kAumid = {
    {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
    5};

inline std::wstring StoreAppId(IPropertyStore* ps) {
    std::wstring r;
    PROPVARIANT pv;
    PropVariantInit(&pv);
    if (ps && SUCCEEDED(ps->GetValue(kAumid, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) r = pv.pwszVal;
    PropVariantClear(&pv);
    return r;
}

inline std::wstring WindowAppId(HWND h) {
    winrt::com_ptr<IPropertyStore> ps;
    if (FAILED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(ps.put())))) return L"";
    return StoreAppId(ps.get());
}

inline std::wstring PidlAppId(PCIDLIST_ABSOLUTE pidl) {
    winrt::com_ptr<IPropertyStore> ps;
    if (!pidl || FAILED(SHGetPropertyStoreFromIDList(pidl, GPS_DEFAULT, IID_PPV_ARGS(ps.put())))) return L"";
    return StoreAppId(ps.get());
}

inline winrt::com_ptr<IShellLinkW> LoadLink(const std::wstring& path) {
    winrt::com_ptr<IShellLinkW> sl;
    winrt::com_ptr<IPersistFile> pf;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(sl.put()))) ||
        FAILED(sl->QueryInterface(IID_PPV_ARGS(pf.put()))) ||
        FAILED(pf->Load(path.c_str(), STGM_READ))) {
        return nullptr;
    }
    return sl;
}

inline std::wstring FileAppId(const std::wstring& path) {
    winrt::com_ptr<IPropertyStore> ps;
    auto sl = LoadLink(path);
    if (!sl || FAILED(sl->QueryInterface(IID_PPV_ARGS(ps.put())))) return L"";
    return StoreAppId(ps.get());
}

inline std::wstring PackageAppId(HWND h) {
    std::wstring r;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (!pid) return r;
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return r;
    wchar_t buf[512];
    UINT32 len = ARRAYSIZE(buf);
    if (GetApplicationUserModelId(p, &len, buf) == ERROR_SUCCESS) r = buf;
    CloseHandle(p);
    return r;
}

struct Target {
    std::wstring exactPath;  // lowercase, full path
    std::wstring name;       // file name only (Squirrel/Update.exe cases)
    std::wstring dirPrefix;  // folder the EXE must be located in
    bool hasArgs = false;    // shortcut with its own launch arguments
};

inline std::wstring FileName(const std::wstring& p) {
    size_t i = p.find_last_of(L"\\/");
    return i == std::wstring::npos ? p : p.substr(i + 1);
}

inline std::wstring DirOf(const std::wstring& p) {
    size_t i = p.find_last_of(L"\\/");
    return i == std::wstring::npos ? L"" : p.substr(0, i + 1);
}

inline void ResolveTarget(const std::wstring& path, Target& t) {
    std::wstring lp = Lower(path);
    if (lp.size() < 4 || lp.substr(lp.size() - 4) != L".lnk") {
        t.exactPath = std::move(lp);
        return;
    }
    auto sl = LoadLink(path);
    if (!sl) return;
    wchar_t raw[MAX_PATH]{}, exp[MAX_PATH * 2]{}, args[1024]{};
    sl->GetPath(raw, MAX_PATH, nullptr, SLGP_RAWPATH);
    ExpandEnvironmentStringsW(raw, exp, ARRAYSIZE(exp));
    sl->GetArguments(args, ARRAYSIZE(args));
    std::wstring target = Lower(exp);
    std::wstring a = args;
    size_t k = a.find(L"--processStart ");
    if (FileName(target) == L"update.exe" && k != std::wstring::npos) {
        std::wstring rest = a.substr(k + 15);
        if (!rest.empty() && rest[0] == L'"') {
            rest = rest.substr(1);
            rest = rest.substr(0, rest.find(L'"'));
        } else {
            rest = rest.substr(0, rest.find(L' '));
        }
        t.name = Lower(std::move(rest));
        t.dirPrefix = DirOf(target);
    } else {
        t.exactPath = std::move(target);
        t.hasArgs = args[0] != 0;
    }
}

struct FindCtx {
    void* group = nullptr;
    HMONITOR onlyMon = nullptr;
    std::wstring appId;
    Target tgt;
    std::map<DWORD, std::wstring> pidPath;
    HWND visible = nullptr;
};

inline bool PathMatches(FindCtx* c, DWORD pid) {
    auto it = c->pidPath.find(pid);
    if (it == c->pidPath.end()) it = c->pidPath.emplace(pid, ProcPath(pid)).first;
    const std::wstring& p = it->second;
    if (p.empty()) return false;
    if (!c->tgt.exactPath.empty() && p == c->tgt.exactPath) return true;
    if (!c->tgt.name.empty() && FileName(p) == c->tgt.name &&
        p.compare(0, c->tgt.dirPrefix.size(), c->tgt.dirPrefix) == 0) {
        return true;
    }
    return false;
}

// ============================================================================
// Last-Seen Window Monitor LRU & WinMonitor (Fix 1)
// ============================================================================

inline constexpr size_t kLastMonMax = 2000;
inline constexpr size_t kLastMonKeep = 1800;
inline std::mutex g_lastMonMx;
inline std::list<HWND> g_lastMonLru;
inline std::map<HWND, std::pair<HMONITOR, std::list<HWND>::iterator>> g_lastMon;

inline void LastMonSet(HWND h, HMONITOR m) {
    std::lock_guard<std::mutex> l(g_lastMonMx);
    auto it = g_lastMon.find(h);
    if (it != g_lastMon.end()) {
        it->second.first = m;
        g_lastMonLru.splice(g_lastMonLru.begin(), g_lastMonLru, it->second.second);
        return;
    }
    g_lastMonLru.push_front(h);
    g_lastMon.emplace(h, std::make_pair(m, g_lastMonLru.begin()));
    if (g_lastMon.size() <= kLastMonMax) return;
    for (auto e = g_lastMon.begin(); e != g_lastMon.end();) {
        if (IsWindow(e->first)) {
            ++e;
        } else {
            g_lastMonLru.erase(e->second.second);
            e = g_lastMon.erase(e);
        }
    }
    if (g_lastMon.size() <= kLastMonMax) return;
    while (g_lastMon.size() > kLastMonKeep) {
        g_lastMon.erase(g_lastMonLru.back());
        g_lastMonLru.pop_back();
    }
}

inline HMONITOR LastMonGet(HWND h) {
    std::lock_guard<std::mutex> l(g_lastMonMx);
    auto it = g_lastMon.find(h);
    if (it == g_lastMon.end()) return nullptr;
    g_lastMonLru.splice(g_lastMonLru.begin(), g_lastMonLru, it->second.second);
    return it->second.first;
}

inline void LastMonForget(HWND h) {
    std::lock_guard<std::mutex> l(g_lastMonMx);
    auto it = g_lastMon.find(h);
    if (it == g_lastMon.end()) return;
    g_lastMonLru.erase(it->second.second);
    g_lastMon.erase(it);
}

inline void LastMonClear() {
    std::lock_guard<std::mutex> l(g_lastMonMx);
    g_lastMon.clear();
    g_lastMonLru.clear();
}

// Fix 1: When parked at -32000,-32000 and not yet in g_lastMon, inspect WINDOWPLACEMENT::rcNormalPosition.
inline HMONITOR WinMonitor(HWND h, bool remember = false) {
    if (!h) return nullptr;
    HMONITOR m = MonitorFromWindow(h, MONITOR_DEFAULTTONULL);
    if (m) {
        if (remember) LastMonSet(h, m);
        return m;
    }
    RECT r{};
    if (GetWindowRect(h, &r) && (r.left <= -30000 || r.top <= -30000)) {
        HMONITOR last = LastMonGet(h);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (last && GetMonitorInfoW(last, &mi)) return last;

        WINDOWPLACEMENT wp{};
        wp.length = sizeof(wp);
        if (GetWindowPlacement(h, &wp)) {
            RECT rcNorm = wp.rcNormalPosition;
            if (!(GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)) {
                MONITORINFO pmi{};
                pmi.cbSize = sizeof(pmi);
                HMONITOR prim = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
                if (prim && GetMonitorInfoW(prim, &pmi)) {
                    OffsetRect(&rcNorm, pmi.rcWork.left, pmi.rcWork.top);
                }
            }
            if (!IsRectEmpty(&rcNorm) && rcNorm.left > -30000 && rcNorm.top > -30000) {
                HMONITOR nm = MonitorFromRect(&rcNorm, MONITOR_DEFAULTTONEAREST);
                if (nm) {
                    if (remember) LastMonSet(h, nm);
                    return nm;
                }
            }
        }
        return MonitorFromWindow(h, MONITOR_DEFAULTTOPRIMARY);
    }
    return MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);
}

// ============================================================================
// TryActivateExisting (Fix 3: Borderless / Custom-Chrome Apps + focusThisMonitor)
// ============================================================================

inline BOOL CALLBACK EnumProc(HWND h, LPARAM lp) {
    auto* c = reinterpret_cast<FindCtx*>(lp);
    if (c->visible || !IsWindowVisible(h)) return TRUE;
    if (IsShellOrMirrorWindow(h)) return TRUE;
    HWND owner = GetWindow(h, GW_OWNER);
    if (owner && IsWindowVisible(owner)) return TRUE;
    if (c->onlyMon && WinMonitor(h) != c->onlyMon) return TRUE;
    LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) return TRUE;
    RECT r{};
    if (!GetWindowRect(h, &r) || (r.right - r.left) <= 0 || (r.bottom - r.top) <= 0) return TRUE;

    bool match = false;
    if (c->group && pGroupItemFromWindow) {
        void* item = nullptr;
        if (SUCCEEDED(pGroupItemFromWindow(c->group, h, &item)) && item) {
            static_cast<IUnknown*>(item)->Release();
            match = true;
        }
    }
    if (!match && !c->appId.empty()) {
        std::wstring w = WindowAppId(h);
        if (w.empty()) w = PackageAppId(h);
        if (!w.empty()) {
            if (_wcsicmp(w.c_str(), c->appId.c_str()) == 0) {
                match = true;
            } else {
                std::wstring baseApp(c->appId.c_str(), BaseAppIdLen(c->appId.c_str()));
                std::wstring baseWin(w.c_str(), BaseAppIdLen(w.c_str()));
                if (!baseApp.empty() && _wcsicmp(baseWin.c_str(), baseApp.c_str()) == 0) match = true;
            }
        }
    }
    if (!match && (!c->tgt.exactPath.empty() || !c->tgt.name.empty())) {
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        match = PathMatches(c, pid);
    }
    if (match) c->visible = h;
    return TRUE;
}

inline bool TryActivateExisting(void* g, HMONITOR onlyMon = nullptr) {
    FindCtx ctx;
    ctx.group = g;
    ctx.onlyMon = onlyMon;
    PCWSTR id = pGroupGetAppID ? pGroupGetAppID(g) : nullptr;
    if (id) ctx.appId = id;

    PCIDLIST_ABSOLUTE pidl = pGroupGetShortcutIDList ? pGroupGetShortcutIDList(g) : nullptr;
    wchar_t path[MAX_PATH]{};
    if (pidl && SHGetPathFromIDListW(pidl, path)) ResolveTarget(path, ctx.tgt);

    if (ctx.tgt.hasArgs) {
        Wh_Log(L"  Pin has launch arguments - launching normally");
        return false;
    }
    EnumWindows(EnumProc, reinterpret_cast<LPARAM>(&ctx));
    HWND h = ctx.visible;
    Wh_Log(L"  Search: app=%ls lnk=%ls exe=%ls name=%ls -> window=%p",
           ctx.appId.c_str(), path, ctx.tgt.exactPath.c_str(), ctx.tgt.name.c_str(), (void*)h);
    if (!h) return false;

    if (IsIconic(h)) ShowWindowAsync(h, SW_RESTORE);
    if (!SetForegroundWindow(h)) SwitchToThisWindow(h, TRUE);
    Wh_Log(L"  -> brought existing window %p to the front", (void*)h);
    return true;
}

// ============================================================================
// Hook Trampolines, Taskbar State & Message Window
// ============================================================================

using TaskCreated_t = HRESULT (*)(void*, void*, void*);
inline TaskCreated_t TaskCreated_orig = nullptr;
using MonSelf_t = HMONITOR (*)(void*);
inline MonSelf_t GetMonitor_orig = nullptr;
using TaskCreatedInt_t = HRESULT (*)(void*, void*, void*, int);
inline TaskCreatedInt_t TaskCreatedInt_orig = nullptr;
inline TaskCreated_t TaskIncl_orig = nullptr;
using TaskDestroyed_t = HRESULT (*)(void*, void*, void*, int);
inline TaskDestroyed_t TaskDestroyed_orig = nullptr;

inline std::mutex g_mx;
inline std::set<void*> g_bars;

struct WinInfo {
    void* g = nullptr;
    HMONITOR mon = nullptr;
    std::set<HMONITOR> bars;
    bool frame = false;
};
inline std::map<HWND, WinInfo> g_wins;

inline HWND g_msgWnd = nullptr;
inline bool g_msgWndFailed = false;
inline bool g_msgClassRegistered = false;
inline bool g_dragImgClassRegistered = false;
inline DWORD g_initTick = 0;
inline constexpr wchar_t kMsgClass[] = L"EDM_TaskbarMsgWnd";
inline constexpr wchar_t kDragImgClass[] = L"EDM_DragImageWnd";
inline constexpr UINT kMsgCleanup = WM_APP + 0x51;
inline constexpr UINT kMsgSync = WM_APP + 0x52;
inline constexpr UINT kMsgForget = WM_APP + 0x53;

inline std::mutex g_forgetMx;
inline std::vector<int> g_pendingForget;

inline void ForgetMonitorLater(int n) {
    if (g_msgWnd && PostMessageW(g_msgWnd, kMsgForget, static_cast<WPARAM>(n), 0)) return;
    if (!g_isExplorer) {
        ForgetMonitor(n);
        return;
    }
    std::lock_guard<std::mutex> l(g_forgetMx);
    g_pendingForget.push_back(n);
}

inline constexpr UINT_PTR kReevalTimerId = 1;
inline constexpr UINT_PTR kApplyTimerId = 2;
inline constexpr UINT_PTR kSyncTimerId = 3;
inline constexpr UINT_PTR kPruneTimerId = 5;
inline constexpr UINT_PTR kFrameTimerId = 6;
inline constexpr UINT_PTR kOrderTimerId = 7;
inline constexpr UINT_PTR kDragImageTimerId = 8;
inline constexpr UINT_PTR kOrderSaveTimerId = 9;

inline constexpr ULONG_PTR kCopyUnpinOne = 0x534B5031;  // "SKP1"
inline constexpr ULONG_PTR kCopyExtraPin = 0x534B5032;  // "SKP2"
inline constexpr ULONG_PTR kCopySwallowAdd = 0x534B4131; // "SKA1"

inline DWORD g_jumpTick = 0;
inline void* g_fakeGroup = nullptr;
inline void* g_jumpGroup = nullptr;
inline std::wstring g_swallowAddKey;
inline DWORD g_swallowAddTick = 0;
inline std::wstring g_swallowRemoveKey;
inline DWORD g_swallowRemoveTick = 0;

inline bool g_frameTimer = false;
inline int g_moveDir = 0;
inline DWORD g_moveTick = 0;
inline DWORD g_swapTick = 0;
inline DWORD g_swapHideTick = 0;
inline void* g_dragGroup = nullptr;
inline void* g_dragFrom = nullptr;
inline void* g_sortingBar = nullptr;
inline DWORD g_sortingTick = 0;
inline void* g_lastCreateBar = nullptr;
inline DWORD g_lastCreateTick = 0;
inline int g_syncRuns = 0;

inline HMODULE g_tb = nullptr;
inline void* pGetButtonGroupCount = nullptr;
inline int g_dpaOffset = -1;
inline void* pGroupVft = nullptr;
inline char* g_tbLo = nullptr;
inline char* g_tbHi = nullptr;
inline void* pTlVftUI = nullptr;
inline void* pTlVftWnd = nullptr;
inline void* pTlVftOther[6]{};

inline HWND ItemWindowRaw(void* item) {
    if (!item) return nullptr;
    void* vft = *reinterpret_cast<void**>(item);
    if (vft && vft == pWindowItemVft && pItemGetWindow) return pItemGetWindow(item);
    if (vft && vft == pImmersiveItemVft && pImmersiveItemGetWindow) return pImmersiveItemGetWindow(item);
    return nullptr;
}

inline HWND ItemWindow(void* item) {
    HWND h = ItemWindowRaw(item);
    return (h && IsWindow(h)) ? h : nullptr;
}

inline HMONITOR ItemMonitor(void* item) {
    HWND h = ItemWindow(item);
    return WinMonitor(h);
}

inline bool IsFrameWindow(HWND h) {
    wchar_t cls[32]{};
    return GetClassNameW(h, cls, ARRAYSIZE(cls)) && !wcscmp(cls, L"ApplicationFrameWindow");
}

inline bool TrackWindow(HWND h, void* g) {
    if (!h || !g || IsProtectedMirrorOrTrayWindow(h)) return false;
    bool frame = IsFrameWindow(h);
    void* old = nullptr;
    bool isNew = false;
    {
        std::lock_guard<std::mutex> l(g_mx);
        auto [it, inserted] = g_wins.try_emplace(h);
        isNew = inserted;
        WinInfo& w = it->second;
        if (w.g != g) {
            old = w.g;
            w.g = g;
            static_cast<IUnknown*>(g)->AddRef();
        }
        w.mon = WinMonitor(h, true);
        w.frame = frame;
    }
    if (old) static_cast<IUnknown*>(old)->Release();
    if (frame && g_msgWnd && !g_frameTimer && !IsUnloading()) {
        g_frameTimer = SetTimer(g_msgWnd, kFrameTimerId, 500, nullptr) != 0;
    }
    return isNew;
}

inline void OnWindowAppeared(HWND h, void* g) {
    if (!h || !g || IsProtectedMirrorOrTrayWindow(h)) return;
    if (TrackWindow(h, g)) {
        CheckLaunched(h, g);
    }
}

inline void UntrackWindow(HWND h) {
    void* old = nullptr;
    {
        std::lock_guard<std::mutex> l(g_mx);
        auto it = g_wins.find(h);
        if (it == g_wins.end()) return;
        old = it->second.g;
        g_wins.erase(it);
        if (!IsWindow(h)) LastMonForget(h);
    }
    if (old) static_cast<IUnknown*>(old)->Release();
}

inline void ReleaseWindows(bool all) {
    std::vector<void*> groups;
    {
        std::lock_guard<std::mutex> l(g_mx);
        for (auto it = g_wins.begin(); it != g_wins.end();) {
            if (!all && IsWindow(it->first)) {
                ++it;
                continue;
            }
            groups.push_back(it->second.g);
            LastMonForget(it->first);
            it = g_wins.erase(it);
        }
        if (all) LastMonClear();
    }
    for (void* g : groups) static_cast<IUnknown*>(g)->Release();
}

// ============================================================================
// Window & Pin Filtering
// ============================================================================

inline std::mutex g_exemptMx;
inline std::map<HWND, bool> g_exemptCache;

inline bool IsExemptWindow(HWND h) {
    if (!h) return false;
    {
        std::lock_guard<std::mutex> l(g_rulesMx);
        if (g_s.alwaysAll.empty()) return false;
    }
    {
        std::lock_guard<std::mutex> l(g_exemptMx);
        auto it = g_exemptCache.find(h);
        if (it != g_exemptCache.end()) return it->second;
    }
    DWORD pid = 0;
    bool cache = true;
    if (IsFrameWindow(h)) {
        if (HWND core = FindWindowExW(h, nullptr, L"Windows.UI.Core.CoreWindow", nullptr)) {
            GetWindowThreadProcessId(core, &pid);
        } else {
            cache = false;
        }
    }
    if (!pid) GetWindowThreadProcessId(h, &pid);
    std::wstring path = ProcPath(pid), exe = FileName(path);
    bool r = false;
    {
        std::lock_guard<std::mutex> l(g_rulesMx);
        for (auto& a : g_s.alwaysAll) {
            if (a == (a.find(L'\\') != std::wstring::npos ? path : exe)) r = true;
        }
    }
    if (!cache) return r;
    std::lock_guard<std::mutex> l(g_exemptMx);
    if (g_exemptCache.size() > 1000) g_exemptCache.clear();
    g_exemptCache[h] = r;
    return r;
}

inline bool WinAllowed(HWND h, HMONITOR wm, HMONITOR bar) {
    if (!wm || wm == bar) return true;
    if (g_s.windowMode == 2) return true;
    if (g_s.windowMode == 1 && MonIsPrimary(bar)) return true;
    return IsExemptWindow(h);
}

inline bool ShouldShow(void* tl, void* g, void* item) {
    if (!g || !GetMonitor_orig) return true;
    HMONITOR bar = GetMonitor_orig(tl);
    if (item) {
        HWND h = ItemWindow(item);
        if (IsProtectedMirrorOrTrayWindow(h)) return false;
        return WinAllowed(h, WinMonitor(h), bar);
    }
    if (!(pGroupGetFlags && (pGroupGetFlags(g) & 0x1))) return true;
    if (g_s.pinsEverywhere) return true;
    unsigned mask = AssignedMonitor(g);
    if (!mask) return g_s.pinsOnAll || MonIsPrimary(bar);
    if (IsNewPin(g) && MonIsPrimary(bar)) return true;
    return InMask(mask, MonNumber(bar));
}

inline HRESULT TaskCreated_hook(void* self, void* g, void* item) {
    if (!g_s.enableIndependentTaskbar) return TaskCreated_orig(self, g, item);
    if (!IsUnloading() && !g_msgWnd && !g_msgWndFailed && OnTrayThread()) EnsureMsgWnd();
    if (!AddBar(self)) return TaskCreated_orig(self, g, item);
    if (item && g) {
        if (HWND h = ItemWindow(item)) {
            if (IsProtectedMirrorOrTrayWindow(h)) return S_OK;
            OnWindowAppeared(h, g);
        }
    }
    if (!item && g && pGroupGetFlags && (pGroupGetFlags(g) & 0x1) &&
        !ShouldShow(self, g, nullptr)) {
        PCWSTR id = pGroupGetAppID ? pGroupGetAppID(g) : nullptr;
        Wh_Log(L"-> Pin skipped (monitor %d): %.40ls",
               MonNumber(GetMonitor_orig ? GetMonitor_orig(self) : nullptr), id ? id : L"?");
        return S_OK;
    }
    return TaskCreated_orig(self, g, item);
}

// ============================================================================
// Button Group Introspection (CDPA / VTable) & Foreign Item Pruning
// ============================================================================

inline void* GroupItem(void* g, HWND h) {
    void* item = nullptr;
    if (!pGroupItemFromWindow || FAILED(pGroupItemFromWindow(g, h, &item))) return nullptr;
    return item;
}

inline void ReleaseItem(void* item) {
    if (item) static_cast<IUnknown*>(item)->Release();
}

inline BOOL CALLBACK CollectWnd(HWND h, LPARAM lp) {
    if (!IsProtectedMirrorOrTrayWindow(h) && (IsWindowVisible(h) || IsIconic(h))) {
        reinterpret_cast<std::vector<HWND>*>(lp)->push_back(h);
    }
    return TRUE;
}

inline void InitDpaOffset() {
    g_dpaOffset = -1;
#if defined(__aarch64__)
    const DWORD* p = static_cast<const DWORD*>(pGetButtonGroupCount);
    for (int i = 0; p && i < 4 && Readable(p + i, 4); i++) {
        int d = 0;
        if ((p[i] & 0xFFC003FF) == 0x91000000) d = (p[i] >> 10) & 0xFFF;
        else if ((p[i] & 0xFFC003E0) == 0xF9400000) d = ((p[i] >> 10) & 0xFFF) * 8;
        else continue;
        if (d > 0 && d < 0x1000) g_dpaOffset = d;
        break;
    }
#else
    const unsigned char* p = static_cast<const unsigned char*>(pGetButtonGroupCount);
    if (p && Readable(p, 8) && p[0] == 0x48 && p[1] == 0x8B && p[2] == 0x91) {
        int d = 0;
        std::memcpy(&d, p + 3, sizeof(d));
        if (d > 0 && d < 0x1000) g_dpaOffset = d;
    }
#endif
    Wh_Log(L"-> Button group list %ls (0x%X)", g_dpaOffset > 0 ? L"found" : L"NOT found",
           static_cast<unsigned>(g_dpaOffset));
}

struct BtnGroup {
    void* tbg;
    void* g;
};

inline std::vector<BtnGroup> BtnGroupList(void* tl) {
    std::vector<BtnGroup> r;
    if (!tl || g_dpaOffset <= 0 || !g_tbLo ||
        !Readable(static_cast<char*>(tl) + g_dpaOffset, sizeof(void*))) {
        return r;
    }
    char* dpa = *reinterpret_cast<char**>(static_cast<char*>(tl) + g_dpaOffset);
    if (!dpa || !Readable(dpa, 0x10)) return r;
    int cnt = *reinterpret_cast<int*>(dpa);
    void** pp = *reinterpret_cast<void***>(dpa + 0x08);
    if (cnt <= 0 || cnt > 2000 || !pp || !Readable(pp, static_cast<size_t>(cnt) * sizeof(void*))) return r;
    for (int k = 0; k < cnt; k++) {
        void* tbg = pp[k];
        void* g = nullptr;
        void** vt = (tbg && Readable(tbg, 8)) ? *reinterpret_cast<void***>(tbg) : nullptr;
        if (reinterpret_cast<char*>(vt) >= g_tbLo && reinterpret_cast<char*>(vt) < g_tbHi &&
            Readable(vt, 7 * sizeof(void*))) {
            auto getGroup = reinterpret_cast<void* (*)(void*)>(vt[6]);
            if (reinterpret_cast<char*>(getGroup) >= g_tbLo &&
                reinterpret_cast<char*>(getGroup) < g_tbHi) {
                g = getGroup(tbg);
            }
        }
        r.push_back({tbg, g});
    }
    return r;
}

inline bool IsGroup(void* g) {
    return g && pGroupVft && Readable(g, sizeof(void*)) && *reinterpret_cast<void**>(g) == pGroupVft;
}

inline std::vector<void*> BtnGroupsOf(void* tl, void* g) {
    std::vector<void*> r;
    for (auto& e : BtnGroupList(tl)) {
        if (g && e.g == g) r.push_back(e.tbg);
    }
    return r;
}

inline std::vector<void*> ItemsOfWindowOnBar(void* tl, void* g, HWND h) {
    std::vector<void*> r;
    if (!pBtnGetNumItems || !pBtnGetTaskItem) return r;
    for (void* tbg : BtnGroupsOf(tl, g)) {
        int c = pBtnGetNumItems(tbg);
        for (int k = 0; k < c; k++) {
            void* it = pBtnGetTaskItem(tbg, k);
            if (it && ItemWindow(it) == h) r.push_back(it);
        }
    }
    return r;
}

inline bool ItemOnBar(void* tl, void* g, HWND h) {
    if (!pBtnGetNumItems || !pBtnGetTaskItem || g_dpaOffset <= 0) {
        int i = -1;
        return pGetTBGroup && pGetTBGroup(static_cast<char*>(tl) - 0x28, g, &i);
    }
    for (void* tbg : BtnGroupsOf(tl, g)) {
        int c = pBtnGetNumItems(tbg);
        for (int k = 0; k < c; k++) {
            if (ItemWindow(pBtnGetTaskItem(tbg, k)) == h) return true;
        }
    }
    return false;
}

inline int PruneForeignItems(void* tl, void* g) {
    if (!pBtnGetNumItems || !pBtnGetTaskItem) return 0;
    HMONITOR bar = GetMonitor_orig(tl);
    std::vector<std::pair<void*, HWND>> foreign;
    int cnt = 0;
    for (void* tbg : BtnGroupsOf(tl, g)) {
        int c = pBtnGetNumItems(tbg);
        cnt += c;
        for (int k = 0; k < c; k++) {
            void* it = pBtnGetTaskItem(tbg, k);
            HWND h = ItemWindow(it);
            HMONITOR m = WinMonitor(h);
            if (it && ((h && IsProtectedMirrorOrTrayWindow(h)) || (m && !WinAllowed(h, m, bar)))) {
                foreign.push_back({it, h});
            }
        }
    }
    for (auto& [it, h] : foreign) {
        if (Pinned(g) && ShouldShow(tl, g, nullptr)) g_swapTick = g_swapHideTick = GetTickCount();
        TaskDestroyed_orig(tl, g, it, 0);
        std::lock_guard<std::mutex> l(g_mx);
        auto f = g_wins.find(h);
        if (f != g_wins.end()) f->second.bars.erase(bar);
    }
    if (!foreign.empty()) {
        Wh_Log(L"-> Monitor %d: removed %d foreign window(s) (of %d) %.40ls",
               MonNumber(bar), static_cast<int>(foreign.size()), cnt, AppOf(g));
    }
    if (g_win10 && !foreign.empty() && Pinned(g)) QueueApply(g);
    return static_cast<int>(foreign.size());
}

inline std::set<std::pair<void*, void*>> g_prune;  // (tl, group) with AddRef

inline void QueuePrune(void* tl, void* g) {
    if (!g_msgWnd || !g) return;
    if (g_prune.insert({tl, g}).second) static_cast<IUnknown*>(g)->AddRef();
    SetTimer(g_msgWnd, kPruneTimerId, 60, nullptr);
}

inline void PruneTimerProc() {
    KillTimer(g_msgWnd, kPruneTimerId);
    RefreshBars();
    auto v = std::move(g_prune);
    g_prune.clear();
    for (auto& p : v) {
        PruneForeignItems(p.first, p.second);
        static_cast<IUnknown*>(p.second)->Release();
    }
}

inline void ReleasePrune() {
    for (auto& p : g_prune) static_cast<IUnknown*>(p.second)->Release();
    g_prune.clear();
}

inline void ReleasePruneFor(const std::set<void*>& live) {
    for (auto it = g_prune.begin(); it != g_prune.end();) {
        if (live.count(it->first)) {
            ++it;
            continue;
        }
        static_cast<IUnknown*>(it->second)->Release();
        it = g_prune.erase(it);
    }
}

inline bool PinOnlyOnBar(void* self, void* g) {
    if (!g || !Pinned(g) || !pBtnGetNumItems) return false;
    auto v = BtnGroupsOf(static_cast<char*>(self) + 0x28, g);
    if (v.empty()) return false;
    for (void* tb : v) {
        if (pBtnGetNumItems(tb) > 0) return false;
    }
    return true;
}

inline HRESULT CreateOnBar(void* self, void* g, void* item, int a) {
    HRESULT hr = TaskCreatedInt_orig(self, g, item, a);
    QueuePrune(static_cast<char*>(self) + 0x28, g);
    return hr;
}

using IsAllowed_t = bool (*)(void*, void*);
inline IsAllowed_t IsAllowed_orig = nullptr;
inline bool IsAllowed_hook(void* self, void* item) {
    if (!g_s.enableIndependentTaskbar) return IsAllowed_orig(self, item);
    bool r = IsAllowed_orig(self, item);
    if (!r || !item || !GetMonitor_orig) return r;
    HWND h = ItemWindow(item);
    if (IsProtectedMirrorOrTrayWindow(h)) return false;
    HMONITOR im = WinMonitor(h);
    if (!im) return r;
    void* tl = BarOf(self);
    if (!tl) return r;
    return WinAllowed(h, im, GetMonitor_orig(tl));
}

inline HRESULT TaskCreatedInt_hook(void* self, void* g, void* item, int a) {
    if (!g_s.enableIndependentTaskbar) return TaskCreatedInt_orig(self, g, item, a);
    void* tl = BarOf(self);
    if (!tl) return TaskCreatedInt_orig(self, g, item, a);
    if (item && g) {
        if (HWND h = ItemWindow(item)) {
            if (IsProtectedMirrorOrTrayWindow(h)) return S_OK;
            OnWindowAppeared(h, g);
        }
    }
    if (!ShouldShow(tl, g, item)) {
        if (item && pGroupGetFlags && (pGroupGetFlags(g) & 0x1) && ShouldShow(tl, g, nullptr)) {
            return CreateOnBar(self, g, nullptr, a);
        }
        return S_OK;
    }
    if (HWND h = item ? ItemWindow(item) : nullptr) {
        HMONITOR bar = GetMonitor_orig(tl);
        std::lock_guard<std::mutex> l(g_mx);
        auto it = g_wins.find(h);
        if (it != g_wins.end()) it->second.bars.insert(bar);
    }
    if (item && PinOnlyOnBar(self, g)) g_swapTick = g_swapHideTick = GetTickCount();
    return CreateOnBar(self, g, item, a);
}

inline HRESULT TaskIncl_hook(void* self, void* g, void* item) {
    if (!g_s.enableIndependentTaskbar) return TaskIncl_orig(self, g, item);
    if (!item && g && pGroupGetFlags && (pGroupGetFlags(g) & 0x1) &&
        !ShouldShow(self, g, nullptr)) {
        return S_OK;
    }
    HWND preH = ItemWindow(item);
    if (IsProtectedMirrorOrTrayWindow(preH)) return S_OK;
    HRESULT hr = TaskIncl_orig(self, g, item);
    HWND h = ItemWindow(item);
    if (h && g && !IsProtectedMirrorOrTrayWindow(h) && IsFrameWindow(h)) {
        OnWindowAppeared(h, g);
        QueuePrune(self, g);
    }
    return hr;
}

inline HRESULT TaskDestroyed_hook(void* self, void* g, void* item, int flags) {
    if (!g_s.enableIndependentTaskbar) return TaskDestroyed_orig(self, g, item, flags);
    HWND h = ItemWindowRaw(item);
    if (h) UntrackWindow(h);
    if (item && g && Pinned(g) && ShouldShow(self, g, nullptr)) g_swapTick = g_swapHideTick = GetTickCount();
    HRESULT hr = TaskDestroyed_orig(self, g, item, flags);
    if (item && g && Pinned(g) && !ShouldShow(self, g, nullptr) &&
        !OtherWindowOnBar(self, g, h)) {
        RemovePinButton(self, g);
        if (g_win10) QueueApply(g);
    }
    return hr;
}

using SetOrder_t = void (*)(void*, void*, int);
inline SetOrder_t SetOrder_orig = nullptr;
inline void SetOrder_hook(void* self, void* g, int pos) {
    if (!g_s.enableIndependentTaskbar) {
        SetOrder_orig(self, g, pos);
        return;
    }
    if (g && pGetTBGroup && pGroupGetFlags && (pGroupGetFlags(g) & 0x1)) {
        void* tl = BarOf(self);
        if (tl && !ShouldShow(tl, g, nullptr)) {
            int i = -1;
            if (!pGetTBGroup(static_cast<char*>(tl) - 0x28, g, &i)) return;
        }
        if (tl && !g_win10 && !g_s.pinsEverywhere) pos = OrderedPos(tl, g, pos);
    }
    SetOrder_orig(self, g, pos);
}

// ============================================================================
// Redistribute & Monitor Changes
// ============================================================================

inline std::set<HWND> g_dirty;
inline bool g_reevalTimer = false;
inline bool g_reevalAll = false;

inline bool Pinned(void* g) {
    return pGroupGetFlags && (pGroupGetFlags(g) & 0x1);
}

inline bool g_selfFlag = false;

inline void RemovePinButton(void* tl, void* g) {
    int i = -1;
    if (pGetTBGroup && !pGetTBGroup(static_cast<char*>(tl) - 0x28, g, &i)) return;
    struct Guard {
        Guard() { g_selfFlag = true; }
        ~Guard() { g_selfFlag = false; }
    } guard;
    bool was = Pinned(g);
    if (was && pGroupUpdateFlags) pGroupUpdateFlags(g, 0x1, 0);
    TaskDestroyed_orig(tl, g, nullptr, 0);
    if (was && !Pinned(g) && pGroupUpdateFlags) pGroupUpdateFlags(g, 0x1, 0x1);
}

inline bool OtherWindowOnBar(void* tl, void* g, HWND exclude) {
    HMONITOR bar = GetMonitor_orig(tl);
    std::vector<HWND> wins;
    {
        std::lock_guard<std::mutex> l(g_mx);
        for (auto& [h, w] : g_wins) {
            if (w.g == g && h != exclude) wins.push_back(h);
        }
    }
    for (HWND h : wins) {
        if (IsWindow(h) && WinAllowed(h, WinMonitor(h), bar)) return true;
    }
    return false;
}

inline void ReevalWindow(HWND h, void* g, const std::set<void*>& bars) {
    void* item = GroupItem(g, h);
    if (!item) return;
    bool pinned = Pinned(g);
    HMONITOR now = WinMonitor(h);
    std::set<HMONITOR> on, allowed;
    bool known = false;
    {
        std::lock_guard<std::mutex> l(g_mx);
        auto it = g_wins.find(h);
        if (it != g_wins.end()) {
            on = it->second.bars;
            known = true;
        }
    }
    int removed = 0, added = 0;
    for (void* tl : bars) {
        HMONITOR bm = GetMonitor_orig(tl);
        bool has = g_win10 ? ItemOnBar(tl, g, h) : (on.count(bm) != 0);
        if (WinAllowed(h, now, bm)) {
            allowed.insert(bm);
            if (!has) {
                CreateOnBar(static_cast<char*>(tl) - 0x28, g, item, 1);
                added++;
            }
        } else if (!known || has) {
            if (pinned && ShouldShow(tl, g, nullptr)) g_swapTick = g_swapHideTick = GetTickCount();
            std::vector<void*> onBar = ItemsOfWindowOnBar(tl, g, h);
            if (onBar.empty() && (g_dpaOffset <= 0 || !pBtnGetNumItems)) onBar.push_back(item);
            for (void* it : onBar) TaskDestroyed_orig(tl, g, it, 0);
            if (pinned && !ShouldShow(tl, g, nullptr) && !OtherWindowOnBar(tl, g, h)) {
                RemovePinButton(tl, g);
            }
            removed++;
        }
    }
    ReleaseItem(item);
    if (g_win10 && pinned && removed) QueueApply(g);
    Wh_Log(L"-> Window on monitor %d: removed from %d taskbar(s), created on %d",
           MonNumber(now), removed, added);
    std::lock_guard<std::mutex> l(g_mx);
    auto it = g_wins.find(h);
    if (it != g_wins.end()) it->second.bars = allowed;
}

inline void ReevalTimerProc() {
    KillTimer(g_msgWnd, kReevalTimerId);
    g_reevalTimer = false;
    RefreshBars();
    ReleaseWindows(false);
    std::set<void*> bars;
    std::vector<std::pair<HWND, void*>> todo;
    {
        std::lock_guard<std::mutex> l(g_mx);
        bars = g_bars;
        for (auto& [h, w] : g_wins) {
            if (g_reevalAll || g_dirty.count(h)) {
                static_cast<IUnknown*>(w.g)->AddRef();
                todo.push_back({h, w.g});
            }
        }
        g_dirty.clear();
        g_reevalAll = false;
    }
    for (auto& [h, g] : todo) {
        ReevalWindow(h, g, bars);
        static_cast<IUnknown*>(g)->Release();
    }
    Wh_Log(L"-> Redistributed %d window(s)", static_cast<int>(todo.size()));
}

inline void QueueReeval(HWND h) {
    {
        std::lock_guard<std::mutex> l(g_mx);
        if (h) g_dirty.insert(h);
        else g_reevalAll = true;
    }
    if (!g_reevalTimer && g_msgWnd) {
        g_reevalTimer = SetTimer(g_msgWnd, kReevalTimerId, 150, nullptr) != 0;
    }
}

inline void FrameTimerProc() {
    std::vector<HWND> moved;
    bool any = false;
    {
        std::lock_guard<std::mutex> l(g_mx);
        for (auto& [h, w] : g_wins) {
            if (!w.frame) continue;
            any = true;
            HMONITOR now = WinMonitor(h, true);
            if (now == w.mon) continue;
            MONITORINFO a{}, b{};
            a.cbSize = sizeof(a);
            b.cbSize = sizeof(b);
            if (w.mon && GetMonitorInfoW(w.mon, &a) && GetMonitorInfoW(now, &b)) {
                g_moveDir = (b.rcMonitor.left > a.rcMonitor.left) ? 1 : -1;
                g_moveTick = GetTickCount();
            }
            w.mon = now;
            moved.push_back(h);
        }
    }
    if (!any) {
        KillTimer(g_msgWnd, kFrameTimerId);
        g_frameTimer = false;
    }
    for (HWND h : moved) QueueReeval(h);
}

inline bool NoteMove(HWND h, HMONITOR& now) {
    bool tracked = false;
    {
        std::lock_guard<std::mutex> l(g_mx);
        tracked = g_wins.count(h) != 0;
    }
    now = WinMonitor(h, tracked);
    HMONITOR old = nullptr;
    bool moved = false;
    if (now) {
        std::lock_guard<std::mutex> l(g_mx);
        auto it = g_wins.find(h);
        if (it != g_wins.end() && it->second.mon != now) {
            old = it->second.mon;
            it->second.mon = now;
            moved = true;
        }
    }
    MONITORINFO a{}, b{};
    a.cbSize = sizeof(a);
    b.cbSize = sizeof(b);
    if (old && GetMonitorInfoW(old, &a) && GetMonitorInfoW(now, &b)) {
        g_moveDir = (b.rcMonitor.left > a.rcMonitor.left) ? 1 : -1;
        g_moveTick = GetTickCount();
    }
    return moved;
}

inline void AfterMove(HWND h, HMONITOR now) {
    if (IsUnloading()) return;
    QueueReeval(h);
    Wh_Log(L"-> Window %p moved to monitor %d", (void*)h, MonNumber(now));
}

using MonChanged_t = void (*)(void*, HWND);
inline MonChanged_t MonChanged_orig = nullptr;
inline void MonChanged_hook(void* self, HWND h) {
    if (!g_s.enableIndependentTaskbar) {
        MonChanged_orig(self, h);
        return;
    }
    HMONITOR now = nullptr;
    bool moved = NoteMove(h, now);
    MonChanged_orig(self, h);
    if (moved) AfterMove(h, now);
}

using MonChanged10_t = void (*)(void*, void*, void*);
inline MonChanged10_t MonChanged10_orig = nullptr;
inline void MonChanged10_hook(void* self, void* g, void* item) {
    if (!g_s.enableIndependentTaskbar) {
        MonChanged10_orig(self, g, item);
        return;
    }
    HWND h = ItemWindow(item);
    HMONITOR now = nullptr;
    bool moved = NoteMove(h, now);
    MonChanged10_orig(self, g, item);
    if (moved) AfterMove(h, now);
}

// ============================================================================
// Message Window & Tray Thread Execution
// ============================================================================

inline LRESULT CALLBACK MsgWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_TIMER && wp == kReevalTimerId) {
        ReevalTimerProc();
        return 0;
    }
    if (msg == WM_TIMER && wp == kPruneTimerId) {
        PruneTimerProc();
        return 0;
    }
    if (msg == WM_TIMER && wp == kFrameTimerId) {
        FrameTimerProc();
        return 0;
    }
    if (msg == WM_TIMER && wp == kSyncTimerId) {
        SyncTimerProc();
        return 0;
    }
    if (msg == WM_TIMER && wp == kDragImageTimerId) {
        DragImageTimerProc();
        return 0;
    }
    if (msg == WM_TIMER && wp == kOrderSaveTimerId) {
        OrderSaveTimerProc();
        return 0;
    }
    if (msg == WM_TIMER && wp == kOrderTimerId) {
        OrderTimerProc();
        return 0;
    }
    if (msg == WM_TIMER && wp == kApplyTimerId) {
        ApplyTimerProc();
        return 0;
    }
    if (msg == WM_COPYDATA) {
        auto* cd = reinterpret_cast<COPYDATASTRUCT*>(lp);
        if (!cd) return 0;
        if (!g_s.enableIndependentTaskbar) return 0;
        std::wstring app;
        if (cd->lpData && cd->cbData >= sizeof(wchar_t)) {
            app.assign(static_cast<const wchar_t*>(cd->lpData), cd->cbData / sizeof(wchar_t));
            app.resize(wcsnlen(app.c_str(), app.size()));
        }
        Wh_Log(L"-> Request from the pin list: %lX", static_cast<unsigned long>(cd->dwData));
        // Fix 2: < 20000 ms matches HandleExtraPin and HandleUnpinOne
        if (cd->dwData == kCopyExtraPin) {
            size_t sep = app.find(L'|');
            std::wstring path = app.substr(0, sep);
            std::wstring aumid = (sep == std::wstring::npos) ? L"" : app.substr(sep + 1);
            return (g_fakeGroup && GetTickCount() - g_jumpTick < 20000 &&
                    HandleExtraPin(aumid.c_str(), path.c_str())) ? 1 : 0;
        }
        if (cd->dwData == kCopySwallowAdd) {
            if (g_fakeGroup && Lower(app) != BaseKeyOf(g_fakeGroup)) SetFakeGroup(nullptr);
            return (!g_swallowAddKey.empty() && GetTickCount() - g_swallowAddTick < 3000 &&
                    Lower(app) == g_swallowAddKey)
                       ? (g_swallowAddKey.clear(), 1)
                       : 0;
        }
        if (cd->dwData == kCopyUnpinOne) return HandleUnpinOne(app.c_str());
        return 0;
    }
    if (msg == kMsgForget) {
        if (!IsUnloading() && wp >= 1 && wp <= static_cast<WPARAM>(kMaxMon)) {
            ForgetMonitor(static_cast<int>(wp));
        }
        return 0;
    }
    if (msg == kMsgSync) {
        if (!IsUnloading() && g_s.enableIndependentTaskbar) SyncAll();
        return 0;
    }
    if (msg == kMsgCleanup) {
        KillTimer(h, kReevalTimerId);
        KillTimer(h, kApplyTimerId);
        KillTimer(h, kSyncTimerId);
        KillTimer(h, kPruneTimerId);
        KillTimer(h, kFrameTimerId);
        KillTimer(h, kOrderTimerId);
        if (KillTimer(h, kOrderSaveTimerId)) SaveOrderOnUnload();
        DestroyDragImage();
        if (g_dragGroup) {
            static_cast<IUnknown*>(g_dragGroup)->Release();
            g_dragGroup = nullptr;
        }
        g_dragFrom = nullptr;
        g_sortingBar = nullptr;
        g_lastCreateBar = nullptr;
        g_frameTimer = false;
        g_syncRuns = 0;
        ReleasePrune();
        ReleasePending();
        SetFakeGroup(nullptr);
        SetJumpGroup(nullptr);
        ReleaseWindows(true);
        g_reevalTimer = false;
        DestroyWindow(h);
        g_msgWnd = nullptr;
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

inline HINSTANCE ModInstance() {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&MsgWndProc), &m);
    return m;
}

inline void EnsureMsgWnd() {
    if (g_msgWnd || g_msgWndFailed || IsUnloading()) return;
    if (!g_msgClassRegistered) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = MsgWndProc;
        wc.hInstance = ModInstance();
        wc.lpszClassName = kMsgClass;
        if (!RegisterClassW(&wc)) {
            g_msgWndFailed = true;
            Wh_Log(L"-> Message window class FAILED (%lu)", GetLastError());
            return;
        }
        g_msgClassRegistered = true;
    }
    g_msgWnd = CreateWindowExW(0, kMsgClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                               nullptr, ModInstance(), nullptr);
    if (!g_msgWnd) {
        g_msgWndFailed = true;
        Wh_Log(L"-> Message window FAILED (%lu)", GetLastError());
        return;
    }
    SetTimer(g_msgWnd, kSyncTimerId, 3000, nullptr);
    std::lock_guard<std::mutex> l(g_forgetMx);
    for (int n : g_pendingForget) PostMessageW(g_msgWnd, kMsgForget, static_cast<WPARAM>(n), 0);
    g_pendingForget.clear();
}

inline UINT g_runMsg = 0;

inline LRESULT CALLBACK RunProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        auto* c = reinterpret_cast<CWPSTRUCT*>(lp);
        if (c->message == g_runMsg && c->lParam == 0x534B) {
            reinterpret_cast<void (*)()>(c->wParam)();
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

inline bool RunOnTrayThread(void (*fn)()) {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    DWORD tid = tray ? GetWindowThreadProcessId(tray, &pid) : 0;
    if (!tid || pid != GetCurrentProcessId()) return false;
    if (tid == GetCurrentThreadId()) {
        fn();
        return true;
    }
    if (!g_runMsg) g_runMsg = RegisterWindowMessageW(L"EDM_TaskbarRunMsg");
    HHOOK hk = SetWindowsHookExW(WH_CALLWNDPROC, RunProc, ModInstance(), tid);
    if (!hk) return false;
    SendMessageW(tray, g_runMsg, reinterpret_cast<WPARAM>(fn), 0x534B);
    UnhookWindowsHookEx(hk);
    return true;
}

inline bool OnTrayThread() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    return tray && GetWindowThreadProcessId(tray, &pid) == GetCurrentThreadId() &&
           pid == GetCurrentProcessId();
}

inline HMONITOR GetMonitor_hook(void* self) {
    if (g_s.enableIndependentTaskbar) {
        AddBar(self);
        if (!IsUnloading() && !g_msgWnd && !g_msgWndFailed && OnTrayThread()) EnsureMsgWnd();
    }
    return GetMonitor_orig(self);
}

// ============================================================================
// Pin Rules (pinRules) & Live Rule Application
// ============================================================================

inline std::map<std::wstring, unsigned> LoadPinRules() {
    std::map<std::wstring, unsigned> r;
    std::vector<wchar_t> buf(32768);
    Wh_GetStringValue(L"pinRules", buf.data(), buf.size());
    std::wstring all = buf.data(), part;
    size_t pos = 0;
    while (pos < all.size()) {
        size_t e = all.find(L';', pos);
        if (e == std::wstring::npos) e = all.size();
        part = all.substr(pos, e - pos);
        size_t bar = part.find(L'|');
        if (bar != std::wstring::npos) {
            unsigned m = wcstoul(part.c_str() + bar + 1, nullptr, 16);
            if (m) r[part.substr(0, bar)] = m;
        }
        pos = e + 1;
    }
    return r;
}

inline void SavePinRules(const std::map<std::wstring, unsigned>& r) {
    std::wstring out;
    wchar_t hex[16]{};
    for (auto& kv : r) {
        swprintf(hex, 16, L"%X", kv.second);
        out += kv.first + L"|" + hex + L";";
    }
    Wh_SetStringValue(L"pinRules", out.c_str());
}

inline void SetRule(const std::wstring& key, unsigned m) {
    auto rules = LoadPinRules();
    auto it = rules.find(key);
    if (m ? (it == rules.end() || it->second != m) : (it != rules.end())) {
        if (m) rules[key] = m;
        else rules.erase(key);
        SavePinRules(rules);
    }
    LoadRules();
}

inline void ApplyPinRule(void* g) {
    if (!Pinned(g)) return;
    std::set<void*> bars;
    {
        std::lock_guard<std::mutex> l(g_mx);
        bars = g_bars;
    }
    for (void* tl : bars) {
        int i = -1;
        bool has = pGetTBGroup && pGetTBGroup(static_cast<char*>(tl) - 0x28, g, &i);
        if (ShouldShow(tl, g, nullptr)) {
            if (!has) CreateOnBar(static_cast<char*>(tl) - 0x28, g, nullptr, 1);
        } else if (has && !OtherWindowOnBar(tl, g, nullptr)) {
            RemovePinButton(tl, g);
        }
    }
}

inline std::vector<void*> g_pendingApply;
inline std::wstring g_newPinKey;
inline bool g_orderAfterApply = false;

inline void QueueApply(void* g) {
    if (!g_msgWnd || !g) return;
    static_cast<IUnknown*>(g)->AddRef();
    g_pendingApply.push_back(g);
    SetTimer(g_msgWnd, kApplyTimerId, 400, nullptr);
}

inline void ApplyTimerProc() {
    KillTimer(g_msgWnd, kApplyTimerId);
    RefreshBars();
    g_newPinKey.clear();
    std::vector<void*> v;
    v.swap(g_pendingApply);
    for (void* g : v) {
        ApplyPinRule(g);
        static_cast<IUnknown*>(g)->Release();
    }
    if (g_orderAfterApply) {
        g_orderAfterApply = false;
        SetTimer(g_msgWnd, kOrderTimerId, 100, nullptr);
    }
}

inline void ReleasePending() {
    for (void* g : g_pendingApply) static_cast<IUnknown*>(g)->Release();
    g_pendingApply.clear();
}

// ============================================================================
// Taskbar Discovery & VTable Validation
// ============================================================================

inline bool Readable(const void* p, size_t n) {
    MEMORY_BASIC_INFORMATION mi{};
    if (!VirtualQuery(p, &mi, sizeof(mi)) || mi.State != MEM_COMMIT) return false;
    if (mi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) return false;
    return static_cast<const char*>(p) + n <=
           static_cast<const char*>(mi.BaseAddress) + mi.RegionSize;
}

inline bool ValidBar(void* tl) {
    if (!tl || !pTlVftUI ||
        !Readable(static_cast<char*>(tl) - 0x28, 0x28 + sizeof(void*)) ||
        *reinterpret_cast<void**>(tl) != pTlVftUI) {
        return false;
    }
    void* first = *reinterpret_cast<void**>(static_cast<char*>(tl) - 0x28);
    bool ok = pTlVftWnd && first == pTlVftWnd;
    for (void* v : pTlVftOther) {
        if (v && v == first) ok = true;
    }
    if (!ok) {
        static bool logged = false;
        if (!logged) Wh_Log(L"-> Unexpected CTaskListWnd layout - taskbar ignored");
        logged = true;
    }
    return ok;
}

inline bool AddBar(void* tl) {
    {
        std::lock_guard<std::mutex> l(g_mx);
        if (g_bars.count(tl)) return true;
    }
    if (!ValidBar(tl)) return false;
    std::lock_guard<std::mutex> l(g_mx);
    g_bars.insert(tl);
    return true;
}

inline BOOL CALLBACK FindListWnd(HWND h, LPARAM lp) {
    auto* found = reinterpret_cast<std::set<void*>*>(lp);
    wchar_t cls[64]{};
    if (!GetClassNameW(h, cls, 64) || wcscmp(cls, L"MSTaskListWClass") != 0) return TRUE;
    char* p = reinterpret_cast<char*>(GetWindowLongPtrW(h, 0));
    if (!p || !Readable(p, 8) || *reinterpret_cast<void**>(p) != pTlVftWnd) {
        Wh_Log(L"-> Taskbar search: window %p without a matching vtable (%p)",
               (void*)h, p ? *reinterpret_cast<void**>(p) : nullptr);
        return TRUE;
    }
    for (int d = 0; d <= 0x400; d += 8) {
        for (int sgn = 0; sgn < 2; sgn++) {
            int off = sgn ? -d : d;
            char* q = p + off;
            if (Readable(q, 8) && *reinterpret_cast<void**>(q) == pTlVftUI) {
                if (ValidBar(q)) found->insert(q);
                return TRUE;
            }
        }
    }
    Wh_Log(L"-> Taskbar search: window %p - tl not found", (void*)h);
    return TRUE;
}

inline BOOL CALLBACK TrayWindowsProc(HWND h, LPARAM lp) {
    wchar_t cls[64]{};
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId() && GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
        (!wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd"))) {
        reinterpret_cast<std::vector<HWND>*>(lp)->push_back(h);
    }
    return TRUE;
}

inline std::vector<HWND> TrayWindows() {
    std::vector<HWND> r;
    EnumWindows(TrayWindowsProc, reinterpret_cast<LPARAM>(&r));
    return r;
}

inline void RefreshBars() {
    if (!pTlVftUI || !pTlVftWnd) return;
    std::set<void*> live;
    for (HWND t : TrayWindows()) EnumChildWindows(t, FindListWnd, reinterpret_cast<LPARAM>(&live));
    {
        std::lock_guard<std::mutex> l(g_mx);
        g_bars = live;
    }
    if (g_dragFrom && !live.count(g_dragFrom)) g_dragFrom = nullptr;
    if (g_sortingBar && !live.count(g_sortingBar)) g_sortingBar = nullptr;
    if (g_lastCreateBar && !live.count(g_lastCreateBar)) g_lastCreateBar = nullptr;
    ReleasePruneFor(live);
}

inline void GroupsOfBar(void* tl, std::set<void*>& groups) {
    for (auto& e : BtnGroupList(tl)) {
        if (IsGroup(e.g) && groups.insert(e.g).second) static_cast<IUnknown*>(e.g)->AddRef();
    }
}

// ============================================================================
// Per-Monitor Button Ordering (pinOrder<n>)
// ============================================================================

inline std::mutex g_orderMx;
inline std::map<int, std::vector<std::wstring>> g_pinOrder;
inline bool g_orderLoaded = false;
inline constexpr size_t kMaxOrder = 100;

inline std::wstring OrderValueName(int n) {
    return L"pinOrder" + std::to_wstring(n);
}

inline std::vector<std::wstring> ParseOrder(const std::wstring& s) {
    std::vector<std::wstring> keys;
    for (size_t p = 0; p < s.size();) {
        size_t q = s.find(L'>', p);
        if (q == std::wstring::npos) q = s.size();
        if (q > p) keys.push_back(s.substr(p, q - p));
        p = q + 1;
    }
    return keys;
}

inline void SaveOrderLocked(int n) {
    auto it = g_pinOrder.find(n);
    if (it == g_pinOrder.end() || it->second.empty()) {
        Wh_DeleteValue(OrderValueName(n).c_str());
        return;
    }
    std::wstring out;
    for (size_t i = 0; i < it->second.size() && i < kMaxOrder; i++) {
        out += (i ? L">" : L"") + it->second[i];
    }
    Wh_SetStringValue(OrderValueName(n).c_str(), out.c_str());
}

inline void SavePinOrderLocked() {
    for (auto& [n, keys] : g_pinOrder) SaveOrderLocked(n);
}

inline void LoadPinOrderLocked() {
    if (g_orderLoaded) return;
    g_orderLoaded = true;
    std::vector<wchar_t> buf(32768);
    for (int n = 1; n <= kMaxMon; n++) {
        buf[0] = 0;
        Wh_GetStringValue(OrderValueName(n).c_str(), buf.data(), buf.size());
        if (buf[0]) g_pinOrder[n] = ParseOrder(buf.data());
    }
}

inline std::vector<void*> BarGroups(void* tl) {
    std::vector<void*> r;
    for (auto& e : BtnGroupList(tl)) {
        if (IsGroup(e.g) && std::find(r.begin(), r.end(), e.g) == r.end()) r.push_back(e.g);
    }
    return r;
}

inline bool PinnedOn(void* tl, void* g) {
    return Pinned(g) && ShouldShow(tl, g, nullptr);
}

inline std::wstring EntryOf(void* tl, void* g) {
    return (PinnedOn(tl, g) ? L"" : L"~") + KeyOf(g);
}

inline std::vector<std::wstring> BarEntries(void* tl) {
    std::vector<std::wstring> r;
    for (void* g : BarGroups(tl)) r.push_back(EntryOf(tl, g));
    return r;
}

inline int RankIn(const std::vector<std::wstring>& v, void* g) {
    std::wstring k = KeyOf(g);
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i] == k ||
            (v[i].size() == k.size() + 1 && v[i][0] == L'~' && v[i].compare(1, k.size(), k) == 0)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

inline bool SyncOrderLocked(void* tl, std::vector<std::wstring>& v) {
    std::vector<void*> groups = BarGroups(tl);
    std::set<std::wstring> here;
    bool changed = false;
    for (void* g : groups) {
        std::wstring e = EntryOf(tl, g);
        here.insert(e);
        int r = RankIn(v, g);
        if (r < 0) {
            v.push_back(e);
            changed = true;
        } else if (v[r] != e) {
            v[r] = e;
            changed = true;
        }
    }
    for (int pass = 0; pass < 2 && v.size() > kMaxOrder; pass++) {
        for (auto it = v.begin(); it != v.end() && v.size() > kMaxOrder;) {
            if (!here.count(*it) && (pass == 1 || (*it)[0] == L'~')) {
                it = v.erase(it);
                changed = true;
            } else {
                ++it;
            }
        }
    }
    if (v.size() > kMaxOrder) {
        v.resize(kMaxOrder);
        changed = true;
    }
    return changed;
}

inline void PlacePin(void* tl, const std::wstring& key, int index) {
    int mon = tl ? MonNumber(GetMonitor_orig(tl)) : 0;
    if (mon < 1 || key.empty() || index < 0 || g_s.pinsEverywhere) return;
    std::vector<std::wstring> front;
    auto list = BtnGroupList(tl);
    for (int i = 0; i < std::min(index, static_cast<int>(list.size())); i++) {
        void* g = list[i].g;
        if (IsGroup(g) && KeyOf(g) != key) front.push_back(EntryOf(tl, g));
    }
    std::lock_guard<std::mutex> l(g_orderMx);
    LoadPinOrderLocked();
    auto& v = g_pinOrder[mon];
    SyncOrderLocked(tl, v);
    std::erase(v, key);
    std::erase(v, L"~" + key);
    size_t at = 0;
    for (auto& k : front) {
        auto f = std::find(v.begin(), v.end(), k);
        if (f != v.end()) at = std::max(at, static_cast<size_t>(f - v.begin()) + 1);
    }
    v.insert(v.begin() + static_cast<std::ptrdiff_t>(at), key);
    SaveOrderLocked(mon);
    g_orderAfterApply = true;
    Wh_Log(L"-> Pin placed at position %d on monitor %d: %ls",
           static_cast<int>(at) + 1, mon, key.c_str());
}

inline int OrderedPos(void* tl, void* g, int pos) {
    int mon = MonNumber(GetMonitor_orig(tl));
    std::lock_guard<std::mutex> l(g_orderMx);
    LoadPinOrderLocked();
    auto it = g_pinOrder.find(mon);
    if (it == g_pinOrder.end() || it->second.empty()) return pos;
    int r = RankIn(it->second, g);
    return (r >= 0) ? r : static_cast<int>(it->second.size()) + pos;
}

using GetVisualOrder_t = int (*)(void*);
inline GetVisualOrder_t GetVisualOrder_orig = nullptr;
inline thread_local std::map<void*, int>* g_visualMap = nullptr;

inline int GetVisualOrder_hook(void* g) {
    if (g_s.enableIndependentTaskbar && g_visualMap) {
        auto it = g_visualMap->find(g);
        if (it != g_visualMap->end()) return it->second;
    }
    return GetVisualOrder_orig(g);
}

inline void BuildVisualMap(void* tl, std::map<void*, int>& m) {
    int mon = tl ? MonNumber(GetMonitor_orig(tl)) : 0;
    if (mon < 1 || !GetVisualOrder_orig || g_s.pinsEverywhere || g_visualMap) return;
    std::vector<void*> groups = BarGroups(tl);
    std::vector<int> slots;
    for (void* g : groups) slots.push_back(GetVisualOrder_orig(g));
    std::sort(slots.begin(), slots.end());
    bool own = std::adjacent_find(slots.begin(), slots.end()) != slots.end();
    if (own) {
        slots.clear();
        for (size_t k = 0; k < groups.size(); k++) {
            slots.push_back(-1000000 + mon * 10000 + static_cast<int>(k));
        }
    }
    if (!(tl == g_sortingBar && GetTickCount() - g_sortingTick < 60000)) {
        std::lock_guard<std::mutex> l(g_orderMx);
        LoadPinOrderLocked();
        auto& v = g_pinOrder[mon];
        if (SyncOrderLocked(tl, v) && g_msgWnd) SetTimer(g_msgWnd, kOrderSaveTimerId, 5000, nullptr);
        std::stable_sort(groups.begin(), groups.end(),
                         [&](void* a, void* b) { return RankIn(v, a) < RankIn(v, b); });
    }
    for (size_t k = 0; k < groups.size(); k++) m[groups[k]] = slots[k];
}

using UpdateVisual_t = void (*)(void*);
inline UpdateVisual_t UpdateVisual_orig = nullptr;
inline void UpdateVisual_hook(void* self) {
    if (!g_s.enableIndependentTaskbar) {
        UpdateVisual_orig(self);
        return;
    }
    std::map<void*, int> m;
    BuildVisualMap(BarOf(self), m);
    bool own = !m.empty();
    if (own) g_visualMap = &m;
    UpdateVisual_orig(self);
    if (own) g_visualMap = nullptr;
}

using UpdateVisual11_t = void (*)(void*, void*, int);
inline UpdateVisual11_t UpdateVisual11_orig = nullptr;
inline void UpdateVisual11_hook(void* self, void* g, int order) {
    if (!g_s.enableIndependentTaskbar) {
        UpdateVisual11_orig(self, g, order);
        return;
    }
    std::map<void*, int> m;
    BuildVisualMap(BarOf(self), m);
    bool own = !m.empty();
    if (own) g_visualMap = &m;
    UpdateVisual11_orig(self, g, order);
    if (own) g_visualMap = nullptr;
}

using CreateTBGroup_t = void* (*)(void*, void*, int);
inline CreateTBGroup_t CreateTBGroup_orig = nullptr;
inline void* CreateTBGroup_hook(void* self, void* g, int index) {
    if (!g_s.enableIndependentTaskbar) return CreateTBGroup_orig(self, g, index);
    void* tl = BarOf(self);
    int mon = tl ? MonNumber(GetMonitor_orig(tl)) : 0;
    DWORD now = GetTickCount();
    bool rebuild = (now - g_initTick < 10000) ||
                   (tl == g_lastCreateBar && now - g_lastCreateTick < 1000);
    g_lastCreateBar = tl;
    g_lastCreateTick = now;
    if (mon >= 1 && g && index >= 0 && !g_s.pinsEverywhere) {
        std::vector<void*> groups = BarGroups(tl);
        std::lock_guard<std::mutex> l(g_orderMx);
        LoadPinOrderLocked();
        auto& v = g_pinOrder[mon];
        bool pinned = PinnedOn(tl, g);
        if (!pinned && !rebuild) {
            std::erase(v, KeyOf(g));
            std::erase(v, L"~" + KeyOf(g));
        }
        SyncOrderLocked(tl, v);
        int r = RankIn(v, g);
        if (r < 0) {
            v.push_back(EntryOf(tl, g));
            r = static_cast<int>(v.size()) - 1;
        }
        if (!rebuild && (pinned || index != (std::numeric_limits<int>::max)())) {
            int at = 0;
            for (void* x : groups) at += (x != g && RankIn(v, x) < r) ? 1 : 0;
            index = at;
        }
        if (g_msgWnd) SetTimer(g_msgWnd, kOrderSaveTimerId, 5000, nullptr);
    }
    return CreateTBGroup_orig(self, g, index);
}

inline void ApplyPinOrder(void* tl) {
    if (!GetVisualOrder_orig || g_s.pinsEverywhere) return;
    if (UpdateVisual_orig) {
        UpdateVisual_hook(tl);
    } else if (UpdateVisual11_orig) {
        for (void* g : BarGroups(tl)) {
            if (PinnedOn(tl, g)) UpdateVisual11_hook(tl, g, GetVisualOrder_orig(g));
        }
    }
}

inline void SaveBarOrder(void* tl) {
    int n = tl ? MonNumber(GetMonitor_orig(tl)) : 0;
    if (n < 1 || g_s.pinsEverywhere) return;
    std::set<void*> bars;
    {
        std::lock_guard<std::mutex> l(g_mx);
        bars = g_bars;
    }
    std::lock_guard<std::mutex> l(g_orderMx);
    LoadPinOrderLocked();
    for (void* b : bars) {
        int bn = (b != tl) ? MonNumber(GetMonitor_orig(b)) : 0;
        if (bn >= 1 && !g_pinOrder.count(bn)) g_pinOrder[bn] = BarEntries(b);
    }
    g_pinOrder[n] = BarEntries(tl);
    SavePinOrderLocked();
    Wh_Log(L"-> Order of monitor %d saved (%d buttons)", n, static_cast<int>(g_pinOrder[n].size()));
}

// ============================================================================
// Cross-Monitor Pin Drag & Drop (Win10 _StartDragGroup/_FinishDragGroup & Win11 UIA)
// ============================================================================

inline void* GroupAtIndex(void* tl, int i) {
    auto list = BtnGroupList(tl);
    return (i >= 0 && i < static_cast<int>(list.size()) && IsGroup(list[i].g)) ? list[i].g : nullptr;
}

inline int GroupIndexOfTask(void* tl, int task) {
    if (task < 0 || !pBtnGetNumItems) return -1;
    auto list = BtnGroupList(tl);
    for (int k = 0; k < static_cast<int>(list.size()); k++) {
        int items = IsGroup(list[k].g) ? pBtnGetNumItems(list[k].tbg) : 0;
        int n = (items > 0) ? (items + 1) : 1;
        if (task < n) return k;
        task -= n;
    }
    return static_cast<int>(list.size());
}

inline HWND TrayAt(POINT pt, HMONITOR* mon) {
    for (HWND h : TrayWindows()) {
        RECT r{};
        if (IsWindowVisible(h) && GetWindowRect(h, &r) && PtInRect(&r, pt)) {
            if (mon) *mon = WinMonitor(h);
            return h;
        }
    }
    if (mon) *mon = nullptr;
    return nullptr;
}

inline HMONITOR TaskbarMonitorAt(POINT pt) {
    HMONITOR m = nullptr;
    TrayAt(pt, &m);
    return m;
}

using StartDrag_t = void (*)(void*, int, int);
inline StartDrag_t StartDrag_orig = nullptr;
inline void StartDrag_hook(void* self, int x, int y) {
    if (!g_s.enableIndependentTaskbar) {
        StartDrag_orig(self, x, y);
        return;
    }
    if (g_dragGroup) static_cast<IUnknown*>(g_dragGroup)->Release();
    g_dragGroup = nullptr;
    g_dragFrom = BarOf(self);
    g_sortingBar = g_dragFrom;
    g_sortingTick = GetTickCount();
    void* g = nullptr;
    if (g_dragFrom && pTaskIndexHitTest) {
        POINT p{x, y};
        int i = pTaskIndexHitTest(static_cast<char*>(g_dragFrom) - 0x28 + 0x40, &p);
        g = GroupAtIndex(g_dragFrom, GroupIndexOfTask(g_dragFrom, i));
    }
    if (g && PinnedOn(g_dragFrom, g)) {
        static_cast<IUnknown*>(g)->AddRef();
        NoteDragInput();
        g_dragGroup = g;
        CreateDragImage(g, g_dragFrom ? GetMonitor_orig(g_dragFrom) : nullptr);
    }
    StartDrag_orig(self, x, y);
}

inline HWND g_dragImg = nullptr;
inline HMONITOR g_dragImgFrom = nullptr;
inline constexpr int kDragImgSize = 48;

struct DragTray {
    HWND h;
    RECT r;
    HMONITOR mon;
};
inline std::vector<DragTray> g_dragTrays;
inline bool g_dragByMouse = true;

inline bool PrimaryButtonDown() {
    return (GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) & 0x8000) != 0;
}

inline void NoteDragInput() {
    INPUT_MESSAGE_SOURCE src{};
    g_dragByMouse = !GetCurrentInputMessageSource(&src) || src.deviceType == IMDT_MOUSE ||
                    src.deviceType == IMDT_UNAVAILABLE;
}

inline HBITMAP GroupIcon(void* g, int size) {
    winrt::com_ptr<IShellItemImageFactory> f;
    std::wstring lnk = GroupLinkPath(g);
    if (!lnk.empty()) SHCreateItemFromParsingName(lnk.c_str(), nullptr, IID_PPV_ARGS(f.put()));
    PCWSTR id = pGroupGetAppID ? pGroupGetAppID(g) : nullptr;
    if (!f && id) {
        std::wstring p = std::wstring(L"shell:AppsFolder\\") + id;
        SHCreateItemFromParsingName(p.c_str(), nullptr, IID_PPV_ARGS(f.put()));
    }
    HBITMAP bmp = nullptr;
    if (f) f->GetImage(SIZE{size, size}, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &bmp);
    return bmp;
}

inline void DestroyDragImage() {
    if (g_msgWnd) KillTimer(g_msgWnd, kDragImageTimerId);
    if (g_dragImg) DestroyWindow(g_dragImg);
    g_dragImg = nullptr;
}

inline void CreateDragImage(void* g, HMONITOR from) {
    DestroyDragImage();
    if (!g_msgWnd || IsUnloading()) return;
    if (!g_dragImgClassRegistered) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = DefWindowProcW;
        wc.hInstance = ModInstance();
        wc.lpszClassName = kDragImgClass;
        if (!RegisterClassW(&wc)) return;
        g_dragImgClassRegistered = true;
    }
    g_dragTrays.clear();
    UINT dpi = 96;
    for (HWND h : TrayWindows()) {
        DragTray t{h, {}, WinMonitor(h)};
        if (IsWindowVisible(h) && GetWindowRect(h, &t.r)) g_dragTrays.push_back(t);
        if (t.mon == from) dpi = GetDpiForWindow(h);
    }
    HBITMAP bmp = GroupIcon(g, MulDiv(kDragImgSize, dpi ? static_cast<int>(dpi) : 96, 96));
    if (!bmp) return;
    BITMAP bm{};
    GetObjectW(bmp, sizeof(bm), &bm);
    g_dragImg = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
        kDragImgClass, L"", WS_POPUP, 0, 0, bm.bmWidth, bm.bmHeight, nullptr, nullptr,
        ModInstance(), nullptr);
    if (g_dragImg) {
        HDC screen = GetDC(nullptr);
        HDC mem = CreateCompatibleDC(screen);
        HGDIOBJ old = SelectObject(mem, bmp);
        POINT src{0, 0};
        SIZE sz{bm.bmWidth, bm.bmHeight};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 190, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_dragImg, screen, nullptr, &sz, mem, &src, 0, &bf, ULW_ALPHA);
        SelectObject(mem, old);
        DeleteDC(mem);
        ReleaseDC(nullptr, screen);
        g_dragImgFrom = from;
        SetTimer(g_msgWnd, kDragImageTimerId, 15, nullptr);
    }
    DeleteObject(bmp);
}

inline void DragImageTimerProc() {
    if (!g_dragImg || (g_dragByMouse && !PrimaryButtonDown())) {
        DestroyDragImage();
        return;
    }
    POINT pt{};
    GetCursorPos(&pt);
    const DragTray* over = nullptr;
    for (auto& t : g_dragTrays) {
        if (PtInRect(&t.r, pt)) over = &t;
    }
    bool show = !over || over->mon != g_dragImgFrom;
    if (over && show && !g_win10) ReadButtonsAsync(over->h);
    RECT r{};
    GetWindowRect(g_dragImg, &r);
    SetWindowPos(g_dragImg, HWND_TOPMOST,
                 pt.x - (r.right - r.left) / 2, pt.y - (r.bottom - r.top) / 2,
                 0, 0, SWP_NOSIZE | SWP_NOACTIVATE | (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
}

inline bool MovePinTo(void* g, HMONITOR from, HMONITOR target, int index) {
    if (!g || !from || !target || target == from || g_s.pinsEverywhere || !Pinned(g)) return false;
    int a = MonNumber(from), b = MonNumber(target);
    if (a < 1 || b < 1) return false;
    unsigned m = (MaskOf(g) & ~(1u << (a - 1))) | (1u << (b - 1));
    if (index >= 0) PlacePin(BarOnMonitor(target), KeyOf(g), index);
    SetRule(BaseKeyOf(g), m);
    Wh_Log(L"-> Pin moved from monitor %d to %d (mask 0x%X): %ls", a, b, m, AppOf(g));
    QueueApply(g);
    return true;
}

struct ListAt {
    POINT pt;
    HWND h;
};

inline BOOL CALLBACK ListAtChild(HWND h, LPARAM lp) {
    auto* t = reinterpret_cast<ListAt*>(lp);
    wchar_t cls[64]{};
    RECT r{};
    if (GetClassNameW(h, cls, ARRAYSIZE(cls)) && !wcscmp(cls, L"MSTaskListWClass") &&
        GetWindowRect(h, &r) && PtInRect(&r, t->pt)) {
        t->h = h;
        return FALSE;
    }
    return TRUE;
}

inline BOOL CALLBACK ListAtTray(HWND h, LPARAM lp) {
    wchar_t cls[64]{};
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId() && GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
        (!wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd"))) {
        EnumChildWindows(h, ListAtChild, lp);
    }
    return !reinterpret_cast<ListAt*>(lp)->h;
}

inline int DropIndex10(void* tl, POINT pt) {
    if (!tl || !pTaskIndexHitTest) return -1;
    ListAt t{pt, nullptr};
    EnumWindows(ListAtTray, reinterpret_cast<LPARAM>(&t));
    if (!t.h || !ScreenToClient(t.h, &pt)) return -1;
    int i = pTaskIndexHitTest(static_cast<char*>(tl) - 0x28 + 0x40, &pt);
    return (i >= 0) ? GroupIndexOfTask(tl, i) : (std::numeric_limits<int>::max)();
}

using FinishDrag_t = void (*)(void*);
inline FinishDrag_t FinishDrag_orig = nullptr;
inline void FinishDrag_hook(void* self) {
    if (!g_s.enableIndependentTaskbar) {
        FinishDrag_orig(self);
        return;
    }
    void* tl = BarOf(self);
    void* g = g_dragGroup;
    g_dragGroup = nullptr;
    POINT pt{};
    GetCursorPos(&pt);
    HMONITOR target = TaskbarMonitorAt(pt);
    HMONITOR from = tl ? GetMonitor_orig(tl) : nullptr;
    DestroyDragImage();
    FinishDrag_orig(self);
    if (tl && (!target || target == from)) SaveBarOrder(tl);
    g_sortingBar = nullptr;
    if (g && tl == g_dragFrom) MovePinTo(g, from, target, DropIndex10(BarOnMonitor(target), pt));
    if (g) static_cast<IUnknown*>(g)->Release();
}

inline void* BarOnMonitor(HMONITOR m) {
    std::lock_guard<std::mutex> l(g_mx);
    for (void* tl : g_bars) {
        if (GetMonitor_orig(tl) == m) return tl;
    }
    return nullptr;
}

struct Float2 {
    float x, y;
};
using DragStarted11_t = void (*)(void*, Float2);
inline DragStarted11_t DragStarted11_orig = nullptr;

inline void DragStarted11_hook(void* self, Float2 pt) {
    if (!g_s.enableIndependentTaskbar) {
        DragStarted11_orig(self, pt);
        return;
    }
    if (g_dragGroup) static_cast<IUnknown*>(g_dragGroup)->Release();
    g_dragGroup = nullptr;
    POINT p{};
    GetCursorPos(&p);
    void* tl = BarOnMonitor(MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST));
    g_dragFrom = tl;
    g_sortingBar = tl;
    g_sortingTick = GetTickCount();
    int pos = (tl && pPositionInSet) ? pPositionInSet(self) : 0;
    void* g = (pos >= 1) ? GroupAtIndex(tl, pos - 1) : nullptr;
    if (g && PinnedOn(tl, g)) {
        static_cast<IUnknown*>(g)->AddRef();
        NoteDragInput();
        g_dragGroup = g;
        CreateDragImage(g, g_dragFrom ? GetMonitor_orig(g_dragFrom) : nullptr);
    }
    DragStarted11_orig(self, pt);
}

inline std::mutex g_threadsMx;
inline std::vector<HANDLE> g_threads;

inline bool StartWorker(LPTHREAD_START_ROUTINE proc, void* param) {
    HANDLE t = CreateThread(nullptr, 0, proc, param, 0, nullptr);
    if (!t) return false;
    std::lock_guard<std::mutex> l(g_threadsMx);
    std::erase_if(g_threads, [](HANDLE h) {
        if (WaitForSingleObject(h, 0) != WAIT_OBJECT_0) return false;
        CloseHandle(h);
        return true;
    });
    g_threads.push_back(t);
    return true;
}

inline std::mutex g_btnMx;
inline HWND g_btnTray = nullptr;
inline std::vector<int> g_btnCenters;
inline DWORD g_btnTick = 0;
inline HANDLE g_btnEvent = nullptr;
inline std::atomic<HWND> g_btnRequest{nullptr};
inline std::atomic<bool> g_btnStarted{false};

inline bool ReadButtons(IUIAutomation* uia, HWND tray, std::vector<int>& centers) {
    winrt::com_ptr<IUIAutomationElement> bar;
    winrt::com_ptr<IUIAutomationCondition> cond;
    winrt::com_ptr<IUIAutomationElementArray> all;
    VARIANT cls;
    VariantInit(&cls);
    cls.vt = VT_BSTR;
    cls.bstrVal = SysAllocString(L"Taskbar.TaskListButtonAutomationPeer");
    int n = 0;
    bool ok = cls.bstrVal && SUCCEEDED(uia->ElementFromHandle(tray, bar.put())) && bar &&
              SUCCEEDED(uia->CreatePropertyCondition(UIA_ClassNamePropertyId, cls, cond.put())) &&
              SUCCEEDED(bar->FindAll(TreeScope_Descendants, cond.get(), all.put())) && all &&
              SUCCEEDED(all->get_Length(&n));
    for (int i = 0; ok && i < n; i++) {
        winrt::com_ptr<IUIAutomationElement> e;
        RECT r{};
        if (SUCCEEDED(all->GetElement(i, e.put())) && e &&
            SUCCEEDED(e->get_CurrentBoundingRectangle(&r))) {
            centers.push_back((r.left + r.right) / 2);
        }
    }
    VariantClear(&cls);
    return ok;
}

inline DWORD WINAPI ReadButtonsThread(LPVOID) {
    bool com = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    {
        winrt::com_ptr<IUIAutomation> uia;
        if (com) CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(uia.put()));
        while (WaitForSingleObject(g_btnEvent, INFINITE) == WAIT_OBJECT_0 && !IsUnloading()) {
            HWND tray = g_btnRequest.exchange(nullptr);
            std::vector<int> centers;
            if (!tray || !uia || !ReadButtons(uia.get(), tray, centers)) continue;
            std::lock_guard<std::mutex> l(g_btnMx);
            g_btnTray = tray;
            g_btnCenters = std::move(centers);
            g_btnTick = GetTickCount();
        }
    }
    if (com) CoUninitialize();
    return 0;
}

inline void ReadButtonsAsync(HWND tray) {
    if (!tray || IsUnloading()) return;
    {
        std::lock_guard<std::mutex> l(g_btnMx);
        if (g_btnTray == tray && GetTickCount() - g_btnTick < 250) return;
    }
    if (!g_btnStarted.exchange(true)) {
        g_btnEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (g_btnEvent && !StartWorker(ReadButtonsThread, nullptr)) {
            CloseHandle(g_btnEvent);
            g_btnEvent = nullptr;
            g_btnStarted = false;
        }
    }
    if (!g_btnEvent) return;
    g_btnRequest = tray;
    SetEvent(g_btnEvent);
}

inline int ButtonIndexAt(HWND tray, POINT pt) {
    std::lock_guard<std::mutex> l(g_btnMx);
    if (!tray || g_btnTray != tray || GetTickCount() - g_btnTick > 3000) return -1;
    int i = 0;
    for (int c : g_btnCenters) i += (c < pt.x) ? 1 : 0;
    return i;
}

using DragCompleted11_t = void (*)(void*);
inline DragCompleted11_t DragCompleted11_orig = nullptr;
inline void DragCompleted11_hook(void* self) {
    if (!g_s.enableIndependentTaskbar) {
        DragCompleted11_orig(self);
        return;
    }
    void* g = g_dragGroup;
    g_dragGroup = nullptr;
    POINT p{};
    GetCursorPos(&p);
    HMONITOR target = nullptr;
    HWND tray = TrayAt(p, &target);
    DestroyDragImage();
    DragCompleted11_orig(self);
    if (g_dragFrom && (!target || target == GetMonitor_orig(g_dragFrom))) SaveBarOrder(g_dragFrom);
    g_sortingBar = nullptr;
    if (g && g_dragFrom) MovePinTo(g, GetMonitor_orig(g_dragFrom), target, ButtonIndexAt(tray, p));
    if (g) static_cast<IUnknown*>(g)->Release();
}

using PersistOrder_t = void (*)(void*);
inline PersistOrder_t PersistOrder_orig = nullptr;
inline void PersistOrder_hook(void* self) {
    if (!g_s.enableIndependentTaskbar) {
        PersistOrder_orig(self);
        return;
    }
    void* tl = BarOf(self);
    bool user = false;
    if (FinishDrag_orig) {
        user = false;
    } else if (tl && !RecentPinEvent()) {
        POINT pt{};
        GetCursorPos(&pt);
        user = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST) == GetMonitor_orig(tl);
    }
    if (user) SaveBarOrder(tl);
    PersistOrder_orig(self);
    if (g_msgWnd && !g_s.pinsEverywhere) SetTimer(g_msgWnd, kOrderTimerId, 250, nullptr);
}

inline void SaveOrderOnUnload() {
    std::vector<wchar_t> probe(32768);
    Wh_GetStringValue(L"monitorSlots", probe.data(), probe.size());
    if (!probe[0]) return;
    std::lock_guard<std::mutex> l(g_orderMx);
    if (g_orderLoaded) SavePinOrderLocked();
    Wh_Log(L"-> Button order saved on unload");
}

inline void OrderSaveTimerProc() {
    KillTimer(g_msgWnd, kOrderSaveTimerId);
    std::lock_guard<std::mutex> l(g_orderMx);
    if (g_orderLoaded) SavePinOrderLocked();
}

inline void OrderTimerProc() {
    KillTimer(g_msgWnd, kOrderTimerId);
    RefreshBars();
    std::set<void*> bars;
    {
        std::lock_guard<std::mutex> l(g_mx);
        bars = g_bars;
    }
    for (void* tl : bars) ApplyPinOrder(tl);
}

// ============================================================================
// Startup & Runtime Sync
// ============================================================================

inline void SyncAll() {
    if (!g_s.enableIndependentTaskbar || !pGroupVft || !pGroupItemFromWindow || !GetMonitor_orig) return;
    RefreshBars();
    std::set<void*> bars;
    {
        std::lock_guard<std::mutex> l(g_mx);
        bars = g_bars;
    }
    std::set<void*> groups;
    for (void* tl : bars) GroupsOfBar(tl, groups);
    std::vector<HWND> wins;
    EnumWindows(CollectWnd, reinterpret_cast<LPARAM>(&wins));
    int moved = 0, pinsOff = 0, pinsOn = 0;
    for (void* g : groups) {
        for (HWND h : wins) {
            void* item = GroupItem(g, h);
            if (!item) continue;
            TrackWindow(h, g);
            HMONITOR now = WinMonitor(h);
            std::set<HMONITOR> allowed;
            for (void* tl : bars) {
                HMONITOR bm = GetMonitor_orig(tl);
                if (WinAllowed(h, now, bm)) {
                    allowed.insert(bm);
                    if (!ItemOnBar(tl, g, h)) CreateOnBar(static_cast<char*>(tl) - 0x28, g, item, 1);
                }
            }
            {
                std::lock_guard<std::mutex> l(g_mx);
                auto it = g_wins.find(h);
                if (it != g_wins.end()) it->second.bars = allowed;
            }
            ReleaseItem(item);
        }
    }
    for (void* g : groups) {
        for (void* tl : bars) moved += PruneForeignItems(tl, g);
    }
    for (void* g : groups) {
        if (!Pinned(g)) continue;
        for (void* tl : bars) {
            int i = -1;
            bool has = pGetTBGroup && pGetTBGroup(static_cast<char*>(tl) - 0x28, g, &i) != nullptr;
            if (ShouldShow(tl, g, nullptr)) {
                if (!has) {
                    CreateOnBar(static_cast<char*>(tl) - 0x28, g, nullptr, 1);
                    pinsOn++;
                }
            } else if (has && !OtherWindowOnBar(tl, g, nullptr)) {
                RemovePinButton(tl, g);
                pinsOff++;
            }
        }
    }
    for (void* g : groups) static_cast<IUnknown*>(g)->Release();
    for (void* tl : bars) ApplyPinOrder(tl);
    Wh_Log(L"-> Sync: %d groups, %d taskbars, window fixes %d, pins removed %d, pins added %d",
           static_cast<int>(groups.size()), static_cast<int>(bars.size()), moved, pinsOff, pinsOn);
}

inline void SyncTimerProc() {
    KillTimer(g_msgWnd, kSyncTimerId);
    SyncAll();
    if (++g_syncRuns < 2) SetTimer(g_msgWnd, kSyncTimerId, 5000, nullptr);
}

// ============================================================================
// Per-Taskbar .lnk Copies (TaskbarLinks\M<n>) & taskbar-grouping Workaround
// ============================================================================

inline std::wstring g_linkRoot;

inline std::wstring BarLinkDir(int mon) {
    if (g_linkRoot.empty()) return L"";
    wchar_t d[40]{};
    swprintf(d, 40, L"\\M%d", mon);
    return g_linkRoot + d;
}

inline void ForgetMonitor(int n) {
    auto rules = LoadPinRules();
    for (auto& [key, mask] : rules) mask &= ~(1u << (n - 1));
    std::erase_if(rules, [](const auto& kv) { return kv.second == 0; });
    SavePinRules(rules);
    LoadRules();
    {
        std::lock_guard<std::mutex> l(g_orderMx);
        LoadPinOrderLocked();
        g_pinOrder.erase(n);
        SaveOrderLocked(n);
    }
    std::wstring dir = BarLinkDir(n);
    if (!dir.empty()) {
        WIN32_FIND_DATAW fd{};
        HANDLE h = FindFirstFileW((dir + L"\\*.lnk").c_str(), &fd);
        if (h != INVALID_HANDLE_VALUE) {
            do {
                DeleteFileW((dir + L"\\" + fd.cFileName).c_str());
            } while (FindNextFileW(h, &fd));
            FindClose(h);
        }
        RemoveDirectoryW(dir.c_str());
    }
    if (g_msgWnd) PostMessageW(g_msgWnd, kMsgSync, 0, 0);
    Wh_Log(L"-> Taskbar number %d reused for a new monitor", n);
}

inline void InitLinkRoot() {
    wchar_t b[MAX_PATH]{};
    if (!Wh_GetModStoragePath(b, MAX_PATH) || !*b) return;
    g_linkRoot = std::wstring(b) + L"\\TaskbarLinks";
}

inline std::wstring GroupLinkPath(void* g) {
    PCIDLIST_ABSOLUTE p = pGroupGetShortcutIDList ? pGroupGetShortcutIDList(g) : nullptr;
    wchar_t path[MAX_PATH]{};
    if (!p || !SHGetPathFromIDListW(p, path)) return L"";
    std::wstring s = path;
    if (s.size() < 4 || _wcsicmp(s.c_str() + s.size() - 4, L".lnk") != 0) return L"";
    return s;
}

inline std::wstring FindStartMenuLink(const std::wstring& dir, const std::wstring& appId, int depth) {
    WIN32_FIND_DATAW fd{};
    HANDLE f = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (f == INVALID_HANDLE_VALUE) return L"";
    std::wstring found;
    std::vector<std::wstring> subs;
    do {
        std::wstring n = fd.cFileName;
        if (n == L"." || n == L"..") continue;
        std::wstring p = dir + L"\\" + n;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) subs.push_back(p);
        } else if (n.size() > 4 && _wcsicmp(n.c_str() + n.size() - 4, L".lnk") == 0 &&
                   _wcsicmp(FileAppId(p).c_str(), appId.c_str()) == 0) {
            found = p;
        }
    } while (found.empty() && FindNextFileW(f, &fd));
    FindClose(f);
    if (depth > 0) {
        for (size_t i = 0; found.empty() && i < subs.size(); i++) {
            found = FindStartMenuLink(subs[i], appId, depth - 1);
        }
    }
    return found;
}

inline std::wstring KnownFolder(REFKNOWNFOLDERID id) {
    PWSTR p = nullptr;
    std::wstring r;
    if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &p)) && p) r = p;
    CoTaskMemFree(p);
    return r;
}

inline std::wstring StartMenuLinkForWindowId(const std::wstring& id) {
    size_t n = id.empty() ? 0 : BaseAppIdLen(id.c_str());
    if (!n || n == id.size()) return L"";
    std::wstring b = id.substr(0, n);
    struct Hit {
        std::wstring path;
        DWORD tick;
    };
    static std::mutex cacheMx;
    static std::map<std::wstring, Hit> cache;
    std::wstring key = Lower(b);
    {
        std::lock_guard<std::mutex> l(cacheMx);
        auto it = cache.find(key);
        if (it != cache.end()) {
            const Hit& h = it->second;
            if (h.path.empty() ? (GetTickCount() - h.tick < 5 * 60 * 1000)
                               : (GetFileAttributesW(h.path.c_str()) != INVALID_FILE_ATTRIBUTES)) {
                return h.path;
            }
        }
    }
    std::wstring found;
    for (const KNOWNFOLDERID* k : {&FOLDERID_Programs, &FOLDERID_CommonPrograms}) {
        std::wstring sm = KnownFolder(*k);
        if (!sm.empty()) found = FindStartMenuLink(sm, b, 3);
        if (!found.empty()) break;
    }
    std::lock_guard<std::mutex> l(cacheMx);
    cache[key] = {found, GetTickCount()};
    return found;
}

inline PIDLIST_ABSOLUTE StartMenuPidlForWindow(PCIDLIST_ABSOLUTE pidl, const std::wstring& id) {
    std::wstring start = StartMenuLinkForWindowId(id);
    wchar_t path[MAX_PATH]{};
    if (start.empty() || !pidl || !SHGetPathFromIDListW(pidl, path)) return nullptr;
    Target t;
    ResolveTarget(start, t);
    if (Lower(FileName(path)) != (t.exactPath.empty() ? t.name : FileName(t.exactPath))) return nullptr;
    PIDLIST_ABSOLUTE lnk = ILCreateFromPathW(start.c_str());
    if (lnk) Wh_Log(L"-> Pinning Start menu shortcut instead of window %ls: %ls", id.c_str(), start.c_str());
    return lnk;
}

inline bool ShouldSkipPerMonitorLinkCopy(void* g, const std::wstring& origPath) {
    if (g_s.pinsEverywhere.load()) return true;
    if (g && BaseKeyOf(g) == L"microsoft.windows.explorer") return true;
    std::wstring fn = Lower(FileName(origPath));
    if (fn == L"file explorer.lnk" || fn == L"explorador de arquivos.lnk") return true;
    return false;
}

inline std::wstring BarLinkPath(void* g, int mon, bool create) {
    if (mon < 1 || mon > kMaxMon) return L"";
    std::wstring orig = GroupLinkPath(g);
    std::wstring dir = BarLinkDir(mon);
    if (orig.empty() || dir.empty() || Lower(orig).find(Lower(g_linkRoot)) == 0) return L"";
    std::wstring copy = dir + L"\\" + FileName(orig);
    if (create && GetFileAttributesW(copy.c_str()) == INVALID_FILE_ATTRIBUTES) {
        SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
        CopyFileW(orig.c_str(), copy.c_str(), TRUE);
    }
    return (GetFileAttributesW(copy.c_str()) != INVALID_FILE_ATTRIBUTES) ? copy : L"";
}

inline bool FilesEqual(const std::wstring& a, const std::wstring& b) {
    WIN32_FILE_ATTRIBUTE_DATA fa{}, fb{};
    if (!GetFileAttributesExW(a.c_str(), GetFileExInfoStandard, &fa) ||
        !GetFileAttributesExW(b.c_str(), GetFileExInfoStandard, &fb) ||
        fa.nFileSizeHigh || fb.nFileSizeHigh || fa.nFileSizeLow != fb.nFileSizeLow ||
        fa.nFileSizeLow > 1024 * 1024) {
        return false;
    }
    auto read = [](const std::wstring& p, std::string& out) {
        HANDLE h = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) return false;
        char buf[4096];
        DWORD r = 0;
        while (ReadFile(h, buf, sizeof(buf), &r, nullptr) && r) out.append(buf, r);
        CloseHandle(h);
        return true;
    };
    std::string x, y;
    return read(a, x) && read(b, y) && x == y;
}

inline void RefreshLinkCopies(const std::wstring& orig) {
    if (g_linkRoot.empty() || orig.empty()) return;
    std::wstring name = FileName(orig);
    std::wstring baseDir = g_linkRoot + L"\\Original", base = baseDir + L"\\" + name;
    if (GetFileAttributesW(base.c_str()) == INVALID_FILE_ATTRIBUTES) {
        SHCreateDirectoryExW(nullptr, baseDir.c_str(), nullptr);
        CopyFileW(orig.c_str(), base.c_str(), TRUE);
        return;
    }
    if (FilesEqual(orig, base)) return;
    for (int mon = 1; mon <= kMaxMon; mon++) {
        std::wstring copy = BarLinkDir(mon) + L"\\" + name;
        if (GetFileAttributesW(copy.c_str()) != INVALID_FILE_ATTRIBUTES && FilesEqual(copy, base)) {
            CopyFileW(orig.c_str(), copy.c_str(), FALSE);
        }
    }
    CopyFileW(orig.c_str(), base.c_str(), FALSE);
    Wh_Log(L"-> Shortcut changed, unchanged per-taskbar copies updated: %ls", name.c_str());
}

// ============================================================================
// Launch Tracking (Delegated to Module 6 edm::isolation) & MoveToMonitor (Fix 4)
// ============================================================================

using HandleClick_t = void (*)(void*, void*, int, int, int, int);
inline HandleClick_t HandleClick_orig = nullptr;
inline int g_clickAction = -1;
inline DWORD g_clickTick = 0;

inline void HandleClick_hook(void* self, void* btnGroup, int index, int action, int a4, int a5) {
    if (g_s.enableIndependentTaskbar) {
        g_clickAction = action;
        g_clickTick = GetTickCount();
    }
    HandleClick_orig(self, btnGroup, index, action, a4, a5);
}

inline std::mutex g_localLaunchMx;
inline edm::LaunchQueueModel g_localLaunchQueue;

inline std::wstring CleanBaseAppId(void* g) {
    if (!g || !pGroupGetAppID) return L"";
    PCWSTR id = pGroupGetAppID(g);
    if (!id || !*id) return L"";
    return Lower(std::wstring(id, BaseAppIdLen(id)));
}

inline std::wstring WindowExeName(HWND h) {
    if (!h) return L"";
    DWORD pid = 0;
    if (IsFrameWindow(h)) {
        if (HWND core = FindWindowExW(h, nullptr, L"Windows.UI.Core.CoreWindow", nullptr)) {
            GetWindowThreadProcessId(core, &pid);
        }
    }
    if (!pid) GetWindowThreadProcessId(h, &pid);
    if (!pid) return L"";
    return FileName(ProcPath(pid));
}

inline std::wstring ExtractGroupAppKey(void* g, const std::wstring& linkOverride = L"") {
    std::wstring key = CleanBaseAppId(g);
    if (!key.empty()) return key;
    if (g && pGroupGetShortcutIDList) {
        if (PCIDLIST_ABSOLUTE pidl = pGroupGetShortcutIDList(g)) {
            key = Lower(PidlAppId(pidl));
            if (!key.empty()) return key;
        }
    }
    std::wstring lnk = !linkOverride.empty() ? linkOverride : GroupLinkPath(g);
    if (!lnk.empty()) {
        Target t;
        ResolveTarget(lnk, t);
        if (!t.name.empty()) return t.name;
        if (!t.exactPath.empty()) return FileName(t.exactPath);
    }
    return L"";
}

inline std::wstring ExtractWindowAppKey(HWND h, void* g) {
    std::wstring key = CleanBaseAppId(g);
    if (!key.empty()) return key;
    if (h) {
        key = Lower(WindowAppId(h));
        if (!key.empty()) return key;
        key = Lower(PackageAppId(h));
        if (!key.empty()) return key;
        key = WindowExeName(h);
        if (!key.empty()) return key;
    }
    return L"";
}

inline void NoteLaunch(void* g, HMONITOR mon, const std::wstring& linkOverride = L"") {
    if (!g_s.launchOnClickedMonitor || !g || !mon) return;
    std::wstring appKey = ExtractGroupAppKey(g, linkOverride);
    if (appKey.empty()) return;
    if (edm::isolation::g_registerPendingLaunchFn) {
        edm::isolation::RegisterPendingLaunch(appKey, mon, 12000);
    } else {
        std::lock_guard<std::mutex> l(g_localLaunchMx);
        g_localLaunchQueue.Push(appKey, reinterpret_cast<uintptr_t>(mon), GetTickCount64(), 12000, false);
    }
}

struct MoveJob {
    HWND h;
    HMONITOR to;
};

// Fix 4: Use edm::geom::ClampWindowRectToWorkArea for heterogeneous monitor resolutions/layouts
inline void MoveToMonitor(HWND h, HMONITOR to) {
    HMONITOR from = WinMonitor(h);
    MONITORINFO a{}, b{};
    a.cbSize = sizeof(a);
    b.cbSize = sizeof(b);
    if (!from || !to || from == to || !GetMonitorInfoW(from, &a) || !GetMonitorInfoW(to, &b)) return;

    UINT dpiFrom = 96, dpiTo = 96;
    const bool perMonitor =
        GetAwarenessFromDpiAwarenessContext(GetWindowDpiAwarenessContext(h)) ==
        DPI_AWARENESS_PER_MONITOR_AWARE;
    if (!perMonitor) {
        edm::shared::GetMonitorEffectiveDpi(from, &dpiFrom, nullptr);
        edm::shared::GetMonitorEffectiveDpi(to, &dpiTo, nullptr);
    }

    if (!IsZoomed(h) && !IsIconic(h)) {
        RECT r{};
        if (!GetWindowRect(h, &r)) return;
        RECT dst = edm::geom::ClampWindowRectToWorkArea(r, a.rcWork, b.rcWork, dpiFrom, dpiTo, !perMonitor);
        SetWindowPos(h, nullptr, dst.left, dst.top, dst.right - dst.left, dst.bottom - dst.top,
                     SWP_ASYNCWINDOWPOS | SWP_NOZORDER | SWP_NOACTIVATE);
        return;
    }

    WINDOWPLACEMENT wp{};
    wp.length = sizeof(wp);
    if (!GetWindowPlacement(h, &wp)) return;
    RECT r = wp.rcNormalPosition;
    MONITORINFO p{};
    p.cbSize = sizeof(p);
    if (!(GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) &&
        GetMonitorInfoW(MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY), &p)) {
        OffsetRect(&r, p.rcWork.left, p.rcWork.top);
    }
    RECT dst = edm::geom::ClampWindowRectToWorkArea(r, a.rcWork, b.rcWork, dpiFrom, dpiTo, !perMonitor);
    bool maximized = IsZoomed(h) || (IsIconic(h) && (wp.flags & WPF_RESTORETOMAXIMIZED));
    ShowWindowAsync(h, SW_SHOWNORMAL);
    SetWindowPos(h, nullptr, dst.left, dst.top, dst.right - dst.left, dst.bottom - dst.top,
                 SWP_ASYNCWINDOWPOS | SWP_NOZORDER | SWP_NOACTIVATE);
    if (maximized) ShowWindowAsync(h, SW_MAXIMIZE);
}

inline DWORD WINAPI MoveWindowThread(LPVOID p) {
    MoveJob job = *static_cast<MoveJob*>(p);
    delete static_cast<MoveJob*>(p);
    int moves = 0;
    for (int i = 0; i < 30 && !IsUnloading() && IsWindow(job.h); i++) {
        Sleep(100);
        if (PrimaryButtonDown()) break;
        if (!IsWindowVisible(job.h)) continue;
        if (IsHungAppWindow(job.h)) break;
        if (WinMonitor(job.h) != job.to) {
            MoveToMonitor(job.h, job.to);
            moves++;
        }
    }
    Wh_Log(L"-> Launched window %p: moved %d time(s), now on monitor %d",
           (void*)job.h, moves, MonNumber(WinMonitor(job.h)));
    return 0;
}

inline void CheckLaunched(HWND h, void* g) {
    if (!h || !g || IsUnloading()) return;
    std::wstring appKey = ExtractWindowAppKey(h, g);
    edm::isolation::OnTaskbarWindowCreated(h, appKey);

    HMONITOR targetMon = nullptr;
    if (edm::isolation::g_consumeLaunchMonitorForWindowFn) {
        targetMon = edm::isolation::ConsumeLaunchMonitorForWindow(h, appKey);
    } else {
        std::lock_guard<std::mutex> l(g_localLaunchMx);
        targetMon = reinterpret_cast<HMONITOR>(
            g_localLaunchQueue.ConsumeMatch(appKey, GetTickCount64(), true));
    }
    if (!targetMon) return;
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(targetMon, &mi)) return;
    if (WinMonitor(h) == targetMon) return;
    auto* job = new MoveJob{h, targetMon};
    if (StartWorker(MoveWindowThread, job)) {
        Wh_Log(L"-> Launched window %p: moving to monitor %d", (void*)h, MonNumber(targetMon));
    } else {
        delete job;
    }
}

using Launch_t = HRESULT (*)(void*, void*, const POINT*, int);
inline Launch_t Launch_orig = nullptr;
inline HRESULT Launch_hook(void* self, void* g, const POINT* pt, int opt) {
    if (!g_s.enableIndependentTaskbar) return Launch_orig(self, g, pt, opt);
    bool wantNew = g_win10 ? (g_clickAction == 3 && GetTickCount() - g_clickTick < 2000) : (opt != 0);
    wantNew = wantNew || (GetAsyncKeyState(VK_SHIFT) & 0x8000) || (GetAsyncKeyState(VK_MBUTTON) & 0x8000);
    POINT p{};
    if (pt) p = *pt;
    if (!pt || (p.x == 0 && p.y == 0)) GetCursorPos(&p);
    HMONITOR clickMon = MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST);
    HMONITOR focusMon = g_s.focusThisMonitor.load() ? clickMon : nullptr;
    if (g && Pinned(g) && pGroupSetShortcut && !ShouldSkipPerMonitorLinkCopy(g, GroupLinkPath(g))) {
        int mon = MonNumber(clickMon);
        std::wstring orig = GroupLinkPath(g);
        RefreshLinkCopies(orig);
        bool anyOwn = false;
        for (int m = 1; m <= kMaxMon && !orig.empty(); m++) {
            std::wstring c = BarLinkPath(g, m, false);
            if (!c.empty() && !FilesEqual(c, orig)) anyOwn = true;
        }
        if (anyOwn) focusMon = clickMon;
        std::wstring copy = BarLinkPath(g, mon, false);
        if (!copy.empty() && !orig.empty() && !FilesEqual(copy, orig)) {
            Target tc;
            ResolveTarget(copy, tc);
            if (g_s.foregroundFix && !wantNew && !tc.hasArgs && TryActivateExisting(g, focusMon)) {
                return S_OK;
            }
            NoteLaunch(g, clickMon, copy);
            ShellExecuteW(nullptr, L"open", copy.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            Wh_Log(L"-> Launched own shortcut of monitor %d: %ls", mon, copy.c_str());
            return S_OK;
        }
    }
    if (g_s.foregroundFix && g && !wantNew) {
        if (TryActivateExisting(g, focusMon)) return S_OK;
    }
    NoteLaunch(g, clickMon);
    return Launch_orig(self, g, pt, opt);
}

// ============================================================================
// Jump List Pin/Unpin Per Monitor
// ============================================================================

inline const wchar_t* AppOf(void* g) {
    PCWSTR id = (g && pGroupGetAppID) ? pGroupGetAppID(g) : nullptr;
    return id ? id : L"?";
}

inline std::wstring KeyOf(void* g) {
    return Lower(AppOf(g));
}

inline std::wstring BaseKeyOf(void* g) {
    PCWSTR id = AppOf(g);
    return Lower(std::wstring(id, BaseAppIdLen(id)));
}

inline void* FindPinnedGroup(const std::wstring& base, void* except) {
    if (!pGroupGetAppID || !pGroupGetFlags) return nullptr;
    std::set<void*> bars;
    {
        std::lock_guard<std::mutex> l(g_mx);
        bars = g_bars;
    }
    std::set<void*> groups;
    for (void* tl : bars) GroupsOfBar(tl, groups);
    void* found = nullptr;
    for (void* o : groups) {
        if (!found && o != except && Pinned(o) && BaseKeyOf(o) == base) found = o;
        else static_cast<IUnknown*>(o)->Release();
    }
    return found;
}

inline void* PinGroupFor(void* g) {
    if (!g || Pinned(g)) return nullptr;
    return FindPinnedGroup(BaseKeyOf(g), g);
}

inline void* BarOf(void* self) {
    std::lock_guard<std::mutex> l(g_mx);
    if (g_bars.count(self)) return self;
    if (g_bars.count(static_cast<char*>(self) + 0x28)) return static_cast<char*>(self) + 0x28;
    return nullptr;
}

inline int PrimaryNumber() {
    POINT pt{0, 0};
    return MonNumber(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY));
}

inline unsigned MaskOf(void* g) {
    unsigned m = AssignedMonitor(g);
    if (m) return m;
    if (g_s.pinsOnAll) {
        std::vector<std::pair<LONG, HMONITOR>> v;
        EnumDisplayMonitors(nullptr, nullptr, MonEnum, reinterpret_cast<LPARAM>(&v));
        unsigned all = 0;
        for (auto& [x, hm] : v) {
            int n = MonNumber(hm);
            if (n >= 1) all |= 1u << (n - 1);
        }
        return all;
    }
    int p = PrimaryNumber();
    return (p >= 1) ? (1u << (p - 1)) : 0;
}

inline std::wstring g_lastEvt;
inline DWORD g_lastEvtTick = 0;

inline bool RecentPinEvent() {
    return g_lastEvtTick && GetTickCount() - g_lastEvtTick < 3000;
}

inline bool TakePinEvent(void* g, bool pin, std::wstring& key) {
    if (g_selfFlag || !g || !pGroupGetAppID) return false;
    DWORD now = GetTickCount();
    LASTINPUTINFO li{};
    li.cbSize = sizeof(li);
    if (now - g_initTick < 10000 || !GetLastInputInfo(&li) || now - li.dwTime > 8000) return false;
    key = BaseKeyOf(g);
    std::wstring tag = (pin ? L"+" : L"-") + key;
    if (tag == g_lastEvt && now - g_lastEvtTick < 3000) return false;
    g_lastEvt = tag;
    g_lastEvtTick = now;
    return true;
}

inline HMONITOR g_jumpMon = nullptr;
inline std::wstring g_jumpWinKey;
inline std::mutex g_jumpWinIdMx;
inline std::wstring g_jumpWinId;
inline DWORD g_jumpWinIdTick = 0;

inline int ActionMonitor() {
    if (g_jumpMon && GetTickCount() - g_jumpTick < 20000) return MonNumber(g_jumpMon);
    POINT pt{};
    GetCursorPos(&pt);
    return MonNumber(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST));
}

inline void SetFakeGroup(void* g) {
    if (g) static_cast<IUnknown*>(g)->AddRef();
    if (g_fakeGroup) static_cast<IUnknown*>(g_fakeGroup)->Release();
    g_fakeGroup = g;
}

inline DWORD g_newPinTick = 0;
inline bool IsNewPin(void* g) {
    return !g_newPinKey.empty() && GetTickCount() - g_newPinTick < 3000 &&
           Pinned(g) && BaseKeyOf(g) == g_newPinKey;
}

using GroupEvt_t = void (*)(void*, void*);
inline GroupEvt_t PinnedEvt_orig = nullptr;
using UnpinnedEvt_t = void (*)(void*, void*, int);
inline UnpinnedEvt_t UnpinnedEvt_orig = nullptr;

using InsertPinned_t = HRESULT (*)(void*, void*, void*, void*, int);
inline InsertPinned_t InsertPinned_orig = nullptr;
inline HRESULT InsertPinned_hook(void* self, void* tl, void* data, void* g, int index) {
    if (!g_s.enableIndependentTaskbar) return InsertPinned_orig(self, tl, data, g, index);
    if (tl && g && Readable(tl, 8) && *reinterpret_cast<void**>(tl) == pTlVftUI &&
        Readable(g, 8) && *reinterpret_cast<void**>(g) == pGroupVft) {
        PlacePin(tl, KeyOf(g), index);
    }
    HRESULT hr = InsertPinned_orig(self, tl, data, g, index);
    if (SUCCEEDED(hr) && g_msgWnd && !g_s.pinsEverywhere) SetTimer(g_msgWnd, kOrderTimerId, 250, nullptr);
    return hr;
}

inline void PinnedEvt_hook(void* self, void* g) {
    if (!g_s.enableIndependentTaskbar) {
        PinnedEvt_orig(self, g);
        return;
    }
    std::wstring key;
    if (!TakePinEvent(g, true, key)) {
        PinnedEvt_orig(self, g);
        return;
    }
    int mon = ActionMonitor();
    if (mon >= 1 && mon <= kMaxMon) {
        SetRule(key, 1u << (mon - 1));
        Wh_Log(L"-> Pinned on monitor %d: %ls", mon, key.c_str());
    }
    g_newPinKey = key;
    g_newPinTick = GetTickCount();
    PinnedEvt_orig(self, g);
    QueueApply(g);
}

inline void UnpinnedEvt_hook(void* self, void* g, int flags) {
    UnpinnedEvt_orig(self, g, flags);
    if (!g_s.enableIndependentTaskbar) return;
    std::wstring key;
    if (TakePinEvent(g, false, key)) {
        SetRule(key, 0);
        Wh_Log(L"-> Unpinned: %ls", key.c_str());
    }
}

inline void SetJumpGroup(void* g) {
    if (g) static_cast<IUnknown*>(g)->AddRef();
    if (g_jumpGroup) static_cast<IUnknown*>(g_jumpGroup)->Release();
    g_jumpGroup = g;
}

inline bool SamePinTarget(const std::wstring& path, void* g) {
    std::wstring link = GroupLinkPath(g);
    if (link.empty() || !_wcsicmp(path.c_str(), link.c_str())) return true;
    Target a, b;
    ResolveTarget(path, a);
    ResolveTarget(link, b);
    if (a.exactPath.empty() || b.exactPath.empty()) return true;
    return a.exactPath == b.exactPath;
}

inline bool HandleExtraPin(const wchar_t* app, const wchar_t* path) {
    void* g = g_fakeGroup;
    if (!g || GetTickCount() - g_jumpTick > 20000 || !Pinned(g)) return false;
    bool other = (app && *app)
                     ? (Lower(std::wstring(app, BaseAppIdLen(app))) != BaseKeyOf(g))
                     : (path && *path && !SamePinTarget(path, g));
    if (other) {
        SetFakeGroup(nullptr);
        return false;
    }
    int mon = MonNumber(g_jumpMon);
    if (mon < 1 || mon > kMaxMon) return false;
    unsigned m = MaskOf(g) | (1u << (mon - 1));
    SetRule(BaseKeyOf(g), m);
    Wh_Log(L"-> Additionally pinned on monitor %d (mask 0x%X, order kept): %ls", mon, m, AppOf(g));
    g_swallowAddKey = BaseKeyOf(g);
    g_swallowAddTick = GetTickCount();
    if (g_win10) {
        g_swallowRemoveKey = KeyOf(g);
        g_swallowRemoveTick = GetTickCount();
    }
    QueueApply(g);
    SetFakeGroup(nullptr);
    return true;
}

inline LRESULT HandleUnpinOne(const wchar_t* app) {
    if (g_s.pinsEverywhere) return 0;
    if (app && *app && !g_swallowRemoveKey.empty() && GetTickCount() - g_swallowRemoveTick < 5000 &&
        Lower(app) == g_swallowRemoveKey) {
        g_swallowRemoveKey.clear();
        return 1;
    }
    if (HandleExtraPin(app, nullptr)) return 1;
    void* g = g_jumpGroup;
    Wh_Log(L"-> Unpin request app=%ls jump=%.40ls age=%lu ms pinned=%d mask=0x%X mon=%d",
           app ? app : L"?", g ? AppOf(g) : L"-", GetTickCount() - g_jumpTick,
           g ? (Pinned(g) ? 1 : 0) : 0, g ? MaskOf(g) : 0, MonNumber(g_jumpMon));
    if (!g || GetTickCount() - g_jumpTick > 20000 || !Pinned(g)) return 0;
    int mon = MonNumber(g_jumpMon);
    unsigned mask = MaskOf(g);
    if (mon < 1 || mon > kMaxMon || !InMask(mask, mon)) return 0;
    unsigned rest = mask & ~(1u << (mon - 1));
    if (!rest) return 0;
    SetRule(BaseKeyOf(g), rest);
    Wh_Log(L"-> Unpinned only from monitor %d, stays on mask 0x%X: %ls", mon, rest, AppOf(g));
    QueueApply(g);
    return 1;
}

inline bool SetGroupShortcut(void* g, PIDLIST_ABSOLUTE pidl) {
    bool ok = SUCCEEDED(pGroupSetShortcut(g, pidl));
    if (!ok || pGroupGetShortcutIDList(g) != pidl) ILFree(pidl);
    return ok;
}

using ShowJump_t = HRESULT (*)(void*, void*, void*, bool);
inline ShowJump_t ShowJump_orig = nullptr;
inline HRESULT ShowJump_hook(void* self, void* wg, void* item, bool b) {
    if (!g_s.enableIndependentTaskbar) return ShowJump_orig(self, wg, item, b);
    void* tl = BarOf(self);
    void* pg = tl ? PinGroupFor(wg) : nullptr;
    void* g = pg ? pg : wg;
    bool fake = false;
    if (tl && g && Pinned(g) && !ShouldShow(tl, g, nullptr) && pGroupUpdateFlags) {
        g_selfFlag = true;
        pGroupUpdateFlags(g, 0x1, 0);
        fake = !Pinned(g);
    }
    bool swapped = false;
    PIDLIST_ABSOLUTE saved = nullptr;
    if (tl && g && Pinned(g) && pGroupSetShortcut && pGroupGetShortcutIDList &&
        !ShouldSkipPerMonitorLinkCopy(g, GroupLinkPath(g))) {
        RefreshLinkCopies(GroupLinkPath(g));
        std::wstring copy = BarLinkPath(g, MonNumber(GetMonitor_orig(tl)), true);
        PCIDLIST_ABSOLUTE cur = pGroupGetShortcutIDList(g);
        PIDLIST_ABSOLUTE sw = copy.empty() ? nullptr : ILCreateFromPathW(copy.c_str());
        if (cur && sw) {
            saved = ILCloneFull(cur);
            swapped = saved && SetGroupShortcut(g, sw);
        } else if (sw) {
            ILFree(sw);
        }
    }
    HRESULT hr = ShowJump_orig(self, wg, item, b);
    if (swapped) SetGroupShortcut(g, saved);
    else if (saved) ILFree(saved);
    if (fake) pGroupUpdateFlags(g, 0x1, 0x1);
    g_selfFlag = false;
    if (tl) {
        g_jumpMon = GetMonitor_orig(tl);
        g_jumpTick = GetTickCount();
        SetFakeGroup(fake ? g : nullptr);
        SetJumpGroup(g);
        g_jumpWinKey = (!pg && !Pinned(wg)) ? BaseKeyOf(wg) : L"";
        std::lock_guard<std::mutex> l(g_jumpWinIdMx);
        g_jumpWinId = (!pg && !Pinned(wg)) ? AppOf(wg) : L"";
        g_jumpWinIdTick = g_jumpTick;
    }
    Wh_Log(L"-> Jump list on monitor %d%ls%ls: %.40ls",
           tl ? MonNumber(GetMonitor_orig(tl)) : 0,
           fake ? L" (as not pinned)" : L"",
           pg ? L" (pin of a window group)" : L"",
           AppOf(g));
    if (pg) static_cast<IUnknown*>(pg)->Release();
    return hr;
}

using EnumPinned_t = HRESULT (*)(void*, bool, bool, bool);
inline EnumPinned_t EnumPinned_orig = nullptr;
inline HRESULT EnumPinned_hook(void* self, bool a, bool b, bool c) {
    if (!g_s.enableIndependentTaskbar) return EnumPinned_orig(self, a, b, c);
    LASTINPUTINFO li{};
    li.cbSize = sizeof(li);
    DWORD now = GetTickCount();
    std::wstring winKey;
    bool ruleSet = false;
    if (!g_jumpWinKey.empty() && now - g_jumpTick < 20000 && GetLastInputInfo(&li) &&
        now - li.dwTime < 8000) {
        winKey = g_jumpWinKey;
        g_jumpWinKey.clear();
        int mon = MonNumber(g_jumpMon);
        if (mon >= 1 && mon <= kMaxMon && !LoadPinRules().count(winKey)) {
            SetRule(winKey, 1u << (mon - 1));
            ruleSet = true;
        }
        g_newPinKey = winKey;
        g_newPinTick = now;
    }
    HRESULT hr = EnumPinned_orig(self, a, b, c);
    if (!winKey.empty()) {
        if (void* pg = FindPinnedGroup(winKey, nullptr)) {
            Wh_Log(L"-> Pinned from a window group on monitor %d: %ls",
                   MonNumber(g_jumpMon), winKey.c_str());
            QueueApply(pg);
            static_cast<IUnknown*>(pg)->Release();
        } else if (ruleSet) {
            SetRule(winKey, 0);
        }
    }
    void* g = g_fakeGroup;
    if (g && now - g_jumpTick < 20000 && GetLastInputInfo(&li) &&
        now - li.dwTime < 8000 && Pinned(g)) {
        int mon = MonNumber(g_jumpMon);
        if (mon >= 1 && mon <= kMaxMon) {
            unsigned m = MaskOf(g) | (1u << (mon - 1));
            SetRule(BaseKeyOf(g), m);
            Wh_Log(L"-> Additionally pinned on monitor %d (mask 0x%X): %ls", mon, m, AppOf(g));
            QueueApply(g);
        }
        SetFakeGroup(nullptr);
    }
    return hr;
}

// ============================================================================
// Settings Loading (From edm::GetSettingsCopy)
// ============================================================================

inline void LoadRules() {
    std::vector<PinRule> rules;
    for (auto& kv : LoadPinRules()) rules.push_back({kv.first, kv.second});
    std::lock_guard<std::mutex> l(g_rulesMx);
    g_s.rules = std::move(rules);
}

inline void LoadSettings() {
    edm::Settings s = edm::GetSettingsCopy();
    g_s.enableIndependentTaskbar = s.enableIndependentTaskbar;
    g_s.foregroundFix = s.foregroundFix;
    g_s.slideAnimation = s.slideAnimation;
    g_s.showAppsOnAllTaskbars = s.showAppsOnAllTaskbars;
    g_s.pinsOnAll = s.pinsOnAll;
    g_s.pinsEverywhere = s.pinsEverywhere;
    g_s.windowMode = s.windowMode;
    g_s.focusThisMonitor = s.focusThisMonitor;
    g_s.launchOnClickedMonitor = s.launchOnClickedMonitor;
    {
        std::lock_guard<std::mutex> l(g_exemptMx);
        g_exemptCache.clear();
    }
    {
        std::lock_guard<std::mutex> l(g_rulesMx);
        g_s.alwaysAll = std::move(s.alwaysAll);
    }
    LoadRules();
}

// ============================================================================
// MMTaskbarMode=0 Spoofing via RegGetValueW_hook
// ============================================================================

inline constexpr wchar_t kAdvKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";

using RegGetValueW_t = decltype(&RegGetValueW);
inline RegGetValueW_t RegGetValueW_orig = nullptr;

inline bool IsTaskbarDllAddress(void* p) {
    return g_tbLo && static_cast<char*>(p) >= g_tbLo && static_cast<char*>(p) < g_tbHi;
}

inline std::atomic<int> g_reportedAppsMode{-1};

inline LSTATUS WINAPI RegGetValueW_hook(HKEY hkey, LPCWSTR subKey, LPCWSTR value, DWORD flags,
                                        LPDWORD type, PVOID data, LPDWORD size) {
    void* ret = __builtin_return_address(0);
    LSTATUS r = RegGetValueW_orig(hkey, subKey, value, flags, type, data, size);
    if (r == ERROR_SUCCESS && data && size && *size == sizeof(DWORD) && value &&
        _wcsicmp(value, L"MMTaskbarMode") == 0 && (!type || *type == REG_DWORD) &&
        IsTaskbarDllAddress(ret)) {
        int forced = g_reportedAppsMode.load();
        if (forced >= 0) {
            *static_cast<DWORD*>(data) = static_cast<DWORD>(forced);
        } else if (g_s.enableIndependentTaskbar && g_s.showAppsOnAllTaskbars) {
            *static_cast<DWORD*>(data) = 0;
        }
    }
    return r;
}

inline DWORD ReadAdvancedDword(const wchar_t* name, DWORD def) {
    DWORD v = def, cb = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, kAdvKey, name, RRF_RT_REG_DWORD, nullptr, &v, &cb) != ERROR_SUCCESS) {
        return def;
    }
    return v;
}

inline BOOL CALLBACK NotifyExplorerWnd(HWND h, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;
    DWORD_PTR r = 0;
    SendMessageTimeoutW(h, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"TraySettings"),
                        SMTO_BLOCK | SMTO_ABORTIFHUNG, 2000, &r);
    return TRUE;
}

inline void NotifyTaskbar() {
    EnumWindows(NotifyExplorerWnd, 0);
}

inline void ApplyAppsMode() {
    NotifyTaskbar();
    if (!ReadAdvancedDword(L"MMTaskbarEnabled", g_win10 ? 1 : 0)) {
        Wh_Log(L"-> Note: \"Show my taskbar on all displays\" is off, there's only one taskbar");
    }
}

inline void InitAppsModeHook() {
    if (RegGetValueW_orig) return;
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    void* target = kernelBase ? reinterpret_cast<void*>(GetProcAddress(kernelBase, "RegGetValueW")) : nullptr;
    if (!target || !WindhawkUtils::SetFunctionHook(reinterpret_cast<RegGetValueW_t>(target),
                                                    RegGetValueW_hook, &RegGetValueW_orig)) {
        Wh_Log(L"-> RegGetValueW hook FAILED - set \"Show my taskbar apps on\" to \"All taskbars\" manually");
    }
}

// ============================================================================
// Pin List Hooks (twinui.pcshell.dll / shell32.dll)
// ============================================================================

using PinModify_t = HRESULT (*)(void*, PCIDLIST_ABSOLUTE, PCIDLIST_ABSOLUTE, int, int);
inline PinModify_t PinModify_orig = nullptr;

inline bool AskExtraPin(PCIDLIST_ABSOLUTE pidl) {
    HWND w = FindWindowExW(HWND_MESSAGE, nullptr, kMsgClass, nullptr);
    if (!w) return false;
    wchar_t path[MAX_PATH]{};
    std::wstring data;
    if (pidl) {
        SHGetPathFromIDListW(pidl, path);
        data = path;
        std::wstring id = PidlAppId(pidl);
        if (!id.empty()) data += L'|' + id;
    }
    DWORD_PTR r = 0;
    COPYDATASTRUCT cd{kCopyExtraPin, static_cast<DWORD>((data.size() + 1) * sizeof(wchar_t)),
                      const_cast<wchar_t*>(data.c_str())};
    return SendMessageTimeoutW(w, WM_COPYDATA, 0, reinterpret_cast<LPARAM>(&cd),
                               SMTO_ABORTIFHUNG, 1500, &r) && r == 1;
}

inline HRESULT PinModify_hook(void* self, PCIDLIST_ABSOLUTE from, PCIDLIST_ABSOLUTE to, int caller, int flags) {
    if (!g_s.enableIndependentTaskbar) return PinModify_orig(self, from, to, caller, flags);
    if (from && !to && !(g_win10 && flags)) {
        PWSTR app = nullptr;
        if (pGetAppIDForPinned) pGetAppIDForPinned(self, from, &app);
        HWND w = FindWindowExW(HWND_MESSAGE, nullptr, kMsgClass, nullptr);
        DWORD_PTR r = 0;
        bool onlyHere = false;
        if (w) {
            const wchar_t* s = app ? app : L"";
            COPYDATASTRUCT cd{kCopyUnpinOne, static_cast<DWORD>((wcslen(s) + 1) * sizeof(wchar_t)),
                              const_cast<wchar_t*>(s)};
            onlyHere = SendMessageTimeoutW(w, WM_COPYDATA, 0, reinterpret_cast<LPARAM>(&cd),
                                           SMTO_ABORTIFHUNG, 1500, &r) && r == 1;
        }
        Wh_Log(L"-> Pin list: unpin %ls (caller %d): %ls", app ? app : L"?", caller,
               !w ? L"taskbar not reachable" : (onlyHere ? L"one taskbar only" : L"everywhere"));
        if (app) CoTaskMemFree(app);
        if (onlyHere) return S_OK;
    }
    if (!from && to) {
        if (g_win10 && AskExtraPin(to)) {
            Wh_Log(L"-> Pin list: append (caller %d) - additional taskbar only", caller);
            return S_OK;
        }
        PWSTR app = nullptr;
        if (pGetAppIDForPinned) pGetAppIDForPinned(self, to, &app);
        std::wstring id = app ? app : L"";
        if (app) CoTaskMemFree(app);
        std::wstring base = id.substr(0, BaseAppIdLen(id.c_str()));
        HWND w = FindWindowExW(HWND_MESSAGE, nullptr, kMsgClass, nullptr);
        DWORD_PTR r = 0;
        bool swallow = false;
        if (w && !base.empty()) {
            COPYDATASTRUCT cd{kCopySwallowAdd, static_cast<DWORD>((base.size() + 1) * sizeof(wchar_t)),
                              const_cast<wchar_t*>(base.c_str())};
            swallow = SendMessageTimeoutW(w, WM_COPYDATA, 0, reinterpret_cast<LPARAM>(&cd),
                                          SMTO_ABORTIFHUNG, 1500, &r) && r == 1;
        }
        Wh_Log(L"-> Pin list: append %ls (caller %d)%ls", id.empty() ? L"?" : id.c_str(),
               caller, swallow ? L" - intercepted" : L"");
        if (swallow) return S_OK;
        if (PIDLIST_ABSOLUTE lnk = StartMenuPidlForWindow(to, id)) {
            HRESULT hr = PinModify_orig(self, from, lnk, caller, flags);
            ILFree(lnk);
            if (SUCCEEDED(hr)) return hr;
        }
    }
    return PinModify_orig(self, from, to, caller, flags);
}

using PinTrusted_t = HRESULT (*)(void*, PCIDLIST_ABSOLUTE, int);
inline PinTrusted_t PinTrusted_orig = nullptr;
inline HRESULT PinTrusted_hook(void* self, PCIDLIST_ABSOLUTE pidl, int caller) {
    if (!g_s.enableIndependentTaskbar) return PinTrusted_orig(self, pidl, caller);
    bool extra = AskExtraPin(pidl);
    Wh_Log(L"-> PinManager: pin (caller %d)%ls", caller, extra ? L" - additional taskbar only" : L"");
    if (extra) return S_OK;
    std::wstring id = PidlAppId(pidl);
    if (BaseAppIdLen(id.c_str()) == id.size()) {
        std::lock_guard<std::mutex> l(g_jumpWinIdMx);
        std::wstring jump = std::exchange(g_jumpWinId, std::wstring());
        if (!jump.empty() && GetTickCount() - g_jumpWinIdTick < 20000) id = std::move(jump);
    }
    if (PIDLIST_ABSOLUTE lnk = StartMenuPidlForWindow(pidl, id)) {
        HRESULT hr = PinTrusted_orig(self, lnk, caller);
        ILFree(lnk);
        if (SUCCEEDED(hr)) return hr;
    }
    return PinTrusted_orig(self, pidl, caller);
}

// ============================================================================
// Windows 11 Animation, Label & Drag Hooks (Taskbar.View.dll / ExplorerExtensions.dll)
// ============================================================================

inline HMODULE TaskbarViewModule() {
    HMODULE m = GetModuleHandleW(L"Taskbar.View.dll");
    return m ? m : GetModuleHandleW(L"ExplorerExtensions.dll");
}

struct Float3 {
    float x, y, z;
};

using Entrance_t = void (*)(void*, int, double, Float3, long long, bool);
inline Entrance_t Entrance_orig = nullptr;
inline void Entrance_hook(void* self, int kind, double d, Float3 off, long long dur, bool b) {
    if (g_s.enableIndependentTaskbar) {
        if (g_s.slideAnimation && g_moveDir && GetTickCount() - g_moveTick < 400) {
            kind = 1;
            off.x = -48.0f * static_cast<float>(g_moveDir);
            off.y = 0.0f;
            d = 0.0;
            g_moveDir = 0;
            Wh_Log(L"-> Slide in sideways (x=%.0f)", off.x);
        } else if (g_s.slideAnimation && g_swapTick && GetTickCount() - g_swapTick < 350) {
            d = 0.0;
            g_swapTick = 0;
            Wh_Log(L"-> Pin/window swap without entrance animation");
        }
    }
    Entrance_orig(self, kind, d, off, dur, b);
}

using ExitAnim_t = void (*)(void*);
inline ExitAnim_t ExitAnim_orig = nullptr;
inline void ExitAnim_hook(void* self) {
    if (g_s.enableIndependentTaskbar && g_s.slideAnimation && g_swapHideTick &&
        GetTickCount() - g_swapHideTick < 400) {
        g_swapHideTick = 0;
        Wh_Log(L"-> Window/pin swap: without exit animation");
        return;
    }
    ExitAnim_orig(self);
}

inline uintptr_t g_tvLo = 0;
inline uintptr_t g_tvHi = 0;

inline IUnknown* ButtonUnknown(void* btn) {
    if (!g_tvLo) {
        HMODULE tv = TaskbarViewModule();
        MODULEINFO mi{};
        if (!tv || !GetModuleInformation(GetCurrentProcess(), tv, &mi, sizeof(mi))) return nullptr;
        g_tvLo = reinterpret_cast<uintptr_t>(mi.lpBaseOfDll);
        g_tvHi = g_tvLo + mi.SizeOfImage;
    }
    void** p = static_cast<void**>(btn) + 3;
    uintptr_t vt = reinterpret_cast<uintptr_t>(*p);
    if (vt < g_tvLo || vt >= g_tvHi) return nullptr;
    return reinterpret_cast<IUnknown*>(p);
}

inline void RemeasureButton(void* btn) {
    try {
        winrt::Windows::UI::Xaml::UIElement el{nullptr};
        IUnknown* u = ButtonUnknown(btn);
        if (u && SUCCEEDED(u->QueryInterface(
                winrt::guid_of<winrt::Windows::UI::Xaml::UIElement>(), winrt::put_abi(el))) && el) {
            el.InvalidateMeasure();
        }
    } catch (...) {
    }
}

using BtnHasLabel_t = void (*)(void*, bool);
inline BtnHasLabel_t BtnHasLabel_orig = nullptr;
inline void BtnHasLabel_hook(void* s, bool v) {
    BtnHasLabel_orig(s, v);
    if (g_s.enableIndependentTaskbar) RemeasureButton(s);
}

using BtnPrepared_t = void (*)(void*, bool);
inline BtnPrepared_t BtnPrepared_orig = nullptr;
inline void BtnPrepared_hook(void* s, bool v) {
    BtnPrepared_orig(s, v);
    if (g_s.enableIndependentTaskbar && v) RemeasureButton(s);
}

inline std::atomic<bool> g_taskbarViewHooked{false};
inline std::atomic<bool> g_pinListHooked{false};

inline bool InitAnimationHooks() {
    HMODULE tv = TaskbarViewModule();
    if (!tv || g_taskbarViewHooked.exchange(true)) return false;
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {{L"public: void __cdecl winrt::Taskbar::implementation::TaskListButton::PlayEntranceAnimation(enum winrt::Taskbar::implementation::TaskListButtonEntranceAnimationKind,double,struct winrt::Windows::Foundation::Numerics::float3,class std::chrono::duration<__int64,struct std::ratio<1,10000000> >,bool)"},
         &Entrance_orig, Entrance_hook, true},
        {{L"public: void __cdecl winrt::Taskbar::implementation::TaskListButton::StartExitAnimation(void)"},
         &ExitAnim_orig, ExitAnim_hook, true},
        {{L"public: void __cdecl winrt::Taskbar::implementation::TaskListButton::HasLabel(bool)"},
         &BtnHasLabel_orig, BtnHasLabel_hook, true},
        {{L"public: void __cdecl winrt::Taskbar::implementation::TaskListButton::Prepared(bool)"},
         &BtnPrepared_orig, BtnPrepared_hook, true},
        {{L"private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnDragStartedGesture(struct winrt::Windows::Foundation::Point)"},
         &DragStarted11_orig, DragStarted11_hook, true},
        {{L"private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnDragCompletedGesture(void)"},
         &DragCompleted11_orig, DragCompleted11_hook, true},
        {{L"public: int __cdecl winrt::Taskbar::implementation::TaskListButton::GetPositionInSet(void)"},
         &pPositionInSet, nullptr, true},
    };
    WindhawkUtils::HookSymbols(tv, taskbarViewHooks, ARRAYSIZE(taskbarViewHooks));
    Wh_Log(L"-> Animation %ls, label fix %ls, pin drag %ls",
           (Entrance_orig && ExitAnim_orig) ? L"active" : L"partial",
           (BtnHasLabel_orig && BtnPrepared_orig) ? L"active" : L"partial",
           (DragStarted11_orig && DragCompleted11_orig && pPositionInSet) ? L"active" : L"MISSING");
    return true;
}

inline bool InitPinListHooks() {
    if (g_win10) {
        HMODULE sh = GetModuleHandleW(L"shell32.dll");
        if (!sh || g_pinListHooked.exchange(true)) return false;
        // shell32.dll
        WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
            {{L"public: virtual long __cdecl CPinnedList::GetAppIDForPinnedItem(struct _ITEMIDLIST_ABSOLUTE const *,unsigned short * *)"},
             &pGetAppIDForPinned, nullptr, true},
            {{L"protected: long __cdecl CPinnedList::InternalModify(struct _ITEMIDLIST_ABSOLUTE const *,struct _ITEMIDLIST_ABSOLUTE const *,enum PINNEDLISTMODIFYCALLER,enum PinnedListModifyFlags)"},
             &PinModify_orig, PinModify_hook, true},
        };
        WindhawkUtils::HookSymbols(sh, shell32DllHooks, ARRAYSIZE(shell32DllHooks));
        Wh_Log(L"-> Pin list (%ls, shell32) %ls",
               FileName(GetCommandLineW()).c_str(), PinModify_orig ? L"monitored" : L"NOT found");
        return PinModify_orig != nullptr;
    }
    HMODULE tw = GetModuleHandleW(L"twinui.pcshell.dll");
    if (!tw || g_pinListHooked.exchange(true)) return false;
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK twinuiPcshellDllHooks[] = {
        {{L"public: virtual long __cdecl CPinnedList::GetAppIDForPinnedItem(struct _ITEMIDLIST const __unaligned *,unsigned short * *)"},
         &pGetAppIDForPinned, nullptr, true},
        {{L"public: virtual long __cdecl CPinnedList::Modify(struct _ITEMIDLIST const __unaligned *,struct _ITEMIDLIST const __unaligned *,enum PINNEDLISTMODIFYCALLER)"},
         &PinModify_orig, PinModify_hook, true},
        {{L"public: virtual long __cdecl winrt::Windows::Internal::Shell::implementation::PinManager::PinItemFromTrustedCaller(struct _ITEMIDLIST const __unaligned *,enum PINNEDLISTMODIFYCALLER)"},
         &PinTrusted_orig, PinTrusted_hook, true},
    };
    WindhawkUtils::HookSymbols(tw, twinuiPcshellDllHooks, ARRAYSIZE(twinuiPcshellDllHooks));
    Wh_Log(L"-> Pin list (%ls) %ls, PinManager %ls",
           FileName(GetCommandLineW()).c_str(),
           PinModify_orig ? L"monitored" : L"NOT found",
           PinTrusted_orig ? L"yes" : L"no");
    return (PinModify_orig != nullptr) || (PinTrusted_orig != nullptr);
}

inline void HookLateModules(bool applyHooks) {
    bool changed = InitPinListHooks();
    if (g_isExplorer && !g_taskbarViewHooked && TaskbarViewModule()) {
        if (InitAnimationHooks()) changed = true;
    }
    if (changed) {
        if (applyHooks) {
            g_pendingApplyHooks.store(false, std::memory_order_release);
            Wh_ApplyHookOperations();
        } else {
            g_pendingApplyHooks.store(true, std::memory_order_release);
        }
    }
}

// ============================================================================
// Symbol Tables: Windows 11 (taskbar.dll) & Windows 10 (explorer.exe)
// ============================================================================

inline bool HookWin11(HMODULE tb) {
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        // required
        {{L"public: virtual unsigned short const * __cdecl CTaskGroup::GetAppID(void)"},
         &pGroupGetAppID},
        {{L"public: virtual unsigned long __cdecl CTaskGroup::GetFlags(void)const "},
         &pGroupGetFlags},
        {{L"public: virtual struct _ITEMIDLIST_ABSOLUTE const * __cdecl CTaskGroup::GetShortcutIDList(void)"},
         &pGroupGetShortcutIDList},
        {{L"public: virtual long __cdecl CTaskListWnd::TaskCreated(struct ITaskGroup *,struct ITaskItem *)"},
         &TaskCreated_orig, TaskCreated_hook},
        {{L"protected: long __cdecl CTaskListWnd::_TaskCreated(struct ITaskGroup *,struct ITaskItem *,int)"},
         &TaskCreatedInt_orig, TaskCreatedInt_hook},
        {{L"public: virtual long __cdecl CTaskListWnd::TaskInclusionChanged(struct ITaskGroup *,struct ITaskItem *)"},
         &TaskIncl_orig, TaskIncl_hook},
        {{L"public: virtual long __cdecl CTaskListWnd::TaskDestroyed(struct ITaskGroup *,struct ITaskItem *)"},
         &TaskDestroyed_orig, TaskDestroyed_hook},
        {{L"public: virtual struct HMONITOR__ * __cdecl CTaskListWnd::GetMonitor(void)"},
         &GetMonitor_orig, GetMonitor_hook},
        {{L"public: virtual bool __cdecl CTaskListWnd::IsTaskAllowed(struct ITaskItem *)"},
         &IsAllowed_orig, IsAllowed_hook},
        {{L"public: virtual long __cdecl CTaskBand::Launch(struct ITaskGroup *,struct tagPOINT const &,enum LaunchFromTaskbarOptions)"},
         &Launch_orig, Launch_hook},
        {{L"protected: void __cdecl CTaskBand::_HandleMonitorChanged(struct HWND__ *)"},
         &MonChanged_orig, MonChanged_hook},
        // optional
        {{L"public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void)"},
         &pItemGetWindow, nullptr, true},
        {{L"const CWindowTaskItem::`vftable'{for `ITaskItem'}",
          L"const CWindowTaskItem::`vftable'"},
         &pWindowItemVft, nullptr, true},
        {{L"public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetWindow(void)"},
         &pImmersiveItemGetWindow, nullptr, true},
        {{L"const CImmersiveTaskItem::`vftable'{for `ITaskItem'}"},
         &pImmersiveItemVft, nullptr, true},
        {{L"public: virtual long __cdecl CTaskGroup::UpdateFlags(unsigned long,unsigned long)"},
         &pGroupUpdateFlags, nullptr, true},
        {{L"public: virtual long __cdecl CTaskGroup::SetShortcutIDList(struct _ITEMIDLIST_ABSOLUTE const *)"},
         &pGroupSetShortcut, nullptr, true},
        {{L"public: virtual long __cdecl CTaskListWnd::ShowJumpView(struct ITaskGroup *,struct ITaskItem *,bool)"},
         &ShowJump_orig, ShowJump_hook, true},
        {{L"protected: long __cdecl CTaskBand::_EnumPinnedItems(bool,bool,bool)"},
         &EnumPinned_orig, EnumPinned_hook, true},
        {{L"protected: struct ITaskBtnGroup * __cdecl CTaskListWnd::_GetTBGroupFromGroup(struct ITaskGroup *,int *)"},
         &pGetTBGroup, nullptr, true},
        {{L"const CTaskGroup::`vftable'{for `ITaskGroup'}"},
         &pGroupVft, nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `ITaskListUI'}"},
         &pTlVftUI, nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `CImpWndProc'}"},
         &pTlVftWnd, nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `ITaskListSite'}"},
         &pTlVftOther[0], nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `IDropTarget'}"},
         &pTlVftOther[1], nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `IStateCapture'}"},
         &pTlVftOther[2], nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `IObjectWithSite'}"},
         &pTlVftOther[3], nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `CTaskUnknown'}"},
         &pTlVftOther[4], nullptr, true},
        {{L"public: virtual long __cdecl CTaskGroup::GetItemFromWindow(struct HWND__ *,struct ITaskItem * *)"},
         &pGroupItemFromWindow, nullptr, true},
        {{L"public: virtual int __cdecl CTaskBtnGroup::GetNumItems(void)"},
         &pBtnGetNumItems, nullptr, true},
        {{L"public: virtual struct ITaskItem * __cdecl CTaskBtnGroup::GetTaskItem(int)"},
         &pBtnGetTaskItem, nullptr, true},
        {{L"public: virtual int __cdecl CTaskListWnd::GetButtonGroupCount(void)"},
         &pGetButtonGroupCount, nullptr, true},
        {{L"public: virtual void __cdecl CTaskListWnd::SetRelativeTaskOrder(struct ITaskGroup *,int)"},
         &SetOrder_orig, SetOrder_hook, true},
        {{L"public: virtual int __cdecl CTaskGroup::GetVisualOrder(void)"},
         &GetVisualOrder_orig, GetVisualOrder_hook, true},
        {{L"public: virtual void __cdecl CTaskListWnd::UpdateVisualTaskOrder(struct ITaskGroup *,int)"},
         &UpdateVisual11_orig, UpdateVisual11_hook, true},
        {{L"protected: struct ITaskBtnGroup * __cdecl CTaskListWnd::_CreateTBGroup(struct ITaskGroup *,int)"},
         &CreateTBGroup_orig, CreateTBGroup_hook, true},
        {{L"protected: void __cdecl CTaskListWnd::_PersistVisualOrder(void)"},
         &PersistOrder_orig, PersistOrder_hook, true},
        {{L"public: virtual long __cdecl CTaskBand::InsertPinnedItem(struct ITaskListUI *,struct IDataObject *,struct ITaskGroup *,int)"},
         &InsertPinned_orig, InsertPinned_hook, true},
        {{L"public: virtual void __cdecl CTaskListWnd::HandleTaskGroupPinned(struct ITaskGroup *)"},
         &PinnedEvt_orig, PinnedEvt_hook, true},
        {{L"public: virtual void __cdecl CTaskListWnd::HandleTaskGroupUnpinned(struct ITaskGroup *)"},
         &UnpinnedEvt_orig, UnpinnedEvt_hook, true},
    };
    return WindhawkUtils::HookSymbols(tb, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

inline bool HookWin10(HMODULE tb) {
    // explorer.exe
    WindhawkUtils::SYMBOL_HOOK explorerExeHooks[] = {
        // required
        {{L"public: virtual unsigned short const * __cdecl CTaskGroup::GetAppID(void)"},
         &pGroupGetAppID},
        {{L"public: virtual unsigned long __cdecl CTaskGroup::GetFlags(void)const "},
         &pGroupGetFlags},
        {{L"public: virtual struct _ITEMIDLIST_ABSOLUTE const * __cdecl CTaskGroup::GetShortcutIDList(void)"},
         &pGroupGetShortcutIDList},
        {{L"public: virtual long __cdecl CTaskListWnd::TaskCreated(struct ITaskGroup *,struct ITaskItem *)"},
         &TaskCreated_orig, TaskCreated_hook},
        {{L"protected: long __cdecl CTaskListWnd::_TaskCreated(struct ITaskGroup *,struct ITaskItem *,int)"},
         &TaskCreatedInt_orig, TaskCreatedInt_hook},
        {{L"public: virtual long __cdecl CTaskListWnd::TaskInclusionChanged(struct ITaskGroup *,struct ITaskItem *)"},
         &TaskIncl_orig, TaskIncl_hook},
        {{L"public: virtual long __cdecl CTaskListWnd::TaskDestroyed(struct ITaskGroup *,struct ITaskItem *,enum TaskDestroyedFlags)"},
         &TaskDestroyed_orig, TaskDestroyed_hook},
        {{L"public: virtual struct HMONITOR__ * __cdecl CTaskListWnd::GetMonitor(void)"},
         &GetMonitor_orig, GetMonitor_hook},
        {{L"public: virtual long __cdecl CTaskBand::Launch(struct ITaskGroup *,struct tagPOINT const &,enum LaunchFromTaskbarOptions)"},
         &Launch_orig, Launch_hook},
        {{L"protected: void __cdecl CTaskListWnd::_HandleClick(struct ITaskBtnGroup *,int,enum CTaskListWnd::eCLICKACTION,int,int)"},
         &HandleClick_orig, HandleClick_hook, true},
        {{L"protected: void __cdecl CTaskBand::_HandleMonitorChanged(struct ITaskGroup *,struct ITaskItem *)"},
         &MonChanged10_orig, MonChanged10_hook},
        // optional
        {{L"public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void)"},
         &pItemGetWindow, nullptr, true},
        {{L"const CWindowTaskItem::`vftable'{for `ITaskItem'}"},
         &pWindowItemVft, nullptr, true},
        {{L"public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetWindow(void)"},
         &pImmersiveItemGetWindow, nullptr, true},
        {{L"const CImmersiveTaskItem::`vftable'{for `ITaskItem'}"},
         &pImmersiveItemVft, nullptr, true},
        {{L"public: virtual long __cdecl CTaskGroup::UpdateFlags(unsigned long,unsigned long)"},
         &pGroupUpdateFlags, nullptr, true},
        {{L"public: virtual long __cdecl CTaskGroup::SetShortcutIDList(struct _ITEMIDLIST_ABSOLUTE const *)"},
         &pGroupSetShortcut, nullptr, true},
        {{L"public: virtual long __cdecl CTaskListWnd::ShowJumpView(struct ITaskGroup *,struct ITaskItem *,bool)"},
         &ShowJump_orig, ShowJump_hook, true},
        {{L"protected: long __cdecl CTaskBand::_EnumPinnedItems(bool)"},
         &EnumPinned_orig, EnumPinned_hook, true},
        {{L"protected: struct ITaskBtnGroup * __cdecl CTaskListWnd::_GetTBGroupFromGroup(struct ITaskGroup *,int *)"},
         &pGetTBGroup, nullptr, true},
        {{L"const CTaskGroup::`vftable'{for `ITaskGroup'}"},
         &pGroupVft, nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `ITaskListUI'}"},
         &pTlVftUI, nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `CImpWndProc'}"},
         &pTlVftWnd, nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `ITaskListSite'}"},
         &pTlVftOther[0], nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `IDropTarget'}"},
         &pTlVftOther[1], nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `IStateCapture'}"},
         &pTlVftOther[2], nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `IObjectWithSite'}"},
         &pTlVftOther[3], nullptr, true},
        {{L"const CTaskListWnd::`vftable'{for `CTaskUnknown'}"},
         &pTlVftOther[4], nullptr, true},
        {{L"public: virtual long __cdecl CTaskGroup::GetItemFromWindow(struct HWND__ *,struct ITaskItem * *)"},
         &pGroupItemFromWindow, nullptr, true},
        {{L"public: virtual int __cdecl CTaskBtnGroup::GetNumItems(void)"},
         &pBtnGetNumItems, nullptr, true},
        {{L"public: virtual struct ITaskItem * __cdecl CTaskBtnGroup::GetTaskItem(int)"},
         &pBtnGetTaskItem, nullptr, true},
        {{L"public: virtual int __cdecl CTaskListWnd::GetButtonGroupCount(void)"},
         &pGetButtonGroupCount, nullptr, true},
        {{L"public: virtual void __cdecl CTaskListWnd::SetRelativeTaskOrder(struct ITaskGroup *,int)"},
         &SetOrder_orig, SetOrder_hook, true},
        {{L"public: virtual int __cdecl CTaskGroup::GetVisualOrder(void)"},
         &GetVisualOrder_orig, GetVisualOrder_hook, true},
        {{L"public: virtual void __cdecl CTaskListWnd::UpdateVisualTaskOrder(void)"},
         &UpdateVisual_orig, UpdateVisual_hook, true},
        {{L"protected: struct ITaskBtnGroup * __cdecl CTaskListWnd::_CreateTBGroup(struct ITaskGroup *,int)",
          L"CTaskListWnd::_CreateTBGroup"},
         &CreateTBGroup_orig, CreateTBGroup_hook, true},
        {{L"protected: void __cdecl CTaskListWnd::_StartDragGroup(int,int)"},
         &StartDrag_orig, StartDrag_hook, true},
        {{L"public: virtual int __cdecl CTaskListWnd::TaskIndexHitTest(struct tagPOINT const &)"},
         &pTaskIndexHitTest, nullptr, true},
        {{L"protected: void __cdecl CTaskListWnd::_FinishDragGroup(void)"},
         &FinishDrag_orig, FinishDrag_hook, true},
        {{L"protected: void __cdecl CTaskListWnd::_PersistVisualOrder(void)"},
         &PersistOrder_orig, PersistOrder_hook, true},
        {{L"public: virtual long __cdecl CTaskBand::InsertPinnedItem(struct ITaskListUI *,struct IDataObject *,struct ITaskGroup *,int)"},
         &InsertPinned_orig, InsertPinned_hook, true},
        {{L"public: virtual void __cdecl CTaskListWnd::HandleTaskGroupPinned(struct ITaskGroup *)"},
         &PinnedEvt_orig, PinnedEvt_hook, true},
        {{L"public: virtual void __cdecl CTaskListWnd::HandleTaskGroupUnpinned(struct ITaskGroup *,enum HandleTaskGroupUnpinnedFlags)"},
         &UnpinnedEvt_orig, UnpinnedEvt_hook, true},
    };
    if (!WindhawkUtils::HookSymbols(tb, explorerExeHooks, ARRAYSIZE(explorerExeHooks))) return false;
    bool ok = false;
#if defined(__x86_64__)
    const unsigned char* p = reinterpret_cast<const unsigned char*>(pTaskIndexHitTest);
    for (int i = 0; p && i < 32 && Readable(p + i, 4); i++) {
        if (p[i] == 0x48 && p[i + 1] == 0x83 && p[i + 2] == 0xC1 && p[i + 3] == 0xC0) ok = true;
    }
#elif defined(__aarch64__)
    const DWORD* p = reinterpret_cast<const DWORD*>(pTaskIndexHitTest);
    unsigned self = 1;
    for (int i = 0; p && i < 12 && Readable(p + i, 4); i++) {
        if ((p[i] & 0xFFFFFFE0) == 0xAA0003E0) self |= 1u << (p[i] & 31);
        if ((p[i] & 0xFFFFFC00) == 0xD1010000 && (self & (1u << ((p[i] >> 5) & 31)))) ok = true;
    }
#endif
    if (!ok) pTaskIndexHitTest = nullptr;
    return true;
}

// ============================================================================
// Module Lifecycle API (No Global Wh_Mod* or LoadLibraryExW Hook)
// ============================================================================

inline void OnLateModuleLoaded(HMODULE mod, PCWSTR /*libFileName*/) {
    if (!mod || !g_hooksInstalled.load() || IsUnloading()) return;
    if (!g_pinListHooked || (g_isExplorer && !g_taskbarViewHooked)) {
        HookLateModules(g_afterInitDone.load());
    }
}

inline bool InstallHooksForCurrentProcess() {
    if (g_hooksInstalled.load()) return true;

    if (edm::g_process == edm::TargetProcess::RuntimeBroker) {
        if (!g_win10) return true;
        InitPinListHooks();
        g_hooksInstalled = true;
        return true;
    }
    if (edm::g_process == edm::TargetProcess::Sihost) {
        if (g_win10) return true;
        InitPinListHooks();
        g_hooksInstalled = true;
        return true;
    }
    if (edm::g_process != edm::TargetProcess::Explorer) {
        return true;
    }

    InitLinkRoot();
    HMODULE tb = g_win10 ? GetModuleHandleW(nullptr) : GetModuleHandleW(L"taskbar.dll");
    if (!tb && !g_win10) {
        tb = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!tb) {
        Wh_Log(L"-> [taskbar_indep] taskbar module not found");
        return false;
    }
    g_tb = tb;
    MODULEINFO mi{};
    if (GetModuleInformation(GetCurrentProcess(), tb, &mi, sizeof(mi))) {
        g_tbLo = static_cast<char*>(mi.lpBaseOfDll);
        g_tbHi = g_tbLo + mi.SizeOfImage;
    }
    if (!(g_win10 ? HookWin10(tb) : HookWin11(tb))) {
        Wh_Log(L"-> [taskbar_indep] HookSymbols failed");
        return false;
    }
    InitDpaOffset();
    Wh_Log(L"-> [taskbar_indep] Windows %d, jump list pins %ls, startup sync %ls, pin events %ls, pin order %ls",
           g_win10 ? 10 : 11,
           (pGroupUpdateFlags && ShowJump_orig && EnumPinned_orig) ? L"active" : L"INCOMPLETE",
           (g_dpaOffset > 0 && pGroupVft && pGroupItemFromWindow && pBtnGetNumItems && pBtnGetTaskItem) ? L"active" : L"MISSING",
           (PinnedEvt_orig && UnpinnedEvt_orig) ? L"active" : L"MISSING",
           (GetVisualOrder_orig && PersistOrder_orig && (UpdateVisual_orig || UpdateVisual11_orig)) ? L"active" : L"MISSING");

    InitPinListHooks();
    if (g_win10) g_taskbarViewHooked = true;
    else InitAnimationHooks();
    InitAppsModeHook();
    g_initTick = GetTickCount();
    g_hooksInstalled = true;
    if (RunOnTrayThread(EnsureMsgWnd)) {
        Wh_Log(L"-> [taskbar_indep] Taskbar already running - sync scheduled");
    }
    Wh_Log(L"-> [taskbar_indep] active");
    return true;
}

inline bool Init() {
    if (edm::g_os.major == 0 || edm::g_process == edm::TargetProcess::Unknown) {
        edm::DetectProcessAndOs();
    }
    g_unloading = false;
    g_win10 = edm::g_os.isWin10;
    g_isExplorer = (edm::g_process == edm::TargetProcess::Explorer);

    if (edm::g_process != edm::TargetProcess::Explorer &&
        edm::g_process != edm::TargetProcess::RuntimeBroker &&
        edm::g_process != edm::TargetProcess::Sihost) {
        return true;
    }
    if (edm::g_process == edm::TargetProcess::RuntimeBroker && !g_win10) {
        return true;
    }
    if (edm::g_process == edm::TargetProcess::Sihost && g_win10) {
        return true;
    }

    LoadSettings();
    if (!g_lateCbRegistered.exchange(true)) {
        edm::RegisterLateModuleCallback(OnLateModuleLoaded);
    }

    if (!g_s.enableIndependentTaskbar) {
        Wh_Log(L"-> [taskbar_indep] Disabled in settings");
        return true;
    }

    return InstallHooksForCurrentProcess();
}

inline void AfterInit() {
    g_afterInitDone = true;
    if (!g_hooksInstalled.load() || IsUnloading()) return;
    const bool hadPending = g_pendingApplyHooks.exchange(false, std::memory_order_acq_rel);
    HookLateModules(true);
    if (hadPending) {
        Wh_ApplyHookOperations();
    }
    if (g_isExplorer && g_s.enableIndependentTaskbar) {
        ApplyAppsMode();
    }
}

inline void OnSettingsChanged() {
    bool wasEnabled = g_s.enableIndependentTaskbar.load();
    bool wasAppsMode = g_s.showAppsOnAllTaskbars.load();
    LoadSettings();
    bool nowEnabled = g_s.enableIndependentTaskbar.load();
    bool nowAppsMode = g_s.showAppsOnAllTaskbars.load();
    Wh_Log(L"-> [taskbar_indep] Settings reloaded (enabled=%d)", nowEnabled ? 1 : 0);

    if (!nowEnabled) {
        if (wasEnabled && g_hooksInstalled.load() && g_isExplorer) {
            if (g_msgWnd) SendMessageW(g_msgWnd, kMsgCleanup, 0, 0);
            DWORD real = ReadAdvancedDword(L"MMTaskbarMode", 0);
            DWORD reported = wasAppsMode ? 0 : real;
            if (real == reported) {
                g_reportedAppsMode = (real == 1 ? 2 : 1);
                NotifyTaskbar();
            }
            g_reportedAppsMode = -1;
            NotifyTaskbar();
        }
        return;
    }

    if (!g_hooksInstalled.load()) {
        if (edm::g_process == edm::TargetProcess::Explorer ||
            (edm::g_process == edm::TargetProcess::RuntimeBroker && g_win10) ||
            (edm::g_process == edm::TargetProcess::Sihost && !g_win10)) {
            if (InstallHooksForCurrentProcess()) {
                if (g_afterInitDone.load()) Wh_ApplyHookOperations();
                HookLateModules(g_afterInitDone.load());
                if (g_isExplorer) ApplyAppsMode();
            }
        }
        return;
    }

    if (!g_isExplorer) return;
    g_reportedAppsMode = -1;
    if (!wasEnabled) {
        RunOnTrayThread(EnsureMsgWnd);
        ApplyAppsMode();
        RunOnTrayThread(SyncAll);
        return;
    }
    if (wasAppsMode != nowAppsMode) ApplyAppsMode();
    RunOnTrayThread(SyncAll);
}

inline void BeforeUninit() {
    g_unloading = true;
    if (!g_hooksInstalled.load()) return;
    if (g_msgWnd) SendMessageW(g_msgWnd, kMsgCleanup, 0, 0);
    if (!g_isExplorer || !g_s.enableIndependentTaskbar) return;
    DWORD real = ReadAdvancedDword(L"MMTaskbarMode", 0);
    DWORD reported = g_s.showAppsOnAllTaskbars ? 0 : real;
    if (real == reported) {
        g_reportedAppsMode = (real == 1 ? 2 : 1);
        NotifyTaskbar();
    }
}

inline void Uninit() {
    g_unloading = true;
    if (g_msgWnd) {
        SendMessageW(g_msgWnd, kMsgCleanup, 0, 0);
    } else {
        SetFakeGroup(nullptr);
        SetJumpGroup(nullptr);
        ReleaseWindows(true);
    }
    if (g_btnEvent) SetEvent(g_btnEvent);
    std::vector<HANDLE> threads;
    {
        std::lock_guard<std::mutex> l(g_threadsMx);
        threads.swap(g_threads);
    }
    for (HANDLE t : threads) {
        WaitForSingleObject(t, INFINITE);
        CloseHandle(t);
    }
    if (g_btnEvent) {
        CloseHandle(g_btnEvent);
        g_btnEvent = nullptr;
    }
    if (g_msgClassRegistered) {
        UnregisterClassW(kMsgClass, ModInstance());
        g_msgClassRegistered = false;
    }
    if (g_dragImgClassRegistered) {
        UnregisterClassW(kDragImgClass, ModInstance());
        g_dragImgClassRegistered = false;
    }
    if (g_isExplorer && g_hooksInstalled.load() && g_s.enableIndependentTaskbar) {
        NotifyTaskbar();
    }
    Wh_Log(L"-> [taskbar_indep] Uninit");
}

}  // namespace edm::taskbar_indep
// <<< END src/modules/taskbar_independent.hpp <<<

namespace {

using LoadLibraryExW_t = HMODULE(WINAPI*)(PCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);
LoadLibraryExW_t g_loadLibraryExW_Orig = nullptr;

HMODULE WINAPI EdmLoadLibraryExW_Hook(PCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE mod = g_loadLibraryExW_Orig(lpLibFileName, hFile, dwFlags);
    if (mod && !edm::g_unloading.load(std::memory_order_acquire) &&
        (dwFlags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)) == 0 &&
        lpLibFileName) {
        const auto& cbs = edm::GetLateModuleCallbacks();
        for (auto cb : cbs) {
            if (cb) {
                cb(mod, lpLibFileName);
            }
        }
    }
    return mod;
}

bool g_hasWinD = false;
bool g_hasIsolation = false;
bool g_hasClone = false;
bool g_hasFlyouts = false;
bool g_hasAltTab = false;
bool g_hasTaskbarIndep = false;

}  // namespace

BOOL Wh_ModInit() {
    edm::g_unloading.store(false, std::memory_order_release);
    edm::GetLateModuleCallbacks().clear();
    edm::DetectProcessAndOs();

    if (edm::g_process == edm::TargetProcess::Unknown) {
        return FALSE;
    }
    if (!edm::g_os.isWin10 && !edm::g_os.isWin11) {
        Wh_Log(L"Enhanced Dual Monitors: unsupported Windows version (%lu.%lu.%lu)",
               edm::g_os.major, edm::g_os.minor, edm::g_os.build);
        return FALSE;
    }

    edm::LoadUnifiedSettings();

    // Exit early without staying loaded in OS-irrelevant host processes.
    if (edm::g_os.isWin10 &&
        (edm::g_process == edm::TargetProcess::Sihost ||
         edm::g_process == edm::TargetProcess::ShellHost ||
         edm::g_process == edm::TargetProcess::SearchHost)) {
        return FALSE;
    }
    if (edm::g_os.isWin11 &&
        (edm::g_process == edm::TargetProcess::RuntimeBroker ||
         edm::g_process == edm::TargetProcess::SearchApp)) {
        return FALSE;
    }

    Wh_Log(L"Enhanced Dual Monitors v2.0.2 initializing in process=%d (Win%d build %lu)",
           static_cast<int>(edm::g_process), edm::g_os.isWin10 ? 10 : 11, edm::g_os.build);

    bool anyOk = false;

    switch (edm::g_process) {
        case edm::TargetProcess::Explorer:
            // Order matters: Win+D & Isolation register cross-module bridges first,
            // then Clone, Flyouts, Alt+Tab, and Independent Taskbar.
            g_hasWinD = edm::win_d::Init();
            g_hasIsolation = edm::isolation::Init();
            g_hasClone = edm::clone::Init();
            g_hasFlyouts = edm::flyouts::Init();
            g_hasAltTab = edm::alt_tab::Init();
            g_hasTaskbarIndep = edm::taskbar_indep::Init();
            anyOk = g_hasWinD || g_hasIsolation || g_hasClone ||
                    g_hasFlyouts || g_hasAltTab || g_hasTaskbarIndep;
            break;

        case edm::TargetProcess::RuntimeBroker:
        case edm::TargetProcess::Sihost:
            g_hasTaskbarIndep = edm::taskbar_indep::Init();
            anyOk = g_hasTaskbarIndep;
            break;

        case edm::TargetProcess::StartMenuExperienceHost:
        case edm::TargetProcess::ShellExperienceHost:
        case edm::TargetProcess::SearchApp:
        case edm::TargetProcess::SearchHost:
        case edm::TargetProcess::ShellHost:
            g_hasFlyouts = edm::flyouts::Init();
            anyOk = g_hasFlyouts;
            break;

        case edm::TargetProcess::Taskmgr:
            g_hasIsolation = edm::isolation::Init();
            anyOk = g_hasIsolation;
            break;

        default:
            break;
    }

    if (!anyOk) {
        Wh_Log(L"Enhanced Dual Monitors: no subsystem active for this process");
        return FALSE;
    }

    if (!edm::GetLateModuleCallbacks().empty()) {
        void* pLoadLibExW = nullptr;
        if (HMODULE hKernelBase = GetModuleHandleW(L"kernelbase.dll")) {
            pLoadLibExW = reinterpret_cast<void*>(GetProcAddress(hKernelBase, "LoadLibraryExW"));
        }
        if (!pLoadLibExW) {
            pLoadLibExW = reinterpret_cast<void*>(LoadLibraryExW);
        }
        if (!WindhawkUtils::SetFunctionHook(
                pLoadLibExW,
                reinterpret_cast<void*>(EdmLoadLibraryExW_Hook),
                reinterpret_cast<void**>(&g_loadLibraryExW_Orig))) {
            Wh_Log(L"Warning: failed to hook kernelbase!LoadLibraryExW");
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_hasFlyouts) edm::flyouts::AfterInit();
    if (g_hasAltTab) edm::alt_tab::AfterInit();
    if (g_hasClone) edm::clone::AfterInit();
    if (g_hasTaskbarIndep) edm::taskbar_indep::AfterInit();
}

void Wh_ModBeforeUninit() {
    edm::g_unloading.store(true, std::memory_order_release);
    if (g_hasFlyouts) edm::flyouts::BeforeUninit();
    if (g_hasClone) edm::clone::BeforeUninit();
    if (g_hasTaskbarIndep) edm::taskbar_indep::BeforeUninit();
}

void Wh_ModUninit() {
    edm::g_unloading.store(true, std::memory_order_release);
    if (g_hasTaskbarIndep) { edm::taskbar_indep::Uninit(); g_hasTaskbarIndep = false; }
    if (g_hasAltTab) { edm::alt_tab::Uninit(); g_hasAltTab = false; }
    if (g_hasFlyouts) { edm::flyouts::Uninit(); g_hasFlyouts = false; }
    if (g_hasClone) { edm::clone::Uninit(); g_hasClone = false; }
    if (g_hasIsolation) { edm::isolation::Uninit(); g_hasIsolation = false; }
    if (g_hasWinD) { edm::win_d::Uninit(); g_hasWinD = false; }
    edm::GetLateModuleCallbacks().clear();
}

void Wh_ModSettingsChanged() {
    edm::LoadUnifiedSettings();
    if (g_hasWinD) edm::win_d::OnSettingsChanged();
    if (g_hasIsolation) edm::isolation::OnSettingsChanged();
    if (g_hasFlyouts) edm::flyouts::OnSettingsChanged();
    if (g_hasAltTab) edm::alt_tab::OnSettingsChanged();
    if (g_hasClone) edm::clone::OnSettingsChanged();
    if (g_hasTaskbarIndep) edm::taskbar_indep::OnSettingsChanged();
}
