// ==WindhawkMod==
// @id              save-bitlocker-recovery-key-anywhere
// @name            Save BitLocker Recovery Key Anywhere
// @description     Allows saving the BitLocker recovery key file to any location, including encrypted drives
// @version         1.0
// @author          Kitsune
// @github          https://github.com/AromaKitsune
// @include         BitLockerWizard.exe
// @include         BitLockerWizardElev.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Save BitLocker Recovery Key Anywhere
By default, the BitLocker Drive Encryption wizard prevents saving a recovery key
as a `.TXT` file to an encrypted drive, including cloud-synced folders located
on that drive.

This mod lifts that restriction, allowing you to save the recovery key file to
any location.

![](https://raw.githubusercontent.com/AromaKitsune/My-Windhawk-Mods/main/screenshots/save-bitlocker-recovery-key-anywhere.png)

## ⚠️ Warning: Risk of data loss
Do not keep the only copy of the recovery key on the drive it protects. If
BitLocker prompts for the recovery key (e.g., after a firmware update or TPM
change), you will not be able to access the file.

If you save a recovery key to a BitLocker-encrypted USB drive, the pre-boot
recovery screen cannot read it. You will need to unlock that USB drive on
another PC first.

To avoid losing access to your data, save the key to a cloud-synced folder and
make sure it finishes syncing, or keep another backup elsewhere.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>

thread_local bool g_inSaveToUsbDialog = false;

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

// Hook for CFveuipManagerWizardData::SaveToUSBDialog
using SaveToUSBDialog_t = HRESULT(WINAPI*)(void*, HWND);
SaveToUSBDialog_t SaveToUSBDialog_Original;
HRESULT WINAPI SaveToUSBDialog_Hook(void* pThis, HWND hParentWnd)
{
    g_inSaveToUsbDialog = true;
    HRESULT hResult = SaveToUSBDialog_Original(pThis, hParentWnd);
    g_inSaveToUsbDialog = false;
    return hResult;
}

// Hook for CFveuipManagerWizardData::IsNonBitLockerVolume
using IsNonBitLockerVolume_t = HRESULT(WINAPI*)(void*, PCWSTR);
IsNonBitLockerVolume_t IsNonBitLockerVolume_Original;
HRESULT WINAPI IsNonBitLockerVolume_Hook(void* pThis, PCWSTR pszVolumePath)
{
    if (g_inSaveToUsbDialog)
    {
        return S_OK;
    }
    return IsNonBitLockerVolume_Original(pThis, pszVolumePath);
}

const WindhawkUtils::SYMBOL_HOOK fvewizDllHooks[] =
{
    {
        { LR"(public: long __cdecl CFveuipManagerWizardData::ValidateRecoveryPasswordPath(unsigned short const *,struct HWND__ *,bool *))" },
        &ValidateRecoveryPasswordPath_Original,
        ValidateRecoveryPasswordPath_Hook,
        false
    },
    {
        { LR"(public: long __cdecl CFveuipManagerWizardData::SaveToUSBDialog(struct HWND__ *))" },
        &SaveToUSBDialog_Original,
        SaveToUSBDialog_Hook,
        true
    },
    {
        { LR"(public: long __cdecl CFveuipManagerWizardData::IsNonBitLockerVolume(unsigned short const *))" },
        &IsNonBitLockerVolume_Original,
        IsNonBitLockerVolume_Hook,
        true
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
        Wh_Log(L"Failed to hook symbols in fvewiz.dll");
        return FALSE;
    }

    return TRUE;
}
