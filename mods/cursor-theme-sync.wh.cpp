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
and `Scheme Source` (the values it writes) from `HKCU\Control Panel\Cursors` in the mod's
local storage, which Windhawk removes with the mod. Other values of that key, such as the
pointer size, are never touched. The saved values are put back, and the saved copy is
deleted, when the theme turns light with an empty "Light cursor scheme" and when the mod is
disabled or removed. If the key holds something else than what the mod wrote, because you
picked another scheme in Mouse settings or a Windows theme with its own cursors was applied,
the mod keeps that choice and does not put the saved values back over it.

## Notes

- With an empty "Light cursor scheme", the scheme that was selected in Mouse settings
  before the mod changed it is the one the mod brings back in light mode. A scheme you pick
  in Mouse settings while the mod has the dark scheme selected is kept.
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
#include <sddl.h>
#include <shellapi.h>

#include <algorithm>
#include <cstdint>
#include <cstring>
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

// The values the mod writes: the cursor roles (the first kRoleCount names), the default
// value (the scheme name) and "Scheme Source". Only these are saved and restored. The
// other values of the key (pointer size, touch feedback, ...) belong to the user and are
// never touched.
constexpr size_t kRoleCount = ARRAYSIZE(kRoleNames);
constexpr PCWSTR kManagedNames[] = {
    L"Arrow",   L"Help",     L"AppStarting", L"Wait",     L"Crosshair", L"IBeam",
    L"NWPen",   L"No",       L"SizeNS",      L"SizeWE",   L"SizeNWSE",  L"SizeNESW",
    L"SizeAll", L"UpArrow",  L"Hand",        L"Pin",      L"Person",
    L"",  // The default value.
    L"Scheme Source",
};
static_assert(ARRAYSIZE(kManagedNames) == kRoleCount + 2, "the roles come first");

// The user's own values are saved in the mod's local storage, which Windhawk removes with
// the mod. The storage is shared by every user of the machine and each signed-in user
// runs a tool process of their own, so the names start with the user's SID.
std::wstring g_userSid;

bool InitUserSid() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    std::vector<BYTE> buffer(size);
    const bool read = size > 0 && GetTokenInformation(token, TokenUser, buffer.data(), size, &size);
    CloseHandle(token);
    if (!read) {
        return false;
    }

    PWSTR text = nullptr;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer.data())->User.Sid, &text)) {
        return false;
    }
    g_userSid = text;
    LocalFree(text);
    return true;
}

std::wstring StorageName(PCWSTR name) {
    return g_userSid + L"." + (*name ? name : L"(default)");
}

// Saved values are the registry type followed by the data. Type REG_NONE: the user had no
// such value.
// Portable Windhawk keeps binary values as hex in an INI file and reads back at most 16383 bytes.
constexpr size_t kMaxSavedBytes = 16 * 1024 - 1;
constexpr wchar_t kCompleteName[] = L"$complete";
constexpr wchar_t kWrittenName[] = L"$written";

const SavedValue* FindValue(const std::vector<SavedValue>& values, PCWSTR name) {
    for (const SavedValue& value : values) {
        if (_wcsicmp(value.name.c_str(), name) == 0) {
            return &value;
        }
    }
    return nullptr;
}

// The values the mod manages, from HKCU\Control Panel\Cursors.
bool ReadManagedValues(std::vector<SavedValue>& managed) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsKey, 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
        return false;
    }
    std::vector<SavedValue> all;
    const bool read = ReadValues(key, all);
    RegCloseKey(key);
    if (!read) {
        return false;
    }

    managed.clear();
    for (PCWSTR name : kManagedNames) {
        if (const SavedValue* value = FindValue(all, name)) {
            managed.push_back(*value);
        }
    }
    return true;
}

// A short fingerprint of the managed values. The mod stores the one of the values it wrote
// (kWrittenName); when the key holds something else later, the user or a Windows theme
// changed it, and the saved copy is no longer the user's current choice.
std::wstring Signature(const std::vector<SavedValue>& managed) {
    uint64_t hash = 14695981039346656037ull;
    auto mix = [&hash](const void* data, size_t size) {
        const BYTE* bytes = static_cast<const BYTE*>(data);
        for (size_t i = 0; i < size; i++) {
            hash ^= bytes[i];
            hash *= 1099511628211ull;
        }
    };
    for (PCWSTR name : kManagedNames) {
        const SavedValue* value = FindValue(managed, name);
        const uint32_t type = value ? value->type : REG_NONE;
        const uint32_t size = value ? static_cast<uint32_t>(value->data.size()) : 0;
        mix(&type, sizeof(type));
        mix(&size, sizeof(size));
        if (size) {
            mix(value->data.data(), size);
        }
    }

    wchar_t text[17];
    swprintf_s(text, L"%016llx", static_cast<unsigned long long>(hash));
    return text;
}

std::wstring WrittenSignature() {
    wchar_t text[32] = L"";
    Wh_GetStringValue(StorageName(kWrittenName).c_str(), text, ARRAYSIZE(text));
    return text;
}

bool BackupComplete() {
    return Wh_GetIntValue(StorageName(kCompleteName).c_str(), 0) == 1;
}

void ClearBackup() {
    for (PCWSTR name : kManagedNames) {
        Wh_DeleteValue(StorageName(name).c_str());
    }
    Wh_DeleteValue(StorageName(kCompleteName).c_str());
    Wh_DeleteValue(StorageName(kWrittenName).c_str());
}

// Saves the managed values. kCompleteName is set last: a copy without it was cut short
// before any change of the key, so it is made again. Returns false if saving failed.
bool SaveBackup(const std::vector<SavedValue>& managed) {
    ClearBackup();
    for (PCWSTR name : kManagedNames) {
        const SavedValue* value = FindValue(managed, name);
        std::vector<BYTE> blob(sizeof(DWORD) + (value ? value->data.size() : 0));
        const DWORD type = value ? value->type : REG_NONE;
        memcpy(blob.data(), &type, sizeof(type));
        if (value && !value->data.empty()) {
            memcpy(blob.data() + sizeof(type), value->data.data(), value->data.size());
        }
        if (blob.size() > kMaxSavedBytes ||
            !Wh_SetBinaryValue(StorageName(name).c_str(), blob.data(), blob.size())) {
            Wh_Log(L"Cannot save the value \"%s\"", name);
            ClearBackup();
            return false;
        }
    }
    return Wh_SetIntValue(StorageName(kCompleteName).c_str(), 1) != FALSE;
}

// Makes sure the user's own values are saved before the mod changes the key. A complete
// copy is kept while the key still holds what the mod wrote: after a restart in dark mode
// the current values are the mod's own and must not replace it. If the key holds something
// else, the user or a Windows theme changed it since, and the current values are saved
// as the new copy.
bool EnsureBackup(const std::vector<SavedValue>& current) {
    if (BackupComplete()) {
        if (Signature(current) == WrittenSignature()) {
            return true;
        }
        Wh_Log(L"The cursor values were changed since the mod wrote them; saving them as the user's own");
    }
    return SaveBackup(current);
}

// Writes the saved values back to the key. Returns false if one could not be restored.
bool WriteBackupToRegistry() {
    HKEY cursors = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsKey, 0, KEY_SET_VALUE, &cursors) != ERROR_SUCCESS) {
        return false;
    }

    bool ok = true;
    std::vector<BYTE> blob(kMaxSavedBytes);
    for (PCWSTR name : kManagedNames) {
        const size_t size = Wh_GetBinaryValue(StorageName(name).c_str(), blob.data(), blob.size());
        if (size < sizeof(DWORD)) {
            ok = false;
            continue;
        }

        DWORD type = REG_NONE;
        memcpy(&type, blob.data(), sizeof(type));
        if (type == REG_NONE) {
            RegDeleteValueW(cursors, name);  // The user had no such value.
        } else {
            ok = SetValue(cursors, name, type, blob.data() + sizeof(type),
                          static_cast<DWORD>(size - sizeof(type))) && ok;
        }
    }
    RegCloseKey(cursors);
    return ok;
}

// Puts the user's own values back, deletes the saved copy and reloads the cursors. If the
// key no longer holds what the mod wrote, the user or a Windows theme changed it since;
// those values are kept and the saved copy is dropped (unless force is set, which is for
// undoing a write that failed halfway). Without a saved copy the cursors are only
// reloaded: they are the user's own.
void RestoreOriginal(bool force = false) {
    if (BackupComplete()) {
        std::vector<SavedValue> current;
        if (!ReadManagedValues(current)) {
            Wh_Log(L"Cannot read the cursor values; the saved copy is kept");
        } else if (!force && Signature(current) != WrittenSignature()) {
            Wh_Log(L"The cursor values were changed since the mod wrote them; keeping them");
            ClearBackup();
        } else if (WriteBackupToRegistry()) {
            ClearBackup();
        } else {
            Wh_Log(L"Cannot restore the saved cursor values; the saved copy is kept");
            // The key now holds a mix. Treat it as the mod's own, so the next pass retries the
            // restore instead of taking the mix for a newer choice of the user.
            std::vector<SavedValue> mixed;
            if (ReadManagedValues(mixed)) {
                Wh_SetStringValue(StorageName(kWrittenName).c_str(), Signature(mixed).c_str());
            }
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

    std::vector<SavedValue> current;
    if (!ReadManagedValues(current) || !EnsureBackup(current)) {
        Wh_Log(L"Cursors not changed: the current values could not be saved");
        return;
    }

    HKEY cursors = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsKey, 0, KEY_SET_VALUE, &cursors) != ERROR_SUCCESS) {
        Wh_Log(L"Cannot open the cursor key for writing");
        return;
    }

    bool ok = true;
    for (size_t i = 0; i < kRoleCount; i++) {
        // A role the scheme does not list is empty, which shows the Windows default cursor.
        const std::wstring path = i < scheme.paths.size() ? scheme.paths[i] : std::wstring();
        ok = SetValue(cursors, kRoleNames[i], REG_EXPAND_SZ, reinterpret_cast<const BYTE*>(path.c_str()),
                      static_cast<DWORD>((path.size() + 1) * sizeof(wchar_t))) && ok;
    }
    ok = SetValue(cursors, L"", REG_SZ, reinterpret_cast<const BYTE*>(scheme.name.c_str()),
                  static_cast<DWORD>((scheme.name.size() + 1) * sizeof(wchar_t))) && ok;
    ok = SetValue(cursors, L"Scheme Source", REG_DWORD, reinterpret_cast<const BYTE*>(&scheme.source),
                  sizeof(scheme.source)) && ok;
    RegCloseKey(cursors);

    // Remember what the key holds now, to tell later whether something else changed it.
    std::vector<SavedValue> written;
    ok = ok && ReadManagedValues(written) &&
         Wh_SetStringValue(StorageName(kWrittenName).c_str(), Signature(written).c_str());
    if (!ok) {
        // Do not leave a mix of both schemes.
        Wh_Log(L"Cannot write the scheme; bringing back the user's own cursors");
        RestoreOriginal(true);
        return;
    }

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
    if (!InitUserSid()) {
        Wh_Log(L"Cannot read the user's SID (error %lu)", GetLastError());
        return FALSE;
    }

    // Values that version 0.5.1 wrote to the mod storage.
    Wh_DeleteValue(L"lastStart");
    Wh_DeleteValue(L"lastRepair");
    Wh_DeleteValue(L"repairCount");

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
