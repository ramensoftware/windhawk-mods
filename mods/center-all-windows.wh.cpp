// ==WindhawkMod==
// @id              center-all-windows
// @name            Center Window Menu Item
// @description     Adds "Center" to title-bar and taskbar menus, a hotkey, and optional auto-centering
// @version         1.8.4
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @license         GPL-3.0-only
// @include         *
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -ldwmapi
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// The taskbar menu code (taskbar.dll symbols, the windows of a task item or
// group, finding the jump list's list) is based on the "Taskbar Jump List
// Volume Control" mod by Ara, itself partly based on m417z's "Taskbar Volume
// Control Per-App" mod.

// ==WindhawkModReadme==
/*
Center a window on its screen:

- Right-click its title bar → **Center**
- Right-click its taskbar button → **Center window** (**Center all windows**
  for a group)
- **Ctrl+Alt+C** centers the window in front
- **Auto-center** (off by default) centers new windows as they open

Works on admin windows (Task Manager, admin terminals), dialogs and Store apps
like Settings.

Auto-center does what Center New Windows and Window Centralizer do: turn on
only one of them.

Windows sends AltGr as Ctrl+Alt, so the Ctrl+Alt+C hotkey also catches AltGr+C.
If AltGr+C types a character on your keyboard layout (ć on Polish, & on Czech
or Hungarian), choose another hotkey in the settings or leave it empty.

The first taskbar menu after the mod is turned on (or after Windows restarts
the process that shows the menus) has no Center row; the next ones have it.

Tested on Windows 11 24H2 (26100) and build 26300. The taskbar item needs the
Windows 11 taskbar.

![Center in the title-bar menu and the taskbar menu](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/center-all-windows-assets/center-menus.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: Ctrl+Alt+C
  $name: Hotkey
  $description: Centers the window in front. A letter or digit with Ctrl, Alt or Win, plus Shift if you like (Ctrl+Alt+C). F1-F24 alone or with any of them (F9), but not F12 alone. The key does nothing else while the mod is on, and Ctrl+Alt also catches AltGr. Empty for none
- taskbar: true
  $name: Taskbar menu item
- autoCenter: false
  $name: Auto-center new windows
  $description: Centers each new window (not dialogs) on the screen it opens on
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <dwmapi.h>

#include <algorithm>
#include <atomic>
#include <string>
#include <unordered_set>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

// Every process: the title-bar menu item, and centering on request.
// explorer.exe: the hotkey, auto-center, and the taskbar menu's windows.
// ShellExperienceHost.exe: the taskbar menu row.

constexpr UINT kCenterCmd = 0xCE0;
// Marks the menu items the mod adds (MENUITEMINFO::dwItemData).
constexpr ULONG_PTR kMenuItemTag = 0x43454E54;

// explorer's window. The taskbar menu asks it to center the menu's windows
// when its Center row is picked.
constexpr WCHAR kHostClass[] = L"CenterAllWindows_Host";
constexpr UINT WM_APP_CENTER_MENU = WM_APP + 0x3CE;
// ShellExperienceHost's window: explorer posts it this when a menu opens
// (wParam: how many windows the menu has, lParam: explorer's window).
constexpr WCHAR kShellClass[] = L"CenterAllWindows_Shell";
constexpr UINT WM_APP_MENU_OPENING = WM_APP + 0x3CF;

enum class Role { Other, Explorer, Shell };
Role g_role = Role::Other;
std::atomic<bool> g_taskbarItem{true};
std::atomic<bool> g_autoCenter{false};
std::atomic<bool> g_unloading{false};

HMODULE ThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ThisModule, &module);
    return module;
}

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

// Moves the window's visible frame to the middle of its monitor's work area;
// a window bigger than that keeps its top-left corner on screen. All in
// physical pixels, whatever the app's DPI awareness: DWM's frame bounds always
// are. From another process (explorer) it never waits on the window's thread,
// and it doesn't restore minimized or maximized windows (their process does).
bool CenterWindow(HWND h, bool fromOutside = false) {
    if (!fromOutside && (IsIconic(h) || IsZoomed(h))) {
        ShowWindow(h, SW_RESTORE);
    }

    DPI_AWARENESS_CONTEXT previous = SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    bool ok = false;
    RECT r, visible;
    MONITORINFO mi{sizeof(mi)};
    if (GetWindowRect(h, &r) && GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi)) {
        // Windows 10/11 frames have invisible resize borders; center what shows.
        if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &visible, sizeof(visible)))) {
            visible = r;
        }
        const RECT& work = mi.rcWork;
        LONG left = std::max<LONG>(work.left, (work.left + work.right - (visible.right - visible.left)) / 2);
        LONG top = std::max<LONG>(work.top, (work.top + work.bottom - (visible.bottom - visible.top)) / 2);
        int x = left - (visible.left - r.left);
        int y = top - (visible.top - r.top);
        UINT flags = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | (fromOutside ? SWP_ASYNCWINDOWPOS : 0);
        ok = (x == r.left && y == r.top) || SetWindowPos(h, nullptr, x, y, 0, 0, flags);
    }
    if (previous) {
        SetThreadDpiAwarenessContext(previous);
    }
    return ok;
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

////////////////////////////////////////////////////////////////////////////////
// Title-bar menus (every process)

bool HasCenterItem(HMENU menu) {
    MENUITEMINFOW info{sizeof(info)};
    info.fMask = MIIM_DATA;
    return menu && GetMenuItemInfoW(menu, kCenterCmd, FALSE, &info) && info.dwItemData == kMenuItemTag;
}

// Adds "Center" before Close. False if it wasn't added (it's there already).
bool AddCenterItem(HMENU menu) {
    if (GetMenuState(menu, kCenterCmd, MF_BYCOMMAND) != (UINT)-1) {
        return false;
    }
    MENUITEMINFOW info{sizeof(info)};
    info.fMask = MIIM_ID | MIIM_STRING | MIIM_DATA;
    info.wID = kCenterCmd;
    info.dwTypeData = (LPWSTR)L"Center";
    info.dwItemData = kMenuItemTag;
    return InsertMenuItemW(menu, SC_CLOSE, FALSE, &info) != FALSE;
}

// Windows whose own system menu got the item, to take it out on unload.
// DefWindowProc runs on many threads.
SRWLOCK g_menuWindowsLock = SRWLOCK_INIT;
std::unordered_set<HWND> g_menuWindows;

void RemoveSystemMenuItems() {
    AcquireSRWLockExclusive(&g_menuWindowsLock);
    std::unordered_set<HWND> windows;
    windows.swap(g_menuWindows);
    ReleaseSRWLockExclusive(&g_menuWindowsLock);
    for (HWND h : windows) {
        HMENU menu = IsWindow(h) ? GetSystemMenu(h, FALSE) : nullptr;
        if (HasCenterItem(menu)) {
            RemoveMenu(menu, kCenterCmd, MF_BYCOMMAND);
        }
    }
}

using DefWindowProc_t = decltype(&DefWindowProcW);
DefWindowProc_t DefWindowProcW_Original;
DefWindowProc_t DefWindowProcA_Original;
DefWindowProc_t DefDlgProcW_Original;
DefWindowProc_t DefDlgProcA_Original;

LRESULT HandleDefWindowProc(DefWindowProc_t original, HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == g_centerMsg && g_centerMsg) {
        if (!(GetWindowLongW(h, GWL_STYLE) & WS_CHILD)) {
            CenterWindow(h);
        }
        return 0;
    }
    switch (m) {
        case WM_SYSCOMMAND:
        case WM_NCRBUTTONUP:
        case WM_CONTEXTMENU:
        case 0x313:  // WM_POPUPSYSTEMMENU: Shift+right-click on the taskbar
            if (HasTitleBar(h)) {
                HMENU menu = GetSystemMenu(h, FALSE);
                if (m == WM_SYSCOMMAND && (w & 0xFFF0) == kCenterCmd) {
                    if (HasCenterItem(menu)) {
                        CenterWindow(h);
                        return 0;
                    }
                } else if (menu && !g_unloading && AddCenterItem(menu)) {
                    AcquireSRWLockExclusive(&g_menuWindowsLock);
                    g_menuWindows.insert(h);
                    ReleaseSRWLockExclusive(&g_menuWindowsLock);
                }
            }
            break;
        case WM_NCDESTROY:
            AcquireSRWLockExclusive(&g_menuWindowsLock);
            g_menuWindows.erase(h);
            ReleaseSRWLockExclusive(&g_menuWindowsLock);
            break;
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
LRESULT WINAPI DefDlgProcW_Hook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return HandleDefWindowProc(DefDlgProcW_Original, h, m, w, l);
}

LRESULT WINAPI DefDlgProcA_Hook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return HandleDefWindowProc(DefDlgProcA_Original, h, m, w, l);
}

// Custom title bars show the system menu themselves: Settings and other Store
// apps (ApplicationFrameHost gets the right-click on a child window and calls
// TrackPopupMenu), and others like them. Such a menu (it has Move and Close)
// gets Center while it's shown; when it's picked the window is centered and
// the caller is told nothing was picked. Only with TPM_RETURNCMD, where the
// caller acts on the returned command; without it the command reaches
// DefWindowProc above.
HWND AddCenterToPopupMenu(HMENU menu, UINT flags, HWND owner, bool* added) {
    *added = false;
    if (g_unloading || !(flags & TPM_RETURNCMD) || !menu || !owner ||
        GetMenuState(menu, SC_CLOSE, MF_BYCOMMAND) == (UINT)-1 ||
        GetMenuState(menu, SC_MOVE, MF_BYCOMMAND) == (UINT)-1) {
        return nullptr;
    }
    HWND root = GetAncestor(owner, GA_ROOT);
    if (!IsCenterable(root)) {
        return nullptr;
    }
    *added = AddCenterItem(menu);
    return *added || HasCenterItem(menu) ? root : nullptr;
}

using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);
TrackPopupMenuEx_t TrackPopupMenuEx_Original;
BOOL WINAPI TrackPopupMenuEx_Hook(HMENU menu, UINT flags, int x, int y, HWND owner, LPTPMPARAMS params) {
    bool added;
    HWND target = AddCenterToPopupMenu(menu, flags, owner, &added);
    BOOL result = TrackPopupMenuEx_Original(menu, flags, x, y, owner, params);
    if (added) {
        RemoveMenu(menu, kCenterCmd, MF_BYCOMMAND);  // leave the caller's menu as it was
    }
    if (target && (UINT)result == kCenterCmd) {
        CenterWindow(target);
        return 0;
    }
    return result;
}

using TrackPopupMenu_t = decltype(&TrackPopupMenu);
TrackPopupMenu_t TrackPopupMenu_Original;
BOOL WINAPI TrackPopupMenu_Hook(HMENU menu, UINT flags, int x, int y, int reserved, HWND owner,
                                const RECT* rect) {
    bool added;
    HWND target = AddCenterToPopupMenu(menu, flags, owner, &added);
    BOOL result = TrackPopupMenu_Original(menu, flags, x, y, reserved, owner, rect);
    if (added) {
        RemoveMenu(menu, kCenterCmd, MF_BYCOMMAND);
    }
    if (target && (UINT)result == kCenterCmd) {
        CenterWindow(target);
        return 0;
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Running code on another thread of this process

using RunProc = void (*)(void* param);

struct RunCall {
    RunProc proc;
    void* param;
};

UINT RunMessage() {
    static const UINT msg = RegisterWindowMessageW(L"CenterAllWindows_RunFromWindowThread");
    return msg;
}

LRESULT CALLBACK RunCallHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION) {
        auto* cwp = (const CWPSTRUCT*)l;
        if (cwp->message == RunMessage() && cwp->message) {
            auto* call = (RunCall*)cwp->lParam;
            call->proc(call->param);
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

// Runs proc on hWnd's thread and waits for it.
bool RunFromWindowThread(HWND hWnd, RunProc proc, void* param) {
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid || !RunMessage()) {
        return false;
    }
    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunCallHook, nullptr, tid);
    if (!hook) {
        return false;
    }
    RunCall call{proc, param};
    SendMessageW(hWnd, RunMessage(), 0, (LPARAM)&call);
    UnhookWindowsHookEx(hook);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// explorer.exe: the taskbar menu's windows
//
// The taskbar opens a button's menu with CTaskListWnd::ShowJumpView. Its task
// item (a button of its own) or task group (a group's button) gives the
// windows the menu's Close row would close: those are the ones the Center row
// centers. As in Taskbar Jump List Volume Control.

using CWindowTaskItem_GetWindow_t = HWND(WINAPI*)(void* pThis);
CWindowTaskItem_GetWindow_t CWindowTaskItem_GetWindow;
using CImmersiveTaskItem_GetAppWindow_t = HWND(WINAPI*)(void* pThis);
CImmersiveTaskItem_GetAppWindow_t CImmersiveTaskItem_GetAppWindow;
void* CImmersiveTaskItem_vftable;
void* CImmersiveTaskItem_vftable_ITaskItem;
using CTaskGroup_GetNumItems_t = int(WINAPI*)(void* pThis);
CTaskGroup_GetNumItems_t CTaskGroup_GetNumItems;

void* QueryViaVtable(void* object, void* vtable) {
    void** ptr = (void**)object;
    for (int i = 0; i < 64; i++, ptr++) {
        if (*ptr == vtable) {
            return ptr;
        }
    }
    return nullptr;
}

// The group's array of task items. CTaskGroup::GetNumItems is
// `return DPA_GetPtrCount(this->items)`: called on an array of pointers to
// their own index, it returns the member's offset.
HDPA GetTaskItemsArray(void* taskGroup) {
    static size_t offset = [] {
        constexpr int kCount = 256;
        int ints[kCount];
        int* ptrs[kCount];
        for (int i = 0; i < kCount; i++) {
            ints[i] = i;
            ptrs[i] = &ints[i];
        }
        return (size_t)CTaskGroup_GetNumItems(ptrs);
    }();
    return offset < 256 ? (HDPA)((void**)taskGroup)[offset] : nullptr;
}

HWND GetWindowFromTaskItem(void* taskItem) {
    if (!taskItem) {
        return nullptr;
    }
    if (*(void**)taskItem == CImmersiveTaskItem_vftable_ITaskItem) {
        // A Store app: its ApplicationFrameWindow.
        void* immersive = QueryViaVtable(taskItem, CImmersiveTaskItem_vftable);
        return immersive ? CImmersiveTaskItem_GetAppWindow(immersive) : nullptr;
    }
    return CWindowTaskItem_GetWindow(taskItem);
}

std::atomic<HWND> g_hostWnd;

// The windows of the menu opened last, and its number. Written on the taskbar
// thread, read on the host thread.
SRWLOCK g_menuLock = SRWLOCK_INIT;
std::vector<HWND> g_menuTargets;
DWORD g_menuSeq;

void AddTarget(std::vector<HWND>& windows, HWND h) {
    // A Store app's task item can give its CoreWindow, inside the frame.
    h = h ? GetAncestor(h, GA_ROOT) : nullptr;
    if (!h) {
        return;
    }
    if (!IsCenterable(h)) {
        WCHAR cls[64] = L"";
        GetClassNameW(h, cls, ARRAYSIZE(cls));
        Wh_Log(L"Menu window %p (%s) can't be centered", h, cls);
    } else if (std::find(windows.begin(), windows.end(), h) == windows.end()) {
        windows.push_back(h);
    }
}

void OnShowJumpView(void* taskGroup, void* taskItem) {
    std::vector<HWND> windows;
    if (g_taskbarItem) {
        if (taskItem) {
            AddTarget(windows, GetWindowFromTaskItem(taskItem));
        } else if (HDPA items = taskGroup ? GetTaskItemsArray(taskGroup) : nullptr) {
            for (int i = 0, count = DPA_GetPtrCount(items); i < count; i++) {
                AddTarget(windows, GetWindowFromTaskItem(DPA_FastGetPtr(items, i)));
            }
        }
    }
    AcquireSRWLockExclusive(&g_menuLock);
    g_menuTargets = windows;
    DWORD seq = ++g_menuSeq;
    ReleaseSRWLockExclusive(&g_menuLock);

    // Posted, not sent: ShellExperienceHost is suspended until the menu is
    // shown, so it can't answer now. It gets this as it wakes up, before the
    // menu gets its rows.
    HWND shell = FindWindowExW(HWND_MESSAGE, nullptr, kShellClass, nullptr);
    HWND host = g_hostWnd;
    BOOL posted = shell && host && PostMessageW(shell, WM_APP_MENU_OPENING, windows.size(), (LPARAM)host);
    Wh_Log(L"Menu %u: %d windows (%s), %s", seq, (int)windows.size(), taskItem ? L"button" : L"group",
           posted ? L"told ShellExperienceHost" : L"ShellExperienceHost not found");
}

using CTaskListWnd_ShowJumpView_t = HRESULT(WINAPI*)(void* pThis, void* taskGroup, void* taskItem, bool param3);
CTaskListWnd_ShowJumpView_t CTaskListWnd_ShowJumpView_Original;
HRESULT WINAPI CTaskListWnd_ShowJumpView_Hook(void* pThis, void* taskGroup, void* taskItem, bool param3) {
    OnShowJumpView(taskGroup, taskItem);
    return CTaskListWnd_ShowJumpView_Original(pThis, taskGroup, taskItem, param3);
}

bool HookTaskbarSymbols() {
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Couldn't load taskbar.dll (%u)", GetLastError());
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(public: virtual long __cdecl CTaskListWnd::ShowJumpView(struct ITaskGroup *,struct ITaskItem *,bool))"},
         &CTaskListWnd_ShowJumpView_Original,
         CTaskListWnd_ShowJumpView_Hook},
        {{LR"(public: virtual int __cdecl CTaskGroup::GetNumItems(void))"}, &CTaskGroup_GetNumItems},
        {{LR"(public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void))"},
         &CWindowTaskItem_GetWindow},
        {{LR"(public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetAppWindow(void))"},
         &CImmersiveTaskItem_GetAppWindow},
        {{LR"(const CImmersiveTaskItem::`vftable')"}, &CImmersiveTaskItem_vftable},
        {{LR"(const CImmersiveTaskItem::`vftable'{for `ITaskItem'})"}, &CImmersiveTaskItem_vftable_ITaskItem},
    };
    return WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

////////////////////////////////////////////////////////////////////////////////
// explorer.exe: a hidden window for the hotkey, auto-center and the taskbar
// menu's requests

constexpr UINT kHotkeyId = 0xCE0;
constexpr UINT WM_APP_SETTINGS = WM_APP + 1;
constexpr UINT WM_APP_QUIT = WM_APP + 2;
constexpr UINT_PTR kAutoTimer = 2;
constexpr UINT_PTR kHotkeyTimer = 3;

HANDLE g_hostThread;
void RunAutoCenter();
void UpdateAutoCenter();

// "Ctrl+Alt+C" -> modifiers and key. False if it can't be read. A letter or
// digit needs Ctrl, Alt or Win: alone or with Shift it would be taken from
// typing in every app. F12 alone is kept by Windows for the debugger.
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
        } else if (part.size() == 1 &&
                   ((part[0] >= L'a' && part[0] <= L'z') ||
                    (part[0] >= L'0' && part[0] <= L'9'))) {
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
    if (*vk == 0) {
        return false;
    }
    bool fKey = *vk >= VK_F1 && *vk <= VK_F24;
    if (!fKey) {
        return (*mods & (MOD_CONTROL | MOD_ALT | MOD_WIN)) != 0;
    }
    return *mods != 0 || *vk != VK_F12;
}

// A taken hotkey is tried again, less often each time (it may be held only
// for now, by an app that's restarting). Host thread only.
UINT g_hotkeyRetryMs;

void RegisterHotkeyFromSettings() {
    HWND host = g_hostWnd;
    KillTimer(host, kHotkeyTimer);
    UnregisterHotKey(host, kHotkeyId);
    auto text = WindhawkUtils::StringSetting::make(L"hotkey");
    UINT mods, vk;
    if (*text.get() && ParseHotkey(text, &mods, &vk)) {
        if (RegisterHotKey(host, kHotkeyId, mods | MOD_NOREPEAT, vk)) {
            g_hotkeyRetryMs = 0;
        } else {
            DWORD error = GetLastError();
            g_hotkeyRetryMs = g_hotkeyRetryMs ? std::min(g_hotkeyRetryMs * 2, 60000u) : 2000;
            Wh_Log(L"Hotkey %s is taken (%u), trying again in %u ms", text.get(), error, g_hotkeyRetryMs);
            SetTimer(host, kHotkeyTimer, g_hotkeyRetryMs, nullptr);
        }
    } else if (*text.get()) {
        Wh_Log(L"Hotkey not understood: %s", text.get());
    }
}

void CenterForegroundWindow() {
    HWND h = GetForegroundWindow();
    h = h ? GetAncestor(h, GA_ROOT) : nullptr;
    if (IsCenterable(h)) {
        CenterFromExplorer(h);
    }
}

// The taskbar menu's Center row: the windows of the menu opened last (only
// one is open at a time) are centered, and the first is brought up, which
// also closes the menu.
LRESULT CenterMenuWindows() {
    std::vector<HWND> windows;
    AcquireSRWLockShared(&g_menuLock);
    windows = g_menuTargets;
    DWORD seq = g_menuSeq;
    ReleaseSRWLockShared(&g_menuLock);
    HWND first = nullptr;
    for (HWND h : windows) {
        if (IsWindow(h)) {
            CenterFromExplorer(h);
            first = first ? first : h;
        }
    }
    if (first) {
        SetForegroundWindow(first);
    }
    Wh_Log(L"Menu %u: centered %d windows", seq, (int)windows.size());
    return first ? 1 : 0;
}

LRESULT CALLBACK HostWndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_HOTKEY:
            if (w == kHotkeyId) {
                CenterForegroundWindow();
            }
            return 0;
        case WM_APP_CENTER_MENU:
            return CenterMenuWindows();
        case WM_TIMER:
            if (w == kHotkeyTimer) {
                RegisterHotkeyFromSettings();
            } else if (w == kAutoTimer) {
                RunAutoCenter();
            }
            return 0;
        case WM_APP_SETTINGS:
            g_hotkeyRetryMs = 0;
            RegisterHotkeyFromSettings();
            UpdateAutoCenter();
            return 0;
        case WM_APP_QUIT:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            UnregisterHotKey(h, kHotkeyId);
            KillTimer(h, kHotkeyTimer);
            g_autoCenter = false;
            UpdateAutoCenter();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

DWORD WINAPI HostThread(LPVOID ready) {
    HINSTANCE inst = ThisModule();
    WNDCLASSW wc{};
    wc.lpfnWndProc = HostWndProc;
    wc.hInstance = inst;
    wc.lpszClassName = kHostClass;
    RegisterClassW(&wc);

    HWND host = CreateWindowExW(WS_EX_TOOLWINDOW, kHostClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                inst, nullptr);
    if (host) {
        // The taskbar menu runs in an app container, below explorer.
        ChangeWindowMessageFilterEx(host, WM_APP_CENTER_MENU, MSGFLT_ALLOW, nullptr);
        g_hostWnd = host;
        RegisterHotkeyFromSettings();
        UpdateAutoCenter();
    }
    SetEvent((HANDLE)ready);

    MSG msg;
    while (host && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    g_hostWnd = nullptr;
    UnregisterClassW(kHostClass, inst);
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// explorer.exe: auto-center new windows (setting)
//
// A WinEvent hook on the host thread sees every window being shown. Normal
// app windows (title bar, no owner, not maximized or full-screen) are
// centered on their monitor once, a moment after they appear, so the app has
// placed them first. Dialogs (owned windows) stay by the window that opened
// them. Host thread only.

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
    if (!IsCenterable(h) || !HasTitleBar(h) || GetWindow(h, GW_OWNER) || IsIconic(h) || IsZoomed(h) ||
        IsFullScreen(h)) {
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
    if (!ready) {
        return;
    }
    g_hostThread = CreateThread(nullptr, 0, HostThread, ready, 0, nullptr);
    if (g_hostThread) {
        // The thread always signals, with or without its window.
        WaitForSingleObject(ready, INFINITE);
    }
    CloseHandle(ready);
}

void StopHost() {
    if (!g_hostThread) {
        return;
    }
    if (HWND host = g_hostWnd) {
        PostMessageW(host, WM_APP_QUIT, 0, 0);
    }
    // No timeout: the mod must not be unloaded while the thread runs its code.
    WaitForSingleObject(g_hostThread, INFINITE);
    CloseHandle(g_hostThread);
    g_hostThread = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// ShellExperienceHost.exe: the taskbar menu row
//
// The taskbar button menu (JumpViewUI.dll) keeps one list for its last rows:
//
//   JumpViewUI.SystemItemListView #SystemItemList    ItemsSource: a vector of
//     SystemItemListViewItem > ... > SystemItemControl > Grid  SystemItemViewModel
//       Grid > TextBlock                               icon (Segoe Fluent Icons)
//       TextBlock #DisplayNameTextBlock                "Close window"
//
// explorer posts the mod a message when a menu opens. The list is found from
// the XAML window of each UI thread (Window::Current and its open popups), as
// in Taskbar Jump List Volume Control, once a menu is shown. Each time the
// menu gets its rows, the mod checks how many windows explorer said the menu
// has; if any, the Center row goes in the list's footer: a row made by the
// list (its container and item template) showing the Close item's data
// (found by its icon), relabeled. Only then, before the menu is measured: a
// row added later would grow the shown menu from its top, over the taskbar.
//
// The row is not one of the list's items, so the list's item clicks and the
// Close item's command never reach it, and UI Automation sees each item once
// (the Close item listed twice sent it round in circles on the menu's thread,
// and menus stopped opening). Picking it (pointer, Enter, Space, gamepad A)
// asks explorer to center the menu's windows; the arrow keys move between it
// and the last item. If explorer can't be reached, nothing happens.

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = wux::Controls;
using wux::Media::VisualTreeHelper;
using winrt::Windows::System::VirtualKey;

constexpr WCHAR kListType[] = L"JumpViewUI.SystemItemListView";
constexpr WCHAR kListName[] = L"SystemItemList";
constexpr WCHAR kNameTextName[] = L"DisplayNameTextBlock";
constexpr WCHAR kCloseGlyph[] = L"\xE711";
constexpr WCHAR kCenterGlyph[] = L"\xE9A6";

// explorer's window (CenterAllWindows_Host).
std::atomic<HWND> g_explorerHost;

bool IsExplorerHost(HWND h) {
    WCHAR cls[64];
    return h && GetClassNameW(h, cls, ARRAYSIZE(cls)) && wcscmp(cls, kHostClass) == 0;
}

HWND GetExplorerHost() {
    HWND host = g_explorerHost;
    if (!IsExplorerHost(host)) {
        host = FindWindowW(kHostClass, nullptr);
        g_explorerHost = host;
    }
    return host;
}

// From explorer's WM_APP_MENU_OPENING: how many windows the menu opening now
// has, and when that came. Written on the mod's thread, read on the list's.
std::atomic<int> g_openingWindows{0};
std::atomic<ULONGLONG> g_openingTime{0};
constexpr ULONGLONG kOpeningFreshMs = 3000;

// The windows of the menu getting its rows now, or 0 if explorer didn't say
// (a menu Windows opened some other way). Nothing is asked of explorer here:
// any wait while the menu is being built can keep it from showing.
int MenuWindows() {
    return GetTickCount64() - g_openingTime < kOpeningFreshMs ? g_openingWindows.load() : 0;
}

// A text of the row kept by the mod: the row's template binds the Close item,
// which can set Windows' text again.
struct KeptText {
    wuxc::TextBlock text{nullptr};
    int64_t token = 0;
    winrt::hstring want;
};

struct ListState {
    winrt::weak_ref<wuxc::ListViewBase> list;
    int64_t itemsSourceToken = 0;
    wf::IInspectable previewKeyDownHandler{nullptr};
    wf::IInspectable previewKeyUpHandler{nullptr};
    // The Center row (the list's footer while shown).
    wuxc::ListViewItem row{nullptr};
    wf::IInspectable tappedHandler{nullptr};
    KeptText icon;
    KeptText name;
};

// Touched only from the list's own UI thread.
ListState* g_list;
std::atomic<DWORD> g_listThread{0};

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

// The Close item among the menu's rows (the row with the close icon), or null.
wf::IInspectable FindCloseItem(wuxc::ListViewBase const& list) {
    auto items = list.Items();
    uint32_t count = items.Size();
    if (count && !list.ContainerFromIndex(0)) {
        // Rows not made yet: make them now to see which one is Close.
        list.UpdateLayout();
    }
    for (uint32_t i = count; i-- > 0;) {
        RowTexts row;
        if (auto container = list.ContainerFromIndex(i).try_as<wux::DependencyObject>()) {
            FindRowTexts(container, row);
        }
        if (row.icon && row.icon.Text() == kCloseGlyph) {
            return items.GetAt(i);
        }
    }
    return nullptr;
}

void KeepText(KeptText const& kept) {
    if (kept.text && kept.text.Text() != kept.want) {
        kept.text.Text(kept.want);
    }
}

void ReleaseText(KeptText& kept) {
    if (kept.text) {
        kept.text.UnregisterPropertyChangedCallback(wuxc::TextBlock::TextProperty(), kept.token);
    }
    kept.text = nullptr;
    kept.token = 0;
}

void HoldText(KeptText& kept, wuxc::TextBlock const& text, winrt::hstring const& want, bool icon) {
    kept.want = want;
    if (kept.text != text) {
        ReleaseText(kept);
        if (text) {
            kept.text = text;
            kept.token = text.RegisterPropertyChangedCallback(wuxc::TextBlock::TextProperty(), [icon](auto&&, auto&&) {
                if (auto* st = g_list) {
                    KeepText(icon ? st->icon : st->name);
                }
            });
        }
    }
    KeepText(kept);
}

// Asks explorer to center the menu's windows; it also brings the first one
// up, which closes the menu.
void RequestCenter() {
    HWND host = GetExplorerHost();
    DWORD explorer = 0;
    if (!host || !GetWindowThreadProcessId(host, &explorer)) {
        Wh_Log(L"Couldn't reach explorer");
        return;
    }
    AllowSetForegroundWindow(explorer);
    DWORD_PTR centered = 0;
    if (!SendMessageTimeoutW(host, WM_APP_CENTER_MENU, 0, 0, SMTO_BLOCK | SMTO_ABORTIFHUNG, 1000, &centered)) {
        Wh_Log(L"Couldn't reach explorer (%u)", GetLastError());
    }
}

void OnRowTapped(wf::IInspectable const&, wux::Input::TappedRoutedEventArgs const& args) {
    try {
        args.Handled(true);
        RequestCenter();
    } catch (...) {
    }
}

bool RowShown(ListState const& st, wuxc::ListViewBase const& list) {
    return st.row && list.Footer() == st.row;
}

void HideRow(ListState& st) {
    auto list = st.list.get();
    if (list && RowShown(st, list)) {
        list.Footer(nullptr);
    }
}

// A row the way the list makes its own (its container type, style and item
// template), for an item it doesn't hold.
wuxc::ListViewItem MakeRow(wuxc::ListViewBase const& list, wf::IInspectable const& item) {
    wuxc::ListViewItem row{nullptr};
    try {
        row = list.as<wuxc::IItemsControlOverrides>().GetContainerForItemOverride().try_as<wuxc::ListViewItem>();
    } catch (...) {
    }
    if (!row) {
        row = wuxc::ListViewItem();
    }
    if (auto style = list.ItemContainerStyle()) {
        row.Style(style);
    }
    auto itemTemplate = list.ItemTemplate();
    if (!itemTemplate) {
        if (auto selector = list.ItemTemplateSelector()) {
            itemTemplate = selector.SelectTemplate(item, row);
        }
    }
    row.ContentTemplate(itemTemplate);
    return row;
}

// When the menu gets its rows, before it's measured.
void ShowRow(ListState& st, wuxc::ListViewBase const& list, int windows) {
    auto footer = list.Footer();
    if (footer && footer != st.row) {
        Wh_Log(L"The menu's list has a footer of its own: no row");
        return;
    }
    auto close = FindCloseItem(list);
    if (!close) {
        HideRow(st);
        Wh_Log(L"No Close row among %u rows", list.Items().Size());
        return;
    }
    if (!st.row) {
        st.row = MakeRow(list, close);
        st.tappedHandler = winrt::box_value(wux::Input::TappedEventHandler(&OnRowTapped));
        st.row.AddHandler(wux::UIElement::TappedEvent(), st.tappedHandler, true);
    }
    winrt::hstring name = windows > 1 ? L"Center all windows" : L"Center window";
    st.row.Content(close);
    wux::Automation::AutomationProperties::SetName(st.row, name);
    if (!RowShown(st, list)) {
        list.Footer(st.row);
    }
    // The row's template, now.
    list.UpdateLayout();
    RowTexts texts;
    FindRowTexts(st.row, texts);
    HoldText(st.icon, texts.icon, kCenterGlyph, true);
    HoldText(st.name, texts.name, name, false);
    Wh_Log(L"Center row shown (%d windows, %s)", windows, winrt::get_class_name(st.row).c_str());
}

bool IsActivateKey(VirtualKey key) {
    return key == VirtualKey::Enter || key == VirtualKey::Space || key == VirtualKey::GamepadA;
}

bool IsUpKey(VirtualKey key) {
    return key == VirtualKey::Up || key == VirtualKey::GamepadDPadUp || key == VirtualKey::GamepadLeftThumbstickUp;
}

bool IsDownKey(VirtualKey key) {
    return key == VirtualKey::Down || key == VirtualKey::GamepadDPadDown ||
           key == VirtualKey::GamepadLeftThumbstickDown;
}

bool IsInRow(ListState const& st, wf::IInspectable const& source) {
    auto e = source.try_as<wux::DependencyObject>();
    for (int i = 0; st.row && e && i < 32; i++) {
        if (e == st.row) {
            return true;
        }
        e = VisualTreeHelper::GetParent(e);
    }
    return false;
}

// The index of the list's row the element is in, or -1.
int RowIndexOf(wuxc::ListViewBase const& list, wf::IInspectable const& source) {
    auto e = source.try_as<wux::DependencyObject>();
    for (int i = 0; e && i < 32; i++) {
        if (auto item = e.try_as<wuxc::Primitives::SelectorItem>()) {
            return list.IndexFromContainer(item);
        }
        e = VisualTreeHelper::GetParent(e);
    }
    return -1;
}

// Before the list sees the key.
void OnListPreviewKeyDown(wf::IInspectable const&, wux::Input::KeyRoutedEventArgs const& args) {
    try {
        auto* st = g_list;
        auto list = st ? st->list.get() : nullptr;
        if (!list || !RowShown(*st, list)) {
            return;
        }
        auto key = args.Key();
        int last = (int)list.Items().Size() - 1;
        if (IsInRow(*st, args.OriginalSource())) {
            if (IsActivateKey(key)) {
                args.Handled(true);
                if (!args.KeyStatus().WasKeyDown) {
                    RequestCenter();
                }
            } else if (IsUpKey(key)) {
                if (auto item = last >= 0 ? list.ContainerFromIndex(last).try_as<wuxc::Control>() : nullptr) {
                    item.Focus(wux::FocusState::Keyboard);
                }
                args.Handled(true);
            } else if (IsDownKey(key)) {
                args.Handled(true);  // the last row
            }
        } else if (IsDownKey(key) && last >= 0 && RowIndexOf(list, args.OriginalSource()) == last) {
            st->row.Focus(wux::FocusState::Keyboard);
            args.Handled(true);
        }
    } catch (...) {
    }
}

void OnListPreviewKeyUp(wf::IInspectable const&, wux::Input::KeyRoutedEventArgs const& args) {
    try {
        auto* st = g_list;
        if (st && IsActivateKey(args.Key()) && IsInRow(*st, args.OriginalSource())) {
            args.Handled(true);
        }
    } catch (...) {
    }
}

// After the setting changes: the row goes now, or comes with the next menu.
void ApplyRowSetting() {
    if (auto* st = g_list; st && !g_taskbarItem) {
        HideRow(*st);
    }
}

void DetachList(ListState& st) {
    ReleaseText(st.icon);
    ReleaseText(st.name);
    if (auto list = st.list.get()) {
        list.UnregisterPropertyChangedCallback(wuxc::ItemsControl::ItemsSourceProperty(), st.itemsSourceToken);
        list.RemoveHandler(wux::UIElement::PreviewKeyDownEvent(), st.previewKeyDownHandler);
        list.RemoveHandler(wux::UIElement::PreviewKeyUpEvent(), st.previewKeyUpHandler);
        HideRow(st);
    }
    if (st.row) {
        st.row.RemoveHandler(wux::UIElement::TappedEvent(), st.tappedHandler);
        st.row.Content(nullptr);
        st.row = nullptr;
    }
    st.list = nullptr;
    g_listThread = 0;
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
    st.list = winrt::make_weak(list);
    // The menu sizes itself to the list right after getting its rows, so the
    // row goes in right away, not later.
    st.itemsSourceToken = list.RegisterPropertyChangedCallback(
        wuxc::ItemsControl::ItemsSourceProperty(), [](auto&&, auto&&) {
            auto* st = g_list;
            auto list = st ? st->list.get() : nullptr;
            if (!list) {
                return;
            }
            try {
                int windows = g_taskbarItem && !g_unloading ? MenuWindows() : 0;
                Wh_Log(L"Menu rows: %u, %d windows", list.Items().Size(), windows);
                if (windows > 0) {
                    ShowRow(*st, list, windows);
                } else {
                    HideRow(*st);
                }
            } catch (...) {
                Wh_Log(L"Row error %08X", (unsigned)winrt::to_hresult());
            }
        });
    // handledEventsToo: the rows handle keys themselves.
    st.previewKeyDownHandler = winrt::box_value(wux::Input::KeyEventHandler(&OnListPreviewKeyDown));
    st.previewKeyUpHandler = winrt::box_value(wux::Input::KeyEventHandler(&OnListPreviewKeyUp));
    list.AddHandler(wux::UIElement::PreviewKeyDownEvent(), st.previewKeyDownHandler, true);
    list.AddHandler(wux::UIElement::PreviewKeyUpEvent(), st.previewKeyUpHandler, true);
    Wh_Log(L"Attached to the taskbar menu");
}

// On the list's thread.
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

wuxc::ListViewBase FindSystemItemList(wux::DependencyObject const& e, int depth) {
    if (!e || depth > 24) {
        return nullptr;
    }
    if (winrt::get_class_name(e) == kListType) {
        auto list = e.try_as<wuxc::ListViewBase>();
        if (list && list.Name() == kListName) {
            return list;
        }
    }
    int count = VisualTreeHelper::GetChildrenCount(e);
    for (int i = 0; i < count; i++) {
        if (auto found = FindSystemItemList(VisualTreeHelper::GetChild(e, i), depth + 1)) {
            return found;
        }
    }
    return nullptr;
}

wuxc::ListViewBase FindSystemItemListInCurrentWindow() {
    auto window = wux::Window::Current();
    if (!window) {
        return nullptr;
    }
    if (auto found = FindSystemItemList(window.Content(), 0)) {
        return found;
    }
    for (auto const& popup : VisualTreeHelper::GetOpenPopups(window)) {
        if (auto found = FindSystemItemList(popup.Child(), 0)) {
            return found;
        }
    }
    return nullptr;
}

// On a UI thread: attaches to the list if it's here. True if the list is on
// this thread. The row comes with the menu's next rows (a menu found already
// built keeps its size: the row would grow it over the taskbar).
bool ApplyOnUiThread() {
    DWORD listThread = g_listThread;
    if (listThread && listThread != GetCurrentThreadId()) {
        return false;
    }
    if (g_list && !g_list->list.get()) {
        UninitListThread();  // gone
    }
    if (auto found = FindSystemItemListInCurrentWindow()) {
        AttachList(found);
    }
    auto* st = g_list;
    return st && st->list.get();
}

// The process's CoreWindows, one per UI thread. FindWindowEx, not
// EnumWindows: shell windows sit in z-order bands, which EnumWindows can skip.
std::vector<HWND> GetCoreWindows() {
    std::vector<HWND> windows;
    DWORD self = GetCurrentProcessId();
    for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, L"Windows.UI.Core.CoreWindow", nullptr));) {
        DWORD pid = 0;
        DWORD tid = GetWindowThreadProcessId(h, &pid);
        if (!tid || pid != self) {
            continue;
        }
        bool seen = false;
        for (HWND other : windows) {
            seen = seen || GetWindowThreadProcessId(other, nullptr) == tid;
        }
        if (!seen) {
            windows.push_back(h);
        }
    }
    return windows;
}

HWND GetListThreadWindow() {
    DWORD tid = g_listThread;
    for (HWND h : tid ? GetCoreWindows() : std::vector<HWND>()) {
        if (GetWindowThreadProcessId(h, nullptr) == tid) {
            return h;
        }
    }
    return nullptr;
}

void RunApplyOnUiThread(void* applied) {
    try {
        *(bool*)applied = ApplyOnUiThread();
    } catch (...) {
        Wh_Log(L"Error %08X", (unsigned)winrt::to_hresult());
    }
}

bool IsShown(HWND h) {
    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return IsWindowVisible(h) && !cloaked;
}

// Finds the list from a menu that is shown: its thread is idle then. (Running
// on it while it builds the menu kept menus from showing.) Once attached, the
// list's own ItemsSource callback does the rest. True if attached.
bool AttachFromShownMenu() {
    if (g_listThread) {
        return true;
    }
    DWORD self = GetCurrentProcessId();
    for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, L"Windows.UI.Core.CoreWindow", nullptr));) {
        DWORD pid = 0;
        if (!GetWindowThreadProcessId(h, &pid) || pid != self || !IsShown(h)) {
            continue;
        }
        bool applied = false;
        RunFromWindowThread(h, RunApplyOnUiThread, &applied);
        if (applied) {
            Wh_Log(L"Found the taskbar menu: the next one has the row");
            return true;
        }
    }
    return false;
}

void RunOnListThread(RunProc proc) {
    if (HWND h = GetListThreadWindow()) {
        RunFromWindowThread(h, proc, nullptr);
    }
}

// The mod's window in ShellExperienceHost: explorer posts it
// WM_APP_MENU_OPENING.
constexpr UINT_PTR kFindTimer = 1;
constexpr UINT kFindIntervalMs = 300;
constexpr int kFindTries = 15;

HANDLE g_shellThread;
std::atomic<HWND> g_shellWnd;
int g_findTriesLeft;

LRESULT CALLBACK ShellWndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_APP_MENU_OPENING:
            if (l && IsExplorerHost((HWND)l)) {
                g_explorerHost = (HWND)l;
                g_openingWindows = (int)std::min<WPARAM>(w, 1000);
                g_openingTime = GetTickCount64();
            }
            Wh_Log(L"Menu opening: %d windows, list %s", (int)w, g_listThread ? L"found" : L"not found yet");
            // Not found yet: look once the menu is shown.
            if (!g_listThread) {
                g_findTriesLeft = kFindTries;
                SetTimer(h, kFindTimer, kFindIntervalMs, nullptr);
            }
            return 0;
        case WM_TIMER:
            if (w == kFindTimer && (AttachFromShownMenu() || --g_findTriesLeft <= 0)) {
                KillTimer(h, kFindTimer);
                if (!g_listThread) {
                    Wh_Log(L"Taskbar menu not found");
                }
            }
            return 0;
        case WM_CLOSE:
            KillTimer(h, kFindTimer);
            RunOnListThread([](void*) { UninitListThread(); });
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

DWORD WINAPI ShellThread(LPVOID ready) {
    HINSTANCE inst = ThisModule();
    WNDCLASSW wc{};
    wc.lpfnWndProc = ShellWndProc;
    wc.hInstance = inst;
    wc.lpszClassName = kShellClass;
    RegisterClassW(&wc);
    HWND h = CreateWindowExW(0, kShellClass, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, inst, nullptr);
    g_shellWnd = h;
    SetEvent((HANDLE)ready);
    if (h) {
        // A menu opened before the mod loaded: find its list now, so the
        // next menu already has the row.
        PostMessageW(h, WM_APP_MENU_OPENING, 0, 0);
    }

    MSG msg;
    while (h && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    g_shellWnd = nullptr;
    UnregisterClassW(kShellClass, inst);
    return 0;
}

void StartShell() {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) {
        return;
    }
    g_shellThread = CreateThread(nullptr, 0, ShellThread, ready, 0, nullptr);
    if (g_shellThread) {
        WaitForSingleObject(ready, INFINITE);
    }
    CloseHandle(ready);
}

void StopShell() {
    if (!g_shellThread) {
        return;
    }
    if (HWND h = g_shellWnd) {
        PostMessageW(h, WM_CLOSE, 0, 0);
    }
    WaitForSingleObject(g_shellThread, INFINITE);
    CloseHandle(g_shellThread);
    g_shellThread = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk entry points

BOOL Wh_ModInit() {
    WCHAR exe[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    PCWSTR name = len ? wcsrchr(exe, L'\\') : nullptr;
    name = name ? name + 1 : L"";
    if (_wcsicmp(name, L"explorer.exe") == 0) {
        // Only the explorer that runs the taskbar and the desktop (or is
        // starting to): folder windows can have explorer processes of their own.
        HWND shell = GetShellWindow();
        DWORD pid = 0;
        if (!shell || (GetWindowThreadProcessId(shell, &pid) && pid == GetCurrentProcessId())) {
            g_role = Role::Explorer;
        }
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

    WindhawkUtils::SetFunctionHook(DefWindowProcW, DefWindowProcW_Hook, &DefWindowProcW_Original);
    WindhawkUtils::SetFunctionHook(DefWindowProcA, DefWindowProcA_Hook, &DefWindowProcA_Original);
    WindhawkUtils::SetFunctionHook(DefDlgProcW, DefDlgProcW_Hook, &DefDlgProcW_Original);
    WindhawkUtils::SetFunctionHook(DefDlgProcA, DefDlgProcA_Hook, &DefDlgProcA_Original);
    WindhawkUtils::SetFunctionHook(TrackPopupMenuEx, TrackPopupMenuEx_Hook, &TrackPopupMenuEx_Original);
    WindhawkUtils::SetFunctionHook(TrackPopupMenu, TrackPopupMenu_Hook, &TrackPopupMenu_Original);

    if (g_role == Role::Explorer) {
        if (!HookTaskbarSymbols()) {
            Wh_Log(L"No taskbar menu item: taskbar.dll symbols not found");
        }
    } else if (g_role == Role::Shell) {
        StartShell();
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_role == Role::Explorer) {
        StartHost();
    }
}

void Wh_ModUninit() {
    g_unloading = true;
    if (g_role == Role::Explorer) {
        StopHost();
    } else if (g_role == Role::Shell) {
        StopShell();
    }
    RemoveSystemMenuItems();
    if (g_centerMsg) {
        ChangeWindowMessageFilter(g_centerMsg, MSGFLT_REMOVE);
    }
}

void Wh_ModSettingsChanged() {
    g_taskbarItem = Wh_GetIntSetting(L"taskbar") != 0;
    g_autoCenter = Wh_GetIntSetting(L"autoCenter") != 0;
    if (g_role == Role::Explorer) {
        if (HWND host = g_hostWnd) {
            PostMessageW(host, WM_APP_SETTINGS, 0, 0);
        }
    } else if (g_role == Role::Shell) {
        // Takes the row out now; the next menu adds it.
        RunOnListThread([](void*) { ApplyRowSetting(); });
    }
}
