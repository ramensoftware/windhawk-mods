// ==WindhawkMod==
// @id              cursor-scheme-preservation
// @name            Cursor Scheme Preservation
// @description     Prevents Windows 11 from resetting custom mouse cursor schemes when changing pointer size in Settings
// @version         1.0
// @author          wdhairyaa
// @github          https://github.com/wdhairyaa
// @license         MIT
// @include         explorer.exe
// @include         SystemSettings.exe
// @compilerOptions -ladvapi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Cursor Scheme Preservation

In Windows 11, changing the mouse pointer **Size** slider under **Settings >
Accessibility > Mouse pointer and touch** causes Windows to overwrite your
active custom cursor scheme (`.cur` and `.ani` files selected in **Control Panel
> Mouse > Pointers**) with default Ease of Access cursors, forcing you to
reselect your scheme every time.

This mod hooks `SystemParametersInfoW` (`SPI_SETCURSORS`) and registry cursor
writes in `SystemSettings.exe` to restore your custom cursor scheme in the
registry right before Windows reloads the cursors at the new size. It also runs
a lightweight `explorer.exe` registry monitor (`RegNotifyChangeKeyValue`) so
intentional scheme changes in Control Panel and native pointer-color changes in
Settings continue to work normally.

## Before
![Before](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/cursor-scheme-preservation/before.gif)

## After
![After](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/cursor-scheme-preservation/after.gif)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- preserveOnSizeChange: true
  $name: Preserve cursor scheme on pointer size change
  $description: Automatically restore the active custom cursor scheme if Windows Settings overwrites it when changing pointer size.
- restoreDelayMs: 150
  $name: Fallback settle delay (ms)
  $description: Time in milliseconds for the explorer.exe fallback monitor to wait after a registry change before inspecting (50-1000 ms).
- debugLogging: false
  $name: Enable verbose debug logging
  $description: Log detailed registry snapshots and state transitions to Windhawk's log output.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cwctype>
#include <string>

namespace {

constexpr PCWSTR kCursorsSubkey = L"Control Panel\\Cursors";
constexpr PCWSTR kAccessibilitySubkey = L"Software\\Microsoft\\Accessibility";

constexpr PCWSTR kCursorRoles[] = {
    L"Arrow",    L"Help",    L"AppStarting", L"Wait",   L"Crosshair", L"IBeam",
    L"NWPen",    L"No",      L"SizeNS",      L"SizeWE", L"SizeNWSE",  L"SizeNESW",
    L"SizeAll",  L"UpArrow", L"Hand",        L"Pin",    L"Person",
};

constexpr size_t kRoleCount = std::size(kCursorRoles);

struct ModSettings {
    std::atomic<bool> preserveOnSizeChange{true};
    std::atomic<DWORD> restoreDelayMs{150};
    std::atomic<bool> debugLogging{false};
};

ModSettings g_settings;

struct CursorEntry {
    std::wstring value;
    DWORD type = REG_EXPAND_SZ;

    bool operator==(const CursorEntry& other) const {
        return value == other.value && type == other.type;
    }
};

struct CursorState {
    std::wstring schemeName;
    DWORD schemeSource = 0;
    bool hasSchemeSource = false;
    DWORD cursorBaseSize = 32;
    bool hasCursorBaseSize = false;
    std::array<CursorEntry, kRoleCount> roles;

    DWORD accCursorSize = 1;
    bool hasAccCursorSize = false;
    DWORD accCursorType = 1;
    bool hasAccCursorType = false;
    DWORD accCursorColor = 0;
    bool hasAccCursorColor = false;
};

void LoadSettings() {
    g_settings.preserveOnSizeChange = Wh_GetIntSetting(L"preserveOnSizeChange") != 0;
    int delay = Wh_GetIntSetting(L"restoreDelayMs");
    if (delay < 50) delay = 50;
    if (delay > 1000) delay = 1000;
    g_settings.restoreDelayMs = static_cast<DWORD>(delay);
    g_settings.debugLogging = Wh_GetIntSetting(L"debugLogging") != 0;
}

bool IsCurrentProcess(PCWSTR exeName) {
    WCHAR path[MAX_PATH] = {};
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
        return false;
    }
    PCWSTR fileName = wcsrchr(path, L'\\');
    fileName = fileName ? fileName + 1 : path;
    return _wcsicmp(fileName, exeName) == 0;
}

bool ContainsCaseInsensitive(const std::wstring& haystack, PCWSTR needle) {
    if (!needle || !*needle) return true;
    std::wstring lowerHaystack = haystack;
    std::wstring lowerNeedle = needle;
    std::transform(lowerHaystack.begin(), lowerHaystack.end(), lowerHaystack.begin(), ::towlower);
    std::transform(lowerNeedle.begin(), lowerNeedle.end(), lowerNeedle.begin(), ::towlower);
    return lowerHaystack.find(lowerNeedle) != std::wstring::npos;
}

bool EndsWithCaseInsensitive(const std::wstring& str, PCWSTR suffix) {
    size_t suffixLen = wcslen(suffix);
    if (str.size() < suffixLen) return false;
    return _wcsicmp(str.c_str() + (str.size() - suffixLen), suffix) == 0;
}

bool ReadRegString(HKEY hKey, PCWSTR valueName, std::wstring& out, DWORD* outType = nullptr) {
    DWORD type = 0;
    DWORD bytes = 0;
    LONG res = RegQueryValueExW(hKey, valueName, nullptr, &type, nullptr, &bytes);
    if (res != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ)) {
        out.clear();
        if (outType) *outType = REG_EXPAND_SZ;
        return false;
    }

    if (bytes == 0) {
        out.clear();
        if (outType) *outType = type;
        return true;
    }

    std::wstring buf(bytes / sizeof(WCHAR), L'\0');
    res = RegQueryValueExW(hKey, valueName, nullptr, &type,
                           reinterpret_cast<LPBYTE>(buf.data()), &bytes);
    if (res != ERROR_SUCCESS) {
        out.clear();
        if (outType) *outType = REG_EXPAND_SZ;
        return false;
    }

    while (!buf.empty() && buf.back() == L'\0') {
        buf.pop_back();
    }
    out = std::move(buf);
    if (outType) *outType = type;
    return true;
}

bool ReadRegDword(HKEY hKey, PCWSTR valueName, DWORD& out) {
    DWORD type = 0;
    DWORD bytes = sizeof(DWORD);
    DWORD val = 0;
    LONG res = RegQueryValueExW(hKey, valueName, nullptr, &type,
                                reinterpret_cast<LPBYTE>(&val), &bytes);
    if (res != ERROR_SUCCESS || type != REG_DWORD) {
        return false;
    }
    out = val;
    return true;
}

bool WriteRegString(HKEY hKey, PCWSTR valueName, const std::wstring& value, DWORD type) {
    if (type != REG_SZ && type != REG_EXPAND_SZ) {
        type = REG_EXPAND_SZ;
    }
    DWORD bytes = static_cast<DWORD>((value.size() + 1) * sizeof(WCHAR));
    LONG res = RegSetValueExW(hKey, valueName, 0, type,
                              reinterpret_cast<const BYTE*>(value.c_str()), bytes);
    return res == ERROR_SUCCESS;
}

bool WriteRegDword(HKEY hKey, PCWSTR valueName, DWORD value) {
    LONG res = RegSetValueExW(hKey, valueName, 0, REG_DWORD,
                              reinterpret_cast<const BYTE*>(&value), sizeof(DWORD));
    return res == ERROR_SUCCESS;
}

CursorState CaptureCursorState() {
    CursorState s;

    HKEY hCursors = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsSubkey, 0, KEY_READ, &hCursors) == ERROR_SUCCESS) {
        ReadRegString(hCursors, L"", s.schemeName);
        s.hasSchemeSource = ReadRegDword(hCursors, L"Scheme Source", s.schemeSource);
        s.hasCursorBaseSize = ReadRegDword(hCursors, L"CursorBaseSize", s.cursorBaseSize);
        for (size_t i = 0; i < kRoleCount; ++i) {
            ReadRegString(hCursors, kCursorRoles[i], s.roles[i].value, &s.roles[i].type);
        }
        RegCloseKey(hCursors);
    }

    HKEY hAcc = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kAccessibilitySubkey, 0, KEY_READ, &hAcc) == ERROR_SUCCESS) {
        s.hasAccCursorSize = ReadRegDword(hAcc, L"CursorSize", s.accCursorSize);
        s.hasAccCursorType = ReadRegDword(hAcc, L"CursorType", s.accCursorType);
        s.hasAccCursorColor = ReadRegDword(hAcc, L"CursorColor", s.accCursorColor);
        RegCloseKey(hAcc);
    }

    return s;
}

bool IsEoaOrEmptyState(const CursorState& s) {
    bool hasAnyPath = false;
    bool hasNonEoaPath = false;

    for (const auto& role : s.roles) {
        if (!role.value.empty()) {
            hasAnyPath = true;
            if (!EndsWithCaseInsensitive(role.value, L"_eoa.cur") &&
                !ContainsCaseInsensitive(role.value, L"\\Microsoft\\Windows\\Cursors\\")) {
                hasNonEoaPath = true;
            }
        }
    }

    if (!hasAnyPath) {
        return true;
    }
    return !hasNonEoaPath;
}

bool SchemesDiffer(const CursorState& a, const CursorState& b) {
    if (a.schemeName != b.schemeName) return true;
    if (a.hasSchemeSource != b.hasSchemeSource || a.schemeSource != b.schemeSource) return true;
    for (size_t i = 0; i < kRoleCount; ++i) {
        if (a.roles[i].value != b.roles[i].value) return true;
    }
    return false;
}

bool SizeChanged(const CursorState& prev, const CursorState& curr) {
    bool accSizeChanged = (prev.hasAccCursorSize != curr.hasAccCursorSize) ||
                          (prev.accCursorSize != curr.accCursorSize);
    bool baseSizeChanged = (prev.hasCursorBaseSize != curr.hasCursorBaseSize) ||
                           (prev.cursorBaseSize != curr.cursorBaseSize);
    return accSizeChanged || baseSizeChanged;
}

bool ColorOrTypeChanged(const CursorState& prev, const CursorState& curr) {
    bool typeChanged = (prev.hasAccCursorType != curr.hasAccCursorType) ||
                       (prev.accCursorType != curr.accCursorType);
    bool colorChanged = (prev.hasAccCursorColor != curr.hasAccCursorColor) ||
                        (prev.accCursorColor != curr.accCursorColor);
    return typeChanged || colorChanged;
}

bool ValidateCursorFilesExist(const CursorState& scheme) {
    for (size_t i = 0; i < kRoleCount; ++i) {
        const std::wstring& rawPath = scheme.roles[i].value;
        if (rawPath.empty()) continue;

        WCHAR expanded[MAX_PATH * 2] = {};
        DWORD len = ExpandEnvironmentStringsW(rawPath.c_str(), expanded, ARRAYSIZE(expanded));
        if (len == 0 || len >= ARRAYSIZE(expanded)) {
            Wh_Log(L"Failed to expand cursor path for %s: %s", kCursorRoles[i], rawPath.c_str());
            return false;
        }

        DWORD attrs = GetFileAttributesW(expanded);
        if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
            Wh_Log(L"Cursor file missing or inaccessible for %s: %s", kCursorRoles[i], expanded);
            return false;
        }
    }
    return true;
}

bool WriteSchemeToRegistry(const CursorState& scheme) {
    HKEY hCursors = nullptr;
    LONG res = RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsSubkey, 0, KEY_SET_VALUE, &hCursors);
    if (res != ERROR_SUCCESS) {
        Wh_Log(L"Failed to open HKCU\\%s for writing (error %ld)", kCursorsSubkey, res);
        return false;
    }

    bool ok = true;
    if (!WriteRegString(hCursors, L"", scheme.schemeName, REG_SZ)) {
        Wh_Log(L"Failed to restore (Default) scheme name");
        ok = false;
    }
    if (scheme.hasSchemeSource) {
        if (!WriteRegDword(hCursors, L"Scheme Source", scheme.schemeSource)) {
            Wh_Log(L"Failed to restore Scheme Source");
            ok = false;
        }
    }
    for (size_t i = 0; i < kRoleCount; ++i) {
        if (!WriteRegString(hCursors, kCursorRoles[i], scheme.roles[i].value, scheme.roles[i].type)) {
            Wh_Log(L"Failed to restore cursor role %s", kCursorRoles[i]);
            ok = false;
        }
    }

    RegCloseKey(hCursors);
    return ok;
}

void SaveBaselineToModStorage(const CursorState& s) {
    Wh_SetIntValue(L"base_accSize", static_cast<int>(s.accCursorSize));
    Wh_SetIntValue(L"base_hasAccSize", s.hasAccCursorSize ? 1 : 0);
    Wh_SetIntValue(L"base_cursorBaseSize", static_cast<int>(s.cursorBaseSize));
    Wh_SetIntValue(L"base_hasCursorBaseSize", s.hasCursorBaseSize ? 1 : 0);
    Wh_SetIntValue(L"base_accType", static_cast<int>(s.accCursorType));
    Wh_SetIntValue(L"base_hasAccType", s.hasAccCursorType ? 1 : 0);
    Wh_SetIntValue(L"base_accColor", static_cast<int>(s.accCursorColor));
    Wh_SetIntValue(L"base_hasAccColor", s.hasAccCursorColor ? 1 : 0);
}

void SaveSchemeToModStorage(const CursorState& scheme) {
    Wh_SetIntValue(L"hasSavedScheme", 1);
    Wh_SetStringValue(L"schemeName", scheme.schemeName.c_str());
    Wh_SetIntValue(L"hasSchemeSource", scheme.hasSchemeSource ? 1 : 0);
    Wh_SetIntValue(L"schemeSource", static_cast<int>(scheme.schemeSource));

    for (size_t i = 0; i < kRoleCount; ++i) {
        std::wstring valKey = std::wstring(L"role_") + kCursorRoles[i];
        std::wstring typeKey = std::wstring(L"roleType_") + kCursorRoles[i];
        Wh_SetStringValue(valKey.c_str(), scheme.roles[i].value.c_str());
        Wh_SetIntValue(typeKey.c_str(), static_cast<int>(scheme.roles[i].type));
    }
}

void ClearSavedSchemeInModStorage() {
    Wh_SetIntValue(L"hasSavedScheme", 0);
}

bool LoadSchemeFromModStorage(CursorState& out) {
    if (Wh_GetIntValue(L"hasSavedScheme", 0) == 0) {
        return false;
    }

    WCHAR buf[1024] = {};
    Wh_GetStringValue(L"schemeName", buf, ARRAYSIZE(buf));
    out.schemeName = buf;
    out.hasSchemeSource = Wh_GetIntValue(L"hasSchemeSource", 0) != 0;
    out.schemeSource = static_cast<DWORD>(Wh_GetIntValue(L"schemeSource", 0));

    for (size_t i = 0; i < kRoleCount; ++i) {
        std::wstring valKey = std::wstring(L"role_") + kCursorRoles[i];
        std::wstring typeKey = std::wstring(L"roleType_") + kCursorRoles[i];
        WCHAR pathBuf[MAX_PATH * 2] = {};
        Wh_GetStringValue(valKey.c_str(), pathBuf, ARRAYSIZE(pathBuf));
        out.roles[i].value = pathBuf;
        out.roles[i].type = static_cast<DWORD>(Wh_GetIntValue(typeKey.c_str(), REG_EXPAND_SZ));
    }

    return !IsEoaOrEmptyState(out);
}

// ============================================================================
// SystemSettings.exe: Instant SPI_SETCURSORS interception (zero flash)
// ============================================================================

thread_local bool g_inModRegistryWrite = false;
std::atomic<ULONGLONG> g_lastSizeWriteTick{0};
std::atomic<bool> g_inStyleChange{false};

void TrackAccessibilityRegistryWrite(PCWSTR valueName) {
    if (!valueName) return;

    if (_wcsicmp(valueName, L"CursorSize") == 0 ||
        _wcsicmp(valueName, L"CursorBaseSize") == 0) {
        g_lastSizeWriteTick.store(GetTickCount64());
        g_inStyleChange.store(false);
    } else if (_wcsicmp(valueName, L"CursorType") == 0 ||
               _wcsicmp(valueName, L"CursorColor") == 0) {
        // Windows Settings also flips CursorType between 1 and 4 when CursorSize
        // crosses 1 <-> 2+. Only treat as a style click if no size write happened
        // recently.
        if (GetTickCount64() - g_lastSizeWriteTick.load() > 600) {
            g_inStyleChange.store(true);
        }
    }
}

using RegSetValueExW_t = decltype(&RegSetValueExW);
RegSetValueExW_t RegSetValueExW_Original = nullptr;

LSTATUS WINAPI RegSetValueExW_Hook(HKEY hKey,
                                   LPCWSTR lpValueName,
                                   DWORD Reserved,
                                   DWORD dwType,
                                   const BYTE* lpData,
                                   DWORD cbData) {
    if (!g_inModRegistryWrite) {
        TrackAccessibilityRegistryWrite(lpValueName);
    }
    return RegSetValueExW_Original(hKey, lpValueName, Reserved, dwType, lpData, cbData);
}

using RegSetKeyValueW_t = decltype(&RegSetKeyValueW);
RegSetKeyValueW_t RegSetKeyValueW_Original = nullptr;

LSTATUS WINAPI RegSetKeyValueW_Hook(HKEY hKey,
                                    LPCWSTR lpSubKey,
                                    LPCWSTR lpValueName,
                                    DWORD dwType,
                                    LPCVOID lpData,
                                    DWORD cbData) {
    if (!g_inModRegistryWrite) {
        TrackAccessibilityRegistryWrite(lpValueName);
    }
    return RegSetKeyValueW_Original(hKey, lpSubKey, lpValueName, dwType, lpData, cbData);
}

using SystemParametersInfoW_t = decltype(&SystemParametersInfoW);
SystemParametersInfoW_t SystemParametersInfoW_Original = nullptr;

BOOL WINAPI SystemParametersInfoW_Hook(UINT uiAction,
                                       UINT uiParam,
                                       PVOID pvParam,
                                       UINT fWinIni) {
    if (uiAction == SPI_SETCURSORS && g_settings.preserveOnSizeChange.load()) {
        CursorState currState = CaptureCursorState();
        CursorState savedScheme;
        bool hasSaved = LoadSchemeFromModStorage(savedScheme);
        bool inStyleChange = g_inStyleChange.load();

        if (g_settings.debugLogging.load()) {
            Wh_Log(L"[SystemSettings] SPI_SETCURSORS: inStyleChange=%d hasSaved=%d "
                   L"baseSize=%u accSize=%u accType=%u",
                   inStyleChange, hasSaved,
                   currState.cursorBaseSize, currState.accCursorSize, currState.accCursorType);
        }

        if (!inStyleChange && hasSaved && SchemesDiffer(currState, savedScheme)) {
            if (ValidateCursorFilesExist(savedScheme)) {
                g_inModRegistryWrite = true;
                bool wrote = WriteSchemeToRegistry(savedScheme);
                g_inModRegistryWrite = false;
                if (wrote) {
                    Wh_Log(L"[SystemSettings] Instant-restored '%s' before SPI_SETCURSORS (CursorBaseSize=%u)",
                           savedScheme.schemeName.c_str(), currState.cursorBaseSize);
                }
            } else {
                Wh_Log(L"[SystemSettings] Saved scheme '%s' has missing files; allowing Windows fallback",
                       savedScheme.schemeName.c_str());
                ClearSavedSchemeInModStorage();
            }
        }

        SaveBaselineToModStorage(currState);
    }

    return SystemParametersInfoW_Original(uiAction, uiParam, pvParam, fWinIni);
}

// ============================================================================
// explorer.exe: Event-driven registry monitor & fallback
// ============================================================================

HANDLE g_mutex = nullptr;
HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;

DWORD WINAPI MonitorThreadProc(LPVOID) {
    HKEY hCursors = nullptr;
    HKEY hAcc = nullptr;

    LONG resCursors = RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsSubkey, 0,
                                    KEY_NOTIFY | KEY_READ, &hCursors);
    if (resCursors != ERROR_SUCCESS) {
        Wh_Log(L"Failed to open HKCU\\%s (error %ld)", kCursorsSubkey, resCursors);
        return 1;
    }

    LONG resAcc = RegOpenKeyExW(HKEY_CURRENT_USER, kAccessibilitySubkey, 0,
                                KEY_NOTIFY | KEY_READ, &hAcc);
    if (resAcc != ERROR_SUCCESS) {
        Wh_Log(L"Note: HKCU\\%s not opened (error %ld); monitoring Cursors key only",
               kAccessibilitySubkey, resAcc);
    }

    HANDLE evCursors = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    HANDLE evAcc = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!evCursors || !evAcc) {
        if (evCursors) CloseHandle(evCursors);
        if (evAcc) CloseHandle(evAcc);
        if (hAcc) RegCloseKey(hAcc);
        RegCloseKey(hCursors);
        return 1;
    }

    auto armCursors = [&]() {
        ResetEvent(evCursors);
        RegNotifyChangeKeyValue(hCursors, FALSE, REG_NOTIFY_CHANGE_LAST_SET, evCursors, TRUE);
    };
    auto armAcc = [&]() {
        if (hAcc) {
            ResetEvent(evAcc);
            RegNotifyChangeKeyValue(hAcc, FALSE, REG_NOTIFY_CHANGE_LAST_SET, evAcc, TRUE);
        }
    };

    CursorState prevState = CaptureCursorState();
    SaveBaselineToModStorage(prevState);

    CursorState savedCustomScheme;
    bool hasSavedCustomScheme = false;

    if (!IsEoaOrEmptyState(prevState)) {
        savedCustomScheme = prevState;
        hasSavedCustomScheme = true;
        SaveSchemeToModStorage(savedCustomScheme);
        Wh_Log(L"Captured active custom cursor scheme on startup: '%s'",
               savedCustomScheme.schemeName.c_str());
    } else if (LoadSchemeFromModStorage(savedCustomScheme)) {
        hasSavedCustomScheme = true;
        Wh_Log(L"Loaded previously saved custom cursor scheme from storage: '%s'",
               savedCustomScheme.schemeName.c_str());
    } else {
        Wh_Log(L"No custom cursor scheme active at startup; waiting for user selection");
    }

    armCursors();
    armAcc();

    HANDLE handles[3] = {g_stopEvent, evCursors, evAcc};
    DWORD handleCount = hAcc ? 3 : 2;
    bool pending = false;
    ULONGLONG firstTriggerTick = 0;
    ULONGLONG lastTriggerTick = 0;

    while (true) {
        DWORD delay = g_settings.restoreDelayMs.load();
        DWORD waitTimeout = pending ? 50 : INFINITE;
        DWORD waitRes = WaitForMultipleObjects(handleCount, handles, FALSE, waitTimeout);

        if (waitRes == WAIT_OBJECT_0) {
            break;
        } else if (waitRes == WAIT_OBJECT_0 + 1) {
            armCursors();
            ULONGLONG now = GetTickCount64();
            if (!pending) {
                firstTriggerTick = now;
            }
            lastTriggerTick = now;
            pending = true;
        } else if (waitRes == WAIT_OBJECT_0 + 2) {
            armAcc();
            ULONGLONG now = GetTickCount64();
            if (!pending) {
                firstTriggerTick = now;
            }
            lastTriggerTick = now;
            pending = true;
        } else if (waitRes == WAIT_TIMEOUT && pending) {
            ULONGLONG now = GetTickCount64();
            if ((now - lastTriggerTick) < delay && (now - firstTriggerTick) < 500) {
                continue;
            }
            pending = false;

            CursorState currState = CaptureCursorState();
            bool sizeChanged = SizeChanged(prevState, currState);
            bool colorOrTypeChanged = ColorOrTypeChanged(prevState, currState);
            bool schemeChanged = SchemesDiffer(prevState, currState);

            // Re-sync in case SystemSettings.exe updated mod storage.
            hasSavedCustomScheme = LoadSchemeFromModStorage(savedCustomScheme);

            if (g_settings.debugLogging.load()) {
                Wh_Log(L"[explorer] Settled change: sizeChanged=%d colorOrTypeChanged=%d schemeChanged=%d "
                       L"baseSize=%u->%u accSize=%u->%u accType=%u->%u scheme='%s'->'%s'",
                       sizeChanged, colorOrTypeChanged, schemeChanged,
                       prevState.cursorBaseSize, currState.cursorBaseSize,
                       prevState.accCursorSize, currState.accCursorSize,
                       prevState.accCursorType, currState.accCursorType,
                       prevState.schemeName.c_str(), currState.schemeName.c_str());
            }

            if (colorOrTypeChanged && !sizeChanged) {
                Wh_Log(L"Pointer color/style changed (CursorType=%u, CursorColor=0x%08X); "
                       L"preserving native Windows behavior",
                       currState.accCursorType, currState.accCursorColor);
                if (IsEoaOrEmptyState(currState)) {
                    hasSavedCustomScheme = false;
                    ClearSavedSchemeInModStorage();
                } else {
                    savedCustomScheme = currState;
                    hasSavedCustomScheme = true;
                    SaveSchemeToModStorage(savedCustomScheme);
                }
                prevState = std::move(currState);
                SaveBaselineToModStorage(prevState);
            } else if (sizeChanged) {
                if (g_settings.preserveOnSizeChange.load() &&
                    hasSavedCustomScheme &&
                    SchemesDiffer(currState, savedCustomScheme)) {
                    Wh_Log(L"[explorer fallback] Pointer size changed (%u -> %u) and scheme was replaced; "
                           L"restoring '%s'",
                           prevState.cursorBaseSize, currState.cursorBaseSize,
                           savedCustomScheme.schemeName.c_str());

                    if (!ValidateCursorFilesExist(savedCustomScheme)) {
                        Wh_Log(L"Cannot restore scheme '%s' because one or more cursor files are missing; "
                               L"leaving Windows fallback active",
                               savedCustomScheme.schemeName.c_str());
                        hasSavedCustomScheme = false;
                        ClearSavedSchemeInModStorage();
                        prevState = std::move(currState);
                        SaveBaselineToModStorage(prevState);
                    } else if (WriteSchemeToRegistry(savedCustomScheme) &&
                               SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, SPIF_SENDCHANGE)) {
                        Wh_Log(L"[explorer fallback] Restored custom cursor scheme '%s' at CursorBaseSize=%u",
                               savedCustomScheme.schemeName.c_str(), currState.cursorBaseSize);
                        prevState = CaptureCursorState();
                        SaveBaselineToModStorage(prevState);
                        armCursors();
                        pending = false;
                    } else {
                        prevState = std::move(currState);
                        SaveBaselineToModStorage(prevState);
                    }
                } else {
                    prevState = std::move(currState);
                    SaveBaselineToModStorage(prevState);
                }
            } else if (schemeChanged) {
                if (!IsEoaOrEmptyState(currState)) {
                    savedCustomScheme = currState;
                    hasSavedCustomScheme = true;
                    SaveSchemeToModStorage(savedCustomScheme);
                    Wh_Log(L"Intentional cursor scheme change detected; new active scheme: '%s'",
                           savedCustomScheme.schemeName.c_str());
                } else {
                    hasSavedCustomScheme = false;
                    ClearSavedSchemeInModStorage();
                    Wh_Log(L"Intentional switch to Windows default/EOA cursors detected");
                }
                prevState = std::move(currState);
                SaveBaselineToModStorage(prevState);
            } else {
                prevState = std::move(currState);
                SaveBaselineToModStorage(prevState);
            }
        }
    }

    CloseHandle(evCursors);
    CloseHandle(evAcc);
    if (hAcc) RegCloseKey(hAcc);
    RegCloseKey(hCursors);
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    LoadSettings();

    if (IsCurrentProcess(L"SystemSettings.exe")) {
        Wh_Log(L"Initializing Cursor Scheme Preservation hooks in SystemSettings.exe");
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        if (!user32) {
            user32 = LoadLibraryW(L"user32.dll");
        }
        if (!user32) {
            Wh_Log(L"Failed to get user32.dll");
            return FALSE;
        }
        auto pSystemParametersInfoW = reinterpret_cast<SystemParametersInfoW_t>(
            GetProcAddress(user32, "SystemParametersInfoW"));
        if (!pSystemParametersInfoW) {
            Wh_Log(L"Failed to find SystemParametersInfoW");
            return FALSE;
        }
        if (!WindhawkUtils::SetFunctionHook(
                pSystemParametersInfoW,
                SystemParametersInfoW_Hook,
                &SystemParametersInfoW_Original)) {
            Wh_Log(L"Failed to hook SystemParametersInfoW");
            return FALSE;
        }

        HMODULE regMod = GetModuleHandleW(L"kernelbase.dll");
        if (!regMod) {
            regMod = GetModuleHandleW(L"advapi32.dll");
        }
        if (regMod) {
            if (auto pRegSetValueExW = reinterpret_cast<RegSetValueExW_t>(
                    GetProcAddress(regMod, "RegSetValueExW"))) {
                WindhawkUtils::SetFunctionHook(
                    pRegSetValueExW, RegSetValueExW_Hook, &RegSetValueExW_Original);
            }
            if (auto pRegSetKeyValueW = reinterpret_cast<RegSetKeyValueW_t>(
                    GetProcAddress(regMod, "RegSetKeyValueW"))) {
                WindhawkUtils::SetFunctionHook(
                    pRegSetKeyValueW, RegSetKeyValueW_Hook, &RegSetKeyValueW_Original);
            }
        }
        return TRUE;
    }

    Wh_Log(L"Initializing Cursor Scheme Preservation monitor in explorer.exe");

    g_mutex = CreateMutexW(nullptr, TRUE, L"Local\\Windhawk_CursorSchemePreservation_Mutex");
    if (!g_mutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (g_mutex) CloseHandle(g_mutex);
        g_mutex = nullptr;
        Wh_Log(L"Another explorer.exe instance is already monitoring cursors; skipping");
        return FALSE;
    }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        ReleaseMutex(g_mutex);
        CloseHandle(g_mutex);
        g_mutex = nullptr;
        return FALSE;
    }

    g_workerThread = CreateThread(nullptr, 0, MonitorThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        CloseHandle(g_stopEvent);
        ReleaseMutex(g_mutex);
        CloseHandle(g_mutex);
        g_stopEvent = nullptr;
        g_mutex = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Reloading settings");
    LoadSettings();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Cursor Scheme Preservation");

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_mutex) {
        ReleaseMutex(g_mutex);
        CloseHandle(g_mutex);
        g_mutex = nullptr;
    }
}
