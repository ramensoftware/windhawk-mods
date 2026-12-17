// ==WindhawkMod==
// @id              touch-cursor-fix-tool
// @name            Touch Cursor Fix (Touchscreen Multi-Monitor)
// @description     Returns the mouse cursor to its previous position after touchscreen input.
// @version         1.1.2
// @author          vinicius-caputo
// @github          https://github.com/vinicius-caputo
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- restoreDelayMs: 30
  $name: Cursor return delay (milliseconds)
  $description: Time after the last touch before the cursor returns. Values between 15 and 1000.
  $name:pt-BR: Atraso para retornar (milissegundos)
  $description:pt-BR: Tempo após o último toque para o cursor voltar. Valores entre 15 e 1000.
- restoreFocus: true
  $name: Restore focus to the previous window
  $description: Return keyboard focus to the window that had it before the touch.
  $name:pt-BR: Restaurar o foco da janela anterior
  $description:pt-BR: Devolve o foco do teclado à janela que o tinha antes do toque.
- releaseCursorConfinement: false
  $name: Release cursor confinement
  $description: Let the mod clear another app's cursor confinement when it blocks the return.
  $name:pt-BR: Liberar o confinamento do cursor
  $description:pt-BR: Permite liberar o cursor quando outro aplicativo impede o retorno.
- vmwareUngrab: false
  $name: Release VMware's mouse grab with Ctrl+Alt
  $description: Enable only if Ctrl+Alt is still the VMware release shortcut. The guest may receive these keys.
  $name:pt-BR: Liberar a captura do mouse do VMware com Ctrl+Alt
  $description:pt-BR: Ative somente se Ctrl+Alt ainda for o atalho de liberação do VMware. O sistema convidado pode receber essas teclas.
*/
// ==/WindhawkModSettings==


// ==WindhawkModReadme==
/*
# Touch Cursor Fix

An adaptation of the original [TouchCursorFix 1.3.0](https://github.com/kylepelham/TouchCursorFix)
by Kyle Pelham, preserving its Raw Input digitizer detection and cursor-jump
detection on the touchscreen monitor.

On a multi-monitor setup, the mod returns the cursor to its last mouse position
outside the touchscreen. It retries for up to 3 seconds and can correct a delayed
move back to the touchscreen within 6 seconds of the last detected touch. Moving
the physical mouse cancels a pending return. Moving the mouse onto the touchscreen
suspends restoration until it leaves that screen.

Focus restoration is enabled by default. Turn it off if you tap a window on the
touchscreen and want to keep typing there.

Two options for apps that capture the cursor are off by default:

- **Release cursor confinement** can clear another app's cursor restriction
  when it blocks the return.
- **Release VMware's mouse grab with Ctrl+Alt** can send VMware's default release
  shortcut in Workstation or Player if the cursor is still confined. Keep this
  off if you changed the shortcut, since the guest may receive those keys.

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

#include <windows.h>
#include <shellapi.h>
#include <algorithm>
#include <stdio.h>
#include <vector>
#include <wchar.h>


#define WM_SETTINGS_CHANGED (WM_APP + 3)
#define WM_TELEPORT (WM_APP + 2)   // hook saw a touch-like cursor teleport
#define TIMER_ID     1
#define TIMER_REHOOK 2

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
#define LATE_PARK_MS 6000   // absolute cutoff measured from the last touch
#define TELEPORT_PX 400     // one-event non-injected jump >= this = touch, not a mouse
#define SEAM_PX     16      // treat this margin around the touch monitor as touch land too

static const wchar_t* APP_NAME = L"TouchCursorFix";
static constexpr ULONG_PTR FOCUS_INPUT_TAG = 0x54434658;
static constexpr ULONG_PTR TABLET_SIGNATURE = 0xFF515700;
static constexpr ULONG_PTR TABLET_SIGNATURE_MASK = 0xFFFFFF00;
static constexpr ULONG_PTR TABLET_TOUCH_FLAG = 0x80;

static HINSTANCE       g_hInst;
static HWND            g_hwnd;
static HHOOK           g_mouseHook;
static HWINEVENTHOOK   g_winHook;

// The worker thread owns this state and runs the hooks and message loop.
static POINT g_lastMousePoint;
static DWORD g_lastMouseTime;

struct TouchDevice {
    HANDLE handle;
    RECT monitorRect;
};

static std::vector<TouchDevice> g_touchDevices;
static BOOL g_lastOnTouch;          // previous hook event was on touch land

// --- "home" = last cursor position NOT on a touch monitor ---
static POINT g_homePos;
static BOOL  g_haveHome;
static BOOL  g_userOnTouch;         // user moved onto the touch monitor deliberately

// --- touch state ---
static DWORD          g_lastTouchTick;
static DWORD          g_seqStart;
static bool           g_pending;
static bool           g_timerOn;
static POINT          g_anchor;
static BOOL           g_haveAnchor;
static HWND           g_restoreFg;
static ULONGLONG      g_snapUntil;  // keep re-snapping until this tick (0 = idle)
static BOOL           g_snapDone;   // current snap window already succeeded
static BOOL           g_ungrabSent; // Ctrl+Alt already sent this window
static ULONGLONG      g_guardUntil;
static ULONGLONG      g_lateParkUntil;
static bool           g_warped;     // injected move onto touch land mid-guard
static DWORD          g_tpTime;       // teleport trigger: event time
static bool           g_parked;       // recent touch followed by an injected move onto touch land
static DWORD          g_mouseRawTick; // last relative raw mouse input

// --- foreground tracking (pre-touch window) ---
static HWND            g_realForeground;
static ULONGLONG       g_suppressFgUntil;

// --- settings ---
static BOOL g_restoreFocus = TRUE;
static bool g_releaseCursorConfinement;
static bool g_vmwareUngrab;
static DWORD g_restoreDelayMs = RESTORE_MS;

static void CancelRestoration() {
    g_pending = false;
    g_snapUntil = 0;
    g_guardUntil = 0;
    g_lateParkUntil = 0;
    g_warped = false;
    g_parked = false;
    g_haveAnchor = FALSE;
    g_restoreFg = nullptr;
    if (g_timerOn) KillTimer(g_hwnd, TIMER_ID);
    g_timerOn = false;
}

static void LoadSettings();

// ---------------------------------------------------------------------------

// Keep the device handle for Raw Input and inflate the monitor rect so that
// the cursor cannot be restored to pixels along a display seam.
static void RefreshTouchDevices() {
    const auto oldCount = g_touchDevices.size();
    g_touchDevices.clear();
    UINT32 count = 0;
    if (GetPointerDevices(&count, nullptr) && count) {
        std::vector<POINTER_DEVICE_INFO> devices(count);
        if (GetPointerDevices(&count, devices.data())) {
            for (UINT32 i = 0; i < count; ++i) {
                const auto& device = devices[i];
                if (!device.device || !device.monitor ||
                    (device.pointerDeviceType != POINTER_DEVICE_TYPE_TOUCH &&
                     device.pointerDeviceType != POINTER_DEVICE_TYPE_INTEGRATED_PEN)) {
                    continue;
                }
                MONITORINFO monitor{sizeof(monitor)};
                if (GetMonitorInfoW(device.monitor, &monitor)) {
                    InflateRect(&monitor.rcMonitor, SEAM_PX, SEAM_PX);
                    g_touchDevices.push_back({device.device, monitor.rcMonitor});
                }
            }
        }
    }
    if (g_touchDevices.size() != oldCount) {
        Wh_Log(L"touch devices: %u", static_cast<unsigned>(g_touchDevices.size()));
        for (const auto& device : g_touchDevices) {
            const auto& rect = device.monitorRect;
            Wh_Log(L"  touch monitor: (%ld,%ld)-(%ld,%ld), including %dpx margin",
                   rect.left, rect.top, rect.right, rect.bottom, SEAM_PX);
        }
    }
}

static bool IsTouchDevice(HANDLE handle) {
    for (const auto& device : g_touchDevices) {
        if (device.handle == handle) return true;
    }
    return false;
}

static BOOL OnTouchMon(POINT pt) {
    for (const auto& device : g_touchDevices)
        if (PtInRect(&device.monitorRect, pt)) return TRUE;
    return FALSE;
}

// ---------------------------------------------------------------------------

// Mouse hook: records positions, tracks "home", and classifies events. All
// decisions here are a handful of compares; real work happens on the timer.
static LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const MSLLHOOKSTRUCT* m = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        const bool injected = (m->flags & LLMHF_INJECTED) != 0;
        const bool promotedPen = (m->dwExtraInfo & TABLET_SIGNATURE_MASK) == TABLET_SIGNATURE &&
                                 !(m->dwExtraInfo & TABLET_TOUCH_FLAG);
        // Only the Raw Input path can associate pen events with a built-in pen.
        if ((injected && m->dwExtraInfo == FOCUS_INPUT_TAG) || promotedPen) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        POINT prev = g_lastMousePoint;
        DWORD prevT = g_lastMouseTime;
        g_lastMousePoint = m->pt;
        g_lastMouseTime = m->time;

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
                g_homePos = m->pt; g_haveHome = TRUE;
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
        } else if (!g_userOnTouch && !g_pending && d2 > 0 && g_lateParkUntil) {
            const ULONGLONG now = GetTickCount64();
            if (now < g_guardUntil && now < g_lateParkUntil) {
                g_warped = true;
            } else if (now >= g_snapUntil && now < g_lateParkUntil) {
                // An app may move the pointer back after the initial snap window.
                g_parked = true;
                if (!g_timerOn) g_timerOn = SetTimer(g_hwnd, TIMER_ID, POLL_MS, nullptr) != 0;
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

// Windows silently removes a LL hook whose callback ever blows the hook timeout
// (heavy stall, debugger, ...). Once a minute: if the cursor sits somewhere the
// hook never saw AND nothing was recorded for 5s+, assume the hook is dead
// and re-install it.
static void RehookIfDead() {
    POINT cur;
    if (!GetCursorPos(&cur)) return;
    if (g_mouseHook) {
        if (cur.x == g_lastMousePoint.x && cur.y == g_lastMousePoint.y) return;
        if (GetTickCount() - g_lastMouseTime < 5000) return;
        UnhookWindowsHookEx(g_mouseHook);
    }
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseProc, g_hInst, 0);  // null -> retried next minute
    Wh_Log(L"REHOOK -> %p", (void*)g_mouseHook);
    g_lastMousePoint = cur;
    g_lastMouseTime = GetTickCount();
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
    g_suppressFgUntil = GetTickCount64() + SUPPRESS_MS;
    g_pending = true;
    if (!g_timerOn) g_timerOn = SetTimer(g_hwnd, TIMER_ID, POLL_MS, nullptr) != 0;
}

// Track the foreground window, ignoring the change the touch itself causes.
static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                  LONG, LONG, DWORD, DWORD) {
    if (event == EVENT_SYSTEM_FOREGROUND && hwnd && hwnd != g_hwnd) {
        if (GetTickCount64() >= g_suppressFgUntil)
            g_realForeground = hwnd;
    }
}

static void RestoreForeground(HWND target) {
    if (!target || !IsWindow(target) || GetForegroundWindow() == target) return;

    // Use a no-op input event to allow SetForegroundWindow without attaching
    // the worker to another application's input queue.
    INPUT input{};
    input.type = INPUT_MOUSE;
    input.mi.dwExtraInfo = FOCUS_INPUT_TAG;
    SendInput(1, &input, sizeof(input));
    SetForegroundWindow(target);
}

// An injected move goes through the input pipeline when Windows overrides
// SetCursorPos during a touch interaction.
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

// Return 1 on arrival, 0 if still pinned, or -1 if a clip rect blocks the anchor.
static int TrySnap(POINT a) {
    RECT c;
    if (GetClipCursor(&c) && !PtInRect(&c, a)) {
        if (!g_releaseCursorConfinement || !ClipCursor(nullptr)) return -1;
        if (GetClipCursor(&c) && !PtInRect(&c, a)) return -1;
    }
    SetCursorPos(a.x, a.y);
    POINT p;
    if (!GetCursorPos(&p)) return 0;
    if (p.x == a.x && p.y == a.y) return 1;
    InjectMove(a);                  // position poke was overridden: use real input
    if (!GetCursorPos(&p)) return 0;
    return (p.x == a.x && p.y == a.y) ? 1 : 0;
}

static bool IsVmwareWindow(HWND window) {
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    if (!pid) return FALSE;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return FALSE;
    wchar_t exe[MAX_PATH]; DWORD n = MAX_PATH;
    BOOL ok = QueryFullProcessImageNameW(h, 0, exe, &n);
    CloseHandle(h);
    if (!ok) return FALSE;
    const wchar_t* base = exe;
    for (const wchar_t* s = exe; *s; ++s) if (*s == L'\\') base = s + 1;
    return lstrcmpiW(base, L"vmware.exe") == 0 || lstrcmpiW(base, L"vmplayer.exe") == 0;
}

static bool TryUngrabVmware() {
    HWND foreground = GetForegroundWindow();
    if (!foreground || !IsVmwareWindow(foreground)) return false;

    // Skip while the user is holding a modifier to avoid releasing their keys.
    for (int key : {VK_CONTROL, VK_MENU, VK_SHIFT, VK_LWIN, VK_RWIN}) {
        if (GetAsyncKeyState(key) & 0x8000) return false;
    }
    if (GetForegroundWindow() != foreground) return false;

    INPUT input[4]{};
    input[0].type = INPUT_KEYBOARD; input[0].ki.wVk = VK_CONTROL;
    input[1].type = INPUT_KEYBOARD; input[1].ki.wVk = VK_MENU;
    input[2].type = INPUT_KEYBOARD; input[2].ki.wVk = VK_MENU;    input[2].ki.dwFlags = KEYEVENTF_KEYUP;
    input[3].type = INPUT_KEYBOARD; input[3].ki.wVk = VK_CONTROL; input[3].ki.dwFlags = KEYEVENTF_KEYUP;
    UINT sent = SendInput(ARRAYSIZE(input), input, sizeof(INPUT));
    if (sent > 0 && sent < ARRAYSIZE(input)) {
        // Release only the modifiers that may still be held after a partial send.
        UINT firstRelease = sent == 2 ? 2 : 3;
        SendInput(ARRAYSIZE(input) - firstRelease, &input[firstRelease], sizeof(INPUT));
    }
    Wh_Log(L"VMware ungrab sent %u/4 key events", sent);
    return true;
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
            } else if (hdr.dwType == RIM_TYPEHID && IsTouchDevice(hdr.hDevice)) {
                TouchSeen((DWORD)GetMessageTime(), L"rawinput");
            }
        }
        return DefWindowProcW(hwnd, msg, w, l);            // raw-input cleanup
    }

    case WM_TELEPORT:
        TouchSeen(g_tpTime, L"teleport");
        return 0;

    case WM_TIMER: {
        if (w == TIMER_REHOOK) { RehookIfDead(); RefreshTouchDevices(); return 0; }
        if (w != TIMER_ID) break;
        const ULONGLONG now = GetTickCount64();
        const DWORD elapsed = static_cast<DWORD>(now) - g_lastTouchTick;
        if (g_pending && elapsed >= g_restoreDelayMs) {
            g_pending = false;
            g_snapUntil = now + SNAP_WIN_MS;
            g_snapDone = FALSE;
            g_ungrabSent = FALSE;
            g_guardUntil = now + GUARD_MS;
            g_lateParkUntil = elapsed < LATE_PARK_MS ? now + LATE_PARK_MS - elapsed : 0;
            g_warped = false;
            g_suppressFgUntil = now + SUPPRESS_MS;
            // Focus FIRST: a VM/game that grabbed the cursor releases its grab
            // (and its ClipCursor) once it loses the foreground.
            if (g_restoreFocus) RestoreForeground(g_restoreFg);
            Wh_Log(L"RESTORE anchor=(%ld,%ld) fg=%p", g_anchor.x, g_anchor.y, (void*)g_restoreFg);
        }
        if (!g_pending) {
            if (g_parked) {
                g_parked = false;
                if (g_haveAnchor && !g_userOnTouch && now < g_lateParkUntil) {
                    g_snapUntil = (std::min)(now + SNAP_WIN_MS, g_lateParkUntil);
                    g_snapDone = FALSE;
                    Wh_Log(L"PARK detected -> snap window reopened anchor=(%ld,%ld)",
                           g_anchor.x, g_anchor.y);
                }
            }
            if (g_snapUntil && g_userOnTouch) {            // user took over - stand down
                Wh_Log(L"SNAP canceled (user moving on touch land)");
                g_snapUntil = 0;
            }
            if (g_snapUntil) {
                if (now >= g_snapUntil) {
                    if (!g_snapDone) Wh_Log(L"SNAP window expired (cursor still held)");
                    g_snapUntil = 0;
                } else {
                    // Windows pins the cursor to the touch point until the tap's
                    // synthesized click is fully delivered (seconds, for slow
                    // targets like VMware). Retry whenever the cursor is pulled away.
                    POINT p;
                    if (GetCursorPos(&p) && p.x == g_anchor.x && p.y == g_anchor.y) {
                        if (!g_snapDone) { Wh_Log(L"SNAP ok"); g_snapDone = TRUE; }
                    } else {
                        if (g_snapDone) { Wh_Log(L"SNAP re-engaged (cursor pulled back)"); g_snapDone = FALSE; }
                        int r = TrySnap(g_anchor);
                        if (r == 1) { Wh_Log(L"SNAP ok"); g_snapDone = TRUE; }
                        else if (r == -1 && g_vmwareUngrab && !g_ungrabSent) {
                            g_ungrabSent = TryUngrabVmware();
                        }
                    }
                }
            }
            if (g_warped) {
                // A VM warp / foreign injected move yanked the cursor onto the
                // touch monitor right after our restore: put focus back too.
                g_warped = false;
                if (g_restoreFocus && now < g_guardUntil) {
                    g_suppressFgUntil = now + SUPPRESS_MS;
                    Wh_Log(L"GUARD re-restore");
                    RestoreForeground(g_restoreFg);
                }
            }
            if (!g_snapUntil && now >= g_guardUntil) {
                g_restoreFg = nullptr;                     // all windows over - back to sleep
                KillTimer(g_hwnd, TIMER_ID); g_timerOn = false;
            }
        }
        return 0;
    }

    case WM_DISPLAYCHANGE:
    case WM_POINTERDEVICECHANGE:
        CancelRestoration();
        RefreshTouchDevices();
        g_haveHome = g_haveHome && !OnTouchMon(g_homePos) &&
                     MonitorFromPoint(g_homePos, MONITOR_DEFAULTTONULL);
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
    g_releaseCursorConfinement = Wh_GetIntSetting(L"releaseCursorConfinement") != 0;
    g_vmwareUngrab = Wh_GetIntSetting(L"vmwareUngrab") != 0;
    int delay = Wh_GetIntSetting(L"restoreDelayMs");
    g_restoreDelayMs = delay < 15 ? 15 : delay > 1000 ? 1000 : delay;
    Wh_Log(L"SETTINGS: focus=%d delay=%lu release confinement=%d VMware ungrab=%d",
           g_restoreFocus, g_restoreDelayMs, g_releaseCursorConfinement, g_vmwareUngrab);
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
        RefreshTouchDevices();
        RegisterPointerDeviceNotifications(g_hwnd, FALSE);

        // seed history + home + foreground with current state
        {
            POINT p = {};
            BOOL havePosition = GetCursorPos(&p);
            g_lastMousePoint = p;
            g_lastMouseTime = GetTickCount();
            g_lastOnTouch = OnTouchMon(p);
            g_userOnTouch = g_lastOnTouch;
            if (g_lastOnTouch) {   // started with cursor on touch land: home = primary center
                g_homePos.x = GetSystemMetrics(SM_CXSCREEN) / 2;
                g_homePos.y = GetSystemMetrics(SM_CYSCREEN) / 2;
            } else {
                g_homePos = p;
            }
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
        Wh_Log(L"INPUT: raw mouse=%d raw digitizer=%d touch devices=%u",
               mouseInput, touchInput, static_cast<unsigned>(g_touchDevices.size()));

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
