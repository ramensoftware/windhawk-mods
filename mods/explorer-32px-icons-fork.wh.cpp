// ==WindhawkMod==
// @id              explorer-32px-icons-fork
// @name            Explorer 32px Icons Fork
// @description     Makes the "Medium icons" view in Explorer 32px again, compatible with build 26x00.9725 and above
// @version         1.0.0
// @author          Anixx
// @github          https://github.com/Anixx
// @compilerOptions -lgdi32
// @include         *
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*

This is a fork of the mod `Explorer 32px Icon` by Aubymori. The original mod is not compatible with builds above
26x00.9725. The author [did not respond to the suggested fix](https://github.com/ramensoftware/windhawk-mods/issues/7211), so
this is a fork.

Below is the original description.

# Explorer 32px Icons
Beginning with Windows Vista, the "Medium icons" view (previous just "Icons") uses
icons that are 48 pixels in size, instead of the previous 32 pixel size. This mod
restores the 32 pixel size.

**This mod will only work on Windhawk v1.4 and greater.**

# IMPORTANT
You **must** be using Explorer with the SysListView32 view enabled for this mod to work.
The default DirectUI view will not work.

**Before**:

![Before](https://raw.githubusercontent.com/aubymori/images/main/explorer-32px-icons-before.png)

**After**:

![After](https://raw.githubusercontent.com/aubymori/images/main/explorer-32px-icons-after.png)

*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

/* FOLDERVIEWMODE enum */
#include <shobjidl.h>
#include <commctrl.h>

/* All of these symbols use the same calling convention,
   but it varies between x86 and x86-64 */
#ifdef _WIN64
#define CALCON __cdecl
#define SCALCON L"__cdecl"
#else
#define CALCON __thiscall
#define SCALCON L"__thiscall"
#endif

#define IDM_VIEW_MEDIUM_ICONS 28750

static BOOL IsWindowClass(HWND hwnd, LPCWSTR pszClass)
{
    WCHAR szClass[64];
    return GetClassNameW(hwnd, szClass, ARRAYSIZE(szClass)) > 0 &&
           _wcsicmp(szClass, pszClass) == 0;
}

static BOOL CALLBACK EnumChildFindListViewProc(HWND hwnd, LPARAM lParam)
{
    if (IsWindowVisible(hwnd) && IsWindowClass(hwnd, L"SHELLDLL_DefView"))
    {
        HWND hwndLV = FindWindowExW(hwnd, NULL, L"SysListView32", NULL);
        if (hwndLV && IsWindowVisible(hwndLV))
        {
            *(HWND *)lParam = hwndLV;
            return FALSE;
        }
    }
    return TRUE;
}

static HWND FindListViewInWindow(HWND hwnd)
{
    if (!hwnd)
        return NULL;

    if (IsWindowClass(hwnd, L"SysListView32"))
        return hwnd;

    if (IsWindowClass(hwnd, L"SHELLDLL_DefView"))
    {
        HWND hwndLV = FindWindowExW(hwnd, NULL, L"SysListView32", NULL);
        if (hwndLV && IsWindowVisible(hwndLV))
            return hwndLV;
    }

    HWND hwndFound = NULL;
    EnumChildWindows(hwnd, EnumChildFindListViewProc, (LPARAM)&hwndFound);
    return hwndFound;
}

static HWND FindActiveListView(void)
{
    GUITHREADINFO gti = { sizeof(gti) };
    if (GetGUIThreadInfo(GetCurrentThreadId(), &gti))
    {
        HWND hwndLV = FindListViewInWindow(gti.hwndFocus);
        if (hwndLV)
            return hwndLV;

        hwndLV = FindListViewInWindow(gti.hwndActive);
        if (hwndLV)
            return hwndLV;
    }

    HWND hwndFg = GetForegroundWindow();
    if (hwndFg)
    {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwndFg, &pid);
        if (pid == GetCurrentProcessId())
        {
            HWND hwndLV = FindListViewInWindow(hwndFg);
            if (hwndLV)
                return hwndLV;
        }
    }

    return NULL;
}

static BOOL IsListView32pxIconMode(HWND hwndListView)
{
    if (!hwndListView)
        return FALSE;

    if (SendMessageW(hwndListView, LVM_GETVIEW, 0, 0) != LV_VIEW_ICON)
        return FALSE;

    HIMAGELIST himl = (HIMAGELIST)SendMessageW(hwndListView, LVM_GETIMAGELIST, LVSIL_NORMAL, 0);
    if (!himl)
        return FALSE;

    HMODULE hComCtl = NULL;
    LONG_PTR wndProc = GetWindowLongPtrW(hwndListView, GWLP_WNDPROC);
    if (wndProc)
    {
        HMODULE hMod = NULL;
        if (GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                (LPCWSTR)wndProc,
                &hMod) && hMod)
        {
            WCHAR szPath[MAX_PATH];
            DWORD len = GetModuleFileNameW(hMod, szPath, ARRAYSIZE(szPath));
            if (len >= 12 && _wcsicmp(szPath + len - 12, L"comctl32.dll") == 0)
            {
                hComCtl = hMod;
            }
        }
    }
    if (!hComCtl)
    {
        hComCtl = GetModuleHandleW(L"comctl32.dll");
    }
    if (!hComCtl)
        return FALSE;

    typedef BOOL (WINAPI *ImageList_GetIconSize_t)(HIMAGELIST, int *, int *);
    ImageList_GetIconSize_t pImageList_GetIconSize =
        (ImageList_GetIconSize_t)GetProcAddress(hComCtl, "ImageList_GetIconSize");
    if (!pImageList_GetIconSize)
        return FALSE;

    int cx = 0, cy = 0;
    if (!pImageList_GetIconSize(himl, &cx, &cy))
        return FALSE;

    typedef UINT (WINAPI *GetDpiForWindow_t)(HWND);
    static GetDpiForWindow_t pGetDpiForWindow =
        (GetDpiForWindow_t)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");

    UINT dpi = pGetDpiForWindow ? pGetDpiForWindow(hwndListView) : 0;
    if (!dpi)
    {
        HDC hdc = GetDC(hwndListView);
        if (hdc)
        {
            dpi = GetDeviceCaps(hdc, LOGPIXELSX);
            ReleaseDC(hwndListView, hdc);
        }
    }
    if (!dpi)
        dpi = 96;

    int expectedSize = MulDiv(32, (int)dpi, 96);
    return cx == expectedSize;
}

/* Makes "Medium icons" set 32px icons. */
typedef void (* CALCON CDefView__SwitchToViewModeAndIconSize_t)(void *, FOLDERVIEWMODE, int);
CDefView__SwitchToViewModeAndIconSize_t CDefView__SwitchToViewModeAndIconSize_orig;
void CALCON CDefView__SwitchToViewModeAndIconSize_hook(
    void           *pThis,
    FOLDERVIEWMODE  mode,
    int             size
)
{
    if (mode == FVM_THUMBNAIL && size == 48)
    {
        size = 32;
    }

    return CDefView__SwitchToViewModeAndIconSize_orig(
        pThis, mode, size
    );
}

/* Make 32px icons display labels below. */
typedef void (* CALCON CListViewHost__SwitchToViewModeAndIconSizeWorker_t)(void *, FOLDERVIEWMODE, FOLDERVIEWMODE, UINT);
CListViewHost__SwitchToViewModeAndIconSizeWorker_t CListViewHost__SwitchToViewModeAndIconSizeWorker_orig;
void CALCON CListViewHost__SwitchToViewModeAndIconSizeWorker_hook(
    void           *pThis,
    FOLDERVIEWMODE  prevMode,
    FOLDERVIEWMODE  newMode,
    UINT            size
)
{
    if (newMode == FVM_SMALLICON && size == 32)
    {
        newMode = FVM_ICON;
    }

    return CListViewHost__SwitchToViewModeAndIconSizeWorker_orig(
        pThis, prevMode, newMode, size
    );
}

/* Make "Medium icons" selected when icons are 32px */
typedef BOOL (WINAPI *CheckMenuRadioItem_t)(HMENU, UINT, UINT, UINT, UINT);
CheckMenuRadioItem_t CheckMenuRadioItem_orig;
BOOL WINAPI CheckMenuRadioItem_hook(
    HMENU hmenu,
    UINT  first,
    UINT  last,
    UINT  check,
    UINT  flags
)
{
    if ((flags & MF_BYPOSITION) == 0 &&
        first <= IDM_VIEW_MEDIUM_ICONS &&
        last >= IDM_VIEW_MEDIUM_ICONS &&
        check != IDM_VIEW_MEDIUM_ICONS)
    {
        MENUITEMINFOW mii = { sizeof(mii) };
        mii.fMask = MIIM_ID;
        if (GetMenuItemInfoW(hmenu, IDM_VIEW_MEDIUM_ICONS, FALSE, &mii))
        {
            HWND hwndLV = FindActiveListView();
            if (IsListView32pxIconMode(hwndLV))
            {
                check = IDM_VIEW_MEDIUM_ICONS;
            }
        }
    }

    return CheckMenuRadioItem_orig(
        hmenu, first, last, check, flags
    );
}

BOOL Wh_ModInit(void)
{
    HMODULE hShell32 = LoadLibraryW(L"shell32.dll");
    if (!hShell32)
    {
        Wh_Log(L"Failed to load shell32.dll");
        return FALSE;
    }

    WindhawkUtils::SYMBOL_HOOK shell32dll_hooks[] = {
        {
            {
                L"private: void "
                SCALCON
                L" CDefView::_SwitchToViewModeAndIconSize(enum FOLDERVIEWMODE,int)"
            },
            &CDefView__SwitchToViewModeAndIconSize_orig,
            CDefView__SwitchToViewModeAndIconSize_hook,
            false
        },
        {
            {
                L"private: void "
                SCALCON
                L" CListViewHost::_SwitchToViewModeAndIconSizeWorker(enum FOLDERVIEWMODE,enum FOLDERVIEWMODE,unsigned int)"
            },
            &CListViewHost__SwitchToViewModeAndIconSizeWorker_orig,
            CListViewHost__SwitchToViewModeAndIconSizeWorker_hook,
            false
        }
    };

    if (!HookSymbols(hShell32, shell32dll_hooks, ARRAYSIZE(shell32dll_hooks)))
    {
        Wh_Log(L"Failed to hook one or more symbol functions");
        return FALSE;
    }

    Wh_SetFunctionHook((void *)CheckMenuRadioItem, (void *)CheckMenuRadioItem_hook, (void **)&CheckMenuRadioItem_orig);

    return TRUE;
}
