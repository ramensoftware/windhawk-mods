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
low-resolution displays by collapsing the folder view. On modern high-resolution
displays, it serves little purpose and only adds clutter to the footer.

This mod removes the "Hide Folders" button from the Save dialog footer.

| Before |
| :----- |
| ![](https://raw.githubusercontent.com/AromaKitsune/My-Windhawk-Mods/main/screenshots/remove-hide-folders-button-from-save-dialog_before.png) |

| After |
| :---- |
| ![](https://raw.githubusercontent.com/AromaKitsune/My-Windhawk-Mods/main/screenshots/remove-hide-folders-button-from-save-dialog_after.png) |

**Note:** If the folder view was previously hidden, the "Browse Folders" button
is also removed. Resize the dialog window to expand it again.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>
#include <atomic>

std::atomic<bool> g_isComDlg32DllLoaded = false;
HMODULE g_hComDlg32 = nullptr;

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

    g_hComDlg32 = hComDlg32;
    Wh_ApplyHookOperations();
}

// Hook for LoadLibraryExW (kernelbase.dll)
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile,
    DWORD dwFlags)
{
    HMODULE hLoadedModule = LoadLibraryExW_Original(lpLibFileName, hFile,
        dwFlags);
    if (hLoadedModule)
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

// Mod initialization
BOOL Wh_ModInit()
{
    Wh_Log(L"Init");

    HMODULE hComDlg32 = nullptr;
    if (GetModuleHandleExW(0, L"comdlg32.dll", &hComDlg32))
    {
        g_isComDlg32DllLoaded = true;
        if (!HookComDlg32DllSymbols(hComDlg32))
        {
            FreeLibrary(hComDlg32);
            return FALSE;
        }

        g_hComDlg32 = hComDlg32;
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

    if (g_hComDlg32)
    {
        FreeLibrary(g_hComDlg32);
    }
}
