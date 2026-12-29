// ==WindhawkMod==
// @id              taskbar-clock-clear-notifications
// @name            Clear notifications on middle click
// @description     Middle-click the taskbar clock or notification bell to clear all Windows notifications
// @version         1.0.0
// @author          Makstuff
// @github          https://github.com/Makstuff
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32 -luser32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Clear notifications on middle click

Middle-click the clock or notification bell in the Windows 11 taskbar to clear
all notifications.
*/
// ==/WindhawkModReadme==

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif

#include <windows.h>
#include <uiautomation.h>
#include <windowsx.h>

#include <atomic>
#include <string>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/base.h>

namespace {

constexpr UINT WM_APP_MIDDLE_CLICK_TASKBAR = WM_APP + 1;

std::atomic<bool> g_stopping{false};
HANDLE g_hookThread = nullptr;
HANDLE g_workerThread = nullptr;
DWORD g_hookThreadId = 0;
DWORD g_workerThreadId = 0;
HHOOK g_mouseHook = nullptr;
bool g_middleDownOnTaskbar = false;

bool IsPointOnTaskbar(POINT pt) {
    HWND hWnd = WindowFromPoint(pt);
    if (!hWnd) {
        return false;
    }

    HWND hRoot = GetAncestor(hWnd, GA_ROOT);
    if (!hRoot) {
        hRoot = hWnd;
    }

    WCHAR className[64]{};
    if (!GetClassNameW(hRoot, className, ARRAYSIZE(className))) {
        return false;
    }

    return _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

std::wstring GetElementClassName(IUIAutomationElement* el) {
    if (!el) {
        return {};
    }
    BSTR bstr = nullptr;
    if (SUCCEEDED(el->get_CurrentClassName(&bstr)) && bstr) {
        std::wstring result(bstr, SysStringLen(bstr));
        SysFreeString(bstr);
        return result;
    }
    return {};
}

std::wstring GetElementAutomationId(IUIAutomationElement* el) {
    if (!el) {
        return {};
    }
    BSTR bstr = nullptr;
    if (SUCCEEDED(el->get_CurrentAutomationId(&bstr)) && bstr) {
        std::wstring result(bstr, SysStringLen(bstr));
        SysFreeString(bstr);
        return result;
    }
    return {};
}

// Language-independent identification of the Windows 11 Clock and Notification
// Bell button in the taskbar UIA tree:
//   - Clock: SystemTray.OmniButtonLeft
//   - Notification Bell: SystemTray.OmniButtonRight immediately preceded by
//     SystemTray.OmniButtonLeft (distinguishing it from Volume, which is
//     SystemTray.OmniButtonRight preceded by SystemTray.AccentButton)
//   - Merged fallback: SystemTray.NotificationCenterButton / ClockButton
bool IsPointOnClockOrBell(IUIAutomation* automation, POINT pt) {
    if (!automation) {
        return false;
    }

    IUIAutomationElement* el = nullptr;
    if (FAILED(automation->ElementFromPoint(pt, &el)) || !el) {
        return false;
    }

    IUIAutomationTreeWalker* walker = nullptr;
    if (FAILED(automation->get_RawViewWalker(&walker)) || !walker) {
        el->Release();
        return false;
    }

    IUIAutomationElement* current = el;
    bool matched = false;

    for (int depth = 0; depth < 6 && current; depth++) {
        std::wstring cls = GetElementClassName(current);
        std::wstring autoId = GetElementAutomationId(current);

        if (cls == L"SystemTray.OmniButtonLeft") {
            matched = true;
            break;
        }

        if (cls == L"SystemTray.OmniButtonRight") {
            IUIAutomationElement* prev = nullptr;
            if (SUCCEEDED(walker->GetPreviousSiblingElement(current, &prev)) &&
                prev) {
                std::wstring prevCls = GetElementClassName(prev);
                prev->Release();
                if (prevCls == L"SystemTray.OmniButtonLeft") {
                    matched = true;
                }
            }
            break;
        }

        if (cls == L"SystemTray.NotificationCenterButton" ||
            autoId == L"NotificationCenterButton" || cls == L"ClockButton") {
            matched = true;
            break;
        }

        IUIAutomationElement* parent = nullptr;
        if (FAILED(walker->GetParentElement(current, &parent)) || !parent) {
            break;
        }
        current->Release();
        current = parent;
    }

    if (current) {
        current->Release();
    }
    walker->Release();
    return matched;
}

void ClearAllWindowsNotifications() {
    using namespace winrt::Windows::UI::Notifications;
    using namespace winrt::Windows::UI::Notifications::Management;

    try {
        auto listener = UserNotificationListener::Current();
        auto access = listener.RequestAccessAsync().get();
        if (access != UserNotificationListenerAccessStatus::Allowed) {
            Wh_Log(L"UserNotificationListener access denied (%d)",
                   static_cast<int>(access));
            return;
        }

        auto notifications =
            listener.GetNotificationsAsync(NotificationKinds::Toast).get();
        for (auto const& n : notifications) {
            try {
                listener.RemoveNotification(n.Id());
            } catch (...) {
            }
        }
        listener.ClearNotifications();
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"ClearAllWindowsNotifications failed: 0x%08X",
               static_cast<unsigned>(e.code()));
    } catch (...) {
    }
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && !g_stopping.load(std::memory_order_relaxed)) {
        const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        if (ms) {
            if (wParam == WM_MBUTTONDOWN) {
                g_middleDownOnTaskbar = IsPointOnTaskbar(ms->pt);
            } else if (wParam == WM_MBUTTONUP) {
                if (g_middleDownOnTaskbar) {
                    g_middleDownOnTaskbar = false;
                    if (g_workerThreadId != 0 && IsPointOnTaskbar(ms->pt)) {
                        PostThreadMessageW(
                            g_workerThreadId, WM_APP_MIDDLE_CLICK_TASKBAR, 0,
                            MAKELPARAM(ms->pt.x, ms->pt.y));
                    }
                }
            }
        }
    }

    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    IUIAutomation* automation = nullptr;
    HRESULT hrUia = CoCreateInstance(CLSID_CUIAutomation, nullptr,
                                     CLSCTX_INPROC_SERVER,
                                     IID_PPV_ARGS(&automation));
    if (FAILED(hrUia)) {
        Wh_Log(L"CoCreateInstance(CUIAutomation) failed: 0x%08X",
               static_cast<unsigned>(hrUia));
    }

    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_APP_MIDDLE_CLICK_TASKBAR && automation) {
            POINT pt{GET_X_LPARAM(msg.lParam), GET_Y_LPARAM(msg.lParam)};
            if (IsPointOnClockOrBell(automation, pt)) {
                ClearAllWindowsNotifications();
            }
        }
    }

    if (automation) {
        automation->Release();
    }
    winrt::uninit_apartment();
    return 0;
}

DWORD WINAPI HookThreadProc(LPVOID) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc,
                                    GetModuleHandleW(nullptr), 0);
    if (!g_mouseHook) {
        Wh_Log(L"SetWindowsHookExW(WH_MOUSE_LL) failed: %lu", GetLastError());
        return 1;
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
    }

    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = nullptr;
    return 0;
}

void StopThread(HANDLE& thread, DWORD& threadId) {
    if (!thread) {
        return;
    }

    while (!PostThreadMessageW(threadId, WM_QUIT, 0, 0) &&
           WaitForSingleObject(thread, 10) == WAIT_TIMEOUT) {
    }
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    thread = nullptr;
    threadId = 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    Wh_Log(L">");

    g_stopping = false;
    g_middleDownOnTaskbar = false;

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0,
                     &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread(WorkerThreadProc) failed: %lu", GetLastError());
        return FALSE;
    }

    g_hookThread =
        CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &g_hookThreadId);
    if (!g_hookThread) {
        Wh_Log(L"CreateThread(HookThreadProc) failed: %lu", GetLastError());
        g_stopping = true;
        StopThread(g_workerThread, g_workerThreadId);
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
}

void WhTool_ModUninit() {
    Wh_Log(L">");

    g_stopping = true;
    StopThread(g_hookThread, g_hookThreadId);
    StopThread(g_workerThread, g_workerThreadId);
}


#include <shellapi.h>
#include <cstdio>
#include <cwchar>

// clang-format off
#if !__has_include(<windhawk_tool_mod.h>)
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
#endif
// clang-format on
