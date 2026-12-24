// ==WindhawkMod==
// @id              terminal-browser-tabs
// @name            Browser-Like Terminal Tabs
// @description     Drag Windows Terminal's tabs as in a web browser: they slide aside, pull out into a window, and drop into any other window, with what runs in them kept running
// @version         1.0
// @author          Niccc2007
// @github          https://github.com/uukjtisa
// @include         WindowsTerminal.exe
// @architecture    x86-64
// @license         GPL-3.0-only
// @compilerOptions -lruntimeobject -lole32 -loleaut32 -lgdi32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Browser-Like Terminal Tabs

Windows Terminal drags its tabs with the drag and drop made for files: you move a
label, and nothing happens until you let go. This makes them behave as tabs do in
a web browser.

![A tab is moved along the strip, pulled out into a window, and dropped back in](https://raw.githubusercontent.com/uukjtisa/filet-explorer/master/docs/media/terminal-tabs.gif)

* **Slide** a tab along the strip. It stays under the mouse and the others move aside.
* **Pull it out** and it becomes a window, under the mouse from the start.
* **Drop it into another window.** Its tabs make room where yours will land.
* **What runs in the tab keeps running.** The move is done by Terminal's own code.
* A window with **one tab** moves along with that tab, and can be dropped into another.
* **Esc** puts a pulled-out tab back.

## Good to know

* Made and tested on Windows Terminal 1.25 and Windows 11 26H2 (build 26300).
* It uses parts of Terminal that can change with an update. If one of them is
  missing, the mod does nothing and the tabs drag as they always did.
* **Turn it on or off while Terminal is closed** if something important runs in it.
  All Terminal windows are one program, so a crash would close every tab.
* Made for tabs in the title bar, which is how Terminal comes.
* A window that was open before the mod was turned on may need to be reopened.
* While a tab is being carried you see a still picture of it.
* Dragging a single tab doesn't snap its window to the side of the screen. The empty
  part of the title bar still does.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <dwmapi.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <map>
#include <memory>
#include <thread>
#include <vector>

namespace WUX = winrt::Windows::UI::Xaml;
namespace WUXC = WUX::Controls;
using winrt::Windows::Foundation::IInspectable;

// How far before a drag begins, and before a tab leaves its strip.
constexpr double Start = 5, Leave = 22;

std::atomic<bool> g_unloading = false;

template <class T>
T Up(WUX::DependencyObject from) {
    while (from) {
        if (auto t = from.try_as<T>()) return t;
        from = WUX::Media::VisualTreeHelper::GetParent(from);
    }
    return nullptr;
}
template <class T>
T Down(WUX::DependencyObject const& from) {
    int n = WUX::Media::VisualTreeHelper::GetChildrenCount(from);
    for (int i = 0; i < n; i++) {
        auto c = WUX::Media::VisualTreeHelper::GetChild(from, i);
        if (auto t = c.try_as<T>()) return t;
        if (auto t = Down<T>(c)) return t;
    }
    return nullptr;
}

// How deep this thread is in code of ours. Terminal's only lets go at zero: what is
// further up the stack still returns into this mod.
thread_local int g_inside = 0;
struct Inside {
    Inside() { g_inside++; }
    ~Inside() { g_inside--; }
};

// Runs something on the thread of a window, and is back once it has run. False
// when the window is gone.
bool OnThreadOf(HWND window, void (*what)(void*), void* with) {
    struct Job {
        void (*what)(void*);
        void* with;
        bool ran;
    } job{what, with, false};
    static const UINT ask = RegisterWindowMessageW(L"Windhawk_OnThreadOf_" WH_MOD_ID);
    const DWORD thread = GetWindowThreadProcessId(window, nullptr);
    if (!thread || !ask) return false;
    if (thread == GetCurrentThreadId()) {
        what(with);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, [](int code, WPARAM w, LPARAM l) -> LRESULT {
        if (code == HC_ACTION && ((CWPSTRUCT*)l)->message == ask) {
            auto* job = (Job*)((CWPSTRUCT*)l)->lParam;
            job->what(job->with);
            job->ran = true;
        }
        return CallNextHookEx(nullptr, code, w, l);
    }, nullptr, thread);
    if (!hook) return false;
    SendMessageW(window, ask, 0, (LPARAM)&job);
    UnhookWindowsHookEx(hook);
    return job.ran;
}
// The button that drags, also when the two are swapped.
bool ButtonHeld() { return GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) & 0x8000; }

// The strips have a window for messages each. All live on Terminal's one thread.
enum : UINT { Hover = WM_APP + 1, Leaves, Join, Dropped };
constexpr wchar_t StripProp[] = L"TerminalBrowserTabs.Strip", BottomProp[] = L"TerminalBrowserTabs.Bottom", TopClass[] = L"CASCADIA_HOSTING_WINDOW_CLASS";
constexpr int StripTall = 44;
bool IsTerminalWindow(HWND h) {
    WCHAR c[64];
    return h && GetClassNameW(h, c, 64) && !wcscmp(c, TopClass);
}
void Cloak(HWND h, BOOL on) { DwmSetWindowAttribute(h, DWMWA_CLOAK, &on, sizeof on); }

// ---- Terminal's own functions. Its objects are only ever passed on as they
// are. By-value arguments that aren't plain data go by address, and the callee
// releases them, as MSVC does it.
struct Actions { void **first, **last, **end; };  // std::vector<ActionAndArgs>
struct Point12 { float x, y; bool has; };         // std::optional<Point>
constexpr int KindContent = 1  /* BuildStartupKind::Content */;
void(WINAPI* TabByItem)(void* page, void** tab, void* const* item);
void(WINAPI* TabImpl)(void** impl, void* const* tab);
void(WINAPI* BuildActions)(void* impl, Actions* out, int kind);
void(WINAPI* DetachTab)(void* page, void* const* impl);
void(WINAPI* MoveContent)(void* page, Actions* actions, void* const* window, uint32_t index, const Point12* at);
void(WINAPI* AttachContent)(void* page, void** actions, uint32_t index);
void(WINAPI* RemoveTab)(void* page, void* const* tab);
void(WINAPI* TryMoveTab)(void* page, uint32_t from, int32_t to);

// The window of each page. Initialize belongs to one of the page's interfaces,
// so it is given an address a little inside the page.
std::map<void*, HWND> g_tops;
HWND TopOf(void* page) {
    HWND best = nullptr;
    ptrdiff_t least = 2048;
    for (auto& [p, h] : g_tops)
        if (ptrdiff_t d = std::abs((char*)p - (char*)page); d < least && IsWindow(h)) least = d, best = h;
    return best;
}

// What is under the mouse while a tab is out of its strip: a picture of its
// window, or, over any window's strip, of the tab alone. It has a thread to
// itself, so nothing Terminal is busy with can hold it up.
constexpr int Away = -20000;

class Carry {
public:
    HWND own = nullptr, reply = nullptr;
    bool wholeWindow = false;  // The window itself is being moved; the picture is only for strips.
    HBITMAP picture = nullptr;
    SIZE size{};
    RECT tab{};    // In the picture.
    POINT grip{};  // Where the mouse holds the picture.
    std::atomic<LONGLONG> spot{0};  // Where it was let go.

    void Start() { m_thread = std::thread([this] { Run(); }); }
    ~Carry() {
        m_stop = true;
        if (m_thread.joinable()) m_thread.join();
        if (picture) DeleteObject(picture);
    }

private:
    HWND StripAt(POINT c) {
        for (HWND h = GetTopWindow(nullptr); h; h = GetWindow(h, GW_HWNDNEXT)) {
            if (h == m_ghost || (wholeWindow && h == own) || !IsWindowVisible(h) || IsIconic(h)) continue;
            RECT o;
            if (!GetWindowRect(h, &o) || !PtInRect(&o, c) || GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TRANSPARENT) continue;
            int cloaked = 0;
            if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof cloaked)) && cloaked) continue;
            // Only windows of this program: another's can't take the tab.
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            if (pid != GetCurrentProcessId() || !GetPropW(h, StripProp)) return nullptr;
            double k = GetDpiForWindow(h) / 96.0;
            return c.y < o.top + (StripTall + (h == m_dock ? Leave : 0)) * k ? h : nullptr;
        }
        return nullptr;
    }
    void Shape() {
        // Over a strip only the tab is seen; else all, with its shadow.
        SetWindowRgn(m_ghost, m_dock ? CreateRoundRectRgn(M + tab.left, M + tab.top, M + tab.right + 1, M + tab.bottom + 9, 14, 14) : nullptr, FALSE);
        ShowWindow(m_ghost, m_dock || !wholeWindow ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
    // Over a strip, that window already shows what is in the held tab, as if it
    // were in: a picture of it, over all that is under the strip.
    void ShowPage() {
        RECT o;
        if (!GetWindowRect(m_dock, &o)) return;
        const int edge = (int)std::lround(8 * GetDpiForWindow(m_dock) / 96.0), set = (int)(INT_PTR)GetPropW(m_dock, BottomProp), top = set ? set : tab.bottom;
        SIZE s{o.right - o.left - 2 * edge, o.bottom - o.top - top - edge};
        if (s.cx < 1 || s.cy < 1) return;
        HDC screen = GetDC(nullptr), to = CreateCompatibleDC(screen), from = CreateCompatibleDC(screen);
        HBITMAP b = CreateCompatibleBitmap(screen, s.cx, s.cy);
        auto a = SelectObject(to, b), c = SelectObject(from, picture);
        COLORREF paper = GetPixel(from, size.cx / 2, size.cy - edge - 4);
        HBRUSH brush = CreateSolidBrush(paper == CLR_INVALID ? RGB(12, 12, 12) : paper);
        RECT all{0, 0, s.cx, s.cy};
        FillRect(to, &all, brush);
        DeleteObject(brush);
        BitBlt(to, 0, 0, std::min(s.cx, size.cx - 2 * edge), std::min(s.cy, size.cy - tab.bottom - edge), from, edge, tab.bottom, SRCCOPY);
        SelectObject(from, c);
        m_page = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST, L"Static", L"", WS_POPUP, 0, 0, s.cx, s.cy, nullptr, nullptr, nullptr, nullptr);
        if (m_page) {
            POINT at{o.left + edge, o.top + top}, zero{};
            BLENDFUNCTION solid{AC_SRC_OVER, 0, 255, 0};
            UpdateLayeredWindow(m_page, screen, &at, &s, to, &zero, 0, &solid, ULW_ALPHA);
            // Round at the bottom only, as the window is.
            if (!IsZoomed(m_dock)) SetWindowRgn(m_page, CreateRoundRectRgn(0, -20, s.cx + 1, s.cy + 1, 15, 15), FALSE);
            SetWindowPos(m_page, m_ghost, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
        SelectObject(to, a);
        DeleteObject(b);
        DeleteDC(to), DeleteDC(from);
        ReleaseDC(nullptr, screen);
    }
    // The picture with round corners and a soft shadow around it.
    HBITMAP WithShadow(HDC screen) {
        const int w = size.cx + 2 * M, h = size.cy + 2 * M;
        BITMAPINFO info{{sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB}};
        DWORD* px = nullptr;
        HBITMAP b = CreateDIBSection(screen, &info, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
        if (!b) return nullptr;
        HDC to = CreateCompatibleDC(screen), from = CreateCompatibleDC(screen);
        auto a = SelectObject(to, b), c = SelectObject(from, picture);
        BitBlt(to, M, M, size.cx, size.cy, from, 0, 0, SRCCOPY);
        SelectObject(to, a), SelectObject(from, c);
        DeleteDC(to), DeleteDC(from);
        GdiFlush();
        // A window's own edge is a few pixels inside its rectangle.
        const double l = M + 7.5, t = M, r = M + size.cx - 7.5, d = M + size.cy - 7.5, round = 8;
        auto away = [&](double x, double y, double down) {
            double dx = std::max({l + round - x, 0.0, x - r + round}), dy = std::max({t + down + round - y, 0.0, y - d - down + round});
            return std::hypot(dx, dy) - round;
        };
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                DWORD& v = px[y * w + x];
                if (x > l + round && x < r - round && y > t && y < d - round) {
                    v |= 0xFF000000;
                    continue;
                }
                const double in = std::clamp(.5 - away(x, y, 0), 0.0, 1.0);
                const double far_ = std::clamp(1 - std::max(0.0, away(x, y, 5)) / (M - 6), 0.0, 1.0), shade = far_ * far_ * .32;
                auto part = [&](int at) { return (DWORD)((v >> at & 255) * in); };
                v = (DWORD)(255 * (in + shade * (1 - in))) << 24 | part(16) << 16 | part(8) << 8 | part(0);
            }
        return b;
    }
    void Run() {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
        m_ghost = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST, L"Static", L"", WS_POPUP,
                                  0, 0, size.cx + 2 * M, size.cy + 2 * M, nullptr, nullptr, nullptr, nullptr);
        POINT c, zero{}, was{LONG_MIN, 0};
        GetCursorPos(&c);
        POINT at{c.x - grip.x, c.y - grip.y};
        HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
        HBITMAP full = WithShadow(screen);
        auto old = SelectObject(dc, full);
        BLENDFUNCTION solid{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        POINT first{at.x - M, at.y - M};
        SIZE whole{size.cx + 2 * M, size.cy + 2 * M};
        UpdateLayeredWindow(m_ghost, screen, &first, &whole, dc, &zero, 0, &solid, ULW_ALPHA);
        SelectObject(dc, old);
        DeleteObject(full);
        DeleteDC(dc);
        ReleaseDC(nullptr, screen);
        Shape();
        bool held = true;
        auto before = std::chrono::steady_clock::now();
        int frames = 0;
        double total = 0, worst = 0;
        while (!m_stop) {
            MSG m;
            while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m);
            if (!held) {
                Sleep(10);
                continue;
            }
            auto now = std::chrono::steady_clock::now();
            double gone = std::chrono::duration<double, std::milli>(now - before).count();
            before = now;
            if (frames++) total += gone, worst = std::max(worst, gone);
            GetCursorPos(&c);
            HWND dock = StripAt(c);
            if (dock != m_dock) {
                if (m_dock) PostMessageW((HWND)GetPropW(m_dock, StripProp), Leaves, 0, 0);
                // Its window waits out of sight, not cloaked, which stops its drawing.
                if (wholeWindow && dock) SetWindowPos(own, nullptr, Away, Away, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
                if (m_page) DestroyWindow(std::exchange(m_page, nullptr));
                m_waited = 0;
                m_dock = dock;
                Shape();
                was.x = LONG_MIN;
            }
            at = {c.x - grip.x, c.y - grip.y};
            if (m_dock) {
                RECT o;
                GetWindowRect(m_dock, &o);
                at.y = o.top;  // Lies in the strip, as the others there do.
                // Its strip says a moment after the first Hover how tall it is.
                if (!m_page && m_waited >= 0 && (++m_waited > 8 || GetPropW(m_dock, BottomProp))) m_waited = -1, ShowPage();
                if (at.x != was.x) PostMessageW((HWND)GetPropW(m_dock, StripProp), Hover, tab.right - tab.left, at.x + tab.left);
            }
            if (wholeWindow && !m_dock && (at.x != was.x || at.y != was.y))
                SetWindowPos(own, nullptr, at.x, at.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
            if (at.x != was.x || at.y != was.y) SetWindowPos(m_ghost, HWND_TOPMOST, at.x - M, at.y - M, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE);
            was = at;
            bool escape = !wholeWindow && GetAsyncKeyState(VK_ESCAPE) & 0x8000;
            if (escape || !ButtonHeld()) {
                held = false;
                Wh_Log(L"carried for %d frames, %d us each, slowest %d us", frames, (int)(total * 1000 / std::max(1, frames - 1)), (int)(worst * 1000));
                spot = ((LONGLONG)at.y << 32) | (DWORD)at.x;
                if (escape && m_dock) PostMessageW((HWND)GetPropW(m_dock, StripProp), Leaves, 0, 0);
                PostMessageW(reply, Dropped, escape, (LPARAM)(escape ? nullptr : m_dock));
            }
            DwmFlush();
        }
        if (m_page) DestroyWindow(m_page);
        DestroyWindow(m_ghost);
    }
    static constexpr int M = 28;  // Around the picture, for its shadow.
    std::thread m_thread;
    std::atomic<bool> m_stop = false;
    HWND m_ghost = nullptr, m_dock = nullptr, m_page = nullptr;
    int m_waited = 0;
};

// A window just made for a tab that was let go outside. The picture stays until
// it has drawn itself.
struct Arrival {
    HWND window = nullptr;
    std::unique_ptr<Carry> carry;
    ULONGLONG since = 0, seen = 0;
};
// Not taken down when Terminal ends: by then its thread and XAML are gone.
[[clang::no_destroy]] Arrival g_arrival;
bool g_cloakNext = false;
UINT_PTR g_coverTimer = 0, g_arrivalTimer = 0;  // Ended when the mod is turned off.

void CALLBACK Arriving(HWND, UINT, UINT_PTR, DWORD) {
    Inside inside;
    auto& a = g_arrival;
    const auto now = GetTickCount64();
    if (a.window && !a.seen && IsWindowVisible(a.window)) {
        a.seen = now;
        SetForegroundWindow(a.window);
    }
    if (a.window && !(a.seen && now - a.seen > 250) && now - a.since < 3000) return;
    KillTimer(nullptr, std::exchange(g_arrivalTimer, 0));
    if (a.window) {
        DwmFlush();
        Wh_Log(L"window shown after %llu ms", now - a.since);
    }
    a = {};
}

// A still of a window that a tab was just dropped on: the tab lies in its gap
// there already. What Terminal does meanwhile (the tab comes in last, is moved,
// and resizes what is in it) goes on behind it, and then it fades away.
HWND g_cover = nullptr;
ULONGLONG g_coverSince = 0;
constexpr ULONGLONG CoverHolds = 260, CoverFades = 140;
void Uncover() {
    if (g_coverTimer) KillTimer(nullptr, std::exchange(g_coverTimer, 0));
    if (g_cover) DestroyWindow(std::exchange(g_cover, nullptr));
}
void CALLBACK Covering(HWND, UINT, UINT_PTR, DWORD) {
    Inside inside;
    const auto gone = GetTickCount64() - g_coverSince;
    if (g_cover && gone < CoverHolds) return;
    if (g_cover && gone < CoverHolds + CoverFades) {
        BLENDFUNCTION b{AC_SRC_OVER, 0, (BYTE)(255 - 255 * (gone - CoverHolds) / CoverFades), 0};
        UpdateLayeredWindow(g_cover, nullptr, nullptr, nullptr, nullptr, nullptr, 0, &b, ULW_ALPHA);
        return;
    }
    Uncover();
}
void Cover(HWND window) {
    Uncover();
    RECT o;
    if (!GetWindowRect(window, &o)) return;
    SIZE size{o.right - o.left, o.bottom - o.top};
    POINT at{o.left, o.top}, zero{};
    HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
    HBITMAP b = CreateCompatibleBitmap(screen, size.cx, size.cy);
    auto old = SelectObject(dc, b);
    BitBlt(dc, 0, 0, size.cx, size.cy, screen, o.left, o.top, SRCCOPY);
    g_cover = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST, L"Static", L"", WS_POPUP, at.x, at.y, size.cx, size.cy,
                              nullptr, nullptr, nullptr, nullptr);
    if (g_cover) {
        BLENDFUNCTION solid{AC_SRC_OVER, 0, 255, 0};
        UpdateLayeredWindow(g_cover, screen, &at, &size, dc, &zero, 0, &solid, ULW_ALPHA);
        SetWindowRgn(g_cover, IsZoomed(window) ? CreateRectRgn(0, 0, size.cx, size.cy) : CreateRoundRectRgn(7, 0, size.cx - 6, size.cy - 6, 16, 16), FALSE);
        ShowWindow(g_cover, SW_SHOWNOACTIVATE);
        DwmFlush();
        g_coverSince = GetTickCount64();
        g_coverTimer = SetTimer(nullptr, 0, 10, Covering);
    }
    SelectObject(dc, old);
    DeleteObject(b);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
}

class Strip;
[[clang::no_destroy]] std::vector<std::shared_ptr<Strip>> g_strips;  // Terminal's thread only.
std::shared_ptr<Strip> StripOf(HWND top);

class Strip : public std::enable_shared_from_this<Strip> {
public:
    Strip(void* page, WUXC::ListView const& view) : m_page(page), m_view(view) {}

    void Attach() {
        auto view = View();
        std::weak_ptr<Strip> weak = weak_from_this();
        m_couldDrag = view.CanDragItems();
        m_couldReorder = view.CanReorderItems();
        view.CanDragItems(false);
        view.CanReorderItems(false);
        m_pressed = winrt::box_value(WUX::Input::PointerEventHandler([weak](auto&&, auto const& a) { if (auto me = weak.lock()) me->Safely([&] { me->Pressed(a); }); }));
        m_movedTo = winrt::box_value(WUX::Input::PointerEventHandler([weak](auto&&, auto const& a) { if (auto me = weak.lock()) me->Safely([&] { me->Moved(a); }); }));
        m_released = winrt::box_value(WUX::Input::PointerEventHandler([weak](auto&&, auto const& a) { if (auto me = weak.lock()) me->Safely([&] { me->Released(a); }); }));
        m_lost = winrt::box_value(WUX::Input::PointerEventHandler([weak](auto&&, auto const& a) { if (auto me = weak.lock()) me->Safely([&] { me->Lost(a); }); }));
        view.AddHandler(WUX::UIElement::PointerPressedEvent(), m_pressed, true);
        view.AddHandler(WUX::UIElement::PointerMovedEvent(), m_movedTo, true);
        view.AddHandler(WUX::UIElement::PointerReleasedEvent(), m_released, true);
        view.AddHandler(WUX::UIElement::PointerCaptureLostEvent(), m_lost, true);
        m_post = MakePost();
        Top(TopOf(m_page));
        if (!m_top) {
            // Open before the mod was. A tab is chosen in the window in front.
            HWND h = GetForegroundWindow();
            if (IsTerminalWindow(h) && GetWindowThreadProcessId(h, nullptr) == GetCurrentThreadId() && !GetPropW(h, StripProp)) Top(h);
        }
        Wh_Log(L"strip attached, window %p, could drag %d reorder %d", m_top, m_couldDrag, m_couldReorder);
    }
    void Detach() {
        // These don't need the strip, which may be gone already.
        if (m_tick) WUX::Media::CompositionTarget::Rendering(std::exchange(m_tick, {}));
        m_carry = nullptr;
        if (m_top && GetPropW(m_top, StripProp) == m_post) RemovePropW(m_top, StripProp), RemovePropW(m_top, BottomProp);
        if (m_post) DestroyWindow(std::exchange(m_post, nullptr));
        auto view = m_view.get();
        if (!view) return;
        if (m_pressed) view.RemoveHandler(WUX::UIElement::PointerPressedEvent(), m_pressed);
        if (m_movedTo) view.RemoveHandler(WUX::UIElement::PointerMovedEvent(), m_movedTo);
        if (m_released) view.RemoveHandler(WUX::UIElement::PointerReleasedEvent(), m_released);
        if (m_lost) view.RemoveHandler(WUX::UIElement::PointerCaptureLostEvent(), m_lost);
        try {
            Settle();
        } catch (...) {
        }
        view.CanDragItems(m_couldDrag);
        view.CanReorderItems(m_couldReorder);
    }
    HWND Post() const { return m_post; }
    HWND Window() const { return m_top; }
    void* Page() const { return m_page; }
    bool Alive() const { return m_view.get() != nullptr && (!m_top || IsWindow(m_top)); }
    void Message(UINT m, WPARAM w, LPARAM l) {
        Safely([&] {
            if (m == Hover) Host((int)w, (int)l);
            if (m == Leaves) Unhost();
            if (m == Dropped) LetGo((HWND)l, w != 0);
            if (m == Join) Joined();
        });
    }

private:
    struct Slot {
        WUXC::ListViewItem item{nullptr};
        double left = 0, width = 0, now = 0, want = 0;
    };
    void Top(HWND h) {
        m_top = h;
        if (h && m_post) SetPropW(h, StripProp, m_post);
    }
    // A window being closed still gets messages after its strip is gone. That is
    // caught in Safely, where a null pointer wouldn't be.
    WUXC::ListView View() {
        auto view = m_view.get();
        if (!view || !view.XamlRoot()) throw winrt::hresult_error(E_ABORT, L"the strip is gone");
        return view;
    }
    static double Scale(WUXC::ListView const& view) {
        auto root = view.XamlRoot();
        if (!root) throw winrt::hresult_error(E_ABORT, L"the strip is gone");
        return root.RasterizationScale();
    }

    void Safely(auto f) {
        Inside inside;
        try {
            f();
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"tab drag: %08X %s", (unsigned)e.code(), e.message().c_str());
            try { Settle(); } catch (...) {}
        } catch (...) {
            Wh_Log(L"tab drag: failed");
            try { Settle(); } catch (...) {}
        }
    }

    void Pressed(WUX::Input::PointerRoutedEventArgs const& a) {
        if (g_unloading || m_held >= 0 || m_ending || m_carry || g_arrival.carry) return;
        auto view = View();
        auto point = a.GetCurrentPoint(view);
        if (!point.Properties().IsLeftButtonPressed()) return;
        auto source = a.OriginalSource().try_as<WUX::DependencyObject>();
        auto item = Up<WUXC::ListViewItem>(source);
        if (!item || Up<WUXC::Primitives::ButtonBase>(source)) return;  // Its cross.
        // Of a window that was open before the mod was, which one it is was a guess.
        // The mouse is on it now.
        POINT at;
        GetCursorPos(&at);
        if (HWND h = GetAncestor(WindowFromPoint(at), GA_ROOT); h != m_top && IsTerminalWindow(h)) {
            if (auto other = StripOf(h)) other->m_top = nullptr;
            if (m_top && GetPropW(m_top, StripProp) == m_post) RemovePropW(m_top, StripProp), RemovePropW(m_top, BottomProp);
            Top(h);
        }
        if (!m_top) return;
        m_down = item;
        m_from = point.Position();
        m_dragging = false;
    }

    void Begin(WUX::Input::PointerRoutedEventArgs const& a) {
        auto view = View();
        if (!Gather(view)) return;
        m_held = -1;
        for (int i = 0; i < (int)m_slots.size(); i++)
            if (m_slots[i].item == m_down) m_held = i;
        if (m_held < 0) return;
        m_item = m_down;
        if (m_slots.size() == 1) {
            // The only tab carries its window along.
            RECT o;
            GetWindowRect(m_top, &o);
            Lift(m_from, o, true);
            m_held = -1;
            m_slots.clear();
            view.CapturePointer(a.Pointer());
            return;
        }
        m_to = m_held;
        m_dragging = true;
        // As in a browser the held tab is the open one, and only that is drawn solid.
        m_openedAt = view.SelectedIndex() == m_held ? 0 : GetTickCount64();
        m_frames = m_outAt = 0;
        m_wantsOut = false;
        view.SelectedIndex(m_held);
        view.CapturePointer(a.Pointer());
        WUXC::Canvas::SetZIndex(m_slots[m_held].item, 10);
        Tick();
        Wh_Log(L"drag begins: tab %d of %d", m_held, (int)m_slots.size());
    }

    void Tick() {
        if (m_tick) return;
        m_last = std::chrono::steady_clock::now();
        m_tick = WUX::Media::CompositionTarget::Rendering([me = shared_from_this()](auto&&, auto&&) { me->Safely([&] { me->Frame(); }); });
    }
    bool Gather(WUXC::ListView const& view) {
        m_slots.clear();
        for (uint32_t i = 0; i < view.Items().Size(); i++) {
            auto c = view.ContainerFromIndex(i).try_as<WUXC::ListViewItem>();
            if (!c) return false;
            Slot s;
            s.item = c;
            s.left = c.TransformToVisual(view).TransformPoint({0, 0}).X;
            s.width = c.ActualWidth();
            m_slots.push_back(s);
        }
        m_base = view.ActualWidth();
        m_room = m_wantRoom = 0;
        return !m_slots.empty();
    }

    void Moved(WUX::Input::PointerRoutedEventArgs const& a) {
        if (!m_down) return;
        auto view = View();
        auto p = a.GetCurrentPoint(view).Position();
        if (!m_dragging) {
            if (std::abs(p.X - m_from.X) < Start && std::abs(p.Y - m_from.Y) < Start) return;
            Begin(a);
            if (!m_dragging) {
                m_down = nullptr;
                return;
            }
        }
        if (m_torn) return;
        const bool out = p.Y < -Leave || p.Y > view.ActualHeight() + Leave;
        if (out && !m_wantsOut) m_outAt = m_frames;
        m_wantsOut = out;
        m_seen = p;
        if (out) {
            if (Drawn()) TearOff(p);
            return;
        }
        auto& held = m_slots[m_held];
        double first = m_slots.front().left, last = m_slots.back().left + m_slots.back().width - held.width;
        double left = std::clamp(held.left + p.X - m_from.X, first, std::max(first, last));
        held.now = held.want = left - held.left;
        // A neighbour makes room once the held tab's edge is over its middle.
        int to = m_held;
        for (int i = 0; i < (int)m_slots.size(); i++) {
            double c = m_slots[i].left + m_slots[i].width / 2;
            if (i < m_held && left < c) { to = i; break; }
            if (i > m_held && left + held.width > c) to = i;
        }
        if (to != m_to) {
            m_to = to;
            for (int i = 0; i < (int)m_slots.size(); i++) {
                if (i == m_held) continue;
                m_slots[i].want = i > m_held && i <= to ? -held.width : i < m_held && i >= to ? held.width : 0;
            }
        }
    }
    // A tab that wasn't the open one takes a moment to be drawn as such, and the
    // picture of it is taken from the screen. That is a frame or two behind, so
    // the tab stays where it is on its way out until the screen has caught up.
    bool Drawn() { return m_frames - m_outAt >= 3 && (!m_openedAt || (m_frames >= 4 && GetTickCount64() - m_openedAt >= 120)); }

    // Every tab covers a third of what is left each sixtieth of a second, which
    // eases out by itself. The held one is wherever the mouse is.
    void Frame() {
        auto now = std::chrono::steady_clock::now();
        double dt = std::chrono::duration<double>(now - m_last).count();
        m_last = now;
        double part = 1 - std::pow(2.0 / 3.0, std::min(dt, .1) * 60);
        bool still = true;
        for (auto& s : m_slots) {
            s.now += (s.want - s.now) * part;
            if (std::abs(s.want - s.now) < .4) s.now = s.want;
            else still = false;
            s.item.Translation({(float)s.now, 0, 0});
        }
        CutUnderHeld();
        m_frames++;
        // A Hover that came late, for a tab that is long gone, leaves no gap.
        if (!m_hosting || ButtonHeld()) m_letGoAt = 0;
        else if (!m_letGoAt) m_letGoAt = GetTickCount64();
        else if (GetTickCount64() - m_letGoAt > 1000) Unhost();
        if (m_wantsOut && m_dragging && !m_torn && !m_ending && Drawn()) return TearOff(m_seen);
        // Terminal's strip is only as wide as its tabs and cuts off the rest, so
        // it makes room as they do. The + button beside it moves along.
        if (m_torn || m_hosting || m_leaving) {
            m_room += (m_wantRoom - m_room) * part;
            if (std::abs(m_wantRoom - m_room) < .4) m_room = m_wantRoom;
            else still = false;
            if (auto view = m_view.get()) view.Width(std::max(1.0, m_base + m_room));
        }
        if (m_torn) return;
        if (m_ending && still) return Finish();
        if (m_leaving && still) Settle();
    }

    void Released(WUX::Input::PointerRoutedEventArgs const& a) {
        if (m_dragging && !m_ending && !m_torn) {
            if (m_wantsOut) TearOff(m_seen);  // Let go before it was drawn: out all the same.
            else {
                if (auto view = m_view.get()) view.ReleasePointerCapture(a.Pointer());
                End();
            }
        }
        m_down = nullptr;
    }
    void Lost(WUX::Input::PointerRoutedEventArgs const&) {
        if (m_dragging && !m_ending && !m_torn && !ButtonHeld()) End();
    }
    void End() {
        m_ending = true;
        // Glide home first; the real order changes when nothing moves any more.
        auto& held = m_slots[m_held];
        held.want = 0;
        if (m_to > m_held) for (int i = m_held + 1; i <= m_to; i++) held.want += m_slots[i].width;
        if (m_to < m_held) for (int i = m_to; i < m_held; i++) held.want -= m_slots[i].width;
    }
    void Finish() {
        int from = m_held, to = m_to;
        Settle();
        Reorder(from, to);
    }
    void Reorder(int from, int to) {
        if (from < 0 || to < 0 || from == to) return;
        TryMoveTab(m_page, from, to);
        Wh_Log(L"moved %d to %d", from, to);
    }
    // What the held tab covers of a neighbour is cut, or a bit of its name shows
    // at the edge, and in the picture of a tab that is pulled out.
    void CutUnderHeld() {
        if (m_held < 0 || m_held >= (int)m_slots.size() || !m_dragging) return;
        const auto& held = m_slots[m_held];
        const double l = held.left + held.now, r = l + held.width;
        for (int i = 0; i < (int)m_slots.size(); i++) {
            if (i == m_held) continue;
            auto& s = m_slots[i];
            const double a = s.left + s.now, b = a + s.width;
            if (m_torn || r <= a || l >= b) {
                if (s.item.Clip()) s.item.Clip(nullptr);
                continue;
            }
            const double from = l <= a ? r - a : 0, to = l <= a ? s.width : l - a;
            WUX::Media::RectangleGeometry seen;
            seen.Rect({(float)from, -50, (float)std::max(0.0, to - from), 200});
            s.item.Clip(seen);
        }
    }
    void Settle() {
        if (m_tick) WUX::Media::CompositionTarget::Rendering(std::exchange(m_tick, {}));
        for (auto& s : m_slots) {
            s.item.Translation({0, 0, 0});
            s.item.Opacity(1);
            s.item.Clip(nullptr);
            WUXC::Canvas::SetZIndex(s.item, 0);
        }
        if (auto view = m_view.get()) view.ClearValue(WUX::FrameworkElement::WidthProperty());
        m_slots.clear();
        m_held = m_to = -1;
        m_dragging = m_ending = m_torn = m_hosting = m_leaving = false;
        m_down = nullptr;
        m_item = nullptr;
        m_carry = nullptr;
    }

    // ---- Out of the strip.
    void TearOff(winrt::Windows::Foundation::Point p) {
        m_torn = true;
        m_wantsOut = false;
        RECT o;
        GetWindowRect(m_top, &o);
        Lift(p, o, false);
        Wh_Log(L"torn off");
        m_slots[m_held].item.Opacity(0);
        Pack(-1, 0);
        View().SelectedIndex(m_held ? m_held - 1 : 1);
    }
    // Takes the picture and hands it to the mouse.
    void Lift(winrt::Windows::Foundation::Point p, RECT o, bool wholeWindow) {
        auto view = View();
        auto& held = m_slots[m_held];
        double k = Scale(view);
        POINT c;
        GetCursorPos(&c);
        double top = held.item.TransformToVisual(view).TransformPoint({0, 0}).Y;
        // Not told from the mouse: in a quick pull it is well past `p` by now.
        POINT strip{(LONG)(c.x - p.X * k) - o.left, (LONG)(c.y - p.Y * k) - o.top};
        RECT in;
        if (HWND island = Island(); island && GetWindowRect(island, &in)) {
            auto at = view.TransformToVisual(nullptr).TransformPoint({0, 0});
            strip = {in.left - o.left + std::lround(at.X * k), in.top - o.top + std::lround(at.Y * k)};
        }
        RECT tab;
        tab.left = strip.x + (LONG)((held.left + held.now) * k);
        tab.right = tab.left + (LONG)(held.width * k);
        tab.top = std::max(0L, strip.y + (LONG)(top * k));
        tab.bottom = strip.y + (LONG)(view.ActualHeight() * k);
        LONG first = strip.x + (LONG)(m_slots.front().left * k);
        SIZE size{o.right - o.left, o.bottom - o.top};
        WINDOWPLACEMENT w{sizeof w};
        if (!wholeWindow && IsZoomed(m_top) && GetWindowPlacement(m_top, &w))
            size = {w.rcNormalPosition.right - w.rcNormalPosition.left, w.rcNormalPosition.bottom - w.rcNormalPosition.top};

        // From the screen, which takes a few ms where asking the window takes a
        // hundred. The window is in front, or its tab couldn't be dragged.
        HDC screen = GetDC(nullptr), one = CreateCompatibleDC(screen);
        HBITMAP b = CreateCompatibleBitmap(screen, size.cx, size.cy);
        auto old = SelectObject(one, b);
        BitBlt(one, 0, 0, size.cx, size.cy, screen, o.left, o.top, SRCCOPY);
        COLORREF back = GetPixel(one, first + 4, std::max(1L, tab.top - 2));
        HBRUSH brush = CreateSolidBrush(back == CLR_INVALID ? RGB(32, 32, 32) : back);
        RECT band{first, 0, size.cx, tab.bottom};
        FillRect(one, &band, brush);
        DeleteObject(brush);
        BitBlt(one, first, tab.top, tab.right - tab.left, tab.bottom - tab.top, screen, o.left + tab.left, o.top + tab.top, SRCCOPY);
        SelectObject(one, old);
        DeleteDC(one);
        ReleaseDC(nullptr, screen);

        m_carry = std::make_unique<Carry>();
        m_carry->own = m_top;
        m_carry->reply = m_post;
        m_carry->wholeWindow = wholeWindow;
        m_carry->picture = b;
        m_carry->size = size;
        m_carry->tab = {first, tab.top, first + tab.right - tab.left, tab.bottom};
        m_carry->grip = {first + (LONG)((m_from.X - held.left) * k), strip.y + (LONG)(m_from.Y * k)};
        if (wholeWindow && IsZoomed(m_top) && GetWindowPlacement(m_top, &w)) {
            // Out of full size, with the tab still under the mouse.
            OffsetRect(&w.rcNormalPosition, c.x - m_carry->grip.x - w.rcNormalPosition.left, c.y - m_carry->grip.y - w.rcNormalPosition.top);
            w.showCmd = SW_SHOWNORMAL;
            SetWindowPlacement(m_top, &w);
        }
        m_carry->Start();
    }
    // The others close up, with room for one of this width before `to`.
    void Pack(int to, double room) {
        double left = m_slots.front().left;
        int n = 0;
        m_wantRoom = room - (m_torn ? m_slots[m_held].width : 0);
        for (int i = 0; i < (int)m_slots.size(); i++) {
            if (m_torn && i == m_held) continue;
            if (n++ == to) left += room;
            m_slots[i].want = left - m_slots[i].left;
            left += m_slots[i].width;
        }
    }
    void LetGo(HWND dock, bool cancelled) {
        if (!m_carry) return;
        Wh_Log(L"let go %s", cancelled ? L"by Esc" : dock == m_top ? L"over its own strip" : dock ? L"over another strip" : L"outside");
        auto view = View();
        const bool window = m_carry->wholeWindow;
        if (cancelled || (dock && dock == m_top)) {
            int from = m_held, to = cancelled ? from : m_gap;
            Settle();
            view.SelectedIndex(from);
            Reorder(from, to);
            return;
        }
        if (dock) {
            // Active before anything closes: else Windows picks some other window
            // in between, and title bars and shadows blink. The picture stays.
            m_dock = dock;
            SetForegroundWindow(dock);
            SetTimer(m_post, 1, 60, nullptr);
            return;
        }
        if (window) {
            m_carry = nullptr;
            m_item = nullptr;
            view.ReleasePointerCaptures();
            POINT c;
            GetCursorPos(&c);
            MONITORINFO on{sizeof on};
            if (GetMonitorInfoW(MonitorFromPoint(c, MONITOR_DEFAULTTONEAREST), &on) && c.y <= on.rcMonitor.top + 2) ShowWindow(m_top, SW_MAXIMIZE);
            return;
        }
        // A window of its own, made unseen under the picture.
        auto item = m_item;
        int from = m_held;
        auto carry = std::move(m_carry);
        Settle();
        view.ReleasePointerCaptures();
        if (!Give(item, nullptr, 0, std::move(carry))) view.SelectedIndex(from);
    }
    void Joined() {
        HWND dock = std::exchange(m_dock, nullptr);
        if (!m_carry || !dock) return;
        auto view = View();
        const bool window = m_carry->wholeWindow;
        auto target = StripOf(dock);
        auto item = m_item;
        int from = m_held;
        RECT back;
        GetWindowRect(dock, &back);
        OffsetRect(&back, 40, 40);
        Cover(dock);
        Settle();
        view.ReleasePointerCaptures();
        const int gap = target ? target->Taken() : 0;
        bool ok = target && Give(item, target.get(), gap);
        g_coverSince = GetTickCount64();  // The time counts from when it is in.
        Wh_Log(L"joined another window at %d: %d", gap, ok);
        if (ok) SetForegroundWindow(dock);
        else if (window) SetWindowPos(m_top, HWND_TOP, back.left, back.top, 0, 0, SWP_NOSIZE);
        else view.SelectedIndex(from);
    }
    // Hands the live tab over, in the steps of Terminal's _sendDraggedTabToWindow.
    bool Give(WUXC::ListViewItem const& item, Strip* target, int index, std::unique_ptr<Carry> carry = nullptr) {
        auto held = item.as<IInspectable>();
        void *tab = nullptr, *impl = nullptr, *what = winrt::get_abi(held);
        TabByItem(m_page, &tab, &what);
        if (!tab) return false;
        TabImpl(&impl, &tab);
        Actions actions{};
        if (impl) BuildActions(impl, &actions, KindContent);
        const bool some = actions.last > actions.first;
        if (some && target) {
            std::vector<IInspectable> list;
            for (void** a = actions.first; a != actions.last; a++) {
                IInspectable one{nullptr};
                winrt::copy_from_abi(one, *a);
                list.push_back(one);
            }
            auto vector = winrt::single_threaded_vector(std::move(list));
            void* give = winrt::detach_abi(vector);  // Released by the callee.
            DetachTab(m_page, &impl);
            AttachContent(target->m_page, &give, index);
            // The list itself belongs to Terminal's allocator.
            for (void** a = actions.first; a != actions.last; a++) ((::IUnknown*)*a)->Release();
            if (auto crt = GetModuleHandleW(L"ucrtbase.dll"))
                if (auto release = (void (*)(void*))GetProcAddress(crt, "free")) release(actions.first);
        } else if (some) {
            const auto spot = carry->spot.load();
            const SIZE size = carry->size;
            winrt::hstring fresh = L"-1";
            void* name = winrt::get_abi(fresh);
            Point12 at{0, 0, true};
            g_arrival = {};
            g_arrival.carry = std::move(carry);
            g_arrival.since = GetTickCount64();
            DetachTab(m_page, &impl);
            g_cloakNext = true;
            MoveContent(m_page, &actions, &name, 0, &at);
            g_cloakNext = false;
            Wh_Log(L"window made in %llu ms: %p", GetTickCount64() - g_arrival.since, g_arrival.window);
            if (g_arrival.window) {
                SetWindowPos(g_arrival.window, HWND_TOP, (int)(spot & 0xFFFFFFFF), (int)(spot >> 32), size.cx, size.cy, SWP_NOACTIVATE);
                // Seen from here on, though the picture is over it. Its text is
                // drawn by a thread that waits for frames to be shown, and one
                // begun in a cloaked window could wait until it was clicked.
                Cloak(g_arrival.window, FALSE);
            }
            if (g_arrivalTimer) KillTimer(nullptr, g_arrivalTimer);
            g_arrivalTimer = SetTimer(nullptr, 0, 15, Arriving);
        }
        if (some) RemoveTab(m_page, &tab);
        if (impl) ((::IUnknown*)tab)->Release();  // The count is shared; this one is for `impl`.
        ((::IUnknown*)tab)->Release();
        return some;
    }

    // ---- A tab from elsewhere over this strip.
    HWND Island() { return FindWindowExW(m_top, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr); }
    double Origin() {
        HWND island = Island();
        RECT r;
        GetWindowRect(island ? island : m_top, &r);
        auto view = View();
        RECT o;
        GetWindowRect(m_top, &o);
        const auto end = view.TransformToVisual(nullptr).TransformPoint({0, (float)view.ActualHeight()});
        SetPropW(m_top, BottomProp, (HANDLE)(INT_PTR)std::lround(r.top - o.top + end.Y * Scale(view)));
        return r.left + view.TransformToVisual(nullptr).TransformPoint({0, 0}).X * Scale(view);
    }
    void Host(int width, int x) {
        if (m_held >= 0 && !m_torn) return;
        auto view = View();
        if (!m_hosting) {
            if (!m_torn && !m_leaving && !Gather(view)) return;
            m_hosting = true;
            m_leaving = false;
            m_origin = Origin();
            Tick();
        }
        double k = Scale(view), at = (x - m_origin) / k, left = m_slots.front().left;
        int to = 0;
        for (int i = 0; i < (int)m_slots.size(); i++) {
            if (m_torn && i == m_held) continue;
            if (left + m_slots[i].width / 2 < at) to++;
            left += m_slots[i].width;
        }
        m_gap = to;
        Pack(to, width / k);
    }
    void Unhost() {
        if (!m_hosting) return;
        m_hosting = false;
        Pack(-1, 0);
        if (!m_torn) m_leaving = true;
    }
    int Taken() {
        int gap = m_gap;
        Settle();
        return gap;
    }
    HWND MakePost();

    void* m_page;
    winrt::weak_ref<WUXC::ListView> m_view;
    IInspectable m_pressed{nullptr}, m_movedTo{nullptr}, m_released{nullptr}, m_lost{nullptr};
    WUXC::ListViewItem m_down{nullptr}, m_item{nullptr};
    winrt::Windows::Foundation::Point m_from{};
    winrt::Windows::Foundation::Point m_seen{};
    ULONGLONG m_openedAt = 0;  // When the held tab became the open one; 0 if it was.
    int m_frames = 0, m_outAt = 0;
    ULONGLONG m_letGoAt = 0;
    bool m_wantsOut = false;
    std::vector<Slot> m_slots;
    int m_held = -1, m_to = -1, m_gap = 0;
    bool m_dragging = false, m_ending = false, m_torn = false, m_hosting = false, m_leaving = false, m_couldDrag = true, m_couldReorder = true;
    winrt::event_token m_tick{};
    std::chrono::steady_clock::time_point m_last;
    HWND m_top = nullptr, m_post = nullptr;
    std::unique_ptr<Carry> m_carry;
    double m_origin = 0, m_base = 0, m_room = 0, m_wantRoom = 0;
    HWND m_dock = nullptr;  // Dropped on, and being brought to the front.
};
std::shared_ptr<Strip> StripOf(HWND top) {
    for (auto& s : g_strips)
        if (s->Window() == top) return s;
    return nullptr;
}

LRESULT CALLBACK OnPost(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_TIMER) {
        KillTimer(h, w);
        m = Join;
    }
    if (m >= Hover && m <= Dropped) {
        std::shared_ptr<Strip> strip;
        for (auto& s : g_strips)
            if (s->Post() == h) strip = s;
        if (strip) strip->Message(m, w, l);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
constexpr wchar_t PostClass[] = L"TerminalBrowserTabsPost";
HINSTANCE Self() {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&OnPost, &m);
    return m;
}
HWND Strip::MakePost() {
    return CreateWindowExW(0, PostClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, Self(), nullptr);
}

// Tab strips that aren't laid out yet, as in a new window.
struct Waiting {
    winrt::weak_ref<WUX::FrameworkElement> tabs;
    winrt::event_token token;
};
std::vector<Waiting> g_waiting;
void StopWaiting(WUX::FrameworkElement const& tabs) {
    std::erase_if(g_waiting, [&](auto& w) {
        auto t = w.tabs.get();
        if (t && t == tabs) t.Loaded(w.token);
        return !t || t == tabs;
    });
}

void Take(void* page, IInspectable const& sender) {
    if (g_unloading) return;
    Inside inside;
    try {
        std::erase_if(g_strips, [](auto& s) {
            if (s->Alive()) return false;
            try { s->Detach(); } catch (...) {}
            return true;
        });
        for (auto& s : g_strips)
            if (s->Page() == page) return;
        auto tabs = sender ? sender.try_as<WUX::FrameworkElement>() : nullptr;
        if (!tabs) return;
        auto list = Down<WUXC::ListView>(tabs);
        if (!list) {
            StopWaiting(tabs);
            g_waiting.push_back({tabs, tabs.Loaded([page](IInspectable const& s, auto&&) {
                StopWaiting(s.as<WUX::FrameworkElement>());
                Take(page, s);
            })});
            return;
        }
        auto strip = std::make_shared<Strip>(page, list);
        try {
            strip->Attach();
        } catch (...) {
            try { strip->Detach(); } catch (...) {}
            throw;
        }
        g_strips.push_back(strip);
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"can't attach: %08X %s", (unsigned)e.code(), e.message().c_str());
    }
}

using Event_t = void(WINAPI*)(void*, IInspectable const&, IInspectable const&);
Event_t Selected_Original, Starting_Original;
void WINAPI Selected_Hook(void* page, IInspectable const& sender, IInspectable const& args) {
    Inside inside;
    Selected_Original(page, sender, args);
    Take(page, sender);
}
void WINAPI Starting_Hook(void* page, IInspectable const& sender, IInspectable const& args) {
    Inside inside;
    Starting_Original(page, sender, args);
    Take(page, sender);
}
using Initialize_t = HRESULT(WINAPI*)(void*, HWND);
Initialize_t Initialize_Original;
HRESULT WINAPI Initialize_Hook(void* page, HWND window) {
    Inside inside;
    std::erase_if(g_tops, [](auto& t) { return !IsWindow(t.second); });
    g_tops[page] = GetAncestor(window, GA_ROOT);
    return Initialize_Original(page, window);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y, int w, int h, HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    Inside inside;
    HWND made = CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
    if (made && g_cloakNext && !parent && IsTerminalWindow(made)) {
        DWORD error = GetLastError();
        g_cloakNext = false;
        Cloak(made, TRUE);
        g_arrival.window = made;
        SetLastError(error);
    }
    return made;
}

std::atomic<bool> g_hooked = false;
bool HookTabs(HMODULE module) {
    if (g_hooked.exchange(true)) return false;
    // TerminalApp.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(private: void __cdecl winrt::TerminalApp::implementation::TerminalPage::_OnTabSelectionChanged(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::Controls::SelectionChangedEventArgs const &))"}, &Selected_Original, Selected_Hook},
        {{LR"(private: void __cdecl winrt::TerminalApp::implementation::TerminalPage::_TabDragStarted(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::Foundation::IInspectable const &))"}, &Starting_Original, Starting_Hook},
        {{LR"(public: long __cdecl winrt::TerminalApp::implementation::TerminalPage::Initialize(struct HWND__ *))"}, &Initialize_Original, Initialize_Hook},
        {{LR"(private: struct winrt::TerminalApp::Tab __cdecl winrt::TerminalApp::implementation::TerminalPage::_GetTabByTabViewItem(struct winrt::Windows::Foundation::IInspectable const &)const )"}, &TabByItem},
        {{LR"(private: static struct winrt::com_ptr<struct winrt::TerminalApp::implementation::Tab> __cdecl winrt::TerminalApp::implementation::TerminalPage::_GetTabImpl(struct winrt::TerminalApp::Tab const &))"}, &TabImpl},
        {{LR"(public: class std::vector<struct winrt::Microsoft::Terminal::Settings::Model::ActionAndArgs,class std::allocator<struct winrt::Microsoft::Terminal::Settings::Model::ActionAndArgs> > __cdecl winrt::TerminalApp::implementation::Tab::BuildStartupActions(enum winrt::TerminalApp::BuildStartupKind)const )"}, &BuildActions},
        {{LR"(private: void __cdecl winrt::TerminalApp::implementation::TerminalPage::_DetachTabFromWindow(struct winrt::com_ptr<struct winrt::TerminalApp::implementation::Tab> const &))"}, &DetachTab},
        {{LR"(private: void __cdecl winrt::TerminalApp::implementation::TerminalPage::_MoveContent(class std::vector<struct winrt::Microsoft::Terminal::Settings::Model::ActionAndArgs,class std::allocator<struct winrt::Microsoft::Terminal::Settings::Model::ActionAndArgs> > &&,struct winrt::hstring const &,unsigned int,class std::optional<struct winrt::Windows::Foundation::Point> const &))"}, &MoveContent},
        {{LR"(public: void __cdecl winrt::TerminalApp::implementation::TerminalPage::AttachContent(struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Microsoft::Terminal::Settings::Model::ActionAndArgs>,unsigned int))"}, &AttachContent},
        {{LR"(private: void __cdecl winrt::TerminalApp::implementation::TerminalPage::_RemoveTab(struct winrt::TerminalApp::Tab const &))"}, &RemoveTab},
        {{LR"(private: void __cdecl winrt::TerminalApp::implementation::TerminalPage::_TryMoveTab(unsigned int,int))"}, &TryMoveTab},
    };
    // All or nothing: without one of them a tab could get lost on the way.
    bool ok = HookSymbols(module, hooks, ARRAYSIZE(hooks));
    Wh_Log(L"terminal hook: %d", ok);
    return ok;
}
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    Inside inside;
    HMODULE m = LoadLibraryExW_Original(name, file, flags);
    if (m && !g_hooked && !(flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)) && GetModuleHandleW(L"TerminalApp.dll") == m)
        if (HookTabs(m)) Wh_ApplyHookOperations();
    return m;
}

BOOL Wh_ModInit() {
    WNDCLASSW c{};
    c.lpfnWndProc = OnPost;
    c.hInstance = Self();
    c.lpszClassName = PostClass;
    if (!RegisterClassW(&c)) return FALSE;
    if (HMODULE m = GetModuleHandleW(L"TerminalApp.dll"))
        if (!HookTabs(m)) {
            UnregisterClassW(PostClass, Self());
            return FALSE;
        }
    auto load = (LoadLibraryExW_t)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(load, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
    return TRUE;
}
void Wh_ModBeforeUninit() { g_unloading = true; }

// Everything of ours lets go. On Terminal's thread. False while code of ours is
// further up the stack.
bool LetGoAll() {
    if (g_inside) return false;
    for (auto& w : std::exchange(g_waiting, {})) {
        try {
            if (auto t = w.tabs.get()) t.Loaded(w.token);
        } catch (...) {
        }
    }
    for (auto& s : std::exchange(g_strips, {})) {
        try {
            s->Detach();
        } catch (...) {
        }
    }
    Uncover();
    if (g_arrivalTimer) KillTimer(nullptr, std::exchange(g_arrivalTimer, 0));
    if (g_arrival.window) Cloak(g_arrival.window, FALSE);
    g_arrival = {};
    return true;
}
// The hooks are gone by now, so nothing new begins. Terminal never waits for this
// thread, so this can wait for it as long as it takes.
void Wh_ModUninit() {
    std::vector<HWND> windows;
    EnumWindows([](HWND h, LPARAM l) -> BOOL {
        DWORD pid = 0;
        if (GetWindowThreadProcessId(h, &pid) && pid == GetCurrentProcessId() && IsTerminalWindow(h)) ((std::vector<HWND>*)l)->push_back(h);
        return TRUE;
    }, (LPARAM)&windows);
    // Terminal can go on without any window. Those for our messages are still there.
    for (HWND h = nullptr; (h = FindWindowExW(HWND_MESSAGE, h, PostClass, nullptr));) {
        DWORD pid = 0;
        if (GetWindowThreadProcessId(h, &pid) && pid == GetCurrentProcessId()) windows.push_back(h);
    }
    bool done = false;
    // All windows are of one thread, so any that is still there will do.
    for (HWND h : windows)
        while (!done && OnThreadOf(h, [](void* done) { *(bool*)done = LetGoAll(); }, &done) && !done) Sleep(20);
    UnregisterClassW(PostClass, Self());
}
