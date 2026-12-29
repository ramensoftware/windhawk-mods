// ==WindhawkMod==
// @id              taskbar-clock-clear-notifications
// @name            Clear notifications on middle click
// @description     Middle-click the taskbar clock or notification bell to clear all Windows notifications
// @version         1.0.0
// @author          Makstuff
// @github          https://github.com/Makstuff
// @include         windhawk.exe
// @compilerOptions -ldwmapi -lole32 -loleaut32 -lruntimeobject -lshell32 -luser32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Clear notifications on middle click

Middle-click the clock or notification bell in the Windows 11 taskbar to clear
all notifications immediately (cannot be undone).

Requires Windows notification access to be enabled under **Settings → Privacy &
security → Notifications → Let apps access your notifications**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- openFlyoutWhenClosed: false
  $name: Open notification center if closed
  $description: Open the Notification Center flyout when middle-clicking while it is closed.
- closeFlyoutWhenOpen: true
  $name: Close notification center if open
  $description: Close the Notification Center flyout when middle-clicking while it is open.
*/
// ==/WindhawkModSettings==

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif

#include <windows.h>
#include <dwmapi.h>
#include <uiautomation.h>
#include <windowsx.h>

#include <atomic>
#include <string>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/base.h>

namespace {

constexpr UINT WM_APP_MIDDLE_CLICK_FALLBACK = WM_APP + 1;
constexpr UINT WM_APP_CLEAR_NOTIFICATIONS = WM_APP + 2;
constexpr UINT WM_APP_REFRESH_RECTS = WM_APP + 3;
constexpr UINT_PTR TIMER_ID_POST_CLEAR_REFRESH = 1;

struct CachedTaskbarInfo {
    HWND hWnd = nullptr;
    RECT taskbarRect{};
};

std::atomic<bool> g_stopping{false};
std::atomic<bool> g_openFlyoutWhenClosed{false};
std::atomic<bool> g_closeFlyoutWhenOpen{true};

HANDLE g_hookThread = nullptr;
HANDLE g_workerThread = nullptr;
DWORD g_hookThreadId = 0;
DWORD g_workerThreadId = 0;
HHOOK g_mouseHook = nullptr;

// Hook-thread-only state.
bool g_middleDownOnTaskbar = false;
bool g_middleDownOnCachedButton = false;
bool g_swallowMiddleUp = false;
POINT g_middleDownPt{};

// Shared cache of clock/bell button rects and taskbar rects, updated by the
// worker thread and read non-blockingly by the mouse hook thread.
SRWLOCK g_cacheLock = SRWLOCK_INIT;
std::vector<RECT> g_cachedButtonRects;
std::vector<CachedTaskbarInfo> g_cachedTaskbars;

UINT g_wmTaskbarCreated = 0;

void LoadSettings() {
    g_openFlyoutWhenClosed.store(
        Wh_GetIntSetting(L"openFlyoutWhenClosed") != 0,
        std::memory_order_relaxed);
    g_closeFlyoutWhenOpen.store(
        Wh_GetIntSetting(L"closeFlyoutWhenOpen") != 0,
        std::memory_order_relaxed);
}

HWND GetTaskbarRootAtPoint(POINT pt) {
    HWND hWnd = WindowFromPoint(pt);
    if (!hWnd) {
        return nullptr;
    }

    HWND hRoot = GetAncestor(hWnd, GA_ROOT);
    if (!hRoot) {
        hRoot = hWnd;
    }

    WCHAR className[64]{};
    if (!GetClassNameW(hRoot, className, ARRAYSIZE(className))) {
        return nullptr;
    }

    if (_wcsicmp(className, L"Shell_TrayWnd") == 0 ||
        _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
        return hRoot;
    }

    return nullptr;
}

bool IsNotificationCenterOpen() {
    HWND fg = GetForegroundWindow();
    if (!fg || !IsWindowVisible(fg)) {
        return false;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(fg, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked != 0) {
        return false;
    }

    RECT rc{};
    if (!GetWindowRect(fg, &rc) || (rc.right - rc.left) < 100 ||
        (rc.bottom - rc.top) < 100) {
        return false;
    }

    WCHAR cls[64]{};
    if (!GetClassNameW(fg, cls, ARRAYSIZE(cls))) {
        return false;
    }

    if (_wcsicmp(cls, L"Windows.UI.Core.CoreWindow") != 0 &&
        _wcsicmp(cls, L"Xaml_WindowedPopupClass") != 0) {
        return false;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (!pid) {
        return false;
    }

    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) {
        return false;
    }

    WCHAR path[MAX_PATH]{};
    DWORD len = ARRAYSIZE(path);
    bool isShellHost = false;
    if (QueryFullProcessImageNameW(hProc, 0, path, &len)) {
        const WCHAR* fileName = wcsrchr(path, L'\\');
        fileName = fileName ? fileName + 1 : path;
        isShellHost =
            _wcsicmp(fileName, L"ShellExperienceHost.exe") == 0 ||
            _wcsicmp(fileName, L"ShellHost.exe") == 0;
    }
    CloseHandle(hProc);
    return isShellHost;
}

enum class CacheHitResult {
    Hit,
    Miss,
    Stale,
};

CacheHitResult CheckCachedButtonRect(HWND hTaskbar, POINT pt) {
    if (!TryAcquireSRWLockShared(&g_cacheLock)) {
        return CacheHitResult::Stale;
    }

    CacheHitResult result = CacheHitResult::Miss;

    if (g_cachedButtonRects.empty()) {
        result = CacheHitResult::Stale;
    } else {
        RECT curTaskbarRect{};
        bool taskbarFound = false;
        if (GetWindowRect(hTaskbar, &curTaskbarRect)) {
            for (const auto& tb : g_cachedTaskbars) {
                if (tb.hWnd == hTaskbar &&
                    EqualRect(&tb.taskbarRect, &curTaskbarRect)) {
                    taskbarFound = true;
                    break;
                }
            }
        }

        if (!taskbarFound) {
            result = CacheHitResult::Stale;
        } else {
            for (const auto& rc : g_cachedButtonRects) {
                if (PtInRect(&rc, pt)) {
                    result = CacheHitResult::Hit;
                    break;
                }
            }
        }
    }

    ReleaseSRWLockShared(&g_cacheLock);
    return result;
}

bool IsPointInCachedRectsLocked(POINT pt) {
    for (const auto& rc : g_cachedButtonRects) {
        if (PtInRect(&rc, pt)) {
            return true;
        }
    }
    return false;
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

bool GetElementRect(IUIAutomationElement* el, RECT* outRect) {
    if (!el || !outRect) {
        return false;
    }
    RECT rc{};
    if (FAILED(el->get_CurrentBoundingRectangle(&rc))) {
        return false;
    }
    if (rc.right <= rc.left || rc.bottom <= rc.top) {
        return false;
    }
    *outRect = rc;
    return true;
}

bool HasAncestorAutomationId(IUIAutomationTreeWalker* walker,
                             IUIAutomationElement* el,
                             const wchar_t* targetAutoId) {
    winrt::com_ptr<IUIAutomationElement> current;
    current.copy_from(el);
    for (int depth = 0; depth < 6 && current; depth++) {
        if (GetElementAutomationId(current.get()) == targetAutoId) {
            return true;
        }
        winrt::com_ptr<IUIAutomationElement> parent;
        if (FAILED(walker->GetParentElement(current.get(), parent.put())) ||
            !parent) {
            break;
        }
        current = std::move(parent);
    }
    return false;
}

BOOL CALLBACK EnumTaskbarWindowsProc(HWND hWnd, LPARAM lParam) {
    auto* list = reinterpret_cast<std::vector<CachedTaskbarInfo>*>(lParam);
    WCHAR className[64]{};
    if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
        (_wcsicmp(className, L"Shell_TrayWnd") == 0 ||
         _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0)) {
        RECT rc{};
        if (GetWindowRect(hWnd, &rc)) {
            list->push_back({hWnd, rc});
        }
    }
    return TRUE;
}

// Finds the Clock + Notification Bell rect on each taskbar without matching
// Quick Settings (ControlCenterButton) segments:
//  1. Prefer an element with AutomationId "NotificationCenterButton" if exposed
//     by the Windows build.
//  2. Otherwise, pick only the last non-ControlCenterButton
//     "SystemTray.OmniButtonLeft" in each taskbar (the Clock) and union it with
//     its immediately following "SystemTray.OmniButtonRight" (the Bell).
void RefreshCachedButtonRects(IUIAutomation* automation) {
    if (!automation) {
        return;
    }

    std::vector<CachedTaskbarInfo> taskbars;
    EnumWindows(EnumTaskbarWindowsProc, reinterpret_cast<LPARAM>(&taskbars));

    winrt::com_ptr<IUIAutomationTreeWalker> walker;
    if (FAILED(automation->get_RawViewWalker(walker.put())) || !walker) {
        return;
    }

    VARIANT vNotifId{};
    vNotifId.vt = VT_BSTR;
    vNotifId.bstrVal = SysAllocString(L"NotificationCenterButton");

    VARIANT vOmniLeft{};
    vOmniLeft.vt = VT_BSTR;
    vOmniLeft.bstrVal = SysAllocString(L"SystemTray.OmniButtonLeft");

    winrt::com_ptr<IUIAutomationCondition> cNotifId;
    winrt::com_ptr<IUIAutomationCondition> cOmniLeft;
    automation->CreatePropertyCondition(UIA_AutomationIdPropertyId, vNotifId,
                                        cNotifId.put());
    automation->CreatePropertyCondition(UIA_ClassNamePropertyId, vOmniLeft,
                                        cOmniLeft.put());

    std::vector<RECT> rects;

    for (const auto& tb : taskbars) {
        winrt::com_ptr<IUIAutomationElement> trayEl;
        if (FAILED(automation->ElementFromHandle(tb.hWnd, trayEl.put())) ||
            !trayEl) {
            continue;
        }

        // Strategy 1: Direct NotificationCenterButton group by AutomationId.
        bool foundForTaskbar = false;
        if (cNotifId) {
            winrt::com_ptr<IUIAutomationElement> notifEl;
            if (SUCCEEDED(trayEl->FindFirst(TreeScope_Descendants,
                                            cNotifId.get(), notifEl.put())) &&
                notifEl) {
                RECT rc{};
                if (GetElementRect(notifEl.get(), &rc)) {
                    rects.push_back(rc);
                    foundForTaskbar = true;
                }
            }
        }

        // Strategy 2: Last OmniButtonLeft (+ adjacent OmniButtonRight) in this
        // taskbar, skipping any segment inside ControlCenterButton.
        if (!foundForTaskbar && cOmniLeft) {
            winrt::com_ptr<IUIAutomationElementArray> found;
            if (SUCCEEDED(trayEl->FindAll(TreeScope_Descendants,
                                          cOmniLeft.get(), found.put())) &&
                found) {
                int count = 0;
                found->get_Length(&count);
                for (int i = count - 1; i >= 0; i--) {
                    winrt::com_ptr<IUIAutomationElement> el;
                    if (FAILED(found->GetElement(i, el.put())) || !el) {
                        continue;
                    }
                    if (HasAncestorAutomationId(walker.get(), el.get(),
                                                L"ControlCenterButton")) {
                        continue;
                    }
                    RECT rc{};
                    if (GetElementRect(el.get(), &rc)) {
                        winrt::com_ptr<IUIAutomationElement> next;
                        if (SUCCEEDED(walker->GetNextSiblingElement(
                                el.get(), next.put())) &&
                            next &&
                            GetElementClassName(next.get()) ==
                                L"SystemTray.OmniButtonRight") {
                            RECT rcNext{};
                            if (GetElementRect(next.get(), &rcNext)) {
                                UnionRect(&rc, &rc, &rcNext);
                            }
                        }
                        rects.push_back(rc);
                        break;
                    }
                }
            }
        }
    }

    VariantClear(&vNotifId);
    VariantClear(&vOmniLeft);

    AcquireSRWLockExclusive(&g_cacheLock);
    g_cachedTaskbars = std::move(taskbars);
    g_cachedButtonRects = std::move(rects);
    ReleaseSRWLockExclusive(&g_cacheLock);
}

void ClearAllWindowsNotifications() {
    using namespace winrt::Windows::UI::Notifications::Management;

    try {
        auto listener = UserNotificationListener::Current();
        auto access = listener.RequestAccessAsync().get();
        if (access != UserNotificationListenerAccessStatus::Allowed) {
            Wh_Log(L"UserNotificationListener access denied (%d)",
                   static_cast<int>(access));
            return;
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
                g_middleDownOnTaskbar = false;
                g_middleDownOnCachedButton = false;
                g_swallowMiddleUp = false;

                HWND hTaskbar = GetTaskbarRootAtPoint(ms->pt);
                if (hTaskbar) {
                    g_middleDownOnTaskbar = true;
                    g_middleDownPt = ms->pt;
                    CacheHitResult hit = CheckCachedButtonRect(hTaskbar, ms->pt);
                    if (hit == CacheHitResult::Hit) {
                        g_middleDownOnCachedButton = true;
                        bool flyoutOpen = IsNotificationCenterOpen();
                        bool allowToggle =
                            flyoutOpen
                                ? g_closeFlyoutWhenOpen.load(
                                      std::memory_order_relaxed)
                                : g_openFlyoutWhenClosed.load(
                                      std::memory_order_relaxed);
                        if (!allowToggle) {
                            g_swallowMiddleUp = true;
                            return 1;
                        }
                    } else if (hit == CacheHitResult::Stale &&
                               g_workerThreadId != 0) {
                        PostThreadMessageW(g_workerThreadId,
                                           WM_APP_REFRESH_RECTS, 0, 0);
                    }
                }
            } else if (wParam == WM_MBUTTONUP) {
                bool swallow = g_swallowMiddleUp;
                bool wasCachedButton = g_middleDownOnCachedButton;
                bool wasTaskbar = g_middleDownOnTaskbar;
                POINT downPt = g_middleDownPt;

                g_swallowMiddleUp = false;
                g_middleDownOnCachedButton = false;
                g_middleDownOnTaskbar = false;

                if (wasTaskbar && g_workerThreadId != 0) {
                    HWND hTaskbar = GetTaskbarRootAtPoint(ms->pt);
                    if (hTaskbar) {
                        if (wasCachedButton &&
                            CheckCachedButtonRect(hTaskbar, ms->pt) ==
                                CacheHitResult::Hit) {
                            PostThreadMessageW(g_workerThreadId,
                                               WM_APP_CLEAR_NOTIFICATIONS, 0,
                                               0);
                        } else if (!wasCachedButton &&
                                   CheckCachedButtonRect(hTaskbar, ms->pt) ==
                                       CacheHitResult::Stale) {
                            PostThreadMessageW(
                                g_workerThreadId, WM_APP_MIDDLE_CLICK_FALLBACK,
                                MAKEWPARAM(downPt.x, downPt.y),
                                MAKELPARAM(ms->pt.x, ms->pt.y));
                        }
                    }
                }

                if (swallow) {
                    return 1;
                }
            }
        }
    }

    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

LRESULT CALLBACK WorkerWndProc(HWND hWnd,
                               UINT msg,
                               WPARAM wParam,
                               LPARAM lParam) {
    if (msg == WM_DISPLAYCHANGE || msg == WM_SETTINGCHANGE ||
        (g_wmTaskbarCreated != 0 && msg == g_wmTaskbarCreated)) {
        if (g_workerThreadId != 0) {
            PostThreadMessageW(g_workerThreadId, WM_APP_REFRESH_RECTS, 0, 0);
        }
        return 0;
    }

    if (msg == WM_TIMER && wParam == TIMER_ID_POST_CLEAR_REFRESH) {
        KillTimer(hWnd, TIMER_ID_POST_CLEAR_REFRESH);
        if (g_workerThreadId != 0) {
            PostThreadMessageW(g_workerThreadId, WM_APP_REFRESH_RECTS, 0, 0);
        }
        return 0;
    }

    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    g_wmTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSW wc{};
    wc.lpfnWndProc = WorkerWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"WH_ClearNotif_HelperWnd";
    RegisterClassW(&wc);

    HWND helperWnd = CreateWindowExW(
        0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, nullptr, nullptr,
        wc.hInstance, nullptr);

    winrt::com_ptr<IUIAutomation> automation;
    HRESULT hrUia = CoCreateInstance(CLSID_CUIAutomation, nullptr,
                                     CLSCTX_INPROC_SERVER,
                                     IID_PPV_ARGS(automation.put()));
    if (FAILED(hrUia)) {
        Wh_Log(L"CoCreateInstance(CUIAutomation) failed: 0x%08X",
               static_cast<unsigned>(hrUia));
    } else {
        RefreshCachedButtonRects(automation.get());
    }

    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            continue;
        }

        if (msg.message == WM_APP_CLEAR_NOTIFICATIONS) {
            ClearAllWindowsNotifications();
            if (helperWnd) {
                SetTimer(helperWnd, TIMER_ID_POST_CLEAR_REFRESH, 300, nullptr);
            }
        } else if (msg.message == WM_APP_MIDDLE_CLICK_FALLBACK && automation) {
            RefreshCachedButtonRects(automation.get());
            POINT downPt{static_cast<short>(LOWORD(msg.wParam)),
                         static_cast<short>(HIWORD(msg.wParam))};
            POINT upPt{GET_X_LPARAM(msg.lParam), GET_Y_LPARAM(msg.lParam)};

            AcquireSRWLockShared(&g_cacheLock);
            bool bothInButton = IsPointInCachedRectsLocked(downPt) &&
                                IsPointInCachedRectsLocked(upPt);
            ReleaseSRWLockShared(&g_cacheLock);

            if (bothInButton) {
                ClearAllWindowsNotifications();
                if (helperWnd) {
                    SetTimer(helperWnd, TIMER_ID_POST_CLEAR_REFRESH, 300,
                             nullptr);
                }
            }
        } else if (msg.message == WM_APP_REFRESH_RECTS && automation) {
            RefreshCachedButtonRects(automation.get());
        }
    }

    if (helperWnd) {
        DestroyWindow(helperWnd);
    }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);

    automation = nullptr;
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
    g_middleDownOnCachedButton = false;
    g_swallowMiddleUp = false;
    LoadSettings();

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
    LoadSettings();
}

void WhTool_ModUninit() {
    Wh_Log(L">");

    g_stopping = true;
    StopThread(g_hookThread, g_hookThreadId);
    StopThread(g_workerThread, g_workerThreadId);

    AcquireSRWLockExclusive(&g_cacheLock);
    g_cachedButtonRects.clear();
    g_cachedTaskbars.clear();
    ReleaseSRWLockExclusive(&g_cacheLock);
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
