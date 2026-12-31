// ==WindhawkMod==
// @id              desktop-refresh-no-flash
// @name            Desktop Refresh Without Flash
// @description     Crossfades the desktop icons when the desktop refreshes or Explorer reloads them, instead of flashing a blank/white frame. Requires Windows 11 version 24H2 or later
// @version         1.1
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -ldwmapi -lwtsapi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Refresh Without Flash

When the desktop refreshes (F5 or right-click > Refresh), Explorer clears the
icon list and fills it again, and for a few frames the icons disappear or the
desktop flashes white. Explorer also reloads the icons' images by itself now
and then (after signing in, or when a program changes file associations) and
shows them half-loaded on the way.

![F5 on the desktop without the mod, then with it (half speed)](https://raw.githubusercontent.com/akilluminati47/desktop-refresh-no-flash/main/demo.gif)

**Requires Windows 11 version 24H2 or later.** The mod relies on the newer
desktop layout, where the icons are drawn on a transparent layer of their own.
On older versions it does nothing.

This mod turns each of these into a crossfade:

* When a refresh starts, the mod takes a snapshot of the icons only, with
  their transparency, and shows it in place of the live icons. An animated or
  video wallpaper keeps playing behind it.
* Explorer refreshes the icon list out of sight.
* When the new icons are ready and have stopped changing, the snapshot fades
  into them. Icons that didn't change stay exactly as they were; only what
  changed fades.
* A refresh is caught however it starts: F5, the context menu, or another
  program that makes Explorer empty the icon list and fill it again.
* So are the image reloads: a few seconds after signing in (unlocking the
  PC), after a program changes file associations (installers do), after a
  display change, and after waking from sleep or from a turned-off screen.
* The icons stay clickable. Clicking or typing on the desktop during a
  crossfade shows the result as soon as the icons are stable.
* There is always a hard limit ("Maximum hold"), so the live icons always come
  back.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- fadeMs: 250
  $name: Fade duration (ms)
  $description: How long changed icons take to fade from old to new. 0 swaps them at once
- quietMs: 150
  $name: Quiet time (ms)
  $description: How long the icon list must stop changing before the new icons are captured
- startTimeoutMs: 400
  $name: Start timeout (ms)
  $description: If a refresh was requested but the icon list doesn't change within this time, go ahead anyway
- maxHoldMs: 3000
  $name: Maximum hold (ms)
  $description: Always show the live icons again after this long, even if the refresh is still running
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <shlobj.h>
#include <wtsapi32.h>

#include <algorithm>
#include <vector>

EXTERN_C IMAGE_DOS_HEADER __ImageBase;

struct {
    int fadeMs;
    int quietMs;
    int startTimeoutMs;
    int maxHoldMs;
} g_settings;

enum Role : DWORD_PTR {
    ROLE_LISTVIEW = 1,
    ROLE_DEFVIEW = 2,
    ROLE_ROOT = 3,  // The desktop's top-level window (Progman).
};

constexpr UINT_PTR kTimerId = 0xD5F1A5;
constexpr UINT kHoldTickMs = 30;
constexpr DWORD kSettleIntervalMs = 50;
constexpr UINT kFadeTickMs = 10;

// Explorer command ids that refresh a shell view.
constexpr WORD kCmdRefreshView = 28931;   // SFVIDM_MISC_REFRESH (0x7103)
constexpr WORD kCmdRefreshFrame = 41504;  // Explorer "Refresh" (0xA220)

// The live icons' alpha while the snapshot is shown. Not 0: Windows passes
// the mouse through a layered window at alpha 0 to the window behind the
// icons, while at 1 (invisible) the icons still get it.
constexpr BYTE kHiddenAlpha = 1;

constexpr wchar_t kOverlayClass[] = L"Windhawk_DesktopRefreshNoFlash_Overlay";

// GUID_CONSOLE_DISPLAY_STATE: the console display turned off, on or dimmed.
constexpr GUID kConsoleDisplayState = {
    0x6fe69556,
    0x704a,
    0x47a0,
    {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};

// Windows we are attached to. Written on attach, used on the desktop thread.
HWND g_listView;
HWND g_defView;
HWND g_root;

UINT g_msgEndHold;
UINT g_msgShellChange;
bool g_unloading;

// Notification registrations.
ULONG g_shellNotifyId;
HPOWERNOTIFY g_displayNotify;

HINSTANCE ModuleInstance() {
    return (HINSTANCE)&__ImageBase;
}

// ---------------------------------------------------------------------------
// State. Everything below is only touched on the desktop window's thread.
// ---------------------------------------------------------------------------

// A capture of the icon layer: premultiplied BGRA, top-down, covering rc
// (list view client coordinates).
struct Layer {
    RECT rc{};
    std::vector<DWORD> px;
};

int RectWidth(const RECT& rc) {
    return rc.right - rc.left;
}

int RectHeight(const RECT& rc) {
    return rc.bottom - rc.top;
}

enum class Phase {
    None,
    Hold,    // Showing the snapshot while Explorer refreshes.
    Settle,  // Refresh looks done; waiting for two identical captures.
    Fade,    // Crossfading the snapshot into the new icons.
};

// What started a hold.
enum class Trigger {
    Refresh,  // A refresh was asked for: let pending paints in, then capture.
    Rebuilt,  // The icon list was emptied or rebuilt: capture as shown.
    Reload,   // A repaint caught by the reload watch: capture as shown.
};

Phase g_phase = Phase::None;
DWORD g_holdStart;
DWORD g_lastActivity;
DWORD g_lastSettleCapture;
DWORD g_fadeStart;
bool g_sawActivity;
bool g_lvRedrawOff;
// Explorer rebuilds the icon list (a refresh, however it was started) with
// redraw off: it empties the list and fills it again through the IListView
// interface, which bypasses the window procedure, and the first repaint
// after redraw comes back on shows the icons half-drawn. Paints while redraw
// is off don't reach the screen, so when redraw comes back on after the list
// shrank, the screen still shows the old icons: a hold starts right then.
int g_redrawOffCount;     // Item count when redraw was turned off.
int g_redrawOffMinCount;  // Lowest item count seen since.
int g_lastCount;
// Item count before the refresh; the hold waits for the list to refill.
int g_expectCount;
// Where the list view's client area was on screen when the hold started.
POINT g_holdOrigin;

// Explorer reloads the icons' images by itself a few seconds after a sign-in,
// after a program changes file associations, and after display changes or
// waking up, and repaints them half-loaded on the way. Each of these arms a
// watch; while it is armed, Explorer turning redraw off, or a repaint of most
// of the icons, starts a hold right before it runs.
constexpr DWORD kReloadWatchMs = 10000;
constexpr DWORD kReloadQuietMs = 300;
DWORD g_watchUntil;    // End of the watch; 0 when not watching.
bool g_reloadHold;     // The current hold was started by the watch.
bool g_holdSawRedraw;  // Explorer turned redraw off during the current hold.
bool g_capturing;      // Inside Capture(), letting pending paints in.

// The user clicking or typing on the desktop. Repaints right after are
// theirs (a selection, a rename box), not a reload, and so is anything that
// happens while the list view handles a mouse button: dragging icons or a
// selection rectangle runs inside it.
constexpr DWORD kInputRecentMs = 500;
DWORD g_lastInput;
int g_inMouseButton;
bool g_inputInHold;  // Show the result as soon as the icons are stable.

// GUID_CONSOLE_DISPLAY_STATE: 0 off, 1 on, 2 dimmed.
DWORD g_displayState = 1;

// Where the icons were last seen settled. In the middle of an update the list
// view can briefly report its items in a much smaller area; snapshots always
// include this area too.
RECT g_iconArea;

Layer g_old;  // The icons when the refresh started.
Layer g_new;  // The latest capture while settling.
bool g_haveNew;

// Crossfade source and target, in overlay coordinates, and the bounding box
// of the pixels that differ between them.
std::vector<DWORD> g_from;
std::vector<DWORD> g_to;
RECT g_diff;

// The overlay: a layered popup right above the desktop window, below every
// other window, showing the snapshot with per-pixel alpha.
HWND g_overlay;
HDC g_overlayDC;
HBITMAP g_overlayBmp;
HGDIOBJ g_overlayPrevBmp;
DWORD* g_overlayBits;
RECT g_overlayRc;  // List view client coordinates.

// SHELLDLL_DefView is a layered child window; the live icons are hidden by
// turning its alpha down while the overlay shows the snapshot.
bool g_defViewHidden;
COLORREF g_dvKey;
BYTE g_dvAlpha;
DWORD g_dvFlags;

LRESULT CALLBACK SubclassProc(HWND hWnd,
                              UINT uMsg,
                              WPARAM wParam,
                              LPARAM lParam,
                              DWORD_PTR dwRefData);

// ---------------------------------------------------------------------------
// Capturing the icon layer
// ---------------------------------------------------------------------------

// Bounds of all icons and labels, padded for their shadows, in list view
// client coordinates. Empty if there are no icons.
RECT IconsBounds(HWND lv) {
    RECT bounds{};
    int count = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    for (int i = 0; i < count; i++) {
        RECT r{};
        r.left = LVIR_BOUNDS;
        if (SendMessageW(lv, LVM_GETITEMRECT, i, (LPARAM)&r)) {
            UnionRect(&bounds, &bounds, &r);
        }
    }
    if (IsRectEmpty(&bounds)) {
        return RECT{};
    }

    UINT dpi = GetDpiForWindow(lv);
    int pad = MulDiv(16, dpi ? dpi : 96, 96);
    InflateRect(&bounds, pad, pad);

    RECT client;
    GetClientRect(lv, &client);
    IntersectRect(&bounds, &bounds, &client);
    return bounds;
}

// How many icons the list view's pending repaint covers, of count. Explorer
// redraws all of them, or a good part, when it reloads them; a hover
// highlight or a click repaints one or two.
int IconsToRepaint(HWND lv, int& count) {
    count = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    if (count <= 0) {
        return 0;
    }
    HRGN rgn = CreateRectRgn(0, 0, 0, 0);
    if (!rgn) {
        return 0;
    }
    int covered = 0;
    if (GetUpdateRgn(lv, rgn, FALSE) > NULLREGION) {
        for (int i = 0; i < count; i++) {
            RECT r{};
            r.left = LVIR_BOUNDS;
            if (SendMessageW(lv, LVM_GETITEMRECT, i, (LPARAM)&r) &&
                RectInRegion(rgn, &r)) {
                covered++;
            }
        }
    }
    DeleteObject(rgn);
    return covered;
}

// Captures the icon layer exactly as Windows composites it: the list view
// draws into the redirection surface of SHELLDLL_DefView (a layered child
// window), which holds premultiplied BGRA with real per-pixel alpha; reading
// it through the list view's DC returns those pixels unchanged.
//
// flushPaints lets pending paints reach the surface first. Without it, the
// capture is exactly what is on screen now.
bool Capture(HWND lv, const RECT& rc, Layer& out, bool flushPaints) {
    out = {};
    if (IsRectEmpty(&rc)) {
        return false;
    }
    int w = RectWidth(rc);
    int h = RectHeight(rc);

    if (flushPaints) {
        g_capturing = true;
        UpdateWindow(lv);
        g_capturing = false;
    }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) {
        return false;
    }
    void* bits = nullptr;
    HBITMAP bmp =
        CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) {
        DeleteDC(dc);
        return false;
    }
    HGDIOBJ prev = SelectObject(dc, bmp);

    bool copied = false;
    if (HDC src = GetDC(lv)) {
        copied = BitBlt(dc, 0, 0, w, h, src, rc.left, rc.top, SRCCOPY);
        ReleaseDC(lv, src);
    }
    GdiFlush();

    size_t n = (size_t)w * h;
    size_t clear = 0;
    size_t visible = 0;
    if (copied) {
        const DWORD* p = (const DWORD*)bits;
        out.rc = rc;
        out.px.resize(n);
        for (size_t i = 0; i < n; i++) {
            DWORD px = p[i];
            DWORD a = px >> 24;
            // Keep it valid premultiplied data for UpdateLayeredWindow.
            DWORD c0 = std::min(px & 0xFF, a);
            DWORD c1 = std::min((px >> 8) & 0xFF, a);
            DWORD c2 = std::min((px >> 16) & 0xFF, a);
            out.px[i] = (a << 24) | (c2 << 16) | (c1 << 8) | c0;
            if (a == 0) {
                clear++;
            } else if (a > 16) {
                visible++;
            }
        }
    }

    SelectObject(dc, prev);
    DeleteObject(bmp);
    DeleteDC(dc);

    // A capture with nothing on it, or with no transparency at all (this
    // Windows build doesn't keep the icons in a per-pixel alpha surface),
    // would hide the icons or cover the wallpaper: don't use it.
    if (!copied || visible == 0 || clear < n / 20) {
        Wh_Log(L"Capture rejected: copied=%d, %u px, %u clear, %u visible",
               copied, (UINT)n, (UINT)clear, (UINT)visible);
        out = {};
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Overlay
// ---------------------------------------------------------------------------

void OverlayDestroy() {
    if (g_overlay) {
        DestroyWindow(g_overlay);
        g_overlay = nullptr;
    }
    if (g_overlayDC) {
        if (g_overlayPrevBmp) {
            SelectObject(g_overlayDC, g_overlayPrevBmp);
        }
        DeleteDC(g_overlayDC);
        g_overlayDC = nullptr;
    }
    if (g_overlayBmp) {
        DeleteObject(g_overlayBmp);
        g_overlayBmp = nullptr;
    }
    g_overlayPrevBmp = nullptr;
    g_overlayBits = nullptr;
    g_overlayRc = {};
}

// Makes sure the overlay window exists and has a bitmap of rc's size.
bool OverlayEnsure(const RECT& rc) {
    int w = RectWidth(rc);
    int h = RectHeight(rc);
    if (w <= 0 || h <= 0) {
        return false;
    }

    if (!g_overlay) {
        g_overlay = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
                WS_EX_NOACTIVATE,
            kOverlayClass, L"", WS_POPUP, 0, 0, w, h, nullptr, nullptr,
            ModuleInstance(), nullptr);
        if (!g_overlay) {
            Wh_Log(L"Overlay window not created: %u", GetLastError());
            return false;
        }
    }

    if (!g_overlayDC) {
        g_overlayDC = CreateCompatibleDC(nullptr);
        if (!g_overlayDC) {
            return false;
        }
    }

    if (!g_overlayBmp || w != RectWidth(g_overlayRc) ||
        h != RectHeight(g_overlayRc)) {
        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP bmp = CreateDIBSection(g_overlayDC, &bmi, DIB_RGB_COLORS,
                                       &bits, nullptr, 0);
        if (!bmp) {
            return false;
        }
        HGDIOBJ prev = SelectObject(g_overlayDC, bmp);
        if (g_overlayBmp) {
            DeleteObject(g_overlayBmp);
        } else {
            g_overlayPrevBmp = prev;
        }
        g_overlayBmp = bmp;
        g_overlayBits = (DWORD*)bits;
    }

    g_overlayRc = rc;
    return true;
}

// Pushes the overlay bitmap (or only its dirty part) to the screen, at the
// overlay's position over the list view.
bool OverlayPush(const RECT* dirty) {
    POINT pt = {g_overlayRc.left, g_overlayRc.top};
    ClientToScreen(g_listView, &pt);
    SIZE size = {RectWidth(g_overlayRc), RectHeight(g_overlayRc)};
    POINT src = {0, 0};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

    UPDATELAYEREDWINDOWINFO info{};
    info.cbSize = sizeof(info);
    info.pptDst = &pt;
    info.psize = &size;
    info.hdcSrc = g_overlayDC;
    info.pptSrc = &src;
    info.pblend = &blend;
    info.dwFlags = ULW_ALPHA;
    info.prcDirty = dirty;

    GdiFlush();
    if (UpdateLayeredWindowIndirect(g_overlay, &info)) {
        return true;
    }
    if (dirty) {
        info.prcDirty = nullptr;
        return UpdateLayeredWindowIndirect(g_overlay, &info);
    }
    return false;
}

// Places the overlay right above the desktop window: above the icons and the
// wallpaper, below every other window.
void OverlayShow() {
    HWND root = GetAncestor(g_listView, GA_ROOT);
    HWND above = root ? GetWindow(root, GW_HWNDPREV) : nullptr;
    SetWindowPos(g_overlay, above ? above : HWND_TOP, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                     SWP_SHOWWINDOW);
}

// ---------------------------------------------------------------------------
// Hiding the live icons
// ---------------------------------------------------------------------------

bool DefViewCanHide() {
    if (!g_defView ||
        !(GetWindowLongPtrW(g_defView, GWL_EXSTYLE) & WS_EX_LAYERED)) {
        return false;
    }
    COLORREF key;
    BYTE alpha;
    DWORD flags;
    return GetLayeredWindowAttributes(g_defView, &key, &alpha, &flags);
}

void HideDefView() {
    if (g_defViewHidden || !g_defView) {
        return;
    }
    COLORREF key;
    BYTE alpha;
    DWORD flags;
    if (!GetLayeredWindowAttributes(g_defView, &key, &alpha, &flags)) {
        return;
    }
    g_dvKey = key;
    g_dvAlpha = (flags & LWA_ALPHA) ? alpha : 255;
    g_dvFlags = flags;
    SetLayeredWindowAttributes(g_defView, key, kHiddenAlpha,
                               flags | LWA_ALPHA);
    g_defViewHidden = true;
}

// Explorer may set the DefView's layered attributes itself while refreshing;
// keep it hidden, and remember its new values for when it's shown again.
void KeepDefViewHidden() {
    if (!g_defViewHidden || !g_defView) {
        return;
    }
    COLORREF key;
    BYTE alpha;
    DWORD flags;
    if (GetLayeredWindowAttributes(g_defView, &key, &alpha, &flags) &&
        (!(flags & LWA_ALPHA) || alpha != kHiddenAlpha)) {
        g_dvKey = key;
        g_dvAlpha = (flags & LWA_ALPHA) ? alpha : 255;
        g_dvFlags = flags;
        SetLayeredWindowAttributes(g_defView, key, kHiddenAlpha,
                                   flags | LWA_ALPHA);
    }
}

void ShowDefView() {
    if (!g_defViewHidden) {
        return;
    }
    g_defViewHidden = false;
    if (g_defView && IsWindow(g_defView)) {
        SetLayeredWindowAttributes(g_defView, g_dvKey, g_dvAlpha,
                                   g_dvFlags ? g_dvFlags : LWA_ALPHA);
    }
}

// ---------------------------------------------------------------------------
// Refresh handling
// ---------------------------------------------------------------------------

void FreeBuffers() {
    g_old = {};
    g_new = {};
    g_haveNew = false;
    std::vector<DWORD>().swap(g_from);
    std::vector<DWORD>().swap(g_to);
}

// Shows the live icons again and removes the overlay.
void Finish(const wchar_t* why) {
    if (g_phase == Phase::None) {
        return;
    }
    if (g_listView) {
        KillTimer(g_listView, kTimerId);
    }
    g_phase = Phase::None;

    Wh_Log(L"Finished after %u ms: %s", GetTickCount() - g_holdStart, why);

    // Explorer's reload has passed: stop watching, so later repaints show at
    // once.
    if (g_reloadHold && g_holdSawRedraw && g_watchUntil) {
        g_watchUntil = 0;
        Wh_Log(L"Icon reload done");
    }
    g_reloadHold = false;
    g_holdSawRedraw = false;
    g_inputInHold = false;

    // Right after a composition, so both changes land in the same frame. The
    // live icons first: the overlay matches them, so a frame with both shows
    // the same icons, while a frame with neither would flash.
    DwmFlush();
    ShowDefView();
    OverlayDestroy();
    FreeBuffers();
}

void EnterHold() {
    g_phase = Phase::Hold;
    g_holdStart = GetTickCount();
    g_lastActivity = g_holdStart;
    g_sawActivity = false;
    g_haveNew = false;
    g_reloadHold = false;
    g_holdSawRedraw = false;
    g_inputInHold = false;
    g_lastCount = (int)SendMessageW(g_listView, LVM_GETITEMCOUNT, 0, 0);
    g_expectCount = g_lastCount;
    g_holdOrigin = {};
    ClientToScreen(g_listView, &g_holdOrigin);
    SetTimer(g_listView, kTimerId, kHoldTickMs, nullptr);
}

void NoteActivity() {
    if (g_phase == Phase::Hold || g_phase == Phase::Settle) {
        g_sawActivity = true;
        g_lastActivity = GetTickCount();
        g_phase = Phase::Hold;
    }
}

void StartHold(const wchar_t* reason, Trigger trigger) {
    if (!g_listView || !g_defView || g_unloading) {
        return;
    }
    bool reload = trigger == Trigger::Reload;

    if (g_phase == Phase::Hold || g_phase == Phase::Settle) {
        // Another refresh while waiting for the first: keep waiting.
        Wh_Log(L"Again while holding: %s", reason);
        NoteActivity();
        g_reloadHold |= reload;
        return;
    }

    if (g_phase == Phase::Fade) {
        // Restart from what is on screen now.
        Wh_Log(L"Again while fading: %s", reason);
        bool wasReload = g_reloadHold;
        g_old.rc = g_overlayRc;
        g_old.px.assign(g_overlayBits,
                        g_overlayBits + (size_t)RectWidth(g_overlayRc) *
                                            RectHeight(g_overlayRc));
        EnterHold();
        g_reloadHold = wasReload || reload;
        return;
    }

    // Icons hidden (or being destroyed), or no layered icon layer on this
    // Windows build.
    if (!IsWindowVisible(g_listView) || !DefViewCanHide()) {
        Wh_Log(L"Not holding (%s): no visible layered icon layer", reason);
        return;
    }

    DWORD start = GetTickCount();
    RECT rc = IconsBounds(g_listView);
    RECT client;
    RECT known;
    GetClientRect(g_listView, &client);
    if (IntersectRect(&known, &g_iconArea, &client)) {
        UnionRect(&rc, &rc, &known);
    }
    // Pending paints are let in only for a refresh request. While redraw is
    // off they don't reach the screen anyway, so what's shown is still right.
    bool flush = trigger == Trigger::Refresh && !g_lvRedrawOff;
    if (IsRectEmpty(&rc) || !Capture(g_listView, rc, g_old, flush)) {
        Wh_Log(L"Not holding (%s): no usable capture", reason);
        g_old = {};
        return;
    }
    if (!OverlayEnsure(rc)) {
        OverlayDestroy();
        g_old = {};
        return;
    }
    std::copy(g_old.px.begin(), g_old.px.end(), g_overlayBits);
    if (!OverlayPush(nullptr)) {
        Wh_Log(L"Overlay update failed: %u", GetLastError());
        OverlayDestroy();
        g_old = {};
        return;
    }

    // Overlay first, then hide the live icons, right after a composition so
    // both land in the same frame.
    DwmFlush();
    OverlayShow();
    HideDefView();
    EnterHold();
    g_reloadHold = reload;

    Wh_Log(L"Holding: %s (%dx%d at %d,%d, capture took %u ms)", reason,
           RectWidth(rc), RectHeight(rc), rc.left, rc.top,
           GetTickCount() - start);
}

DWORD Lerp(DWORD a, DWORD b, int k) {
    DWORD rb = (((a & 0x00FF00FF) * (256 - k) + (b & 0x00FF00FF) * k) >> 8) &
               0x00FF00FF;
    DWORD ag = (((a >> 8) & 0x00FF00FF) * (256 - k) +
                ((b >> 8) & 0x00FF00FF) * k) &
               0xFF00FF00;
    return rb | ag;
}

void BeginFade(DWORD now) {
    const RECT& u = g_new.rc;
    int w = RectWidth(u);
    int h = RectHeight(u);

    // The old icons, placed in the (possibly larger) new area.
    g_from.assign((size_t)w * h, 0);
    int ow = RectWidth(g_old.rc);
    int dx = g_old.rc.left - u.left;
    int dy = g_old.rc.top - u.top;
    for (int y = 0; y < RectHeight(g_old.rc); y++) {
        std::copy_n(&g_old.px[(size_t)y * ow], ow,
                    &g_from[(size_t)(y + dy) * w + dx]);
    }
    g_to = std::move(g_new.px);
    g_haveNew = false;

    RECT d = {w, h, 0, 0};
    for (int y = 0; y < h; y++) {
        const DWORD* f = &g_from[(size_t)y * w];
        const DWORD* t = &g_to[(size_t)y * w];
        for (int x = 0; x < w; x++) {
            if (f[x] != t[x]) {
                d.left = std::min(d.left, (LONG)x);
                d.right = std::max(d.right, (LONG)x + 1);
                d.top = std::min(d.top, (LONG)y);
                d.bottom = std::max(d.bottom, (LONG)y + 1);
            }
        }
    }

    if (IsRectEmpty(&d)) {
        Finish(L"icons unchanged");
        return;
    }

    Wh_Log(L"Fading %dx%d of %dx%d", RectWidth(d), RectHeight(d), w, h);

    if (g_settings.fadeMs <= 0) {
        Finish(L"fade off");
        return;
    }

    // Same picture as now, in the new area.
    if (!OverlayEnsure(u)) {
        Finish(L"overlay resize failed");
        return;
    }
    std::copy(g_from.begin(), g_from.end(), g_overlayBits);
    OverlayPush(nullptr);

    g_diff = d;
    g_phase = Phase::Fade;
    g_fadeStart = now;
    SetTimer(g_listView, kTimerId, kFadeTickMs, nullptr);
}

void FadeStep(DWORD now) {
    DWORD elapsed = now - g_fadeStart;
    if (elapsed >= (DWORD)g_settings.fadeMs) {
        // The live icons match the last frame of the fade.
        int w = RectWidth(g_overlayRc);
        for (int y = g_diff.top; y < g_diff.bottom; y++) {
            std::copy(&g_to[(size_t)y * w + g_diff.left],
                      &g_to[(size_t)y * w + g_diff.right],
                      &g_overlayBits[(size_t)y * w + g_diff.left]);
        }
        OverlayPush(&g_diff);
        Finish(L"faded");
        return;
    }

    float t = (float)elapsed / g_settings.fadeMs;
    t = t * t * (3 - 2 * t);
    int k = std::clamp((int)(t * 256 + 0.5f), 0, 256);

    int w = RectWidth(g_overlayRc);
    for (int y = g_diff.top; y < g_diff.bottom; y++) {
        const DWORD* f = &g_from[(size_t)y * w];
        const DWORD* to = &g_to[(size_t)y * w];
        DWORD* o = &g_overlayBits[(size_t)y * w];
        for (int x = g_diff.left; x < g_diff.right; x++) {
            o[x] = Lerp(f[x], to[x], k);
        }
    }
    OverlayPush(&g_diff);
}

void SettleStep(DWORD now) {
    if (g_lvRedrawOff) {
        return;
    }
    if (g_haveNew && now - g_lastSettleCapture < kSettleIntervalMs) {
        return;
    }
    g_lastSettleCapture = now;

    RECT rc = IconsBounds(g_listView);
    RECT u;
    UnionRect(&u, &rc, &g_old.rc);

    Layer cur;
    if (!Capture(g_listView, u, cur, true)) {
        Finish(L"new icons not capturable");
        return;
    }

    if (g_haveNew && EqualRect(&cur.rc, &g_new.rc) && cur.px == g_new.px) {
        g_iconArea = rc;
        // A display was added or removed and the desktop moved on screen:
        // the snapshot no longer lines up with the new icons.
        POINT origin = {};
        ClientToScreen(g_listView, &origin);
        if (origin.x != g_holdOrigin.x || origin.y != g_holdOrigin.y) {
            Finish(L"desktop moved");
            return;
        }
        BeginFade(now);
        return;
    }
    g_new = std::move(cur);
    g_haveNew = true;
}

void OnTimer() {
    DWORD now = GetTickCount();

    if (g_phase == Phase::None) {
        KillTimer(g_listView, kTimerId);
        return;
    }

    KeepDefViewHidden();

    if (g_phase == Phase::Fade) {
        FadeStep(now);
        return;
    }

    // Catch changes made through the IListView interface, which do not pass
    // through the window procedure.
    int count = (int)SendMessageW(g_listView, LVM_GETITEMCOUNT, 0, 0);
    if (count != g_lastCount) {
        g_lastCount = count;
        NoteActivity();
    }

    DWORD elapsed = now - g_holdStart;
    if (elapsed >= (DWORD)g_settings.maxHoldMs) {
        Finish(L"maximum hold");
        return;
    }

    if (g_phase == Phase::Hold) {
        // Don't capture an empty list while Explorer is still enumerating.
        bool refilled = g_expectCount <= 0 || g_lastCount > 0;
        bool ready;
        if (g_inputInHold) {
            // The user clicked or typed: show it as soon as it's stable.
            ready = !g_lvRedrawOff && refilled;
        } else if (!g_sawActivity) {
            ready = elapsed >= (DWORD)g_settings.startTimeoutMs;
        } else {
            DWORD quiet = (DWORD)g_settings.quietMs;
            if (g_reloadHold) {
                quiet = std::max(quiet, kReloadQuietMs);
            }
            ready = !g_lvRedrawOff && refilled &&
                    now - g_lastActivity >= quiet;
        }
        if (!ready) {
            return;
        }
        g_phase = Phase::Settle;
        g_haveNew = false;
    }

    SettleStep(now);
}

// ---------------------------------------------------------------------------
// Reload watch and user input
// ---------------------------------------------------------------------------

void ArmWatch(const wchar_t* why) {
    g_watchUntil = (GetTickCount() + kReloadWatchMs) | 1;
    if (g_listView) {
        RECT rc = IconsBounds(g_listView);
        UnionRect(&g_iconArea, &g_iconArea, &rc);
    }
    Wh_Log(L"%s: watching for an icon reload", why);
}

bool Watching() {
    return g_watchUntil && (int)(g_watchUntil - GetTickCount()) > 0;
}

bool UserIsInteracting() {
    return g_inMouseButton > 0 || GetCapture() == g_listView ||
           GetTickCount() - g_lastInput < kInputRecentMs;
}

// Right before Explorer repaints most of the icons or stops redrawing: in the
// watch, hold the icons as they are on screen now; in a reload hold, keep
// holding until the repainting stops.
void BeforeReloadRepaint(const wchar_t* what) {
    if (g_phase == Phase::None) {
        if (Watching() && !UserIsInteracting()) {
            StartHold(what, Trigger::Reload);
        }
    } else if (g_reloadHold) {
        if (g_phase == Phase::Fade) {
            StartHold(what, Trigger::Reload);
        } else {
            NoteActivity();
        }
    }
}

// A click, key or wheel turn on the desktop.
void OnUserInput() {
    g_lastInput = GetTickCount();
    if (g_phase == Phase::Hold || g_phase == Phase::Settle) {
        g_inputInHold = true;
    } else if (g_phase == Phase::Fade) {
        // The live icons are the fade's last frame: go there now, so the
        // input shows at once.
        Finish(L"input during the fade");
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

bool IsMouseButtonMessage(UINT uMsg) {
    switch (uMsg) {
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDOWN:
        case WM_RBUTTONDBLCLK:
        case WM_MBUTTONDOWN:
        case WM_MBUTTONDBLCLK:
        case WM_XBUTTONDOWN:
        case WM_XBUTTONDBLCLK:
            return true;
    }
    return false;
}

bool IsUserInputMessage(UINT uMsg) {
    if (IsMouseButtonMessage(uMsg)) {
        return true;
    }
    switch (uMsg) {
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
        case WM_CHAR:
            return true;
    }
    return false;
}

void UnregisterNotifications(HWND lv) {
    if (lv && IsWindow(lv)) {
        WTSUnRegisterSessionNotification(lv);
    }
    if (g_shellNotifyId) {
        SHChangeNotifyDeregister(g_shellNotifyId);
        g_shellNotifyId = 0;
    }
    if (g_displayNotify) {
        UnregisterPowerSettingNotification(g_displayNotify);
        g_displayNotify = nullptr;
    }
}

void RegisterNotifications(HWND lv, HWND root) {
    // Sign-ins (unlocks).
    if (!WTSRegisterSessionNotification(lv, NOTIFY_FOR_THIS_SESSION)) {
        Wh_Log(L"Session notifications unavailable: %u", GetLastError());
    }

    // File association changes. Not tied to a folder; registered on the
    // desktop (the empty ID list).
    static const USHORT kEmptyIdList = 0;
    SHChangeNotifyEntry entry = {(PCIDLIST_ABSOLUTE)&kEmptyIdList, FALSE};
    g_shellNotifyId = SHChangeNotifyRegister(
        lv, SHCNRF_ShellLevel | SHCNRF_NewDelivery, SHCNE_ASSOCCHANGED,
        g_msgShellChange, 1, &entry);
    if (!g_shellNotifyId) {
        Wh_Log(L"Shell notifications unavailable");
    }

    // The screen turning on.
    if (root) {
        g_displayNotify = RegisterPowerSettingNotification(
            root, &kConsoleDisplayState, DEVICE_NOTIFY_WINDOW_HANDLE);
    }
}

void Detach(HWND hWnd) {
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, SubclassProc);
}

LRESULT RootProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_DISPLAYCHANGE:
            ArmWatch(L"Display changed");
            break;

        case WM_DPICHANGED:
            ArmWatch(L"DPI changed");
            break;

        case WM_POWERBROADCAST:
            if (wParam == PBT_APMRESUMEAUTOMATIC ||
                wParam == PBT_APMRESUMESUSPEND) {
                ArmWatch(L"Woke up");
            } else if (wParam == PBT_POWERSETTINGCHANGE && lParam) {
                auto* s = (const POWERBROADCAST_SETTING*)lParam;
                if (IsEqualGUID(s->PowerSetting, kConsoleDisplayState) &&
                    s->DataLength >= sizeof(DWORD)) {
                    DWORD state = *(const DWORD*)s->Data;
                    if (state == 1 && g_displayState == 0) {
                        ArmWatch(L"Screen turned on");
                    }
                    g_displayState = state;
                }
            }
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK SubclassProc(HWND hWnd,
                              UINT uMsg,
                              WPARAM wParam,
                              LPARAM lParam,
                              DWORD_PTR dwRefData) {
    Role role = (Role)dwRefData;

    if (uMsg == WM_NCDESTROY) {
        if (role == ROLE_LISTVIEW) {
            WTSUnRegisterSessionNotification(hWnd);
            if (hWnd == g_listView) {
                if (g_shellNotifyId) {
                    SHChangeNotifyDeregister(g_shellNotifyId);
                    g_shellNotifyId = 0;
                }
                Finish(L"list view destroyed");
                g_listView = nullptr;
            }
        } else if (role == ROLE_DEFVIEW && hWnd == g_defView) {
            g_defViewHidden = false;
            g_defView = nullptr;
        } else if (role == ROLE_ROOT && hWnd == g_root) {
            if (g_displayNotify) {
                UnregisterPowerSettingNotification(g_displayNotify);
                g_displayNotify = nullptr;
            }
            g_root = nullptr;
        }
        Detach(hWnd);
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (role == ROLE_ROOT) {
        return RootProc(hWnd, uMsg, wParam, lParam);
    }

    if (g_msgEndHold && uMsg == g_msgEndHold) {
        Finish(L"mod unloading");
        return 0;
    }

    if (role == ROLE_DEFVIEW) {
        if (uMsg == WM_COMMAND) {
            WORD id = LOWORD(wParam);
            if (id == kCmdRefreshView || id == kCmdRefreshFrame) {
                StartHold(L"Refresh command", Trigger::Refresh);
            }
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    // While redraw is off, Explorer may be emptying the list through
    // IListView: keep the lowest item count seen.
    if (g_lvRedrawOff && uMsg != LVM_GETITEMCOUNT) {
        g_redrawOffMinCount =
            std::min(g_redrawOffMinCount,
                     (int)SendMessageW(hWnd, LVM_GETITEMCOUNT, 0, 0));
    }

    if (g_msgShellChange && uMsg == g_msgShellChange) {
        PIDLIST_ABSOLUTE* pidls = nullptr;
        LONG event = 0;
        if (HANDLE lock = SHChangeNotification_Lock((HANDLE)wParam,
                                                    (DWORD)lParam, &pidls,
                                                    &event)) {
            SHChangeNotification_Unlock(lock);
        }
        if (event & SHCNE_ASSOCCHANGED) {
            ArmWatch(L"File associations changed");
        }
        return 0;
    }

    if (IsUserInputMessage(uMsg)) {
        if (uMsg == WM_KEYDOWN && wParam == VK_F5) {
            StartHold(L"F5", Trigger::Refresh);
            return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }
        OnUserInput();
        if (!IsMouseButtonMessage(uMsg)) {
            return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }
        // Dragging icons or a selection rectangle happens in here.
        g_inMouseButton++;
        LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        g_inMouseButton--;
        return result;
    }

    switch (uMsg) {
        case WM_TIMER:
            if (wParam == kTimerId) {
                OnTimer();
                return 0;
            }
            break;

        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_UNLOCK || wParam == WTS_SESSION_LOGON ||
                wParam == WTS_CONSOLE_CONNECT ||
                wParam == WTS_REMOTE_CONNECT) {
                ArmWatch(L"Signed in");
            }
            break;

        case WM_PAINT:
            if (!g_capturing && (g_phase != Phase::None || Watching())) {
                // Starting a hold takes a repaint of most of the icons; in a
                // hold, Explorer repainting several of them means it's still
                // drawing them.
                int count = 0;
                int icons = IconsToRepaint(hWnd, count);
                if (g_phase == Phase::None) {
                    if (count > 0 &&
                        icons >= std::max(std::min(3, count),
                                          (count + 1) / 2)) {
                        BeforeReloadRepaint(L"Repaint while watching");
                    }
                } else if (icons >= std::min(3, count)) {
                    if (g_reloadHold) {
                        BeforeReloadRepaint(L"Repaint while watching");
                    } else {
                        NoteActivity();
                    }
                }
            }
            break;

        case WM_SETREDRAW:
            if (!wParam) {
                if (!g_lvRedrawOff) {
                    g_redrawOffCount =
                        (int)SendMessageW(hWnd, LVM_GETITEMCOUNT, 0, 0);
                    g_redrawOffMinCount = g_redrawOffCount;
                }
                BeforeReloadRepaint(L"Redraw off while watching");
                if (g_phase != Phase::None) {
                    g_holdSawRedraw = true;
                }
            } else if (g_lvRedrawOff &&
                       g_redrawOffMinCount < g_redrawOffCount &&
                       !UserIsInteracting()) {
                // The list shrank while redraw was off, and the screen still
                // shows the old icons: hold before the first repaint.
                StartHold(L"Icon list rebuilt", Trigger::Rebuilt);
            }
            g_lvRedrawOff = !wParam;
            NoteActivity();
            break;

        case LVM_DELETEALLITEMS:
            StartHold(L"LVM_DELETEALLITEMS", Trigger::Rebuilt);
            NoteActivity();
            break;

        default:
            if (g_phase != Phase::None && IsListViewActivityMessage(uMsg)) {
                NoteActivity();
            }
            break;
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
    // The top-level window gets the display and power messages. Only used if
    // it runs on the same thread as the icons, like all of this mod's state.
    HWND root = GetAncestor(dv, GA_ROOT);
    if (root == dv || GetWindowThreadProcessId(root, nullptr) !=
                          GetWindowThreadProcessId(lv, nullptr)) {
        root = nullptr;
    }

    // Decide and swap the globals under the lock, but subclass after
    // releasing it: subclassing from the init thread sends a message to the
    // desktop thread, which may be waiting on this lock.
    AcquireSRWLockExclusive(&g_attachLock);

    if (g_unloading || lv == g_listView || (onlyIfNone && g_listView)) {
        ReleaseSRWLockExclusive(&g_attachLock);
        return;
    }

    // A refresh in progress on the old list view would otherwise never end:
    // its timer stays on a window we no longer handle. One can only be in
    // progress if a list view is attached, which onlyIfNone callers never
    // replace, so this only runs on the desktop thread, which owns the timer.
    Finish(L"list view replaced");

    HWND oldLv = g_listView;
    HWND oldDv = g_defView;
    HWND oldRoot = g_root;

    g_listView = lv;
    g_defView = dv;
    g_root = root;
    g_lvRedrawOff = false;

    ReleaseSRWLockExclusive(&g_attachLock);

    // Drop any old windows we were attached to.
    UnregisterNotifications(oldLv);
    if (oldLv && IsWindow(oldLv)) {
        Detach(oldLv);
    }
    if (oldDv && oldDv != dv && IsWindow(oldDv)) {
        Detach(oldDv);
    }
    if (oldRoot && oldRoot != root && IsWindow(oldRoot)) {
        Detach(oldRoot);
    }

    WindhawkUtils::SetWindowSubclassFromAnyThread(dv, SubclassProc,
                                                  ROLE_DEFVIEW);
    WindhawkUtils::SetWindowSubclassFromAnyThread(lv, SubclassProc,
                                                  ROLE_LISTVIEW);
    if (root) {
        WindhawkUtils::SetWindowSubclassFromAnyThread(root, SubclassProc,
                                                      ROLE_ROOT);
    }

    RegisterNotifications(lv, root);

    Wh_Log(L"Attached to desktop: lv=%p defview=%p root=%p", lv, dv, root);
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
    g_settings.fadeMs = std::clamp(Wh_GetIntSetting(L"fadeMs"), 0, 5000);
    g_settings.quietMs = std::clamp(Wh_GetIntSetting(L"quietMs"), 1, 5000);
    g_settings.startTimeoutMs =
        std::clamp(Wh_GetIntSetting(L"startTimeoutMs"), 50, 10000);
    g_settings.maxHoldMs =
        std::clamp(Wh_GetIntSetting(L"maxHoldMs"), 200, 10000);
}

BOOL Wh_ModInit() {
    LoadSettings();

    g_msgEndHold =
        RegisterWindowMessageW(L"Windhawk_DesktopRefreshNoFlash_EndHold");
    g_msgShellChange =
        RegisterWindowMessageW(L"Windhawk_DesktopRefreshNoFlash_ShellChange");

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = ModuleInstance();
    wc.lpszClassName = kOverlayClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"Overlay class not registered: %u", GetLastError());
        return FALSE;
    }

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);

    return TRUE;
}

void Wh_ModAfterInit() {
    HWND lv = FindDesktopListView();
    if (lv) {
        AttachToDesktop(lv, true);
    } else {
        Wh_Log(L"Desktop not found yet, waiting for it to be created");
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
}

void Wh_ModUninit() {
    // End any refresh in progress on the desktop thread (it owns the timer
    // and the overlay), then detach.
    if (g_listView && IsWindow(g_listView)) {
        SendMessageW(g_listView, g_msgEndHold, 0, 0);
    }
    UnregisterNotifications(g_listView);
    if (g_listView && IsWindow(g_listView)) {
        Detach(g_listView);
    }
    if (g_defView && IsWindow(g_defView)) {
        Detach(g_defView);
    }
    if (g_root && IsWindow(g_root)) {
        Detach(g_root);
    }
    UnregisterClassW(kOverlayClass, ModuleInstance());
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
