// ==WindhawkMod==
// @id              intel-dsa-skip-reboot-check
// @name            Intel Driver & Support Assistant: Skip Restart Check
// @description     Bypasses "Please restart your PC now to continue installing updates" in Intel® Driver & Support Assistant (Intel® DSA)
// @version         1.0
// @author          ly4096x
// @github          https://github.com/ly4096x
// @include         DSAService.exe
// @architecture    x86
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Intel® Driver & Support Assistant: Skip Restart Check

Intel® Driver & Support Assistant (Intel® DSA) can refuse to install driver
updates and show this message, sometimes even after a restart:

> Please restart your PC now to continue installing updates.

This mod bypasses that check so that DSA can start the installation.

## How it works

DSA's local service, `DSAService.exe`, treats a restart as required if either of
these registry keys exists under
`HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows\CurrentVersion`:

- `Component Based Servicing\RebootPending`
- `WindowsUpdate\Auto Update\RebootRequired`

When one exists, the service's `install` API returns `{"errorCode":1}` and nothing
is installed. The mod makes both keys look missing, only inside `DSAService.exe`.
It doesn't change the registry or any Intel files.

## Usage

Enable the mod, refresh the DSA page, and click Install again. If the message
still appears, restart the `DSAService` service.

## Limitations

- Windows still needs its pending restart. Installing drivers before restarting
  is more likely to fail, so restart as soon as you can.
- DSA can still ask for a restart when a driver installer itself requests one.
- Other DSA versions may behave differently.

## Tested on

Windows 11 version 26H2 (OS build 26300.9974) with DSA 26.2.0.7.

This mod is not affiliated with or endorsed by Intel.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <wchar.h>

static const PCWSTR kHiddenKeys[] = {
    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Component Based Servicing\\RebootPending",
    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate\\Auto Update\\RebootRequired",
};

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;

LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey,
                                  LPCWSTR lpSubKey,
                                  DWORD ulOptions,
                                  REGSAM samDesired,
                                  PHKEY phkResult) {
    if (lpSubKey) {
        for (PCWSTR hiddenKey : kHiddenKeys) {
            if (_wcsicmp(lpSubKey, hiddenKey) == 0) {
                Wh_Log(L"Hiding key: %s", lpSubKey);
                if (phkResult) {
                    *phkResult = nullptr;
                }
                return ERROR_FILE_NOT_FOUND;
            }
        }
    }

    return RegOpenKeyExW_Original(hKey, lpSubKey, ulOptions, samDesired,
                                  phkResult);
}

BOOL Wh_ModInit() {
    // advapi32 forwards to kernelbase, so hook the real implementation
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    void* target =
        kernelBase ? (void*)GetProcAddress(kernelBase, "RegOpenKeyExW") : nullptr;
    if (!target) {
        Wh_Log(L"RegOpenKeyExW not found");
        return FALSE;
    }

    return Wh_SetFunctionHook(target, (void*)RegOpenKeyExW_Hook,
                              (void**)&RegOpenKeyExW_Original);
}
