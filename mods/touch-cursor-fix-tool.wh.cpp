// ==WindhawkMod==
// @id              touch-cursor-fix-tool
// @name            Touch Cursor Fix (Touchscreen Multi-Monitor)
// @description     Returns the mouse cursor to its previous position after touchscreen input.
// @version         1.1.1
// @author          vinicius-caputo
// @github          https://github.com/vinicius-caputo
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- restoreDelayMs: 30
  $name: Atraso para retornar (milissegundos)
  $description: Tempo após o último toque. Valores entre 15 e 1000.
- restoreFocus: true
  $name: Restaurar também o foco da janela anterior
  $description: Ative para voltar à janela que estava em foco antes do toque.
*/
// ==/WindhawkModSettings==


// ==WindhawkModReadme==
/*
# Touch Cursor Fix

An adaptation of the original [TouchCursorFix 1.3.0](https://github.com/kylepelham/TouchCursorFix)
by Kyle Pelham, preserving its Raw Input digitizer detection and cursor-jump
detection on the touchscreen monitor.

Remembers the last mouse position outside the touchscreen and returns the cursor
there after touch input. It keeps checking for 3 seconds in case Windows or an
application moves the cursor back. Moving the physical mouse cancels a pending
return. As in the original, deliberately moving the mouse onto the touchscreen
suspends restoration until the mouse leaves that screen.

Optional focus restoration returns to the previously focused window and can help
when an application confines the cursor.

Use Windhawk's logging option for this mod to see detected touch monitors and
cursor restoration attempts.
*/
// ==/WindhawkModReadme==


// Adapted from TouchCursorFix 1.3.0 by Kyle Pelham.
/*
MIT License
Copyright (c) 2026 Kyle Pelham
Copyright (c) 2026 vinicius-caputo

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shellapi.h>
#include <stdio.h>
#include <wchar.h>

#ifndef RIDEV_PAGEONLY
#define RIDEV_PAGEONLY 0x00000020
#endif


#define WM_SETTINGS_CHANGED (WM_APP + 3)
#define WM_TELEPORT (WM_APP + 2)   // hook saw a touch-like cursor teleport
#define TIMER_ID     1
#define TIMER_REHOOK 2

#define HIST        256     // cursor-position history (power of two)
#define POLL_MS     10      // timer cadence while a touch is in progress
#define RESTORE_MS  30      // snap back this long after the last touch signal
#define SEQ_GAP_MS  300     // gap (ms) that begins a new touch "sequence"
#define MAX_SEQ_MS  1500    // hard cap on how long one sequence can stay alive
#define SUPPRESS_MS 400     // ignore foreground changes during/just after a touch
#define REHOOK_MS   60000   // hook-health watchdog cadence
#define SNAP_WIN_MS 3000    // keep re-snapping this long: Windows pins the cursor to the
                            // touch point until the synthesized click is fully delivered,
                            // which takes SECONDS for slow targets (VMware)
#define GUARD_MS    800     // undo late synthesized moves/VM warps this long after a restore
#define TELEPORT_PX 400     // one-event non-injected jump >= this = touch, not a mouse
#define SEAM_PX     16      // treat this margin around the touch monitor as touch land too

static const wchar_t* APP_NAME = L"TouchCursorFix";

static HINSTANCE       g_hInst;
static HWND            g_hwnd;
static HHOOK           g_mouseHook;
static HWINEVENTHOOK   g_winHook;

// --- cursor history (written by the mouse hook) ---
static POINT             g_hp[HIST];
static DWORD             g_ht[HIST];
static volatile unsigned g_hidx;

// --- touch monitors (from GetPointerDevices), stored as inflated RECTs so the
// --- seam column can never be misclassified as "home" ---
static RECT g_touchRects[8];
static int  g_touchMonCount;
static BOOL g_lastOnTouch;          // previous hook event was on touch land

// --- "home" = last cursor position NOT on a touch monitor ---
static POINT g_homePos;
static DWORD g_homeTime;
static BOOL  g_haveHome;
static BOOL  g_userOnTouch;         // user moved onto the touch monitor deliberately

// --- touch state ---
static volatile DWORD g_lastTouchTick;
static DWORD          g_seqStart;
static volatile LONG  g_pending;
static volatile LONG  g_timerOn;
static POINT          g_anchor;
static BOOL           g_haveAnchor;
static HWND           g_restoreFg;
static DWORD          g_snapUntil;  // keep re-snapping until this tick (0 = idle)
static BOOL           g_snapDone;   // current snap window already succeeded
static BOOL           g_ungrabSent; // Ctrl+Alt already sent this window
static DWORD          g_guardUntil;
static volatile LONG  g_warped;     // injected event yanked the cursor onto touch land mid-guard
static DWORD          g_tpTime;       // teleport trigger: event time
static volatile LONG  g_parked;       // foreign injected placement onto touch land (any time)
static volatile DWORD g_mouseRawTick; // last RELATIVE mouse raw input = user's hand on the mouse

// --- foreground tracking (pre-touch window) ---
static HWND            g_realForeground;
static volatile DWORD  g_suppressFgUntil;

// --- settings ---
static BOOL g_restoreFocus = TRUE;
static DWORD g_restoreDelayMs = RESTORE_MS;

static void CancelRestoration() {
    g_pending = 0;
    g_snapUntil = 0;
    g_guardUntil = 0;
    g_warped = 0;
    g_parked = 0;
    g_haveAnchor = FALSE;
    g_restoreFg = nullptr;
    if (g_timerOn) KillTimer(g_hwnd, TIMER_ID);
    g_timerOn = 0;
}

static void LoadSettings();

// ---------------------------------------------------------------------------

// Which monitor(s) belong to integrated touch/pen digitizers. Rects (not
// HMONITORs): handle-compares go stale on display changes and are ambiguous in
// the seam column - a rect with a seam margin is unambiguous.
static void RefreshTouchMonitors() {
    int old = g_touchMonCount;
    g_touchMonCount = 0;
    UINT32 n = 0;
    if (GetPointerDevices(&n, nullptr) && n) {
        POINTER_DEVICE_INFO info[16];
        if (n > 16) n = 16;
        if (GetPointerDevices(&n, info)) {
            for (UINT32 i = 0; i < n && g_touchMonCount < 8; ++i) {
                if ((info[i].pointerDeviceType == POINTER_DEVICE_TYPE_TOUCH ||
                     info[i].pointerDeviceType == POINTER_DEVICE_TYPE_INTEGRATED_PEN) &&
                    info[i].monitor) {
                    MONITORINFO mi = { sizeof(mi), {}, {}, 0 };
                    if (GetMonitorInfoW(info[i].monitor, &mi)) {
                        InflateRect(&mi.rcMonitor, SEAM_PX, SEAM_PX);
                        g_touchRects[g_touchMonCount++] = mi.rcMonitor;
                    }
                }
            }
        }
    }
    if (g_touchMonCount != old) {
        Wh_Log(L"touch monitors: %d", g_touchMonCount);
        for (int i = 0; i < g_touchMonCount; ++i)
            Wh_Log(L"  touch rect: (%ld,%ld)-(%ld,%ld) incl. %dpx margin",
                   g_touchRects[i].left, g_touchRects[i].top,
                   g_touchRects[i].right, g_touchRects[i].bottom, SEAM_PX);
    }
}

static BOOL OnTouchMon(POINT pt) {
    for (int i = 0; i < g_touchMonCount; ++i)
        if (PtInRect(&g_touchRects[i], pt)) return TRUE;
    return FALSE;
}

// ---------------------------------------------------------------------------

// Mouse hook: records positions, tracks "home", and classifies events. All
// decisions here are a handful of compares; real work happens on the timer.
static LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const MSLLHOOKSTRUCT* m = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        unsigned prevI = (g_hidx - 1) & (HIST - 1);
        POINT prev  = g_hp[prevI];
        DWORD prevT = g_ht[prevI];
        unsigned i = g_hidx++ & (HIST - 1);
        g_hp[i] = m->pt;
        g_ht[i] = m->time;          // event timestamp, no syscall

        BOOL injected   = (m->flags & LLMHF_INJECTED) != 0;
        BOOL onTouch    = OnTouchMon(m->pt);
        BOOL wasOnTouch = g_lastOnTouch;
        g_lastOnTouch   = onTouch;
        // Ground truth: RELATIVE mouse raw input within the last 60 ms means the
        // user's hand is on the mouse. Touch synthesis and programmatic warps
        // never produce relative mouse raw input, so this cannot be faked.
        BOOL mouseDriven = g_mouseRawTick && (DWORD)(m->time - g_mouseRawTick) < 60;

        LONGLONG dx = (LONGLONG)m->pt.x - prev.x, dy = (LONGLONG)m->pt.y - prev.y;
        LONGLONG d2 = dx * dx + dy * dy;
        // Only synthesis teleports; a mouse being driven is just moving fast.
        BOOL jump = !injected && !mouseDriven && prevT &&
                    (d2 >= TELEPORT_PX * TELEPORT_PX ||
                     (onTouch && !wasOnTouch && d2 >= 100 * 100));

        if (!onTouch) {
            // Home must be a REAL on-screen position: the LL hook can report
            // unclamped coords (x=-1 while pushing against a boundary), and the
            // desktop has dead zones next to a small touch monitor (XENEON Edge
            // is 2560x720 in a 1440-tall desktop). Teleports are never home.
            if (!jump && MonitorFromPoint(m->pt, MONITOR_DEFAULTTONULL)) {
                g_homePos = m->pt; g_homeTime = m->time; g_haveHome = TRUE;
            }
            g_userOnTouch = FALSE;
        } else if (mouseDriven && !injected && d2 > 0) {
            // The physical mouse is moving on touch land: the user came here on
            // purpose. Stand down instantly and abort anything in flight.
            g_userOnTouch = TRUE;
            CancelRestoration();
        } else if (jump) {
            // Touch trigger #2: synthesized tap-move landed on the touch monitor.
            // Works even when the tap's raw input is swallowed (VMware windows).
            g_tpTime = m->time;
            PostMessageW(g_hwnd, WM_TELEPORT, 0, 0);
        } else if (!injected) {
            if (g_pending && (LONG)(m->time - g_seqStart) < MAX_SEQ_MS && d2 > 0)
                g_lastTouchTick = m->time;           // finger drag keeps the sequence alive
        } else if (!g_userOnTouch && !g_pending) {
            // Injected event ON the touch monitor (VM warp / foreign SetCursorPos).
            // A programmatic placement of the cursor onto touch land is NEVER
            // legitimate unless the user walked there - whenever it happens.
            if ((LONG)(m->time - g_guardUntil) < 0) {
                InterlockedExchange(&g_warped, 1);       // fresh: guard re-restores focus too
            } else if (!g_snapUntil) {
                // Late park, after all our windows closed (VMware can take many
                // seconds to finish digesting a tap): reopen a snap window.
                InterlockedExchange(&g_parked, 1);
                if (!g_timerOn) { SetTimer(g_hwnd, TIMER_ID, POLL_MS, nullptr); g_timerOn = 1; }
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

// Windows silently removes a LL hook whose callback ever blows the hook timeout
// (heavy stall, debugger, ...). Once a minute: if the cursor sits somewhere the
// ring buffer never saw AND nothing was recorded for 5s+, assume the hook is dead
// and re-install it.
static void RehookIfDead() {
    POINT cur;
    if (!GetCursorPos(&cur)) return;
    unsigned newest = (g_hidx - 1) & (HIST - 1);
    if (g_mouseHook) {
        if (cur.x == g_hp[newest].x && cur.y == g_hp[newest].y) return;   // hook is current
        if ((LONG)(GetTickCount() - g_ht[newest]) < 5000) return;         // recorded recently
        UnhookWindowsHookEx(g_mouseHook);
    }
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseProc, g_hInst, 0);  // null -> retried next minute
    Wh_Log(L"REHOOK -> %p", (void*)g_mouseHook);
    unsigned i = g_hidx++ & (HIST - 1);                                   // reseed history
    g_hp[i] = cur; g_ht[i] = GetTickCount();
}

// Common touch bookkeeping for both triggers (raw input + teleport fallback).
static void TouchSeen(DWORD evt, const wchar_t* src) {
    if (g_userOnTouch) return;                             // user owns touch land right now
    if (!g_haveAnchor || evt - g_lastTouchTick > SEQ_GAP_MS) {              // new touch sequence
        if (!g_haveHome || OnTouchMon(g_homePos)) {
            Wh_Log(L"SEQ skip (%ls): no valid home", src);
            return;                                        // nowhere sane to snap to
        }
        g_anchor     = g_homePos;                          // last real off-touch position
        g_haveAnchor = TRUE;
        g_restoreFg  = g_realForeground;                   // pre-touch window
        g_seqStart   = evt;
        Wh_Log(L"SEQ start (%ls) anchor=(%ld,%ld) lag=%ldms fg=%p", src,
               g_anchor.x, g_anchor.y, (LONG)(GetTickCount() - evt), (void*)g_restoreFg);
    }
    g_lastTouchTick = evt;
    g_suppressFgUntil = GetTickCount() + SUPPRESS_MS;
    InterlockedExchange(&g_pending, 1);
    if (!g_timerOn) { SetTimer(g_hwnd, TIMER_ID, POLL_MS, nullptr); g_timerOn = 1; }
}

// Track the foreground window, ignoring the change the touch itself causes.
static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                  LONG, LONG, DWORD, DWORD) {
    if (event == EVENT_SYSTEM_FOREGROUND && hwnd && hwnd != g_hwnd) {
        if ((LONG)(GetTickCount() - g_suppressFgUntil) >= 0)   // not during/just after a touch
            g_realForeground = hwnd;
    }
}

// Restore a window to the foreground reliably (no global setting changes).
static void RestoreForeground(HWND target) {
    if (!target || !IsWindow(target)) return;
    HWND fg = GetForegroundWindow();
    if (fg == target) return;
    DWORD me  = GetCurrentThreadId();
    DWORD fgT = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    DWORD tgT = GetWindowThreadProcessId(target, nullptr);
    if (fgT && fgT != me) AttachThreadInput(me, fgT, TRUE);
    if (tgT && tgT != me) AttachThreadInput(me, tgT, TRUE);
    SetForegroundWindow(target);
    BringWindowToTop(target);
    if (tgT && tgT != me) AttachThreadInput(me, tgT, FALSE);
    if (fgT && fgT != me) AttachThreadInput(me, fgT, FALSE);
}

// Snap the cursor to `a`, defeating a foreign cursor grab if needed. If another
// app (VMware, a game) holds a ClipCursor rect that excludes the anchor, a plain
// SetCursorPos would clamp to the clip edge and pin the cursor there - clear the
// clip first, and report whether the cursor actually reached the anchor's monitor
// (so the caller can retry while the grabber asynchronously lets go).
// Move the cursor via a REAL injected mouse event. Unlike SetCursorPos (a bare
// position poke that the pointer stack overrides while a touch interaction is
// unresolved), SendInput goes through the input pipeline and switches the active
// pointing device back to the mouse - breaking the touch pin.
static void InjectMove(POINT a) {
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN), vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN), vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (vw <= 1 || vh <= 1) return;
    INPUT in = {};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_VIRTUALDESK;
    in.mi.dx = MulDiv(a.x - vx, 65535, vw - 1);
    in.mi.dy = MulDiv(a.y - vy, 65535, vh - 1);
    SendInput(1, &in, sizeof(in));
}

static int TrySnap(POINT a) {       // 1 = ok, 0 = overridden/pinned, -1 = clip blocked
    RECT c;
    if (GetClipCursor(&c) && !PtInRect(&c, a)) {
        ClipCursor(nullptr);                                   // release foreign clip
        if (GetClipCursor(&c) && !PtInRect(&c, a)) return -1;  // re-asserted / elevated owner
    }
    SetCursorPos(a.x, a.y);
    POINT p;
    if (!GetCursorPos(&p)) return 0;
    if (p.x == a.x && p.y == a.y) return 1;
    InjectMove(a);                  // position poke was overridden: use real input
    if (!GetCursorPos(&p)) return 0;
    return (p.x == a.x && p.y == a.y) ? 1 : 0;
}

// Is the foreground window owned by the given exe (basename, case-insensitive)?
static BOOL FgIsExe(const wchar_t* name) {
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    if (!pid) return FALSE;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return FALSE;
    wchar_t exe[MAX_PATH]; DWORD n = MAX_PATH;
    BOOL ok = QueryFullProcessImageNameW(h, 0, exe, &n);
    CloseHandle(h);
    if (!ok) return FALSE;
    const wchar_t* base = exe;
    for (const wchar_t* s = exe; *s; ++s) if (*s == L'\\') base = s + 1;
    return lstrcmpiW(base, name) == 0;
}

// VMware's hard mouse grab (VM without Tools) re-asserts its ClipCursor faster
// than we can clear it - but Ctrl+Alt is VMware's own designed ungrab hotkey.
static void SendCtrlAlt() {
    INPUT in[4] = {};
    in[0].type = INPUT_KEYBOARD; in[0].ki.wVk = VK_CONTROL;
    in[1].type = INPUT_KEYBOARD; in[1].ki.wVk = VK_MENU;
    in[2].type = INPUT_KEYBOARD; in[2].ki.wVk = VK_MENU;    in[2].ki.dwFlags = KEYEVENTF_KEYUP;
    in[3].type = INPUT_KEYBOARD; in[3].ki.wVk = VK_CONTROL; in[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(4, in, sizeof(INPUT));
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {

    switch (msg) {
    case WM_SETTINGS_CHANGED:
        LoadSettings();
        return 0;

    case WM_INPUT: {
        // Mouse raw input = "hand on mouse" signal; digitizer raw input = touch
        // trigger #1. GetMessageTime = queue timestamp (immune to delivery lag).
        RAWINPUTHEADER hdr; UINT hsz = sizeof(hdr);
        if (GetRawInputData((HRAWINPUT)l, RID_HEADER, &hdr, &hsz, sizeof(RAWINPUTHEADER)) != (UINT)-1) {
            if (hdr.dwType == RIM_TYPEMOUSE) {
                alignas(RAWINPUT) BYTE buf[sizeof(RAWINPUT) + 32]; UINT sz = sizeof(buf);
                if (GetRawInputData((HRAWINPUT)l, RID_INPUT, buf, &sz, sizeof(RAWINPUTHEADER)) != (UINT)-1) {
                    const RAWINPUT* ri = reinterpret_cast<const RAWINPUT*>(buf);
                    if (!(ri->data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE) &&
                        (ri->data.mouse.lLastX || ri->data.mouse.lLastY)) {
                        g_mouseRawTick = (DWORD)GetMessageTime();
                        // Do not fight the physical mouse on any monitor.
                        CancelRestoration();
                    }
                }
            } else if (hdr.dwType == RIM_TYPEHID) {
                TouchSeen((DWORD)GetMessageTime(), L"rawinput");    // digitizer = touch/pen
            }
        }
        return DefWindowProcW(hwnd, msg, w, l);            // raw-input cleanup
    }

    case WM_TELEPORT:
        TouchSeen(g_tpTime, L"teleport");
        return 0;

    case WM_TIMER:
        if (w == TIMER_REHOOK) { RehookIfDead(); RefreshTouchMonitors(); return 0; }
        if (g_pending && (GetTickCount() - g_lastTouchTick) >= g_restoreDelayMs) {
            InterlockedExchange(&g_pending, 0);
            // Focus FIRST: a VM/game that grabbed the cursor releases its grab
            // (and its ClipCursor) once it loses the foreground.
            if (g_restoreFocus) RestoreForeground(g_restoreFg);
            g_snapUntil  = g_haveAnchor ? GetTickCount() + SNAP_WIN_MS : 0;
            g_snapDone   = !g_haveAnchor;
            g_ungrabSent = FALSE;
            g_guardUntil = GetTickCount() + GUARD_MS;
            InterlockedExchange(&g_warped, 0);
            g_suppressFgUntil = GetTickCount() + SUPPRESS_MS;
            Wh_Log(L"RESTORE anchor=(%ld,%ld) fg=%p", g_anchor.x, g_anchor.y, (void*)g_restoreFg);
        }
        if (!g_pending) {
            if (g_parked) {
                InterlockedExchange(&g_parked, 0);
                if (g_haveHome && !g_userOnTouch && !OnTouchMon(g_homePos)) {
                    g_anchor = g_homePos; g_haveAnchor = TRUE;
                    g_snapUntil  = GetTickCount() + SNAP_WIN_MS;
                    g_snapDone   = FALSE;
                    g_ungrabSent = FALSE;
                    Wh_Log(L"PARK detected -> snap window reopened anchor=(%ld,%ld)",
                           g_anchor.x, g_anchor.y);
                }
            }
            if (g_snapUntil && g_userOnTouch) {            // user took over - stand down
                Wh_Log(L"SNAP canceled (user moving on touch land)");
                g_snapUntil = 0;
            }
            if (g_snapUntil) {
                if ((LONG)(GetTickCount() - g_snapUntil) >= 0) {
                    if (!g_snapDone) Wh_Log(L"SNAP window expired (cursor still held)");
                    g_snapUntil = 0;
                } else {
                    // Windows pins the cursor to the touch point until the tap's
                    // synthesized click is fully delivered (seconds, for slow
                    // targets like VMware). Poll: whenever the cursor sits on
                    // touch land, snap it home again - until it finally sticks.
                    POINT p;
                    if (GetCursorPos(&p) && p.x == g_anchor.x && p.y == g_anchor.y) {
                        if (!g_snapDone) { Wh_Log(L"SNAP ok"); g_snapDone = TRUE; }
                    } else {
                        if (g_snapDone) { Wh_Log(L"SNAP re-engaged (cursor pulled back)"); g_snapDone = FALSE; }
                        int r = TrySnap(g_anchor);
                        if (r == 1) { Wh_Log(L"SNAP ok"); g_snapDone = TRUE; }
                        else if (r == -1 && !g_ungrabSent && FgIsExe(L"vmware.exe")) {
                            Wh_Log(L"SNAP clip-blocked by VMware grab -> sending Ctrl+Alt ungrab");
                            SendCtrlAlt();
                            g_ungrabSent = TRUE;
                        }
                    }
                }
            }
            if (g_warped) {
                // A VM warp / foreign injected move yanked the cursor onto the
                // touch monitor right after our restore: put focus back too.
                InterlockedExchange(&g_warped, 0);
                Wh_Log(L"GUARD re-restore");
                if (g_restoreFocus) RestoreForeground(g_restoreFg);
                g_suppressFgUntil = GetTickCount() + SUPPRESS_MS;
            }
            if (!g_snapUntil && (LONG)(GetTickCount() - g_guardUntil) >= 0) {
                g_restoreFg = nullptr;                     // all windows over - back to sleep
                KillTimer(g_hwnd, TIMER_ID); g_timerOn = 0;
            }
        }
        return 0;

    case WM_DISPLAYCHANGE:
        CancelRestoration();
        RefreshTouchMonitors();
        g_haveHome = g_haveHome && !OnTouchMon(g_homePos) &&
                     MonitorFromPoint(g_homePos, MONITOR_DEFAULTTONULL);
        return 0;

    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        if (g_mouseHook) { UnhookWindowsHookEx(g_mouseHook); g_mouseHook = nullptr; }
        if (g_winHook)   { UnhookWinEvent(g_winHook); g_winHook = nullptr; }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, w, l);
}

static HANDLE g_workerThread;
static HANDLE g_readyEvent;
static HANDLE g_stopEvent;
static bool g_initialized;

static void LoadSettings() {
    CancelRestoration();
    g_restoreFocus = Wh_GetIntSetting(L"restoreFocus") != 0;
    int delay = Wh_GetIntSetting(L"restoreDelayMs");
    g_restoreDelayMs = delay < 15 ? 15 : delay > 1000 ? 1000 : delay;
    Wh_Log(L"SETTINGS: focus=%d delay=%lu", g_restoreFocus, g_restoreDelayMs);
}

static DWORD WINAPI WorkerThread(LPVOID) {
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&WndProc), &g_hInst)) {
        SetEvent(g_readyEvent);
        return 1;
    }
    using SetThreadDpi_t = DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);
    auto setDpi = reinterpret_cast<SetThreadDpi_t>(GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"));
    if (setDpi) setDpi(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = L"WindhawkTouchCursorFixWnd";
    if (!RegisterClassW(&wc)) {
        SetEvent(g_readyEvent);
        return 1;
    }
    g_hwnd = CreateWindowExW(0, wc.lpszClassName, APP_NAME, 0,
                            0, 0, 0, 0, nullptr, nullptr, g_hInst, nullptr);
    if (g_hwnd) {
        LoadSettings();
        RefreshTouchMonitors();

        // seed history + home + foreground with current state
        {
            POINT p = {};
            BOOL havePosition = GetCursorPos(&p);
            g_hp[0] = p; g_ht[0] = GetTickCount(); g_hidx = 1;
            g_lastOnTouch = OnTouchMon(p);
            g_userOnTouch = g_lastOnTouch;
            if (g_lastOnTouch) {   // started with cursor on touch land: home = primary center
                g_homePos.x = GetSystemMetrics(SM_CXSCREEN) / 2;
                g_homePos.y = GetSystemMetrics(SM_CYSCREEN) / 2;
            } else {
                g_homePos = p;
            }
            g_homeTime = GetTickCount();
            g_haveHome = havePosition && !OnTouchMon(g_homePos);
        }
        g_realForeground = GetForegroundWindow();

        RAWINPUTDEVICE mouse = {0x01, 0x02, RIDEV_INPUTSINK, g_hwnd};
        BOOL mouseInput = RegisterRawInputDevices(&mouse, 1, sizeof(mouse));
        RAWINPUTDEVICE digitizers[3] = {
            {0x0D, 0x04, RIDEV_INPUTSINK, g_hwnd},
            {0x0D, 0x02, RIDEV_INPUTSINK, g_hwnd},
            {0x0D, 0x01, RIDEV_INPUTSINK, g_hwnd}
        };
        BOOL touchInput = RegisterRawInputDevices(digitizers, ARRAYSIZE(digitizers), sizeof(digitizers[0]));
        if (!touchInput) {
            RAWINPUTDEVICE page = {0x0D, 0, RIDEV_PAGEONLY | RIDEV_INPUTSINK, g_hwnd};
            touchInput = RegisterRawInputDevices(&page, 1, sizeof(page));
        }
        Wh_Log(L"INPUT: raw mouse=%d raw digitizer=%d touch monitors=%d",
               mouseInput, touchInput, g_touchMonCount);

        g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseProc, g_hInst, 0);
        g_winHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
            nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        g_initialized = g_mouseHook && SetTimer(g_hwnd, TIMER_REHOOK, REHOOK_MS, nullptr);
    }
    Wh_Log(L"INIT: ready=%d hook=%p window=%p error=%lu",
           g_initialized, g_mouseHook, g_hwnd, GetLastError());
    SetEvent(g_readyEvent);

    bool running = g_initialized;
    while (running) {
        DWORD result = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE, QS_ALLINPUT);
        if (result != WAIT_OBJECT_0 + 1) break;
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT || WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
                running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (g_mouseHook) { UnhookWindowsHookEx(g_mouseHook); g_mouseHook = nullptr; }
    if (g_winHook) { UnhookWinEvent(g_winHook); g_winHook = nullptr; }
    CancelRestoration();
    if (g_hwnd) DestroyWindow(g_hwnd);
    UnregisterClassW(wc.lpszClassName, g_hInst);
    return 0;
}

void WhTool_ModUninit() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_workerThread) {
        // Never unload the DLL while its hook/thread can still execute.
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_readyEvent) CloseHandle(g_readyEvent);
    if (g_stopEvent) CloseHandle(g_stopEvent);
    g_readyEvent = g_stopEvent = nullptr;
}

BOOL WhTool_ModInit() {
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_readyEvent && g_stopEvent) {
        g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    }
    if (g_workerThread) {
        HANDLE waits[] = {g_readyEvent, g_workerThread};
        if (WaitForMultipleObjects(2, waits, FALSE, 10000) == WAIT_OBJECT_0 && g_initialized) {
            Wh_Log(L"Touch Cursor Fix initialized");
            return TRUE;
        }
    }
    WhTool_ModUninit();
    return FALSE;
}

void WhTool_ModSettingsChanged() {
    // Apply settings on the worker: no data races with a running hook/timer.
    PostMessageW(g_hwnd, WM_SETTINGS_CHANGED, 0, 0);
}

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
