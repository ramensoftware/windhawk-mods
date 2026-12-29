// ==WindhawkMod==
// @id              explorer-browser-tabs
// @name            Browser-Like Explorer Tabs
// @description     Drag File Explorer's tabs as in a web browser: they slide aside, pull out into a window, and drop into any other window
// @version         1.1
// @author          Niccc2007
// @github          https://github.com/uukjtisa
// @include         explorer.exe
// @architecture    x86-64
// @license         GPL-3.0-only
// @compilerOptions -lruntimeobject -lole32 -loleaut32 -lshell32 -lgdi32 -ldwmapi -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Browser-Like Explorer Tabs

File Explorer drags its tabs with the drag and drop made for files: you move a
picture, and nothing happens until you let go. This makes them behave as tabs do
in a web browser.

![A tab is moved along the strip, pulled out into a window, and dropped back in](https://raw.githubusercontent.com/uukjtisa/filet-explorer/master/docs/media/explorer-tabs.gif)

* **Slide** a tab along the strip. It stays under the mouse and the others move aside.
* **Pull it out** and it becomes a window, under the mouse from the start.
* **Drop it into another window.** Its tabs make room where yours will land, and the
  window already shows your folder while you hold it.
* A window with **one tab** moves along with that tab, and can be dropped into another.
* **Esc** puts a pulled-out tab back.

The same for Windows Terminal: [Browser-Like Terminal Tabs](https://windhawk.net/mods/terminal-browser-tabs).
A home page and instant search for File Explorer, from the same maker: [Filet-Explorer](https://github.com/uukjtisa/filet-explorer).

## Good to know

* For Windows 11 with File Explorer tabs. Made and tested on 26H2 (build 26300).
* A tab that moves to another window opens its folder there again, so its Back
  history starts over.
* Windows that were open before the mod was turned on may need to be reopened.
* Dragging a single tab doesn't snap its window to the side of the screen. The empty
  part of the title bar still does.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <shlobj.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Peers.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Provider.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

namespace MUX = winrt::Microsoft::UI::Xaml;
namespace MUXC = MUX::Controls;
using winrt::Windows::Foundation::IInspectable;

// How far before a drag begins, and before a tab leaves its strip.
constexpr double Start = 5, StartInStrip = 3, Leave = 22;
// Milliseconds without going far, which is a hand that rests; and with the button
// just pressed and no move at all, one that isn't about to drag.
constexpr UINT Still = 70, StillPressed = 160;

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

// How deep this thread is in code of ours. A strip only lets go at zero: what is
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
bool IsFolderWindow(HWND h) {
    WCHAR c[32];
    return GetClassNameW(h, c, 32) && !_wcsicmp(c, L"CabinetWClass");
}
// The button that drags, also when the two are swapped.
bool ButtonHeld() { return GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) & 0x8000; }

// Between the strips of all windows, each of which has a window for messages.
enum : UINT { Hover = WM_APP + 1, Leaves, Done, Ready, Show, Discard, Closing, Reused, Step, Dropped };
constexpr wchar_t StripProp[] = L"ExplorerBrowserTabs.Strip", BottomProp[] = L"ExplorerBrowserTabs.Bottom";
constexpr int StripTall = 44;

std::vector<HWND> TabsOf(HWND window) {
    std::vector<HWND> all;
    for (HWND h = nullptr; (h = FindWindowExW(window, h, L"ShellTabWindowClass", nullptr));) all.push_back(h);
    return all;
}
void Cloak(HWND h, BOOL on) { DwmSetWindowAttribute(h, DWMWA_CLOAK, &on, sizeof on); }

// Goes with a window that was opened for a tab still being carried.
struct Order {
    int cx, cy;
    HWND reply;
    DWORD number;
    bool ready;
    ULONGLONG since;
};
constexpr wchar_t OrderProp[] = L"ExplorerBrowserTabs.Order";
void Unhide(HWND h) {
    KillTimer(h, 0xFE8);
    delete (Order*)RemovePropW(h, OrderProp);
    Cloak(h, FALSE);
}

Order* ReadOrder(PCWSTR v) {
    int cx, cy;
    unsigned long long when;
    long long reply;
    unsigned long number;
    if (swscanf_s(v, L"%d %d %llu %lld %lu", &cx, &cy, &when, &reply, &number) != 5 || GetTickCount64() - when >= 8000) return nullptr;
    return new Order{cx, cy, (HWND)(LONG_PTR)reply, number, false, GetTickCount64()};
}
// Mods share their storage between everyone signed in.
PCWSTR NextWindow() {
    static const std::wstring name = [] {
        DWORD session = 0;
        ProcessIdToSessionId(GetCurrentProcessId(), &session);
        return L"NextWindow" + std::to_wstring(session);
    }();
    return name.c_str();
}
Order* TakeOrder() {
    WCHAR v[160];
    if (g_unloading || !Wh_GetStringValue(NextWindow(), v, ARRAYSIZE(v))) return nullptr;
    Wh_DeleteValue(NextWindow());
    return ReadOrder(v);
}
void Hide(HWND h, Order* order) {
    Cloak(h, TRUE);
    SetPropW(h, OrderProp, order);
    SetTimer(h, 0xFE8, 1500, [](HWND h, UINT, UINT_PTR, DWORD) {
        auto* o = (Order*)GetPropW(h, OrderProp);
        if (!o || !IsWindow(o->reply) || (!o->ready && GetTickCount64() - o->since > 9000)) Unhide(h);
    });
}
// Explorer may keep a hidden window ready, and shows that instead of a new one.
HWND Spare() {
    HWND spare = nullptr;
    EnumWindows([](HWND h, LPARAM l) -> BOOL {
        if (IsWindowVisible(h) || !IsFolderWindow(h) || GetPropW(h, OrderProp)) return TRUE;
        *(HWND*)l = h;
        return FALSE;
    }, (LPARAM)&spare);
    return spare;
}

// Keeps a spare window unseen when Explorer shows it for a held tab. On its thread.
bool HideSpare(HWND h, Order* order) {
    if (!order || g_unloading || IsWindowVisible(h) || GetPropW(h, OrderProp)) {
        delete order;
        return false;
    }
    Hide(h, order);
    SetTimer(h, 0xFE6, 30, [](HWND h, UINT, UINT_PTR id, DWORD) {
        const bool shown = IsWindowVisible(h);
        if (!shown && GetPropW(h, OrderProp)) return;
        KillTimer(h, id);
        if (!shown) return;
        Wh_DeleteValue(NextWindow());
        // Without a strip yet, that looks for the order when it is attached.
        if (HWND post = (HWND)GetPropW(h, StripProp)) PostMessageW(post, Reused, 0, 0);
    });
    return true;
}

// By the Explorer that is running: explorer.exe would start a process for each
// window. On a thread of its own, since it can take seconds and lets other
// messages in. The mod waits for these before it is unloaded.
std::mutex g_openersLock;
std::vector<HANDLE> g_openers;
void OpenWindow(std::wstring path, std::wstring order, HWND from) {
    struct Job {
        std::wstring path, order;
        HWND from;
    };
    auto* job = new Job{std::move(path), std::move(order), from};
    HANDLE thread = CreateThread(nullptr, 0, [](void* p) -> DWORD {
        std::unique_ptr<Job> job((Job*)p);
        const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        if (HWND spare = Spare()) {
            DWORD_PTR told = 0;
            COPYDATASTRUCT c{2, (DWORD)job->order.size() * 2, job->order.data()};
            if (HWND post = (HWND)GetPropW(spare, StripProp)) {
                SendMessageTimeoutW(post, WM_COPYDATA, (WPARAM)job->from, (LPARAM)&c, SMTO_ABORTIFHUNG, 1000, &told);
            } else if (DWORD pid = 0; GetWindowThreadProcessId(spare, &pid) && pid == GetCurrentProcessId()) {
                // From before the mod was turned on: it has no strip of ours.
                struct Ask {
                    HWND spare;
                    PCWSTR order;
                    bool ok;
                } ask{spare, job->order.c_str(), false};
                OnThreadOf(spare, [](void* p) {
                    auto* a = (Ask*)p;
                    a->ok = HideSpare(a->spare, ReadOrder(a->order));
                }, &ask);
                told = ask.ok;
            }
            // Or another window that opens meanwhile would be taken for it.
            if (!told) Wh_DeleteValue(NextWindow());
            Wh_Log(L"spare window %s", told ? L"told" : L"can't be told, so it shows early");
        }
        if (!g_unloading) ShellExecuteW(nullptr, L"opennewwindow", job->path.c_str(), nullptr, nullptr, SW_SHOWNOACTIVATE);
        if (SUCCEEDED(com)) CoUninitialize();
        return 0;
    }, job, 0, nullptr);
    if (!thread) {
        delete job;
        return;
    }
    std::lock_guard g(g_openersLock);
    std::erase_if(g_openers, [](HANDLE h) { return WaitForSingleObject(h, 0) == WAIT_OBJECT_0 && CloseHandle(h); });
    g_openers.push_back(thread);
}

// What is under the mouse while a tab is out of its strip: a picture of its
// window, or, over any window's strip, of the tab alone. It has a thread to
// itself, so nothing Explorer is busy with can hold it up.
constexpr int Away = -20000;

// Where the files are in a folder window, from its corner. Not there on Home.
bool FilesOf(HWND window, RECT& at) {
    HWND tab = FindWindowExW(window, nullptr, L"ShellTabWindowClass", nullptr);
    while (tab && !IsWindowVisible(tab)) tab = FindWindowExW(window, tab, L"ShellTabWindowClass", nullptr);
    HWND files = nullptr;
    if (tab) EnumChildWindows(tab, [](HWND h, LPARAM l) -> BOOL {
        WCHAR c[40];
        if (!GetClassNameW(h, c, 40) || wcscmp(c, L"SHELLDLL_DefView") || !IsWindowVisible(h)) return TRUE;
        *(HWND*)l = h;
        return FALSE;
    }, (LPARAM)&files);
    RECT o;
    if (!files || !GetWindowRect(files, &at) || !GetWindowRect(window, &o)) return false;
    OffsetRect(&at, -o.left, -o.top);
    return at.right > at.left && at.bottom > at.top;
}

class Carry {
public:
    RECT files{};  // In the picture; empty when there are none.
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
            if (!GetPropW(h, StripProp)) return nullptr;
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
        const LONG bar = GetSystemMetricsForDpi(SM_CYHSCROLL, GetDpiForWindow(m_dock));
        const COLORREF paper = files.right > files.left ? GetPixel(from, files.right - bar - 6, files.bottom - bar - 6) : GetPixel(from, size.cx / 2, size.cy - edge - 4);
        HBRUSH brush = CreateSolidBrush(paper == CLR_INVALID ? RGB(12, 12, 12) : paper);
        RECT all{0, 0, s.cx, s.cy};
        FillRect(to, &all, brush);
        DeleteObject(brush);
        // The list beside the files stays that window's own: it is often scrolled to
        // another place, and would jump there and back.
        RECT into{};
        const bool beside = files.right > files.left && FilesOf(m_dock, into) && into.left > edge && into.top > top;
        // From a window of another size only the files, or its bars would be cut off here.
        const bool alike = std::abs((o.right - o.left) - size.cx) <= 2 && beside && std::abs(into.top - files.top) <= 2;
        if (beside) {
            if (alike) BitBlt(to, 0, 0, std::min(s.cx, size.cx - 2 * edge), std::min<int>(into.top - top, files.top - tab.bottom), from, edge, tab.bottom, SRCCOPY);
            BitBlt(to, into.left - edge, into.top - top, std::min(files.right - files.left - (alike ? 0 : bar), into.right - into.left),
                   std::min(files.bottom - files.top - (alike ? 0 : bar), into.bottom - into.top), from, files.left, files.top, SRCCOPY);
        } else {
            BitBlt(to, 0, 0, std::min(s.cx, size.cx - 2 * edge), std::min(s.cy, size.cy - tab.bottom - edge), from, edge, tab.bottom, SRCCOPY);
        }
        SelectObject(from, c);
        m_page = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST, L"Static", L"", WS_POPUP, 0, 0, s.cx, s.cy, nullptr, nullptr, nullptr, nullptr);
        if (m_page) {
            POINT at{o.left + edge, o.top + top}, zero{};
            BLENDFUNCTION solid{AC_SRC_OVER, 0, 255, 0};
            UpdateLayeredWindow(m_page, screen, &at, &s, to, &zero, 0, &solid, ULW_ALPHA);
            // Round at the bottom only, as the window is.
            HRGN seen = beside && !alike ? CreateRectRgn(into.left - edge, into.top - top, into.right - edge, into.bottom - top) : IsZoomed(m_dock) ? CreateRectRgn(0, 0, s.cx, s.cy) : CreateRoundRectRgn(0, -20, s.cx + 1, s.cy + 1, 15, 15);
            if (beside) {
                // Nor what is under the files, which counts those of that window.
                HRGN list = CreateRectRgn(0, into.top - top, into.left - edge, s.cy), under = CreateRectRgn(0, into.bottom - top, s.cx, s.cy);
                CombineRgn(seen, seen, list, RGN_DIFF);
                CombineRgn(seen, seen, under, RGN_DIFF);
                DeleteObject(list);
                DeleteObject(under);
            }
            SetWindowRgn(m_page, seen, FALSE);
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
                m_waited = 0;
                over = m_dock = dock;
                // It stays as it is until the page below the strip is there as well.
                if (!dock) Shape();
                if (m_page) DestroyWindow(std::exchange(m_page, nullptr));
                was.x = LONG_MIN;
            }
            at = {c.x - grip.x, c.y - grip.y};
            if (m_dock) {
                RECT o;
                GetWindowRect(m_dock, &o);
                at.y = o.top;  // Lies in the strip, as the others there do.
                // Its strip says a moment after the first Hover how tall it is.
                if (m_waited >= 0 && (++m_waited > 8 || GetPropW(m_dock, BottomProp) || !ButtonHeld())) {
                    m_waited = -1;
                    ShowPage();
                    Shape();
                    // Its window waits out of sight, not cloaked, which stops its drawing.
                    if (wholeWindow) SetWindowPos(own, nullptr, Away, Away, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
                }
                if (at.x != was.x) PostMessageW((HWND)GetPropW(m_dock, StripProp), Hover, tab.right - tab.left, at.x + tab.left);
            }
            if (wholeWindow && !m_dock && (at.x != was.x || at.y != was.y))
                SetWindowPos(own, nullptr, at.x, at.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
            const bool waits = m_dock && m_waited >= 0;
            if (!waits && (at.x != was.x || at.y != was.y)) SetWindowPos(m_ghost, HWND_TOPMOST, at.x - M, at.y - M, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE);
            was = at;
            if (waits) was.y = LONG_MIN;  // Still to be moved there.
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

// A still of a window that a tab was just dropped on. What Explorer does behind
// it (a new tab opens at Home, is moved, and only then goes to the folder) isn't
// seen, and it goes once that is drawn. It belongs to the window the tab came from.
thread_local HWND g_cover = nullptr;
thread_local UINT_PTR g_coverTimer = 0;
thread_local ULONGLONG g_coverSince = 0, g_coverMade = 0;  // Since: the tab is in. 0 until then.
constexpr ULONGLONG CoverHolds = 60;
// How long Explorer takes to draw a new tab, and all the icons of a window that was
// unseen: it only begins with those when it is shown.
constexpr UINT Drawing = 180, DrawingAll = 300;
void Uncover() {
    if (g_coverTimer) KillTimer(nullptr, std::exchange(g_coverTimer, 0));
    if (g_cover) DestroyWindow(std::exchange(g_cover, nullptr));
}
void CALLBACK Covering(HWND, UINT, UINT_PTR, DWORD) {
    const auto now = GetTickCount64();
    // A window that is always on top would come over it when it gets to the front.
    if (g_cover) SetWindowPos(g_cover, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    if (g_cover && !g_coverSince && now - g_coverMade < 6000) return;
    const auto gone = now - (g_coverSince ? g_coverSince : g_coverMade);
    if (g_cover && gone < CoverHolds) return;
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
        g_coverSince = 0;
        g_coverMade = GetTickCount64();
        g_coverTimer = SetTimer(nullptr, 0, 10, Covering);
    }
    SelectObject(dc, old);
    DeleteObject(b);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
}

// Nothing of ours holds on to a tab while its window closes them all.
LRESULT CALLBACK Watching(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR post) {
    Inside inside;
    if (m == WM_CLOSE || (m == WM_SYSCOMMAND && (w & 0xFFF0) == SC_CLOSE)) SendMessageW((HWND)post, Closing, 0, 0);
    if (m == WM_NCDESTROY) RemoveWindowSubclass(h, Watching, 0xFE5);
    return DefSubclassProc(h, m, w, l);
}

class Strip : public std::enable_shared_from_this<Strip> {
public:
    explicit Strip(MUXC::TabView const& view) : m_view(view) {}

    void Attach() {
        auto view = View();
        std::weak_ptr<Strip> weak = weak_from_this();
        m_couldDrag = view.CanDragTabs();
        m_couldReorder = view.CanReorderTabs();
        view.CanDragTabs(false);
        view.CanReorderTabs(false);
        m_pressed = winrt::box_value(MUX::Input::PointerEventHandler([weak](auto&&, auto const& a) { if (auto me = weak.lock()) me->Safely([&] { me->Pressed(a); }); }));
        m_movedTo = winrt::box_value(MUX::Input::PointerEventHandler([weak](auto&&, auto const& a) { if (auto me = weak.lock()) me->Safely([&] { me->Moved(a); }); }));
        m_released = winrt::box_value(MUX::Input::PointerEventHandler([weak](auto&&, auto const& a) { if (auto me = weak.lock()) me->Safely([&] { me->Released(a); }); }));
        m_lost = winrt::box_value(MUX::Input::PointerEventHandler([weak](auto&&, auto const& a) { if (auto me = weak.lock()) me->Safely([&] { me->Lost(a); }); }));
        view.AddHandler(MUX::UIElement::PointerPressedEvent(), m_pressed, true);
        view.AddHandler(MUX::UIElement::PointerMovedEvent(), m_movedTo, true);
        view.AddHandler(MUX::UIElement::PointerReleasedEvent(), m_released, true);
        view.AddHandler(MUX::UIElement::PointerCaptureLostEvent(), m_lost, true);
        m_top = nullptr;
        EnumThreadWindows(GetCurrentThreadId(), [](HWND h, LPARAM l) -> BOOL {
            if (!IsFolderWindow(h)) return TRUE;
            *(HWND*)l = h;
            return FALSE;
        }, (LPARAM)&m_top);
        m_post = MakePost();
        if (m_top && m_post) {
            SetPropW(m_top, StripProp, m_post);
            SetWindowSubclass(m_top, Watching, 0xFE5, (DWORD_PTR)m_post);
        }
        m_unloaded = view.Unloaded([weak](auto&&, auto&&) { if (auto me = weak.lock()) me->Gone(); });
        Arrive();
        Wh_Log(L"strip attached, could drag %d reorder %d, own source %d", m_couldDrag, m_couldReorder, view.TabItemsSource() != nullptr);
    }
    void Gone();
    void Detach() {
        if (m_top) RemovePropW(m_top, StripProp), RemovePropW(m_top, BottomProp), RemoveWindowSubclass(m_top, Watching, 0xFE5);
        if (m_post) DestroyWindow(std::exchange(m_post, nullptr));
        auto view = m_view.get();
        if (!view) return;
        view.Unloaded(std::exchange(m_unloaded, {}));
        Settle();
        OpenShut();
        view.RemoveHandler(MUX::UIElement::PointerPressedEvent(), m_pressed);
        view.RemoveHandler(MUX::UIElement::PointerMovedEvent(), m_movedTo);
        view.RemoveHandler(MUX::UIElement::PointerReleasedEvent(), m_released);
        view.RemoveHandler(MUX::UIElement::PointerCaptureLostEvent(), m_lost);
        view.CanDragTabs(m_couldDrag);
        view.CanReorderTabs(m_couldReorder);
    }
    HWND Post() const { return m_post; }
    LRESULT Message(UINT m, WPARAM w, LPARAM l) {
        LRESULT answer = 0;
        Safely([&] {
            if (m == Hover) Host((int)w, (int)l);
            if (m == Leaves) Unhost();
            if (m == Closing && !m_carry) {
                if (!m_accept.empty()) {
                    m_accept.clear();
                    PostMessageW(m_from_, Done, 0, 0);
                }
                Settle();
            }
            if (m == Step) Next();
            if (m == Reused) Arrive();
            if (m == Done) Answered(w != 0);
            if (m == Ready) {
                if (m_carry && m_launched == (DWORD)l && !m_ready) m_ready = (HWND)w;
                else PostMessageW((HWND)w, Discard, 0, 0);
                if (m_ready && m_outside) ShowReady();
            }
            if (m == Show) Appear((HWND)w, (int)(l & 0xFFFFFFFF), (int)(l >> 32));
            if (m == Discard) PostMessageW(m_top, WM_CLOSE, 0, 0);
            if (m == Dropped) LetGo((HWND)l, w != 0);
            if (m == WM_COPYDATA) {
                auto* c = (COPYDATASTRUCT*)l;
                int at[2];
                if (c->dwData == 2) {
                    // This is the spare window, and will be used for a held tab.
                    answer = HideSpare(m_top, ReadOrder(std::wstring((PCWSTR)c->lpData, c->cbData / 2).c_str()));
                } else if (c->cbData > sizeof at) {
                    memcpy(at, c->lpData, sizeof at);
                    Host(at[0], at[1]);
                    answer = Accept(std::wstring((PCWSTR)c->lpData + sizeof at / 2, (c->cbData - sizeof at) / 2), (HWND)w);
                }
            }
        });
        return answer;
    }
    // Both only on the thread of its window.
    bool Of(MUXC::TabView const& view) { return m_view.get() == view; }
    bool Alive() { return m_view.get() != nullptr; }
    DWORD Thread() const { return m_thread; }

private:
    struct Slot {
        MUXC::TabViewItem item{nullptr};
        double left = 0, width = 0, now = 0, want = 0;
    };

    // A window being closed still gets messages after its strip is gone. That is
    // caught in Safely, where a null pointer wouldn't be.
    MUXC::TabView View() {
        auto view = m_view.get();
        if (!view || !view.XamlRoot()) throw winrt::hresult_error(E_ABORT, L"the strip is gone");
        return view;
    }
    static double Scale(MUXC::TabView const& view) {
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
        }
    }

    void Pressed(MUX::Input::PointerRoutedEventArgs const& a) {
        if (g_unloading || m_held >= 0 || m_ending || m_carry || !m_accept.empty()) return;
        auto view = View();
        auto point = a.GetCurrentPoint(view);
        if (!point.Properties().IsLeftButtonPressed()) return;
        auto source = a.OriginalSource().try_as<MUX::DependencyObject>();
        auto item = Up<MUXC::TabViewItem>(source);
        if (!item || Up<MUXC::Primitives::ButtonBase>(source)) return;  // Its cross.
        m_down = item;
        m_from = point.Position();
        m_dragging = false;
        // It looks open from here on. Explorer stands still for a moment while it
        // really opens the folder, so that waits until the hand does as well.
        m_openedAt = 0;
        if (!item.IsSelected() && a.Pointer().PointerDeviceType() != winrt::Microsoft::UI::Input::PointerDeviceType::Touch) {
            m_shut = item;
            m_was = Open(view);
            m_atX = m_from.X, m_atSince = GetTickCount64();
            m_stirred = false;
            Pretend();
            SetTimer(m_post, 0xFE3, StillPressed + 10, [](HWND h, UINT, UINT_PTR id, DWORD) {
                KillTimer(h, id);
                PostMessageW(h, Step, 0, 0);
            });
        }
        Wh_Log(L"pressed at %d", (int)m_from.X);
    }

    void Begin(MUX::Input::PointerRoutedEventArgs const& a) {
        auto view = View();
        if (!Gather(view)) return;
        m_held = -1;
        for (int i = 0; i < (int)m_slots.size(); i++)
            if (m_slots[i].item == m_down) m_held = i;
        if (m_held < 0) return;
        if (m_slots.size() == 1) {
            // The only tab carries its window along.
            m_path = FolderOf(m_top);
            RECT o;
            GetWindowRect(m_top, &o);
            Lift(m_from, o, true);
            m_held = -1;
            m_slots.clear();
            // Not by Windows' own moving (SC_MOVE): begun from here it doesn't
            // know the button is down, and holds on until the next click.
            Hold(a);
            return;
        }
        m_to = m_held;
        m_dragging = true;
        // As in a browser the held tab is the open one, and only that is drawn solid.
        if (!m_shut && view.SelectedIndex() != m_held) {
            m_openedAt = GetTickCount64();
            view.SelectedIndex(m_held);
        }
        m_frames = m_outAt = 0;
        m_wantsOut = false;
        m_atX = m_from.X, m_atSince = GetTickCount64();
        Hold(a);
        MUXC::Canvas::SetZIndex(m_slots[m_held].item, 30);  // The open one has 20.
        Tick();
        Wh_Log(L"drag begins: tab %d of %d", m_held, (int)m_slots.size());
    }

    // The mouse is held by the tab and not by the strip: a tab is told of nothing
    // while something above it has the mouse, so it would look pressed or dragged
    // until the next click on it. What it is told comes by the strip as well.
    void Hold(MUX::Input::PointerRoutedEventArgs const& a) {
        m_holds = m_down;
        m_holds.CapturePointer(a.Pointer());
        // Losing it once tells the tab that this is no click any more, which would
        // open it at the very moment it is let go and glides home.
        m_holds.ReleasePointerCapture(a.Pointer());
        m_holds.CapturePointer(a.Pointer());
    }
    void LetMouseGo() {
        if (auto item = std::exchange(m_holds, nullptr)) item.ReleasePointerCaptures();
    }
    // A tab that is only made to look open, and the one that is and mustn't.
    void Pretend() {
        if (!m_shut) return;
        MUX::VisualStateManager::GoToState(m_shut, L"Selected", false);
        if (m_was) MUX::VisualStateManager::GoToState(m_was, L"Normal", false);
    }
    // Opens it for real.
    void OpenShut() {
        m_was = nullptr;
        if (auto item = std::exchange(m_shut, nullptr); item && !item.IsSelected()) {
            m_openedAt = GetTickCount64();
            item.IsSelected(true);
        }
    }
    // Whether the hand has all but stopped, or the folder is needed now.
    bool Rests() {
        const auto since = GetTickCount64() - m_atSince;
        return m_shut && (m_dragging ? since >= Still || m_wantsOut || m_ending : !m_down || (!m_stirred && since >= StillPressed));
    }

    // Without the box that newer versions of Explorer draw around a dragged tab,
    // which has the color of the open one. Older ones don't know the name.
    static void Plain(MUXC::TabViewItem const& item) { MUX::VisualStateManager::GoToState(item, L"DragDropVisualNotVisible", false); }

    void Tick() {
        if (m_tick) return;
        m_last = std::chrono::steady_clock::now();
        m_tick = MUX::Media::CompositionTarget::Rendering([me = shared_from_this()](auto&&, auto&&) { me->Safely([&] { me->Frame(); }); });
    }
    bool Gather(MUXC::TabView const& view) {
        m_slots.clear();
        auto items = Items(view);
        for (uint32_t i = 0; i < items.Size(); i++) {
            auto c = view.ContainerFromIndex(i).try_as<MUXC::TabViewItem>();
            if (!c) return false;
            Slot s;
            s.item = c;
            s.left = c.TransformToVisual(view).TransformPoint({0, 0}).X;
            s.width = c.ActualWidth();
            m_slots.push_back(s);
        }
        m_list = Down<MUXC::ListView>(view);
        m_base = m_list ? m_list.ActualWidth() : 0;
        m_room = m_wantRoom = 0;
        return !m_slots.empty();
    }

    void Moved(MUX::Input::PointerRoutedEventArgs const& a) {
        // The tab has seen this first, and may have put its box on.
        if (auto item = Up<MUXC::TabViewItem>(a.OriginalSource().try_as<MUX::DependencyObject>())) Plain(item);
        if (!m_down) return;
        auto p = a.GetCurrentPoint(View()).Position();
        Pretend();  // Entering and leaving it changes how it looks.
        if (std::abs(p.X - m_atX) > 6) m_atX = p.X, m_atSince = GetTickCount64();
        if (std::abs(p.X - m_from.X) >= 1 || std::abs(p.Y - m_from.Y) >= 1) m_stirred = true;
        if (!m_dragging) {
            // Among others a tab goes home by itself, so it may follow at once.
            const double start = Items(View()).Size() > 1 ? StartInStrip : Start;
            if (std::abs(p.X - m_from.X) < start && std::abs(p.Y - m_from.Y) < start) return;
            Begin(a);
            if (!m_dragging) {
                m_down = nullptr;
                return;
            }
        }
        if (m_torn) return;
        auto view = View();
        const bool out = m_slots.size() > 1 && (p.Y < -Leave || p.Y > view.ActualHeight() + Leave);
        if (out && !m_wantsOut) m_outAt = m_frames;
        m_wantsOut = out;
        m_seen = p;
        if (out) {
            if (m_shut) Soon();
            else if (Drawn()) TearOff(p);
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
    bool Drawn() { return m_frames - m_outAt >= 3 && (!m_openedAt || (m_frames >= 4 && GetTickCount64() - m_openedAt >= 250)); }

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
        // The strip is only as wide as its tabs and cuts off the rest, so it makes
        // room as they do. The + button beside it moves along.
        if (m_list && (m_torn || m_hosting || m_leaving)) {
            m_room += (m_wantRoom - m_room) * part;
            if (std::abs(m_wantRoom - m_room) < .4) m_room = m_wantRoom;
            else still = false;
            m_list.Width(std::max(1.0, m_base + m_room));
        }
        m_frames++;
        if (m_accept.empty() && !m_carry && !m_slots.empty() && Items(View()).Size() != m_slots.size()) return Settle();
        if (m_dragging && !m_torn && !m_ending && Rests()) return Soon();
        if (!m_accept.empty() || (m_wantsOut && m_dragging && !m_torn && !m_ending && Drawn())) return Soon();
        // A Hover that came late, for a tab that is long gone, leaves no gap.
        if (!m_hosting || ButtonHeld()) m_letGoAt = 0;
        else if (!m_letGoAt) m_letGoAt = GetTickCount64();
        else if (GetTickCount64() - m_letGoAt > 1000) Unhost();
        if (m_sent && GetTickCount64() - m_sent > 8000) return Answered(false);
        if (m_torn && m_next >= 0 && m_frames >= m_nextAt) return Soon();
        if (m_torn) {
            // Opened unseen while it is still being carried, so it is there by
            // the time it is let go. Not for a tab that only crosses over.
            if (!m_launched && !m_sent && m_carry && !m_carry->over && GetTickCount64() - m_tornAt > 200) Soon();
            return;
        }
        if (m_ending && still) return m_shut ? Soon() : Finish();
        if (m_leaving && still) Settle();
    }

    // The open tab is a little see-through, so what it covers of a neighbour is cut.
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

    // Whatever may let other messages in, as opening a window or a folder does,
    // waits until the frame is done. Inside one it ends Explorer (E_UNEXPECTED).
    void Soon() {
        if (!std::exchange(m_soon, true)) PostMessageW(m_post, Step, 0, 0);
    }
    void Next() {
        m_soon = false;
        if (!m_accept.empty()) return Welcome();
        if (Rests()) return OpenShut();
        if (m_torn && m_next >= 0 && m_frames >= m_nextAt) return View().SelectedIndex(std::exchange(m_next, -1));
        if (m_wantsOut && m_dragging && !m_torn && !m_ending && Drawn()) return TearOff(m_seen);
        if (m_torn && !m_launched && !m_sent && m_carry && !m_carry->over) Launch();
    }

    void Released(MUX::Input::PointerRoutedEventArgs const&) {
        if (m_dragging && !m_ending && !m_torn) {
            if (m_wantsOut) OpenShut(), TearOff(m_seen);  // Let go before it was drawn: out all the same.
            else {
                LetMouseGo();
                End();
            }
        }
        // A plain click: the tab opens by itself, if it hasn't yet.
        if (!m_dragging) OpenShut();
        m_down = m_holds = nullptr;
    }
    void Lost(MUX::Input::PointerRoutedEventArgs const&) {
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

    static winrt::Windows::Foundation::Collections::IVector<IInspectable> Items(MUXC::TabView const& view) {
        if (auto s = view.TabItemsSource())
            if (auto v = s.try_as<winrt::Windows::Foundation::Collections::IVector<IInspectable>>()) return v;
        return view.TabItems();
    }

    void Finish() {
        auto view = View();
        int from = m_held, to = m_to;
        // It is really open by now (see Frame). Its neighbours couldn't move while
        // one of them is.
        Settle();
        Reorder(view, from, to);
    }
    static void Reorder(MUXC::TabView const& view, int from, int to) {
        if (from == to) return;
        auto items = Items(view);
        // The others go around it: taking out the open tab would open another.
        for (int i = from; i < to; i++) {
            auto next = items.GetAt(i + 1);
            items.RemoveAt(i + 1);
            items.InsertAt(i, next);
        }
        for (int i = from; i > to; i--) {
            auto before = items.GetAt(i - 1);
            items.RemoveAt(i - 1);
            items.InsertAt(i, before);
        }
        if (view.SelectedIndex() != to) view.SelectedIndex(to);
        Wh_Log(L"moved %d to %d, %u tabs", from, to, items.Size());
    }
    void Settle() {
        if (m_tick) MUX::Media::CompositionTarget::Rendering(std::exchange(m_tick, {}));
        for (auto& s : m_slots) {
            Plain(s.item);
            s.item.Translation({0, 0, 0});
            s.item.Opacity(1);
            s.item.Clip(nullptr);
            MUXC::Canvas::SetZIndex(s.item, 0);
        }
        if (m_list) m_list.ClearValue(MUX::FrameworkElement::WidthProperty());
        m_list = nullptr;
        m_slots.clear();
        m_held = m_to = m_next = -1;
        // The open tab here didn't look open while another was held over it.
        const bool hosted = m_hosting;
        m_dragging = m_ending = m_torn = m_hosting = m_leaving = false;
        if (m_shut && m_post) PostMessageW(m_post, Step, 0, 0);
        m_down = nullptr;
        m_sent = 0;
        m_carry = nullptr;
        m_launched = 0;
        m_outside = false;
        if (m_ready) PostMessageW(std::exchange(m_ready, nullptr), Discard, 0, 0);
        if (auto view = m_view.get(); hosted && view && view.XamlRoot())
            if (auto open = Open(view)) MUX::VisualStateManager::GoToState(open, L"Selected", false);
    }

    // ---- Out of the strip.
    void TearOff(winrt::Windows::Foundation::Point p) {
        auto view = View();
        m_path = FolderOf(m_top);
        Wh_Log(L"torn off: %s", m_path.c_str());
        if (m_path.empty()) return End();
        m_torn = true;
        m_wantsOut = false;
        auto began = m_tornAt = GetTickCount64();
        RECT o;
        GetWindowRect(m_top, &o);
        Lift(p, o, false);
        Wh_Log(L"picture up after %llu ms", GetTickCount64() - began);
        m_slots[m_held].item.Opacity(0);
        Pack(-1, 0);
        // Its neighbour is opened once this is drawn. Explorer stands still for that,
        // and the tab would be seen here and under the mouse until then.
        m_next = m_held ? m_held - 1 : 1;
        m_nextAt = m_frames + 3;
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
        if (RECT island; Island(island)) {
            auto at = view.TransformToVisual(nullptr).TransformPoint({0, 0});
            strip = {island.left - o.left + std::lround(at.X * k), island.top - o.top + std::lround(at.Y * k)};
        }
        m_offset = strip;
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
        // Not when the picture has another size than the window, as from full size.
        if (RECT f; size.cx == o.right - o.left && size.cy == o.bottom - o.top && FilesOf(m_top, f)) m_carry->files = f;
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
        bool window = m_carry->wholeWindow;
        if (cancelled || (dock && dock == m_top)) {
            int from = m_held, to = cancelled ? from : m_gap;
            Settle();
            Reorder(view, from, to);
            view.SelectedIndex(to);
            return;
        }
        if (dock) {
            // Active before anything closes, or title bars and shadows blink.
            SetForegroundWindow(dock);
            Sleep(50);
            Cover(dock);
            // Goes with where it was let go: this overtakes the last Hover, so a
            // quick drop gets there before that window knows of it.
            const int at[]{(int)(m_carry->tab.right - m_carry->tab.left), (int)(m_carry->spot.load() & 0xFFFFFFFF) + (int)m_carry->tab.left};
            std::wstring told((PCWSTR)at, sizeof at / 2);
            told += m_path;
            COPYDATASTRUCT c{1, (DWORD)told.size() * 2, told.data()};
            DWORD_PTR ok = 0;
            SendMessageTimeoutW((HWND)GetPropW(dock, StripProp), WM_COPYDATA, (WPARAM)m_post, (LPARAM)&c, SMTO_ABORTIFHUNG, 2000, &ok);
            if (!ok) {
                PostMessageW((HWND)GetPropW(dock, StripProp), Leaves, 0, 0);
                return Answered(false);
            }
        } else if (window) {
            m_carry = nullptr;
            LetMouseGo();
            POINT c;
            GetCursorPos(&c);
            MONITORINFO on{sizeof on};
            if (GetMonitorInfoW(MonitorFromPoint(c, MONITOR_DEFAULTTONEAREST), &on) && c.y <= on.rcMonitor.top + 2) ShowWindow(m_top, SW_MAXIMIZE);
            return;
        } else {
            m_outside = true;
            if (!m_launched) Launch();
            if (m_ready) ShowReady();
        }
        m_sent = GetTickCount64();
        Tick();
    }
    void Launch() {
        if (g_unloading) return;
        static std::atomic<DWORD> number{0};
        m_launched = GetTickCount() ^ ++number;
        if (!m_launched) m_launched = 1;
        auto v = std::to_wstring(m_carry->size.cx) + L" " + std::to_wstring(m_carry->size.cy) + L" " + std::to_wstring(GetTickCount64()) + L" " +
                 std::to_wstring((LONGLONG)m_post) + L" " + std::to_wstring(m_launched);
        // Folder windows can be processes of their own, so it is handed over this way.
        Wh_SetStringValue(NextWindow(), v.c_str());
        OpenWindow(m_path, v, m_post);
    }
    void ShowReady() {
        DWORD pid = 0;
        GetWindowThreadProcessId(m_ready, &pid);
        AllowSetForegroundWindow(pid);
        PostMessageW(std::exchange(m_ready, nullptr), Show, (WPARAM)m_post, m_carry->spot.load());
    }
    // The tab is in its new place, or never got there.
    void Answered(bool ok) {
        if (!m_carry) return;
        Wh_Log(L"new place: %s after %llu ms", ok ? L"there" : L"no", m_sent ? GetTickCount64() - m_sent : 0);
        auto view = View();
        bool window = m_carry->wholeWindow;
        int from = m_held;
        Settle();
        g_coverSince = ok ? GetTickCount64() : 1;
        if (window) {
            LetMouseGo();
            // Out of sight by now. It closes when its still has gone.
            if (ok) SetTimer(m_top, 0xFE9, (UINT)(CoverHolds + 200), [](HWND h, UINT, UINT_PTR id, DWORD) {
                KillTimer(h, id);
                PostMessageW(h, WM_CLOSE, 0, 0);
            });
            else {
                POINT p;
                GetCursorPos(&p);
                SetWindowPos(m_top, HWND_TOP, p.x - 120, p.y + 30, 0, 0, SWP_NOSIZE);
            }
        } else if (ok) CloseTab(view, from);
        else view.SelectedIndex(from);
    }

    // ---- A tab from elsewhere over this strip.
    // Where on the screen the XAML with the strip in it begins.
    bool Island(RECT& at) {
        struct Find { HWND h; RECT r; } f{nullptr, {0, LONG_MAX, 0, 0}};
        EnumChildWindows(m_top, [](HWND h, LPARAM l) -> BOOL {
            WCHAR c[80];
            RECT r;
            auto* f = (Find*)l;
            if (GetClassNameW(h, c, 80) && wcsstr(c, L"DesktopChildSiteBridge") && IsWindowVisible(h) && GetWindowRect(h, &r) && r.top < f->r.top) f->h = h, f->r = r;
            return TRUE;
        }, (LPARAM)&f);
        at = f.r;
        return f.h != nullptr;
    }
    double Origin() {
        RECT island;
        const bool found = Island(island);
        auto view = View();
        RECT o;
        GetWindowRect(m_top, &o);
        if (!found) return o.left + m_offset.x;
        const auto end = view.TransformToVisual(nullptr).TransformPoint({0, (float)view.ActualHeight()});
        SetPropW(m_top, BottomProp, (HANDLE)(INT_PTR)std::lround(island.top - o.top + end.Y * Scale(view)));
        return island.left + view.TransformToVisual(nullptr).TransformPoint({0, 0}).X * Scale(view);
    }
    void Host(int width, int x) {
        if ((m_held >= 0 && !m_torn) || !m_accept.empty() || m_sent) return;
        auto view = View();
        if (!m_hosting) {
            if (!m_torn && !m_leaving && !Gather(view)) return;
            m_hosting = true;
            m_leaving = false;
            m_origin = Origin();
            Wh_Log(L"over this strip, which begins at %d", (int)m_origin);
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
        // The one in the hand looks open, so the open one here doesn't.
        if (auto open = Open(view)) MUX::VisualStateManager::GoToState(open, L"Normal", false);
    }
    static MUXC::TabViewItem Open(MUXC::TabView const& view) {
        auto item = view.SelectedItem();
        return item ? view.ContainerFromItem(item).try_as<MUXC::TabViewItem>() : nullptr;
    }
    void Unhost() {
        if (!m_hosting) return;
        m_hosting = false;
        Pack(-1, 0);
        if (auto open = Open(View())) MUX::VisualStateManager::GoToState(open, L"Selected", false);
        if (!m_torn) m_leaving = true;
    }
    bool Accept(std::wstring path, HWND reply) {
        if (!m_hosting || path.empty() || !m_accept.empty()) return false;
        Wh_Log(L"takes %s at %d", path.c_str(), m_gap);
        m_tabs = TabsOf(m_top);
        if (m_tabs.empty()) return false;
        m_accept = path;
        m_from_ = reply;
        m_since = GetTickCount64();
        m_browsed = 0;
        m_moved = false;
        PostMessageW(m_tabs.front(), WM_COMMAND, 0xA21B, 0);  // New tab.
        return true;
    }
    // The other window's picture lies over this one until it is told.
    void TellDrawn(HWND reply, UINT after) {
        SetPropW(m_post, L"ExplorerBrowserTabs.Tell", reply);
        SetTimer(m_post, 0xFE4, after, [](HWND h, UINT, UINT_PTR id, DWORD) {
            KillTimer(h, id);
            DwmFlush();
            PostMessageW((HWND)RemovePropW(h, L"ExplorerBrowserTabs.Tell"), Done, 1, 0);
        });
    }
    // Called every frame until the new tab is there and shows the folder.
    void Welcome() {
        auto view = View();
        auto items = Items(view);
        auto finish = [&](bool ok) {
            Wh_Log(L"welcome: %d after %llu ms", ok, GetTickCount64() - m_since);
            m_accept.clear();
            Settle();
            if (!ok) return void(PostMessageW(m_from_, Done, 0, 0));
            SetForegroundWindow(m_top);
            TellDrawn(m_from_, Drawing);
        };
        if (GetTickCount64() - m_since > 5000) return finish(false);
        HWND fresh = nullptr;
        for (HWND h : TabsOf(m_top))
            if (std::find(m_tabs.begin(), m_tabs.end(), h) == m_tabs.end()) fresh = h;
        if (!fresh || items.Size() <= m_slots.size()) return;
        if (m_browsed) {
            // Until Explorer has got to the folder.
            if (GetTickCount64() - m_browsed < 1500 && _wcsicmp(FolderIn(fresh).c_str(), m_accept.c_str())) return;
            return finish(true);
        }
        if (!m_moved) {
            m_moved = true;
            int from = view.SelectedIndex(), to = std::min(m_gap, (int)items.Size() - 1);
            for (auto& s : m_slots) s.item.Translation({0, 0, 0}), s.now = s.want = 0;
            Reorder(view, from, to);
        }
        auto* b = (IShellBrowser*)SendMessageW(fresh, WM_USER + 7, 0, 0);
        PIDLIST_ABSOLUTE id = nullptr;
        if (!b || FAILED(SHParseDisplayName(m_accept.c_str(), nullptr, &id, 0, nullptr))) return;
        HRESULT ok = b->BrowseObject(id, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
        CoTaskMemFree(id);
        if (SUCCEEDED(ok)) m_browsed = GetTickCount64();
    }

    // This window was opened for a tab pulled out of another: it was made
    // unseen (see CreateWindowExW_Hook), and waits to be told where to show.
    void Arrive() {
        auto* o = (Order*)GetPropW(m_top, OrderProp);
        if (!o || o->ready) return;
        SetWindowPos(m_top, nullptr, 0, 0, o->cx, o->cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        SetTimer(m_top, 0xFE7, 250, [](HWND h, UINT, UINT_PTR id, DWORD) {
            KillTimer(h, id);
            if (auto* o = (Order*)GetPropW(h, OrderProp)) {
                o->ready = true;
                PostMessageW(o->reply, Ready, (WPARAM)GetPropW(h, StripProp), o->number);
            }
        });
    }
    void Appear(HWND reply, int x, int y) {
        SetWindowPos(m_top, HWND_TOPMOST, x, y, 0, 0, SWP_NOSIZE);
        SetWindowPos(m_top, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
        Unhide(m_top);  // Under the picture, which is always on top.
        SetForegroundWindow(m_top);
        TellDrawn(reply, DrawingAll);
    }
    HWND MakePost();

    static std::wstring FolderOf(HWND window) {
        HWND tab = FindWindowExW(window, nullptr, L"ShellTabWindowClass", nullptr);
        while (tab && !IsWindowVisible(tab)) tab = FindWindowExW(window, tab, L"ShellTabWindowClass", nullptr);
        return FolderIn(tab);
    }
    static std::wstring FolderIn(HWND tab) {
        auto* b = tab ? (IShellBrowser*)SendMessageW(tab, WM_USER + 7, 0, 0) : nullptr;
        winrt::com_ptr<IShellView> v;
        winrt::com_ptr<IPersistFolder2> f;
        PIDLIST_ABSOLUTE id = nullptr;
        std::wstring out;
        if (b && SUCCEEDED(b->QueryActiveShellView(v.put())) && v)
            if (auto fv = v.try_as<IFolderView>(); fv && SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(f.put()))) && SUCCEEDED(f->GetCurFolder(&id))) {
                PWSTR name = nullptr;
                if (SUCCEEDED(SHGetNameFromIDList(id, SIGDN_DESKTOPABSOLUTEPARSING, &name))) out = name;
                CoTaskMemFree(name);
                CoTaskMemFree(id);
            }
        return out;
    }
    void CloseTab(MUXC::TabView const& view, int index) {
        auto item = view.ContainerFromIndex(index).try_as<MUXC::TabViewItem>();
        auto cross = item ? Down<MUXC::Button>(item, L"CloseButton") : nullptr;
        Wh_Log(L"closing the old tab %d, cross %d", index, cross != nullptr);
        if (cross) MUX::Automation::Peers::ButtonAutomationPeer(cross).as<MUX::Automation::Provider::IInvokeProvider>().Invoke();
    }

    winrt::weak_ref<MUXC::TabView> m_view;
    const DWORD m_thread = GetCurrentThreadId();
    IInspectable m_pressed{nullptr}, m_movedTo{nullptr}, m_released{nullptr}, m_lost{nullptr};
    MUXC::TabViewItem m_down{nullptr}, m_holds{nullptr};  // The tab under the button, and the one that has the mouse.
    winrt::Windows::Foundation::Point m_from{}, m_seen{};  // Pressed at, last seen at.
    ULONGLONG m_openedAt = 0;  // When the held tab became the open one; 0 if it was.
    MUXC::TabViewItem m_shut{nullptr}, m_was{nullptr};  // The tab that only looks open, and the one that is.
    double m_atX = 0;
    bool m_stirred = false;
    ULONGLONG m_atSince = 0;
    ULONGLONG m_browsed = 0;  // When the new tab was sent to its folder.
    int m_next = -1, m_nextAt = 0;  // The tab to open in place of one that was pulled out.
    int m_frames = 0, m_outAt = 0;
    ULONGLONG m_letGoAt = 0;
    bool m_soon = false;
    bool m_wantsOut = false;
    std::vector<Slot> m_slots;
    int m_held = -1, m_to = -1;
    bool m_dragging = false, m_ending = false, m_torn = false, m_couldDrag = true, m_couldReorder = true;
    winrt::event_token m_tick{}, m_unloaded{};
    std::chrono::steady_clock::time_point m_last;
    HWND m_top = nullptr, m_post = nullptr, m_from_ = nullptr;
    std::unique_ptr<Carry> m_carry;
    std::wstring m_path, m_accept;
    std::vector<HWND> m_tabs;
    POINT m_offset{};
    double m_origin = 0, m_base = 0, m_room = 0, m_wantRoom = 0;
    MUXC::ListView m_list{nullptr};
    HWND m_ready = nullptr;
    DWORD m_launched = 0;
    bool m_outside = false;
    ULONGLONG m_sent = 0, m_since = 0, m_tornAt = 0;
    int m_gap = 0;
    bool m_hosting = false, m_leaving = false, m_moved = false;
};

std::mutex g_lock;
[[clang::no_destroy]] std::optional<std::vector<std::shared_ptr<Strip>>> g_strips;  // XAML isn't touched when Explorer ends.
void Strip::Gone() {
    auto me = shared_from_this();
    try {
        Detach();
    } catch (winrt::hresult_error const&) {
    }
    std::lock_guard g(g_lock);
    std::erase(*g_strips, me);
}

LRESULT CALLBACK OnPost(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_COPYDATA || (m >= Hover && m <= Dropped)) {
        std::shared_ptr<Strip> strip;
        {
            std::lock_guard g(g_lock);
            for (auto& s : *g_strips)
                if (s->Post() == h) strip = s;
        }
        return strip ? strip->Message(m, w, l) : 0;
    }
    return DefWindowProcW(h, m, w, l);
}
constexpr wchar_t PostClass[] = L"ExplorerBrowserTabsStrip";
HINSTANCE Self() {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&OnPost, &m);
    return m;
}
HWND Strip::MakePost() {
    return CreateWindowExW(0, PostClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, Self(), nullptr);
}

// A window made for a pulled-out tab isn't seen before that tab is let go. It
// never stays unseen when nobody is left to show it.
// Explorer shows the window while it is still being made, half a second before
// CreateWindowExW returns, so it is hidden from its first messages on.
thread_local bool g_hiding = false;
std::atomic<int> g_making{0};  // Windows for a held tab that are being made right now.
LRESULT CALLBACK Hiding(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && g_hiding) {
        HWND h = ((CWPSTRUCT*)l)->hwnd;
        BOOL on = TRUE;
        if (IsFolderWindow(h) && !GetPropW(h, OrderProp) &&
            SUCCEEDED(DwmSetWindowAttribute(h, DWMWA_CLOAK, &on, sizeof on)))
            g_hiding = false;
    }
    return CallNextHookEx(nullptr, code, w, l);
}
using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y, int w, int h, HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    Inside inside;
    if (!cls || IS_INTRESOURCE(cls) || _wcsicmp(cls, L"CabinetWClass")) return CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
    g_making++;  // Before the order is taken: from then on this window has to be waited for.
    Order* order = TakeOrder();
    if (!order) {
        g_making--;
        return CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
    }
    g_hiding = true;
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, Hiding, nullptr, GetCurrentThreadId());
    HWND made = CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
    DWORD error = GetLastError();
    if (hook) UnhookWindowsHookEx(hook);
    g_hiding = false;
    if (made) {
        Hide(made, order);
    } else {
        delete order;
    }
    g_making--;
    SetLastError(error);
    return made;
}

void Take(IInspectable const& sender) {
    if (g_unloading) return;
    Inside inside;
    try {
        auto view = sender ? sender.try_as<MUXC::TabView>() : nullptr;
        if (!view) return;
        std::shared_ptr<Strip> strip;
        {
            std::lock_guard g(g_lock);
            const DWORD here = GetCurrentThreadId();
            std::erase_if(*g_strips, [&](auto& s) { return s->Thread() == here && !s->Alive(); });
            for (auto& s : *g_strips)
                if (s->Thread() == here && s->Of(view)) return;
            g_strips->push_back(strip = std::make_shared<Strip>(view));
        }
        strip->Attach();
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"can't attach: %08X %s", (unsigned)e.code(), e.message().c_str());
    }
}

// Loaded is for new windows. The others reach those that were open before the
// mod was: a click on a tab gives focus, and a drag of Explorer's own is refused.
using Event_t = void(WINAPI*)(void*, IInspectable const&, IInspectable const&);
Event_t Loaded_Original, Focus_Original, Selected_Original, Starting_Original;
void WINAPI Loaded_Hook(void* self, IInspectable const& sender, IInspectable const& args) {
    Inside inside;
    Loaded_Original(self, sender, args);
    Take(sender);
}
void WINAPI Focus_Hook(void* self, IInspectable const& sender, IInspectable const& args) {
    Inside inside;
    Focus_Original(self, sender, args);
    Take(sender);
}
void WINAPI Selected_Hook(void* self, IInspectable const& sender, IInspectable const& args) {
    Inside inside;
    Selected_Original(self, sender, args);
    Take(sender);
}
void WINAPI Starting_Hook(void* self, IInspectable const& sender, IInspectable const& args) {
    Inside inside;
    Starting_Original(self, sender, args);
    Wh_Log(L"Explorer's own drag began");
    Take(sender);
}

std::atomic<bool> g_hooked = false;
bool HookTabs(HMODULE module) {
    if (g_hooked.exchange(true)) return false;
    // FileExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::FileExplorerTabControl::TabView_Loaded(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Microsoft::UI::Xaml::RoutedEventArgs const &))"}, &Loaded_Original, Loaded_Hook},
        {{LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::FileExplorerTabControl::TabView_GotFocus(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Microsoft::UI::Xaml::RoutedEventArgs const &))"}, &Focus_Original, Focus_Hook, true},
        {{LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::FileExplorerTabControl::TabView_SelectionChanged(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Microsoft::UI::Xaml::Controls::SelectionChangedEventArgs const &))"}, &Selected_Original, Selected_Hook, true},
        {{LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::FileExplorerTabControl::TabView_TabDragStarting(struct winrt::Microsoft::UI::Xaml::Controls::TabView const &,struct winrt::Microsoft::UI::Xaml::Controls::TabViewTabDragStartingEventArgs const &))"}, &Starting_Original, Starting_Hook, true},
    };
    bool ok = HookSymbols(module, hooks, ARRAYSIZE(hooks));
    Wh_Log(L"tab strip hook: %d, for open windows %d %d %d", ok, Focus_Original != nullptr, Selected_Original != nullptr, Starting_Original != nullptr);
    return ok;
}
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    Inside inside;
    HMODULE m = LoadLibraryExW_Original(name, file, flags);
    if (m && !g_hooked && !g_unloading && !(flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)) && GetModuleHandleW(L"FileExplorerExtensions.dll") == m)
        if (HookTabs(m)) Wh_ApplyHookOperations();
    return m;
}

BOOL Wh_ModInit() {
    g_strips.emplace();
    WNDCLASSW c{};
    c.lpfnWndProc = OnPost;
    c.hInstance = Self();
    c.lpszClassName = PostClass;
    if (!RegisterClassW(&c)) {
        Wh_Log(L"no window class: %lu", GetLastError());
        return FALSE;
    }
    if (HMODULE m = GetModuleHandleW(L"FileExplorerExtensions.dll")) HookTabs(m);
    auto load = (LoadLibraryExW_t)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(load, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
    return TRUE;
}
void Wh_ModBeforeUninit() { g_unloading = true; }

// Everything of ours on this thread lets go: strips, timers, stills, and windows
// that wait unseen. False while code of ours is further up the stack.
bool LetGoHere() {
    if (g_inside) return false;
    const DWORD here = GetCurrentThreadId();
    std::vector<std::shared_ptr<Strip>> mine;
    {
        std::lock_guard g(g_lock);
        for (auto& s : *g_strips)
            if (s->Thread() == here) mine.push_back(s);
        std::erase_if(*g_strips, [&](auto& s) { return s->Thread() == here; });
    }
    for (auto& s : mine) {
        try {
            s->Detach();
        } catch (...) {
        }
    }
    Uncover();
    EnumThreadWindows(here, [](HWND h, LPARAM) -> BOOL {
        if (!IsFolderWindow(h)) return TRUE;
        KillTimer(h, 0xFE6);
        KillTimer(h, 0xFE7);
        if (GetPropW(h, OrderProp)) {
            // Made for a tab that is still where it was, so it isn't needed. A spare
            // window that Explorer hasn't shown stays, as it was.
            // Seen again first: one that is still being made may not close.
            const bool shown = IsWindowVisible(h);
            Unhide(h);
            if (shown) PostMessageW(h, WM_CLOSE, 0, 0);
        }
        // Its only tab went to another window, so it was about to close.
        if (KillTimer(h, 0xFE9)) PostMessageW(h, WM_CLOSE, 0, 0);
        return TRUE;
    }, 0);
    return true;
}
void LetGoEverywhere() {
    std::vector<HWND> windows;
    EnumWindows([](HWND h, LPARAM l) -> BOOL {
        DWORD pid = 0;
        if (GetWindowThreadProcessId(h, &pid) && pid == GetCurrentProcessId() && IsFolderWindow(h)) ((std::vector<HWND>*)l)->push_back(h);
        return TRUE;
    }, (LPARAM)&windows);
    {
        std::lock_guard g(g_lock);
        for (auto& s : *g_strips)
            if (s->Post()) windows.push_back(s->Post());
    }
    for (HWND h : windows) {
        bool done = false;
        while (!done && OnThreadOf(h, [](void* done) { *(bool*)done = LetGoHere(); }, &done) && !done) Sleep(20);
    }
}
// The hooks are gone by now, so nothing new begins. Nothing here is waited for by
// a thread of Explorer, so these can wait as long as it takes.
void Wh_ModUninit() {
    LetGoEverywhere();
    // Every strip is detached by now, so nothing opens another window.
    std::vector<HANDLE> openers;
    {
        std::lock_guard g(g_openersLock);
        openers.swap(g_openers);
    }
    for (HANDLE h : openers) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
    }
    // One of those may have been on its way, on a thread that wasn't there before.
    while (g_making) Sleep(20);
    LetGoEverywhere();
    g_strips.reset();
    UnregisterClassW(PostClass, Self());
}
