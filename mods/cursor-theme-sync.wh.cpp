// ==WindhawkMod==
// @id              cursor-theme-sync
// @name            Cursor Theme Sync
// @description     Switches the system cursors to the dark or the original light set when the Windows app theme changes
// @version         0.1.3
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

- Dark: the cursor files from the dark cursor folder.
- Light: the cursor scheme selected in Windows Mouse settings (the default), or the
  cursor files from the light cursor folder if one is set.

The theme is read from `HKCU\...\Themes\Personalize\AppsUseLightTheme` and watched
for changes. The Windows color scheme is not changed and nothing is written to the
registry. When the mod is disabled, the cursors are reloaded from the registry
scheme (`SPI_SETCURSORS`).

## Dark cursor set

Windows has no dark cursors, so the dark set has to be installed first. The default
folder `%SystemRoot%\Cursors\Aero-Dark` is created by
[windows-aero-inverted-cursors](https://github.com/Anqarium/windows-aero-inverted-cursors).
Follow the steps in its README: build the set from the original Windows cursors, then
install the package with a right click on `install.inf` > Install. Installing copies the
files into `%SystemRoot%\Cursors` and needs administrator rights. You do not have to
select the dark scheme in Mouse settings; the mod loads the files itself. Keep a light
scheme selected there, because that is what the mod shows in light mode.

If the folder or a file is missing, the dark theme changes nothing for that cursor and
the reason is written to the mod log.

To use another dark set, set the dark cursor folder to the folder of that set. The mod
only loads these file names (with the optional `_l` / `_xl` size suffix):

`aero_arrow.cur`, `aero_helpsel.cur`, `aero_working.ani`, `aero_busy.ani`,
`aero_pen.cur`, `aero_unavail.cur`, `aero_ns.cur`, `aero_ew.cur`, `aero_nwse.cur`,
`aero_nesw.cur`, `aero_move.cur`, `aero_up.cur`, `aero_link.cur`

Files of another set have to be renamed to these names.

## Light cursors

By default, light mode reloads the scheme chosen in Mouse settings, so a scheme you
picked yourself is kept. To use cursor files from a folder instead, for example
`%SystemRoot%\Cursors` for the standard Aero files, set the light cursor folder.

## Other mods

Other mods that replace the system cursors (for example mouse-cursor-themes,
language-cursor or cursor-auto-hide) override each other with this mod when they run
at the same time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- darkFolder: "%SystemRoot%\\Cursors\\Aero-Dark"
  $name: Dark cursor folder
  $description: Folder with the dark cursor files. The default exists only after the windows-aero-inverted-cursors set is installed (needs administrator rights), see the mod description
- lightFolder: ""
  $name: Light cursor folder
  $description: Folder with the light cursor files. Empty (default) reloads the cursor scheme selected in Mouse settings
- sizeSuffix: ""
  $name: Size suffix
  $description: Added to the cursor file names. Empty for the normal size, "_l" or "_xl" for the larger sets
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
    LPCWSTR baseName;  // File name without size suffix and extension.
    LPCWSTR extension;
    DWORD systemId;
};

// System cursor ids are the OCR_* values from winuser.h, written as numbers because
// windows.h is already included by windhawk_api.h before this file, so OEMRESOURCE
// cannot be defined here. Order follows the scheme of the dark set. Crosshair and
// IBeam are empty in the Aero scheme, so they are not listed. Pin and Person have
// no system cursor id, so they are not applied.
constexpr CursorRole kRoles[] = {
    {L"aero_arrow", L".cur", 32512},     // OCR_NORMAL
    {L"aero_helpsel", L".cur", 32651},   // OCR_HELP (not in this SDK; IDC_HELP value)
    {L"aero_working", L".ani", 32650},   // OCR_APPSTARTING
    {L"aero_busy", L".ani", 32514},      // OCR_WAIT
    {L"aero_pen", L".cur", 32631},       // NWPen (not in this SDK; cursor-auto-hide passes the same id)
    {L"aero_unavail", L".cur", 32648},   // OCR_NO
    {L"aero_ns", L".cur", 32645},        // OCR_SIZENS
    {L"aero_ew", L".cur", 32644},        // OCR_SIZEWE
    {L"aero_nwse", L".cur", 32642},      // OCR_SIZENWSE
    {L"aero_nesw", L".cur", 32643},      // OCR_SIZENESW
    {L"aero_move", L".cur", 32646},      // OCR_SIZEALL
    {L"aero_up", L".cur", 32516},        // OCR_UP
    {L"aero_link", L".cur", 32649},      // OCR_HAND
};

constexpr wchar_t kPersonalizeKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

struct Settings {
    std::wstring darkFolder;
    std::wstring lightFolder;
    std::wstring sizeSuffix;
    DWORD delayMs = 400;
};

// Guards g_settings and every cursor change.
std::mutex g_mutex;
Settings g_settings;
HANDLE g_stopEvent = nullptr;
HANDLE g_watchThread = nullptr;

std::wstring ReadExpandedStringSetting(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring value = raw;
    Wh_FreeStringSetting(raw);

    wchar_t expanded[MAX_PATH * 4];
    DWORD length = ExpandEnvironmentStringsW(value.c_str(), expanded, ARRAYSIZE(expanded));
    if (length == 0 || length > ARRAYSIZE(expanded)) {
        return value;
    }
    return expanded;
}

// Caller must hold g_mutex.
void ReadSettings() {
    g_settings.darkFolder = ReadExpandedStringSetting(L"darkFolder");
    g_settings.lightFolder = ReadExpandedStringSetting(L"lightFolder");
    g_settings.sizeSuffix = ReadExpandedStringSetting(L"sizeSuffix");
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

// Loads each role from the folder and puts it on the system cursor. A role whose
// file cannot be loaded keeps its current cursor. Returns false if any role failed.
// Caller must hold g_mutex.
bool ApplyFolder(const std::wstring& folder, const std::wstring& suffix) {
    const int size = GetSystemMetrics(SM_CXCURSOR);
    bool allOk = true;

    for (const CursorRole& role : kRoles) {
        std::wstring path = folder + L"\\" + role.baseName + suffix + role.extension;
        HCURSOR cursor = static_cast<HCURSOR>(
            LoadImageW(nullptr, path.c_str(), IMAGE_CURSOR, size, size, LR_LOADFROMFILE));
        if (!cursor) {
            Wh_Log(L"Cannot load %s (error %lu)", path.c_str(), GetLastError());
            allOk = false;
            continue;
        }

        // On success SetSystemCursor takes ownership of the handle. On failure we
        // still own it and must destroy it.
        if (!SetSystemCursor(cursor, role.systemId)) {
            Wh_Log(L"SetSystemCursor failed for %s (error %lu)", path.c_str(), GetLastError());
            DestroyCursor(cursor);
            allOk = false;
        }
    }
    return allOk;
}

void ApplyCurrentTheme() {
    std::lock_guard<std::mutex> lock(g_mutex);

    if (IsLightTheme()) {
        if (g_settings.lightFolder.empty()) {
            // The default: the scheme the user selected in Mouse settings.
            SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
        } else if (!ApplyFolder(g_settings.lightFolder, g_settings.sizeSuffix)) {
            // Light files are incomplete. Fall back to the scheme stored in the registry.
            Wh_Log(L"Light set is incomplete; reloading the registry scheme");
            SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
        }
    } else {
        ApplyFolder(g_settings.darkFolder, g_settings.sizeSuffix);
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
