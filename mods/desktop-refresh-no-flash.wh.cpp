// ==WindhawkMod==
// @id              desktop-refresh-no-flash
// @name            Desktop Refresh Without Flash
// @description     Crossfades the desktop icons from the old ones to the refreshed ones when the desktop refreshes (or reloads them after signing in), instead of flashing a blank/white frame
// @version         1.0
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -ldwmapi -lwtsapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Refresh Without Flash

When the desktop refreshes (F5 or right-click > Refresh), Explorer clears the
icon list and fills it again, and for a few frames the icons disappear or the
desktop flashes white.

This mod turns the refresh into a crossfade:

* When the refresh starts, the mod takes a snapshot of the icons only, with
  their transparency, and shows it in place of the live icons. An animated or
  video wallpaper keeps playing behind it.
* Explorer refreshes the icon list out of sight.
* When the new icons are ready and have stopped changing, the snapshot fades
  into them. Icons that didn't change stay exactly as they were; only what
  changed fades.
* The same happens a few seconds after signing in (unlocking the PC), when
  Explorer reloads the icons' images and briefly repaints them half-loaded.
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
- debugLog: false
  $name: Debug logging
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <wtsapi32.h>

#include <algorithm>
#include <vector>

struct {
    int fadeMs;
    int quietMs;
    int startTimeoutMs;
    int maxHoldMs;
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
};

constexpr UINT_PTR kTimerId = 0xD5F1A5;
constexpr UINT kHoldTickMs = 30;
constexpr DWORD kSettleIntervalMs = 50;
constexpr UINT kFadeTickMs = 10;

// Explorer command ids that refresh a shell view.
constexpr WORD kCmdRefreshView = 28931;   // SFVIDM_MISC_REFRESH (0x7103)
constexpr WORD kCmdRefreshFrame = 41504;  // Explorer "Refresh" (0xA220)

constexpr wchar_t kOverlayClass[] = L"Windhawk_DesktopRefreshNoFlash_Overlay";

// Windows we are attached to. Written on attach, used on the desktop thread.
HWND g_listView;
HWND g_defView;

UINT g_msgUnfreeze;
bool g_unloading;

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

Phase g_phase = Phase::None;
DWORD g_holdStart;
DWORD g_lastActivity;
DWORD g_lastSettleCapture;
DWORD g_fadeStart;
bool g_sawActivity;
bool g_lvRedrawOff;
int g_lastCount;
// Item count before the refresh; the hold waits for the list to refill.
int g_expectCount;

// A few seconds after a sign-in (unlock), Explorer reloads the icons' images
// and repaints them half-loaded before the final repaint. For a while after a
// sign-in, the first repaint (or Explorer turning redraw off) starts a hold.
constexpr DWORD kSignInWatchMs = 10000;
constexpr DWORD kSignInQuietMs = 300;
DWORD g_signInUntil;   // End of the watch; 0 when not watching.
bool g_signInHold;     // The current hold was started by the sign-in watch.
bool g_holdSawRedraw;  // Explorer turned redraw off during the current hold.
bool g_capturing;      // Inside Capture(), letting pending paints in.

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
// setting its alpha to 0 while the overlay shows the snapshot.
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
        LOG(L"Capture rejected: copied=%d, %u px, %u clear, %u visible",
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
            GetModuleHandleW(nullptr), nullptr);
        if (!g_overlay) {
            LOG(L"Overlay window not created: %u", GetLastError());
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
    SetLayeredWindowAttributes(g_defView, key, 0, flags | LWA_ALPHA);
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
        (!(flags & LWA_ALPHA) || alpha != 0)) {
        g_dvKey = key;
        g_dvAlpha = (flags & LWA_ALPHA) ? alpha : 255;
        g_dvFlags = flags;
        SetLayeredWindowAttributes(g_defView, key, 0, flags | LWA_ALPHA);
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

    LOG(L"Finished after %u ms: %s", GetTickCount() - g_holdStart, why);

    // Explorer's post sign-in update has passed: stop watching, so later
    // repaints (hover highlights) show at once.
    if (g_signInHold && g_holdSawRedraw && g_signInUntil) {
        g_signInUntil = 0;
        LOG(L"Sign-in update done");
    }
    g_signInHold = false;
    g_holdSawRedraw = false;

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
    g_signInHold = false;
    g_holdSawRedraw = false;
    g_lastCount = (int)SendMessageW(g_listView, LVM_GETITEMCOUNT, 0, 0);
    g_expectCount = g_lastCount;
    SetTimer(g_listView, kTimerId, kHoldTickMs, nullptr);
}

void NoteActivity() {
    if (g_phase == Phase::Hold || g_phase == Phase::Settle) {
        g_sawActivity = true;
        g_lastActivity = GetTickCount();
        g_phase = Phase::Hold;
    }
}

// signIn: started by the sign-in watch, right before a repaint. The capture
// is then taken as it is on screen (no pending paints let in, redraw may be
// off), and the hold waits longer for the list to stop repainting.
void StartHold(const wchar_t* reason, bool signIn = false) {
    if (!g_listView || !g_defView || g_unloading) {
        return;
    }

    if (g_phase == Phase::Hold || g_phase == Phase::Settle) {
        // Another refresh while waiting for the first: keep waiting.
        LOG(L"Refresh again while holding: %s", reason);
        NoteActivity();
        g_signInHold |= signIn;
        return;
    }

    if (g_phase == Phase::Fade) {
        // Restart from what is on screen now.
        LOG(L"Refresh again while fading: %s", reason);
        bool wasSignIn = g_signInHold;
        g_old.rc = g_overlayRc;
        g_old.px.assign(g_overlayBits,
                        g_overlayBits + (size_t)RectWidth(g_overlayRc) *
                                            RectHeight(g_overlayRc));
        EnterHold();
        g_signInHold = wasSignIn || signIn;
        return;
    }

    if ((g_lvRedrawOff && !signIn) || !DefViewCanHide()) {
        LOG(L"Not holding (%s): redraw off=%d", reason, g_lvRedrawOff);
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
    if (IsRectEmpty(&rc) || !Capture(g_listView, rc, g_old, !signIn)) {
        LOG(L"Not holding (%s): no usable capture", reason);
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
        LOG(L"Overlay update failed: %u", GetLastError());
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
    g_signInHold = signIn;

    LOG(L"Holding: %s (%dx%d at %d,%d, capture took %u ms)", reason,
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

    LOG(L"Fading %dx%d of %dx%d", RectWidth(d), RectHeight(d), w, h);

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
        bool ready;
        if (!g_sawActivity) {
            ready = elapsed >= (DWORD)g_settings.startTimeoutMs;
        } else {
            // Don't capture an empty list while Explorer is still enumerating.
            bool refilled = g_expectCount <= 0 || g_lastCount > 0;
            DWORD quiet = (DWORD)g_settings.quietMs;
            if (g_signInHold) {
                quiet = std::max(quiet, kSignInQuietMs);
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
// Subclassing
// ---------------------------------------------------------------------------

bool SignInWatching() {
    return g_signInUntil && (int)(g_signInUntil - GetTickCount()) > 0;
}

// Right before the list view repaints or stops redrawing: in the sign-in
// watch, hold the icons as they are on screen now; in a sign-in hold, keep
// holding until the repainting stops.
void BeforeSignInRepaint(const wchar_t* what) {
    if (g_phase == Phase::None) {
        if (SignInWatching()) {
            StartHold(what, true);
        }
    } else if (g_signInHold) {
        if (g_phase == Phase::Fade) {
            StartHold(what, true);
        } else {
            NoteActivity();
        }
    }
}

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
        if (role == ROLE_LISTVIEW) {
            WTSUnRegisterSessionNotification(hWnd);
        }
        if (role == ROLE_LISTVIEW && hWnd == g_listView) {
            Finish(L"list view destroyed");
            g_listView = nullptr;
        } else if (role == ROLE_DEFVIEW && hWnd == g_defView) {
            g_defViewHidden = false;
            g_defView = nullptr;
        }
        Detach(hWnd);
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (g_msgUnfreeze && uMsg == g_msgUnfreeze) {
        Finish(L"mod unloading");
        return 0;
    }

    if (role == ROLE_DEFVIEW) {

        if (uMsg == WM_COMMAND) {
            WORD id = LOWORD(wParam);
            if (id == kCmdRefreshView || id == kCmdRefreshFrame) {
                StartHold(L"Refresh command");
            }
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    switch (uMsg) {
        case WM_TIMER:
            if (wParam == kTimerId) {
                OnTimer();
                return 0;
            }
            break;

        case WM_KEYDOWN:
            if (wParam == VK_F5) {
                StartHold(L"F5");
            }
            break;

        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_UNLOCK || wParam == WTS_SESSION_LOGON ||
                wParam == WTS_CONSOLE_CONNECT ||
                wParam == WTS_REMOTE_CONNECT) {
                g_signInUntil = (GetTickCount() + kSignInWatchMs) | 1;
                RECT rc = IconsBounds(hWnd);
                UnionRect(&g_iconArea, &g_iconArea, &rc);
                LOG(L"Signed in (%u): watching for the icon reload",
                    (UINT)wParam);
            }
            break;

        case WM_PAINT:
            if (!g_capturing) {
                BeforeSignInRepaint(L"repaint after sign-in");
            }
            break;

        case WM_SETREDRAW:
            if (!wParam) {
                BeforeSignInRepaint(L"redraw off after sign-in");
                if (g_phase != Phase::None) {
                    g_holdSawRedraw = true;
                }
            }
            g_lvRedrawOff = !wParam;
            NoteActivity();
            break;

        case LVM_DELETEALLITEMS:
            StartHold(L"LVM_DELETEALLITEMS");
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

    g_listView = lv;
    g_defView = dv;
    g_lvRedrawOff = false;

    ReleaseSRWLockExclusive(&g_attachLock);

    // Drop any old windows we were attached to.
    if (oldLv && IsWindow(oldLv)) {
        Detach(oldLv);
    }
    if (oldDv && oldDv != dv && IsWindow(oldDv)) {
        Detach(oldDv);
    }

    WindhawkUtils::SetWindowSubclassFromAnyThread(dv, SubclassProc,
                                                  ROLE_DEFVIEW);
    WindhawkUtils::SetWindowSubclassFromAnyThread(lv, SubclassProc,
                                                  ROLE_LISTVIEW);

    // Sign-in (unlock) notifications, for the sign-in watch.
    if (oldLv && IsWindow(oldLv)) {
        WTSUnRegisterSessionNotification(oldLv);
    }
    if (!WTSRegisterSessionNotification(lv, NOTIFY_FOR_THIS_SESSION)) {
        LOG(L"Session notifications unavailable: %u", GetLastError());
    }

    LOG(L"Attached to desktop: lv=%p defview=%p", lv, dv);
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

int SettingOr(const wchar_t* name, int fallback, int lo, int hi) {
    int v = Wh_GetIntSetting(name);
    if (v <= 0) {
        v = fallback;
    }
    return std::clamp(v, lo, hi);
}

void LoadSettings() {
    // 0 is a real value only for the fade; elsewhere it means "not set".
    g_settings.fadeMs = std::clamp(Wh_GetIntSetting(L"fadeMs"), 0, 5000);
    g_settings.quietMs = SettingOr(L"quietMs", 150, 1, 5000);
    g_settings.startTimeoutMs = SettingOr(L"startTimeoutMs", 400, 50, 10000);
    g_settings.maxHoldMs = SettingOr(L"maxHoldMs", 3000, 200, 10000);
    g_settings.debugLog = Wh_GetIntSetting(L"debugLog");
}

BOOL Wh_ModInit() {
    LoadSettings();

    g_msgUnfreeze =
        RegisterWindowMessageW(L"Windhawk_DesktopRefreshNoFlash_Unfreeze");

    // The overlay's window procedure is user32's own DefWindowProcW, so the
    // class keeps working (and stays harmless) after the mod is unloaded.
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = (WNDPROC)GetProcAddress(GetModuleHandleW(L"user32.dll"),
                                             "DefWindowProcW");
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kOverlayClass;
    if (!RegisterClassExW(&wc) &&
        GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"Overlay class not registered: %u", GetLastError());
        return FALSE;
    }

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
    // End any refresh in progress on the desktop thread (it owns the timer
    // and the overlay), then detach.
    bool ended = false;
    if (g_listView && IsWindow(g_listView)) {
        DWORD_PTR result;
        ended = SendMessageTimeoutW(g_listView, g_msgUnfreeze, 0, 0,
                                    SMTO_ABORTIFHUNG, 1000, &result);
        WTSUnRegisterSessionNotification(g_listView);
        Detach(g_listView);
    }
    if (!ended) {
        // Desktop thread unreachable: undo what can be undone from here.
        if (g_defViewHidden && g_defView && IsWindow(g_defView)) {
            SetLayeredWindowAttributes(g_defView, g_dvKey, g_dvAlpha,
                                       g_dvFlags ? g_dvFlags : LWA_ALPHA);
        }
        if (g_overlay) {
            PostMessageW(g_overlay, WM_CLOSE, 0, 0);
        }
    }
    if (g_defView && IsWindow(g_defView)) {
        Detach(g_defView);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
