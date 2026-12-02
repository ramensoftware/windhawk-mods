// ==WindhawkMod==
// @id              center-all-windows
// @name            Center Window Menu Item
// @description     Adds "Center" to title-bar and taskbar menus, a hotkey, and optional auto-centering
// @version         1.7.1
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @include         *
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Center a window on its screen:

- Right-click its title bar → **Center**
- Right-click its taskbar button → **Center window**
- **Ctrl+Alt+C** centers the window in front
- **Auto-center** (off by default) centers new windows as they open

Works on admin windows (Task Manager, admin terminals) and dialogs too.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: Ctrl+Alt+C
  $name: Hotkey
  $description: Centers the window in front. Leave empty for none
- taskbar: true
  $name: Taskbar menu item
- autoCenter: false
  $name: Auto-center new windows
  $description: Centers each new window on the screen it opens on
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <shobjidl.h>
#include <tlhelp32.h>
#include <xamlom.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <string>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

// Every process: the title-bar menu item and the command behind it.
// explorer.exe: the hotkey, and turning a taskbar "Close" into "Center".
// ShellExperienceHost.exe: the taskbar menu item (the XAML part below).

constexpr UINT kCenterCmd = 0xCE0;

// explorer's hidden window, and the message the taskbar menu sends it when
// "Center window" is picked.
constexpr WCHAR kHostClass[] = L"CenterAllWindows_Host";
constexpr UINT WM_APP_ARM = WM_APP + 0x3CE;

enum class Role { Other, Explorer, Shell };
Role g_role = Role::Other;
std::atomic<bool> g_taskbarItem{true};
std::atomic<bool> g_autoCenter{false};

////////////////////////////////////////////////////////////////////////////////
// Centering

// The center request explorer sends to a window's own process. Elevated
// windows (Task Manager, Windhawk, admin terminals) drop messages from lower
// processes like explorer; each process lets this one message through.
UINT g_centerMsg;

bool HasTitleBar(HWND h) {
    return (GetWindowLongW(h, GWL_STYLE) & (WS_CAPTION | WS_CHILD)) == WS_CAPTION;
}

// Top-level windows that are moved around like normal windows: with a title
// bar or a resizable frame (custom-drawn title bars, like Windhawk's or
// Electron apps'), and not the desktop or the taskbar.
bool IsCenterable(HWND h) {
    if (!h || !IsWindowVisible(h) || GetAncestor(h, GA_ROOT) != h) {
        return false;
    }
    LONG style = GetWindowLongW(h, GWL_STYLE);
    LONG exStyle = GetWindowLongW(h, GWL_EXSTYLE);
    if ((style & WS_CHILD) || (exStyle & WS_EX_TOOLWINDOW) ||
        !((style & WS_CAPTION) == WS_CAPTION || (style & WS_THICKFRAME))) {
        return false;
    }
    WCHAR cls[64];
    if (GetClassNameW(h, cls, ARRAYSIZE(cls))) {
        for (PCWSTR shell : {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
                             L"Windows.UI.Core.CoreWindow"}) {
            if (_wcsicmp(cls, shell) == 0) {
                return false;
            }
        }
    }
    return true;
}

// Moves the window's visible frame to the middle of its monitor's work area.
// From another process (explorer) it never waits on the window's thread, and
// it doesn't restore minimized or maximized windows (their process does that).
bool CenterWindow(HWND h, bool fromOutside = false) {
    if (!fromOutside && (IsIconic(h) || IsZoomed(h))) {
        ShowWindow(h, SW_RESTORE);
    }

    RECT r, visible;
    if (!GetWindowRect(h, &r)) {
        return false;
    }
    // Windows 10/11 frames have invisible resize borders; center what shows.
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &visible, sizeof(visible)))) {
        visible = r;
    }

    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi)) {
        return false;
    }
    const RECT& work = mi.rcWork;
    int w = visible.right - visible.left;
    int ht = visible.bottom - visible.top;
    int x = (work.left + work.right - w) / 2 - (visible.left - r.left);
    int y = (work.top + work.bottom - ht) / 2 - (visible.top - r.top);
    if (x == r.left && y == r.top) {
        return true;
    }
    UINT flags = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | (fromOutside ? SWP_ASYNCWINDOWPOS : 0);
    return SetWindowPos(h, nullptr, x, y, 0, 0, flags) != FALSE;
}

// From explorer: move it directly when allowed; otherwise (elevated, or
// minimized/maximized) ask its own process to.
void CenterFromExplorer(HWND h) {
    if (!IsIconic(h) && !IsZoomed(h) && CenterWindow(h, true)) {
        return;
    }
    if (!PostMessageW(h, g_centerMsg, 0, 0)) {
        Wh_Log(L"Can't center %p (%u)", h, GetLastError());
    }
}

using DefWindowProc_t = LRESULT(WINAPI*)(HWND, UINT, WPARAM, LPARAM);
DefWindowProc_t DefWindowProcW_Original;
DefWindowProc_t DefWindowProcA_Original;

LRESULT HandleDefWindowProc(DefWindowProc_t original, HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == g_centerMsg && g_centerMsg) {
        if (!(GetWindowLongW(h, GWL_STYLE) & WS_CHILD)) {
            CenterWindow(h);
        }
        return 0;
    }
    if ((m == WM_SYSCOMMAND || m == WM_NCRBUTTONUP || m == WM_CONTEXTMENU ||
         m == 0x313 /* WM_POPUPSYSTEMMENU: Shift+right-click on the taskbar */) &&
        HasTitleBar(h)) {
        if (m == WM_SYSCOMMAND && (w & 0xFFF0) == kCenterCmd) {
            CenterWindow(h);
            return 0;
        }
        HMENU menu = GetSystemMenu(h, FALSE);
        if (menu && GetMenuState(menu, kCenterCmd, MF_BYCOMMAND) == (UINT)-1) {
            InsertMenuW(menu, SC_CLOSE, MF_BYCOMMAND, kCenterCmd, L"Center");
        }
    }
    return original(h, m, w, l);
}

LRESULT WINAPI DefWindowProcW_Hook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return HandleDefWindowProc(DefWindowProcW_Original, h, m, w, l);
}

LRESULT WINAPI DefWindowProcA_Hook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return HandleDefWindowProc(DefWindowProcA_Original, h, m, w, l);
}

// Dialog boxes (#32770: Run, Properties, message boxes, Character Map) have
// DefDlgProc as their window procedure, and it never calls the exported
// DefWindowProc, so it needs the same handling.
DefWindowProc_t DefDlgProcW_Original;
DefWindowProc_t DefDlgProcA_Original;

LRESULT WINAPI DefDlgProcW_Hook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return HandleDefWindowProc(DefDlgProcW_Original, h, m, w, l);
}

LRESULT WINAPI DefDlgProcA_Hook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return HandleDefWindowProc(DefDlgProcA_Original, h, m, w, l);
}

// Custom title bars show the system menu themselves: Settings and other Store
// apps (ApplicationFrameHost gets the right-click on a child window and calls
// TrackPopupMenu), and others like them. Such a menu (it has Move and Close)
// gets Center too; when it's picked the window is centered and the caller is
// told nothing was picked. Only with TPM_RETURNCMD, where the caller acts on
// the returned command; without it the command reaches DefWindowProc above.
HWND AddCenterToSystemMenu(HMENU menu, UINT flags, HWND owner) {
#ifdef WH_TEST
    Wh_Log(L"TrackPopupMenu: flags %x owner %p root %p close %x move %x centerable %d", flags, owner,
           owner ? GetAncestor(owner, GA_ROOT) : nullptr, GetMenuState(menu, SC_CLOSE, MF_BYCOMMAND),
           GetMenuState(menu, SC_MOVE, MF_BYCOMMAND), owner ? IsCenterable(GetAncestor(owner, GA_ROOT)) : 0);
#endif
    if (!(flags & TPM_RETURNCMD) || !menu || !owner ||
        GetMenuState(menu, SC_CLOSE, MF_BYCOMMAND) == (UINT)-1 ||
        GetMenuState(menu, SC_MOVE, MF_BYCOMMAND) == (UINT)-1) {
        return nullptr;
    }
    HWND root = GetAncestor(owner, GA_ROOT);
    if (!IsCenterable(root)) {
        return nullptr;
    }
    if (GetMenuState(menu, kCenterCmd, MF_BYCOMMAND) == (UINT)-1) {
        InsertMenuW(menu, SC_CLOSE, MF_BYCOMMAND, kCenterCmd, L"Center");
    }
    return root;
}

using TrackPopupMenuEx_t = BOOL(WINAPI*)(HMENU, UINT, int, int, HWND, LPTPMPARAMS);
TrackPopupMenuEx_t TrackPopupMenuEx_Original;
BOOL WINAPI TrackPopupMenuEx_Hook(HMENU menu, UINT flags, int x, int y, HWND owner, LPTPMPARAMS params) {
    HWND target = AddCenterToSystemMenu(menu, flags, owner);
    BOOL result = TrackPopupMenuEx_Original(menu, flags, x, y, owner, params);
#ifdef WH_TEST
    Wh_Log(L"TrackPopupMenuEx -> %x (target %p)", result, target);
#endif
    if (target && (UINT)result == kCenterCmd) {
        CenterWindow(target);
        return 0;
    }
    return result;
}

using TrackPopupMenu_t = BOOL(WINAPI*)(HMENU, UINT, int, int, int, HWND, const RECT*);
TrackPopupMenu_t TrackPopupMenu_Original;
BOOL WINAPI TrackPopupMenu_Hook(HMENU menu, UINT flags, int x, int y, int reserved, HWND owner,
                                const RECT* rect) {
    HWND target = AddCenterToSystemMenu(menu, flags, owner);
    BOOL result = TrackPopupMenu_Original(menu, flags, x, y, reserved, owner, rect);
#ifdef WH_TEST
    Wh_Log(L"TrackPopupMenu -> %x (target %p)", result, target);
#endif
    if (target && (UINT)result == kCenterCmd) {
        CenterWindow(target);
        return 0;
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// explorer.exe: a hidden window for the hotkey and the taskbar item's signal

constexpr UINT kHotkeyId = 0xCE0;
constexpr UINT WM_APP_SETTINGS = WM_APP + 1;
constexpr UINT WM_APP_QUIT = WM_APP + 2;
// A taskbar "Close" this soon after the item was picked becomes "Center".
constexpr ULONGLONG kArmMs = 1500;
// WM_COPYDATA from the taskbar menu: center the Store app with this name.
constexpr ULONG_PTR kCopyCenterStoreApp = 0xCE01;

// Store apps (Settings, Calculator, ...) live in ApplicationFrameHost frames,
// and the taskbar's "Close" doesn't reach them as a window message (their
// host closes the app), so the armed Close below can't catch it. The taskbar
// menu asks for these by the app name it shows instead: frames titled with it
// are centered, and the first is brought up, which also closes the menu.
bool CenterStoreAppWindows(PCWSTR name) {
    HWND first = nullptr;
    for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, L"ApplicationFrameWindow", nullptr));) {
        WCHAR title[256];
        BOOL cloaked = FALSE;
        if (!IsWindowVisible(h) || !GetWindowTextW(h, title, ARRAYSIZE(title)) || wcscmp(title, name) != 0) {
            continue;
        }
        DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        if (cloaked) {
            continue;  // another desktop, or the app is suspended
        }
        Wh_Log(L"Center Store app window %p (%s)", h, name);
        CenterFromExplorer(h);
        if (!first) {
            first = h;
        }
    }
    if (first) {
        SetForegroundWindow(first);
    }
    return first != nullptr;
}

std::atomic<ULONGLONG> g_armedUntil{0};
HANDLE g_hostThread;
HWND g_hostWnd;

constexpr UINT_PTR kAutoTimerId = 2;
void RunAutoCenter();
void UpdateAutoCenter();

// "Ctrl+Alt+C" -> modifiers and key. False if it can't be read.
bool ParseHotkey(PCWSTR text, UINT* mods, UINT* vk) {
    *mods = 0;
    *vk = 0;
    std::wstring s(text);
    size_t start = 0;
    while (start <= s.size()) {
        size_t end = s.find(L'+', start);
        if (end == std::wstring::npos) {
            end = s.size();
        }
        std::wstring part = s.substr(start, end - start);
        while (!part.empty() && iswspace(part.front())) {
            part.erase(part.begin());
        }
        while (!part.empty() && iswspace(part.back())) {
            part.pop_back();
        }
        for (auto& c : part) {
            c = towlower(c);
        }
        if (part == L"ctrl" || part == L"control") {
            *mods |= MOD_CONTROL;
        } else if (part == L"alt") {
            *mods |= MOD_ALT;
        } else if (part == L"shift") {
            *mods |= MOD_SHIFT;
        } else if (part == L"win") {
            *mods |= MOD_WIN;
        } else if (part.size() == 1 && iswalnum(part[0])) {
            *vk = towupper(part[0]);
        } else if (part.size() >= 2 && part[0] == L'f') {
            int n = _wtoi(part.c_str() + 1);
            if (n >= 1 && n <= 24) {
                *vk = VK_F1 + n - 1;
            }
        } else if (!part.empty()) {
            return false;
        }
        start = end + 1;
    }
    return *vk != 0;
}

// A taken hotkey is tried again, less often each time (it may be held only
// for now, by an app that's restarting). Host thread only.
constexpr UINT_PTR kHotkeyTimer = 3;
UINT g_hotkeyRetryMs;

void RegisterHotkeyFromSettings() {
    KillTimer(g_hostWnd, kHotkeyTimer);
    UnregisterHotKey(g_hostWnd, kHotkeyId);
    PCWSTR text = Wh_GetStringSetting(L"hotkey");
    UINT mods, vk;
    if (*text && ParseHotkey(text, &mods, &vk)) {
        if (RegisterHotKey(g_hostWnd, kHotkeyId, mods | MOD_NOREPEAT, vk)) {
            g_hotkeyRetryMs = 0;
        } else {
            DWORD error = GetLastError();
            g_hotkeyRetryMs = g_hotkeyRetryMs ? std::min(g_hotkeyRetryMs * 2, 60000u) : 2000;
            Wh_Log(L"Hotkey %s is taken (%u), trying again in %u ms", text, error, g_hotkeyRetryMs);
            SetTimer(g_hostWnd, kHotkeyTimer, g_hotkeyRetryMs, nullptr);
        }
    } else if (*text) {
        Wh_Log(L"Hotkey not understood: %s", text);
    }
    Wh_FreeStringSetting(text);
}

void CenterForegroundWindow() {
    HWND h = GetForegroundWindow();
    h = h ? GetAncestor(h, GA_ROOT) : nullptr;
    if (IsCenterable(h)) {
        CenterFromExplorer(h);
    }
}

// The taskbar menu's process. Windhawk loads mods into it a moment after it
// starts, so if a right-click is what starts it, that first menu is built
// before the mod is there and has no Center row. Keeping it running (as it
// usually is anyway) means the mod is always in place first. Host thread only.
constexpr WCHAR kShellExe[] = L"ShellExperienceHost.exe";
constexpr WCHAR kShellAppId[] = L"Microsoft.Windows.ShellExperienceHost_cw5n1h2txyewy!App";
constexpr UINT_PTR kShellTimer = 1;
constexpr UINT kShellCheckMs = 3000;
HANDLE g_shellProcess;
int g_shellStarts;
ULONGLONG g_shellStartsSince;

DWORD FindShellProcess() {
    DWORD session = 0, found = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) {
        return 0;
    }
    PROCESSENTRY32W pe{sizeof(pe)};
    for (BOOL ok = Process32FirstW(snap, &pe); ok && !found; ok = Process32NextW(snap, &pe)) {
        DWORD s = 0;
        if (_wcsicmp(pe.szExeFile, kShellExe) == 0 && ProcessIdToSessionId(pe.th32ProcessID, &s) &&
            s == session) {
            found = pe.th32ProcessID;
        }
    }
    CloseHandle(snap);
    return found;
}

void KeepShellRunning() {
    if (!g_taskbarItem || g_shellProcess) {
        return;
    }
    DWORD pid = FindShellProcess();
    if (!pid) {
        // Never more than 3 starts in 10 minutes, in case it keeps exiting.
        ULONGLONG now = GetTickCount64();
        if (now - g_shellStartsSince > 10 * 60 * 1000) {
            g_shellStartsSince = now;
            g_shellStarts = 0;
        }
        if (g_shellStarts >= 3) {
            return;
        }
        g_shellStarts++;

        static constexpr CLSID kClsidActivationManager = {
            0x45ba127d, 0x10a8, 0x46ea, {0x8a, 0xb7, 0x56, 0xea, 0x90, 0x78, 0x94, 0x3c}};
        winrt::com_ptr<IApplicationActivationManager> manager;
        HRESULT hr = CoCreateInstance(kClsidActivationManager, nullptr, CLSCTX_LOCAL_SERVER,
                                      __uuidof(IApplicationActivationManager), manager.put_void());
        if (SUCCEEDED(hr)) {
            hr = manager->ActivateApplication(kShellAppId, nullptr, AO_NOERRORUI, &pid);
        }
        Wh_Log(L"Started %s: %08X, pid %u", kShellExe, (unsigned)hr, pid);
    }
    if (pid) {
        g_shellProcess = OpenProcess(SYNCHRONIZE, FALSE, pid);
    }
}

LRESULT CALLBACK HostWndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_HOTKEY && w == kHotkeyId) {
        CenterForegroundWindow();
        return 0;
    }
    if (m == WM_APP_ARM) {
        g_armedUntil = GetTickCount64() + kArmMs;
        return 0;
    }
    if (m == WM_COPYDATA) {
        auto* data = (const COPYDATASTRUCT*)l;
        if (data && data->dwData == kCopyCenterStoreApp && data->lpData && data->cbData >= sizeof(WCHAR) &&
            data->cbData <= 512 * sizeof(WCHAR)) {
            std::wstring name((PCWSTR)data->lpData, data->cbData / sizeof(WCHAR));
            name.resize(wcsnlen(name.c_str(), name.size()));
            return CenterStoreAppWindows(name.c_str()) ? 1 : 0;
        }
        return 0;
    }
    if (m == WM_TIMER && w == kShellTimer) {
        KillTimer(h, kShellTimer);
        KeepShellRunning();
        return 0;
    }
    if (m == WM_TIMER && w == kHotkeyTimer) {
        RegisterHotkeyFromSettings();
        return 0;
    }
    if (m == WM_TIMER && w == kAutoTimerId) {
        RunAutoCenter();
        return 0;
    }
    if (m == WM_APP_SETTINGS) {
        g_hotkeyRetryMs = 0;
        RegisterHotkeyFromSettings();
        KeepShellRunning();
        UpdateAutoCenter();
        return 0;
    }
    if (m == WM_APP_QUIT) {
        DestroyWindow(h);
        return 0;
    }
    if (m == WM_DESTROY) {
        UnregisterHotKey(h, kHotkeyId);
        KillTimer(h, kShellTimer);
        KillTimer(h, kHotkeyTimer);
        g_autoCenter = false;
        UpdateAutoCenter();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

HMODULE ThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ThisModule, &module);
    return module;
}

DWORD WINAPI HostThread(LPVOID ready) {
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    HINSTANCE inst = ThisModule();
    WNDCLASSW wc{};
    wc.lpfnWndProc = HostWndProc;
    wc.hInstance = inst;
    wc.lpszClassName = kHostClass;
    RegisterClassW(&wc);

    // Top-level (not message-only) so the taskbar menu's process can find it.
    g_hostWnd = CreateWindowExW(WS_EX_TOOLWINDOW, kHostClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr,
                                nullptr, inst, nullptr);
    if (g_hostWnd) {
        // The taskbar menu runs in an app container, below explorer.
        ChangeWindowMessageFilterEx(g_hostWnd, WM_APP_ARM, MSGFLT_ALLOW, nullptr);
        ChangeWindowMessageFilterEx(g_hostWnd, WM_COPYDATA, MSGFLT_ALLOW, nullptr);
        RegisterHotkeyFromSettings();
        UpdateAutoCenter();
        // Not right away: at sign-in Windows starts it by itself.
        SetTimer(g_hostWnd, kShellTimer, kShellCheckMs, nullptr);
    }
    SetEvent((HANDLE)ready);

    // Messages, and the taskbar menu's process exiting.
    for (bool running = g_hostWnd != nullptr; running;) {
        DWORD count = g_shellProcess ? 1 : 0;
        DWORD r = MsgWaitForMultipleObjects(count, &g_shellProcess, FALSE, INFINITE, QS_ALLINPUT);
        if (count && r == WAIT_OBJECT_0) {
            CloseHandle(g_shellProcess);
            g_shellProcess = nullptr;
            if (g_hostWnd) {
                SetTimer(g_hostWnd, kShellTimer, kShellCheckMs, nullptr);
            }
            continue;
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (g_shellProcess) {
        CloseHandle(g_shellProcess);
        g_shellProcess = nullptr;
    }
    g_hostWnd = nullptr;
    UnregisterClassW(kHostClass, inst);
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return 0;
}

// The taskbar's "Close window" sends SC_CLOSE with SendNotifyMessage. While
// the taskbar item is armed, the window is centered instead and the close is
// never sent; it reports success, so the taskbar doesn't try another way.
// File Explorer folders opened from the taskbar are explorer's own windows:
// those count too, as long as they're windows a user would center (not the
// taskbar, the desktop, or the mod's own window).
bool CenterInsteadOfClose(HWND h, UINT m, WPARAM w) {
    if (GetTickCount64() > g_armedUntil.load()) {
        return false;
    }
    bool close = (m == WM_SYSCOMMAND && (w & 0xFFF0) == SC_CLOSE) || m == WM_CLOSE;
    DWORD pid = 0;
    if (!close || !GetWindowThreadProcessId(h, &pid)) {
        return false;
    }
    if (pid == GetCurrentProcessId() && (h == g_hostWnd || !IsCenterable(h))) {
        return false;
    }
    Wh_Log(L"Center instead of close: %p", h);
    CenterFromExplorer(h);
    return true;
}

using PostMessageW_t = decltype(&PostMessageW);
PostMessageW_t PostMessageW_Original;
BOOL WINAPI PostMessageW_Hook(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (CenterInsteadOfClose(h, m, w)) {
        return TRUE;
    }
    return PostMessageW_Original(h, m, w, l);
}

using SendNotifyMessageW_t = decltype(&SendNotifyMessageW);
SendNotifyMessageW_t SendNotifyMessageW_Original;
BOOL WINAPI SendNotifyMessageW_Hook(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (CenterInsteadOfClose(h, m, w)) {
        return TRUE;
    }
    return SendNotifyMessageW_Original(h, m, w, l);
}

////////////////////////////////////////////////////////////////////////////////
// explorer.exe: auto-center new windows (setting)
//
// A WinEvent hook on the host thread sees every window being shown. Normal
// app windows (title bar, not maximized or full-screen) are centered on
// their monitor once, a moment after they appear, so the app has placed
// them first. Host thread only.

constexpr UINT_PTR kAutoTimer = kAutoTimerId;
constexpr ULONGLONG kAutoDelayMs = 200;

HWINEVENTHOOK g_showHook;
HWINEVENTHOOK g_destroyHook;
std::vector<HWND> g_autoSeen;  // centered once already
struct AutoPending {
    HWND h;
    ULONGLONG due;
};
std::vector<AutoPending> g_autoPending;

bool IsFullScreen(HWND h) {
    RECT r;
    MONITORINFO mi{sizeof(mi)};
    return GetWindowRect(h, &r) && GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi) &&
           r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top && r.right >= mi.rcMonitor.right &&
           r.bottom >= mi.rcMonitor.bottom;
}

bool IsAutoCenterable(HWND h) {
    if (!IsCenterable(h) || !HasTitleBar(h) || IsIconic(h) || IsZoomed(h) || IsFullScreen(h)) {
        return false;
    }
    if (GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_NOACTIVATE) {
        return false;
    }
    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return !cloaked;
}

void CALLBACK OnWinEvent(HWINEVENTHOOK, DWORD event, HWND h, LONG idObject, LONG idChild, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !h) {
        return;
    }
    auto seen = std::find(g_autoSeen.begin(), g_autoSeen.end(), h);
    if (event == EVENT_OBJECT_DESTROY) {
        if (seen != g_autoSeen.end()) {
            g_autoSeen.erase(seen);
        }
        return;
    }
    if (seen != g_autoSeen.end() || !IsAutoCenterable(h)) {
        return;
    }
    g_autoSeen.push_back(h);
    g_autoPending.push_back({h, GetTickCount64() + kAutoDelayMs});
    SetTimer(g_hostWnd, kAutoTimer, (UINT)kAutoDelayMs, nullptr);
}

void RunAutoCenter() {
    ULONGLONG now = GetTickCount64();
    std::vector<AutoPending> later;
    for (auto& p : g_autoPending) {
        if (p.due > now) {
            later.push_back(p);
        } else if (IsWindow(p.h) && IsAutoCenterable(p.h)) {
            CenterFromExplorer(p.h);
        }
    }
    g_autoPending.swap(later);
    if (g_autoPending.empty()) {
        KillTimer(g_hostWnd, kAutoTimer);
    }
}

void UpdateAutoCenter() {
    bool on = g_autoCenter;
    if (on && !g_showHook) {
        g_showHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, OnWinEvent, 0, 0,
                                     WINEVENT_OUTOFCONTEXT);
        g_destroyHook = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY, nullptr, OnWinEvent, 0,
                                        0, WINEVENT_OUTOFCONTEXT);
    } else if (!on && g_showHook) {
        UnhookWinEvent(g_showHook);
        UnhookWinEvent(g_destroyHook);
        g_showHook = g_destroyHook = nullptr;
        g_autoPending.clear();
        g_autoSeen.clear();
        KillTimer(g_hostWnd, kAutoTimer);
    }
}

void StartHost() {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hostThread = CreateThread(nullptr, 0, HostThread, ready, 0, nullptr);
    if (g_hostThread) {
        WaitForSingleObject(ready, 5000);
    }
    CloseHandle(ready);
}

void StopHost() {
    if (!g_hostThread) {
        return;
    }
    if (g_hostWnd) {
        PostMessageW(g_hostWnd, WM_APP_QUIT, 0, 0);
    }
    WaitForSingleObject(g_hostThread, 5000);
    CloseHandle(g_hostThread);
    g_hostThread = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// ShellExperienceHost.exe: the taskbar menu item
//
// The taskbar button menu (JumpViewUI.dll) keeps one list for its last rows
// for as long as the process lives:
//
//   JumpViewUI.SystemItemListView #SystemItemList    ItemsSource: a vector of
//     SystemItemListViewItem > ... > SystemItemControl > Grid  SystemItemViewModel
//       Grid > TextBlock                               icon (Segoe Fluent Icons)
//       TextBlock #DisplayNameTextBlock                "Close window"
//
// The rows are made again every time the menu opens. "Close window" is found
// by its icon, the same item is added once more at the end, and that second
// row is relabeled "Center window". Picking it does what Close does, except
// explorer is told first, so its close command turns into Center.
//
// XAML diagnostics are used only to find the list once; then they're let go
// (holding them makes XAML keep data for every element it creates).

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = wux::Controls;
using wux::Media::VisualTreeHelper;

constexpr WCHAR kListType[] = L"JumpViewUI.SystemItemListView";
constexpr WCHAR kListName[] = L"SystemItemList";
constexpr WCHAR kNameTextName[] = L"DisplayNameTextBlock";
constexpr WCHAR kCloseGlyph[] = L"\xE711";
constexpr WCHAR kCenterGlyph[] = L"\xE9A6";

struct ListState {
    winrt::weak_ref<wuxc::ListViewBase> list;
    winrt::event_token layoutToken{};
    int64_t itemsSourceToken = 0;
    wux::Interop::IBindableObservableVector vector{nullptr};
    winrt::event_token vectorToken{};
    bool changing = false;
    winrt::event_token unloadedToken{};
    wf::IInspectable pressedHandler{nullptr};
    wf::IInspectable keyHandler{nullptr};
    wf::IInspectable previewKeyHandler{nullptr};
    // Item clicks turned off for this menu (a Store app was centered).
    bool clickBlocked = false;
    // Enter/Space on the row already handled as a Store app.
    bool keyHandled = false;
    // A timer, not a queued callback: it can be stopped before unloading.
    winrt::Windows::System::DispatcherQueueTimer updateTimer{nullptr};
    winrt::event_token updateTick{};

    // The menu now open: its Close item, and how Windows shows that row.
    wf::IInspectable closeItem{nullptr};
    winrt::hstring closeText;
    winrt::hstring closeGlyph;
};

// Touched only from the list's own UI thread.
ListState* g_list;
std::atomic<DWORD> g_listThread{0};
// True while the list is attached. Until then the retry thread keeps trying
// (see "Retry until attached").
std::atomic<bool> g_listAttached;
void WakeRetry();

// UI threads the mod has timers or handlers on, to clean up on unload.
SRWLOCK g_uiThreadsLock = SRWLOCK_INIT;
std::vector<DWORD> g_uiThreads;

void NoteUiThread() {
    DWORD tid = GetCurrentThreadId();
    AcquireSRWLockExclusive(&g_uiThreadsLock);
    if (std::find(g_uiThreads.begin(), g_uiThreads.end(), tid) == g_uiThreads.end()) {
        g_uiThreads.push_back(tid);
    }
    ReleaseSRWLockExclusive(&g_uiThreadsLock);
}

struct RowTexts {
    wuxc::TextBlock icon{nullptr};
    wuxc::TextBlock name{nullptr};
};

void FindRowTexts(wux::DependencyObject const& e, RowTexts& out, int depth = 0) {
    if (depth > 12 || (out.icon && out.name)) {
        return;
    }
    if (auto text = e.try_as<wuxc::TextBlock>()) {
        if (text.Name() == kNameTextName) {
            out.name = text;
        } else if (!out.icon) {
            out.icon = text;
        }
        return;
    }
    int count = VisualTreeHelper::GetChildrenCount(e);
    for (int i = 0; i < count; i++) {
        FindRowTexts(VisualTreeHelper::GetChild(e, i), out, depth + 1);
    }
}

RowTexts GetRowTexts(wuxc::ListViewBase const& list, uint32_t index) {
    RowTexts texts;
    if (auto container = list.ContainerFromIndex(index).try_as<wux::DependencyObject>()) {
        FindRowTexts(container, texts);
    }
    return texts;
}

void SetRowTexts(RowTexts const& row, winrt::hstring const& icon, winrt::hstring const& name) {
    if (row.icon && row.icon.Text() != icon) {
        row.icon.Text(icon);
    }
    if (row.name && row.name.Text() != name) {
        row.name.Text(name);
    }
}

winrt::hstring CenterText(winrt::hstring const& closeText) {
    std::wstring_view close = closeText;
    return close.starts_with(L"Close all") ? L"Center all windows" : L"Center window";
}

// Indexes of the Close item and of our copy of it, or -1.
void FindCloseRows(ListState& st, wuxc::ListViewBase const& list, int* close, int* copy) {
    *close = -1;
    *copy = -1;
    auto items = list.Items();
    uint32_t count = items.Size();
    if (st.closeItem) {
        for (uint32_t i = 0; i < count; i++) {
            if (items.GetAt(i) == st.closeItem) {
                (*close < 0 ? *close : *copy) = (int)i;
            }
        }
        if (*close >= 0) {
            return;
        }
    }

    // New menu contents: the Close row is the one with the close icon, and a
    // later row with the same item is a copy already made.
    st.closeItem = nullptr;
    for (uint32_t i = 0; i < count; i++) {
        auto row = GetRowTexts(list, i);
        if (row.icon && row.icon.Text() == kCloseGlyph) {
            st.closeItem = items.GetAt(i);
            st.closeGlyph = row.icon.Text();
            st.closeText = row.name ? row.name.Text() : winrt::hstring();
            *close = (int)i;
            for (uint32_t j = i + 1; j < count; j++) {
                if (items.GetAt(j) == st.closeItem) {
                    *copy = (int)j;
                }
            }
            return;
        }
    }
}

void UpdateList(ListState& st) {
    auto list = st.list.get();
    if (!list) {
        return;
    }
    auto vector = list.ItemsSource().try_as<wux::Interop::IBindableVector>();
    if (!vector) {
        Wh_Log(L"Menu items can't be changed");
        return;
    }

    int close, copy;
    FindCloseRows(st, list, &close, &copy);
    if (close < 0 && list.Items().Size() > 0 && !list.ContainerFromIndex(0)) {
        // Rows not made yet: make them now to see which one is Close.
        list.UpdateLayout();
        FindCloseRows(st, list, &close, &copy);
    }
    if (close < 0) {
        return;
    }

    st.changing = true;
    if (!g_taskbarItem) {
        if (copy >= 0) {
            vector.RemoveAt(copy);
        }
        st.changing = false;
        return;
    }
    if (copy < 0) {
        vector.Append(st.closeItem);
        copy = (int)list.Items().Size() - 1;
        list.UpdateLayout();
        Wh_Log(L"Center row added (row %d)", copy);
    }
    st.changing = false;

    // Both rows show the same item, so a reused row can carry the other's
    // text: set both.
    SetRowTexts(GetRowTexts(list, close), st.closeGlyph, st.closeText);
    SetRowTexts(GetRowTexts(list, copy), kCenterGlyph, CenterText(st.closeText));
}

// Shortly after the rows change, once they have their text.
void ScheduleUpdate() {
    auto* st = g_list;
    if (!st || !st->updateTimer) {
        return;
    }
    st->updateTimer.Stop();
    st->updateTimer.Start();
}

// True if the element is in our "Center window" row.
bool IsInCenterRow(wux::DependencyObject element) {
    auto* st = g_list;
    auto list = st ? st->list.get() : nullptr;
    if (!list) {
        return false;
    }
    for (int i = 0; element && i < 32; i++) {
        if (auto item = element.try_as<wuxc::Primitives::SelectorItem>()) {
            int close, copy;
            FindCloseRows(*st, list, &close, &copy);
            return copy >= 0 && list.IndexFromContainer(item) == copy;
        }
        element = VisualTreeHelper::GetParent(element);
    }
    return false;
}

void Arm() {
    HWND host = FindWindowW(kHostClass, nullptr);
    if (!host || !PostMessageW(host, WM_APP_ARM, 0, 0)) {
        Wh_Log(L"Couldn't reach explorer (%p, %u)", host, GetLastError());
    }
}

// Store apps: their Close can't be turned into Center (see
// CenterStoreAppWindows), so explorer centers them now by the app name the
// menu's first row shows. True if it did; the row's click must then be
// dropped, or the app would close.
bool CenterStoreApp() {
    auto* st = g_list;
    auto list = st ? st->list.get() : nullptr;
    if (!list) {
        return false;
    }
    int close, copy;
    FindCloseRows(*st, list, &close, &copy);
    if (close <= 0) {
        return false;  // no app row above Close
    }
    auto nameText = GetRowTexts(list, 0).name;
    winrt::hstring name = nameText ? nameText.Text() : winrt::hstring();
    HWND host = FindWindowW(kHostClass, nullptr);
    if (name.empty() || !host) {
        return false;
    }
    // Explorer brings the window up, which also closes the menu.
    DWORD explorer = 0;
    if (GetWindowThreadProcessId(host, &explorer)) {
        AllowSetForegroundWindow(explorer);
    }
    COPYDATASTRUCT data{kCopyCenterStoreApp, (DWORD)((name.size() + 1) * sizeof(WCHAR)), (PVOID)name.c_str()};
    DWORD_PTR centered = 0;
    if (!SendMessageTimeoutW(host, WM_COPYDATA, 0, (LPARAM)&data, SMTO_ABORTIFHUNG, 500, &centered)) {
        Wh_Log(L"Couldn't reach explorer (%u)", GetLastError());
        return false;
    }
    Wh_Log(L"Store app '%s': %s", name.c_str(), centered == 1 ? L"centered" : L"not one");
    return centered == 1;
}

// The rows open what they show when clicked (ItemClick); turned back on when
// the menu gets new rows.
void BlockRowClicks() {
    auto* st = g_list;
    auto list = st ? st->list.get() : nullptr;
    if (list && list.IsItemClickEnabled()) {
        list.IsItemClickEnabled(false);
        st->clickBlocked = true;
    }
}

void UnblockRowClicks(ListState& st) {
    if (st.clickBlocked) {
        st.clickBlocked = false;
        if (auto list = st.list.get()) {
            list.IsItemClickEnabled(true);
        }
    }
}

void OnListPointerPressed(wf::IInspectable const&, wux::Input::PointerRoutedEventArgs const& args) {
    try {
        if (IsInCenterRow(args.OriginalSource().try_as<wux::DependencyObject>())) {
            // The click happens on release, after this.
            if (CenterStoreApp()) {
                BlockRowClicks();
            } else {
                Arm();
            }
        }
    } catch (...) {
    }
}

bool IsActivateKey(wux::Input::KeyRoutedEventArgs const& args) {
    auto key = args.Key();
    return key == winrt::Windows::System::VirtualKey::Enter || key == winrt::Windows::System::VirtualKey::Space;
}

// Before the row sees the key: a Store app centered here never gets Close.
void OnListPreviewKeyDown(wf::IInspectable const&, wux::Input::KeyRoutedEventArgs const& args) {
    try {
        if (IsActivateKey(args) && IsInCenterRow(args.OriginalSource().try_as<wux::DependencyObject>()) &&
            CenterStoreApp()) {
            args.Handled(true);
            if (auto* st = g_list) {
                st->keyHandled = true;
            }
        }
    } catch (...) {
    }
}

void OnListKeyDown(wf::IInspectable const&, wux::Input::KeyRoutedEventArgs const& args) {
    try {
        if (auto* st = g_list; st && st->keyHandled) {
            st->keyHandled = false;
            return;
        }
        if (IsActivateKey(args) && IsInCenterRow(args.OriginalSource().try_as<wux::DependencyObject>())) {
            Arm();
        }
    } catch (...) {
    }
}

// Updates when Windows changes the menu's items.
void WatchItems() {
    auto* st = g_list;
    auto list = st ? st->list.get() : nullptr;
    if (!list) {
        return;
    }
    auto vector = list.ItemsSource().try_as<wux::Interop::IBindableObservableVector>();
    if (vector == st->vector) {
        return;
    }
    if (st->vector) {
        st->vector.VectorChanged(st->vectorToken);
    }
    st->vector = vector;
    if (vector) {
        st->vectorToken = vector.VectorChanged([](auto&&, wf::IInspectable const& e) {
            auto* st = g_list;
            if (st && !st->changing) {
                ScheduleUpdate();
            }
        });
    }
}

void DetachList(ListState& st) {
    if (st.updateTimer) {
        st.updateTimer.Stop();
        st.updateTimer.Tick(st.updateTick);
        st.updateTimer = nullptr;
    }
    if (st.vector) {
        st.vector.VectorChanged(st.vectorToken);
        st.vector = nullptr;
    }
    auto list = st.list.get();
    if (!list) {
        return;
    }
    list.LayoutUpdated(st.layoutToken);
    list.UnregisterPropertyChangedCallback(wuxc::ItemsControl::ItemsSourceProperty(), st.itemsSourceToken);
    list.Unloaded(st.unloadedToken);
    list.RemoveHandler(wux::UIElement::PointerPressedEvent(), st.pressedHandler);
    list.RemoveHandler(wux::UIElement::KeyDownEvent(), st.keyHandler);
    list.RemoveHandler(wux::UIElement::PreviewKeyDownEvent(), st.previewKeyHandler);
    UnblockRowClicks(st);

    // Leave the menu as Windows made it.
    int close, copy;
    FindCloseRows(st, list, &close, &copy);
    if (copy >= 0) {
        if (auto vector = list.ItemsSource().try_as<wux::Interop::IBindableVector>()) {
            vector.RemoveAt(copy);
        }
    }
    if (close >= 0) {
        SetRowTexts(GetRowTexts(list, close), st.closeGlyph, st.closeText);
    }
    st.list = nullptr;
    g_listAttached = false;
}

void AttachList(wuxc::ListViewBase const& list) {
    if (!g_list) {
        g_list = new ListState();
    }
    auto& st = *g_list;
    if (st.list.get() == list) {
        return;
    }
    DetachList(st);
    g_listThread = GetCurrentThreadId();
    NoteUiThread();

    st.updateTimer = winrt::Windows::System::DispatcherQueue::GetForCurrentThread().CreateTimer();
    st.updateTimer.IsRepeating(false);
    st.updateTimer.Interval(std::chrono::milliseconds{30});
    st.updateTick = st.updateTimer.Tick([](auto&&, auto&&) {
        if (auto* st = g_list) {
            try {
                UpdateList(*st);
            } catch (...) {
                Wh_Log(L"Update error %08X", (unsigned)winrt::to_hresult());
            }
        }
    });

    st.list = winrt::make_weak(list);
    // The rows are remade when the menu opens: the items change, then the
    // list is laid out. (The list doesn't virtualize, so there are no
    // ContainerContentChanging events.)
    st.layoutToken = list.LayoutUpdated([](auto&&, auto&&) { ScheduleUpdate(); });
    // The menu sizes itself to the list right after getting its rows, so the
    // row is added right away, not later.
    st.itemsSourceToken = list.RegisterPropertyChangedCallback(
        wuxc::ItemsControl::ItemsSourceProperty(), [](auto&&, auto&&) {
            WatchItems();
            if (auto* st = g_list) {
                try {
                    UnblockRowClicks(*st);  // a new menu
                    UpdateList(*st);
                } catch (...) {
                    Wh_Log(L"Update error %08X", (unsigned)winrt::to_hresult());
                }
            }
        });
    WatchItems();
    st.unloadedToken = list.Unloaded([](auto&&, auto&&) {
        Wh_Log(L"Taskbar menu list unloaded");
        g_listAttached = false;
        WakeRetry();
    });
    // handledEventsToo: the rows handle these themselves.
    st.pressedHandler = winrt::box_value(wux::Input::PointerEventHandler(&OnListPointerPressed));
    st.keyHandler = winrt::box_value(wux::Input::KeyEventHandler(&OnListKeyDown));
    st.previewKeyHandler = winrt::box_value(wux::Input::KeyEventHandler(&OnListPreviewKeyDown));
    list.AddHandler(wux::UIElement::PointerPressedEvent(), st.pressedHandler, true);
    list.AddHandler(wux::UIElement::KeyDownEvent(), st.keyHandler, true);
    list.AddHandler(wux::UIElement::PreviewKeyDownEvent(), st.previewKeyHandler, true);
    g_listAttached = true;
    Wh_Log(L"Attached to the taskbar menu (item clicks %d, selection mode %d)", list.IsItemClickEnabled(),
           (int)list.SelectionMode());
    ScheduleUpdate();
}

void UninitListThread() {
    auto* st = g_list;
    if (!st) {
        return;
    }
    g_list = nullptr;
    try {
        DetachList(*st);
    } catch (...) {
        Wh_Log(L"Detach error %08X", (unsigned)winrt::to_hresult());
    }
    delete st;
}

////////////////////////////////////////////////////////////////////////////////
// XAML diagnostics (TAP), as in Sound Icon Cycler / Notification Center Styler

// The XAML composition diagnostics corrupt the heap when several UI threads
// add visuals at once. They are skipped when
// HKLM\Software\Microsoft\XAML\Debug\DisableCompositionDiag is 1, which is
// read once from inside AdviseVisualTreeChange, so that read is answered 1.
thread_local bool g_reportCompositionDiagAsDisabled;

// Implemented by XamlDiagnostics but not in xamlom.h. UnregisterInstance
// drops the reference the diagnostics keep to a reported element.
constexpr GUID IID_IXamlDiagnosticsTestHooks = {
    0x735941a2, 0x3ee3, 0x495a, {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetDispatcherQueueForObject(InstanceHandle handle,
                                                                     void** dispatcherQueue) = 0;
};

void RequestDiagnostics(bool on);

// Reported elements, handed back to the diagnostics later, from the
// dispatcher (not inside XAML's own tree walk).
struct ReleaseTimer {
    winrt::Windows::System::DispatcherQueueTimer timer{nullptr};
};
thread_local std::vector<InstanceHandle>* t_pendingRelease;
thread_local ReleaseTimer* t_releaseTimer;

// Diagnostics connections made so far (1 = the first).
std::atomic<int> g_connections;

class VisualTreeWatcher
    : public winrt::implements<VisualTreeWatcher, IVisualTreeServiceCallback2, winrt::non_agile> {
   public:
    VisualTreeWatcher(winrt::com_ptr<IUnknown> site)
        : m_diag(site.as<IXamlDiagnostics>()), m_connection(++g_connections) {
        m_diag->QueryInterface(IID_IXamlDiagnosticsTestHooks, m_hooks.put_void());
    }

    HRESULT Advise() { return m_diag.as<IVisualTreeService3>()->AdviseVisualTreeChange(this); }
    HRESULT Unadvise() { return m_diag.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this); }

    void ReleaseElement(InstanceHandle handle) {
        if (m_hooks) {
            m_hooks->UnregisterInstance(handle);
        }
    }

   private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation, VisualElement element,
                                                 VisualMutationType mutationType) override;

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept override {
        return S_OK;
    }

    winrt::com_ptr<IXamlDiagnostics> m_diag;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_hooks;
    int m_connection;
};

[[clang::no_destroy]] winrt::com_ptr<VisualTreeWatcher> g_watcher;
SRWLOCK g_watcherLock = SRWLOCK_INIT;

winrt::com_ptr<VisualTreeWatcher> GetWatcher() {
    AcquireSRWLockShared(&g_watcherLock);
    auto watcher = g_watcher;
    ReleaseSRWLockShared(&g_watcherLock);
    return watcher;
}

winrt::com_ptr<VisualTreeWatcher> ExchangeWatcher(winrt::com_ptr<VisualTreeWatcher> watcher) {
    AcquireSRWLockExclusive(&g_watcherLock);
    std::swap(g_watcher, watcher);
    ReleaseSRWLockExclusive(&g_watcherLock);
    return watcher;
}

void DrainReleases() {
    if (!t_pendingRelease || t_pendingRelease->empty()) {
        return;
    }
    auto pending = std::move(*t_pendingRelease);
    t_pendingRelease->clear();
    auto watcher = GetWatcher();
    if (!watcher) {
        return;
    }
    std::sort(pending.begin(), pending.end());
    pending.erase(std::unique(pending.begin(), pending.end()), pending.end());
    for (auto handle : pending) {
        watcher->ReleaseElement(handle);
    }
}

void QueueRelease(InstanceHandle handle) {
    if (!handle) {
        return;
    }
    if (!t_pendingRelease) {
        t_pendingRelease = new std::vector<InstanceHandle>();
        NoteUiThread();
    }
    t_pendingRelease->push_back(handle);
    try {
        if (!t_releaseTimer) {
            auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue) {
                return;
            }
            t_releaseTimer = new ReleaseTimer{queue.CreateTimer()};
            t_releaseTimer->timer.IsRepeating(false);
            t_releaseTimer->timer.Interval(std::chrono::milliseconds{250});
            t_releaseTimer->timer.Tick([](auto&&, auto&&) { DrainReleases(); });
        }
        t_releaseTimer->timer.Stop();
        t_releaseTimer->timer.Start();
    } catch (...) {
    }
}

HRESULT VisualTreeWatcher::OnVisualTreeChange(ParentChildRelation relation, VisualElement element,
                                              VisualMutationType mutationType) {
#ifdef WH_TEST
    // Test builds: act like a connection made too early, which never reports
    // the list.
    if (g_testBlindFirst && m_connection == 1) {
        return S_OK;
    }
#endif
    QueueRelease(element.Handle);
    if (mutationType != Add) {
        return S_OK;
    }
    QueueRelease(relation.Parent);

    if (element.Type && wcscmp(element.Type, kListType) == 0) {
        try {
            wf::IInspectable obj;
            winrt::check_hresult(m_diag->GetIInspectableFromHandle(
                element.Handle, reinterpret_cast<::IInspectable**>(winrt::put_abi(obj))));
            auto list = obj.as<wuxc::ListViewBase>();
            if (list.Name() == kListName) {
                AttachList(list);
                RequestDiagnostics(false);
            }
        } catch (...) {
            Wh_Log(L"Error %08X", (unsigned)winrt::to_hresult());
        }
    }
    // Returning an error stops further reports.
    return S_OK;
}

// Turning reports on or off waits on the UI thread and is asked for from it,
// so it's done on a thread of its own, one request after another.
SRWLOCK g_diagLock = SRWLOCK_INIT;
HANDLE g_diagThread;
std::atomic<bool> g_diagAdvised;
bool g_unloading;
[[clang::no_destroy]] winrt::com_ptr<IUnknown> g_tapSite;
std::atomic<bool> g_tapInjected;
// When the diagnostics were last asked for (GetTickCount64).
std::atomic<ULONGLONG> g_injectedAt;

struct DiagRequest {
    bool on;
    HANDLE previous;
};

DWORD WINAPI DiagThread(LPVOID param) {
    auto* request = (DiagRequest*)param;
    bool on = request->on;
    if (request->previous) {
        WaitForSingleObject(request->previous, INFINITE);
        CloseHandle(request->previous);
    }
    delete request;

    // Off lets go of the diagnostics whatever state they're in, so the next
    // FindJumpList starts over. A failed on is left to the retry thread.
    auto watcher = GetWatcher();
    HRESULT hr = S_OK;
    if (on) {
        if (!watcher || g_diagAdvised) {
            return 0;
        }
        g_diagAdvised = true;
        g_reportCompositionDiagAsDisabled = true;
        hr = watcher->Advise();
        g_reportCompositionDiagAsDisabled = false;
        if (FAILED(hr)) {
            g_diagAdvised = false;
        }
    } else {
        if (watcher && g_diagAdvised) {
            hr = watcher->Unadvise();
        }
        g_diagAdvised = false;
        // Whatever is still queued is handed back once its thread runs its
        // timer; then let go of it all.
        ExchangeWatcher(nullptr);
        g_tapSite = nullptr;
        g_tapInjected = false;
    }
    Wh_Log(L"Diagnostics %s: %08X", on ? L"on" : L"off", (unsigned)hr);
    return 0;
}

void RequestDiagnostics(bool on) {
    AcquireSRWLockExclusive(&g_diagLock);
    if (!g_unloading) {
        auto* request = new DiagRequest{on, g_diagThread};
        HANDLE thread = CreateThread(nullptr, 0, DiagThread, request, 0, nullptr);
        if (thread) {
            g_diagThread = thread;
        } else {
            delete request;
        }
    }
    ReleaseSRWLockExclusive(&g_diagLock);
}

HMODULE ThisModule();

// {3C7A9E51-2B6D-4F08-A1C4-9E5D2F7B0CE0}
constexpr CLSID CLSID_CenterTAP = {
    0x3c7a9e51, 0x2b6d, 0x4f08, {0xa1, 0xc4, 0x9e, 0x5d, 0x2f, 0x7b, 0x0c, 0xe0}};

class CenterTAP : public winrt::implements<CenterTAP, IObjectWithSite, winrt::non_agile> {
   public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* site) override try {
        winrt::com_ptr<IUnknown> s;
        s.copy_from(site);
        g_tapSite = s;
        if (s) {
            // Undo the module reference InitializeXamlDiagnosticsEx took.
            FreeLibrary(ThisModule());
            if (!GetWatcher()) {
                ExchangeWatcher(winrt::make_self<VisualTreeWatcher>(s));
                RequestDiagnostics(true);
            }
        }
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** ppv) noexcept override {
        if (!g_tapSite) {
            *ppv = nullptr;
            return E_FAIL;
        }
        return g_tapSite.as(riid, ppv);
    }
};

template <class T>
struct SimpleFactory : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID riid, void** ppv) override try {
        *ppv = nullptr;
        if (outer) {
            return CLASS_E_NOAGGREGATION;
        }
        return winrt::make<T>().as(riid, ppv);
    } catch (...) {
        return winrt::to_hresult();
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override { return S_OK; }
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport) STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try {
    if (rclsid == CLSID_CenterTAP) {
        *ppv = nullptr;
        return winrt::make<SimpleFactory<CenterTAP>>().as(riid, ppv);
    }
    return CLASS_E_CLASSNOTAVAILABLE;
} catch (...) {
    return winrt::to_hresult();
}

__declspec(dllexport) STDAPI DllCanUnloadNow() {
    return winrt::get_module_lock() ? S_FALSE : S_OK;
}

#pragma clang diagnostic pop

HRESULT InjectTAP() noexcept {
    WCHAR location[MAX_PATH];
    switch (GetModuleFileNameW(ThisModule(), location, ARRAYSIZE(location))) {
        case 0:
        case ARRAYSIZE(location):
            return HRESULT_FROM_WIN32(GetLastError());
    }
    HMODULE wux = LoadLibraryExW(L"Windows.UI.Xaml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto ixde = wux ? (decltype(&InitializeXamlDiagnosticsEx))GetProcAddress(wux, "InitializeXamlDiagnosticsEx")
                    : nullptr;
    if (!ixde) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT hr = E_FAIL;
    for (int i = 0; i < 10000; i++) {
        WCHAR name[64];
        wsprintfW(name, L"VisualDiagConnection%d", i + 1);
        hr = ixde(name, GetCurrentProcessId(), L"", location, CLSID_CenterTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) {
            break;
        }
    }
    return hr;
}

// Connects to the diagnostics to look for the list, unless already looking.
// Retry thread only.
void FindJumpList() {
    if (g_unloading || !g_taskbarItem || g_tapInjected.exchange(true)) {
        return;
    }
    g_injectedAt = GetTickCount64();
    HRESULT hr;
#ifdef WH_TEST
    if (g_testFailInjects > 0) {
        g_testFailInjects--;
        hr = E_FAIL;
    } else
#endif
    hr = InjectTAP();
    Wh_Log(L"InjectTAP: %08X", (unsigned)hr);
    if (FAILED(hr)) {
        g_tapInjected = false;
    }
}

UINT g_runOnThreadMsg;

BOOL CALLBACK FirstThreadWindow(HWND h, LPARAM p) {
    *(HWND*)p = h;
    return FALSE;
}

LRESULT CALLBACK RunOnThreadHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION) {
        auto* cwp = (const CWPSTRUCT*)l;
        if (cwp->message == g_runOnThreadMsg && g_runOnThreadMsg) {
            ((void (*)())cwp->lParam)();
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

// Runs proc on a UI thread of this process and waits for it.
void RunOnThread(DWORD tid, void (*proc)()) {
    HWND hWnd = nullptr;
    if (tid) {
        EnumThreadWindows(tid, FirstThreadWindow, (LPARAM)&hWnd);
    }
    if (!hWnd) {
        return;
    }
    if (!g_runOnThreadMsg) {
        g_runOnThreadMsg = RegisterWindowMessageW(L"CenterAllWindows_RunOnThread");
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunOnThreadHook, nullptr, tid);
    if (hook) {
        SendMessageW(hWnd, g_runOnThreadMsg, 0, (LPARAM)proc);
        UnhookWindowsHookEx(hook);
    }
}

void RunOnListThread(void (*proc)()) {
    if (DWORD tid = g_listThread) {
        RunOnThread(tid, proc);
    }
}

// XAML isn't ready yet here; the retry thread looks once it settles.
void OnShellWindowCreated(LPCWSTR className) {
    if (((ULONG_PTR)className & ~(ULONG_PTR)0xFFFF) != 0 &&
        _wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0 && !g_listAttached) {
        WakeRetry();
    }
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND,
                                           HMENU, HINSTANCE, PVOID, DWORD);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style,
                                    int x, int y, int w, int h, HWND parent, HMENU menu,
                                    HINSTANCE inst, PVOID param, DWORD band) {
    HWND hWnd = CreateWindowInBand_Original(exStyle, className, windowName, style, x, y, w, h, parent,
                                            menu, inst, param, band);
    if (hWnd) {
        OnShellWindowCreated(className);
    }
    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND,
                                             HMENU, HINSTANCE, PVOID, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style,
                                      int x, int y, int w, int h, HWND parent, HMENU menu,
                                      HINSTANCE inst, PVOID param, DWORD band, DWORD typeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(exStyle, className, windowName, style, x, y, w, h,
                                              parent, menu, inst, param, band, typeFlags);
    if (hWnd) {
        OnShellWindowCreated(className);
    }
    return hWnd;
}

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY key, LPCWSTR sub, DWORD options, REGSAM sam, PHKEY result) {
    LSTATUS r = RegOpenKeyExW_Original(key, sub, options, sam, result);
    if (r == ERROR_SUCCESS || !g_reportCompositionDiagAsDisabled || key != HKEY_LOCAL_MACHINE || !sub ||
        _wcsicmp(sub, L"Software\\Microsoft\\XAML\\Debug") != 0) {
        return r;
    }
    // The key usually doesn't exist; hand out one that does so the value is
    // queried.
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft", options, sam, result);
}

using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;
LSTATUS WINAPI RegQueryValueExW_Hook(HKEY key, LPCWSTR name, LPDWORD reserved, LPDWORD type, LPBYTE data,
                                     LPDWORD size) {
    if (!g_reportCompositionDiagAsDisabled || !name || _wcsicmp(name, L"DisableCompositionDiag") != 0) {
        return RegQueryValueExW_Original(key, name, reserved, type, data, size);
    }
    if (type) {
        *type = REG_DWORD;
    }
    if (data && (!size || *size < sizeof(DWORD))) {
        if (size) {
            *size = sizeof(DWORD);
        }
        return ERROR_MORE_DATA;
    }
    if (data) {
        *(DWORD*)data = 1;
    }
    if (size) {
        *size = sizeof(DWORD);
    }
    return ERROR_SUCCESS;
}

void HookShell() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (void* p = (void*)GetProcAddress(user32, "CreateWindowInBand")) {
        Wh_SetFunctionHook(p, (void*)CreateWindowInBand_Hook, (void**)&CreateWindowInBand_Original);
    }
    if (void* p = (void*)GetProcAddress(user32, "CreateWindowInBandEx")) {
        Wh_SetFunctionHook(p, (void*)CreateWindowInBandEx_Hook, (void**)&CreateWindowInBandEx_Original);
    }
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    if (void* p = (void*)GetProcAddress(kernelBase, "RegOpenKeyExW")) {
        Wh_SetFunctionHook(p, (void*)RegOpenKeyExW_Hook, (void**)&RegOpenKeyExW_Original);
    }
    if (void* p = (void*)GetProcAddress(kernelBase, "RegQueryValueExW")) {
        Wh_SetFunctionHook(p, (void*)RegQueryValueExW_Hook, (void**)&RegQueryValueExW_Original);
    }
}

// FindWindowEx, not EnumWindows: shell windows sit in z-order bands, which
// EnumWindows can skip.
bool ShellHasCoreWindow() {
    DWORD self = GetCurrentProcessId();
    for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, L"Windows.UI.Core.CoreWindow", nullptr));) {
        DWORD pid = 0;
        if (GetWindowThreadProcessId(h, &pid) && pid == self) {
            return true;
        }
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////
// Retry until attached (ShellExperienceHost)
//
// A ShellExperienceHost started at sign-in, or again later, loads the mod
// while its windows are still being built. Diagnostics connected then can
// stay blind to the list for good, so the taskbar item was missing until the
// mod was turned off and on. This thread keeps at it instead:
// - connects once a CoreWindow exists and the process has settled;
// - starts over if a connection fails or never comes up;
// - starts over if a shell window shows and the list still isn't found (a new
//   connection walks the whole finished tree).
// Once attached it only sleeps; it wakes again if the list goes away. The
// process is frozen while no popup is open, and this thread with it.

constexpr ULONGLONG kSettleMs = 5000;          // after the process starts
constexpr ULONGLONG kConnectTimeoutMs = 5000;  // no working connection by then
constexpr ULONGLONG kShownGraceMs = 2500;      // shown, list not found by then
constexpr DWORD kPollMinMs = 1000;
constexpr DWORD kPollMaxMs = 30000;
constexpr DWORD kRestartGapMaxMs = 5 * 60 * 1000;

HANDLE g_retryThread;
HANDLE g_retryStop;
HANDLE g_retryWake;
std::atomic<ULONGLONG> g_shownAt;  // a CoreWindow last shown
// For modstate / logs: connection attempts and restarts.
std::atomic<int> g_connects;
std::atomic<int> g_restarts;

void WakeRetry() {
    if (HANDLE wake = g_retryWake) {
        SetEvent(wake);
    }
}

ULONGLONG ProcessAgeMs() {
    FILETIME created, exited, kernel, user, now;
    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user)) {
        return ~0ull;
    }
    GetSystemTimeAsFileTime(&now);
    ULARGE_INTEGER c{{created.dwLowDateTime, created.dwHighDateTime}};
    ULARGE_INTEGER n{{now.dwLowDateTime, now.dwHighDateTime}};
    return n.QuadPart > c.QuadPart ? (n.QuadPart - c.QuadPart) / 10000 : 0;
}

void CALLBACK OnShowEvent(HWINEVENTHOOK, DWORD, HWND h, LONG idObject, LONG idChild, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !h || g_listAttached || !g_taskbarItem) {
        return;
    }
    WCHAR cls[64];
    if (GetClassNameW(h, cls, ARRAYSIZE(cls)) && _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        g_shownAt = GetTickCount64();
        WakeRetry();
    }
}

struct RetryState {
    DWORD poll = kPollMinMs;
    ULONGLONG lastRestart = 0;
    DWORD restartGap = 0;
};

// One look. Returns how long to wait before the next (INFINITE: until woken).
DWORD CheckAttached(RetryState& rs) {
    if (g_unloading || !g_taskbarItem || g_listAttached) {
        rs.poll = kPollMinMs;
        if (g_listAttached) {
            rs.restartGap = 0;
        }
        return INFINITE;
    }
    ULONGLONG now = GetTickCount64();
    auto backoff = [&] {
        DWORD wait = rs.poll;
        rs.poll = std::min<DWORD>(rs.poll * 2, kPollMaxMs);
        return wait;
    };

    if (!g_tapInjected) {
        if (!GetModuleHandleW(L"Windows.UI.Xaml.dll") || !ShellHasCoreWindow()) {
            return backoff();  // not built yet
        }
        ULONGLONG age = ProcessAgeMs();
        if (age < kSettleMs) {
            return (DWORD)(kSettleMs - age);
        }
        g_connects++;
        FindJumpList();
        return g_tapInjected ? (DWORD)kConnectTimeoutMs : backoff();
    }

    // Connected, or asked to be: is it working?
    ULONGLONG since = now - g_injectedAt;
    bool noConnection = !g_diagAdvised && since >= kConnectTimeoutMs;
    ULONGLONG shown = g_shownAt;
    bool blind = g_diagAdvised && shown > g_injectedAt && now - shown >= kShownGraceMs;
    if (!noConnection && !blind) {
        if (!g_diagAdvised) {
            return (DWORD)(kConnectTimeoutMs - since);
        }
        if (shown > g_injectedAt) {
            return (DWORD)(kShownGraceMs - (now - shown));
        }
        return INFINITE;  // waiting for a menu to show
    }
    // Other shell popups (notifications, calendar) show too, maybe before any
    // taskbar menu has made the list: space restarts out, more each time.
    if (now - rs.lastRestart < rs.restartGap) {
        return (DWORD)(rs.restartGap - (now - rs.lastRestart));
    }
    rs.lastRestart = now;
    rs.restartGap = std::min<DWORD>(std::max<DWORD>(rs.restartGap * 2, 3000), kRestartGapMaxMs);
    g_restarts++;
    Wh_Log(L"Not attached (%s), starting over", noConnection ? L"no connection" : L"list not reported");
    RequestDiagnostics(false);
    return 500;
}

DWORD WINAPI RetryThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // message queue for the hooks
    DWORD self = GetCurrentProcessId();
    HWINEVENTHOOK show = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, OnShowEvent, self,
                                         0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK uncloak = SetWinEventHook(EVENT_OBJECT_UNCLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
                                            OnShowEvent, self, 0, WINEVENT_OUTOFCONTEXT);

    RetryState rs;
    ULONGLONG due = 0;  // next look; ~0 = only when woken
    HANDLE events[] = {g_retryStop, g_retryWake};
    for (;;) {
        ULONGLONG now = GetTickCount64();
        DWORD wait = due == ~0ull ? INFINITE : due > now ? (DWORD)(due - now) : 0;
        DWORD r = MsgWaitForMultipleObjects(2, events, FALSE, wait, QS_ALLINPUT);
        if (r == WAIT_OBJECT_0 || r == WAIT_FAILED) {
            break;
        }
        if (r == WAIT_OBJECT_0 + 2) {
            // Hook events; one that matters wakes this thread.
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                DispatchMessageW(&msg);
            }
            continue;
        }
        if (r == WAIT_OBJECT_0 + 1) {
            rs.poll = kPollMinMs;  // something changed: look soon
        }
        DWORD next;
        try {
            next = CheckAttached(rs);
        } catch (...) {
            next = kPollMaxMs;
        }
        due = next == INFINITE ? ~0ull : GetTickCount64() + next;
    }

    if (show) {
        UnhookWinEvent(show);
    }
    if (uncloak) {
        UnhookWinEvent(uncloak);
    }
    return 0;
}

void StartRetryThread() {
    g_retryStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_retryWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_retryStop && g_retryWake) {
        g_retryThread = CreateThread(nullptr, 0, RetryThread, nullptr, 0, nullptr);
    }
}

void StopRetryThread() {
    if (g_retryStop) {
        SetEvent(g_retryStop);
    }
    if (g_retryThread) {
        WaitForSingleObject(g_retryThread, INFINITE);
        CloseHandle(g_retryThread);
        g_retryThread = nullptr;
    }
}

void CloseRetryEvents() {
    HANDLE wake = g_retryWake;
    g_retryWake = nullptr;
    if (wake) {
        CloseHandle(wake);
    }
    if (g_retryStop) {
        CloseHandle(g_retryStop);
        g_retryStop = nullptr;
    }
}

void UninitShell() {
    StopRetryThread();
    AcquireSRWLockExclusive(&g_diagLock);
    g_unloading = true;
    HANDLE thread = g_diagThread;
    g_diagThread = nullptr;
    ReleaseSRWLockExclusive(&g_diagLock);
    if (thread) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
    if (auto watcher = GetWatcher(); watcher && g_diagAdvised) {
        watcher->Unadvise();
        g_diagAdvised = false;
    }
    AcquireSRWLockShared(&g_uiThreadsLock);
    auto threads = g_uiThreads;
    ReleaseSRWLockShared(&g_uiThreadsLock);
    for (DWORD tid : threads) {
        RunOnThread(tid, [] {
            if (g_listThread == GetCurrentThreadId()) {
                UninitListThread();
            }
            DrainReleases();
            if (t_releaseTimer) {
                t_releaseTimer->timer.Stop();
                delete t_releaseTimer;
                t_releaseTimer = nullptr;
            }
        });
    }
    ExchangeWatcher(nullptr);
    g_tapSite = nullptr;
    CloseRetryEvents();
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk entry points

BOOL Wh_ModInit() {
    WCHAR exe[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    PCWSTR name = len ? wcsrchr(exe, L'\\') : nullptr;
    name = name ? name + 1 : L"";
    if (_wcsicmp(name, L"explorer.exe") == 0) {
        g_role = Role::Explorer;
    } else if (_wcsicmp(name, L"ShellExperienceHost.exe") == 0) {
        g_role = Role::Shell;
    }

    g_taskbarItem = Wh_GetIntSetting(L"taskbar") != 0;
    g_autoCenter = Wh_GetIntSetting(L"autoCenter") != 0;

    // Let explorer's center request through to this process's windows, even
    // when this process runs elevated.
    g_centerMsg = RegisterWindowMessageW(L"CenterAllWindows_Center");
    if (g_centerMsg) {
        ChangeWindowMessageFilter(g_centerMsg, MSGFLT_ADD);
    }

    Wh_SetFunctionHook((void*)DefWindowProcW, (void*)DefWindowProcW_Hook, (void**)&DefWindowProcW_Original);
    Wh_SetFunctionHook((void*)DefWindowProcA, (void*)DefWindowProcA_Hook, (void**)&DefWindowProcA_Original);
    Wh_SetFunctionHook((void*)DefDlgProcW, (void*)DefDlgProcW_Hook, (void**)&DefDlgProcW_Original);
    Wh_SetFunctionHook((void*)DefDlgProcA, (void*)DefDlgProcA_Hook, (void**)&DefDlgProcA_Original);
    Wh_SetFunctionHook((void*)TrackPopupMenuEx, (void*)TrackPopupMenuEx_Hook, (void**)&TrackPopupMenuEx_Original);
    Wh_SetFunctionHook((void*)TrackPopupMenu, (void*)TrackPopupMenu_Hook, (void**)&TrackPopupMenu_Original);

    if (g_role == Role::Explorer) {
        Wh_SetFunctionHook((void*)SendNotifyMessageW, (void*)SendNotifyMessageW_Hook,
                           (void**)&SendNotifyMessageW_Original);
        Wh_SetFunctionHook((void*)PostMessageW, (void*)PostMessageW_Hook, (void**)&PostMessageW_Original);
    } else if (g_role == Role::Shell) {
        HookShell();
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_role == Role::Explorer) {
        StartHost();
    } else if (g_role == Role::Shell) {
        // Looks right away if the process has been running a while (the mod
        // was just turned on), else once it settles; then until attached.
        StartRetryThread();
    }
}

void Wh_ModBeforeUninit() {}

void Wh_ModUninit() {
    if (g_role == Role::Explorer) {
        StopHost();
    } else if (g_role == Role::Shell) {
        UninitShell();
    }
}

void Wh_ModSettingsChanged() {
    g_taskbarItem = Wh_GetIntSetting(L"taskbar") != 0;
    g_autoCenter = Wh_GetIntSetting(L"autoCenter") != 0;
    if (g_role == Role::Explorer && g_hostWnd) {
        PostMessageW(g_hostWnd, WM_APP_SETTINGS, 0, 0);
    } else if (g_role == Role::Shell) {
        if (g_taskbarItem && !g_listAttached) {
            WakeRetry();
        }
        // Adds or removes the row; the next opening would too.
        RunOnListThread([] { ScheduleUpdate(); });
    }
}
