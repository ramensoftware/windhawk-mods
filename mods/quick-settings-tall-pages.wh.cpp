// ==WindhawkMod==
// @id              quick-settings-tall-pages
// @name            Quick Settings Tall Pages
// @description     Makes Quick Settings sub-pages such as the volume mixer (Win+Ctrl+V) taller, without changing the main panel
// @version         1.0
// @author          ceeprus
// @github          https://github.com/ceeprus
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Quick Settings Tall Pages

The Quick Settings sub-pages (the Sound output volume mixer, Wi-Fi, Bluetooth
and others) are about 400 px tall, so a mixer with many apps needs scrolling.
Windows sets that height again on every page switch, and a fixed height from a
styler mod also stretches the main panel.

This mod resizes the Quick Settings box (`ControlCenterRegion`) only while a
sub-page is open. Going back to the main panel restores the height Windows
chose.

Set the height under Settings. The default is 1300 px. The mod keeps the box
at least 40 px shorter than the screen, and the lowest value it accepts is
200 px.

The visual tree watcher code is adapted from m417z's Windows 11 Notification
Center Styler mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- height: 1300
  $name: Sub-page height
  $description: Height of the Quick Settings box in pixels while a sub-page is open, capped at the screen height minus 40
*/
// ==/WindhawkModSettings==

#include <xamlom.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Media.h>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;

std::atomic<bool> g_initialized;
thread_local bool g_initializedForThread;
thread_local bool g_reportCompositionDiagAsDisabled;

double g_height = 1300;

// Everything below runs on the Quick Settings UI thread.

struct PageEntry {
    winrt::weak_ref<wux::FrameworkElement> page;
    winrt::weak_ref<wux::FrameworkElement> pageWindow;
    wux::FrameworkElement::Loaded_revoker loadedRevoker;
    wux::FrameworkElement::Unloaded_revoker unloadedRevoker;
};

winrt::weak_ref<wux::FrameworkElement> g_region;
int64_t g_regionHeightToken = 0;
double g_lastSystemHeight = NAN;
bool g_overriding = false;
bool g_writing = false;
std::vector<PageEntry> g_pages;

// Layers between a page and the region that got a MinHeight from us, with the
// value they had before.
struct BumpedElement {
    winrt::weak_ref<wux::FrameworkElement> element;
    wf::IInspectable originalLocalValue;
};
std::vector<BumpedElement> g_bumped;

// The configured height, capped so the page header stays on screen when the
// Quick Settings window is shorter than the setting.
double TargetHeight(wux::FrameworkElement const& region) {
    double height = g_height;
    try {
        if (auto root = region.XamlRoot()) {
            double rootHeight = root.Size().Height;
            if (rootHeight > 200) {
                height = std::min(height, rootHeight - 40);
            }
        }
    } catch (...) {
    }
    return height;
}

void BumpAncestors(wux::FrameworkElement const& page, wux::FrameworkElement const& region, double target) {
    double minHeight = target - 2;
    wux::DependencyObject current = page;
    for (int i = 0; current && i < 12; i++) {
        auto fe = current.try_as<wux::FrameworkElement>();
        if (fe) {
            if (fe == region) {
                break;
            }
            bool known = false;
            for (auto& bumped : g_bumped) {
                if (bumped.element.get() == fe) {
                    known = true;
                    break;
                }
            }
            if (!known) {
                g_bumped.push_back({winrt::make_weak(fe),
                                    fe.ReadLocalValue(wux::FrameworkElement::MinHeightProperty())});
            }
            if (fe.MinHeight() != minHeight) {
                fe.MinHeight(minHeight);
            }
        }
        current = wux::Media::VisualTreeHelper::GetParent(current);
    }
}

void UnbumpAncestors() {
    for (auto& bumped : g_bumped) {
        auto fe = bumped.element.get();
        if (!fe) {
            continue;
        }
        if (bumped.originalLocalValue == wux::DependencyProperty::UnsetValue()) {
            fe.ClearValue(wux::FrameworkElement::MinHeightProperty());
        } else {
            fe.SetValue(wux::FrameworkElement::MinHeightProperty(), bumped.originalLocalValue);
        }
    }
    g_bumped.clear();
}

wux::FrameworkElement FindAncestorByName(wux::DependencyObject element,
                                         std::wstring_view name) {
    for (int i = 0; element && i < 8; i++) {
        element = wux::Media::VisualTreeHelper::GetParent(element);
        if (auto fe = element.try_as<wux::FrameworkElement>()) {
            if (fe.Name() == name) {
                return fe;
            }
        }
    }
    return nullptr;
}

bool IsAnyPageActive() {
    for (auto& entry : g_pages) {
        auto page = entry.page.get();
        if (!page || !page.IsLoaded() ||
            page.Visibility() != wux::Visibility::Visible) {
            continue;
        }
        auto pageWindow = entry.pageWindow.get();
        if (pageWindow && pageWindow.Visibility() != wux::Visibility::Visible) {
            continue;
        }
        return true;
    }
    return false;
}

void WriteRegionHeight(wux::FrameworkElement const& region, double value) {
    g_writing = true;
    if (std::isnan(value)) {
        region.ClearValue(wux::FrameworkElement::HeightProperty());
    } else {
        region.Height(value);
    }
    g_writing = false;
}

void Enforce() {
    auto region = g_region.get();
    if (!region) {
        return;
    }

    if (IsAnyPageActive()) {
        double target = TargetHeight(region);
        if (region.Height() != target) {
            if (!g_overriding) {
                g_lastSystemHeight = region.Height();
            }
            WriteRegionHeight(region, target);
        }
        g_overriding = true;
        for (auto& entry : g_pages) {
            auto page = entry.page.get();
            if (page && page.IsLoaded()) {
                BumpAncestors(page, region, target);
            }
        }
    } else if (g_overriding) {
        g_overriding = false;
        UnbumpAncestors();
        WriteRegionHeight(region, g_lastSystemHeight);
    }
}

void PruneDeadPages() {
    std::erase_if(g_pages, [](PageEntry const& entry) {
        return !entry.page.get();
    });
}

void TrackRegion(wux::FrameworkElement const& region) {
    if (auto old = g_region.get()) {
        if (old == region) {
            return;
        }
        old.UnregisterPropertyChangedCallback(
            wux::FrameworkElement::HeightProperty(), g_regionHeightToken);
    }

    Wh_Log(L"Tracking ControlCenterRegion");
    g_region = winrt::make_weak(region);
    g_overriding = false;
    g_lastSystemHeight = NAN;
    g_regionHeightToken = region.RegisterPropertyChangedCallback(
        wux::FrameworkElement::HeightProperty(),
        [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
            if (g_writing) {
                return;
            }
            auto region = sender.as<wux::FrameworkElement>();
            // A write by the system: remember it for restoring later.
            if (region.Height() != TargetHeight(region)) {
                g_lastSystemHeight = region.Height();
                g_overriding = false;
            }
            Enforce();
        });
    Enforce();
}

void TrackPage(wux::FrameworkElement const& page) {
    PruneDeadPages();
    for (auto& entry : g_pages) {
        if (entry.page.get() == page) {
            return;
        }
    }

    Wh_Log(L"Tracking FullScreenPage");
    PageEntry entry;
    entry.page = winrt::make_weak(page);
    if (auto pageWindow = FindAncestorByName(page, L"PageWindow")) {
        entry.pageWindow = winrt::make_weak(pageWindow);
    }
    entry.loadedRevoker = page.Loaded(
        winrt::auto_revoke,
        [](wf::IInspectable const&, wux::RoutedEventArgs const&) { Enforce(); });
    entry.unloadedRevoker = page.Unloaded(
        winrt::auto_revoke,
        [](wf::IInspectable const&, wux::RoutedEventArgs const&) {
            PruneDeadPages();
            Enforce();
        });
    g_pages.push_back(std::move(entry));
    Enforce();
}

void OnElementAdded(wux::FrameworkElement const& element, PCWSTR type) {
    auto name = element.Name();
    if (name == L"ControlCenterRegion") {
        TrackRegion(element);
    } else if (name == L"FullScreenPageControl" &&
               wcscmp(type, L"ControlCenter.FullScreenPage") == 0) {
        TrackPage(element);
    }
}

void RestoreAll() {
    g_pages.clear();
    UnbumpAncestors();

    if (auto region = g_region.get()) {
        region.UnregisterPropertyChangedCallback(
            wux::FrameworkElement::HeightProperty(), g_regionHeightToken);
        if (g_overriding) {
            WriteRegionHeight(region, g_lastSystemHeight);
        }
    }
    g_region = nullptr;
    g_regionHeightToken = 0;
    g_overriding = false;
    g_lastSystemHeight = NAN;
}

// XAML diagnostics hold a reference to every reported element; release them later so closed pages can be freed.

static constexpr GUID IID_IXamlDiagnosticsTestHooks = {
    0x735941a2, 0x3ee3, 0x495a, {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetDispatcherQueueForObject(InstanceHandle handle, void** dispatcherQueue) = 0;
};

thread_local std::vector<InstanceHandle> g_pendingRelease;
thread_local winrt::Windows::System::DispatcherQueueTimer g_releaseTimer{nullptr};
thread_local winrt::Windows::System::DispatcherQueueTimer::Tick_revoker g_releaseTimerRevoker;

void FlushReleases();

void QueueRelease(InstanceHandle handle) {
    if (!handle) {
        return;
    }
    g_pendingRelease.push_back(handle);

    try {
        if (!g_releaseTimer) {
            auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue) {
                // No safe place to release from: let the diagnostics keep
                // them rather than growing this list forever.
                Wh_Log(L"No dispatcher queue, elements will be held");
                g_pendingRelease.clear();
                return;
            }
            g_releaseTimer = queue.CreateTimer();
            g_releaseTimer.IsRepeating(false);
            g_releaseTimer.Interval(std::chrono::milliseconds{300});
            g_releaseTimerRevoker = g_releaseTimer.Tick(
                winrt::auto_revoke,
                [](winrt::Windows::System::DispatcherQueueTimer const&,
                   wf::IInspectable const&) { FlushReleases(); });
        }
        // Debounce: restart so the flush runs once the burst is over.
        g_releaseTimer.Stop();
        g_releaseTimer.Start();
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void StopReleases() {
    g_pendingRelease.clear();
    if (g_releaseTimer) {
        try {
            g_releaseTimer.Stop();
        } catch (...) {
        }
    }
    g_releaseTimerRevoker.revoke();
    g_releaseTimer = nullptr;
}

// Visual tree watcher (TAP), adapted from m417z's Windhawk styler mods.

HMODULE GetCurrentModuleHandle() {
    HMODULE module;
    if (!GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           L"", &module)) {
        return nullptr;
    }
    return module;
}

class VisualTreeWatcher : public winrt::implements<VisualTreeWatcher, IVisualTreeServiceCallback2, winrt::non_agile> {
public:
    VisualTreeWatcher(winrt::com_ptr<IUnknown> site)
        : m_XamlDiagnostics(site.as<IXamlDiagnostics>()) {
        m_XamlDiagnostics->QueryInterface(IID_IXamlDiagnosticsTestHooks, m_TestHooks.put_void());

        // Advising from the current thread can hang, use a new thread.
        HANDLE thread = CreateThread(
            nullptr, 0,
            [](LPVOID param) -> DWORD {
                auto watcher = reinterpret_cast<VisualTreeWatcher*>(param);
                auto service = watcher->m_XamlDiagnostics.as<IVisualTreeService3>();
                g_reportCompositionDiagAsDisabled = true;
                HRESULT hr = service->AdviseVisualTreeChange(watcher);
                g_reportCompositionDiagAsDisabled = false;
                watcher->Release();
                if (FAILED(hr)) {
                    Wh_Log(L"AdviseVisualTreeChange error %08X", hr);
                }
                return 0;
            },
            this, 0, nullptr);
        if (thread) {
            AddRef();
            CloseHandle(thread);
        }
    }

    void Unadvise() {
        m_XamlDiagnostics.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this);
    }

    void ReleaseHandle(InstanceHandle handle) {
        if (m_TestHooks) {
            m_TestHooks->UnregisterInstance(handle);
        }
    }

private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation, VisualElement element, VisualMutationType mutationType) override try {
        if (!g_initializedForThread) {
            return S_OK;
        }

        if (mutationType == Add) {
            try {
                wf::IInspectable inspectable;
                winrt::check_hresult(m_XamlDiagnostics->GetIInspectableFromHandle(
                    element.Handle, reinterpret_cast<::IInspectable**>(winrt::put_abi(inspectable))));
                if (auto fe = inspectable.try_as<wux::FrameworkElement>()) {
                    OnElementAdded(fe, element.Type ? element.Type : L"");
                }
            } catch (...) {
                Wh_Log(L"Error %08X", winrt::to_hresult());
            }
            QueueRelease(element.Handle);
            QueueRelease(relation.Parent);
        } else if (mutationType == Remove) {
            QueueRelease(element.Handle);
        }

        return S_OK;
    } catch (...) {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept override {
        return S_OK;
    }

    winrt::com_ptr<IXamlDiagnostics> m_XamlDiagnostics;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_TestHooks;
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

void FlushReleases() {
    auto pending = std::move(g_pendingRelease);
    g_pendingRelease.clear();

    auto watcher = GetVisualTreeWatcher();
    if (!watcher) {
        return;
    }

    std::sort(pending.begin(), pending.end());
    pending.erase(std::unique(pending.begin(), pending.end()), pending.end());
    for (auto handle : pending) {
        watcher->ReleaseHandle(handle);
    }
}

// {6E1C3A52-7B44-4F0E-9C1D-2A8B5E7F9031}
static constexpr CLSID CLSID_TallPagesTAP = {0x6e1c3a52, 0x7b44, 0x4f0e, {0x9c, 0x1d, 0x2a, 0x8b, 0x5e, 0x7f, 0x90, 0x31}};

class TallPagesTAP : public winrt::implements<TallPagesTAP, IObjectWithSite, winrt::non_agile> {
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* pUnkSite) override try {
        if (auto previous = ExchangeVisualTreeWatcher(nullptr)) {
            previous->Unadvise();
        }

        site.copy_from(pUnkSite);

        if (site) {
            // Decrease refcount increased by InitializeXamlDiagnosticsEx.
            FreeLibrary(GetCurrentModuleHandle());
            ExchangeVisualTreeWatcher(winrt::make_self<VisualTreeWatcher>(site));
        }

        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** ppvSite) noexcept override {
        return site.as(riid, ppvSite);
    }

private:
    winrt::com_ptr<IUnknown> site;
};

template <class T>
struct SimpleFactory : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppvObject) override try {
        if (pUnkOuter) {
            return CLASS_E_NOAGGREGATION;
        }
        *ppvObject = nullptr;
        return winrt::make<T>().as(riid, ppvObject);
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override { return S_OK; }
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport) _Use_decl_annotations_ STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try {
    if (rclsid == CLSID_TallPagesTAP) {
        *ppv = nullptr;
        return winrt::make<SimpleFactory<TallPagesTAP>>().as(riid, ppv);
    }
    return CLASS_E_CLASSNOTAVAILABLE;
} catch (...) {
    return winrt::to_hresult();
}

__declspec(dllexport) _Use_decl_annotations_ STDAPI DllCanUnloadNow() {
    return winrt::get_module_lock() ? S_FALSE : S_OK;
}

#pragma clang diagnostic pop

using PFN_INITIALIZE_XAML_DIAGNOSTICS_EX = decltype(&InitializeXamlDiagnosticsEx);

HRESULT InjectTAP() noexcept {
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

    HMODULE wuxModule = LoadLibraryEx(L"Windows.UI.Xaml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!wuxModule) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(
        GetProcAddress(wuxModule, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    HRESULT hr = E_FAIL;
    for (int i = 0; i < 10000; i++) {
        WCHAR connectionName[256];
        wsprintf(connectionName, L"VisualDiagConnection%d", i + 1);
        hr = ixde(connectionName, GetCurrentProcessId(), L"", location, CLSID_TallPagesTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) {
            break;
        }
    }
    return hr;
}

// Init / uninit plumbing, adapted from m417z's styler mods.

void InitializeForCurrentThread() {
    g_initializedForThread = true;
}

void UninitializeForCurrentThread() {
    StopReleases();
    RestoreAll();
    g_initializedForThread = false;
}

void InitializeTap() {
    if (g_initialized.exchange(true)) {
        return;
    }
    HRESULT hr = InjectTAP();
    if (FAILED(hr)) {
        Wh_Log(L"InjectTAP error %08X", hr);
    }
}

void UninitializeTap() {
    if (auto watcher = ExchangeVisualTreeWatcher(nullptr)) {
        watcher->Unadvise();
    }
    g_initialized = false;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, PVOID procParam) {
    static const UINT msg = RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (threadId == 0) {
        return false;
    }

    if (threadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == msg) {
                    auto* param = (PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }

    PARAM param{proc, procParam};
    SendMessage(hWnd, msg, 0, (LPARAM)&param);
    UnhookWindowsHookEx(hook);
    return true;
}

bool RunFromWindowThreadViaPostMessage(HWND hWnd, RunFromWindowThreadProc_t proc, PVOID procParam) {
    static const UINT msg = RegisterWindowMessage(L"Windhawk_RunFromWindowThreadViaPostMessage_" WH_MOD_ID);

    struct PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
        HHOOK hook;
    };

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (threadId == 0) {
        return false;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_GETMESSAGE,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION && wParam == PM_REMOVE) {
                MSG* m = (MSG*)lParam;
                if (m->message == msg) {
                    auto* param = (PARAM*)m->lParam;
                    if (param) {
                        param->proc(param->procParam);
                        UnhookWindowsHookEx(param->hook);
                        delete param;
                        m->lParam = 0;
                    }
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }

    auto* param = new PARAM{proc, procParam, hook};
    if (!PostMessage(hWnd, msg, 0, (LPARAM)param)) {
        UnhookWindowsHookEx(hook);
        delete param;
        return false;
    }
    return true;
}

void OnWindowCreated(HWND hWnd, LPCWSTR lpClassName) {
    BOOL textual = ((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xffff) != 0;
    if (textual && _wcsicmp(lpClassName, L"ControlCenterWindow") == 0) {
        Wh_Log(L"ControlCenterWindow created");
        // Initializing at creation time is too early.
        RunFromWindowThreadViaPostMessage(
            hWnd,
            [](PVOID) {
                InitializeForCurrentThread();
                InitializeTap();
            },
            nullptr);
    }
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

// Report composition diagnostics as disabled during AdviseVisualTreeChange; they aren't thread safe.
using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey, LPCWSTR lpSubKey, DWORD ulOptions, REGSAM samDesired, PHKEY phkResult) {
    LSTATUS result = RegOpenKeyExW_Original(hKey, lpSubKey, ulOptions, samDesired, phkResult);
    if (result == ERROR_SUCCESS || !g_reportCompositionDiagAsDisabled ||
        hKey != HKEY_LOCAL_MACHINE || !lpSubKey ||
        _wcsicmp(lpSubKey, L"Software\\Microsoft\\XAML\\Debug") != 0) {
        return result;
    }
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft", ulOptions, samDesired, phkResult);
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

std::vector<HWND> GetControlCenterWindows() {
    std::vector<HWND> hWnds;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            if (!GetWindowThreadProcessId(hWnd, &pid) || pid != GetCurrentProcessId()) {
                return TRUE;
            }
            WCHAR className[32];
            if (GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"ControlCenterWindow") == 0) {
                ((std::vector<HWND>*)lParam)->push_back(hWnd);
            }
            return TRUE;
        },
        (LPARAM)&hWnds);
    return hWnds;
}

void LoadSettings() {
    int height = Wh_GetIntSetting(L"height");
    if (height < 200) {
        height = 200;
    }
    g_height = height;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    LoadSettings();

    HMODULE user32 = LoadLibraryEx(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (user32) {
        if (void* p = (void*)GetProcAddress(user32, "CreateWindowInBand")) {
            Wh_SetFunctionHook(p, (void*)CreateWindowInBand_Hook, (void**)&CreateWindowInBand_Original);
        }
        if (void* p = (void*)GetProcAddress(user32, "CreateWindowInBandEx")) {
            Wh_SetFunctionHook(p, (void*)CreateWindowInBandEx_Hook, (void**)&CreateWindowInBandEx_Original);
        }
    }

    HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
    Wh_SetFunctionHook((void*)GetProcAddress(kernelBase, "RegOpenKeyExW"), (void*)RegOpenKeyExW_Hook, (void**)&RegOpenKeyExW_Original);
    Wh_SetFunctionHook((void*)GetProcAddress(kernelBase, "RegQueryValueExW"), (void*)RegQueryValueExW_Hook, (void**)&RegQueryValueExW_Original);

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    bool any = false;
    for (HWND hWnd : GetControlCenterWindows()) {
        RunFromWindowThread(hWnd, [](PVOID) { InitializeForCurrentThread(); }, nullptr);
        any = true;
    }
    if (any) {
        InitializeTap();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    UninitializeTap();
    for (HWND hWnd : GetControlCenterWindows()) {
        RunFromWindowThread(hWnd, [](PVOID) { UninitializeForCurrentThread(); }, nullptr);
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = TRUE;
    return TRUE;
}
