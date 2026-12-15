// ==WindhawkMod==
// @id              custom-startup-shutdown-sound
// @name            Custom Startup & Shutdown Sound
// @description     Plays a random audio file (.wav, .mp3, .ogg, .flac) from selected folders when Windows starts up and shuts down.
// @version         1.0
// @author          TheDerfi2
// @github          https://github.com/TheDerfi2
// @include         explorer.exe
// @compilerOptions -lwtsapi32 -lwinmm
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Custom Startup & Shutdown Sound

Plays a random audio file (`.wav`, `.mp3`, `.ogg`, `.flac`) from selected folders when Windows starts up and shuts down, without modifying system sound schemes or registry files.

## Features
* **Startup sounds folder:** Plays a random audio file from a chosen folder strictly once per Windows boot (restarting `explorer.exe` will not re-trigger the sound).
* **Startup volume & delay:** Adjust playback volume (`0–100%`) and delay (`0–300,000` ms) before the startup sound plays.
* **Startup playback location:** Choose whether the startup sound plays after signing in to the **Desktop** or on the **Lock Screen**.
* **Shutdown sounds folder & volume:** Plays a random audio file from a separate folder with its own volume setting when shutting down, restarting, or signing out of Windows. Leave the path empty to disable this feature.

## Important Notes
* To avoid overlapping sounds, disable the built-in Windows startup sound:
  1. Press `Win + R`, type `mmsys.cpl`, and press **Enter**.
  2. Go to the **Sounds** tab.
  3. Uncheck **Play Windows Startup sound** and click **OK**.
* If you prefer a fixed sound instead of random selection, simply place a single audio file in the folder.
* Keep shutdown sounds under 4–5 seconds. Windows forcefully terminates background processes and the audio service after ~5 seconds during shutdown, which will cut off longer tracks. Shutdown time increases by the duration of the played audio file.
* Supported formats: `.wav`, `.mp3`, `.flac`, and `.ogg` (requires Windows 10/11 built-in Web Media Extensions for `.ogg`).
### Compatibility
Tested on Windows 11 26H2.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- SoundFolder: ''
  $name: Startup sounds folder
  $description: 'Path to the folder containing audio files (.wav, .mp3, .ogg, .flac) for PC startup (Example: C:\Users\Admin\Documents\Sound\Opening)'
  #! $format: folderPath

- StartupVolume: 100
  $name: Startup sound volume (%)
  $description: Volume level for the startup sound (0 to 100)
  #! $min: 0
  #! $max: 100

- DelayMs: 3000
  $name: Startup delay (ms)
  $description: Delay before playing the startup sound
  #! $min: 0
  #! $max: 300000

- PlaybackLocation: desktop
  $name: Startup playback location
  $description: Where to play the startup sound
  $options:
    - desktop: Desktop (after signing in)
    - lockscreen: Lock screen

- ShutdownSoundFolder: ''
  $name: Shutdown sounds folder
  $description: Path to the folder containing audio files (under 5 seconds) for shutdown/restart (leave empty to disable)
  #! $format: folderPath

- ShutdownVolume: 100
  $name: Shutdown sound volume (%)
  $description: Volume level for the shutdown sound (0 to 100)
  #! $min: 0
  #! $max: 100
*/
// ==/WindhawkModSettings==


#include <windows.h>
#include <wtsapi32.h>
#include <mmsystem.h>

#include <algorithm>
#include <cwctype>
#include <random>
#include <string>
#include <vector>

std::wstring g_soundFolder;
std::wstring g_shutdownSoundFolder;
std::wstring g_playbackLocation = L"desktop";
DWORD g_delayMs = 3000;
int g_startupVolume = 100;
int g_shutdownVolume = 100;

HANDLE g_startupThread = nullptr;
HANDLE g_sessionThread = nullptr;
HANDLE g_stopEvent = nullptr;

bool g_hasPlayedStartupInThisProcess = false;
bool g_hasPlayedShutdown = false;
bool g_lockDelayPending = false;
constexpr UINT_PTR kLockDelayTimerId = 1;


bool IsSessionLocked() 
{
    WTSINFOEXW* pInfo = nullptr;
    DWORD bytesReturned = 0;
    bool locked = false;

    if (WTSQuerySessionInformationW(
            WTS_CURRENT_SERVER_HANDLE,
            WTS_CURRENT_SESSION,
            WTSSessionInfoEx,
            reinterpret_cast<LPWSTR*>(&pInfo),
            &bytesReturned
        ) && pInfo) 
    {
        if (pInfo->Level == 1) 
        {
            const LONG flags = pInfo->Data.WTSInfoExLevel1.SessionFlags;
            locked = (flags == WTS_SESSIONSTATE_LOCK);
        }
        WTSFreeMemory(pInfo);
    }

    return locked;
}

ULONGLONG GetApproximateBootId() 
{
    FILETIME systemTime{};
    GetSystemTimeAsFileTime(&systemTime);

    ULARGE_INTEGER currentTime{};
    currentTime.LowPart = systemTime.dwLowDateTime;
    currentTime.HighPart = systemTime.dwHighDateTime;

    const ULONGLONG uptime100ns = GetTickCount64() * 10000ULL;
    const ULONGLONG bootTime100ns = currentTime.QuadPart - uptime100ns;
    constexpr ULONGLONG tenSeconds100ns = 10ULL * 10000000ULL;

    return bootTime100ns / tenSeconds100ns;
}

bool ClaimPlaybackForThisBoot() 
{
    HANDLE mutex = CreateMutexW(
        nullptr,
        FALSE,
        L"Local\\Windhawk_CustomStartupSound_BootMutex"
    );

    if (!mutex) 
    {
        return false;
    }

    const DWORD waitResult = WaitForSingleObject(mutex, INFINITE);
    if (waitResult != WAIT_OBJECT_0 && waitResult != WAIT_ABANDONED) 
    {
        CloseHandle(mutex);
        return false;
    }

    bool shouldPlay = false;
    HKEY key = nullptr;
    const LONG openResult = RegCreateKeyExW(
        HKEY_CURRENT_USER,
        L"Software\\Windhawk\\CustomStartupSound",
        0,
        nullptr,
        0,
        KEY_QUERY_VALUE | KEY_SET_VALUE,
        nullptr,
        &key,
        nullptr
    );

    if (openResult == ERROR_SUCCESS) 
    {
        const ULONGLONG currentBootId = GetApproximateBootId();
        ULONGLONG lastPlayedBootId = 0;
        DWORD valueType = 0;
        DWORD valueSize = sizeof(lastPlayedBootId);

        const LONG queryResult = RegQueryValueExW(
            key,
            L"LastPlayedBootId",
            nullptr,
            &valueType,
            reinterpret_cast<LPBYTE>(&lastPlayedBootId),
            &valueSize
        );

        const bool alreadyPlayed =
            queryResult == ERROR_SUCCESS &&
            valueType == REG_QWORD &&
            valueSize == sizeof(lastPlayedBootId) &&
            lastPlayedBootId == currentBootId;

        if (!alreadyPlayed) 
        {
            const LONG setResult = RegSetValueExW(
                key,
                L"LastPlayedBootId",
                0,
                REG_QWORD,
                reinterpret_cast<const BYTE*>(&currentBootId),
                sizeof(currentBootId)
            );

            if (setResult == ERROR_SUCCESS) 
            {
                shouldPlay = true;
            }
        }

        RegCloseKey(key);
    }

    ReleaseMutex(mutex);
    CloseHandle(mutex);
    return shouldPlay;
}

bool IsSupportedAudioExtension(const std::wstring& filename) 
{
    const size_t dotPos = filename.find_last_of(L'.');
    if (dotPos == std::wstring::npos) 
    {
        return false;
    }

    std::wstring ext = filename.substr(dotPos);
    std::transform(ext.begin(), ext.end(), ext.begin(), ::towlower);

    return ext == L".wav" || ext == L".mp3" || ext == L".ogg" || ext == L".flac";
}

void PlayAudioFileWithVolume(const std::wstring& filePath, int volumePercent, bool isShutdown) 
{
    if (volumePercent <= 0) 
    {
        return;
    }

    const std::wstring alias = L"wh_snd_" + std::to_wstring(GetCurrentThreadId()) + L"_" + std::to_wstring(GetTickCount64());

    std::wstring openCmd = L"open \"" + filePath + L"\" type mpegvideo alias " + alias;
    if (mciSendStringW(openCmd.c_str(), nullptr, 0, nullptr) != 0) 
    {

        openCmd = L"open \"" + filePath + L"\" alias " + alias;
        if (mciSendStringW(openCmd.c_str(), nullptr, 0, nullptr) != 0) 
        {
            Wh_Log(L"MCI failed to open audio file: %s", filePath.c_str());
            return;
        }
    }

    const int mciVolume = std::clamp(volumePercent, 0, 100) * 10;
    const std::wstring volCmd = L"setaudio " + alias + L" volume to " + std::to_wstring(mciVolume);
    mciSendStringW(volCmd.c_str(), nullptr, 0, nullptr);

    const std::wstring playCmd = L"play " + alias;
    if (mciSendStringW(playCmd.c_str(), nullptr, 0, nullptr) == 0) 
    {
        const ULONGLONG startTime = GetTickCount64();
        const std::wstring statusCmd = L"status " + alias + L" mode";
        wchar_t modeBuf[64]{};

        while (true) 
        {

            if (isShutdown && (GetTickCount64() - startTime > 4800)) 
            {
                break;
            }


            if (!isShutdown && g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) 
            {
                break;
            }

            if (mciSendStringW(statusCmd.c_str(), modeBuf, _countof(modeBuf), nullptr) != 0) 
            {
                break;
            }

            if (wcscmp(modeBuf, L"playing") != 0) 
            {
                break;
            }

            Sleep(50);
        }
    }

    const std::wstring stopCmd = L"stop " + alias;
    const std::wstring closeCmd = L"close " + alias;
    mciSendStringW(stopCmd.c_str(), nullptr, 0, nullptr);
    mciSendStringW(closeCmd.c_str(), nullptr, 0, nullptr);
}


void PlayRandomSoundFromFolder(const std::wstring& folderPath, int volumePercent, bool isShutdown) 
{
    if (folderPath.empty() || volumePercent <= 0) 
    {
        return;
    }

    std::wstring folder = folderPath;
    if (folder.back() != L'\\' && folder.back() != L'/') 
    {
        folder += L'\\';
    }

    const std::wstring searchPath = folder + L"*";
    WIN32_FIND_DATAW findData{};
    HANDLE findHandle = FindFirstFileW(searchPath.c_str(), &findData);

    if (findHandle == INVALID_HANDLE_VALUE) 
    {
        Wh_Log(L"Folder not found or empty: %s", folder.c_str());
        return;
    }

    std::vector<std::wstring> files;
    do 
    {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            IsSupportedAudioExtension(findData.cFileName)) 
        {
            files.push_back(folder + findData.cFileName);
        }
    } while (FindNextFileW(findHandle, &findData));

    FindClose(findHandle);

    if (files.empty()) 
    {
        Wh_Log(L"No supported audio files found in: %s", folder.c_str());
        return;
    }

    std::mt19937 generator(
        static_cast<unsigned int>(GetTickCount64() ^ GetCurrentProcessId())
    );
    std::uniform_int_distribution<size_t> distribution(0, files.size() - 1);
    const std::wstring& selectedFile = files[distribution(generator)];

    Wh_Log(L"Playing (%d%%): %s", volumePercent, selectedFile.c_str());
    PlayAudioFileWithVolume(selectedFile, volumePercent, isShutdown);
}

void PlayStartupOncePerBoot() 
{
    if (g_hasPlayedStartupInThisProcess) 
    {
        return;
    }

    g_hasPlayedStartupInThisProcess = true;

    if (ClaimPlaybackForThisBoot()) 
    {
        PlayRandomSoundFromFolder(g_soundFolder, g_startupVolume, false);
    }
}

void PlayShutdownSound(HWND hwnd) 
{
    if (g_hasPlayedShutdown || g_shutdownSoundFolder.empty()) 
    {
        return;
    }

    g_hasPlayedShutdown = true;
    PlayRandomSoundFromFolder(g_shutdownSoundFolder, g_shutdownVolume, true);
}


BOOL CALLBACK FindDesktopViewProc(HWND hwnd, LPARAM lParam) 
{
    HWND desktopView = FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr);
    if (desktopView) 
    {
        *reinterpret_cast<HWND*>(lParam) = desktopView;
        return FALSE;
    }
    return TRUE;
}

bool IsDesktopReadyAndUnlocked() 
{
    if (IsSessionLocked() || !GetShellWindow() || !FindWindowW(L"Shell_TrayWnd", nullptr)) 
    {
        return false;
    }

    HWND desktopView = nullptr;
    EnumWindows(FindDesktopViewProc, reinterpret_cast<LPARAM>(&desktopView));
    return desktopView != nullptr;
}

bool WaitForDesktopReady() {
    constexpr DWORD timeoutMs = 300000;
    constexpr DWORD checkIntervalMs = 200;
    const ULONGLONG startTime = GetTickCount64();

    while (GetTickCount64() - startTime < timeoutMs) 
    {
        if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) 
        {
            return false;
        }
        if (IsDesktopReadyAndUnlocked()) 
        {
            return true;
        }
        if (WaitForSingleObject(g_stopEvent, checkIntervalMs) == WAIT_OBJECT_0) 
        {
            return false;
        }
    }
    return false;
}

LRESULT CALLBACK SessionWindowProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
) {
    if (message == WM_QUERYENDSESSION || message == WM_ENDSESSION) 
    {

        if (message == WM_QUERYENDSESSION || (message == WM_ENDSESSION && wParam == TRUE)) 
        {
            PlayShutdownSound(hwnd);
        }
        return TRUE;
    }

    if (message == WM_WTSSESSION_CHANGE && g_playbackLocation == L"lockscreen") 
    {
        if (wParam == WTS_SESSION_LOCK &&
            !g_hasPlayedStartupInThisProcess &&
            !g_lockDelayPending) {

            if (g_delayMs == 0) 
            {
                PlayStartupOncePerBoot();
            } 
            else 
            {
                g_lockDelayPending = true;
                if (!SetTimer(hwnd, kLockDelayTimerId, g_delayMs, nullptr)) 
                {
                    g_lockDelayPending = false;
                }
            }
        } else if (wParam == WTS_SESSION_UNLOCK && g_lockDelayPending) 
        {
            KillTimer(hwnd, kLockDelayTimerId);
            g_lockDelayPending = false;
        }
        return 0;
    }

    if (message == WM_TIMER && wParam == kLockDelayTimerId) 
    {
        KillTimer(hwnd, kLockDelayTimerId);
        g_lockDelayPending = false;
        if (IsSessionLocked()) 
        {
            PlayStartupOncePerBoot();
        }
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

DWORD WINAPI StartupThreadProc(LPVOID) 
{
    if (g_soundFolder.empty()) 
    {
    return 0;
    }

    if (g_playbackLocation == L"lockscreen") 
    {
        if (IsSessionLocked()) 
        {
        if (g_delayMs > 0 && WaitForSingleObject(g_stopEvent, g_delayMs) == WAIT_OBJECT_0) 
            {
              return 0;
            }
        if (IsSessionLocked()) 
            {
                PlayStartupOncePerBoot();
            }
        }
            return 0;
    }

    if (!WaitForDesktopReady()) 
        {
            return 0;
        }
    if (g_delayMs > 0 && WaitForSingleObject(g_stopEvent, g_delayMs) == WAIT_OBJECT_0) 
        {
            return 0;
        }
            PlayStartupOncePerBoot();
            return 0;
}

DWORD WINAPI SessionWatcherThreadProc(LPVOID) 
{
    const bool needLockWatch = (g_playbackLocation == L"lockscreen" && !g_soundFolder.empty());
    const bool needShutdownWatch = !g_shutdownSoundFolder.empty();

    if (!needLockWatch && !needShutdownWatch) 
    {
        return 0;
    }
    constexpr wchar_t kWindowClassName[] = L"Windhawk_CustomStartupSound_Watcher";
    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = SessionWindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = kWindowClassName;
    const ATOM atom = RegisterClassW(&windowClass);
    const bool registeredHere = atom != 0;

    if (!registeredHere && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) 
        {
            return 0;
        }

        HWND hwnd = CreateWindowExW(
        0,
        kWindowClassName,
        L"WindhawkStartupShutdownSound",
        WS_OVERLAPPED,
        0, 0, 0, 0,
        nullptr,
        nullptr,
        instance,
        nullptr
        );

    if (!hwnd) 
    {
        if (registeredHere) 
        {
            UnregisterClassW(kWindowClassName, instance);
        }
        return 0;
    }

    SetProcessShutdownParameters(0x3FF, 0);
    if (needLockWatch) 
    {
        WTSRegisterSessionNotification(hwnd, NOTIFY_FOR_THIS_SESSION);
    }
    bool running = true;
    while (running) 
    {
        const DWORD waitResult = MsgWaitForMultipleObjects(1,&g_stopEvent,FALSE,INFINITE,QS_ALLINPUT);

    if (waitResult == WAIT_OBJECT_0) 
    {
        running = false;
    } 
    else if (waitResult == WAIT_OBJECT_0 + 1) 
    {
        MSG msg{};

        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) 
        {
            if (msg.message == WM_QUIT) 
            {
                running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    } 
    else 
    {
        running = false;
    }
    }
    KillTimer(hwnd, kLockDelayTimerId);
    if (needLockWatch) 
    {
        WTSUnRegisterSessionNotification(hwnd);
    }
    DestroyWindow(hwnd);
    if (registeredHere) 
    {
        UnregisterClassW(kWindowClassName, instance);
    }
        return 0;
}
BOOL Wh_ModInit() 
{
    PCWSTR folder = Wh_GetStringSetting(L"SoundFolder");
    if (folder) 
    {
        g_soundFolder = folder;
        Wh_FreeStringSetting(folder);
    }

    PCWSTR shutdownFolder = Wh_GetStringSetting(L"ShutdownSoundFolder");
    if (shutdownFolder) 
    {
        g_shutdownSoundFolder = shutdownFolder;
        Wh_FreeStringSetting(shutdownFolder);
    }

    const int delay = Wh_GetIntSetting(L"DelayMs");
    g_delayMs = static_cast<DWORD>(std::clamp(delay, 0, 300000));

    const int startupVol = Wh_GetIntSetting(L"StartupVolume");
    g_startupVolume = std::clamp(startupVol, 0, 100);

    const int shutdownVol = Wh_GetIntSetting(L"ShutdownVolume");
    g_shutdownVolume = std::clamp(shutdownVol, 0, 100);

    PCWSTR location = Wh_GetStringSetting(L"PlaybackLocation");
    if (location) 
    {
        g_playbackLocation = location;
        Wh_FreeStringSetting(location);
    }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) 
    {
        return TRUE;
    }

    g_startupThread = CreateThread(nullptr, 0, StartupThreadProc, nullptr, 0, nullptr);
    g_sessionThread = CreateThread(nullptr, 0, SessionWatcherThreadProc, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModUninit() 
{
    if (g_stopEvent) 
    {
        SetEvent(g_stopEvent);
    }
    if (g_startupThread) 
    {
        WaitForSingleObject(g_startupThread, INFINITE);
        CloseHandle(g_startupThread);
        g_startupThread = nullptr;
    }
    if (g_sessionThread) 
    {
        WaitForSingleObject(g_sessionThread, INFINITE);
        CloseHandle(g_sessionThread);
        g_sessionThread = nullptr;
    }
if (g_stopEvent) 
    {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}
