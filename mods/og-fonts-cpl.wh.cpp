// ==WindhawkMod==
// @id              og-fonts-cpl
// @name            Old fonts applet
// @description     Removes the "decoupled" banner from the Fonts folder and puts back the left task links pane (Windows 11 24H2+)
// @version         0.3.0
// @author          AdmXP8
// @github          https://github.com/AdmXP8
// @include         explorer.exe
// @architecture    x86-64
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
#include <windhawk_utils.h>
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

typedef HRESULT (*GetDescription_t)(void* pThis, PWSTR* ppsz);
static GetDescription_t GetDescription_orig;

static HRESULT GetDescription_hook(void* pThis, PWSTR* ppsz) {
    if (g_settings.hideBanner) {
        if (ppsz) {
            *ppsz = nullptr;
        }
        Wh_Log(L"GetDescription: banner suppressed");
        return S_OK;
    }
    return GetDescription_orig(pThis, ppsz);
}

typedef HRESULT (*LoadUIFile_t)(HINSTANCE hModule, UINT id, PWSTR* ppszOut);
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

static HMODULE g_fontextModule;

BOOL Wh_ModInit() {
    Wh_Log(L"og-fonts-cpl: init");
    LoadSettings();

    g_fontextModule = LoadLibraryExW(L"fontext.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_fontextModule) {
        Wh_Log(L"LoadLibraryExW(fontext.dll) failed, error %lu", GetLastError());
        return FALSE;
    }

    WindhawkUtils::SYMBOL_HOOK fontextDllHooks[] = {
        {
            {LR"(public: virtual long __cdecl CFontFolderBase::GetDescription(unsigned short * *))"},
            (void**)&GetDescription_orig,
            (void*)GetDescription_hook,
        },
        {
            {LR"(long __cdecl DUI_LoadUIFileFromResources(struct HINSTANCE__ *,unsigned int,unsigned short * *))"},
            (void**)&LoadUIFile_orig,
            (void*)LoadUIFile_hook,
        },
    };

    if (!WindhawkUtils::HookSymbols(g_fontextModule, fontextDllHooks, ARRAYSIZE(fontextDllHooks))) {
        Wh_Log(L"Failed to hook fontext.dll symbols");
        FreeLibrary(g_fontextModule);
        g_fontextModule = nullptr;
        return FALSE;
    }

    Wh_Log(L"hooks set");
    return TRUE;
}

void Wh_ModUninit() {
    if (g_fontextModule) {
        FreeLibrary(g_fontextModule);
        g_fontextModule = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
