// ==WindhawkMod==
// @id              no-display-anim
// @name            No Display Change Animation
// @description     Disables the animation that plays when plugging in a new monitor on Windows 11
// @version         1.0.0
// @author          ios7jbpro
// @github          https://github.com/ios7jbpro
// @include         dwm.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# No Display Change Animation

Disables the Windows 11 display mode change animation that plays when plugging
in a new monitor.

## Important usage note

Because this mod injects into **dwm.exe**, you must add `dwm.exe` to Windhawk's
**Process inclusion list** (**Settings -> Advanced settings -> More advanced
settings -> Process inclusion list**). Without this, the mod will silently fail
to inject.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

using CreateDisplayAnimatedVisual_t =
    HRESULT(__cdecl*)(int result, void** ppVisual);

CreateDisplayAnimatedVisual_t CreateDisplayAnimatedVisual_Original;

HRESULT __cdecl CreateDisplayAnimatedVisual_Hook(int result, void** ppVisual) {
    Wh_Log(L"Suppressing display change animation (result=%d)", result);
    if (ppVisual) {
        *ppVisual = nullptr;
    }
    return S_OK;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    HMODULE udwm = GetModuleHandle(L"udwm.dll");
    if (!udwm) {
        Wh_Log(L"Failed to get udwm.dll handle");
        return FALSE;
    }

    WindhawkUtils::SYMBOL_HOOK udwmDllHooks[] = {
        {
            {
                LR"(public: static long __cdecl CDisplayModeChangeHelper::CreateDisplayAnimatedVisual(enum DisplayModeChangeResult,class CDisplayAnimatedVisual * *))",
                LR"(public: static long __cdecl CDisplayModeChangeHelper::CreateDisplayAnimatedVisual(enum DisplayModeChangeResult,class CDisplayAnimatedVisual * __ptr64 * __ptr64))",
            },
            &CreateDisplayAnimatedVisual_Original,
            CreateDisplayAnimatedVisual_Hook,
        },
    };

    if (!WindhawkUtils::HookSymbols(udwm, udwmDllHooks,
                                    ARRAYSIZE(udwmDllHooks))) {
        Wh_Log(L"Failed to hook CDisplayModeChangeHelper::CreateDisplayAnimatedVisual");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L">");
}
