// ==WindhawkMod==
// @id              cursor-theme-sync
// @name            Cursor Theme Sync
// @description     Switches the cursor scheme to a dark one, and back to your own, when the Windows app theme changes
// @version         0.6.0
// @author          Anqarium
// @github          https://github.com/Anqarium
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Cursor Theme Sync

Changes the cursor scheme with the Windows app theme:

- Dark: the cursor scheme named in the "Dark cursor scheme" setting.
  The default is the built-in "Windows Black" scheme.
- Light: the cursor scheme named in the "Light cursor scheme" setting. If that setting is
  empty (the default), your own cursor scheme, the one that was selected in Windows Mouse
  settings before the mod changed it.

## Choosing your own cursors

Any cursor scheme that is installed in Windows can be used, for dark and for light. Install the cursor set the
usual way (right click on its `.inf` > Install, or add it in Mouse settings > Pointers),
then type the scheme name into the "Dark cursor scheme" or "Light cursor
scheme" setting, for example `Windows 11 Fluent Cursors v3 Dark`. Installed schemes go by
the name shown in the "Scheme" list of the Mouse settings (Control Panel > Mouse > Pointers).
Built-in schemes go by their registry names, not by the names the list shows: type
`Windows Black`, not `Windows Black (system scheme)`, and `Windows Aero` for the Windows
default scheme (shown as "Windows Default (system scheme)"). The registry names are the
value names under `HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Control Panel\Cursors\Schemes`;
a trailing ` (system scheme)` is ignored. The mod reads the file paths of that scheme
from the registry (`HKCU` first, then `HKLM`, under
`...\Control Panel\Cursors\Schemes`), so the files do not have to be renamed. You do not
have to select the scheme in Mouse settings; the mod selects it for you.

If the scheme is not found, the mod writes the reason to its log and brings back your own
cursor scheme. A scheme entry that is empty (for example the hand cursor of "Windows
Black") shows the Windows default cursor for that role. The pin (location select) and
person (person select) cursors are changed too.

## How it works

The theme is read from `HKCU\...\Themes\Personalize\AppsUseLightTheme` and watched
for changes. The Windows color scheme is not changed.

To change the cursors the mod does what the Mouse settings window does: it writes the
scheme to `HKCU\Control Panel\Cursors` and asks Windows to reload the cursors
(`SPI_SETCURSORS`). So the Mouse settings window shows the scheme the mod selected, and
anything that reloads the cursors later (another mod, a program, Windows at sign-in) loads
the same scheme and does not undo the mod.

Before the first change the mod saves your own values of the cursor roles, the scheme name
and `Scheme Source` (the values it writes) from `HKCU\Control Panel\Cursors` in its own key,
`HKCU\Software\cursor-theme-sync\Original`. Other values of that key, such as the pointer
size, are never touched. The saved values are put back, and the saved copy is deleted, when
the theme turns light with an empty "Light cursor scheme" and when the mod is disabled or
removed.

## Notes

- With an empty "Light cursor scheme", choose your own scheme in Mouse settings while the
  theme is light. A scheme you pick in Mouse settings while the theme is dark is replaced by
  the saved one when the theme turns light.
- If the mod or Windows stops while the theme is dark, the dark scheme stays selected until
  the mod runs again and the theme is light, or until you pick a scheme in Mouse settings.
- Other mods that replace the system cursors (for example mouse-cursor-themes or
  language-cursor) override each other with this mod when they run at the same time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- darkScheme: Windows Black
  $name: Dark cursor scheme
  $description: Name of an installed cursor scheme (for example "Windows 11 Fluent Cursors v3 Dark"). Built-in schemes go by their registry names, without "(system scheme)" (for example "Windows Black (large)" or "Windows Aero")
- lightScheme: ""
  $name: Light cursor scheme
  $description: Name of an installed cursor scheme for light mode. Built-in schemes go by their registry names, without "(system scheme)" (for example "Windows Aero" for the Windows default). Empty (default) brings back your own scheme, the one that was selected in Mouse settings before the mod changed it
- delayMs: 400
  $name: Delay after a theme change (ms)
  $description: Waits before applying, so the change made by the theme itself does not override the cursors
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <mutex>
#include <string>
#include <vector>

namespace {

// The value names of the cursor roles under HKCU\Control Panel\Cursors, in the order of
// the paths in a cursor scheme value under ...\\Control Panel\\Cursors\\Schemes.
constexpr PCWSTR kRoleNames[] = {
    L"Arrow",   L"Help",     L"AppStarting", L"Wait",     L"Crosshair", L"IBeam",
    L"NWPen",   L"No",       L"SizeNS",      L"SizeWE",   L"SizeNWSE",  L"SizeNESW",
    L"SizeAll", L"UpArrow",  L"Hand",        L"Pin",      L"Person",
};

constexpr wchar_t kPersonalizeKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
constexpr wchar_t kCursorsKey[] = L"Control Panel\\Cursors";
constexpr wchar_t kUserSchemesKey[] = L"Control Panel\\Cursors\\Schemes";
constexpr wchar_t kMachineSchemesKey[] = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Control Panel\\Cursors\\Schemes";

// The copy of the user's own cursor values. It is complete only once kBackupComplete exists.
constexpr wchar_t kBackupParentKey[] = L"Software\\cursor-theme-sync";
constexpr wchar_t kBackupKey[] = L"Software\\cursor-theme-sync\\Original";
constexpr wchar_t kBackupComplete[] = L"(complete)";

// "Scheme Source" value: 1 for a scheme installed for the user, 2 for a system scheme.
constexpr DWORD kSourceUser = 1;
constexpr DWORD kSourceSystem = 2;

struct Settings {
    std::wstring darkScheme = L"Windows Black";
    std::wstring lightScheme;  // Empty: the user's own scheme.
    DWORD delayMs = 400;
};

struct Scheme {
    std::wstring name;
    std::vector<std::wstring> paths;  // Not expanded: they are written as REG_EXPAND_SZ.
    DWORD source = kSourceUser;
};

struct SavedValue {
    std::wstring name;
    DWORD type = REG_NONE;
    std::vector<BYTE> data;
};

// Guards g_settings and every change of the cursor registry values.
std::mutex g_mutex;
Settings g_settings;
HANDLE g_stopEvent = nullptr;
HANDLE g_watchThread = nullptr;

// Caller must hold g_mutex.
void ReadSettings() {
    g_settings.darkScheme = WindhawkUtils::StringSetting::make(L"darkScheme").get();
    g_settings.lightScheme = WindhawkUtils::StringSetting::make(L"lightScheme").get();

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

// Asks Windows to reload the cursors from HKCU\Control Panel\Cursors.
void ReloadCursors() {
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
}

// Reads the paths of a cursor scheme: the comma separated value named after the scheme,
// in HKCU first (user installed schemes), then in HKLM (built-in schemes). A trailing
// " (system scheme)", which Mouse settings adds to built-in schemes, is ignored. Returns
// false if the scheme is not found.
bool ReadScheme(std::wstring name, Scheme& scheme) {
    constexpr wchar_t kSystemSuffix[] = L" (system scheme)";
    const size_t suffixLength = ARRAYSIZE(kSystemSuffix) - 1;
    if (name.size() > suffixLength && name.compare(name.size() - suffixLength, suffixLength, kSystemSuffix) == 0) {
        name.resize(name.size() - suffixLength);
    }

    struct Source {
        HKEY root;
        PCWSTR subKey;
        DWORD source;
    };
    const Source sources[] = {{HKEY_CURRENT_USER, kUserSchemesKey, kSourceUser},
                              {HKEY_LOCAL_MACHINE, kMachineSchemesKey, kSourceSystem}};

    constexpr DWORD kFlags = RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND;
    for (const Source& source : sources) {
        DWORD bytes = 0;
        if (RegGetValueW(source.root, source.subKey, name.c_str(), kFlags, nullptr, nullptr, &bytes) !=
            ERROR_SUCCESS) {
            continue;
        }

        std::wstring data(bytes / sizeof(wchar_t) + 1, L'\0');
        if (RegGetValueW(source.root, source.subKey, name.c_str(), kFlags, nullptr, data.data(), &bytes) !=
            ERROR_SUCCESS) {
            continue;
        }
        data.resize(wcslen(data.c_str()));

        scheme.name = name;
        scheme.source = source.source;
        scheme.paths.clear();
        size_t start = 0;
        while (start <= data.size()) {
            size_t comma = data.find(L',', start);
            if (comma == std::wstring::npos) {
                comma = data.size();
            }
            scheme.paths.push_back(data.substr(start, comma - start));
            start = comma + 1;
        }
        return true;
    }
    return false;
}

// Reads every value of a key with its type. Returns false if that fails.
bool ReadValues(HKEY key, std::vector<SavedValue>& values) {
    DWORD count = 0;
    DWORD maxNameLength = 0;
    DWORD maxDataSize = 0;
    if (RegQueryInfoKeyW(key, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &count,
                         &maxNameLength, &maxDataSize, nullptr, nullptr) != ERROR_SUCCESS) {
        return false;
    }

    values.clear();
    std::wstring name(maxNameLength + 1, L'\0');
    std::vector<BYTE> data(maxDataSize + 1);
    for (DWORD i = 0; i < count; i++) {
        DWORD nameLength = static_cast<DWORD>(name.size());
        DWORD size = static_cast<DWORD>(data.size());
        SavedValue value;
        if (RegEnumValueW(key, i, name.data(), &nameLength, nullptr, &value.type, data.data(), &size) !=
            ERROR_SUCCESS) {
            return false;
        }
        value.name.assign(name.c_str(), nameLength);
        value.data.assign(data.begin(), data.begin() + size);
        values.push_back(std::move(value));
    }
    return true;
}

bool SetValue(HKEY key, const std::wstring& name, DWORD type, const BYTE* data, DWORD size) {
    const LONG error = RegSetValueExW(key, name.c_str(), 0, type, data, size);
    if (error != ERROR_SUCCESS) {
        Wh_Log(L"Cannot write the value \"%s\" (error %ld)", name.c_str(), error);
        return false;
    }
    return true;
}

// The values the mod writes: the role values, the default value (the scheme name) and
// "Scheme Source". Only these are saved and restored. The other values of the key (pointer
// size, touch feedback, ...) belong to the user and are never touched.
bool IsManagedValue(const std::wstring& name) {
    if (name.empty() || _wcsicmp(name.c_str(), L"Scheme Source") == 0) {
        return true;
    }
    return std::any_of(std::begin(kRoleNames), std::end(kRoleNames),
                       [&](PCWSTR role) { return _wcsicmp(role, name.c_str()) == 0; });
}

bool BackupExists() {
    return RegGetValueW(HKEY_CURRENT_USER, kBackupKey, kBackupComplete, RRF_RT_REG_DWORD, nullptr,
                        nullptr, nullptr) == ERROR_SUCCESS;
}

// Saves the user's own cursor values before the first change. An existing complete copy is
// kept: after a restart in dark mode the current values are the mod's own and must not
// replace it. A copy without kBackupComplete was cut short before any change, so it is
// made again. Returns false if the values could not be saved.
bool EnsureBackup() {
    if (BackupExists()) {
        return true;
    }
    RegDeleteTreeW(HKEY_CURRENT_USER, kBackupKey);

    HKEY cursors = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsKey, 0, KEY_QUERY_VALUE, &cursors) != ERROR_SUCCESS) {
        Wh_Log(L"Cannot open the cursor key");
        return false;
    }
    std::vector<SavedValue> values;
    const bool read = ReadValues(cursors, values);
    RegCloseKey(cursors);
    if (!read) {
        Wh_Log(L"Cannot read the cursor values");
        return false;
    }
    values.erase(std::remove_if(values.begin(), values.end(),
                                [](const SavedValue& value) { return !IsManagedValue(value.name); }),
                 values.end());

    HKEY backup = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kBackupKey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &backup,
                        nullptr) != ERROR_SUCCESS) {
        Wh_Log(L"Cannot create the backup key");
        return false;
    }
    bool ok = true;
    for (const SavedValue& value : values) {
        ok = SetValue(backup, value.name, value.type, value.data.data(),
                      static_cast<DWORD>(value.data.size())) && ok;
    }
    const DWORD one = 1;
    ok = ok && SetValue(backup, kBackupComplete, REG_DWORD, reinterpret_cast<const BYTE*>(&one), sizeof(one));
    RegCloseKey(backup);
    if (!ok) {
        RegDeleteTreeW(HKEY_CURRENT_USER, kBackupKey);
    }
    return ok;
}

// Puts the user's own values of the scheme back (see IsManagedValue), deletes the saved copy and reloads the cursors.
// Without a saved copy the cursors are only reloaded: they are the user's own.
void RestoreOriginal() {
    if (BackupExists()) {
        HKEY backup = nullptr;
        HKEY cursors = nullptr;
        std::vector<SavedValue> saved;
        std::vector<SavedValue> current;
        bool restored = false;

        if (RegOpenKeyExW(HKEY_CURRENT_USER, kBackupKey, 0, KEY_QUERY_VALUE, &backup) == ERROR_SUCCESS) {
            const bool readSaved = ReadValues(backup, saved);
            RegCloseKey(backup);

            if (readSaved && RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsKey, 0,
                                           KEY_QUERY_VALUE | KEY_SET_VALUE, &cursors) == ERROR_SUCCESS) {
                restored = true;
                for (const SavedValue& value : saved) {
                    if (_wcsicmp(value.name.c_str(), kBackupComplete) == 0) {
                        continue;
                    }
                    restored = SetValue(cursors, value.name, value.type, value.data.data(),
                                        static_cast<DWORD>(value.data.size())) && restored;
                }

                // Values the mod wrote that the user's own set did not have.
                if (ReadValues(cursors, current)) {
                    for (const SavedValue& value : current) {
                        if (!IsManagedValue(value.name)) {
                            continue;
                        }
                        const bool known = std::any_of(saved.begin(), saved.end(), [&](const SavedValue& s) {
                            return _wcsicmp(s.name.c_str(), value.name.c_str()) == 0;
                        });
                        if (!known) {
                            RegDeleteValueW(cursors, value.name.c_str());
                        }
                    }
                }
                RegCloseKey(cursors);
            }
        }

        if (restored) {
            RegDeleteKeyW(HKEY_CURRENT_USER, kBackupKey);
            RegDeleteKeyW(HKEY_CURRENT_USER, kBackupParentKey);  // Fails if not empty: fine.
        } else {
            Wh_Log(L"Cannot restore the saved cursor values; the copy is kept");
        }
    }
    ReloadCursors();
}

// Selects the scheme the way Mouse settings does: its paths go to the role values, its
// name and source to the default value and "Scheme Source". A scheme that is not found, or
// values that cannot be saved or written, leave the user's own cursors. Caller must hold
// g_mutex.
void ApplyScheme(const std::wstring& schemeName) {
    Scheme scheme;
    if (!ReadScheme(schemeName, scheme)) {
        Wh_Log(L"Cursor scheme \"%s\" not found", schemeName.c_str());
        RestoreOriginal();
        return;
    }
    if (!EnsureBackup()) {
        Wh_Log(L"Cursors not changed: the current values could not be saved");
        return;
    }

    HKEY cursors = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsKey, 0, KEY_SET_VALUE, &cursors) != ERROR_SUCCESS) {
        Wh_Log(L"Cannot open the cursor key for writing");
        return;
    }

    for (size_t i = 0; i < ARRAYSIZE(kRoleNames); i++) {
        // A role the scheme does not list is empty, which shows the Windows default cursor.
        const std::wstring path = i < scheme.paths.size() ? scheme.paths[i] : std::wstring();
        SetValue(cursors, kRoleNames[i], REG_EXPAND_SZ, reinterpret_cast<const BYTE*>(path.c_str()),
                 static_cast<DWORD>((path.size() + 1) * sizeof(wchar_t)));
    }
    SetValue(cursors, L"", REG_SZ, reinterpret_cast<const BYTE*>(scheme.name.c_str()),
             static_cast<DWORD>((scheme.name.size() + 1) * sizeof(wchar_t)));
    SetValue(cursors, L"Scheme Source", REG_DWORD, reinterpret_cast<const BYTE*>(&scheme.source),
             sizeof(scheme.source));
    RegCloseKey(cursors);

    ReloadCursors();
}

// Caller must hold g_mutex.
void ApplyCurrentThemeLocked() {
    if (!IsLightTheme()) {
        ApplyScheme(g_settings.darkScheme);
    } else if (g_settings.lightScheme.empty()) {
        RestoreOriginal();
    } else {
        ApplyScheme(g_settings.lightScheme);
    }
}

void ApplyCurrentTheme() {
    std::lock_guard<std::mutex> lock(g_mutex);
    ApplyCurrentThemeLocked();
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

    // Bring back the user's own cursor scheme.
    std::lock_guard<std::mutex> lock(g_mutex);
    RestoreOriginal();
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
