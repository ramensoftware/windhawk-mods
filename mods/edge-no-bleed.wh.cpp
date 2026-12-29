// ==WindhawkMod==
// @id              edge-no-bleed
// @name            Edge No Bleed
// @description     Eliminates 1-2px screen edge gaps where desktop wallpaper bleeds behind maximized windows.
// @version         1.1
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/Edge-No-Bleed
// @include         windhawk.exe
// @compilerOptions -ldwmapi -lgdi32 -lshell32 -ladvapi32 -lole32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Edge No Bleed

Eliminates the persistent 1-2px margin gap where desktop wallpaper bleeds through along screen edges behind maximized windows.

## The Problem

On Windows 10 and 11, users running dark-mode themes, IDEs, terminals, and browsers frequently notice a razor-thin 1-2px strip of desktop wallpaper or taskbar edge leaking through along screen borders and video playback edges.

### Why This Happens

* **DWM Frame Padding & Fractional DPI Rounding:** Windows calculates maximized client coordinates by converting logical device-independent units into physical screen pixels. At fractional display scaling factors (such as 125%, 150%, or 175%), rounding calculations frequently leave a 1-2 physical pixel deficit against the work area, exposing bright desktop wallpaper pixels.
* **Auto-Hide Taskbar 1-2px Peek Strip & Client Inset:** Even when an auto-hide taskbar is collapsed, Windows keeps a 1-2px topmost strip inside the monitor edge, and Chromium/Electron apps shrink their maximized client area by 2px at the bottom. With transparent or styled taskbars, that 2px gap leaks bright desktop wallpaper below dark windows.
* **Hardware Overlay (MPO) Video Edge Seams:** At fractional DPI scaling, browsers promote playing `<video>` elements and hovered video previews into separate DirectComposition Multi-Plane Overlay (MPO) hardware planes, leaving a 1px misalignment seam along the right and bottom video edges that does not appear in screenshots.

## How It Works

`Edge No Bleed` runs as a dedicated tool mod within Windhawk without injecting invasive hooks into third-party processes. It monitors window position and state changes via out-of-context WinEvents on a dedicated message-loop worker thread:

1. **Maximized Window Edge Clamping (Default On):** Measures true visible frame bounds using `DwmGetWindowAttribute(DWMWA_EXTENDED_FRAME_BOUNDS)` against `MONITORINFO::rcWork` and expands resizable maximized windows by the 1-2px fractional discrepancy while safely skipping non-resizable and DPI-unaware fixed-canvas apps.
2. **Seal Hidden Auto-Hide Taskbar Edge (Optional):** When enabled, tucks a collapsed auto-hide taskbar off-screen by its 1-6px peek strip and seals any 1-4px bottom client inset with a click-through, edge-matched cover strip, restoring automatically as the cursor approaches that edge.
3. **Disable Hardware Overlays & Intel PSR2 (Optional):** Applies `OverlayTestMode=5` (`HKLM\SOFTWARE\Microsoft\Windows\Dwm`) and/or `PSR2Disable=1` on Intel Iris Xe/UHD adapters in a single one-time admin prompt (requires restart/sign-out) to eliminate 1px video, YouTube thumbnail hover, and MPO seams permanently without turning on Windows Energy Saver.
4. **Disable Windows Transparency Effects (Optional):** Instantly toggles `EnableTransparency=0` in `HKCU` (no admin, no restart) to replicate Windows Energy Saver's DWM transparency suppression and restores it automatically on unload.

## Comparison With Other Mods

* **Maximized Window Margins:** That mod intentionally adds large margins (10px to 200px, macOS-style) by shrinking the system work area with AppBars. `Edge No Bleed` does the opposite: it eliminates unwanted 1-2px fractional DPI gaps so maximized windows sit completely flush.
* **Classic Maximized Windows Fix:** That mod is exclusively designed for the legacy Classic 3D Theme on Windows 10/11 using region clipping (`SetWindowRgn`). `Edge No Bleed` targets standard modern DWM themes and dark-mode setups.

## More Mods by Dev-StudioCode
- [Remove Shortcut Arrow Icons](https://windhawk.net/mods/remove-shortcut-arrows)
- [Safe Audio & Headphone Volume Guard](https://windhawk.net/mods/audio-hardware-volume-preset)
- [Bluetooth Auto Toggle](https://windhawk.net/mods/bluetooth-auto-toggle)
- [Bluetooth No Sleep](https://windhawk.net/mods/bluetooth-no-sleep)
- [Virtual Desktop Wallpaper Switch](https://windhawk.net/mods/virtual-desktop-wallpaper-switch)
- [Voicemeeter Auto Output Select](https://windhawk.net/mods/voicemeeter-auto-output-select)
- [ZoneShift - Per-App Timezone Spoofer](https://windhawk.net/mods/zoneshift)
- [TimeTrack](https://windhawk.net/mods/timetrack)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- clampBottom: true
  $name: Clamp Bottom Edge
  $description: Extends maximized window frames flush against the bottom monitor boundary.
- clampSides: true
  $name: Clamp Side Edges
  $description: Extends maximized window frames flush against left and right monitor boundaries.
- clampTop: false
  $name: Clamp Top Edge
  $description: Extends maximized window frames flush against the top monitor boundary if an appbar or top taskbar leaves a gap.
- maxGapCompensationPx: 2
  $name: Maximum Gap Compensation
  $description: Maximum gap in pixels to compensate for fractional DPI rounding (1 to 8, default 2).
- preserveAutoHideTaskbar: true
  $name: 'Preserve Auto-Hide Taskbar Strip'
  $description: 'Preserves the 1px edge strip when an auto-hide taskbar is docked at that edge.'
- sealHiddenAutoHideTaskbarEdge: false
  $name: 'Seal Hidden Auto-Hide Taskbar Edge'
  $description: 'Hides a collapsed auto-hide taskbar peek strip and seals the 1-4px bottom client gap under maximized windows, restoring automatically when the cursor approaches that edge.'
- disableDwmMpoOverlays: false
  $name: 'Disable Hardware Overlays for Video Edge Bleed'
  $description: 'Sets DWM OverlayTestMode=5 in HKLM to eliminate 1px video and YouTube thumbnail hover bleed at fractional scaling. Prompts for admin once when toggled and requires a sign-out or restart.'
- disableIntelPsr2: false
  $name: 'Disable Intel Panel Self-Refresh 2 (PSR2)'
  $description: 'Sets PSR2Disable=1 on Intel Iris Xe/UHD graphics to stop 125% scaling video and edge artifacts without needing Windows Energy Saver. Batches with MPO prompt and requires a restart.'
- disableTransparencyEffects: false
  $name: 'Disable Windows Transparency Effects'
  $description: 'Disables DWM Acrylic/Mica transparency in HKCU instantly without Energy Saver or admin rights, restoring your original transparency setting when turned off or unloaded.'
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <objbase.h>

#include <algorithm>
#include <cstdlib>
#include <unordered_map>
#include <utility>
#include <vector>

#ifndef ABM_GETAUTOHIDEBAREX
#define ABM_GETAUTOHIDEBAREX 0x0000000b
#endif

#ifndef SWP_NOSENDCHANGING
#define SWP_NOSENDCHANGING 0x0400
#endif

#ifndef WINEVENT_OUTOFCONTEXT
#define WINEVENT_OUTOFCONTEXT 0x0000
#endif

#ifndef WINEVENT_SKIPOWNPROCESS
#define WINEVENT_SKIPOWNPROCESS 0x0002
#endif

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

// ---------------------------------------------------------------------------
// Settings and State
// ---------------------------------------------------------------------------

struct Settings {
    bool clampBottom = true;
    bool clampSides = true;
    bool clampTop = false;
    int maxGapCompensationPx = 2;
    bool preserveAutoHideTaskbar = true;
    bool sealHiddenAutoHideTaskbarEdge = false;
    bool disableDwmMpoOverlays = false;
    bool disableIntelPsr2 = false;
    bool disableTransparencyEffects = false;
} g_settings;

struct WindowAdjustState {
    DWORD lastAdjustTick = 0;
    int adjustCount = 0;
};

struct TuckedTaskbarState {
    RECT originalRect = {};
    RECT monitorRect = {};
    UINT edge = ABE_BOTTOM;
    bool isTucked = false;
    DWORD lastWakeTick = 0;
    DWORD lastTuckTick = 0;
};

static std::unordered_map<HWND, WindowAdjustState> g_adjustStates;
static std::unordered_map<HWND, TuckedTaskbarState> g_tuckedTaskbars;
static std::vector<HWINEVENTHOOK> g_winEventHooks;
static HHOOK g_mouseHook = nullptr;
static HANDLE g_workerThread = nullptr;
static DWORD g_workerThreadId = 0;
static UINT_PTR g_retuckTimerId = 0;
constexpr UINT kReloadSettingsMsg = WM_APP + 1;
constexpr UINT kWakeTaskbarMsg = WM_APP + 2;
constexpr UINT_PTR kRetuckTimerIdent = 0x454E4201;
constexpr int kMaxTaskbarPeekPx = 6;
constexpr int kMouseWakeMarginPx = 4;
constexpr DWORD kTaskbarWakeCooldownMs = 1000;

static void LoadSettings() {
    g_settings.clampBottom = Wh_GetIntSetting(L"clampBottom") != 0;
    g_settings.clampSides = Wh_GetIntSetting(L"clampSides") != 0;
    g_settings.clampTop = Wh_GetIntSetting(L"clampTop") != 0;
    int maxGap = Wh_GetIntSetting(L"maxGapCompensationPx");
    g_settings.maxGapCompensationPx = std::clamp(maxGap, 1, 8);
    g_settings.preserveAutoHideTaskbar = Wh_GetIntSetting(L"preserveAutoHideTaskbar") != 0;
    g_settings.sealHiddenAutoHideTaskbarEdge =
        Wh_GetIntSetting(L"sealHiddenAutoHideTaskbarEdge") != 0;
    g_settings.disableDwmMpoOverlays =
        Wh_GetIntSetting(L"disableDwmMpoOverlays") != 0;
    g_settings.disableIntelPsr2 =
        Wh_GetIntSetting(L"disableIntelPsr2") != 0;
    g_settings.disableTransparencyEffects =
        Wh_GetIntSetting(L"disableTransparencyEffects") != 0;
}

// ---------------------------------------------------------------------------
// DWM MPO Overlay Toggle (Opt-In for Video / Thumbnail Edge Bleed)
// ---------------------------------------------------------------------------

static bool ReadDwmOverlayTestMode(DWORD* outVal) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\Dwm", 0,
                      KEY_QUERY_VALUE, &hKey) != ERROR_SUCCESS) {
        return false;
    }

    DWORD type = 0;
    DWORD data = 0;
    DWORD size = sizeof(data);
    LONG res = RegQueryValueExW(hKey, L"OverlayTestMode", nullptr, &type,
                                reinterpret_cast<LPBYTE>(&data), &size);
    RegCloseKey(hKey);

    if (res == ERROR_SUCCESS && type == REG_DWORD) {
        *outVal = data;
        return true;
    }
    return false;
}

static bool RunElevatedCmdCommand(LPCWSTR cmdArgs) {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    SHELLEXECUTEINFOW sei = {};
    sei.cbSize = sizeof(sei);
    sei.fMask = SEE_MASK_NOCLOSEPROCESS;
    sei.lpVerb = L"runas";
    sei.lpFile = L"cmd.exe";
    sei.lpParameters = cmdArgs;
    sei.nShow = SW_HIDE;

    bool ok = false;
    if (!ShellExecuteExW(&sei)) {
        Wh_Log(L"Elevated cmd.exe launch cancelled or failed: %u", GetLastError());
    } else if (sei.hProcess) {
        WaitForSingleObject(sei.hProcess, 15000);
        DWORD exitCode = 1;
        GetExitCodeProcess(sei.hProcess, &exitCode);
        CloseHandle(sei.hProcess);
        ok = (exitCode == 0);
        if (!ok) {
            Wh_Log(L"Elevated registry command exited with code %u", exitCode);
        }
    } else {
        ok = true;
    }

    if (SUCCEEDED(hrCom)) {
        CoUninitialize();
    }
    return ok;
}

static bool WriteOverlayTestMode(bool enable) {
    HKEY hKey = nullptr;
    LONG openRes = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\Dwm",
                                 0, KEY_SET_VALUE | KEY_QUERY_VALUE, &hKey);
    if (openRes == ERROR_SUCCESS) {
        LONG res = ERROR_SUCCESS;
        if (enable) {
            DWORD val = 5;
            res = RegSetValueExW(hKey, L"OverlayTestMode", 0, REG_DWORD,
                                 reinterpret_cast<const BYTE*>(&val), sizeof(val));
        } else {
            res = RegDeleteValueW(hKey, L"OverlayTestMode");
            if (res == ERROR_FILE_NOT_FOUND) {
                res = ERROR_SUCCESS;
            }
        }
        RegCloseKey(hKey);
        return res == ERROR_SUCCESS;
    }

    if (openRes == ERROR_ACCESS_DENIED) {
        LPCWSTR args = enable
                           ? L"/c reg.exe add \"HKLM\\SOFTWARE\\Microsoft\\Windows\\Dwm\" /v OverlayTestMode /t REG_DWORD /d 5 /f"
                           : L"/c reg.exe delete \"HKLM\\SOFTWARE\\Microsoft\\Windows\\Dwm\" /v OverlayTestMode /f";
        return RunElevatedCmdCommand(args);
    }
    Wh_Log(L"RegOpenKeyExW(Dwm) failed with error %ld", openRes);

    return false;
}

static void SyncMpoSetting(bool isSettingsChange) {
    int appliedByMod = Wh_GetIntValue(L"mpoOverlayDisabledByMod", 0);
    DWORD currentVal = 0;
    bool hasVal = ReadDwmOverlayTestMode(&currentVal);

    if (g_settings.disableDwmMpoOverlays) {
        if (hasVal && currentVal == 5) {
            return;
        }
        int prompted = Wh_GetIntValue(L"mpoPromptedOn", 0);
        if (!isSettingsChange && prompted != 0) {
            return;
        }
        if (WriteOverlayTestMode(true)) {
            Wh_SetIntValue(L"mpoPromptedOn", 1);
            Wh_SetIntValue(L"mpoOverlayDisabledByMod", 1);
            Wh_Log(L"Set OverlayTestMode=5; sign out or restart Windows for DWM to apply.");
        } else if (!isSettingsChange) {
            Wh_SetIntValue(L"mpoPromptedOn", 1);
        }
    } else {
        Wh_SetIntValue(L"mpoPromptedOn", 0);
        if (isSettingsChange && appliedByMod != 0 && hasVal && currentVal == 5) {
            if (WriteOverlayTestMode(false)) {
                Wh_SetIntValue(L"mpoOverlayDisabledByMod", 0);
                Wh_Log(L"Removed OverlayTestMode; sign out or restart Windows for DWM to restore MPO.");
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Intel PSR2 & Windows Transparency Toggles (Energy Saver Root-Cause Fix)
// ---------------------------------------------------------------------------

static bool FindIntelDisplayClassKey(WCHAR* outSubkeyPath, size_t outLen) {
    const WCHAR* classRoot =
        L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}";
    HKEY hClass = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, classRoot, 0, KEY_ENUMERATE_SUB_KEYS, &hClass) !=
        ERROR_SUCCESS) {
        return false;
    }

    WCHAR subName[64] = {};
    DWORD idx = 0;
    bool found = false;
    while (true) {
        DWORD subLen = ARRAYSIZE(subName);
        if (RegEnumKeyExW(hClass, idx++, subName, &subLen, nullptr, nullptr, nullptr, nullptr) !=
            ERROR_SUCCESS) {
            break;
        }

        WCHAR fullPath[256] = {};
        swprintf_s(fullPath, L"%s\\%s", classRoot, subName);
        HKEY hSub = nullptr;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, fullPath, 0, KEY_QUERY_VALUE, &hSub) == ERROR_SUCCESS) {
            WCHAR desc[256] = {};
            DWORD type = 0;
            DWORD cb = sizeof(desc);
            if (RegQueryValueExW(hSub, L"DriverDesc", nullptr, &type,
                                 reinterpret_cast<LPBYTE>(desc), &cb) == ERROR_SUCCESS &&
                type == REG_SZ) {
                for (WCHAR* p = desc; *p; p++) {
                    if (*p >= L'A' && *p <= L'Z') {
                        *p = static_cast<WCHAR>(*p + (L'a' - L'A'));
                    }
                }
                if (wcsstr(desc, L"intel") != nullptr) {
                    swprintf_s(outSubkeyPath, outLen, L"%s", fullPath);
                    found = true;
                }
            }
            RegCloseKey(hSub);
        }
        if (found) {
            break;
        }
    }

    RegCloseKey(hClass);
    return found;
}

static bool ReadIntelPsr2Disable(const WCHAR* subkeyPath, DWORD* outVal) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, subkeyPath, 0, KEY_QUERY_VALUE, &hKey) != ERROR_SUCCESS) {
        return false;
    }
    DWORD type = 0;
    DWORD data = 0;
    DWORD cb = sizeof(data);
    LONG res = RegQueryValueExW(hKey, L"PSR2Disable", nullptr, &type,
                                reinterpret_cast<LPBYTE>(&data), &cb);
    RegCloseKey(hKey);
    if (res == ERROR_SUCCESS && type == REG_DWORD) {
        *outVal = data;
        return true;
    }
    return false;
}

static bool WriteIntelPsr2Disable(const WCHAR* subkeyPath, DWORD value) {
    HKEY hKey = nullptr;
    LONG openRes = RegOpenKeyExW(HKEY_LOCAL_MACHINE, subkeyPath, 0,
                                 KEY_SET_VALUE | KEY_QUERY_VALUE, &hKey);
    if (openRes == ERROR_SUCCESS) {
        LONG res = RegSetValueExW(hKey, L"PSR2Disable", 0, REG_DWORD,
                                  reinterpret_cast<const BYTE*>(&value), sizeof(value));
        RegCloseKey(hKey);
        return res == ERROR_SUCCESS;
    }

    if (openRes == ERROR_ACCESS_DENIED) {
        WCHAR args[512] = {};
        swprintf_s(args,
                   L"/c reg.exe add \"HKLM\\%s\" /v PSR2Disable /t REG_DWORD /d %lu /f",
                   subkeyPath, static_cast<unsigned long>(value));
        return RunElevatedCmdCommand(args);
    }

    return false;
}

static void SyncHardwareDisplayTweaks(bool isSettingsChange) {
    WCHAR intelSubkey[256] = {};
    bool hasIntel = FindIntelDisplayClassKey(intelSubkey, ARRAYSIZE(intelSubkey));

    // Batch MPO + Intel PSR2 into a single elevated cmd.exe prompt when both are enabled together.
    DWORD curMpo = 0;
    bool needMpoSet = g_settings.disableDwmMpoOverlays &&
                      (!ReadDwmOverlayTestMode(&curMpo) || curMpo != 5);

    DWORD curPsr = 0;
    bool needPsrSet = hasIntel && g_settings.disableIntelPsr2 &&
                      (!ReadIntelPsr2Disable(intelSubkey, &curPsr) || curPsr != 1);

    if (needMpoSet && needPsrSet) {
        int promptedMpo = Wh_GetIntValue(L"mpoPromptedOn", 0);
        int promptedPsr = Wh_GetIntValue(L"psrPromptedOn", 0);
        if (isSettingsChange || promptedMpo == 0 || promptedPsr == 0) {
            // Try direct writes first in case Windhawk runs elevated; else single UAC batch.
            HKEY hTest = nullptr;
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\Dwm",
                              0, KEY_SET_VALUE, &hTest) == ERROR_SUCCESS) {
                RegCloseKey(hTest);
                SyncMpoSetting(isSettingsChange);
            } else {
                WCHAR batchCmd[768] = {};
                swprintf_s(
                    batchCmd,
                    L"/c reg.exe add \"HKLM\\SOFTWARE\\Microsoft\\Windows\\Dwm\" /v OverlayTestMode /t REG_DWORD /d 5 /f && "
                    L"reg.exe add \"HKLM\\%s\" /v PSR2Disable /t REG_DWORD /d 1 /f",
                    intelSubkey);
                if (RunElevatedCmdCommand(batchCmd)) {
                    Wh_SetIntValue(L"mpoPromptedOn", 1);
                    Wh_SetIntValue(L"mpoOverlayDisabledByMod", 1);
                    Wh_SetIntValue(L"psrPromptedOn", 1);
                    Wh_SetIntValue(L"psr2DisabledByMod", 1);
                    Wh_Log(L"Applied OverlayTestMode=5 and PSR2Disable=1; restart or sign out to apply.");
                } else if (!isSettingsChange) {
                    Wh_SetIntValue(L"mpoPromptedOn", 1);
                    Wh_SetIntValue(L"psrPromptedOn", 1);
                }
                return;
            }
        }
    }

    SyncMpoSetting(isSettingsChange);

    if (!hasIntel) {
        return;
    }

    int psrByMod = Wh_GetIntValue(L"psr2DisabledByMod", 0);
    if (g_settings.disableIntelPsr2) {
        if (!needPsrSet) {
            return;
        }
        int prompted = Wh_GetIntValue(L"psrPromptedOn", 0);
        if (!isSettingsChange && prompted != 0) {
            return;
        }
        if (WriteIntelPsr2Disable(intelSubkey, 1)) {
            Wh_SetIntValue(L"psrPromptedOn", 1);
            Wh_SetIntValue(L"psr2DisabledByMod", 1);
            Wh_Log(L"Set PSR2Disable=1 on Intel adapter; restart Windows to apply.");
        } else if (!isSettingsChange) {
            Wh_SetIntValue(L"psrPromptedOn", 1);
        }
    } else {
        Wh_SetIntValue(L"psrPromptedOn", 0);
        if (isSettingsChange && psrByMod != 0 && ReadIntelPsr2Disable(intelSubkey, &curPsr) && curPsr == 1) {
            if (WriteIntelPsr2Disable(intelSubkey, 0)) {
                Wh_SetIntValue(L"psr2DisabledByMod", 0);
                Wh_Log(L"Restored PSR2Disable=0 on Intel adapter; restart Windows to apply.");
            }
        }
    }
}

static bool ReadHkcuTransparency(DWORD* outVal) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                      0, KEY_QUERY_VALUE, &hKey) != ERROR_SUCCESS) {
        return false;
    }
    DWORD type = 0;
    DWORD data = 1;
    DWORD cb = sizeof(data);
    LONG res = RegQueryValueExW(hKey, L"EnableTransparency", nullptr, &type,
                                reinterpret_cast<LPBYTE>(&data), &cb);
    RegCloseKey(hKey);
    if (res == ERROR_SUCCESS && type == REG_DWORD) {
        *outVal = data;
        return true;
    }
    return false;
}

static bool WriteHkcuTransparency(DWORD val) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                      0, KEY_SET_VALUE, &hKey) != ERROR_SUCCESS) {
        return false;
    }
    LONG res = RegSetValueExW(hKey, L"EnableTransparency", 0, REG_DWORD,
                              reinterpret_cast<const BYTE*>(&val), sizeof(val));
    RegCloseKey(hKey);
    if (res == ERROR_SUCCESS) {
        SendNotifyMessageW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                           reinterpret_cast<LPARAM>(L"ImmersiveColorSet"));
        return true;
    }
    return false;
}

static void SyncTransparencySetting(bool isUninit) {
    int appliedByMod = Wh_GetIntValue(L"transparencyDisabledByMod", 0);

    if (!isUninit && g_settings.disableTransparencyEffects) {
        DWORD curVal = 1;
        if (ReadHkcuTransparency(&curVal) && curVal != 0) {
            if (appliedByMod == 0) {
                Wh_SetIntValue(L"origEnableTransparency", static_cast<int>(curVal));
            }
            if (WriteHkcuTransparency(0)) {
                Wh_SetIntValue(L"transparencyDisabledByMod", 1);
            }
        } else if (appliedByMod == 0) {
            Wh_SetIntValue(L"origEnableTransparency", 0);
        }
    } else if (appliedByMod != 0) {
        int origVal = Wh_GetIntValue(L"origEnableTransparency", 1);
        if (WriteHkcuTransparency(static_cast<DWORD>(origVal))) {
            Wh_SetIntValue(L"transparencyDisabledByMod", 0);
        }
    }
}

// ---------------------------------------------------------------------------
// DPI Awareness & Window Safety Helpers
// ---------------------------------------------------------------------------

static bool IsDpiUnawareWindow(HWND hwnd) {
    using GetWindowDpiAwarenessContext_t = HANDLE(WINAPI*)(HWND);
    using GetAwarenessFromDpiAwarenessContext_t = int(WINAPI*)(HANDLE);

    static HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    static auto pGetWindowDpiAwarenessContext =
        hUser32 ? reinterpret_cast<GetWindowDpiAwarenessContext_t>(
                      GetProcAddress(hUser32, "GetWindowDpiAwarenessContext"))
                : nullptr;
    static auto pGetAwarenessFromDpiAwarenessContext =
        hUser32 ? reinterpret_cast<GetAwarenessFromDpiAwarenessContext_t>(
                      GetProcAddress(hUser32, "GetAwarenessFromDpiAwarenessContext"))
                : nullptr;

    if (!pGetWindowDpiAwarenessContext || !pGetAwarenessFromDpiAwarenessContext) {
        return false;
    }

    HANDLE ctx = pGetWindowDpiAwarenessContext(hwnd);
    if (!ctx) {
        return false;
    }

    // DPI_AWARENESS_UNAWARE == 0. Cross-DPI SetWindowPos on GDI-scaled unaware apps
    // (such as fixed-canvas audio mixers) can stretch them vertically.
    return pGetAwarenessFromDpiAwarenessContext(ctx) == 0;
}

static bool IsTaskbarWindow(HWND hwnd) {
    WCHAR className[64];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) > 0) {
        return wcscmp(className, L"Shell_TrayWnd") == 0 ||
               wcscmp(className, L"Shell_SecondaryTrayWnd") == 0;
    }
    return false;
}

static bool IsCursorNearMonitorEdge(const RECT& rcMon, UINT edge, POINT pt) {
    switch (edge) {
        case ABE_BOTTOM:
            return pt.x >= rcMon.left && pt.x < rcMon.right &&
                   pt.y >= rcMon.bottom - kMouseWakeMarginPx && pt.y <= rcMon.bottom;
        case ABE_TOP:
            return pt.x >= rcMon.left && pt.x < rcMon.right &&
                   pt.y >= rcMon.top && pt.y <= rcMon.top + kMouseWakeMarginPx;
        case ABE_LEFT:
            return pt.y >= rcMon.top && pt.y < rcMon.bottom &&
                   pt.x >= rcMon.left && pt.x <= rcMon.left + kMouseWakeMarginPx;
        case ABE_RIGHT:
            return pt.y >= rcMon.top && pt.y < rcMon.bottom &&
                   pt.x >= rcMon.right - kMouseWakeMarginPx && pt.x <= rcMon.right;
        default:
            return false;
    }
}

static bool DetectParkedAutoHideEdge(const RECT& rcTray, const RECT& rcMon, UINT* outEdge) {
    if (rcTray.bottom > rcMon.bottom && rcTray.top < rcMon.bottom &&
        rcTray.top >= rcMon.bottom - kMaxTaskbarPeekPx) {
        *outEdge = ABE_BOTTOM;
        return true;
    }
    if (rcTray.top < rcMon.top && rcTray.bottom > rcMon.top &&
        rcTray.bottom <= rcMon.top + kMaxTaskbarPeekPx) {
        *outEdge = ABE_TOP;
        return true;
    }
    if (rcTray.left < rcMon.left && rcTray.right > rcMon.left &&
        rcTray.right <= rcMon.left + kMaxTaskbarPeekPx) {
        *outEdge = ABE_LEFT;
        return true;
    }
    if (rcTray.right > rcMon.right && rcTray.left < rcMon.right &&
        rcTray.left >= rcMon.right - kMaxTaskbarPeekPx) {
        *outEdge = ABE_RIGHT;
        return true;
    }
    return false;
}

static bool IsOffscreenOnMonitor(const RECT& rcTray, const RECT& rcMon) {
    return rcTray.top >= rcMon.bottom || rcTray.bottom <= rcMon.top ||
           rcTray.right <= rcMon.left || rcTray.left >= rcMon.right;
}

static void HideEdgeSealForMonitor(HMONITOR hMon);
static void HideAllEdgeSeals();
static void UpdateBottomEdgeSealForMonitor(HMONITOR hMon);

static void RestoreTaskbar(HWND hTray, TuckedTaskbarState& st) {
    if (!st.isTucked || !IsWindow(hTray)) {
        st.isTucked = false;
        return;
    }

    HMONITOR hMon = MonitorFromWindow(hTray, MONITOR_DEFAULTTONEAREST);
    if (hMon) {
        HideEdgeSealForMonitor(hMon);
    }
    SetWindowPos(hTray, nullptr, st.originalRect.left, st.originalRect.top, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
    st.isTucked = false;
    st.lastWakeTick = GetTickCount();
}

static void RestoreAllTuckedTaskbars() {
    for (auto& [hTray, st] : g_tuckedTaskbars) {
        RestoreTaskbar(hTray, st);
    }
    g_tuckedTaskbars.clear();
}

static void EnsureRetuckTimer(bool needed) {
    if (needed && g_retuckTimerId == 0) {
        g_retuckTimerId = SetTimer(nullptr, kRetuckTimerIdent, 250, nullptr);
    } else if (!needed && g_retuckTimerId != 0) {
        KillTimer(nullptr, g_retuckTimerId);
        g_retuckTimerId = 0;
    }
}

static void CheckAndSealTaskbar(HWND hTray) {
    if (!g_settings.sealHiddenAutoHideTaskbarEdge || !IsWindow(hTray) ||
        !IsWindowVisible(hTray)) {
        return;
    }

    RECT rcTray = {};
    if (!GetWindowRect(hTray, &rcTray)) {
        return;
    }

    HMONITOR hMon = MonitorFromWindow(hTray, MONITOR_DEFAULTTONEAREST);
    if (!hMon) {
        return;
    }

    MONITORINFO mi = {};
    mi.cbSize = sizeof(MONITORINFO);
    if (!GetMonitorInfoW(hMon, &mi)) {
        return;
    }

    auto& st = g_tuckedTaskbars[hTray];
    DWORD now = GetTickCount();

    UINT edge = ABE_BOTTOM;
    if (!DetectParkedAutoHideEdge(rcTray, mi.rcMonitor, &edge)) {
        if (!IsOffscreenOnMonitor(rcTray, mi.rcMonitor)) {
            st.isTucked = false;
        }
        st.monitorRect = mi.rcMonitor;
        return;
    }

    if (now - st.lastWakeTick < kTaskbarWakeCooldownMs) {
        return;
    }

    POINT pt = {};
    if (GetCursorPos(&pt) && IsCursorNearMonitorEdge(mi.rcMonitor, edge, pt)) {
        return;
    }

    if (now - st.lastTuckTick < 150) {
        return;
    }

    int width = rcTray.right - rcTray.left;
    int height = rcTray.bottom - rcTray.top;
    int targetX = rcTray.left;
    int targetY = rcTray.top;

    switch (edge) {
        case ABE_BOTTOM:
            targetY = mi.rcMonitor.bottom;
            break;
        case ABE_TOP:
            targetY = mi.rcMonitor.top - height;
            break;
        case ABE_LEFT:
            targetX = mi.rcMonitor.left - width;
            break;
        case ABE_RIGHT:
            targetX = mi.rcMonitor.right;
            break;
    }

    st.originalRect = rcTray;
    st.monitorRect = mi.rcMonitor;
    st.edge = edge;
    st.lastTuckTick = now;

    if (SetWindowPos(hTray, nullptr, targetX, targetY, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING)) {
        st.isTucked = true;
    }
    UpdateBottomEdgeSealForMonitor(hMon);
}

static LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && wParam == WM_MOUSEMOVE && g_settings.sealHiddenAutoHideTaskbarEdge) {
        const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        for (const auto& [hTray, st] : g_tuckedTaskbars) {
            if ((st.isTucked || st.edge == ABE_BOTTOM) &&
                IsCursorNearMonitorEdge(st.monitorRect, st.edge, ms->pt)) {
                PostThreadMessageW(g_workerThreadId, kWakeTaskbarMsg,
                                   reinterpret_cast<WPARAM>(hTray), 0);
                break;
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

static void SyncTaskbarSealingHook() {
    if (g_settings.sealHiddenAutoHideTaskbarEdge) {
        if (!g_mouseHook) {
            g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc,
                                            GetModuleHandleW(nullptr), 0);
            if (!g_mouseHook) {
                Wh_Log(L"SetWindowsHookExW(WH_MOUSE_LL) failed: %u", GetLastError());
            }
        }
    } else {
        if (g_mouseHook) {
            UnhookWindowsHookEx(g_mouseHook);
            g_mouseHook = nullptr;
        }
        EnsureRetuckTimer(false);
        HideAllEdgeSeals();
        RestoreAllTuckedTaskbars();
    }
}

// ---------------------------------------------------------------------------
// Window Geometry Inspection & Clamping
// ---------------------------------------------------------------------------

static bool HasAutoHideTaskbarOnEdge(HMONITOR hMon, UINT edge) {
    MONITORINFO mi = {};
    mi.cbSize = sizeof(MONITORINFO);
    if (!GetMonitorInfoW(hMon, &mi)) {
        return false;
    }

    APPBARDATA abd = {};
    abd.cbSize = sizeof(APPBARDATA);
    abd.uEdge = edge;
    abd.rc = mi.rcMonitor;

    HWND hAutoHide = (HWND)SHAppBarMessage(ABM_GETAUTOHIDEBAREX, &abd);
    return hAutoHide != nullptr;
}

static bool IsShellOrDesktopWindow(HWND hwnd) {
    WCHAR className[64];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) > 0) {
        if (wcscmp(className, L"Progman") == 0 ||
            wcscmp(className, L"WorkerW") == 0 ||
            wcscmp(className, L"Shell_TrayWnd") == 0 ||
            wcscmp(className, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// Bottom Client-Gap Detection & Color Sampling (Auto-Hide Chromium Fix)
// ---------------------------------------------------------------------------

static bool IsWindowCloaked(HWND hwnd) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
           cloaked != 0;
}

static bool IsEdgeSealWindowClass(HWND hwnd) {
    WCHAR className[64];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) > 0) {
        return wcscmp(className, L"EdgeNoBleedSealBar") == 0;
    }
    return false;
}

static bool IsNonBlockingOverlayWindow(HWND hwnd) {
    if (IsWindowCloaked(hwnd)) {
        return true;
    }
    WCHAR className[64];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) > 0) {
        if (wcscmp(className, L"VirtualDesktopGestureSwitcher") == 0) {
            return true;
        }
    }
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    return (exStyle & WS_EX_TRANSPARENT) != 0 &&
           (exStyle & (WS_EX_TOOLWINDOW | WS_EX_LAYERED)) != 0;
}

static bool IsEligibleMaximizedWindow(HWND hwnd, HMONITOR targetMon) {
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd) ||
        !IsZoomed(hwnd) || IsWindowCloaked(hwnd)) {
        return false;
    }
    if (IsShellOrDesktopWindow(hwnd) || IsTaskbarWindow(hwnd) || IsEdgeSealWindowClass(hwnd)) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_THICKFRAME) == 0 || (style & WS_MAXIMIZEBOX) == 0) {
        return false;
    }
    if (IsDpiUnawareWindow(hwnd)) {
        return false;
    }
    return MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) == targetMon;
}

static bool GetMaximizedBottomClientGap(HWND hwnd, const RECT& rcMon, int* outClientBottom) {
    RECT rcFrame = {};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rcFrame, sizeof(rcFrame)))) {
        return false;
    }
    // Only apply to windows snapped/maximized to the full monitor height, not F11 fullscreen.
    if (std::abs(rcFrame.bottom - rcMon.bottom) > 2 || rcFrame.top > rcMon.top + 2) {
        return false;
    }

    RECT rcClient = {};
    POINT ptOrigin = {0, 0};
    if (!GetClientRect(hwnd, &rcClient) || !ClientToScreen(hwnd, &ptOrigin)) {
        return false;
    }

    int clientBottom = ptOrigin.y + rcClient.bottom;
    int gap = rcMon.bottom - clientBottom;
    if (gap >= 1 && gap <= 4) {
        *outClientBottom = clientBottom;
        return true;
    }
    return false;
}

static COLORREF SampleWindowBottomEdgeColor(const RECT& rcMon, int sampleY) {
    int width = rcMon.right - rcMon.left;
    if (width <= 0) {
        return RGB(0, 0, 0);
    }

    HDC hdcScreen = GetDC(nullptr);
    if (!hdcScreen) {
        return RGB(0, 0, 0);
    }

    constexpr int kSamples = 9;
    COLORREF samples[kSamples] = {};
    int counts[kSamples] = {};
    int validCount = 0;

    for (int i = 0; i < kSamples; i++) {
        int x = rcMon.left + ((width * (i + 1)) / (kSamples + 1));
        COLORREF c = GetPixel(hdcScreen, x, sampleY);
        if (c != CLR_INVALID) {
            samples[validCount++] = c;
        }
    }
    ReleaseDC(nullptr, hdcScreen);

    if (validCount == 0) {
        return RGB(0, 0, 0);
    }

    int bestIdx = 0;
    int bestCount = 0;
    for (int i = 0; i < validCount; i++) {
        int freq = 0;
        for (int j = 0; j < validCount; j++) {
            if (samples[i] == samples[j]) {
                freq++;
            }
        }
        counts[i] = freq;
        if (counts[i] > bestCount) {
            bestCount = counts[i];
            bestIdx = i;
        }
    }

    return samples[bestIdx];
}

struct EdgeSealWindowState {
    HWND hwndSeal = nullptr;
    RECT lastBounds = {};
    COLORREF lastColor = RGB(0, 0, 0);
    bool visible = false;
};

static std::unordered_map<HMONITOR, EdgeSealWindowState> g_edgeSealWindows;
static ATOM g_edgeSealClassAtom = 0;
constexpr const WCHAR* kEdgeSealClassName = L"EdgeNoBleedSealBar";

static LRESULT CALLBACK EdgeSealWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_ERASEBKGND) {
        return 1;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps = {};
        HDC hdc = BeginPaint(hwnd, &ps);
        COLORREF color = static_cast<COLORREF>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        HBRUSH brush = CreateSolidBrush(color);
        if (brush) {
            FillRect(hdc, &ps.rcPaint, brush);
            DeleteObject(brush);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (msg == WM_NCHITTEST) {
        return HTTRANSPARENT;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static bool EnsureEdgeSealWindowClass() {
    if (g_edgeSealClassAtom != 0) {
        return true;
    }
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = EdgeSealWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kEdgeSealClassName;
    g_edgeSealClassAtom = RegisterClassExW(&wc);
    return g_edgeSealClassAtom != 0;
}

static HWND EnsureEdgeSealWindow(HMONITOR hMon) {
    auto& state = g_edgeSealWindows[hMon];
    if (state.hwndSeal && IsWindow(state.hwndSeal)) {
        return state.hwndSeal;
    }
    if (!EnsureEdgeSealWindowClass()) {
        return nullptr;
    }
    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT |
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kEdgeSealClassName,
        L"",
        WS_POPUP,
        0, 0, 0, 0,
        nullptr, nullptr, GetModuleHandleW(nullptr), nullptr
    );
    if (hwnd) {
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        state.hwndSeal = hwnd;
        state.visible = false;
    }
    return hwnd;
}

static void HideEdgeSealForMonitor(HMONITOR hMon) {
    auto it = g_edgeSealWindows.find(hMon);
    if (it != g_edgeSealWindows.end() && it->second.visible && IsWindow(it->second.hwndSeal)) {
        ShowWindow(it->second.hwndSeal, SW_HIDE);
        it->second.visible = false;
    }
}

static void HideAllEdgeSeals() {
    for (auto& [hMon, state] : g_edgeSealWindows) {
        if (state.visible && IsWindow(state.hwndSeal)) {
            ShowWindow(state.hwndSeal, SW_HIDE);
        }
        state.visible = false;
    }
}

static void DestroyAllEdgeSeals() {
    for (auto& [hMon, state] : g_edgeSealWindows) {
        if (state.hwndSeal && IsWindow(state.hwndSeal)) {
            DestroyWindow(state.hwndSeal);
        }
    }
    g_edgeSealWindows.clear();
    if (g_edgeSealClassAtom != 0) {
        UnregisterClassW(kEdgeSealClassName, GetModuleHandleW(nullptr));
        g_edgeSealClassAtom = 0;
    }
}

static HWND FindTopMaximizedWindowOnMonitor(HMONITOR hMon, const RECT& stripRect) {
    for (HWND hwnd = GetTopWindow(nullptr); hwnd != nullptr; hwnd = GetWindow(hwnd, GW_HWNDNEXT)) {
        if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
            continue;
        }
        if (IsEdgeSealWindowClass(hwnd) || IsTaskbarWindow(hwnd) ||
            IsShellOrDesktopWindow(hwnd) || IsNonBlockingOverlayWindow(hwnd)) {
            continue;
        }
        if (IsEligibleMaximizedWindow(hwnd, hMon)) {
            return hwnd;
        }
        // If a non-maximized floating window covers the bottom strip, avoid sealing over it.
        if (MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) == hMon) {
            RECT rcWin = {};
            RECT rcDummy = {};
            if (GetWindowRect(hwnd, &rcWin) && IntersectRect(&rcDummy, &rcWin, &stripRect)) {
                return nullptr;
            }
        }
    }
    return nullptr;
}

static void UpdateBottomEdgeSealForMonitor(HMONITOR hMon) {
    if (!g_settings.sealHiddenAutoHideTaskbarEdge) {
        HideEdgeSealForMonitor(hMon);
        return;
    }

    MONITORINFO mi = {};
    mi.cbSize = sizeof(MONITORINFO);
    if (!GetMonitorInfoW(hMon, &mi)) {
        HideEdgeSealForMonitor(hMon);
        return;
    }

    POINT pt = {};
    if (GetCursorPos(&pt) && IsCursorNearMonitorEdge(mi.rcMonitor, ABE_BOTTOM, pt)) {
        HideEdgeSealForMonitor(hMon);
        return;
    }

    // Never show the seal strip if the taskbar on this monitor is currently open or waking.
    DWORD now = GetTickCount();
    for (const auto& [hTray, st] : g_tuckedTaskbars) {
        if (!IsWindow(hTray)) {
            continue;
        }
        if (MonitorFromWindow(hTray, MONITOR_DEFAULTTONEAREST) == hMon) {
            if (!st.isTucked) {
                RECT rcTray = {};
                if (GetWindowRect(hTray, &rcTray) && !IsOffscreenOnMonitor(rcTray, mi.rcMonitor)) {
                    UINT edge = 0;
                    if (!DetectParkedAutoHideEdge(rcTray, mi.rcMonitor, &edge)) {
                        HideEdgeSealForMonitor(hMon);
                        return;
                    }
                }
            }
            if (now - st.lastWakeTick < kTaskbarWakeCooldownMs) {
                HideEdgeSealForMonitor(hMon);
                return;
            }
        }
    }

    RECT probeStrip = {mi.rcMonitor.left, mi.rcMonitor.bottom - 4, mi.rcMonitor.right, mi.rcMonitor.bottom};
    HWND hMax = FindTopMaximizedWindowOnMonitor(hMon, probeStrip);
    if (!hMax) {
        HideEdgeSealForMonitor(hMon);
        return;
    }

    int clientBottom = 0;
    if (!GetMaximizedBottomClientGap(hMax, mi.rcMonitor, &clientBottom)) {
        HideEdgeSealForMonitor(hMon);
        return;
    }

    HWND hSeal = EnsureEdgeSealWindow(hMon);
    if (!hSeal) {
        return;
    }

    auto& state = g_edgeSealWindows[hMon];
    RECT targetBounds = {mi.rcMonitor.left, clientBottom, mi.rcMonitor.right, mi.rcMonitor.bottom};
    COLORREF edgeColor = SampleWindowBottomEdgeColor(mi.rcMonitor, clientBottom - 2);

    bool boundsChanged = !EqualRect(&state.lastBounds, &targetBounds);
    bool colorChanged = (state.lastColor != edgeColor);

    if (colorChanged) {
        SetWindowLongPtrW(hSeal, GWLP_USERDATA, static_cast<LONG_PTR>(edgeColor));
        state.lastColor = edgeColor;
    }

    if (!state.visible || boundsChanged) {
        SetWindowPos(
            hSeal, HWND_TOPMOST,
            targetBounds.left, targetBounds.top,
            targetBounds.right - targetBounds.left,
            targetBounds.bottom - targetBounds.top,
            SWP_NOACTIVATE | SWP_SHOWWINDOW
        );
        state.lastBounds = targetBounds;
        state.visible = true;
    }

    if (colorChanged || boundsChanged) {
        InvalidateRect(hSeal, nullptr, TRUE);
    }
}

static BOOL CALLBACK RefreshSealMonitorProc(HMONITOR hMon, HDC, LPRECT, LPARAM) {
    UpdateBottomEdgeSealForMonitor(hMon);
    return TRUE;
}

static void RefreshAllBottomEdgeSeals() {
    if (!g_settings.sealHiddenAutoHideTaskbarEdge) {
        HideAllEdgeSeals();
        return;
    }
    EnumDisplayMonitors(nullptr, nullptr, RefreshSealMonitorProc, 0);
}

static void CheckAndClampWindow(HWND hwnd) {
    // Only inspect top-level windows
    if (GetAncestor(hwnd, GA_ROOT) != hwnd) {
        return;
    }

    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return;
    }

    // Reset adjustment count if window is no longer maximized
    if (!IsZoomed(hwnd)) {
        auto it = g_adjustStates.find(hwnd);
        if (it != g_adjustStates.end()) {
            it->second.adjustCount = 0;
        }
        return;
    }

    if (IsShellOrDesktopWindow(hwnd) || IsEdgeSealWindowClass(hwnd) || IsWindowCloaked(hwnd)) {
        return;
    }

    // Protect fixed-size / custom-canvas windows without standard resize/maximize styles.
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_THICKFRAME) == 0 || (style & WS_MAXIMIZEBOX) == 0) {
        return;
    }

    // Skip DPI-unaware windows so cross-DPI SetWindowPos never stretches GDI-scaled UIs.
    if (IsDpiUnawareWindow(hwnd)) {
        return;
    }

    DWORD now = GetTickCount();
    auto& state = g_adjustStates[hwnd];

    // Throttle adjustments per window to avoid rapid updates
    if (now - state.lastAdjustTick < 250) {
        return;
    }

    // Break potential loops if an application resists external sizing
    if (state.adjustCount >= 3) {
        return;
    }

    HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!hMon) {
        return;
    }

    MONITORINFO mi = {};
    mi.cbSize = sizeof(MONITORINFO);
    if (!GetMonitorInfoW(hMon, &mi)) {
        return;
    }

    RECT rcFrame = {};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rcFrame, sizeof(rcFrame)))) {
        return;
    }

    int adjustBottom = 0;
    int adjustRight = 0;
    int adjustLeft = 0;
    int adjustTop = 0;

    // Bottom edge check: compute gap first, query taskbar only if gap in range
    if (g_settings.clampBottom) {
        int gapBottom = mi.rcWork.bottom - rcFrame.bottom;
        if (gapBottom > 0 && gapBottom <= g_settings.maxGapCompensationPx) {
            bool skipBottom = g_settings.preserveAutoHideTaskbar && !g_settings.sealHiddenAutoHideTaskbarEdge && HasAutoHideTaskbarOnEdge(hMon, ABE_BOTTOM);
            if (!skipBottom) {
                adjustBottom = gapBottom;
            }
        }
    }

    // Side edges check
    if (g_settings.clampSides) {
        int gapLeft = rcFrame.left - mi.rcWork.left;
        if (gapLeft > 0 && gapLeft <= g_settings.maxGapCompensationPx) {
            bool skipLeft = g_settings.preserveAutoHideTaskbar && !g_settings.sealHiddenAutoHideTaskbarEdge && HasAutoHideTaskbarOnEdge(hMon, ABE_LEFT);
            if (!skipLeft) {
                adjustLeft = gapLeft;
            }
        }

        int gapRight = mi.rcWork.right - rcFrame.right;
        if (gapRight > 0 && gapRight <= g_settings.maxGapCompensationPx) {
            bool skipRight = g_settings.preserveAutoHideTaskbar && !g_settings.sealHiddenAutoHideTaskbarEdge && HasAutoHideTaskbarOnEdge(hMon, ABE_RIGHT);
            if (!skipRight) {
                adjustRight = gapRight;
            }
        }
    }

    // Top edge check
    if (g_settings.clampTop) {
        int gapTop = rcFrame.top - mi.rcWork.top;
        if (gapTop > 0 && gapTop <= g_settings.maxGapCompensationPx) {
            bool skipTop = g_settings.preserveAutoHideTaskbar && !g_settings.sealHiddenAutoHideTaskbarEdge && HasAutoHideTaskbarOnEdge(hMon, ABE_TOP);
            if (!skipTop) {
                adjustTop = gapTop;
            }
        }
    }

    if (adjustBottom > 0 || adjustRight > 0 || adjustLeft > 0 || adjustTop > 0) {
        RECT rcWindow = {};
        if (!GetWindowRect(hwnd, &rcWindow)) {
            return;
        }

        state.lastAdjustTick = now;
        state.adjustCount++;

        int newLeft = rcWindow.left - adjustLeft;
        int newTop = rcWindow.top - adjustTop;
        int newWidth = (rcWindow.right - rcWindow.left) + adjustLeft + adjustRight;
        int newHeight = (rcWindow.bottom - rcWindow.top) + adjustTop + adjustBottom;

        SetWindowPos(hwnd, nullptr, newLeft, newTop, newWidth, newHeight,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
    }
}

static BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    if (IsTaskbarWindow(hwnd)) {
        CheckAndSealTaskbar(hwnd);
    } else {
        CheckAndClampWindow(hwnd);
    }
    return TRUE;
}

static void CALLBACK WinEventProc(
    HWINEVENTHOOK hWinEventHook,
    DWORD event,
    HWND hwnd,
    LONG idObject,
    LONG idChild,
    DWORD idEventThread,
    DWORD dwmsEventTime
) {
    if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF && hwnd) {
        if (event == EVENT_OBJECT_DESTROY) {
            g_adjustStates.erase(hwnd);
            g_tuckedTaskbars.erase(hwnd);
        } else if (IsTaskbarWindow(hwnd)) {
            CheckAndSealTaskbar(hwnd);
        } else if (!IsEdgeSealWindowClass(hwnd)) {
            CheckAndClampWindow(hwnd);
            if (g_settings.sealHiddenAutoHideTaskbarEdge &&
                (event == EVENT_SYSTEM_FOREGROUND || event == EVENT_SYSTEM_MOVESIZEEND ||
                 (event == EVENT_OBJECT_SHOW && IsZoomed(hwnd)) ||
                 (event == EVENT_OBJECT_LOCATIONCHANGE && hwnd == GetForegroundWindow()))) {
                HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
                if (hMon) {
                    UpdateBottomEdgeSealForMonitor(hMon);
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Worker Thread with Message Loop
// ---------------------------------------------------------------------------

static DWORD WINAPI WorkerThread(LPVOID param) {
    constexpr std::pair<DWORD, DWORD> kEventRanges[] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND},
        {EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY},
    };

    for (const auto& [first, last] : kEventRanges) {
        HWINEVENTHOOK hook = SetWinEventHook(
            first,
            last,
            nullptr,
            WinEventProc,
            0,
            0,
            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS
        );
        if (hook) {
            g_winEventHooks.push_back(hook);
        } else {
            Wh_Log(L"SetWinEventHook failed: %u", GetLastError());
        }
    }

    SyncTaskbarSealingHook();
    EnumWindows(EnumWindowsProc, 0);
    RefreshAllBottomEdgeSeals();

    // Signal ready to WhTool_ModInit
    SetEvent((HANDLE)param);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == kReloadSettingsMsg) {
            LoadSettings();
            SyncTaskbarSealingHook();
            SyncHardwareDisplayTweaks(true);
            SyncTransparencySetting(false);
            EnumWindows(EnumWindowsProc, 0);
            RefreshAllBottomEdgeSeals();
            continue;
        }
        if (!msg.hwnd && msg.message == kWakeTaskbarMsg) {
            HWND hTray = reinterpret_cast<HWND>(msg.wParam);
            HMONITOR hMon = IsWindow(hTray) ? MonitorFromWindow(hTray, MONITOR_DEFAULTTONEAREST) : nullptr;
            if (hMon) {
                HideEdgeSealForMonitor(hMon);
            }
            auto it = g_tuckedTaskbars.find(hTray);
            if (it != g_tuckedTaskbars.end()) {
                if (it->second.isTucked) {
                    RestoreTaskbar(hTray, it->second);
                } else {
                    it->second.lastWakeTick = GetTickCount();
                }
                EnsureRetuckTimer(true);
            }
            continue;
        }
        if (!msg.hwnd && msg.message == WM_TIMER && msg.wParam == g_retuckTimerId) {
            if (!g_settings.sealHiddenAutoHideTaskbarEdge) {
                EnsureRetuckTimer(false);
                continue;
            }
            DWORD now = GetTickCount();
            bool anyPending = false;
            for (auto& [hTray, st] : g_tuckedTaskbars) {
                if (!st.isTucked && IsWindow(hTray)) {
                    if (now - st.lastWakeTick < kTaskbarWakeCooldownMs) {
                        anyPending = true;
                        continue;
                    }
                    CheckAndSealTaskbar(hTray);
                    if (HMONITOR hMon = MonitorFromWindow(hTray, MONITOR_DEFAULTTONEAREST)) {
                        UpdateBottomEdgeSealForMonitor(hMon);
                    }
                    if (!st.isTucked) {
                        RECT rcTray = {};
                        if (GetWindowRect(hTray, &rcTray)) {
                            UINT dummyEdge = 0;
                            if (DetectParkedAutoHideEdge(rcTray, st.monitorRect, &dummyEdge)) {
                                anyPending = true;
                            }
                        }
                    }
                }
            }
            if (!anyPending) {
                EnsureRetuckTimer(false);
            }
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    EnsureRetuckTimer(false);
    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    DestroyAllEdgeSeals();
    RestoreAllTuckedTaskbars();

    for (HWINEVENTHOOK hook : g_winEventHooks) {
        UnhookWinEvent(hook);
    }
    g_winEventHooks.clear();
    g_adjustStates.clear();

    return 0;
}

// ---------------------------------------------------------------------------
// Tool Mod Lifecycle Callbacks
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Initializing Edge No Bleed Tool Process");
    LoadSettings();
    SyncHardwareDisplayTweaks(false);
    SyncTransparencySetting(false);

    HANDLE readyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!readyEvent) {
        return FALSE;
    }

    g_workerThread = CreateThread(nullptr, 0, WorkerThread, readyEvent, 0, &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        CloseHandle(readyEvent);
        return FALSE;
    }

    WaitForSingleObject(readyEvent, INFINITE);
    CloseHandle(readyEvent);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"Posting reload settings message to worker thread");
    if (g_workerThreadId) {
        PostThreadMessage(g_workerThreadId, kReloadSettingsMsg, 0, 0);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninitializing Edge No Bleed Tool Process");
    SyncTransparencySetting(true);
    if (g_workerThread && g_workerThreadId) {
        PostThreadMessage(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        g_workerThreadId = 0;
    }
}

static bool IsWindhawkHostProcess() {
    WCHAR exePath[MAX_PATH] = {};
    DWORD len = GetModuleFileNameW(nullptr, exePath, ARRAYSIZE(exePath));
    if (len == 0 || len >= ARRAYSIZE(exePath)) {
        return false;
    }
    const WCHAR* fileName = wcsrchr(exePath, L'\\');
    fileName = fileName ? fileName + 1 : exePath;
    return _wcsicmp(fileName, L"windhawk.exe") == 0;
}

// ---------------------------------------------------------------------------
// Tool-mod launcher boilerplate (verbatim from Windhawk wiki)
// ---------------------------------------------------------------------------

// clang-format off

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
    if (!IsWindhawkHostProcess()) {
        return FALSE;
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

// clang-format on
