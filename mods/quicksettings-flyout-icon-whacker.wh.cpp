// ==WindhawkMod==
// @id              quicksettings-flyout-icon-whacker
// @name            Sound Icon Cycler
// @description     Right-click a sound output device in Quick Settings to change its icon
// @version         3.4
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

- **Right-click** a device: next icon
- **Shift + right-click**: previous icon
- **Ctrl + right-click**: back to the Windows icon

Each device keeps its own icon. Settings > System > Sound shows the closest
match (speakers, headphones, headset or display) next time it opens.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- glyphs: E7F5 E7F6 E95B E7F4 F27C E767
  $name: Icons
  $description: Segoe Fluent Icons codes, in cycle order
*/
// ==/WindhawkModSettings==

#include <xamlom.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <string>
#include <vector>

#undef GetCurrentTime

#include <Unknwn.h>
#include <mmdeviceapi.h>
#include <ocidl.h>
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
//   ControlCenter.FrameWithContentChanged #L2Frame   lives as long as the window
//     FullScreenPage                                  new each time a page opens
//       ... ListView #ListWithOutputGroupTitle        sound output devices
//             ListViewItem > ListViewItemPresenter > Grid
//               TextBlock                             device icon, bound
//               TextBlock #TitleText                  device name, bound
//
// XAML diagnostics are used only to find the frame. While anything holds
// them, XAML keeps extra data for every element it creates, so they're let go
// as soon as the frame is found; plain XAML events do the rest.
constexpr WCHAR kFrameType[] = L"ControlCenter.FrameWithContentChanged";
constexpr WCHAR kFrameName[] = L"L2Frame";
constexpr WCHAR kOutputListName[] = L"ListWithOutputGroupTitle";
constexpr WCHAR kTitleName[] = L"TitleText";

////////////////////////////////////////////////////////////////////////////////
// Settings

SRWLOCK g_glyphsLock = SRWLOCK_INIT;
std::vector<std::wstring> g_glyphs;

void LoadSettings() {
    std::vector<std::wstring> glyphs;

    PCWSTR setting = Wh_GetStringSetting(L"glyphs");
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

        if (cp == 0 || cp > 0x10FFFF) {
            continue;
        }

        std::wstring glyph;
        if (cp >= 0x10000) {
            cp -= 0x10000;
            glyph += (WCHAR)(0xD800 + (cp >> 10));
            glyph += (WCHAR)(0xDC00 + (cp & 0x3FF));
        } else {
            glyph += (WCHAR)cp;
        }
        glyphs.push_back(std::move(glyph));
    }
    Wh_FreeStringSetting(setting);

    if (glyphs.empty()) {
        glyphs = {L"\xE7F5", L"\xE7F6", L"\xE95B",
                  L"\xE7F4", L"\xF27C", L"\xE767"};
    }

    AcquireSRWLockExclusive(&g_glyphsLock);
    g_glyphs.swap(glyphs);
    ReleaseSRWLockExclusive(&g_glyphsLock);
}

std::vector<std::wstring> GetGlyphs() {
    AcquireSRWLockShared(&g_glyphsLock);
    auto glyphs = g_glyphs;
    ReleaseSRWLockShared(&g_glyphsLock);
    return glyphs;
}

// Saved choice per device name: 0 = Windows icon, n = glyphs[n - 1].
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

////////////////////////////////////////////////////////////////////////////////
// Per UI thread state, only ever touched from its own thread.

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

struct ThreadState {
    // Quick Settings' page frame, the page in it, and the output list.
    winrt::weak_ref<wuxc::ContentControl> frame;
    int64_t frameToken = 0;
    winrt::event_token frameUnloaded{};
    bool pageCheckPending = false;
    winrt::weak_ref<wux::FrameworkElement> page;
    winrt::event_token pageLayoutToken{};
    int pageLayoutPasses = 0;
    winrt::weak_ref<wuxc::ListView> list;
    winrt::event_token listToken{};

    std::vector<Row> rows;
    wf::IInspectable rightTappedHandler{nullptr};
    bool applying = false;

    // Diagnostics references still to be dropped (see QueueRelease).
    std::vector<InstanceHandle> pendingRelease;
    winrt::Windows::System::DispatcherQueueTimer releaseTimer{nullptr};
    winrt::event_token releaseTick{};
};

thread_local ThreadState* t_state;

// True while Quick Settings' frame is attached. Until then the retry thread
// keeps trying (see "Retry until attached").
std::atomic<bool> g_frameAttached;
void WakeRetry();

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

    auto key = StorageKey(title.Text());
    auto glyphs = GetGlyphs();
    int saved = key.empty() ? 0 : Wh_GetIntValue(key.c_str(), 0);
    if (saved < 1 || saved > (int)glyphs.size()) {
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
    winrt::hstring glyph{glyphs[saved - 1]};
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

void OnRowRightTapped(wf::IInspectable const& sender,
                      wux::Input::RightTappedRoutedEventArgs const& args) {
    auto* st = t_state;
    if (!st) {
        return;
    }
    try {
        auto* row = FindRow(*st, sender.as<wux::DependencyObject>());
        auto icon = row ? row->icon.get() : nullptr;
        auto title = row ? row->title.get() : nullptr;
        auto key = title ? StorageKey(title.Text()) : std::wstring();
        auto glyphs = GetGlyphs();
        if (!icon || key.empty()) {
            return;
        }
        args.Handled(true);

        int n = (int)glyphs.size();
        int next = 0;
        if (GetKeyState(VK_CONTROL) >= 0) {
            int saved = Wh_GetIntValue(key.c_str(), 0);
            int cur = saved - 1;
            if (saved < 1 || saved > n) {
                // Start from the icon Windows shows, if it's in the list.
                auto it = std::find(glyphs.begin(), glyphs.end(),
                                    std::wstring(icon.Text()));
                cur = it != glyphs.end() ? (int)(it - glyphs.begin()) : -1;
            }
            bool back = GetKeyState(VK_SHIFT) < 0;
            next = (back ? (cur <= 0 ? n - 1 : cur - 1) : (cur + 1) % n) + 1;
        }

        Wh_SetIntValue(key.c_str(), next);
        Wh_Log(L"%s -> %d", key.c_str(), next);
        Apply(*st, *row);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void OnRowContextRequested(wux::UIElement const&,
                           wux::Input::ContextRequestedEventArgs const& args) {
    // Right-click is ours on these rows.
    args.Handled(true);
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

void ReapplyThread() {
    auto* st = t_state;
    if (!st) {
        return;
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
// Frame > page > output list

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

void UnhookList(ThreadState& st) {
    if (auto list = st.list.get()) {
        list.ContainerContentChanging(st.listToken);
    }
    st.list = nullptr;
}

void HookList(ThreadState& st, wuxc::ListView const& list) {
    if (st.list.get() != list) {
        UnhookList(st);
        st.list = winrt::make_weak(list);
        st.listToken = list.ContainerContentChanging(&OnContainerContentChanging);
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

void WatchPage(ThreadState& st) {
    StopPageWatch(st);
    auto frame = st.frame.get();
    auto page = frame ? frame.Content().try_as<wux::FrameworkElement>() : nullptr;
    if (!page) {
        return;
    }
    if (auto list = FindOutputList(page)) {
        HookList(st, list);
        return;
    }
    st.page = winrt::make_weak(page);
    st.pageLayoutPasses = 0;
    st.pageLayoutToken = page.LayoutUpdated(&OnPageLayoutUpdated);
}

void OnFrameContentChanged(wux::DependencyObject const&, wux::DependencyProperty const&) {
    if (auto* st = t_state) {
        try {
            WatchPage(*st);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }
}

void OnFrameUnloaded(wf::IInspectable const&, wux::RoutedEventArgs const&) {
    Wh_Log(L"Quick Settings frame unloaded");
    g_frameAttached = false;
    WakeRetry();
}

// Called from a diagnostics report, inside XAML's tree walk, so the page
// already shown is checked later, once the tree settles (see QueueRelease).
void AttachFrame(ThreadState& st, wuxc::ContentControl const& frame) {
    if (auto old = st.frame.get()) {
        old.UnregisterPropertyChangedCallback(wuxc::ContentControl::ContentProperty(), st.frameToken);
        old.Unloaded(st.frameUnloaded);
    }
    st.frame = winrt::make_weak(frame);
    st.frameToken = frame.RegisterPropertyChangedCallback(
        wuxc::ContentControl::ContentProperty(), &OnFrameContentChanged);
    // Closing Quick Settings doesn't unload the frame, so this means it's
    // being rebuilt: look for the new one.
    st.frameUnloaded = frame.Unloaded(&OnFrameUnloaded);
    st.pageCheckPending = true;
    g_frameAttached = true;
    Wh_Log(L"Attached to Quick Settings");
}

void StopReleases(ThreadState& st);

void UninitThread() {
    auto* st = t_state;
    if (!st) {
        return;
    }
    t_state = nullptr;

    try {
        StopReleases(*st);
        if (auto frame = st->frame.get()) {
            frame.UnregisterPropertyChangedCallback(wuxc::ContentControl::ContentProperty(), st->frameToken);
            frame.Unloaded(st->frameUnloaded);
        }
        StopPageWatch(*st);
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
// XAML diagnostics (TAP), as in Windhawk's Notification Center Styler

// The XAML composition diagnostics corrupt the heap when several UI threads
// add visuals at once. They are skipped when
// HKLM\Software\Microsoft\XAML\Debug\DisableCompositionDiag is 1, which is read
// once from inside AdviseVisualTreeChange, so that read is answered with 1.
thread_local bool g_reportCompositionDiagAsDisabled;

HMODULE GetCurrentModuleHandle() {
    HMODULE module;
    if (!GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           L"", &module)) {
        return nullptr;
    }
    return module;
}

// Implemented by XamlDiagnostics but not declared in xamlom.h.
// UnregisterInstance drops the reference the diagnostics keep to a reported
// element.
static constexpr GUID IID_IXamlDiagnosticsTestHooks = {
    0x735941a2, 0x3ee3, 0x495a, {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetDispatcherQueueForObject(InstanceHandle handle, void** dispatcherQueue) = 0;
};

void QueueRelease(ThreadState& st, InstanceHandle handle);
void RequestDiagnostics(bool on);

// Diagnostics connections made so far (1 = the first).
std::atomic<int> g_connections;
extern std::atomic<int> g_rewalks;

class VisualTreeWatcher
    : public winrt::implements<VisualTreeWatcher, IVisualTreeServiceCallback2, winrt::non_agile> {
   public:
    VisualTreeWatcher(winrt::com_ptr<IUnknown> site)
        : m_diag(site.as<IXamlDiagnostics>()), m_connection(++g_connections) {
        m_diag->QueryInterface(IID_IXamlDiagnosticsTestHooks, m_hooks.put_void());
    }

    HRESULT Advise() {
        return m_diag.as<IVisualTreeService3>()->AdviseVisualTreeChange(this);
    }

    HRESULT Unadvise() {
        return m_diag.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this);
    }

    void ReleaseElement(InstanceHandle handle) {
        if (m_hooks) {
            m_hooks->UnregisterInstance(handle);
        }
    }

   private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation,
                                                 VisualElement element,
                                                 VisualMutationType mutationType) override {
#ifdef WH_TEST
        // Test builds: act like the first connection in a freshly started
        // ShellHost, which doesn't report the frame until it looks again
        // (test_blind_hard: not even then).
        if (g_testBlindFirst && m_connection == 1 && (g_testBlindHard || g_rewalks == 0)) {
            return S_OK;
        }
#endif
        // Elements are reported on their own UI thread.
        auto* st = GetThreadState();

        // Released later from the dispatcher: releasing here, inside XAML's
        // own tree walk, could destroy an element the walk is visiting.
        QueueRelease(*st, element.Handle);
        if (mutationType != Add) {
            return S_OK;
        }
        QueueRelease(*st, relation.Parent);

        if (wcscmp(element.Type, kFrameType) == 0) {
            try {
                wf::IInspectable obj;
                winrt::check_hresult(m_diag->GetIInspectableFromHandle(
                    element.Handle, reinterpret_cast<::IInspectable**>(winrt::put_abi(obj))));
                auto frame = obj.as<wuxc::ContentControl>();
                if (frame.Name() == kFrameName) {
                    if (st->frame.get() != frame) {
                        AttachFrame(*st, frame);
                    }
                    RequestDiagnostics(false);
                }
            } catch (...) {
                Wh_Log(L"Error %08X", winrt::to_hresult());
            }
        }

        // Returning an error stops further reports, so always succeed.
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept override {
        return S_OK;
    }

    winrt::com_ptr<IXamlDiagnostics> m_diag;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_hooks;
    int m_connection;
};

[[clang::no_destroy]] winrt::com_ptr<VisualTreeWatcher> g_visualTreeWatcher;
SRWLOCK g_visualTreeWatcherLock = SRWLOCK_INIT;

winrt::com_ptr<VisualTreeWatcher> GetVisualTreeWatcher() {
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    auto watcher = g_visualTreeWatcher;
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
    return watcher;
}

winrt::com_ptr<VisualTreeWatcher> ExchangeVisualTreeWatcher(winrt::com_ptr<VisualTreeWatcher> watcher) {
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    std::swap(g_visualTreeWatcher, watcher);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    return watcher;
}

// Drops the diagnostics' references to reported elements, from the
// dispatcher, once the tree stops changing. A one-shot timer the thread's
// cleanup can stop, so nothing of the mod stays queued after unloading. Its
// tick also checks the page shown when the frame was found.
void DrainReleases(ThreadState& st) {
    if (st.pendingRelease.empty()) {
        return;
    }
    auto pending = std::move(st.pendingRelease);
    st.pendingRelease.clear();

    auto watcher = GetVisualTreeWatcher();
    if (!watcher) {
        return;
    }
    std::sort(pending.begin(), pending.end());
    pending.erase(std::unique(pending.begin(), pending.end()), pending.end());
    for (auto handle : pending) {
        watcher->ReleaseElement(handle);
    }
}

void QueueRelease(ThreadState& st, InstanceHandle handle) {
    if (!handle) {
        return;
    }
    st.pendingRelease.push_back(handle);

    try {
        if (!st.releaseTimer) {
            auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue) {
                return;
            }
            st.releaseTimer = queue.CreateTimer();
            st.releaseTimer.IsRepeating(false);
            st.releaseTimer.Interval(std::chrono::milliseconds{250});
            st.releaseTick = st.releaseTimer.Tick([](auto&&, auto&&) {
                auto* st = t_state;
                if (!st) {
                    return;
                }
                DrainReleases(*st);
                if (st->pageCheckPending) {
                    st->pageCheckPending = false;
                    try {
                        WatchPage(*st);
                    } catch (...) {
                        Wh_Log(L"Error %08X", winrt::to_hresult());
                    }
                }
            });
        }
        st.releaseTimer.Stop();
        st.releaseTimer.Start();
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void StopReleases(ThreadState& st) {
    if (st.releaseTimer) {
        st.releaseTimer.Stop();
        st.releaseTimer.Tick(st.releaseTick);
        st.releaseTimer = nullptr;
    }
    DrainReleases(st);
}

// Turning reports on or off waits on the UI thread, and is asked for from it,
// so it's done on a thread of its own, one request after another.
SRWLOCK g_diagLock = SRWLOCK_INIT;
HANDLE g_diagThread;
std::atomic<bool> g_diagAdvised;
bool g_unloading;
[[clang::no_destroy]] winrt::com_ptr<IUnknown> g_tapSite;
std::atomic<bool> g_tapInjected;
// When the diagnostics were last asked for (GetTickCount64).
std::atomic<ULONGLONG> g_injectedAt;

void DrainAllThreads();

// Looks again (advise anew) after Quick Settings shows; for modstate / logs.
std::atomic<int> g_rewalks;

enum DiagRequest { kDiagOff, kDiagOn, kDiagRewalk };

// Off lets go of the diagnostics entirely, whatever state they're in, so the
// next FindQuickSettings starts over. A failed on does the same. Rewalk
// advises again on the same connection: one made before Quick Settings built
// its page isn't told about the page, but a new advise walks the whole tree
// as it is now.
void RequestDiag(DiagRequest mode) {
    struct Request {
        DiagRequest mode;
        HANDLE previous;
    };

    AcquireSRWLockExclusive(&g_diagLock);
    if (!g_unloading) {
        auto* request = new Request{mode, g_diagThread};
        HANDLE thread = CreateThread(
            nullptr, 0,
            [](LPVOID param) -> DWORD {
                auto* request = (Request*)param;
                DiagRequest mode = request->mode;
                bool on = mode != kDiagOff;
                if (request->previous) {
                    WaitForSingleObject(request->previous, INFINITE);
                    CloseHandle(request->previous);
                }
                delete request;

                auto watcher = GetVisualTreeWatcher();
                HRESULT hr = S_OK;
                if (mode == kDiagRewalk) {
                    if (!watcher || !g_diagAdvised || g_frameAttached) {
                        return 0;
                    }
                    watcher->Unadvise();
                    g_reportCompositionDiagAsDisabled = true;
                    hr = watcher->Advise();
                    g_reportCompositionDiagAsDisabled = false;
                    if (FAILED(hr)) {
                        g_diagAdvised = false;  // the retry thread starts over
                    }
                    g_rewalks++;
                    Wh_Log(L"Diagnostics looked again: %08X", hr);
                    return 0;
                }
                if (on) {
                    if (!watcher || g_diagAdvised) {
                        return 0;
                    }
                    g_diagAdvised = true;
                    g_reportCompositionDiagAsDisabled = true;
                    hr = watcher->Advise();
                    g_reportCompositionDiagAsDisabled = false;
                    if (FAILED(hr)) {
                        // The retry thread starts over.
                        g_diagAdvised = false;
                    } else {
                        WakeRetry();  // a showing may already be waiting on this
                    }
                } else {
                    if (watcher && g_diagAdvised) {
                        hr = watcher->Unadvise();
                    }
                    g_diagAdvised = false;
                    DrainAllThreads();
                    ExchangeVisualTreeWatcher(nullptr);
                    g_tapSite = nullptr;
                    g_tapInjected = false;
                }
                Wh_Log(L"Diagnostics %s: %08X", on ? L"on" : L"off", hr);
                return 0;
            },
            request, 0, nullptr);
        if (thread) {
            g_diagThread = thread;
        } else {
            delete request;
        }
    }
    ReleaseSRWLockExclusive(&g_diagLock);
}

void RequestDiagnostics(bool on) {
    RequestDiag(on ? kDiagOn : kDiagOff);
}

// {5A1D3C2E-7B4F-4E21-9C8A-3F6E2D1B0A97}
static constexpr CLSID CLSID_WindhawkTAP = {
    0x5a1d3c2e, 0x7b4f, 0x4e21, {0x9c, 0x8a, 0x3f, 0x6e, 0x2d, 0x1b, 0x0a, 0x97}};

class WindhawkTAP : public winrt::implements<WindhawkTAP, IObjectWithSite, winrt::non_agile> {
   public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* pUnkSite) override try {
        winrt::com_ptr<IUnknown> site;
        site.copy_from(pUnkSite);
        g_tapSite = site;
        if (site) {
            // Undo the module reference InitializeXamlDiagnosticsEx took.
            FreeLibrary(GetCurrentModuleHandle());
            if (!GetVisualTreeWatcher()) {
                ExchangeVisualTreeWatcher(winrt::make_self<VisualTreeWatcher>(site));
                RequestDiagnostics(true);
            }
        }
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** ppvSite) noexcept override {
        if (!g_tapSite) {
            *ppvSite = nullptr;
            return E_FAIL;
        }
        return g_tapSite.as(riid, ppvSite);
    }
};

template <class T>
struct SimpleFactory : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppvObject) override try {
        *ppvObject = nullptr;
        if (pUnkOuter) {
            return CLASS_E_NOAGGREGATION;
        }
        return winrt::make<T>().as(riid, ppvObject);
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override { return S_OK; }
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport) STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try {
    if (rclsid == CLSID_WindhawkTAP) {
        *ppv = nullptr;
        return winrt::make<SimpleFactory<WindhawkTAP>>().as(riid, ppv);
    }
    return CLASS_E_CLASSNOTAVAILABLE;
} catch (...) {
    return winrt::to_hresult();
}

__declspec(dllexport) STDAPI DllCanUnloadNow() {
    return winrt::get_module_lock() ? S_FALSE : S_OK;
}

#pragma clang diagnostic pop

HRESULT InjectWindhawkTAP() noexcept {
    HMODULE module = GetCurrentModuleHandle();
    if (!module) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    WCHAR location[MAX_PATH];
    switch (GetModuleFileName(module, location, ARRAYSIZE(location))) {
        case 0:
        case ARRAYSIZE(location):
            return HRESULT_FROM_WIN32(GetLastError());
    }

    HMODULE wuxModule = LoadLibraryEx(L"Windows.UI.Xaml.dll", nullptr,
                                      LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!wuxModule) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    auto ixde = reinterpret_cast<decltype(&InitializeXamlDiagnosticsEx)>(
        GetProcAddress(wuxModule, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    // Try connections until one exists.
    HRESULT hr;
    for (int i = 0; i < 10000; i++) {
        WCHAR connectionName[256];
        wsprintf(connectionName, L"VisualDiagConnection%d", i + 1);
        hr = ixde(connectionName, GetCurrentProcessId(), L"", location,
                  CLSID_WindhawkTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) {
            break;
        }
    }
    return hr;
}

// Connects to the diagnostics and looks for the frame, unless already looking.
// Retry thread only.
void FindQuickSettings() {
    if (g_unloading || g_tapInjected.exchange(true)) {
        return;
    }
    g_injectedAt = GetTickCount64();
    HRESULT hr;
#ifdef WH_TEST
    if (g_testFailInjects > 0) {
        g_testFailInjects--;
        hr = E_FAIL;
    } else
#endif
    hr = InjectWindhawkTAP();
    Wh_Log(L"InjectWindhawkTAP: %08X", hr);
    if (FAILED(hr)) {
        g_tapInjected = false;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Running code on a UI thread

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

// Runs proc on every UI thread that has a state. Any window of the thread
// will do (the Quick Settings window itself is hidden from enumeration).
void ForEachUiThread(RunFromWindowThreadProc_t proc) {
    AcquireSRWLockShared(&g_threadsLock);
    auto threads = g_threads;
    ReleaseSRWLockShared(&g_threadsLock);

    for (DWORD tid : threads) {
        HWND hWnd = nullptr;
        EnumThreadWindows(
            tid,
            [](HWND h, LPARAM p) -> BOOL {
                *(HWND*)p = h;
                return FALSE;
            },
            (LPARAM)&hWnd);
        if (hWnd) {
            RunFromWindowThread(hWnd, proc, nullptr);
        }
    }
}

void DrainAllThreads() {
    ForEachUiThread([](PVOID) {
        if (auto* st = t_state) {
            DrainReleases(*st);
        }
    });
}

////////////////////////////////////////////////////////////////////////////////
// Hooks

void OnWindowCreated(HWND hWnd, LPCWSTR lpClassName) {
    if (((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xFFFF) == 0 ||
        _wcsicmp(lpClassName, L"ControlCenterWindow") != 0) {
        return;
    }
    Wh_Log(L"ControlCenterWindow created");
    // XAML isn't ready yet here; the retry thread looks once it settles.
    WakeRetry();
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, PVOID, DWORD);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle, int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, PVOID lpParam, DWORD dwBand) {
    HWND hWnd = CreateWindowInBand_Original(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam, dwBand);
    if (hWnd) {
        OnWindowCreated(hWnd, lpClassName);
    }
    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, PVOID, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle, int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, PVOID lpParam, DWORD dwBand, DWORD dwTypeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
    if (hWnd) {
        OnWindowCreated(hWnd, lpClassName);
    }
    return hWnd;
}

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey, LPCWSTR lpSubKey, DWORD ulOptions, REGSAM samDesired, PHKEY phkResult) {
    LSTATUS result = RegOpenKeyExW_Original(hKey, lpSubKey, ulOptions, samDesired, phkResult);
    if (result == ERROR_SUCCESS || !g_reportCompositionDiagAsDisabled ||
        hKey != HKEY_LOCAL_MACHINE || !lpSubKey ||
        _wcsicmp(lpSubKey, L"Software\\Microsoft\\XAML\\Debug") != 0) {
        return result;
    }
    // The key usually doesn't exist; hand out one that does so the value is
    // queried.
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft",
                                  ulOptions, samDesired, phkResult);
}

using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;
LSTATUS WINAPI RegQueryValueExW_Hook(HKEY hKey, LPCWSTR lpValueName, LPDWORD lpReserved, LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData) {
    if (!g_reportCompositionDiagAsDisabled || !lpValueName ||
        _wcsicmp(lpValueName, L"DisableCompositionDiag") != 0) {
        return RegQueryValueExW_Original(hKey, lpValueName, lpReserved, lpType, lpData, lpcbData);
    }
    if (lpType) {
        *lpType = REG_DWORD;
    }
    if (lpData && (!lpcbData || *lpcbData < sizeof(DWORD))) {
        if (lpcbData) {
            *lpcbData = sizeof(DWORD);
        }
        return ERROR_MORE_DATA;
    }
    if (lpData) {
        *reinterpret_cast<DWORD*>(lpData) = 1;
    }
    if (lpcbData) {
        *lpcbData = sizeof(DWORD);
    }
    return ERROR_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////
// Retry until attached
//
// A ShellHost started at sign-in (or after a crash) loads the mod while Quick
// Settings is still being built. Diagnostics connected then can stay blind to
// the frame for good, so the mod looked dead until it was turned off and on.
// This thread keeps at it instead:
// - connects once Quick Settings exists and ShellHost has settled;
// - starts over if a connection fails or never comes up;
// - when Quick Settings shows and the frame isn't found yet, looks again at
//   once and a few times in the next 1.5 s (Quick Settings builds its page on
//   the first opening, which a connection made earlier isn't told about; a
//   new advise walks the tree, and in a just-started ShellHost the page can
//   take a moment);
// - starts over if the frame still isn't found a little later.
// Once attached it only sleeps; it wakes again if the frame goes away.

constexpr ULONGLONG kSettleMs = 5000;         // after ShellHost starts
constexpr ULONGLONG kConnectTimeoutMs = 5000; // no working connection by then
constexpr ULONGLONG kShownGraceMs = 2500;     // shown, frame not found by then
constexpr ULONGLONG kRewalkMs[] = {0, 300, 800, 1500};  // after a showing: look again
constexpr DWORD kPollMinMs = 1000;
constexpr DWORD kPollMaxMs = 30000;

HANDLE g_retryThread;
HANDLE g_retryStop;
HANDLE g_retryWake;
std::atomic<ULONGLONG> g_shownAt;    // Quick Settings last shown
std::atomic<ULONGLONG> g_rewalkedAt; // last looked again for a showing
// The showing being looked again for, and the next kRewalkMs step (retry
// thread only).
ULONGLONG g_rewalkFrom;
size_t g_rewalkStep;
// For modstate / logs: connection attempts and restarts.
std::atomic<int> g_connects;
std::atomic<int> g_restarts;

void WakeRetry() {
    if (HANDLE wake = g_retryWake) {
        SetEvent(wake);
    }
}

HWND FindControlCenterWindow() {
    // FindWindowEx, not EnumWindows: the window is in a z-order band.
    DWORD self = GetCurrentProcessId();
    for (HWND h = nullptr; (h = FindWindowEx(nullptr, h, L"ControlCenterWindow", nullptr));) {
        DWORD pid = 0;
        if (GetWindowThreadProcessId(h, &pid) && pid == self) {
            return h;
        }
    }
    return nullptr;
}

ULONGLONG ProcessAgeMs() {
    FILETIME created, exited, kernel, user, now;
    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user)) {
        return ~0ull;
    }
    GetSystemTimeAsFileTime(&now);
    ULARGE_INTEGER c{{created.dwLowDateTime, created.dwHighDateTime}};
    ULARGE_INTEGER n{{now.dwLowDateTime, now.dwHighDateTime}};
    return n.QuadPart > c.QuadPart ? (n.QuadPart - c.QuadPart) / 10000 : 0;
}

void CALLBACK OnShowEvent(HWINEVENTHOOK, DWORD, HWND hWnd, LONG idObject, LONG idChild, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hWnd || g_frameAttached) {
        return;
    }
    WCHAR cls[32];
    if (GetClassName(hWnd, cls, ARRAYSIZE(cls)) && _wcsicmp(cls, L"ControlCenterWindow") == 0) {
        g_shownAt = GetTickCount64();
        WakeRetry();
    }
}

// One look. Returns how long to wait before the next (INFINITE: until woken).
DWORD CheckAttached(DWORD* poll, ULONGLONG* lastRestart) {
    if (g_unloading || g_frameAttached) {
        *poll = kPollMinMs;
        return INFINITE;
    }
    ULONGLONG now = GetTickCount64();
    auto backoff = [&] {
        DWORD wait = *poll;
        *poll = std::min<DWORD>(*poll * 2, kPollMaxMs);
        return wait;
    };

    if (!g_tapInjected) {
        if (!GetModuleHandle(L"Windows.UI.Xaml.dll") || !FindControlCenterWindow()) {
            return backoff();  // not built yet
        }
        ULONGLONG age = ProcessAgeMs();
        if (age < kSettleMs) {
            return (DWORD)(kSettleMs - age);
        }
        g_connects++;
        FindQuickSettings();
        return g_tapInjected ? (DWORD)kConnectTimeoutMs : backoff();
    }

    // Connected, or asked to be: is it working?
    ULONGLONG injectedAt = g_injectedAt;
    ULONGLONG since = now - injectedAt;
    bool noConnection = !g_diagAdvised && since >= kConnectTimeoutMs;
    // A showing this connection should find the frame for: one since it was
    // made, or just before (Quick Settings may still be building its page).
    // Timed from whichever came last.
    ULONGLONG shown = g_shownAt;
    bool showing = shown && shown + kShownGraceMs > injectedAt;
    ULONGLONG from = std::max(shown, injectedAt);
    if (showing && g_diagAdvised) {
        if (from != g_rewalkFrom) {
            g_rewalkFrom = from;
            g_rewalkStep = 0;
        }
        if (g_rewalkStep < ARRAYSIZE(kRewalkMs) && now - from >= kRewalkMs[g_rewalkStep]) {
            while (g_rewalkStep < ARRAYSIZE(kRewalkMs) && now - from >= kRewalkMs[g_rewalkStep]) {
                g_rewalkStep++;  // one look for any steps already due
            }
            g_rewalkedAt = now;
            Wh_Log(L"Quick Settings shown, frame not found yet: looking again (%d)", (int)g_rewalkStep);
            RequestDiag(kDiagRewalk);
        }
    }
    bool blind = g_diagAdvised && showing && now - from >= kShownGraceMs;
    if (!noConnection && !blind) {
        if (!g_diagAdvised) {
            return (DWORD)(kConnectTimeoutMs - since);
        }
        if (showing) {
            ULONGLONG due = from + kShownGraceMs;
            if (g_rewalkStep < ARRAYSIZE(kRewalkMs)) {
                due = std::min(due, from + kRewalkMs[g_rewalkStep]);
            }
            return due > now ? (DWORD)(due - now) : 0;
        }
        return INFINITE;  // waiting for Quick Settings to show
    }
    // Not more than once every few seconds, in case something keeps failing.
    if (now - *lastRestart < kPollMinMs * 3) {
        return (DWORD)(kPollMinMs * 3 - (now - *lastRestart));
    }
    *lastRestart = now;
    g_restarts++;
    Wh_Log(L"Not attached (%s), starting over", noConnection ? L"no connection" : L"frame not reported");
    RequestDiagnostics(false);
    return 500;
}

DWORD WINAPI RetryThread(LPVOID) {
    MSG msg;
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // message queue for the hooks
    DWORD self = GetCurrentProcessId();
    HWINEVENTHOOK show = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, OnShowEvent, self,
                                         0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK uncloak = SetWinEventHook(EVENT_OBJECT_UNCLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
                                            OnShowEvent, self, 0, WINEVENT_OUTOFCONTEXT);

    DWORD poll = kPollMinMs;
    ULONGLONG lastRestart = 0;
    ULONGLONG due = 0;  // next look; ~0 = only when woken
    HANDLE events[] = {g_retryStop, g_retryWake};
    for (;;) {
        ULONGLONG now = GetTickCount64();
        DWORD wait = due == ~0ull ? INFINITE : due > now ? (DWORD)(due - now) : 0;
        DWORD r = MsgWaitForMultipleObjects(2, events, FALSE, wait, QS_ALLINPUT);
        if (r == WAIT_OBJECT_0 || r == WAIT_FAILED) {
            break;
        }
        if (r == WAIT_OBJECT_0 + 2) {
            // Hook events; one that matters wakes this thread.
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
                DispatchMessage(&msg);
            }
            continue;
        }
        if (r == WAIT_OBJECT_0 + 1) {
            poll = kPollMinMs;  // something changed: look soon
        }
        DWORD next;
        try {
            next = CheckAttached(&poll, &lastRestart);
        } catch (...) {
            next = kPollMaxMs;
        }
        due = next == INFINITE ? ~0ull : GetTickCount64() + next;
    }

    if (show) {
        UnhookWinEvent(show);
    }
    if (uncloak) {
        UnhookWinEvent(uncloak);
    }
    return 0;
}

void StartRetryThread() {
    g_retryStop = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_retryWake = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (g_retryStop && g_retryWake) {
        g_retryThread = CreateThread(nullptr, 0, RetryThread, nullptr, 0, nullptr);
    }
}

void StopRetryThread() {
    if (g_retryStop) {
        SetEvent(g_retryStop);
    }
    if (g_retryThread) {
        WaitForSingleObject(g_retryThread, INFINITE);
        CloseHandle(g_retryThread);
        g_retryThread = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Settings app (SystemSettings.exe)
//
// Settings picks a device's icon from its form factor, read once per device
// through the endpoint property store when the sound devices load. That read
// is answered with the form factor closest to the device's chosen icon.

bool g_isSettingsApp;
HANDLE g_settingsHookThread;

// Form factor that Settings shows like the glyph, or -1.
int FormFactorForGlyph(std::wstring const& glyph) {
    if (glyph.size() != 1) {
        return -1;
    }
    switch (glyph[0]) {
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
    auto key = StorageKey(winrt::hstring(deviceName));
    if (key.empty()) {
        return -1;
    }
    int saved = Wh_GetIntValue(key.c_str(), 0);
    auto glyphs = GetGlyphs();
    if (saved <= 0 || saved > (int)glyphs.size()) {
        return -1;
    }
    return FormFactorForGlyph(glyphs[saved - 1]);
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
    void* getValue = nullptr;
    for (int attempt = 0; !getValue && attempt < 60; attempt++) {
        if (attempt > 0 && WaitForSingleObject(g_retryStop, 1000) != WAIT_TIMEOUT) {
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
            getValue = (*reinterpret_cast<void***>(store.get()))[5];
        }
    }
    if (SUCCEEDED(init)) {
        CoUninitialize();
    }

    if (!getValue) {
        Wh_Log(L"No audio endpoint property store");
        return 0;
    }
    if (WaitForSingleObject(g_retryStop, 0) != WAIT_TIMEOUT) {
        return 0;  // unloading
    }
    Wh_SetFunctionHook(getValue, (void*)PropertyStore_GetValue_Hook,
                       (void**)&PropertyStore_GetValue_Original);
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

    HMODULE user32 = LoadLibraryEx(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (user32) {
        if (void* p = (void*)GetProcAddress(user32, "CreateWindowInBand")) {
            Wh_SetFunctionHook(p, (void*)CreateWindowInBand_Hook,
                               (void**)&CreateWindowInBand_Original);
        }
        if (void* p = (void*)GetProcAddress(user32, "CreateWindowInBandEx")) {
            Wh_SetFunctionHook(p, (void*)CreateWindowInBandEx_Hook,
                               (void**)&CreateWindowInBandEx_Original);
        }
    }

    HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
    if (kernelBase) {
        if (void* p = (void*)GetProcAddress(kernelBase, "RegOpenKeyExW")) {
            Wh_SetFunctionHook(p, (void*)RegOpenKeyExW_Hook,
                               (void**)&RegOpenKeyExW_Original);
        }
        if (void* p = (void*)GetProcAddress(kernelBase, "RegQueryValueExW")) {
            Wh_SetFunctionHook(p, (void*)RegQueryValueExW_Hook,
                               (void**)&RegQueryValueExW_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_isSettingsApp) {
        g_retryStop = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        g_settingsHookThread = CreateThread(nullptr, 0, HookSettingsApp, nullptr, 0, nullptr);
        return;
    }

    // Looks right away if ShellHost has been running a while (the mod was
    // just turned on), else once Quick Settings is built; then until attached.
    StartRetryThread();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    // Hooks are removed after this; don't let one be added later.
    if (g_settingsHookThread) {
        SetEvent(g_retryStop);
        WaitForSingleObject(g_settingsHookThread, INFINITE);
        CloseHandle(g_settingsHookThread);
        g_settingsHookThread = nullptr;
    }
    if (g_isSettingsApp && g_retryStop) {
        CloseHandle(g_retryStop);
        g_retryStop = nullptr;
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    if (g_isSettingsApp) {
        return;
    }

    // No more tries; then let a pending on/off request finish and make sure
    // reports are off.
    StopRetryThread();
    AcquireSRWLockExclusive(&g_diagLock);
    g_unloading = true;
    HANDLE thread = g_diagThread;
    g_diagThread = nullptr;
    ReleaseSRWLockExclusive(&g_diagLock);
    if (thread) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
    auto watcher = GetVisualTreeWatcher();
    if (watcher && g_diagAdvised) {
        watcher->Unadvise();
        g_diagAdvised = false;
    }

    // Clean up on each UI thread while the watcher can still hand back the
    // references queued there.
    ForEachUiThread([](PVOID) { UninitThread(); });
    ExchangeVisualTreeWatcher(nullptr);
    g_tapSite = nullptr;

    HANDLE wake = g_retryWake;
    g_retryWake = nullptr;
    CloseHandle(wake);
    CloseHandle(g_retryStop);
    g_retryStop = nullptr;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();
    if (!g_isSettingsApp) {
        ForEachUiThread([](PVOID) { ReapplyThread(); });
    }
}
