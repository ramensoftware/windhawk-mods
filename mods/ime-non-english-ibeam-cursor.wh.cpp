// ==WindhawkMod==
// @id              ime-non-english-ibeam-cursor
// @name            IME Non-English I-Beam Cursor
// @description     Replace the text selection cursor when the language is not English, and restore the default when it is English.
// @version         1.0.0
// @author          ZhanXiaoGe
// @github          https://github.com/zhanxiaoge
// @include         explorer.exe
// @compilerOptions -limm32 -luser32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- customCursorPath: ""
  $name: Custom Cursor File Path (.cur)
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# IME Non-English I-Beam Cursor

非英文时替换文本选择指针，英文时恢复默认。

Replace the text selection cursor when the language is not English, and restore the default when it is English.

请先设置自定义指针文件路径后再体验本模组。

Please set a custom cursor file path before experiencing this mod.

## Cursors File
https://raw.githubusercontent.com/zhanxiaoge/IME-Non-English-I-Beam-Cursor/refs/heads/main/cursors/beam_break.cur

## Previews
![Switching Between Input Methods](https://raw.githubusercontent.com/zhanxiaoge/IME-Non-English-I-Beam-Cursor/refs/heads/main/previews/switching-between-input-methods.gif)
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <imm.h>
#include <string>

namespace {

    HANDLE g_mutex = nullptr, g_thread = nullptr;
    DWORD g_tid = 0;
    UINT_PTR g_timer = 0;
    HCURSOR g_custom = nullptr;
    bool g_applied = false;

    int QueryChinese() {
        GUITHREADINFO gti{sizeof(gti)};
        HWND w = GetGUIThreadInfo(0, &gti) ? (gti.hwndFocus ? gti.hwndFocus : gti.hwndActive) : nullptr;
        if (!w && !(w = GetForegroundWindow())) return -1;

        DWORD tid = GetWindowThreadProcessId(w, nullptr);
        if (!tid) return -1;
        if (PRIMARYLANGID(LOWORD((ULONG_PTR)GetKeyboardLayout(tid))) != LANG_CHINESE) return 0;

        HWND ime = ImmGetDefaultIMEWnd(w);
        if (!ime) return -1;

        DWORD_PTR open = 0, conv = 0;
        if (!SendMessageTimeoutW(ime, WM_IME_CONTROL, 5, 0, SMTO_ABORTIFHUNG, 30, &open)) return -1;
        if (!open) return 0;
        if (!SendMessageTimeoutW(ime, WM_IME_CONTROL, 1, 0, SMTO_ABORTIFHUNG, 30, &conv)) return -1;
        return (conv & IME_CMODE_NATIVE) ? 1 : 0;
    }

    void ApplyCursor(bool chinese, bool force = false) {
        if (!force && chinese == g_applied) return;
        if (chinese && g_custom) {
            if (HCURSOR copy = (HCURSOR)CopyIcon((HICON)g_custom)) {
                if (SetSystemCursor(copy, 32513)) { g_applied = true; return; }
                DestroyCursor(copy);
            }
        } else if (g_applied) {
            SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
            g_applied = false;
        }
    }

    void LoadSetting() {
        PCWSTR raw = Wh_GetStringSetting(L"customCursorPath");
        std::wstring path = raw ? raw : L"";
        Wh_FreeStringSetting(raw);
        auto a = path.find_first_not_of(L" \""), b = path.find_last_not_of(L" \"");
        path = (a == path.npos) ? L"" : path.substr(a, b - a + 1);

        if (g_custom) DestroyCursor(g_custom);
        g_custom = path.empty() ? nullptr
            : (HCURSOR)LoadImageW(nullptr, path.c_str(), IMAGE_CURSOR, 0, 0, LR_LOADFROMFILE | LR_DEFAULTSIZE);
    }

    void CALLBACK EvProc(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
        g_timer = SetTimer(nullptr, g_timer, 50, nullptr);
    }

    LRESULT CALLBACK KbProc(int code, WPARAM wp, LPARAM lp) {
        if (code == HC_ACTION && (wp == WM_KEYUP || wp == WM_SYSKEYUP)) {
            switch (reinterpret_cast<KBDLLHOOKSTRUCT*>(lp)->vkCode) {
                case VK_LSHIFT: case VK_RSHIFT: case VK_SPACE: case VK_CAPITAL:
                case VK_LCONTROL: case VK_RCONTROL: case VK_LMENU: case VK_RMENU:
                case VK_LWIN: case VK_RWIN:
                    g_timer = SetTimer(nullptr, g_timer, 50, nullptr);
            }
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }

    DWORD WINAPI Worker(LPVOID) {
        MSG msg;
        PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
        LoadSetting();
        if (int st = QueryChinese(); st != -1) ApplyCursor(st == 1);

        HHOOK hKb = SetWindowsHookExW(WH_KEYBOARD_LL, KbProc, nullptr, 0);
        HWINEVENTHOOK hFg = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, EvProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        HWINEVENTHOOK hFocus = SetWinEventHook(EVENT_OBJECT_FOCUS, EVENT_OBJECT_FOCUS, nullptr, EvProc, 0, 0, WINEVENT_OUTOFCONTEXT);

        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (msg.message == WM_APP) {
                LoadSetting();
                int st = QueryChinese();
                if (st != -1 || !g_custom) ApplyCursor(st == 1, true);
            } else if (msg.message == WM_TIMER && msg.wParam == g_timer) {
                KillTimer(nullptr, g_timer);
                g_timer = 0;
                if (int st = QueryChinese(); st != -1) ApplyCursor(st == 1);
            } else {
                DispatchMessageW(&msg);
            }
        }

        if (g_timer) { KillTimer(nullptr, g_timer); g_timer = 0; }
        if (hFocus) UnhookWinEvent(hFocus);
        if (hFg) UnhookWinEvent(hFg);
        if (hKb) UnhookWindowsHookEx(hKb);
        ApplyCursor(false);
        if (g_custom) { DestroyCursor(g_custom); g_custom = nullptr; }
        return 0;
    }

}

BOOL Wh_ModInit() {
    g_mutex = CreateMutexW(nullptr, FALSE, L"Local\\WhImeIbeam");
    if (!g_mutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (g_mutex) { CloseHandle(g_mutex); g_mutex = nullptr; }
        return FALSE;
    }
    if (!(g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, &g_tid))) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    if (g_tid) PostThreadMessageW(g_tid, WM_APP, 0, 0);
}

void Wh_ModUninit() {
    if (g_thread) {
        while (!PostThreadMessageW(g_tid, WM_QUIT, 0, 0) && WaitForSingleObject(g_thread, 10) == WAIT_TIMEOUT) {}
        WaitForSingleObject(g_thread, 2000);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_tid = 0;
    }
    if (g_mutex) { CloseHandle(g_mutex); g_mutex = nullptr; }
}
