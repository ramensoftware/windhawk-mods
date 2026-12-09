// ==WindhawkMod==
// @id              og-fonts-cpl
// @name            Old fonts applet
// @description     Removes the "decoupled" banner from the Fonts folder and puts back the left task links pane (Windows 11 24H2+)
// @version         0.3.0
// @author          AdmXP8
// @github          https://github.com/AdmXP8
// @include         explorer.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Old fonts applet

Starting with Windows 11 24H2, the Fonts applet of Control Panel is being
"decoupled" from Control Panel. It shows a banner ("This page is being decoupled
from Fonts Control Panel...") and the left task links pane and the command bar are gone. This mod removes the banner and puts both back so the page
looks and works like it did on Windows vista to Windows 11 23H2.

## Note 

To make this page to open on control panel you have to install [Control Panel Revival](https://windhawk.net/mods/control-panel-revival) mod because this page is being redirected to settings after windows 11 24H2

## Before:

![before](https://raw.githubusercontent.com/AdmXP8/assets/main/beforefontcpl.png)

## After:

![After](https://raw.githubusercontent.com/AdmXP8/assets/main/afterfontscpl.png)

## Tested on:

Windows 11 24H2,25H2

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideBanner: true
  $name: Remove the "decoupled from Control Panel" banner
- restoreNavPane: true
  $name: Restore the left task links pane
- restoreFolderBand: false
  $name: Also restore the command bar (Organize bar)
*/
// ==/WindhawkModSettings==

#include <string>

struct {
    bool hideBanner;
    bool restoreNavPane;
    bool restoreFolderBand;
} g_settings;

static void LoadSettings() {
    g_settings.hideBanner = Wh_GetIntSetting(L"hideBanner") != 0;
    g_settings.restoreNavPane = Wh_GetIntSetting(L"restoreNavPane") != 0;
    g_settings.restoreFolderBand = Wh_GetIntSetting(L"restoreFolderBand") != 0;
}

typedef HRESULT (*GetDescription_t)(void* pThis, PWSTR* ppsz, void* a3, void* a4);
static GetDescription_t GetDescription_orig;

static HRESULT GetDescription_hook(void* pThis, PWSTR* ppsz, void* a3, void* a4) {
    if (g_settings.hideBanner) {
        if (ppsz) {
            *ppsz = nullptr;
        }
        Wh_Log(L"GetDescription: banner suppressed");
        return S_OK;
    }
    return GetDescription_orig(pThis, ppsz, a3, a4);
}

typedef HRESULT (*LoadUIFile_t)(HINSTANCE hModule, INT_PTR id, PWSTR* ppszOut);
static LoadUIFile_t LoadUIFile_orig;

static const wchar_t kNavPane[] =
    L"<ControlPanelNavPane ModuleID=\"ControlPanelNavPaneModule\" layoutpos=\"left\" />\n";

static const wchar_t kFolderBand[] =
    L"\n<Element sheet=\"CPLFolderBandStyle\" layout=\"filllayout()\" layoutpos=\"top\">\n"
    L"<TemplateBackground id=\"atom(MiddleLayer)\" />\n"
    L"<FolderBandModule ModuleID=\"FolderBandModule\" SplitButtonSheet=\"CPLSplitButtonStyle\" "
    L"TaskButtonSheet=\"CPLTaskButtonStyle\" />\n"
    L"</Element>\n";

static bool PatchLayout(std::wstring& s) {
    size_t pos = s.find(L"<InfoPane id=\"atom(InfoPane)\"");
    if (pos == std::wstring::npos) {
        Wh_Log(L"PatchLayout: InfoPane anchor not found");
        return false;
    }
    size_t end = s.find(L"/>", pos);
    if (end == std::wstring::npos) {
        Wh_Log(L"PatchLayout: InfoPane end not found");
        return false;
    }
    end += 2;

    bool changed = false;

    if (g_settings.restoreFolderBand && s.find(L"FolderBandModule") == std::wstring::npos) {
        s.insert(end, kFolderBand);
        changed = true;
        Wh_Log(L"PatchLayout: inserted FolderBandModule block");
    }
    if (g_settings.restoreNavPane && s.find(L"ControlPanelNavPane") == std::wstring::npos) {
        s.insert(pos, kNavPane);
        changed = true;
        Wh_Log(L"PatchLayout: inserted ControlPanelNavPane");
    }
    return changed;
}

static HRESULT LoadUIFile_hook(HINSTANCE hModule, INT_PTR id, PWSTR* ppszOut) {
    HRESULT hr = LoadUIFile_orig(hModule, id, ppszOut);
    if (FAILED(hr) || !ppszOut || !*ppszOut) {
        return hr;
    }
    if (!g_settings.restoreNavPane && !g_settings.restoreFolderBand) {
        return hr;
    }

    std::wstring layout(*ppszOut);
    Wh_Log(L"LoadUIFile: loaded layout, %u chars", (unsigned)layout.size());

    if (!PatchLayout(layout)) {
        return hr;
    }
    size_t bytes = (layout.size() + 1) * sizeof(WCHAR);
    PWSTR buf = (PWSTR)LocalAlloc(LMEM_FIXED | LMEM_ZEROINIT, bytes);
    if (!buf) {
        return hr;
    }
    memcpy(buf, layout.c_str(), layout.size() * sizeof(WCHAR));
    LocalFree(*ppszOut);
    *ppszOut = buf;
    Wh_Log(L"LoadUIFile: patched layout, %u chars", (unsigned)layout.size());
    return hr;
}

/*symbol*/
static void* FindSymbol(HMODULE module, PCWSTR needle) {
    WH_FIND_SYMBOL fs;
    HANDLE h = Wh_FindFirstSymbol(module, nullptr, &fs);
    if (!h) {
        Wh_Log(L"Wh_FindFirstSymbol failed (symbols not available?)");
        return nullptr;
    }

    void* result = nullptr;
    do {
        if (wcsstr(fs.symbol, needle) && !wcsstr(fs.symbol, L"thunk") &&
            !wcsstr(fs.symbol, L"`")) {
            Wh_Log(L"found symbol: %s -> %p", fs.symbol, fs.address);
            result = fs.address;
            break;
        }
    } while (Wh_FindNextSymbol(h, &fs));

    Wh_FindCloseSymbol(h);
    if (!result) {
        Wh_Log(L"symbol not found: %s", needle);
    }
    return result;
}

BOOL Wh_ModInit() {
    Wh_Log(L"fonts-cpl-restore v1.0: init");
    LoadSettings();

    /*fontext dll loaded*/
    HMODULE module = LoadLibraryExW(L"fontext.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"LoadLibraryExW(fontext.dll) failed, error %lu", GetLastError());
        return TRUE;
    }

    HMODULE pinned = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN, L"fontext.dll", &pinned)) {
        Wh_Log(L"fontext.dll loaded at %p and pinned", module);
    } else {
        Wh_Log(L"WARNING: could not pin fontext.dll, error %lu", GetLastError());
    }

    void* pDesc = FindSymbol(module, L"CFontFolderBase::GetDescription");
    void* pLoad = FindSymbol(module, L"DUI_LoadUIFileFromResources");

    if (pDesc) {
        Wh_SetFunctionHook(pDesc, (void*)GetDescription_hook, (void**)&GetDescription_orig);
    }
    if (pLoad) {
        Wh_SetFunctionHook(pLoad, (void*)LoadUIFile_hook, (void**)&LoadUIFile_orig);
    }
    Wh_Log(L"hooks set (description=%d, layout=%d)", pDesc != nullptr, pLoad != nullptr);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
