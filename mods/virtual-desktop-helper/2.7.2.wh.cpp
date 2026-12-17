// ==WindhawkMod==
// @id              virtual-desktop-helper
// @name            Virtual Desktop Helper
// @description     Manage virtual desktops and move or pin windows with customizable hotkeys
// @version         2.7.2
// @author          u2x1
// @github          https://github.com/u2x1
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @include         windhawk-mod-uiaccess.exe
// @compilerOptions -lole32 -loleaut32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Virtual Desktop Helper

Switch desktops, move windows, and pin windows across desktops with hotkeys. Based on VD.ahk by FuPeiJiang.

## Default Hotkeys

| Desktop | Switch or manage | Take a window along |
|---|---|---|
| 1-9 | `Alt + 1-9` | `Alt + Shift + 1-9` |
| Previous | `Alt + Z` | `Alt + Shift + Z` |
| Next | `Alt + X` | `Alt + Shift + X` |
| Last-used | `Alt + Q` | `Alt + Shift + Q` |
| Create | `Alt + C` | `Alt + Shift + C` |
| Remove | `Alt + Delete` when empty | `Alt + Shift + Delete` when one window remains |

`Alt + P` toggles whether the active window appears on every desktop.

Create inserts to the right. Remove goes left, or right from desktop 1. Pinned windows don't count.
Without desktop reordering, Create works only from the last desktop.

**Supported modifiers:** `Alt`, `Ctrl`, `Shift`, and `Win`.

## Settings

Select **Auto-detect** for **Windows Version** (recommended), or choose the build shown by `winver`. **Numbered Desktop Shortcuts** sets how many number keys the mod binds; Previous/Next still cycle through all desktops.

Each hotkey group has an **Enable** toggle and its own modifier. Modifier combinations use `+`, as in `ctrl+shift`.

**Previous/Next/Last-used Desktop** uses its own modifier and keys; **Pin Window** uses the same modifier. **Create/Remove Desktop** uses the Switch Desktop modifier, and the Move Window modifier takes the active window along. If Create/Remove do not respond, set **Windows Version** to **Auto-detect**.

Leave an individual key blank to disable only that shortcut. Existing settings keep their values; the separate Move to Previous/Next keys were replaced by the Move Window modifier with the Previous/Next keys.

## Credits

Changes by [Meteoni](https://github.com/meteoni) in 2.5.0 and 2.7.2, and [Anqarium](https://github.com/Anqarium) in 2.6.0.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- WindowsVersion: auto
  $name: Windows Version
  $description: Select Auto-detect (recommended) or the build shown by winver.
  $options:
    - auto: Auto-detect (recommended)
    - win10_old: Windows 10 (Build < 20348)
    - win10_20348: Windows 10 (Build 20348 - 21999)
    - win11_22000: Windows 11 (Build 22000 - 22482)
    - win11_22621: Windows 11 (Build 22483 - 22621 before .2215)
    - win11_22621_2215: Windows 11 (Build 22621 from .2215 / 22622-22631 before .3085)
    - win11_22631_3085: Windows 11 (Build 22621/22631 from .3085 / current 23H2)
    - win11_26100: Windows 11 (Build 26100+ / 24H2/25H2)

- EnableSwitchDesktop: true
  $name: '[Switch Desktop] Enable'
  $description: Enable number-key shortcuts to switch desktops.

- SwitchDesktopModifier: alt
  $name: '[Switch Desktop] Modifier'
  $description: 'Modifier keys for switching to a desktop by number, and for Create/Remove Desktop. Combine with +: alt, ctrl, shift, win.'

- EnableMoveWindow: true
  $name: '[Move Window] Enable'
  $description: Enable shortcuts to move the active window by number or with Previous/Next/Last-used.

- MoveWindowModifier: alt+shift
  $name: '[Move Window] Modifier'
  $description: 'Modifier keys for moving the active window. Combine with +: alt+shift, ctrl+alt, win+shift.'

- MaxDesktops: 9
  $name: Numbered Desktop Shortcuts
  $description: Set how many number keys the mod binds for switching and moving windows (1-9). Previous/Next always cycle through all desktops.

- FollowMovedWindow: false
  $name: Follow Moved Window
  $description: Follow windows moved with numbered or navigation shortcuts.

- AnimateDesktopSwitch: true
  $name: Animate Desktop Switch
  $description: Slide between desktops on Windows 11 24H2/25H2 when Windows animation effects are on.

- EnablePrevNextDesktop: true
  $name: '[Previous/Next/Last-used Desktop] Enable'
  $description: Enable Previous, Next, and Last-used desktop switching shortcuts.

- UtilityModifier: alt
  $name: '[Previous/Next/Last-used Desktop] Modifier'
  $description: 'Modifier keys for Previous/Next/Last-used desktop switching and Pin Window. Combine with +: alt, ctrl+shift, win.'

- PrevDesktopKey: "Z"
  $name: '[Previous/Next/Last-used Desktop] Previous Desktop Key'
  $description: Switch to the previous desktop or move the active window there. Leave blank to disable.

- NextDesktopKey: "X"
  $name: '[Previous/Next/Last-used Desktop] Next Desktop Key'
  $description: Switch to the next desktop or move the active window there. Leave blank to disable.

- LastDesktopKey: "Q"
  $name: '[Previous/Next/Last-used Desktop] Last-used Desktop Key'
  $description: Return to the last-used desktop or move the active window there. Leave blank to disable.

- CreateDesktopKey: "C"
  $name: '[Create/Remove Desktop] Create Desktop Key'
  $description: Create a desktop to the right using the Switch Desktop modifier, or the Move Window modifier to take the active window along. Leave blank to disable.

- RemoveDesktopKey: "Delete"
  $name: '[Create/Remove Desktop] Remove Desktop Key'
  $description: Remove an empty desktop, or take its only window along with the Move Window modifier. Leave blank to disable.

- EnablePinWindow: true
  $name: '[Pin Window] Enable'
  $description: Enable hotkey to pin/unpin windows to all desktops.

- PinKey: "P"
  $name: '[Pin Window] Key'
  $description: 'Key to pin/unpin the active window, using the Previous/Next/Last-used Desktop modifier. Leave blank to disable this hotkey.'

- UnpinKey: ""
  $name: '[Pin Window] Unpin Key'
  $description: 'Key to unpin the active window, using the Previous/Next/Last-used Desktop modifier. Leave blank to keep Pin Key as a toggle.'

*/
// ==/WindhawkModSettings==

#include <initguid.h>
#include <objbase.h>
#include <objectarray.h>
#include <oleacc.h>
#include <shobjidl.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <winrt/base.h>
#include <atomic>
#include <cwctype>
#include <string>

#define SAFE_RELEASE(p) \
  do {                  \
    if (p) {            \
      (p)->Release();   \
      (p) = nullptr;    \
    }                   \
  } while (0)

//=============================================================================
// COM CLSIDs and IIDs for Virtual Desktop API (undocumented)
// These identifiers are reverse-engineered from Windows shell components.
// Reference: https://github.com/Ciantic/VirtualDesktopAccessor
//=============================================================================

// CLSID_ImmersiveShell: {C2F03A33-21F5-47FA-B4BB-156362A2F239}
// The main shell service provider for accessing virtual desktop interfaces
static const CLSID CLSID_ImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};

// CLSID_VirtualDesktopManagerInternal: {C5E0CDCA-7B6E-41B2-9FC4-D93975CC467B}
// Internal manager for virtual desktop operations (switch, move, etc.)
static const CLSID CLSID_VirtualDesktopManagerInternal = {
    0xC5E0CDCA, 0x7B6E, 0x41B2, {0x9F, 0xC4, 0xD9, 0x39, 0x75, 0xCC, 0x46, 0x7B}};

// CLSID_VirtualDesktopPinnedApps: {B5A399E7-1C87-46B8-88E9-FC5747B171BD}
// Service for pinning windows/apps to all virtual desktops
static const CLSID CLSID_VirtualDesktopPinnedApps = {
    0xB5A399E7, 0x1C87, 0x46B8, {0x88, 0xE9, 0xFC, 0x57, 0x47, 0xB1, 0x71, 0xBD}};

// IID_IApplicationViewCollection: {1841C6D7-4F9D-42C0-AF41-8747538F10E5}
// Interface for accessing application views (windows) by HWND
static const IID IID_IApplicationViewCollection = {
    0x1841C6D7, 0x4F9D, 0x42C0, {0xAF, 0x41, 0x87, 0x47, 0x53, 0x8F, 0x10, 0xE5}};

// IID_IVirtualDesktopPinnedApps: {4CE81583-1E4C-4632-A621-07A53543148F}
// Interface for pin/unpin operations
static const IID IID_IVirtualDesktopPinnedApps = {
    0x4CE81583, 0x1E4C, 0x4632, {0xA6, 0x21, 0x07, 0xA5, 0x35, 0x43, 0x14, 0x8F}};

//=============================================================================
// Windows Version-Specific Interface IDs
// Microsoft changes these IIDs between Windows builds, requiring version detection.
// usesHMonitor: Some versions require HMONITOR parameter for multi-monitor support.
// switchWithAnimationIndex: VTable index of SwitchDesktopWithAnimation, or -1 when
// unknown/unverified for that build. A wrong slot calls an unrelated method with
// mismatched arguments and can corrupt memory, so unknown builds use plain
// SwitchDesktop. Slot 22 is valid on build 26100-26999 (24H2/25H2) only; on 23H2
// the same slot is GetLastActiveDesktop.
//=============================================================================
struct VersionIIDs {
  IID managerInternal;  // IID for IVirtualDesktopManagerInternal
  IID virtualDesktop;   // IID for IVirtualDesktop
  bool usesHMonitor;    // Whether API methods require HMONITOR parameter
  int switchWithAnimationIndex;  // VTable index of SwitchDesktopWithAnimation, or -1
  int getDesktopsIndex;
  int switchDesktopIndex;
  int createDesktopIndex;
  int reorderDesktopIndex;  // -1 if the interface cannot reorder desktops
  int removeDesktopIndex;
};

static const VersionIIDs g_versionIIDs[] = {
    // [0] Windows 10 (Build < 20348)
    // IVirtualDesktopManagerInternal: {F31574D6-B682-4CDC-BD56-1827860ABEC6}
    // IVirtualDesktop: {FF72FFDD-BE7E-43FC-9C03-AD81681E88E4}
    {{0xF31574D6, 0xB682, 0x4CDC, {0xBD, 0x56, 0x18, 0x27, 0x86, 0x0A, 0xBE, 0xC6}},
     {0xFF72FFDD, 0xBE7E, 0x43FC, {0x9C, 0x03, 0xAD, 0x81, 0x68, 0x1E, 0x88, 0xE4}},
     false, -1, 7, 9, 10, -1, 11},

    // [1] Windows 10 (Build 20348 - 21999)
    // IVirtualDesktopManagerInternal: {094AFE11-44F2-4BA0-976F-29A97E263EE0}
    // IVirtualDesktop: {62FDF88B-11CA-4AFB-8BD8-2296DFAE49E2}
    {{0x094AFE11, 0x44F2, 0x4BA0, {0x97, 0x6F, 0x29, 0xA9, 0x7E, 0x26, 0x3E, 0xE0}},
     {0x62FDF88B, 0x11CA, 0x4AFB, {0x8B, 0xD8, 0x22, 0x96, 0xDF, 0xAE, 0x49, 0xE2}},
     true, -1, 7, 9, 10, -1, 11},

    // [2] Windows 11 (Build 22000 - 22482)
    // IVirtualDesktopManagerInternal: {B2F925B9-5A0F-4D2E-9F4D-2B1507593C10}
    // IVirtualDesktop: {536D3495-B208-4CC9-AE26-DE8111275BF8}
    {{0xB2F925B9, 0x5A0F, 0x4D2E, {0x9F, 0x4D, 0x2B, 0x15, 0x07, 0x59, 0x3C, 0x10}},
     {0x536D3495, 0xB208, 0x4CC9, {0xAE, 0x26, 0xDE, 0x81, 0x11, 0x27, 0x5B, 0xF8}},
     true, -1, 7, 9, 10, 11, 12},

    // [3] Windows 11 (Build 22483 through 22620, and 22621 before .2215)
    // Same IIDs as [2], with GetAllCurrentDesktops inserted before GetDesktops.
    {{0xB2F925B9, 0x5A0F, 0x4D2E, {0x9F, 0x4D, 0x2B, 0x15, 0x07, 0x59, 0x3C, 0x10}},
     {0x536D3495, 0xB208, 0x4CC9, {0xAE, 0x26, 0xDE, 0x81, 0x11, 0x27, 0x5B, 0xF8}},
     true, -1, 8, 10, 11, 12, 13},

    // [4] Windows 11 (Build 26100+ / 24H2/25H2)
    // IVirtualDesktopManagerInternal: {53F5CA0B-158F-4124-900C-057158060B27}
    // IVirtualDesktop: {3F07F4BE-B107-441A-AF0F-39D82529072C} (same as 22621)
    {{0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}},
     {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}},
     false, 22, 7, 9, 11, 12, 13},

    // [5] Windows 11 (Build 22621/22631 from .3085 / current 23H2)
    // Shares the 24H2 IIDs. The animated switch would be slot 21, but that was
    // never verified on a real 23H2 machine, so plain SwitchDesktop is used.
    {{0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}},
     {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}},
     false, -1, 7, 9, 10, 11, 12},

    // [6] Alternate Windows 11 pre-.3085 interface (Build 22621 from .2215
    // and 22622 through 22631 before .3085).
    {{0xA3175F2D, 0x239C, 0x4BD2, {0x8A, 0xA0, 0xEE, 0xBA, 0x8B, 0x0B, 0x13, 0x8E}},
     {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}},
     false, -1, 7, 9, 10, 11, 12},
};

// Default to Windows 11 24H2 (index 4)
static int g_windowsVersionIndex = 4;
static bool g_desktopManagementHotkeysAvailable = false;

//=============================================================================
// COM Interface Definitions (undocumented, reverse-engineered)
// Note: VTable layouts vary by Windows version; IIDs selected at runtime
//=============================================================================

struct IVirtualDesktop : public IUnknown {
  virtual HRESULT STDMETHODCALLTYPE IsViewVisible(IUnknown*, BOOL*) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetId(GUID*) = 0;
};
struct IApplicationView : public IUnknown {};

MIDL_INTERFACE("1841C6D7-4F9D-42C0-AF41-8747538F10E5")
IApplicationViewCollection : public IUnknown {
  virtual HRESULT STDMETHODCALLTYPE GetViews(IObjectArray**) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetViewsByZOrder(IObjectArray**) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetViewsByAppUserModelId(LPCWSTR, IObjectArray**) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetViewForHwnd(HWND, IApplicationView**) = 0;
};

struct IVirtualDesktopManagerInternal : public IUnknown {};

MIDL_INTERFACE("4CE81583-1E4C-4632-A621-07A53543148F")
IVirtualDesktopPinnedApps : public IUnknown {
  virtual HRESULT STDMETHODCALLTYPE IsAppIdPinned(LPCWSTR, BOOL*) = 0;
  virtual HRESULT STDMETHODCALLTYPE PinAppID(LPCWSTR) = 0;
  virtual HRESULT STDMETHODCALLTYPE UnpinAppID(LPCWSTR) = 0;
  virtual HRESULT STDMETHODCALLTYPE IsViewPinned(IApplicationView*, BOOL*) = 0;
  virtual HRESULT STDMETHODCALLTYPE PinView(IApplicationView*) = 0;
  virtual HRESULT STDMETHODCALLTYPE UnpinView(IApplicationView*) = 0;
};

//=============================================================================
// Global State
//=============================================================================
static IServiceProvider* g_pServiceProvider = nullptr;
static IVirtualDesktopManagerInternal* g_pDesktopManagerInternal = nullptr;
static IApplicationViewCollection* g_pViewCollection = nullptr;
static IVirtualDesktopManager* g_pDesktopManager = nullptr;
static IVirtualDesktopPinnedApps* g_pPinnedApps = nullptr;
static bool g_bInitialized = false;
// Incremented whenever the COM objects are dropped, so callers can tell that
// objects obtained before a reconnect belong to the old Explorer.
static unsigned g_apiGeneration = 0;

static HANDLE g_hThread = nullptr;
static std::atomic<HWND> g_hMsgWnd = nullptr;
static std::atomic_bool g_hotkeyThreadRunning = false;
static std::atomic_bool g_settingsReloadPending = false;

static constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 1;
static constexpr wchar_t kHotkeyWindowClassName[] = L"WindhawkVirtualDesktopHelperHotkeys";

static UINT g_moveModifiers = MOD_ALT | MOD_SHIFT;
static UINT g_switchModifiers = MOD_ALT;
static UINT g_utilityModifiers = MOD_ALT;
static bool g_enableSwitchDesktop = true;
static bool g_enableMoveWindow = true;
static bool g_enablePrevNextDesktop = true;
static bool g_enablePinWindow = true;
static bool g_followMovedWindow = false;
static bool g_animateDesktopSwitch = true;
static int g_numberedDesktopShortcuts = 9;

static GUID g_previousDesktopId = {};
static bool g_hasPreviousDesktop = false;
static GUID g_currentDesktopId = {};
static bool g_hasCurrentDesktop = false;

// Hotkey ID ranges:
// HK_MOVE_BASE (1-9): Move window to desktop 1-9
// HK_SWITCH_BASE (10-18): Switch to desktop 1-9
// HK_LAST (19): Toggle to last-used desktop
// HK_PIN (20): Pin/unpin current window (pin only when an unpin key is set)
// HK_NEXT (21): Switch to next desktop (wrap around)
// HK_PREV (22): Switch to previous desktop by index (wrap around)
// HK_MOVE_PREV (23): Move window to previous desktop (wrap around)
// HK_MOVE_NEXT (24): Move window to next desktop (wrap around)
// HK_UNPIN (25): Unpin current window
// HK_MOVE_LAST (26): Move window to last-used desktop
// HK_CREATE (27): Create and switch to a new desktop
// HK_CREATE_AND_MOVE (28): Create a desktop and take the active window along
// HK_REMOVE (29): Remove the current empty desktop
// HK_REMOVE_AND_MOVE (30): Take the only window along and remove its old desktop
enum HotkeyIds {
  HK_MOVE_BASE = 1,
  HK_SWITCH_BASE = 10,
  HK_LAST = 19,
  HK_PIN = 20,
  HK_NEXT = 21,
  HK_PREV = 22,
  HK_MOVE_PREV = 23,
  HK_MOVE_NEXT = 24,
  HK_UNPIN = 25,
  HK_MOVE_LAST = 26,
  HK_CREATE = 27,
  HK_CREATE_AND_MOVE = 28,
  HK_REMOVE = 29,
  HK_REMOVE_AND_MOVE = 30
};

static UINT g_prevDesktopKey = 'Z';
static UINT g_nextDesktopKey = 'X';
static UINT g_lastDesktopKey = 'Q';
static UINT g_createDesktopKey = 'C';
static UINT g_removeDesktopKey = VK_DELETE;
static UINT g_pinKey = 'P';
static UINT g_unpinKey = 0;
static bool g_splitPinKeys = false;

//=============================================================================
// Helper Functions
//=============================================================================

// Access VTable function by index for undocumented COM interfaces
template <typename T>
T GetVTableFunction(void* pInterface, int index) {
  return reinterpret_cast<T>((*reinterpret_cast<void***>(pInterface))[index]);
}

bool InitializeVirtualDesktopAPI();
DWORD GetWindowsBuild();

bool UsesHMonitorParameter() { return g_versionIIDs[g_windowsVersionIndex].usesHMonitor; }

UINT ParseModifiers(PCWSTR str) {
  std::wstring normalized;
  for (; str && *str; ++str) {
    if (!std::iswspace(*str)) {
      normalized.push_back(std::towlower(*str));
    }
  }

  if (normalized.empty()) return 0;

  UINT modifiers = 0;
  size_t tokenStart = 0;
  while (tokenStart <= normalized.size()) {
    size_t tokenEnd = normalized.find(L'+', tokenStart);
    size_t tokenLength = tokenEnd == std::wstring::npos
                             ? normalized.size() - tokenStart
                             : tokenEnd - tokenStart;
    if (tokenLength == 0) return 0;

    std::wstring token = normalized.substr(tokenStart, tokenLength);
    if (token == L"alt") {
      modifiers |= MOD_ALT;
    } else if (token == L"ctrl") {
      modifiers |= MOD_CONTROL;
    } else if (token == L"shift") {
      modifiers |= MOD_SHIFT;
    } else if (token == L"win") {
      modifiers |= MOD_WIN;
    } else {
      return 0;
    }

    if (tokenEnd == std::wstring::npos) break;
    tokenStart = tokenEnd + 1;
  }

  return modifiers;
}

std::wstring ReadTrimmedStringSetting(PCWSTR name) {
  WindhawkUtils::StringSetting rawValue(Wh_GetStringSetting(name));
  std::wstring value = rawValue.get();

  size_t first = 0;
  while (first < value.size() && std::iswspace(value[first])) ++first;

  size_t last = value.size();
  while (last > first && std::iswspace(value[last - 1])) --last;

  return value.substr(first, last - first);
}

template <typename T>
T LookupTable(PCWSTR str, const std::pair<PCWSTR, T>* table, size_t count, T defaultVal) {
  for (size_t i = 0; i < count; ++i) {
    if (wcscmp(str, table[i].first) == 0) return table[i].second;
  }
  return defaultVal;
}


int ParseWindowsVersion(PCWSTR str) {
  static const std::pair<PCWSTR, int> kVersionMap[] = {
      {L"win10_old", 0},       {L"win10_20348", 1},     {L"win11_22000", 2},
      {L"win11_22621", 3},     {L"win11_22621_2215", 6}, {L"win11_22631_3085", 5},
      {L"win11_26100", 4}};
  return LookupTable(str, kVersionMap, _countof(kVersionMap), 4);
}

DWORD GetWindowsUpdateBuildRevision() {
  DWORD ubr = 0;
  DWORD size = sizeof(ubr);
  // Windhawk 1.7.3's tool-mod host is 32-bit, so HKLM\SOFTWARE is redirected
  // to WOW6432Node by default. Ask for the native 64-bit view first; fall back
  // to the default view on 32-bit Windows, where the flag is not applicable.
  LSTATUS status =
      RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"UBR",
                   RRF_RT_REG_DWORD | RRF_SUBKEY_WOW6464KEY, nullptr, &ubr, &size);
  if (status != ERROR_SUCCESS) {
    size = sizeof(ubr);
    status = RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"UBR",
                          RRF_RT_REG_DWORD, nullptr, &ubr, &size);
  }
  return status == ERROR_SUCCESS ? ubr : 0;
}

// Build 22483 added GetAllCurrentDesktops to the B2F layout. Update .2215
// moved 22621 to the A317 interface, and update .3085 moved 22621/22631 to the
// 24H2 interface and removed the extra slot again.
int GetRecommendedWindowsVersionIndex(DWORD build, DWORD revision) {
  if (build < 20348) return 0;
  if (build < 22000) return 1;
  if (build < 22483) return 2;
  if (build < 22621) return 3;
  if (build < 26100) {
    if (revision >= 3085) return 5;
    if (build == 22621 && revision < 2215) return 3;
    return 6;
  }
  return 4;
}

bool LayoutSupportsDesktopManagement() {
  const auto& layout = g_versionIIDs[g_windowsVersionIndex];
  return layout.createDesktopIndex >= 0 && layout.removeDesktopIndex >= 0;
}

void UpdateDesktopManagementHotkeysAvailability(DWORD build, DWORD revision) {
  const auto& layout = g_versionIIDs[g_windowsVersionIndex];
  const int recommendedVersionIndex = GetRecommendedWindowsVersionIndex(build, revision);
  const bool alternateInterface =
      (g_windowsVersionIndex == 3 || g_windowsVersionIndex == 6) &&
      (recommendedVersionIndex == 3 || recommendedVersionIndex == 6);
  g_desktopManagementHotkeysAvailable =
      build >= 10240 && build < 27000 && LayoutSupportsDesktopManagement() &&
      (g_windowsVersionIndex == recommendedVersionIndex || alternateInterface);
  Wh_Log(L"Desktop management hotkeys %s (versionIndex=%d, recommended=%d, build=%lu, createSlot=%d, removeSlot=%d)",
         g_desktopManagementHotkeysAvailable ? L"available" : L"unavailable", g_windowsVersionIndex,
         recommendedVersionIndex, build, layout.createDesktopIndex, layout.removeDesktopIndex);
}
UINT ReadModifierSetting(PCWSTR name, UINT defaultVal) {
  std::wstring value = ReadTrimmedStringSetting(name);
  UINT result = ParseModifiers(value.c_str());
  UINT effective = result ? result : defaultVal;
  Wh_Log(L"ReadModifierSetting: name=%s, value=\"%s\", parsed=0x%X, default=0x%X, using=0x%X", name,
         value.c_str(), result, defaultVal, effective);
  return effective;
}
// Parse a configured hotkey key. Named keys are case-insensitive; all
// other supported values must be exactly one character.
UINT ParseHotkeyKey(PCWSTR str) {
  if (!str || !str[0]) return 0;

  static const std::pair<PCWSTR, UINT> kNamedKeys[] = {
      {L"Tab", VK_TAB},
      {L"Space", VK_SPACE},
      {L"Enter", VK_RETURN},
      {L"Left", VK_LEFT},
      {L"Right", VK_RIGHT},
      {L"Up", VK_UP},
      {L"Down", VK_DOWN},
      {L"Delete", VK_DELETE},
      {L"Backspace", VK_BACK},
  };
  for (const auto& [name, key] : kNamedKeys) {
    if (_wcsicmp(str, name) == 0) return key;
  }

  // Reject unknown multi-character values instead of silently using str[0].
  if (str[1] != L'\0') return 0;

  wchar_t c = str[0];

  // Letters A-Z (and a-z)
  if (c >= L'A' && c <= L'Z') return c;
  if (c >= L'a' && c <= L'z') return c - L'a' + L'A';

  // Numbers 0-9
  if (c >= L'0' && c <= L'9') return c;

  // Number-row symbols are aliases for their underlying physical keys. Shift
  // itself is controlled by the configured modifier setting.
  if (c == L'!') return '1';
  if (c == L'@') return '2';
  if (c == L'#') return '3';
  if (c == L'$') return '4';
  if (c == L'%') return '5';
  if (c == L'^') return '6';
  if (c == L'&') return '7';
  if (c == L'*') return '8';
  if (c == L'(') return '9';
  if (c == L')') return '0';

  // Other common special characters
  if (c == L'`' || c == L'~') return VK_OEM_3;      // Grave/tilde key
  if (c == L'-' || c == L'_') return VK_OEM_MINUS;  // Minus/underscore
  if (c == L'=' || c == L'+') return VK_OEM_PLUS;   // Equals/plus
  if (c == L'[' || c == L'{') return VK_OEM_4;      // Left bracket
  if (c == L']' || c == L'}') return VK_OEM_6;      // Right bracket
  if (c == L'\\' || c == L'|') return VK_OEM_5;     // Backslash/pipe
  if (c == L';' || c == L':') return VK_OEM_1;      // Semicolon/colon
  if (c == L'\'' || c == L'"') return VK_OEM_7;     // Quote
  if (c == L',' || c == L'<') return VK_OEM_COMMA;  // Comma
  if (c == L'.' || c == L'>') return VK_OEM_PERIOD; // Period
  if (c == L'/' || c == L'?') return VK_OEM_2;      // Slash
  if (c == L' ') return VK_SPACE;

  return 0;
}

UINT ReadHotkeySetting(PCWSTR name) {
  std::wstring value = ReadTrimmedStringSetting(name);

  if (value.empty()) {
    Wh_Log(L"ReadHotkeySetting: %s is blank; hotkey disabled", name);
    return 0;
  }

  UINT key = ParseHotkeyKey(value.c_str());
  if (!key) {
    Wh_Log(L"ReadHotkeySetting: %s has invalid value \"%s\"; hotkey disabled", name, value.c_str());
  }
  return key;
}

bool ReadAnimateDesktopSwitchSetting(PCWSTR name) {
  // Keep animation on by default if the setting is missing.
  WindhawkUtils::StringSetting animateSetting(Wh_GetStringSetting(name));
  return !animateSetting.get()[0] || wcscmp(animateSetting, L"0") != 0;
}

void LoadSettings() {
  // Windows version
  std::wstring versionSetting = ReadTrimmedStringSetting(L"WindowsVersion");
  DWORD build = GetWindowsBuild();
  DWORD revision = GetWindowsUpdateBuildRevision();
  int recommendedVersionIndex = GetRecommendedWindowsVersionIndex(build, revision);
  if (versionSetting.empty() || versionSetting == L"auto") {
    g_windowsVersionIndex = recommendedVersionIndex;
  } else {
    g_windowsVersionIndex = ParseWindowsVersion(versionSetting.c_str());
  }
  UpdateDesktopManagementHotkeysAvailability(build, revision);
  Wh_Log(L"LoadSettings: windowsBuild=%lu, selectedVersionIndex=%d, recommendedVersionIndex=%d, versionSetting=\"%s\"",
         build, g_windowsVersionIndex, recommendedVersionIndex, versionSetting.c_str());
  const bool alternateInterface =
      (g_windowsVersionIndex == 3 || g_windowsVersionIndex == 6) &&
      (recommendedVersionIndex == 3 || recommendedVersionIndex == 6);
  if (build && recommendedVersionIndex != g_windowsVersionIndex && !alternateInterface) {
    Wh_Log(L"Windows version setting index %d does not match build %lu; recommended index is %d",
           g_windowsVersionIndex, build, recommendedVersionIndex);
  }
  if (build >= 27000) {
    Wh_Log(L"Build %lu is newer than the verified 26100-26999 range; the selected interface set may be outdated",
           build);
  }

  // Enable toggles and modifier keys
  g_enableSwitchDesktop = Wh_GetIntSetting(L"EnableSwitchDesktop") != 0;
  g_enableMoveWindow = Wh_GetIntSetting(L"EnableMoveWindow") != 0;
  g_enablePrevNextDesktop = Wh_GetIntSetting(L"EnablePrevNextDesktop") != 0;
  g_enablePinWindow = Wh_GetIntSetting(L"EnablePinWindow") != 0;

  g_moveModifiers = ReadModifierSetting(L"MoveWindowModifier", MOD_ALT | MOD_SHIFT);
  g_switchModifiers = ReadModifierSetting(L"SwitchDesktopModifier", MOD_ALT);
  g_utilityModifiers = ReadModifierSetting(L"UtilityModifier", MOD_ALT);

  g_followMovedWindow = Wh_GetIntSetting(L"FollowMovedWindow") != 0;
  g_animateDesktopSwitch = ReadAnimateDesktopSwitchSetting(L"AnimateDesktopSwitch");
  g_numberedDesktopShortcuts = Wh_GetIntSetting(L"MaxDesktops");
  if (g_numberedDesktopShortcuts < 1 || g_numberedDesktopShortcuts > 9) g_numberedDesktopShortcuts = 9;

  // A blank key disables its bindings without disabling the whole group.
  g_prevDesktopKey = ReadHotkeySetting(L"PrevDesktopKey");
  g_nextDesktopKey = ReadHotkeySetting(L"NextDesktopKey");
  g_lastDesktopKey = ReadHotkeySetting(L"LastDesktopKey");
  g_createDesktopKey = ReadHotkeySetting(L"CreateDesktopKey");
  g_removeDesktopKey = ReadHotkeySetting(L"RemoveDesktopKey");
  g_pinKey = ReadHotkeySetting(L"PinKey");
  g_unpinKey = ReadHotkeySetting(L"UnpinKey");

  Wh_Log(L"LoadSettings: animateDesktopSwitch=%d", g_animateDesktopSwitch);
}

//=============================================================================
// Virtual Desktop API Initialization
//=============================================================================

bool InitializeVirtualDesktopAPIOnce() {
  HRESULT hr = CoCreateInstance(CLSID_ImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER, IID_IServiceProvider,
                                (void**)&g_pServiceProvider);
  if (FAILED(hr) || !g_pServiceProvider) {
    Wh_Log(L"Failed to create ImmersiveShell: 0x%08X", hr);
    return false;
  }

  hr = g_pServiceProvider->QueryService(CLSID_VirtualDesktopManagerInternal,
                                        g_versionIIDs[g_windowsVersionIndex].managerInternal,
                                        (void**)&g_pDesktopManagerInternal);
  if ((FAILED(hr) || !g_pDesktopManagerInternal) && (g_windowsVersionIndex == 3 || g_windowsVersionIndex == 6)) {
    int alternateVersionIndex = g_windowsVersionIndex == 3 ? 6 : 3;
    hr = g_pServiceProvider->QueryService(CLSID_VirtualDesktopManagerInternal,
                                         g_versionIIDs[alternateVersionIndex].managerInternal,
                                         (void**)&g_pDesktopManagerInternal);
    if (SUCCEEDED(hr) && g_pDesktopManagerInternal) {
      g_windowsVersionIndex = alternateVersionIndex;
      UpdateDesktopManagementHotkeysAvailability(GetWindowsBuild(), GetWindowsUpdateBuildRevision());
    }
  }
  if (FAILED(hr) || !g_pDesktopManagerInternal) {
    Wh_Log(L"Failed to get VirtualDesktopManagerInternal: 0x%08X", hr);
    SAFE_RELEASE(g_pServiceProvider);
    return false;
  }

  hr = g_pServiceProvider->QueryService(IID_IApplicationViewCollection, IID_IApplicationViewCollection,
                                        (void**)&g_pViewCollection);
  if (FAILED(hr) || !g_pViewCollection) {
    Wh_Log(L"Failed to get ApplicationViewCollection: 0x%08X", hr);
    SAFE_RELEASE(g_pDesktopManagerInternal);
    SAFE_RELEASE(g_pServiceProvider);
    return false;
  }

  hr = CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_INPROC_SERVER, IID_IVirtualDesktopManager,
                        (void**)&g_pDesktopManager);
  if (FAILED(hr) || !g_pDesktopManager) {
    Wh_Log(L"Failed to create VirtualDesktopManager: 0x%08X", hr);
    SAFE_RELEASE(g_pViewCollection);
    SAFE_RELEASE(g_pDesktopManagerInternal);
    SAFE_RELEASE(g_pServiceProvider);
    return false;
  }

  // PinnedApps is optional - don't fail if unavailable
  hr = g_pServiceProvider->QueryService(CLSID_VirtualDesktopPinnedApps, IID_IVirtualDesktopPinnedApps,
                                        (void**)&g_pPinnedApps);
  if (FAILED(hr)) {
    Wh_Log(L"PinnedApps service not available (pin feature disabled): 0x%08X", hr);
    g_pPinnedApps = nullptr;
  }

  return true;
}

void CleanupVirtualDesktopAPI();
bool ReinitializeVirtualDesktopAPI();

bool InitializeVirtualDesktopAPI() {
  if (g_bInitialized) return true;

  if (InitializeVirtualDesktopAPIOnce()) {
    g_bInitialized = true;
    return true;
  }
  return false;
}

bool ReinitializeVirtualDesktopAPI() {
  CleanupVirtualDesktopAPI();
  return InitializeVirtualDesktopAPI();
}

void CleanupVirtualDesktopAPI() {
  ++g_apiGeneration;

  // Check if Explorer is still running - if not, skip Release calls to avoid hangs
  HWND hShell = GetShellWindow();
  if (!hShell || !IsWindow(hShell)) {
    Wh_Log(L"Explorer not available, skipping COM cleanup to avoid hang");
    g_pPinnedApps = nullptr;
    g_pDesktopManager = nullptr;
    g_pViewCollection = nullptr;
    g_pDesktopManagerInternal = nullptr;
    g_pServiceProvider = nullptr;
    g_bInitialized = false;
    return;
  }

  SAFE_RELEASE(g_pPinnedApps);
  SAFE_RELEASE(g_pDesktopManager);
  SAFE_RELEASE(g_pViewCollection);
  SAFE_RELEASE(g_pDesktopManagerInternal);
  SAFE_RELEASE(g_pServiceProvider);
  g_bInitialized = false;
}

// The COM proxies point at the old explorer.exe after it restarts.
bool IsServerGone(HRESULT hr) {
  return hr == RPC_E_DISCONNECTED || hr == HRESULT_FROM_WIN32(RPC_S_SERVER_UNAVAILABLE) ||
         hr == HRESULT_FROM_WIN32(RPC_S_CALL_FAILED);
}

// Direct proxy calls (view collection, pinned apps) do not go through
// CallManagerInternal, so they reconnect on their own: retry once after the
// server was gone. Callers must re-check g_pPinnedApps afterwards, since a
// reconnect replaces it.
HRESULT GetViewForHwnd(HWND hwnd, IApplicationView** view) {
  if (!g_pViewCollection) return E_POINTER;
  HRESULT hr = g_pViewCollection->GetViewForHwnd(hwnd, view);
  if (IsServerGone(hr) && ReinitializeVirtualDesktopAPI() && g_pViewCollection) {
    hr = g_pViewCollection->GetViewForHwnd(hwnd, view);
  }
  return hr;
}

// Unified VTable call for methods with optional HMONITOR parameter (varies by Windows version)
template <typename TResult>
HRESULT CallManagerInternal(int vtableIndex, TResult* outResult) {
  if (UsesHMonitorParameter()) {
    auto pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, HMONITOR, TResult*)>(g_pDesktopManagerInternal,
                                                                                         vtableIndex);
    HRESULT hr = pfn(g_pDesktopManagerInternal, nullptr, outResult);
    if (FAILED(hr) && ReinitializeVirtualDesktopAPI()) {
      // in case explorer.exe restarted
      pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, HMONITOR, TResult*)>(g_pDesktopManagerInternal,
                                                                                      vtableIndex);
      hr = pfn(g_pDesktopManagerInternal, nullptr, outResult);
    }
    return hr;
  } else {
    auto pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, TResult*)>(g_pDesktopManagerInternal, vtableIndex);
    HRESULT hr = pfn(g_pDesktopManagerInternal, outResult);
    if (FAILED(hr) && ReinitializeVirtualDesktopAPI()) {
      pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, TResult*)>(g_pDesktopManagerInternal, vtableIndex);
      hr = pfn(g_pDesktopManagerInternal, outResult);
    }
    return hr;
  }
}

template <typename TArg>
HRESULT CallManagerInternalWithArg(int vtableIndex, TArg arg) {
  if (UsesHMonitorParameter()) {
    auto pfn =
        GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, HMONITOR, TArg)>(g_pDesktopManagerInternal, vtableIndex);
    HRESULT hr = pfn(g_pDesktopManagerInternal, nullptr, arg);
    if (FAILED(hr) && ReinitializeVirtualDesktopAPI()) {
      pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, HMONITOR, TArg)>(g_pDesktopManagerInternal, vtableIndex);
      hr = pfn(g_pDesktopManagerInternal, nullptr, arg);
    }
    return hr;
  } else {
    auto pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, TArg)>(g_pDesktopManagerInternal, vtableIndex);
    HRESULT hr = pfn(g_pDesktopManagerInternal, arg);
    if (FAILED(hr) && ReinitializeVirtualDesktopAPI()) {
      pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, TArg)>(g_pDesktopManagerInternal, vtableIndex);
      hr = pfn(g_pDesktopManagerInternal, arg);
    }
    return hr;
  }
}

//=============================================================================
// Virtual Desktop Operations
// IVirtualDesktopManagerInternal VTable indices (may vary slightly by version):
//   4 = MoveViewToDesktop, 6 = GetCurrentDesktop
//=============================================================================

static const int VTABLE_MOVE_VIEW_TO_DESKTOP = 4;
static const int VTABLE_GET_CURRENT_DESKTOP = 6;
static const int VTABLE_SWITCH_DESKTOP_WITH_ANIMATION_24H2 = 22;
static const int VTABLE_WAIT_FOR_ANIMATION_TO_COMPLETE_24H2 = 24;

// The real Windows build number. RtlGetVersion is not affected by the
// compatibility manifest.
DWORD GetWindowsBuild() {
  using RtlGetVersion_t = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
  HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
  auto pRtlGetVersion =
      ntdll ? reinterpret_cast<RtlGetVersion_t>(GetProcAddress(ntdll, "RtlGetVersion")) : nullptr;
  RTL_OSVERSIONINFOW info = {sizeof(info)};
  return pRtlGetVersion && pRtlGetVersion(&info) == 0 ? info.dwBuildNumber : 0;
}

// Windows "Animation effects" (Settings > Accessibility > Visual effects).
// This toggle is exposed as SPI_GETCLIENTAREAANIMATION; SPI_GETANIMATION is the
// separate legacy minimize/restore animation setting.
bool IsSystemAnimationEnabled() {
  BOOL enabled = TRUE;
  if (!SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0)) return true;
  return enabled != FALSE;
}

// The animated slot forces a slide even when Windows animations are disabled,
// so the system setting is checked here as well.
int GetSwitchDesktopVTableIndex() {
  const int switchIndex = g_versionIIDs[g_windowsVersionIndex].switchDesktopIndex;
  if (!g_animateDesktopSwitch) return switchIndex;

  int index = g_versionIIDs[g_windowsVersionIndex].switchWithAnimationIndex;
  if (index < 0) return switchIndex;

  // Slot 22 is only valid on 26100-26999. On other builds it is a different
  // method, and calling it with these arguments can corrupt memory.
  if (index == VTABLE_SWITCH_DESKTOP_WITH_ANIMATION_24H2) {
    DWORD build = GetWindowsBuild();
    if (build < 26100 || build >= 27000) {
      Wh_Log(L"Animated switch slot is for build 26100-26999 but this is %lu; using plain switch", build);
      return switchIndex;
    }
  }

  if (!IsSystemAnimationEnabled()) return switchIndex;

  return index;
}

// SwitchDesktopWithAnimation returns before the slide finishes. Waiting here
// keeps focus changes and desktop tracking out of the transition, which would
// otherwise cut the animation short or record the old desktop as current.
void WaitForSwitchAnimationToComplete() {
  if (!g_pDesktopManagerInternal) return;

  auto pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*)>(
      g_pDesktopManagerInternal, VTABLE_WAIT_FOR_ANIMATION_TO_COMPLETE_24H2);
  HRESULT hr = pfn(g_pDesktopManagerInternal);
  if (FAILED(hr)) {
    Wh_Log(L"WaitForAnimationToComplete failed: 0x%08X", hr);
  }
}

IObjectArray* GetDesktops() {
  if (!g_pDesktopManagerInternal) return nullptr;
  IObjectArray* desktops = nullptr;
  HRESULT hr = CallManagerInternal(g_versionIIDs[g_windowsVersionIndex].getDesktopsIndex, &desktops);
  if (FAILED(hr)) Wh_Log(L"GetDesktops failed: 0x%08X", hr);
  return desktops;
}

IVirtualDesktop* GetDesktopByIndex(int index) {
  IObjectArray* desktops = GetDesktops();
  if (!desktops) return nullptr;

  UINT count = 0;
  desktops->GetCount(&count);

  IVirtualDesktop* desktop = nullptr;
  if (index >= 0 && (UINT)index < count) {
    desktops->GetAt(index, g_versionIIDs[g_windowsVersionIndex].virtualDesktop, (void**)&desktop);
  }
  desktops->Release();
  return desktop;
}

bool GetCurrentDesktopId(GUID* outGuid) {
  if (!g_pDesktopManagerInternal) return false;

  IVirtualDesktop* desktop = nullptr;
  HRESULT hr = CallManagerInternal(VTABLE_GET_CURRENT_DESKTOP, &desktop);
  if (FAILED(hr) || !desktop) {
    Wh_Log(L"GetCurrentDesktop failed: 0x%08X", hr);
    return false;
  }

  hr = desktop->GetId(outGuid);
  desktop->Release();
  return SUCCEEDED(hr);
}

int FindDesktopIndexInArray(IObjectArray* desktops, UINT count, const GUID& desktopId) {
  for (UINT i = 0; i < count; ++i) {
    IVirtualDesktop* desktop = nullptr;
    if (SUCCEEDED(desktops->GetAt(i, g_versionIIDs[g_windowsVersionIndex].virtualDesktop, (void**)&desktop)) &&
        desktop) {
      GUID guid;
      bool match = SUCCEEDED(desktop->GetId(&guid)) && IsEqualGUID(guid, desktopId);
      desktop->Release();
      if (match) return static_cast<int>(i);
    }
  }
  return -1;
}

int GetDesktopIndexById(const GUID& desktopId) {
  IObjectArray* desktops = GetDesktops();
  if (!desktops) return -1;

  UINT count = 0;
  desktops->GetCount(&count);
  int index = FindDesktopIndexInArray(desktops, count, desktopId);
  desktops->Release();
  return index;
}

// Previous/next wraps across all desktops.
int ComputeAdjacentDesktopIndex(int currentIndex, int cycleCount, int direction) {
  if (currentIndex < 0 || currentIndex >= cycleCount || direction == 0) return -1;
  return (currentIndex + direction + cycleCount) % cycleCount;
}

// Find the previous or next desktop from the shell's current desktop list.
int GetAdjacentDesktopIndex(int direction, int* cycleCountOut = nullptr) {
  if (cycleCountOut) *cycleCountOut = 0;
  if (direction == 0) return -1;

  GUID currentDesktopId = {};
  if (!GetCurrentDesktopId(&currentDesktopId)) return -1;

  IObjectArray* desktops = GetDesktops();
  if (!desktops) return -1;

  UINT desktopCount = 0;
  desktops->GetCount(&desktopCount);
  int currentIndex = FindDesktopIndexInArray(desktops, desktopCount, currentDesktopId);
  desktops->Release();

  if (cycleCountOut) *cycleCountOut = static_cast<int>(desktopCount);

  return ComputeAdjacentDesktopIndex(currentIndex, static_cast<int>(desktopCount), direction);
}

bool SwitchToDesktop(IVirtualDesktop* desktop) {
  if (!g_pDesktopManagerInternal || !desktop) return false;

  int switchIndex = GetSwitchDesktopVTableIndex();
  HRESULT hr = CallManagerInternalWithArg(switchIndex, desktop);
  if (FAILED(hr)) {
    Wh_Log(L"SwitchToDesktop failed: 0x%08X", hr);
    return false;
  }

  if (switchIndex == VTABLE_SWITCH_DESKTOP_WITH_ANIMATION_24H2) {
    WaitForSwitchAnimationToComplete();
  }
  return true;
}

HRESULT MoveViewToDesktop(IApplicationView* view, IVirtualDesktop* desktop) {
  if (!g_pDesktopManagerInternal || !view || !desktop) return E_POINTER;

  auto pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, IApplicationView*, IVirtualDesktop*)>(
      g_pDesktopManagerInternal, VTABLE_MOVE_VIEW_TO_DESKTOP);
  HRESULT hr = pfn(g_pDesktopManagerInternal, view, desktop);

  if (FAILED(hr)) Wh_Log(L"MoveViewToDesktop failed: 0x%08X", hr);
  return hr;
}

// Check if a window is eligible for virtual desktop operations
bool IsEligibleWindow(HWND hwnd) {
  if (!hwnd || !IsWindow(hwnd)) return false;
  LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);
  if (!(style & WS_VISIBLE) || (style & WS_CHILD)) return false;
  if (GetWindowLongPtr(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return false;
  return GetAncestor(hwnd, GA_ROOTOWNER) == hwnd;
}

bool TryGetWindowDesktopId(HWND hwnd, GUID* outDesktopId) {
  if (!outDesktopId || !hwnd || !g_pDesktopManager) return false;
  HRESULT hr = g_pDesktopManager->GetWindowDesktopId(hwnd, outDesktopId);
  if (IsServerGone(hr) && ReinitializeVirtualDesktopAPI() && g_pDesktopManager) {
    hr = g_pDesktopManager->GetWindowDesktopId(hwnd, outDesktopId);
  }
  return SUCCEEDED(hr);
}

bool IsPinnedDesktopId(const GUID& desktopId) {
  // The shell reports a special desktop ID for each kind of pin, so one
  // GetWindowDesktopId call covers both Task View options.
  static const GUID windowOnAllDesktops = {
      0xC2DDEA68, 0x66F2, 0x4CF9, {0x82, 0x64, 0x1B, 0xFD, 0x00, 0xFB, 0xBB, 0xAC}};
  static const GUID appOnAllDesktops = {
      0xBB64D5B7, 0x4DE3, 0x4AB2, {0xA8, 0x7C, 0xDB, 0x76, 0x01, 0xAE, 0xA7, 0xDC}};
  return IsEqualGUID(desktopId, windowOnAllDesktops) || IsEqualGUID(desktopId, appOnAllDesktops);
}

// A desktop switch can leave the old window in the foreground while it is
// hidden. Check desktop membership before acting on that window.
bool IsWindowOnCurrentDesktop(HWND hwnd) {
  GUID windowDesktopId;
  if (TryGetWindowDesktopId(hwnd, &windowDesktopId)) {
    if (IsPinnedDesktopId(windowDesktopId)) return true;
    GUID currentDesktopId;
    if (GetCurrentDesktopId(&currentDesktopId)) {
      return IsEqualGUID(windowDesktopId, currentDesktopId);
    }
  }

  BOOL onCurrentDesktop = FALSE;
  return hwnd && g_pDesktopManager &&
         SUCCEEDED(g_pDesktopManager->IsWindowOnCurrentVirtualDesktop(hwnd, &onCurrentDesktop)) &&
         onCurrentDesktop;
}

// Raise a normal window to the front of the non-topmost Z-order group without
// activating it. HWND_TOP keeps non-topmost windows below the topmost group, so
// no temporary always-on-top state is needed.
void RaiseWindowToFrontOfNormalBand(HWND hwnd) {
  if (!hwnd || !IsWindow(hwnd)) return;

  // Don't interfere with windows that are intentionally always-on-top.
  if (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) return;

  if (!SetWindowPos(hwnd, HWND_TOP, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS)) {
    Wh_Log(L"Z-order repair failed: %lu", GetLastError());
  }
}
void UpdateCurrentDesktopTracking(const GUID& desktopId, bool updatePreviousDesktop) {
  if (g_hasCurrentDesktop && !IsEqualGUID(g_currentDesktopId, desktopId)) {
    if (updatePreviousDesktop) {
      g_previousDesktopId = g_currentDesktopId;
      g_hasPreviousDesktop = true;
    }
  }

  g_currentDesktopId = desktopId;
  g_hasCurrentDesktop = true;
}

bool SyncCurrentDesktopTracking(bool updatePreviousDesktop) {
  GUID currentDesktopId = {};
  if (!GetCurrentDesktopId(&currentDesktopId)) return false;

  UpdateCurrentDesktopTracking(currentDesktopId, updatePreviousDesktop);
  return true;
}

void HandleForegroundWindowChanged(HWND hwnd) {
  if (!InitializeVirtualDesktopAPI()) return;

  if (SyncCurrentDesktopTracking(true)) return;

  // Fall back to the foreground window only when querying the current desktop
  // itself failed. This keeps tracking useful during a transient COM failure.
  GUID windowDesktopId;
  if (IsEligibleWindow(hwnd) && TryGetWindowDesktopId(hwnd, &windowDesktopId) && !IsPinnedDesktopId(windowDesktopId)) {
    UpdateCurrentDesktopTracking(windowDesktopId, true);
  }
}

void CALLBACK ForegroundWinEventProc(HWINEVENTHOOK hWinEventHook,
                                     DWORD event,
                                     HWND hwnd,
                                     LONG idObject,
                                     LONG idChild,
                                     DWORD dwEventThread,
                                     DWORD dwmsEventTime) {
  if (event != EVENT_SYSTEM_FOREGROUND || idObject != OBJID_WINDOW || idChild != CHILDID_SELF) return;

  HandleForegroundWindowChanged(hwnd);
}

bool GoToDesktopNum(int desktopNum, HWND preferredFocusHwnd = nullptr, const GUID* expectedDesktopId = nullptr) {
  if (!InitializeVirtualDesktopAPI() || desktopNum <= 0) return false;

  bool focusMovedWindow = IsEligibleWindow(preferredFocusHwnd);
  // Check this before obtaining the target desktop, since a disconnected
  // desktop-ID lookup can replace the COM services.
  GUID foregroundDesktopId;
  HWND pinnedForeground = focusMovedWindow ? nullptr : GetForegroundWindow();
  if (!TryGetWindowDesktopId(pinnedForeground, &foregroundDesktopId) ||
      !IsPinnedDesktopId(foregroundDesktopId)) {
    pinnedForeground = nullptr;
  }

  // Save current desktop info for "previous desktop" feature
  GUID currentDesktopId = {};
  bool hasCurrentDesktop = GetCurrentDesktopId(&currentDesktopId);
  IVirtualDesktop* targetDesktop = GetDesktopByIndex(desktopNum - 1);
  if (!targetDesktop) {
    Wh_Log(L"Desktop %d not found", desktopNum);
    return false;
  }

  GUID targetDesktopId = {};
  bool hasTargetId = SUCCEEDED(targetDesktop->GetId(&targetDesktopId));
  if (expectedDesktopId && (!hasTargetId || !IsEqualGUID(targetDesktopId, *expectedDesktopId))) {
    targetDesktop->Release();
    return false;
  }

  // Already on target desktop
  if (hasTargetId && hasCurrentDesktop && IsEqualGUID(currentDesktopId, targetDesktopId)) {
    targetDesktop->Release();
    return true;
  }

  // Let Explorer choose focus on an ordinary switch. Keep the foreground
  // grant when following a moved window or leaving a pinned window in focus.
  if (!focusMovedWindow && !pinnedForeground) {
    DWORD explorerPid = 0;
    if (HWND shellWindow = GetShellWindow()) {
      GetWindowThreadProcessId(shellWindow, &explorerPid);
    }
    if (explorerPid && !AllowSetForegroundWindow(explorerPid)) {
      Wh_Log(L"AllowSetForegroundWindow failed: %lu", GetLastError());
    }
  }

  bool success = SwitchToDesktop(targetDesktop);
  targetDesktop->Release();
  if (!success) return false;

  if (hasTargetId) {
    if (hasCurrentDesktop) {
      g_previousDesktopId = currentDesktopId;
      g_hasPreviousDesktop = true;
    }
    UpdateCurrentDesktopTracking(targetDesktopId, false);
  }
  Wh_Log(L"Switched to desktop %d", desktopNum);

  HWND focusHwnd = IsEligibleWindow(preferredFocusHwnd) ? preferredFocusHwnd : nullptr;
  if (!focusHwnd && IsEligibleWindow(pinnedForeground) && !IsIconic(pinnedForeground) &&
      TryGetWindowDesktopId(pinnedForeground, &foregroundDesktopId) && IsPinnedDesktopId(foregroundDesktopId)) {
    focusHwnd = pinnedForeground;
  }
  if (focusHwnd) {
    if (IsIconic(focusHwnd)) ShowWindow(focusHwnd, SW_RESTORE);
    if (GetForegroundWindow() == focusHwnd || SetForegroundWindow(focusHwnd)) return true;
    Wh_Log(L"Couldn't activate the %s window after switching desktops",
           focusHwnd == preferredFocusHwnd ? L"moved" : L"pinned");
  }

  if (!hasTargetId) return true;
  HWND foreground = GetForegroundWindow();
  if (foreground &&
      (!TryGetWindowDesktopId(foreground, &foregroundDesktopId) || IsPinnedDesktopId(foregroundDesktopId) ||
       IsEqualGUID(foregroundDesktopId, targetDesktopId))) {
    return true;
  }

  // If focus is still empty or on the old desktop, look for a visible
  // window on the destination. An empty desktop needs no activation.
  struct FocusCandidate {
    const GUID& desktopId;
    HWND excludedWindow;
    HWND hwnd = nullptr;
  } candidate{targetDesktopId, focusHwnd};
  EnumWindows(
      [](HWND hwnd, LPARAM param) WINAPI -> BOOL {
        auto* candidate = reinterpret_cast<FocusCandidate*>(param);
        GUID windowDesktopId;
        if (hwnd != candidate->excludedWindow && IsEligibleWindow(hwnd) && !IsIconic(hwnd) &&
            TryGetWindowDesktopId(hwnd, &windowDesktopId) &&
            IsEqualGUID(windowDesktopId, candidate->desktopId)) {
          candidate->hwnd = hwnd;
          return FALSE;
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&candidate));

  GUID activeDesktopId;
  if (candidate.hwnd && GetCurrentDesktopId(&activeDesktopId) && IsEqualGUID(activeDesktopId, targetDesktopId) &&
      GetForegroundWindow() == foreground && !SetForegroundWindow(candidate.hwnd)) {
    Wh_Log(L"Couldn't activate a window on the destination desktop");
  }
  return true;
}

int GetLastDesktopIndex() {
  if (!InitializeVirtualDesktopAPI()) {
    Wh_Log(L"GetLastDesktopIndex: API not initialized");
    return -1;
  }

  GUID actualCurrentId = {};
  if (!GetCurrentDesktopId(&actualCurrentId)) {
    Wh_Log(L"GetLastDesktopIndex: failed to get current desktop");
    return -1;
  }

  // Repair cached state if a desktop transition happened without a clean
  // foreground event. The actual manager state is always authoritative.
  if (g_hasCurrentDesktop && !IsEqualGUID(actualCurrentId, g_currentDesktopId)) {
    Wh_Log(L"GetLastDesktopIndex: repairing stale desktop tracking");
  }
  UpdateCurrentDesktopTracking(actualCurrentId, true);

  if (!g_hasPreviousDesktop) {
    Wh_Log(L"GetLastDesktopIndex: no previous desktop is known yet");
    return -1;
  }

  if (IsEqualGUID(actualCurrentId, g_previousDesktopId)) {
    Wh_Log(L"GetLastDesktopIndex: previous desktop equals the current desktop; ignoring stale target");
    return -1;
  }

  int index = GetDesktopIndexById(g_previousDesktopId);
  if (index < 0) {
    g_hasPreviousDesktop = false;
    Wh_Log(L"GetLastDesktopIndex: previous desktop no longer exists");
  }
  return index;
}

bool SwitchToLastDesktop() {
  int index = GetLastDesktopIndex();
  return index >= 0 && GoToDesktopNum(index + 1);
}

bool SwitchToPreviousDesktop() {
  Wh_Log(L"SwitchToPreviousDesktop called");
  if (!InitializeVirtualDesktopAPI()) {
    Wh_Log(L"SwitchToPreviousDesktop: API not initialized");
    return false;
  }

  int prevIndex = GetAdjacentDesktopIndex(-1);
  if (prevIndex < 0) {
    Wh_Log(L"SwitchToPreviousDesktop: Could not determine the previous desktop");
    return false;
  }

  Wh_Log(L"SwitchToPreviousDesktop: Switching to desktop %d", prevIndex + 1);
  return GoToDesktopNum(prevIndex + 1);
}

bool SwitchToNextDesktop() {
  Wh_Log(L"SwitchToNextDesktop called");
  if (!InitializeVirtualDesktopAPI()) {
    Wh_Log(L"SwitchToNextDesktop: API not initialized");
    return false;
  }

  int nextIndex = GetAdjacentDesktopIndex(1);
  if (nextIndex < 0) {
    Wh_Log(L"SwitchToNextDesktop: Could not determine the next desktop");
    return false;
  }

  Wh_Log(L"SwitchToNextDesktop: Switching to desktop %d", nextIndex + 1);
  return GoToDesktopNum(nextIndex + 1);
}

// Moves |hwnd| to the desktop at |desktopIndex|, reconnecting once if Explorer
// restarted in the middle of the operation.
bool MoveWindowToDesktopIndex(HWND hwnd, int desktopIndex, const GUID* expectedDesktopId = nullptr) {
  if (!InitializeVirtualDesktopAPI() || !hwnd || desktopIndex < 0) return false;

  for (int attempt = 0; attempt < 2; ++attempt) {
    unsigned generation = g_apiGeneration;

    IVirtualDesktop* targetDesktop = GetDesktopByIndex(desktopIndex);
    if (!targetDesktop) {
      Wh_Log(L"Target desktop index %d not found", desktopIndex);
      return false;
    }
    GUID targetDesktopId;
    if (expectedDesktopId &&
        (FAILED(targetDesktop->GetId(&targetDesktopId)) || !IsEqualGUID(targetDesktopId, *expectedDesktopId))) {
      targetDesktop->Release();
      return false;
    }

    IApplicationView* view = nullptr;
    HRESULT hr = GetViewForHwnd(hwnd, &view);

    // Either getter may have reconnected to a restarted Explorer and replaced
    // the manager. In that case the other object belongs to the old server, so
    // drop both and retry with a consistent pair.
    if (g_apiGeneration != generation) {
      SAFE_RELEASE(view);
      targetDesktop->Release();
      if (attempt == 0) continue;
      return false;
    }

    bool moved = false;
    if (SUCCEEDED(hr) && view) {
      hr = MoveViewToDesktop(view, targetDesktop);
      moved = SUCCEEDED(hr);
    }

    SAFE_RELEASE(view);
    targetDesktop->Release();

    if (moved) {
      RaiseWindowToFrontOfNormalBand(hwnd);
      return true;
    }
    if (!IsServerGone(hr) || !ReinitializeVirtualDesktopAPI()) return false;
  }
  return false;
}

bool MoveActiveWindowToDesktopNum(int desktopNum, HWND hwnd = nullptr) {
  if (!InitializeVirtualDesktopAPI()) return false;

  if (!hwnd) hwnd = GetForegroundWindow();
  if (!hwnd || !IsWindowOnCurrentDesktop(hwnd)) {
    Wh_Log(L"No active window to move");
    return false;
  }

  if (!MoveWindowToDesktopIndex(hwnd, desktopNum - 1)) return false;

  Wh_Log(L"Moved window to desktop %d", desktopNum);
  return true;
}

// Move the active window to the previous (direction = -1) or next (+1) desktop,
// returning the destination number so the caller can follow the window.
bool MoveActiveWindowByOffset(int direction, int* targetDesktopNumOut = nullptr, HWND hwnd = nullptr) {
  if (targetDesktopNumOut) *targetDesktopNumOut = 0;
  if (!InitializeVirtualDesktopAPI()) return false;

  if (!hwnd) hwnd = GetForegroundWindow();
  if (!hwnd || !IsWindowOnCurrentDesktop(hwnd)) {
    Wh_Log(L"No active window to move");
    return false;
  }

  int cycleCount = 0;
  int targetIndex = GetAdjacentDesktopIndex(direction, &cycleCount);
  if (targetIndex < 0) {
    Wh_Log(L"Could not determine the target desktop");
    return false;
  }
  if (cycleCount < 2) {
    Wh_Log(L"Not enough desktops to move the window");
    return false;
  }

  if (!MoveWindowToDesktopIndex(hwnd, targetIndex)) {
    Wh_Log(L"Could not move the active window");
    return false;
  }

  Wh_Log(L"Moved window to desktop %d", targetIndex + 1);

  if (targetDesktopNumOut) *targetDesktopNumOut = targetIndex + 1;
  return true;
}

// Count the desktop's own top-level app windows, including minimized windows.
// The shell reports pinned windows with separate desktop IDs.
int CountDesktopWindows(const GUID& desktopId, HWND* onlyWindow = nullptr) {
  struct WindowCount {
    const GUID& desktopId;
    HWND firstWindow = nullptr;
    int count = 0;
  } windows{desktopId};

  BOOL completed = EnumWindows(
      [](HWND hwnd, LPARAM param) WINAPI -> BOOL {
        auto* windows = reinterpret_cast<WindowCount*>(param);
        if (!IsEligibleWindow(hwnd)) return TRUE;

        GUID windowDesktopId;
        if (!TryGetWindowDesktopId(hwnd, &windowDesktopId)) {
          // An app view with unknown membership makes the count inconclusive.
          winrt::com_ptr<IApplicationView> view;
          HRESULT hr = GetViewForHwnd(hwnd, view.put());
          return !view && !IsServerGone(hr);
        }

        if (IsEqualGUID(windowDesktopId, windows->desktopId)) {
          if (++windows->count == 2) return FALSE;
          windows->firstWindow = hwnd;
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&windows));
  if (onlyWindow) *onlyWindow = completed && windows.count == 1 ? windows.firstWindow : nullptr;
  return completed || windows.count == 2 ? windows.count : -1;
}

void CreateOrRemoveDesktop(bool create, bool takeWindow) {
  const unsigned generation = g_apiGeneration;
  GUID currentDesktopId;
  if (!GetCurrentDesktopId(&currentDesktopId)) return;

  winrt::com_ptr<IObjectArray> desktops;
  desktops.attach(GetDesktops());
  UINT desktopCount = 0;
  if (!desktops || FAILED(desktops->GetCount(&desktopCount)) || generation != g_apiGeneration) return;
  const int currentIndex = FindDesktopIndexInArray(desktops.get(), desktopCount, currentDesktopId);
  if (currentIndex < 0) return;

  const auto& layout = g_versionIIDs[g_windowsVersionIndex];
  winrt::com_ptr<IVirtualDesktop> currentDesktop;
  if (FAILED(desktops->GetAt(currentIndex, layout.virtualDesktop, currentDesktop.put_void())) || !currentDesktop) {
    return;
  }

  auto removeEmptyDesktop = [&](IVirtualDesktop* desktop, const GUID& desktopId, IVirtualDesktop* fallback) {
    if (generation != g_apiGeneration || CountDesktopWindows(desktopId) != 0 || generation != g_apiGeneration) {
      return false;
    }
    auto remove = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, IVirtualDesktop*, IVirtualDesktop*)>(
        g_pDesktopManagerInternal, layout.removeDesktopIndex);
    HRESULT hr = remove(g_pDesktopManagerInternal, desktop, fallback);
    if (FAILED(hr)) Wh_Log(L"RemoveDesktop failed: 0x%08X", hr);
    return SUCCEEDED(hr);
  };

  if (create) {
    const int insertIndex = currentIndex + 1;
    const bool needsReorder = insertIndex < static_cast<int>(desktopCount);
    if (needsReorder && layout.reorderDesktopIndex < 0) {
      Wh_Log(L"Create desktop ignored: this version can create only after the last desktop");
      return;
    }

    HWND window = takeWindow ? GetForegroundWindow() : nullptr;
    GUID windowDesktopId;
    if (takeWindow && (!IsEligibleWindow(window) || !TryGetWindowDesktopId(window, &windowDesktopId) ||
                       !IsEqualGUID(windowDesktopId, currentDesktopId))) {
      Wh_Log(L"Create desktop ignored: no movable active window on this desktop");
      return;
    }

    GUID activeDesktopId;
    if (!GetCurrentDesktopId(&activeDesktopId) || !IsEqualGUID(activeDesktopId, currentDesktopId) ||
        generation != g_apiGeneration) {
      return;
    }

    // Create only once. An RPC failure can happen after Explorer created the desktop.
    winrt::com_ptr<IVirtualDesktop> newDesktop;
    HRESULT hr;
    if (layout.usesHMonitor) {
      auto createDesktop = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, HMONITOR, IVirtualDesktop**)>(
          g_pDesktopManagerInternal, layout.createDesktopIndex);
      hr = createDesktop(g_pDesktopManagerInternal, nullptr, newDesktop.put());
    } else {
      auto createDesktop = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, IVirtualDesktop**)>(
          g_pDesktopManagerInternal, layout.createDesktopIndex);
      hr = createDesktop(g_pDesktopManagerInternal, newDesktop.put());
    }
    if (FAILED(hr) || !newDesktop) {
      Wh_Log(L"CreateDesktop failed: 0x%08X", hr);
      return;
    }
    GUID newDesktopId;
    if (FAILED(newDesktop->GetId(&newDesktopId))) return;

    if (needsReorder) {
      if (layout.usesHMonitor) {
        auto reorder = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, IVirtualDesktop*, HMONITOR, UINT)>(
            g_pDesktopManagerInternal, layout.reorderDesktopIndex);
        hr = reorder(g_pDesktopManagerInternal, newDesktop.get(), nullptr, insertIndex);
      } else {
        auto reorder = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, IVirtualDesktop*, UINT)>(
            g_pDesktopManagerInternal, layout.reorderDesktopIndex);
        hr = reorder(g_pDesktopManagerInternal, newDesktop.get(), insertIndex);
      }
      if (FAILED(hr)) {
        Wh_Log(L"MoveDesktop failed: 0x%08X", hr);
        removeEmptyDesktop(newDesktop.get(), newDesktopId, currentDesktop.get());
        return;
      }
    }

    if (takeWindow && (!TryGetWindowDesktopId(window, &windowDesktopId) ||
                       !IsEqualGUID(windowDesktopId, currentDesktopId) || generation != g_apiGeneration ||
                       !MoveWindowToDesktopIndex(window, insertIndex, &newDesktopId))) {
      removeEmptyDesktop(newDesktop.get(), newDesktopId, currentDesktop.get());
      return;
    }
    if (!GoToDesktopNum(insertIndex + 1, window, &newDesktopId) && !takeWindow) {
      removeEmptyDesktop(newDesktop.get(), newDesktopId, currentDesktop.get());
    }
    return;
  }

  if (desktopCount < 2) return;
  HWND window = nullptr;
  if (CountDesktopWindows(currentDesktopId, &window) != (takeWindow ? 1 : 0)) {
    Wh_Log(L"Remove desktop ignored: expected %d unpinned window(s)", takeWindow ? 1 : 0);
    return;
  }
  const int fallbackIndex = currentIndex > 0 ? currentIndex - 1 : 1;
  winrt::com_ptr<IVirtualDesktop> fallback;
  GUID fallbackId;
  if (FAILED(desktops->GetAt(fallbackIndex, layout.virtualDesktop, fallback.put_void())) || !fallback ||
      FAILED(fallback->GetId(&fallbackId))) {
    return;
  }

  GUID activeDesktopId;
  if (!GetCurrentDesktopId(&activeDesktopId) || !IsEqualGUID(activeDesktopId, currentDesktopId) ||
      generation != g_apiGeneration) {
    return;
  }
  if (takeWindow) {
    GUID windowDesktopId;
    if (!TryGetWindowDesktopId(window, &windowDesktopId) || !IsEqualGUID(windowDesktopId, currentDesktopId) ||
        generation != g_apiGeneration || !MoveWindowToDesktopIndex(window, fallbackIndex, &fallbackId)) {
      return;
    }
  }
  if (!removeEmptyDesktop(currentDesktop.get(), currentDesktopId, fallback.get())) {
    GUID windowDesktopId;
    if (takeWindow && TryGetWindowDesktopId(window, &windowDesktopId) && IsEqualGUID(windowDesktopId, fallbackId)) {
      // Roll back the move if the old desktop still exists.
      MoveWindowToDesktopIndex(window, GetDesktopIndexById(currentDesktopId), &currentDesktopId);
    }
    return;
  }

  SyncCurrentDesktopTracking(false);
  if (takeWindow && GetCurrentDesktopId(&activeDesktopId) && IsEqualGUID(activeDesktopId, fallbackId) &&
      IsEligibleWindow(window)) {
    if (IsIconic(window)) ShowWindow(window, SW_RESTORE);
    if (GetForegroundWindow() != window && !SetForegroundWindow(window)) {
      Wh_Log(L"Couldn't activate the moved window after removing its desktop");
    }
  }
}

// pinState: 1 = pin, 0 = unpin, -1 = toggle. The optional hwnd is used by the
// test harness; mod callers leave it null to act on the foreground window.
bool SetActiveWindowPinned(int pinState, HWND hwnd = nullptr) {
  if (!InitializeVirtualDesktopAPI() || !g_pPinnedApps) {
    Wh_Log(L"Pin feature not available");
    return false;
  }

  if (!hwnd) {
    hwnd = GetForegroundWindow();
    if (!IsWindowOnCurrentDesktop(hwnd)) {
      Wh_Log(L"No active window to pin/unpin");
      return false;
    }
  }

  HRESULT hr = E_FAIL;
  bool finalPinned = false;
  for (int attempt = 0; attempt < 2; ++attempt) {
    IApplicationView* view = nullptr;
    if (FAILED(GetViewForHwnd(hwnd, &view)) || !view) {
      Wh_Log(L"Failed to get view for window");
      return false;
    }
    if (!g_pPinnedApps) {  // GetViewForHwnd reconnected and the pin service is gone
      view->Release();
      Wh_Log(L"Pin feature not available");
      return false;
    }

    BOOL isPinned = FALSE;
    hr = g_pPinnedApps->IsViewPinned(view, &isPinned);
    if (SUCCEEDED(hr)) {
      bool wantPinned = pinState < 0 ? isPinned == FALSE : pinState > 0;
      if ((isPinned != FALSE) != wantPinned) {
        hr = wantPinned ? g_pPinnedApps->PinView(view) : g_pPinnedApps->UnpinView(view);
      }
      finalPinned = wantPinned;
    }
    view->Release();

    if (!IsServerGone(hr) || !ReinitializeVirtualDesktopAPI()) break;
  }

  if (FAILED(hr)) {
    Wh_Log(L"Failed to pin/unpin window: 0x%08X", hr);
    return false;
  }

  Wh_Log(L"Window %s", finalPinned ? L"pinned" : L"unpinned");
  return true;
}


//=============================================================================
// Hotkey Thread
//=============================================================================

void RegisterHotkeys(HWND hwnd) {
  auto registerHotkey = [hwnd](int id, UINT modifiers, UINT key, PCWSTR name) {
    if (!modifiers || !key) return false;
    BOOL ok = RegisterHotKey(hwnd, id, modifiers | MOD_NOREPEAT, key);
    Wh_Log(L"RegisterHotKey %s: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
           name, modifiers, key, ok, ok ? 0 : GetLastError());
    return ok != FALSE;
  };

  if (g_enableMoveWindow && g_moveModifiers) {
    for (int i = 1; i <= g_numberedDesktopShortcuts; ++i) {
      BOOL ok = RegisterHotKey(hwnd, HK_MOVE_BASE + i - 1, g_moveModifiers | MOD_NOREPEAT, '0' + i);
      Wh_Log(L"RegisterHotKey MOVE_%d: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             i, g_moveModifiers, '0' + i, ok, ok ? 0 : GetLastError());
    }
  }

  if (g_enableSwitchDesktop && g_switchModifiers) {
    for (int i = 1; i <= g_numberedDesktopShortcuts; ++i) {
      BOOL ok = RegisterHotKey(hwnd, HK_SWITCH_BASE + i - 1, g_switchModifiers | MOD_NOREPEAT, '0' + i);
      Wh_Log(L"RegisterHotKey SWITCH_%d: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             i, g_switchModifiers, '0' + i, ok, ok ? 0 : GetLastError());
    }
  }

  if (g_enablePrevNextDesktop) {
    registerHotkey(HK_PREV, g_utilityModifiers, g_prevDesktopKey, L"PREV");
    registerHotkey(HK_NEXT, g_utilityModifiers, g_nextDesktopKey, L"NEXT");
    registerHotkey(HK_LAST, g_utilityModifiers, g_lastDesktopKey, L"LAST");
  }

  if (g_enableMoveWindow && g_moveModifiers) {
    if (g_enablePrevNextDesktop && g_moveModifiers == g_utilityModifiers) {
      Wh_Log(L"Move Previous/Next/Last shortcuts are disabled because move and utility modifiers match");
    } else {
      registerHotkey(HK_MOVE_PREV, g_moveModifiers, g_prevDesktopKey, L"MOVE_PREV");
      registerHotkey(HK_MOVE_NEXT, g_moveModifiers, g_nextDesktopKey, L"MOVE_NEXT");
      registerHotkey(HK_MOVE_LAST, g_moveModifiers, g_lastDesktopKey, L"MOVE_LAST");
    }
  }

  g_splitPinKeys = false;
  if (g_enablePinWindow) {
    registerHotkey(HK_PIN, g_utilityModifiers, g_pinKey, L"PIN");
    // Keep Pin as a toggle unless Unpin was successfully registered.
    g_splitPinKeys = registerHotkey(HK_UNPIN, g_utilityModifiers, g_unpinKey, L"UNPIN");
    if (g_utilityModifiers && g_unpinKey && !g_splitPinKeys) {
      Wh_Log(L"RegisterHotKey UNPIN failed; PIN keeps toggle behavior");
    }
  }

  if (g_desktopManagementHotkeysAvailable) {
    registerHotkey(HK_CREATE, g_switchModifiers, g_createDesktopKey, L"CREATE");
    registerHotkey(HK_REMOVE, g_switchModifiers, g_removeDesktopKey, L"REMOVE");
    if (g_enableMoveWindow && g_moveModifiers && g_moveModifiers != g_switchModifiers) {
      registerHotkey(HK_CREATE_AND_MOVE, g_moveModifiers, g_createDesktopKey, L"CREATE_AND_MOVE");
      registerHotkey(HK_REMOVE_AND_MOVE, g_moveModifiers, g_removeDesktopKey, L"REMOVE_AND_MOVE");
    }
  } else if (g_createDesktopKey || g_removeDesktopKey) {
    Wh_Log(L"Create and remove hotkeys are unavailable for the selected Windows interface layout");
  }
}

void UnregisterHotkeys(HWND hwnd) {
  for (int i = 0; i < 9; ++i) {
    UnregisterHotKey(hwnd, HK_MOVE_BASE + i);
    UnregisterHotKey(hwnd, HK_SWITCH_BASE + i);
  }
  UnregisterHotKey(hwnd, HK_PREV);
  UnregisterHotKey(hwnd, HK_NEXT);
  UnregisterHotKey(hwnd, HK_LAST);
  UnregisterHotKey(hwnd, HK_PIN);
  UnregisterHotKey(hwnd, HK_UNPIN);
  UnregisterHotKey(hwnd, HK_MOVE_PREV);
  UnregisterHotKey(hwnd, HK_MOVE_NEXT);
  UnregisterHotKey(hwnd, HK_MOVE_LAST);
  UnregisterHotKey(hwnd, HK_CREATE);
  UnregisterHotKey(hwnd, HK_CREATE_AND_MOVE);
  UnregisterHotKey(hwnd, HK_REMOVE);
  UnregisterHotKey(hwnd, HK_REMOVE_AND_MOVE);
}

void HandleHotkey(UINT hotkeyId) {
  if (!g_bInitialized && !InitializeVirtualDesktopAPI()) {
    Wh_Log(L"Hotkey ignored: API not initialized");
    return;
  }

  if ((hotkeyId >= HK_MOVE_BASE && hotkeyId < HK_MOVE_BASE + 9) || hotkeyId == HK_MOVE_LAST) {
    int desktopNum = hotkeyId == HK_MOVE_LAST ? GetLastDesktopIndex() + 1 : hotkeyId - HK_MOVE_BASE + 1;
    if (!desktopNum) return;

    HWND movedHwnd = GetForegroundWindow();
    bool moved = MoveActiveWindowToDesktopNum(desktopNum, movedHwnd);
    if (moved && g_followMovedWindow) {
      GoToDesktopNum(desktopNum, movedHwnd);
    }
  } else if (hotkeyId >= HK_SWITCH_BASE && hotkeyId < HK_SWITCH_BASE + 9) {
    GoToDesktopNum(hotkeyId - HK_SWITCH_BASE + 1);
  } else if (hotkeyId == HK_MOVE_PREV || hotkeyId == HK_MOVE_NEXT) {
    HWND movedHwnd = GetForegroundWindow();
    int targetDesktopNum = 0;
    bool moved = MoveActiveWindowByOffset(hotkeyId == HK_MOVE_PREV ? -1 : 1, &targetDesktopNum, movedHwnd);
    if (moved && g_followMovedWindow && targetDesktopNum > 0) {
      GoToDesktopNum(targetDesktopNum, movedHwnd);
    }
  } else if (hotkeyId == HK_PREV) {
    SwitchToPreviousDesktop();
  } else if (hotkeyId == HK_NEXT) {
    SwitchToNextDesktop();
  } else if (hotkeyId == HK_LAST) {
    SwitchToLastDesktop();
  } else if (hotkeyId == HK_CREATE || hotkeyId == HK_CREATE_AND_MOVE ||
             hotkeyId == HK_REMOVE || hotkeyId == HK_REMOVE_AND_MOVE) {
    CreateOrRemoveDesktop(hotkeyId == HK_CREATE || hotkeyId == HK_CREATE_AND_MOVE,
                          hotkeyId == HK_CREATE_AND_MOVE || hotkeyId == HK_REMOVE_AND_MOVE);
  } else if (hotkeyId == HK_PIN) {
    SetActiveWindowPinned(g_splitPinKeys ? 1 : -1);
  } else if (hotkeyId == HK_UNPIN) {
    SetActiveWindowPinned(0);
  }
}

LRESULT CALLBACK HotkeyWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
  if (message == WM_HOTKEY) {
    if (g_hotkeyThreadRunning) {
      HandleHotkey(static_cast<UINT>(wParam));
    }
    return 0;
  }

  if (message == WM_APP_SETTINGS_CHANGED) {
    if (!g_hotkeyThreadRunning) return 0;

    UnregisterHotkeys(hwnd);
    int previousWindowsVersionIndex = g_windowsVersionIndex;
    LoadSettings();

    if (previousWindowsVersionIndex != g_windowsVersionIndex) {
      CleanupVirtualDesktopAPI();
      if (InitializeVirtualDesktopAPI()) {
        SyncCurrentDesktopTracking(false);
      } else {
        Wh_Log(L"Virtual Desktop API failed to initialize after settings change; hotkeys will retry on use");
      }
    }

    RegisterHotkeys(hwnd);
    return 0;
  }

  return DefWindowProc(hwnd, message, wParam, lParam);
}

DWORD WINAPI HotkeyThreadProc(LPVOID) {
  Wh_Log(L"Hotkey thread started, thread ID: %lu", GetCurrentThreadId());

  HRESULT coHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  if (FAILED(coHr)) {
    Wh_Log(L"Hotkey thread COM initialization failed: 0x%08X", coHr);
    g_hotkeyThreadRunning = false;
    return 0;
  }

  HINSTANCE module = GetModuleHandle(nullptr);
  WNDCLASSEXW windowClass = {
      .cbSize = sizeof(windowClass),
      .lpfnWndProc = HotkeyWindowProc,
      .hInstance = module,
      .lpszClassName = kHotkeyWindowClassName,
  };

  if (!RegisterClassExW(&windowClass)) {
    Wh_Log(L"Failed to register hotkey window class: %lu", GetLastError());
    CoUninitialize();
    g_hotkeyThreadRunning = false;
    return 0;
  }

  HWND hwnd = CreateWindowExW(0, kHotkeyWindowClassName, nullptr, 0, 0, 0, 0, 0,
                              HWND_MESSAGE, nullptr, module, nullptr);
  if (!hwnd) {
    Wh_Log(L"Failed to create hotkey message window: %lu", GetLastError());
    UnregisterClassW(kHotkeyWindowClassName, module);
    CoUninitialize();
    g_hotkeyThreadRunning = false;
    return 0;
  }

  g_hMsgWnd = hwnd;

  HWINEVENTHOOK foregroundHook = nullptr;
  if (g_hotkeyThreadRunning) {
    foregroundHook =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, ForegroundWinEventProc, 0, 0,
                        WINEVENT_OUTOFCONTEXT);
    if (!foregroundHook) {
      Wh_Log(L"Failed to install foreground WinEvent hook");
    }

    if (g_settingsReloadPending.exchange(false)) {
      LoadSettings();
    }
    RegisterHotkeys(hwnd);
    Wh_Log(L"Hotkey thread ready");

    if (InitializeVirtualDesktopAPI()) {
      SyncCurrentDesktopTracking(false);
    } else {
      Wh_Log(L"Virtual Desktop API failed to initialize on startup; hotkeys will retry on use");
    }
  }

  MSG msg;
  while (g_hotkeyThreadRunning && GetMessage(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

  g_hMsgWnd = nullptr;
  UnregisterHotkeys(hwnd);
  if (foregroundHook) {
    UnhookWinEvent(foregroundHook);
  }
  CleanupVirtualDesktopAPI();
  DestroyWindow(hwnd);
  UnregisterClassW(kHotkeyWindowClassName, module);
  CoUninitialize();

  g_hotkeyThreadRunning = false;
  g_hasCurrentDesktop = false;
  g_currentDesktopId = {};
  Wh_Log(L"Hotkey thread stopped");
  return 0;
}

//=============================================================================
// Windhawk Tool Mod Entry Points
//=============================================================================

BOOL WhTool_ModInit() {
  Wh_Log(L"Virtual Desktop Helper mod initializing...");
  LoadSettings();
  g_settingsReloadPending = false;
  g_hotkeyThreadRunning = true;
  g_hThread = CreateThread(nullptr, 0, HotkeyThreadProc, nullptr, 0, nullptr);
  if (!g_hThread) {
    g_hotkeyThreadRunning = false;
    Wh_Log(L"Failed to create hotkey thread: %lu", GetLastError());
    return FALSE;
  }
  Wh_Log(L"Virtual Desktop Helper mod initialized successfully");
  return TRUE;
}

void WhTool_ModUninit() {
  Wh_Log(L"Virtual Desktop Helper mod uninitializing...");
  g_hotkeyThreadRunning = false;
  if (HWND hwnd = g_hMsgWnd.load()) {
    PostMessage(hwnd, WM_QUIT, 0, 0);
  }

  if (g_hThread) {
    DWORD waitResult = WaitForSingleObject(g_hThread, 5000);
    if (waitResult != WAIT_OBJECT_0) {
      Wh_Log(L"Hotkey thread cleanup did not finish before process exit (wait=%lu)", waitResult);
    }
    CloseHandle(g_hThread);
    g_hThread = nullptr;
  }
  Wh_Log(L"Virtual Desktop Helper mod uninitialized");
}

void WhTool_ModSettingsChanged() {
  Wh_Log(L"Settings changed, notifying hotkey thread...");
  if (HWND hwnd = g_hMsgWnd.load()) {
    PostMessage(hwnd, WM_APP_SETTINGS_CHANGED, 0, 0);
    return;
  }

  g_settingsReloadPending = true;
  if (HWND hwnd = g_hMsgWnd.load();
      hwnd && g_settingsReloadPending.exchange(false)) {
    PostMessage(hwnd, WM_APP_SETTINGS_CHANGED, 0, 0);
  }
}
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
    g_toolModProcessMutex = CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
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

    IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
    IMAGE_NT_HEADERS* ntHeaders = (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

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
  if (!g_isToolModProcessLauncher) {
    return;
  }

  WCHAR currentProcessPath[MAX_PATH];
  switch (GetModuleFileName(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath))) {
    case 0:
    case ARRAYSIZE(currentProcessPath):
      Wh_Log(L"GetModuleFileName failed");
      return;
  }

  WCHAR
  commandLine[MAX_PATH + 2 + (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
  swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

  HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
  if (!kernelModule) {
    kernelModule = GetModuleHandle(L"kernel32.dll");
    if (!kernelModule) {
      Wh_Log(L"No kernelbase.dll/kernel32.dll");
      return;
    }
  }

  using CreateProcessInternalW_t = BOOL(WINAPI*)(
      HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes,
      LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment,
      LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
      PHANDLE hRestrictedUserToken);
  CreateProcessInternalW_t pCreateProcessInternalW =
      (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
  if (!pCreateProcessInternalW) {
    Wh_Log(L"No CreateProcessInternalW");
    return;
  }

  STARTUPINFO si{
      .cb = sizeof(STARTUPINFO),
      .dwFlags = STARTF_FORCEOFFFEEDBACK,
  };
  PROCESS_INFORMATION pi;
  if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine, nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                               nullptr, nullptr, &si, &pi, nullptr)) {
    Wh_Log(L"CreateProcess failed");
    return;
  }

  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
  if (g_isToolModProcessLauncher) {
    return;
  }

  WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
  if (g_isToolModProcessLauncher) {
    return;
  }

  WhTool_ModUninit();
  ExitProcess(0);
}
