// ==WindhawkMod==
// @id              sound-icon-cycler
// @name            Sound Icon Cycler
// @description     Right-click a sound output device in Quick Settings to change its icon
// @version         3.7
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @include         ShellHost.exe
// @include         SystemSettings.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Sound Icon Cycler

Fix wrong device icons in the Quick Settings sound output list (Win+Ctrl+V).

![Sound output list with changed icons](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/sound-icon-cycler-assets/quick-settings.png)

- **Right-click** a device (or press the Menu key on it): next icon
- **Shift + right-click** (or Shift+F10): previous icon
- **Ctrl + right-click**: back to the Windows icon

Also keeps the spatial sound choice ticked after switching devices (a setting
turns this off).

Each device name keeps its own icon. Settings > System > Sound shows the
closest match (speakers, headphones, headset or display) next time it opens.

Needs Windows 11 24H2 or newer.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- glyphs: E7F5 E7F6 E95B E7F4 F27C E767
  $name: Icons
  $description: Segoe Fluent Icons codes, in cycle order
- spatialTick: true
  $name: Keep spatial sound ticked
  $description: Ticks the spatial sound choice again when Windows drops it after a device switch
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <Unknwn.h>
#include <mmdeviceapi.h>
#include <propidl.h>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = wux::Controls;
using wux::Media::VisualTreeHelper;

// Quick Settings (ControlCenter.dll in ShellHost.exe):
//
//   ControlCenter.FullScreenPage                  new each time a page opens
//     ... ListView #ListWithOutputGroupTitle      sound output devices
//           ListViewItem > ListViewItemPresenter > Grid
//             TextBlock                           device icon, bound
//             TextBlock #TitleText                device name, bound
//
// The page is found through its Connect, which runs for each named element
// while the page is built (see "Finding the page"); plain XAML events do the
// rest.
constexpr WCHAR kPageClass[] = L"FullScreenPage";
constexpr WCHAR kOutputListName[] = L"ListWithOutputGroupTitle";
constexpr WCHAR kTitleName[] = L"TitleText";

////////////////////////////////////////////////////////////////////////////////
// Settings

SRWLOCK g_glyphsLock = SRWLOCK_INIT;
std::vector<UINT> g_glyphs;  // code points
std::atomic<bool> g_spatialTick{true};

// A code point that can be shown as an icon.
bool IsGlyph(UINT cp) {
    return cp >= 0x20 && cp <= 0x10FFFF && (cp < 0xD800 || cp > 0xDFFF);
}

std::wstring GlyphText(UINT cp) {
    std::wstring text;
    if (cp >= 0x10000) {
        cp -= 0x10000;
        text += (WCHAR)(0xD800 + (cp >> 10));
        text += (WCHAR)(0xDC00 + (cp & 0x3FF));
    } else {
        text += (WCHAR)cp;
    }
    return text;
}

void LoadSettings() {
    std::vector<UINT> glyphs;

    auto setting = WindhawkUtils::StringSetting::make(L"glyphs");
    for (PCWSTR p = setting; *p;) {
        if (!iswxdigit(*p)) {
            p++;
            continue;
        }

        UINT cp = 0;
        int digits = 0;
        for (; iswxdigit(*p); p++, digits++) {
            if (digits < 6) {
                WCHAR c = towupper(*p);
                cp = cp * 16 + (c <= L'9' ? c - L'0' : c - L'A' + 10);
            }
        }

        if (IsGlyph(cp)) {
            glyphs.push_back(cp);
        }
    }

    if (glyphs.empty()) {
        glyphs = {0xE7F5, 0xE7F6, 0xE95B, 0xE7F4, 0xF27C, 0xE767};
    }

    AcquireSRWLockExclusive(&g_glyphsLock);
    g_glyphs.swap(glyphs);
    ReleaseSRWLockExclusive(&g_glyphsLock);

    g_spatialTick = Wh_GetIntSetting(L"spatialTick") != 0;
}

std::vector<UINT> GetGlyphs() {
    AcquireSRWLockShared(&g_glyphsLock);
    auto glyphs = g_glyphs;
    ReleaseSRWLockShared(&g_glyphsLock);
    return glyphs;
}

// Saved choice per device name: the icon's code point, so editing the list
// doesn't change it. None = Windows icon.
std::wstring StorageKey(winrt::hstring const& deviceName) {
    if (deviceName.empty()) {
        return {};
    }
    std::wstring key = L"dev_";
    for (WCHAR c : deviceName) {
        key += iswalnum(c) ? c : L'_';
    }
    if (key.size() > 200) {
        key.resize(200);
    }
    return key;
}

// 0 if none.
UINT SavedGlyph(std::wstring const& key) {
    UINT cp = key.empty() ? 0 : (UINT)Wh_GetIntValue(key.c_str(), 0);
    return IsGlyph(cp) ? cp : 0;
}

////////////////////////////////////////////////////////////////////////////////
// Per UI thread state (in practice only Quick Settings' thread), only ever
// touched from its own thread.

struct Row {
    winrt::weak_ref<wuxc::ListViewItem> item;
    winrt::event_token contextToken{};
    winrt::weak_ref<wuxc::TextBlock> icon;
    winrt::weak_ref<wuxc::TextBlock> title;
    int64_t iconToken = 0;
    int64_t titleToken = 0;
    // While our glyph shows, the icon's own binding is kept here.
    bool overridden = false;
    wux::Data::Binding binding{nullptr};
    winrt::hstring windowsText;
};

// An element of a page being built, watched until it loads.
struct Pending {
    winrt::weak_ref<wux::FrameworkElement> element;
    winrt::event_token loadedToken{};
};

struct ThreadState {
    // Elements of new pages, the page last found, the page being watched until
    // its output list is built, and the output list.
    std::vector<Pending> pending;
    winrt::weak_ref<wux::FrameworkElement> foundPage;
    winrt::weak_ref<wux::FrameworkElement> page;
    winrt::event_token pageLayoutToken{};
    int pageLayoutPasses = 0;
    winrt::weak_ref<wuxc::ListView> list;
    winrt::event_token listToken{};
    winrt::event_token listSelectionToken{};

    // The spatial sound list on the same page, and the check that ticks its
    // choice again after a device switch (see "Spatial sound").
    winrt::weak_ref<wuxc::ListView> spatial;
    winrt::event_token spatialToken{};
    winrt::Windows::System::DispatcherQueueTimer spatialTimer{nullptr};
    winrt::event_token spatialTick{};

    std::vector<Row> rows;
    wf::IInspectable rightTappedHandler{nullptr};
    bool applying = false;
};

thread_local ThreadState* t_state;

// Threads that have a state, so it can be cleaned up on them on unload.
SRWLOCK g_threadsLock = SRWLOCK_INIT;
std::vector<DWORD> g_threads;

ThreadState* GetThreadState() {
    if (!t_state) {
        t_state = new ThreadState();
        AcquireSRWLockExclusive(&g_threadsLock);
        g_threads.push_back(GetCurrentThreadId());
        ReleaseSRWLockExclusive(&g_threadsLock);
    }
    return t_state;
}

////////////////////////////////////////////////////////////////////////////////
// Rows

Row* FindRow(ThreadState& st, wux::DependencyObject const& element) {
    for (auto& row : st.rows) {
        if (row.item.get() == element || row.icon.get() == element ||
            row.title.get() == element) {
            return &row;
        }
    }
    return nullptr;
}

// Gives the icon back to Windows.
void Restore(ThreadState& st, Row& row, wuxc::TextBlock const& icon) {
    if (!row.overridden) {
        return;
    }
    st.applying = true;
    try {
        if (row.binding) {
            icon.SetBinding(wuxc::TextBlock::TextProperty(), row.binding);
        } else {
            icon.Text(row.windowsText);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
    st.applying = false;
    row.overridden = false;
    row.binding = nullptr;
}

// Shows the saved icon for the device in this row, or the Windows one.
void Apply(ThreadState& st, Row& row) {
    auto icon = row.icon.get();
    auto title = row.title.get();
    if (!icon || !title) {
        return;
    }

    UINT saved = SavedGlyph(StorageKey(title.Text()));
    if (!saved) {
        Restore(st, row, icon);
        return;
    }

    if (!row.overridden) {
        // Setting the text replaces the binding, so keep it to put back.
        if (auto expr = icon.GetBindingExpression(wuxc::TextBlock::TextProperty())) {
            row.binding = expr.ParentBinding();
        }
        row.windowsText = icon.Text();
        row.overridden = true;
    }
    winrt::hstring glyph{GlyphText(saved)};
    if (icon.Text() != glyph) {
        st.applying = true;
        try {
            icon.Text(glyph);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
        st.applying = false;
    }
}

void OnTextChanged(wux::DependencyObject const& sender, wux::DependencyProperty const&) {
    auto* st = t_state;
    if (!st || st->applying) {
        return;
    }
    try {
        if (auto* row = FindRow(*st, sender)) {
            // A new device in this row, or Windows refreshed the icon.
            if (row->overridden && row->icon.get() == sender) {
                row->windowsText = sender.as<wuxc::TextBlock>().Text();
            }
            Apply(*st, *row);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

// Next icon in the list for the row's device (Shift: previous), or with Ctrl
// the Windows icon again. False if the row has no device.
bool Cycle(ThreadState& st, Row& row) {
    auto icon = row.icon.get();
    auto title = row.title.get();
    auto key = title ? StorageKey(title.Text()) : std::wstring();
    if (!icon || key.empty()) {
        return false;
    }

    UINT next = 0;
    if (GetKeyState(VK_CONTROL) >= 0) {
        // From the icon shown (the saved one, or Windows'), if it's in the list.
        auto glyphs = GetGlyphs();
        int n = (int)glyphs.size();
        std::wstring shown(icon.Text());
        int cur = -1;
        for (int i = 0; i < n && cur < 0; i++) {
            if (GlyphText(glyphs[i]) == shown) {
                cur = i;
            }
        }
        bool back = GetKeyState(VK_SHIFT) < 0;
        next = glyphs[back ? (cur <= 0 ? n - 1 : cur - 1) : (cur + 1) % n];
    }

    if (next) {
        Wh_SetIntValue(key.c_str(), (int)next);
    } else {
        Wh_DeleteValue(key.c_str());
    }
    Wh_Log(L"%s -> %X", key.c_str(), next);
    Apply(st, row);
    return true;
}

void OnRowRightTapped(wf::IInspectable const& sender,
                      wux::Input::RightTappedRoutedEventArgs const& args) {
    auto* st = t_state;
    if (!st) {
        return;
    }
    try {
        auto* row = FindRow(*st, sender.as<wux::DependencyObject>());
        if (row && Cycle(*st, *row)) {
            args.Handled(true);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void OnRowContextRequested(wux::UIElement const& sender,
                           wux::Input::ContextRequestedEventArgs const& args) {
    // Right-click is ours on these rows. The Menu key and Shift+F10 come here
    // without a position (and without RightTapped): cycle for those.
    args.Handled(true);
    auto* st = t_state;
    wf::Point position;
    if (!st || args.TryGetPosition(nullptr, position)) {
        return;
    }
    try {
        if (auto* row = FindRow(*st, sender)) {
            Cycle(*st, *row);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void DetachTexts(ThreadState& st, Row& row) {
    if (auto icon = row.icon.get()) {
        icon.UnregisterPropertyChangedCallback(wuxc::TextBlock::TextProperty(), row.iconToken);
        Restore(st, row, icon);
    }
    if (auto title = row.title.get()) {
        title.UnregisterPropertyChangedCallback(wuxc::TextBlock::TextProperty(), row.titleToken);
    }
    row.icon = nullptr;
    row.title = nullptr;
    row.overridden = false;
    row.binding = nullptr;
}

void DetachRow(ThreadState& st, Row& row) {
    DetachTexts(st, row);
    if (auto item = row.item.get()) {
        item.RemoveHandler(wux::UIElement::RightTappedEvent(), st.rightTappedHandler);
        item.ContextRequested(row.contextToken);
    }
}

// A row container was filled in: find its icon and name.
void TrackItem(ThreadState& st, wuxc::ListViewItem const& item) {
    auto* row = FindRow(st, item);
    if (!row) {
        std::erase_if(st.rows, [](Row const& r) { return !r.item.get(); });

        if (!st.rightTappedHandler) {
            st.rightTappedHandler = winrt::box_value(
                wux::Input::RightTappedEventHandler(&OnRowRightTapped));
        }

        Row r;
        r.item = winrt::make_weak(item);
        // handledEventsToo: the row's inner controls may handle it first.
        item.AddHandler(wux::UIElement::RightTappedEvent(), st.rightTappedHandler, true);
        r.contextToken = item.ContextRequested(&OnRowContextRequested);
        st.rows.push_back(std::move(r));
        row = &st.rows.back();
    }

    wuxc::TextBlock icon{nullptr};
    wuxc::TextBlock title{nullptr};
    if (auto root = item.ContentTemplateRoot().try_as<wuxc::Panel>()) {
        auto children = root.Children();
        for (uint32_t i = 0; i < children.Size(); i++) {
            if (auto text = children.GetAt(i).try_as<wuxc::TextBlock>()) {
                if (text.Name() == kTitleName) {
                    title = text;
                } else if (!icon) {
                    icon = text;
                }
            }
        }
    }
    if (!icon || !title) {
        Wh_Log(L"Row layout not recognized");
        return;
    }

    if (row->icon.get() != icon || row->title.get() != title) {
        DetachTexts(st, *row);
        row->icon = winrt::make_weak(icon);
        row->title = winrt::make_weak(title);
        row->iconToken = icon.RegisterPropertyChangedCallback(
            wuxc::TextBlock::TextProperty(), &OnTextChanged);
        row->titleToken = title.RegisterPropertyChangedCallback(
            wuxc::TextBlock::TextProperty(), &OnTextChanged);
    }
    Apply(st, *row);
}

void StopSpatial(ThreadState& st);

// Settings changed.
void ReapplyThread() {
    auto* st = t_state;
    if (!st) {
        return;
    }
    if (!g_spatialTick) {
        try {
            StopSpatial(*st);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }
    for (auto& row : st->rows) {
        try {
            Apply(*st, row);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Page > output list

void OnContainerContentChanging(wuxc::ListViewBase const&,
                                wuxc::ContainerContentChangingEventArgs const& args) {
    auto* st = t_state;
    if (!st || args.InRecycleQueue()) {
        return;
    }
    try {
        if (auto item = args.ItemContainer().try_as<wuxc::ListViewItem>()) {
            TrackItem(*st, item);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

////////////////////////////////////////////////////////////////////////////////
// Spatial sound
//
// The page's spatial sound list shows the current device's choices
// (PossibleValues) with the choice ticked through a binding to Value. On a
// device switch Windows sets the new Value and then rebuilds the choices, which
// drops the tick; about half the switches end with nothing ticked though the
// choice is still set. Once a switch settles, the list's own binding is applied
// again, so it reads Value and ticks it. Nothing is written to Windows.
// Setting: spatialTick.

constexpr WCHAR kListContentName[] = L"ListContent";
constexpr WCHAR kSpatialTitleName[] = L"SpatialGroupTitle";
constexpr auto kSpatialSettle = std::chrono::milliseconds{150};

// The list next to the "Spatial sound" title.
wuxc::ListView FindSpatialList(wux::DependencyObject const& root, int depth = 0) {
    if (depth > 64) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(root, i);
        if (auto title = child.try_as<wuxc::TextBlock>(); title && title.Name() == kSpatialTitleName) {
            for (int j = 0; j < count; j++) {
                if (auto list = VisualTreeHelper::GetChild(root, j).try_as<wuxc::ListView>()) {
                    return list;
                }
            }
            return nullptr;
        }
        if (auto list = FindSpatialList(child, depth + 1)) {
            return list;
        }
    }
    return nullptr;
}

std::optional<std::wstring> StringOf(wf::IInspectable const& value) {
    auto pv = value ? value.try_as<wf::IPropertyValue>() : nullptr;
    if (!pv || pv.Type() != wf::PropertyType::String) {
        return std::nullopt;
    }
    return std::wstring(pv.GetString());
}

void ScheduleSpatialCheck(ThreadState& st);

void OnSpatialSelectionChanged(wf::IInspectable const& sender, wuxc::SelectionChangedEventArgs const&) {
    auto* st = t_state;
    if (!st) {
        return;
    }
    try {
        if (auto list = sender.try_as<wuxc::ListView>(); list && list.SelectedIndex() < 0) {
            ScheduleSpatialCheck(*st);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void UnhookSpatial(ThreadState& st) {
    if (auto list = st.spatial.get()) {
        list.SelectionChanged(st.spatialToken);
    }
    st.spatial = nullptr;
}

// The spatial list of the page the output list is on, once it's built.
wuxc::ListView GetSpatialList(ThreadState& st) {
    if (auto list = st.spatial.get()) {
        return list;
    }
    UnhookSpatial(st);
    auto output = st.list.get();
    if (!output) {
        return nullptr;
    }
    wux::DependencyObject content = output;
    for (int i = 0; content && i < 40; i++) {
        if (auto fe = content.try_as<wux::FrameworkElement>(); fe && fe.Name() == kListContentName) {
            break;
        }
        content = VisualTreeHelper::GetParent(content);
    }
    auto list = content ? FindSpatialList(content) : nullptr;
    if (list) {
        st.spatial = winrt::make_weak(list);
        st.spatialToken = list.SelectionChanged(&OnSpatialSelectionChanged);
    }
    return list;
}

void CheckSpatial(ThreadState& st) {
    auto list = GetSpatialList(st);
    if (!list || list.SelectedIndex() >= 0) {
        return;
    }
    auto items = list.Items();
    uint32_t count = items.Size();
    if (count == 0) {
        return;
    }

    // Only when Windows' choice is one of the choices shown.
    auto value = StringOf([&]() -> wf::IInspectable {
        auto data = list.DataContext().try_as<wux::Data::ICustomPropertyProvider>();
        auto prop = data ? data.GetCustomProperty(L"Value") : nullptr;
        return prop && prop.CanRead() ? prop.GetValue(data) : nullptr;
    }());
    bool shown = false;
    for (uint32_t i = 0; value && i < count && !shown; i++) {
        shown = StringOf(items.GetAt(i)) == value;
    }
    auto expr = list.GetBindingExpression(wuxc::Primitives::Selector::SelectedValueProperty());
    if (!shown || !expr) {
        return;
    }

    // Applying the binding again reads Value into the list (nothing is
    // written back).
    list.SetBinding(wuxc::Primitives::Selector::SelectedValueProperty(), expr.ParentBinding());
    Wh_Log(L"Spatial sound ticked again: %s -> %d", value->c_str(), list.SelectedIndex());
}

void ScheduleSpatialCheck(ThreadState& st) {
    if (!g_spatialTick) {
        return;
    }
    try {
        if (!st.spatialTimer) {
            auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue) {
                return;
            }
            st.spatialTimer = queue.CreateTimer();
            st.spatialTimer.IsRepeating(false);
            st.spatialTimer.Interval(kSpatialSettle);
            st.spatialTick = st.spatialTimer.Tick([](auto&&, auto&&) {
                if (auto* st = t_state) {
                    try {
                        CheckSpatial(*st);
                    } catch (...) {
                        Wh_Log(L"Error %08X", winrt::to_hresult());
                    }
                }
            });
        }
        // From the last change: a switch changes the list a few times.
        st.spatialTimer.Stop();
        st.spatialTimer.Start();
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void StopSpatial(ThreadState& st) {
    if (st.spatialTimer) {
        st.spatialTimer.Stop();
        st.spatialTimer.Tick(st.spatialTick);
        st.spatialTimer = nullptr;
    }
    UnhookSpatial(st);
}

void OnOutputSelectionChanged(wf::IInspectable const&, wuxc::SelectionChangedEventArgs const&) {
    if (auto* st = t_state) {
        ScheduleSpatialCheck(*st);
    }
}

void UnhookList(ThreadState& st) {
    UnhookSpatial(st);
    if (auto list = st.list.get()) {
        list.ContainerContentChanging(st.listToken);
        list.SelectionChanged(st.listSelectionToken);
    }
    st.list = nullptr;
}

void HookList(ThreadState& st, wuxc::ListView const& list) {
    if (st.list.get() != list) {
        UnhookList(st);
        st.list = winrt::make_weak(list);
        st.listToken = list.ContainerContentChanging(&OnContainerContentChanging);
        st.listSelectionToken = list.SelectionChanged(&OnOutputSelectionChanged);
    }
    // Rows already there.
    auto count = list.Items().Size();
    for (uint32_t i = 0; i < count; i++) {
        if (auto item = list.ContainerFromIndex(i).try_as<wuxc::ListViewItem>()) {
            TrackItem(st, item);
        }
    }
}

wuxc::ListView FindOutputList(wux::DependencyObject const& root, int depth = 0) {
    if (depth > 64) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(root, i);
        if (auto list = child.try_as<wuxc::ListView>(); list && list.Name() == kOutputListName) {
            return list;
        }
        if (auto list = FindOutputList(child, depth + 1)) {
            return list;
        }
    }
    return nullptr;
}

void StopPageWatch(ThreadState& st) {
    if (auto page = st.page.get()) {
        page.LayoutUpdated(st.pageLayoutToken);
    }
    st.page = nullptr;
}

// A new page builds its tree over its first layout passes; look for the
// output list after each until it's there (only the sound page has one).
void OnPageLayoutUpdated(wf::IInspectable const&, wf::IInspectable const&) {
    auto* st = t_state;
    if (!st) {
        return;
    }
    try {
        auto page = st->page.get();
        auto list = page ? FindOutputList(page) : nullptr;
        st->pageLayoutPasses++;
        if (list) {
            StopPageWatch(*st);
            HookList(*st, list);
        } else if (!page || st->pageLayoutPasses >= 30) {
            StopPageWatch(*st);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
        StopPageWatch(*st);
    }
}

void WatchPage(ThreadState& st, wux::FrameworkElement const& page) {
    if (st.foundPage.get() == page) {
        return;  // another element of the same page
    }
    st.foundPage = winrt::make_weak(page);
    StopPageWatch(st);
    if (auto list = FindOutputList(page)) {
        HookList(st, list);
        return;
    }
    st.page = winrt::make_weak(page);
    st.pageLayoutPasses = 0;
    st.pageLayoutToken = page.LayoutUpdated(&OnPageLayoutUpdated);
}

////////////////////////////////////////////////////////////////////////////////
// Finding the page
//
// A page's Connect runs for each of its named elements while the page is
// built, before it's in the tree. Each element is watched until it loads; the
// first one that does leads up to the page.

// The page an element is in, once it's in the tree.
wux::FrameworkElement FindPage(wux::DependencyObject element) {
    for (int i = 0; element && i < 64; i++) {
        if (auto fe = element.try_as<wux::FrameworkElement>()) {
            if (std::wstring_view(winrt::get_class_name(fe)).find(kPageClass) != std::wstring_view::npos) {
                return fe;
            }
        }
        element = VisualTreeHelper::GetParent(element);
    }
    return nullptr;
}

void OnPendingLoaded(wf::IInspectable const& sender, wux::RoutedEventArgs const&) {
    auto* st = t_state;
    if (!st) {
        return;
    }
    try {
        auto element = sender.as<wux::FrameworkElement>();
        for (auto it = st->pending.begin(); it != st->pending.end();) {
            auto pending = it->element.get();
            if (pending && pending == element) {
                pending.Loaded(it->loadedToken);
            }
            it = !pending || pending == element ? st->pending.erase(it) : it + 1;
        }
        if (auto page = FindPage(element)) {
            WatchPage(*st, page);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void OnPageElementConnected(void* target) {
    wux::FrameworkElement element{nullptr};
    if (!target ||
        FAILED(static_cast<::IUnknown*>(target)->QueryInterface(
            winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(element))) ||
        !element) {
        return;
    }
    auto* st = GetThreadState();
    std::erase_if(st->pending, [](Pending const& p) { return !p.element.get(); });
    Pending pending;
    pending.element = winrt::make_weak(element);
    pending.loadedToken = element.Loaded(&OnPendingLoaded);
    st->pending.push_back(std::move(pending));
}

void DropPending(ThreadState& st) {
    for (auto& pending : st.pending) {
        if (auto element = pending.element.get()) {
            element.Loaded(pending.loadedToken);
        }
    }
    st.pending.clear();
}

void UninitThread() {
    auto* st = t_state;
    if (!st) {
        return;
    }
    t_state = nullptr;

    try {
        DropPending(*st);
        StopPageWatch(*st);
        StopSpatial(*st);
        UnhookList(*st);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }

    for (auto& row : st->rows) {
        try {
            DetachRow(*st, row);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }

    delete st;
}

////////////////////////////////////////////////////////////////////////////////
// Running code on the Quick Settings thread

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, PVOID procParam) {
    static const UINT msg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == msg) {
                    PARAM* param = (PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    PARAM param{proc, procParam};
    SendMessage(hWnd, msg, 0, (LPARAM)&param);
    UnhookWindowsHookEx(hook);
    return true;
}

// Runs proc on each thread that has a state, through its ControlCenterWindow
// (found with FindWindowEx: EnumWindows skips it, it's in a z-order band), or
// any other window of the thread. Logs a thread it can't reach.
void ForEachStateThread(RunFromWindowThreadProc_t proc) {
    AcquireSRWLockShared(&g_threadsLock);
    auto threads = g_threads;
    ReleaseSRWLockShared(&g_threadsLock);

    for (DWORD tid : threads) {
        HWND hWnd = nullptr;
        for (HWND h = nullptr; (h = FindWindowEx(nullptr, h, L"ControlCenterWindow", nullptr));) {
            if (GetWindowThreadProcessId(h, nullptr) == tid) {
                hWnd = h;
                break;
            }
        }
        if (!hWnd) {
            Wh_Log(L"No ControlCenterWindow on thread %u", tid);
            EnumThreadWindows(
                tid,
                [](HWND h, LPARAM p) -> BOOL {
                    *(HWND*)p = h;
                    return FALSE;
                },
                (LPARAM)&hWnd);
        }
        if (!hWnd || !RunFromWindowThread(hWnd, proc, nullptr)) {
            Wh_Log(L"Couldn't run on thread %u", tid);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Hooks (ShellHost.exe)

using PageConnect_t = int(WINAPI*)(void* self, int connectionId, void* target);
PageConnect_t PageConnect_Original;
int WINAPI PageConnect_Hook(void* self, int connectionId, void* target) {
    int result = PageConnect_Original(self, connectionId, target);
    try {
        OnPageElementConnected(target);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
    return result;
}

SRWLOCK g_hookLock = SRWLOCK_INIT;
std::atomic<bool> g_controlCenterHooked;
bool g_unloading;  // under g_hookLock

// applyNow: outside Wh_ModInit.
void HookControlCenter(HMODULE controlCenter, bool applyNow) {
    AcquireSRWLockExclusive(&g_hookLock);
    if (!g_controlCenterHooked && !g_unloading) {
        g_controlCenterHooked = true;
        // The COM entry point, not the page's half-built implementation.
        WindhawkUtils::SYMBOL_HOOK controlCenterDllHooks[] = {
            {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::FullScreenPage,struct winrt::Windows::UI::Xaml::Markup::IComponentConnector>::Connect(int,void *))"},
             &PageConnect_Original,
             PageConnect_Hook},
        };
        bool ok = WindhawkUtils::HookSymbols(controlCenter, controlCenterDllHooks,
                                             ARRAYSIZE(controlCenterDllHooks));
        if (ok && applyNow) {
            Wh_ApplyHookOperations();
        }
        Wh_Log(L"ControlCenter.dll hook %s", ok ? L"set" : L"failed");
    }
    ReleaseSRWLockExclusive(&g_hookLock);
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_controlCenterHooked &&
        !(dwFlags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                     LOAD_LIBRARY_AS_IMAGE_RESOURCE)) &&
        module == GetModuleHandle(L"ControlCenter.dll")) {
        HookControlCenter(module, true);
    }
    return module;
}

////////////////////////////////////////////////////////////////////////////////
// Settings app (SystemSettings.exe)
//
// Settings picks a device's icon from its form factor, read once per device
// through the endpoint property store when the sound devices load. That read
// is answered with the form factor closest to the device's chosen icon.

bool g_isSettingsApp;
HANDLE g_settingsHookThread;
HANDLE g_stopEvent;
HMODULE g_getValueModule;  // kept loaded while its GetValue is hooked

// Form factor that Settings shows like the glyph, or -1.
int FormFactorForGlyph(UINT glyph) {
    switch (glyph) {
        case 0xE7F5:  // speakers
        case 0xE767:  // speaker with sound
            return 1;  // Speakers
        case 0xE7F6:  // headphones
        case 0xF27C:  // earbud
            return 3;  // Headphones
        case 0xE95B:  // headset
            return 5;  // Headset
        case 0xE7F4:  // monitor
            return 9;  // DigitalAudioDisplayDevice
    }
    return -1;
}

int ChosenFormFactor(PCWSTR deviceName) {
    UINT saved = SavedGlyph(StorageKey(winrt::hstring(deviceName)));
    return saved ? FormFactorForGlyph(saved) : -1;
}

constexpr PROPERTYKEY kFormFactorKey = {
    {0x1da5d803, 0xd492, 0x4edd, {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}}, 0};
constexpr PROPERTYKEY kFriendlyNameKey = {
    {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};

bool SameKey(PROPERTYKEY const& a, PROPERTYKEY const& b) {
    return a.pid == b.pid && IsEqualGUID(a.fmtid, b.fmtid);
}

using PropertyStore_GetValue_t = HRESULT(STDMETHODCALLTYPE*)(IPropertyStore*, REFPROPERTYKEY, PROPVARIANT*);
PropertyStore_GetValue_t PropertyStore_GetValue_Original;
HRESULT STDMETHODCALLTYPE PropertyStore_GetValue_Hook(IPropertyStore* self, REFPROPERTYKEY key, PROPVARIANT* value) {
    HRESULT hr = PropertyStore_GetValue_Original(self, key, value);
    if (FAILED(hr) || !value || value->vt != VT_UI4 || !SameKey(key, kFormFactorKey)) {
        return hr;
    }

    PROPVARIANT name;
    PropVariantInit(&name);
    if (SUCCEEDED(PropertyStore_GetValue_Original(self, kFriendlyNameKey, &name)) &&
        name.vt == VT_LPWSTR && name.pwszVal) {
        try {
            int formFactor = ChosenFormFactor(name.pwszVal);
            if (formFactor >= 0) {
                value->ulVal = formFactor;
            }
        } catch (...) {
        }
    }
    PropVariantClear(&name);
    return hr;
}

// GetValue isn't exported; its address comes from a real endpoint property
// store, made on a thread of its own so COM isn't set up on the app's threads.
// Tried again for a while if no device is there yet (audio still starting).
DWORD WINAPI HookSettingsApp(LPVOID) {
    static constexpr CLSID kClsidEnumerator = {
        0xbcde0395, 0xe52f, 0x467c, {0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e}};
    static constexpr IID kIidEnumerator = {
        0xa95664d2, 0x9614, 0x4f35, {0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6}};

    HRESULT init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    PropertyStore_GetValue_t getValue = nullptr;
    for (int attempt = 0; !getValue && attempt < 60; attempt++) {
        if (attempt > 0 && WaitForSingleObject(g_stopEvent, 1000) != WAIT_TIMEOUT) {
            break;
        }
        winrt::com_ptr<IMMDeviceEnumerator> enumerator;
        winrt::com_ptr<IMMDeviceCollection> devices;
        winrt::com_ptr<IMMDevice> device;
        winrt::com_ptr<IPropertyStore> store;
        UINT count = 0;
        if (SUCCEEDED(CoCreateInstance(kClsidEnumerator, nullptr, CLSCTX_INPROC_SERVER, kIidEnumerator,
                                       enumerator.put_void())) &&
            SUCCEEDED(enumerator->EnumAudioEndpoints(eAll, DEVICE_STATEMASK_ALL, devices.put())) &&
            SUCCEEDED(devices->GetCount(&count)) && count > 0 &&
            SUCCEEDED(devices->Item(0, device.put())) &&
            SUCCEEDED(device->OpenPropertyStore(STGM_READ, store.put()))) {
            // IUnknown (3), GetCount, GetAt, GetValue.
            void* address = (*reinterpret_cast<void***>(store.get()))[5];
            // Its DLL could unload once the store is released: keep it.
            if (GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                                  static_cast<LPCWSTR>(address), &g_getValueModule)) {
                getValue = reinterpret_cast<PropertyStore_GetValue_t>(address);
            }
        }
    }
    if (SUCCEEDED(init)) {
        CoUninitialize();
    }

    if (!getValue) {
        Wh_Log(L"No audio endpoint property store");
        return 0;
    }
    if (WaitForSingleObject(g_stopEvent, 0) != WAIT_TIMEOUT) {
        return 0;  // unloading
    }
    WindhawkUtils::SetFunctionHook(getValue, PropertyStore_GetValue_Hook,
                                   &PropertyStore_GetValue_Original);
    Wh_ApplyHookOperations();
    Wh_Log(L"Settings hook set");
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk entry points

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    WCHAR exe[MAX_PATH];
    DWORD len = GetModuleFileName(nullptr, exe, ARRAYSIZE(exe));
    PCWSTR name = len ? wcsrchr(exe, L'\\') : nullptr;
    g_isSettingsApp = name && _wcsicmp(name + 1, L"SystemSettings.exe") == 0;
    if (g_isSettingsApp) {
        return TRUE;
    }

    // ControlCenter.dll may load later.
    HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
    auto loadLibraryExW = kernelBase
        ? (LoadLibraryExW_t)GetProcAddress(kernelBase, "LoadLibraryExW")
        : nullptr;
    if (!loadLibraryExW ||
        !WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                        &LoadLibraryExW_Original)) {
        Wh_Log(L"LoadLibraryExW hook failed");
        return FALSE;
    }

    if (HMODULE controlCenter = GetModuleHandle(L"ControlCenter.dll")) {
        HookControlCenter(controlCenter, false);
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_isSettingsApp) {
        g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        g_settingsHookThread = CreateThread(nullptr, 0, HookSettingsApp, nullptr, 0, nullptr);
        return;
    }

    // ControlCenter.dll may have loaded before the load hook was live.
    if (HMODULE controlCenter = GetModuleHandle(L"ControlCenter.dll")) {
        HookControlCenter(controlCenter, true);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    // Hooks are removed after this; don't let one be added later.
    AcquireSRWLockExclusive(&g_hookLock);
    g_unloading = true;
    ReleaseSRWLockExclusive(&g_hookLock);

    if (g_settingsHookThread) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_settingsHookThread, INFINITE);
        CloseHandle(g_settingsHookThread);
        g_settingsHookThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    if (!g_isSettingsApp) {
        ForEachStateThread([](PVOID) { UninitThread(); });
    }
    // The hooks are gone by now.
    if (g_getValueModule) {
        FreeLibrary(g_getValueModule);
        g_getValueModule = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();
    if (!g_isSettingsApp) {
        ForEachStateThread([](PVOID) { ReapplyThread(); });
    }
}
