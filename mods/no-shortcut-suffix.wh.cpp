// ==WindhawkMod==
// @id              no-shortcut-suffix
// @name            Clean Shortcut Names (No "- Shortcut" & No Extension)
// @name:pl-PL      Czyste nazwy skrótów (Bez "— skrót" i rozszerzenia)
// @description     Creates clean shortcut names without the annoying "- Shortcut" ("— skrót") suffix and strips the original file extension (e.g. "mkvtoolnix-gui.exe" -> "mkvtoolnix-gui").
// @description:pl-PL Tworzy czyste nazwy skrótów bez dopisku "— skrót" oraz usuwa oryginalne rozszerzenie pliku (np. "mkvtoolnix-gui.exe" -> "mkvtoolnix-gui").
// @version         1.3
// @author          Antigravity & Jakub
// @github          https://github.com/jakubix30
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lshell32 -lshlwapi -lole32 -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Clean Shortcut Names (No "- Shortcut" & No Extension)

When you create a shortcut in Windows (via context menu "Create shortcut", Alt+Drag, Send to Desktop, or Paste shortcut), Windows by default:
1. Appends an annoying suffix: `" - Shortcut"` (or in Polish `" — skrót"`).
2. Leaves the original file extension inside the shortcut name when extensions are visible (e.g. `mkvtoolnix-gui.exe — skrót.lnk` or `so2.pdf — skrót.lnk`).

This Windhawk mod intercepts Windows Shell shortcut creation in memory and produces clean, pristine shortcut names:
- **`mkvtoolnix-gui.exe`** ➔ **`mkvtoolnix-gui`** (No `.exe` and no `— skrót`!)
- **`so2.pdf`** ➔ **`so2`**
- **`notepad.exe`** ➔ **`notepad`**
- **`My Document.docx`** ➔ **`My Document`**
- **`Documents` (folder)** ➔ **`Documents`**

### Features:
- **Accurate In-Memory Interception:** Correctly hooks `_BuildLinkName`, `Global_WindowsStorage_iUseLinkPrefix`, `LoadNameTemplate`, `BuildUniqueLinkName`, and `SHGetNewLinkInfoW`.
- **Works in Native Windows 11 & ExplorerPatcher:** Full support for both Windows 10 classic context menus (ExplorerPatcher) and Windows 11 modern context menus.
- **Multilingual Support:** Automatically recognizes and strips Polish (`" — skrót"`, `" - skrót"`), English (`" - Shortcut"`), German, French, and all standard Windows localized shortcut suffixes.
- **Collision Safe:** If a shortcut with the clean name already exists in the destination folder, it automatically numbers it safely (e.g. `mkvtoolnix-gui (2)`, `mkvtoolnix-gui (3)`).
- **Supports All Shortcut Creation Methods:**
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

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

#ifndef SHGNLI_PIDL
#define SHGNLI_PIDL 0x00000001
#endif

// Function pointer types
// Note: In x64 windows.storage.dll _BuildLinkName signature:
//   rcx: pszOut
//   edx: cchOut
//   r8:  pszBase (target filename)
//   r9:  pszDir  (destination directory)
//   [rsp+20h]: iIndex (collision / prefix flag)
typedef void (__cdecl *BuildLinkName_t)(
    PWSTR pszOut,
    UINT cchOut,
    PCWSTR pszBase,
    PCWSTR pszDir,
    int iIndex
);

typedef void (__cdecl *LoadNameTemplate_t)(
    int type,
    PWSTR pszBuf,
    ULONG cchBuf
);

typedef int (__cdecl *GetNewLinkInfo_t)(
    PCWSTR pszLinkTo,
    PCWSTR pszDir,
    PCWSTR pszTitle,
    PWSTR pszName,
    UINT cchName,
    BOOL *pfMustCopy,
    UINT uFlags
);

typedef BOOL (WINAPI *SHGetNewLinkInfoW_t)(
    LPCWSTR pszLinkTo,
    LPCWSTR pszDir,
    LPWSTR pszName,
    BOOL *pfMustCopy,
    UINT uFlags
);

typedef HRESULT (WINAPI *BuildUniqueLinkName_t)(
    void* pFolder,
    LPCWSTR pszTarget,
    DWORD dwFlags,
    LPWSTR pszOutName,
    void* pExtra
);

typedef int* (*Global_WindowsStorage_iUseLinkPrefix_t)();

// Original function pointers
static BuildLinkName_t pOriginalBuildLinkName = nullptr;
static LoadNameTemplate_t pOriginalLoadNameTemplate = nullptr;
static GetNewLinkInfo_t pOriginalGetNewLinkInfo = nullptr;
static SHGetNewLinkInfoW_t pOriginalSHGetNewLinkInfoW_Shell32 = nullptr;
static SHGetNewLinkInfoW_t pOriginalSHGetNewLinkInfoW_Storage = nullptr;
static BuildUniqueLinkName_t pOriginalBuildUniqueLinkName_Storage = nullptr;

// Registry state tracking for session safety
static BYTE g_origLinkRegBytes[4] = { 0x14, 0x00, 0x00, 0x00 };
static bool g_hasOrigLinkRegBytes = false;
static int* g_pUseLinkPrefixInternal = nullptr;
static int g_origUseLinkPrefixValue = 0x14;
static thread_local bool g_bExtStrippedInCall = false;

struct ScopedExtStripState {
    bool prev;
    ScopedExtStripState() : prev(g_bExtStrippedInCall) { g_bExtStrippedInCall = false; }
    ~ScopedExtStripState() { g_bExtStrippedInCall = prev; }
};

// ---------------------------------------------------------------------------
// Helper: Strips any localized shortcut suffix from a base name
// Examples handled: "app — skrót", "app - skrót", "app - Shortcut", "app – Shortcut"
// ---------------------------------------------------------------------------
static void StripShortcutSuffix(PWSTR psz) {
    if (!psz || !*psz) return;
    const size_t len = wcslen(psz);

    // Search backwards for space followed by dash/hyphen/em-dash followed by space
    for (int i = static_cast<int>(len) - 3; i >= 0; --i) {
        if (psz[i] == L' ' &&
            (psz[i + 1] == L'—' || psz[i + 1] == L'-' || psz[i + 1] == L'–') &&
            psz[i + 2] == L' ') {
            psz[i] = L'\0';
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// Helper: Cleans a full shortcut path: removes "- Shortcut" and file extension
// ---------------------------------------------------------------------------
static void SanitizeFinalLinkPath(PWSTR pszPath, PCWSTR pszDir, bool bAllowStripExt = true) {
    if (!pszPath || !*pszPath) return;

    const bool bStripExtension = bAllowStripExt && (Wh_GetIntSetting(L"stripExtension") != 0);
    const bool bStripSuffix = Wh_GetIntSetting(L"stripSuffix") != 0;

    PCWSTR pExt = PathFindExtensionW(pszPath);
    if (!pExt || _wcsicmp(pExt, L".lnk") != 0) return;

    PCWSTR pFileName = PathFindFileNameW(pszPath);
    if (!pFileName || !*pFileName) return;

    WCHAR szBase[MAX_PATH];
    wcscpy_s(szBase, pFileName);
    PathRemoveExtensionW(szBase); // Strip .lnk

    // Strip shortcut suffix if requested (e.g. "so2.pdf — skrót" -> "so2.pdf")
    if (bStripSuffix) {
        StripShortcutSuffix(szBase);
    }

    // Strip original target file extension once (e.g. "arke-0.11.0.exe" -> "arke-0.11.0")
    if (bStripExtension) {
        PathRemoveExtensionW(szBase);
    }

    // Always append .lnk explicitly: PathAddExtensionW skips adding ".lnk"
    // whenever szBase contains dots (e.g. "arke-0.11.0" or "CoreELEC...21.3-Omega").
    if (wcslen(szBase) + 4 < ARRAYSIZE(szBase)) {
        wcscat_s(szBase, L".lnk");
    }

    // Determine destination folder safely
    WCHAR szFolder[MAX_PATH];
    if (pszDir && *pszDir && PathIsDirectoryW(pszDir)) {
        wcscpy_s(szFolder, pszDir);
    } else {
        wcscpy_s(szFolder, pszPath);
        PathRemoveFileSpecW(szFolder);
    }

    WCHAR szFinal[MAX_PATH];
    PathCombineW(szFinal, szFolder, szBase);

    // Collision handling: if file exists and isn't the one we're replacing, number it
    if (PathFileExistsW(szFinal) && _wcsicmp(szFinal, pszPath) != 0) {
        PathRemoveExtensionW(szBase);
        for (int i = 2; i < 1000; ++i) {
            WCHAR szCandidate[MAX_PATH];
            swprintf_s(szCandidate, L"%s (%d).lnk", szBase, i);
            PathCombineW(szFinal, szFolder, szCandidate);
            if (!PathFileExistsW(szFinal)) {
                break;
            }
        }
    }

    wcsncpy_s(pszPath, MAX_PATH, szFinal, _TRUNCATE);
}

// ---------------------------------------------------------------------------
// Hook: _BuildLinkName (The exact internal engine function in windows.storage.dll)
// Correct parameter order:
//   rcx: pszOut (output buffer)
//   edx: cchOut (buffer size)
//   r8:  pszBase (target filename, e.g. "so2.pdf" or "mkvtoolnix-gui.exe")
//   r9:  pszDir  (destination directory)
//   [rsp+20h]: iIndex (collision index)
// ---------------------------------------------------------------------------
static void __cdecl BuildLinkName_Hook(
    PWSTR pszOut,
    UINT cchOut,
    PCWSTR pszBase,
    PCWSTR pszDir,
    int iIndex
) {
    WCHAR szCleanBase[MAX_PATH];
    wcscpy_s(szCleanBase, pszBase ? pszBase : L"");

    // Strip target file extension if requested:
    // e.g. "mkvtoolnix-gui.exe" -> "mkvtoolnix-gui"
    // e.g. "arke-0.11.0.exe" -> "arke-0.11.0"
    if (Wh_GetIntSetting(L"stripExtension") != 0 && szCleanBase[0]) {
        PathRemoveExtensionW(szCleanBase);
        g_bExtStrippedInCall = true;
    }

    // If stripSuffix is enabled, ensure the internal in-memory prefix flag is 0:
    if (Wh_GetIntSetting(L"stripSuffix") != 0 && g_pUseLinkPrefixInternal) {
        *g_pUseLinkPrefixInternal = 0;
    }

    if (pOriginalBuildLinkName) {
        pOriginalBuildLinkName(pszOut, cchOut, szCleanBase, pszDir, iIndex);
    }

    // Post-sanitize pszOut to strip any localized suffix without stripping the extension a second time:
    if (Wh_GetIntSetting(L"stripSuffix") != 0 && pszOut && *pszOut) {
        SanitizeFinalLinkPath(pszOut, pszDir, false);
    }
}

// ---------------------------------------------------------------------------
// Hook: LoadNameTemplate (Type 1 = Shortcut Template)
// ---------------------------------------------------------------------------
static void __cdecl LoadNameTemplate_Hook(
    int type,
    PWSTR pszBuf,
    ULONG cchBuf
) {
    if (pOriginalLoadNameTemplate) {
        pOriginalLoadNameTemplate(type, pszBuf, cchBuf);
    }

    if (type == 1 && Wh_GetIntSetting(L"stripSuffix") != 0) {
        // Return pure "%s.lnk" without "- Shortcut" / "— skrót"
        if (pszBuf && cchBuf > 8) {
            wcscpy_s(pszBuf, cchBuf, L"%s.lnk");
        }
    }
}

// ---------------------------------------------------------------------------
// Hook: _GetNewLinkInfo
// ---------------------------------------------------------------------------
static int __cdecl GetNewLinkInfo_Hook(
    PCWSTR pszLinkTo,
    PCWSTR pszDir,
    PCWSTR pszTitle,
    PWSTR pszName,
    UINT cchName,
    BOOL *pfMustCopy,
    UINT uFlags
) {
    if (!pOriginalGetNewLinkInfo) return 0;

    ScopedExtStripState stripState;
    int res = pOriginalGetNewLinkInfo(pszLinkTo, pszDir, pszTitle, pszName, cchName, pfMustCopy, uFlags);
    if (res && pszName && *pszName) {
        SanitizeFinalLinkPath(pszName, pszDir, !g_bExtStrippedInCall);
    }
    return res;
}

// ---------------------------------------------------------------------------
// Hook: BuildUniqueLinkName (Exported by windows.storage.dll)
// ---------------------------------------------------------------------------
static HRESULT WINAPI BuildUniqueLinkName_Hook(
    void* pFolder,
    LPCWSTR pszTarget,
    DWORD dwFlags,
    LPWSTR pszOutName,
    void* pExtra
) {
    if (!pOriginalBuildUniqueLinkName_Storage) return E_FAIL;

    ScopedExtStripState stripState;
    HRESULT hr = pOriginalBuildUniqueLinkName_Storage(pFolder, pszTarget, dwFlags, pszOutName, pExtra);
    if (SUCCEEDED(hr) && pszOutName && *pszOutName) {
        SanitizeFinalLinkPath(pszOutName, nullptr, !g_bExtStrippedInCall);
    }
    return hr;
}

// ---------------------------------------------------------------------------
// Hook: SHGetNewLinkInfoW (Exported by windows.storage.dll and shell32.dll)
// ---------------------------------------------------------------------------
static BOOL WINAPI SHGetNewLinkInfoW_Hook(
    LPCWSTR pszLinkTo,
    LPCWSTR pszDir,
    LPWSTR pszName,
    BOOL *pfMustCopy,
    UINT uFlags
) {
    SHGetNewLinkInfoW_t pOriginal = pOriginalSHGetNewLinkInfoW_Storage
        ? pOriginalSHGetNewLinkInfoW_Storage
        : pOriginalSHGetNewLinkInfoW_Shell32;

    if (!pOriginal) return FALSE;

    ScopedExtStripState stripState;
    BOOL res = pOriginal(pszLinkTo, pszDir, pszName, pfMustCopy, uFlags);
    if (res && pszName && *pszName) {
        SanitizeFinalLinkPath(pszName, pszDir, !g_bExtStrippedInCall);
    }
    return res;
}

// ---------------------------------------------------------------------------
// Mod Initialization
// ---------------------------------------------------------------------------
BOOL Wh_ModInit() {
    Wh_Log(L">");

    int hooksSet = 0;

    HMODULE hStorage = GetModuleHandleW(L"windows.storage.dll");
    if (!hStorage) {
        hStorage = LoadLibraryW(L"windows.storage.dll");
    }

    if (hStorage) {
        // 1. In-Memory: Override Global_WindowsStorage_iUseLinkPrefix to 0!
        Global_WindowsStorage_iUseLinkPrefix_t pfnPrefix =
            (Global_WindowsStorage_iUseLinkPrefix_t)GetProcAddress(hStorage, "Global_WindowsStorage_iUseLinkPrefix");
        if (pfnPrefix) {
            g_pUseLinkPrefixInternal = pfnPrefix();
            if (g_pUseLinkPrefixInternal) {
                g_origUseLinkPrefixValue = *g_pUseLinkPrefixInternal;
                *g_pUseLinkPrefixInternal = 0;
                Wh_Log(L"Set Global_WindowsStorage_iUseLinkPrefix from %d to 0.", g_origUseLinkPrefixValue);
                hooksSet++;
            }
        }

        // 2. Hook exported BuildUniqueLinkName
        FARPROC pProcBuln = GetProcAddress(hStorage, "BuildUniqueLinkName");
        if (pProcBuln) {
            if (Wh_SetFunctionHook(reinterpret_cast<void*>(pProcBuln),
                                   reinterpret_cast<void*>(BuildUniqueLinkName_Hook),
                                   reinterpret_cast<void**>(&pOriginalBuildUniqueLinkName_Storage))) {
                hooksSet++;
                Wh_Log(L"Hooked windows.storage!BuildUniqueLinkName successfully.");
            }

            // Direct Call Resolver: Find _BuildLinkName inside BuildUniqueLinkName at runtime
            const BYTE* pBytes = reinterpret_cast<const BYTE*>(pProcBuln);
            for (int i = 0; i < 120; ++i) {
                if (pBytes[i] == 0xE8) {
                    INT32 rel = *reinterpret_cast<const INT32*>(pBytes + i + 1);
                    void* pTarget = const_cast<void*>(reinterpret_cast<const void*>(pBytes + i + 5 + rel));
                    const BYTE* pt = reinterpret_cast<const BYTE*>(pTarget);
                    // Match standard prologue of _BuildLinkName: 0x40 0x53 0x55 0x56 0x57 0x41 0x56
                    if (pt[0] == 0x40 && pt[1] == 0x53 && pt[2] == 0x55 && pt[3] == 0x56) {
                        if (Wh_SetFunctionHook(pTarget,
                                               reinterpret_cast<void*>(BuildLinkName_Hook),
                                               reinterpret_cast<void**>(&pOriginalBuildLinkName))) {
                            hooksSet++;
                            Wh_Log(L"Directly hooked _BuildLinkName from BuildUniqueLinkName offset +0x%X.", i);
                            break;
                        }
                    }
                }
            }
        }

        // 3. Hook exported SHGetNewLinkInfoW
        FARPROC pProcSgnli = GetProcAddress(hStorage, "SHGetNewLinkInfoW");
        if (pProcSgnli) {
            if (Wh_SetFunctionHook(reinterpret_cast<void*>(pProcSgnli),
                                   reinterpret_cast<void*>(SHGetNewLinkInfoW_Hook),
                                   reinterpret_cast<void**>(&pOriginalSHGetNewLinkInfoW_Storage))) {
                hooksSet++;
                Wh_Log(L"Hooked windows.storage!SHGetNewLinkInfoW successfully.");
            }
        }

        // 4. Hook internal symbols via PDB (only if not already hooked)
        // windows.storage.dll
        WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
            {
                {
                    L"?_BuildLinkName@@YAXPEAGIPEBG1H@Z",
                    L"_BuildLinkName"
                },
                pOriginalBuildLinkName ? nullptr : &pOriginalBuildLinkName,
                pOriginalBuildLinkName ? nullptr : BuildLinkName_Hook,
                true // optional
            },
            {
                {
                    L"?LoadNameTemplate@@YAXW4TEMPLATE_TYPE@@PEAGK@Z",
                    L"LoadNameTemplate"
                },
                &pOriginalLoadNameTemplate,
                LoadNameTemplate_Hook,
                true // optional
            },
            {
                {
                    L"?_GetNewLinkInfo@@YAHPEBG00PEAGIPEAHI@Z",
                    L"_GetNewLinkInfo"
                },
                &pOriginalGetNewLinkInfo,
                GetNewLinkInfo_Hook,
                true // optional
            }
        };

        if (WindhawkUtils::HookSymbols(hStorage, symbolHooks, ARRAYSIZE(symbolHooks))) {
            hooksSet++;
            Wh_Log(L"Hooked windows.storage symbols.");
        }
    }

    // 5. Hook shell32.dll exported SHGetNewLinkInfoW
    HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
    if (hShell32) {
        FARPROC pProc = GetProcAddress(hShell32, "SHGetNewLinkInfoW");
        if (pProc) {
            if (Wh_SetFunctionHook(reinterpret_cast<void*>(pProc),
                                   reinterpret_cast<void*>(SHGetNewLinkInfoW_Hook),
                                   reinterpret_cast<void**>(&pOriginalSHGetNewLinkInfoW_Shell32))) {
                hooksSet++;
                Wh_Log(L"Hooked shell32!SHGetNewLinkInfoW successfully.");
            }
        }
    }

    // 6. Set registry "link" = 00 00 00 00 for current session
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer",
                      0,
                      KEY_QUERY_VALUE | KEY_SET_VALUE,
                      &hKey) == ERROR_SUCCESS) {
        DWORD dwType = REG_BINARY;
        DWORD dwSize = sizeof(g_origLinkRegBytes);
        if (RegQueryValueExW(hKey, L"link", nullptr, &dwType, g_origLinkRegBytes, &dwSize) == ERROR_SUCCESS) {
            g_hasOrigLinkRegBytes = true;
        }

        BYTE zeroBytes[4] = { 0, 0, 0, 0 };
        RegSetValueExW(hKey, L"link", 0, REG_BINARY, zeroBytes, sizeof(zeroBytes));
        RegCloseKey(hKey);
        Wh_Log(L"Registry link value set to 00 00 00 00 (original preserved).");
    }

    Wh_Log(L"Clean Shortcut Names mod initialized (%d hooks/patches active).", hooksSet);
    return hooksSet > 0 ? TRUE : FALSE;
}

// ---------------------------------------------------------------------------
// Mod Unload
// ---------------------------------------------------------------------------
void Wh_ModUninit() {
    Wh_Log(L">");

    // Restore in-memory prefix value
    if (g_pUseLinkPrefixInternal && g_hasOrigLinkRegBytes) {
        *g_pUseLinkPrefixInternal = g_origUseLinkPrefixValue;
    }

    // Restore registry value
    if (g_hasOrigLinkRegBytes) {
        HKEY hKey = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER,
                          L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer",
                          0,
                          KEY_SET_VALUE,
                          &hKey) == ERROR_SUCCESS) {
            RegSetValueExW(hKey, L"link", 0, REG_BINARY, g_origLinkRegBytes, sizeof(g_origLinkRegBytes));
            RegCloseKey(hKey);
            Wh_Log(L"Restored original registry link value.");
        }
    }

    Wh_Log(L"Clean Shortcut Names mod uninitialized.");
}
