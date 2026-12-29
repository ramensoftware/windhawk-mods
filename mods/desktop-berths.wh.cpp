// ==WindhawkMod==
// @id              desktop-berths
// @name            Desktop Berths
// @description     Keeps pinned apps static (or hidden) and centers running apps grouped by virtual desktop (Windows 11, left or centered taskbar).
// @version 0.1.13
// @author          wurenrumian
// @github          https://github.com/wurenrumian
// @homepage        https://github.com/wurenrumian/Desktop-Berths
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lole32 -loleaut32 -lruntimeobject
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Berths

Separates **pinned** and **running** apps on the Windows 11 taskbar:

- **Left (Pinned zone)**: Keeps pinned apps in their original order with no
  running/active indicator (or hides the pinned zone entirely).
- **Middle (Running zone)**: Places **all** running apps (including running
  pinned apps) centered across the taskbar using native taskbar buttons, grouped
  by virtual desktop with optional hairline separators. A grouped button whose
  windows span several virtual desktops appears in each matching desktop group
  (native button in the current desktop's group, clickable clone icons in the
  other groups). The multi-window accent backing (e.g. the colored shadow in
  per-button themes) follows each desktop slice: hidden when that slice has
  only one window, and cloned onto clone icons when it has two or more.
- When a pinned app is running, its native button moves to the middle running
  zone (keeping hover preview, jump list, progress, and active indicator), while
  a static launcher proxy holds its original spot on the left. Clicking the
  proxy brings the app to the foreground (switching virtual desktops via UI
  Automation when needed).
- Drag a running taskbar button across virtual desktop groups to move only the
  windows on its source desktop group to that desktop (when enabled). If the
  moved app had focus, the active desktop follows it.

## Screenshots

![Windows 11 default theme, left-aligned taskbar](https://raw.githubusercontent.com/wurenrumian/Desktop-Berths/main/assets/screenshots/windows-default-left.png)

![Windows 11 default theme, centered taskbar](https://raw.githubusercontent.com/wurenrumian/Desktop-Berths/main/assets/screenshots/windows-default-centered.png)

![Matter theme, centered taskbar](https://raw.githubusercontent.com/wurenrumian/Desktop-Berths/main/assets/screenshots/matter-centered.png)

## Requirements

- Windows 11 (x64 or ARM64), primary horizontal bottom taskbar (**Left** or
  **Centered** Start alignment).
- **Settings > System > Multitasking > Desktops > "On the taskbar, show all
  open windows"** set to **All desktops** (this mod does not modify
  `VirtualDesktopTaskbarFilter`).

## Differences from similar mods

- **Taskbar Split** separates pinned and running apps into two zones with
  persistent user-ordered slots, but has no virtual-desktop awareness.
  Desktop Berths is built around per-virtual-desktop running groups (separators,
  optional empty desktop slots, centered layout, static pinned launchers and
  drag-to-move windows between desktops) and keeps Windows' native pinned order
  for `Win+1..9`; the two layout models do not combine into one set of options.
- **Taskbar collapse to running apps** only hides closed pinned icons; hiding
  pinned apps is one optional mode here, tied to the desktop grouping and proxy
  launchers.
- **Taskbar Zones** sorts apps into fixed zones without virtual-desktop
  grouping, centered layout, proxies or move-to-desktop.

## Compatibility

- Disabling or uninstalling immediately restores the native layout. Does not
  alter your Windows pinned list.
- Works out of the box with full-width **Windows 11 Taskbar Styler** themes
  (e.g. `TranslucentTaskbar`, `TintedGlass`, `Lucent`, `SunValley`) and
  per-button tile themes (e.g. **`Matter`**, `Squircle`, `Bubbles`,
  `CleanSlate`, `Plasma`, `Fluid`).
- Shrink-frame single-pill themes (e.g. `DockLike`, `TaskbarXII`, `Surface`,
  `Borderless`, `OS26_Liquid_Glass_*`) are partially supported: buttons will
  not overlap or misalign, but the theme's single capsule does not split into
  separate left and middle pills.
- Do not combine with other mods that reposition or resize taskbar buttons
  (e.g. `Taskbar Split`, `Taskbar Start Button Centered Origin`).
- Pinned apps that are running show a static proxy icon in the pinned zone,
  and apps spanning virtual desktops show clone icons in the non-current desktop
  groups. Both clones only handle left clicks (middle-click, hover previews and
  right-click jump lists are only available on the native button in the running
  zone).
- Dragging a button to another desktop group moves only the windows on the
  source desktop group; windows of the same app on other desktops stay in place
  (moving all windows is the fallback when desktop mapping is unavailable).

## License & Credits

Licensed under **GPL-3.0**. Adapted taskbar discovery, arrange hooks, view-model
bridging, and indicator suppression techniques from:

- [Taskbar Split](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-split.wh.cpp) (GPL-3.0, by Arkadiusz)
- [Taskbar App State Indicators](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-app-state-indicators.wh.cpp) (GPL-3.0)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- pinnedVisibility: static
  $name: Pinned apps (left-aligned taskbar)
  $description: Keep pinned apps visible on the left without running indicator, or hide them when Windows taskbar alignment is Left.
  $options:
  - static: Visible (static, no running indicator)
  - hidden: Hidden
- centeredPinnedVisibility: hidden
  $name: Pinned apps (centered taskbar)
  $description: Hide pinned apps by default or keep them static next to Start when Windows taskbar alignment is Centered.
  $options:
  - hidden: Hidden
  - static: Visible (static, no running indicator)
- groupSeparator: line
  $name: Desktop group separator
  $description: How groups of running apps for different virtual desktops are separated.
  $options:
  - line: Gap and line
  - gap: Gap
- separatorColor: auto
  $name: Separator line color
  $description: Color for desktop group separator lines. Auto follows the system taskbar light/dark theme.
  $options:
  - auto: Auto (system taskbar theme)
  - light: Light line
  - dark: Dark line
- showEmptyDesktops: false
  $name: Show empty desktops
  $description: Show placeholder slots (with spacing and separator lines when enabled) for virtual desktops that have no running apps. Turn off to hide empty desktops completely.
- dragToMoveDesktop: true
  $name: Drag across groups to move window to another virtual desktop
  $description: Drag a running taskbar button over another virtual desktop group to move the windows from its source desktop group there (follows focus if the moved app was active). Uses internal Windows COM interfaces with automatic fallback if unavailable. Same-group drag reordering remains available when this is off and is remembered until Explorer restarts.
*/
// ==/WindhawkModSettings==

// Copyright (c) 2026 Desktop Berths contributors
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU General Public License version 3 as published
// by the Free Software Foundation. This program is distributed WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE. See https://www.gnu.org/licenses/gpl-3.0.html.
//
// Taskbar discovery (CTaskBand/TaskbarHost/XamlRoot), system-button
// identification, XAML arrange positioning, the TaskListButton running-state
// hook and the taskbar-window subclass/refresh technique are adapted from
// Taskbar Split (v0.3.22) by Arkadiusz, GPL-3.0:
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-split.wh.cpp
//
// TaskListButton view-model bridge (window list and IsPinned), and hiding
// native running/progress/multi-window elements through composition visual
// opacity, are adapted from Taskbar App State Indicators, GPL-3.0:
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-app-state-indicators.wh.cpp
//
// Virtual desktop read/grouping uses only the documented
// IVirtualDesktopManager (GetWindowDesktopId / IsWindowOnCurrentVirtualDesktop)
// plus the ordered VirtualDesktopIDs/CurrentVirtualDesktop registry values.
// Optional drag-to-move-across-desktops lazily queries
// IVirtualDesktopManagerInternal / IApplicationViewCollection via
// ImmersiveShell (build-checked with graceful fallback if unavailable).

#include <windhawk_utils.h>

#undef GetCurrentTime
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Automation.Provider.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/base.h>

#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <climits>
#include <cstring>
#include <cwchar>
#include <functional>
#include <inspectable.h>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <vector>

#include <objbase.h>
#include <objectarray.h>
#include <servprov.h>

using namespace winrt::Windows::UI::Xaml;
namespace media = winrt::Windows::UI::Xaml::Media;
namespace wuc = winrt::Windows::UI::Composition;

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

struct Settings {
    std::atomic<bool> pinnedHidden{false};
    std::atomic<bool> centeredPinnedHidden{true};
    std::atomic<bool> separatorLine{true};
    std::atomic<int> separatorColor{0};  // 0=auto, 1=light, 2=dark
    std::atomic<bool> showEmptyDesktops{false};
    std::atomic<bool> dragToMoveDesktop{true};
};

Settings g_settings;
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_layoutActive{false};
std::atomic<bool> g_layoutCentered{false};
std::atomic<HWND> g_taskbarWindow{nullptr};
std::atomic<bool> g_taskbarSubclassed{false};

// Incremented on every refresh/settings change so cached lookups (desktop
// groups, proxy visuals, tile styles) are recomputed on the next pass.
int g_cacheGeneration = 1;

// Layout / gesture constants (DIPs unless noted).
constexpr double kOffscreenX = -10000.0;
constexpr double kStartLeftGuardX = 120.0;
constexpr double kTrayGapDip = 8.0;
constexpr double kDragThresholdDip = 5.0;
constexpr double kHitSlopDip = 24.0;

bool ReadTaskbarCentered() {
    DWORD val = 1;  // Windows 11 defaults to centered when TaskbarAl is absent
    DWORD size = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
            L"TaskbarAl", RRF_RT_REG_DWORD, nullptr, &val,
            &size) == ERROR_SUCCESS) {
        return val != 0;
    }
    return true;
}

bool IsPinnedHiddenForMode(bool centered) {
    return centered ? g_settings.centeredPinnedHidden.load()
                    : g_settings.pinnedHidden.load();
}

void LoadSettings() {
    PCWSTR vis = Wh_GetStringSetting(L"pinnedVisibility");
    g_settings.pinnedHidden.store(vis && wcscmp(vis, L"hidden") == 0);
    if (vis) Wh_FreeStringSetting(vis);

    PCWSTR cvis = Wh_GetStringSetting(L"centeredPinnedVisibility");
    bool cHidden = true;
    if (cvis) {
        cHidden = wcscmp(cvis, L"static") != 0;
        Wh_FreeStringSetting(cvis);
    }
    g_settings.centeredPinnedHidden.store(cHidden);

    PCWSTR sep = Wh_GetStringSetting(L"groupSeparator");
    g_settings.separatorLine.store(!(sep && wcscmp(sep, L"gap") == 0));
    if (sep) Wh_FreeStringSetting(sep);

    PCWSTR col = Wh_GetStringSetting(L"separatorColor");
    int colorMode = 0;
    if (col) {
        if (wcscmp(col, L"light") == 0) colorMode = 1;
        else if (wcscmp(col, L"dark") == 0) colorMode = 2;
        Wh_FreeStringSetting(col);
    }
    g_settings.separatorColor.store(colorMode);

    g_settings.showEmptyDesktops.store(Wh_GetIntSetting(L"showEmptyDesktops") != 0);
    g_settings.dragToMoveDesktop.store(Wh_GetIntSetting(L"dragToMoveDesktop") != 0);
}

// ---------------------------------------------------------------------------
// Virtual desktop mapping (documented IVirtualDesktopManager + registry)
// ---------------------------------------------------------------------------

struct IVirtualDesktopManagerCompat : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsWindowOnCurrentVirtualDesktop(
        HWND topLevelWindow,
        BOOL* onCurrentDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWindowDesktopId(
        HWND topLevelWindow,
        GUID* desktopId) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveWindowToDesktop(
        HWND topLevelWindow,
        REFGUID desktopId) = 0;
};

static const CLSID kClsidVirtualDesktopManager = {
    0xAA509086, 0x5CA9, 0x4C25, {0x8F, 0x95, 0x58, 0x9D, 0x3C, 0x07, 0xB4, 0x8A}};
static const IID kIidVirtualDesktopManager = {
    0xA5CD92FF, 0x29BE, 0x454C, {0x8D, 0x04, 0xD8, 0x28, 0x79, 0xFB, 0x3F, 0x1B}};

IVirtualDesktopManagerCompat* g_vdm = nullptr;
bool g_vdmUnavailable = false;

bool EnsureVDM() {
    if (g_vdm) return true;
    if (g_vdmUnavailable) return false;
    // Callers run on the taskbar UI thread, where COM is already initialized.
    // Do not call CoInitializeEx here: a failed initialization would retry on
    // every layout/poll tick and leave unbalanced COM init counts.
    HRESULT hr = CoCreateInstance(kClsidVirtualDesktopManager, nullptr,
                                  CLSCTX_INPROC_SERVER, kIidVirtualDesktopManager,
                                  reinterpret_cast<void**>(&g_vdm));
    if (FAILED(hr) || !g_vdm) {
        g_vdm = nullptr;
        g_vdmUnavailable = true;
        Wh_Log(L"IVirtualDesktopManager unavailable (hr=0x%08X); "
               L"running buttons fall back to the current desktop group",
               static_cast<unsigned>(hr));
        return false;
    }
    return true;
}

void ReleaseVDM() {
    if (g_vdm) {
        g_vdm->Release();
        g_vdm = nullptr;
    }
    g_vdmUnavailable = false;
}

// ---------------------------------------------------------------------------
// Internal COM helper for cross-process MoveViewToDesktop (drag-to-move only)
// Gracefully degrades if Windows changes undocumented IIDs/vtable layout.
// ---------------------------------------------------------------------------

namespace vd_move {

static const CLSID kClsidImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
static const CLSID kClsidVDManagerInternal = {
    0xC5E0CDCA, 0x7B6E, 0x41B2, {0x9F, 0xC4, 0xD9, 0x39, 0x75, 0xCC, 0x46, 0x7B}};
static const IID kIidServiceProvider = {
    0x6D5140C1, 0x7436, 0x11CE, {0x80, 0x34, 0x00, 0xAA, 0x00, 0x60, 0x09, 0xFA}};
static const IID kIidApplicationViewCollection = {
    0x1841C6D7, 0x4F9D, 0x42C0, {0xAF, 0x41, 0x87, 0x47, 0x53, 0x8F, 0x10, 0xE5}};

struct IVirtualDesktopCompat : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsViewVisible(IUnknown*, BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetId(GUID*) = 0;
};

struct IApplicationViewCompat : public IUnknown {};

struct IApplicationViewCollectionCompat : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetViews(IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewsByZOrder(IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewsByAppUserModelId(LPCWSTR, IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewForHwnd(HWND, IApplicationViewCompat**) = 0;
};

struct VersionSpec {
    IID managerInternal;
    IID virtualDesktop;
    bool usesHMonitor;
    int getDesktopsSlot;
    int moveViewSlot;
    int switchDesktopSlot;
};

static const VersionSpec kVersionSpecs[] = {
    // Win11 24H2 / 25H2 / 26100+ (and 22621/22631 .3085+)
    {{0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}},
     {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}},
     false, 7, 4, 9},
    // Win11 22621.2215 - 22631.3084
    {{0xA3175F2D, 0x239C, 0x4BD2, {0x8A, 0xA0, 0xEE, 0xBA, 0x8B, 0x0B, 0x13, 0x8E}},
     {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}},
     false, 7, 4, 9},
    // Win11 22483 - 22620
    {{0xB2F925B9, 0x5A0F, 0x4D2E, {0x9F, 0x4D, 0x2B, 0x15, 0x07, 0x59, 0x3C, 0x10}},
     {0x536D3495, 0xB208, 0x4CC9, {0xAE, 0x26, 0xDE, 0x81, 0x11, 0x27, 0x5B, 0xF8}},
     true, 8, 4, 10},
    // Win11 22000 - 22482
    {{0xB2F925B9, 0x5A0F, 0x4D2E, {0x9F, 0x4D, 0x2B, 0x15, 0x07, 0x59, 0x3C, 0x10}},
     {0x536D3495, 0xB208, 0x4CC9, {0xAE, 0x26, 0xDE, 0x81, 0x11, 0x27, 0x5B, 0xF8}},
     true, 7, 4, 9},
};

IServiceProvider* g_sp = nullptr;
IUnknown* g_mgr = nullptr;
IApplicationViewCollectionCompat* g_views = nullptr;
int g_specIndex = -1;
bool g_initFailed = false;

void Release() {
    if (g_views) { g_views->Release(); g_views = nullptr; }
    if (g_mgr) { g_mgr->Release(); g_mgr = nullptr; }
    if (g_sp) { g_sp->Release(); g_sp = nullptr; }
    g_specIndex = -1;
    g_initFailed = false;
}

DWORD GetRealWindowsBuild() {
    using RtlGetVersion_t = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto fn = ntdll ? reinterpret_cast<RtlGetVersion_t>(
                          GetProcAddress(ntdll, "RtlGetVersion"))
                    : nullptr;
    RTL_OSVERSIONINFOW info{sizeof(info)};
    return (fn && fn(&info) == 0) ? info.dwBuildNumber : 0;
}

bool EnsureInit() {
    if (g_mgr && g_views && g_specIndex >= 0) return true;
    if (g_initFailed) return false;

    HRESULT hr = CoCreateInstance(kClsidImmersiveShell, nullptr,
                                  CLSCTX_LOCAL_SERVER, kIidServiceProvider,
                                  reinterpret_cast<void**>(&g_sp));
    if (FAILED(hr) || !g_sp) {
        g_initFailed = true;
        Wh_Log(L"Desktop Berths: ImmersiveShell unavailable (0x%08X); drag-to-move disabled",
               static_cast<unsigned>(hr));
        return false;
    }

    DWORD build = GetRealWindowsBuild();
    int preferred[4] = {0, 1, 2, 3};
    if (build >= 22483 && build < 22621) {
        preferred[0] = 2; preferred[1] = 3; preferred[2] = 1; preferred[3] = 0;
    } else if (build >= 22000 && build < 22483) {
        preferred[0] = 3; preferred[1] = 2; preferred[2] = 1; preferred[3] = 0;
    }

    for (int idx : preferred) {
        IUnknown* candidate = nullptr;
        hr = g_sp->QueryService(kClsidVDManagerInternal,
                                kVersionSpecs[idx].managerInternal,
                                reinterpret_cast<void**>(&candidate));
        if (SUCCEEDED(hr) && candidate) {
            g_mgr = candidate;
            g_specIndex = idx;
            break;
        }
    }
    if (!g_mgr || g_specIndex < 0) {
        g_initFailed = true;
        Wh_Log(L"Desktop Berths: IVirtualDesktopManagerInternal unsupported on build %lu; drag-to-move disabled",
               build);
        g_sp->Release();
        g_sp = nullptr;
        return false;
    }

    hr = g_sp->QueryService(kIidApplicationViewCollection,
                            kIidApplicationViewCollection,
                            reinterpret_cast<void**>(&g_views));
    if (FAILED(hr) || !g_views) {
        g_initFailed = true;
        Wh_Log(L"Desktop Berths: IApplicationViewCollection unavailable (0x%08X); drag-to-move disabled",
               static_cast<unsigned>(hr));
        g_mgr->Release();
        g_mgr = nullptr;
        g_sp->Release();
        g_sp = nullptr;
        g_specIndex = -1;
        return false;
    }

    Wh_Log(L"Desktop Berths: drag-to-move COM ready (build=%lu spec=%d)",
           build, g_specIndex);
    return true;
}

template <typename Fn>
Fn SlotFn(void* obj, int index) {
    return reinterpret_cast<Fn>((*reinterpret_cast<void***>(obj))[index]);
}

IVirtualDesktopCompat* FindDesktopById(const GUID& targetDesktopId) {
    if (!EnsureInit()) return nullptr;
    const auto& spec = kVersionSpecs[g_specIndex];
    IObjectArray* desktops = nullptr;
    HRESULT hr = E_FAIL;
    if (spec.usesHMonitor) {
        using Fn = HRESULT(STDMETHODCALLTYPE*)(void*, HMONITOR, IObjectArray**);
        hr = SlotFn<Fn>(g_mgr, spec.getDesktopsSlot)(g_mgr, nullptr, &desktops);
    } else {
        using Fn = HRESULT(STDMETHODCALLTYPE*)(void*, IObjectArray**);
        hr = SlotFn<Fn>(g_mgr, spec.getDesktopsSlot)(g_mgr, &desktops);
    }
    if (FAILED(hr) || !desktops) {
        Wh_Log(L"Desktop Berths: GetDesktops failed (0x%08X)",
               static_cast<unsigned>(hr));
        return nullptr;
    }

    IVirtualDesktopCompat* targetDesktop = nullptr;
    UINT count = 0;
    desktops->GetCount(&count);
    for (UINT i = 0; i < count; ++i) {
        IVirtualDesktopCompat* desktop = nullptr;
        if (SUCCEEDED(desktops->GetAt(i, spec.virtualDesktop,
                                      reinterpret_cast<void**>(&desktop))) &&
            desktop) {
            GUID id{};
            if (SUCCEEDED(desktop->GetId(&id)) &&
                IsEqualGUID(id, targetDesktopId)) {
                targetDesktop = desktop;
                break;
            }
            desktop->Release();
        }
    }
    desktops->Release();
    return targetDesktop;
}

bool SwitchToDesktop(const GUID& targetDesktopId) {
    IVirtualDesktopCompat* targetDesktop = FindDesktopById(targetDesktopId);
    if (!targetDesktop) {
        Wh_Log(L"Desktop Berths: target desktop GUID not found");
        return false;
    }
    const auto& spec = kVersionSpecs[g_specIndex];
    HRESULT shr = E_FAIL;
    if (spec.usesHMonitor) {
        using SwitchFn = HRESULT(STDMETHODCALLTYPE*)(
            void*, HMONITOR, IVirtualDesktopCompat*);
        shr = SlotFn<SwitchFn>(g_mgr, spec.switchDesktopSlot)(
            g_mgr, nullptr, targetDesktop);
    } else {
        using SwitchFn = HRESULT(STDMETHODCALLTYPE*)(
            void*, IVirtualDesktopCompat*);
        shr = SlotFn<SwitchFn>(g_mgr, spec.switchDesktopSlot)(
            g_mgr, targetDesktop);
    }
    targetDesktop->Release();
    if (FAILED(shr)) {
        Wh_Log(L"Desktop Berths: SwitchDesktop failed (0x%08X)",
               static_cast<unsigned>(shr));
        return false;
    }
    return true;
}

bool MoveWindowsToDesktop(const std::vector<HWND>& windows,
                          const GUID& targetDesktopId,
                          bool switchToTarget,
                          size_t& outMoved,
                          bool& outSwitched) {
    outMoved = 0;
    outSwitched = false;
    if (windows.empty()) return false;
    if (!EnsureInit()) return false;

    IVirtualDesktopCompat* targetDesktop = FindDesktopById(targetDesktopId);
    if (!targetDesktop) {
        Wh_Log(L"Desktop Berths: target desktop GUID not found");
        return false;
    }

    const auto& spec = kVersionSpecs[g_specIndex];
    using MoveFn = HRESULT(STDMETHODCALLTYPE*)(
        void*, IApplicationViewCompat*, IVirtualDesktopCompat*);
    auto moveFn = SlotFn<MoveFn>(g_mgr, spec.moveViewSlot);

    for (HWND hwnd : windows) {
        if (!hwnd || !IsWindow(hwnd)) continue;
        IApplicationViewCompat* view = nullptr;
        if (SUCCEEDED(g_views->GetViewForHwnd(hwnd, &view)) && view) {
            HRESULT mhr = moveFn(g_mgr, view, targetDesktop);
            view->Release();
            if (SUCCEEDED(mhr)) {
                outMoved++;
            } else {
                Wh_Log(L"Desktop Berths: MoveViewToDesktop hwnd=%p failed (0x%08X)",
                       hwnd, static_cast<unsigned>(mhr));
            }
        }
    }

    targetDesktop->Release();
    if (outMoved > 0 && switchToTarget) {
        outSwitched = SwitchToDesktop(targetDesktopId);
    }
    return outMoved > 0;
}

}  // namespace vd_move

struct DesktopList {
    std::vector<GUID> ids;
    bool hasCurrent = false;
    GUID current{};

    int CurrentIndex() const {
        if (!hasCurrent) return -1;
        for (size_t i = 0; i < ids.size(); ++i) {
            if (IsEqualGUID(ids[i], current)) return static_cast<int>(i);
        }
        return -1;
    }
};

DesktopList ReadDesktopList() {
    DesktopList list;
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops",
                      0, KEY_READ, &key) != ERROR_SUCCESS) {
        return list;
    }

    BYTE buffer[1024];
    DWORD size = sizeof(buffer);
    DWORD type = 0;
    if (RegQueryValueExW(key, L"VirtualDesktopIDs", nullptr, &type, buffer,
                         &size) == ERROR_SUCCESS &&
        type == REG_BINARY && size >= 16) {
        for (DWORD offset = 0; offset + 16 <= size; offset += 16) {
            GUID id;
            memcpy(&id, buffer + offset, sizeof(GUID));
            list.ids.push_back(id);
        }
    }

    size = sizeof(buffer);
    type = 0;
    if (RegQueryValueExW(key, L"CurrentVirtualDesktop", nullptr, &type, buffer,
                         &size) == ERROR_SUCCESS &&
        type == REG_BINARY && size == 16) {
        memcpy(&list.current, buffer, sizeof(GUID));
        list.hasCurrent = true;
    }

    RegCloseKey(key);
    return list;
}

int DesktopIndexOf(const DesktopList& list, const GUID& id) {
    for (size_t i = 0; i < list.ids.size(); ++i) {
        if (IsEqualGUID(list.ids[i], id)) return static_cast<int>(i);
    }
    return -1;
}

// Group key used for the current desktop when the registry order is not
// available. With a registry list, the real desktop index is used instead.
constexpr int kCurrentFallbackGroupKey = 0;
// Group key for buttons whose windows do not map to any known desktop yet.
// Ordered after every registry desktop.
constexpr int kTailGroupKey = INT_MAX;

int CurrentGroupKey(const DesktopList& list) {
    int index = list.CurrentIndex();
    return index >= 0 ? index : kCurrentFallbackGroupKey;
}

// Returns every desktop group that contains at least one of the button's
// windows, sorted by desktop index. Never drops a button: unknown windows
// fall back to the current desktop group and unresolved windows to the tail
// group.
std::vector<int> DesktopGroupsForWindows(const std::vector<HWND>& windows,
                                         const DesktopList& list,
                                         std::vector<int>* outCounts = nullptr) {
    std::vector<int> groups;
    std::vector<int> counts;
    bool haveVDM = EnsureVDM();
    if (haveVDM) {
        std::map<int, int> groupCounts;
        for (HWND hwnd : windows) {
            if (!hwnd) continue;
            GUID desktopId{};
            if (SUCCEEDED(g_vdm->GetWindowDesktopId(hwnd, &desktopId))) {
                int index = DesktopIndexOf(list, desktopId);
                if (index >= 0) groupCounts[index]++;
            }
        }
        if (!groupCounts.empty()) {
            for (auto const& [index, count] : groupCounts) {
                groups.push_back(index);
                counts.push_back(count);
            }
            if (outCounts) *outCounts = std::move(counts);
            return groups;
        }

        int onCurrentCount = 0;
        for (HWND hwnd : windows) {
            if (!hwnd) continue;
            BOOL onCurrent = FALSE;
            if (SUCCEEDED(
                    g_vdm->IsWindowOnCurrentVirtualDesktop(hwnd, &onCurrent)) &&
                onCurrent) {
                ++onCurrentCount;
            }
        }
        if (onCurrentCount > 0) {
            groups.push_back(CurrentGroupKey(list));
            if (outCounts) outCounts->assign(1, onCurrentCount);
            return groups;
        }
    }

    // Windows exist but their desktop couldn't be determined: keep the
    // button in the current desktop group when we know a current desktop,
    // otherwise in the native-order tail.
    if (!windows.empty() && (list.hasCurrent || !list.ids.empty())) {
        groups.push_back(CurrentGroupKey(list));
        if (outCounts) {
            outCounts->assign(1, static_cast<int>(windows.size()));
        }
        return groups;
    }
    groups.push_back(kTailGroupKey);
    if (outCounts) outCounts->assign(1, static_cast<int>(windows.size()));
    return groups;
}

int PrimaryDesktopGroup(const std::vector<int>& groups,
                        const DesktopList& list) {
    if (groups.empty()) return kTailGroupKey;
    int current = CurrentGroupKey(list);
    if (std::find(groups.begin(), groups.end(), current) != groups.end()) {
        return current;
    }
    return groups.front();
}

// ---------------------------------------------------------------------------
// Taskbar host discovery and XAML helpers (adapted from Taskbar Split, GPL-3.0)
// ---------------------------------------------------------------------------

FrameworkElement FindDirectChild(
    FrameworkElement const& parent,
    std::function<bool(FrameworkElement const&)> const& predicate) {
    if (!parent) return nullptr;
    int count = media::VisualTreeHelper::GetChildrenCount(parent);
    for (int index = 0; index < count; ++index) {
        auto child = media::VisualTreeHelper::GetChild(parent, index)
                         .try_as<FrameworkElement>();
        if (child && predicate(child)) return child;
    }
    return nullptr;
}

FrameworkElement FindDirectChildByName(FrameworkElement const& parent,
                                       wchar_t const* name) {
    return FindDirectChild(parent, [name](FrameworkElement const& child) {
        return child.Name() == name;
    });
}

FrameworkElement FindDirectChildByClass(FrameworkElement const& parent,
                                        wchar_t const* className) {
    return FindDirectChild(parent, [className](FrameworkElement const& child) {
        return winrt::get_class_name(child) == className;
    });
}

FrameworkElement FindChildByName(FrameworkElement const& parent,
                                 std::wstring_view name, int depth = 0) {
    if (!parent || depth > 5) return nullptr;
    int count = media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = media::VisualTreeHelper::GetChild(parent, i)
                         .try_as<FrameworkElement>();
        if (!child) continue;
        if (child.Name() == name) return child;
        if (auto result = FindChildByName(child, name, depth + 1)) return result;
    }
    return nullptr;
}

std::vector<FrameworkElement> RepeaterElements(FrameworkElement const& value) {
    std::vector<FrameworkElement> elements;
    auto repeater =
        value.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    if (!repeater) return elements;
    auto source = repeater.ItemsSourceView();
    int count = source ? source.Count() : 0;
    elements.reserve(count);
    for (int index = 0; index < count; ++index) {
        auto item = repeater.TryGetElement(index);
        auto element = item ? item.try_as<FrameworkElement>() : nullptr;
        if (element) elements.push_back(element);
    }
    return elements;
}

void* CTaskBand_ITaskListWndSite_vftable = nullptr;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void*, void**);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
void* TaskbarHost_FrameHeight_Original = nullptr;
using RefCount_Decref_t = void(WINAPI*)(void*);
RefCount_Decref_t RefCount_Decref_Original = nullptr;

bool SafeReadPointer(const void* address, void** value);

struct SharedPtrGuard {
    void* controlBlock;
    ~SharedPtrGuard() {
        if (controlBlock && RefCount_Decref_Original) {
            RefCount_Decref_Original(controlBlock);
        }
    }
};

XamlRoot TaskbarXamlRoot(HWND taskbarWindow) {
    static std::atomic<int> s_loggedFail{0};
    auto fail = [&](int code, wchar_t const* msg) -> XamlRoot {
        if (s_loggedFail.exchange(code) != code) {
            Wh_Log(L"Desktop Berths: TaskbarXamlRoot fail: %s", msg);
        }
        return nullptr;
    };

    HWND taskbandWindow = reinterpret_cast<HWND>(
        GetPropW(taskbarWindow, L"TaskbandHWND"));
    if (!taskbandWindow) return fail(1, L"no TaskbandHWND prop");

    auto taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(taskbandWindow, 0));
    if (!taskBand) return fail(2, L"null taskBand");

    void* site = taskBand;
    bool found = false;
    for (int slot = 0; slot < 20; ++slot) {
        void* value = nullptr;
        if (SafeReadPointer(site, &value) &&
            value == CTaskBand_ITaskListWndSite_vftable) {
            found = true;
            break;
        }
        site = reinterpret_cast<void**>(site) + 1;
    }
    if (!found) return fail(3, L"ITaskListWndSite vftable not found in 20 slots");

    void* hostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(site, hostSharedPtr);
    SharedPtrGuard release{hostSharedPtr[1]};
    if (!hostSharedPtr[0]) return fail(4, L"GetTaskbarHost returned null");

    size_t elementOffset = 0;
#if defined(_M_X64) || defined(__x86_64__)
    auto bytes = reinterpret_cast<BYTE const*>(TaskbarHost_FrameHeight_Original);
    if (bytes[0] == 0x48 && bytes[1] == 0x83 && bytes[2] == 0xEC &&
        bytes[4] == 0x48 && bytes[5] == 0x83 && bytes[6] == 0xC1 &&
        bytes[7] <= 0x7F) {
        elementOffset = bytes[7];
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight implementation "
               L"(%02X %02X %02X %02X %02X %02X %02X %02X)",
               bytes[0], bytes[1], bytes[2], bytes[3],
               bytes[4], bytes[5], bytes[6], bytes[7]);
        return nullptr;
    }
#elif defined(_M_ARM64) || defined(__aarch64__)
    auto words =
        reinterpret_cast<DWORD const*>(TaskbarHost_FrameHeight_Original);
    if (words[0] == 0xD503237F && (words[1] & 0xFFC07FFF) == 0xA9807BFD &&
        words[2] == 0x910003FD && (words[3] & 0xFFF00FE0) == 0xF8400C00) {
        elementOffset = (words[3] >> 12) & 0xFF;
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight implementation "
               L"(%08X %08X %08X %08X)",
               static_cast<unsigned>(words[0]),
               static_cast<unsigned>(words[1]),
               static_cast<unsigned>(words[2]),
               static_cast<unsigned>(words[3]));
        return nullptr;
    }
#else
    return nullptr;
#endif

    auto unknown = *reinterpret_cast<IUnknown**>(
        reinterpret_cast<BYTE*>(hostSharedPtr[0]) + elementOffset);
    if (!unknown) return fail(5, L"hosted element pointer is null");

    FrameworkElement hostedElement{nullptr};
    unknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                            winrt::put_abi(hostedElement));
    if (!hostedElement) return fail(6, L"hosted element QI FrameworkElement failed");
    auto xamlRoot = hostedElement.XamlRoot();
    if (!xamlRoot) return fail(7, L"hosted element XamlRoot is null");
    return xamlRoot;
}

FrameworkElement FindTaskbarFrame(FrameworkElement const& root) {
    if (!root) return nullptr;
    if (winrt::get_class_name(root) == L"Taskbar.TaskbarFrame") return root;
    return FindDirectChildByClass(root, L"Taskbar.TaskbarFrame");
}

FrameworkElement FindTaskbarRepeater(FrameworkElement const& root) {
    auto frame = FindTaskbarFrame(root);
    if (!frame) {
        static std::atomic<bool> loggedFrame;
        if (!loggedFrame.exchange(true)) {
            Wh_Log(L"Desktop Berths: Taskbar.TaskbarFrame not found under %s",
                   winrt::get_class_name(root).c_str());
        }
        return nullptr;
    }
    auto grid = FindDirectChildByName(frame, L"RootGrid");
    if (!grid) grid = FindChildByName(frame, L"RootGrid");
    if (!grid) {
        static std::atomic<bool> loggedGrid;
        if (!loggedGrid.exchange(true)) {
            Wh_Log(L"Desktop Berths: RootGrid not found under TaskbarFrame");
        }
        return nullptr;
    }
    auto rep = FindDirectChildByName(grid, L"TaskbarFrameRepeater");
    if (!rep) rep = FindChildByName(grid, L"TaskbarFrameRepeater");
    if (!rep) {
        static std::atomic<bool> loggedRep;
        if (!loggedRep.exchange(true)) {
            Wh_Log(L"Desktop Berths: TaskbarFrameRepeater not found under RootGrid");
        }
    }
    return rep;
}

FrameworkElement ResolveOverlayHost(FrameworkElement const& content) {
    if (!content) return nullptr;
    if (content.try_as<Controls::Panel>()) return content;
    if (auto frame = FindTaskbarFrame(content)) {
        auto grid = FindDirectChildByName(frame, L"RootGrid");
        if (!grid) grid = FindChildByName(frame, L"RootGrid");
        if (grid && grid.try_as<Controls::Panel>()) return grid;
    }
    return nullptr;
}

winrt::weak_ref<FrameworkElement> g_repeaterCache;
std::atomic<bool> g_repeaterCacheInvalidated{false};

FrameworkElement GetTaskbarRepeater() {
    if (g_repeaterCacheInvalidated.exchange(false)) {
        g_repeaterCache = nullptr;
    }
    if (auto cached = g_repeaterCache.get()) {
        if (cached.XamlRoot()) return cached;
        g_repeaterCache = nullptr;
    }

    HWND window = g_taskbarWindow;
    auto root = window ? TaskbarXamlRoot(window) : nullptr;
    auto content = root ? root.Content().try_as<FrameworkElement>() : nullptr;
    auto repeater = content ? FindTaskbarRepeater(content) : nullptr;
    if (repeater) g_repeaterCache = repeater;
    return repeater;
}

double ElementWidth(FrameworkElement const& element) {
    if (element.Visibility() != Visibility::Visible) return 0;
    Thickness margin = element.Margin();
    double width = element.ActualWidth();
    if (width <= 0) {
        width = std::max(0.0, static_cast<double>(element.DesiredSize().Width));
    }
    return std::max(0.0, margin.Left + width + margin.Right);
}

// Content DesiredSize avoids the inflated ActualWidth caused by the shell's
// negative-margin collapse (adapted from Taskbar Split / m417z).
double SystemButtonWidth(FrameworkElement const& element) {
    if (element.Visibility() != Visibility::Visible) return 0;
    double width = element.ActualWidth();
    if (media::VisualTreeHelper::GetChildrenCount(element) > 0) {
        auto child = media::VisualTreeHelper::GetChild(element, 0)
                         .try_as<FrameworkElement>();
        if (child) width = child.DesiredSize().Width;
    }
    auto margin = element.Margin();
    return std::max(0.0, width + margin.Left + margin.Right);
}

double VisualShiftX(FrameworkElement const& element) {
    try {
        auto m = element.Margin();
        // Detect asymmetric offset-only margins (e.g. DockLike's 6,0,-6,0)
        // without altering normal symmetric margins (e.g. Matter's 1,0,1,0).
        if (std::abs(m.Left + m.Right) <= 2.0 && std::abs(m.Left) > 2.0 &&
            m.Left * m.Right < 0.0) {
            return std::clamp(static_cast<double>(m.Left), -16.0, 16.0);
        }
    } catch (...) {
    }
    return 0.0;
}

double ElementX(FrameworkElement const& element,
                FrameworkElement const& relativeTo) {
    return element.TransformToVisual(relativeTo)
        .TransformPoint(winrt::Windows::Foundation::Point{0, 0})
        .X;
}

enum class SystemButtonKind { None, Start, Widgets, Search, TaskView, Tray };

bool ContainsDescendantClass(FrameworkElement const& node,
                             std::wstring_view target, bool prefix,
                             int depth = 0) {
    if (!node || depth > 5) return false;
    auto cls = winrt::get_class_name(node);
    std::wstring_view view(cls);
    if (prefix ? view.starts_with(target) : (view == target)) return true;
    int count = media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i) {
        auto child =
            media::VisualTreeHelper::GetChild(node, i).try_as<FrameworkElement>();
        if (ContainsDescendantClass(child, target, prefix, depth + 1)) {
            return true;
        }
    }
    return false;
}

SystemButtonKind GetSystemButtonKind(FrameworkElement const& element) {
    auto className = winrt::get_class_name(element);
    if (className == L"Taskbar.ExperienceToggleButton") {
        auto id = Automation::AutomationProperties::GetAutomationId(element);
        if (id == L"StartButton") return SystemButtonKind::Start;
        if (id == L"TaskViewButton") return SystemButtonKind::TaskView;
    } else if (className == L"Taskbar.AugmentedEntryPointButton" &&
               element.Name() == L"AugmentedEntryPointButton") {
        return SystemButtonKind::Widgets;
    } else if (className == L"Taskbar.TaskbarExtensionElement") {
        // Windows 11 26300+ hosts SystemTray.SystemTrayFrame inside a
        // Taskbar.TaskbarExtensionElement inside TaskbarFrameRepeater.
        // Never misclassify it as Search or move it to the left edge.
        if (ContainsDescendantClass(element, L"SystemTray.SystemTrayFrame",
                                    false)) {
            return SystemButtonKind::Tray;
        }
        if (ContainsDescendantClass(element, L"SearchUx.", true)) {
            return SystemButtonKind::Search;
        }
        return SystemButtonKind::None;
    }
    return SystemButtonKind::None;
}

winrt::weak_ref<FrameworkElement> g_widgetsCache;
winrt::weak_ref<FrameworkElement> g_widgetsFrame;
ULONGLONG g_widgetsNextSearch = 0;
std::atomic<bool> g_widgetsInvalidated{true};

FrameworkElement FindWidgets(FrameworkElement const& node, int depth = 0) {
    if (!node || depth > 16) return nullptr;
    if (GetSystemButtonKind(node) == SystemButtonKind::Widgets) return node;
    int count = media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i) {
        auto child =
            media::VisualTreeHelper::GetChild(node, i).try_as<FrameworkElement>();
        if (auto found = FindWidgets(child, depth + 1)) return found;
    }
    return nullptr;
}

void ReserveNativeWidgets(FrameworkElement const& content, double contentW,
                          double& leftEdge, double& rightEdge) {
    auto frame = FindTaskbarFrame(content);
    if (!frame) return;
    if (g_widgetsInvalidated.exchange(false) || g_widgetsFrame.get() != frame) {
        g_widgetsCache = nullptr;
        g_widgetsFrame = frame;
        g_widgetsNextSearch = 0;
    }
    auto widget = g_widgetsCache.get();
    if (widget) {
        auto parent = widget.as<DependencyObject>();
        bool attached = false;
        bool visible = true;
        for (int depth = 0; parent && depth <= 16; ++depth) {
            if (auto ancestor = parent.try_as<FrameworkElement>()) {
                if (ancestor.Visibility() != Visibility::Visible) {
                    visible = false;
                }
            }
            if (parent == frame) {
                attached = true;
                break;
            }
            parent = media::VisualTreeHelper::GetParent(parent);
        }
        if (!attached) {
            widget = nullptr;
            g_widgetsCache = nullptr;
            g_widgetsNextSearch = 0;
        } else if (!visible) {
            return;
        }
    }
    if (!widget) {
        auto now = GetTickCount64();
        if (now < g_widgetsNextSearch) return;
        g_widgetsNextSearch = now + 1000;
        widget = FindWidgets(frame);
        g_widgetsCache = widget;
    }
    if (!widget || widget.Visibility() != Visibility::Visible) return;
    double width = SystemButtonWidth(widget);
    if (width <= 0) return;
    double x = ElementX(widget, content);
    if (x + width / 2 >= contentW / 2) {
        rightEdge = std::min(rightEdge, x);
    } else {
        leftEdge = std::max(leftEdge, x + width);
    }
}

bool IsTaskButton(FrameworkElement const& element) {
    return winrt::get_class_name(element) == L"Taskbar.TaskListButton";
}

// ---------------------------------------------------------------------------
// TaskListButton symbols, view model bridge, pinned/window resolution
// (adapted from Taskbar App State Indicators, GPL-3.0)
// ---------------------------------------------------------------------------

using TaskListButton_GetIsRunning_t = HRESULT(WINAPI*)(void*, bool*);
TaskListButton_GetIsRunning_t TaskListButton_GetIsRunning_Original = nullptr;

bool ButtonIsRunning(FrameworkElement const& element) {
    if (!TaskListButton_GetIsRunning_Original) return true;
    bool running = false;
    HRESULT result = TaskListButton_GetIsRunning_Original(
        winrt::get_abi(element.as<winrt::Windows::Foundation::IUnknown>()),
        &running);
    return SUCCEEDED(result) ? running : true;
}

// {b081d9d6-9b45-5363-8a4d-854add6abe7e}
constexpr winrt::guid IID_ITaskItemCompat{
    0xb081d9d6, 0x9b45, 0x5363, {0x8a, 0x4d, 0x85, 0x4a, 0xdd, 0x6a, 0xbe, 0x7e}};
// {a152e779-93df-5be2-af2c-d342452b0ce0}
constexpr winrt::guid IID_ITaskGroupCompat{
    0xa152e779, 0x93df, 0x5be2, {0xaf, 0x2c, 0xd3, 0x42, 0x45, 0x2b, 0x0c, 0xe0}};

struct ITaskItemCompat : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_AppId(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_UniqueId() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_WindowId(HWND* value) = 0;
};

struct ITaskGroupCompat : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_AppId(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_UniqueId() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DisplayName() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AccessibleName() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Icon() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_OverlayIcon() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_OverlayIconDescription() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Badge() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsRequestingAttention() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Progress() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_VisualState() = 0;
    virtual HRESULT STDMETHODCALLTYPE put_VisualState() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Bounds() = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Bounds() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Items(void** value) = 0;
};

void* TaskListWindowViewModel_ITaskListWindowViewModel_vftable = nullptr;
void* TaskListWindowViewModel_ITaskbarAppItemViewModel_vftable = nullptr;
void* TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable = nullptr;
void* TaskListGroupViewModel_ITaskListGroupViewModel_vftable = nullptr;

using ITaskListWindowViewModel_get_TaskItem_t = HRESULT(WINAPI*)(void*, void**);
ITaskListWindowViewModel_get_TaskItem_t ITaskListWindowViewModel_get_TaskItem = nullptr;

using TaskListGroupViewModel_get_TaskGroup_t = HRESULT(WINAPI*)(void*, void**);
TaskListGroupViewModel_get_TaskGroup_t TaskListGroupViewModel_get_TaskGroup = nullptr;

using ViewModel_get_IsPinned_t = HRESULT(WINAPI*)(void*, bool*);
ViewModel_get_IsPinned_t TaskListWindowViewModel_AppItem_get_IsPinned = nullptr;
ViewModel_get_IsPinned_t TaskListWindowViewModel_Window_get_IsPinned = nullptr;
ViewModel_get_IsPinned_t TaskListGroupViewModel_AppItem_get_IsPinned = nullptr;
ViewModel_get_IsPinned_t TaskListGroupViewModel_Group_get_IsPinned = nullptr;

bool IsPinnedStateAvailable() {
    return TaskListWindowViewModel_AppItem_get_IsPinned ||
           TaskListWindowViewModel_Window_get_IsPinned ||
           TaskListGroupViewModel_AppItem_get_IsPinned ||
           TaskListGroupViewModel_Group_get_IsPinned;
}

bool IsViewModelBridgeAvailable() {
    return TaskListWindowViewModel_ITaskListWindowViewModel_vftable &&
           ITaskListWindowViewModel_get_TaskItem &&
           TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable &&
           TaskListGroupViewModel_get_TaskGroup;
}

HWND GetTaskItemWindow(::IUnknown* taskItemUnknown) {
    if (!taskItemUnknown) return nullptr;
    winrt::com_ptr<ITaskItemCompat> taskItem;
    if (FAILED(taskItemUnknown->QueryInterface(IID_ITaskItemCompat,
                                               taskItem.put_void()))) {
        return nullptr;
    }
    HWND hWnd = nullptr;
    if (FAILED(taskItem->get_WindowId(&hWnd)) || !hWnd) return nullptr;
    if (HWND root = GetAncestor(hWnd, GA_ROOT)) hWnd = root;
    return hWnd;
}

bool SafeReadPointer(const void* address, void** value) {
    SIZE_T read = 0;
    return ReadProcessMemory(GetCurrentProcess(), address, value,
                             sizeof(*value), &read) &&
           read == sizeof(*value);
}

enum class ViewModelKind { kNone, kWindow, kGroup };

ViewModelKind GetViewModelKind(void* object) {
    auto slots = static_cast<void**>(object);
    for (int i = 0; i < 12; i++) {
        void* vftable = nullptr;
        if (!SafeReadPointer(&slots[i], &vftable)) break;
        if (!vftable) continue;
        if (vftable == TaskListWindowViewModel_ITaskListWindowViewModel_vftable ||
            vftable == TaskListWindowViewModel_ITaskbarAppItemViewModel_vftable) {
            return ViewModelKind::kWindow;
        }
        if (vftable == TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable ||
            vftable == TaskListGroupViewModel_ITaskListGroupViewModel_vftable) {
            return ViewModelKind::kGroup;
        }
    }
    return ViewModelKind::kNone;
}

void* FindInterfaceByVtable(void* object, void* vftable) {
    if (!object || !vftable) return nullptr;
    auto slots = static_cast<void**>(object);
    for (int distance = 0; distance <= 16; distance++) {
        for (int i : {distance, -distance}) {
            void* value = nullptr;
            if (SafeReadPointer(&slots[i], &value) && value == vftable) {
                return &slots[i];
            }
        }
    }
    return nullptr;
}

int GetRepeaterItemIndex(
    const winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater& repeater,
    FrameworkElement const& button, int count) {
    int index = repeater.GetElementIndex(button);
    if (index >= 0) return index < count ? index : -1;
    void* buttonIdentity =
        winrt::get_abi(button.as<winrt::Windows::Foundation::IUnknown>());
    for (int i = 0; i < count; i++) {
        auto element = repeater.TryGetElement(i);
        if (element &&
            winrt::get_abi(element.as<winrt::Windows::Foundation::IUnknown>()) ==
                buttonIdentity) {
            return i;
        }
    }
    return -1;
}

winrt::Windows::Foundation::IInspectable GetButtonItem(
    FrameworkElement const& button) {
    try {
        auto parent = media::VisualTreeHelper::GetParent(button);
        auto repeater = parent
                            ? parent.try_as<
                                  winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>()
                            : nullptr;
        if (!repeater) return nullptr;
        auto view = repeater.ItemsSourceView();
        int count = view ? view.Count() : 0;
        int index = GetRepeaterItemIndex(repeater, button, count);
        return index >= 0 ? view.GetAt(index) : nullptr;
    } catch (...) {
        return nullptr;
    }
}

int ReadPinnedFromItem(winrt::Windows::Foundation::IInspectable const& item) {
    if (!item || !IsPinnedStateAvailable()) return -1;
    try {
        void* raw = winrt::get_abi(item);
        struct Candidate {
            void* vftable;
            ViewModel_get_IsPinned_t get;
        };
        Candidate candidates[2] = {};
        switch (GetViewModelKind(raw)) {
            case ViewModelKind::kWindow:
                candidates[0] = {TaskListWindowViewModel_ITaskbarAppItemViewModel_vftable,
                                 TaskListWindowViewModel_AppItem_get_IsPinned};
                candidates[1] = {TaskListWindowViewModel_ITaskListWindowViewModel_vftable,
                                 TaskListWindowViewModel_Window_get_IsPinned};
                break;
            case ViewModelKind::kGroup:
                candidates[0] = {TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable,
                                 TaskListGroupViewModel_AppItem_get_IsPinned};
                candidates[1] = {TaskListGroupViewModel_ITaskListGroupViewModel_vftable,
                                 TaskListGroupViewModel_Group_get_IsPinned};
                break;
            default:
                return -1;
        }
        for (auto const& c : candidates) {
            if (!c.vftable || !c.get) continue;
            void* iface = FindInterfaceByVtable(raw, c.vftable);
            if (!iface) continue;
            bool value = false;
            if (SUCCEEDED(c.get(iface, &value))) return value ? 1 : 0;
        }
    } catch (...) {
    }
    return -1;
}

bool ResolveButtonWindows(winrt::Windows::Foundation::IInspectable const& item,
                          ViewModelKind kind, std::vector<HWND>& windows) {
    windows.clear();
    if (!item) return false;

    if (kind == ViewModelKind::kWindow) {
        if (!IsViewModelBridgeAvailable()) return false;
        void* windowViewModel = FindInterfaceByVtable(
            winrt::get_abi(item),
            TaskListWindowViewModel_ITaskListWindowViewModel_vftable);
        if (!windowViewModel) return false;
        winrt::com_ptr<::IUnknown> taskItem;
        if (SUCCEEDED(ITaskListWindowViewModel_get_TaskItem(
                windowViewModel, taskItem.put_void())) &&
            taskItem) {
            if (HWND hWnd = GetTaskItemWindow(taskItem.get())) {
                windows.push_back(hWnd);
            }
        }
        return true;
    }

    if (kind == ViewModelKind::kGroup) {
        if (!IsViewModelBridgeAvailable()) return false;
        void* groupViewModel = FindInterfaceByVtable(
            winrt::get_abi(item),
            TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable);
        if (!groupViewModel) return false;
        winrt::com_ptr<::IUnknown> taskGroupUnknown;
        if (FAILED(TaskListGroupViewModel_get_TaskGroup(
                groupViewModel, taskGroupUnknown.put_void())) ||
            !taskGroupUnknown) {
            return false;
        }
        winrt::com_ptr<ITaskGroupCompat> taskGroup;
        if (FAILED(taskGroupUnknown->QueryInterface(
                IID_ITaskGroupCompat, taskGroup.put_void()))) {
            return false;
        }
        winrt::Windows::Foundation::Collections::IVectorView<
            winrt::Windows::Foundation::IInspectable>
            items;
        if (SUCCEEDED(taskGroup->get_Items(winrt::put_abi(items))) && items) {
            uint32_t count = items.Size();
            for (uint32_t i = 0; i < count; i++) {
                auto taskItem = items.GetAt(i);
                if (!taskItem) continue;
                if (HWND hWnd = GetTaskItemWindow(
                        static_cast<::IUnknown*>(winrt::get_abi(taskItem)))) {
                    windows.push_back(hWnd);
                }
            }
        }
        return true;
    }

    return false;
}

// Cheap total window count for a taskbar button, without resolving HWNDs.
// Used by UpdateVisualStates to notice a group gaining/losing a window
// immediately; -1 means the count is unavailable right now.
int ReadButtonTotalWindowCount(FrameworkElement const& button) {
    try {
        auto item = GetButtonItem(button);
        if (!item) return -1;
        void* raw = winrt::get_abi(item);
        ViewModelKind kind = GetViewModelKind(raw);
        if (kind == ViewModelKind::kWindow) return 1;
        if (kind != ViewModelKind::kGroup ||
            !IsViewModelBridgeAvailable()) {
            return -1;
        }
        void* groupViewModel = FindInterfaceByVtable(
            raw, TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable);
        if (!groupViewModel) return -1;
        winrt::com_ptr<::IUnknown> taskGroupUnknown;
        if (FAILED(TaskListGroupViewModel_get_TaskGroup(
                groupViewModel, taskGroupUnknown.put_void())) ||
            !taskGroupUnknown) {
            return -1;
        }
        winrt::com_ptr<ITaskGroupCompat> taskGroup;
        if (FAILED(taskGroupUnknown->QueryInterface(
                IID_ITaskGroupCompat, taskGroup.put_void()))) {
            return -1;
        }
        winrt::Windows::Foundation::Collections::IVectorView<
            winrt::Windows::Foundation::IInspectable>
            items;
        if (SUCCEEDED(taskGroup->get_Items(winrt::put_abi(items))) && items) {
            return static_cast<int>(items.Size());
        }
    } catch (...) {
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Native pinned-button visuals suppression
// ---------------------------------------------------------------------------

// Composition opacity is used instead of the XAML Opacity property so the
// template's own visual states cannot re-show the element on hover/active.
void SetElementVisualOpacity(FrameworkElement const& element, float opacity) {
    try {
        auto visual = Hosting::ElementCompositionPreview::GetElementVisual(element);
        visual.StopAnimation(L"Opacity");
        visual.Opacity(opacity);
    } catch (...) {
    }
}

struct SuppressedButton {
    winrt::weak_ref<FrameworkElement> button;
    std::vector<winrt::weak_ref<FrameworkElement>> parts;
    std::vector<void*> partAbis;
    bool scanned = false;
};

std::unordered_map<void*, SuppressedButton> g_suppressed;

void RestoreSuppressedButton(SuppressedButton& entry) {
    for (auto const& part : entry.parts) {
        if (auto element = part.get()) {
            SetElementVisualOpacity(element, 1.0f);
        }
    }
    entry.parts.clear();
    entry.partAbis.clear();
    entry.scanned = false;
}

void RestoreAllSuppressed() {
    for (auto& [key, entry] : g_suppressed) {
        RestoreSuppressedButton(entry);
    }
    g_suppressed.clear();
}

// ---------------------------------------------------------------------------
// Native reposition animations and cross-zone snapping
// ---------------------------------------------------------------------------
//
// Normal layout changes (launching/closing an unpinned app, desktop grouping)
// keep the TaskListButton's native XAML transitions and Composition implicit
// animations intact so icons slide with the exact system motion. Only buttons
// that jump between the pinned zone and the running zone (or off-screen when
// pinned apps are hidden) have their animations held for one settle window and
// are snapped to their final slot, avoiding a cross-taskbar fly.

UINT_PTR AnimRestoreTimerId() {
    static int idToken;
    return reinterpret_cast<UINT_PTR>(&idToken);
}
constexpr UINT kAnimRestoreTimerIntervalMs = 100;
constexpr ULONGLONG kAnimSettleMs = 750;

struct SavedButtonAnim {
    winrt::weak_ref<FrameworkElement> element;
    wuc::ImplicitAnimationCollection implicit{nullptr};
    media::Animation::TransitionCollection transitions{nullptr};
    bool saved = false;
    ULONGLONG restoreAt = 0;
};

// Strong WinRT/XAML/Composition references must not be destroyed at host
// process exit: Wh_ModUninit does not run there, while global destructors run
// under the loader lock after other threads have stopped and XAML/COM may
// already be torn down. Suppress automatic destruction for these globals and
// reset the optional explicitly on the UI thread in ResetRuntimeState().
[[clang::no_destroy]]
std::optional<std::unordered_map<void*, SavedButtonAnim>> g_savedAnimsOpt;

std::unordered_map<void*, SavedButtonAnim>& SavedAnims() {
    if (!g_savedAnimsOpt) g_savedAnimsOpt.emplace();
    return *g_savedAnimsOpt;
}

void ZeroElementTranslation(FrameworkElement const& element) {
    if (!element) return;
    const winrt::Windows::Foundation::Numerics::float3 zero{0, 0, 0};
    try {
        // Set the XAML UIElement.Translation DP directly FIRST so any failure
        // on the separate Composition PropertySet can never skip clearing it.
        element.Translation(zero);
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Desktop Berths: ZeroElementTranslation DP failed 0x%08X",
               static_cast<unsigned>(e.code()));
    } catch (...) {
    }
    try {
        auto visual =
            Hosting::ElementCompositionPreview::GetElementVisual(element);
        visual.Properties().StopAnimation(L"Translation");
    } catch (...) {
    }
}

void RestoreButtonAnim(SavedButtonAnim& entry) {
    try {
        if (auto element = entry.element.get()) {
            auto visual =
                Hosting::ElementCompositionPreview::GetElementVisual(element);
            // Finish any pending composition animation before re-enabling the
            // implicit animations so it cannot start from a stale translation.
            visual.StopAnimation(L"Offset");
            ZeroElementTranslation(element);
            if (entry.implicit) visual.ImplicitAnimations(entry.implicit);
            if (entry.transitions) element.Transitions(entry.transitions);
        }
    } catch (...) {
    }
}

void EnsureAnimRestoreTimer() {
    HWND window = g_taskbarWindow;
    if (window && g_taskbarSubclassed.load()) {
        SetTimer(window, AnimRestoreTimerId(), kAnimRestoreTimerIntervalMs,
                 nullptr);
    }
}

void HoldNativeAnimation(FrameworkElement const& element) {
    if (!element) return;
    try {
        void* key = winrt::get_abi(element);
        auto visual =
            Hosting::ElementCompositionPreview::GetElementVisual(element);

        auto& entry = SavedAnims()[key];
        if (!entry.saved || entry.element.get() != element) {
            entry = SavedButtonAnim{};
            entry.element = element;
            entry.implicit = visual.ImplicitAnimations();
            entry.transitions = element.Transitions();
            entry.saved = true;

            static std::atomic<bool> loggedOnce;
            if (!loggedOnce.exchange(true)) {
                auto rt = element.RenderTransform();
                Wh_Log(L"Desktop Berths: snap anim hold (implicit=%d transitions=%d rt=%s)",
                       entry.implicit ? 1 : 0,
                       entry.transitions
                           ? static_cast<int>(entry.transitions.Size())
                           : -1,
                       rt ? winrt::get_class_name(rt).c_str() : L"none");
            }
        }
        entry.restoreAt = GetTickCount64() + kAnimSettleMs;

        if (visual.ImplicitAnimations()) {
            visual.ImplicitAnimations(nullptr);
        }
        if (auto tr = element.Transitions()) {
            if (tr.Size() > 0) element.Transitions(nullptr);
        }
        visual.StopAnimation(L"Offset");
        // StopAnimation leaves the last animated base value behind. Explicitly
        // clear both Composition and XAML Translation so a snapped button never
        // keeps a frozen offset.
        ZeroElementTranslation(element);
    } catch (...) {
    }
    EnsureAnimRestoreTimer();
}

void RestoreSettledButtonAnims() {
    ULONGLONG now = GetTickCount64();
    for (auto it = SavedAnims().begin(); it != SavedAnims().end();) {
        if (!it->second.element.get()) {
            it = SavedAnims().erase(it);
        } else if (now >= it->second.restoreAt) {
            RestoreButtonAnim(it->second);
            it = SavedAnims().erase(it);
        } else {
            ++it;
        }
    }
    if (SavedAnims().empty()) {
        if (HWND window = g_taskbarWindow) {
            KillTimer(window, AnimRestoreTimerId());
        }
    }
}

void RestoreAllButtonAnims() {
    for (auto& [key, entry] : SavedAnims()) {
        RestoreButtonAnim(entry);
    }
    SavedAnims().clear();
    if (HWND window = g_taskbarWindow) {
        KillTimer(window, AnimRestoreTimerId());
    }
}

void PruneDeadButtonAnims() {
    for (auto it = SavedAnims().begin(); it != SavedAnims().end();) {
        if (!it->second.element.get()) {
            it = SavedAnims().erase(it);
        } else {
            ++it;
        }
    }
}

void SuppressButtonIndicators(FrameworkElement const& button) {
    auto& entry = g_suppressed[winrt::get_abi(button)];
    if (entry.button.get() != button) {
        // Fresh entry, or the previous element was destroyed and a new button
        // reuses the same ABI address: discard stale scanned parts.
        entry = SuppressedButton{};
        entry.button = button;
    }

    // The indicator elements are static template parts: scan for them once per
    // suppression entry instead of walking the subtree on every visual-state
    // update.
    if (!entry.scanned) {
        entry.scanned = true;
        auto iconPanel = FindChildByName(button, L"IconPanel");
        if (!iconPanel) iconPanel = button;

        // Keep BackgroundElement untouched so Taskbar Styler themes (e.g.
        // Matter, Squircle) preserve every pinned button's native rounded tile
        // styling.
        static constexpr wchar_t kNames[][24] = {
            L"RunningIndicator", L"ProgressIndicator", L"MultiWindowElement"};

        for (auto const& name : kNames) {
            auto found = FindChildByName(iconPanel, name);
            if (!found && iconPanel != button) {
                found = FindChildByName(button, name);
            }
            if (!found) continue;

            void* abi = winrt::get_abi(found);
            bool tracked = std::find(entry.partAbis.begin(),
                                     entry.partAbis.end(),
                                     abi) != entry.partAbis.end();
            if (!tracked) {
                entry.partAbis.push_back(abi);
                entry.parts.push_back(found);
            }
        }
    }

    for (auto const& part : entry.parts) {
        if (auto element = part.get()) {
            SetElementVisualOpacity(element, 0.0f);
        }
    }
}

void ApplyPinnedStyle(FrameworkElement const& button, bool suppress) {
    if (!button) return;
    void* key = winrt::get_abi(button);
    if (suppress) {
        SuppressButtonIndicators(button);
    } else {
        auto it = g_suppressed.find(key);
        if (it != g_suppressed.end()) {
            RestoreSuppressedButton(it->second);
            g_suppressed.erase(it);
        }
    }
}

// When a grouped button is split across virtual desktops, hide Windows'
// MultiWindowElement accent backing on the native slot when that slot's
// desktop slice has only one window. The clone slots never draw it either.
struct MultiWindowHideState {
    winrt::weak_ref<FrameworkElement> button;
    winrt::weak_ref<FrameworkElement> part;
    bool hidden = false;
};
std::unordered_map<void*, MultiWindowHideState> g_multiWindowHidden;

FrameworkElement FindMultiWindowElement(FrameworkElement const& button) {
    auto iconPanel = FindChildByName(button, L"IconPanel");
    auto found = iconPanel
                       ? FindChildByName(iconPanel, L"MultiWindowElement")
                       : nullptr;
    if (!found) found = FindChildByName(button, L"MultiWindowElement");
    return found;
}

void SetMultiWindowIndicatorHidden(FrameworkElement const& button,
                                   bool hidden) {
    if (!button) return;
    void* key = winrt::get_abi(button);
    if (!hidden) {
        auto it = g_multiWindowHidden.find(key);
        if (it == g_multiWindowHidden.end()) return;
        if (it->second.hidden) {
            if (auto part = it->second.part.get()) {
                SetElementVisualOpacity(part, 1.0f);
            }
        }
        g_multiWindowHidden.erase(it);
        return;
    }
    auto& entry = g_multiWindowHidden[key];
    if (entry.button.get() != button) {
        entry = MultiWindowHideState{};
        entry.button = button;
    }
    auto part = entry.part.get();
    if (!part) {
        part = FindMultiWindowElement(button);
        if (!part) return;
        entry.part = part;
    }
    // Re-assert on every layout: ApplyPinnedStyle(false) can restore the
    // part's composition opacity when a pinned static button starts running.
    SetElementVisualOpacity(part, 0.0f);
    entry.hidden = true;
}

// Re-apply the hidden state after TaskListButton's own visual-state update:
// the template can animate/show MultiWindowElement again on activation,
// hover or view-model changes even while the desktop slice still has one
// window.
void ReassertMultiWindowIndicatorHidden(FrameworkElement const& button) {
    if (!button) return;
    void* key = winrt::get_abi(button);
    auto it = g_multiWindowHidden.find(key);
    if (it == g_multiWindowHidden.end() || !it->second.hidden ||
        it->second.button.get() != button) {
        return;
    }
    auto part = it->second.part.get();
    if (!part) {
        part = FindMultiWindowElement(button);
        if (!part) return;
        it->second.part = part;
    }
    SetElementVisualOpacity(part, 0.0f);
}

void RestoreAllMultiWindowHidden() {
    for (auto& [key, entry] : g_multiWindowHidden) {
        if (auto part = entry.part.get()) {
            SetElementVisualOpacity(part, 1.0f);
        }
    }
    g_multiWindowHidden.clear();
}

bool IsVisibleBrush(media::Brush const& brush) {
    if (!brush) return false;
    if (auto solid = brush.try_as<media::SolidColorBrush>()) {
        return solid.Color().A > 0;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Button tile style cloning (for ProxyIconOverlay to match native buttons)
// ---------------------------------------------------------------------------

struct ButtonTileStyle {
    bool hasTile = false;
    media::Brush background{nullptr};
    CornerRadius cornerRadius{};
    media::Brush borderBrush{nullptr};
    Thickness borderThickness{};
    double offsetX = 0.0;
    double offsetY = 0.0;
    double width = 0.0;
    double height = 0.0;
};

struct MultiWindowStyle {
    bool hasElement = false;
    media::Brush background{nullptr};
    media::Brush borderBrush{nullptr};
    Thickness borderThickness{};
    CornerRadius cornerRadius{};
    double opacity = 1.0;
    double offsetX = 0.0;
    double offsetY = 0.0;
    double width = 0.0;
    double height = 0.0;
};

ButtonTileStyle ExtractButtonTileStyle(FrameworkElement const& refButton) {
    ButtonTileStyle style;
    if (!refButton) return style;
    try {
        auto bgEl = FindChildByName(refButton, L"BackgroundElement");
        if (!bgEl) return style;
        media::Brush bg{nullptr};
        CornerRadius radius{};
        media::Brush borderBrush{nullptr};
        Thickness borderThickness{};
        if (auto border = bgEl.try_as<Controls::Border>()) {
            bg = border.Background();
            radius = border.CornerRadius();
            borderBrush = border.BorderBrush();
            borderThickness = border.BorderThickness();
        } else if (auto grid = bgEl.try_as<Controls::Grid>()) {
            bg = grid.Background();
            radius = grid.CornerRadius();
            borderBrush = grid.BorderBrush();
            borderThickness = grid.BorderThickness();
        } else if (auto panel = bgEl.try_as<Controls::Panel>()) {
            bg = panel.Background();
        }
        if (!IsVisibleBrush(bg)) return style;
        double w = bgEl.ActualWidth();
        double h = bgEl.ActualHeight();
        if (w <= 4.0 || h <= 4.0) return style;
        auto pt = bgEl.TransformToVisual(refButton).TransformPoint(
            winrt::Windows::Foundation::Point{0, 0});
        style.hasTile = true;
        style.background = bg;
        style.cornerRadius = radius;
        if (IsVisibleBrush(borderBrush)) {
            style.borderBrush = borderBrush;
            style.borderThickness = borderThickness;
        }
        style.offsetX = std::max(0.0, static_cast<double>(pt.X));
        style.offsetY = std::max(0.0, static_cast<double>(pt.Y));
        style.width = w;
        style.height = h;
    } catch (...) {
    }
    return style;
}

MultiWindowStyle ExtractMultiWindowStyle(FrameworkElement const& refButton) {
    MultiWindowStyle style;
    if (!refButton) return style;
    try {
        auto element = FindMultiWindowElement(refButton);
        if (!element) return style;
        if (element.Visibility() == Visibility::Collapsed) return style;
        double opacity = element.Opacity();
        if (opacity <= 0.01) return style;

        media::Brush bg{nullptr};
        media::Brush borderBrush{nullptr};
        CornerRadius radius{};
        Thickness borderThickness{};
        if (auto border = element.try_as<Controls::Border>()) {
            bg = border.Background();
            radius = border.CornerRadius();
            borderBrush = border.BorderBrush();
            borderThickness = border.BorderThickness();
        } else if (auto panel = element.try_as<Controls::Panel>()) {
            bg = panel.Background();
        } else {
            return style;
        }
        if (!IsVisibleBrush(bg) && !IsVisibleBrush(borderBrush)) return style;

        double w = element.ActualWidth();
        double h = element.ActualHeight();
        if (w <= 0.5 || h <= 0.5) return style;
        auto pt =
            element.TransformToVisual(refButton).TransformPoint({0.0, 0.0});
        style.hasElement = true;
        style.background = bg;
        style.borderBrush = IsVisibleBrush(borderBrush) ? borderBrush : nullptr;
        style.borderThickness =
            style.borderBrush ? borderThickness : Thickness{0, 0, 0, 0};
        style.cornerRadius = radius;
        style.opacity = opacity;
        style.offsetX = std::max(0.0, static_cast<double>(pt.X));
        style.offsetY = std::max(0.0, static_cast<double>(pt.Y));
        style.width = w;
        style.height = h;
    } catch (...) {
    }
    return style;
}

bool ReadSystemUsesLightTheme(bool fallback = false) {
    DWORD val = 0;
    DWORD size = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
            &size) == ERROR_SUCCESS) {
        return val != 0;
    }
    return fallback;
}

// Themes like DockLike set TaskbarFrame.Width=Auto, shrinking
// content.ActualWidth() to just the button strip. Fall back to the real
// Shell_TrayWnd width in DIPs whenever the taskbar window is wider.
double EffectiveContentWidth(FrameworkElement const& content,
                             double minDelta = 0.0) {
    double contentW = static_cast<double>(content.ActualWidth());
    if (HWND trayWnd = g_taskbarWindow) {
        RECT wr{};
        if (GetWindowRect(trayWnd, &wr)) {
            double scale = 1.0;
            try {
                if (auto xr = content.XamlRoot()) {
                    double s = xr.RasterizationScale();
                    if (s > 0.1) scale = s;
                }
            } catch (...) {
            }
            double winDipW = static_cast<double>(wr.right - wr.left) / scale;
            if (winDipW > contentW + minDelta) contentW = winDipW;
        }
    }
    return contentW;
}

template <typename T, typename GetAppId>
void SortByAppOrder(std::vector<T>& items,
                    std::vector<std::wstring> const& order,
                    GetAppId&& getAppId) {
    if (order.empty() || items.size() < 2) return;
    auto rankOf = [&](T const& item, int fallback) {
        std::wstring const& appId = getAppId(item);
        if (!appId.empty()) {
            auto it = std::find(order.begin(), order.end(), appId);
            if (it != order.end()) {
                return static_cast<int>(it - order.begin());
            }
        }
        return 100000 + fallback;
    };
    std::vector<std::pair<T, int>> keyed;
    keyed.reserve(items.size());
    for (int i = 0; i < static_cast<int>(items.size()); ++i) {
        keyed.emplace_back(std::move(items[i]), i);
    }
    std::stable_sort(keyed.begin(), keyed.end(),
                     [&](auto const& a, auto const& b) {
                         return rankOf(a.first, a.second) <
                                rankOf(b.first, b.second);
                     });
    for (size_t i = 0; i < items.size(); ++i) {
        items[i] = std::move(keyed[i].first);
    }
}

// ---------------------------------------------------------------------------
// Shared overlay canvas host (reused by separators, pinned proxies, drag bar)
// ---------------------------------------------------------------------------

struct OverlayCanvas {
    FrameworkElement host{nullptr};
    Controls::Canvas canvas{nullptr};

    void ResetCanvas() {
        if (canvas) {
            try {
                if (auto hostElement = host) {
                    if (auto panel = hostElement.try_as<Controls::Panel>()) {
                        auto children = panel.Children();
                        uint32_t count = children.Size();
                        void* canvasAbi = winrt::get_abi(
                            canvas.as<winrt::Windows::Foundation::IUnknown>());
                        for (uint32_t i = 0; i < count; ++i) {
                            auto child = children.GetAt(i);
                            if (child &&
                                winrt::get_abi(child.as<
                                    winrt::Windows::Foundation::IUnknown>()) ==
                                    canvasAbi) {
                                children.RemoveAt(i);
                                break;
                            }
                        }
                    }
                }
            } catch (...) {
            }
        }
        canvas = nullptr;
        host = nullptr;
    }

    bool Attach(FrameworkElement const& target, int zIndex,
                bool hitTestVisible, wchar_t const* label,
                bool logAttach = false) {
        if (!target) return false;
        auto panel = target.try_as<Controls::Panel>();
        if (!panel) return false;
        try {
            Controls::Canvas newCanvas;
            if (!hitTestVisible) newCanvas.IsHitTestVisible(false);
            newCanvas.HorizontalAlignment(HorizontalAlignment::Stretch);
            newCanvas.VerticalAlignment(VerticalAlignment::Stretch);
            try {
                Controls::Grid::SetColumnSpan(newCanvas, 16);
                Controls::Canvas::SetZIndex(newCanvas, zIndex);
            } catch (...) {
            }
            panel.Children().Append(newCanvas);
            canvas = newCanvas;
            host = target;
            if (logAttach && label) {
                Wh_Log(L"Desktop Berths: %s overlay attached to %s (%s)",
                       label, winrt::get_class_name(target).c_str(),
                       target.Name().c_str());
            }
            return true;
        } catch (winrt::hresult_error const& e) {
            if (label) {
                Wh_Log(L"Desktop Berths: %s Ensure hresult=0x%08X %s", label,
                       static_cast<unsigned>(e.code()), e.message().c_str());
            }
            canvas = nullptr;
            host = nullptr;
            return false;
        } catch (...) {
            if (label) {
                Wh_Log(L"Desktop Berths: %s Ensure failed", label);
            }
            canvas = nullptr;
            host = nullptr;
            return false;
        }
    }
};

// ---------------------------------------------------------------------------
// Separator overlay (groupSeparator = line)
// ---------------------------------------------------------------------------

struct SeparatorOverlay : OverlayCanvas {
    std::vector<Shapes::Rectangle> pool;

    void Cleanup() {
        ResetCanvas();
        pool.clear();
    }

    bool Ensure(FrameworkElement const& content) {
        auto target = ResolveOverlayHost(content);
        if (canvas && host == target) return true;
        Cleanup();
        return Attach(target, 9, false, L"separator");
    }

    void Update(FrameworkElement const& content,
                std::vector<double> const& positions,
                bool backdropIsLight) {
        if (!Ensure(content)) return;
        try {
            double offsetX = (host == content) ? 0.0 : ElementX(host, content);
            // Soft Fluent-style hairline separator: honors explicit light/dark
            // setting or auto-adapts to the system taskbar theme.
            int colorMode = g_settings.separatorColor.load();
            bool useDarkLine = (colorMode == 2) ||
                               (colorMode == 0 && backdropIsLight);
            BYTE alpha = (colorMode == 0)
                             ? (useDarkLine ? 56 : 72)
                             : (useDarkLine ? 105 : 120);
            auto sepColor = useDarkLine
                                ? winrt::Windows::UI::ColorHelper::FromArgb(
                                      alpha, 0, 0, 0)
                                : winrt::Windows::UI::ColorHelper::FromArgb(
                                      alpha, 255, 255, 255);
            auto brush = media::SolidColorBrush(sepColor);

            while (pool.size() < positions.size()) {
                Shapes::Rectangle rect;
                rect.Width(1.0);
                rect.Height(14.0);
                rect.RadiusX(0.5);
                rect.RadiusY(0.5);
                rect.IsHitTestVisible(false);
                canvas.Children().Append(rect);
                pool.push_back(rect);
            }
            double height = host.ActualHeight() > 0 ? host.ActualHeight()
                                                    : content.ActualHeight();
            double top = std::max(0.0, (height - 14.0) / 2.0);
            for (size_t i = 0; i < pool.size(); ++i) {
                auto& rect = pool[i];
                if (i < positions.size()) {
                    rect.Fill(brush);
                    Controls::Canvas::SetLeft(rect, positions[i] - offsetX - 0.5);
                    Controls::Canvas::SetTop(rect, top);
                    rect.Visibility(Visibility::Visible);
                } else {
                    rect.Visibility(Visibility::Collapsed);
                }
            }
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"Desktop Berths: separator Update hresult=0x%08X %s",
                   static_cast<unsigned>(e.code()), e.message().c_str());
        } catch (...) {
            Wh_Log(L"Desktop Berths: separator Update failed");
        }
    }

    void HideAll() {
        for (auto& rect : pool) {
            try {
                rect.Visibility(Visibility::Collapsed);
            } catch (...) {
            }
        }
    }
};

[[clang::no_destroy]] std::optional<SeparatorOverlay> g_separatorsOpt;

SeparatorOverlay& Separators() {
    if (!g_separatorsOpt) g_separatorsOpt.emplace();
    return *g_separatorsOpt;
}

// ---------------------------------------------------------------------------
// Static pinned-launcher proxy overlay
// (used when a pinned app is running so its native button can live in the
//  middle running zone while a static launcher icon stays in the left zone)
// ---------------------------------------------------------------------------

bool ExtractButtonIcon(FrameworkElement const& button,
                       media::ImageSource& outSource,
                       double& outWidth,
                       double& outHeight) {
    outSource = nullptr;
    outWidth = 24.0;
    outHeight = 24.0;
    if (!button) return false;

    auto searchFrom = FindChildByName(button, L"IconPanel");
    if (!searchFrom) searchFrom = button;

    Controls::Image bestImage{nullptr};
    double bestArea = -1.0;

    std::function<void(FrameworkElement const&, int)> scan =
        [&](FrameworkElement const& node, int depth) {
            if (!node || depth > 6) return;
            auto name = node.Name();
            if (name == L"OverlayIcon" || name == L"Badge") return;
            if (auto img = node.try_as<Controls::Image>()) {
                if (img.Source()) {
                    double w = img.ActualWidth();
                    double h = img.ActualHeight();
                    if (w <= 0) w = img.Width();
                    if (h <= 0) h = img.Height();
                    double area = (w > 0 && h > 0) ? (w * h) : 0.0;
                    if (name == L"Icon") {
                        bestImage = img;
                        bestArea = 1e9;
                        return;
                    }
                    if (area > bestArea) {
                        bestImage = img;
                        bestArea = area;
                    }
                }
            }
            int count = media::VisualTreeHelper::GetChildrenCount(node);
            for (int i = 0; i < count; ++i) {
                auto child = media::VisualTreeHelper::GetChild(node, i)
                                 .try_as<FrameworkElement>();
                scan(child, depth + 1);
                if (bestArea >= 1e9) return;
            }
        };

    if (auto named = FindChildByName(searchFrom, L"Icon")) {
        if (auto namedImg = named.try_as<Controls::Image>()) {
            if (namedImg.Source()) bestImage = namedImg;
        }
    }
    if (!bestImage) scan(searchFrom, 0);
    if (!bestImage && searchFrom != button) scan(button, 0);
    if (!bestImage) return false;

    outSource = bestImage.Source();
    double w = bestImage.ActualWidth();
    double h = bestImage.ActualHeight();
    if (w <= 0) w = bestImage.Width();
    if (h <= 0) h = bestImage.Height();
    if (w > 4.0 && w <= 64.0) outWidth = w;
    if (h > 4.0 && h <= 64.0) outHeight = h;
    return outSource != nullptr;
}

void ActivateButtonWindowsOrInvoke(FrameworkElement const& realButton) {
    if (!realButton) return;
    auto tryUiaInvoke = [&]() -> bool {
        try {
            auto peer = Automation::Peers::FrameworkElementAutomationPeer::
                CreatePeerForElement(realButton);
            if (peer) {
                auto pattern =
                    peer.GetPattern(Automation::Peers::PatternInterface::Invoke);
                if (auto invoke =
                        pattern.try_as<Automation::Provider::IInvokeProvider>()) {
                    invoke.Invoke();
                    return true;
                }
            }
        } catch (...) {
        }
        return false;
    };

    try {
        auto item = GetButtonItem(realButton);
        ViewModelKind kind = item ? GetViewModelKind(winrt::get_abi(item))
                                  : ViewModelKind::kNone;
        std::vector<HWND> windows;
        if (IsViewModelBridgeAvailable() && kind != ViewModelKind::kNone) {
            ResolveButtonWindows(item, kind, windows);
        }

        HWND target = nullptr;
        for (HWND hwnd : windows) {
            if (hwnd && IsWindow(hwnd)) {
                if (!IsIconic(hwnd)) {
                    target = hwnd;
                    break;
                }
                if (!target) target = hwnd;
            }
        }
        if (target) {
            BOOL onCurrent = TRUE;
            if (EnsureVDM()) {
                g_vdm->IsWindowOnCurrentVirtualDesktop(target, &onCurrent);
            }
            if (!onCurrent) {
                // For windows on another virtual desktop, let Explorer's own
                // button Invoke switch desktops and focus cleanly.
                bool invoked = tryUiaInvoke();
                Wh_Log(L"Desktop Berths: proxy click cross-desktop target=%p "
                       L"invoked=%d", target, invoked ? 1 : 0);
                if (invoked) return;
            }
            if (IsIconic(target)) {
                ShowWindowAsync(target, SW_RESTORE);
            }
            BOOL fgOk = SetForegroundWindow(target);
            if (!fgOk || GetForegroundWindow() != target) {
                SwitchToThisWindow(target, TRUE);
            }
            bool nowFg = (GetForegroundWindow() == target);
            Wh_Log(L"Desktop Berths: proxy click target=%p wins=%zu "
                   L"onCur=%d fgOk=%d nowFg=%d",
                   target, windows.size(), onCurrent ? 1 : 0, fgOk ? 1 : 0,
                   nowFg ? 1 : 0);
            if (!nowFg) {
                tryUiaInvoke();
            }
            return;
        }
        bool invoked = tryUiaInvoke();
        Wh_Log(L"Desktop Berths: proxy click no-hwnd wins=%zu invoked=%d",
               windows.size(), invoked ? 1 : 0);
        return;
    } catch (...) {
    }

    tryUiaInvoke();
}

// Activates a specific virtual desktop's windows of a grouped taskbar button.
// Used by the per-desktop clone icon for apps whose windows span desktops.
void ActivateButtonWindowsOnDesktop(FrameworkElement const& realButton,
                                    const GUID& desktopId) {
    if (!realButton) return;
    try {
        auto item = GetButtonItem(realButton);
        ViewModelKind kind = item ? GetViewModelKind(winrt::get_abi(item))
                                  : ViewModelKind::kNone;
        std::vector<HWND> windows;
        if (!IsViewModelBridgeAvailable() || kind == ViewModelKind::kNone ||
            !ResolveButtonWindows(item, kind, windows) || windows.empty()) {
            ActivateButtonWindowsOrInvoke(realButton);
            return;
        }

        std::vector<HWND> desktopWindows;
        if (EnsureVDM()) {
            for (HWND hwnd : windows) {
                if (!hwnd) continue;
                GUID id{};
                if (SUCCEEDED(g_vdm->GetWindowDesktopId(hwnd, &id)) &&
                    IsEqualGUID(id, desktopId)) {
                    desktopWindows.push_back(hwnd);
                }
            }
        }
        if (desktopWindows.empty()) {
            ActivateButtonWindowsOrInvoke(realButton);
            return;
        }

        HWND target = nullptr;
        for (HWND hwnd : desktopWindows) {
            if (!hwnd || !IsWindow(hwnd)) continue;
            if (!IsIconic(hwnd)) {
                target = hwnd;
                break;
            }
            if (!target) target = hwnd;
        }
        if (!target) {
            ActivateButtonWindowsOrInvoke(realButton);
            return;
        }

        BOOL onCurrent = TRUE;
        if (EnsureVDM()) {
            g_vdm->IsWindowOnCurrentVirtualDesktop(target, &onCurrent);
        }
        if (!onCurrent) {
            bool switched = vd_move::SwitchToDesktop(desktopId);
            Wh_Log(L"Desktop Berths: alias click target=%p wins=%zu switched=%d",
                   target, desktopWindows.size(), switched ? 1 : 0);
            if (!switched) {
                ActivateButtonWindowsOrInvoke(realButton);
                return;
            }
        }
        if (IsIconic(target)) {
            ShowWindowAsync(target, SW_RESTORE);
        }
        BOOL fgOk = SetForegroundWindow(target);
        if (!fgOk || GetForegroundWindow() != target) {
            SwitchToThisWindow(target, TRUE);
        }
        bool nowFg = (GetForegroundWindow() == target);
        Wh_Log(L"Desktop Berths: alias click target=%p wins=%zu onCur=%d "
               L"fgOk=%d nowFg=%d",
               target, desktopWindows.size(), onCurrent ? 1 : 0, fgOk ? 1 : 0,
               nowFg ? 1 : 0);
        if (!nowFg) {
            ActivateButtonWindowsOrInvoke(realButton);
        }
    } catch (...) {
    }
}

struct ProxyIconItem {
    winrt::weak_ref<FrameworkElement> sourceButton;
    std::wstring poolKey;
    GUID desktopId{};
    bool hasDesktopId = false;
    double x = 0;
    double width = 0;
    double height = 0;
    double iconWidth = 24.0;
    double iconHeight = 24.0;
    media::ImageSource iconSource{nullptr};
    ButtonTileStyle tile;
    bool showMultiWindow = false;
    MultiWindowStyle multiWindow;
    std::wstring tooltip;
};

struct ProxyVisualCacheEntry {
    int generation = -1;
    winrt::weak_ref<FrameworkElement> button;
    media::ImageSource iconSource{nullptr};
    double iconWidth = 24.0;
    double iconHeight = 24.0;
    ButtonTileStyle tile;
    MultiWindowStyle multiWindow;
    std::wstring tooltip;
};

[[clang::no_destroy]]
std::optional<std::unordered_map<void*, ProxyVisualCacheEntry>>
    g_proxyVisualCacheOpt;

std::unordered_map<void*, ProxyVisualCacheEntry>& ProxyVisuals() {
    if (!g_proxyVisualCacheOpt) g_proxyVisualCacheOpt.emplace();
    return *g_proxyVisualCacheOpt;
}

// Tile style, icon and tooltip come from the native button's visual tree.
// Cache them per button + cache generation: ExtractButtonIcon/ExtractButtonTileStyle
// walk the subtree and used to run for every proxy on every layout frame.
ProxyVisualCacheEntry const& GetProxyVisual(FrameworkElement const& button) {
    void* key = winrt::get_abi(button);
    auto it = ProxyVisuals().find(key);
    if (it != ProxyVisuals().end() &&
        it->second.generation == g_cacheGeneration &&
        it->second.button.get() == button) {
        return it->second;
    }
    ProxyVisualCacheEntry entry;
    entry.generation = g_cacheGeneration;
    entry.button = button;
    ExtractButtonIcon(button, entry.iconSource, entry.iconWidth,
                      entry.iconHeight);
    entry.tile = ExtractButtonTileStyle(button);
    entry.multiWindow = ExtractMultiWindowStyle(button);
    try {
        auto name = Automation::AutomationProperties::GetName(button);
        entry.tooltip.assign(name.c_str(), name.size());
    } catch (...) {
    }
    return ProxyVisuals().insert_or_assign(key, std::move(entry))
        .first->second;
}

struct ProxyIconSlot {
    Controls::Border host{nullptr};
    Controls::Border multiWindow{nullptr};
    Controls::Border tile{nullptr};
    Controls::Image image{nullptr};
    winrt::weak_ref<FrameworkElement> sourceButton;
    std::wstring poolKey;
    GUID desktopId{};
    bool hasDesktopId = false;
    media::ImageSource iconRef{nullptr};
    std::wstring tooltip;
    winrt::event_token pressedToken{};
    winrt::event_token releasedToken{};
};

void RequestRefresh();
void HoldNativeAnimation(FrameworkElement const& element);
void ReleaseHeldElementAnimations(FrameworkElement const& element,
                                  ULONGLONG delayMs);
void CancelNativePressState(void* self, void* rawArgs);
double CurrentLayoutContentX(FrameworkElement const& element,
                             FrameworkElement const& content);
void AbortActiveDrag();

template <typename SlotT>
bool CanReorderSlots(std::wstring const& appId,
                     std::vector<SlotT> const& slots, int sourceIndex) {
    if (appId.empty() || slots.size() < 2 || sourceIndex < 0 ||
        sourceIndex >= static_cast<int>(slots.size())) {
        return false;
    }
    for (auto const& slot : slots) {
        if (slot.appId.empty()) return false;
    }
    return true;
}

template <typename SlotT>
int ComputeReorderTargetIndex(std::vector<SlotT> const& slots,
                              int sourceIndex, double pointerX) {
    if (slots.empty()) return sourceIndex;
    double rel = pointerX - slots.front().startX;
    int target = sourceIndex;
    double x = 0.0;
    for (int i = 0; i < static_cast<int>(slots.size()); ++i) {
        double w = std::max(1.0, slots[i].endX - slots[i].startX);
        double midpoint = x + w / 2.0;
        if (i < sourceIndex && rel <= midpoint) return i;
        if (i > sourceIndex && rel >= midpoint) target = i;
        x += w;
    }
    return target;
}

template <typename SlotT>
std::vector<std::wstring> BuildReorderedAppIds(std::vector<SlotT> const& slots,
                                               int sourceIndex,
                                               int targetIndex) {
    std::vector<std::wstring> ids;
    ids.reserve(slots.size());
    for (auto const& slot : slots) ids.push_back(slot.appId);
    std::wstring srcId = ids[sourceIndex];
    ids.erase(ids.begin() + sourceIndex);
    int insertAt = std::clamp(targetIndex, 0, static_cast<int>(ids.size()));
    ids.insert(ids.begin() + insertAt, std::move(srcId));
    return ids;
}

bool StartVisualCapture(FrameworkElement const& visual,
                        Input::Pointer const& currentPointer,
                        Input::Pointer& savedPointer,
                        int& outZIndex,
                        bool& outZChanged) {
    try {
        outZIndex = Controls::Canvas::GetZIndex(visual);
        Controls::Canvas::SetZIndex(visual, 1000);
        outZChanged = true;
    } catch (...) {
        outZChanged = false;
    }
    auto captureTarget = currentPointer ? currentPointer : savedPointer;
    bool captured = false;
    if (captureTarget) {
        try {
            captured = visual.CapturePointer(captureTarget);
            if (captured) savedPointer = captureTarget;
        } catch (...) {
            captured = false;
        }
    }
    return captured;
}

double ApplyDragTranslation(FrameworkElement const& visual,
                            double startVisualX, double startLayoutX,
                            double originX, double minX, double maxX,
                            double pointerX, bool logError = false) {
    double desired = std::clamp(startVisualX + (pointerX - originX), minX, maxX);
    try {
        visual.Translation(winrt::Windows::Foundation::Numerics::float3{
            static_cast<float>(desired - startLayoutX), 0, 0});
    } catch (winrt::hresult_error const& e) {
        if (logError) {
            Wh_Log(L"Desktop Berths: drag Translation hresult=0x%08X",
                   static_cast<unsigned>(e.code()));
        }
    } catch (...) {
    }
    return desired;
}

struct ProxyIconOverlay : OverlayCanvas {
    std::vector<ProxyIconSlot> pool;
    int zIndex = 10;
    wchar_t const* logLabel = L"proxy";
    bool loggedNoHost = false;

    void Cleanup() {
        for (auto& slot : pool) {
            try {
                if (slot.host) {
                    if (slot.pressedToken.value) {
                        slot.host.PointerPressed(slot.pressedToken);
                    }
                    if (slot.releasedToken.value) {
                        slot.host.PointerReleased(slot.releasedToken);
                    }
                }
            } catch (...) {
            }
            slot.pressedToken = {};
            slot.releasedToken = {};
        }
        ResetCanvas();
        pool.clear();
    }

    bool Ensure(FrameworkElement const& content) {
        auto target = ResolveOverlayHost(content);
        if (canvas && host == target) return true;
        Cleanup();
        if (!target) {
            if (!loggedNoHost) {
                loggedNoHost = true;
                Wh_Log(L"Desktop Berths: no overlay Panel found under %s; "
                       L"%s overlay unavailable",
                       content ? winrt::get_class_name(content).c_str()
                               : L"(null)",
                       logLabel);
            }
            return false;
        }
        // Transparent Background=null lets clicks pass through empty area
        // while child proxy Borders stay clickable.
        return Attach(target, zIndex, true, logLabel, true);
    }

    void Update(FrameworkElement const& content,
                std::vector<ProxyIconItem> const& items) {
        if (items.empty()) {
            HideAll();
            return;
        }
        if (!Ensure(content)) return;
        try {
            while (pool.size() < items.size()) {
                size_t index = pool.size();
                Controls::Border border;
                border.Background(media::SolidColorBrush(
                    winrt::Windows::UI::ColorHelper::FromArgb(0, 0, 0, 0)));
                border.IsHitTestVisible(true);

                Controls::Grid innerGrid;
                innerGrid.IsHitTestVisible(false);

                Controls::Border multiWindow;
                multiWindow.IsHitTestVisible(false);
                multiWindow.HorizontalAlignment(HorizontalAlignment::Left);
                multiWindow.VerticalAlignment(VerticalAlignment::Top);
                multiWindow.Visibility(Visibility::Collapsed);
                innerGrid.Children().Append(multiWindow);

                Controls::Border tile;
                tile.IsHitTestVisible(false);
                tile.HorizontalAlignment(HorizontalAlignment::Left);
                tile.VerticalAlignment(VerticalAlignment::Top);
                tile.Visibility(Visibility::Collapsed);
                innerGrid.Children().Append(tile);

                Controls::Image image;
                image.HorizontalAlignment(HorizontalAlignment::Center);
                image.VerticalAlignment(VerticalAlignment::Center);
                image.Stretch(media::Stretch::Uniform);
                image.IsHitTestVisible(false);
                innerGrid.Children().Append(image);

                border.Child(innerGrid);

                winrt::event_token pressedToken = border.PointerPressed(
                    [](winrt::Windows::Foundation::IInspectable const&,
                       Input::PointerRoutedEventArgs const& args) {
                        if (g_unloading) return;
                        try {
                            auto pt = args.GetCurrentPoint(nullptr);
                            if (pt.Properties().IsLeftButtonPressed()) {
                                args.Handled(true);
                            }
                        } catch (...) {
                            args.Handled(true);
                        }
                    });

                winrt::event_token releasedToken = border.PointerReleased(
                    [this, index](
                        winrt::Windows::Foundation::IInspectable const&,
                        Input::PointerRoutedEventArgs const& args) {
                        if (g_unloading || index >= pool.size()) return;
                        try {
                            auto pt = args.GetCurrentPoint(nullptr);
                            if (pt.Properties().PointerUpdateKind() !=
                                winrt::Windows::UI::Input::PointerUpdateKind::
                                    LeftButtonReleased) {
                                return;
                            }
                        } catch (...) {
                        }
                        if (auto realButton = pool[index].sourceButton.get()) {
                            args.Handled(true);
                            if (pool[index].hasDesktopId) {
                                ActivateButtonWindowsOnDesktop(
                                    realButton, pool[index].desktopId);
                            } else {
                                ActivateButtonWindowsOrInvoke(realButton);
                            }
                        }
                    });

                canvas.Children().Append(border);
                ProxyIconSlot slot{};
                slot.host = border;
                slot.multiWindow = multiWindow;
                slot.tile = tile;
                slot.image = image;
                slot.pressedToken = pressedToken;
                slot.releasedToken = releasedToken;
                pool.push_back(std::move(slot));
            }

            // Keep each icon bound to the same pool Border across reorders so
            // an actively dragged proxy never swaps out from under capture.
            std::vector<int> itemToSlot(items.size(), -1);
            std::vector<bool> slotUsed(pool.size(), false);
            for (size_t i = 0; i < items.size(); ++i) {
                if (items[i].poolKey.empty()) continue;
                for (size_t j = 0; j < pool.size(); ++j) {
                    if (!slotUsed[j] && pool[j].poolKey == items[i].poolKey) {
                        itemToSlot[i] = static_cast<int>(j);
                        slotUsed[j] = true;
                        break;
                    }
                }
            }
            for (size_t i = 0; i < items.size(); ++i) {
                if (itemToSlot[i] >= 0) continue;
                for (size_t j = 0; j < pool.size(); ++j) {
                    if (!slotUsed[j]) {
                        itemToSlot[i] = static_cast<int>(j);
                        slotUsed[j] = true;
                        break;
                    }
                }
            }

            double offsetX = (host == content) ? 0.0 : ElementX(host, content);
            double hostHeight = host.ActualHeight() > 0 ? host.ActualHeight()
                                                        : content.ActualHeight();
            for (size_t i = 0; i < items.size(); ++i) {
                int slotIdx = itemToSlot[i];
                if (slotIdx < 0) continue;
                auto& slot = pool[slotIdx];
                const auto& item = items[i];
                slot.sourceButton = item.sourceButton;
                slot.poolKey = item.poolKey;
                slot.desktopId = item.desktopId;
                slot.hasDesktopId = item.hasDesktopId;
                double h = item.height > 0 ? item.height : hostHeight;
                double top = std::max(0.0, (hostHeight - h) / 2.0);
                if (slot.host.Width() != item.width) {
                    slot.host.Width(item.width);
                }
                if (slot.host.Height() != h) {
                    slot.host.Height(h);
                }
                Controls::Canvas::SetLeft(slot.host, item.x - offsetX);
                slot.host.Translation(
                    winrt::Windows::Foundation::Numerics::float3{0, 0, 0});
                Controls::Canvas::SetTop(slot.host, top);
                if (item.showMultiWindow && item.multiWindow.hasElement) {
                    auto const& mw = item.multiWindow;
                    slot.multiWindow.Background(mw.background);
                    slot.multiWindow.CornerRadius(mw.cornerRadius);
                    if (mw.borderBrush) {
                        slot.multiWindow.BorderBrush(mw.borderBrush);
                        slot.multiWindow.BorderThickness(mw.borderThickness);
                    } else {
                        slot.multiWindow.BorderBrush(nullptr);
                        slot.multiWindow.BorderThickness(Thickness{0, 0, 0, 0});
                    }
                    double mwW = std::min(mw.width, item.width);
                    double mwH = std::min(mw.height, h);
                    double mox = std::clamp(mw.offsetX, 0.0,
                                            std::max(0.0, item.width - mwW));
                    double moy = std::clamp(mw.offsetY, 0.0,
                                            std::max(0.0, h - mwH));
                    slot.multiWindow.Width(mwW);
                    slot.multiWindow.Height(mwH);
                    slot.multiWindow.Margin(Thickness{mox, moy, 0, 0});
                    slot.multiWindow.Opacity(mw.opacity);
                    slot.multiWindow.Visibility(Visibility::Visible);
                } else {
                    slot.multiWindow.Visibility(Visibility::Collapsed);
                }
                if (item.tile.hasTile) {
                    slot.tile.Background(item.tile.background);
                    slot.tile.CornerRadius(item.tile.cornerRadius);
                    if (item.tile.borderBrush) {
                        slot.tile.BorderBrush(item.tile.borderBrush);
                        slot.tile.BorderThickness(item.tile.borderThickness);
                    } else {
                        slot.tile.BorderBrush(nullptr);
                        slot.tile.BorderThickness(Thickness{0, 0, 0, 0});
                    }
                    double tw = std::min(item.tile.width, item.width);
                    double th = std::min(item.tile.height, h);
                    double ox = std::clamp(item.tile.offsetX, 0.0,
                                           std::max(0.0, item.width - tw));
                    double oy = std::clamp(item.tile.offsetY, 0.0,
                                           std::max(0.0, h - th));
                    slot.tile.Width(tw);
                    slot.tile.Height(th);
                    slot.tile.Margin(Thickness{ox, oy, 0, 0});
                    slot.tile.Visibility(Visibility::Visible);
                } else {
                    slot.tile.Visibility(Visibility::Collapsed);
                }
                if (slot.image.Width() != item.iconWidth) {
                    slot.image.Width(item.iconWidth);
                }
                if (slot.image.Height() != item.iconHeight) {
                    slot.image.Height(item.iconHeight);
                }
                void* curAbi = slot.iconRef
                                   ? winrt::get_abi(slot.iconRef)
                                   : nullptr;
                void* nextAbi = item.iconSource
                                    ? winrt::get_abi(item.iconSource)
                                    : nullptr;
                if (curAbi != nextAbi) {
                    slot.iconRef = item.iconSource;
                    slot.image.Source(item.iconSource);
                }
                if (slot.tooltip != item.tooltip) {
                    slot.tooltip = item.tooltip;
                    if (item.tooltip.empty()) {
                        Controls::ToolTipService::SetToolTip(slot.host,
                                                             nullptr);
                    } else {
                        Controls::ToolTipService::SetToolTip(
                            slot.host, winrt::box_value(item.tooltip));
                    }
                }
                slot.host.Visibility(Visibility::Visible);
            }
            for (size_t j = 0; j < pool.size(); ++j) {
                if (slotUsed[j]) continue;
                pool[j].sourceButton = {};
                pool[j].poolKey.clear();
                pool[j].hasDesktopId = false;
                pool[j].host.Translation(
                    winrt::Windows::Foundation::Numerics::float3{0, 0, 0});
                pool[j].host.Visibility(Visibility::Collapsed);
            }
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"Desktop Berths: %s Update hresult=0x%08X %s",
                   logLabel, static_cast<unsigned>(e.code()),
                   e.message().c_str());
        } catch (...) {
            Wh_Log(L"Desktop Berths: %s Update failed", logLabel);
        }
    }

    void HideAll() {
        for (auto& slot : pool) {
            try {
                slot.sourceButton = {};
                slot.poolKey.clear();
                slot.hasDesktopId = false;
                slot.host.Translation(
                    winrt::Windows::Foundation::Numerics::float3{0, 0, 0});
                slot.host.Visibility(Visibility::Collapsed);
            } catch (...) {
            }
        }
    }
};

[[clang::no_destroy]] std::optional<ProxyIconOverlay> g_pinnedProxiesOpt;
[[clang::no_destroy]] std::optional<ProxyIconOverlay> g_desktopAliasesOpt;

ProxyIconOverlay& PinnedProxies() {
    if (!g_pinnedProxiesOpt) g_pinnedProxiesOpt.emplace();
    return *g_pinnedProxiesOpt;
}

ProxyIconOverlay& DesktopAliases() {
    if (!g_desktopAliasesOpt) {
        g_desktopAliasesOpt.emplace();
        g_desktopAliasesOpt->zIndex = 8;
        g_desktopAliasesOpt->logLabel = L"desktop alias";
    }
    return *g_desktopAliasesOpt;
}

// ---------------------------------------------------------------------------
// Drag across desktop groups to move window(s) to another virtual desktop
// ---------------------------------------------------------------------------

struct DesktopGroupZone {
    int desktopGroup = -1;
    double startX = 0.0;
    double endX = 0.0;
};

struct RunningButtonSlot {
    winrt::weak_ref<FrameworkElement> button;
    int desktopGroup = -1;
    double startX = 0.0;
    double endX = 0.0;
    std::wstring appId;
    bool isAlias = false;
};

std::vector<DesktopGroupZone> g_desktopZones;
std::vector<RunningButtonSlot> g_runningSlots;

struct DragHighlightOverlay : OverlayCanvas {
    Shapes::Rectangle bar{nullptr};

    void Cleanup() {
        ResetCanvas();
        bar = nullptr;
    }

    bool Ensure(FrameworkElement const& content) {
        auto target = ResolveOverlayHost(content);
        if (canvas && host == target) return true;
        Cleanup();
        if (!Attach(target, 11, false, nullptr)) return false;
        try {
            Shapes::Rectangle rect;
            rect.Height(3.0);
            rect.RadiusX(1.5);
            rect.RadiusY(1.5);
            rect.IsHitTestVisible(false);
            rect.Visibility(Visibility::Collapsed);
            canvas.Children().Append(rect);
            bar = rect;
            return true;
        } catch (...) {
            Cleanup();
            return false;
        }
    }

    void ShowZone(FrameworkElement const& content, DesktopGroupZone const& zone) {
        if (!Ensure(content) || !bar) return;
        try {
            double offsetX = (host == content) ? 0.0 : ElementX(host, content);
            double height = host.ActualHeight() > 0 ? host.ActualHeight()
                                                    : content.ActualHeight();
            double w = std::max(12.0, zone.endX - zone.startX);
            winrt::Windows::UI::Color accent =
                winrt::Windows::UI::ColorHelper::FromArgb(230, 0, 120, 212);
            try {
                winrt::Windows::UI::ViewManagement::UISettings ui;
                auto c = ui.GetColorValue(
                    winrt::Windows::UI::ViewManagement::UIColorType::Accent);
                c.A = 235;
                accent = c;
            } catch (...) {
            }
            bar.Fill(media::SolidColorBrush(accent));
            bar.Width(w);
            Controls::Canvas::SetLeft(bar, zone.startX - offsetX);
            Controls::Canvas::SetTop(bar, std::max(0.0, height - 4.0));
            bar.Visibility(Visibility::Visible);
        } catch (...) {
        }
    }

    void Hide() {
        if (bar) {
            try {
                bar.Visibility(Visibility::Collapsed);
            } catch (...) {
            }
        }
    }
};

[[clang::no_destroy]] std::optional<DragHighlightOverlay> g_dragHighlightOpt;

DragHighlightOverlay& DragHighlight() {
    if (!g_dragHighlightOpt) g_dragHighlightOpt.emplace();
    return *g_dragHighlightOpt;
}

int HitTestDesktopZone(double x, DesktopGroupZone* outZone = nullptr) {
    if (g_desktopZones.empty()) return -1;
    for (auto const& z : g_desktopZones) {
        if (x >= z.startX && x <= z.endX) {
            if (outZone) *outZone = z;
            return z.desktopGroup;
        }
    }
    // Forgiving nearest-group match inside gaps between visible groups.
    const DesktopGroupZone* first = &g_desktopZones.front();
    const DesktopGroupZone* last = &g_desktopZones.back();
    if (x < first->startX - kHitSlopDip ||
        x > last->endX + kHitSlopDip) {
        return -1;
    }
    const DesktopGroupZone* best = nullptr;
    double bestDist = 1e9;
    for (auto const& z : g_desktopZones) {
        double center = (z.startX + z.endX) / 2.0;
        double d = std::abs(x - center);
        if (d < bestDist) {
            bestDist = d;
            best = &z;
        }
    }
    if (best) {
        if (outZone) *outZone = *best;
        return best->desktopGroup;
    }
    return -1;
}

void InvalidateCache();
void RequestRefresh();

std::wstring ButtonAppId(FrameworkElement const& element) {
    try {
        auto id = Automation::AutomationProperties::GetAutomationId(element);
        std::wstring value(id.c_str(), id.size());
        constexpr wchar_t prefix[] = L"Appid: ";
        if (value.rfind(prefix, 0) != 0 || value.size() <= 7 ||
            value.size() > 1031) {
            return {};
        }
        return value.substr(7);
    } catch (...) {
        return {};
    }
}

std::wstring ProxyKeyFor(FrameworkElement const& button, int desktopGroup) {
    wchar_t buffer[64];
    swprintf_s(buffer, L"%p:%d",
               winrt::get_abi(button), desktopGroup);
    return buffer;
}

// Per-desktop in-memory running order learned from drag-reordering in the
// running zone. Unknown/new apps keep their native order after known ones.
// Keyed by desktop GUID so reordering/removing desktops cannot attach learned
// order to a different desktop.
using GroupOrderKey = std::wstring;

const DesktopList& GetDesktopList();

GroupOrderKey GroupOrderKeyFor(const DesktopList& list, int desktopGroup) {
    if (desktopGroup >= 0 &&
        static_cast<size_t>(desktopGroup) < list.ids.size()) {
        return std::wstring(
            reinterpret_cast<wchar_t const*>(&list.ids[desktopGroup]),
            sizeof(GUID) / sizeof(wchar_t));
    }
    wchar_t buffer[16];
    swprintf_s(buffer, L"#%d", desktopGroup);
    return buffer;
}

std::unordered_map<GroupOrderKey, std::vector<std::wstring>> g_groupOrder;

struct DragSlotInfo {
    std::wstring appId;
    double startX = 0.0;
    double endX = 0.0;
};

struct DragGesture {
    bool active = false;
    bool dragged = false;
    bool ownsPointerCapture = false;
    bool zIndexChanged = false;
    winrt::weak_ref<FrameworkElement> source;
    winrt::weak_ref<FrameworkElement> content;
    Input::Pointer pointer{nullptr};
    unsigned int pointerId = 0;
    double originX = 0.0;       // pointer X at press (content DIPs)
    double startLayoutX = 0.0;  // layout left of source (content DIPs)
    double startVisualX = 0.0;  // visual left at drag start (content DIPs)
    double desiredX = 0.0;      // current visual left target
    double minX = 0.0;
    double maxX = 0.0;
    float originalSlotX = 0.0f;
    int originalZIndex = 0;
    int sourceGroup = -1;
    int targetGroup = -1;
    int sourceIndex = -1;
    int lastPreviewIndex = -1;
    std::wstring appId;
    HWND prevForeground = nullptr;
    std::vector<DragSlotInfo> groupSlots;
    std::unordered_map<GroupOrderKey, std::vector<std::wstring>>
        originalGroupOrders;
};

[[clang::no_destroy]] std::optional<DragGesture> g_dragGestureOpt;

DragGesture& DragGestureState() {
    if (!g_dragGestureOpt) g_dragGestureOpt.emplace();
    return *g_dragGestureOpt;
}
bool g_cancelingNativePress = false;

struct DragSettle {
    bool active = false;
    winrt::weak_ref<FrameworkElement> element;
    double visualX = 0.0;
    int targetGroup = -1;
    ULONGLONG expireAt = 0;
};

DragSettle g_dragSettle;
winrt::weak_ref<FrameworkElement> g_dragContent;

void CancelActiveDrag(void* self = nullptr, void* rawArgs = nullptr);

void ResetDragGestureState() {
    DragGestureState() = DragGesture{};
    DragHighlight().Hide();
}

bool DragGestureMatches(FrameworkElement const& source,
                        Input::PointerRoutedEventArgs const& args) {
    if (!DragGestureState().active || !source || !args) return false;
    auto src = DragGestureState().source.get();
    if (!src || src != source) return false;
    return DragGestureState().pointerId == args.Pointer().PointerId();
}

void RestoreOriginalGroupOrders(DragGesture const& gesture) {
    g_groupOrder = gesture.originalGroupOrders;
}

double CurrentLayoutContentX(FrameworkElement const& element,
                             FrameworkElement const& content) {
    try {
        auto visual =
            Hosting::ElementCompositionPreview::GetElementVisual(element);
        auto offset = visual.Offset();
        auto repeater = GetTaskbarRepeater();
        double repeaterX = (repeater && content) ? ElementX(repeater, content)
                                                 : 0.0;
        return repeaterX + static_cast<double>(offset.x);
    } catch (...) {
        return 0.0;
    }
}

void RestoreDraggedNativeState(DragGesture const& gesture) {
    try {
        if (auto source = gesture.source.get()) {
            if (gesture.zIndexChanged) {
                Controls::Canvas::SetZIndex(source, gesture.originalZIndex);
            }
            if (gesture.ownsPointerCapture && gesture.pointer) {
                source.ReleasePointerCapture(gesture.pointer);
            }
        }
    } catch (...) {
    }
}

void ReleaseHeldElementAnimations(FrameworkElement const& element,
                                  ULONGLONG delayMs) {
    if (!element) return;
    auto it = SavedAnims().find(winrt::get_abi(element));
    if (it != SavedAnims().end()) {
        it->second.restoreAt = GetTickCount64() + delayMs;
    }
    EnsureAnimRestoreTimer();
}

void CancelDragSettleNow() {
    if (!g_dragSettle.active) return;
    auto element = g_dragSettle.element.get();
    g_dragSettle = DragSettle{};
    if (element) {
        ZeroElementTranslation(element);
        ReleaseHeldElementAnimations(element, 30);
    }
}

void StartDragSettle(DragGesture const& gesture,
                    double visualX,
                    int targetGroup,
                    ULONGLONG timeoutMs) {
    CancelDragSettleNow();
    g_dragSettle = DragSettle{};
    g_dragSettle.active = true;
    g_dragSettle.element = gesture.source;
    g_dragSettle.visualX = visualX;
    g_dragSettle.targetGroup = targetGroup;
    g_dragSettle.expireAt = GetTickCount64() + timeoutMs;
    if (auto source = gesture.source.get()) {
        auto it = SavedAnims().find(winrt::get_abi(source));
        if (it != SavedAnims().end()) {
            // Keep native transitions/implicit animations held until the
            // settle animation has finished.
            it->second.restoreAt = ~0ULL;
        }
    }
}

void SnapElementOffsetX(FrameworkElement const& element, float rectX);

// Called after every ArrangeOverride once the layout plan has been applied.
void UpdateDragSettleAfterLayout(bool havePlannedX = false,
                                 float plannedRectX = 0.0f) {
    if (!g_dragSettle.active) return;
    auto element = g_dragSettle.element.get();
    if (!element) {
        g_dragSettle = DragSettle{};
        return;
    }
    ULONGLONG now = GetTickCount64();
    int currentGroup = -1;
    bool found = false;
    for (auto const& slot : g_runningSlots) {
        if (slot.button.get() == element) {
            currentGroup = slot.desktopGroup;
            found = true;
            break;
        }
    }
    if (!found) {
        g_dragSettle = DragSettle{};
        ZeroElementTranslation(element);
        ReleaseHeldElementAnimations(element, 30);
        return;
    }
    bool atTarget = g_dragSettle.targetGroup < 0 ||
                    currentGroup == g_dragSettle.targetGroup;
    bool timedOut = now >= g_dragSettle.expireAt;
    auto content = g_dragContent.get();
    if (!content) {
        CancelDragSettleNow();
        return;
    }
    if (!atTarget && !timedOut) {
        double layoutX = CurrentLayoutContentX(element, content);
        try {
            element.Translation(winrt::Windows::Foundation::Numerics::float3{
                static_cast<float>(g_dragSettle.visualX - layoutX), 0, 0});
        } catch (...) {
        }
        return;
    }

    g_dragSettle = DragSettle{};
    try {
        auto visual =
            Hosting::ElementCompositionPreview::GetElementVisual(element);
        visual.StopAnimation(L"Offset");
        // Snap visual.Offset.x to the element's real target layout slot.
        // Because HoldNativeAnimation cleared ImplicitAnimations for the drag,
        // Taskbar.View.dll does not update visual.Offset.x on its own after
        // release; without this snap the icon stays stranded at its pre-drag
        // Offset.x (or overlapping neighbors).
        float targetRectX = plannedRectX;
        bool haveTargetRect = havePlannedX;
        if (!haveTargetRect) {
            try {
                targetRectX = Controls::Primitives::LayoutInformation::
                                  GetLayoutSlot(element)
                                      .X;
                haveTargetRect = true;
            } catch (...) {
            }
        }
        if (haveTargetRect) {
            HoldNativeAnimation(element);
            SnapElementOffsetX(element, targetRectX);
        }
        ZeroElementTranslation(element);
        // NOTE: Do NOT call visual.Properties().StartAnimation(L"Translation")
        // here: on Win11 26300+ GetElementVisual(el).Properties()["Translation"]
        // is separate from UIElement.Translation, so the animation leaves
        // UIElement.Translation frozen at the pre-release drag offset. Commit
        // directly into the target slot and restore native animations cleanly.
        auto it = SavedAnims().find(winrt::get_abi(element));
        if (it != SavedAnims().end()) {
            it->second.restoreAt = now + 30;
        }
    } catch (...) {
        auto it = SavedAnims().find(winrt::get_abi(element));
        if (it != SavedAnims().end()) {
            it->second.restoreAt = GetTickCount64() + 30;
        }
    }
}

template <typename T>
T GestureInterface(void* value) {
    T result{nullptr};
    if (value) {
        reinterpret_cast<::IUnknown*>(value)->QueryInterface(
            winrt::guid_of<T>(), winrt::put_abi(result));
    }
    return result;
}

bool IsGestureThread() {
    HWND window = g_taskbarWindow;
    return window &&
           GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId();
}

using PointerHandler_t = HRESULT(WINAPI*)(void*, void*);
PointerHandler_t PointerPressed_Original = nullptr;
PointerHandler_t PointerMoved_Original = nullptr;
PointerHandler_t PointerReleased_Original = nullptr;
PointerHandler_t PointerCaptureLost_Original = nullptr;
PointerHandler_t PointerCanceled_Original = nullptr;

void CancelNativePressState(void* self, void* rawArgs) {
    if (!PointerCanceled_Original || !self || !rawArgs) return;
    struct NativeCancelGuard {
        NativeCancelGuard() { g_cancelingNativePress = true; }
        ~NativeCancelGuard() { g_cancelingNativePress = false; }
    } guard;
    try {
        PointerCanceled_Original(self, rawArgs);
    } catch (...) {
    }
}

void UpdateDragVisual(double pointerX) {
    if (!DragGestureState().active || !DragGestureState().dragged) return;
    auto source = DragGestureState().source.get();
    auto content = DragGestureState().content.get();
    if (!source || !content) return;
    DragGestureState().desiredX = ApplyDragTranslation(
        source, DragGestureState().startVisualX, DragGestureState().startLayoutX,
        DragGestureState().originX, DragGestureState().minX, DragGestureState().maxX,
        pointerX, true);

    DesktopGroupZone zone;
    int dst = HitTestDesktopZone(pointerX, &zone);
    DragGestureState().targetGroup = dst;
    if (dst >= 0 && dst == DragGestureState().sourceGroup) {
        DragHighlight().Hide();
        if (CanReorderSlots(DragGestureState().appId, DragGestureState().groupSlots,
                            DragGestureState().sourceIndex)) {
            int targetIndex = ComputeReorderTargetIndex(
                DragGestureState().groupSlots, DragGestureState().sourceIndex, pointerX);
            if (targetIndex != DragGestureState().lastPreviewIndex) {
                g_groupOrder[GroupOrderKeyFor(GetDesktopList(),
                                              DragGestureState().sourceGroup)] =
                    BuildReorderedAppIds(DragGestureState().groupSlots,
                                         DragGestureState().sourceIndex,
                                         targetIndex);
                DragGestureState().lastPreviewIndex = targetIndex;
                RequestRefresh();
            }
        }
    } else {
        if (DragGestureState().lastPreviewIndex != DragGestureState().sourceIndex) {
            RestoreOriginalGroupOrders(DragGestureState());
            DragGestureState().lastPreviewIndex = DragGestureState().sourceIndex;
            RequestRefresh();
        }
        if (dst >= 0 && dst != DragGestureState().sourceGroup &&
            dst != kTailGroupKey && g_settings.dragToMoveDesktop.load()) {
            DragHighlight().ShowZone(content, zone);
        } else {
            DragHighlight().Hide();
        }
    }
}

void BeginDraggingGesture(Input::Pointer const& currentPointer,
                          double pointerX) {
    if (!DragGestureState().active || DragGestureState().dragged) return;
    auto source = DragGestureState().source.get();
    if (!source) {
        ResetDragGestureState();
        return;
    }
    DragGestureState().dragged = true;
    // Hold this one button's native transitions/implicit animations so the
    // manual Translation follows the pointer 1:1; neighbours keep animating.
    HoldNativeAnimation(source);
    auto saved = SavedAnims().find(winrt::get_abi(source));
    if (saved != SavedAnims().end()) saved->second.restoreAt = ~0ULL;

    // Do NOT call PointerCanceled_Original here: TaskListButton::OnPointerCanceled
    // calls ReleasePointerCapture and can cause CapturePointer to fail, freezing
    // the icon in place. Instead keep the button's active capture while
    // PointerMoved_Hook/PointerReleased_Hook swallow native handling, and only
    // cancel the native pressed/gesture state when the drag ends.
    bool captured = StartVisualCapture(
        source, currentPointer, DragGestureState().pointer,
        DragGestureState().originalZIndex, DragGestureState().zIndexChanged);
    DragGestureState().ownsPointerCapture = captured;
    Wh_Log(L"Desktop Berths: drag begin grp=D%d idx=%d cap=%d start=%.1f "
           L"min=%.1f max=%.1f origSlot=%.1f",
           DragGestureState().sourceGroup, DragGestureState().sourceIndex,
           captured ? 1 : 0, DragGestureState().startVisualX,
           DragGestureState().minX, DragGestureState().maxX,
           DragGestureState().originalSlotX);
    UpdateDragVisual(pointerX);
}

void CancelActiveDrag(void* self, void* rawArgs) {
    if (!DragGestureState().active) {
        DragHighlight().Hide();
        return;
    }
    if (!DragGestureState().dragged) {
        ResetDragGestureState();
        return;
    }
    DragGesture gesture = DragGestureState();
    ResetDragGestureState();
    RestoreOriginalGroupOrders(gesture);
    StartDragSettle(gesture, gesture.desiredX, gesture.sourceGroup, 600);
    if (self && rawArgs) {
        CancelNativePressState(self, rawArgs);
    }
    RestoreDraggedNativeState(gesture);
    Wh_Log(L"Desktop Berths: drag cancel grp=D%d lastX=%.1f",
           gesture.sourceGroup, gesture.desiredX);
    RequestRefresh();
}

void AbortActiveDrag() {
    if (DragGestureState().active) {
        DragGesture gesture = DragGestureState();
        ResetDragGestureState();
        RestoreOriginalGroupOrders(gesture);
        RestoreDraggedNativeState(gesture);
        if (auto source = gesture.source.get()) {
            ZeroElementTranslation(source);
            ReleaseHeldElementAnimations(source, 30);
        }
    }
    CancelDragSettleNow();
    DragHighlight().Hide();
}

HWND FindFocusedWindowInList(const std::vector<HWND>& windows,
                             HWND prevForeground,
                             HWND currentForeground);

bool MoveGestureWindowToDesktop(DragGesture const& gesture, int dst) {
    auto button = gesture.source.get();
    if (!button || dst < 0 || dst == gesture.sourceGroup ||
        dst == kTailGroupKey) {
        return false;
    }
    auto list = ReadDesktopList();
    if (static_cast<size_t>(dst) >= list.ids.size()) return false;
    auto item = GetButtonItem(button);
    ViewModelKind kind =
        item ? GetViewModelKind(winrt::get_abi(item)) : ViewModelKind::kNone;
    std::vector<HWND> windows;
    if (!IsViewModelBridgeAvailable() || kind == ViewModelKind::kNone ||
        !ResolveButtonWindows(item, kind, windows) || windows.empty()) {
        Wh_Log(L"Desktop Berths: drag move skipped (no windows resolved)");
        return false;
    }
    // A grouped button may span several desktops. Dragging its primary slot
    // moves only the windows that belong to that source desktop group; when
    // desktop mapping is unavailable, keep the old move-all fallback.
    std::vector<HWND> moveWindows;
    if (gesture.sourceGroup >= 0 &&
        static_cast<size_t>(gesture.sourceGroup) < list.ids.size() &&
        EnsureVDM()) {
        for (HWND hwnd : windows) {
            if (!hwnd) continue;
            GUID desktopId{};
            if (SUCCEEDED(g_vdm->GetWindowDesktopId(hwnd, &desktopId)) &&
                IsEqualGUID(desktopId, list.ids[gesture.sourceGroup])) {
                moveWindows.push_back(hwnd);
            }
        }
    }
    if (moveWindows.empty()) {
        moveWindows = windows;
    }
    HWND focusHwnd = FindFocusedWindowInList(
        moveWindows, gesture.prevForeground, GetForegroundWindow());
    bool followFocus = (focusHwnd != nullptr);
    size_t moved = 0;
    bool switched = false;
    bool ok = vd_move::MoveWindowsToDesktop(
        moveWindows, list.ids[dst], followFocus, moved, switched);
    Wh_Log(L"Desktop Berths: drag move D%d -> D%d wins=%zu/%zu moved=%zu ok=%d follow=%d switched=%d",
           gesture.sourceGroup, dst, moveWindows.size(), windows.size(), moved,
           ok ? 1 : 0, followFocus ? 1 : 0, switched ? 1 : 0);
    if (switched && focusHwnd && IsWindow(focusHwnd)) {
        if (IsIconic(focusHwnd)) {
            ShowWindowAsync(focusHwnd, SW_RESTORE);
        }
        if (!SetForegroundWindow(focusHwnd)) {
            SwitchToThisWindow(focusHwnd, TRUE);
        }
    }
    return ok;
}

HRESULT WINAPI PointerPressed_Hook(void* self, void* rawArgs) {
    if (!PointerPressed_Original) return S_OK;
    if (!IsGestureThread()) return PointerPressed_Original(self, rawArgs);
    HRESULT result = PointerPressed_Original(self, rawArgs);
    if (FAILED(result) || g_unloading || !g_layoutActive) return result;
    try {
        auto source = GestureInterface<FrameworkElement>(self);
        auto args = GestureInterface<Input::PointerRoutedEventArgs>(rawArgs);
        auto content = g_dragContent.get();
        auto repeater = GetTaskbarRepeater();
        if (!source || !args || !content || !repeater) return result;
        auto props = args.GetCurrentPoint(source).Properties();
        if (!props.IsLeftButtonPressed() || props.IsRightButtonPressed() ||
            props.IsMiddleButtonPressed()) {
            return result;
        }
        bool inPrimary = false;
        for (auto const& child : RepeaterElements(repeater)) {
            if (child == source) {
                inPrimary = true;
                break;
            }
        }
        if (!inPrimary) return result;

        RunningButtonSlot const* foundSlot = nullptr;
        for (auto const& slot : g_runningSlots) {
            if (slot.isAlias) continue;
            auto slotButton = slot.button.get();
            if (slotButton && slotButton == source) {
                foundSlot = &slot;
                break;
            }
        }
        if (!foundSlot || foundSlot->desktopGroup == kTailGroupKey) {
            return result;
        }

        AbortActiveDrag();
        auto pt = args.GetCurrentPoint(content);
        auto& g = DragGestureState();
        g = DragGesture{};
        g.active = true;
        g.source = source;
        g.content = content;
        g.pointer = args.Pointer();
        g.pointerId = args.Pointer().PointerId();
        g.originX = pt.Position().X;
        g.prevForeground = GetForegroundWindow();
        g.sourceGroup = foundSlot->desktopGroup;
        g.targetGroup = foundSlot->desktopGroup;
        g.appId = ButtonAppId(source);
        double slotWidth = std::max(1.0, foundSlot->endX - foundSlot->startX);
        g.startLayoutX = CurrentLayoutContentX(source, content);
        double baseTranslation = 0.0;
        try {
            baseTranslation = source.Translation().x;
        } catch (...) {
        }
        g.startVisualX = g.startLayoutX + baseTranslation;
        g.desiredX = g.startVisualX;

        g.minX = 0.0;
        double contentWidth = EffectiveContentWidth(content);
        g.maxX = std::max(g.startVisualX, contentWidth - slotWidth);
        g.originalSlotX =
            Controls::Primitives::LayoutInformation::GetLayoutSlot(source).X;
        g.originalGroupOrders = g_groupOrder;

        for (auto const& slot : g_runningSlots) {
            if (slot.desktopGroup != foundSlot->desktopGroup) continue;
            auto slotButton = slot.button.get();
            DragSlotInfo info;
            info.appId = slot.appId;
            if (info.appId.empty() && slotButton) {
                info.appId = ButtonAppId(slotButton);
            }
            info.startX = slot.startX;
            info.endX = slot.endX;
            if (!slot.isAlias && slotButton && slotButton == source) {
                g.sourceIndex = static_cast<int>(g.groupSlots.size());
            }
            g.groupSlots.push_back(std::move(info));
        }
        if (g.sourceIndex < 0) {
            ResetDragGestureState();
            return result;
        }
        g.lastPreviewIndex = g.sourceIndex;
    } catch (...) {
        ResetDragGestureState();
    }
    return result;
}

HRESULT WINAPI PointerMoved_Hook(void* self, void* rawArgs) {
    if (!PointerMoved_Original) return S_OK;
    if (!IsGestureThread()) return PointerMoved_Original(self, rawArgs);
    try {
        auto source = GestureInterface<FrameworkElement>(self);
        auto args = GestureInterface<Input::PointerRoutedEventArgs>(rawArgs);
        if (!DragGestureMatches(source, args)) {
            return PointerMoved_Original(self, rawArgs);
        }
        args.Handled(true);
        auto content = DragGestureState().content.get();
        auto repeater = GetTaskbarRepeater();
        if (g_unloading || !content || !repeater ||
            !args.GetCurrentPoint(source).Properties().IsLeftButtonPressed() ||
            (GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
            CancelActiveDrag(self, rawArgs);
            return S_OK;
        }
        double x = args.GetCurrentPoint(content).Position().X;
        if (!DragGestureState().dragged &&
            std::abs(x - DragGestureState().originX) < kDragThresholdDip) {
            return S_OK;
        }
        if (!DragGestureState().dragged) {
            BeginDraggingGesture(args.Pointer(), x);
        } else {
            UpdateDragVisual(x);
        }
        return S_OK;
    } catch (...) {
        if (DragGestureState().active) CancelActiveDrag(self, rawArgs);
        return S_OK;
    }
}

HRESULT WINAPI PointerReleased_Hook(void* self, void* rawArgs) {
    if (!PointerReleased_Original) return S_OK;
    if (!IsGestureThread()) return PointerReleased_Original(self, rawArgs);
    try {
        auto source = GestureInterface<FrameworkElement>(self);
        auto args = GestureInterface<Input::PointerRoutedEventArgs>(rawArgs);
        if (!DragGestureMatches(source, args)) {
            return PointerReleased_Original(self, rawArgs);
        }
        if (!DragGestureState().dragged) {
            ResetDragGestureState();
            // Normal click: let Explorer handle the real release untouched.
            return PointerReleased_Original(self, rawArgs);
        }
        args.Handled(true);
        DragGesture gesture = DragGestureState();
        ResetDragGestureState();
        // Reset TaskListButton's pressed visual state and gesture recognizer
        // without running PointerReleased_Original (which would activate/click).
        CancelNativePressState(self, rawArgs);

        double dropX = gesture.desiredX;
        auto content = gesture.content.get();
        int dst = -1;
        if (content) {
            try {
                auto pt = args.GetCurrentPoint(content);
                double x = pt.Position().X;
                dropX = std::clamp(
                    gesture.startVisualX + (x - gesture.originX),
                    gesture.minX, gesture.maxX);
                DesktopGroupZone zone;
                dst = HitTestDesktopZone(x, &zone);
            } catch (...) {
            }
        } else {
            dst = gesture.targetGroup;
        }

        bool canceled =
            g_unloading || (GetAsyncKeyState(VK_ESCAPE) & 0x8000);
        bool crossDesktop =
            !canceled && dst >= 0 && dst != gesture.sourceGroup &&
            dst != kTailGroupKey && g_settings.dragToMoveDesktop.load();
        if (crossDesktop) {
            RestoreOriginalGroupOrders(gesture);
            RestoreDraggedNativeState(gesture);
            bool moved = MoveGestureWindowToDesktop(gesture, dst);
            // After moving a subset of a multi-desktop group, the native slot
            // may land in a different desktop group than dst (or its primary
            // group may change once the current desktop has no windows left),
            // so settle into whatever the refreshed layout computes.
            StartDragSettle(gesture, dropX, moved ? -1 : gesture.sourceGroup,
                            moved ? 1500 : 600);
            if (moved) InvalidateCache();
            RequestRefresh();
        } else if (!canceled && dst == gesture.sourceGroup) {
            // Keep the reordered preview (already stored in g_groupOrder).
            RestoreDraggedNativeState(gesture);
            StartDragSettle(gesture, dropX, gesture.sourceGroup, 800);
            RequestRefresh();
        } else {
            RestoreOriginalGroupOrders(gesture);
            RestoreDraggedNativeState(gesture);
            StartDragSettle(gesture, dropX, gesture.sourceGroup, 600);
            RequestRefresh();
        }
        Wh_Log(L"Desktop Berths: drag release grp=D%d dst=D%d dropX=%.1f "
               L"cross=%d cancel=%d",
               gesture.sourceGroup, dst, dropX, crossDesktop ? 1 : 0,
               canceled ? 1 : 0);
        return S_OK;
    } catch (...) {
        if (DragGestureState().active) CancelActiveDrag(self, rawArgs);
        return S_OK;
    }
}

HRESULT HandlePointerCancelOrLost(void* self, void* rawArgs,
                                  PointerHandler_t original) {
    if (!original) return S_OK;
    if (!IsGestureThread()) return original(self, rawArgs);
    try {
        if (!g_cancelingNativePress && DragGestureState().active) {
            auto source = GestureInterface<FrameworkElement>(self);
            auto args = GestureInterface<Input::PointerRoutedEventArgs>(rawArgs);
            if (DragGestureMatches(source, args)) {
                CancelActiveDrag();
            }
        }
    } catch (...) {
    }
    return original(self, rawArgs);
}

HRESULT WINAPI PointerCaptureLost_Hook(void* self, void* rawArgs) {
    return HandlePointerCancelOrLost(self, rawArgs,
                                     PointerCaptureLost_Original);
}

HRESULT WINAPI PointerCanceled_Hook(void* self, void* rawArgs) {
    return HandlePointerCancelOrLost(self, rawArgs, PointerCanceled_Original);
}

HWND FindFocusedWindowInList(const std::vector<HWND>& windows,
                             HWND prevForeground,
                             HWND currentForeground) {
    HWND candidates[4] = {
        prevForeground,
        prevForeground ? GetAncestor(prevForeground, GA_ROOTOWNER) : nullptr,
        currentForeground,
        currentForeground ? GetAncestor(currentForeground, GA_ROOTOWNER) : nullptr,
    };
    for (HWND cand : candidates) {
        if (!cand) continue;
        for (HWND hwnd : windows) {
            if (hwnd && hwnd == cand) return hwnd;
        }
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// Layout planning
// ---------------------------------------------------------------------------

struct ButtonInfo {
    FrameworkElement element;
    double width = 0;
    bool running = false;
    int pinned = -1;  // 1 pinned, 0 not pinned, -1 unknown
    int desktopGroup = kTailGroupKey;
    bool overflow = false;
    std::wstring appId;
    std::vector<int> desktopGroups;
    std::vector<int> desktopGroupCounts;
    int primaryWindowCount = -1;
};

struct RunningEntry {
    ButtonInfo* button = nullptr;
    bool alias = false;
    int desktopGroup = kTailGroupKey;
};

struct ButtonInfoCacheEntry {
    int generation = -1;
    winrt::weak_ref<FrameworkElement> button;
    void* itemAbi = nullptr;
    int pinned = -1;
    bool hasWindows = false;
    int desktopGroup = kTailGroupKey;
    ULONGLONG resolvedAt = 0;
    std::vector<HWND> windows;
    std::vector<int> desktopGroups;
    std::vector<int> desktopGroupCounts;
};

std::unordered_map<void*, ButtonInfoCacheEntry> g_buttonInfoCache;
DesktopList g_desktopList;
int g_desktopListGeneration = -1;

const DesktopList& GetDesktopList() {
    if (g_desktopListGeneration != g_cacheGeneration) {
        g_desktopList = ReadDesktopList();
        g_desktopListGeneration = g_cacheGeneration;
    }
    return g_desktopList;
}

void InvalidateCache() {
    g_cacheGeneration++;
    g_buttonInfoCache.clear();
    g_proxyVisualCacheOpt.reset();
}

struct ResolvedButton {
    int pinned = -1;
    int desktopGroup = kTailGroupKey;
    std::vector<int> desktopGroups;
    std::vector<int> desktopGroupCounts;
    void* itemAbi = nullptr;
};

ResolvedButton ResolveButton(FrameworkElement const& button, bool useCache,
                             bool needWindows = true) {
    ResolvedButton result;
    void* key = winrt::get_abi(button);

    winrt::Windows::Foundation::IInspectable item = GetButtonItem(button);
    void* itemAbi = item
                        ? winrt::get_abi(item.as<winrt::Windows::Foundation::IUnknown>())
                        : nullptr;

    if (useCache && itemAbi) {
        auto it = g_buttonInfoCache.find(key);
        if (it != g_buttonInfoCache.end() &&
            it->second.generation == g_cacheGeneration &&
            it->second.button.get() == button &&
            it->second.itemAbi == itemAbi &&
            (!needWindows || it->second.hasWindows)) {
            result.pinned = it->second.pinned;
            result.desktopGroup = it->second.desktopGroup;
            result.desktopGroups = it->second.desktopGroups;
            result.desktopGroupCounts = it->second.desktopGroupCounts;
            result.itemAbi = itemAbi;
            return result;
        }
    }

    ViewModelKind kind = item ? GetViewModelKind(winrt::get_abi(item))
                              : ViewModelKind::kNone;
    result.itemAbi = itemAbi;
    result.pinned = ReadPinnedFromItem(item);

    std::vector<HWND> resolvedWindowList;
    bool resolvedWindows = false;
    if (needWindows && IsViewModelBridgeAvailable() &&
        kind != ViewModelKind::kNone) {
        // Resolve windows for all running buttons (including running pinned
        // apps) so their native buttons can be grouped by virtual desktop in
        // the middle zone.
        if (ResolveButtonWindows(item, kind, resolvedWindowList) &&
            !resolvedWindowList.empty()) {
            result.desktopGroups = DesktopGroupsForWindows(
                resolvedWindowList, GetDesktopList(),
                &result.desktopGroupCounts);
            result.desktopGroup =
                PrimaryDesktopGroup(result.desktopGroups, GetDesktopList());
            resolvedWindows = true;
        }
    }

    if (useCache && itemAbi) {
        ButtonInfoCacheEntry entry;
        entry.generation = g_cacheGeneration;
        entry.button = button;
        entry.itemAbi = itemAbi;
        entry.pinned = result.pinned;
        entry.hasWindows = resolvedWindows;
        entry.desktopGroup = result.desktopGroup;
        entry.desktopGroups = result.desktopGroups;
        entry.desktopGroupCounts = result.desktopGroupCounts;
        entry.resolvedAt = GetTickCount64();
        if (resolvedWindows) {
            entry.windows = std::move(resolvedWindowList);
        }
        g_buttonInfoCache[key] = std::move(entry);
    }
    return result;
}

bool TaskbarLayoutSupported(FrameworkElement const& content,
                            std::vector<FrameworkElement> const& systemButtons,
                            bool centered) {
    HWND window = g_taskbarWindow;
    if (!window) return false;
    RECT rect{};
    if (!GetWindowRect(window, &rect)) return false;
    if (rect.bottom - rect.top >= rect.right - rect.left) {
        static std::atomic<bool> loggedVertical;
        if (!loggedVertical.exchange(true)) {
            Wh_Log(L"Desktop Berths: vertical taskbar unsupported; staying native");
        }
        return false;
    }

    // Centered Windows taskbar (TaskbarAl == 1) is supported directly. When
    // TaskbarAl == 0, still guard against unknown custom mods placing Start far
    // to the right before we have taken over layout.
    if (!centered && !g_layoutActive.load()) {
        for (auto const& button : systemButtons) {
            if (GetSystemButtonKind(button) == SystemButtonKind::Start) {
                double x = ElementX(button, content);
                if (x > kStartLeftGuardX) {
                    static std::atomic<bool> loggedStartX;
                    if (!loggedStartX.exchange(true)) {
                        Wh_Log(L"Desktop Berths: StartButton X=%.1f > %.1f (TaskbarAl=0); staying native",
                               x, kStartLeftGuardX);
                    }
                    return false;
                }
                break;
            }
        }
    }
    return true;
}

struct PlanResult {
    bool ready = false;
    winrt::weak_ref<FrameworkElement> content;
    winrt::weak_ref<FrameworkElement> overlayHost;
    std::vector<std::tuple<FrameworkElement, bool>> pinnedStyles;
    std::vector<ProxyIconItem> pinnedProxies;
    std::vector<ProxyIconItem> desktopAliases;
    std::vector<double> separatorPositions;
};

enum class PlanZone { System, Pinned, Offscreen, Running };

struct Placement {
    winrt::weak_ref<FrameworkElement> element;
    float x;
    PlanZone zone = PlanZone::System;
    bool snap = false;
    int group = -1;
};

struct PrevPlacement {
    winrt::weak_ref<FrameworkElement> element;
    PlanZone zone = PlanZone::System;
    int group = -1;
};

// Only the arrange/inside flags are accessed from non-taskbar XAML threads.
// The plan containers are taskbar-thread-only and plain globals so their
// destructors do not leak per-thread buckets on unload.
std::unordered_map<void*, Placement> g_arrangePlan;
std::unordered_map<void*, PrevPlacement> g_prevPlan;
bool g_havePrevPlan = false;
bool g_lastCenteredMode = false;
uint64_t g_lastRunningLayoutKey = 0;
thread_local bool g_useArrangePlan = false;
thread_local bool g_insideArrange = false;
[[clang::no_destroy]] std::optional<PlanResult> g_planResultOpt;

PlanResult& PlanState() {
    if (!g_planResultOpt) g_planResultOpt.emplace();
    return *g_planResultOpt;
}

void PlanElement(FrameworkElement const& element, double x, PlanZone zone,
                 bool forceSnap = false, int group = -1) {
    void* key = winrt::get_abi(element);
    bool snap = false;
    if (zone != PlanZone::System) {
        if (!g_havePrevPlan || forceSnap) {
            // First arranged frame (or centered-mode app open/close): snap
            // directly to the new slot so icons never freeze across updated
            // separators.
            snap = true;
        } else {
            auto prev = g_prevPlan.find(key);
            if (prev != g_prevPlan.end() &&
                prev->second.element.get() == element) {
                // Cross-zone moves (pinned <-> running, visible <-> hidden) and
                // desktop-group changes snap; moves inside one group keep the
                // native animation.
                snap = prev->second.zone != zone ||
                       (zone == PlanZone::Running && group >= 0 &&
                        prev->second.group >= 0 &&
                        prev->second.group != group);
            } else if (zone == PlanZone::Offscreen) {
                snap = true;
            }
        }
    }
    g_arrangePlan.emplace(
        key, Placement{element, static_cast<float>(x), zone, snap, group});
}

bool BuildLayoutPlan() {
    g_arrangePlan.clear();
    PlanState() = {};
    try {
        auto repeater = GetTaskbarRepeater();
        auto content = repeater && repeater.XamlRoot()
                           ? repeater.XamlRoot().Content().try_as<FrameworkElement>()
                           : nullptr;
        if (!repeater || !content) return false;
        double repeaterX = ElementX(repeater, content);

        auto children = RepeaterElements(repeater);
        std::vector<ButtonInfo> taskButtons;
        std::vector<FrameworkElement> systemButtons;
        FrameworkElement overflowElement{nullptr};
        FrameworkElement trayExtensionElement{nullptr};
        // +1 for the overflow button appended after the loop: runningButtons/
        // pinnedSlots store ButtonInfo* into this vector, so it must never
        // reallocate while those pointers are live.
        taskButtons.reserve(children.size() + 1);

        for (auto const& child : children) {
            if (child.Visibility() != Visibility::Visible) continue;
            if (IsTaskButton(child) && ElementWidth(child) > 0) {
                taskButtons.push_back({child, ElementWidth(child), false});
            } else {
                auto kind = GetSystemButtonKind(child);
                if (kind == SystemButtonKind::Tray) {
                    trayExtensionElement = child;
                } else if (kind != SystemButtonKind::None &&
                           kind != SystemButtonKind::Widgets) {
                    // Widgets are left at their native position and reserved by
                    // ReserveNativeWidgets instead of being moved left.
                    systemButtons.push_back(child);
                } else if (winrt::get_class_name(child) ==
                               L"Taskbar.OverflowToggleButton" ||
                           child.Name() == L"OverflowButton") {
                    overflowElement = child;
                }
            }
        }

        bool centered = ReadTaskbarCentered();
        if (!TaskbarLayoutSupported(content, systemButtons, centered)) {
            return false;
        }
        if (g_havePrevPlan && g_lastCenteredMode != centered) {
            g_prevPlan.clear();
            g_havePrevPlan = false;
            g_lastRunningLayoutKey = 0;
        }
        g_lastCenteredMode = centered;
        g_layoutCentered.store(centered);

        auto rank = [](FrameworkElement const& element) {
            switch (GetSystemButtonKind(element)) {
                case SystemButtonKind::Start: return 0;
                case SystemButtonKind::Search: return 1;
                case SystemButtonKind::TaskView: return 2;
                default: return 3;
            }
        };
        std::stable_sort(systemButtons.begin(), systemButtons.end(),
                         [&](auto const& a, auto const& b) {
                             return rank(a) < rank(b);
                         });

        double systemWidth = 0.0;
        for (auto const& button : systemButtons) {
            double width = SystemButtonWidth(button);
            if (width > 0) systemWidth += width;
        }

        double contentW = EffectiveContentWidth(content, 4.0);
        auto tray = FindDirectChildByClass(content, L"SystemTray.SystemTrayFrame");
        double rightEdge = contentW;
        if (tray) {
            rightEdge = ElementX(tray, content);
        } else if (trayExtensionElement) {
            double trayX = ElementX(trayExtensionElement, content);
            double trayW = ElementWidth(trayExtensionElement);
            if (trayX > contentW / 2.0) {
                rightEdge = trayX;
            } else if (trayW > 0 && trayW < contentW) {
                // If recovering from a frame where the tray sat on the left,
                // reserve its width from the right edge so buttons never
                // overlap it during the snap-back arrange.
                rightEdge = contentW - trayW;
            }
        }
        double widgetsLeft = 0.0;
        ReserveNativeWidgets(content, contentW, widgetsLeft, rightEdge);
        rightEdge -= kTrayGapDip;
        double leftEdge =
            centered ? widgetsLeft : std::max(systemWidth, widgetsLeft);
        if (rightEdge <= leftEdge) {
            static std::atomic<bool> loggedBounds;
            if (!loggedBounds.exchange(true)) {
                Wh_Log(L"Desktop Berths: invalid span left=%.1f right=%.1f",
                       leftEdge, rightEdge);
            }
            return false;
        }

        for (auto& button : taskButtons) {
            button.running = ButtonIsRunning(button.element);
            auto resolved = ResolveButton(button.element, true, button.running);
            button.pinned = resolved.pinned;
            button.desktopGroup = resolved.desktopGroup;
            button.desktopGroups = std::move(resolved.desktopGroups);
            button.desktopGroupCounts = std::move(resolved.desktopGroupCounts);
            button.appId = ButtonAppId(button.element);
        }

        struct PinnedSlot {
            bool isProxy = false;
            ButtonInfo* button = nullptr;
            double width = 0;
        };
        std::vector<PinnedSlot> pinnedSlots;
        std::vector<ButtonInfo*> runningButtons;
        for (auto& button : taskButtons) {
            bool isPinned = button.pinned == 1;
            if (button.pinned < 0) isPinned = !button.running;

            if (button.running) {
                // Option A: ALL running apps (including running pinned apps)
                // place their native TaskListButton in the running zone grouped
                // by virtual desktop. When pinned apps are visible, running
                // pinned apps keep a static proxy launcher icon in the pinned
                // zone.
                runningButtons.push_back(&button);
                if (isPinned) {
                    pinnedSlots.push_back({true, &button, button.width});
                }
            } else if (isPinned) {
                pinnedSlots.push_back({false, &button, button.width});
            } else {
                runningButtons.push_back(&button);
            }
        }

        if (overflowElement) {
            overflowElement.UpdateLayout();
            double width = ElementWidth(overflowElement);
            if (width > 0) {
                taskButtons.push_back({overflowElement, width, true, 0,
                                       kTailGroupKey, true});
                runningButtons.push_back(&taskButtons.back());
            }
        }

        // Running zone grouped by virtual desktop index (computed before final
        // placement so centered mode can center [System][Pinned?][Running]).
        // A grouped taskbar button whose windows span several desktops gets
        // one native slot in its primary desktop group (current desktop when
        // possible) and clickable clone slots in the other desktop groups.
        const auto& desktopList = GetDesktopList();
        std::map<int, std::vector<RunningEntry>> groupsByKey;
        for (auto* button : runningButtons) {
            if (button->desktopGroups.empty()) {
                button->desktopGroups.push_back(button->desktopGroup);
            }
            int primary =
                PrimaryDesktopGroup(button->desktopGroups, desktopList);
            button->desktopGroup = primary;
            button->primaryWindowCount = -1;
            if (button->desktopGroupCounts.size() !=
                button->desktopGroups.size()) {
                button->desktopGroupCounts.assign(button->desktopGroups.size(),
                                                  0);
            }
            for (size_t gi = 0; gi < button->desktopGroups.size(); ++gi) {
                if (button->desktopGroups[gi] == primary) {
                    button->primaryWindowCount = button->desktopGroupCounts[gi];
                }
            }
            bool placedPrimary = false;
            for (int group : button->desktopGroups) {
                bool isPrimary = group == primary;
                placedPrimary = placedPrimary || isPrimary;
                groupsByKey[group].push_back({button, !isPrimary, group});
            }
            if (!placedPrimary) {
                groupsByKey[primary].push_back({button, false, primary});
            }
        }
        // Apply in-memory drag-reordered app order within each desktop group.
        for (auto& [key, buttons] : groupsByKey) {
            auto orderIt =
                g_groupOrder.find(GroupOrderKeyFor(desktopList, key));
            if (orderIt == g_groupOrder.end()) continue;
            SortByAppOrder(buttons, orderIt->second,
                           [](RunningEntry const& entry) -> std::wstring const& {
                               return entry.button->appId;
                           });
        }

        std::map<int, std::vector<RunningEntry>> orderedGroups;
        if (g_settings.showEmptyDesktops.load() && !desktopList.ids.empty()) {
            for (size_t i = 0; i < desktopList.ids.size(); ++i) {
                orderedGroups[static_cast<int>(i)];
            }
        }
        for (auto& [key, buttons] : groupsByKey) {
            orderedGroups[key] = std::move(buttons);
        }

        constexpr double kEmptyDesktopSlotWidth = 12.0;
        const double baseGap = g_settings.separatorLine.load() ? 14.0 : 8.0;
        double groupsWidth = 0.0;
        for (auto& [key, buttons] : orderedGroups) {
            if (buttons.empty()) {
                groupsWidth += kEmptyDesktopSlotWidth;
            } else {
                for (auto const& entry : buttons) {
                    groupsWidth += entry.button->width;
                }
            }
        }
        double gapsWidth = orderedGroups.size() > 1
                               ? baseGap * (orderedGroups.size() - 1)
                               : 0.0;
        double runningWidth = groupsWidth + gapsWidth;

        double pinnedWidth = 0.0;
        bool pinnedVisible = !IsPinnedHiddenForMode(centered);
        if (pinnedVisible) {
            for (auto const& slot : pinnedSlots) pinnedWidth += slot.width;
        }

        double systemStart = 0.0;
        double pinnedStart = leftEdge;
        double pinnedStep = 1.0;
        double runningStart;
        double step = 1.0;
        double freeSpan = 0.0;
        double leadGap = 0.0;
        double leadSepX = -1.0;

        if (!centered) {
            double span = std::max(0.0, rightEdge - pinnedStart);
            if (pinnedWidth > span && pinnedWidth > 0) {
                pinnedStep = span / pinnedWidth;
            }
            double pinnedEnd =
                pinnedVisible ? pinnedStart + pinnedWidth * pinnedStep
                              : pinnedStart;
            freeSpan = std::max(0.0, rightEdge - pinnedEnd);
            runningStart = pinnedEnd;
            if (runningWidth > 0) {
                if (runningWidth <= freeSpan) {
                    // Center the running zone relative to the full taskbar width
                    // (contentW / 2), clamping safely between the pinned zone
                    // and the tray when there isn't enough symmetric margin.
                    double idealStart = (contentW - runningWidth) / 2.0;
                    double minStart = std::min(
                        rightEdge, pinnedEnd + (pinnedVisible ? 12.0 : 0.0));
                    double maxStart =
                        std::max(minStart, rightEdge - runningWidth);
                    runningStart = std::clamp(idealStart, minStart, maxStart);
                } else if (freeSpan > 0) {
                    step = freeSpan / runningWidth;
                } else {
                    step = 0.0;
                }
            }
        } else {
            // Centered taskbar mode: keep [Start/Search/TaskView] + optional
            // [Pinned (static)] + [Running desktop groups] centered together as
            // one strip between native Widgets (if any) and the system tray.
            bool hasLead = (systemWidth > 0 || pinnedWidth > 0);
            if (runningWidth > 0 && hasLead) {
                leadGap = g_settings.separatorLine.load()
                              ? baseGap
                              : (pinnedVisible ? 12.0 : baseGap);
            }
            double availSpan = std::max(0.0, rightEdge - leftEdge);
            double rem = std::max(0.0, availSpan - systemWidth);
            freeSpan = rem;
            double dynamicWidth = pinnedWidth + leadGap + runningWidth;
            double blockStart = leftEdge;
            if (dynamicWidth <= rem) {
                double totalWidth = systemWidth + dynamicWidth;
                double idealStart = (contentW - totalWidth) / 2.0;
                double minStart = leftEdge;
                double maxStart = std::max(minStart, rightEdge - totalWidth);
                blockStart = std::clamp(idealStart, minStart, maxStart);
            } else if (dynamicWidth > 0) {
                double s = rem / dynamicWidth;
                pinnedStep = s;
                step = s;
                leadGap *= s;
            } else {
                step = 0.0;
                pinnedStep = 0.0;
            }
            systemStart = blockStart;
            pinnedStart = blockStart + systemWidth;
            double pinnedEnd = pinnedStart + pinnedWidth * pinnedStep;
            if (leadGap > 0 && g_settings.separatorLine.load()) {
                leadSepX = pinnedEnd + leadGap / 2.0;
            }
            runningStart = pinnedEnd + leadGap;
        }

        double sysCursor = systemStart;
        for (auto const& button : systemButtons) {
            double width = SystemButtonWidth(button);
            if (width > 0) {
                PlanElement(button, sysCursor - repeaterX, PlanZone::System);
                sysCursor += width;
            }
        }

        // Pinned zone: original Windows pinned order. Closed pinned apps use
        // their native button (with running indicator suppressed). Running
        // pinned apps use a static proxy launcher icon while their native
        // button lives in the running zone.
        // Find a closed pinned button (preferred) or Start button to clone
        // per-button tile styling (e.g. Matter's floating rounded squares) for
        // running pinned proxy icons so they look identical to unlaunched pins.
        ButtonTileStyle sharedTileStyle;
        for (auto const& slot : pinnedSlots) {
            if (!slot.isProxy && slot.button && slot.button->element) {
                sharedTileStyle = GetProxyVisual(slot.button->element).tile;
                if (sharedTileStyle.hasTile) break;
            }
        }
        if (!sharedTileStyle.hasTile) {
            for (auto const& sb : systemButtons) {
                if (GetSystemButtonKind(sb) == SystemButtonKind::Start) {
                    sharedTileStyle = GetProxyVisual(sb).tile;
                    if (sharedTileStyle.hasTile) break;
                }
            }
        }

        // Keep pinned apps strictly in Windows' native taskbar order so
        // Win+1..9 always matches the left pinned zone.
        size_t pinnedNativeCount = 0;
        size_t pinnedProxyCount = 0;
        double pinnedCursor = pinnedStart;
        for (auto const& slot : pinnedSlots) {
            double slotWidth = slot.width * pinnedStep;
            if (!slot.isProxy) {
                pinnedNativeCount++;
                PlanState().pinnedStyles.emplace_back(slot.button->element,
                                                       pinnedVisible);
                if (pinnedVisible) {
                    PlanElement(slot.button->element, pinnedCursor - repeaterX,
                                PlanZone::Pinned);
                } else {
                    // Moving the rect off-screen hides the pinned section
                    // without mutating Visibility/ItemsRepeater layout or
                    // Windows' pins.
                    PlanElement(slot.button->element,
                                kOffscreenX - repeaterX, PlanZone::Offscreen);
                }
            } else {
                pinnedProxyCount++;
                if (pinnedVisible) {
                    ProxyIconItem proxy;
                    proxy.sourceButton = slot.button->element;
                    proxy.poolKey = slot.button->appId.empty()
                                        ? ProxyKeyFor(slot.button->element, -1)
                                        : slot.button->appId;
                    proxy.x = pinnedCursor + VisualShiftX(slot.button->element);
                    proxy.width = slotWidth;
                    proxy.height = slot.button->element.ActualHeight();
                    auto const& visual =
                        GetProxyVisual(slot.button->element);
                    proxy.tile = sharedTileStyle.hasTile ? sharedTileStyle
                                                         : visual.tile;
                    proxy.iconSource = visual.iconSource;
                    proxy.iconWidth = visual.iconWidth;
                    proxy.iconHeight = visual.iconHeight;
                    proxy.tooltip = visual.tooltip;
                    PlanState().pinnedProxies.push_back(std::move(proxy));
                }
            }
            if (pinnedVisible) {
                pinnedCursor += slotWidth;
            }
        }

        // Track the centered running-zone layout signature (count, group
        // count, total running width, pinned visibility, per-button group and
        // order, and blockStart). Any change snaps running icons together with
        // the synchronously updated separators so icons never drift or strand.
        // Active drag previews keep native neighbor animations intact.
        uint64_t runningLayoutKey = 14695981039346656037ULL;
        auto mixHash = [&](uint64_t v) {
            runningLayoutKey ^= v;
            runningLayoutKey *= 1099511628211ULL;
        };
        mixHash(static_cast<uint64_t>(runningButtons.size()));
        mixHash(static_cast<uint64_t>(orderedGroups.size()));
        mixHash(static_cast<uint64_t>(pinnedVisible ? 1 : 0));
        mixHash(static_cast<uint64_t>(std::llround(runningWidth * 2.0)));
        mixHash(static_cast<uint64_t>(std::llround(runningStart * 2.0)));
        for (auto const& [key, buttons] : orderedGroups) {
            mixHash(static_cast<uint64_t>(key));
            mixHash(static_cast<uint64_t>(buttons.size()));
            for (auto const& entry : buttons) {
                auto* b = entry.button;
                mixHash(reinterpret_cast<uintptr_t>(winrt::get_abi(b->element)));
                mixHash(static_cast<uint64_t>(entry.alias ? 1 : 0));
            }
        }
        bool draggingNow = DragGestureState().active && DragGestureState().dragged;
        bool snapRunningForCenteredChange =
            centered && g_havePrevPlan && !draggingNow &&
            g_lastRunningLayoutKey != runningLayoutKey;
        if (!draggingNow) {
            g_lastRunningLayoutKey = runningLayoutKey;
        }

        double runningShiftX = 0.0;
        for (auto* b : runningButtons) {
            if (!b->overflow) {
                runningShiftX = VisualShiftX(b->element);
                break;
            }
        }
        if (leadSepX >= 0.0) {
            PlanState().separatorPositions.push_back(leadSepX + runningShiftX);
        }
        g_desktopZones.clear();
        g_runningSlots.clear();
        double x = runningStart;
        bool firstGroup = true;
        for (auto& [key, buttons] : orderedGroups) {
            if (!firstGroup) {
                double gapCenter = x + (baseGap * step) / 2.0 + runningShiftX;
                if (g_settings.separatorLine.load()) {
                    PlanState().separatorPositions.push_back(gapCenter);
                }
                x += baseGap * step;
            }
            firstGroup = false;
            double groupStartX = x + runningShiftX;
            if (buttons.empty()) {
                x += kEmptyDesktopSlotWidth * step;
                if (key >= 0 && key != kTailGroupKey) {
                    g_desktopZones.push_back(
                        {key, groupStartX, x + runningShiftX});
                }
                continue;
            }
            for (auto const& entry : buttons) {
                auto* button = entry.button;
                double btnStartX = x + runningShiftX;
                if (entry.alias) {
                    ProxyIconItem alias;
                    alias.sourceButton = button->element;
                    alias.poolKey = ProxyKeyFor(button->element, key);
                    if (key >= 0 &&
                        static_cast<size_t>(key) < desktopList.ids.size()) {
                        alias.desktopId = desktopList.ids[key];
                        alias.hasDesktopId = true;
                    }
                    alias.x = btnStartX;
                    alias.width = button->width * step;
                    alias.height = button->element.ActualHeight();
                    int aliasWindowCount = 0;
                    for (size_t gi = 0; gi < button->desktopGroups.size();
                         ++gi) {
                        if (button->desktopGroups[gi] == key) {
                            aliasWindowCount =
                                gi < button->desktopGroupCounts.size()
                                    ? button->desktopGroupCounts[gi]
                                    : 0;
                            break;
                        }
                    }
                    auto const& visual = GetProxyVisual(button->element);
                    alias.tile = visual.tile;
                    alias.showMultiWindow =
                        aliasWindowCount > 1 && visual.multiWindow.hasElement;
                    alias.multiWindow = visual.multiWindow;
                    alias.iconSource = visual.iconSource;
                    alias.iconWidth = visual.iconWidth;
                    alias.iconHeight = visual.iconHeight;
                    alias.tooltip = visual.tooltip;
                    PlanState().desktopAliases.push_back(std::move(alias));
                } else {
                    SetMultiWindowIndicatorHidden(
                        button->element,
                        button->desktopGroups.size() > 1 &&
                            button->primaryWindowCount == 1);
                    PlanElement(button->element, x - repeaterX,
                                PlanZone::Running,
                                snapRunningForCenteredChange, key);
                }
                x += button->width * step;
                if (!button->overflow && key >= 0 && key != kTailGroupKey) {
                    RunningButtonSlot slot;
                    if (!entry.alias) slot.button = button->element;
                    slot.desktopGroup = key;
                    slot.startX = btnStartX;
                    slot.endX = x + runningShiftX;
                    slot.appId = button->appId;
                    slot.isAlias = entry.alias;
                    g_runningSlots.push_back(std::move(slot));
                }
            }
            if (key >= 0 && key != kTailGroupKey) {
                g_desktopZones.push_back({key, groupStartX, x + runningShiftX});
            }
        }

        static size_t s_lastSig[7] = {SIZE_MAX, 0, 0, 0, 0, 0, 0};
        size_t sig[7] = {taskButtons.size(), pinnedNativeCount,
                         pinnedProxyCount, runningButtons.size(),
                         orderedGroups.size(), pinnedVisible ? 1u : 0u,
                         centered ? 1u : 0u};
        if (memcmp(sig, s_lastSig, sizeof(sig)) != 0) {
            memcpy(s_lastSig, sig, sizeof(sig));
            Wh_Log(L"Desktop Berths: plan total=%zu pinnedNative=%zu "
                   L"pinnedProxy=%zu running=%zu groups=%zu pinnedVisible=%zu "
                   L"centered=%zu left=%.1f right=%.1f contentW=%.1f repX=%.1f freeSpan=%.1f runningWidth=%.1f tray=%d",
                   sig[0], sig[1], sig[2], sig[3], sig[4], sig[5], sig[6],
                   leftEdge, rightEdge,
                   contentW, repeaterX,
                   freeSpan, runningWidth,
                   (tray || trayExtensionElement) ? 1 : 0);
        }

        g_prevPlan.clear();
        for (auto const& [key, placement] : g_arrangePlan) {
            g_prevPlan.emplace(
                key, PrevPlacement{placement.element, placement.zone,
                                   placement.group});
        }
        g_havePrevPlan = true;

        PlanState().content = content;
        PlanState().overlayHost = ResolveOverlayHost(content);
        PlanState().ready = true;
        return true;
    } catch (...) {
        g_arrangePlan.clear();
        PlanState() = {};
        Wh_Log(L"Desktop Berths: layout pass failed safely");
        return false;
    }
}

// ---------------------------------------------------------------------------
// Arrange hooks (adapted from Taskbar Split, GPL-3.0)
// ---------------------------------------------------------------------------

using ArrangeOverride_t = HRESULT(WINAPI*)(void*, void*,
                                           winrt::Windows::Foundation::Size,
                                           winrt::Windows::Foundation::Size*);
ArrangeOverride_t ArrangeOverride_Original = nullptr;
HWND EnsureTaskbarWindow();
void RequestRefresh();

using ElementArrange_t =
    HRESULT(WINAPI*)(void*, winrt::Windows::Foundation::Rect);
ElementArrange_t ElementArrange_Original = nullptr;

void SnapElementOffsetX(FrameworkElement const& element, float rectX) {
    if (!IsTaskButton(element)) return;
    try {
        auto visual =
            Hosting::ElementCompositionPreview::GetElementVisual(element);
        visual.StopAnimation(L"Offset");
        // Zero any leftover Translation from an in-flight native reposition
        // transition or drag settle animation.
        ZeroElementTranslation(element);
        float marginLeft = static_cast<float>(element.Margin().Left);
        float targetX = rectX + marginLeft;
        auto offset = visual.Offset();
        if (std::abs(offset.x - targetX) > 0.05f) {
            static std::atomic<int> loggedSnaps{0};
            if (loggedSnaps.fetch_add(1) < 3) {
                Wh_Log(L"Desktop Berths: snap offset %.1f -> %.1f "
                       L"(rectX=%.1f mL=%.1f)",
                       offset.x, targetX, rectX, marginLeft);
            }
            offset.x = targetX;
            visual.Offset(offset);
        }
    } catch (...) {
    }
}

HRESULT WINAPI ElementArrange_Hook(void* self,
                                   winrt::Windows::Foundation::Rect rect) {
    FrameworkElement snappedElement{nullptr};
    float snappedX = 0.0f;
    if (g_useArrangePlan && !g_unloading) {
        try {
            FrameworkElement element{nullptr};
            reinterpret_cast<::IUnknown*>(self)->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
            if (element) {
                auto found = g_arrangePlan.find(winrt::get_abi(element));
                if (found != g_arrangePlan.end()) {
                    auto dragged = DragGestureState().source.get();
                    if (DragGestureState().active && DragGestureState().dragged &&
                        dragged && dragged == element) {
                        // Keep the held button's layout slot frozen so its
                        // pointer-relative Translation stays 1:1 while
                        // neighbours animate into their new preview slots.
                        rect.X = DragGestureState().originalSlotX;
                    } else {
                        rect.X = found->second.x;
                        auto settleEl = g_dragSettle.active
                                            ? g_dragSettle.element.get()
                                            : nullptr;
                        if (found->second.snap &&
                            !(settleEl && settleEl == element)) {
                            // Disable native reposition for this element only.
                            HoldNativeAnimation(element);
                            snappedElement = element;
                            snappedX = found->second.x;
                        }
                    }
                }
            }
        } catch (...) {
        }
    }
    HRESULT hr = ElementArrange_Original(self, rect);
    if (snappedElement) {
        try {
            SnapElementOffsetX(snappedElement, snappedX);
        } catch (...) {
        }
    }
    return hr;
}

// vtable slot 92 is an undocumented layout detail of Windows.UI.Xaml's
// UIElement. Verify the slot still points at executable code inside
// Windows.UI.Xaml.dll before hooking it, so a future layout change degrades to
// the native taskbar instead of patching an arbitrary function.
bool IsValidArrangeTarget(void* fn) {
    if (!fn) return false;
    HMODULE xamlModule = GetModuleHandleW(L"Windows.UI.Xaml.dll");
    if (!xamlModule) return false;
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(fn), &module) ||
        module != xamlModule) {
        return false;
    }
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(fn, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT ||
        (mbi.Protect & PAGE_GUARD) != 0) {
        return false;
    }
    constexpr DWORD kExecutable = PAGE_EXECUTE | PAGE_EXECUTE_READ |
                                  PAGE_EXECUTE_READWRITE |
                                  PAGE_EXECUTE_WRITECOPY;
    return (mbi.Protect & kExecutable) != 0;
}

bool EnsureArrangeHook() {
    if (ElementArrange_Original) return true;
    if (g_unloading) return false;
    try {
        Shapes::Rectangle rectangle;
        IUIElement element = rectangle;
        auto vtable = *reinterpret_cast<void***>(winrt::get_abi(element));
        void* arrangePtr = vtable[92];
        if (!IsValidArrangeTarget(arrangePtr)) {
            static std::atomic<bool> loggedInvalid;
            if (!loggedInvalid.exchange(true)) {
                Wh_Log(L"Desktop Berths: UIElement::Arrange slot %p failed "
                       L"validation (build=%lu); staying native",
                       arrangePtr, vd_move::GetRealWindowsBuild());
            }
            return false;
        }
        auto arrange = reinterpret_cast<ElementArrange_t>(arrangePtr);
        if (!WindhawkUtils::SetFunctionHook(arrange, ElementArrange_Hook,
                                            &ElementArrange_Original)) {
            Wh_Log(L"Desktop Berths: SetFunctionHook(UIElement::Arrange) failed");
            return false;
        }
        Wh_ApplyHookOperations();
        return true;
    } catch (...) {
        Wh_Log(L"Desktop Berths: EnsureArrangeHook threw");
        return false;
    }
}

struct PendingOverlayState {
    winrt::weak_ref<FrameworkElement> content;
    bool showSeparators = false;
    std::vector<double> separatorPositions;
    bool showProxies = false;
    std::vector<ProxyIconItem> pinnedProxies;
    bool showAliases = false;
    std::vector<ProxyIconItem> desktopAliases;
};

[[clang::no_destroy]] std::optional<PendingOverlayState> g_pendingOverlaysOpt;

PendingOverlayState& PendingOverlays() {
    if (!g_pendingOverlaysOpt) g_pendingOverlaysOpt.emplace();
    return *g_pendingOverlaysOpt;
}
std::atomic<bool> g_overlayUpdateQueued{false};
UINT UpdateOverlaysMessage();

void ApplyPendingOverlays() {
    if (g_unloading) return;
    auto content = PendingOverlays().content.get();
    if (!content) {
        PinnedProxies().HideAll();
        DesktopAliases().HideAll();
        Separators().HideAll();
        return;
    }
    bool isLight = ReadSystemUsesLightTheme(false);
    if (PendingOverlays().showSeparators &&
        !PendingOverlays().separatorPositions.empty()) {
        Separators().Update(content, PendingOverlays().separatorPositions,
                            isLight);
    } else {
        Separators().HideAll();
    }
    if (PendingOverlays().showProxies &&
        !PendingOverlays().pinnedProxies.empty()) {
        PinnedProxies().Update(content, PendingOverlays().pinnedProxies);
    } else {
        PinnedProxies().HideAll();
    }
    if (PendingOverlays().showAliases &&
        !PendingOverlays().desktopAliases.empty()) {
        DesktopAliases().Update(content, PendingOverlays().desktopAliases);
    } else {
        DesktopAliases().HideAll();
    }
    g_dragContent = content;
    if (!g_settings.dragToMoveDesktop.load()) {
        DragHighlight().Hide();
    }
}

void ApplyPostArrangePlan() {
    if (!PlanState().ready) {
        g_layoutActive = false;
        RestoreAllSuppressed();
        RestoreAllMultiWindowHidden();
        RestoreAllButtonAnims();
        g_prevPlan.clear();
        g_havePrevPlan = false;
        g_lastRunningLayoutKey = 0;
        PendingOverlays() = {};
        AbortActiveDrag();
        DragHighlight().Hide();
        PinnedProxies().HideAll();
        DesktopAliases().HideAll();
        Separators().HideAll();
        return;
    }
    g_layoutActive = true;
    PruneDeadButtonAnims();

    // Snap only cross-zone / first-pass buttons. Buttons that merely shifted
    // within the running zone keep running their native reposition animation;
    // snapped ones are committed here too for siblings the repeater skipped.
    // Never snap the actively dragged button (its Translation tracks the pointer).
    auto draggedElement = (DragGestureState().active && DragGestureState().dragged)
                              ? DragGestureState().source.get()
                              : nullptr;
    auto settleElement = g_dragSettle.active ? g_dragSettle.element.get()
                                             : nullptr;
    for (auto const& [key, placement] : g_arrangePlan) {
        auto element = placement.element.get();
        if (!element) continue;
        if (draggedElement && element == draggedElement) continue;
        if (settleElement && element == settleElement) continue;
        if (placement.snap) {
            HoldNativeAnimation(element);
            SnapElementOffsetX(element, placement.x);
        }
    }

    // Finish a completed drag gesture: keep the icon under the pointer while
    // the preview layout settles, then snap it into its target slot.
    bool haveSettlePlanX = false;
    float settlePlanX = 0.0f;
    if (settleElement) {
        auto planIt = g_arrangePlan.find(winrt::get_abi(settleElement));
        if (planIt != g_arrangePlan.end()) {
            haveSettlePlanX = true;
            settlePlanX = planIt->second.x;
        }
    }
    UpdateDragSettleAfterLayout(haveSettlePlanX, settlePlanX);

    // Pinned visual suppression/restoration.
    bool pinnedHidden = IsPinnedHiddenForMode(g_layoutCentered.load());
    std::unordered_map<void*, bool> desired;
    for (auto const& [element, suppress] : PlanState().pinnedStyles) {
        desired[winrt::get_abi(element)] = suppress;
        ApplyPinnedStyle(element, suppress && !pinnedHidden);
    }
    // Restore any button that was suppressed last pass but is no longer a
    // static-pinned button.
    for (auto it = g_suppressed.begin(); it != g_suppressed.end();) {
        auto element = it->second.button.get();
        if (!element || desired.find(it->first) == desired.end() ||
            !desired[it->first]) {
            RestoreSuppressedButton(it->second);
            it = g_suppressed.erase(it);
        } else {
            ++it;
        }
    }

    try {
        auto content = PlanState().content.get();
        // Defer overlay visual-tree mutation out of ArrangeOverride so XAML
        // never rejects Panel.Children.Append during an active layout pass.
        PendingOverlays().content = content;
        PendingOverlays().showSeparators =
            g_settings.separatorLine.load() && content != nullptr;
        PendingOverlays().separatorPositions =
            std::move(PlanState().separatorPositions);
        PendingOverlays().showProxies =
            content != nullptr && !pinnedHidden;
        PendingOverlays().pinnedProxies =
            std::move(PlanState().pinnedProxies);
        PendingOverlays().showAliases = content != nullptr;
        PendingOverlays().desktopAliases =
            std::move(PlanState().desktopAliases);

        auto overlayHost = PlanState().overlayHost.get();
        bool canSyncSeparators =
            !PendingOverlays().showSeparators ||
            PendingOverlays().separatorPositions.empty() ||
            (Separators().canvas && Separators().host == overlayHost &&
             Separators().pool.size() >=
                 PendingOverlays().separatorPositions.size());
        bool canSyncProxies =
            !PendingOverlays().showProxies ||
            PendingOverlays().pinnedProxies.empty() ||
            (PinnedProxies().canvas && PinnedProxies().host == overlayHost &&
             PinnedProxies().pool.size() >=
                 PendingOverlays().pinnedProxies.size());
        bool canSyncAliases =
            !PendingOverlays().showAliases ||
            PendingOverlays().desktopAliases.empty() ||
            (DesktopAliases().canvas && DesktopAliases().host == overlayHost &&
             DesktopAliases().pool.size() >=
                 PendingOverlays().desktopAliases.size());

        // When overlay canvases and pooled slots already exist, update their
        // coordinates/visibility synchronously right after Arrange so closing or
        // launching a pinned app never flashes a blank hole on the left.
        if (overlayHost && canSyncSeparators && canSyncProxies &&
            canSyncAliases) {
            ApplyPendingOverlays();
        } else {
            HWND window = g_taskbarWindow;
            if (window && g_taskbarSubclassed &&
                !g_overlayUpdateQueued.exchange(true)) {
                if (!PostMessageW(window, UpdateOverlaysMessage(), 0, 0)) {
                    g_overlayUpdateQueued = false;
                }
            }
        }
    } catch (...) {
        Wh_Log(L"Desktop Berths: failed to queue overlay update");
    }
}

HRESULT WINAPI ArrangeOverride_Hook(
    void* self, void* context, winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    if (g_unloading || g_insideArrange) {
        bool saved = g_useArrangePlan;
        g_useArrangePlan = false;
        HRESULT result =
            ArrangeOverride_Original(self, context, size, resultSize);
        g_useArrangePlan = saved;
        return result;
    }
    struct ArrangeGuard {
        ArrangeGuard() { g_insideArrange = true; }
        ~ArrangeGuard() {
            g_useArrangePlan = false;
            g_arrangePlan.clear();
            PlanState() = {};
            g_insideArrange = false;
        }
    } guard;

    HWND window = EnsureTaskbarWindow();
    static std::atomic<bool> loggedArrangeEntry;
    if (!loggedArrangeEntry.exchange(true)) {
        Wh_Log(L"Desktop Berths: ArrangeOverride_Hook entered (win=%p sub=%d)",
               window, g_taskbarSubclassed.load() ? 1 : 0);
    }
    if (!window || !g_taskbarSubclassed ||
        GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId()) {
        return ArrangeOverride_Original(self, context, size, resultSize);
    }

    try {
        winrt::Windows::Foundation::IUnknown caller{nullptr};
        winrt::copy_from_abi(caller, self);
        auto layout = caller.try_as<winrt::Microsoft::UI::Xaml::Controls::Layout>();
        auto element = GetTaskbarRepeater();
        auto repeater =
            element ? element.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>()
                    : nullptr;
        auto primary = repeater ? repeater.Layout() : nullptr;
        if (!layout || !primary ||
            layout.as<winrt::Windows::Foundation::IUnknown>() !=
                primary.as<winrt::Windows::Foundation::IUnknown>()) {
            static std::atomic<bool> loggedMismatch;
            if (!loggedMismatch.exchange(true)) {
                Wh_Log(L"Desktop Berths: ArrangeOverride skip "
                       L"(layout=%d rep=%d primary=%d)",
                       layout ? 1 : 0, repeater ? 1 : 0, primary ? 1 : 0);
            }
            return ArrangeOverride_Original(self, context, size, resultSize);
        }
    } catch (...) {
        static std::atomic<bool> loggedCatch;
        if (!loggedCatch.exchange(true)) {
            Wh_Log(L"Desktop Berths: ArrangeOverride layout match threw");
        }
        return ArrangeOverride_Original(self, context, size, resultSize);
    }

    bool planReady = false;
    try {
        if (EnsureArrangeHook()) {
            planReady = BuildLayoutPlan();
            g_useArrangePlan = planReady;
        }
    } catch (...) {
        g_arrangePlan.clear();
        g_useArrangePlan = false;
        planReady = false;
    }

    HRESULT result =
        ArrangeOverride_Original(self, context, size, resultSize);
    g_useArrangePlan = false;

    if (!g_unloading) {
        try {
            ApplyPostArrangePlan();
        } catch (...) {
            Wh_Log(L"Desktop Berths: post-arrange pass failed safely");
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// TaskListButton hooks
// ---------------------------------------------------------------------------

using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void*);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original =
    nullptr;

FrameworkElement TaskListButtonElementFromSelf(void* self) {
    if (!self) return nullptr;
    try {
        winrt::Windows::Foundation::IUnknown abiObject{nullptr};
        winrt::copy_from_abi(abiObject, static_cast<void**>(self) + 3);
        return abiObject.try_as<FrameworkElement>();
    } catch (...) {
        return nullptr;
    }
}

struct RunningStateCache {
    winrt::weak_ref<FrameworkElement> element;
    bool running = false;
    int pinned = -1;
    int windowCount = -1;
};
std::unordered_map<void*, RunningStateCache> g_lastRunningState;

void WINAPI TaskListButton_UpdateVisualStates_Hook(void* self) {
    if (!TaskListButton_UpdateVisualStates_Original) return;
    TaskListButton_UpdateVisualStates_Original(self);
    if (g_unloading) return;

    try {
        auto element = TaskListButtonElementFromSelf(self);
        if (!element) return;

        bool running = ButtonIsRunning(element);
        void* abiKey = winrt::get_abi(element);
        int pinned = -1;
        bool haveCachedPinned = false;
        auto stateIt = g_lastRunningState.find(self);
        if (stateIt != g_lastRunningState.end() &&
            stateIt->second.element.get() == element &&
            stateIt->second.running == running) {
            auto cacheIt = g_buttonInfoCache.find(abiKey);
            if (cacheIt != g_buttonInfoCache.end() &&
                cacheIt->second.generation == g_cacheGeneration &&
                cacheIt->second.button.get() == element) {
                // Same element and running state with a valid cache entry:
                // skip the view-model/window re-resolution that used to run
                // on every hover/press/progress visual-state update.
                pinned = stateIt->second.pinned;
                haveCachedPinned = true;
            }
        }
        if (!haveCachedPinned) {
            g_buttonInfoCache.erase(abiKey);
            auto resolved = ResolveButton(element, true, running);
            pinned = resolved.pinned;
        }
        if (pinned < 0 && !running) pinned = 1;
        int windowCount = ReadButtonTotalWindowCount(element);

        static uint32_t s_pruneTick = 0;
        if ((++s_pruneTick & 0x7F) == 0) {
            for (auto it = g_lastRunningState.begin();
                 it != g_lastRunningState.end();) {
                if (!it->second.element.get()) {
                    it = g_lastRunningState.erase(it);
                } else {
                    ++it;
                }
            }
        }
        auto [entry, inserted] = g_lastRunningState.emplace(
            self, RunningStateCache{element, running, pinned, windowCount});
        bool countChanged = !inserted && windowCount >= 0 &&
                            entry->second.windowCount >= 0 &&
                            entry->second.windowCount != windowCount;
        if (inserted || entry->second.element.get() != element ||
            entry->second.running != running ||
            entry->second.pinned != pinned || countChanged) {
            int nextWindowCount =
                windowCount >= 0 ? windowCount : entry->second.windowCount;
            entry->second = RunningStateCache{element, running, pinned,
                                              nextWindowCount};
            InvalidateCache();
            RequestRefresh();
        }

        // Re-assert static pinned appearance only for closed pinned buttons.
        // Running pinned apps keep their native running indicator in the
        // middle zone.
        bool isPinnedStatic = g_layoutActive && !running &&
                              (pinned == 1 || pinned < 0) &&
                              !IsPinnedHiddenForMode(g_layoutCentered.load());
        ApplyPinnedStyle(element, isPinnedStatic);
        ReassertMultiWindowIndicatorHidden(element);
    } catch (...) {
    }
}

// ---------------------------------------------------------------------------
// Signature polling (catches desktop switch / window moved between desktops)
// ---------------------------------------------------------------------------

std::wstring ComputeLayoutSignature() {
    std::wstring signature;
    try {
        auto list = ReadDesktopList();
        wchar_t buffer[160];
        swprintf_s(buffer, L"T%d|L%d|D%zu:%d|", ReadTaskbarCentered() ? 1 : 0,
                   ReadSystemUsesLightTheme(false) ? 1 : 0, list.ids.size(),
                   list.CurrentIndex());
        signature += buffer;
        for (auto const& id : list.ids) {
            signature.append(reinterpret_cast<wchar_t const*>(&id),
                             sizeof(GUID) / sizeof(wchar_t));
        }

        auto repeater = GetTaskbarRepeater();
        if (!repeater) return signature;
        auto children = RepeaterElements(repeater);
        for (auto const& child : children) {
            if (!IsTaskButton(child)) continue;
            bool running = ButtonIsRunning(child);
            void* key = winrt::get_abi(child);
            // Re-resolve every tick so a window added to or removed from an
            // existing desktop group is seen within one poll: the cached HWND
            // list and total-count shortcut could miss a change while the
            // signature only carries desktop indices and per-group counts.
            auto cacheIt = g_buttonInfoCache.find(key);
            if (cacheIt != g_buttonInfoCache.end()) {
                g_buttonInfoCache.erase(cacheIt);
            }
            auto resolved = ResolveButton(child, true, running);
            int pinned = resolved.pinned;
            auto const& groups = resolved.desktopGroups;
            auto const& counts = resolved.desktopGroupCounts;
            swprintf_s(buffer, L"|%p:%d:%d:", key, running ? 1 : 0, pinned);
            signature += buffer;
            for (size_t gi = 0; gi < groups.size(); ++gi) {
                if (gi > 0) signature += L",";
                int count = gi < counts.size() ? counts[gi] : 0;
                swprintf_s(buffer, L"%d:%d", groups[gi], count);
                signature += buffer;
            }
        }
    } catch (...) {
    }
    return signature;
}

std::wstring g_lastSignature;

void CheckAndRefreshOnChange() {
    if (g_unloading) return;
    std::wstring signature = ComputeLayoutSignature();
    if (signature != g_lastSignature) {
        g_lastSignature = std::move(signature);
        InvalidateCache();
        RequestRefresh();
    }
}

// ---------------------------------------------------------------------------
// Taskbar window, subclass, refresh
// ---------------------------------------------------------------------------

UINT_PTR RefreshTimerId() {
    static int idToken;
    return reinterpret_cast<UINT_PTR>(&idToken);
}
constexpr UINT kRefreshTimerIntervalMs = 1000;

std::atomic<bool> g_refreshQueued{false};
std::atomic<bool> g_timerInstalled{false};
std::atomic<bool> g_viewHooksInstalled{false};

UINT RefreshMessage() {
    static UINT value =
        RegisterWindowMessageW(L"Windhawk_DesktopBerths_Refresh_" WH_MOD_ID);
    return value;
}

UINT RestoreMessage() {
    static UINT value =
        RegisterWindowMessageW(L"Windhawk_DesktopBerths_Restore_" WH_MOD_ID);
    return value;
}

UINT UpdateOverlaysMessage() {
    static UINT value =
        RegisterWindowMessageW(L"Windhawk_DesktopBerths_Overlays_" WH_MOD_ID);
    return value;
}

void ResetRuntimeState(HWND window, bool clearingWindow) {
    if (g_timerInstalled.exchange(false)) {
        KillTimer(window, RefreshTimerId());
    }
    KillTimer(window, AnimRestoreTimerId());
    AbortActiveDrag();
    // Explicit UI-thread release for globals marked [[clang::no_destroy]].
    if (g_dragGestureOpt) g_dragGestureOpt.reset();
    g_dragSettle = DragSettle{};
    g_dragContent = {};
    if (g_planResultOpt) g_planResultOpt.reset();
    g_arrangePlan.clear();
    RestoreAllSuppressed();
    RestoreAllMultiWindowHidden();
    RestoreAllButtonAnims();
    if (g_savedAnimsOpt) g_savedAnimsOpt.reset();
    g_prevPlan.clear();
    g_havePrevPlan = false;
    g_lastRunningLayoutKey = 0;
    g_lastSignature.clear();
    g_buttonInfoCache.clear();
    g_proxyVisualCacheOpt.reset();
    g_groupOrder.clear();
    if (g_dragHighlightOpt) {
        g_dragHighlightOpt->Cleanup();
        g_dragHighlightOpt.reset();
    }
    g_desktopZones.clear();
    g_runningSlots.clear();
    if (g_pendingOverlaysOpt) g_pendingOverlaysOpt.reset();
    g_overlayUpdateQueued = false;
    if (g_pinnedProxiesOpt) {
        g_pinnedProxiesOpt->Cleanup();
        g_pinnedProxiesOpt.reset();
    }
    if (g_desktopAliasesOpt) {
        g_desktopAliasesOpt->Cleanup();
        g_desktopAliasesOpt.reset();
    }
    if (g_separatorsOpt) {
        g_separatorsOpt->Cleanup();
        g_separatorsOpt.reset();
    }
    vd_move::Release();
    ReleaseVDM();
    if (clearingWindow) {
        g_widgetsInvalidated = true;
        g_taskbarWindow = nullptr;
        g_taskbarSubclassed = false;
        g_refreshQueued = false;
        g_repeaterCacheInvalidated = true;
    }
}

LRESULT CALLBACK TaskbarSubclassProc(HWND window, UINT message, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR) {
    if (message == WM_TIMER && wParam == RefreshTimerId()) {
        CheckAndRefreshOnChange();
        return 0;
    }
    if (message == WM_TIMER && wParam == AnimRestoreTimerId()) {
        if (g_dragSettle.active &&
            GetTickCount64() >= g_dragSettle.expireAt) {
            RequestRefresh();
        }
        RestoreSettledButtonAnims();
        return 0;
    }
    if (message == WM_NCDESTROY) {
        ResetRuntimeState(window, true);
    }
    if (message == UpdateOverlaysMessage()) {
        g_overlayUpdateQueued = false;
        ApplyPendingOverlays();
        return 0;
    }
    if (message == RefreshMessage()) {
        g_refreshQueued = false;
        if (!g_unloading) {
            if (!g_timerInstalled.exchange(true)) {
                if (!SetTimer(window, RefreshTimerId(), kRefreshTimerIntervalMs,
                              nullptr)) {
                    g_timerInstalled = false;
                    Wh_Log(L"Desktop Berths: SetTimer failed (%lu)",
                           GetLastError());
                }
            }
            InvalidateCache();
            try {
                if (auto repeater = GetTaskbarRepeater()) {
                    repeater.InvalidateArrange();
                } else {
                    static std::atomic<bool> loggedNoRep;
                    if (!loggedNoRep.exchange(true)) {
                        Wh_Log(L"Desktop Berths: RefreshMessage could not get repeater");
                    }
                }
            } catch (...) {
                Wh_Log(L"Desktop Berths: refresh failed, element disconnected");
            }
        }
        return 0;
    }
    if (message == RestoreMessage()) {
        ResetRuntimeState(window, false);
        try {
            if (auto repeater = GetTaskbarRepeater()) {
                // g_unloading disables rect rewriting during this layout.
                repeater.InvalidateArrange();
                repeater.UpdateLayout();
            }
        } catch (...) {
            Wh_Log(L"Desktop Berths: native layout refresh failed on unload");
        }
        return 0;
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

HWND EnsureTaskbarWindow() {
    HWND window = g_taskbarWindow;
    if (window && !IsWindow(window)) {
        g_taskbarWindow = nullptr;
        g_taskbarSubclassed = false;
        g_refreshQueued = false;
        g_timerInstalled = false;
        g_repeaterCacheInvalidated = true;
        window = nullptr;
    }
    if (!window && !g_unloading) {
        window = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (window) {
            DWORD processId = 0;
            GetWindowThreadProcessId(window, &processId);
            if (processId != GetCurrentProcessId()) window = nullptr;
        }
        if (window) g_taskbarWindow = window;
    }
    if (window && !g_taskbarSubclassed && !g_unloading &&
        GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId() &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(window,
                                                      TaskbarSubclassProc, 0)) {
        g_taskbarSubclassed = true;
        if (!g_timerInstalled.exchange(true)) {
            SetTimer(window, RefreshTimerId(), kRefreshTimerIntervalMs, nullptr);
        }
    }
    return window;
}

void RequestRefresh() {
    if (g_unloading) return;
    HWND window = g_taskbarWindow;
    if (!window || !g_taskbarSubclassed || g_refreshQueued.exchange(true)) {
        return;
    }
    if (!PostMessageW(window, RefreshMessage(), 0, 0)) {
        g_refreshQueued = false;
    }
}

// ---------------------------------------------------------------------------
// Symbol hooks
// ---------------------------------------------------------------------------

// CTaskBand::CurrentVirtualDesktopChanged gives an immediate refresh on
// desktop switch; polling still covers window moves and desktop changes.
using CTaskBand_CurrentVirtualDesktopChanged_t =
    HRESULT(WINAPI*)(void*, void*, void*);
CTaskBand_CurrentVirtualDesktopChanged_t
    CTaskBand_CurrentVirtualDesktopChanged_Original = nullptr;
HRESULT WINAPI CTaskBand_CurrentVirtualDesktopChanged_Hook(void* pThis,
                                                          void* oldDesktop,
                                                          void* newDesktop) {
    HRESULT hr = CTaskBand_CurrentVirtualDesktopChanged_Original(
        pThis, oldDesktop, newDesktop);
    CheckAndRefreshOnChange();
    return hr;
}

using CTaskBand_CurrentVirtualDesktopChangedPre24H2_t =
    HRESULT(WINAPI*)(void*, void*, void*, void*);
CTaskBand_CurrentVirtualDesktopChangedPre24H2_t
    CTaskBand_CurrentVirtualDesktopChangedPre24H2_Original = nullptr;
HRESULT WINAPI CTaskBand_CurrentVirtualDesktopChangedPre24H2_Hook(
    void* pThis, void* objectArray, void* oldDesktop, void* newDesktop) {
    HRESULT hr = CTaskBand_CurrentVirtualDesktopChangedPre24H2_Original(
        pThis, objectArray, oldDesktop, newDesktop);
    CheckAndRefreshOnChange();
    return hr;
}

CTaskBand_CurrentVirtualDesktopChanged_t
    CTaskBand_CurrentVirtualDesktopChangedAnimated_Original = nullptr;
HRESULT WINAPI CTaskBand_CurrentVirtualDesktopChangedAnimated_Hook(
    void* pThis, void* oldDesktop, void* newDesktop) {
    HRESULT hr = CTaskBand_CurrentVirtualDesktopChangedAnimated_Original(
        pThis, oldDesktop, newDesktop);
    CheckAndRefreshOnChange();
    return hr;
}

bool HookTaskbarHostSymbols() {
    HMODULE module =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return false;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &RefCount_Decref_Original},
        {{LR"(public: virtual long __cdecl CTaskBand::CurrentVirtualDesktopChanged(struct IVirtualDesktop *,struct IVirtualDesktop *))"},
         &CTaskBand_CurrentVirtualDesktopChanged_Original,
         CTaskBand_CurrentVirtualDesktopChanged_Hook,
         true},
        {{LR"(public: virtual long __cdecl CTaskBand::CurrentVirtualDesktopChanged(struct IObjectArray *,struct IVirtualDesktop *,struct IVirtualDesktop *))"},
         &CTaskBand_CurrentVirtualDesktopChangedPre24H2_Original,
         CTaskBand_CurrentVirtualDesktopChangedPre24H2_Hook,
         true},
        {{LR"(public: virtual long __cdecl CTaskBand::CurrentVirtualDesktopChangedAnimated(struct IVirtualDesktop *,struct IVirtualDesktop *))"},
         &CTaskBand_CurrentVirtualDesktopChangedAnimated_Original,
         CTaskBand_CurrentVirtualDesktopChangedAnimated_Hook,
         true},
    };
    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      ARRAYSIZE(taskbarDllHooks));
}

bool HookTaskbarViewSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayout,struct winrt::Microsoft::UI::Xaml::Controls::IVirtualizingLayoutOverrides>::ArrangeOverride(void *,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &ArrangeOverride_Original,
         ArrangeOverride_Hook},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::get_IsRunning(bool *))"},
         &TaskListButton_GetIsRunning_Original,
         nullptr,
         true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
         &TaskListButton_UpdateVisualStates_Original,
         TaskListButton_UpdateVisualStates_Hook,
         true},
        // Drag gesture: native left-drag on a running button is replaced only
        // after the drag threshold so normal clicks/hover stay untouched.
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerPressed(void *))"},
         &PointerPressed_Original,
         PointerPressed_Hook},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
         &PointerMoved_Original,
         PointerMoved_Hook},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerReleased(void *))"},
         &PointerReleased_Original,
         PointerReleased_Hook},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerCaptureLost(void *))"},
         &PointerCaptureLost_Original,
         PointerCaptureLost_Hook},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerCanceled(void *))"},
         &PointerCanceled_Original,
         PointerCanceled_Hook},
        // View-model bridge (addresses only, nothing is hooked). Optional:
        // without them buttons stay in the running zone at native order.
        {{LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskListWindowViewModel>::`vftable')"},
         &TaskListWindowViewModel_ITaskListWindowViewModel_vftable,
         nullptr,
         true},
        {{LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::`vftable')"},
         &TaskListWindowViewModel_ITaskbarAppItemViewModel_vftable,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskListWindowViewModel>::get_TaskItem(void * *))"},
         &ITaskListWindowViewModel_get_TaskItem,
         nullptr,
         true},
        {{LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::`vftable')"},
         &TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::get_TaskGroup(void * *))"},
         &TaskListGroupViewModel_get_TaskGroup,
         nullptr,
         true},
        {{LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskListGroupViewModel>::`vftable')"},
         &TaskListGroupViewModel_ITaskListGroupViewModel_vftable,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::get_IsPinned(bool *))"},
         &TaskListWindowViewModel_AppItem_get_IsPinned,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskListWindowViewModel>::get_IsPinned(bool *))"},
         &TaskListWindowViewModel_Window_get_IsPinned,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::get_IsPinned(bool *))"},
         &TaskListGroupViewModel_AppItem_get_IsPinned,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskListGroupViewModel>::get_IsPinned(bool *))"},
         &TaskListGroupViewModel_Group_get_IsPinned,
         nullptr,
         true},
    };
    bool result =
        WindhawkUtils::HookSymbols(module, taskbarViewHooks,
                                   ARRAYSIZE(taskbarViewHooks));
    Wh_Log(L"Desktop Berths: ArrangeOverride %s, IsRunning %s, "
           L"UpdateVisualStates %s, pointer hooks %s, view-model bridge %s, "
           L"IsPinned %s",
           ArrangeOverride_Original ? L"ok" : L"missing",
           TaskListButton_GetIsRunning_Original ? L"ok" : L"missing",
           TaskListButton_UpdateVisualStates_Original ? L"ok" : L"missing",
           (PointerPressed_Original && PointerMoved_Original &&
            PointerReleased_Original && PointerCaptureLost_Original &&
            PointerCanceled_Original)
               ? L"ok"
               : L"missing",
           IsViewModelBridgeAvailable() ? L"ok" : L"missing",
           IsPinnedStateAvailable() ? L"ok" : L"missing");
    return result && ArrangeOverride_Original;
}

HMODULE CurrentTaskbarViewModule() {
    if (HMODULE module = GetModuleHandleW(L"Taskbar.View.dll")) return module;
    return GetModuleHandleW(L"ExplorerExtensions.dll");
}

void TryHookLoadedTaskbarView(HMODULE loadedModule) {
    HMODULE taskbarView = CurrentTaskbarViewModule();
    if (taskbarView && taskbarView == loadedModule &&
        !g_viewHooksInstalled.exchange(true)) {
        if (!HookTaskbarViewSymbols(taskbarView)) {
            Wh_Log(L"Desktop Berths: failed to hook taskbar view symbols");
        }
        Wh_ApplyHookOperations();
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    if (module) TryHookLoadedTaskbarView(module);
    return module;
}

// ---------------------------------------------------------------------------
// Mod lifecycle
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Desktop Berths: init");
    LoadSettings();
    if (!HookTaskbarHostSymbols()) {
        Wh_Log(L"Desktop Berths: failed to hook taskbar.dll");
        return FALSE;
    }
    if (HMODULE module = CurrentTaskbarViewModule()) {
        g_viewHooksInstalled = true;
        if (!HookTaskbarViewSymbols(module)) return FALSE;
    } else {
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        auto loadLibrary =
            kernelBase ? reinterpret_cast<LoadLibraryExW_t>(
                             GetProcAddress(kernelBase, "LoadLibraryExW"))
                       : nullptr;
        if (!loadLibrary ||
            !WindhawkUtils::SetFunctionHook(loadLibrary, LoadLibraryExW_Hook,
                                            &LoadLibraryExW_Original)) {
            return FALSE;
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    HWND window = EnsureTaskbarWindow();
    if (window && !g_taskbarSubclassed &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(window,
                                                      TaskbarSubclassProc, 0)) {
        g_taskbarSubclassed = true;
    }
    Wh_Log(L"Desktop Berths: afterInit win=%p sub=%d viewHooks=%d",
           window, g_taskbarSubclassed.load() ? 1 : 0,
           g_viewHooksInstalled.load() ? 1 : 0);
    if (!g_viewHooksInstalled) {
        if (HMODULE module = CurrentTaskbarViewModule()) {
            TryHookLoadedTaskbarView(module);
        }
    }
    // Always kick a UI-thread refresh instead of touching XAML from this thread.
    RequestRefresh();
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    HWND window = g_taskbarWindow;
    if (window && g_taskbarSubclassed) {
        // Retry so a transiently busy taskbar UI thread still gets the full
        // restore (ResetRuntimeState removes overlays and restores suppressed
        // indicators/animations) before the module is unloaded.
        constexpr int kRestoreAttempts = 5;
        constexpr UINT kRestoreTimeoutMs = 2000;
        bool restored = false;
        for (int attempt = 1; attempt <= kRestoreAttempts; ++attempt) {
            if (!IsWindow(window)) break;
            DWORD_PTR result = 0;
            SetLastError(0);
            if (SendMessageTimeoutW(window, RestoreMessage(), 0, 0,
                                    SMTO_ABORTIFHUNG | SMTO_BLOCK,
                                    kRestoreTimeoutMs, &result)) {
                restored = true;
                break;
            }
            Wh_Log(L"Desktop Berths: restore message attempt %d/%d failed "
                   L"(err=%lu)", attempt, kRestoreAttempts, GetLastError());
        }
        if (!restored) {
            Wh_Log(L"Desktop Berths: restore message failed after retries; "
                   L"taskbar UI state may linger");
        }
    }
    if (window && g_taskbarSubclassed.exchange(false) &&
        IsWindow(window)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window,
                                                         TaskbarSubclassProc);
    }
}

void Wh_ModUninit() {
    // Only clear weak/plain containers here (safe on the Engine thread).
    // Strong WinRT/XAML references are released on the UI thread by
    // ResetRuntimeState() during Wh_ModBeforeUninit.
    g_suppressed.clear();
    g_lastRunningState.clear();
    g_buttonInfoCache.clear();
    g_groupOrder.clear();
    g_repeaterCache = nullptr;
    g_widgetsCache = nullptr;
    g_widgetsFrame = nullptr;
    Wh_Log(L"Desktop Berths: uninit");
}

void Wh_ModSettingsChanged() {
    // Runs on the Windhawk Engine thread. Only touch atomics here; cache
    // invalidation and layout refresh must stay on the taskbar UI thread.
    // RequestRefresh posts RefreshMessage, whose handler calls InvalidateCache.
    LoadSettings();
    g_widgetsInvalidated = true;
    RequestRefresh();
}
