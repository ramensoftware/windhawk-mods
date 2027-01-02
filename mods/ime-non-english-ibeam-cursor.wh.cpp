// ==WindhawkMod==
// @id              ime-non-english-ibeam-cursor
// @name            IME Non-English I-Beam Cursor
// @name:zh-CN      非英文输入法文本选择指针
// @description     Replace the text selection cursor when the language is not English, and restore the default when it is English.
// @description:zh-CN 非英文时替换文本选择指针，英文时恢复默认。
// @version         1.3.0
// @author          ZhanXiaoGe
// @github          https://github.com/zhanxiaoge
// @include         windhawk.exe
// @compilerOptions -limm32 -luser32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- customCursorPath: ""
  $name: Custom Cursor File Path (.cur)
  $name:zh-CN: 自定义指针文件路径 (.cur)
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

#include <windhawk_utils.h>
#include <windows.h>
#include <imm.h>
#include <string>

namespace {

    constexpr DWORD kOcrIbeam = 32513;                 // OCR_IBEAM
    constexpr WPARAM kImcGetConversionMode = 0x0001;   // IMC_GETCONVERSIONMODE
    constexpr WPARAM kImcGetOpenStatus = 0x0005;       // IMC_GETOPENSTATUS

    HANDLE g_thread = nullptr;
    DWORD g_tid = 0;
    UINT_PTR g_timer = 0;
    HCURSOR g_custom = nullptr;
    bool g_applied = false;

    std::wstring AppliedFlag() {
        DWORD sessionId = 0;
        ProcessIdToSessionId(GetCurrentProcessId(), &sessionId);
        return L"applied_" + std::to_wstring(sessionId);
    }

    int QueryNonEnglishInput() {
        GUITHREADINFO gti{sizeof(gti)};
        HWND w = GetGUIThreadInfo(0, &gti) ? (gti.hwndFocus ? gti.hwndFocus : gti.hwndActive) : nullptr;
        if (!w && !(w = GetForegroundWindow())) return -1;

        DWORD tid = GetWindowThreadProcessId(w, nullptr);
        if (!tid) return -1;

        WORD lang = PRIMARYLANGID(LOWORD((ULONG_PTR)GetKeyboardLayout(tid)));
        if (lang == LANG_ENGLISH) return 0;
        if (lang != LANG_CHINESE && lang != LANG_JAPANESE && lang != LANG_KOREAN) {
            return 1;
        }

        HWND ime = ImmGetDefaultIMEWnd(w);
        if (!ime) return -1;

        DWORD_PTR open = 0, conv = 0;
        if (!SendMessageTimeoutW(ime, WM_IME_CONTROL, kImcGetOpenStatus, 0, SMTO_ABORTIFHUNG, 30, &open)) return -1;
        if (!open) return 0;
        if (!SendMessageTimeoutW(ime, WM_IME_CONTROL, kImcGetConversionMode, 0, SMTO_ABORTIFHUNG, 30, &conv)) return -1;
        return (conv & IME_CMODE_NATIVE) ? 1 : 0;
    }

    void ApplyCursor(bool nonEnglish, bool force = false) {
        if (!force && nonEnglish == g_applied) return;
        if (nonEnglish && g_custom) {
            if (HCURSOR copy = (HCURSOR)CopyIcon((HICON)g_custom)) {
                Wh_SetIntValue(AppliedFlag().c_str(), 1);
                if (SetSystemCursor(copy, kOcrIbeam)) {
                    g_applied = true;
                    return;
                }
                if (!g_applied) {
                    Wh_SetIntValue(AppliedFlag().c_str(), 0);
                }
                DestroyCursor(copy);
            }
        } else if (g_applied) {
            SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
            Wh_SetIntValue(AppliedFlag().c_str(), 0);
            g_applied = false;
        }
    }

    void LoadSetting() {
        std::wstring path = WindhawkUtils::StringSetting::make(L"customCursorPath").get();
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
        if (code == HC_ACTION) {
            bool up = wp == WM_KEYUP || wp == WM_SYSKEYUP;
            switch (reinterpret_cast<KBDLLHOOKSTRUCT*>(lp)->vkCode) {
                case VK_LSHIFT: case VK_RSHIFT: case VK_SPACE: case VK_CAPITAL:
                case VK_LCONTROL: case VK_RCONTROL: case VK_LMENU: case VK_RMENU:
                case VK_LWIN: case VK_RWIN:
                    if (up) g_timer = SetTimer(nullptr, g_timer, 50, nullptr);
                    break;
                // IME keys (Japanese/Korean). Some send no key-up.
                case VK_KANA: /* = VK_HANGUL */ case VK_IME_ON: case VK_JUNJA:
                case VK_FINAL: case VK_KANJI: /* = VK_HANJA */ case VK_IME_OFF:
                case VK_CONVERT: case VK_NONCONVERT: case VK_MODECHANGE:
                case VK_OEM_ATTN: case VK_OEM_FINISH: case VK_OEM_COPY:
                case VK_OEM_AUTO: case VK_OEM_ENLW: case VK_OEM_BACKTAB:
                    g_timer = SetTimer(nullptr, g_timer, 50, nullptr);
                    break;
            }
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }

    DWORD WINAPI Worker(LPVOID) {
        MSG msg;
        PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);

        if (Wh_GetIntValue(AppliedFlag().c_str(), 0)) {
            SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
            Wh_SetIntValue(AppliedFlag().c_str(), 0);
        }

        LoadSetting();
        if (int st = QueryNonEnglishInput(); st != -1) ApplyCursor(st == 1);

        HHOOK hKb = SetWindowsHookExW(WH_KEYBOARD_LL, KbProc, nullptr, 0);
        HWINEVENTHOOK hFg = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, EvProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        HWINEVENTHOOK hFocus = SetWinEventHook(EVENT_OBJECT_FOCUS, EVENT_OBJECT_FOCUS, nullptr, EvProc, 0, 0, WINEVENT_OUTOFCONTEXT);

        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (msg.message == WM_APP) {
                LoadSetting();
                int st = QueryNonEnglishInput();
                if (st != -1 || !g_custom) ApplyCursor(st == 1, true);
            } else if (msg.message == WM_TIMER && msg.wParam == g_timer) {
                KillTimer(nullptr, g_timer);
                g_timer = 0;
                if (int st = QueryNonEnglishInput(); st != -1) ApplyCursor(st == 1);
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

BOOL WhTool_ModInit() {
    if (!(g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, &g_tid))) {
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_tid) PostThreadMessageW(g_tid, WM_APP, 0, 0);
}

void WhTool_ModUninit() {
    if (g_thread) {
        while (!PostThreadMessageW(g_tid, WM_QUIT, 0, 0) && WaitForSingleObject(g_thread, 10) == WAIT_TIMEOUT) {}
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_tid = 0;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
