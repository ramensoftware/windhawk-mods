// ==WindhawkMod==
// @id              drag-afterimage-trail
// @name            Drag Afterimage Trail
// @description     Leaves a fading afterimage trail behind icons and other drag images, matching the pointer afterimage trail
// @version         0.3.1
// @author          NovaTweaking
// @github          https://github.com/yassenrf
// @homepage        https://linktr.ee/NovaTweaking
// @include         *
// @exclude         dwm.exe
// @exclude         TextInputHost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         SearchHost.exe
// @exclude         Windhawk.exe
// @compilerOptions -lgdi32 -luser32 -lshcore -lwinmm
// @license         MIT
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Drag Afterimage Trail
Leaves a fading afterimage trail behind icons and files while they are dragged,
matching the Pointer Afterimage Motion Blur trail.

![Drag Afterimage Trail preview](https://raw.githubusercontent.com/yassenrf/windhawk-mod-previews/main/drag-afterimage-trail.png)

## Features
- Captures the real drag picture and draws fading copies along its recent path.
- Works across the desktop, File Explorer, RustyFiles and any other app that
  uses the Windows drag image helper (Discord, browsers, etc.).
- Optionally hides the real dragged item during very fast movement and shows
  the trail with a crisp copy of the item in its place, then restores the real
  item when you slow down or stop.

## Credits
Created by NovaTweaking: https://linktr.ee/NovaTweaking
Rendering approach adapted from Pointer Afterimage Motion Blur by sidlikesgrapess:
https://github.com/sidlikesgrapess/CursorMotionBlur
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- trailOpacity: 97
  $name: Trail opacity (%)
  $description: 1-100. How solid the afterimage is right behind the dragged item.
- trailMs: 50
  $name: Trail length (ms)
  $description: 10-300. How far back in time the afterimage trail reaches.
- hideWhenFast: true
  $name: Hide the real dragged item when moving very fast
  $description: >-
    Hides the real drag image while you move fast, and shows it again when you
    slow down or stop.
- hideSpeed: 30
  $name: Hide above speed (cm/s)
  $description: >-
    0-300. 0 hides the item as soon as it starts moving. Measured on the main
    monitor; the same hand speed on every monitor.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_utils.h>
#include <shellscalingapi.h>
#include <mmsystem.h>
#include <atomic>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SAMPLES    512
#define MAX_COPIES     1024
#define COPY_BUF       (MAX_SAMPLES + MAX_COPIES)
#define COVER_PX       10.0
#define FRAME_GAP_MS   8
#define HOLD_MS        10
#define SHOW_WINDOW_MS 12
#define HIDE_STOP_MS   (HOLD_MS + SHOW_WINDOW_MS)

struct Sample { int x, y; LONGLONG t; };
struct Copy { int x, y; float a; };

static std::atomic<int> g_opacity{97}, g_trailMs{50}, g_hideWhenFast{1}, g_hideSpeed{30};

static CRITICAL_SECTION g_gate;
static bool g_gateInit;
static Sample g_hist[MAX_SAMPLES];
static int g_histN;
static HWND g_activeHwnd;
static HDC g_spriteHdc;
static LONGLONG g_lastSeen;
static LONGLONG g_lastMove;
static LONGLONG g_lastFast;
static bool g_hideWanted;
static int g_offX, g_offY;
static bool g_haveOffset;

static UINT32* g_sprite;
static int g_spriteW, g_spriteH, g_spriteOffX, g_spriteOffY;
static int g_spriteWinW, g_spriteWinH;
static std::atomic<HWND> g_dragHwnd{nullptr};

static HANDLE g_wake, g_ready, g_thread;
static std::atomic<bool> g_stop{false};
static std::atomic<bool> g_started{false};
static std::atomic<bool> g_overlayReady{false};
static INIT_ONCE g_initOnce = INIT_ONCE_STATIC_INIT;
static LARGE_INTEGER g_freq, g_start;

static std::atomic<int> g_gap{FRAME_GAP_MS};
static HMONITOR g_mon;
static double g_pxPerCm;  // protected by g_gate

// One process renders the trail for a drag; it keeps doing so after the drag image is handed
// over to another app, even one Windhawk doesn't inject into.
struct TrailShared {
    volatile LONG ownerPid;
    volatile LONG hideWanted;
};
static HANDLE g_sharedMap;
static TrailShared* g_shared;
static bool g_owner;          // protected by g_gate
static HANDLE g_ownerEvent;   // held while this process owns the current drag
static bool g_sessionActive;  // protected by g_gate
static bool IsDragWindow(HWND hwnd);
static bool SharedHideActive() { return g_shared && g_shared->hideWanted != 0; }

static LONGLONG Now() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (t.QuadPart - g_start.QuadPart) * 1000 / g_freq.QuadPart;
}

static int Clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static void LoadSettings() {
    g_opacity = Clamp(Wh_GetIntSetting(L"trailOpacity"), 1, 100);
    g_trailMs = Clamp(Wh_GetIntSetting(L"trailMs"), 10, 300);
    g_hideWhenFast = Wh_GetIntSetting(L"hideWhenFast") != 0 ? 1 : 0;
    g_hideSpeed = Clamp(Wh_GetIntSetting(L"hideSpeed"), 0, 300);
}

static bool IsDragWindow(HWND hwnd) {
    if (!hwnd) return false;
    wchar_t cls[64];
    int n = GetClassNameW(hwnd, cls, 64);
    return n == 12 && wcscmp(cls, L"SysDragImage") == 0;
}

// Called with g_gate held. The named event exists only while its owner is alive, so a crashed
// owner or a reused process id can never block later drags.
static const WCHAR kOwnerEventName[] = L"Local\\DragAfterimageTrailOwnerActive";

static bool TryClaimOwnerLocked() {
    if (g_owner) return true;
    if (!g_shared) {
        g_owner = true;
        return true;
    }
    SetLastError(0);
    HANDLE ev = CreateEventW(nullptr, TRUE, TRUE, kOwnerEventName);
    if (!ev) return false;
    DWORD err = GetLastError();
    if (err == ERROR_ALREADY_EXISTS) {
        CloseHandle(ev);
        return false;
    }
    g_ownerEvent = ev;
    g_shared->ownerPid = (LONG)GetCurrentProcessId();
    InterlockedExchange(&g_shared->hideWanted, 0);
    g_owner = true;
    return true;
}

static bool OtherOwnerActive() {
    if (!g_shared) return false;
    if (g_shared->ownerPid == (LONG)GetCurrentProcessId()) return false;
    HANDLE ev = OpenEventW(SYNCHRONIZE, FALSE, kOwnerEventName);
    if (ev) {
        CloseHandle(ev);
        return true;
    }
    return false;
}

// Physical pixel density of a monitor, matching the pointer trail's speed units.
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

static double PxPerCmAt(POINT pt) {
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    HMONITOR mainMon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    UINT dpi = 96, mainDpi = 96, dy;
    if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dy)) || !dpi) dpi = 96;
    if (FAILED(GetDpiForMonitor(mainMon, MDT_EFFECTIVE_DPI, &mainDpi, &dy)) || !mainDpi) mainDpi = 96;
    double mainPx = PixelsPerCm(mainMon, mainDpi);
    return mainPx * dpi / mainDpi;
}

static int RefreshRate(HMONITOR mon) {
    MONITORINFOEXW mi = {};
    mi.cbSize = sizeof(mi);
    DEVMODEW dm = {};
    dm.dmSize = sizeof(dm);
    if (GetMonitorInfoW(mon, &mi) && EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) &&
        dm.dmDisplayFrequency > 1)
        return dm.dmDisplayFrequency;
    return 60;
}

// Crops the visible part of the drag image out of the layered window's source bitmap.
// The returned pixels are top-down premultiplied BGRA, with fully transparent pixels zeroed.
static UINT32* CopyCrop(HDC hdcSrc, int w, int h, int* outW, int* outH, int* outX, int* outY) {
    if (!hdcSrc || w <= 0 || h <= 0 || w > 8192 || h > 8192) return nullptr;
    HBITMAP hbmp = (HBITMAP)GetCurrentObject(hdcSrc, OBJ_BITMAP);
    if (!hbmp) return nullptr;

    const UINT32* bits = nullptr;
    int bw = 0, bh = 0, stride = 0;
    bool topDown = false;
    UINT32* fallback = nullptr;

    DIBSECTION ds = {};
    int dsSize = GetObjectW(hbmp, sizeof(ds), &ds);
    if (dsSize == sizeof(ds) && ds.dsBm.bmBits && ds.dsBm.bmBitsPixel == 32 &&
        ds.dsBm.bmWidth > 0 && ds.dsBm.bmHeight > 0 && ds.dsBm.bmWidthBytes >= ds.dsBm.bmWidth * 4) {
        bw = ds.dsBm.bmWidth;
        bh = ds.dsBm.bmHeight;
        stride = ds.dsBm.bmWidthBytes / 4;
        topDown = ds.dsBmih.biHeight < 0;
        bits = (const UINT32*)ds.dsBm.bmBits;
    } else {
        BITMAP bm = {};
        if (!GetObjectW(hbmp, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight <= 0) return nullptr;
        bw = bm.bmWidth;
        bh = bm.bmHeight;
        stride = bw;
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = bw;
        bi.bmiHeader.biHeight = -bh;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        fallback = (UINT32*)malloc((size_t)bw * bh * 4);
        if (!fallback) return nullptr;
        if (GetDIBits(hdcSrc, hbmp, 0, bh, fallback, &bi, DIB_RGB_COLORS) != bh) {
            free(fallback);
            return nullptr;
        }
        bits = fallback;
        topDown = true;
    }

    int cw = w < bw ? w : bw;
    int ch = h < bh ? h : bh;
    int minX = INT_MAX, minY = INT_MAX, maxX = -1, maxY = -1;
    for (int y = 0; y < ch; y++) {
        const UINT32* row = bits + (topDown ? y : bh - 1 - y) * stride;
        for (int x = 0; x < cw; x++) {
            // Only pixels with alpha are visible. RGB in transparent pixels must not create a block.
            if ((row[x] >> 24) != 0) {
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
            }
        }
    }
    if (maxX < minX || maxY < minY) {
        free(fallback);
        return nullptr;
    }

    // Desktop and Explorer drag images include the item's text label under the icon.
    // Trailing that text turns into a striped ribbon, so keep just the icon block.
    if (maxY > minY) {
        int firstBlank = -1;
        for (int y = minY; y <= maxY && firstBlank < 0; y++) {
            const UINT32* row = bits + (topDown ? y : bh - 1 - y) * stride;
            bool any = false;
            for (int x = minX; x <= maxX; x++) {
                if ((row[x] >> 24) != 0) {
                    any = true;
                    break;
                }
            }
            if (!any) firstBlank = y;
        }
        if (firstBlank > minY && firstBlank < maxY) {
            int topH = firstBlank - minY;
            int botH = maxY - firstBlank + 1;
            int topMinX = INT_MAX, topMaxX = -1;
            for (int y = minY; y < firstBlank; y++) {
                const UINT32* row = bits + (topDown ? y : bh - 1 - y) * stride;
                for (int x = minX; x <= maxX; x++) {
                    if ((row[x] >> 24) != 0) {
                        if (x < topMinX) topMinX = x;
                        if (x > topMaxX) topMaxX = x;
                    }
                }
            }
            int topW = topMaxX >= topMinX ? topMaxX - topMinX + 1 : 0;
            int botMinX = INT_MAX, botMaxX = -1;
            for (int y = firstBlank + 1; y <= maxY; y++) {
                const UINT32* row = bits + (topDown ? y : bh - 1 - y) * stride;
                for (int x = minX; x <= maxX; x++) {
                    if ((row[x] >> 24) != 0) {
                        if (x < botMinX) botMinX = x;
                        if (x > botMaxX) botMaxX = x;
                    }
                }
            }
            int botW = botMaxX >= botMinX ? botMaxX - botMinX + 1 : 0;
            // An icon-like block on top and a centered, text-like label block below it.
            bool labelLayout = botW > 0 && topW >= 8 && topH >= 8 && topW <= 160 && topH <= 160 &&
                               topW * 2 >= topH && topH * 2 >= topW && botH <= topH && botH <= 48 &&
                               botW * 10 >= topW * 6 &&
                               abs((topMinX + topMaxX) - (botMinX + botMaxX)) <= topW / 2;
            if (labelLayout) {
                maxY = firstBlank - 1;
                minX = INT_MAX;
                maxX = -1;
                for (int y = minY; y <= maxY; y++) {
                    const UINT32* row = bits + (topDown ? y : bh - 1 - y) * stride;
                    for (int x = 0; x < cw; x++) {
                        if ((row[x] >> 24) != 0) {
                            if (x < minX) minX = x;
                            if (x > maxX) maxX = x;
                        }
                    }
                }
                if (maxX < minX) {
                    free(fallback);
                    return nullptr;
                }
            }
        }
    }

    int ow = maxX - minX + 1, oh = maxY - minY + 1;
    UINT32* out = (UINT32*)malloc((size_t)ow * oh * 4);
    if (out) {
        for (int y = 0; y < oh; y++) {
            const UINT32* row = bits + (topDown ? (minY + y) : bh - 1 - (minY + y)) * stride;
            UINT32* dst = out + (size_t)y * ow;
            for (int x = 0; x < ow; x++) {
                UINT32 v = row[minX + x];
                dst[x] = (v >> 24) != 0 ? v : 0;
            }
        }
        *outW = ow;
        *outH = oh;
        *outX = minX;
        *outY = minY;
    }
    free(fallback);
    return out;
}

using UpdateLayeredWindow_t = BOOL(WINAPI*)(HWND, HDC, POINT*, SIZE*, HDC, POINT*, COLORREF, BLENDFUNCTION*, DWORD);
static UpdateLayeredWindow_t UpdateLayeredWindow_Original;
using SetWindowPos_t = BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);
static SetWindowPos_t SetWindowPos_Original;
using ShowWindow_t = BOOL(WINAPI*)(HWND, int);
static ShowWindow_t ShowWindow_Original;

static void EnsureStarted();

static bool ShouldHideWindow(HWND hwnd) {
    if (!g_gateInit || !g_started.load(std::memory_order_acquire) || !hwnd) return false;
    if (hwnd != g_dragHwnd.load(std::memory_order_relaxed)) return false;
    EnterCriticalSection(&g_gate);
    bool hide = g_hideWanted && hwnd == g_activeHwnd;
    LeaveCriticalSection(&g_gate);
    return hide;
}

// Shared by UpdateLayeredWindow (which also provides the picture) and SetWindowPos (movement only:
// OLE drop target helpers move the drag image with SetWindowPos without updating its pixels).
static bool RecordInternal(HWND hwnd, HDC hdcSrc, int x, int y, const SIZE* size, bool canCapture, bool synthetic = false) {
    LONGLONG now = Now();
    bool wake = false;
    bool hideNow = false;
    EnterCriticalSection(&g_gate);
    bool newSession = false;
    if (canCapture) {
        if (!size || size->cx <= 0 || size->cy <= 0) {
            LeaveCriticalSection(&g_gate);
            return false;
        }
        newSession = hwnd != g_activeHwnd || now - g_lastSeen > 500;
        if (newSession) {
            if (!TryClaimOwnerLocked()) {
                LeaveCriticalSection(&g_gate);
                return false;
            }
            g_histN = 0;
            g_activeHwnd = hwnd;
            g_sessionActive = true;
            g_hideWanted = false;
            g_lastFast = 0;
            g_lastMove = now;
            g_haveOffset = false;
        }
        g_lastSeen = now;

        bool needCapture = newSession || !g_sprite || size->cx != g_spriteWinW || size->cy != g_spriteWinH ||
                           hdcSrc != g_spriteHdc;
        if (needCapture) {
            free(g_sprite);
            g_sprite = nullptr;
            g_spriteW = g_spriteH = g_spriteOffX = g_spriteOffY = 0;
            g_spriteWinW = size->cx;
            g_spriteWinH = size->cy;
            g_spriteHdc = hdcSrc;
            int sw = 0, sh = 0, sx = 0, sy = 0;
            UINT32* sp = CopyCrop(hdcSrc, size->cx, size->cy, &sw, &sh, &sx, &sy);
            if (sp) {
                g_sprite = sp;
                g_spriteW = sw;
                g_spriteH = sh;
                g_spriteOffX = sx;
                g_spriteOffY = sy;
                Wh_Log(L"Captured drag sprite %dx%d at +%d+%d from window %dx%d", sw, sh, sx, sy, size->cx, size->cy);
            } else {
                Wh_Log(L"No visible drag pixels in %dx%d window", size->cx, size->cy);
            }
        }
        if (!g_sprite) {
            LeaveCriticalSection(&g_gate);
            return false;
        }
    } else {
        if (hwnd != g_activeHwnd || !g_sprite) {
            LeaveCriticalSection(&g_gate);
            return false;
        }
        // SetWindowPos also runs for z-order/show changes at the same place; ignore those.
        g_lastSeen = now;
        if (g_histN > 0 && g_hist[g_histN - 1].x == x && g_hist[g_histN - 1].y == y) {
            bool hide = g_hideWanted;
            LeaveCriticalSection(&g_gate);
            return hide;
        }
    }

    bool hadSample = g_histN > 0;
    bool changed = !hadSample || g_hist[g_histN - 1].x != x || g_hist[g_histN - 1].y != y;
    if (changed) g_lastMove = now;

    // Remember where the drag window sits relative to the cursor. OLE drop targets update the drag
    // window only every few mouse reports, so the trail is sampled from the cursor between updates.
    if (!synthetic && changed) {
        POINT cp;
        if (GetCursorPos(&cp)) {
            g_offX = x - cp.x;
            g_offY = y - cp.y;
            g_haveOffset = true;
        }
    }

    if (changed && g_histN && g_hist[g_histN - 1].t == now) {
        g_hist[g_histN - 1].x = x;
        g_hist[g_histN - 1].y = y;
    } else if (changed || g_histN == 0 || now - g_hist[g_histN - 1].t >= 4) {
        if (g_histN == MAX_SAMPLES) {
            memmove(g_hist, g_hist + 1, (MAX_SAMPLES - 1) * sizeof(Sample));
            g_histN--;
        }
        g_hist[g_histN++] = {x, y, now};
    }
    int trail = g_trailMs.load(std::memory_order_relaxed);
    int keep = trail > SHOW_WINDOW_MS ? trail : SHOW_WINDOW_MS;
    int drop = 0;
    while (g_histN - drop > 1 && now - g_hist[drop].t > keep) drop++;
    if (drop) {
        memmove(g_hist, g_hist + drop, (size_t)(g_histN - drop) * sizeof(Sample));
        g_histN -= drop;
    }

    // Render at half the refresh rate of the monitor under the drag, like the pointer trail.
    HMONITOR mon = MonitorFromPoint(POINT{x, y}, MONITOR_DEFAULTTONEAREST);
    if (newSession || mon != g_mon) {
        g_mon = mon;
        g_pxPerCm = PxPerCmAt(POINT{x, y});
        int hz = RefreshRate(mon);
        int gap = 500 / hz;
        g_gap.store(gap > 3 ? gap : 3, std::memory_order_relaxed);
    }

    // Speed over the trail window and over the last few ms, like the pointer trail.
    double path = 0, recentPath = 0, speed = 0, recentSpeed = 0;
    int j = g_histN - 1;
    while (j > 0 && now - g_hist[j - 1].t <= SHOW_WINDOW_MS) j--;
    for (int i = 1; i < g_histN; i++) {
        double dx = g_hist[i].x - g_hist[i - 1].x, dy = g_hist[i].y - g_hist[i - 1].y;
        double d = sqrt(dx * dx + dy * dy);
        path += d;
        if (i > j) recentPath += d;
    }
    LONGLONG dt = g_histN > 1 ? g_hist[g_histN - 1].t - g_hist[0].t : 0;
    if (dt >= 4) speed = path * 1000.0 / dt;
    LONGLONG recentDt = g_histN > 0 ? now - g_hist[j].t : 0;
    if (recentDt >= 4) recentSpeed = recentPath * 1000.0 / recentDt;

    bool wasHidden = g_hideWanted;
    bool hideWhenFast = g_hideWhenFast.load(std::memory_order_relaxed) != 0;
    int hideSpeed = g_hideSpeed.load(std::memory_order_relaxed);
    if (!hideWhenFast) {
        g_hideWanted = false;
    } else if (hideSpeed <= 0) {
        if (changed && hadSample) {
            g_hideWanted = true;
            g_lastFast = now;
        } else if (g_hideWanted && now - g_lastMove > HOLD_MS) {
            g_hideWanted = false;
        }
    } else if (dt >= 8) {
        // Same speed rule as the pointer trail: hide above the set speed, restore once slow for a moment.
        double hidePx = hideSpeed * g_pxPerCm;
        if (speed > hidePx) {
            g_hideWanted = true;
            g_lastFast = now;
        } else if (g_hideWanted && recentSpeed < hidePx * 0.5 && now - g_lastFast > HOLD_MS) {
            g_hideWanted = false;
        }
    }
    if (g_hideWanted && now - g_lastMove > HIDE_STOP_MS) g_hideWanted = false;
    hideNow = g_hideWanted;

    if (g_sprite && g_spriteW > 0 && g_spriteH > 0 && (size_t)g_spriteW * g_spriteH <= 4u * 1024 * 1024) {
        if (g_dragHwnd.load(std::memory_order_relaxed) != hwnd)
            g_dragHwnd.store(hwnd, std::memory_order_relaxed);
    }
    wake = changed || newSession || hideNow != wasHidden;
    LeaveCriticalSection(&g_gate);
    if (wake) SetEvent(g_wake);
    return hideNow;
}

// OLE drop targets only move their drag image every few mouse reports. Sampling the cursor here
// between those updates keeps the trail smooth regardless of how often the target updates.
static void SampleCursor() {
    POINT cp;
    if (!GetCursorPos(&cp)) return;
    HWND drag;
    int x, y;
    EnterCriticalSection(&g_gate);
    if (!g_sessionActive || !g_activeHwnd || !g_sprite || !g_haveOffset) {
        LeaveCriticalSection(&g_gate);
        return;
    }
    drag = g_activeHwnd;
    x = cp.x + g_offX;
    y = cp.y + g_offY;
    LeaveCriticalSection(&g_gate);
    RecordInternal(drag, nullptr, x, y, nullptr, false, true);
}

static BOOL WINAPI SetWindowPos_Hook(HWND hwnd, HWND after, int x, int y, int cx, int cy, UINT flags) {
    bool isDrag = g_started.load(std::memory_order_acquire) && hwnd &&
                  hwnd == g_dragHwnd.load(std::memory_order_relaxed);
    bool sharedDrag = !isDrag && hwnd && SharedHideActive() && IsDragWindow(hwnd);
    // The drag helper shows the drag window again on every update; keep it hidden while moving fast.
    if ((isDrag && ShouldHideWindow(hwnd)) || sharedDrag) flags = (flags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW;
    BOOL ret = SetWindowPos_Original(hwnd, after, x, y, cx, cy, flags);
    if (isDrag && ret) {
        RECT r;
        if (GetWindowRect(hwnd, &r)) {
            bool hide = RecordInternal(hwnd, nullptr, r.left, r.top, nullptr, false);
            if (hide && IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_HIDE);
        }
    } else if (sharedDrag && ret && SharedHideActive() && IsWindowVisible(hwnd)) {
        ShowWindow(hwnd, SW_HIDE);
    }
    return ret;
}

static BOOL WINAPI ShowWindow_Hook(HWND hwnd, int cmd) {
    if (cmd != SW_HIDE &&
        (ShouldHideWindow(hwnd) || (SharedHideActive() && IsDragWindow(hwnd))))
        cmd = SW_HIDE;
    return ShowWindow_Original(hwnd, cmd);
}

static BOOL WINAPI UpdateLayeredWindow_Hook(HWND hwnd, HDC hdcDst, POINT* pptDst, SIZE* psize, HDC hdcSrc,
                                            POINT* pptSrc, COLORREF crKey, BLENDFUNCTION* pblend, DWORD flags) {
    // The shell's and OLE drop targets' drag picture is a layered window updated with ULW_ALPHA.
    bool hide = false;
    bool dragWindow = hwnd && IsDragWindow(hwnd);
    if (dragWindow && hdcSrc && pptDst && psize && !OtherOwnerActive()) {
        EnsureStarted();
        if (g_started.load(std::memory_order_acquire))
            hide = RecordInternal(hwnd, hdcSrc, pptDst->x, pptDst->y, psize, true);
    }
    BOOL ret = UpdateLayeredWindow_Original(hwnd, hdcDst, pptDst, psize, hdcSrc, pptSrc, crKey, pblend, flags);
    if ((hide || (dragWindow && SharedHideActive())) && IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_HIDE);
    return ret;
}

// ---- render thread ----

static HWND g_overlay;
static HDC g_memDc;
static HBITMAP g_dib;
static HGDIOBJ g_dibOld;
static UINT32* g_bits;
static int g_canvasW, g_canvasH;
static UINT32* g_pic;
static int* g_span;
static int g_picCap;
static int g_picW, g_picH;
static UINT32* g_blur;
static int g_blurCap;
static bool g_shown;
static HWND g_placed;
static RECT g_win, g_inked;
static HWND g_hiddenDrag;

static void ReleaseCanvas() {
    if (g_dib) {
        SelectObject(g_memDc, g_dibOld);
        DeleteObject(g_dib);
        g_dib = nullptr;
    }
    g_bits = nullptr;
    g_canvasW = g_canvasH = 0;
    g_inked = {};
    g_placed = nullptr;
}

static void EnsureCanvas(int w, int h) {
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

static void Wipe() {
    if (!g_bits) return;
    for (int r = g_inked.top; r < g_inked.bottom; r++) {
        memset(g_bits + r * g_canvasW + g_inked.left, 0, (size_t)(g_inked.right - g_inked.left) * 4);
    }
    g_inked = {};
}

static void ShowTarget(bool show) {
    SetWindowPos(g_overlay, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                     (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW | SWP_NOZORDER));
}

static bool g_wasSyncHidden;
static HWND g_hiddenGlobal[16];
static int g_hiddenGlobalN;

// Remembers only the drag windows this process hid, so a window its owner hid on purpose is never shown.
static void HideGlobalDragWindows() {
    HWND h = nullptr;
    while ((h = FindWindowExW(nullptr, h, L"SysDragImage", nullptr)) != nullptr) {
        if (!IsWindow(h) || !IsWindowVisible(h)) continue;
        ShowWindowAsync(h, SW_HIDE);
        bool known = false;
        for (int i = 0; i < g_hiddenGlobalN; i++) known |= g_hiddenGlobal[i] == h;
        if (!known && g_hiddenGlobalN < (int)ARRAYSIZE(g_hiddenGlobal)) g_hiddenGlobal[g_hiddenGlobalN++] = h;
    }
}

static void RestoreGlobalDragWindows() {
    for (int i = 0; i < g_hiddenGlobalN; i++) {
        HWND h = g_hiddenGlobal[i];
        if (!IsWindow(h) || IsWindowVisible(h)) continue;
        if (g_overlay) {
            SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS |
                             SWP_SHOWWINDOW);
        } else {
            ShowWindowAsync(h, SW_SHOWNA);
        }
    }
    g_hiddenGlobalN = 0;
}

static void RaiseVisibleDragWindows() {
    // Put the real drag image above the overlay so the live item stays crisp.
    HWND h = nullptr;
    while ((h = FindWindowExW(nullptr, h, L"SysDragImage", nullptr)) != nullptr) {
        if (IsWindow(h) && IsWindowVisible(h)) {
            SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
        }
    }
}

static void RestoreHiddenDrag() {
    if (!g_hiddenDrag) return;
    HWND h = g_hiddenDrag;
    g_hiddenDrag = nullptr;
    if (!IsWindow(h)) return;
    if (g_overlay) {
        // Show it again above the fading copies.
        SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS | SWP_SHOWWINDOW);
    } else {
        ShowWindowAsync(h, SW_SHOWNA);
    }
}

// Hides or restores the real dragged window according to the latest speed decision.
static void SyncHide() {
    bool hide, owner;
    HWND drag;
    EnterCriticalSection(&g_gate);
    owner = g_owner;
    if (!g_hideWhenFast.load(std::memory_order_relaxed)) g_hideWanted = false;
    if (g_hideWanted && Now() - g_lastMove > HIDE_STOP_MS) g_hideWanted = false;
    hide = g_hideWanted;
    drag = g_dragHwnd.load(std::memory_order_relaxed);
    LeaveCriticalSection(&g_gate);
    if (!owner) return;

    if (g_shared) InterlockedExchange(&g_shared->hideWanted, hide ? 1 : 0);
    if (hide) {
        if (drag && IsWindow(drag)) {
            if (g_hiddenDrag && g_hiddenDrag != drag) RestoreHiddenDrag();
            g_hiddenDrag = drag;
            if (IsWindowVisible(drag)) ShowWindowAsync(drag, SW_HIDE);
        } else if (g_hiddenDrag && !IsWindow(g_hiddenDrag)) {
            g_hiddenDrag = nullptr;
        }
        // The drag image may now live in another app, whose updates also re-show it.
        HideGlobalDragWindows();
        g_wasSyncHidden = true;
    } else {
        RestoreHiddenDrag();
        if (g_wasSyncHidden) {
            RestoreGlobalDragWindows();
            g_wasSyncHidden = false;
        }
    }
}

static bool Update(const RECT* dirty) {
    POINT dst = {g_win.left, g_win.top}, src = {0, 0};
    SIZE size = {g_win.right - g_win.left, g_win.bottom - g_win.top};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UPDATELAYEREDWINDOWINFO u = {sizeof(u), nullptr, &dst, &size, g_memDc, &src, 0, &bf, ULW_ALPHA, dirty};
    return UpdateLayeredWindowIndirect(g_overlay, &u);
}

static void Blend(int a, int ox, int oy) {
    UINT32 k = (UINT32)a + 1;
    for (int y = 0; y < g_picH; y++) {
        UINT32* row = g_bits + (oy + y) * g_canvasW + ox;
        const UINT32* src = g_pic + (size_t)y * g_picW;
        for (int x = g_span[2 * y]; x < g_span[2 * y + 1]; x++) {
            UINT32 s = src[x];
            if ((s >> 24) == 0) continue;
            s = ((s & 0xFF00FF) * k >> 8 & 0xFF00FF) | ((s >> 8 & 0xFF00FF) * k & 0xFF00FF00);
            UINT32 inv = 256 - (s >> 24), d = row[x];
            row[x] = s + (((d & 0xFF00FF) * inv >> 8 & 0xFF00FF) | ((d >> 8 & 0xFF00FF) * inv & 0xFF00FF00));
        }
    }
}

static bool Hide() {
    if (g_shown) {
        ShowTarget(false);
        g_shown = false;
    }
    return false;
}

static void EndSession() {
    bool wasOwner;
    EnterCriticalSection(&g_gate);
    wasOwner = g_owner;
    g_sessionActive = false;
    g_activeHwnd = nullptr;
    g_histN = 0;
    g_hideWanted = false;
    g_lastFast = 0;
    g_haveOffset = false;
    g_dragHwnd.store(nullptr, std::memory_order_relaxed);
    g_owner = false;
    LeaveCriticalSection(&g_gate);
    if (g_shared && wasOwner) {
        LONG self = (LONG)GetCurrentProcessId();
        InterlockedCompareExchange(&g_shared->ownerPid, 0, self);
        InterlockedExchange(&g_shared->hideWanted, 0);
    }
    if (wasOwner && g_ownerEvent) {
        CloseHandle(g_ownerEvent);
        g_ownerEvent = nullptr;
    }
    Hide();
    // The owner hides or destroys the drag image at the drop; never show anything here.
    g_hiddenDrag = nullptr;
    g_hiddenGlobalN = 0;
    g_wasSyncHidden = false;
}

// 5-tap-like separable smoothing (1-2-1 horizontally then vertically) that takes the
// one-pixel hatching out of repeated thin edges without softening the whole trail much.
static inline UINT32 Smooth3(UINT32 a, UINT32 b, UINT32 c) {
    UINT32 lo = (a & 0x00FF00FF) + (((b & 0x00FF00FF) << 1) & 0x01FE01FE) + (c & 0x00FF00FF);
    UINT32 hi = ((a >> 8) & 0x00FF00FF) + ((((b >> 8) & 0x00FF00FF) << 1) & 0x01FE01FE) +
                ((c >> 8) & 0x00FF00FF);
    return ((lo >> 2) & 0x00FF00FF) | (((hi >> 2) & 0x00FF00FF) << 8);
}

static void SmoothInk(int ox, int oy, int w, int h) {
    if (!g_bits || w < 3 || h < 3 || ox < 0 || oy < 0 || ox + w > g_canvasW || oy + h > g_canvasH) return;
    size_t n = (size_t)w * h;
    if ((int)n > g_blurCap) {
        UINT32* nb = (UINT32*)malloc(n * 4);
        if (!nb) return;
        free(g_blur);
        g_blur = nb;
        g_blurCap = (int)n;
    }
    if (!g_blur) return;
    for (int y = 0; y < h; y++) {
        const UINT32* row = g_bits + (size_t)(oy + y) * g_canvasW + ox;
        UINT32* dst = g_blur + (size_t)y * w;
        for (int x = 0; x < w; x++) {
            UINT32 l = x > 0 ? row[x - 1] : 0;
            UINT32 c = row[x];
            UINT32 r = x + 1 < w ? row[x + 1] : 0;
            dst[x] = Smooth3(l, c, r);
        }
    }
    for (int y = 0; y < h; y++) {
        const UINT32* up = y > 0 ? g_blur + (size_t)(y - 1) * w : nullptr;
        const UINT32* mid = g_blur + (size_t)y * w;
        const UINT32* dn = y + 1 < h ? g_blur + (size_t)(y + 1) * w : nullptr;
        UINT32* row = g_bits + (size_t)(oy + y) * g_canvasW + ox;
        for (int x = 0; x < w; x++) {
            row[x] = Smooth3(up ? up[x] : 0, mid[x], dn ? dn[x] : 0);
        }
    }
}

static bool Paint(int sw, int sh, const Copy* c, int n, int x, int y, int w, int h, POINT at) {
    RECT box = {x, y, x + w, y + h};
    bool fits = g_dib && g_placed == g_overlay && box.left >= g_win.left && box.top >= g_win.top &&
                box.right <= g_win.right && box.bottom <= g_win.bottom;
    bool full = !fits;
    if (!fits) {
        MONITORINFO mi = {sizeof(mi)};
        if (!GetMonitorInfoW(MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST), &mi)) return false;
        RECT mon = mi.rcMonitor;
        int hw = (mon.right - mon.left) / 4, hh = (mon.bottom - mon.top) / 4, margin = sw > sh ? sw : sh;
        RECT win = {at.x - hw, at.y - hh, at.x + hw, at.y + hh};
        InflateRect(&mon, margin, margin);
        IntersectRect(&win, &win, &mon);
        UnionRect(&win, &win, &box);
        EnsureCanvas(win.right - win.left, win.bottom - win.top);
        if (!g_dib) return false;
        g_win = win;
    }
    RECT inked = g_inked;
    Wipe();
    int ox = x - g_win.left, oy = y - g_win.top;
    for (int i = 0; i < n; i++) {
        int a = (int)(c[i].a * 255 + 0.5f);
        if (a > 0 && c[i].x >= 0 && c[i].y >= 0 && c[i].x + sw <= w && c[i].y + sh <= h) {
            Blend(a, c[i].x + ox, c[i].y + oy);
        }
    }
    SmoothInk(ox, oy, w, h);
    SmoothInk(ox, oy, w, h);
    // While the real drag image is hidden, keep a crisp copy at its current position.
    bool showCrisp;
    EnterCriticalSection(&g_gate);
    showCrisp = g_hideWanted;
    LeaveCriticalSection(&g_gate);
    int peak = (int)(g_opacity.load(std::memory_order_relaxed) / 100.0 * 255.0 + 0.5);
    int lx = at.x - g_win.left, ly = at.y - g_win.top;
    if (showCrisp && peak > 0 && lx >= 0 && ly >= 0 && lx + g_picW <= g_win.right - g_win.left &&
        ly + g_picH <= g_win.bottom - g_win.top && lx + g_picW <= g_canvasW && ly + g_picH <= g_canvasH) {
        Blend(peak, lx, ly);
    }
    RECT ink = {ox, oy, ox + w, oy + h}, dirty;
    UnionRect(&dirty, &inked, &ink);
    g_inked = ink;
    bool ok = Update(full ? nullptr : &dirty);
    if (!ok) {
        g_placed = nullptr;
        return false;
    }
    g_placed = g_overlay;
    return true;
}

static bool Draw(int sw, int sh, const Copy* c, int n, int x, int y, int w, int h, POINT at) {
    if (!Paint(sw, sh, c, n, x, y, w, h, at)) return false;
    if (!g_shown) {
        ShowTarget(true);
        g_shown = true;
        // Keep the real drag picture (wherever its process is) above the fading copies.
        RaiseVisibleDragWindows();
    }
    return true;
}

static bool Render() {
    static Sample pts[MAX_SAMPLES];
    static Copy copies[COPY_BUF];
    int np, sw, sh, sx, sy;
    bool have;
    EnterCriticalSection(&g_gate);
    np = g_histN;
    if (np > MAX_SAMPLES) np = MAX_SAMPLES;
    memcpy(pts, g_hist, (size_t)np * sizeof(Sample));
    sw = g_spriteW;
    sh = g_spriteH;
    sx = g_spriteOffX;
    sy = g_spriteOffY;
    have = g_sprite != nullptr && sw > 0 && sh > 0 && (size_t)sw * sh <= 1024 * 1024;
    if (have) {
        int npx = sw * sh;
        if (!g_pic || npx > g_picCap) {
            free(g_pic);
            free(g_span);
            g_pic = (UINT32*)malloc((size_t)npx * 4);
            g_span = (int*)malloc((size_t)sh * 2 * sizeof(int));
            g_picCap = (g_pic && g_span) ? npx : 0;
            if (!g_pic || !g_span) {
                free(g_pic);
                free(g_span);
                g_pic = nullptr;
                g_span = nullptr;
            }
        }
        if (g_pic && g_span) {
            memcpy(g_pic, g_sprite, (size_t)npx * 4);
            g_picW = sw;
            g_picH = sh;
        } else {
            have = false;
        }
    }
    LeaveCriticalSection(&g_gate);

    if (!have || np < 2) return Hide();
    for (int y = 0; y < sh; y++) {
        int a = 0, b = sw;
        while (a < sw && (g_pic[(size_t)y * sw + a] >> 24) == 0) a++;
        while (b > a && (g_pic[(size_t)y * sw + b - 1] >> 24) == 0) b--;
        g_span[2 * y] = a;
        g_span[2 * y + 1] = b;
    }

    LONGLONG now = Now();
    double total = 0;
    bool anyMove = false;
    for (int i = 1; i < np; i++) {
        double dx = pts[i].x - pts[i - 1].x, dy = pts[i].y - pts[i - 1].y;
        double d = sqrt(dx * dx + dy * dy);
        if (d >= 0.5) {
            anyMove = true;
            total += d;
        }
    }
    if (!anyMove) return Hide();

    double step = total / MAX_COPIES > 1 ? total / MAX_COPIES : 1;
    double size = sw > sh ? sw : sh;
    double cover = COVER_PX * size / 32.0, peak = g_opacity.load(std::memory_order_relaxed) / 100.0;
    double trail = g_trailMs.load(std::memory_order_relaxed);
    int n = 0;
    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
    for (int i = 1; i < np && n < COPY_BUF; i++) {
        Sample a = pts[i - 1], b = pts[i];
        double dx = b.x - a.x, dy = b.y - a.y, d = sqrt(dx * dx + dy * dy);
        if (d < 0.5) continue;
        int k = (int)(d / step);
        if (k < 1) k = 1;
        for (int c = 0; c < k && n < COPY_BUF; c++) {
            double t = (double)c / k;
            double age = (now - (a.t + (b.t - a.t) * t)) / trail;
            if (age < 0) age = 0;
            if (age >= 1) continue;
            double life = 1.0 - age * age;
            double target = peak * life;
            double overlap = cover / step;
            double alpha = overlap > 1 ? 1 - pow(1 - target, 1 / overlap) : target;
            if (alpha * 255 < 0.5) continue;
            int px = (int)lround(a.x + dx * t) + sx;
            int py = (int)lround(a.y + dy * t) + sy;
            copies[n++] = {px, py, alpha > 1 ? 1.0f : (float)alpha};
            if (px < minX) minX = px;
            if (py < minY) minY = py;
            if (px + sw > maxX) maxX = px + sw;
            if (py + sh > maxY) maxY = py + sh;
        }
    }
    if (!n) return Hide();
    int latestX = pts[np - 1].x + sx, latestY = pts[np - 1].y + sy;
    if (latestX < minX) minX = latestX;
    if (latestY < minY) minY = latestY;
    if (latestX + sw > maxX) maxX = latestX + sw;
    if (latestY + sh > maxY) maxY = latestY + sh;
    for (int i = 0; i < n; i++) {
        copies[i].x -= minX;
        copies[i].y -= minY;
    }
    POINT at = {latestX, latestY};
    return Draw(sw, sh, copies, n, minX, minY, maxX - minX, maxY - minY, at);
}

static LRESULT CALLBACK OverlayProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    return DefWindowProcW(h, msg, wp, lp);
}

static DWORD WINAPI RenderThread(void*) {
    HINSTANCE inst = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)&OverlayProc, &inst)) {
        Wh_Log(L"Could not get the mod module");
        SetEvent(g_ready);
        return 0;
    }
    WNDCLASSW wc = {};
    wc.lpfnWndProc = OverlayProc;
    wc.hInstance = inst;
    wc.lpszClassName = L"DragAfterimageTrailOverlay";
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClassW failed: %u", GetLastError());
        SetEvent(g_ready);
        return 0;
    }
    g_overlay = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                                wc.lpszClassName, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, inst, nullptr);
    g_memDc = CreateCompatibleDC(nullptr);
    if (!g_overlay || !g_memDc) {
        Wh_Log(L"Could not create overlay window");
        if (g_overlay) DestroyWindow(g_overlay);
        g_overlay = nullptr;
        if (g_memDc) DeleteDC(g_memDc);
        g_memDc = nullptr;
        UnregisterClassW(wc.lpszClassName, inst);
        SetEvent(g_ready);
        return 0;
    }
    g_overlayReady.store(true, std::memory_order_release);
    SetEvent(g_ready);

    LONGLONG lastDraw = -1000;
    LONGLONG lastSample = -1000;
    LONGLONG lastAliveCheck = -1000;
    bool renderRequested = false;
    bool timerHigh = false;
    while (!g_stop.load(std::memory_order_acquire)) {
        // Pump messages so this thread's overlay window can be shown, hidden and updated.
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_stop.store(true, std::memory_order_release);
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_stop.load(std::memory_order_acquire)) break;

        LONGLONG now = Now();
        int gap = g_gap.load(std::memory_order_relaxed);
        LONGLONG sampleGap = gap > 4 ? 4 : gap;
        bool ownerSession;
        EnterCriticalSection(&g_gate);
        ownerSession = g_sessionActive && g_owner;
        LeaveCriticalSection(&g_gate);
        if (ownerSession && now - lastAliveCheck >= 16) {
            lastAliveCheck = now;
            // A drag ends when the mouse button comes up. Don't depend on the drag window:
            // some apps don't keep one around, and screenshots can briefly disturb it.
            // Checking both buttons covers swapped buttons and Explorer's right-button drags.
            if (((GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON)) & 0x8000) == 0) {
                EndSession();
                ownerSession = false;
            }
        }
        bool dragging = g_dragHwnd.load(std::memory_order_relaxed) != nullptr;
        if (dragging && now - lastSample >= sampleGap) {
            lastSample = now;
            SampleCursor();
            dragging = g_dragHwnd.load(std::memory_order_relaxed) != nullptr;
        }

        SyncHide();

        now = Now();
        bool active;
        EnterCriticalSection(&g_gate);
        active = g_shown || g_hideWanted;
        LeaveCriticalSection(&g_gate);

        if (renderRequested && now - lastDraw >= gap) {
            lastDraw = now;
            renderRequested = false;
            Render();
            continue;
        }

        if (dragging || active || renderRequested) {
            if (!timerHigh) {
                timeBeginPeriod(1);
                timerHigh = true;
            }
        } else if (timerHigh) {
            timeEndPeriod(1);
            timerHigh = false;
        }

        DWORD timeout = INFINITE;
        if (dragging) {
            LONGLONG wait = sampleGap - (now - lastSample);
            timeout = wait > 0 ? (DWORD)wait : 0;
        } else if (active || renderRequested) {
            LONGLONG wait = gap - (now - lastDraw);
            timeout = wait > 0 ? (DWORD)wait : 0;
        }
        DWORD r = MsgWaitForMultipleObjects(1, &g_wake, FALSE, timeout, QS_ALLINPUT);
        if (g_stop.load(std::memory_order_acquire)) break;
        if (r == WAIT_OBJECT_0) {
            renderRequested = true;
        } else if (r == WAIT_TIMEOUT) {
            if (active || renderRequested) renderRequested = true;
        }
    }
    if (timerHigh) timeEndPeriod(1);
    EndSession();
    ReleaseCanvas();
    if (g_overlay) {
        DestroyWindow(g_overlay);
        g_overlay = nullptr;
    }
    if (g_memDc) {
        DeleteDC(g_memDc);
        g_memDc = nullptr;
    }
    UnregisterClassW(wc.lpszClassName, inst);
    free(g_pic);
    g_pic = nullptr;
    free(g_span);
    g_span = nullptr;
    free(g_blur);
    g_blur = nullptr;
    g_blurCap = 0;
    return 0;
}

static BOOL CALLBACK StartOnce(PINIT_ONCE, PVOID, PVOID*) {
    g_histN = 0;
    g_activeHwnd = nullptr;
    g_spriteHdc = nullptr;
    g_lastSeen = -10000;
    g_lastMove = 0;
    g_lastFast = 0;
    g_hideWanted = false;
    g_haveOffset = false;
    g_owner = false;
    g_sessionActive = false;
    g_wasSyncHidden = false;
    g_mon = nullptr;
    g_pxPerCm = 0;
    g_overlayReady.store(false, std::memory_order_relaxed);
    g_gap.store(FRAME_GAP_MS, std::memory_order_relaxed);
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_wake || !g_ready) return TRUE;
    g_thread = CreateThread(nullptr, 0, RenderThread, nullptr, 0, nullptr);
    if (!g_thread) return TRUE;
    WaitForSingleObject(g_ready, 5000);
    g_started.store(g_overlayReady.load(std::memory_order_acquire), std::memory_order_release);
    return TRUE;
}

static void EnsureStarted() {
    InitOnceExecuteOnce(&g_initOnce, StartOnce, nullptr, nullptr);
}

BOOL Wh_ModInit() {
    LoadSettings();
    QueryPerformanceFrequency(&g_freq);
    QueryPerformanceCounter(&g_start);
    InitializeCriticalSection(&g_gate);
    g_gateInit = true;

    g_sharedMap = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(TrailShared),
                                     L"Local\\DragAfterimageTrailShared");
    if (g_sharedMap) g_shared = (TrailShared*)MapViewOfFile(g_sharedMap, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(TrailShared));

    auto user32 = GetModuleHandleW(L"user32.dll");
    UpdateLayeredWindow_Original = (UpdateLayeredWindow_t)GetProcAddress(user32, "UpdateLayeredWindow");
    if (!UpdateLayeredWindow_Original ||
        !WindhawkUtils::SetFunctionHook(UpdateLayeredWindow_Original, UpdateLayeredWindow_Hook, &UpdateLayeredWindow_Original)) {
        Wh_Log(L"Could not hook UpdateLayeredWindow");
        if (g_shared) {
            UnmapViewOfFile(g_shared);
            g_shared = nullptr;
        }
        if (g_sharedMap) {
            CloseHandle(g_sharedMap);
            g_sharedMap = nullptr;
        }
        DeleteCriticalSection(&g_gate);
        g_gateInit = false;
        return FALSE;
    }
    SetWindowPos_Original = (SetWindowPos_t)GetProcAddress(user32, "SetWindowPos");
    if (SetWindowPos_Original)
        WindhawkUtils::SetFunctionHook(SetWindowPos_Original, SetWindowPos_Hook, &SetWindowPos_Original);
    ShowWindow_Original = (ShowWindow_t)GetProcAddress(user32, "ShowWindow");
    if (ShowWindow_Original)
        WindhawkUtils::SetFunctionHook(ShowWindow_Original, ShowWindow_Hook, &ShowWindow_Original);
    Wh_Log(L"Init");
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    g_stop.store(true, std::memory_order_release);
    g_started.store(false, std::memory_order_release);
    if (g_wake) SetEvent(g_wake);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
    if (g_wake) {
        CloseHandle(g_wake);
        g_wake = nullptr;
    }
    if (g_shared) {
        if (g_owner) {
            LONG self = (LONG)GetCurrentProcessId();
            InterlockedCompareExchange(&g_shared->ownerPid, 0, self);
            InterlockedExchange(&g_shared->hideWanted, 0);
        }
        UnmapViewOfFile(g_shared);
        g_shared = nullptr;
    }
    if (g_ownerEvent) {
        CloseHandle(g_ownerEvent);
        g_ownerEvent = nullptr;
    }
    if (g_sharedMap) {
        CloseHandle(g_sharedMap);
        g_sharedMap = nullptr;
    }
    if (g_gateInit) {
        EnterCriticalSection(&g_gate);
        free(g_sprite);
        g_sprite = nullptr;
        g_spriteW = g_spriteH = g_spriteOffX = g_spriteOffY = 0;
        LeaveCriticalSection(&g_gate);
        DeleteCriticalSection(&g_gate);
        g_gateInit = false;
    }
    Wh_Log(L"Uninit");
}
