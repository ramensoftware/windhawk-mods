// ==WindhawkMod==
// @id              taskbar-auto-hide-system-panels
// @name            Taskbar auto-hide: stay up for system panels
// @description     Keeps the auto-hidden taskbar shown while the calendar, notifications, quick settings, Widgets or another system panel is open
// @version         1.0
// @author          Faci Labs
// @github          https://github.com/FreedomPortal
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -luser32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar auto-hide: stay up for system panels

![Demo](https://raw.githubusercontent.com/FreedomPortal/asset-hosting/refs/heads/main/taskbar-auto-hide-system-panel.gif)

With Windows' *Automatically hide the taskbar* on, the taskbar slides away
while you use the calendar, notifications, quick settings (Wi-Fi, volume,
battery), Widgets or the language switcher, even though you opened them from
the taskbar. This mod keeps the taskbar shown while one of those panels (or a
popup of the taskbar itself) is in front or under the pointer, and lets it
hide normally once the panel closes.

Tested on Windows 11.

## How it works
Explorer hides an auto-hidden taskbar from a timer. While the window in front
(or under the pointer) belongs to one of the listed programs, the mod skips
that timer, so the taskbar stays. Nothing else is changed and no symbols are
needed.

## Settings
**Panel programs:** the programs that host Windows' panels, plus OneDrive's
tray panel. Add any other tray app whose pop-up panel hides the taskbar (its
other windows will keep the taskbar up too while in front). **Panel window
classes:** panels that live inside Explorer and don't take focus, such as the
keyboard input switcher. The defaults cover Windows 11; if a panel on your
build still hides the taskbar, turn on Mod logs (Advanced tab): the "Not kept"
line names the program and window class to add.

**Tray apps with their own menus** (Steam, WPS Office...): add their program
to Panel programs (Task Manager > Details shows the program name).

## Known limits
- The tooltips of the Wi-Fi, volume, battery and clock icons don't keep the
  taskbar shown (they only appear while you hover the taskbar anyway).
- Windows closes the tray overflow when a tray app's menu opens; the taskbar
  itself stays.

If the taskbar doesn't stay up right after enabling the mod, turn auto-hide
off and on once in Windows' taskbar settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- processes:
  - ShellExperienceHost.exe
  - ShellHost.exe
  - Widgets.exe
  - TextInputHost.exe
  - OneDrive.exe
  $name: Panel programs
  $description: Program file names whose windows keep the taskbar shown while in front or under the pointer (Windows' panels, and tray apps with a pop-up panel such as OneDrive).
- windowClasses:
  - Shell_InputSwitchTopLevelWindow
  $name: Panel window classes
  $description: Window classes that keep the taskbar shown while visible, wherever the pointer is (the keyboard input switcher doesn't take focus, so it's matched this way).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <windhawk_utils.h>

// Explorer's auto-hide timer on every taskbar (Windows 11).
constexpr UINT_PTR kHideTimerId = 2;
constexpr int kMaxProcesses = 32;

struct {
    WCHAR names[kMaxProcesses][MAX_PATH];
    int count;
    WCHAR classes[kMaxProcesses][128];
    int classCount;
} g_settings;

SRWLOCK g_settingsLock = SRWLOCK_INIT;
volatile LONG g_settingsGen;

static bool IsTaskbarWindow(HWND hwnd) {
    WCHAR cls[32];
    if (!hwnd || !GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0;
}

// Is this window's program in the list? Cached per window, since the timer
// can tick often (other mods shorten it to a few milliseconds).
struct PanelCache {
    HWND hwnd;
    DWORD pid;
    LONG gen;
    bool isPanel;
    WCHAR name[MAX_PATH];
};

static bool IsPanelWindow(HWND hwnd, PanelCache* cache) {
    if (!hwnd) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || pid == GetCurrentProcessId()) {
        return false;
    }
    LONG gen = g_settingsGen;
    if (cache->hwnd == hwnd && cache->pid == pid && cache->gen == gen) {
        return cache->isPanel;
    }

    cache->hwnd = hwnd;
    cache->pid = pid;
    cache->gen = gen;
    cache->isPanel = false;
    cache->name[0] = L'\0';

    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return false;
    }
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    if (QueryFullProcessImageNameW(process, 0, path, &size)) {
        PCWSTR file = wcsrchr(path, L'\\');
        file = file ? file + 1 : path;
        wcscpy_s(cache->name, file);

        AcquireSRWLockShared(&g_settingsLock);
        for (int i = 0; i < g_settings.count; i++) {
            if (_wcsicmp(file, g_settings.names[i]) == 0) {
                cache->isPanel = true;
                break;
            }
        }
        ReleaseSRWLockShared(&g_settingsLock);
    }
    CloseHandle(process);
    return cache->isPanel;
}

// A popup of the taskbar itself: a window on a taskbar thread that isn't a
// taskbar (the language switcher, for example). Explorer's dialogs and
// folder windows run on other threads, so they don't count.
static bool IsTaskbarPopup(HWND hwnd) {
    if (!hwnd || IsTaskbarWindow(hwnd)) {
        return false;
    }
    DWORD thread = GetWindowThreadProcessId(hwnd, nullptr);
    if (!thread) {
        return false;
    }
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (tray && GetWindowThreadProcessId(tray, nullptr) == thread) {
        return true;
    }
    HWND second = nullptr;
    while ((second = FindWindowExW(nullptr, second, L"Shell_SecondaryTrayWnd",
                                   nullptr))) {
        if (GetWindowThreadProcessId(second, nullptr) == thread) {
            return true;
        }
    }
    return false;
}

static HWND RootUnderPointer() {
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return nullptr;
    }
    HWND under = WindowFromPoint(pt);
    return under ? GetAncestor(under, GA_ROOT) : nullptr;
}

// A visible (not cloaked) window of one of the listed classes.
static bool ClassWindowShown(PCWSTR* whichOut) {
    static WCHAR found[128];
    bool shown = false;
    AcquireSRWLockShared(&g_settingsLock);
    for (int i = 0; i < g_settings.classCount && !shown; i++) {
        HWND hwnd = nullptr;
        while ((hwnd = FindWindowExW(nullptr, hwnd, g_settings.classes[i],
                                     nullptr))) {
            if (!IsWindowVisible(hwnd)) {
                continue;
            }
            BOOL cloaked = FALSE;
            DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                  sizeof(cloaked));
            if (!cloaked) {
                wcscpy_s(found, g_settings.classes[i]);
                shown = true;
                break;
            }
        }
    }
    ReleaseSRWLockShared(&g_settingsLock);
    if (shown) {
        *whichOut = found;
    }
    return shown;
}

// Which panel, if any, should keep the taskbar up right now.
static PCWSTR PanelInUse() {
    // Only the taskbar thread gets here, so the caches need no lock.
    static PanelCache fgCache, ptCache;

    PCWSTR cls;
    if (ClassWindowShown(&cls)) {
        return cls;
    }
    HWND fg = GetForegroundWindow();
    if (IsPanelWindow(fg, &fgCache)) {
        return fgCache.name;
    }
    if (IsTaskbarPopup(fg)) {
        return L"a taskbar popup";
    }
    {
        HWND root = RootUnderPointer();
        if (IsPanelWindow(root, &ptCache)) {
            return ptCache.name;
        }
        if (IsTaskbarPopup(root)) {
            return L"a taskbar popup";
        }
    }
    return nullptr;
}

// Diagnostics: describe a window as "program (class, taskbar thread?)".
static void DescribeWindow(HWND hwnd, WCHAR* out, size_t outLen) {
    if (!hwnd) {
        wcscpy_s(out, outLen, L"(none)");
        return;
    }
    WCHAR cls[128] = L"", path[MAX_PATH] = L"?";
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
        DWORD size = ARRAYSIZE(path);
        QueryFullProcessImageNameW(process, 0, path, &size);
        CloseHandle(process);
    }
    PCWSTR file = wcsrchr(path, L'\\');
    swprintf_s(out, outLen, L"%s (class %s%s)", file ? file + 1 : path, cls,
               IsTaskbarPopup(hwnd) ? L", taskbar thread" : L"");
}

// Log the windows in front and under the pointer when the taskbar is allowed
// to hide (whenever either changes, and always right after a panel closed).
static HWND g_lastFg, g_lastUnder;

static void LogWindows() {
    HWND fg = GetForegroundWindow();
    HWND under = RootUnderPointer();
    if (fg == g_lastFg && under == g_lastUnder) {
        return;
    }
    g_lastFg = fg;
    g_lastUnder = under;
    WCHAR a[300], b[300];
    DescribeWindow(fg, a, ARRAYSIZE(a));
    DescribeWindow(under, b, ARRAYSIZE(b));
    Wh_Log(L"Not kept: in front = %s; under pointer = %s", a, b);
}

// Skip ticks of the hide timer while a panel is in use.
using DispatchMessageW_t = decltype(&DispatchMessageW);
DispatchMessageW_t DispatchMessageW_Original;

LRESULT WINAPI DispatchMessageW_Hook(const MSG* msg) {
    if (msg && msg->message == WM_TIMER && msg->wParam == kHideTimerId &&
        IsTaskbarWindow(msg->hwnd)) {
        static bool wasKept;
        PCWSTR panel = PanelInUse();
        if (panel) {
            if (!wasKept) {
                Wh_Log(L"Keeping the taskbar shown for %s", panel);
                wasKept = true;
            }
            return 0;
        }
        if (wasKept) {
            Wh_Log(L"Panel closed, the taskbar may hide");
            wasKept = false;
            g_lastFg = g_lastUnder = (HWND)-1;
        }
        LogWindows();
    }
    return DispatchMessageW_Original(msg);
}

static void LoadSettings() {
    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings.count = 0;
    for (int i = 0; i < kMaxProcesses; i++) {
        PCWSTR name = Wh_GetStringSetting(L"processes[%d]", i);
        bool more = name && *name;
        if (more) {
            wcscpy_s(g_settings.names[g_settings.count++], name);
        }
        Wh_FreeStringSetting(name);
        if (!more) {
            break;
        }
    }
    g_settings.classCount = 0;
    for (int i = 0; i < kMaxProcesses; i++) {
        PCWSTR cls = Wh_GetStringSetting(L"windowClasses[%d]", i);
        bool more = cls && *cls;
        if (more) {
            wcscpy_s(g_settings.classes[g_settings.classCount++], cls);
        }
        Wh_FreeStringSetting(cls);
        if (!more) {
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_settingsLock);
    InterlockedIncrement(&g_settingsGen);
    Wh_Log(L"%d panel programs", g_settings.count);
}

BOOL Wh_ModInit() {
    Wh_Log(L"Init");
    LoadSettings();
    WindhawkUtils::SetFunctionHook(DispatchMessageW, DispatchMessageW_Hook,
                                   &DispatchMessageW_Original);
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
