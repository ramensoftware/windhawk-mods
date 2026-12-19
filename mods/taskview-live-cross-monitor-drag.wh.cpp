// ==WindhawkMod==
// @id              taskview-live-cross-monitor-drag
// @name            Task View Live Cross-Monitor Drag
// @description     Smoothly drag windows between monitors in Windows 11 Task View with live floating thumbnail preview and instant in-place grid refresh
// @version         1.0.0
// @author          FalcO0O
// @github          https://github.com/FalcO0O
// @include         explorer.exe
// @compilerOptions -luser32 -lgdi32 -lole32 -loleaut32 -luuid -lshell32 -lshcore -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Task View Live Cross-Monitor Drag

Drag window thumbnails between monitors directly in Windows 11 Task View (`Win + Tab`). A live
floating DWM thumbnail preview follows the cursor across displays, and both monitor grids refresh
in place on drop. Supports normal, maximized, and minimized windows.

## Installation
1. In Windhawk, create a new mod, paste `taskview-live-cross-monitor-drag.wh.cpp`, and click **Compile mod**.
2. Disable **Fancy Task View Cross-Monitor Drag** if installed so both mods do not handle the same drag gesture.

## Elevated (Administrator) Windows (Optional)
Windows UIPI prevents non-elevated `explorer.exe` from moving elevated windows. Without the optional
helper, non-elevated windows work normally and elevated windows stay on their monitor.

For the optional helper source (`taskview-move-helper.cpp`), build instructions, and
`install-helper.ps1` / `uninstall-helper.ps1` scripts, see the repository:
https://github.com/FalcO0O/taskview-live-cross-monitor-drag

Once `taskview-move-helper.exe` is placed next to `install-helper.ps1`, run it once from an
**Administrator PowerShell**:

```powershell
powershell -ExecutionPolicy Bypass -File "C:\path\to\install-helper.ps1"
```

This registers and starts the `TaskViewLiveMoveHelper` Scheduled Task to launch
`taskview-move-helper.exe` at logon with `RunLevel Highest` and no UAC prompt on subsequent reboots.
To remove it, run `uninstall-helper.ps1` from an Administrator PowerShell.

## Settings
- **EnableMovement:** Enable or disable cross-monitor dragging.
- **ShowDragPreview:** Show a live floating DWM thumbnail card under the cursor while dragging.
- **RefreshMode:** After moving a window, choose `live` (in-place refresh), `reopen` (fallback), `close`, or `stay`.
- **GeometryChoice:** Initial sizing on a new monitor (`proportional`, `pixels`, or `dpi`).
- **KeepEdgeAlignment:** Preserve nearest-edge alignment on the destination monitor.
- **RememberPerMonitorGeometry:** Remember each window's position and size per monitor.
- **AllowMaximized:** Allow dragging maximized windows and re-maximizing them on drop.
- **UseElevatedHelper:** Forward elevated-window moves to `taskview-move-helper.exe` when running.

## Compatibility & Limitations
- Tested on Windows 11 26H2 (`twinui.pcshell.dll` `10.0.26100.9949`). If a future Windows update
  breaks in-place refresh, switch **After moving a window** (`RefreshMode`) to
  *Close and reopen Task View (fallback)* (`reopen`).
- Virtual desktop assignments are unchanged when moving windows between monitors.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- EnableMovement: true
  $name: Enable cross-monitor dragging
- ShowDragPreview: true
  $name: Show live floating thumbnail while dragging
- RefreshMode: live
  $name: After moving a window
  $options:
    - live: Update Task View in place (no reopen)
    - reopen: Close and reopen Task View (fallback)
    - close: Close Task View
    - stay: Keep Task View open without refresh
- GeometryChoice: proportional
  $name: Initial window sizing
  $options:
    - proportional: Scale relative to the monitor
    - pixels: Keep pixel dimensions when possible
    - dpi: Scale according to display DPI
- KeepEdgeAlignment: false
  $name: Preserve nearest-edge alignment
- RememberPerMonitorGeometry: true
  $name: Remember window position and size per monitor
- AllowMaximized: true
  $name: Move maximized windows
- UseElevatedHelper: true
  $name: Use taskview-move-helper.exe for elevated windows (optional)
*/
// ==/WindhawkModSettings==

#ifndef WINVER
#define WINVER 0x0A00
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#ifndef NTDDI_VERSION
#define NTDDI_VERSION 0x0A000006
#endif

#include <windhawk_utils.h>

#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <strsafe.h>
#include <uiautomation.h>

#include <atomic>
#include <cwchar>
#include <new>
#include <vector>

#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif

static constexpr UINT kInspect = WM_APP + 0x61;
static constexpr UINT kMove = WM_APP + 0x62;
static constexpr UINT kOverlayStart = WM_APP + 0x63;
static constexpr UINT kOverlayMove = WM_APP + 0x64;
static constexpr UINT kOverlayHide = WM_APP + 0x65;
static constexpr UINT kReevaluateFrames = WM_APP + 0x66;
static constexpr UINT kCancelDrag = WM_APP + 0x67;
static constexpr UINT_PTR kReevaluateTimerId = 1;

// Settings
static std::atomic<bool> g_enableMovement = true;
static std::atomic<bool> g_showDragPreview = true;
static std::atomic<bool> g_allowMaximized = true;
static std::atomic<int> g_geometryMode = 0;  // 0 proportional, 1 pixels, 2 DPI
static std::atomic<bool> g_keepEdgeAlignment = false;
static std::atomic<bool> g_rememberPerMonitorGeometry = true;
static std::atomic<bool> g_useElevatedHelper = true;
static std::atomic<int> g_refreshMode = 0;   // 0 live, 1 reopen, 2 close, 3 stay

// Threads & synchronization
static HANDLE g_mouseThread = nullptr;
static DWORD g_mouseThreadId = 0;
static HANDLE g_mouseReady = nullptr;
static HHOOK g_mouseHook = nullptr;
static LONG g_mouseStatus = 0;

static HANDLE g_worker = nullptr;
static DWORD g_workerId = 0;
static HANDLE g_workerReady = nullptr;

static HANDLE g_moveThread = nullptr;
static DWORD g_moveThreadId = 0;
static HANDLE g_moveReady = nullptr;

static HANDLE g_overlayThread = nullptr;
static DWORD g_overlayThreadId = 0;
static HANDLE g_overlayReady = nullptr;

static std::atomic<bool> g_threadsStarted = false;
static SRWLOCK g_threadsLock = SRWLOCK_INIT;

// Drag state (shared via atomics / thread-local)
static LONG g_dragSequence = 0;
static volatile LONG g_mousePressed = 0;
static std::atomic<bool> g_dragThresholdReached = false;
static std::atomic<LONG> g_resolvedSeq = -1;
static std::atomic<HWND> g_resolvedHwnd = nullptr;
static std::atomic<LONG> g_previewSentSeq = -1;
static bool g_dragging = false;         // Mouse thread only
static bool g_previewActive = false;    // Mouse thread only
static HMONITOR g_startMonitor = nullptr;
static HMONITOR g_lastMonitor = nullptr;
static POINT g_startPt = {};
static DWORD g_startTick = 0;
static std::atomic<HWND> g_activeTaskViewHwnd = nullptr;

// Undocumented user32 window-band APIs (available inside explorer.exe)
using GetWindowBand_t = BOOL(WINAPI*)(HWND hWnd, PDWORD pdwBand);
using CreateWindowInBand_t = HWND(WINAPI*)(DWORD dwExStyle,
                                           LPCWSTR lpClassName,
                                           LPCWSTR lpWindowName,
                                           DWORD dwStyle,
                                           int X,
                                           int Y,
                                           int nWidth,
                                           int nHeight,
                                           HWND hWndParent,
                                           HMENU hMenu,
                                           HINSTANCE hInstance,
                                           LPVOID lpParam,
                                           DWORD dwBand);
using SetWindowBand_t = BOOL(WINAPI*)(HWND hWnd, HWND hwndInsertAfter, DWORD dwBand);

static GetWindowBand_t g_pGetWindowBand = nullptr;
static CreateWindowInBand_t g_pCreateWindowInBand = nullptr;
static SetWindowBand_t g_pSetWindowBand = nullptr;

// Tracked TaskViewFrame -> ISwitchItemDataView mapping inside twinui.pcshell.dll
struct TrackedFrame {
    void* frame;
    IUnknown* dataView;  // AddRef'd raw ISwitchItemDataView* ABI pointer
};

static SRWLOCK g_framesLock = SRWLOCK_INIT;
static std::vector<TrackedFrame> g_trackedFrames;
static HWND g_refreshHwnd = nullptr;
static std::atomic<bool> g_twinuiHooked = false;

static thread_local bool t_inCreateFiltered = false;
static thread_local IUnknown* t_lastCreatedView = nullptr;

struct Probe {
    POINT point;
    HMONITOR monitor;
    LONG sequence;
};

struct MoveRequest {
    HWND hwnd;
    HMONITOR source;
    HMONITOR destination;
    LONG sequence;
    DWORD releaseTick;
};

struct OverlayStartData {
    HWND targetHwnd;
    HWND taskViewHwnd;
    LONG sequence;
    POINT cursorPt;
};

// Cached Task View hosts (mouse thread only)
struct TaskViewHostEntry {
    HWND hwnd;
};
static TaskViewHostEntry g_hosts[32] = {};
static HWINEVENTHOOK g_hostEvents = nullptr;

static DWORD ShellProcessId() {
    HWND shell = GetShellWindow();
    if (!shell) return GetCurrentProcessId();
    DWORD pid = 0;
    GetWindowThreadProcessId(shell, &pid);
    return pid ? pid : GetCurrentProcessId();
}

static bool IsShellXamlHost(HWND window) {
    if (!window || !IsWindowVisible(window)) return false;
    WCHAR cls[80] = {};
    if (!GetClassNameW(window, cls, ARRAYSIZE(cls)) ||
        lstrcmpW(cls, L"XamlExplorerHostIslandWindow") != 0)
        return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    return pid != 0 && pid == ShellProcessId();
}

static bool IsTaskViewHost(HWND window, RECT* bounds = nullptr) {
    if (!IsShellXamlHost(window)) return false;
    RECT rect = {};
    MONITORINFO monitor = {};
    monitor.cbSize = sizeof(monitor);
    if (!GetWindowRect(window, &rect) ||
        !GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONULL), &monitor))
        return false;
    const LONG w = rect.right - rect.left;
    const LONG h = rect.bottom - rect.top;
    const LONG mw = monitor.rcWork.right - monitor.rcWork.left;
    const LONG mh = monitor.rcWork.bottom - monitor.rcWork.top;
    if (mw <= 0 || mh <= 0 || w < (mw * 8) / 10 || h < (mh * 8) / 10)
        return false;
    if (bounds) *bounds = rect;
    return true;
}

static void UpdateTaskViewHost(HWND hwnd) {
    const bool host = IsShellXamlHost(hwnd);
    int freeSlot = -1;
    for (size_t i = 0; i < ARRAYSIZE(g_hosts); ++i) {
        if (g_hosts[i].hwnd == hwnd) {
            g_hosts[i] = host ? TaskViewHostEntry{hwnd} : TaskViewHostEntry{};
            return;
        }
        if (!g_hosts[i].hwnd && freeSlot == -1) freeSlot = i;
    }
    if (host && freeSlot != -1) g_hosts[freeSlot] = {hwnd};
}

static BOOL CALLBACK CacheTaskViewHost(HWND hwnd, LPARAM) {
    UpdateTaskViewHost(hwnd);
    return TRUE;
}

static void CALLBACK HostEvent(HWINEVENTHOOK, DWORD event, HWND hwnd,
                               LONG object, LONG child, DWORD, DWORD) {
    if (!hwnd || object != OBJID_WINDOW || child != CHILDID_SELF) return;
    if (event == EVENT_OBJECT_HIDE || event == EVENT_OBJECT_DESTROY) {
        for (auto& host : g_hosts) {
            if (host.hwnd == hwnd) host = {};
        }
    } else if (event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_UNCLOAKED) {
        UpdateTaskViewHost(hwnd);
    }
}

static HWND TaskViewAt(POINT pt) {
    for (const auto& host : g_hosts) {
        RECT bounds = {};
        if (host.hwnd && IsTaskViewHost(host.hwnd, &bounds) && PtInRect(&bounds, pt))
            return host.hwnd;
    }
    // Fallback if WinEvent was missed or arrived before bounds settled.
    HWND underPt = WindowFromPoint(pt);
    if (underPt) {
        HWND root = GetAncestor(underPt, GA_ROOT);
        RECT bounds = {};
        if (root && IsTaskViewHost(root, &bounds) && PtInRect(&bounds, pt)) {
            UpdateTaskViewHost(root);
            return root;
        }
    }
    return nullptr;
}

static BOOL CALLBACK CountTaskViewHost(HWND host, LPARAM context) {
    if (IsTaskViewHost(host)) ++(*reinterpret_cast<int*>(context));
    return TRUE;
}

static int TaskViewHostCount() {
    int count = 0;
    EnumWindows(CountTaskViewHost, reinterpret_cast<LPARAM>(&count));
    return count;
}

// twinui.pcshell.dll live refresh (Task View UI thread)

static void ReevaluateAllTrackedFrames() {
    std::vector<IUnknown*> views;
    AcquireSRWLockShared(&g_framesLock);
    views.reserve(g_trackedFrames.size());
    for (const auto& entry : g_trackedFrames) {
        if (entry.dataView) {
            entry.dataView->AddRef();
            views.push_back(entry.dataView);
        }
    }
    ReleaseSRWLockShared(&g_framesLock);

    for (IUnknown* view : views) {
        // ISwitchItemDataView::ReevaluateAll() is vtable slot 9 (offset +72 bytes)
        void** vtbl = *reinterpret_cast<void***>(view);
        if (vtbl && vtbl[9]) {
            using ReevaluateAllRaw_t = HRESULT(STDMETHODCALLTYPE*)(void* pThis);
            auto fn = reinterpret_cast<ReevaluateAllRaw_t>(vtbl[9]);
            HRESULT hr = fn(view);
            Wh_Log(L"ReevaluateAll view=%p hr=0x%08lX", view, static_cast<unsigned long>(hr));
        }
        view->Release();
    }
}

static int g_reevaluatePass = 0;

static const WCHAR kRefreshClassName[] = L"WhTaskViewLiveRefreshMsgWnd";
static const WCHAR kOverlayClassName[] = L"WhTaskViewLiveDragOverlay";

static LRESULT CALLBACK RefreshWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == kCancelDrag) {
        // Cancel WinUI/OLE drag capture cleanly on the Task View UI thread without closing Task View.
        HWND cap = GetCapture();
        Wh_Log(L"CancelDrag on UI thread cap=%p", cap);
        if (cap) {
            ReleaseCapture();
            SendMessageW(cap, WM_CANCELMODE, 0, 0);
        }
        return 0;
    }
    if (msg == kReevaluateFrames) {
        g_reevaluatePass = 0;
        if (TaskViewHostCount() == 0) {
            KillTimer(hwnd, kReevaluateTimerId);
            return 0;
        }
        ReevaluateAllTrackedFrames();
        SetTimer(hwnd, kReevaluateTimerId, 60, nullptr);
        return 0;
    }
    if (msg == WM_TIMER && wParam == kReevaluateTimerId) {
        KillTimer(hwnd, kReevaluateTimerId);
        if (TaskViewHostCount() == 0) return 0;
        if (g_reevaluatePass == 0) {
            ++g_reevaluatePass;
            ReevaluateAllTrackedFrames();
        }
        return 0;
    }
    if (msg == WM_DESTROY) {
        KillTimer(hwnd, kReevaluateTimerId);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void EnsureRefreshWindowOnCurrentThread() {
    if (g_refreshHwnd && IsWindow(g_refreshHwnd)) return;
    HINSTANCE hInst = GetModuleHandleW(nullptr);
    UnregisterClassW(kRefreshClassName, hInst);
    WNDCLASSW wc = {};
    wc.lpfnWndProc = RefreshWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kRefreshClassName;
    RegisterClassW(&wc);
    g_refreshHwnd = CreateWindowExW(0, kRefreshClassName, L"", 0, 0, 0, 0, 0,
                                    HWND_MESSAGE, nullptr, hInst, nullptr);
    Wh_Log(L"Created Task View refresh message window %p on thread %lu",
           g_refreshHwnd, GetCurrentThreadId());
}

static void TriggerLiveTaskViewRefresh() {
    HWND hwnd = g_refreshHwnd;
    if (hwnd && IsWindow(hwnd)) {
        PostMessageW(hwnd, kReevaluateFrames, 0, 0);
    } else {
        Wh_Log(L"TriggerLiveTaskViewRefresh skipped: no refresh window");
    }
}

using CreateView_t = void**(__fastcall*)(void* pThis, void** outView);
static CreateView_t g_createViewOrig = nullptr;

static void** __fastcall CreateView_Hook(void* pThis, void** outView) {
    void** res = g_createViewOrig(pThis, outView);
    if (t_inCreateFiltered && outView && *outView) {
        t_lastCreatedView = reinterpret_cast<IUnknown*>(*outView);
    }
    return res;
}

using CreateFilteredItemCollection_t = void(__fastcall*)(void* pThis, void* pDataSource);
static CreateFilteredItemCollection_t g_createFilteredOrig = nullptr;

static void __fastcall CreateFilteredItemCollection_Hook(void* pThis, void* pDataSource) {
    EnsureRefreshWindowOnCurrentThread();
    t_inCreateFiltered = true;
    t_lastCreatedView = nullptr;
    g_createFilteredOrig(pThis, pDataSource);
    t_inCreateFiltered = false;

    IUnknown* view = t_lastCreatedView;
    t_lastCreatedView = nullptr;

    if (view) {
        view->AddRef();
        AcquireSRWLockExclusive(&g_framesLock);
        bool updated = false;
        for (auto& entry : g_trackedFrames) {
            if (entry.frame == pThis) {
                if (entry.dataView) entry.dataView->Release();
                entry.dataView = view;
                updated = true;
                break;
            }
        }
        if (!updated) {
            g_trackedFrames.push_back({pThis, view});
        }
        size_t count = g_trackedFrames.size();
        ReleaseSRWLockExclusive(&g_framesLock);
        Wh_Log(L"Tracked TaskViewFrame=%p dataView=%p (total=%zu)", pThis, view, count);
    }
}

using TaskViewFrameDtor_t = void(__fastcall*)(void* pThis);
static TaskViewFrameDtor_t g_taskViewFrameDtorOrig = nullptr;

static void __fastcall TaskViewFrameDtor_Hook(void* pThis) {
    if (g_refreshHwnd && IsWindow(g_refreshHwnd)) {
        KillTimer(g_refreshHwnd, kReevaluateTimerId);
    }
    IUnknown* toRelease = nullptr;
    AcquireSRWLockExclusive(&g_framesLock);
    for (size_t i = 0; i < g_trackedFrames.size(); ++i) {
        if (g_trackedFrames[i].frame == pThis) {
            toRelease = g_trackedFrames[i].dataView;
            g_trackedFrames.erase(g_trackedFrames.begin() + i);
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_framesLock);
    if (toRelease) toRelease->Release();
    g_taskViewFrameDtorOrig(pThis);
}

static void* g_reevaluateAllSymbol = nullptr;

static bool HookTwinuiModule(HMODULE twinuiMod) {
    if (!twinuiMod || g_twinuiHooked.exchange(true)) return g_twinuiHooked.load();

    static const WCHAR kSymCreateFiltered[] =
        L"?CreateFilteredItemCollection@TaskViewFrame@@AEAAXAEBUSwitchItemDataView@Multitasking@ComposableShell@Internal@Windows@winrt@@@Z";
    static const WCHAR kSymCreateView[] =
        L"?CreateView@?$consume_Windows_Internal_ComposableShell_Multitasking_ISwitchItemDataSource@USwitchItemDataView@Multitasking@ComposableShell@Internal@Windows@winrt@@@impl@winrt@@QEBA@XZ";
    static const WCHAR kSymFrameDtor[] =
        L"??1TaskViewFrame@@UEAA@XZ";
    static const WCHAR kSymReevaluateAll[] =
        L"?ReevaluateAll@?$consume_Windows_Internal_ComposableShell_Multitasking_ISwitchItemDataView@UISwitchItemDataView@Multitasking@ComposableShell@Internal@Windows@winrt@@@impl@winrt@@QEBA@XZ";

    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK twinuiPcshellDllHooks[] = {
        {{kSymCreateFiltered}, &g_createFilteredOrig, CreateFilteredItemCollection_Hook, false},
        {{kSymCreateView}, &g_createViewOrig, CreateView_Hook, false},
        {{kSymFrameDtor}, &g_taskViewFrameDtorOrig, TaskViewFrameDtor_Hook, false},
        {{kSymReevaluateAll}, &g_reevaluateAllSymbol, nullptr, true},
    };

    WH_HOOK_SYMBOLS_OPTIONS symOpts = {};
    symOpts.optionsSize = sizeof(symOpts);
    symOpts.noUndecoratedSymbols = TRUE;

    if (WindhawkUtils::HookSymbols(twinuiMod, twinuiPcshellDllHooks, ARRAYSIZE(twinuiPcshellDllHooks), &symOpts)) {
        Wh_Log(L"twinui.pcshell.dll hooked via HookSymbols (reevaluateSym=%p)", g_reevaluateAllSymbol);
        return true;
    }

    Wh_Log(L"HookSymbols failed; scanning twinui.pcshell.dll symbols via Wh_FindFirstSymbol");
    void* addrCreateFiltered = nullptr;
    void* addrCreateView = nullptr;
    void* addrFrameDtor = nullptr;
    void* addrReevaluateAll = nullptr;

    WH_FIND_SYMBOL_OPTIONS findOpts = {};
    findOpts.optionsSize = sizeof(findOpts);
    findOpts.noUndecoratedSymbols = TRUE;

    WH_FIND_SYMBOL findData = {};
    HANDLE hFind = Wh_FindFirstSymbol(twinuiMod, &findOpts, &findData);
    if (hFind) {
        do {
            const WCHAR* dec = findData.symbolDecorated ? findData.symbolDecorated : findData.symbol;
            if (!dec) continue;
            if (!addrCreateFiltered && wcscmp(dec, kSymCreateFiltered) == 0) {
                addrCreateFiltered = findData.address;
            } else if (!addrCreateView && wcscmp(dec, kSymCreateView) == 0) {
                addrCreateView = findData.address;
            } else if (!addrFrameDtor && wcscmp(dec, kSymFrameDtor) == 0) {
                addrFrameDtor = findData.address;
            } else if (!addrReevaluateAll && wcscmp(dec, kSymReevaluateAll) == 0) {
                addrReevaluateAll = findData.address;
            }
            if (addrCreateFiltered && addrCreateView && addrFrameDtor && addrReevaluateAll) break;
        } while (Wh_FindNextSymbol(hFind, &findData));
        Wh_FindCloseSymbol(hFind);
    }

    Wh_Log(L"FindFirstSymbol result: CreateFiltered=%p CreateView=%p Dtor=%p Reeval=%p",
           addrCreateFiltered, addrCreateView, addrFrameDtor, addrReevaluateAll);

    if (!addrCreateFiltered || !addrCreateView || !addrFrameDtor) {
        Wh_Log(L"Failed to resolve required twinui.pcshell.dll symbols; live refresh disabled");
        g_twinuiHooked = false;
        return false;
    }

    Wh_SetFunctionHook(addrCreateFiltered, reinterpret_cast<void*>(CreateFilteredItemCollection_Hook),
                       reinterpret_cast<void**>(&g_createFilteredOrig));
    Wh_SetFunctionHook(addrCreateView, reinterpret_cast<void*>(CreateView_Hook),
                       reinterpret_cast<void**>(&g_createViewOrig));
    Wh_SetFunctionHook(addrFrameDtor, reinterpret_cast<void*>(TaskViewFrameDtor_Hook),
                       reinterpret_cast<void**>(&g_taskViewFrameDtorOrig));

    g_reevaluateAllSymbol = addrReevaluateAll;
    Wh_Log(L"twinui.pcshell.dll hooked via Wh_FindFirstSymbol");
    return true;
}

using LoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);
static LoadLibraryExW_t g_loadLibraryExWOrig = nullptr;

static void EnsureTwinuiHookedLate() {
    if (g_twinuiHooked.load()) return;
    HMODULE mod = GetModuleHandleW(L"twinui.pcshell.dll");
    if (mod && HookTwinuiModule(mod)) {
        Wh_ApplyHookOperations();
    }
}

static HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE mod = g_loadLibraryExWOrig(lpLibFileName, hFile, dwFlags);
    if (mod && !g_twinuiHooked.load() && lpLibFileName) {
        const WCHAR* slash = wcsrchr(lpLibFileName, L'\\');
        const WCHAR* name = slash ? slash + 1 : lpLibFileName;
        if (lstrcmpiW(name, L"twinui.pcshell.dll") == 0 &&
            !(dwFlags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE))) {
            if (HookTwinuiModule(mod)) {
                Wh_ApplyHookOperations();
            }
        }
    }
    return mod;
}

// Floating DWM thumbnail drag preview (OverlayThread)

struct OverlayState {
    HWND overlayHwnd = nullptr;
    HTHUMBNAIL thumb = nullptr;
    HWND targetHwnd = nullptr;
    LONG activeSeq = -1;
    int width = 260;
    int height = 160;
    DWORD band = 0;
    bool visible = false;
};

static OverlayState g_overlay;

static void HideAndResetOverlay() {
    if (g_overlay.thumb) {
        DwmUnregisterThumbnail(g_overlay.thumb);
        g_overlay.thumb = nullptr;
    }
    if (g_overlay.overlayHwnd && g_overlay.visible) {
        ShowWindow(g_overlay.overlayHwnd, SW_HIDE);
        g_overlay.visible = false;
    }
    g_overlay.targetHwnd = nullptr;
}

static LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCHITTEST) return HTTRANSPARENT;
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void EnsureOverlayWindow(DWORD desiredBand) {
    if (g_overlay.overlayHwnd && IsWindow(g_overlay.overlayHwnd)) {
        if (desiredBand && g_overlay.band != desiredBand && g_pSetWindowBand) {
            if (g_pSetWindowBand(g_overlay.overlayHwnd, HWND_TOPMOST, desiredBand)) {
                g_overlay.band = desiredBand;
            }
        }
        return;
    }

    HINSTANCE hInst = GetModuleHandleW(nullptr);
    UnregisterClassW(kOverlayClassName, hInst);
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = hInst;
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.lpszClassName = kOverlayClassName;
    RegisterClassExW(&wc);

    const DWORD exStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT |
                          WS_EX_NOACTIVATE;
    const DWORD style = WS_POPUP | WS_DISABLED;

    HWND hwnd = nullptr;
    if (desiredBand && g_pCreateWindowInBand) {
        hwnd = g_pCreateWindowInBand(exStyle, kOverlayClassName, L"", style,
                                     0, 0, 260, 160, nullptr, nullptr, hInst, nullptr, desiredBand);
        if (hwnd) {
            g_overlay.band = desiredBand;
            Wh_Log(L"CreateWindowInBand ok hwnd=%p band=%lu", hwnd, desiredBand);
        } else {
            Wh_Log(L"CreateWindowInBand(band=%lu) failed err=%lu", desiredBand, GetLastError());
        }
    }
    if (!hwnd) {
        hwnd = CreateWindowExW(exStyle, kOverlayClassName, L"", style,
                               0, 0, 260, 160, nullptr, nullptr, hInst, nullptr);
        if (hwnd && desiredBand && g_pSetWindowBand) {
            if (g_pSetWindowBand(hwnd, HWND_TOPMOST, desiredBand)) {
                g_overlay.band = desiredBand;
                Wh_Log(L"SetWindowBand ok hwnd=%p band=%lu", hwnd, desiredBand);
            } else {
                Wh_Log(L"SetWindowBand(band=%lu) failed err=%lu", desiredBand, GetLastError());
            }
        }
    }
    if (hwnd) {
        DWORD cornerPref = DWMWCP_ROUND;
        DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));
        COLORREF borderColor = RGB(120, 175, 255);
        DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &borderColor, sizeof(borderColor));
    }
    g_overlay.overlayHwnd = hwnd;
}

static void PositionOverlay(POINT pt) {
    if (!g_overlay.overlayHwnd || !g_overlay.visible) return;
    const int x = pt.x - g_overlay.width / 2;
    const int y = pt.y - g_overlay.height / 2;
    SetWindowPos(g_overlay.overlayHwnd, HWND_TOPMOST, x, y,
                 g_overlay.width, g_overlay.height,
                 SWP_NOACTIVATE | SWP_NOSIZE | SWP_SHOWWINDOW);
}

static void HandleOverlayStart(OverlayStartData* data) {
    if (!data) return;
    const LONG latestSeq = InterlockedCompareExchange(&g_dragSequence, 0, 0);
    if (!g_showDragPreview || !InterlockedCompareExchange(&g_mousePressed, 0, 0) ||
        data->sequence != latestSeq || !IsWindow(data->targetHwnd)) {
        delete data;
        return;
    }

    DWORD band = 0;
    if (data->taskViewHwnd && g_pGetWindowBand) {
        BOOL gwbOk = g_pGetWindowBand(data->taskViewHwnd, &band);
        Wh_Log(L"OverlayStart seq=%ld target=%p tv=%p getBand=%d band=%lu",
                data->sequence, data->targetHwnd, data->taskViewHwnd, gwbOk ? 1 : 0, band);
    }
    EnsureOverlayWindow(band);
    if (!g_overlay.overlayHwnd) {
        delete data;
        return;
    }

    if (g_overlay.thumb) {
        DwmUnregisterThumbnail(g_overlay.thumb);
        g_overlay.thumb = nullptr;
    }

    int cardW = 260;
    int cardH = 160;
    RECT winRect = {};
    if (GetWindowRect(data->targetHwnd, &winRect)) {
        const int rw = winRect.right - winRect.left;
        const int rh = winRect.bottom - winRect.top;
        if (rw > 40 && rh > 40) {
            UINT dpi = GetDpiForWindow(data->taskViewHwnd ? data->taskViewHwnd : data->targetHwnd);
            const double dpiScale = dpi ? (double(dpi) / 96.0) : 1.0;
            const double maxW = 280.0 * dpiScale;
            const double maxH = 175.0 * dpiScale;
            const double aspect = double(rw) / double(rh);
            if (maxW / aspect <= maxH) {
                cardW = static_cast<int>(maxW);
                cardH = static_cast<int>(maxW / aspect);
            } else {
                cardH = static_cast<int>(maxH);
                cardW = static_cast<int>(maxH * aspect);
            }
            if (cardW < 100) cardW = 100;
            if (cardH < 70) cardH = 70;
        }
    }

    g_overlay.targetHwnd = data->targetHwnd;
    g_overlay.activeSeq = data->sequence;
    g_overlay.width = cardW;
    g_overlay.height = cardH;

    const int pad = 4;
    const int x = data->cursorPt.x - cardW / 2;
    const int y = data->cursorPt.y - cardH / 2;
    SetWindowPos(g_overlay.overlayHwnd, HWND_TOPMOST, x, y, cardW, cardH,
                 SWP_NOACTIVATE);

    HTHUMBNAIL thumb = nullptr;
    HRESULT thumbHr = DwmRegisterThumbnail(g_overlay.overlayHwnd, data->targetHwnd, &thumb);
    if (SUCCEEDED(thumbHr) && thumb) {
        DWM_THUMBNAIL_PROPERTIES props = {};
        props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE |
                        DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
        props.rcDestination = {pad, pad, cardW - pad, cardH - pad};
        props.opacity = 245;
        props.fVisible = TRUE;
        props.fSourceClientAreaOnly = FALSE;
        HRESULT upHr = DwmUpdateThumbnailProperties(thumb, &props);
        g_overlay.thumb = thumb;
        Wh_Log(L"DwmRegisterThumbnail ok target=%p upHr=0x%08lX rect=(%d,%d %dx%d)",
                data->targetHwnd, static_cast<unsigned long>(upHr), x, y, cardW, cardH);
    } else {
        Wh_Log(L"DwmRegisterThumbnail failed target=%p hr=0x%08lX",
                data->targetHwnd, static_cast<unsigned long>(thumbHr));
    }

    ShowWindow(g_overlay.overlayHwnd, SW_SHOWNA);
    g_overlay.visible = true;
    delete data;
}

static DWORD WINAPI OverlayThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG msg = {};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_overlayReady);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kOverlayStart) {
            HandleOverlayStart(reinterpret_cast<OverlayStartData*>(msg.wParam));
        } else if (msg.message == kOverlayMove) {
            LPARAM latest = msg.lParam;
            MSG next = {};
            while (PeekMessageW(&next, nullptr, kOverlayMove, kOverlayMove, PM_REMOVE)) {
                latest = next.lParam;
            }
            POINT pt = {static_cast<LONG>(static_cast<SHORT>(LOWORD(latest))),
                        static_cast<LONG>(static_cast<SHORT>(HIWORD(latest)))};
            PositionOverlay(pt);
        } else if (msg.message == kOverlayHide) {
            HideAndResetOverlay();
        } else {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    HideAndResetOverlay();
    if (g_overlay.overlayHwnd) {
        DestroyWindow(g_overlay.overlayHwnd);
        g_overlay.overlayHwnd = nullptr;
    }
    UnregisterClassW(kOverlayClassName, GetModuleHandleW(nullptr));
    return 0;
}

// UI Automation resolution & window movement

struct WindowMatch {
    const WCHAR* title;
    HMONITOR requiredMonitor;
    HWND firstMatch;
    int matches;
};

static BOOL CALLBACK FindTitleMatch(HWND hwnd, LPARAM context) {
    auto* match = reinterpret_cast<WindowMatch*>(context);
    if (!IsWindowVisible(hwnd) || GetWindow(hwnd, GW_OWNER)) return TRUE;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0)
        return TRUE;
    WCHAR cls[80] = {};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    if (lstrcmpW(cls, L"XamlExplorerHostIslandWindow") == 0) return TRUE;
    if (MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL) != match->requiredMonitor)
        return TRUE;
    WCHAR title[1024] = {};
    int n = InternalGetWindowText(hwnd, title, ARRAYSIZE(title));
    if (!n || lstrcmpiW(title, match->title) != 0) return TRUE;
    if (!match->firstMatch) match->firstMatch = hwnd;
    ++match->matches;
    return TRUE;
}

static HWND ResolveAtPoint(IUIAutomation* automation, IUIAutomationTreeWalker* walker,
                           const Probe& probe) {
    IUIAutomationElement* current = nullptr;
    HRESULT hr = automation->ElementFromPoint(probe.point, &current);
    if ((FAILED(hr) || !current) && InterlockedCompareExchange(&g_mousePressed, 0, 0)) {
        Sleep(8);
        hr = automation->ElementFromPoint(probe.point, &current);
    }
    if (FAILED(hr) || !current) return nullptr;

    HWND found = nullptr;
    for (int level = 0; level < 12 && current; ++level) {
        BSTR name = nullptr;
        CONTROLTYPEID type = 0;
        current->get_CurrentControlType(&type);
        HRESULT nameHr = current->get_CurrentName(&name);
        if (SUCCEEDED(nameHr) && name && name[0]) {
            if (type == UIA_ListItemControlTypeId) {
                WindowMatch match = {name, probe.monitor, nullptr, 0};
                EnumWindows(FindTitleMatch, reinterpret_cast<LPARAM>(&match));
                if (match.firstMatch) found = match.firstMatch;
            }
        }
        if (name) SysFreeString(name);
        if (found) {
            current->Release();
            current = nullptr;
            break;
        }
        IUIAutomationElement* parent = nullptr;
        HRESULT parentHr = walker->GetParentElement(current, &parent);
        current->Release();
        current = nullptr;
        if (FAILED(parentHr)) break;
        current = parent;
    }
    if (current) current->Release();
    return found;
}

static LONG ClampLong(LONG value, LONG lower, LONG upper) {
    if (value < lower) return lower;
    if (value > upper) return upper;
    return value;
}

static LONG RoundSigned(double value) {
    return static_cast<LONG>(value >= 0.0 ? value + 0.5 : value - 0.5);
}

static LONG RectWidth(const RECT& r) { return r.right - r.left; }
static LONG RectHeight(const RECT& r) { return r.bottom - r.top; }

struct SavedGeometry {
    HWND hwnd;
    DWORD pid;
    HMONITOR monitor;
    RECT rect;
    DWORD lastTick;
    bool used;
};
static SavedGeometry g_savedGeometry[128] = {};

static DWORD ProcessIdFor(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid;
}

static void SaveGeometry(HWND hwnd, HMONITOR monitor, const RECT& rect) {
    if (!g_rememberPerMonitorGeometry) return;
    const DWORD pid = ProcessIdFor(hwnd);
    if (!pid) return;
    int slot = -1, oldestSlot = 0;
    DWORD oldestAge = 0;
    const DWORD now = GetTickCount();
    for (int i = 0; i < 128; ++i) {
        auto& rec = g_savedGeometry[i];
        if (rec.used && rec.hwnd == hwnd && rec.pid == pid && rec.monitor == monitor) {
            slot = i;
            break;
        }
        if (!rec.used && slot == -1) slot = i;
        DWORD age = now - rec.lastTick;
        if (age > oldestAge) { oldestAge = age; oldestSlot = i; }
    }
    if (slot == -1) slot = oldestSlot;
    g_savedGeometry[slot] = {hwnd, pid, monitor, rect, now, true};
}

static bool LoadGeometry(HWND hwnd, HMONITOR monitor, RECT* output) {
    if (!g_rememberPerMonitorGeometry) return false;
    const DWORD pid = ProcessIdFor(hwnd);
    for (auto& rec : g_savedGeometry) {
        if (rec.used && rec.hwnd == hwnd && rec.pid == pid && rec.monitor == monitor) {
            *output = rec.rect;
            return true;
        }
    }
    return false;
}

static bool KeyStroke(WORD key) {
    INPUT inputs[2] = {};
    inputs[0].type = inputs[1].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = inputs[1].ki.wVk = key;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    return SendInput(2, inputs, sizeof(INPUT)) == 2;
}

static bool OpenTaskViewShortcut() {
    INPUT inputs[4] = {};
    for (auto& input : inputs) input.type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_LWIN;
    inputs[1].ki.wVk = VK_TAB;
    inputs[2].ki.wVk = VK_TAB;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[3].ki.wVk = VK_LWIN;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
    return SendInput(4, inputs, sizeof(INPUT)) == 4;
}

static void ApplyAfterMove(LONG sequence) {
    const int mode = g_refreshMode;
    if (mode == 3) return;  // stay

    if (mode == 0) {
        // Live in-place refresh via twinui.pcshell.dll hooks
        if (g_twinuiHooked.load() && g_refreshHwnd && IsWindow(g_refreshHwnd)) {
            TriggerLiveTaskViewRefresh();
            return;
        }
        Wh_Log(L"Live refresh unavailable; falling back to reopen");
    }

    if (InterlockedCompareExchange(&g_mousePressed, 0, 0) ||
        sequence != InterlockedCompareExchange(&g_dragSequence, 0, 0)) {
        return;
    }
    if (TaskViewHostCount() == 0) return;

    DWORD foregroundPid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &foregroundPid);
    if (!foregroundPid || foregroundPid != ShellProcessId()) return;

    const int heldKeys[] = {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_SHIFT,
                            VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN};
    for (int key : heldKeys) {
        if (GetAsyncKeyState(key) & 0x8000) return;
    }

    if (!KeyStroke(VK_ESCAPE)) return;
    int gone = 0;
    for (int i = 0; i < 18; ++i) {
        Sleep(20);
        if (TaskViewHostCount() == 0) { gone = 1; break; }
    }
    if (!gone || mode == 2) return;  // close

    Sleep(65);
    if (InterlockedCompareExchange(&g_mousePressed, 0, 0) ||
        sequence != InterlockedCompareExchange(&g_dragSequence, 0, 0)) {
        return;
    }
    OpenTaskViewShortcut();
}

static bool IsWindowResponsive(HWND hwnd) {
    DWORD_PTR res = 0;
    return SendMessageTimeoutW(hwnd, WM_NULL, 0, 0,
                               SMTO_ABORTIFHUNG | SMTO_BLOCK, 45, &res) != 0;
}

static constexpr unsigned int kHelperMagic = 0x54564D48u;  // "TVMH"
static constexpr unsigned int kHelperVersion = 1u;
static constexpr unsigned int kHelperFlagMaximized = 1u << 0;
static constexpr unsigned int kHelperFlagMinimized = 1u << 1;

struct MoveElevatedRequest {
    unsigned int magic;
    unsigned int version;
    unsigned long long hwnd;
    unsigned long long srcMonitor;
    unsigned long long dstMonitor;
    int tx;
    int ty;
    int tw;
    int th;
    unsigned int flags;
    unsigned int reserved;
};

struct MoveElevatedResponse {
    unsigned int magic;
    unsigned int version;
    int ok;
    unsigned int win32Error;
    int dstMatch;
};

static bool TryMoveViaElevatedHelper(const MoveRequest& req, LONG tx, LONG ty, LONG tw, LONG th,
                                     unsigned int helperFlags) {
    if (!g_useElevatedHelper) return false;

    DWORD sessionId = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &sessionId);
    WCHAR pipeName[128] = {};
    StringCchPrintfW(pipeName, ARRAYSIZE(pipeName),
                     L"\\\\.\\pipe\\TaskViewLiveMoveHelper_%lu", sessionId);

    HANDLE pipe = CreateFileW(pipeName, GENERIC_READ | GENERIC_WRITE, 0,
                              nullptr, OPEN_EXISTING, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE && GetLastError() == ERROR_PIPE_BUSY) {
        if (WaitNamedPipeW(pipeName, 120)) {
            pipe = CreateFileW(pipeName, GENERIC_READ | GENERIC_WRITE, 0,
                               nullptr, OPEN_EXISTING, 0, nullptr);
        }
    }
    if (pipe == INVALID_HANDLE_VALUE) {
        Wh_Log(L"HELPER #%ld unavailable err=%lu", req.sequence, GetLastError());
        return false;
    }

    DWORD mode = PIPE_READMODE_MESSAGE;
    SetNamedPipeHandleState(pipe, &mode, nullptr, nullptr);

    MoveElevatedRequest msg = {};
    msg.magic = kHelperMagic;
    msg.version = kHelperVersion;
    msg.hwnd = static_cast<unsigned long long>(reinterpret_cast<ULONG_PTR>(req.hwnd));
    msg.srcMonitor = static_cast<unsigned long long>(reinterpret_cast<ULONG_PTR>(req.source));
    msg.dstMonitor = static_cast<unsigned long long>(reinterpret_cast<ULONG_PTR>(req.destination));
    msg.tx = static_cast<int>(tx);
    msg.ty = static_cast<int>(ty);
    msg.tw = static_cast<int>(tw);
    msg.th = static_cast<int>(th);
    msg.flags = helperFlags;

    MoveElevatedResponse resp = {};
    DWORD bytesRead = 0;
    BOOL ok = TransactNamedPipe(pipe, &msg, sizeof(msg), &resp, sizeof(resp), &bytesRead, nullptr);
    CloseHandle(pipe);

    if (!ok || bytesRead != sizeof(resp) ||
        resp.magic != kHelperMagic || resp.version != kHelperVersion) {
        Wh_Log(L"HELPER #%ld ipc failed ok=%d bytes=%lu", req.sequence, ok ? 1 : 0, bytesRead);
        return false;
    }
    Wh_Log(L"HELPER #%ld hwnd=%p ok=%d err=%u dstMatch=%d flags=%u",
           req.sequence, req.hwnd, resp.ok, resp.win32Error, resp.dstMatch, helperFlags);
    return resp.ok && resp.dstMatch;
}

static void MoveWindowToMonitor(const MoveRequest& req) {
    if (GetTickCount() - req.releaseTick > 4500) {
        Wh_Log(L"MOVE_SKIP #%ld stale", req.sequence);
        return;
    }
    if (InterlockedCompareExchange(&g_mousePressed, 0, 0)) {
        Wh_Log(L"MOVE_SKIP #%ld mousePressed", req.sequence);
        return;
    }

    if (!IsWindow(req.hwnd) || !IsWindowVisible(req.hwnd) ||
        GetWindow(req.hwnd, GW_OWNER) ||
        MonitorFromWindow(req.hwnd, MONITOR_DEFAULTTONULL) != req.source) {
        Wh_Log(L"MOVE_SKIP #%ld invalid/moved hwnd=%p", req.sequence, req.hwnd);
        return;
    }
    WCHAR cls[80] = {};
    GetClassNameW(req.hwnd, cls, ARRAYSIZE(cls));
    if (lstrcmpW(cls, L"XamlExplorerHostIslandWindow") == 0) return;

    WINDOWPLACEMENT placement = {};
    placement.length = sizeof(placement);
    if (!GetWindowPlacement(req.hwnd, &placement)) {
        Wh_Log(L"MOVE_SKIP #%ld placement failed hwnd=%p", req.sequence, req.hwnd);
        return;
    }

    const bool minimized = (placement.showCmd == SW_SHOWMINIMIZED) || (IsIconic(req.hwnd) != FALSE);
    const bool responsive = IsWindowResponsive(req.hwnd);
    const bool maximized = !minimized && (IsZoomed(req.hwnd) != FALSE);
    if (maximized && !g_allowMaximized) {
        Wh_Log(L"MOVE_SKIP #%ld maximized disabled hwnd=%p", req.sequence, req.hwnd);
        return;
    }

    MONITORINFO src = {}, dst = {};
    src.cbSize = sizeof(src);
    dst.cbSize = sizeof(dst);
    if (!GetMonitorInfoW(req.source, &src) || !GetMonitorInfoW(req.destination, &dst)) return;

    if (minimized) {
        // Move minimized windows without flashing/restoring by updating rcNormalPosition.
        const RECT& sw = src.rcWork;
        const RECT& dw = dst.rcWork;
        const LONG srcW = RectWidth(sw), srcH = RectHeight(sw);
        const LONG dstW = RectWidth(dw), dstH = RectHeight(dw);
        RECT oldNormal = placement.rcNormalPosition;
        LONG nw = RectWidth(oldNormal), nh = RectHeight(oldNormal);
        if (nw < 100 || nh < 50 || nw > 20000 || nh > 20000) {
            nw = ClampLong(dstW * 2 / 3, 200, dstW);
            nh = ClampLong(dstH * 2 / 3, 150, dstH);
        }
        double scale = 1.0;
        if (g_geometryMode == 0 && srcW > 0 && srcH > 0) {
            const double sx = double(dstW) / double(srcW);
            const double sy = double(dstH) / double(srcH);
            scale = sx < sy ? sx : sy;
        } else if (g_geometryMode == 2) {
            UINT srcDpi = 96, srcDpiY = 96, dstDpi = 96, dstDpiY = 96;
            if (SUCCEEDED(GetDpiForMonitor(req.source, MDT_EFFECTIVE_DPI, &srcDpi, &srcDpiY)) &&
                SUCCEEDED(GetDpiForMonitor(req.destination, MDT_EFFECTIVE_DPI, &dstDpi, &dstDpiY)) && srcDpi) {
                scale = double(dstDpi) / double(srcDpi);
            }
        }
        const double fitX = double(dstW) / double(nw);
        const double fitY = double(dstH) / double(nh);
        if (scale > fitX) scale = fitX;
        if (scale > fitY) scale = fitY;

        const LONG newW = ClampLong(RoundSigned(double(nw) * scale), 100, dstW);
        const LONG newH = ClampLong(RoundSigned(double(nh) * scale), 50, dstH);
        const LONG tx = dw.left + (dstW - newW) / 2;
        const LONG ty = dw.top + (dstH - newH) / 2;
        if (!g_enableMovement) return;
        placement.rcNormalPosition = {tx, ty, tx + newW, ty + newH};
        placement.showCmd = SW_SHOWMINIMIZED;
        SetLastError(0);
        BOOL ok = SetWindowPlacement(req.hwnd, &placement);
        DWORD err = ok ? 0 : GetLastError();
        if (!ok && err == ERROR_ACCESS_DENIED &&
            TryMoveViaElevatedHelper(req, tx, ty, newW, newH, kHelperFlagMinimized)) {
            SaveGeometry(req.hwnd, req.source, oldNormal);
            ApplyAfterMove(req.sequence);
            return;
        }
        HMONITOR now = MonitorFromWindow(req.hwnd, MONITOR_DEFAULTTONULL);
        Wh_Log(L"MOVE_MIN #%ld hwnd=%p ok=%d err=%lu dstMatch=%d rect=(%ld,%ld %ldx%ld)",
                req.sequence, req.hwnd, ok ? 1 : 0, err, now == req.destination ? 1 : 0,
                tx, ty, newW, newH);
        if (ok) {
            SaveGeometry(req.hwnd, req.source, oldNormal);
            ApplyAfterMove(req.sequence);
        }
        return;
    }

    bool restored = false;
    if (maximized && g_enableMovement) {
        SetLastError(0);
        if (responsive) {
            ShowWindow(req.hwnd, SW_RESTORE);
            restored = !IsZoomed(req.hwnd);
        }
        if (!restored) {
            DWORD err = GetLastError();
            if (err == ERROR_ACCESS_DENIED) {
                const RECT& dw = dst.rcWork;
                const LONG dstW = RectWidth(dw), dstH = RectHeight(dw);
                RECT n = placement.rcNormalPosition;
                LONG nw = ClampLong(RectWidth(n) >= 100 ? RectWidth(n) : dstW * 2 / 3, 100, dstW);
                LONG nh = ClampLong(RectHeight(n) >= 50 ? RectHeight(n) : dstH * 2 / 3, 50, dstH);
                LONG nx = dw.left + (dstW - nw) / 2;
                LONG ny = dw.top + (dstH - nh) / 2;
                if (TryMoveViaElevatedHelper(req, nx, ny, nw, nh, kHelperFlagMaximized)) {
                    SaveGeometry(req.hwnd, req.source, n);
                    ApplyAfterMove(req.sequence);
                    return;
                }
                Wh_Log(L"MOVE_SKIP #%ld access denied (elevated?) hwnd=%p", req.sequence, req.hwnd);
                return;
            }
            ShowWindowAsync(req.hwnd, SW_RESTORE);
            for (int i = 0; i < 6 && IsZoomed(req.hwnd); ++i) Sleep(15);
            restored = !IsZoomed(req.hwnd);
        }
        if (!restored) {
            const RECT& dw = dst.rcWork;
            const LONG dstW = RectWidth(dw), dstH = RectHeight(dw);
            RECT n = placement.rcNormalPosition;
            LONG nw = ClampLong(RectWidth(n) >= 100 ? RectWidth(n) : dstW * 2 / 3, 100, dstW);
            LONG nh = ClampLong(RectHeight(n) >= 50 ? RectHeight(n) : dstH * 2 / 3, 50, dstH);
            LONG nx = dw.left + (dstW - nw) / 2;
            LONG ny = dw.top + (dstH - nh) / 2;
            if (TryMoveViaElevatedHelper(req, nx, ny, nw, nh, kHelperFlagMaximized)) {
                SaveGeometry(req.hwnd, req.source, n);
                ApplyAfterMove(req.sequence);
                return;
            }
            Wh_Log(L"MOVE_SKIP #%ld restore failed (elevated?) hwnd=%p err=%lu",
                    req.sequence, req.hwnd, GetLastError());
            return;
        }
    }

    RECT oldRect = {};
    if (!GetWindowRect(req.hwnd, &oldRect)) {
        if (restored) ShowWindowAsync(req.hwnd, SW_MAXIMIZE);
        return;
    }

    const RECT& sw = src.rcWork;
    const RECT& dw = dst.rcWork;
    const LONG srcW = RectWidth(sw), srcH = RectHeight(sw);
    const LONG dstW = RectWidth(dw), dstH = RectHeight(dw);
    const LONG w = RectWidth(oldRect), h = RectHeight(oldRect);
    if (srcW < 100 || srcH < 100 || dstW < 100 || dstH < 100 ||
        w < 100 || h < 50 || w > 20000 || h > 20000) {
        if (restored) ShowWindowAsync(req.hwnd, SW_MAXIMIZE);
        return;
    }

    UINT srcDpi = 96, srcDpiY = 96;
    GetDpiForMonitor(req.source, MDT_EFFECTIVE_DPI, &srcDpi, &srcDpiY);
    RECT targetRect = {};
    const bool cached = LoadGeometry(req.hwnd, req.destination, &targetRect);
    double scale = 1.0;

    if (!cached) {
        if (g_geometryMode == 0) {
            const double sx = double(dstW) / double(srcW);
            const double sy = double(dstH) / double(srcH);
            scale = sx < sy ? sx : sy;
        } else if (g_geometryMode == 2) {
            UINT dx = 96, dy = 96;
            if (SUCCEEDED(GetDpiForMonitor(req.destination, MDT_EFFECTIVE_DPI, &dx, &dy)) && srcDpi)
                scale = double(dx) / double(srcDpi);
        }
        const double fitX = double(dstW) / double(w);
        const double fitY = double(dstH) / double(h);
        if (scale > fitX) scale = fitX;
        if (scale > fitY) scale = fitY;

        const LONG newW = ClampLong(RoundSigned(double(w) * scale), 1, dstW);
        const LONG newH = ClampLong(RoundSigned(double(h) * scale), 1, dstH);
        const LONG travelX = srcW - w, travelY = srcH - h;
        double fx = travelX > 0 ? double(oldRect.left - sw.left) / travelX : 0.5;
        double fy = travelY > 0 ? double(oldRect.top - sw.top) / travelY : 0.5;
        if (fx < 0.0) fx = 0.0; if (fx > 1.0) fx = 1.0;
        if (fy < 0.0) fy = 0.0; if (fy > 1.0) fy = 1.0;

        LONG x = dw.left + RoundSigned(fx * (dstW - newW));
        LONG y = dw.top + RoundSigned(fy * (dstH - newH));
        if (g_keepEdgeAlignment) {
            const LONG leftGap = oldRect.left - sw.left;
            const LONG rightGap = sw.right - oldRect.right;
            const LONG topGap = oldRect.top - sw.top;
            const LONG bottomGap = sw.bottom - oldRect.bottom;
            const LONG xDiff = leftGap > rightGap ? leftGap - rightGap : rightGap - leftGap;
            const LONG yDiff = topGap > bottomGap ? topGap - bottomGap : bottomGap - topGap;
            if (xDiff <= srcW / 12) x = dw.left + (dstW - newW) / 2;
            else if (leftGap <= rightGap) x = dw.left + leftGap;
            else x = dw.right - newW - rightGap;
            if (yDiff <= srcH / 12) y = dw.top + (dstH - newH) / 2;
            else if (topGap <= bottomGap) y = dw.top + topGap;
            else y = dw.bottom - newH - bottomGap;
        }
        targetRect = {x, y, x + newW, y + newH};
    }

    LONG tw = RectWidth(targetRect), th = RectHeight(targetRect);
    if (tw > dstW || th > dstH) {
        const double fitX = double(dstW) / double(tw);
        const double fitY = double(dstH) / double(th);
        const double fit = fitX < fitY ? fitX : fitY;
        tw = ClampLong(RoundSigned(tw * fit), 1, dstW);
        th = ClampLong(RoundSigned(th * fit), 1, dstH);
    }
    const LONG tx = ClampLong(targetRect.left, dw.left, dw.right - tw);
    const LONG ty = ClampLong(targetRect.top, dw.top, dw.bottom - th);

    if (!g_enableMovement) {
        if (restored) ShowWindowAsync(req.hwnd, SW_MAXIMIZE);
        return;
    }

    const UINT syncFlags = SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER;
    const UINT flags = responsive ? syncFlags : (syncFlags | SWP_ASYNCWINDOWPOS);
    SetLastError(0);
    BOOL ok = SetWindowPos(req.hwnd, nullptr, tx, ty, tw, th, flags);
    if (!ok && GetLastError() == ERROR_ACCESS_DENIED) {
        const unsigned int hf = maximized ? kHelperFlagMaximized : 0u;
        if (TryMoveViaElevatedHelper(req, tx, ty, tw, th, hf)) {
            SaveGeometry(req.hwnd, req.source, oldRect);
            ApplyAfterMove(req.sequence);
        }
        return;
    }
    if (!responsive) Sleep(60);

    RECT after = {};
    if (ok && GetWindowRect(req.hwnd, &after)) {
        const LONG deltaW = RectWidth(after) - tw;
        const LONG deltaH = RectHeight(after) - th;
        const LONG deltaX = after.left - tx;
        const LONG deltaY = after.top - ty;
        if (!maximized && (deltaW > 3 || deltaW < -3 || deltaH > 3 || deltaH < -3 ||
                           deltaX > 3 || deltaX < -3 || deltaY > 3 || deltaY < -3)) {
            SetWindowPos(req.hwnd, nullptr, tx, ty, tw, th, flags);
            if (!responsive) Sleep(40);
        }
    }
    if (maximized && restored) {
        if (responsive) ShowWindow(req.hwnd, SW_MAXIMIZE);
        else { ShowWindowAsync(req.hwnd, SW_MAXIMIZE); Sleep(40); }
    }

    HMONITOR now = MonitorFromWindow(req.hwnd, MONITOR_DEFAULTTONULL);
    if (ok && now != req.destination) {
        for (int i = 0; i < 6 && now != req.destination; ++i) {
            Sleep(20);
            now = MonitorFromWindow(req.hwnd, MONITOR_DEFAULTTONULL);
        }
    }
    Wh_Log(L"MOVE #%ld hwnd=%p ok=%d dstMatch=%d sync=%d",
            req.sequence, req.hwnd, ok ? 1 : 0, now == req.destination ? 1 : 0, responsive ? 1 : 0);
    if (now == req.destination && ok) {
        SaveGeometry(req.hwnd, req.source, oldRect);
        ApplyAfterMove(req.sequence);
    }
}

static DWORD WINAPI MoveThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG msg = {};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_moveReady);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kMove) {
            MoveRequest* req = reinterpret_cast<MoveRequest*>(msg.wParam);
            if (req) {
                if (!req->hwnd) {
                    // Wait briefly if AutomationThread is still finishing ResolveAtPoint.
                    const LONG seq = req->sequence;
                    for (int i = 0; i < 20; ++i) {
                        if (g_resolvedSeq.load() == seq) {
                            req->hwnd = g_resolvedHwnd.load();
                            break;
                        }
                        Sleep(5);
                    }
                }
                if (req->hwnd && !InterlockedCompareExchange(&g_mousePressed, 0, 0)) {
                    MoveWindowToMonitor(*req);
                } else {
                    Wh_Log(L"SKIP move #%ld hwnd=%p resolvedSeq=%ld mousePressed=%ld",
                            req->sequence, req->hwnd, g_resolvedSeq.load(),
                            InterlockedCompareExchange(&g_mousePressed, 0, 0));
                }
                delete req;
            }
        }
    }
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == kMove) delete reinterpret_cast<MoveRequest*>(msg.wParam);
    }
    return 0;
}

static void TryStartOverlayPreview(HWND targetHwnd, LONG seq, POINT cursorPt) {
    if (!targetHwnd || !g_showDragPreview || !g_overlayThreadId) return;
    if (!InterlockedCompareExchange(&g_mousePressed, 0, 0)) return;
    if (seq != InterlockedCompareExchange(&g_dragSequence, 0, 0)) return;
    if (g_previewSentSeq.exchange(seq) == seq) return;

    auto* startData = new (std::nothrow) OverlayStartData{
        targetHwnd, g_activeTaskViewHwnd.load(), seq, cursorPt};
    if (startData && !PostThreadMessageW(g_overlayThreadId, kOverlayStart,
                                          reinterpret_cast<WPARAM>(startData), 0)) {
        delete startData;
    }
}

static DWORD WINAPI AutomationThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG msg = {};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_workerReady);

    HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    bool comOwned = SUCCEEDED(comHr);
    IUIAutomation* automation = nullptr;
    IUIAutomationTreeWalker* walker = nullptr;
    HRESULT hr = FAILED(comHr) ? comHr : CoCreateInstance(
        CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
        IID_IUIAutomation, reinterpret_cast<void**>(&automation));
    if (SUCCEEDED(hr) && automation) hr = automation->get_RawViewWalker(&walker);

    HWND inspectedHwnd = nullptr;
    LONG inspectedSequence = -1;

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kInspect) {
            Probe* probe = reinterpret_cast<Probe*>(msg.wParam);
            if (probe) {
                EnsureTwinuiHookedLate();
                inspectedHwnd = nullptr;
                inspectedSequence = probe->sequence;
                if (SUCCEEDED(hr) && automation && walker) {
                    inspectedHwnd = ResolveAtPoint(automation, walker, *probe);
                }
                Wh_Log(L"PROBE #%ld hwnd=%p", probe->sequence, inspectedHwnd);
                g_resolvedHwnd.store(inspectedHwnd);
                g_resolvedSeq.store(inspectedSequence);
                if (inspectedHwnd && g_dragThresholdReached.load()) {
                    POINT cur = {};
                    GetCursorPos(&cur);
                    TryStartOverlayPreview(inspectedHwnd, inspectedSequence, cur);
                }
                delete probe;
            }
        }
    }

    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == kInspect) delete reinterpret_cast<Probe*>(msg.wParam);
    }
    if (walker) walker->Release();
    if (automation) automation->Release();
    if (comOwned) CoUninitialize();
    return 0;
}

// Low-level mouse hook (MouseThread)

static LRESULT CALLBACK MouseHook(int code, WPARAM msg, LPARAM param) {
    if (code == HC_ACTION) {
        auto* mouse = reinterpret_cast<const MSLLHOOKSTRUCT*>(param);
        if (mouse) {
            POINT p = mouse->pt;
            if (msg == WM_LBUTTONDOWN && !g_dragging) {
                HWND tv = TaskViewAt(p);
                if (tv) {
                    g_dragging = true;
                    g_previewActive = false;
                    g_dragThresholdReached.store(false);
                    g_resolvedHwnd.store(nullptr);
                    g_activeTaskViewHwnd.store(tv);
                    g_startPt = p;
                    g_startMonitor = MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST);
                    g_lastMonitor = g_startMonitor;
                    g_startTick = GetTickCount();
                    InterlockedExchange(&g_mousePressed, 1);
                    LONG seq = InterlockedIncrement(&g_dragSequence);
                    Wh_Log(L"DOWN #%ld x=%ld y=%ld tv=%p", seq, p.x, p.y, tv);
                    Probe* probe = new (std::nothrow) Probe{p, g_startMonitor, seq};
                    if (probe && !PostThreadMessageW(g_workerId, kInspect, reinterpret_cast<WPARAM>(probe), 0)) {
                        delete probe;
                    }
                }
            } else if (g_dragging && msg == WM_MOUSEMOVE) {
                if (g_showDragPreview && g_overlayThreadId) {
                    const LONG dx = p.x - g_startPt.x;
                    const LONG dy = p.y - g_startPt.y;
                    if (!g_previewActive && (dx * dx + dy * dy >= 196)) {  // >= 14 px
                        g_previewActive = true;
                        g_dragThresholdReached.store(true);
                        const LONG seq = InterlockedCompareExchange(&g_dragSequence, 0, 0);
                        HWND resolved = g_resolvedHwnd.load();
                        if (resolved && g_resolvedSeq.load() == seq) {
                            TryStartOverlayPreview(resolved, seq, p);
                        }
                    }
                    if (g_previewActive) {
                        PostThreadMessageW(g_overlayThreadId, kOverlayMove, 0,
                                           MAKELPARAM(static_cast<SHORT>(p.x), static_cast<SHORT>(p.y)));
                    }
                }
                g_lastMonitor = MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST);
            } else if (g_dragging && (msg == WM_LBUTTONUP || msg == WM_RBUTTONDOWN)) {
                g_dragThresholdReached.store(false);
                if (g_overlayThreadId) {
                    PostThreadMessageW(g_overlayThreadId, kOverlayHide, 0, 0);
                }
                HMONITOR dest = MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST);
                const bool overTaskView = TaskViewAt(p) != nullptr;
                const DWORD elapsed = GetTickCount() - g_startTick;
                const LONG dx = p.x - g_startPt.x;
                const LONG dy = p.y - g_startPt.y;
                const bool travelled = (dx * dx + dy * dy >= 256);  // >= 16 px
                const bool validDrop = (msg == WM_LBUTTONUP && dest != g_startMonitor &&
                                        (overTaskView || TaskViewHostCount() > 0) && travelled);
                Wh_Log(L"UP x=%ld y=%ld cross=%d overTV=%d ms=%lu valid=%d",
                        p.x, p.y, dest != g_startMonitor ? 1 : 0,
                        overTaskView ? 1 : 0, elapsed, validDrop ? 1 : 0);
                // Clear drag state BEFORE posting kMove so MoveThread never races and sees g_mousePressed==1.
                const LONG seq = InterlockedCompareExchange(&g_dragSequence, 0, 0);
                const HMONITOR srcMon = g_startMonitor;
                g_dragging = false;
                g_previewActive = false;
                g_activeTaskViewHwnd.store(nullptr);
                InterlockedExchange(&g_mousePressed, 0);
                if (validDrop) {
                    HWND resolved = (g_resolvedSeq.load() == seq) ? g_resolvedHwnd.load() : nullptr;
                    MoveRequest* req = new (std::nothrow) MoveRequest{
                        resolved, srcMon, dest, seq, GetTickCount()};
                    if (!req || !PostThreadMessageW(g_moveThreadId, kMove,
                                                    reinterpret_cast<WPARAM>(req), 0)) {
                        delete req;
                    }
                    // If live refresh hooks are active, cancel drag capture on the Task View UI thread
                    // and swallow WM_LBUTTONUP so Task View stays open on drop.
                    if (g_refreshMode == 0 && g_refreshHwnd && IsWindow(g_refreshHwnd)) {
                        PostMessageW(g_refreshHwnd, kCancelDrag, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return CallNextHookEx(g_mouseHook, code, msg, param);
}

static DWORD WINAPI MouseThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG msg = {};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    g_hostEvents = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_UNCLOAKED,
                                   nullptr, HostEvent, GetCurrentProcessId(), 0,
                                   WINEVENT_OUTOFCONTEXT);
    if (g_hostEvents) EnumWindows(CacheTaskViewHost, 0);

    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                       GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&MouseHook), &module);
    if (g_hostEvents) {
        g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, module, 0);
    }
    InterlockedExchange(&g_mouseStatus, g_mouseHook ? 1 : -1);
    SetEvent(g_mouseReady);

    if (!g_mouseHook) {
        if (g_hostEvents) UnhookWinEvent(g_hostEvents);
        g_hostEvents = nullptr;
        return 1;
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = nullptr;
    UnhookWinEvent(g_hostEvents);
    g_hostEvents = nullptr;
    for (auto& host : g_hosts) host = {};
    return 0;
}

// Windhawk lifecycle & settings

static void LoadSettings() {
    g_enableMovement = Wh_GetIntSetting(L"EnableMovement") != 0;
    g_showDragPreview = Wh_GetIntSetting(L"ShowDragPreview") != 0;
    g_allowMaximized = Wh_GetIntSetting(L"AllowMaximized") != 0;
    g_keepEdgeAlignment = Wh_GetIntSetting(L"KeepEdgeAlignment") != 0;
    g_rememberPerMonitorGeometry = Wh_GetIntSetting(L"RememberPerMonitorGeometry") != 0;
    g_useElevatedHelper = Wh_GetIntSetting(L"UseElevatedHelper") != 0;

    PCWSTR choice = Wh_GetStringSetting(L"GeometryChoice");
    g_geometryMode = (choice && lstrcmpiW(choice, L"pixels") == 0) ? 1 :
                     (choice && lstrcmpiW(choice, L"dpi") == 0) ? 2 : 0;
    if (choice) Wh_FreeStringSetting(choice);

    PCWSTR refresh = Wh_GetStringSetting(L"RefreshMode");
    g_refreshMode = (refresh && lstrcmpiW(refresh, L"reopen") == 0) ? 1 :
                    (refresh && lstrcmpiW(refresh, L"close") == 0) ? 2 :
                    (refresh && lstrcmpiW(refresh, L"stay") == 0) ? 3 : 0;
    if (refresh) Wh_FreeStringSetting(refresh);
}

static void StopThreads() {
    AcquireSRWLockExclusive(&g_threadsLock);
    if (g_mouseThread) {
        PostThreadMessageW(g_mouseThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_mouseThread, INFINITE);
        CloseHandle(g_mouseThread);
        g_mouseThread = nullptr;
        g_mouseThreadId = 0;
    }
    if (g_moveThread) {
        PostThreadMessageW(g_moveThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_moveThread, INFINITE);
        CloseHandle(g_moveThread);
        g_moveThread = nullptr;
        g_moveThreadId = 0;
    }
    if (g_worker) {
        PostThreadMessageW(g_workerId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
        g_worker = nullptr;
        g_workerId = 0;
    }
    if (g_overlayThread) {
        PostThreadMessageW(g_overlayThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_overlayThread, INFINITE);
        CloseHandle(g_overlayThread);
        g_overlayThread = nullptr;
        g_overlayThreadId = 0;
    }
    if (g_workerReady) { CloseHandle(g_workerReady); g_workerReady = nullptr; }
    if (g_moveReady) { CloseHandle(g_moveReady); g_moveReady = nullptr; }
    if (g_mouseReady) { CloseHandle(g_mouseReady); g_mouseReady = nullptr; }
    if (g_overlayReady) { CloseHandle(g_overlayReady); g_overlayReady = nullptr; }
    g_dragging = false;
    g_previewActive = false;
    InterlockedExchange(&g_mousePressed, 0);
    g_threadsStarted = false;
    ReleaseSRWLockExclusive(&g_threadsLock);
}

static bool StartThreads() {
    AcquireSRWLockExclusive(&g_threadsLock);
    if (g_threadsStarted) {
        ReleaseSRWLockExclusive(&g_threadsLock);
        return true;
    }

    g_workerReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_moveReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_mouseReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_overlayReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerReady || !g_moveReady || !g_mouseReady || !g_overlayReady) {
        ReleaseSRWLockExclusive(&g_threadsLock);
        StopThreads();
        return false;
    }

    g_overlayThread = CreateThread(nullptr, 0, OverlayThread, nullptr, 0, &g_overlayThreadId);
    if (!g_overlayThread) {
        ReleaseSRWLockExclusive(&g_threadsLock);
        StopThreads();
        return false;
    }
    WaitForSingleObject(g_overlayReady, INFINITE);

    g_moveThread = CreateThread(nullptr, 0, MoveThread, nullptr, 0, &g_moveThreadId);
    if (!g_moveThread) {
        ReleaseSRWLockExclusive(&g_threadsLock);
        StopThreads();
        return false;
    }
    WaitForSingleObject(g_moveReady, INFINITE);

    g_worker = CreateThread(nullptr, 0, AutomationThread, nullptr, 0, &g_workerId);
    if (!g_worker) {
        ReleaseSRWLockExclusive(&g_threadsLock);
        StopThreads();
        return false;
    }
    WaitForSingleObject(g_workerReady, INFINITE);

    g_mouseThread = CreateThread(nullptr, 0, MouseThread, nullptr, 0, &g_mouseThreadId);
    if (!g_mouseThread) {
        ReleaseSRWLockExclusive(&g_threadsLock);
        StopThreads();
        return false;
    }
    WaitForSingleObject(g_mouseReady, INFINITE);

    if (InterlockedCompareExchange(&g_mouseStatus, 0, 0) != 1) {
        ReleaseSRWLockExclusive(&g_threadsLock);
        StopThreads();
        return false;
    }

    g_threadsStarted = true;
    ReleaseSRWLockExclusive(&g_threadsLock);
    return true;
}

BOOL Wh_ModInit() {
    LoadSettings();

    if (HMODULE user32 = GetModuleHandleW(L"user32.dll")) {
        g_pGetWindowBand = reinterpret_cast<GetWindowBand_t>(GetProcAddress(user32, "GetWindowBand"));
        g_pCreateWindowInBand = reinterpret_cast<CreateWindowInBand_t>(GetProcAddress(user32, "CreateWindowInBand"));
        g_pSetWindowBand = reinterpret_cast<SetWindowBand_t>(GetProcAddress(user32, "SetWindowBand"));
    }

    HMODULE twinui = GetModuleHandleW(L"twinui.pcshell.dll");
    Wh_Log(L"Wh_ModInit pid=%lu twinui=%p", GetCurrentProcessId(), twinui);
    if (twinui) {
        HookTwinuiModule(twinui);
    } else {
        void* pLoadLibraryExW = nullptr;
        if (HMODULE kb = GetModuleHandleW(L"kernelbase.dll")) {
            pLoadLibraryExW = reinterpret_cast<void*>(GetProcAddress(kb, "LoadLibraryExW"));
        }
        if (!pLoadLibraryExW) {
            pLoadLibraryExW = reinterpret_cast<void*>(LoadLibraryExW);
        }
        Wh_SetFunctionHook(pLoadLibraryExW,
                           reinterpret_cast<void*>(LoadLibraryExW_Hook),
                           reinterpret_cast<void**>(&g_loadLibraryExWOrig));
    }

    return StartThreads() ? TRUE : FALSE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModBeforeUninit() {
    StopThreads();
    if (g_refreshHwnd && IsWindow(g_refreshHwnd)) {
        SendMessageTimeoutW(g_refreshHwnd, WM_CLOSE, 0, 0, SMTO_ABORTIFHUNG, 300, nullptr);
        g_refreshHwnd = nullptr;
    }
    UnregisterClassW(kRefreshClassName, GetModuleHandleW(nullptr));
}

void Wh_ModUninit() {
    std::vector<TrackedFrame> leftover;
    AcquireSRWLockExclusive(&g_framesLock);
    leftover.swap(g_trackedFrames);
    ReleaseSRWLockExclusive(&g_framesLock);
    for (auto& entry : leftover) {
        if (entry.dataView) entry.dataView->Release();
    }
}
