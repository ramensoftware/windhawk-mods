// ==WindhawkMod==
// @id              no-shortcut-suffix
// @name            Clean Shortcut Names (No "- Shortcut" & No Extension)
// @name:pl-PL      Czyste nazwy skrótów (Bez "— skrót" i rozszerzenia)
// @description     Creates clean shortcut names without the annoying "- Shortcut" ("— skrót") suffix and strips the original file extension (e.g. "mkvtoolnix-gui.exe" -> "mkvtoolnix-gui").
// @description:pl-PL Tworzy czyste nazwy skrótów bez dopisku "— skrót" oraz usuwa oryginalne rozszerzenie pliku (np. "mkvtoolnix-gui.exe" -> "mkvtoolnix-gui").
// @version         1.3
// @author          Jäkubix
// @github          https://github.com/jakubix30
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lshell32 -lshlwapi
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
- **Pure In-Memory Interception:** Hooks `LoadNameTemplate`, `_GetNewLinkInfo`, and `_BuildLinkName` in `windows.storage.dll` without modifying the Windows Registry or leaving persistent changes when disabled.
- **Works in Native Windows 11 & ExplorerPatcher:** Supports both Windows 11 modern context menus and Windows 10 classic context menus.
- **Language Independent:** Replaces the shell's shortcut name template directly, so it works regardless of Windows display language and never truncates filenames that contain ` - ` (like `Artist - Song.mp3`).
- **Extension-Safe:** Respects Windows' "Hide extensions for known file types" setting, skips folders with dots (`node.js`, `v1.2.3`), and matches the target file's real extension when available.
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

// Tracks target context on the current thread when _GetNewLinkInfo is in the
// call stack (e.g. Send To / Drag & Drop). Context-menu "Create shortcut" can
// call _BuildLinkName directly without _GetNewLinkInfo, in which case
// g_inGetNewLinkInfo stays false and BuildLinkName_Hook falls back to checking
// Explorer's show-extensions setting and directory attributes.
static thread_local bool g_inGetNewLinkInfo = false;
static thread_local bool g_targetIsDirectory = false;
static thread_local WCHAR g_targetExtension[MAX_PATH] = L"";

struct ScopedTargetContext {
    bool prevInCall;
    bool prevIsDir;
    WCHAR prevExt[MAX_PATH];

    explicit ScopedTargetContext(PCWSTR pszLinkTo, UINT uFlags)
        : prevInCall(g_inGetNewLinkInfo), prevIsDir(g_targetIsDirectory) {
        wcsncpy_s(prevExt, g_targetExtension, _TRUNCATE);
        g_inGetNewLinkInfo = true;
        g_targetIsDirectory = false;
        g_targetExtension[0] = L'\0';

        if (!pszLinkTo) {
            return;
        }

        WCHAR szPath[MAX_PATH] = L"";
        if (uFlags & SHGNLI_PIDL) {
            if (!SHGetPathFromIDListW(reinterpret_cast<PCIDLIST_ABSOLUTE>(pszLinkTo), szPath)) {
                return;
            }
        } else {
            wcsncpy_s(szPath, pszLinkTo, _TRUNCATE);
        }

        if (!szPath[0]) {
            return;
        }

        if (PathIsDirectoryW(szPath)) {
            g_targetIsDirectory = true;
            return;
        }

        PCWSTR ext = PathFindExtensionW(szPath);
        if (ext && *ext) {
            wcsncpy_s(g_targetExtension, ext, _TRUNCATE);
        }
    }

    ~ScopedTargetContext() {
        g_inGetNewLinkInfo = prevInCall;
        g_targetIsDirectory = prevIsDir;
        wcsncpy_s(g_targetExtension, prevExt, _TRUNCATE);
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

static int __cdecl GetNewLinkInfo_Hook(
    PCWSTR pszLinkTo,
    PCWSTR pszDir,
    PCWSTR pszTitle,
    PWSTR pszName,
    UINT cchName,
    BOOL* pfMustCopy,
    UINT uFlags
) {
    ScopedTargetContext scopedCtx(pszLinkTo, uFlags);
    return g_pOriginalGetNewLinkInfo(
        pszLinkTo, pszDir, pszTitle, pszName, cchName, pfMustCopy, uFlags);
}

static bool ShouldStripExtension(PCWSTR pszBase, PCWSTR pszDir, size_t* pNewLen) {
    size_t baseLen = wcslen(pszBase);

    if (g_inGetNewLinkInfo) {
        if (g_targetIsDirectory || !g_targetExtension[0]) {
            return false;
        }
        size_t extLen = wcslen(g_targetExtension);
        if (baseLen > extLen &&
            _wcsicmp(pszBase + baseLen - extLen, g_targetExtension) == 0) {
            *pNewLen = baseLen - extLen;
            return true;
        }
        return false;
    }

    // Direct _BuildLinkName call (e.g. context-menu "Create shortcut"):
    // Only strip when Explorer is configured to show file extensions.
    SHELLSTATEW ss{};
    SHGetSetSettings(&ss, SSF_SHOWEXTENSIONS, FALSE);
    if (!ss.fShowExtensions) {
        return false;
    }

    // Skip folders with dots (e.g. "node.js", "v1.2.3") when creating in-place.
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

static void __cdecl BuildLinkName_Hook(
    PWSTR pszOut,
    UINT cchOut,
    PCWSTR pszBase,
    PCWSTR pszDir,
    int iIndex
) {
    WCHAR szCleanBase[MAX_PATH];
    if (g_stripExtension.load(std::memory_order_relaxed) && pszBase && *pszBase) {
        size_t newLen = 0;
        if (ShouldStripExtension(pszBase, pszDir, &newLen) && newLen < ARRAYSIZE(szCleanBase)) {
            wcsncpy_s(szCleanBase, pszBase, newLen);
            szCleanBase[newLen] = L'\0';
            pszBase = szCleanBase;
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

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Clean Shortcut Names mod v" WH_MOD_VERSION);
    LoadSettings();

    HMODULE hStorage = GetModuleHandleW(L"windows.storage.dll");
    if (!hStorage) {
        hStorage = LoadLibraryExW(L"windows.storage.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!hStorage) {
        Wh_Log(L"Failed to load windows.storage.dll");
        return FALSE;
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
        },
        {
            {
                L"?LoadNameTemplate@@YAXW4TEMPLATE_TYPE@@PEAGK@Z",
                L"LoadNameTemplate",
            },
            &g_pOriginalLoadNameTemplate,
            LoadNameTemplate_Hook,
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

    if (!WindhawkUtils::HookSymbols(hStorage, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"Failed to hook windows.storage.dll symbols");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Clean Shortcut Names mod");
}
