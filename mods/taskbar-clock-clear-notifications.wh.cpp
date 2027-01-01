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
all notifications immediately (cannot be undone). By default, the Notification
Center stays closed when closed and closes when open (configurable in settings).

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

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/base.h>

#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif
#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

namespace {

// Re-queries the clock/bell rects, then clears only if both the press and the
// release points are inside them.
constexpr UINT WM_APP_VERIFY_AND_CLEAR = WM_APP + 1;
constexpr UINT WM_APP_REFRESH_RECTS = WM_APP + 2;

struct CachedTaskbarInfo {
    HWND hWnd = nullptr;
    RECT taskbarRect{};
};

std::atomic<bool> g_stopping{false};
std::atomic<bool> g_openFlyoutWhenClosed{false};
std::atomic<bool> g_closeFlyoutWhenOpen{true};
std::atomic<HWND> g_openNotifCenterHwnd{nullptr};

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

// Runs ONLY on the worker thread (never inside WH_MOUSE_LL, because
// DwmGetWindowAttribute performs synchronous IPC to dwm.exe and can deadlock
// the compositor if called while the kernel raw-input hook lock is held).
bool IsNotificationCenterWindow(HWND hWnd) {
    if (!hWnd) {
        return false;
    }

    // Cheap class-name check first: it rejects nearly every window, so the DWM
    // query and process lookup below only run for shell flyout candidates.
    WCHAR cls[64]{};
    if (!GetClassNameW(hWnd, cls, ARRAYSIZE(cls))) {
        return false;
    }

    if (_wcsicmp(cls, L"Windows.UI.Core.CoreWindow") != 0 &&
        _wcsicmp(cls, L"Xaml_WindowedPopupClass") != 0) {
        return false;
    }

    if (!IsWindowVisible(hWnd)) {
        return false;
    }

    RECT rc{};
    if (!GetWindowRect(hWnd, &rc) || (rc.right - rc.left) < 100 ||
        (rc.bottom - rc.top) < 100) {
        return false;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked != 0) {
        return false;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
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

void UpdateOpenNotificationCenterState() {
    HWND fg = GetForegroundWindow();
    if (IsNotificationCenterWindow(fg)) {
        g_openNotifCenterHwnd.store(fg, std::memory_order_relaxed);
    } else {
        g_openNotifCenterHwnd.store(nullptr, std::memory_order_relaxed);
    }
}

void CALLBACK WinEventProc(HWINEVENTHOOK hWinEventHook,
                           DWORD event,
                           HWND hwnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD idEventThread,
                           DWORD dwmsEventTime) {
    (void)hWinEventHook;
    (void)event;
    (void)hwnd;
    (void)idEventThread;
    (void)dwmsEventTime;

    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF) {
        return;
    }

    UpdateOpenNotificationCenterState();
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
// Quick Settings (ControlCenterButton) segments. Returns true if at least one
// button rect was cached.
bool RefreshCachedButtonRects(IUIAutomation* automation) {
    if (!automation) {
        return false;
    }

    std::vector<CachedTaskbarInfo> taskbars;
    EnumWindows(EnumTaskbarWindowsProc, reinterpret_cast<LPARAM>(&taskbars));

    winrt::com_ptr<IUIAutomationTreeWalker> walker;
    if (FAILED(automation->get_RawViewWalker(walker.put())) || !walker) {
        return false;
    }

    VARIANT vNotifId{};
    vNotifId.vt = VT_BSTR;
    vNotifId.bstrVal = SysAllocString(L"NotificationCenterButton");

    VARIANT vOmniLeft{};
    vOmniLeft.vt = VT_BSTR;
    vOmniLeft.bstrVal = SysAllocString(L"SystemTray.OmniButtonLeft");

    winrt::com_ptr<IUIAutomationCondition> cNotifId;
    winrt::com_ptr<IUIAutomationCondition> cOmniLeft;
    winrt::com_ptr<IUIAutomationCondition> cOr;
    automation->CreatePropertyCondition(UIA_AutomationIdPropertyId, vNotifId,
                                        cNotifId.put());
    automation->CreatePropertyCondition(UIA_ClassNamePropertyId, vOmniLeft,
                                        cOmniLeft.put());
    if (cNotifId && cOmniLeft) {
        automation->CreateOrCondition(cNotifId.get(), cOmniLeft.get(),
                                      cOr.put());
    }

    std::vector<RECT> rects;

    if (cOr) {
        for (const auto& tb : taskbars) {
            winrt::com_ptr<IUIAutomationElement> trayEl;
            if (FAILED(automation->ElementFromHandle(tb.hWnd, trayEl.put())) ||
                !trayEl) {
                continue;
            }

            winrt::com_ptr<IUIAutomationElementArray> found;
            if (FAILED(trayEl->FindAll(TreeScope_Descendants, cOr.get(),
                                       found.put())) ||
                !found) {
                continue;
            }

            int count = 0;
            found->get_Length(&count);

            // Strategy 1: Direct NotificationCenterButton group by AutomationId.
            bool foundForTaskbar = false;
            for (int i = 0; i < count; i++) {
                winrt::com_ptr<IUIAutomationElement> el;
                if (FAILED(found->GetElement(i, el.put())) || !el) {
                    continue;
                }
                if (GetElementAutomationId(el.get()) ==
                    L"NotificationCenterButton") {
                    RECT rc{};
                    if (GetElementRect(el.get(), &rc)) {
                        rects.push_back(rc);
                        foundForTaskbar = true;
                        break;
                    }
                }
            }

            // Strategy 2: Last OmniButtonLeft (+ adjacent OmniButtonRight) in
            // this taskbar, skipping any segment inside ControlCenterButton.
            if (!foundForTaskbar) {
                for (int i = count - 1; i >= 0; i--) {
                    winrt::com_ptr<IUIAutomationElement> el;
                    if (FAILED(found->GetElement(i, el.put())) || !el) {
                        continue;
                    }
                    if (GetElementClassName(el.get()) !=
                        L"SystemTray.OmniButtonLeft") {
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
                        InflateRect(&rc, 4, 2);
                        IntersectRect(&rc, &rc, &tb.taskbarRect);
                        rects.push_back(rc);
                        break;
                    }
                }
            }
        }
    }

    VariantClear(&vNotifId);
    VariantClear(&vOmniLeft);

    bool hasRects = !rects.empty();
    Wh_Log(L"RefreshCachedButtonRects: taskbars=%zu rects=%zu",
           taskbars.size(), rects.size());

    AcquireSRWLockExclusive(&g_cacheLock);
    g_cachedTaskbars = std::move(taskbars);
    g_cachedButtonRects = std::move(rects);
    ReleaseSRWLockExclusive(&g_cacheLock);

    return hasRects;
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

        try {
            listener.ClearNotifications();
            return;
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"ClearNotifications failed: 0x%08X, removing one by one",
                   static_cast<unsigned>(e.code()));
        }

        // Fallback only if the bulk clear failed.
        auto notifications =
            listener.GetNotificationsAsync(NotificationKinds::Toast).get();
        for (auto const& n : notifications) {
            try {
                listener.RemoveNotification(n.Id());
            } catch (...) {
            }
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"ClearAllWindowsNotifications failed: 0x%08X",
               static_cast<unsigned>(e.code()));
    } catch (...) {
    }
}

// Strict WH_MOUSE_LL rule: NO DwmGetWindowAttribute, NO OpenProcess, NO Wh_Log,
// NO COM/UIA, and NO blocking locks here.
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
                        HWND notifHwnd = g_openNotifCenterHwnd.load(
                            std::memory_order_relaxed);
                        bool flyoutOpen = notifHwnd != nullptr &&
                                          GetForegroundWindow() == notifHwnd &&
                                          IsWindowVisible(notifHwnd);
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
                    } else if (g_workerThreadId != 0) {
                        // Stale: the taskbar changed. Miss: the clock/bell may
                        // have grown since the last refresh. Refresh on the
                        // worker either way (no UIA work in the hook).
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
                        CacheHitResult upHit =
                            CheckCachedButtonRect(hTaskbar, ms->pt);
                        // The cache only decides whether to swallow. The
                        // destructive clear is always re-verified on the
                        // worker against freshly queried rects, so a stale
                        // cache (e.g. the clock shrank and the old rect now
                        // overlaps the volume icon) can never clear.
                        bool verify = wasCachedButton
                                          ? upHit == CacheHitResult::Hit
                                          : upHit != CacheHitResult::Miss;
                        if (verify) {
                            PostThreadMessageW(
                                g_workerThreadId, WM_APP_VERIFY_AND_CLEAR,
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

DWORD WINAPI WorkerThreadProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    UpdateOpenNotificationCenterState();

    HWINEVENTHOOK fgHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEventProc,
        0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    HWINEVENTHOOK cloakHook = SetWinEventHook(
        EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, WinEventProc, 0,
        0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);

    winrt::com_ptr<IUIAutomation> automation;
    HRESULT hrUia = CoCreateInstance(CLSID_CUIAutomation, nullptr,
                                     CLSCTX_INPROC_SERVER,
                                     IID_PPV_ARGS(automation.put()));

    UINT_PTR postClearTimer = 0;
    UINT_PTR retryInitTimer = 0;
    int retryCount = 0;
    bool lastRefreshOk = false;

    auto refresh = [&]() {
        lastRefreshOk =
            automation && RefreshCachedButtonRects(automation.get());
        return lastRefreshOk;
    };

    // On-demand refresh. Starts the retry timer only when the button was
    // found before and is now missing (e.g. explorer restart), so a setup
    // where it is never found doesn't get a retry burst on every click.
    auto refreshOnDemand = [&]() {
        bool wasOk = lastRefreshOk;
        if (!refresh() && wasOk && !retryInitTimer) {
            retryCount = 0;
            retryInitTimer = SetTimer(nullptr, 0, 1000, nullptr);
        }
    };

    if (FAILED(hrUia)) {
        Wh_Log(L"CoCreateInstance(CUIAutomation) failed: 0x%08X",
               static_cast<unsigned>(hrUia));
    } else if (!refresh()) {
        // At boot or right after an explorer restart, the XAML taskbar repeater
        // can take a few seconds to populate; retry until the clock/bell rect
        // appears.
        retryInitTimer = SetTimer(nullptr, 0, 1000, nullptr);
    }

    auto schedulePostClearRefresh = [&postClearTimer]() {
        if (postClearTimer) {
            KillTimer(nullptr, postClearTimer);
        }
        postClearTimer = SetTimer(nullptr, 0, 300, nullptr);
    };

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd != nullptr) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            continue;
        }

        if (msg.message == WM_TIMER) {
            if (postClearTimer && msg.wParam == postClearTimer) {
                KillTimer(nullptr, postClearTimer);
                postClearTimer = 0;
                refresh();
            } else if (retryInitTimer && msg.wParam == retryInitTimer) {
                retryCount++;
                bool ok = refresh();
                if (ok || retryCount >= 15) {
                    KillTimer(nullptr, retryInitTimer);
                    retryInitTimer = 0;
                }
            } else {
                DispatchMessageW(&msg);
            }
        } else if (msg.message == WM_APP_VERIFY_AND_CLEAR && automation) {
            refreshOnDemand();
            POINT downPt{static_cast<short>(LOWORD(msg.wParam)),
                         static_cast<short>(HIWORD(msg.wParam))};
            POINT upPt{GET_X_LPARAM(msg.lParam), GET_Y_LPARAM(msg.lParam)};

            AcquireSRWLockShared(&g_cacheLock);
            bool bothInButton = IsPointInCachedRectsLocked(downPt) &&
                                IsPointInCachedRectsLocked(upPt);
            ReleaseSRWLockShared(&g_cacheLock);

            if (bothInButton) {
                ClearAllWindowsNotifications();
                schedulePostClearRefresh();
            }
        } else if (msg.message == WM_APP_REFRESH_RECTS && automation) {
            MSG dup{};
            while (PeekMessageW(&dup, nullptr, WM_APP_REFRESH_RECTS,
                                WM_APP_REFRESH_RECTS, PM_REMOVE)) {
            }
            refreshOnDemand();
        } else {
            DispatchMessageW(&msg);
        }
    }

    if (postClearTimer) {
        KillTimer(nullptr, postClearTimer);
    }
    if (retryInitTimer) {
        KillTimer(nullptr, retryInitTimer);
    }
    if (cloakHook) {
        UnhookWinEvent(cloakHook);
    }
    if (fgHook) {
        UnhookWinEvent(fgHook);
    }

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
    g_openNotifCenterHwnd = nullptr;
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
    g_openNotifCenterHwnd = nullptr;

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
