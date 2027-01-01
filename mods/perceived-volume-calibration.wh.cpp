// ==WindhawkMod==
// @id              perceived-volume-calibration
// @name            Perceived Volume Calibration
// @description     Calibrate the Windows volume by ear, so 50 is your comfortable level and every step is a gentle one. Set up right inside Settings > System > Sound
// @version         1.0
// @author          Hosein
// @github          https://github.com/hosein8810
// @include         explorer.exe
// @include         ShellHost.exe
// @include         ShellExperienceHost.exe
// @include         SystemSettings.exe
// @include         SndVol.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lwinmm
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Perceived Volume Calibration

For speakers that are so loud that the whole useful range is squeezed into the
first few volume steps.

![The calibration card in Settings](https://raw.githubusercontent.com/hosein8810/windhawk-mods/screenshots/perceived-volume-calibration.png)

You choose three loudness levels by ear, and the mod rebuilds the volume scale
around them:

| Volume | Meaning |
|--------|---------|
| 0      | Silent |
| 1      | The quietest level you can still hear |
| 50     | Your comfortable listening level |
| 100    | The loudest you ever want |

Between these points the level changes evenly in decibels, which matches how
loudness is heard.

## Setup
1. After enabling the mod, sign out and back in once (so that the taskbar and
   volume flyout pick up the new scale).
2. Open **Settings > System > Sound**. Under **Volume**, press **Calibrate**.
3. Follow the three steps and press **Save**.

Calibration is stored per output device, so speakers and headphones each get
their own. Devices you haven't calibrated, and microphones, are not changed.

## Notes
* The new scale is what the Windows volume controls show and use (volume keys,
  quick settings, Settings, the volume mixer). Other programs that read the
  system volume directly still see the original numbers.
* **Reset** in Settings (or disabling the mod) returns to the standard Windows
  scale. Your current loudness doesn't change, only the number shown for it.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- keyStep: 2
  $name: Volume key step
  $description: >-
    How much one press of a volume key changes the calibrated volume (1-10)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>

#include <mmdeviceapi.h>

#include <endpointvolume.h>
#include <mmsystem.h>

#include <initguid.h>

#include <functiondiscoverykeys_devpkey.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;

////////////////////////////////////////////////////////////////////////////////
// State

// Endpoint levels in dB for the calibrated volumes 1, 50 and 100.
struct Calibration {
    float quiet;
    float comfort;
    float loud;
};

std::atomic<int> g_keyStep{2};
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_hooksReady{false};
HANDLE g_stopEvent;
HANDLE g_hookThread;
HANDLE g_uiThread;
// Keep the DLLs of the hooked functions loaded.
HMODULE g_deviceModule;
HMODULE g_audioModule;

std::mutex g_mutex;
// IAudioEndpointVolume instance -> endpoint ID.
std::map<void*, std::wstring> g_endpointIds;
// Instances which couldn't be identified -> when to try again.
std::map<void*, ULONGLONG> g_guessRetryTime;
// Endpoint ID -> calibration, a cache of the mod storage.
std::map<std::wstring, std::optional<Calibration>> g_calibrations;
int g_revision = -1;
ULONGLONG g_revisionCheckTime;
// Last volume requested per instance, to report it back exactly.
struct LastSet {
    float db;
    float volume;
};
std::map<void*, LastSet> g_lastSet;

using Activate_t = HRESULT(STDMETHODCALLTYPE*)(IMMDevice*,
                                               REFIID,
                                               DWORD,
                                               PROPVARIANT*,
                                               void**);
using RegisterNotify_t = HRESULT(STDMETHODCALLTYPE*)(
    IAudioEndpointVolume*,
    IAudioEndpointVolumeCallback*);
using SetLevel_t = HRESULT(STDMETHODCALLTYPE*)(IAudioEndpointVolume*,
                                               float,
                                               LPCGUID);
using GetLevel_t = HRESULT(STDMETHODCALLTYPE*)(IAudioEndpointVolume*, float*);
using GetStepInfo_t = HRESULT(STDMETHODCALLTYPE*)(IAudioEndpointVolume*,
                                                  UINT*,
                                                  UINT*);
using Step_t = HRESULT(STDMETHODCALLTYPE*)(IAudioEndpointVolume*, LPCGUID);

Activate_t Activate_Original;
RegisterNotify_t RegisterNotify_Original;
RegisterNotify_t UnregisterNotify_Original;
SetLevel_t SetLevel_Original;
SetLevel_t SetScalar_Original;
GetLevel_t GetLevel_Original;
GetLevel_t GetScalar_Original;
GetStepInfo_t GetStepInfo_Original;
Step_t StepUp_Original;
Step_t StepDown_Original;

////////////////////////////////////////////////////////////////////////////////
// Volume scale

float VolumeToDb(const Calibration& c, float volume, float minDb) {
    auto lerp = [](float a, float b, float t) { return a + (b - a) * t; };
    if (volume <= 0) {
        return minDb;
    }
    if (volume < 1) {
        return lerp(minDb, c.quiet, volume);
    }
    if (volume <= 50) {
        return lerp(c.quiet, c.comfort, (volume - 1) / 49);
    }
    return lerp(c.comfort, c.loud, (std::min(volume, 100.0f) - 50) / 50);
}

float DbToVolume(const Calibration& c, float db, float minDb) {
    float volume;
    if (db <= minDb + 0.01f) {
        return 0;
    } else if (db <= c.quiet) {
        return 1;
    } else if (db <= c.comfort) {
        volume = 1 + 49 * (db - c.quiet) / (c.comfort - c.quiet);
    } else if (db < c.loud) {
        volume = 50 + 50 * (db - c.comfort) / (c.loud - c.comfort);
    } else {
        return 100;
    }

    float rounded = std::round(volume);
    return std::fabs(volume - rounded) < 0.25f ? rounded : volume;
}

////////////////////////////////////////////////////////////////////////////////
// Calibration storage

std::wstring StorageKey(const std::wstring& id) {
    uint64_t hash = 14695981039346656037ULL;
    for (wchar_t ch : id) {
        hash = (hash ^ ch) * 1099511628211ULL;
    }
    WCHAR key[32];
    swprintf_s(key, L"cal_%016llx", hash);
    return key;
}

std::optional<Calibration> ReadCalibration(const std::wstring& id) {
    WCHAR value[64];
    Wh_GetStringValue(StorageKey(id).c_str(), value, ARRAYSIZE(value));
    int quiet, comfort, loud;
    if (swscanf_s(value, L"%d,%d,%d", &quiet, &comfort, &loud) != 3 ||
        quiet >= comfort || comfort >= loud) {
        return std::nullopt;
    }
    return Calibration{quiet / 100.0f, comfort / 100.0f, loud / 100.0f};
}

void WriteCalibration(const std::wstring& id,
                      const std::optional<Calibration>& calibration) {
    if (calibration) {
        WCHAR value[64];
        swprintf_s(value, L"%d,%d,%d",
                   static_cast<int>(std::lround(calibration->quiet * 100)),
                   static_cast<int>(std::lround(calibration->comfort * 100)),
                   static_cast<int>(std::lround(calibration->loud * 100)));
        Wh_SetStringValue(StorageKey(id).c_str(), value);
    } else {
        Wh_DeleteValue(StorageKey(id).c_str());
    }
    Wh_SetIntValue(L"revision", Wh_GetIntValue(L"revision", 0) + 1);

    std::lock_guard lock(g_mutex);
    g_revisionCheckTime = 0;
}

std::optional<Calibration> CalibrationForId(const std::wstring& id) {
    std::lock_guard lock(g_mutex);

    // Other processes may change the calibration.
    ULONGLONG now = GetTickCount64();
    if (now - g_revisionCheckTime > 500) {
        g_revisionCheckTime = now;
        int revision = Wh_GetIntValue(L"revision", 0);
        if (revision != g_revision) {
            g_revision = revision;
            g_calibrations.clear();
            g_lastSet.clear();
        }
    }

    auto it = g_calibrations.find(id);
    if (it == g_calibrations.end()) {
        it = g_calibrations.emplace(id, ReadCalibration(id)).first;
    }
    return it->second;
}

////////////////////////////////////////////////////////////////////////////////
// Endpoint identification

std::wstring DeviceId(IMMDevice* device) {
    std::wstring result;
    LPWSTR id = nullptr;
    if (SUCCEEDED(device->GetId(&id))) {
        result = id;
        CoTaskMemFree(id);
    }
    return result;
}

winrt::com_ptr<IMMDevice> DefaultRenderDevice() {
    winrt::com_ptr<IMMDeviceEnumerator> enumerator;
    winrt::com_ptr<IMMDevice> device;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                   CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                   enumerator.put_void()))) {
        enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, device.put());
    }
    return device;
}

// For the mod's own use. Skips the Activate hook, so that these instances aren't
// tracked.
winrt::com_ptr<IAudioEndpointVolume> EndpointVolume(IMMDevice* device) {
    winrt::com_ptr<IAudioEndpointVolume> volume;
    if (!device) {
        return volume;
    }
    if (Activate_Original) {
        Activate_Original(device, __uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                          nullptr, volume.put_void());
    } else {
        device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                         volume.put_void());
    }
    return volume;
}

// The properties by which an instance is matched to a device.
struct EndpointState {
    float minDb, maxDb, incrementDb, db;
    UINT channels;
    BOOL muted;
};

bool GetEndpointState(IAudioEndpointVolume* endpoint, EndpointState* state) {
    return SUCCEEDED(endpoint->GetVolumeRange(&state->minDb, &state->maxDb,
                                              &state->incrementDb)) &&
           SUCCEEDED(GetLevel_Original(endpoint, &state->db)) &&
           SUCCEEDED(endpoint->GetChannelCount(&state->channels)) &&
           SUCCEEDED(endpoint->GetMute(&state->muted));
}

// For instances which were created before the mod was loaded: identifies the
// device only if exactly one active device looks like it, and that device is an
// output. isInput is set if the only match is an input device.
std::wstring GuessEndpointId(IAudioEndpointVolume* endpoint, bool* isInput) {
    *isInput = false;
    EndpointState wanted;
    if (!GetEndpointState(endpoint, &wanted)) {
        return L"";
    }

    winrt::com_ptr<IMMDeviceEnumerator> enumerator;
    winrt::com_ptr<IMMDeviceCollection> devices;
    UINT count = 0;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                enumerator.put_void())) ||
        FAILED(enumerator->EnumAudioEndpoints(eAll, DEVICE_STATE_ACTIVE,
                                              devices.put())) ||
        FAILED(devices->GetCount(&count))) {
        return L"";
    }

    std::wstring match;
    int matches = 0;
    bool isOutput = false;
    for (UINT i = 0; i < count; i++) {
        winrt::com_ptr<IMMDevice> device;
        if (FAILED(devices->Item(i, device.put()))) {
            continue;
        }

        auto volume = EndpointVolume(device.get());
        EndpointState state;
        if (!volume || !GetEndpointState(volume.get(), &state) ||
            state.minDb != wanted.minDb || state.maxDb != wanted.maxDb ||
            state.incrementDb != wanted.incrementDb ||
            state.channels != wanted.channels || state.muted != wanted.muted ||
            std::fabs(state.db - wanted.db) > 0.01f) {
            continue;
        }

        auto mmEndpoint = device.try_as<IMMEndpoint>();
        EDataFlow flow;
        isOutput = mmEndpoint && SUCCEEDED(mmEndpoint->GetDataFlow(&flow)) &&
                   flow == eRender;
        match = DeviceId(device.get());
        matches++;
    }

    *isInput = matches == 1 && !isOutput;
    return matches == 1 && isOutput ? match : L"";
}

// mayGuess is false where the work of identifying a device isn't acceptable.
std::optional<Calibration> CalibrationFor(IAudioEndpointVolume* endpoint,
                                          bool mayGuess = true) {
    if (g_unloading) {
        return std::nullopt;
    }

    std::wstring id;
    {
        std::lock_guard lock(g_mutex);
        auto it = g_endpointIds.find(endpoint);
        if (it != g_endpointIds.end()) {
            id = it->second;
        } else if (!mayGuess ||
                   GetTickCount64() < g_guessRetryTime[endpoint]) {
            return std::nullopt;
        }
    }

    if (id.empty()) {
        bool isInput;
        id = GuessEndpointId(endpoint, &isInput);
        std::lock_guard lock(g_mutex);
        if (id.empty()) {
            // An input device is never calibrated, don't try it again.
            g_guessRetryTime[endpoint] =
                isInput ? ~0ULL : GetTickCount64() + 5000;
            return std::nullopt;
        }
        g_endpointIds[endpoint] = id;
        g_guessRetryTime.erase(endpoint);
    }

    return CalibrationForId(id);
}

////////////////////////////////////////////////////////////////////////////////
// Hooks

HRESULT GetCalibratedVolume(IAudioEndpointVolume* endpoint,
                            const Calibration& calibration,
                            float* volume) {
    float db, minDb, maxDb, incrementDb;
    HRESULT hr = GetLevel_Original(endpoint, &db);
    if (FAILED(hr)) {
        return hr;
    }
    hr = endpoint->GetVolumeRange(&minDb, &maxDb, &incrementDb);
    if (FAILED(hr)) {
        return hr;
    }

    {
        std::lock_guard lock(g_mutex);
        auto it = g_lastSet.find(endpoint);
        if (it != g_lastSet.end() && std::fabs(it->second.db - db) < 0.01f) {
            *volume = it->second.volume;
            return hr;
        }
    }

    *volume = DbToVolume(calibration, db, minDb);
    return hr;
}

HRESULT SetCalibratedVolume(IAudioEndpointVolume* endpoint,
                            const Calibration& calibration,
                            float volume,
                            LPCGUID context) {
    float minDb, maxDb, incrementDb;
    HRESULT hr = endpoint->GetVolumeRange(&minDb, &maxDb, &incrementDb);
    if (FAILED(hr)) {
        return hr;
    }

    float db =
        std::clamp(VolumeToDb(calibration, volume, minDb), minDb, maxDb);
    {
        // Set before the call so that notifications see it.
        std::lock_guard lock(g_mutex);
        g_lastSet[endpoint] = {db, volume};
    }
    hr = SetLevel_Original(endpoint, db, context);

    // The device may round the level to its own steps.
    float applied;
    if (SUCCEEDED(hr) && SUCCEEDED(GetLevel_Original(endpoint, &applied))) {
        std::lock_guard lock(g_mutex);
        g_lastSet[endpoint] = {applied, volume};
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE SetScalar_Hook(IAudioEndpointVolume* endpoint,
                                         float level,
                                         LPCGUID context) {
    if (level >= 0 && level <= 1) {
        if (auto calibration = CalibrationFor(endpoint)) {
            return SetCalibratedVolume(endpoint, *calibration, level * 100,
                                       context);
        }
    }
    return SetScalar_Original(endpoint, level, context);
}

HRESULT STDMETHODCALLTYPE GetScalar_Hook(IAudioEndpointVolume* endpoint,
                                         float* level) {
    if (level) {
        if (auto calibration = CalibrationFor(endpoint)) {
            float volume;
            HRESULT hr = GetCalibratedVolume(endpoint, *calibration, &volume);
            if (SUCCEEDED(hr)) {
                *level = volume / 100;
            }
            return hr;
        }
    }
    return GetScalar_Original(endpoint, level);
}

HRESULT STDMETHODCALLTYPE GetStepInfo_Hook(IAudioEndpointVolume* endpoint,
                                           UINT* step,
                                           UINT* stepCount) {
    HRESULT hr = GetStepInfo_Original(endpoint, step, stepCount);
    if (SUCCEEDED(hr) && step && stepCount && *stepCount > 1) {
        if (auto calibration = CalibrationFor(endpoint)) {
            float volume;
            if (SUCCEEDED(
                    GetCalibratedVolume(endpoint, *calibration, &volume))) {
                *step = std::lround(volume / 100 * (*stepCount - 1));
            }
        }
    }
    return hr;
}

HRESULT StepVolume(IAudioEndpointVolume* endpoint,
                   const Calibration& calibration,
                   int direction,
                   LPCGUID context) {
    float volume, before;
    HRESULT hr = GetCalibratedVolume(endpoint, calibration, &volume);
    if (FAILED(hr) || FAILED(hr = GetLevel_Original(endpoint, &before))) {
        return hr;
    }

    float target = std::round(volume);
    int step = g_keyStep;
    while (true) {
        target = std::clamp(target + direction * step, 0.0f, 100.0f);
        hr = SetCalibratedVolume(endpoint, calibration, target, context);

        // If the level didn't change because of the device's own rounding, go
        // further.
        float after;
        if (FAILED(hr) || target <= 0 || target >= 100 ||
            FAILED(GetLevel_Original(endpoint, &after)) ||
            std::fabs(after - before) > 0.001f) {
            break;
        }
        step = 1;
    }

    Wh_Log(L"Step to %.0f", target);
    return hr;
}

HRESULT STDMETHODCALLTYPE StepUp_Hook(IAudioEndpointVolume* endpoint,
                                      LPCGUID context) {
    if (auto calibration = CalibrationFor(endpoint)) {
        return StepVolume(endpoint, *calibration, 1, context);
    }
    return StepUp_Original(endpoint, context);
}

HRESULT STDMETHODCALLTYPE StepDown_Hook(IAudioEndpointVolume* endpoint,
                                        LPCGUID context) {
    if (auto calibration = CalibrationFor(endpoint)) {
        return StepVolume(endpoint, *calibration, -1, context);
    }
    return StepDown_Original(endpoint, context);
}

// Translates the volume in change notifications.
class NotifyWrapper final : public IAudioEndpointVolumeCallback {
   public:
    NotifyWrapper(IAudioEndpointVolume* endpoint,
                  IAudioEndpointVolumeCallback* target)
        : m_endpoint(endpoint), m_target(target) {
        m_target->AddRef();
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return ++m_refCount; }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = --m_refCount;
        if (count == 0) {
            m_target->Release();
            delete this;
        }
        return count;
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** object) override {
        if (riid == __uuidof(IUnknown) ||
            riid == __uuidof(IAudioEndpointVolumeCallback)) {
            *object = static_cast<IAudioEndpointVolumeCallback*>(this);
            AddRef();
            return S_OK;
        }
        *object = nullptr;
        return E_NOINTERFACE;
    }

    HRESULT STDMETHODCALLTYPE
    OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA data) override {
        if (data) {
            if (auto calibration = CalibrationFor(m_endpoint, false)) {
                float volume;
                if (SUCCEEDED(GetCalibratedVolume(m_endpoint, *calibration,
                                                  &volume))) {
                    size_t size = sizeof(*data);
                    if (data->nChannels > 1) {
                        size += (data->nChannels - 1) * sizeof(float);
                    }
                    auto bytes = reinterpret_cast<const BYTE*>(data);
                    std::vector<BYTE> copy(bytes, bytes + size);
                    auto translated =
                        reinterpret_cast<PAUDIO_VOLUME_NOTIFICATION_DATA>(
                            copy.data());
                    translated->fMasterVolume = volume / 100;
                    return m_target->OnNotify(translated);
                }
            }
        }
        return m_target->OnNotify(data);
    }

   private:
    std::atomic<ULONG> m_refCount{1};
    IAudioEndpointVolume* m_endpoint;
    IAudioEndpointVolumeCallback* m_target;
};

// A registered wrapper. The endpoint is referenced so that the app's callback can
// safely be registered back when the mod is unloaded.
struct Registration {
    winrt::com_ptr<IAudioEndpointVolume> endpoint;
    NotifyWrapper* wrapper;
};

// Separate from g_mutex, because it's held while calling the audio API, which
// may wait for notification callbacks that use g_mutex.
std::mutex g_wrappersMutex;
// Keyed by the endpoint and the app's callback. Not destroyed at process exit,
// released by RestoreCallbacks.
[[clang::no_destroy]] std::optional<
    std::multimap<std::pair<void*, void*>, Registration>>
    g_wrappers{std::in_place};

HRESULT STDMETHODCALLTYPE
RegisterNotify_Hook(IAudioEndpointVolume* endpoint,
                    IAudioEndpointVolumeCallback* callback) {
    if (!callback || g_unloading) {
        return RegisterNotify_Original(endpoint, callback);
    }

    // Identify the device now, not later on the notification thread.
    CalibrationFor(endpoint);

    auto wrapper = new NotifyWrapper(endpoint, callback);
    HRESULT hr = RegisterNotify_Original(endpoint, wrapper);
    if (SUCCEEDED(hr)) {
        Registration registration{{}, wrapper};
        registration.endpoint.copy_from(endpoint);

        std::unique_lock lock(g_wrappersMutex);
        if (g_unloading || !g_wrappers) {
            lock.unlock();
            RegisterNotify_Original(endpoint, callback);
            UnregisterNotify_Original(endpoint, wrapper);
        } else {
            g_wrappers->emplace(std::pair<void*, void*>{endpoint, callback},
                                std::move(registration));
        }
    }
    wrapper->Release();
    return hr;
}

HRESULT STDMETHODCALLTYPE
UnregisterNotify_Hook(IAudioEndpointVolume* endpoint,
                      IAudioEndpointVolumeCallback* callback) {
    // Releases the endpoint only after the lock and the call.
    Registration registration{{}, nullptr};
    {
        // Waits if the callbacks are being restored.
        std::lock_guard lock(g_wrappersMutex);
        if (g_wrappers) {
            auto it = g_wrappers->find({endpoint, callback});
            if (it != g_wrappers->end()) {
                registration = std::move(it->second);
                g_wrappers->erase(it);
            }
        }
    }
    return UnregisterNotify_Original(
        endpoint,
        registration.wrapper
            ? static_cast<IAudioEndpointVolumeCallback*>(registration.wrapper)
            : callback);
}

// Registers the apps' own callbacks back, before the hooks are removed.
void RestoreCallbacks() {
    std::lock_guard lock(g_wrappersMutex);
    if (!g_wrappers) {
        return;
    }
    for (auto& [key, registration] : *g_wrappers) {
        auto endpoint = registration.endpoint.get();
        RegisterNotify_Original(
            endpoint,
            static_cast<IAudioEndpointVolumeCallback*>(key.second));
        UnregisterNotify_Original(endpoint, registration.wrapper);
    }
    g_wrappers.reset();
}

HRESULT STDMETHODCALLTYPE Activate_Hook(IMMDevice* device,
                                        REFIID iid,
                                        DWORD context,
                                        PROPVARIANT* params,
                                        void** object) {
    HRESULT hr = Activate_Original(device, iid, context, params, object);
    if (SUCCEEDED(hr) && object && *object &&
        (iid == __uuidof(IAudioEndpointVolume) ||
         iid == __uuidof(IAudioEndpointVolumeEx))) {
        std::wstring id = DeviceId(device);
        std::lock_guard lock(g_mutex);
        g_endpointIds[*object] = id;
        g_guessRetryTime.erase(*object);
        g_lastSet.erase(*object);
    }
    return hr;
}

template <typename T>
void HookVtableEntry(void* object, int index, T hook, T* original) {
    void** vtable = *reinterpret_cast<void***>(object);
    WindhawkUtils::SetFunctionHook(reinterpret_cast<T>(vtable[index]), hook,
                                   original);
}

DWORD WINAPI HookThread(void*) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        return 0;
    }

    // Retries while there's no output device.
    do {
        auto device = DefaultRenderDevice();
        auto volume = EndpointVolume(device.get());
        if (!volume) {
            continue;
        }

        HookVtableEntry(device.get(), 3, Activate_Hook, &Activate_Original);

        void* v = volume.get();
        GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            reinterpret_cast<LPCWSTR>((*reinterpret_cast<void***>(v))[7]),
            &g_audioModule);
        GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            reinterpret_cast<LPCWSTR>(
                (*reinterpret_cast<void***>(device.get()))[3]),
            &g_deviceModule);
        HookVtableEntry(v, 3, RegisterNotify_Hook, &RegisterNotify_Original);
        HookVtableEntry(v, 4, UnregisterNotify_Hook,
                        &UnregisterNotify_Original);
        HookVtableEntry(v, 7, SetScalar_Hook, &SetScalar_Original);
        HookVtableEntry(v, 9, GetScalar_Hook, &GetScalar_Original);
        HookVtableEntry(v, 16, GetStepInfo_Hook, &GetStepInfo_Original);
        HookVtableEntry(v, 17, StepUp_Hook, &StepUp_Original);
        HookVtableEntry(v, 18, StepDown_Hook, &StepDown_Original);

        // Not hooked, only called directly.
        void** vtable = *reinterpret_cast<void***>(v);
        SetLevel_Original = reinterpret_cast<SetLevel_t>(vtable[6]);
        GetLevel_Original = reinterpret_cast<GetLevel_t>(vtable[8]);

        Wh_ApplyHookOperations();
        g_hooksReady = true;
        Wh_Log(L"Audio hooks applied");
        break;
    } while (WaitForSingleObject(g_stopEvent, 3000) == WAIT_TIMEOUT);

    CoUninitialize();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Test sound

// Two seconds of pink noise, as an in-memory WAV file.
std::vector<BYTE> MakeTestSound() {
    constexpr DWORD kRate = 48000;
    constexpr DWORD kSamples = kRate * 2;
    constexpr DWORD kDataSize = kSamples * sizeof(int16_t);

    struct Header {
        char riff[4] = {'R', 'I', 'F', 'F'};
        DWORD size = 36 + kDataSize;
        char wave[8] = {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '};
        DWORD formatSize = 16;
        WORD format = WAVE_FORMAT_PCM;
        WORD channels = 1;
        DWORD rate = kRate;
        DWORD byteRate = kRate * sizeof(int16_t);
        WORD blockAlign = sizeof(int16_t);
        WORD bits = 16;
        char data[4] = {'d', 'a', 't', 'a'};
        DWORD dataSize = kDataSize;
    } header;
    static_assert(sizeof(Header) == 44);

    std::vector<BYTE> wav(sizeof(header) + kDataSize);
    memcpy(wav.data(), &header, sizeof(header));
    auto samples = reinterpret_cast<int16_t*>(wav.data() + sizeof(header));

    uint32_t seed = 0x12345678;
    float b0 = 0, b1 = 0, b2 = 0;
    for (DWORD i = 0; i < kSamples; i++) {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        float white = static_cast<int32_t>(seed) / 2147483648.0f;
        b0 = 0.99765f * b0 + white * 0.0990460f;
        b1 = 0.96300f * b1 + white * 0.2965164f;
        b2 = 0.57000f * b2 + white * 1.0526913f;
        float pink = (b0 + b1 + b2 + white * 0.1848f) * 0.07f;
        samples[i] =
            static_cast<int16_t>(std::clamp(pink, -1.0f, 1.0f) * 32767);
    }
    return wav;
}

////////////////////////////////////////////////////////////////////////////////
// Settings page UI

constexpr WCHAR kCardXaml[] = LR"XAML(
<Border xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
        xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
        Margin="0" Padding="16" CornerRadius="4" BorderThickness="1"
        HorizontalAlignment="Stretch"
        Background="{ThemeResource CardBackgroundFillColorDefaultBrush}"
        BorderBrush="{ThemeResource CardStrokeColorDefaultBrush}">
  <StackPanel>
    <Grid>
      <Grid.ColumnDefinitions>
        <ColumnDefinition Width="Auto"/>
        <ColumnDefinition Width="*"/>
        <ColumnDefinition Width="Auto"/>
      </Grid.ColumnDefinitions>
      <FontIcon Glyph="&#xE9E9;" FontSize="20" Margin="2,0,18,0"
                VerticalAlignment="Center"/>
      <StackPanel Grid.Column="1" VerticalAlignment="Center">
        <TextBlock Text="Perceived volume calibration" FontSize="14"
                   TextWrapping="Wrap"/>
        <TextBlock x:Name="Status" FontSize="12" TextWrapping="Wrap"
                   Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
      </StackPanel>
      <StackPanel Grid.Column="2" Orientation="Horizontal" Spacing="8"
                  Margin="12,0,0,0" VerticalAlignment="Center">
        <Button x:Name="Reset" Content="Reset" Visibility="Collapsed"/>
        <Button x:Name="Start" Content="Calibrate" IsEnabled="False"/>
      </StackPanel>
    </Grid>
    <StackPanel x:Name="Wizard" Visibility="Collapsed" Margin="40,16,0,0"
                Spacing="12">
      <TextBlock x:Name="StepTitle" FontSize="14" FontWeight="SemiBold"
                 TextWrapping="Wrap"/>
      <TextBlock x:Name="StepText" FontSize="14" TextWrapping="Wrap"/>
      <Slider x:Name="Level" StepFrequency="0.5" SmallChange="0.5"
              LargeChange="3" IsThumbToolTipEnabled="False"/>
      <TextBlock x:Name="LevelText" FontSize="12"
                 Foreground="{ThemeResource TextFillColorSecondaryBrush}"/>
      <ToggleSwitch x:Name="Sound" Header="Test sound"
                    OffContent="Off (you can play your own music instead)"
                    OnContent="Playing"/>
      <StackPanel Orientation="Horizontal" Spacing="8">
        <Button x:Name="Next" Content="Next"
                Style="{ThemeResource AccentButtonStyle}"/>
        <Button x:Name="Back" Content="Back"/>
        <Button x:Name="Cancel" Content="Cancel"/>
      </StackPanel>
    </StackPanel>
  </StackPanel>
</Border>
)XAML";

// Set as the event context of the calibration's own volume changes.
const GUID kContext = {0x7b0f3c1a,
                       0x52de,
                       0x4a8b,
                       {0x9d, 0x0e, 0x33, 0x61, 0xaf, 0x20, 0x5c, 0x94}};

constexpr float kMinGapDb = 3;

struct SettingsUi {
    wux::DispatcherTimer timer;
    wux::FrameworkElement card{nullptr};
    wuxc::TextBlock status{nullptr}, stepTitle{nullptr}, stepText{nullptr},
        levelText{nullptr};
    wuxc::Button start{nullptr}, reset{nullptr}, next{nullptr}, back{nullptr},
        cancel{nullptr};
    wuxc::StackPanel wizard{nullptr};
    wuxc::Slider level{nullptr};
    wuxc::ToggleSwitch sound{nullptr};

    wux::DispatcherTimer::Tick_revoker tickRevoker;
    wux::FrameworkElement::LayoutUpdated_revoker layoutRevoker;
    wuxc::Primitives::ButtonBase::Click_revoker startRevoker, resetRevoker,
        nextRevoker, backRevoker, cancelRevoker;
    wuxc::Primitives::RangeBase::ValueChanged_revoker levelRevoker;
    wuxc::ToggleSwitch::Toggled_revoker soundRevoker;

    // Set when the page's layout changes, so it needs to be searched again.
    bool layoutChanged = true;
    // What the card currently describes.
    std::wstring shownState;
    winrt::com_ptr<IMMDeviceEnumerator> enumerator;

    // Wizard state. step is -1 when closed.
    int step = -1;
    float values[3]{};
    float originalDb = 0;
    bool originalMute = false;
    float minDb = 0;
    float maxDb = 0;
    // The least difference between two calibration levels.
    float gap = kMinGapDb;
    bool updating = false;
    std::wstring deviceId;
    winrt::com_ptr<IAudioEndpointVolume> endpoint;
    std::vector<BYTE> wav;

    void SetDb(float db) {
        SetLevel_Original(endpoint.get(), db, &kContext);
        WCHAR text[64];
        swprintf_s(text, L"Output level: %.1f dB", db);
        levelText.Text(text);
    }

    void Refresh() {
        if (step >= 0 || !g_hooksReady) {
            return;
        }

        if (!enumerator) {
            CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                             __uuidof(IMMDeviceEnumerator),
                             enumerator.put_void());
        }
        winrt::com_ptr<IMMDevice> device;
        if (enumerator) {
            enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                device.put());
        }

        std::wstring id = device ? DeviceId(device.get()) : L"";
        bool calibrated = device && CalibrationForId(id);
        start.IsEnabled(!!device);

        // Only update the card when there's something new to show.
        std::wstring state = id + (calibrated ? L"|1" : L"|0");
        if (state == shownState) {
            return;
        }
        shownState = state;

        reset.Visibility(calibrated ? wux::Visibility::Visible
                                    : wux::Visibility::Collapsed);
        if (!device) {
            status.Text(L"No output device");
            return;
        }

        std::wstring name = L"the current device";
        winrt::com_ptr<IPropertyStore> properties;
        if (SUCCEEDED(
                device->OpenPropertyStore(STGM_READ, properties.put()))) {
            PROPVARIANT value;
            PropVariantInit(&value);
            if (SUCCEEDED(properties->GetValue(PKEY_Device_FriendlyName,
                                               &value)) &&
                value.vt == VT_LPWSTR) {
                name = value.pwszVal;
            }
            PropVariantClear(&value);
        }

        status.Text(
            calibrated
                ? L"Calibrated for " + name + L". 50 is your comfortable level"
                : L"Make 50 your comfortable level on " + name);
        start.Content(
            winrt::box_value(calibrated ? L"Recalibrate" : L"Calibrate"));
    }

    void ShowStep(int newStep) {
        static constexpr PCWSTR titles[] = {
            L"Step 1 of 3: Quietest (volume 1)",
            L"Step 2 of 3: Comfortable (volume 50)",
            L"Step 3 of 3: Loudest (volume 100)",
        };
        static constexpr PCWSTR texts[] = {
            L"Turn the sound down until you can only just hear it.",
            L"Set the level you'd normally listen at.",
            L"Raise the level to the loudest you would ever want.",
        };

        step = newStep;
        stepTitle.Text(titles[step]);
        stepText.Text(texts[step]);
        next.Content(winrt::box_value(step == 2 ? L"Save" : L"Next"));
        back.IsEnabled(step > 0);

        // Each step is limited by the previous ones.
        float lower = step == 0 ? minDb : values[step - 1] + gap;
        float upper = maxDb - gap * (2 - step);
        float value = std::clamp(values[step], lower, upper);

        updating = true;
        level.Minimum(minDb);
        level.Maximum(upper);
        level.Minimum(lower);
        level.Value(value);
        updating = false;

        values[step] = value;
        SetDb(value);
    }

    void Open() {
        if (!g_hooksReady) {
            return;
        }

        auto device = DefaultRenderDevice();
        endpoint = EndpointVolume(device.get());
        float increment, db;
        if (!endpoint ||
            FAILED(endpoint->GetVolumeRange(&minDb, &maxDb, &increment)) ||
            FAILED(GetLevel_Original(endpoint.get(), &db))) {
            return;
        }

        deviceId = DeviceId(device.get());
        originalDb = db;
        // Lower levels are inaudible and only waste slider travel.
        minDb = std::max(minDb, std::min(-72.0f, maxDb - 72.0f));
        float range = maxDb - minDb;
        if (range < 1) {
            return;
        }
        // Smaller for devices with a narrow range.
        gap = std::min(kMinGapDb, range / 4);

        if (auto c = CalibrationForId(deviceId)) {
            values[0] = c->quiet;
            values[1] = c->comfort;
            values[2] = c->loud;
        } else {
            float margin = std::min(12.0f, range / 2);
            float base = std::clamp(db, minDb + margin, maxDb - margin);
            values[0] = base - margin * 0.75f;
            values[1] = base;
            values[2] = base + margin * 0.5f;
        }

        BOOL muted = FALSE;
        originalMute = SUCCEEDED(endpoint->GetMute(&muted)) && muted;
        if (originalMute) {
            endpoint->SetMute(FALSE, &kContext);
        }

        wizard.Visibility(wux::Visibility::Visible);
        start.IsEnabled(false);
        reset.IsEnabled(false);
        ShowStep(0);
    }

    // Restores the state from before the wizard.
    void Cancel() {
        if (step >= 0 && originalMute) {
            endpoint->SetMute(TRUE, &kContext);
        }
        Close(originalDb);
    }

    void Close(float db) {
        if (step < 0) {
            return;
        }
        step = -1;
        PlaySoundW(nullptr, nullptr, 0);
        sound.IsOn(false);
        SetLevel_Original(endpoint.get(), db, &kContext);
        wizard.Visibility(wux::Visibility::Collapsed);
        reset.IsEnabled(true);
        Refresh();
    }

    void Next() {
        if (step < 2) {
            // Never jump far above the level which was just chosen.
            float limit = values[step] + (step == 0 ? 12 : 6);
            values[step + 1] = std::min(values[step + 1], limit);
            ShowStep(step + 1);
            return;
        }

        Calibration c{values[0], values[1], values[2]};
        WriteCalibration(deviceId, c);
        // Finish at volume 50. The change also refreshes the volume controls.
        SetLevel_Original(endpoint.get(), minDb, &kContext);
        Close(c.comfort);
    }

    void Reset() {
        if (!g_hooksReady) {
            return;
        }

        auto device = DefaultRenderDevice();
        if (!device) {
            return;
        }
        WriteCalibration(DeviceId(device.get()), std::nullopt);
        // Nudge the level so that the volume controls refresh.
        auto volume = EndpointVolume(device.get());
        float db;
        if (volume && SUCCEEDED(GetLevel_Original(volume.get(), &db))) {
            SetLevel_Original(volume.get(), db - 0.1f, &kContext);
            SetLevel_Original(volume.get(), db, &kContext);
        }
        Refresh();
    }

    void Create() {
        card = wux::Markup::XamlReader::Load(kCardXaml)
                   .as<wux::FrameworkElement>();
        auto find = [this](PCWSTR name) { return card.FindName(name); };
        status = find(L"Status").as<wuxc::TextBlock>();
        stepTitle = find(L"StepTitle").as<wuxc::TextBlock>();
        stepText = find(L"StepText").as<wuxc::TextBlock>();
        levelText = find(L"LevelText").as<wuxc::TextBlock>();
        start = find(L"Start").as<wuxc::Button>();
        reset = find(L"Reset").as<wuxc::Button>();
        next = find(L"Next").as<wuxc::Button>();
        back = find(L"Back").as<wuxc::Button>();
        cancel = find(L"Cancel").as<wuxc::Button>();
        wizard = find(L"Wizard").as<wuxc::StackPanel>();
        level = find(L"Level").as<wuxc::Slider>();
        sound = find(L"Sound").as<wuxc::ToggleSwitch>();
        shownState.clear();

        // Assigning a revoker also removes the previous card's handler.
        startRevoker = start.Click(winrt::auto_revoke,
                                   [this](auto&&, auto&&) { Open(); });
        resetRevoker = reset.Click(winrt::auto_revoke,
                                   [this](auto&&, auto&&) { Reset(); });
        nextRevoker = next.Click(winrt::auto_revoke,
                                 [this](auto&&, auto&&) { Next(); });
        backRevoker =
            back.Click(winrt::auto_revoke,
                       [this](auto&&, auto&&) { ShowStep(step - 1); });
        cancelRevoker = cancel.Click(winrt::auto_revoke,
                                     [this](auto&&, auto&&) { Cancel(); });
        levelRevoker = level.ValueChanged(winrt::auto_revoke, [this](auto&&,
                                                                     auto&&) {
            if (!updating && step >= 0) {
                values[step] = static_cast<float>(level.Value());
                SetDb(values[step]);
            }
        });
        soundRevoker = sound.Toggled(winrt::auto_revoke, [this](auto&&,
                                                                auto&&) {
            if (sound.IsOn()) {
                if (wav.empty()) {
                    wav = MakeTestSound();
                }
                PlaySoundW(reinterpret_cast<LPCWSTR>(wav.data()), nullptr,
                           SND_MEMORY | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
            } else {
                PlaySoundW(nullptr, nullptr, 0);
            }
        });
    }
};

wux::FrameworkElement FindByAutomationId(wux::DependencyObject const& element,
                                         std::wstring_view id) {
    int count = wux::Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = wux::Media::VisualTreeHelper::GetChild(element, i);
        if (auto fe = child.try_as<wux::FrameworkElement>()) {
            if (wux::Automation::AutomationProperties::GetAutomationId(fe) ==
                id) {
                return fe;
            }
        }
        if (auto found = FindByAutomationId(child, id)) {
            return found;
        }
    }
    return nullptr;
}

wuxc::Panel FindPanel(wux::DependencyObject const& element) {
    if (auto panel = element.try_as<wuxc::Panel>()) {
        return panel;
    }
    int count = wux::Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        if (auto found = FindPanel(
                wux::Media::VisualTreeHelper::GetChild(element, i))) {
            return found;
        }
    }
    return nullptr;
}

// Places the card right after the output volume row.
bool InsertCard(wux::FrameworkElement const& volumeRow,
                wux::FrameworkElement const& card) {
    // Preferably, a sibling in the closest ordinary vertical StackPanel.
    wux::DependencyObject child = volumeRow;
    while (auto parent = wux::Media::VisualTreeHelper::GetParent(child)) {
        if (parent.try_as<wuxc::ScrollViewer>()) {
            break;
        }
        auto stack = parent.try_as<wuxc::StackPanel>();
        if (stack && !stack.IsItemsHost() &&
            stack.Orientation() == wuxc::Orientation::Vertical) {
            uint32_t index;
            if (stack.Children().IndexOf(child.as<wux::UIElement>(), index)) {
                stack.Children().InsertAt(index + 1, card);
                return true;
            }
        }
        child = parent;
    }

    // Otherwise, inside the row itself.
    auto panel = FindPanel(volumeRow);
    if (!panel) {
        return false;
    }
    if (auto grid = panel.try_as<wuxc::Grid>()) {
        if (grid.RowDefinitions().Size() == 0) {
            wuxc::RowDefinition first;
            first.Height(wux::GridLengthHelper::Auto());
            grid.RowDefinitions().Append(first);
        }
        wuxc::RowDefinition row;
        row.Height(wux::GridLengthHelper::Auto());
        grid.RowDefinitions().Append(row);
        wuxc::Grid::SetRow(card, grid.RowDefinitions().Size() - 1);
        wuxc::Grid::SetColumnSpan(
            card, std::max(1u, grid.ColumnDefinitions().Size()));
    }
    panel.Children().Append(card);
    return true;
}

void RemoveCard(wux::FrameworkElement const& card) {
    if (auto parent = wux::Media::VisualTreeHelper::GetParent(card)) {
        if (auto panel = parent.try_as<wuxc::Panel>()) {
            uint32_t index;
            if (panel.Children().IndexOf(card, index)) {
                panel.Children().RemoveAt(index);
            }
        }
    }
}

// Only accessed on the UI thread. Never destroyed at process exit.
[[clang::no_destroy]] std::optional<SettingsUi> g_ui;
[[clang::no_destroy]] winrt::Windows::UI::Core::CoreDispatcher g_dispatcher{
    nullptr};

void OnUiTick() try {
    if (!g_ui) {
        return;
    }
    auto root = wux::Window::Current().Content();
    if (!root) {
        return;
    }

    if (g_ui->card && g_ui->card.IsLoaded()) {
        g_ui->Refresh();
        return;
    }

    // The page was left.
    if (g_ui->card) {
        g_ui->Cancel();
        RemoveCard(g_ui->card);
        g_ui->card = nullptr;
        g_ui->layoutChanged = true;
    }

    // Don't search an unchanged page again.
    if (!g_ui->layoutChanged) {
        return;
    }
    g_ui->layoutChanged = false;

    auto row = FindByAutomationId(
        root, L"SystemSettings_Audio_Output_VolumeValue_EntityItem");
    if (!row) {
        return;
    }

    g_ui->Create();
    if (InsertCard(row, g_ui->card)) {
        Wh_Log(L"Calibration card added");
        g_ui->Refresh();
    } else {
        Wh_Log(L"Failed to add the calibration card");
        g_ui->card = nullptr;
    }
} catch (winrt::hresult_error const& e) {
    Wh_Log(L"UI error %08X: %s", e.code().value, e.message().c_str());
}

// Runs a function on the UI thread and waits for it. There's no time limit: the
// mod must not be unloaded while the UI thread may still run its code.
template <typename F>
void RunOnUi(winrt::Windows::UI::Core::CoreDispatcher const& dispatcher,
             F f) try {
    dispatcher
        .RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
                  [f] {
                      try {
                          f();
                      } catch (winrt::hresult_error const& e) {
                          Wh_Log(L"UI thread error %08X", e.code().value);
                      }
                  })
        .get();  // Returns once it has run, throws if it was canceled.
} catch (winrt::hresult_error const& e) {
    Wh_Log(L"Dispatch error %08X", e.code().value);
}

// Creates the UI state, on the UI thread.
void InitUi(winrt::Windows::UI::Core::CoreDispatcher const& dispatcher) {
    auto root =
        wux::Window::Current().Content().try_as<wux::FrameworkElement>();
    if (g_dispatcher || !root) {
        return;
    }

    g_ui.emplace();
    g_ui->layoutRevoker =
        root.LayoutUpdated(winrt::auto_revoke, [](auto&&, auto&&) {
            if (g_ui) {
                g_ui->layoutChanged = true;
            }
        });
    g_ui->timer.Interval(std::chrono::milliseconds(500));
    g_ui->tickRevoker = g_ui->timer.Tick(winrt::auto_revoke,
                                         [](auto&&, auto&&) { OnUiTick(); });
    g_ui->timer.Start();
    g_dispatcher = dispatcher;
}

DWORD WINAPI UiThread(void*) {
    winrt::init_apartment();

    // Wait until the app window exists.
    while (!g_dispatcher &&
           WaitForSingleObject(g_stopEvent, 500) == WAIT_TIMEOUT) {
        try {
            for (auto const& view :
                 winrt::Windows::ApplicationModel::Core::CoreApplication::
                     Views()) {
                if (auto dispatcher = view.Dispatcher()) {
                    RunOnUi(dispatcher, [dispatcher] { InitUi(dispatcher); });
                }
            }
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"View enumeration error %08X", e.code().value);
        }
    }

    winrt::uninit_apartment();
    return 0;
}

void CleanupUi() {
    if (!g_dispatcher) {
        return;
    }

    RunOnUi(g_dispatcher, [] {
        if (!g_ui) {
            return;
        }
        g_ui->timer.Stop();
        if (g_ui->card) {
            g_ui->Cancel();
            RemoveCard(g_ui->card);
        }
        // Also removes all event handlers.
        g_ui.reset();
    });
}

////////////////////////////////////////////////////////////////////////////////
// Mod callbacks

void LoadSettings() {
    g_keyStep = std::clamp(Wh_GetIntSetting(L"keyStep"), 1, 10);
}

bool IsSettingsProcess() {
    WCHAR path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) {
        return false;
    }
    PCWSTR name = wcsrchr(path, L'\\');
    return name && _wcsicmp(name + 1, L"SystemSettings.exe") == 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Init");

    LoadSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return TRUE;
}

void Wh_ModAfterInit() {
    g_hookThread = CreateThread(nullptr, 0, HookThread, nullptr, 0, nullptr);
    if (IsSettingsProcess()) {
        g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    }
}

void Wh_ModBeforeUninit() {
    // From now on, calls and new registrations pass through unchanged.
    g_unloading = true;

    SetEvent(g_stopEvent);
    for (HANDLE* thread : {&g_hookThread, &g_uiThread}) {
        if (*thread) {
            WaitForSingleObject(*thread, INFINITE);
            CloseHandle(*thread);
            *thread = nullptr;
        }
    }
    RestoreCallbacks();
    CleanupUi();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    g_dispatcher = nullptr;
    for (HMODULE module : {g_deviceModule, g_audioModule}) {
        if (module) {
            FreeLibrary(module);
        }
    }
    CloseHandle(g_stopEvent);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
