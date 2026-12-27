// ==WindhawkMod==
// @id              cursor-scheme-preservation
// @name            Cursor Scheme Preservation
// @description     Prevents Windows 11 from resetting custom mouse cursor schemes when changing pointer size in Settings
// @version         1.0
// @author          wdhairyaa
// @github          https://github.com/wdhairyaa
// @license         MIT
// @include         SystemSettings.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Cursor Scheme Preservation

In Windows 11, changing the mouse pointer **Size** slider under **Settings >
Accessibility > Mouse pointer and touch** causes Windows to overwrite your
active custom cursor scheme (`.cur` and `.ani` files selected in **Control Panel
> Mouse > Pointers**) with default Ease of Access cursors, forcing you to
reselect your scheme every time.

This mod hooks `RegSetValueExW`, `RegSetKeyValueW`, and `SystemParametersInfoW`
in `SystemSettings.exe`. When you change the pointer size while a custom cursor
scheme is active, it intercepts and skips the registry overwrites to
`HKCU\Control Panel\Cursors` (`(Default)`, `Scheme Source`, and cursor role
paths) while allowing `CursorBaseSize` and `SPI_SETCURSORS` to proceed—so
your custom scheme stays untouched in the registry and reloads at the new size
with zero flicker, while native pointer-style/color changes and themes continue
to work normally.

## Before
![Before](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/cursor-scheme-preservation/before.gif)

## After
![After](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/cursor-scheme-preservation/after.gif)
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <atomic>
#include <string>
#include <vector>

namespace {

constexpr PCWSTR kCursorsSubkey = L"Control Panel\\Cursors";
constexpr PCWSTR kCursorsKeySuffix = L"\\Control Panel\\Cursors";

constexpr PCWSTR kCursorRoles[] = {
    L"Arrow",    L"Help",    L"AppStarting", L"Wait",   L"Crosshair", L"IBeam",
    L"NWPen",    L"No",      L"SizeNS",      L"SizeWE", L"SizeNWSE",  L"SizeNESW",
    L"SizeAll",  L"UpArrow", L"Hand",        L"Pin",    L"Person",
};

constexpr PCWSTR kProtectedCursorValues[] = {
    L"Scheme Source",
    L"Arrow",
    L"Help",
    L"AppStarting",
    L"Wait",
    L"Crosshair",
    L"IBeam",
    L"NWPen",
    L"No",
    L"SizeNS",
    L"SizeWE",
    L"SizeNWSE",
    L"SizeNESW",
    L"SizeAll",
    L"UpArrow",
    L"Hand",
    L"Pin",
    L"Person",
};

enum KEY_INFORMATION_CLASS_LOCAL {
    KeyNameInformationLocal = 3,
};

struct KEY_NAME_INFORMATION_LOCAL {
    ULONG NameLength;
    WCHAR Name[1];
};

using NtQueryKey_t = LONG(NTAPI*)(HANDLE KeyHandle,
                                  KEY_INFORMATION_CLASS_LOCAL KeyInformationClass,
                                  PVOID KeyInformation,
                                  ULONG Length,
                                  PULONG ResultLength);
NtQueryKey_t g_pNtQueryKey = nullptr;

std::atomic<ULONGLONG> g_lastSizeWriteTick{0};
std::atomic<bool> g_inSizeChange{false};
std::atomic<bool> g_inStyleChange{false};

bool EndsWithCaseInsensitive(const std::wstring& str, PCWSTR suffix) {
    size_t suffixLen = wcslen(suffix);
    if (str.size() < suffixLen) return false;
    return _wcsicmp(str.c_str() + (str.size() - suffixLen), suffix) == 0;
}

bool StartsWithCaseInsensitive(const std::wstring& str, PCWSTR prefix) {
    size_t prefixLen = wcslen(prefix);
    if (str.size() < prefixLen) return false;
    return _wcsnicmp(str.c_str(), prefix, prefixLen) == 0;
}

bool IsTargetCursorsKey(HKEY hKey, PCWSTR lpSubKey) {
    if (!hKey) return false;

    if (hKey == HKEY_CURRENT_USER) {
        return lpSubKey && _wcsicmp(lpSubKey, kCursorsSubkey) == 0;
    }

    if (!g_pNtQueryKey) return false;

    ULONG needed = 0;
    std::vector<BYTE> buffer(512);
    LONG status = g_pNtQueryKey(hKey, KeyNameInformationLocal, buffer.data(),
                                static_cast<ULONG>(buffer.size()), &needed);
    if (status == static_cast<LONG>(0xC0000023L) /* STATUS_BUFFER_TOO_SMALL */ ||
        status == static_cast<LONG>(0x80000005L) /* STATUS_BUFFER_OVERFLOW */) {
        buffer.resize(needed);
        status = g_pNtQueryKey(hKey, KeyNameInformationLocal, buffer.data(),
                               static_cast<ULONG>(buffer.size()), &needed);
    }
    if (status != 0) return false;

    auto* info = reinterpret_cast<KEY_NAME_INFORMATION_LOCAL*>(buffer.data());
    std::wstring keyPath(info->Name, info->NameLength / sizeof(WCHAR));
    if (lpSubKey && *lpSubKey) {
        if (!keyPath.empty() && keyPath.back() != L'\\' && lpSubKey[0] != L'\\') {
            keyPath += L'\\';
        }
        keyPath += lpSubKey;
    }

    return EndsWithCaseInsensitive(keyPath, kCursorsKeySuffix);
}

bool IsProtectedCursorValueName(PCWSTR lpValueName) {
    if (!lpValueName || !*lpValueName) {
        return true;  // (Default) scheme name
    }
    for (PCWSTR name : kProtectedCursorValues) {
        if (_wcsicmp(lpValueName, name) == 0) {
            return true;
        }
    }
    return false;
}

bool IsBuiltInWindowsCursorPath(const std::wstring& path) {
    if (EndsWithCaseInsensitive(path, L"_eoa.cur")) {
        return true;
    }

    // Check if the file sits directly in %SystemRoot%\Cursors\ (not a subfolder)
    // and matches Windows' built-in cursor naming (aero_*, *_r.cur, *_i.cur, etc.).
    size_t lastSlash = path.find_last_of(L'\\');
    if (lastSlash == std::wstring::npos) {
        return false;
    }
    std::wstring dir = path.substr(0, lastSlash);
    std::wstring file = path.substr(lastSlash + 1);

    if (EndsWithCaseInsensitive(dir, L"\\Cursors")) {
        if (StartsWithCaseInsensitive(file, L"aero_") ||
            EndsWithCaseInsensitive(file, L"_r.cur") ||
            EndsWithCaseInsensitive(file, L"_i.cur") ||
            EndsWithCaseInsensitive(file, L"_im.cur") ||
            EndsWithCaseInsensitive(file, L"_il.cur") ||
            EndsWithCaseInsensitive(file, L"_rm.cur") ||
            EndsWithCaseInsensitive(file, L"_rl.cur") ||
            EndsWithCaseInsensitive(file, L"_m.cur") ||
            EndsWithCaseInsensitive(file, L"_l.cur")) {
            return true;
        }
    }

    return false;
}

bool IsCustomCursorSchemeActive() {
    HKEY hCursors = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kCursorsSubkey, 0,
                      KEY_READ, &hCursors) != ERROR_SUCCESS) {
        return false;
    }

    bool hasCustomRole = false;
    for (PCWSTR role : kCursorRoles) {
        WCHAR rolePath[MAX_PATH * 2] = {};
        DWORD bytes = sizeof(rolePath);
        LONG res = RegGetValueW(
            hCursors, nullptr, role,
            RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND,
            nullptr, rolePath, &bytes);
        if (res == ERROR_SUCCESS && rolePath[0] != L'\0') {
            if (!IsBuiltInWindowsCursorPath(rolePath)) {
                hasCustomRole = true;
                break;
            }
        }
    }

    RegCloseKey(hCursors);
    return hasCustomRole;
}

void TrackAccessibilityRegistryWrite(PCWSTR valueName) {
    if (!valueName) return;

    if (_wcsicmp(valueName, L"CursorSize") == 0 ||
        _wcsicmp(valueName, L"CursorBaseSize") == 0) {
        g_lastSizeWriteTick.store(GetTickCount64());
        g_inSizeChange.store(true);
        g_inStyleChange.store(false);
    } else if (_wcsicmp(valueName, L"CursorType") == 0 ||
               _wcsicmp(valueName, L"CursorColor") == 0) {
        // Windows Settings also flips CursorType between 1 and 4 when CursorSize
        // crosses 1 <-> 2+. Only treat as a style click if no size write happened
        // recently.
        if (GetTickCount64() - g_lastSizeWriteTick.load() > 600) {
            g_inSizeChange.store(false);
            g_inStyleChange.store(true);
        }
    }
}

bool IsEoaCursorWriteData(DWORD dwType, LPCVOID lpData, DWORD cbData) {
    if ((dwType != REG_SZ && dwType != REG_EXPAND_SZ) || !lpData || cbData < sizeof(WCHAR)) {
        return false;
    }

    size_t maxChars = cbData / sizeof(WCHAR);
    const WCHAR* str = reinterpret_cast<const WCHAR*>(lpData);
    size_t len = wcsnlen(str, maxChars);
    std::wstring value(str, len);
    return EndsWithCaseInsensitive(value, L"_eoa.cur");
}

bool ShouldSkipSchemeOverwrite(HKEY hKey,
                               PCWSTR lpSubKey,
                               PCWSTR lpValueName,
                               DWORD dwType,
                               LPCVOID lpData,
                               DWORD cbData) {
    if (g_inStyleChange.load()) {
        return false;
    }
    if (!g_inSizeChange.load() && !IsEoaCursorWriteData(dwType, lpData, cbData)) {
        return false;
    }
    if (!IsProtectedCursorValueName(lpValueName)) {
        return false;
    }
    if (!IsTargetCursorsKey(hKey, lpSubKey)) {
        return false;
    }
    if (!IsCustomCursorSchemeActive()) {
        return false;
    }

    Wh_Log(L"Skipping Settings overwrite for '%s'",
           (lpValueName && *lpValueName) ? lpValueName : L"(Default)");
    return true;
}

using RegSetValueExW_t = decltype(&RegSetValueExW);
RegSetValueExW_t RegSetValueExW_Original = nullptr;

LSTATUS WINAPI RegSetValueExW_Hook(HKEY hKey,
                                   LPCWSTR lpValueName,
                                   DWORD Reserved,
                                   DWORD dwType,
                                   const BYTE* lpData,
                                   DWORD cbData) {
    TrackAccessibilityRegistryWrite(lpValueName);
    if (ShouldSkipSchemeOverwrite(hKey, nullptr, lpValueName, dwType, lpData, cbData)) {
        return ERROR_SUCCESS;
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
    TrackAccessibilityRegistryWrite(lpValueName);
    if (ShouldSkipSchemeOverwrite(hKey, lpSubKey, lpValueName, dwType, lpData, cbData)) {
        return ERROR_SUCCESS;
    }
    return RegSetKeyValueW_Original(hKey, lpSubKey, lpValueName, dwType, lpData, cbData);
}

using SystemParametersInfoW_t = decltype(&SystemParametersInfoW);
SystemParametersInfoW_t SystemParametersInfoW_Original = nullptr;

BOOL WINAPI SystemParametersInfoW_Hook(UINT uiAction,
                                       UINT uiParam,
                                       PVOID pvParam,
                                       UINT fWinIni) {
    BOOL result = SystemParametersInfoW_Original(uiAction, uiParam, pvParam, fWinIni);
    if (uiAction == SPI_SETCURSORS) {
        g_inSizeChange.store(false);
        g_inStyleChange.store(false);
    }
    return result;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Cursor Scheme Preservation in SystemSettings.exe");

    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (ntdll) {
        g_pNtQueryKey = reinterpret_cast<NtQueryKey_t>(GetProcAddress(ntdll, "NtQueryKey"));
    }
    if (!g_pNtQueryKey) {
        Wh_Log(L"Failed to resolve NtQueryKey");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(
            SystemParametersInfoW,
            SystemParametersInfoW_Hook,
            &SystemParametersInfoW_Original)) {
        Wh_Log(L"Failed to hook SystemParametersInfoW");
        return FALSE;
    }

    HMODULE regMod = GetModuleHandleW(L"kernelbase.dll");
    if (!regMod) {
        regMod = GetModuleHandleW(L"advapi32.dll");
    }
    if (!regMod) {
        Wh_Log(L"Failed to get registry module");
        return FALSE;
    }

    auto pRegSetValueExW = reinterpret_cast<RegSetValueExW_t>(
        GetProcAddress(regMod, "RegSetValueExW"));
    auto pRegSetKeyValueW = reinterpret_cast<RegSetKeyValueW_t>(
        GetProcAddress(regMod, "RegSetKeyValueW"));

    if (pRegSetValueExW) {
        WindhawkUtils::SetFunctionHook(
            pRegSetValueExW, RegSetValueExW_Hook, &RegSetValueExW_Original);
    }
    if (pRegSetKeyValueW) {
        WindhawkUtils::SetFunctionHook(
            pRegSetKeyValueW, RegSetKeyValueW_Hook, &RegSetKeyValueW_Original);
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Cursor Scheme Preservation");
}
