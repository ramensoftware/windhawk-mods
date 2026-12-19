// ==WindhawkMod==
// @id razer-mouse-control
// @name Razer Mouse Control
// @description Battery, DPI and polling rate controls for Razer DeathAdder V2 X HyperSpeed
// @version 0.9.7.2
// @author Sewo-98
// @github https://github.com/Sewo-98
// @license GPL-3.0-or-later
// @include explorer.exe
// @architecture x86-64
// @compilerOptions -lhid -lsetupapi -lole32 -lruntimeobject -lwindowsapp -luser32 -lgdi32 -lgdiplus -ldwmapi -lshcore
// ==/WindhawkMod==

/*
Copyright (C) 2026 Sewo-98 (project contributions).
SPDX-License-Identifier: GPL-3.0-or-later

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program. If not, see <https://www.gnu.org/licenses/>.
Project license: https://github.com/Sewo-98/razer-mouse-control/blob/main/LICENSE

Third-party attribution (rights remain with respective copyright holders):
Taskbar host discovery approach adapted from Taskbar Media Widget by uMk0 (MIT).
https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-media-widget.wh.cpp
Historical published reference (2026-11-06, PR #4642):
https://github.com/ramensoftware/windhawk-mods/blob/919085cc24243abf840904675e9d8507f027c8f8/mods/taskbar-media-widget.wh.cpp
The consulted upstream file identifies uMk0 as author and MIT as its license.
The exact revision originally consulted is not established.
MIT permission and disclaimer for the adapted portions:

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

HID protocol references: OpenRazer (GPL-2.0-or-later), including
razermouse_driver.c (Copyright (c) 2015 Terri Cain <terri@dolphincorp.co.uk>),
also razercommon.c and razercommon.h (GPL-2.0-or-later;
Copyright (c) 2015 Tim Theede <pez2001@voyagerproject.de>;
2015 Terri Cain <terri@dolphincorp.co.uk>),
and uncoil (GPL-3.0-or-later), protocol documentation.
https://github.com/openrazer/openrazer
https://uncoil.justinthevoid.com/docs/protocol/
ARM64 TaskbarHost instruction-layout reference: taskbar-multirow by m417z,
version 1.2.1, published under the GNU General Public License v3.0.
https://github.com/ramensoftware/windhawk-mods/blob/78f40bffb1abca521b5d833e58708df50bec028e/mods/taskbar-multirow.wh.cpp#L653-L681
The ARM64 field checks here are implemented from the documented instruction
encoding and retain the upstream attribution. Native ARM64 is untested.
Additional attribution and provenance review:
https://github.com/Sewo-98/razer-mouse-control/blob/main/THIRD_PARTY_NOTICES.md
*/

// ==WindhawkModReadme==
/*
# Razer Mouse Control

Monitor and control your Razer mouse directly from the Windows 11 taskbar, without requiring Razer Synapse for supported features.

![Razer Mouse Control](https://raw.githubusercontent.com/Sewo-98/razer-mouse-control/v0.9.7.2/assets/hero.png)

## Compatibility

Currently supported device:

- Razer DeathAdder V2 X HyperSpeed
- 2.4 GHz USB receiver (VID 1532, PID 009C)
- Windows 11 x64 (tested in earlier versions); native ARM64 (experimental, untested)

Developer-reported regression tests for v0.9.7.0/0.9.7.1 on the supported physical mouse. Previously recorded test environment: Windows 11 Home 26H2 x64, build 26300.10075, Windhawk 1.7.3. The v0.9.7.2 cleanup requires a fresh runtime test.

Other Razer devices and Bluetooth are not supported. Native ARM64 uses an architecture-specific private taskbar decoder and is untested on physical ARM64 hardware. If the expected instruction pattern or object checks fail, the taskbar widget is not attached. Compatibility with every Windows build is not guaranteed.

## Taskbar indicator

Display your mouse battery level directly on the native Windows taskbar.

- Four indicator styles.
- Optional current DPI display.
- Customizable placement, spacing and font.
- Device information tooltip.
- Automatic battery warning colors.
- Configurable disconnected-device behavior.

![Taskbar indicator styles](https://raw.githubusercontent.com/Sewo-98/razer-mouse-control/v0.9.7.2/assets/taskbar-styles.png)

## Interactive control panel

Click the taskbar indicator to access battery information and hardware controls.

Choose between three panel layouts:

- Modern
- Compact
- Dashboard

![Control panel layouts](https://raw.githubusercontent.com/Sewo-98/razer-mouse-control/v0.9.7.2/assets/panel-layouts.png)

## DPI On-Screen Display

An on-screen notification appears when mouse sensitivity changes.

Choose between four OSD layouts:

- Classic
- Compact
- Fluent
- Minimal

The DPI OSD supports customizable size, position, duration and visible information, and uses the effective DPI of the monitor nearest the cursor.

![DPI OSD layouts](https://raw.githubusercontent.com/Sewo-98/razer-mouse-control/v0.9.7.2/assets/osd-layouts.png)

## Themes and customization

Personalize the appearance of the control panel and OSD using seven visual themes:

- Tinted Glass
- Windows Acrylic
- Fluent Dark
- Minimal Dark
- Dark Gray
- Minimal Light
- OLED Black

Choose from fourteen fixed accent colors or Follow Windows, which synchronizes the accent with your current Windows settings.

![Visual themes](https://raw.githubusercontent.com/Sewo-98/razer-mouse-control/v0.9.7.2/assets/themes.png)

Glass OSD corners are intentionally square. Available taskbar placements depend on Windows XAML anchors.

## Hardware controls

- Automatic detection of stored DPI stages.
- Select the active DPI value.
- Edit hardware DPI stages.
- Read and configure polling rate: 125, 500 or 1000 Hz.
- Explicit hardware writes with readback verification.
- Optional read-only mode.

![Hardware controls](https://raw.githubusercontent.com/Sewo-98/razer-mouse-control/v0.9.7.2/assets/hardware-controls.png)

Enable hardware changes and hardware controls to edit mouse settings. Click the pencil icon to open the DPI stage editor.

Hardware settings written to the mouse may persist after disabling the mod. Avoid simultaneous hardware configuration changes through Razer Synapse or other mouse configuration tools.

## Battery notifications

The built-in low-battery warning appears at or below the configurable threshold (15% by default). It uses the selected OSD theme and size and is scheduled to disappear after six seconds. It is re-armed by a confirmed charge recovery or confirmed disconnect/reconnect, not by each poll or settings save.

![Low battery warning in three themes](https://raw.githubusercontent.com/Sewo-98/razer-mouse-control/v0.9.7.2/assets/battery-notification.png)

*Actual captures with a custom threshold to demonstrate the warning at 33%.*

The mod does not register a Windows notification sender or modify the notification identity registry. Low-battery warnings do not use Windows toast permissions.

## Device communication

The worker retains a selected HID handle and filters VID/PID before opening candidate devices. HID arrival/removal notifications assist reconnection; periodic disconnected retries remain enabled as a fallback (default 3 seconds). The default DPI read interval is 200 ms with adaptive polling enabled; explicitly configured intervals within this mod ID are preserved. Actual battery-life impact has not been measured.

The indicator and OSD also support dynamic battery warning colors.

## Getting started

1. Enable the mod in Windhawk. The mod ID is `razer-mouse-control`. If you installed an earlier development build, disable it first; settings under the old ID are not automatically migrated.
2. Connect your supported mouse using its USB receiver.
3. Click the taskbar indicator to open the control panel.
4. Customize the appearance and behavior in the mod settings.

The mod runs inside Explorer and uses local HID communication. Compatibility with every Windows build and third-party taskbar modification is not guaranteed.

## Development roadmap

- Improved screenshots and project presentation.
- Dedicated configuration window synchronized with Windhawk settings.
- Support for additional Razer devices.
- Continued stability and usability improvements.

## Documentation and feedback

- [GitHub repository](https://github.com/Sewo-98/razer-mouse-control)
- [Release notes](https://github.com/Sewo-98/razer-mouse-control/releases)
- [Bug reports and feature requests](https://github.com/Sewo-98/razer-mouse-control/issues)

## Development and credits

Created by Sewo-98 as a personal vibe coding project with ChatGPT and Codex, combining AI-assisted development, iterative interface design and real hardware testing.

HID protocol references: OpenRazer and uncoil.

Taskbar host discovery approach adapted from Taskbar Media Widget by uMk0. ARM64 instruction-layout reference: taskbar-multirow by m417z (GPLv3).

Licensed under GNU GPL v3.0 or later (GPL-3.0-or-later).

See the project repository for the full license and third-party notices.

This is an independent community project and is not affiliated with Razer.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
# Taskbar
- appearance: mouse
  $name: Taskbar | Indicator style
  $options:
  - mouse: Mouse icon + percentage
  - number: Percentage
  - battery: Battery icon only
  - both: Battery icon + percentage
- taskbarPosition: beforeTray
  $name: Taskbar | Position
  $options:
  - beforeTray: Before system tray
  - beforeQuick: Before quick settings
  - beforeClock: Before clock
  - afterTray: After system tray
  $description: If an internal anchor is unavailable or shares a grid cell, the indicator falls back to before system tray.
- taskbarMarginLeft: 4
  $name: Taskbar | Left margin (DIP)
- taskbarMarginRight: 4
  $name: Taskbar | Right margin (DIP)
- taskbarVerticalOffset: 0
  $name: Taskbar | Vertical alignment offset (DIP)
  $description: Positive moves down, negative moves up.
- taskbarSpacing: 4
  $name: Taskbar | Spacing between elements (DIP)
- taskbarShowDpi: false
  $name: Taskbar | Show current DPI
- fontSize: 14
  $name: Taskbar | Font size
- iconSize: 18
  $name: Taskbar | Icon size
- boldText: true
  $name: Taskbar | Bold text
- showPercentSign: true
  $name: Taskbar | Show percent sign
- dpiInTooltip: true
  $name: Taskbar | Show DPI in tooltip

# Panel
- flyoutEnabled: true
  $name: Panel | Enable control panel
- panelLayout: modern
  $name: Panel | Layout
  $options:
  - modern: Modern
  - compact: Compact
  - dashboard: Dashboard
  $description: Select the arrangement of the control panel independently of its theme.
  #! $showIf: {flyoutEnabled: true}
- panelTheme: match
  $name: Panel | Theme
  $options:
  - match: Match OSD
  - tinted: Tinted Glass
  - acrylic: Windows Acrylic
  - fluent: Fluent Dark
  - black: Minimal Dark
  - gray: Dark Gray
  - light: Minimal Light
  - oled: OLED Black
  #! $showIf: {flyoutEnabled: true}
- flyoutWidth: 300
  $name: Panel | Width (DIP)
  #! $showIf: {flyoutEnabled: true}
- panelShowName: true
  $name: Panel | Show device name
  #! $showIf: {flyoutEnabled: true}
- flyoutDpiWrite: true
  $name: Panel | Allow hardware changes
  $description: Allow verified DPI changes, hardware stage edits and polling rate changes.
  #! $showIf: {flyoutEnabled: true}
- panelShowHardwareControls: true
  $name: Panel | Show hardware controls
  $description: Show DPI stage buttons, the edit icon and polling rate controls. When disabled, the panel still shows battery, current DPI, current polling rate and Refresh.
  #! $showIf: {flyoutEnabled: true}

# OSD
- dpiOSD: true
  $name: OSD | Enable DPI notification
- osdLayout: classic
  $name: OSD | Layout
  $options:
  - classic: Classic
  - compact: Compact
  - fluent: Fluent
  - minimal: Minimal
  $description: Choose the arrangement independently of the theme and size.
  #! $showIf: {dpiOSD: true}
- osdTheme: tinted
  $name: OSD | Theme
  $options:
  - tinted: Tinted Glass
  - acrylic: Windows Acrylic
  - fluent: Fluent Dark
  - black: Minimal Dark
  - gray: Dark Gray
  - light: Minimal Light
  - oled: OLED Black
- osdSize: normal
  $name: OSD | Size
  $options:
  - compact: Compact
  - normal: Normal
  - large: Large
  #! $showIf: {dpiOSD: true}
- dpiOSDPosition: bottom
  $name: OSD | Position
  $options:
  - bottom: Bottom center
  - top: Top center
  - bottomRight: Bottom right
  - topRight: Top right
  - center: Center
  #! $showIf: {dpiOSD: true}
- osdVerticalOffset: 0
  $name: OSD | Vertical offset (DIP)
  $description: Positive values move the OSD up, negative values move it down. 0 keeps the selected position. The OSD stays within the monitor work area.
  #! $showIf: {dpiOSD: true}
- dpiOSDDuration: 3
  $name: OSD | Duration (seconds)
  #! $showIf: {dpiOSD: true}
- dpiOSDColor: windows
  $name: OSD / Panel | Accent color
  $description: Shared accent for DPI stages in the OSD and control panel. Follow Windows updates automatically when the system accent changes. Battery colors remain independent.
  $options:
  - windows: Follow Windows
  - green: Razer green
  - white: White
  - blue: Blue
  - red: Red
  - orange: Orange
  - amber: Amber
  - yellow: Yellow
  - purple: Purple
  - pink: Pink
  - magenta: Magenta
  - cyan: Cyan
  - teal: Teal
  - mint: Mint
  - lavender: Lavender
- osdShowName: false
  $name: OSD | Show device name
  #! $showIf: {dpiOSD: true}
- osdShowMouse: false
  $name: OSD | Show mouse icon
  #! $showIf: {dpiOSD: true}
- osdShowBattery: true
  $name: OSD | Show battery icon and percentage
  #! $showIf: {dpiOSD: true}
- osdShowStages: true
  $name: OSD | Show DPI stages
- osdShowStageText: false
  $name: OSD | Show stage number
  #! $showIf: {dpiOSD: true, osdShowStages: true}
- dpiShowOnStartup: false
  $name: OSD | Show DPI on startup
  #! $showIf: {dpiOSD: true}

# Battery
- batteryColorMode: dynamic
  $name: Battery | Indicator color
  $options:
  - dynamic: Dynamic (white / orange / red)
  - white: White
  - green: Razer Green
  $description: Dynamic uses white at 26-100%, orange at 16-25%, red at 0-15%.
- notifications: true
  $name: Battery | Low battery warning OSD
- lowBatteryThreshold: 15
  $name: Battery | Low battery threshold (%)
  #! $showIf: {notifications: true}
- refreshInterval: 300
  $name: Battery | Refresh interval (seconds)

# Device
- disconnectedAppearance: hide
  $name: Device | Disconnected device appearance
  $options:
  - hide: Hide indicator
  - text: Show disconnected text
  - icon: Show crossed-out mouse
- dpiMonitoring: true
  $name: Device | Monitor DPI
- dpiStagesAuto: true
  $name: Device | Read DPI stages from mouse
  $description: Automatically synchronize the hardware table; use the fallback list if reading is unavailable.
  #! $showIf: {dpiMonitoring: true}
- dpiStages: "400,800,1600,3200,6400"
  $name: Device | Fallback DPI stages
  $description: Used only when automatic reading is disabled or unavailable. Never writes to the mouse.

# Advanced
- dpiPollIntervalMs: 200
  $name: Advanced | DPI read interval (ms)
  $description: 200 ms by default. Adaptive polling slows background reads to at least 750 ms after 30 seconds without DPI changes. Polling temporarily speeds up during rapid DPI changes.
  #! $showIf: {dpiMonitoring: true}
- adaptiveDpi: true
  $name: Advanced | Adaptive DPI polling
  $description: Slows polling to at least 750 ms after 30 seconds without DPI changes.
  #! $showIf: {dpiMonitoring: true}
- reconnectInterval: 3
  $name: Advanced | Reconnection interval (seconds)
  $description: How often to retry when the mouse is disconnected.
*/
// ==/WindhawkModSettings==

// Taskbar host discovery approach adapted from
// Taskbar Media Widget by uMk0.
// https://github.com/ramensoftware/windhawk-mods/
//
// HID protocol reference:
// https://github.com/openrazer/openrazer

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <gdiplus.h>
#include <dwmapi.h>
#include <shellscalingapi.h>
#include <dbt.h>
#include <windhawk_utils.h>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <cstdint>
#include <cwchar>
#include <cwctype>
#include <cmath>
#include <string>
#include <vector>
#include <utility>
#include <sstream>

using namespace winrt;
using namespace Windows::Foundation;
using namespace Windows::UI;
using namespace Windows::UI::Text;
using namespace Windows::UI::Xaml;
using namespace Windows::UI::Xaml::Controls;
using namespace Windows::UI::Xaml::Input;
using namespace Windows::UI::Xaml::Media;

using XamlRectangle =
    winrt::Windows::UI::Xaml::Shapes::Rectangle;

// ==========================================
// SETTINGS
// ==========================================

struct Settings {
    int appearance = 0;
    std::wstring taskbarPosition = L"beforeTray";
    int taskbarMarginLeft = 4, taskbarMarginRight = 4;
    int taskbarVerticalOffset = 0, taskbarSpacing = 4;
    bool taskbarShowDpi = false;
    std::wstring disconnectedAppearance = L"hide";
    int fontSize = 14;
    int iconSize = 18;

    int refreshInterval = 300;
    int lowThreshold = 15;
    int reconnectInterval = 3;

    bool boldText = true;
    bool showPercentSign = true;
    bool notifications = true;
    std::wstring batteryColorMode = L"dynamic";
    bool osdShowBattery = true;

    bool dpiMonitoring = true;
    int dpiPollInterval = 200;

    bool dpiOSD = true;
    int dpiOSDDuration = 3;
    int dpiOSDPosition = 0;
    int osdVerticalOffset = 0;
    int dpiOSDScale = 100; // derived from size preset
    int dpiOSDColor = 14; // Follow Windows

    std::wstring osdTheme = L"tinted";
    std::wstring osdLayout = L"classic";
    std::wstring panelTheme = L"match";
    std::wstring panelLayout = L"modern";
    bool panelShowName = true;
    bool osdShowStageText = false;
    bool osdShowMouse = true, osdShowName = true, osdShowStages = true;
    bool adaptiveDpi = true;
    bool flyoutEnabled = true, flyoutDpiWrite = true;
    bool panelShowHardwareControls = true;
    int flyoutWidth = 300;
    bool dpiStagesAuto = true;
    std::vector<int> dpiStages{400,800,1600,3200,6400};
    bool dpiShowOnStartup = false;
    bool dpiInTooltip = true;
};

// Worker settings are mutated only by the HID/OSD worker. The taskbar UI
// receives its own copy during a synchronous, internally registered rebuild request.
Settings g_settings;
Settings g_uiSettings;

// A single resolved RGB value shared by the OSD worker and the XAML UI.
// Only the worker resolves system colors; no WinRT object crosses threads.
std::atomic<COLORREF> g_resolvedAccent{RGB(105,230,61)};
std::atomic<bool> g_systemAccentDirty{false};

constexpr USHORT RAZER_VID = 0x1532;
constexpr USHORT RAZER_PID = 0x009C;

constexpr int GLASS_TINT_PERCENT = 1;
constexpr int OSD_WIDTH = 280;
constexpr int OSD_HEIGHT = 132;

HANDLE g_stopEvent = nullptr;
HANDLE g_wakeEvent = nullptr;
HANDLE g_dpiWakeEvent = nullptr;
HANDLE g_workerThread = nullptr;

std::atomic<bool> g_settingsChanged{false};
std::atomic<bool> g_unloading{false};

std::atomic<int> g_battery{-1};
std::atomic<int> g_dpiX{-1};
std::atomic<int> g_dpiY{-1};

std::atomic<bool> g_connected{false};
std::atomic<bool> g_batteryVerifying{false};

// UI submits requests; only the HID worker touches the device.
std::atomic<int> g_requestedDpi{0};
// Hardware report rate, not the mod's DPI read interval. Unknown = 0.
std::atomic<int> g_pollRate{0};
std::atomic<int> g_requestedPollRate{0};
std::atomic<bool> g_pollRateRefresh{true};
// All HID operations are serialized by the existing worker. XAML receives a
// short, locked snapshot; never mutate a vector while the UI reads it.
struct StageSnapshot {
    std::vector<int> values;
    int active = 0; // 1-based hardware index, 0 when unknown
    bool hardware = false;
    int firstIndex = 0;
    std::array<std::array<BYTE,2>,5> recordTail{};
};
std::mutex g_stageMutex;
StageSnapshot g_stageSnapshot;
std::vector<int> g_fallbackStages;
struct StageEdit { std::vector<int> before, after; };
StageEdit g_stageEdit;
std::atomic<bool> g_stageRefresh{true};
StageSnapshot GetStageSnapshot() {
    std::lock_guard<std::mutex> lock(g_stageMutex);
    return g_stageSnapshot;
}
void SetStageFallback(const std::vector<int>& values, bool automatic) {
    std::lock_guard<std::mutex> lock(g_stageMutex);
    g_fallbackStages = values;
    if (!automatic || !g_stageSnapshot.hardware) g_stageSnapshot = {values,0,false};
}
void ResetStageSnapshot() {
    std::lock_guard<std::mutex> lock(g_stageMutex);
    g_stageSnapshot = {g_fallbackStages,0,false};
}
bool PublishStageSnapshot(const StageSnapshot& stages) {
    std::lock_guard<std::mutex> lock(g_stageMutex);
    bool changed = g_stageSnapshot.values != stages.values ||
        g_stageSnapshot.active != stages.active || g_stageSnapshot.hardware != stages.hardware ||
        g_stageSnapshot.firstIndex != stages.firstIndex || g_stageSnapshot.recordTail != stages.recordTail;
    if (changed) g_stageSnapshot = stages;
    return changed;
}
int MatchingStage(const StageSnapshot& stages, int x, int y) {
    if (x != y || x <= 0) return -1;
    if (stages.active > 0 && stages.active <= static_cast<int>(stages.values.size()) &&
        stages.values[stages.active-1] == x) return stages.active-1;
    auto it = std::find(stages.values.begin(), stages.values.end(), x);
    return it == stages.values.end() ? -1 : static_cast<int>(it-stages.values.begin());
}

std::atomic<int> g_writeState{0}; // 0 idle, 1 pending, 2 verified, 3 DPI failed, 4 stage write failed, 5 polling rate write failed
std::atomic<bool> g_panelOpen{false};
int g_lastValidBattery = -1;
bool g_batteryWarning = false;
// Set only by confirmed device removal or repeated consecutive battery-query
// failures. Consumed on the next valid battery reading after reconnection.
bool g_batteryDisconnectConfirmed = false;

// ==========================================
// XAML STATE
// ==========================================

[[clang::no_destroy]]
Panel g_parent{nullptr};

[[clang::no_destroy]]
Grid g_widget{nullptr};

[[clang::no_destroy]]
ColumnDefinition g_column{nullptr};

[[clang::no_destroy]]
StackPanel g_content{nullptr};
[[clang::no_destroy]] TextBlock g_trayDpi{nullptr};
std::wstring g_lastTooltip;
int g_trayBattery = -2;
bool g_trayConnected = false, g_trayInitialized = false;

event_token g_tapToken{};
bool g_hasTapToken = false;
[[clang::no_destroy]] Border g_trayHover{nullptr};
event_token g_trayEnterToken{}, g_trayExitToken{};
bool g_hasTrayEnterToken = false, g_hasTrayExitToken = false;

// Only the decorative layer changes; layout, hit testing and the flyout
// anchor are not rebuilt when the pointer enters or leaves the widget.
void ClearTrayHover() {
    if (g_trayHover) g_trayHover.Background(nullptr);
}

HWND g_taskbarWnd = nullptr;

// ==========================================
// OSD STATE
// ==========================================

constexpr wchar_t OSD_CLASS_NAME[] =
    L"Windhawk_RazerMouseControl_DpiOSD";

HWND g_osdWindow = nullptr;
HWND g_osdBackdrop = nullptr;
bool g_osdGlassActive = false;
std::wstring g_osdBackdropTheme;
constexpr wchar_t OSD_BACKDROP_CLASS[] = L"Windhawk_RazerMouseControl_Backdrop";
bool g_osdBackdropClassRegistered = false;
int g_osdPixelWidth = 0, g_osdPixelHeight = 0;
int g_osdRenderX = 0, g_osdRenderY = 0;
std::wstring g_osdResolvedTheme = L"tinted";
double g_osdDrawScale = 1.0;
HINSTANCE g_osdInstance = nullptr;

bool g_osdClassRegistered = false;
bool g_lowBatteryOSDActive = false;
int g_lowBatteryOSDValue = -1;

// OSD and panel use the same confirmed DPI state (g_dpiX/Y).

ULONGLONG g_osdHideAt = 0;
ULONGLONG g_lastDpiChange = 0;
ULONG_PTR g_gdiplusToken = 0;

// ==========================================
// PRIVATE TASKBAR SYMBOLS
// ==========================================

using GetTaskbarHost_t =
    void*(WINAPI*)(void*, void**);

using FrameHeight_t =
    int(WINAPI*)(void*);

using Decref_t =
    void(WINAPI*)(void*);

GetTaskbarHost_t g_getTaskbarHost = nullptr;
FrameHeight_t g_frameHeight = nullptr;
Decref_t g_decref = nullptr;

void* g_taskListWndSiteVtable = nullptr;
HMODULE g_taskbarModule = nullptr;

// ==========================================
// SETTINGS HELPERS
// ==========================================

std::wstring ReadStringSetting(PCWSTR name) {
    return std::wstring(WindhawkUtils::StringSetting::make(name).get());
}

void LoadSettings() {
    g_settings.taskbarPosition = ReadStringSetting(L"taskbarPosition");
    g_settings.taskbarMarginLeft = std::clamp(Wh_GetIntSetting(L"taskbarMarginLeft"), 0, 32);
    g_settings.taskbarMarginRight = std::clamp(Wh_GetIntSetting(L"taskbarMarginRight"), 0, 32);
    g_settings.taskbarVerticalOffset = std::clamp(Wh_GetIntSetting(L"taskbarVerticalOffset"), -8, 8);
    g_settings.taskbarSpacing = std::clamp(Wh_GetIntSetting(L"taskbarSpacing"), 0, 16);
    g_settings.taskbarShowDpi = Wh_GetIntSetting(L"taskbarShowDpi") != 0;

    g_settings.fontSize = std::clamp(
        Wh_GetIntSetting(L"fontSize"), 8, 32
    );

    g_settings.iconSize = std::clamp(
        Wh_GetIntSetting(L"iconSize"), 10, 32
    );

    g_settings.refreshInterval = std::clamp(
        Wh_GetIntSetting(L"refreshInterval"), 15, 3600
    );

    g_settings.lowThreshold = std::clamp(
        Wh_GetIntSetting(L"lowBatteryThreshold"), 1, 100
    );

    g_settings.reconnectInterval = std::clamp(
        Wh_GetIntSetting(L"reconnectInterval"), 1, 30
    );

    g_settings.boldText =
        Wh_GetIntSetting(L"boldText") != 0;

    g_settings.showPercentSign =
        Wh_GetIntSetting(L"showPercentSign") != 0;

    g_settings.notifications =
        Wh_GetIntSetting(L"notifications") != 0;

    g_settings.disconnectedAppearance = ReadStringSetting(L"disconnectedAppearance");
    if (g_settings.disconnectedAppearance != L"text" &&
        g_settings.disconnectedAppearance != L"icon")
        g_settings.disconnectedAppearance = L"hide";

    g_settings.batteryColorMode = ReadStringSetting(L"batteryColorMode");
    g_settings.osdShowBattery = Wh_GetIntSetting(L"osdShowBattery") != 0;

    auto appearance =
        ReadStringSetting(L"appearance");

    g_settings.appearance = 0;

    if (appearance == L"number")
        g_settings.appearance = 1;
    else if (appearance == L"battery")
        g_settings.appearance = 2;
    else if (appearance == L"both")
        g_settings.appearance = 3;

    g_settings.dpiMonitoring =
        Wh_GetIntSetting(L"dpiMonitoring") != 0;

    int dpiInterval = Wh_GetIntSetting(L"dpiPollIntervalMs");
    if (dpiInterval <= 0) dpiInterval = 200;

    g_settings.dpiPollInterval = std::clamp(
        dpiInterval, 50, 10000
    );

    g_settings.dpiOSD =
        Wh_GetIntSetting(L"dpiOSD") != 0;

    g_settings.dpiOSDDuration = std::clamp(
        Wh_GetIntSetting(L"dpiOSDDuration"), 1, 10
    );

    g_settings.osdLayout = ReadStringSetting(L"osdLayout");
    if (g_settings.osdLayout != L"compact" && g_settings.osdLayout != L"fluent" &&
        g_settings.osdLayout != L"minimal") g_settings.osdLayout = L"classic";
    auto sizePreset = ReadStringSetting(L"osdSize");
    g_settings.dpiOSDScale = sizePreset == L"compact" ? 82 : (sizePreset == L"large" ? 120 : 100);
    g_settings.osdTheme = ReadStringSetting(L"osdTheme");
    g_settings.panelTheme = ReadStringSetting(L"panelTheme");
    // Normalize unknown choices.
    auto validTheme = [](const std::wstring& theme) {
        return theme == L"tinted" || theme == L"acrylic" ||
            theme == L"fluent" || theme == L"black" || theme == L"gray" ||
            theme == L"light" || theme == L"oled";
    };
    if (!validTheme(g_settings.osdTheme)) g_settings.osdTheme = L"tinted";
    if (g_settings.panelTheme != L"match" && !validTheme(g_settings.panelTheme))
        g_settings.panelTheme = L"match";
    g_settings.osdVerticalOffset = std::clamp(Wh_GetIntSetting(L"osdVerticalOffset"), -2000, 2000);
    g_settings.panelLayout = ReadStringSetting(L"panelLayout");
    if (g_settings.panelLayout != L"compact" && g_settings.panelLayout != L"dashboard")
        g_settings.panelLayout = L"modern";
    g_settings.panelShowName = Wh_GetIntSetting(L"panelShowName") != 0;
    g_settings.osdShowStageText = Wh_GetIntSetting(L"osdShowStageText") != 0;
    g_settings.osdShowMouse = Wh_GetIntSetting(L"osdShowMouse") != 0;
    g_settings.osdShowName = Wh_GetIntSetting(L"osdShowName") != 0;
    g_settings.osdShowStages = Wh_GetIntSetting(L"osdShowStages") != 0;
    g_settings.adaptiveDpi = Wh_GetIntSetting(L"adaptiveDpi") != 0;
    g_settings.flyoutEnabled = Wh_GetIntSetting(L"flyoutEnabled") != 0;
    g_settings.flyoutDpiWrite = Wh_GetIntSetting(L"flyoutDpiWrite") != 0;
    g_settings.panelShowHardwareControls = Wh_GetIntSetting(L"panelShowHardwareControls") != 0;
    g_settings.flyoutWidth = std::clamp(Wh_GetIntSetting(L"flyoutWidth"), 260, 420);
    g_settings.dpiStagesAuto = Wh_GetIntSetting(L"dpiStagesAuto") != 0;
    g_settings.dpiStages.clear();
    std::wistringstream stageStream(ReadStringSetting(L"dpiStages"));
    std::wstring part;
    bool validStages = true;
    while (std::getline(stageStream, part, L',')) {
        try {
            size_t used = 0;
            int value = std::stoi(part, &used);
            if (part.find_first_not_of(L" \t", used) != std::wstring::npos ||
                value < 100 || value > 14000 || g_settings.dpiStages.size() >= 5 ||
                std::find(g_settings.dpiStages.begin(), g_settings.dpiStages.end(), value) != g_settings.dpiStages.end()) {
                validStages = false; break;
            }
            g_settings.dpiStages.push_back(value);
        } catch (...) { validStages = false; break; }
    }
    if (!validStages) {
        g_settings.dpiStages.clear();
        Wh_Log(L"Invalid DPI stage list; stage indicator disabled");
    }

    SetStageFallback(g_settings.dpiStages, g_settings.dpiStagesAuto);
    g_stageRefresh = true;

    g_settings.dpiShowOnStartup =
        Wh_GetIntSetting(L"dpiShowOnStartup") != 0;

    g_settings.dpiInTooltip =
        Wh_GetIntSetting(L"dpiInTooltip") != 0;

    auto position =
        ReadStringSetting(L"dpiOSDPosition");

    g_settings.dpiOSDPosition = 0;

    if (position == L"top")
        g_settings.dpiOSDPosition = 1;
    else if (position == L"bottomRight")
        g_settings.dpiOSDPosition = 2;
    else if (position == L"topRight")
        g_settings.dpiOSDPosition = 3;
    else if (position == L"center")
        g_settings.dpiOSDPosition = 4;

    auto color =
        ReadStringSetting(L"dpiOSDColor");

    g_settings.dpiOSDColor = 0;

    if (color == L"white")
        g_settings.dpiOSDColor = 1;
    else if (color == L"blue")
        g_settings.dpiOSDColor = 2;
    else if (color == L"red")
        g_settings.dpiOSDColor = 3;
    else if (color == L"orange")
        g_settings.dpiOSDColor = 4;
    else if (color == L"amber")
        g_settings.dpiOSDColor = 5;
    else if (color == L"yellow")
        g_settings.dpiOSDColor = 6;
    else if (color == L"purple")
        g_settings.dpiOSDColor = 7;
    else if (color == L"pink")
        g_settings.dpiOSDColor = 8;
    else if (color == L"magenta")
        g_settings.dpiOSDColor = 9;
    else if (color == L"cyan")
        g_settings.dpiOSDColor = 10;
    else if (color == L"teal")
        g_settings.dpiOSDColor = 11;
    else if (color == L"mint")
        g_settings.dpiOSDColor = 12;
    else if (color == L"lavender")
        g_settings.dpiOSDColor = 13;
    else if (color == L"windows" || color.empty())
        g_settings.dpiOSDColor = 14;
}

// ==========================================
// RAZER HID PROTOCOL
// ==========================================

BYTE CalculateCRC(const BYTE* report) {
    BYTE crc = 0;

    for (int i = 3; i <= 88; i++)
        crc ^= report[i];

    return crc;
}

// All supported report sizes fit in this caller-owned buffer.
using HidReportBuffer = std::array<BYTE, 4096>;

bool QueryHidReport(
    HANDLE device,
    USHORT reportLength,
    BYTE transactionId,
    BYTE commandClass,
    BYTE commandId,
    BYTE dataSize,
    HidReportBuffer& response,
    int attempts = 4,
    DWORD responseDelay = 80,
    const BYTE* arguments = nullptr
) {
    if (device == INVALID_HANDLE_VALUE || reportLength < 91 ||
        reportLength > 4096 || dataSize > 80 || attempts <= 0 ||
        g_unloading.load() || WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0)
        return false;

    auto& report = response;
    std::fill_n(report.begin(), reportLength, BYTE{0});

    report[0] = 0x00;
    report[1] = 0x00;
    report[2] = transactionId;
    report[6] = dataSize;
    report[7] = commandClass;
    report[8] = commandId;
    if (arguments && dataSize <= 80)
        std::copy_n(arguments, dataSize, report.begin() + 9);

    report[89] = CalculateCRC(report.data());

    if (!HidD_SetFeature(
            device, report.data(), reportLength))
        return false;

    for (int attempt = 0;
         attempt < attempts;
         attempt++) {

        if (WaitForSingleObject(
                g_stopEvent, responseDelay)
            == WAIT_OBJECT_0)
            return false;

        std::fill_n(report.begin(), reportLength, BYTE{0});

        if (!HidD_GetFeature(
                device, report.data(), reportLength))
            continue;

        if (report[1] != 0x02)
            continue;

        // This implementation supports only single-packet, protocol-zero reports.
        if (report[0] != 0 || report[3] != 0 || report[4] != 0 || report[5] != 0 ||
            report[7] != commandClass || report[8] != commandId ||
            report[6] < dataSize || report[6] > 80)
            continue;

        if (report[89] != CalculateCRC(report.data()))
            continue;

        // Some firmware may not echo the full transaction byte. Keep the
        // established command/CRC validation and log the mismatch once until
        // real-device testing confirms strict matching is safe.
        static bool loggedTransactionMismatch = false; // worker only
        if (report[2] != transactionId && !loggedTransactionMismatch) {
            loggedTransactionMismatch = true;
            Wh_Log(L"HID transaction echo mismatch: requested=%02X received=%02X",
                   transactionId, report[2]);
        }
        return true;
    }

    return false;
}

// ==========================================
// BATTERY QUERY
// ==========================================

int QueryHidBattery(
    HANDLE device,
    USHORT reportLength,
    BYTE transactionId
) {
    HidReportBuffer response;

    if (!QueryHidReport(
            device,
            reportLength,
            transactionId,
            0x07,
            0x80,
            0x02,
            response,
            4,
            80))
        return -1;

    int rawBattery = response[10];

    return (rawBattery * 100 + 127) / 255;
}

// ==========================================
// DPI QUERY
// ==========================================

struct DpiResult {
    int x = -1;
    int y = -1;

    bool valid() const {
        return x >= 100 && x <= 14000 &&
               y >= 100 && y <= 14000;
    }
};

DpiResult QueryHidDpi(
    HANDLE device,
    USHORT reportLength,
    BYTE transactionId
) {
    HidReportBuffer response;

    if (!QueryHidReport(
            device,
            reportLength,
            transactionId,
            0x04,
            0x85,
            0x07,
            response,
            4,
            20))
        return {};

    DpiResult result;

    result.x =
        (static_cast<int>(response[10]) << 8) |
        response[11];

    result.y =
        (static_cast<int>(response[12]) << 8) |
        response[13];

    if (!result.valid())
        return {};

    return result;
}

// ==========================================
// HID DEVICE CACHE
// ==========================================

std::wstring g_cachedDevicePath;
// Created, used, and closed only by WorkerThread.
HANDLE g_hidDevice = INVALID_HANDLE_VALUE;

USHORT g_cachedReportLength = 0;

BYTE g_batteryTransactionId = 0x1F;
BYTE g_dpiTransactionId = 0x1F;

int g_batteryFailures = 0;
HWND g_hidNotifyWindow = nullptr;
HDEVNOTIFY g_hidNotification = nullptr;
HINSTANCE g_hidNotifyModule = nullptr;
bool g_hidNotifyClassRegistered = false;
constexpr wchar_t HID_NOTIFY_CLASS[] = L"Windhawk_RazerMouseControl_HidNotify";
std::atomic<bool> g_hidArrivalPending{false};
std::atomic<bool> g_hidRemovalPending{false};

bool IsSupportedHidPath(PCWSTR path) {
    if (!path) return false;
    std::wstring folded(path);
    std::transform(folded.begin(), folded.end(), folded.begin(),
        [](wchar_t ch) { return static_cast<wchar_t>(std::towlower(ch)); });
    return folded.find(L"vid_1532&pid_009c") != std::wstring::npos;
}

LRESULT CALLBACK HidNotifyWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_DEVICECHANGE &&
        (wParam == DBT_DEVICEARRIVAL || wParam == DBT_DEVICEREMOVECOMPLETE) && lParam) {
        auto* header = reinterpret_cast<DEV_BROADCAST_HDR*>(lParam);
        if (header->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) {
            auto* device = reinterpret_cast<DEV_BROADCAST_DEVICEINTERFACE_W*>(header);
            const bool arrival = wParam == DBT_DEVICEARRIVAL;
            const bool matches = arrival
                ? IsSupportedHidPath(device->dbcc_name)
                : (!g_cachedDevicePath.empty() &&
                   _wcsicmp(device->dbcc_name, g_cachedDevicePath.c_str()) == 0);
            if (matches) {
                (arrival ? g_hidArrivalPending : g_hidRemovalPending).store(true);
                if (g_wakeEvent) SetEvent(g_wakeEvent);
            }
        }
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void StartHidNotifications() {
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<PCWSTR>(&HidNotifyWindowProc),
                            &g_hidNotifyModule)) {
        Wh_Log(L"Cannot resolve mod module for HID notifications; polling fallback enabled");
        return;
    }
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = HidNotifyWindowProc;
    wc.hInstance = g_hidNotifyModule;
    wc.lpszClassName = HID_NOTIFY_CLASS;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"HID notification window class registration failed: %lu; polling fallback enabled", GetLastError());
        return;
    }
    g_hidNotifyClassRegistered = true;
    g_hidNotifyWindow = CreateWindowExW(0, HID_NOTIFY_CLASS, L"", 0,
        0, 0, 0, 0, HWND_MESSAGE, nullptr, g_hidNotifyModule, nullptr);
    if (!g_hidNotifyWindow) {
        Wh_Log(L"HID notification window creation failed: %lu; polling fallback enabled", GetLastError());
        UnregisterClassW(HID_NOTIFY_CLASS, g_hidNotifyModule);
        g_hidNotifyClassRegistered = false;
        return;
    }
    GUID hidGuid{};
    HidD_GetHidGuid(&hidGuid);
    DEV_BROADCAST_DEVICEINTERFACE_W filter{};
    filter.dbcc_size = sizeof(filter);
    filter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
    filter.dbcc_classguid = hidGuid;
    g_hidNotification = RegisterDeviceNotificationW(
        g_hidNotifyWindow, &filter, DEVICE_NOTIFY_WINDOW_HANDLE);
    if (!g_hidNotification)
        Wh_Log(L"HID device notifications unavailable: %lu; polling fallback enabled", GetLastError());
}

void StopHidNotifications() {
    if (g_hidNotification) {
        UnregisterDeviceNotification(g_hidNotification);
        g_hidNotification = nullptr;
    }
    if (g_hidNotifyWindow) {
        DestroyWindow(g_hidNotifyWindow);
        g_hidNotifyWindow = nullptr;
    }
    if (g_hidNotifyClassRegistered) {
        if (!UnregisterClassW(HID_NOTIFY_CLASS, g_hidNotifyModule))
            Wh_Log(L"HID notification window class cleanup failed: %lu", GetLastError());
        else
            g_hidNotifyClassRegistered = false;
    }
    g_hidNotifyModule = nullptr;
}

void ClearHidCache() {
    if (g_hidDevice != INVALID_HANDLE_VALUE) {
        CloseHandle(g_hidDevice);
        g_hidDevice = INVALID_HANDLE_VALUE;
    }
    g_cachedDevicePath.clear();
    g_cachedReportLength = 0;

    g_batteryTransactionId = 0x1F;
    g_dpiTransactionId = 0x1F;
}

HANDLE OpenHidDevice(PCWSTR path) {
    HANDLE device = CreateFileW(
        path,
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr,
        OPEN_EXISTING,
        0,
        nullptr
    );

    if (device == INVALID_HANDLE_VALUE) {
        device = CreateFileW(
            path,
            0,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            OPEN_EXISTING,
            0,
            nullptr
        );
    }

    return device;
}

// ==========================================
// FIND RAZER HID INTERFACE
// ==========================================

bool FindRazerDevice(int& initialBattery) {
    GUID hidGuid;

    HidD_GetHidGuid(&hidGuid);

    HDEVINFO devices = SetupDiGetClassDevsW(
        &hidGuid,
        nullptr,
        nullptr,
        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE
    );

    if (devices == INVALID_HANDLE_VALUE)
        return false;

    bool found = false;

    for (DWORD index = 0; ; index++) {
        if (WaitForSingleObject(g_stopEvent, 0)
            == WAIT_OBJECT_0)
            break;

        SP_DEVICE_INTERFACE_DATA interfaceData{};

        interfaceData.cbSize =
            sizeof(interfaceData);

        if (!SetupDiEnumDeviceInterfaces(
                devices,
                nullptr,
                &hidGuid,
                index,
                &interfaceData))
            break;

        DWORD requiredSize = 0;

        SetupDiGetDeviceInterfaceDetailW(
            devices,
            &interfaceData,
            nullptr,
            0,
            &requiredSize,
            nullptr
        );

        if (!requiredSize)
            continue;

        std::vector<BYTE> buffer(requiredSize);

        auto detail =
            reinterpret_cast<
                SP_DEVICE_INTERFACE_DETAIL_DATA_W*
            >(buffer.data());

        detail->cbSize = sizeof(*detail);

        if (!SetupDiGetDeviceInterfaceDetailW(
                devices,
                &interfaceData,
                detail,
                requiredSize,
                nullptr,
                nullptr))
            continue;

        std::wstring devicePath = detail->DevicePath;
        std::transform(devicePath.begin(), devicePath.end(), devicePath.begin(),
            [](wchar_t ch) { return static_cast<wchar_t>(std::towlower(ch)); });
        if (devicePath.find(L"vid_1532&pid_009c") == std::wstring::npos)
            continue;

        HANDLE device = OpenHidDevice(detail->DevicePath);

        if (device == INVALID_HANDLE_VALUE)
            continue;

        HIDD_ATTRIBUTES attributes{};

        attributes.Size = sizeof(attributes);

        if (!HidD_GetAttributes(
                device, &attributes) ||
            attributes.VendorID != RAZER_VID ||
            attributes.ProductID != RAZER_PID) {

            CloseHandle(device);
            continue;
        }

        PHIDP_PREPARSED_DATA preparsed = nullptr;
        HIDP_CAPS caps{};

        if (HidD_GetPreparsedData(
                device, &preparsed)) {

            NTSTATUS status =
                HidP_GetCaps(preparsed, &caps);

            HidD_FreePreparsedData(preparsed);

            if (status == HIDP_STATUS_SUCCESS &&
                caps.FeatureReportByteLength >= 91) {

                const BYTE transactionIds[] = {
                    0x1F, 0x3F, 0xFF
                };

                for (BYTE transaction :
                     transactionIds) {

                    int battery = QueryHidBattery(
                        device,
                        caps.FeatureReportByteLength,
                        transaction
                    );

                    if (battery >= 0) {
                        g_cachedDevicePath = detail->DevicePath;
                        g_hidDevice = device;

                        g_cachedReportLength =
                            caps.FeatureReportByteLength;

                        g_batteryTransactionId =
                            transaction;

                        initialBattery = battery;
                        found = true;

                        Wh_Log(
                            L"Razer HID connected: usage=%04X:%04X, feature=%u",
                            caps.UsagePage,
                            caps.Usage,
                            caps.FeatureReportByteLength
                        );

                        break;
                    }
                }
            }
        }

        if (!found)
            CloseHandle(device);

        if (found)
            break;
    }

    SetupDiDestroyDeviceInfoList(devices);

    return found;
}

// ==========================================
// READ BATTERY
// ==========================================

int ReadBattery() {
    if (g_hidDevice != INVALID_HANDLE_VALUE) {
        int battery = QueryHidBattery(
            g_hidDevice, g_cachedReportLength, g_batteryTransactionId);
        if (battery >= 0) {
            g_batteryFailures = 0;
            return battery;
        }
        if (++g_batteryFailures % 5 != 0)
            return -1;
        Wh_Log(L"Cached HID unresponsive; closing handle and rescanning");
        g_batteryDisconnectConfirmed = true;
        ClearHidCache();
    }

    int battery = -1;

    if (FindRazerDevice(battery)) {
        g_batteryFailures = 0;
        return battery;
    }

    return -1;
}

// ==========================================
// READ DPI
// ==========================================

DpiResult ReadDpi() {
    if (g_hidDevice == INVALID_HANDLE_VALUE)
        return {};
    return QueryHidDpi(g_hidDevice, g_cachedReportLength, g_dpiTransactionId);
}

// Read stored stage table (04/86, VARSTORE, 38-byte payload).
// Format reference: OpenRazer razermouse_driver.c, uncoil protocol docs.
// This UI deliberately accepts only linked X/Y stages; it will never overwrite
// an asymmetric or ambiguous hardware table with scalar values.
StageSnapshot QueryStageTable(HANDLE device) {
    BYTE args[38] = {1};
    HidReportBuffer response;
    if (!QueryHidReport(device,g_cachedReportLength,0x1F,0x04,0x86,0x26,
                        response,2,30,args)) return {};
    const int count=response[11], active=response[10];
    if (response[9]!=1 || count<1 || count>5 || active>count ||
        response[6]<3+count*7) return {};
    StageSnapshot result;
    result.active=active;
    // Firmware may report zero- or one-based record indices. Require sequential.
    const int firstIndex=response[12];
    if (firstIndex!=0 && firstIndex!=1) return {};
    result.firstIndex = firstIndex;
    for (int i=0;i<count;++i) {
        const int offset=12+i*7;
        int x=(response[offset+1]<<8)|response[offset+2];
        int y=(response[offset+3]<<8)|response[offset+4];
        if (response[offset]!=firstIndex+i || x!=y || x<100 || x>14000 ||
            std::find(result.values.begin(),result.values.end(),x)!=result.values.end()) return {};
        result.values.push_back(x);
        result.recordTail[i] = {response[offset+5], response[offset+6]};
    }
    result.hardware=true;
    return result;
}
StageSnapshot ReadStageTable() {
    if (g_hidDevice==INVALID_HANDLE_VALUE) return {};
    return QueryStageTable(g_hidDevice);
}
// Explicit, single stored-table write, never triggered by saving Windhawk settings.
// Retain the current number of stages and active stage; verify complete readback.
StageSnapshot WriteStageTable(const StageEdit& edit, bool& verified) {
    verified=false;
    if (edit.before.empty() || edit.before.size()!=edit.after.size() ||
        edit.after.size()>5 || g_hidDevice==INVALID_HANDLE_VALUE) return {};
    std::vector<int> unique;
    for (int dpi:edit.after) {
        if (dpi<100 || dpi>14000 || std::find(unique.begin(),unique.end(),dpi)!=unique.end()) return {};
        unique.push_back(dpi);
    }
    HANDLE device=g_hidDevice;
    if (device==INVALID_HANDLE_VALUE) return {};
    auto before=QueryStageTable(device);
    if (!before.hardware || before.values!=edit.before || before.active<1) return before;
    if (before.values==edit.after) { verified=true; return before; }
    BYTE args[38]={1,static_cast<BYTE>(before.active),static_cast<BYTE>(edit.after.size())};
    for (size_t i=0;i<edit.after.size();++i) {
        const int dpi=edit.after[i]; const size_t offset=3+i*7;
        args[offset]=static_cast<BYTE>(before.firstIndex+i);
        args[offset+1]=args[offset+3]=static_cast<BYTE>(dpi>>8);
        args[offset+2]=args[offset+4]=static_cast<BYTE>(dpi);
        args[offset+5]=before.recordTail[i][0];
        args[offset+6]=before.recordTail[i][1];
    }
    HidReportBuffer response;
    bool ack=QueryHidReport(device,g_cachedReportLength,0x1F,0x04,0x06,0x26,response,3,50,args);
    if (WaitForSingleObject(g_stopEvent,80)==WAIT_OBJECT_0) return {};
    auto actual=QueryStageTable(device);
    verified=actual.hardware && actual.values==edit.after && actual.active==before.active;
    Wh_Log(L"Stage table write: ACK=%d, verified=%d",ack,verified);
    return actual;
}

// ==========================================
// HARDWARE POLLING RATE (DeathAdder V2 X HyperSpeed, USB 1532:009C)
// OpenRazer protocol: transaction 1F, class 00, GET 85 / SET 05,
// payload length 1; identifiers are reporting intervals in milliseconds.
// No SET during initialization, polling, settings save or reconnect.
constexpr std::array<int,3> kPollRates{125,500,1000};
constexpr BYTE EncodePollRate(int hz) {
    return hz == 125 ? 8 : hz == 500 ? 2 : hz == 1000 ? 1 : 0;
}
constexpr int DecodePollRate(BYTE code) {
    return code == 8 ? 125 : code == 2 ? 500 : code == 1 ? 1000 : 0;
}
int QueryPollRate(HANDLE device) {
    HidReportBuffer response;
    if (!QueryHidReport(device,g_cachedReportLength,0x1F,0x00,0x85,0x01,
                        response,2,30) || response[6]!=1) return 0;
    return DecodePollRate(response[9]);
}
int ReadPollRate() {
    if (g_hidDevice==INVALID_HANDLE_VALUE) return 0;
    return QueryPollRate(g_hidDevice);
}
int WriteAndVerifyPollRate(int hz, bool& verified) {
    verified=false;
    BYTE arg=EncodePollRate(hz);
    if (!arg || g_hidDevice==INVALID_HANDLE_VALUE || g_unloading) return 0;
    HANDLE device=g_hidDevice;
    // Refuse to write unless the exact protocol has produced a known rate.
    const int before=QueryPollRate(device);
    if (!before || g_unloading) return before;
    if (before==hz) { verified=true; return before; }
    HidReportBuffer response;
    const bool ack=QueryHidReport(device,g_cachedReportLength,0x1F,0x00,0x05,0x01,
                                  response,3,40,&arg);
    int actual=0;
    for (int i=0;i<3 && !g_unloading;++i) {
        if (WaitForSingleObject(g_stopEvent,50)==WAIT_OBJECT_0) break;
        int sample=QueryPollRate(device);
        if (sample) actual=sample;
        if (sample==hz) { verified=true; break; }
    }
    Wh_Log(L"Polling rate request: %d Hz, ACK=%d, actual=%d, verified=%d",hz,ack,actual,verified);
    return actual;
}

// ==========================================
// SET DPI (volatile store, single write, readback)
// ==========================================
DpiResult WriteAndVerifyDpi(int dpi, bool& verified) {
    verified = false;
    if (dpi < 100 || dpi > 14000 || g_hidDevice == INVALID_HANDLE_VALUE) return {};
    HANDLE device = g_hidDevice;
    BYTE args[7] = {0, static_cast<BYTE>(dpi >> 8), static_cast<BYTE>(dpi),
                     static_cast<BYTE>(dpi >> 8), static_cast<BYTE>(dpi), 0, 0};
    HidReportBuffer response;
    // Never retry a SET request. Poll its reply, then independently read DPI.
    bool ack = QueryHidReport(device, g_cachedReportLength, g_dpiTransactionId,
                             0x04, 0x05, 0x07, response, 6, 60, args);
    DpiResult actual, previous;
    for (int i = 0; i < 5 && !g_unloading; ++i) {
        if (WaitForSingleObject(g_stopEvent, 60) == WAIT_OBJECT_0) break;
        auto sample = QueryHidDpi(device, g_cachedReportLength, g_dpiTransactionId);
        if (!sample.valid()) { previous = {}; continue; }
        if (previous.valid() && previous.x == sample.x && previous.y == sample.y) {
            actual = sample;
            if (sample.x == dpi && sample.y == dpi) {
                verified = true;
                break;
            }
        } else {
            actual = {};
        }
        previous = sample;
    }
    Wh_Log(L"DPI request: %d, ACK=%d, actual=%d/%d, verified=%d", dpi, ack, actual.x, actual.y, verified);
    return actual;
}

// ==========================================
// OSD COLOR AND TEXT
// ==========================================

COLORREF FixedAccentColor(int selection) {
    switch (selection) {
        case 1:
            return RGB(255, 255, 255);

        case 2:
            return RGB(65, 155, 255);

        case 3:
            return RGB(255, 70, 70);

        case 4:
            return RGB(255, 153, 51);

        case 5:
            return RGB(255, 193, 7);

        case 6:
            return RGB(255, 225, 75);

        case 7:
            return RGB(180, 132, 255);

        case 8:
            return RGB(255, 133, 190);

        case 9:
            return RGB(236, 102, 220);

        case 10:
            return RGB(70, 215, 255);

        case 11:
            return RGB(46, 200, 185);

        case 12:
            return RGB(135, 235, 174);

        case 13:
            return RGB(200, 185, 255);

        default:
            return RGB(105, 230, 61);
    }
}

COLORREF GetOSDAccentColor() {
    return g_resolvedAccent.load();
}

// WCAG relative luminance: choose the better contrast of pure black/white.
Color AccentTextColor(Color accent) {
    auto linear = [](uint8_t channel) {
        double v = channel / 255.0;
        return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
    };
    const double luminance = 0.2126 * linear(accent.R) +
        0.7152 * linear(accent.G) + 0.0722 * linear(accent.B);
    return luminance >= 0.1791287847 ? Color{255,0,0,0} : Color{255,255,255,255};
}

// Worker-owned subscription. The event can arrive on a system thread, so
// the callback only marks the color dirty. The existing worker loop then
// reads UISettings and updates its own OSD and the taskbar UI via its normal
// dispatch path. No XAML access, HID traffic or extra timer from the callback.
struct SystemAccentWatcher {
    using UISettings = Windows::UI::ViewManagement::UISettings;
    UISettings settings{nullptr};
    UISettings::ColorValuesChanged_revoker revoker{};

    void Stop() noexcept {
        revoker.revoke();
        settings = nullptr;
        g_systemAccentDirty.store(false);
    }

    void Configure(bool available) {
        Stop();
        if (g_settings.dpiOSDColor != 14 || !available) return;
        try {
            settings = UISettings();
        } catch (...) {
            Wh_Log(L"System accent unavailable; using Razer green");
            return;
        }
        try {
            revoker = settings.ColorValuesChanged(auto_revoke,
                [](UISettings const&, IInspectable const&) noexcept {
                    if (!g_unloading.load()) g_systemAccentDirty.store(true);
                });
        } catch (...) {
            Wh_Log(L"System accent change subscription unavailable");
        }
    }

    bool Refresh() {
        COLORREF resolved = FixedAccentColor(g_settings.dpiOSDColor);
        if (g_settings.dpiOSDColor == 14 && settings) {
            try {
                auto color = settings.GetColorValue(Windows::UI::ViewManagement::UIColorType::Accent);
                resolved = RGB(color.R, color.G, color.B);
            } catch (...) {
                // Preserve the last confirmed color if a transition briefly
                // makes UISettings unavailable. Startup defaults to green.
                resolved = GetOSDAccentColor();
            }
        }
        return g_resolvedAccent.exchange(resolved) != resolved;
    }
};

std::wstring FormatDpi(int x, int y) {
    if (x < 0 || y < 0)
        return L"Unknown";

    if (x == y)
        return std::to_wstring(x) + L" DPI";

    return
        std::to_wstring(x) +
        L" / " +
        std::to_wstring(y) +
        L" DPI";
}

// ==========================================
// SMOOTH OSD MOUSE ICON
// ==========================================

void DrawOSDMouseIcon(
    Gdiplus::Graphics& graphics,
    float centerX,
    float top,
    float scale,
    COLORREF accent
) {
    if (!g_gdiplusToken)
        return;

    graphics.SetSmoothingMode(
        Gdiplus::SmoothingModeAntiAlias
    );

    graphics.SetPixelOffsetMode(
        Gdiplus::PixelOffsetModeHighQuality
    );

    Gdiplus::Color color(
        255,
        GetRValue(accent),
        GetGValue(accent),
        GetBValue(accent)
    );

    Gdiplus::Pen pen(
        color, 1.65f * scale
    );

    pen.SetLineJoin(
        Gdiplus::LineJoinRound
    );

    pen.SetStartCap(
        Gdiplus::LineCapRound
    );

    pen.SetEndCap(
        Gdiplus::LineCapRound
    );

    float width = 23.0f * scale;
    float height = 32.0f * scale;

    float x = centerX - width / 2.0f;
    float y = top;

    float d = 19.0f * scale;

    Gdiplus::GraphicsPath body;

    body.AddArc(
        x, y, d, d, 180.0f, 90.0f
    );

    body.AddArc(
        x + width - d, y,
        d, d, 270.0f, 90.0f
    );

    body.AddArc(
        x + width - d,
        y + height - d,
        d, d, 0.0f, 90.0f
    );

    body.AddArc(
        x, y + height - d,
        d, d, 90.0f, 90.0f
    );

    body.CloseFigure();

    graphics.DrawPath(&pen, &body);

    float separatorY =
        y + 14.0f * scale;

    graphics.DrawLine(
        &pen,
        x + 1.0f * scale,
        separatorY,
        x + width - 1.0f * scale,
        separatorY
    );

    graphics.DrawLine(
        &pen,
        centerX,
        y,
        centerX,
        y + 3.0f * scale
    );

    float wheelW = 4.5f * scale;
    float wheelH = 8.5f * scale;

    float wheelX =
        centerX - wheelW / 2.0f;

    float wheelY =
        y + 3.5f * scale;

    Gdiplus::GraphicsPath wheel;

    wheel.AddArc(
        wheelX,
        wheelY,
        wheelW,
        wheelW,
        180.0f,
        180.0f
    );

    wheel.AddArc(
        wheelX,
        wheelY + wheelH - wheelW,
        wheelW,
        wheelW,
        0.0f,
        180.0f
    );

    wheel.CloseFigure();

    graphics.DrawPath(&pen, &wheel);

    graphics.DrawLine(
        &pen,
        centerX,
        wheelY + wheelH,
        centerX,
        separatorY
    );
}

// ==========================================
// OSD DRAWING
// ==========================================

COLORREF BatteryDisplayColor(int battery, bool lightBackground = false,
                             const std::wstring& mode = g_settings.batteryColorMode) {
    if (battery >= 0) {
        if (mode == L"green") return RGB(105,230,61);
        if (mode != L"white") {
            if (battery <= 15) return RGB(255,69,69);
            if (battery <= 25) return RGB(255,173,66);
        }
    }
    return lightBackground ? RGB(30,30,30) : RGB(255,255,255);
}

// The backdrop is a non-layered compositor window. The foreground is an
// independent premultiplied-alpha surface, never a color-keyed GDI bitmap.
// This keeps glyphs crisp and does not apply the tint to text or icons.
struct OsdAccentPolicy { int state; int flags; DWORD gradientColor; int animationId; };
struct OsdCompositionData { int attribute; void* data; SIZE_T size; };
using OsdSetComposition = BOOL (WINAPI*)(HWND, OsdCompositionData*);

struct MouseTheme {
    COLORREF background;
    bool glass;
    bool light;
    double luminosity;
    BYTE osdLuminosityAlpha;
};

MouseTheme GetMouseTheme(const std::wstring& theme) {
    // Glass tint stays at 1%. Distinguish the presets by their luminosity
    // rather than by a heavy opaque tint. Keep Tinted Glass close to 0.8.3.
    if (theme == L"tinted")  return {RGB(12,12,12),true,false,0.15,16};
    if (theme == L"acrylic") return {RGB(32,32,35),true,false,0.65,40};
    if (theme == L"fluent")  return {RGB(32,32,35),false,false,0.0,0};
    if (theme == L"light")   return {RGB(247,247,247),false,true,0.0,0};
    if (theme == L"oled")    return {RGB(0,0,0),false,false,0.0,0};
    if (theme == L"black")   return {RGB(23,23,23),false,false,0.0,0};
    if (theme == L"gray")    return {RGB(48,48,48),false,false,0.0,0};
    return {RGB(12,12,12),true,false,0.15,16};
}

bool IsGlassTheme(const std::wstring& theme) { return GetMouseTheme(theme).glass; }
constexpr int OSD_CORNER_RADIUS_DIP = 16;

LRESULT CALLBACK OSDBackdropProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hwnd,&ps);
            EndPaint(hwnd,&ps);
            return 0;
        }
        case WM_NCHITTEST: return HTTRANSPARENT;
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}

void DisableOSDTransitions(HWND hwnd) {
    const BOOL disabled = TRUE;
    // DWMWA_TRANSITIONS_FORCEDISABLED (3). No system fade/slide either.
    DwmSetWindowAttribute(hwnd, 3, &disabled, sizeof(disabled));
}

bool ConfigureOSDBackdrop(const std::wstring& theme, int width, int height) {
    if (!IsGlassTheme(theme)) return false;
    BOOL composition = FALSE;
    if (FAILED(DwmIsCompositionEnabled(&composition)) || !composition) return false;
    if (!g_osdBackdropClassRegistered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc); wc.lpfnWndProc = OSDBackdropProc;
        wc.hInstance = g_osdInstance; wc.lpszClassName = OSD_BACKDROP_CLASS;
        // No STATIC control, class brush, or nonclient frame to paint black.
        if (!RegisterClassExW(&wc)) {
            Wh_Log(L"OSD backdrop class registration failed: %lu", GetLastError());
            return false;
        }
        g_osdBackdropClassRegistered = true;
    }
    if (!g_osdBackdrop) {
        g_osdBackdrop = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST | WS_EX_TRANSPARENT,
            OSD_BACKDROP_CLASS, L"", WS_POPUP | WS_DISABLED, 0,0,width,height,
            nullptr,nullptr,g_osdInstance,nullptr);
    }
    if (!g_osdBackdrop) return false;
    // Apply the material only when it actually changes, not for each DPI value.
    if (g_osdBackdropTheme == theme) return true;
    DisableOSDTransitions(g_osdBackdrop);
    // Keep the glass HWND rectangular and frameless. A region or native
    // frame can conflict with the undocumented Acrylic accent compositor.
    const DWORD noBorder = 0xFFFFFFFE;
    const DWORD noRound = 1;
    DwmSetWindowAttribute(g_osdBackdrop,34,&noBorder,sizeof(noBorder));
    DwmSetWindowAttribute(g_osdBackdrop,33,&noRound,sizeof(noRound));

    auto user32 = GetModuleHandleW(L"user32.dll");
    auto setComposition = user32 ? reinterpret_cast<OsdSetComposition>(
        GetProcAddress(user32,"SetWindowCompositionAttribute")) : nullptr;
    if (!setComposition) return false;
    COLORREF bg = GetMouseTheme(theme).background;
    // ACCENT_ENABLE_ACRYLICBLURBEHIND, modern acrylic recipe on Windows 11.
    // The alpha byte must be nonzero for the material to remain visible.
    DWORD abgr = (static_cast<DWORD>(std::max(1,(GLASS_TINT_PERCENT*255+50)/100))<<24) | bg;
    OsdAccentPolicy policy{4,2,abgr,0};
    OsdCompositionData data{19,&policy,sizeof(policy)};
    if (!setComposition(g_osdBackdrop,&data)) {
        g_osdBackdropTheme.clear();
        return false;
    }
    g_osdBackdropTheme = theme;
    return true;
}

// Keep layout dimensions and rendering in agreement. All values are DIP.
int OSDContentHeight() {
    const auto& layout = g_settings.osdLayout;
    const bool stages = g_settings.osdShowStages && !GetStageSnapshot().values.empty();
    int height = 22 + (g_settings.osdShowName ? 23 : 0) + (g_settings.osdShowMouse ? 37 : 0);
    if (layout == L"compact") {
        height += 32;
        if (stages) height += 12 + (g_settings.osdShowStageText ? 15 : 0);
    } else if (layout == L"fluent") {
        height += 19 + 35;
        if (stages) height += 14;
        if ((stages && g_settings.osdShowStageText) || g_settings.osdShowBattery) height += 22;
    } else if (layout == L"minimal") {
        height += 54;
        if (stages) height += 12 + (g_settings.osdShowStageText ? 15 : 0);
        if (g_settings.osdShowBattery) height += 22;
    } else {
        height += 35;
        if (stages) height += g_settings.osdShowStageText ? 27 : 12;
        if (g_settings.osdShowBattery) height += 22;
    }
    return height;
}

int OSDContentWidth(int dpiX, int dpiY) {
    const auto& layout = g_settings.osdLayout;
    const bool split = dpiX != dpiY;
    int width = split ? 250 : 182;
    if (layout == L"compact") width = split ? 330 : (g_settings.osdShowBattery ? 232 : 182);
    else if (layout == L"fluent") width = split ? 270 : 220;
    else if (layout == L"minimal") width = split ? 250 : 160;
    if (g_settings.osdShowName) width = std::max(width,204);
    return width;
}

void OsdRoundPath(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float radius) {
    float d = std::min(radius*2,std::min(w,h));
    if (d < 1.0f) { path.AddRectangle(Gdiplus::RectF(x,y,w,h)); return; }
    path.AddArc(x,y,d,d,180.0f,90.0f);
    path.AddArc(x+w-d,y,d,d,270.0f,90.0f);
    path.AddArc(x+w-d,y+h-d,d,d,0.0f,90.0f);
    path.AddArc(x,y+h-d,d,d,90.0f,90.0f);
    path.CloseFigure();
}

Gdiplus::Color OsdColor(COLORREF c, BYTE alpha = 255) {
    return Gdiplus::Color(alpha,GetRValue(c),GetGValue(c),GetBValue(c));
}

// Keep the DIB and its memory DC for successive frames of the same size.
// This object is accessed only by the worker thread and explicitly released
// before GDI+ shutdown.
struct OsdRenderBuffer {
    HDC dc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ original = nullptr;
    void* pixels = nullptr;
    int width = 0, height = 0;

    void Reset() {
        if (dc && original) SelectObject(dc, original);
        if (dib) DeleteObject(dib);
        if (dc) DeleteDC(dc);
        dc = nullptr; dib = nullptr; original = nullptr; pixels = nullptr;
        width = height = 0;
    }

    bool Ensure(int w, int h) {
        if (dc && dib && pixels && width == w && height == h) return true;
        Reset();
        dc = CreateCompatibleDC(nullptr);
        if (!dc) return false;
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        dib = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
        if (!dib || !pixels) { Reset(); return false; }
        HGDIOBJ old = SelectObject(dc, dib);
        if (!old || old == HGDI_ERROR) { Reset(); return false; }
        original = old;
        width = w; height = h;
        return true;
    }
};
OsdRenderBuffer g_osdBuffer;

bool RenderOSD() {
    const int width = g_osdPixelWidth, height = g_osdPixelHeight;
    if (!g_osdWindow || !g_gdiplusToken || width <= 0 || height <= 0) return false;
    if (!g_osdBuffer.Ensure(width, height)) return false;
    HDC dc = g_osdBuffer.dc;
    void* pixels = g_osdBuffer.pixels;
    ZeroMemory(pixels,static_cast<size_t>(width)*height*4);
    {
        // Draw into the DIB itself using premultiplied alpha; do not mix GDI
        // operations (which can zero the alpha channel) with this surface.
        Gdiplus::Bitmap bitmap(width,height,width*4,PixelFormat32bppPARGB,static_cast<BYTE*>(pixels));
        Gdiplus::Graphics graphics(&bitmap);
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        const auto& theme = g_osdResolvedTheme;
        const auto material = GetMouseTheme(theme);
        const bool light = material.light;
        const COLORREF fg = light ? RGB(22,22,22) : RGB(255,255,255);
        const COLORREF accent = GetOSDAccentColor();
        const double scale = g_osdDrawScale;
        auto sc = [scale](float value) { return static_cast<float>(value*scale); };
        auto roundFill = [&](float x,float y,float w,float h,float r,Gdiplus::Color color) {
            if (w <= 0 || h <= 0) return;
            Gdiplus::GraphicsPath path;
            OsdRoundPath(path,x,y,w,h,r);
            Gdiplus::SolidBrush brush(color); graphics.FillPath(&brush,&path);
        };
        // A glass backdrop is rectangular, so the very light luminosity
        // adjustment must cover exactly the same rectangle. Never paint a
        // rounded dark card over a rectangular blur window. Solid themes
        // instead use their antialiased per-pixel alpha shape directly.
        if (g_osdGlassActive) {
            if (material.osdLuminosityAlpha) {
                Gdiplus::SolidBrush shade(OsdColor(RGB(0,0,0),material.osdLuminosityAlpha));
                graphics.FillRectangle(&shade,0,0,width,height);
            }
        } else {
            roundFill(0,0,static_cast<float>(width),static_cast<float>(height),
                sc(OSD_CORNER_RADIUS_DIP),OsdColor(material.background));
        }
        Gdiplus::FontFamily preferred(L"Segoe UI Variable");
        Gdiplus::FontFamily fallback(L"Segoe UI");
        const Gdiplus::FontFamily* family = preferred.GetLastStatus() == Gdiplus::Ok ? &preferred : &fallback;
        Gdiplus::StringFormat center;
        center.SetAlignment(Gdiplus::StringAlignmentCenter);
        center.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        center.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
        auto textLine = [&](const std::wstring& value,float y,float h,float sz,bool bold,COLORREF color) {
            Gdiplus::Font font(family,sc(sz),bold?Gdiplus::FontStyleBold:Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);
            Gdiplus::SolidBrush brush(OsdColor(color));
            Gdiplus::RectF rect(sc(7),sc(y),width-sc(14),sc(h));
            graphics.DrawString(value.c_str(),-1,&font,rect,&center,&brush);
        };
        const auto& layout = g_settings.osdLayout;
        const bool compact = layout == L"compact", fluent = layout == L"fluent", minimal = layout == L"minimal";
        const auto snapshot=GetStageSnapshot();
        const bool stages = g_settings.osdShowStages && !snapshot.values.empty();
        const int dpiX=g_dpiX.load(),dpiY=g_dpiY.load();
        const int count=static_cast<int>(snapshot.values.size());
        int active=MatchingStage(snapshot,dpiX,dpiY);
        auto stageText = [&]() -> std::wstring {
            return active>=0 ? L"Stage "+std::to_wstring(active+1)+L" / "+std::to_wstring(count) : L"Stage unknown";
        };
        auto textIn = [&](const std::wstring& value,float left,float top,float w,float h,float sz,bool bold,COLORREF color,bool alignLeft) {
            Gdiplus::Font font(family,sc(sz),bold?Gdiplus::FontStyleBold:Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);
            Gdiplus::SolidBrush brush(OsdColor(color));
            Gdiplus::StringFormat fmt;
            fmt.SetAlignment(alignLeft?Gdiplus::StringAlignmentNear:Gdiplus::StringAlignmentCenter);
            fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
            graphics.DrawString(value.c_str(),-1,&font,Gdiplus::RectF(sc(left),sc(top),sc(w),sc(h)),&fmt,&brush);
        };
        const float logicalWidth=static_cast<float>(width/scale);
        auto batteryAt = [&](float cx,float cy,bool rightAlign) {
            const int battery=g_battery.load();
            auto c=OsdColor(BatteryDisplayColor(battery,light));
            std::wstring label=battery>=0?std::to_wstring(battery)+L"%":L"--";
            Gdiplus::Font font(family,sc(11),Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);
            Gdiplus::SolidBrush brush(c);
            Gdiplus::RectF measured{};
            auto typographic=Gdiplus::StringFormat::GenericTypographic();
            graphics.MeasureString(label.c_str(),-1,&font,Gdiplus::PointF(0,0),typographic,&measured);
            float bw=sc(17),bh=sc(9),cap=sc(2),gap=sc(5);
            float total=bw+cap+gap+measured.Width;
            float x=sc(cx)-(rightAlign?total:total/2), by=sc(cy)-bh/2;
            Gdiplus::GraphicsPath outline; OsdRoundPath(outline,x,by,bw,bh,sc(2));
            Gdiplus::Pen pen(c,sc(1)); graphics.DrawPath(&pen,&outline);
            roundFill(x+bw+sc(1),by+bh/3,cap,bh/3,sc(0.7f),c);
            float fill=std::max(0.0f,(bw-sc(4))*std::clamp(battery,0,100)/100.0f);
            roundFill(x+sc(2),by+sc(2),fill,bh-sc(4),sc(1),c);
            graphics.DrawString(label.c_str(),-1,&font,Gdiplus::PointF(x+bw+cap+gap,sc(cy)-measured.Height/2),typographic,&brush);
        };
        auto numberAndUnit = [&](float top,float centerX) {
            if (dpiX == dpiY && dpiX > 0) {
                Gdiplus::Font number(family,sc(28),Gdiplus::FontStyleBold,Gdiplus::UnitPixel);
                Gdiplus::Font unit(family,sc(15),Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);
                Gdiplus::SolidBrush brush(OsdColor(fg));
                const auto digits = std::to_wstring(dpiX);
                Gdiplus::RectF n{}, u{};
                Gdiplus::PointF origin(0,0);
                auto typographic = Gdiplus::StringFormat::GenericTypographic();
                graphics.MeasureString(digits.c_str(),-1,&number,origin,typographic,&n);
                graphics.MeasureString(L"DPI",-1,&unit,origin,typographic,&u);
                float start=sc(centerX)-(n.Width+u.Width+sc(5))/2;
                graphics.DrawString(digits.c_str(),-1,&number,Gdiplus::PointF(start,sc(top)),typographic,&brush);
                graphics.DrawString(L"DPI",-1,&unit,Gdiplus::PointF(start+n.Width+sc(5),sc(top+11)),typographic,&brush);
            } else textLine(FormatDpi(dpiX,dpiY),top,35,22,true,fg);
        };
        auto stageBars = [&](float top,bool fullWidth,bool dots) {
            if (!stages) return;
            float gap=sc(dots?7:4), bh=sc(dots?5:3.5f);
            float bw=dots?bh:(fullWidth?(width-sc(28)-(count-1)*gap)/count:sc(20));
            float start=(width-(count*bw+(count-1)*gap))/2;
            for(int i=0;i<count;++i) roundFill(start+i*(bw+gap),sc(top+3),bw,bh,bh/2,
                i==active?OsdColor(accent):OsdColor(fg,60));
        };
        if (g_lowBatteryOSDActive) {
            textLine(L"Low battery", 10, 23, 15, true, fg);
            textLine(L"DeathAdder V2 X HyperSpeed", 35, 20, 11, false, fg);
            const COLORREF warning = BatteryDisplayColor(g_lowBatteryOSDValue, light);
            textLine(std::to_wstring(g_lowBatteryOSDValue) + L"%", 55, 40, 30, true, warning);
            textLine(L"Replace your mouse battery soon.", 98, 18, 10, false, fg);
        } else {
        float y = 11;
        if (g_settings.osdShowName) { textLine(L"DeathAdder V2 X",y,19,12,false,fg); y+=23; }
        if (g_settings.osdShowMouse) { DrawOSDMouseIcon(graphics,width/2.0f,sc(y),static_cast<float>(scale),accent); y+=37; }
        if (compact) {
            if (g_settings.osdShowBattery) {
                textIn(FormatDpi(dpiX,dpiY),14,y,logicalWidth-88,32,dpiX==dpiY?22:18,true,fg,true);
                batteryAt(logicalWidth-14,y+16,true);
            } else numberAndUnit(y,logicalWidth/2);
            y+=32;
        } else if (fluent) {
            textIn(L"Mouse sensitivity",14,y,logicalWidth-28,19,12,false,fg,true); y+=19;
            textIn(FormatDpi(dpiX,dpiY),14,y,logicalWidth-28,35,dpiX==dpiY?27:22,true,fg,true); y+=35;
            if (stages) {
                const float track=width-sc(28), bh=sc(5);
                roundFill(sc(14),sc(y+4),track,bh,bh/2,OsdColor(fg,50));
                if (active>=0) roundFill(sc(14),sc(y+4),track*(active+1)/count,bh,bh/2,OsdColor(accent));
                y+=14;
            }
            if (stages && g_settings.osdShowStageText)
                textIn(stageText(),14,y,logicalWidth-(g_settings.osdShowBattery?88:28),22,10,false,fg,true);
            if (g_settings.osdShowBattery) batteryAt(logicalWidth-14,y+11,true);
        } else if (minimal) {
            if (dpiX==dpiY && dpiX>0) textLine(std::to_wstring(dpiX),y,36,32,true,fg);
            else textLine(std::to_wstring(dpiX)+L" × "+std::to_wstring(dpiY),y,36,22,true,fg);
            textLine(L"DPI",y+36,18,11,false,fg); y+=54;
        } else {
            numberAndUnit(y,logicalWidth/2); y+=35;
        }
        if (!fluent) {
            if (stages) {
                stageBars(y,compact,minimal); y+=12;
                if (g_settings.osdShowStageText) { textLine(stageText(),y,15,10,false,fg); y+=15; }
            }
            if (g_settings.osdShowBattery && !compact) batteryAt(logicalWidth/2,y+11,false);
        }
        }
        graphics.Flush(Gdiplus::FlushIntentionSync);
    }
    POINT dst{g_osdRenderX,g_osdRenderY}, src{0,0};
    SIZE size{width,height};
    BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};
    BOOL ok=UpdateLayeredWindow(g_osdWindow,nullptr,&dst,&size,dc,&src,0,&blend,ULW_ALPHA);
    DWORD error=ok ? ERROR_SUCCESS : GetLastError();
    if (!ok) Wh_Log(L"OSD UpdateLayeredWindow failed: %lu",error);
    return ok != FALSE;
}

// ==========================================
// OSD WINDOW PROCEDURE
// ==========================================

void HideOSDSurfaces() {
    if (g_osdWindow) ShowWindow(g_osdWindow, SW_HIDE);
    if (g_osdBackdrop) ShowWindow(g_osdBackdrop, SW_HIDE);
}

LRESULT CALLBACK OSDWindowProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT ps{}; BeginPaint(hwnd,&ps); EndPaint(hwnd,&ps);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_NCHITTEST:
            return HTTRANSPARENT;

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_TIMER:
            if (wParam == 1) {
                if (g_osdHideAt &&
                    GetTickCount64() >= g_osdHideAt) {

                    KillTimer(hwnd, 1);
                    HideOSDSurfaces();

                    g_osdHideAt = 0;
                    g_lowBatteryOSDActive = false;
                    g_lowBatteryOSDValue = -1;
                }

                return 0;
            }

            break;

        case WM_CLOSE:

            KillTimer(hwnd, 1);
            HideOSDSurfaces();

            g_osdHideAt = 0;
            g_lowBatteryOSDActive = false;
            g_lowBatteryOSDValue = -1;

            return 0;
    }

    return DefWindowProcW(
        hwnd, message, wParam, lParam
    );
}

// ==========================================
// CREATE OSD
// ==========================================

bool CreateOSDWindow() {
    if (g_osdWindow && IsWindow(g_osdWindow))
        return true;

    if (!g_osdInstance && !GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<PCWSTR>(&OSDWindowProc), &g_osdInstance)) {
        Wh_Log(L"Cannot resolve mod module for OSD classes: %lu", GetLastError());
        return false;
    }

    if (!g_osdClassRegistered) {
        WNDCLASSEXW windowClass{};

        windowClass.cbSize =
            sizeof(windowClass);

        windowClass.lpfnWndProc =
            OSDWindowProc;

        windowClass.hInstance =
            g_osdInstance;

        windowClass.lpszClassName =
            OSD_CLASS_NAME;

        windowClass.hCursor =
            LoadCursorW(nullptr, IDC_ARROW);

        ATOM result = RegisterClassExW(&windowClass);

        if (!result) {

            Wh_Log(
                L"OSD class registration failed: %lu",
                GetLastError()
            );

            return false;
        }

        g_osdClassRegistered = true;
    }

    g_osdWindow = CreateWindowExW(
        WS_EX_TOPMOST |
        WS_EX_TOOLWINDOW |
        WS_EX_NOACTIVATE |
        WS_EX_LAYERED |
        WS_EX_TRANSPARENT,
        OSD_CLASS_NAME,
        L"Razer DPI OSD",
        WS_POPUP,
        0, 0,
        OSD_WIDTH,
        OSD_HEIGHT,
        nullptr,
        nullptr,
        g_osdInstance,
        nullptr
    );

    if (!g_osdWindow) {
        Wh_Log(
            L"OSD creation failed: %lu",
            GetLastError()
        );

        return false;
    }

    DisableOSDTransitions(g_osdWindow);
    return true;
}

// ==========================================
// SHOW DPI OSD
// ==========================================

UINT GetEffectiveMonitorDpi(HMONITOR monitor) {
    UINT dpiX = 0, dpiY = 0;
    // MDT_EFFECTIVE_DPI is zero. This returns the effective DPI for the
    // monitor containing the cursor, regardless of which taskbar owns it.
    if (SUCCEEDED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) && dpiX)
        return dpiX;
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (taskbar && MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST) == monitor) {
        UINT taskbarDpi = GetDpiForWindow(taskbar);
        if (taskbarDpi) return taskbarDpi;
    }
    return 96;
}

void ShowDpiOSD(int x, int y) {
    if (!g_settings.dpiOSD || g_unloading)
        return;

    if (!CreateOSDWindow())
        return;

    // The latest validated DPI has already been published by ProcessDpiResult.
    if (x != g_dpiX.load() || y != g_dpiY.load()) return;

    POINT cursor{};
    GetCursorPos(&cursor);

    HMONITOR monitor =
        MonitorFromPoint(
            cursor, MONITOR_DEFAULTTONEAREST
        );

    MONITORINFO monitorInfo{};

    monitorInfo.cbSize =
        sizeof(monitorInfo);

    if (!GetMonitorInfoW(monitor, &monitorInfo))
        return;

    const UINT dpi = GetEffectiveMonitorDpi(monitor);

    double scale =
        dpi / 96.0 *
        g_settings.dpiOSDScale / 100.0;

    g_osdDrawScale = scale;
    int autoWidth = OSDContentWidth(x,y);
    int width = static_cast<int>(autoWidth*scale);
    int height = static_cast<int>(OSDContentHeight()*scale);

    int margin =
        static_cast<int>(24 * scale);

    RECT work = monitorInfo.rcWork;

    int left =
        work.left +
        (work.right - work.left - width) / 2;

    int top =
        work.bottom - height - margin;

    switch (g_settings.dpiOSDPosition) {
        case 1:
            top = work.top + margin;
            break;

        case 2:
            left = work.right - width - margin;
            break;

        case 3:
            left = work.right - width - margin;
            top = work.top + margin;
            break;

        case 4:
            top =
                work.top +
                (work.bottom - work.top - height) / 2;

            break;
    }

    // Offset is in monitor-scaled DIP, independent of the OSD size preset.
    const int offsetPx = MulDiv(g_settings.osdVerticalOffset, static_cast<int>(dpi), 96);
    const int minTop = static_cast<int>(work.top);
    const int maxTop = std::max(minTop, static_cast<int>(work.bottom) - height);
    top = std::clamp(top - offsetPx, minTop, maxTop);

    const bool foregroundVisible = IsWindowVisible(g_osdWindow) != FALSE;
    const bool backdropVisible = g_osdBackdrop && IsWindowVisible(g_osdBackdrop);
    const bool sameLayout = foregroundVisible &&
        g_osdResolvedTheme == g_settings.osdTheme &&
        g_osdPixelWidth == width && g_osdPixelHeight == height &&
        g_osdRenderX == left && g_osdRenderY == top &&
        (g_osdGlassActive ? backdropVisible : !backdropVisible);

    KillTimer(g_osdWindow,1);
    g_osdResolvedTheme = g_settings.osdTheme;
    g_lowBatteryOSDActive = false;
    g_lowBatteryOSDValue = -1;
    g_osdPixelWidth=width; g_osdPixelHeight=height;
    g_osdRenderX=left; g_osdRenderY=top;

    if (sameLayout) {
        // The compositor keeps its existing backdrop and z-order. Only the
        // foreground pixels change, avoiding a fresh capture of the desktop.
        if (!RenderOSD()) {
            HideOSDSurfaces(); g_osdHideAt=0; return;
        }
    } else {
        HideOSDSurfaces();
        // Allow DWM to retire the previous surface before a real geometry or
        // theme change. Never wait for DWM on ordinary successive DPI steps.
        if (foregroundVisible || backdropVisible) DwmFlush();
        g_osdGlassActive=ConfigureOSDBackdrop(g_osdResolvedTheme,width,height);
        static bool fallbackLogged=false;
        if (IsGlassTheme(g_osdResolvedTheme) && !g_osdGlassActive && !fallbackLogged) {
            Wh_Log(L"OSD Acrylic unavailable; using rounded solid fallback");
            fallbackLogged=true;
        }
        if (g_osdGlassActive && !SetWindowPos(g_osdBackdrop,nullptr,left,top,width,height,
                SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOOWNERZORDER)) {
            g_osdGlassActive=false;
        }
        if (!RenderOSD()) {
            HideOSDSurfaces(); g_osdHideAt=0; return;
        }
        bool shown=false;
        if (g_osdGlassActive) {
            // Commit the visibility and stacking of both HWNDs in one batch.
            // Foreground is inserted at the top after the backdrop.
            HDWP batch=BeginDeferWindowPos(2);
            if (batch) batch=DeferWindowPos(batch,g_osdBackdrop,HWND_TOPMOST,left,top,width,height,
                SWP_NOACTIVATE|SWP_SHOWWINDOW|SWP_NOOWNERZORDER);
            if (batch) batch=DeferWindowPos(batch,g_osdWindow,HWND_TOPMOST,left,top,width,height,
                SWP_NOACTIVATE|SWP_SHOWWINDOW|SWP_NOOWNERZORDER);
            shown=batch && EndDeferWindowPos(batch);
            if (!shown) {
                // Safe fallback if the batch cannot be committed.
                HideOSDSurfaces();
                g_osdGlassActive=false;
                if (!RenderOSD()) { g_osdHideAt=0; return; }
            }
        }
        if (!shown && !SetWindowPos(g_osdWindow,HWND_TOPMOST,left,top,width,height,
                SWP_NOACTIVATE|SWP_SHOWWINDOW|SWP_NOOWNERZORDER)) {
            HideOSDSurfaces(); g_osdHideAt=0; return;
        }
    }

    g_osdHideAt =
        GetTickCount64() +
        g_settings.dpiOSDDuration * 1000ULL;

    SetTimer(
        g_osdWindow,
        1,
        g_settings.dpiOSDDuration * 1000,
        nullptr
    );
}

void ShowLowBatteryOSD(int battery) {
    if (g_unloading || !CreateOSDWindow()) return;
    POINT cursor{};
    GetCursorPos(&cursor);
    HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) return;

    const UINT dpi = GetEffectiveMonitorDpi(monitor);
    const double scale = dpi / 96.0 * g_settings.dpiOSDScale / 100.0;
    const int width = static_cast<int>(320 * scale);
    const int height = static_cast<int>(128 * scale);
    const int margin = MulDiv(24, static_cast<int>(dpi), 96);
    RECT work = info.rcWork;
    int left = work.left + (work.right - work.left - width) / 2;
    int top = work.bottom - height - margin;
    const int offsetPx = MulDiv(g_settings.osdVerticalOffset, static_cast<int>(dpi), 96);
    top = std::clamp(top - offsetPx, static_cast<int>(work.top),
                     std::max(static_cast<int>(work.top), static_cast<int>(work.bottom) - height));

    KillTimer(g_osdWindow, 1);
    const bool wasVisible = IsWindowVisible(g_osdWindow) != FALSE ||
        (g_osdBackdrop && IsWindowVisible(g_osdBackdrop));
    HideOSDSurfaces();
    if (wasVisible) DwmFlush();
    g_osdResolvedTheme = g_settings.osdTheme;
    g_osdDrawScale = scale;
    g_osdPixelWidth = width;
    g_osdPixelHeight = height;
    g_osdRenderX = left;
    g_osdRenderY = top;
    g_lowBatteryOSDActive = true;
    g_lowBatteryOSDValue = std::clamp(battery, 0, 100);
    g_osdGlassActive = ConfigureOSDBackdrop(g_osdResolvedTheme, width, height);
    if (g_osdGlassActive && !SetWindowPos(g_osdBackdrop, nullptr, left, top, width, height,
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER))
        g_osdGlassActive = false;
    if (!RenderOSD()) {
        HideOSDSurfaces();
        g_osdHideAt = 0;
        g_lowBatteryOSDActive = false;
        return;
    }
    if (g_osdGlassActive) {
        HDWP batch = BeginDeferWindowPos(2);
        if (batch) batch = DeferWindowPos(batch, g_osdBackdrop, HWND_TOPMOST, left, top, width, height,
            SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
        if (batch) batch = DeferWindowPos(batch, g_osdWindow, HWND_TOPMOST, left, top, width, height,
            SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
        if (!batch || !EndDeferWindowPos(batch)) {
            g_osdGlassActive = false;
            HideOSDSurfaces();
            if (!RenderOSD() || !SetWindowPos(g_osdWindow, HWND_TOPMOST, left, top, width, height,
                    SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER)) {
                g_osdHideAt = 0;
                g_lowBatteryOSDActive = false;
                return;
            }
        }
    } else if (!SetWindowPos(g_osdWindow, HWND_TOPMOST, left, top, width, height,
                   SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER)) {
        HideOSDSurfaces();
        g_lowBatteryOSDActive = false;
        return;
    }
    g_osdHideAt = GetTickCount64() + 6000;
    SetTimer(g_osdWindow, 1, 6000, nullptr);
}

void HideOSD() {
    if (g_osdWindow && IsWindow(g_osdWindow)) KillTimer(g_osdWindow, 1);
    HideOSDSurfaces();
    g_osdHideAt = 0;
    g_lowBatteryOSDActive = false;
    g_lowBatteryOSDValue = -1;
}

void DestroyOSD() {
    g_osdBuffer.Reset();
    if (g_osdBackdrop) { DestroyWindow(g_osdBackdrop); g_osdBackdrop = nullptr; }
    if (g_osdBackdropClassRegistered) {
        if (UnregisterClassW(OSD_BACKDROP_CLASS,g_osdInstance))
            g_osdBackdropClassRegistered=false;
        else
            Wh_Log(L"OSD backdrop class cleanup failed: %lu", GetLastError());
    }
    g_osdGlassActive = false;
    g_osdBackdropTheme.clear();
    if (g_osdWindow) {

        KillTimer(g_osdWindow, 1);
        DestroyWindow(g_osdWindow);

        g_osdWindow = nullptr;
    }

    if (g_osdClassRegistered) {
        if (UnregisterClassW(OSD_CLASS_NAME, g_osdInstance))
            g_osdClassRegistered = false;
        else
            Wh_Log(L"OSD class cleanup failed: %lu", GetLastError());
    }

    g_osdHideAt = 0;
    g_lowBatteryOSDActive = false;
    g_lowBatteryOSDValue = -1;
}

// ==========================================
// TASKBAR UI THREAD
// ==========================================

using UiCallback = void (*)(void*);

struct UiRequest {
    UiCallback callback;
    void* parameter;
    HWND hwnd;
    DWORD threadId;
    WPARAM token;
    bool claimed = false;
    bool completed = false;
    bool executed = false;
};

// Only the worker submits requests. The hook never interprets message data
// as an address or callback. A token can only select the single registered
// internal request, and only on its expected window/thread.
std::mutex g_uiRequestMutex;
std::condition_variable g_uiRequestDone;
UiRequest* g_pendingUiRequest = nullptr;
WPARAM g_uiRequestSequence = 0;

UINT UiMessage() {
    static UINT message = RegisterWindowMessageW(
        L"Windhawk_RazerMouseControl_RunOnUiThread");
    return message;
}

LRESULT CALLBACK UiThreadHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && lParam) {
        const auto* message = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (UiMessage() && message->message == UiMessage() && message->lParam == 0) {
            UiRequest* request = nullptr;
            {
                std::lock_guard<std::mutex> lock(g_uiRequestMutex);
                auto* pending = g_pendingUiRequest;
                if (pending && !pending->claimed &&
                    pending->hwnd == message->hwnd &&
                    pending->threadId == GetCurrentThreadId() &&
                    pending->token == message->wParam) {
                    pending->claimed = true;
                    request = pending;
                }
            }
            if (request) {
                bool executed = false;
                try {
                    request->callback(request->parameter);
                    executed = true;
                } catch (...) {
                    Wh_Log(L"XAML UI callback failed");
                }
                {
                    std::lock_guard<std::mutex> lock(g_uiRequestMutex);
                    request->executed = executed;
                    request->completed = true;
                }
                g_uiRequestDone.notify_all();
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

bool RunOnTaskbarThread(HWND hwnd, UiCallback callback, void* parameter = nullptr) {
    DWORD processId = 0;
    const DWORD threadId = GetWindowThreadProcessId(hwnd, &processId);
    if (!callback || !UiMessage() || !threadId || processId != GetCurrentProcessId())
        return false;
    if (threadId == GetCurrentThreadId()) {
        try { callback(parameter); return true; }
        catch (...) { Wh_Log(L"XAML UI callback failed"); return false; }
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, UiThreadHook, nullptr, threadId);
    if (!hook) return false;
    UiRequest request{callback, parameter, hwnd, threadId, 0};
    bool registered = false;
    {
        std::lock_guard<std::mutex> lock(g_uiRequestMutex);
        if (!g_pendingUiRequest) {
            if (++g_uiRequestSequence == 0) ++g_uiRequestSequence;
            request.token = g_uiRequestSequence;
            g_pendingUiRequest = &request;
            registered = true;
        }
    }
    if (!registered) { UnhookWindowsHookEx(hook); return false; }
    SendMessageW(hwnd, UiMessage(), request.token, 0);
    bool executed = false;
    {
        std::unique_lock<std::mutex> lock(g_uiRequestMutex);
        // If a nested UI operation replies early, the callback must still
        // finish before the stack request or its argument can disappear.
        g_uiRequestDone.wait(lock, [&] { return !request.claimed || request.completed; });
        g_pendingUiRequest = nullptr;
        executed = request.executed;
    }
    UnhookWindowsHookEx(hook);
    return executed;
}

// ==========================================
// TASKBAR SYMBOL DISCOVERY
// ==========================================

bool ResolveTaskbarSymbols() {
    g_taskbarModule = LoadLibraryExW(
        L"taskbar.dll",
        nullptr,
        LOAD_LIBRARY_SEARCH_SYSTEM32
    );

    if (!g_taskbarModule)
        return false;

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {
                LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"
            },
            &g_taskListWndSiteVtable
        },
        {
            {
                LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"
            },
            &g_getTaskbarHost
        },
        {
            {
                LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"
            },
            &g_frameHeight
        },
        {
            {
                LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"
            },
            &g_decref
        }
    };

    if (!WindhawkUtils::HookSymbols(
            g_taskbarModule,
            taskbarDllHooks,
            ARRAYSIZE(taskbarDllHooks))) {

        Wh_Log(L"Taskbar symbol resolution failed");

        return false;
    }

    return true;
}

bool IsReadable(
    const void* address,
    size_t size
) {
    if (!address || !size)
        return false;

    MEMORY_BASIC_INFORMATION memory{};

    if (!VirtualQuery(
            address, &memory, sizeof(memory)))
        return false;

    if (memory.State != MEM_COMMIT ||
        (memory.Protect &
            (PAGE_GUARD | PAGE_NOACCESS)))
        return false;

    uintptr_t start =
        reinterpret_cast<uintptr_t>(address);

    uintptr_t base =
        reinterpret_cast<uintptr_t>(
            memory.BaseAddress
        );

    uintptr_t end = base + memory.RegionSize;

    return start >= base &&
           start < end &&
           size <= end - start;
}

// ==========================================
// TASKBAR XAML ROOT
// ==========================================

XamlRoot GetTaskbarXamlRoot(HWND hwnd) {
    if (!hwnd ||
        !g_taskListWndSiteVtable ||
        !g_getTaskbarHost ||
        !g_frameHeight ||
        !g_decref)
        return nullptr;

    HWND bandWindow =
        reinterpret_cast<HWND>(
            GetPropW(hwnd, L"TaskbandHWND")
        );

    DWORD bandProcess = 0;
    if (!bandWindow || !GetWindowThreadProcessId(bandWindow, &bandProcess) ||
        bandProcess != GetCurrentProcessId())
        return nullptr;

    auto band =
        reinterpret_cast<void**>(
            GetWindowLongPtrW(bandWindow, 0)
        );

    if (!band || reinterpret_cast<uintptr_t>(band) % alignof(void*) != 0)
        return nullptr;

    void* site = nullptr;

    for (int i = 0; i <= 20; i++) {
        if (!IsReadable(band + i, sizeof(void*)))
            return nullptr;

        if (band[i] == g_taskListWndSiteVtable) {
            site = band + i;
            break;
        }
    }

    if (!site)
        return nullptr;

    void* host[2]{};

    g_getTaskbarHost(site, host);

    struct HostCleanup {
        void* control;

        ~HostCleanup() {
            if (control && g_decref)
                g_decref(control);
        }
    } cleanup{host[1]};

    if (!host[0])
        return nullptr;

    size_t offset = 0;
#if defined(_M_X64)
    auto instructions =
        reinterpret_cast<const BYTE*>(
            g_frameHeight
        );

    if (!IsReadable(instructions, 8) ||
        instructions[0] != 0x48 ||
        instructions[1] != 0x83 ||
        instructions[2] != 0xEC ||
        instructions[4] != 0x48 ||
        instructions[5] != 0x83 ||
        instructions[6] != 0xC1 ||
        instructions[7] > 0x7F) {

        Wh_Log(L"Unsupported TaskbarHost layout");

        return nullptr;
    }

    offset = instructions[7];

#elif defined(_M_ARM64)
    // Reference for the private ARM64 prologue layout:
    // taskbar-multirow by m417z (GPLv3), pinned in the attribution header.
    // Decode the instruction fields rather than guessing an object offset.
    const auto* words = reinterpret_cast<const uint32_t*>(g_frameHeight);
    if (!IsReadable(words, 4 * sizeof(uint32_t)) ||
        reinterpret_cast<uintptr_t>(words) % alignof(uint32_t) != 0) {
        Wh_Log(L"Unreadable ARM64 TaskbarHost::FrameHeight");
        return nullptr;
    }
    const uint32_t load = words[3];
    // PACIBSP; STP FP,LR,[SP,#imm]!; MOV FP,SP; LDR Xt,[X0,#imm]!
    const bool knownPrologue =
        words[0] == 0xD503237Fu &&
        (words[1] & 0xFFC07FFFu) == 0xA9807BFDu &&
        words[2] == 0x910003FDu &&
        (load & 0xFFE00FE0u) == 0xF8400C00u;
    // LDR pre-index uses a signed imm9. Accept only nonnegative, naturally
    // aligned offsets; a negative offset must never become a large size_t.
    const uint32_t immediate = (load >> 12) & 0x1FFu;
    if (!knownPrologue || (immediate & 0x100u) != 0 ||
        immediate % alignof(void*) != 0) {
        Wh_Log(L"Unsupported ARM64 TaskbarHost::FrameHeight layout");
        return nullptr;
    }
    offset = immediate;
#else
#error Unsupported architecture
#endif

    auto address =
        static_cast<BYTE*>(host[0]) + offset;

    if (reinterpret_cast<uintptr_t>(address) % alignof(void*) != 0 ||
        !IsReadable(address, sizeof(::IUnknown*)))
        return nullptr;

    auto unknown =
        *reinterpret_cast<::IUnknown**>(address);

    if (!unknown || reinterpret_cast<uintptr_t>(unknown) % alignof(void*) != 0 ||
        !IsReadable(unknown, sizeof(void*)))
        return nullptr;
    auto vtable = *reinterpret_cast<void***>(unknown);
    if (!IsReadable(vtable, 3 * sizeof(void*))) return nullptr;
    MEMORY_BASIC_INFORMATION qiMemory{};
    if (!vtable[0] || !VirtualQuery(vtable[0], &qiMemory, sizeof(qiMemory)) ||
        qiMemory.State != MEM_COMMIT || (qiMemory.Protect & (PAGE_GUARD | PAGE_NOACCESS)) ||
        !(qiMemory.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))) {
        Wh_Log(L"Unsupported taskbar COM object layout");
        return nullptr;
    }

    FrameworkElement element{nullptr};

    HRESULT result =
        unknown->QueryInterface(
            guid_of<FrameworkElement>(),
            put_abi(element)
        );

    if (FAILED(result) || !element)
        return nullptr;

    return element.XamlRoot();
}

// ==========================================
// XAML TREE SEARCH
// ==========================================

FrameworkElement FindChildByName(
    FrameworkElement const& root,
    PCWSTR name,
    int depth = 32
) {
    if (!root || depth <= 0)
        return nullptr;

    if (root.Name() == name)
        return root;

    int count =
        VisualTreeHelper::GetChildrenCount(root);

    for (int i = 0; i < count; i++) {
        auto child =
            VisualTreeHelper::GetChild(root, i)
                .try_as<FrameworkElement>();

        if (!child)
            continue;

        if (auto result =
            FindChildByName(
                child, name, depth - 1
            ))
            return result;
    }

    return nullptr;
}

FrameworkElement FindChildByClass(
    FrameworkElement const& root,
    PCWSTR className,
    int depth = 32
) {
    if (!root || depth <= 0)
        return nullptr;

    if (get_class_name(root) == className)
        return root;

    int count =
        VisualTreeHelper::GetChildrenCount(root);

    for (int i = 0; i < count; i++) {
        auto child =
            VisualTreeHelper::GetChild(root, i)
                .try_as<FrameworkElement>();

        if (!child)
            continue;

        if (auto result =
            FindChildByClass(
                child, className, depth - 1
            ))
            return result;
    }

    return nullptr;
}

// ==========================================
// BATTERY INDICATOR COLOR
// ==========================================

Color IndicatorColor(int battery) {
    COLORREF color = BatteryDisplayColor(battery, false, g_uiSettings.batteryColorMode);
    return Color{255,GetRValue(color),GetGValue(color),GetBValue(color)};
}

SolidColorBrush IndicatorBrush(int battery) {
    return SolidColorBrush(
        IndicatorColor(battery)
    );
}

// ==========================================
// BATTERY TEXT
// ==========================================

TextBlock CreateBatteryText(
    int battery,
    bool compact = false
) {
    TextBlock text;

    std::wstring value =
        battery >= 0
        ? std::to_wstring(battery)
        : L"--";

    if (battery >= 0 &&
        g_uiSettings.showPercentSign)
        value += L"%";

    text.Text(hstring(value));

    text.FontFamily(
        FontFamily(L"Segoe UI Variable Text")
    );

    double size = g_uiSettings.fontSize;

    if (compact)
        size = std::min(size, 13.0);

    text.FontSize(size);

    text.FontWeight(
        FontWeight{
            static_cast<uint16_t>(
                g_uiSettings.boldText ? 700 : 400
            )
        }
    );

    text.Foreground(IndicatorBrush(battery));
    text.TextAlignment(TextAlignment::Center);
    text.VerticalAlignment(VerticalAlignment::Center);
    text.HorizontalAlignment(HorizontalAlignment::Center);
    text.TextWrapping(TextWrapping::NoWrap);

    return text;
}

// ==========================================
// TASKBAR MOUSE ICON
// ==========================================

Grid CreateMouseIcon(
    int battery,
    double size
) {
    Grid icon;

    icon.Width(size * 0.72);
    icon.Height(size);

    icon.VerticalAlignment(
        VerticalAlignment::Center
    );

    icon.HorizontalAlignment(
        HorizontalAlignment::Center
    );

    auto brush = IndicatorBrush(battery);

    Border outline;

    outline.BorderBrush(brush);

    outline.BorderThickness(
        Thickness{1.5, 1.5, 1.5, 1.5}
    );

    double radius = size * 0.35;

    outline.CornerRadius(
        CornerRadius{
            radius, radius, radius, radius
        }
    );

    icon.Children().Append(outline);

    XamlRectangle verticalLine;

    verticalLine.Width(1.2);
    verticalLine.Height(size * 0.37);
    verticalLine.Fill(brush);

    verticalLine.VerticalAlignment(
        VerticalAlignment::Top
    );

    verticalLine.HorizontalAlignment(
        HorizontalAlignment::Center
    );

    verticalLine.Margin(
        Thickness{0, 1, 0, 0}
    );

    icon.Children().Append(verticalLine);

    XamlRectangle horizontalLine;

    horizontalLine.Height(1.2);
    horizontalLine.Fill(brush);

    horizontalLine.VerticalAlignment(
        VerticalAlignment::Top
    );

    horizontalLine.Margin(
        Thickness{1.5, size * 0.40, 1.5, 0}
    );

    icon.Children().Append(horizontalLine);

    return icon;
}

// ==========================================
// TASKBAR BATTERY ICON
// ==========================================

Grid CreateBatterySymbol(
    int battery,
    double size
) {
    Grid icon;

    double width = size * 1.40;
    double height = size * 0.75;

    icon.Width(width + 3);
    icon.Height(height);

    icon.VerticalAlignment(
        VerticalAlignment::Center
    );

    icon.HorizontalAlignment(
        HorizontalAlignment::Center
    );

    auto brush = IndicatorBrush(battery);

    Border outline;

    outline.Width(width);
    outline.Height(height);

    outline.HorizontalAlignment(
        HorizontalAlignment::Left
    );

    outline.BorderBrush(brush);

    outline.BorderThickness(
        Thickness{1.5, 1.5, 1.5, 1.5}
    );

    outline.CornerRadius(
        CornerRadius{2, 2, 2, 2}
    );

    icon.Children().Append(outline);

    XamlRectangle terminal;

    terminal.Width(2);
    terminal.Height(height * 0.45);
    terminal.Fill(brush);

    terminal.HorizontalAlignment(
        HorizontalAlignment::Right
    );

    terminal.VerticalAlignment(
        VerticalAlignment::Center
    );

    icon.Children().Append(terminal);

    if (battery >= 0) {
        XamlRectangle charge;

        charge.Width(
            std::max(0.0, width - 6) *
            std::clamp(battery, 0, 100) /
            100.0
        );

        charge.Height(
            std::max(1.0, height - 6)
        );

        charge.Fill(brush);
        charge.RadiusX(1);
        charge.RadiusY(1);

        charge.HorizontalAlignment(
            HorizontalAlignment::Left
        );

        charge.VerticalAlignment(
            VerticalAlignment::Center
        );

        charge.Margin(
            Thickness{3, 0, 0, 0}
        );

        icon.Children().Append(charge);

    } else {
        TextBlock unknown;

        unknown.Text(L"?");
        unknown.FontSize(10);
        unknown.Foreground(brush);

        unknown.HorizontalAlignment(
            HorizontalAlignment::Center
        );

        unknown.VerticalAlignment(
            VerticalAlignment::Center
        );

        icon.Children().Append(unknown);
    }

    return icon;
}

// ==========================================
// UPDATE TOOLTIP
// ==========================================

void UpdateTooltip() {
    if (!g_widget)
        return;

    int battery = g_battery.load();

    std::wstring tooltip =
        L"Razer DeathAdder V2 X HyperSpeed\n";

    if (!g_connected.load()) {
        tooltip += L"Device not responding";

    } else if (g_batteryVerifying.load()) {
        if (battery >= 0) {
            tooltip +=
                L"Last known battery: " +
                std::to_wstring(battery) +
                L"%\n";
        }

        tooltip +=
            L"Verifying battery level...";

    } else if (battery >= 0) {
        tooltip +=
            L"Battery: " +
            std::to_wstring(battery) +
            L"%";

    } else {
        tooltip += L"Battery: Unknown";
    }

    if (g_connected.load() && g_uiSettings.dpiMonitoring &&
        g_uiSettings.dpiInTooltip) {

        tooltip += L"\nSensitivity: ";

        tooltip += FormatDpi(
            g_dpiX.load(),
            g_dpiY.load()
        );
    }

    if (g_connected.load()) {
        const int rate = g_pollRate.load();
        tooltip += L"\nPolling rate: ";
        tooltip += rate > 0 ? std::to_wstring(rate) + L" Hz" : L"-- Hz";
    }
    tooltip += g_uiSettings.flyoutEnabled ? L"\nClick to open controls" : L"\nClick to refresh";

    if (tooltip == g_lastTooltip) return;
    ToolTipService::SetToolTip(
        g_widget,
        box_value(hstring(tooltip))
    );
    g_lastTooltip = std::move(tooltip);
}

// ==========================================
// UPDATE BATTERY WIDGET
// ==========================================

// Update the DPI label independently; do not rebuild icons on fast DPI changes.
void UpdateTrayDpi() {
    if (!g_trayDpi) return;
    int x = g_dpiX.load(), y = g_dpiY.load();
    std::wstring value = x > 0 && y > 0 ? FormatDpi(x, y) : L"-- DPI";
    if (g_trayDpi.Text() != hstring(value)) g_trayDpi.Text(hstring(value));
}

Grid CreateDisconnectedMouse(double size) {
    auto icon = CreateMouseIcon(-1, size);
    XamlRectangle slash;
    slash.Width(size * 1.12);
    slash.Height(1.7);
    slash.Fill(SolidColorBrush(Color{255, 255, 173, 66}));
    slash.HorizontalAlignment(HorizontalAlignment::Center);
    slash.VerticalAlignment(VerticalAlignment::Center);
    RotateTransform rotation;
    rotation.Angle(-45);
    slash.RenderTransformOrigin(Point{0.5f, 0.5f});
    slash.RenderTransform(rotation);
    // Put the crossed-out mouse inside a wider container to avoid clipping.
    Grid container;
    container.Width(size * 1.20);
    container.Height(size);
    container.VerticalAlignment(VerticalAlignment::Center);
    container.Children().Append(icon);
    container.Children().Append(slash);
    return container;
}

void UpdateWidget() {
    if (!g_widget || !g_content) return;
    const bool connected = g_connected.load();
    const int battery = connected ? g_battery.load() : -1;
    const bool visible = connected || g_uiSettings.disconnectedAppearance != L"hide";
    // Auto width is measured from the actual children (including 100% and DPI).
    // Collapsing the widget also collapses its dedicated Auto grid column.
    auto visibility = visible ? Visibility::Visible : Visibility::Collapsed;
    if (g_widget.Visibility() != visibility) g_widget.Visibility(visibility);
    if (g_column) {
        auto width = g_column.Width();
        auto unit = visible ? GridUnitType::Auto : GridUnitType::Pixel;
        if (width.GridUnitType != unit || (!visible && width.Value != 0.0))
            g_column.Width(GridLength{visible ? 1.0 : 0.0, unit});
    }
    if (!visible) {
        ClearTrayHover();
        g_trayInitialized = false;
        return;
    }
    if (!g_trayInitialized || battery != g_trayBattery || connected != g_trayConnected) {
        g_trayDpi = nullptr;
        auto children = g_content.Children();
        children.Clear();
        const double size = g_uiSettings.iconSize;
        if (!connected) {
            if (g_uiSettings.disconnectedAppearance == L"icon") {
                children.Append(CreateDisconnectedMouse(size));
            } else {
                auto text = CreateBatteryText(-1);
                text.Text(L"Disconnected");
                children.Append(text);
            }
        } else {
            switch (g_uiSettings.appearance) {
                case 0:
                    children.Append(CreateMouseIcon(battery, size));
                    children.Append(CreateBatteryText(battery));
                    break;
                case 1:
                    children.Append(CreateBatteryText(battery));
                    break;
                case 2:
                    children.Append(CreateBatterySymbol(battery, size));
                    break;
                case 3:
                    children.Append(CreateBatterySymbol(battery, size));
                    children.Append(CreateBatteryText(battery));
                    break;
            }
            if (g_uiSettings.taskbarShowDpi && g_uiSettings.dpiMonitoring) {
                g_trayDpi = CreateBatteryText(-1);
                g_trayDpi.Foreground(IndicatorBrush(-1));
                children.Append(g_trayDpi);
            }
        }
        g_trayBattery = battery;
        g_trayConnected = connected;
        g_trayInitialized = true;
    }
    UpdateTrayDpi();
    UpdateTooltip();
}

// ==========================================
// BUILD WIDGET
// ==========================================

// ==========================================
// COMPACT NATIVE XAML FLYOUT (taskbar thread)
// ==========================================
[[clang::no_destroy]] Flyout g_flyout{nullptr};
[[clang::no_destroy]] TextBlock g_panelBattery{nullptr}, g_panelDpi{nullptr}, g_panelStatus{nullptr};
[[clang::no_destroy]] Border g_panelCharge{nullptr};
[[clang::no_destroy]] ColumnDefinition g_panelChargeFilled{nullptr}, g_panelChargeRest{nullptr};
int g_panelChargeValue = -1;
[[clang::no_destroy]] Button g_panelRefresh{nullptr};
[[clang::no_destroy]] std::vector<std::pair<Button, event_token>> g_panelButtons;
std::vector<int> g_panelStages;
[[clang::no_destroy]] Grid g_panelStageGrid{nullptr};
[[clang::no_destroy]] StackPanel g_panelPollRateRow{nullptr};
[[clang::no_destroy]] TextBlock g_panelPollRateValue{nullptr};
[[clang::no_destroy]] std::vector<std::pair<Button,event_token>> g_panelPollRateButtons;
[[clang::no_destroy]] std::vector<TextBlock> g_panelPollRateLabels;
std::array<int,3> g_panelPollRateVisual{-1,-1,-1};
bool g_panelPollRateCanWrite=false;
[[clang::no_destroy]] StackPanel g_panelEditor{nullptr};
[[clang::no_destroy]] Button g_panelEditButton{nullptr}, g_panelSaveStages{nullptr};
[[clang::no_destroy]] std::vector<TextBox> g_panelStageInputs;
std::vector<int> g_editorOriginal;
event_token g_panelEditToken{}, g_panelSaveToken{};
void RebuildPanelStages(const std::vector<int>& values);
void CloseStageEditor() {
    if (g_panelEditor) { g_panelEditor.Visibility(Visibility::Collapsed); g_panelEditor.Children().Clear(); }
    g_panelStageInputs.clear(); g_editorOriginal.clear();
    if (g_panelSaveStages) { try { g_panelSaveStages.Click(g_panelSaveToken); } catch (...) {} }
    g_panelSaveStages=nullptr;
}
[[clang::no_destroy]] std::vector<TextBlock> g_panelStageLabels;
std::vector<int> g_panelStageVisualState;
event_token g_panelRefreshToken{}, g_panelClosedToken{}, g_panelOpenedToken{};
bool g_panelEnabled = true, g_panelCanWrite = true, g_panelLight = false;
bool g_panelShowHardwareControls = true;
Color g_panelAccent{255,105,230,61};
Color g_panelNormal{255,48,48,48};
int g_panelLastBatteryColor = -1;

TextBlock PanelText(double size, bool bold = false) {
    TextBlock text;
    text.FontSize(size);
    text.FontFamily(FontFamily(L"Segoe UI Variable Text"));
    text.Foreground(SolidColorBrush(g_panelLight ? Color{255,30,30,30} : Color{255,245,245,245}));
    text.FontWeight(FontWeight{static_cast<uint16_t>(bold ? 600 : 400)});
    text.VerticalAlignment(VerticalAlignment::Center);
    return text;
}

void UpdateControlPanel() {
    if (!g_flyout || !g_panelBattery) return;
    const COLORREF accent = GetOSDAccentColor();
    const Color resolved{255,GetRValue(accent),GetGValue(accent),GetBValue(accent)};
    if (g_panelAccent.R != resolved.R || g_panelAccent.G != resolved.G ||
        g_panelAccent.B != resolved.B) {
        g_panelAccent = resolved;
        // Invalidate only selected buttons; unselected controls retain their
        // current visuals and the editor/flyout stay open.
        for (auto& visual : g_panelStageVisualState)
            if (visual >= 0 && (visual & 1)) visual = -1;
        for (auto& visual : g_panelPollRateVisual)
            if (visual >= 0 && (visual & 1)) visual = -1;
    }
    const bool connected = g_connected.load();
    const int battery = g_battery.load();
    const int x = g_dpiX.load(), y = g_dpiY.load();
    const int state = g_writeState.load();
    const bool pending = state == 1;
    auto snapshot=GetStageSnapshot();
    if (g_panelStageGrid && g_panelStages!=snapshot.values) {
        CloseStageEditor();
        RebuildPanelStages(snapshot.values);
    }
    if (g_panelEditButton) {
        const bool canEdit=g_panelShowHardwareControls && connected && snapshot.hardware && snapshot.active>0 && g_panelCanWrite;
        const auto visibility = canEdit ? Visibility::Visible : Visibility::Collapsed;
        if (g_panelEditButton.Visibility() != visibility) g_panelEditButton.Visibility(visibility);
        if (!canEdit && g_panelEditor && g_panelEditor.Visibility()==Visibility::Visible) CloseStageEditor();
    }
    auto setText = [](TextBlock const& block, std::wstring const& value) {
        hstring text(value);
        if (block.Text() != text) block.Text(text);
    };
    setText(g_panelBattery, connected && battery >= 0 ? std::to_wstring(battery) + L"%" : L"--");
    int charge = connected && battery >= 0 ? std::clamp(battery,0,100) : 0;
    if (g_panelChargeValue != charge) {
        g_panelChargeValue=charge;
        g_panelChargeFilled.Width(GridLength{static_cast<double>(charge),GridUnitType::Star});
        g_panelChargeRest.Width(GridLength{static_cast<double>(100-charge),GridUnitType::Star});
        g_panelCharge.Visibility(charge > 0 ? Visibility::Visible : Visibility::Collapsed);
    }
    COLORREF batteryColor = BatteryDisplayColor(connected ? battery : -1, g_panelLight, g_uiSettings.batteryColorMode);
    if (g_panelLastBatteryColor != static_cast<int>(batteryColor)) {
        g_panelLastBatteryColor = static_cast<int>(batteryColor);
        Color c{255,GetRValue(batteryColor),GetGValue(batteryColor),GetBValue(batteryColor)};
        g_panelBattery.Foreground(SolidColorBrush(c));
        g_panelCharge.Background(SolidColorBrush(c));
    }
    setText(g_panelDpi, connected && x > 0 && y > 0 ? FormatDpi(x,y) : L"-- DPI");
    int active = -1;
    for (size_t i = 0; i < g_panelButtons.size(); ++i) {
        bool selected = connected && x == y && x == g_panelStages[i];
        auto button = g_panelButtons[i].first;
        if (selected) active = static_cast<int>(i);
        // Keep the controls enabled during a pending write; the click handler
        // already rejects overlapping requests. Avoid disabled-state animations.
        bool enabled = connected && g_panelCanWrite;
        int visual = (selected ? 1 : 0) | (enabled ? 2 : 0);
        if (g_panelStageVisualState[i] != visual) {
            auto foreground = SolidColorBrush(selected ? AccentTextColor(g_panelAccent) :
                (g_panelLight ? Color{255,30,30,30} : Color{255,245,245,245}));
            button.Background(SolidColorBrush(selected ? g_panelAccent : g_panelNormal));
            button.Foreground(foreground);
            g_panelStageLabels[i].Foreground(foreground);
            if (button.IsEnabled() != enabled) button.IsEnabled(enabled);
            g_panelStageVisualState[i] = visual;
        }
    }
    const int rate=g_pollRate.load();
    if (g_panelPollRateValue) {
        setText(g_panelPollRateValue, connected && rate>0 ? std::to_wstring(rate)+L" Hz" : L"-- Hz");
    }
    if (g_panelPollRateRow) {
        const auto visibility=g_panelShowHardwareControls && connected && rate>0 ? Visibility::Visible : Visibility::Collapsed;
        if (g_panelPollRateRow.Visibility()!=visibility) g_panelPollRateRow.Visibility(visibility);
        for (size_t i=0;i<g_panelPollRateButtons.size();++i) {
            bool selected=connected && rate==kPollRates[i];
            bool enabled=connected && rate>0 && g_panelPollRateCanWrite;
            int visual=(selected?1:0)|(enabled?2:0);
            if (g_panelPollRateVisual[i]==visual) continue;
            auto button=g_panelPollRateButtons[i].first;
            auto foreground=SolidColorBrush(selected ? AccentTextColor(g_panelAccent) :
                (g_panelLight ? Color{255,30,30,30} : Color{255,245,245,245}));
            button.Background(SolidColorBrush(selected?g_panelAccent:g_panelNormal));
            button.Foreground(foreground);
            g_panelPollRateLabels[i].Foreground(foreground);
            if (button.IsEnabled()!=enabled) button.IsEnabled(enabled);
            g_panelPollRateVisual[i]=visual;
        }
    }
    std::wstring status;
    if (!connected) status = L"Disconnected";
    else if (pending) status.clear(); // Keep the panel stable during verified HID writes.
    else if (state == 3) status = L"DPI change not confirmed";
    else if (state == 4) status = L"Stage table write not confirmed; refresh before retrying";
    else if (state == 5) status = L"Polling rate change not confirmed; refresh before retrying";
    else if (g_panelStages.empty()) status = L"No DPI stages available";
    else if (g_uiSettings.dpiStagesAuto && !snapshot.hardware) status = L"Using fallback DPI stages";
    else if (active < 0 && x > 0 && y > 0) status = L"Current DPI is outside configured stages";
    if (g_panelShowHardwareControls && connected && !g_panelCanWrite && !pending && state != 3 && state != 4 && state != 5) {
        if (!status.empty()) status += L"  |  ";
        status += L"DPI read only";
    }
    if (connected && !pending && state != 3 && (x <= 0 || y <= 0) && status.empty())
        status = L"Waiting for DPI";
    setText(g_panelStatus, status);
    const auto statusVisibility = status.empty() ? Visibility::Collapsed : Visibility::Visible;
    if (g_panelStatus.Visibility() != statusVisibility) g_panelStatus.Visibility(statusVisibility);
}

void DestroyControlPanel() {
    g_panelLastBatteryColor = -1;
    g_panelOpen = false;
    if (g_flyout) {
        try { g_flyout.Opened(g_panelOpenedToken); } catch (...) {}
        try { g_flyout.Closed(g_panelClosedToken); } catch (...) {}
        try { g_flyout.Hide(); } catch (...) {}
    }
    if (g_panelRefresh) { try { g_panelRefresh.Click(g_panelRefreshToken); } catch (...) {} }
    for (auto& entry : g_panelButtons) { try { entry.first.Click(entry.second); } catch (...) {} }
    g_panelButtons.clear();
    for (auto& entry:g_panelPollRateButtons) { try { entry.first.Click(entry.second); } catch (...) {} }
    g_panelPollRateButtons.clear(); g_panelPollRateLabels.clear();
    g_panelPollRateRow=nullptr; g_panelPollRateValue=nullptr; g_panelPollRateVisual.fill(-1);
    CloseStageEditor();
    if (g_panelEditButton) { try { g_panelEditButton.Click(g_panelEditToken); } catch (...) {} }
    g_panelEditButton=nullptr; g_panelEditor=nullptr; g_panelStageGrid=nullptr;
    g_panelStageLabels.clear();
    g_panelStageVisualState.clear();
    if (g_flyout) { try { g_flyout.Content(nullptr); } catch (...) {} }
    g_flyout = nullptr;
    g_panelBattery = nullptr; g_panelDpi = nullptr; g_panelStatus = nullptr;
    g_panelCharge = nullptr; g_panelRefresh = nullptr;
    g_panelChargeFilled=nullptr; g_panelChargeRest=nullptr; g_panelChargeValue=-1;
    g_panelStages.clear();
    // These five XAML containers have no_destroy to avoid releasing WinRT
    // objects under the loader lock at process exit. Free their backing
    // storage explicitly here, on the owning taskbar UI thread, as well.
    decltype(g_panelButtons){}.swap(g_panelButtons);
    decltype(g_panelPollRateButtons){}.swap(g_panelPollRateButtons);
    decltype(g_panelPollRateLabels){}.swap(g_panelPollRateLabels);
    decltype(g_panelStageInputs){}.swap(g_panelStageInputs);
    decltype(g_panelStageLabels){}.swap(g_panelStageLabels);
}

ControlTemplate CreateStablePanelButtonTemplate() {
    try {
        // Keep Background bound to the confirmed DPI state even when hovered.
        // Instant overlay states replace the default theme brush transitions.
        return Windows::UI::Xaml::Markup::XamlReader::Load(LR"XAML(
<ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                 xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
                 TargetType="Button">
    <Grid x:Name="Root">
        <VisualStateManager.VisualStateGroups>
            <VisualStateGroup x:Name="CommonStates">
                <VisualState x:Name="Normal" />
                <VisualState x:Name="PointerOver">
                    <VisualState.Setters>
                        <Setter Target="HoverLayer.Opacity" Value="0.10" />
                    </VisualState.Setters>
                </VisualState>
                <VisualState x:Name="Pressed">
                    <VisualState.Setters>
                        <Setter Target="HoverLayer.Opacity" Value="0.18" />
                    </VisualState.Setters>
                </VisualState>
                <VisualState x:Name="Disabled">
                    <VisualState.Setters>
                        <Setter Target="Root.Opacity" Value="0.55" />
                    </VisualState.Setters>
                </VisualState>
            </VisualStateGroup>
        </VisualStateManager.VisualStateGroups>
        <Border Background="{TemplateBinding Background}" CornerRadius="8"
                Padding="{TemplateBinding Padding}">
            <ContentPresenter Content="{TemplateBinding Content}"
                              ContentTemplate="{TemplateBinding ContentTemplate}"
                              HorizontalAlignment="Center" VerticalAlignment="Center" />
        </Border>
        <Border x:Name="HoverLayer" Background="White" CornerRadius="8"
                Opacity="0" IsHitTestVisible="False" />
    </Grid>
</ControlTemplate>
)XAML").as<ControlTemplate>();
    } catch (...) {
        Wh_Log(L"Stable panel button template unavailable; using standard buttons");
        return nullptr;
    }
}

// Layout-only helpers. All layouts share the same live controls and update path.
void PanelColumn(Grid const& grid, GridUnitType unit) {
    ColumnDefinition column;
    column.Width(GridLength{1,unit});
    grid.ColumnDefinitions().Append(column);
}

TextBlock PanelCaption(wchar_t const* value) {
    auto text = PanelText(12);
    text.Text(value);
    text.Foreground(SolidColorBrush(g_panelLight ? Color{255,85,85,85} : Color{255,190,190,190}));
    return text;
}

Grid CreatePanelChargeTrack(double height) {
    Grid trackGrid;
    trackGrid.Height(height);
    trackGrid.VerticalAlignment(VerticalAlignment::Center);
    g_panelChargeFilled=ColumnDefinition(); g_panelChargeRest=ColumnDefinition();
    g_panelChargeFilled.Width(GridLength{0,GridUnitType::Star});
    g_panelChargeRest.Width(GridLength{100,GridUnitType::Star});
    trackGrid.ColumnDefinitions().Append(g_panelChargeFilled);
    trackGrid.ColumnDefinitions().Append(g_panelChargeRest);
    const double r=height/2.0;
    Border track;
    track.CornerRadius(CornerRadius{r,r,r,r});
    track.Background(SolidColorBrush(g_panelLight ? Color{40,0,0,0} : Color{55,255,255,255}));
    Grid::SetColumnSpan(track,2); trackGrid.Children().Append(track);
    g_panelCharge=Border();
    g_panelCharge.CornerRadius(CornerRadius{r,r,r,r});
    const COLORREF batteryColor = BatteryDisplayColor(g_battery.load(), g_panelLight, g_uiSettings.batteryColorMode);
    g_panelCharge.Background(SolidColorBrush(Color{255,GetRValue(batteryColor),GetGValue(batteryColor),GetBValue(batteryColor)}));
    g_panelCharge.Visibility(Visibility::Collapsed);
    trackGrid.Children().Append(g_panelCharge);
    return trackGrid;
}

// A lightweight outline, independent of the installed icon font.
Grid PanelBatteryCaption() {
    Grid row;
    PanelColumn(row,GridUnitType::Auto);
    PanelColumn(row,GridUnitType::Star);
    Grid icon;
    icon.Width(18); icon.Height(10);
    icon.VerticalAlignment(VerticalAlignment::Center);
    icon.Margin(Thickness{0,0,6,0});
    auto brush = SolidColorBrush(g_panelLight ? Color{255,85,85,85} : Color{255,190,190,190});
    Border body;
    body.Width(15); body.Height(10);
    body.HorizontalAlignment(HorizontalAlignment::Left);
    body.CornerRadius(CornerRadius{2,2,2,2});
    body.BorderThickness(Thickness{1,1,1,1}); body.BorderBrush(brush);
    icon.Children().Append(body);
    Border terminal;
    terminal.Width(2); terminal.Height(4);
    terminal.HorizontalAlignment(HorizontalAlignment::Right);
    terminal.VerticalAlignment(VerticalAlignment::Center);
    terminal.Background(brush); terminal.CornerRadius(CornerRadius{0,1,1,0});
    icon.Children().Append(terminal);
    row.Children().Append(icon);
    auto caption=PanelCaption(L"Battery");
    Grid::SetColumn(caption,1); row.Children().Append(caption);
    return row;
}

Border PanelMetricCard(StackPanel const& content) {
    Border card;
    card.CornerRadius(CornerRadius{10,10,10,10});
    card.Padding(Thickness{10,9,10,9});
    card.Background(SolidColorBrush(g_panelLight ? Color{14,0,0,0} : Color{15,255,255,255}));
    card.Child(content);
    return card;
}

void BuildPanelMetrics(StackPanel const& panel, StackPanel const& actions) {
    const bool compact = g_uiSettings.panelLayout == L"compact";
    const bool dashboard = g_uiSettings.panelLayout == L"dashboard";
    const bool refreshInMetrics = !g_uiSettings.panelShowName;
    g_panelBattery = PanelText(compact ? 20 : 24,true);
    g_panelDpi = PanelText(compact ? 20 : 24,true);
    // Asymmetric X/Y DPI values can wrap rather than clip in a narrow card.
    g_panelDpi.TextWrapping(TextWrapping::Wrap);
    auto chargeTrack=CreatePanelChargeTrack(compact || dashboard ? 5.0 : 7.0);
    if (!compact && !dashboard) {
        Grid batteryRow;
        PanelColumn(batteryRow,GridUnitType::Star);
        PanelColumn(batteryRow,GridUnitType::Auto);
        batteryRow.Children().Append(PanelBatteryCaption());
        Grid::SetColumn(g_panelBattery,1); batteryRow.Children().Append(g_panelBattery);
        if (refreshInMetrics) {
            PanelColumn(batteryRow,GridUnitType::Auto);
            actions.Margin(Thickness{8,0,0,0});
            Grid::SetColumn(actions,2); batteryRow.Children().Append(actions);
        }
        StackPanel batteryGroup; batteryGroup.Spacing(6);
        batteryGroup.Children().Append(batteryRow);
        batteryGroup.Children().Append(chargeTrack);
        panel.Children().Append(batteryGroup);
        Border divider;
        divider.Height(1);
        divider.Background(SolidColorBrush(g_panelLight ? Color{25,0,0,0} : Color{30,255,255,255}));
        panel.Children().Append(divider);
        Grid dpiRow;
        PanelColumn(dpiRow,GridUnitType::Auto);
        PanelColumn(dpiRow,GridUnitType::Star);
        auto caption=PanelCaption(L"Sensitivity");
        caption.Margin(Thickness{0,0,8,0}); dpiRow.Children().Append(caption);
        g_panelDpi.HorizontalAlignment(HorizontalAlignment::Right);
        g_panelDpi.TextAlignment(TextAlignment::Right);
        Grid::SetColumn(g_panelDpi,1); dpiRow.Children().Append(g_panelDpi);
        panel.Children().Append(dpiRow);
        return;
    }
    Grid metrics;
    PanelColumn(metrics,GridUnitType::Star);
    PanelColumn(metrics,GridUnitType::Star);
    StackPanel batteryGroup; batteryGroup.Spacing(5);
    batteryGroup.Children().Append(PanelBatteryCaption());
    batteryGroup.Children().Append(g_panelBattery);
    StackPanel dpiGroup; dpiGroup.Spacing(5);
    dpiGroup.Children().Append(PanelCaption(L"Sensitivity"));
    dpiGroup.Children().Append(g_panelDpi);
    if (dashboard) {
        batteryGroup.Children().Append(chargeTrack);
        auto batteryCard=PanelMetricCard(batteryGroup);
        auto dpiCard=PanelMetricCard(dpiGroup);
        batteryCard.Margin(Thickness{0,0,4,0}); dpiCard.Margin(Thickness{4,0,0,0});
        metrics.Children().Append(batteryCard);
        Grid::SetColumn(dpiCard,1); metrics.Children().Append(dpiCard);
    } else {
        batteryGroup.Margin(Thickness{0,0,6,0});
        dpiGroup.Margin(Thickness{6,0,0,0});
        dpiGroup.HorizontalAlignment(HorizontalAlignment::Right);
        g_panelDpi.TextAlignment(TextAlignment::Right);
        metrics.Children().Append(batteryGroup);
        Grid::SetColumn(dpiGroup,1); metrics.Children().Append(dpiGroup);
    }
    if (refreshInMetrics) {
        // Refresh remains accessible without reserving a device-name header row.
        Grid metricsRow;
        PanelColumn(metricsRow,GridUnitType::Star);
        PanelColumn(metricsRow,GridUnitType::Auto);
        metricsRow.Children().Append(metrics);
        actions.Margin(Thickness{6,0,0,0});
        Grid::SetColumn(actions,1); metricsRow.Children().Append(actions);
        panel.Children().Append(metricsRow);
    } else {
        panel.Children().Append(metrics);
    }
    if (compact) panel.Children().Append(chargeTrack);
}

void RebuildPanelStages(const std::vector<int>& values) {
    if (!g_panelStageGrid) return;
    for (auto& entry:g_panelButtons) { try { entry.first.Click(entry.second); } catch (...) {} }
    g_panelButtons.clear(); g_panelStageLabels.clear(); g_panelStageVisualState.clear();
    g_panelStageGrid.Children().Clear(); g_panelStageGrid.ColumnDefinitions().Clear();
    g_panelStages=values;
    auto stableButtonTemplate=CreateStablePanelButtonTemplate();
        for (size_t i=0; i<g_panelStages.size(); ++i) {
            ColumnDefinition column; column.Width(GridLength{1,GridUnitType::Star}); g_panelStageGrid.ColumnDefinitions().Append(column);
            Button button; int dpi=g_panelStages[i];
            if (stableButtonTemplate) button.Template(stableButtonTemplate);
            auto stageLabel = PanelText(12, true);
            stageLabel.Text(hstring(std::to_wstring(dpi)));
            stageLabel.HorizontalAlignment(HorizontalAlignment::Center);
            stageLabel.Foreground(SolidColorBrush(g_panelLight ? Color{255,30,30,30} : Color{255,245,245,245}));
            button.Content(stageLabel); button.FontSize(12);
            button.MinWidth(0);
            button.MinHeight(g_uiSettings.panelLayout == L"compact" ? 30 : 36);
            button.Padding(Thickness{2,6,2,6});
            double buttonRadius = 8;
            button.CornerRadius(CornerRadius{buttonRadius,buttonRadius,buttonRadius,buttonRadius});
            button.BorderThickness(Thickness{0,0,0,0});
            button.Margin(Thickness{i ? 3.0 : 0.0,0,0,0});
            button.HorizontalAlignment(HorizontalAlignment::Stretch);
            auto token = button.Click([dpi](IInspectable const&, RoutedEventArgs const&) {
                if (g_unloading || !g_panelShowHardwareControls || !g_connected.load() || !g_panelCanWrite || !g_dpiWakeEvent) return;
                if (g_dpiX.load()==dpi && g_dpiY.load()==dpi) return;
                int state=g_writeState.load();
                if (state==1 || !g_writeState.compare_exchange_strong(state,1)) return;
                g_requestedDpi.store(dpi);
                SetEvent(g_dpiWakeEvent);
                UpdateControlPanel();
            });
            g_panelButtons.emplace_back(button,token);
            g_panelStageLabels.push_back(stageLabel);
            g_panelStageVisualState.push_back(-1);
            Grid::SetColumn(button,static_cast<int>(i)); g_panelStageGrid.Children().Append(button);
        }
    g_panelStageGrid.Visibility(!g_panelShowHardwareControls || values.empty()?Visibility::Collapsed:Visibility::Visible);
}

void OpenStageEditor() {
    if (!g_panelShowHardwareControls || !g_panelEditor || !g_connected.load() || !g_panelCanWrite || g_writeState.load()==1) return;
    if (g_panelEditor.Visibility()==Visibility::Visible) { CloseStageEditor(); return; }
    auto snapshot=GetStageSnapshot();
    if (!snapshot.hardware || snapshot.active<1) return;
    CloseStageEditor();
    g_editorOriginal=snapshot.values;
    g_panelEditor.Children().Append(PanelCaption(L"Edit hardware DPI stages (100–14000)"));
    for (size_t i=0;i<snapshot.values.size();++i) {
        StackPanel row; row.Orientation(Orientation::Horizontal); row.Spacing(8);
        auto label=PanelText(12); label.Text(hstring(L"Stage "+std::to_wstring(i+1))); label.Width(55);
        row.Children().Append(label);
        TextBox input; input.Text(hstring(std::to_wstring(snapshot.values[i]))); input.Width(110); input.MaxLength(5);
        row.Children().Append(input); g_panelStageInputs.push_back(input);
        g_panelEditor.Children().Append(row);
    }
    g_panelSaveStages=Button(); g_panelSaveStages.Content(box_value(L"Save to mouse"));
    g_panelSaveToken=g_panelSaveStages.Click([](IInspectable const&,RoutedEventArgs const&) {
        if (!g_panelShowHardwareControls || !g_connected.load() || !g_dpiWakeEvent || g_unloading || !g_panelCanWrite) return;
        std::vector<int> values;
        for (auto const& input:g_panelStageInputs) {
            try {
                std::wstring text(input.Text().c_str()); size_t used=0; int v=std::stoi(text,&used);
                if (used!=text.size() || v<100 || v>14000 || std::find(values.begin(),values.end(),v)!=values.end()) throw 0;
                values.push_back(v);
            } catch (...) { ToolTipService::SetToolTip(input,box_value(L"Enter distinct DPI values from 100 to 14000")); input.Focus(FocusState::Programmatic); return; }
        }
        if (values.empty() || values==g_editorOriginal) { CloseStageEditor(); return; }
        int state=g_writeState.load(); if (state==1 || !g_writeState.compare_exchange_strong(state,1)) return;
        { std::lock_guard<std::mutex> lock(g_stageMutex); g_stageEdit={g_editorOriginal,values}; }
        CloseStageEditor(); SetEvent(g_dpiWakeEvent);
    });
    g_panelEditor.Children().Append(g_panelSaveStages);
    g_panelEditor.Visibility(Visibility::Visible);
}

void BuildPanelPollRate(StackPanel const& panel, ControlTemplate const& stableButtonTemplate) {
    // Shared read-only metric for Modern, Compact and Dashboard.
    // The visibility setting applies only to the hardware editing controls.
    StackPanel group;
    group.Spacing(4);
    Grid summary;
    PanelColumn(summary,GridUnitType::Star);
    PanelColumn(summary,GridUnitType::Auto);
    summary.Children().Append(PanelCaption(L"Polling rate"));
    g_panelPollRateValue=PanelText(16,true);
    g_panelPollRateValue.Text(L"-- Hz");
    g_panelPollRateValue.HorizontalAlignment(HorizontalAlignment::Right);
    Grid::SetColumn(g_panelPollRateValue,1);
    summary.Children().Append(g_panelPollRateValue);
    group.Children().Append(summary);
    g_panelPollRateRow=StackPanel();
    g_panelPollRateRow.Spacing(4);
    g_panelPollRateRow.Visibility(Visibility::Collapsed);
    Grid buttons;
    for (size_t i=0;i<kPollRates.size();++i) {
        const int rate=kPollRates[i];
        PanelColumn(buttons,GridUnitType::Star);
        Button button;
        if (stableButtonTemplate) button.Template(stableButtonTemplate);
        auto label=PanelText(12,true);
        label.Text(hstring(std::to_wstring(rate)+L" Hz"));
        label.HorizontalAlignment(HorizontalAlignment::Center);
        button.Content(label);
        button.MinWidth(0); button.MinHeight(g_uiSettings.panelLayout==L"compact"?28:32);
        button.Padding(Thickness{2,4,2,4});
        button.CornerRadius(CornerRadius{8,8,8,8});
        button.BorderThickness(Thickness{0,0,0,0});
        button.Margin(Thickness{i?3.0:0.0,0,0,0});
        button.HorizontalAlignment(HorizontalAlignment::Stretch);
        auto token=button.Click([rate](IInspectable const&,RoutedEventArgs const&) {
            if (g_unloading || !g_panelShowHardwareControls || !g_connected.load() || !g_panelPollRateCanWrite || !g_dpiWakeEvent ||
                g_pollRate.load()<=0 || g_pollRate.load()==rate) return;
            int state=g_writeState.load();
            if (state==1 || !g_writeState.compare_exchange_strong(state,1)) return;
            g_requestedPollRate.store(rate);
            SetEvent(g_dpiWakeEvent);
            UpdateControlPanel();
        });
        g_panelPollRateButtons.emplace_back(button,token);
        g_panelPollRateLabels.push_back(label);
        Grid::SetColumn(button,static_cast<int>(i)); buttons.Children().Append(button);
    }
    g_panelPollRateRow.Children().Append(buttons);
    group.Children().Append(g_panelPollRateRow);
    panel.Children().Append(group);
}

void BuildControlPanel() {
    DestroyControlPanel();
    g_panelEnabled = g_uiSettings.flyoutEnabled;
    if (!g_panelEnabled) return;
    g_panelShowHardwareControls = g_uiSettings.panelShowHardwareControls;
    g_panelCanWrite = g_uiSettings.flyoutDpiWrite && g_uiSettings.dpiMonitoring;
    g_panelPollRateCanWrite = g_uiSettings.flyoutDpiWrite;
    g_panelStages = GetStageSnapshot().values;
    auto theme = g_uiSettings.panelTheme == L"match" ? g_uiSettings.osdTheme : g_uiSettings.panelTheme;
    const auto material = GetMouseTheme(theme);
    g_panelLight = material.light;
    COLORREF accent = GetOSDAccentColor();
    g_panelAccent = Color{255,GetRValue(accent),GetGValue(accent),GetBValue(accent)};
    g_panelNormal = g_panelLight ? Color{255,232,232,232} : (theme == L"oled" ? Color{255,24,24,24} : Color{255,46,46,49});
    try {
        g_flyout = Flyout();
        g_flyout.Placement(Windows::UI::Xaml::Controls::Primitives::FlyoutPlacementMode::Top);
        // The taskbar XAML island is smaller than the flyout itself.
        g_flyout.ShouldConstrainToRootBounds(false);
        g_flyout.AreOpenCloseAnimationsEnabled(false);
        StackPanel panel;
        panel.Width(g_uiSettings.flyoutWidth);
        panel.Spacing(g_uiSettings.panelLayout == L"compact" ? 6 : 10);
        panel.RequestedTheme(g_panelLight ? ElementTheme::Light : ElementTheme::Dark);
        Color background{255,GetRValue(material.background),GetGValue(material.background),GetBValue(material.background)};
        Brush backgroundBrush = SolidColorBrush(background);
        if (material.glass) {
            try {
                AcrylicBrush acrylic;
                acrylic.BackgroundSource(AcrylicBackgroundSource::HostBackdrop);
                acrylic.TintColor(background);
                acrylic.FallbackColor(background);
                acrylic.TintOpacity(GLASS_TINT_PERCENT / 100.0);
                // Lower luminosity lets the wallpaper influence the dark glass.
                try {
                    acrylic.TintLuminosityOpacity(box_value(material.luminosity).as<Windows::Foundation::IReference<double>>());
                } catch (...) {
                    Wh_Log(L"Panel Acrylic luminosity unavailable for theme %s",theme.c_str());
                }
                backgroundBrush = acrylic;
            } catch (...) {
                Wh_Log(L"Panel Acrylic unavailable; using solid background");
            }
        }
        Style style(winrt::xaml_typename<FlyoutPresenter>());
        style.Setters().Append(Setter(Control::BackgroundProperty(), backgroundBrush));
        style.Setters().Append(Setter(Control::PaddingProperty(), box_value(Thickness{14,12,14,12})));
        double radius = 16;
        style.Setters().Append(Setter(Control::CornerRadiusProperty(), box_value(CornerRadius{radius,radius,radius,radius})));
        style.Setters().Append(Setter(Control::BorderBrushProperty(), SolidColorBrush(g_panelLight ? Color{255,210,210,210} : Color{255,73,73,78})));
        double border = g_panelLight ? 1.0 : 0.0;
        style.Setters().Append(Setter(Control::BorderThicknessProperty(), box_value(Thickness{border,border,border,border})));
        g_flyout.FlyoutPresenterStyle(style);
        Grid header;
        ColumnDefinition left; left.Width(GridLength{1,GridUnitType::Star});
        ColumnDefinition right; right.Width(GridLength{1,GridUnitType::Auto});
        header.ColumnDefinitions().Append(left); header.ColumnDefinitions().Append(right);
        if (g_uiSettings.panelShowName) {
            auto title=PanelText(14,true); title.Text(L"DeathAdder V2 X");
            header.Children().Append(title);
        }
        const auto stableButtonTemplate = CreateStablePanelButtonTemplate();
        g_panelRefresh = Button();
        if (stableButtonTemplate) g_panelRefresh.Template(stableButtonTemplate);
        FontIcon refreshIcon; refreshIcon.Glyph(L"\uE72C");
        refreshIcon.FontFamily(FontFamily(L"Segoe MDL2 Assets")); refreshIcon.FontSize(13);
        g_panelRefresh.Content(refreshIcon);
        g_panelRefresh.Padding(Thickness{6,4,6,4});
        g_panelRefresh.CornerRadius(CornerRadius{8,8,8,8});
        g_panelRefresh.Background(SolidColorBrush(Color{0,0,0,0}));
        g_panelRefresh.BorderThickness(Thickness{0,0,0,0});
        ToolTipService::SetToolTip(g_panelRefresh, box_value(L"Refresh"));
        g_panelRefreshToken = g_panelRefresh.Click([](IInspectable const&, RoutedEventArgs const&) {
            if (!g_unloading && g_wakeEvent) { if (g_writeState.load()!=1) g_writeState=0; g_stageRefresh=true; g_pollRateRefresh=true; SetEvent(g_wakeEvent); }
        });
        // Share one compact action group across all three panel layouts.
        // When the device name is hidden, BuildPanelMetrics hosts this group.
        g_panelEditButton=Button();
        if (stableButtonTemplate) g_panelEditButton.Template(stableButtonTemplate);
        FontIcon editIcon;
        editIcon.Glyph(L"\uE70F");
        editIcon.FontFamily(FontFamily(L"Segoe MDL2 Assets"));
        editIcon.FontSize(13);
        editIcon.Foreground(SolidColorBrush(g_panelLight ? Color{255,30,30,30} : Color{255,245,245,245}));
        g_panelEditButton.Content(editIcon);
        g_panelEditButton.Padding(Thickness{6,4,6,4});
        g_panelEditButton.CornerRadius(CornerRadius{8,8,8,8});
        g_panelEditButton.Background(SolidColorBrush(Color{0,0,0,0}));
        g_panelEditButton.BorderThickness(Thickness{0,0,0,0});
        g_panelEditButton.Visibility(Visibility::Collapsed);
        ToolTipService::SetToolTip(g_panelEditButton, box_value(L"Edit DPI stages"));
        g_panelEditToken=g_panelEditButton.Click([](IInspectable const&,RoutedEventArgs const&) { OpenStageEditor(); });
        refreshIcon.Foreground(SolidColorBrush(g_panelLight ? Color{255,30,30,30} : Color{255,245,245,245}));
        StackPanel actions;
        actions.Orientation(Orientation::Horizontal);
        actions.VerticalAlignment(VerticalAlignment::Center);
        actions.Children().Append(g_panelEditButton);
        actions.Children().Append(g_panelRefresh);
        if (g_uiSettings.panelShowName) {
            Grid::SetColumn(actions,1); header.Children().Append(actions);
            panel.Children().Append(header);
        }
        BuildPanelMetrics(panel, actions);
        g_panelStageGrid=Grid();
        RebuildPanelStages(GetStageSnapshot().values);
        panel.Children().Append(g_panelStageGrid);
        g_panelEditor=StackPanel(); g_panelEditor.Spacing(6); g_panelEditor.Visibility(Visibility::Collapsed);
        panel.Children().Append(g_panelEditor);
        BuildPanelPollRate(panel,stableButtonTemplate);
        g_panelStatus = PanelCaption(L"");
        g_panelStatus.TextWrapping(TextWrapping::Wrap);
        g_panelStatus.Visibility(Visibility::Collapsed);
        panel.Children().Append(g_panelStatus);
        g_flyout.Content(panel);
        g_panelOpenedToken = g_flyout.Opened([](IInspectable const&, IInspectable const&) {
            g_panelOpen=true; g_stageRefresh=true; g_pollRateRefresh=true; UpdateControlPanel();
            if (!g_unloading && g_dpiWakeEvent) SetEvent(g_dpiWakeEvent);
        });
        g_panelClosedToken = g_flyout.Closed([](IInspectable const&, IInspectable const&) {
            g_panelOpen=false; CloseStageEditor();
            if (!g_unloading && g_dpiWakeEvent) SetEvent(g_dpiWakeEvent);
        });
        UpdateControlPanel();
    } catch (...) {
        Wh_Log(L"Control panel creation failed; click will refresh instead");
        DestroyControlPanel();
    }
}

Grid BuildWidget() {
    Grid widget;

    widget.Name(
        L"WindhawkRazerBatteryWidget"
    );

    // No fixed width: XAML measures the entire horizontal content.
    widget.HorizontalAlignment(HorizontalAlignment::Center);
    widget.Margin(Thickness{static_cast<double>(g_uiSettings.taskbarMarginLeft), 0,
                            static_cast<double>(g_uiSettings.taskbarMarginRight), 0});

    widget.VerticalAlignment(
        VerticalAlignment::Stretch
    );

    widget.Background(
        SolidColorBrush(
            Color{0, 0, 0, 0}
        )
    );

    g_content = StackPanel();
    g_content.Orientation(Orientation::Horizontal);
    g_content.Spacing(static_cast<double>(g_uiSettings.taskbarSpacing));
    TranslateTransform alignment;
    alignment.Y(static_cast<double>(g_uiSettings.taskbarVerticalOffset));
    g_content.RenderTransform(alignment);

    g_content.HorizontalAlignment(
        HorizontalAlignment::Center
    );

    g_content.VerticalAlignment(
        VerticalAlignment::Center
    );

    // A non-interactive rounded layer sits behind the indicator contents.
    // Keep the existing outer margins and vertical alignment of the content.
    widget.Padding(Thickness{4, 0, 4, 0});
    g_trayHover = Border();
    g_trayHover.CornerRadius(CornerRadius{6, 6, 6, 6});
    g_trayHover.HorizontalAlignment(HorizontalAlignment::Stretch);
    g_trayHover.VerticalAlignment(VerticalAlignment::Stretch);
    g_trayHover.IsHitTestVisible(false);
    // Extend into the horizontal padding so the highlight surrounds the text.
    g_trayHover.Margin(Thickness{-4, 4, -4, 4});
    widget.Children().Append(g_trayHover);
    widget.Children().Append(g_content);

    g_trayEnterToken = widget.PointerEntered(
        [](IInspectable const& sender, PointerRoutedEventArgs const&) {
            if (g_unloading || !g_trayHover) return;
            try {
                auto element = sender.try_as<FrameworkElement>();
                const bool light = element && element.ActualTheme() == ElementTheme::Light;
                // Subtle neutral fill, matching the taskbar's light/dark theme.
                g_trayHover.Background(SolidColorBrush(light
                    ? Color{15, 0, 0, 0} : Color{18, 255, 255, 255}));
            } catch (...) {
                Wh_Log(L"Taskbar hover update failed");
            }
        });
    g_hasTrayEnterToken = true;
    g_trayExitToken = widget.PointerExited(
        [](IInspectable const&, PointerRoutedEventArgs const&) {
            if (!g_unloading) {
                try { ClearTrayHover(); } catch (...) {}
            }
        });
    g_hasTrayExitToken = true;

    BuildControlPanel();

    g_tapToken = widget.Tapped(
        [](IInspectable const&,
           TappedRoutedEventArgs const& args) {

            if (!g_unloading) {
                try {
                    if (g_panelEnabled && g_flyout && g_widget) {
                        if (g_flyout.IsOpen()) g_flyout.Hide();
                        else { UpdateControlPanel(); g_panelOpen = true; g_flyout.ShowAt(g_widget); if (g_dpiWakeEvent) SetEvent(g_dpiWakeEvent); }
                    } else if (g_wakeEvent) SetEvent(g_wakeEvent);
                } catch (...) {
                    g_panelOpen = false;
                    Wh_Log(L"Control panel show failed");
                    if (g_wakeEvent) SetEvent(g_wakeEvent);
                }
            }
            args.Handled(true);
        }
    );

    g_hasTapToken = true;

    return widget;
}

// ==========================================
// REMOVE WIDGET
// ==========================================

void RemoveWidget() {
    DestroyControlPanel();
    if (g_widget) {
        if (g_hasTrayEnterToken) {
            try { g_widget.PointerEntered(g_trayEnterToken); } catch (...) {}
        }
        if (g_hasTrayExitToken) {
            try { g_widget.PointerExited(g_trayExitToken); } catch (...) {}
        }
    }
    g_hasTrayEnterToken = false;
    g_hasTrayExitToken = false;
    g_trayHover = nullptr;
    if (g_widget && g_hasTapToken) {
        try {
            g_widget.Tapped(g_tapToken);
        } catch (...) {
        }

        g_hasTapToken = false;
    }

    if (g_parent && g_widget) {
        try {
            uint32_t index = 0;

            if (g_parent.Children().IndexOf(
                    g_widget, index)) {

                g_parent.Children().RemoveAt(index);
            }
        } catch (...) {
            Wh_Log(L"Widget removal failed");
        }
    }

    if (g_parent && g_column) {
        try {
            auto grid = g_parent.try_as<Grid>();

            uint32_t index = 0;

            if (grid &&
                grid.ColumnDefinitions().IndexOf(
                    g_column, index)) {

                auto children = grid.Children();

                for (uint32_t i = 0;
                     i < children.Size();
                     i++) {

                    auto child =
                        children.GetAt(i)
                            .try_as<FrameworkElement>();

                    if (!child)
                        continue;

                    int column =
                        Grid::GetColumn(child);

                    if (column >
                        static_cast<int>(index)) {

                        Grid::SetColumn(
                            child, column - 1
                        );
                    }
                }

                grid.ColumnDefinitions().RemoveAt(
                    index
                );
            }
        } catch (...) {
            Wh_Log(L"Grid restoration failed");
        }
    }

    g_trayDpi = nullptr;
    g_lastTooltip.clear();
    g_trayInitialized = false;
    g_content = nullptr;
    g_widget = nullptr;
    g_column = nullptr;
    g_parent = nullptr;
}

// ==========================================
// ATTACH NATIVE XAML WIDGET
// ==========================================

// Only insert at a boundary between independent tray elements. Never split a
// spanning system control or add an overlay that would obscure its hit target.
// Prefer the actual named tray button, not its template-dependent descendants.
// A collapsed secondary clock stack is present on many primary taskbars.
int TrayAnchorPriority(FrameworkElement const& child, bool clock) {
    if (!child || child.Visibility() == Visibility::Collapsed) return 0;
    auto name = child.Name();
    if (clock) {
        if (name == L"NotificationCenterButton") return 100;
        if (name == L"ClockButton" || name == L"DateTimeButton") return 95;
        if (name == L"SecondaryClockStack" && child.ActualWidth() > 0) return 90;
        if (FindChildByName(child, L"NotificationCenterButton") ||
            FindChildByName(child, L"ClockButton")) return 80;
        if (FindChildByName(child, L"TimeInnerTextBlock") ||
            FindChildByName(child, L"DateInnerTextBlock") ||
            FindChildByName(child, L"DateTimeIcon") ||
            FindChildByName(child, L"DateTimeIconContent") ||
            FindChildByClass(child, L"SystemTray.DateTimeIconView")) return 70;
        return 0;
    }
    if (name == L"ControlCenterButton" || name == L"QuickSettingsButton") return 100;
    if (FindChildByName(child, L"ControlCenterButton") ||
        FindChildByName(child, L"QuickSettingsButton") ||
        FindChildByClass(child, L"SystemTray.ControlCenterButton")) return 80;
    return 0;
}

uint32_t TrayInsertIndex(Panel const& panel, Grid const& grid) {
    auto children = panel.Children();
    const uint32_t count = grid ? grid.ColumnDefinitions().Size() : children.Size();
    auto position = g_uiSettings.taskbarPosition;
    if (position == L"beforeTray") return 0;
    if (position == L"afterTray") return count;
    if (position != L"beforeClock" && position != L"beforeQuick") return 0;

    const bool clock = position == L"beforeClock";
    int bestPriority = 0;
    uint32_t bestIndex = 0;
    for (uint32_t i = 0; i < children.Size(); ++i) {
        auto child = children.GetAt(i).try_as<FrameworkElement>();
        int priority = TrayAnchorPriority(child, clock);
        if (priority <= bestPriority) continue;
        uint32_t insertion = i;
        if (grid) {
            int col = Grid::GetColumn(child);
            if (col < 0 || static_cast<uint32_t>(col) >= count) continue;
            // Do not split spanning controls or insert inside shared cells.
            bool safe = true;
            for (uint32_t j = 0; j < children.Size(); ++j) {
                auto other = children.GetAt(j).try_as<FrameworkElement>();
                if (!other || j == i) continue;
                int start = Grid::GetColumn(other);
                int span = Grid::GetColumnSpan(other);
                if ((start < col && start + span > col) ||
                    (start == col && other.Visibility() != Visibility::Collapsed)) {
                    safe = false;
                    break;
                }
            }
            if (!safe) continue;
            insertion = static_cast<uint32_t>(col);
        }
        bestPriority = priority;
        bestIndex = insertion;
    }
    if (bestPriority > 0) {
        Wh_Log(L"Tray position %s resolved to index %u (priority %d)",
               position.c_str(), bestIndex, bestPriority);
        return bestIndex;
    }
    Wh_Log(L"Requested tray anchor %s unavailable; using before system tray", position.c_str());
    for (uint32_t i = 0; i < children.Size(); ++i) {
        auto child = children.GetAt(i).try_as<FrameworkElement>();
        if (child) {
            Wh_Log(L"Tray child %u: name=%s class=%s column=%d span=%d visible=%d",
                   i, child.Name().c_str(), get_class_name(child).c_str(),
                   Grid::GetColumn(child), Grid::GetColumnSpan(child),
                   child.Visibility() == Visibility::Visible ? 1 : 0);
        }
    }
    return 0;
}

bool AttachWidget(HWND hwnd) {
    try {
        auto xamlRoot =
            GetTaskbarXamlRoot(hwnd);

        if (!xamlRoot)
            return false;

        auto root =
            xamlRoot.Content()
                .try_as<FrameworkElement>();

        if (!root)
            return false;

        auto trayFrame =
            FindChildByClass(
                root,
                L"SystemTray.SystemTrayFrame"
            );

        auto target =
            FindChildByName(
                trayFrame ? trayFrame : root,
                L"SystemTrayFrameGrid"
            );

        if (!target) {
            Wh_Log(
                L"SystemTrayFrameGrid not found"
            );

            return false;
        }

        auto panel = target.try_as<Panel>();

        if (!panel)
            return false;

        auto grid = panel.try_as<Grid>();
        auto stack = panel.try_as<StackPanel>();

        if (!grid && !stack)
            return false;

        if (stack &&
            stack.Orientation() !=
                Orientation::Horizontal)
            return false;

        RemoveWidget();

        g_parent = panel;
        g_widget = BuildWidget();

        if (grid) {
            auto definitions =
                grid.ColumnDefinitions();

            if (definitions.Size() == 0) {
                RemoveWidget();
                return false;
            }

            ColumnDefinition column;

            column.Width(
                GridLength{
                    1.0, GridUnitType::Auto
                }
            );

            const uint32_t insertion = TrayInsertIndex(panel, grid);
            definitions.InsertAt(insertion, column);

            g_column = column;

            auto children = grid.Children();

            for (uint32_t i = 0;
                 i < children.Size();
                 i++) {

                auto child =
                    children.GetAt(i)
                        .try_as<FrameworkElement>();

                if (!child)
                    continue;

                int oldColumn =
                    Grid::GetColumn(child);

                if (oldColumn >= static_cast<int>(insertion))
                    Grid::SetColumn(child, oldColumn + 1);
            }

            Grid::SetColumn(g_widget, static_cast<int>(insertion));

            children.Append(g_widget);

        } else {
            panel.Children().InsertAt(
                TrayInsertIndex(panel, grid), g_widget
            );
        }

        UpdateWidget();

        Wh_Log(
            L"Native XAML battery widget attached"
        );

        return true;

    } catch (hresult_error const& error) {
        Wh_Log(
            L"XAML attach error: 0x%08X %s",
            static_cast<uint32_t>(error.code()),
            error.message().c_str()
        );

    } catch (...) {
        Wh_Log(L"XAML attach failed");
    }

    RemoveWidget();

    return false;
}

void CheckBatteryWarning(int battery) {
    if (battery < 0)
        return;

    if (battery > g_settings.lowThreshold) {
        g_batteryWarning = false;
        return;
    }

    if (g_settings.notifications &&
        !g_batteryWarning) {

        ShowLowBatteryOSD(battery);

        g_batteryWarning = true;
    }
}

// ==========================================
// CONFIRMED BATTERY VALUE
// ==========================================

void PublishBattery(
    int battery
) {
    if (battery < 0 || battery > 100)
        return;

    const int previous = g_battery.exchange(battery);

    g_lastValidBattery = battery;

    CheckBatteryWarning(battery);

    if (previous != battery) Wh_Log(L"Confirmed battery level: %d%%", battery);
}

// ==========================================
// UI UPDATE
// ==========================================

struct UpdateRequest {
    HWND hwnd;
    bool rebuild;
    bool refreshBattery;
    bool refreshDpi;
    const Settings& settings;
    bool success = false;
};

void UpdateOnUiThread(void* parameter) {
    if (g_unloading)
        return;

    auto& request =
        *static_cast<UpdateRequest*>(parameter);

    try {
        bool attached = false;

        if (g_widget && g_parent) {
            uint32_t index = 0;

            attached =
                g_widget.XamlRoot() &&
                g_parent.Children().IndexOf(
                    g_widget, index
                );
        }

        if (!attached || request.rebuild) {
            g_uiSettings = request.settings;
            if (!AttachWidget(request.hwnd)) return;

        } else if (request.refreshBattery) {
            UpdateWidget();

        } else if (request.refreshDpi) {
            UpdateTrayDpi();
            UpdateTooltip();
        }
        if (g_flyout && g_panelOpen.load()) UpdateControlPanel();
        request.success = true;

    } catch (...) {
        Wh_Log(L"Widget update failed");
    }
}

// ==========================================
// PROCESS DPI RESULT
// ==========================================

bool ProcessDpiResult(
    DpiResult const& result, bool suppressOSD = false
) {
    if (!result.valid())
        return false;

    int previousX = g_dpiX.load();
    int previousY = g_dpiY.load();

    bool firstReading =
        previousX < 0 || previousY < 0;

    bool changed =
        previousX != result.x ||
        previousY != result.y;

    if (!changed)
        return false;

    g_lastDpiChange = GetTickCount64();
    g_dpiX.store(result.x);
    g_dpiY.store(result.y);

    if (g_settings.dpiOSD && !suppressOSD && !g_panelOpen.load() &&
        (!firstReading ||
         g_settings.dpiShowOnStartup)) {

        ShowDpiOSD(result.x, result.y);
    }

    return true;
}

// ==========================================
// BATTERY RECONNECTION VERIFICATION
// ==========================================

struct BatteryVerification {
    bool active = false;

    ULONGLONG startedAt = 0;
    ULONGLONG nextRead = 0;

    int stage = 0;
    int retryCount = 0;

    int latestValid = -1;
    int latestNonFull = -1;

    int fullReadCount = 0;

    void Start(int initialBattery) {
        active = true;

        startedAt = GetTickCount64();
        nextRead = startedAt + 500;

        stage = 0;
        retryCount = 0;

        latestValid = initialBattery;

        latestNonFull =
            initialBattery >= 0 &&
            initialBattery < 100
            ? initialBattery
            : -1;

        fullReadCount = 0;

        g_batteryVerifying = true;

        Wh_Log(
            L"Battery verification started: initial=%d%%",
            initialBattery
        );
    }

    void Reset() {
        active = false;

        startedAt = 0;
        nextRead = 0;

        stage = 0;
        retryCount = 0;

        latestValid = -1;
        latestNonFull = -1;

        fullReadCount = 0;

        g_batteryVerifying = false;
    }
};

// ==========================================
// MAIN WORKER THREAD
// ==========================================

DWORD WINAPI WorkerThread(LPVOID) {
    bool apartmentInitialized = false;

    try {
        init_apartment(
            apartment_type::multi_threaded
        );

        apartmentInitialized = true;

    } catch (...) {
        Wh_Log(L"WinRT apartment init failed");
    }

    Gdiplus::GdiplusStartupInput gdiplusInput;

    if (Gdiplus::GdiplusStartup(
            &g_gdiplusToken,
            &gdiplusInput,
            nullptr
        ) != Gdiplus::Ok) {

        g_gdiplusToken = 0;

        Wh_Log(L"GDI+ initialization failed");
    }

    LoadSettings();
    SystemAccentWatcher accentWatcher;
    accentWatcher.Configure(apartmentInitialized);
    accentWatcher.Refresh();

    ULONGLONG nextBatteryRead = 0;
    ULONGLONG nextDpiRead = 0;
    ULONGLONG nextStageRead = 0;
    ULONGLONG nextPollRateRead = 0;
    ULONGLONG nextTaskbarCheck = 0;
    ULONGLONG nextDpiUiUpdate = 0;
    bool pendingDpiUi = false;
    bool pendingBatteryUi = false;
    ULONGLONG nextUiRetry = 0;

    bool forceRefresh = true;
    bool rebuild = true;

    bool hasConnectedBefore = false;

    int dpiFailures = 0;

    BatteryVerification verification;

    HANDLE events[] = {
        g_stopEvent,
        g_wakeEvent,
        g_dpiWakeEvent
    };

    MSG message{};

    PeekMessageW(
        &message,
        nullptr,
        0,
        0,
        PM_NOREMOVE
    );

    StartHidNotifications();

    if (g_settings.dpiMonitoring &&
        g_settings.dpiOSD) {

        CreateOSDWindow();
    }

    while (!g_unloading) {
        while (PeekMessageW(
                &message,
                nullptr,
                0,
                0,
                PM_REMOVE)) {

            if (message.message == WM_QUIT)
                break;

            TranslateMessage(&message);
            DispatchMessageW(&message);
        }

        // ==================================
        // SETTINGS CHANGED
        // ==================================

        if (g_settingsChanged.exchange(false)) {
            const bool followedWindows = g_settings.dpiOSDColor == 14;
            LoadSettings();
            if (followedWindows != (g_settings.dpiOSDColor == 14))
                accentWatcher.Configure(apartmentInitialized);
            accentWatcher.Refresh();

            rebuild = true;
            nextUiRetry = 0;
            forceRefresh = true;

            // Keep the low-battery latch across settings changes. A confirmed
            // battery reading above the configured threshold re-arms it.
            HideOSD(); // Old material/geometry must not survive a settings change.

            if (!g_settings.dpiMonitoring) {
                g_dpiX = -1;
                g_dpiY = -1;

                HideOSD();

            } else if (g_settings.dpiOSD) {
                CreateOSDWindow();
            }

            dpiFailures = 0;
            nextDpiRead = 0;
        }

        // Consume coalesced system events without changing any HID deadlines.
        if (g_systemAccentDirty.exchange(false) && g_settings.dpiOSDColor == 14 &&
            accentWatcher.Refresh()) {
            if (g_osdHideAt && g_osdWindow) RenderOSD();
            if (g_panelOpen.load()) nextTaskbarCheck = 0;
        }

        ULONGLONG now = GetTickCount64();

        bool batteryChanged = false;
        const int batteryAtIterationStart = g_battery.load();
        bool dpiChanged = false;
        bool pollRateChanged = false;
        if (g_hidRemovalPending.exchange(false)) {
            const bool wasConnected = g_connected.exchange(false);
            g_batteryDisconnectConfirmed = true;
            ClearHidCache();
            verification.Reset();
            g_battery = -1;
            g_dpiX = -1;
            g_dpiY = -1;
            ResetStageSnapshot();
            g_stageRefresh = true;
            g_pollRate = 0;
            g_pollRateRefresh = true;
            if (wasConnected || batteryAtIterationStart != -1) batteryChanged = true;
            dpiChanged = wasConnected;
            HideOSD();
            nextBatteryRead = 0;
            nextDpiRead = 0;
        }
        if (g_hidArrivalPending.exchange(false)) {
            nextBatteryRead = 0;
        }
        // Process UI requests on the same thread as all HID reads.
        if (g_panelOpen.load() && g_osdHideAt) HideOSD();
        StageEdit edit;
        { std::lock_guard<std::mutex> lock(g_stageMutex); edit=std::move(g_stageEdit); g_stageEdit={}; }
        int requested = g_requestedDpi.exchange(0);
        int requestedRate=g_requestedPollRate.exchange(0);
        bool wroteDpi = requested > 0 || !edit.after.empty();
        const bool wrotePollRate=requestedRate>0;
        if (wrotePollRate) {
            bool verified=false;
            int actual=0;
            if (g_connected.load() && g_settings.flyoutDpiWrite)
                actual=WriteAndVerifyPollRate(requestedRate,verified);
            pollRateChanged = g_pollRate.exchange(actual) != actual;
            g_writeState=verified?2:5;
            nextPollRateRead=GetTickCount64()+30000;
            nextTaskbarCheck=0;
            now=GetTickCount64();
        }
        if (!edit.after.empty()) {
            bool verified=false;
            if (g_connected.load() && g_settings.dpiStagesAuto && g_settings.flyoutDpiWrite && g_settings.dpiMonitoring) {
                auto actual=WriteStageTable(edit,verified);
                if (actual.hardware) PublishStageSnapshot(actual); else ResetStageSnapshot();
                auto dpi=ReadDpi(); if (dpi.valid()) ProcessDpiResult(dpi,true);
            }
            g_writeState=verified?2:4;
            dpiChanged=true; nextTaskbarCheck=0;
            nextDpiRead=GetTickCount64()+100; nextStageRead=GetTickCount64()+30000;
            now=GetTickCount64();
        } else if (wroteDpi) {
            bool verified = false;
            auto stages=GetStageSnapshot();
            if (g_connected.load() && g_settings.flyoutDpiWrite && g_settings.dpiMonitoring &&
                std::find(stages.values.begin(),stages.values.end(),requested)!=stages.values.end()) {
                auto actual = WriteAndVerifyDpi(requested,verified);
                if (actual.valid()) dpiChanged = ProcessDpiResult(actual, true);
            }
            g_writeState = verified ? 2 : 3;
            // A SET readback must not be followed by another GET in this iteration.
            g_lastDpiChange = GetTickCount64();
            nextDpiRead = GetTickCount64() + 100;
            now = GetTickCount64();
            // Ensure panel reflects result even if actual DPI did not change.
            nextTaskbarCheck = 0;
        }

        // ==================================
        // DPI POLLING
        // ==================================

        if (!wroteDpi && !wrotePollRate && g_settings.dpiMonitoring &&
            g_connected.load() &&
            (forceRefresh ||
             now >= nextDpiRead)) {

            ULONGLONG dpiStartedAt =
                GetTickCount64();

            // QueryHidDpi already validates the command, CRC and DPI range.
            // Publish the newest valid sample without a blocking debounce.
            // A rapid burst may not produce two equal samples; waiting for
            // them would suppress the OSD until the user stops switching.
            DpiResult result = ReadDpi();
            if (result.valid()) {
                dpiFailures = 0;

                bool physicalChange = ProcessDpiResult(result);
                if (physicalChange && g_writeState.load() != 1 && g_writeState.load() != 4 && g_writeState.load() != 5) g_writeState = 0;
                dpiChanged = physicalChange || dpiChanged;

                const ULONGLONG sampledAt = GetTickCount64();
                const ULONGLONG sinceChange = sampledAt - g_lastDpiChange;
                int interval = g_settings.dpiPollInterval;
                if (sinceChange < 1500) {
                    interval = std::min(interval, 100);
                } else if (g_settings.adaptiveDpi && !g_panelOpen.load() &&
                           sinceChange > 30000) {
                    interval = std::max(interval, 750);
                }
                // Maintain start-to-start cadence, but never issue another
                // request in a tight loop if a HID call itself was slow.
                nextDpiRead = std::max(dpiStartedAt + static_cast<ULONGLONG>(interval),
                                       sampledAt + 5ULL);

            } else {
                dpiFailures++;

                if (dpiFailures == 1) {
                    Wh_Log(
                        L"DPI query unsuccessful"
                    );
                }

                if (dpiFailures >= 3 &&
                    !verification.active) {

                    nextBatteryRead = 0;
                }

                int retryInterval =
                    dpiFailures >= 3
                    ? std::max(
                        1000,
                        g_settings.dpiPollInterval
                    )
                    : g_settings.dpiPollInterval;

                nextDpiRead =
                    GetTickCount64() +
                    retryInterval;
            }
        }

        // ==================================
        // NORMAL BATTERY POLLING
        // ==================================

        now = GetTickCount64();

        if (!verification.active &&
            (forceRefresh ||
             now >= nextBatteryRead)) {

            int previousBattery =
                g_battery.load();

            int battery = ReadBattery();

            if (battery >= 0) {
                if (!g_connected.load()) {
                    g_connected = true;

                    // Re-arm the warning only after a valid battery sample
                    // confirms the device has returned. A single failed HID
                    // query never sets this flag.
                    if (g_batteryDisconnectConfirmed) {
                        g_batteryWarning = false;
                        g_batteryDisconnectConfirmed = false;
                    }

                    if (hasConnectedBefore) {
                        Wh_Log(L"Mouse reconnected");
                    } else {
                        Wh_Log(L"Mouse connected");
                    }

                    hasConnectedBefore = true;

                    g_battery.store(
                        g_lastValidBattery
                    );

                    verification.Start(battery);

                    batteryChanged = true;

                    nextDpiRead = 0;
                    nextStageRead = 0; g_stageRefresh=true;
                    g_pollRate=0; g_pollRateRefresh=true; nextPollRateRead=0;
                    dpiFailures = 0;

                } else if (
                    battery == 100 &&
                    g_lastValidBattery >= 0 &&
                    g_lastValidBattery < 100
                ) {
                    verification.Start(battery);

                    batteryChanged = true;

                } else {
                    PublishBattery(battery);

                    batteryChanged =
                        previousBattery != battery ||
                        forceRefresh;
                }

                nextBatteryRead =
                    GetTickCount64() +
                    g_settings.refreshInterval *
                        1000ULL;

            } else {
                bool wasConnected =
                    g_connected.exchange(false);

                if (wasConnected) {
                    Wh_Log(
                        L"Mouse disconnected or sleeping"
                    );

                    batteryChanged = true;

                    g_dpiX = -1;
                    g_dpiY = -1;
                    ResetStageSnapshot(); g_stageRefresh=true;
                    g_pollRate=0; g_pollRateRefresh=true; nextPollRateRead=0;

                    dpiChanged = true;

                    HideOSD();
                }

                g_battery = -1;

                verification.Reset();

                nextBatteryRead =
                    GetTickCount64() +
                    g_settings.reconnectInterval *
                        1000ULL;
            }
        }

        // ==================================
        // BATTERY VERIFICATION
        // ==================================

        now = GetTickCount64();

        if (verification.active &&
            g_connected.load() &&
            now >= verification.nextRead) {

            int sample = ReadBattery();

            Wh_Log(
                L"Battery verification stage %d: %d%%",
                verification.stage + 1,
                sample
            );

            if (sample >= 0) {
                verification.latestValid = sample;

                if (sample < 100) {
                    verification.latestNonFull =
                        sample;

                    verification.fullReadCount = 0;

                    PublishBattery(sample);

                    batteryChanged = true;

                } else {
                    verification.fullReadCount++;
                }
            }

            verification.stage++;

            if (verification.stage == 1) {
                verification.nextRead =
                    verification.startedAt + 1500;

            } else if (verification.stage == 2) {
                verification.nextRead =
                    verification.startedAt + 3000;

            } else {
                int confirmedBattery = -1;

                if (sample >= 0 &&
                    sample < 100) {

                    confirmedBattery = sample;

                } else if (
                    verification.latestNonFull >= 0
                ) {
                    confirmedBattery =
                        verification.latestNonFull;

                } else if (
                    verification.fullReadCount >= 2 &&
                    sample == 100
                ) {
                    confirmedBattery = 100;

                } else if (
                    verification.latestValid >= 0 &&
                    verification.latestValid < 100
                ) {
                    confirmedBattery =
                        verification.latestValid;
                }

                if (confirmedBattery >= 0) {
                    PublishBattery(confirmedBattery);

                    verification.Reset();

                    batteryChanged = true;

                    nextBatteryRead =
                        GetTickCount64() +
                        g_settings.refreshInterval *
                            1000ULL;

                    if (sample < 0 ||
                        sample != confirmedBattery) {

                        nextBatteryRead =
                            GetTickCount64() + 3000;
                    }

                } else if (
                    verification.retryCount < 3
                ) {
                    verification.retryCount++;

                    verification.nextRead =
                        GetTickCount64() + 1000;

                } else {
                    verification.Reset();

                    batteryChanged = true;

                    nextBatteryRead =
                        GetTickCount64() + 3000;

                    Wh_Log(
                        L"Battery verification incomplete; retry scheduled"
                    );
                }
            }
        }

        // Do not insert additional HID traffic during rapid physical DPI changes.
        // Refresh on connect/open/manual refresh, otherwise at most every 30 s when idle.
        now=GetTickCount64();
        const bool panelNeedsStages = g_panelOpen.load() && g_stageRefresh.load();
        const bool stageRefreshDue = g_stageRefresh.load() || now >= nextStageRead;
        // Explicit panel refreshes can run immediately; a visible OSD gets
        // priority over all background stage-table requests.
        const bool stageReadAllowed = !g_osdHideAt &&
            (panelNeedsStages || now - g_lastDpiChange >= 1500 || nextStageRead == 0);
        if (!wroteDpi && !wrotePollRate && g_settings.dpiStagesAuto && g_settings.dpiMonitoring && g_connected.load() &&
            stageRefreshDue && stageReadAllowed) {
            g_stageRefresh.exchange(false);
            const bool hadHardware=GetStageSnapshot().hardware;
            auto table=ReadStageTable();
            if (table.hardware) {
                if (PublishStageSnapshot(table)) dpiChanged=true;
                if (!hadHardware) Wh_Log(L"Hardware DPI table: %u stages, active=%d",
                    static_cast<unsigned>(table.values.size()),table.active);
                nextStageRead=GetTickCount64()+30000;
            } else {
                // Keep the last confirmed table on transient failure; only fall back
                // when no table has been read in this connection.
                if (!hadHardware) Wh_Log(L"Hardware DPI table unavailable; using fallback stages");
                nextStageRead=GetTickCount64()+30000;
            }
        }
        // The tooltip also consumes the cached hardware rate. Refresh after
        // connection, on panel open/Refresh and infrequently while idle.
        // Do not compete with rapid DPI changes or a visible OSD.
        now=GetTickCount64();
        const bool pollPanelOpen = g_panelOpen.load();
        if (!wroteDpi && !wrotePollRate && !g_osdHideAt &&
            g_connected.load() && g_writeState.load()!=1 &&
            (pollPanelOpen || now - g_lastDpiChange >= 1500) &&
            (g_pollRateRefresh.load() || now>=nextPollRateRead)) {
            g_pollRateRefresh.exchange(false);
            const int actual=ReadPollRate();
            pollRateChanged = g_pollRate.exchange(actual)!=actual;
            if (pollRateChanged) nextTaskbarCheck=0;
            if (!actual && pollRateChanged) Wh_Log(L"Polling rate unavailable; controls hidden");
            nextPollRateRead=GetTickCount64()+(pollPanelOpen?30000ULL:60000ULL);
        }
        if (g_battery.load() != batteryAtIterationStart && g_osdHideAt &&
            g_osdWindow && g_settings.osdShowBattery)
            RenderOSD();
        forceRefresh = false;

        // ==================================
        // XAML WIDGET UPDATE
        // ==================================

        now = GetTickCount64();

        const bool panelOpen = g_panelOpen.load();
        const bool dpiConsumer = panelOpen || g_settings.taskbarShowDpi || g_settings.dpiInTooltip;
        pendingDpiUi = pendingDpiUi || (dpiConsumer && dpiChanged) || pollRateChanged;
        pendingBatteryUi = pendingBatteryUi || batteryChanged;
        if (now >= nextUiRetry && (rebuild ||
            pendingBatteryUi ||
            (pendingDpiUi && (panelOpen || now >= nextDpiUiUpdate)) ||
            now >= nextTaskbarCheck)) {
            bool uiUpdated = false;

            HWND hwnd =
                FindWindowW(
                    L"Shell_TrayWnd",
                    nullptr
                );

            if (hwnd) {
                DWORD processId = 0;

                GetWindowThreadProcessId(
                    hwnd, &processId
                );

                if (processId ==
                    GetCurrentProcessId()) {

                    if (g_taskbarWnd &&
                        g_taskbarWnd != hwnd &&
                        IsWindow(g_taskbarWnd)) {

                        RunOnTaskbarThread(
                            g_taskbarWnd,
                            [](void*) {
                                RemoveWidget();
                            }
                        );
                    }

                    if (g_taskbarWnd != hwnd)
                        rebuild = true;

                    g_taskbarWnd = hwnd;

                    UpdateRequest request{
                        hwnd,
                        rebuild,
                        pendingBatteryUi,
                        pendingDpiUi,
                        g_settings
                    };

                    if (RunOnTaskbarThread(
                            hwnd,
                            UpdateOnUiThread,
                            &request) && request.success) {

                        rebuild = false;
                        pendingDpiUi = false;
                        pendingBatteryUi = false;
                        uiUpdated = true;
                    }
                }
            }

            // Rate-limit closed-panel tooltip dispatches, not the OSD.
            const ULONGLONG uiDone = GetTickCount64();
            nextDpiUiUpdate = uiDone + 150;
            nextUiRetry = uiUpdated ? 0 : uiDone + 1000;
            nextTaskbarCheck = uiDone + (g_panelOpen.load() ? 250 : 1000);
        }

        // ==================================
        // OSD TIMEOUT
        // ==================================

        if (g_osdHideAt &&
            GetTickCount64() >= g_osdHideAt) {

            HideOSD();
        }

        // ==================================
        // DYNAMIC WORKER WAIT
        // ==================================

        now = GetTickCount64();

        ULONGLONG nextWake = now + 1000;
        nextWake = std::min(nextWake, std::max(nextTaskbarCheck, nextUiRetry));
        if (pendingDpiUi) nextWake = std::min(nextWake, std::max(nextDpiUiUpdate, nextUiRetry));
        if (pendingBatteryUi || rebuild) nextWake = std::min(nextWake, std::max(now, nextUiRetry));

        if (verification.active) {
            nextWake = std::min(
                nextWake,
                verification.nextRead
            );

        } else {
            nextWake = std::min(
                nextWake,
                nextBatteryRead
            );
        }

        if (g_settings.dpiMonitoring &&
            g_connected.load()) {

            nextWake = std::min(
                nextWake,
                nextDpiRead
            );
        }

        if (g_osdHideAt) {
            nextWake = std::min(
                nextWake,
                g_osdHideAt
            );
        }

        DWORD waitTime =
            nextWake > now
            ? static_cast<DWORD>(
                nextWake - now
            )
            : 1;

        waitTime = std::clamp<DWORD>(
            waitTime,
            1,
            1000
        );

        DWORD result =
            MsgWaitForMultipleObjects(
                ARRAYSIZE(events),
                events,
                FALSE,
                waitTime,
                QS_ALLINPUT
            );

        if (result == WAIT_OBJECT_0 ||
            result == WAIT_FAILED)
            break;

        if (result == WAIT_OBJECT_0 + 1) {
            forceRefresh = true;
            if (verification.active) verification.nextRead = 0;
        } else if (result == WAIT_OBJECT_0 + 2) {
            // Flyout open/close and DPI writes never force a battery query.
            nextDpiRead = 0;
            nextTaskbarCheck = 0;
        }
    }

    // ======================================
    // WORKER CLEANUP
    // ======================================

    accentWatcher.Stop();
    DestroyOSD();
    StopHidNotifications();

    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(
            g_gdiplusToken
        );

        g_gdiplusToken = 0;
    }

    if (g_taskbarWnd &&
        IsWindow(g_taskbarWnd)) {

        RunOnTaskbarThread(
            g_taskbarWnd,
            [](void*) {
                RemoveWidget();
            }
        );
    }

    verification.Reset();

    ClearHidCache();

    if (apartmentInitialized)
        uninit_apartment();

    return 0;
}

// ==========================================
// WINDHAWK INITIALIZATION
// ==========================================

BOOL Wh_ModInit() {
    Wh_Log(L"Razer Mouse Control v0.9.7.2 initializing");

    HWND shell = GetShellWindow();

    if (shell) {
        DWORD processId = 0;

        GetWindowThreadProcessId(
            shell, &processId
        );

        if (processId != GetCurrentProcessId())
            return FALSE;
    }


    g_unloading = false;
    g_settingsChanged = false;
    g_resolvedAccent.store(RGB(105,230,61));
    g_systemAccentDirty.store(false);
    g_requestedDpi = 0;
    g_pollRate=0; g_requestedPollRate=0; g_pollRateRefresh=true;
    { std::lock_guard<std::mutex> lock(g_stageMutex); g_stageEdit={}; g_stageSnapshot={}; g_fallbackStages.clear(); }
    g_stageRefresh=true;
    g_writeState = 0;
    g_panelOpen = false;

    g_batteryWarning = false;
    g_batteryDisconnectConfirmed = false;

    g_battery = -1;
    g_dpiX = -1;
    g_dpiY = -1;

    g_connected = false;
    g_batteryVerifying = false;

    g_lastValidBattery = -1;
    g_batteryFailures = 0;
    g_hidArrivalPending = false;
    g_hidRemovalPending = false;

    // The persistent HID handle is initialized and owned by WorkerThread.

    if (!ResolveTaskbarSymbols()) {
        if (g_taskbarModule) {
            FreeLibrary(g_taskbarModule);
            g_taskbarModule = nullptr;
        }

        return FALSE;
    }

    g_stopEvent = CreateEventW(
        nullptr, TRUE, FALSE, nullptr
    );

    g_wakeEvent = CreateEventW(
        nullptr, FALSE, FALSE, nullptr
    );

    g_dpiWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);

    if (!g_stopEvent || !g_wakeEvent || !g_dpiWakeEvent) {
        if (g_stopEvent)
            CloseHandle(g_stopEvent);

        if (g_wakeEvent)
            CloseHandle(g_wakeEvent);

        if (g_dpiWakeEvent) CloseHandle(g_dpiWakeEvent);
        g_dpiWakeEvent = nullptr;
        g_stopEvent = nullptr;
        g_wakeEvent = nullptr;

        FreeLibrary(g_taskbarModule);
        g_taskbarModule = nullptr;

        return FALSE;
    }

    return TRUE;
}

// ==========================================
// START WORKER
// ==========================================

void Wh_ModAfterInit() {
    g_workerThread = CreateThread(
        nullptr,
        0,
        WorkerThread,
        nullptr,
        0,
        nullptr
    );

    if (!g_workerThread)
        Wh_Log(L"Worker thread creation failed");
}

// ==========================================
// SETTINGS CHANGED
// ==========================================

void Wh_ModSettingsChanged() {
    g_settingsChanged = true;

    if (g_wakeEvent)
        SetEvent(g_wakeEvent);
}

// ==========================================
// PREPARE FOR UNLOAD
// ==========================================

// A plain infinite wait on a GUI thread can deadlock against the worker's
// synchronous taskbar dispatch. Service sent messages only, not queued input.
// Never detach a live worker: its code/resources belong to this mod.
void WaitForWorkerExit() {
    if (!g_workerThread) return;
    for (;;) {
        DWORD result = MsgWaitForMultipleObjectsEx(1, &g_workerThread, INFINITE,
                                                   QS_SENDMESSAGE, 0);
        if (result == WAIT_OBJECT_0) return;
        if (result == WAIT_OBJECT_0 + 1) {
            MSG msg{};
            PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
            continue;
        }
        Wh_Log(L"Worker message-aware wait failed; waiting for safe shutdown");
        WaitForSingleObject(g_workerThread, INFINITE);
        return;
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;

    if (g_stopEvent)
        SetEvent(g_stopEvent);

    if (g_workerThread) {
        WaitForWorkerExit();
    }
}

// ==========================================
// CLEANUP
// ==========================================

void Wh_ModUninit() {
    g_unloading = true;

    if (g_stopEvent)
        SetEvent(g_stopEvent);

    if (g_workerThread) {
        WaitForWorkerExit();

        CloseHandle(g_workerThread);

        g_workerThread = nullptr;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }

    if (g_dpiWakeEvent) {
        CloseHandle(g_dpiWakeEvent);
        g_dpiWakeEvent = nullptr;
    }

    if (g_taskbarModule) {
        FreeLibrary(g_taskbarModule);
        g_taskbarModule = nullptr;
    }

    g_taskbarWnd = nullptr;

    Wh_Log(
        L"Razer Mouse Control v0.9.7.2 stopped"
    );
}
