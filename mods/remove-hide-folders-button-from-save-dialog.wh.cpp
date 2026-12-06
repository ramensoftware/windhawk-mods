// ==WindhawkMod==
// @id              remove-hide-folders-button-from-save-dialog
// @name            Remove "Hide Folders" Button from Save Dialog
// @description     Removes the "Hide Folders" button, the most useless button in the Save dialog
// @version         1.0-beta.3
// @author          Kitsune
// @github          https://github.com/AromaKitsune
// @include         notepad*.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Remove "Hide Folders" Button from Save Dialog
The "Hide Folders" button in the Save dialog footer is a leftover from the
Windows Vista era, originally intended to keep the dialog compact on
low-resolution displays by collapsing the folder view. On modern high-resolution
displays, it serves little purpose and only adds clutter to the footer.

This mod removes the most useless button from the Save dialog footer.

| Before |
| :----- |
| ![](https://raw.githubusercontent.com/AromaKitsune/My-Windhawk-Mods/main/screenshots/remove-hide-folders-button-from-save-dialog_before.png) |

| After |
| :---- |
| ![](https://raw.githubusercontent.com/AromaKitsune/My-Windhawk-Mods/main/screenshots/remove-hide-folders-button-from-save-dialog_after.png) |
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>

// Hook for CFileOpenSave::_SetToggleBar
using SetToggleBar_t = void(__thiscall*)(void*);
SetToggleBar_t SetToggleBar_Original;
void __thiscall SetToggleBar_Hook(void* pThis)
{
    return;
}

// Hook for CFileOpenSave::_SetToggleButtonSize
using SetToggleButtonSize_t = void(__thiscall*)(void*);
SetToggleButtonSize_t SetToggleButtonSize_Original;
void __thiscall SetToggleButtonSize_Hook(void* pThis)
{
    return;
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

// Mod initialization
BOOL Wh_ModInit()
{
    Wh_Log(L"Init");

    HMODULE hComDlg32 = LoadLibraryExW(L"comdlg32.dll", nullptr,
        LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hComDlg32)
    {
        Wh_Log(L"Failed to load comdlg32.dll");
        return FALSE;
    }

    if (!WindhawkUtils::HookSymbols(hComDlg32, comdlg32DllHooks,
            ARRAYSIZE(comdlg32DllHooks)))
    {
        Wh_Log(L"Failed to hook symbols in comdlg32.dll");
        return FALSE;
    }

    return TRUE;
}
