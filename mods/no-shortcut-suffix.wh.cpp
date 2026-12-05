// ==WindhawkMod==
// @id              no-shortcut-suffix
// @name            Clean Shortcut Names (No "- Shortcut" & No Extension)
// @name:pl-PL      Czyste nazwy skrótów (Bez "— skrót" i rozszerzenia)
// @description     Creates clean shortcut names without the annoying "- Shortcut" ("— skrót") suffix and strips the original file extension (e.g. "mkvtoolnix-gui.exe" -> "mkvtoolnix-gui").
// @description:pl-PL Tworzy czyste nazwy skrótów bez dopisku "— skrót" oraz usuwa oryginalne rozszerzenie pliku (np. "mkvtoolnix-gui.exe" -> "mkvtoolnix-gui").
// @version         1.3.5
// @author          Jäkubix
// @github          https://github.com/jakubix30
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lshell32 -lshlwapi -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Clean Shortcut Names (No "- Shortcut" & No Extension)

When you create a shortcut in File Explorer (via context menu "Create shortcut", Alt+Drag, Send to Desktop, or Paste shortcut), Windows by default:
1. Appends a localized suffix such as `" - Shortcut"` (or `" — skrót"` in Polish).
2. Keeps the original file extension inside the shortcut name when extensions are visible (e.g. `mkvtoolnix-gui.exe — skrót.lnk` or `so2.pdf — skrót.lnk`).

This Windhawk mod intercepts Windows Shell shortcut naming in memory inside `explorer.exe` and produces clean shortcut names:
- **`mkvtoolnix-gui.exe`** ➔ **`mkvtoolnix-gui`**
- **`so2.pdf`** ➔ **`so2`**
- **`notepad.exe`** ➔ **`notepad`**
- **`My Document.docx`** ➔ **`My Document`**
- **`Documents` (folder)** ➔ **`Documents`**

### Features:
- **Pure In-Memory Interception:** Hooks shortcut naming in `windows.storage.dll` and `shell32.dll` without modifying the Windows Registry or leaving persistent changes when disabled.
- **Works in Native Windows 11 & ExplorerPatcher:** Supports both Windows 11 modern context menus and Windows 10 classic context menus.
- **Language Independent:** Replaces the shell's shortcut name template directly via `LoadNameTemplate`, so it works regardless of Windows display language and never truncates filenames that contain ` - ` (like `Artist - Song.mp3`).
- **Extension-Safe:** Respects Windows' "Hide extensions for known file types" setting, skips folders with dots (`node.js`, `v1.2.3`), and strips each file extension at most once (`arke-0.11.0.exe` ➔ `arke-0.11.0`).
- **Collision Safe:** If a shortcut with the clean name already exists (including from a different file extension, e.g. `report.pdf` and `report.docx`), Windows automatically numbers it (`report (2)`).
- **Supports File Explorer Shortcut Creation Methods:**
  - Right-click ➔ "Create shortcut" ("Utwórz skrót")
  - Right-click ➔ "Send to" ➔ "Desktop (create shortcut)"
  - Drag and drop with Alt (or right-drag ➔ "Create shortcuts here")
  - Copy and Paste Shortcut (`Ctrl+C` ➔ Right-click ➔ "Paste shortcut")
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- stripExtension: true
  $name: Strip original file extension
  $name:pl-PL: Usuń oryginalne rozszerzenie pliku
  $description: Removes original extensions like .exe, .pdf, .bat from the shortcut name (e.g. "app.exe" becomes "app").
  $description:pl-PL: Usuwa rozszerzenie pliku (np. .exe, .pdf, .bat) z nazwy skrótu (np. "program.exe" staje się "program").

- stripSuffix: true
  $name: Strip "- Shortcut" suffix
  $name:pl-PL: Usuń dopisek "- skrót"
  $description: Removes the localized shortcut suffix (" - Shortcut", " — skrót").
  $description:pl-PL: Usuwa systemowy dopisek skrótu (" - Shortcut", " — skrót").
*/
// ==/WindhawkModSettings==

#include <shlobj.h>
#include <shlwapi.h>
#include <windhawk_utils.h>
#include <atomic>

static std::atomic<bool> g_stripExtension{true};
static std::atomic<bool> g_stripSuffix{true};

static void LoadSettings() {
    g_stripExtension.store(Wh_GetIntSetting(L"stripExtension") != 0, std::memory_order_relaxed);
    g_stripSuffix.store(Wh_GetIntSetting(L"stripSuffix") != 0, std::memory_order_relaxed);
}

// Tracks nested shortcut-naming calls on the current thread.
// Outer hooks increment/decrement g_callDepth; g_extStrippedInCall is only
// cleared when returning to depth 0 so inner hooks don't cause double-stripping.
static thread_local int g_callDepth = 0;
static thread_local bool g_extStrippedInCall = false;
static thread_local bool g_targetIsDirectory = false;
static thread_local WCHAR g_targetExtension[MAX_PATH] = L"";

struct ScopedNamingCall {
    bool isOutermost;
    bool prevIsDir;
    WCHAR prevExt[MAX_PATH];

    explicit ScopedNamingCall(PCWSTR pszLinkTo = nullptr, UINT uFlags = 0)
        : isOutermost(g_callDepth == 0), prevIsDir(g_targetIsDirectory) {
        wcsncpy_s(prevExt, g_targetExtension, _TRUNCATE);
        if (isOutermost) {
            g_extStrippedInCall = false;
            g_targetIsDirectory = false;
            g_targetExtension[0] = L'\0';
        }
        ++g_callDepth;

        if (pszLinkTo) {
            WCHAR szPath[MAX_PATH] = L"";
            bool hasPath = false;
            if (uFlags & SHGNLI_PIDL) {
                hasPath = SHGetPathFromIDListW(
                    reinterpret_cast<PCIDLIST_ABSOLUTE>(pszLinkTo), szPath) != FALSE;
            } else {
                wcsncpy_s(szPath, pszLinkTo, _TRUNCATE);
                hasPath = szPath[0] != L'\0';
            }

            if (hasPath) {
                if (PathIsDirectoryW(szPath)) {
                    g_targetIsDirectory = true;
                } else {
                    PCWSTR ext = PathFindExtensionW(szPath);
                    if (ext && *ext) {
                        wcsncpy_s(g_targetExtension, ext, _TRUNCATE);
                    }
                }
            }
        }
    }

    ~ScopedNamingCall() {
        --g_callDepth;
        g_targetIsDirectory = prevIsDir;
        wcsncpy_s(g_targetExtension, prevExt, _TRUNCATE);
        if (isOutermost) {
            g_extStrippedInCall = false;
        }
    }
};

// In x64/ARM64 windows.storage.dll _BuildLinkName signature:
//   pszOut, cchOut, pszBase, pszDir, iIndex
using BuildLinkName_t = void(__cdecl*)(
    PWSTR pszOut,
    UINT cchOut,
    PCWSTR pszBase,
    PCWSTR pszDir,
    int iIndex
);
static BuildLinkName_t g_pOriginalBuildLinkName = nullptr;

using LoadNameTemplate_t = void(__cdecl*)(
    int type,
    PWSTR pszBuf,
    ULONG cchBuf
);
static LoadNameTemplate_t g_pOriginalLoadNameTemplate = nullptr;

using GetNewLinkInfo_t = int(__cdecl*)(
    PCWSTR pszLinkTo,
    PCWSTR pszDir,
    PCWSTR pszTitle,
    PWSTR pszName,
    UINT cchName,
    BOOL* pfMustCopy,
    UINT uFlags
);
static GetNewLinkInfo_t g_pOriginalGetNewLinkInfo = nullptr;

using SHGetNewLinkInfoW_t = BOOL(WINAPI*)(
    LPCWSTR pszLinkTo,
    LPCWSTR pszDir,
    LPWSTR pszName,
    BOOL* pfMustCopy,
    UINT uFlags
);
static SHGetNewLinkInfoW_t g_pOriginalSHGetNewLinkInfoW_Storage = nullptr;
static SHGetNewLinkInfoW_t g_pOriginalSHGetNewLinkInfoW_Shell32 = nullptr;

// Context-menu "Create shortcut" on Windows 11 calls BuildUniqueLinkName
// directly and may inline _BuildLinkName, bypassing both _BuildLinkName and
// _GetNewLinkInfo hooks. Keep this hook so context-menu shortcuts are handled.
using BuildUniqueLinkName_t = HRESULT(WINAPI*)(
    void* pFolder,
    LPCWSTR pszTarget,
    DWORD dwFlags,
    LPWSTR pszOutName,
    void* pExtra
);
static BuildUniqueLinkName_t g_pOriginalBuildUniqueLinkName = nullptr;

static bool AreExtensionsShown() {
    DWORD hideExt = 1;  // Windows default when value is absent
    DWORD size = sizeof(hideExt);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
            L"HideFileExt",
            RRF_RT_REG_DWORD,
            nullptr,
            &hideExt,
            &size) == ERROR_SUCCESS) {
        return hideExt == 0;
    }
    return false;
}

static bool ShouldStripExtension(PCWSTR pszBase, PCWSTR pszDir, size_t* pNewLen) {
    size_t baseLen = wcslen(pszBase);

    if (g_targetIsDirectory) {
        return false;
    }

    if (g_targetExtension[0]) {
        size_t extLen = wcslen(g_targetExtension);
        if (baseLen > extLen &&
            _wcsicmp(pszBase + baseLen - extLen, g_targetExtension) == 0) {
            *pNewLen = baseLen - extLen;
            return true;
        }
        return false;
    }

    // When target path isn't known (e.g. BuildUniqueLinkName), only strip
    // when Explorer is configured to show file extensions.
    if (!AreExtensionsShown()) {
        return false;
    }

    if (pszDir && *pszDir) {
        WCHAR szCandidate[MAX_PATH];
        if (PathCombineW(szCandidate, pszDir, pszBase)) {
            DWORD attrs = GetFileAttributesW(szCandidate);
            if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
                return false;
            }
        }
    }

    PCWSTR ext = PathFindExtensionW(pszBase);
    if (ext && *ext && ext > pszBase) {
        *pNewLen = static_cast<size_t>(ext - pszBase);
        return true;
    }
    return false;
}

static void StripExtensionFromLinkPath(PWSTR pszPath, UINT cchPath, PCWSTR pszDir) {
    if (!pszPath || !*pszPath || cchPath == 0 || g_extStrippedInCall) {
        return;
    }

    PCWSTR pLnk = PathFindExtensionW(pszPath);
    if (!pLnk || _wcsicmp(pLnk, L".lnk") != 0) {
        return;
    }

    WCHAR szDir[MAX_PATH];
    if (pszDir && *pszDir && PathIsDirectoryW(pszDir)) {
        wcsncpy_s(szDir, pszDir, _TRUNCATE);
    } else {
        wcsncpy_s(szDir, pszPath, _TRUNCATE);
        PathRemoveFileSpecW(szDir);
    }

    PCWSTR pFileName = PathFindFileNameW(pszPath);
    if (!pFileName || !*pFileName) {
        return;
    }

    WCHAR szBase[MAX_PATH];
    wcsncpy_s(szBase, pFileName, _TRUNCATE);
    PathRemoveExtensionW(szBase); // remove .lnk

    size_t newLen = 0;
    if (!ShouldStripExtension(szBase, szDir, &newLen) || newLen >= ARRAYSIZE(szBase)) {
        return;
    }
    szBase[newLen] = L'\0';

    WCHAR szCandidate[MAX_PATH];
    swprintf_s(szCandidate, L"%s.lnk", szBase);

    WCHAR szFinal[MAX_PATH];
    if (!PathCombineW(szFinal, szDir, szCandidate)) {
        return;
    }

    if (PathFileExistsW(szFinal) && _wcsicmp(szFinal, pszPath) != 0) {
        for (int i = 2; i < 1000; ++i) {
            swprintf_s(szCandidate, L"%s (%d).lnk", szBase, i);
            if (PathCombineW(szFinal, szDir, szCandidate) && !PathFileExistsW(szFinal)) {
                break;
            }
        }
    }

    wcsncpy_s(pszPath, cchPath, szFinal, _TRUNCATE);
    g_extStrippedInCall = true;
}

static void __cdecl BuildLinkName_Hook(
    PWSTR pszOut,
    UINT cchOut,
    PCWSTR pszBase,
    PCWSTR pszDir,
    int iIndex
) {
    WCHAR szCleanBase[MAX_PATH];
    if (!g_extStrippedInCall &&
        g_stripExtension.load(std::memory_order_relaxed) &&
        pszBase && *pszBase) {
        size_t newLen = 0;
        if (ShouldStripExtension(pszBase, pszDir, &newLen) && newLen < ARRAYSIZE(szCleanBase)) {
            wcsncpy_s(szCleanBase, pszBase, newLen);
            szCleanBase[newLen] = L'\0';
            pszBase = szCleanBase;
            if (g_callDepth > 0) {
                g_extStrippedInCall = true;
            }
        }
    }

    g_pOriginalBuildLinkName(pszOut, cchOut, pszBase, pszDir, iIndex);
}

static void __cdecl LoadNameTemplate_Hook(
    int type,
    PWSTR pszBuf,
    ULONG cchBuf
) {
    g_pOriginalLoadNameTemplate(type, pszBuf, cchBuf);

    constexpr int kShortcutNameTemplateType = 1;
    if (type == kShortcutNameTemplateType &&
        g_stripSuffix.load(std::memory_order_relaxed) &&
        pszBuf && cchBuf > 8) {
        wcscpy_s(pszBuf, cchBuf, L"%s.lnk");
    }
}

static int __cdecl GetNewLinkInfo_Hook(
    PCWSTR pszLinkTo,
    PCWSTR pszDir,
    PCWSTR pszTitle,
    PWSTR pszName,
    UINT cchName,
    BOOL* pfMustCopy,
    UINT uFlags
) {
    ScopedNamingCall call(pszLinkTo, uFlags);
    int res = g_pOriginalGetNewLinkInfo(
        pszLinkTo, pszDir, pszTitle, pszName, cchName, pfMustCopy, uFlags);

    if (res && g_stripExtension.load(std::memory_order_relaxed)) {
        StripExtensionFromLinkPath(pszName, cchName, pszDir);
    }
    return res;
}

static HRESULT WINAPI BuildUniqueLinkName_Hook(
    void* pFolder,
    LPCWSTR pszTarget,
    DWORD dwFlags,
    LPWSTR pszOutName,
    void* pExtra
) {
    ScopedNamingCall call;
    HRESULT hr = g_pOriginalBuildUniqueLinkName(pFolder, pszTarget, dwFlags, pszOutName, pExtra);
    if (SUCCEEDED(hr) && g_stripExtension.load(std::memory_order_relaxed)) {
        StripExtensionFromLinkPath(pszOutName, MAX_PATH, nullptr);
    }
    return hr;
}

static BOOL WINAPI SHGetNewLinkInfoW_Storage_Hook(
    LPCWSTR pszLinkTo,
    LPCWSTR pszDir,
    LPWSTR pszName,
    BOOL* pfMustCopy,
    UINT uFlags
) {
    ScopedNamingCall call(pszLinkTo, uFlags);
    BOOL res = g_pOriginalSHGetNewLinkInfoW_Storage(pszLinkTo, pszDir, pszName, pfMustCopy, uFlags);
    if (res && g_stripExtension.load(std::memory_order_relaxed)) {
        StripExtensionFromLinkPath(pszName, MAX_PATH, pszDir);
    }
    return res;
}

static BOOL WINAPI SHGetNewLinkInfoW_Shell32_Hook(
    LPCWSTR pszLinkTo,
    LPCWSTR pszDir,
    LPWSTR pszName,
    BOOL* pfMustCopy,
    UINT uFlags
) {
    ScopedNamingCall call(pszLinkTo, uFlags);
    BOOL res = g_pOriginalSHGetNewLinkInfoW_Shell32(pszLinkTo, pszDir, pszName, pfMustCopy, uFlags);
    if (res && g_stripExtension.load(std::memory_order_relaxed)) {
        StripExtensionFromLinkPath(pszName, MAX_PATH, pszDir);
    }
    return res;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Clean Shortcut Names mod v" WH_MOD_VERSION);
    LoadSettings();

    int hooksSet = 0;

    HMODULE hStorage = GetModuleHandleW(L"windows.storage.dll");
    if (!hStorage) {
        hStorage = LoadLibraryExW(L"windows.storage.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }

    if (hStorage) {
        if (auto pBuln = reinterpret_cast<BuildUniqueLinkName_t>(
                GetProcAddress(hStorage, "BuildUniqueLinkName"))) {
            if (WindhawkUtils::SetFunctionHook(
                    pBuln, BuildUniqueLinkName_Hook, &g_pOriginalBuildUniqueLinkName)) {
                hooksSet++;
            }
        }

        if (auto pSgnli = reinterpret_cast<SHGetNewLinkInfoW_t>(
                GetProcAddress(hStorage, "SHGetNewLinkInfoW"))) {
            if (WindhawkUtils::SetFunctionHook(
                    pSgnli, SHGetNewLinkInfoW_Storage_Hook, &g_pOriginalSHGetNewLinkInfoW_Storage)) {
                hooksSet++;
            }
        }

        // windows.storage.dll
        WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
            {
                {
                    L"?_BuildLinkName@@YAXPEAGIPEBG1H@Z",
                    L"_BuildLinkName",
                },
                &g_pOriginalBuildLinkName,
                BuildLinkName_Hook,
                true, // optional
            },
            {
                {
                    L"?LoadNameTemplate@@YAXW4TEMPLATE_TYPE@@PEAGK@Z",
                    L"LoadNameTemplate",
                },
                &g_pOriginalLoadNameTemplate,
                LoadNameTemplate_Hook,
                true, // optional
            },
            {
                {
                    L"?_GetNewLinkInfo@@YAHPEBG00PEAGIPEAHI@Z",
                    L"_GetNewLinkInfo",
                },
                &g_pOriginalGetNewLinkInfo,
                GetNewLinkInfo_Hook,
                true, // optional
            },
        };

        if (WindhawkUtils::HookSymbols(hStorage, symbolHooks, ARRAYSIZE(symbolHooks))) {
            hooksSet++;
        }

        // Fallback: if PDB symbol resolution didn't hook _BuildLinkName (e.g.
        // decorated name mismatch or offline symbols), resolve its direct call
        // inside BuildUniqueLinkName within windows.storage.dll module bounds.
        if (!g_pOriginalBuildLinkName) {
            if (auto pBuln = GetProcAddress(hStorage, "BuildUniqueLinkName")) {
                HMODULE hModCheck = nullptr;
                const BYTE* pBytes = reinterpret_cast<const BYTE*>(pBuln);
                for (int i = 0; i < 120; ++i) {
                    if (pBytes[i] == 0xE8) {
                        INT32 rel = *reinterpret_cast<const INT32*>(pBytes + i + 1);
                        const BYTE* pTarget = pBytes + i + 5 + rel;
                        if (GetModuleHandleExW(
                                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                    GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                reinterpret_cast<LPCWSTR>(pTarget),
                                &hModCheck) &&
                            hModCheck == hStorage &&
                            pTarget[0] == 0x40 && pTarget[1] == 0x53 &&
                            pTarget[2] == 0x55 && pTarget[3] == 0x56) {
                            if (WindhawkUtils::SetFunctionHook(
                                    reinterpret_cast<BuildLinkName_t>(const_cast<BYTE*>(pTarget)),
                                    BuildLinkName_Hook,
                                    &g_pOriginalBuildLinkName)) {
                                hooksSet++;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    if (HMODULE hShell32 = GetModuleHandleW(L"shell32.dll")) {
        FARPROC pStorageSgnli = hStorage ? GetProcAddress(hStorage, "SHGetNewLinkInfoW") : nullptr;
        FARPROC pShell32Sgnli = GetProcAddress(hShell32, "SHGetNewLinkInfoW");
        if (pShell32Sgnli && pShell32Sgnli != pStorageSgnli) {
            if (WindhawkUtils::SetFunctionHook(
                    reinterpret_cast<SHGetNewLinkInfoW_t>(pShell32Sgnli),
                    SHGetNewLinkInfoW_Shell32_Hook,
                    &g_pOriginalSHGetNewLinkInfoW_Shell32)) {
                hooksSet++;
            }
        }
    }

    return hooksSet > 0 ? TRUE : FALSE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Clean Shortcut Names mod");
}
