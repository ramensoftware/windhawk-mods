// ==WindhawkMod==
// @id              center-modern-run-dialog
// @name            Center Modern Run Dialog
// @description     Shows the new Windows 11 Run dialog at the bottom center of the screen instead of the bottom left
// @version         1.0.0
// @author          Alian Hakim
// @github          https://github.com/alianhakim9
// @include         windhawk.exe
// @compilerOptions -ldwmapi -lshell32
// @license         MIT
// ==/WindhawkMod==

// Copyright (c) 2026 Alian Hakim
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

// ==WindhawkModReadme==
/*
# Center Modern Run Dialog
![Screenshot](https://i.imgur.com/rhEji89.png)

The new Windows 11 Run dialog (Win + R) opens in the bottom left corner. This
mod moves it to the bottom center of the screen.

## Requirements

Turn on the new Run dialog in **Settings > System > Advanced**. The classic Run
dialog is not affected.

## Settings

If the dialog isn't exactly where you want it, adjust the horizontal or vertical
offset. Both accept positive and negative values: positive moves right or down,
negative moves left or up.

## Why a separate mod

The new dialog is drawn inside a transparent window that covers the whole
screen, so centering that window doesn't center the dialog. This mod keeps the
original Windows dialog and only changes its position.

## Limitations

* The position is calculated from the dialog's size in current Windows builds. A
  Windows update that changes its layout may require a mod update.
* Right-to-left display languages are not supported.
* The dialog is found by its window title, "Run Dialog". If your Windows
  display language uses a different title, the mod has no effect.
* The dialog may briefly appear on the left before it moves.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- offsetX: 0
  $name: Horizontal offset
  $description: In pixels at 100% scaling. Positive values move right, negative values move left.
- offsetY: 0
  $name: Vertical offset
  $description: In pixels at 100% scaling. Positive values move down, negative values move up.
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <shellapi.h>
#include <stdio.h>
#include <windows.h>

namespace {

constexpr WCHAR kWindowClass[] = L"ShellUXFrameWindowClass";
constexpr WCHAR kWindowTitle[] = L"Run Dialog";

// Size and margin of the dialog at 100% scaling.
constexpr int kDialogWidth = 479;
constexpr int kDialogMargin = 12;

HANDLE g_thread;
HANDLE g_readyEvent;
DWORD g_threadId;

// Accessed only by the worker thread.
int g_offsetX;
int g_offsetY;
HWND g_movedWindow;

constexpr UINT kMessageReload = WM_APP;

void LoadSettings() {
    g_offsetX = Wh_GetIntSetting(L"offsetX");
    g_offsetY = Wh_GetIntSetting(L"offsetY");
}

bool IsRunDialog(HWND hwnd) {
    WCHAR className[64];
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className)) ||
        wcscmp(className, kWindowClass) != 0) {
        return false;
    }

    // Doesn't send a message, so a hung window can't block the thread.
    WCHAR title[256];
    InternalGetWindowText(hwnd, title, ARRAYSIZE(title));
    return wcscmp(title, kWindowTitle) == 0;
}

void MoveDialogWindow(HWND hwnd, int x, int y) {
    RECT rect;
    if (!GetWindowRect(hwnd, &rect) || (rect.left == x && rect.top == y)) {
        return;
    }

    if (!SetWindowPos(
            hwnd, nullptr, x, y, 0, 0,
            SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS)) {
        Wh_Log(L"SetWindowPos failed: %u", GetLastError());
    }
}

void CenterDialog(HWND hwnd) {
    if (!IsWindowVisible(hwnd)) {
        return;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked) {
        return;
    }

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST),
                         &mi)) {
        return;
    }

    UINT dpi = GetDpiForWindow(hwnd);
    if (!dpi) {
        dpi = 96;
    }

    // The window covers the monitor, and the dialog is drawn at its bottom
    // left. Shift the window so that the dialog ends up in the middle.
    int dialogCenter =
        mi.rcWork.left + MulDiv(kDialogMargin + kDialogWidth / 2, dpi, 96);
    int shift = (mi.rcWork.left + mi.rcWork.right) / 2 - dialogCenter;

    g_movedWindow = hwnd;
    MoveDialogWindow(hwnd,
                     mi.rcMonitor.left + shift + MulDiv(g_offsetX, dpi, 96),
                     mi.rcMonitor.top + MulDiv(g_offsetY, dpi, 96));
}

void CenterExistingDialog() {
    HWND hwnd = FindWindowW(kWindowClass, kWindowTitle);
    if (hwnd) {
        CenterDialog(hwnd);
    }
}

void RestoreDialog() {
    if (!g_movedWindow || !IsRunDialog(g_movedWindow)) {
        return;
    }

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(
            MonitorFromWindow(g_movedWindow, MONITOR_DEFAULTTONEAREST), &mi)) {
        MoveDialogWindow(g_movedWindow, mi.rcMonitor.left, mi.rcMonitor.top);
    }
}

void CALLBACK WinEventProc(HWINEVENTHOOK,
                           DWORD,
                           HWND hwnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD,
                           DWORD) {
    if (hwnd && idObject == OBJID_WINDOW && idChild == CHILDID_SELF &&
        IsRunDialog(hwnd)) {
        CenterDialog(hwnd);
    }
}

DWORD WINAPI WorkerThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    // Create the message queue before other threads post to it.
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_readyEvent);

    LoadSettings();

    constexpr DWORD kEvents[] = {
        EVENT_SYSTEM_FOREGROUND,
        EVENT_OBJECT_SHOW,
        EVENT_OBJECT_LOCATIONCHANGE,
        EVENT_OBJECT_UNCLOAKED,
    };
    HWINEVENTHOOK hooks[ARRAYSIZE(kEvents)];
    for (size_t i = 0; i < ARRAYSIZE(kEvents); i++) {
        hooks[i] = SetWinEventHook(kEvents[i], kEvents[i], nullptr,
                                   WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        if (!hooks[i]) {
            Wh_Log(L"SetWinEventHook failed for event %u", kEvents[i]);
        }
    }

    CenterExistingDialog();

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == kMessageReload) {
            RestoreDialog();
            LoadSettings();
            CenterExistingDialog();
        } else {
            DispatchMessageW(&msg);
        }
    }

    for (HWINEVENTHOOK hook : hooks) {
        if (hook) {
            UnhookWinEvent(hook);
        }
    }

    RestoreDialog();
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) {
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        CloseHandle(g_readyEvent);
        return FALSE;
    }

    WaitForSingleObject(g_readyEvent, INFINITE);
    CloseHandle(g_readyEvent);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    PostThreadMessageW(g_threadId, kMessageReload, 0, 0);
}

void WhTool_ModUninit() {
    PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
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
