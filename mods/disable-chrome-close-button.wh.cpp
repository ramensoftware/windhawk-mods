// ==WindhawkMod==
// @id              disable-chrome-close-button
// @name            Disable Chrome Close Button
// @description     Prevents accidental closing of Google Chrome by disabling mouse clicks on the top-right close (X) button.
// @version         1.0.0
// @author          arubino_salamander
// @github          https://github.com/arubinosalamander
// @include         chrome.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Disable Chrome Close Button

Disables mouse clicks on the top-right close (`X`) button of Google Chrome windows to prevent accidental window closure and data loss.

## Features
* **Pixel-accurate detection**: Uses `WM_NCHITTEST` (`HTCLOSE`) to block clicks on the close button regardless of DPI scaling, multi-monitor setups, or window maximization state.
* **No confirmation popups**: Completely ignores clicks on the button without interrupting your workflow with dialogs.
* **Preserves normal exit methods**: `Alt + F4`, Chrome's menu (`Exit`), taskbar close options, and individual tab close buttons continue to work normally.
* **Anti-rapid-click protection**: Evaluates the exact message coordinates (`lpMsg->pt`) to prevent accidental closures even during rapid clicking or fast cursor movement.

## Settings
* **Disable Close (X) button**: Enabled by default.
* **Disable Maximize / Restore button**: Optional.
* **Disable Minimize button**: Optional.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- disableClose: true
  $name: Disable Close (X) button
  $description: Ignores mouse clicks on the top-right close button.
- disableMaximize: false
  $name: Disable Maximize / Restore button
  $description: Ignores mouse clicks on the top-right maximize/restore button.
- disableMinimize: false
  $name: Disable Minimize button
  $description: Ignores mouse clicks on the top-right minimize button.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

struct {
    bool disableClose;
    bool disableMaximize;
    bool disableMinimize;
} g_settings;

void LoadSettings() {
    g_settings.disableClose = Wh_GetIntSetting(L"disableClose") != 0;
    g_settings.disableMaximize = Wh_GetIntSetting(L"disableMaximize") != 0;
    g_settings.disableMinimize = Wh_GetIntSetting(L"disableMinimize") != 0;
}

bool IsBlockedCaptionButton(HWND hWnd, POINT pt) {
    if (!hWnd || !IsWindow(hWnd)) return false;

    HWND root = GetAncestor(hWnd, GA_ROOT);
    if (!root) root = hWnd;

    WCHAR className[64] = {0};
    GetClassNameW(root, className, 64);
    if (wcscmp(className, L"Chrome_WidgetWin_1") != 0) {
        return false;
    }

    LRESULT hit = SendMessageW(root, WM_NCHITTEST, 0, MAKELPARAM(pt.x, pt.y));

    if (g_settings.disableClose && hit == HTCLOSE) {
        return true;
    }
    if (g_settings.disableMaximize && hit == HTMAXBUTTON) {
        return true;
    }
    if (g_settings.disableMinimize && hit == HTMINBUTTON) {
        return true;
    }

    return false;
}

using DispatchMessageW_t = decltype(&DispatchMessageW);
DispatchMessageW_t DispatchMessageW_Original;

LRESULT WINAPI DispatchMessageW_Hook(const MSG* lpMsg) {
    if (lpMsg) {
        switch (lpMsg->message) {
            case WM_LBUTTONDOWN:
            case WM_LBUTTONUP:
            case WM_LBUTTONDBLCLK:
            case WM_NCLBUTTONDOWN:
            case WM_NCLBUTTONUP:
            case WM_NCLBUTTONDBLCLK:
            case WM_POINTERDOWN:
            case WM_POINTERUP:
                if (IsBlockedCaptionButton(lpMsg->hwnd, lpMsg->pt)) {
                    return 0;
                }
                break;
        }
    }
    return DispatchMessageW_Original(lpMsg);
}

BOOL Wh_ModInit() {
    LoadSettings();
    Wh_SetFunctionHook(
        (void*)DispatchMessageW,
        (void*)DispatchMessageW_Hook,
        (void**)&DispatchMessageW_Original
    );
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
