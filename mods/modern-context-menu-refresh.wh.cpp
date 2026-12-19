// ==WindhawkMod==
// @id              modern-context-menu-refresh
// @name            Modern Context Menu Refresh
// @description     Adds the native Refresh option right under Group by in the Windows 11 modern File Explorer context menu.
// @version         1.0.0
// @author          lufylon
// @github          https://github.com/chohaibsoufiane
// @include         explorer.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Modern Context Menu Refresh

Adds the native **Refresh** option right under **Group by** in the Windows 11 modern File Explorer context menu (This PC and folder backgrounds).

![Before and After](https://raw.githubusercontent.com/chohaibsoufiane/windhawk-mod-assets/main/modern-context-menu-refresh/comparison.png)

- Hooks `Windows.UI.FileExplorer.dll` inside `explorer.exe` (`ContextMenuPresenter_Old` and `ContextMenuPresenter`).
- Copies the native `Refresh` entry from the classic menu (original icon and behavior).
- Only touches background menus missing `Refresh`. No system files modified.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <windhawk_utils.h>
#include <cwctype>
#include <string>

static std::wstring NormalizeMenuLabel(const WCHAR* raw) {
    if (!raw) {
        return {};
    }
    std::wstring out;
    for (const WCHAR* p = raw; *p && *p != L'\t'; ++p) {
        if (*p == L'&') {
            if (*(p + 1) == L'&') {
                out.push_back(L'&');
                ++p;
            }
            continue;
        }
        out.push_back(static_cast<WCHAR>(std::towlower(*p)));
    }
    while (!out.empty() && std::iswspace(out.back())) {
        out.pop_back();
    }
    return out;
}

static bool GetMenuItemText(HMENU menu, UINT index, std::wstring& outText) {
    outText.clear();
    MENUITEMINFOW mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_STRING | MIIM_FTYPE;
    if (!GetMenuItemInfoW(menu, index, TRUE, &mii)) {
        return false;
    }
    if ((mii.fType & MFT_SEPARATOR) != 0 || mii.cch == 0) {
        return false;
    }
    outText.resize(mii.cch + 1);
    mii.dwTypeData = outText.data();
    mii.cch += 1;
    if (!GetMenuItemInfoW(menu, index, TRUE, &mii)) {
        outText.clear();
        return false;
    }
    outText.resize(mii.cch);
    return true;
}

static void MaybeInjectRefresh(const wchar_t* hookName, HMENU classicMenu, HMENU miniMenu) {
    if (!classicMenu || !miniMenu) {
        return;
    }

    int miniCount = GetMenuItemCount(miniMenu);
    if (miniCount <= 0) {
        return;
    }

    int groupByIdx = -1;
    int sortByIdx = -1;
    int viewIdx = -1;

    std::wstring text;
    for (int i = 0; i < miniCount; ++i) {
        if (!GetMenuItemText(miniMenu, static_cast<UINT>(i), text)) {
            continue;
        }
        std::wstring norm = NormalizeMenuLabel(text.c_str());
        if (norm == L"refresh") {
            return;
        }
        if (norm == L"group by") {
            groupByIdx = i;
        } else if (norm == L"sort by") {
            sortByIdx = i;
        } else if (norm == L"view") {
            viewIdx = i;
        }
    }

    int anchorIdx = groupByIdx >= 0 ? groupByIdx : (sortByIdx >= 0 ? sortByIdx : viewIdx);
    if (anchorIdx < 0) {
        return;
    }

    int classicCount = GetMenuItemCount(classicMenu);
    int refreshIdx = -1;
    std::wstring refreshRawText;
    for (int i = 0; i < classicCount; ++i) {
        if (!GetMenuItemText(classicMenu, static_cast<UINT>(i), text)) {
            continue;
        }
        if (NormalizeMenuLabel(text.c_str()) == L"refresh") {
            refreshIdx = i;
            refreshRawText = text;
            break;
        }
    }

    if (refreshIdx < 0) {
        return;
    }

    MENUITEMINFOW mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_ID | MIIM_FTYPE | MIIM_STATE | MIIM_DATA;
    if (!GetMenuItemInfoW(classicMenu, static_cast<UINT>(refreshIdx), TRUE, &mii)) {
        return;
    }

    mii.fMask |= MIIM_STRING;
    mii.dwTypeData = refreshRawText.data();
    mii.cch = static_cast<UINT>(refreshRawText.size());

    UINT insertPos = static_cast<UINT>(anchorIdx + 1);
    if (InsertMenuItemW(miniMenu, insertPos, TRUE, &mii)) {
        Wh_Log(L"[%ls] Inserted Refresh (wID=%u) at index %u", hookName, mii.wID, insertPos);
    }
}

using MenuTransform_t = HMENU*(__fastcall*)(void* pThis, HMENU* outMiniMenu, HMENU classicMenu);
static MenuTransform_t TryCreateMiniMenuFromClassic_Original = nullptr;
static MenuTransform_t FilterClassicMenu_Original = nullptr;
static MenuTransform_t TryCreateMiniMenuFromClassic_Old_Original = nullptr;
static MenuTransform_t FilterClassicMenu_Old_Original = nullptr;

static HMENU* __fastcall TryCreateMiniMenuFromClassic_Hook(void* pThis, HMENU* outMiniMenu, HMENU classicMenu) {
    HMENU* result = TryCreateMiniMenuFromClassic_Original(pThis, outMiniMenu, classicMenu);
    if (result && *result) {
        MaybeInjectRefresh(L"TryCreateMiniMenuFromClassic", classicMenu, *result);
    }
    return result;
}

static HMENU* __fastcall FilterClassicMenu_Hook(void* pThis, HMENU* outMiniMenu, HMENU classicMenu) {
    HMENU* result = FilterClassicMenu_Original(pThis, outMiniMenu, classicMenu);
    if (result && *result) {
        MaybeInjectRefresh(L"FilterClassicMenu", classicMenu, *result);
    }
    return result;
}

static HMENU* __fastcall TryCreateMiniMenuFromClassic_Old_Hook(void* pThis, HMENU* outMiniMenu, HMENU classicMenu) {
    HMENU* result = TryCreateMiniMenuFromClassic_Old_Original(pThis, outMiniMenu, classicMenu);
    if (result && *result) {
        MaybeInjectRefresh(L"Old::TryCreateMiniMenuFromClassic", classicMenu, *result);
    }
    return result;
}

static HMENU* __fastcall FilterClassicMenu_Old_Hook(void* pThis, HMENU* outMiniMenu, HMENU classicMenu) {
    HMENU* result = FilterClassicMenu_Old_Original(pThis, outMiniMenu, classicMenu);
    if (result && *result) {
        MaybeInjectRefresh(L"Old::FilterClassicMenu_Old", classicMenu, *result);
    }
    return result;
}

static bool HookFileExplorerSymbols(HMODULE module) {
    // Windows.UI.FileExplorer.dll
    WindhawkUtils::SYMBOL_HOOK windowsUiFileExplorerDllHooks[] = {
        {
            {
                LR"(public: class wil::unique_any_t<class wil::details::unique_storage<struct wil::details::resource_policy<struct HMENU__ *,int (__cdecl*)(struct HMENU__ *),&int __cdecl DestroyMenu(struct HMENU__ *),struct wistd::integral_constant<unsigned __int64,0>,struct HMENU__ *,struct HMENU__ *,0,std::nullptr_t> > > __cdecl ContextMenuPresenter::TryCreateMiniMenuFromClassic(struct HMENU__ *))",
            },
            &TryCreateMiniMenuFromClassic_Original,
            TryCreateMiniMenuFromClassic_Hook,
            true,
        },
        {
            {
                LR"(private: class wil::unique_any_t<class wil::details::unique_storage<struct wil::details::resource_policy<struct HMENU__ *,int (__cdecl*)(struct HMENU__ *),&int __cdecl DestroyMenu(struct HMENU__ *),struct wistd::integral_constant<unsigned __int64,0>,struct HMENU__ *,struct HMENU__ *,0,std::nullptr_t> > > __cdecl ContextMenuPresenter::FilterClassicMenu(struct HMENU__ *))",
            },
            &FilterClassicMenu_Original,
            FilterClassicMenu_Hook,
            true,
        },
        {
            {
                LR"(public: class wil::unique_any_t<class wil::details::unique_storage<struct wil::details::resource_policy<struct HMENU__ *,int (__cdecl*)(struct HMENU__ *),&int __cdecl DestroyMenu(struct HMENU__ *),struct wistd::integral_constant<unsigned __int64,0>,struct HMENU__ *,struct HMENU__ *,0,std::nullptr_t> > > __cdecl ContextMenuPresenter_Old::TryCreateMiniMenuFromClassic(struct HMENU__ *))",
            },
            &TryCreateMiniMenuFromClassic_Old_Original,
            TryCreateMiniMenuFromClassic_Old_Hook,
            true,
        },
        {
            {
                LR"(private: class wil::unique_any_t<class wil::details::unique_storage<struct wil::details::resource_policy<struct HMENU__ *,int (__cdecl*)(struct HMENU__ *),&int __cdecl DestroyMenu(struct HMENU__ *),struct wistd::integral_constant<unsigned __int64,0>,struct HMENU__ *,struct HMENU__ *,0,std::nullptr_t> > > __cdecl ContextMenuPresenter_Old::FilterClassicMenu_Old(struct HMENU__ *))",
            },
            &FilterClassicMenu_Old_Original,
            FilterClassicMenu_Old_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, windowsUiFileExplorerDllHooks,
                                    ARRAYSIZE(windowsUiFileExplorerDllHooks))) {
        Wh_Log(L"HookSymbols failed for Windows.UI.FileExplorer.dll");
        return false;
    }

    if (!TryCreateMiniMenuFromClassic_Original &&
        !FilterClassicMenu_Original &&
        !TryCreateMiniMenuFromClassic_Old_Original &&
        !FilterClassicMenu_Old_Original) {
        Wh_Log(L"No supported ContextMenuPresenter symbols found");
        return false;
    }

    Wh_Log(L"Hooked Windows.UI.FileExplorer.dll (New=%d/%d, Old=%d/%d)",
           TryCreateMiniMenuFromClassic_Original != nullptr,
           FilterClassicMenu_Original != nullptr,
           TryCreateMiniMenuFromClassic_Old_Original != nullptr,
           FilterClassicMenu_Old_Original != nullptr);
    return true;
}

BOOL Wh_ModInit() {
    HMODULE module = GetModuleHandleW(L"Windows.UI.FileExplorer.dll");
    if (!module) {
        module = LoadLibraryExW(L"Windows.UI.FileExplorer.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!module) {
        Wh_Log(L"Failed to get Windows.UI.FileExplorer.dll (err=%lu)", GetLastError());
        return FALSE;
    }
    return HookFileExplorerSymbols(module);
}

void Wh_ModUninit() {
}
