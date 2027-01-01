// ==WindhawkMod==
// @id              snipping-tool-clipboard-fix
// @name            Snipping Tool clipboard fix
// @description     Stops Snipping Tool from freezing with the clipboard locked after a screenshot
// @version         1.0
// @author          anis
// @github          https://github.com/anis84dz
// @include         SnippingTool.exe
// @architecture    x86-64
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Snipping Tool clipboard fix

Sometimes a screenshot taken with Snipping Tool can't be pasted: the paste is
empty, or every app that uses the clipboard hangs until something unrelated
happens, such as switching virtual desktops. This mod fixes that.

![Without the mod the paste fails, with the mod it works](https://raw.githubusercontent.com/anis84dz/windhawk-mods/mod-images/snipping-tool-clipboard-fix.gif)

The bug is random, so for this recording Snipping Tool was briefly paused while
it opened the clipboard, both without and with the mod.

## What goes wrong

After a capture, Snipping Tool calls `Clipboard.Flush`. While the clipboard is
open, `windows.applicationmodel.datatransfer.dll` waits for a "picture is
ready" message with `MsgWaitForMultipleObjectsEx`, but without the
`MWMO_INPUTAVAILABLE` flag. If the message is already in the queue and was
already seen when the wait starts, it doesn't end the wait. Snipping Tool then
sleeps with the clipboard locked until any new message arrives.

## What the mod does

It adds the missing flag to that one wait, only in Snipping Tool. Nothing else
is changed, and there are no settings. If Microsoft adds the flag, the mod does
nothing.

## Notes

- Tested with Snipping Tool 11.2610.26.0 on 64-bit Windows 11 (build 26300).
  Not tested on ARM64.
- To see it working, turn on the mod's debug logging and take a screenshot. The
  log shows "Clipboard wait: MWMO_INPUTAVAILABLE added".
- Windows builds that handle Win+Shift+S without Snipping Tool don't need it.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

using MsgWaitForMultipleObjectsEx_t = decltype(&MsgWaitForMultipleObjectsEx);
MsgWaitForMultipleObjectsEx_t MsgWaitForMultipleObjectsEx_Original;

DWORD WINAPI MsgWaitForMultipleObjectsEx_Hook(DWORD count, const HANDLE* handles, DWORD ms, DWORD wakeMask, DWORD flags) {
    HMODULE caller;
    if (flags == 0 &&
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)__builtin_return_address(0), &caller) &&
        caller == GetModuleHandleW(L"windows.applicationmodel.datatransfer.dll")) {
        Wh_Log(L"Clipboard wait: MWMO_INPUTAVAILABLE added");
        flags = MWMO_INPUTAVAILABLE;
    }
    // Jump instead of call: a thread can sleep in here while the mod is unloaded, and must not return into it.
    [[clang::musttail]] return MsgWaitForMultipleObjectsEx_Original(count, handles, ms, wakeMask, flags);
}

BOOL Wh_ModInit() {
    return WindhawkUtils::SetFunctionHook(MsgWaitForMultipleObjectsEx, MsgWaitForMultipleObjectsEx_Hook,
                                          &MsgWaitForMultipleObjectsEx_Original);
}
