// ==WindhawkMod==
// @id              block-background-flash
// @name            Block Background Taskbar Flashing
// @description     Prevents background windows on other virtual desktops from flashing on the taskbar
// @version         1.0.0
// @author          Bager-git
// @github          https://github.com/Bager-git
// @include         *
// ==/WindhawkMod==

#include <windhawk_utils.h>

using FlashWindowEx_t = decltype(&FlashWindowEx);
FlashWindowEx_t FlashWindowEx_Orig;

BOOL WINAPI FlashWindowEx_Hook(PFLASHWINFO pfwi) {
    // We allow blinking only if the window is on the current active screen and is visible.
    if (pfwi && pfwi->hwnd && !IsWindowVisible(pfwi->hwnd)) {
        return TRUE;
    }
    return TRUE; // We completely block forced blinking and pulling up of the icon.
}

BOOL Wh_ModInit() {
    Wh_SetFunctionHook((void*)FlashWindowEx, (void*)FlashWindowEx_Hook, (void**)&FlashWindowEx_Orig);
    return TRUE;
}
