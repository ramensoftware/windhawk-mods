// ==WindhawkMod==
// @id              cursor-theme-sync
// @name            Cursor Theme Sync
// @description     Switches the system cursors to the dark or the original light set when the Windows app theme changes
// @version         0.2.0
// @author          Anqarium
// @github          https://github.com/Anqarium
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Cursor Theme Sync

Changes the system cursors with the Windows app theme:

- Dark: the cursors of the built-in "Windows Black" cursor scheme.
- Light: the cursor scheme selected in Windows Mouse settings.

The Windows Black files (`%SystemRoot%\Cursors\*_r.cur`, `*_rm.cur`, `*_rl.cur`) are part
of Windows, so nothing has to be installed. Pick the size that matches the "Windows Black",
"Windows Black (large)" or "Windows Black (extra large)" scheme in the settings.

The theme is read from `HKCU\...\Themes\Personalize\AppsUseLightTheme` and watched
for changes. The Windows color scheme is not changed and nothing is written to the
registry. The cursors are replaced in memory only; in light mode, and when the mod is
disabled, they are reloaded from the registry scheme (`SPI_SETCURSORS`).

## Notes

- Keep a light scheme (for example "Windows Default") selected in Mouse settings.
  That scheme is what the mod shows in light mode. If a dark scheme is selected there,
  light mode shows it too.
- The Windows Black scheme has no hand (link select) cursor, so that cursor is not
  changed. The pin and person cursors are not changed either.
- Other mods that replace the system cursors (for example mouse-cursor-themes,
  language-cursor or cursor-auto-hide) override each other with this mod when they run
  at the same time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- darkSize: normal
  $name: Windows Black size
  $description: Which Windows Black scheme is used in dark mode
  $options:
  - normal: Windows Black
  - large: Windows Black (large)
  - extralarge: Windows Black (extra large)
- delayMs: 400
  $name: Delay after a theme change (ms)
  $description: Waits before applying, so the change made by the theme itself does not override the cursors
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <mutex>
#include <string>

namespace {

struct CursorRole {
    LPCWSTR baseName;  // File name without the "_r" (normal), "_rm" (large) or "_rl" suffix.
    DWORD systemId;
};

// System cursor ids are the OCR_* values from winuser.h, written as numbers because
// windows.h is already included by windhawk_api.h before this file, so OEMRESOURCE
// cannot be defined here. Order follows the Windows Black scheme in
// HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Control Panel\Cursors\Schemes.
// The scheme has no hand cursor, so it is not listed. Pin and Person are not applied.
constexpr CursorRole kRoles[] = {
    {L"arrow", 32512},  // OCR_NORMAL
    {L"help", 32651},   // OCR_HELP (not in this SDK; IDC_HELP value)
    {L"wait", 32650},   // OCR_APPSTARTING (the scheme's "Working in background")
    {L"busy", 32514},   // OCR_WAIT
    {L"cross", 32515},  // OCR_CROSS
    {L"beam", 32513},   // OCR_IBEAM
    {L"pen", 32631},    // NWPen (not in this SDK; cursor-auto-hide passes the same id)
    {L"no", 32648},     // OCR_NO
    {L"size4", 32645},  // OCR_SIZENS
    {L"size3", 32644},  // OCR_SIZEWE
    {L"size2", 32642},  // OCR_SIZENWSE
    {L"size1", 32643},  // OCR_SIZENESW
    {L"move", 32646},   // OCR_SIZEALL
    {L"up", 32516},     // OCR_UP
};

constexpr wchar_t kPersonalizeKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

struct Settings {
    std::wstring sizeSuffix = L"_r";  // _r, _rm or _rl: Windows Black, large, extra large.
    DWORD delayMs = 400;
};

// Guards g_settings and every cursor change.
std::mutex g_mutex;
Settings g_settings;
HANDLE g_stopEvent = nullptr;
HANDLE g_watchThread = nullptr;

// Caller must hold g_mutex.
void ReadSettings() {
    PCWSTR size = Wh_GetStringSetting(L"darkSize");
    if (wcscmp(size, L"large") == 0) {
        g_settings.sizeSuffix = L"_rm";
    } else if (wcscmp(size, L"extralarge") == 0) {
        g_settings.sizeSuffix = L"_rl";
    } else {
        g_settings.sizeSuffix = L"_r";
    }
    Wh_FreeStringSetting(size);

    g_settings.delayMs = static_cast<DWORD>(std::max(0, Wh_GetIntSetting(L"delayMs")));
}

// Windows treats a missing value as the light theme.
bool IsLightTheme() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, kPersonalizeKey, L"AppsUseLightTheme",
                     RRF_RT_REG_DWORD, nullptr, &value, &size) != ERROR_SUCCESS) {
        return true;
    }
    return value != 0;
}

// Loads each role of the Windows Black set and puts it on the system cursor. A role
// whose file cannot be loaded keeps its current cursor. Caller must hold g_mutex.
void ApplyDarkSet(const std::wstring& suffix) {
    wchar_t windowsDir[MAX_PATH];
    UINT length = GetWindowsDirectoryW(windowsDir, ARRAYSIZE(windowsDir));
    if (length == 0 || length >= ARRAYSIZE(windowsDir)) {
        Wh_Log(L"GetWindowsDirectoryW failed (error %lu)", GetLastError());
        return;
    }

    const int size = GetSystemMetrics(SM_CXCURSOR);
    for (const CursorRole& role : kRoles) {
        std::wstring path = std::wstring(windowsDir) + L"\\Cursors\\" + role.baseName + suffix + L".cur";
        HCURSOR cursor = static_cast<HCURSOR>(
            LoadImageW(nullptr, path.c_str(), IMAGE_CURSOR, size, size, LR_LOADFROMFILE));
        if (!cursor) {
            Wh_Log(L"Cannot load %s (error %lu)", path.c_str(), GetLastError());
            continue;
        }

        // On success SetSystemCursor takes ownership of the handle. On failure we
        // still own it and must destroy it.
        if (!SetSystemCursor(cursor, role.systemId)) {
            Wh_Log(L"SetSystemCursor failed for %s (error %lu)", path.c_str(), GetLastError());
            DestroyCursor(cursor);
        }
    }
}

void ApplyCurrentTheme() {
    std::lock_guard<std::mutex> lock(g_mutex);

    if (IsLightTheme()) {
        // The scheme the user selected in Mouse settings.
        SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
    } else {
        ApplyDarkSet(g_settings.sizeSuffix);
    }
}

DWORD CurrentDelayMs() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_settings.delayMs;
}

// Arms the one-shot change notification on the Personalize key.
bool ArmNotification(HKEY key, HANDLE event) {
    if (RegNotifyChangeKeyValue(key, FALSE, REG_NOTIFY_CHANGE_LAST_SET, event, TRUE) !=
        ERROR_SUCCESS) {
        Wh_Log(L"RegNotifyChangeKeyValue failed");
        return false;
    }
    return true;
}

DWORD WINAPI WatchThreadProc(LPVOID) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kPersonalizeKey, 0, KEY_NOTIFY | KEY_QUERY_VALUE, &key) !=
        ERROR_SUCCESS) {
        Wh_Log(L"Cannot open the theme key");
        ApplyCurrentTheme();  // No watching, but the initial theme is still applied.
        return 1;
    }

    HANDLE changed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!changed) {
        Wh_Log(L"CreateEventW failed (error %lu)", GetLastError());
        RegCloseKey(key);
        ApplyCurrentTheme();
        return 1;
    }

    // The notification is one-shot. It is always armed BEFORE the theme is read, so
    // a change that lands while a pass is running leaves the event signaled and
    // causes one more pass. Arming after the read would lose that change and leave
    // the cursors on the old theme until the next switch. PowerToys Light Switch
    // writes SystemUsesLightTheme and AppsUseLightTheme one after the other, with
    // broadcasts of up to 5 s in between, so such a late write is common at boot.
    HANDLE handles[] = {changed, g_stopEvent};
    bool armed = ArmNotification(key, changed);

    // First pass, after arming: the initial theme and any change during it are covered.
    ApplyCurrentTheme();

    while (armed) {
        if (WaitForMultipleObjects(2, handles, FALSE, INFINITE) != WAIT_OBJECT_0) {
            break;  // Stop requested or wait failed.
        }

        // Re-arm first, then wait, then read the theme (inside ApplyCurrentTheme).
        if (!ArmNotification(key, changed)) {
            break;
        }

        // Wait so the cursor changes made by the theme itself finish first. A stop
        // request interrupts the wait.
        if (WaitForSingleObject(g_stopEvent, CurrentDelayMs()) == WAIT_OBJECT_0) {
            break;
        }
        ApplyCurrentTheme();
    }

    CloseHandle(changed);
    RegCloseKey(key);
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        ReadSettings();
    }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        Wh_Log(L"CreateEventW failed (error %lu)", GetLastError());
        return FALSE;
    }

    // The initial theme is applied by the watcher thread, after the change
    // notification is armed, so a change during the first pass is not lost.
    g_watchThread = CreateThread(nullptr, 0, WatchThreadProc, nullptr, 0, nullptr);
    if (!g_watchThread) {
        Wh_Log(L"CreateThread failed (error %lu)", GetLastError());
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        ReadSettings();
    }
    ApplyCurrentTheme();
}

void WhTool_ModUninit() {
    // The watcher must end before the DLL unloads, otherwise the tool process crashes.
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_watchThread) {
        WaitForSingleObject(g_watchThread, INFINITE);
        CloseHandle(g_watchThread);
        g_watchThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    // Reload the cursors from the registry scheme, which is the user's own choice.
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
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
