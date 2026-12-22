// ==WindhawkMod==
// @id              sharp-and-flush
// @name            Sharp & Flush
// @description     Square corners and no gaps for everything that opens from the taskbar
// @version         0.7
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @include         StartMenuExperienceHost.exe
// @include         SearchHost.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdi32 -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Sharp & Flush

Everything that opens from the taskbar gets 90° corners and sits right on
the taskbar (and on the screen edge, for the panels in the corner). Same
open animations as Windows.

![Start, Quick Settings and a thumbnail: Windows on the left, Sharp & Flush on the right](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/sharp-and-flush-assets/before-after.png)

- Start and Search
- Taskbar button menus (right-click) and thumbnails (hover)
- Quick Settings (its media card too), notifications, calendar and toasts
- Tray overflow and taskbar context menus
- Desktop and File Explorer menus (square only)

Turn either part off in the settings for the Windows 11 look.

## Notes

- "No gaps" needs the taskbar at the bottom, not auto-hiding. It works on
  every monitor's taskbar. Gaps are measured each time, so thumbnail sizes
  and button spacing set by other mods are fine.
- Menus rise from behind the taskbar, never over it. A button menu that grows
  after it opens (rows another mod adds) is moved up to stay on the taskbar.
- Quick Settings' media card rests on the panel below it, one line between
  them, the way notifications meet the calendar.
- Tested on Windows 11 builds 26100 and 26300. Popups are found by their
  element names, which can change in other builds.
- Styler mods that set corner radius or margins on the same popups
  (Windows 11 Taskbar, Start Menu or Notification Center Styler) fight
  with this one: set those in one mod only.
- "Desktop and File Explorer menus" squares all WinUI 3 menus and flyouts
  in File Explorer and on the desktop.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- sharp: true
  $name: Square corners
- flush: true
  $name: No gaps
  $description: Against the taskbar, and the screen edge for corner panels
- start: true
  $name: Start and Search too
- menus: true
  $name: Desktop and File Explorer menus square too
  $description: All WinUI 3 menus and flyouts there
*/
// ==/WindhawkModSettings==

// Every taskbar popup is a visible panel inside a transparent container that
// leaves room for a shadow (12 px on Windows 11). "Flush" shifts the
// container by exactly the gap between the panel and the taskbar or the
// screen edge, measured each time, so the panel touches it while its size,
// content and animations stay Windows'. "Sharp" sets every corner radius in
// the popup to 0. Everything changed is recorded and put back on unload.
//
// Where the popups live (Windows 11 24H2 and later):
//   ShellExperienceHost  button menus, notifications + calendar (CoreWindows)
//   StartMenuExperienceHost / SearchHost   Start / Search (CoreWindows)
//   ShellHost            Quick Settings (XAML island)
//   explorer             thumbnails, tray overflow, taskbar context menus
//                        (XAML islands, all on the taskbar's thread)
//
// CoreWindows are reached through Window::Current on their threads. The
// islands' roots come from symbol hooks: Taskbar.View.dll (taskbar frame,
// thumbnails), SystemTray.dll (overflow) and ControlCenter.dll (Quick
// Settings). The mod only registers anything on threads it can reach through
// one of their windows, and unloading waits for each of them to put its
// changes back.

#include <windhawk_utils.h>

#include <dwmapi.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.h>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = wux::Controls;
using wux::Media::VisualTreeHelper;

enum class Role { Explorer, Shell, Start, Search, ShellHost, Other };
Role g_role = Role::Other;

std::atomic<bool> g_sharp{true};
std::atomic<bool> g_flush{true};
std::atomic<bool> g_start{true};
std::atomic<bool> g_menus{true};
std::atomic<bool> g_unloading{false};

void LoadSettings() {
    g_sharp = Wh_GetIntSetting(L"sharp") != 0;
    g_flush = Wh_GetIntSetting(L"flush") != 0;
    g_start = Wh_GetIntSetting(L"start") != 0;
    g_menus = Wh_GetIntSetting(L"menus") != 0;
}

bool IsStartOrSearchRole() {
    return g_role == Role::Start || g_role == Role::Search;
}

////////////////////////////////////////////////////////////////////////////////
// Screen helpers

// Where the taskbar of a monitor is: bottom (true) or top, and its inner edge.
bool GetTaskbarEdge(HMONITOR monitor, bool* bottom, LONG* edge, MONITORINFO* info = nullptr) {
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(monitor, &mi)) {
        return false;
    }
    if (info) {
        *info = mi;
    }
    if (mi.rcWork.bottom < mi.rcMonitor.bottom) {
        *bottom = true;
        *edge = mi.rcWork.bottom;
        return true;
    }
    if (mi.rcWork.top > mi.rcMonitor.top) {
        *bottom = false;
        *edge = mi.rcWork.top;
        return true;
    }
    return false;
}

HMONITOR CursorMonitor() {
    POINT pt;
    GetCursorPos(&pt);
    return MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
}

std::wstring ThreadName(DWORD threadId) {
    using GetThreadDescription_t = HRESULT(WINAPI*)(HANDLE, PWSTR*);
    static auto getThreadDescription = (GetThreadDescription_t)GetProcAddress(
        GetModuleHandleW(L"kernel32.dll"), "GetThreadDescription");
    std::wstring name;
    HANDLE thread =
        getThreadDescription ? OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, threadId) : nullptr;
    if (thread) {
        PWSTR description = nullptr;
        if (SUCCEEDED(getThreadDescription(thread, &description)) && description) {
            name = description;
            LocalFree(description);
        }
        CloseHandle(thread);
    }
    return name;
}

// The taskbar's thread in explorer (all its XAML: taskbars, thumbnails,
// overflow, its menus).
DWORD TaskbarThread() {
    static std::atomic<HWND> tray;
    HWND h = tray;
    if (!h || !IsWindow(h)) {
        h = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        if (h && (!GetWindowThreadProcessId(h, &pid) || pid != GetCurrentProcessId())) {
            h = nullptr;
        }
        tray = h;
    }
    return h ? GetWindowThreadProcessId(h, nullptr) : 0;
}

////////////////////////////////////////////////////////////////////////////////
// Changes, recorded per UI thread so they can be put back

// Set while this mod writes a value its own callbacks watch.
thread_local bool t_settingMargin;
thread_local bool t_movingThumbs;
// Values this mod set on this thread: a pass that adds none changed nothing.
thread_local int t_changeCount;

struct FlagScope {
    bool& flag;
    explicit FlagScope(bool& f) : flag(f) { flag = true; }
    ~FlagScope() { flag = false; }
};

// What's put back is the element's own (local) value as Windows had it, or
// none: then the property is cleared, and values from styles and templates
// apply again as before.
enum class ValueKind { Radius, Thickness, Number };

struct Change {
    winrt::weak_ref<wux::DependencyObject> element;
    wux::DependencyProperty property{nullptr};
    wf::IInspectable local{nullptr};  // made by XAML; null: none
};

struct Changes {
    std::vector<Change> list;
    std::map<std::pair<void*, void*>, size_t> index;  // (element, property)
    size_t pruned = 0;                                 // size after the last prune
};
thread_local Changes* t_changes;

bool IsValueOf(wf::IInspectable const& v, ValueKind kind) {
    switch (kind) {
        case ValueKind::Radius:
            return v.try_as<wf::IReference<wux::CornerRadius>>() != nullptr;
        case ValueKind::Thickness:
            return v.try_as<wf::IReference<wux::Thickness>>() != nullptr;
        case ValueKind::Number:
            return v.try_as<wf::IReference<double>>() != nullptr;
    }
    return false;
}

// The element's own value (null: none). Anything but a plain value (a
// binding) is kept as the value it gives now.
wf::IInspectable LocalValue(wux::DependencyObject const& e, wux::DependencyProperty const& p, ValueKind kind) {
    auto v = e.ReadLocalValue(p);
    if (!v || v == wux::DependencyProperty::UnsetValue()) {
        return nullptr;
    }
    return IsValueOf(v, kind) ? v : e.GetValue(p);
}

bool IsSquareValue(wf::IInspectable const& v) {
    auto ref = v ? v.try_as<wf::IReference<wux::CornerRadius>>() : nullptr;
    if (!ref) {
        return false;
    }
    auto r = ref.Value();
    return r.TopLeft == 0 && r.TopRight == 0 && r.BottomRight == 0 && r.BottomLeft == 0;
}

void* Identity(wf::IInspectable const& o) {
    return o.as<::IUnknown>().get();
}

// Records a property before this mod first changes it. windowsWrote: Windows
// set it since, so its value now is what's put back (unless it's this mod's
// own square radius, which another value only hides).
void Record(wux::DependencyObject const& e, wux::DependencyProperty const& p, ValueKind kind,
            bool windowsWrote = false) {
    if (!t_changes) {
        t_changes = new Changes();
    }
    auto& c = *t_changes;
    std::pair<void*, void*> key{Identity(e), winrt::get_abi(p)};
    if (auto it = c.index.find(key); it != c.index.end()) {
        auto& known = c.list[it->second];
        if (known.element.get() == e) {
            if (windowsWrote) {
                auto now = LocalValue(e, p, kind);
                if (!(kind == ValueKind::Radius && IsSquareValue(now))) {
                    known.local = now;
                }
            }
            return;
        }
        // The element recorded there is gone: this is a new one.
        known = {winrt::make_weak(e), p, LocalValue(e, p, kind)};
        return;
    }
    c.index[key] = c.list.size();
    c.list.push_back({winrt::make_weak(e), p, LocalValue(e, p, kind)});
}

// Records of elements that are gone (explorer makes a new thumbnail card for
// each showing) are dropped now and then, or they'd pile up.
void PruneChanges() {
    auto* c = t_changes;
    if (!c || c->list.size() < c->pruned + 128) {
        return;
    }
    std::erase_if(c->list, [](Change const& x) { return !x.element.get(); });
    c->index.clear();
    for (size_t i = 0; i < c->list.size(); i++) {
        if (auto e = c->list[i].element.get()) {
            c->index[{Identity(e), winrt::get_abi(c->list[i].property)}] = i;
        }
    }
    c->pruned = c->list.size();
}

void RestoreChanges() {
    auto* c = t_changes;
    if (!c) {
        return;
    }
    t_changes = nullptr;
    {
        FlagScope margin(t_settingMargin);
        FlagScope thumbs(t_movingThumbs);
        for (auto& x : c->list) {
            if (auto e = x.element.get()) {
                try {
                    if (x.local) {
                        e.SetValue(x.property, x.local);
                    } else {
                        e.ClearValue(x.property);
                    }
                } catch (...) {
                }
            }
        }
    }
    delete c;
}

// Corner radius and its property (false: the element has none).
bool GetRadius(wux::DependencyObject const& e, wux::CornerRadius* r, wux::DependencyProperty* p) {
    if (auto x = e.try_as<wuxc::Border>()) {
        *r = x.CornerRadius();
        *p = wuxc::Border::CornerRadiusProperty();
    } else if (auto x = e.try_as<wuxc::Grid>()) {
        *r = x.CornerRadius();
        *p = wuxc::Grid::CornerRadiusProperty();
    } else if (auto x = e.try_as<wuxc::ContentPresenter>()) {
        *r = x.CornerRadius();
        *p = wuxc::ContentPresenter::CornerRadiusProperty();
    } else if (auto x = e.try_as<wuxc::Control>()) {
        *r = x.CornerRadius();
        *p = wuxc::Control::CornerRadiusProperty();
    } else {
        return false;
    }
    return true;
}

void SetSquare(wux::DependencyObject const& e) {
    wux::CornerRadius square{0, 0, 0, 0};
    if (auto x = e.try_as<wuxc::Border>()) {
        x.CornerRadius(square);
    } else if (auto x = e.try_as<wuxc::Grid>()) {
        x.CornerRadius(square);
    } else if (auto x = e.try_as<wuxc::ContentPresenter>()) {
        x.CornerRadius(square);
    } else if (auto x = e.try_as<wuxc::Control>()) {
        x.CornerRadius(square);
    }
}

// Every rounded corner in the subtree becomes square.
void SquareAll(wux::DependencyObject const& e, int depth = 0) {
    if (!e || depth > 64) {
        return;
    }
    wux::CornerRadius r;
    wux::DependencyProperty p{nullptr};
    if (GetRadius(e, &r, &p) && (r.TopLeft > 0 || r.TopRight > 0 || r.BottomRight > 0 || r.BottomLeft > 0)) {
        // Rounded again after this mod squared it: Windows' value now.
        Record(e, p, ValueKind::Radius, true);
        SetSquare(e);
        t_changeCount++;
    }
    int count = VisualTreeHelper::GetChildrenCount(e);
    for (int i = 0; i < count; i++) {
        SquareAll(VisualTreeHelper::GetChild(e, i), depth + 1);
    }
}

void SetMargin(wux::FrameworkElement const& e, wux::Thickness const& m) {
    Record(e, wux::FrameworkElement::MarginProperty(), ValueKind::Thickness);
    FlagScope setting(t_settingMargin);
    e.Margin(m);
    t_changeCount++;
}

// An element's padding property (null: it has none).
wux::DependencyProperty PaddingProperty(wux::FrameworkElement const& e) {
    if (e.try_as<wuxc::Grid>()) {
        return wuxc::Grid::PaddingProperty();
    }
    if (e.try_as<wuxc::Border>()) {
        return wuxc::Border::PaddingProperty();
    }
    if (e.try_as<wuxc::StackPanel>()) {
        return wuxc::StackPanel::PaddingProperty();
    }
    if (e.try_as<wuxc::Control>()) {
        return wuxc::Control::PaddingProperty();
    }
    return nullptr;
}

void SetPadding(wux::FrameworkElement const& e, wux::DependencyProperty const& p, wux::Thickness const& t) {
    Record(e, p, ValueKind::Thickness);
    e.SetValue(p, winrt::box_value(t));
    t_changeCount++;
}

void SetCanvasTop(wux::FrameworkElement const& e, double top) {
    Record(e, wuxc::Canvas::TopProperty(), ValueKind::Number);
    wuxc::Canvas::SetTop(e, top);
    t_changeCount++;
}

////////////////////////////////////////////////////////////////////////////////
// Finding elements

wux::FrameworkElement FindByName(wux::DependencyObject const& e, std::wstring_view name, int depth = 0) {
    if (!e || depth > 24) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(e);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(e, i);
        auto fe = child.try_as<wux::FrameworkElement>();
        if (fe && fe.Name() == name) {
            return fe;
        }
        if (auto found = FindByName(child, name, depth + 1)) {
            return found;
        }
    }
    return nullptr;
}

wux::FrameworkElement FindByClass(wux::DependencyObject const& e, std::wstring_view cls, int maxDepth,
                                  int depth = 0) {
    if (!e || depth > maxDepth) {
        return nullptr;
    }
    if (winrt::get_class_name(e) == cls) {
        return e.try_as<wux::FrameworkElement>();
    }
    int count = VisualTreeHelper::GetChildrenCount(e);
    for (int i = 0; i < count; i++) {
        if (auto found = FindByClass(VisualTreeHelper::GetChild(e, i), cls, maxDepth, depth + 1)) {
            return found;
        }
    }
    return nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Flush rules: container (whose margin moves) and the visible panel in it

struct Rule {
    PCWSTR root;       // class of the popup's root element
    PCWSTR container;  // element shifted (by name; the root itself if null)
    PCWSTR panel;      // the visible panel inside it (by name)
    bool bottom;       // against the taskbar
    bool right;        // against the right screen edge
    bool children;     // shift the container's children (its parent places it)
    bool joinAbove;    // also close the space above it (stacked panels touch)
    bool top;          // grow up to the top of the screen (full-height panels)
};

constexpr Rule kRules[] = {
    {L"JumpViewUI.TaskbarJumpListFrame", L"JumpListGrid", L"JumpListRestyledAcrylic", true, false, false, false,
     false},
    // Notifications and calendar: one column, screen top to taskbar, on the
    // screen edge.
    {L"ActionCenter.NotificationCenterPage", L"CalendarCenterGrid", L"CalendarCenterGrid", true, false, false, true,
     false},
    {L"ActionCenter.NotificationCenterPage", L"RootGrid", L"CalendarCenterGrid", false, true, false, false, false},
    {L"ActionCenter.NotificationCenterPage", L"RootGrid", L"NotificationCenterGrid", false, false, false, false,
     true},
    {L"ControlCenter.ControlCenterPage", L"RootContent", L"ControlCenterRegion", true, true, false, false, false},
    {L"SystemTray.NotificationAreaOverflow", L"OverflowRootGrid", L"OverflowFlyoutBackgroundBorder", true, false,
     true, false, false},
    {L"StartMenu.StartBlendedFlexFrame", L"FrameRoot", L"AcrylicBorder", true, false, false, false, false},
    {L"Cortana.UI.Views.TaskbarSearchPage", L"RootGrid", L"AppBorder", true, false, false, false, false},
    // Toasts: in the corner, like Quick Settings. Only the view that shows
    // one has a size; the empty ones measure out of range and are skipped.
    {L"ActionCenter.ToastCenterPage", L"ToastCenterView", L"FlexibleNormalToastView", true, true, false, false,
     false},
    {L"ActionCenter.ToastCenterPage", L"ToastCenterView", L"FlexiblePriorityToastView", true, true, false, false,
     false},
};

bool TaskbarAtBottom(HMONITOR monitor) {
    bool bottom;
    LONG edge;
    return GetTaskbarEdge(monitor, &bottom, &edge) && bottom;
}

// Where an element sits in an ancestor, from layout rather than rendering:
// open animations move elements without moving their layout, so this is
// where they come to rest.
wf::Point LayoutOffset(wux::FrameworkElement const& element, wux::DependencyObject const& ancestor) {
    wf::Point offset{0, 0};
    int levels = 0;
    for (wux::DependencyObject e = element; e && e != ancestor && levels < 32; levels++) {
        if (auto fe = e.try_as<wux::FrameworkElement>()) {
            auto slot = wux::Controls::Primitives::LayoutInformation::GetLayoutSlot(fe);
            auto em = fe.Margin();
            offset.X += (float)(slot.X + em.Left);
            offset.Y += (float)(slot.Y + em.Top);
            // Smaller than its slot (a toast in its column): placed by its
            // alignment; stretched ones that can't fill are centered.
            double freeW = slot.Width - em.Left - em.Right - fe.ActualWidth();
            double freeH = slot.Height - em.Top - em.Bottom - fe.ActualHeight();
            if (freeW > 0.5) {
                auto a = fe.HorizontalAlignment();
                offset.X += (float)(a == wux::HorizontalAlignment::Left    ? 0
                                    : a == wux::HorizontalAlignment::Right ? freeW
                                                                           : freeW / 2);
            }
            if (freeH > 0.5) {
                auto a = fe.VerticalAlignment();
                offset.Y += (float)(a == wux::VerticalAlignment::Top      ? 0
                                    : a == wux::VerticalAlignment::Bottom ? freeH
                                                                          : freeH / 2);
            }
        }
        e = VisualTreeHelper::GetParent(e);
    }
    return offset;
}

bool BorderOf(wux::DependencyObject const& e, wux::Thickness* t) {
    if (auto b = e.try_as<wuxc::Border>()) {
        *t = b.BorderThickness();
    } else if (auto g = e.try_as<wuxc::Grid>()) {
        *t = g.BorderThickness();
    } else if (auto c = e.try_as<wuxc::Control>()) {
        *t = c.BorderThickness();
    } else {
        return false;
    }
    return t->Left > 0 || t->Top > 0 || t->Right > 0 || t->Bottom > 0;
}

// A panel's 1px outline is nearly see-through, so a panel only looks flush
// once its outline is past the edge. It's the panel's own border, or for a
// control without one (toasts), that of an element of its size inside it.
wux::Thickness Outline(wux::FrameworkElement const& panel) {
    wux::Thickness t{};
    if (BorderOf(panel, &t) || panel.try_as<wuxc::Border>() || panel.try_as<wuxc::Grid>()) {
        return t;
    }
    wux::DependencyObject e = panel;
    for (int depth = 0; depth < 4 && e && VisualTreeHelper::GetChildrenCount(e) > 0; depth++) {
        int count = VisualTreeHelper::GetChildrenCount(e);
        for (int i = 0; i < count; i++) {
            auto child = VisualTreeHelper::GetChild(e, i).try_as<wux::FrameworkElement>();
            if (child && std::abs(child.ActualWidth() - panel.ActualWidth()) < 0.5 &&
                std::abs(child.ActualHeight() - panel.ActualHeight()) < 0.5 && BorderOf(child, &t)) {
                return t;
            }
        }
        e = VisualTreeHelper::GetChild(e, 0);
    }
    return wux::Thickness{};
}

HMONITOR ThreadMonitor();
void ApplyRule(wux::FrameworkElement const& root, Rule const& rule, bool settle = true);

bool IsStartOrSearch(std::wstring_view cls) {
    return cls == L"StartMenu.StartBlendedFlexFrame" || cls == L"Cortana.UI.Views.TaskbarSearchPage" ||
           cls == L"Windows.UI.Xaml.Controls.Canvas";
}

// Windows writes some containers' margins again as a popup reopens (button
// menus, after quick opening and closing, without being hidden in between).
// Each such write is corrected right away, before it's drawn.
struct MarginWatch {
    winrt::weak_ref<wux::FrameworkElement> element;
    int64_t token;
};
thread_local std::vector<MarginWatch>* t_marginWatches;
thread_local bool t_inRule;

void WatchMargin(wux::FrameworkElement const& container, wux::FrameworkElement const& root, Rule const* rule) {
    if (!t_marginWatches) {
        t_marginWatches = new std::vector<MarginWatch>();
    }
    auto& watches = *t_marginWatches;
    std::erase_if(watches, [](MarginWatch const& w) { return !w.element.get(); });
    for (auto& w : watches) {
        if (w.element.get() == container) {
            return;
        }
    }
    auto weakRoot = winrt::make_weak(root);
    int64_t token = container.RegisterPropertyChangedCallback(
        wux::FrameworkElement::MarginProperty(),
        [weakRoot, rule](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
            if (t_settingMargin || g_unloading) {
                return;
            }
            try {
                // Windows' own write: what unloading puts back from now on.
                Record(sender, wux::FrameworkElement::MarginProperty(), ValueKind::Thickness, true);
                if (t_inRule || !g_flush || (!g_start && IsStartOrSearch(rule->root))) {
                    return;
                }
                if (auto root = weakRoot.get(); root && TaskbarAtBottom(ThreadMonitor())) {
                    // Every rule on this container (notifications: two), and
                    // inside Windows' own change: no forced layout here.
                    for (auto const& r : kRules) {
                        if (!r.children && r.container && rule->container && wcscmp(r.root, rule->root) == 0 &&
                            wcscmp(r.container, rule->container) == 0) {
                            ApplyRule(root, r, false);
                        }
                    }
                }
            } catch (...) {
            }
        });
    watches.push_back({winrt::make_weak(container), token});
}

void UnwatchMargins() {
    auto* watches = t_marginWatches;
    t_marginWatches = nullptr;
    if (!watches) {
        return;
    }
    for (auto& w : *watches) {
        if (auto e = w.element.get()) {
            try {
                e.UnregisterPropertyChangedCallback(wux::FrameworkElement::MarginProperty(), w.token);
            } catch (...) {
            }
        }
    }
    delete watches;
}

void ApplyRuleOnce(wux::FrameworkElement const& root, Rule const& rule, bool settle);

void ApplyRule(wux::FrameworkElement const& root, Rule const& rule, bool settle) {
    if (t_inRule) {
        return;
    }
    FlagScope inRule(t_inRule);
    ApplyRuleOnce(root, rule, settle);
}

void ApplyRuleOnce(wux::FrameworkElement const& root, Rule const& rule, bool settle) {
    auto container = rule.container ? FindByName(root, rule.container) : root;
    if (!container) {
        return;
    }
    auto panel = std::wstring_view(rule.panel) == rule.container ? container : FindByName(container, rule.panel);
    if (!panel || container.ActualHeight() <= 0) {
        return;
    }
    if (!rule.children) {
        WatchMargin(container, root, &rule);
    }
    // With "children", the container stays put and its gap is all inside it.
    auto m = rule.children ? wux::Thickness{} : container.Margin();
    auto offset = LayoutOffset(panel, container);
    wf::Point corner{offset.X + (float)panel.ActualWidth(), offset.Y + (float)panel.ActualHeight()};
    auto border = Outline(panel);
    double down = rule.bottom ? m.Bottom + (container.ActualHeight() - corner.Y) + border.Bottom : 0;
    double right = rule.right ? m.Right + (container.ActualWidth() - corner.X) + border.Right : 0;
    // Only real gaps, and only Windows-sized ones.
    down = (down >= 0.5 && down <= 40) ? down : 0;
    right = (right >= 0.5 && right <= 40) ? right : 0;
    if (rule.top && !rule.children) {
        // Grows (not moves) up to the screen top, outline past the edge.
        double up = m.Top + offset.Y + border.Top;
        if (up >= 0.5 && up <= 40) {
            auto tm = container.Margin();
            tm.Top -= up;
            SetMargin(container, tm);
            if (settle) {
                container.UpdateLayout();
            }
        }
        return;
    }
    // Bottom already flush: now let the panel above reach this one, over both
    // see-through outlines where they meet.
    double join = -2 * border.Top;
    if (rule.joinAbove && !rule.children && std::abs(container.Margin().Top - join) > 0.1 && !down) {
        auto jm = container.Margin();
        jm.Top = join;
        SetMargin(container, jm);
        if (settle) {
            container.UpdateLayout();
        }
        return;
    }
    if (!down && !right) {
        return;
    }
    auto shift = [&](wux::Thickness t) {
        t.Top += down;
        t.Bottom -= down;
        t.Left += right;
        t.Right -= right;
        return t;
    };
    if (rule.children) {
        // All of them as one, by the container's padding: Windows sets some
        // of their margins again (the overflow's icon list, as it fills), and
        // a child moved by its own margin would lose its share while the
        // panel kept its own.
        if (auto pad = PaddingProperty(container)) {
            SetPadding(container, pad, shift(winrt::unbox_value<wux::Thickness>(container.GetValue(pad))));
        } else {
            int count = VisualTreeHelper::GetChildrenCount(container);
            for (int i = 0; i < count; i++) {
                if (auto child = VisualTreeHelper::GetChild(container, i).try_as<wux::FrameworkElement>()) {
                    SetMargin(child, shift(child.Margin()));
                }
            }
        }
    } else {
        SetMargin(container, shift(container.Margin()));
    }
    // Islands that are hidden between showings keep their last layout
    // otherwise.
    if (settle) {
        container.UpdateLayout();
    }
}

// A panel stacked on another with Windows' gap between them (Quick Settings'
// media card on its panel): moved down onto it, so they meet in one line, as
// notifications meet the calendar.
struct Join {
    PCWSTR root;   // class of the popup's root element
    PCWSTR upper;  // the panel moved (by name)
    PCWSTR lower;  // the panel it rests on (by name)
};

constexpr Join kJoins[] = {
    {L"ControlCenter.ControlCenterPage", L"MediaTransportControls", L"ControlCenterRegion"},
};

// Something drawn: a border, or a background that isn't fully see-through.
bool HasFill(wux::FrameworkElement const& e) {
    wux::Thickness t;
    if (BorderOf(e, &t)) {
        return true;
    }
    wux::Media::Brush brush{nullptr};
    if (auto b = e.try_as<wuxc::Border>()) {
        brush = b.Background();
    } else if (auto p = e.try_as<wuxc::Panel>()) {
        brush = p.Background();
    } else if (auto c = e.try_as<wuxc::Control>()) {
        brush = c.Background();
    }
    if (!brush) {
        return false;
    }
    auto solid = brush.try_as<wux::Media::SolidColorBrush>();
    return !solid || (solid.Color().A > 0 && solid.Opacity() > 0);
}

// The card an element draws, when it also holds space around it (Quick
// Settings' media controls hold the gap under their card): the tallest
// element of its width inside it that draws something. The element itself
// if none.
void FindCard(wux::DependencyObject const& e, double width, double height, wux::FrameworkElement& best,
              int depth = 0) {
    if (depth > 6) {
        return;
    }
    int count = VisualTreeHelper::GetChildrenCount(e);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(e, i);
        auto fe = child.try_as<wux::FrameworkElement>();
        if (!fe || fe.Visibility() != wux::Visibility::Visible) {
            continue;
        }
        if (std::abs(fe.ActualWidth() - width) < 0.5 && fe.ActualHeight() > 0 && fe.ActualHeight() <= height &&
            HasFill(fe) && (!best || fe.ActualHeight() > best.ActualHeight())) {
            best = fe;
        }
        FindCard(child, width, height, best, depth + 1);
    }
}

void ApplyJoin(wux::FrameworkElement const& root, Join const& join) {
    auto upper = FindByName(root, join.upper);
    if (!upper) {
        return;
    }
    auto lower = FindByName(root, join.lower);
    if (!lower || upper.Visibility() != wux::Visibility::Visible || upper.ActualHeight() <= 0 ||
        lower.ActualHeight() <= 0) {
        return;
    }
    // From layout: both slide in together.
    auto upperAt = LayoutOffset(upper, root);
    auto lowerAt = LayoutOffset(lower, root);
    // Stacked, not side by side.
    if (upperAt.X + upper.ActualWidth() <= lowerAt.X || lowerAt.X + lower.ActualWidth() <= upperAt.X) {
        return;
    }
    wux::FrameworkElement card{nullptr};
    FindCard(upper, upper.ActualWidth(), upper.ActualHeight(), card);
    if (!card) {
        card = upper;
    }
    double cardBottom = (card == upper ? 0 : LayoutOffset(card, upper).Y) + card.ActualHeight();
    // Over both see-through outlines, each on the other's fill: one line,
    // not one twice as bright.
    double outline = Outline(card).Bottom + Outline(lower).Top;
    double down = lowerAt.Y + outline - (upperAt.Y + cardBottom);
    if (std::abs(down) < 0.1 || std::abs(down) > 40) {
        return;
    }
    // Its slot stays: nothing else moves.
    auto m = upper.Margin();
    m.Top += down;
    m.Bottom -= down;
    SetMargin(upper, m);
    upper.UpdateLayout();
}

BOOL CALLBACK FirstCoreWindow(HWND h, LPARAM p);

bool IsCloaked(HWND h) {
    using DwmGetWindowAttribute_t = HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD);
    static auto get = (DwmGetWindowAttribute_t)GetProcAddress(
        LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "DwmGetWindowAttribute");
    BOOL cloaked = FALSE;
    return get && SUCCEEDED(get(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked;
}

// The button menu's window (here, on its own thread) is placed by explorer
// for the menu's size then, and the menu hangs from the window's top. Rows
// that come after (another mod's, or the app's own) grow it downward, over
// the taskbar. Once shown, the window is moved up by as much as the menu's
// panel reaches past the taskbar's edge (beyond its outline).
void FitJumpWindow(wux::FrameworkElement const& frame) {
    auto panel = FindByName(frame, L"JumpListRestyledAcrylic");
    if (!panel || panel.ActualHeight() <= 0) {
        return;
    }
    HWND h = nullptr;
    EnumThreadWindows(GetCurrentThreadId(), FirstCoreWindow, (LPARAM)&h);
    RECT r;
    // Explorer moves it while it's still hidden, before its size is set.
    if (!h || !IsWindowVisible(h) || !GetWindowRect(h, &r) || IsCloaked(h)) {
        return;
    }
    bool bottom;
    LONG edge;
    if (!GetTaskbarEdge(MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST), &bottom, &edge) || !bottom ||
        r.top >= edge) {
        return;
    }
    // From layout, from the window's top (the frame fills the window): the
    // open animation slides the panel without moving its layout.
    UINT dpi = GetDpiForWindow(h);
    double scale = (dpi ? dpi : 96) / 96.0;
    double panelBottom = LayoutOffset(panel, nullptr).Y + panel.ActualHeight() - Outline(panel).Bottom;
    LONG over = (LONG)std::lround(r.top + panelBottom * scale) - edge;
    if (over <= 0 || over > MulDiv(160, dpi ? dpi : 96, 96)) {
        return;
    }
    SetWindowPos(h, nullptr, r.left, r.top - over, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
}

// One popup surface, whatever process it's in.
void ApplySurface(wux::FrameworkElement const& content, HMONITOR monitor) {
    if (!content || g_unloading) {
        return;
    }
    auto cls = winrt::get_class_name(content);
    if (IsStartOrSearch(cls) && !g_start) {
        return;
    }
    if (g_flush && TaskbarAtBottom(monitor)) {
        for (auto& rule : kRules) {
            auto root = cls == rule.root ? content : FindByClass(content, rule.root, 4);
            if (root) {
                ApplyRule(root, rule);
            }
        }
        for (auto& join : kJoins) {
            auto root = cls == join.root ? content : FindByClass(content, join.root, 4);
            if (root) {
                ApplyJoin(root, join);
            }
        }
        if (g_role == Role::Shell) {
            auto frame = cls == L"JumpViewUI.TaskbarJumpListFrame"
                             ? content
                             : FindByClass(content, L"JumpViewUI.TaskbarJumpListFrame", 4);
            if (frame) {
                FitJumpWindow(frame);
            }
        }
        // Classic Start: the frame's Canvas.Top leaves the gap.
        if (cls == L"Windows.UI.Xaml.Controls.Canvas") {
            if (auto frame = FindByClass(content, L"StartDocked.StartSizingFrame", 3)) {
                double top = content.ActualHeight() - frame.ActualHeight();
                if (top > 0 && std::abs(wuxc::Canvas::GetTop(frame) - top) > 0.5) {
                    SetCanvasTop(frame, top);
                }
            }
        }
    }
    if (g_sharp) {
        PruneChanges();
        SquareAll(content);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Thumbnails (explorer): an island per taskbar, each covering its monitor
// and all on the taskbar's thread. The card is HoverFlyoutGrid, placed with
// Canvas.Top by explorer on every hover.

// Explorer sets the card's Canvas.Top on every hover, and again when moving to
// another button's thumbnails. The card is fitted the moment it does (and when
// its size changes, in the same layout pass), so it appears, slides in and
// fades out where it rests, with no second movement: explorer animates any
// later move. Each island has its own card, place and correction.

// Explorer clips each island window to where it put the card (a window
// region). The card is moved down onto the taskbar, so the region is
// explorer's moved by as much and cut at the taskbar's top edge: explorer's
// reaches below its card, which would let the sliding card show over the
// taskbar. Explorer's own region is kept, to build from and to put back.
using SetWindowRgn_t = decltype(&SetWindowRgn);
SetWindowRgn_t SetWindowRgn_Original;

// Per island window.
struct IslandRegion {
    HWND island;
    int shift = 0;                // px the card is moved by
    LONG clipBottom = LONG_MAX;   // px from the window's top: the taskbar's edge
    HRGN explorers = nullptr;     // explorer's latest region (a copy)
    bool explorersNone = false;   // explorer's latest is no region at all
    bool ours = false;            // the region set now is one this mod made...
    RECT known{};                 // ...with this box (another box: set unseen)
};
SRWLOCK g_regionLock = SRWLOCK_INIT;
std::vector<IslandRegion> g_regions;

bool IsIslandWindow(HWND h) {
    WCHAR cls[64];
    return h && GetClassNameW(h, cls, ARRAYSIZE(cls)) && _wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0;
}

bool RegionBox(HWND h, RECT* box) {
    int type = GetWindowRgnBox(h, box);
    return type == SIMPLEREGION || type == COMPLEXREGION;
}

HRGN CopyRegion(HRGN source) {
    HRGN copy = CreateRectRgn(0, 0, 0, 0);
    if (copy && CombineRgn(copy, source, nullptr, RGN_COPY) == ERROR) {
        DeleteObject(copy);
        return nullptr;
    }
    return copy;
}

// Explorer's region moved and cut, into `target`. If the cut leaves nothing
// (it can't, unless the taskbar moved meanwhile), just moved.
void ShapeRegion(HRGN target, HRGN explorers, int shift, LONG clipBottom) {
    CombineRgn(target, explorers, nullptr, RGN_COPY);
    OffsetRgn(target, 0, shift);
    if (clipBottom == LONG_MAX) {
        return;
    }
    if (HRGN clip = CreateRectRgn(-0x8000, -0x8000, 0x7FFF, clipBottom)) {
        int type = CombineRgn(target, target, clip, RGN_AND);
        DeleteObject(clip);
        if (type == NULLREGION || type == ERROR) {
            CombineRgn(target, explorers, nullptr, RGN_COPY);
            OffsetRgn(target, 0, shift);
        }
    }
}

// Under g_regionLock.
IslandRegion* FindRegion(HWND island) {
    for (auto& r : g_regions) {
        if (r.island == island) {
            return &r;
        }
    }
    return nullptr;
}

void ForgetRegion(IslandRegion& r) {
    if (r.explorers) {
        DeleteObject(r.explorers);
        r.explorers = nullptr;
    }
}

// What explorer's regions for the island are shaped to from now on (as it sets
// them: SetWindowRgn_Hook). Touches no window: safe inside XAML's callbacks.
void SetRegionWanted(HWND island, int shift, LONG clipBottom) {
    AcquireSRWLockExclusive(&g_regionLock);
    auto* r = FindRegion(island);
    if (!r) {
        g_regions.push_back({island});
        r = &g_regions.back();
    }
    r->shift = shift;
    r->clipBottom = clipBottom;
    ReleaseSRWLockExclusive(&g_regionLock);
}

// The whole window down to the cut: when explorer clips nothing.
HRGN CutOnlyRegion(LONG clipBottom) {
    return CreateRectRgn(-0x8000, -0x8000, 0x7FFF, clipBottom);
}

// The island's region follows the card: explorer's, moved by `shift` px and
// cut at `clipBottom` (0 and LONG_MAX: explorer's as it is). Regions explorer
// sets later are shaped as they're set (SetWindowRgn_Hook). Sets the window's
// region, which sends it messages: never from inside XAML's callbacks (the
// island's window procedure would run into XAML mid-update). True if the
// window is now cut at `clipBottom` (nothing under the card shows past it).
bool SyncIslandRegion(HWND island, int shift, LONG clipBottom) {
    if (!SetWindowRgn_Original) {
        return false;
    }
    HRGN want = nullptr;
    AcquireSRWLockExclusive(&g_regionLock);
    std::erase_if(g_regions, [](IslandRegion& r) {
        if (IsWindow(r.island)) {
            return false;
        }
        ForgetRegion(r);
        return true;
    });
    auto* r = FindRegion(island);
    if (!r) {
        g_regions.push_back({island});
        r = &g_regions.back();
    }
    r->shift = shift;
    r->clipBottom = clipBottom;
    bool shaped = shift || clipBottom != LONG_MAX;
    RECT box;
    bool has = RegionBox(island, &box);
    // A region (or none) this mod didn't make is explorer's latest.
    if (!r->ours || !has || !EqualRect(&box, &r->known)) {
        ForgetRegion(*r);
        r->ours = false;
        r->explorersNone = !has;
        if (has) {
            HRGN current = CreateRectRgn(0, 0, 0, 0);
            if (current && GetWindowRgn(island, current) != ERROR) {
                r->explorers = current;
            } else if (current) {
                DeleteObject(current);
            }
        }
    }
    if (shaped || r->ours) {
        if (r->explorersNone) {
            if (clipBottom != LONG_MAX) {
                want = CutOnlyRegion(clipBottom);
            }
        } else if (r->explorers) {
            want = CreateRectRgn(0, 0, 0, 0);
            if (want) {
                ShapeRegion(want, r->explorers, r->shift, r->clipBottom);
            }
        }
    }
    ReleaseSRWLockExclusive(&g_regionLock);
    auto cut = [&] {
        RECT now;
        return clipBottom != LONG_MAX && RegionBox(island, &now) && now.bottom <= clipBottom;
    };
    if (!want) {
        return cut();
    }
    // Already so: nothing to set.
    HRGN current = CreateRectRgn(0, 0, 0, 0);
    bool same = current && GetWindowRgn(island, current) != ERROR && EqualRgn(current, want);
    if (current) {
        DeleteObject(current);
    }
    if (same) {
        DeleteObject(want);
        return cut();
    }
    // Not under the lock: setting a region sends the window messages.
    if (!SetWindowRgn_Original(island, want, TRUE)) {
        DeleteObject(want);
        return cut();
    }
    AcquireSRWLockExclusive(&g_regionLock);
    if (auto* now = FindRegion(island)) {
        now->ours = shaped && RegionBox(island, &now->known);
    }
    ReleaseSRWLockExclusive(&g_regionLock);
    return cut();
}

// Back to explorer's own for this thread's islands (its region, or none).
void RestoreIslandRegions() {
    struct Restore {
        HWND island;
        HRGN rgn;  // null: none
    };
    std::vector<Restore> restore;
    AcquireSRWLockExclusive(&g_regionLock);
    std::erase_if(g_regions, [&](IslandRegion& r) {
        if (GetWindowThreadProcessId(r.island, nullptr) != GetCurrentThreadId()) {
            return false;
        }
        RECT box;
        // Only a region this mod made (not one explorer set since).
        if (r.ours && RegionBox(r.island, &box) && EqualRect(&box, &r.known)) {
            if (r.explorersNone) {
                restore.push_back({r.island, nullptr});
            } else if (r.explorers) {
                if (HRGN copy = CopyRegion(r.explorers)) {
                    restore.push_back({r.island, copy});
                }
            }
        }
        ForgetRegion(r);
        return true;
    });
    ReleaseSRWLockExclusive(&g_regionLock);
    for (auto& [island, rgn] : restore) {
        if ((!SetWindowRgn_Original || !SetWindowRgn_Original(island, rgn, TRUE)) && rgn) {
            DeleteObject(rgn);
        }
    }
}

// Unload: what's left of islands whose threads are gone.
void FreeIslandRegions() {
    AcquireSRWLockExclusive(&g_regionLock);
    for (auto& r : g_regions) {
        ForgetRegion(r);
    }
    g_regions.clear();
    ReleaseSRWLockExclusive(&g_regionLock);
}

// The card's bottom leaves the taskbar while explorer animates it, and the
// desktop would show under it:
// - the open animation (a composition spring) overshoots upward a few pixels
//   and moves the card by fractions of a pixel (its bottom edge goes partly
//   see-through);
// - moving to a button whose card is shorter, the new height shows at once
//   while the position glides (explorer's implicit Offset animation, which its
//   switching relies on: it stays), so the bottom lifts by the difference.
// A tall strip of the card's own background sits behind it, from a little
// above its bottom edge down past the taskbar's edge, where the region cuts it
// off: what shows instead is more card, as if it resized with its bottom on
// the taskbar. The card's bottom outline (only ever under the taskbar here)
// is left out while it does.
constexpr wchar_t kSkirtName[] = L"SharpAndFlushSkirt";
constexpr double kSkirtBelow = 600;  // DIPs past the card's bottom (> any card's height change)

struct SkirtState {
    winrt::weak_ref<wuxc::Grid> skirt;
    winrt::weak_ref<wuxc::Border> edgeCard;  // the card whose bottom outline is left out
    double edgeBottom = 0;                   // that outline
    wf::IInspectable edgeLocal{nullptr};     // its own BorderThickness (null: none)
};

// One island's thumbnails.
struct ThumbsState {
    winrt::weak_ref<wux::XamlRoot> xamlRoot;  // the island's
    HWND island = nullptr;                    // its window, once explorer clipped it
    bool baseKnown = false;
    double base = 0;     // explorer's latest Canvas.Top
    double shift = 0;    // the correction on top of it, DIPs
    double own = -1e9;   // the latest Canvas.Top this mod set
    // The card's grid, made on the first hover (and could be remade): watched
    // from when it's first found.
    winrt::weak_ref<wux::FrameworkElement> grid;
    bool hasTop = false;
    int64_t topToken = 0;
    winrt::event_token sizeToken{};
    SkirtState skirt;
};
thread_local std::vector<ThumbsState*>* t_thumbs;
// Explorer is placing this island's card (FlyoutFrame::UpdateFlyoutPosition).
thread_local ThumbsState* t_thumbsUpdating;

void UnwatchThumbs(ThumbsState& s) {
    auto grid = s.grid.get();
    s.grid = nullptr;
    if (grid) {
        // Each on its own: one failing mustn't leave the other registered
        // (it would call into the mod after it unloads).
        if (s.hasTop) {
            try {
                grid.UnregisterPropertyChangedCallback(wuxc::Canvas::TopProperty(), s.topToken);
            } catch (...) {
            }
        }
        if (s.sizeToken) {
            try {
                grid.SizeChanged(s.sizeToken);
            } catch (...) {
            }
        }
    }
    s.hasTop = false;
    s.sizeToken = {};
}

// The card's bottom outline as explorer has it (it's 0 while left out).
double CardOutlineBottom(ThumbsState const& s, wux::FrameworkElement const& card) {
    if (auto c = s.skirt.edgeCard.get(); c && c == card) {
        return s.skirt.edgeBottom;
    }
    return Outline(card).Bottom;
}

void RestoreCardEdge(SkirtState& s) {
    auto card = s.edgeCard.get();
    auto local = s.edgeLocal;
    s.edgeCard = nullptr;
    s.edgeLocal = nullptr;
    if (!card) {
        return;
    }
    try {
        if (card.BorderThickness().Bottom == 0) {
            if (local) {
                card.SetValue(wuxc::Border::BorderThicknessProperty(), local);
            } else {
                card.ClearValue(wuxc::Border::BorderThicknessProperty());
            }
        }
    } catch (...) {
    }
}

void RemoveSkirtElement(SkirtState& s) {
    auto skirt = s.skirt.get();
    s.skirt = nullptr;
    if (!skirt) {
        return;
    }
    try {
        if (auto panel = VisualTreeHelper::GetParent(skirt).try_as<wuxc::Panel>()) {
            uint32_t index;
            if (panel.Children().IndexOf(skirt, index)) {
                panel.Children().RemoveAt(index);
            }
        }
    } catch (...) {
    }
}

void RemoveSkirt(SkirtState& s) {
    RestoreCardEdge(s);
    RemoveSkirtElement(s);
}

// Behind the card (HoverFlyoutBackground), in its grid. It stretches with the
// grid by itself, so explorer resizing the card (dozens of steps moving
// between buttons) moves it too: the mod never touches it inside explorer's
// updates (changing it there crashes explorer). Its fill is inset by the
// card's outline (which stays see-through as it was) and reaches far past the
// card's bottom. Made and coloured on the mod's timer only.
void PlaceSkirt(SkirtState& s, wux::FrameworkElement const& grid) {
    auto panel = grid.try_as<wuxc::Panel>();
    auto card = FindByName(grid, L"HoverFlyoutBackground").try_as<wuxc::Border>();
    if (!panel || !card || card.ActualHeight() <= 0) {
        return;
    }
    wux::Media::Brush fill = nullptr;
    if (auto shape = FindByName(card, L"BackgroundFill").try_as<wux::Shapes::Shape>()) {
        fill = shape.Fill();
    }
    if (!fill) {
        fill = card.Background();
    }
    // Its own solid brush in the card's colour (explorer's is acrylic: never
    // shared).
    winrt::Windows::UI::Color color{};
    if (auto acrylic = fill.try_as<wux::Media::AcrylicBrush>()) {
        color = acrylic.FallbackColor();
    } else if (auto solid = fill.try_as<wux::Media::SolidColorBrush>()) {
        color = solid.Color();
    } else if (auto composition = fill.try_as<wux::Media::XamlCompositionBrushBase>()) {
        color = composition.FallbackColor();
    }
    if (color.A == 0) {
        return;
    }
    // The bottom outline: left out (a new card's is recorded first).
    auto thicknessProperty = wuxc::Border::BorderThicknessProperty();
    if (s.edgeCard.get() != card) {
        RestoreCardEdge(s);
        s.edgeBottom = card.BorderThickness().Bottom;
        s.edgeLocal = LocalValue(card, thicknessProperty, ValueKind::Thickness);
        s.edgeCard = winrt::make_weak(card);
    }
    if (auto t = card.BorderThickness(); t.Bottom != 0) {
        // Explorer set it again: its value from now on.
        s.edgeBottom = t.Bottom;
        s.edgeLocal = LocalValue(card, thicknessProperty, ValueKind::Thickness);
        t.Bottom = 0;
        card.BorderThickness(t);
    }

    auto skirt = s.skirt.get();
    if (skirt && VisualTreeHelper::GetParent(skirt) != grid) {
        RemoveSkirtElement(s);
        skirt = nullptr;
    }
    if (!skirt) {
        skirt = wuxc::Grid();
        skirt.Name(kSkirtName);
        skirt.IsHitTestVisible(false);
        if (auto g = grid.try_as<wuxc::Grid>()) {
            wuxc::Grid::SetRowSpan(skirt, std::max<int>(1, g.RowDefinitions().Size()));
            wuxc::Grid::SetColumnSpan(skirt, std::max<int>(1, g.ColumnDefinitions().Size()));
        }
        // Stretched over the grid, and past its bottom: the negative margin
        // keeps it out of the grid's size.
        skirt.Margin({0, 0, 0, -kSkirtBelow});
        skirt.Children().Append(wuxc::Border());
        // Last, so explorer's children keep their places, and drawn behind
        // them all.
        int z = 0;
        for (auto const& child : panel.Children()) {
            z = std::min(z, wuxc::Canvas::GetZIndex(child));
        }
        wuxc::Canvas::SetZIndex(skirt, z - 1);
        panel.Children().Append(skirt);
        s.skirt = winrt::make_weak(skirt);
    }
    if (auto inner = skirt.Children().GetAt(0).try_as<wuxc::Border>()) {
        auto own = inner.Background().try_as<wux::Media::SolidColorBrush>();
        if (!own) {
            inner.Background(wux::Media::SolidColorBrush(color));
        } else if (own.Color() != color) {
            own.Color(color);  // theme changed
        }
        // Inside the card's side and top outlines, under its top corners.
        auto edge = card.BorderThickness();
        auto offset = LayoutOffset(card, grid);
        inner.Margin({offset.X + edge.Left, offset.Y + edge.Top, edge.Right, 0});
        auto r = card.CornerRadius();
        inner.CornerRadius({r.TopLeft, r.TopRight, 0, 0});
    }
}

// This thread's thumbnail islands: how many, the one on a monitor, and any.
struct IslandSearch {
    HMONITOR monitor;
    int count;
    HWND onMonitor;
    HWND any;
};

BOOL CALLBACK FindIsland(HWND h, LPARAM p) {
    auto* s = (IslandSearch*)p;
    if (IsIslandWindow(h)) {
        s->count++;
        if (!s->any) {
            s->any = h;
        }
        if (!s->onMonitor && MonitorFromWindow(h, MONITOR_DEFAULTTONULL) == s->monitor) {
            s->onMonitor = h;
        }
    }
    return TRUE;
}

// The mod's Canvas.Top values are off whole DIPs by this much, so explorer
// setting a value never equals one of the mod's (which would raise no change).
constexpr double kOwnTop = 1.0 / 1024;

void MoveThumbs(ThumbsState& s, wux::FrameworkElement const& grid, double top) {
    FlagScope moving(t_movingThumbs);
    SetCanvasTop(grid, top);
    s.own = wuxc::Canvas::GetTop(grid);
}

// Where the card's grid goes (Canvas.Top) so the card's bottom sits on the
// taskbar, for the card's size now. Each card needs its own: explorer's spot
// for it varies by a pixel or so with its size.
struct ThumbsFit {
    HWND island;
    double scale;
    double canvasY;   // the grid's canvas in the island, DIPs
    double top;
    LONG clipBottom;  // px from the island's top: the taskbar's edge
};

// NoFit: the taskbar isn't at the bottom (or hides): explorer's own spot.
enum class FitResult { Fit, NoFit, Unknown };

FitResult FitThumbs(ThumbsState& s, wux::FrameworkElement const& grid, ThumbsFit& fit) {
    auto card = FindByName(grid, L"HoverFlyoutBackground");
    auto root = grid.XamlRoot();
    auto frame = root ? root.Content().try_as<wux::FrameworkElement>() : nullptr;
    // The island is known once explorer clipped it (it does as it places the
    // card). Before: the one on the cursor's monitor, whose taskbar the card
    // opens from.
    HMONITOR cursor = CursorMonitor();
    IslandSearch islands{cursor};
    EnumThreadWindows(GetCurrentThreadId(), FindIsland, (LPARAM)&islands);
    HWND island = s.island && IsWindow(s.island) ? s.island : nullptr;
    if (!island) {
        island = islands.onMonitor ? islands.onMonitor : islands.any;
    }
    fit = {island};
    if (!card || !frame || card.ActualHeight() <= 0 || !island) {
        return FitResult::Unknown;
    }
    // Each island stays on its taskbar's monitor. With a single one for all
    // taskbars, explorer moves it to the cursor's monitor as it shows it.
    RECT rc;
    HMONITOR monitor;
    if (islands.count > 1 || IsWindowVisible(island) || MonitorFromWindow(island, MONITOR_DEFAULTTONULL) == cursor) {
        if (!GetWindowRect(island, &rc)) {
            return FitResult::Unknown;
        }
        monitor = MonitorFromWindow(island, MONITOR_DEFAULTTONEAREST);
    } else {
        MONITORINFO mi{sizeof(mi)};
        if (!GetMonitorInfoW(cursor, &mi)) {
            return FitResult::Unknown;
        }
        rc = mi.rcMonitor;
        monitor = cursor;
    }
    bool bottom;
    LONG edge;
    if (!GetTaskbarEdge(monitor, &bottom, &edge) || !bottom) {
        return FitResult::NoFit;
    }
    double scale = root.RasterizationScale();
    if (scale <= 0) {
        scale = 1;
    }
    // Canvas.Top is relative to the grid's canvas, which needn't sit at the
    // island's top edge.
    double canvasY = 0;
    if (auto canvas = VisualTreeHelper::GetParent(grid).try_as<wux::FrameworkElement>()) {
        canvasY = LayoutOffset(canvas, frame).Y;
    }
    double taskbarTop = (edge - rc.top) / scale;
    double cardBottom = LayoutOffset(card, grid).Y + card.ActualHeight();
    // The card's see-through outline goes past the line, under the cut.
    fit = {island, scale, canvasY, taskbarTop + CardOutlineBottom(s, card) - cardBottom - canvasY, edge - rc.top};
    return FitResult::Fit;
}

void RemoveSkirt(ThumbsState& s) {
    RemoveSkirt(s.skirt);
}

// Puts the card on the taskbar and the island's region with it. Called when
// explorer places the card and when its size changes, both before it's
// drawn: it appears where it rests, so the open animation is the only
// movement. inCallback: inside explorer's own update (nothing but the card's
// place is changed there; the rest waits for the timer).
void PlaceThumbs(ThumbsState& s, wux::FrameworkElement const& grid, bool inCallback) {
    if (!g_flush || g_unloading || t_movingThumbs || !s.baseKnown) {
        return;
    }
    double top = wuxc::Canvas::GetTop(grid);
    ThumbsFit fit{};
    FitResult result = FitThumbs(s, grid, fit);
    // Only Windows-sized corrections: a fit further off is a wrong guess at
    // the island (thumbnails opened from the keyboard).
    if (result == FitResult::Fit && std::abs(fit.top - s.base) > 40) {
        result = FitResult::Unknown;
    }
    switch (result) {
        case FitResult::Fit: {
            if (std::abs(fit.top - top) >= 0.5) {
                MoveThumbs(s, grid, fit.top + kOwnTop);
            }
            s.shift = fit.top - s.base;
            // Explorer's region for this card starts where it put the card:
            // it moves by as many pixels as the card. (Regions are relative
            // to the window.)
            LONG explorerTop = std::lround((fit.canvasY + s.base) * fit.scale);
            LONG cardTop = std::lround((fit.canvasY + fit.top) * fit.scale);
            if (inCallback) {
                SetRegionWanted(fit.island, cardTop - explorerTop, fit.clipBottom);
            } else if (SyncIslandRegion(fit.island, cardTop - explorerTop, fit.clipBottom)) {
                PlaceSkirt(s.skirt, grid);
            } else {
                // Not cut at the taskbar: the strip would show over it.
                RemoveSkirt(s);
            }
            break;
        }
        case FitResult::Unknown:
            // No size yet, or not placeable: the correction found last time,
            // fitted once the card is laid out (SizeChanged).
            if (s.shift != 0 && TaskbarAtBottom(CursorMonitor()) && std::abs(s.base + s.shift - top) >= 0.5) {
                MoveThumbs(s, grid, s.base + s.shift + kOwnTop);
            }
            break;
        case FitResult::NoFit:
            // No taskbar at the bottom: explorer's own spot, and its regions
            // as they are.
            if (std::abs(top - s.base) >= 1.0 / 2048) {
                MoveThumbs(s, grid, s.base);
            }
            s.shift = 0;
            if (inCallback) {
                if (fit.island) {
                    SetRegionWanted(fit.island, 0, LONG_MAX);
                }
                break;  // the rest on the timer
            }
            RemoveSkirt(s);
            if (fit.island) {
                SyncIslandRegion(fit.island, 0, LONG_MAX);
            }
            break;
    }
}

// The island's thumbnails (create: a record for a new one).
ThumbsState* ThumbsFor(wux::XamlRoot const& root, bool create) {
    if (!root || (!t_thumbs && !create)) {
        return nullptr;
    }
    if (!t_thumbs) {
        t_thumbs = new std::vector<ThumbsState*>();
    }
    for (auto* s : *t_thumbs) {
        if (s->xamlRoot.get() == root) {
            return s;
        }
    }
    if (!create) {
        return nullptr;
    }
    // Islands that are gone (a taskbar removed): their records go too.
    std::erase_if(*t_thumbs, [](ThumbsState* s) {
        if (s->xamlRoot.get()) {
            return false;
        }
        UnwatchThumbs(*s);
        RemoveSkirt(*s);
        delete s;
        return true;
    });
    auto* s = new ThumbsState();
    s->xamlRoot = winrt::make_weak(root);
    t_thumbs->push_back(s);
    return s;
}

// The record of the island a grid is in, if it's the grid watched there.
ThumbsState* ThumbsOfGrid(wux::FrameworkElement const& grid) {
    auto* s = grid ? ThumbsFor(grid.XamlRoot(), false) : nullptr;
    return s && s->grid.get() == grid ? s : nullptr;
}

// Explorer placed the card (called from its Canvas.Top change). first: a
// card just watched, whose place is explorer's unless it's the mod's own.
void OnThumbsPlaced(ThumbsState& s, wux::FrameworkElement const& grid, bool inCallback, bool first = false) {
    double top = wuxc::Canvas::GetTop(grid);
    if (!first || top != s.own) {
        s.base = top;
        s.baseKnown = true;
        // What's put back on unload is explorer's own latest value.
        Record(grid, wuxc::Canvas::TopProperty(), ValueKind::Number, true);
    }
    PlaceThumbs(s, grid, inCallback);
}

void Schedule(bool now = true);

// inCallback: inside explorer's own update (only Canvas.Top is set there).
void WatchThumbs(ThumbsState& s, wux::FrameworkElement const& grid, bool inCallback) {
    if (s.grid.get() == grid) {
        return;
    }
    UnwatchThumbs(s);
    // Recorded before registering, so whatever registers is unregistered.
    s.grid = winrt::make_weak(grid);
    s.topToken = grid.RegisterPropertyChangedCallback(
        wuxc::Canvas::TopProperty(), [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
            if (t_movingThumbs) {
                return;
            }
            try {
                auto g = sender.as<wux::FrameworkElement>();
                if (auto* s = ThumbsOfGrid(g)) {
                    OnThumbsPlaced(*s, g, true);
                }
            } catch (...) {
            }
            Schedule(false);
        });
    s.hasTop = true;
    // A card of another size (moving to another button's thumbnails) is
    // fitted in the same layout pass, before it's drawn.
    s.sizeToken = grid.SizeChanged([](wf::IInspectable const& sender, auto&&) {
        try {
            auto g = sender.as<wux::FrameworkElement>();
            if (auto* s = ThumbsOfGrid(g)) {
                PlaceThumbs(*s, g, true);
            }
        } catch (...) {
        }
        Schedule(false);
    });
    // A new card, not moved by this mod yet: what's there is explorer's, and
    // the correction found before applies to it too.
    OnThumbsPlaced(s, grid, inCallback, true);
}

wux::FrameworkElement ThumbsGrid(wux::FrameworkElement const& frame) {
    auto grid = FindByName(frame, L"HoverFlyoutGrid");
    return grid && FindByName(grid, L"HoverFlyoutBackground") ? grid : nullptr;
}

void ApplyThumbnails(wux::FrameworkElement const& frame) {
    auto grid = ThumbsGrid(frame);
    auto* s = grid && !g_unloading ? ThumbsFor(frame.XamlRoot(), true) : nullptr;
    if (!s) {
        return;
    }
    WatchThumbs(*s, grid, false);
    if (g_sharp) {
        PruneChanges();
        SquareAll(grid);
    }
    // The backstop for anything the callbacks missed, and the region and the
    // strip behind the card (never set inside explorer's updates).
    PlaceThumbs(*s, grid, false);
}

// Unload, or "No gaps" turned off: each island's card back to explorer's
// place (with the rest of the changes), its watch and strip gone.
void ForgetThumbs(bool keepWatching) {
    auto* all = t_thumbs;
    if (!all) {
        return;
    }
    for (auto* s : *all) {
        s->shift = 0;
        RemoveSkirt(*s);
        if (!keepWatching) {
            UnwatchThumbs(*s);
            delete s;
        }
    }
    if (!keepWatching) {
        t_thumbs = nullptr;
        delete all;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Per UI thread: attached roots and one timer that re-applies after changes

enum class RootKind { Window, Thumbnails, Overflow, Taskbar, QuickSettings };

struct AttachedRoot {
    RootKind kind;
    winrt::weak_ref<wux::FrameworkElement> element;
    // Thumbnails and taskbars: explorer can make a new frame in the same
    // island, so the island's XamlRoot is what's kept.
    winrt::weak_ref<wux::XamlRoot> xamlRoot;
    // Property callbacks and size watches; weak, so a root Windows replaces
    // can go.
    std::vector<std::pair<winrt::weak_ref<wux::DependencyObject>, int64_t>> callbacks;
    std::vector<std::pair<winrt::weak_ref<wux::FrameworkElement>, winrt::event_token>> sizes;
};

struct PlacedPopup {
    winrt::weak_ref<wuxc::Primitives::Popup> popup;
    int64_t token;
    std::shared_ptr<double> shift;  // DIPs
};

// Made before it's in the tree: attached once it loads.
struct PendingLoad {
    winrt::weak_ref<wux::FrameworkElement> element;
    winrt::event_token token{};
    RootKind kind;
};

struct ThreadState {
    std::vector<AttachedRoot> roots;
    std::vector<PlacedPopup> popups;
    std::vector<PendingLoad> pending;
    winrt::Windows::System::DispatcherQueueTimer timer{nullptr};
    winrt::event_token tick{};
    int ticksLeft = 0;
    int idleTicks = 0;
    // One pass as soon as the thread's message loop runs again (a thumbnail
    // card about to show).
    winrt::Windows::System::DispatcherQueueTimer soon{nullptr};
    winrt::event_token soonTick{};
    // CoreWindow threads.
    winrt::event_token visibilityToken{};
    // Popup windows shown (context menus, tooltips) on island threads.
    HWINEVENTHOOK popupHook = nullptr;
    // The taskbar's thread: its flyouts start square.
    bool taskbar = false;
};
thread_local ThreadState* t_state;

// When a thread started (0: ended). Thread IDs are reused: an ID with
// another start time is another thread.
ULONGLONG ThreadStartTime(DWORD tid) {
    ULONGLONG start = 0;
    if (HANDLE thread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid)) {
        DWORD code = 0;
        FILETIME created, exited, kernel, user;
        if (GetExitCodeThread(thread, &code) && code == STILL_ACTIVE &&
            GetThreadTimes(thread, &created, &exited, &kernel, &user)) {
            start = ((ULONGLONG)created.dwHighDateTime << 32) | created.dwLowDateTime;
        }
        CloseHandle(thread);
    }
    return start;
}

// Threads with a state, each with a window it's reached through.
struct ThreadRecord {
    DWORD tid;
    ULONGLONG start;
    HWND window;
};
SRWLOCK g_threadsLock = SRWLOCK_INIT;
std::vector<ThreadRecord> g_threads;

// A window of a thread, message-only ones included (every XAML thread has
// one).
HWND FindThreadWindow(DWORD tid) {
    HWND found = nullptr;
    EnumThreadWindows(
        tid,
        [](HWND h, LPARAM p) -> BOOL {
            *(HWND*)p = h;
            return FALSE;
        },
        (LPARAM)&found);
    for (HWND h = nullptr; !found && (h = FindWindowExW(HWND_MESSAGE, h, nullptr, nullptr));) {
        if (GetWindowThreadProcessId(h, nullptr) == tid) {
            found = h;
        }
    }
    return found;
}

// This thread's state, made the first time. Null if the thread has no window
// to reach it by at unload, or the mod is unloading: then nothing may be
// registered on it.
ThreadState* GetThreadState() {
    if (t_state) {
        return t_state;
    }
    DWORD tid = GetCurrentThreadId();
    HWND window = FindThreadWindow(tid);
    if (!window) {
        return nullptr;
    }
    ULONGLONG start = ThreadStartTime(tid);
    AcquireSRWLockExclusive(&g_threadsLock);
    if (!g_unloading) {
        // Threads that ended (File Explorer windows closed) are dropped.
        std::erase_if(g_threads, [](ThreadRecord const& r) { return ThreadStartTime(r.tid) != r.start; });
        t_state = new ThreadState();
        g_threads.push_back({tid, start, window});
    }
    ReleaseSRWLockExclusive(&g_threadsLock);
    return t_state;
}

// The element a root's surfaces are found in (for thumbnails, whatever the
// island shows now).
wux::FrameworkElement RootElement(AttachedRoot const& r) {
    if (auto xamlRoot = r.xamlRoot.get()) {
        if (auto content = xamlRoot.Content().try_as<wux::FrameworkElement>()) {
            return content;
        }
    }
    return r.element.get();
}

// Open popups of a root: context menus, tooltips. Square; and for the
// taskbar's own, moved down onto it - their windows have transparent shadow
// room under the menu, so the window can't be the measure: the popup's
// layout is.
// Each correction is added the moment XAML places the popup (sets its
// VerticalOffset), so menus and tooltips open and animate where they rest:
// a popup seen before its first placement (tooltips are new popups each
// time) is fitted from its size then, and one placed again (menus are
// reused) gets the correction learned for it.
thread_local bool t_movingPopup;

void MovePopup(wuxc::Primitives::Popup const& popup, double offset) {
    FlagScope moving(t_movingPopup);
    popup.VerticalOffset(offset);
    t_changeCount++;
}

// The taskbar's edge in its popups' coordinates (the taskbar island's), DIPs:
// 0 unless another mod made the island taller than the taskbar. Taskbar
// popups open on the cursor's taskbar.
double TaskbarEdgeInRoot(wux::XamlRoot const& root) {
    HMONITOR monitor = CursorMonitor();
    bool bottom;
    LONG edge;
    if (!root || !GetTaskbarEdge(monitor, &bottom, &edge) || !bottom) {
        return 0;
    }
    for (PCWSTR cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        for (HWND tray = nullptr; (tray = FindWindowExW(nullptr, tray, cls, nullptr));) {
            DWORD pid = 0;
            if (!GetWindowThreadProcessId(tray, &pid) || pid != GetCurrentProcessId() ||
                MonitorFromWindow(tray, MONITOR_DEFAULTTONULL) != monitor) {
                continue;
            }
            HWND island = FindWindowExW(tray, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
            RECT rc;
            if (!island || !GetWindowRect(island, &rc)) {
                return 0;
            }
            double scale = root.RasterizationScale();
            double edgeDips = (edge - rc.top) / (scale > 0 ? scale : 1);
            return std::abs(edgeDips) <= 200 ? edgeDips : 0;
        }
    }
    return 0;
}

// How far a taskbar popup's panel is above the taskbar's edge, DIPs (negative:
// over it), with the panel at `top` in the island and `height` tall; its
// see-through outline goes past the edge.
double PopupGap(wux::XamlRoot const& root, wux::FrameworkElement const& child, double top, double height) {
    return TaskbarEdgeInRoot(root) - (top + height) + Outline(child).Bottom;
}

double PopupGap(wux::XamlRoot const& root, wux::FrameworkElement const& child, double top) {
    return PopupGap(root, child, top, child.ActualHeight());
}

std::shared_ptr<double> WatchPlacement(ThreadState& st, wuxc::Primitives::Popup const& popup) {
    std::erase_if(st.popups, [](PlacedPopup const& p) { return !p.popup.get(); });
    for (auto& p : st.popups) {
        if (p.popup.get() == popup) {
            return p.shift;
        }
    }
    auto shift = std::make_shared<double>(0.0);
    int64_t token = popup.RegisterPropertyChangedCallback(
        wuxc::Primitives::Popup::VerticalOffsetProperty(),
        [shift](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
            if (t_movingPopup || g_unloading || !g_flush || !TaskbarAtBottom(CursorMonitor())) {
                return;
            }
            try {
                auto p = sender.as<wuxc::Primitives::Popup>();
                double offset = p.VerticalOffset();
                double by = *shift;
                // Each placement from the panel's size, measured just before
                // it's placed: XAML can place a popup twice as it opens, at
                // different offsets. Unparented popups (all of the taskbar's)
                // put it at their offset. With no size yet, the correction
                // learned for this popup.
                auto child = p.Child().try_as<wux::FrameworkElement>();
                if (child && !VisualTreeHelper::GetParent(p)) {
                    auto m = child.Margin();
                    double height = child.DesiredSize().Height - m.Top - m.Bottom;
                    if (height <= 0) {
                        height = child.ActualHeight();
                    }
                    if (height > 0) {
                        double gap = PopupGap(p.XamlRoot(), child, offset + m.Top, height);
                        by = gap >= 0.5 && gap <= 40 ? gap : 0;
                    }
                }
                if (by != 0) {
                    MovePopup(p, offset + by);
                    *shift = by;
                }
            } catch (...) {
            }
        });
    st.popups.push_back({winrt::make_weak(popup), token, shift});
    return shift;
}

void ApplyPopups(ThreadState& st, wux::FrameworkElement const& root, bool taskbar) {
    auto xamlRoot = root.XamlRoot();
    if (!xamlRoot) {
        return;
    }
    bool flush = g_flush && taskbar && TaskbarAtBottom(CursorMonitor());
    for (auto const& popup : VisualTreeHelper::GetOpenPopupsForXamlRoot(xamlRoot)) {
        auto child = popup.Child().try_as<wux::FrameworkElement>();
        if (!child) {
            continue;
        }
        if (g_sharp) {
            SquareAll(child);
        }
        if (!flush) {
            continue;
        }
        // Watched as soon as it's open: its first placement may be still to
        // come.
        auto shift = WatchPlacement(st, popup);
        if (child.ActualHeight() > 0) {
            // From layout (where the popup places it), not rendering: menus
            // and tooltips slide in.
            auto slot = wux::Controls::Primitives::LayoutInformation::GetLayoutSlot(child);
            double gap = PopupGap(xamlRoot, child, slot.Y + child.Margin().Top);
            // A correction that went too far comes back too.
            if (std::abs(gap) >= 0.5 && std::abs(gap) <= 40) {
                MovePopup(popup, popup.VerticalOffset() + gap);
                *shift += gap;
                child.UpdateLayout();
            }
        }
    }
}

void ApplyThread() {
    auto* st = t_state;
    if (!st || g_unloading) {
        return;
    }
    std::erase_if(st->roots, [](AttachedRoot const& r) { return !r.element.get() && !r.xamlRoot.get(); });
    for (auto& r : st->roots) {
        auto e = RootElement(r);
        if (!e) {
            continue;
        }
        try {
            switch (r.kind) {
                case RootKind::Window:
                    ApplySurface(e, ThreadMonitor());
                    break;
                case RootKind::Thumbnails:
                    ApplyThumbnails(e);
                    ApplyPopups(*st, e, false);
                    break;
                case RootKind::Overflow:
                    ApplySurface(e, CursorMonitor());
                    ApplyPopups(*st, e, false);
                    break;
                case RootKind::Taskbar:
                    ApplyPopups(*st, e, true);
                    break;
                case RootKind::QuickSettings:
                    ApplySurface(e, CursorMonitor());
                    break;
            }
        } catch (...) {
            Wh_Log(L"Apply error %08X", (unsigned)winrt::to_hresult());
        }
    }
}

// Re-applies over the next second: popups build over several layout passes,
// and slide in. Stops early once three passes in a row change nothing.
// now=false from inside Windows' own property changes: only the timer,
// nothing applied right there.
void Schedule(bool now) {
    auto* st = t_state;
    if (!st || g_unloading) {
        return;
    }
    try {
        if (!st->timer) {
            auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue) {
                return;
            }
            st->timer = queue.CreateTimer();
            st->timer.IsRepeating(true);
            st->timer.Interval(std::chrono::milliseconds{90});
            st->tick = st->timer.Tick([](auto&&, auto&&) {
                auto* st = t_state;
                if (!st) {
                    return;
                }
                int before = t_changeCount;
                ApplyThread();
                st->idleTicks = t_changeCount == before ? st->idleTicks + 1 : 0;
                if (--st->ticksLeft <= 0 || st->idleTicks >= 3) {
                    st->timer.Stop();
                }
            });
        }
        // About a second: open animations end in that time.
        st->ticksLeft = 11;
        st->idleTicks = 0;
        st->timer.Start();
        if (now) {
            ApplyThread();
        }
    } catch (...) {
    }
}

// A pass as soon as the message loop runs again, then the usual ones: explorer
// makes a new thumbnail card for each showing, and it's found (and fitted)
// before it's drawn rather than on the next 90 ms tick. Only starts timers:
// safe from anywhere on the thread, explorer's own calls included.
void ScheduleSoon() {
    auto* st = t_state;
    if (!st || g_unloading) {
        return;
    }
    try {
        if (!st->soon) {
            auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue) {
                return;
            }
            st->soon = queue.CreateTimer();
            st->soon.IsRepeating(false);
            st->soon.Interval(std::chrono::milliseconds{1});
            st->soonTick = st->soon.Tick([](auto&&, auto&&) {
                if (t_state && !g_unloading) {
                    ApplyThread();
                }
            });
        }
        st->soon.Start();
    } catch (...) {
    }
    Schedule(false);
}

////////////////////////////////////////////////////////////////////////////////
// Window corners (DWM)

// Popup windows ask the window manager for rounded corners themselves
// (context menus, tooltips, Quick Settings); those requests are answered
// with square ones. Each window's own request is kept, and put back when
// "Square corners" is turned off and on unload.
bool IsPopupWindowClass(PCWSTR cls) {
    for (PCWSTR c : {L"Xaml_WindowedPopupClass", L"TopLevelWindowForOverflowXamlIsland", L"ControlCenterWindow",
                     L"XamlExplorerHostIslandWindow", L"Windows.UI.Core.CoreWindow"}) {
        if (_wcsicmp(cls, c) == 0) {
            return true;
        }
    }
    return false;
}

// A popup of the taskbar's: in explorer, only those of the taskbar's thread
// (not File Explorer's).
bool IsPopupWindow(HWND h) {
    WCHAR cls[64];
    if (g_role == Role::Other || !GetClassNameW(h, cls, ARRAYSIZE(cls)) || !IsPopupWindowClass(cls)) {
        return false;
    }
    if (g_role == Role::Explorer) {
        return _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") != 0 &&
               GetWindowThreadProcessId(h, nullptr) == TaskbarThread();
    }
    return true;
}

bool ShouldSquare(HWND h) {
    return g_sharp && !g_unloading && (!IsStartOrSearchRole() || g_start) && IsPopupWindow(h);
}

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;
DwmSetWindowAttribute_t g_dwmSetWindowAttribute;  // the real one (unhooked at unload)

// A popup that asked before the mod loaded: what it asked can't be read back.
constexpr DWORD kCornerNotSeen = 0xFFFFFFFF;

struct WindowCorner {
    HWND window;
    DWORD requested;  // the window's own preference (kCornerNotSeen: before the mod)
    bool squared;     // this mod's square one is set
};
SRWLOCK g_cornerLock = SRWLOCK_INIT;
std::vector<WindowCorner> g_corners;

// Under g_cornerLock.
WindowCorner& CornerRecord(HWND h) {
    for (auto& c : g_corners) {
        if (c.window == h) {
            return c;
        }
    }
    std::erase_if(g_corners, [](WindowCorner const& c) { return !IsWindow(c.window); });
    g_corners.push_back({h, kCornerNotSeen, false});
    return g_corners.back();
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND h, DWORD attribute, LPCVOID value, DWORD size) {
    if (attribute != DWMWA_WINDOW_CORNER_PREFERENCE || size != sizeof(DWORD) || !value || g_unloading ||
        !IsPopupWindow(h)) {
        return DwmSetWindowAttribute_Original(h, attribute, value, size);
    }
    bool square = ShouldSquare(h);
    AcquireSRWLockExclusive(&g_cornerLock);
    auto& c = CornerRecord(h);
    c.requested = *(const DWORD*)value;
    c.squared = square;
    ReleaseSRWLockExclusive(&g_cornerLock);
    if (square) {
        DWORD squareValue = DWMWCP_DONOTROUND;
        return DwmSetWindowAttribute_Original(h, attribute, &squareValue, sizeof(squareValue));
    }
    return DwmSetWindowAttribute_Original(h, attribute, value, size);
}

// A popup that asked before the mod loaded: it's put back round (all these
// shell popups are; the default can be square for borderless ones).
void SquareWindow(HWND h) {
    if (!DwmSetWindowAttribute_Original || !ShouldSquare(h)) {
        return;
    }
    AcquireSRWLockExclusive(&g_cornerLock);
    CornerRecord(h).squared = true;
    ReleaseSRWLockExclusive(&g_cornerLock);
    DWORD squareValue = DWMWCP_DONOTROUND;
    DwmSetWindowAttribute_Original(h, DWMWA_WINDOW_CORNER_PREFERENCE, &squareValue, sizeof(squareValue));
}

// Each window gets what the settings want now: square, or its own request.
// restore: its own request, for all (unload).
void UpdateWindowCorners(DwmSetWindowAttribute_t set, bool restore) {
    if (!set) {
        return;
    }
    std::vector<std::pair<HWND, DWORD>> changes;
    AcquireSRWLockExclusive(&g_cornerLock);
    std::erase_if(g_corners, [](WindowCorner const& c) { return !IsWindow(c.window); });
    for (auto& c : g_corners) {
        bool square = !restore && ShouldSquare(c.window);
        if (square != c.squared) {
            c.squared = square;
            DWORD own = c.requested == kCornerNotSeen ? (DWORD)DWMWCP_ROUND : c.requested;
            changes.push_back({c.window, square ? (DWORD)DWMWCP_DONOTROUND : own});
        }
    }
    if (restore) {
        g_corners.clear();
    }
    ReleaseSRWLockExclusive(&g_cornerLock);
    for (auto& [h, value] : changes) {
        set(h, DWMWA_WINDOW_CORNER_PREFERENCE, &value, sizeof(value));
    }
}

void CALLBACK OnPopupShown(HWINEVENTHOOK, DWORD, HWND h, LONG idObject, LONG idChild, DWORD, DWORD) {
    // This thread's own popups (the hook sees the whole process).
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !h || g_unloading ||
        GetWindowThreadProcessId(h, nullptr) != GetCurrentThreadId()) {
        return;
    }
    WCHAR cls[64];
    if (GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
        (_wcsicmp(cls, L"Xaml_WindowedPopupClass") == 0 ||
         _wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
         _wcsicmp(cls, L"ControlCenterWindow") == 0 || _wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0)) {
        SquareWindow(h);
        Schedule();
    }
}

void EnsurePopupHook(ThreadState& st) {
    if (!st.popupHook) {
        st.popupHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, OnPopupShown,
                                       GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Flyouts that start square

// Context menus take their rounded window clip from the menu's corner radius
// as they open, before they can be squared: so new flyouts in this process
// start square. OverlayCornerRadius is what Windows 11 flyouts and menus use
// for their outer corners (the taskbar's own buttons use another).
bool g_overlayOverridden;
DWORD g_overlayThread;
wf::IInspectable g_overlayOriginal{nullptr};

// A square corner radius as a value XAML itself made. Values given to XAML
// must not be made by this mod: a dictionary that still held one after the
// mod unloads would call into unloaded code (explorer crashes). Strings are
// made by Windows, so keys are fine.
wf::IInspectable SquareRadiusValue() {
    wuxc::Border border;
    border.CornerRadius(wux::CornerRadius{0, 0, 0, 0});
    return border.GetValue(wuxc::Border::CornerRadiusProperty());
}

void SquareFlyoutsFromStart() {
    if (g_overlayOverridden || !g_sharp || g_unloading) {
        return;
    }
    try {
        auto resources = wux::Application::Current().Resources();
        auto key = winrt::box_value(L"OverlayCornerRadius");
        auto original = resources.HasKey(key) ? resources.Lookup(key) : nullptr;
        resources.Insert(key, SquareRadiusValue());
        g_overlayOriginal = original;
        g_overlayThread = GetCurrentThreadId();
        g_overlayOverridden = true;
        Wh_Log(L"Flyouts start square");
    } catch (...) {
        Wh_Log(L"Overlay radius error %08X", (unsigned)winrt::to_hresult());
    }
}

void RestoreFlyoutCorners() {
    if (!g_overlayOverridden || g_overlayThread != GetCurrentThreadId()) {
        return;
    }
    try {
        auto resources = wux::Application::Current().Resources();
        auto key = winrt::box_value(L"OverlayCornerRadius");
        if (g_overlayOriginal) {
            resources.Insert(key, g_overlayOriginal);
        } else {
            resources.Remove(key);
        }
    } catch (...) {
    }
    g_overlayOverridden = false;
    g_overlayOriginal = nullptr;
}

// The desktop's and File Explorer's menus are WinUI 3: explorer's own WinUI 3
// app, whose resources each XAML thread (the desktop's, each File Explorer
// window's) has a copy of. The same corner resource is set on each, which
// squares all their WinUI 3 menus and flyouts.
namespace mux = winrt::Microsoft::UI::Xaml;

struct SavedValue {
    wf::IInspectable value{nullptr};  // Windows' value (null: none)
};
thread_local bool t_winuiSquared;
thread_local SavedValue* t_winuiOriginal;
SRWLOCK g_winuiLock = SRWLOCK_INIT;
struct WinUIThread {
    DWORD tid;
    ULONGLONG start;  // a reused ID is another thread, not squared yet
};
std::vector<WinUIThread> g_winuiThreads;  // threads squared

bool IsWinUIThreadSquared(DWORD tid) {
    ULONGLONG start = 0;
    AcquireSRWLockShared(&g_winuiLock);
    for (auto const& t : g_winuiThreads) {
        if (t.tid == tid) {
            start = t.start;
        }
    }
    ReleaseSRWLockShared(&g_winuiLock);
    return start && start == ThreadStartTime(tid);
}

bool IsWinUIWindowClass(PCWSTR cls) {
    return _wcsicmp(cls, L"XamlExplorerHostIslandWindow_WASDK") == 0 ||
           _wcsicmp(cls, L"Microsoft.UI.Content.PopupWindowSiteBridge") == 0 || _wcsicmp(cls, L"CabinetWClass") == 0;
}

// On a WinUI 3 thread.
void SquareWinUIMenus() {
    if (!g_sharp || !g_menus || g_unloading || t_winuiSquared || !GetModuleHandleW(L"Microsoft.UI.Xaml.dll")) {
        return;
    }
    // So that unloading reaches this thread.
    if (!GetThreadState()) {
        return;
    }
    try {
        if (auto app = mux::Application::Current()) {
            auto resources = app.Resources();
            auto key = winrt::box_value(L"OverlayCornerRadius");
            auto original = resources.HasKey(key) ? resources.Lookup(key) : nullptr;
            // Made by WinUI 3 itself (see SquareRadiusValue).
            mux::Controls::Border border;
            border.CornerRadius(mux::CornerRadius{0, 0, 0, 0});
            resources.Insert(key, border.GetValue(mux::Controls::Border::CornerRadiusProperty()));
            t_winuiOriginal = new SavedValue{original};
            t_winuiSquared = true;
            DWORD tid = GetCurrentThreadId();
            ULONGLONG start = ThreadStartTime(tid);
            AcquireSRWLockExclusive(&g_winuiLock);
            std::erase_if(g_winuiThreads,
                          [tid](WinUIThread const& t) { return t.tid == tid || ThreadStartTime(t.tid) != t.start; });
            g_winuiThreads.push_back({tid, start});
            ReleaseSRWLockExclusive(&g_winuiLock);
            Wh_Log(L"Desktop and File Explorer menus square (thread %u)", GetCurrentThreadId());
        }
    } catch (...) {
        Wh_Log(L"WinUI menus error %08X", (unsigned)winrt::to_hresult());
    }
}

// On a thread SquareWinUIMenus squared.
void RestoreWinUIMenus() {
    if (!t_winuiSquared) {
        return;
    }
    try {
        auto resources = mux::Application::Current().Resources();
        auto key = winrt::box_value(L"OverlayCornerRadius");
        if (t_winuiOriginal && t_winuiOriginal->value) {
            resources.Insert(key, t_winuiOriginal->value);
        } else {
            resources.Remove(key);
        }
    } catch (...) {
    }
    delete t_winuiOriginal;
    t_winuiOriginal = nullptr;
    t_winuiSquared = false;
    AcquireSRWLockExclusive(&g_winuiLock);
    std::erase_if(g_winuiThreads, [tid = GetCurrentThreadId()](WinUIThread const& t) { return t.tid == tid; });
    ReleaseSRWLockExclusive(&g_winuiLock);
}

// A window on each thread of this process that may run WinUI 3: its island
// and popups, and File Explorer windows.
std::vector<HWND> WinUIThreadWindows() {
    std::vector<HWND> windows;
    std::vector<DWORD> threads;
    for (PCWSTR cls : {L"XamlExplorerHostIslandWindow_WASDK", L"Microsoft.UI.Content.PopupWindowSiteBridge",
                       L"CabinetWClass"}) {
        for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, cls, nullptr));) {
            DWORD pid = 0;
            DWORD tid = GetWindowThreadProcessId(h, &pid);
            if (pid == GetCurrentProcessId() && std::find(threads.begin(), threads.end(), tid) == threads.end()) {
                threads.push_back(tid);
                windows.push_back(h);
            }
        }
    }
    return windows;
}

////////////////////////////////////////////////////////////////////////////////
// Attaching roots

bool IsAttached(ThreadState& st, wux::FrameworkElement const& e) {
    auto xamlRoot = e.XamlRoot();
    return std::any_of(st.roots.begin(), st.roots.end(), [&](AttachedRoot const& r) {
        return r.element.get() == e || (xamlRoot && r.xamlRoot.get() == xamlRoot);
    });
}

void WatchSize(AttachedRoot& r, wux::FrameworkElement const& e) {
    // Inside XAML's own layout: only the timer, nothing laid out there.
    r.sizes.push_back({winrt::make_weak(e), e.SizeChanged([](auto&&, auto&&) { Schedule(false); })});
}

// now: apply right away (false inside Windows' own calls: the timer does).
void AttachRoot(RootKind kind, wux::FrameworkElement const& e, bool now) {
    // Unloading: nothing new that the unload might not reach.
    if (g_unloading || !e) {
        return;
    }
    auto* st = GetThreadState();
    if (!st || IsAttached(*st, e)) {
        return;
    }
    AttachedRoot r{kind, winrt::make_weak(e)};
    if (kind == RootKind::Thumbnails || kind == RootKind::Taskbar) {
        if (auto xamlRoot = e.XamlRoot()) {
            r.xamlRoot = winrt::make_weak(xamlRoot);
        }
    } else if (kind == RootKind::QuickSettings) {
        // Its sub-pages (Wi-Fi list, sound output) open in #L2Frame.
        if (auto frame = FindByName(e, L"L2Frame").try_as<wuxc::ContentControl>()) {
            auto token = frame.RegisterPropertyChangedCallback(wuxc::ContentControl::ContentProperty(),
                                                               [](auto&&, auto&&) { Schedule(false); });
            r.callbacks.push_back({winrt::make_weak(frame.as<wux::DependencyObject>()), token});
            WatchSize(r, frame);
        }
        WatchSize(r, e);
    } else if (kind == RootKind::Overflow) {
        WatchSize(r, e);
    }
    st->roots.push_back(std::move(r));
    if (kind != RootKind::Window) {
        EnsurePopupHook(*st);
    }
    if (kind == RootKind::Taskbar) {
        st->taskbar = true;
        SquareFlyoutsFromStart();
    }
    Wh_Log(L"Attached %s", winrt::get_class_name(e).c_str());
    Schedule(now);
}

// The root for an element in it.
wux::FrameworkElement RootFor(RootKind kind, wux::FrameworkElement const& e) {
    // Quick Settings: the window's whole content.
    if (kind == RootKind::QuickSettings) {
        auto xamlRoot = e.XamlRoot();
        return xamlRoot ? xamlRoot.Content().try_as<wux::FrameworkElement>() : nullptr;
    }
    return e;
}

void OnPendingLoaded(wf::IInspectable const& sender, wux::RoutedEventArgs const&) {
    auto* st = t_state;
    if (!st) {
        return;
    }
    try {
        auto element = sender.as<wux::FrameworkElement>();
        bool found = false;
        RootKind kind{};
        for (auto it = st->pending.begin(); it != st->pending.end();) {
            auto pending = it->element.get();
            if (pending && pending == element) {
                pending.Loaded(it->token);
                kind = it->kind;
                found = true;
            }
            it = !pending || pending == element ? st->pending.erase(it) : it + 1;
        }
        if (found && !g_unloading) {
            if (auto root = RootFor(kind, element)) {
                AttachRoot(kind, root, false);
            }
        }
    } catch (...) {
        Wh_Log(L"Attach error %08X", (unsigned)winrt::to_hresult());
    }
}

void AttachWhenLoaded(RootKind kind, wux::FrameworkElement const& e) {
    if (g_unloading || !e) {
        return;
    }
    auto* st = GetThreadState();
    if (!st) {
        return;
    }
    if (e.IsLoaded()) {
        if (auto root = RootFor(kind, e)) {
            AttachRoot(kind, root, false);
        }
        return;
    }
    std::erase_if(st->pending, [](PendingLoad const& p) { return !p.element.get(); });
    for (auto& p : st->pending) {
        if (p.element.get() == e) {
            return;
        }
    }
    st->pending.push_back({winrt::make_weak(e), e.Loaded(&OnPendingLoaded), kind});
}

bool HasRoot(ThreadState const& st, RootKind kind) {
    return std::any_of(st.roots.begin(), st.roots.end(),
                       [&](AttachedRoot const& r) { return r.kind == kind && r.element.get(); });
}

////////////////////////////////////////////////////////////////////////////////
// CoreWindow threads (ShellExperienceHost, Start, Search)

BOOL CALLBACK FirstCoreWindow(HWND h, LPARAM p) {
    WCHAR cls[64];
    if (GetClassNameW(h, cls, ARRAYSIZE(cls)) && _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        *(HWND*)p = h;
        return FALSE;
    }
    return TRUE;
}

HMONITOR ThreadMonitor() {
    HWND h = nullptr;
    EnumThreadWindows(GetCurrentThreadId(), FirstCoreWindow, (LPARAM)&h);
    return h ? MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST) : CursorMonitor();
}

// CoreWindow threads attached: the watcher (below) only acts on new ones.
SRWLOCK g_coreLock = SRWLOCK_INIT;
std::vector<DWORD> g_coreThreads;

bool CoreThreadAttached(DWORD tid) {
    AcquireSRWLockShared(&g_coreLock);
    bool found = std::find(g_coreThreads.begin(), g_coreThreads.end(), tid) != g_coreThreads.end();
    ReleaseSRWLockShared(&g_coreLock);
    return found;
}

void AttachCoreWindowThread() {
    if (g_unloading || (t_state && t_state->visibilityToken)) {
        return;
    }
    // Null, or E_FAIL (Window, Content, VisibilityChanged), while the app is
    // still starting (Start and Search prelaunch): tried again when it shows.
    wux::FrameworkElement content{nullptr};
    try {
        auto window = wux::Window::Current();
        if (!window) {
            return;
        }
        auto* st = GetThreadState();
        if (!st) {
            return;
        }
        content = window.Content().try_as<wux::FrameworkElement>();
        st->visibilityToken = window.VisibilityChanged(
            [](wf::IInspectable const&, winrt::Windows::UI::Core::VisibilityChangedEventArgs const& args) {
                if (!args.Visible() || g_unloading) {
                    return;
                }
                // Content can be swapped while hidden: attach what's there now.
                try {
                    if (auto content = wux::Window::Current().Content().try_as<wux::FrameworkElement>()) {
                        AttachRoot(RootKind::Window, content, false);
                    }
                } catch (...) {
                }
                Schedule();
            });
    } catch (...) {
        Wh_Log(L"Window not ready (%08X): tried again when it shows", (unsigned)winrt::to_hresult());
        return;
    }
    try {
        AcquireSRWLockExclusive(&g_coreLock);
        g_coreThreads.push_back(GetCurrentThreadId());
        ReleaseSRWLockExclusive(&g_coreLock);
        if (content) {
            AttachRoot(RootKind::Window, content, true);
        }
    } catch (...) {
        Wh_Log(L"Attach error %08X", (unsigned)winrt::to_hresult());
    }
}

// The taskbar's thread (explorer): its flyouts start square, its popup
// windows are watched. Taskbars are attached as they load or on a right-click.
void AttachTaskbarThread() {
    if (g_unloading || !GetModuleHandleW(L"Windows.UI.Xaml.dll")) {
        return;
    }
    auto* st = GetThreadState();
    if (!st) {
        return;
    }
    st->taskbar = true;
    EnsurePopupHook(*st);
    SquareFlyoutsFromStart();
}

////////////////////////////////////////////////////////////////////////////////
// Running code on a UI thread: a message sent to one of its windows, which
// returns once the code has run there.

using ThreadProc = void (*)(void* param);

bool RunFromWindowThread(HWND hWnd, ThreadProc proc, void* param) {
    static const UINT runMessage = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct Call {
        ThreadProc proc;
        void* param;
    };

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) {
        return false;
    }
    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runMessage) {
                    auto* call = (Call*)cwp->lParam;
                    call->proc(call->param);
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) {
        return false;
    }
    Call call{proc, param};
    SendMessageW(hWnd, runMessage, 0, (LPARAM)&call);
    UnhookWindowsHookEx(hook);
    return true;
}

// On each thread with a state, through the window recorded for it (or another
// of its windows, if that one's gone).
void RunOnEachThread(ThreadProc proc) {
    AcquireSRWLockShared(&g_threadsLock);
    auto threads = g_threads;
    ReleaseSRWLockShared(&g_threadsLock);
    for (auto& t : threads) {
        HWND h = t.window;
        if (!IsWindow(h) || GetWindowThreadProcessId(h, nullptr) != t.tid) {
            h = FindThreadWindow(t.tid);
        }
        if (!h || !RunFromWindowThread(h, proc, nullptr)) {
            Wh_Log(L"Thread %u not reached (ended)", t.tid);
        }
    }
}

// A window created after the mod loaded: run once its thread is idle. Hooks
// still waiting are removed on unload (they'd call into unloaded code).
UINT g_laterMsg;
SRWLOCK g_laterLock = SRWLOCK_INIT;
std::vector<HHOOK> g_laterHooks;

bool TakeLaterHook(HHOOK hook) {
    AcquireSRWLockExclusive(&g_laterLock);
    bool found = std::erase(g_laterHooks, hook) > 0;
    ReleaseSRWLockExclusive(&g_laterLock);
    return found;
}

LRESULT CALLBACK LaterHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && w == PM_REMOVE) {
        auto* msg = (MSG*)l;
        if (msg->message == g_laterMsg && g_laterMsg) {
            if (TakeLaterHook((HHOOK)msg->lParam)) {
                if (!g_unloading) {
                    AttachCoreWindowThread();
                }
                UnhookWindowsHookEx((HHOOK)msg->lParam);
            }
            msg->lParam = 0;
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

void AttachCoreWindowLater(HWND h) {
    DWORD tid = GetWindowThreadProcessId(h, nullptr);
    if (!g_laterMsg) {
        g_laterMsg = RegisterWindowMessageW(L"SharpAndFlush_Later");
    }
    if (HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, LaterHook, nullptr, tid)) {
        AcquireSRWLockExclusive(&g_laterLock);
        g_laterHooks.push_back(hook);
        ReleaseSRWLockExclusive(&g_laterLock);
        if (!PostMessageW(h, g_laterMsg, 0, (LPARAM)hook) && TakeLaterHook(hook)) {
            UnhookWindowsHookEx(hook);
        }
    }
}

void RemoveLaterHooks() {
    AcquireSRWLockExclusive(&g_laterLock);
    auto hooks = std::move(g_laterHooks);
    g_laterHooks.clear();
    ReleaseSRWLockExclusive(&g_laterLock);
    for (HHOOK hook : hooks) {
        UnhookWindowsHookEx(hook);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Watcher: when a window of this process shows that isn't handled yet, handle
// it now. Processes started with Windows (or after sign-in) load the mod
// while their windows are still being built, which the first attempt can
// miss; this catches them at the latest on their first showing. Also each
// new File Explorer window's thread (WinUI 3 menus).

void CALLBACK OnWindowShown(HWINEVENTHOOK, DWORD, HWND h, LONG idObject, LONG idChild, DWORD, DWORD) {
    WCHAR cls[64];
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !h || g_unloading ||
        !GetClassNameW(h, cls, ARRAYSIZE(cls))) {
        return;
    }
    if (g_role == Role::Shell || IsStartOrSearchRole()) {
        if (_wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0 &&
            !CoreThreadAttached(GetWindowThreadProcessId(h, nullptr))) {
            RunFromWindowThread(h, [](void*) { AttachCoreWindowThread(); }, nullptr);
        }
    } else if (g_role == Role::Explorer && IsWinUIWindowClass(cls)) {
        if (g_sharp && g_menus && !IsWinUIThreadSquared(GetWindowThreadProcessId(h, nullptr))) {
            RunFromWindowThread(h, [](void*) { SquareWinUIMenus(); }, nullptr);
        }
    }
}

HANDLE g_watchThread;
DWORD g_watchThreadId;

DWORD WINAPI WatchThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);  // a queue for WM_QUIT
    DWORD pid = GetCurrentProcessId();
    HWINEVENTHOOK shown =
        SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, OnWindowShown, pid, 0, WINEVENT_OUTOFCONTEXT);
    // Start and Search are uncloaked rather than shown.
    HWINEVENTHOOK uncloaked = SetWinEventHook(EVENT_OBJECT_UNCLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, OnWindowShown,
                                              pid, 0, WINEVENT_OUTOFCONTEXT);
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }
    if (shown) {
        UnhookWinEvent(shown);
    }
    if (uncloaked) {
        UnhookWinEvent(uncloaked);
    }
    return 0;
}

void StartWatcher() {
    g_watchThread = CreateThread(nullptr, 0, WatchThread, nullptr, 0, &g_watchThreadId);
}

void StopWatcher() {
    if (!g_watchThread) {
        return;
    }
    while (!PostThreadMessageW(g_watchThreadId, WM_QUIT, 0, 0) &&
           WaitForSingleObject(g_watchThread, 10) == WAIT_TIMEOUT) {
    }
    WaitForSingleObject(g_watchThread, INFINITE);
    CloseHandle(g_watchThread);
    g_watchThread = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Explorer: the taskbar's islands, from Taskbar.View.dll and SystemTray.dll

// A taskbar (one per monitor) as it's made: its context menus.
using TaskbarFrame_TaskbarFrame_t = void*(WINAPI*)(void* pThis);
TaskbarFrame_TaskbarFrame_t TaskbarFrame_TaskbarFrame_Original;
void* WINAPI TaskbarFrame_TaskbarFrame_Hook(void* pThis) {
    void* ret = TaskbarFrame_TaskbarFrame_Original(pThis);
    if (!g_unloading) {
        try {
            wux::FrameworkElement frame{nullptr};
            ((::IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(frame));
            if (frame) {
                AttachWhenLoaded(RootKind::Taskbar, frame);
            }
        } catch (...) {
            Wh_Log(L"Taskbar error %08X", (unsigned)winrt::to_hresult());
        }
    }
    return ret;
}

// A right-click on a taskbar made before the mod loaded.
using TaskbarController_OnTaskbarContextRequested_t = void(WINAPI*)(void* pThis, void* sender, void* args);
TaskbarController_OnTaskbarContextRequested_t TaskbarController_OnTaskbarContextRequested_Original;
void WINAPI TaskbarController_OnTaskbarContextRequested_Hook(void* pThis, void* sender, void* args) {
    TaskbarController_OnTaskbarContextRequested_Original(pThis, sender, args);
    if (g_unloading || !sender) {
        return;
    }
    try {
        auto const& element = *static_cast<wux::UIElement const*>(sender);
        if (auto xamlRoot = element ? element.XamlRoot() : nullptr) {
            if (auto content = xamlRoot.Content().try_as<wux::FrameworkElement>()) {
                AttachRoot(RootKind::Taskbar, content, false);
            }
        }
        ScheduleSoon();
    } catch (...) {
        Wh_Log(L"Taskbar menu error %08X", (unsigned)winrt::to_hresult());
    }
}

// The pointer comes onto a taskbar (made before the mod loaded): attached
// before its first tooltip opens.
using TaskbarFrame_OnPointerEntered_t = int(WINAPI*)(void* pThis, void* args);
TaskbarFrame_OnPointerEntered_t TaskbarFrame_OnPointerEntered_Original;
int WINAPI TaskbarFrame_OnPointerEntered_Hook(void* pThis, void* args) {
    int result = TaskbarFrame_OnPointerEntered_Original(pThis, args);
    if (g_unloading || !pThis) {
        return result;
    }
    try {
        // `this` is the frame's IControlOverrides.
        wux::FrameworkElement frame{nullptr};
        if (SUCCEEDED(static_cast<::IUnknown*>(pThis)->QueryInterface(winrt::guid_of<wux::FrameworkElement>(),
                                                                      winrt::put_abi(frame))) &&
            frame) {
            if (auto xamlRoot = frame.XamlRoot()) {
                if (auto content = xamlRoot.Content().try_as<wux::FrameworkElement>()) {
                    AttachRoot(RootKind::Taskbar, content, false);
                }
            }
        }
    } catch (...) {
        Wh_Log(L"Taskbar error %08X", (unsigned)winrt::to_hresult());
    }
    return result;
}

// Thumbnails: explorer places the card (one frame per taskbar, a new card for
// each showing). This is inside explorer's update: the card is only watched
// here, so it's fitted as explorer sets its place (Canvas.Top); the rest
// waits for the timer.
ThumbsState* OnThumbnailsUpdate(void* pThis) {
    wux::FrameworkElement frame{nullptr};
    ((::IUnknown*)pThis)->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(frame));
    if (!frame) {
        // Builds without thumbnail transition animations.
        ((::IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(frame));
    }
    if (!frame) {
        return nullptr;
    }
    AttachRoot(RootKind::Thumbnails, frame, false);
    if (!t_state || g_unloading) {
        return nullptr;
    }
    auto* s = ThumbsFor(frame.XamlRoot(), true);
    if (s) {
        if (auto grid = ThumbsGrid(frame)) {
            WatchThumbs(*s, grid, true);
        }
    }
    return s;
}

using FlyoutFrame_UpdateFlyoutPosition_t = void(WINAPI*)(void* pThis);
FlyoutFrame_UpdateFlyoutPosition_t FlyoutFrame_UpdateFlyoutPosition_Original;
void WINAPI FlyoutFrame_UpdateFlyoutPosition_Hook(void* pThis) {
    ThumbsState* s = nullptr;
    if (!g_unloading) {
        try {
            s = OnThumbnailsUpdate(pThis);
        } catch (...) {
            Wh_Log(L"Thumbnails error %08X", (unsigned)winrt::to_hresult());
        }
    }
    // Explorer clips this island's window as it places the card: that's how
    // the island is known (SetWindowRgn_Hook).
    auto* previous = std::exchange(t_thumbsUpdating, s);
    FlyoutFrame_UpdateFlyoutPosition_Original(pThis);
    t_thumbsUpdating = previous;
    ScheduleSoon();
}

// Tray overflow: its root is measured while explorer shows it, and attached
// once the showing is done.
struct OverflowShowing {
    wux::FrameworkElement root{nullptr};
};
thread_local OverflowShowing* t_overflowShowing;

using OverflowXamlIslandManager_Show_t = void(WINAPI*)(void* pThis, POINT point, int deviceKind);
OverflowXamlIslandManager_Show_t OverflowXamlIslandManager_Show_Original;
void WINAPI OverflowXamlIslandManager_Show_Hook(void* pThis, POINT point, int deviceKind) {
    OverflowShowing showing;
    auto* previous = std::exchange(t_overflowShowing, &showing);
    OverflowXamlIslandManager_Show_Original(pThis, point, deviceKind);
    t_overflowShowing = previous;
    if (showing.root && !g_unloading) {
        try {
            AttachRoot(RootKind::Overflow, showing.root, false);
            Schedule();
        } catch (...) {
            Wh_Log(L"Overflow error %08X", (unsigned)winrt::to_hresult());
        }
    }
}

using NotificationAreaOverflow_Measure_t = void(WINAPI*)(void const* pThis, wf::Size const* size);
NotificationAreaOverflow_Measure_t NotificationAreaOverflow_Measure_Original;
void WINAPI NotificationAreaOverflow_Measure_Hook(void const* pThis, wf::Size const* size) {
    NotificationAreaOverflow_Measure_Original(pThis, size);
    auto* showing = t_overflowShowing;
    if (!showing || showing->root || g_unloading) {
        return;
    }
    try {
        // A projected object: `this` holds its interface.
        auto const& object = *static_cast<wf::IInspectable const*>(pThis);
        if (object && winrt::get_class_name(object) == L"SystemTray.NotificationAreaOverflow") {
            showing->root = object.try_as<wux::FrameworkElement>();
        }
    } catch (...) {
    }
}

////////////////////////////////////////////////////////////////////////////////
// ShellHost: Quick Settings, from ControlCenter.dll

// The page's named elements as it's built (ShellHost starting): the first
// that loads leads to the root.
using ControlCenterPage_Connect_t = int(WINAPI*)(void* pThis, int connectionId, void* target);
ControlCenterPage_Connect_t ControlCenterPage_Connect_Original;
int WINAPI ControlCenterPage_Connect_Hook(void* pThis, int connectionId, void* target) {
    int result = ControlCenterPage_Connect_Original(pThis, connectionId, target);
    if (!g_unloading && target) {
        try {
            wux::FrameworkElement element{nullptr};
            if (SUCCEEDED(static_cast<::IUnknown*>(target)->QueryInterface(winrt::guid_of<wux::FrameworkElement>(),
                                                                            winrt::put_abi(element))) &&
                element) {
                AttachWhenLoaded(RootKind::QuickSettings, element);
            }
        } catch (...) {
            Wh_Log(L"Quick Settings error %08X", (unsigned)winrt::to_hresult());
        }
    }
    return result;
}

// Each time Quick Settings opens (a page built before the mod loaded).
using ControlCenterPage_OnShowing_t = int(WINAPI*)(void* pThis, void* args);
ControlCenterPage_OnShowing_t ControlCenterPage_OnShowing_Original;
int WINAPI ControlCenterPage_OnShowing_Hook(void* pThis, void* args) {
    int result = ControlCenterPage_OnShowing_Original(pThis, args);
    if (!g_unloading && pThis) {
        try {
            if (t_state && HasRoot(*t_state, RootKind::QuickSettings)) {
                Schedule(false);
            } else {
                // `this` is the page's IControlCenterFrame.
                wux::FrameworkElement page{nullptr};
                if (SUCCEEDED(static_cast<::IUnknown*>(pThis)->QueryInterface(
                        winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(page))) &&
                    page) {
                    AttachWhenLoaded(RootKind::QuickSettings, page);
                }
            }
        } catch (...) {
            Wh_Log(L"Quick Settings error %08X", (unsigned)winrt::to_hresult());
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Symbol hooks, also for modules loaded later

WORD ModuleMajorVersion(HMODULE module) {
    HRSRC resource = FindResourceW(module, MAKEINTRESOURCEW(VS_VERSION_INFO), RT_VERSION);
    HGLOBAL global = resource ? LoadResource(module, resource) : nullptr;
    void* data = global ? LockResource(global) : nullptr;
    VS_FIXEDFILEINFO* info = nullptr;
    UINT length = 0;
    if (!data || !VerQueryValueW(data, L"\\", (void**)&info, &length) || length < sizeof(VS_FIXEDFILEINFO)) {
        return 0;
    }
    return HIWORD(info->dwFileVersionMS);
}

HMODULE TaskbarViewModule() {
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    return module ? module : GetModuleHandleW(L"ExplorerExtensions.dll");
}

// SystemTray.dll; before Taskbar.View.dll 2604 the tray was part of it.
HMODULE TrayModule() {
    if (HMODULE module = GetModuleHandleW(L"SystemTray.dll")) {
        return module;
    }
    static HMODULE checked;
    static bool hasTray;
    HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
    if (view && view != checked) {
        WORD major = ModuleMajorVersion(view);
        hasTray = major && major < 2604;
        checked = view;
    }
    return view && hasTray ? view : nullptr;
}

// The tray's symbols: SystemTray.dll, or Taskbar.View.dll before 2604.
#define TRAY_SYMBOL_HOOKS \
        { \
            {LR"(public: void __cdecl winrt::SystemTray::OverflowXamlIslandManager::Show(struct tagPOINT,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind))"}, \
            &OverflowXamlIslandManager_Show_Original, \
            OverflowXamlIslandManager_Show_Hook, \
            true, \
        }, \
        { \
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IUIElement<struct winrt::SystemTray::NotificationAreaOverflow>::Measure(struct winrt::Windows::Foundation::Size const &)const )"}, \
            &NotificationAreaOverflow_Measure_Original, \
            NotificationAreaOverflow_Measure_Hook, \
            true, \
        },

// Taskbar.View.dll, ExplorerExtensions.dll. withTray: the tray is in it too
// (before 2604), and its symbols go in the same batch: each further
// HookSymbols call on a module throws away Windhawk's symbol cache for it.
bool HookTaskbarView(HMODULE module, bool withTray) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: __cdecl winrt::Taskbar::implementation::TaskbarFrame::TaskbarFrame(void))"},
            &TaskbarFrame_TaskbarFrame_Original,
            TaskbarFrame_TaskbarFrame_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnTaskbarContextRequested(struct winrt::Windows::UI::Xaml::UIElement const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &))"},
            &TaskbarController_OnTaskbarContextRequested_Original,
            TaskbarController_OnTaskbarContextRequested_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerEntered(void *))"},
            &TaskbarFrame_OnPointerEntered_Original,
            TaskbarFrame_OnPointerEntered_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::FlyoutFrame::UpdateFlyoutPosition(void))"},
            &FlyoutFrame_UpdateFlyoutPosition_Original,
            FlyoutFrame_UpdateFlyoutPosition_Hook,
            true,  // XAML thumbnails, from late Windows 11 24H2
        },
        TRAY_SYMBOL_HOOKS  // last two: left out when the tray is elsewhere
    };
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks) - (withTray ? 0 : 2));
}

bool HookTray(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {TRAY_SYMBOL_HOOKS};
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

bool HookControlCenter(HMODULE module) {
    // ControlCenter.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterPage,struct winrt::Windows::UI::Xaml::Markup::IComponentConnector>::Connect(int,void *))"},
            &ControlCenterPage_Connect_Original,
            ControlCenterPage_Connect_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterPage,struct winrt::ControlCenter::IControlCenterFrame>::OnShowing(void *))"},
            &ControlCenterPage_OnShowing_Original,
            ControlCenterPage_OnShowing_Hook,
            true,
        },
    };
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

SRWLOCK g_hookLock = SRWLOCK_INIT;
std::atomic<bool> g_taskbarViewHooked;
std::atomic<bool> g_trayHooked;
std::atomic<bool> g_controlCenterHooked;

bool AllModulesHooked() {
    if (g_role == Role::Explorer) {
        return g_taskbarViewHooked && g_trayHooked;
    }
    return g_role != Role::ShellHost || g_controlCenterHooked;
}

// Set while this thread hooks: the symbol engine's own DLL loads come back
// through LoadLibraryExW_Hook.
thread_local bool t_hooking;
// A module came while another thread hooked: that thread goes again.
std::atomic<bool> g_hookAgain;

// A module this process hooks is in and not hooked yet.
bool UnhookedModuleLoaded() {
    if (g_role == Role::Explorer) {
        return (!g_taskbarViewHooked && TaskbarViewModule()) || (!g_trayHooked && TrayModule());
    }
    return g_role == Role::ShellHost && !g_controlCenterHooked && GetModuleHandleW(L"ControlCenter.dll");
}

// applyNow: outside Wh_ModInit. Never waits for the lock: a DLL load can
// come under the loader lock, which the symbol engine needs too.
void HookLoadedModules(bool applyNow) {
    if (t_hooking || AllModulesHooked()) {
        return;
    }
    if (!TryAcquireSRWLockExclusive(&g_hookLock)) {
        g_hookAgain = true;
        if (!TryAcquireSRWLockExclusive(&g_hookLock)) {
            return;  // the holder sees g_hookAgain after it lets go
        }
    }
    t_hooking = true;
    g_hookAgain = false;
    bool hooked = false;
    if (!g_unloading) {
        if (g_role == Role::Explorer) {
            HMODULE view = g_taskbarViewHooked ? nullptr : TaskbarViewModule();
            HMODULE tray = g_trayHooked ? nullptr : TrayModule();
            if (view) {
                bool withTray = tray == view;
                g_taskbarViewHooked = true;
                g_trayHooked = g_trayHooked || withTray;
                Wh_Log(L"Taskbar symbols...");
                bool ok = HookTaskbarView(view, withTray);
                hooked |= ok;
                Wh_Log(L"Taskbar hooks %s", ok ? L"set" : L"failed");
                if (withTray) {
                    Wh_Log(L"Tray hooks %s (in Taskbar.View.dll)", ok ? L"set" : L"failed");
                    tray = nullptr;
                }
            }
            if (HMODULE module = tray) {
                g_trayHooked = true;
                Wh_Log(L"Tray symbols...");
                bool ok = HookTray(module);
                hooked |= ok;
                Wh_Log(L"Tray hooks %s", ok ? L"set" : L"failed");
            }
        } else if (g_role == Role::ShellHost) {
            if (HMODULE module = g_controlCenterHooked ? nullptr : GetModuleHandleW(L"ControlCenter.dll")) {
                g_controlCenterHooked = true;
                Wh_Log(L"Quick Settings symbols...");
                bool ok = HookControlCenter(module);
                hooked |= ok;
                Wh_Log(L"Quick Settings hooks %s", ok ? L"set" : L"failed");
            }
        }
    }
    if (hooked && applyNow) {
        Wh_ApplyHookOperations();
    }
    ReleaseSRWLockExclusive(&g_hookLock);
    t_hooking = false;
    if (g_hookAgain.exchange(false) && UnhookedModuleLoaded()) {
        HookLoadedModules(applyNow);
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && !g_unloading && !t_hooking &&
        !(flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)) &&
        UnhookedModuleLoaded()) {
        HookLoadedModules(true);
    }
    return module;
}

////////////////////////////////////////////////////////////////////////////////
// Function hooks

// A thumbnails island's region, set by explorer: moved like the card.
int WINAPI SetWindowRgn_Hook(HWND h, HRGN rgn, BOOL redraw) {
    if (!IsIslandWindow(h)) {
        return SetWindowRgn_Original(h, rgn, redraw);
    }
    // Explorer placing an island's card clips that island: now it's known,
    // and the card is fitted for it (it may have been for a guess) before the
    // region is shaped.
    if (auto* s = t_thumbsUpdating; s && !g_unloading && GetWindowThreadProcessId(h, nullptr) == GetCurrentThreadId()) {
        s->island = h;
        try {
            if (auto grid = s->grid.get()) {
                PlaceThumbs(*s, grid, true);
            }
        } catch (...) {
        }
    }
    // Explorer's region is kept; what's set is it moved and cut like the card
    // (none: the whole window, cut).
    bool shaped = false;
    HRGN made = nullptr;
    bool known = false;
    AcquireSRWLockExclusive(&g_regionLock);
    if (auto* r = FindRegion(h)) {
        known = true;
        ForgetRegion(*r);
        r->ours = false;
        r->explorersNone = !rgn;
        bool shape = (r->shift || r->clipBottom != LONG_MAX) && g_flush && !g_unloading;
        if (rgn) {
            r->explorers = CopyRegion(rgn);
            if (r->explorers && shape) {
                ShapeRegion(rgn, r->explorers, r->shift, r->clipBottom);
                shaped = true;
            }
        } else if (shape && r->clipBottom != LONG_MAX) {
            made = CutOnlyRegion(r->clipBottom);
            if (made) {
                rgn = made;
                shaped = true;
            }
        }
    }
    ReleaseSRWLockExclusive(&g_regionLock);
    // Explorer is showing (or changing) a thumbnail card: find and fit the new
    // card before it's drawn.
    if (known) {
        ScheduleSoon();
    }
    int result = SetWindowRgn_Original(h, rgn, redraw);
    if (!result && made) {
        DeleteObject(made);  // not the window's: still this mod's
    }
    if (result && shaped) {
        AcquireSRWLockExclusive(&g_regionLock);
        if (auto* r = FindRegion(h)) {
            r->ours = RegionBox(h, &r->known);
        }
        ReleaseSRWLockExclusive(&g_regionLock);
    }
    return result;
}

// The taskbar's popup windows (its menus and tooltips) are a little larger
// than what they show (room for a shadow), and Windows slides them in by
// moving the window up. Resting on the taskbar, each is cut at the taskbar's
// edge, so it rises from behind the taskbar, as the button menus do, rather
// than over it. Taskbar thread only.
struct PopupCut {
    HWND window;
    LONG bottom;  // px from the window's top
};
thread_local std::vector<PopupCut>* t_popupCuts;

bool SetPopupRegion(HWND h, LONG bottom) {
    HRGN rgn = bottom == LONG_MAX ? nullptr : CreateRectRgn(-0x8000, -0x8000, 0x7FFF, bottom);
    if (bottom != LONG_MAX && !rgn) {
        return false;
    }
    auto set = SetWindowRgn_Original ? SetWindowRgn_Original : &SetWindowRgn;
    if (!set(h, rgn, TRUE)) {
        if (rgn) {
            DeleteObject(rgn);
        }
        return false;
    }
    return true;
}

// `target`: where the window is going.
void CutPopup(HWND h, RECT const& target) {
    LONG bottom = LONG_MAX;
    bool atBottom;
    LONG edge;
    if (g_flush && !g_unloading && target.bottom > target.top &&
        GetTaskbarEdge(MonitorFromRect(&target, MONITOR_DEFAULTTONEAREST), &atBottom, &edge) && atBottom &&
        target.top < edge && target.bottom > edge) {
        // Only a popup resting on the taskbar: what's past the edge is its
        // shadow's room and the rise still to come.
        UINT dpi = GetDpiForWindow(h);
        if (target.bottom - edge <= MulDiv(48, dpi ? dpi : 96, 96)) {
            bottom = edge - target.top;
        }
    }
    if (!t_popupCuts) {
        if (bottom == LONG_MAX) {
            return;
        }
        t_popupCuts = new std::vector<PopupCut>();
    }
    auto& cuts = *t_popupCuts;
    std::erase_if(cuts, [](PopupCut const& c) { return !IsWindow(c.window); });
    auto it = std::find_if(cuts.begin(), cuts.end(), [h](PopupCut const& c) { return c.window == h; });
    // Only regions this mod set are taken off.
    if (it == cuts.end() ? bottom == LONG_MAX : it->bottom == bottom) {
        return;
    }
    if (!SetPopupRegion(h, bottom)) {
        return;
    }
    if (bottom == LONG_MAX) {
        cuts.erase(it);
    } else if (it == cuts.end()) {
        cuts.push_back({h, bottom});
    } else {
        it->bottom = bottom;
    }
}

void RestorePopupCuts() {
    auto* cuts = t_popupCuts;
    t_popupCuts = nullptr;
    if (!cuts) {
        return;
    }
    for (auto& c : *cuts) {
        if (IsWindow(c.window)) {
            SetPopupRegion(c.window, LONG_MAX);
        }
    }
    delete cuts;
}

// explorer places the button menu's window (ShellExperienceHost's JumpViewUI
// thread) and the taskbar's own context menus and tooltips (XAML windowed
// popups on the taskbar's thread) with SetWindowPos: those go right onto the
// taskbar.
using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;
BOOL WINAPI SetWindowPos_Hook(HWND h, HWND after, int x, int y, int cx, int cy, UINT flags) {
    if (g_unloading || !h || ((flags & SWP_NOMOVE) && (flags & SWP_NOSIZE) && !(flags & SWP_SHOWWINDOW))) {
        return SetWindowPos_Original(h, after, x, y, cx, cy, flags);
    }
    // The taskbar's popups are placed (and slid in) on its own thread.
    bool onTaskbar = t_state && t_state->taskbar;
    if (!onTaskbar && (flags & SWP_NOMOVE)) {
        return SetWindowPos_Original(h, after, x, y, cx, cy, flags);
    }
    WCHAR cls[64];
    if (!GetClassNameW(h, cls, ARRAYSIZE(cls))) {
        return SetWindowPos_Original(h, after, x, y, cx, cy, flags);
    }
    bool popup = onTaskbar && _wcsicmp(cls, L"Xaml_WindowedPopupClass") == 0 &&
                 GetWindowThreadProcessId(h, nullptr) == GetCurrentThreadId();
    bool jump = !popup && !(flags & SWP_NOMOVE) && _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0 &&
                ThreadName(GetWindowThreadProcessId(h, nullptr)) == L"JumpViewUI";
    if (!popup && !jump) {
        return SetWindowPos_Original(h, after, x, y, cx, cy, flags);
    }
    // A taskbar popup opening (XAML shows its window before placing it): its
    // popup is watched as soon as the thread can, to be fitted as it's placed.
    if (popup && (flags & SWP_SHOWWINDOW)) {
        ScheduleSoon();
    }
    RECT now{};
    if ((flags & (SWP_NOMOVE | SWP_NOSIZE)) && !GetWindowRect(h, &now)) {
        return SetWindowPos_Original(h, after, x, y, cx, cy, flags);
    }
    RECT target{x, y, x + cx, y + cy};
    if (flags & SWP_NOMOVE) {
        OffsetRect(&target, now.left - x, now.top - y);
    }
    if (flags & SWP_NOSIZE) {
        target.right = target.left + (now.right - now.left);
        target.bottom = target.top + (now.bottom - now.top);
    }
    bool bottom;
    LONG edge;
    if (g_flush && !(flags & SWP_NOMOVE) && !(GetWindowLongW(h, GWL_STYLE) & WS_CHILD) &&
        GetTaskbarEdge(MonitorFromRect(&target, MONITOR_DEFAULTTONEAREST), &bottom, &edge) && bottom) {
        UINT dpi = GetDpiForWindow(h);
        LONG gap = edge - target.bottom;
        if (gap > 0 && gap <= MulDiv(32, dpi ? dpi : 96, 96)) {
            y += gap;
            OffsetRect(&target, 0, gap);
        }
    }
    if (popup) {
        CutPopup(h, target);
    }
    return SetWindowPos_Original(h, after, x, y, cx, cy, flags);
}

// New CoreWindows: attached as soon as their thread is idle.
void OnWindowCreated(HWND h, LPCWSTR cls) {
    if (!h || !((ULONG_PTR)cls & ~(ULONG_PTR)0xFFFF) || g_unloading) {
        return;
    }
    if (_wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        AttachCoreWindowLater(h);
    }
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                           HINSTANCE, PVOID, DWORD);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y, int w,
                                    int h, HWND parent, HMENU menu, HINSTANCE inst, PVOID param, DWORD band) {
    HWND hWnd =
        CreateWindowInBand_Original(exStyle, cls, name, style, x, y, w, h, parent, menu, inst, param, band);
    OnWindowCreated(hWnd, cls);
    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                             HINSTANCE, PVOID, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y, int w,
                                      int h, HWND parent, HMENU menu, HINSTANCE inst, PVOID param, DWORD band,
                                      DWORD typeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(exStyle, cls, name, style, x, y, w, h, parent, menu, inst, param,
                                              band, typeFlags);
    OnWindowCreated(hWnd, cls);
    return hWnd;
}

////////////////////////////////////////////////////////////////////////////////
// Per-thread unload and settings

void FreeThreadState(ThreadState* st) {
    // Each on its own: one failing mustn't leave others registered.
    auto attempt = [](auto&& f) {
        try {
            f();
        } catch (...) {
        }
    };
    if (st->timer) {
        attempt([&] {
            st->timer.Stop();
            st->timer.Tick(st->tick);
        });
    }
    if (st->soon) {
        attempt([&] {
            st->soon.Stop();
            st->soon.Tick(st->soonTick);
        });
    }
    if (st->visibilityToken) {
        attempt([&] {
            if (auto window = wux::Window::Current()) {
                window.VisibilityChanged(st->visibilityToken);
            }
        });
    }
    for (auto& p : st->pending) {
        attempt([&] {
            if (auto e = p.element.get()) {
                e.Loaded(p.token);
            }
        });
    }
    for (auto& r : st->roots) {
        for (auto& [weak, token] : r.callbacks) {
            attempt([&] {
                if (auto obj = weak.get()) {
                    obj.UnregisterPropertyChangedCallback(wuxc::ContentControl::ContentProperty(), token);
                }
            });
        }
        for (auto& [weak, token] : r.sizes) {
            attempt([&] {
                if (auto e = weak.get()) {
                    e.SizeChanged(token);
                }
            });
        }
    }
    for (auto& p : st->popups) {
        attempt([&] {
            if (auto popup = p.popup.get()) {
                popup.UnregisterPropertyChangedCallback(wuxc::Primitives::Popup::VerticalOffsetProperty(), p.token);
            }
        });
    }
    if (st->popupHook) {
        UnhookWinEvent(st->popupHook);
    }
    delete st;
}

void UninitThread() {
    UnwatchMargins();
    ForgetThumbs(false);
    RestoreIslandRegions();
    RestorePopupCuts();
    RestoreChanges();
    RestoreFlyoutCorners();
    RestoreWinUIMenus();
    if (auto* st = t_state) {
        t_state = nullptr;
        FreeThreadState(st);
    }
}

// Back to Windows' look, then the new settings on top.
void ResetThread() {
    if (!g_flush) {
        ForgetThumbs(true);
        RestoreIslandRegions();
        RestorePopupCuts();
    }
    RestoreChanges();
    RestoreFlyoutCorners();
    if (!g_sharp || !g_menus) {
        RestoreWinUIMenus();
    }
    if (auto* st = t_state) {
        if (st->taskbar && g_sharp) {
            SquareFlyoutsFromStart();
        }
        Schedule();
    }
}

void SquareWinUIEverywhere() {
    for (HWND h : WinUIThreadWindows()) {
        if (!IsWinUIThreadSquared(GetWindowThreadProcessId(h, nullptr))) {
            RunFromWindowThread(h, [](void*) { SquareWinUIMenus(); }, nullptr);
        }
    }
}

std::vector<HWND> CoreWindows() {
    std::vector<HWND> windows;
    // FindWindowEx also sees windows in z-order bands, which EnumWindows skips.
    for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, L"Windows.UI.Core.CoreWindow", nullptr));) {
        DWORD pid = 0;
        if (GetWindowThreadProcessId(h, &pid) && pid == GetCurrentProcessId()) {
            windows.push_back(h);
        }
    }
    return windows;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk entry points

BOOL Wh_ModInit() {
    LoadSettings();

    WCHAR exe[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    PCWSTR name = len ? wcsrchr(exe, L'\\') : nullptr;
    name = name ? name + 1 : L"";
    if (_wcsicmp(name, L"explorer.exe") == 0) {
        g_role = Role::Explorer;
    } else if (_wcsicmp(name, L"ShellExperienceHost.exe") == 0) {
        g_role = Role::Shell;
    } else if (_wcsicmp(name, L"StartMenuExperienceHost.exe") == 0) {
        g_role = Role::Start;
    } else if (_wcsicmp(name, L"SearchHost.exe") == 0) {
        g_role = Role::Search;
    } else if (_wcsicmp(name, L"ShellHost.exe") == 0) {
        g_role = Role::ShellHost;
    } else {
        return TRUE;
    }

    if (g_role == Role::Shell || IsStartOrSearchRole()) {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        if (auto p = (CreateWindowInBand_t)GetProcAddress(user32, "CreateWindowInBand")) {
            WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook, &CreateWindowInBand_Original);
        }
        if (auto p = (CreateWindowInBandEx_t)GetProcAddress(user32, "CreateWindowInBandEx")) {
            WindhawkUtils::SetFunctionHook(p, CreateWindowInBandEx_Hook, &CreateWindowInBandEx_Original);
        }
    }
    if (g_role == Role::Explorer) {
        WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
        WindhawkUtils::SetFunctionHook(SetWindowRgn, SetWindowRgn_Hook, &SetWindowRgn_Original);
    }
    if (g_role == Role::Explorer || g_role == Role::ShellHost) {
        // Taskbar.View.dll, SystemTray.dll and ControlCenter.dll can load
        // later.
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        if (auto p = kernelBase ? (LoadLibraryExW_t)GetProcAddress(kernelBase, "LoadLibraryExW") : nullptr) {
            WindhawkUtils::SetFunctionHook(p, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
        }
        HookLoadedModules(false);
    }
    if (HMODULE dwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        g_dwmSetWindowAttribute = (DwmSetWindowAttribute_t)GetProcAddress(dwm, "DwmSetWindowAttribute");
        if (g_dwmSetWindowAttribute) {
            WindhawkUtils::SetFunctionHook(g_dwmSetWindowAttribute, DwmSetWindowAttribute_Hook,
                                           &DwmSetWindowAttribute_Original);
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_role == Role::Other) {
        return;
    }
    if (g_role == Role::Explorer || g_role == Role::ShellHost) {
        // Loaded before the load hook was live.
        HookLoadedModules(true);
    }
    if (g_role != Role::ShellHost) {
        StartWatcher();
    }
    if (g_role == Role::Shell || IsStartOrSearchRole()) {
        for (HWND h : CoreWindows()) {
            RunFromWindowThread(h, [](void*) { AttachCoreWindowThread(); }, nullptr);
        }
    } else if (g_role == Role::Explorer) {
        if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr); tray && GetWindowThreadProcessId(tray, nullptr) ==
                                                                              TaskbarThread()) {
            RunFromWindowThread(tray, [](void*) { AttachTaskbarThread(); }, nullptr);
        }
        SquareWinUIEverywhere();
    }
}

void Wh_ModBeforeUninit() {
    // Nothing new is hooked or registered from here on.
    AcquireSRWLockExclusive(&g_hookLock);
    AcquireSRWLockExclusive(&g_threadsLock);
    g_unloading = true;
    ReleaseSRWLockExclusive(&g_threadsLock);
    ReleaseSRWLockExclusive(&g_hookLock);
}

void Wh_ModUninit() {
    g_unloading = true;
    StopWatcher();
    RemoveLaterHooks();
    // Each UI thread puts back what it changed and drops its callbacks; each
    // call returns once that's done.
    RunOnEachThread([](void*) { UninitThread(); });
    FreeIslandRegions();
    // The hooks are gone: the windows' own corner preference, with the real
    // function.
    UpdateWindowCorners(g_dwmSetWindowAttribute, true);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    RunOnEachThread([](void*) { ResetThread(); });
    if (g_role == Role::Explorer && g_sharp && g_menus) {
        SquareWinUIEverywhere();
    }
    UpdateWindowCorners(DwmSetWindowAttribute_Original, false);
}
