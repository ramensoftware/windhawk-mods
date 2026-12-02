// ==WindhawkMod==
// @id              taskbar-flash-sounds
// @name            Taskbar flash sounds
// @description     Plays a sound when an app's taskbar button flashes for attention, with a different sound per app
// @version         1.1
// @author          Faci Labs
// @github          https://github.com/FreedomPortal
// @include         windhawk.exe
// @compilerOptions -lshell32 -lwinmm
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar flash sounds

[Demo video with sound (MP4)](https://github.com/FreedomPortal/asset-hosting/raw/refs/heads/main/taskbar-flash-sounds.mp4)

Apps flash their taskbar button to get your attention (a new message, a
finished download, a login window), but Windows plays no sound for it, so a
flash on a hidden or auto-hidden taskbar is easy to miss. This mod plays a
sound when a taskbar button starts flashing, and you can pick a different
sound for each app.

The mod runs as a small background tool: it only listens to Windows'
"window is flashing" notice and doesn't change Explorer or any app.

## Settings
- **App sounds:** a program name (like `Discord.exe`, as shown in Task
  Manager > Details) or full path, and the sound to play for it.
- **Default sound:** played for apps that aren't in the list (or *No sound*).
- **Sounds:** the list holds Windows' own sounds from `C:\Windows\Media`,
  the same ones Control Panel > Sound lists. Pick *Custom file* to use your
  own `.wav` file and enter its full path.
- **Preview on save:** pick a sound and click Save: the changed sound plays
  once, so you can hear it right away. Only one sound plays per save, so if
  you change several sounds, save after each change to hear each one.
- **Quiet time:** after a sound, the same app stays quiet for this many
  seconds. Apps keep flashing until you look, so the sound repeats as a
  reminder after each quiet time; set a longer time for fewer repeats.
  Switching to the app resets it, so its next flash plays right away.
- **Mute in full screen:** no sounds while the window in front covers its
  whole screen (a full-screen or borderless game, a video in full screen) or
  presentation mode is on. A maximized window isn't full screen. Windows'
  *Do not disturb* doesn't mute these sounds (Windows offers mods no way to
  read it); turn the mod off or set *No sound* if you need silence.
- **Volume:** the sounds follow the *System sounds* slider in the Volume
  mixer.

Windows' *Show flashing on taskbar apps* setting must stay on (Settings >
Personalization > Taskbar > Taskbar behaviors).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- apps:
  - - program: Discord.exe
      $name: Program name or path
      $description: As shown in Task Manager > Details, for example Discord.exe.
    - sound: Windows Notify Messaging.wav
      $name: Sound
      $options:
      - none: No sound
      - Windows Notify System Generic.wav: Windows Notify System Generic
      - Windows Notify Messaging.wav: Windows Notify Messaging
      - Windows Notify Email.wav: Windows Notify Email
      - Windows Notify Calendar.wav: Windows Notify Calendar
      - Windows Message Nudge.wav: Windows Message Nudge
      - Windows Proximity Notification.wav: Windows Proximity Notification
      - Windows Ding.wav: Windows Ding
      - Windows Exclamation.wav: Windows Exclamation
      - Windows Background.wav: Windows Background
      - chimes.wav: Chimes
      - chord.wav: Chord
      - ding.wav: Ding
      - notify.wav: Notify
      - tada.wav: Tada
      - Alarm01.wav: Alarm 01
      - Ring01.wav: Ring 01
      - custom: Custom file (below)
    - customSound: ""
      $name: Custom sound file
      $description: Full path of a .wav file, used when Sound is Custom file.
  $name: App sounds
- defaultSound: Windows Notify System Generic.wav
  $name: Default sound
  $description: For apps not in the list.
  $options:
  - none: No sound
  - Windows Notify System Generic.wav: Windows Notify System Generic
  - Windows Notify Messaging.wav: Windows Notify Messaging
  - Windows Notify Email.wav: Windows Notify Email
  - Windows Notify Calendar.wav: Windows Notify Calendar
  - Windows Message Nudge.wav: Windows Message Nudge
  - Windows Proximity Notification.wav: Windows Proximity Notification
  - Windows Ding.wav: Windows Ding
  - Windows Exclamation.wav: Windows Exclamation
  - Windows Background.wav: Windows Background
  - chimes.wav: Chimes
  - chord.wav: Chord
  - ding.wav: Ding
  - notify.wav: Notify
  - tada.wav: Tada
  - Alarm01.wav: Alarm 01
  - Ring01.wav: Ring 01
  - custom: Custom file (below)
- defaultCustomSound: ""
  $name: Default custom sound file
  $description: Full path of a .wav file, used when Default sound is Custom file.
- previewOnSave: true
  $name: Preview on save
  $description: Play a sound when you save a change to it, so you can hear your choice right away. Only one sound plays per save; save after each change to hear each one.
- muteWhenBusy: true
  $name: Mute in full screen
  $description: No sounds while the window in front fills its whole screen (games, full-screen video) or presentation mode is on.
- quietSeconds: 10
  $name: Quiet time (seconds)
  $description: After a sound, the same app stays quiet for this long (switching to it resets this).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <windhawk_utils.h>

#include <string>
#include <unordered_map>
#include <vector>

struct AppSound {
    std::wstring program;  // file name or full path
    std::wstring sound;
};

struct {
    std::vector<AppSound> apps;
    std::wstring defaultSound;
    DWORD quietMs;
    bool previewOnSave;
    bool muteWhenBusy;
} g_settings;

SRWLOCK g_settingsLock = SRWLOCK_INIT;

HANDLE g_thread;
HWND g_hookWnd;
UINT g_shellHookMsg;

HANDLE g_readyEvent;

// Last sound per program (lower-case path), for the quiet time. Used only on
// the hook thread.
std::unordered_map<std::wstring, DWORD> g_lastFlash;

// A sound setting as a file path: "none" = no sound, "custom" = the custom
// path, any other value = a file in Windows' Media folder.
static std::wstring ReadSound(PCWSTR choiceKey, PCWSTR customKey, int i) {
    std::wstring result;
    auto choice = WindhawkUtils::StringSetting::make(choiceKey, i);
    if (wcscmp(choice.get(), L"custom") == 0) {
        result = WindhawkUtils::StringSetting::make(customKey, i).get();
    } else if (*choice.get() && wcscmp(choice.get(), L"none") != 0) {
        WCHAR dir[MAX_PATH];
        UINT len = GetWindowsDirectoryW(dir, ARRAYSIZE(dir));
        if (len && len < ARRAYSIZE(dir)) {
            result = std::wstring(dir) + L"\\Media\\" + choice.get();
        }
    }
    // Strip quotes pasted from Explorer's "Copy as path".
    if (result.size() >= 2 && result.front() == L'"' && result.back() == L'"') {
        result = result.substr(1, result.size() - 2);
    }
    return result;
}

void LoadSettings() {
    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings.apps.clear();
    for (int i = 0;; i++) {
        auto program = WindhawkUtils::StringSetting::make(L"apps[%d].program", i);
        if (!*program.get()) {
            break;
        }
        g_settings.apps.push_back(
            {program.get(),
             ReadSound(L"apps[%d].sound", L"apps[%d].customSound", i)});
    }
    g_settings.defaultSound =
        ReadSound(L"defaultSound", L"defaultCustomSound", 0);
    g_settings.previewOnSave = Wh_GetIntSetting(L"previewOnSave");
    g_settings.muteWhenBusy = Wh_GetIntSetting(L"muteWhenBusy");
    int quiet = Wh_GetIntSetting(L"quietSeconds");
    g_settings.quietMs = quiet > 0 ? (DWORD)quiet * 1000 : 0;
    ReleaseSRWLockExclusive(&g_settingsLock);
}

static void PlaySoundSetting(const std::wstring& sound) {
    if (sound.empty()) {
        return;
    }
    if (!PlaySoundW(sound.c_str(), nullptr,
                    SND_FILENAME | SND_ASYNC | SND_NODEFAULT | SND_SYSTEM)) {
        Wh_Log(L"Couldn't play: %s", sound.c_str());
    }
}

// The full image path of a window's process, or empty if it can't be read
// (protected processes, very long paths).
static std::wstring ProcessPath(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return {};
    }
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    BOOL ok = QueryFullProcessImageNameW(process, 0, path, &size);
    CloseHandle(process);
    return ok ? std::wstring(path, size) : std::wstring();
}

// The quiet-time key of a window: its lower-case program path, or the window
// itself when the path can't be read.
static std::wstring FlashKey(HWND hwnd, const std::wstring& path) {
    if (path.empty()) {
        return L"hwnd:" + std::to_wstring((ULONG_PTR)hwnd);
    }
    std::wstring key = path;
    CharLowerBuffW(key.data(), (DWORD)key.size());
    return key;
}

// True if the foreground window covers its whole monitor: full-screen and
// borderless games, full-screen video. Maximized windows are excluded (their
// client area stops at the work area, and they're zoomed), and so is the
// desktop.
static bool ForegroundIsFullScreen() {
    HWND fg = GetForegroundWindow();
    if (!fg || IsZoomed(fg) || fg == GetShellWindow()) {
        return false;
    }
    WCHAR cls[64];
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) &&
        (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0)) {
        return false;
    }
    RECT client;
    if (!GetClientRect(fg, &client)) {
        return false;
    }
    MapWindowPoints(fg, nullptr, (POINT*)&client, 2);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST),
                         &mi)) {
        return false;
    }
    return client.left <= mi.rcMonitor.left && client.top <= mi.rcMonitor.top &&
           client.right >= mi.rcMonitor.right &&
           client.bottom >= mi.rcMonitor.bottom;
}

// Full screen (above) or presentation mode / exclusive full-screen Direct3D
// as Windows reports it.
static bool IsUserBusy() {
    if (ForegroundIsFullScreen()) {
        return true;
    }
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    SHQueryUserNotificationState(&state);
    return state == QUNS_BUSY ||
           state == QUNS_RUNNING_D3D_FULL_SCREEN ||
           state == QUNS_PRESENTATION_MODE;
}

static void OnFlash(HWND hwnd) {
    if (!hwnd || hwnd == GetForegroundWindow()) {
        return;
    }
    std::wstring path = ProcessPath(hwnd);
    size_t slash = path.rfind(L'\\');
    std::wstring file =
        slash == std::wstring::npos ? path : path.substr(slash + 1);

    std::wstring sound;
    DWORD quietMs;
    AcquireSRWLockShared(&g_settingsLock);
    sound = g_settings.defaultSound;
    if (!path.empty()) {
        for (const auto& app : g_settings.apps) {
            if (_wcsicmp(app.program.c_str(), path.c_str()) == 0 ||
                _wcsicmp(app.program.c_str(), file.c_str()) == 0) {
                sound = app.sound;
                break;
            }
        }
    }
    quietMs = g_settings.quietMs;
    bool muteWhenBusy = g_settings.muteWhenBusy;
    ReleaseSRWLockShared(&g_settingsLock);

    std::wstring key = FlashKey(hwnd, path);
    DWORD now = GetTickCount();
    auto it = g_lastFlash.find(key);
    if (it != g_lastFlash.end() && now - it->second < quietMs) {
        return;
    }
    // A muted flash doesn't start the quiet time, so an app still flashing
    // after you leave full screen plays its sound on the next flash.
    if (muteWhenBusy && IsUserBusy()) {
        Wh_Log(L"Flash from %s: muted (full screen)",
               file.empty() ? L"(unknown program)" : file.c_str());
        return;
    }
    g_lastFlash[key] = now;

    Wh_Log(L"Flash from %s: %s", file.empty() ? L"(unknown program)" : file.c_str(),
           sound.empty() ? L"(no sound)" : sound.c_str());
    PlaySoundSetting(sound);
}

// Switching to an app resets its quiet time.
static void OnActivated(HWND hwnd) {
    if (!hwnd || g_lastFlash.empty()) {
        return;
    }
    g_lastFlash.erase(FlashKey(hwnd, ProcessPath(hwnd)));
}

LRESULT CALLBACK HookWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
    if (msg == g_shellHookMsg && g_shellHookMsg) {
        if (wParam == HSHELL_FLASH) {
            OnFlash((HWND)lParam);
        } else if (wParam == HSHELL_WINDOWACTIVATED ||
                   wParam == HSHELL_RUDEAPPACTIVATED) {
            OnActivated((HWND)lParam);
        }
        return 0;
    }
    if (msg == WM_CLOSE) {
        DeregisterShellHookWindow(hwnd);
        DestroyWindow(hwnd);
        return 0;
    }
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI HookThread(LPVOID) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = HookWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"Windhawk_TaskbarFlashSounds";
    RegisterClassW(&wc);

    // A hidden top-level window: shell notices aren't sent to message-only
    // windows.
    g_hookWnd = CreateWindowExW(WS_EX_TOOLWINDOW, wc.lpszClassName, L"",
                                WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                wc.hInstance, nullptr);
    if (!g_hookWnd) {
        Wh_Log(L"CreateWindowEx failed");
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
        SetEvent(g_readyEvent);
        return 1;
    }
    g_shellHookMsg = RegisterWindowMessageW(L"SHELLHOOK");
    if (!RegisterShellHookWindow(g_hookWnd)) {
        Wh_Log(L"RegisterShellHookWindow failed");
    }
    SetEvent(g_readyEvent);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    g_hookWnd = nullptr;
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    LoadSettings();
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) {
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, HookThread, nullptr, 0, nullptr);
    if (g_thread) {
        // Wait for the window, so WhTool_ModUninit always sees it.
        WaitForSingleObject(g_readyEvent, INFINITE);
    }
    CloseHandle(g_readyEvent);
    g_readyEvent = nullptr;
    return g_thread != nullptr;
}

// Every sound in the settings, by program (lower case; "" = default sound),
// in list order, to find the one that changed.
using SoundList = std::vector<std::pair<std::wstring, std::wstring>>;

static SoundList AllSounds() {
    SoundList all;
    AcquireSRWLockShared(&g_settingsLock);
    all.push_back({L"", g_settings.defaultSound});
    for (const auto& app : g_settings.apps) {
        std::wstring name = app.program;
        CharLowerBuffW(name.data(), (DWORD)name.size());
        all.push_back({name, app.sound});
    }
    ReleaseSRWLockShared(&g_settingsLock);
    return all;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    SoundList before = AllSounds();
    LoadSettings();
    AcquireSRWLockShared(&g_settingsLock);
    bool preview = g_settings.previewOnSave;
    ReleaseSRWLockShared(&g_settingsLock);
    if (!preview) {
        return;
    }
    // Preview the first sound that's new or changed, matched by program so
    // removing or reordering apps doesn't count (an added app does).
    for (const auto& [name, sound] : AllSounds()) {
        bool same = false;
        for (const auto& [oldName, oldSound] : before) {
            if (oldName == name && oldSound == sound) {
                same = true;
                break;
            }
        }
        if (!same) {
            PlaySoundSetting(sound);
            break;
        }
    }
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    if (g_hookWnd) {
        PostMessageW(g_hookWnd, WM_CLOSE, 0, 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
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
