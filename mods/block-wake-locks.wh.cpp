// ==WindhawkMod==
// @id              block-wake-locks
// @name            Block Wake Locks
// @description     Prevent apps from blocking display off or system sleep via wake locks, with per-flag, battery-only, and background-only filters
// @version         1.0.0
// @author          Dingtaiqi
// @github          https://github.com/Dingtaiqi
// @include         *
// @exclude         windhawk.exe
// @exclude         windhawk-mod.exe
// @exclude         vlc.exe
// @exclude         mpv.exe
// @exclude         obs64.exe
// @license         MIT
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Block Wake Locks

Prevents applications from keeping your display turned on or preventing your PC
from entering sleep via Windows wake-lock APIs.

Many desktop apps, browsers, Electron apps, and paused games hold display or
system wake locks even when idle or in the background, risking OLED burn-in and
draining laptop batteries. This mod lets you selectively block those wake locks
without requiring elevated `powercfg /requestsoverride` commands.

## Features

- **Per-type wake-lock control**: Independently block display wake locks
  (`ES_DISPLAY_REQUIRED` / `PowerRequestDisplayRequired`), system sleep wake
  locks (`ES_SYSTEM_REQUIRED` / `PowerRequestSystemRequired`), Modern Standby
  execution requests (`PowerRequestExecutionRequired`, which also implies
  `PowerRequestSystemRequired` on PCs without Modern Standby), and away mode
  requests (`ES_AWAYMODE_REQUIRED` / `PowerRequestAwayModeRequired`).
- **Battery-only mode**: Optionally block wake locks only while running on
  battery power and allow normal behavior when plugged into AC power.
- **Background-only mode**: Optionally allow an app to keep the display or
  system awake while one of its windows is in the foreground, while blocking
  wake locks requested in the background.
- **Live settings reload**: Changes apply immediately without restarting apps.

## Process targeting

Common media players and screen recorders (`vlc.exe`, `mpv.exe`, `obs64.exe`)
are excluded by default.

To customize which applications are targeted, open the mod's **Advanced** tab
in Windhawk:

- To let an app keep its wake locks, add it to **Custom process exclusion
  list**.
- To target only specific apps, enable **Ignore mod inclusion/exclusion lists**
  and add those apps to **Custom process inclusion list**.

Using these lists prevents the mod from loading into excluded processes at all.

## How it works

The mod hooks the documented Win32 power-request APIs in `kernelbase.dll` (with
fallback to `kernel32.dll`):

- `SetThreadExecutionState`: Strips blocked flags from requests while allowing
  unblocked flags and wake-lock release calls (`ES_CONTINUOUS`) to pass through.
- `PowerSetRequest`, `PowerClearRequest`, and `PowerCreateRequest`: Suppresses
  blocked power request types while maintaining balanced per-handle reference
  counts so subsequent `PowerClearRequest` calls behave consistently.

## Notes and limitations

- Wake locks already held by a running app before the mod is enabled or before
  settings change will remain active until the app updates its wake lock or is
  restarted.
- **Only on battery** and **Only when app is in background** are evaluated at
  the moment an app requests a wake lock; a continuous lock that was already
  granted or blocked does not change retroactively until the app updates it.
- Kernel-level driver wake locks (such as active audio streams or hardware
  devices) are managed outside user-mode processes and are not affected by this
  mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- blockDisplayWakeLocks: true
  $name: Block display wake locks
  $description: >-
    Prevent targeted apps from keeping the monitor turned on
    (ES_DISPLAY_REQUIRED and PowerRequestDisplayRequired).
- blockSystemWakeLocks: true
  $name: Block system sleep wake locks
  $description: >-
    Prevent targeted apps from keeping the PC awake
    (ES_SYSTEM_REQUIRED and PowerRequestSystemRequired).
- blockExecutionWakeLocks: false
  $name: Block Modern Standby execution wake locks
  $description: >-
    Also block PowerRequestExecutionRequired, which prevents process suspension
    on Modern Standby systems. On PCs without Modern Standby (traditional S3
    sleep), PowerRequestExecutionRequired implies PowerRequestSystemRequired.
    Disabled by default to avoid interrupting background audio or downloads.
- blockAwayModeWakeLocks: false
  $name: Block away mode wake locks
  $description: >-
    Also block ES_AWAYMODE_REQUIRED and PowerRequestAwayModeRequired.
- onlyOnBattery: false
  $name: Only block on battery power
  $description: >-
    When enabled, wake locks are only blocked while running on battery power
    and allowed normally on AC power.
- onlyWhenBackground: false
  $name: Only block when app is in the background
  $description: >-
    Allow an app to request wake locks while one of its windows is in the
    foreground, and block wake locks requested while it is in the background.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>

#include <atomic>
#include <cstdint>
#include <functional>
#include <unordered_map>

namespace {

constexpr uint32_t kFlagBlockDisplay = 1u << 0;
constexpr uint32_t kFlagBlockSystem = 1u << 1;
constexpr uint32_t kFlagBlockExecution = 1u << 2;
constexpr uint32_t kFlagBlockAwayMode = 1u << 3;
constexpr uint32_t kFlagOnlyOnBattery = 1u << 4;
constexpr uint32_t kFlagOnlyWhenBackground = 1u << 5;

constexpr uint32_t kAnyBlockMask = kFlagBlockDisplay | kFlagBlockSystem |
                                   kFlagBlockExecution | kFlagBlockAwayMode;

constexpr size_t kMaxTrackedPowerRequests = 4096;

std::atomic<uint32_t> g_configFlags{0};

struct PowerRequestKey {
    HANDLE handle;
    POWER_REQUEST_TYPE type;

    bool operator==(const PowerRequestKey& other) const {
        return handle == other.handle && type == other.type;
    }
};

struct PowerRequestKeyHash {
    size_t operator()(const PowerRequestKey& key) const {
        size_t h1 = std::hash<void*>{}(key.handle);
        size_t h2 = std::hash<int>{}(static_cast<int>(key.type));
        return h1 ^ (h2 + 0x9e3779b9u + (h1 << 6) + (h1 >> 2));
    }
};

SRWLOCK g_powerRequestsLock = SRWLOCK_INIT;
std::unordered_map<PowerRequestKey, uint32_t, PowerRequestKeyHash>
    g_suppressedPowerRequests;

class LastErrorGuard {
   public:
    LastErrorGuard() : m_lastError(GetLastError()) {}
    ~LastErrorGuard() { SetLastError(m_lastError); }
    LastErrorGuard(const LastErrorGuard&) = delete;
    LastErrorGuard& operator=(const LastErrorGuard&) = delete;

   private:
    DWORD m_lastError;
};

void LoadSettings() {
    uint32_t flags = 0;
    if (Wh_GetIntSetting(L"blockDisplayWakeLocks") != 0) {
        flags |= kFlagBlockDisplay;
    }
    if (Wh_GetIntSetting(L"blockSystemWakeLocks") != 0) {
        flags |= kFlagBlockSystem;
    }
    if (Wh_GetIntSetting(L"blockExecutionWakeLocks") != 0) {
        flags |= kFlagBlockExecution;
    }
    if (Wh_GetIntSetting(L"blockAwayModeWakeLocks") != 0) {
        flags |= kFlagBlockAwayMode;
    }
    if (Wh_GetIntSetting(L"onlyOnBattery") != 0) {
        flags |= kFlagOnlyOnBattery;
    }
    if (Wh_GetIntSetting(L"onlyWhenBackground") != 0) {
        flags |= kFlagOnlyWhenBackground;
    }

    g_configFlags.store(flags, std::memory_order_release);
    Wh_Log(L"Loaded settings: flags=0x%02X", flags);
}

bool ShouldBlockNow(uint32_t cfg) {
    if (cfg & kFlagOnlyOnBattery) {
        SYSTEM_POWER_STATUS sps{};
        if (!GetSystemPowerStatus(&sps) || sps.ACLineStatus != 0) {
            return false;
        }
    }

    if (cfg & kFlagOnlyWhenBackground) {
        HWND fgWindow = GetForegroundWindow();
        if (fgWindow) {
            DWORD fgPid = 0;
            GetWindowThreadProcessId(fgWindow, &fgPid);
            if (fgPid == GetCurrentProcessId()) {
                return false;
            }
        }
    }

    return true;
}

bool IsPowerRequestTypeBlocked(uint32_t cfg, POWER_REQUEST_TYPE requestType) {
    switch (requestType) {
        case PowerRequestDisplayRequired:
            return (cfg & kFlagBlockDisplay) != 0;
        case PowerRequestSystemRequired:
            return (cfg & kFlagBlockSystem) != 0;
        case PowerRequestAwayModeRequired:
            return (cfg & kFlagBlockAwayMode) != 0;
        case PowerRequestExecutionRequired:
            return (cfg & kFlagBlockExecution) != 0;
        default:
            return false;
    }
}

using SetThreadExecutionState_t = decltype(&SetThreadExecutionState);
SetThreadExecutionState_t SetThreadExecutionState_Original;

EXECUTION_STATE WINAPI SetThreadExecutionState_Hook(EXECUTION_STATE esFlags) {
    uint32_t cfg = g_configFlags.load(std::memory_order_acquire);

    EXECUTION_STATE blockedMask = 0;
    if (cfg & kFlagBlockDisplay) {
        blockedMask |= ES_DISPLAY_REQUIRED;
    }
    if (cfg & kFlagBlockSystem) {
        blockedMask |= ES_SYSTEM_REQUIRED;
    }
    if (cfg & kFlagBlockAwayMode) {
        blockedMask |= ES_AWAYMODE_REQUIRED;
    }

    if ((esFlags & blockedMask) != 0) {
        bool shouldBlock = false;
        {
            LastErrorGuard lastErrorGuard;
            shouldBlock = ShouldBlockNow(cfg);
        }

        if (shouldBlock) {
            EXECUTION_STATE filtered = esFlags & ~blockedMask;
            Wh_Log(L"Blocked SetThreadExecutionState(0x%08lX) -> 0x%08lX",
                   static_cast<unsigned long>(esFlags),
                   static_cast<unsigned long>(filtered));

            if (filtered == 0) {
                // One-shot pulse had all flags blocked; do not pass 0 to the
                // OS because SetThreadExecutionState(0) fails with error.
                return ES_CONTINUOUS;
            }

            return SetThreadExecutionState_Original(filtered);
        }
    }

    return SetThreadExecutionState_Original(esFlags);
}

using PowerCreateRequest_t = decltype(&PowerCreateRequest);
PowerCreateRequest_t PowerCreateRequest_Original;

HANDLE WINAPI PowerCreateRequest_Hook(PREASON_CONTEXT Context) {
    HANDLE handle = PowerCreateRequest_Original(Context);
    if (handle && handle != INVALID_HANDLE_VALUE) {
        AcquireSRWLockExclusive(&g_powerRequestsLock);
        g_suppressedPowerRequests.erase({handle, PowerRequestDisplayRequired});
        g_suppressedPowerRequests.erase({handle, PowerRequestSystemRequired});
        g_suppressedPowerRequests.erase({handle, PowerRequestAwayModeRequired});
        g_suppressedPowerRequests.erase(
            {handle, PowerRequestExecutionRequired});
        ReleaseSRWLockExclusive(&g_powerRequestsLock);
    }
    return handle;
}

using PowerSetRequest_t = decltype(&PowerSetRequest);
PowerSetRequest_t PowerSetRequest_Original;

BOOL WINAPI PowerSetRequest_Hook(HANDLE PowerRequest,
                                 POWER_REQUEST_TYPE RequestType) {
    if (PowerRequest && PowerRequest != INVALID_HANDLE_VALUE) {
        uint32_t cfg = g_configFlags.load(std::memory_order_acquire);
        if (IsPowerRequestTypeBlocked(cfg, RequestType)) {
            bool shouldBlock = false;
            {
                LastErrorGuard lastErrorGuard;
                shouldBlock = ShouldBlockNow(cfg);
            }

            if (shouldBlock) {
                bool tracked = false;
                AcquireSRWLockExclusive(&g_powerRequestsLock);
                PowerRequestKey key{PowerRequest, RequestType};
                auto it = g_suppressedPowerRequests.find(key);
                if (it != g_suppressedPowerRequests.end()) {
                    if (it->second < UINT32_MAX) {
                        it->second++;
                        tracked = true;
                    }
                } else if (g_suppressedPowerRequests.size() <
                           kMaxTrackedPowerRequests) {
                    g_suppressedPowerRequests.emplace(key, 1u);
                    tracked = true;
                }
                ReleaseSRWLockExclusive(&g_powerRequestsLock);

                if (tracked) {
                    Wh_Log(L"Blocked PowerSetRequest(handle=%p, type=%d)",
                           PowerRequest, static_cast<int>(RequestType));
                    return TRUE;
                }
            }
        }
    }

    return PowerSetRequest_Original(PowerRequest, RequestType);
}

using PowerClearRequest_t = decltype(&PowerClearRequest);
PowerClearRequest_t PowerClearRequest_Original;

BOOL WINAPI PowerClearRequest_Hook(HANDLE PowerRequest,
                                   POWER_REQUEST_TYPE RequestType) {
    if (PowerRequest && PowerRequest != INVALID_HANDLE_VALUE) {
        bool wasSuppressed = false;
        AcquireSRWLockExclusive(&g_powerRequestsLock);
        auto it = g_suppressedPowerRequests.find({PowerRequest, RequestType});
        if (it != g_suppressedPowerRequests.end()) {
            wasSuppressed = true;
            if (it->second > 1) {
                it->second--;
            } else {
                g_suppressedPowerRequests.erase(it);
            }
        }
        ReleaseSRWLockExclusive(&g_powerRequestsLock);

        if (wasSuppressed) {
            Wh_Log(L"Suppressed matching PowerClearRequest(handle=%p, type=%d)",
                   PowerRequest, static_cast<int>(RequestType));
            return TRUE;
        }
    }

    return PowerClearRequest_Original(PowerRequest, RequestType);
}

template <typename T>
T FindKernelExport(const char* exportName) {
    for (const wchar_t* moduleName : {L"kernelbase.dll", L"kernel32.dll"}) {
        HMODULE module = GetModuleHandleW(moduleName);
        if (!module) {
            continue;
        }
        FARPROC proc = GetProcAddress(module, exportName);
        if (proc) {
            return reinterpret_cast<T>(reinterpret_cast<void*>(proc));
        }
    }
    return nullptr;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Init");

    LoadSettings();

    if ((g_configFlags.load(std::memory_order_relaxed) & kAnyBlockMask) == 0) {
        Wh_Log(
            L"All wake-lock block toggles are disabled; skipping hook "
            L"installation");
        return FALSE;
    }

    bool hookedAny = false;

    auto pSetThreadExecutionState =
        FindKernelExport<SetThreadExecutionState_t>("SetThreadExecutionState");
    if (pSetThreadExecutionState) {
        if (WindhawkUtils::SetFunctionHook(pSetThreadExecutionState,
                                           SetThreadExecutionState_Hook,
                                           &SetThreadExecutionState_Original)) {
            hookedAny = true;
        } else {
            Wh_Log(L"Failed to hook SetThreadExecutionState");
        }
    } else {
        Wh_Log(L"SetThreadExecutionState export not found");
    }

    auto pPowerSetRequest =
        FindKernelExport<PowerSetRequest_t>("PowerSetRequest");
    auto pPowerClearRequest =
        FindKernelExport<PowerClearRequest_t>("PowerClearRequest");
    auto pPowerCreateRequest =
        FindKernelExport<PowerCreateRequest_t>("PowerCreateRequest");

    if (pPowerSetRequest && pPowerClearRequest) {
        // Hook PowerClearRequest first so PowerSetRequest is never hooked
        // without its matching clear hook.
        if (WindhawkUtils::SetFunctionHook(pPowerClearRequest,
                                           PowerClearRequest_Hook,
                                           &PowerClearRequest_Original)) {
            if (WindhawkUtils::SetFunctionHook(pPowerSetRequest,
                                               PowerSetRequest_Hook,
                                               &PowerSetRequest_Original)) {
                hookedAny = true;
                if (pPowerCreateRequest) {
                    if (!WindhawkUtils::SetFunctionHook(
                            pPowerCreateRequest, PowerCreateRequest_Hook,
                            &PowerCreateRequest_Original)) {
                        Wh_Log(L"Failed to hook PowerCreateRequest");
                    }
                }
            } else {
                Wh_Log(L"Failed to hook PowerSetRequest");
            }
        } else {
            Wh_Log(L"Failed to hook PowerClearRequest");
        }
    } else {
        Wh_Log(L"PowerSetRequest/PowerClearRequest exports not found");
    }

    if (!hookedAny) {
        Wh_Log(L"No wake-lock APIs could be hooked");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");

    AcquireSRWLockExclusive(&g_powerRequestsLock);
    g_suppressedPowerRequests.clear();
    ReleaseSRWLockExclusive(&g_powerRequestsLock);
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"SettingsChanged");
    LoadSettings();
}
