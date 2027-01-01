// ==WindhawkMod==
// @id              volume-limit
// @name            Volume Limit
// @description     Sets a maximum Windows volume for speakers and headphones
// @version         1.0
// @author          Baxfanbexi
// @github          https://github.com/Baxfanbexi
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @include         SndVol.exe
// @include         SystemSettings.exe
// @compilerOptions -lole32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Volume Limit

Sets a maximum Windows volume. The volume stops at the limit and never goes
above it.

Works for all outputs (speakers, headphones, Bluetooth) with the volume keys,
the taskbar, the volume mixer and Windows Settings. Microphones are not limited.

Change the limit in the **Settings** tab. The default is 60.

Other programs that change the Windows volume themselves are not limited.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- maxVolume: 60
  $name: Maximum volume
  $description: Highest volume, from 0 to 100
*/
// ==/WindhawkModSettings==

#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <mutex>
#include <unordered_set>

using Activate_t = HRESULT(STDMETHODCALLTYPE*)(IMMDevice*, REFIID, DWORD, PROPVARIANT*, void**);
using SetScalar_t = HRESULT(STDMETHODCALLTYPE*)(IAudioEndpointVolume*, float, LPCGUID);
using SetChannel_t = HRESULT(STDMETHODCALLTYPE*)(IAudioEndpointVolume*, UINT, float, LPCGUID);
using StepUp_t = HRESULT(STDMETHODCALLTYPE*)(IAudioEndpointVolume*, LPCGUID);
Activate_t Activate_Original;
SetScalar_t SetScalar_Original;
SetChannel_t SetChannel_Original;
StepUp_t StepUp_Original;

float g_max;
HANDLE g_thread, g_stop;
std::mutex g_lock;
std::unordered_set<void*> g_microphones;

// A volume object does not say whether it is a microphone, so remember that when it is created.
HRESULT STDMETHODCALLTYPE Activate_Hook(IMMDevice* self, REFIID iid, DWORD context, PROPVARIANT* params, void** result) {
    HRESULT hr = Activate_Original(self, iid, context, params, result);
    if (SUCCEEDED(hr) && (iid == __uuidof(IAudioEndpointVolume) || iid == __uuidof(IAudioEndpointVolumeEx))) {
        IMMEndpoint* endpoint = nullptr;
        EDataFlow flow = eRender;
        if (SUCCEEDED(self->QueryInterface(IID_PPV_ARGS(&endpoint)))) {
            endpoint->GetDataFlow(&flow);
            endpoint->Release();
        }
        std::lock_guard lock(g_lock);
        if (flow == eCapture) g_microphones.insert(*result);
        else g_microphones.erase(*result);
    }
    return hr;
}

bool IsOutput(IAudioEndpointVolume* self) {
    std::lock_guard lock(g_lock);
    return !g_microphones.contains(self);
}

HRESULT STDMETHODCALLTYPE SetScalar_Hook(IAudioEndpointVolume* self, float value, LPCGUID context) {
    if (value > g_max && IsOutput(self)) value = g_max;
    return SetScalar_Original(self, value, context);
}

HRESULT STDMETHODCALLTYPE SetChannel_Hook(IAudioEndpointVolume* self, UINT channel, float value, LPCGUID context) {
    if (value > g_max && IsOutput(self)) value = g_max;
    return SetChannel_Original(self, channel, value, context);
}

HRESULT STDMETHODCALLTYPE StepUp_Hook(IAudioEndpointVolume* self, LPCGUID context) {
    float value;
    UINT step, count;
    if (IsOutput(self) && SUCCEEDED(self->GetMasterVolumeLevelScalar(&value)) &&
        SUCCEEDED(self->GetVolumeStepInfo(&step, &count)) && count > 1 && value + 1.0f / (count - 1) > g_max)
        return SetScalar_Original(self, g_max, context);
    return StepUp_Original(self, context);
}

bool TryInstallHooks() {
    IMMDeviceEnumerator* devices = nullptr;
    IMMDevice* device = nullptr;
    IAudioEndpointVolume* volume = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&devices)))) {
        if (SUCCEEDED(devices->GetDefaultAudioEndpoint(eRender, eConsole, &device))) {
            if (SUCCEEDED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, (void**)&volume))) {
                // Method order from mmdeviceapi.h and endpointvolume.h
                void** deviceMethods = *(void***)device;
                void** volumeMethods = *(void***)volume;
                Wh_SetFunctionHook(deviceMethods[3], (void*)Activate_Hook, (void**)&Activate_Original);
                Wh_SetFunctionHook(volumeMethods[7], (void*)SetScalar_Hook, (void**)&SetScalar_Original);
                Wh_SetFunctionHook(volumeMethods[11], (void*)SetChannel_Hook, (void**)&SetChannel_Original);
                Wh_SetFunctionHook(volumeMethods[17], (void*)StepUp_Hook, (void**)&StepUp_Original);
                Wh_ApplyHookOperations();
                volume->Release();
            }
            device->Release();
        }
        devices->Release();
    }
    return volume != nullptr;
}

DWORD WINAPI InstallHooks(void*) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return 0;
    // Audio may not be ready yet right after sign-in.
    for (int i = 0; i < 60 && !TryInstallHooks(); i++)
        if (WaitForSingleObject(g_stop, 1000) == WAIT_OBJECT_0) break;
    CoUninitialize();
    return 0;
}

void Wh_ModSettingsChanged() {
    int percent = Wh_GetIntSetting(L"maxVolume");
    g_max = (percent < 0 ? 0 : percent > 100 ? 100 : percent) / 100.0f;
}

BOOL Wh_ModInit() {
    Wh_ModSettingsChanged();
    g_stop = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    return g_stop != nullptr;
}

// COM is not usable yet while the process is still starting, so hook from a thread.
void Wh_ModAfterInit() { g_thread = CreateThread(nullptr, 0, InstallHooks, nullptr, 0, nullptr); }

void Wh_ModBeforeUninit() {
    SetEvent(g_stop);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
    }
    CloseHandle(g_stop);
}