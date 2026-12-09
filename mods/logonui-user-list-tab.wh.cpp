// ==WindhawkMod==
// @id              logonui-user-list-tab
// @name            Sign-in Screen: Tab Through Users
// @description     Makes every user tile on the Windows 11 sign-in screen its own Tab stop, like in Windows 10
// @version         1.0.0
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

It works everywhere `LogonUI.exe` is shown: the first sign-in after boot,
**Switch user**, and the lock screen (Win+L).

## Required Windhawk setting

`LogonUI.exe` is a critical system process, and Windhawk skips those by default.
Open **Windhawk → Settings → Advanced settings** and turn off **Exclude critical
system processes**, then save. Without it the mod is never loaded.

Windhawk's engine is then loaded into all critical system processes, while this
mod itself only runs in `LogonUI.exe`.

## How it works

The user list is `LogonUX.UsersListView`, a XAML `ListView` from
`Windows.UI.Logon.dll`. `ListView` defaults to `TabNavigation="Once"`; the mod
sets it to `Local` on every instance it finds.

The mod waits for the `LogonUI Logon Window`, starts a 500 ms timer on its UI
thread and walks the XAML tree from `Window.Current`, so it also catches lists
that LogonUI recreates, and a `LogonUI.exe` that was already running before the
Windhawk service started.

## Safety

If the sign-in screen misbehaves, sign in with the mouse, or boot into Safe
Mode: Windhawk does not run there, and the mod can be disabled.

Tested on Windows 11 25H2 (build 26200).
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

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

constexpr UINT kScanIntervalMs = 500;
constexpr PCWSTR kLogonWindowClass = L"LogonUI Logon Window";
constexpr PCWSTR kUsersListClass = L"LogonUX.UsersListView";

////////////////////////////////////////////////////////////////////////////////
// Tree walk (UI thread only)

bool FixUsersList(wux::Controls::Control const& control) {
    auto mode = control.TabNavigation();
    if (mode == wux::Input::KeyboardNavigationMode::Local) {
        return false;
    }
    control.TabNavigation(wux::Input::KeyboardNavigationMode::Local);
    Wh_Log(L"UsersListView: TabNavigation %d -> Local", static_cast<int>(mode));
    return true;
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

UINT_PTR g_timerId;
HWND g_logonWnd;

void CALLBACK TimerProc(HWND, UINT, UINT_PTR, DWORD) {
    ScanOnUiThread();
}

using RunProc = void (*)();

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

    SendMessageTimeout(hWnd, msg, 0, reinterpret_cast<LPARAM>(proc),
                       SMTO_NORMAL, 10000, nullptr);
    UnhookWindowsHookEx(hook);
    return true;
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
// Startup: wait for the sign-in window, then start the timer on its thread

HANDLE g_stopEvent;
HANDLE g_startThread;

DWORD WINAPI StartThreadProc(LPVOID) {
    // The window shows up a fraction of a second after LogonUI starts; if the
    // mod was loaded into an already running LogonUI, it is there right away.
    for (int attempt = 0; attempt < 3000; attempt++) {
        HWND hWnd = FindLogonWindow();
        if (hWnd) {
            g_logonWnd = hWnd;
            Wh_Log(L"Found the sign-in window %p", hWnd);
            RunFromWindowThread(hWnd, [] {
                g_timerId = SetTimer(nullptr, 0, kScanIntervalMs, TimerProc);
                ScanOnUiThread();
            });
            return 0;
        }
        if (WaitForSingleObject(g_stopEvent, 200) == WAIT_OBJECT_0) {
            return 0;
        }
    }
    Wh_Log(L"Gave up waiting for the sign-in window");
    return 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    return TRUE;
}

void Wh_ModAfterInit() {
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_startThread =
        CreateThread(nullptr, 0, StartThreadProc, nullptr, 0, nullptr);
}

void Wh_ModUninit() {
    Wh_Log(L">");

    if (g_startThread) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_startThread, INFINITE);
        CloseHandle(g_startThread);
        g_startThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    // The timer belongs to the window's thread, so it is stopped there too;
    // otherwise TimerProc could fire after the DLL is unloaded.
    if (g_timerId && g_logonWnd && IsWindow(g_logonWnd)) {
        RunFromWindowThread(g_logonWnd, [] {
            KillTimer(nullptr, g_timerId);
            g_timerId = 0;
        });
    }
}
