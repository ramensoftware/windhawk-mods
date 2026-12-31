// ==WindhawkMod==
// @id              move-window-to-monitor
// @name            Move Window to Monitor
// @description     Moves the active window to a specific monitor using configurable hotkeys (default: Ctrl+Alt+Arrows)
// @version         1.3.0
// @author          TomberWolf
// @github          https://github.com/TomberWolf
// @include         windhawk.exe
// @compilerOptions -luser32 -lshcore -ldwmapi -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Move Window to Monitor

Moves the active window to a specific monitor using configurable hotkeys.

## Default Shortcut: Ctrl+Alt+Arrow keys

## Setup

With **Page Up/Down shortcuts** enabled, the modifier keys plus Page Down move
the window to the next monitor, plus Page Up to the previous one. The order
follows the monitor indices and wraps around.

Monitors are numbered automatically, sorted **left to right, then top to bottom**
based on their physical position in your Windows display layout.


**Example for a setup with 3 monitors on the bottom and 1 on top center:**

```
        [ 1 ]
[ 0 ]   [ 2 ]   [ 3 ]
```

Set: UP=1, LEFT=0, DOWN=2, RIGHT=3

Use **-1** to keep automatic geometric detection for a direction. If a
configured index does not exist (for example because a monitor was unplugged),
the automatic detection is used as well.

When the active window is already on the target monitor, the hotkey does nothing.

Maximized and minimized windows keep their state when they are moved, and
borderless full-screen windows (games, video players) cover the whole target
monitor.

The **Center window** option centers the window on the target monitor instead
of preserving its relative position. Works independently of **Keep window size**.

With **Animate window movement**, windows glide to the target monitor. If the
size has to change (scaling or a different DPI), it is applied on arrival.
Minimized and borderless full-screen windows are moved instantly.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- modifierKeys: "ctrl_alt"
  $name: Modifier Keys
  $options:
    - ctrl_alt: Ctrl+Alt
    - ctrl_shift: Ctrl+Shift
    - alt_shift: Alt+Shift
    - ctrl_alt_shift: Ctrl+Alt+Shift
    - win_ctrl_alt: Win+Ctrl+Alt
- pageKeys: false
  $name: Page Up/Down shortcuts
  $description: Modifier keys + Page Down/Up move the window to the next/previous monitor (useful for larger setups)
- targetUp: -1
  $name: "Target monitor UP (-1 = automatic)"
  $description: Index of the monitor to move to when pressing the UP hotkey
- targetDown: -1
  $name: "Target monitor DOWN (-1 = automatic)"
  $description: Index of the monitor to move to when pressing the DOWN hotkey
- targetLeft: -1
  $name: "Target monitor LEFT (-1 = automatic)"
  $description: Index of the monitor to move to when pressing the LEFT hotkey
- targetRight: -1
  $name: "Target monitor RIGHT (-1 = automatic)"
  $description: Index of the monitor to move to when pressing the RIGHT hotkey
- keepSize: true
  $name: Keep window size when moving
  $description: If disabled, the window is scaled proportionally to the target monitor
- centerOnMove: false
  $name: Center window on target monitor
  $description: If enabled, the window is centered on the target monitor instead of keeping its relative position
- animate: true
  $name: Animate window movement
  $description: Windows glide to the target monitor instead of jumping
- animationDuration: 250
  $name: Animation duration (ms)
  $description: Between 50 and 1000
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellscalingapi.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <string>
#include <windhawk_utils.h>
#include <vector>
#include <atomic>
#include <algorithm>

#define HOTKEY_UP    1
#define HOTKEY_DOWN  2
#define HOTKEY_LEFT  3
#define HOTKEY_RIGHT 4
#define HOTKEY_NEXT  5
#define HOTKEY_PREV  6

// Tray icon which only exists while the notification is shown.
#define NOTIFY_ICON_ID     1
#define NOTIFY_TIMER_ID    1
#define NOTIFY_DURATION_MS 10000

// Custom message posted from WhTool_ModSettingsChanged to the hotkey thread
// so that (Un)RegisterHotKey always runs on the thread that owns the window.
#define WM_APP_SETTINGS_CHANGED (WM_APP + 1)

struct ModSettings {
    UINT modifierKeys = MOD_CONTROL | MOD_ALT;
    int  targetUp     = -1;
    int  targetDown   = -1;
    int  targetLeft   = -1;
    int  targetRight  = -1;
    bool keepSize     = true;
    bool centerOnMove = false;
    bool animate      = true;
    int  durationMs   = 250;
    bool pageKeys     = false;
};

static ModSettings       g_settings;
static HANDLE            g_hThread = nullptr;
static HWND              g_hMsgWnd = nullptr;
static std::atomic<bool> g_running{false};

// ── settings ──────────────────────────────────────────────────────────────────

static UINT SettingToMod(const wchar_t* v) {
    if (wcscmp(v, L"ctrl_shift")     == 0) return MOD_CONTROL | MOD_SHIFT;
    if (wcscmp(v, L"alt_shift")      == 0) return MOD_ALT     | MOD_SHIFT;
    if (wcscmp(v, L"ctrl_alt_shift") == 0) return MOD_CONTROL | MOD_ALT | MOD_SHIFT;
    if (wcscmp(v, L"win_ctrl_alt")   == 0) return MOD_WIN | MOD_CONTROL | MOD_ALT;
    return MOD_CONTROL | MOD_ALT;
}

static void LoadSettings() {
    g_settings.modifierKeys =
        SettingToMod(WindhawkUtils::StringSetting::make(L"modifierKeys"));
    g_settings.targetUp     = Wh_GetIntSetting(L"targetUp");
    g_settings.targetDown   = Wh_GetIntSetting(L"targetDown");
    g_settings.targetLeft   = Wh_GetIntSetting(L"targetLeft");
    g_settings.targetRight  = Wh_GetIntSetting(L"targetRight");
    g_settings.keepSize     = Wh_GetIntSetting(L"keepSize") != 0;
    g_settings.centerOnMove = Wh_GetIntSetting(L"centerOnMove") != 0;
    g_settings.animate      = Wh_GetIntSetting(L"animate") != 0;
    g_settings.pageKeys     = Wh_GetIntSetting(L"pageKeys") != 0;
    g_settings.durationMs   =
        std::clamp((int)Wh_GetIntSetting(L"animationDuration"), 50, 1000);
}

// ── monitor enumeration ───────────────────────────────────────────────────────

struct MonitorInfo {
    HMONITOR hMon;
    RECT     rcMonitor;
    RECT     rcWork;
    UINT     dpiX;
    UINT     dpiY;
};

static BOOL CALLBACK MonitorEnumProc(HMONITOR hMon, HDC, LPRECT, LPARAM lParam) {
    auto* list = reinterpret_cast<std::vector<MonitorInfo>*>(lParam);
    MONITORINFO mi = { sizeof(mi) };
    if (!GetMonitorInfo(hMon, &mi)) return TRUE;

    MonitorInfo info;
    info.hMon      = hMon;
    info.rcMonitor = mi.rcMonitor;
    info.rcWork    = mi.rcWork;
    info.dpiX   = 96;
    info.dpiY   = 96;

    UINT dpiX, dpiY;
    if (SUCCEEDED(GetDpiForMonitor(hMon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
        info.dpiX = dpiX;
        info.dpiY = dpiY;
    }

    list->push_back(info);
    return TRUE;
}

static std::vector<MonitorInfo> GetAllMonitors() {
    std::vector<MonitorInfo> list;
    EnumDisplayMonitors(nullptr, nullptr, MonitorEnumProc,
                        reinterpret_cast<LPARAM>(&list));
    std::sort(list.begin(), list.end(), [](const MonitorInfo& a, const MonitorInfo& b) {
        if (a.rcWork.left != b.rcWork.left)
            return a.rcWork.left < b.rcWork.left;
        return a.rcWork.top < b.rcWork.top;
    });
    return list;
}

static POINT RectCenter(const RECT& r) {
    return { (r.left + r.right) / 2, (r.top + r.bottom) / 2 };
}

static int FindMonitorIndex(const std::vector<MonitorInfo>& monitors, HMONITOR hMon) {
    for (int i = 0; i < (int)monitors.size(); i++)
        if (monitors[i].hMon == hMon) return i;
    return -1;
}

static void LogAllMonitors(const std::vector<MonitorInfo>& monitors) {
    Wh_Log(L"=== Move Window to Monitor v" WH_MOD_VERSION
           L": %d monitor(s) detected ===",
           (int)monitors.size());
    Wh_Log(L"Sorted left-to-right, then top-to-bottom:");
    for (int i = 0; i < (int)monitors.size(); i++) {
        const auto& m = monitors[i];
        int w = m.rcWork.right  - m.rcWork.left;
        int h = m.rcWork.bottom - m.rcWork.top;
        Wh_Log(L"  Index %d | pos (%d, %d) | size %dx%d | DPI %u",
               i, m.rcWork.left, m.rcWork.top, w, h, m.dpiX);
    }
    Wh_Log(L"Settings: UP=%d DOWN=%d LEFT=%d RIGHT=%d  keepSize=%d  center=%d"
           L"  animate=%d  duration=%d ms",
           g_settings.targetUp, g_settings.targetDown,
           g_settings.targetLeft, g_settings.targetRight,
           (int)g_settings.keepSize, (int)g_settings.centerOnMove,
           (int)g_settings.animate, g_settings.durationMs);
}

// ── window moving ─────────────────────────────────────────────────────────────

enum class Direction { Up, Down, Left, Right, Next, Previous };

// WINDOWPLACEMENT::rcNormalPosition is in workspace coordinates (offset by the
// work area of the window's monitor) unless the window is a tool window, which
// uses screen coordinates.
static POINT WorkspaceOffset(HWND hwnd, const MonitorInfo& mon) {
    if (GetWindowLongPtr(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return { 0, 0 };
    return { mon.rcWork.left - mon.rcMonitor.left,
             mon.rcWork.top  - mon.rcMonitor.top };
}

// True while the user is moving or resizing this window with the mouse.
static bool IsBeingDragged(HWND hwnd) {
    GUITHREADINFO gti = { sizeof(gti) };
    return GetGUIThreadInfo(GetWindowThreadProcessId(hwnd, nullptr), &gti) &&
           (gti.flags & GUI_INMOVESIZE) && gti.hwndMoveSize == hwnd;
}

// Glides the window from its current position to (x, y) without resizing it.
// Returns false if the user grabbed this window or it is gone.
static bool GlideWindow(HWND hwnd, int x, int y) {
    RECT start = {};
    if (!GetWindowRect(hwnd, &start)) return false;

    LARGE_INTEGER freq, begin, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&begin);

    for (;;) {
        if (!IsWindow(hwnd) || IsBeingDragged(hwnd)) return false;

        // Mod is being unloaded: finish the move right away.
        if (!g_running) return true;

        QueryPerformanceCounter(&now);
        double t = (now.QuadPart - begin.QuadPart) * 1000.0 /
                   freq.QuadPart / g_settings.durationMs;
        if (t >= 1.0) return true;

        // Cubic ease-out: fast start, gentle stop.
        double r = 1.0 - t;
        double e = 1.0 - r * r * r;
        SetWindowPos(hwnd, nullptr,
                     start.left + (int)((x - start.left) * e),
                     start.top + (int)((y - start.top) * e), 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_ASYNCWINDOWPOS);

        // Wait for the next composed frame.
        if (FAILED(DwmFlush())) Sleep(10);
    }
}

// Restores a maximized window and waits (up to 500 ms) until that has happened.
static bool RestoreAndWait(HWND hwnd) {
    ShowWindowAsync(hwnd, SW_RESTORE);
    for (int i = 0; i < 50 && IsZoomed(hwnd); i++) Sleep(10);
    return !IsZoomed(hwnd);
}

// Handling of maximized/minimized windows, borderless full-screen windows and
// missing target monitors is based on a suggestion by DavidHiFi
// (ramensoftware/windhawk-mods#7843).
static void MoveWindowToMonitor(HWND hwnd, const MonitorInfo& src, const MonitorInfo& dst) {
    // Maximized and minimized windows are moved via their restored rectangle,
    // so that they keep their state.
    bool usePlacement = IsZoomed(hwnd) || IsIconic(hwnd);

    WINDOWPLACEMENT wp = { sizeof(wp) };
    RECT rcWin = {};
    if (usePlacement) {
        if (!GetWindowPlacement(hwnd, &wp)) return;
        rcWin = wp.rcNormalPosition;
        POINT ofs = WorkspaceOffset(hwnd, src);
        OffsetRect(&rcWin, ofs.x, ofs.y);
    } else {
        GetWindowRect(hwnd, &rcWin);

        // Borderless full screen: cover the destination monitor instead.
        if (EqualRect(&rcWin, &src.rcMonitor)) {
            const RECT& m = dst.rcMonitor;
            SetWindowPos(hwnd, nullptr, m.left, m.top, m.right - m.left,
                         m.bottom - m.top, SWP_NOZORDER | SWP_NOACTIVATE);
            return;
        }
    }

    int ww   = rcWin.right  - rcWin.left;
    int wh   = rcWin.bottom - rcWin.top;
    int srcW = src.rcWork.right  - src.rcWork.left;
    int srcH = src.rcWork.bottom - src.rcWork.top;
    int dstW = dst.rcWork.right  - dst.rcWork.left;
    int dstH = dst.rcWork.bottom - dst.rcWork.top;

    float relX = srcW > 0 ? (float)(rcWin.left - src.rcWork.left) / srcW : 0.0f;
    float relY = srcH > 0 ? (float)(rcWin.top  - src.rcWork.top)  / srcH : 0.0f;

    int newW, newH;
    if (g_settings.keepSize) {
        float dpiScaleX = (dst.dpiX > 0 && src.dpiX > 0)
                          ? (float)dst.dpiX / src.dpiX : 1.0f;
        float dpiScaleY = (dst.dpiY > 0 && src.dpiY > 0)
                          ? (float)dst.dpiY / src.dpiY : 1.0f;
        newW = (int)(ww * dpiScaleX);
        newH = (int)(wh * dpiScaleY);
    } else {
        newW = (int)(ww * (float)dstW / srcW);
        newH = (int)(wh * (float)dstH / srcH);
    }

    int newX, newY;
    if (g_settings.centerOnMove) {
        newX = dst.rcWork.left + (dstW - newW) / 2;
        newY = dst.rcWork.top  + (dstH - newH) / 2;
    } else {
        newX = dst.rcWork.left + (int)(relX * dstW);
        newY = dst.rcWork.top  + (int)(relY * dstH);
    }

    if (newX + newW > dst.rcWork.right)  newX = dst.rcWork.right  - newW;
    if (newY + newH > dst.rcWork.bottom) newY = dst.rcWork.bottom - newH;
    if (newX < dst.rcWork.left)          newX = dst.rcWork.left;
    if (newY < dst.rcWork.top)           newY = dst.rcWork.top;

    bool animate = g_settings.animate && !IsIconic(hwnd) &&
                   !IsHungAppWindow(hwnd);

    if (!usePlacement) {
        // Don't fight the user if they grab the window during the animation.
        if (animate && !GlideWindow(hwnd, newX, newY)) return;
        SetWindowPos(hwnd, nullptr, newX, newY, newW, newH,
                     SWP_NOZORDER | SWP_NOACTIVATE |
                         (animate ? SWP_ASYNCWINDOWPOS : 0));
        return;
    }

    // Maximized: restore, glide over, then maximize on the target monitor.
    if (animate && RestoreAndWait(hwnd)) {
        if (GlideWindow(hwnd, newX, newY)) {
            SetWindowPos(hwnd, nullptr, newX, newY, newW, newH,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
            ShowWindowAsync(hwnd, SW_MAXIMIZE);
        }
        return;
    }

    POINT ofs = WorkspaceOffset(hwnd, dst);
    wp.rcNormalPosition = { newX - ofs.x, newY - ofs.y,
                            newX - ofs.x + newW, newY - ofs.y + newH };
    wp.flags &= ~WPF_SETMINPOSITION;
    SetWindowPlacement(hwnd, &wp);

    // If the window stayed maximized on the old monitor, restore it (onto the
    // new normal rectangle) and maximize it again. Both calls are queued in
    // order and nothing is read from the window afterwards, so the async
    // variant is safe here and cannot hang on an unresponsive window.
    if (IsZoomed(hwnd) &&
        MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) != dst.hMon) {
        ShowWindowAsync(hwnd, SW_RESTORE);
        ShowWindowAsync(hwnd, SW_MAXIMIZE);
    }
}

// Desktop, taskbars, flyouts and other parts of the Windows shell must never
// be moved. The search window (SearchHost/SearchApp) is deliberately left out.
static bool IsShellSurface(HWND hwnd) {
    if (hwnd == GetShellWindow()) return true;

    WCHAR cls[128] = {};
    GetClassName(hwnd, cls, ARRAYSIZE(cls));

    WCHAR path[MAX_PATH] = {};
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
        DWORD size = ARRAYSIZE(path);
        if (!QueryFullProcessImageName(process, 0, path, &size)) path[0] = 0;
        CloseHandle(process);
    }
    const WCHAR* slash = wcsrchr(path, L'\\');
    const WCHAR* exe = slash ? slash + 1 : path;

    // Helps to identify windows which still need to be excluded.
    Wh_Log(L"Foreground window: class=%s process=%s", cls, exe);

    static const WCHAR* const classes[] = {
        L"Progman", L"WorkerW",                                 // desktop
        L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",            // taskbars
        L"TopLevelWindowForOverflowXamlIsland",                 // hidden icons
        L"NotifyIconOverflowWindow",                            // same, Win10
        L"ControlCenterWindow",                                 // quick settings
        L"XamlExplorerHostIslandWindow",                        // task view etc.
        L"MultitaskingViewFrame", L"TaskSwitcherWnd",
        L"ForegroundStaging", L"ClockFlyoutWindow",
    };
    for (const WCHAR* c : classes) {
        if (wcscmp(cls, c) == 0) return true;
    }

    static const WCHAR* const processes[] = {
        L"ShellExperienceHost.exe",     // notification center, tray flyouts
        L"ShellHost.exe",               // quick settings on Windows 11 24H2+
        L"StartMenuExperienceHost.exe", // start menu
        L"TextInputHost.exe",           // emoji panel, clipboard history
        L"Widgets.exe", L"LockApp.exe",
    };
    for (const WCHAR* name : processes) {
        if (_wcsicmp(exe, name) == 0) return true;
    }
    return false;
}

static void MoveActiveWindowInDirection(Direction dir) {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd || IsShellSurface(hwnd)) return;

    HMONITOR hCurrent = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO miCurrent = { sizeof(miCurrent) };
    if (!GetMonitorInfo(hCurrent, &miCurrent)) return;

    auto monitors = GetAllMonitors();
    int  curIdx   = FindMonitorIndex(monitors, hCurrent);
    if (curIdx < 0) return;

    int fixedIndex = -1;
    switch (dir) {
        case Direction::Up:    fixedIndex = g_settings.targetUp;    break;
        case Direction::Down:  fixedIndex = g_settings.targetDown;  break;
        case Direction::Left:  fixedIndex = g_settings.targetLeft;  break;
        case Direction::Right: fixedIndex = g_settings.targetRight; break;
        case Direction::Next:
            fixedIndex = (curIdx + 1) % (int)monitors.size();
            break;
        case Direction::Previous:
            fixedIndex = (curIdx + (int)monitors.size() - 1) %
                         (int)monitors.size();
            break;
    }

    // Missing saved display (e.g. unplugged): use the spatial movement instead.
    if (fixedIndex >= (int)monitors.size()) fixedIndex = -1;

    int dstIdx = -1;

    if (fixedIndex >= 0 && fixedIndex < (int)monitors.size()) {
        if (fixedIndex != curIdx)
            dstIdx = fixedIndex;
    }

    if (dstIdx < 0 && fixedIndex < 0) {
        POINT curCenter = RectCenter(monitors[curIdx].rcWork);
        int   bestScore = INT_MAX;

        for (int i = 0; i < (int)monitors.size(); i++) {
            if (i == curIdx) continue;
            POINT c  = RectCenter(monitors[i].rcWork);
            int   dx = c.x - curCenter.x;
            int   dy = c.y - curCenter.y;
            bool  candidate = false;
            int   primary   = 0;

            switch (dir) {
                case Direction::Up:
                    candidate = (dy < 0) && (abs(dy) >= abs(dx)); primary = -dy; break;
                case Direction::Down:
                    candidate = (dy > 0) && (abs(dy) >= abs(dx)); primary = dy;  break;
                case Direction::Left:
                    candidate = (dx < 0) && (abs(dx) >= abs(dy)); primary = -dx; break;
                case Direction::Right:
                    candidate = (dx > 0) && (abs(dx) >= abs(dy)); primary = dx;  break;
                default:
                    break;
            }

            if (candidate && primary < bestScore) {
                bestScore = primary;
                dstIdx    = i;
            }
        }
    }

    if (dstIdx < 0) return;
    MoveWindowToMonitor(hwnd, monitors[curIdx], monitors[dstIdx]);
}

// ── hotkey thread ─────────────────────────────────────────────────────────────

// A shortcut which is already taken (by Windows or another program) cannot be
// registered. Report it in the log, so that it doesn't look like a bug.
static void RemoveNotification(HWND hwnd) {
    KillTimer(hwnd, NOTIFY_TIMER_ID);
    NOTIFYICONDATAW nid = { sizeof(nid) };
    nid.hWnd = hwnd;
    nid.uID  = NOTIFY_ICON_ID;
    Shell_NotifyIconW(NIM_DELETE, &nid);
}

// Texts of the notification, chosen by the Windows display language.
// Key names are in the order Up, Down, Left, Right, Page Down, Page Up.
struct NotifyTexts {
    PCWSTR before;
    PCWSTR after;
    PCWSTR keys[6];
};

static const NotifyTexts& GetNotifyTexts() {
    static const NotifyTexts en = {
        L"Some shortcuts are already in use: ",
        L". Choose other modifier keys in the mod settings.",
        {L"Up", L"Down", L"Left", L"Right", L"Page Down", L"Page Up"}};
    static const NotifyTexts de = {
        L"Einige Tastenkombinationen sind bereits belegt: ",
        L". Wähle in den Mod-Einstellungen andere Zusatztasten.",
        {L"Pfeil oben", L"Pfeil unten", L"Pfeil links", L"Pfeil rechts",
         L"Bild ab", L"Bild auf"}};
    static const NotifyTexts es = {
        L"Algunos atajos ya están en uso: ",
        L". Elige otras teclas modificadoras en los ajustes del mod.",
        {L"Flecha arriba", L"Flecha abajo", L"Flecha izquierda",
         L"Flecha derecha", L"Av Pág", L"Re Pág"}};
    static const NotifyTexts it = {
        L"Alcune scorciatoie sono già in uso: ",
        L". Scegli altri tasti modificatori nelle impostazioni della mod.",
        {L"Freccia su", L"Freccia giù", L"Freccia sinistra",
         L"Freccia destra", L"Pag giù", L"Pag su"}};
    static const NotifyTexts fr = {
        L"Certains raccourcis sont déjà utilisés : ",
        L". Choisissez d’autres touches de modification dans les paramètres du mod.",
        {L"Flèche haut", L"Flèche bas", L"Flèche gauche", L"Flèche droite",
         L"Page suivante", L"Page précédente"}};

    switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
        case LANG_GERMAN:  return de;
        case LANG_SPANISH: return es;
        case LANG_ITALIAN: return it;
        case LANG_FRENCH:  return fr;
        default:           return en;
    }
}

// Windows notification with the system error sound.
static void ShowShortcutsInUse(HWND hwnd, const std::wstring& inUse) {
    NOTIFYICONDATAW nid = { sizeof(nid) };
    nid.hWnd   = hwnd;
    nid.uID    = NOTIFY_ICON_ID;
    nid.uFlags = NIF_ICON | NIF_TIP | NIF_INFO;
    nid.hIcon  = LoadIcon(nullptr, IDI_WARNING);
    wcsncpy_s(nid.szTip, L"Move Window to Monitor", _TRUNCATE);
    wcsncpy_s(nid.szInfoTitle, L"Move Window to Monitor", _TRUNCATE);
    const NotifyTexts& texts = GetNotifyTexts();
    std::wstring text = texts.before + inUse + texts.after;
    wcsncpy_s(nid.szInfo, text.c_str(), _TRUNCATE);
    // The notification itself stays silent, the error sound is played below.
    nid.dwInfoFlags = NIIF_ERROR | NIIF_NOSOUND;

    if (!Shell_NotifyIconW(NIM_ADD, &nid)) {
        Wh_Log(L"Showing the notification failed");
        return;
    }
    MessageBeep(MB_ICONERROR);
    SetTimer(hwnd, NOTIFY_TIMER_ID, NOTIFY_DURATION_MS, nullptr);
}

static void RegisterHotkeyOrLog(HWND hwnd, int id, UINT mod, UINT vk,
                                PCWSTR keyName, std::wstring& inUse) {
    if (RegisterHotKey(hwnd, id, mod, vk)) return;

    DWORD error = GetLastError();
    if (error == ERROR_HOTKEY_ALREADY_REGISTERED) {
        Wh_Log(L"Shortcut with %s is already in use, choose other modifier keys",
               keyName);
        if (!inUse.empty()) inUse += L", ";
        // The hotkey IDs 1..6 match the order of the localized key names.
        inUse += GetNotifyTexts().keys[id - 1];
    } else {
        Wh_Log(L"Registering the shortcut with %s failed, error %u", keyName,
               error);
    }
}

static void RegisterHotkeys(HWND hwnd) {
    std::wstring inUse;
    UINT mod = g_settings.modifierKeys | MOD_NOREPEAT;
    RegisterHotkeyOrLog(hwnd, HOTKEY_UP, mod, VK_UP, L"Up", inUse);
    RegisterHotkeyOrLog(hwnd, HOTKEY_DOWN, mod, VK_DOWN, L"Down", inUse);
    RegisterHotkeyOrLog(hwnd, HOTKEY_LEFT, mod, VK_LEFT, L"Left", inUse);
    RegisterHotkeyOrLog(hwnd, HOTKEY_RIGHT, mod, VK_RIGHT, L"Right", inUse);
    if (g_settings.pageKeys) {
        RegisterHotkeyOrLog(hwnd, HOTKEY_NEXT, mod, VK_NEXT, L"Page Down", inUse);
        RegisterHotkeyOrLog(hwnd, HOTKEY_PREV, mod, VK_PRIOR, L"Page Up", inUse);
    }

    RemoveNotification(hwnd);
    if (!inUse.empty()) ShowShortcutsInUse(hwnd, inUse);
}

static void UnregisterHotkeys(HWND hwnd) {
    UnregisterHotKey(hwnd, HOTKEY_UP);
    UnregisterHotKey(hwnd, HOTKEY_DOWN);
    UnregisterHotKey(hwnd, HOTKEY_LEFT);
    UnregisterHotKey(hwnd, HOTKEY_RIGHT);
    UnregisterHotKey(hwnd, HOTKEY_NEXT);
    UnregisterHotKey(hwnd, HOTKEY_PREV);
}

static LRESULT CALLBACK HotkeyWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_HOTKEY) {
        switch ((int)wParam) {
            case HOTKEY_UP:    MoveActiveWindowInDirection(Direction::Up);    break;
            case HOTKEY_DOWN:  MoveActiveWindowInDirection(Direction::Down);  break;
            case HOTKEY_LEFT:  MoveActiveWindowInDirection(Direction::Left);  break;
            case HOTKEY_RIGHT: MoveActiveWindowInDirection(Direction::Right); break;
            case HOTKEY_NEXT:  MoveActiveWindowInDirection(Direction::Next);  break;
            case HOTKEY_PREV:  MoveActiveWindowInDirection(Direction::Previous); break;
        }
        return 0;
    }

    if (msg == WM_TIMER && wParam == NOTIFY_TIMER_ID) {
        RemoveNotification(hwnd);
        return 0;
    }

    if (msg == WM_APP_SETTINGS_CHANGED) {
        // (Un)RegisterHotKey must run on the thread that owns the window
        UnregisterHotkeys(hwnd);
        LoadSettings();
        auto monitors = GetAllMonitors();
        LogAllMonitors(monitors);
        RegisterHotkeys(hwnd);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

static void HotkeyThreadProc() {
    const wchar_t CLASS_NAME[] = L"WH_MoveToMonitor_MsgWnd";
    WNDCLASSEX wc = {};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = HotkeyWndProc;
    wc.hInstance     = GetModuleHandle(nullptr);
    wc.lpszClassName = CLASS_NAME;
    RegisterClassEx(&wc);

    HWND hwnd = CreateWindowEx(0, CLASS_NAME, nullptr, 0, 0, 0, 0, 0,
                               HWND_MESSAGE, nullptr, GetModuleHandle(nullptr), nullptr);
    if (!hwnd) { Wh_Log(L"Failed to create message window"); return; }

    g_hMsgWnd = hwnd;
    RegisterHotkeys(hwnd);

    MSG msg;
    while (g_running && GetMessage(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    UnregisterHotkeys(hwnd);
    RemoveNotification(hwnd);
    DestroyWindow(hwnd);
    g_hMsgWnd = nullptr;
    UnregisterClass(CLASS_NAME, GetModuleHandle(nullptr));
}

static DWORD WINAPI HotkeyThreadEntry(LPVOID) {
    HotkeyThreadProc();
    return 0;
}

// ── Tool mod callbacks (renamed as required by the tool mod pattern) ──────────

BOOL WhTool_ModInit() {
    Wh_Log(L"MoveWindowToMonitor v" WH_MOD_VERSION L": Init");
    LoadSettings();
    auto monitors = GetAllMonitors();
    LogAllMonitors(monitors);
    g_running = true;
    g_hThread = CreateThread(nullptr, 0, HotkeyThreadEntry, nullptr, 0, nullptr);
    return g_hThread != nullptr;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"MoveWindowToMonitor: Settings changed, notifying hotkey thread");
    if (g_hMsgWnd) PostMessage(g_hMsgWnd, WM_APP_SETTINGS_CHANGED, 0, 0);
}

void WhTool_ModUninit() {
    g_running = false;
    if (g_hMsgWnd) PostMessage(g_hMsgWnd, WM_QUIT, 0, 0);
    if (g_hThread) {
        WaitForSingleObject(g_hThread, 3000);
        CloseHandle(g_hThread);
        g_hThread = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.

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

    WCHAR commandLine[MAX_PATH + 2 +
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
