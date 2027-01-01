// ==WindhawkMod==
// @id              quick-settings-tall-pages
// @name            Quick Settings Tall Pages
// @description     Makes Quick Settings sub-pages such as the volume mixer (Win+Ctrl+V) taller, without changing the main panel
// @version         1.1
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

![The volume mixer sub-page with the mod enabled](https://raw.githubusercontent.com/ceeprus/windhawk-mods/assets/quick-settings-tall-pages/volume-mixer.png)

A sub-page that is already open when the mod is enabled keeps its old
height until you open it again.

Set the height under Settings. The default is 1300. The value is in effective
pixels, so at 150% display scale 1300 covers 1950 physical pixels. The mod
keeps the box at least 40 px shorter than the screen, and the lowest value it
accepts is 200.

Requires Windows 11 24H2 or later, where Quick Settings runs in ShellHost.exe.
Tested on build 26200.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- height: 1300
  $name: Sub-page height
  $description: Height of the Quick Settings box in effective pixels while a sub-page is open, capped at the screen height minus 40
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <optional>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Media.h>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;

double g_height = 1300;

// How far up the tree the page, PageWindow and ControlCenterRegion are looked for.
constexpr int kMaxAncestorDepth = 16;

// The tracking code from here to RestoreAll runs on the Quick Settings UI thread.

struct PageEntry {
    winrt::weak_ref<wux::FrameworkElement> page;
    winrt::weak_ref<wux::FrameworkElement> pageWindow;
    wux::FrameworkElement::Loaded_revoker loadedRevoker;
    wux::FrameworkElement::Unloaded_revoker unloadedRevoker;
};

// Elements of a newly built page, waiting to be loaded so the page can be found
// from them.
struct PendingElement {
    winrt::weak_ref<wux::FrameworkElement> element;
    wux::FrameworkElement::Loaded_revoker loadedRevoker;
};

// Layers between a page and the region that got a MinHeight from us, with the
// value they had before.
struct BumpedElement {
    winrt::weak_ref<wux::FrameworkElement> element;
    wf::IInspectable originalLocalValue;
};

winrt::weak_ref<wux::FrameworkElement> g_region;
int64_t g_regionHeightToken = 0;
double g_lastSystemHeight = NAN;
bool g_overriding = false;
bool g_writing = false;

// No destructors at process exit: they would release XAML objects off the UI
// thread. RestoreAll releases them on the UI thread instead.
[[clang::no_destroy]] std::optional<std::vector<PageEntry>> g_pages{std::in_place};
[[clang::no_destroy]] std::optional<std::vector<PendingElement>> g_pending{std::in_place};
[[clang::no_destroy]] std::optional<std::vector<BumpedElement>> g_bumped{std::in_place};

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
    // Collect first, so a changed tree where the region isn't above the page
    // leaves everything untouched.
    std::vector<wux::FrameworkElement> chain;
    bool reachedRegion = false;
    wux::DependencyObject current = page;
    // The page itself plus the same ancestor depth FindAncestor checks.
    for (int i = 0; current && i <= kMaxAncestorDepth; i++) {
        if (auto fe = current.try_as<wux::FrameworkElement>()) {
            if (fe == region) {
                reachedRegion = true;
                break;
            }
            chain.push_back(fe);
        }
        current = wux::Media::VisualTreeHelper::GetParent(current);
    }
    if (!reachedRegion) {
        return;
    }

    double minHeight = target - 2;
    for (auto& fe : chain) {
        bool known = std::any_of(g_bumped->begin(), g_bumped->end(), [&](BumpedElement const& bumped) {
            return bumped.element.get() == fe;
        });
        if (!known) {
            g_bumped->push_back({winrt::make_weak(fe),
                                 fe.ReadLocalValue(wux::FrameworkElement::MinHeightProperty())});
        }
        if (fe.MinHeight() != minHeight) {
            fe.MinHeight(minHeight);
        }
    }
}

void UnbumpAncestors() {
    for (auto& bumped : *g_bumped) {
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
    g_bumped->clear();
}

wux::FrameworkElement FindAncestor(wux::DependencyObject element, bool (*match)(wux::FrameworkElement const&)) {
    for (int i = 0; element && i < kMaxAncestorDepth; i++) {
        element = wux::Media::VisualTreeHelper::GetParent(element);
        if (auto fe = element.try_as<wux::FrameworkElement>()) {
            if (match(fe)) {
                return fe;
            }
        }
    }
    return nullptr;
}

bool IsAnyPageActive() {
    for (auto& entry : *g_pages) {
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

void EnforceUnsafe() {
    auto region = g_region.get();
    if (!region || !g_pages) {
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
        for (auto& entry : *g_pages) {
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

// Runs from XAML event handlers and window hooks, where an escaping exception
// would crash ShellHost.
void Enforce() {
    try {
        EnforceUnsafe();
    } catch (...) {
        Wh_Log(L"Enforce error %08X", winrt::to_hresult());
    }
}

void PruneDeadPages() {
    std::erase_if(*g_pages, [](PageEntry const& entry) {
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
            try {
                auto region = sender.as<wux::FrameworkElement>();
                // A write by the system: remember it for restoring later.
                if (region.Height() != TargetHeight(region)) {
                    g_lastSystemHeight = region.Height();
                    g_overriding = false;
                }
            } catch (...) {
                Wh_Log(L"Height callback error %08X", winrt::to_hresult());
            }
            Enforce();
        });
}

void TrackPage(wux::FrameworkElement const& page) {
    PruneDeadPages();
    for (auto& entry : *g_pages) {
        if (entry.page.get() == page) {
            return;
        }
    }

    auto region = FindAncestor(page, [](wux::FrameworkElement const& fe) {
        return fe.Name() == L"ControlCenterRegion";
    });
    if (!region) {
        return;
    }
    TrackRegion(region);

    Wh_Log(L"Tracking FullScreenPage");
    PageEntry entry;
    entry.page = winrt::make_weak(page);
    if (auto pageWindow = FindAncestor(page, [](wux::FrameworkElement const& fe) {
            return fe.Name() == L"PageWindow";
        })) {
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
    g_pages->push_back(std::move(entry));
    Enforce();
}

bool IsFullScreenPage(wux::FrameworkElement const& fe) {
    return winrt::get_class_name(fe) == L"ControlCenter.FullScreenPage";
}

void OnPendingLoaded(wux::FrameworkElement const& element) {
    std::erase_if(*g_pending, [&](PendingElement const& pending) {
        auto fe = pending.element.get();
        return !fe || fe == element;
    });

    auto page = IsFullScreenPage(element) ? element : FindAncestor(element, IsFullScreenPage);
    if (page) {
        TrackPage(page);
    }
}

void WatchForLoad(wux::FrameworkElement const& element) {
    std::erase_if(*g_pending, [](PendingElement const& pending) {
        return !pending.element.get();
    });
    PendingElement pending;
    pending.element = winrt::make_weak(element);
    pending.loadedRevoker = element.Loaded(
        winrt::auto_revoke,
        [](wf::IInspectable const& sender, wux::RoutedEventArgs const&) {
            try {
                OnPendingLoaded(sender.as<wux::FrameworkElement>());
            } catch (...) {
                Wh_Log(L"Page lookup error %08X", winrt::to_hresult());
            }
        });
    g_pending->push_back(std::move(pending));
}

// The page whose Connect calls are arriving. Connect runs once per named
// element, back to back, so all calls after the first are a pointer compare.
void* g_connectingSelf = nullptr;
[[clang::no_destroy]] winrt::weak_ref<wux::FrameworkElement> g_connectingPage;

// Called for each named element while a FullScreenPage builds its content. The
// page isn't in the tree yet, so wait for it to load.
void OnPageElementConnected(void* self, void* target) {
    if (!g_pending) {
        return;
    }
    // The weak ref check stops a new page at a reused address being skipped.
    if (self && self == g_connectingSelf && g_connectingPage.get()) {
        return;
    }

    // self is the page's IComponentConnector, so the page itself can be watched.
    wux::FrameworkElement page{nullptr};
    if (self && SUCCEEDED(static_cast<::IUnknown*>(self)->QueryInterface(
                    winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(page))) &&
        page) {
        g_connectingSelf = self;
        g_connectingPage = winrt::make_weak(page);
        WatchForLoad(page);
        return;
    }

    // Fallback: watch each connected element and find the page above it.
    g_connectingSelf = nullptr;
    wux::FrameworkElement element{nullptr};
    if (!target ||
        FAILED(static_cast<::IUnknown*>(target)->QueryInterface(
            winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(element))) ||
        !element) {
        return;
    }
    WatchForLoad(element);
}

void RestoreAll() {
    if (!g_pages) {
        return;
    }
    g_pages.reset();
    g_pending.reset();
    g_connectingPage = nullptr;
    try {
        UnbumpAncestors();
    } catch (...) {
        Wh_Log(L"Restore error %08X", winrt::to_hresult());
    }
    g_bumped.reset();

    try {
        if (auto region = g_region.get()) {
            region.UnregisterPropertyChangedCallback(
                wux::FrameworkElement::HeightProperty(), g_regionHeightToken);
            if (g_overriding) {
                WriteRegionHeight(region, g_lastSystemHeight);
            }
        }
    } catch (...) {
        Wh_Log(L"Restore error %08X", winrt::to_hresult());
    }
    g_region = nullptr;
    g_regionHeightToken = 0;
    g_overriding = false;
    g_lastSystemHeight = NAN;
}

// ControlCenter.dll hooks. Uses the COM produce<> entry point, not the
// partially constructed implementation object.

using PageConnect_t = int(WINAPI*)(void* self, int connectionId, void* target);
PageConnect_t PageConnect_Original;
int WINAPI PageConnect_Hook(void* self, int connectionId, void* target) {
    int result = PageConnect_Original(self, connectionId, target);
    try {
        OnPageElementConnected(self, target);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
    return result;
}

std::atomic<bool> g_controlCenterHooked;

bool HookControlCenter(HMODULE controlCenter) {
    if (g_controlCenterHooked.exchange(true)) {
        return true;
    }
    WindhawkUtils::SYMBOL_HOOK controlCenterDllHooks[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::FullScreenPage,struct winrt::Windows::UI::Xaml::Markup::IComponentConnector>::Connect(int,void *))"},
         &PageConnect_Original,
         PageConnect_Hook},
    };
    bool ok = WindhawkUtils::HookSymbols(controlCenter, controlCenterDllHooks, ARRAYSIZE(controlCenterDllHooks));
    Wh_Log(L"ControlCenter.dll hooks %s", ok ? L"set" : L"failed");
    return ok;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_controlCenterHooked &&
        !(dwFlags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                     LOAD_LIBRARY_AS_IMAGE_RESOURCE)) &&
        module == GetModuleHandle(L"ControlCenter.dll")) {
        if (HookControlCenter(module)) {
            Wh_ApplyHookOperations();
        }
    }
    return module;
}

// Init / uninit plumbing, RunFromWindowThread adapted from m417z's mods.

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

    HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
    auto loadLibraryExW = kernelBase ? (LoadLibraryExW_t)GetProcAddress(kernelBase, "LoadLibraryExW") : nullptr;
    if (!loadLibraryExW ||
        !WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook, &LoadLibraryExW_Original)) {
        Wh_Log(L"LoadLibraryExW hook failed");
        return FALSE;
    }

    if (HMODULE controlCenter = GetModuleHandle(L"ControlCenter.dll")) {
        HookControlCenter(controlCenter);
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    // ControlCenter.dll may have loaded between Wh_ModInit and the hooks going live.
    if (!g_controlCenterHooked) {
        if (HMODULE controlCenter = GetModuleHandle(L"ControlCenter.dll")) {
            if (HookControlCenter(controlCenter)) {
                Wh_ApplyHookOperations();
            }
        }
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    for (HWND hWnd : GetControlCenterWindows()) {
        RunFromWindowThread(hWnd, [](PVOID) { RestoreAll(); }, nullptr);
    }
}

void Wh_ModSettingsChanged() {
    auto hWnds = GetControlCenterWindows();
    if (hWnds.empty()) {
        LoadSettings();
        return;
    }
    for (HWND hWnd : hWnds) {
        RunFromWindowThread(
            hWnd,
            [](PVOID) {
                LoadSettings();
                Enforce();
            },
            nullptr);
    }
}
