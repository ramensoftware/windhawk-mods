// ==WindhawkMod==
// @id              cursor-theme-sync
// @name            Cursor Theme Sync
// @description     Switches the system cursors to the dark or the original light set when the Windows app theme changes
// @version         0.5.1
// @author          Anqarium
// @github          https://github.com/Anqarium
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -lgdi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Cursor Theme Sync

Changes the system cursors with the Windows app theme:

- Dark: the cursors of the cursor scheme named in the "Dark cursor scheme" setting.
  The default is the built-in "Windows Black" scheme.
- Light: the cursor scheme named in the "Light cursor scheme" setting. If that setting is
  empty (the default), the cursor scheme selected in Windows Mouse settings.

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
have to select the scheme in Mouse settings; the mod loads the files itself.

The mod first reloads the scheme selected in Mouse settings and puts the named scheme on
top of it. If the scheme is not found, or a cursor file of it is missing, that cursor shows
the one of the scheme selected in Mouse settings and the reason is written to the mod log.
The same holds for a scheme entry that is empty (for example the hand cursor of
"Windows Black"). The pin (location select) and person
(person select) cursors are changed too.

## How it works

The theme is read from `HKCU\...\Themes\Personalize\AppsUseLightTheme` and watched
for changes. The Windows color scheme is not changed and nothing is written to the
registry. The cursors are replaced in memory only; in light mode, and when the mod is
disabled, they are reloaded from the registry scheme (`SPI_SETCURSORS`).

Something else can replace the cursors after the mod set them. When you sign in, Windows
loads the registry scheme at about the same moment the mod starts, and no theme change
follows if the theme did not change. For about four minutes after every pass the mod
checks that its cursors are still on the system and applies the theme again if they are
not. The mod notes `lastStart`, `lastRepair` and `repairCount` in its own storage.

## Notes

- With an empty "Light cursor scheme", keep a light scheme (for example "Windows Default")
  selected in Mouse settings. That scheme is what the mod shows in light mode. If a dark
  scheme is selected there, light mode shows it too.
- Other mods that replace the system cursors (for example mouse-cursor-themes,
  language-cursor or cursor-auto-hide) override each other with this mod when they run
  at the same time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- darkScheme: Windows Black
  $name: Dark cursor scheme
  $description: Name of an installed cursor scheme (for example "Windows 11 Fluent Cursors v3 Dark"). Built-in schemes go by their registry names, without "(system scheme)" (for example "Windows Black (large)" or "Windows Aero")
- lightScheme: ""
  $name: Light cursor scheme
  $description: Name of an installed cursor scheme for light mode. Built-in schemes go by their registry names, without "(system scheme)" (for example "Windows Aero" for the Windows default). Empty (default) reloads the scheme selected in Mouse settings
- delayMs: 400
  $name: Delay after a theme change (ms)
  $description: Waits before applying, so the change made by the theme itself does not override the cursors
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <cstdlib>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

namespace {

// System cursor ids are the OCR_* values from winuser.h, written as numbers because
// windows.h is already included by windhawk_api.h before this file, so OEMRESOURCE
// cannot be defined here. The order is the order of the paths in a cursor scheme value
// under ...\\Control Panel\\Cursors\\Schemes: Arrow, Help, AppStarting, Wait, Crosshair,
// IBeam, NWPen, No, SizeNS, SizeWE, SizeNWSE, SizeNESW, SizeAll, UpArrow, Hand, Pin,
// Person.
constexpr DWORD kRoleIds[] = {
    32512,  // OCR_NORMAL
    32651,  // OCR_HELP (not in this SDK; IDC_HELP value)
    32650,  // OCR_APPSTARTING
    32514,  // OCR_WAIT
    32515,  // OCR_CROSS
    32513,  // OCR_IBEAM
    32631,  // NWPen (not in this SDK; cursor-auto-hide passes the same id)
    32648,  // OCR_NO
    32645,  // OCR_SIZENS
    32644,  // OCR_SIZEWE
    32642,  // OCR_SIZENWSE
    32643,  // OCR_SIZENESW
    32646,  // OCR_SIZEALL
    32516,  // OCR_UP
    32649,  // OCR_HAND
    32671,  // IDC_PIN (Location Select)
    32672,  // IDC_PERSON (Person Select)
};

constexpr wchar_t kPersonalizeKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
constexpr wchar_t kUserSchemesKey[] = L"Control Panel\\Cursors\\Schemes";
constexpr wchar_t kMachineSchemesKey[] = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Control Panel\\Cursors\\Schemes";

struct Settings {
    std::wstring darkScheme = L"Windows Black";
    std::wstring lightScheme;  // Empty: the scheme selected in Mouse settings.
    DWORD delayMs = 400;
};

// The pixels of a cursor (color and mask bitmaps as 32-bit rows), used to compare what
// the mod put on a system cursor with what the system shows later.
using CursorImage = std::vector<BYTE>;

struct ExpectedCursor {
    DWORD systemId;
    CursorImage image;
};

// After a pass the mod checks that its cursors are still there, because something else
// can replace them: while signing in, Windows loads the registry scheme at about the
// same moment the mod makes its first and only pass, since no theme change follows
// when the theme did not change. The wait before each check doubles.
constexpr DWORD kVerifyDelaysMs[] = {1000, 2000, 4000, 8000, 16000, 32000, 64000, 128000};

// Guards g_settings, g_expected, g_applyIncomplete and every cursor change.
std::mutex g_mutex;
Settings g_settings;
// What the last pass put on the system cursors, and whether a cursor could not be set.
std::vector<ExpectedCursor> g_expected;
bool g_applyIncomplete = false;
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

// Reads the paths of a cursor scheme: the comma separated value named after the scheme,
// in HKCU first (user installed schemes), then in HKLM (built-in schemes). Environment
// variables in each path are expanded. A trailing " (system scheme)", which Mouse
// settings adds to built-in schemes, is ignored. Returns false if the scheme is not found.
bool ReadSchemePaths(std::wstring name, std::vector<std::wstring>& paths) {
    constexpr wchar_t kSystemSuffix[] = L" (system scheme)";
    const size_t suffixLength = ARRAYSIZE(kSystemSuffix) - 1;
    if (name.size() > suffixLength && name.compare(name.size() - suffixLength, suffixLength, kSystemSuffix) == 0) {
        name.resize(name.size() - suffixLength);
    }

    struct Source {
        HKEY root;
        PCWSTR subKey;
    };
    const Source sources[] = {{HKEY_CURRENT_USER, kUserSchemesKey}, {HKEY_LOCAL_MACHINE, kMachineSchemesKey}};

    for (const Source& source : sources) {
        DWORD bytes = 0;
        if (RegGetValueW(source.root, source.subKey, name.c_str(),
                         RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, nullptr, &bytes) != ERROR_SUCCESS) {
            continue;
        }

        std::wstring data(bytes / sizeof(wchar_t) + 1, L'\0');
        if (RegGetValueW(source.root, source.subKey, name.c_str(),
                         RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, data.data(), &bytes) != ERROR_SUCCESS) {
            continue;
        }
        data.resize(wcslen(data.c_str()));

        paths.clear();
        size_t start = 0;
        while (start <= data.size()) {
            size_t comma = data.find(L',', start);
            if (comma == std::wstring::npos) {
                comma = data.size();
            }
            std::wstring path = data.substr(start, comma - start);
            wchar_t expanded[MAX_PATH * 2];
            DWORD length = ExpandEnvironmentStringsW(path.c_str(), expanded, ARRAYSIZE(expanded));
            if (length > 0 && length <= ARRAYSIZE(expanded)) {
                path = expanded;
            }
            paths.push_back(path);
            start = comma + 1;
        }
        return true;
    }
    return false;
}

// Reads the pixels of a cursor. Returns false if they cannot be read.
bool ReadCursorImage(HCURSOR cursor, CursorImage& image) {
    ICONINFO info{};
    if (!GetIconInfo(cursor, &info)) {
        return false;
    }

    bool ok = true;
    image.clear();
    HDC dc = GetDC(nullptr);
    for (HBITMAP bitmap : {info.hbmColor, info.hbmMask}) {
        if (!bitmap) {
            continue;
        }

        BITMAP header{};
        GetObjectW(bitmap, sizeof(header), &header);

        BITMAPINFO bitmapInfo{};
        bitmapInfo.bmiHeader.biSize = sizeof(bitmapInfo.bmiHeader);
        bitmapInfo.bmiHeader.biWidth = header.bmWidth;
        bitmapInfo.bmiHeader.biHeight = -header.bmHeight;  // Top-down rows.
        bitmapInfo.bmiHeader.biPlanes = 1;
        bitmapInfo.bmiHeader.biBitCount = 32;
        bitmapInfo.bmiHeader.biCompression = BI_RGB;

        const size_t offset = image.size();
        image.resize(offset + static_cast<size_t>(header.bmWidth) * header.bmHeight * 4);
        if (!GetDIBits(dc, bitmap, 0, header.bmHeight, image.data() + offset, &bitmapInfo,
                       DIB_RGB_COLORS)) {
            ok = false;
        }
    }
    ReleaseDC(nullptr, dc);

    if (info.hbmColor) {
        DeleteObject(info.hbmColor);
    }
    if (info.hbmMask) {
        DeleteObject(info.hbmMask);
    }
    return ok && !image.empty();
}

// Same size, and at most 1% of the bytes differ by more than a few levels.
bool SameImage(const CursorImage& a, const CursorImage& b) {
    if (a.empty() || a.size() != b.size()) {
        return false;
    }

    size_t different = 0;
    for (size_t i = 0; i < a.size(); i++) {
        if (std::abs(static_cast<int>(a[i]) - static_cast<int>(b[i])) > 8) {
            different++;
        }
    }
    return different * 100 <= a.size();
}

// True if the system cursor with this id still shows the image. The system cursor is
// shared by all processes, so this can be read from the tool process.
bool SystemCursorMatches(DWORD systemId, const CursorImage& expected) {
    HCURSOR current = LoadCursorW(nullptr, MAKEINTRESOURCEW(systemId));
    CursorImage actual;
    return current && ReadCursorImage(current, actual) && SameImage(expected, actual);
}

bool IsAnimated(const std::wstring& path) {
    return path.size() >= 4 && _wcsicmp(path.c_str() + path.size() - 4, L".ani") == 0;
}

// Loads each cursor of the scheme and puts it on the system cursor. The scheme selected
// in Mouse settings is reloaded first, so a cursor whose path is empty or whose file
// cannot be loaded, and a scheme that is not found, show that scheme and not the cursors
// of the previous pass. The cursors that were set are added to g_expected. Returns false
// if a cursor failed in a way that a later retry can fix. A missing file or scheme is a
// settings problem and does not count. Caller must hold g_mutex.
bool ApplyScheme(const std::wstring& schemeName) {
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);

    std::vector<std::wstring> paths;
    if (!ReadSchemePaths(schemeName, paths)) {
        Wh_Log(L"Cursor scheme \"%s\" not found", schemeName.c_str());
        return true;
    }

    bool allSet = true;
    const int size = GetSystemMetrics(SM_CXCURSOR);
    for (size_t i = 0; i < ARRAYSIZE(kRoleIds) && i < paths.size(); i++) {
        const std::wstring& path = paths[i];
        if (path.empty()) {
            continue;
        }

        HCURSOR cursor = static_cast<HCURSOR>(
            LoadImageW(nullptr, path.c_str(), IMAGE_CURSOR, size, size, LR_LOADFROMFILE));
        if (!cursor) {
            const DWORD error = GetLastError();
            Wh_Log(L"Cannot load %s (error %lu)", path.c_str(), error);
            if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND) {
                allSet = false;
            }
            continue;
        }

        // An animated cursor shows another frame at every read, so it cannot be compared.
        // The pixels are read before SetSystemCursor, which destroys the handle.
        CursorImage image;
        const bool comparable = !IsAnimated(path) && ReadCursorImage(cursor, image);

        // On success SetSystemCursor takes ownership of the handle. On failure we
        // still own it and must destroy it.
        if (!SetSystemCursor(cursor, kRoleIds[i])) {
            Wh_Log(L"SetSystemCursor failed for %s (error %lu)", path.c_str(), GetLastError());
            DestroyCursor(cursor);
            allSet = false;
            continue;
        }

        if (comparable) {
            g_expected.push_back({kRoleIds[i], std::move(image)});
        }
    }
    return allSet;
}

// Caller must hold g_mutex.
void ApplyCurrentThemeLocked() {
    g_expected.clear();
    g_applyIncomplete = false;

    if (IsLightTheme()) {
        if (g_settings.lightScheme.empty()) {
            // The scheme the user selected in Mouse settings.
            SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
        } else {
            g_applyIncomplete = !ApplyScheme(g_settings.lightScheme);
        }
    } else {
        g_applyIncomplete = !ApplyScheme(g_settings.darkScheme);
    }

    // Keep only the cursors the system shows as they were set. One that already looks
    // different, for example because the system scaled it, would look like a reset at
    // every check.
    g_expected.erase(std::remove_if(g_expected.begin(), g_expected.end(),
                                    [](const ExpectedCursor& expected) {
                                        const bool matches =
                                            SystemCursorMatches(expected.systemId, expected.image);
                                        if (!matches) {
                                            Wh_Log(L"Cursor %lu cannot be verified", expected.systemId);
                                        }
                                        return !matches;
                                    }),
                     g_expected.end());
}

void ApplyCurrentTheme() {
    std::lock_guard<std::mutex> lock(g_mutex);
    ApplyCurrentThemeLocked();
}

// True if the last pass is complete and its cursors are still on the system. Caller
// must hold g_mutex.
bool CursorsStillApplied() {
    if (g_applyIncomplete) {
        return false;
    }

    for (const ExpectedCursor& expected : g_expected) {
        if (!SystemCursorMatches(expected.systemId, expected.image)) {
            Wh_Log(L"Cursor %lu was replaced", expected.systemId);
            return false;
        }
    }
    return true;
}

// Writes the local time to the mod storage (Wh_SetStringValue), so what happened at
// sign-in can be read afterwards. Best effort. The values land under
// HKLM\SOFTWARE\Windhawk\Engine\ModsWritable\local@cursor-theme-sync\LocalStorage.
void RecordTime(PCWSTR name) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    wchar_t text[32];
    swprintf_s(text, L"%04d-%02d-%02d %02d:%02d:%02d", now.wYear, now.wMonth, now.wDay,
               now.wHour, now.wMinute, now.wSecond);
    Wh_SetStringValue(name, text);
}

// Applies the theme again if something replaced the cursors of the last pass.
void RepairIfReplaced() {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (CursorsStillApplied()) {
        return;
    }

    Wh_Log(L"The cursors were replaced after the last pass; applying again");
    ApplyCurrentThemeLocked();
    Wh_SetIntValue(L"repairCount", Wh_GetIntValue(L"repairCount", 0) + 1);
    RecordTime(L"lastRepair");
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
    size_t verifyStep = 0;

    while (armed) {
        // While checks are scheduled, a timeout is a check, not a change.
        const DWORD timeout =
            verifyStep < ARRAYSIZE(kVerifyDelaysMs) ? kVerifyDelaysMs[verifyStep] : INFINITE;
        const DWORD result = WaitForMultipleObjects(2, handles, FALSE, timeout);
        if (result == WAIT_TIMEOUT) {
            verifyStep++;
            RepairIfReplaced();
            continue;
        }
        if (result != WAIT_OBJECT_0) {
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
        verifyStep = 0;  // The checks start again after every pass of a theme change.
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

    RecordTime(L"lastStart");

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
