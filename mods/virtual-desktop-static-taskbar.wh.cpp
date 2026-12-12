// ==WindhawkMod==
// @id              virtual-desktop-static-taskbar
// @name            Static Taskbar on Virtual Desktop Switch
// @description     Keeps the taskbar static instead of sliding when switching virtual desktops.
// @version         1.0.0
// @author          nonobourdio
// @include         explorer.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Static Taskbar on Virtual Desktop Switch

Keeps the Windows taskbar fixed in place when switching between virtual desktops
with keyboard shortcuts (`Ctrl+Win+Left/Right`) or touchpad/touchscreen swipes,
instead of sliding the taskbar along with the desktop content.

## How it works

When Windows is configured to show taskbar buttons only for the current virtual
desktop (`VirtualDesktopTaskbarFilter = 1`), the virtual desktop transition
windows (`VirtualDesktopGestureWindow` and `VirtualDesktopHotKeyWindow` in
`twinui.pcshell.dll`) attach the taskbar thumbnail to the sliding desktop
container and request a separate taskbar snapshot for the incoming desktop.

When `VirtualDesktopTaskbarFilter = 0` ("Show open windows on all desktops"),
Windows instead places a live, non-sliding taskbar thumbnail directly on the
root of the transition window above the sliding desktops and skips creating an
incoming taskbar snapshot.

This mod hooks the transition window constructors and overrides
`CImmersiveSettingsCache::GetBOOL` for `VirtualDesktopTaskbarFilter` (setting ID
8) **only** while those constructors execute. Your real taskbar filtering
setting is untouched, while the transition animation keeps the taskbar static on
all monitors.

## Settings

- **Keyboard shortcuts (`Ctrl+Win+Left/Right`):** Keep the taskbar static during
  hotkey-triggered virtual desktop transitions (enabled by default).
- **Touchpad & touch gestures:** Keep the taskbar static during three-/four-finger
  touchpad and touchscreen virtual desktop swipes (enabled by default).

## Compatibility

- Targets `explorer.exe` on x64 Windows 11.
- Compatible with **Smooth Virtual Desktop Switching** (hooks disjoint symbols).
- Requires Microsoft symbol resolution for `twinui.pcshell.dll` and `twinui.dll`
  (first load may take a moment while Windhawk downloads symbols).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- staticOnHotkey: true
  $name: Static taskbar on keyboard switch
  $description: Keep the taskbar static when switching virtual desktops with Ctrl+Win+Left/Right.
- staticOnGesture: true
  $name: Static taskbar on touchpad/touch swipe
  $description: Keep the taskbar static when switching virtual desktops with touchpad or touchscreen gestures.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>

#include <atomic>

namespace {

// SETTING_IDENTIFIER value for HKCU\...\Explorer\Advanced\VirtualDesktopTaskbarFilter
// in twinui.dll!CImmersiveSettingsCache.
constexpr int kSettingVirtualDesktopTaskbarFilter = 8;

struct Settings {
    std::atomic<bool> staticOnHotkey{true};
    std::atomic<bool> staticOnGesture{true};
} g_settings;

thread_local unsigned g_staticTaskbarDepth = 0;

struct ScopeCounter {
    unsigned& counter;
    bool active;

    ScopeCounter(unsigned& c, bool enable) : counter(c), active(enable) {
        if (active) {
            ++counter;
        }
    }

    ~ScopeCounter() {
        if (active) {
            --counter;
        }
    }

    ScopeCounter(const ScopeCounter&) = delete;
    ScopeCounter& operator=(const ScopeCounter&) = delete;
};

using VirtualDesktopWindowCtor_t = void* (*)(void* pThis,
                                             void* pVirtualDesktopManager,
                                             void* pThumbnailDeviceManager,
                                             void* pApplicationViewCollection,
                                             void* pSettingsCache,
                                             const RECT* pMonitorRect,
                                             HMONITOR hMonitor);

using CImmersiveSettingsCache_GetBOOL_t = HRESULT (*)(void* pThis,
                                                      int settingId,
                                                      BOOL* pValue);

VirtualDesktopWindowCtor_t g_originalGestureWindowCtor = nullptr;
VirtualDesktopWindowCtor_t g_originalHotKeyWindowCtor = nullptr;
CImmersiveSettingsCache_GetBOOL_t g_originalSettingsCacheGetBOOL = nullptr;

void* VirtualDesktopGestureWindow_Ctor_Hook(void* pThis,
                                            void* pVirtualDesktopManager,
                                            void* pThumbnailDeviceManager,
                                            void* pApplicationViewCollection,
                                            void* pSettingsCache,
                                            const RECT* pMonitorRect,
                                            HMONITOR hMonitor) {
    ScopeCounter scope(g_staticTaskbarDepth,
                       g_settings.staticOnGesture.load(std::memory_order_relaxed));
    return g_originalGestureWindowCtor(pThis, pVirtualDesktopManager,
                                       pThumbnailDeviceManager,
                                       pApplicationViewCollection,
                                       pSettingsCache, pMonitorRect, hMonitor);
}

void* VirtualDesktopHotKeyWindow_Ctor_Hook(void* pThis,
                                           void* pVirtualDesktopManager,
                                           void* pThumbnailDeviceManager,
                                           void* pApplicationViewCollection,
                                           void* pSettingsCache,
                                           const RECT* pMonitorRect,
                                           HMONITOR hMonitor) {
    ScopeCounter scope(g_staticTaskbarDepth,
                       g_settings.staticOnHotkey.load(std::memory_order_relaxed));
    return g_originalHotKeyWindowCtor(pThis, pVirtualDesktopManager,
                                      pThumbnailDeviceManager,
                                      pApplicationViewCollection,
                                      pSettingsCache, pMonitorRect, hMonitor);
}

HRESULT CImmersiveSettingsCache_GetBOOL_Hook(void* pThis,
                                             int settingId,
                                             BOOL* pValue) {
    if (g_staticTaskbarDepth > 0 &&
        settingId == kSettingVirtualDesktopTaskbarFilter && pValue) {
        Wh_Log(L"Overriding VirtualDesktopTaskbarFilter -> FALSE for static taskbar transition");
        *pValue = FALSE;
        return S_OK;
    }

    return g_originalSettingsCacheGetBOOL(pThis, settingId, pValue);
}

void LoadSettings() {
    g_settings.staticOnHotkey.store(
        Wh_GetIntSetting(L"staticOnHotkey") != 0, std::memory_order_relaxed);
    g_settings.staticOnGesture.store(
        Wh_GetIntSetting(L"staticOnGesture") != 0, std::memory_order_relaxed);
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Static Taskbar on Virtual Desktop Switch");
    LoadSettings();

    HMODULE twinuiPcshell = LoadLibraryExW(
        L"twinui.pcshell.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    HMODULE twinui = LoadLibraryExW(
        L"twinui.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!twinuiPcshell || !twinui) {
        Wh_Log(L"Failed to load required shell modules (twinui.pcshell=%p, twinui=%p)",
               twinuiPcshell, twinui);
        return FALSE;
    }

    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK twinuiPcshellDllHooks[] = {
        {
            {
                L"public: __cdecl VirtualDesktopGestureWindow::VirtualDesktopGestureWindow(struct IVirtualDesktopManagerInternal *,struct ISwitchThumbnailDeviceManager *,struct IApplicationViewCollection *,struct IImmersiveSettingsCache *,struct tagRECT const &,struct HMONITOR__ *)",
            },
            &g_originalGestureWindowCtor,
            VirtualDesktopGestureWindow_Ctor_Hook,
            true,
        },
        {
            {
                L"public: __cdecl VirtualDesktopHotKeyWindow::VirtualDesktopHotKeyWindow(struct IVirtualDesktopManagerInternal *,struct ISwitchThumbnailDeviceManager *,struct IApplicationViewCollection *,struct IImmersiveSettingsCache *,struct tagRECT const &,struct HMONITOR__ *)",
            },
            &g_originalHotKeyWindowCtor,
            VirtualDesktopHotKeyWindow_Ctor_Hook,
            true,
        },
    };

    WindhawkUtils::SYMBOL_HOOK twinuiDllHooks[] = {
        {
            {
                L"public: virtual long __cdecl CImmersiveSettingsCache::GetBOOL(enum SETTING_IDENTIFIER,int *)",
            },
            &g_originalSettingsCacheGetBOOL,
            CImmersiveSettingsCache_GetBOOL_Hook,
        },
    };

    if (!WindhawkUtils::HookSymbols(twinuiPcshell, twinuiPcshellDllHooks,
                                    ARRAYSIZE(twinuiPcshellDllHooks)) ||
        !WindhawkUtils::HookSymbols(twinui, twinuiDllHooks,
                                    ARRAYSIZE(twinuiDllHooks))) {
        Wh_Log(L"Failed to hook required symbols");
        return FALSE;
    }

    if (!g_originalGestureWindowCtor && !g_originalHotKeyWindowCtor) {
        Wh_Log(L"Neither VirtualDesktopGestureWindow nor VirtualDesktopHotKeyWindow constructor was found");
        return FALSE;
    }

    Wh_Log(L"Initialized successfully (gesture=%d, hotkey=%d)",
           g_originalGestureWindowCtor != nullptr,
           g_originalHotKeyWindowCtor != nullptr);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Static Taskbar on Virtual Desktop Switch");
}
