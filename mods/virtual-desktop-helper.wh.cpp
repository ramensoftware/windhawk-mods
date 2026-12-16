// ==WindhawkMod==
// @id              virtual-desktop-helper
// @name            Virtual Desktop Helper
// @description     Switch virtual desktops, move windows between desktops, and pin windows with customizable hotkeys
// @version         2.6.0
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

A comprehensive virtual desktop management tool for Windows 10/11.

Based on VD.ahk by FuPeiJiang.

## Features

### Virtual Desktop Management
- **Quick Switch**: Jump directly to any desktop (1-9) with a single hotkey
- **Move Windows**: Send the active window to any desktop instantly
- **Move Window to Previous/Next Desktop**: Send the active window one desktop left or right, cycling within Maximum Desktops
- **Previous Desktop**: Switch to the previous desktop by index, cycling within Maximum Desktops
- **Next Desktop**: Switch to the next desktop by index, cycling within Maximum Desktops
- **Last-used Desktop**: Return to the desktop you were using immediately before the current one
- **Pin Windows**: Pin/unpin windows to appear on all desktops, with optional separate pin and unpin hotkeys

## Default Hotkeys

| Action | Default Hotkey |
|--------|----------------|
| Switch to desktop 1-9 | `Alt + 1-9` |
| Move window to desktop 1-9 | `Alt + Shift + 1-9` |
| Move window to previous/next desktop | (unassigned by default) |
| Switch to previous desktop by index | `Alt + Z` (configurable modifier) |
| Switch to next desktop by index | `Alt + X` (configurable modifier) |
| Switch to last-used desktop | `Alt + Q` (configurable modifier) |
| Pin/unpin window (pin only when an unpin key is set) | `Alt + P` (configurable modifier) |

Note: The modifier for all hotkey groups can be freely configured using any combination of Alt, Ctrl, Shift, and Win keys. Previous/next desktop switching and window-move cycling are limited by the "Maximum Desktops" setting. If the current desktop is beyond that limit, Next goes to desktop 1 and Previous goes to the last desktop in the configured range.

**⚠️ Win key note:** Win+number combinations are used by the Windows taskbar and may conflict with numbered desktop hotkeys. Choose another modifier if needed.

## Customization

Settings are organized by feature. Each feature has an **Enable** toggle and its associated key configuration.

### Hotkey Groups

- **[Switch Desktop]** - Alt+1-9 to switch desktops
- **[Move Window]** - Alt+Shift+1-9 to move windows between desktops; optional previous/next move keys (unassigned by default)
- **[Previous/Next/Last-used Desktop]** - Previous/next by index and last-used desktop toggle (Alt+Z, Alt+X, Alt+Q by default)
- **[Pin Window]** - Pin/unpin windows to all desktops (Alt+P by default); set an unpin key to split the toggle into separate pin and unpin keys

### Key Binding Format

The Previous, Next, Last-used, Pin, Unpin, and window-move key fields accept a single character or a supported special key. **Leave an individual key field blank to disable only that hotkey.**

**Letters & Numbers:** A-Z, 0-9  
**Special Characters:**
- `` ` `` (backtick), `~` (tilde)
- `-` (minus), `=` (equals)
- `[`, `]`, `\` (backslash)
- `;` (semicolon), `'` (quote)
- `,` (comma), `.` (period), `/` (slash)
- **Shifted-symbol aliases:** `!@#$%^&*()_+{}|:"<>?` are accepted as aliases for their underlying physical keys; they do not add Shift automatically.

**Special Keys:** Type the name: `Tab`, `Space`, `Enter`, `Left`, `Right`, `Up`, `Down`

**Examples:**
- Enter `F` → binds to Alt+F
- Enter `~` → binds to Alt+` (backtick)
- Enter `!` → binds to Alt+1; include `shift` in the modifier if you want Alt+Shift+1
- Enter `Tab` → binds to Alt+Tab
- Leave `Last-used Desktop Key` blank → disables Alt+Q while keeping Previous/Next enabled

### Pin and Unpin

By default `Alt+P` toggles the active window between pinned and unpinned. If you set **Unpin Key**, the two keys stop toggling: **Pin Key** only pins and **Unpin Key** only unpins, so pressing a key twice has no additional effect. Leave **Unpin Key** blank to keep the toggle behavior. If the unpin hotkey cannot be registered (for example, because it is the same key as Pin or another program already uses that combination), **Pin Key** keeps toggling so windows can still be unpinned.

### Desktop Switching Animation

On Windows 11 24H2/25H2, desktop switches made by this mod use the slide animation when **Animate Desktop Switch** is enabled (the default). The mod follows the Windows **Animation effects** setting: when animation effects are turned off in Settings, switching is instant. On other Windows versions, switching is always instant.

## Windows Version Support

Select your Windows version in settings for correct functionality:
- Windows 10 (Build < 20348)
- Windows 10 (Build 20348 - 21999)
- Windows 11 (Build 22000 - 22482)
- Windows 11 (Build 22621/22631 before .3085)
- Windows 11 (Build 22621/22631 from .3085 / current 23H2)
- Windows 11 (Build 26100+ / 24H2/25H2)

The mod reads the real Windows build and logs a warning when the selected entry does not match it. The setting is not changed automatically.

## Credits

Changes in v2.6.0 contributed by [Anqarium](https://github.com/Anqarium) (Desktop Window Keys).

Changes in v2.5.0 contributed by [Meteoni](https://github.com/meteoni).

## See Also

- [Tiling Helper](https://windhawk.net/mods/tiling-helper) - Tiling window management

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- WindowsVersion: win11_26100
  $name: Windows Version
  $description: Select your Windows version for correct COM interface IDs. Run "winver" to check your build number. The mod logs a warning if this does not match the detected build.
  $options:
    - win10_old: Windows 10 (Build < 20348)
    - win10_20348: Windows 10 (Build 20348 - 21999)
    - win11_22000: Windows 11 (Build 22000 - 22482)
    - win11_22621: Windows 11 (Build 22621/22631 before .3085)
    - win11_22631_3085: Windows 11 (Build 22621/22631 from .3085 / current 23H2)
    - win11_26100: Windows 11 (Build 26100+ / 24H2/25H2)

- EnableSwitchDesktop: true
  $name: '[Switch Desktop] Enable'
  $description: Enable Alt+1-9 (or chosen modifier) to switch desktops

- SwitchDesktopModifier: alt
  $name: '[Switch Desktop] Modifier'
  $description: 'Modifier keys for switching to desktop (combined with number keys 1-9). Combine with +: alt, ctrl, shift, win. Examples: alt, ctrl+shift, win+alt'

- EnableMoveWindow: true
  $name: '[Move Window] Enable'
  $description: Enable Alt+Shift+1-9 (or chosen modifier) to move windows between desktops, plus the Move to Previous/Next Desktop keys

- MoveWindowModifier: alt+shift
  $name: '[Move Window] Modifier'
  $description: 'Modifier keys for moving the active window to a desktop by number (1-9) and for the Move to Previous/Next Desktop keys. Combine with +: alt, ctrl, shift, win. Examples: alt+shift, ctrl+alt, win+shift'

- MovePrevDesktopKey: ""
  $name: '[Move Window] Move to Previous Desktop Key'
  $description: 'Key to move the active window to the previous desktop by index, wrapping around. Combined with the Move Window modifier. Leave blank to disable this hotkey. Examples: Left, [, Z'

- MoveNextDesktopKey: ""
  $name: '[Move Window] Move to Next Desktop Key'
  $description: 'Key to move the active window to the next desktop by index, wrapping around. Combined with the Move Window modifier. Leave blank to disable this hotkey. Examples: Right, ], X'

- FollowMovedWindow: false
  $name: Follow Moved Window
  $description: Automatically switch to the target desktop after moving a window

- MaxDesktops: 9
  $name: Maximum Desktops
  $description: Maximum number of desktops used by numbered hotkeys and previous/next desktop switching or window-move cycling (1-9). If the current desktop is beyond this range, Next goes to desktop 1 and Previous to the last desktop in the range.

- AnimateDesktopSwitch: true
  $name: Animate Desktop Switch
  $description: 'Use the slide animation when switching desktops (Windows 11 24H2/25H2). Ignored when Windows animation effects are turned off.'

- EnablePrevNextDesktop: true
  $name: '[Previous/Next/Last-used Desktop] Enable'
  $description: Enable previous/next-by-index hotkeys and the last-used desktop toggle

- UtilityModifier: alt
  $name: '[Previous/Next/Last-used Desktop] Modifier'
  $description: 'Modifier keys for previous/next/last-used desktop hotkeys. Combine with +: alt, ctrl, shift, win. Examples: alt, ctrl+shift, win'

- PrevDesktopKey: "Z"
  $name: '[Previous/Next/Last-used Desktop] Previous Desktop Key'
  $description: 'Key to switch to the previous desktop by index (wraps around). Leave blank to disable this hotkey. Examples: Z, A, <, ,, Tab'

- NextDesktopKey: "X"
  $name: '[Previous/Next/Last-used Desktop] Next Desktop Key'
  $description: 'Key to switch to the next desktop by index (wraps around). Leave blank to disable this hotkey. Examples: X, E, N, Z, @, ], Enter'

- LastDesktopKey: "Q"
  $name: '[Previous/Next/Last-used Desktop] Last-used Desktop Key'
  $description: 'Key to return to the desktop used immediately before the current one. Leave blank to disable this hotkey. Examples: Q, F, ~, !, [, Tab, Space'

- EnablePinWindow: true
  $name: '[Pin Window] Enable'
  $description: Enable hotkey to pin/unpin windows to all desktops

- PinKey: "P"
  $name: '[Pin Window] Key'
  $description: 'Key to pin/unpin the active window to all desktops, using the Previous/Next/Last-used Desktop modifier. When Unpin Key is set, this key only pins; if that unpin hotkey cannot be registered, this key keeps toggling. Leave blank to disable this hotkey. Examples: P, W, #, ;, \'

- UnpinKey: ""
  $name: '[Pin Window] Unpin Key'
  $description: 'Key to unpin the active window from all desktops, using the Previous/Next/Last-used Desktop modifier. Leave blank to keep the Pin key as a pin/unpin toggle. When set, the Pin key only pins and this key only unpins. Examples: O, U, Down'

*/
// ==/WindhawkModSettings==

#include <initguid.h>
#include <objbase.h>
#include <objectarray.h>
#include <oleacc.h>
#include <shobjidl.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <atomic>
#include <cwctype>
#include <string>
#include <unordered_map>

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
};

static const VersionIIDs g_versionIIDs[] = {
    // [0] Windows 10 (Build < 20348)
    // IVirtualDesktopManagerInternal: {F31574D6-B682-4CDC-BD56-1827860ABEC6}
    // IVirtualDesktop: {FF72FFDD-BE7E-43FC-9C03-AD81681E88E4}
    {{0xF31574D6, 0xB682, 0x4CDC, {0xBD, 0x56, 0x18, 0x27, 0x86, 0x0A, 0xBE, 0xC6}},
     {0xFF72FFDD, 0xBE7E, 0x43FC, {0x9C, 0x03, 0xAD, 0x81, 0x68, 0x1E, 0x88, 0xE4}},
     false, -1},

    // [1] Windows 10 (Build 20348 - 21999)
    // IVirtualDesktopManagerInternal: {094AFE11-44F2-4BA0-976F-29A97E263EE0}
    // IVirtualDesktop: {62FDF88B-11CA-4AFB-8BD8-2296DFAE49E2}
    {{0x094AFE11, 0x44F2, 0x4BA0, {0x97, 0x6F, 0x29, 0xA9, 0x7E, 0x26, 0x3E, 0xE0}},
     {0x62FDF88B, 0x11CA, 0x4AFB, {0x8B, 0xD8, 0x22, 0x96, 0xDF, 0xAE, 0x49, 0xE2}},
     true, -1},

    // [2] Windows 11 (Build 22000 - 22482)
    // IVirtualDesktopManagerInternal: {B2F925B9-5A0F-4D2E-9F4D-2B1507593C10}
    // IVirtualDesktop: {536D3495-B208-4CC9-AE26-DE8111275BF8}
    {{0xB2F925B9, 0x5A0F, 0x4D2E, {0x9F, 0x4D, 0x2B, 0x15, 0x07, 0x59, 0x3C, 0x10}},
     {0x536D3495, 0xB208, 0x4CC9, {0xAE, 0x26, 0xDE, 0x81, 0x11, 0x27, 0x5B, 0xF8}},
     true, -1},

    // [3] Windows 11 (Build 22621/22631 before .3085)
    // IVirtualDesktopManagerInternal: {A3175F2D-239C-4BD2-8AA0-EEBA8B0B138E}
    // IVirtualDesktop: {3F07F4BE-B107-441A-AF0F-39D82529072C}
    {{0xA3175F2D, 0x239C, 0x4BD2, {0x8A, 0xA0, 0xEE, 0xBA, 0x8B, 0x0B, 0x13, 0x8E}},
     {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}},
     false, -1},

    // [4] Windows 11 (Build 26100+ / 24H2/25H2)
    // IVirtualDesktopManagerInternal: {53F5CA0B-158F-4124-900C-057158060B27}
    // IVirtualDesktop: {3F07F4BE-B107-441A-AF0F-39D82529072C} (same as 22621)
    {{0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}},
     {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}},
     false, 22},

    // [5] Windows 11 (Build 22621/22631 from .3085 / current 23H2)
    // Shares the 24H2 IIDs. The animated switch would be slot 21, but that was
    // never verified on a real 23H2 machine, so plain SwitchDesktop is used.
    {{0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}},
     {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}},
     false, -1},
};

// Default to Windows 11 24H2 (index 4)
static int g_windowsVersionIndex = 4;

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
static bool g_followMovedWindow = false;
static bool g_animateDesktopSwitch = true;
static int g_maxDesktops = 9;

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
enum HotkeyIds {
  HK_MOVE_BASE = 1,
  HK_SWITCH_BASE = 10,
  HK_LAST = 19,
  HK_PIN = 20,
  HK_NEXT = 21,
  HK_PREV = 22,
  HK_MOVE_PREV = 23,
  HK_MOVE_NEXT = 24,
  HK_UNPIN = 25
};

static UINT g_prevDesktopKey = 'Z';
static UINT g_nextDesktopKey = 'X';
static UINT g_lastDesktopKey = 'Q';
static UINT g_pinKey = 'P';
static UINT g_unpinKey = 0;
static bool g_splitPinKeys = false;
static UINT g_movePrevDesktopKey = 0;
static UINT g_moveNextDesktopKey = 0;

static bool g_enableSwitchDesktop = true;
static bool g_enableMoveWindow = true;
static bool g_enablePrevNextDesktop = true;
static bool g_enablePinWindow = true;

// Per-desktop state: tracks last focused window for each virtual desktop
// Hash function for GUID to use in unordered_map
// Combines 4 uint32_t values using a standard hash combining technique (golden ratio based)
struct GuidHash {
  size_t operator()(const GUID& guid) const {
    const uint32_t* data = reinterpret_cast<const uint32_t*>(&guid);
    size_t hash = 0;
    for (int i = 0; i < 4; ++i) {  // GUID is 16 bytes = 4 x uint32_t
      // 0x9e3779b9 is the golden ratio constant for hash combining
      hash ^= std::hash<uint32_t>{}(data[i]) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
    }
    return hash;
  }
};

struct GuidEqual {
  bool operator()(const GUID& a, const GUID& b) const { return IsEqualGUID(a, b); }
};

static std::unordered_map<GUID, HWND, GuidHash, GuidEqual> g_desktopFocusMap;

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
  PCWSTR rawValue = Wh_GetStringSetting(name);
  std::wstring value = rawValue ? rawValue : L"";
  if (rawValue) Wh_FreeStringSetting(rawValue);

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
      {L"win11_22621", 3},     {L"win11_22631_3085", 5}, {L"win11_26100", 4}};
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

// Best-effort mapping from the real build to the version entry. The 22621/22631
// entries are distinguished by the .3085 update, which is the UBR value.
int GetRecommendedWindowsVersionIndex(DWORD build) {
  if (build < 20348) return 0;
  if (build < 22000) return 1;
  if (build < 22621) return 2;
  if (build < 26100) return GetWindowsUpdateBuildRevision() >= 3085 ? 5 : 3;
  return 4;
}
UINT ReadModifierSetting(PCWSTR name, UINT defaultVal) {
  std::wstring value = ReadTrimmedStringSetting(name);
  UINT result = ParseModifiers(value.c_str());
  Wh_Log(L"ReadModifierSetting: name=%s, value=\"%s\", parsed=0x%X, default=0x%X, using=0x%X",
         name, value.c_str(), result, defaultVal, result ? result : defaultVal);
  return result ? result : defaultVal;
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

void LoadSettings() {
  // Windows version
  PCWSTR version = Wh_GetStringSetting(L"WindowsVersion");
  g_windowsVersionIndex = ParseWindowsVersion(version);
  Wh_FreeStringSetting(version);

  DWORD build = GetWindowsBuild();
  int recommendedVersionIndex = GetRecommendedWindowsVersionIndex(build);
  Wh_Log(L"LoadSettings: windowsBuild=%lu, selectedVersionIndex=%d, recommendedVersionIndex=%d", build,
         g_windowsVersionIndex, recommendedVersionIndex);
  if (build && recommendedVersionIndex != g_windowsVersionIndex) {
    Wh_Log(L"Windows version setting index %d does not match build %lu; recommended index is %d",
           g_windowsVersionIndex, build, recommendedVersionIndex);
  }
  if (build >= 27000) {
    Wh_Log(L"Build %lu is newer than the verified 26100-26999 range; the selected interface set may be outdated",
           build);
  }

  // Modifier keys
  g_moveModifiers = ReadModifierSetting(L"MoveWindowModifier", MOD_ALT | MOD_SHIFT);
  g_switchModifiers = ReadModifierSetting(L"SwitchDesktopModifier", MOD_ALT);
  g_utilityModifiers = ReadModifierSetting(L"UtilityModifier", MOD_ALT);

  Wh_Log(L"LoadSettings: moveModifiers=0x%X, switchModifiers=0x%X, utilityModifiers=0x%X",
         g_moveModifiers, g_switchModifiers, g_utilityModifiers);

  g_followMovedWindow = Wh_GetIntSetting(L"FollowMovedWindow") != 0;
  // New in 2.6.0. A value missing from an older configuration means the
  // default (on); Wh_GetIntSetting cannot distinguish that from an explicit 0.
  WindhawkUtils::StringSetting animateSetting(Wh_GetStringSetting(L"AnimateDesktopSwitch"));
  g_animateDesktopSwitch = !animateSetting.get()[0] || wcscmp(animateSetting, L"0") != 0;
  g_maxDesktops = Wh_GetIntSetting(L"MaxDesktops");
  if (g_maxDesktops < 1 || g_maxDesktops > 9) g_maxDesktops = 9;

  // Enable/disable toggles
  g_enableSwitchDesktop = Wh_GetIntSetting(L"EnableSwitchDesktop") != 0;
  g_enableMoveWindow = Wh_GetIntSetting(L"EnableMoveWindow") != 0;
  g_enablePrevNextDesktop = Wh_GetIntSetting(L"EnablePrevNextDesktop") != 0;
  g_enablePinWindow = Wh_GetIntSetting(L"EnablePinWindow") != 0;
  // A blank individual key disables that hotkey without disabling the whole group.
  g_movePrevDesktopKey = ReadHotkeySetting(L"MovePrevDesktopKey");
  g_moveNextDesktopKey = ReadHotkeySetting(L"MoveNextDesktopKey");
  g_prevDesktopKey = ReadHotkeySetting(L"PrevDesktopKey");
  g_nextDesktopKey = ReadHotkeySetting(L"NextDesktopKey");
  g_lastDesktopKey = ReadHotkeySetting(L"LastDesktopKey");
  g_pinKey = ReadHotkeySetting(L"PinKey");
  g_unpinKey = ReadHotkeySetting(L"UnpinKey");
  // Requested split mode; RegisterHotkeys confirms that the unpin hotkey was
  // actually registered and falls back to toggle behavior otherwise.
  g_splitPinKeys = g_unpinKey != 0;

  Wh_Log(L"LoadSettings: animateDesktopSwitch=%d, splitPinKeys=%d", g_animateDesktopSwitch, g_splitPinKeys);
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
//   4 = MoveViewToDesktop, 6 = GetCurrentDesktop, 7 = GetDesktops, 9 = SwitchDesktop
//=============================================================================

static const int VTABLE_MOVE_VIEW_TO_DESKTOP = 4;
static const int VTABLE_GET_CURRENT_DESKTOP = 6;
static const int VTABLE_GET_DESKTOPS = 7;
static const int VTABLE_SWITCH_DESKTOP = 9;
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
  if (!g_animateDesktopSwitch) return VTABLE_SWITCH_DESKTOP;

  int index = g_versionIIDs[g_windowsVersionIndex].switchWithAnimationIndex;
  if (index < 0) return VTABLE_SWITCH_DESKTOP;

  // Slot 22 is only valid on 26100-26999. On other builds it is a different
  // method, and calling it with these arguments can corrupt memory.
  if (index == VTABLE_SWITCH_DESKTOP_WITH_ANIMATION_24H2) {
    DWORD build = GetWindowsBuild();
    if (build < 26100 || build >= 27000) {
      Wh_Log(L"Animated switch slot is for build 26100-26999 but this is %lu; using plain switch", build);
      return VTABLE_SWITCH_DESKTOP;
    }
  }

  if (!IsSystemAnimationEnabled()) return VTABLE_SWITCH_DESKTOP;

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
  HRESULT hr = CallManagerInternal(VTABLE_GET_DESKTOPS, &desktops);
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

// Pure index math for previous/next navigation. Returns the desktop index
// |direction| steps from |currentIndex|, cycling within |cycleCount|. When the
// current desktop is beyond that range, "next" goes to the first desktop and
// "previous" to the last one in the range.
int ComputeAdjacentDesktopIndex(int currentIndex, int cycleCount, int direction) {
  if (currentIndex < 0 || cycleCount <= 0 || direction == 0) return -1;
  if (currentIndex >= cycleCount) {
    return direction > 0 ? 0 : cycleCount - 1;
  }
  return (currentIndex + direction + cycleCount) % cycleCount;
}

// Index of the desktop |direction| steps from the current one, cycling within
// Maximum Desktops. The number of desktops in the cycle is returned through
// |cycleCountOut|.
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

  int cycleCount = static_cast<int>(desktopCount);
  if (cycleCount > g_maxDesktops) cycleCount = g_maxDesktops;
  if (cycleCountOut) *cycleCountOut = cycleCount;

  return ComputeAdjacentDesktopIndex(currentIndex, cycleCount, direction);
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
  return SUCCEEDED(g_pDesktopManager->GetWindowDesktopId(hwnd, outDesktopId));
}

bool IsWindowPinned(HWND hwnd) {
  if (!hwnd) return false;

  for (int attempt = 0; attempt < 2; ++attempt) {
    if (!g_pViewCollection || !g_pPinnedApps) return false;

    IApplicationView* view = nullptr;
    if (FAILED(GetViewForHwnd(hwnd, &view)) || !view) return false;
    if (!g_pPinnedApps) {  // GetViewForHwnd reconnected and the pin service is gone
      view->Release();
      return false;
    }

    BOOL isPinned = FALSE;
    HRESULT hr = g_pPinnedApps->IsViewPinned(view, &isPinned);
    view->Release();
    if (SUCCEEDED(hr)) return isPinned != FALSE;
    if (!IsServerGone(hr) || !ReinitializeVirtualDesktopAPI()) return false;
  }
  return false;
}

// Find the topmost window on a specific virtual desktop
HWND FindWindowOnDesktop(const GUID& desktopId, HWND excludeWindow = nullptr) {
  struct EnumContext {
    GUID targetId;
    HWND excludeHwnd;
    HWND resultHwnd;
  } context = {desktopId, excludeWindow, nullptr};

  EnumWindows(
      [](HWND hwnd, LPARAM lParam) WINAPI -> BOOL {
        auto* ctx = reinterpret_cast<EnumContext*>(lParam);
        if (hwnd == ctx->excludeHwnd || !IsEligibleWindow(hwnd)) return TRUE;

        GUID windowDesktopId;
        if (g_pDesktopManager && SUCCEEDED(g_pDesktopManager->GetWindowDesktopId(hwnd, &windowDesktopId))) {
          if (IsEqualGUID(windowDesktopId, ctx->targetId)) {
            ctx->resultHwnd = hwnd;
            return FALSE;
          }
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&context));

  return context.resultHwnd;
}

void FocusWindow(HWND hwnd) {
  if (!hwnd) return;
  if (IsIconic(hwnd)) ShowWindow(hwnd, SW_RESTORE);
  SetForegroundWindow(hwnd);
}

// Raise a normal window to the front of the non-topmost Z-order group without
// activating it. HWND_TOP keeps non-topmost windows below the topmost group, so
// no temporary always-on-top state is needed.
void RaiseWindowToFrontOfNormalBand(HWND hwnd) {
  if (!hwnd || !IsWindow(hwnd)) return;

  // Don't interfere with windows that are intentionally always-on-top.
  if (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) return;

  if (!SetWindowPos(hwnd, HWND_TOP, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE)) {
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

  bool eligibleWindow = hwnd && IsEligibleWindow(hwnd);
  GUID currentDesktopId = {};
  bool hasCurrentDesktopId = GetCurrentDesktopId(&currentDesktopId);
  GUID windowDesktopId = {};
  bool hasWindowDesktopId = eligibleWindow && TryGetWindowDesktopId(hwnd, &windowDesktopId);

  // The virtual desktop manager is authoritative. During a desktop transition,
  // the foreground event can briefly refer to a window from the old desktop.
  if (hasCurrentDesktopId) {
    UpdateCurrentDesktopTracking(currentDesktopId, true);

    // Only query pinned state when the foreground window is otherwise a valid
    // focus-map candidate. This avoids two unnecessary COM calls on most
    // foreground changes.
    if (eligibleWindow && hasWindowDesktopId &&
        IsEqualGUID(windowDesktopId, currentDesktopId) && !IsWindowPinned(hwnd)) {
      g_desktopFocusMap[currentDesktopId] = hwnd;
    }
    return;
  }

  // Fall back to the foreground window only when querying the current desktop
  // itself failed. This keeps tracking useful during a transient COM failure.
  if (hasWindowDesktopId && !IsWindowPinned(hwnd)) {
    UpdateCurrentDesktopTracking(windowDesktopId, true);
    g_desktopFocusMap[windowDesktopId] = hwnd;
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

bool GoToDesktopNum(int desktopNum, HWND preferredFocusHwnd = nullptr) {
  if (!InitializeVirtualDesktopAPI() || desktopNum <= 0) return false;

  // Save current desktop info for "previous desktop" feature
  GUID currentDesktopId = {};
  bool hasCurrentDesktop = GetCurrentDesktopId(&currentDesktopId);
  HWND currentForeground = GetForegroundWindow();

  if (hasCurrentDesktop && currentForeground && IsEligibleWindow(currentForeground)) {
    g_desktopFocusMap[currentDesktopId] = currentForeground;
  }

  IVirtualDesktop* targetDesktop = GetDesktopByIndex(desktopNum - 1);
  if (!targetDesktop) {
    Wh_Log(L"Desktop %d not found", desktopNum);
    return false;
  }

  GUID targetDesktopId = {};
  bool hasTargetId = SUCCEEDED(targetDesktop->GetId(&targetDesktopId));

  // Already on target desktop
  if (hasTargetId && hasCurrentDesktop && IsEqualGUID(currentDesktopId, targetDesktopId)) {
    targetDesktop->Release();
    return true;
  }

  // Find window to focus on target desktop
  HWND windowToFocus = nullptr;
  if (hasTargetId) {
    // If requested, prefer focusing a specific window (e.g. the one that was
    // just moved). The shell may not have updated its desktop ID yet, so trust
    // the caller instead of re-querying it here.
    if (preferredFocusHwnd && IsEligibleWindow(preferredFocusHwnd)) {
      windowToFocus = preferredFocusHwnd;
    }

    if (!windowToFocus) {
      auto it = g_desktopFocusMap.find(targetDesktopId);
      if (it != g_desktopFocusMap.end() && IsEligibleWindow(it->second)) {
        GUID windowDesktopId;
        if (g_pDesktopManager && SUCCEEDED(g_pDesktopManager->GetWindowDesktopId(it->second, &windowDesktopId))) {
          if (IsEqualGUID(windowDesktopId, targetDesktopId)) {
            windowToFocus = it->second;
          }
        }
      }
    }

    if (!windowToFocus) {
      windowToFocus = FindWindowOnDesktop(targetDesktopId, preferredFocusHwnd);
    }
  }

  bool success = SwitchToDesktop(targetDesktop);
  targetDesktop->Release();

  if (success) {
    if (windowToFocus) {
      FocusWindow(windowToFocus);
      if (hasTargetId) {
        g_desktopFocusMap[targetDesktopId] = windowToFocus;
      }
    }
    // Update previous desktop for toggle feature
    if (hasCurrentDesktop && hasTargetId && !IsEqualGUID(currentDesktopId, targetDesktopId)) {
      g_previousDesktopId = currentDesktopId;
      g_hasPreviousDesktop = true;
    }
    if (hasTargetId) {
      UpdateCurrentDesktopTracking(targetDesktopId, false);
    }
    Wh_Log(L"Switched to desktop %d", desktopNum);
  }
  return success;
}

bool SwitchToLastDesktop() {
  if (!InitializeVirtualDesktopAPI()) {
    Wh_Log(L"SwitchToLastDesktop: API not initialized");
    return false;
  }

  GUID actualCurrentId = {};
  if (!GetCurrentDesktopId(&actualCurrentId)) {
    Wh_Log(L"SwitchToLastDesktop: failed to get current desktop");
    return false;
  }

  // Repair cached state if a desktop transition happened without a clean
  // foreground event. The actual manager state is always authoritative.
  if (!g_hasCurrentDesktop) {
    g_currentDesktopId = actualCurrentId;
    g_hasCurrentDesktop = true;
  } else if (!IsEqualGUID(actualCurrentId, g_currentDesktopId)) {
    Wh_Log(L"SwitchToLastDesktop: repairing stale desktop tracking");
    g_previousDesktopId = g_currentDesktopId;
    g_hasPreviousDesktop = true;
    g_currentDesktopId = actualCurrentId;
  }

  if (!g_hasPreviousDesktop) {
    Wh_Log(L"SwitchToLastDesktop: no previous desktop is known yet");
    return false;
  }

  if (IsEqualGUID(actualCurrentId, g_previousDesktopId)) {
    Wh_Log(L"SwitchToLastDesktop: previous desktop equals the current desktop; ignoring stale target");
    return false;
  }

  int index = GetDesktopIndexById(g_previousDesktopId);
  if (index < 0) {
    g_hasPreviousDesktop = false;
    Wh_Log(L"SwitchToLastDesktop: previous desktop no longer exists");
    return false;
  }
  return GoToDesktopNum(index + 1);
}

bool SwitchToPreviousDesktop() {
  Wh_Log(L"SwitchToPreviousDesktop called");
  if (!InitializeVirtualDesktopAPI()) {
    Wh_Log(L"SwitchToPreviousDesktop: API not initialized");
    return false;
  }

  int cycleCount = 0;
  int prevIndex = GetAdjacentDesktopIndex(-1, &cycleCount);
  if (prevIndex < 0) {
    Wh_Log(L"SwitchToPreviousDesktop: Could not determine the previous desktop");
    return false;
  }

  Wh_Log(L"SwitchToPreviousDesktop: Switching to desktop %d (cycleCount=%d, maxDesktops=%d)", prevIndex + 1,
         cycleCount, g_maxDesktops);
  return GoToDesktopNum(prevIndex + 1);
}

bool SwitchToNextDesktop() {
  Wh_Log(L"SwitchToNextDesktop called");
  if (!InitializeVirtualDesktopAPI()) {
    Wh_Log(L"SwitchToNextDesktop: API not initialized");
    return false;
  }

  int cycleCount = 0;
  int nextIndex = GetAdjacentDesktopIndex(1, &cycleCount);
  if (nextIndex < 0) {
    Wh_Log(L"SwitchToNextDesktop: Could not determine the next desktop");
    return false;
  }

  Wh_Log(L"SwitchToNextDesktop: Switching to desktop %d (cycleCount=%d, maxDesktops=%d)", nextIndex + 1,
         cycleCount, g_maxDesktops);
  return GoToDesktopNum(nextIndex + 1);
}

// Moves |hwnd| to the desktop at |desktopIndex|, reconnecting once if Explorer
// restarted in the middle of the operation.
bool MoveWindowToDesktopIndex(HWND hwnd, int desktopIndex) {
  if (!InitializeVirtualDesktopAPI() || !hwnd || desktopIndex < 0) return false;

  for (int attempt = 0; attempt < 2; ++attempt) {
    unsigned generation = g_apiGeneration;

    IVirtualDesktop* targetDesktop = GetDesktopByIndex(desktopIndex);
    if (!targetDesktop) {
      Wh_Log(L"Target desktop index %d not found", desktopIndex);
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

    if (moved) return true;
    if (!IsServerGone(hr) || !ReinitializeVirtualDesktopAPI()) return false;
  }
  return false;
}

bool MoveActiveWindowToDesktopNum(int desktopNum, HWND hwnd = nullptr) {
  if (!InitializeVirtualDesktopAPI()) return false;

  if (!hwnd) hwnd = GetForegroundWindow();
  if (!hwnd) {
    Wh_Log(L"No active window to move");
    return false;
  }

  if (!MoveWindowToDesktopIndex(hwnd, desktopNum - 1)) return false;

  RaiseWindowToFrontOfNormalBand(hwnd);
  Wh_Log(L"Moved window to desktop %d", desktopNum);
  return true;
}

// Move the active window to the previous (direction = -1) or next (+1) desktop,
// cycling within Maximum Desktops. |targetDesktopNumOut| receives the 1-based
// target desktop number on success so the caller can apply Follow Moved Window.
bool MoveActiveWindowByOffset(int direction, int* targetDesktopNumOut = nullptr, HWND hwnd = nullptr) {
  if (targetDesktopNumOut) *targetDesktopNumOut = 0;
  if (!InitializeVirtualDesktopAPI()) return false;

  if (!hwnd) hwnd = GetForegroundWindow();
  if (!hwnd) {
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

  RaiseWindowToFrontOfNormalBand(hwnd);
  Wh_Log(L"Moved window to desktop %d (cycleCount=%d, maxDesktops=%d)", targetIndex + 1, cycleCount,
         g_maxDesktops);

  if (targetDesktopNumOut) *targetDesktopNumOut = targetIndex + 1;
  return true;
}

// pinState: 1 = pin, 0 = unpin, -1 = toggle. The optional hwnd is used by the
// test harness; mod callers leave it null to act on the foreground window.
bool SetActiveWindowPinned(int pinState, HWND hwnd = nullptr) {
  if (!InitializeVirtualDesktopAPI() || !g_pPinnedApps) {
    Wh_Log(L"Pin feature not available");
    return false;
  }

  if (!hwnd) hwnd = GetForegroundWindow();
  if (!hwnd) {
    Wh_Log(L"No active window to pin/unpin");
    return false;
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
  if (g_enableMoveWindow) {
    for (int i = 1; i <= g_maxDesktops; ++i) {
      BOOL ok = RegisterHotKey(hwnd, HK_MOVE_BASE + i - 1, g_moveModifiers | MOD_NOREPEAT, '0' + i);
      Wh_Log(L"RegisterHotKey MOVE_%d: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             i, g_moveModifiers, '0' + i, ok, ok ? 0 : GetLastError());
    }

    if (g_movePrevDesktopKey) {
      BOOL ok = RegisterHotKey(hwnd, HK_MOVE_PREV, g_moveModifiers | MOD_NOREPEAT, g_movePrevDesktopKey);
      Wh_Log(L"RegisterHotKey MOVE_PREV: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             g_moveModifiers, g_movePrevDesktopKey, ok, ok ? 0 : GetLastError());
    } else {
      Wh_Log(L"RegisterHotKey MOVE_PREV: disabled by blank key setting");
    }

    if (g_moveNextDesktopKey) {
      BOOL ok = RegisterHotKey(hwnd, HK_MOVE_NEXT, g_moveModifiers | MOD_NOREPEAT, g_moveNextDesktopKey);
      Wh_Log(L"RegisterHotKey MOVE_NEXT: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             g_moveModifiers, g_moveNextDesktopKey, ok, ok ? 0 : GetLastError());
    } else {
      Wh_Log(L"RegisterHotKey MOVE_NEXT: disabled by blank key setting");
    }
  }

  if (g_enableSwitchDesktop) {
    for (int i = 1; i <= g_maxDesktops; ++i) {
      BOOL ok = RegisterHotKey(hwnd, HK_SWITCH_BASE + i - 1, g_switchModifiers | MOD_NOREPEAT, '0' + i);
      Wh_Log(L"RegisterHotKey SWITCH_%d: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             i, g_switchModifiers, '0' + i, ok, ok ? 0 : GetLastError());
    }
  }

  if (g_enablePrevNextDesktop) {
    if (g_prevDesktopKey) {
      BOOL ok = RegisterHotKey(hwnd, HK_PREV, g_utilityModifiers | MOD_NOREPEAT, g_prevDesktopKey);
      Wh_Log(L"RegisterHotKey PREV: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             g_utilityModifiers, g_prevDesktopKey, ok, ok ? 0 : GetLastError());
    } else {
      Wh_Log(L"RegisterHotKey PREV: disabled by blank key setting");
    }

    if (g_nextDesktopKey) {
      BOOL ok = RegisterHotKey(hwnd, HK_NEXT, g_utilityModifiers | MOD_NOREPEAT, g_nextDesktopKey);
      Wh_Log(L"RegisterHotKey NEXT: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             g_utilityModifiers, g_nextDesktopKey, ok, ok ? 0 : GetLastError());
    } else {
      Wh_Log(L"RegisterHotKey NEXT: disabled by blank key setting");
    }

    if (g_lastDesktopKey) {
      BOOL ok = RegisterHotKey(hwnd, HK_LAST, g_utilityModifiers | MOD_NOREPEAT, g_lastDesktopKey);
      Wh_Log(L"RegisterHotKey LAST: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             g_utilityModifiers, g_lastDesktopKey, ok, ok ? 0 : GetLastError());
    } else {
      Wh_Log(L"RegisterHotKey LAST: disabled by blank key setting");
    }
  }

  if (g_enablePinWindow) {
    if (g_pinKey) {
      BOOL ok = RegisterHotKey(hwnd, HK_PIN, g_utilityModifiers | MOD_NOREPEAT, g_pinKey);
      Wh_Log(L"RegisterHotKey PIN: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             g_utilityModifiers, g_pinKey, ok, ok ? 0 : GetLastError());
    } else {
      Wh_Log(L"RegisterHotKey PIN: disabled by blank key setting");
    }

    // Only split pin/unpin when the unpin hotkey is actually registered. If it
    // is blank, or registration fails (same key as pin, or the combination is
    // taken by another program), keep the pin key as a toggle so windows can
    // still be unpinned.
    g_splitPinKeys = false;
    if (g_unpinKey) {
      BOOL ok = RegisterHotKey(hwnd, HK_UNPIN, g_utilityModifiers | MOD_NOREPEAT, g_unpinKey);
      Wh_Log(L"RegisterHotKey UNPIN: modifiers=0x%X, vk=0x%X, result=%d, error=%lu",
             g_utilityModifiers, g_unpinKey, ok, ok ? 0 : GetLastError());
      g_splitPinKeys = ok != FALSE;
      if (!ok) {
        Wh_Log(L"RegisterHotKey UNPIN failed; PIN keeps toggle behavior");
      }
    }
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
}

void HandleHotkey(UINT hotkeyId) {
  if (!g_bInitialized && !InitializeVirtualDesktopAPI()) {
    Wh_Log(L"Hotkey ignored: API not initialized");
    return;
  }

  if (hotkeyId >= HK_MOVE_BASE && hotkeyId < HK_MOVE_BASE + 9) {
    int desktopNum = hotkeyId - HK_MOVE_BASE + 1;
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
    g_desktopFocusMap.clear();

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
