// ==WindhawkMod==
// @id              mic-volume-setter
// @name            Mic Volume Setter (multi-device)
// @description     Set a volume for each microphone individually plus a global level for the rest — applied on startup, device changes and setting edits
// @version         1.1
// @author          Axsayber
// @github          https://github.com/Axsayber/mic-volume-setter
// @include         windhawk.exe
// @compilerOptions -lole32 -luuid -lshlwapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Mic Volume Setter (multi-device)

[![Source code on GitHub](https://img.shields.io/badge/source-GitHub-181717?logo=github&logoColor=white)](https://github.com/Axsayber/mic-volume-setter)
[![Report an issue](https://img.shields.io/badge/issues-welcome-d73a4a?logo=github&logoColor=white)](https://github.com/Axsayber/mic-volume-setter/issues)

This mod manages **recording devices** (microphones) only — it never touches
playback device volumes.

![Mic Volume Setter — how it works](https://raw.githubusercontent.com/Axsayber/windhawk-mods/main/mods/images/mic-volume-setter-how-it-works.png)

## Highlights

- **Per-microphone volumes** — an unlimited list of devices, each with its
  own level; detected mics are offered as a dropdown on Windhawk 2.0+.
- **Global fallback level** for every microphone not in the list (or leave
  unlisted devices untouched).
- **Always in effect** — levels are re-applied on startup, setting changes
  and device connect/disconnect events.
- **Clean restore** — pre-mod volumes are remembered in Windhawk storage and
  put back when the mod is disabled, surviving restarts and crashes.

- **Microphones list** — add as many entries as you need; each one names a
  recording device (its ID works too) and sets that device's volume. On
  Windhawk 2.0+ all detected microphones are also offered as a dropdown; on
  older versions type any part of the microphone name — matching ignores case.
- **Global volume (%)** — applies to every other microphone not listed above.
  Leave at -1 to leave unlisted devices untouched (the default).

Volumes are applied when Windhawk starts, whenever settings change, and on
device connect/disconnect events. Because any device event re-applies the
configured levels, a microphone volume you changed by hand can be reset by an
unrelated device connecting or disconnecting — this mod is meant to keep the
configured levels in effect.

When the mod is disabled cleanly, each microphone's pre-mod level (remembered
in Windhawk's mod storage, so it survives restarts and crashes) is put back
automatically. If a device is unavailable at that moment or the restore call
fails, its volume may stay where this mod last set it; the remembered value is
kept and retried on the next disable. Snapshots of devices that are no longer
configured are restored when the mod starts again.

## Links

- **Source code & issue tracker:** <https://github.com/Axsayber/mic-volume-setter>
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- globalVolume: -1
  $name: "Global volume (%) for microphones not listed below; -1 = leave untouched"
- rules:
    - - device: ""
        $name: "Microphone"
        $description: "Pick a microphone, or type part of its name"
        #! $dynamicSelect: true
      - volume: 100
        $name: "Volume (%)"
        #! $min: 0
        #! $max: 100
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <functiondiscoverykeys_devpkey.h>
#include <shlwapi.h>
#include <wrl/client.h>
#include <windhawk_utils.h>

#include <atomic>
#include <map>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;

namespace {

// ---- $dynamicSelect option helpers (pre-2.0 compatible)
// Windhawk 2.0 declares Wh_SetDynamicSelectOption & friends in a header that
// older compilers don't have, so the options are written directly to local
// storage under ::wh_select_option::<path>::<value> with Wh_SetStringValue /
// Wh_DeleteValue, which every version has. Values written per path are
// remembered here, since local storage can't be listed for clearing.
std::map<std::wstring, std::vector<std::wstring>> g_selectOptionValues;

void ClearDynamicSelectOptions(PCWSTR settingPath) {
    std::wstring path = settingPath ? settingPath : L"";
    auto it = g_selectOptionValues.find(path);
    if (it != g_selectOptionValues.end()) {
        for (const auto& value : it->second) {
            std::wstring name =
                L"::wh_select_option::" + path + L"::" + value;
            Wh_DeleteValue(name.c_str());
        }
        g_selectOptionValues.erase(it);
    }
}

void SetDynamicSelectOption(PCWSTR settingPath, PCWSTR value, PCWSTR label) {
    std::wstring path = settingPath ? settingPath : L"";
    std::wstring val = value ? value : L"";
    std::wstring name = L"::wh_select_option::" + path + L"::" + val;
    Wh_SetStringValue(name.c_str(), label ? label : L"");
    auto& values = g_selectOptionValues[path];
    for (const auto& existing : values) {
        if (existing == val) return;  // already remembered
    }
    values.push_back(val);
}

std::wstring DeviceId(IMMDevice* device) {
    LPWSTR id = nullptr;
    std::wstring result;
    if (SUCCEEDED(device->GetId(&id)) && id) {
        result = id;
        CoTaskMemFree(id);
    }
    return result;
}

std::wstring DeviceName(IMMDevice* device) {
    ComPtr<IPropertyStore> store;
    if (FAILED(device->OpenPropertyStore(STGM_READ, &store))) return {};
    PROPVARIANT value;
    PropVariantInit(&value);
    std::wstring name;
    if (SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &value)) &&
        value.vt == VT_LPWSTR && value.pwszVal) {
        name = value.pwszVal;
    }
    PropVariantClear(&value);
    return name;
}

int ClampPercent(int v) {
    if (v < 0) return 0;
    if (v > 100) return 100;
    return v;
}

// Case-insensitive substring test (Unicode-aware); lets a rule name only
// part of the device. StrStrIW folds case across locales, unlike towlower.
bool ContainsCi(const std::wstring& text, const std::wstring& needle) {
    if (needle.empty()) return false;
    return StrStrIW(text.c_str(), needle.c_str()) != nullptr;
}

// ---- Volume rules helpers
struct VolumeRule {
    std::wstring device;  // exact id or name substring (case-insensitive)
    int volume;           // percent, clamped to 0..100
};

// Reads the configured rules array from settings.
std::vector<VolumeRule> CollectVolumeRules() {
    std::vector<VolumeRule> rules;
    for (int i = 0;; i++) {
        WindhawkUtils::StringSetting deviceSetting =
            WindhawkUtils::StringSetting::make(L"rules[%d].device", i);
        if (!deviceSetting.get() || !*deviceSetting.get()) break;
        int volume = ClampPercent(Wh_GetIntSetting(L"rules[%d].volume", i));
        rules.push_back({deviceSetting.get(), volume});
    }
    return rules;
}

// Effective percent for a device: the first matching rule wins, otherwise the
// global volume (-1 means "leave untouched").
int EffectivePercent(const std::wstring& id, const std::wstring& name,
                     int globalVolume, const std::vector<VolumeRule>& rules) {
    for (const auto& rule : rules) {
        if (rule.device == id ||
            (!rule.device.empty() && ContainsCi(name, rule.device))) {
            return rule.volume;
        }
    }
    return globalVolume;
}

// ---- Pre-mod volume snapshots
// Windows persists endpoint volumes, so without a snapshot a mod-disabled
// state would keep whatever level this mod last wrote. Before the first write
// to a device its current master volume is saved in mod storage under
// micVolumeSnapshot::<deviceId> as an int in tenths of a percent (375 = 37.5%); on
// worker exit every remembered level is restored, and its key is deleted only
// after the restore call succeeds — a failed restore keeps the key so the next
// disable retries it. The set of snapshotted device ids is mirrored into mod
// storage (micSnapCount + micSnapDevice0..N) so snapshots survive mod restarts
// and crashes: at startup, registered devices that this session will not write
// to get their snapshot restored and cleaned up. Wh_GetIntValue's -1 default
// tells "no snapshot" apart from a stored 0 (mute).
std::vector<std::wstring> g_snapshotDevices;

std::wstring SnapshotKey(const std::wstring& deviceId) {
    return L"micVolumeSnapshot::" + deviceId;
}

std::wstring SnapshotSlotKey(int index) {
    wchar_t key[32];
    swprintf(key, ARRAYSIZE(key), L"micSnapDevice%d", index);
    return key;
}

// Loads the persistent device-id registry into g_snapshotDevices.
void LoadSnapshotRegistry() {
    int count = Wh_GetIntValue(L"micSnapCount", 0);
    for (int i = 0; i < count; i++) {
        wchar_t buffer[128];
        size_t length = Wh_GetStringValue(SnapshotSlotKey(i).c_str(), buffer,
                                          ARRAYSIZE(buffer));
        if (length > 0) g_snapshotDevices.push_back(buffer);
    }
}

// Persists the current device-id list to the registry.
void SaveSnapshotRegistry() {
    Wh_SetIntValue(L"micSnapCount", static_cast<int>(g_snapshotDevices.size()));
    for (size_t i = 0; i < g_snapshotDevices.size(); i++) {
        Wh_SetStringValue(SnapshotSlotKey(static_cast<int>(i)).c_str(),
                          g_snapshotDevices[i].c_str());
    }
}

void TrackSnapshotDevice(const std::wstring& id) {
    for (const auto& existing : g_snapshotDevices) {
        if (existing == id) return;
    }
    g_snapshotDevices.push_back(id);
    SaveSnapshotRegistry();
}

// Saves the device's current level unless a snapshot already exists.
void CaptureSnapshot(IAudioEndpointVolume* volume, const std::wstring& id) {
    TrackSnapshotDevice(id);  // restore even if capture fails or key is stale
    if (Wh_GetIntValue(SnapshotKey(id).c_str(), -1) >= 0) return;
    float current = 0.0f;
    if (FAILED(volume->GetMasterVolumeLevelScalar(&current))) return;
    Wh_SetIntValue(SnapshotKey(id).c_str(),
                   static_cast<int>(current * 1000.0f + 0.5f));
}

// Puts every remembered level back and deletes each snapshot key only after a
// successful SetMasterVolumeLevelScalar, so failures keep the key for retry on
// the next disable. Devices whose restore failed (or that are no longer
// present) stay in g_snapshotDevices and the registry. Called on worker exit,
// before COM is uninitialized.
void RestoreSnapshots(IMMDeviceEnumerator* sharedEnumerator) {
    ComPtr<IMMDeviceEnumerator> localEnumerator;
    IMMDeviceEnumerator* enumerator = sharedEnumerator;
    if (!enumerator &&
        FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                 CLSCTX_ALL, IID_PPV_ARGS(&localEnumerator)))) {
        Wh_Log(L"Failed to create the device enumerator for restore");
        return;
    }
    if (!enumerator) enumerator = localEnumerator.Get();

    std::vector<std::wstring> remaining;
    for (const std::wstring& id : g_snapshotDevices) {
        std::wstring key = SnapshotKey(id);
        int stored = Wh_GetIntValue(key.c_str(), -1);
        if (stored < 0) continue;  // nothing remembered — drop from registry
        ComPtr<IMMDevice> device;
        ComPtr<IAudioEndpointVolume> volume;
        float level = static_cast<float>(stored) / 1000.0f;
        if (level < 0.0f) level = 0.0f;
        bool restored = false;
        if (SUCCEEDED(enumerator->GetDevice(id.c_str(), &device)) &&
            SUCCEEDED(device->Activate(__uuidof(IAudioEndpointVolume),
                                       CLSCTX_ALL, nullptr,
                                       (void**)volume.GetAddressOf()))) {
            if (SUCCEEDED(volume->SetMasterVolumeLevelScalar(level, nullptr))) {
                Wh_Log(L"Restored pre-mod volume for device %s", id.c_str());
                restored = true;
            } else {
                Wh_Log(L"Failed to restore volume for device %s", id.c_str());
            }
        } else {
            Wh_Log(L"Device %s unavailable for volume restore", id.c_str());
        }
        if (restored) {
            Wh_DeleteValue(key.c_str());
        } else {
            remaining.push_back(id);  // keep key + registry entry for retry
        }
    }
    g_snapshotDevices = remaining;
    SaveSnapshotRegistry();
}

// Restores snapshots of registered devices that this session will not write to
// (removed from the rules, unplugged, or global volume left "untouched"), so
// stale mod-written levels don't linger across restarts. Keys are deleted only
// after a successful restore; failures keep the key for retry at the next
// disable. Called once at worker startup, before volumes are applied.
void RestoreStaleSnapshots(IMMDeviceEnumerator* sharedEnumerator) {
    if (g_snapshotDevices.empty()) return;

    int globalVolume = Wh_GetIntSetting(L"globalVolume");
    if (globalVolume > 100) globalVolume = 100;
    std::vector<VolumeRule> rules = CollectVolumeRules();

    // The shared enumerator can be null when its creation failed at worker
    // start; fall back to a local one like the other restore/apply paths do.
    ComPtr<IMMDeviceEnumerator> localEnumerator;
    IMMDeviceEnumerator* enumerator = sharedEnumerator;
    if (!enumerator &&
        FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                 CLSCTX_ALL, IID_PPV_ARGS(&localEnumerator)))) {
        Wh_Log(L"Failed to create the device enumerator for stale restore");
        return;  // snapshots stay registered for the next attempt
    }
    if (!enumerator) enumerator = localEnumerator.Get();

    ComPtr<IMMDeviceCollection> devices;
    if (FAILED(enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE,
                                              &devices))) {
        return;  // cannot enumerate — leave snapshots for the next attempt
    }
    UINT count = 0;
    devices->GetCount(&count);

    std::vector<std::wstring> stale;
    for (const std::wstring& id : g_snapshotDevices) {
        bool targeted = false;
        for (UINT i = 0; i < count && !targeted; i++) {
            ComPtr<IMMDevice> device;
            if (FAILED(devices->Item(i, &device))) continue;
            if (DeviceId(device.Get()) != id) continue;
            std::wstring name = DeviceName(device.Get());
            targeted = EffectivePercent(id, name, globalVolume, rules) >= 0;
        }
        if (!targeted) stale.push_back(id);
    }

    for (const std::wstring& id : stale) {
        std::wstring key = SnapshotKey(id);
        int stored = Wh_GetIntValue(key.c_str(), -1);
        if (stored < 0) continue;
        ComPtr<IMMDevice> device;
        ComPtr<IAudioEndpointVolume> volume;
        float level = static_cast<float>(stored) / 1000.0f;
        if (level < 0.0f) level = 0.0f;
        bool restored = false;
        if (SUCCEEDED(enumerator->GetDevice(id.c_str(), &device)) &&
            SUCCEEDED(device->Activate(__uuidof(IAudioEndpointVolume),
                                       CLSCTX_ALL, nullptr,
                                       (void**)volume.GetAddressOf()))) {
            if (SUCCEEDED(volume->SetMasterVolumeLevelScalar(level, nullptr))) {
                Wh_Log(L"Restored stale snapshot for untargeted device %s",
                       id.c_str());
                restored = true;
            } else {
                Wh_Log(L"Failed to restore stale snapshot for device %s",
                       id.c_str());
            }
        } else {
            Wh_Log(L"Device %s unavailable for stale-snapshot restore",
                   id.c_str());
        }
        if (restored) Wh_DeleteValue(key.c_str());
    }

    // Drop restored/absent entries from the in-memory list; keys that failed
    // to restore stay registered for retry.
    std::vector<std::wstring> kept;
    for (const std::wstring& id : g_snapshotDevices) {
        bool wasStale = false;
        for (const std::wstring& s : stale) {
            if (s == id) { wasStale = true; break; }
        }
        if (wasStale && Wh_GetIntValue(SnapshotKey(id).c_str(), -1) < 0) {
            continue;  // restored and cleaned — no longer tracked
        }
        kept.push_back(id);
    }
    g_snapshotDevices = kept;
    SaveSnapshotRegistry();
}

// Rebuilds the dropdown options for every rules[i].device entry. Skips the
// storage writes entirely when the device list hasn't changed, so routine
// events (e.g. a default-device switch) don't churn local storage.
void RefreshDeviceOptions(IMMDeviceEnumerator* sharedEnumerator) {
    static std::vector<std::pair<std::wstring, std::wstring>> lastPublished;

    ComPtr<IMMDeviceEnumerator> localEnumerator;
    IMMDeviceEnumerator* enumerator = sharedEnumerator;
    if (!enumerator &&
        FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                CLSCTX_ALL, IID_PPV_ARGS(&localEnumerator)))) {
        Wh_Log(L"Failed to create the device enumerator");
        return;
    }
    if (!enumerator) enumerator = localEnumerator.Get();

    ComPtr<IMMDeviceCollection> devices;
    if (FAILED(enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE,
                                              &devices))) {
        Wh_Log(L"No active recording devices found");
        return;
    }

    std::vector<std::pair<std::wstring, std::wstring>> published;
    UINT count = 0;
    devices->GetCount(&count);
    for (UINT i = 0; i < count; i++) {
        ComPtr<IMMDevice> device;
        if (FAILED(devices->Item(i, &device))) continue;
        std::wstring id = DeviceId(device.Get());
        if (id.empty()) continue;
        std::wstring name = DeviceName(device.Get());
        published.emplace_back(id, name.empty() ? id : name);
    }

    if (published == lastPublished) return;  // unchanged — skip storage writes
    lastPublished = published;

    ClearDynamicSelectOptions(L"rules.device");
    for (const auto& option : published) {
        SetDynamicSelectOption(L"rules.device", option.first.c_str(),
                               option.second.c_str());
        Wh_Log(L"Found microphone: %s", option.second.c_str());
    }
}

// Applies per-rule volumes to selected devices and the global volume to all
// other active capture devices.
void ApplyVolumes(IMMDeviceEnumerator* sharedEnumerator) {
    int globalVolume = Wh_GetIntSetting(L"globalVolume");  // -1 = leave untouched
    if (globalVolume > 100) globalVolume = 100;  // clamp: >1.0 would be rejected

    std::vector<VolumeRule> rules = CollectVolumeRules();

    ComPtr<IMMDeviceEnumerator> localEnumerator;
    IMMDeviceEnumerator* enumerator = sharedEnumerator;
    if (!enumerator &&
        FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                CLSCTX_ALL, IID_PPV_ARGS(&localEnumerator)))) {
        Wh_Log(L"Failed to create the device enumerator");
        return;
    }
    if (!enumerator) enumerator = localEnumerator.Get();

    ComPtr<IMMDeviceCollection> devices;
    if (FAILED(enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE,
                                              &devices))) {
        Wh_Log(L"No active recording devices found");
        return;
    }

    UINT count = 0;
    devices->GetCount(&count);
    for (UINT i = 0; i < count; i++) {
        ComPtr<IMMDevice> device;
        if (FAILED(devices->Item(i, &device))) continue;
        std::wstring id = DeviceId(device.Get());
        std::wstring name = DeviceName(device.Get());

        int percent = EffectivePercent(id, name, globalVolume, rules);
        if (percent < 0) continue;  // global volume left at "untouched"

        ComPtr<IAudioEndpointVolume> volume;
        if (FAILED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                    nullptr,
                                    (void**)volume.GetAddressOf()))) {
            Wh_Log(L"Cannot get endpoint volume for \"%s\"", name.c_str());
            continue;
        }
        CaptureSnapshot(volume.Get(), id);  // remember pre-mod level once
        if (FAILED(volume->SetMasterVolumeLevelScalar(percent / 100.0f,
                                                      nullptr))) {
            Wh_Log(L"Failed to set volume for \"%s\"", name.c_str());
            continue;
        }
        Wh_Log(L"Applied %d%% to microphone \"%s\"", percent, name.c_str());
    }
}

class DeviceWatcher final : public IMMNotificationClient {
   public:
    explicit DeviceWatcher(HANDLE event) : m_event(event) {}

    STDMETHODIMP QueryInterface(REFIID riid, void** object) override {
        if (!object) return E_POINTER;
        if (IsEqualIID(riid, __uuidof(IUnknown)) ||
            IsEqualIID(riid, __uuidof(IMMNotificationClient))) {
            *object = static_cast<IMMNotificationClient*>(this);
        } else {
            *object = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }

    STDMETHODIMP_(ULONG) AddRef() override { return ++m_refs; }

    STDMETHODIMP_(ULONG) Release() override {
        ULONG refs = --m_refs;
        if (refs == 0) delete this;
        return refs;
    }

    // Any capture-device change refreshes options and re-applies volumes.
    STDMETHODIMP OnDefaultDeviceChanged(EDataFlow flow, ERole, LPCWSTR) override {
        if (flow == eCapture) SetEvent(m_event);
        return S_OK;
    }
    STDMETHODIMP OnDeviceStateChanged(LPCWSTR deviceId, DWORD newState) override {
        if (newState == DEVICE_STATE_ACTIVE ||
            newState == DEVICE_STATE_UNPLUGGED) {
            SetEvent(m_event);
        }
        return S_OK;
    }
    STDMETHODIMP OnDeviceAdded(LPCWSTR) override {
        SetEvent(m_event);
        return S_OK;
    }
    STDMETHODIMP OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    STDMETHODIMP OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;
    }

   private:
    std::atomic<ULONG> m_refs{1};
    HANDLE m_event;
};

HANDLE g_stopEvent;
HANDLE g_wakeEvent;
HANDLE g_workerThread;

DWORD WINAPI WorkerThread(LPVOID) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        Wh_Log(L"COM init failed");
        return 1;
    }

    ComPtr<IMMDeviceEnumerator> enumerator;
    DeviceWatcher* watcher = new DeviceWatcher(g_wakeEvent);
    bool watching = false;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                   CLSCTX_ALL, IID_PPV_ARGS(&enumerator)))) {
        watching = SUCCEEDED(
            enumerator->RegisterEndpointNotificationCallback(watcher));
    }

    // Recover snapshots from previous runs and clean up devices this session
    // will not write to before applying any volumes.
    LoadSnapshotRegistry();
    RestoreStaleSnapshots(enumerator.Get());

    RefreshDeviceOptions(enumerator.Get());
    ApplyVolumes(enumerator.Get());

    HANDLE events[] = {g_stopEvent, g_wakeEvent};
    while (true) {
        DWORD wait = WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE,
                                            INFINITE);
        if (wait == WAIT_OBJECT_0) break;  // stop requested
        RefreshDeviceOptions(enumerator.Get());  // list may have changed
        ApplyVolumes(enumerator.Get());
    }

    if (watching && enumerator) {
        enumerator->UnregisterEndpointNotificationCallback(watcher);
    }
    watcher->Release();
    RestoreSnapshots(enumerator.Get());  // put pre-mod levels back on disable
    // Release every COM reference before uninitializing the thread; otherwise
    // destructors would run after CoUninitialize and can crash on exit.
    enumerator.Reset();
    CoUninitialize();
    Wh_Log(L"Stopped");
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_wakeEvent) {
        Wh_Log(L"CreateEvent failed");
        return FALSE;
    }
    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed");
        CloseHandle(g_wakeEvent);
        CloseHandle(g_stopEvent);
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    SetEvent(g_wakeEvent);
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    if (g_stopEvent) SetEvent(g_stopEvent);
    // The worker unregisters its callback and releases COM before exiting;
    // wait as long as needed so nothing outlives the mod.
    if (g_workerThread) WaitForSingleObject(g_workerThread, INFINITE);
    CloseHandle(g_workerThread);
    CloseHandle(g_wakeEvent);
    CloseHandle(g_stopEvent);
}

// clang-format off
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
