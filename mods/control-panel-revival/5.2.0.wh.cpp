// ==WindhawkMod==
// @id              control-panel-revival
// @name            Control Panel Revival
// @description     Stops Windows 11 from redirecting Control Panel pages (System, Troubleshooting, Fonts, ...) to the Settings app
// @version         5.2.0
// @author          AdmXP8
// @github          https://github.com/AdmXP8
// @include         explorer.exe
// @include         control.exe
// @architecture    x86-64
// @compilerOptions -lshlwapi -lntdll -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Control Panel Revival

Windows redirects several Control Panel pages to the Settings app
This mod lets the pages open again

## What it restores

* System, including the This PC > Properties link
* Troubleshooting, Installed Updates, Default Programs, Fonts, Devices and Printers
* Network and Sharing Center > advanced sharing settings
* Commands run through `control.exe`, such as `control /name Microsoft.System`
  or `control fonts`
* Desktop Background, Color, Ease of Access Center and Display (if installed)
  links in Personalization
* Unhides hidden control panel applets

## Mod compatibility
Works alongside [Old This PC Commands](https://windhawk.net/mods/old-this-pc-commands)

### Tested on:

* Windows 11 26H2 , 25h2 , 24h2 , 23H2
* Windows 10 1607 , 1709 , 1803

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- applets:
  - EnableSystem: true
    $name: System
  - EnableTroubleshooting: true
    $name: Troubleshooting
  - EnableInstalledUpdates: true
    $name: Installed Updates
  - EnableDefaultPrograms: true
    $name: Default Programs
  - EnableFonts: true
    $name: Fonts
  - EnableDevicesAndPrinters: true
    $name: Devices and Printers
  - EnableDisplay: true
    $name: Display (Screen Resolution)
    $description: Only used when the Display applet is installed
  - EnableNetworkAdvancedSharing: true
    $name: Advanced sharing settings
    $description: The link in Network and Sharing Center
  $name: Redirected applets
- personalization:
  - ClassicPersonalizationLinks: true
    $name: Open links in Control Panel
    $description: >-
      Desktop Background, Color, Display and Ease of Access Center
  $name: Personalization
- unhide:
  - UnhidePersonalization: false
    $name: Personalization
  - UnhideLanguage: false
    $name: Language
    $description: >-
      Only works if the applet is already installed. has no effect if absent
  - UnhideFamilySafety: false
    $name: Family Safety (Parental Controls)
    $description: >-
      Only works if the applet is already installed. has no effect if absent
  $name: Unhide applets
- CustomApplets: [""]
  $name: Custom applets
  $description: >-
        Extra applets to restore, one per row: canonical names (Microsoft.Display)
        or GUIDs. An empty row ends the list.
*/
// ==/WindhawkModSettings==
/*
Some dev notes:
display applet exist until 1607
*/
#include <windows.h>
#include <shlwapi.h>
#include <stdio.h>
#include <wchar.h>
#include <windhawk_utils.h>

#if defined(__GNUC__) || defined(__clang__)
#define CPR_NOINLINE __attribute__((noinline))
#else
#endif

static const WCHAR kNetAdvancedSuffix[] =
    L"\\::{8E908FC9-BECC-40F6-915B-F4CA0E70D03D}\\Advanced";  /*advance sharing settings (it's important for homegroup if u can port it)*/

#define SCOPE_EF       0x1u
#define SCOPE_SHELL32  0x2u
struct BuiltInApplet {
    const WCHAR* guid;
    const WCHAR* canonical;
    const WCHAR* setting;
    DWORD scope;
    volatile LONG enabled;
};
/*targets*/
static BuiltInApplet g_builtIn[] = {
    {L"::{BB06C0E4-D293-4F75-8A90-CB05B6477EEE}", L"Microsoft.System",
     L"applets.EnableSystem", SCOPE_EF, 1},
    {L"::{C58C4893-3BE0-4B45-ABB5-A63E4B8C8651}", L"Microsoft.Troubleshooting",
     L"applets.EnableTroubleshooting", SCOPE_EF, 1},
    {L"::{D450A8A1-9568-45C7-9C0E-B4F9FB4537BD}", L"Microsoft.InstalledUpdates",
     L"applets.EnableInstalledUpdates", SCOPE_EF, 1},
    {L"::{17CD9488-1228-4B2F-88CE-4298E93E0966}", L"Microsoft.DefaultPrograms",
     L"applets.EnableDefaultPrograms", SCOPE_EF, 1},
    {L"::{BD84B380-8CA2-1069-AB1D-08000948F534}", L"Microsoft.Fonts",
     L"applets.EnableFonts", SCOPE_EF, 1},
    {L"::{A8A91A66-3A7D-4424-8D24-04E180695C7A}", L"Microsoft.DevicesAndPrinters",
     L"applets.EnableDevicesAndPrinters", SCOPE_EF | SCOPE_SHELL32, 1},
};

static const int kMaxExtra = 32;
static const int kMaxIdLen = 64;

static WCHAR g_customApplets[kMaxExtra][kMaxIdLen];
static volatile LONG g_customCount = 0;
static volatile LONG g_netAdvancedEnabled = 1;
static volatile LONG g_displayEnabled = 1;

static size_t BoundedLen(const WCHAR* s, size_t maxLen) {
    size_t n = 0;
    while (n < maxLen && s[n]) n++;
    return n;
}

static bool IsHexW(WCHAR c) {
    return (c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'f') ||
           (c >= L'A' && c <= L'F');
}

static bool LooksLikeBareGuid(const WCHAR* s, size_t len) {
    if (len != 36) return false;
    for (size_t i = 0; i < 36; i++) {
        if (i == 8 || i == 13 || i == 18 || i == 23) {
            if (s[i] != L'-') return false;
        } else if (!IsHexW(s[i])) {
            return false;
        }
    }
    return true;
}

static bool NormalizeAppletId(const WCHAR* raw, WCHAR* dst, size_t cchDst) {
    if (!raw || !dst || cchDst < 8) return false;

    const WCHAR* begin = raw;
    while (*begin == L' ' || *begin == L'\t') begin++;
    const WCHAR* end = begin + wcslen(begin);
    while (end > begin && (end[-1] == L' ' || end[-1] == L'\t' ||
                           end[-1] == L'\r' || end[-1] == L'\n')) {
        end--;
    }
    size_t len = (size_t)(end - begin);
    if (len == 0 || len >= cchDst) return false;

    WCHAR tmp[128];
    if (len >= ARRAYSIZE(tmp)) return false;
    wmemcpy(tmp, begin, len);
    tmp[len] = 0;

    if (wcsncmp(tmp, L"::", 2) == 0) {
        wcscpy(dst, tmp);
        return true;
    }
    if (tmp[0] == L'{' && tmp[len - 1] == L'}') {
        _snwprintf(dst, cchDst, L"::%ls", tmp);
        dst[cchDst - 1] = 0;
        return true;
    }
    if (LooksLikeBareGuid(tmp, len)) {
        _snwprintf(dst, cchDst, L"::{%ls}", tmp);
        dst[cchDst - 1] = 0;
        return true;
    }
    wcscpy(dst, tmp);
    return true;
}

static void LoadList(const WCHAR* key, WCHAR (*dst)[kMaxIdLen],
                     volatile LONG* count) {
    InterlockedExchange(count, 0);
    LONG n = 0;
    for (int i = 0; i < kMaxExtra; i++) {
        PCWSTR s = Wh_GetStringSetting(L"%s[%d]", key, i);
        bool has = s && *s;
                if (has) {
            WCHAR norm[kMaxIdLen];
            if (NormalizeAppletId(s, norm, kMaxIdLen)) {
                wcscpy(dst[n++], norm);
            }
        }
        Wh_FreeStringSetting(s);
        if (!has) break;
    }
    InterlockedExchange(count, n);
}

struct HiddenApplet {
    const WCHAR* guid;
    const WCHAR* setting;
    volatile LONG enabled;
};
static HiddenApplet g_hidden[] = {
    {L"::{ED834ED6-4B5A-4BFE-8F11-A626DCB6A921}", L"unhide.UnhidePersonalization", 0},
    {L"::{BF782CC9-5A52-4A17-806C-2A894FFEEAC5}", L"unhide.UnhideLanguage", 0},
    {L"::{96AE8D84-A250-4520-95A5-A47A7E3C548B}", L"unhide.UnhideFamilySafety", 0},
};

static bool IsUnhidden(const WCHAR* guid) {
    for (auto& h : g_hidden) {
        if (h.enabled && _wcsicmp(h.guid, guid) == 0) return true;
    }
    return false;
}

static volatile LONG g_classicLinks = 1;
static volatile LONG64 g_unhideLogTick = 0;
static volatile LONG64 g_themeLogTick = 0;
static void LogBurst(volatile LONG64* tick, const WCHAR* text) {
    LONG64 now = (LONG64)GetTickCount64();
    if (now - InterlockedExchange64(tick, now) > 5000) Wh_Log(L"%s", text);
}
static bool AppletExists(const WCHAR* clsid);
static void LoadSettings() {
    for (auto& h : g_hidden) {
        bool on = Wh_GetIntSetting(h.setting) && AppletExists(h.guid + 2);
        InterlockedExchange(&h.enabled, on ? 1 : 0);
    }
    InterlockedExchange(
        &g_classicLinks,
        Wh_GetIntSetting(L"personalization.ClassicPersonalizationLinks") ? 1 : 0);
    for (auto& a : g_builtIn) {
        InterlockedExchange(&a.enabled, Wh_GetIntSetting(a.setting) ? 1 : 0);
    }
    InterlockedExchange(
        &g_netAdvancedEnabled,
        Wh_GetIntSetting(L"applets.EnableNetworkAdvancedSharing") ? 1 : 0);
    InterlockedExchange(&g_displayEnabled,
                        Wh_GetIntSetting(L"applets.EnableDisplay") ? 1 : 0);
    LoadList(L"CustomApplets", g_customApplets, &g_customCount);
    Wh_Log(L"settings: applets=%d%d%d%d%d%d display=%d netadv=%d custom=%d "
           L"links=%d unhide=%d%d%d",
           (int)g_builtIn[0].enabled, (int)g_builtIn[1].enabled,
           (int)g_builtIn[2].enabled, (int)g_builtIn[3].enabled,
           (int)g_builtIn[4].enabled, (int)g_builtIn[5].enabled,
           (int)g_displayEnabled, (int)g_netAdvancedEnabled, (int)g_customCount,
           (int)g_classicLinks, (int)g_hidden[0].enabled,
           (int)g_hidden[1].enabled, (int)g_hidden[2].enabled);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

static thread_local bool g_inLog = false;
static volatile LONG g_skipLogged = 0;
static volatile LONG g_blockLogged = 0;
static volatile LONG g_mapLogged = 0;

static HMODULE g_selfModule = nullptr;
static HMODULE g_modExplorerFrame = nullptr;
static HMODULE g_modShell32 = nullptr;

static HMODULE ModuleOf(void* addr) {
    HMODULE h = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)addr, &h)) {
        return nullptr;
    }
    return h;
}

static DWORD ModuleScopeOf(HMODULE h) {
    if (!h) return 0;
    if (!g_modExplorerFrame) g_modExplorerFrame = GetModuleHandleW(L"explorerframe.dll");
    if (!g_modShell32) g_modShell32 = GetModuleHandleW(L"shell32.dll");
    if (h == g_modExplorerFrame) return SCOPE_EF;
    if (h == g_modShell32) return SCOPE_SHELL32;
    return 0;
}

static void FormatAddr(void* addr, WCHAR* out, size_t cch) {
    HMODULE h = ModuleOf(addr);
    WCHAR path[MAX_PATH] = L"?";
    if (h) GetModuleFileNameW(h, path, MAX_PATH);
    const WCHAR* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    _snwprintf(out, cch, L"%ls+0x%llX", name,
               h ? (unsigned long long)((BYTE*)addr - (BYTE*)h) : 0ULL);
    out[cch - 1] = 0;
}

static bool IsHookLayerModule(HMODULE h) {
    WCHAR path[MAX_PATH];
    if (!GetModuleFileNameW(h, path, MAX_PATH)) return false;
    WCHAR win[MAX_PATH];
    UINT n = GetWindowsDirectoryW(win, MAX_PATH);
    if (n && _wcsnicmp(path, win, n) == 0) {
        return _wcsicmp(path + n, L"\\dxgi.dll") == 0;  //EP
    }
    return true;
}

CPR_NOINLINE static DWORD WalkCallerScope(bool log) {
    void* frames[16];
    USHORT n = RtlCaptureStackBackTrace(0, 16, frames, nullptr);
    DWORD result = 0;
    bool decided = false;
    USHORT shown = 0;
    for (USHORT i = 0; i < n; i++) {
        HMODULE h = ModuleOf(frames[i]);
        if (h == g_selfModule) continue;
        if (log && shown < 6) {
            WCHAR where[96];
            FormatAddr(frames[i], where, 96);
            Wh_Log(L"SKIPBT #%u %s", (unsigned)shown, where);
            shown++;
        }
        if (decided) continue;
        if (!h) continue;
        DWORD scope = ModuleScopeOf(h);
        if (scope) {
            result = scope;
            decided = true;
            continue;
        }
        if (IsHookLayerModule(h)) continue;
        decided = true;
    }
    return result;
}

static DWORD ResolveCallerScope(void* ret, const WCHAR** viaOut) {
    HMODULE h = ModuleOf(ret);
    if (h && h != g_selfModule) {
        DWORD scope = ModuleScopeOf(h);
        if (scope) {
            if (viaOut) *viaOut = L"direct";
            return scope;
        }
        if (!IsHookLayerModule(h)) {
            if (viaOut) *viaOut = L"foreign";
            return 0;
        }
    }
    DWORD scope = WalkCallerScope(false);
    if (viaOut) *viaOut = scope ? L"relayed" : L"foreign";
    return scope;
}

static bool MatchTarget(const WCHAR* s, int cch, DWORD* scopeOut) {
    if (!s) return false;

    size_t len;
    if (cch < 0) {
        len = BoundedLen(s, kMaxIdLen - 1);
        if (len == 0) return false;
    } else {
        len = (size_t)cch;
        if (len == 0 || len >= (size_t)kMaxIdLen) return false;
    }

    WCHAR buf[kMaxIdLen];
    wmemcpy(buf, s, len);
    buf[len] = 0;
    len = BoundedLen(buf, len);
    while (len > 0 && (buf[len - 1] == L' ' || buf[len - 1] == L'\t')) {
        buf[--len] = 0;
    }
    if (len < 8) return false;

    for (auto& a : g_builtIn) {
        if (a.enabled && _wcsicmp(buf, a.guid) == 0) {
            *scopeOut = a.scope;
            return true;
        }
    }

    return false;
}

static void CopyForLog(const WCHAR* s, int cch, WCHAR* dst, size_t cchDst) {
    if (!s || cchDst == 0) {
        if (cchDst) dst[0] = 0;
        return;
    }
    size_t len = (cch < 0) ? BoundedLen(s, cchDst - 1)
                           : (cch < (int)cchDst ? (size_t)cch : cchDst - 1);
    wmemcpy(dst, s, len);
    dst[len] = 0;
}

using CompareStringOrdinal_t = decltype(&CompareStringOrdinal);
CompareStringOrdinal_t CompareStringOrdinal_orig;

int WINAPI CompareStringOrdinal_hook(LPCWCH a, int ca, LPCWCH b, int cb,
                                     BOOL ignoreCase) {
    int r = CompareStringOrdinal_orig(a, ca, b, cb, ignoreCase);
    if (r != CSTR_EQUAL || g_inLog) return r;

    void* ret = __builtin_return_address(0);
/*This would unhide the original applet rather than adding one more id to the registery that launches explorer*/
        if (b && cb < 0 && IsUnhidden(b)) {
        const WCHAR* from = nullptr;
        if (ResolveCallerScope(ret, &from) & SCOPE_SHELL32) {
            g_inLog = true;
            LogBurst(&g_unhideLogTick, L"Unhide applets");
            g_inLog = false;
            return CSTR_GREATER_THAN;
        }
    }

    DWORD needScope = 0;
    const WCHAR* hit = nullptr;
    if (b && MatchTarget(b, cb, &needScope)) hit = b;
    else if (a && MatchTarget(a, ca, &needScope)) hit = a;
    if (!hit) return r;

    const WCHAR* via = nullptr;
    DWORD callerScope = ResolveCallerScope(ret, &via);
    if (callerScope & needScope) {
        WCHAR where[96];
        FormatAddr(ret, where, 96);
        if (InterlockedIncrement(&g_blockLogged) <= 200) {
            g_inLog = true;
            Wh_Log(L"BLOCK CSO %s via=%s caller=%s", hit,
                   via ? via : L"?", where);
            g_inLog = false;
        }
        return CSTR_GREATER_THAN;
    }

    if (InterlockedIncrement(&g_skipLogged) <= 8) {
        WCHAR where[96];
        FormatAddr(ret, where, 96);
        g_inLog = true;
        Wh_Log(L"SKIP CSO %s (caller scope %u not in %u) caller=%s", hit,
               (unsigned)callerScope, (unsigned)needScope, where);
        WalkCallerScope(true);
        g_inLog = false;
    }
    return r;
}

using FindStringOrdinal_t = decltype(&FindStringOrdinal);
FindStringOrdinal_t FindStringOrdinal_orig;

int WINAPI FindStringOrdinal_hook(DWORD flags, LPCWSTR src, int cchSrc,
                                  LPCWSTR val, int cchVal, BOOL ignoreCase) {
    int r = FindStringOrdinal_orig(flags, src, cchSrc, val, cchVal, ignoreCase);

    if (g_netAdvancedEnabled && r >= 0 && val && cchVal < 0 &&
        val[0] == L'\\' && !g_inLog && _wcsicmp(val, kNetAdvancedSuffix) == 0) {
        const WCHAR* via = nullptr;
        DWORD scope = ResolveCallerScope(__builtin_return_address(0), &via);
        if (scope & SCOPE_EF) {
            g_inLog = true;
            Wh_Log(L"BLOCK FSO %s via=%s", val, via);
            g_inLog = false;
            return -1;
        }
    }
    return r;
}

bool (*MapLegacyName_orig)(void*, LPCWSTR, LPWSTR, UINT, bool*);

static bool ContainsMsSettings(const WCHAR* s, size_t maxLen) {
    static const WCHAR kUri[] = L"ms-settings:";
    const size_t kUriLen = ARRAYSIZE(kUri) - 1;
    size_t len = BoundedLen(s, maxLen);
    if (len < kUriLen) return false;
    for (size_t i = 0; i + kUriLen <= len; i++) {
        if (_wcsnicmp(s + i, kUri, kUriLen) == 0) return true;
    }
    return false;
}

static const WCHAR kNameSpaceKey[] =
    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\ControlPanel\\NameSpace";

static bool ReadClassesString(const WCHAR* subKey, const WCHAR* value,
                              WCHAR* out, DWORD cch) {
    DWORD cb = cch * sizeof(WCHAR);
    LSTATUS st = RegGetValueW(HKEY_CLASSES_ROOT, subKey, value, RRF_RT_REG_SZ,
                              nullptr, out, &cb);
    if (st == ERROR_SUCCESS) return true;
    if (st != ERROR_UNSUPPORTED_TYPE) return false;

    WCHAR raw[MAX_PATH];
    cb = sizeof(raw);
    st = RegGetValueW(HKEY_CLASSES_ROOT, subKey, value,
                      RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND, nullptr, raw, &cb);
    if (st != ERROR_SUCCESS) return false;
    DWORD n = ExpandEnvironmentStringsW(raw, out, cch);
    return n != 0 && n <= cch;
}

static bool FileOk(const WCHAR* path) {
    if (!wcschr(path, L'\\')) {
        WCHAR full[MAX_PATH];
        return SearchPathW(nullptr, path, nullptr, MAX_PATH, full, nullptr) != 0;
    }
    DWORD a = GetFileAttributesW(path);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
static bool ClsidFilesPresent(const WCHAR* clsid) {
    WCHAR sub[160], path[MAX_PATH];

    _snwprintf(sub, ARRAYSIZE(sub), L"CLSID\\%ls\\Instance\\InitPropertyBag", clsid);
    sub[ARRAYSIZE(sub) - 1] = 0;
    if (ReadClassesString(sub, L"ResourceDLL", path, ARRAYSIZE(path)) &&
        !FileOk(path)) {
        return false;
    }

    _snwprintf(sub, ARRAYSIZE(sub), L"CLSID\\%ls\\InProcServer32", clsid);
    sub[ARRAYSIZE(sub) - 1] = 0;
    if (ReadClassesString(sub, nullptr, path, ARRAYSIZE(path)) && !FileOk(path)) {
        return false;
    }
    return true;
}
static bool AppletExists(const WCHAR* clsid) {
    WCHAR sub[64];
    _snwprintf(sub, ARRAYSIZE(sub), L"CLSID\\%ls", clsid);
    sub[ARRAYSIZE(sub) - 1] = 0;
    HKEY key;
    if (RegOpenKeyExW(HKEY_CLASSES_ROOT, sub, 0, KEY_READ, &key) != ERROR_SUCCESS) {
        return false;
    }
    RegCloseKey(key);
    return ClsidFilesPresent(clsid);
}
static bool FindApplet(const WCHAR* name) {
    static const HKEY roots[] = {HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER};
    for (HKEY root : roots) {
        HKEY hKey = nullptr;
        if (RegOpenKeyExW(root, kNameSpaceKey, 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
            continue;
        }
        for (DWORD i = 0; i < 4096; i++) {
            WCHAR sub[64];
            DWORD cch = ARRAYSIZE(sub);
            LSTATUS st = RegEnumKeyExW(hKey, i, sub, &cch, nullptr, nullptr,
                                       nullptr, nullptr);
            if (st == ERROR_NO_MORE_ITEMS) break;
            if (st != ERROR_SUCCESS || sub[0] != L'{') continue;

            WCHAR clsidKey[96], appName[128];
            _snwprintf(clsidKey, ARRAYSIZE(clsidKey), L"CLSID\\%ls", sub);
            clsidKey[ARRAYSIZE(clsidKey) - 1] = 0;
            if (!ReadClassesString(clsidKey, L"System.ApplicationName", appName,
                                   ARRAYSIZE(appName))) {
                continue;
            }
            if (_wcsicmp(appName, name) != 0) continue;
            if (ClsidFilesPresent(sub)) {
                RegCloseKey(hKey);
                return true;
            }
        }
        RegCloseKey(hKey);
    }
    return false;
}

struct NameCacheEntry {
    WCHAR name[kMaxIdLen];
    bool exists;
    ULONGLONG tick;
};
static NameCacheEntry g_nameCache[16];
static int g_nameCacheNext = 0;
static SRWLOCK g_nameCacheLock = SRWLOCK_INIT;
static const ULONGLONG kNameCacheMs = 5000;

static bool AppletInstalled(const WCHAR* name) {
    size_t len = BoundedLen(name, kMaxIdLen);
    if (len == 0) return false;
    bool cacheable = len < (size_t)kMaxIdLen;
    ULONGLONG now = GetTickCount64();

    if (cacheable) {
        AcquireSRWLockExclusive(&g_nameCacheLock);
        for (auto& e : g_nameCache) {
            if (e.name[0] && now - e.tick < kNameCacheMs &&
                _wcsicmp(e.name, name) == 0) {
                bool v = e.exists;
                ReleaseSRWLockExclusive(&g_nameCacheLock);
                return v;
            }
        }
        ReleaseSRWLockExclusive(&g_nameCacheLock);
    }

    bool exists = FindApplet(name);

    if (cacheable) {
        AcquireSRWLockExclusive(&g_nameCacheLock);
        NameCacheEntry& e = g_nameCache[g_nameCacheNext];
        g_nameCacheNext = (g_nameCacheNext + 1) % ARRAYSIZE(g_nameCache);
        wcscpy(e.name, name);
        e.exists = exists;
        e.tick = now;
        ReleaseSRWLockExclusive(&g_nameCacheLock);
    }
    return exists;
}
static bool ApplicationNameOfGuid(const WCHAR* entry, WCHAR* out, DWORD cch) {
    if (wcsncmp(entry, L"::{", 3) != 0) return false;
    const WCHAR* close = wcschr(entry + 2, L'}');
    if (!close) return false;
    size_t guidLen = (size_t)(close - (entry + 2)) + 1;
    if (guidLen > 40) return false;
    WCHAR sub[96] = L"CLSID\\";
    wmemcpy(sub + 6, entry + 2, guidLen);
    sub[6 + guidLen] = 0;
    return ReadClassesString(sub, L"System.ApplicationName", out, cch);
}

static bool IsCustomApplet(const WCHAR* legacy) {
    LONG n = g_customCount;
    for (LONG i = 0; i < n; i++) {
        if (_wcsicmp(legacy, g_customApplets[i]) == 0) return true;
        WCHAR app[128];
        if (ApplicationNameOfGuid(g_customApplets[i], app, ARRAYSIZE(app)) &&
            _wcsicmp(app, legacy) == 0) {
            return true;
        }
    }
    return false;
}
static bool ShouldSuppress(const WCHAR* legacy, const WCHAR** why) {
    if (!legacy || !*legacy) {
        *why = L"no name";
        return false;
    }
    for (auto& a : g_builtIn) {
        if (_wcsicmp(legacy, a.canonical) == 0 || _wcsicmp(legacy, a.guid) == 0) {
            if (a.enabled) {
                *why = L"built-in";
                return true;
            }
            *why = L"built-in, switched off";
            return false;
        }
    }
    if (_wcsicmp(legacy, L"Microsoft.Display") == 0 && !g_displayEnabled) {
        *why = L"Display, switched off";
        return false;
    }
    if (IsCustomApplet(legacy)) {
        *why = L"custom";
        return true;
    }
    if (AppletInstalled(legacy)) {
        *why = L"classic applet installed";
        return true;
    }
    *why = L"no classic applet installed";
    return false;
}

bool MapLegacyName_hook(void* pThis, LPCWSTR legacy, LPWSTR out, UINT u, bool* changed) {
    bool r = MapLegacyName_orig(pThis, legacy, out, u, changed);
    bool ch = changed ? *changed : false;

    bool toSettings = (r && out && ch) ? ContainsMsSettings(out, 512) : false;

    bool suppress = false;
    const WCHAR* why = L"not a Settings mapping";
    if (toSettings) {
        bool prevInLog = g_inLog;
        g_inLog = true;
        suppress = ShouldSuppress(legacy, &why);
        g_inLog = prevInLog;
    }

    if (!g_inLog && InterlockedIncrement(&g_mapLogged) <= 150) {
        WCHAR outBuf[128];
        CopyForLog(out, (r && out) ? (int)ARRAYSIZE(outBuf) : 0, outBuf,
                   ARRAYSIZE(outBuf));
        g_inLog = true;
        Wh_Log(L"MAPLEGACY name=%s result=%d changed=%d new=%s -> %s (%s)",
               legacy ? legacy : L"(null)", (int)r, (int)ch, outBuf,
               !toSettings ? L"passed" : (suppress ? L"SUPPRESSED" : L"kept"),
               why);
        g_inLog = false;
    }

    /*redirect break*/
    if (suppress) {
        if (changed) *changed = false;
        if (out) *out = L'\0';/*by bye*/
        return false;
    }
    return r;
}
HRESULT (*OpenPanel_orig)(void*, LPCWSTR, LPCWSTR, IUnknown*);
HRESULT OpenPanel_hook(void* pThis, LPCWSTR name, LPCWSTR page,
                       IUnknown* site) {
    if (name && g_builtIn[5].enabled &&
        _wcsicmp(name, g_builtIn[5].canonical) == 0) {
        name = L"Microsoft.AddHardware";
    }
    return OpenPanel_orig(pThis, name, page, site);
}

const WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
    {
        {L"public: virtual long __cdecl COpenControlPanel::Open(unsigned short const *,unsigned short const *,struct IUnknown *)"},
        &OpenPanel_orig,
        OpenPanel_hook,
        true,
    },
    {
        {L"private: bool __cdecl COpenControlPanel::_MapLegacyName(unsigned short const *,unsigned short *,unsigned int,bool *)"},
        &MapLegacyName_orig,
        MapLegacyName_hook,
        true,
    },
};

static void LogOsBuild() {
    typedef LONG(WINAPI* RtlGetVersionPtr)(PRTL_OSVERSIONINFOW);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto pRtlGetVersion = ntdll
        ? (RtlGetVersionPtr)GetProcAddress(ntdll, "RtlGetVersion")
        : nullptr;
    if (!pRtlGetVersion) return;
    RTL_OSVERSIONINFOW osvi = {};
    osvi.dwOSVersionInfoSize = sizeof(osvi);
    if (pRtlGetVersion(&osvi) == 0) {
        Wh_Log(L"OS %lu.%lu build %lu", osvi.dwMajorVersion,
               osvi.dwMinorVersion, osvi.dwBuildNumber);
    }
}

/*theme cpl color and bg*/
static SRWLOCK g_uiLock = SRWLOCK_INIT;
static const void* g_uiSource = nullptr;
static char* g_uiCopy = nullptr;
static HMODULE g_themecpl = nullptr;
static char* FindBytes(char* data, size_t size, const char* text) {
    size_t n = strlen(text);
    for (size_t i = 0; i + n <= size; i++) {
        if (memcmp(data + i, text, n) == 0) return data + i;
    }
    return nullptr;
}

static void ReplacePadded(char* data, size_t size, const char* from,
                          const char* to) {
    size_t n = strlen(from), m = strlen(to);
    char* hit = m <= n ? FindBytes(data, size, from) : nullptr;
    if (!hit) return;
    memcpy(hit, to, m);
    memset(hit + m, ' ', n - m);
}

using LoadResource_t = HGLOBAL(WINAPI*)(HMODULE, HRSRC);
static LoadResource_t LoadResource_orig;
static HGLOBAL WINAPI LoadResource_hook(HMODULE module, HRSRC res) {
    HGLOBAL data = LoadResource_orig(module, res);
    if (!data || !module || !g_classicLinks ||
        module != g_themecpl) {
        return data;
    }
    DWORD size = SizeofResource(module, res);
    if (!FindBytes((char*)data, size, "ms-settings:personalization-")) {
        return data;
    }

    AcquireSRWLockExclusive(&g_uiLock);
    if (g_uiSource != data) {
        char* copy = (char*)HeapAlloc(GetProcessHeap(), 0, size);
        if (copy) {
            memcpy(copy, data, size);
            ReplacePadded(
                copy, size,
                "shellexecute=\"ms-settings:personalization-background\"",
                "navigationtargetrelative=\"pageWallpaper\"");
            ReplacePadded(copy, size,
                          "shellexecute=\"ms-settings:personalization-colors\"",
                          "navigationtargetrelative=\"pageColorization\"");
            g_uiCopy = copy;
            g_uiSource = data;
            
        }
    }
    HGLOBAL result = g_uiSource == data ? (HGLOBAL)g_uiCopy : data;
    ReleaseSRWLockExclusive(&g_uiLock);
        if (result != data) {
        LogBurst(&g_themeLogTick, L"Personalization CPL ordinary changed");
    }
    return result;
}

static void HookPersonalizationLinks() {
    if (!g_themecpl) return;
    HMODULE h = GetModuleHandleW(L"kernelbase.dll");
    auto p = h ? (LoadResource_t)GetProcAddress(h, "LoadResource") : nullptr;
    bool ok = p && WindhawkUtils::SetFunctionHook(p, LoadResource_hook,
                                                  &LoadResource_orig);
    Wh_Log(L"LoadResource hook: %d", (int)ok);
}

using AddNavLink_t = HRESULT (*)(void* self, int list, void* instance,
                                 UINT nameId, PCWSTR target, PCWSTR extra,
                                 void** link);
static AddNavLink_t AddLinkShellEx_orig;
static AddNavLink_t AddLinkControlPanel_fn;

static HRESULT AddLinkShellEx_hook(void* self, int list, void* instance,
                                   UINT nameId, PCWSTR file, PCWSTR params,
                                   void** link) {
    PCWSTR applet = nullptr;
    if (g_classicLinks && file) {
        if (_wcsicmp(file, L"ms-settings:display") == 0) {
            applet = L"Microsoft.Display";
        } else if (_wcsicmp(file, L"ms-settings:easeofaccess-narrator") == 0) {
            applet = L"Microsoft.EaseOfAccessCenter";
        }
    }
    if (applet) {
        LogBurst(&g_themeLogTick, L"Personalization CPL ordinary changed");
        return AddLinkControlPanel_fn(self, list, instance, nameId, applet,
                                      nullptr, link);
    }
    return AddLinkShellEx_orig(self, list, instance, nameId, file, params,
                               link);
}

static void HookThemeNavLinks() {
    if (!GetModuleHandleW(L"explorer.exe")) return;
    g_themecpl = LoadLibraryExW(L"themecpl.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_themecpl) return;

    const WindhawkUtils::SYMBOL_HOOK themecplDllHooks[] = {
        {
            {L"public: long __cdecl CControlPanelNavLinks::AddLinkShellEx(enum CPNAV_LIST,struct HINSTANCE__ *,unsigned int,unsigned short const *,unsigned short const *,class CControlPanelNavLink * *)"},
            &AddLinkShellEx_orig,
            AddLinkShellEx_hook,
        },
        {
            {L"public: long __cdecl CControlPanelNavLinks::AddLinkControlPanel(enum CPNAV_LIST,struct HINSTANCE__ *,unsigned int,unsigned short const *,unsigned short const *,class CControlPanelNavLink * *)"},
            &AddLinkControlPanel_fn,
        },
    };
    bool ok = WindhawkUtils::HookSymbols(g_themecpl, themecplDllHooks,
                                         ARRAYSIZE(themecplDllHooks));
    Wh_Log(L"See also links hook: %d", (int)ok);
}

void Wh_ModUninit() {
    if (g_themecpl) FreeLibrary(g_themecpl);
}
BOOL Wh_ModInit() {
    g_selfModule = ModuleOf((void*)&Wh_ModInit);
    LogOsBuild();
    LoadSettings();
    HookThemeNavLinks();
    HookPersonalizationLinks();

    HMODULE kb = GetModuleHandleW(L"kernelbase.dll");

    void* csoKb = kb ? (void*)GetProcAddress(kb, "CompareStringOrdinal") : nullptr;
    void* cso = csoKb ? csoKb : (void*)CompareStringOrdinal;
    bool csoOk = Wh_SetFunctionHook(cso, (void*)CompareStringOrdinal_hook,
                                    (void**)&CompareStringOrdinal_orig);
    Wh_Log(L"CompareStringOrdinal hook: %d at %p (%s)", (int)csoOk, cso,
           csoKb ? L"kernelbase" : L"import");

    void* fsoKb = kb ? (void*)GetProcAddress(kb, "FindStringOrdinal") : nullptr;
    void* fso = fsoKb ? fsoKb : (void*)FindStringOrdinal;
    bool fsoOk = Wh_SetFunctionHook(fso, (void*)FindStringOrdinal_hook,
                                    (void**)&FindStringOrdinal_orig);
    Wh_Log(L"FindStringOrdinal hook: %d at %p (%s)", (int)fsoOk, fso,
           fsoKb ? L"kernelbase" : L"import");

    HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    if (!shell32) {
        shell32 = LoadLibraryExW(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    bool okSym = shell32 && WindhawkUtils::HookSymbols(shell32, shell32DllHooks,
                                                      ARRAYSIZE(shell32DllHooks));
    bool mapHooked = okSym && MapLegacyName_orig != nullptr;
    Wh_Log(L"cpr loaded correct (_MapLegacyName hook: %d)", (int)mapHooked);
    Wh_Log(L"COpenControlPanel::Open hook: %d",
           (int)(okSym && OpenPanel_orig != nullptr));

    if (!csoOk && !fsoOk && !mapHooked) {
        Wh_Log(L"All hooks failed disabling the mod in this process");
        return FALSE;
    }
    return TRUE;
}
