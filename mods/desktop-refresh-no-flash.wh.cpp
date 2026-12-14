// ==WindhawkMod==
// @id              desktop-refresh-no-flash
// @name            Desktop Refresh Without Flash
// @description     Keeps the desktop icons on screen while the desktop refreshes, instead of flashing a blank/white frame
// @version         1.0
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Refresh Without Flash

When the desktop refreshes (F5, right-click > Refresh, or a refresh that
Windows starts by itself), Explorer clears the icon list and fills it again.
While that happens the desktop can show a blank or white frame for a moment.

This mod freezes what is on screen while the refresh runs: the old icons stay
visible, and when the icon list has finished filling, the desktop is repainted
once, so the icons update in place.

## How it works
* The desktop icon window (`SysListView32` inside `SHELLDLL_DefView`) and its
  parents are subclassed.
* When a refresh starts, their painting is held back (the last frame stays on
  screen). Ordinary changes such as moving, renaming or selecting icons are
  not held back.
* When the icon list has refilled and stops changing for a short time ("Quiet
  time"), painting is turned back on and the desktop is redrawn in one go.
* There is always a hard limit ("Maximum freeze"), so the desktop can never
  stay frozen.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- quietMs: 150
  $name: Quiet time (ms)
  $description: How long the icon list must stop changing before the new icons are shown
- startTimeoutMs: 600
  $name: Start timeout (ms)
  $description: If a refresh was requested but nothing changes within this time, stop waiting
- maxFreezeMs: 3000
  $name: Maximum freeze (ms)
  $description: Always show the desktop again after this long, even if the refresh is still running
- freezeOnSetRedraw: true
  $name: Also catch refreshes started by Windows
  $description: Also freeze when Explorer turns drawing of the icon list back on with the list emptied, not only on F5 or the Refresh command
- debugLog: false
  $name: Debug logging
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <commctrl.h>

struct {
    int quietMs;
    int startTimeoutMs;
    int maxFreezeMs;
    bool freezeOnSetRedraw;
    bool debugLog;
} g_settings;

#define LOG(...)                 \
    do {                         \
        if (g_settings.debugLog) \
            Wh_Log(__VA_ARGS__); \
    } while (0)

enum Role : DWORD_PTR {
    ROLE_LISTVIEW = 1,
    ROLE_DEFVIEW = 2,
    ROLE_HOST = 3,  // Progman or WorkerW
};

constexpr UINT_PTR kTimerId = 0xD5F1A5;
constexpr UINT kTimerIntervalMs = 30;

// Explorer command ids that refresh a shell view.
constexpr WORD kCmdRefreshView = 28931;   // SFVIDM_MISC_REFRESH (0x7103)
constexpr WORD kCmdRefreshFrame = 41504;  // Explorer "Refresh" (0xA220)

// Windows we are attached to. Written on attach, used on the desktop thread.
HWND g_listView;
HWND g_defView;
HWND g_host;

// Freeze state. Only touched on the desktop window's thread.
bool g_frozen;
bool g_sawActivity;
bool g_lvRedrawOff;
DWORD g_freezeStart;
DWORD g_lastActivity;
int g_lastCount;
// Item count before the refresh; the freeze waits for the list to refill.
int g_expectCount;
// Item count when Explorer turned drawing off (-1: drawing is on).
int g_countAtRedrawOff = -1;
// Set inside the empty BeginPaint/EndPaint of a held-back WM_PAINT.
bool g_inSuppressedPaint;

UINT g_msgUnfreeze;
bool g_unloading;

LRESULT CALLBACK SubclassProc(HWND hWnd,
                              UINT uMsg,
                              WPARAM wParam,
                              LPARAM lParam,
                              DWORD_PTR dwRefData);

// ---------------------------------------------------------------------------
// Freeze logic
// ---------------------------------------------------------------------------

void EndFreeze(bool repaint) {
    if (!g_frozen) {
        return;
    }

    g_frozen = false;
    if (g_listView) {
        KillTimer(g_listView, kTimerId);
    }

    LOG(L"Freeze ended after %u ms (repaint=%d)",
        GetTickCount() - g_freezeStart, repaint);

    if (repaint) {
        // Redraw each window directly. Starting from the host is not enough:
        // Progman has no redirection surface and SHELLDLL_DefView is a
        // layered child, so a redraw of Progman does not reliably reach the
        // icon list, which would leave stale icons on screen.
        for (HWND hWnd : {g_host, g_defView, g_listView}) {
            if (hWnd) {
                RedrawWindow(hWnd, nullptr, nullptr,
                             RDW_INVALIDATE | RDW_ERASE | RDW_FRAME |
                                 RDW_ALLCHILDREN | RDW_UPDATENOW);
            }
        }
    }
}

// expectCount: item count before the refresh, or -1 to use the current one.
void StartFreeze(const wchar_t* reason, int expectCount = -1) {
    if (!g_listView || g_unloading) {
        return;
    }

    if (g_frozen) {
        LOG(L"Already frozen, extra trigger: %s", reason);
        return;
    }

    g_frozen = true;
    g_sawActivity = false;
    g_freezeStart = GetTickCount();
    g_lastActivity = g_freezeStart;
    g_lastCount = (int)SendMessageW(g_listView, LVM_GETITEMCOUNT, 0, 0);
    g_expectCount = expectCount >= 0 ? expectCount : g_lastCount;
    SetTimer(g_listView, kTimerId, kTimerIntervalMs, nullptr);

    LOG(L"Freeze started: %s (items=%d, before=%d)", reason, g_lastCount,
        g_expectCount);
}

void NoteActivity() {
    if (g_frozen) {
        g_sawActivity = true;
        g_lastActivity = GetTickCount();
    }
}

void OnFreezeTimer() {
    if (!g_frozen) {
        if (g_listView) {
            KillTimer(g_listView, kTimerId);
        }
        return;
    }

    // Catch changes made through the IListView interface, which do not pass
    // through the window procedure.
    int count = (int)SendMessageW(g_listView, LVM_GETITEMCOUNT, 0, 0);
    if (count != g_lastCount) {
        g_lastCount = count;
        NoteActivity();
    }

    DWORD now = GetTickCount();
    DWORD elapsed = now - g_freezeStart;

    bool done = false;
    if (elapsed >= (DWORD)g_settings.maxFreezeMs) {
        LOG(L"Hit maximum freeze time");
        done = true;
    } else if (!g_sawActivity) {
        done = elapsed >= (DWORD)g_settings.startTimeoutMs;
    } else {
        // Don't show an empty list while Explorer is still enumerating.
        bool refilled = g_expectCount <= 0 || g_lastCount > 0;
        done = !g_lvRedrawOff && refilled &&
               now - g_lastActivity >= (DWORD)g_settings.quietMs;
    }

    if (done) {
        EndFreeze(true);
    }
}

// ---------------------------------------------------------------------------
// Subclassing
// ---------------------------------------------------------------------------

bool IsListViewActivityMessage(UINT uMsg) {
    switch (uMsg) {
        case LVM_INSERTITEMA:
        case LVM_INSERTITEMW:
        case LVM_DELETEITEM:
        case LVM_DELETEALLITEMS:
        case LVM_SETITEMCOUNT:
        case LVM_SETITEMA:
        case LVM_SETITEMW:
        case LVM_SETITEMPOSITION:
        case LVM_SETITEMPOSITION32:
        case LVM_ARRANGE:
        case LVM_REDRAWITEMS:
        case LVM_UPDATE:
            return true;
    }
    return false;
}

void Detach(HWND hWnd) {
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, SubclassProc);
}

LRESULT CALLBACK SubclassProc(HWND hWnd,
                              UINT uMsg,
                              WPARAM wParam,
                              LPARAM lParam,
                              DWORD_PTR dwRefData) {
    Role role = (Role)dwRefData;

    if (uMsg == WM_NCDESTROY) {
        if (role == ROLE_LISTVIEW && hWnd == g_listView) {
            EndFreeze(false);
            g_listView = nullptr;
        } else if (role == ROLE_DEFVIEW && hWnd == g_defView) {
            g_defView = nullptr;
        } else if (role == ROLE_HOST && hWnd == g_host) {
            g_host = nullptr;
        }
        Detach(hWnd);
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (g_msgUnfreeze && uMsg == g_msgUnfreeze) {
        EndFreeze(true);
        return 0;
    }

    // While frozen, keep the last frame on screen: validate without drawing.
    // Only the erase that comes from our own empty BeginPaint is skipped.
    // Other erases must go through: the icon list draws its background via
    // its parent (transparent background, double buffering), so skipping
    // those leaves black blocks wherever it draws outside WM_PAINT.
    if (uMsg == WM_ERASEBKGND && g_inSuppressedPaint) {
        return 1;
    }

    if (g_frozen && uMsg == WM_PAINT && !wParam) {
        PAINTSTRUCT ps;
        g_inSuppressedPaint = true;
        BeginPaint(hWnd, &ps);
        g_inSuppressedPaint = false;
        EndPaint(hWnd, &ps);
        return 0;
    }

    if (role == ROLE_LISTVIEW) {
        switch (uMsg) {
            case WM_TIMER:
                if (wParam == kTimerId) {
                    OnFreezeTimer();
                    return 0;
                }
                break;

            case WM_KEYDOWN:
                if (wParam == VK_F5) {
                    StartFreeze(L"F5");
                }
                break;

            case WM_SETREDRAW:
                if (!wParam) {
                    g_lvRedrawOff = true;
                    if (g_countAtRedrawOff < 0) {
                        g_countAtRedrawOff = (int)SendMessageW(
                            hWnd, LVM_GETITEMCOUNT, 0, 0);
                    }
                } else {
                    g_lvRedrawOff = false;
                    // Explorer also turns drawing off around ordinary
                    // changes such as moving an icon; those must not
                    // freeze. Only freeze when drawing comes back with the
                    // list emptied, i.e. a refresh is refilling it. Freeze
                    // before the list view handles the message, so the
                    // repaint it starts is held back too.
                    int before = g_countAtRedrawOff;
                    g_countAtRedrawOff = -1;
                    if (g_settings.freezeOnSetRedraw && !g_frozen &&
                        before > 0) {
                        int count = (int)SendMessageW(hWnd, LVM_GETITEMCOUNT,
                                                      0, 0);
                        if (count == 0 || count * 2 < before) {
                            StartFreeze(L"Drawing back on with list emptied",
                                        before);
                        }
                    }
                }
                NoteActivity();
                break;

            case LVM_DELETEALLITEMS:
                StartFreeze(L"LVM_DELETEALLITEMS");
                NoteActivity();
                break;

            default:
                if (g_frozen && IsListViewActivityMessage(uMsg)) {
                    NoteActivity();
                }
                break;
        }
    } else if (role == ROLE_DEFVIEW) {
        if (uMsg == WM_COMMAND) {
            WORD id = LOWORD(wParam);
            if (id == kCmdRefreshView || id == kCmdRefreshFrame) {
                StartFreeze(L"Refresh command");
            }
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Finding the desktop
// ---------------------------------------------------------------------------

bool ClassIs(HWND hWnd, const wchar_t* name) {
    WCHAR cls[64];
    if (!hWnd || !GetClassNameW(hWnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, name) == 0;
}

bool IsDesktopListView(HWND lv) {
    if (!ClassIs(lv, L"SysListView32")) {
        return false;
    }
    HWND dv = GetParent(lv);
    if (!ClassIs(dv, L"SHELLDLL_DefView")) {
        return false;
    }
    HWND host = GetParent(dv);
    return ClassIs(host, L"Progman") || ClassIs(host, L"WorkerW");
}

// AttachToDesktop runs on the init thread (Wh_ModAfterInit) and on the
// desktop thread (CreateWindowExW hook).
SRWLOCK g_attachLock = SRWLOCK_INIT;

// onlyIfNone: attach only if nothing is attached yet (used from the init
// thread, so it never replaces windows the desktop thread attached).
void AttachToDesktop(HWND lv, bool onlyIfNone) {
    HWND dv = GetParent(lv);
    HWND host = GetParent(dv);

    // Decide and swap the globals under the lock, but subclass after
    // releasing it: subclassing from the init thread sends a message to the
    // desktop thread, which may be waiting on this lock.
    AcquireSRWLockExclusive(&g_attachLock);

    if (g_unloading || lv == g_listView || (onlyIfNone && g_listView)) {
        ReleaseSRWLockExclusive(&g_attachLock);
        return;
    }

    // A freeze on the old list view would otherwise never end: its timer
    // stays on a window we no longer handle. A freeze needs an attached list
    // view, which onlyIfNone callers never replace, so this only ends one on
    // the desktop thread, which owns the timer.
    EndFreeze(true);

    HWND oldLv = g_listView;
    HWND oldDv = g_defView;
    HWND oldHost = g_host;

    g_listView = lv;
    g_defView = dv;
    g_host = host;
    g_lvRedrawOff = false;
    g_countAtRedrawOff = -1;

    ReleaseSRWLockExclusive(&g_attachLock);

    // Drop any old windows we were attached to.
    if (oldLv && IsWindow(oldLv)) {
        Detach(oldLv);
    }
    if (oldDv && oldDv != dv && IsWindow(oldDv)) {
        Detach(oldDv);
    }
    if (oldHost && oldHost != host && IsWindow(oldHost)) {
        Detach(oldHost);
    }

    WindhawkUtils::SetWindowSubclassFromAnyThread(host, SubclassProc,
                                                  ROLE_HOST);
    WindhawkUtils::SetWindowSubclassFromAnyThread(dv, SubclassProc,
                                                  ROLE_DEFVIEW);
    WindhawkUtils::SetWindowSubclassFromAnyThread(lv, SubclassProc,
                                                  ROLE_LISTVIEW);

    LOG(L"Attached to desktop: lv=%p defview=%p host=%p", lv, dv, host);
}

BOOL CALLBACK FindDesktopEnumProc(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != GetCurrentProcessId()) {
        return TRUE;
    }
    if (!ClassIs(hWnd, L"Progman") && !ClassIs(hWnd, L"WorkerW")) {
        return TRUE;
    }
    HWND dv = FindWindowExW(hWnd, nullptr, L"SHELLDLL_DefView", nullptr);
    if (!dv) {
        return TRUE;
    }
    HWND lv = FindWindowExW(dv, nullptr, L"SysListView32", nullptr);
    if (!lv) {
        return TRUE;
    }
    *(HWND*)lParam = lv;
    return FALSE;
}

HWND FindDesktopListView() {
    HWND lv = nullptr;
    EnumWindows(FindDesktopEnumProc, (LPARAM)&lv);
    return lv;
}

// Catch the desktop icon list when Explorer (re)creates it.
using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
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
                                 LPVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);

    if (hWnd && hWndParent && !g_unloading && IsDesktopListView(hWnd)) {
        AttachToDesktop(hWnd, false);
    }

    return hWnd;
}

// ---------------------------------------------------------------------------
// Mod lifecycle
// ---------------------------------------------------------------------------

void LoadSettings() {
    g_settings.quietMs = Wh_GetIntSetting(L"quietMs");
    g_settings.startTimeoutMs = Wh_GetIntSetting(L"startTimeoutMs");
    g_settings.maxFreezeMs = Wh_GetIntSetting(L"maxFreezeMs");
    g_settings.freezeOnSetRedraw = Wh_GetIntSetting(L"freezeOnSetRedraw");
    g_settings.debugLog = Wh_GetIntSetting(L"debugLog");

    if (g_settings.quietMs < 0) g_settings.quietMs = 0;
    if (g_settings.startTimeoutMs < 50) g_settings.startTimeoutMs = 50;
    if (g_settings.maxFreezeMs < 100) g_settings.maxFreezeMs = 100;
    if (g_settings.maxFreezeMs > 10000) g_settings.maxFreezeMs = 10000;
}

BOOL Wh_ModInit() {
    LoadSettings();

    g_msgUnfreeze =
        RegisterWindowMessageW(L"Windhawk_DesktopRefreshNoFlash_Unfreeze");

    Wh_SetFunctionHook((void*)CreateWindowExW, (void*)CreateWindowExW_Hook,
                       (void**)&CreateWindowExW_Original);

    return TRUE;
}

void Wh_ModAfterInit() {
    HWND lv = FindDesktopListView();
    if (lv) {
        AttachToDesktop(lv, true);
    } else {
        LOG(L"Desktop not found yet, waiting for it to be created");
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
}

void Wh_ModUninit() {
    // Unfreeze on the desktop thread (it owns the timer), then detach.
    if (g_listView && IsWindow(g_listView)) {
        DWORD_PTR result;
        SendMessageTimeoutW(g_listView, g_msgUnfreeze, 0, 0,
                            SMTO_ABORTIFHUNG, 1000, &result);
        Detach(g_listView);
    }
    if (g_defView && IsWindow(g_defView)) {
        Detach(g_defView);
    }
    if (g_host && IsWindow(g_host)) {
        Detach(g_host);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
