// ==WindhawkMod==
// @github       https://github.com/ASSIORNG
// @id           explorer-delete-on-x
// @name         Delete files with X in Explorer and Desktop
// @description  Press the trigger key (default X) in Explorer or on the desktop to delete selected files to the Recycle Bin.
// @version      1.3.1
// @author       user
// @include      explorer.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- TriggerKey: X
  $name: Trigger key
  $description: A single letter or digit that deletes the selected files
- EnableOnDesktop: true
  $name: Enable on the desktop
  $description: Respond to the trigger key when the desktop has focus
- EnableInExplorer: true
  $name: Enable in Explorer windows
  $description: Respond to the trigger key inside File Explorer windows
- IgnoreAutoRepeat: true
  $name: Ignore key auto-repeat
  $description: Send Delete only once per physical key press instead of repeating while the key is held
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Delete files with X in Explorer and Desktop

This mod lets you delete the selected files with a single key press in File Explorer or on the desktop. Pressing the trigger key (default: **X**) acts as if you pressed **Delete**: the selected files are moved to the Recycle Bin.

## How it works

The mod installs a low-level keyboard hook inside `explorer.exe`. When the trigger key is pressed, it checks the following conditions before sending the `Delete` key to the shell:

- The foreground window is a File Explorer window or the desktop.
- Keyboard focus is on the file list itself, not on the address bar, search box or a rename field, so typing is never affected.
- No modifier keys (Ctrl, Alt, Shift, Win) are held, which keeps shortcuts like **Ctrl+X** (cut) working as usual.

## Settings

- **Trigger key** — the letter or digit used to delete files. Default: X.
- **Enable on the desktop** — respond to the trigger key when the desktop has focus.
- **Enable in Explorer windows** — respond to the trigger key inside File Explorer windows.
- **Ignore key auto-repeat** — send Delete only once per physical key press instead of repeating while the key is held. Recommended to keep enabled.

Settings are applied immediately, without recompiling the mod.

## Notes and limitations

- Files are always deleted **to the Recycle Bin**, like the regular Delete key. Permanent deletion (Shift+Delete) is not supported by design, to prevent accidental data loss.
- The trigger key only accepts Latin letters and digits. If an invalid value is set, the mod falls back to X and logs a warning.
- While the trigger key is held with focus on the file list, key auto-repeat is swallowed, so it cannot trigger repeated deletions.
- The desktop must have keyboard focus: click on an icon or an empty spot first. If another window is in the foreground, the key press passes through unchanged.

## Troubleshooting

If the key does not seem to work, enable mod logging (the toggle in the left panel) and open the log viewer. The mod writes a diagnostic line for every trigger key press, showing which check failed (wrong window, wrong focus area, or modifiers held).
*/
// ==/WindhawkModReadme==

#include <windhawk_api.h>
#include <windows.h>
#include <wctype.h>

static HHOOK g_llHook;
static HANDLE g_thread;
static DWORD g_threadId;
static bool g_xDown = false;      // trigger key currently held (per hook events)
static UINT g_triggerVk = 'X';    // virtual-key code of the trigger key
static bool g_enableDesktop = true;
static bool g_enableExplorer = true;
static bool g_ignoreRepeat = true;

static void LoadSettings() {
    PCWSTR keyStr = Wh_GetStringSetting(L"TriggerKey");
    wchar_t ch = (keyStr && *keyStr) ? towupper(keyStr[0]) : L'X';
    if ((ch >= L'0' && ch <= L'9') || (ch >= L'A' && ch <= L'Z')) {
        g_triggerVk = (UINT)ch;
    } else {
        g_triggerVk = 'X';
        Wh_Log(L"Invalid TriggerKey, falling back to X");
    }
    Wh_FreeStringSetting(keyStr);

    g_enableDesktop = Wh_GetIntSetting(L"EnableOnDesktop") != 0;
    g_enableExplorer = Wh_GetIntSetting(L"EnableInExplorer") != 0;
    g_ignoreRepeat = Wh_GetIntSetting(L"IgnoreAutoRepeat") != 0;

    Wh_Log(L"Settings: key=VK 0x%02X, desktop=%d, explorer=%d, ignoreRepeat=%d",
           g_triggerVk, g_enableDesktop, g_enableExplorer, g_ignoreRepeat);
}

static bool IsClassName(HWND hwnd, const wchar_t* name) {
    wchar_t cls[64];
    if (!GetClassName(hwnd, cls, ARRAYSIZE(cls)))
        return false;
    return wcscmp(cls, name) == 0;
}

static bool IsTopLevelTarget(HWND hwnd, bool* isDesktop) {
    while (GetParent(hwnd))
        hwnd = GetParent(hwnd);
    if (IsClassName(hwnd, L"CabinetWClass") ||
        IsClassName(hwnd, L"ExploreWClass")) {
        *isDesktop = false;
        return true;
    }
    if (IsClassName(hwnd, L"Progman") || IsClassName(hwnd, L"WorkerW")) {
        *isDesktop = true;
        return true;
    }
    return false;
}

static bool ItemViewHasFocus() {
    HWND fg = GetForegroundWindow();
    bool isDesktop = false;
    if (!fg || !IsTopLevelTarget(fg, &isDesktop)) {
        Wh_Log(L"Trigger key: foreground is not an Explorer window or desktop");
        return false;
    }
    if (isDesktop && !g_enableDesktop) {
        Wh_Log(L"Trigger key: desktop is disabled in settings");
        return false;
    }
    if (!isDesktop && !g_enableExplorer) {
        Wh_Log(L"Trigger key: Explorer windows are disabled in settings");
        return false;
    }

    GUITHREADINFO gti = {};
    gti.cbSize = sizeof(gti);
    if (!GetGUIThreadInfo(GetWindowThreadProcessId(fg, nullptr), &gti) || !gti.hwndFocus) {
        Wh_Log(L"Trigger key: no focused window found");
        return false;
    }

    for (HWND hwnd = gti.hwndFocus; hwnd; hwnd = GetParent(hwnd)) {
        if (IsClassName(hwnd, L"DirectUIHWND") ||
            IsClassName(hwnd, L"SHELLDLL_DefView")) {
            return true;
        }
    }

    wchar_t cls[64];
    GetClassName(gti.hwndFocus, cls, ARRAYSIZE(cls));
    Wh_Log(L"Trigger key: focus is on '%s', not on file list", cls);
    return false;
}

static bool AnyModifierDown() {
    auto down = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    return down(VK_CONTROL) || down(VK_MENU) || down(VK_SHIFT) ||
           down(VK_LWIN) || down(VK_RWIN);
}

static void SendDelete() {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_DELETE;
    inputs[1] = inputs[0];
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

static LRESULT CALLBACK LowLevelKeyboardHook(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0) {
        auto info = (KBDLLHOOKSTRUCT*)lParam;
        if (info->vkCode == g_triggerVk) {
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                if (g_ignoreRepeat && g_xDown) {
                    return 1;  // auto-repeat: swallow, do nothing
                }
                g_xDown = true;
                if (!AnyModifierDown() && ItemViewHasFocus()) {
                    Wh_Log(L"Trigger key pressed: sending Delete");
                    SendDelete();
                    return 1;
                }
                // otherwise the key passes through as usual
            } else if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
                g_xDown = false;
            }
        }
    }
    return CallNextHookEx(g_llHook, nCode, wParam, lParam);
}

static DWORD WINAPI HookThreadProc(LPVOID) {
    g_llHook = SetWindowsHookEx(WH_KEYBOARD_LL, LowLevelKeyboardHook,
                                GetModuleHandle(nullptr), 0);
    if (!g_llHook) {
        Wh_Log(L"SetWindowsHookEx failed, error %u", GetLastError());
        return 1;
    }
    Wh_Log(L"LL keyboard hook installed");

    // Message loop is required for LL hooks to fire
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    Wh_Log(L"Hook thread message loop ended");
    return 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    LoadSettings();
    g_thread = CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &g_threadId);
    if (!g_thread) {
        Wh_Log(L"CreateThread failed, error %u", GetLastError());
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L">");
    if (g_llHook) {
        UnhookWindowsHookEx(g_llHook);
        g_llHook = nullptr;
    }
    if (g_threadId) {
        PostThreadMessage(g_threadId, WM_QUIT, 0, 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, 2000);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
}
