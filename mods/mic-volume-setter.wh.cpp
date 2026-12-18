// ==WindhawkMod==
// @id              mic-volume-setter
// @name            Mic Volume Setter (multi-device)
// @description     Set volume for several microphones at once, plus a global volume for the rest.
// @version         1.0
// @author          Axsayber
// @github          https://github.com/Axsayber
// @include         windhawk.exe
// @compilerOptions -lole32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Mic Volume Setter (multi-device)

- **Microphones list** — add as many entries as you need; in each one pick a
  microphone from the dropdown (all detected recording devices are pulled in
  automatically) and set its volume.
- **Global volume (%)** — applies to every other microphone not listed above.

Volumes are applied when Windhawk starts, whenever settings change, and on
device connect/disconnect events.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- globalVolume: 100
  $name: "Global volume (for all microphones not listed below, %)"
  #! $min: 0
  #! $max: 100
- rules:
    - - device: ""
        $name: "Microphone"
        #! $dynamicSelect: true
      - volume: 100
        $name: "Volume (%)"
        #! $min: 0
        #! $max: 100
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <audiopolicy.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <functiondiscoverykeys_devpkey.h>
#include <wrl/client.h>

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

// Rebuilds the dropdown options for every rules[i].device entry.
void RefreshDeviceOptions() {
    ComPtr<IMMDeviceEnumerator> enumerator;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                CLSCTX_ALL, IID_PPV_ARGS(&enumerator)))) {
        Wh_Log(L"Failed to create the device enumerator");
        return;
    }

    ComPtr<IMMDeviceCollection> devices;
    if (FAILED(enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE,
                                              &devices))) {
        Wh_Log(L"No active recording devices found");
        return;
    }

    ClearDynamicSelectOptions(L"rules.device");

    UINT count = 0;
    devices->GetCount(&count);
    for (UINT i = 0; i < count; i++) {
        ComPtr<IMMDevice> device;
        if (FAILED(devices->Item(i, &device))) continue;
        std::wstring id = DeviceId(device.Get());
        if (id.empty()) continue;
        std::wstring name = DeviceName(device.Get());
        SetDynamicSelectOption(L"rules.device", id.c_str(),
                                  name.empty() ? id.c_str() : name.c_str());
        Wh_Log(L"Found microphone: %s", name.empty() ? id.c_str()
                                                      : name.c_str());
    }
}

// Applies per-rule volumes to selected devices and the global volume to all
// other active capture devices.
void ApplyVolumes() {
    int globalVolume = ClampPercent(Wh_GetIntSetting(L"globalVolume"));

    // Collect configured device ids -> volume from the rules array.
    std::vector<std::pair<std::wstring, int>> rules;
    for (int i = 0;; i++) {
        wchar_t* devPtr = const_cast<wchar_t*>(
            Wh_GetStringSetting(L"rules[%d].device", i));
        std::wstring deviceId = devPtr ? devPtr : L"";
        if (devPtr) Wh_FreeStringSetting(devPtr);
        if (deviceId.empty()) break;
        int volume = ClampPercent(Wh_GetIntSetting(L"rules[%d].volume", i));
        rules.emplace_back(deviceId, volume);
    }

    ComPtr<IMMDeviceEnumerator> enumerator;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                CLSCTX_ALL, IID_PPV_ARGS(&enumerator)))) {
        Wh_Log(L"Failed to create the device enumerator");
        return;
    }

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

        int percent = globalVolume;  // default for unselected devices
        for (const auto& rule : rules) {
            if (rule.first == id) {
                percent = rule.second;
                break;
            }
        }

        ComPtr<IAudioEndpointVolume> volume;
        if (FAILED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                    nullptr,
                                    (void**)volume.GetAddressOf()))) {
            Wh_Log(L"Cannot get endpoint volume for \"%s\"", name.c_str());
            continue;
        }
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

    RefreshDeviceOptions();
    ApplyVolumes();

    HANDLE events[] = {g_stopEvent, g_wakeEvent};
    while (true) {
        DWORD wait = WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE,
                                            INFINITE);
        if (wait == WAIT_OBJECT_0) break;  // stop requested
        RefreshDeviceOptions();            // device list may have changed
        ApplyVolumes();
    }

    if (watching && enumerator) {
        enumerator->UnregisterEndpointNotificationCallback(watcher);
    }
    watcher->Release();
    CoUninitialize();
    Wh_Log(L"Stopped");
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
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
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    SetEvent(g_wakeEvent);
}

void Wh_ModUninit() {
    Wh_Log(L">");
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_workerThread) WaitForSingleObject(g_workerThread, 5 * 1000);
    CloseHandle(g_workerThread);
    CloseHandle(g_wakeEvent);
    CloseHandle(g_stopEvent);
}
