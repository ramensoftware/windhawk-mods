// ==WindhawkMod==
// @id              logonui-user-list-tab
// @name            Sign-in Screen: Tab Through Users
// @description     Makes every user tile on the Windows 11 sign-in screen its own Tab stop, like in Windows 10
// @version         1.0.1
// @author          ToxesFoxes
// @github          https://github.com/ToxesFoxes
// @homepage        https://github.com/ToxesFoxes/logonui-user-list-tab
// @license         MIT
// @include         LogonUI.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// Source code is published under the MIT License.
// https://github.com/ToxesFoxes/logonui-user-list-tab

// ==WindhawkModReadme==
/*
# Sign-in Screen: Tab Through Users

On the Windows 11 sign-in screen, the user list in the bottom-left corner is a
single Tab stop: Tab lands on the top user and immediately moves on to the next
control, so reaching another account takes Tab, then Down arrow, then Enter.
Windows 10 let Tab walk through the users one by one.

This mod brings that back: Tab (and Shift+Tab) stop on every user tile again.

![Tab moving between user tiles on the sign-in screen](https://raw.githubusercontent.com/ToxesFoxes/logonui-user-list-tab/main/demo.gif)

It works everywhere `LogonUI.exe` is shown: the first sign-in after boot,
**Switch user**, and the lock screen (Win+L).

## Required Windhawk setting

`LogonUI.exe` is a critical system process, so Windhawk doesn't inject into it
by default. Open **Windhawk → Settings → Advanced settings → More advanced
settings**, add `LogonUI.exe` to the **Process inclusion list**, and save.
Without it the mod is never loaded.

## How it works

The user list is `LogonUX.UsersListView`, a XAML `ListView` from
`Windows.UI.Logon.dll`. `ListView` defaults to `TabNavigation="Once"`; the mod
sets it to `Local` on every instance it finds.

Every 500 ms a thread of the mod finds the `LogonUI Logon Window` and runs a
scan on its UI thread, walking the XAML tree from `Window.Current`. That also
catches lists that LogonUI recreates, and a `LogonUI.exe` that was already
running before the Windhawk service started. Nothing of the mod stays scheduled
on LogonUI's thread, so disabling or updating the mod while the PC is locked is
safe.

## Safety

If the sign-in screen misbehaves, sign in with the mouse, or boot into Safe
Mode: Windhawk does not run there, and the mod can be disabled.

Tested on Windows 11 25H2 (build 26200).
*/
// ==/WindhawkModReadme==

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

namespace wux = winrt::Windows::UI::Xaml;

constexpr DWORD kScanIntervalMs = 500;
constexpr DWORD kFindIntervalMs = 200;
constexpr UINT kSendTimeoutMs = 5000;
constexpr PCWSTR kLogonWindowClass = L"LogonUI Logon Window";
constexpr PCWSTR kUsersListClass = L"LogonUX.UsersListView";

////////////////////////////////////////////////////////////////////////////////
// Tree walk (UI thread only)

void FixUsersList(wux::Controls::Control const& control) {
    auto mode = control.TabNavigation();
    if (mode == wux::Input::KeyboardNavigationMode::Local) {
        return;
    }
    control.TabNavigation(wux::Input::KeyboardNavigationMode::Local);
    Wh_Log(L"UsersListView: TabNavigation %d -> Local", static_cast<int>(mode));
}

void Walk(wux::DependencyObject const& node, int depth) {
    if (!node || depth > 200) {
        return;
    }

    if (winrt::get_class_name(node) == kUsersListClass) {
        if (auto control = node.try_as<wux::Controls::Control>()) {
            FixUsersList(control);
        }
    }

    int count = wux::Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++) {
        Walk(wux::Media::VisualTreeHelper::GetChild(node, i), depth + 1);
    }
}

void ScanOnUiThread() try {
    auto window = wux::Window::Current();
    if (!window) {
        return;
    }

    if (auto content = window.Content()) {
        Walk(content, 0);
    }
    for (auto const& popup :
         wux::Media::VisualTreeHelper::GetOpenPopups(window)) {
        Walk(popup.Child(), 0);
    }
} catch (...) {
    Wh_Log(L"Scan error %08X", winrt::to_hresult());
}

////////////////////////////////////////////////////////////////////////////////
// Running code on the window's thread

using RunProc = void (*)();

// Runs proc on hWnd's thread through a temporary thread-scoped hook. The hook
// is removed even if the send times out, so a message the thread picks up
// later finds no hook. One case is left open: if the thread starts handling
// the message right before the timeout, proc can still be running when this
// returns. That needs a UI thread busy for about kSendTimeoutMs and an unload
// at that moment. A plain SendMessage would close it, but a hung LogonUI
// would then block the mod's unload indefinitely.
bool RunFromWindowThread(HWND hWnd, RunProc proc) {
    static const UINT msg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) {
        return false;
    }
    if (tid == GetCurrentThreadId()) {
        proc();
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                auto cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == msg) {
                    reinterpret_cast<RunProc>(cwp->lParam)();
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) {
        Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        return false;
    }

    LRESULT sent = SendMessageTimeout(hWnd, msg, 0,
                                      reinterpret_cast<LPARAM>(proc),
                                      SMTO_NORMAL | SMTO_ABORTIFHUNG,
                                      kSendTimeoutMs, nullptr);
    UnhookWindowsHookEx(hook);
    return sent != 0;
}

HWND FindLogonWindow() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            if (pid != GetCurrentProcessId()) {
                return TRUE;
            }
            WCHAR cls[64];
            if (GetClassName(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, kLogonWindowClass) == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found;
}

////////////////////////////////////////////////////////////////////////////////
// Scan thread: drives the interval and runs each scan on the UI thread, so
// Wh_ModUninit only has to stop and join it.

HANDLE g_stopEvent;
HANDLE g_scanThread;

DWORD WINAPI ScanThreadProc(LPVOID) {
    HWND hWnd = nullptr;
    DWORD waitMs = 0;
    while (WaitForSingleObject(g_stopEvent, waitMs) == WAIT_TIMEOUT) {
        if (!hWnd || !IsWindow(hWnd)) {
            hWnd = FindLogonWindow();
            if (hWnd) {
                Wh_Log(L"Found the sign-in window %p", hWnd);
            }
        }
        if (hWnd && !RunFromWindowThread(hWnd, ScanOnUiThread)) {
            Wh_Log(L"Scan wasn't run this tick");
        }
        waitMs = hWnd ? kScanIntervalMs : kFindIntervalMs;
    }
    return 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    return TRUE;
}

void Wh_ModAfterInit() {
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_scanThread =
        CreateThread(nullptr, 0, ScanThreadProc, nullptr, 0, nullptr);
}

void Wh_ModUninit() {
    Wh_Log(L">");

    if (g_scanThread) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_scanThread, INFINITE);
        CloseHandle(g_scanThread);
        g_scanThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}
