// ==WindhawkMod==
// @id              custom-app-icons
// @name            Custom App Icons
// @description     Give any app, including Microsoft Store apps, your own icon on the taskbar and in the Start menu
// @version         1.0
// @author          frankinyu_SKETCH
// @github          https://github.com/franKinyuSKETCH
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lole32 -loleaut32 -lruntimeobject -lshlwapi -lshell32 -luuid -lwindowscodecs
// @license         GPL-3.0-only
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.

// ==WindhawkModReadme==
/*
# Custom App Icons

Replace the icon of any app with your own `.png` or `.ico` file, on the
taskbar and in the Start menu. It is made for Microsoft Store apps, whose icons
can't be changed with a shortcut, but it works for regular desktop apps too.

## How to use

1. Open the mod's **Settings** tab.
2. Under **Custom icons**, click **Add new item** for each app.
3. In **App name**, type the app's name exactly as it appears in the Start
   menu, for example `WhatsApp`. Capitalization doesn't matter.
4. In **Icon file**, paste the full path of a `.png` or `.ico` file, for
   example `C:\Icons\whatsapp.png`. Quotes around the path are fine, so you
   can use **Copy as path** in File Explorer.
5. Save. The taskbar refreshes on its own; the Start menu updates the next
   time it opens.

Square images look best. A large image (256×256) is scaled down nicely; for an
`.ico` file, the mod picks the frame closest to the size it needs.

## Identifying the app

The mod looks the name up in the list of installed apps (the same list as
`shell:AppsFolder`) to find the app's ID, and uses that ID on the taskbar. If
two apps share a name, or the name isn't found, you can type the app's
**AppUserModelID** instead, for example
`5319275A.WhatsAppDesktop_cv1g1gvanyjgm!App`. To list them, run this in
PowerShell:

```
Get-StartApps
```

## Limitations

* The window's title bar isn't changed: Store apps draw their own title bar.
* The Start menu is matched by the name shown on its items, so an app whose
  name in the Start menu differs from the one you typed won't change there.
* The Start menu runs in a restricted AppContainer process. The mod
  automatically mirrors configured icons into the Start menu's temporary cache
  so icons in any folder or drive work without manual permission changes. If
  direct access still fails and mirroring is unavailable, put the icon in a
  folder such as `C:\Icons` and run
  `icacls C:\Icons /grant *S-1-15-2-1:(OI)(CI)RX`.
* Thumbnail previews and some secondary places may still show the original
  icon.

## Troubleshooting

Enable logging in the mod's **Advanced** tab. The log lists the apps the mod
couldn't find (with similar names it did find), and every Start menu item it
inspected, which helps report problems.

## Implementation notes

The Start menu `VisualTreeWatcher` implementation is based on the
[ExplorerTAP](https://github.com/TranslucentTB/TranslucentTB/tree/develop/ExplorerTAP)
code from the **TranslucentTB** project.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- icons:
  - - app: ""
      $name: App name
      $description: >-
        As shown in the Start menu, e.g. WhatsApp. An AppUserModelID also works.
    - icon: ""
      $name: Icon file
      $description: Full path to a .png or .ico file, e.g. C:\Icons\whatsapp.png
  $name: Custom icons
  $description: Click "Add new item" to give another app a custom icon
- taskbar: true
  $name: Change taskbar icons
- startMenu: true
  $name: Change Start menu icons
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <ocidl.h>
#include <propsys.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <wincodec.h>
#include <xamlom.h>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = wux::Controls;
namespace wuxma = wux::Media::Animation;
using IRandomAccessStream = winrt::Windows::Storage::Streams::IRandomAccessStream;

enum class Target {
    Explorer,
    StartMenu,
};

Target g_target;
std::atomic<bool> g_unloading;

////////////////////////////////////////////////////////////////////////////////
// String helpers

bool EqualsI(std::wstring_view a, std::wstring_view b) {
    return CompareStringOrdinal(a.data(), static_cast<int>(a.size()), b.data(),
                                static_cast<int>(b.size()),
                                TRUE) == CSTR_EQUAL;
}

bool StartsWithI(std::wstring_view s, std::wstring_view prefix) {
    return s.size() >= prefix.size() && EqualsI(s.substr(0, prefix.size()), prefix);
}

bool EndsWithI(std::wstring_view s, std::wstring_view suffix) {
    return s.size() >= suffix.size() &&
           EqualsI(s.substr(s.size() - suffix.size()), suffix);
}

bool ContainsI(std::wstring_view haystack, std::wstring_view needle) {
    if (needle.empty() || needle.size() > haystack.size()) {
        return needle.empty();
    }
    for (size_t i = 0; i + needle.size() <= haystack.size(); i++) {
        if (EqualsI(haystack.substr(i, needle.size()), needle)) {
            return true;
        }
    }
    return false;
}

// Whitespace, and the quotes that "Copy as path" puts around a path.
std::wstring Trim(std::wstring_view s) {
    auto isJunk = [](wchar_t c) {
        return c == L' ' || c == L'\t' || c == L'\r' || c == L'\n' || c == L'"';
    };
    while (!s.empty() && isJunk(s.front())) {
        s.remove_prefix(1);
    }
    while (!s.empty() && isJunk(s.back())) {
        s.remove_suffix(1);
    }
    return std::wstring(s);
}

std::wstring ExpandPath(const std::wstring& path) {
    if (path.find(L'%') == std::wstring::npos) {
        return path;
    }
    DWORD size = ExpandEnvironmentStrings(path.c_str(), nullptr, 0);
    if (!size) {
        return path;
    }
    std::wstring expanded(size, L'\0');
    size = ExpandEnvironmentStrings(path.c_str(), expanded.data(), size);
    if (!size) {
        return path;
    }
    expanded.resize(size - 1);
    return expanded;
}

////////////////////////////////////////////////////////////////////////////////
// Settings

struct IconRule {
    // As typed in the settings.
    std::wstring app;
    std::wstring iconPath;
    // Filled in once the app is found among the installed apps.
    std::wstring appId;
    std::wstring displayName;
};

struct Settings {
    std::vector<IconRule> rules;
    bool taskbar = true;
    bool startMenu = true;
};

std::mutex g_settingsMutex;
[[clang::no_destroy]] std::shared_ptr<const Settings> g_settings =
    std::make_shared<Settings>();

std::shared_ptr<const Settings> GetSettings() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

void PublishSettings(std::shared_ptr<const Settings> settings) {
    std::lock_guard lock(g_settingsMutex);
    g_settings = std::move(settings);
}

// An AppUserModelID of a packaged app ("Family!App") or of a desktop app
// identified by its path ("{KnownFolderGuid}\app.exe").
bool LooksLikeAppId(std::wstring_view s) {
    return s.find(L'!') != std::wstring_view::npos ||
           s.find(L'\\') != std::wstring_view::npos;
}

std::shared_ptr<Settings> ReadSettings() {
    auto settings = std::make_shared<Settings>();
    settings->taskbar = Wh_GetIntSetting(L"taskbar");
    settings->startMenu = Wh_GetIntSetting(L"startMenu");

    for (int i = 0;; i++) {
        PCWSTR app = Wh_GetStringSetting(L"icons[%d].app", i);
        PCWSTR icon = Wh_GetStringSetting(L"icons[%d].icon", i);
        bool end = !*app && !*icon;

        IconRule rule;
        rule.app = Trim(app);
        rule.iconPath = ExpandPath(Trim(icon));

        Wh_FreeStringSetting(app);
        Wh_FreeStringSetting(icon);

        if (end) {
            break;
        }

        if (rule.app.empty() || rule.iconPath.empty()) {
            Wh_Log(L"Skipping item %d, its app name or icon file is empty", i);
            continue;
        }

        if (LooksLikeAppId(rule.app)) {
            rule.appId = rule.app;
        }

        settings->rules.push_back(std::move(rule));
    }

    return settings;
}

////////////////////////////////////////////////////////////////////////////////
// Installed apps

struct InstalledApp {
    std::wstring name;
    std::wstring appId;
};

// shell:AppsFolder, the list the Start menu's "All" view shows. Its items'
// parsing names are the apps' AppUserModelIDs.
// {1E87508D-89C2-42F0-8A7E-645A0F50CA58}
constexpr GUID kFolderIdAppsFolder = {
    0x1e87508d, 0x89c2, 0x42f0, {0x8a, 0x7e, 0x64, 0x5a, 0x0f, 0x50, 0xca, 0x58}};
// {94F60519-2850-4924-AA5A-D15E84868039}
constexpr GUID kBhidEnumItems = {
    0x94f60519, 0x2850, 0x4924, {0xaa, 0x5a, 0xd1, 0x5e, 0x84, 0x86, 0x80, 0x39}};

std::vector<InstalledApp> EnumerateInstalledApps() {
    std::vector<InstalledApp> apps;

    winrt::com_ptr<IShellItem> folder;
    HRESULT hr = SHGetKnownFolderItem(kFolderIdAppsFolder, KF_FLAG_DEFAULT,
                                      nullptr, IID_PPV_ARGS(folder.put()));
    if (FAILED(hr)) {
        Wh_Log(L"Can't open the apps folder: %08X", hr);
        return apps;
    }

    winrt::com_ptr<IEnumShellItems> items;
    hr = folder->BindToHandler(nullptr, kBhidEnumItems,
                               IID_PPV_ARGS(items.put()));
    if (FAILED(hr)) {
        Wh_Log(L"Can't list the apps folder: %08X", hr);
        return apps;
    }

    while (!g_unloading) {
        winrt::com_ptr<IShellItem> item;
        if (items->Next(1, item.put(), nullptr) != S_OK) {
            break;
        }

        PWSTR name = nullptr;
        PWSTR appId = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
            SUCCEEDED(
                item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &appId))) {
            apps.push_back({name, appId});
        }
        CoTaskMemFree(name);
        CoTaskMemFree(appId);
    }

    Wh_Log(L"Found %zu installed apps", apps.size());
    return apps;
}

std::wstring GetStartMenuBridgeDir() {
    WCHAR profile[MAX_PATH];
    DWORD len = GetEnvironmentVariableW(L"USERPROFILE", profile, ARRAYSIZE(profile));
    if (!len || len >= ARRAYSIZE(profile)) {
        return {};
    }
    return std::wstring(profile, len) +
           L"\\AppData\\Local\\Packages\\"
           L"Microsoft.Windows.StartMenuExperienceHost_cw5n1h2txyewy\\"
           L"TempState\\CustomAppIcons";
}

std::wstring HashPathForBridge(const std::wstring& path) {
    // 64-bit FNV-1a over ASCII-lowercased characters.
    uint64_t hash = 14695981039346656037ull;
    for (wchar_t c : path) {
        wchar_t lc = (c >= L'A' && c <= L'Z') ? static_cast<wchar_t>(c - L'A' + L'a') : c;
        hash ^= static_cast<uint64_t>(lc);
        hash *= 1099511628211ull;
    }
    static constexpr wchar_t kHex[] = L"0123456789abcdef";
    std::wstring out(16, L'0');
    for (int i = 15; i >= 0; i--) {
        out[i] = kHex[hash & 0xf];
        hash >>= 4;
    }
    return out;
}

std::wstring GetStartMenuBridgeIconPath(const std::wstring& iconPath) {
    std::wstring dir = GetStartMenuBridgeDir();
    if (dir.empty()) {
        return {};
    }
    PCWSTR ext = EndsWithI(iconPath, L".ico") ? L".ico" : L".png";
    return dir + L"\\" + HashPathForBridge(iconPath) + ext;
}

std::wstring GetStartMenuBridgeRulesPath() {
    std::wstring dir = GetStartMenuBridgeDir();
    if (dir.empty()) {
        return {};
    }
    return dir + L"\\rules.tsv";
}

bool ReadAllBytes(const std::wstring& path, std::vector<BYTE>& out) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                              nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    LARGE_INTEGER fileSize{};
    bool ok = false;
    if (GetFileSizeEx(file, &fileSize) && fileSize.QuadPart > 0 &&
        fileSize.QuadPart <= 64 * 1024 * 1024) {
        out.resize(static_cast<size_t>(fileSize.QuadPart));
        DWORD read = 0;
        ok = ReadFile(file, out.data(), static_cast<DWORD>(out.size()), &read,
                      nullptr) &&
             read == out.size();
        if (!ok) {
            out.clear();
        }
    }
    CloseHandle(file);
    return ok;
}

bool WriteAllBytes(const std::wstring& path, const void* data, size_t size) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ,
                              nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL,
                              nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD written = 0;
    bool ok = size == 0 ||
              (WriteFile(file, data, static_cast<DWORD>(size), &written, nullptr) &&
               written == size);
    CloseHandle(file);
    return ok;
}

void LoadBridgeRulesInto(Settings& settings) {
    std::wstring rulesPath = GetStartMenuBridgeRulesPath();
    if (rulesPath.empty()) {
        return;
    }
    HANDLE file = CreateFileW(rulesPath.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                              nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return;
    }

    LARGE_INTEGER fileSize{};
    std::wstring content;
    if (GetFileSizeEx(file, &fileSize) && fileSize.QuadPart > 0 &&
        fileSize.QuadPart <= 1024 * 1024 && (fileSize.QuadPart % 2) == 0) {
        content.resize(static_cast<size_t>(fileSize.QuadPart / 2));
        DWORD read = 0;
        if (!ReadFile(file, content.data(), static_cast<DWORD>(fileSize.QuadPart),
                      &read, nullptr) ||
            read != fileSize.QuadPart) {
            content.clear();
        }
    }
    CloseHandle(file);

    if (content.empty()) {
        return;
    }

    size_t pos = 0;
    while (pos < content.size()) {
        size_t end = content.find(L'\n', pos);
        if (end == std::wstring::npos) {
            end = content.size();
        }
        std::wstring_view line(content.data() + pos, end - pos);
        if (!line.empty() && line.back() == L'\r') {
            line.remove_suffix(1);
        }
        pos = end + 1;

        size_t tab1 = line.find(L'\t');
        size_t tab2 = tab1 != std::wstring_view::npos ? line.find(L'\t', tab1 + 1)
                                                      : std::wstring_view::npos;
        if (tab1 == std::wstring_view::npos || tab2 == std::wstring_view::npos) {
            continue;
        }
        std::wstring_view app = line.substr(0, tab1);
        std::wstring_view appId = line.substr(tab1 + 1, tab2 - tab1 - 1);
        std::wstring_view displayName = line.substr(tab2 + 1);

        for (auto& rule : settings.rules) {
            if (EqualsI(rule.app, app) ||
                (!rule.appId.empty() && EqualsI(rule.appId, appId))) {
                if (rule.appId.empty() && !appId.empty()) {
                    rule.appId = appId;
                }
                if (rule.displayName.empty() && !displayName.empty()) {
                    rule.displayName = displayName;
                }
            }
        }
    }
}

void ResolveRules(Settings& settings) {
    bool needed = std::any_of(settings.rules.begin(), settings.rules.end(),
                              [](const IconRule& r) {
                                  return r.appId.empty() || r.displayName.empty();
                              });
    if (!needed) {
        return;
    }

    auto apps = EnumerateInstalledApps();

    for (auto& rule : settings.rules) {
        if (!rule.appId.empty() && !rule.displayName.empty()) {
            continue;
        }

        if (rule.appId.empty()) {
            for (const auto& app : apps) {
                if (EqualsI(app.name, rule.app)) {
                    rule.appId = app.appId;
                    rule.displayName = app.name;
                    break;
                }
            }
        }

        // Match by AppUserModelID (either typed directly or missing displayName).
        if (rule.appId.empty() || rule.displayName.empty()) {
            const std::wstring& targetId =
                rule.appId.empty() ? rule.app : rule.appId;
            for (const auto& app : apps) {
                if (EqualsI(app.appId, targetId)) {
                    rule.appId = app.appId;
                    rule.displayName = app.name;
                    break;
                }
            }
        }

        if (!rule.appId.empty()) {
            Wh_Log(L"'%s' is %s (display name: '%s')", rule.app.c_str(),
                   rule.appId.c_str(), rule.displayName.c_str());
            continue;
        }

        Wh_Log(L"No installed app is named '%s'", rule.app.c_str());
        for (const auto& app : apps) {
            if (ContainsI(app.name, rule.app) || ContainsI(rule.app, app.name)) {
                Wh_Log(L"  Similar: '%s' (%s)", app.name.c_str(),
                       app.appId.c_str());
            }
        }
    }

    // In StartMenuExperienceHost's AppContainer, shell:AppsFolder enumeration
    // may be restricted; pick up mappings saved by explorer.exe.
    if (g_target == Target::StartMenu) {
        LoadBridgeRulesInto(settings);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Images

// {CACAF262-9370-4615-A13B-9F5539DA4C0A}
constexpr GUID kClsidWicImagingFactory = {
    0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
// {1B7CFAF4-713F-473C-BBCD-6137425FAEAF}
constexpr GUID kContainerFormatPng = {
    0x1b7cfaf4, 0x713f, 0x473c, {0xbb, 0xcd, 0x61, 0x37, 0x42, 0x5f, 0xae, 0xaf}};
// {6FDDC324-4E03-4BFE-B185-3D77768DC90F}
constexpr GUID kPixelFormat32bppBGRA = {
    0x6fddc324, 0x4e03, 0x4bfe, {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x0f}};
// {6FDDC324-4E03-4BFE-B185-3D77768DC910}
constexpr GUID kPixelFormat32bppPBGRA = {
    0x6fddc324, 0x4e03, 0x4bfe, {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x10}};

// The largest size rendered when the size isn't dictated by the caller.
constexpr UINT kMaxNativeSize = 256;

winrt::com_ptr<IWICImagingFactory> CreateWicFactory() {
    winrt::com_ptr<IWICImagingFactory> factory;
    HRESULT hr = CoCreateInstance(kClsidWicImagingFactory, nullptr,
                                  CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(factory.put()));
    if (FAILED(hr)) {
        Wh_Log(L"Can't create the WIC factory: %08X", hr);
        return nullptr;
    }
    return factory;
}

// Loaded from shcore.dll at runtime, since not every SDK declares them.
using CreateStreamOverRandomAccessStream_t = HRESULT(WINAPI*)(IUnknown*,
                                                              REFIID,
                                                              void**);
using CreateRandomAccessStreamOverStream_t = HRESULT(WINAPI*)(IStream*,
                                                              UINT,
                                                              REFIID,
                                                              void**);

FARPROC GetShcoreProc(const char* name) {
    static HMODULE shcore =
        LoadLibraryEx(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    return shcore ? GetProcAddress(shcore, name) : nullptr;
}

struct RenderedIcon {
    UINT width = 0;
    UINT height = 0;
    // Premultiplied BGRA, top-down, 4 bytes per pixel (for SoftwareBitmap).
    std::vector<BYTE> pixels;
    // Straight (non-premultiplied) BGRA, top-down, 4 bytes per pixel (for HICON).
    std::vector<BYTE> bgraPixels;
    std::vector<BYTE> png;
};

// Renders an image file at a size whose longer side is `targetSize`, or its own
// size (up to kMaxNativeSize) when `targetSize` is 0. For an icon file with
// several sizes, starts from the smallest frame which is at least as large as
// needed, which is usually the one drawn for that size.
std::shared_ptr<const RenderedIcon> RenderIcon(const std::wstring& path,
                                               UINT targetSize) {
    auto factory = CreateWicFactory();
    if (!factory) {
        return nullptr;
    }

    winrt::com_ptr<IWICBitmapDecoder> decoder;
    HRESULT hr = factory->CreateDecoderFromFilename(
        path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
        decoder.put());
    if (FAILED(hr) && g_target == Target::StartMenu) {
        std::wstring bridgePath = GetStartMenuBridgeIconPath(path);
        if (!bridgePath.empty()) {
            HRESULT bridgeHr = factory->CreateDecoderFromFilename(
                bridgePath.c_str(), nullptr, GENERIC_READ,
                WICDecodeMetadataCacheOnDemand, decoder.put());
            if (SUCCEEDED(bridgeHr)) {
                Wh_Log(L"Loaded bridged icon for '%s' from '%s'", path.c_str(),
                       bridgePath.c_str());
                hr = bridgeHr;
            }
        }
    }
    if (FAILED(hr)) {
        Wh_Log(L"Can't open '%s': %08X%s", path.c_str(), hr,
               hr == E_ACCESSDENIED
                   ? L" (access denied, see the mod's description)"
                   : L"");
        return nullptr;
    }

    UINT frameCount = 0;
    decoder->GetFrameCount(&frameCount);

    winrt::com_ptr<IWICBitmapFrameDecode> best;
    UINT bestSide = 0;
    UINT bestWidth = 0;
    UINT bestHeight = 0;
    UINT wanted = targetSize ? targetSize : kMaxNativeSize;
    for (UINT i = 0; i < frameCount; i++) {
        winrt::com_ptr<IWICBitmapFrameDecode> frame;
        UINT width = 0;
        UINT height = 0;
        if (FAILED(decoder->GetFrame(i, frame.put())) ||
            FAILED(frame->GetSize(&width, &height)) || !width || !height) {
            continue;
        }

        UINT side = std::max(width, height);
        bool better;
        if (!best) {
            better = true;
        } else if (bestSide >= wanted) {
            // Already large enough: a smaller frame is better if it still is.
            better = side >= wanted && side < bestSide;
        } else {
            better = side > bestSide;
        }

        if (better) {
            best = frame;
            bestSide = side;
            bestWidth = width;
            bestHeight = height;
        }
    }

    if (!best) {
        Wh_Log(L"'%s' has no image in it", path.c_str());
        return nullptr;
    }

    // Premultiplied alpha, so that scaling doesn't darken the edges.
    winrt::com_ptr<IWICFormatConverter> converter;
    factory->CreateFormatConverter(converter.put());
    if (!converter ||
        FAILED(converter->Initialize(best.get(), kPixelFormat32bppPBGRA,
                                     WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeCustom))) {
        Wh_Log(L"Can't convert '%s'", path.c_str());
        return nullptr;
    }

    winrt::com_ptr<IWICBitmapSource> source = converter.as<IWICBitmapSource>();
    UINT outSide = targetSize ? targetSize : std::min(bestSide, kMaxNativeSize);
    UINT outWidth = bestWidth;
    UINT outHeight = bestHeight;
    if (outSide != bestSide) {
        outWidth = std::max(1u, bestWidth * outSide / bestSide);
        outHeight = std::max(1u, bestHeight * outSide / bestSide);

        winrt::com_ptr<IWICBitmapScaler> scaler;
        factory->CreateBitmapScaler(scaler.put());
        if (!scaler ||
            FAILED(scaler->Initialize(source.get(), outWidth, outHeight,
                                      WICBitmapInterpolationModeFant))) {
            Wh_Log(L"Can't scale '%s'", path.c_str());
            return nullptr;
        }
        source = scaler.as<IWICBitmapSource>();
    }

    auto rendered = std::make_shared<RenderedIcon>();
    rendered->width = outWidth;
    rendered->height = outHeight;
    rendered->pixels.resize(size_t{outWidth} * outHeight * 4);
    if (FAILED(source->CopyPixels(nullptr, outWidth * 4,
                                  static_cast<UINT>(rendered->pixels.size()),
                                  rendered->pixels.data()))) {
        Wh_Log(L"Can't read the pixels of '%s'", path.c_str());
        return nullptr;
    }

    // Encoded from the pixels already read, so the decoding isn't repeated.
    winrt::com_ptr<IWICBitmap> bitmap;
    if (FAILED(factory->CreateBitmapFromMemory(
            outWidth, outHeight, kPixelFormat32bppPBGRA, outWidth * 4,
            static_cast<UINT>(rendered->pixels.size()), rendered->pixels.data(),
            bitmap.put()))) {
        Wh_Log(L"Can't create a bitmap for '%s'", path.c_str());
        return nullptr;
    }
    source = bitmap.as<IWICBitmapSource>();

    // Convert to straight BGRA for HICON creation (WIC CreateBitmapFromHICON
    // expects straight alpha).
    winrt::com_ptr<IWICFormatConverter> straightConverter;
    factory->CreateFormatConverter(straightConverter.put());
    if (straightConverter &&
        SUCCEEDED(straightConverter->Initialize(
            source.get(), kPixelFormat32bppBGRA, WICBitmapDitherTypeNone,
            nullptr, 0, WICBitmapPaletteTypeCustom))) {
        rendered->bgraPixels.resize(size_t{outWidth} * outHeight * 4);
        if (FAILED(straightConverter->CopyPixels(
                nullptr, outWidth * 4,
                static_cast<UINT>(rendered->bgraPixels.size()),
                rendered->bgraPixels.data()))) {
            rendered->bgraPixels.clear();
        }
    }

    winrt::com_ptr<IStream> stream;
    winrt::com_ptr<IWICBitmapEncoder> encoder;
    winrt::com_ptr<IWICBitmapFrameEncode> frame;
    WICPixelFormatGUID format = kPixelFormat32bppBGRA;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, stream.put())) ||
        FAILED(factory->CreateEncoder(kContainerFormatPng, nullptr,
                                      encoder.put())) ||
        FAILED(encoder->Initialize(stream.get(), WICBitmapEncoderNoCache)) ||
        FAILED(encoder->CreateNewFrame(frame.put(), nullptr)) ||
        FAILED(frame->Initialize(nullptr)) ||
        FAILED(frame->SetSize(outWidth, outHeight)) ||
        FAILED(frame->SetPixelFormat(&format)) ||
        FAILED(frame->WriteSource(source.get(), nullptr)) ||
        FAILED(frame->Commit()) || FAILED(encoder->Commit())) {
        Wh_Log(L"Can't encode '%s'", path.c_str());
        return nullptr;
    }

    STATSTG stat{};
    if (FAILED(stream->Stat(&stat, STATFLAG_NONAME)) ||
        stat.cbSize.QuadPart == 0 || stat.cbSize.QuadPart > 64 * 1024 * 1024) {
        return nullptr;
    }

    auto& bytes = rendered->png;
    bytes.resize(stat.cbSize.QuadPart);
    LARGE_INTEGER zero{};
    ULONG read = 0;
    if (FAILED(stream->Seek(zero, STREAM_SEEK_SET, nullptr)) ||
        FAILED(stream->Read(bytes.data(), static_cast<ULONG>(bytes.size()),
                            &read)) ||
        read != bytes.size()) {
        return nullptr;
    }

    Wh_Log(L"Rendered '%s' at %ux%u", path.c_str(), outWidth, outHeight);
    return rendered;
}

std::mutex g_iconCacheMutex;
[[clang::no_destroy]] std::map<std::pair<std::wstring, UINT>,
                               std::shared_ptr<const RenderedIcon>>
    g_iconCache;

// Failures are cached too in explorer.exe, so that a missing file is reported
// once rather than every time the taskbar asks for an icon. In StartMenu,
// failures are not cached so icons bridged by explorer.exe can be picked up.
std::shared_ptr<const RenderedIcon> GetRenderedIcon(
    const std::wstring& path,
    UINT targetSize) {
    auto key = std::make_pair(path, targetSize);
    {
        std::lock_guard lock(g_iconCacheMutex);
        if (auto it = g_iconCache.find(key); it != g_iconCache.end()) {
            return it->second;
        }
    }

    auto rendered = RenderIcon(path, targetSize);

    if (rendered || g_target != Target::StartMenu) {
        std::lock_guard lock(g_iconCacheMutex);
        g_iconCache[key] = rendered;
    }
    return rendered;
}

void ClearIconCache() {
    std::lock_guard lock(g_iconCacheMutex);
    g_iconCache.clear();
}

// Mirrors resolved rules and rendered PNGs into StartMenuExperienceHost's
// TempState so the restricted Start menu AppContainer can read icons from any
// path without manual ACL changes.
void SyncStartMenuBridge(const Settings& settings) {
    if (g_target != Target::Explorer || !settings.startMenu ||
        settings.rules.empty()) {
        return;
    }

    std::wstring dir = GetStartMenuBridgeDir();
    if (dir.empty()) {
        return;
    }
    CreateDirectoryW(dir.c_str(), nullptr);

    std::wstring rulesTsv;
    for (const auto& rule : settings.rules) {
        rulesTsv += rule.app;
        rulesTsv += L'\t';
        rulesTsv += rule.appId;
        rulesTsv += L'\t';
        rulesTsv += rule.displayName;
        rulesTsv += L'\n';

        std::wstring bridgePath = GetStartMenuBridgeIconPath(rule.iconPath);
        if (!bridgePath.empty()) {
            bool written = false;
            if (EndsWithI(rule.iconPath, L".ico")) {
                // Copy raw .ico bytes so every embedded resolution survives
                // and the new file inherits TempState's AppContainer ACL.
                std::vector<BYTE> rawIco;
                if (ReadAllBytes(rule.iconPath, rawIco)) {
                    written =
                        WriteAllBytes(bridgePath, rawIco.data(), rawIco.size());
                }
            } else {
                auto rendered = GetRenderedIcon(rule.iconPath, 0);
                if (rendered && !rendered->png.empty()) {
                    written = WriteAllBytes(bridgePath, rendered->png.data(),
                                            rendered->png.size());
                }
            }
            if (!written) {
                Wh_Log(L"Can't write Start menu bridge icon '%s'",
                       bridgePath.c_str());
            }
        }
    }

    std::wstring rulesPath = GetStartMenuBridgeRulesPath();
    if (!rulesPath.empty()) {
        WriteAllBytes(rulesPath, rulesTsv.data(),
                      rulesTsv.size() * sizeof(wchar_t));
    }
}

IRandomAccessStream CreateStreamFromBytes(const std::vector<BYTE>& bytes) {
    static auto createRandomAccessStreamOverStream =
        reinterpret_cast<CreateRandomAccessStreamOverStream_t>(
            GetShcoreProc("CreateRandomAccessStreamOverStream"));
    if (!createRandomAccessStreamOverStream) {
        return nullptr;
    }

    winrt::com_ptr<IStream> memoryStream;
    memoryStream.attach(
        SHCreateMemStream(bytes.data(), static_cast<UINT>(bytes.size())));
    if (!memoryStream) {
        return nullptr;
    }

    IRandomAccessStream stream{nullptr};
    HRESULT hr = createRandomAccessStreamOverStream(
        memoryStream.get(), 0 /* BSOS_DEFAULT */,
        reinterpret_cast<const IID&>(winrt::guid_of<IRandomAccessStream>()),
        winrt::put_abi(stream));
    if (FAILED(hr)) {
        Wh_Log(L"Can't create a stream: %08X", hr);
        return nullptr;
    }
    return stream;
}

// The pixel size of the image in a stream, leaving the stream at its start.
UINT GetStreamImageSize(IRandomAccessStream const& stream) {
    static auto createStreamOverRandomAccessStream =
        reinterpret_cast<CreateStreamOverRandomAccessStream_t>(
            GetShcoreProc("CreateStreamOverRandomAccessStream"));
    if (!createStreamOverRandomAccessStream) {
        return 0;
    }

    UINT side = 0;
    try {
        stream.Seek(0);

        winrt::com_ptr<IStream> comStream;
        HRESULT hr = createStreamOverRandomAccessStream(
            static_cast<IUnknown*>(winrt::get_abi(stream)),
            IID_PPV_ARGS(comStream.put()));
        auto factory = SUCCEEDED(hr) ? CreateWicFactory() : nullptr;

        winrt::com_ptr<IWICBitmapDecoder> decoder;
        winrt::com_ptr<IWICBitmapFrameDecode> frame;
        UINT width = 0;
        UINT height = 0;
        if (factory &&
            SUCCEEDED(factory->CreateDecoderFromStream(
                comStream.get(), nullptr, WICDecodeMetadataCacheOnDemand,
                decoder.put())) &&
            SUCCEEDED(decoder->GetFrame(0, frame.put())) &&
            SUCCEEDED(frame->GetSize(&width, &height))) {
            side = std::max(width, height);
        }

        stream.Seek(0);
    } catch (...) {
        Wh_Log(L"Can't read an icon stream: %08X", winrt::to_hresult());
    }

    return side;
}

////////////////////////////////////////////////////////////////////////////////
// Taskbar (explorer.exe)
//
// The taskbar gets each button's icon via CTaskListWnd::GetIcon (returning an
// HICON which TaskGroup::Icon / GetIconForGroupAndItem converts into a stream
// for Taskbar.View.dll), or via GetIconForGroupAndItem / SoftwareBitmapIcon on
// other builds. Each path identifies the app through CTaskGroup::GetAppID and
// replaces the icon at the exact pixel size of the original.

using CTaskGroup_GetAppID_t = PCWSTR(WINAPI*)(void* pThis);
CTaskGroup_GetAppID_t CTaskGroup_GetAppID;

using CTaskBand_UpdateAllIcons_t = void(WINAPI*)(void* pThis);
CTaskBand_UpdateAllIcons_t CTaskBand_UpdateAllIcons;

// Each app and size is logged once: the taskbar can request icons often.
bool ShouldLogReplacement(PCWSTR appId, UINT size) {
    static std::mutex mutex;
    [[clang::no_destroy]] static std::set<std::pair<std::wstring, UINT>> logged;
    std::lock_guard lock(mutex);
    return logged.emplace(appId, size).second;
}

const IconRule* FindRuleForAppId(const Settings& settings,
                                 std::wstring_view appId) {
    for (const auto& rule : settings.rules) {
        if (!rule.appId.empty() && EqualsI(rule.appId, appId)) {
            return &rule;
        }
    }
    return nullptr;
}

UINT GetHiconSize(HICON hIcon) {
    ICONINFO info{};
    if (!GetIconInfo(hIcon, &info)) {
        return 0;
    }

    UINT side = 0;
    BITMAP bm{};
    if (info.hbmColor && GetObject(info.hbmColor, sizeof(bm), &bm)) {
        side = static_cast<UINT>(
            std::max(std::abs(bm.bmWidth), std::abs(bm.bmHeight)));
    } else if (info.hbmMask && GetObject(info.hbmMask, sizeof(bm), &bm)) {
        side = static_cast<UINT>(
            std::max(std::abs(bm.bmWidth), std::abs(bm.bmHeight) / 2));
    }

    if (info.hbmColor) {
        DeleteObject(info.hbmColor);
    }
    if (info.hbmMask) {
        DeleteObject(info.hbmMask);
    }
    return side;
}

HICON CreateHiconFromRenderedIcon(const RenderedIcon& icon, UINT canvasSize) {
    const auto& src = !icon.bgraPixels.empty() ? icon.bgraPixels : icon.pixels;
    if (src.empty() || !icon.width || !icon.height) {
        return nullptr;
    }

    UINT side = canvasSize ? canvasSize : std::max(icon.width, icon.height);
    if (!side) {
        return nullptr;
    }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = static_cast<LONG>(side);
    // Bottom-up DIB for maximum compatibility with GDI and WIC.
    bmi.bmiHeader.biHeight = static_cast<LONG>(side);
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hbmColor =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hbmColor || !bits) {
        if (hbmColor) {
            DeleteObject(hbmColor);
        }
        return nullptr;
    }

    size_t dstStride = size_t{side} * 4;
    memset(bits, 0, dstStride * side);

    UINT copyW = std::min(icon.width, side);
    UINT copyH = std::min(icon.height, side);
    UINT offX = (side - copyW) / 2;
    UINT offY = (side - copyH) / 2;
    size_t srcStride = size_t{icon.width} * 4;
    BYTE* dstBytes = static_cast<BYTE*>(bits);

    for (UINT y = 0; y < copyH; y++) {
        UINT dstRow = side - 1 - (offY + y);
        memcpy(dstBytes + dstRow * dstStride + size_t{offX} * 4,
               src.data() + size_t{y} * srcStride, size_t{copyW} * 4);
    }

    size_t maskStride = ((size_t{side} + 15) / 16) * 2;
    std::vector<BYTE> maskBits(maskStride * side, 0);
    HBITMAP hbmMask = CreateBitmap(static_cast<int>(side),
                                   static_cast<int>(side), 1, 1, maskBits.data());
    if (!hbmMask) {
        DeleteObject(hbmColor);
        return nullptr;
    }

    ICONINFO iconInfo{};
    iconInfo.fIcon = TRUE;
    iconInfo.hbmMask = hbmMask;
    iconInfo.hbmColor = hbmColor;
    HICON hIcon = CreateIconIndirect(&iconInfo);

    DeleteObject(hbmMask);
    DeleteObject(hbmColor);
    return hIcon;
}

thread_local bool g_iconReplacedInGetIcon;

bool ReplaceTaskbarHicon(HICON* phIcon, PCWSTR appId) {
    if (g_unloading || !phIcon || !*phIcon || !appId || !*appId) {
        return false;
    }

    auto settings = GetSettings();
    if (!settings->taskbar) {
        return false;
    }

    const IconRule* rule = FindRuleForAppId(*settings, appId);
    if (!rule) {
        return false;
    }

    UINT size = GetHiconSize(*phIcon);
    if (!size) {
        size = static_cast<UINT>(GetSystemMetrics(SM_CXICON));
    }
    if (!size) {
        size = 48;
    }

    auto rendered = GetRenderedIcon(rule->iconPath, size);
    if (!rendered) {
        return false;
    }

    HICON custom = CreateHiconFromRenderedIcon(*rendered, size);
    if (!custom) {
        Wh_Log(L"Can't create HICON for %s (%upx)", appId, size);
        return false;
    }

    DestroyIcon(*phIcon);
    *phIcon = custom;
    if (ShouldLogReplacement(appId, size)) {
        Wh_Log(L"Replaced the taskbar HICON of %s (%upx)", appId, size);
    }
    return true;
}

void ReplaceTaskbarIcon(void* result, PCWSTR appId) {
    if (g_unloading || !result || !appId || !*appId) {
        return;
    }

    auto settings = GetSettings();
    if (!settings->taskbar) {
        return;
    }

    const IconRule* rule = FindRuleForAppId(*settings, appId);
    if (!rule) {
        return;
    }

    auto& stream = *static_cast<IRandomAccessStream*>(result);
    if (!stream) {
        // Not loaded yet, asked again once it is.
        return;
    }

    try {
        UINT size = GetStreamImageSize(stream);
        if (!size) {
            Wh_Log(L"Can't tell the icon size of %s", appId);
            return;
        }

        auto rendered = GetRenderedIcon(rule->iconPath, size);
        if (!rendered) {
            return;
        }

        auto custom = CreateStreamFromBytes(rendered->png);
        if (!custom) {
            return;
        }

        stream = std::move(custom);
        if (ShouldLogReplacement(appId, size)) {
            Wh_Log(L"Replaced the taskbar icon of %s (%upx)", appId, size);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

std::wstring GetWindowAppId(HWND hWnd) {
    winrt::com_ptr<IPropertyStore> store;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hWnd, IID_PPV_ARGS(store.put())))) {
        // PKEY_AppUserModel_ID
        constexpr PROPERTYKEY key = {
            {0x9f4c2855,
             0x9f79,
             0x4b39,
             {0xa8, 0xd0, 0xe1, 0xd4, 0x2d, 0xe1, 0xd5, 0xf3}},
            5};
        PROPVARIANT value;
        PropVariantInit(&value);
        std::wstring appId;
        if (SUCCEEDED(store->GetValue(key, &value)) && value.vt == VT_LPWSTR &&
            value.pwszVal) {
            appId = value.pwszVal;
        }
        PropVariantClear(&value);
        if (!appId.empty()) {
            return appId;
        }
    }

    // A packaged app's window usually doesn't carry the property: its process
    // has the identity.
    using GetApplicationUserModelId_t = LONG(WINAPI*)(HANDLE, UINT32*, PWSTR);
    static auto getApplicationUserModelId =
        reinterpret_cast<GetApplicationUserModelId_t>(GetProcAddress(
            GetModuleHandle(L"kernel32.dll"), "GetApplicationUserModelId"));
    if (!getApplicationUserModelId) {
        return {};
    }

    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return {};
    }

    WCHAR appId[256];
    UINT32 length = ARRAYSIZE(appId);
    LONG error = getApplicationUserModelId(process, &length, appId);
    CloseHandle(process);
    return error == ERROR_SUCCESS ? std::wstring(appId) : std::wstring();
}

void RememberItemGroup(void* taskGroup, void* taskItem);

using CTaskListWnd_GetIcon_t = HRESULT(WINAPI*)(void* pThis,
                                                void* taskGroup,
                                                void* taskItem,
                                                HICON* phIcon);
CTaskListWnd_GetIcon_t CTaskListWnd_GetIcon_Original;

HRESULT WINAPI CTaskListWnd_GetIcon_Hook(void* pThis,
                                         void* taskGroup,
                                         void* taskItem,
                                         HICON* phIcon) {
    RememberItemGroup(taskGroup, taskItem);
    HRESULT hr =
        CTaskListWnd_GetIcon_Original(pThis, taskGroup, taskItem, phIcon);
    if (SUCCEEDED(hr) && phIcon && *phIcon && !g_unloading && taskGroup &&
        CTaskGroup_GetAppID) {
        if (ReplaceTaskbarHicon(phIcon, CTaskGroup_GetAppID(taskGroup))) {
            g_iconReplacedInGetIcon = true;
        }
    }
    return hr;
}

using GetIconForGroupAndItem_t = void*(WINAPI*)(void* pThis,
                                                void* result,
                                                void* taskGroup,
                                                void* taskItem);
GetIconForGroupAndItem_t CTaskListWnd_GetIconForGroupAndItem_Original;
GetIconForGroupAndItem_t CTaskListWndMulti_GetIconForGroupAndItem_Original;

void OnGroupIcon(void* result, void* taskGroup, void* taskItem) {
    RememberItemGroup(taskGroup, taskItem);
    if (!g_unloading && taskGroup && CTaskGroup_GetAppID) {
        ReplaceTaskbarIcon(result, CTaskGroup_GetAppID(taskGroup));
    }
}

void* WINAPI CTaskListWnd_GetIconForGroupAndItem_Hook(void* pThis,
                                                      void* result,
                                                      void* taskGroup,
                                                      void* taskItem) {
    g_iconReplacedInGetIcon = false;
    void* ret = CTaskListWnd_GetIconForGroupAndItem_Original(pThis, result,
                                                             taskGroup, taskItem);
    if (!g_iconReplacedInGetIcon) {
        OnGroupIcon(ret, taskGroup, taskItem);
    }
    return ret;
}

void* WINAPI CTaskListWndMulti_GetIconForGroupAndItem_Hook(void* pThis,
                                                           void* result,
                                                           void* taskGroup,
                                                           void* taskItem) {
    g_iconReplacedInGetIcon = false;
    void* ret = CTaskListWndMulti_GetIconForGroupAndItem_Original(
        pThis, result, taskGroup, taskItem);
    if (!g_iconReplacedInGetIcon) {
        OnGroupIcon(ret, taskGroup, taskItem);
    }
    return ret;
}

using GetIconForWindow_t = void*(WINAPI*)(void* pThis, void* result, HWND hWnd);
GetIconForWindow_t CTaskListWnd_GetIconForWindow_Original;
GetIconForWindow_t CTaskListWndMulti_GetIconForWindow_Original;

void OnWindowIcon(void* result, HWND hWnd) {
    if (g_unloading || !hWnd || GetSettings()->rules.empty()) {
        return;
    }
    std::wstring appId = GetWindowAppId(hWnd);
    if (!appId.empty()) {
        ReplaceTaskbarIcon(result, appId.c_str());
    }
}

void* WINAPI CTaskListWnd_GetIconForWindow_Hook(void* pThis,
                                                void* result,
                                                HWND hWnd) {
    void* ret = CTaskListWnd_GetIconForWindow_Original(pThis, result, hWnd);
    OnWindowIcon(ret, hWnd);
    return ret;
}

void* WINAPI CTaskListWndMulti_GetIconForWindow_Hook(void* pThis,
                                                     void* result,
                                                     HWND hWnd) {
    void* ret = CTaskListWndMulti_GetIconForWindow_Original(pThis, result, hWnd);
    OnWindowIcon(ret, hWnd);
    return ret;
}

// Newer builds can hand icons to the taskbar as software bitmaps, from
// CTaskGroup::SoftwareBitmapIcon for a group's button and
// CTaskItem::SoftwareBitmapIcon for a window's own button. The bitmap they
// return is replaced the same way as the stream above.

namespace wgi = winrt::Windows::Graphics::Imaging;

wgi::SoftwareBitmap CreateSoftwareBitmap(const RenderedIcon& icon) {
    auto size = static_cast<uint32_t>(icon.pixels.size());
    winrt::Windows::Storage::Streams::Buffer buffer(size);
    memcpy(buffer.data(), icon.pixels.data(), size);
    buffer.Length(size);

    wgi::SoftwareBitmap bitmap(wgi::BitmapPixelFormat::Bgra8,
                               static_cast<int32_t>(icon.width),
                               static_cast<int32_t>(icon.height),
                               wgi::BitmapAlphaMode::Premultiplied);
    bitmap.CopyFromBuffer(buffer);
    return bitmap;
}

void ReplaceTaskbarBitmap(void* result, PCWSTR appId) {
    if (g_unloading || !result || !appId || !*appId) {
        return;
    }

    auto settings = GetSettings();
    if (!settings->taskbar) {
        return;
    }

    const IconRule* rule = FindRuleForAppId(*settings, appId);
    if (!rule) {
        return;
    }

    auto& bitmap = *static_cast<wgi::SoftwareBitmap*>(result);
    if (!bitmap) {
        return;
    }

    try {
        UINT size = static_cast<UINT>(
            std::max(bitmap.PixelWidth(), bitmap.PixelHeight()));
        if (!size) {
            return;
        }

        auto rendered = GetRenderedIcon(rule->iconPath, size);
        if (!rendered) {
            return;
        }

        auto custom = CreateSoftwareBitmap(*rendered);
        if (bitmap.BitmapPixelFormat() != custom.BitmapPixelFormat() ||
            bitmap.BitmapAlphaMode() != custom.BitmapAlphaMode()) {
            custom = wgi::SoftwareBitmap::Convert(
                custom, bitmap.BitmapPixelFormat(), bitmap.BitmapAlphaMode());
        }

        bitmap = std::move(custom);
        if (ShouldLogReplacement(appId, size)) {
            Wh_Log(L"Replaced the taskbar bitmap of %s (%upx)", appId, size);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

// A task item doesn't tell its app, so the group each item was last seen with
// is remembered. Pointers of destroyed items can come back for new ones, but
// those are seen with their own group before their icon is asked for.
std::mutex g_itemGroupsMutex;
[[clang::no_destroy]] std::unordered_map<void*, std::wstring> g_itemAppIds;

void RememberItemGroup(void* taskGroup, void* taskItem) {
    if (!taskGroup || !taskItem || !CTaskGroup_GetAppID) {
        return;
    }
    PCWSTR appId = CTaskGroup_GetAppID(taskGroup);
    std::lock_guard lock(g_itemGroupsMutex);
    if (appId && *appId) {
        g_itemAppIds[taskItem] = appId;
    } else {
        g_itemAppIds.erase(taskItem);
    }
}

std::wstring GetItemAppId(void* taskItem) {
    std::lock_guard lock(g_itemGroupsMutex);
    auto it = g_itemAppIds.find(taskItem);
    return it != g_itemAppIds.end() ? it->second : std::wstring();
}

using SoftwareBitmapIcon_t = void*(WINAPI*)(void* pThis,
                                            void* result,
                                            long size,
                                            unsigned int flags);
SoftwareBitmapIcon_t CTaskGroup_SoftwareBitmapIcon_Original;
SoftwareBitmapIcon_t CTaskItem_SoftwareBitmapIcon_Original;

void* WINAPI CTaskGroup_SoftwareBitmapIcon_Hook(void* pThis,
                                                void* result,
                                                long size,
                                                unsigned int flags) {
    void* ret =
        CTaskGroup_SoftwareBitmapIcon_Original(pThis, result, size, flags);
    if (!g_unloading && CTaskGroup_GetAppID) {
        ReplaceTaskbarBitmap(ret, CTaskGroup_GetAppID(pThis));
    }
    return ret;
}

void* WINAPI CTaskItem_SoftwareBitmapIcon_Hook(void* pThis,
                                               void* result,
                                               long size,
                                               unsigned int flags) {
    void* ret = CTaskItem_SoftwareBitmapIcon_Original(pThis, result, size, flags);
    if (!g_unloading) {
        std::wstring appId = GetItemAppId(pThis);
        if (!appId.empty()) {
            ReplaceTaskbarBitmap(ret, appId.c_str());
        }
    }
    return ret;
}

using CTaskBand_UpdateItemIcon_t = void(WINAPI*)(void* pThis,
                                                 void* taskGroup,
                                                 void* taskItem,
                                                 const void* metrics);
CTaskBand_UpdateItemIcon_t CTaskBand_UpdateItemIcon_Original;

void WINAPI CTaskBand_UpdateItemIcon_Hook(void* pThis,
                                          void* taskGroup,
                                          void* taskItem,
                                          const void* metrics) {
    RememberItemGroup(taskGroup, taskItem);
    CTaskBand_UpdateItemIcon_Original(pThis, taskGroup, taskItem, metrics);
}

// Sent to the task band window to have it reload all icons, which makes the
// taskbar ask for them again.
UINT GetRefreshMessage() {
    static UINT message =
        RegisterWindowMessage(L"Windhawk_RefreshIcons_" WH_MOD_ID);
    return message;
}

using CTaskBand_v_WndProc_t =
    LRESULT(WINAPI*)(void* pThis, HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
CTaskBand_v_WndProc_t CTaskBand_v_WndProc_Original;

LRESULT WINAPI CTaskBand_v_WndProc_Hook(void* pThis,
                                        HWND hWnd,
                                        UINT msg,
                                        WPARAM wParam,
                                        LPARAM lParam) {
    if (msg == GetRefreshMessage() && msg) {
        if (CTaskBand_UpdateAllIcons) {
            Wh_Log(L"Reloading the taskbar icons");
            CTaskBand_UpdateAllIcons(pThis);
        }
        return 0;
    }

    return CTaskBand_v_WndProc_Original(pThis, hWnd, msg, wParam, lParam);
}

HWND FindTaskBandWindow() {
    HWND tray = FindWindow(L"Shell_TrayWnd", nullptr);
    DWORD processId = 0;
    if (!tray || !GetWindowThreadProcessId(tray, &processId) ||
        processId != GetCurrentProcessId()) {
        return nullptr;
    }

    HWND rebar = FindWindowEx(tray, nullptr, L"ReBarWindow32", nullptr);
    return rebar ? FindWindowEx(rebar, nullptr, L"MSTaskSwWClass", nullptr)
                 : nullptr;
}

void RefreshTaskbarIcons() {
    HWND taskBand = FindTaskBandWindow();
    if (!taskBand) {
        Wh_Log(L"No task band window to refresh");
        return;
    }
    SendMessageTimeout(taskBand, GetRefreshMessage(), 0, 0, SMTO_ABORTIFHUNG,
                       5000, nullptr);
}

bool HookTaskbarSymbols() {
    HMODULE taskbarDll =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbarDll) {
        Wh_Log(L"taskbar.dll isn't available: %u", GetLastError());
        return false;
    }

    // clang-format off
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(public: virtual unsigned short const * __cdecl CTaskGroup::GetAppID(void))"},
            &CTaskGroup_GetAppID,
        },
        {
            {LR"(public: virtual long __cdecl CTaskListWnd::GetIcon(struct ITaskGroup *,struct ITaskItem *,struct HICON__ * *))"},
            &CTaskListWnd_GetIcon_Original,
            CTaskListWnd_GetIcon_Hook,
            true,
        },
        {
            {LR"(public: virtual struct winrt::Windows::Storage::Streams::IRandomAccessStream __cdecl CTaskListWnd::GetIconForGroupAndItem(struct ITaskGroup *,struct ITaskItem *))"},
            &CTaskListWnd_GetIconForGroupAndItem_Original,
            CTaskListWnd_GetIconForGroupAndItem_Hook,
            true,
        },
        {
            {LR"(public: virtual struct winrt::Windows::Graphics::Imaging::SoftwareBitmap __cdecl CTaskGroup::SoftwareBitmapIcon(long,unsigned int))"},
            &CTaskGroup_SoftwareBitmapIcon_Original,
            CTaskGroup_SoftwareBitmapIcon_Hook,
            true,
        },
        {
            {LR"(public: virtual struct winrt::Windows::Graphics::Imaging::SoftwareBitmap __cdecl CTaskItem::SoftwareBitmapIcon(long,unsigned int))"},
            &CTaskItem_SoftwareBitmapIcon_Original,
            CTaskItem_SoftwareBitmapIcon_Hook,
            true,
        },
        {
            {LR"(protected: void __cdecl CTaskBand::_UpdateItemIcon(struct ITaskGroup *,struct ITaskItem *,class std::vector<struct TaskbarIcon::IconMetrics,class std::allocator<struct TaskbarIcon::IconMetrics> > const *))"},
            &CTaskBand_UpdateItemIcon_Original,
            CTaskBand_UpdateItemIcon_Hook,
            true,
        },
        {
            {LR"(public: virtual struct winrt::Windows::Storage::Streams::IRandomAccessStream __cdecl CTaskListWndMulti::GetIconForGroupAndItem(struct ITaskGroup *,struct ITaskItem *))"},
            &CTaskListWndMulti_GetIconForGroupAndItem_Original,
            CTaskListWndMulti_GetIconForGroupAndItem_Hook,
            true,
        },
        {
            {LR"(public: virtual struct winrt::Windows::Storage::Streams::IRandomAccessStream __cdecl CTaskListWnd::GetIconForWindow(struct HWND__ *))"},
            &CTaskListWnd_GetIconForWindow_Original,
            CTaskListWnd_GetIconForWindow_Hook,
            true,
        },
        {
            {LR"(public: virtual struct winrt::Windows::Storage::Streams::IRandomAccessStream __cdecl CTaskListWndMulti::GetIconForWindow(struct HWND__ *))"},
            &CTaskListWndMulti_GetIconForWindow_Original,
            CTaskListWndMulti_GetIconForWindow_Hook,
            true,
        },
        {
            {LR"(protected: virtual __int64 __cdecl CTaskBand::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &CTaskBand_v_WndProc_Original,
            CTaskBand_v_WndProc_Hook,
            true,
        },
        {
            {LR"(protected: void __cdecl CTaskBand::_UpdateAllIcons(void))"},
            &CTaskBand_UpdateAllIcons,
            nullptr,
            true,
        },
    };
    // clang-format on

    if (!WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"Can't find the taskbar functions");
        return false;
    }

    if (!CTaskListWnd_GetIcon_Original &&
        !CTaskListWnd_GetIconForGroupAndItem_Original &&
        !CTaskGroup_SoftwareBitmapIcon_Original) {
        Wh_Log(L"Can't find where the taskbar gets its icons");
        return false;
    }

    Wh_Log(L"Taskbar hooked (hicon: %d, stream: %d, bitmap: %d, item bitmap: %d, "
           L"item update: %d, refresh: %d)",
           CTaskListWnd_GetIcon_Original != nullptr,
           CTaskListWnd_GetIconForGroupAndItem_Original != nullptr,
           CTaskGroup_SoftwareBitmapIcon_Original != nullptr,
           CTaskItem_SoftwareBitmapIcon_Original != nullptr,
           CTaskBand_UpdateItemIcon_Original != nullptr,
           CTaskBand_v_WndProc_Original && CTaskBand_UpdateAllIcons);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Start menu (StartMenuExperienceHost.exe)
//
// Every Image added to the Start menu's XAML tree is reported through the XAML
// diagnostics interface. An image inside a list item or a button whose name
// matches an app gets the custom icon. It's applied with an animation rather
// than by setting Source, so that the binding which feeds the original icon
// survives: list items are recycled as the list scrolls, and stopping the
// animation brings the item's own icon back.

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

void OnImageAdded(InstanceHandle handle, wuxc::Image const& image);
void OnElementRemoved(InstanceHandle handle);
void QueueDiagnosticsRelease(InstanceHandle handle);

// The thread the Start menu's XAML runs on, the only one elements are handled
// on.
std::atomic<DWORD> g_xamlThreadId;

// XamlDiagnostics implements this interface too, and xamlom.h doesn't declare
// it. UnregisterInstance closes the runtime object cached for a handle, the
// only reference the diagnostics keep to an element once it was reported.
constexpr GUID IID_IXamlDiagnosticsTestHooks = {
    0x735941a2, 0x3ee3, 0x495a, {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    TryGetDispatcherQueueForObject(InstanceHandle handle,
                                   void** dispatcherQueue) = 0;
};

class VisualTreeWatcher
    : public winrt::implements<VisualTreeWatcher,
                               IVisualTreeServiceCallback2,
                               winrt::non_agile> {
   public:
    VisualTreeWatcher(winrt::com_ptr<IUnknown> site)
        : m_xamlDiagnostics(site.as<IXamlDiagnostics>()) {
        HRESULT hr = m_xamlDiagnostics->QueryInterface(
            IID_IXamlDiagnosticsTestHooks, m_testHooks.put_void());
        if (FAILED(hr)) {
            Wh_Log(L"IXamlDiagnosticsTestHooks is unavailable: %08X", hr);
        }

        // Advising from the thread which injected the TAP can hang, so it's
        // done from a new one.
        HANDLE thread = CreateThread(
            nullptr, 0,
            [](LPVOID param) -> DWORD {
                auto watcher = reinterpret_cast<VisualTreeWatcher*>(param);
                auto service =
                    watcher->m_xamlDiagnostics.as<IVisualTreeService3>();
                g_reportCompositionDiagAsDisabled = true;
                HRESULT hr = service->AdviseVisualTreeChange(watcher);
                g_reportCompositionDiagAsDisabled = false;
                watcher->Release();
                if (FAILED(hr)) {
                    Wh_Log(L"AdviseVisualTreeChange failed: %08X", hr);
                }
                return 0;
            },
            this, 0, nullptr);
        if (thread) {
            AddRef();
            CloseHandle(thread);
        }
    }

    VisualTreeWatcher(const VisualTreeWatcher&) = delete;
    VisualTreeWatcher& operator=(const VisualTreeWatcher&) = delete;

    void UnadviseVisualTreeChange() {
        HRESULT hr = m_xamlDiagnostics.as<IVisualTreeService3>()
                         ->UnadviseVisualTreeChange(this);
        if (FAILED(hr)) {
            Wh_Log(L"UnadviseVisualTreeChange failed: %08X", hr);
        }
    }

    void ReleaseDiagnosticsReference(InstanceHandle handle) {
        if (m_testHooks) {
            m_testHooks->UnregisterInstance(handle);
        }
    }

    std::vector<DWORD> GetCallbackThreadIds() {
        winrt::slim_lock_guard lock(m_threadIdsLock);
        return m_threadIds;
    }

   private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(
        ParentChildRelation relation,
        VisualElement element,
        VisualMutationType mutationType) override try {
        DWORD threadId = GetCurrentThreadId();
        {
            winrt::slim_lock_guard lock(m_threadIdsLock);
            if (std::find(m_threadIds.begin(), m_threadIds.end(), threadId) ==
                m_threadIds.end()) {
                m_threadIds.push_back(threadId);
            }
        }

        if (threadId != g_xamlThreadId) {
            return S_OK;
        }

        // Caught here so that the reference below is handed back even when
        // handling the element fails.
        try {
            if (mutationType == Add && element.Type &&
                wcscmp(element.Type, L"Windows.UI.Xaml.Controls.Image") == 0) {
                wf::IInspectable inspectable;
                winrt::check_hresult(m_xamlDiagnostics->GetIInspectableFromHandle(
                    element.Handle,
                    reinterpret_cast<::IInspectable**>(winrt::put_abi(inspectable))));
                if (auto image = inspectable.try_as<wuxc::Image>()) {
                    OnImageAdded(element.Handle, image);
                }
            } else if (mutationType == Remove) {
                OnElementRemoved(element.Handle);
            }
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }

        QueueDiagnosticsRelease(element.Handle);
        if (mutationType == Add) {
            QueueDiagnosticsRelease(relation.Parent);
        }

        return S_OK;
    } catch (...) {
        // Returning an error stops further reports.
        Wh_Log(L"Error %08X", winrt::to_hresult());
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle,
                                                    VisualElementState,
                                                    LPCWSTR) noexcept override {
        return S_OK;
    }

    winrt::com_ptr<IXamlDiagnostics> m_xamlDiagnostics;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_testHooks;
    winrt::slim_mutex m_threadIdsLock;
    std::vector<DWORD> m_threadIds;
};

[[clang::no_destroy]] winrt::com_ptr<VisualTreeWatcher> g_visualTreeWatcher;
SRWLOCK g_visualTreeWatcherLock = SRWLOCK_INIT;

winrt::com_ptr<VisualTreeWatcher> GetVisualTreeWatcher() {
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    auto watcher = g_visualTreeWatcher;
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
    return watcher;
}

winrt::com_ptr<VisualTreeWatcher> ExchangeVisualTreeWatcher(
    winrt::com_ptr<VisualTreeWatcher> watcher) {
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    std::swap(g_visualTreeWatcher, watcher);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    return watcher;
}

// {2A8B5C3E-7F14-4D6B-9E21-6C0F4B8A3D57}
constexpr CLSID CLSID_WindhawkTAP = {
    0x2a8b5c3e, 0x7f14, 0x4d6b, {0x9e, 0x21, 0x6c, 0x0f, 0x4b, 0x8a, 0x3d, 0x57}};

class WindhawkTAP
    : public winrt::implements<WindhawkTAP, IObjectWithSite, winrt::non_agile> {
   public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* pUnkSite) override try {
        if (auto previous = ExchangeVisualTreeWatcher(nullptr)) {
            previous->UnadviseVisualTreeChange();
        }

        m_site.copy_from(pUnkSite);
        if (m_site) {
            // Undo the reference InitializeXamlDiagnosticsEx took on the module.
            FreeLibrary(GetCurrentModuleHandle());
            ExchangeVisualTreeWatcher(winrt::make_self<VisualTreeWatcher>(m_site));
        }
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid,
                                      void** ppvSite) noexcept override {
        return m_site.as(riid, ppvSite);
    }

   private:
    winrt::com_ptr<IUnknown> m_site;
};

template <class T>
struct SimpleFactory
    : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter,
                                             REFIID riid,
                                             void** ppvObject) override try {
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

__declspec(dllexport) _Use_decl_annotations_ STDAPI
    DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try {
    if (rclsid != CLSID_WindhawkTAP) {
        return CLASS_E_CLASSNOTAVAILABLE;
    }
    *ppv = nullptr;
    return winrt::make<SimpleFactory<WindhawkTAP>>().as(riid, ppv);
} catch (...) {
    return winrt::to_hresult();
}

__declspec(dllexport) _Use_decl_annotations_ STDAPI DllCanUnloadNow() {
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

    HMODULE wux =
        LoadLibraryEx(L"Windows.UI.Xaml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!wux) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    auto ixde = reinterpret_cast<decltype(&InitializeXamlDiagnosticsEx)>(
        GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    // The connection names aren't documented, so they're tried until one works.
    HRESULT hr = E_FAIL;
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

// The XAML composition diagnostics corrupt the heap when several UI threads add
// visuals at once, and only element mutations are needed here, so they're
// reported as disabled while advising.
using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey,
                                  LPCWSTR lpSubKey,
                                  DWORD ulOptions,
                                  REGSAM samDesired,
                                  PHKEY phkResult) {
    LSTATUS result =
        RegOpenKeyExW_Original(hKey, lpSubKey, ulOptions, samDesired, phkResult);
    if (result == ERROR_SUCCESS || !g_reportCompositionDiagAsDisabled ||
        hKey != HKEY_LOCAL_MACHINE || !lpSubKey ||
        _wcsicmp(lpSubKey, L"Software\\Microsoft\\XAML\\Debug") != 0) {
        return result;
    }

    // The value is only queried if the key opens, so hand out one which exists.
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft",
                                  ulOptions, samDesired, phkResult);
}

using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;
LSTATUS WINAPI RegQueryValueExW_Hook(HKEY hKey,
                                     LPCWSTR lpValueName,
                                     LPDWORD lpReserved,
                                     LPDWORD lpType,
                                     LPBYTE lpData,
                                     LPDWORD lpcbData) {
    if (!g_reportCompositionDiagAsDisabled || !lpValueName ||
        _wcsicmp(lpValueName, L"DisableCompositionDiag") != 0) {
        return RegQueryValueExW_Original(hKey, lpValueName, lpReserved, lpType,
                                         lpData, lpcbData);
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

// Everything below runs on the Start menu's XAML thread.

struct TrackedImage {
    winrt::weak_ref<wuxc::Image> image;
    winrt::weak_ref<wux::FrameworkElement> container;
    int64_t sourceCallbackToken = 0;
    int64_t nameCallbackToken = 0;
    winrt::event_token dataContextToken{};
    wuxma::Storyboard storyboard{nullptr};
    std::wstring appliedPath;
    UINT appliedSize = 0;
};

[[clang::no_destroy]] std::unordered_map<InstanceHandle, TrackedImage>
    g_trackedImages;
[[clang::no_destroy]] std::map<std::pair<std::wstring, UINT>,
                               wux::Media::Imaging::BitmapImage>
    g_bitmapCache;
bool g_evaluating;

// Handles whose diagnostics reference is handed back once XAML has finished
// the walk which reported them: releasing from inside the walk can destroy an
// element it's still visiting.
[[clang::no_destroy]] std::vector<InstanceHandle> g_pendingReleases;
// Images to look at again once bindings had a chance to update, after their
// list item was given another app.
[[clang::no_destroy]] std::unordered_set<InstanceHandle> g_pendingEvaluations;
[[clang::no_destroy]] winrt::Windows::System::DispatcherQueueTimer
    g_deferredWorkTimer{nullptr};
winrt::event_token g_deferredWorkTimerToken{};

void EvaluateTrackedImage(InstanceHandle handle);

void RunDeferredWork() {
    auto releases = std::move(g_pendingReleases);
    g_pendingReleases.clear();
    auto evaluations = std::move(g_pendingEvaluations);
    g_pendingEvaluations.clear();

    for (InstanceHandle handle : evaluations) {
        EvaluateTrackedImage(handle);
    }

    auto watcher = GetVisualTreeWatcher();
    if (!watcher) {
        return;
    }

    std::sort(releases.begin(), releases.end());
    releases.erase(std::unique(releases.begin(), releases.end()), releases.end());
    for (InstanceHandle handle : releases) {
        // A tracked image is held until its removal is reported, which needs
        // the reference.
        if (!g_trackedImages.contains(handle)) {
            watcher->ReleaseDiagnosticsReference(handle);
        }
    }
}

// A one-shot timer rather than a dispatcher item, since a timer can be stopped
// when the mod unloads and an item left on the dispatcher would call into a
// freed module.
void ScheduleDeferredWork() {
    try {
        if (!g_deferredWorkTimer) {
            auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue) {
                return;
            }
            g_deferredWorkTimer = queue.CreateTimer();
            g_deferredWorkTimer.IsRepeating(false);
            g_deferredWorkTimer.Interval(std::chrono::milliseconds(200));
            g_deferredWorkTimerToken = g_deferredWorkTimer.Tick(
                [](auto const&, auto const&) { RunDeferredWork(); });
        }

        if (!g_deferredWorkTimer.IsRunning()) {
            g_deferredWorkTimer.Start();
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void StopDeferredWork() {
    if (!g_deferredWorkTimer) {
        return;
    }
    try {
        g_deferredWorkTimer.Stop();
        g_deferredWorkTimer.Tick(g_deferredWorkTimerToken);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
    g_deferredWorkTimer = nullptr;
}

void QueueDiagnosticsRelease(InstanceHandle handle) {
    if (!handle) {
        return;
    }
    g_pendingReleases.push_back(handle);
    ScheduleDeferredWork();
}

void QueueEvaluation(InstanceHandle handle) {
    g_pendingEvaluations.insert(handle);
    ScheduleDeferredWork();
}

// The list item or button an image belongs to.
wux::FrameworkElement FindContainer(wux::DependencyObject const& element) {
    auto current = wux::Media::VisualTreeHelper::GetParent(element);
    for (int depth = 0; current && depth < 16; depth++) {
        if (current.try_as<wuxc::Primitives::SelectorItem>() ||
            current.try_as<wuxc::Primitives::ButtonBase>()) {
            return current.try_as<wux::FrameworkElement>();
        }
        current = wux::Media::VisualTreeHelper::GetParent(current);
    }
    return nullptr;
}

// The names an item goes by: its accessible name, and the labels shown on it.
std::vector<std::wstring> GetContainerNames(wux::FrameworkElement const& container,
                                            std::wstring* automationId) {
    std::vector<std::wstring> names;

    namespace automation = wux::Automation;
    std::wstring name(automation::AutomationProperties::GetName(container));
    *automationId = automation::AutomationProperties::GetAutomationId(container);

    if (name.empty() || automationId->empty()) {
        try {
            auto peer = automation::Peers::FrameworkElementAutomationPeer::
                CreatePeerForElement(container);
            if (peer) {
                if (name.empty()) {
                    name = peer.GetName();
                }
                if (automationId->empty()) {
                    *automationId = peer.GetAutomationId();
                }
            }
        } catch (...) {
        }
    }

    if (!name.empty()) {
        names.push_back(std::move(name));
    }

    // Breadth-first, bounded: an item is a handful of elements.
    std::vector<wux::DependencyObject> queue{container};
    for (size_t i = 0; i < queue.size() && i < 64; i++) {
        int count = wux::Media::VisualTreeHelper::GetChildrenCount(queue[i]);
        for (int j = 0; j < count; j++) {
            auto child = wux::Media::VisualTreeHelper::GetChild(queue[i], j);
            if (auto textBlock = child.try_as<wuxc::TextBlock>()) {
                std::wstring text(textBlock.Text());
                if (!text.empty()) {
                    names.push_back(std::move(text));
                }
            }
            queue.push_back(child);
        }
    }

    return names;
}

// "WhatsApp" matches "WhatsApp" and "WhatsApp, App", but not "WhatsApp Beta".
bool NameMatches(std::wstring_view itemName, std::wstring_view appName) {
    if (appName.empty() || !StartsWithI(itemName, appName)) {
        return false;
    }
    std::wstring_view rest = itemName.substr(appName.size());
    return rest.empty() || rest[0] == L',' || rest.starts_with(L" -") ||
           rest.starts_with(L" (");
}

std::wstring FindIconPathForContainer(wux::FrameworkElement const& container) {
    auto settings = GetSettings();
    if (!settings->startMenu || settings->rules.empty()) {
        return {};
    }

    std::wstring automationId;
    auto names = GetContainerNames(container, &automationId);

    for (const auto& rule : settings->rules) {
        for (const auto& name : names) {
            if (NameMatches(name, rule.app) ||
                NameMatches(name, rule.displayName)) {
                return rule.iconPath;
            }
        }
        if (!rule.appId.empty() && ContainsI(automationId, rule.appId)) {
            return rule.iconPath;
        }
    }

    return {};
}

UINT GetImageTargetPixelSize(wuxc::Image const& image) {
    auto validDim = [](double v) { return !std::isnan(v) && v > 0.0; };
    double dip = 0.0;
    double w = image.Width();
    double h = image.Height();
    if (validDim(w) || validDim(h)) {
        dip = std::max(validDim(w) ? w : 0.0, validDim(h) ? h : 0.0);
    } else {
        double aw = image.ActualWidth();
        double ah = image.ActualHeight();
        if (validDim(aw) || validDim(ah)) {
            dip = std::max(validDim(aw) ? aw : 0.0, validDim(ah) ? ah : 0.0);
        }
    }
    if (!(dip > 0.0)) {
        // Default Start menu pinned tile icon size is 32 DIP.
        dip = 32.0;
    }

    double scale = 1.0;
    try {
        if (auto root = image.XamlRoot()) {
            double s = root.RasterizationScale();
            if (validDim(s)) {
                scale = s;
            }
        }
    } catch (...) {
    }

    UINT px = static_cast<UINT>(std::lround(dip * scale));
    return std::clamp(px, 16u, kMaxNativeSize);
}

wux::Media::Imaging::BitmapImage GetBitmap(const std::wstring& path,
                                           UINT targetSize) {
    auto key = std::make_pair(path, targetSize);
    if (auto it = g_bitmapCache.find(key); it != g_bitmapCache.end()) {
        return it->second;
    }

    wux::Media::Imaging::BitmapImage bitmap{nullptr};
    auto rendered = GetRenderedIcon(path, targetSize);
    if (rendered) {
        try {
            auto stream = CreateStreamFromBytes(rendered->png);
            if (stream) {
                bitmap = wux::Media::Imaging::BitmapImage();
                bitmap.DecodePixelType(
                    wux::Media::Imaging::DecodePixelType::Physical);
                bitmap.DecodePixelWidth(static_cast<int32_t>(rendered->width));
                bitmap.DecodePixelHeight(
                    static_cast<int32_t>(rendered->height));
                bitmap.SetSource(stream);
            }
        } catch (...) {
            Wh_Log(L"Can't load '%s': %08X", path.c_str(), winrt::to_hresult());
            bitmap = nullptr;
        }
    }

    if (bitmap) {
        g_bitmapCache[key] = bitmap;
    }
    return bitmap;
}

void RevertImage(TrackedImage& tracked) {
    tracked.appliedPath.clear();
    tracked.appliedSize = 0;
    if (auto storyboard = std::exchange(tracked.storyboard, nullptr)) {
        try {
            storyboard.Stop();
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }
}

void ApplyImage(TrackedImage& tracked,
                wuxc::Image const& image,
                wux::Media::Imaging::BitmapImage const& bitmap,
                const std::wstring& path,
                UINT size) {
    wuxma::DiscreteObjectKeyFrame keyFrame;
    keyFrame.KeyTime(wuxma::KeyTimeHelper::FromTimeSpan(wf::TimeSpan{0}));
    keyFrame.Value(bitmap);

    wuxma::ObjectAnimationUsingKeyFrames animation;
    animation.KeyFrames().Append(keyFrame);
    wuxma::Storyboard::SetTarget(animation, image);
    wuxma::Storyboard::SetTargetProperty(animation, L"Source");

    wuxma::Storyboard storyboard;
    storyboard.Children().Append(animation);

    // Recorded before starting: starting can report the Source change, and
    // the image must already look applied by then.
    tracked.storyboard = storyboard;
    tracked.appliedPath = path;
    tracked.appliedSize = size;
    storyboard.Begin();
}

void EvaluateTrackedImage(InstanceHandle handle) {
    if (g_evaluating) {
        return;
    }

    auto it = g_trackedImages.find(handle);
    if (it == g_trackedImages.end()) {
        return;
    }

    g_evaluating = true;
    try {
        auto& tracked = it->second;
        auto image = tracked.image.get();
        auto container = tracked.container.get();

        std::wstring path;
        UINT targetSize = 0;
        if (image && container) {
            path = FindIconPathForContainer(container);
            if (!path.empty()) {
                targetSize = GetImageTargetPixelSize(image);
            }
        }

        if (path != tracked.appliedPath || targetSize != tracked.appliedSize ||
            (!path.empty() && !tracked.storyboard)) {
            RevertImage(tracked);
            if (!path.empty()) {
                if (auto bitmap = GetBitmap(path, targetSize)) {
                    ApplyImage(tracked, image, bitmap, path, targetSize);
                    Wh_Log(L"Applied '%s' (%upx) to a %s", path.c_str(),
                           targetSize, winrt::get_class_name(container).c_str());
                }
            }
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
    g_evaluating = false;
}

void UntrackImage(InstanceHandle handle) {
    auto it = g_trackedImages.find(handle);
    if (it == g_trackedImages.end()) {
        return;
    }

    auto tracked = std::move(it->second);
    g_trackedImages.erase(it);

    RevertImage(tracked);

    try {
        if (auto image = tracked.image.get()) {
            image.UnregisterPropertyChangedCallback(wuxc::Image::SourceProperty(),
                                                    tracked.sourceCallbackToken);
        }
        if (auto container = tracked.container.get()) {
            container.UnregisterPropertyChangedCallback(
                wux::Automation::AutomationProperties::NameProperty(),
                tracked.nameCallbackToken);
            container.DataContextChanged(tracked.dataContextToken);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void OnImageAdded(InstanceHandle handle, wuxc::Image const& image) {
    if (g_trackedImages.contains(handle)) {
        EvaluateTrackedImage(handle);
        return;
    }

    auto container = FindContainer(image);
    if (!container) {
        return;
    }

    // Badges and similar decorations sit next to the icon.
    std::wstring imageName(image.Name());
    if (ContainsI(imageName, L"badge") || ContainsI(imageName, L"overlay")) {
        return;
    }

    TrackedImage tracked;
    tracked.image = winrt::make_weak(image);
    tracked.container = winrt::make_weak(container);

    // The callbacks capture only the handle, so they keep nothing alive.
    tracked.sourceCallbackToken = image.RegisterPropertyChangedCallback(
        wuxc::Image::SourceProperty(),
        [handle](auto const&, auto const&) { EvaluateTrackedImage(handle); });
    tracked.nameCallbackToken = container.RegisterPropertyChangedCallback(
        wux::Automation::AutomationProperties::NameProperty(),
        [handle](auto const&, auto const&) {
            EvaluateTrackedImage(handle);
            QueueEvaluation(handle);
        });
    tracked.dataContextToken =
        container.DataContextChanged([handle](auto const&, auto const&) {
            EvaluateTrackedImage(handle);
            QueueEvaluation(handle);
        });

    g_trackedImages.emplace(handle, std::move(tracked));

    {
        std::wstring automationId;
        auto names = GetContainerNames(container, &automationId);
        Wh_Log(L"Image '%s' in %s '%s' (id '%s')", imageName.c_str(),
               winrt::get_class_name(container).c_str(),
               names.empty() ? L"" : names[0].c_str(), automationId.c_str());
    }

    EvaluateTrackedImage(handle);
    // The item's labels can still be filled in after the image is added.
    QueueEvaluation(handle);
}

void OnElementRemoved(InstanceHandle handle) {
    g_pendingEvaluations.erase(handle);
    UntrackImage(handle);
}

void ReevaluateAllImages() {
    g_bitmapCache.clear();
    std::vector<InstanceHandle> handles;
    handles.reserve(g_trackedImages.size());
    for (const auto& [handle, tracked] : g_trackedImages) {
        handles.push_back(handle);
    }
    for (InstanceHandle handle : handles) {
        EvaluateTrackedImage(handle);
    }
}

void InitializeStartMenuThread() {
    DWORD expected = 0;
    if (!g_xamlThreadId.compare_exchange_strong(expected, GetCurrentThreadId())) {
        return;
    }

    HRESULT hr = InjectWindhawkTAP();
    Wh_Log(L"Injected into the Start menu: %08X", hr);
}

// Runs on the XAML thread. Returns the watcher, to be released by the caller
// once no thread can still be inside it.
winrt::com_ptr<VisualTreeWatcher> UninitializeStartMenuThread() {
    auto watcher = ExchangeVisualTreeWatcher(nullptr);
    if (watcher) {
        watcher->UnadviseVisualTreeChange();
    }

    StopDeferredWork();
    g_pendingEvaluations.clear();

    std::vector<InstanceHandle> handles = std::move(g_pendingReleases);
    g_pendingReleases.clear();
    for (const auto& [handle, tracked] : g_trackedImages) {
        handles.push_back(handle);
    }
    while (!g_trackedImages.empty()) {
        UntrackImage(g_trackedImages.begin()->first);
    }

    if (watcher) {
        std::sort(handles.begin(), handles.end());
        handles.erase(std::unique(handles.begin(), handles.end()), handles.end());
        for (InstanceHandle handle : handles) {
            watcher->ReleaseDiagnosticsReference(handle);
        }
    }

    g_bitmapCache.clear();
    g_xamlThreadId = 0;
    return watcher;
}

// Any window of a thread, for waiting on it.
HWND FindThreadWindow(DWORD threadId) {
    HWND hWnd = nullptr;
    EnumThreadWindows(
        threadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            *reinterpret_cast<HWND*>(lParam) = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&hWnd));
    if (hWnd) {
        return hWnd;
    }

    while ((hWnd = FindWindowEx(HWND_MESSAGE, hWnd, nullptr, nullptr))) {
        if (GetWindowThreadProcessId(hWnd, nullptr) == threadId) {
            return hWnd;
        }
    }
    return nullptr;
}

// XAML calls the watcher without holding a reference, so a thread can still be
// inside a call after the unadvise. A thread which processed a message sent
// afterwards is past it.
void ReleaseUnadvisedVisualTreeWatcher(winrt::com_ptr<VisualTreeWatcher> watcher) {
    if (!watcher) {
        return;
    }

    for (DWORD threadId : watcher->GetCallbackThreadIds()) {
        HWND hWnd = FindThreadWindow(threadId);
        DWORD processId = 0;
        if (hWnd && GetWindowThreadProcessId(hWnd, &processId) &&
            processId == GetCurrentProcessId()) {
            SendMessageTimeout(hWnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 5000,
                               nullptr);
        }
    }
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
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
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param = (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param{proc, procParam};
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);
    UnhookWindowsHookEx(hook);
    return true;
}

HWND GetCoreWnd() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD processId = 0;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &processId) &&
                processId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

void OnWindowCreated(HWND hWnd, LPCWSTR lpClassName) {
    bool textualClassName = ((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xffff) != 0;
    if (textualClassName &&
        _wcsicmp(lpClassName, L"Windows.UI.Core.CoreWindow") == 0) {
        Wh_Log(L"Start menu window created");
        InitializeStartMenuThread();
    }
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD dwExStyle,
                                           LPCWSTR lpClassName,
                                           LPCWSTR lpWindowName,
                                           DWORD dwStyle,
                                           int X,
                                           int Y,
                                           int nWidth,
                                           int nHeight,
                                           HWND hWndParent,
                                           HMENU hMenu,
                                           HINSTANCE hInstance,
                                           PVOID lpParam,
                                           DWORD dwBand);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD dwExStyle,
                                    LPCWSTR lpClassName,
                                    LPCWSTR lpWindowName,
                                    DWORD dwStyle,
                                    int X,
                                    int Y,
                                    int nWidth,
                                    int nHeight,
                                    HWND hWndParent,
                                    HMENU hMenu,
                                    HINSTANCE hInstance,
                                    PVOID lpParam,
                                    DWORD dwBand) {
    HWND hWnd = CreateWindowInBand_Original(dwExStyle, lpClassName, lpWindowName,
                                            dwStyle, X, Y, nWidth, nHeight,
                                            hWndParent, hMenu, hInstance,
                                            lpParam, dwBand);
    if (hWnd) {
        OnWindowCreated(hWnd, lpClassName);
    }
    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD dwExStyle,
                                             LPCWSTR lpClassName,
                                             LPCWSTR lpWindowName,
                                             DWORD dwStyle,
                                             int X,
                                             int Y,
                                             int nWidth,
                                             int nHeight,
                                             HWND hWndParent,
                                             HMENU hMenu,
                                             HINSTANCE hInstance,
                                             PVOID lpParam,
                                             DWORD dwBand,
                                             DWORD dwTypeFlags);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD dwExStyle,
                                      LPCWSTR lpClassName,
                                      LPCWSTR lpWindowName,
                                      DWORD dwStyle,
                                      int X,
                                      int Y,
                                      int nWidth,
                                      int nHeight,
                                      HWND hWndParent,
                                      HMENU hMenu,
                                      HINSTANCE hInstance,
                                      PVOID lpParam,
                                      DWORD dwBand,
                                      DWORD dwTypeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
    if (hWnd) {
        OnWindowCreated(hWnd, lpClassName);
    }
    return hWnd;
}

bool HookStartMenu() {
    HMODULE user32 =
        LoadLibraryEx(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (user32) {
        if (auto p = (CreateWindowInBand_t)GetProcAddress(user32, "CreateWindowInBand")) {
            WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook,
                                           &CreateWindowInBand_Original);
        }
        if (auto p = (CreateWindowInBandEx_t)GetProcAddress(user32,
                                                            "CreateWindowInBandEx")) {
            WindhawkUtils::SetFunctionHook(p, CreateWindowInBandEx_Hook,
                                           &CreateWindowInBandEx_Original);
        }
    }

    HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
    WindhawkUtils::SetFunctionHook(
        (RegOpenKeyExW_t)GetProcAddress(kernelBase, "RegOpenKeyExW"),
        RegOpenKeyExW_Hook, &RegOpenKeyExW_Original);
    WindhawkUtils::SetFunctionHook(
        (RegQueryValueExW_t)GetProcAddress(kernelBase, "RegQueryValueExW"),
        RegQueryValueExW_Hook, &RegQueryValueExW_Original);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Applying settings

void RefreshUi() {
    if (g_target == Target::Explorer) {
        RefreshTaskbarIcons();
        return;
    }

    HWND coreWnd = GetCoreWnd();
    if (coreWnd) {
        RunFromWindowThread(coreWnd, [](PVOID) { ReevaluateAllImages(); }, nullptr);
    }
}

// Looking the names up can take a moment, and at sign-in the shell may not be
// ready yet, so it's done on its own thread. Rules given as an AppUserModelID
// work right away.
std::thread g_resolveThread;

void StopResolving() {
    if (g_resolveThread.joinable()) {
        g_resolveThread.join();
    }
}

void LoadAndApplySettings() {
    StopResolving();

    auto settings = ReadSettings();
    PublishSettings(std::make_shared<Settings>(*settings));
    ClearIconCache();

    g_resolveThread = std::thread([settings] {
        HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        ResolveRules(*settings);
        if (!g_unloading && g_target == Target::Explorer) {
            SyncStartMenuBridge(*settings);
        }
        if (SUCCEEDED(hr)) {
            CoUninitialize();
        }

        if (g_unloading) {
            return;
        }

        PublishSettings(settings);
        RefreshUi();
    });
}

////////////////////////////////////////////////////////////////////////////////
// Mod lifecycle

BOOL Wh_ModInit() {
    Wh_Log(L">");

    WCHAR path[MAX_PATH];
    DWORD length = GetModuleFileName(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) {
        return FALSE;
    }
    PCWSTR fileName = wcsrchr(path, L'\\');
    fileName = fileName ? fileName + 1 : path;
    g_target = _wcsicmp(fileName, L"StartMenuExperienceHost.exe") == 0
                   ? Target::StartMenu
                   : Target::Explorer;

    if (g_target == Target::Explorer) {
        if (!HookTaskbarSymbols()) {
            return FALSE;
        }
    } else {
        HookStartMenu();
    }

    LoadAndApplySettings();
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_target == Target::StartMenu) {
        if (HWND coreWnd = GetCoreWnd()) {
            RunFromWindowThread(
                coreWnd, [](PVOID) { InitializeStartMenuThread(); }, nullptr);
        }
    } else {
        // Icons loaded before the hooks were set.
        RefreshTaskbarIcons();
    }
}

// Called while the hooks are still in place, which the taskbar refresh needs:
// the refresh request is handled by the task band window procedure hook.
void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;
    StopResolving();

    if (g_target == Target::Explorer) {
        // The icon hooks now pass the original icons through.
        RefreshTaskbarIcons();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    g_unloading = true;
    StopResolving();

    if (g_target == Target::Explorer) {
        return;
    }

    winrt::com_ptr<VisualTreeWatcher> watcher;
    if (HWND coreWnd = GetCoreWnd()) {
        RunFromWindowThread(
            coreWnd,
            [](PVOID param) {
                *static_cast<winrt::com_ptr<VisualTreeWatcher>*>(param) =
                    UninitializeStartMenuThread();
            },
            &watcher);
    }
    if (!watcher) {
        watcher = ExchangeVisualTreeWatcher(nullptr);
        if (watcher) {
            watcher->UnadviseVisualTreeChange();
        }
    }
    ReleaseUnadvisedVisualTreeWatcher(std::move(watcher));
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadAndApplySettings();
    RefreshUi();
}
