// ==WindhawkMod==
// @id              pause-on-audio
// @name            Pause on Audio
// @description     Automatically pauses your music player when other applications play audio.
// @version         1.0.2
// @author          pochtaaaa
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32
// @license         MIT
// @github          https://github.com/pochtaaaa
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Pause on Audio

Automatically pauses your selected music player when another application produces audible sound, then resumes playback when that sound stops.

The mod waits for external audio to remain audible for about 500 ms before pausing, helping filter out short notification sounds. The default resume delay is 3 seconds.

## Features
- Configurable music players.
- Custom application exclusions.
- Multiple music player identifiers.
- Automatic pause and resume.
- Multiple audio output devices.
- Configurable detection interval and resume delay.
- Protection against self-triggering.
- Peak-level detection to ignore silent active sessions.
- Brief-audio filtering to avoid reacting to short notification sounds.

## Music players

The default configuration targets Spotify (media session ID and Spotify.exe process).

You can replace or extend the identifiers to support other
applications, such as Yandex Music or Dotify.

The player must publish a Windows media session (GSMTC). For each custom
player, add its executable name to `TargetPlayerProcesses` as well as its
media-session identifier to `TargetPlayers`.

## Application exclusions

Discord is excluded by default to prevent voice chat from
interrupting music.

You can add exact executable names to the exclusion list. Process names are matched exactly, not by partial path or substring.

## Difference from audio ducking mods

This mod pauses and resumes a selected media player through Windows media
controls. It does not lower per-application volume. For example, this is a
different behavior from
[Automatic WhatsApp Audio Ducking](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/automatic-whatsapp-audio-ducking.wh.cpp),
which lowers and restores the volume of selected apps for configured trigger
applications. Pause on Audio is intended for users who want playback to stop
completely whenever any non-excluded application produces audible sound.

## Detection

The mod checks Core Audio peak levels, so active but silent sessions are normally ignored. External audio must remain audible for about 500 ms before it triggers a pause. Audio session managers are retained between scans and refreshed periodically rather than recreated on every poll.

## Limitations

Some audio drivers do not expose peak-meter data; in that case, session-state detection is used as a fallback. The confirmation period helps filter brief sounds, but the fallback may be less precise than peak-level detection.

Only players exposing Windows media controls can be controlled.

Auto-resume is based on the selected player still being paused when external
audio ends. GSMTC does not identify who initiated a pause, so a manual pause
while the player is already paused by this mod cannot be distinguished.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- TargetPlayers: [spotify]
  $name: Music players
  $description: "Text matched against the Windows media session app ID. Examples: spotify, yandex, dotify."

- TargetPlayerProcesses: [spotify.exe]
  $name: Music player process names
  $description: "Exact executable names. Add each custom player here so its own audio does not trigger a pause."

- ExcludedApplications: [discord.exe, discordptb.exe, discordcanary.exe]
  $name: Excluded applications
  $description: "Exact executable names that must never trigger a pause."

- AutoResume: true
  $name: Automatically resume music

- PollIntervalMs: 300
  $name: Detection interval
  $description: "Detection frequency in milliseconds (100-1000)."

- StopDelayMs: 3000
  $name: Resume delay
  $description: "Time without external audio before resuming (200-5000)."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <endpointvolume.h>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>

#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cwctype>
#include <cwchar>
#include <mutex>
#include <utility>

namespace WMC = winrt::Windows::Media::Control;

using MediaManager =
    WMC::GlobalSystemMediaTransportControlsSessionManager;

using MediaSession =
    WMC::GlobalSystemMediaTransportControlsSession;

// Peak meter interface (some bundled MinGW headers only forward-declare it).
struct IAudioMeterInformation : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 count, float* peaks) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* mask) = 0;
};

static const GUID IID_IAudioMeterInformation_Local = {
    0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}
};
static constexpr float kPeakThreshold = 0.01f;
static constexpr ULONGLONG kExternalAudioConfirmMs = 500;
static constexpr ULONGLONG kDeviceManagerRefreshMs = 5000;

// ============================================================
// COM pointer
// ============================================================

template<typename T>
class ComPtr {
    T* ptr = nullptr;
public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr(ComPtr&& other) noexcept : ptr(other.ptr) { other.ptr = nullptr; }
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }
    T* Get() const { return ptr; }
    T** Put() { Reset(); return &ptr; }
    void Reset() {
        if (ptr) {
            ptr->Release();
            ptr = nullptr;
        }
    }
    explicit operator bool() const { return ptr != nullptr; }
    T* operator->() const { return ptr; }
};

// ============================================================
// Configuration
// ============================================================

struct ModSettings {
    bool autoResume = true;
    int pollIntervalMs = 300;
    int stopDelayMs = 3000;

    std::vector<std::wstring> targetPlayers;
    std::vector<std::wstring> targetPlayerProcesses;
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

bool MatchesProcessName(
    const std::wstring& processName,
    const std::vector<std::wstring>& identifiers
) {
    const std::wstring normalizedProcess = NormalizeToken(processName);
    for (const auto& identifier : identifiers) {
        if (!identifier.empty() &&
            normalizedProcess == NormalizeToken(identifier)) {
            return true;
        }
    }
    return false;
}

bool MatchesMediaId(
    const std::wstring& appId,
    const std::vector<std::wstring>& identifiers
) {
    const std::wstring lowered = Lower(appId);
    for (const auto& identifier : identifiers) {
        if (!identifier.empty() &&
            lowered.find(Lower(identifier)) != std::wstring::npos) {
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

    int poll = Wh_GetIntSetting(L"PollIntervalMs");
    if (poll == 0) {
        poll = fresh.pollIntervalMs;
    }
    poll = (std::clamp)(poll, 100, 1000);

    int delay = Wh_GetIntSetting(L"StopDelayMs");
    if (delay == 0) {
        delay = fresh.stopDelayMs;
    }
    delay = (std::clamp)(delay, 200, 5000);

    fresh.pollIntervalMs = poll;
    fresh.stopDelayMs = delay;

    fresh.targetPlayers =
        ReadStringArray(L"TargetPlayers");

    fresh.targetPlayerProcesses =
        ReadStringArray(L"TargetPlayerProcesses");

    fresh.excludedApplications =
        ReadStringArray(L"ExcludedApplications");

    const int targetPlayerCount =
        static_cast<int>(fresh.targetPlayers.size());
    const int targetProcessCount =
        static_cast<int>(fresh.targetPlayerProcesses.size());
    const int excludedApplicationCount =
        static_cast<int>(fresh.excludedApplications.size());

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(fresh);
    }

    Wh_Log(L"Settings loaded");
    Wh_Log(L"Music player media IDs: %d", targetPlayerCount);
    Wh_Log(L"Music player process names: %d", targetProcessCount);
    Wh_Log(L"Excluded applications: %d", excludedApplicationCount);
}

ModSettings GetSettingsCopy() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ============================================================
// Process lookup (only for active audio sessions)
// ============================================================

bool GetProcessName(DWORD pid, std::wstring& processName) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return false;
    }

    std::vector<wchar_t> path(32768);
    DWORD length = static_cast<DWORD>(path.size());
    const BOOL ok = QueryFullProcessImageNameW(process, 0, path.data(), &length);
    CloseHandle(process);

    if (!ok || length == 0) {
        return false;
    }

    std::wstring fullPath(path.data(), length);
    const size_t separator = fullPath.find_last_of(L"\\/");
    processName = separator == std::wstring::npos
        ? fullPath : fullPath.substr(separator + 1);
    return true;
}

// ============================================================
// Audio session helpers and application filtering
// ============================================================

bool IsSystemSounds(IAudioSessionControl2* control) {
    return control->IsSystemSoundsSession() == S_OK;
}

bool IsActuallyAudible(IAudioSessionControl* control) {
    ComPtr<IAudioMeterInformation> meter;
    if (FAILED(control->QueryInterface(
        IID_IAudioMeterInformation_Local,
        reinterpret_cast<void**>(meter.Put())
    ))) {
        // Some drivers don't expose a peak meter; retain state-based fallback.
        return true;
    }

    float peak = 0.0f;
    if (FAILED(meter->GetPeakValue(&peak))) {
        return true;
    }
    return peak >= kPeakThreshold;
}

bool IsExcludedApplication(
    const std::wstring& processName,
    const ModSettings& settings
) {
    if (_wcsicmp(processName.c_str(), L"windhawk.exe") == 0) {
        return true;
    }
    return MatchesProcessName(processName, settings.excludedApplications);
}

bool IsTargetPlayerProcess(
    const std::wstring& processName,
    const ModSettings& settings
) {
    return MatchesProcessName(processName, settings.targetPlayerProcesses);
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

bool BuildAudioManagers(
    IMMDeviceEnumerator* deviceEnumerator,
    std::vector<ComPtr<IAudioSessionManager2>>& managers
) {
    managers.clear();

    ComPtr<IMMDeviceCollection> devices;
    HRESULT hr = deviceEnumerator->EnumAudioEndpoints(
        eRender, DEVICE_STATE_ACTIVE, devices.Put()
    );
    if (FAILED(hr)) {
        Wh_Log(L"EnumAudioEndpoints failed: 0x%08X", hr);
        return false;
    }

    UINT deviceCount = 0;
    if (FAILED(devices->GetCount(&deviceCount))) {
        return false;
    }

    for (UINT i = 0; i < deviceCount; ++i) {
        ComPtr<IMMDevice> device;
        if (FAILED(devices->Item(i, device.Put()))) {
            continue;
        }

        ComPtr<IAudioSessionManager2> manager;
        hr = device->Activate(
            __uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
            reinterpret_cast<void**>(manager.Put())
        );
        if (SUCCEEDED(hr)) {
            managers.push_back(std::move(manager));
        }
    }

    // No active render devices is a valid empty configuration. If devices
    // exist but none could provide a session manager, force a retry instead
    // of silently treating the system as having no external audio.
    return deviceCount == 0 || !managers.empty();
}

bool ScanExternalAudio(
    const std::vector<ComPtr<IAudioSessionManager2>>& managers,
    const ModSettings& settings,
    bool& externalAudio,
    std::unordered_set<DWORD>& loggedPids
) {
    externalAudio = false;
    bool enumeratedAtLeastOneManager = false;

    for (const auto& manager : managers) {
        if (!manager) continue;

        ComPtr<IAudioSessionEnumerator> sessions;
        if (FAILED(manager->GetSessionEnumerator(sessions.Put()))) continue;

        int sessionCount = 0;
        if (FAILED(sessions->GetCount(&sessionCount))) continue;
        enumeratedAtLeastOneManager = true;

        for (int i = 0; i < sessionCount; ++i) {
            ComPtr<IAudioSessionControl> control;
            if (FAILED(sessions->GetSession(i, control.Put()))) continue;

            AudioSessionState state = AudioSessionStateInactive;
            if (FAILED(control->GetState(&state)) ||
                state != AudioSessionStateActive ||
                !IsActuallyAudible(control.Get())) {
                continue;
            }

            ComPtr<IAudioSessionControl2> control2;
            if (FAILED(control->QueryInterface(
                __uuidof(IAudioSessionControl2),
                reinterpret_cast<void**>(control2.Put())
            ))) continue;

            if (IsSystemSounds(control2.Get())) continue;

            DWORD pid = 0;
            if (FAILED(control2->GetProcessId(&pid)) ||
                pid == 0 || pid == GetCurrentProcessId()) {
                continue;
            }

            std::wstring processName;
            if (!GetProcessName(pid, processName)) continue;

            if (IsTargetPlayerProcess(processName, settings) ||
                IsExcludedApplication(processName, settings)) {
                continue;
            }

            externalAudio = true;
            if (loggedPids.insert(pid).second) {
                Wh_Log(L"Audible external application detected: %s (PID %lu)",
                       processName.c_str(), pid);
            }
        }
    }
    // An empty manager list is valid when Windows has no active render
    // endpoint. Otherwise, at least one manager must have been enumerable.
    return managers.empty() || enumeratedAtLeastOneManager;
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

                if (!MatchesMediaId(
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
        Wh_Log(L"Pause on Audio monitor started");

        ComPtr<IMMDeviceEnumerator> deviceEnumerator;
        std::vector<ComPtr<IAudioSessionManager2>> audioManagers;
        ULONGLONG nextManagerRefresh = 0;
        bool audioManagersInitialized = false;

        MediaManager mediaManager{nullptr};

        MediaSession pausedPlayer{nullptr};

        ULONGLONG audioRetry = 0;
        ULONGLONG mediaRetry = 0;

        ULONGLONG lastExternalTime = 0;
        ULONGLONG externalAudioStartTime = 0;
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
            // Core Audio reconnection and session-manager refresh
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
                if (!audioManagersInitialized || now >= nextManagerRefresh) {
                    if (BuildAudioManagers(
                        deviceEnumerator.Get(), audioManagers
                    )) {
                        audioManagersInitialized = true;
                        nextManagerRefresh = now + kDeviceManagerRefreshMs;
                    }
                    else {
                        Wh_Log(L"Audio session manager refresh failed");
                        audioManagers.clear();
                        audioManagersInitialized = false;
                        deviceEnumerator.Reset();
                        audioRetry = now + 2000;
                    }
                }

                if (deviceEnumerator && audioManagersInitialized) {
                    scanOk = ScanExternalAudio(
                        audioManagers, settings, rawExternalAudio, loggedPids
                    );

                    if (!scanOk) {
                        Wh_Log(L"Audio session scan failed");
                        audioManagers.clear();
                        audioManagersInitialized = false;
                        deviceEnumerator.Reset();
                        audioRetry = now + 2000;
                    }
                }
            }

            if (scanOk) {
                if (rawExternalAudio) {
                    if (externalAudioStartTime == 0) {
                        externalAudioStartTime = now;
                    }
                }
                else {
                    externalAudioStartTime = 0;
                }

                const bool confirmedExternalAudio =
                    rawExternalAudio &&
                    externalAudioStartTime != 0 &&
                    now - externalAudioStartTime >=
                        kExternalAudioConfirmMs;

                if (confirmedExternalAudio) {
                    lastExternalTime = now;
                }

                const bool externalActive =
                    confirmedExternalAudio ||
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

                if (mediaManager && (externalActive || externalWasActive)) {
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
            else {
                // Do not count time spent in a failed scan toward confirmation.
                externalAudioStartTime = 0;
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
        audioManagers.clear();
        deviceEnumerator.Reset();

        Wh_Log(L"Pause on Audio monitor stopped");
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
