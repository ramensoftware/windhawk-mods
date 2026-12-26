// ==WindhawkMod==
// @id              sync-audio-devices
// @name            Sync Audio Devices
// @description     Automatically sets the default communication device to match the default output device when changed
// @version         1.0.0
// @author          RandomGgames
// @github          https://github.com/RandomGgames
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Sync Audio Devices

Automatically keeps your default communication device sync with your default
output device.

Before:

![Before_Demonstration](https://i.imgur.com/RkUrfPV.gif)

After:

![After_Demonstration](https://i.imgur.com/FWek2Zi.gif)

## Problem it solves

When you switch your default audio output (e.g., from headphones to speakers),
your communication device (headphones for Discord, Teams, etc.) often
does not change, leaving your audio split between headphones and speakers.
This mod fixes that by automatically syncing them.

**Example:** You switch from headphones to speakers → your default audio output
automatically switches to speakers too, so Discord uses the same output device.

## How it works

- Listens for when you change your default output device
- Automatically sets the default communication device to match
- Runs silently in the background with no UI or configuration needed

## Behavior notes

- Only syncs **output → communication** (not the reverse) to prevent feedback
loops
- Should work with all audio devices (headphones, speakers, microphones, etc.)

## Compatibility

Confirmed working on Windows 11 26H2 build 26300.9550 with headphone switching.

Cannot confirm if it will work on other versions/OS

## Credits

This mod was created with the assistance of AI tooling during development.
*/
// ==/WindhawkModReadme==

#include <mmdeviceapi.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <atomic>
#include <string>

// ---------------------------------------------------------------------------
// Windows Audio Interface GUIDs
// ---------------------------------------------------------------------------
// These are the unique identifiers Windows uses for audio-related COM objects.
// They tell the system which audio APIs we want to use.

static const CLSID kCLSID_MMDeviceEnumerator = {
    0xbcde0395,
    0xe52f,
    0x467c,
    {0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e}};
static const IID kIID_IMMDeviceEnumerator = {
    0xa95664d2,
    0x9614,
    0x4f35,
    {0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6}};
static const IID kIID_IMMNotificationClient = {
    0x7991eec9,
    0x7e89,
    0x4d85,
    {0x83, 0x90, 0x6c, 0x70, 0x3c, 0xec, 0x60, 0xc0}};
static const CLSID kCLSID_PolicyConfigClient = {
    0x870af99c,
    0x171d,
    0x4f9e,
    {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
static const IID kIID_IPolicyConfig = {
    0xf8679f50,
    0x850a,
    0x41cf,
    {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
static const IID kIID_IPolicyConfigVista = {
    0x568b9108,
    0x44bf,
    0x40b4,
    {0x90, 0x06, 0x86, 0xaf, 0xe5, 0xb5, 0xa6, 0x20}};

// ---------------------------------------------------------------------------
// Audio Device Configuration Interfaces
// ---------------------------------------------------------------------------
// These interfaces define how to change the default audio device in Windows.
// They are undocumented but widely used by audio utilities.

struct DeviceShareModeOpaque;

// Modern interface for changing audio device settings
struct IPolicyConfig : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR,
                                                      INT,
                                                      WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR,
                                                      WAVEFORMATEX*,
                                                      WAVEFORMATEX*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR,
                                                          INT,
                                                          PINT64,
                                                          PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR,
                                                   DeviceShareModeOpaque*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR,
                                                   DeviceShareModeOpaque*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR,
                                                       const PROPERTYKEY&,
                                                       PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR,
                                                       const PROPERTYKEY&,
                                                       PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR deviceId,
                                                         ERole role) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

// Fallback interface for older Windows versions (Vista era)
struct IPolicyConfigVista : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR,
                                                      INT,
                                                      WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR,
                                                      WAVEFORMATEX*,
                                                      WAVEFORMATEX*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR,
                                                          INT,
                                                          PINT64,
                                                          PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR,
                                                   DeviceShareModeOpaque*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR,
                                                   DeviceShareModeOpaque*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR,
                                                       const PROPERTYKEY&,
                                                       PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR,
                                                       const PROPERTYKEY&,
                                                       PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR deviceId,
                                                         ERole role) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

// ---------------------------------------------------------------------------
// Global State
// ---------------------------------------------------------------------------

namespace {

IMMDeviceEnumerator* g_enumerator = nullptr;

// Static buffer to hold the last synced device ID
wchar_t g_lastSyncedDeviceIdBuffer[256] = L"";

// Flag indicating we're in the middle of syncing
std::atomic<bool> g_isSyncing(false);

// Forward declaration
void SetDefaultDevice(LPCWSTR deviceId);

// ---------------------------------------------------------------------------
// Audio Device Change Listener
// ---------------------------------------------------------------------------
// This class implements Windows' IMMNotificationClient interface.
// Windows calls our methods whenever audio device state changes.

class NotificationClient final : public IMMNotificationClient {
   public:
    virtual ~NotificationClient() = default;

    // IUnknown: Required methods for COM object lifetime management
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (IsEqualGUID(riid, IID_IUnknown) ||
            IsEqualGUID(riid, kIID_IMMNotificationClient)) {
            *ppv = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return InterlockedIncrement(&m_refCount);
    }

    ULONG STDMETHODCALLTYPE Release() override {
        LONG count = InterlockedDecrement(&m_refCount);
        if (count == 0) {
            delete this;
        }
        return count;
    }

    // IMMNotificationClient: Called when audio devices change state
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override {
        return S_OK;  // Not used in this mod
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override {
        return S_OK;  // Not used in this mod
    }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override {
        return S_OK;  // Not used in this mod
    }

    // This is the key callback: called when the default device changes
    HRESULT STDMETHODCALLTYPE
    OnDefaultDeviceChanged(EDataFlow flow,
                           ERole role,
                           LPCWSTR newDefaultId) override {
        if (flow != eRender || role != eConsole || !newDefaultId) {
            return S_OK;
        }

        if (g_isSyncing.load()) {
            Wh_Log(L"Ignoring callback during sync");
            return S_OK;
        }

        // Compare with our last synced device
        if (wcscmp(g_lastSyncedDeviceIdBuffer, newDefaultId) == 0) {
            Wh_Log(L"Ignoring our own device change");
            return S_OK;
        }

        Wh_Log(L"Output device changed, syncing communication device...");
        SetDefaultDevice(newDefaultId);
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE
    OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;  // Not used in this mod
    }

   private:
    LONG m_refCount = 1;
};

// ---------------------------------------------------------------------------
// Set Default Audio Device
// ---------------------------------------------------------------------------
// Changes the default output and communication devices to match.
// Uses Windows' undocumented audio policy interface.

void SetDefaultDevice(LPCWSTR deviceId) {
    // Mark that we're syncing
    g_isSyncing.store(true);

    // Make a copy of the device ID string
    std::wstring deviceIdCopy(deviceId ? deviceId : L"");

    // Store it in our buffer for later comparison
    wcscpy_s(g_lastSyncedDeviceIdBuffer,
             sizeof(g_lastSyncedDeviceIdBuffer) / sizeof(wchar_t),
             deviceIdCopy.c_str());

    // Small delay to ensure callbacks process
    Sleep(50);

    IPolicyConfig* config = nullptr;
    HRESULT hr =
        CoCreateInstance(kCLSID_PolicyConfigClient, nullptr, CLSCTX_ALL,
                         kIID_IPolicyConfig, reinterpret_cast<void**>(&config));

    if (SUCCEEDED(hr) && config) {
        config->SetDefaultEndpoint(deviceIdCopy.c_str(), eConsole);
        config->SetDefaultEndpoint(deviceIdCopy.c_str(), eMultimedia);
        config->SetDefaultEndpoint(deviceIdCopy.c_str(), eCommunications);
        config->Release();

        Sleep(50);  // Give Windows time to process
        Wh_Log(L"Successfully synced to new device");
        g_isSyncing.store(false);
        return;
    }

    // Fallback to Vista interface
    IPolicyConfigVista* vista = nullptr;
    hr = CoCreateInstance(kCLSID_PolicyConfigClient, nullptr, CLSCTX_ALL,
                          kIID_IPolicyConfigVista,
                          reinterpret_cast<void**>(&vista));
    if (SUCCEEDED(hr) && vista) {
        vista->SetDefaultEndpoint(deviceIdCopy.c_str(), eConsole);
        vista->SetDefaultEndpoint(deviceIdCopy.c_str(), eMultimedia);
        vista->SetDefaultEndpoint(deviceIdCopy.c_str(), eCommunications);
        vista->Release();

        Sleep(50);
        Wh_Log(L"Successfully synced to new device (Vista fallback)");
        g_isSyncing.store(false);
        return;
    }

    Wh_Log(L"Failed to sync audio devices");
    g_isSyncing.store(false);
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk Mod Lifecycle
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    // Initialize COM (Component Object Model) for audio APIs
    HRESULT comInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(comInit)) {
        Wh_Log(L"Failed to initialize COM");
        return FALSE;
    }

    // Create the audio device enumerator
    HRESULT hr = CoCreateInstance(kCLSID_MMDeviceEnumerator, nullptr,
                                  CLSCTX_ALL, kIID_IMMDeviceEnumerator,
                                  reinterpret_cast<void**>(&g_enumerator));
    if (FAILED(hr) || !g_enumerator) {
        Wh_Log(L"Failed to create audio device enumerator");
        CoUninitialize();
        return FALSE;
    }

    // Register our listener for audio device change events
    NotificationClient* client = new NotificationClient();
    hr = g_enumerator->RegisterEndpointNotificationCallback(client);
    if (FAILED(hr)) {
        Wh_Log(L"Failed to register audio device change listener");
        client->Release();
        g_enumerator->Release();
        g_enumerator = nullptr;
        CoUninitialize();
        return FALSE;
    }

    Wh_Log(L"Sync Audio Devices mod loaded successfully");
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    // This mod has no user settings
}

void WhTool_ModUninit() {
    // Clean up COM objects
    if (g_enumerator) {
        g_enumerator->Release();
        g_enumerator = nullptr;
    }
    CoUninitialize();

    Wh_Log(L"Sync Audio Devices mod unloaded");
}

// Standard Windhawk callbacks (for injected mod compatibility)
BOOL Wh_ModInit() {
    return WhTool_ModInit();
}

void Wh_ModSettingsChanged() {
    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    WhTool_ModUninit();
}