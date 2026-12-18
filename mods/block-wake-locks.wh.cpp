// ==WindhawkMod==
// @id              block-wake-locks
// @name            Block Wake Locks
// @description     Prevent apps from blocking display off or system sleep via wake locks, with per-flag, battery-only, background-only, and process filters
// @version         1.0.0
// @author          Dingtaiqi
// @github          https://github.com/Dingtaiqi
// @include         *
// @exclude         windhawk.exe
// @exclude         windhawk-mod.exe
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
  execution requests (`PowerRequestExecutionRequired`), and away mode requests
  (`ES_AWAYMODE_REQUIRED` / `PowerRequestAwayModeRequired`).
- **Battery-only mode**: Optionally block wake locks only while running on
  battery power and allow normal behavior when plugged into AC power.
- **Background-only mode**: Optionally allow an app to keep the display or
  system awake while one of its windows is in the foreground, while blocking
  wake locks requested in the background.
- **Process inclusion or exclusion list**: Match apps by executable name
  (e.g. `chrome.exe`), full path, or `*` / `?` wildcards.
- **Live settings reload**: Changes apply immediately without restarting apps.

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
- Kernel-level driver wake locks (such as active audio streams or hardware
  devices) are managed outside user-mode processes and are not affected by this
  mod.
- To reduce overhead, you can also configure Windhawk's built-in process
  inclusion/exclusion lists in the mod's **Advanced** tab.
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
    on Modern Standby systems. Disabled by default to avoid interrupting
    background audio or downloads.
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
- processFilterMode: exclude
  $name: Process filter mode
  $description: >-
    Choose whether the process list acts as an exclusion list or an inclusion
    list.
  $options:
  - exclude: Block all apps except the process list
  - include: Block only apps in the process list
- processList:
  - vlc.exe
  - mpv.exe
  - obs64.exe
  $name: Process list
  $description: >-
    Executable file names (e.g. chrome.exe, discord.exe) or full paths,
    matched case-insensitively. Supports * and ? wildcards.
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <atomic>
#include <cstdint>
#include <cwctype>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>

namespace {

constexpr uint32_t kFlagBlockDisplay = 1u << 0;
constexpr uint32_t kFlagBlockSystem = 1u << 1;
constexpr uint32_t kFlagBlockExecution = 1u << 2;
constexpr uint32_t kFlagBlockAwayMode = 1u << 3;
constexpr uint32_t kFlagOnlyOnBattery = 1u << 4;
constexpr uint32_t kFlagOnlyWhenBackground = 1u << 5;
constexpr uint32_t kFlagProcessTargeted = 1u << 6;

constexpr int kMaxProcessListEntries = 4096;
constexpr size_t kMaxTrackedPowerRequests = 4096;

std::atomic<uint32_t> g_configFlags{0};

std::wstring g_processPathLower;
std::wstring g_processNameLower;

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

std::wstring NormalizePathLower(std::wstring_view input) {
    size_t start = 0;
    while (start < input.size() && std::iswspace(input[start])) {
        start++;
    }

    size_t end = input.size();
    while (end > start && std::iswspace(input[end - 1])) {
        end--;
    }

    std::wstring result;
    result.reserve(end - start);
    for (size_t i = start; i < end; i++) {
        wchar_t ch = input[i];
        if (ch == L'/') {
            ch = L'\\';
        }
        result.push_back(static_cast<wchar_t>(std::towlower(ch)));
    }
    return result;
}

bool WildcardMatch(std::wstring_view pattern, std::wstring_view text) {
    size_t p = 0;
    size_t t = 0;
    size_t starIdx = std::wstring_view::npos;
    size_t matchIdx = 0;

    while (t < text.size()) {
        if (p < pattern.size() &&
            (pattern[p] == L'?' || pattern[p] == text[t])) {
            p++;
            t++;
        } else if (p < pattern.size() && pattern[p] == L'*') {
            starIdx = p;
            matchIdx = t;
            p++;
        } else if (starIdx != std::wstring_view::npos) {
            p = starIdx + 1;
            matchIdx++;
            t = matchIdx;
        } else {
            return false;
        }
    }

    while (p < pattern.size() && pattern[p] == L'*') {
        p++;
    }

    return p == pattern.size();
}

void InitCurrentProcessInfo() {
    std::wstring path(MAX_PATH, L'\0');
    for (;;) {
        DWORD len = GetModuleFileNameW(nullptr, path.data(),
                                       static_cast<DWORD>(path.size()));
        if (len == 0) {
            return;
        }
        if (len < path.size()) {
            path.resize(len);
            break;
        }
        if (path.size() >= 32768) {
            path.resize(len);
            break;
        }
        path.resize(path.size() * 2);
    }

    g_processPathLower = NormalizePathLower(path);
    size_t slash = g_processPathLower.find_last_of(L'\\');
    if (slash != std::wstring::npos) {
        g_processNameLower = g_processPathLower.substr(slash + 1);
    } else {
        g_processNameLower = g_processPathLower;
    }
}

bool MatchesCurrentProcess(std::wstring_view rawPattern) {
    std::wstring pattern = NormalizePathLower(rawPattern);
    if (pattern.empty()) {
        return false;
    }

    if (pattern.find(L'\\') != std::wstring::npos) {
        return WildcardMatch(pattern, g_processPathLower);
    }

    return WildcardMatch(pattern, g_processNameLower);
}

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

    PCWSTR filterMode = Wh_GetStringSetting(L"processFilterMode");
    bool includeMode = filterMode && wcscmp(filterMode, L"include") == 0;
    Wh_FreeStringSetting(filterMode);

    bool matchedList = false;
    for (int i = 0; i < kMaxProcessListEntries; i++) {
        PCWSTR entry = Wh_GetStringSetting(L"processList[%d]", i);
        bool empty = !entry || !*entry;
        if (!empty && !matchedList && MatchesCurrentProcess(entry)) {
            matchedList = true;
        }
        Wh_FreeStringSetting(entry);
        if (empty) {
            break;
        }
    }

    bool processTargeted = includeMode ? matchedList : !matchedList;
    if (processTargeted) {
        flags |= kFlagProcessTargeted;
    }

    g_configFlags.store(flags, std::memory_order_release);
    Wh_Log(L"Loaded settings for %s: flags=0x%02X targeted=%d",
           g_processNameLower.c_str(), flags, processTargeted ? 1 : 0);
}

bool ShouldBlockNow(uint32_t cfg) {
    if ((cfg & kFlagProcessTargeted) == 0) {
        return false;
    }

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

void* FindKernelExport(const char* exportName) {
    for (const wchar_t* moduleName : {L"kernelbase.dll", L"kernel32.dll"}) {
        HMODULE module = GetModuleHandleW(moduleName);
        if (!module) {
            continue;
        }
        void* addr =
            reinterpret_cast<void*>(GetProcAddress(module, exportName));
        if (addr) {
            return addr;
        }
    }
    return nullptr;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Init");

    InitCurrentProcessInfo();
    LoadSettings();

    bool hookedAny = false;

    void* pSetThreadExecutionState =
        FindKernelExport("SetThreadExecutionState");
    if (pSetThreadExecutionState) {
        if (Wh_SetFunctionHook(
                pSetThreadExecutionState,
                reinterpret_cast<void*>(SetThreadExecutionState_Hook),
                reinterpret_cast<void**>(&SetThreadExecutionState_Original))) {
            hookedAny = true;
        } else {
            Wh_Log(L"Failed to hook SetThreadExecutionState");
        }
    } else {
        Wh_Log(L"SetThreadExecutionState export not found");
    }

    void* pPowerSetRequest = FindKernelExport("PowerSetRequest");
    void* pPowerClearRequest = FindKernelExport("PowerClearRequest");
    void* pPowerCreateRequest = FindKernelExport("PowerCreateRequest");

    if (pPowerSetRequest && pPowerClearRequest) {
        // Hook PowerClearRequest first so PowerSetRequest is never hooked
        // without its matching clear hook.
        if (Wh_SetFunctionHook(
                pPowerClearRequest,
                reinterpret_cast<void*>(PowerClearRequest_Hook),
                reinterpret_cast<void**>(&PowerClearRequest_Original))) {
            if (Wh_SetFunctionHook(
                    pPowerSetRequest,
                    reinterpret_cast<void*>(PowerSetRequest_Hook),
                    reinterpret_cast<void**>(&PowerSetRequest_Original))) {
                hookedAny = true;
                if (pPowerCreateRequest) {
                    if (!Wh_SetFunctionHook(
                            pPowerCreateRequest,
                            reinterpret_cast<void*>(PowerCreateRequest_Hook),
                            reinterpret_cast<void**>(
                                &PowerCreateRequest_Original))) {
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
