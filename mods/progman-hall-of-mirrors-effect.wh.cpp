// ==WindhawkMod==
// @id              progman-hall-of-mirrors-effect
// @name            Progman hall of mirrors effect
// @description     Changes the transparency of the Program Manager (progman for short) which in return, makes a hall of mirrors effect.
// @version         1.0.0
// @author          gloomy
// @github          https://github.com/0gloomy
// @include         explorer.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Experimental Windhawk mod targeting `Progman` directly in `explorer.exe`.
Logs target `HWND` handles and Win32 call results to `OutputDebugString` (`DbgViewMini`).

It is recommended to disable a performance setting for the effect to work best:
1. Hit `Windows + R`
2. Type `SystemPropertiesPerformance`
3. Hit `Enter`
4. Disable the `Show  shadows under windows`
5. Click the `Apply` button
6. Now you can close the window.

Sadly, you can't:
1. Screenshot the effect
2. Record the effect
You can only do it with a mobile device.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- transparency: 50
  $name: Transparency (%)
  $description: 0 = opaque (alpha 255), 100 = transparent (alpha 0)
*/
// ==/WindhawkModSettings==

#include <windows.h>

namespace {

struct ModSettings {
    int transparency = 50;
} g_settings;

HWND g_lastTarget = nullptr;

BYTE PctToAlpha(int pct) {
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    return static_cast<BYTE>(((100 - pct) * 255 + 50) / 100);
}

HWND FindProgmanWindow() {
    HWND hwnd = FindWindowW(L"Progman", L"Program Manager");
    if (!hwnd) {
        hwnd = FindWindowW(L"Progman", nullptr);
    }
    return hwnd;
}

void RestoreWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return;
    }

    SetLastError(0);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (exStyle == 0 && GetLastError() != 0) {
        Wh_Log(L"RestoreWindow: GetWindowLongPtrW failed on 0x%p, err=%lu", hwnd, GetLastError());
        return;
    }

    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);

    if (exStyle & WS_EX_LAYERED) {
        SetLastError(0);
        LONG_PTR prev = SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle & ~WS_EX_LAYERED);
        DWORD err = GetLastError();
        SetWindowPos(
            hwnd,
            nullptr,
            0,
            0,
            0,
            0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED
        );
        Wh_Log(L"RestoreWindow: cleared WS_EX_LAYERED on 0x%p (prev=0x%llX, err=%lu)",
               hwnd, static_cast<unsigned long long>(prev), err);
    }
}

void ApplyTargetState() {
    HWND progman = FindProgmanWindow();

    if (!progman || !IsWindow(progman)) {
        Wh_Log(L"ApplyTargetState: Progman not found");
        return;
    }

    if (g_lastTarget && g_lastTarget != progman) {
        RestoreWindow(g_lastTarget);
        g_lastTarget = nullptr;
    }

    BYTE alpha = PctToAlpha(g_settings.transparency);

    SetLastError(0);
    LONG_PTR exStyle = GetWindowLongPtrW(progman, GWL_EXSTYLE);
    if (exStyle == 0 && GetLastError() != 0) {
        Wh_Log(L"ApplyTargetState: GetWindowLongPtrW failed on 0x%p, err=%lu", progman, GetLastError());
        return;
    }

    if (!(exStyle & WS_EX_LAYERED)) {
        SetLastError(0);
        LONG_PTR prev = SetWindowLongPtrW(progman, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
        DWORD styleErr = GetLastError();
        SetWindowPos(
            progman,
            nullptr,
            0,
            0,
            0,
            0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED
        );
        Wh_Log(L"ApplyTargetState: added WS_EX_LAYERED on 0x%p (prev=0x%llX, err=%lu)",
               progman, static_cast<unsigned long long>(prev), styleErr);
    }

    SetLastError(0);
    BOOL ok = SetLayeredWindowAttributes(progman, 0, alpha, LWA_ALPHA);
    DWORD lwaErr = GetLastError();
    g_lastTarget = progman;

    Wh_Log(L"ApplyTargetState: progman=0x%p pct=%d alpha=%u ok=%d err=%lu",
           progman, g_settings.transparency, static_cast<unsigned int>(alpha), ok, lwaErr);
}

void LoadSettings() {
    g_settings.transparency = Wh_GetIntSetting(L"transparency");
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Wh_ModInit: pid=%lu", GetCurrentProcessId());
    LoadSettings();
    ApplyTargetState();
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Wh_ModAfterInit");
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"Wh_ModBeforeUninit");
}

void Wh_ModUninit() {
    Wh_Log(L"Wh_ModUninit");
    if (g_lastTarget) {
        RestoreWindow(g_lastTarget);
        g_lastTarget = nullptr;
    }
    HWND progman = FindProgmanWindow();
    if (progman) {
        RestoreWindow(progman);
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Wh_ModSettingsChanged");
    LoadSettings();
    ApplyTargetState();
}
