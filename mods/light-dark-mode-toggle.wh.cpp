// ==WindhawkMod==
// @id              light-dark-mode-toggle
// @name            Light/Dark Mode Toggle
// @description     Switch between light and dark mode with one click from the system tray.
// @version         1.0
// @author          sidzzv
// @github          https://github.com/sidzzv
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdiplus -lgdi32 -ladvapi32 -lshell32 -lcomdlg32 -ldwmapi -lole32 -loleaut32 -lruntimeobject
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
Enable the mod, then left-click the switch to change modes. With Two buttons, click the sun or the moon. Right-click to change the style.

## Where to find it
![Where to find the toggle](https://i.imgur.com/cd87fLP.png)

## Button modes
![The four toggle styles](https://i.imgur.com/1u9dqhx.png)

## Note
Changes the Windows light/dark theme settings in the registry, and saves your chosen style there.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>
#include <windowsx.h>
#include <unknwn.h>
#include <robuffer.h>
#include <shellapi.h>
#include <commdlg.h>
#include <string>
#include <dwmapi.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>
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
#define KEY_SELF  L"Software\\TaskbarThemeSwitch"
#define MSG_TOGGLE  (WM_APP + 10)
#define MSG_STYLE   (WM_APP + 11)
#define MSG_WALLS   (WM_APP + 12)
#define KEY_SYNC    L"Software\\ThemeWallpaperSync"

HANDLE g_thread; DWORD g_tid;
HWND g_cfg;
int g_style = 1;
#define SMALL .75f                       // fixed size
float g_width;                           // eases toward the style's width
bool g_moving;
ULONGLONG g_changed;                     // when the style last changed, for the fade
std::wstring g_thumbPath[2];             // worker thread only
Bitmap* g_thumb[2];
int g_over;                              // hovered preview (10 or 11), or 0
float g_kw = 12, g_kh = 12;              // knob size, eased each tick
std::atomic<bool> g_hover, g_press;
bool g_light, g_pending, g_toApply, g_symbols;
ULONGLONG g_animStart, g_clicked;
std::vector<std::pair<RectF, int>> g_hits;
std::atomic<bool> g_inTray, g_stop;
std::mutex g_lock;
CoreDispatcher g_disp{nullptr};
winrt::weak_ref<wuxc::Panel> g_grid;

// Taskbar UI thread only
wuxc::Border g_button{nullptr};
wuxc::Image g_image{nullptr};
wux::UIElement::Tapped_revoker g_tap;
wux::UIElement::RightTapped_revoker g_rtap;
wux::UIElement::PointerEntered_revoker g_in;
wux::UIElement::PointerExited_revoker g_out;
wux::UIElement::PointerPressed_revoker g_down;
wux::UIElement::PointerReleased_revoker g_up;
wuxc::MenuFlyout g_menu{nullptr};
std::vector<wuxc::MenuFlyoutItem::Click_revoker> g_menuClicks;

DWORD RegNum(PCWSTR key, PCWSTR name, DWORD def) {
    DWORD v = def, n = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, key, name, RRF_RT_REG_DWORD, 0, &v, &n);
    return v;
}
void RegPut(PCWSTR key, PCWSTR name, DWORD v) {
    RegSetKeyValueW(HKEY_CURRENT_USER, key, name, REG_DWORD, &v, sizeof(v));
}
// The wallpaper mod's window exists only while that mod is enabled.
HWND Sync() { return nullptr; }  // wallpaper support comes in a later version
std::wstring RegStr(PCWSTR name) {
    WCHAR b[MAX_PATH] = L""; DWORD n = sizeof(b);
    RegGetValueW(HKEY_CURRENT_USER, KEY_SYNC, name, RRF_RT_REG_SZ, 0, b, &n);
    return b;
}
// Telling every window can take a while, so it runs on its own thread.
std::vector<HANDLE> g_notify;            // worker thread, then unload
DWORD WINAPI Notify(void*) {
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
        (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 200, nullptr);
    return 0;
}
void SetTheme(bool light) {
    RegPut(KEY_THEME, L"AppsUseLightTheme", light);
    RegPut(KEY_THEME, L"SystemUsesLightTheme", light);
    for (auto it = g_notify.begin(); it != g_notify.end();) {   // drop finished ones
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) { CloseHandle(*it); it = g_notify.erase(it); }
        else ++it;
    }
    if (HANDLE t = CreateThread(nullptr, 0, Notify, nullptr, 0, nullptr)) g_notify.push_back(t);
}

// ---- Drawing ----
// Windows 11 style switch, 40 x 20. On (knob right) means light mode.
// The knob slides on the fast-out curve (0,0,0,1), grows on hover and
// stretches while pressed.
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

void Rounded(Graphics& g, RectF r, Color fill, Color line);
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
    if (g_menu) g_menu.Hide();
    g_menuClicks.clear();
    g_menu = nullptr;
}
void ShowMenu() {
    CloseMenu();
    g_menu = wuxc::MenuFlyout();
    // Lets the menu extend above the taskbar, like the Start button's menu.
    g_menu.ShouldConstrainToRootBounds(false);
    g_menu.Placement(wuxc::Primitives::FlyoutPlacementMode::Top);
    // The four styles, with a check mark on the current one.
    int current = (int)RegNum(KEY_SELF, L"Style", 1);
    struct { PCWSTR name; int style; } const styles[] = {
        {L"Toggle switch", 1}, {L"Toggle switch (sun and moon)", 0},
        {L"Two buttons", 3}, {L"Button", 2}};
    for (auto const& choice : styles) {
        wuxc::ToggleMenuFlyoutItem item;
        item.Text(choice.name);
        item.IsChecked(choice.style == current);
        wuxc::MenuFlyoutItem base = item;
        g_menuClicks.push_back(base.Click(winrt::auto_revoke,
            [style = choice.style](auto const&, auto const&) {
                PostThreadMessageW(g_tid, MSG_STYLE, style, 0);
            }));
        g_menu.Items().Append(item);
    }
    g_menu.Items().Append(wuxc::MenuFlyoutSeparator());
    auto add = [](PCWSTR text, void (*action)()) {
        wuxc::MenuFlyoutItem item;
        item.Text(text);
        g_menuClicks.push_back(item.Click(winrt::auto_revoke,
            [action](auto const&, auto const&) { action(); }));
        g_menu.Items().Append(item);
    };
    if (Sync())
        add(L"Wallpaper selector", [] { PostThreadMessageW(g_tid, MSG_WALLS, 0, 0); });
    add(L"Windows color settings", [] {
        ShellExecuteW(nullptr, L"open", L"ms-settings:colors", nullptr, nullptr, SW_SHOWNORMAL);
    });
    // So that clicking elsewhere closes the menu.
    SetForegroundWindow(FindWindowW(L"Shell_TrayWnd", nullptr));
    g_menu.ShowAt(g_button);
}

// ---- Tray control (taskbar UI thread) ----
void Insert(wuxc::Panel const& grid) {
    g_image = wuxc::Image();
    g_image.Stretch(wux::Media::Stretch::Fill);
    g_button = wuxc::Border();
    g_button.Name(L"ThemeSwitch");
    g_button.Child(g_image);
    g_button.Margin({6, 0, 6, 3});
    g_button.Background(wux::Media::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));
    g_button.VerticalAlignment(wux::VerticalAlignment::Center);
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
        wuxc::Grid::SetColumn(g_button, column);
        grid.Children().Append(g_button);
    } else {
        grid.Children().InsertAt(0, g_button);
    }
    g_in = g_button.PointerEntered(winrt::auto_revoke, [](auto const&, auto const&) { g_hover = true; });
    g_out = g_button.PointerExited(winrt::auto_revoke, [](auto const&, auto const&) { g_hover = g_press = false; });
    g_down = g_button.PointerPressed(winrt::auto_revoke, [](auto const&, wux::Input::PointerRoutedEventArgs const& e) {
        if (e.GetCurrentPoint(g_button).Properties().IsLeftButtonPressed()) g_press = true;
    });
    g_up = g_button.PointerReleased(winrt::auto_revoke, [](auto const&, auto const&) { g_press = false; });
    g_tap = g_button.Tapped(winrt::auto_revoke, [](auto const&, wux::Input::TappedRoutedEventArgs const& e) {
        PostThreadMessageW(g_tid, MSG_TOGGLE, (WPARAM)(int)e.GetPosition(g_image).X, 0);
        e.Handled(true);
    });
    g_rtap = g_button.RightTapped(winrt::auto_revoke, [](auto const&, wux::Input::RightTappedRoutedEventArgs const& e) {
        e.Handled(true);
        try { ShowMenu(); } catch (...) { Wh_Log(L"Menu failed"); }
    });
}
void Remove(wuxc::Panel const& grid) {
    CloseMenu();
    uint32_t i;
    if (!g_button || !grid.Children().IndexOf(g_button, i)) return;
    g_tap.revoke(); g_rtap.revoke();
    g_in.revoke(); g_out.revoke(); g_down.revoke(); g_up.revoke();
    auto columns = grid.try_as<wuxc::Grid>();
    int column = wuxc::Grid::GetColumn(g_button);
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
    g_button = nullptr; g_image = nullptr;
}

// ---- Find the existing XAML tree, no Explorer restart needed ----
void* CTaskBand_Site_vftable;
void* (WINAPI* GetTaskbarHost)(void*, void*);
int (WINAPI* FrameHeight)(void*);
void (WINAPI* Decref)(void*);

wux::XamlRoot TaskbarXamlRoot(HWND tb) {
    HWND sw = (HWND)GetPropW(tb, L"TaskbandHWND");
    void** band = sw ? (void**)GetWindowLongPtrW(sw, 0) : nullptr;
    if (!band) return nullptr;
    for (int i = 0; *band != CTaskBand_Site_vftable; i++, band++)
        if (i == 20) return nullptr;
    void* host[2]{};
    GetTaskbarHost(band, host);
    if (!host[0]) { if (host[1]) Decref(host[1]); return nullptr; }
    size_t offset = 0x48;   // read the real offset from FrameHeight's code
    const BYTE* c = (const BYTE*)FrameHeight;
    if (c[0] == 0x48 && c[1] == 0x83 && c[2] == 0xEC && c[4] == 0x48 && c[5] == 0x83 &&
        c[6] == 0xC1 && c[7] <= 0x7F) offset = c[7];
    IUnknown* unknown = *(IUnknown**)((BYTE*)host[0] + offset);
    wux::FrameworkElement element{nullptr};
    unknown->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(element));
    auto root = element ? element.XamlRoot() : nullptr;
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
        std::lock_guard<std::mutex> lock(g_lock);
        g_grid = grid;
        g_disp = grid.Dispatcher();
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

void Render() {
    std::lock_guard<std::mutex> lock(g_lock);
    if (!g_disp || !g_grid.get()) { g_inTray = false; return; }
    HWND tb = FindWindowW(L"Shell_TrayWnd", nullptr);
    float s = GetDpiForWindow(tb) / 96.f;
    float target = (float)Width();
    if (!g_width) g_width = target;
    g_width += (target - g_width) * .22f;
    if (fabsf(target - g_width) < .6f) g_width = target;
    g_moving = g_width != target;
    int w = (int)(g_width * SMALL * s), h = (int)(40 * SMALL * s);
    std::vector<uint8_t> px((size_t)w * h * 4);
    {
        Bitmap bmp(w, h, w * 4, PixelFormat32bppPARGB, px.data());
        Graphics g(&bmp);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.ScaleTransform(s * SMALL, s * SMALL);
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
    double width = g_width * SMALL;
    double opacity = .25 + .75 * min(1.f, (GetTickCount64() - g_changed) / 250.f);
    g_disp.RunAsync(CoreDispatcherPriority::Normal, [=, weak = g_grid] {
        try {
            auto grid = weak.get();
            if (!grid) return;
            if (!g_button) Insert(grid);
            wux::Media::Imaging::WriteableBitmap bitmap(w, h);
            uint8_t* out = nullptr;
            bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>()->Buffer(&out);
            memcpy(out, px.data(), px.size());
            bitmap.Invalidate();
            g_image.Source(bitmap);
            g_image.Width(width); g_image.Height(40 * SMALL); g_image.Opacity(opacity);
            g_inTray = true;
        } catch (...) { g_inTray = false; Wh_Log(L"Tray update failed"); }
    });
}

// ---- Options window ----
#define CFG_W 436
#define WALL_H 164

void Frame(HWND h) {
    BOOL dark = !g_light; DWORD round = 2;
    DwmSetWindowAttribute(h, 20, &dark, sizeof(dark));
    DwmSetWindowAttribute(h, 33, &round, sizeof(round));
    InvalidateRect(h, nullptr, FALSE);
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
// Small copy of the picture, so the file is not kept open or reloaded on each paint.
Bitmap* Thumb(int i) {
    std::wstring path = RegStr(i ? L"DarkPath" : L"LightPath");
    if (path == g_thumbPath[i]) return g_thumb[i];
    g_thumbPath[i] = path;
    delete g_thumb[i]; g_thumb[i] = nullptr;
    if (path.empty()) return nullptr;
    Bitmap src(path.c_str());
    if (src.GetLastStatus() != Ok || !src.GetWidth() || !src.GetHeight()) return nullptr;
    const int W = 396, H = 224;   // 2x the card, for high DPI
    g_thumb[i] = new Bitmap(W, H, PixelFormat32bppPARGB);
    Graphics g(g_thumb[i]);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    REAL k = max(W / (REAL)src.GetWidth(), H / (REAL)src.GetHeight());   // fill and crop
    REAL w = src.GetWidth() * k, h = src.GetHeight() * k;
    g.DrawImage(&src, RectF((W - w) / 2, (H - h) / 2, w, h));
    return g_thumb[i];
}
// A round button holding a pencil on a sheet of paper.
void EditButton(Graphics& g, REAL x, REAL y) {
    SolidBrush back(Color(200, 32, 32, 32));
    g.FillEllipse(&back, x - 22, y - 22, 44.f, 44.f);
    Pen pen(Color(255, 255, 255, 255), 1.6f);
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    pen.SetLineJoin(LineJoinRound);
    PointF paper[] = {{x, y - 9}, {x - 10, y - 9}, {x - 10, y + 11}, {x + 10, y + 11}, {x + 10, y + 1}};
    g.DrawLines(&pen, paper, 5);
    PointF pencil[] = {{x - 3, y + 4}, {x - 2, y - 1}, {x + 8, y - 11}, {x + 12, y - 7}, {x + 2, y + 3}};
    g.DrawPolygon(&pen, pencil, 5);
}
void Paint(Graphics& g) {
    bool dk = !g_light;
    Color text = dk ? Color(255, 255, 255, 255) : Color(255, 27, 27, 27);
    Color card = dk ? Color(255, 45, 45, 45) : Color(255, 251, 251, 251);
    Color line = dk ? Color(255, 58, 58, 58) : Color(255, 229, 229, 229);
    g.Clear(dk ? Color(255, 32, 32, 32) : Color(255, 243, 243, 243));
    Font font(L"Segoe UI", 13, FontStyleRegular, UnitPixel);
    Font bold(L"Segoe UI", 14, FontStyleBold, UnitPixel);
    SolidBrush ink(text);
    StringFormat mid;
    mid.SetAlignment(StringAlignmentCenter);
    mid.SetLineAlignment(StringAlignmentCenter);
    g_hits.clear();
    auto Head = [&](PCWSTR t, REAL y) { g.DrawString(t, -1, &bold, PointF(16, y), &ink); };
    for (int i = 0; i < 2; i++) {
        RectF r(16 + i * 206.f, 36, 198, 112);
        Head(i ? L"" : L"Light mode", 12);
        if (i) g.DrawString(L"Dark mode", -1, &bold, PointF(222, 12), &ink);
        Rounded(g, r, card, line);
        if (Bitmap* t = Thumb(i)) g.DrawImage(t, r);
        else g.DrawString(L"Drop or click", -1, &font, r, &mid, &ink);
        if (g_over == 10 + i) {
            SolidBrush gray(Color(150, 90, 90, 90));
            g.FillRectangle(&gray, r);
            EditButton(g, r.X + r.Width / 2, r.Y + r.Height / 2);
        }
        g_hits.push_back({r, 10 + i});
    }
}
void SavePath(int which, PCWSTR path) {
    Bitmap test(path);
    if (test.GetLastStatus() != Ok) {
        MessageBoxW(g_cfg, L"That file isn't a readable image.", L"Wallpaper selector", MB_OK);
        return;
    }
    RegSetKeyValueW(HKEY_CURRENT_USER, KEY_SYNC, which ? L"DarkPath" : L"LightPath",
                    REG_SZ, path, (DWORD)((wcslen(path) + 1) * sizeof(WCHAR)));
    g_thumbPath[which].clear();
    InvalidateRect(g_cfg, nullptr, FALSE);
    if (HWND s = Sync()) PostMessageW(s, WM_APP + 2, 0, 0);
}
LRESULT CALLBACK CfgProc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
    if (m == WM_ERASEBKGND) return 1;
    if (m == WM_PAINT) {
        PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps);
        RECT r; GetClientRect(h, &r);
        {
            Bitmap buf(r.right, r.bottom, PixelFormat32bppPARGB);
            Graphics g(&buf);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetTextRenderingHint(TextRenderingHintAntiAlias);
            float s = GetDpiForWindow(h) / 96.f;
            g.ScaleTransform(s, s);
            Paint(g);
            Graphics out(dc);
            out.DrawImage(&buf, 0, 0, r.right, r.bottom);
        }
        EndPaint(h, &ps);
        return 0;
    }
    if (m == WM_LBUTTONUP) {
        float s = GetDpiForWindow(h) / 96.f;
        for (auto& hit : g_hits) {
            if (!hit.first.Contains(GET_X_LPARAM(lp) / s, GET_Y_LPARAM(lp) / s)) continue;
            int id = hit.second;
            if (id == 10 || id == 11) {
                WCHAR file[MAX_PATH] = L"";
                OPENFILENAMEW o{sizeof(o)};
                o.hwndOwner = h; o.lpstrFile = file; o.nMaxFile = MAX_PATH;
                o.lpstrFilter = L"Images\0*.jpg;*.jpeg;*.png;*.bmp\0";
                o.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
                if (GetOpenFileNameW(&o)) SavePath(id - 10, file);
            }
            InvalidateRect(h, nullptr, FALSE);
            Render();
            break;
        }
        return 0;
    }
    if (m == WM_MOUSEMOVE || m == WM_MOUSELEAVE) {
        int over = 0;
        if (m == WM_MOUSEMOVE) {
            float s = GetDpiForWindow(h) / 96.f;
            for (auto& hit : g_hits)
                if (hit.first.Contains(GET_X_LPARAM(lp) / s, GET_Y_LPARAM(lp) / s)) over = hit.second;
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, h, 0};
            TrackMouseEvent(&track);
        }
        if (over != g_over) { g_over = over; InvalidateRect(h, nullptr, FALSE); }
        return 0;
    }
    if (m == WM_DROPFILES) {
        HDROP d = (HDROP)wp; POINT pt; DragQueryPoint(d, &pt);
        float s = GetDpiForWindow(h) / 96.f;
        WCHAR file[MAX_PATH];
        for (auto& hit : g_hits)
            if ((hit.second == 10 || hit.second == 11) && hit.first.Contains(pt.x / s, pt.y / s)) {
                int which = hit.second - 10;
                if (DragQueryFileW(d, 0, file, MAX_PATH)) SavePath(which, file);
                break;
            }
        DragFinish(d);
        return 0;
    }
    if (m == WM_DESTROY) { g_cfg = nullptr; g_over = 0; }
    return DefWindowProcW(h, m, wp, lp);
}
void OpenWalls() {
    if (g_cfg) { SetForegroundWindow(g_cfg); return; }
    g_cfg = CreateWindowExW(WS_EX_TOPMOST, L"TTS_Cfg", L"Wallpaper selector",
        WS_CAPTION | WS_SYSMENU, 200, 200, 100, 100, nullptr, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!g_cfg) return;
    UINT dpi = GetDpiForWindow(g_cfg);
    RECT r{0, 0, MulDiv(CFG_W, dpi, 96), MulDiv(WALL_H, dpi, 96)};
    AdjustWindowRectExForDpi(&r, WS_CAPTION | WS_SYSMENU, FALSE, WS_EX_TOPMOST, dpi);
    SetWindowPos(g_cfg, nullptr, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER);
    DragAcceptFiles(g_cfg, TRUE);
    Frame(g_cfg);
    ShowWindow(g_cfg, SW_SHOW);
    SetForegroundWindow(g_cfg);
}

// ---- Worker thread ----
// x = where the tray item was clicked.
void Toggle(int x) {
    x = (int)(x / SMALL);
    bool want = g_style == 3 ? x < 39 : !g_light;
    if (want == g_light || g_pending) return;
    g_light = want;
    g_pending = true;
    // With the wallpaper mod running, it changes the theme and wallpaper together.
    HWND sync = Sync();
    g_toApply = !sync;
    if (sync) PostMessageW(sync, WM_APP + 1, want, 0);
    g_animStart = g_clicked = GetTickCount64();
    Render();
}
void Tick() {
    bool now = RegNum(KEY_THEME, L"SystemUsesLightTheme", 1);
    ULONGLONG t = GetTickCount64(), age = t - g_clicked;
    bool changed = false;
    if (g_pending) {
        // Let the knob land before Windows redraws everything.
        if (g_toApply && age >= 280) { g_toApply = false; SetTheme(g_light); }
        else if (!g_toApply && (now == g_light || age > 10000)) {
            g_pending = false; g_light = now; changed = true;
        }
    } else if (now != g_light) { g_light = now; g_animStart = t; changed = true; }
    if (changed && g_cfg) Frame(g_cfg);
    static int n;
    if (++n % 60 == 1 && !g_inTray) {
        HWND tb = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        if (tb) GetWindowThreadProcessId(tb, &pid);
        if (pid == GetCurrentProcessId()) RunOnTaskbar(tb, Attach);
    }
    REAL tw = g_press ? 17.f : g_hover ? 14.f : 12.f, th = g_press || g_hover ? 14.f : 12.f;
    bool sizing = g_kw != tw || g_kh != th;
    g_kw += (tw - g_kw) * .45f; g_kh += (th - g_kh) * .45f;
    if (fabsf(tw - g_kw) < .1f) g_kw = tw;
    if (fabsf(th - g_kh) < .1f) g_kh = th;
    if (changed || sizing || g_moving || t - g_changed < 280 || t - g_animStart < 300 || n % 15 == 0) Render();
}
DWORD WINAPI Run(void*) {
    winrt::init_apartment();
    ULONG_PTR token; GdiplusStartupInput in;
    GdiplusStartup(&token, &in, nullptr);
    WNDCLASSW wc{};
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpfnWndProc = CfgProc; wc.lpszClassName = L"TTS_Cfg";
    RegisterClassW(&wc);
    g_style = min(3, (int)RegNum(KEY_SELF, L"Style", 1));
    g_light = RegNum(KEY_THEME, L"SystemUsesLightTheme", 1);
    SetTimer(nullptr, 0, 16, nullptr);
    MSG msg;
    while (!g_stop && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == WM_TIMER) Tick();
        else if (!msg.hwnd && msg.message == MSG_TOGGLE) Toggle((int)msg.wParam);
        else if (!msg.hwnd && msg.message == MSG_STYLE && (int)msg.wParam != g_style) {
            RegPut(KEY_SELF, L"Style", g_style = (int)msg.wParam);
            g_changed = GetTickCount64();   // Tick animates the change
        }
        else if (!msg.hwnd && msg.message == MSG_WALLS) OpenWalls();
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_cfg) DestroyWindow(g_cfg);
    UnregisterClassW(L"TTS_Cfg", wc.hInstance);
    delete g_thumb[0]; delete g_thumb[1];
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
        g_symbols = m && WindhawkUtils::HookSymbols(m, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
    if (!g_symbols) { Wh_Log(L"Symbols failed"); return FALSE; }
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
        try {
            HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            g_disp.RunAsync(CoreDispatcherPriority::Normal, [done] {
                try { if (auto grid = g_grid.get()) Remove(grid); } catch (...) {}
                SetEvent(done);
            });
            WaitForSingleObject(done, 3000);
            CloseHandle(done);
        } catch (...) {}
    }
}
