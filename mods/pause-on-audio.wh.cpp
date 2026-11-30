
// ==WindhawkMod==
// @id              pause-on-audio
// @name            Pause on Audio
// @description     Automatically pauses your music player when other applications play audio.
// @version         1.0
// @author          pochtaaaa
// @include         windhawk.exe
// @compilerOptions -std=c++20 -lole32 -loleaut32 -lruntimeobject -lshell32
// @license         MIT
// @github          https://github.com/pochtaaaa
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Smart Media Pause

Automatically pauses your music player when another application
starts an audio session, then resumes playback when external audio stops.

## Features
- Configurable music players.
- Custom application exclusions.
- Multiple music player identifiers.
- Automatic pause and resume.
- Multiple audio output devices.
- Configurable detection interval and resume delay.
- Protection against self-triggering.

## Music players

The default configuration targets Spotify.

You can replace or extend the identifiers to support other
applications, such as Yandex Music or Dotify.

The player must publish a Windows media session (GSMTC).

## Application exclusions

Discord is excluded by default to prevent voice chat from
interrupting music.

You can add any other executable name to the exclusion list.

## Limitations

Detection is based on Windows Core Audio session states.
An application can have an active audio session while silent.

Only players exposing Windows media controls can be controlled.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- TargetPlayers: [spotify]
  $name: Music players
  $description: "Identifiers matching the music player's Windows media session ID. Examples: spotify, yandex, dotify."

- ExcludedApplications: [discord.exe, discordptb.exe, discordcanary.exe]
  $name: Excluded applications
  $description: "Executable names or identifiers that must never trigger a pause."

- AutoResume: true
  $name: Automatically resume music

- PollIntervalMs: 300
  $name: Detection interval
  $description: "Detection frequency in milliseconds (100-1000)."

- StopDelayMs: 1200
  $name: Resume delay
  $description: "Time without external audio before resuming (200-5000)."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <cwctype>
#include <cwchar>
#include <mutex>

namespace WMC = winrt::Windows::Media::Control;

using MediaManager =
    WMC::GlobalSystemMediaTransportControlsSessionManager;

using MediaSession =
    WMC::GlobalSystemMediaTransportControlsSession;

// ============================================================
// COM pointer
// ============================================================

template<typename T>
class ComPtr {
    T* ptr = nullptr;

public:
    ComPtr() = default;

    ~ComPtr() {
        Reset();
    }

    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;

    T* Get() const {
        return ptr;
    }

    T** Put() {
        Reset();
        return &ptr;
    }

    void Reset() {
        if (ptr) {
            ptr->Release();
            ptr = nullptr;
        }
    }

    explicit operator bool() const {
        return ptr != nullptr;
    }

    T* operator->() const {
        return ptr;
    }
};

// ============================================================
// Configuration
// ============================================================

struct ModSettings {
    bool autoResume = true;
    int pollIntervalMs = 300;
    int stopDelayMs = 1200;

    std::vector<std::wstring> targetPlayers;
    std::vector<std::wstring> excludedApplications;
};

static ModSettings g_settings;

static std::mutex g_settingsMutex;

static HANDLE g_thread = nullptr;
static HANDLE g_stopEvent = nullptr;

// ============================================================
// String helpers
// ============================================================

std::wstring Lower(std::wstring value) {
    for (auto& ch : value) {
        ch = static_cast<wchar_t>(towlower(ch));
    }

    return value;
}

std::wstring Trim(std::wstring value) {
    const size_t first =
        value.find_first_not_of(L" \t\r\n");

    if (first == std::wstring::npos) {
        return L"";
    }

    const size_t last =
        value.find_last_not_of(L" \t\r\n");

    return value.substr(first, last - first + 1);
}

std::wstring NormalizeToken(std::wstring value) {
    value = Lower(Trim(value));

    if (
        value.size() >= 4 &&
        value.substr(value.size() - 4) == L".exe"
    ) {
        value.resize(value.size() - 4);
    }

    return value;
}

bool MatchesAny(
    const std::wstring& text,
    const std::vector<std::wstring>& identifiers
) {
    const std::wstring lowered = Lower(text);

    for (const auto& identifier : identifiers) {
        if (
            !identifier.empty() &&
            lowered.find(identifier) != std::wstring::npos
        ) {
            return true;
        }
    }

    return false;
}

// ============================================================
// Settings loading
// ============================================================

std::vector<std::wstring> ReadStringArray(
    const wchar_t* settingName
) {
    std::vector<std::wstring> result;

    std::wstring format =
        std::wstring(settingName) + L"[%d]";

    for (int i = 0; i < 32; ++i) {
        PCWSTR raw = Wh_GetStringSetting(
            format.c_str(),
            i
        );

        if (!raw) {
            break;
        }

        std::wstring value = NormalizeToken(raw);

        Wh_FreeStringSetting(raw);

        if (value.empty()) {
            break;
        }

        result.push_back(value);
    }

    return result;
}

void LoadSettings() {
    ModSettings fresh;

    fresh.autoResume =
        Wh_GetIntSetting(L"AutoResume") != 0;

    int poll =
        Wh_GetIntSetting(L"PollIntervalMs");

    if (poll < 100 || poll > 1000) {
        poll = 300;
    }

    int delay =
        Wh_GetIntSetting(L"StopDelayMs");

    if (delay < 200 || delay > 5000) {
        delay = 1200;
    }

    fresh.pollIntervalMs = poll;
    fresh.stopDelayMs = delay;

    fresh.targetPlayers =
        ReadStringArray(L"TargetPlayers");

    fresh.excludedApplications =
        ReadStringArray(L"ExcludedApplications");

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(fresh);
    }

    Wh_Log(L"Settings loaded");
    Wh_Log(
        L"Music player identifiers: %d",
        static_cast<int>(g_settings.targetPlayers.size())
    );
    Wh_Log(
        L"Excluded applications: %d",
        static_cast<int>(g_settings.excludedApplications.size())
    );
}

ModSettings GetSettingsCopy() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ============================================================
// Process enumeration
// ============================================================

bool BuildProcessMap(
    std::unordered_map<DWORD, std::wstring>& processes
) {
    processes.clear();

    HANDLE snapshot = CreateToolhelp32Snapshot(
        TH32CS_SNAPPROCESS,
        0
    );

    if (snapshot == INVALID_HANDLE_VALUE) {
        return false;
    }

    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);

    if (!Process32FirstW(snapshot, &entry)) {
        CloseHandle(snapshot);
        return false;
    }

    do {
        processes[entry.th32ProcessID] =
            entry.szExeFile;

    } while (Process32NextW(snapshot, &entry));

    CloseHandle(snapshot);

    return true;
}

// ============================================================
// Session metadata
// ============================================================

std::wstring GetSessionMetadata(
    IAudioSessionControl* control,
    IAudioSessionControl2* control2
) {
    std::wstring result;

    auto append = [&](LPWSTR text) {
        if (text) {
            result += L" ";
            result += text;
            CoTaskMemFree(text);
        }
    };

    LPWSTR text = nullptr;

    if (SUCCEEDED(control->GetDisplayName(&text))) {
        append(text);
    }

    text = nullptr;

    if (SUCCEEDED(control2->GetSessionIdentifier(&text))) {
        append(text);
    }

    text = nullptr;

    if (SUCCEEDED(
        control2->GetSessionInstanceIdentifier(&text)
    )) {
        append(text);
    }

    return result;
}

bool IsSystemSounds(IAudioSessionControl2* control) {
    // S_OK means it is a system sounds session.
    return control->IsSystemSoundsSession() == S_OK;
}

// ============================================================
// Application filtering
// ============================================================

bool IsExcludedApplication(
    const std::wstring& processName,
    const std::wstring& metadata,
    const ModSettings& settings
) {
    // Never monitor the tool itself.
    if (_wcsicmp(processName.c_str(), L"windhawk.exe") == 0) {
        return true;
        }
    

    if (
        MatchesAny(
            processName,
            settings.excludedApplications
        ) ||
        MatchesAny(
            metadata,
            settings.excludedApplications
        )
    ) {
        return true;
    }

    return false;
}

bool IsTargetPlayer(
    const std::wstring& processName,
    const std::wstring& metadata,
    const ModSettings& settings
) {
    return
        MatchesAny(processName, settings.targetPlayers) ||
        MatchesAny(metadata, settings.targetPlayers);
}

// ============================================================
// Core Audio initialization
// ============================================================

bool CreateDeviceEnumerator(
    ComPtr<IMMDeviceEnumerator>& enumerator
) {
    HRESULT hr = CoCreateInstance(
        __uuidof(MMDeviceEnumerator),
        nullptr,
        CLSCTX_ALL,
        __uuidof(IMMDeviceEnumerator),
        reinterpret_cast<void**>(enumerator.Put())
    );

    if (FAILED(hr)) {
        Wh_Log(
            L"Core Audio initialization failed: 0x%08X",
            hr
        );

        return false;
    }

    Wh_Log(L"Core Audio initialized");

    return true;
}

// ============================================================
// External audio detection
// ============================================================

bool ScanExternalAudio(
    IMMDeviceEnumerator* deviceEnumerator,
    const ModSettings& settings,
    bool& externalAudio,
    std::unordered_set<DWORD>& loggedPids
) {
    externalAudio = false;

    std::unordered_map<DWORD, std::wstring> processes;

    if (!BuildProcessMap(processes)) {
        Wh_Log(L"Process enumeration failed");
        return false;
    }

    ComPtr<IMMDeviceCollection> devices;

    HRESULT hr = deviceEnumerator->EnumAudioEndpoints(
        eRender,
        DEVICE_STATE_ACTIVE,
        devices.Put()
    );

    if (FAILED(hr)) {
        Wh_Log(L"EnumAudioEndpoints failed");
        return false;
    }

    UINT deviceCount = 0;

    if (FAILED(devices->GetCount(&deviceCount))) {
        return false;
    }

    bool scannedAtLeastOneDevice = (deviceCount == 0);

    for (UINT deviceIndex = 0;
         deviceIndex < deviceCount;
         ++deviceIndex) {

        ComPtr<IMMDevice> device;

        if (FAILED(
            devices->Item(deviceIndex, device.Put())
        )) {
            continue;
        }

        ComPtr<IAudioSessionManager2> manager;

        hr = device->Activate(
            __uuidof(IAudioSessionManager2),
            CLSCTX_ALL,
            nullptr,
            reinterpret_cast<void**>(manager.Put())
        );

        if (FAILED(hr)) {
            continue;
        }

        ComPtr<IAudioSessionEnumerator> sessions;

        hr = manager->GetSessionEnumerator(
            sessions.Put()
        );

        if (FAILED(hr)) {
            continue;
        }

        scannedAtLeastOneDevice = true;

        int sessionCount = 0;

        if (FAILED(sessions->GetCount(&sessionCount))) {
            continue;
        }

        for (int i = 0; i < sessionCount; ++i) {
            ComPtr<IAudioSessionControl> control;

            if (FAILED(
                sessions->GetSession(i, control.Put())
            )) {
                continue;
            }

            AudioSessionState state =
                AudioSessionStateInactive;

            if (FAILED(control->GetState(&state))) {
                continue;
            }

            if (state != AudioSessionStateActive) {
                continue;
            }

            ComPtr<IAudioSessionControl2> control2;

            if (FAILED(
                control->QueryInterface(
                    __uuidof(IAudioSessionControl2),
                    reinterpret_cast<void**>(control2.Put())
                )
            )) {
                continue;
            }

            if (IsSystemSounds(control2.Get())) {
                continue;
            }

            DWORD pid = 0;

            if (FAILED(control2->GetProcessId(&pid))) {
                continue;
            }

            if (pid == 0 || pid == GetCurrentProcessId()) {
                continue;
            }

            auto processIt = processes.find(pid);

            if (processIt == processes.end()) {
                continue;
            }

            const std::wstring& processName =
                processIt->second;

            const std::wstring metadata =
                GetSessionMetadata(
                    control.Get(),
                    control2.Get()
                );

            // Exclude the selected music players themselves.
            if (IsTargetPlayer(
                processName,
                metadata,
                settings
            )) {
                continue;
            }

            // Apply user's exclusions.
            if (IsExcludedApplication(
                processName,
                metadata,
                settings
            )) {
                continue;
            }

            externalAudio = true;

            if (loggedPids.insert(pid).second) {
                Wh_Log(
                    L"External application detected: %s (PID %lu)",
                    processName.c_str(),
                    pid
                );
            }
        }
    }

    return scannedAtLeastOneDevice;
}

// ============================================================
// Find configured music player
// ============================================================

bool FindMusicPlayer(
    const MediaManager& manager,
    const ModSettings& settings,
    MediaSession& result,
    bool& playing,
    std::unordered_set<std::wstring>& loggedIds
) {
    result = nullptr;
    playing = false;

    if (!manager || settings.targetPlayers.empty()) {
        return false;
    }

    try {
        auto sessions = manager.GetSessions();

        for (UINT32 i = 0; i < sessions.Size(); ++i) {
            try {
                auto session = sessions.GetAt(i);

                const std::wstring appId =
                    session.SourceAppUserModelId().c_str();

                // Log every media session once to help identify
                // applications whose identifiers are unknown.
                if (loggedIds.insert(appId).second) {
                    Wh_Log(
                        L"Media session available: %s",
                        appId.c_str()
                    );
                }

                if (!MatchesAny(
                    appId,
                    settings.targetPlayers
                )) {
                    continue;
                }

                const auto info =
                    session.GetPlaybackInfo();

                const bool isPlaying =
                    info.PlaybackStatus() ==
                    WMC::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                        Playing;

                if (!result || isPlaying) {
                    result = session;
                    playing = isPlaying;
                }

                if (isPlaying) {
                    return true;
                }
            }
            catch (...) {
                // Ignore unavailable media sessions.
            }
        }
    }
    catch (...) {
        Wh_Log(L"Media session enumeration failed");
    }

    return result ? true : false;
}

// ============================================================
// Monitor thread
// ============================================================

DWORD WINAPI MonitorThread(LPVOID) {
    bool apartmentReady = false;

    try {
        winrt::init_apartment(
            winrt::apartment_type::multi_threaded
        );

        apartmentReady = true;
    }
    catch (...) {
        Wh_Log(L"WinRT initialization failed");
        return 0;
    }

    {
        Wh_Log(L"Smart Media Pause monitor started");

        ComPtr<IMMDeviceEnumerator> deviceEnumerator;

        MediaManager mediaManager{nullptr};

        MediaSession pausedPlayer{nullptr};

        ULONGLONG audioRetry = 0;
        ULONGLONG mediaRetry = 0;

        ULONGLONG lastExternalTime = 0;
        ULONGLONG pauseTime = 0;
        ULONGLONG lastPauseAttempt = 0;

        bool externalWasActive = false;
        bool pausedByMod = false;
        bool manualOverride = false;

        std::unordered_set<DWORD> loggedPids;
        std::unordered_set<std::wstring> loggedMediaIds;

        while (
            WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0
        ) {
            const ULONGLONG now = GetTickCount64();

            const ModSettings settings =
                GetSettingsCopy();

            // -----------------------------------------------
            // Core Audio reconnection
            // -----------------------------------------------

            if (!deviceEnumerator && now >= audioRetry) {
                if (!CreateDeviceEnumerator(deviceEnumerator)) {
                    audioRetry = now + 3000;
                }
            }

            // -----------------------------------------------
            // GSMTC reconnection
            // -----------------------------------------------

            if (!mediaManager && now >= mediaRetry) {
                try {
                    Wh_Log(L"Connecting to Windows Media Controls");

                    mediaManager =
                        MediaManager::RequestAsync().get();

                    Wh_Log(L"Media Controls connected");
                }
                catch (...) {
                    Wh_Log(L"Media Controls connection failed");
                    mediaRetry = now + 3000;
                }
            }

            // -----------------------------------------------
            // Scan audio sessions
            // -----------------------------------------------

            bool scanOk = false;
            bool rawExternalAudio = false;

            if (deviceEnumerator) {
                scanOk = ScanExternalAudio(
                    deviceEnumerator.Get(),
                    settings,
                    rawExternalAudio,
                    loggedPids
                );
            }

            if (!scanOk) {
                deviceEnumerator.Reset();
                audioRetry = now + 2000;
            }
            else {
                if (rawExternalAudio) {
                    lastExternalTime = now;
                }

                const bool externalActive =
                    rawExternalAudio ||
                    (
                        externalWasActive &&
                        now - lastExternalTime <
                            static_cast<ULONGLONG>(
                                settings.stopDelayMs
                            )
                    );

                // -------------------------------------------
                // Find configured music player
                // -------------------------------------------

                MediaSession playerSession{nullptr};
                bool playerPlaying = false;

                if (mediaManager) {
                    FindMusicPlayer(
                        mediaManager,
                        settings,
                        playerSession,
                        playerPlaying,
                        loggedMediaIds
                    );
                }

                // -------------------------------------------
                // External audio started
                // -------------------------------------------

                if (externalActive) {
                    if (!externalWasActive) {
                        Wh_Log(L"External audio started");
                    }

                    // Detect manual resume by the user.
                    if (
                        pausedByMod &&
                        playerPlaying &&
                        now - pauseTime > 3000
                    ) {
                        Wh_Log(L"Manual music resume detected");

                        pausedByMod = false;
                        manualOverride = true;
                        pausedPlayer = nullptr;
                    }

                    // Pause selected music player.
                    if (
                        !pausedByMod &&
                        !manualOverride &&
                        playerSession &&
                        playerPlaying &&
                        now - lastPauseAttempt > 1000
                    ) {
                        lastPauseAttempt = now;

                        try {
                            Wh_Log(L"Sending PAUSE to music player");

                            const bool success =
                                playerSession.TryPauseAsync().get();

                            if (success) {
                                pausedByMod = true;
                                pausedPlayer = playerSession;
                                pauseTime = GetTickCount64();

                                Wh_Log(L"Music player paused");
                            }
                            else {
                                Wh_Log(L"Music player rejected PAUSE");
                            }
                        }
                        catch (...) {
                            Wh_Log(L"Music player PAUSE failed");
                        }
                    }
                }

                // -------------------------------------------
                // All monitored external sessions stopped
                // -------------------------------------------

                else if (externalWasActive) {
                    Wh_Log(L"External audio stopped");

                    if (
                        pausedByMod &&
                        settings.autoResume
                    ) {
                        try {
                            MediaSession target =
                                pausedPlayer
                                    ? pausedPlayer
                                    : playerSession;

                            if (target) {
                                const auto info =
                                    target.GetPlaybackInfo();

                                if (
                                    info.PlaybackStatus() ==
                                    WMC::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                                        Paused
                                ) {
                                    Wh_Log(L"Sending PLAY to music player");

                                    const bool success =
                                        target.TryPlayAsync().get();

                                    if (success) {
                                        Wh_Log(L"Music player resumed");
                                    }
                                    else {
                                        Wh_Log(L"Music player rejected PLAY");
                                    }
                                }
                            }
                        }
                        catch (...) {
                            Wh_Log(L"Music player resume failed");
                        }
                    }

                    pausedByMod = false;
                    manualOverride = false;

                    pausedPlayer = nullptr;
                    lastPauseAttempt = 0;

                    Wh_Log(L"Playback state reset");
                }

                externalWasActive = externalActive;
            }

            if (
                WaitForSingleObject(
                    g_stopEvent,
                    static_cast<DWORD>(
                        settings.pollIntervalMs
                    )
                ) == WAIT_OBJECT_0
            ) {
                break;
            }
        }

        pausedPlayer = nullptr;
        mediaManager = nullptr;
        deviceEnumerator.Reset();

        Wh_Log(L"Smart Media Pause monitor stopped");
    }

    if (apartmentReady) {
        winrt::uninit_apartment();
    }

    return 0;
}

// ============================================================
// Tool mod callbacks
// ============================================================

BOOL WhTool_ModInit() {
    Wh_Log(L"WhTool_ModInit entered");

    LoadSettings();

    g_stopEvent = CreateEventW(
        nullptr,
        TRUE,
        FALSE,
        nullptr
    );

    if (!g_stopEvent) {
        Wh_Log(L"CreateEvent failed");
        return FALSE;
    }

    g_thread = CreateThread(
        nullptr,
        0,
        MonitorThread,
        nullptr,
        0,
        nullptr
    );

    if (!g_thread) {
        Wh_Log(L"CreateThread failed");

        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;

        return FALSE;
    }

    Wh_Log(L"Worker thread created");

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();

    Wh_Log(L"Settings updated");
}

void WhTool_ModUninit() {
    Wh_Log(L"Stopping worker");

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);

        CloseHandle(g_thread);
        g_thread = nullptr;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    Wh_Log(L"Worker stopped");
}

// ============================================================
// Windhawk 1.7.3 Tool Mod launcher
// ============================================================

bool g_isToolModProcessLauncher = false;
HANDLE g_toolModProcessMutex = nullptr;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L"Tool mod entry point");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;

    if (
        ProcessIdToSessionId(
            GetCurrentProcessId(),
            &sessionId
        ) &&
        sessionId == 0
    ) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;

    int argc = 0;

    LPWSTR* argv = CommandLineToArgvW(
        GetCommandLine(),
        &argc
    );

    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; ++i) {
        if (
            wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0
        ) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; ++i) {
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
        g_toolModProcessMutex = CreateMutexW(
            nullptr,
            TRUE,
            L"windhawk-tool-mod_" WH_MOD_ID
        );

        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            reinterpret_cast<IMAGE_DOS_HEADER*>(
                GetModuleHandleW(nullptr)
            );

        IMAGE_NT_HEADERS* ntHeaders =
            reinterpret_cast<IMAGE_NT_HEADERS*>(
                reinterpret_cast<BYTE*>(dosHeader) +
                dosHeader->e_lfanew
            );

        DWORD entryPointRVA =
            ntHeaders->OptionalHeader.AddressOfEntryPoint;

        void* entryPoint =
            reinterpret_cast<BYTE*>(dosHeader) +
            entryPointRVA;

        Wh_SetFunctionHook(
            entryPoint,
            reinterpret_cast<void*>(EntryPoint_Hook),
            nullptr
        );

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

    DWORD length = GetModuleFileNameW(
        nullptr,
        currentProcessPath,
        ARRAYSIZE(currentProcessPath)
    );

    if (
        length == 0 ||
        length >= ARRAYSIZE(currentProcessPath)
    ) {
        Wh_Log(L"GetModuleFileName failed");
        return;
    }

    WCHAR commandLine[MAX_PATH + 128];

    swprintf_s(
        commandLine,
        ARRAYSIZE(commandLine),
        L"\"%s\" -tool-mod \"%s\"",
        currentProcessPath,
        WH_MOD_ID
    );

    HMODULE kernelModule =
        GetModuleHandleW(L"kernelbase.dll");

    if (!kernelModule) {
        kernelModule = GetModuleHandleW(L"kernel32.dll");
    }

    if (!kernelModule) {
        Wh_Log(L"Kernel module not found");
        return;
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE,
        LPCWSTR,
        LPWSTR,
        LPSECURITY_ATTRIBUTES,
        LPSECURITY_ATTRIBUTES,
        WINBOOL,
        DWORD,
        LPVOID,
        LPCWSTR,
        LPSTARTUPINFOW,
        LPPROCESS_INFORMATION,
        PHANDLE
    );

    auto createProcess =
        reinterpret_cast<CreateProcessInternalW_t>(
            GetProcAddress(
                kernelModule,
                "CreateProcessInternalW"
            )
        );

    if (!createProcess) {
        Wh_Log(L"CreateProcessInternalW not found");
        return;
    }

    STARTUPINFO si{};
    si.cb = sizeof(STARTUPINFO);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;

    PROCESS_INFORMATION pi{};

    if (!createProcess(
        nullptr,
        currentProcessPath,
        commandLine,
        nullptr,
        nullptr,
        FALSE,
        NORMAL_PRIORITY_CLASS,
        nullptr,
        nullptr,
        &si,
        &pi,
        nullptr
    )) {
        Wh_Log(L"Tool process launch failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    Wh_Log(L"Tool process launched");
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
