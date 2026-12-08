// ==WindhawkMod==
// @id              winmac-dock-task-view-bridge
// @name            WinMac Dock Task View Bridge
// @description     Lets WinMac Dock remain visible in Task View when enabled in dock settings.
// @version         1.0.0
// @author          Asteski
// @github          https://github.com/Asteski
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# WinMac Dock Task View Bridge

Use [WinMac Dock](https://github.com/Asteski/WinMac-Dock) with **Settings → Behaviour → Show dock in Task View** to keep the Dock visible when you open Task View. The minimum Dock version for Task View support is 0.8.0.

![Close-up of the Dock in Task View](https://raw.githubusercontent.com/Asteski/windhawk-mods-fork/winmac-dock-task-view-bridge/media/task-view-dynamic-band-visible.png)

- **Hide Windows taskbar** lets the bridge keep the primary and secondary taskbars hidden when Explorer tries to show them.
- While the Dock is visible, the bridge also shows it inside Explorer's virtual desktop switch animation. This follows Dock visibility automatically and has no separate switch.

Disabling the bridge removes its desktop-switch previews, returns the Dock to the desktop layer and releases any taskbars it suppressed. The Dock's own visibility settings still apply.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <cwchar>
#include <atomic>
#include <mutex>
#include <dwmapi.h>
#include <windhawk_utils.h>

using SetWindowBand_t = BOOL(WINAPI*)(HWND, HWND, DWORD);
using GetWindowBand_t = BOOL(WINAPI*)(HWND, PDWORD);
using ShowWindow_t = BOOL(WINAPI*)(HWND, int);
using SetWindowPos_t = BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);
ShowWindow_t ShowWindow_Original;
SetWindowPos_t SetWindowPos_Original;
SetWindowBand_t SetWindowBand_Original;
GetWindowBand_t GetWindowBand_Original;
thread_local bool g_syncing;
std::atomic<HWND> g_dock, g_material;
std::atomic<HWND> g_broker;
std::mutex g_brokerMutex;
HMODULE g_module;
bool g_classRegistered;
void EnsureBroker();
constexpr UINT kRestore = WM_APP + 1;
constexpr UINT_PTR kRevertTimer = 2;
constexpr WCHAR kSuppressed[] = L"WinMac.Dock.BridgeSuppressedTaskbar";
std::atomic<bool> g_stopping;
std::atomic<ULONGLONG> g_taskViewOpeningUntil;
void SyncBands();
void SyncOnShellThread();
bool IsTaskViewSurface(HWND window) {
    WCHAR cls[80]; DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    return pid == GetCurrentProcessId() && GetClassNameW(window, cls, ARRAYSIZE(cls)) &&
        (!wcscmp(cls, L"XamlExplorerHostIslandWindow") || !wcscmp(cls, L"MultitaskingViewFrame"));
}
struct TaskViewShowScope {
    bool active;
    TaskViewShowScope(HWND window, bool showing, DWORD incomingBand = 0) : active(false) {
        if (!showing || g_syncing || !IsTaskViewSurface(window)) return;
        DWORD band = incomingBand;
        if (!band && !GetWindowBand_Original(window, &band)) return;
        if (band != 5) return;
        active = true;
        // Limit the early raise to Explorer's app-chrome band. Other shell
        // overlays reuse this island class, including the volume flyout.
        g_taskViewOpeningUntil = GetTickCount64() + 200;
        SyncOnShellThread();
    }
    ~TaskViewShowScope() {
        if (active) SyncOnShellThread();
    }
};
bool SuppressTaskbar(HWND window) {
    HWND dock = g_dock.load();
    if (g_stopping || !dock || !GetPropW(dock, L"WinMac.Dock.HideWindowsTaskbar")) return false;
    WCHAR cls[64];
    if (!GetClassNameW(window, cls, ARRAYSIZE(cls))) return false;
    if (wcscmp(cls, L"Shell_TrayWnd") && wcscmp(cls, L"Shell_SecondaryTrayWnd")) return false;
    return SetPropW(window, kSuppressed, reinterpret_cast<HANDLE>(1));
}
BOOL WINAPI ShowWindow_Hook(HWND window, int command) {
    // Explorer owns the desktop transition preview. A live DWM thumbnail
    // in that window participates in the preview's own composition.
    extern void AttachSwitchThumbnails(HWND);
    if (command != SW_HIDE) AttachSwitchThumbnails(window);
    TaskViewShowScope taskView(window, command != SW_HIDE);
    if (!g_broker && !g_stopping) EnsureBroker();
    return ShowWindow_Original(window, command != SW_HIDE && SuppressTaskbar(window) ? SW_HIDE : command);
}
BOOL WINAPI SetWindowPos_Hook(HWND window, HWND after, int x, int y, int width, int height, UINT flags) {
    TaskViewShowScope taskView(window, (flags & SWP_SHOWWINDOW) && !(flags & SWP_HIDEWINDOW));
    if (!g_broker && !g_stopping) EnsureBroker();
    if (!(flags & SWP_HIDEWINDOW) && ((flags & SWP_SHOWWINDOW) || IsWindowVisible(window)) && SuppressTaskbar(window)) flags = (flags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW;
    BOOL result = SetWindowPos_Original(window, after, x, y, width, height, flags);
    DWORD error = GetLastError();
    extern void AttachSwitchThumbnails(HWND);
    if (result && (flags & SWP_SHOWWINDOW)) AttachSwitchThumbnails(window);
    SetLastError(error);
    return result;
}

constexpr WCHAR kMaterialThumbnail[] = L"WinMac.Dock.SwitchThumbnail.Material";
constexpr WCHAR kIconsThumbnail[] = L"WinMac.Dock.SwitchThumbnail.Icons";

void RemoveThumbnail(HWND preview, LPCWSTR property) {
    if (auto thumbnail = RemovePropW(preview, property)) DwmUnregisterThumbnail(thumbnail);
}

void AttachSwitchThumbnails(HWND preview) {
    if (g_stopping || !preview || GetPropW(preview, kIconsThumbnail)) return;
    DWORD pid;
    if (GetWindowThreadProcessId(preview, &pid) != GetCurrentThreadId() || pid != GetCurrentProcessId()) return;
    WCHAR cls[96], title[96];
    if (!GetClassNameW(preview, cls, ARRAYSIZE(cls))) return;
    if (wcscmp(cls, L"VirtualDesktopHotkeySwitcher") && wcscmp(cls, L"VirtualDesktopSlideAnimation") &&
        (!GetWindowTextW(preview, title, ARRAYSIZE(title)) || wcscmp(title, L"Virtual desktop hotkey switching preview"))) return;
    auto material = g_material.load(), dock = g_dock.load();
    if (!IsWindowVisible(dock) || !IsWindowVisible(material)) return;
    RECT client;
    if (!GetClientRect(preview, &client)) return;
    auto attach = [&](HWND source, LPCWSTR property) {
        RECT rect, intersection;
        if (!GetClientRect(source, &rect)) return false;
        MapWindowPoints(source, preview, reinterpret_cast<POINT*>(&rect), 2);
        if (!IntersectRect(&intersection, &rect, &client)) return false;
        HTHUMBNAIL thumbnail = nullptr;
        HRESULT hr = DwmRegisterThumbnail(preview, source, &thumbnail);
        if (FAILED(hr)) { Wh_Log(L"Desktop preview thumbnail registration: %08X", static_cast<unsigned>(hr)); return false; }
        DWM_THUMBNAIL_PROPERTIES props{};
        props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_SOURCECLIENTAREAONLY;
        props.rcDestination = rect;
        props.fVisible = props.fSourceClientAreaOnly = TRUE;
        if (FAILED(DwmUpdateThumbnailProperties(thumbnail, &props)) || !SetPropW(preview, property, thumbnail)) {
            DwmUnregisterThumbnail(thumbnail); return false;
        }
        return true;
    };
    if (!attach(material, kMaterialThumbnail)) return;
    if (!attach(dock, kIconsThumbnail)) RemoveThumbnail(preview, kMaterialThumbnail);
    else Wh_Log(L"Attached both Dock thumbnails to desktop preview %p", preview);
}
constexpr WCHAR kBrokerClass[] = L"WinMac.Dock.TaskViewBroker.V1";
const UINT g_initialize = RegisterWindowMessageW(L"WinMac.Dock.TaskViewBridge.Initialize.V1");
void SyncBands();
void SyncOnShellThread() {
    auto broker = g_broker.load();
    if (!broker || g_stopping) return;
    if (GetWindowThreadProcessId(broker, nullptr) != GetCurrentThreadId()) {
        DWORD_PTR ignored;
        // Run before Explorer presents Task View, without leaving a cross-thread
        // shell call unbounded if Explorer is already shutting down.
        SendMessageTimeoutW(broker, WM_TIMER, 1, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 100, &ignored);
    } else SyncBands();
}

void RestoreAll();
LRESULT CALLBACK BrokerProc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    if (message == WM_TIMER && wp == 1) { SyncBands(); return 0; }
    if (message == WM_TIMER && wp == kRevertTimer) {
        KillTimer(window, kRevertTimer);
        SyncBands();
        return 0;
    }
    if (message == kRestore) { RestoreAll(); return 1; }
    if (message == WM_NCDESTROY) {
        HWND expected = window;
        g_broker.compare_exchange_strong(expected, nullptr);
    }
    return DefWindowProcW(window, message, wp, lp);
}

void EnsureBroker() {
    if (g_stopping || g_broker) return;
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar || GetWindowThreadProcessId(taskbar, nullptr) != GetCurrentThreadId()) return;
    static thread_local bool creating;
    if (creating) return;
    {
        std::lock_guard lock(g_brokerMutex);
        if (g_stopping || g_broker) return;
        if (!g_classRegistered) {
            WNDCLASSW wc{};
            wc.lpfnWndProc = BrokerProc;
            wc.hInstance = g_module;
            wc.lpszClassName = kBrokerClass;
            if (!RegisterClassW(&wc)) return;
            g_classRegistered = true;
        }
        creating = true;
        g_broker = CreateWindowExW(0, kBrokerClass, L"", 0, 0, 0, 0, 0,
                                  HWND_MESSAGE, nullptr, g_module, nullptr);
        creating = false;
    }
    if (g_broker) SyncBands();
}

LRESULT CALLBACK InitializeOnShellThread(HWND window, UINT message, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (message == g_initialize) { EnsureBroker(); return 0; }
    return DefSubclassProc(window, message, wp, lp);
}

void Wh_ModAfterInit() {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0; GetWindowThreadProcessId(taskbar, &pid);
    if (pid == GetCurrentProcessId() && WindhawkUtils::SetWindowSubclassFromAnyThread(taskbar, InitializeOnShellThread, 0)) {
        SendMessageW(taskbar, g_initialize, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(taskbar, InitializeOnShellThread);
    }
}

BOOL CALLBACK SyncDock(HWND window, LPARAM) {
    auto request = reinterpret_cast<ULONG_PTR>(GetPropW(window, L"WinMac.Dock.TaskViewBand"));
    if (request != 1 && request != 4 && request != 5) return TRUE;
    // ZBID values aren't a numeric stacking order. Notification (4) is above
    // Task View's app-chrome (5); sharing 5 still leaves the dock covered.
    if (request == 5) request = 4; // Older dock clients used 5 as their request.
    WCHAR className[80], title[100];
    if (!GetClassNameW(window, className, ARRAYSIZE(className)) ||
        wcscmp(className, L"WinUIDesktopWin32WindowClass")) return TRUE;
    GetWindowTextW(window, title, ARRAYSIZE(title));
    if (wcscmp(title, L"WinMac Dock") && wcscmp(title, L"WinMac Dock material surface")) return TRUE;
    DWORD pid;
    GetWindowThreadProcessId(window, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return TRUE;
    WCHAR path[32768]; DWORD length = ARRAYSIZE(path);
    BOOL queried = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    if (!queried) return TRUE;
    const WCHAR* name = wcsrchr(path, L'\\');
    if (!name || _wcsicmp(name + 1, L"WinMac.Dock.exe")) return TRUE;
    if (!wcscmp(title, L"WinMac Dock")) g_dock = window; else g_material = window;
    return TRUE;
}

void ApplyBand(HWND window, DWORD request) {
    DWORD current;
    if (GetWindowBand_Original(window, &current) && current != request) {
        if (SetWindowBand_Original(window, nullptr, static_cast<DWORD>(request))) {
            RemovePropW(window, L"WinMac.Dock.TaskViewBridgeError");
            Wh_Log(L"Dock surface %p: band %lu -> %lu", window, current, static_cast<DWORD>(request));
        }
        else {
            DWORD error = GetLastError();
            SetPropW(window, L"WinMac.Dock.TaskViewBridgeError", reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(error)));
            Wh_Log(L"Dock surface %p: band request failed (%lu)", window, error);
        }
    }
    if (!GetPropW(window, L"WinMac.Dock.TaskViewBridgeSeen"))
        SetPropW(window, L"WinMac.Dock.TaskViewBridgeSeen", reinterpret_cast<HANDLE>(1));
    if (GetPropW(window, L"WinMac.Dock.TaskViewBridgeVersion") != reinterpret_cast<HANDLE>(151))
        SetPropW(window, L"WinMac.Dock.TaskViewBridgeVersion", reinterpret_cast<HANDLE>(151));
}

void ApplyDockPair() {
    auto dock = g_dock.load(), material = g_material.load();
    if (!dock || !material || !IsWindow(dock) || !IsWindow(material)) return;
    DWORD request = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(GetPropW(dock, L"WinMac.Dock.TaskViewBand")));
    if (request == 5) request = 4;
    if (request != 1 && request != 4) return;
    bool preempt = request == 1 && GetPropW(dock, L"WinMac.Dock.TaskViewEnabled") &&
        IsWindowVisible(dock) && GetTickCount64() < g_taskViewOpeningUntil.load();
    if (preempt) {
        request = 4;
        if (auto broker = g_broker.load()) SetTimer(broker, kRevertTimer, 200, nullptr);
    }
    DWORD dockBand = 0, materialBand = 0;
    GetWindowBand_Original(dock, &dockBand); GetWindowBand_Original(material, &materialBand);
    bool changed = dockBand != request || materialBand != request;
    // Backing surface first, icons last. Restore pair order in the same shell
    // dispatch turn, before DWM can present a material-only frame.
    ApplyBand(material, request);
    ApplyBand(dock, request);
    static HWND orderedDock, orderedMaterial;
    if (changed || orderedDock != dock || orderedMaterial != material) {
        SetWindowPos_Original(material, dock, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        orderedDock = dock; orderedMaterial = material;
        if (preempt && changed) {
            auto count = reinterpret_cast<ULONG_PTR>(GetPropW(dock, L"WinMac.Dock.TaskViewPreemptions"));
            SetPropW(dock, L"WinMac.Dock.TaskViewPreemptions", reinterpret_cast<HANDLE>(count + 1));
        }
    }
}

void SyncBands() {
    if (g_stopping || g_syncing) return;
    g_syncing = true;
    auto discover = [](std::atomic<HWND>& cached, LPCWSTR title) {
        HWND window = cached.load();
        if (window && GetPropW(window, L"WinMac.Dock.TaskViewBridgeSeen") &&
            GetPropW(window, L"WinMac.Dock.TaskViewBand")) return;
        cached = nullptr;
        if (HWND candidate = FindWindowW(L"WinUIDesktopWin32WindowClass", title))
            SyncDock(candidate, 0);
    };
    discover(g_dock, L"WinMac Dock");
    discover(g_material, L"WinMac Dock material surface");
    ApplyDockPair();
    g_syncing = false;
}

BOOL WINAPI SetWindowBand_Hook(HWND window, HWND after, DWORD band) {
    TaskViewShowScope taskView(window, band == 5 && IsWindowVisible(window), band);
    BOOL result = SetWindowBand_Original(window, after, band);
    DWORD error = GetLastError();
    if (!g_broker && !g_stopping) EnsureBroker();
    SetLastError(error);
    return result;
}

void RestoreAll() {
    for (HWND window : {g_material.load(), g_dock.load()}) {
        if (!window || !GetPropW(window, L"WinMac.Dock.TaskViewBridgeSeen")) continue;
        DWORD band;
        if (GetWindowBand_Original(window, &band) && band != 1)
            SetWindowBand_Original(window, nullptr, 1);
        for (auto property : {L"WinMac.Dock.TaskViewBridgeSeen", L"WinMac.Dock.TaskViewBridgeVersion",
                              L"WinMac.Dock.TaskViewBridgeError", L"WinMac.Dock.TaskViewPreemptions"})
            RemovePropW(window, property);
    }
    EnumWindows([](HWND window, LPARAM) -> BOOL {
        DWORD pid;
        GetWindowThreadProcessId(window, &pid);
        if (pid == GetCurrentProcessId()) {
            if (RemovePropW(window, kSuppressed)) ShowWindowAsync(window, SW_SHOWNA);
            RemoveThumbnail(window, kIconsThumbnail);
            RemoveThumbnail(window, kMaterialThumbnail);
        }
        return TRUE;
    }, 0);
}

void Wh_ModBeforeUninit() {
    HWND broker;
    {
        std::lock_guard lock(g_brokerMutex);
        g_stopping = true;
        broker = g_broker.load();
    }
    if (broker && SendMessageW(broker, kRestore, 0, 0) == 1) {
        SendMessageW(broker, WM_CLOSE, 0, 0);
    } else {
        RestoreAll();
    }
}
void Wh_ModUninit() {
    if (g_classRegistered) UnregisterClassW(kBrokerClass, g_module);
}

BOOL Wh_ModInit() {
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&BrokerProc), &g_module)) return FALSE;
    auto user32 = GetModuleHandleW(L"user32.dll");
    GetWindowBand_Original = reinterpret_cast<GetWindowBand_t>(GetProcAddress(user32, "GetWindowBand"));
    auto setBand = GetProcAddress(user32, "SetWindowBand");
    return GetWindowBand_Original && setBand &&
        Wh_SetFunctionHook(reinterpret_cast<void*>(setBand), reinterpret_cast<void*>(SetWindowBand_Hook),
                           reinterpret_cast<void**>(&SetWindowBand_Original)) &&
        Wh_SetFunctionHook(reinterpret_cast<void*>(GetProcAddress(user32, "ShowWindow")), reinterpret_cast<void*>(ShowWindow_Hook),
                           reinterpret_cast<void**>(&ShowWindow_Original)) &&
        Wh_SetFunctionHook(reinterpret_cast<void*>(GetProcAddress(user32, "SetWindowPos")), reinterpret_cast<void*>(SetWindowPos_Hook),
                           reinterpret_cast<void**>(&SetWindowPos_Original));
}
