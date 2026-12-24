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

The same for File Explorer: *Browser-Like Explorer Tabs*.

## Good to know

* Made and tested on Windows Terminal 1.25 and Windows 11 26H2 (build 26300).
* It uses parts of Terminal that can change with an update. If one of them is
  missing, the mod does nothing and the tabs drag as they always did.
* **Turn it on or off while Terminal is closed** if something important runs in it.
  All Terminal windows are one program, so a crash would close every tab.
* While a tab is being carried you see a still picture of it.
* Dragging a single tab doesn't snap its window to the side of the screen. The empty
  part of the title bar still does.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <windows.h>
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
#include <optional>
#include <string>
#include <thread>
#include <vector>

namespace MUX = winrt::Windows::UI::Xaml;
namespace MUXC = MUX::Controls;
using winrt::Windows::Foundation::IInspectable;

// How far before a drag begins, and before a tab leaves its strip.
constexpr double Start = 5, Leave = 22;

std::atomic<bool> g_unloading = false;

template <class T>
T Up(MUX::DependencyObject from) {
    while (from) {
        if (auto t = from.try_as<T>()) return t;
        from = MUX::Media::VisualTreeHelper::GetParent(from);
    }
    return nullptr;
}
template <class T>
T Down(MUX::DependencyObject const& from, PCWSTR name = nullptr) {
    int n = MUX::Media::VisualTreeHelper::GetChildrenCount(from);
    for (int i = 0; i < n; i++) {
        auto c = MUX::Media::VisualTreeHelper::GetChild(from, i);
        if (auto t = c.try_as<T>(); t && (!name || t.template as<MUX::FrameworkElement>().Name() == name)) return t;
        if (auto t = Down<T>(c, name)) return t;
    }
    return nullptr;
}

// The strips have a window for messages each. All live on Terminal's one thread.
enum : UINT { Hover = WM_APP + 1, Leaves, Quit, Join, Dropped };
constexpr wchar_t StripProp[] = L"TerminalBrowserTabs.Strip", BottomProp[] = L"TerminalBrowserTabs.Bottom", TopClass[] = L"CASCADIA_HOSTING_WINDOW_CLASS";
constexpr int StripTall = 44;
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
    std::atomic<HWND> over{nullptr};  // The window whose strip it is over.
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
        const int button = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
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
                over = m_dock = dock;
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
            if (escape || !(GetAsyncKeyState(button) & 0x8000)) {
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
Arrival g_arrival;
bool g_cloakNext = false;

void CALLBACK Arriving(HWND, UINT, UINT_PTR id, DWORD) {
    auto& a = g_arrival;
    const auto now = GetTickCount64();
    if (a.window && !a.seen && IsWindowVisible(a.window)) {
        a.seen = now;
        SetForegroundWindow(a.window);
    }
    if (a.window && !(a.seen && now - a.seen > 250) && now - a.since < 3000) return;
    KillTimer(nullptr, id);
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
UINT_PTR g_coverTimer = 0, g_arrivalTimer = 0;  // Ended when the mod is turned off.
ULONGLONG g_coverSince = 0;
constexpr ULONGLONG CoverHolds = 260, CoverFades = 140;
void CALLBACK Covering(HWND, UINT, UINT_PTR id, DWORD) {
    const auto gone = GetTickCount64() - g_coverSince;
    if (g_cover && gone < CoverHolds) return;
    if (g_cover && gone < CoverHolds + CoverFades) {
        BLENDFUNCTION b{AC_SRC_OVER, 0, (BYTE)(255 - 255 * (gone - CoverHolds) / CoverFades), 0};
        UpdateLayeredWindow(g_cover, nullptr, nullptr, nullptr, nullptr, nullptr, 0, &b, ULW_ALPHA);
        return;
    }
    KillTimer(nullptr, id);
    if (g_cover) DestroyWindow(std::exchange(g_cover, nullptr));
}
void Cover(HWND window) {
    if (g_cover) DestroyWindow(std::exchange(g_cover, nullptr));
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
        if (g_coverTimer) KillTimer(nullptr, g_coverTimer);
        g_coverTimer = SetTimer(nullptr, 0, 10, Covering);
    }
    SelectObject(dc, old);
    DeleteObject(b);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
}

class Strip;
std::vector<std::shared_ptr<Strip>> g_strips;  // Terminal's thread only.
std::shared_ptr<Strip> StripOf(HWND top);

class Strip : public std::enable_shared_from_this<Strip> {
public:
    Strip(void* page, MUXC::ListView const& view) : m_page(page), m_view(view) {}

    void Attach() {
        auto view = View();
        auto me = shared_from_this();
        m_couldDrag = view.CanDragItems();
        m_couldReorder = view.CanReorderItems();
        view.CanDragItems(false);
        view.CanReorderItems(false);
        m_pressed = winrt::box_value(MUX::Input::PointerEventHandler([me](auto&&, auto const& a) { me->Safely([&] { me->Pressed(a); }); }));
        m_movedTo = winrt::box_value(MUX::Input::PointerEventHandler([me](auto&&, auto const& a) { me->Safely([&] { me->Moved(a); }); }));
        m_released = winrt::box_value(MUX::Input::PointerEventHandler([me](auto&&, auto const& a) { me->Safely([&] { me->Released(a); }); }));
        m_lost = winrt::box_value(MUX::Input::PointerEventHandler([me](auto&&, auto const& a) { me->Safely([&] { me->Lost(a); }); }));
        view.AddHandler(MUX::UIElement::PointerPressedEvent(), m_pressed, true);
        view.AddHandler(MUX::UIElement::PointerMovedEvent(), m_movedTo, true);
        view.AddHandler(MUX::UIElement::PointerReleasedEvent(), m_released, true);
        view.AddHandler(MUX::UIElement::PointerCaptureLostEvent(), m_lost, true);
        m_post = MakePost();
        Top(TopOf(m_page));
        if (!m_top) {
            // Open before the mod was. A tab is chosen in the window in front.
            WCHAR c[64];
            DWORD pid = 0;
            HWND h = GetForegroundWindow();
            if (h && GetWindowThreadProcessId(h, &pid) == GetCurrentThreadId() && GetClassNameW(h, c, 64) && !wcscmp(c, TopClass) && !GetPropW(h, StripProp)) Top(h);
        }
        Wh_Log(L"strip attached, window %p, could drag %d reorder %d", m_top, m_couldDrag, m_couldReorder);
    }
    void Detach() {
        if (m_top) RemovePropW(m_top, StripProp), RemovePropW(m_top, BottomProp);
        if (m_post) DestroyWindow(std::exchange(m_post, nullptr));
        auto view = m_view.get();
        if (!view) return;
        Settle();
        view.RemoveHandler(MUX::UIElement::PointerPressedEvent(), m_pressed);
        view.RemoveHandler(MUX::UIElement::PointerMovedEvent(), m_movedTo);
        view.RemoveHandler(MUX::UIElement::PointerReleasedEvent(), m_released);
        view.RemoveHandler(MUX::UIElement::PointerCaptureLostEvent(), m_lost);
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
        MUXC::ListViewItem item{nullptr};
        double left = 0, width = 0, now = 0, want = 0;
    };
    void Top(HWND h) {
        m_top = h;
        if (h && m_post) SetPropW(h, StripProp, m_post);
    }
    // A window being closed still gets messages after its strip is gone. That is
    // caught in Safely, where a null pointer wouldn't be.
    MUXC::ListView View() {
        auto view = m_view.get();
        if (!view || !view.XamlRoot()) throw winrt::hresult_error(E_ABORT, L"the strip is gone");
        return view;
    }
    static double Scale(MUXC::ListView const& view) {
        auto root = view.XamlRoot();
        if (!root) throw winrt::hresult_error(E_ABORT, L"the strip is gone");
        return root.RasterizationScale();
    }

    void Safely(auto f) {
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

    void Pressed(MUX::Input::PointerRoutedEventArgs const& a) {
        if (g_unloading || m_held >= 0 || m_ending || m_carry || g_arrival.carry) return;
        auto view = View();
        auto point = a.GetCurrentPoint(view);
        if (!point.Properties().IsLeftButtonPressed()) return;
        auto source = a.OriginalSource().try_as<MUX::DependencyObject>();
        auto item = Up<MUXC::ListViewItem>(source);
        if (!item || Up<MUXC::Primitives::ButtonBase>(source)) return;  // Its cross.
        if (!m_top) {
            // Open before the mod was: the mouse is on it now.
            POINT at;
            GetCursorPos(&at);
            WCHAR c[64];
            HWND h = GetAncestor(WindowFromPoint(at), GA_ROOT);
            if (h && GetClassNameW(h, c, 64) && !wcscmp(c, TopClass)) Top(h);
            if (!m_top) return;
        }
        m_down = item;
        m_from = point.Position();
        m_dragging = false;
    }

    void Begin(MUX::Input::PointerRoutedEventArgs const& a) {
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
        MUXC::Canvas::SetZIndex(m_slots[m_held].item, 10);
        Tick();
        Wh_Log(L"drag begins: tab %d of %d", m_held, (int)m_slots.size());
    }

    void Tick() {
        if (m_tick) return;
        m_last = std::chrono::steady_clock::now();
        m_tick = MUX::Media::CompositionTarget::Rendering([me = shared_from_this()](auto&&, auto&&) { me->Safely([&] { me->Frame(); }); });
    }
    bool Gather(MUXC::ListView const& view) {
        m_slots.clear();
        for (uint32_t i = 0; i < view.Items().Size(); i++) {
            auto c = view.ContainerFromIndex(i).try_as<MUXC::ListViewItem>();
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

    void Moved(MUX::Input::PointerRoutedEventArgs const& a) {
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
        if (!m_hosting || GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) & 0x8000) m_letGoAt = 0;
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

    void Released(MUX::Input::PointerRoutedEventArgs const& a) {
        if (m_dragging && !m_ending && !m_torn) {
            if (m_wantsOut) TearOff(m_seen);  // Let go before it was drawn: out all the same.
            else {
                if (auto view = m_view.get()) view.ReleasePointerCapture(a.Pointer());
                End();
            }
        }
        m_down = nullptr;
    }
    void Lost(MUX::Input::PointerRoutedEventArgs const&) {
        if (m_dragging && !m_ending && !m_torn && !(GetAsyncKeyState(VK_LBUTTON) & 0x8000)) End();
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
            MUX::Media::RectangleGeometry seen;
            seen.Rect({(float)from, -50, (float)std::max(0.0, to - from), 200});
            s.item.Clip(seen);
        }
    }
    void Settle() {
        if (m_tick) MUX::Media::CompositionTarget::Rendering(std::exchange(m_tick, {}));
        for (auto& s : m_slots) {
            s.item.Translation({0, 0, 0});
            s.item.Opacity(1);
            s.item.Clip(nullptr);
            MUXC::Canvas::SetZIndex(s.item, 0);
        }
        if (auto view = m_view.get()) view.ClearValue(MUX::FrameworkElement::WidthProperty());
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
    bool Give(MUXC::ListViewItem const& item, Strip* target, int index, std::unique_ptr<Carry> carry = nullptr) {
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
    winrt::weak_ref<MUXC::ListView> m_view;
    IInspectable m_pressed{nullptr}, m_movedTo{nullptr}, m_released{nullptr}, m_lost{nullptr};
    MUXC::ListViewItem m_down{nullptr}, m_item{nullptr};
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
    if (m == Quit) {
        if (g_coverTimer) KillTimer(nullptr, std::exchange(g_coverTimer, 0));
        if (g_arrivalTimer) KillTimer(nullptr, std::exchange(g_arrivalTimer, 0));
        for (auto& s : std::exchange(g_strips, {})) try { s->Detach(); } catch (...) {}
        if (g_arrival.window) Cloak(g_arrival.window, FALSE);
        g_arrival = {};
        if (g_cover) DestroyWindow(std::exchange(g_cover, nullptr));
        return 1;
    }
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
    WNDCLASSW c{};
    c.lpfnWndProc = OnPost;
    c.hInstance = Self();
    c.lpszClassName = PostClass;
    RegisterClassW(&c);
    return CreateWindowExW(0, PostClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, Self(), nullptr);
}

void Take(void* page, IInspectable const& sender) {
    if (g_unloading) return;
    try {
        std::erase_if(g_strips, [](auto& s) {
            if (s->Alive()) return false;
            try { s->Detach(); } catch (...) {}
            return true;
        });
        for (auto& s : g_strips)
            if (s->Page() == page) return;
        auto tabs = sender ? sender.try_as<MUX::FrameworkElement>() : nullptr;
        if (!tabs) return;
        auto list = Down<MUXC::ListView>(tabs);
        if (!list) {
            // Not laid out yet, as in a new window.
            auto token = std::make_shared<winrt::event_token>();
            *token = tabs.Loaded([page, token](IInspectable const& s, auto&&) {
                s.as<MUX::FrameworkElement>().Loaded(*token);
                Take(page, s);
            });
            return;
        }
        auto strip = std::make_shared<Strip>(page, list);
        g_strips.push_back(strip);
        strip->Attach();
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"can't attach: %08X %s", (unsigned)e.code(), e.message().c_str());
    }
}

using Event_t = void(WINAPI*)(void*, IInspectable const&, IInspectable const&);
Event_t Selected_Original, Starting_Original;
void WINAPI Selected_Hook(void* page, IInspectable const& sender, IInspectable const& args) {
    Selected_Original(page, sender, args);
    Take(page, sender);
}
void WINAPI Starting_Hook(void* page, IInspectable const& sender, IInspectable const& args) {
    Starting_Original(page, sender, args);
    Take(page, sender);
}
using Initialize_t = HRESULT(WINAPI*)(void*, HWND);
Initialize_t Initialize_Original;
HRESULT WINAPI Initialize_Hook(void* page, HWND window) {
    g_tops[page] = GetAncestor(window, GA_ROOT);
    return Initialize_Original(page, window);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y, int w, int h, HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    HWND made = CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
    WCHAR c[64];
    if (made && g_cloakNext && !parent && GetClassNameW(made, c, 64) && !wcscmp(c, TopClass)) {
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
    HMODULE m = LoadLibraryExW_Original(name, file, flags);
    if (m && !g_hooked && !(flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)) && GetModuleHandleW(L"TerminalApp.dll") == m)
        if (HookTabs(m)) Wh_ApplyHookOperations();
    return m;
}

BOOL Wh_ModInit() {
    if (HMODULE m = GetModuleHandleW(L"TerminalApp.dll"))
        if (!HookTabs(m)) return FALSE;
    auto load = (LoadLibraryExW_t)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(load, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
    return TRUE;
}
void Wh_ModBeforeUninit() {
    g_unloading = true;
    // Any strip's message window will do: it lets go of all, on their own thread.
    // Looked for by class, since a strip may not know its own window yet.
    HWND post = nullptr;
    for (HWND h = nullptr; !post && (h = FindWindowExW(HWND_MESSAGE, h, PostClass, nullptr));) {
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == GetCurrentProcessId()) post = h;
    }
    DWORD_PTR done = 0;
    if (post) SendMessageTimeoutW(post, Quit, 0, 0, SMTO_ABORTIFHUNG, 5000, &done);
    if (post && !done) {
        // Terminal still holds handlers of ours, so they have to stay.
        HMODULE stay = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (LPCWSTR)&OnPost, &stay);
        Wh_Log(L"couldn't let go, staying loaded");
        return;
    }
    UnregisterClassW(PostClass, Self());
}
