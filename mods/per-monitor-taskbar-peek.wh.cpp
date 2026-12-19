// ==WindhawkMod==
// @id              per-monitor-taskbar-peek
// @name            Per-monitor taskbar Peek
// @description     Hovering a taskbar thumbnail only peeks on the monitor the window is on; other monitors stay untouched
// @version         1.0
// @author          jon-liss
// @github          https://github.com/jon-liss
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Per-monitor taskbar Peek

When you hover a taskbar thumbnail, Windows "peeks" at that window by hiding
every other window on **all** monitors. With several monitors, that blanks out
screens you weren't even looking at.

This mod limits the peek to the monitor the hovered window is on. That monitor
shows the desktop with the window at its real position and size; every other
monitor stays exactly as it was.

## Settings

- **Transition**: fade, fade + zoom (the window grows into place), or instant.
- **Fade-in / fade-out duration** in milliseconds.
- **Easing**: the speed curve of the fade.
- **Delay before showing**: extra wait before the peek appears, so brushing
  past thumbnails doesn't flash it.
- **Background**: live desktop (wallpaper and icons), wallpaper only, or black.

Transitions are instant when Windows' "Animation effects" setting is off.

## Notes

- Every peek of a window that Explorer starts is limited to that window's
  monitor. That's mainly hovering taskbar thumbnails, but also includes other
  mods that peek windows the same way. Peeks without a window, such as hovering
  the "Show desktop" button, and windows on other virtual desktops work as
  before.
- The peeked window is a live view: video keeps playing and text keeps updating.
  Like Windows' own Peek, it can't be clicked.
- While you hover the taskbar, the peeked window isn't the active window, so its
  title bar is drawn in the inactive style. This matches Windows' own Peek.
- Always-on-top windows that sit above the taskbar (for example a
  picture-in-picture player) stay visible during the peek.
- A window spanning two monitors only gets the peek on the monitor that holds
  most of it.
- Tested on Windows 11 24H2 and later. On older versions the desktop can be
  split into several windows, and the "Live desktop" background may miss the
  icons or the wallpaper; if so, choose "Wallpaper only".

## How it works

Explorer starts a peek through the undocumented `DwmpActivateLivePreview`
(`dwmapi.dll` ordinal 113). The mod intercepts window peeks and, instead of the
system-wide peek, shows a cover window on just that monitor. The cover draws the
desktop and the hovered window with live DWM thumbnails, and sits below the
taskbar and the thumbnail popup so both stay visible.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- transition: fade
  $name: Transition
  $description: How the peek appears and disappears
  $options:
  - fade: Fade
  - zoom: Fade and zoom
  - none: Instant
- fadeInMs: 150
  $name: Fade-in duration (ms)
- fadeOutMs: 150
  $name: Fade-out duration (ms)
- easing: easeOut
  $name: Easing
  $description: The speed curve of the fade
  $options:
  - easeOut: Ease out (fast start, gentle finish)
  - easeInOut: Ease in and out
  - linear: Linear
- delayMs: 0
  $name: Delay before showing (ms)
  $description: >-
    Extra wait after Windows starts a peek before the cover appears. The peek is
    skipped if you move away sooner.
- background: desktop
  $name: Background
  $description: What covers the rest of the peeked monitor
  $options:
  - desktop: Live desktop (wallpaper and icons)
  - wallpaper: Wallpaper only
  - black: Black
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <atomic>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dwmapi.h>

namespace peek {

enum class Background {
    Desktop,    // live thumbnail of the desktop (Progman): wallpaper + icons
    Wallpaper,  // PaintDesktop() only (static wallpaper, no icons)
    Black,
};

enum class Transition {
    Fade,      // cover fades in/out
    FadeZoom,  // fade, and the window grows from slightly smaller to full size
    None,      // instant
};

enum class Easing { EaseOut, EaseInOut, Linear };

// Transitions are always instant when Windows' "Animation effects" is off.
struct Style {
    Transition transition = Transition::Fade;
    UINT fadeInMs = 150;
    UINT fadeOutMs = 150;
    Easing easing = Easing::EaseOut;
    UINT delayMs = 0;  // wait before the cover appears (cancelled if the peek ends first)
};

struct TargetGeometry {
    RECT windowRect;   // full window rect incl. invisible resize borders
    RECT visibleRect;  // what the user actually sees (DWMWA_EXTENDED_FRAME_BOUNDS)
    HMONITOR monitor;
    RECT monitorRect;
};

// Where the target is (or would be, if minimized) on screen, in physical px.
inline bool GetTargetGeometry(HWND target, TargetGeometry* g) {
    if (!IsWindow(target)) return false;

    if (IsIconic(target)) {
        WINDOWPLACEMENT wp{};
        wp.length = sizeof(wp);
        if (!GetWindowPlacement(target, &wp)) return false;
        RECT rc = wp.rcNormalPosition;
        HMONITOR hm = MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(hm, &mi);
        if (wp.flags & WPF_RESTORETOMAXIMIZED) {
            rc = mi.rcWork;
        } else if (!(GetWindowLongPtrW(target, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)) {
            // rcNormalPosition is in workspace coordinates -> screen.
            OffsetRect(&rc, mi.rcWork.left - mi.rcMonitor.left,
                       mi.rcWork.top - mi.rcMonitor.top);
        }
        g->windowRect = rc;
        g->visibleRect = rc;
    } else {
        if (!GetWindowRect(target, &g->windowRect)) return false;
        if (FAILED(DwmGetWindowAttribute(target, DWMWA_EXTENDED_FRAME_BOUNDS,
                                         &g->visibleRect, sizeof(RECT)))) {
            g->visibleRect = g->windowRect;
        }
    }

    g->monitor = MonitorFromRect(&g->visibleRect, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(g->monitor, &mi)) return false;
    g->monitorRect = mi.rcMonitor;
    return true;
}

// The taskbar window that lives on a given monitor (primary or secondary).
inline HWND FindTaskbarForMonitor(HMONITOR monitor) {
    HWND tb = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (tb && MonitorFromWindow(tb, MONITOR_DEFAULTTONEAREST) == monitor) return tb;
    HWND w = nullptr;
    while ((w = FindWindowExW(nullptr, w, L"Shell_SecondaryTrayWnd", nullptr))) {
        if (MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST) == monitor) return w;
    }
    return nullptr;
}

class Overlay {
public:
    explicit Overlay(Background bg = Background::Desktop, Style style = {})
        : m_bg(bg), m_style(style) {}
    ~Overlay() {
        FinishHide();
        if (m_hwnd) DestroyWindow(m_hwnd);
    }
    Overlay(const Overlay&) = delete;
    Overlay& operator=(const Overlay&) = delete;

    // insertAfter: a window that must stay visible above the overlay (e.g. the
    // taskbar thumbnail flyout). The overlay goes below both it and the taskbar
    // of the target's monitor; with neither, it goes to the top of the topmost band.
    // With Style::delayMs the cover appears after that delay, unless Hide() comes
    // first. Switching targets while already showing is always immediate.
    bool Show(HWND target, HWND insertAfter = nullptr) {
        if (!IsWindow(target) || !EnsureWindow()) return false;
        if (!m_shown && m_style.delayMs > 0) {
            m_pendingTarget = target;
            m_pendingInsertAfter = insertAfter;
            SetTimer(m_hwnd, kDelayTimer, m_style.delayMs, nullptr);
            return true;
        }
        CancelPending();
        return ShowNow(target, insertAfter);
    }

    // Fades out (if enabled), then removes the overlay.
    void Hide() {
        CancelPending();
        if (!m_shown || m_hiding) return;
        m_hiding = true;
        StartFade(false);
    }

    bool IsShown() const { return (m_shown && !m_hiding) || m_pendingTarget; }
    bool IsVisible() const { return m_shown; }  // true while fading out too
    HWND Target() const { return m_target; }
    HWND Window() const { return m_hwnd; }
    HMONITOR Monitor() const { return m_monitor; }
    void SetBackground(Background bg) { m_bg = bg; }  // applies on next Show()
    void SetStyle(const Style& s) { m_style = s; }    // takes effect immediately

    // The module this code lives in. The window class must belong to it so it
    // can be unregistered before the module unloads.
    static HINSTANCE ThisModule() {
        HMODULE h = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&Overlay::WndProc), &h);
        return h;
    }
    // Call once before creating any Overlay. Fails if the class already exists
    // (e.g. a stale registration whose window procedure may no longer be valid),
    // in which case no Overlay may be used.
    static bool RegisterWindowClass() {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = WndProc;
        wc.hInstance = ThisModule();
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kClassName;
        return RegisterClassExW(&wc) != 0;
    }
    // Call after every Overlay is destroyed.
    static void UnregisterWindowClass() { UnregisterClassW(kClassName, ThisModule()); }

private:
    static constexpr UINT_PTR kSyncTimer = 1;
    static constexpr UINT_PTR kFadeTimer = 2;
    static constexpr UINT_PTR kDelayTimer = 3;
    static constexpr double kZoomFrom = 0.96;  // FadeZoom starting scale
    static constexpr const wchar_t* kClassName = L"PerMonitorPeekOverlay";

    void CancelPending() {
        if (m_hwnd) KillTimer(m_hwnd, kDelayTimer);
        m_pendingTarget = nullptr;
        m_pendingInsertAfter = nullptr;
    }

    bool ShowNow(HWND target, HWND insertAfter) {
        if (!IsWindow(target)) return false;
        // While we're showing, Explorer reports our own overlay as the window to
        // keep in front; keep the previous choice in that case.
        if (insertAfter == m_hwnd) insertAfter = m_insertAfter;
        m_hiding = false;  // a new peek cancels a fade-out in progress

        // Moving between thumbnails: keep the desktop thumbnail, swap only the
        // target so the background doesn't flicker.
        const bool keepDesktop = m_shown && m_desktopThumb;
        if (m_targetThumb) DwmUnregisterThumbnail(m_targetThumb);
        m_targetThumb = nullptr;
        if (!keepDesktop && m_desktopThumb) {
            DwmUnregisterThumbnail(m_desktopThumb);
            m_desktopThumb = nullptr;
        }
        m_target = target;
        m_insertAfter = insertAfter;

        // Registration order = draw order: desktop first, target on top.
        if (!keepDesktop && m_bg == Background::Desktop) {
            if (HWND progman = FindWindowW(L"Progman", nullptr)) {
                if (FAILED(DwmRegisterThumbnail(m_hwnd, progman, &m_desktopThumb)))
                    m_desktopThumb = nullptr;
            }
        }
        if (FAILED(DwmRegisterThumbnail(m_hwnd, target, &m_targetThumb))) {
            m_targetThumb = nullptr;
            FinishHide();
            return false;
        }

        m_monitor = nullptr;  // force reposition
        m_shown = true;
        if (!Sync()) return false;
        SetTimer(m_hwnd, kSyncTimer, 100, nullptr);  // follow moves/resizes
        if (m_alpha < 255) StartFade(true);
        return true;
    }

    // Whichever of a / b sits lower in z-order (so the overlay goes under both).
    static HWND LowerOf(HWND a, HWND b) {
        if (!a) return b;
        if (!b || a == b) return a;
        for (HWND w = GetWindow(a, GW_HWNDNEXT); w; w = GetWindow(w, GW_HWNDNEXT))
            if (w == b) return b;
        return a;
    }

    bool EnsureWindow() {
        if (m_hwnd) return true;
        // The class is registered by RegisterWindowClass(). Layered + transparent
        // makes the cover click-through (e.g. clicks during the fade-out reach
        // the window underneath).
        m_hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                                     WS_EX_LAYERED | WS_EX_TRANSPARENT,
                                 kClassName, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                 ThisModule(), this);
        if (!m_hwnd) return false;
        SetAlpha(0);
        // A window covering a whole monitor counts as a "rude" full-screen app,
        // and Explorer then drops that monitor's taskbar below it. Opt out.
        SetPropW(m_hwnd, L"NonRudeHWND", HANDLE(TRUE));
        // No DWM show/hide animation; we do our own fade.
        BOOL disable = TRUE;
        DwmSetWindowAttribute(m_hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &disable,
                              sizeof(disable));
        return true;
    }

    void UnregisterThumbnails() {
        if (m_targetThumb) DwmUnregisterThumbnail(m_targetThumb);
        if (m_desktopThumb) DwmUnregisterThumbnail(m_desktopThumb);
        m_targetThumb = m_desktopThumb = nullptr;
    }

    // ---- fade ----

    void SetAlpha(BYTE a) {
        m_alpha = a;
        SetLayeredWindowAttributes(m_hwnd, 0, a, LWA_ALPHA);
        if (m_style.transition == Transition::FadeZoom && m_targetThumb &&
            !IsRectEmpty(&m_baseDest)) {
            DWM_THUMBNAIL_PROPERTIES p{};
            p.dwFlags = DWM_TNP_RECTDESTINATION;
            p.rcDestination = ZoomedDest();
            DwmUpdateThumbnailProperties(m_targetThumb, &p);
        }
    }

    // Target rect for the current point of the transition (FadeZoom scales it
    // around its center along with the fade).
    RECT ZoomedDest() const {
        if (m_style.transition != Transition::FadeZoom || m_alpha == 255) return m_baseDest;
        const double s = kZoomFrom + (1.0 - kZoomFrom) * m_alpha / 255.0;
        const double cx = (m_baseDest.left + m_baseDest.right) / 2.0;
        const double cy = (m_baseDest.top + m_baseDest.bottom) / 2.0;
        const double hw = (m_baseDest.right - m_baseDest.left) * s / 2.0;
        const double hh = (m_baseDest.bottom - m_baseDest.top) * s / 2.0;
        return {LONG(cx - hw + 0.5), LONG(cy - hh + 0.5), LONG(cx + hw + 0.5),
                LONG(cy + hh + 0.5)};
    }

    UINT FadeMs(bool in) const {
        if (m_style.transition == Transition::None) return 0;
        BOOL animations = TRUE;
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0);
        return animations ? (in ? m_style.fadeInMs : m_style.fadeOutMs) : 0;
    }

    double Ease(double t) const {
        switch (m_style.easing) {
            case Easing::Linear:
                return t;
            case Easing::EaseInOut:
                return t < 0.5 ? 4 * t * t * t : 1 - (2 - 2 * t) * (2 - 2 * t) * (2 - 2 * t) / 2;
            case Easing::EaseOut:
            default:
                return 1 - (1 - t) * (1 - t) * (1 - t);
        }
    }

    void StartFade(bool in) {
        const BYTE to = in ? 255 : 0;
        const UINT ms = FadeMs(in);
        if (!m_hwnd || ms == 0 || m_alpha == to) {
            KillTimer(m_hwnd, kFadeTimer);
            if (m_hwnd) SetAlpha(to);
            if (!in) FinishHide();
            return;
        }
        m_fadeFrom = m_alpha;
        m_fadeTo = to;
        // Partial fades (e.g. reversing halfway) take proportionally less time.
        m_fadeDuration = ms * (m_fadeFrom > to ? m_fadeFrom - to : to - m_fadeFrom) / 255;
        if (m_fadeDuration == 0) m_fadeDuration = 1;
        m_fadeStart = GetTickCount64();
        SetTimer(m_hwnd, kFadeTimer, 8, nullptr);
    }

    void FadeStep() {
        double t = double(GetTickCount64() - m_fadeStart) / m_fadeDuration;
        if (t >= 1.0) {
            KillTimer(m_hwnd, kFadeTimer);
            SetAlpha(m_fadeTo);
            if (m_fadeTo == 0) FinishHide();
            return;
        }
        SetAlpha(BYTE(m_fadeFrom + (int(m_fadeTo) - int(m_fadeFrom)) * Ease(t) + 0.5));
    }

    // Immediately removes the overlay (end of fade-out, errors, destruction).
    void FinishHide() {
        if (m_hwnd) {
            KillTimer(m_hwnd, kSyncTimer);
            KillTimer(m_hwnd, kFadeTimer);
            ShowWindow(m_hwnd, SW_HIDE);
            SetAlpha(0);
        }
        UnregisterThumbnails();
        m_shown = false;
        m_hiding = false;
        m_target = nullptr;
        m_monitor = nullptr;
        SetRectEmpty(&m_baseDest);
        CancelPending();
    }

    // ---- layout ----

    // Position overlay + thumbnails to match the target's current geometry.
    bool Sync() {
        if (!m_shown) return false;
        TargetGeometry g;
        if (!GetTargetGeometry(m_target, &g)) {
            FinishHide();  // target went away
            return false;
        }
        const RECT& mon = g.monitorRect;
        const int monW = mon.right - mon.left, monH = mon.bottom - mon.top;

        if (g.monitor != m_monitor || !EqualRect(&mon, &m_monitorRect)) {
            m_monitor = g.monitor;
            m_monitorRect = mon;
            HWND insertAfter =
                (m_insertAfter != m_hwnd && IsWindow(m_insertAfter)) ? m_insertAfter : nullptr;
            HWND after = LowerOf(insertAfter, FindTaskbarForMonitor(g.monitor));
            if (!after) after = HWND_TOPMOST;
            SetWindowPos(m_hwnd, after, mon.left, mon.top, monW, monH,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
            InvalidateRect(m_hwnd, nullptr, TRUE);
        }

        if (m_desktopThumb) {
            RECT pm{};
            HWND progman = FindWindowW(L"Progman", nullptr);
            GetWindowRect(progman, &pm);
            DWM_THUMBNAIL_PROPERTIES p{};
            p.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_RECTSOURCE | DWM_TNP_VISIBLE |
                        DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
            p.rcDestination = {0, 0, monW, monH};
            p.rcSource = mon;
            OffsetRect(&p.rcSource, -pm.left, -pm.top);
            p.fVisible = TRUE;
            p.opacity = 255;
            p.fSourceClientAreaOnly = FALSE;
            DwmUpdateThumbnailProperties(m_desktopThumb, &p);
        }

        // Thumbnail source coordinates are relative to the full window rect
        // (invisible resize borders included), 1 px = 1 px. Crop to the visible
        // frame and draw it unscaled at its real position.
        // Note: DwmQueryThumbnailSourceSize reports the *visible* size, so it
        // must not be used to scale these coordinates.
        const RECT& wr = g.windowRect;
        RECT vr = g.visibleRect;
        SIZE src{};
        if (IsIconic(m_target) && SUCCEEDED(DwmQueryThumbnailSourceSize(m_targetThumb, &src))) {
            // Minimized: we only know the restored rect *with* invisible borders
            // (left/right/bottom); the visible size tells us how much to trim.
            const int dw = (vr.right - vr.left) - src.cx, dh = (vr.bottom - vr.top) - src.cy;
            if (dw > 0 && dh >= 0 && dw <= 32 && dh <= 32) {
                vr.left += dw / 2;
                vr.right = vr.left + src.cx;
                vr.bottom = vr.top + src.cy;
            }
        }

        DWM_THUMBNAIL_PROPERTIES p{};
        p.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_RECTSOURCE | DWM_TNP_VISIBLE |
                    DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
        m_baseDest = vr;
        OffsetRect(&m_baseDest, -mon.left, -mon.top);
        p.rcDestination = ZoomedDest();
        p.rcSource = {vr.left - wr.left, vr.top - wr.top, vr.right - wr.left,
                      vr.bottom - wr.top};
        p.fVisible = TRUE;
        p.opacity = 255;
        p.fSourceClientAreaOnly = FALSE;
        DwmUpdateThumbnailProperties(m_targetThumb, &p);
        return true;
    }

    // ---- painting (everything below the thumbnails) ----

    // Background under the thumbnails: the wallpaper when there is no desktop
    // thumbnail (Wallpaper mode, or Progman unavailable), otherwise black.
    void Paint(HDC hdc, const RECT& rcPaint) {
        if (m_desktopThumb || m_bg == Background::Black || !PaintDesktop(hdc))
            FillRect(hdc, &rcPaint, (HBRUSH)GetStockObject(BLACK_BRUSH));
    }

    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, LONG_PTR(cs->lpCreateParams));
        }
        auto* self = reinterpret_cast<Overlay*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        switch (msg) {
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT: {
                PAINTSTRUCT ps;
                HDC hdc = BeginPaint(hwnd, &ps);
                if (self) self->Paint(hdc, ps.rcPaint);
                EndPaint(hwnd, &ps);
                return 0;
            }
            case WM_TIMER:
                if (self && wp == kSyncTimer) self->Sync();
                if (self && wp == kFadeTimer) self->FadeStep();
                if (self && wp == kDelayTimer) {
                    HWND target = self->m_pendingTarget, after = self->m_pendingInsertAfter;
                    self->CancelPending();
                    self->ShowNow(target, after);
                }
                return 0;
            case WM_DPICHANGED:
                return 0;  // we size ourselves in physical px; ignore suggestion
            case WM_DISPLAYCHANGE:
                if (self && self->m_shown) {
                    self->m_monitor = nullptr;
                    self->Sync();
                }
                return 0;
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

    Background m_bg;
    Style m_style;
    HWND m_hwnd = nullptr;
    HWND m_target = nullptr;
    HWND m_insertAfter = nullptr;
    HTHUMBNAIL m_targetThumb = nullptr;
    HTHUMBNAIL m_desktopThumb = nullptr;
    HMONITOR m_monitor = nullptr;
    RECT m_monitorRect{};
    RECT m_baseDest{};  // target's real rect in overlay coords (before zoom)
    HWND m_pendingTarget = nullptr;  // waiting out Style::delayMs
    HWND m_pendingInsertAfter = nullptr;
    bool m_shown = false;   // visible, including while fading out
    bool m_hiding = false;  // fading out
    BYTE m_alpha = 0;
    BYTE m_fadeFrom = 0, m_fadeTo = 0;
    UINT m_fadeDuration = 1;
    ULONGLONG m_fadeStart = 0;
};

}  // namespace peek

namespace {

// dwmapi.dll ordinal 113. Undocumented; signature as used by Explorer on
// Windows 10/11: (on, window to peek, window to keep in front, type, reserved).
using DwmpActivateLivePreview_t = HRESULT WINAPI(BOOL on, HWND peekWindow, HWND keepInFront,
                                                 UINT type, UINT_PTR reserved);
DwmpActivateLivePreview_t* DwmpActivateLivePreview_Original;

constexpr UINT WM_APP_SHOW = WM_APP + 1;  // wParam = target, lParam = keepInFront
constexpr UINT WM_APP_HIDE = WM_APP + 2;
constexpr UINT WM_APP_SETTINGS = WM_APP + 3;  // re-read settings (on overlay thread)
constexpr UINT WM_APP_QUIT = WM_APP + 4;
constexpr const wchar_t* kControlClass = L"PerMonitorPeekControl";

HANDLE g_thread;
HANDLE g_ready;
std::atomic<HWND> g_control{nullptr};
std::atomic<bool> g_passedThrough{false};  // a system (non-redirected) peek is active

UINT ClampMs(int v) { return UINT(v < 0 ? 0 : v > 5000 ? 5000 : v); }

peek::Background ReadBackgroundSetting() {
    auto v = WindhawkUtils::StringSetting::make(L"background");
    if (!wcscmp(v, L"wallpaper")) return peek::Background::Wallpaper;
    if (!wcscmp(v, L"black")) return peek::Background::Black;
    return peek::Background::Desktop;
}

peek::Style ReadStyleSettings() {
    peek::Style s;

    auto transition = WindhawkUtils::StringSetting::make(L"transition");
    if (!wcscmp(transition, L"zoom")) s.transition = peek::Transition::FadeZoom;
    else if (!wcscmp(transition, L"none")) s.transition = peek::Transition::None;
    else s.transition = peek::Transition::Fade;

    auto easing = WindhawkUtils::StringSetting::make(L"easing");
    if (!wcscmp(easing, L"linear")) s.easing = peek::Easing::Linear;
    else if (!wcscmp(easing, L"easeInOut")) s.easing = peek::Easing::EaseInOut;
    else s.easing = peek::Easing::EaseOut;

    s.fadeInMs = ClampMs(Wh_GetIntSetting(L"fadeInMs"));
    s.fadeOutMs = ClampMs(Wh_GetIntSetting(L"fadeOutMs"));
    s.delayMs = ClampMs(Wh_GetIntSetting(L"delayMs"));
    return s;
}

// Window peeks we handle ourselves; anything else goes to DWM as usual.
bool ShouldRedirect(HWND w) {
    if (!w || !IsWindow(w) || GetAncestor(w, GA_ROOT) != w) return false;
    wchar_t cls[64] = {};
    GetClassNameW(w, cls, 64);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
        !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd"))
        return false;
    DWORD cloaked = 0;  // e.g. on another virtual desktop: let Windows handle it
    DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return cloaked == 0;
}

HRESULT WINAPI DwmpActivateLivePreview_Hook(BOOL on, HWND peekWindow, HWND keepInFront,
                                            UINT type, UINT_PTR reserved) {
    Wh_Log(L"on=%d peek=%p keepInFront=%p type=%u", on, peekWindow, keepInFront, type);
    HWND control = g_control.load();

    if (on && control && ShouldRedirect(peekWindow)) {
        // Switching from a system peek to a window peek: end the system one.
        if (g_passedThrough.exchange(false))
            DwmpActivateLivePreview_Original(FALSE, nullptr, nullptr, type, 0);
        PostMessageW(control, WM_APP_SHOW, WPARAM(peekWindow), LPARAM(keepInFront));
        return S_OK;
    }

    if (control) PostMessageW(control, WM_APP_HIDE, 0, 0);
    g_passedThrough = on != FALSE;
    return DwmpActivateLivePreview_Original(on, peekWindow, keepInFront, type, reserved);
}

LRESULT CALLBACK ControlWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    auto* overlay = reinterpret_cast<peek::Overlay*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
        case WM_NCCREATE:
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              LONG_PTR(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams));
            break;
        case WM_APP_SHOW:
            if (overlay && !overlay->Show(HWND(wp), HWND(lp)))
                Wh_Log(L"overlay Show failed for %p", (void*)wp);
            return 0;
        case WM_APP_HIDE:
            if (overlay) overlay->Hide();
            return 0;
        case WM_APP_SETTINGS:
            if (overlay) {
                overlay->SetBackground(ReadBackgroundSetting());
                overlay->SetStyle(ReadStyleSettings());
            }
            return 0;
        case WM_APP_QUIT:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Owns the overlay window: its own thread and message loop, so nothing runs on
// (or can block) Explorer's taskbar thread.
DWORD WINAPI OverlayThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HINSTANCE hinst = peek::Overlay::ThisModule();

    // Register both classes up front and stop if either fails: a class left
    // over from an earlier load could point at code that is no longer loaded.
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ControlWndProc;
    wc.hInstance = hinst;
    wc.lpszClassName = kControlClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed: %u", GetLastError());
        SetEvent(g_ready);  // g_control stays null, so Wh_ModInit returns FALSE
        return 0;
    }
    if (!peek::Overlay::RegisterWindowClass()) {
        Wh_Log(L"RegisterClassExW failed: %u", GetLastError());
        UnregisterClassW(kControlClass, hinst);
        SetEvent(g_ready);
        return 0;
    }

    {
        peek::Overlay overlay{ReadBackgroundSetting(), ReadStyleSettings()};
        HWND control = CreateWindowExW(0, kControlClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                       nullptr, hinst, &overlay);
        g_control = control;
        SetEvent(g_ready);

        if (control) {
            MSG msg;
            while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        g_control = nullptr;
    }  // ~Overlay destroys the overlay window on this thread

    UnregisterClassW(kControlClass, hinst);
    peek::Overlay::UnregisterWindowClass();
    return 0;
}

void StopOverlayThread() {
    if (HWND control = g_control.load()) PostMessageW(control, WM_APP_QUIT, 0, 0);
    if (g_thread) {
        // The thread only handles quick window messages; it must be gone before
        // the mod's code is unloaded.
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"init");
    // Already loaded: the mod imports from dwmapi.dll.
    HMODULE dwmapi = GetModuleHandleW(L"dwmapi.dll");
    auto* target = dwmapi ? reinterpret_cast<DwmpActivateLivePreview_t*>(
                                GetProcAddress(dwmapi, MAKEINTRESOURCEA(113)))
                          : nullptr;
    if (!target) {
        Wh_Log(L"dwmapi ordinal 113 not found");
        return FALSE;
    }

    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = g_ready ? CreateThread(nullptr, 0, OverlayThread, nullptr, 0, nullptr) : nullptr;
    if (g_thread) WaitForSingleObject(g_ready, INFINITE);
    if (!g_control.load()) {
        Wh_Log(L"overlay thread failed to start");
        StopOverlayThread();
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(target, DwmpActivateLivePreview_Hook,
                                        &DwmpActivateLivePreview_Original)) {
        Wh_Log(L"hooking DwmpActivateLivePreview failed");
        StopOverlayThread();
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    if (HWND control = g_control.load()) PostMessageW(control, WM_APP_SETTINGS, 0, 0);
}

void Wh_ModUninit() {
    Wh_Log(L"uninit");
    // Hooks are already removed at this point; shut down the overlay thread.
    StopOverlayThread();
}
