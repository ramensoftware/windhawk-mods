// ==WindhawkMod==
// @id              remove-hide-folders-button-from-save-dialog
// @name            Remove "Hide Folders" Button from Save Dialog
// @description     Removes the "Hide Folders" button from the Save dialog footer
// @version         1.0
// @author          Kitsune
// @github          https://github.com/AromaKitsune
// @include         *
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Remove "Hide Folders" Button from Save Dialog
The "Hide Folders" button in the Save dialog footer is a leftover from the
Windows Vista era, originally intended to keep the dialog compact on
low-resolution displays by hiding the folder view. On modern high-resolution
displays, it serves little purpose and only adds clutter to the footer.

This mod removes the "Hide Folders" button from the Save dialog footer.

| Before |
| :----- |
| ![](https://raw.githubusercontent.com/AromaKitsune/My-Windhawk-Mods/main/screenshots/remove-hide-folders-button-from-save-dialog_before.png) |

| After |
| :---- |
| ![](https://raw.githubusercontent.com/AromaKitsune/My-Windhawk-Mods/main/screenshots/remove-hide-folders-button-from-save-dialog_after.png) |

## Additional tweaks (Windows 11 only)
In addition to removing the "Hide Folders" button, this mod keeps the Save
dialog's folder view permanently expanded:
* **Auto-expand hidden folder views:** If the folder view was previously
  hidden, the Save dialog opens expanded automatically.
* **Prevent hiding the folder view:** Stops the folder view from hiding when
  pressing `Alt+B` or shrinking the dialog window vertically.
* **Enforce minimum height:** Raises the Save dialog's minimum height to match
  the Open dialog's minimum folder view height.

On Windows 10, turn on **Windows 10 compatibility** in the mod settings to
disable these additional tweaks and only remove the "Hide Folders" button.

**Note:** With **Windows 10 compatibility** on, if the folder view was
previously hidden, the "Browse Folders" button is also removed. Resize the
dialog window vertically to expand it again.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- windows10Compatibility: false
  $name: Windows 10 compatibility
  $description: >-
    Disables the additional tweaks and only removes the "Hide Folders" button
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <algorithm>
#include <atomic>

struct
{
    bool windows10Compatibility;
} settings;

std::atomic<bool> g_isComDlg32DllLoaded = false;
std::atomic<HMODULE> g_hComDlg32 = nullptr;

// Hook for CFileOpenSave::_SetToggleBar (comdlg32.dll)
using SetToggleBar_t = void(__thiscall*)(void*);
SetToggleBar_t SetToggleBar_Original;
void __thiscall SetToggleBar_Hook(void* pThis)
{
}

// Hook for CFileOpenSave::_SetToggleButtonSize (comdlg32.dll)
using SetToggleButtonSize_t = void(__thiscall*)(void*);
SetToggleButtonSize_t SetToggleButtonSize_Original;
void __thiscall SetToggleButtonSize_Hook(void* pThis)
{
}

// Hook for CFileOpenSave::_CheckForMiniMode (comdlg32.dll)
using CheckForMiniMode_t = void(__thiscall*)(void*);
CheckForMiniMode_t CheckForMiniMode_Original;
void __thiscall CheckForMiniMode_Hook(void* pThis)
{
    if (settings.windows10Compatibility)
    {
        CheckForMiniMode_Original(pThis);
    }
}

// Hook for CFileOpenSave::_OnMiniModeChanging (comdlg32.dll)
using OnMiniModeChanging_t = void(__thiscall*)(void*);
OnMiniModeChanging_t OnMiniModeChanging_Original;
void __thiscall OnMiniModeChanging_Hook(void* pThis)
{
    if (settings.windows10Compatibility)
    {
        OnMiniModeChanging_Original(pThis);
    }
}

// Hook for CFileOpenSave::_OnMiniModeChanged (comdlg32.dll)
using OnMiniModeChanged_t = void(__thiscall*)(void*);
OnMiniModeChanged_t OnMiniModeChanged_Original;
void __thiscall OnMiniModeChanged_Hook(void* pThis)
{
    if (settings.windows10Compatibility)
    {
        OnMiniModeChanged_Original(pThis);
    }
}

// Hook for CFileOpenSave::_PrepareAndChangeMode (comdlg32.dll)
using PrepareAndChangeMode_t = void(__thiscall*)(void*);
PrepareAndChangeMode_t PrepareAndChangeMode_Original;
void __thiscall PrepareAndChangeMode_Hook(void* pThis)
{
    if (settings.windows10Compatibility)
    {
        PrepareAndChangeMode_Original(pThis);
    }
}

// Pointer for CFileOpenSave::GetDialogSizeMinusView (comdlg32.dll)
using GetDialogSizeMinusView_t = SIZE*(__thiscall*)(void*, SIZE*);
GetDialogSizeMinusView_t GetDialogSizeMinusView_Original;

// Pointer for CFileOpenSave::_IsNewSaveDlg (comdlg32.dll)
using IsNewSaveDlg_t = int(__thiscall*)(void*);
IsNewSaveDlg_t IsNewSaveDlg_Original;

// Hook for CFileOpenSave::s_OpenSaveDlgProc (comdlg32.dll)
using OpenSaveDlgProc_t = INT_PTR(CALLBACK*)(HWND, UINT, WPARAM, LPARAM);
OpenSaveDlgProc_t OpenSaveDlgProc_Original;
INT_PTR CALLBACK OpenSaveDlgProc_Hook(HWND hDlg, UINT uMsg, WPARAM wParam,
    LPARAM lParam)
{
    INT_PTR result = OpenSaveDlgProc_Original(hDlg, uMsg, wParam, lParam);

    if (settings.windows10Compatibility || uMsg != WM_GETMINMAXINFO)
    {
        return result;
    }

    if (!IsNewSaveDlg_Original || !GetDialogSizeMinusView_Original)
    {
        return result;
    }

    auto* pMinMaxInfo = reinterpret_cast<MINMAXINFO*>(lParam);
    auto* pThis = reinterpret_cast<void*>(GetWindowLongPtrW(hDlg, DWLP_USER));
    if (!pMinMaxInfo || !pThis || !IsNewSaveDlg_Original(pThis))
    {
        return result;
    }

    SIZE dialogSizeMinusView{};
    GetDialogSizeMinusView_Original(pThis, &dialogSizeMinusView);

    if (dialogSizeMinusView.cy <= 0)
    {
        return result;
    }

    UINT uDpi = GetDpiForWindow(hDlg);
    if (uDpi == 0)
    {
        uDpi = GetDpiForSystem();
    }

    // Raise the minimum dialog height to match the Open dialog's minimum folder
    // view height
    LONG cyMinExpanded = dialogSizeMinusView.cy + MulDiv(100, uDpi, 96);
    pMinMaxInfo->ptMinTrackSize.y =
        std::max(pMinMaxInfo->ptMinTrackSize.y, cyMinExpanded);

    return result;
}

const WindhawkUtils::SYMBOL_HOOK comdlg32DllHooks[] =
{
    {
        {
            LR"(protected: void __cdecl CFileOpenSave::_SetToggleBar(void))",
            LR"(protected: void __thiscall CFileOpenSave::_SetToggleBar(void))"
        },
        &SetToggleBar_Original,
        SetToggleBar_Hook,
        false
    },
    {
        {
            LR"(protected: void __cdecl CFileOpenSave::_SetToggleButtonSize(void))",
            LR"(protected: void __thiscall CFileOpenSave::_SetToggleButtonSize(void))"
        },
        &SetToggleButtonSize_Original,
        SetToggleButtonSize_Hook,
        false
    },
    {
        {
            LR"(protected: void __cdecl CFileOpenSave::_CheckForMiniMode(void))",
            LR"(protected: void __thiscall CFileOpenSave::_CheckForMiniMode(void))"
        },
        &CheckForMiniMode_Original,
        CheckForMiniMode_Hook,
        true
    },
    {
        {
            LR"(protected: void __cdecl CFileOpenSave::_OnMiniModeChanging(void))",
            LR"(protected: void __thiscall CFileOpenSave::_OnMiniModeChanging(void))"
        },
        &OnMiniModeChanging_Original,
        OnMiniModeChanging_Hook,
        true
    },
    {
        {
            LR"(protected: void __cdecl CFileOpenSave::_OnMiniModeChanged(void))",
            LR"(protected: void __thiscall CFileOpenSave::_OnMiniModeChanged(void))"
        },
        &OnMiniModeChanged_Original,
        OnMiniModeChanged_Hook,
        true
    },
    {
        {
            LR"(protected: void __cdecl CFileOpenSave::_PrepareAndChangeMode(void))",
            LR"(protected: void __thiscall CFileOpenSave::_PrepareAndChangeMode(void))"
        },
        &PrepareAndChangeMode_Original,
        PrepareAndChangeMode_Hook,
        true
    },
    {
        {
            LR"(protected: struct tagSIZE __cdecl CFileOpenSave::GetDialogSizeMinusView(void))",
            LR"(protected: struct tagSIZE __thiscall CFileOpenSave::GetDialogSizeMinusView(void))"
        },
        &GetDialogSizeMinusView_Original,
        nullptr,
        true
    },
    {
        {
            LR"(protected: int __cdecl CFileOpenSave::_IsNewSaveDlg(void))",
            LR"(protected: int __thiscall CFileOpenSave::_IsNewSaveDlg(void))"
        },
        &IsNewSaveDlg_Original,
        nullptr,
        true
    },
    {
        {
            LR"(public: static __int64 __cdecl CFileOpenSave::s_OpenSaveDlgProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))",
            LR"(public: static int __stdcall CFileOpenSave::s_OpenSaveDlgProc(struct HWND__ *,unsigned int,unsigned int,long))"
        },
        &OpenSaveDlgProc_Original,
        OpenSaveDlgProc_Hook,
        true
    }
};

// Helper: Hook symbols in comdlg32.dll
bool HookComDlg32DllSymbols(HMODULE hComDlg32)
{
    if (!WindhawkUtils::HookSymbols(hComDlg32, comdlg32DllHooks,
            ARRAYSIZE(comdlg32DllHooks)))
    {
        Wh_Log(L"Failed to hook symbols in comdlg32.dll");
        return false;
    }

    return true;
}

// Helper: Apply hooks once comdlg32.dll is loaded into the process
void HookComDlg32DllIfLoaded()
{
    if (g_isComDlg32DllLoaded.load(std::memory_order_relaxed))
    {
        return;
    }

    HMODULE hComDlg32 = nullptr;
    if (!GetModuleHandleExW(0, L"comdlg32.dll", &hComDlg32))
    {
        return;
    }

    if (g_isComDlg32DllLoaded.exchange(true))
    {
        FreeLibrary(hComDlg32);
        return;
    }

    Wh_Log(L"Loaded comdlg32.dll");

    if (!HookComDlg32DllSymbols(hComDlg32))
    {
        FreeLibrary(hComDlg32);
        return;
    }

    g_hComDlg32.store(hComDlg32, std::memory_order_release);
    Wh_ApplyHookOperations();
}

// Hook for LoadLibraryExW (kernelbase.dll)
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile,
    DWORD dwFlags)
{
    constexpr DWORD kResourceOnlyFlags =
        LOAD_LIBRARY_AS_DATAFILE |
        LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
        LOAD_LIBRARY_AS_IMAGE_RESOURCE;

    HMODULE hLoadedModule = LoadLibraryExW_Original(lpLibFileName, hFile,
        dwFlags);
    if (hLoadedModule && !(dwFlags & kResourceOnlyFlags))
    {
        HookComDlg32DllIfLoaded();
    }

    return hLoadedModule;
}

// Hook for ResolveDelayLoadedAPI (kernelbase.dll)
using ResolveDelayLoadedAPI_t =
    PVOID(WINAPI*)(PVOID, LPCVOID, PVOID, PVOID, PVOID, ULONG);
ResolveDelayLoadedAPI_t ResolveDelayLoadedAPI_Original;
PVOID WINAPI ResolveDelayLoadedAPI_Hook(
    PVOID pParentModuleBase,
    LPCVOID pDelayloadDescriptor,
    PVOID pFailureDllHook,
    PVOID pFailureSystemHook,
    PVOID pThunkAddress,
    ULONG ulFlags
)
{
    PVOID pResolvedProc = ResolveDelayLoadedAPI_Original(pParentModuleBase,
        pDelayloadDescriptor, pFailureDllHook, pFailureSystemHook,
        pThunkAddress, ulFlags);
    if (pResolvedProc)
    {
        HookComDlg32DllIfLoaded();
    }

    return pResolvedProc;
}

// Load settings
void LoadSettings()
{
    settings.windows10Compatibility =
        Wh_GetIntSetting(L"windows10Compatibility");
}

// Mod initialization
BOOL Wh_ModInit()
{
    Wh_Log(L"Init");

    LoadSettings();

    HMODULE hComDlg32 = nullptr;
    if (GetModuleHandleExW(0, L"comdlg32.dll", &hComDlg32))
    {
        g_isComDlg32DllLoaded = true;
        if (!HookComDlg32DllSymbols(hComDlg32))
        {
            FreeLibrary(hComDlg32);
            return FALSE;
        }

        g_hComDlg32.store(hComDlg32, std::memory_order_release);
        return TRUE;
    }

    HMODULE hKernelBase = GetModuleHandleW(L"kernelbase.dll");
    if (!hKernelBase)
    {
        Wh_Log(L"Failed to get handle for kernelbase.dll");
        return FALSE;
    }

    bool isLoaderHooked = false;

    auto pfnLoadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(
        GetProcAddress(hKernelBase, "LoadLibraryExW"));
    if (pfnLoadLibraryExW &&
        WindhawkUtils::SetFunctionHook(
            pfnLoadLibraryExW,
            LoadLibraryExW_Hook,
            &LoadLibraryExW_Original
        ))
    {
        isLoaderHooked = true;
    }

    auto pfnResolveDelayLoadedAPI = reinterpret_cast<ResolveDelayLoadedAPI_t>(
        GetProcAddress(hKernelBase, "ResolveDelayLoadedAPI"));
    if (pfnResolveDelayLoadedAPI &&
        WindhawkUtils::SetFunctionHook(
            pfnResolveDelayLoadedAPI,
            ResolveDelayLoadedAPI_Hook,
            &ResolveDelayLoadedAPI_Original
        ))
    {
        isLoaderHooked = true;
    }

    return isLoaderHooked ? TRUE : FALSE;
}

// Mod post-initialization
void Wh_ModAfterInit()
{
    Wh_Log(L"AfterInit");

    HookComDlg32DllIfLoaded();
}

// Mod uninitialization
void Wh_ModUninit()
{
    Wh_Log(L"Uninit");

    HMODULE hComDlg32 = g_hComDlg32.exchange(nullptr,
        std::memory_order_acq_rel);
    if (hComDlg32)
    {
        FreeLibrary(hComDlg32);
    }
}

// Reload settings
void Wh_ModSettingsChanged()
{
    LoadSettings();
}
