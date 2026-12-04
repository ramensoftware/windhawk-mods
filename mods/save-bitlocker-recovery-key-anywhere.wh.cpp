// ==WindhawkMod==
// @id              save-bitlocker-recovery-key-anywhere
// @name            Save BitLocker Recovery Key Anywhere
// @description     Allows saving the BitLocker recovery key file to any location, including encrypted drives
// @version         1.0
// @author          Kitsune
// @github          https://github.com/AromaKitsune
// @include         BitLockerWizardElev.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Save BitLocker Recovery Key Anywhere
By default, the BitLocker Drive Encryption wizard prevents saving a recovery key
as a TXT file to an encrypted drive, including cloud-synced folders located on
that drive.

This mod lifts that restriction, allowing you to save the recovery key file to
any location.

![](https://raw.githubusercontent.com/AromaKitsune/My-Windhawk-Mods/main/screenshots/save-bitlocker-recovery-key-anywhere.png)
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>

#define VALIDATE_RECOVERY_PASSWORD_PATH L"public: long __cdecl CFveuipManagerWizardData::ValidateRecoveryPasswordPath(unsigned short const *,struct HWND__ *,bool *)"

// Hook for CFveuipManagerWizardData::ValidateRecoveryPasswordPath
using ValidateRecoveryPasswordPath_t =
    HRESULT(WINAPI*)(void*, PCWSTR, HWND, bool*);
ValidateRecoveryPasswordPath_t ValidateRecoveryPasswordPath_Original;
HRESULT WINAPI ValidateRecoveryPasswordPath_Hook(void* pThis,
    PCWSTR pszFilePath, HWND hParentWnd, bool* pIsPathValid)
{
    if (pIsPathValid)
    {
        *pIsPathValid = true;
    }
    return S_OK;
}

const WindhawkUtils::SYMBOL_HOOK fvewizDllHooks[] =
{
    {
        { VALIDATE_RECOVERY_PASSWORD_PATH },
        &ValidateRecoveryPasswordPath_Original,
        ValidateRecoveryPasswordPath_Hook,
        false
    }
};

// Mod initialization
BOOL Wh_ModInit()
{
    Wh_Log(L"Init");

    HMODULE hFveWiz = LoadLibraryExW(L"fvewiz.dll", nullptr,
        LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hFveWiz)
    {
        Wh_Log(L"Failed to load fvewiz.dll");
        return FALSE;
    }

    if (!WindhawkUtils::HookSymbols(hFveWiz, fvewizDllHooks,
            ARRAYSIZE(fvewizDllHooks)))
    {
        Wh_Log(
            L"Failed to hook "
            L"CFveuipManagerWizardData::ValidateRecoveryPasswordPath in "
            L"fvewiz.dll"
        );
        return FALSE;
    }

    return TRUE;
}
