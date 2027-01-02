// ==WindhawkMod==
// @id              store-app-file-location
// @name            Open File Location for Store Apps
// @description     Adds "Open file location" to Microsoft Store (packaged) apps in Windows 11 search
// @version         1.0
// @author          xsiadron
// @github          https://github.com/xsiadron
// @include         SearchHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Open File Location for Store Apps

Windows search offers "Open file location" only for apps that have a Start menu
shortcut. Microsoft Store (packaged) apps have none, so the option is missing.

This mod adds it to the right-click menu and to the details pane. It opens the
app's install folder in File Explorer.

The search panel is a web page, and Microsoft can change it at any time. If the
option disappears after a Windows update, the mod needs an update too.

The way the mod reaches the search page is based on the [Windows 11 Start Menu
Styler](https://windhawk.net/mods/windows-11-start-menu-styler) mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- label: ""
  $name: Menu item text
  $description: Leave empty to use the default text
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>

#include <inspectable.h>

#undef GetCurrentTime

#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

#include <array>
#include <cstdio>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
using winrt::Windows::ApplicationModel::Core::CoreApplication;
using winrt::Windows::UI::Core::CoreDispatcher;
using winrt::Windows::UI::Core::CoreDispatcherPriority;

////////////////////////////////////////////////////////////////////////////////
// WebView2 control used by SearchHost (see WebView2Standalone.winmd).

constexpr winrt::guid IID_IWebView2{
    0x59C47E46,
    0xCC96,
    0x525F,
    {0xA1, 0x7C, 0x2C, 0x21, 0x3F, 0x98, 0x84, 0x47}};

// clang-format off
struct IWebView2Abi : ::IInspectable {
    virtual HRESULT __stdcall get_CoreWebView2(void**) = 0;
    virtual HRESULT __stdcall get_CoreWebView2Controller(void**) = 0;
    virtual HRESULT __stdcall EnsureCoreWebView2Async(void**) = 0;
    virtual HRESULT __stdcall ExecuteScriptAsync(void* script, void** operation) = 0;
    virtual HRESULT __stdcall get_Source(void**) = 0;
    virtual HRESULT __stdcall put_Source(void*) = 0;
    virtual HRESULT __stdcall get_CanGoForward(bool*) = 0;
    virtual HRESULT __stdcall put_CanGoForward(bool) = 0;
    virtual HRESULT __stdcall get_CanGoBack(bool*) = 0;
    virtual HRESULT __stdcall put_CanGoBack(bool) = 0;
    virtual HRESULT __stdcall Reload() = 0;
    virtual HRESULT __stdcall GoForward() = 0;
    virtual HRESULT __stdcall GoBack() = 0;
    virtual HRESULT __stdcall NavigateToString(void*) = 0;
    virtual HRESULT __stdcall Close() = 0;
    virtual HRESULT __stdcall add_NavigationCompleted(void* handler, winrt::event_token* token) = 0;
    virtual HRESULT __stdcall remove_NavigationCompleted(winrt::event_token token) = 0;
};
// clang-format on

////////////////////////////////////////////////////////////////////////////////
// Script that runs in the search page.

// WSB.extendVerbs(verbs, suggestion, ...) builds both the right-click menu and
// the actions of the details pane.
constexpr WCHAR kApplyScript[] = LR"JS(
(() => {
    const KEY = "__windhawkStoreAppLocation";
    const state = window[KEY] || (window[KEY] = {});
    state.folders = %FOLDERS%;
    state.label = %LABEL%;
    if (state.installed || state.timer) {
        return;
    }

    const withLocation = (verbs, suggestion) => {
        const item = suggestion && suggestion.deviceItem;
        const match = /^([^!\\]+)![^!\\]+$/.exec((item && item.id) || "");
        const folder = match && state.folders[match[1].toLowerCase()];
        if (!folder || !Array.isArray(verbs)) {
            return verbs;
        }

        const names = verbs.map(v => String((v && v.verb) || "").toLowerCase());
        if (names.includes("openfilelocation")) {
            return verbs;
        }

        const after = Math.max(...["open", "s_open", "runas", "runasuser"]
            .map(name => names.lastIndexOf(name)));
        const result = verbs.slice();
        result.splice(after + 1, 0, {
            verb: "OpenFileLocation",
            displayName: state.label,
            icon: {type: 2, content: "&#xE838"},
            executeSync: () =>
                SearchAppWrapper.CortanaApp.launcher.startLaunchFolder(folder),
        });
        return result;
    };

    const install = () => {
        if (typeof WSB === "undefined" ||
            typeof WSB.extendVerbs !== "function") {
            return false;
        }

        const original = WSB.extendVerbs;
        const hook = function(verbs, suggestion, ...rest) {
            try {
                verbs = withLocation(verbs, suggestion);
            } catch (e) {
                console.error(e);
            }
            return original.call(this, verbs, suggestion, ...rest);
        };
        WSB.extendVerbs = hook;
        state.installed = true;
        state.uninstall = () => {
            state.folders = {};
            if (WSB.extendVerbs === hook) {
                WSB.extendVerbs = original;
                state.installed = false;
            }
        };
        return true;
    };

    if (!install()) {
        let attempts = 0;
        state.timer = setInterval(() => {
            if (install() || ++attempts >= 60) {
                clearInterval(state.timer);
                state.timer = 0;
            }
        }, 500);
    }
})();
)JS";

constexpr WCHAR kRemoveScript[] = LR"JS(
(() => {
    const state = window.__windhawkStoreAppLocation;
    if (state) {
        clearInterval(state.timer);
        state.timer = 0;
        state.uninstall && state.uninstall();
    }
})();
)JS";

////////////////////////////////////////////////////////////////////////////////
// Install folders of packaged apps.

constexpr WCHAR kPackagesKey[] =
    L"Software\\Classes\\Local Settings\\Software\\Microsoft\\Windows\\"
    L"CurrentVersion\\AppModel\\Repository\\Packages";

struct PackageFolder {
    std::array<unsigned, 4> version{};
    std::wstring path;
};

std::wstring ToLower(std::wstring text) {
    CharLowerBuffW(text.data(), (DWORD)text.size());
    return text;
}

// Name_Version_Architecture_ResourceId_PublisherId
bool ParsePackageFullName(const std::wstring& fullName,
                          std::wstring* family,
                          std::array<unsigned, 4>* version) {
    std::vector<std::wstring> parts(1);
    for (WCHAR c : fullName) {
        if (c == L'_') {
            parts.emplace_back();
        } else {
            parts.back() += c;
        }
    }

    // Bundles ("~") and resource packages ("split.*") contain no app.
    if (parts.size() != 5 || parts[3] == L"~" ||
        parts[3].starts_with(L"split.")) {
        return false;
    }

    auto& v = *version;
    if (swscanf(parts[1].c_str(), L"%u.%u.%u.%u", &v[0], &v[1], &v[2],
                &v[3]) != 4) {
        return false;
    }

    *family = ToLower(parts[0] + L"_" + parts[4]);
    return true;
}

// Maps a lowercase package family name to its install folder.
std::map<std::wstring, PackageFolder> GetPackageFolders(HKEY packagesKey) {
    std::map<std::wstring, PackageFolder> folders;

    for (DWORD i = 0;; i++) {
        WCHAR fullName[256];
        DWORD fullNameLength = ARRAYSIZE(fullName);
        LSTATUS error = RegEnumKeyExW(packagesKey, i, fullName, &fullNameLength,
                                      nullptr, nullptr, nullptr, nullptr);
        if (error == ERROR_NO_MORE_ITEMS) {
            break;
        }

        std::wstring family;
        PackageFolder package;
        if (error != ERROR_SUCCESS ||
            !ParsePackageFullName(fullName, &family, &package.version)) {
            continue;
        }

        WCHAR path[1024];
        DWORD pathSize = sizeof(path);
        if (RegGetValueW(packagesKey, fullName, L"PackageRootFolder",
                         RRF_RT_REG_SZ, nullptr, path,
                         &pathSize) != ERROR_SUCCESS ||
            !*path) {
            continue;
        }
        package.path = path;

        // The previous version can stay registered during an update.
        auto& current = folders[family];
        if (current.path.empty() || current.version < package.version) {
            current = std::move(package);
        }
    }

    return folders;
}

std::wstring ToJsString(std::wstring_view text) {
    std::wstring result = L"\"";
    for (WCHAR c : text) {
        if (c < 0x20 || c == L'"' || c == L'\\' || c == L'<' || c > 0x7E) {
            WCHAR escaped[8];
            swprintf_s(escaped, L"\\u%04X", c);
            result += escaped;
        } else {
            result += c;
        }
    }
    return result + L'"';
}

std::wstring GetLabel() {
    std::wstring label = WindhawkUtils::StringSetting::make(L"label").get();
    if (label.empty()) {
        label = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH
                    ? L"Otw\u00F3rz lokalizacj\u0119 pliku"
                    : L"Open file location";
    }
    return label;
}

std::wstring BuildApplyScript(
    const std::map<std::wstring, PackageFolder>& folders) {
    std::wstring json = L"{";
    for (const auto& [family, package] : folders) {
        if (json.size() > 1) {
            json += L',';
        }
        json += ToJsString(family) + L':' + ToJsString(package.path);
    }
    json += L'}';

    std::wstring script = kApplyScript;
    auto replace = [&script](std::wstring_view token,
                             const std::wstring& value) {
        script.replace(script.find(token), token.size(), value);
    };
    // The label goes first, the folder list is not scanned for tokens.
    replace(L"%LABEL%", ToJsString(GetLabel()));
    replace(L"%FOLDERS%", json);
    return script;
}

////////////////////////////////////////////////////////////////////////////////
// Injection into the search page. Runs on the UI thread of each view.

struct TrackedWebView {
    winrt::weak_ref<wux::DependencyObject> element;
    winrt::event_token navigationCompletedToken;
    DWORD threadId;
};

std::mutex g_mutex;
std::wstring g_applyScript;                   // Guarded by g_mutex.
std::vector<TrackedWebView> g_trackedWebViews;  // Guarded by g_mutex.

HANDLE g_stopEvent;
HANDLE g_settingsEvent;

// Not destroyed at process exit: Wh_ModUninit doesn't run then, and destroying
// a joinable thread terminates the process.
[[clang::no_destroy]] std::optional<std::thread> g_worker;

winrt::com_ptr<IWebView2Abi> GetWebView(const wux::DependencyObject& element) {
    winrt::com_ptr<IWebView2Abi> webView;
    winrt::check_hresult(static_cast<::IUnknown*>(winrt::get_abi(element))
                             ->QueryInterface(reinterpret_cast<const GUID&>(
                                                  IID_IWebView2),
                                              webView.put_void()));
    return webView;
}

bool IsSearchPage(IWebView2Abi* webView) {
    wf::Uri source{nullptr};
    winrt::check_hresult(webView->get_Source(winrt::put_abi(source)));
    if (!source) {
        return false;
    }

    std::wstring uri{source.AbsoluteCanonicalUri()};
    return uri.starts_with(L"https://www.bing.com/WS/Init") ||
           // Used when web results are turned off.
           uri.starts_with(L"https://searchapp.bundleassets.example/");
}

void RunScript(IWebView2Abi* webView, std::wstring_view script) {
    if (!IsSearchPage(webView)) {
        return;
    }

    winrt::hstring text{script};
    wf::IInspectable operation;
    winrt::check_hresult(webView->ExecuteScriptAsync(winrt::get_abi(text),
                                                     winrt::put_abi(operation)));
}

void RunApplyScript(IWebView2Abi* webView) {
    std::wstring script;
    {
        std::lock_guard lock(g_mutex);
        script = g_applyScript;
    }
    RunScript(webView, script);
}

void FindWebViews(const wux::DependencyObject& element,
                  std::vector<wux::DependencyObject>& found) {
    if (winrt::get_class_name(element) ==
        L"WebView2Standalone.Controls.WebView2") {
        found.push_back(element);
        return;
    }

    using wux::Media::VisualTreeHelper;
    int count = VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        FindWebViews(VisualTreeHelper::GetChild(element, i), found);
    }
}

void ApplyOnUiThread(bool refresh) {
    auto window = wux::Window::Current();
    auto content = window ? window.Content() : nullptr;
    if (!content) {
        return;
    }

    std::vector<wux::DependencyObject> elements;
    FindWebViews(content, elements);

    for (const auto& element : elements) {
        bool tracked = false;
        {
            std::lock_guard lock(g_mutex);
            std::erase_if(g_trackedWebViews, [](const TrackedWebView& item) {
                return item.threadId == GetCurrentThreadId() &&
                       !item.element.get();
            });
            for (const auto& item : g_trackedWebViews) {
                if (item.threadId == GetCurrentThreadId() &&
                    item.element.get() == element) {
                    tracked = true;
                    break;
                }
            }
        }

        auto webView = GetWebView(element);
        if (!tracked) {
            // The page reloads from time to time and loses the script.
            wf::TypedEventHandler<wf::IInspectable, wf::IInspectable> handler =
                [](const wf::IInspectable& sender, const wf::IInspectable&) {
                    try {
                        RunApplyScript(
                            GetWebView(sender.as<wux::DependencyObject>())
                                .get());
                    } catch (...) {
                        Wh_Log(L"Navigation: %08X", winrt::to_hresult());
                    }
                };
            winrt::event_token token;
            winrt::check_hresult(webView->add_NavigationCompleted(
                winrt::get_abi(handler), &token));

            std::lock_guard lock(g_mutex);
            g_trackedWebViews.push_back(
                {winrt::make_weak(element), token, GetCurrentThreadId()});
            Wh_Log(L"Search page found");
        }

        if (!tracked || refresh) {
            RunApplyScript(webView.get());
        }
    }
}

void RemoveOnUiThread() {
    std::vector<TrackedWebView> items;
    {
        std::lock_guard lock(g_mutex);
        std::erase_if(g_trackedWebViews, [&items](const TrackedWebView& item) {
            if (item.threadId != GetCurrentThreadId()) {
                return false;
            }
            items.push_back(item);
            return true;
        });
    }

    for (const auto& item : items) {
        try {
            if (auto element = item.element.get()) {
                auto webView = GetWebView(element);
                webView->remove_NavigationCompleted(
                    item.navigationCompletedToken);
                RunScript(webView.get(), kRemoveScript);
            }
        } catch (...) {
            Wh_Log(L"Remove: %08X", winrt::to_hresult());
        }
    }
}

// Runs the function on every view and waits until all of them are done. There is
// no timeout: a callback that is still queued points to this module, so the mod
// can't be unloaded before it runs.
template <typename F>
void RunOnAllViews(F function) {
    std::vector<CoreDispatcher> dispatchers;
    try {
        for (const auto& view : CoreApplication::Views()) {
            if (auto dispatcher = view.Dispatcher()) {
                dispatchers.push_back(dispatcher);
            }
        }
    } catch (...) {
        // The app hasn't created its views yet.
        return;
    }

    for (const auto& dispatcher : dispatchers) {
        try {
            dispatcher
                .RunAsync(CoreDispatcherPriority::Normal,
                          [function] {
                              try {
                                  function();
                              } catch (...) {
                                  Wh_Log(L"UI thread: %08X",
                                         winrt::to_hresult());
                              }
                          })
                .get();
        } catch (...) {
            Wh_Log(L"Dispatcher: %08X", winrt::to_hresult());
        }
    }
}

void WorkerThread() {
    winrt::init_apartment();

    HKEY packagesKey = nullptr;
    LSTATUS error = RegOpenKeyExW(HKEY_CURRENT_USER, kPackagesKey, 0, KEY_READ,
                                  &packagesKey);
    if (error != ERROR_SUCCESS) {
        Wh_Log(L"Can't read the package list: %d", error);
        winrt::uninit_apartment();
        return;
    }

    HANDLE packagesEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!packagesEvent) {
        Wh_Log(L"Can't create an event: %u", GetLastError());
        RegCloseKey(packagesKey);
        winrt::uninit_apartment();
        return;
    }

    auto watchPackages = [&] {
        LSTATUS error = RegNotifyChangeKeyValue(
            packagesKey, TRUE,
            REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET |
                REG_NOTIFY_THREAD_AGNOSTIC,
            packagesEvent, TRUE);
        if (error != ERROR_SUCCESS) {
            Wh_Log(L"Can't watch the package list: %d", error);
        }
    };

    // Returns whether the script changed. Watching starts before reading so
    // that no change is missed. Doesn't throw, so that the removal below always
    // runs.
    auto updateScript = [&] {
        try {
            watchPackages();
            auto folders = GetPackageFolders(packagesKey);
            auto script = BuildApplyScript(folders);
            std::lock_guard lock(g_mutex);
            if (script == g_applyScript) {
                return false;
            }
            Wh_Log(L"%d packages", (int)folders.size());
            g_applyScript = std::move(script);
            return true;
        } catch (...) {
            Wh_Log(L"Update: %08X", winrt::to_hresult());
            return false;
        }
    };

    updateScript();
    bool refresh = false;
    bool stopped = false;

    while (!stopped) {
        RunOnAllViews([refresh] { ApplyOnUiThread(refresh); });
        refresh = false;

        // The page can be created late or recreated, so look for it regularly.
        // The process is suspended while search is closed.
        HANDLE events[] = {g_stopEvent, packagesEvent, g_settingsEvent};
        switch (WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE, 3000)) {
            case WAIT_OBJECT_0:
                stopped = true;
                break;
            case WAIT_OBJECT_0 + 1:
                // An installation makes many changes, wait until it settles.
                stopped = WaitForSingleObject(g_stopEvent, 2000) == WAIT_OBJECT_0;
                [[fallthrough]];
            case WAIT_OBJECT_0 + 2:
                refresh = !stopped && updateScript();
                break;
            case WAIT_FAILED:
                Wh_Log(L"Wait: %u", GetLastError());
                stopped = true;
                break;
        }
    }

    RunOnAllViews([] { RemoveOnUiThread(); });

    RegCloseKey(packagesKey);
    CloseHandle(packagesEvent);
    winrt::uninit_apartment();
}

BOOL Wh_ModInit() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_settingsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    return g_stopEvent && g_settingsEvent;
}

void Wh_ModAfterInit() {
    g_worker.emplace([] {
        try {
            WorkerThread();
        } catch (...) {
            Wh_Log(L"Worker: %08X", winrt::to_hresult());
        }
    });
}

void Wh_ModSettingsChanged() {
    SetEvent(g_settingsEvent);
}

void Wh_ModUninit() {
    SetEvent(g_stopEvent);
    if (g_worker) {
        g_worker->join();
        g_worker.reset();
    }
    CloseHandle(g_stopEvent);
    CloseHandle(g_settingsEvent);
}
