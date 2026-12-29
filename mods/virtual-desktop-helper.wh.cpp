// ==WindhawkMod==
// @id              virtual-desktop-helper
// @name            Virtual Desktop Helper
// @description     Manage virtual desktops and move or pin windows with customizable hotkeys
// @version         2.8.0
// @author          u2x1
// @github          https://github.com/u2x1
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @include         windhawk-mod-uiaccess.exe
// @include         explorer.exe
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

## Explorer crash fix

Windows can crash Explorer when a desktop is reordered, as Create does when it inserts to the right: Explorer rebuilds its desktop list without the lock its other desktop changes take, while its own handlers may still be reading that list. The mod also loads into Explorer and takes that lock when the mod reorders a desktop. On versions that support reordering, if the lock cannot be installed, Create appends the new desktop at the end instead of inserting it to the right.

## Credits

Changes by [Meteoni](https://github.com/meteoni) in 2.5.0, 2.7.2 and 2.8.0, and [Anqarium](https://github.com/Anqarium) in 2.6.0.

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

// COM CLSIDs and IIDs for Virtual Desktop API (undocumented).
// Reference: https://github.com/Ciantic/VirtualDesktopAccessor
static const CLSID CLSID_ImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};  // shell service provider
static const CLSID CLSID_VirtualDesktopManagerInternal = {
    0xC5E0CDCA, 0x7B6E, 0x41B2, {0x9F, 0xC4, 0xD9, 0x39, 0x75, 0xCC, 0x46, 0x7B}};  // desktop manager
static const CLSID CLSID_VirtualDesktopPinnedApps = {
    0xB5A399E7, 0x1C87, 0x46B8, {0x88, 0xE9, 0xFC, 0x57, 0x47, 0xB1, 0x71, 0xBD}};  // pinned apps
static const IID IID_IApplicationViewCollection = {
    0x1841C6D7, 0x4F9D, 0x42C0, {0xAF, 0x41, 0x87, 0x47, 0x53, 0x8F, 0x10, 0xE5}};  // views by HWND
static const IID IID_IVirtualDesktopPinnedApps = {
    0x4CE81583, 0x1E4C, 0x4632, {0xA6, 0x21, 0x07, 0xA5, 0x35, 0x43, 0x14, 0x8F}};  // pin/unpin

// Windows Version-Specific Interface Layouts
// usesHMonitor: API methods take an HMONITOR parameter.
// switchWithAnimationIndex: SwitchDesktopWithAnimation slot, or -1 when unknown.
// Slot 22 is valid on 26100-26999 only; unknown builds use plain SwitchDesktop.
static const IID kManagerIids[] = {
    {0xF31574D6, 0xB682, 0x4CDC, {0xBD, 0x56, 0x18, 0x27, 0x86, 0x0A, 0xBE, 0xC6}},  // Win10 < 20348
    {0x094AFE11, 0x44F2, 0x4BA0, {0x97, 0x6F, 0x29, 0xA9, 0x7E, 0x26, 0x3E, 0xE0}},  // Win10 20348-21999
    {0xB2F925B9, 0x5A0F, 0x4D2E, {0x9F, 0x4D, 0x2B, 0x15, 0x07, 0x59, 0x3C, 0x10}},  // Win11 B2F
    {0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}},  // Win11 24H2 / 23H2 .3085+
    {0xA3175F2D, 0x239C, 0x4BD2, {0x8A, 0xA0, 0xEE, 0xBA, 0x8B, 0x0B, 0x13, 0x8E}},  // Win11 A317
};

static const IID kVirtualDesktopIids[] = {
    {0xFF72FFDD, 0xBE7E, 0x43FC, {0x9C, 0x03, 0xAD, 0x81, 0x68, 0x1E, 0x88, 0xE4}},  // Win10 < 20348
    {0x62FDF88B, 0x11CA, 0x4AFB, {0x8B, 0xD8, 0x22, 0x96, 0xDF, 0xAE, 0x49, 0xE2}},  // Win10 20348-21999
    {0x536D3495, 0xB208, 0x4CC9, {0xAE, 0x26, 0xDE, 0x81, 0x11, 0x27, 0x5B, 0xF8}},  // Win11 22000-22620
    {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}},  // Win11 22621+
};

struct VersionLayout {
  uint8_t managerIid;
  uint8_t virtualDesktopIid;
  bool usesHMonitor;
  int switchWithAnimationIndex;
  int getDesktopsIndex;
  int switchDesktopIndex;
  int createDesktopIndex;
  int reorderDesktopIndex;  // -1 if the interface cannot reorder desktops
  int removeDesktopIndex;
};

static const VersionLayout g_versionLayouts[] = {
    // [0] Win10 < 20348, [1] Win10 20348-21999, [2] Win11 22000-22482,
    // [3] Win11 22483-22620 / 22621 < .2215, [4] Win11 26100+ (24H2/25H2),
    // [5] Win11 22621/22631 .3085+ (23H2), [6] Win11 22621 .2215+ / 22622-22631 pre-.3085.
    {0, 0, false, -1, 7, 9, 10, -1, 11},
    {1, 1, true, -1, 7, 9, 10, -1, 11},
    {2, 2, true, -1, 7, 9, 10, 11, 12},
    {2, 2, true, -1, 8, 10, 11, 12, 13},
    {3, 3, false, 22, 7, 9, 11, 12, 13},
    {3, 3, false, -1, 7, 9, 10, 11, 12},
    {4, 3, false, -1, 7, 9, 10, 11, 12},
};

// Default to Windows 11 24H2 (index 4)
static int g_windowsVersionIndex = 4;
static bool g_desktopManagementHotkeysAvailable = false;

const VersionLayout& CurrentLayout() { return g_versionLayouts[g_windowsVersionIndex]; }
const IID& CurrentManagerIid() { return kManagerIids[CurrentLayout().managerIid]; }
const IID& CurrentVirtualDesktopIid() { return kVirtualDesktopIids[CurrentLayout().virtualDesktopIid]; }
bool IsAlternateLayout(int index) { return index == 3 || index == 6; }

// COM Interface Definitions (undocumented, reverse-engineered)
// Note: VTable layouts vary by Windows version; IIDs selected at runtime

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

// Global State
[[clang::no_destroy]] static winrt::com_ptr<IServiceProvider> g_pServiceProvider;
[[clang::no_destroy]] static winrt::com_ptr<IVirtualDesktopManagerInternal> g_pDesktopManagerInternal;
[[clang::no_destroy]] static winrt::com_ptr<IApplicationViewCollection> g_pViewCollection;
[[clang::no_destroy]] static winrt::com_ptr<IVirtualDesktopManager> g_pDesktopManager;
[[clang::no_destroy]] static winrt::com_ptr<IVirtualDesktopPinnedApps> g_pPinnedApps;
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

// Helper Functions

// Access VTable function by index for undocumented COM interfaces
template <typename T>
T GetVTableFunction(void* pInterface, int index) {
  return reinterpret_cast<T>((*reinterpret_cast<void***>(pInterface))[index]);
}

bool InitializeVirtualDesktopAPI();
DWORD GetWindowsBuild();

bool UsesHMonitorParameter() { return CurrentLayout().usesHMonitor; }

UINT ParseModifiers(PCWSTR str) {
  if (!str) return 0;
  UINT modifiers = 0;
  bool expectToken = true;
  while (*str) {
    while (std::iswspace(*str)) ++str;
    if (!*str) break;
    if (*str == L'+') return 0;
    const wchar_t* start = str;
    while (*str && *str != L'+') ++str;
    const wchar_t* end = str;
    while (end > start && std::iswspace(end[-1])) --end;
    size_t len = end - start;
    auto is = [&](PCWSTR s) { return wcslen(s) == len && _wcsnicmp(start, s, len) == 0; };
    if (is(L"alt")) modifiers |= MOD_ALT;
    else if (is(L"ctrl")) modifiers |= MOD_CONTROL;
    else if (is(L"shift")) modifiers |= MOD_SHIFT;
    else if (is(L"win")) modifiers |= MOD_WIN;
    else return 0;
    expectToken = false;
    if (*str == L'+') {
      ++str;
      expectToken = true;
    }
  }
  return expectToken ? 0 : modifiers;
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
  auto readUbr = [&](DWORD flags) {
    size = sizeof(ubr);
    return RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"UBR",
                        RRF_RT_REG_DWORD | flags, nullptr, &ubr, &size);
  };
  LSTATUS status = readUbr(RRF_SUBKEY_WOW6464KEY);
  if (status != ERROR_SUCCESS) status = readUbr(0);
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
  const auto& layout = CurrentLayout();
  return layout.createDesktopIndex >= 0 && layout.removeDesktopIndex >= 0;
}

void UpdateDesktopManagementHotkeysAvailability(DWORD build, DWORD revision) {
  const auto& layout = CurrentLayout();
  const int recommendedVersionIndex = GetRecommendedWindowsVersionIndex(build, revision);
  const bool alternateInterface =
      IsAlternateLayout(g_windowsVersionIndex) && IsAlternateLayout(recommendedVersionIndex);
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
      {L"Tab", VK_TAB}, {L"Space", VK_SPACE}, {L"Enter", VK_RETURN}, {L"Left", VK_LEFT},
      {L"Right", VK_RIGHT}, {L"Up", VK_UP}, {L"Down", VK_DOWN}, {L"Delete", VK_DELETE},
      {L"Backspace", VK_BACK}};
  for (const auto& [name, key] : kNamedKeys) {
    if (_wcsicmp(str, name) == 0) return key;
  }
  // Reject unknown multi-character values instead of silently using str[0].
  if (str[1] != L'\0') return 0;
  wchar_t c = str[0];
  // Letters A-Z (and a-z)
  if (c >= L'A' && c <= L'Z') return c;
  if (c >= L'a' && c <= L'z') return c - L'a' + L'A';
  if (c >= L'0' && c <= L'9') return c;
  // Number-row symbols alias their physical keys; Shift is set by the modifier.
  static const std::pair<wchar_t, UINT> kSymbolKeys[] = {
      {L'!', '1'}, {L'@', '2'}, {L'#', '3'}, {L'$', '4'}, {L'%', '5'},
      {L'^', '6'}, {L'&', '7'}, {L'*', '8'}, {L'(', '9'}, {L')', '0'},
      {L'`', VK_OEM_3}, {L'~', VK_OEM_3}, {L'-', VK_OEM_MINUS}, {L'_', VK_OEM_MINUS},
      {L'=', VK_OEM_PLUS}, {L'+', VK_OEM_PLUS}, {L'[', VK_OEM_4}, {L'{', VK_OEM_4},
      {L']', VK_OEM_6}, {L'}', VK_OEM_6}, {L'\\', VK_OEM_5}, {L'|', VK_OEM_5},
      {L';', VK_OEM_1}, {L':', VK_OEM_1}, {L'\'', VK_OEM_7}, {L'"', VK_OEM_7},
      {L',', VK_OEM_COMMA}, {L'<', VK_OEM_COMMA}, {L'.', VK_OEM_PERIOD}, {L'>', VK_OEM_PERIOD},
      {L'/', VK_OEM_2}, {L'?', VK_OEM_2}, {L' ', VK_SPACE}};
  for (const auto& [symbol, key] : kSymbolKeys) {
    if (c == symbol) return key;
  }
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

bool ReadBoolSettingDefaultTrue(PCWSTR name) {
  // Keep the setting on if it is missing or blank; only "0" turns it off.
  WindhawkUtils::StringSetting setting(Wh_GetStringSetting(name));
  return !setting.get()[0] || wcscmp(setting, L"0") != 0;
}

void LoadSettings() {
  std::wstring versionSetting = ReadTrimmedStringSetting(L"WindowsVersion");
  DWORD build = GetWindowsBuild();
  DWORD revision = GetWindowsUpdateBuildRevision();
  int recommended = GetRecommendedWindowsVersionIndex(build, revision);
  g_windowsVersionIndex =
      (versionSetting.empty() || versionSetting == L"auto") ? recommended : ParseWindowsVersion(versionSetting.c_str());
  UpdateDesktopManagementHotkeysAvailability(build, revision);
  Wh_Log(L"LoadSettings: windowsBuild=%lu, selectedVersionIndex=%d, recommendedVersionIndex=%d, versionSetting=\"%s\"",
         build, g_windowsVersionIndex, recommended, versionSetting.c_str());
  const bool alternate = IsAlternateLayout(g_windowsVersionIndex) && IsAlternateLayout(recommended);
  if (build && recommended != g_windowsVersionIndex && !alternate) {
    Wh_Log(L"Windows version setting index %d does not match build %lu; recommended index is %d",
           g_windowsVersionIndex, build, recommended);
  }
  if (build >= 27000) {
    Wh_Log(L"Build %lu is newer than the verified 26100-26999 range; the selected interface set may be outdated", build);
  }
  g_enableSwitchDesktop = Wh_GetIntSetting(L"EnableSwitchDesktop") != 0;
  g_enableMoveWindow = Wh_GetIntSetting(L"EnableMoveWindow") != 0;
  g_enablePrevNextDesktop = Wh_GetIntSetting(L"EnablePrevNextDesktop") != 0;
  g_enablePinWindow = Wh_GetIntSetting(L"EnablePinWindow") != 0;
  g_moveModifiers = ReadModifierSetting(L"MoveWindowModifier", MOD_ALT | MOD_SHIFT);
  g_switchModifiers = ReadModifierSetting(L"SwitchDesktopModifier", MOD_ALT);
  g_utilityModifiers = ReadModifierSetting(L"UtilityModifier", MOD_ALT);
  g_followMovedWindow = Wh_GetIntSetting(L"FollowMovedWindow") != 0;
  g_animateDesktopSwitch = ReadBoolSettingDefaultTrue(L"AnimateDesktopSwitch");
  g_numberedDesktopShortcuts = Wh_GetIntSetting(L"MaxDesktops");
  if (g_numberedDesktopShortcuts < 1 || g_numberedDesktopShortcuts > 9) g_numberedDesktopShortcuts = 9;
  g_prevDesktopKey = ReadHotkeySetting(L"PrevDesktopKey");
  g_nextDesktopKey = ReadHotkeySetting(L"NextDesktopKey");
  g_lastDesktopKey = ReadHotkeySetting(L"LastDesktopKey");
  g_createDesktopKey = ReadHotkeySetting(L"CreateDesktopKey");
  g_removeDesktopKey = ReadHotkeySetting(L"RemoveDesktopKey");
  g_pinKey = ReadHotkeySetting(L"PinKey");
  g_unpinKey = ReadHotkeySetting(L"UnpinKey");
  Wh_Log(L"LoadSettings: animateDesktopSwitch=%d", g_animateDesktopSwitch);
}

// Virtual Desktop API Initialization

template <typename T>
bool CheckCom(HRESULT hr, const winrt::com_ptr<T>& ptr, PCWSTR failure) {
  if (SUCCEEDED(hr) && ptr) return true;
  Wh_Log(L"%s: 0x%08X", failure, hr);
  return false;
}

bool InitializeVirtualDesktopAPIOnce() {
  winrt::com_ptr<IServiceProvider> sp;
  HRESULT hr = CoCreateInstance(CLSID_ImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER, IID_IServiceProvider,
                                sp.put_void());
  if (!CheckCom(hr, sp, L"Failed to create ImmersiveShell")) return false;
  winrt::com_ptr<IVirtualDesktopManagerInternal> manager;
  auto queryManager = [&](int versionIndex) {
    manager = nullptr;
    return sp->QueryService(CLSID_VirtualDesktopManagerInternal,
                            kManagerIids[g_versionLayouts[versionIndex].managerIid], manager.put_void());
  };
  hr = queryManager(g_windowsVersionIndex);
  if ((FAILED(hr) || !manager) && IsAlternateLayout(g_windowsVersionIndex)) {
    int alternateVersionIndex = g_windowsVersionIndex == 3 ? 6 : 3;
    hr = queryManager(alternateVersionIndex);
    if (SUCCEEDED(hr) && manager) {
      g_windowsVersionIndex = alternateVersionIndex;
      UpdateDesktopManagementHotkeysAvailability(GetWindowsBuild(), GetWindowsUpdateBuildRevision());
    }
  }
  if (!CheckCom(hr, manager, L"Failed to get VirtualDesktopManagerInternal")) return false;
  winrt::com_ptr<IApplicationViewCollection> views;
  hr = sp->QueryService(IID_IApplicationViewCollection, IID_IApplicationViewCollection, views.put_void());
  if (!CheckCom(hr, views, L"Failed to get ApplicationViewCollection")) return false;
  winrt::com_ptr<IVirtualDesktopManager> desktopManager;
  hr = CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_INPROC_SERVER, IID_IVirtualDesktopManager,
                        desktopManager.put_void());
  if (!CheckCom(hr, desktopManager, L"Failed to create VirtualDesktopManager")) return false;
  // PinnedApps is optional - don't fail if unavailable.
  winrt::com_ptr<IVirtualDesktopPinnedApps> pinnedApps;
  hr = sp->QueryService(CLSID_VirtualDesktopPinnedApps, IID_IVirtualDesktopPinnedApps, pinnedApps.put_void());
  if (FAILED(hr) || !pinnedApps) {
    Wh_Log(L"PinnedApps service not available (pin feature disabled): 0x%08X", hr);
    pinnedApps = nullptr;
  }
  g_pServiceProvider = std::move(sp);
  g_pDesktopManagerInternal = std::move(manager);
  g_pViewCollection = std::move(views);
  g_pDesktopManager = std::move(desktopManager);
  g_pPinnedApps = std::move(pinnedApps);
  return true;
}

void CleanupVirtualDesktopAPI();
bool ReinitializeVirtualDesktopAPI();

bool InitializeVirtualDesktopAPI() {
  if (g_bInitialized) return true;
  if (!InitializeVirtualDesktopAPIOnce()) return false;
  g_bInitialized = true;
  return true;
}

bool ReinitializeVirtualDesktopAPI() {
  CleanupVirtualDesktopAPI();
  return InitializeVirtualDesktopAPI();
}

void CleanupVirtualDesktopAPI() {
  ++g_apiGeneration;
  g_bInitialized = false;
  // Check if Explorer is still running - if not, skip Release calls to avoid hangs.
  HWND shell = GetShellWindow();
  const bool explorerAlive = shell && IsWindow(shell);
  if (!explorerAlive) Wh_Log(L"Explorer not available, skipping COM cleanup to avoid hang");
  auto drop = [explorerAlive](auto& ptr) {
    if (explorerAlive) ptr = nullptr;
    else ptr.detach();
  };
  drop(g_pPinnedApps); drop(g_pDesktopManager); drop(g_pViewCollection);
  drop(g_pDesktopManagerInternal); drop(g_pServiceProvider);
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

template <typename... Args>
HRESULT CallManagerRaw(int vtableIndex, Args... args) {
  if (!g_pDesktopManagerInternal) return E_POINTER;
  auto pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, Args...)>(
      g_pDesktopManagerInternal.get(), vtableIndex);
  return pfn(g_pDesktopManagerInternal.get(), args...);
}

// Unified VTable call for methods with optional HMONITOR parameter (varies by Windows version).
template <typename... Args>
HRESULT CallManagerInternalImpl(bool retry, int vtableIndex, Args... args) {
  if (!g_pDesktopManagerInternal) return E_POINTER;
  for (int attempt = 0; attempt < 2; ++attempt) {
    HRESULT hr;
    if (UsesHMonitorParameter()) {
      auto pfn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(void*, HMONITOR, Args...)>(
          g_pDesktopManagerInternal.get(), vtableIndex);
      hr = pfn(g_pDesktopManagerInternal.get(), nullptr, args...);
    } else {
      hr = CallManagerRaw(vtableIndex, args...);
    }
    if (SUCCEEDED(hr) || !retry || attempt || !ReinitializeVirtualDesktopAPI()) return hr;
  }
  return E_FAIL;
}

template <typename TResult>
HRESULT CallManagerInternal(int vtableIndex, TResult* outResult) {
  return CallManagerInternalImpl(true, vtableIndex, outResult);
}

template <typename TArg>
HRESULT CallManagerInternalWithArg(int vtableIndex, TArg arg) {
  // Never retry an object argument after reconnecting: it belongs to the old server.
  return CallManagerInternalImpl(false, vtableIndex, arg);
}

// Virtual Desktop Operations
// IVirtualDesktopManagerInternal VTable indices (may vary slightly by version):
//   4 = MoveViewToDesktop, 6 = GetCurrentDesktop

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
  const int switchIndex = CurrentLayout().switchDesktopIndex;
  if (!g_animateDesktopSwitch) return switchIndex;
  int index = CurrentLayout().switchWithAnimationIndex;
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
  HRESULT hr = CallManagerRaw(VTABLE_WAIT_FOR_ANIMATION_TO_COMPLETE_24H2);
  if (FAILED(hr)) Wh_Log(L"WaitForAnimationToComplete failed: 0x%08X", hr);
}

winrt::com_ptr<IObjectArray> GetDesktops() {
  winrt::com_ptr<IObjectArray> desktops;
  if (!g_pDesktopManagerInternal) return desktops;
  HRESULT hr = CallManagerInternal(CurrentLayout().getDesktopsIndex, desktops.put());
  if (FAILED(hr)) Wh_Log(L"GetDesktops failed: 0x%08X", hr);
  return desktops;
}

bool GetCurrentDesktopId(GUID* outGuid) {
  if (!g_pDesktopManagerInternal) return false;
  winrt::com_ptr<IVirtualDesktop> desktop;
  HRESULT hr = CallManagerInternal(VTABLE_GET_CURRENT_DESKTOP, desktop.put());
  if (FAILED(hr) || !desktop) {
    Wh_Log(L"GetCurrentDesktop failed: 0x%08X", hr);
    return false;
  }
  return SUCCEEDED(desktop->GetId(outGuid));
}

winrt::com_ptr<IVirtualDesktop> DesktopAt(IObjectArray* desktops, int index, UINT* countOut = nullptr) {
  winrt::com_ptr<IVirtualDesktop> desktop;
  if (!desktops) return desktop;
  UINT count = 0;
  if (FAILED(desktops->GetCount(&count))) return desktop;
  if (countOut) *countOut = count;
  if (index >= 0 && static_cast<UINT>(index) < count) {
    desktops->GetAt(index, CurrentVirtualDesktopIid(), desktop.put_void());
  }
  return desktop;
}

struct DesktopSnapshot {
  winrt::com_ptr<IObjectArray> desktops;
  UINT count = 0;
  GUID currentId = {};
  int currentIndex = -1;
  unsigned generation = 0;
};

int FindDesktopIndex(IObjectArray* desktops, UINT count, const GUID& desktopId) {
  for (UINT i = 0; i < count; ++i) {
    auto desktop = DesktopAt(desktops, static_cast<int>(i));
    GUID guid;
    if (desktop && SUCCEEDED(desktop->GetId(&guid)) && IsEqualGUID(guid, desktopId)) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

bool TakeDesktopSnapshot(DesktopSnapshot* snapshot) {
  snapshot->desktops = nullptr;
  snapshot->count = 0;
  snapshot->currentId = {};
  snapshot->currentIndex = -1;
  for (int attempt = 0; attempt < 2; ++attempt) {
    if (!InitializeVirtualDesktopAPI()) return false;
    unsigned generation = g_apiGeneration;
    if (!GetCurrentDesktopId(&snapshot->currentId)) return false;
    snapshot->desktops = GetDesktops();
    if (!snapshot->desktops || FAILED(snapshot->desktops->GetCount(&snapshot->count))) return false;
    if (generation != g_apiGeneration) {
      snapshot->desktops = nullptr;
      snapshot->count = 0;
      snapshot->currentId = {};
      continue;
    }
    snapshot->currentIndex = FindDesktopIndex(snapshot->desktops.get(), snapshot->count, snapshot->currentId);
    snapshot->generation = generation;
    return snapshot->currentIndex >= 0;
  }
  return false;
}

winrt::com_ptr<IVirtualDesktop> GetDesktopByIndex(int index) {
  auto desktops = GetDesktops();
  return DesktopAt(desktops.get(), index);
}

winrt::com_ptr<IVirtualDesktop> GetDesktopById(const GUID& desktopId) {
  auto desktops = GetDesktops();
  if (!desktops) return nullptr;
  UINT count = 0;
  if (FAILED(desktops->GetCount(&count))) return nullptr;
  return DesktopAt(desktops.get(), FindDesktopIndex(desktops.get(), count, desktopId));
}

// Previous/next wraps across all desktops.
int ComputeAdjacentDesktopIndex(int currentIndex, int cycleCount, int direction) {
  if (currentIndex < 0 || currentIndex >= cycleCount || direction == 0) return -1;
  return (currentIndex + direction + cycleCount) % cycleCount;
}

bool SwitchToDesktop(IVirtualDesktop* desktop) {
  if (!g_pDesktopManagerInternal || !desktop) return false;
  int switchIndex = GetSwitchDesktopVTableIndex();
  HRESULT hr = CallManagerInternalWithArg(switchIndex, desktop);
  if (FAILED(hr)) {
    if (IsServerGone(hr)) ReinitializeVirtualDesktopAPI();
    Wh_Log(L"SwitchToDesktop failed: 0x%08X", hr);
    return false;
  }
  if (switchIndex == VTABLE_SWITCH_DESKTOP_WITH_ANIMATION_24H2) {
    WaitForSwitchAnimationToComplete();
  }
  return true;
}

HRESULT MoveViewToDesktop(IApplicationView* view, IVirtualDesktop* desktop) {
  if (!view || !desktop) return E_POINTER;
  HRESULT hr = CallManagerRaw(VTABLE_MOVE_VIEW_TO_DESKTOP, view, desktop);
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
bool IsWindowOnCurrentDesktop(HWND hwnd, const GUID* knownCurrentId = nullptr) {
  GUID windowDesktopId;
  if (TryGetWindowDesktopId(hwnd, &windowDesktopId)) {
    if (IsPinnedDesktopId(windowDesktopId)) return true;
    GUID currentDesktopId;
    if (knownCurrentId) return IsEqualGUID(windowDesktopId, *knownCurrentId);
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

void InitializeAPIAndSyncTracking() {
  if (InitializeVirtualDesktopAPI()) SyncCurrentDesktopTracking(false);
  else Wh_Log(L"Virtual Desktop API failed to initialize; hotkeys will retry on use");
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

bool GoToDesktopNum(int desktopNum, HWND preferredFocusHwnd = nullptr, const GUID* expectedDesktopId = nullptr,
                    const DesktopSnapshot* snapshot = nullptr, IVirtualDesktop* knownTarget = nullptr) {
  if (!InitializeVirtualDesktopAPI() || desktopNum <= 0) return false;
  bool focusMovedWindow = IsEligibleWindow(preferredFocusHwnd);
  GUID foregroundDesktopId;
  HWND pinnedForeground = focusMovedWindow ? nullptr : GetForegroundWindow();
  if (!TryGetWindowDesktopId(pinnedForeground, &foregroundDesktopId) ||
      !IsPinnedDesktopId(foregroundDesktopId)) {
    pinnedForeground = nullptr;
  }
  if (snapshot && snapshot->generation != g_apiGeneration) {
    snapshot = nullptr;
    knownTarget = nullptr;
  }
  GUID currentDesktopId = {};
  bool hasCurrentDesktop =
      snapshot ? (currentDesktopId = snapshot->currentId, true) : GetCurrentDesktopId(&currentDesktopId);
  winrt::com_ptr<IVirtualDesktop> targetOwned;
  IVirtualDesktop* targetDesktop = knownTarget;
  if (!targetDesktop) {
    targetOwned = snapshot ? DesktopAt(snapshot->desktops.get(), desktopNum - 1) : GetDesktopByIndex(desktopNum - 1);
    targetDesktop = targetOwned.get();
  }
  if (!targetDesktop) {
    Wh_Log(L"Desktop %d not found", desktopNum);
    return false;
  }
  GUID targetDesktopId = {};
  bool hasTargetId = SUCCEEDED(targetDesktop->GetId(&targetDesktopId));
  if (expectedDesktopId && (!hasTargetId || !IsEqualGUID(targetDesktopId, *expectedDesktopId))) return false;
  if (hasTargetId && hasCurrentDesktop && IsEqualGUID(currentDesktopId, targetDesktopId)) return true;
  if (!focusMovedWindow && !pinnedForeground) {
    DWORD explorerPid = 0;
    if (HWND shell = GetShellWindow()) GetWindowThreadProcessId(shell, &explorerPid);
    if (explorerPid && !AllowSetForegroundWindow(explorerPid)) {
      Wh_Log(L"AllowSetForegroundWindow failed: %lu", GetLastError());
    }
  }
  if (!SwitchToDesktop(targetDesktop)) return false;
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
  struct FocusCandidate {
    const GUID& desktopId;
    HWND excludedWindow;
    HWND hwnd = nullptr;
  } candidate{targetDesktopId, focusHwnd};
  EnumWindows(
      [](HWND hwnd, LPARAM param) WINAPI -> BOOL {
        auto* c = reinterpret_cast<FocusCandidate*>(param);
        GUID id;
        if (hwnd != c->excludedWindow && IsEligibleWindow(hwnd) && !IsIconic(hwnd) &&
            TryGetWindowDesktopId(hwnd, &id) && IsEqualGUID(id, c->desktopId)) {
          c->hwnd = hwnd;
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

int GetLastDesktopIndexFromSnapshot(const DesktopSnapshot& snapshot) {
  // Repair cached state if a desktop transition happened without a clean
  // foreground event. The actual manager state is always authoritative.
  if (g_hasCurrentDesktop && !IsEqualGUID(snapshot.currentId, g_currentDesktopId)) {
    Wh_Log(L"GetLastDesktopIndex: repairing stale desktop tracking");
  }
  UpdateCurrentDesktopTracking(snapshot.currentId, true);
  if (!g_hasPreviousDesktop) {
    Wh_Log(L"GetLastDesktopIndex: no previous desktop is known yet");
    return -1;
  }
  if (IsEqualGUID(snapshot.currentId, g_previousDesktopId)) {
    Wh_Log(L"GetLastDesktopIndex: previous desktop equals the current desktop; ignoring stale target");
    return -1;
  }
  int index = FindDesktopIndex(snapshot.desktops.get(), snapshot.count, g_previousDesktopId);
  if (index < 0) {
    g_hasPreviousDesktop = false;
    Wh_Log(L"GetLastDesktopIndex: previous desktop no longer exists");
  }
  return index;
}

int GetLastDesktopIndex() {
  DesktopSnapshot snapshot;
  if (!TakeDesktopSnapshot(&snapshot)) {
    Wh_Log(L"GetLastDesktopIndex: failed to get current desktop");
    return -1;
  }
  return GetLastDesktopIndexFromSnapshot(snapshot);
}

bool SwitchToLastDesktop() {
  DesktopSnapshot snapshot;
  if (!TakeDesktopSnapshot(&snapshot)) return false;
  int index = GetLastDesktopIndexFromSnapshot(snapshot);
  if (index < 0) return false;
  auto desktop = DesktopAt(snapshot.desktops.get(), index);
  return desktop && GoToDesktopNum(index + 1, nullptr, nullptr, &snapshot, desktop.get());
}

bool SwitchToAdjacentDesktop(int direction) {
  DesktopSnapshot snapshot;
  if (!TakeDesktopSnapshot(&snapshot)) return false;
  int index = ComputeAdjacentDesktopIndex(snapshot.currentIndex, static_cast<int>(snapshot.count), direction);
  if (index < 0) return false;
  auto desktop = DesktopAt(snapshot.desktops.get(), index);
  if (!desktop) return false;
  Wh_Log(L"Switching to desktop %d", index + 1);
  return GoToDesktopNum(index + 1, nullptr, nullptr, &snapshot, desktop.get());
}

bool SwitchToPreviousDesktop() { return SwitchToAdjacentDesktop(-1); }
bool SwitchToNextDesktop() { return SwitchToAdjacentDesktop(1); }

HRESULT MoveWindowToDesktopObject(HWND hwnd, IVirtualDesktop* targetDesktop) {
  if (!InitializeVirtualDesktopAPI() || !hwnd || !targetDesktop) return E_POINTER;
  unsigned generation = g_apiGeneration;
  winrt::com_ptr<IApplicationView> view;
  HRESULT hr = GetViewForHwnd(hwnd, view.put());
  // GetViewForHwnd may have reconnected and replaced the manager; the target
  // desktop then belongs to the old server, so let the caller refetch it.
  if (g_apiGeneration != generation) return RPC_E_DISCONNECTED;
  if (SUCCEEDED(hr) && view) hr = MoveViewToDesktop(view.get(), targetDesktop);
  if (SUCCEEDED(hr)) RaiseWindowToFrontOfNormalBand(hwnd);
  return hr;
}

// Moves |hwnd| to the desktop at |desktopIndex|, reconnecting once if Explorer
// restarted in the middle of the operation.
bool MoveWindowToDesktop(HWND hwnd, int desktopIndex, const GUID* expectedDesktopId = nullptr,
                         const DesktopSnapshot* snapshot = nullptr, IVirtualDesktop* knownTarget = nullptr) {
  if (!InitializeVirtualDesktopAPI() || !hwnd || desktopIndex < 0) return false;
  for (int attempt = 0; attempt < 2; ++attempt) {
    winrt::com_ptr<IVirtualDesktop> owned;
    IVirtualDesktop* target = knownTarget;
    if (attempt > 0 || !target) {
      if (attempt == 0 && snapshot && desktopIndex < static_cast<int>(snapshot->count)) {
        owned = DesktopAt(snapshot->desktops.get(), desktopIndex);
      } else {
        owned = expectedDesktopId ? GetDesktopById(*expectedDesktopId) : GetDesktopByIndex(desktopIndex);
      }
      target = owned.get();
    }
    if (!target) {
      Wh_Log(L"Target desktop index %d not found", desktopIndex);
      return false;
    }
    if (expectedDesktopId) {
      GUID id;
      if (FAILED(target->GetId(&id)) || !IsEqualGUID(id, *expectedDesktopId)) return false;
    }
    HRESULT hr = MoveWindowToDesktopObject(hwnd, target);
    if (SUCCEEDED(hr)) return true;
    if (attempt == 0 && IsServerGone(hr) && ReinitializeVirtualDesktopAPI()) continue;
    return false;
  }
  return false;
}

bool RefreshSnapshotIfReconnected(DesktopSnapshot* snapshot, HWND hwnd) {
  if (snapshot->generation == g_apiGeneration) return true;
  return TakeDesktopSnapshot(snapshot) && IsWindowOnCurrentDesktop(hwnd, &snapshot->currentId);
}

bool TakeActiveWindowSnapshot(DesktopSnapshot* snapshot, HWND* hwnd) {
  if (!TakeDesktopSnapshot(snapshot)) return false;
  if (!*hwnd) *hwnd = GetForegroundWindow();
  if (!*hwnd || !IsWindowOnCurrentDesktop(*hwnd, &snapshot->currentId) ||
      !RefreshSnapshotIfReconnected(snapshot, *hwnd)) {
    Wh_Log(L"No active window to move");
    return false;
  }
  return true;
}

bool MoveActiveWindowToDesktopIndex(const DesktopSnapshot& snapshot, HWND hwnd, int index) {
  auto target = DesktopAt(snapshot.desktops.get(), index);
  if (!target) {
    Wh_Log(L"Target desktop index %d not found", index);
    return false;
  }
  if (!MoveWindowToDesktop(hwnd, index, nullptr, nullptr, target.get())) return false;
  Wh_Log(L"Moved window to desktop %d", index + 1);
  return true;
}

bool MoveActiveWindowToDesktopNum(int desktopNum, HWND hwnd = nullptr) {
  DesktopSnapshot snapshot;
  if (!TakeActiveWindowSnapshot(&snapshot, &hwnd)) return false;
  return MoveActiveWindowToDesktopIndex(snapshot, hwnd, desktopNum - 1);
}

// Move the active window to the previous (direction = -1) or next (+1) desktop,
// returning the destination number so the caller can follow the window.
bool MoveActiveWindowByOffset(int direction, int* targetDesktopNumOut = nullptr, HWND hwnd = nullptr) {
  if (targetDesktopNumOut) *targetDesktopNumOut = 0;
  DesktopSnapshot snapshot;
  if (!TakeActiveWindowSnapshot(&snapshot, &hwnd)) return false;
  if (snapshot.count < 2) {
    Wh_Log(L"Not enough desktops to move the window");
    return false;
  }
  int targetIndex = ComputeAdjacentDesktopIndex(snapshot.currentIndex, static_cast<int>(snapshot.count), direction);
  if (targetIndex < 0) {
    Wh_Log(L"Could not determine the target desktop");
    return false;
  }
  if (!MoveActiveWindowToDesktopIndex(snapshot, hwnd, targetIndex)) {
    Wh_Log(L"Could not move the active window");
    return false;
  }
  if (targetDesktopNumOut) *targetDesktopNumOut = targetIndex + 1;
  return true;
}

// Count the desktop's own top-level app windows, including minimized windows.
// The shell reports pinned windows with separate desktop IDs.
int CountDesktopWindows(const GUID& desktopId, HWND* onlyWindow = nullptr) {
  struct State {
    const GUID& desktopId;
    HWND firstWindow = nullptr;
    int count = 0;
  } state{desktopId};
  BOOL completed = EnumWindows(
      [](HWND hwnd, LPARAM param) WINAPI -> BOOL {
        auto* s = reinterpret_cast<State*>(param);
        if (!IsEligibleWindow(hwnd)) return TRUE;
        GUID id;
        if (!TryGetWindowDesktopId(hwnd, &id)) {
          winrt::com_ptr<IApplicationView> view;
          HRESULT hr = GetViewForHwnd(hwnd, view.put());
          return !view && !IsServerGone(hr);
        }
        if (IsEqualGUID(id, s->desktopId)) {
          if (++s->count == 2) return FALSE;
          s->firstWindow = hwnd;
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&state));
  if (onlyWindow) *onlyWindow = completed && state.count == 1 ? state.firstWindow : nullptr;
  return completed || state.count == 2 ? state.count : -1;
}

void FormatReorderEventName(DWORD pid, wchar_t* name, size_t cch) {
  swprintf_s(name, cch, L"Local\\WindhawkVDHReorderReady-%lu", pid);
}

void FormatReorderActiveEventName(DWORD pid, wchar_t* name, size_t cch) {
  swprintf_s(name, cch, L"Local\\WindhawkVDHReorderActive-%lu", pid);
}

void FormatReorderOwnerName(DWORD pid, wchar_t* name, size_t cch) {
  swprintf_s(name, cch, L"Local\\WindhawkVDHReorderOwner-%lu", pid);
}

constexpr HRESULT kReorderLockUnavailable = HRESULT_FROM_WIN32(ERROR_NOT_READY);

DWORD GetShellProcessId() {
  HWND shell = GetShellWindow();
  DWORD pid = 0;
  if (shell) GetWindowThreadProcessId(shell, &pid);
  return pid;
}

HANDLE OpenReorderActiveEvent() {
  DWORD pid = GetShellProcessId();
  if (!pid) return nullptr;
  wchar_t name[64];
  FormatReorderActiveEventName(pid, name, ARRAYSIZE(name));
  return OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
}

HANDLE OpenReorderOwnerMutex() {
  DWORD pid = GetShellProcessId();
  if (!pid) return nullptr;
  wchar_t name[64];
  FormatReorderOwnerName(pid, name, ARRAYSIZE(name));
  return OpenMutexW(MUTEX_MODIFY_STATE | SYNCHRONIZE, FALSE, name);
}

bool IsReorderLockReady() {
  DWORD pid = GetShellProcessId();
  if (!pid) return false;
  wchar_t name[64];
  FormatReorderEventName(pid, name, ARRAYSIZE(name));
  HANDLE event = OpenEventW(SYNCHRONIZE, FALSE, name);
  if (!event) return false;
  bool ready = WaitForSingleObject(event, 0) == WAIT_OBJECT_0;
  CloseHandle(event);
  if (!ready) return false;
  HANDLE activeEvent = OpenReorderActiveEvent();
  if (!activeEvent) return false;
  CloseHandle(activeEvent);
  return true;
}

void CreateOrRemoveDesktop(bool create, bool takeWindow) {
  if (!InitializeVirtualDesktopAPI()) return;
  const unsigned generation = g_apiGeneration;
  DesktopSnapshot snapshot;
  if (!TakeDesktopSnapshot(&snapshot) || generation != g_apiGeneration) return;
  const GUID currentDesktopId = snapshot.currentId;
  const int currentIndex = snapshot.currentIndex;
  const UINT desktopCount = snapshot.count;
  auto currentDesktop = DesktopAt(snapshot.desktops.get(), currentIndex);
  if (!currentDesktop) return;
  const auto& layout = CurrentLayout();
  auto removeEmptyDesktop = [&](IVirtualDesktop* desktop, const GUID& desktopId, IVirtualDesktop* fallback) {
    if (generation != g_apiGeneration || CountDesktopWindows(desktopId) != 0 || generation != g_apiGeneration) {
      return false;
    }
    HRESULT hr = CallManagerRaw(layout.removeDesktopIndex, desktop, fallback);
    if (FAILED(hr)) Wh_Log(L"RemoveDesktop failed: 0x%08X", hr);
    return SUCCEEDED(hr);
  };
  auto isStillCurrent = [&] {
    GUID activeDesktopId;
    return generation == g_apiGeneration && GetCurrentDesktopId(&activeDesktopId) &&
           IsEqualGUID(activeDesktopId, currentDesktopId);
  };
  if (create) {
    const int insertIndex = currentIndex + 1;
    const bool needsReorder = insertIndex < static_cast<int>(desktopCount);
    if (needsReorder && layout.reorderDesktopIndex < 0) {
      Wh_Log(L"Create desktop ignored: this version can create only after the last desktop");
      return;
    }
    const bool canReorder = !needsReorder || IsReorderLockReady();
    if (needsReorder && !canReorder) {
      Wh_Log(L"Desktop reorder lock unavailable; creating at the end instead of the right");
    }
    int finalIndex = canReorder ? insertIndex : static_cast<int>(desktopCount);
    HWND window = takeWindow ? GetForegroundWindow() : nullptr;
    GUID windowDesktopId;
    if (takeWindow && (!IsEligibleWindow(window) || !TryGetWindowDesktopId(window, &windowDesktopId) ||
                       !IsEqualGUID(windowDesktopId, currentDesktopId))) {
      Wh_Log(L"Create desktop ignored: no movable active window on this desktop");
      return;
    }
    if (!isStillCurrent()) return;
    // Create only once. An RPC failure can happen after Explorer created the desktop.
    winrt::com_ptr<IVirtualDesktop> newDesktop;
    HRESULT hr = layout.usesHMonitor
                     ? CallManagerRaw(layout.createDesktopIndex, (HMONITOR)nullptr, newDesktop.put())
                     : CallManagerRaw(layout.createDesktopIndex, newDesktop.put());
    if (FAILED(hr) || !newDesktop) {
      Wh_Log(L"CreateDesktop failed: 0x%08X", hr);
      return;
    }
    GUID newDesktopId;
    if (FAILED(newDesktop->GetId(&newDesktopId))) return;
    if (needsReorder && canReorder) {
      HANDLE activeEvent = OpenReorderActiveEvent();
      HANDLE ownerMutex = activeEvent ? OpenReorderOwnerMutex() : nullptr;
      DWORD ownerWait = ownerMutex ? WaitForSingleObject(ownerMutex, 0) : WAIT_FAILED;
      bool ownerLocked = ownerWait == WAIT_OBJECT_0;
      if (ownerWait == WAIT_ABANDONED) ReleaseMutex(ownerMutex);
      if (!activeEvent || !ownerLocked || !SetEvent(activeEvent)) {
        Wh_Log(L"Desktop reorder lock unavailable at runtime");
        hr = kReorderLockUnavailable;
      } else {
        hr = layout.usesHMonitor
                 ? CallManagerRaw(layout.reorderDesktopIndex, newDesktop.get(), (HMONITOR)nullptr, finalIndex)
                 : CallManagerRaw(layout.reorderDesktopIndex, newDesktop.get(), finalIndex);
        if (!ResetEvent(activeEvent)) Wh_Log(L"Failed to reset reorder active event: %lu", GetLastError());
      }
      if (ownerLocked) ReleaseMutex(ownerMutex);
      if (ownerMutex) CloseHandle(ownerMutex);
      if (activeEvent) CloseHandle(activeEvent);
      if (FAILED(hr)) {
        if (hr == kReorderLockUnavailable) {
          Wh_Log(L"Desktop reorder lock unavailable; creating at the end instead of the right");
          finalIndex = static_cast<int>(desktopCount);
        } else {
          Wh_Log(L"MoveDesktop failed: 0x%08X", hr);
          removeEmptyDesktop(newDesktop.get(), newDesktopId, currentDesktop.get());
          return;
        }
      }
    }
    if (takeWindow && (!TryGetWindowDesktopId(window, &windowDesktopId) ||
                       !IsEqualGUID(windowDesktopId, currentDesktopId) || generation != g_apiGeneration ||
                       !MoveWindowToDesktop(window, finalIndex, &newDesktopId, nullptr, newDesktop.get()))) {
      removeEmptyDesktop(newDesktop.get(), newDesktopId, currentDesktop.get());
      return;
    }
    if (!GoToDesktopNum(finalIndex + 1, window, &newDesktopId, &snapshot, newDesktop.get()) && !takeWindow) {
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
  auto fallback = DesktopAt(snapshot.desktops.get(), fallbackIndex);
  GUID fallbackId;
  if (!fallback || FAILED(fallback->GetId(&fallbackId))) return;
  if (!isStillCurrent()) return;
  if (takeWindow) {
    GUID windowDesktopId;
    if (!TryGetWindowDesktopId(window, &windowDesktopId) || !IsEqualGUID(windowDesktopId, currentDesktopId) ||
        generation != g_apiGeneration || !MoveWindowToDesktop(window, fallbackIndex, &fallbackId, &snapshot)) {
      return;
    }
  }
  if (!removeEmptyDesktop(currentDesktop.get(), currentDesktopId, fallback.get())) {
    GUID windowDesktopId;
    if (takeWindow && TryGetWindowDesktopId(window, &windowDesktopId) && IsEqualGUID(windowDesktopId, fallbackId)) {
      // Roll back the move if the old desktop still exists.
      auto original = GetDesktopById(currentDesktopId);
      if (original) MoveWindowToDesktop(window, currentIndex, &currentDesktopId, nullptr, original.get());
    }
    return;
  }
  SyncCurrentDesktopTracking(false);
  GUID activeDesktopId;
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
    winrt::com_ptr<IApplicationView> view;
    if (FAILED(GetViewForHwnd(hwnd, view.put())) || !view) {
      Wh_Log(L"Failed to get view for window");
      return false;
    }
    if (!g_pPinnedApps) {  // GetViewForHwnd reconnected and the pin service is gone
      Wh_Log(L"Pin feature not available");
      return false;
    }
    BOOL isPinned = FALSE;
    hr = g_pPinnedApps->IsViewPinned(view.get(), &isPinned);
    if (SUCCEEDED(hr)) {
      bool wantPinned = pinState < 0 ? isPinned == FALSE : pinState > 0;
      if ((isPinned != FALSE) != wantPinned) {
        hr = wantPinned ? g_pPinnedApps->PinView(view.get()) : g_pPinnedApps->UnpinView(view.get());
      }
      finalPinned = wantPinned;
    }
    if (!IsServerGone(hr) || !ReinitializeVirtualDesktopAPI()) break;
  }
  if (FAILED(hr)) {
    Wh_Log(L"Failed to pin/unpin window: 0x%08X", hr);
    return false;
  }
  Wh_Log(L"Window %s", finalPinned ? L"pinned" : L"unpinned");
  return true;
}

// Hotkey Thread

bool RegisterHotkey(HWND hwnd, UINT id, UINT modifiers, UINT key) {
  if (!modifiers || !key) return false;
  BOOL ok = RegisterHotKey(hwnd, id, modifiers | MOD_NOREPEAT, key);
  Wh_Log(L"RegisterHotKey id=%u: modifiers=0x%X, vk=0x%X, result=%d, error=%lu", id, modifiers, key, ok,
         ok ? 0 : GetLastError());
  return ok != FALSE;
}

void RegisterHotkeys(HWND hwnd) {
  auto registerNumbered = [&](UINT base, UINT modifiers) {
    if (!modifiers) return;
    for (int i = 1; i <= g_numberedDesktopShortcuts; ++i) {
      RegisterHotkey(hwnd, base + i - 1, modifiers, '0' + i);
    }
  };
  if (g_enableMoveWindow) registerNumbered(HK_MOVE_BASE, g_moveModifiers);
  if (g_enableSwitchDesktop) registerNumbered(HK_SWITCH_BASE, g_switchModifiers);
  if (g_enablePrevNextDesktop) {
    RegisterHotkey(hwnd, HK_PREV, g_utilityModifiers, g_prevDesktopKey);
    RegisterHotkey(hwnd, HK_NEXT, g_utilityModifiers, g_nextDesktopKey);
    RegisterHotkey(hwnd, HK_LAST, g_utilityModifiers, g_lastDesktopKey);
  }
  if (g_enableMoveWindow && g_moveModifiers) {
    if (g_enablePrevNextDesktop && g_moveModifiers == g_utilityModifiers) {
      Wh_Log(L"Move Previous/Next/Last shortcuts are disabled because move and utility modifiers match");
    } else {
      RegisterHotkey(hwnd, HK_MOVE_PREV, g_moveModifiers, g_prevDesktopKey);
      RegisterHotkey(hwnd, HK_MOVE_NEXT, g_moveModifiers, g_nextDesktopKey);
      RegisterHotkey(hwnd, HK_MOVE_LAST, g_moveModifiers, g_lastDesktopKey);
    }
  }
  g_splitPinKeys = false;
  if (g_enablePinWindow) {
    RegisterHotkey(hwnd, HK_PIN, g_utilityModifiers, g_pinKey);
    // Keep Pin as a toggle unless Unpin was successfully registered.
    g_splitPinKeys = RegisterHotkey(hwnd, HK_UNPIN, g_utilityModifiers, g_unpinKey);
    if (g_utilityModifiers && g_unpinKey && !g_splitPinKeys) {
      Wh_Log(L"RegisterHotKey UNPIN failed; PIN keeps toggle behavior");
    }
  }
  if (g_desktopManagementHotkeysAvailable) {
    RegisterHotkey(hwnd, HK_CREATE, g_switchModifiers, g_createDesktopKey);
    RegisterHotkey(hwnd, HK_REMOVE, g_switchModifiers, g_removeDesktopKey);
    if (g_enableMoveWindow && g_moveModifiers && g_moveModifiers != g_switchModifiers) {
      RegisterHotkey(hwnd, HK_CREATE_AND_MOVE, g_moveModifiers, g_createDesktopKey);
      RegisterHotkey(hwnd, HK_REMOVE_AND_MOVE, g_moveModifiers, g_removeDesktopKey);
    }
  } else if (g_createDesktopKey || g_removeDesktopKey) {
    Wh_Log(L"Create and remove hotkeys are unavailable for the selected Windows interface layout");
  }
}

void UnregisterHotkeys(HWND hwnd) {
  for (UINT id = HK_MOVE_BASE; id <= HK_REMOVE_AND_MOVE; ++id) UnregisterHotKey(hwnd, id);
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
    if (MoveActiveWindowToDesktopNum(desktopNum, movedHwnd) && g_followMovedWindow) {
      GoToDesktopNum(desktopNum, movedHwnd);
    }
  } else if (hotkeyId >= HK_SWITCH_BASE && hotkeyId < HK_SWITCH_BASE + 9) {
    GoToDesktopNum(hotkeyId - HK_SWITCH_BASE + 1);
  } else if (hotkeyId == HK_MOVE_PREV || hotkeyId == HK_MOVE_NEXT) {
    HWND movedHwnd = GetForegroundWindow();
    int targetDesktopNum = 0;
    if (MoveActiveWindowByOffset(hotkeyId == HK_MOVE_PREV ? -1 : 1, &targetDesktopNum, movedHwnd) &&
        g_followMovedWindow && targetDesktopNum > 0) {
      GoToDesktopNum(targetDesktopNum, movedHwnd);
    }
  } else if (hotkeyId == HK_PREV) {
    SwitchToPreviousDesktop();
  } else if (hotkeyId == HK_NEXT) {
    SwitchToNextDesktop();
  } else if (hotkeyId == HK_LAST) {
    SwitchToLastDesktop();
  } else if (hotkeyId >= HK_CREATE && hotkeyId <= HK_REMOVE_AND_MOVE) {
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
      InitializeAPIAndSyncTracking();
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
  WNDCLASSEXW wc{.cbSize = sizeof(wc), .lpfnWndProc = HotkeyWindowProc, .hInstance = module,
                 .lpszClassName = kHotkeyWindowClassName};
  bool classRegistered = RegisterClassExW(&wc) != FALSE;
  HWND hwnd = classRegistered
                  ? CreateWindowExW(0, kHotkeyWindowClassName, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, module,
                                    nullptr)
                  : nullptr;
  if (!hwnd) {
    Wh_Log(L"Failed to create hotkey message window: %lu", GetLastError());
    if (classRegistered) UnregisterClassW(kHotkeyWindowClassName, module);
    CoUninitialize();
    g_hotkeyThreadRunning = false;
    return 0;
  }
  g_hMsgWnd = hwnd;
  HWINEVENTHOOK foregroundHook = nullptr;
  if (g_hotkeyThreadRunning) {
    foregroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                     ForegroundWinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!foregroundHook) Wh_Log(L"Failed to install foreground WinEvent hook");
    if (g_settingsReloadPending.exchange(false)) LoadSettings();
    RegisterHotkeys(hwnd);
    Wh_Log(L"Hotkey thread ready");
    InitializeAPIAndSyncTracking();
  }
  MSG msg;
  while (g_hotkeyThreadRunning && GetMessage(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  g_hMsgWnd = nullptr;
  UnregisterHotkeys(hwnd);
  if (foregroundHook) UnhookWinEvent(foregroundHook);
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

// Windhawk Tool Mod Entry Points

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
  if (HWND hwnd = g_hMsgWnd.load()) PostMessage(hwnd, WM_QUIT, 0, 0);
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
  g_settingsReloadPending = true;
  if (HWND hwnd = g_hMsgWnd.load(); hwnd && g_settingsReloadPending.exchange(false)) {
    PostMessage(hwnd, WM_APP_SETTINGS_CHANGED, 0, 0);
  }
}
// Explorer: lock for desktop reordering
// Explorer's MoveDesktop rebuilds its desktop list without its desktop lock
// (CVirtualDesktopLock), which CreateDesktop and RemoveDesktop take
// exclusively and Windows' "desktop moved" handlers take shared while they
// read that list on pool threads. A handler still reading the old list crashes
// Explorer. In Explorer, the mod runs MoveDesktop under that lock. Its
// notifications are queued to the pool, so nothing it calls waits for the lock.

bool g_isExplorer;

namespace movelock {

using MoveDesktop_t = HRESULT(STDMETHODCALLTYPE*)(void*, void*, void*, void*);
using LoadLibraryExW_t = decltype(&LoadLibraryExW);

void* g_moveDesktop;
MoveDesktop_t g_moveDesktopOriginal;
void* g_acquireExclusive;
void* g_lockVtable;
std::atomic<size_t> g_lockOffset;  // the manager's field holding its lock; 0 until found
bool g_hooked;
SRWLOCK g_stateLock = SRWLOCK_INIT;
HANDLE g_readyEvent;
HANDLE g_activeEvent;
HANDLE g_ownerMutex;
LoadLibraryExW_t g_loadLibraryExWOriginal;
std::atomic_bool g_twinuiLoaded;
std::atomic_bool g_stopping;

bool IsReadable(const void* address) {
  MEMORY_BASIC_INFORMATION info;
  return VirtualQuery(address, &info, sizeof(info)) && info.State == MEM_COMMIT &&
         !(info.Protect & (PAGE_NOACCESS | PAGE_GUARD)) &&
         (const BYTE*)address + sizeof(void*) <= (const BYTE*)info.BaseAddress + info.RegionSize;
}

// The manager keeps its lock in one field; find it by the lock's vtable.
size_t FindLockOffset(BYTE* manager) {
  for (size_t offset = sizeof(void*); offset < 0x400; offset += sizeof(void*)) {
    if (!IsReadable(manager + offset)) break;
    void* field = *(void**)(manager + offset);
    if (field && !((ULONG_PTR)field % alignof(void*)) && IsReadable(field) && *(void**)field == g_lockVtable) {
      return offset;
    }
  }
  return 0;
}

// CVirtualDesktopLock::AcquireExclusive returns its lock holder by value.
// x64 passes (this, holder) in (rcx, rdx); ARM64 passes (x0, x1) because the
// return type is non-trivial.
void AcquireExclusive(void* lock, void** holder) {
  reinterpret_cast<void* (*)(void*, void**)>(g_acquireExclusive)(lock, holder);
}

bool IsReorderOwnerAlive() {
  if (!g_ownerMutex) return false;
  DWORD result = WaitForSingleObject(g_ownerMutex, 0);
  if (result == WAIT_TIMEOUT) return true;
  if (result == WAIT_OBJECT_0 || result == WAIT_ABANDONED) ReleaseMutex(g_ownerMutex);
  return false;
}

// All four argument registers pass through, whatever the build's signature.
HRESULT STDMETHODCALLTYPE MoveDesktop_Hook(void* self, void* a, void* b, void* c) {
  // Only take the lock for the mod's own reorder; other callers pass through.
  if (!g_activeEvent || WaitForSingleObject(g_activeEvent, 0) != WAIT_OBJECT_0) {
    return g_moveDesktopOriginal(self, a, b, c);
  }
  if (!IsReorderOwnerAlive()) {
    Wh_Log(L"Desktop reorder fix: owner gone; clearing active");
    AcquireSRWLockExclusive(&g_stateLock);
    if (g_activeEvent) ResetEvent(g_activeEvent);
    ReleaseSRWLockExclusive(&g_stateLock);
    return g_moveDesktopOriginal(self, a, b, c);
  }
  size_t offset = g_lockOffset;
  if (!offset) {
    offset = FindLockOffset((BYTE*)self);
    if (offset) {
      g_lockOffset = offset;
      Wh_Log(L"Desktop reorder fix: lock at +0x%zx", offset);
    } else {
      Wh_Log(L"Desktop reorder fix: lock not found; reordering aborted");
      AcquireSRWLockExclusive(&g_stateLock);
      if (g_readyEvent) ResetEvent(g_readyEvent);
      ReleaseSRWLockExclusive(&g_stateLock);
      return kReorderLockUnavailable;
    }
  }
  void* lock = offset ? *(void**)((BYTE*)self + offset) : nullptr;
  if (!lock || *(void**)lock != g_lockVtable) {
    Wh_Log(L"Desktop reorder fix: lock invalid; reordering aborted");
    g_lockOffset = 0;
    AcquireSRWLockExclusive(&g_stateLock);
    if (g_readyEvent) ResetEvent(g_readyEvent);
    ReleaseSRWLockExclusive(&g_stateLock);
    return kReorderLockUnavailable;
  }
  void* holder[2] = {};  // its first field is the SRWLOCK it holds
  AcquireExclusive(lock, holder);
  HRESULT hr = g_moveDesktopOriginal(self, a, b, c);
  if (holder[0]) ReleaseSRWLockExclusive((SRWLOCK*)holder[0]);
  return hr;
}

// Finds MoveDesktop and the lock once; false if this build doesn't have them.
bool Find() {
#if defined(_WIN64)
  static bool found = false;
  if (found) return true;
  HMODULE module = GetModuleHandleW(L"twinui.pcshell.dll");
  if (!module) return false;  // wait until Explorer loads the desktop manager
  // twinui.pcshell.dll
  WindhawkUtils::SYMBOL_HOOK twinuiPcshellSymbolHooks[] = {
      {{L"public: virtual long __cdecl CVirtualDesktopManager::MoveDesktop(struct IVirtualDesktop *,unsigned int)",
        L"public: virtual long __cdecl CVirtualDesktopManager::MoveDesktop(struct IVirtualDesktop *,struct HMONITOR__ *,unsigned int)"},
       &g_moveDesktop, nullptr, true},
      {{L"public: virtual class Microsoft::WRL::Wrappers::Details::SyncLockExclusive __cdecl "
        L"CVirtualDesktopLock::AcquireExclusive(void)"},
       &g_acquireExclusive, nullptr, true},
      {{L"const CVirtualDesktopLock::`vftable'"}, &g_lockVtable, nullptr, true},
  };
  if (!WindhawkUtils::HookSymbols(module, twinuiPcshellSymbolHooks, ARRAYSIZE(twinuiPcshellSymbolHooks)) ||
      !g_moveDesktop || !g_acquireExclusive || !g_lockVtable) {
    Wh_Log(L"Desktop reorder fix: symbols not found (move %p, lock %p, vtable %p)", g_moveDesktop,
           g_acquireExclusive, g_lockVtable);
    return false;
  }
  found = true;
  return true;
#else
  return false;  // 32-bit member functions take `this` differently
#endif
}

bool ApplyStateLocked() {
  if (g_stopping) {
    if (g_readyEvent) ResetEvent(g_readyEvent);
    return false;
  }
  const bool wasHooked = g_hooked;
  if (!g_hooked && Find()) {
    if (Wh_SetFunctionHook(g_moveDesktop, (void*)MoveDesktop_Hook, (void**)&g_moveDesktopOriginal)) {
      g_hooked = true;
    } else {
      Wh_Log(L"Desktop reorder fix: Wh_SetFunctionHook failed");
    }
  }
  if (g_hooked) {
    if (Wh_ApplyHookOperations()) {
      if (!wasHooked) Wh_Log(L"Desktop reorder fix: on");
      if (g_readyEvent) SetEvent(g_readyEvent);
      return true;
    }
    Wh_Log(L"Desktop reorder fix: Wh_ApplyHookOperations failed");
    Wh_RemoveFunctionHook(g_moveDesktop);
    Wh_ApplyHookOperations();
    g_hooked = false;
  }
  if (g_readyEvent) ResetEvent(g_readyEvent);
  return false;
}

void UpdateAndApply() {
  AcquireSRWLockExclusive(&g_stateLock);
  ApplyStateLocked();
  ReleaseSRWLockExclusive(&g_stateLock);
}

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
  HMODULE module = g_loadLibraryExWOriginal(lpLibFileName, hFile, dwFlags);
  if (module && !g_stopping && GetModuleHandleW(L"twinui.pcshell.dll") == module &&
      !g_twinuiLoaded.exchange(true)) {
    Wh_Log(L"Desktop reorder fix: twinui.pcshell.dll loaded");
    UpdateAndApply();
  }
  return module;
}

void Stop() {
  g_stopping = true;
  AcquireSRWLockExclusive(&g_stateLock);
  if (g_readyEvent) ResetEvent(g_readyEvent);
  ReleaseSRWLockExclusive(&g_stateLock);
}

void Uninit() {
  AcquireSRWLockExclusive(&g_stateLock);
  if (g_readyEvent) {
    CloseHandle(g_readyEvent);
    g_readyEvent = nullptr;
  }
  if (g_activeEvent) {
    CloseHandle(g_activeEvent);
    g_activeEvent = nullptr;
  }
  if (g_ownerMutex) {
    CloseHandle(g_ownerMutex);
    g_ownerMutex = nullptr;
  }
  ReleaseSRWLockExclusive(&g_stateLock);
}

bool Init() {
  wchar_t name[64];
  FormatReorderEventName(GetCurrentProcessId(), name, ARRAYSIZE(name));
  g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, name);
  if (!g_readyEvent) Wh_Log(L"Desktop reorder fix: CreateEvent failed: %lu", GetLastError());
  FormatReorderActiveEventName(GetCurrentProcessId(), name, ARRAYSIZE(name));
  g_activeEvent = CreateEventW(nullptr, TRUE, FALSE, name);
  if (!g_activeEvent) Wh_Log(L"Desktop reorder fix: CreateEvent failed: %lu", GetLastError());
  FormatReorderOwnerName(GetCurrentProcessId(), name, ARRAYSIZE(name));
  g_ownerMutex = CreateMutexW(nullptr, FALSE, name);
  if (!g_ownerMutex) Wh_Log(L"Desktop reorder fix: CreateMutex failed: %lu", GetLastError());
  if (GetModuleHandleW(L"twinui.pcshell.dll")) return true;
  HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
  auto loadLibraryExW = kernelBase ? (LoadLibraryExW_t)GetProcAddress(kernelBase, "LoadLibraryExW") : nullptr;
  if (!loadLibraryExW ||
      !WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook, &g_loadLibraryExWOriginal)) {
    Wh_Log(L"Desktop reorder fix: failed to hook LoadLibraryExW");
    Stop();
    Uninit();
    return false;
  }
  return true;
}

void AfterInit() {
  if (GetModuleHandleW(L"twinui.pcshell.dll") && !g_twinuiLoaded.exchange(true)) UpdateAndApply();
}

}  // namespace movelock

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
  if (!length || length >= ARRAYSIZE(hostPath)) {
    return FALSE;
  }
  const WCHAR* name = wcsrchr(hostPath, L'\\');
  name = name ? name + 1 : hostPath;
  g_isExplorer = _wcsicmp(name, L"explorer.exe") == 0;
  if (g_isExplorer) {
#if !defined(_WIN64)
    return FALSE;
#endif
    LoadSettings();
    if (!g_desktopManagementHotkeysAvailable || CurrentLayout().reorderDesktopIndex < 0) {
      return FALSE;
    }
    return movelock::Init();
  }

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
  if (g_isExplorer) {
    movelock::AfterInit();
    return;
  }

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
  if (g_isExplorer) {
    movelock::UpdateAndApply();
    return;
  }

  if (g_isToolModProcessLauncher) {
    return;
  }

  WhTool_ModSettingsChanged();
}

void Wh_ModBeforeUninit() {
  if (g_isExplorer) {
    movelock::Stop();
  }
}

void Wh_ModUninit() {
  if (g_isExplorer) {
    movelock::Uninit();
    return;
  }

  if (g_isToolModProcessLauncher) {
    return;
  }

  WhTool_ModUninit();
  ExitProcess(0);
}
