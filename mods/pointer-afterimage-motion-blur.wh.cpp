// ==WindhawkMod==
// @id              pointer-afterimage-motion-blur
// @name            Pointer Afterimage Motion Blur
// @description     A real motion blur for the mouse pointer, made of fading afterimages of your own cursor
// @version         1.3
// @author          sidlikesgrapess
// @github          https://github.com/sidlikesgrapess
// @homepage        https://github.com/sidlikesgrapess/CursorMotionBlur
// @donateUrl       https://buymeacoffee.com/sidlikesgrapes
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -lgdi32 -lshell32 -lshcore -lwinmm
// @license         Unlicense
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Pointer Afterimage Motion Blur
A live motion blur for the mouse pointer, everywhere in Windows. While the
mouse moves, fading copies of your actual cursor are drawn along its recent
path, so it looks like a camera motion blur rather than a trail.

![Demo](https://raw.githubusercontent.com/sidlikesgrapess/CursorMotionBlur/main/assets/demo.gif)

## Features
- Works with any cursor shape and size. Theoretically works with any screen
  scaling and any number of monitors too (drop an issue if it doesn't).
- Hides the real pointer during very fast movement so the blur looks real.
- Runs in its own small Windhawk process, plus a small window in explorer.exe so
  the blur shows above the Start menu.

## Resource use
- About 2-3 MB of memory, and 7-8 MB (more on larger screens) for short bursts
  while the blur is drawn. It draws with GDI and its own blending.
- No CPU while the mouse is still, and almost none below "Minimum blur speed".
  About 1-1.5% while it moves faster, more on high-DPI screens.
- Full measurements:
  [benchmarks](https://github.com/sidlikesgrapess/CursorMotionBlur/blob/main/windhawk/BENCHMARKS.md).

## Troubleshooting
- **Hiding doesn't work well with Shake to Find Cursor, macOS magnifying cursor
  or similar mods that change the cursor's size.** Turn hiding off if you use
  one. Drop a PR if you find a way to make them work together without breaking
  anything else.
- **The blur will be 1 or 2 frames slower than your actual cursor.** On low
  refresh rate screens or with a low mouse polling rate it might feel laggy.
- **Cursor stays invisible?** Disable and re-enable the mod.

A standalone app version (Windows & Linux [wip]) is on the
[homepage](https://github.com/sidlikesgrapess/CursorMotionBlur).

If you liked this mod and wish to support a college student:
[buy me a coffee](https://buymeacoffee.com/sidlikesgrapes).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- trailOpacity: 50
  $name: Trail opacity (%)
  $description: 1-100. How solid the blur is right behind the pointer.
- drawSpeed: 29
  $name: Minimum blur speed (cm/s)
  $description: >-
    0-50. Slower movements draw no blur (it would sit under the pointer anyway).
    0 draws at any speed.
- trailMs: 25
  $name: Trail length (ms)
  $description: 10-150. How far back in time the blur reaches.
- hideWhenFast: true
  $name: Hide the real cursor when moving very fast
  $description: >-
    Swaps the system cursors for an invisible one while you move fast, and puts
    the same ones back afterwards, also those set by another tool.
- hideSpeed: 30
  $name: Hide above speed (cm/s)
  $description: 20-300. Measured on the main monitor.
- pauseInFullscreen: true
  $name: Pause in fullscreen apps and games
*/
// ==/WindhawkModSettings==

// How it works. Three threads:
//   sampler  reads the cursor position on every raw mouse report and decides when the real cursor should be hidden
//   render   works out the fading copies along the recent path, blends them by hand into one bitmap and shows it in a
//            click-through layered window; it owns a window that receives the raw mouse input, and draws in it unless
//            explorer.exe provides one above the Start menu (see the end of the file)
//   hider    swaps the system cursors for an invisible one and back, on its own as that can take some ms

#include <windows.h>
#include <atomic>
#include <mmsystem.h>
#include <shellapi.h>
#include <sddl.h>
#include <shellscalingapi.h>
#include <stdio.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define HOLD_MS        10      // how long after the last fast moment the cursor may come back
#define SHOW_WINDOW_MS 12      // the speed that brings the cursor back is measured over just this many ms
// ~px of travel one copy covers at cursor size 32 (keeps the opacity independent of copy density)
#define COVER_PX       10.0
#define MAX_SAMPLES    512
#define MAX_COPIES     100     // the most copies spread along the trail in one frame
#define COPY_BUF       (MAX_SAMPLES + MAX_COPIES)
#define MAX_SPRITES    16      // cursor pictures kept before the cache is emptied
#define WM_APP_PAUSED  (WM_APP + 1)
#define WM_APP_WATCH   (WM_APP + 2)   // to explorer's window: wParam is the mod's process, to watch

struct Sample { int x, y; LONGLONG t; };
// a cursor picture: premultiplied BGRA, hotspot; own: the cursor's width if it has a size of its own, 0 for a standard one
struct Sprite { int w, h, hx, hy, id, own; UINT32* px; };
struct Copy { int x, y; float a; };                   // one copy: top-left relative to the frame, opacity 0-1

// settings (written by WhTool_ModSettingsChanged, read by the threads)
static std::atomic<int> g_opacity, g_trailMs, g_drawSpeedCm, g_hideWhenFast, g_hideSpeedCm, g_pauseInFullscreen;

// shared between the threads (guarded by g_gate)
static CRITICAL_SECTION g_gate;
static Sample g_hist[MAX_SAMPLES];
static int g_histN;
static HCURSOR g_curHandle;
static bool g_curVisible;
static std::atomic<bool> g_hideWanted;   // the real cursor should be hidden (written by the sampler)
static std::atomic<bool> g_blankActive;  // the system cursors are currently swapped for an invisible one
static std::atomic<HCURSOR> g_pictureOf; // the cursor whose blur is on screen: hiding waits until it is the current one
static int g_pointerSize = 32;        // the pointer size set in Windows, at 100% scaling
static int g_monCursor = 32;          // a standard cursor's width on the monitor the cursor is on
static int g_monPicture = 32;         // the size its picture is taken at: the same, or size 1 for a smaller pointer
static std::atomic<int> g_monGap{7};     // ms between frames: half a refresh of the monitor the cursor is on
static std::atomic<bool> g_drawFailed;   // the overlay could not draw: then never hide the real cursor
static std::atomic<bool> g_monStale, g_spritesStale;   // display or cursor settings changed
static std::atomic<bool> g_recheck;      // settings or the active window changed: look at the window in front now
static std::atomic<bool> g_paused;       // a fullscreen app is in front
static std::atomic<bool> g_drawing;      // the blur is drawn: above the minimum blur speed, or while the cursor is hidden
static std::atomic<bool> g_stop;
static std::atomic<HWND> g_wnd;          // the overlay window (owned by the render thread)

static HANDLE g_moved, g_mouseWake, g_hideChanged;   // auto-reset events
static HANDLE g_ready;                // set when the render thread has set up (or failed to)
static HANDLE g_threads[3];
static LARGE_INTEGER g_freq, g_start;

static LONGLONG Now() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (t.QuadPart - g_start.QuadPart) * 1000 / g_freq.QuadPart;
}

static double Dist(Sample a, Sample b) {
    double dx = b.x - a.x, dy = b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

static int Clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static void LoadSettings() {
    g_opacity = Clamp(Wh_GetIntSetting(L"trailOpacity"), 1, 100);
    g_trailMs = Clamp(Wh_GetIntSetting(L"trailMs"), 10, 150);
    g_hideWhenFast = Wh_GetIntSetting(L"hideWhenFast") != 0;
    g_hideSpeedCm = Clamp(Wh_GetIntSetting(L"hideSpeed"), 20, 300);
    g_drawSpeedCm = Clamp(Wh_GetIntSetting(L"drawSpeed"), 0, 50);
    g_pauseInFullscreen = Wh_GetIntSetting(L"pauseInFullscreen") != 0;
}

// A monitor's refresh rate.
static int RefreshRate(HMONITOR mon) {
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    DEVMODEW dm = {};
    dm.dmSize = sizeof(dm);
    if (GetMonitorInfoW(mon, &mi) && EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) &&
        dm.dmDisplayFrequency > 1)
        return dm.dmDisplayFrequency;
    return 60;
}

// A monitor's physical pixel density, from the size Windows reports for it (its DPI setting if that looks wrong).
static double PixelsPerCm(HMONITOR mon, UINT dpi) {
    double fallback = dpi / 2.54 < 20 ? 20 : dpi / 2.54;
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) return fallback;
    HDC dc = CreateDCW(L"DISPLAY", mi.szDevice, nullptr, nullptr);
    if (!dc) return fallback;
    int mm = GetDeviceCaps(dc, HORZSIZE), px = GetDeviceCaps(dc, HORZRES);
    DeleteDC(dc);
    return mm >= 150 && mm <= 2500 && px >= 320 ? px / (mm / 10.0) : fallback;
}

static bool FullscreenAppRunning() {
    QUERY_USER_NOTIFICATION_STATE s;
    return SHQueryUserNotificationState(&s) == S_OK &&
           (s == QUNS_BUSY || s == QUNS_RUNNING_D3D_FULL_SCREEN || s == QUNS_PRESENTATION_MODE);
}

// The pointer size from Settings > Accessibility > Mouse pointer and touch, at 100% scaling: 32 px at size 1 and 16 px
// more per step. It can be set smaller than 32 in the registry, and Windows draws the pointer smaller then. (The cursor
// pictures Windows hands out can stay at size 1 whatever this is.)
static int PointerSize() {
    DWORD size = 0, len = sizeof(size);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", L"CursorBaseSize", RRF_RT_REG_DWORD, nullptr, &size,
                     &len) == ERROR_SUCCESS && size >= 1 && size <= 256)
        return (int)size;
    return 32;
}

// Goes back to the cursors in the registry. Only for when the ones in use can't be put back: it drops those another tool set
// (SetSystemCursor changes them for the session only), so it also announces the change, without waiting for anyone, and
// a tool like Mouse Cursor Themes then sets its own again.
static void ReloadCursors() {
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
    SendNotifyMessageW(HWND_BROADCAST, WM_SETTINGCHANGE, SPI_SETCURSORS, 0);
}

// Whether our invisible cursor is in place, also kept in the mod's storage: if the process is ever killed while hiding,
// explorer's part or the next start knows to put the user's cursors back (and otherwise leaves them alone). That is a
// storage write per hide and per restore, only while hiding is switched on: a deliberate trade for being able to recover.
// The flag is per user, as the storage is shared by everyone signed in on the machine.
static WCHAR g_hiddenKey[256] = L"cursorsHidden";

// The flag's name with the user's SID in it.
static void BuildHiddenKey() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return;
    alignas(TOKEN_USER) BYTE buf[SECURITY_MAX_SID_SIZE + sizeof(TOKEN_USER)];
    DWORD len;
    LPWSTR sid;
    if (GetTokenInformation(token, TokenUser, buf, sizeof(buf), &len) &&
        ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &sid)) {
        swprintf_s(g_hiddenKey, L"cursorsHidden_%s", sid);
        LocalFree(sid);
    }
    CloseHandle(token);
}

static void SetBlank(bool on) {
    g_blankActive = on;
    Wh_SetIntValue(g_hiddenKey, on);
}

// A process's integrity level (medium for normal apps, high for administrator ones), or -1 if its token can't be read.
static int Integrity(HANDLE process) {
    int level = -1;
    HANDLE token;
    if (OpenProcessToken(process, TOKEN_QUERY, &token)) {
        alignas(TOKEN_MANDATORY_LABEL) BYTE buf[SECURITY_MAX_SID_SIZE + sizeof(TOKEN_MANDATORY_LABEL)];
        DWORD len;
        if (GetTokenInformation(token, TokenIntegrityLevel, buf, sizeof(buf), &len)) {
            PSID sid = ((TOKEN_MANDATORY_LABEL*)buf)->Label.Sid;
            level = (int)*GetSidSubAuthority(sid, *GetSidSubAuthorityCount(sid) - 1);
        }
        CloseHandle(token);
    }
    return level;
}

// Whether a window belongs to a process with a higher integrity level than this one (an administrator app such as
// Task Manager, an admin terminal or Windhawk itself): Windows sends this process no raw mouse input meanwhile.
static int g_ownIntegrity;   // set at start

static bool HigherRights(HWND w) {
    DWORD pid = 0;
    if (!w || !GetWindowThreadProcessId(w, &pid)) return false;
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return true;
    int level = Integrity(p);
    CloseHandle(p);
    return level < 0 || level > g_ownIntegrity;
}

// ---- sampler ----

static DWORD WINAPI SampleThread(void*) {
    RECT monRect = {};          // the monitor the cursor is on
    HWND lastFront = nullptr;
    int pointerSize = 0;        // the pointer size set in Windows, at 100% scaling (0: not read yet)
    POINT lastPt = {LONG_MIN, LONG_MIN};   // where the cursor was at the last look
    UINT mainDpi = 96;
    double mainPxPerCm = 0;     // pixel density of the main monitor (0: not measured yet)
    double hidePxPerCm = 38;    // turns the hide speed (cm/s on the main monitor) into px/s on the monitor in use
    LONGLONG lastMove = 0, lastFast = 0, lastDrawn = 0, lastLook = -1000, crossedAt = 0;
    bool paused = false, timerHigh = false, adminFront = false;
    bool fastEnough = false;    // above the minimum blur speed (switched only after 16 ms past the line)
    while (!g_stop) {
        // The window in front: whenever another window is activated (the shell hook says so, administrator windows
        // included), and every half second while the mouse moves, as an app can also go fullscreen in place.
        bool forced = g_recheck.exchange(false);
        LONGLONG t = Now();
        if (forced || t - lastLook >= 500) {
            lastLook = t;
            HWND front = GetForegroundWindow();
            bool frontChanged = front != lastFront;
            if (frontChanged) {
                lastFront = front;
                bool admin = HigherRights(front);
                if (admin != adminFront) Wh_Log(L"Administrator window in front: %d", admin);
                adminFront = admin;
            }
            // A fullscreen app: looked for when the front window changes, and while the mouse moves or the mod is
            // paused, as an app can also go fullscreen (or leave it) in place.
            if (forced || frontChanged || paused || t - lastMove < 1000) {
                bool was = paused;
                paused = g_pauseInFullscreen && FullscreenAppRunning();
                g_paused = paused;
                if (paused != was) {
                    Wh_Log(L"Paused for a fullscreen app: %d", paused);
                    // stop listening to the mouse during the game
                    if (g_wnd) PostMessageW(g_wnd, WM_APP_PAUSED, paused, 0);
                }
            }
        }
        if (paused) {
            EnterCriticalSection(&g_gate);
            g_curVisible = false;
            g_histN = 0;
            if (g_hideWanted.exchange(false)) SetEvent(g_hideChanged);
            LeaveCriticalSection(&g_gate);
            if (timerHigh) { timeEndPeriod(1); timerHigh = false; }
            WaitForSingleObject(g_mouseWake, 500);
            continue;
        }

        CURSORINFO ci;
        ci.cbSize = sizeof(ci);
        bool showing = GetCursorInfo(&ci) && (ci.flags & CURSOR_SHOWING);
        // Crossing to another monitor (or display or cursor settings changed): measure it here, outside the lock, as
        // some of these calls are slow.
        bool stale = showing && g_monStale.exchange(false);
        // Windows tells no one when the pointer size changes, or when a tool replaces the system cursors (their handles
        // stay the same): look at both again when the mouse moves after a pause.
        bool resized = false;
        if (showing && (ci.ptScreenPos.x != lastPt.x || ci.ptScreenPos.y != lastPt.y)) {
            if (pointerSize && Now() - lastMove >= 1000) {
                int size = PointerSize();
                resized = size != pointerSize;
                g_spritesStale = true;
                pointerSize = size;
            }
            lastPt = ci.ptScreenPos;
        }
        bool newMon = showing && (stale || resized || !PtInRect(&monRect, ci.ptScreenPos));
        int monCursor = 32, monPicture = 32;
        if (newMon) {
            HMONITOR mon = MonitorFromPoint(ci.ptScreenPos, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi;
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(mon, &mi)) monRect = mi.rcMonitor;
            UINT dpi = 96, dy;
            GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dy);
            if (stale || !pointerSize) pointerSize = PointerSize();
            // Windows scales the pointer in steps, not with the monitor's scaling: x1 up to 125%, x1.5 up to 175%, x2 up
            // to 250%... SM_CXCURSOR is the size-1 pointer at this scaling (32, 48, 64, 96 px).
            int normal = GetSystemMetricsForDpi(SM_CXCURSOR, dpi);
            monCursor = MulDiv(pointerSize, normal, 32);
            // A pointer smaller than size 1 is the size-1 picture shrunk, by Windows too: loading a cursor at a small
            // size gives another size than asked, a hotspot that is off, or (below 8 px) a picture of 1024 px or more.
            monPicture = monCursor > normal ? monCursor : normal;
            int hz = RefreshRate(mon);
            // The hide speed is set in cm/s as measured on the main monitor. Windows moves the pointer further on a
            // monitor with more scaling (twice the pixels at 200%), so scale it by the DPI to hide at the same hand
            // speed on every monitor.
            if (stale || !mainPxPerCm) {
                POINT origin = {0, 0};
                HMONITOR mainMon = MonitorFromPoint(origin, MONITOR_DEFAULTTOPRIMARY);
                GetDpiForMonitor(mainMon, MDT_EFFECTIVE_DPI, &mainDpi, &dy);
                mainPxPerCm = PixelsPerCm(mainMon, mainDpi);
            }
            hidePxPerCm = mainPxPerCm * dpi / mainDpi;
            // Half a refresh: frames are not timed to the screen's refreshes, so a whole one would leave the blur
            // fresh on some refreshes and almost a refresh old on others, and it would jitter against the pointer.
            g_monGap = 500 / hz > 3 ? 500 / hz : 3;
        }

        EnterCriticalSection(&g_gate);
        if (!showing) {
            g_curVisible = false;
            g_histN = 0;
            if (g_hideWanted.exchange(false)) SetEvent(g_hideChanged);
        } else {
            g_curVisible = true;
            if (!g_blankActive) g_curHandle = ci.hCursor;   // keep the real cursor while it is hidden
            bool changed = g_histN == 0 || g_hist[g_histN - 1].x != ci.ptScreenPos.x ||
                           g_hist[g_histN - 1].y != ci.ptScreenPos.y;

            // The pointer jumped across a large part of the desktop in one step: not a hand movement (PowerToys Cursor
            // Wrap sends it from one edge to the other, an app can call SetCursorPos). No hand covers 40% of the
            // desktop between two mouse reports.
            bool jumped = false;
            if (changed && g_histN) {
                int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN), vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
                int dx = abs(ci.ptScreenPos.x - g_hist[g_histN - 1].x), dy = abs(ci.ptScreenPos.y - g_hist[g_histN - 1].y);
                jumped = dx * 5 > vw * 2 || dy * 5 > vh * 2;
            }

            if (newMon) {   // drop the trail so it doesn't smear across the gap between monitors
                g_histN = 0;
                g_pointerSize = pointerSize;
                g_monCursor = monCursor;
                g_monPicture = monPicture;
            } else if (jumped) {   // likewise across a jump
                g_histN = 0;
            }

            LONGLONG now = Now();
            if (changed && g_histN && g_hist[g_histN - 1].t == now) {   // several reports within a ms: keep the newest
                g_hist[g_histN - 1].x = ci.ptScreenPos.x;
                g_hist[g_histN - 1].y = ci.ptScreenPos.y;
            } else if (changed || g_histN == 0 || now - g_hist[g_histN - 1].t >= 4) {
                if (g_histN == MAX_SAMPLES) {
                    memmove(g_hist, g_hist + 1, (MAX_SAMPLES - 1) * sizeof(Sample));
                    g_histN--;
                }
                g_hist[g_histN++] = {ci.ptScreenPos.x, ci.ptScreenPos.y, now};
            }
            if (changed) {
                if (now - lastMove >= 1000) lastLook = -1000;   // moving again: first see what is in front
                lastMove = now;
            }
            int drop = 0;
            while (g_histN - drop > 1 && now - g_hist[drop].t > g_trailMs) drop++;
            if (drop) {
                memmove(g_hist, g_hist + drop, (g_histN - drop) * sizeof(Sample));
                g_histN -= drop;
            }

            // Speed over the trail window: the blur is drawn above the draw speed and stops below half of it, each only
            // once the speed has stayed past that line for 16 ms (mouse reports arrive unevenly, so a single reading can
            // be a third off). The real cursor is hidden when very fast; bringing it back looks at only the last few ms
            // (from sample j on), so it returns as soon as the mouse stops or slows.
            LONGLONG dt = g_hist[g_histN - 1].t - g_hist[0].t;
            int j = g_histN - 1;
            while (j > 0 && now - g_hist[j - 1].t <= SHOW_WINDOW_MS) j--;
            double path = 0, recentPath = 0;
            for (int i = 1; i < g_histN; i++) {
                double d = Dist(g_hist[i - 1], g_hist[i]);
                path += d;
                if (i > j) recentPath += d;
            }
            double speed = dt >= 4 ? path * 1000.0 / dt : 0;
            double drawAt = g_drawSpeedCm * hidePxPerCm * (fastEnough ? 0.5 : 1);
            bool want = g_histN > 1 && (g_drawSpeedCm == 0 || (dt >= 4 && speed >= drawAt));
            if (want == fastEnough || g_histN < 2 || g_drawSpeedCm == 0) {
                crossedAt = 0;
                fastEnough = want;
            } else if (!crossedAt) {
                crossedAt = now;
            } else if (now - crossedAt >= 16) {
                crossedAt = 0;
                fastEnough = want;
            }
            bool wasHidden = g_hideWanted, hideIt = wasHidden;   // stored once below: the hider acts on it at any time
            if (!g_hideWhenFast || g_drawFailed) {
                hideIt = false;
            } else if (dt >= 8) {
                double hide = g_hideSpeedCm * hidePxPerCm;   // px/s on this monitor, the same hand speed everywhere
                LONGLONG recentDt = now - g_hist[j].t;
                double recent = recentDt >= 4 ? recentPath * 1000.0 / recentDt : speed;
                if (speed > hide) {
                    hideIt = true;
                    lastFast = now;
                } else if (hideIt && recent < hide * 0.5 && now - lastFast > HOLD_MS) {
                    hideIt = false;
                }
            }
            if (now - lastMove > HOLD_MS + SHOW_WINDOW_MS) hideIt = false;   // stopped
            g_hideWanted = hideIt;
            if (hideIt != wasHidden) SetEvent(g_hideChanged);
            // The minimum blur speed only decides drawing; hiding goes by its own speed. A hidden cursor always gets its
            // blur, so the pointer never disappears.
            g_drawing = fastEnough || g_hideWanted;
            if ((changed || g_hideWanted != wasHidden) && g_drawing) {   // draw now
                lastDrawn = now;
                SetEvent(g_moved);
            }
        }
        bool hidden = g_hideWanted;
        LeaveCriticalSection(&g_gate);

        // drawing (or the trail still fading), or the real cursor hidden: look often; below the draw speed, only on reports
        if (Now() - lastDrawn < g_trailMs + 40 || hidden) {
            if (!timerHigh) { timeBeginPeriod(1); timerHigh = true; }
            // look again on every mouse report; the timeout keeps the path ageing after a stop, and checks every 2 ms
            // while the real cursor is hidden so it comes back quickly
            WaitForSingleObject(g_mouseWake, hidden ? 2 : 10);
        } else {
            if (timerHigh) { timeEndPeriod(1); timerHigh = false; }
            // Sleep until the mouse moves or another window is activated; while an app hides the cursor, just look once
            // per report. While a window with more rights is in front no mouse reports arrive, so look at the cursor
            // every 10 ms instead, and every 100 ms once the mouse has been still for a second.
            if (fastEnough) {   // the trail has faded: the next movement starts below the minimum blur speed again
                fastEnough = false;
                g_drawing = false;
                crossedAt = 0;
            }
            DWORD poll = INFINITE;
            if (adminFront) poll = Now() - lastMove < 1000 ? 10 : 100;
            WaitForSingleObject(g_mouseWake, poll);
        }
    }
    if (timerHigh) timeEndPeriod(1);
    return 0;
}

// ---- cursor pictures (render thread only) ----

static struct { HCURSOR h; int size; Sprite* sp; } g_sprites[MAX_SPRITES];   // keyed by cursor and picture size
static int g_nSprites, g_nextId;
// Cursors an app made invisible on purpose: no blur for them. Checked again after a while, because a tool that hides the
// cursor by swapping the system cursors for an invisible one would otherwise switch the blur off for good.
static struct { HCURSOR h; LONGLONG t; } g_empties[MAX_SPRITES];
static int g_nEmpties;
static Sprite* g_lastSprite;             // the last picture, for when one can't be taken

// The standard cursors, with their names in the cursor scheme (HKCU\Control Panel\Cursors).
static const struct { WORD id; PCWSTR name; } kStandardCursors[] = {
    {32512, L"Arrow"},    {32513, L"IBeam"},    {32514, L"Wait"},     {32515, L"Crosshair"}, {32516, L"UpArrow"},
    {32631, L"NWPen"},    {32642, L"SizeNWSE"}, {32643, L"SizeNESW"}, {32644, L"SizeWE"},    {32645, L"SizeNS"},
    {32646, L"SizeAll"},  {32648, L"No"},       {32649, L"Hand"},     {32650, L"AppStarting"}, {32651, L"Help"},
    {32671, L"Pin"},      {32672, L"Person"},
};

// A cursor's picture size and hotspot.
static bool CursorInfo(HCURSOR h, int* w, int* ht, POINT* hot) {
    ICONINFO ii;
    if (!GetIconInfo(h, &ii)) return false;
    BITMAP bm = {};
    GetObjectW(ii.hbmColor ? ii.hbmColor : ii.hbmMask, sizeof(bm), &bm);
    *w = bm.bmWidth;
    *ht = ii.hbmColor ? bm.bmHeight : bm.bmHeight / 2;   // a monochrome mask holds AND and XOR halves
    *hot = {(LONG)ii.xHotspot, (LONG)ii.yHotspot};
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return true;
}

// The cursor's pixels (w x h of them, to free), by drawing it on black and on white: what shows through gives the
// opacity. Null if that fails; empty: nothing of it can be seen.
static UINT32* Pixels(HCURSOR h, int w, int ht, bool* empty) {
    *empty = false;
    if (w <= 0 || ht <= 0 || w > 256 || ht > 256) return nullptr;
    int n = w * ht;
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -ht, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    void* bits;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP dib = dc ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    UINT32* px = dib ? (UINT32*)malloc(n * 4) : nullptr;
    if (px) {
        HGDIOBJ old = SelectObject(dc, dib);
        UINT32* onWhite = (UINT32*)bits;
        memset(bits, 0, n * 4);
        DrawIconEx(dc, 0, 0, h, w, ht, 0, nullptr, DI_NORMAL);
        GdiFlush();
        memcpy(px, bits, n * 4);   // on black
        memset(bits, 0xFF, n * 4);
        DrawIconEx(dc, 0, 0, h, w, ht, 0, nullptr, DI_NORMAL);
        GdiFlush();
        bool any = false;
        for (int i = 0; i < n; i++) {
            UINT32 b = px[i];
            // how much of the background shows through
            int a = 255 - ((int)(onWhite[i] >> 8 & 255) - (int)(b >> 8 & 255));
            a = Clamp(a, 0, 255);
            // on black = premultiplied colour
            UINT32 r = b >> 16 & 255, g = b >> 8 & 255, bl = b & 255, ua = (UINT32)a;
            px[i] = ua << 24 | (r < ua ? r : ua) << 16 | (g < ua ? g : ua) << 8 | (bl < ua ? bl : ua);
            any |= a != 0;
        }
        SelectObject(dc, old);
        *empty = !any;
    }
    if (dib) DeleteObject(dib);
    if (dc) DeleteDC(dc);
    return px;
}

// A standard cursor at size x size from its scheme file, for the caller to destroy. Null if the scheme has no file for it
// (Windows' built-in one is used then, which can't be loaded at another size).
static HCURSOR FromScheme(int i, int size) {
    WCHAR path[MAX_PATH];
    DWORD len = sizeof(path);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", kStandardCursors[i].name, RRF_RT_REG_SZ, nullptr, path,
                     &len) == ERROR_SUCCESS && path[0])
        return (HCURSOR)LoadImageW(nullptr, path, IMAGE_CURSOR, size, size, LR_LOADFROMFILE);
    return nullptr;
}

// The width of the pictures Windows gives this process of the standard cursors: size 1 at the main monitor's scaling when
// the process started. They stay that size when the scaling changes later.
static int StandardWidth() { return GetSystemMetricsForDpi(SM_CXCURSOR, GetDpiForSystem()); }

// Takes the cursor's picture. A standard cursor's is taken at the given size: when it has another one, it is loaded again
// from the scheme, so a large pointer stays sharp - unless a tool has replaced it, then the scheme's is not the one on
// screen. Any other cursor (an app's own, or a standard one that a tool has replaced by a larger one) is taken as it is.
static Sprite* Grab(HCURSOR h, int size, bool* empty) {
    *empty = false;
    if (size > 256) size = 256;
    int w, ht, standard = -1;
    POINT hot;
    if (!CursorInfo(h, &w, &ht, &hot)) return nullptr;
    for (int i = 0; i < (int)ARRAYSIZE(kStandardCursors) && standard < 0; i++)
        if (LoadCursorW(nullptr, MAKEINTRESOURCEW(kStandardCursors[i].id)) == h) standard = i;
    if (standard >= 0 && w != StandardWidth()) standard = -1;
    int full = w;
    HCURSOR small = nullptr;
    if (w > 256 || ht > 256) {   // very large: a picture of at most 256 px, drawn enlarged
        double f = 256.0 / (w > ht ? w : ht);
        small = (HCURSOR)CopyImage(h, IMAGE_CURSOR, Clamp((int)(w * f), 1, 256), Clamp((int)(ht * f), 1, 256), 0);
        if (!small || !CursorInfo(small, &w, &ht, &hot)) w = 0;
    }
    UINT32* px = Pixels(small ? small : h, w, ht, empty);
    if (small) DestroyCursor(small);
    if (px && !*empty && standard >= 0 && w != size) {
        int w2, ht2;
        POINT hot2;
        bool none;
        HCURSOR same = FromScheme(standard, w), sized = nullptr;
        UINT32* px2 = same && CursorInfo(same, &w2, &ht2, &hot2) && w2 == w && ht2 == ht ? Pixels(same, w, ht, &none) : nullptr;
        if (px2 && !memcmp(px, px2, w * ht * 4)) sized = FromScheme(standard, size);
        free(px2);
        px2 = sized && CursorInfo(sized, &w2, &ht2, &hot2) ? Pixels(sized, w2, ht2, &none) : nullptr;
        if (px2) {
            free(px);
            px = px2;
            w = w2;
            ht = ht2;
            hot = hot2;
        }
        if (same) DestroyCursor(same);
        if (sized) DestroyCursor(sized);
    }
    Sprite* sp = px && !*empty ? (Sprite*)malloc(sizeof(Sprite)) : nullptr;
    if (sp) *sp = {w, ht, (int)hot.x, (int)hot.y, ++g_nextId, standard < 0 ? full : 0, px};
    else free(px);
    return sp;
}

static void FreeSprite(Sprite* sp) {
    free(sp->px);
    free(sp);
}

static void FreeSprites() {
    for (int i = 0; i < g_nSprites; i++) FreeSprite(g_sprites[i].sp);
    g_nSprites = g_nEmpties = 0;
    g_lastSprite = nullptr;
}

static bool IsEmpty(HCURSOR h) {
    for (int i = 0; i < g_nEmpties; i++)
        if (g_empties[i].h == h) {
            if (Now() - g_empties[i].t < 2000) return true;
            g_empties[i] = g_empties[--g_nEmpties];   // look at it again
            return false;
        }
    return false;
}

static Sprite* GetSprite(HCURSOR h, int size) {
    for (int i = 0; i < g_nSprites; i++)
        if (g_sprites[i].h == h && g_sprites[i].size == size) return g_sprites[i].sp;
    if (IsEmpty(h)) return nullptr;
    bool hiddenBefore = g_blankActive, empty;
    Sprite* sp = Grab(h, size, &empty);
    // Only a picture taken while the real cursor is showing: hiding replaces the content under the same handle.
    if (hiddenBefore || g_blankActive) {
        if (sp) FreeSprite(sp);
        return nullptr;
    }
    if (sp) {
        if (g_nSprites == MAX_SPRITES) FreeSprites();
        g_sprites[g_nSprites++] = {h, size, sp};
    }
    if (empty) {   // the app itself shows an invisible cursor
        if (g_nEmpties == MAX_SPRITES) g_nEmpties = 0;
        g_empties[g_nEmpties++] = {h, Now()};
    }
    return sp;
}

// ---- hider ----

// The cursors swapped for an invisible one while the mouse is fast, in kStandardCursors: all but the busy ones, which are
// animated.
static bool Hides(int i) { return kStandardCursors[i].id != 32514 && kStandardCursors[i].id != 32650; }

static HCURSOR g_saved[ARRAYSIZE(kStandardCursors)];   // the cursors to put back (null: not swapped)

// How many frames a cursor's animation has (1: not animated).
static DWORD FrameCount(HCURSOR h) {
    using GetCursorFrameInfo_t = HCURSOR(WINAPI*)(HCURSOR, LPCWSTR, DWORD, DWORD*, DWORD*);
    static auto frameInfo =
        (GetCursorFrameInfo_t)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetCursorFrameInfo");
    DWORD rate = 0, frames = 0;
    return frameInfo && frameInfo(h, nullptr, 0, &rate, &frames) && frames ? frames : 1;
}

static bool IsBlank(HCURSOR h) {   // an invisible cursor: ours, or another tool's; also true if it can't be read
    ICONINFO ii;
    if (!GetIconInfo(h, &ii)) return true;
    bool mono = !ii.hbmColor;
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    if (!mono) return false;
    int w, ht;
    POINT hot;
    bool empty;
    UINT32* px = CursorInfo(h, &w, &ht, &hot) ? Pixels(h, w, ht, &empty) : nullptr;
    bool blank = !px || empty;
    free(px);
    return blank;
}

static bool SameCursor(HCURSOR a, HCURSOR b) {
    int w, ht, w2, ht2;
    POINT hot, hot2;
    if (!CursorInfo(a, &w, &ht, &hot) || !CursorInfo(b, &w2, &ht2, &hot2) || w != w2 || ht != ht2 || hot.x != hot2.x ||
        hot.y != hot2.y || FrameCount(a) != FrameCount(b)) return false;
    bool none;
    UINT32 *pa = Pixels(a, w, ht, &none), *pb = Pixels(b, w, ht, &none);
    bool same = pa && pb && !memcmp(pa, pb, w * ht * 4);
    free(pa);
    free(pb);
    return same;
}

static BOOL CALLBACK OtherScaling(HMONITOR mon, HDC, LPRECT, LPARAM found) {
    UINT dpi = 96, dy;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dy);
    if (GetSystemMetricsForDpi(SM_CXCURSOR, dpi) != StandardWidth()) *(bool*)found = true;
    return TRUE;
}

// Whether Windows draws the pointer at another size than its pictures have: a larger pointer, or a monitor whose scaling is
// not the one this process started with.
static bool DrawnAtOtherSize() {
    bool other = PointerSize() > 32;
    if (!other) EnumDisplayMonitors(nullptr, nullptr, OtherScaling, (LPARAM)&other);
    return other;
}

// The cursor to put back for a system cursor, whoever set the one in use: the registry only knows the Windows scheme. A copy
// is exact, except that Windows draws it less sharply at another size than one from its file, and that it has only the first
// frame of an animation. So then it is loaded from where the scheme has it, if that is the one in use (not always, as that
// takes a few times longer). Null: leave this one alone.
static HCURSOR SaveCursor(int i, bool otherSize) {
    HCURSOR h = LoadCursorW(nullptr, MAKEINTRESOURCEW(kStandardCursors[i].id));
    if (!h || IsBlank(h)) return nullptr;
    bool animated = FrameCount(h) > 1;
    if (otherSize || animated) {
        WCHAR path[MAX_PATH] = L"";
        DWORD len = sizeof(path);
        RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", kStandardCursors[i].name, RRF_RT_REG_SZ, nullptr, path, &len);
        HCURSOR own = nullptr;
        if (path[0]) own = LoadCursorFromFileW(path);
        else if (int res = kStandardCursors[i].id == 32513 ? 101 : kStandardCursors[i].id == 32515 ? 103 : 0)   // built in
            own = (HCURSOR)LoadImageW(GetModuleHandleW(L"user32.dll"), MAKEINTRESOURCEW(res), IMAGE_CURSOR, 0, 0, LR_DEFAULTSIZE);
        if (own && SameCursor(h, own)) return own;
        if (own) DestroyCursor(own);
        if (animated) return nullptr;
    }
    return (HCURSOR)CopyImage(h, IMAGE_CURSOR, 0, 0, 0);
}

static void BlankCursors(HCURSOR cur) {
    BYTE andMask[128], xorMask[128];
    memset(andMask, 0xFF, sizeof(andMask));
    memset(xorMask, 0, sizeof(xorMask));
    bool otherSize = DrawnAtOtherSize();
    for (int i = 0; i < (int)ARRAYSIZE(kStandardCursors); i++) g_saved[i] = Hides(i) ? SaveCursor(i, otherSize) : nullptr;
    if (!g_hideWanted || g_pictureOf != cur) {   // that took some ms: the mouse has stopped, or the cursor changed
        for (HCURSOR& c : g_saved) {
            if (c) DestroyCursor(c);
            c = nullptr;
        }
        return;
    }
    SetBlank(true);
    for (int i = 0; i < (int)ARRAYSIZE(kStandardCursors); i++) {
        if (!g_saved[i]) continue;
        HCURSOR c = CreateCursor(nullptr, 0, 0, 32, 32, andMask, xorMask);
        if (c && SetSystemCursor(c, kStandardCursors[i].id)) continue;   // the system owns it now
        if (c) DestroyCursor(c);
        DestroyCursor(g_saved[i]);
        g_saved[i] = nullptr;
    }
}

static void UnblankCursors() {
    bool failed = false;
    for (int i = 0; i < (int)ARRAYSIZE(kStandardCursors); i++) {
        if (!g_saved[i]) continue;
        // Another tool may have set its own meanwhile: then that one stays.
        HCURSOR now = LoadCursorW(nullptr, MAKEINTRESOURCEW(kStandardCursors[i].id));
        bool ours = !now || IsBlank(now);
        if (!ours || !SetSystemCursor(g_saved[i], kStandardCursors[i].id)) {
            DestroyCursor(g_saved[i]);
            failed |= ours;
        }
        g_saved[i] = nullptr;
    }
    if (failed) {   // never leave the user with an invisible cursor
        Wh_Log(L"Could not put a cursor back, reloading the cursor scheme");
        ReloadCursors();
    }
    SetBlank(false);
}

static DWORD WINAPI HideThread(void*) {
    while (!g_stop) {
        EnterCriticalSection(&g_gate);
        bool want = g_hideWanted;
        HCURSOR cur = g_curHandle;
        LeaveCriticalSection(&g_gate);
        // Swap only once the blur of this cursor is on screen: from the invisible one its picture can't be taken. The render
        // thread wakes this one then.
        if (want && !g_blankActive && cur && g_pictureOf == cur) BlankCursors(cur);
        else if (!want && g_blankActive) UnblankCursors();
        else WaitForSingleObject(g_hideChanged, INFINITE);
    }
    if (g_blankActive) UnblankCursors();
    return 0;
}

// ---- drawing (render thread only) ----


static HDC g_memDc;
static HBITMAP g_dib;
static HGDIOBJ g_dibOld;
// the canvas: premultiplied BGRA, top-down, g_canvasW wide; frames use its top-left corner
static UINT32* g_bits;
static int g_canvasW, g_canvasH;
static UINT32* g_pic;          // the cursor picture at the drawn size
static int* g_span;            // per row of g_pic: first and one-past-last visible pixel
static int g_picId, g_picW, g_picH;
static bool g_shown;

// Where the window drawn in sits (screen coordinates; g_placed: the window that was put there) and the part of it the
// last frame drew on (window and canvas coordinates). Windows tells the window under a still pointer about every move or
// resize of a window above it, as if the mouse had moved, and an app like Office then redraws its hovered menu item
// over and over. So the window is larger than the blur and stays put while the pointer is still.
static HWND g_placed;
static RECT g_win, g_inked;

static void ReleaseCanvas() {
    if (g_dib) {
        SelectObject(g_memDc, g_dibOld);
        DeleteObject(g_dib);
        g_dib = nullptr;
    }
    g_canvasW = g_canvasH = 0;
    g_inked = {};
}

static void EnsureCanvas(int w, int h) {   // grows only, in 128 px steps
    if (g_dib && w <= g_canvasW && h <= g_canvasH) return;
    int nw = (w + 127) / 128 * 128, nh = (h + 127) / 128 * 128;
    if (nw < g_canvasW) nw = g_canvasW;
    if (nh < g_canvasH) nh = g_canvasH;
    ReleaseCanvas();
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), nw, -nh, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    g_dib = CreateDIBSection(g_memDc, &bi, DIB_RGB_COLORS, (void**)&g_bits, nullptr, 0);
    if (!g_dib) return;
    g_dibOld = SelectObject(g_memDc, g_dib);
    g_canvasW = nw;
    g_canvasH = nh;
}

// One pixel of the cursor picture resized to w x h, on premultiplied colours: the average of the pixels it covers when
// shrinking, bilinear when growing.
static UINT32 Pixel(const Sprite* sp, int x, int y, int w, int h) {
    float acc[4] = {}, n = 0;
    if (sp->w > w) {
        int x0 = x * sp->w / w, x1 = (x + 1) * sp->w / w, y0 = y * sp->h / h, y1 = (y + 1) * sp->h / h;
        if (x1 <= x0) x1 = x0 + 1;
        if (y1 <= y0) y1 = y0 + 1;
        for (int yy = y0; yy < y1; yy++)
            for (int xx = x0; xx < x1; xx++, n++)
                for (int s = 0; s < 4; s++) acc[s] += sp->px[yy * sp->w + xx] >> (8 * s) & 255;
    } else {
        float fx = (x + 0.5f) * sp->w / w - 0.5f, fy = (y + 0.5f) * sp->h / h - 0.5f;
        if (fx < 0) fx = 0;
        if (fy < 0) fy = 0;
        int x0 = (int)fx, y0 = (int)fy, x1 = x0 + 1 < sp->w ? x0 + 1 : x0, y1 = y0 + 1 < sp->h ? y0 + 1 : y0;
        float ax = fx - x0, ay = fy - y0, wt[4] = {(1 - ax) * (1 - ay), ax * (1 - ay), (1 - ax) * ay, ax * ay};
        UINT32 p[4] = {sp->px[y0 * sp->w + x0], sp->px[y0 * sp->w + x1],
                       sp->px[y1 * sp->w + x0], sp->px[y1 * sp->w + x1]};
        for (int i = 0; i < 4; i++)
            for (int s = 0; s < 4; s++) acc[s] += (p[i] >> (8 * s) & 255) * wt[i];
        n = 1;
    }
    UINT32 out = 0;
    for (int s = 0; s < 4; s++) out |= (UINT32)(acc[s] / n + 0.5f) << (8 * s);
    return out;
}

// The cursor picture at the drawn size, made again only when the cursor or the size changes.
static bool Resize(const Sprite* sp, int w, int h) {
    if (g_pic && g_picId == sp->id && g_picW == w && g_picH == h) return true;
    free(g_pic);
    g_pic = (UINT32*)malloc(w * h * 4 + h * 2 * sizeof(int));
    if (!g_pic) return false;
    g_span = (int*)(g_pic + w * h);
    g_picId = sp->id;
    g_picW = w;
    g_picH = h;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            g_pic[y * w + x] = w == sp->w && h == sp->h ? sp->px[y * w + x] : Pixel(sp, x, y, w, h);
    // most of a cursor is transparent: blending only touches the visible part of each row
    for (int y = 0; y < h; y++) {
        int a = 0, b = w;
        while (a < w && !g_pic[y * w + a]) a++;
        while (b > a && !g_pic[y * w + b - 1]) b--;
        g_span[2 * y] = a;
        g_span[2 * y + 1] = b;
    }
    return true;
}

// Draws the picture at (ox, oy) at opacity a (1-255): premultiplied "source over", two channels per multiplication.
static void Blend(int a, int ox, int oy) {
    UINT32 k = (UINT32)a + 1;   // 2-256, so full opacity is exact
    for (int y = 0; y < g_picH; y++) {
        UINT32* row = g_bits + (oy + y) * g_canvasW + ox;
        const UINT32* src = g_pic + y * g_picW;
        for (int x = g_span[2 * y]; x < g_span[2 * y + 1]; x++) {
            UINT32 s = src[x];
            if (!s) continue;
            s = ((s & 0xFF00FF) * k >> 8 & 0xFF00FF) | ((s >> 8 & 0xFF00FF) * k & 0xFF00FF00);
            UINT32 inv = 256 - (s >> 24), d = row[x];
            row[x] = s + (((d & 0xFF00FF) * inv >> 8 & 0xFF00FF) | ((d >> 8 & 0xFF00FF) * inv & 0xFF00FF00));
        }
    }
}

#define BAND_CLASS L"PointerAfterimageMotionBlurBand"
static HWND g_band;     // the overlay explorer.exe made above the Start menu, if there is one
static HWND g_target;   // the window the blur is drawn in: g_band, else this process's own

static HWND g_bandFailed;   // a window of explorer's that could not be drawn in

// The shell explorer.exe's window above the Start menu (looked up afresh, so a reused handle is never drawn in).
static HWND FindBand() {
    DWORD shell = 0;
    if (HWND s = GetShellWindow()) GetWindowThreadProcessId(s, &shell);
    for (HWND b = FindWindowExW(nullptr, nullptr, BAND_CLASS, nullptr); b; b = FindWindowExW(nullptr, b, BAND_CLASS, nullptr)) {
        DWORD owner = 0;
        if (b != g_bandFailed && GetWindowThreadProcessId(b, &owner) && (!shell || owner == shell)) return b;
    }
    return nullptr;
}

// Shows or hides the window drawn in. g_band belongs to explorer.exe, so this doesn't wait for it to answer.
static void ShowTarget(bool show) {
    SetWindowPos(g_target, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS |
                     (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW | SWP_NOZORDER));
}

// Gives the window the canvas: all of it, or only the dirty part. Position and size are passed even when they stay the
// same, as Windows ignores the dirty rectangle without them.
static bool Update(const RECT* dirty) {
    POINT dst = {g_win.left, g_win.top}, src = {0, 0};
    SIZE size = {g_win.right - g_win.left, g_win.bottom - g_win.top};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UPDATELAYEREDWINDOWINFO u = {sizeof(u), nullptr, &dst, &size, g_memDc, &src, 0, &bf, ULW_ALPHA, dirty};
    return UpdateLayeredWindowIndirect(g_target, &u);
}

static void Wipe() {   // clears the last frame from the canvas
    for (int r = g_inked.top; r < g_inked.bottom; r++)
        memset(g_bits + r * g_canvasW + g_inked.left, 0, (g_inked.right - g_inked.left) * 4);
    g_inked = {};
}

// Makes the hidden window 1 x 1, which gives back the memory of its picture.
static void Shrink() {
    if (!g_placed || g_placed != g_target || !g_dib || g_shown) return;
    Wipe();
    g_win.right = g_win.left + 1;
    g_win.bottom = g_win.top + 1;
    if (!Update(nullptr)) g_placed = nullptr;
}

static bool Paint(int sw, int sh, const Copy* c, int n, int x, int y, int w, int h, POINT at) {
    RECT box = {x, y, x + w, y + h};
    // Moved only when the blur doesn't fit in it any more, so never while the pointer is still: the trail then only
    // shrinks toward the pointer.
    bool place = !g_dib || g_placed != g_target || box.left < g_win.left || box.top < g_win.top ||
                 box.right > g_win.right || box.bottom > g_win.bottom;
    RECT inked = g_inked;
    if (place) {   // half the monitor's width and height around the pointer, within the monitor
        MONITORINFO mi = {sizeof(mi)};
        if (!GetMonitorInfoW(MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST), &mi)) return false;
        RECT mon = mi.rcMonitor;
        int hw = (mon.right - mon.left) / 4, hh = (mon.bottom - mon.top) / 4, margin = sw > sh ? sw : sh;
        RECT win = {at.x - hw, at.y - hh, at.x + hw, at.y + hh};
        InflateRect(&mon, margin, margin);   // the cursor reaches past the edge of the monitor
        IntersectRect(&win, &win, &mon);
        UnionRect(&win, &win, &box);
        // Moved at the same size, the window can show up at its new place a frame before its new picture, and the blur
        // jumps ahead; with a new size Windows takes both at once.
        if (g_placed == g_target && win.right - win.left == g_win.right - g_win.left &&
            win.bottom - win.top == g_win.bottom - g_win.top)
            win.right++;
        EnsureCanvas(win.right - win.left, win.bottom - win.top);
        if (!g_dib) return false;
        g_win = win;
    }
    Wipe();
    int ox = x - g_win.left, oy = y - g_win.top;
    for (int i = 0; i < n; i++) {
        int a = (int)(c[i].a * 255 + 0.5f);
        if (a > 0 && c[i].x >= 0 && c[i].y >= 0 && c[i].x + sw <= w && c[i].y + sh <= h) Blend(a, c[i].x + ox, c[i].y + oy);
    }
    RECT ink = {ox, oy, ox + w, oy + h}, dirty;
    UnionRect(&dirty, &inked, &ink);
    g_inked = ink;
    if (!Update(place ? nullptr : &dirty)) {
        g_placed = nullptr;
        return false;
    }
    g_placed = g_target;
    return true;
}

static bool Draw(const Sprite* sp, int sw, int sh, const Copy* c, int n, int x, int y, int w, int h, POINT at) {
    if (!Resize(sp, sw, sh)) return false;
    if (!g_shown) {   // a new stretch of movement: draw in explorer's window if it has one
        static HWND watching;
        g_band = FindBand();
        if (g_band && g_band != watching) {   // explorer hides its window as soon as this process ends, however
            PostMessageW(g_band, WM_APP_WATCH, GetCurrentProcessId(), 0);
            watching = g_band;
        }
        g_target = g_band ? g_band : g_wnd.load();
    }
    if (!Paint(sw, sh, c, n, x, y, w, h, at)) {
        if (g_target != g_band || !g_dib) return false;   // no canvas: not explorer's window's fault
        Wh_Log(L"Drawing in explorer's window failed (%lu), drawing in this process's own", GetLastError());
        if (g_shown) ShowTarget(false);
        g_bandFailed = g_band;
        g_band = nullptr;
        g_target = g_wnd;
        g_shown = false;
        if (!Paint(sw, sh, c, n, x, y, w, h, at)) return false;
    }
    if (!g_shown) {
        ShowTarget(true);
        g_shown = true;
    }
    return true;
}

static bool Hide() {
    if (g_shown) {
        ShowTarget(false);
        g_shown = false;
    }
    g_pictureOf = nullptr;
    return false;
}

// Draws one frame of the blur; false if there is nothing to draw (then the overlay is hidden).
static bool Render() {
    static Sample pts[MAX_SAMPLES];
    static Copy copies[COPY_BUF];
    int np, size, picture, pointerSize;
    HCURSOR handle;
    bool visible;
    EnterCriticalSection(&g_gate);
    visible = g_curVisible;
    handle = g_curHandle;
    size = g_monCursor;
    picture = g_monPicture;
    pointerSize = g_pointerSize;
    np = g_histN;
    memcpy(pts, g_hist, np * sizeof(Sample));
    LeaveCriticalSection(&g_gate);
    if (!visible || np < 2 || !g_drawing) return Hide();
    Sprite* sp = nullptr;
    if (!g_blankActive) {   // while the real cursor is hidden, keep drawing the picture taken before
        if (g_spritesStale.exchange(false)) FreeSprites();   // the cursor scheme, size or colour may have changed
        if (IsEmpty(handle)) return Hide();   // the app hid its cursor: don't blur the previous one
        sp = GetSprite(handle, picture);
    }
    bool taken = sp || g_blankActive;   // the picture is this cursor's, not the previous one's
    if (sp) g_lastSprite = sp;
    else sp = g_lastSprite;
    if (!sp) return Hide();

    Sample last = pts[np - 1];
    bool anyMove = false;
    for (int i = 0; i < np && !anyMove; i++) anyMove = pts[i].x != last.x || pts[i].y != last.y;
    if (!anyMove) return Hide();   // stationary: nothing to blur

    // The picture at the size Windows draws the cursor on this monitor. A cursor with a size of its own is only
    // scaled by the pointer size.
    if (sp->own) size = Clamp(MulDiv(sp->own, pointerSize, 32), 1, 512);
    double f = (double)size / sp->w;
    int sw = size, sh = (int)lround(sp->h * f), hx = (int)lround(sp->hx * f), hy = (int)lround(sp->hy * f);
    if (sh < 1) sh = 1;

    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
    double total = 0;
    for (int i = 0; i < np; i++) {
        if (pts[i].x - hx < minX) minX = pts[i].x - hx;
        if (pts[i].y - hy < minY) minY = pts[i].y - hy;
        if (pts[i].x - hx + sw > maxX) maxX = pts[i].x - hx + sw;
        if (pts[i].y - hy + sh > maxY) maxY = pts[i].y - hy + sh;
        if (i) total += Dist(pts[i - 1], pts[i]);
    }
    double step = total / MAX_COPIES > 1 ? total / MAX_COPIES : 1;   // dense, faint copies read as a smooth blur
    double cover = COVER_PX * size / 32.0, peak = g_opacity / 100.0, trail = g_trailMs;
    LONGLONG now = Now();
    int n = 0;
    for (int i = 1; i < np && n < COPY_BUF; i++) {
        Sample a = pts[i - 1], b = pts[i];
        double dx = b.x - a.x, dy = b.y - a.y, d = sqrt(dx * dx + dy * dy);
        if (d < 0.5) continue;
        int k = (int)(d / step);
        if (k < 1) k = 1;
        for (int c = 0; c < k && n < COPY_BUF; c++) {
            double t = (double)c / k;
            double age = (now - (a.t + (b.t - a.t) * t)) / trail;   // 0 at the pointer, 1 at the end of the trail
            if (age >= 1) continue;
            double life = 1.0 - age * age;   // nearly full strength behind the pointer, fading out toward the end
            // About cover/step copies overlap at each point; layered on top of each other they add up to the target
            // opacity when each has 1 - (1 - target)^(step/cover).
            double target = peak * life, overlap = cover / step;
            double alpha = overlap > 1 ? 1 - pow(1 - target, 1 / overlap) : target;
            if (alpha * 255 < 0.5) continue;
            copies[n++] = {(int)lround(a.x + dx * t) - hx - minX, (int)lround(a.y + dy * t) - hy - minY,
                           alpha > 1 ? 1.0f : (float)alpha};
        }
    }
    if (!n) return Hide();
    bool wasShown = g_shown;
    g_drawFailed = !Draw(sp, sw, sh, copies, n, minX, minY, maxX - minX, maxY - minY, {last.x, last.y});
    if (g_drawFailed) return Hide();
    // The real cursor may be hidden from the second frame on, and only with the window really there: explorer shows its own
    // when it gets to it.
    HCURSOR there = taken && wasShown && IsWindowVisible(g_target) ? handle : nullptr;
    if (g_pictureOf.exchange(there) != there && there) SetEvent(g_hideChanged);
    return true;
}

// Raw mouse input: while on, Windows tells the overlay about every mouse report (even while other apps are active), so
// the sampler can sleep until the mouse really moves. Off while paused for a fullscreen game.
static bool ListenToMouse(bool on) {
    // generic desktop / mouse
    RAWINPUTDEVICE mouse = {1, 2, on ? (DWORD)RIDEV_INPUTSINK : (DWORD)RIDEV_REMOVE, on ? g_wnd.load() : nullptr};
    if (RegisterRawInputDevices(&mouse, 1, sizeof(mouse))) return true;
    Wh_Log(L"RegisterRawInputDevices(%d) failed: %lu", on, GetLastError());
    return false;
}

static UINT g_shellHookMsg;   // the shell hook's message: a window was activated, created, destroyed...

static LRESULT CALLBACK OverlayProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    // Another window was activated (the high bit marks a fullscreen one): look at the window in front.
    if (msg == g_shellHookMsg && msg && (wp & 0x7FFF) == HSHELL_WINDOWACTIVATED) {
        g_recheck = true;
        SetEvent(g_mouseWake);
        return 0;
    }
    switch (msg) {
        case WM_INPUT: {   // wake the sampler for movement only (not for wheel or button reports)
            RAWINPUT ri;
            UINT size = sizeof(ri);
            if (GetRawInputData((HRAWINPUT)lp, RID_INPUT, &ri, &size, sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
                ri.header.dwType == RIM_TYPEMOUSE &&
                (ri.data.mouse.lLastX || ri.data.mouse.lLastY || (ri.data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE)))
                SetEvent(g_mouseWake);
            break;   // then DefWindowProc, which cleans up after the input
        }
        case WM_APP_PAUSED:
            ListenToMouse(!g_paused);
            return 0;
        case WM_SETTINGCHANGE:
        case WM_DISPLAYCHANGE:   // monitors, scaling or cursor scheme changed
            g_monStale = 1;
            g_spritesStale = 1;
            break;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// Draws when the mouse moves, at most once per half refresh of the monitor, and keeps drawing until the trail has faded
// after a stop. Idle, it wakes once more to give back memory, then sleeps until the mouse moves.
static DWORD WINAPI RenderThread(void*) {
    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSW wc = {};
    wc.lpfnWndProc = OverlayProc;
    wc.hInstance = inst;
    wc.lpszClassName = L"PointerAfterimageMotionBlur";
    RegisterClassW(&wc);
    g_wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                            wc.lpszClassName, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, inst, nullptr);
    g_memDc = CreateCompatibleDC(nullptr);
    if (!g_wnd || !g_memDc || !ListenToMouse(true)) {
        Wh_Log(L"Could not set up the overlay window");
        if (g_wnd) DestroyWindow(g_wnd);
        g_wnd = nullptr;
    } else {
        g_shellHookMsg = RegisterWindowMessageW(L"SHELLHOOK");
        if (!RegisterShellHookWindow(g_wnd)) Wh_Log(L"RegisterShellHookWindow failed");
    }
    SetEvent(g_ready);

    LONGLONG lastDraw = -1000;
    bool trimmed = true, pending = false;   // pending: the mouse moved, but too soon after the last frame
    while (!g_stop && g_wnd) {
        LONGLONG wait = g_monGap - (Now() - lastDraw);
        DWORD timeout = pending || g_shown ? (wait > 0 ? (DWORD)wait : 0) : trimmed ? INFINITE : 1500;
        DWORD r = MsgWaitForMultipleObjects(1, &g_moved, FALSE, timeout, QS_ALLINPUT);
        if (g_stop) break;
        if (r == WAIT_OBJECT_0 + 1) {
            MSG m;
            while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m);
            continue;
        }
        if (r == WAIT_OBJECT_0) pending = true;
        if (!pending && !g_shown) {   // idle for 1.5 s: give back the memory that can be rebuilt
            Shrink();
            ReleaseCanvas();
            free(g_pic);
            g_pic = nullptr;
            trimmed = true;
            continue;
        }
        if (Now() - lastDraw < g_monGap) continue;
        pending = false;
        if (Render()) {
            lastDraw = Now();
            trimmed = false;
        }
    }

    Hide();   // explorer's window stays, hidden and small, for the next start
    Shrink();
    if (g_wnd) {
        DeregisterShellHookWindow(g_wnd);
        ListenToMouse(false);
        DestroyWindow(g_wnd);
        g_wnd = nullptr;
    }
    UnregisterClassW(wc.lpszClassName, inst);
    ReleaseCanvas();
    if (g_memDc) DeleteDC(g_memDc);
    g_memDc = nullptr;
    free(g_pic);
    g_pic = nullptr;
    FreeSprites();
    return 0;
}

// ---- mod lifecycle ----

static LPTOP_LEVEL_EXCEPTION_FILTER g_prevFilter;

// This process exists only for this mod: if it ever crashes, give the real cursor back and don't leave the last frame on
// screen.
static LONG WINAPI CrashFilter(EXCEPTION_POINTERS* e) {
    if (g_blankActive) ReloadCursors();   // the stored flag stays set, so explorer's part or the next start checks again
    if (g_band) ShowWindowAsync(g_band, SW_HIDE);
    return g_prevFilter ? g_prevFilter(e) : EXCEPTION_CONTINUE_SEARCH;
}

// Signals every thread to finish, waits for them, and makes sure the user's cursors are back.
static void StopThreads() {
    g_stop = true;
    SetEvent(g_mouseWake);
    SetEvent(g_moved);
    SetEvent(g_hideChanged);
    for (HANDLE& t : g_threads)
        if (t) {
            WaitForSingleObject(t, 5000);
            CloseHandle(t);
            t = nullptr;
        }
    if (g_blankActive) {
        ReloadCursors();
        SetBlank(false);
    }
}

BOOL WhTool_ModInit() {
    Wh_Log(L"Init");
    LoadSettings();
    QueryPerformanceFrequency(&g_freq);
    QueryPerformanceCounter(&g_start);
    InitializeCriticalSection(&g_gate);
    g_ownIntegrity = Integrity(GetCurrentProcess());
    BuildHiddenKey();
    if (Wh_GetIntValue(g_hiddenKey, 0)) {   // an earlier run was killed while hiding the cursor
        Wh_Log(L"Restoring the cursors after an earlier run");
        ReloadCursors();
        Wh_SetIntValue(g_hiddenKey, 0);
    }
    g_prevFilter = SetUnhandledExceptionFilter(CrashFilter);
    if (HWND band = FindWindowW(BAND_CLASS, nullptr)) ShowWindowAsync(band, SW_HIDE);   // left by an earlier run

    // Windows 11 ignores a finer timer for a process with no visible window; the short waits here need it while moving.
    PROCESS_POWER_THROTTLING_STATE pt = {PROCESS_POWER_THROTTLING_CURRENT_VERSION,
                                         PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION, 0};
    SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &pt, sizeof(pt));

    g_moved = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_mouseWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_hideChanged = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_moved || !g_mouseWake || !g_hideChanged || !g_ready) return FALSE;

    // The render thread first: it creates the overlay window that receives the mouse input, and the others need it.
    LPTHREAD_START_ROUTINE procs[3] = {RenderThread, SampleThread, HideThread};
    for (int i = 0; i < 3; i++) {
        g_threads[i] = CreateThread(nullptr, 0, procs[i], nullptr, 0, nullptr);
        if (!g_threads[i]) {
            Wh_Log(L"CreateThread failed");
            StopThreads();
            return FALSE;
        }
        if (i < 2) SetThreadPriority(g_threads[i], THREAD_PRIORITY_ABOVE_NORMAL);
        if (i == 0 && (WaitForSingleObject(g_ready, 5000) != WAIT_OBJECT_0 || !g_wnd)) {
            StopThreads();
            return FALSE;
        }
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"SettingsChanged");
    LoadSettings();
    g_recheck = true;
    SetEvent(g_mouseWake);
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninit");
    StopThreads();
    SetUnhandledExceptionFilter(g_prevFilter);
}

// ---- explorer.exe: a window above the Start menu ----
// Windows lets only some of its own processes put a window above the Start menu, Search and the notification centre,
// and explorer.exe is one of them. In explorer.exe the mod only creates that window (in the UIAccess band, or the
// system tools band) and runs its message loop; the mod's own process finds it and draws in it. Nothing else runs here.

extern "C" IMAGE_DOS_HEADER __ImageBase;   // this mod's module
static HANDLE g_bandThread;
static DWORD g_bandThreadId;

static DWORD WINAPI BandThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);   // the mod's process draws in pixels
    HINSTANCE inst = (HINSTANCE)&__ImageBase;
    WNDCLASSW wc = {};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = inst;
    wc.lpszClassName = BAND_CLASS;
    RegisterClassW(&wc);
    using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                               HINSTANCE, LPVOID, DWORD);
    auto createInBand = (CreateWindowInBand_t)GetProcAddress(GetModuleHandleW(L"user32.dll"), "CreateWindowInBand");
    HWND w = nullptr;
    static const DWORD bands[] = {2, 16};   // ZBID_UIACCESS, ZBID_SYSTEM_TOOLS
    for (DWORD band : bands) {
        if (!createInBand) break;
        w = createInBand(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                         BAND_CLASS, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, inst, nullptr, band);
        Wh_Log(L"CreateWindowInBand(%lu): %p (%lu)", band, w, w ? 0 : GetLastError());
        if (w) break;
    }
    // The mod's process draws in the window and tells it which process it is; when that process ends, however it
    // ends, the window hides, so a crashed or killed mod never leaves its last frame on screen.
    HANDLE watched = nullptr;
    for (bool quit = !w; !quit;) {
        if (MsgWaitForMultipleObjects(watched ? 1 : 0, &watched, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 &&
            watched) {
            ShowWindow(w, SW_HIDE);
            if (Wh_GetIntValue(g_hiddenKey, 0)) {   // it was killed while hiding the cursor: put the cursors back now
                Wh_Log(L"The mod's process ended while hiding the cursor: restoring the cursors");
                ReloadCursors();
                Wh_SetIntValue(g_hiddenKey, 0);
            }
            CloseHandle(watched);
            watched = nullptr;
            continue;
        }
        MSG m;
        while (!quit && PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) {
                quit = true;
            } else if (m.message == WM_APP_WATCH && m.hwnd == w) {
                // only a process that owns the mod's own window
                DWORD pid = (DWORD)m.wParam, owner;
                for (HWND t = FindWindowExW(nullptr, nullptr, L"PointerAfterimageMotionBlur", nullptr); t;
                     t = FindWindowExW(nullptr, t, L"PointerAfterimageMotionBlur", nullptr)) {
                    if (!GetWindowThreadProcessId(t, &owner) || owner != pid) continue;
                    if (HANDLE h = OpenProcess(SYNCHRONIZE, FALSE, pid)) {
                        if (watched) CloseHandle(watched);
                        watched = h;
                    }
                    break;
                }
            } else {
                DispatchMessageW(&m);
            }
        }
    }
    if (watched) CloseHandle(watched);
    if (w) DestroyWindow(w);
    UnregisterClassW(BAND_CLASS, inst);
    return 0;
}

// Only the shell's explorer.exe makes the window: not folder windows in processes of their own, and not the brief ones
// that hand a path to the shell ("Show in folder", explorer.exe C:\...). Once the desktop exists, its owner is the
// shell; while explorer is starting there is none yet, and the command line tells.
static bool IsShellExplorer() {
    if (HWND shell = GetShellWindow()) {
        DWORD owner = 0;
        GetWindowThreadProcessId(shell, &owner);
        return owner == GetCurrentProcessId();
    }
    WCHAR cmd[1024];
    wcsncpy_s(cmd, GetCommandLineW(), _TRUNCATE);
    _wcslwr_s(cmd);
    return !wcsstr(cmd, L"/factory") && !wcsstr(cmd, L"/separate") && !wcsstr(cmd, L"-embedding");
}

static void StopBandThread() {
    if (!g_bandThread) return;
    do PostThreadMessageW(g_bandThreadId, WM_QUIT, 0, 0);   // again while its message queue may not exist yet
    while (WaitForSingleObject(g_bandThread, 50) == WAIT_TIMEOUT);
    CloseHandle(g_bandThread);
    g_bandThread = nullptr;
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
bool g_isExplorer;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    WCHAR exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, ARRAYSIZE(exe));
    const WCHAR* name = wcsrchr(exe, L'\\');
    if (name && !_wcsicmp(name + 1, L"explorer.exe")) {
        if (!IsShellExplorer()) return FALSE;
        g_isExplorer = true;
        BuildHiddenKey();
        g_bandThread = CreateThread(nullptr, 0, BandThread, nullptr, 0, &g_bandThreadId);
        return TRUE;
    }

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
    if (g_isToolModProcessLauncher || g_isExplorer) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        StopBandThread();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
