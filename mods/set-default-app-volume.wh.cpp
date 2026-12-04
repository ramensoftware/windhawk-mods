// ==WindhawkMod==
// @id              set-default-app-volume
// @name            Set Default App Volume
// @description     Sets a default volume for programs when they start playing audio, instead of 100%. Choose which programs and output devices it applies to.
// @version         1.0
// @author          chokky
// @github          https://github.com/chokkyAU
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lole32 -lshlwapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Default App Volume

Windows starts every program at 100% volume in the volume mixer until you turn
it down by hand. This mod sets a default volume for programs when they start
playing audio, so a newly installed game or app doesn't blast at full volume.

## Settings

* **Default volume**: the volume (0-100) given to a program.
* **Respect volumes you already changed**: skip a program that Windows already
  starts below 100%, which is the case once you have turned it down in the
  Windows volume mixer.
* **Apply to**: when the default volume is applied.
  * *Programs the first time they are seen*: each program gets the default
    volume once, the first time the mod notices it playing audio. After that
    the mod leaves it alone, so later changes you make in the volume mixer
    stick. Programs in the program list are never changed. "Seen" only counts
    from when the mod is installed: the mod can't know which programs you used
    before. A program that is already playing audio when the mod starts counts
    as seen, and so does a listed program. Windows keeps program volumes per
    output device, so a program is seen separately on each output device. The
    list of seen programs is kept by Windhawk and is cleared when the mod is
    removed.
  * *Every time, for every program except those listed*: the default volume
    is applied every time a program starts playing audio, except for the
    listed programs.
  * *Every time, for only the programs listed*: the default volume is applied
    every time one of the listed programs starts playing audio.
* **Program list**: executable file names, such as `spotify.exe`. Wildcards
  (`*` and `?`) are allowed, and an entry with a backslash is matched against
  the full path. Matching ignores case. List entries are read until the first
  empty one.
* **Output devices**: apply to the Windows default output device (the one
  currently in use), to all output devices, or only to the selected devices.
  Pick the devices in the list below this setting. On Windhawk versions that
  can't show the device dropdown, type a part of the device name as it appears
  in the Windows sound settings instead.

## Limitations

* **A program can be briefly loud at the very start.** Windows tells the mod
  about a new audio session only after the program has created it, so the
  volume is lowered a very short moment after the program starts. A program
  that plays loud sound right away (a game's startup sound, an autoplaying
  video) can be briefly audible at its old volume, which is 100% for a program
  you never turned down. This can't be avoided from outside the program. If it
  matters for a program, turn it down once in the Windows volume mixer: Windows
  remembers that volume, and with *Respect volumes you already changed* turned
  on the mod then leaves the program alone.
* **Windows may remember the volume the mod sets**, in the same way it
  remembers volumes you set in the volume mixer. Disabling the mod doesn't undo
  that. Change the program's volume in the mixer to undo it.
* Programs already playing audio when the mod starts, or when you change the
  settings, are not touched.
* A program you used before installing the mod looks new to it, so it gets the
  default volume once, unless it is already playing when the mod starts or it
  is in the program list. A program that you control with its own volume
  slider and leave at 100% in Windows, such as a music player, is best put in
  the program list.
* The System sounds entry is never changed.
* Programs that Windows doesn't allow the mod to identify, such as some
  protected or higher-privileged ones, are skipped.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Volume:
  - DefaultVolume: 20
    $name: Default volume (%)
    $description: >-
      The volume given to a program when it starts playing audio.
    #! $min: 0
    #! $max: 100
    #! $format: slider
  - SkipAdjusted: true
    $name: Respect volumes you already changed
    $description: >-
      Skip a program if Windows already starts it below 100%, which happens
      after you turn it down in the Windows volume mixer.
  $name: Volume
- Programs:
  - Mode: new
    $name: Apply to
    $options:
      - new: Programs the first time they are seen, except those listed
      - allExcept: Every time, for every program except those listed
      - onlyListed: Every time, for only the programs listed
  - ProgramList: [""]
    $name: Program list
    $description: >-
      Executable file names, for example spotify.exe. Wildcards are allowed.
      Programs on this list are skipped, except with "Every time, for only
      the programs listed", where they are the only ones used.
  $name: Programs
- Devices:
  - Mode: default
    $name: Apply on
    $options:
      - default: The default output device (currently in use)
      - all: All output devices
      - selected: Only the selected output devices
  - SelectedDevices: [""]
    $name: Selected output devices
    $description: >-
      Pick the devices to apply to. Without the dropdown, type a part of the
      device name.
    #! $dynamicSelect: true
    #! $showIf: {Mode: selected}
  $name: Output devices
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <mmdeviceapi.h>

#include <audioclient.h>
#include <audiopolicy.h>
#include <shlwapi.h>
#include <wrl/client.h>

#include <algorithm>
#include <set>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;

enum class ProgramMode {
    kNew,
    kAllExcept,
    kOnlyListed,
};

enum class DeviceMode {
    kDefault,
    kAll,
    kSelected,
};

struct Settings {
    int volumePercent = 20;
    bool skipAdjusted = true;
    ProgramMode programMode = ProgramMode::kNew;
    std::vector<std::wstring> programs;
    DeviceMode deviceMode = DeviceMode::kDefault;
    std::vector<std::wstring> devices;
};

constexpr PCWSTR kDeviceSettingPath = L"Devices.SelectedDevices";
constexpr PCWSTR kPublishedCountKey = L"PublishedDeviceCount";
constexpr PCWSTR kSeenPrefix = L"seen:";

// PKEY_Device_FriendlyName, defined here to avoid depending on a library.
const PROPERTYKEY kDeviceFriendlyNameKey = {
    {0xa45c254e,
     0xdf1c,
     0x4efd,
     {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
    14,
};

Settings g_settings;
SRWLOCK g_settingsLock = SRWLOCK_INIT;

// Instance identifiers of the sessions that were already handled or that
// existed when the notifications were registered.
std::set<std::wstring> g_knownSessions;
SRWLOCK g_knownSessionsLock = SRWLOCK_INIT;

HANDLE g_stopEvent;
HANDLE g_refreshEvent;
HANDLE g_workerThread;

////////////////////////////////////////////////////////////////////////////////
// Settings.

std::wstring ToLower(std::wstring text) {
    if (!text.empty()) {
        CharLowerBuffW(text.data(), (DWORD)text.size());
    }
    return text;
}

std::wstring ReadStringSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value;
    Wh_FreeStringSetting(value);
    return result;
}

std::vector<std::wstring> ReadStringListSetting(PCWSTR format) {
    std::vector<std::wstring> list;
    for (int i = 0; i < 1000; i++) {
        PCWSTR value = Wh_GetStringSetting(format, i);
        std::wstring item = value;
        Wh_FreeStringSetting(value);
        if (item.empty()) {
            break;
        }

        list.push_back(item);
    }

    return list;
}

void LoadSettings() {
    Settings settings;

    settings.volumePercent =
        std::clamp(Wh_GetIntSetting(L"Volume.DefaultVolume"), 0, 100);
    settings.skipAdjusted = Wh_GetIntSetting(L"Volume.SkipAdjusted") != 0;

    std::wstring programMode = ReadStringSetting(L"Programs.Mode");
    if (programMode == L"allExcept") {
        settings.programMode = ProgramMode::kAllExcept;
    } else if (programMode == L"onlyListed") {
        settings.programMode = ProgramMode::kOnlyListed;
    }

    for (const auto& program :
         ReadStringListSetting(L"Programs.ProgramList[%d]")) {
        settings.programs.push_back(ToLower(program));
    }

    std::wstring deviceMode = ReadStringSetting(L"Devices.Mode");
    if (deviceMode == L"all") {
        settings.deviceMode = DeviceMode::kAll;
    } else if (deviceMode == L"selected") {
        settings.deviceMode = DeviceMode::kSelected;
    }

    settings.devices =
        ReadStringListSetting(L"Devices.SelectedDevices[%d]");

    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = std::move(settings);
    ReleaseSRWLockExclusive(&g_settingsLock);
}

Settings CopySettings() {
    AcquireSRWLockShared(&g_settingsLock);
    Settings settings = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return settings;
}

////////////////////////////////////////////////////////////////////////////////
// Device list for the settings dropdown. Windhawk 2.0 shows the options in a
// dropdown. Earlier versions ignore them. These helpers work on both.

// Returns the local storage name of a `$dynamicSelect` option, allocated on the
// process heap, or `NULL` on failure.
PWSTR DynamicSelectOptionName(PCWSTR settingPath, PCWSTR value) {
    static const WCHAR prefix[] = L"::wh_select_option::";
    static const WCHAR separator[] = L"::";
    size_t len = (ARRAYSIZE(prefix) - 1) + lstrlenW(settingPath) +
                 (ARRAYSIZE(separator) - 1) + lstrlenW(value);
    PWSTR name =
        (PWSTR)HeapAlloc(GetProcessHeap(), 0, (len + 1) * sizeof(WCHAR));
    if (name) {
        lstrcpyW(name, prefix);
        lstrcatW(name, settingPath);
        lstrcatW(name, separator);
        lstrcatW(name, value);
    }
    return name;
}

BOOL SetDynamicSelectOption(PCWSTR settingPath, PCWSTR value, PCWSTR label) {
    PWSTR name = DynamicSelectOptionName(settingPath, value);
    if (!name) {
        return FALSE;
    }
    BOOL result = Wh_SetStringValue(name, label);
    HeapFree(GetProcessHeap(), 0, name);
    return result;
}

BOOL DeleteDynamicSelectOption(PCWSTR settingPath, PCWSTR value) {
    PWSTR name = DynamicSelectOptionName(settingPath, value);
    if (!name) {
        return FALSE;
    }
    BOOL result = Wh_DeleteValue(name);
    HeapFree(GetProcessHeap(), 0, name);
    return result;
}

struct DeviceInfo {
    std::wstring id;
    std::wstring name;
};

void PublishDeviceOptions(const std::vector<DeviceInfo>& devices) {
    // Local storage values can't be listed, so the published device IDs are
    // remembered, one value each, in order to remove devices that are gone.
    int oldCount = Wh_GetIntValue(kPublishedCountKey, 0);
    for (int i = 0; i < oldCount; i++) {
        WCHAR key[32];
        swprintf_s(key, L"PublishedDevice%d", i);

        WCHAR oldId[256];
        if (Wh_GetStringValue(key, oldId, ARRAYSIZE(oldId))) {
            DeleteDynamicSelectOption(kDeviceSettingPath, oldId);
        }

        Wh_DeleteValue(key);
    }

    int count = 0;
        for (const auto& device : devices) {
        // The ID is the stored value, the name is only the label.
        PCWSTR label =
            device.name.empty() ? device.id.c_str() : device.name.c_str();
        SetDynamicSelectOption(kDeviceSettingPath, device.id.c_str(), label);

        WCHAR key[32];
        swprintf_s(key, L"PublishedDevice%d", count++);
        Wh_SetStringValue(key, device.id.c_str());
    }

    Wh_SetIntValue(kPublishedCountKey, count);
}

////////////////////////////////////////////////////////////////////////////////
// Handling of new audio sessions.

bool GetProcessImagePath(DWORD processId, std::wstring* path) {
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return false;
    }

    WCHAR buffer[MAX_PATH * 2];
    DWORD size = ARRAYSIZE(buffer);
    BOOL succeeded = QueryFullProcessImageNameW(process, 0, buffer, &size);
    CloseHandle(process);
    if (!succeeded) {
        return false;
    }

    *path = buffer;
    return true;
}

bool MatchesProgramList(const std::vector<std::wstring>& list,
                        const std::wstring& fullPath,
                        const std::wstring& exeName) {
    for (const auto& entry : list) {
        bool isPath = entry.find(L'\\') != std::wstring::npos;
        PCWSTR target = isPath ? fullPath.c_str() : exeName.c_str();
        if (PathMatchSpecW(target, entry.c_str())) {
            return true;
        }
    }

    return false;
}

// Returns true if the session wasn't handled before.
bool MarkSessionKnown(PCWSTR instanceId) {
    AcquireSRWLockExclusive(&g_knownSessionsLock);
    bool inserted = g_knownSessions.insert(instanceId).second;
    ReleaseSRWLockExclusive(&g_knownSessionsLock);
    return inserted;
}

// Returns the lowercase full path and file name of the program that owns the
// session. Fails for system sounds and for programs that can't be identified.
bool GetSessionProgram(IAudioSessionControl2* control,
                       std::wstring* fullPath,
                       std::wstring* exeName) {
    if (control->IsSystemSoundsSession() == S_OK) {
        return false;
    }

    DWORD processId = 0;
    if (FAILED(control->GetProcessId(&processId)) || !processId ||
        !GetProcessImagePath(processId, fullPath)) {
        return false;
    }

    *fullPath = ToLower(*fullPath);
    *exeName = PathFindFileNameW(fullPath->c_str());
    return true;
}

// Records the program as seen. Returns true if it was seen before.
bool MarkProgramSeen(const std::wstring& deviceId,
                     const std::wstring& exeName) {
    // Windows keeps program volumes per output device, so "seen" is recorded
    // per device too. A file name can't contain ':' but can contain '=', which
    // doesn't work in a storage value name, so '=' is mapped to ':'.
    std::wstring safeExeName = exeName;
    std::replace(safeExeName.begin(), safeExeName.end(), L'=', L':');
    std::wstring key = kSeenPrefix + deviceId + L":" + safeExeName;
    if (Wh_GetIntValue(key.c_str(), 0) != 0) {
        return true;
    }

    Wh_SetIntValue(key.c_str(), 1);
    return false;
}

void HandleNewSession(IAudioSessionControl* session,
                      const std::wstring& deviceId) {
    ComPtr<IAudioSessionControl2> control2;
    if (FAILED(session->QueryInterface(IID_PPV_ARGS(&control2)))) {
        return;
    }

    // Registering for notifications can report sessions that already exist.
    LPWSTR instanceId = nullptr;
    if (SUCCEEDED(control2->GetSessionInstanceIdentifier(&instanceId)) &&
        instanceId && !MarkSessionKnown(instanceId)) {
        CoTaskMemFree(instanceId);
        return;
    }

    CoTaskMemFree(instanceId);

    std::wstring fullPath;
    std::wstring exeName;
    if (!GetSessionProgram(control2.Get(), &fullPath, &exeName)) {
        return;
    }

    Settings settings = CopySettings();

    switch (settings.programMode) {
        case ProgramMode::kNew: {
            // Excluded programs are also recorded, so that removing one from
            // the list later doesn't make it look new.
            bool seenBefore = MarkProgramSeen(deviceId, exeName);
            bool excluded =
                MatchesProgramList(settings.programs, fullPath, exeName);
            if (seenBefore || excluded) {
                return;
            }
            break;
        }

        case ProgramMode::kAllExcept:
            if (MatchesProgramList(settings.programs, fullPath, exeName)) {
                return;
            }
            break;

        case ProgramMode::kOnlyListed:
            if (!MatchesProgramList(settings.programs, fullPath, exeName)) {
                return;
            }
            break;
    }

    ComPtr<ISimpleAudioVolume> volume;
    if (FAILED(session->QueryInterface(IID_PPV_ARGS(&volume)))) {
        return;
    }

    float currentVolume = 1.0f;
    if (settings.skipAdjusted &&
        SUCCEEDED(volume->GetMasterVolume(&currentVolume)) &&
        currentVolume < 0.999f) {
        Wh_Log(L"Skipping %s, volume is already %.2f", exeName.c_str(),
               currentVolume);
        return;
    }

    float targetVolume = settings.volumePercent / 100.0f;
    if (SUCCEEDED(volume->SetMasterVolume(targetVolume, nullptr))) {
        Wh_Log(L"Set the volume of %s to %d%%", exeName.c_str(),
               settings.volumePercent);
    }
}

class SessionNotifier final : public IAudioSessionNotification {
   public:
    STDMETHODIMP QueryInterface(REFIID riid, void** object) override {
        if (IsEqualIID(riid, __uuidof(IUnknown)) ||
            IsEqualIID(riid, __uuidof(IAudioSessionNotification))) {
            *object = static_cast<IAudioSessionNotification*>(this);
            AddRef();
            return S_OK;
        }

        *object = nullptr;
        return E_NOINTERFACE;
    }

    STDMETHODIMP_(ULONG) AddRef() override {
        return InterlockedIncrement(&m_refs);
    }

    STDMETHODIMP_(ULONG) Release() override {
        ULONG refs = InterlockedDecrement(&m_refs);
        if (refs == 0) {
            delete this;
        }

        return refs;
    }

    STDMETHODIMP OnSessionCreated(IAudioSessionControl* session) override {
        HandleNewSession(session, m_deviceId);
        return S_OK;
    }

    explicit SessionNotifier(std::wstring deviceId)
        : m_deviceId(std::move(deviceId)) {}

   private:
    ~SessionNotifier() = default;

    LONG m_refs = 1;
    std::wstring m_deviceId;
};

// Signals the worker thread to rebuild the registrations. The notifications
// can arrive in bursts, so nothing else is done in the callbacks.
class DeviceNotifier final : public IMMNotificationClient {
   public:
    STDMETHODIMP QueryInterface(REFIID riid, void** object) override {
        if (IsEqualIID(riid, __uuidof(IUnknown)) ||
            IsEqualIID(riid, __uuidof(IMMNotificationClient))) {
            *object = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }

        *object = nullptr;
        return E_NOINTERFACE;
    }

    STDMETHODIMP_(ULONG) AddRef() override {
        return InterlockedIncrement(&m_refs);
    }

    STDMETHODIMP_(ULONG) Release() override {
        ULONG refs = InterlockedDecrement(&m_refs);
        if (refs == 0) {
            delete this;
        }

        return refs;
    }

    STDMETHODIMP OnDeviceStateChanged(LPCWSTR, DWORD) override {
        SetEvent(g_refreshEvent);
        return S_OK;
    }

    STDMETHODIMP OnDeviceAdded(LPCWSTR) override {
        SetEvent(g_refreshEvent);
        return S_OK;
    }

    STDMETHODIMP OnDeviceRemoved(LPCWSTR) override {
        SetEvent(g_refreshEvent);
        return S_OK;
    }

    STDMETHODIMP OnDefaultDeviceChanged(EDataFlow flow,
                                        ERole role,
                                        LPCWSTR) override {
        if (flow == eRender && role == eConsole) {
            SetEvent(g_refreshEvent);
        }

        return S_OK;
    }

    STDMETHODIMP OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;
    }

   private:
    ~DeviceNotifier() = default;

    LONG m_refs = 1;
};

////////////////////////////////////////////////////////////////////////////////
// Registering for session notifications on the chosen output devices.

struct Registration {
    ComPtr<IAudioSessionManager2> manager;
    ComPtr<SessionNotifier> notifier;
};

std::wstring GetDeviceId(IMMDevice* device) {
    LPWSTR id = nullptr;
    std::wstring result;
    if (SUCCEEDED(device->GetId(&id)) && id) {
        result = id;
    }

    CoTaskMemFree(id);
    return result;
}

std::wstring GetDeviceName(IMMDevice* device) {
    ComPtr<IPropertyStore> properties;
    if (FAILED(device->OpenPropertyStore(STGM_READ, &properties))) {
        return L"";
    }

    PROPVARIANT value;
    PropVariantInit(&value);

    std::wstring name;
    if (SUCCEEDED(properties->GetValue(kDeviceFriendlyNameKey, &value)) &&
        value.vt == VT_LPWSTR && value.pwszVal) {
        name = value.pwszVal;
    }

    PropVariantClear(&value);
    return name;
}

bool IsDeviceWanted(const Settings& settings,
                    const std::wstring& deviceId,
                    const std::wstring& deviceName,
                    const std::wstring& defaultDeviceId) {
    switch (settings.deviceMode) {
        case DeviceMode::kDefault:
            return !defaultDeviceId.empty() && deviceId == defaultDeviceId;

        case DeviceMode::kAll:
            return true;

        case DeviceMode::kSelected:
            for (const auto& entry : settings.devices) {
                if (lstrcmpiW(entry.c_str(), deviceId.c_str()) == 0 ||
                    StrStrIW(deviceName.c_str(), entry.c_str())) {
                    return true;
                }
            }
            return false;
    }

    return false;
}

void RememberExistingSessions(IAudioSessionManager2* manager,
                              const std::wstring& deviceId) {
    ComPtr<IAudioSessionEnumerator> sessions;
    int count = 0;
    if (FAILED(manager->GetSessionEnumerator(&sessions)) ||
        FAILED(sessions->GetCount(&count))) {
        return;
    }

    for (int i = 0; i < count; i++) {
        ComPtr<IAudioSessionControl> control;
        ComPtr<IAudioSessionControl2> control2;
        if (FAILED(sessions->GetSession(i, &control)) ||
            FAILED(control.As(&control2))) {
            continue;
        }

        LPWSTR instanceId = nullptr;
        if (SUCCEEDED(control2->GetSessionInstanceIdentifier(&instanceId)) &&
            instanceId) {
            MarkSessionKnown(instanceId);
        }

        CoTaskMemFree(instanceId);

        // A program that is already running counts as seen.
        std::wstring fullPath;
        std::wstring exeName;
        if (GetSessionProgram(control2.Get(), &fullPath, &exeName)) {
            MarkProgramSeen(deviceId, exeName);
        }
    }
}

void RegisterDevice(IMMDevice* device,
                    const std::wstring& deviceId,
                    std::vector<Registration>& registrations) {
    ComPtr<IAudioSessionManager2> manager;
    void** managerOut = reinterpret_cast<void**>(manager.GetAddressOf());
    if (FAILED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL,
                                nullptr, managerOut))) {
        return;
    }

    RememberExistingSessions(manager.Get(), deviceId);

    ComPtr<SessionNotifier> notifier;
    notifier.Attach(new SessionNotifier(deviceId));
    if (FAILED(manager->RegisterSessionNotification(notifier.Get()))) {
        return;
    }

    registrations.push_back({manager, notifier});
}

void ReleaseRegistrations(std::vector<Registration>& registrations) {
    for (auto& registration : registrations) {
        registration.manager->UnregisterSessionNotification(
            registration.notifier.Get());
    }

    registrations.clear();
}

void RefreshRegistrations(IMMDeviceEnumerator* enumerator,
                          std::vector<Registration>& registrations) {
    ReleaseRegistrations(registrations);

    AcquireSRWLockExclusive(&g_knownSessionsLock);
    g_knownSessions.clear();
    ReleaseSRWLockExclusive(&g_knownSessionsLock);

    Settings settings = CopySettings();

    std::wstring defaultDeviceId;
    ComPtr<IMMDevice> defaultDevice;
    if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                                      &defaultDevice))) {
        defaultDeviceId = GetDeviceId(defaultDevice.Get());
    }

    ComPtr<IMMDeviceCollection> devices;
    UINT count = 0;
    if (FAILED(enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE,
                                              &devices)) ||
        FAILED(devices->GetCount(&count))) {
        return;
    }

    std::vector<DeviceInfo> deviceInfos;
    for (UINT i = 0; i < count; i++) {
        ComPtr<IMMDevice> device;
        if (FAILED(devices->Item(i, &device))) {
            continue;
        }

        std::wstring name = GetDeviceName(device.Get());
        std::wstring id = GetDeviceId(device.Get());
        deviceInfos.push_back({id, name});

        if (IsDeviceWanted(settings, id, name, defaultDeviceId)) {
            RegisterDevice(device.Get(), id, registrations);
        }
    }

    PublishDeviceOptions(deviceInfos);
}

DWORD WINAPI WorkerThread(LPVOID) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        return 1;
    }

    {
        ComPtr<IMMDeviceEnumerator> enumerator;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                       CLSCTX_ALL,
                                       IID_PPV_ARGS(&enumerator)))) {
            ComPtr<DeviceNotifier> deviceNotifier;
            deviceNotifier.Attach(new DeviceNotifier());
            bool watching = SUCCEEDED(
                enumerator->RegisterEndpointNotificationCallback(
                    deviceNotifier.Get()));

            std::vector<Registration> registrations;
            RefreshRegistrations(enumerator.Get(), registrations);

            HANDLE events[] = {g_stopEvent, g_refreshEvent};
            while (WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE,
                                          INFINITE) == WAIT_OBJECT_0 + 1) {
                // Let bursts of notifications settle.
                if (WaitForSingleObject(g_stopEvent, 300) == WAIT_OBJECT_0) {
                    break;
                }

                RefreshRegistrations(enumerator.Get(), registrations);
            }

            ReleaseRegistrations(registrations);

            if (watching) {
                enumerator->UnregisterEndpointNotificationCallback(
                    deviceNotifier.Get());
            }
        }
    }

    CoUninitialize();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Tool mod callbacks.

BOOL WhTool_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_refreshEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_refreshEvent) {
        return FALSE;
    }

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    return g_workerThread != nullptr;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();
    SetEvent(g_refreshEvent);
}

void WhTool_ModUninit() {
    Wh_Log(L">");

    if (g_workerThread) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }

    CloseHandle(g_stopEvent);
    CloseHandle(g_refreshEvent);
}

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