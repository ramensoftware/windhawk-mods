// ==WindhawkMod==
// @id              modern-context-menu-refresh
// @name            Modern Context Menu Refresh
// @description     Adds the native Refresh option right under Group by in the Windows 11 modern File Explorer context menu.
// @version         1.0.1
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
- Copies the native `Refresh` entry from the classic menu (the modern presenter maps the native icon).
- Works on any Windows display language and when dynamic command IDs shift (e.g. when `Undo` is present).
- Only touches background menus missing `Refresh`. No system files modified.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <windhawk_utils.h>
#include <string>

static bool GetItemInfo(HMENU menu, UINT index, MENUITEMINFOW& outMii) {
    outMii = {};
    outMii.cbSize = sizeof(outMii);
    outMii.fMask = MIIM_ID | MIIM_FTYPE | MIIM_STATE | MIIM_SUBMENU | MIIM_DATA;
    return GetMenuItemInfoW(menu, index, TRUE, &outMii) != FALSE;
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

static bool MenuContainsId(HMENU menu, UINT cmdId) {
    int count = GetMenuItemCount(menu);
    for (int i = 0; i < count; ++i) {
        MENUITEMINFOW mii{};
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_ID | MIIM_FTYPE;
        if (!GetMenuItemInfoW(menu, static_cast<UINT>(i), TRUE, &mii)) {
            continue;
        }
        if ((mii.fType & MFT_SEPARATOR) == 0 && mii.wID == cmdId) {
            return true;
        }
    }
    return false;
}

static void MaybeInjectRefresh(const wchar_t* hookName, HMENU classicMenu, HMENU miniMenu) {
    if (!classicMenu || !miniMenu) {
        return;
    }

    int classicCount = GetMenuItemCount(classicMenu);
    int miniCount = GetMenuItemCount(miniMenu);
    if (classicCount < 5 || miniCount < 4) {
        return;
    }

    // In DefView's background menu, the classic menu starts with the three
    // submenus: View, Sort by, Group by, followed by Refresh and a separator.
    // Matching by structure + exact wID avoids both display-language dependency
    // and dynamic ID shifts (e.g. when Undo/Redo items appear).
    MENUITEMINFOW c0{}, c1{}, c2{}, c3{}, c4{};
    MENUITEMINFOW m0{}, m1{}, m2{};
    if (!GetItemInfo(classicMenu, 0, c0) || !GetItemInfo(classicMenu, 1, c1) ||
        !GetItemInfo(classicMenu, 2, c2) || !GetItemInfo(classicMenu, 3, c3) ||
        !GetItemInfo(classicMenu, 4, c4)) {
        return;
    }
    if (!GetItemInfo(miniMenu, 0, m0) || !GetItemInfo(miniMenu, 1, m1) ||
        !GetItemInfo(miniMenu, 2, m2)) {
        return;
    }

    // Confirm the first 3 items are identical submenus (View / Sort by / Group by).
    if (!c0.hSubMenu || !c1.hSubMenu || !c2.hSubMenu) {
        return;
    }
    if (m0.wID != c0.wID || m1.wID != c1.wID || m2.wID != c2.wID) {
        return;
    }

    // Confirm classic[3] is a regular command (Refresh) followed by a separator.
    if ((c3.fType & MFT_SEPARATOR) != 0 || c3.hSubMenu != nullptr) {
        return;
    }
    if ((c4.fType & MFT_SEPARATOR) == 0) {
        return;
    }

    // Don't duplicate if Refresh is already present in the mini menu.
    if (MenuContainsId(miniMenu, c3.wID)) {
        return;
    }

    std::wstring refreshText;
    if (!GetMenuItemText(classicMenu, 3, refreshText)) {
        return;
    }

    MENUITEMINFOW mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_ID | MIIM_FTYPE | MIIM_STATE | MIIM_DATA | MIIM_STRING;
    mii.wID = c3.wID;
    mii.fType = c3.fType;
    mii.fState = c3.fState;
    mii.dwItemData = c3.dwItemData;
    mii.dwTypeData = refreshText.data();
    mii.cch = static_cast<UINT>(refreshText.size());

    if (InsertMenuItemW(miniMenu, 3, TRUE, &mii)) {
        Wh_Log(L"[%ls] Inserted Refresh (wID=%u) at index 3", hookName, mii.wID);
    }
}

using MenuTransform_t = HMENU*(*)(void* pThis, HMENU* outMiniMenu, HMENU classicMenu);
static MenuTransform_t TryCreateMiniMenuFromClassic_Original = nullptr;
static MenuTransform_t FilterClassicMenu_Original = nullptr;
static MenuTransform_t TryCreateMiniMenuFromClassic_Old_Original = nullptr;
static MenuTransform_t FilterClassicMenu_Old_Original = nullptr;

static HMENU* TryCreateMiniMenuFromClassic_Hook(void* pThis, HMENU* outMiniMenu, HMENU classicMenu) {
    HMENU* result = TryCreateMiniMenuFromClassic_Original(pThis, outMiniMenu, classicMenu);
    if (result && *result) {
        MaybeInjectRefresh(L"TryCreateMiniMenuFromClassic", classicMenu, *result);
    }
    return result;
}

static HMENU* FilterClassicMenu_Hook(void* pThis, HMENU* outMiniMenu, HMENU classicMenu) {
    HMENU* result = FilterClassicMenu_Original(pThis, outMiniMenu, classicMenu);
    if (result && *result) {
        MaybeInjectRefresh(L"FilterClassicMenu", classicMenu, *result);
    }
    return result;
}

static HMENU* TryCreateMiniMenuFromClassic_Old_Hook(void* pThis, HMENU* outMiniMenu, HMENU classicMenu) {
    HMENU* result = TryCreateMiniMenuFromClassic_Old_Original(pThis, outMiniMenu, classicMenu);
    if (result && *result) {
        MaybeInjectRefresh(L"Old::TryCreateMiniMenuFromClassic", classicMenu, *result);
    }
    return result;
}

static HMENU* FilterClassicMenu_Old_Hook(void* pThis, HMENU* outMiniMenu, HMENU classicMenu) {
    HMENU* result = FilterClassicMenu_Old_Original(pThis, outMiniMenu, classicMenu);
    if (result && *result) {
        MaybeInjectRefresh(L"Old::FilterClassicMenu_Old", classicMenu, *result);
    }
    return result;
}

static bool HookFileExplorerSymbols(HMODULE module) {
    // Windows.UI.FileExplorer.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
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

    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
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
