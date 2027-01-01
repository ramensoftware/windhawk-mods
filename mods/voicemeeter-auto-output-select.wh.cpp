// ==WindhawkMod==
// @id              voicemeeter-auto-output-select
// @name            Voicemeeter Auto Output Select
// @description     Automatically reconnects disconnected Voicemeeter hardware outputs when devices return without restarting the audio engine
// @version         2.0.0
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/Voicemeeter-Auto-Output-Select
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -lole32 -lshell32 -luser32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Voicemeeter Auto Output Select

Automatically detects when audio devices assigned to Voicemeeter hardware
outputs (`A1` through `A5`) disconnect and reconnect, and restores each
returned device in its original output slot **without restarting the entire
Voicemeeter audio engine**.

![Before and after automatic reconnection in Voicemeeter](https://raw.githubusercontent.com/Dev-StudioCode/Voicemeeter-Auto-Output-Select/main/preview.webp)

## Why this mod exists

In Voicemeeter (Standard, Banana, and Potato), when a physical audio output
such as 3.5mm headphones, a USB DAC, or a Bluetooth headset disconnects and
reconnects, the output label turns red and stops outputting audio even after
Windows restores the device.

Without this mod, you must either:
- Manually click the bus (`A1`-`A5`), wait for the device to appear, confirm
  `"This device is already selected. Do You want to Remove this selection ?"`,
  and re-select the device again, or
- Enable Voicemeeter's built-in **Auto Restart Audio Engine**, which tears down
  and restarts every bus, virtual input, and VBAN stream at once.

This mod automates only the per-bus clear-and-reselect workflow for the specific
bus whose device returned, leaving all other active hardware outputs, inputs,
and virtual buses uninterrupted.

## Key Features

- **Zero Full Engine Restarts:** Never invokes `Command.Restart`. Only the
  specific hardware output bus whose device reconnected is cleared and
  re-selected.
- **Event-Driven Detection:** Uses Windows Core Audio `IMMNotificationClient`
  and `WM_DEVICECHANGE` device notifications so steady-state monitoring stays
  idle, waking briefly every 3 s only while waiting for Voicemeeter to start.
- **Supports All Voicemeeter Editions:** Automatically adapts to Voicemeeter
  Standard (`A1`), Banana (`A1`-`A3`), and Potato (`A1`-`A5`), including
  32-bit, 64-bit, and Chroma executables.
- **All Driver Types Supported:** Works with `WDM (WASAPI)`, `KS`, `MME`, and
  `ASIO` output selections using Voicemeeter Remote API (`VoicemeeterRemote`).
- **Smart WDM Health Recovery:** For WDM outputs, checks whether Voicemeeter
  holds an active WASAPI session on the device. If a device was already plugged
  back in while stuck dead/red in Voicemeeter, it is detected and reconnected
  without touching healthy buses.
- **Settle Delay & User Override Respect:** Waits for Bluetooth/USB drivers to
  stabilize before re-selecting, and aborts recovery if you manually cleared or
  changed that bus to a different device.
- **Per-Bus Priority Lists (Failover & Failback):** Optionally define an
  ordered list of preferred devices for each bus (`A1`-`A5`). If your top
  device (`X`) disconnects, the mod automatically switches that bus to the next
  available device (`Y`), and restores `X` automatically when it returns.
- **Exact Name Matching (Zero Guessing):** Priority entries match the full
  Voicemeeter output device name (case-insensitive, no fuzzy/partial
  guessing) to prevent wrong-device conflicts. Optional `WDM:`, `KS:`, `MME:`,
  or `ASIO:` prefixes let you pin a specific driver type when needed.

---

### Source Code & Support
Source code, issue tracker, and documentation:
[GitHub Repository](https://github.com/Dev-StudioCode/Voicemeeter-Auto-Output-Select)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- monitorA1: true
  $name: 'Monitor Bus A1'
  $description: 'Automatically reconnect hardware output A1 when its audio device disconnects and reconnects.'

- monitorA2: true
  $name: 'Monitor Bus A2'
  $description: 'Automatically reconnect hardware output A2 when its audio device disconnects and reconnects.'

- monitorA3: true
  $name: 'Monitor Bus A3'
  $description: 'Automatically reconnect hardware output A3 when its audio device disconnects and reconnects.'

- monitorA4: true
  $name: 'Monitor Bus A4 (Potato only)'
  $description: 'Automatically reconnect hardware output A4 in Voicemeeter Potato when its audio device disconnects and reconnects.'

- monitorA5: true
  $name: 'Monitor Bus A5 (Potato only)'
  $description: 'Automatically reconnect hardware output A5 in Voicemeeter Potato when its audio device disconnects and reconnects.'

- reconnectDelayMs: 1000
  $name: 'Reconnect Settle Delay (ms)'
  $description: 'Milliseconds to wait after a disconnected output device returns in Windows before re-selecting it on its Voicemeeter bus (minimum 100 ms, recommended 1000 ms for Bluetooth and USB DACs).'

- clearStepDelayMs: 150
  $name: 'Clear-to-Reselect Delay (ms)'
  $description: 'Milliseconds to wait after clearing the stale bus selection before re-assigning the device on that bus (minimum 50 ms).'

- recoverDeadWdmOnStartup: true
  $name: 'Recover Dead WDM Outputs'
  $description: 'Automatically detect and reconnect WDM hardware outputs that are active in Windows yet stuck disconnected in Voicemeeter at startup or after missed notifications.'

- excludedDevices:
  - ""
  $name: 'Excluded Devices (Optional)'
  $description: 'Optional device names or keywords to skip during automatic reconnection (case-insensitive substring match). Leave entries empty to monitor all assigned devices.'

- busA1PriorityDevices:
  - ""
  $name: 'Bus A1 Priority Devices (Optional)'
  $description: 'Ordered list of exact Voicemeeter output device names for Bus A1 (highest priority first, case-insensitive, no partial matching). Optional WDM:, KS:, MME:, or ASIO: prefix pins the driver.'

- busA2PriorityDevices:
  - ""
  $name: 'Bus A2 Priority Devices (Optional)'
  $description: 'Ordered list of exact Voicemeeter output device names for Bus A2 (highest priority first, case-insensitive, no partial matching). Optional WDM:, KS:, MME:, or ASIO: prefix pins the driver.'

- busA3PriorityDevices:
  - ""
  $name: 'Bus A3 Priority Devices (Optional)'
  $description: 'Ordered list of exact Voicemeeter output device names for Bus A3 (highest priority first, case-insensitive, no partial matching). Optional WDM:, KS:, MME:, or ASIO: prefix pins the driver.'

- busA4PriorityDevices:
  - ""
  $name: 'Bus A4 Priority Devices (Potato only)'
  $description: 'Ordered list of exact Voicemeeter output device names for Bus A4 (highest priority first, case-insensitive, no partial matching). Optional WDM:, KS:, MME:, or ASIO: prefix pins the driver.'

- busA5PriorityDevices:
  - ""
  $name: 'Bus A5 Priority Devices (Potato only)'
  $description: 'Ordered list of exact Voicemeeter output device names for Bus A5 (highest priority first, case-insensitive, no partial matching). Optional WDM:, KS:, MME:, or ASIO: prefix pins the driver.'
*/
// ==/WindhawkModSettings==

#include <initguid.h>
#include <audiopolicy.h>
#include <dbt.h>
#include <functiondiscoverykeys_devpkey.h>
#include <mmdeviceapi.h>
#include <tlhelp32.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <cmath>
#include <cwchar>
#include <string>
#include <unordered_set>
#include <vector>

// ---------------------------------------------------------------------------
// Voicemeeter Remote API Definitions
// ---------------------------------------------------------------------------

constexpr long kVmrDevTypeMme = 1;
constexpr long kVmrDevTypeWdm = 3;
constexpr long kVmrDevTypeKs = 4;
constexpr long kVmrDevTypeAsio = 5;

constexpr int kMaxPhysicalBuses = 5;
constexpr int kMaxRetryAttempts = 3;
constexpr ULONGLONG kStartupGraceMs = 1500;
constexpr ULONGLONG kRetryCooldownMs = 5000;
constexpr ULONGLONG kEventProbeWindowMs = 5000;
constexpr DWORD kProbeTickMs = 500;
constexpr DWORD kWaitVoicemeeterMs = 3000;

static const GUID kKSCategoryAudio = {
    0x6994AD04, 0x93EF, 0x11D0, {0xA3, 0xCC, 0x00, 0xA0, 0xC9, 0x22, 0x31, 0x96}};

using VBVMR_Login_t = long(WINAPI*)();
using VBVMR_Logout_t = long(WINAPI*)();
using VBVMR_GetVoicemeeterType_t = long(WINAPI*)(long* pType);
using VBVMR_IsParametersDirty_t = long(WINAPI*)();
using VBVMR_GetParameterFloat_t = long(WINAPI*)(const char* szParamName,
                                                float* pValue);
using VBVMR_GetParameterStringW_t = long(WINAPI*)(const char* szParamName,
                                                  WCHAR* wszString);
using VBVMR_SetParameterStringW_t = long(WINAPI*)(const char* szParamName,
                                                  const WCHAR* wszString);
using VBVMR_Output_GetDeviceNumber_t = long(WINAPI*)();
using VBVMR_Output_GetDeviceDescW_t = long(WINAPI*)(long zindex,
                                                    long* nType,
                                                    WCHAR* wszDeviceName,
                                                    WCHAR* wszHardwareId);

struct VmrApi {
    HMODULE module = nullptr;
    VBVMR_Login_t Login = nullptr;
    VBVMR_Logout_t Logout = nullptr;
    VBVMR_GetVoicemeeterType_t GetVoicemeeterType = nullptr;
    VBVMR_IsParametersDirty_t IsParametersDirty = nullptr;
    VBVMR_GetParameterFloat_t GetParameterFloat = nullptr;
    VBVMR_GetParameterStringW_t GetParameterStringW = nullptr;
    VBVMR_SetParameterStringW_t SetParameterStringW = nullptr;
    VBVMR_Output_GetDeviceNumber_t OutputGetDeviceNumber = nullptr;
    VBVMR_Output_GetDeviceDescW_t OutputGetDeviceDescW = nullptr;
    bool loggedIn = false;
};

struct OutputDeviceEntry {
    long type = 0;
    std::wstring name;
};

struct PriorityDeviceEntry {
    long driverType = 0;
    std::wstring name;
};

struct BusState {
    std::wstring trackedName;
    long trackedType = 0;
    bool sawDisconnected = false;
    bool pendingReconnect = false;
    std::wstring pendingTargetKey;
    ULONGLONG readySinceTick = 0;
    ULONGLONG lastAttemptTick = 0;
    int failedAttemptsThisEpisode = 0;
    bool preserveIfBlank = false;
    bool startupRecoveryDone = false;
};

constexpr int kMaxPriorityEntriesPerBus = 32;

struct ModSettings {
    bool monitorBus[kMaxPhysicalBuses] = {true, true, true, true, true};
    int reconnectDelayMs = 1000;
    int clearStepDelayMs = 150;
    bool recoverDeadWdmOnStartup = true;
    std::vector<std::wstring> excludedKeywordsLower;
    std::vector<PriorityDeviceEntry> busPriorityDevices[kMaxPhysicalBuses];
};

// ---------------------------------------------------------------------------
// Global State & Synchronization
// ---------------------------------------------------------------------------

static SRWLOCK g_settingsLock = SRWLOCK_INIT;
static ModSettings g_settings;

static HANDLE g_hStopEvent = nullptr;
static HANDLE g_hWorkEvent = nullptr;
static HANDLE g_hWorkerThread = nullptr;
static volatile LONG g_resetFailuresRequested = 0;

// Accessed strictly on the worker thread
static ULONGLONG g_probeUntilTick = 0;
static bool g_vmWasConnected = false;
static ULONGLONG g_vmConnectedSinceTick = 0;
static BusState g_busStates[kMaxPhysicalBuses];

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

static std::wstring ToLower(const std::wstring& input) {
    if (input.empty()) {
        return {};
    }
    std::wstring result = input;
    CharLowerBuffW(result.data(), static_cast<DWORD>(result.size()));
    return result;
}

static std::wstring TrimWhitespace(const std::wstring& input) {
    size_t start = 0;
    while (start < input.size() && iswspace(input[start])) {
        start++;
    }
    size_t end = input.size();
    while (end > start && iswspace(input[end - 1])) {
        end--;
    }
    return input.substr(start, end - start);
}

static bool ParsePriorityDeviceEntry(const WCHAR* rawInput,
                                     PriorityDeviceEntry& outEntry) {
    outEntry = {};
    if (!rawInput || !*rawInput) {
        return false;
    }

    std::wstring trimmed = TrimWhitespace(rawInput);
    if (trimmed.empty()) {
        return false;
    }

    struct PrefixRule {
        const WCHAR* prefix;
        size_t len;
        long driverType;
    };
    static constexpr PrefixRule kPrefixRules[] = {
        {L"WDM:", 4, kVmrDevTypeWdm},
        {L"KS:", 3, kVmrDevTypeKs},
        {L"MME:", 4, kVmrDevTypeMme},
        {L"ASIO:", 5, kVmrDevTypeAsio},
    };

    for (const auto& rule : kPrefixRules) {
        if (trimmed.size() > rule.len &&
            _wcsnicmp(trimmed.c_str(), rule.prefix, rule.len) == 0) {
            std::wstring namePart = TrimWhitespace(trimmed.substr(rule.len));
            if (namePart.empty()) {
                return false;
            }
            outEntry.driverType = rule.driverType;
            outEntry.name = std::move(namePart);
            return true;
        }
    }

    outEntry.driverType = 0;
    outEntry.name = std::move(trimmed);
    return true;
}

static const char* DevTypeToParamSuffix(long devType) {
    switch (devType) {
        case kVmrDevTypeMme:
            return "mme";
        case kVmrDevTypeWdm:
            return "wdm";
        case kVmrDevTypeKs:
            return "ks";
        case kVmrDevTypeAsio:
            return "asio";
        default:
            return nullptr;
    }
}

static const wchar_t* DevTypeToLabel(long devType) {
    switch (devType) {
        case kVmrDevTypeMme:
            return L"MME";
        case kVmrDevTypeWdm:
            return L"WDM";
        case kVmrDevTypeKs:
            return L"KS";
        case kVmrDevTypeAsio:
            return L"ASIO";
        default:
            return L"Unknown";
    }
}

static int GetPhysicalBusCountForType(long vmType) {
    switch (vmType) {
        case 1:
            return 1;  // Voicemeeter Standard: A1
        case 2:
            return 3;  // Voicemeeter Banana: A1-A3
        case 3:
            return 5;  // Voicemeeter Potato: A1-A5
        default:
            return 0;
    }
}

static bool IsStopRequested() {
    return g_hStopEvent &&
           WaitForSingleObject(g_hStopEvent, 0) == WAIT_OBJECT_0;
}

static bool SleepInterruptibly(DWORD delayMs) {
    if (delayMs == 0) {
        return !IsStopRequested();
    }
    if (!g_hStopEvent) {
        Sleep(delayMs);
        return true;
    }
    return WaitForSingleObject(g_hStopEvent, delayMs) != WAIT_OBJECT_0;
}

// ---------------------------------------------------------------------------
// Settings Management
// ---------------------------------------------------------------------------

static void LoadSettings(bool triggerWork) {
    ModSettings loaded;
    loaded.monitorBus[0] = Wh_GetIntSetting(L"monitorA1") != 0;
    loaded.monitorBus[1] = Wh_GetIntSetting(L"monitorA2") != 0;
    loaded.monitorBus[2] = Wh_GetIntSetting(L"monitorA3") != 0;
    loaded.monitorBus[3] = Wh_GetIntSetting(L"monitorA4") != 0;
    loaded.monitorBus[4] = Wh_GetIntSetting(L"monitorA5") != 0;
    loaded.reconnectDelayMs =
        std::clamp(Wh_GetIntSetting(L"reconnectDelayMs"), 100, 30000);
    loaded.clearStepDelayMs =
        std::clamp(Wh_GetIntSetting(L"clearStepDelayMs"), 50, 5000);
    loaded.recoverDeadWdmOnStartup =
        Wh_GetIntSetting(L"recoverDeadWdmOnStartup") != 0;

    // Scan all 100 slots so an empty leading entry does not hide later keywords.
    for (int i = 0; i < 100; i++) {
        WindhawkUtils::StringSetting entry =
            WindhawkUtils::StringSetting::make(L"excludedDevices[%d]", i);
        const WCHAR* raw = entry.get();
        if (*raw) {
            loaded.excludedKeywordsLower.push_back(ToLower(raw));
        }
    }

    for (int bus = 0; bus < kMaxPhysicalBuses; bus++) {
        for (int idx = 0; idx < kMaxPriorityEntriesPerBus; idx++) {
            WindhawkUtils::StringSetting entry =
                WindhawkUtils::StringSetting::make(
                    L"busA%dPriorityDevices[%d]", bus + 1, idx);
            PriorityDeviceEntry parsed;
            if (ParsePriorityDeviceEntry(entry.get(), parsed)) {
                loaded.busPriorityDevices[bus].push_back(std::move(parsed));
            }
        }
    }

    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = std::move(loaded);
    ReleaseSRWLockExclusive(&g_settingsLock);

    if (triggerWork) {
        // Reset per-episode failure counters when settings change so the user
        // can re-evaluate recovered endpoints cleanly.
        InterlockedExchange(&g_resetFailuresRequested, 1);
        if (g_hWorkEvent) {
            SetEvent(g_hWorkEvent);
        }
    }
}

static ModSettings GetSettingsSnapshot() {
    AcquireSRWLockShared(&g_settingsLock);
    ModSettings copy = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return copy;
}

static bool IsDeviceExcluded(const std::wstring& deviceName,
                             const ModSettings& settings) {
    if (settings.excludedKeywordsLower.empty() || deviceName.empty()) {
        return false;
    }
    std::wstring nameLower = ToLower(deviceName);
    for (const auto& kw : settings.excludedKeywordsLower) {
        if (nameLower.find(kw) != std::wstring::npos) {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// Voicemeeter Remote DLL Discovery & Lifecycle
// ---------------------------------------------------------------------------

static bool GetVoicemeeterInstallDir(std::wstring& outDir) {
    static const WCHAR* kUninstKey =
        L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\VB:"
        L"Voicemeeter {17359A74-1236-5467}";

    const DWORD wowFlags[] = {RRF_RT_REG_SZ, RRF_RT_REG_SZ | RRF_SUBKEY_WOW6432KEY};
    for (DWORD flags : wowFlags) {
        WCHAR pathBuf[MAX_PATH * 2] = {};
        DWORD sizeBytes = sizeof(pathBuf);
        if (RegGetValueW(HKEY_LOCAL_MACHINE, kUninstKey, L"UninstallString",
                         flags, nullptr, pathBuf, &sizeBytes) == ERROR_SUCCESS &&
            pathBuf[0]) {
            std::wstring path = pathBuf;
            if (path.front() == L'"') {
                path.erase(path.begin());
                size_t quotePos = path.find(L'"');
                if (quotePos != std::wstring::npos) {
                    path.resize(quotePos);
                }
            }
            size_t slashPos = path.find_last_of(L"\\/");
            if (slashPos != std::wstring::npos) {
                outDir = path.substr(0, slashPos);
                return true;
            }
        }
    }

    const WCHAR* fallbackEnvDirs[] = {
        L"%ProgramFiles(x86)%\\VB\\Voicemeeter",
        L"%ProgramFiles%\\VB\\Voicemeeter",
    };
    for (const WCHAR* pattern : fallbackEnvDirs) {
        WCHAR expanded[MAX_PATH * 2] = {};
        DWORD len = ExpandEnvironmentStringsW(pattern, expanded, MAX_PATH * 2);
        if (len > 0 && len < MAX_PATH * 2) {
            DWORD attrs = GetFileAttributesW(expanded);
            if (attrs != INVALID_FILE_ATTRIBUTES &&
                (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
                outDir = expanded;
                return true;
            }
        }
    }

    return false;
}

static bool InitVmrApi(VmrApi& api) {
    if (api.module) {
        return true;
    }

    std::wstring vmDir;
    if (!GetVoicemeeterInstallDir(vmDir)) {
        return false;
    }

    std::wstring dllPath = vmDir;
    if (sizeof(void*) == 8) {
        dllPath += L"\\VoicemeeterRemote64.dll";
    } else {
        dllPath += L"\\VoicemeeterRemote.dll";
    }

    HMODULE mod = LoadLibraryW(dllPath.c_str());
    if (!mod) {
        Wh_Log(L"Failed to load %s (err=%lu)", dllPath.c_str(), GetLastError());
        return false;
    }

    api.module = mod;
    api.Login = reinterpret_cast<VBVMR_Login_t>(
        GetProcAddress(mod, "VBVMR_Login"));
    api.Logout = reinterpret_cast<VBVMR_Logout_t>(
        GetProcAddress(mod, "VBVMR_Logout"));
    api.GetVoicemeeterType = reinterpret_cast<VBVMR_GetVoicemeeterType_t>(
        GetProcAddress(mod, "VBVMR_GetVoicemeeterType"));
    api.IsParametersDirty = reinterpret_cast<VBVMR_IsParametersDirty_t>(
        GetProcAddress(mod, "VBVMR_IsParametersDirty"));
    api.GetParameterFloat = reinterpret_cast<VBVMR_GetParameterFloat_t>(
        GetProcAddress(mod, "VBVMR_GetParameterFloat"));
    api.GetParameterStringW = reinterpret_cast<VBVMR_GetParameterStringW_t>(
        GetProcAddress(mod, "VBVMR_GetParameterStringW"));
    api.SetParameterStringW = reinterpret_cast<VBVMR_SetParameterStringW_t>(
        GetProcAddress(mod, "VBVMR_SetParameterStringW"));
    api.OutputGetDeviceNumber =
        reinterpret_cast<VBVMR_Output_GetDeviceNumber_t>(
            GetProcAddress(mod, "VBVMR_Output_GetDeviceNumber"));
    api.OutputGetDeviceDescW = reinterpret_cast<VBVMR_Output_GetDeviceDescW_t>(
        GetProcAddress(mod, "VBVMR_Output_GetDeviceDescW"));

    if (!api.Login || !api.Logout || !api.GetVoicemeeterType ||
        !api.IsParametersDirty || !api.GetParameterFloat ||
        !api.GetParameterStringW || !api.SetParameterStringW ||
        !api.OutputGetDeviceNumber || !api.OutputGetDeviceDescW) {
        Wh_Log(L"Missing expected VBVMR exports in %s", dllPath.c_str());
        FreeLibrary(mod);
        api = {};
        return false;
    }

    long loginRc = api.Login();
    if (loginRc < 0) {
        Wh_Log(L"VBVMR_Login failed: %ld", loginRc);
        FreeLibrary(mod);
        api = {};
        return false;
    }

    api.loggedIn = true;
    Wh_Log(L"Voicemeeter Remote API initialized (%s, loginRc=%ld).",
           dllPath.c_str(), loginRc);
    return true;
}

static void UninitVmrApi(VmrApi& api) {
    if (api.loggedIn && api.Logout) {
        api.Logout();
        api.loggedIn = false;
    }
    if (api.module) {
        FreeLibrary(api.module);
    }
    api = {};
}

// ---------------------------------------------------------------------------
// CoreAudio Notification Client & Active Session Inspection
// ---------------------------------------------------------------------------

class AudioNotificationClient final : public IMMNotificationClient {
   public:
    AudioNotificationClient() : m_refCount(1) {}

    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&m_refCount));
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG ref = static_cast<ULONG>(InterlockedDecrement(&m_refCount));
        if (ref == 0) {
            delete this;
        }
        return ref;
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppvObject) override {
        if (!ppvObject) {
            return E_POINTER;
        }
        if (riid == IID_IUnknown || riid == __uuidof(IMMNotificationClient)) {
            *ppvObject = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR /*pwstrDeviceId*/,
                                                   DWORD /*dwNewState*/) override {
        if (g_hWorkEvent) {
            SetEvent(g_hWorkEvent);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR /*pwstrDeviceId*/) override {
        if (g_hWorkEvent) {
            SetEvent(g_hWorkEvent);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(
        LPCWSTR /*pwstrDeviceId*/) override {
        if (g_hWorkEvent) {
            SetEvent(g_hWorkEvent);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(
        EDataFlow /*flow*/,
        ERole /*role*/,
        LPCWSTR /*pwstrDeviceId*/) override {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(
        LPCWSTR /*pwstrDeviceId*/,
        const PROPERTYKEY /*key*/) override {
        return S_OK;
    }

   private:
    ~AudioNotificationClient() = default;
    volatile LONG m_refCount;
};

static bool IsVoicemeeterHostExe(const WCHAR* exeName) {
    if (!exeName || !*exeName) {
        return false;
    }
    static const WCHAR* kHostExes[] = {
        L"voicemeeter.exe",
        L"voicemeeter_x64.exe",
        L"voicemeeter_vmchroma.exe",
        L"voicemeeter_x64_vmchroma.exe",
        L"voicemeeterpro.exe",
        L"voicemeeterpro_x64.exe",
        L"voicemeeterpro_vmchroma.exe",
        L"voicemeeterpro_x64_vmchroma.exe",
        L"voicemeeter8.exe",
        L"voicemeeter8x64.exe",
        L"voicemeeter8_vmchroma.exe",
        L"voicemeeter8x64_vmchroma.exe",
    };
    for (const WCHAR* known : kHostExes) {
        if (_wcsicmp(exeName, known) == 0) {
            return true;
        }
    }
    return false;
}

static std::unordered_set<DWORD> GetVoicemeeterProcessIds() {
    std::unordered_set<DWORD> pids;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) {
        return pids;
    }

    PROCESSENTRY32W pe = {};
    pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe)) {
        do {
            if (IsVoicemeeterHostExe(pe.szExeFile)) {
                pids.insert(pe.th32ProcessID);
            }
        } while (Process32NextW(snap, &pe));
    }

    CloseHandle(snap);
    return pids;
}

struct CoreAudioSnapshot {
    std::unordered_set<std::wstring> activeRenderNamesLower;
    std::unordered_set<std::wstring> activeVmSessionNamesLower;
    bool anyActiveVmSession = false;
};

static CoreAudioSnapshot InspectActiveCoreAudioEndpoints(
    IMMDeviceEnumerator* pEnumerator) {
    CoreAudioSnapshot snap;
    if (!pEnumerator) {
        return snap;
    }

    std::unordered_set<DWORD> vmPids = GetVoicemeeterProcessIds();

    IMMDeviceCollection* pCol = nullptr;
    HRESULT hr = pEnumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE,
                                                 &pCol);
    if (FAILED(hr) || !pCol) {
        return snap;
    }

    UINT count = 0;
    if (SUCCEEDED(pCol->GetCount(&count))) {
        for (UINT i = 0; i < count; i++) {
            IMMDevice* pDev = nullptr;
            if (FAILED(pCol->Item(i, &pDev)) || !pDev) {
                continue;
            }

            std::wstring friendlyName;
            IPropertyStore* pProps = nullptr;
            if (SUCCEEDED(pDev->OpenPropertyStore(STGM_READ, &pProps)) &&
                pProps) {
                PROPVARIANT var;
                PropVariantInit(&var);
                if (SUCCEEDED(
                        pProps->GetValue(PKEY_Device_FriendlyName, &var))) {
                    if (var.vt == VT_LPWSTR && var.pwszVal) {
                        friendlyName = var.pwszVal;
                    }
                    PropVariantClear(&var);
                }
                pProps->Release();
            }

            if (!friendlyName.empty()) {
                std::wstring lowerName = ToLower(friendlyName);
                snap.activeRenderNamesLower.insert(lowerName);

                if (!vmPids.empty()) {
                    IAudioSessionManager2* pMgr = nullptr;
                    if (SUCCEEDED(pDev->Activate(
                            __uuidof(IAudioSessionManager2), CLSCTX_ALL,
                            nullptr, reinterpret_cast<void**>(&pMgr))) &&
                        pMgr) {
                        IAudioSessionEnumerator* pSesEnum = nullptr;
                        if (SUCCEEDED(pMgr->GetSessionEnumerator(&pSesEnum)) &&
                            pSesEnum) {
                            int sessionCount = 0;
                            if (SUCCEEDED(pSesEnum->GetCount(&sessionCount))) {
                                for (int s = 0; s < sessionCount; s++) {
                                    IAudioSessionControl* pCtrl = nullptr;
                                    if (FAILED(pSesEnum->GetSession(s,
                                                                    &pCtrl)) ||
                                        !pCtrl) {
                                        continue;
                                    }
                                    IAudioSessionControl2* pCtrl2 = nullptr;
                                    if (SUCCEEDED(pCtrl->QueryInterface(
                                            IID_PPV_ARGS(&pCtrl2))) &&
                                        pCtrl2) {
                                        DWORD pid = 0;
                                        AudioSessionState state =
                                            AudioSessionStateInactive;
                                        if (SUCCEEDED(
                                                pCtrl2->GetProcessId(&pid)) &&
                                            SUCCEEDED(pCtrl->GetState(&state)) &&
                                            state == AudioSessionStateActive &&
                                            vmPids.count(pid) > 0) {
                                            snap.activeVmSessionNamesLower
                                                .insert(lowerName);
                                            snap.anyActiveVmSession = true;
                                        }
                                        pCtrl2->Release();
                                    }
                                    pCtrl->Release();
                                    if (snap.activeVmSessionNamesLower.count(
                                            lowerName) > 0) {
                                        break;
                                    }
                                }
                            }
                            pSesEnum->Release();
                        }
                        pMgr->Release();
                    }
                }
            }

            pDev->Release();
        }
    }

    pCol->Release();
    return snap;
}

// ---------------------------------------------------------------------------
// Voicemeeter Output Device Enumeration & Reconnect Logic
// ---------------------------------------------------------------------------

static std::vector<OutputDeviceEntry> EnumerateVmrOutputDevices(
    const VmrApi& api) {
    std::vector<OutputDeviceEntry> devices;
    long count = api.OutputGetDeviceNumber();
    if (count <= 0) {
        return devices;
    }

    devices.reserve(static_cast<size_t>(count));
    for (long i = 0; i < count; i++) {
        long devType = 0;
        WCHAR szName[512] = {};
        WCHAR szHwId[512] = {};
        if (api.OutputGetDeviceDescW(i, &devType, szName, szHwId) == 0 &&
            szName[0]) {
            devices.push_back({devType, szName});
        }
    }
    return devices;
}

static bool FindVmrOutputDeviceName(const std::vector<OutputDeviceEntry>& list,
                                    const std::wstring& targetName,
                                    long targetType,
                                    std::wstring* outExactName = nullptr) {
    if (targetName.empty()) {
        return false;
    }
    for (const auto& entry : list) {
        if (targetType != 0 && entry.type != targetType) {
            continue;
        }
        if (_wcsicmp(entry.name.c_str(), targetName.c_str()) == 0) {
            if (outExactName) {
                *outExactName = entry.name;
            }
            return true;
        }
    }
    return false;
}

static long InferTypeFromDeviceList(const std::vector<OutputDeviceEntry>& list,
                                    const std::wstring& targetName) {
    static const long kPreferenceOrder[] = {
        kVmrDevTypeWdm, kVmrDevTypeKs, kVmrDevTypeMme, kVmrDevTypeAsio};
    for (long pref : kPreferenceOrder) {
        for (const auto& entry : list) {
            if (entry.type == pref &&
                _wcsicmp(entry.name.c_str(), targetName.c_str()) == 0) {
                return pref;
            }
        }
    }
    return 0;
}

static bool ReadBusAssignment(const VmrApi& api,
                              int busIdx,
                              std::wstring& outName,
                              long& outType) {
    char paramName[64];
    WCHAR nameBuf[512] = {};

    _snprintf_s(paramName, sizeof(paramName), _TRUNCATE, "Bus[%d].device.name",
                busIdx);
    if (api.GetParameterStringW(paramName, nameBuf) != 0) {
        return false;
    }

    outName = nameBuf;
    if (outName == L"-") {
        outName.clear();
    }

    float fType = 0.0f;
    _snprintf_s(paramName, sizeof(paramName), _TRUNCATE, "Bus[%d].device.type",
                busIdx);
    if (api.GetParameterFloat(paramName, &fType) == 0) {
        outType = static_cast<long>(std::lround(fType));
    } else {
        outType = 0;
    }

    return true;
}

static void ResetAllBusStates() {
    for (int i = 0; i < kMaxPhysicalBuses; i++) {
        g_busStates[i] = BusState{};
    }
}

static bool FindFirstAvailablePriorityTarget(
    const std::vector<PriorityDeviceEntry>& priorityList,
    const std::vector<OutputDeviceEntry>& vmrOutputs,
    const CoreAudioSnapshot& audioSnap,
    const std::wstring& currName,
    long currType,
    const ModSettings& settings,
    std::wstring& outExactName,
    long& outDevType) {
    for (const auto& entry : priorityList) {
        if (IsDeviceExcluded(entry.name, settings)) {
            continue;
        }

        long candidateType = entry.driverType;
        if (candidateType == 0) {
            if (!currName.empty() &&
                _wcsicmp(currName.c_str(), entry.name.c_str()) == 0 &&
                currType != 0) {
                candidateType = currType;
            } else {
                candidateType = InferTypeFromDeviceList(vmrOutputs, entry.name);
            }
        }
        if (candidateType == 0) {
            continue;
        }

        std::wstring exact;
        if (!FindVmrOutputDeviceName(vmrOutputs, entry.name, candidateType,
                                     &exact)) {
            continue;
        }

        if (candidateType == kVmrDevTypeWdm &&
            audioSnap.activeRenderNamesLower.count(ToLower(exact)) == 0) {
            continue;
        }

        outExactName = std::move(exact);
        outDevType = candidateType;
        return true;
    }
    return false;
}

static void ApplyBusDevice(const VmrApi& api,
                           IMMDeviceEnumerator* pEnumerator,
                           int busIdx,
                           const std::wstring& expectedCurrName,
                           long expectedCurrType,
                           const std::wstring& targetName,
                           long targetType,
                           const ModSettings& settings) {
    const char* targetSuffix = DevTypeToParamSuffix(targetType);
    if (!targetSuffix) {
        Wh_Log(L"Bus A%d: unsupported driver type %ld for \"%s\".", busIdx + 1,
               targetType, targetName.c_str());
        g_busStates[busIdx].pendingReconnect = false;
        g_busStates[busIdx].failedAttemptsThisEpisode++;
        return;
    }

    std::wstring currentName;
    long currentType = 0;
    if (api.IsParametersDirty() < 0 ||
        !ReadBusAssignment(api, busIdx, currentName, currentType) ||
        (_wcsicmp(currentName.c_str(), expectedCurrName.c_str()) != 0 &&
         !(currentName.empty() && g_busStates[busIdx].preserveIfBlank))) {
        Wh_Log(L"Bus A%d changed externally before apply; aborting.",
               busIdx + 1);
        g_busStates[busIdx].pendingReconnect = false;
        g_busStates[busIdx].pendingTargetKey.clear();
        g_busStates[busIdx].sawDisconnected = false;
        g_busStates[busIdx].preserveIfBlank = false;
        return;
    }

    auto vmrOutputs = EnumerateVmrOutputDevices(api);
    std::wstring exactTargetName;
    if (!FindVmrOutputDeviceName(vmrOutputs, targetName, targetType,
                                 &exactTargetName)) {
        Wh_Log(L"Bus A%d device \"%s\" vanished again before apply.",
               busIdx + 1, targetName.c_str());
        g_busStates[busIdx].pendingReconnect = false;
        g_busStates[busIdx].pendingTargetKey.clear();
        g_busStates[busIdx].sawDisconnected = true;
        return;
    }

    bool sameTargetAsCurrent =
        !currentName.empty() &&
        _wcsicmp(currentName.c_str(), exactTargetName.c_str()) == 0 &&
        (currentType == 0 || currentType == targetType);

    if (sameTargetAsCurrent && targetType == kVmrDevTypeWdm) {
        CoreAudioSnapshot audioSnap =
            InspectActiveCoreAudioEndpoints(pEnumerator);
        std::wstring lowerName = ToLower(exactTargetName);
        if (audioSnap.activeVmSessionNamesLower.count(lowerName) > 0) {
            Wh_Log(L"Bus A%d \"%s\" already has an active WASAPI session.",
                   busIdx + 1, exactTargetName.c_str());
            g_busStates[busIdx].pendingReconnect = false;
            g_busStates[busIdx].pendingTargetKey.clear();
            g_busStates[busIdx].sawDisconnected = false;
            g_busStates[busIdx].preserveIfBlank = false;
            g_busStates[busIdx].failedAttemptsThisEpisode = 0;
            return;
        }
    }

    bool stopping = false;
    g_busStates[busIdx].lastAttemptTick = GetTickCount64();

    if (!currentName.empty()) {
        long clearType = (currentType != 0)
                             ? currentType
                             : (expectedCurrType != 0 ? expectedCurrType
                                                      : targetType);
        const char* clearSuffix = DevTypeToParamSuffix(clearType);
        if (!clearSuffix) {
            clearSuffix = targetSuffix;
        }

        char clearParam[64];
        _snprintf_s(clearParam, sizeof(clearParam), _TRUNCATE,
                    "Bus[%d].device.%s", busIdx, clearSuffix);

        if (sameTargetAsCurrent) {
            Wh_Log(L"Reconnecting Bus A%d: clearing and re-selecting %s \"%s\"...",
                   busIdx + 1, DevTypeToLabel(targetType),
                   exactTargetName.c_str());
        } else {
            Wh_Log(L"Switching Bus A%d from \"%s\" to priority device %s \"%s\"...",
                   busIdx + 1, currentName.c_str(), DevTypeToLabel(targetType),
                   exactTargetName.c_str());
        }

        long clearRc = api.SetParameterStringW(clearParam, L"");
        if (clearRc != 0) {
            Wh_Log(L"Bus A%d clear (%S) returned %ld.", busIdx + 1, clearParam,
                   clearRc);
        }

        stopping = !SleepInterruptibly(
            static_cast<DWORD>(settings.clearStepDelayMs));
        if (!stopping) {
            for (int poll = 0; poll < 7; poll++) {
                api.IsParametersDirty();
                std::wstring checkName;
                long checkType = 0;
                if (ReadBusAssignment(api, busIdx, checkName, checkType) &&
                    checkName.empty()) {
                    break;
                }
                if (!SleepInterruptibly(50)) {
                    stopping = true;
                    break;
                }
            }
        }
    } else {
        Wh_Log(L"Selecting Bus A%d priority device %s \"%s\"...",
               busIdx + 1, DevTypeToLabel(targetType),
               exactTargetName.c_str());
    }

    char setParam[64];
    _snprintf_s(setParam, sizeof(setParam), _TRUNCATE, "Bus[%d].device.%s",
                busIdx, targetSuffix);

    // Always apply target assignment even if shutting down mid-step so we
    // never leave the user's bus blank.
    long setRc = api.SetParameterStringW(setParam, exactTargetName.c_str());
    g_busStates[busIdx].lastAttemptTick = GetTickCount64();

    if (stopping) {
        return;
    }

    if (setRc != 0) {
        Wh_Log(L"Bus A%d select (%S) failed with rc=%ld.", busIdx + 1,
               setParam, setRc);
        g_busStates[busIdx].pendingReconnect = false;
        g_busStates[busIdx].sawDisconnected = true;
        g_busStates[busIdx].preserveIfBlank = true;
        g_busStates[busIdx].failedAttemptsThisEpisode++;
        return;
    }

    // Verify recovery after Voicemeeter applies the parameter (Bluetooth A2DP
    // and USB DAC streams can take several hundred milliseconds to open).
    bool assignedOk = false;
    bool sessionOk = false;
    for (int check = 0; check < 5; check++) {
        if (!SleepInterruptibly(300)) {
            return;
        }
        api.IsParametersDirty();

        std::wstring afterName;
        long afterType = 0;
        assignedOk =
            ReadBusAssignment(api, busIdx, afterName, afterType) &&
            _wcsicmp(afterName.c_str(), exactTargetName.c_str()) == 0;

        sessionOk = true;
        if (assignedOk && targetType == kVmrDevTypeWdm) {
            CoreAudioSnapshot afterSnap =
                InspectActiveCoreAudioEndpoints(pEnumerator);
            if (afterSnap.anyActiveVmSession &&
                afterSnap.activeVmSessionNamesLower.count(
                    ToLower(exactTargetName)) == 0) {
                sessionOk = false;
            }
        }

        if (assignedOk && sessionOk) {
            break;
        }
    }

    g_busStates[busIdx].pendingReconnect = false;
    g_busStates[busIdx].startupRecoveryDone = true;

    if (assignedOk && sessionOk) {
        g_busStates[busIdx].trackedName = exactTargetName;
        g_busStates[busIdx].trackedType = targetType;
        g_busStates[busIdx].sawDisconnected = false;
        g_busStates[busIdx].preserveIfBlank = false;
        g_busStates[busIdx].pendingTargetKey.clear();
        g_busStates[busIdx].failedAttemptsThisEpisode = 0;
        Wh_Log(L"Bus A%d connected to \"%s\" (%s) without engine restart.",
               busIdx + 1, exactTargetName.c_str(), DevTypeToLabel(targetType));
    } else {
        g_busStates[busIdx].preserveIfBlank = !assignedOk;
        g_busStates[busIdx].failedAttemptsThisEpisode++;
        Wh_Log(L"Bus A%d verification incomplete (assigned=%d, "
               L"sessionOk=%d, attempt %d/%d).",
               busIdx + 1, assignedOk ? 1 : 0, sessionOk ? 1 : 0,
               g_busStates[busIdx].failedAttemptsThisEpisode,
               kMaxRetryAttempts);
    }
}

static DWORD EvaluateBusesAndComputeWaitMs(VmrApi& api,
                                           IMMDeviceEnumerator* pEnumerator) {
    if (!InitVmrApi(api)) {
        g_vmWasConnected = false;
        ResetAllBusStates();
        return kWaitVoicemeeterMs;
    }

    long dirtyRc = api.IsParametersDirty();
    if (dirtyRc < 0) {
        if (g_vmWasConnected) {
            Wh_Log(L"Voicemeeter application closed or unavailable.");
            g_vmWasConnected = false;
            ResetAllBusStates();
        }
        return kWaitVoicemeeterMs;
    }

    long vmType = 0;
    if (api.GetVoicemeeterType(&vmType) != 0) {
        return kWaitVoicemeeterMs;
    }

    int busCount = GetPhysicalBusCountForType(vmType);
    if (busCount <= 0) {
        return kWaitVoicemeeterMs;
    }

    ULONGLONG now = GetTickCount64();
    if (!g_vmWasConnected) {
        g_vmWasConnected = true;
        g_vmConnectedSinceTick = now;
        ResetAllBusStates();
        Wh_Log(L"Connected to Voicemeeter (type=%ld, physicalBuses=%d).",
               vmType, busCount);
    }

    if (InterlockedExchange(&g_resetFailuresRequested, 0) != 0) {
        for (int i = 0; i < kMaxPhysicalBuses; i++) {
            g_busStates[i].failedAttemptsThisEpisode = 0;
        }
    }

    ModSettings settings = GetSettingsSnapshot();
    auto vmrOutputs = EnumerateVmrOutputDevices(api);
    CoreAudioSnapshot audioSnap = InspectActiveCoreAudioEndpoints(pEnumerator);

    DWORD nextWaitMs = INFINITE;
    bool startupGraceElapsed =
        (now - g_vmConnectedSinceTick) >= kStartupGraceMs;

    for (int i = 0; i < busCount && i < kMaxPhysicalBuses; i++) {
        BusState& state = g_busStates[i];

        std::wstring currName;
        long currType = 0;
        if (!ReadBusAssignment(api, i, currName, currType)) {
            continue;
        }

        // Priority-list mode: resolve to the highest-priority available device.
        if (!settings.busPriorityDevices[i].empty()) {
            if (!settings.monitorBus[i]) {
                state.sawDisconnected = false;
                state.pendingReconnect = false;
                state.pendingTargetKey.clear();
                continue;
            }

            std::wstring targetName;
            long targetType = 0;
            if (!FindFirstAvailablePriorityTarget(
                    settings.busPriorityDevices[i], vmrOutputs, audioSnap,
                    currName, currType, settings, targetName, targetType)) {
                if (!currName.empty() && !state.sawDisconnected) {
                    Wh_Log(L"Bus A%d waiting for any configured priority device "
                           L"(currently \"%s\").",
                           i + 1, currName.c_str());
                }
                state.sawDisconnected = true;
                state.pendingReconnect = false;
                state.pendingTargetKey.clear();
                state.failedAttemptsThisEpisode = 0;
                continue;
            }

            std::wstring targetKey =
                std::wstring(DevTypeToLabel(targetType)) + L":" +
                ToLower(targetName);
            if (!state.pendingTargetKey.empty() &&
                state.pendingTargetKey != targetKey) {
                state.pendingReconnect = false;
                state.failedAttemptsThisEpisode = 0;
                state.lastAttemptTick = 0;
            }

            bool sameDevice =
                !currName.empty() &&
                _wcsicmp(currName.c_str(), targetName.c_str()) == 0 &&
                (currType == 0 || currType == targetType);

            if (sameDevice) {
                state.trackedName = targetName;
                state.trackedType = targetType;

                bool hasActiveSession =
                    (targetType == kVmrDevTypeWdm) &&
                    (audioSnap.activeVmSessionNamesLower.count(
                         ToLower(targetName)) > 0);
                if (targetType == kVmrDevTypeWdm && hasActiveSession) {
                    if (state.sawDisconnected || state.pendingReconnect) {
                        Wh_Log(L"Bus A%d \"%s\" is already streaming actively.",
                               i + 1, targetName.c_str());
                    }
                    state.sawDisconnected = false;
                    state.preserveIfBlank = false;
                    state.pendingReconnect = false;
                    state.pendingTargetKey.clear();
                    state.failedAttemptsThisEpisode = 0;
                    state.startupRecoveryDone = true;
                    continue;
                }

                bool needsSameRecover =
                    state.sawDisconnected ||
                    (targetType == kVmrDevTypeWdm &&
                     audioSnap.anyActiveVmSession && !hasActiveSession &&
                     startupGraceElapsed &&
                     (settings.recoverDeadWdmOnStartup ||
                      state.startupRecoveryDone));
                if (!needsSameRecover) {
                    state.startupRecoveryDone = true;
                    continue;
                }
            }

            if (state.failedAttemptsThisEpisode >= kMaxRetryAttempts) {
                continue;
            }

            ULONGLONG elapsedSinceAttempt = now - state.lastAttemptTick;
            if (state.lastAttemptTick != 0 &&
                elapsedSinceAttempt < kRetryCooldownMs) {
                DWORD rem = static_cast<DWORD>(kRetryCooldownMs -
                                               elapsedSinceAttempt);
                nextWaitMs = std::min(nextWaitMs, std::max<DWORD>(rem, 50));
                continue;
            }

            if (!state.pendingReconnect ||
                state.pendingTargetKey != targetKey) {
                state.pendingReconnect = true;
                state.pendingTargetKey = targetKey;
                state.readySinceTick = now;
                Wh_Log(L"Bus A%d priority target ready (\"%s\", %s); "
                       L"settling %d ms...",
                       i + 1, targetName.c_str(), DevTypeToLabel(targetType),
                       settings.reconnectDelayMs);
            }

            ULONGLONG settledFor = now - state.readySinceTick;
            if (settledFor <
                static_cast<ULONGLONG>(settings.reconnectDelayMs)) {
                DWORD rem = static_cast<DWORD>(
                    static_cast<ULONGLONG>(settings.reconnectDelayMs) -
                    settledFor);
                nextWaitMs = std::min(nextWaitMs, std::max<DWORD>(rem, 50));
                continue;
            }

            ApplyBusDevice(api, pEnumerator, i, currName, currType, targetName,
                           targetType, settings);
            continue;
        }

        if (currName.empty()) {
            if (state.preserveIfBlank &&
                state.failedAttemptsThisEpisode < kMaxRetryAttempts &&
                !state.trackedName.empty()) {
                currName = state.trackedName;
                currType = state.trackedType;
            } else {
                if (!state.trackedName.empty()) {
                    Wh_Log(L"Bus A%d cleared by user.", i + 1);
                    state = BusState{};
                }
                continue;
            }
        } else {
            state.preserveIfBlank = false;
        }

        if (currType == 0) {
            long inferred = InferTypeFromDeviceList(vmrOutputs, currName);
            if (inferred != 0) {
                currType = inferred;
            } else if (_wcsicmp(currName.c_str(), state.trackedName.c_str()) ==
                       0) {
                currType = state.trackedType;
            }
        }

        // Detect manual bus reconfiguration by the user.
        if (_wcsicmp(currName.c_str(), state.trackedName.c_str()) != 0 ||
            (currType != 0 && state.trackedType != 0 &&
             currType != state.trackedType)) {
            state = BusState{};
            state.trackedName = currName;
            state.trackedType = currType;
            // On very first observation at startup, allow startup dead-WDM
            // check if enabled; for later user-initiated switches, mark done.
            state.startupRecoveryDone = startupGraceElapsed;
        } else if (state.trackedType == 0 && currType != 0) {
            state.trackedType = currType;
        }

        if (!settings.monitorBus[i] || IsDeviceExcluded(currName, settings)) {
            state.sawDisconnected = false;
            state.pendingReconnect = false;
            continue;
        }

        long effectiveType = (currType != 0) ? currType : state.trackedType;
        if (effectiveType == 0) {
            continue;
        }

        bool presentInVmr =
            FindVmrOutputDeviceName(vmrOutputs, currName, effectiveType);
        bool activeInCoreAudio =
            (effectiveType != kVmrDevTypeWdm) ||
            (audioSnap.activeRenderNamesLower.count(ToLower(currName)) > 0);

        if (!presentInVmr || !activeInCoreAudio) {
            if (!state.sawDisconnected) {
                Wh_Log(L"Bus A%d device disconnected: \"%s\" (%s).", i + 1,
                       currName.c_str(), DevTypeToLabel(effectiveType));
            }
            state.sawDisconnected = true;
            state.pendingReconnect = false;
            state.failedAttemptsThisEpisode = 0;
            continue;
        }

        // Device is present in Windows and Voicemeeter enumeration.
        bool hasActiveSession =
            (effectiveType == kVmrDevTypeWdm) &&
            (audioSnap.activeVmSessionNamesLower.count(ToLower(currName)) > 0);

        if (effectiveType == kVmrDevTypeWdm && hasActiveSession) {
            if (state.sawDisconnected || state.pendingReconnect) {
                Wh_Log(L"Bus A%d \"%s\" is already streaming actively.", i + 1,
                       currName.c_str());
            }
            state.sawDisconnected = false;
            state.preserveIfBlank = false;
            state.pendingReconnect = false;
            state.failedAttemptsThisEpisode = 0;
            state.startupRecoveryDone = true;
            continue;
        }

        bool shouldRecover = false;
        if (state.sawDisconnected) {
            shouldRecover = true;
        } else if (effectiveType == kVmrDevTypeWdm &&
                   audioSnap.anyActiveVmSession && !hasActiveSession &&
                   startupGraceElapsed &&
                   (settings.recoverDeadWdmOnStartup ||
                    state.startupRecoveryDone)) {
            shouldRecover = true;
        }

        if (!shouldRecover ||
            state.failedAttemptsThisEpisode >= kMaxRetryAttempts) {
            continue;
        }

        ULONGLONG elapsedSinceAttempt = now - state.lastAttemptTick;
        if (state.lastAttemptTick != 0 &&
            elapsedSinceAttempt < kRetryCooldownMs) {
            DWORD rem = static_cast<DWORD>(kRetryCooldownMs -
                                           elapsedSinceAttempt);
            nextWaitMs = std::min(nextWaitMs, std::max<DWORD>(rem, 50));
            continue;
        }

        if (!state.pendingReconnect) {
            state.pendingReconnect = true;
            state.readySinceTick = now;
            Wh_Log(L"Bus A%d device available (\"%s\", %s); settling %d ms...",
                   i + 1, currName.c_str(), DevTypeToLabel(effectiveType),
                   settings.reconnectDelayMs);
        }

        ULONGLONG settledFor = now - state.readySinceTick;
        if (settledFor < static_cast<ULONGLONG>(settings.reconnectDelayMs)) {
            DWORD rem = static_cast<DWORD>(
                static_cast<ULONGLONG>(settings.reconnectDelayMs) - settledFor);
            nextWaitMs = std::min(nextWaitMs, std::max<DWORD>(rem, 50));
            continue;
        }

        ApplyBusDevice(api, pEnumerator, i, currName, effectiveType, currName,
                       effectiveType, settings);
        if (IsStopRequested()) {
            return 0;
        }
    }

    if (!startupGraceElapsed) {
        DWORD graceRem =
            static_cast<DWORD>(kStartupGraceMs - (now - g_vmConnectedSinceTick));
        nextWaitMs = std::min(nextWaitMs, std::max<DWORD>(graceRem, 100));
    }

    if (now < g_probeUntilTick) {
        nextWaitMs = std::min(nextWaitMs, kProbeTickMs);
    }

    return nextWaitMs;
}

// ---------------------------------------------------------------------------
// Hidden Device-Change Listener Window & Worker Thread
// ---------------------------------------------------------------------------

static LRESULT CALLBACK DeviceChangeWndProc(HWND hWnd,
                                            UINT uMsg,
                                            WPARAM wParam,
                                            LPARAM lParam) {
    if (uMsg == WM_DEVICECHANGE) {
        if (wParam == DBT_DEVICEARRIVAL ||
            wParam == DBT_DEVICEREMOVECOMPLETE ||
            wParam == DBT_DEVNODES_CHANGED) {
            if (g_hWorkEvent) {
                SetEvent(g_hWorkEvent);
            }
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

static DWORD WINAPI MonitorWorkerThread(LPVOID /*lpParam*/) {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(hrCom)) {
        Wh_Log(L"CoInitializeEx failed in worker thread: 0x%08lX",
               static_cast<unsigned long>(hrCom));
        return 1;
    }

    WCHAR className[128] = {};
    swprintf_s(className, L"WhVoicemeeterAutoOut_%s_%lu", WH_MOD_ID,
               GetCurrentThreadId());

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = DeviceChangeWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = className;

    ATOM clsAtom = RegisterClassExW(&wc);
    HWND hDeviceWnd = nullptr;
    HDEVNOTIFY hDevNotify = nullptr;

    if (clsAtom) {
        hDeviceWnd = CreateWindowExW(0, className, L"", 0, 0, 0, 0, 0,
                                     HWND_MESSAGE, nullptr, wc.hInstance,
                                     nullptr);
        if (hDeviceWnd) {
            DEV_BROADCAST_DEVICEINTERFACE_W dbdi = {};
            dbdi.dbcc_size = sizeof(dbdi);
            dbdi.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
            dbdi.dbcc_classguid = kKSCategoryAudio;
            hDevNotify = RegisterDeviceNotificationW(
                hDeviceWnd, &dbdi, DEVICE_NOTIFY_WINDOW_HANDLE);
        }
    }

    IMMDeviceEnumerator* pEnumerator = nullptr;
    AudioNotificationClient* pClient = nullptr;
    bool callbackRegistered = false;

    HRESULT hr = CoCreateInstance(
        __uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
        __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&pEnumerator));
    if (SUCCEEDED(hr) && pEnumerator) {
        pClient = new AudioNotificationClient();
        hr = pEnumerator->RegisterEndpointNotificationCallback(pClient);
        if (SUCCEEDED(hr)) {
            callbackRegistered = true;
            Wh_Log(L"Core Audio endpoint notification registered.");
        } else {
            Wh_Log(L"RegisterEndpointNotificationCallback failed: 0x%08lX",
                   static_cast<unsigned long>(hr));
        }
    } else {
        Wh_Log(L"CoCreateInstance MMDeviceEnumerator failed: 0x%08lX",
               static_cast<unsigned long>(hr));
    }

    VmrApi vmrApi;
    g_probeUntilTick = GetTickCount64() + kEventProbeWindowMs;

    HANDLE waitHandles[2] = {g_hStopEvent, g_hWorkEvent};
    while (!IsStopRequested()) {
        DWORD waitMs = EvaluateBusesAndComputeWaitMs(vmrApi, pEnumerator);
        if (IsStopRequested()) {
            break;
        }

        DWORD waitRes = MsgWaitForMultipleObjectsEx(
            2, waitHandles, waitMs, QS_ALLINPUT, MWMO_INPUTAVAILABLE);

        if (waitRes == WAIT_OBJECT_0) {
            break;
        }
        if (waitRes == WAIT_OBJECT_0 + 1) {
            // A hardware/settings event occurred; probe briefly so slightly
            // delayed Voicemeeter enumeration catches up, then idle at INFINITE.
            g_probeUntilTick = GetTickCount64() + kEventProbeWindowMs;
        } else if (waitRes == WAIT_OBJECT_0 + 2) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                DispatchMessageW(&msg);
            }
        }
    }

    UninitVmrApi(vmrApi);

    if (pEnumerator) {
        if (callbackRegistered && pClient) {
            pEnumerator->UnregisterEndpointNotificationCallback(pClient);
        }
        pEnumerator->Release();
        pEnumerator = nullptr;
    }
    if (pClient) {
        pClient->Release();
        pClient = nullptr;
    }

    if (hDevNotify) {
        UnregisterDeviceNotification(hDevNotify);
    }
    if (hDeviceWnd) {
        DestroyWindow(hDeviceWnd);
    }
    if (clsAtom) {
        UnregisterClassW(className, wc.hInstance);
    }

    CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk Tool Mod Callbacks
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Initializing Voicemeeter Auto Output Select...");
    LoadSettings(false);

    g_hStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hStopEvent) {
        Wh_Log(L"CreateEvent (stop) failed: %lu", GetLastError());
        return FALSE;
    }

    g_hWorkEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_hWorkEvent) {
        Wh_Log(L"CreateEvent (work) failed: %lu", GetLastError());
        CloseHandle(g_hStopEvent);
        g_hStopEvent = nullptr;
        return FALSE;
    }

    g_hWorkerThread =
        CreateThread(nullptr, 0, MonitorWorkerThread, nullptr, 0, nullptr);
    if (!g_hWorkerThread) {
        Wh_Log(L"CreateThread failed: %lu", GetLastError());
        CloseHandle(g_hWorkEvent);
        g_hWorkEvent = nullptr;
        CloseHandle(g_hStopEvent);
        g_hStopEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"Settings changed; reloading configuration.");
    LoadSettings(true);
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninitializing Voicemeeter Auto Output Select...");

    if (g_hStopEvent) {
        SetEvent(g_hStopEvent);
    }

    if (g_hWorkerThread) {
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = nullptr;
    }

    if (g_hWorkEvent) {
        CloseHandle(g_hWorkEvent);
        g_hWorkEvent = nullptr;
    }

    if (g_hStopEvent) {
        CloseHandle(g_hStopEvent);
        g_hStopEvent = nullptr;
    }

    Wh_Log(L"Voicemeeter Auto Output Select uninitialized.");
}

// ---------------------------------------------------------------------------
// Tool-mod launcher boilerplate (verbatim from Windhawk wiki)
// ---------------------------------------------------------------------------

// clang-format off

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
