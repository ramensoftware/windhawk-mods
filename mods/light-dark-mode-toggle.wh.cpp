// ==WindhawkMod==
// @id              light-dark-mode-toggle
// @name            Light/Dark Mode Toggle
// @description     Switch between light and dark mode with one click from the system tray.
// @version         1.0
// @author          sidzzv
// @github          https://github.com/sidzzv
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdiplus -lgdi32 -ladvapi32 -lshell32 -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Light/Dark Mode Toggle
Switch Windows 11 between light and dark mode with one click, right from the system tray.

## Features
* **One-click switching:** changes both Windows and app themes.
* **Four tray styles:** toggle switch, toggle switch with sun and moon, two buttons, or a single button.
* **Right-click menu:** change the style or open Windows color settings.

## Usage
Enable the mod, then left-click the switch to change modes. With Two buttons, click the sun or the moon. Right-click the toggle (or open the mod's **Settings** tab) to change the style.

## How it differs from similar mods
Theme Toggler Tray uses a notification area icon, and Auto Theme Switcher uses a
schedule or hotkey. This mod adds an animated switch inside the Windows 11 tray,
with four styles.

## Where to find it
![Where to find the toggle](https://i.imgur.com/cd87fLP.png)

## Button modes
![The four toggle styles](https://i.imgur.com/1u9dqhx.png)

## Note
* Designed for **Windows 11**. Is not compatible with any other devices at the moment.
* Changes the Windows light/dark theme settings in the registry. The chosen theme stays after the mod is disabled.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>
#include <unknwn.h>
#include <robuffer.h>
#include <shellapi.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <optional>
#include <vector>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
using std::min; using std::max;
#include <gdiplus.h>
using namespace Gdiplus;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
using winrt::Windows::UI::Core::CoreDispatcher;
using winrt::Windows::UI::Core::CoreDispatcherPriority;

#define KEY_THEME L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"
#define MSG_TOGGLE  (WM_APP + 10)
#define MSG_STYLE   (WM_APP + 11)
#define MSG_ANIMATE (WM_APP + 12)
#define MSG_LOST    (WM_APP + 13)
#define SCALE .75f   // the control is drawn at 75% of its design size

// Worker thread state
HANDLE g_thread; DWORD g_tid;
std::atomic<int> g_style{1};
float g_width;                           // eases toward the style's width
ULONGLONG g_changed;                     // when the style last changed, for the fade
float g_kw = 12, g_kh = 12;              // knob size
bool g_light, g_pending;
ULONGLONG g_animStart, g_clicked;
UINT_PTR g_animTimer, g_retryTimer;
std::atomic<bool> g_hover, g_press, g_attached, g_stop;

// Set by Attach on the taskbar thread while the worker is blocked waiting for it,
// so no lock is needed.
[[clang::no_destroy]] CoreDispatcher g_disp{nullptr};
[[clang::no_destroy]] winrt::weak_ref<wuxc::Panel> g_grid;

// Taskbar UI thread only
struct TrayUi {
    wuxc::Border button{nullptr};
    wuxc::Image image{nullptr};
    wuxc::MenuFlyout menu{nullptr};
    std::vector<wuxc::MenuFlyoutItem::Click_revoker> menuClicks;
    wux::UIElement::Tapped_revoker tap;
    wux::UIElement::RightTapped_revoker rtap;
    wux::UIElement::PointerEntered_revoker in;
    wux::UIElement::PointerExited_revoker out;
    wux::UIElement::PointerPressed_revoker down;
    wux::UIElement::PointerReleased_revoker up;
    wux::FrameworkElement::Unloaded_revoker unloaded;
    wux::XamlRoot::Changed_revoker rootChanged;
};
[[clang::no_destroy]] std::optional<TrayUi> g_ui;

void Post(UINT msg, WPARAM wp = 0) { PostThreadMessageW(g_tid, msg, wp, 0); }

bool ReadLight() {
    DWORD v = 1, n = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, KEY_THEME, L"SystemUsesLightTheme",
                 RRF_RT_REG_DWORD, 0, &v, &n);
    return v != 0;
}
// Telling every window can take a while, so it runs on its own thread.
std::vector<HANDLE> g_notify;            // worker thread, then unload
DWORD WINAPI Notify(void*) {
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
        (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 200, nullptr);
    return 0;
}
void SetTheme(bool light) {
    DWORD v = light;
    RegSetKeyValueW(HKEY_CURRENT_USER, KEY_THEME, L"AppsUseLightTheme", REG_DWORD, &v, sizeof(v));
    RegSetKeyValueW(HKEY_CURRENT_USER, KEY_THEME, L"SystemUsesLightTheme", REG_DWORD, &v, sizeof(v));
    for (auto it = g_notify.begin(); it != g_notify.end();) {   // drop finished ones
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) { CloseHandle(*it); it = g_notify.erase(it); }
        else ++it;
    }
    if (HANDLE t = CreateThread(nullptr, 0, Notify, nullptr, 0, nullptr)) g_notify.push_back(t);
}

// ---- Drawing ----
// Windows 11 style switch, 40 x 20. On (knob right) means light mode.
void Switch(Graphics& g, REAL x, Color ink) {
    REAL p = min(1.f, (GetTickCount64() - g_animStart) / 250.f);
    REAL c = cbrtf(p), move = c * c * (3 - 2 * c);
    REAL t = g_light ? move : 1 - move;
    GraphicsPath track;
    track.AddArc(x + .75f, 10.75f, 18.5f, 18.5f, 90, 180);
    track.AddArc(x + 20.75f, 10.75f, 18.5f, 18.5f, 270, 180);
    track.CloseFigure();
    Pen line(ink, 1.5f);
    g.DrawPath(&line, &track);
    REAL w = g_kw, h = g_kh, cx = x + 10 + 20 * t;
    cx = max(x + 3 + w / 2, min(x + 37 - w / 2, cx));
    SolidBrush knob(ink);
    g.FillEllipse(&knob, cx - w / 2, 20 - h / 2, w, h);
}
void Rounded(Graphics& g, RectF r, Color fill, Color line) {
    GraphicsPath p; REAL d = 8;
    p.AddArc(r.X, r.Y, d, d, 180, 90);
    p.AddArc(r.GetRight() - d, r.Y, d, d, 270, 90);
    p.AddArc(r.GetRight() - d, r.GetBottom() - d, d, d, 0, 90);
    p.AddArc(r.X, r.GetBottom() - d, d, d, 90, 90);
    p.CloseFigure();
    SolidBrush b(fill); Pen pen(line, 1);
    g.FillPath(&b, &p); g.DrawPath(&pen, &p);
}
// Thin line icons, matching the Windows 11 tray.
void Sun(Graphics& g, REAL x, REAL y, Color c) {
    Pen pen(c, 1.4f);
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    g.DrawEllipse(&pen, x - 3.8f, y - 3.8f, 7.6f, 7.6f);
    for (int i = 0; i < 8; i++) {
        REAL a = i * 0.785398f;
        g.DrawLine(&pen, x + cosf(a) * 6.5f, y + sinf(a) * 6.5f,
                   x + cosf(a) * 8.8f, y + sinf(a) * 8.8f);
    }
}
// flip = true puts the opening at the upper left.
void Moon(Graphics& g, REAL x, REAL y, Color c, bool flip) {
    GraphicsPath p;
    p.AddArc(-8.f, -8.f, 16.f, 16.f, 14.3f, 241.4f);
    p.AddArc(-2.5f, -12.5f, 15.f, 15.f, 201.5f, -133.f);
    p.CloseFigure();
    Pen pen(c, 1.4f);
    pen.SetLineJoin(LineJoinRound);
    GraphicsState state = g.Save();
    g.TranslateTransform(x, y);
    if (flip) g.ScaleTransform(-1, 1);
    g.DrawPath(&pen, &p);
    g.Restore(state);
}
// 0 = icons + switch, 1 = switch, 2 = button, 3 = two buttons
int Width() { int w[] = {100, 54, 42, 78}; return w[g_style]; }

// ---- Right-click menu (taskbar UI thread) ----
void CloseMenu() {
    if (!g_ui) return;
    if (g_ui->menu) g_ui->menu.Hide();
    g_ui->menuClicks.clear();
    g_ui->menu = nullptr;
}
void ShowMenu() {
    if (!g_ui) return;
    CloseMenu();
    auto& menu = g_ui->menu = wuxc::MenuFlyout();
    // Lets the menu extend above the taskbar, like the Start button's menu.
    menu.ShouldConstrainToRootBounds(false);
    menu.Placement(wuxc::Primitives::FlyoutPlacementMode::Top);
    struct { PCWSTR name; int style; } const styles[] = {
        {L"Toggle switch", 1}, {L"Toggle switch (sun and moon)", 0},
        {L"Two buttons", 3}, {L"Button", 2}};
    for (auto const& choice : styles) {
        wuxc::ToggleMenuFlyoutItem item;
        item.Text(choice.name);
        item.IsChecked(choice.style == g_style);
        wuxc::MenuFlyoutItem base = item;
        g_ui->menuClicks.push_back(base.Click(winrt::auto_revoke,
            [style = choice.style](auto const&, auto const&) { Post(MSG_STYLE, style); }));
        menu.Items().Append(item);
    }
    menu.Items().Append(wuxc::MenuFlyoutSeparator());
    wuxc::MenuFlyoutItem settings;
    settings.Text(L"Windows color settings");
    g_ui->menuClicks.push_back(settings.Click(winrt::auto_revoke, [](auto const&, auto const&) {
        ShellExecuteW(nullptr, L"open", L"ms-settings:colors", nullptr, nullptr, SW_SHOWNORMAL);
    }));
    menu.Items().Append(settings);
    // So that clicking elsewhere closes the menu.
    SetForegroundWindow(FindWindowW(L"Shell_TrayWnd", nullptr));
    menu.ShowAt(g_ui->button);
}

// ---- Tray control (taskbar UI thread) ----
bool Contains(wuxc::Panel const& grid) {
    uint32_t i;
    return g_ui && g_ui->button && grid.Children().IndexOf(g_ui->button, i);
}
// Removes the button from the grid if it is there, and always releases everything.
void Detach(wuxc::Panel const& grid) {
    if (!g_ui) return;
    try {
        CloseMenu();
        uint32_t i;
        if (grid && g_ui->button && grid.Children().IndexOf(g_ui->button, i)) {
            auto columns = grid.try_as<wuxc::Grid>();
            int column = wuxc::Grid::GetColumn(g_ui->button);
            grid.Children().RemoveAt(i);
            if (columns && column < (int)columns.ColumnDefinitions().Size()) {
                bool shared = false;
                for (auto const& child : grid.Children())
                    if (auto item = child.try_as<wux::FrameworkElement>())
                        shared |= wuxc::Grid::GetColumn(item) == column;
                if (!shared) {
                    columns.ColumnDefinitions().RemoveAt(column);
                    for (auto const& child : grid.Children()) {
                        auto item = child.try_as<wux::FrameworkElement>();
                        if (item && wuxc::Grid::GetColumn(item) > column)
                            wuxc::Grid::SetColumn(item, wuxc::Grid::GetColumn(item) - 1);
                    }
                }
            }
        }
    } catch (...) { Wh_Log(L"Remove failed"); }
    g_ui.reset();
}
void Insert(wuxc::Panel const& grid) {
    auto& ui = g_ui.emplace();
    ui.image = wuxc::Image();
    ui.image.Stretch(wux::Media::Stretch::Fill);
    ui.button = wuxc::Border();
    ui.button.Name(L"ThemeSwitch");
    ui.button.Child(ui.image);
    ui.button.Margin({6, 0, 6, 3});
    ui.button.Background(wux::Media::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));
    ui.button.VerticalAlignment(wux::VerticalAlignment::Center);
    auto columns = grid.try_as<wuxc::Grid>();
    if (columns && columns.ColumnDefinitions().Size()) {
        // A column of its own, just left of the notification icons.
        int column = -1;
        for (auto const& child : grid.Children()) {
            auto item = child.try_as<wux::FrameworkElement>();
            if (item && (item.Name() == L"NotifyIconStack" || item.Name() == L"NotificationAreaIcons")) {
                int c = wuxc::Grid::GetColumn(item);
                column = column < 0 ? c : min(column, c);
            }
        }
        column = max(column, 0);
        wuxc::ColumnDefinition definition;
        definition.Width(wux::GridLengthHelper::Auto());
        columns.ColumnDefinitions().InsertAt(column, definition);
        for (auto const& child : grid.Children()) {
            auto item = child.try_as<wux::FrameworkElement>();
            if (item && wuxc::Grid::GetColumn(item) >= column)
                wuxc::Grid::SetColumn(item, wuxc::Grid::GetColumn(item) + 1);
        }
        wuxc::Grid::SetColumn(ui.button, column);
        grid.Children().Append(ui.button);
    } else {
        grid.Children().InsertAt(0, ui.button);
    }
    ui.in = ui.button.PointerEntered(winrt::auto_revoke, [](auto const&, auto const&) {
        g_hover = true; Post(MSG_ANIMATE);
    });
    ui.out = ui.button.PointerExited(winrt::auto_revoke, [](auto const&, auto const&) {
        g_hover = g_press = false; Post(MSG_ANIMATE);
    });
    ui.down = ui.button.PointerPressed(winrt::auto_revoke, [](auto const&, wux::Input::PointerRoutedEventArgs const& e) {
        if (g_ui && e.GetCurrentPoint(g_ui->button).Properties().IsLeftButtonPressed()) {
            g_press = true; Post(MSG_ANIMATE);
        }
    });
    ui.up = ui.button.PointerReleased(winrt::auto_revoke, [](auto const&, auto const&) {
        g_press = false; Post(MSG_ANIMATE);
    });
    ui.tap = ui.button.Tapped(winrt::auto_revoke, [](auto const&, wux::Input::TappedRoutedEventArgs const& e) {
        if (g_ui) Post(MSG_TOGGLE, (WPARAM)(int)e.GetPosition(g_ui->image).X);
        e.Handled(true);
    });
    ui.rtap = ui.button.RightTapped(winrt::auto_revoke, [](auto const&, wux::Input::RightTappedRoutedEventArgs const& e) {
        e.Handled(true);
        try { ShowMenu(); } catch (...) { Wh_Log(L"Menu failed"); }
    });
    // Windows rebuilt the tray: find the new one.
    ui.unloaded = ui.button.Unloaded(winrt::auto_revoke, [](auto const&, auto const&) {
        g_attached = false; Post(MSG_LOST);
    });
    // Redraw after a display scale change.
    if (auto root = grid.XamlRoot())
        ui.rootChanged = root.Changed(winrt::auto_revoke, [](auto const&, auto const&) { Post(MSG_ANIMATE); });
}

// ---- Find the existing XAML tree, no Explorer restart needed ----
void* CTaskBand_Site_vftable;
void* (WINAPI* GetTaskbarHost)(void*, void*);
int (WINAPI* FrameHeight)(void*);
void (WINAPI* Decref)(void*);

// Offset of the XAML element inside TaskbarHost, read from FrameHeight's code.
size_t ElementOffset() {
    size_t offset = 0x10;
#if defined(_M_X64)
    // sub rsp, XX; add rcx, XX
    const BYTE* c = (const BYTE*)FrameHeight;
    if (c[0] == 0x48 && c[1] == 0x83 && c[2] == 0xEC && c[4] == 0x48 && c[5] == 0x83 &&
        c[6] == 0xC1 && c[7] <= 0x7F) offset = c[7];
    else Wh_Log(L"Using default element offset");
#elif defined(_M_ARM64)
    // ldr x8, [x0, #XX]!
    const DWORD* code = (const DWORD*)FrameHeight;
    for (int i = 0; i < 8; i++)
        if ((code[i] & 0xFFF00FFF) == 0xF8400C08) return (code[i] >> 12) & 0xFF;
    Wh_Log(L"Using default element offset");
#endif
    return offset;
}
wux::XamlRoot TaskbarXamlRoot(HWND tb) {
    HWND sw = (HWND)GetPropW(tb, L"TaskbandHWND");
    void** band = sw ? (void**)GetWindowLongPtrW(sw, 0) : nullptr;
    if (!band) return nullptr;
    for (int i = 0; *band != CTaskBand_Site_vftable; i++, band++)
        if (i == 20) return nullptr;
    void* host[2]{};
    GetTaskbarHost(band, host);
    wux::XamlRoot root{nullptr};
    if (host[0]) {
        IUnknown* unknown = *(IUnknown**)((BYTE*)host[0] + ElementOffset());
        wux::FrameworkElement element{nullptr};
        if (unknown)
            unknown->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(element));
        if (element) root = element.XamlRoot();
    }
    if (host[1]) Decref(host[1]);
    return root;
}
wuxc::Panel Find(wux::DependencyObject const& node) {
    auto panel = node.try_as<wuxc::Panel>();
    if (panel && panel.Name() == L"SystemTrayFrameGrid") return panel;
    int count = wux::Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++)
        if (auto found = Find(wux::Media::VisualTreeHelper::GetChild(node, i))) return found;
    return nullptr;
}
void Attach() {   // runs on the taskbar thread
    try {
        auto root = TaskbarXamlRoot(FindWindowW(L"Shell_TrayWnd", nullptr));
        if (!root || !root.Content()) { Wh_Log(L"No taskbar XamlRoot"); return; }
        auto grid = Find(root.Content());
        if (!grid) { Wh_Log(L"SystemTrayFrameGrid not found"); return; }
        g_grid = grid;
        g_disp = grid.Dispatcher();
        g_attached = true;
    } catch (...) { Wh_Log(L"Attach failed"); }
}
void RunOnTaskbar(HWND tb, void (*proc)()) {
    static const UINT msg = RegisterWindowMessageW(L"ThemeSwitch_Run");
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, [](int code, WPARAM wp, LPARAM lp) -> LRESULT {
        if (code == HC_ACTION) {
            auto call = (const CWPSTRUCT*)lp;
            if (call->message == msg) ((void (*)())call->lParam)();
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }, nullptr, GetWindowThreadProcessId(tb, nullptr));
    if (!hook) return;
    SendMessageW(tb, msg, 0, (LPARAM)proc);
    UnhookWindowsHookEx(hook);
}

// ---- Rendering (worker thread) ----
void Render() {
    if (!g_attached || !g_disp) return;
    HWND tb = FindWindowW(L"Shell_TrayWnd", nullptr);
    float s = GetDpiForWindow(tb) / 96.f;
    if (!s) s = 1;
    if (!g_width) g_width = (float)Width();
    int w = (int)(g_width * SCALE * s), h = (int)(40 * SCALE * s);
    std::vector<uint8_t> px((size_t)w * h * 4);
    {
        Bitmap bmp(w, h, w * 4, PixelFormat32bppPARGB, px.data());
        Graphics g(&bmp);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.ScaleTransform(s * SCALE, s * SCALE);
        g.TranslateTransform((g_width - Width()) / 2, 0);
        Color ink = g_light ? Color(255, 27, 27, 27) : Color(255, 255, 255, 255);
        if (g_style != 0) g.TranslateTransform(3, 0);
        if (g_style == 0) {
            Moon(g, 15, 20, ink, true); Switch(g, 29, ink); Sun(g, 85, 20, ink);
        } else if (g_style == 1) {
            Switch(g, 4, ink);
        } else if (g_style == 2) {
            if (g_light) Sun(g, 18, 20, ink); else Moon(g, 18, 20, ink, true);
        } else {
            RectF sel(g_light ? 2.f : 38.f, 4, 32, 32);
            BYTE v = g_light ? 0 : 255;
            Rounded(g, sel, Color(16, v, v, v), Color(28, v, v, v));
            Sun(g, 18, 20, ink); Moon(g, 54, 20, ink, false);
        }
    }
    double width = g_width * SCALE;
    double opacity = .25 + .75 * min(1.f, (GetTickCount64() - g_changed) / 250.f);
    try {
        g_disp.RunAsync(CoreDispatcherPriority::Normal, [=, weak = g_grid] {
            try {
                auto grid = weak.get();
                if (!grid) { g_attached = false; Post(MSG_LOST); return; }
                if (!Contains(grid)) { Detach(nullptr); Insert(grid); }
                wux::Media::Imaging::WriteableBitmap bitmap(w, h);
                uint8_t* out = nullptr;
                bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>()->Buffer(&out);
                memcpy(out, px.data(), px.size());
                bitmap.Invalidate();
                g_ui->image.Source(bitmap);
                g_ui->image.Width(width);
                g_ui->image.Height(40 * SCALE);
                g_ui->image.Opacity(opacity);
            } catch (...) { g_attached = false; Post(MSG_LOST); Wh_Log(L"Tray update failed"); }
        });
    } catch (...) { g_attached = false; Post(MSG_LOST); }
}

// ---- Worker thread ----
void StartAnimation() {
    if (!g_animTimer) g_animTimer = SetTimer(nullptr, 0, 16, nullptr);
}
void TryAttach() {
    HWND tb = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (tb) GetWindowThreadProcessId(tb, &pid);
    if (pid == GetCurrentProcessId()) RunOnTaskbar(tb, Attach);
    if (g_attached) {
        if (g_retryTimer) { KillTimer(nullptr, g_retryTimer); g_retryTimer = 0; }
        Render();
    } else if (!g_retryTimer) {
        g_retryTimer = SetTimer(nullptr, 0, 1000, nullptr);
    }
}
// One animation frame. The timer stops once everything has settled.
void Animate() {
    ULONGLONG t = GetTickCount64();
    if (g_pending && t - g_clicked >= 280) {   // let the knob land first
        g_pending = false;
        SetTheme(g_light);
        g_light = ReadLight();
    }
    REAL tw = g_press ? 17.f : g_hover ? 14.f : 12.f, th = g_press || g_hover ? 14.f : 12.f;
    g_kw += (tw - g_kw) * .45f; g_kh += (th - g_kh) * .45f;
    if (fabsf(tw - g_kw) < .1f) g_kw = tw;
    if (fabsf(th - g_kh) < .1f) g_kh = th;
    float target = (float)Width();
    if (!g_width) g_width = target;
    g_width += (target - g_width) * .22f;
    if (fabsf(target - g_width) < .6f) g_width = target;
    Render();
    if (!g_pending && g_kw == tw && g_kh == th && g_width == target &&
        t - g_changed >= 280 && t - g_animStart >= 300) {
        KillTimer(nullptr, g_animTimer);
        g_animTimer = 0;
    }
}
// x = where the tray item was clicked.
void Toggle(int x) {
    x = (int)(x / SCALE);
    bool want = g_style == 3 ? x < 39 : !g_light;
    if (want == g_light || g_pending) return;
    g_light = want;
    g_pending = true;
    g_animStart = g_clicked = GetTickCount64();
    StartAnimation();
}
void OnThemeChanged() {
    bool now = ReadLight();
    if (g_pending || now == g_light) return;
    g_light = now;
    g_animStart = GetTickCount64();
    StartAnimation();
}
void Handle(MSG const& msg) {
    if (msg.message == WM_TIMER && g_animTimer && msg.wParam == g_animTimer) Animate();
    else if (msg.message == WM_TIMER && g_retryTimer && msg.wParam == g_retryTimer) TryAttach();
    else if (msg.message == MSG_TOGGLE) Toggle((int)msg.wParam);
    else if (msg.message == MSG_ANIMATE) StartAnimation();
    else if (msg.message == MSG_LOST) {   // retry after a second, never in a tight loop
        if (!g_retryTimer) g_retryTimer = SetTimer(nullptr, 0, 1000, nullptr);
    }
    else if (msg.message == MSG_STYLE && (int)msg.wParam != g_style) {
        g_style = (int)msg.wParam;
        Wh_SetIntValue(L"Style", g_style);
        g_changed = GetTickCount64();
        StartAnimation();
    }
}
DWORD WINAPI Run(void*) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);   // create the queue
    winrt::init_apartment();
    ULONG_PTR token; GdiplusStartupInput in;
    GdiplusStartup(&token, &in, nullptr);
    g_style = max(0, min(3, (int)Wh_GetIntValue(L"Style", 1)));

    HANDLE changed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HKEY key = nullptr;
    RegOpenKeyExW(HKEY_CURRENT_USER, KEY_THEME, 0, KEY_NOTIFY, &key);
    auto watch = [&] {
        if (key) RegNotifyChangeKeyValue(key, FALSE, REG_NOTIFY_CHANGE_LAST_SET, changed, TRUE);
    };
    watch();
    g_light = ReadLight();
    TryAttach();

    while (!g_stop) {
        DWORD wait = MsgWaitForMultipleObjectsEx(1, &changed, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait == WAIT_OBJECT_0) {
            watch();
            OnThemeChanged();
        } else if (wait != WAIT_OBJECT_0 + 1) {
            break;
        }
        while (!g_stop && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) { g_stop = true; break; }
            if (!msg.hwnd) Handle(msg);
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (g_animTimer) KillTimer(nullptr, g_animTimer);
    if (g_retryTimer) KillTimer(nullptr, g_retryTimer);
    if (key) RegCloseKey(key);
    CloseHandle(changed);
    GdiplusShutdown(token);
    return 0;
}

BOOL Wh_ModInit() {
    HMODULE m = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, (void**)&CTaskBand_Site_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"}, (void**)&GetTaskbarHost},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, (void**)&FrameHeight},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, (void**)&Decref},
    };
    if (!m || !WindhawkUtils::HookSymbols(m, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"Symbols failed");
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, Run, nullptr, 0, &g_tid);
    return g_thread != nullptr;
}
void Wh_ModUninit() {
    g_stop = true;
    PostThreadMessageW(g_tid, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    // The mod must not unload while one of these is still running.
    for (HANDLE t : g_notify) { WaitForSingleObject(t, INFINITE); CloseHandle(t); }
    g_notify.clear();
    if (g_disp) {   // remove the switch and drop event handlers
        HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        try {
            // Same priority as Render, so earlier updates run first.
            g_disp.RunAsync(CoreDispatcherPriority::Normal, [done] {
                try { Detach(g_grid.get()); } catch (...) {}
                g_grid = nullptr;
                SetEvent(done);
            });
            WaitForSingleObject(done, INFINITE);
        } catch (...) {}
        CloseHandle(done);
        g_disp = nullptr;
    }
}
