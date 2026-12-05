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
// @compilerOptions -lshlwapi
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
- **Pure In-Memory Interception:** Hooks `LoadNameTemplate` and `_BuildLinkName` in `windows.storage.dll` without modifying the Windows Registry or leaving persistent changes when disabled.
- **Works in Native Windows 11 & ExplorerPatcher:** Supports both Windows 11 modern context menus and Windows 10 classic context menus.
- **Language Independent:** Replaces the shell's shortcut name template directly, so it works regardless of Windows display language and never truncates filenames that contain ` - ` (like `Artist - Song.mp3`).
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

#include <shlwapi.h>
#include <windhawk_utils.h>
#include <atomic>

static std::atomic<bool> g_stripExtension{true};
static std::atomic<bool> g_stripSuffix{true};

static void LoadSettings() {
    g_stripExtension.store(Wh_GetIntSetting(L"stripExtension") != 0, std::memory_order_relaxed);
    g_stripSuffix.store(Wh_GetIntSetting(L"stripSuffix") != 0, std::memory_order_relaxed);
}

// In x64 windows.storage.dll _BuildLinkName signature:
//   rcx: pszOut, edx: cchOut, r8: pszBase, r9: pszDir, [rsp+20h]: iIndex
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

static void __cdecl BuildLinkName_Hook(
    PWSTR pszOut,
    UINT cchOut,
    PCWSTR pszBase,
    PCWSTR pszDir,
    int iIndex
) {
    WCHAR szCleanBase[MAX_PATH];
    if (g_stripExtension.load(std::memory_order_relaxed) && pszBase && *pszBase) {
        wcsncpy_s(szCleanBase, pszBase, _TRUNCATE);
        PathRemoveExtensionW(szCleanBase);
        pszBase = szCleanBase;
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
