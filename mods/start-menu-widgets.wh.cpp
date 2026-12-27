// ==WindhawkMod==
// @id              start-menu-widgets
// @name            Start Menu Widgets
// @description     Add custom and native Windows widgets to the Start menu, including music controls, weather, system stats, photos, and timers.
// @version         1.0.0
// @author          mayanksh3khar
// @github          https://github.com/mayanksh3khar
// @include         StartMenuExperienceHost.exe
// @include         windhawk.exe
// @compilerOptions -lbcrypt -lole32 -loleaut32 -lruntimeobject -lcomctl32 -lwinmm -lshell32 -lgdi32 -ldwmapi -lwinhttp -lpdh -ldxgi -ladvapi32 -lws2_32 -lusp10 -ldwrite -lpowrprof -luuid -DWIN32_LEAN_AND_MEAN
// @license         GPL-3.0-or-later
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Start Menu Widgets

Build your own Start menu layout with **20 custom widgets** and **native Windows widgets**. Keep your tasks, music controls, and PC stats together.

**Compatibility** — Successfully tested only on Windows 11 26H2 (x64).

## Previews

**Dark mode**

![Start menu widget grid in dark mode](https://raw.githubusercontent.com/mayanksh3khar/start-menu-windhawk-mod/refs/heads/main/screenshots/Screenshot%202026-12-17%20231854.png)

**Light mode**

![Start menu widget grid in light mode](https://raw.githubusercontent.com/mayanksh3khar/start-menu-windhawk-mod/refs/heads/main/screenshots/Screenshot%202026-12-17%20231914.png)

## Set up your layout

1. Open Start and select **Edit widgets** next to the **Widgets** heading.
2. Choose a grid size, add widgets, and arrange the tiles.
3. Select **Done** to keep your layout.

## Custom widgets

### Everyday essentials

- **Profile** shows your Windows account picture and name. Select it to open account settings.
- **Weather** shows the temperature, conditions, sunrise and sunset. Enable online weather in the mod settings to get started.
- **Clock** shows the current time.
- **Quick launch** opens apps you've used recently.
- **Quick Toggle** gives you controls for Wi-Fi, Bluetooth, dark mode, and more.

### Tasks and focus

- **Notes** lets you jot down ideas and edit them right in Start.
- **To-Do** keeps your tasks on this PC. Select **+**, type a task, then press **Enter** or select the check mark.
- **Clipboard history** lets you reuse items you've copied recently.
- **Timer** counts down from a time you set.
- **Stopwatch** tracks elapsed time. Pause, resume, or reset it as needed.
- **Pomodoro Timer** pairs 25 minutes of focus with a 5-minute break. Every fourth break lasts 15 minutes. Pause to access **Reset**.

### Music and audio

- **Music** shows what's playing. Pause, resume, or skip tracks.
- **Lyrics** displays each line in time with the music.
- **Audio Mixer** controls the overall volume and each app's volume. Pin favorite apps to the top or switch audio outputs.

> **Lyrics setup** requires Spotify desktop with Spicetify and the ivLyrics overlay enabled.
>
> **Switching audio outputs** changes the Windows default for both playback and calls.

### Photos and wallpaper

- **Photos** displays pictures from your PC. Hover over the widget and select the pencil to choose a folder.
- **Wallpaper** lets you browse Wallhaven or a local folder and set an image as your desktop background.

### PC performance

Windhawk runs a separate helper process for PC stats and the Photos and Wallpaper folder pickers. It starts and stops with the mod.

- **CPU** shows how busy your processor is.
- **GPU** shows how busy your graphics processor is.
- **RAM** shows how much memory your PC is using.
- **Network** shows current download and upload speeds.

## Native Windows widgets (optional)

Custom widgets need no extra setup. For native widgets such as **Phone Link**, disable the mod and install the two x64 libraries below.

### Install with PowerShell

[Review the installer](https://github.com/mayanksh3khar/start-menu-windhawk-mod/blob/c4e942741ac5aec09893545b745fdd4c961e2338/scripts/install-adaptive-cards.ps1), then run this command in 64-bit PowerShell and approve the administrator prompt.

```powershell
iex (irm 'https://raw.githubusercontent.com/mayanksh3khar/start-menu-windhawk-mod/c4e942741ac5aec09893545b745fdd4c961e2338/scripts/install-adaptive-cards.ps1')
```

The installer checks each DLL's SHA-256 hash and Microsoft signature. Wait for **Adaptive Cards installed**. If the destination already exists, follow the removal steps before reinstalling.

### Install manually

1. Download [AdaptiveCards.ObjectModel.Uwp 1.2.3](https://www.nuget.org/packages/AdaptiveCards.ObjectModel.Uwp/1.2.3) and [AdaptiveCards.Rendering.Uwp 3.2.9](https://www.nuget.org/packages/AdaptiveCards.Rendering.Uwp/3.2.9) from NuGet. Rename each `.nupkg` to `.zip` and extract it.
2. From each package's `runtimes\win10-x64\native` folder, copy just the matching DLL to a new folder named `StartMenuWidgets.AdaptiveCards` under `%ProgramFiles%`. Use a copy, not a move, so the files inherit the protected folder permissions.
3. In an administrator PowerShell window, set the owner of the new folder and both files to Administrators.

```powershell
$dir = Join-Path $env:ProgramFiles 'StartMenuWidgets.AdaptiveCards'
icacls $dir /setowner '*S-1-5-32-544'
icacls "$dir\AdaptiveCards.ObjectModel.Uwp.dll" /setowner '*S-1-5-32-544'
icacls "$dir\AdaptiveCards.Rendering.Uwp.dll" /setowner '*S-1-5-32-544'
```

The mod checks ownership, permissions and exact file hashes before loading. If these checks fail, use the installer above.

### Add and remove widgets

Re-enable the mod and choose **Edit widgets** > **Native Widgets**. Choose a widget and select **Done** to register it with Windows. **Discard** cancels the edit.

Remove a native widget and select **Done** to request deletion of its Windows widget instance. Copies share an instance until you remove the last copy. Each time the mod unloads normally, it asks Windows to delete its native widget instances and releases the Adaptive Cards libraries when safe. This can happen during updates, reloads, disabling, uninstalling or exiting Windhawk. The next time the mod loads, it recreates widgets from the saved layout. Provider-specific settings may reset. Windows may retain instances if the service is unavailable or deletion fails.

### Remove or reinstall the libraries

Disable or uninstall the mod first. Open **PowerShell as administrator** and run these commands together. They briefly close Start and delete the entire `StartMenuWidgets.AdaptiveCards` folder.

```powershell
Set-Location -LiteralPath $env:ProgramFiles -ErrorAction Stop
Stop-Process -Name StartMenuExperienceHost -Force
Remove-Item -LiteralPath "$env:ProgramFiles\StartMenuWidgets.AdaptiveCards" -Recurse -Force
Start-Process "$env:windir\SystemApps\Microsoft.Windows.StartMenuExperienceHost_cw5n1h2txyewy\StartMenuExperienceHost.exe"
```

To reinstall, repeat either installation method.

## Privacy and network usage

- **Weather is off by default.** Turn on **Enable online weather** and enter a city, or allow IP location. If you enter a city, only Open-Meteo receives the city name for lookup. With an empty city and IP location enabled, ipwho.is estimates your location from your IP address. Open-Meteo receives the resulting coordinates for forecasts and air quality. Weather icons load from a pinned Microsoft Fluent Emoji commit via jsDelivr (`cdn.jsdelivr.net`). The 400px-wide backgrounds load from a pinned commit in the author’s GitHub repository (`raw.githubusercontent.com`). The mod downloads images only as needed by visible Weather tiles and reuses cached copies.
- **Weather refreshes** when its tile is visible and cached data is stale. The default interval is 15 minutes. Location is reused for up to six hours. Failed requests can retry after a minute. Requests already in progress may finish after Start closes.
- **Wallpaper** starts in local mode. Use the source button to opt into Wallhaven. Online mode requests image lists and previews while browsing, advances about once a minute while visible, and downloads a full image when you select **Apply**. Your source choice is saved.
- **Music and Lyrics** can display Spotify artwork. The ivLyrics listener receives lyrics and playback updates on this PC while a lyrics view is visible. If you set a forwarding port, the listener and local desktop relay also run when Start is closed. The default listener is 127.0.0.1 on port 15000. Set the forwarding port to 0 to stop background forwarding.
- **CPU temperature** requests sensor data from your configured LibreHardwareMonitor URL at most once every two seconds while the CPU tile is visible. Leave the URL blank to disable it.
- **Native widgets** use the Windows Widgets service. Providers can supply remote images and links. Native card `Action.OpenUrl` buttons open only HTTP and HTTPS links. The mod blocks other protocols and logs only the scheme name for troubleshooting. The installer downloads libraries from NuGet. The PowerShell command and the previews above use GitHub. Online services can see your IP address when you connect.
- **Quick launch** tracks newly opened app windows while the widget is in your saved layout, even when Start is closed. It keeps up to 16 recent apps locally. Remove the widget and select **Done** to stop tracking. Your existing history is kept.

## Local storage

Windhawk's mod storage is shared across Windows accounts. The mod separates layouts, folder choices and preferences by Windows account ID (SID). These settings remain in shared Windhawk storage and may be accessible to other accounts.

The mod uses Windows file permissions to protect **notes.json**, **tasks.json**, Quick Launch history, cached app icons and downloaded wallpapers under `Users/<SID>/`. Use a drive that supports Windows permissions, such as NTFS. If the mod cannot verify the folder's owner or permissions, it skips the affected storage operations. Quick Launch only launches packaged apps or existing local desktop executables.

All accounts share the weather image cache in **Weather/Icons** and **Weather/Backgrounds** under the mod storage folder. All 18 images together use about 522 KiB. To refresh an image, disable the mod and delete its cached copy. The mod downloads it again when needed. Forecasts and air quality still require an internet connection.

Downloaded desktop backgrounds go in **Users/<SID>/Wallpaper**. Before uninstalling, save any notes, tasks or backgrounds you want to keep and switch Windows to a background outside the mod folder.

## Changes to Windows settings

Quick Toggle can change Wi-Fi, Bluetooth, airplane mode, dark mode, the power plan, mute and audio output. **Night light** directly updates the current user’s Windows CloudStore registry data on recognized formats. Audio Mixer can change app volumes. Selecting an output in either widget changes the Windows default for multimedia, system sounds and communications. **Apply** changes your desktop wallpaper. These choices remain in effect after you disable or uninstall the mod.

**Recycle Bin** requires a second click within four seconds to empty it. This permanently removes the items in the bin.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- smoothAnimation: true
  $name: Smooth animation
  $description: May cause high GPU usage while the Start menu is open.
- lyrics:
  - port: 15000
    $name: Widget listening port
    $description: Set the same port in the Spotify ivLyrics overlay output settings.
  - forwardPort: 0
    $name: Forward to desktop overlay port
    $description: Forward even when Music and Lyrics are unloaded. Enter the standalone overlay's local port (1024-65535, for example 15001). Use a different port from the widget. Set to 0 to disable forwarding.
    #! $min: 0
    #! $max: 65535
  - previous: 1
    $name: Previous lines
  - next: 1
    $name: Next lines
  - musicPrevious: 1
    $name: Previous lines in Music widget (2×2)
    #! $min: 0
    #! $max: 10
  - musicNext: 1
    $name: Next lines in Music widget (2×2)
    #! $min: 0
    #! $max: 10
  - karaoke: true
    $name: Animate timed words
  - size: 14
    $name: Font size
  - family: Segoe UI
    $name: Font family
    #! $format: fontFamily
  - style: Bold
    $name: Font style
    $description: On Windhawk 1.7, type a style such as Bold. On 2.0, save the font family and reopen the list to select a style.
    #! $dynamicSelect: true
  - inactiveOpacity: 50
    $name: Inactive lyric opacity (%)
    #! $min: 0
    #! $max: 100
    #! $format: slider
  $name: Spotify lyrics
  $description: Requires Spotify desktop with Spicetify and ivLyrics installed, overlay output enabled.
- networkAdapter: ""
  $name: Network adapter filter
  $description: Leave empty to add up all physical adapters. Otherwise enter part of an adapter name, for example I211 or Wi-Fi.
- gpuName: ""
  $name: GPU name filter
  $description: Leave empty to use the GPU with the most dedicated memory. Otherwise enter part of its name, for example 6800.
- lhmUrl: ""
  $name: LibreHardwareMonitor data URL (optional)
  $description: While the CPU tile is visible, read temperatures from a trusted endpoint such as http://localhost:8085/data.json. Leave blank to disable.
- weatherEnabled: false
  $name: Enable online weather
  $description: Fetch forecasts and air quality when the Weather tile is visible. Set a city or allow IP location below.
- city: ""
  $name: Weather city
  $description: Send this city to Open-Meteo instead of using IP location.
- weatherUseIp: false
  $name: Allow approximate location from IP
  $description: Only when weather is enabled and the city is blank. Uses ipwho.is to estimate your location.
- units: celsius
  $name: Temperature unit
  $options:
  - celsius: Celsius
  - fahrenheit: Fahrenheit
- aqiStandard: us
  $name: Air quality scale
  $options:
  - us: US AQI
  - european: European AQI
- refreshMinutes: 15
  $name: Weather refresh interval (minutes)
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <windows.h>
#include <tlhelp32.h>
#include <windhawk_utils.h>
#include <dwrite.h>
#undef GetCurrentTime


#include <winstring.h>
#include <inspectable.h>


#include <pdh.h>
#include <pdhmsg.h>
#include <dxgi.h>
#include <sddl.h>
#include <aclapi.h>
#include <bcrypt.h>
#include <winhttp.h>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Data.Xml.Dom.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <winrt/Windows.Security.Cryptography.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Documents.h>

#include <mmsystem.h>
#include <future>
#include <shlobj.h>
#include <shobjidl.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audiopolicy.h>
#include <functiondiscoverykeys_devpkey.h>
#include <powrprof.h>
#include <winrt/Windows.Devices.Radios.h>

#ifdef small
#undef small   // rpcndr.h macro; the media code has a variable with that name
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <random>
#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <deque>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <functional>
#include <initializer_list>
#include <map>
#include <sstream>
#include <iomanip>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <memory>
#include <mutex>
#include <condition_variable>
#include <usp10.h>
#include <optional>
#include <set>
#include <string>
#include <thread>
#include <utility>
#include <vector>

using namespace winrt;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Core;
using namespace winrt::Windows::ApplicationModel::Core;

static std::atomic<bool> g_stop{false};
static std::atomic<bool> g_smoothAnimation{true};

// Host process exit skips Wh_ModUninit. Never join workers or release UI/COM
// resources from CRT teardown. Normal unload still drains each owner explicitly.
static void JoinWorker(std::optional<std::thread>& worker) {
    if (worker && worker->joinable()) worker->join();
    worker.reset();
}

// Keep event sources weak so rebuilding a tile can still release it.
namespace lifetime {
using Cleanup = std::function<void()>;
struct Subscription {
    weak_ref<Windows::Foundation::IInspectable> source;
    std::function<void(Windows::Foundation::IInspectable const&)> remove;
};
static thread_local std::vector<Subscription> subscriptions;
static thread_local std::vector<Cleanup> sections;
struct TileCleanup {
    weak_ref<FrameworkElement> owner;
    Cleanup stop;
};
static thread_local std::vector<TileCleanup> tileCleanups;
static void TrackTile(FrameworkElement const& owner, Cleanup stop) {
    tileCleanups.push_back({make_weak(owner),std::move(stop)});
}
static thread_local std::vector<weak_ref<MenuFlyout>> menus;
static std::mutex jobsLock;
[[clang::no_destroy]] static std::vector<std::future<void>> jobs;
static void Track(std::future<void> job) {
    std::lock_guard lock(jobsLock);
    jobs.push_back(std::move(job));
}

template<class T, class Connect>
static auto Event(T source, Connect connect) {
    return [source,connect](auto handler) {
        auto weak = weak_ref<Windows::Foundation::IInspectable>(source);
        auto token = connect(source, std::move(handler));
        subscriptions.push_back({weak, [connect,token](auto const& object) {
            auto target = object.template as<T>();
            if constexpr (std::is_same_v<T, DispatcherTimer>) target.Stop();
            connect(target, token);
        }});
        return token;
    };
}
// Use the matching WinRT add/remove overloads for each event.
#define WIDGET_EVENT(source, name) lifetime::Event(source, [](auto const& object, auto value) { \
    return object.name(std::move(value)); })

// Composition batches need not support WinRT weak references. Keep each
// batch alive until completion, and revoke pending callbacks before unload.
struct BatchSubscription {
    Windows::UI::Composition::CompositionScopedBatch batch{nullptr};
    event_token token{};
    void Disconnect() {
        if (batch) {
            batch.Completed(token);
            batch=nullptr;
        }
    }
};
static thread_local std::vector<std::shared_ptr<BatchSubscription>> batches;

template<class Handler>
static void EndBatch(Windows::UI::Composition::CompositionScopedBatch const& batch,
                     Handler complete) {
    auto entry=std::make_shared<BatchSubscription>();
    batches.push_back(entry);
    try {
        entry->token=batch.Completed([weak=std::weak_ptr{entry},complete](auto&&,auto&&){
            auto current=weak.lock();
            if (!current || !current->batch) return;
            current->Disconnect();
            if (g_stop) return;
            try { complete(); } catch (...) {}
        });
        entry->batch=batch;
        batch.End();
        return;
    } catch (...) {
        entry->Disconnect();
    }
    complete();
}

static void Prune() {
    std::erase_if(tileCleanups, [](auto const& entry) {
        if (entry.owner.get()) return false;
        entry.stop();
        return true;
    });
    std::erase_if(batches, [](auto const& entry){ return !entry->batch; });
    std::erase_if(subscriptions, [](auto const& item){ return !item.source.get(); });
    std::erase_if(menus, [](auto const& menu){ return !menu.get(); });
    std::lock_guard lock(jobsLock);
    std::erase_if(jobs, [](auto& job){
        return job.wait_for(std::chrono::seconds(0)) == std::future_status::ready;
    });
}

static std::atomic<unsigned> pending{0};
struct Operation {
    Operation() { ++pending; }
    ~Operation() { --pending; }
};
} // namespace lifetime

// Per-XAML-thread visibility. Keep the callbacks on the tile, not the window,
// so resizing or removing a tile releases its timer and view state.
namespace startvisibility {
static thread_local bool visible=false;
static std::atomic<int> visibleWindows{0};
struct Binding {
    weak_ref<FrameworkElement> owner;
    std::function<void(bool)> change;
    bool running=false;
    void Set(bool enabled) {
        if (enabled==running) return;
        running=enabled;
        change(enabled);
    }
};
static thread_local std::vector<std::weak_ptr<Binding>> bindings;

static void Bind(FrameworkElement const& root,std::function<void(bool)> change) {
    auto item=std::make_shared<Binding>();
    item->owner=make_weak(root);
    item->change=std::move(change);
    bindings.push_back(item);
    WIDGET_EVENT(root,Loaded)([item](auto&&,auto&&){item->Set(visible && !g_stop);});
    WIDGET_EVENT(root,Unloaded)([item](auto&&,auto&&){item->Set(false);});
    if (root.IsLoaded() && visible && !g_stop) item->Set(true);
}

static void Poll(FrameworkElement const& root,DispatcherTimer const& timer,
                 std::function<void()> refresh) {
    WIDGET_EVENT(timer,Tick)([refresh](auto&&,auto&&){
        if (visible && !g_stop) refresh();
    });
    Bind(root,[timer,refresh](bool active) {
        if (!active) { timer.Stop(); return; }
        timer.Start();
        refresh();
    });
}

static void Set(bool active) {
    if (active==visible) return;
    visible=active;
    visibleWindows.fetch_add(active ? 1 : -1);
    std::erase_if(bindings,[](auto const& item){return item.expired();});
    auto snapshot=bindings;
    for (auto const& weak:snapshot) {
        try {
            if (auto item=weak.lock()) {
                auto root=item->owner.get();
                item->Set(active && !g_stop && root && root.IsLoaded());
            }
        } catch (...) { Wh_Log(L"Widget visibility change failed"); }
    }
}

// Publish background snapshots even while hidden, without scheduling XAML work.
template<class T> struct Latest {
    std::mutex lock;
    std::shared_ptr<T> value;
    void Store(std::shared_ptr<T> const& next) {
        std::lock_guard guard(lock);
        value=next;
    }
    std::shared_ptr<T> Get() {
        std::lock_guard guard(lock);
        return value;
    }
};
} // namespace startvisibility

// Start may have a working XAML window even when both view dispatcher
// properties return ERROR_NOT_FOUND. Ask the owning thread for its dispatcher.
// Only the Start worker probes HWNDs. No subclass stays installed between probes.
namespace startui {
static std::mutex lock;
static CoreDispatcher cached{nullptr};
static HWND owner=nullptr;
static UINT ProbeMessage() {
    static const UINT msg=RegisterWindowMessageW(L"Windhawk.StartMenuWidgets.GetDispatcher");
    return msg;
}
static LRESULT CALLBACK Probe(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,DWORD_PTR) {
    if (msg && msg==ProbeMessage()) {
        try {
            auto window=Window::Current();
            if (!window || !window.Content()) return 0;
            auto dispatcher=window.Dispatcher();
            if (!dispatcher) return 0;
            std::lock_guard guard(lock);
            cached=dispatcher;
            owner=hwnd;
            return 1;
        } catch (...) { return 0; }
    }
    return DefSubclassProc(hwnd,msg,wp,lp);
}
static CoreDispatcher Current() {
    std::lock_guard guard(lock);
    return cached;
}
static void Reset(CoreDispatcher const& expected) {
    std::lock_guard guard(lock);
    if (cached==expected) { cached=nullptr; owner=nullptr; }
}
static void Discover() {
    if (g_stop || !ProbeMessage()) return;
    {
        std::lock_guard guard(lock);
        if (cached && IsWindow(owner)) return;
        cached=nullptr;
        owner=nullptr;
    }
    // FindWindowEx also sees immersive windows omitted by EnumWindows.
    HWND hwnd=nullptr;
    while (!g_stop && (hwnd=FindWindowExW(nullptr,hwnd,L"Windows.UI.Core.CoreWindow",nullptr))) {
        DWORD pid=0;
        GetWindowThreadProcessId(hwnd,&pid);
        if (pid!=GetCurrentProcessId()) continue;
        if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd,Probe,0)) {
            continue;
        }
        SendMessageW(hwnd,ProbeMessage(),0,0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd,Probe);
        if (Current()) return;
    }
}
} // namespace startui

static void VisitStartViews(std::function<void()> callback,
                            CoreDispatcherPriority priority, bool drain=false,
                            bool discover=false) {
    using namespace winrt::Windows::System;
    auto dispatch=[&](CoreDispatcher const& dispatcher) {
        if (drain && dispatcher.HasThreadAccess()) callback();
        else {
            auto work=dispatcher.RunAsync(priority,[callback]{callback();});
            if (drain) work.get();
        }
    };
    if (auto cached=startui::Current()) {
        try { dispatch(cached); return; }
        catch (...) {
            if (discover) startui::Reset(cached);
        }
    }
    bool delivered=false;
    std::vector<CoreApplicationView> views;
    try {
        if (auto main=CoreApplication::MainView()) views.push_back(main);
    } catch (...) {}
    try {
        auto list=CoreApplication::Views();
        for (uint32_t i=0,n=list.Size(); i<n; ++i) {
            try {
                auto view=list.GetAt(i);
                if (view && std::find(views.begin(),views.end(),view)==views.end())
                    views.push_back(view);
            } catch (...) {}
        }
    } catch (...) {}
    for (auto const& view:views) {
        try {
            auto dispatcher=view.Dispatcher();
            if (dispatcher) {
                dispatch(dispatcher);
                delivered=true;
                continue;
            }
        } catch (...) {}
        try {
            auto queue=view.DispatcherQueue();
            if (!queue) {
                continue;
            }
            if (drain && queue.HasThreadAccess()) { callback(); continue; }
            auto level=priority==CoreDispatcherPriority::Low ?
                DispatcherQueuePriority::Low : DispatcherQueuePriority::Normal;
            if (drain) {
                // A discarded callback releases its promise and wakes the waiter.
                auto done=std::make_shared<std::promise<void>>();
                auto finished=done->get_future();
                if (queue.TryEnqueue(level,[callback,done] {
                    try { callback(); done->set_value(); }
                    catch (...) { done->set_exception(std::current_exception()); }
                })) {
                    done.reset();
                    finished.get();
                } else Wh_Log(L"Start queue closed during cleanup");
            } else if (queue.TryEnqueue(level,[callback]{callback();})) {
                delivered=true;
            }
        } catch (...) {}
    }
    if (!delivered && discover && !g_stop) {
        startui::Discover();
        if (auto cached=startui::Current()) {
            try { dispatch(cached); }
            catch (...) {
                startui::Reset(cached);
            }
        }
    }
}

// ---------- Layout ----------
static const double kTile = 156, kColumnGap = 28, kRowGap = 48;
static const int kCols = 4, kRows = 4;
static const wchar_t* kRootName = L"WH_WidgetsRoot";
static const wchar_t* kNs = L" xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/presentation\"";

// ---------- Helpers ----------

static std::wstring Tb(const wchar_t* name, const wchar_t* text, bool temp) {
    std::wstring s = LR"X(<TextBlock Name=")X";
    s += name;
    s += LR"X(" Text=")X";
    s += text;
    s += LR"X(" FontSize="10" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity="0.75" VerticalAlignment="Center")X";
    if (temp) s += LR"X( Margin="3,0,0,0")X";
    s += L" />";
    return s;
}

static std::wstring Info(const wchar_t* icon, const wchar_t* name, const wchar_t* text, bool second,
                         const wchar_t* tempName = nullptr, const wchar_t* temp = nullptr) {
    std::wstring s = second ? LR"X(<StackPanel Orientation="Horizontal" Margin="0,1,0,0">)X"
                            : LR"X(<StackPanel Orientation="Horizontal">)X";
    s += LR"X(<TextBlock Text=")X";
    s += icon;
    s += LR"X(" FontFamily="Segoe Fluent Icons" FontSize="10" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity="0.75" VerticalAlignment="Center" Margin="0,0,3,0" />)X";
    s += Tb(name, text, false);
    if (tempName) s += Tb(tempName, temp, true);
    s += L"</StackPanel>";
    return s;
}

// Shared template for NET / RAM / CPU / GPU tiles.
static std::wstring StatTile(const std::wstring& p, const wchar_t* title, const wchar_t* fill,
                             const wchar_t* line, const wchar_t* lightLine,
                             bool send, const std::wstring& line1,
                             const std::wstring& line2) {
    std::wstring s = LR"X(<Grid xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml">
<Grid.Resources>
 <ResourceDictionary>
  <ResourceDictionary.ThemeDictionaries>
   <ResourceDictionary x:Key="Default">
    <SolidColorBrush x:Key="StatsBackground" Color="#191919"/>
    <SolidColorBrush x:Key="StatsGrid" Color="#2C2C2C"/>
    <SolidColorBrush x:Key="StatsLine" Color=")X";
    s += line;
    s += LR"X("/>
    <SolidColorBrush x:Key="StatsFill" Color=")X";
    s += fill;
    s += LR"X("/>
   </ResourceDictionary>
   <ResourceDictionary x:Key="Light">
    <SolidColorBrush x:Key="StatsBackground" Color="#FAFAFA"/>
    <SolidColorBrush x:Key="StatsGrid" Color="#E4E4E4"/>
    <SolidColorBrush x:Key="StatsLine" Color=")X";
    s += lightLine;
    s += LR"X("/>
    <SolidColorBrush x:Key="StatsFill" Opacity="0.14" Color=")X";
    s += lightLine;
    s += LR"X("/>
   </ResourceDictionary>
  </ResourceDictionary.ThemeDictionaries>
 </ResourceDictionary>
</Grid.Resources>)X";
    s += LR"X(<Border Name=")X"; s += p;
    s += LR"X(Bg" CornerRadius="8" Background="{ThemeResource StatsBackground}" />)X";
    s += LR"X(<Viewbox Name="StatsRows" Stretch="Fill" IsHitTestVisible="False"><Canvas Width="152" Height="152"><Path Stroke="{ThemeResource StatsGrid}" StrokeThickness="1" Data="M0,19.5 H152 M0,38.5 H152 M0,57.5 H152 M0,76.5 H152 M0,95.5 H152 M0,114.5 H152 M0,133.5 H152" /></Canvas></Viewbox>)X";
    s += LR"X(<Canvas IsHitTestVisible="False"><Path Name="StatsTallRows" Stroke="{ThemeResource StatsGrid}" StrokeThickness="1"/></Canvas>)X";
    s += L"<Grid IsHitTestVisible=\"False\"><Canvas IsHitTestVisible=\"False\" Name=\"" + p + L"GridV\"><Path Name=\"StatsColumns\" Stroke=\"{ThemeResource StatsGrid}\" StrokeThickness=\"1\" Data=\"";
    // Cover a full scroll run even for a narrow tile (30 intervals wide).
    for (int x=19;x<=1200;x+=19)
        s += L"M"+std::to_wstring(x)+L".5,0 V400 ";
    s += L"\" /></Canvas>";
    s += LR"X(<Canvas Name=")X"; s += p;
    s += LR"X(Graph" IsHitTestVisible="False"><Polygon Name=")X"; s += p;
    s += LR"X(Fill" Fill="{ThemeResource StatsFill}" Points="0,152 0,150 152,150 152,152" /><Polyline Name=")X"; s += p;
    s += LR"X(Line" Stroke="{ThemeResource StatsLine}" StrokeThickness="1.5" StrokeLineJoin="Round" Points="0,150 152,150" />)X";
    if (send) {
        s += LR"X(<Polyline Name=")X"; s += p;
        s += LR"X(SendLine" Stroke="{ThemeResource StatsLine}" StrokeThickness="1.5" StrokeDashArray="2,2" StrokeLineJoin="Round" Points="0,151 152,151" />)X";
    }
    s += LR"X(</Canvas></Grid><Grid VerticalAlignment="Top" Margin="8,6,8,0" IsHitTestVisible="False"><Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions><StackPanel Grid.Column="0" HorizontalAlignment="Left" VerticalAlignment="Top">)X";
    s += line1;
    s += line2;
    s += LR"X(</StackPanel><TextBlock Grid.Column="1" Name=")X"; s += p;
    s += LR"X(Title" Text=")X"; s += title;
    s += LR"X(" FontSize="22" FontWeight="Normal" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" HorizontalAlignment="Right" VerticalAlignment="Top" Margin="8,0,0,0" /></Grid></Grid>)X";
    return s;
}

// ---------- Shared helpers for Stopwatch / Timer ----------
template <class T>
static T Get(FrameworkElement const& r, const wchar_t* n) { return r.FindName(n).try_as<T>(); }

static void Show(UIElement const& e, bool on) {
    e.Visibility(on ? Visibility::Visible : Visibility::Collapsed);
}

static std::wstring Btn(const wchar_t* name, const wchar_t* text, const wchar_t* bg, int col = -1) {
    std::wstring s = L"<Button Name=\""; s += name;
    s += L"\" Content=\""; s += text;
    s += L"\" Background=\""; s += bg;
    s += L"\" MinWidth=\"0\" MinHeight=\"0\" Height=\"28\" Padding=\"0\" CornerRadius=\"4\" BorderThickness=\"0\" FontSize=\"12\" HorizontalAlignment=\"Stretch\" VerticalAlignment=\"Bottom\"";
    if (col >= 0) s += L" Grid.Column=\"" + std::to_wstring(col) + L"\"";
    s += L" />";
    return s;
}

static std::wstring BtnPair(const wchar_t* name, const std::wstring& a, const std::wstring& b) {
    std::wstring s = L"<Grid Name=\""; s += name;
    s += LR"X(" VerticalAlignment="Bottom" ColumnSpacing="6" Visibility="Collapsed"><Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>)X";
    s += a; s += b; s += L"</Grid>";
    return s;
}

static const wchar_t* kTileOpen = LR"X(<Border CornerRadius="8" Background="#20888888" BorderBrush="#10000000" BorderThickness="1" Padding="10"><Grid>)X";
static const wchar_t* kNeutral = L"#33FFFFFF";

static std::wstring TimeHeader(const wchar_t* title) {
    return std::wstring(LR"X(<TextBlock HorizontalAlignment="Left" VerticalAlignment="Top" FontSize="13" FontWeight="Bold" Text=")X") + title + L"\" />";
}

// In portrait mode keep the original separators for live resizing while paused.
static void SetTimeText(TextBlock const& time, std::wstring value) {
    if (time.Tag()) {
        time.Tag(box_value(hstring(value)));
        for (auto& c : value)
            if (c == L':' || c == L'.') c = L'\n';
    }
    if (time.Text() != value.c_str()) time.Text(value);
}

static void LayoutTimeTile(FrameworkElement const& root, int width, int height) {
    auto face = Get<StackPanel>(root, L"TimeFace");
    if (!face) return;
    auto time = face.Children().GetAt(0).as<TextBlock>();
    bool tall = width == 1 && height > 1;
    double size = tall ? 52 : width == 1 ? 30 : height == 1 ? 40 : 68;
    auto raw = unbox_value_or<hstring>(time.Tag(), time.Text());
    time.Tag(tall ? box_value(raw) : nullptr);
    time.FontSize(size);
    time.LineStackingStrategy(tall ? LineStackingStrategy::BlockLineHeight : LineStackingStrategy::MaxHeight);
    time.LineHeight(tall ? 55 : 0);
    SetTimeText(time, std::wstring(raw));

    bool clock = time.Name() == L"ClockTime";
    double controls = tall ? 78 : 28;
    face.Margin({0,19,0,clock ? 0.0 : controls + 4});
    if (auto phase = Get<TextBlock>(root,L"Phase"))
        phase.FontSize(width == 1 && height == 1 ? 12 : 15);
    for (auto name : {L"SwLapText", L"TmNote"})
        if (auto note = Get<TextBlock>(root,name))
            note.Margin({0,0,0,controls + 3});
    if (auto setup = Get<StackPanel>(root,L"TmSetup")) {
        setup.Margin({0,22,0,controls + 6});
        for (auto name : {L"TmSecondsGroup", L"TmM5", L"TmP15"})
            Show(Get<UIElement>(root,name), width > 1);
    }
    for (auto name : {L"SwStart", L"TmStart", L"Start"})
        if (auto start = Get<Button>(root,name)) {
            start.Height(controls);
            start.FontSize(tall ? 16 : 12);
        }
    for (auto name : {L"SwRun", L"SwPaused", L"TmRun", L"Running", L"Paused"}) {
        auto pair = Get<Grid>(root,name);
        if (!pair) continue;
        pair.ColumnSpacing(tall ? 0 : 6);
        pair.RowSpacing(tall ? 6 : 0);
        pair.RowDefinitions().Clear();
        if (tall) {
            pair.RowDefinitions().Append(RowDefinition());
            pair.RowDefinitions().Append(RowDefinition());
        }
        pair.Height(controls);
        int index = 0;
        for (auto child : pair.Children()) {
            auto button = child.as<Button>();
            Grid::SetColumn(button,tall ? 0 : index);
            Grid::SetColumnSpan(button,tall ? 2 : 1);
            Grid::SetRow(button,tall ? index : 0);
            button.Height(tall ? 36 : 28);
            button.FontSize(tall ? 15 : 12);
            ++index;
        }
    }
}

// ---------- Stopwatch ----------
static std::wstring StopwatchWidget() {
    std::wstring s = kTileOpen;
    s += TimeHeader(L"Stopwatch");
    s += LR"X(<StackPanel Name="TimeFace" VerticalAlignment="Center"><TextBlock TextAlignment="Center" Name="SwTime" Text="00:00.00" FontSize="30" FontWeight="SemiBold" HorizontalAlignment="Center" VerticalAlignment="Center" /></StackPanel>)X";
    s += LR"X(<TextBlock Name="SwLapText" Visibility="Collapsed" FontSize="11" Opacity="0.7" HorizontalAlignment="Center" VerticalAlignment="Bottom" Margin="0,0,0,40" />)X";
    s += Btn(L"SwStart", L"START", kNeutral);
    s += BtnPair(L"SwRun",    Btn(L"SwLap",   L"Lap",    kNeutral, 0),  Btn(L"SwPause",  L"Pause",  kNeutral, 1));
    s += BtnPair(L"SwPaused", Btn(L"SwReset", L"Reset",  L"#B3A53838", 0), Btn(L"SwResume", L"Resume", L"#B3358A3A", 1));
    s += L"</Grid></Border>";
    return s;
}

struct SwState { int mode = 0; ULONGLONG t0 = 0, acc = 0, lapMark = 0; int laps = 0; };  // mode: 0 idle, 1 running, 2 paused

static std::wstring FmtSw(ULONGLONG ms) {
    wchar_t b[32];
    unsigned long long cs = (ms / 10) % 100, s = (ms / 1000) % 60, m = (ms / 60000) % 60, h = ms / 3600000;
    if (h) swprintf_s(b, L"%llu:%02llu:%02llu", h, m, s);
    else   swprintf_s(b, L"%02llu:%02llu.%02llu", m, s, cs);
    return b;
}

// Keep native timelines and their completion events. In timed mode sample
// the same curve at 16 ms intervals and hold each value until the next step.
enum class WidgetCurve { Linear, Out, InOut };
static Media::Animation::Timeline WidgetTween(double from, double to, int ms,
        WidgetCurve curve, bool layout=false) {
    using namespace Media::Animation;
    Duration duration{};
    duration.Type = DurationType::TimeSpan;
    duration.TimeSpan = std::chrono::milliseconds(ms);
    CubicEase ease;
    ease.EasingMode(curve == WidgetCurve::InOut ? EasingMode::EaseInOut : EasingMode::EaseOut);
    if (g_smoothAnimation) {
        DoubleAnimation anim;
        anim.From(from); anim.To(to); anim.Duration(duration);
        if (curve != WidgetCurve::Linear) anim.EasingFunction(ease);
        if (layout) {
            anim.EnableDependentAnimation(true);
            anim.FillBehavior(FillBehavior::Stop);
        }
        return anim;
    }
    DoubleAnimationUsingKeyFrames anim;
    anim.Duration(duration);
    if (layout) {
        anim.EnableDependentAnimation(true);
        anim.FillBehavior(FillBehavior::Stop);
    }
    for (int t=0;;t=std::min(ms,t+16)) {
        double p=double(t)/ms;
        DiscreteDoubleKeyFrame key;
        key.KeyTime({std::chrono::milliseconds(t)});
        if (curve == WidgetCurve::Out) p=1-(1-p)*(1-p)*(1-p);
        else if (curve == WidgetCurve::InOut)
            p=p<0.5 ? 4*p*p*p : 1-4*(1-p)*(1-p)*(1-p);
        key.Value(from+(to-from)*p);
        anim.KeyFrames().Append(key);
        if (t==ms) break;
    }
    return anim;
}
// Switch sources on the UI thread without resetting playback or stopwatch state.
struct WidgetAnimationClock : std::enable_shared_from_this<WidgetAnimationClock> {
    DispatcherTimer timer;
    event_token token{};
    bool smooth = false;
    int64_t lastFrame = -1;
    std::function<void()> draw;

    WidgetAnimationClock(int intervalMs, std::function<void()> callback)
        : draw(std::move(callback)) {
        timer.Interval(std::chrono::milliseconds(intervalMs));
    }
    void Stop() {
        if (!token.value) return;
        if (smooth) Media::CompositionTarget::Rendering(token);
        else {
            timer.Stop();
            timer.Tick(token);
        }
        token = {};
    }
    void Start() {
        bool requested = g_smoothAnimation.load();
        if (token.value && smooth == requested) return;
        Stop();
        smooth = requested;
        lastFrame = -1;
        auto onFrame = [weak=weak_from_this()](auto const&, Windows::Foundation::IInspectable const& args) {
            try {
                auto self = weak.lock();
                if (!self || !self->token.value || g_stop) return;
                if (self->smooth != g_smoothAnimation.load()) {
                    self->Start();
                    return;
                }
                if (self->smooth) {
                    auto frame = args.as<Media::RenderingEventArgs>().RenderingTime().count();
                    if (frame == self->lastFrame) return;
                    self->lastFrame = frame;
                }
                self->draw();
            } catch (...) {}
        };
        if (smooth) token = Media::CompositionTarget::Rendering(onFrame);
        else {
            token = timer.Tick(onFrame);
            timer.Start();
        }
    }
};

static void StyleTimerButtonHover(Button const& button) {
    auto base = button.Background().as<Media::SolidColorBrush>().Color();
    Media::SolidColorBrush hover;
    auto update = [base, hover](FrameworkElement const& element) {
        const int target = element.ActualTheme() == ElementTheme::Light ? 255 : 0;
        auto tint = [target](uint8_t channel) {
            return static_cast<uint8_t>((4 * channel + target) / 5);
        };
        hover.Color({base.A, tint(base.R), tint(base.G), tint(base.B)});
    };
    update(button);
    button.Resources().Insert(box_value(L"ButtonBackgroundPointerOver"), hover);
    WIDGET_EVENT(button, ActualThemeChanged)([update](FrameworkElement const& sender, auto&&) {
        update(sender);
    });
}

static void WireStopwatch(FrameworkElement const& r) {
    auto time = Get<TextBlock>(r, L"SwTime");
    auto lapTxt = Get<TextBlock>(r, L"SwLapText");
    auto bStart = Get<Button>(r, L"SwStart");
    auto gRun = Get<UIElement>(r, L"SwRun");
    auto gPaused = Get<UIElement>(r, L"SwPaused");
    auto bLap = Get<Button>(r, L"SwLap");
    auto bPause = Get<Button>(r, L"SwPause");
    auto bReset = Get<Button>(r, L"SwReset");
    auto bResume = Get<Button>(r, L"SwResume");
    if (!time || !lapTxt || !bStart || !gRun || !gPaused || !bLap || !bPause || !bReset || !bResume) return;

    StyleTimerButtonHover(bReset);
    StyleTimerButtonHover(bResume);

    auto st = std::make_shared<SwState>();
    auto elapsed = [st] { return st->acc + (st->mode == 1 ? GetTickCount64() - st->t0 : 0); };
    auto layout = [st,weak=make_weak(r)] {
        if (auto root=weak.get()) {
            Show(Get<Button>(root,L"SwStart"),st->mode == 0);
            Show(Get<Grid>(root,L"SwRun"),st->mode == 1);
            Show(Get<Grid>(root,L"SwPaused"),st->mode == 2);
        }
    };
    auto animation = std::make_shared<WidgetAnimationClock>(33, [weak=make_weak(time), elapsed] {
        if (auto label=weak.get()) SetTimeText(label, FmtSw(elapsed()));
    });
    auto startFrames = [animation, st] { if (st->mode == 1) animation->Start(); };
    auto stopFrames = [animation] { animation->Stop(); };
    startvisibility::Bind(r,[startFrames,stopFrames](bool active){
        if (active) startFrames(); else stopFrames();
    });
    lifetime::TrackTile(r,stopFrames);

    WIDGET_EVENT(bStart, Click)([=](auto&&, auto&&) {
        st->mode = 1; st->t0 = GetTickCount64(); st->acc = 0;
        startFrames(); layout();
    });
    WIDGET_EVENT(bPause, Click)([=](auto&&, auto&&) {
        st->acc = elapsed(); st->mode = 2;
        stopFrames(); SetTimeText(time, FmtSw(st->acc)); layout();
    });
    WIDGET_EVENT(bResume, Click)([=](auto&&, auto&&) {
        st->mode = 1; st->t0 = GetTickCount64();
        startFrames(); layout();
    });
    WIDGET_EVENT(bLap, Click)([=](auto&&, auto&&) {
        ULONGLONG e = elapsed();
        st->laps++;
        std::wstring t = L"Lap " + std::to_wstring(st->laps) + L"  " + FmtSw(e - st->lapMark);
        st->lapMark = e;
        lapTxt.Text(t);
        Show(lapTxt, true);
    });
    WIDGET_EVENT(bReset, Click)([=](auto&&, auto&&) {
        *st = SwState{};
        stopFrames();
        SetTimeText(time, L"00:00.00");
        lapTxt.Text(L"");
        Show(lapTxt, false);
        layout();
    });
    layout();
}

// ---------- Timer ----------
static std::wstring TimerWidget() {
    std::wstring s = kTileOpen;
    s += TimeHeader(L"Timer");
    // setup page
    s += LR"X(<StackPanel Name="TmSetup" VerticalAlignment="Center" Margin="0,22,0,34" Spacing="6">)X";
    s += LR"X(<StackPanel Orientation="Horizontal" HorizontalAlignment="Center" Spacing="16">)X";
    s += LR"X(<Grid Width="128" Height="30"><Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>)X";
    s += LR"X(<TextBox Name="TmMinutes" Text="15" Width="60" Height="30" MinHeight="0" Padding="4,3,4,3" FontSize="15" TextAlignment="Center" MaxLength="3" InputScope="Number" />)X";
    s += LR"X(<TextBlock Grid.Column="1" Text="min" FontSize="13" Opacity="0.8" VerticalAlignment="Center" Margin="8,0,0,0" />)X";
    s += LR"X(<StackPanel Grid.Column="2" VerticalAlignment="Center"><Button Name="TmUp" Width="26" Height="14" MinWidth="0" MinHeight="0" Padding="0" BorderThickness="0" Background="Transparent" FontFamily="Segoe Fluent Icons" FontSize="8" Content="&#xE70E;" /><Button Name="TmDown" Width="26" Height="14" MinWidth="0" MinHeight="0" Padding="0" BorderThickness="0" Background="Transparent" FontFamily="Segoe Fluent Icons" FontSize="8" Content="&#xE70D;" /></StackPanel></Grid>)X";
    s += LR"X(<Grid Name="TmSecondsGroup" Width="128" Height="30"><Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>)X";
    s += LR"X(<TextBox Name="TmSeconds" Text="0" Width="60" Height="30" MinHeight="0" Padding="4,3,4,3" FontSize="15" TextAlignment="Center" MaxLength="2" InputScope="Number" />)X";
    s += LR"X(<TextBlock Grid.Column="1" Text="sec" FontSize="13" Opacity="0.8" VerticalAlignment="Center" Margin="8,0,0,0" />)X";
    s += LR"X(<StackPanel Grid.Column="2" VerticalAlignment="Center"><Button Name="TmSecUp" Width="26" Height="14" MinWidth="0" MinHeight="0" Padding="0" BorderThickness="0" Background="Transparent" FontFamily="Segoe Fluent Icons" FontSize="8" Content="&#xE70E;" /><Button Name="TmSecDown" Width="26" Height="14" MinWidth="0" MinHeight="0" Padding="0" BorderThickness="0" Background="Transparent" FontFamily="Segoe Fluent Icons" FontSize="8" Content="&#xE70D;" /></StackPanel></Grid>)X";
    s += L"</StackPanel>";
    s += LR"X(<StackPanel Orientation="Horizontal" Spacing="6" HorizontalAlignment="Center"><Button Name="TmM5" Content="-5m" Width="54" Height="24" MinWidth="0" MinHeight="0" Padding="0" FontSize="11" CornerRadius="12" BorderThickness="0" Background="#33FFFFFF" /><Button Name="TmP5" Content="+5m" Width="54" Height="24" MinWidth="0" MinHeight="0" Padding="0" FontSize="11" CornerRadius="12" BorderThickness="0" Background="#33FFFFFF" /><Button Name="TmP10" Content="+10m" Width="54" Height="24" MinWidth="0" MinHeight="0" Padding="0" FontSize="11" CornerRadius="12" BorderThickness="0" Background="#33FFFFFF" /><Button Name="TmP15" Content="+15m" Width="54" Height="24" MinWidth="0" MinHeight="0" Padding="0" FontSize="11" CornerRadius="12" BorderThickness="0" Background="#33FFFFFF" /></StackPanel></StackPanel>)X";
    // running page (same size/position as the clock's time)
    s += LR"X(<StackPanel Name="TimeFace" VerticalAlignment="Center"><TextBlock TextAlignment="Center" Name="TmTime" Text="15:00" Visibility="Collapsed" FontSize="40" FontWeight="SemiBold" HorizontalAlignment="Center" VerticalAlignment="Center" /></StackPanel>)X";
    s += LR"X(<TextBlock Name="TmNote" Text="Time's up" Visibility="Collapsed" FontSize="12" Opacity="0.7" HorizontalAlignment="Center" VerticalAlignment="Bottom" Margin="0,0,0,34" />)X";
    s += Btn(L"TmStart", L"START", kNeutral);
    s += BtnPair(L"TmRun", Btn(L"TmStop", L"Stop", L"#B3A53838", 0), Btn(L"TmPlus", L"+1 min", kNeutral, 1));
    s += L"</Grid></Border>";
    return s;
}

struct TmState { int mode = 0; ULONGLONG end = 0; int flashN = 0; };   // mode: 0 setup, 1 running, 2 finished

static int TimerValue(int value, int maximum, int minimum = 0) {
    return value < minimum ? minimum : value > maximum ? maximum : value;
}

static void PlayAlarm() {
    wchar_t path[MAX_PATH];
    GetWindowsDirectoryW(path, MAX_PATH);
    wcscat_s(path, L"\\Media\\Alarm01.wav");
    // PlaySound goes to the default audio device chosen in Windows
    if (!PlaySoundW(path, nullptr, SND_FILENAME | SND_ASYNC | SND_NODEFAULT))
        MessageBeep(MB_ICONEXCLAMATION);
}
static void StopAlarm() { PlaySoundW(nullptr, nullptr, 0); }

static void NotifyTimerDone() {
    try {
        using namespace winrt::Windows::UI::Notifications;
        using namespace winrt::Windows::Data::Xml::Dom;
        XmlDocument doc;
        doc.LoadXml(L"<toast><visual><binding template=\"ToastGeneric\"><text>Timer</text><text>Time's up</text></binding></visual><audio silent=\"true\"/></toast>");
        ToastNotification toast(doc);
        auto n = ToastNotificationManager::CreateToastNotifier();
        if (n.Setting() != NotificationSetting::Enabled) {
            // Start menu host has no notification entry: borrow one that can show toasts
            n = ToastNotificationManager::CreateToastNotifier(
                L"{1AC14E77-02E7-4E5D-B744-2EB1AE5198B7}\\WindowsPowerShell\\v1.0\\powershell.exe");
        }
        n.Show(toast);
    } catch (...) {}
}

// Start's alphabetical app list can act on a key before it bubbles from the
// TextBox. Route simple typing at the window's XAML root, before that list.
static thread_local weak_ref<TextBox> activeWidgetEditor;
static thread_local weak_ref<UIElement> widgetInputRoot;

static void PreviewWidgetTyping(Input::KeyRoutedEventArgs const& e) {
    auto field = activeWidgetEditor.get();
    if (!field || e.Handled() || g_stop || !field.IsLoaded() || field.IsReadOnly() ||
        field.FocusState() == FocusState::Unfocused) return;
    auto focused = Input::FocusManager::GetFocusedElement(field.XamlRoot());
    if (focused != field) return;

    const UINT key = static_cast<UINT>(e.OriginalKey());
    if (key < VK_SPACE || key > 0xff || key == VK_PROCESSKEY || key == VK_PACKET) return;
    BYTE state[256]{};
    if (!GetKeyboardState(state) || ((state[VK_CONTROL] | state[VK_MENU] |
        state[VK_LWIN] | state[VK_RWIN]) & 0x80)) return;

    // Leave dead keys, IME composition and shortcuts to the native editor.
    // Flag 4 keeps the keyboard layout's pending dead-key state intact.
    auto layout = GetKeyboardLayout(0);
    if ((reinterpret_cast<ULONG_PTR>(layout) & 0xf0000000u) == 0xe0000000u) return;
    wchar_t chars[8]{};
    int count = ToUnicodeEx(key,e.KeyStatus().ScanCode,state,chars,8,4,layout);
    if (count != 1 || chars[0] < L' ' || chars[0] == 0x7f) return;

    e.Handled(true);
    const int start = field.SelectionStart();
    const int limit = field.MaxLength();
    if (limit > 0 && static_cast<int>(field.Text().size()) - field.SelectionLength() >= limit) return;
    field.SelectedText(hstring(chars,1));
    field.Select(start+1,0);
}

static void KeepTypingInWidget(TextBox const& field) {
    if (!field) return;
    WIDGET_EVENT(field, GotFocus)([](auto const& sender, auto&&) {
        auto editor = sender.template as<TextBox>();
        activeWidgetEditor = make_weak(editor);
        auto root = editor.XamlRoot().Content();
        if (!root || widgetInputRoot.get() == root) return;
        widgetInputRoot = make_weak(root);
        WIDGET_EVENT(root, PreviewKeyDown)([](auto&&, Input::KeyRoutedEventArgs const& e) {
            try { PreviewWidgetTyping(e); } catch (...) { Wh_Log(L"Widget text input failed"); }
        });
    });
    WIDGET_EVENT(field, LostFocus)([](auto const& sender, auto&&) {
        if (activeWidgetEditor.get() == sender.template as<TextBox>()) activeWidgetEditor = {};
    });
    WIDGET_EVENT(field, CharacterReceived)([](auto const&, Input::CharacterReceivedRoutedEventArgs const& e) {
        if (e.Character() >= 0x20) e.Handled(true);
    });
}

static void WireTimer(FrameworkElement const& r) {
    auto border = r.try_as<Border>();
    auto mins = Get<TextBox>(r, L"TmMinutes");
    auto setup = Get<UIElement>(r, L"TmSetup");
    auto time = Get<TextBlock>(r, L"TmTime");
    auto note = Get<UIElement>(r, L"TmNote");
    auto bStart = Get<Button>(r, L"TmStart");
    auto gRun = Get<UIElement>(r, L"TmRun");
    auto bStop = Get<Button>(r, L"TmStop");
    auto bPlus = Get<Button>(r, L"TmPlus");
    auto bUp = Get<Button>(r, L"TmUp");
    auto bDown = Get<Button>(r, L"TmDown");
    auto bP5 = Get<Button>(r, L"TmP5");
    auto bP10 = Get<Button>(r, L"TmP10");
    if (!border || !mins || !setup || !time || !note || !bStart || !gRun || !bStop || !bPlus || !bUp || !bDown || !bP5 || !bP10) return;
    StyleTimerButtonHover(bStop);

    auto st = std::make_shared<TmState>();
    DispatcherTimer tick;
    tick.Interval(std::chrono::milliseconds(200));

    // background flash (orange <-> normal), stops after ~15 s or when dismissed
    DispatcherTimer flash;
    flash.Interval(std::chrono::milliseconds(450));
    auto origBrush = border.Background();
    Media::SolidColorBrush flashBrush(winrt::Windows::UI::Color{0xB0, 0xE0, 0x5A, 0x1E});
    auto weakBorder = make_weak(border);
    WIDGET_EVENT(flash, Tick)([st,weakBorder,origBrush,flashBrush](auto const& sender, auto&&) {
        auto flash = sender.template as<DispatcherTimer>();
        auto border = weakBorder.get();
        if (!border) { flash.Stop(); return; }
        st->flashN++;
        if (st->flashN > 33) { flash.Stop(); border.Background(origBrush); return; }
        if (st->flashN % 2) border.Background(flashBrush);
        else border.Background(origBrush);
    });
    auto stopFlash = [=] {
        flash.Stop();
        st->flashN = 0;
        if (auto target=weakBorder.get()) target.Background(origBrush);
        StopAlarm();
    };

    auto layout = [weakBorder,st] {
        auto root = weakBorder.get();
        if (!root) return;
        Show(Get<UIElement>(root,L"TmSetup"),st->mode == 0);
        Show(Get<Button>(root,L"TmStart"),st->mode == 0);
        Show(Get<TextBlock>(root,L"TmTime"),st->mode != 0);
        Show(Get<UIElement>(root,L"TmRun"),st->mode != 0);
        Show(Get<UIElement>(root,L"TmNote"),st->mode == 2);
    };
    auto render = [=](DispatcherTimer const& clock) {
        if (!weakBorder.get()) { clock.Stop(); return; }
        ULONGLONG now = GetTickCount64();
        ULONGLONG rem = st->end > now ? st->end - now : 0;
        ULONGLONG sec = (rem + 999) / 1000;
        wchar_t b[32];
        if (sec >= 3600) {
            swprintf_s(b, L"%llu:%02llu:%02llu", sec / 3600, (sec / 60) % 60, sec % 60);
        } else {
            swprintf_s(b, L"%02llu:%02llu", sec / 60, sec % 60);
        }
        SetTimeText(time, b);
        if (rem == 0 && st->mode == 1) {
            st->mode = 2;
            clock.Stop();
            PlayAlarm();
            NotifyTimerDone();
            st->flashN = 0;
            flash.Start();
            layout();
        }
    };
    // A hidden countdown only needs a wakeup at the alarm deadline.
    auto schedule=[st](DispatcherTimer const& timer,bool visible) {
        timer.Stop();
        auto now=GetTickCount64();
        auto delay=visible ? 200ULL : (st->end>now ? st->end-now : 1ULL);
        timer.Interval(std::chrono::milliseconds(delay));
        if (st->mode==1) timer.Start();
    };
    WIDGET_EVENT(tick, Tick)([render,schedule,st](auto const& sender, auto&&) {
        auto clock=sender.template as<DispatcherTimer>();
        if (!startvisibility::visible && st->mode==1 && GetTickCount64()<st->end)
            schedule(clock,false);
        else render(clock);
    });
    startvisibility::Bind(r,[tick,render,schedule,st](bool active) {
        if (active && st->mode==1) render(tick);
        schedule(tick,active);
    });

    auto seconds = Get<TextBox>(r, L"TmSeconds");
    KeepTypingInWidget(mins);
    KeepTypingInWidget(seconds);
    auto secondsGroup = Get<Grid>(r, L"TmSecondsGroup");
    auto wide = [=] { return secondsGroup.Visibility() == Visibility::Visible; };
    auto minutesValue = [=] { return TimerValue(_wtoi(mins.Text().c_str()), 999, wide() ? 0 : 1); };
    auto secondsValue = [=] { return TimerValue(_wtoi(seconds.Text().c_str()), 59); };
    auto adjustMinutes = [=](int delta) {
        int m = minutesValue() + delta;
        if (wide() && m < 0 && delta == -5) seconds.Text(L"0");
        mins.Text(std::to_wstring(TimerValue(m, 999, wide() ? 0 : 1)));
    };
    WIDGET_EVENT(bUp, Click)([=](auto&&, auto&&) { adjustMinutes(1); });
    WIDGET_EVENT(bDown, Click)([=](auto&&, auto&&) { adjustMinutes(-1); });
    WIDGET_EVENT(bP5, Click)([=](auto&&, auto&&) { adjustMinutes(5); });
    WIDGET_EVENT(bP10, Click)([=](auto&&, auto&&) { adjustMinutes(10); });
    WIDGET_EVENT(Get<Button>(r,L"TmM5"), Click)([=](auto&&, auto&&) { adjustMinutes(-5); });
    WIDGET_EVENT(Get<Button>(r,L"TmP15"), Click)([=](auto&&, auto&&) { adjustMinutes(15); });
    WIDGET_EVENT(Get<Button>(r,L"TmSecUp"), Click)([=](auto&&, auto&&) {
        seconds.Text(std::to_wstring(TimerValue(secondsValue() + 1, 59)));
    });
    WIDGET_EVENT(Get<Button>(r,L"TmSecDown"), Click)([=](auto&&, auto&&) {
        seconds.Text(std::to_wstring(TimerValue(secondsValue() - 1, 59)));
    });

    WIDGET_EVENT(bStart, Click)([=](auto&&, auto&&) {
        int m = minutesValue(), sec = wide() ? secondsValue() : 0;
        mins.Text(std::to_wstring(m));
        if (wide()) seconds.Text(std::to_wstring(sec));
        if (!m && !sec) return;
        st->end = GetTickCount64() + (m * 60 + sec) * 1000ULL;
        st->mode = 1;
        render(tick); layout(); tick.Start();
    });
    WIDGET_EVENT(bPlus, Click)([=](auto&&, auto&&) {
        stopFlash();
        ULONGLONG now = GetTickCount64();
        if (st->mode == 2) st->end = now + 60000;
        else st->end += 60000;
        st->mode = 1;
        render(tick); layout(); tick.Start();
    });
    WIDGET_EVENT(bStop, Click)([=](auto&&, auto&&) {
        stopFlash();
        st->mode = 0;
        tick.Stop();
        layout();
    });
    layout();
}

// ---------- Widgets ----------
static std::wstring ProfileWidget() {
    return LR"X(<HyperlinkButton Padding="0" CornerRadius="8" HorizontalAlignment="Stretch" VerticalAlignment="Stretch" HorizontalContentAlignment="Stretch" VerticalContentAlignment="Stretch"><Border Name="ProfBorder" CornerRadius="8"><Border.Background><ImageBrush Stretch="UniformToFill" /></Border.Background><Grid VerticalAlignment="Bottom" Height="44" CornerRadius="0,0,8,8"><Grid.Background><LinearGradientBrush StartPoint="0,0" EndPoint="0,1"><GradientStop Color="#00000000" Offset="0"/><GradientStop Color="#B3000000" Offset="1"/></LinearGradientBrush></Grid.Background><TextBlock Name="ProfName" Text="" Foreground="White" FontSize="13" FontWeight="SemiBold" TextTrimming="CharacterEllipsis" HorizontalAlignment="Left" VerticalAlignment="Bottom" Margin="10,0,10,8" /></Grid></Border></HyperlinkButton>)X";
}

static const wchar_t* AlbumBackdrop() { return LR"X(<Border Name="MusicBg" CornerRadius="8" Background="#2B2B2B" /><Border CornerRadius="8" Opacity="0.6" IsHitTestVisible="False"><Border.Background><AcrylicBrush BackgroundSource="Backdrop" TintColor="#00000000" TintOpacity="0" TintLuminosityOpacity="0" FallbackColor="#00000000" /></Border.Background></Border><Border Name="MusicBgTint" CornerRadius="8" Background="Transparent" IsHitTestVisible="False" />)X"; }

static std::wstring BuildMusicWidget(int width, int height) {
    const bool compact = width == 1 && height == 1;
    const bool portrait = width == 1 && height > 1;
    const bool lyrics = width > 1 && height > 1;
    std::wstring x = compact ? L"<Grid Background=\"Transparent\">" : L"<Grid>";
    x += AlbumBackdrop();
    if (portrait)
        x += LR"X(<Grid><Grid.RowDefinitions><RowDefinition Height="152"/><RowDefinition Height="*"/></Grid.RowDefinitions>)X";
    else if (!compact && !lyrics)
        x += LR"X(<Grid><Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>)X";
    x += LR"X(<Border Name="MusicArt" Width="120" Height="120" Margin="16" CornerRadius="6" Background="#4C4A48" VerticalAlignment="Center"><TextBlock Name="MusicArtGlyph" Text="&#xE8D6;" FontFamily="Segoe Fluent Icons" FontSize="40" Foreground="White" Opacity="0.6" HorizontalAlignment="Center" VerticalAlignment="Center" /></Border>)X";
    if (lyrics) {
        x += LR"X(<Border Name="MusicShade" CornerRadius="8" IsHitTestVisible="False">
<Border.Background><LinearGradientBrush StartPoint="0,0" EndPoint="0,1">
<GradientStop Color="#00000000" Offset="0.22"/><GradientStop Color="#C0000000" Offset="0.72"/><GradientStop Color="#EB000000" Offset="1"/>
</LinearGradientBrush></Border.Background></Border>
<Canvas Name="LyricLines" Margin="12,156,12,12" IsHitTestVisible="False" Opacity="0"/>
<StackPanel Name="MusicInfo" VerticalAlignment="Top" HorizontalAlignment="Left">)X";
    } else if (compact)
        x += LR"X(<Grid Name="MusicControls" Visibility="Collapsed"><StackPanel VerticalAlignment="Center" Margin="16,0">)X";
    else if (portrait)
        x += LR"X(<StackPanel Grid.Row="1" VerticalAlignment="Center" Margin="16,0">)X";
    else
        x += LR"X(<StackPanel Grid.Column="1" VerticalAlignment="Center" Margin="0,0,12,0">)X";
    x += LR"X(<StackPanel Name="MusicPlayerRow" Orientation="Horizontal" HorizontalAlignment="Left"><TextBlock Name="MusicAppName" Text="Music" Foreground="White" Opacity="0.7" FontSize="11" VerticalAlignment="Center" TextTrimming="CharacterEllipsis" MaxWidth="112"/><Button Name="MusicPlayers" Visibility="Collapsed" Background="Transparent" BorderThickness="0" Padding="0" Width="16" Height="16" Margin="3,0,0,0" MinHeight="0" MinWidth="0" FontFamily="Segoe Fluent Icons" FontSize="10" Content="&#xE76C;" AutomationProperties.Name="Next media player" ToolTipService.ToolTip="Next media player"><Button.Template><ControlTemplate TargetType="Button"><Grid Background="Transparent"><ContentPresenter HorizontalAlignment="Center" VerticalAlignment="Center" Content="{TemplateBinding Content}" Foreground="{TemplateBinding Foreground}" FontFamily="{TemplateBinding FontFamily}" FontSize="{TemplateBinding FontSize}"/></Grid></ControlTemplate></Button.Template></Button></StackPanel><TextBlock Name="MusicTitle" Text="Nothing playing" Foreground="White" FontSize="15" FontWeight="SemiBold" TextTrimming="CharacterEllipsis" /><TextBlock Name="MusicArtist" Text="" Foreground="White" Opacity="0.7" FontSize="12" TextTrimming="CharacterEllipsis" /><Grid Name="MusicSeekHost" Height="16" Margin="0,4,0,4" Background="Transparent"><Border Name="MusicSeekTrack" Height="4" CornerRadius="2" Background="#33FFFFFF" VerticalAlignment="Center" /><Border Name="MusicSeekFill" Height="4" Width="0" CornerRadius="2" HorizontalAlignment="Left" VerticalAlignment="Center" Background="{ThemeResource SystemControlHighlightAccentBrush}" /><Ellipse Name="MusicSeekThumb" Width="14" Height="14" HorizontalAlignment="Left" VerticalAlignment="Center" Visibility="Collapsed" IsHitTestVisible="False" Fill="{ThemeResource SystemControlHighlightAccentBrush}" Stroke="White" StrokeThickness="2" /></Grid>)X";
    x += width == 2 ? LR"X(<StackPanel Orientation="Horizontal" HorizontalAlignment="Center" Spacing="0"><Button Name="MusicVolume" AutomationProperties.Name="App volume" ToolTipService.ToolTip="App volume" Width="32" Height="32" Padding="0" CornerRadius="16" Background="Transparent" BorderThickness="0" Foreground="White" FontFamily="Segoe Fluent Icons" FontSize="14" Content="&#xE767;"/>)X"
                : LR"X(<StackPanel Orientation="Horizontal" Spacing="8">)X";
    x += LR"X(<Button Name="MusicPrev" Width="32" Height="32" Padding="0" CornerRadius="16" Background="Transparent" BorderThickness="0" Foreground="White" FontFamily="Segoe Fluent Icons" FontSize="14" Content="&#xE100;" /><Button Name="MusicPlay" Width="32" Height="32" Padding="0" CornerRadius="16" BorderThickness="0" Foreground="White" Background="{ThemeResource SystemControlHighlightAccentBrush}" FontFamily="Segoe Fluent Icons" FontSize="14" Content="&#xE768;" /><Button Name="MusicNext" Width="32" Height="32" Padding="0" CornerRadius="16" Background="Transparent" BorderThickness="0" Foreground="White" FontFamily="Segoe Fluent Icons" FontSize="14" Content="&#xE101;" />)X";
    if (lyrics)
        x += LR"X(<Button Name="MusicLyrics" AutomationProperties.Name="Toggle lyrics" ToolTipService.ToolTip="Toggle lyrics" Width="32" Height="32" Padding="0" CornerRadius="16" Background="Transparent" BorderThickness="0" Foreground="White" FontFamily="Segoe Fluent Icons" FontSize="14" Content="&#xE8F2;"/>)X";
    else if (width == 2 && height == 1)
        x += LR"X(<Button Name="MusicOpen" AutomationProperties.Name="Open player" ToolTipService.ToolTip="Open player" Width="32" Height="32" Padding="0" CornerRadius="16" Background="Transparent" BorderThickness="0" Foreground="White" FontFamily="Segoe Fluent Icons" FontSize="14" Content="&#xE8A7;"/>)X";
    x += L"</StackPanel></StackPanel>";
    if (!lyrics)
        x += L"</Grid>";
    x += L"</Grid>";
    return x;
}


static std::wstring BuildWeatherWidget(int width, int height) {
    std::wstring x = LR"X(<Grid>
 <Border Name="WeatherPlaceholder" Background="#20888888" CornerRadius="8"/>
 <Grid Name="WeatherLoading"/>
 <TextBlock Name="WeatherError" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" Visibility="Collapsed" Text="Weather unavailable" TextWrapping="Wrap" TextAlignment="Center" Margin="8" FontSize="12" HorizontalAlignment="Center" VerticalAlignment="Center"/>
 <Grid Name="WeatherContent" Visibility="Collapsed">
 <Border Name="WeatherBg" CornerRadius="8"/><Border CornerRadius="8" Opacity="0.5" IsHitTestVisible="False"><Border.Background><AcrylicBrush BackgroundSource="Backdrop" TintColor="#00000000" TintOpacity="0" TintLuminosityOpacity="0" FallbackColor="#00000000" /></Border.Background></Border><Border Name="WeatherShade" CornerRadius="8" IsHitTestVisible="False"><Border.Background><LinearGradientBrush StartPoint="0,0" EndPoint="0,1"><GradientStop Color="#1A000000" Offset="0"/><GradientStop Color="#66000000" Offset="1"/></LinearGradientBrush></Border.Background></Border><Grid>)X";
    if (height > 1)
        x += LR"X(<Grid.RowDefinitions><RowDefinition Height="156"/><RowDefinition Height="*"/></Grid.RowDefinitions>)X";
    if (width > 1)
        x += LR"X(<Grid.ColumnDefinitions><ColumnDefinition Width="156"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>)X";
    x += LR"X(<StackPanel VerticalAlignment="Center" Margin="14,0,10,0"><Grid><Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions><Image Name="WeatherIcon" Width="40" Height="40" VerticalAlignment="Center" Margin="0,0,6,0" /><StackPanel Grid.Column="1" VerticalAlignment="Center"><TextBlock Name="WeatherTemp" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" FontSize="24" FontWeight="SemiBold" /><TextBlock Name="WeatherCondition" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity="0.6" FontSize="11" Margin="0,-2,0,0" TextTrimming="CharacterEllipsis" /></StackPanel></Grid><TextBlock Name="WeatherAqi" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" FontSize="12" Margin="0,8,0,0" /><TextBlock Name="WeatherCity" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity="0.85" FontSize="12" Margin="0,2,0,0" /></StackPanel>)X";
    if (width > 1 || height > 1) {
        x += width > 1 ? LR"X(<Border Grid.Column="1" Margin="4,6,6,6")X"
                       : LR"X(<Border Grid.Row="1" Margin="6,4,6,6")X";
        x += LR"X(>
 <StackPanel VerticalAlignment="Center" HorizontalAlignment="Center" Width="132">
  <Grid>
   <StackPanel><TextBlock Name="SolarStart" Text="Sunrise" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity=".8" FontSize="11"/>
    <TextBlock Name="Rise" Text="--:--" FontSize="13" FontWeight="SemiBold" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}"/></StackPanel>
   <StackPanel HorizontalAlignment="Right"><TextBlock Name="SolarEnd" Text="Sunset" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity=".8" FontSize="11"/>
    <TextBlock Name="SetTime" Text="--:--" FontSize="13" FontWeight="SemiBold" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}"/></StackPanel>
  </Grid>
  <Canvas Width="132" Height="46">
   <Canvas Name="SolarCurve" Width="132" Height="46" RenderTransformOrigin="0.5,0.5">
    <Canvas.RenderTransform><ScaleTransform/></Canvas.RenderTransform>
   <Path Data="M0,43 L12,34 Q66,-10 120,34 L132,43" Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity=".44" StrokeThickness="3"/>
   <Path Data="M0,34 H132" Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity=".67"/>
   <Path Name="DayArc" Data="M0,43 L12,34 Q66,-10 120,34 L132,43" StrokeThickness="3">
    <Path.Stroke>
     <LinearGradientBrush MappingMode="Absolute" StartPoint="0,0" EndPoint="132,0">
      <GradientStop Offset="0"/>
      <GradientStop Offset="0.090909"/>
      <GradientStop Offset="0.909091"/>
      <GradientStop Offset="1"/>
     </LinearGradientBrush>
    </Path.Stroke>
    <Path.Clip><RectangleGeometry Rect="0,0,0,46"/></Path.Clip>
   </Path>
   </Canvas>
   <Image Name="SunMarker" Width="22" Height="22" Visibility="Collapsed"/>
  </Canvas>
  <TextBlock Name="DayStatus" Text="Daylight unavailable" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" FontSize="11" HorizontalAlignment="Center"/>
  <TextBlock Name="Humidity" Text="Humidity --" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity=".85" FontSize="11" HorizontalAlignment="Center" Margin="0,3,0,0"/>
 </StackPanel></Border>)X";
    }
    if (width > 1 && height > 1) {
        x += LR"X(<Border Grid.Row="1" Grid.ColumnSpan="2" Margin="6,0,6,6">
 <Grid VerticalAlignment="Center"><Grid.ColumnDefinitions>
 <ColumnDefinition/><ColumnDefinition/><ColumnDefinition/><ColumnDefinition/><ColumnDefinition/>
 </Grid.ColumnDefinitions>)X";
        for (int i=0; i<5; ++i) {
            auto n = std::to_wstring(i);
            x += L"<StackPanel Grid.Column=\"" + n + L"\">";
            auto label = [&](const wchar_t* name, int size, bool bold) {
                x += std::wstring(L"<TextBlock Name=\"") + name + n +
                     L"\" Text=\"--\" HorizontalAlignment=\"Center\" Margin=\"0,2\" Foreground=\"{ThemeResource SystemControlForegroundBaseHighBrush}\" FontSize=\"" +
                     std::to_wstring(size) + (bold ? L"\" FontWeight=\"SemiBold\"/>" : L"\" Opacity=\".85\"/>");
            };
            label(L"Weekday",12,true);
            x += L"<Image Name=\"Sky" + n + L"\" Width=\"36\" Height=\"36\" Margin=\"0,5\"/>";
            label(L"High",15,true);
            label(L"Low",13,false);
            x += LR"X(<StackPanel Orientation="Horizontal" HorizontalAlignment="Center" Margin="0,4,0,0">
 <Path Name="RainDrop)X" + n + LR"X(" Fill="#FF64BEFF" VerticalAlignment="Center" Margin="0,0,4,0" Data="M4,0 C3,3 0,6 0,8 A4,4 0 0 0 8,8 C8,6 5,3 4,0 Z"/>)X";
            label(L"Rain",11,false);
            x += L"</StackPanel></StackPanel>";
        }
        x += L"</Grid></Border>";
    }
    return x + L"</Grid></Grid></Grid>";
}

static std::wstring WeatherWidget() { return BuildWeatherWidget(1,1); }

static std::wstring NetWidget() {
    return StatTile(L"Net", L"NET", L"#40E6004D", L"#F5628E", L"#BD174D", true,
        Info(L"&#xE74A;", L"NetUpValue", L"&#58; 3.1 MB/s", false),
        Info(L"&#xE74B;", L"NetDownValue", L"&#58; 12.4 MB/s", true));
}
static std::wstring RamWidget() {
    return StatTile(L"Ram", L"RAM", L"#380046C8", L"#5C9EFA", L"#165FC0", false,
        Info(L"&#xEB44;", L"RamPercent", L"48%", false),
        Info(L"&#xEEA0;", L"RamUsage", L"15.2 / 32 GB", true));
}
static std::wstring CpuWidget() {
    return StatTile(L"Cpu", L"CPU", L"#47006E8C", L"#39B8E3", L"#007593", false,
        Info(L"&#xEEA1;", L"CpuPercent", L"8%", false, L"CpuTemp", L"(68°C)"),
        Info(L"&#xE950;", L"CpuFreq", L"4.22 GHz", true));
}
static std::wstring GpuWidget() {
    return StatTile(L"Gpu", L"GPU", L"#599600AA", L"#DE68F2", L"#9525AC", false,
        Info(L"&#xE81E;", L"GpuPercent", L"2%", false, L"GpuTemp", L"(43°C)"),
        Info(L"&#xEEA0;", L"GpuVram", L"2.4 / 16 GB", true));
}

static void WireClock(FrameworkElement const& root) {
    auto time = Get<TextBlock>(root, L"ClockTime");
    auto date = Get<TextBlock>(root, L"ClockDate");
    if (!time) return;

    auto refresh = [weakTime = make_weak(time), weakDate = make_weak(date)](DispatcherTimer const& timer, bool active) {
        timer.Stop();
        auto label = weakTime.get();
        if (!label || g_stop) return;

        SYSTEMTIME now{};
        GetLocalTime(&now);
        wchar_t text[16]{};
        swprintf_s(text, L"%02u:%02u", unsigned(now.wHour), unsigned(now.wMinute));
        SetTimeText(label, text);
        if (auto day = weakDate.get()) {
            wchar_t formatted[64]{};
            if (GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &now, L"ddd, MMM d",
                                formatted, ARRAYSIZE(formatted), nullptr))
                day.Text(formatted);
        }

        if (active && startvisibility::visible) {
            // Recalculate on every tick to avoid accumulating dispatcher delays.
            timer.Interval(std::chrono::milliseconds(60000 - now.wSecond * 1000 - now.wMilliseconds));
            timer.Start();
        }
    };
    DispatcherTimer timer;
    WIDGET_EVENT(timer, Tick)([refresh](auto const& sender, auto&&) {
        refresh(sender.template as<DispatcherTimer>(), true);
    });
    refresh(timer, false);
    startvisibility::Bind(root, [timer, refresh](bool active) {
        if (active) refresh(timer, true);
        else timer.Stop();
    });
}

static std::wstring ClockWidget() {
    return kTileOpen + TimeHeader(L"Clock") + LR"X(
<StackPanel Name="TimeFace" VerticalAlignment="Center">
<TextBlock Name="ClockTime" FontWeight="SemiBold" TextAlignment="Center"/>
<TextBlock Name="ClockDate" FontSize="15" Opacity="0.85" HorizontalAlignment="Center"/>
</StackPanel></Grid></Border>)X";
}

// ----------------------- Account Widget Helper -----------------------

static std::wstring CurrentUserSid() {
    std::wstring out;
    HANDLE tok;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok)) return out;
    DWORD len = 0;
    GetTokenInformation(tok, TokenUser, nullptr, 0, &len);
    std::vector<BYTE> buf(len);
    if (len && GetTokenInformation(tok, TokenUser, buf.data(), len, &len)) {
        LPWSTR s = nullptr;
        if (ConvertSidToStringSidW(((TOKEN_USER*)buf.data())->User.Sid, &s)) {
            out = s;
            LocalFree(s);
        }
    }
    CloseHandle(tok);
    return out;
}

// Both the Start host and the tool resolve their own process token before
// starting workers. Never fall back to reading an unprefixed personal key.
namespace userstore {
static wchar_t sid[256]{};

static bool Initialize() {
    const auto id = CurrentUserSid();
    if (id.empty() || id.size() >= ARRAYSIZE(sid)) {
        Wh_Log(L"Cannot determine the Windows account for widget storage");
        return false;
    }
    std::copy_n(id.c_str(), id.size() + 1, sid);
    return true;
}

static std::wstring Key(PCWSTR name) {
    return std::wstring(sid) + L"." + name;
}

static int GetInt(PCWSTR name, int fallback) {
    return Wh_GetIntValue(Key(name).c_str(), fallback);
}
static BOOL SetInt(PCWSTR name, int value) {
    return Wh_SetIntValue(Key(name).c_str(), value);
}
static size_t GetString(PCWSTR name, PWSTR buffer, size_t size) {
    return Wh_GetStringValue(Key(name).c_str(), buffer, size);
}
static BOOL SetString(PCWSTR name, PCWSTR value) {
    return Wh_SetStringValue(Key(name).c_str(), value);
}
static void Erase(PCWSTR name) {
    Wh_DeleteValue(Key(name).c_str());
}
} // namespace userstore

namespace widgetstorage {
namespace fs = std::filesystem;

static fs::path Folder() {
    std::vector<wchar_t> path(32768);
    if (!Wh_GetModStoragePath(path.data(), path.size()) || !path[0])
        throw std::runtime_error("Mod storage unavailable");
    return fs::path(path.data());
}

// Pin the directory chain while using a personal file. Never follow a
// junction in the shared mod directory or trust a SID just because it is
// the directory name. All leaf names are generated by the mod.
class PersonalFolder {
    std::vector<winrt::handle> directories;
    std::unique_ptr<void, decltype(&LocalFree)> descriptor{nullptr, LocalFree};
    std::unique_ptr<void, decltype(&LocalFree)> fileDescriptor{nullptr, LocalFree};
    SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), nullptr, FALSE};
    fs::path folder;

    static void Require(bool ok) {
        if (!ok) throw std::runtime_error("Unsafe or inaccessible personal storage");
    }

    static void Verify(HANDLE h, bool directory) {
        BY_HANDLE_FILE_INFORMATION info{};
        Require(GetFileInformationByHandle(h, &info) &&
                !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) &&
                !!(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == directory &&
                (directory || info.nNumberOfLinks == 1));
    }

    void Protect(HANDLE h, bool directory, bool allowLegacy, bool repaired = false) {
        PSID actual = nullptr, expected = nullptr;
        PACL acl = nullptr, desired = nullptr;
        PSECURITY_DESCRIPTOR raw = nullptr;
        Require(GetSecurityInfo(h, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
                                &actual, nullptr, &acl, nullptr, &raw) == ERROR_SUCCESS);
        std::unique_ptr<void, decltype(&LocalFree)> current(raw, LocalFree);
        BOOL ignored = FALSE, present = FALSE;
        Require(GetSecurityDescriptorOwner(descriptor.get(), &expected, &ignored) &&
                actual && expected && EqualSid(actual, expected));
        auto wanted = directory ? descriptor.get() : fileDescriptor.get();
        Require(GetSecurityDescriptorDacl(wanted, &present, &desired, &ignored) && present && desired);
        SECURITY_DESCRIPTOR_CONTROL control{};
        DWORD revision = 0;
        Require(GetSecurityDescriptorControl(raw, &control, &revision));
        if ((control & SE_DACL_PROTECTED) && acl && acl->AceCount == desired->AceCount) {
            bool match = true;
            for (DWORD i = 0; i < acl->AceCount; ++i) {
                void *a = nullptr, *b = nullptr;
                Require(GetAce(acl, i, &a) && GetAce(desired, i, &b));
                auto length = static_cast<ACE_HEADER*>(b)->AceSize;
                if (static_cast<ACE_HEADER*>(a)->AceSize != length || memcmp(a, b, length)) {
                    match = false;
                    break;
                }
            }
            if (match) return;
        }
        // Never accept an older, writable launch record or icon as trusted.
        Require(!repaired && (directory || allowLegacy));
        Require(SetKernelObjectSecurity(h, DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION,
                                        wanted) != FALSE);
        Protect(h, directory, false, true);
    }

    void Pin(bool personal) {
        HANDLE raw = CreateFileW(folder.c_str(), FILE_READ_ATTRIBUTES | (personal ? READ_CONTROL | WRITE_DAC : 0),
                                 FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                 FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        Require(raw != INVALID_HANDLE_VALUE);
        winrt::handle h{raw};
        Verify(raw, true);
        if (personal) Protect(raw, true, false);
        directories.push_back(std::move(h));
    }

    void Child(PCWSTR name, bool personal) {
        folder /= name;
        if (!CreateDirectoryW(folder.c_str(), personal ? &security : nullptr))
            Require(GetLastError() == ERROR_ALREADY_EXISTS);
        Pin(personal);
    }

public:
    explicit PersonalFolder(PCWSTR subfolder = nullptr) {
        Require(userstore::sid[0] != 0);
        // Allow only SYSTEM, administrators, this account and (when present)
        // this process's specific AppContainer, not all application packages.
        std::wstring sddl = std::wstring(L"O:") + userstore::sid +
            L"D:P(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)(A;OICI;FA;;;" + userstore::sid + L")";
        HANDLE token = nullptr;
        Require(OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token) != FALSE);
        winrt::handle tokenGuard{token};
        DWORD length = 0;
        alignas(TOKEN_APPCONTAINER_INFORMATION) BYTE package[sizeof(TOKEN_APPCONTAINER_INFORMATION) + SECURITY_MAX_SID_SIZE]{};
        DWORD isContainer = 0;
        Require(GetTokenInformation(token, TokenIsAppContainer, &isContainer, sizeof(isContainer), &length) != FALSE);
        if (isContainer)
            Require(GetTokenInformation(token, TokenAppContainerSid, package, sizeof(package), &length) != FALSE);
        if (auto packageSid = reinterpret_cast<TOKEN_APPCONTAINER_INFORMATION*>(package)->TokenAppContainer) {
            LPWSTR text = nullptr;
            Require(ConvertSidToStringSidW(packageSid, &text) != FALSE);
            std::unique_ptr<void, decltype(&LocalFree)> owner(text, LocalFree);
            sddl += std::wstring(L"(A;OICI;FA;;;") + text + L")";
        }
        PSECURITY_DESCRIPTOR raw = nullptr;
        Require(ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &raw, nullptr) != FALSE);
        descriptor.reset(raw);
        // File ACEs don't need inheritance flags.
        for (auto pos = sddl.find(L"OICI"); pos != std::wstring::npos; pos = sddl.find(L"OICI"))
            sddl.erase(pos, 4);
        raw = nullptr;
        Require(ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &raw, nullptr) != FALSE);
        fileDescriptor.reset(raw);
        security.lpSecurityDescriptor = descriptor.get();
        folder = Folder();
        Pin(false);
        Child(L"Users", false);
        Child(userstore::sid, true);
        if (subfolder) Child(subfolder, true);
    }

    fs::path Path(PCWSTR name) const {
        Require(name && *name && !wcspbrk(name, L"\\/:") && wcscmp(name,L".") && wcscmp(name,L".."));
        return folder / name;
    }

    bool Read(PCWSTR name, size_t limit, std::string& bytes, bool allowLegacy = false) {
        HANDLE raw = CreateFileW(Path(name).c_str(), GENERIC_READ | (allowLegacy ? WRITE_DAC : 0),
                                 FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                                 FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        if (raw == INVALID_HANDLE_VALUE) {
            Require(GetLastError() == ERROR_FILE_NOT_FOUND);
            return false;
        }
        winrt::handle h{raw};
        Verify(raw, false);
        Protect(raw, false, allowLegacy);
        LARGE_INTEGER size{};
        Require(GetFileSizeEx(raw, &size) && size.QuadPart >= 0 && static_cast<uint64_t>(size.QuadPart) <= limit);
        bytes.resize(static_cast<size_t>(size.QuadPart));
        DWORD count = 0;
        Require(ReadFile(raw, bytes.data(), static_cast<DWORD>(bytes.size()), &count, nullptr) && count == bytes.size());
        return true;
    }

    void Write(PCWSTR name, const void* bytes, size_t size) {
        auto path = Path(name);
        auto temp = path;
        temp += L"." + std::to_wstring(GetCurrentProcessId()) + L"." +
                std::to_wstring(GetCurrentThreadId()) + L"." + std::to_wstring(GetTickCount64()) + L".tmp";
        SECURITY_ATTRIBUTES fileSecurity{sizeof(SECURITY_ATTRIBUTES), fileDescriptor.get(), FALSE};
        HANDLE raw = CreateFileW(temp.c_str(), GENERIC_WRITE | READ_CONTROL, 0, &fileSecurity,
                                 CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        Require(raw != INVALID_HANDLE_VALUE);
        try {
            winrt::handle h{raw};
            Verify(raw, false);
            Protect(raw, false, false);
            DWORD count = 0;
            Require(WriteFile(raw, bytes, static_cast<DWORD>(size), &count, nullptr) && count == size);
            h.close();
            // Replace the entry itself. Never truncate or follow an existing target.
            Require(MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE);
        } catch (...) {
            DeleteFileW(temp.c_str());
            throw;
        }
    }
};
} // namespace widgetstorage

// Windows records the account picture files per user in the registry
static std::wstring AccountPicturePath() {
    std::wstring sid = CurrentUserSid();
    if (sid.empty()) return L"";
    std::wstring key = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AccountPicture\\Users\\" + sid;
    for (auto v : {L"Image448", L"Image424", L"Image240", L"Image208", L"Image1080", L"Image192"}) {
        wchar_t p[MAX_PATH];
        DWORD sz = sizeof(p);
        if (RegGetValueW(HKEY_LOCAL_MACHINE, key.c_str(), v, RRF_RT_REG_SZ, nullptr, p, &sz) == ERROR_SUCCESS)
            return p;
    }
    return L"";
}

static std::vector<BYTE> ReadFileBytes(const std::wstring& path) {
    std::vector<BYTE> d;
    if (path.empty()) return d;
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return d;
    LARGE_INTEGER sz;
    if (GetFileSizeEx(h, &sz) && sz.QuadPart > 0 && sz.QuadPart < 32 * 1024 * 1024) {
        d.resize((size_t)sz.QuadPart);
        DWORD rd = 0;
        if (!ReadFile(h, d.data(), (DWORD)d.size(), &rd, nullptr) || rd != d.size()) d.clear();
    }
    CloseHandle(h);
    return d;
}

static std::wstring UserDisplayName() {
    typedef BOOLEAN(WINAPI * GetUserNameExFn)(int, LPWSTR, PULONG);
    if (HMODULE m = LoadLibraryExW(L"secur32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        auto f = (GetUserNameExFn)GetProcAddress(m, "GetUserNameExW");
        wchar_t b[256];
        ULONG sz = 256;
        bool ok=f && f(3 /* NameDisplay */, b, &sz) && b[0];
        FreeLibrary(m);
        if (ok) return b;
    }
    wchar_t un[256];
    DWORD n = GetEnvironmentVariableW(L"USERNAME", un, 256);
    return (n && n < 256) ? std::wstring(un) : std::wstring(L"User");
}

static void WireProfile(FrameworkElement const& r) {
    // walk the tree directly instead of FindName
    auto button = r.try_as<HyperlinkButton>();
    if (!button) return;
    // Let Explorer open Settings without Start's NavigateUri confirmation.
    WIDGET_EVENT(button, Click)([](auto&&, auto&&) {
        ShellExecuteW(nullptr, L"open", L"explorer.exe", L"ms-settings:accounts",
                      nullptr, SW_SHOWNORMAL);
    });

    auto border = button.Content().try_as<Border>();
    if (!border) return;
    auto grid = border.Child().try_as<Grid>();
    if (!grid) return;
    auto nameTb = grid.Children().GetAt(0).try_as<TextBlock>();
    if (!nameTb) return;

    nameTb.Text(UserDisplayName());

    auto brush = border.Background().try_as<Media::ImageBrush>();
    if (!brush) return;
    auto dispatcher = Window::Current().Dispatcher();

    lifetime::Track(std::async(std::launch::async, [=] {
        try { init_apartment(apartment_type::multi_threaded); } catch (...) {}
        try {
            auto bytes = ReadFileBytes(AccountPicturePath());
            if (bytes.empty()) return;
            winrt::Windows::Storage::Streams::InMemoryRandomAccessStream stream;
            winrt::Windows::Storage::Streams::DataWriter w(stream);
            w.WriteBytes(bytes);
            w.StoreAsync().get();
            w.DetachStream();
            stream.Seek(0);
            dispatcher.RunAsync(CoreDispatcherPriority::Normal, [=] {
                try {
                    Media::Imaging::BitmapImage bmp;
                    bmp.SetSourceAsync(stream);
                    brush.ImageSource(bmp);
                } catch (...) {}
            });
        } catch (...) {}
    }));
}

// ---------- Quick Launch ----------
static const GUID kIidBufferByteAccess = {0x905a0fef, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}};
struct IBufferByteAccessQL : ::IUnknown {
    virtual HRESULT __stdcall Buffer(uint8_t** value) = 0;
};
static const PROPERTYKEY kPkeyAumid = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};

static const PROPERTYKEY kPkeyFileDesc = {{0x0CEF7D53, 0xFA64, 0x11D1, {0xA2, 0x03, 0x00, 0x00, 0xF8, 0x1F, 0xED, 0xEE}}, 3};

struct AppInfo { std::wstring key, name, aumid, exe; };   // key: "A|<aumid>" or "E|<exe path>"
struct IconData { int w = 0, h = 0, src = 0; std::vector<BYTE> px; };   // src: 1 = app ID / window icon, 0 = exe fallback

static std::mutex g_qlMu;
static std::vector<std::wstring> g_recent;              // keys, most recent first
static std::map<std::wstring, AppInfo> g_apps;          // key -> info
static std::map<std::wstring, IconData> g_icons;
static std::atomic<bool> g_qlStop{false};
[[clang::no_destroy]] static std::optional<std::thread> g_qlThread;
static std::mutex g_qlWaitMu;
static winrt::handle g_qlWake;
static std::atomic<bool> g_qlEnabled{false};
static uint64_t g_qlRevision = 0; // protected by g_qlMu
static const size_t kRecentMax = 16;

static std::wstring Lower(std::wstring s) { for (auto& c : s) c = towlower(c); return s; }
static bool IsUwpAumid(const std::wstring& a) { return a.find(L'!') != std::wstring::npos; }

static AppInfo AppFromKey(const std::wstring& key) {
    AppInfo a;
    a.key = key;
    if (key.rfind(L"A|", 0) == 0) a.aumid = key.substr(2);
    else if (key.rfind(L"E|", 0) == 0) a.exe = key.substr(2);
    return a;
}

// Keep individual strings below the portable INI limit.
static constexpr size_t kPortableTextLimit = 32000;
static std::wstring SingleLine(std::wstring text) {
    for (auto& ch : text)
        if (ch == L'\r' || ch == L'\n') ch = L' ';
    return text;
}

// Validate both the stored drive path and the resolved file. A mapped
// network drive or a local link to a network share isn't a local program.
static bool LocalProgramPath(const std::wstring& path) {
    if (path.size() < 8 || !iswalpha(path[0]) || path[1] != L':' || path[2] != L'\\' ||
        path.find_first_of(L":/\"<>|?*", 2) != std::wstring::npos ||
        path.find(L'\0') != std::wstring::npos ||
        _wcsicmp(path.c_str() + path.size() - 4, L".exe") != 0) return false;
    wchar_t root[] = {path[0], L':', L'\\', 0};
    auto type = GetDriveTypeW(root);
    return type == DRIVE_FIXED || type == DRIVE_REMOVABLE || type == DRIVE_CDROM || type == DRIVE_RAMDISK;
}

static bool LocalProgram(const std::wstring& path) {
    if (!LocalProgramPath(path)) return false;
    HANDLE raw = CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES,
                             FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                             nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (raw == INVALID_HANDLE_VALUE) return false;
    winrt::handle h{raw};
    BY_HANDLE_FILE_INFORMATION info{};
    if (GetFileType(raw) != FILE_TYPE_DISK || !GetFileInformationByHandle(raw, &info) ||
        (info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))) return false;
    std::wstring resolved(32768, L'\0');
    DWORD n = GetFinalPathNameByHandleW(raw, resolved.data(), static_cast<DWORD>(resolved.size()), 0);
    if (!n || n >= resolved.size()) return false;
    resolved.resize(n);
    return resolved.starts_with(L"\\\\?\\") && LocalProgramPath(resolved.substr(4));
}

static void SaveRecentLocked() {
    ++g_qlRevision;
    std::wstring data = L"V1";
    for (const auto& key : g_recent) {
        const auto& a = g_apps.at(key);
        std::wostringstream entry;
        entry << L' ' << std::quoted(key) << L' ' << std::quoted(a.aumid.empty() ? std::wstring{} : a.exe)
              << L' ' << std::quoted(SingleLine(a.name));
        auto record = entry.str();
        if (record.find_first_of(L"\r\n") != std::wstring::npos) continue;
        if (data.size() + record.size() <= kPortableTextLimit) data += record;
    }
    try {
        auto bytes = winrt::to_string(winrt::hstring(data));
        widgetstorage::PersonalFolder().Write(L"quickLaunch.txt", bytes.data(), bytes.size());
    } catch (...) {
        Wh_Log(L"Could not save protected Quick Launch history");
    }
}

static void LoadRecent() {
    std::wstring history;
    try {
        std::string bytes;
        if (!widgetstorage::PersonalFolder().Read(L"quickLaunch.txt", kPortableTextLimit * 4, bytes)) return;
        history = winrt::to_hstring(bytes);
        if (history.size() > kPortableTextLimit || history.find(L'\0') != std::wstring::npos) return;
    } catch (...) {
        Wh_Log(L"Could not read protected Quick Launch history");
        return;
    }
    std::wistringstream input(history);
    std::wstring version, key, exe, name;
    if (!(input >> version) || version != L"V1") return;
    std::lock_guard<std::mutex> lk(g_qlMu);
    while (g_recent.size() < kRecentMax &&
           (input >> std::quoted(key) >> std::quoted(exe) >> std::quoted(name))) {
        if (key.size() <= 2 || g_apps.count(key)) continue;
        if (!key.starts_with(L"A|") && !key.starts_with(L"E|")) continue;
        if (key.starts_with(L"E|") && Lower(key).find(L"\\windowsapps\\") != std::wstring::npos) continue;
        AppInfo a = AppFromKey(key);
        if (!a.aumid.empty()) {
            if (a.aumid.find_first_of(L"\\/:") != std::wstring::npos) continue;
            if (!IsUwpAumid(a.aumid)) a.exe = exe;
        }
        if (!IsUwpAumid(a.aumid) && !LocalProgram(a.exe)) continue;
        a.name = name;
        g_apps.emplace(key, std::move(a));
        g_recent.push_back(key);
    }
}

static std::wstring IconValueName(const std::wstring& key);

static void RecordUse(const AppInfo& a, bool front) {
    std::lock_guard<std::mutex> lk(g_qlMu);
    auto it = std::find(g_recent.begin(), g_recent.end(), a.key);
    if (!front && it != g_recent.end()) return;
    std::wstring oldName = g_apps[a.key].name;
    g_apps[a.key] = a;
    if (g_apps[a.key].name.empty()) g_apps[a.key].name = oldName;
    if (it != g_recent.end()) g_recent.erase(it);
    if (front) g_recent.insert(g_recent.begin(), a.key);
    else g_recent.push_back(a.key);
    if (g_recent.size() > kRecentMax) {
        try {
            widgetstorage::PersonalFolder icons(L"QuickLaunchIcons");
            DeleteFileW(icons.Path(IconValueName(g_recent.back()).c_str()).c_str());
        } catch (...) {
            Wh_Log(L"Could not remove cached Quick Launch icon");
        }
        g_apps.erase(g_recent.back());
        g_icons.erase(g_recent.back());
        g_recent.pop_back();
    }
    SaveRecentLocked();
}

// move an existing entry to the front (used when you click it)
static void BumpRecent(const std::wstring& key) {
    std::lock_guard<std::mutex> lk(g_qlMu);
    auto it = std::find(g_recent.begin(), g_recent.end(), key);
    if (it == g_recent.end() || it == g_recent.begin()) return;
    g_recent.erase(it);
    g_recent.insert(g_recent.begin(), key);
    SaveRecentLocked();
}

static bool IsAppWindow(HWND h) {
    if (!IsWindowVisible(h) || GetWindow(h, GW_OWNER)) return false;
    if (GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return false;
    if (GetWindowTextLengthW(h) == 0) return false;
    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(h, 14 /*DWMWA_CLOAKED*/, &cloaked, sizeof(cloaked))) && cloaked) return false;
    wchar_t cls[64];
    if (GetClassNameW(h, cls, 64)) {
        if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") || !wcsncmp(cls, L"Shell_", 6)) return false;
    }
    return true;
}

static void WindowIdentity(HWND h, std::wstring& aumid, std::wstring& exe) {
    aumid.clear(); exe.clear();
    com_ptr<IPropertyStore> ps;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(ps.put())))) {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        if (SUCCEEDED(ps->GetValue(kPkeyAumid, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) aumid = pv.pwszVal;
        PropVariantClear(&pv);
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t b[MAX_PATH * 2];
        DWORD n = ARRAYSIZE(b);
        if (QueryFullProcessImageNameW(p, 0, b, &n)) exe = b;
        // packaged apps (new Notepad, etc.) whose window doesn't expose an app ID
        if (aumid.empty() && Lower(exe).find(L"applicationframehost.exe") == std::wstring::npos) {
            typedef LONG(WINAPI * GetAumidFn)(HANDLE, UINT32*, PWSTR);
            static GetAumidFn fn = (GetAumidFn)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetApplicationUserModelId");
            if (fn) {
                wchar_t ab[256];
                UINT32 an = 256;
                if (fn(p, &an, ab) == ERROR_SUCCESS) aumid = ab;
            }
        }
        CloseHandle(p);
    }
}

// identify the app a window belongs to; false = ignore this window
static bool KeyForWindow(HWND h, AppInfo& out) {
    std::wstring wa, we;
    WindowIdentity(h, wa, we);
    std::wstring le = Lower(we);
    size_t sl = le.find_last_of(L'\\');
    std::wstring file = sl == std::wstring::npos ? le : le.substr(sl + 1);
    static const wchar_t* skip[] = {L"startmenuexperiencehost.exe", L"searchhost.exe", L"searchapp.exe",
                                    L"textinputhost.exe", L"shellexperiencehost.exe", L"lockapp.exe"};
    for (auto s : skip) if (file == s) return false;

    out = AppInfo{};
    if (!wa.empty()) {
        out.key = L"A|" + wa;
        out.aumid = wa;
        out.exe = IsUwpAumid(wa) ? L"" : we;
        return true;
    }
    if (!we.empty() && file != L"applicationframehost.exe") {
        out.key = L"E|" + we;
        out.exe = we;
        return true;
    }
    return false;
}

static bool AppMatches(const AppInfo& a, const std::wstring& wa, const std::wstring& we) {
    if (!a.aumid.empty() && !wa.empty() && Lower(a.aumid) == Lower(wa)) return true;
    if (!a.exe.empty() && !we.empty() && Lower(a.exe) == Lower(we)) return true;
    return false;
}

static constexpr int kRecentIconSize = 48;
static_assert(12 + kRecentIconSize * kRecentIconSize * 4 <= 16383);

static bool GrabIcon(IShellItemImageFactory* f, IconData& out) {
    if (!f) return false;
    HBITMAP hb = nullptr;
    if (FAILED(f->GetImage(SIZE{kRecentIconSize, kRecentIconSize}, SIIGBF_ICONONLY, &hb)) || !hb) return false;
    BITMAP bm{};
    GetObjectW(hb, sizeof(bm), &bm);
    int w = bm.bmWidth, h = bm.bmHeight;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    out.w = w; out.h = h;
    out.px.assign((size_t)w * h * 4, 0);
    HDC dc = GetDC(nullptr);
    int ok = GetDIBits(dc, hb, 0, h, out.px.data(), &bi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    DeleteObject(hb);
    if (!ok) return false;
    bool anyAlpha = false;
    for (size_t i = 3; i < out.px.size(); i += 4) if (out.px[i]) { anyAlpha = true; break; }
    if (!anyAlpha) for (size_t i = 3; i < out.px.size(); i += 4) out.px[i] = 255;
    return true;
}

static HICON WindowHicon(HWND h) {
    DWORD_PTR r = 0;
    if (SendMessageTimeoutW(h, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 150, &r) && r) return (HICON)r;
    r = 0;
    if (SendMessageTimeoutW(h, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 150, &r) && r) return (HICON)r;
    if (HICON i = (HICON)GetClassLongPtrW(h, GCLP_HICON)) return i;
    return (HICON)GetClassLongPtrW(h, GCLP_HICONSM);
}

// the icon the taskbar button shows for this window
static bool GrabWindowIcon(HWND h, IconData& out) {
    HICON ic = WindowHicon(h);
    if (!ic) return false;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = kRecentIconSize;
    bi.bmiHeader.biHeight = -kRecentIconSize;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC dc = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(dc);
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (dib && bits) {
        HGDIOBJ old = SelectObject(mem, dib);
        memset(bits, 0, kRecentIconSize * kRecentIconSize * 4);
        DrawIconEx(mem, 0, 0, ic, kRecentIconSize, kRecentIconSize, 0, nullptr, DI_NORMAL);
        GdiFlush();
        out.w = out.h = kRecentIconSize;
        out.px.assign((BYTE*)bits, (BYTE*)bits + kRecentIconSize * kRecentIconSize * 4);
        SelectObject(mem, old);
        bool anyAlpha = false;
        for (size_t i = 3; i < out.px.size(); i += 4) if (out.px[i]) { anyAlpha = true; break; }
        if (!anyAlpha)   // old-style icon without an alpha channel
            for (size_t i = 0; i < out.px.size(); i += 4)
                if (out.px[i] | out.px[i + 1] | out.px[i + 2]) out.px[i + 3] = 255;
        ok = true;
    }
    if (dib) DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, dc);
    return ok;
}

static std::wstring IconValueName(const std::wstring& key) {
    wchar_t b[48];
    swprintf_s(b, L"qlicon_%llx.bin", (unsigned long long)std::hash<std::wstring>{}(key));
    return b;
}

static void SaveIcon(const std::wstring& key, const IconData& ic) {
    if (ic.w <= 0 || ic.w > kRecentIconSize || ic.h <= 0 || ic.h > kRecentIconSize || ic.px.size() != (size_t)ic.w * ic.h * 4) return;
    std::vector<BYTE> buf(12 + ic.px.size());
    int hdr[3] = {ic.w, ic.h, ic.src};
    memcpy(buf.data(), hdr, 12);
    memcpy(buf.data() + 12, ic.px.data(), ic.px.size());
    try {
        widgetstorage::PersonalFolder(L"QuickLaunchIcons").Write(IconValueName(key).c_str(), buf.data(), buf.size());
    } catch (...) {
        Wh_Log(L"Could not save protected Quick Launch icon");
    }
}

static bool LoadSavedIcon(const std::wstring& key, IconData& ic) {
    std::string buf;
    try {
        if (!widgetstorage::PersonalFolder(L"QuickLaunchIcons").Read(
                IconValueName(key).c_str(), 12 + kRecentIconSize * kRecentIconSize * 4, buf)) return false;
    } catch (...) {
        return false;
    }
    size_t n = buf.size();
    if (n < 12) return false;
    int hdr[3];
    memcpy(hdr, buf.data(), 12);
    if (hdr[0] <= 0 || hdr[0] > kRecentIconSize || hdr[1] <= 0 || hdr[1] > kRecentIconSize || n != 12 + (size_t)hdr[0] * hdr[1] * 4) return false;
    ic.w = hdr[0]; ic.h = hdr[1]; ic.src = hdr[2];
    ic.px.assign(buf.begin() + 12, buf.begin() + n);
    return true;
}

// icon + name: app ID first, then the window's own icon, then the exe
static void LoadAppIcon(const AppInfo& a, HWND hwnd, IconData& ic, std::wstring& name) {
    auto fromItem = [&](const std::wstring& path, bool wantIcon, bool useDesc) -> bool {
        com_ptr<IShellItem2> item;
        if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(item.put())))) return false;
        PWSTR p = nullptr;
        if (name.empty()) {
            if (useDesc) {
                if (SUCCEEDED(item->GetString(kPkeyFileDesc, &p)) && p) { name = p; CoTaskMemFree(p); }
            } else if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &p)) && p) { name = p; CoTaskMemFree(p); }
        }
        if (!wantIcon) return true;
        ic = IconData{};
        auto f = item.try_as<IShellItemImageFactory>();
        return f && GrabIcon(f.get(), ic);
    };

    bool got = false;
    if (!a.aumid.empty()) {
        got = fromItem(L"shell:AppsFolder\\" + a.aumid, true, false);
        if (got) ic.src = 1;
    }
    if (!got && hwnd) {
        ic = IconData{};
        got = GrabWindowIcon(hwnd, ic);
        if (got) ic.src = 1;
    }
    if (!got && !a.exe.empty()) {
        got = fromItem(a.exe, true, true);
        if (got) ic.src = 0;
    }
    if (!got) ic = IconData{};
    if (name.empty() && !a.exe.empty()) fromItem(a.exe, false, true);
    if (name.empty()) {
        std::wstring path = !a.exe.empty() ? a.exe : a.aumid;
        size_t sl = path.find_last_of(L'\\');
        name = sl == std::wstring::npos ? path : path.substr(sl + 1);
        if (name.size() > 4 && Lower(name.substr(name.size() - 4)) == L".exe") name.resize(name.size() - 4);
    }
}

struct QlHit { DWORD pid; AppInfo app; HWND hwnd; };
struct QlIdentity {
    DWORD pid, tid;
    AppInfo app;
    ULONGLONG expires;
    bool seen;
};
struct QlScan {
    std::map<HWND,QlIdentity> cache;
    std::vector<QlHit> hits;
    ULONGLONG now;
};

static BOOL CALLBACK QlScanProc(HWND h, LPARAM lp) {
    auto& scan = *reinterpret_cast<QlScan*>(lp);
    if (g_qlStop) return FALSE;
    if (!IsAppWindow(h)) return TRUE;
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(h, &pid);
    if (!tid || !pid) return TRUE;
    auto& entry = scan.cache[h];
    if (entry.pid!=pid || entry.tid!=tid || scan.now>=entry.expires) {
        AppInfo app;
        if (!KeyForWindow(h,app)) return TRUE;
        // Recheck new windows once on the next scan for late app IDs.
        bool stable = entry.pid==pid && entry.tid==tid && entry.app.key==app.key;
        entry = {pid,tid,std::move(app),scan.now+(stable ? 30000 : 0),true};
    }
    entry.seen = true;
    scan.hits.push_back({pid,entry.app,h});
    return TRUE;
}

struct QlFindCtx { const AppInfo* app; HWND found; };

static BOOL CALLBACK QlFindProc(HWND h, LPARAM lp) {
    auto* c = (QlFindCtx*)lp;
    if (!IsAppWindow(h)) return TRUE;
    std::wstring wa, we;
    WindowIdentity(h, wa, we);
    if (AppMatches(*c->app, wa, we)) { c->found = h; return FALSE; }
    return TRUE;
}

// Out-of-context WinEvents run on the tracker thread. Keep the callback
// small, and do shell/COM work outside it to avoid reentrant history updates.
static thread_local bool qlWindowChanged = false;
static void CALLBACK QlWindowEvent(HWINEVENTHOOK, DWORD event, HWND window,
                                   LONG object, LONG child, DWORD, DWORD) {
    if (!window || !g_qlEnabled || g_qlStop) return;
    if (event == EVENT_OBJECT_SHOW &&
        (object != OBJID_WINDOW || child != 0 ||
         GetAncestor(window, GA_ROOT) != window ||
         (GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_TOOLWINDOW))) return;
    qlWindowChanged = true;
}

struct QlEvents {
    HWINEVENTHOOK shown = nullptr, foreground = nullptr;
    void Connect() {
        constexpr DWORD flags = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
        shown = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, QlWindowEvent, 0, 0, flags);
        foreground = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, QlWindowEvent, 0, 0, flags);
        if (!shown || !foreground) Wh_Log(L"Quick Launch: using periodic fallback for missing window events");
    }
    void Disconnect() {
        if (shown) UnhookWinEvent(shown);
        if (foreground) UnhookWinEvent(foreground);
        shown = foreground = nullptr;
    }
    bool Wait(DWORD timeout) {
        const auto end = GetTickCount64() + timeout;
        HANDLE wake = g_qlWake.get();
        while (g_qlEnabled && !g_qlStop && !qlWindowChanged) {
            auto now = GetTickCount64();
            if (now >= end) break;
            DWORD result = MsgWaitForMultipleObjectsEx(1, &wake, static_cast<DWORD>(end-now),
                                                       QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (result == WAIT_FAILED) return false;
            if (result != WAIT_OBJECT_0 + 1) break;
            MSG msg{};
            for (int i = 0; i < 32 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++i) {
                if (msg.message == WM_QUIT) return false;
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        return !g_qlStop;
    }
};

static void QlTracker() {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    LoadRecent();
    {
        std::vector<std::wstring> keys;
        { std::lock_guard<std::mutex> lk(g_qlMu); keys = g_recent; }
        for (auto& k : keys) {
            IconData ic;
            if (LoadSavedIcon(k, ic)) { std::lock_guard<std::mutex> lk(g_qlMu); g_icons[k] = std::move(ic); ++g_qlRevision; }
        }
    }

    std::set<std::pair<DWORD, std::wstring>> known;
    bool first = true;

    QlScan scan{};
    QlEvents events;
    while (!g_qlStop) {
        if (!g_qlEnabled) {
            events.Disconnect();
            known.clear();
            scan = {};
            first = true;
            if (WaitForSingleObject(g_qlWake.get(), INFINITE) != WAIT_OBJECT_0) break;
            continue;
        }
        if (first) events.Connect();
        // A second pass picks up window titles and app IDs assigned after Show.
        bool settle = first || qlWindowChanged;
        qlWindowChanged = false;
        scan.now = GetTickCount64();
        scan.hits.clear();
        for (auto& pair : scan.cache) pair.second.seen=false;
        EnumWindows(QlScanProc, reinterpret_cast<LPARAM>(&scan));
        if (g_qlStop) break;
        if (!g_qlEnabled) continue;
        std::erase_if(scan.cache, [](auto const& pair){ return !pair.second.seen; });

        std::set<std::pair<DWORD, std::wstring>> cur;
        std::vector<QlHit> fresh;         // z-order, topmost first
        for (auto& h : scan.hits) {
            auto key = std::make_pair(h.pid, h.app.key);
            if (cur.insert(key).second && !known.count(key)) fresh.push_back(h);
        }
        if (first) {
            for (auto& h : fresh) RecordUse(h.app, false);          // seed with what's already open
        } else {
            for (auto it = fresh.rbegin(); it != fresh.rend(); ++it) RecordUse(it->app, true);
        }
        known = std::move(cur);
        first = false;

        // capture the real taskbar icon while the window is open
        for (auto& h : fresh) {
            IconData ic;
            std::wstring name;
            LoadAppIcon(h.app, h.hwnd, ic, name);
            std::lock_guard<std::mutex> lk(g_qlMu);
            if (std::find(g_recent.begin(), g_recent.end(), h.app.key) == g_recent.end()) continue;
            if (ic.w > 0) {
                auto it = g_icons.find(h.app.key);
                if (it == g_icons.end() || it->second.w == 0 || it->second.src <= ic.src) {
                    g_icons[h.app.key] = ic;
                    ++g_qlRevision;
                    SaveIcon(h.app.key, ic);
                }
            }
            auto ap = g_apps.find(h.app.key);
            if (ap != g_apps.end() && !name.empty() && ap->second.name != name) {
                ap->second.name = name;
                SaveRecentLocked();
            }
        }

        // remembered apps that still have no icon (not open right now)
        std::vector<std::wstring> want;
        { std::lock_guard<std::mutex> lk(g_qlMu); want = g_recent; }
        for (auto& key : want) {
            AppInfo a;
            {
                std::lock_guard<std::mutex> lk(g_qlMu);
                if (!g_apps.count(key) || g_icons.count(key)) continue;
                a = g_apps[key];
            }
            IconData ic;
            std::wstring name = a.name;
            LoadAppIcon(a, nullptr, ic, name);
            std::lock_guard<std::mutex> lk(g_qlMu);
            if (!g_apps.count(key)) continue;
            if (!name.empty() && g_apps[key].name != name) { g_apps[key].name = name; SaveRecentLocked(); }
            if (ic.w > 0) SaveIcon(key, ic);
            g_icons[key] = std::move(ic);            // w == 0 means "no icon", not retried
            ++g_qlRevision;
        }

        DWORD fallback = events.shown && events.foreground ? 30000 : 1500;
        if (!events.Wait(settle ? 500 : fallback)) break;
    }
    events.Disconnect();
    CoUninitialize();
}

static void SetQuickLaunchTracking(bool enabled) {
    std::lock_guard guard(g_qlWaitMu);
    if (g_qlStop || g_qlEnabled == enabled) return;
    if (enabled && !g_qlThread) {
        g_qlWake.attach(CreateEventW(nullptr, FALSE, FALSE, nullptr));
        if (!g_qlWake) { Wh_Log(L"Quick Launch: could not create wake event"); return; }
        g_qlEnabled = true;
        try { g_qlThread.emplace(QlTracker); }
        catch (...) { g_qlEnabled = false; Wh_Log(L"Quick Launch: could not start tracker"); }
        return;
    }
    g_qlEnabled = enabled;
    if (g_qlWake) SetEvent(g_qlWake.get());
}

// Respect the foreground policy without coupling input queues or sending keys.
static void RequestForeground(HWND h) {
    if (!IsWindow(h)) return;
    if (IsIconic(h)) ShowWindowAsync(h, SW_RESTORE);
    SetForegroundWindow(h);
}

// focus the app's window if it's open; otherwise launch it and focus it once its window appears
static void ActivateApp(std::wstring key) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    AppInfo app;
    {
        std::lock_guard<std::mutex> lk(g_qlMu);
        auto it = g_apps.find(key);
        if (it == g_apps.end()) { CoUninitialize(); return; }
        app = it->second;
    }

    QlFindCtx ctx{&app, nullptr};
    EnumWindows(QlFindProc, (LPARAM)&ctx);
    if (ctx.found) {
        RequestForeground(ctx.found);
        CoUninitialize();
        return;
    }

    if (IsUwpAumid(app.aumid)) {
        std::wstring target = L"shell:AppsFolder\\" + app.aumid;
        ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    } else if (LocalProgram(app.exe)) {
        ShellExecuteW(nullptr, L"open", app.exe.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    } else {
        Wh_Log(L"Quick Launch skipped a missing or non-local program");
        CoUninitialize();
        return;
    }

    // wait for the new window, then focus it
    for (int i = 0; i < 50 && !g_qlStop; i++) {
        Sleep(200);
        ctx.found = nullptr;
        EnumWindows(QlFindProc, (LPARAM)&ctx);
        if (ctx.found) {
            Sleep(150);                 // let the app finish showing itself
            RequestForeground(ctx.found);
            break;
        }
    }
    CoUninitialize();
}

static std::wstring QuickLaunchWidget() {
    return LR"X(<Border CornerRadius="8" Background="#20888888" BorderBrush="#10000000" BorderThickness="1" Padding="10"><Grid><TextBlock Text="Quick Launch" FontSize="13" FontWeight="SemiBold" VerticalAlignment="Top" />
<Button Name="QlSwitch" HorizontalAlignment="Right" VerticalAlignment="Top" Margin="0,-3,0,0"
 Width="22" Height="22" MinWidth="0" MinHeight="0" Padding="0" Background="Transparent" BorderThickness="0"
 Visibility="Collapsed" AutomationProperties.Name="Switch Quick Launch layout" ToolTipService.ToolTip="Switch layout">
 <FontIcon FontFamily="Segoe Fluent Icons" Glyph="&#xE8AB;" FontSize="13"/>
</Button>
<Grid Name="QlGrid" Margin="0,26,0,0" /><TextBlock Name="QlEmpty" Text="Apps you open appear here" FontSize="11" Opacity="0.6" TextWrapping="Wrap" TextAlignment="Center" HorizontalAlignment="Center" VerticalAlignment="Center" Margin="0,14,0,0" /></Grid></Border>)X";
}

static void WireQuickLaunch(FrameworkElement const& r) {
    auto grid = Get<Grid>(r, L"QlGrid");
    auto empty = Get<UIElement>(r, L"QlEmpty");
    if (!grid || !empty) return;

    const int width = Grid::GetColumnSpan(r), height = Grid::GetRowSpan(r);
    const bool square = width == 2 && height == 2;
    auto toggle = Get<Button>(r,L"QlSwitch");
    Show(toggle,square);
    const auto setting = std::wstring(L"quickLaunchMode_") +
        std::wstring(unbox_value_or<hstring>(r.Tag(),L"").c_str());
    auto mode = std::make_shared<int>(square ? std::clamp((int)userstore::GetInt(setting.c_str(),0),0,2) : 0);

    struct Cell { Button btn; Image img; TextBlock label; };
    auto cells = std::make_shared<std::vector<Cell>>();
    auto shown = std::make_shared<std::vector<std::wstring>>();
    auto bmps = std::make_shared<std::map<std::wstring, Media::Imaging::WriteableBitmap>>();
    auto templates = std::make_shared<std::map<int,DataTemplate>>();
    auto rendered = std::make_shared<uint64_t>(~uint64_t{0});

    auto cellTemplate = [templates](int layout) {
        if (auto it=templates->find(layout); it!=templates->end()) return it->second;
        std::wstring markup = L"<DataTemplate";
        markup += kNs;
        markup += LR"X(><Button HorizontalAlignment="Stretch" VerticalAlignment="Stretch"
 HorizontalContentAlignment="Stretch" VerticalContentAlignment="Center"
 MinWidth="0" MinHeight="0" Padding="0" BorderThickness="0" CornerRadius="6" Visibility="Collapsed")X";
        if (!layout) {
            markup += LR"X( Background="Transparent"><Image Name="Icon" Width="32" Height="32" HorizontalAlignment="Center"/>)X";
        } else {
            markup += LR"X( Background="{ThemeResource SystemControlBackgroundChromeMediumLowBrush}">)X";
            markup += layout==1 ? LR"X(<Grid Margin="8,0"><Grid.ColumnDefinitions>
 <ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>
 <Image Name="Icon" Width="32" Height="32" Margin="0,0,8,0"/>
 <TextBlock Name="Label" Grid.Column="1" FontSize="12" VerticalAlignment="Center" TextTrimming="CharacterEllipsis"/></Grid>)X"
                           : LR"X(<StackPanel Spacing="5" Margin="3,0">
 <Image Name="Icon" Width="32" Height="32" HorizontalAlignment="Center"/>
 <TextBlock Name="Label" FontSize="11" TextAlignment="Center" TextTrimming="CharacterEllipsis"/></StackPanel>)X";
        }
        markup += L"</Button></DataTemplate>";
        auto result=Markup::XamlReader::Load(markup).as<DataTemplate>();
        templates->emplace(layout,result);
        return result;
    };
    auto arrange = [=] {
        const bool list = *mode == 1, cards = *mode == 2;
        const int cols = list ? 2 : 2*width, rows = cards ? 3 : 2*height;
        auto pattern=cellTemplate(*mode);
        grid.Children().Clear();
        grid.ColumnDefinitions().Clear();
        grid.RowDefinitions().Clear();
        grid.RowSpacing(*mode ? 6 : 0);
        grid.ColumnSpacing(*mode ? 6 : 0);
        for (int i=0; i<cols; ++i) grid.ColumnDefinitions().Append(ColumnDefinition());
        for (int i=0; i<rows; ++i) grid.RowDefinitions().Append(RowDefinition());
        cells->clear();
        shown->assign(cols*rows,L"");
        *rendered=~uint64_t{0};
        for (int i=0; i<cols*rows; ++i) {
            auto b = pattern.LoadContent().as<Button>();
            auto img = Get<Image>(b,L"Icon");
            auto label = Get<TextBlock>(b,L"Label");
            Grid::SetRow(b, i / cols);
            Grid::SetColumn(b, i % cols);
            WIDGET_EVENT(b, Click)([shown, i](auto&&, auto&&) {
                if (i >= (int)shown->size()) return;
                auto key = (*shown)[i];
                if (key.empty()) return;
                BumpRecent(key);
                lifetime::Track(std::async(std::launch::async, ActivateApp, key));
            });
            grid.Children().Append(b);
            cells->push_back({b,img,label});
        }
    };
    arrange();

    auto refresh = [=] {
        const int total = static_cast<int>(cells->size());
        std::vector<std::pair<std::wstring, std::wstring>> items;   // aumid, name
        std::vector<std::pair<std::wstring, IconData>> need;
        uint64_t revision;
        {
            std::lock_guard<std::mutex> lk(g_qlMu);
            revision=g_qlRevision;
            if (*rendered==revision) return;
            for (auto& a : g_recent) {
                if ((int)items.size() >= total) break;
                auto ic = g_icons.find(a);
                if (ic == g_icons.end() || ic->second.w == 0) continue;
                std::wstring nm = a.substr(2);
                auto ap = g_apps.find(a);
                if (ap != g_apps.end() && !ap->second.name.empty()) nm = ap->second.name;
                else {
                    auto separator = nm.find_last_of(L"\\/");
                    if (separator != std::wstring::npos) nm.erase(0,separator+1);
                    if (Lower(nm).ends_with(L".exe")) nm.resize(nm.size()-4);
                    if (auto bang = nm.find(L'!'); bang != std::wstring::npos) {
                        nm.resize(bang);
                        if (auto publisher = nm.rfind(L'_'); publisher != std::wstring::npos)
                            nm.resize(publisher);
                        if (auto dot = nm.rfind(L'.'); dot != std::wstring::npos)
                            nm.erase(0,dot+1);
                    }
                }
                items.push_back({a, nm});
                if (!bmps->count(a)) need.push_back({a, ic->second});
            }
        }
        std::erase_if(*bmps,[&](auto const& cached) {
            return std::none_of(items.begin(),items.end(),[&](auto const& item) {
                return item.first == cached.first;
            });
        });
        for (auto& n : need) {
            Media::Imaging::WriteableBitmap wb(n.second.w, n.second.h);
            auto pixbuf = wb.PixelBuffer();
            IBufferByteAccessQL* access = nullptr;
            if (SUCCEEDED(((::IUnknown*)winrt::get_abi(pixbuf))->QueryInterface(kIidBufferByteAccess, (void**)&access)) && access) {
                uint8_t* dst = nullptr;
                if (SUCCEEDED(access->Buffer(&dst)) && dst) {
                    memcpy(dst, n.second.px.data(), n.second.px.size());
                    wb.Invalidate();
                    bmps->insert_or_assign(n.first, wb);
                }
                access->Release();
            }
        }
        bool same = true;
        for (int i = 0; i < total; i++) {
            const std::wstring want = i < (int)items.size() ? items[i].first : L"";
            auto& label = (*cells)[i].label;
            if ((*shown)[i] != want ||
                (i < (int)items.size() && label && label.Text() != items[i].second.c_str())) {
                same = false;
                break;
            }
        }
        Show(empty, items.empty());
        if (same) { *rendered=revision; return; }
        for (int i = 0; i < total; i++) {
            auto& c = (*cells)[i];
            if (i < (int)items.size()) {
                (*shown)[i] = items[i].first;
                if (c.label) c.label.Text(items[i].second);
                c.img.Source(bmps->at(items[i].first));
                ToolTipService::SetToolTip(c.btn, box_value(hstring(items[i].second)));
                c.btn.Visibility(Visibility::Visible);
            } else {
                (*shown)[i].clear();
                c.btn.Visibility(Visibility::Collapsed);
            }
        }
        *rendered=revision;
    };

    if (square) {
        WIDGET_EVENT(toggle, Click)([=](auto&&,auto&&) {
            *mode = (*mode + 1) % 3;
            userstore::SetInt(setting.c_str(),*mode);
            arrange();
            refresh();
        });
    }
    DispatcherTimer t;
    t.Interval(std::chrono::seconds(1));
    startvisibility::Poll(r,t,refresh);
}
// ===========================================================================
// System stats (NET / RAM / CPU / GPU tiles)
//   Windhawk helper    : collector thread samples PDH / DXGI / D3DKMT and hands every
//                        sample to the Start menu over a named pipe (no files)
//   Start menu process : reads the pipe once per second and draws the tiles
// ===========================================================================
namespace sysstats {

using namespace winrt::Windows::Data::Json;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::UI::Xaml::Media;

using XPolygon = winrt::Windows::UI::Xaml::Shapes::Polygon;
using XPolyline = winrt::Windows::UI::Xaml::Shapes::Polyline;

static constexpr int kSamples = 31;     // graph points (about 30 seconds)
static constexpr int kHistory = 2*kSamples+1; // wide graph plus two edge samples
static constexpr int kScrollRun=60;
static constexpr double kH = 152.0;

static HANDLE g_stopEvent = nullptr;
static HANDLE g_thread = nullptr;

static std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = (wchar_t)std::towlower(c);
    return s;
}

static std::wstring Trim(std::wstring s) {
    auto notSpace = [](wchar_t c) { return !iswspace(c); };
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
    s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
    return s;
}

struct Config {
    std::wstring networkAdapter;
    std::wstring gpuName;
    std::wstring lhmUrl;
};

static std::mutex g_cfgLock;
static Config g_cfg;
static std::atomic<int> g_cfgVersion{0};

static std::wstring ReadStringSetting(PCWSTR name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring s = Trim(v ? v : L"");
    Wh_FreeStringSetting(v);
    return s;
}

static void LoadSettings() {
    Config c;
    c.networkAdapter = ReadStringSetting(L"networkAdapter");
    c.gpuName = ReadStringSetting(L"gpuName");
    c.lhmUrl = ReadStringSetting(L"lhmUrl");
    std::lock_guard<std::mutex> l(g_cfgLock);
    if (g_cfg.networkAdapter == c.networkAdapter && g_cfg.gpuName == c.gpuName &&
        g_cfg.lhmUrl == c.lhmUrl) return;
    g_cfg = c;
    g_cfgVersion++;
}

static Config GetConfig() {
    std::lock_guard<std::mutex> l(g_cfgLock);
    return g_cfg;
}

struct Stats {
    long long netUp = -1, netDown = -1;           // bytes per second
    long long ramUsed = -1, ramTotal = -1;        // bytes
    int ramPct10 = -1;                            // tenths of a percent
    int cpuPct10 = -1, cpuMHz = -1, cpuTemp10 = -1;
    int gpuPct10 = -1, gpuTemp10 = -1;
    long long gpuVramUsed = -1, gpuVramTotal = -1;
};

struct NamedVal {
    std::wstring name;
    double v;
};

static PDH_HQUERY g_q = nullptr;
static PDH_HCOUNTER g_cNetIn = nullptr, g_cNetOut = nullptr, g_cCpuUtil = nullptr, g_cCpuPerf = nullptr;
static PDH_HCOUNTER g_cGpuEng = nullptr, g_cGpuMem = nullptr;
static double g_baseMHz = 0;
static ULONGLONG g_installedBytes = 0;
static std::wstring g_gpuLuidStr;
static ULONGLONG g_gpuVramTotal = 0;
static int g_cpuTemp10 = -1;

// minimal D3DKMT declarations (same layout as the Windows driver kit headers)
struct KmtOpenAdapterFromLuid { LUID AdapterLuid; UINT hAdapter; };
struct KmtQueryAdapterInfo { UINT hAdapter; UINT Type; PVOID pPrivateDriverData; UINT PrivateDriverDataSize; };
struct KmtCloseAdapter { UINT hAdapter; };
struct KmtAdapterPerfData {
    UINT PhysicalAdapterIndex;
    ULONGLONG MemoryFrequency;
    ULONGLONG MaxMemoryFrequency;
    ULONGLONG MaxMemoryFrequencyOC;
    ULONGLONG MemoryBandwidth;
    ULONGLONG PCIEBandwidth;
    ULONG FanRPM;
    ULONG Power;
    ULONG Temperature;
    UCHAR PowerStateOverride;
};
typedef LONG(WINAPI* PFN_KmtOpen)(KmtOpenAdapterFromLuid*);
typedef LONG(WINAPI* PFN_KmtQuery)(KmtQueryAdapterInfo*);
typedef LONG(WINAPI* PFN_KmtClose)(KmtCloseAdapter*);
static PFN_KmtOpen g_kmtOpen = nullptr;
static PFN_KmtQuery g_kmtQuery = nullptr;
static PFN_KmtClose g_kmtClose = nullptr;
static UINT g_kmtAdapter = 0;
static HMODULE g_ownedGdi = nullptr;

static const GUID kIidFactory1 = {0x770aae78, 0xf26f, 0x4dba, {0xa8, 0x29, 0x25, 0x3c, 0x83, 0xd1, 0xb3, 0x87}};

static bool GetScalar(PDH_HCOUNTER h, double& out) {
    PDH_FMT_COUNTERVALUE val = {};
    if (PdhGetFormattedCounterValue(h, PDH_FMT_DOUBLE, nullptr, &val) != ERROR_SUCCESS) return false;
    if (val.CStatus != PDH_CSTATUS_VALID_DATA && val.CStatus != PDH_CSTATUS_NEW_DATA) return false;
    out = val.doubleValue;
    return true;
}

static bool GetArray(PDH_HCOUNTER h, std::vector<NamedVal>& out) {
    DWORD bytes = 0, count = 0;
    PDH_STATUS st = PdhGetFormattedCounterArrayW(h, PDH_FMT_DOUBLE, &bytes, &count, nullptr);
    if (st != static_cast<PDH_STATUS>(PDH_MORE_DATA) || bytes == 0) return false;
    std::vector<BYTE> buf(bytes);
    auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buf.data());
    st = PdhGetFormattedCounterArrayW(h, PDH_FMT_DOUBLE, &bytes, &count, items);
    if (st != ERROR_SUCCESS) return false;
    out.reserve(count);
    for (DWORD i = 0; i < count; i++) {
        DWORD cs = items[i].FmtValue.CStatus;
        if (cs != PDH_CSTATUS_VALID_DATA && cs != PDH_CSTATUS_NEW_DATA) continue;
        NamedVal nv;
        nv.name = items[i].szName ? items[i].szName : L"";
        nv.v = items[i].FmtValue.doubleValue;
        out.push_back(nv);
    }
    return true;
}

static bool NetIncluded(std::wstring const& nameLower, std::wstring const& filterLower) {
    if (!filterLower.empty()) return nameLower.find(filterLower) != std::wstring::npos;
    static const wchar_t* bad[] = {L"loopback", L"isatap", L"teredo", L"pseudo", L"virtual", L"vmware",
                                   L"virtualbox", L"hyper-v", L"vethernet", L"wan miniport", L"kernel debug",
                                   L"wi-fi direct", L"6to4", L"tunnel", L"bluetooth", L"vpn", L"npcap"};
    for (auto b : bad) {
        if (nameLower.find(b) != std::wstring::npos) return false;
    }
    return true;
}

static int CpuPct10FromTimes() {
    static ULONGLONG pi = 0, pk = 0, pu = 0;
    static bool have = false;
    FILETIME fi, fk, fu;
    if (!GetSystemTimes(&fi, &fk, &fu)) return -1;
    auto q = [](FILETIME f) {
        ULARGE_INTEGER x;
        x.LowPart = f.dwLowDateTime;
        x.HighPart = f.dwHighDateTime;
        return (ULONGLONG)x.QuadPart;
    };
    ULONGLONG i = q(fi), k = q(fk), u = q(fu);
    int result = -1;
    if (have) {
        ULONGLONG di = i - pi, dk = k - pk, du = u - pu;
        ULONGLONG total = dk + du;  // kernel time already includes idle time
        if (total > 0) result = (int)(((total - di) * 1000ULL) / total);
    }
    pi = i; pk = k; pu = u;
    have = true;
    return result;
}

typedef BOOL(WINAPI* PFN_GetInstalledMem)(PULONGLONG);

static void ReadStaticInfo() {
    DWORD mhz = 0, sz = sizeof(mhz);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", L"~MHz",
                     RRF_RT_REG_DWORD, nullptr, &mhz, &sz) == ERROR_SUCCESS) {
        g_baseMHz = (double)mhz;
    }
    HMODULE k = GetModuleHandleW(L"kernel32.dll");
    auto fn = k ? reinterpret_cast<PFN_GetInstalledMem>(GetProcAddress(k, "GetPhysicallyInstalledSystemMemory"))
                : nullptr;
    ULONGLONG kb = 0;
    if (fn && fn(&kb) && kb > 0) g_installedBytes = kb * 1024ULL;
    Wh_Log(L"Base CPU speed %.0f MHz, installed memory %llu bytes", g_baseMHz, (unsigned long long)g_installedBytes);
}

static void SelectGpu(Config const& cfg) {
    if (g_kmtAdapter && g_kmtClose) {
        KmtCloseAdapter c = {g_kmtAdapter};
        g_kmtClose(&c);
    }
    g_kmtAdapter = 0;
    g_gpuLuidStr.clear();
    g_gpuVramTotal = 0;

    IDXGIFactory1* factory = nullptr;
    if (FAILED(CreateDXGIFactory1(kIidFactory1, reinterpret_cast<void**>(&factory))) || !factory) {
        Wh_Log(L"DXGI factory unavailable");
        return;
    }
    std::wstring filter = Lower(cfg.gpuName);
    DXGI_ADAPTER_DESC1 best = {};
    bool found = false;
    for (UINT i = 0;; i++) {
        IDXGIAdapter1* a = nullptr;
        if (factory->EnumAdapters1(i, &a) == DXGI_ERROR_NOT_FOUND || !a) break;
        DXGI_ADAPTER_DESC1 d = {};
        a->GetDesc1(&d);
        a->Release();
        if (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) continue;
        if (!filter.empty() && Lower(d.Description).find(filter) == std::wstring::npos) continue;
        if (!found || d.DedicatedVideoMemory > best.DedicatedVideoMemory) {
            best = d;
            found = true;
        }
    }
    factory->Release();
    if (!found) {
        Wh_Log(L"No matching GPU found");
        return;
    }

    wchar_t luid[64];
    swprintf(luid, 64, L"luid_0x%08x_0x%08x", (unsigned)best.AdapterLuid.HighPart, (unsigned)best.AdapterLuid.LowPart);
    g_gpuLuidStr = Lower(luid);
    g_gpuVramTotal = (ULONGLONG)best.DedicatedVideoMemory;
    Wh_Log(L"GPU selected: %s (%s)", best.Description, g_gpuLuidStr.c_str());

    HMODULE gdi = GetModuleHandleW(L"gdi32.dll");
    if (!gdi) gdi = g_ownedGdi = LoadLibraryW(L"gdi32.dll");
    if (gdi) {
        g_kmtOpen = reinterpret_cast<PFN_KmtOpen>(GetProcAddress(gdi, "D3DKMTOpenAdapterFromLuid"));
        g_kmtQuery = reinterpret_cast<PFN_KmtQuery>(GetProcAddress(gdi, "D3DKMTQueryAdapterInfo"));
        g_kmtClose = reinterpret_cast<PFN_KmtClose>(GetProcAddress(gdi, "D3DKMTCloseAdapter"));
        if (g_kmtOpen && g_kmtQuery && g_kmtClose) {
            KmtOpenAdapterFromLuid o = {};
            o.AdapterLuid = best.AdapterLuid;
            LONG st = g_kmtOpen(&o);
            if (st == 0) g_kmtAdapter = o.hAdapter;
            else Wh_Log(L"D3DKMTOpenAdapterFromLuid failed: 0x%08X", (unsigned)st);
        }
    }
}

static int ReadGpuTemp10() {
    static bool logged = false;
    if (!g_kmtQuery || !g_kmtAdapter) return -1;
    KmtAdapterPerfData pd = {};
    KmtQueryAdapterInfo q = {};
    q.hAdapter = g_kmtAdapter;
    q.Type = 62;  // adapter performance data
    q.pPrivateDriverData = &pd;
    q.PrivateDriverDataSize = sizeof(pd);
    LONG st = g_kmtQuery(&q);
    if (st != 0) {
        if (!logged) {
            logged = true;
            Wh_Log(L"GPU temperature query failed: 0x%08X", (unsigned)st);
        }
        return -1;
    }
    ULONG t = pd.Temperature;
    if (t == 0) return -1;
    return static_cast<int>(t);  // D3DKMT_ADAPTER_PERFDATA uses tenths of a degree.
}

// ---- optional CPU temperature from LibreHardwareMonitor's web server ------

struct WinHttpHandle {
    HINTERNET h = nullptr;
    WinHttpHandle() = default;
    explicit WinHttpHandle(HINTERNET handle) : h(handle) {}
    WinHttpHandle(WinHttpHandle const&) = delete;
    WinHttpHandle& operator=(WinHttpHandle const&) = delete;
    ~WinHttpHandle() {
        if (h) WinHttpCloseHandle(h);
    }
};

static bool HttpGetLocal(std::wstring const& url, std::wstring& out) {
    wchar_t host[256] = {};
    wchar_t path[1024] = {};
    wchar_t extra[2048] = {};
    URL_COMPONENTS uc = {};
    uc.dwStructSize = sizeof(uc);
    uc.lpszHostName = host;
    uc.dwHostNameLength = ARRAYSIZE(host);
    uc.lpszUrlPath = path;
    uc.dwUrlPathLength = ARRAYSIZE(path);
    uc.lpszExtraInfo = extra;
    uc.dwExtraInfoLength = ARRAYSIZE(extra);
    if (!WinHttpCrackUrl(url.c_str(), (DWORD)url.size(), 0, &uc)) return false;

    WinHttpHandle session(WinHttpOpen(L"StartMenuSystemStats/0.1", WINHTTP_ACCESS_TYPE_NO_PROXY,
                                      WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session.h) return false;
    WinHttpSetTimeouts(session.h, 2000, 2000, 2000, 2000);
    WinHttpHandle connect(WinHttpConnect(session.h, host, uc.nPort, 0));
    if (!connect.h) return false;
    std::wstring target = std::wstring(path) + extra;
    DWORD flags = (uc.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    WinHttpHandle req(WinHttpOpenRequest(connect.h, L"GET", target.c_str(), nullptr, WINHTTP_NO_REFERER,
                                         WINHTTP_DEFAULT_ACCEPT_TYPES, flags));
    if (!req.h) return false;
    if (!WinHttpSendRequest(req.h, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) return false;
    if (!WinHttpReceiveResponse(req.h, nullptr)) return false;

    DWORD status = 0, sz = sizeof(status);
    if (!WinHttpQueryHeaders(req.h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX) ||
        status != 200) {
        return false;
    }
    std::string body;
    for (;;) {
        DWORD avail = 0;
        if (!WinHttpQueryDataAvailable(req.h, &avail)) return false;
        if (avail == 0) break;
        size_t old = body.size();
        body.resize(old + avail);
        DWORD read = 0;
        if (!WinHttpReadData(req.h, &body[old], avail, &read)) return false;
        body.resize(old + read);
        if (body.size() > 4 * 1024 * 1024) return false;
    }
    if (body.empty()) return false;
    int n = MultiByteToWideChar(CP_UTF8, 0, body.data(), (int)body.size(), nullptr, 0);
    if (n <= 0) return false;
    out.assign((size_t)n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, body.data(), (int)body.size(), out.data(), n);
    return true;
}

static bool HasAny(std::wstring const& lowerName, std::initializer_list<const wchar_t*> keys) {
    for (auto k : keys) {
        if (lowerName.find(k) != std::wstring::npos) return true;
    }
    return false;
}

struct LhmResult {
    double cpu = -1;
    int cpuScore = 0;
};

// hw: 0 = unknown hardware, 1 = CPU, 2 = GPU
static void LhmWalk(JsonObject const& node, int hw, LhmResult& r) {
    std::wstring text{std::wstring_view(node.GetNamedString(L"Text", L""))};
    std::wstring low = Lower(text);
    if (HasAny(low, {L"ryzen", L"intel core", L"core i", L"xeon", L"threadripper", L"athlon", L"pentium"})) hw = 1;
    else if (HasAny(low, {L"radeon", L"geforce", L"nvidia", L"rtx", L"gtx", L"intel arc"})) hw = 2;

    std::wstring value{std::wstring_view(node.GetNamedString(L"Value", L""))};
    if (hw == 1 && value.find(L"\u00B0C") != std::wstring::npos) {
        double t = wcstod(value.c_str(), nullptr);
        int score = 1;
        if (HasAny(low, {L"tctl", L"cpu package"})) score = 4;
        else if (HasAny(low, {L"core max", L"tdie"})) score = 3;
        else if (HasAny(low, {L"package"})) score = 2;
        if (score > r.cpuScore) {
            r.cpuScore = score;
            r.cpu = t;
        }
    }
    if (node.HasKey(L"Children")) {
        auto arr = node.GetNamedArray(L"Children");
        for (uint32_t i = 0; i < arr.Size(); i++) {
            LhmWalk(arr.GetObjectAt(i), hw, r);
        }
    }
}

static void UpdateCpuTempFromLhm(std::wstring const& url) {
    static bool logged = false;
    g_cpuTemp10 = -1;
    if (url.empty()) return;
    try {
        std::wstring text;
        if (!HttpGetLocal(url, text)) {
            if (!logged) {
                logged = true;
                Wh_Log(L"Could not reach LibreHardwareMonitor");
            }
            return;
        }
        LhmResult r;
        LhmWalk(JsonObject::Parse(winrt::hstring(text)), 0, r);
        if (r.cpuScore > 0) g_cpuTemp10 = (int)std::lround(r.cpu * 10.0);
    } catch (...) {
        if (!logged) {
            logged = true;
            Wh_Log(L"Could not read the LibreHardwareMonitor data");
        }
    }
}

// ---- collector setup and sampling -----------------------------------------

static void CollectorInit() {
    if (PdhOpenQueryW(nullptr, 0, &g_q) != ERROR_SUCCESS) {
        g_q = nullptr;
        Wh_Log(L"PdhOpenQuery failed");
        return;
    }
    auto add = [](const wchar_t* path, PDH_HCOUNTER& h) {
        if (PdhAddEnglishCounterW(g_q, path, 0, &h) != ERROR_SUCCESS) {
            h = nullptr;
            Wh_Log(L"Counter not available: %s", path);
        }
    };
    add(L"\\Network Interface(*)\\Bytes Received/sec", g_cNetIn);
    add(L"\\Network Interface(*)\\Bytes Sent/sec", g_cNetOut);
    add(L"\\Processor Information(_Total)\\% Processor Utility", g_cCpuUtil);
    if (!g_cCpuUtil) add(L"\\Processor(_Total)\\% Processor Time", g_cCpuUtil);
    add(L"\\Processor Information(_Total)\\% Processor Performance", g_cCpuPerf);
    add(L"\\GPU Engine(*)\\Utilization Percentage", g_cGpuEng);
    add(L"\\GPU Adapter Memory(*)\\Dedicated Usage", g_cGpuMem);
    PdhCollectQueryData(g_q);
    ReadStaticInfo();
}

static void CollectorShutdown() {
    if (g_kmtAdapter && g_kmtClose) {
        KmtCloseAdapter c = {g_kmtAdapter};
        g_kmtClose(&c);
        g_kmtAdapter = 0;
    }
    if (g_ownedGdi) {
        FreeLibrary(g_ownedGdi);
        g_ownedGdi = nullptr;
        g_kmtOpen = nullptr;
        g_kmtQuery = nullptr;
        g_kmtClose = nullptr;
    }
    if (g_q) {
        PdhCloseQuery(g_q);
        g_q = nullptr;
    }
}

static Stats CollectorSample(Config const& cfg) {
    Stats s;
    if (g_q) PdhCollectQueryData(g_q);

    // network
    {
        std::vector<NamedVal> in, out;
        std::wstring filter = Lower(cfg.networkAdapter);
        bool okIn = g_cNetIn && GetArray(g_cNetIn, in);
        bool okOut = g_cNetOut && GetArray(g_cNetOut, out);
        if (okIn && okOut) {
            double sumIn = 0, sumOut = 0;
            for (auto const& e : in) {
                if (NetIncluded(Lower(e.name), filter)) sumIn += e.v;
            }
            for (auto const& e : out) {
                if (NetIncluded(Lower(e.name), filter)) sumOut += e.v;
            }
            s.netDown = (long long)std::llround(sumIn);
            s.netUp = (long long)std::llround(sumOut);
        }
    }

    // memory
    {
        MEMORYSTATUSEX ms = {};
        ms.dwLength = sizeof(ms);
        if (GlobalMemoryStatusEx(&ms) && ms.ullTotalPhys > 0) {
            ULONGLONG used = ms.ullTotalPhys - ms.ullAvailPhys;
            s.ramUsed = (long long)used;
            s.ramPct10 = (int)((used * 1000ULL + ms.ullTotalPhys / 2) / ms.ullTotalPhys);
            s.ramTotal = (long long)(g_installedBytes ? g_installedBytes : ms.ullTotalPhys);
        }
    }

    // processor
    {
        double v = 0;
        if (g_cCpuUtil && GetScalar(g_cCpuUtil, v)) {
            s.cpuPct10 = (int)std::lround(std::clamp(v, 0.0, 100.0) * 10.0);
        } else {
            int p = CpuPct10FromTimes();
            if (p >= 0) s.cpuPct10 = p;
        }
        if (g_baseMHz > 0) {
            double perf = 0;
            if (g_cCpuPerf && GetScalar(g_cCpuPerf, perf) && perf > 0) {
                s.cpuMHz = (int)std::lround(g_baseMHz * perf / 100.0);
            } else {
                s.cpuMHz = (int)g_baseMHz;
            }
        }
        s.cpuTemp10 = g_cpuTemp10;
    }

    // graphics card
    {
        const std::wstring luid = g_gpuLuidStr;
        if (g_cGpuEng) {
            std::vector<NamedVal> v;
            if (GetArray(g_cGpuEng, v)) {
                std::map<std::wstring, double> engines;
                for (auto const& e : v) {
                    std::wstring n = Lower(e.name);
                    if (!luid.empty() && n.find(luid) == std::wstring::npos) continue;
                    size_t p = n.find(L"luid_");
                    engines[p == std::wstring::npos ? n : n.substr(p)] += e.v;
                }
                double best = 0;
                for (auto const& kv : engines) best = std::max(best, kv.second);
                s.gpuPct10 = (int)std::lround(std::clamp(best, 0.0, 100.0) * 10.0);
            }
        }
        if (g_cGpuMem) {
            std::vector<NamedVal> v;
            if (GetArray(g_cGpuMem, v)) {
                double used = -1;
                for (auto const& e : v) {
                    std::wstring n = Lower(e.name);
                    if (!luid.empty() && n.find(luid) == std::wstring::npos) continue;
                    used = std::max(used, e.v);
                }
                if (used >= 0) s.gpuVramUsed = (long long)used;
            }
        }
        if (g_gpuVramTotal > 0) s.gpuVramTotal = (long long)g_gpuVramTotal;
        s.gpuTemp10 = ReadGpuTemp10();
    }
    return s;
}

// ---------------------------------------------------------------------------
// Session pipe: Start requests one sample from the helper per visible tick.
// ---------------------------------------------------------------------------

static std::wstring StatsPipeName() {
    DWORD session = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    return L"\\\\.\\pipe\\StartMenuWidgetsStats-v2-" + std::to_wstring(session);
}
static HANDLE g_demandChanged = nullptr;
static std::atomic<int> g_visibleStats{0}, g_visibleCpu{0};
static constexpr uint32_t kMagic = 0x53575354;
static constexpr BYTE kStatsRequest = 1, kStatsWithCpuTemp = 2;

struct PipeFrame {
    uint32_t magic;
    uint32_t size;
    ULONGLONG stamp;   // GetTickCount64 is system wide, so the reader can check freshness
    Stats s;
};

struct PipeServer {
    HANDLE pipe = INVALID_HANDLE_VALUE;
    HANDLE connEvt = nullptr;
    HANDLE writeEvt = nullptr;
    OVERLAPPED connOv = {};
    OVERLAPPED writeOv = {};
    bool connected = false;
    bool connecting = false;
    bool checkedClient = false;

    bool Open() {
        // Allow Start to read frames and write a request byte, without granting pipe creation.
        std::wstring sddl = L"D:(A;;GA;;;SY)(A;;GA;;;BA)";
        std::wstring sid = CurrentUserSid();
        if (!sid.empty()) sddl += L"(A;;GA;;;" + sid + L")";
        sddl += L"(A;;0x12008b;;;S-1-15-2-1)S:(ML;;NW;;;LW)";

        PSECURITY_DESCRIPTOR psd = nullptr;
        if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &psd, nullptr)) {
            Wh_Log(L"Could not build the pipe security descriptor (error %lu)", GetLastError());
            return false;
        }
        SECURITY_ATTRIBUTES sa = {};
        sa.nLength = sizeof(sa);
        sa.lpSecurityDescriptor = psd;
        sa.bInheritHandle = FALSE;
        pipe = CreateNamedPipeW(StatsPipeName().c_str(),
                                PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
                                PIPE_TYPE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
                                1, 4096, 4096, 0, &sa);
        DWORD err = GetLastError();
        LocalFree(psd);
        if (pipe == INVALID_HANDLE_VALUE) {
            Wh_Log(L"Could not create the stats pipe (error %lu)", err);
            return false;
        }
        connEvt = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        writeEvt = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!connEvt || !writeEvt) { Close(); return false; }
        BeginConnect();
        return true;
    }

    void BeginConnect() {
        checkedClient = false;
        connected = false;
        connecting = false;
        ResetEvent(connEvt);
        ZeroMemory(&connOv, sizeof(connOv));
        connOv.hEvent = connEvt;
        if (ConnectNamedPipe(pipe, &connOv)) {
            connected = true;
            return;
        }
        DWORD e = GetLastError();
        if (e == ERROR_IO_PENDING) connecting = true;
        else if (e == ERROR_PIPE_CONNECTED) connected = true;
        else if (e == ERROR_NO_DATA) {
            DisconnectNamedPipe(pipe);
        } else Wh_Log(L"ConnectNamedPipe failed (error %lu)", e);
    }

    void Drop() {
        DisconnectNamedPipe(pipe);
        BeginConnect();
    }

    bool IsStartReader() const {
        ULONG pid = 0;
        DWORD session = 0, current = 0;
        if (!GetNamedPipeClientProcessId(pipe, &pid) ||
            !ProcessIdToSessionId(pid, &session) ||
            !ProcessIdToSessionId(GetCurrentProcessId(), &current) || session != current)
            return false;
        winrt::handle process{OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)};
        wchar_t image[MAX_PATH];
        DWORD length = ARRAYSIZE(image);
        if (!process || !QueryFullProcessImageNameW(process.get(), 0, image, &length)) return false;
        auto name = wcsrchr(image, L'\\');
        return name && _wcsicmp(name + 1, L"StartMenuExperienceHost.exe") == 0;
    }

    bool WaitForRequest(BYTE& request) {
        // The read and write never overlap, so both can share the I/O event.
        while (pipe != INVALID_HANDLE_VALUE && WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
            if (!connected) {
                if (!connecting) {
                    if (WaitForSingleObject(g_stopEvent, 250) != WAIT_TIMEOUT) break;
                    BeginConnect();
                    continue;
                }
                HANDLE waits[] = {g_stopEvent, connEvt};
                if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) != WAIT_OBJECT_0 + 1) break;
                connecting = false;
                DWORD ignored = 0;
                if (!GetOverlappedResult(pipe, &connOv, &ignored, FALSE)) { Drop(); continue; }
                connected = true;
            }
            if (!checkedClient) {
                if (!IsStartReader()) { Drop(); continue; }
                checkedClient = true;
            }
            OVERLAPPED read{};
            read.hEvent = writeEvt;
            ResetEvent(writeEvt);
            DWORD bytes = 0;
            BOOL ok = ReadFile(pipe, &request, 1, &bytes, &read);
            if (!ok && GetLastError() == ERROR_IO_PENDING) {
                HANDLE waits[] = {g_stopEvent, writeEvt};
                if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) != WAIT_OBJECT_0 + 1) {
                    CancelIoEx(pipe, &read);
                    GetOverlappedResult(pipe, &read, &bytes, TRUE);
                    break;
                }
                ok = GetOverlappedResult(pipe, &read, &bytes, FALSE);
            }
            if (ok && bytes == 1 && (request == kStatsRequest || request == kStatsWithCpuTemp)) return true;
            Drop();
        }
        return false;
    }

    void Publish(Stats const& s) {
        static bool loggedConnect = false;
        if (!loggedConnect) {
            loggedConnect = true;
            Wh_Log(L"Start menu connected to the stats pipe");
        }

        PipeFrame f = {};
        f.magic = kMagic;
        f.size = sizeof(PipeFrame);
        f.stamp = GetTickCount64();
        f.s = s;

        ResetEvent(writeEvt);
        ZeroMemory(&writeOv, sizeof(writeOv));
        writeOv.hEvent = writeEvt;
        DWORD n = 0;
        BOOL ok = WriteFile(pipe, &f, sizeof(f), nullptr, &writeOv);
        if (!ok && GetLastError() == ERROR_IO_PENDING) {
            if (WaitForSingleObject(writeEvt, 500) != WAIT_OBJECT_0) CancelIoEx(pipe, &writeOv);
            ok = GetOverlappedResult(pipe, &writeOv, &n, TRUE);
        } else if (ok) {
            ok = GetOverlappedResult(pipe, &writeOv, &n, TRUE);
        }
        if (!ok || n != sizeof(f)) {
            loggedConnect = false;
            Drop();   // reader went away (or stopped reading): wait for the next one
        }
    }

    void Close() {
        if (pipe != INVALID_HANDLE_VALUE) {
            CancelIoEx(pipe, nullptr);
            if (connecting) {
                DWORD ignored = 0;
                GetOverlappedResult(pipe, &connOv, &ignored, TRUE);
                connecting = false;
            }
            DisconnectNamedPipe(pipe);
            CloseHandle(pipe);
            pipe = INVALID_HANDLE_VALUE;
        }
        if (connEvt) { CloseHandle(connEvt); connEvt = nullptr; }
        if (writeEvt) { CloseHandle(writeEvt); writeEvt = nullptr; }
    }
};

// A visibility transition interrupts the one-second display cadence.
static bool WaitForStatsTick(ULONGLONG& deadline) {
    auto now = GetTickCount64();
    if (deadline <= now) deadline = now + 1000;
    HANDLE waits[] = {g_stopEvent, g_demandChanged};
    DWORD result = WaitForMultipleObjects(2, waits, FALSE, static_cast<DWORD>(deadline-now));
    if (result == WAIT_OBJECT_0 + 1) deadline = GetTickCount64() + 1000;
    else if (result == WAIT_TIMEOUT) deadline += 1000;
    else return false;
    return true;
}

static DWORD WINAPI CollectorWorker(LPVOID) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }
    {
        PipeServer pipe;
        bool initialized = false;
        int cfgVer = -1;
        Stats cached{};
        ULONGLONG nextTemp = 0, nextSample = 0;
        BYTE request = 0;
        pipe.Open();
        while (pipe.WaitForRequest(request)) {
            const auto now = GetTickCount64();
            if (now < nextSample) { pipe.Publish(cached); continue; }
            nextSample = now + 900;
            if (!initialized) {
                CollectorInit();
                initialized = true;
            }
            int v = g_cfgVersion.load();
            Config cfg = GetConfig();
            if (v != cfgVer) {
                cfgVer = v;
                SelectGpu(cfg);
                g_cpuTemp10 = -1;
            }
            if (request == kStatsWithCpuTemp && now >= nextTemp) {
                UpdateCpuTempFromLhm(cfg.lhmUrl);
                nextTemp = now + 2000;
            }
            cached = CollectorSample(cfg);
            pipe.Publish(cached);
        }
        if (initialized) CollectorShutdown();
        pipe.Close();
    }
    try {
        winrt::uninit_apartment();
    } catch (...) {
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Renderer (runs inside the Start menu process)
// ---------------------------------------------------------------------------

struct Series {
    std::wstring fill;  // polygon name, empty for a plain line
    std::wstring line;  // polyline name
    std::array<float,kHistory> v;
    float maxh;
    double scale=100.0;
};

struct UiFrame {
    int version = 0;
    ULONGLONG deadline = 0;
    std::map<std::wstring, std::wstring> text;
    std::map<std::wstring, bool> visible;
    std::vector<Series> graphs;

};

// A loaded tile owns its XAML controls. The dispatcher only indexes tiles
// weakly, so removing a widget cannot keep the detached tree alive.
struct StatsTile {
    std::vector<std::wstring> names;
    std::map<std::wstring, FrameworkElement> controls;
    int applied = -1;
    float width=0, height=0;
    double scale=0;
    int origin=0;
    bool smooth=false;
    ULONGLONG deadline=0;
    Media::Animation::Storyboard motion{nullptr};
    void StopMotion() {
        if (motion) { motion.Stop(); motion=nullptr; }
    }
    bool loggedFailure = false;

    template<typename T> T El(const std::wstring& name) const {
        auto it=controls.find(name);
        return it==controls.end() ? T{nullptr} : it->second.try_as<T>();
    }
};
static thread_local std::vector<std::weak_ptr<StatsTile>> statsTiles;
static void RefreshVisible();

static int Intervals(float width) {
    return (width > 1.5*kTile ? 2 : 1) * (kSamples-1);
}

// Animate across many samples. Updating the trace must not restart the clock.
static void AddScroll(Media::Animation::Storyboard const& story, Canvas const& canvas,
                      double start, double step) {
    using namespace winrt::Windows::UI::Xaml::Media::Animation;
    auto transform=canvas.RenderTransform().try_as<TranslateTransform>();
    if (!transform) {
        transform=TranslateTransform();
        canvas.RenderTransform(transform);
    }
    transform.X(-start);
    if (!story) return;
    DoubleAnimation slide;
    slide.From(-start);
    slide.To(-start-step*(kScrollRun+2));
    Duration duration{};
    duration.Type = DurationType::TimeSpan;
    duration.TimeSpan = std::chrono::seconds(kScrollRun+2);
    slide.Duration(duration);
    Storyboard::SetTarget(slide, transform);
    Storyboard::SetTargetProperty(slide, L"X");
    story.Children().Append(slide);
}

// Keep existing samples at fixed coordinates. Only the viewport advances.
// Rebase occasionally to bound shape extents and preserve subpixel precision.
static void UpdateTrace(Series const& series, XPolyline const& line, XPolygon const& fill,
                        float width,float height,bool smooth,int origin,bool sameScale) {
    const unsigned count=Intervals(width)+(smooth ? 3 : 1);
    const double step=double(width)/Intervals(width);
    auto point=[&](unsigned i) {
        float fraction=series.v[kHistory-count+i]*series.maxh/float(kH-1);
        return Point{float((origin+i)*step),(height-1)*(1-fraction)};
    };
    auto points=line.Points();
    PointCollection area=fill ? fill.Points() : nullptr;
    Point left{float(origin*step),height}, right{float((origin+count-1)*step),height};
    if (origin && sameScale && points.Size()==count && (!area || area.Size()==count+2)) {
        auto newest=point(count-1);
        points.RemoveAt(0);
        points.Append(newest);
        if (area) {
            area.RemoveAt(0);
            area.SetAt(0,left);
            area.SetAt(count,newest);
            area.Append(right);
        }
        return;
    }
    points.Clear();
    if (area) { area.Clear(); area.Append(left); }
    for (unsigned i=0;i<count;++i) {
        auto sample=point(i);
        points.Append(sample);
        if (area) area.Append(sample);
    }
    if (area) area.Append(right);
}

static double StatsGridPitch(double width, double height) {
    return width > 1.5*kTile && height > 1.5*kTile ? std::min(width,height)/8.0 : 19.0;
}

static void ResizeStatsGrid(FrameworkElement const& root, double width, double height) {
    if (width <= 0 || height <= 0) return;
    using GridPath = winrt::Windows::UI::Xaml::Shapes::Path;
    const bool tall = height > 1.5*kTile;
    const double pitch = StatsGridPitch(width,height);
    Get<Viewbox>(root,L"StatsRows").Visibility(tall ? Visibility::Collapsed : Visibility::Visible);
    // Scale only the vertical strokes' positions, leaving the scrolling canvas in pixels.
    ScaleTransform scale;
    scale.ScaleX(pitch/19.0);
    auto columns = Get<GridPath>(root,L"StatsColumns");
    columns.RenderTransform(scale);
    columns.StrokeThickness(19.0/pitch);

    PathGeometry rows;
    if (tall) {
        for (double y=pitch; y<height; y+=pitch) {
            float center = static_cast<float>(y+0.5);
            PathFigure row;
            row.StartPoint({0,center});
            LineSegment line;
            line.Point({static_cast<float>(width),center});
            row.Segments().Append(line);
            rows.Figures().Append(row);
        }
    }
    Get<GridPath>(root,L"StatsTallRows").Data(rows);
}

// called on the UI thread right after a stat tile has been created
static void Register(FrameworkElement const& root, std::initializer_list<const wchar_t*> names, bool cpu=false) {
    WIDGET_EVENT(root, SizeChanged)([](winrt::Windows::Foundation::IInspectable const& sender, SizeChangedEventArgs const& args) {
        auto size = args.NewSize();
        ResizeStatsGrid(sender.as<FrameworkElement>(),size.Width,size.Height);
    });
    ResizeStatsGrid(root,root.ActualWidth(),root.ActualHeight());
    auto tile=std::make_shared<StatsTile>();
    startvisibility::Bind(root,[tile,cpu](bool active) {
        if (cpu) g_visibleCpu.fetch_add(active ? 1 : -1);
        g_visibleStats.fetch_add(active ? 1 : -1);
        if (g_demandChanged) SetEvent(g_demandChanged);
        if (!active) {
            tile->StopMotion();
            tile->applied=-1;
        }
    });
    for (auto name:names) tile->names.emplace_back(name);
    statsTiles.emplace_back(tile);
    auto attach=[tile](FrameworkElement const& element) {
        tile->controls.clear();
        tile->applied=-1;
        for (const auto& name:tile->names) {
            auto control=element.FindName(name).try_as<FrameworkElement>();
            if (control) tile->controls.emplace(name,control);
            else Wh_Log(L"Stats: missing control %s",name.c_str());
        }
        Wh_Log(L"Stats: loaded %s (%u controls)",tile->names.front().c_str(),
               static_cast<unsigned>(tile->controls.size()));
        if (startvisibility::visible && !g_stop) RefreshVisible();
    };
    WIDGET_EVENT(root,Loaded)([attach](auto const& sender,auto&&) {
        attach(sender.template as<FrameworkElement>());
    });
    WIDGET_EVENT(root,Unloaded)([tile](auto&&,auto&&) {
        tile->controls.clear();
        tile->applied=-1;
    });
    if (root.IsLoaded()) attach(root);
}

static void ApplyStatsTile(StatsTile& tile,const std::shared_ptr<UiFrame>& f,int remaining) {
    if (tile.controls.empty() || tile.applied==f->version) return;
    try {
        Canvas graph{nullptr},grid{nullptr};
        float width=0,height=0;
        double scale=0;
        int origin=0;
        for (auto const& kv : f->text) {
            auto tb = tile.El<TextBlock>(kv.first.c_str());
            if (tb && tb.Text()!=kv.second.c_str()) tb.Text(winrt::hstring(kv.second));
        }
        for (auto const& kv : f->visible) {
            auto fe = tile.El<FrameworkElement>(kv.first.c_str());
            auto wanted=kv.second ? Visibility::Visible : Visibility::Collapsed;
            if (fe && fe.Visibility()!=wanted) fe.Visibility(wanted);
        }
        const bool smooth = g_smoothAnimation.load();
        for (auto const& g : f->graphs) {
            auto pl = tile.El<XPolyline>(g.line.c_str());
            if (!pl || !pl.IsLoaded()) continue;
            // Each tile has one filled series. NET's dashed line follows it
            // and uses exactly the same origin, scale and canvas translation.
            XPolygon fill{nullptr};
            if (!g.fill.empty()) {
                graph=pl.Parent().as<Canvas>();
                width=float(graph.ActualWidth());
                height=float(graph.ActualHeight());
                if (width<=0 || height<=0) return;
                fill=tile.El<XPolygon>(g.fill);
                grid=tile.El<Canvas>(g.line.substr(0,3)+L"GridV");
                scale=g.scale;
                if (tile.applied>=0 && f->version==tile.applied+1 &&
                    tile.width==width && tile.height==height &&
                    tile.smooth==smooth && tile.origin<kScrollRun &&
                    (!smooth || (tile.motion && f->deadline==tile.deadline+1000)))
                    origin=tile.origin+1;
            }
            if (!graph) continue;
            if (g.line == L"NetSendLine") {
                // Keep dashes attached to the trace when the oldest segment
                // scrolls out. StrokeDashOffset is measured in stroke widths.
                auto old = pl.Points();
                double thickness = pl.StrokeThickness();
                if (old && old.Size() >= 2 && tile.width==width && tile.height==height &&
                    thickness > 0 && f->version == tile.applied + 1) {
                    auto a = old.GetAt(0);
                    auto b = old.GetAt(1);
                    double removed = std::hypot(b.X-a.X, b.Y-a.Y);
                    constexpr double period = 2.0 + 2.0; // StrokeDashArray="2,2"
                    pl.StrokeDashOffset(std::fmod(pl.StrokeDashOffset() + removed/thickness, period));
                }
            }
            UpdateTrace(g,pl,fill,width,height,smooth,origin,tile.scale==scale);
        }
        if (graph) {
            if (tile.applied<0 || tile.width!=width || tile.height!=height) {
                RectangleGeometry clip;
                clip.Rect({0,0,width,height});
                graph.Parent().as<Grid>().Clip(clip);
            }
            double step = double(width)/Intervals(width);
            if (!smooth || !origin) {
                tile.StopMotion();
                // At a normal tick the viewport is 0.75 intervals past the
                // oldest point. The right edge has 1.25 intervals in reserve.
                double phase=smooth ? 1.75-remaining/1000.0 : 0.0;
                if (smooth) tile.motion=Media::Animation::Storyboard();
                AddScroll(tile.motion,graph,(origin+phase)*step,step);
                if (grid) {
                    double offset=(f->version-(smooth ? 2 : 0)+phase)*step;
                    double pitch=StatsGridPitch(width,height);
                    AddScroll(tile.motion,grid,std::fmod(offset+pitch,pitch),step);
                }
                if (tile.motion) tile.motion.Begin();
            }
            tile.deadline=f->deadline;
            tile.width=width;
            tile.height=height;
            tile.scale=scale;
            tile.origin=origin;
            tile.smooth=smooth;
            tile.applied=f->version;
            tile.loggedFailure=false;
        }
    } catch (...) {
        tile.applied=-1;
        if (!tile.loggedFailure) {
            tile.loggedFailure=true;
            Wh_Log(L"Stats: failed to draw %s (0x%08X)",tile.names.front().c_str(),
                   static_cast<unsigned>(to_hresult().value));
        }
    }
}

static startvisibility::Latest<UiFrame> latestFrame;
static void RefreshVisible() {
    auto frame=latestFrame.Get();
    if (!frame || !startvisibility::visible || g_stop) return;
    std::erase_if(statsTiles,[](auto const& weak){return weak.expired();});
    auto now=GetTickCount64();
    int remaining=frame->deadline>now ? static_cast<int>(std::min<ULONGLONG>(1000,frame->deadline-now)) : 0;
    for (const auto& weak:statsTiles)
        if (auto tile=weak.lock()) ApplyStatsTile(*tile,frame,remaining);
}
static void DispatchToViews(std::shared_ptr<UiFrame> frame) {
    latestFrame.Store(frame);
    if (!startvisibility::visibleWindows.load()) return;
    VisitStartViews([] {
        if (!g_stop && startvisibility::visible) RefreshVisible();
    },CoreDispatcherPriority::Normal);
}

// ---- turning numbers into text and graph shapes ---------------------------

static std::wstring Fmt(double v, int decimals) {
    long long scale = decimals == 1 ? 10 : 100;
    long long n = (long long)std::llround(v * (double)scale);
    long long ip = n / scale;
    long long fp = n % scale;
    if (fp < 0) fp = -fp;
    std::wstring f = std::to_wstring(fp);
    while ((int)f.size() < decimals) f = L"0" + f;
    return std::to_wstring(ip) + L"." + f;
}

static std::wstring RateText(long long bytesPerSec) {
    double b = (double)bytesPerSec;
    if (b >= 1048576.0) return Fmt(b / 1048576.0, 1) + L" MB/s";
    if (b >= 1024.0) return std::to_wstring((long long)std::llround(b / 1024.0)) + L" KB/s";
    return L"0 KB/s";
}

static std::wstring PctText(int pct10) {
    return std::to_wstring((long long)std::llround(pct10 / 10.0)) + L"%";
}

static std::wstring TempText(int temp10) {
    return L"(" + std::to_wstring((long long)std::llround(temp10 / 10.0)) + L"\u00B0C)";
}

static std::wstring GibText(long long bytes, int decimals) {
    return Fmt((double)bytes / 1073741824.0, decimals);
}

struct History {
    std::deque<double> netIn, netOut, ram, cpu, gpu;
    History()
        : netIn(kHistory, 0.0), netOut(kHistory, 0.0), ram(kHistory, 0.0), cpu(kHistory, 0.0), gpu(kHistory, 0.0) {}
};

static void Push(std::deque<double>& d, double v) {
    d.push_back(v);
    while ((int)d.size() > kHistory) d.pop_front();
}

static std::array<float,kHistory> Normalize(std::deque<double> const& d, double scale) {
    std::array<float,kHistory> out;
    size_t i=0;
    for (double v : d) out[i++]=(float)std::clamp(v / scale, 0.0, 1.0);
    return out;
}

static std::shared_ptr<UiFrame> BuildFrame(bool ok, Stats const& s, History& h, int version) {
    auto f = std::make_shared<UiFrame>();
    f->version = version;

    Push(h.netIn, (ok && s.netDown >= 0) ? (double)s.netDown : 0.0);
    Push(h.netOut, (ok && s.netUp >= 0) ? (double)s.netUp : 0.0);
    Push(h.ram, (ok && s.ramPct10 >= 0) ? s.ramPct10 / 10.0 : 0.0);
    Push(h.cpu, (ok && s.cpuPct10 >= 0) ? s.cpuPct10 / 10.0 : 0.0);
    Push(h.gpu, (ok && s.gpuPct10 >= 0) ? s.gpuPct10 / 10.0 : 0.0);

    // network graph scales to the biggest value currently on screen
    double mx = 32.0 * 1024.0;
    for (double v : h.netIn) mx = std::max(mx, v);
    for (double v : h.netOut) mx = std::max(mx, v);
    f->graphs.reserve(5);
    f->graphs.push_back({L"NetFill", L"NetLine", Normalize(h.netIn, mx), 96.0f, mx});
    f->graphs.push_back({L"", L"NetSendLine", Normalize(h.netOut, mx), 96.0f, mx});
    f->graphs.push_back({L"RamFill", L"RamLine", Normalize(h.ram, 100.0), (float)(kH - 1.0)});
    f->graphs.push_back({L"CpuFill", L"CpuLine", Normalize(h.cpu, 100.0), (float)(kH - 1.0)});
    f->graphs.push_back({L"GpuFill", L"GpuLine", Normalize(h.gpu, 100.0), (float)(kH - 1.0)});

    auto& t = f->text;
    t[L"NetUpValue"] = (ok && s.netUp >= 0) ? L": " + RateText(s.netUp) : L": --";
    t[L"NetDownValue"] = (ok && s.netDown >= 0) ? L": " + RateText(s.netDown) : L": --";

    t[L"RamPercent"] = (ok && s.ramPct10 >= 0) ? PctText(s.ramPct10) : L"--";
    if (ok && s.ramUsed >= 0 && s.ramTotal > 0) {
        t[L"RamUsage"] = GibText(s.ramUsed, 1) + L" / " + GibText(s.ramTotal, 0).substr(0, std::wstring::npos) + L" GB";
    } else {
        t[L"RamUsage"] = L"-- / -- GB";
    }

    t[L"CpuPercent"] = (ok && s.cpuPct10 >= 0) ? PctText(s.cpuPct10) : L"--";
    t[L"CpuFreq"] = (ok && s.cpuMHz > 0) ? Fmt(s.cpuMHz / 1000.0, 2) + L" GHz" : L"-- GHz";
    bool cpuTemp = ok && s.cpuTemp10 >= 0;
    if (cpuTemp) t[L"CpuTemp"] = TempText(s.cpuTemp10);
    f->visible[L"CpuTemp"] = cpuTemp;

    t[L"GpuPercent"] = (ok && s.gpuPct10 >= 0) ? PctText(s.gpuPct10) : L"--";
    if (ok && s.gpuVramUsed >= 0 && s.gpuVramTotal > 0) {
        t[L"GpuVram"] = GibText(s.gpuVramUsed, 1) + L" / " + GibText(s.gpuVramTotal, 0) + L" GB";
    } else {
        t[L"GpuVram"] = L"-- / -- GB";
    }
    bool gpuTemp = ok && s.gpuTemp10 >= 0;
    if (gpuTemp) t[L"GpuTemp"] = TempText(s.gpuTemp10);
    f->visible[L"GpuTemp"] = gpuTemp;

    return f;
}

// used when the collector in the helper is not reachable: RAM and CPU can be read in-process
static Stats LocalFallback() {
    Stats s;
    MEMORYSTATUSEX ms = {};
    ms.dwLength = sizeof(ms);
    if (GlobalMemoryStatusEx(&ms) && ms.ullTotalPhys > 0) {
        ULONGLONG used = ms.ullTotalPhys - ms.ullAvailPhys;
        s.ramUsed = (long long)used;
        s.ramPct10 = (int)((used * 1000ULL + ms.ullTotalPhys / 2) / ms.ullTotalPhys);
        s.ramTotal = (long long)ms.ullTotalPhys;
    }
    int p = CpuPct10FromTimes();
    if (p >= 0) s.cpuPct10 = p;
    return s;
}

static DWORD WINAPI UiWorker(LPVOID) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }
    {
        History hist;
        int version = 0;
        HANDLE pipe = INVALID_HANDLE_VALUE;
        Stats last;
        ULONGLONG stamp = 0;
        bool haveFrame = false;
        int lastState = -1;
        ULONGLONG lastOpenLog = 0;
        ULONGLONG deadline=GetTickCount64()+1000;
        ULONGLONG requestTime = 0;
        for (;;) {
            if (!g_visibleStats) {
                if (pipe != INVALID_HANDLE_VALUE) CloseHandle(pipe);
                pipe = INVALID_HANDLE_VALUE;
                HANDLE waits[] = {g_stopEvent, g_demandChanged};
                if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) != WAIT_OBJECT_0 + 1) break;
                deadline = GetTickCount64() + 1000;
                continue;
            }
            if (pipe == INVALID_HANDLE_VALUE) {
                requestTime = 0;
                pipe = CreateFileW(StatsPipeName().c_str(), GENERIC_READ | FILE_WRITE_DATA, 0, nullptr,
                                   OPEN_EXISTING, SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, nullptr);
                if (pipe == INVALID_HANDLE_VALUE) {
                    ULONGLONG t = GetTickCount64();
                    if (lastOpenLog == 0 || t - lastOpenLog > 30000) {
                        lastOpenLog = t;
                        Wh_Log(L"Cannot open the stats pipe (error %lu). Is the Windhawk helper running?",
                               GetLastError());
                    }
                }
            }
            if (pipe != INVALID_HANDLE_VALUE) {
                for (;;) {  // take everything that is queued, keep the newest sample
                    DWORD avail = 0;
                    if (!PeekNamedPipe(pipe, nullptr, 0, nullptr, &avail, nullptr)) {
                        CloseHandle(pipe);
                        pipe = INVALID_HANDLE_VALUE;
                        break;
                    }
                    if (avail < sizeof(PipeFrame)) break;
                    PipeFrame fr = {};
                    DWORD rd = 0;
                    if (!ReadFile(pipe, &fr, sizeof(fr), &rd, nullptr) || rd != sizeof(fr)) {
                        CloseHandle(pipe);
                        pipe = INVALID_HANDLE_VALUE;
                        break;
                    }
                    requestTime = 0;
                    if (fr.magic == kMagic && fr.size == sizeof(PipeFrame)) {
                        last = fr.s;
                        stamp = fr.stamp;
                        haveFrame = true;
                    }
                }
            }

            ULONGLONG now = GetTickCount64();
            // Limit each reader to one outstanding byte, even if the helper is busy.
            if (pipe != INVALID_HANDLE_VALUE && requestTime && now - requestTime >= 10000) {
                CloseHandle(pipe);
                pipe = INVALID_HANDLE_VALUE;
            }
            if (pipe != INVALID_HANDLE_VALUE && !requestTime && g_visibleStats) {
                BYTE request = g_visibleCpu ? kStatsWithCpuTemp : kStatsRequest;
                DWORD sent = 0;
                if (WriteFile(pipe, &request, 1, &sent, nullptr) && sent == 1) {
                    requestTime = now;
                } else {
                    CloseHandle(pipe);
                    pipe = INVALID_HANDLE_VALUE;
                }
            }
            bool fresh = haveFrame && (now < stamp || (now - stamp) < 5000);
            if ((int)fresh != lastState) {
                lastState = (int)fresh;
                Wh_Log(L"%s", fresh ? L"Receiving stats from the collector" : L"No fresh stats from the collector");
            }
            Stats s = fresh ? last : LocalFallback();
            auto frame = BuildFrame(true, s, hist, ++version);
            if (GetTickCount64()>=deadline) deadline=GetTickCount64()+1000;
            frame->deadline=deadline;
            DispatchToViews(frame);
            if (!WaitForStatsTick(deadline)) break;
        }
        if (pipe != INVALID_HANDLE_VALUE) CloseHandle(pipe);
    }
    try {
        winrt::uninit_apartment();
    } catch (...) {
    }
    return 0;
}

// ---- tile wiring (the main mod calls these right after it creates each tile) ----

static void WireNet(FrameworkElement const& r) {
    Register(r, {L"NetGridV", L"NetFill", L"NetLine", L"NetSendLine", L"NetUpValue", L"NetDownValue"});
}
static void WireRam(FrameworkElement const& r) {
    Register(r, {L"RamGridV", L"RamFill", L"RamLine", L"RamPercent", L"RamUsage"});
}
static void WireCpu(FrameworkElement const& r) {
    Register(r, {L"CpuGridV", L"CpuFill", L"CpuLine", L"CpuPercent", L"CpuTemp", L"CpuFreq"}, true);
}
static void WireGpu(FrameworkElement const& r) {
    Register(r, {L"GpuGridV", L"GpuFill", L"GpuLine", L"GpuPercent", L"GpuTemp", L"GpuVram"});
}

// ---- lifecycle ----

static void Stop();
static bool Start(bool isUi) {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (isUi) g_demandChanged = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stopEvent && (!isUi || g_demandChanged))
        g_thread = CreateThread(nullptr, 0, isUi ? UiWorker : CollectorWorker, nullptr, 0, nullptr);
    if (!g_thread) { Stop(); return false; }
    return true;
}

static void Stop() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_demandChanged) {
        CloseHandle(g_demandChanged);
        g_demandChanged = nullptr;
    }
}

}  // namespace sysstats

// ===========================================================================
// Media widget (Music tile): current media session, art, seekbar and controls
// ===========================================================================
namespace mediaw {

using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::Media::Control;
using namespace winrt::Windows::Storage::Streams;
using namespace winrt::Windows::UI::Xaml::Input;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Media::Imaging;

using IInsp = winrt::Windows::Foundation::IInspectable;
using winrt::Windows::UI::ColorHelper;

struct MediaState {
    std::vector<std::wstring> players;
    std::wstring currentPlayer;
    std::wstring selected;
    GlobalSystemMediaTransportControlsSession session{nullptr};
    bool hasSession = false;
    bool playing = false;
    bool light = false;  // system (Start) theme is light
    std::wstring app, source;
    std::wstring title;
    std::wstring artist;
    bool timelineOnly = false;
    ULONGLONG sampledAt = 0;
    double progress = 0;  // 0..100
    int64_t startTicks = 0;
    int64_t endTicks = 0;
    std::wstring artKey;
    InMemoryRandomAccessStream art{nullptr};
};

struct ArtCache {
    std::wstring key;
    InMemoryRandomAccessStream stream{nullptr};
    int retries = 0;
};

struct Ui {
    TextBlock app{nullptr}, title{nullptr}, artist{nullptr}, glyph{nullptr};
    Border art{nullptr}, bg{nullptr}, tint{nullptr}, seekTrack{nullptr}, seekFill{nullptr};
    Grid seekHost{nullptr};
    FrameworkElement seekThumb{nullptr};
    Button prev{nullptr}, play{nullptr}, next{nullptr};
    winrt::event_token tokens[10]{};
    bool hooked = false;
    Button volume{nullptr}, players{nullptr}, openPlayer{nullptr};
    std::vector<std::wstring> choices;
    std::wstring currentPlayer;
    DispatcherTimer progressTimer{nullptr};
    double position = 0;
    ULONGLONG sampledAt = 0;
    bool playing = false;
    bool largeMusic = false;
    bool valid = false;
    DWORD ownerThread = 0;
};

static HANDLE g_stopEvent = nullptr;
// Auto-reset so bursts of notifications share one snapshot.
static std::shared_ptr<winrt::handle> g_musicChanged;
static std::atomic<bool> g_musicVisible{false};
static void RequestRefresh() {
    if (g_musicChanged && *g_musicChanged) SetEvent(g_musicChanged->get());
}
static void SetVisible(bool active) {
    g_musicVisible.store(active);
    RequestRefresh();
}
static HANDLE g_thread = nullptr;

static std::mutex g_sessionLock;
[[clang::no_destroy]] static GlobalSystemMediaTransportControlsSession g_session{nullptr};
static std::wstring g_selectedPlayer;
static ULONGLONG g_lastSeek = 0;

static std::mutex g_widgetLock;
// RemoveWidgets clears this on its XAML thread. Keep an empty Ui for late events.
[[clang::no_destroy]] static Ui g_w;
static std::wstring g_appliedArtKey;
static int g_appliedHasArt = -1;
static int g_appliedLight = -1;

// seekbar interaction (UI thread only)
static bool g_dragging = false;
static bool g_hover = false;
static double g_holdFrac = 0;
static ULONGLONG g_holdUntil = 0;
static int64_t g_startTicks = 0;
static int64_t g_endTicks = 0;

template <typename Async>
static auto WaitFor(Async const& op, int seconds = 3) {
    if (op.wait_for(std::chrono::seconds(seconds)) !=
        winrt::Windows::Foundation::AsyncStatus::Completed) {
        op.Cancel();
        throw winrt::hresult_error(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
    }
    return op.GetResults();
}

static bool SystemUsesLightTheme() {
    DWORD v = 0, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS) {
        return v != 0;
    }
    return false;
}

static std::wstring FriendlyAppName(winrt::hstring const& idh) {
    std::wstring id{std::wstring_view(idh)};
    std::wstring low = id;
    std::transform(low.begin(), low.end(), low.begin(),
                   [](wchar_t c) { return (wchar_t)std::towlower(c); });
    auto has = [&](const wchar_t* s) { return low.find(s) != std::wstring::npos; };
    if (has(L"spotify")) return L"Spotify";
    if (has(L"msedge")) return L"Edge";
    if (has(L"chrome")) return L"Chrome";
    if (has(L"firefox")) return L"Firefox";
    if (has(L"zunemusic") || has(L"mediaplayer")) return L"Media Player";
    if (has(L"vlc")) return L"VLC";
    auto bang = id.find(L'!');
    if (bang != std::wstring::npos) id = id.substr(bang + 1);
    if (id.size() > 4 && _wcsicmp(id.c_str() + id.size() - 4, L".exe") == 0)
        id.resize(id.size() - 4);
    return id.empty() ? L"Music" : id;
}

static InMemoryRandomAccessStream LoadArt(
    GlobalSystemMediaTransportControlsSessionMediaProperties const& props) {
    auto ref = props.Thumbnail();
    if (!ref) return InMemoryRandomAccessStream{nullptr};

    auto src = WaitFor(ref.OpenReadAsync());
    uint64_t size = src.Size();
    if (size == 0 || size > 8 * 1024 * 1024) return InMemoryRandomAccessStream{nullptr};

    DataReader reader(src.GetInputStreamAt(0));
    WaitFor(reader.LoadAsync((uint32_t)size));
    std::vector<uint8_t> bytes((size_t)size);
    reader.ReadBytes(bytes);

    InMemoryRandomAccessStream mem;
    DataWriter writer(mem.GetOutputStreamAt(0));
    writer.WriteBytes(bytes);
    WaitFor(writer.StoreAsync());
    WaitFor(writer.FlushAsync());
    writer.DetachStream();
    mem.Seek(0);
    return mem;
}

using MediaSession = GlobalSystemMediaTransportControlsSession;
using MediaManager = GlobalSystemMediaTransportControlsSessionManager;

struct SessionEvents {
    MediaSession session{nullptr};
    MediaSession::PlaybackInfoChanged_revoker playback;
    MediaSession::MediaPropertiesChanged_revoker metadata;
    MediaSession::TimelinePropertiesChanged_revoker timeline;

    void Select(MediaSession const& next, std::shared_ptr<winrt::handle> const& position) {
        if (session == next) return;
        playback.revoke();
        metadata.revoke();
        timeline.revoke();
        session = nullptr;
        if (!next) return;
        auto changed = [wake=g_musicChanged](auto&&,auto&&){ SetEvent(wake->get()); };
        playback = next.PlaybackInfoChanged(winrt::auto_revoke,changed);
        metadata = next.MediaPropertiesChanged(winrt::auto_revoke,changed);
        timeline = next.TimelinePropertiesChanged(winrt::auto_revoke,
            [position](auto&&,auto&&){ SetEvent(position->get()); });
        session = next;
    }
};

static void ReadTimeline(std::shared_ptr<MediaState> const& st) {
    st->progress = 0;
    st->startTicks = st->endTicks = 0;
    st->sampledAt = GetTickCount64();
    auto tl = st->session.GetTimelineProperties();
    auto start = tl.StartTime();
    auto end = tl.EndTime();
    auto pos = tl.Position();
    if (st->playing) pos += (winrt::clock::now() - tl.LastUpdatedTime());
    double range = (double)(end - start).count();
    if (range > 0) {
        st->startTicks = (int64_t)start.count();
        st->endTicks = (int64_t)end.count();
        st->progress = std::clamp((double)(pos - start).count() / range * 100.0, 0.0, 100.0);
    }
}

static std::shared_ptr<MediaState> BuildState(
    MediaManager const& mgr, ArtCache& cache, SessionEvents& events,
    std::shared_ptr<winrt::handle> const& position) {
    auto st = std::make_shared<MediaState>();
    st->light = SystemUsesLightTheme();

    auto automatic = mgr.GetCurrentSession();
    GlobalSystemMediaTransportControlsSession session{nullptr};
    {
        std::lock_guard guard(g_sessionLock);
        st->selected = g_selectedPlayer;
    }
    std::map<std::wstring,int> occurrences;
    bool matched = false;
    for (auto candidate : mgr.GetSessions()) {
        try {
            auto playback = candidate.GetPlaybackInfo();
            if (!playback) continue;
            auto controls = playback.Controls();
            if (!controls || !(controls.IsPlayEnabled() || controls.IsPauseEnabled() ||
                controls.IsPlayPauseToggleEnabled() || controls.IsNextEnabled() ||
                controls.IsPreviousEnabled() || controls.IsStopEnabled())) continue;
            auto source = candidate.SourceAppUserModelId();
            if (source.empty()) continue;
            int number = ++occurrences[std::wstring(source)];
            auto key = std::wstring(source) + L"#" + std::to_wstring(number);
            st->players.push_back(key);
            if (key == st->selected) matched = true;
            else if (session && (matched || candidate != automatic)) continue;
            session = candidate;
            st->currentPlayer = key;
        } catch (...) {
            // A session can close while Windows enumerates its controls.
        }
    }
    if (!matched && !st->selected.empty()) {
        std::lock_guard guard(g_sessionLock);
        if (g_selectedPlayer == st->selected) g_selectedPlayer.clear();
        st->selected.clear();
    }
    if (!session) session=automatic;
    events.Select(session,position);
    st->session = session;
    if (!session) return st;

    st->hasSession = true;
    st->source = session.SourceAppUserModelId();
    st->app = FriendlyAppName(winrt::hstring(st->source));
    st->playing = session.GetPlaybackInfo().PlaybackStatus() ==
                  GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;

    auto props = WaitFor(session.TryGetMediaPropertiesAsync());
    st->title = std::wstring(std::wstring_view(props.Title()));
    st->artist = std::wstring(std::wstring_view(props.Artist()));

    ReadTimeline(st);

    std::wstring key = st->app + L"|" + st->title + L"|" + st->artist + L"|" +
                       std::wstring(std::wstring_view(props.AlbumTitle()));
    bool reload = false;
    if (key != cache.key) {
        cache.key = key;
        cache.stream = InMemoryRandomAccessStream{nullptr};
        cache.retries = 0;
        reload = true;
    } else if (!cache.stream && cache.retries < 10) {
        cache.retries++;
        reload = true;
    }
    if (reload) {
        try {
            cache.stream = LoadArt(props);
        } catch (...) {
            cache.stream = InMemoryRandomAccessStream{nullptr};
        }
    }
    st->art = cache.stream;
    st->artKey = key;
    return st;
}

static void DoControl(int cmd) {
    GlobalSystemMediaTransportControlsSession s{nullptr};
    {
        std::lock_guard<std::mutex> l(g_sessionLock);
        s = g_session;
    }
    if (!s) return;
    try {
        if (cmd == 0) (void)s.TrySkipPreviousAsync();
        else if (cmd == 1) (void)s.TryTogglePlayPauseAsync();
        else (void)s.TrySkipNextAsync();
    } catch (...) {
    }
}

static void DoSeek(double frac) {
    if (g_endTicks <= g_startTicks) return;
    GlobalSystemMediaTransportControlsSession s{nullptr};
    {
        std::lock_guard<std::mutex> l(g_sessionLock);
        s = g_session;
    }
    if (!s) return;
    int64_t target = g_startTicks + (int64_t)(frac * (double)(g_endTicks - g_startTicks));
    try {
        (void)s.TryChangePlaybackPositionAsync(target);
    } catch (...) {
    }
}

static SolidColorBrush MakeBrush(uint8_t a, uint8_t r, uint8_t g, uint8_t b) {
    return SolidColorBrush(ColorHelper::FromArgb(a, r, g, b));
}

static void SetSeekVisual(double frac) {
    double w = g_w.seekHost.ActualWidth();
    if (w <= 0) return;
    frac = std::clamp(frac, 0.0, 1.0);
    g_w.seekFill.Width(frac * w);
    double x = std::clamp(frac * w - 7.0, 0.0, std::max(0.0, w - 14.0));
    g_w.seekThumb.Margin(Thickness{x, 0, 0, 0});
}

static void UpdateProgress() {
    auto now = GetTickCount64();
    bool advancing = g_w.playing && g_endTicks > g_startTicks;
    double fraction = g_w.position;
    if (advancing) fraction += (now - g_w.sampledAt) * 10000.0 / (g_endTicks - g_startTicks);
    if (!g_dragging) SetSeekVisual(now < g_holdUntil ? g_holdFrac : fraction);
    if ((advancing && fraction < 1.0) || now < g_holdUntil) {
        if (!g_w.progressTimer.IsEnabled()) g_w.progressTimer.Start();
    } else g_w.progressTimer.Stop();
}

static double FracFromEvent(PointerRoutedEventArgs const& e) {
    double w = g_w.seekHost.ActualWidth();
    if (w <= 0) return 0;
    double x = e.GetCurrentPoint(g_w.seekHost).Position().X;
    return std::clamp(x / w, 0.0, 1.0);
}

static void HookControls() {
    g_w.tokens[0] = WIDGET_EVENT(g_w.prev, Click)([](auto&&, auto&&) { DoControl(0); });
    g_w.tokens[1] = WIDGET_EVENT(g_w.play, Click)([](auto&&, auto&&) { DoControl(1); });
    g_w.tokens[2] = WIDGET_EVENT(g_w.next, Click)([](auto&&, auto&&) { DoControl(2); });

    g_w.tokens[3] = WIDGET_EVENT(g_w.seekHost, PointerEntered)([](IInsp const&, PointerRoutedEventArgs const&) {
        g_hover = true;
        g_w.seekThumb.Visibility(Visibility::Visible);
    });
    g_w.tokens[4] = WIDGET_EVENT(g_w.seekHost, PointerExited)([](IInsp const&, PointerRoutedEventArgs const&) {
        g_hover = false;
        if (!g_dragging) g_w.seekThumb.Visibility(Visibility::Collapsed);
    });
    g_w.tokens[5] = WIDGET_EVENT(g_w.seekHost, PointerPressed)([](IInsp const&, PointerRoutedEventArgs const& e) {
        if (g_endTicks <= g_startTicks) return;
        g_w.seekHost.CapturePointer(e.Pointer());
        g_dragging = true;
        g_w.seekThumb.Visibility(Visibility::Visible);
        SetSeekVisual(FracFromEvent(e));
        e.Handled(true);
    });
    g_w.tokens[6] = WIDGET_EVENT(g_w.seekHost, PointerMoved)([](IInsp const&, PointerRoutedEventArgs const& e) {
        if (g_dragging) SetSeekVisual(FracFromEvent(e));
    });
    g_w.tokens[7] = WIDGET_EVENT(g_w.seekHost, PointerReleased)([](IInsp const&, PointerRoutedEventArgs const& e) {
        if (!g_dragging) return;
        double frac = FracFromEvent(e);
        g_dragging = false;
        g_w.seekHost.ReleasePointerCapture(e.Pointer());
        SetSeekVisual(frac);
        g_holdFrac = frac;
        g_lastSeek = GetTickCount64();
        g_holdUntil = g_lastSeek + 1500;
        DoSeek(frac);
        g_w.progressTimer.Start();
        if (!g_hover) g_w.seekThumb.Visibility(Visibility::Collapsed);
        e.Handled(true);
    });
    g_w.tokens[8] = WIDGET_EVENT(g_w.seekHost, PointerCaptureLost)([](IInsp const&, PointerRoutedEventArgs const&) {
        if (!g_dragging) return;
        g_dragging = false;
        if (!g_hover) g_w.seekThumb.Visibility(Visibility::Collapsed);
    });
    g_w.tokens[9] = WIDGET_EVENT(g_w.seekHost, PointerCanceled)([](IInsp const&, PointerRoutedEventArgs const&) {
        if (!g_dragging) return;
        g_dragging = false;
        if (!g_hover) g_w.seekThumb.Visibility(Visibility::Collapsed);
    });
    g_w.hooked = true;
}

static void RefreshColors(bool light, bool hasArt) {
    auto text = light ? MakeBrush(255, 0x1A, 0x1A, 0x1A) : MakeBrush(255, 255, 255, 255);
    g_w.glyph.Foreground(text);
    if (!g_w.largeMusic) {
        g_w.app.Foreground(text);
        g_w.players.Foreground(text);
        g_w.title.Foreground(text);
        g_w.artist.Foreground(text);
        g_w.prev.Foreground(text);
        g_w.next.Foreground(text);
        if (g_w.volume) g_w.volume.Foreground(text);
        if (g_w.openPlayer) g_w.openPlayer.Foreground(text);
        g_w.seekTrack.Background(light ? MakeBrush(0x33, 0, 0, 0) : MakeBrush(0x33, 255, 255, 255));
    }
    if (hasArt) {
        g_w.tint.Background(light ? MakeBrush(0xB0, 255, 255, 255) : MakeBrush(0x99, 0, 0, 0));
    } else {
        g_w.tint.Background(MakeBrush(0, 0, 0, 0));
        g_w.bg.Background(light ? MakeBrush(255, 0xF3, 0xF3, 0xF3) : MakeBrush(255, 0x2B, 0x2B, 0x2B));
    }
}

// called on the UI thread right after the Music tile has been created
static void Wire(FrameworkElement const& r) {
    Ui w;
    w.app = Get<TextBlock>(r, L"MusicAppName");
    w.players = Get<Button>(r,L"MusicPlayers");
    WIDGET_EVENT(w.players,Click)([](auto&&,auto&&) {
        std::lock_guard widgetGuard(g_widgetLock);
        if (g_w.choices.size()<2) return;
        std::lock_guard sessionGuard(g_sessionLock);
        auto const& key=g_selectedPlayer.empty() ? g_w.currentPlayer : g_selectedPlayer;
        auto next=std::find(g_w.choices.begin(),g_w.choices.end(),key);
        if (next==g_w.choices.end() || ++next==g_w.choices.end()) next=g_w.choices.begin();
        g_selectedPlayer=*next;
        RequestRefresh();
        g_lastSeek=0;
        g_holdUntil=0;
    });
    w.title = Get<TextBlock>(r, L"MusicTitle");
    w.artist = Get<TextBlock>(r, L"MusicArtist");
    w.glyph = Get<TextBlock>(r, L"MusicArtGlyph");
    w.art = Get<Border>(r, L"MusicArt");
    w.bg = Get<Border>(r, L"MusicBg");
    w.tint = Get<Border>(r, L"MusicBgTint");
    w.seekTrack = Get<Border>(r, L"MusicSeekTrack");
    w.seekFill = Get<Border>(r, L"MusicSeekFill");
    w.seekHost = Get<Grid>(r, L"MusicSeekHost");
    w.seekThumb = Get<FrameworkElement>(r, L"MusicSeekThumb");
    w.prev = Get<Button>(r, L"MusicPrev");
    w.play = Get<Button>(r, L"MusicPlay");
    w.next = Get<Button>(r, L"MusicNext");
    w.volume = Get<Button>(r,L"MusicVolume");
    w.openPlayer = Get<Button>(r,L"MusicOpen");
    w.largeMusic = static_cast<bool>(r.FindName(L"MusicInfo"));
    if (!w.app || !w.title || !w.artist || !w.glyph || !w.art || !w.bg || !w.tint || !w.seekTrack ||
        !w.seekFill || !w.seekHost || !w.seekThumb || !w.prev || !w.play || !w.next) {
        return;
    }

    if (auto controls = Get<Grid>(r, L"MusicControls")) {
        Get<StackPanel>(r,L"MusicPlayerRow").Visibility(Visibility::Collapsed);
        w.artist.Visibility(Visibility::Collapsed);
        w.title.TextAlignment(TextAlignment::Center);
        using namespace winrt::Windows::UI::Xaml::Media::Animation;
        Storyboard fade;

        auto weakControls = winrt::make_weak(controls);
        WIDGET_EVENT(fade, Completed)([weakControls](auto&&, auto&&) {
            if (auto row = weakControls.get()) row.Visibility(Visibility::Visible);
        });
        WIDGET_EVENT(r, PointerEntered)([fade,weakArt=make_weak(w.art)](auto&&, auto&&) {
            if (auto art=weakArt.get()) {
                fade.Stop();
                fade.Children().Clear();
                auto opacity=WidgetTween(art.Opacity(),0,150,WidgetCurve::Linear);
                Storyboard::SetTarget(opacity,art);
                Storyboard::SetTargetProperty(opacity,L"Opacity");
                fade.Children().Append(opacity);
                fade.Begin();
            }
        });
        WIDGET_EVENT(r, PointerExited)([fade, weakControls](auto&&, auto&&) {
            fade.Stop();
            if (auto row = weakControls.get()) row.Visibility(Visibility::Collapsed);
        });
    }

    std::lock_guard<std::mutex> l(g_widgetLock);
    g_w = w;
    g_w.valid = true;
    g_w.ownerThread = GetCurrentThreadId();
    g_appliedArtKey.clear();
    g_appliedHasArt = -1;
    g_appliedLight = -1;
    g_dragging = false;
    g_hover = false;
    HookControls();
    DispatcherTimer timer;
    g_w.progressTimer = timer;
    timer.Interval(std::chrono::milliseconds(500));
    WIDGET_EVENT(timer,Tick)([weak=make_weak(w.play)](auto&&,auto&&) {
        if (g_stop || !startvisibility::visible) return;
        std::lock_guard guard(g_widgetLock);
        if (g_w.valid && weak.get()==g_w.play) UpdateProgress();
    });
    WIDGET_EVENT(r,ActualThemeChanged)([](auto&&,auto&&){ if (g_musicVisible) RequestRefresh(); });
    startvisibility::Bind(r,[weak=make_weak(w.play),timer](bool active) {
        if (!active) timer.Stop();
        if (weak.get()==g_w.play) SetVisible(active);
    });
    Wh_Log(L"Media widget hooked");
}

static void ApplyOnUiThread(std::shared_ptr<MediaState> s) {
    try {
        std::lock_guard<std::mutex> l(g_widgetLock);
        if (!g_w.valid || g_w.ownerThread != GetCurrentThreadId()) return;  // widget lives on another view
        if (!g_musicVisible || !g_w.play.IsLoaded()) return;

        {
            std::lock_guard guard(g_sessionLock);
            if (s->selected!=g_selectedPlayer) return;
            g_session=s->session;
        }
        if (unbox_value_or<hstring>(g_w.app.Tag(),L"")!=s->source) {
            g_lastSeek=0;
            g_holdUntil=0;
        }
        // seekbar (not while the user is dragging; briefly keep the chosen spot after a seek)
        g_startTicks = s->startTicks;
        g_endTicks = s->endTicks;
        g_w.position = s->progress / 100.0;
        g_w.sampledAt = s->sampledAt;
        g_w.playing = s->playing;
        UpdateProgress();

        if (s->timelineOnly) return;
        g_w.choices=s->players;
        g_w.currentPlayer=s->currentPlayer;
        g_w.players.Visibility(s->players.size()>1 ? Visibility::Visible : Visibility::Collapsed);
        g_w.app.Tag(box_value(winrt::hstring(s->source)));
        g_w.app.Text(s->hasSession ? winrt::hstring(s->app) : winrt::hstring(L"Music"));
        g_w.title.Text(s->title.empty() ? winrt::hstring(L"Nothing playing")
                                        : winrt::hstring(s->title));
        g_w.artist.Text(winrt::hstring(s->artist));
        g_w.play.Content(winrt::box_value(s->playing ? L"\uE769" : L"\uE768"));

        // album art + blurred background
        int hasArt = s->art ? 1 : 0;
        if (hasArt) {
            if (g_appliedArtKey != s->artKey) {
                BitmapImage big;
                big.SetSourceAsync(s->art.CloneStream());
                ImageBrush artBrush;
                artBrush.ImageSource(big);
                artBrush.Stretch(Stretch::UniformToFill);
                g_w.art.Background(artBrush);
                g_w.glyph.Visibility(Visibility::Collapsed);

                // tiny decode, stretched across the tile = soft blur
                BitmapImage small;
                small.DecodePixelType(DecodePixelType::Logical);
                small.DecodePixelWidth(24);
                small.SetSourceAsync(s->art.CloneStream());
                ImageBrush bgBrush;
                bgBrush.ImageSource(small);
                bgBrush.Stretch(Stretch::UniformToFill);
                g_w.bg.Background(bgBrush);

                g_appliedArtKey = s->artKey;
            }
        } else if (g_appliedHasArt != 0) {
            g_w.art.Background(MakeBrush(255, 0x4C, 0x4A, 0x48));
            g_w.glyph.Visibility(Visibility::Visible);
            g_appliedArtKey.clear();
        }

        int light = s->light ? 1 : 0;
        if (hasArt != g_appliedHasArt || light != g_appliedLight) {
            RefreshColors(s->light, hasArt != 0);
            g_appliedHasArt = hasArt;
            g_appliedLight = light;
        }
    } catch (...) {
    }
}

static void DispatchToViews(std::shared_ptr<MediaState> st) {
    VisitStartViews([st] { if (!g_stop && startvisibility::visible) ApplyOnUiThread(st); },CoreDispatcherPriority::Low);
}

static DWORD WINAPI Worker(LPVOID) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }

    {
        ArtCache cache;
        auto position = std::make_shared<winrt::handle>(CreateEventW(nullptr,FALSE,FALSE,nullptr));
        HANDLE waits[]={g_stopEvent,g_musicChanged->get(),position->get()};
        DWORD retry=INFINITE;
        while (*position) {
            DWORD wakeReason=WaitForMultipleObjects(2,waits,FALSE,retry);
            if (wakeReason==WAIT_OBJECT_0 || wakeReason==WAIT_FAILED) break;
            retry=INFINITE;
            if (!g_musicVisible) continue;
            try {
                auto mgr=WaitFor(MediaManager::RequestAsync(),5);
                if (!mgr) { retry=3000; continue; }
                auto changed=[wake=g_musicChanged](auto&&,auto&&){ SetEvent(wake->get()); };
                auto sessions=mgr.SessionsChanged(winrt::auto_revoke,changed);
                auto current=mgr.CurrentSessionChanged(winrt::auto_revoke,changed);
                SessionEvents events;
                std::shared_ptr<MediaState> state;
                DWORD reason=WAIT_OBJECT_0+1;
                ULONGLONG nextArtAttempt=0;
                while (g_musicVisible && WaitForSingleObject(g_stopEvent,0)==WAIT_TIMEOUT) {
                    if (reason==WAIT_OBJECT_0+2 && state && state->session) {
                        state=std::make_shared<MediaState>(*state);
                        state->timelineOnly=true;
                        ReadTimeline(state);
                    } else {
                        state=BuildState(mgr,cache,events,position);
                        nextArtAttempt=state->session && !state->art && cache.retries<10
                            ? GetTickCount64()+2000 : 0;
                    }
                    if (g_musicVisible) DispatchToViews(state);
                    DWORD delay=INFINITE;
                    if (nextArtAttempt) {
                        auto now=GetTickCount64();
                        delay=now>=nextArtAttempt ? 0 : static_cast<DWORD>(nextArtAttempt-now);
                    }
                    reason=WaitForMultipleObjects(3,waits,FALSE,delay);
                    if (reason==WAIT_OBJECT_0 || reason==WAIT_FAILED) break;
                }
                // Drop all event subscriptions while Start is hidden.
            } catch (...) {
                if (g_musicVisible) retry=3000;
            }
        }
        {
            std::lock_guard<std::mutex> l(g_sessionLock);
            g_session = nullptr;
        }
    }

    try {
        winrt::uninit_apartment();
    } catch (...) {
    }
    return 0;
}

static bool Start() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return false;
    g_musicChanged=std::make_shared<winrt::handle>(CreateEventW(nullptr,FALSE,g_musicVisible.load(),nullptr));
    if (*g_musicChanged) g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    if (!g_thread) {
        g_musicChanged->close();
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return false;
    }
    return true;
}

static void Stop() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    g_musicVisible=false;
    g_musicChanged.reset();
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

}  // namespace mediaw

// ===========================================================================
// Weather widget: Open-Meteo, ipwho.is, Fluent Emoji and Unsplash (no API keys)
// ===========================================================================
namespace lyrics {
static std::shared_ptr<WidgetAnimationClock> LoadingWave(Grid const& panel);
}

namespace weatherw {

using namespace winrt::Windows::Data::Json;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Media::Imaging;

using IInsp = winrt::Windows::Foundation::IInspectable;

struct Config {
    bool enabled = false, useIp = false;
    std::wstring city;
    bool fahrenheit = false;
    bool europeanAqi = false;
    int refreshMinutes = 15;
};

struct Location {
    double lat = 0;
    double lon = 0;
    std::wstring city;
};

struct ForecastDay {
    std::wstring weekday=L"--", high=L"--", low=L"--", rain=L"--", icon;
};

using AssetStream = winrt::Windows::Storage::Streams::InMemoryRandomAccessStream;
using AssetMap = std::map<std::wstring, AssetStream>;

struct WeatherState {
    AssetMap assets;
    int settingsVersion = -1;
    std::wstring error = L"Weather unavailable";
    ForecastDay days[5];
    // Yesterday through the fifth forecast day, in location-local calendar order.
    double rise[7]{}, sunset[7]{};
    long firstDay = 0;
    int offset=0;
    std::wstring humidity=L"Humidity --";
    int version = 0;
    std::wstring temp;
    std::wstring condition;
    std::wstring aqi;
    std::wstring city;
    std::wstring iconUrl;
    std::wstring bgUrl;
};

struct Ui {
    FrameworkElement root{nullptr};
    TextBlock status{nullptr};
    Image marker{nullptr};
    RectangleGeometry progress{nullptr};
    bool showingSun = false;
    std::shared_ptr<WidgetAnimationClock> loading;
    TextBlock temp{nullptr}, condition{nullptr}, aqi{nullptr}, city{nullptr};
    Image icon{nullptr};
    Border bg{nullptr};
    winrt::event_token iconFailed{};
    int appliedVersion = -1;
    std::wstring appliedIcon, appliedBg;
    DWORD ownerThread = 0;
};

static HANDLE g_stopEvent = nullptr;
static HANDLE g_refreshEvent = nullptr;
static std::atomic<int> g_weatherVisible{0}, g_forecastVisible{0}, g_solarVisible{0};
static HANDLE g_thread = nullptr;

static std::mutex g_cfgLock;
static Config g_cfg;
static std::atomic<int> g_cfgVersion{0};

static std::mutex g_widgetLock;
[[clang::no_destroy]] static std::map<std::pair<DWORD,std::wstring>,Ui> g_views;

static void Detach(const std::wstring& id) {
    std::lock_guard guard(g_widgetLock);
    g_views.erase(std::make_pair(GetCurrentThreadId(),id));
}

static std::wstring Trim(std::wstring s) {
    auto notSpace = [](wchar_t c) { return !iswspace(c); };
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
    s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
    return s;
}

static void LoadSettings() {
    Config c;

    c.enabled = Wh_GetIntSetting(L"weatherEnabled") != 0;
    c.useIp = Wh_GetIntSetting(L"weatherUseIp") != 0;
    PCWSTR city = Wh_GetStringSetting(L"city");
    c.city = Trim(city ? city : L"");
    Wh_FreeStringSetting(city);

    PCWSTR units = Wh_GetStringSetting(L"units");
    c.fahrenheit = units && _wcsicmp(units, L"fahrenheit") == 0;
    Wh_FreeStringSetting(units);

    PCWSTR aqi = Wh_GetStringSetting(L"aqiStandard");
    c.europeanAqi = aqi && _wcsicmp(aqi, L"european") == 0;
    Wh_FreeStringSetting(aqi);

    c.refreshMinutes = std::clamp(Wh_GetIntSetting(L"refreshMinutes"), 5, 180);

    std::lock_guard<std::mutex> l(g_cfgLock);
    if (g_cfg.enabled == c.enabled && g_cfg.useIp == c.useIp && g_cfg.city == c.city &&
        g_cfg.fahrenheit == c.fahrenheit && g_cfg.europeanAqi == c.europeanAqi &&
        g_cfg.refreshMinutes == c.refreshMinutes) return;
    g_cfg = c;
    ++g_cfgVersion;
}

static Config GetConfig() {
    std::lock_guard<std::mutex> l(g_cfgLock);
    return g_cfg;
}

static const wchar_t* kIconBase = L"https://cdn.jsdelivr.net/gh/microsoft/fluentui-emoji@1ffb34c752ecf5d402f04cfb4b392c77f57c54bc/assets/";

static const wchar_t* kIconSun = L"Sun/3D/sun_3d.png";
static const wchar_t* kIconSunSmallCloud = L"Sun%20behind%20small%20cloud/3D/sun_behind_small_cloud_3d.png";
static const wchar_t* kIconSunCloud = L"Sun%20behind%20cloud/3D/sun_behind_cloud_3d.png";
static const wchar_t* kIconSunRain = L"Sun%20behind%20rain%20cloud/3D/sun_behind_rain_cloud_3d.png";
static const wchar_t* kIconMoon = L"Crescent%20moon/3D/crescent_moon_3d.png";
static const wchar_t* kIconCloud = L"Cloud/3D/cloud_3d.png";
static const wchar_t* kIconFog = L"Fog/3D/fog_3d.png";
static const wchar_t* kIconRain = L"Cloud%20with%20rain/3D/cloud_with_rain_3d.png";
static const wchar_t* kIconSnow = L"Cloud%20with%20snow/3D/cloud_with_snow_3d.png";
static const wchar_t* kIconStorm = L"Cloud%20with%20lightning%20and%20rain/3D/cloud_with_lightning_and_rain_3d.png";

enum Bg { BgClear, BgPartly, BgOvercast, BgRain, BgStorm, BgSnow, BgFog, BgNight };

// 400px Unsplash photos hosted in the mod repository, in Bg enum order.
static constexpr wchar_t kBgBase[] =
    L"https://raw.githubusercontent.com/mayanksh3khar/start-menu-windhawk-mod/"
    L"394602224bad81ef51a95b157ed38de820a0f4fc/weather/";
static constexpr const wchar_t* kBgFiles[] = {
    L"clear-day.jpg", L"partly-cloudy.jpg", L"overcast.jpg", L"rain.jpg",
    L"storm.jpg", L"snow.jpg", L"fog.jpg", L"clear-night.jpg",
};

struct Cond {
    const wchar_t* text;
    const wchar_t* icon;
    Bg bg;
};

// WMO weather interpretation codes as used by Open-Meteo
static Cond Describe(int code, bool day) {
    switch (code) {
        case 0: return day ? Cond{L"Clear sky", kIconSun, BgClear} : Cond{L"Clear night", kIconMoon, BgNight};
        case 1: return day ? Cond{L"Mainly clear", kIconSunSmallCloud, BgClear} : Cond{L"Mainly clear", kIconMoon, BgNight};
        case 2: return day ? Cond{L"Partly cloudy", kIconSunCloud, BgPartly} : Cond{L"Partly cloudy", kIconCloud, BgNight};
        case 3: return {L"Overcast", kIconCloud, BgOvercast};
        case 45: case 48: return {L"Fog", kIconFog, BgFog};
        case 51: return {L"Light drizzle", kIconRain, BgRain};
        case 53: return {L"Drizzle", kIconRain, BgRain};
        case 55: return {L"Dense drizzle", kIconRain, BgRain};
        case 56: case 57: return {L"Freezing drizzle", kIconRain, BgRain};
        case 61: return {L"Light rain", kIconRain, BgRain};
        case 63: return {L"Rain", kIconRain, BgRain};
        case 65: return {L"Heavy rain", kIconRain, BgRain};
        case 66: case 67: return {L"Freezing rain", kIconRain, BgRain};
        case 71: return {L"Light snow", kIconSnow, BgSnow};
        case 73: return {L"Snow", kIconSnow, BgSnow};
        case 75: return {L"Heavy snow", kIconSnow, BgSnow};
        case 77: return {L"Snow grains", kIconSnow, BgSnow};
        case 80: return {L"Light showers", day ? kIconSunRain : kIconRain, BgRain};
        case 81: return {L"Showers", day ? kIconSunRain : kIconRain, BgRain};
        case 82: return {L"Heavy showers", day ? kIconSunRain : kIconRain, BgRain};
        case 85: case 86: return {L"Snow showers", kIconSnow, BgSnow};
        case 95: return {L"Thunderstorm", kIconStorm, BgStorm};
        case 96: case 99: return {L"Hailstorm", kIconStorm, BgStorm};
        default: return {L"Unknown", kIconCloud, BgOvercast};
    }
}

static std::wstring IconUrl(const wchar_t* path) {
    return std::wstring(kIconBase) + path;
}

static std::wstring BgUrl(Bg bg) {
    return std::wstring(kBgBase) + kBgFiles[bg];
}

static std::wstring AqiLabel(double v, bool european) {
    if (european) {
        if (v <= 20) return L"Good";
        if (v <= 40) return L"Fair";
        if (v <= 60) return L"Moderate";
        if (v <= 80) return L"Poor";
        if (v <= 100) return L"Very poor";
        return L"Extreme";
    }
    if (v <= 50) return L"Good";
    if (v <= 100) return L"Moderate";
    if (v <= 150) return L"Poor";  // unhealthy for sensitive groups
    if (v <= 200) return L"Unhealthy";
    if (v <= 300) return L"Severe";
    return L"Hazardous";
}

struct WinHttpHandle {
    HINTERNET h = nullptr;
    WinHttpHandle() = default;
    explicit WinHttpHandle(HINTERNET handle) : h(handle) {}
    WinHttpHandle(WinHttpHandle const&) = delete;
    WinHttpHandle& operator=(WinHttpHandle const&) = delete;
    ~WinHttpHandle() {
        if (h) WinHttpCloseHandle(h);
    }
};

[[noreturn]] static void ThrowWinHttp(const wchar_t* step) {
    DWORD err = GetLastError();
    throw winrt::hresult_error(
        HRESULT_FROM_WIN32(err),
        winrt::hstring(std::wstring(step) + L" failed (error " + std::to_wstring(err) + L")"));
}

static std::string HttpGetBytes(std::wstring const& url, size_t limit) {
    wchar_t host[256] = {};
    wchar_t path[1024] = {};
    wchar_t extra[2048] = {};
    URL_COMPONENTS uc = {};
    uc.dwStructSize = sizeof(uc);
    uc.lpszHostName = host;
    uc.dwHostNameLength = ARRAYSIZE(host);
    uc.lpszUrlPath = path;
    uc.dwUrlPathLength = ARRAYSIZE(path);
    uc.lpszExtraInfo = extra;
    uc.dwExtraInfoLength = ARRAYSIZE(extra);
    if (!WinHttpCrackUrl(url.c_str(), (DWORD)url.size(), 0, &uc)) ThrowWinHttp(L"WinHttpCrackUrl");

    WinHttpHandle session(WinHttpOpen(L"StartMenuWeatherWidget/0.1", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                      WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session.h) ThrowWinHttp(L"WinHttpOpen");
    WinHttpSetTimeouts(session.h, 10000, 10000, 10000, 10000);

    WinHttpHandle connect(WinHttpConnect(session.h, host, uc.nPort, 0));
    if (!connect.h) ThrowWinHttp(L"WinHttpConnect");

    std::wstring target = std::wstring(path) + extra;
    DWORD flags = (uc.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    WinHttpHandle req(WinHttpOpenRequest(connect.h, L"GET", target.c_str(), nullptr, WINHTTP_NO_REFERER,
                                         WINHTTP_DEFAULT_ACCEPT_TYPES, flags));
    if (!req.h) ThrowWinHttp(L"WinHttpOpenRequest");

    if (!WinHttpSendRequest(req.h, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0))
        ThrowWinHttp(L"WinHttpSendRequest");
    if (!WinHttpReceiveResponse(req.h, nullptr)) ThrowWinHttp(L"WinHttpReceiveResponse");

    DWORD status = 0, sz = sizeof(status);
    if (!WinHttpQueryHeaders(req.h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX))
        ThrowWinHttp(L"WinHttpQueryHeaders");
    if (status != 200) {
        throw winrt::hresult_error(E_FAIL, winrt::hstring(L"HTTP status " + std::to_wstring(status)));
    }

    std::string body;
    for (;;) {
        DWORD avail = 0;
        if (!WinHttpQueryDataAvailable(req.h, &avail)) ThrowWinHttp(L"WinHttpQueryDataAvailable");
        if (avail == 0) break;
        size_t old = body.size();
        body.resize(old + avail);
        DWORD read = 0;
        if (!WinHttpReadData(req.h, &body[old], avail, &read)) ThrowWinHttp(L"WinHttpReadData");
        body.resize(old + read);
        if (body.size() > limit) throw winrt::hresult_error(E_FAIL, L"Response too large");
    }

    return body;
}

// Only the Weather worker reads, validates or writes assets. The UI gets
// independent stream cursors, never filesystem paths or remote image URIs.
static constexpr size_t kAssetLimit = 1024 * 1024;

static AssetStream DecodeAsset(const std::string& bytes, bool photo) {
    using namespace winrt::Windows::Storage::Streams;
    using winrt::Windows::Graphics::Imaging::BitmapDecoder;
    AssetStream stream;
    DataWriter writer(stream);
    auto first = reinterpret_cast<const uint8_t*>(bytes.data());
    writer.WriteBytes(winrt::array_view<const uint8_t>(first, first + bytes.size()));
    writer.StoreAsync().get();
    writer.DetachStream();
    stream.Seek(0);
    auto decoder = BitmapDecoder::CreateAsync(
        photo ? BitmapDecoder::JpegDecoderId() : BitmapDecoder::PngDecoderId(), stream).get();
    if (!decoder.PixelWidth() || !decoder.PixelHeight() ||
        decoder.PixelWidth() > 1024 || decoder.PixelHeight() > 1024)
        throw winrt::hresult_invalid_argument();
    decoder.GetPixelDataAsync().get(); // Reject truncated files before caching.
    stream.Seek(0);
    return stream;
}

static AssetStream LoadAsset(const std::wstring& url, int config) {
    namespace fs = std::filesystem;
    const bool photo = url.starts_with(kBgBase);
    if (!photo && !url.starts_with(kIconBase)) throw winrt::hresult_invalid_argument();
    // URLs are constructed only from the pinned constants above.
    const auto name = url.substr(url.rfind(L'/') + 1);
    fs::path file;
    try {
        file = widgetstorage::Folder() / L"Weather" / (photo ? L"Backgrounds" : L"Icons") / name;
        std::ifstream in(file, std::ios::binary | std::ios::ate);
        if (in) {
            auto length = static_cast<std::streamoff>(in.tellg());
            if (length > 0 && length <= static_cast<std::streamoff>(kAssetLimit)) {
                std::string bytes(static_cast<size_t>(length), '\0');
                in.seekg(0);
                if (in.read(bytes.data(), length)) {
                    auto stream = DecodeAsset(bytes, photo);
                    Wh_Log(L"Weather cache: loaded %s", name.c_str());
                    return stream;
                }
            }
        }
    } catch (...) {
        Wh_Log(L"Weather cache: unable to use %s", name.c_str());
    }

    if (g_stop || !g_weatherVisible || g_cfgVersion.load() != config) return nullptr;
    auto bytes = HttpGetBytes(url, kAssetLimit);
    auto stream = DecodeAsset(bytes, photo);
    if (file.empty()) return stream;
    auto temp = file;
    temp += L"." + std::to_wstring(GetCurrentProcessId()) + L".tmp";
    try {
        fs::create_directories(file.parent_path());
        std::ofstream out;
        out.exceptions(std::ios::badbit | std::ios::failbit);
        out.open(temp, std::ios::binary | std::ios::trunc);
        out.write(bytes.data(), bytes.size());
        out.close();
        winrt::check_bool(MoveFileExW(temp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING));
        Wh_Log(L"Weather cache: saved %s", name.c_str());
    } catch (...) {
        std::error_code ignored;
        fs::remove(temp, ignored);
        Wh_Log(L"Weather cache: using %s in memory only", name.c_str());
    }
    return stream;
}

static BitmapImage AssetImage(const WeatherState& state, const std::wstring& url) {
    auto it = state.assets.find(url);
    if (it == state.assets.end()) return nullptr;
    BitmapImage bitmap;
    bitmap.SetSourceAsync(it->second.CloneStream());
    return bitmap;
}

static std::wstring HttpGetString(std::wstring const& url) {
    auto body = HttpGetBytes(url, 4 * 1024 * 1024);
    if (body.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, body.data(), (int)body.size(), nullptr, 0);
    std::wstring out(n > 0 ? n : 0, L'\0');
    if (n > 0) MultiByteToWideChar(CP_UTF8, 0, body.data(), (int)body.size(), out.data(), n);
    return out;
}

static JsonObject GetJson(std::wstring const& url) {
    std::wstring text = HttpGetString(url);
    return JsonObject::Parse(winrt::hstring(text));
}

static bool TryNumber(JsonObject const& o, const wchar_t* key, double& out) {
    if (!o.HasKey(key)) return false;
    auto v = o.GetNamedValue(key);
    if (v.ValueType() != JsonValueType::Number) return false;
    out = v.GetNumber();
    return true;
}

static Location ResolveLocation(Config const& cfg) {
    Location loc;
    if (!cfg.city.empty()) {
        std::wstring url =
            L"https://geocoding-api.open-meteo.com/v1/search?count=1&language=en&format=json&name=" +
            std::wstring(Uri::EscapeComponent(winrt::hstring(cfg.city)));
        auto json = GetJson(url);
        if (!json.HasKey(L"results")) {
            throw winrt::hresult_error(E_FAIL, L"City not found");
        }
        auto r = json.GetNamedArray(L"results").GetObjectAt(0);
        loc.lat = r.GetNamedNumber(L"latitude");
        loc.lon = r.GetNamedNumber(L"longitude");
        loc.city = std::wstring(std::wstring_view(r.GetNamedString(L"name", L"")));
    } else {
        if (!cfg.useIp) throw hresult_error(E_ACCESSDENIED);
        auto json = GetJson(L"https://ipwho.is/?fields=success,city,latitude,longitude");
        if (!json.GetNamedBoolean(L"success", false)) {
            throw winrt::hresult_error(E_FAIL, L"IP lookup failed");
        }
        loc.lat = json.GetNamedNumber(L"latitude");
        loc.lon = json.GetNamedNumber(L"longitude");
        loc.city = std::wstring(std::wstring_view(json.GetNamedString(L"city", L"")));
    }
    if (loc.city.empty()) loc.city = L"Local";
    return loc;
}

static std::shared_ptr<WeatherState> FetchWeather(Location const& loc, Config const& cfg, int version, int cfgVer) {
    auto st = std::make_shared<WeatherState>();
    st->version = version;
    st->city = loc.city;

    std::wstring coords = L"&latitude=" + std::to_wstring(loc.lat) + L"&longitude=" + std::to_wstring(loc.lon);

    // Weather
    std::wstring wurl =
        L"https://api.open-meteo.com/v1/forecast?current=temperature_2m,weather_code,is_day,relative_humidity_2m"
        L"&timezone=auto&timeformat=unixtime&past_days=1&forecast_days=6&daily=sunrise,sunset,weather_code,"
        L"temperature_2m_max,temperature_2m_min,precipitation_probability_max&temperature_unit=" +
        std::wstring(cfg.fahrenheit ? L"fahrenheit" : L"celsius") + coords;
    auto response = GetJson(wurl);
    auto w = response.GetNamedObject(L"current");
    double temp = 0, code = 3, isDay = 1;
    if (!TryNumber(w, L"temperature_2m", temp)) throw winrt::hresult_error(E_FAIL, L"No temperature in response");
    TryNumber(w, L"weather_code", code);
    TryNumber(w, L"is_day", isDay);

    st->temp = std::to_wstring(std::lround(temp)) + L"\u00B0" + (cfg.fahrenheit ? L"F" : L"C");
    Cond c = Describe((int)code, isDay != 0);
    st->condition = c.text;
    st->iconUrl = IconUrl(c.icon);
    st->bgUrl = BgUrl(c.bg);

    double humidity;
    if (TryNumber(w, L"relative_humidity_2m", humidity))
        st->humidity = L"Humidity " + std::to_wstring(std::lround(humidity)) + L"%";
    try {
        st->offset = static_cast<int>(response.GetNamedNumber(L"utc_offset_seconds"));
        auto daily = response.GetNamedObject(L"daily");
        auto value = [&](const wchar_t* key, unsigned index) -> double {
            try { return daily.GetNamedArray(key).GetNumberAt(index); }
            catch (...) { return NAN; }
        };
        double first = value(L"time",0);
        if (std::isfinite(first))
            st->firstDay = std::lround((first + st->offset)/86400.);
        for (unsigned i=0; i<7; ++i) {
            st->rise[i] = value(L"sunrise",i);
            st->sunset[i] = value(L"sunset",i);
        }
        static constexpr const wchar_t* names[] = {L"Sun",L"Mon",L"Tue",L"Wed",L"Thu",L"Fri",L"Sat"};
        for (unsigned i=2; i<=6; ++i) {
            auto& day = st->days[i-2];
            double date = value(L"time",i);
            // Round local midnight to the nearest day across DST changes.
            if (std::isfinite(date) && date>0)
                day.weekday = names[(std::lround((date+st->offset)/86400.)+4)%7];
            auto format = [&](const wchar_t* key, const wchar_t* suffix) -> std::wstring {
                double n = value(key,i);
                if (!std::isfinite(n)) return L"--";
                return std::to_wstring(std::lround(n)) + suffix;
            };
            day.high = format(L"temperature_2m_max",L"\u00B0");
            day.low = format(L"temperature_2m_min",L"\u00B0");
            day.rain = format(L"precipitation_probability_max",L"%");
            double sky = value(L"weather_code",i);
            if (std::isfinite(sky)) day.icon = IconUrl(Describe((int)sky,true).icon);
        }
    } catch (...) { Wh_Log(L"Daily weather unavailable"); }

    // Air quality (optional, may be unavailable for some places)
    st->aqi = L"AQI --";
    try {
        const wchar_t* field = cfg.europeanAqi ? L"european_aqi" : L"us_aqi";
        std::wstring aurl = std::wstring(L"https://air-quality-api.open-meteo.com/v1/air-quality?current=") + field + coords;
        if (!g_weatherVisible || g_stop || cfgVer != g_cfgVersion.load()) return st;
        auto a = GetJson(aurl).GetNamedObject(L"current");
        double aqi = 0;
        if (TryNumber(a, field, aqi)) {
            st->aqi = L"AQI " + std::to_wstring(std::lround(aqi)) + L" (" + AqiLabel(aqi, cfg.europeanAqi) + L")";
        }
    } catch (...) {
        Wh_Log(L"Air quality request failed");
    }
    return st;
}

static std::shared_ptr<WeatherState> ErrorState(int version) {
    auto st = std::make_shared<WeatherState>();
    st->version = version;
    return st;
}

static void UpdateWeatherShade(FrameworkElement const& root) {
    auto shade = Get<Border>(root,L"WeatherShade");
    auto stops = shade.Background().as<LinearGradientBrush>().GradientStops();
    const uint8_t channel = root.ActualTheme() == ElementTheme::Light ? 255 : 0;
    const uint8_t top = channel ? 0x70 : 0x1A;
    const uint8_t bottom = channel ? 0x99 : 0x66;
    stops.GetAt(0).Color({top,channel,channel,channel});
    stops.GetAt(1).Color({bottom,channel,channel,channel});
    for (int i=0; i<5; ++i) {
        auto drop = Get<winrt::Windows::UI::Xaml::Shapes::Path>(root,(L"RainDrop"+std::to_wstring(i)).c_str());
        if (!drop) break;
        drop.Fill().as<SolidColorBrush>().Color(channel
            ? winrt::Windows::UI::Color{255,0x16,0x80,0xD8}
            : winrt::Windows::UI::Color{255,0x64,0xBE,0xFF});
    }
}

// called on the UI thread right after the Weather tile has been created
static void Wire(FrameworkElement const& r) {
    Ui w;
    UpdateWeatherShade(r);
    WIDGET_EVENT(r, ActualThemeChanged)([](FrameworkElement const& sender, auto&&) {
        UpdateWeatherShade(sender);
    });
    w.loading = lyrics::LoadingWave(Get<Grid>(r,L"WeatherLoading"));
    w.root = r;
    w.status = Get<TextBlock>(r,L"DayStatus");
    if (w.status) {
        w.marker = Get<Image>(r,L"SunMarker");
        w.progress = Get<FrameworkElement>(r,L"DayArc").Clip();
    }
    w.temp = Get<TextBlock>(r, L"WeatherTemp");
    w.condition = Get<TextBlock>(r, L"WeatherCondition");
    w.aqi = Get<TextBlock>(r, L"WeatherAqi");
    w.city = Get<TextBlock>(r, L"WeatherCity");
    w.icon = Get<Image>(r, L"WeatherIcon");
    w.bg = Get<Border>(r, L"WeatherBg");
    if (!w.temp || !w.condition || !w.aqi || !w.city || !w.icon || !w.bg) return;
    const bool forecast = !!Get<TextBlock>(r, L"Weekday0");
    const bool solar = !!w.marker;
    startvisibility::Bind(r, [forecast, solar](bool active) {
        if (forecast) g_forecastVisible.fetch_add(active ? 1 : -1);
        if (solar) g_solarVisible.fetch_add(active ? 1 : -1);
        g_weatherVisible.fetch_add(active ? 1 : -1);
        if (g_refreshEvent) SetEvent(g_refreshEvent);
    });

    std::lock_guard<std::mutex> l(g_widgetLock);
    w.ownerThread = GetCurrentThreadId();
    w.iconFailed = WIDGET_EVENT(w.icon, ImageFailed)([](IInsp const&, ExceptionRoutedEventArgs const&) {
        Wh_Log(L"Weather icon failed to load");
    });
    std::wstring id(unbox_value_or<hstring>(r.Tag(),L"").c_str());
    g_views[{w.ownerThread,id}] = std::move(w);
    Wh_Log(L"Weather widget hooked");
}

static std::wstring LocalSunTime(double timestamp, int offset) {
    int minutes = static_cast<int>(std::fmod(timestamp + offset,86400.) / 60);
    wchar_t text[12];
    swprintf_s(text,L"%02d:%02d",minutes/60,minutes%60);
    return text;
}

static void UpdateDaylight(Ui& view, WeatherState const& s, bool changed) {
    if (!view.status) return;
    auto& root = view.root;
    const double now = static_cast<double>(std::time(nullptr));
    const double local = now + s.offset;
    const long today = static_cast<long>(std::floor(local/86400.)) - s.firstDay;
    const double hour = std::fmod(local,86400.)/3600.;
    // Noon is closer from 06:00 until 18:00. Morning and evening
    // share one continuous sunset-to-sunrise interval across midnight.
    const bool day = hour >= 6 && hour < 18;
    const long left = today - (hour < 6 ? 1 : 0);
    const long right = left + (day ? 0 : 1);
    double start = 0, end = 0;
    if (left >= 0 && right < 7) {
        start = day ? s.rise[left] : s.sunset[left];
        end = day ? s.sunset[right] : s.rise[right];
    }
    const bool valid = start > 0 && end > start;
    if (changed || view.showingSun != day) {
        Get<TextBlock>(root,L"Humidity").Text(s.humidity);
        Get<TextBlock>(root,L"SolarStart").Text(day ? L"Sunrise" : L"Sunset");
        Get<TextBlock>(root,L"SolarEnd").Text(day ? L"Sunset" : L"Sunrise");
        Get<TextBlock>(root,L"Rise").Text(valid ? LocalSunTime(start,s.offset) : L"--:--");
        Get<TextBlock>(root,L"SetTime").Text(valid ? LocalSunTime(end,s.offset) : L"--:--");
        Get<Canvas>(root,L"SolarCurve").RenderTransform().as<ScaleTransform>().ScaleY(day ? 1 : -1);
        // The two horizon crossings are at x=12 and x=120 on the 132-wide path.
        auto arc = Get<winrt::Windows::UI::Xaml::Shapes::Path>(root,L"DayArc");
        auto stops = arc.Stroke().as<LinearGradientBrush>().GradientStops();
        constexpr winrt::Windows::UI::Color gold{255,255,204,98};
        constexpr winrt::Windows::UI::Color midnight{255,44,68,156};
        stops.GetAt(0).Color(day ? midnight : gold);
        stops.GetAt(1).Color(day ? gold : midnight);
        stops.GetAt(2).Color(day ? gold : midnight);
        stops.GetAt(3).Color(day ? midnight : gold);
        view.marker.Source(AssetImage(s, IconUrl(day ? kIconSun : kIconMoon)));
        view.showingSun = day;
    }
    if (!valid) {
        view.marker.Visibility(Visibility::Collapsed);
        view.progress.Rect({0,0,0,46});
        view.status.Text(L"Sun times unavailable");
        return;
    }

    const double t = std::clamp((now-start)/(end-start),0.,1.);
    const double x = 12 + 108*t;
    const double y = 34 - 88*t*(1-t);
    view.progress.Rect({0,0,static_cast<float>(x),46});
    Canvas::SetLeft(view.marker,x-11);
    Canvas::SetTop(view.marker,(day ? y : 46-y)-11);
    view.marker.Visibility(Visibility::Visible);

    // The actual solar events can fall on either side of the 6 o'clock switch.
    double next = now < start ? start : end;
    bool nextRise = now < start ? day : !day;
    if (now >= end) {
        nextRise = day;
        next = day ? (today+1 < 7 ? s.rise[today+1] : 0) : s.sunset[right];
    }
    if (!(next > now)) {
        view.status.Text(day ? L"After sunset" : L"After sunrise");
        return;
    }
    int minutes = static_cast<int>(std::ceil((next-now)/60));
    view.status.Text(std::to_wstring(minutes/60) + L"h " + std::to_wstring(minutes%60) +
                     (nextRise ? L"m to sunrise" : L"m to sunset"));
}

static void UpdateForecast(Ui& view, WeatherState const& s) {
    auto& root = view.root;
    if (!Get<TextBlock>(root,L"Weekday0")) return;
    for (int i=0; i<5; ++i) {
        auto n = std::to_wstring(i);
        auto& day = s.days[i];
        Get<TextBlock>(root,(L"Weekday"+n).c_str()).Text(day.weekday);
        Get<TextBlock>(root,(L"High"+n).c_str()).Text(day.high);
        Get<TextBlock>(root,(L"Low"+n).c_str()).Text(day.low);
        Get<TextBlock>(root,(L"Rain"+n).c_str()).Text(day.rain);
        auto sky = Get<Image>(root,(L"Sky"+n).c_str());
        if (day.icon.empty()) sky.Source(nullptr);
        else sky.Source(AssetImage(s, day.icon));
    }
}

static void ApplyToTile(Ui& view, const std::shared_ptr<WeatherState>& s) {
    try {
        if (!view.root.IsLoaded()) return;

        if (s->temp.empty()) {
            if (view.appliedVersion != s->version) {
                view.loading->Stop();
                Get<Border>(view.root,L"WeatherPlaceholder").Visibility(Visibility::Visible);
                Get<Grid>(view.root,L"WeatherLoading").Visibility(Visibility::Collapsed);
                Get<Grid>(view.root,L"WeatherContent").Visibility(Visibility::Collapsed);
                auto error = Get<TextBlock>(view.root,L"WeatherError");
                error.Text(s->error);
                error.Visibility(Visibility::Visible);
                view.appliedVersion = s->version;
            }
            return;
        }
        UpdateDaylight(view,*s, view.appliedVersion != s->version);
        if (view.appliedVersion == s->version) return;
        UpdateForecast(view,*s);

        view.temp.Text(winrt::hstring(s->temp));
        view.condition.Text(winrt::hstring(s->condition));
        view.aqi.Text(winrt::hstring(s->aqi));
        view.city.Text(winrt::hstring(s->city));

        if (view.appliedIcon != s->iconUrl) {
            auto image = AssetImage(*s, s->iconUrl);
            view.icon.Source(image);
            view.appliedIcon = image ? s->iconUrl : L"";
        }
        if (view.appliedBg != s->bgUrl) {
            if (auto image = AssetImage(*s, s->bgUrl)) {
                ImageBrush brush;
                brush.ImageSource(image);
                brush.Stretch(Stretch::UniformToFill);
                view.bg.Background(brush);
                view.appliedBg = s->bgUrl;
            } else {
                view.bg.Background(nullptr);
                view.appliedBg.clear();
            }
        }
        view.loading->Stop();
        Get<Border>(view.root,L"WeatherPlaceholder").Visibility(Visibility::Collapsed);
        Get<Grid>(view.root,L"WeatherLoading").Visibility(Visibility::Collapsed);
        Get<TextBlock>(view.root,L"WeatherError").Visibility(Visibility::Collapsed);
        Get<Grid>(view.root,L"WeatherContent").Visibility(Visibility::Visible);
        view.appliedVersion = s->version;
    } catch (...) {
    }
}

static void ApplyOnUiThread(const std::shared_ptr<WeatherState>& s) {
    std::lock_guard guard(g_widgetLock);
    for (auto& [key,view] : g_views)
        if (key.first == GetCurrentThreadId()) ApplyToTile(view,s);
}

static startvisibility::Latest<WeatherState> latestFrame;
static void RefreshVisible() {
    if (!startvisibility::visible || !g_weatherVisible) return;
    if (auto latest=latestFrame.Get(); latest && latest->settingsVersion == g_cfgVersion.load())
        ApplyOnUiThread(latest);
}
static void DispatchToViews(std::shared_ptr<WeatherState> frame) {
    latestFrame.Store(frame);
    if (!startvisibility::visibleWindows.load()) return;
    VisitStartViews([] {
        if (!g_stop && startvisibility::visible) RefreshVisible();
    },CoreDispatcherPriority::Low);
}

static DWORD WINAPI Worker(LPVOID) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }

    {
        Location loc;
        bool haveLoc = false;
        int cachedConfig = -1;
        ULONGLONG locTime = 0;
        ULONGLONG nextRefresh = 0;
        int version = 0;
        AssetMap assets;
        std::map<std::wstring, ULONGLONG> retryAfter;
        std::shared_ptr<WeatherState> last;
        HANDLE waits[2] = {g_stopEvent, g_refreshEvent};

        for (;;) {
            if (g_stop || WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) break;
            if (!g_weatherVisible.load()) {
                if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) != WAIT_OBJECT_0 + 1) break;
                continue;
            }
            ULONGLONG now = GetTickCount64();
            int cfgVer = g_cfgVersion.load();
            Config cfg = GetConfig();
            if (cachedConfig != cfgVer) {
                cachedConfig = cfgVer;
                last.reset();
                nextRefresh = 0;
                haveLoc = false;
            }
            if (!cfg.enabled || (cfg.city.empty() && !cfg.useIp)) {
                auto prompt = ErrorState(++version);
                prompt->settingsVersion = cfgVer;
                prompt->error = !cfg.enabled ? L"Enable online weather in mod settings"
                                             : L"Set a city or allow IP location in mod settings";
                DispatchToViews(prompt);
                if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) != WAIT_OBJECT_0 + 1) break;
                continue;
            }
            if (now >= nextRefresh) {
                try {
                    if (cfgVer != g_cfgVersion.load() || !g_weatherVisible) continue;
                    if (!haveLoc || now - locTime > 6ULL * 3600 * 1000) {
                        loc = ResolveLocation(cfg);
                        haveLoc = true;
                        locTime = now;
                    }
                    if (!g_weatherVisible || cfgVer != g_cfgVersion.load()) continue;
                    auto fresh = FetchWeather(loc, cfg, ++version, cfgVer);
                    if (cfgVer != g_cfgVersion.load() || !g_weatherVisible) continue;
                    fresh->assets = assets;
                    last = std::move(fresh);
                    last->settingsVersion = cfgVer;
                    nextRefresh = now + (ULONGLONG)cfg.refreshMinutes * 60 * 1000;
                } catch (winrt::hresult_error const& e) {
                    Wh_Log(L"Weather refresh failed: 0x%08X", (unsigned)e.code().value);
                    nextRefresh = now + 60 * 1000;
                    if (!last) last = ErrorState(++version);
                } catch (...) {
                    Wh_Log(L"Weather refresh failed");
                    nextRefresh = now + 60 * 1000;
                    if (!last) last = ErrorState(++version);
                }
            }

            if (last && cfgVer == g_cfgVersion.load() && g_weatherVisible) {
                if (last->settingsVersion == -1) last->settingsVersion = cfgVer;
                // Publish the readings first. Fetch at most one missing image
                // per pass, rechecking visibility and settings between requests.
                DispatchToViews(last);
                if (!last->temp.empty()) {
                    std::vector<std::wstring> needed{last->iconUrl, last->bgUrl};
                    if (g_solarVisible) {
                        const auto hour = std::fmod(std::time(nullptr) + double(last->offset), 86400.) / 3600.;
                        needed.push_back(IconUrl(hour >= 6 && hour < 18 ? kIconSun : kIconMoon));
                    }
                    if (g_forecastVisible)
                        for (const auto& day : last->days) needed.push_back(day.icon);

                    bool attempted = false;
                    for (const auto& url : needed) {
                        if (url.empty() || assets.contains(url) || retryAfter[url] > GetTickCount64()) continue;
                        if (g_stop || !g_weatherVisible || cfgVer != g_cfgVersion.load()) break;
                        attempted = true;
                        try {
                            auto image = LoadAsset(url, cfgVer);
                            if (image) {
                                assets.emplace(url, std::move(image));
                                // Published frames may still be in use by a XAML thread.
                                last = std::make_shared<WeatherState>(*last);
                                last->assets = assets;
                                last->version = ++version;
                            }
                        } catch (...) {
                            retryAfter[url] = GetTickCount64() + 60000;
                            Wh_Log(L"Weather cache: retry %s after 60 seconds", url.substr(url.rfind(L'/')+1).c_str());
                        }
                        break;
                    }
                    if (attempted) continue;
                }
            }

            // Only the daylight display needs the five-second cadence.
            auto after=GetTickCount64();
            auto remaining=nextRefresh>after ? nextRefresh-after : 1ULL;
            DWORD timeout=static_cast<DWORD>(std::min<ULONGLONG>(remaining, 5000));
            DWORD w=WaitForMultipleObjects(2,waits,FALSE,timeout);
            if (w!=WAIT_TIMEOUT && w!=WAIT_OBJECT_0+1) break;
        }
    }

    try {
        winrt::uninit_apartment();
    } catch (...) {
    }
    return 0;
}

static bool Start() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_refreshEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stopEvent && g_refreshEvent)
        g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    if (!g_thread) {
        if (g_stopEvent) CloseHandle(g_stopEvent);
        if (g_refreshEvent) CloseHandle(g_refreshEvent);
        g_stopEvent = g_refreshEvent = nullptr;
        return false;
    }
    return true;
}

static void SettingsChanged() {
    LoadSettings();
    if (g_refreshEvent) SetEvent(g_refreshEvent);
}

static void Stop() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_refreshEvent) {
        CloseHandle(g_refreshEvent);
        g_refreshEvent = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    latestFrame.Store(nullptr);
}

}  // namespace weatherw


// ===========================================================================
// Card host: shows a Windows widget selected by the user inside a tile.
// The mod registers as a widget host with the Windows widget service, creates the
// widget, reads its Adaptive Card template + data, expands the template and draws
// the card. The picker uses definition IDs from the installed widget catalog.
// ===========================================================================

// Recognize copies saved during layout testing without creating new ones.
static constexpr wchar_t kCopySuffix[] = L"::wh-copy-";
static std::wstring WidgetTypeId(const std::wstring& id) {
    auto pos = id.rfind(kCopySuffix);
    if (pos == std::wstring::npos) return id;
    auto first = pos + std::size(kCopySuffix) - 1;
    if (first == id.size() || id.find_first_not_of(L"0123456789",first) != std::wstring::npos)
        return id;
    return id.substr(0,pos);
}

namespace cardhost {

using namespace winrt::Windows::Data::Json;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::Storage::Streams;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Media::Imaging;

// the Foundation using-directive also exposes winrt's IUnknown/IInspectable, so name the COM ones explicitly
using ComUnknown = ::IUnknown;
using ComInspectable = ::IInspectable;

// ---- which widget to show ----
static const wchar_t* kHostId = L"6E1F3B52-7A0D-4B8C-9C3E-5D2A8F4B1C70";   // identifies this mod to the widget service
static const wchar_t* kCustomizeVerb = L"widgetmod:customize";   // internal marker for the pencil button

// ---- ids from Microsoft.Windows.Widgets.winmd / the Widgets Platform Runtime manifest ----
static const GUID kIidIUnknown = {0x00000000, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kIidIInspectable = {0xAF86E2E0, 0xB12D, 0x4C6A, {0x9C, 0x5A, 0xD7, 0xAA, 0x65, 0x10, 0x1E, 0x90}};
static const GUID kIidAsyncInfo = {0x00000036, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kClsidHostMgr = {0x297FDBDE, 0x595D, 0x4083, {0x82, 0xB1, 0x76, 0x8B, 0xEE, 0x65, 0xF6, 0xC9}};
static const GUID kIidHost = {0x0EC56173, 0xFD86, 0x474F, {0xA1, 0xA0, 0x08, 0x3E, 0xD2, 0x26, 0x86, 0x57}};
static const GUID kIidHostContext = {0x36617BAA, 0xEDDE, 0x5EB0, {0x9E, 0x3C, 0x5B, 0xCE, 0x4F, 0xDD, 0xD3, 0x7A}};
static const GUID kClsidCatalog = {0x3E11DF0F, 0x42EB, 0x4747, {0x9A, 0x35, 0x80, 0x2D, 0x98, 0xB5, 0xBC, 0xF0}};
static const GUID kIidWidgetDefinition2 = {0x13EC5965, 0xBECB, 0x57DE, {0xBF, 0x5A, 0xFD, 0x9B, 0x1C, 0xD4, 0xB6, 0x85}};
static const GUID kIidWidget2 = {0x8280D0EA, 0xD8A5, 0x5938, {0xA1, 0x56, 0xCA, 0x37, 0xFB, 0x59, 0x21, 0xAC}};

// ---- hand-written ABI (vtable order = metadata order in the winmd) ----
struct IWidgetProviderDefinitionABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Id(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DisplayName(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Icon(void** value) = 0;
};
struct IWidgetCapabilityABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Size(INT32* value) = 0;   // 0 small, 1 medium, 2 large
};
struct IWidgetThemeResourcesABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Icon(void** value) = 0;
};
struct IWidgetDefinitionABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Id(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ProviderDefinition(IWidgetProviderDefinitionABI** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DisplayTitle(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Description(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AllowMultiple(unsigned char* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWidgetCapabilities(UINT32* count, IWidgetCapabilityABI*** items) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetThemeResource(INT32 theme, IWidgetThemeResourcesABI** resources) = 0;
};
struct IWidgetCatalogABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE GetWidgetDefinitions(UINT32* count, void*** items) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProviderDefinitions(UINT32* count, void*** items) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWidgetDefinition(HSTRING id, IWidgetDefinitionABI** value) = 0;
};
struct IWidgetDefinition2ABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_AdditionalInfoUri(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsCustomizable(unsigned char* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Type(INT32* value) = 0;   // 0 native card, 1 web based
};
struct IWidget2ABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE NotifyCustomizationRequestedAsync(void** op) = 0;
};
struct IWidgetABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Id(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DefinitionId(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_TemplateLastUpdated(INT64* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DataLastUpdated(INT64* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCardTemplateAsync(void** op) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCardDataAsync(void** op) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCustomStateAsync(void** op) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSizeAsync(void** op) = 0;
    virtual HRESULT STDMETHODCALLTYPE NotifyActionInvokedAsync(HSTRING verb, HSTRING data, void** op) = 0;
    virtual HRESULT STDMETHODCALLTYPE DeleteAsync(void** op) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetCustomStateAsync(HSTRING state, void** op) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetSizeAsync(INT32 size, void** op) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_WidgetUpdated(ComUnknown* handler, INT64* token) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_WidgetUpdated(INT64 token) = 0;
};
struct IWidgetHostContextABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Id(HSTRING* value) = 0;
};
struct IWidgetHostABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_HostContext(IWidgetHostContextABI** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_HostContext(IWidgetHostContextABI* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateWidgetAsync(HSTRING id, INT32 size, void** op) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWidget(HSTRING id, IWidgetABI** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWidgets(UINT32* count, IWidgetABI*** items) = 0;
};
struct IAsyncInfoABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Id(UINT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Status(INT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE Cancel() = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
};
struct IAsyncOpABI : ComInspectable {   // IAsyncOperation<T>: put_Completed, get_Completed, GetResults
    virtual HRESULT STDMETHODCALLTYPE put_Completed(void* handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(void** handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults(void* result) = 0;
};

// our side of the host registration: an object that tells the service who we are
struct HostContextObj final : IWidgetHostContextABI {
    volatile LONG ref = 1;
    HSTRING id = nullptr;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        if (IsEqualGUID(riid, kIidIUnknown) || IsEqualGUID(riid, kIidIInspectable) || IsEqualGUID(riid, kIidHostContext)) {
            *ppv = static_cast<IWidgetHostContextABI*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() { return (ULONG)InterlockedIncrement(&ref); }
    ULONG STDMETHODCALLTYPE Release() {
        ULONG r = (ULONG)InterlockedDecrement(&ref);
        if (r == 0) {
            if (id) WindowsDeleteString(id);
            delete this;
        }
        return r;
    }
    HRESULT STDMETHODCALLTYPE GetIids(ULONG* count, IID** iids) {
        *count = 1;
        *iids = (IID*)CoTaskMemAlloc(sizeof(IID));
        if (!*iids) return E_OUTOFMEMORY;
        (*iids)[0] = kIidHostContext;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* name) {
        const wchar_t* n = L"Microsoft.Windows.Widgets.Hosts.WidgetHostContext";
        return WindowsCreateString(n, (UINT32)wcslen(n), name);
    }
    HRESULT STDMETHODCALLTYPE GetTrustLevel(::TrustLevel* level) {
        *level = ::BaseTrust;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_Id(HSTRING* value) { return WindowsDuplicateString(id, value); }
};

static HSTRING MakeHs(const wchar_t* s) {
    HSTRING h = nullptr;
    WindowsCreateString(s, (UINT32)wcslen(s), &h);
    return h;
}
static std::wstring HStr(HSTRING h) {
    UINT32 n = 0;
    const wchar_t* p = h ? WindowsGetStringRawBuffer(h, &n) : nullptr;
    return p ? std::wstring(p, n) : std::wstring();
}

static void LogChunks(const wchar_t* label, const std::wstring& s) {
    Wh_Log(L"CardHost: %s (%u chars)", label, (unsigned)s.size());
    for (size_t i = 0; i < s.size(); i += 700) Wh_Log(L"CardHost:   %s", s.substr(i, 700).c_str());
}

// ---- card template engine: ${expression}, $data, $when, $index ----

struct Val {
    enum Kind { Null, Bool, Num, Str, Json };
    Kind k = Null;
    bool b = false;
    double n = 0;
    std::wstring s;
    IJsonValue j{nullptr};
};

// Budgets are per frame, shared by nested scopes and array repetitions.
// Reject excessive nesting before invoking the JSON parser or renderer.
struct CardLimit {};
static constexpr size_t kCardInput = 1024 * 1024;
static constexpr size_t kCardOutput = 2 * kCardInput;
static constexpr size_t kCardText = 128 * 1024;
static constexpr unsigned kCardDepth = 64;

static void CheckJsonDepth(const std::wstring& text) {
    unsigned nesting = 0;
    bool quoted = false, escape = false;
    for (auto c : text) {
        if (escape) { escape = false; continue; }
        if (quoted && c == L'\\') { escape = true; continue; }
        if (c == L'"') quoted = !quoted;
        if (quoted) continue;
        if (c == L'{' || c == L'[') {
            if (++nesting > kCardDepth) throw CardLimit{};
        } else if ((c == L'}' || c == L']') && nesting) --nesting;
    }
}

struct CardBudget {
    size_t remaining = kCardOutput;
    unsigned steps = 65536, depth = 0;
    void Charge(size_t units = 0) {
        if (!steps || units > remaining) throw CardLimit{};
        --steps;
        remaining -= units;
    }
};
struct CardLevel {
    CardBudget& budget;
    explicit CardLevel(CardBudget& b) : budget(b) {
        budget.Charge();
        if (budget.depth >= kCardDepth) throw CardLimit{};
        ++budget.depth;
    }
    ~CardLevel() { --budget.depth; }
};

static void AppendCardText(std::wstring& target, const std::wstring& text) {
    if (target.size() > kCardText || text.size() > kCardText - target.size()) throw CardLimit{};
    target += text;
}

struct Scope {
    CardBudget& budget;
    IJsonValue root{nullptr};
    IJsonValue data{nullptr};
    IJsonValue host{nullptr};   // $host: hostTheme, widgetSize
    int index = -1;
};

static std::wstring LowerW(std::wstring s) {
    for (auto& c : s) c = (wchar_t)towlower(c);
    return s;
}

static std::wstring FormatNum(double n) {
    wchar_t b[64];
    if (n == std::floor(n) && std::fabs(n) < 1e15) swprintf_s(b, L"%.0f", n);
    else swprintf_s(b, L"%g", n);
    return b;
}

static Val MakeBool(bool v) { Val r; r.k = Val::Bool; r.b = v; return r; }
static Val MakeNum(double v) { Val r; r.k = Val::Num; r.n = v; return r; }
static Val MakeStr(const std::wstring& v) { Val r; r.k = Val::Str; r.s = v; return r; }

static Val FromJson(IJsonValue const& v) {
    Val r;
    if (!v) return r;
    switch (v.ValueType()) {
        case JsonValueType::Boolean: r.k = Val::Bool; r.b = v.GetBoolean(); break;
        case JsonValueType::Number: r.k = Val::Num; r.n = v.GetNumber(); break;
        case JsonValueType::String: r.k = Val::Str; r.s = v.GetString().c_str(); break;
        case JsonValueType::Array:
        case JsonValueType::Object: r.k = Val::Json; r.j = v; break;
        default: break;
    }
    return r;
}

static IJsonValue ToJson(Val const& v) {
    switch (v.k) {
        case Val::Bool: return JsonValue::CreateBooleanValue(v.b);
        case Val::Num: return JsonValue::CreateNumberValue(v.n);
        case Val::Str: return JsonValue::CreateStringValue(winrt::hstring(v.s));
        case Val::Json: return v.j;
        default: return JsonValue::CreateNullValue();
    }
}

static bool Truthy(Val const& v) {
    switch (v.k) {
        case Val::Bool: return v.b;
        case Val::Num: return v.n != 0;
        case Val::Str: return !v.s.empty() && LowerW(v.s) != L"false";
        case Val::Json: return true;
        default: return false;
    }
}

static std::wstring ToStr(Val const& v) {
    switch (v.k) {
        case Val::Bool: return v.b ? L"true" : L"false";
        case Val::Num: return FormatNum(v.n);
        case Val::Str: return v.s;
        case Val::Json: return v.j ? std::wstring(v.j.Stringify().c_str()) : std::wstring();
        default: return L"";
    }
}

static double ToNum(Val const& v) {
    switch (v.k) {
        case Val::Num: return v.n;
        case Val::Bool: return v.b ? 1 : 0;
        case Val::Str: return wcstod(v.s.c_str(), nullptr);
        default: return 0;
    }
}

static bool ValEq(Val const& a, Val const& b) {
    if (a.k == Val::Null || b.k == Val::Null) return a.k == b.k;
    if (a.k == Val::Num && b.k == Val::Num) return a.n == b.n;
    if (a.k == Val::Bool && b.k == Val::Bool) return a.b == b.b;
    return ToStr(a) == ToStr(b);
}

static Val Prop(Val const& base, const std::wstring& name) {
    if (base.k != Val::Json || !base.j) return Val{};
    try {
        if (base.j.ValueType() == JsonValueType::Object) {
            JsonObject o = base.j.GetObject();
            if (o.HasKey(winrt::hstring(name))) return FromJson(o.GetNamedValue(winrt::hstring(name)));
            std::wstring ln = LowerW(name);   // widget templates and data often differ in letter case
            for (auto const& kv : o) {
                if (LowerW(std::wstring(kv.Key().c_str())) == ln) return FromJson(kv.Value());
            }
        } else if (base.j.ValueType() == JsonValueType::Array && name == L"length") {
            return MakeNum((double)base.j.GetArray().Size());
        }
    } catch (...) {
    }
    return Val{};
}

static Val IndexVal(Val const& base, Val const& idx) {
    if (base.k != Val::Json || !base.j) return Val{};
    try {
        if (base.j.ValueType() == JsonValueType::Array && idx.k == Val::Num) {
            JsonArray a = base.j.GetArray();
            int i = (int)idx.n;
            if (i >= 0 && i < (int)a.Size()) return FromJson(a.GetAt((uint32_t)i));
        } else if (base.j.ValueType() == JsonValueType::Object) {
            return Prop(base, ToStr(idx));
        }
    } catch (...) {
    }
    return Val{};
}

static Val ResolveIdent(const std::wstring& n, Scope const& sc) {
    if (n == L"$root") return FromJson(sc.root);
    if (n == L"$host") return FromJson(sc.host);
    if (n == L"$data") return FromJson(sc.data);
    if (n == L"$index") return MakeNum(sc.index);
    Val d = Prop(FromJson(sc.data), n);
    if (d.k != Val::Null) return d;
    return Prop(FromJson(sc.root), n);
}

static Val CallFn(const std::wstring& nameIn, std::vector<Val> const& a) {
    std::wstring n = LowerW(nameIn);
    auto arg = [&](size_t i) -> Val { return i < a.size() ? a[i] : Val{}; };
    if (n == L"if") return Truthy(arg(0)) ? arg(1) : arg(2);
    if (n == L"equals") return MakeBool(ValEq(arg(0), arg(1)));
    if (n == L"not") return MakeBool(!Truthy(arg(0)));
    if (n == L"and") {
        for (auto const& v : a) if (!Truthy(v)) return MakeBool(false);
        return MakeBool(true);
    }
    if (n == L"or") {
        for (auto const& v : a) if (Truthy(v)) return MakeBool(true);
        return MakeBool(false);
    }
    if (n == L"greater") return MakeBool(ToNum(arg(0)) > ToNum(arg(1)));
    if (n == L"greaterorequals") return MakeBool(ToNum(arg(0)) >= ToNum(arg(1)));
    if (n == L"less") return MakeBool(ToNum(arg(0)) < ToNum(arg(1)));
    if (n == L"lessorequals") return MakeBool(ToNum(arg(0)) <= ToNum(arg(1)));
    if (n == L"count" || n == L"length") {
        Val v = arg(0);
        if (v.k == Val::Json && v.j) {
            if (v.j.ValueType() == JsonValueType::Array) return MakeNum((double)v.j.GetArray().Size());
            if (v.j.ValueType() == JsonValueType::Object) return MakeNum((double)v.j.GetObject().Size());
        }
        if (v.k == Val::Str) return MakeNum((double)v.s.size());
        return MakeNum(0);
    }
    if (n == L"string") return MakeStr(ToStr(arg(0)));
    if (n == L"int") return MakeNum(std::trunc(ToNum(arg(0))));
    if (n == L"float") return MakeNum(ToNum(arg(0)));
    if (n == L"bool") return MakeBool(Truthy(arg(0)));
    if (n == L"empty") return MakeBool(!Truthy(arg(0)));
    if (n == L"exists") return MakeBool(arg(0).k != Val::Null);
    if (n == L"toupper") {
        std::wstring s = ToStr(arg(0));
        for (auto& c : s) c = (wchar_t)towupper(c);
        return MakeStr(s);
    }
    if (n == L"tolower") return MakeStr(LowerW(ToStr(arg(0))));
    if (n == L"trim") {
        std::wstring s = ToStr(arg(0));
        size_t b = 0, e = s.size();
        while (b < e && iswspace(s[b])) b++;
        while (e > b && iswspace(s[e - 1])) e--;
        return MakeStr(s.substr(b, e - b));
    }
    if (n == L"concat") {
        std::wstring s;
        for (auto const& v : a) AppendCardText(s, ToStr(v));
        return MakeStr(s);
    }
    if (n == L"substring") {
        std::wstring s = ToStr(arg(0));
        int st = (int)ToNum(arg(1));
        int len = a.size() > 2 ? (int)ToNum(arg(2)) : (int)s.size();
        if (st < 0) st = 0;
        if (st > (int)s.size()) st = (int)s.size();
        if (len < 0) len = 0;
        return MakeStr(s.substr((size_t)st, (size_t)len));
    }
    if (n == L"indexof") {
        size_t pos = ToStr(arg(0)).find(ToStr(arg(1)));
        return MakeNum(pos == std::wstring::npos ? -1.0 : (double)pos);
    }
    if (n == L"replace") {
        std::wstring s = ToStr(arg(0)), from = ToStr(arg(1)), to = ToStr(arg(2));
        if (!from.empty()) {
            size_t pos = 0;
            while ((pos = s.find(from, pos)) != std::wstring::npos) {
                if (s.size() - from.size() + to.size() > kCardText) throw CardLimit{};
                s.replace(pos, from.size(), to);
                pos += to.size();
            }
        }
        return MakeStr(s);
    }
    if (n == L"formatnumber") {
        wchar_t b[64];
        int dec = (int)ToNum(arg(1));
        if (dec < 0) dec = 0;
        if (dec > 10) dec = 10;
        swprintf_s(b, L"%.*f", dec, ToNum(arg(0)));
        return MakeStr(b);
    }
    if (n == L"formatdatetime") return MakeStr(ToStr(arg(0)));   // not supported: returns the text unchanged
    if (n == L"json") {
        std::wstring s = ToStr(arg(0));
        JsonObject parsed;
        CheckJsonDepth(s);
        if (JsonObject::TryParse(winrt::hstring(s), parsed)) return FromJson(parsed);
        return Val{};
    }
    Wh_Log(L"CardHost: unsupported template function %s", nameIn.c_str());
    return Val{};
}

static size_t FindClose(const std::wstring& s, size_t from);

struct Parser {
    const std::wstring& s;
    Scope const& sc;
    size_t p = 0;
    Parser(const std::wstring& str, Scope const& scope) : s(str), sc(scope) {}

    void Ws() { while (p < s.size() && iswspace(s[p])) p++; }
    bool Take(const wchar_t* t) {
        Ws();
        size_t n = wcslen(t);
        if (s.compare(p, n, t) == 0) {
            p += n;
            return true;
        }
        return false;
    }
    std::wstring Ident() {
        size_t st = p;
        while (p < s.size() && (iswalnum(s[p]) || s[p] == L'_' || s[p] == L'$')) p++;
        return s.substr(st, p - st);
    }

    Val Expr() { return Ternary(); }

    Val Ternary() {
        CardLevel level(sc.budget);
        Val c = Or();
        Ws();
        if (p < s.size() && s[p] == L'?') {
            p++;
            Val a = Ternary();
            Ws();
            if (p < s.size() && s[p] == L':') p++;
            Val b = Ternary();
            return Truthy(c) ? a : b;
        }
        return c;
    }
    Val Or() {
        Val l = And();
        while (Take(L"||")) {
            Val r = And();
            l = MakeBool(Truthy(l) || Truthy(r));
        }
        return l;
    }
    Val And() {
        Val l = Eq();
        while (Take(L"&&")) {
            Val r = Eq();
            l = MakeBool(Truthy(l) && Truthy(r));
        }
        return l;
    }
    Val Eq() {
        Val l = Rel();
        for (;;) {
            if (Take(L"==")) { Val r = Rel(); l = MakeBool(ValEq(l, r)); }
            else if (Take(L"!=")) { Val r = Rel(); l = MakeBool(!ValEq(l, r)); }
            else break;
        }
        return l;
    }
    Val Rel() {
        Val l = Add();
        for (;;) {
            if (Take(L"<=")) { Val r = Add(); l = MakeBool(ToNum(l) <= ToNum(r)); }
            else if (Take(L">=")) { Val r = Add(); l = MakeBool(ToNum(l) >= ToNum(r)); }
            else if (Take(L"<")) { Val r = Add(); l = MakeBool(ToNum(l) < ToNum(r)); }
            else if (Take(L">")) { Val r = Add(); l = MakeBool(ToNum(l) > ToNum(r)); }
            else break;
        }
        return l;
    }
    Val Add() {
        Val l = Mul();
        for (;;) {
            if (Take(L"+")) {
                Val r = Mul();
                if (l.k == Val::Str || r.k == Val::Str) {
                    auto text = ToStr(l);
                    AppendCardText(text, ToStr(r));
                    sc.budget.Charge(text.size());
                    l = MakeStr(text);
                }
                else l = MakeNum(ToNum(l) + ToNum(r));
            } else if (Take(L"-")) {
                Val r = Mul();
                l = MakeNum(ToNum(l) - ToNum(r));
            } else break;
        }
        return l;
    }
    Val Mul() {
        Val l = Unary();
        for (;;) {
            if (Take(L"*")) { Val r = Unary(); l = MakeNum(ToNum(l) * ToNum(r)); }
            else if (Take(L"/")) { Val r = Unary(); double d = ToNum(r); l = MakeNum(d == 0 ? 0 : ToNum(l) / d); }
            else if (Take(L"%")) { Val r = Unary(); double d = ToNum(r); l = MakeNum(d == 0 ? 0 : std::fmod(ToNum(l), d)); }
            else break;
        }
        return l;
    }
    Val Unary() {
        CardLevel level(sc.budget);
        if (Take(L"!")) return MakeBool(!Truthy(Unary()));
        if (Take(L"-")) return MakeNum(-ToNum(Unary()));
        return Postfix();
    }
    Val Postfix() {
        Val v = Primary();
        for (;;) {
            Ws();
            if (p + 1 < s.size() && s[p] == L'.' && (iswalpha(s[p + 1]) || s[p + 1] == L'_' || s[p + 1] == L'$')) {
                p++;
                std::wstring id = Ident();
                v = Prop(v, id);
            } else if (p < s.size() && s[p] == L'[') {
                p++;
                Val i = Expr();
                Ws();
                if (p < s.size() && s[p] == L']') p++;
                v = IndexVal(v, i);
            } else break;
        }
        return v;
    }
    Val Primary() {
        Ws();
        if (p >= s.size()) return Val{};
        wchar_t c = s[p];
        if (c == L'{') {
            size_t end = FindClose(s, p + 1);
            JsonObject object;
            if (end != std::wstring::npos) CheckJsonDepth(s.substr(p, end - p + 1));
            if (end != std::wstring::npos && JsonObject::TryParse(s.substr(p, end - p + 1), object)) {
                p = end + 1;
                return FromJson(object);
            }
        }
        if (c == L'(') {
            p++;
            Val v = Expr();
            Ws();
            if (p < s.size() && s[p] == L')') p++;
            return v;
        }
        if (c == L'\'' || c == L'"') {
            wchar_t q = c;
            p++;
            std::wstring out;
            while (p < s.size() && s[p] != q) {
                if (s[p] == L'\\' && p + 1 < s.size()) p++;
                out += s[p++];
            }
            if (p < s.size()) p++;
            return MakeStr(out);
        }
        if (iswdigit(c)) {
            wchar_t* end = nullptr;
            double v = wcstod(s.c_str() + p, &end);
            p = (size_t)(end - s.c_str());
            return MakeNum(v);
        }
        if (iswalpha(c) || c == L'_' || c == L'$') {
            std::wstring id = Ident();
            Ws();
            if (p < s.size() && s[p] == L'(') {
                p++;
                std::vector<Val> args;
                Ws();
                if (p < s.size() && s[p] == L')') {
                    p++;
                } else {
                    for (;;) {
                        if (args.size() >= 128) throw CardLimit{};
                        args.push_back(Expr());
                        sc.budget.Charge(args.back().s.size());
                        Ws();
                        if (p < s.size() && s[p] == L',') { p++; continue; }
                        if (p < s.size() && s[p] == L')') p++;
                        break;
                    }
                }
                if (LowerW(id) == L"getproperty") {
                    if (args.size() == 1) return ResolveIdent(ToStr(args[0]), sc);
                    if (args.size() == 2) return Prop(args[0], ToStr(args[1]));
                    return Val{};
                }
                return CallFn(id, args);
            }
            if (id == L"true") return MakeBool(true);
            if (id == L"false") return MakeBool(false);
            if (id == L"null") return Val{};
            return ResolveIdent(id, sc);
        }
        p++;   // unknown character: skip it so parsing always makes progress
        return Val{};
    }
};

static Val EvalExpr(const std::wstring& expr, Scope const& sc) {
    if (expr.size() > 16384) throw CardLimit{};
    Parser ps(expr, sc);
    return ps.Expr();
}

static size_t FindClose(const std::wstring& s, size_t from) {
    int depth = 1;
    wchar_t q = 0;
    for (size_t i = from; i < s.size(); i++) {
        wchar_t c = s[i];
        if (q) {
            if (c == L'\\') i++;
            else if (c == q) q = 0;
            continue;
        }
        if (c == L'\'' || c == L'"') q = c;
        else if (c == L'{') depth++;
        else if (c == L'}') {
            if (--depth == 0) return i;
        }
    }
    return std::wstring::npos;
}

// "text ${expr} more" -> string; a string that is exactly one ${expr} keeps the value's type
static Val Interpolate(const std::wstring& s, Scope const& sc) {
    if (s.size() > kCardText) throw CardLimit{};
    if (s.find(L"${") == std::wstring::npos) return MakeStr(s);
    std::wstring out;
    size_t i = 0;
    for (;;) {
        size_t a = s.find(L"${", i);
        if (a == std::wstring::npos) {
            AppendCardText(out, s.substr(i));
            break;
        }
        AppendCardText(out, s.substr(i, a - i));
        size_t e = FindClose(s, a + 2);
        if (e == std::wstring::npos) {
            AppendCardText(out, s.substr(a));
            break;
        }
        Val v = EvalExpr(s.substr(a + 2, e - (a + 2)), sc);
        if (a == 0 && e + 1 == s.size()) return v;
        AppendCardText(out, ToStr(v));
        i = e + 1;
    }
    return MakeStr(out);
}

static IJsonValue ExpandValue(IJsonValue const& v, Scope const& sc);
static IJsonValue ExpandObject(JsonObject const& o, Scope sc, bool applyData);

static void EmitOne(JsonObject const& o, Scope const& sc, JsonArray& out) {
    if (o.HasKey(L"$when")) {
        IJsonValue w = ExpandValue(o.GetNamedValue(L"$when"), sc);
        if (!Truthy(FromJson(w))) return;
    }
    IJsonValue e = ExpandObject(o, sc, false);
    out.Append(e);
}

static void ExpandArrayItem(IJsonValue const& e, Scope const& sc, JsonArray& out) {
    if (e.ValueType() != JsonValueType::Object) {
        IJsonValue x = ExpandValue(e, sc);
        if (x.ValueType() != JsonValueType::Null) out.Append(x);
        return;
    }
    JsonObject o = e.GetObject();
    if (!o.HasKey(L"$data")) {
        EmitOne(o, sc, out);
        return;
    }
    IJsonValue dv = ExpandValue(o.GetNamedValue(L"$data"), sc);
    if (dv.ValueType() == JsonValueType::Array) {
        int i = 0;
        for (auto const& item : dv.GetArray()) {
            Scope s2 = sc;
            s2.data = item;
            s2.index = i++;
            EmitOne(o, s2, out);
        }
    } else if (dv.ValueType() != JsonValueType::Null) {
        Scope s2 = sc;
        s2.data = dv;
        s2.index = -1;
        EmitOne(o, s2, out);
    }
}

static IJsonValue ExpandObject(JsonObject const& o, Scope sc, bool applyData) {
    sc.budget.Charge();
    if (applyData && o.HasKey(L"$data")) {
        IJsonValue dv = ExpandValue(o.GetNamedValue(L"$data"), sc);
        if (dv.ValueType() == JsonValueType::Object) {
            sc.data = dv;
            sc.index = -1;
        }
    }
    JsonObject out;
    for (auto const& kv : o) {
        winrt::hstring k = kv.Key();
        if (k == L"$data" || k == L"$when") continue;
        sc.budget.Charge(k.size());
        IJsonValue nv = ExpandValue(kv.Value(), sc);
        if (nv.ValueType() == JsonValueType::Null) continue;   // unresolved binding: leave the property out
        if (k == L"backgroundImage" && nv.ValueType() == JsonValueType::Object &&
            nv.GetObject().GetNamedString(L"url", L"").empty()) continue;
        out.SetNamedValue(k, nv);
    }
    return out;
}

static IJsonValue ExpandValue(IJsonValue const& v, Scope const& sc) {
    CardLevel level(sc.budget);
    switch (v.ValueType()) {
        case JsonValueType::String: {
            auto bound = Interpolate(std::wstring(v.GetString()), sc);
            if (bound.s.size() > kCardText) throw CardLimit{};
            // A binding may splice an entire data object into each repeated row.
            sc.budget.Charge(bound.k == Val::Json && bound.j ? bound.j.Stringify().size() : bound.s.size());
            return ToJson(bound);
        }
        case JsonValueType::Array: {
            JsonArray out;
            for (auto const& e : v.GetArray()) ExpandArrayItem(e, sc, out);
            return out;
        }
        case JsonValueType::Object: return ExpandObject(v.GetObject(), sc, true);
        default: return v;
    }
}

// ---- small JSON accessors used by the renderer ----
static std::wstring JStr(JsonObject const& o, const wchar_t* k, const wchar_t* def = L"") {
    if (!o.HasKey(k)) return def;
    IJsonValue v = o.GetNamedValue(k);
    switch (v.ValueType()) {
        case JsonValueType::String: return std::wstring(v.GetString().c_str());
        case JsonValueType::Number: return FormatNum(v.GetNumber());
        case JsonValueType::Boolean: return v.GetBoolean() ? L"true" : L"false";
        default: return def;
    }
}


// ---- shared state ----

struct PendingAction {
    std::wstring verb, data;
};
static HANDLE g_stopEvent = nullptr;
static HANDLE g_catalogThread = nullptr;
static winrt::handle g_catalogWake;
static std::atomic<bool> g_catalogRequested{false};
static void RequestCatalog() {
    g_catalogRequested = true;
    if (g_catalogWake) SetEvent(g_catalogWake.get());
}
static bool g_debugLog = false;

// ---- talking to the widget service (worker thread, MTA) ----

static HRESULT AwaitAsync(ComUnknown* op, DWORD timeoutMs) {
    IAsyncInfoABI* info = nullptr;
    HRESULT hr = op->QueryInterface(kIidAsyncInfo, (void**)&info);
    if (FAILED(hr) || !info) return FAILED(hr) ? hr : E_NOINTERFACE;
    ULONGLONG end = GetTickCount64() + timeoutMs;
    for (;;) {
        INT32 st = 0;
        hr = info->get_Status(&st);
        if (FAILED(hr)) break;
        if (st != 0) {   // 0 = Started
            if (st == 1) {
                hr = S_OK;
            } else {
                HRESULT ec = E_FAIL;
                info->get_ErrorCode(&ec);
                hr = FAILED(ec) ? ec : E_FAIL;
            }
            break;
        }
        if (GetTickCount64() > end) {
            info->Cancel();
            hr = HRESULT_FROM_WIN32(ERROR_TIMEOUT);
            break;
        }
        Sleep(15);
    }
    info->Release();
    return hr;
}

// The Widgets service can retain marshaled references after a host is released
// or an event is revoked. Disconnect each local object while its worker still
// owns a reference and COM is initialized, including on registration failure.
struct DisconnectAndRelease {
    void operator()(ComUnknown* object) const noexcept {
        HRESULT hr = CoDisconnectObject(object, 0);
        if (FAILED(hr)) Wh_Log(L"CardHost: disconnect failed (0x%08X)", (unsigned)hr);
        object->Release();
    }
};
using HostContextPtr = std::unique_ptr<HostContextObj, DisconnectAndRelease>;

static IWidgetHostABI* ConnectHost(HostContextPtr& context) {
    ComUnknown* unk = nullptr;
    HRESULT hr = CoCreateInstance(kClsidHostMgr, nullptr, CLSCTX_LOCAL_SERVER, kIidIUnknown, (void**)&unk);
    if (FAILED(hr) || !unk) {
        Wh_Log(L"CardHost: cannot reach the widget service (0x%08X)", (unsigned)hr);
        return nullptr;
    }
    IWidgetHostABI* host = nullptr;
    hr = unk->QueryInterface(kIidHost, (void**)&host);
    unk->Release();
    if (FAILED(hr) || !host) {
        Wh_Log(L"CardHost: widget host interface not available (0x%08X)", (unsigned)hr);
        return nullptr;
    }
    HostContextPtr ctx(new HostContextObj());
    hr = WindowsCreateString(kHostId, (UINT32)wcslen(kHostId), &ctx->id);
    if (SUCCEEDED(hr)) hr = host->put_HostContext(ctx.get());
    if (FAILED(hr)) {
        Wh_Log(L"CardHost: registering as a widget host failed (0x%08X)", (unsigned)hr);
        host->Release();
        return nullptr;
    }
    context = std::move(ctx);
    Wh_Log(L"CardHost: registered as a widget host");
    return host;
}

// reuse the widget this host already owns, otherwise create it
static IWidgetABI* EnsureWidget(IWidgetHostABI* host, const std::wstring& defId, INT32 size) {
    IWidgetABI* found = nullptr;
    UINT32 n = 0;
    IWidgetABI** ws = nullptr;
    // A transient enumeration failure is not evidence that no instance exists.
    if (FAILED(host->GetWidgets(&n, &ws)) || (n && !ws)) return nullptr;
    bool complete = true;
    if (ws) {
        for (UINT32 i = 0; i < n; i++) {
            if (!ws[i]) { complete = false; continue; }
            HSTRING def = nullptr;
            bool match = false;
            if (SUCCEEDED(ws[i]->get_DefinitionId(&def)) && def) {
                match = LowerW(HStr(def)) == LowerW(defId);
            } else {
                complete = false;
            }
            if (def) WindowsDeleteString(def);
            if (match && !found) found = ws[i];
            else ws[i]->Release();
        }
        CoTaskMemFree(ws);
    }
    if (found) {
        Wh_Log(L"CardHost: reusing the existing widget");
        return found;
    }
    if (!complete) return nullptr;
    HSTRING d = MakeHs(defId.c_str());
    void* op = nullptr;
    HRESULT hr = host->CreateWidgetAsync(d, size, &op);
    WindowsDeleteString(d);
    if (FAILED(hr) || !op) {
        Wh_Log(L"CardHost: CreateWidgetAsync failed (0x%08X)", (unsigned)hr);
        return nullptr;
    }
    hr = AwaitAsync((ComUnknown*)op, 20000);
    IWidgetABI* w = nullptr;
    if (SUCCEEDED(hr)) hr = ((IAsyncOpABI*)op)->GetResults(&w);
    ((ComUnknown*)op)->Release();
    if (FAILED(hr) || !w) {
        Wh_Log(L"CardHost: creating the widget failed (0x%08X)", (unsigned)hr);
        return nullptr;
    }
    Wh_Log(L"CardHost: widget created");
    return w;
}

static bool FetchString(IWidgetABI* w, bool wantTemplate, std::wstring& out) {
    void* op = nullptr;
    HRESULT hr = wantTemplate ? w->GetCardTemplateAsync(&op) : w->GetCardDataAsync(&op);
    if (FAILED(hr) || !op) return false;
    hr = AwaitAsync((ComUnknown*)op, 8000);
    HSTRING hs = nullptr;
    if (SUCCEEDED(hr)) hr = ((IAsyncOpABI*)op)->GetResults(&hs);
    ((ComUnknown*)op)->Release();
    if (FAILED(hr)) return false;
    if (hs && WindowsGetStringLen(hs) > kCardInput) {
        // Carry a bounded sentinel to BuildFrame without copying an oversized HSTRING.
        out.assign(1, L'\0');
    } else {
        out = HStr(hs);
    }
    if (hs) WindowsDeleteString(hs);
    return true;
}

static void NotifyAction(IWidgetABI* w, const std::wstring& verb, const std::wstring& data) {
    HSTRING v = MakeHs(verb.c_str());
    HSTRING d = MakeHs(data.c_str());
    void* op = nullptr;
    HRESULT hr = w->NotifyActionInvokedAsync(v, d, &op);
    WindowsDeleteString(v);
    WindowsDeleteString(d);
    if (SUCCEEDED(hr) && op) {
        AwaitAsync((ComUnknown*)op, 10000);
        ((ComUnknown*)op)->Release();
    } else {
        Wh_Log(L"CardHost: sending the action failed (0x%08X)", (unsigned)hr);
    }
}

static IRandomAccessStream CopyStream(IRandomAccessStreamWithContentType const& src, bool& svg) {
    uint32_t size = (uint32_t)src.Size();
    DataReader rd(src.GetInputStreamAt(0));
    rd.LoadAsync(size).get();
    std::vector<uint8_t> bytes(size);
    rd.ReadBytes(bytes);
    std::string prefix(bytes.begin(), bytes.begin() + std::min<size_t>(size, 1024));
    svg = src.ContentType() == L"image/svg+xml" || prefix.find("<svg") != std::string::npos;
    InMemoryRandomAccessStream mem;
    DataWriter w(mem);
    w.WriteBytes(bytes);
    w.StoreAsync().get();
    w.DetachStream();
    mem.Seek(0);
    return mem;
}

// the title, provider icon and "customizable" flag the Widgets Board shows around the card
static void LoadMeta(bool light, const std::wstring& defId, std::wstring& title, IRandomAccessStream& icon, bool& svg, bool& customizable, INT32& sizeMask) {
    ComUnknown* unk = nullptr;
    if (FAILED(CoCreateInstance(kClsidCatalog, nullptr, CLSCTX_LOCAL_SERVER, kIidIUnknown, (void**)&unk)) || !unk) return;
    IWidgetCatalogABI* cat = nullptr;
    if (SUCCEEDED(unk->QueryInterface(kClsidCatalog, (void**)&cat)) && cat) {
        HSTRING id = MakeHs(defId.c_str());
        IWidgetDefinitionABI* d = nullptr;
        if (SUCCEEDED(cat->GetWidgetDefinition(id, &d)) && d) {
            HSTRING t = nullptr;
            if (SUCCEEDED(d->get_DisplayTitle(&t)) && t) {
                title = HStr(t);
                WindowsDeleteString(t);
            }
            UINT32 cn = 0;
            IWidgetCapabilityABI** caps = nullptr;
            if (SUCCEEDED(d->GetWidgetCapabilities(&cn, &caps)) && caps) {
                for (UINT32 k = 0; k < cn; k++) {
                    INT32 sz = -1;
                    if (caps[k] && SUCCEEDED(caps[k]->get_Size(&sz)) && sz >= 0 && sz <= 2) sizeMask |= (1 << sz);
                    if (caps[k]) caps[k]->Release();
                }
                CoTaskMemFree(caps);
            }
            IWidgetDefinition2ABI* d2 = nullptr;
            if (SUCCEEDED(d->QueryInterface(kIidWidgetDefinition2, (void**)&d2)) && d2) {
                unsigned char c = 0;
                if (SUCCEEDED(d2->get_IsCustomizable(&c))) customizable = c != 0;
                d2->Release();
            }
            void* raw = nullptr;
            IWidgetThemeResourcesABI* resources = nullptr;
            if (SUCCEEDED(d->GetThemeResource(light ? 1 : 0, &resources)) && resources) {
                resources->get_Icon(&raw);
                resources->Release();
            }
            if (!raw) {
                IWidgetProviderDefinitionABI* provider = nullptr;
                if (SUCCEEDED(d->get_ProviderDefinition(&provider)) && provider) {
                    provider->get_Icon(&raw);
                    provider->Release();
                }
            }
            if (raw) {
                try {
                    winrt::Windows::Foundation::IUnknown u{raw, winrt::take_ownership_from_abi};
                    icon = CopyStream(u.as<IRandomAccessStreamReference>().OpenReadAsync().get(), svg);
                } catch (winrt::hresult_error const&) {}
            }
            d->Release();
        }
        WindowsDeleteString(id);
        cat->Release();
    }
    unk->Release();
}

// the pencil button: asks the widget's provider to open its own settings window
static bool NotifyCustomization(IWidgetABI* w) {
    IWidget2ABI* w2 = nullptr;
    if (FAILED(w->QueryInterface(kIidWidget2, (void**)&w2)) || !w2) {
        Wh_Log(L"CardHost: this widget does not support customization");
        return false;
    }
    void* op = nullptr;
    HRESULT hr = w2->NotifyCustomizationRequestedAsync(&op);
    if (SUCCEEDED(hr) && op) {
        hr = AwaitAsync((ComUnknown*)op, 10000);
        ((ComUnknown*)op)->Release();
    } else {
        Wh_Log(L"CardHost: customization request failed (0x%08X)", (unsigned)hr);
    }
    w2->Release();
    return SUCCEEDED(hr) && op;
}

// tells the widget which size it is shown at, so its provider sends the matching layout
static void SetWidgetSize(IWidgetABI* w, INT32 size) {
    void* op = nullptr;
    HRESULT hr = w->SetSizeAsync(size, &op);
    if (SUCCEEDED(hr) && op) {
        AwaitAsync((ComUnknown*)op, 10000);
        ((ComUnknown*)op)->Release();
        Wh_Log(L"CardHost: widget size set to %d (0 small, 1 medium, 2 large)", (int)size);
    } else {
        Wh_Log(L"CardHost: setting the widget size failed (0x%08X)", (unsigned)hr);
    }
}

// the requested size, or the nearest size the widget supports
static int PickSize(int want, INT32 mask) {
    if (mask == 0 || (mask & (1 << want))) return want;
    for (int s = want - 1; s >= 0; s--) {
        if (mask & (1 << s)) return s;
    }
    for (int s = want + 1; s <= 2; s++) {
        if (mask & (1 << s)) return s;
    }
    return want;
}

// ---- drawing: Microsoft's native Adaptive Cards renderer (AdaptiveCards.Rendering.Uwp) ----
// The mod loads Microsoft's two DLLs, creates the renderer on the Start menu's UI thread, hands it the finished
// card (template already expanded) and puts the XAML control it returns into the tile. Button clicks come back
// through the renderer's Action event and are forwarded to the widget. Nothing in the card is drawn by this mod.

static const GUID kIidActionHandler = {0x1898AA11, 0xF3A4, 0x5963, {0xB2, 0x72, 0x47, 0x12, 0x3F, 0x69, 0x66, 0xBE}};
static const GUID kIidAgile = {0x94EA2B94, 0xE9CC, 0x49E0, {0xC0, 0xFF, 0xEE, 0x64, 0xCA, 0x8F, 0x5B, 0x90}};
static const GUID kIidCardRenderer = {0xB886401F, 0x4B55, 0x5857, {0xB8, 0xD1, 0x90, 0xAB, 0xC1, 0x8D, 0xE6, 0xEE}};
static const GUID kIidHostConfigStatics = {0x05D079FC, 0x3C89, 0x58EA, {0xB5, 0x41, 0xA2, 0xD7, 0xD4, 0x83, 0x18, 0xDA}};
static const GUID kIidActionEventArgs = {0xB4F7436D, 0x1D0A, 0x55AE, {0x80, 0xFF, 0x6C, 0x70, 0x62, 0x00, 0xAF, 0x2A}};
static const GUID kIidExecuteAction = {0x16FF2257, 0xD886, 0x58AD, {0xAD, 0xAE, 0xDE, 0xFC, 0xFE, 0x30, 0x02, 0x84}};
static const GUID kIidSubmitAction = {0x54F42ECB, 0xF10C, 0x5AA2, {0xBD, 0x78, 0x9D, 0x6A, 0xBA, 0x2D, 0x73, 0x6F}};
static const GUID kIidOpenUrlAction = {0xB47A990B, 0x7EA6, 0x54DB, {0x80, 0x96, 0x61, 0x13, 0x4E, 0x92, 0xF4, 0x12}};

static std::wstring g_libFolder;
static int g_sizeOverride = -1;            // -1 = follow the tile, otherwise from the settings

// ---- hand-written ABI (order = metadata order in the two .winmd files) ----
struct IActivationFactoryABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE ActivateInstance(ComInspectable** instance) = 0;
};
typedef HRESULT(WINAPI* PFN_GetFactory)(HSTRING, IActivationFactoryABI**);

struct IAdaptiveCardRendererABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_ResourceResolvers(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_HostConfig(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_HostConfig(void* v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_OverrideStyles(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_OverrideStyles(void* v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_FeatureRegistration(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_FeatureRegistration(void* v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_OverflowMaxActions(unsigned char* v) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_OverflowMaxActions(unsigned char v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_OverflowButtonText(HSTRING* v) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_OverflowButtonText(HSTRING v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_OverflowButtonAccessibilityText(HSTRING* v) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_OverflowButtonAccessibilityText(HSTRING v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AddSelectActionMargin(unsigned char* v) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_AddSelectActionMargin(unsigned char v) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetFixedDimensions(UINT32 width, UINT32 height) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetFixedDimensions() = 0;
    virtual HRESULT STDMETHODCALLTYPE RenderAdaptiveCard(void* card, void** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE RenderAdaptiveCardFromJsonString(HSTRING json, void** result) = 0;
};
struct IAdaptiveHostConfigStaticsABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE FromJsonString(HSTRING json, void** result) = 0;
};
struct IAdaptiveHostConfigParseResultABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_HostConfig(void** v) = 0;
};
struct IVectorABI : ComInspectable {   // IVector<T>: GetAt, get_Size
    virtual HRESULT STDMETHODCALLTYPE GetAt(UINT32 index, void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Size(UINT32* v) = 0;
};
struct IRenderedAdaptiveCardABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_OriginatingCard(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_OriginatingHostConfig(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_FrameworkElement(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_UserInputs(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Errors(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Warnings(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_Action(void* handler, INT64* token) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_Action(INT64 token) = 0;
};
struct IAdaptiveActionEventArgsABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Action(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Inputs(void** v) = 0;
};
struct IAdaptiveActionElementABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_ActionType(INT32* v) = 0;   // 2 Submit, 3 OpenUrl, 5 Execute
};
struct IAdaptiveExecuteActionABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_DataJson(void** v) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_DataJson(void* v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AssociatedInputs(INT32* v) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_AssociatedInputs(INT32 v) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Verb(HSTRING* v) = 0;
};
struct IAdaptiveSubmitActionABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_DataJson(void** v) = 0;
};
struct IAdaptiveOpenUrlActionABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Url(void** v) = 0;
};
struct IAdaptiveInputsABI : ComInspectable {
    virtual HRESULT STDMETHODCALLTYPE AsJson(void** v) = 0;
};

// ---- tiles: every card tile in the grid has its own widget, worker thread and card ----

struct ActionHandler;
struct CardFrame;

struct Tile : std::enable_shared_from_this<Tile> {
    std::atomic<bool> redraw{true}, active{false}, retryOnOpen{false}, retired{false};
    std::wstring key;                      // widget id, or a name such as "Phone Link" or "Witals|CPU"
    // worker side
    HANDLE thread = nullptr;
    HANDLE actionEvent = nullptr;
    std::mutex qLock;
    std::vector<PendingAction> queue;
    std::atomic<int> sizeWanted{0};        // 0 small, 1 medium, 2 large: follows the tile's height in cells
    // UI side (UI thread only)
    TextBlock title{nullptr}, status{nullptr};
    Image icon{nullptr};
    Button edit{nullptr};
    Border host{nullptr};
    DWORD owner = 0;
    bool wired = false;
    std::atomic<bool> editing{false};
    bool awaitingEditor = false;
    std::wstring normalCard, normalTemplate, dismissedTemplate, currentTemplate;
    PendingAction cancelAction;
    int applied = -1;
    bool cardLight = false;
    std::wstring shownCard;
    std::shared_ptr<CardFrame> latest;     // newest frame that arrived before the tile was on screen
    IRenderedAdaptiveCardABI* rendered = nullptr;
    INT64 actionToken = 0;
    ActionHandler* handler = nullptr;
};

static std::mutex g_tilesLock;
[[clang::no_destroy]] static std::vector<std::shared_ptr<Tile>> g_tiles;

static void PostAction(Tile& t, const std::wstring& verb, const std::wstring& data) {
    {
        std::lock_guard<std::mutex> l(t.qLock);
        t.queue.push_back(PendingAction{verb, data});
    }
    if (t.actionEvent) SetEvent(t.actionEvent);
}

// ---- clicks coming back from the renderer (UI thread) ----

static std::wstring MergePayload(IJsonValue const& dv, JsonObject const& inputs) {
    bool hasInputs = inputs && inputs.Size() > 0;
    if (dv && dv.ValueType() == JsonValueType::Object) {
        JsonObject o = JsonObject::Parse(dv.GetObject().Stringify());   // copy, never edit the card
        if (hasInputs) {
            for (auto const& kv : inputs) o.SetNamedValue(kv.Key(), kv.Value());
        }
        return std::wstring(o.Stringify().c_str());
    }
    if (hasInputs) return std::wstring(inputs.Stringify().c_str());
    if (dv && dv.ValueType() != JsonValueType::Null) return std::wstring(dv.Stringify().c_str());   // e.g. a plain id
    return L"";
}

static IJsonValue JsonFromAbi(void* raw) {
    if (!raw) return nullptr;
    winrt::Windows::Foundation::IUnknown u{raw, winrt::take_ownership_from_abi};
    return u.as<IJsonValue>();
}

static void HandleAction(void* argsRaw, Tile* tile) {
    try {
        com_ptr<IAdaptiveActionEventArgsABI> ea;
        if (FAILED(((ComUnknown*)argsRaw)->QueryInterface(kIidActionEventArgs, ea.put_void())) || !ea) return;
        com_ptr<IAdaptiveActionElementABI> act;
        com_ptr<IAdaptiveInputsABI> ai;
        ea->get_Action(act.put_void());
        ea->get_Inputs(ai.put_void());

        JsonObject inputs{nullptr};
        if (ai) {
            void* jraw = nullptr;
            if (SUCCEEDED(ai->AsJson(&jraw)) && jraw) {
                winrt::Windows::Foundation::IUnknown u{jraw, winrt::take_ownership_from_abi};
                inputs = u.as<JsonObject>();
            }
        }

        if (act) {
            INT32 type = 0;
            act->get_ActionType(&type);
            if (type == 5) {   // Action.Execute
                com_ptr<IAdaptiveExecuteActionABI> ex;
                if (SUCCEEDED(act->QueryInterface(kIidExecuteAction, ex.put_void())) && ex) {
                    void* draw = nullptr;
                    ex->get_DataJson(&draw);
                    auto payload = JsonFromAbi(draw);
                    HSTRING rawVerb = nullptr;
                    ex->get_Verb(&rawVerb);
                    hstring verb{rawVerb,winrt::take_ownership_from_abi};
                    PostAction(*tile, std::wstring(verb), MergePayload(payload, inputs));
                }
            } else if (type == 2) {   // Action.Submit
                com_ptr<IAdaptiveSubmitActionABI> sb;
                if (SUCCEEDED(act->QueryInterface(kIidSubmitAction, sb.put_void())) && sb) {
                    void* draw = nullptr;
                    sb->get_DataJson(&draw);
                    PostAction(*tile, L"", MergePayload(JsonFromAbi(draw), inputs));
                }
            } else if (type == 3) {   // Action.OpenUrl
                com_ptr<IAdaptiveOpenUrlActionABI> ou;
                if (SUCCEEDED(act->QueryInterface(kIidOpenUrlAction, ou.put_void())) && ou) {
                    void* uraw = nullptr;
                    if (SUCCEEDED(ou->get_Url(&uraw)) && uraw) {
                        winrt::Windows::Foundation::IUnknown u{uraw, winrt::take_ownership_from_abi};
                        auto uri = u.as<winrt::Windows::Foundation::Uri>();
                        const auto scheme = uri.SchemeName();
                        if (_wcsicmp(scheme.c_str(), L"https") == 0 ||
                            _wcsicmp(scheme.c_str(), L"http") == 0) {
                            auto destination = uri.AbsoluteUri();
                            ShellExecuteW(nullptr, L"open", destination.c_str(),
                                          nullptr, nullptr, SW_SHOWNORMAL);
                        } else {
                            Wh_Log(L"CardHost: Blocked non-web Action.OpenUrl scheme: %s",
                                   scheme.c_str());
                        }
                    }
                }
            }
        }
    } catch (...) {
    }
}

struct IActionHandlerABI : ComUnknown {   // TypedEventHandler<RenderedAdaptiveCard, AdaptiveActionEventArgs>
    virtual HRESULT STDMETHODCALLTYPE Invoke(void* sender, void* args) = 0;
};
struct ActionHandler final : IActionHandlerABI {
    volatile LONG ref = 1;
    std::weak_ptr<Tile> tile;
    explicit ActionHandler(const std::shared_ptr<Tile>& t) : tile(t) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        if (IsEqualGUID(riid, kIidIUnknown) || IsEqualGUID(riid, kIidActionHandler) || IsEqualGUID(riid, kIidAgile)) {
            *ppv = static_cast<IActionHandlerABI*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() { return (ULONG)InterlockedIncrement(&ref); }
    ULONG STDMETHODCALLTYPE Release() {
        ULONG r = (ULONG)InterlockedDecrement(&ref);
        if (r == 0) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE Invoke(void*, void* args) {
        if (auto owner=tile.lock(); owner && !owner->retired) HandleAction(args, owner.get());
        return S_OK;
    }
};

// ---- loading and creating the renderer (UI thread only) ----

static HMODULE g_hObjectModel = nullptr, g_hRendering = nullptr;
static IAdaptiveCardRendererABI* g_renderer = nullptr;
static DWORD rendererOwner = 0;
static std::wstring g_rendererError;   // non-empty = setup failed; shown in the tile

static std::wstring HexW(HRESULT hr) {
    wchar_t b[16];
    swprintf_s(b, L"0x%08X", (unsigned)hr);
    return b;
}

static bool SystemUsesLightTheme() {
    DWORD v = 0, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS) {
        return v != 0;
    }
    return false;
}


// colors are #AARRGGBB (Adaptive Cards convention); light/dark follows the system setting
static std::wstring HostConfigJson(bool light) {
    std::wstring fg = light ? L"#FF1B1B1B" : L"#FFFFFFFF";
    std::wstring sub = light ? L"#99000000" : L"#C8FFFFFF";
    std::wstring emph = light ? L"#14000000" : L"#1AFFFFFF";
    using namespace winrt::Windows::UI::ViewManagement;
    auto accentColor = UISettings().GetColorValue(light ? UIColorType::AccentDark1 : UIColorType::AccentLight1);
    wchar_t accent[10];
    swprintf_s(accent, L"#FF%02X%02X%02X", accentColor.R, accentColor.G, accentColor.B);
    auto set = [&](const wchar_t* style, const std::wstring& bg) {
        return std::wstring(L"\"") + style + L"\":{\"backgroundColor\":\"" + bg + L"\",\"foregroundColors\":{"
               L"\"default\":{\"default\":\"" + fg + L"\",\"subtle\":\"" + sub + L"\"},"
               L"\"dark\":{\"default\":\"#FF000000\",\"subtle\":\"#99000000\"},"
               L"\"light\":{\"default\":\"#FFFFFFFF\",\"subtle\":\"#CCFFFFFF\"},"
               L"\"accent\":{\"default\":\"" + std::wstring(accent) + L"\",\"subtle\":\"" + accent + L"\"},"
               L"\"good\":{\"default\":\"#FF6CCB5F\",\"subtle\":\"#FF6CCB5F\"},"
               L"\"warning\":{\"default\":\"#FFFCE100\",\"subtle\":\"#FFFCE100\"},"
               L"\"attention\":{\"default\":\"#FFFF99A4\",\"subtle\":\"#FFFF99A4\"}}}";
    };
    std::wstring j = L"{\"supportsInteractivity\":true,\"fontFamily\":\"Segoe UI Variable, Segoe UI\","
                     L"\"fontSizes\":{\"small\":12,\"default\":14,\"medium\":17,\"large\":21,\"extraLarge\":26},"
                     L"\"spacing\":{\"small\":4,\"default\":8,\"medium\":16,\"large\":24,\"extraLarge\":32,\"padding\":12},"
                     L"\"separator\":{\"lineThickness\":1,\"lineColor\":\"" + std::wstring(light ? L"#33000000" : L"#33FFFFFF") + L"\"},"
                     L"\"imageSizes\":{\"small\":32,\"medium\":52,\"large\":100},"
                     L"\"actions\":{\"maxActions\":5,\"spacing\":\"default\",\"buttonSpacing\":8,\"actionsOrientation\":\"horizontal\","
                     L"\"actionAlignment\":\"left\",\"showCard\":{\"actionMode\":\"inline\",\"inlineTopMargin\":8}},"
                     L"\"containerStyles\":{" + set(L"default", L"#00000000") + L"," + set(L"emphasis", emph) + L"," +
                     set(L"good", L"#336CCB5F") + L"," + set(L"attention", L"#33FF99A4") + L"," +
                     set(L"warning", L"#33FCE100") + L"," + set(L"accent", L"#334CC2FF") + L"}}";
    return j;
}

// Only the two pinned x64 binaries in the administrator-managed installation
// are accepted. Do not search ProgramData, user settings or the working directory.
static bool TrustedPrincipal(PSID sid) {
    if (!sid || !IsValidSid(sid)) return false;
    if (IsWellKnownSid(sid, WinLocalSystemSid) ||
        IsWellKnownSid(sid, WinBuiltinAdministratorsSid)) return true;
    PSID installer = nullptr;
    if (!ConvertStringSidToSidW(
            L"S-1-5-80-956008885-3418522649-1831038044-1853292631-2271478464",
            &installer)) return false;
    bool equal = EqualSid(sid, installer);
    LocalFree(installer);
    return equal;
}

static bool TrustedAcl(HANDLE file) {
    PSID owner = nullptr;
    PACL acl = nullptr;
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (GetSecurityInfo(file, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
                        &owner, nullptr, &acl, nullptr, &descriptor) != ERROR_SUCCESS) return false;
    bool ok = TrustedPrincipal(owner) && acl && IsValidAcl(acl);
    for (DWORD i = 0; ok && i < acl->AceCount; ++i) {
        void* raw = nullptr;
        if (!GetAce(acl, i, &raw)) { ok = false; break; }
        auto header = static_cast<ACE_HEADER*>(raw);
        if ((header->AceFlags & INHERIT_ONLY_ACE) || header->AceType == ACCESS_DENIED_ACE_TYPE) continue;
        if (header->AceType != ACCESS_ALLOWED_ACE_TYPE) { ok = false; break; }
        auto ace = static_cast<ACCESS_ALLOWED_ACE*>(raw);
        constexpr DWORD readOnly = FILE_GENERIC_READ | FILE_GENERIC_EXECUTE | GENERIC_READ | GENERIC_EXECUTE;
        if ((ace->Mask & ~readOnly) && !TrustedPrincipal(&ace->SidStart)) ok = false;
    }
    LocalFree(descriptor);
    return ok;
}

static winrt::handle OpenProtected(const std::wstring& path, bool directory) {
    HANDLE raw = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                             FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (raw == INVALID_HANDLE_VALUE) return {};
    winrt::handle file{raw};
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(raw, &info) ||
        (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
        bool(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != directory ||
        (!directory && info.nNumberOfLinks != 1) || !TrustedAcl(raw)) return {};
    return file;
}

static bool MatchesLibrary(HANDLE file, const char* expected) {
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 || size.QuadPart > 8 * 1024 * 1024)
        return false;
    std::vector<BYTE> bytes(static_cast<size_t>(size.QuadPart));
    DWORD count = 0;
    if (!ReadFile(file, bytes.data(), static_cast<DWORD>(bytes.size()), &count, nullptr) ||
        count != bytes.size()) return false;
    BCRYPT_ALG_HANDLE alg = nullptr;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0) return false;
    BYTE digest[32]{};
    auto status = BCryptHash(alg, nullptr, 0, bytes.data(), count, digest, sizeof(digest));
    BCryptCloseAlgorithmProvider(alg, 0);
    if (status < 0) return false;
    constexpr char hex[] = "0123456789ABCDEF";
    for (BYTE b : digest) {
        if (*expected++ != hex[b >> 4] || *expected++ != hex[b & 15]) return false;
    }
    return *expected == '\0';
}

static bool InitializeRenderer() {
    if (g_renderer) return true;
    if (!g_rendererError.empty()) return false;   // already failed once: do not retry on every update

    auto fail = [](const std::wstring& msg) {
        g_rendererError = msg;
        Wh_Log(L"CardHost: %s", msg.c_str());
        return false;
    };

    // Keep the directory and both files open without delete/write sharing through loading.
    if (g_libFolder.empty()) return fail(L"Cannot locate Program Files.");
    auto folder = OpenProtected(g_libFolder, true);
    if (!folder) return fail(L"Install the protected Adaptive Cards libraries. See Details.");
    auto om = g_libFolder + L"\\AdaptiveCards.ObjectModel.Uwp.dll";
    auto rd = g_libFolder + L"\\AdaptiveCards.Rendering.Uwp.dll";
    auto model = OpenProtected(om, false);
    auto renderer = OpenProtected(rd, false);
    if (!model || !renderer ||
        !MatchesLibrary(model.get(), "EA6BCDA30FD38ED2CC0D99FEE96E88CD468FDC53800BE0B6E63100F361951DBE") ||
        !MatchesLibrary(renderer.get(), "BEEFE86EB94DEBEBF0DFC216C27AD8BEE48A1DDC10CB50CC204707EDDF802C45"))
        return fail(L"Adaptive Cards security check failed. Reinstall using Details.");
    if (!g_hObjectModel) g_hObjectModel = LoadLibraryExW(om.c_str(), nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_hObjectModel) return fail(L"Cannot load ObjectModel (error " + std::to_wstring(GetLastError()) + L")");
    if (!g_hRendering) g_hRendering = LoadLibraryExW(rd.c_str(), nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_hRendering) return fail(L"Cannot load Rendering (error " + std::to_wstring(GetLastError()) + L")");

    auto getFactory = (PFN_GetFactory)GetProcAddress(g_hRendering, "DllGetActivationFactory");
    if (!getFactory) return fail(L"the Rendering dll has no activation entry point");

    HSTRING cls = MakeHs(L"AdaptiveCards.Rendering.Uwp.AdaptiveCardRenderer");
    IActivationFactoryABI* af = nullptr;
    HRESULT hr = getFactory(cls, &af);
    WindowsDeleteString(cls);
    if (FAILED(hr) || !af) return fail(L"no factory for the card renderer (" + HexW(hr) + L")");
    ComInspectable* inst = nullptr;
    hr = af->ActivateInstance(&inst);
    af->Release();
    if (FAILED(hr) || !inst) {
        return fail(L"cannot create the card renderer (" + HexW(hr) +
                    L"); 0x8001010E would mean it was created off the UI thread");
    }
    hr = inst->QueryInterface(kIidCardRenderer, (void**)&g_renderer);
    inst->Release();
    if (FAILED(hr) || !g_renderer) return fail(L"the card renderer does not expose the expected interface");

    rendererOwner=GetCurrentThreadId();
    Wh_Log(L"CardHost: card renderer ready (%s)", g_libFolder.c_str());
    return true;
}

static bool EnsureRenderer(bool light) {
    static std::optional<bool> configuredLight;
    if (!InitializeRenderer()) return false;
    if (configuredLight == light) return true;

    auto getFactory = (PFN_GetFactory)GetProcAddress(g_hRendering, "DllGetActivationFactory");
    HRESULT hr;
    HSTRING hcls = MakeHs(L"AdaptiveCards.Rendering.Uwp.AdaptiveHostConfig");
    IActivationFactoryABI* haf = nullptr;
    hr = getFactory(hcls, &haf);
    WindowsDeleteString(hcls);
    if (SUCCEEDED(hr) && haf) {
        IAdaptiveHostConfigStaticsABI* st = nullptr;
        if (SUCCEEDED(haf->QueryInterface(kIidHostConfigStatics, (void**)&st)) && st) {
            std::wstring cfg = HostConfigJson(light);
            HSTRING hs = MakeHs(cfg.c_str());
            void* resRaw = nullptr;
            if (SUCCEEDED(st->FromJsonString(hs, &resRaw)) && resRaw) {
                IAdaptiveHostConfigParseResultABI* res = (IAdaptiveHostConfigParseResultABI*)resRaw;
                void* hcRaw = nullptr;
                if (SUCCEEDED(res->get_HostConfig(&hcRaw)) && hcRaw) {
                    if (SUCCEEDED(g_renderer->put_HostConfig(hcRaw))) configuredLight = light;
                    ((ComUnknown*)hcRaw)->Release();
                }
                res->Release();
            }
            WindowsDeleteString(hs);
            st->Release();
        }
        haf->Release();
    }
    return true;
}

static void LogCardIssues(IRenderedAdaptiveCardABI* rc) {
    void* eraw = nullptr;
    if (SUCCEEDED(rc->get_Errors(&eraw)) && eraw) {
        IVectorABI* v = (IVectorABI*)eraw;
        UINT32 n = 0;
        v->get_Size(&n);
        if (n > 0) Wh_Log(L"CardHost: the renderer reported %u card error(s)", (unsigned)n);
        v->Release();
    }
    void* wraw = nullptr;
    if (SUCCEEDED(rc->get_Warnings(&wraw)) && wraw) {
        IVectorABI* v = (IVectorABI*)wraw;
        UINT32 n = 0;
        v->get_Size(&n);
        if (n > 0) Wh_Log(L"CardHost: the renderer reported %u card warning(s)", (unsigned)n);
        v->Release();
    }
}

static void RoundCardElements(DependencyObject const& node) {
    auto round = [](auto const& element) {
        auto background = element.Background();
        auto solid = background.template try_as<SolidColorBrush>();
        auto radius = element.CornerRadius();
        if (background && (!solid || solid.Color().A) &&
            !radius.TopLeft && !radius.TopRight && !radius.BottomLeft && !radius.BottomRight)
            element.CornerRadius({4,4,4,4});
    };
    if (auto border = node.try_as<Border>()) round(border);
    else if (auto grid = node.try_as<Grid>()) round(grid);
    else if (auto stack = node.try_as<StackPanel>()) round(stack);
    else if (auto control = node.try_as<Control>()) round(control);
    else if (auto rectangle = node.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>()) {
        if (!rectangle.RadiusX() && !rectangle.RadiusY()) {
            rectangle.RadiusX(4); rectangle.RadiusY(4);
        }
    } else if (auto element = node.try_as<FrameworkElement>()) {
        auto panel = element.try_as<Panel>();
        if (element.try_as<Image>() || (panel && panel.Background())) {
            auto visual = Hosting::ElementCompositionPreview::GetElementVisual(element);
            if (!visual.Clip()) {
                auto geometry = visual.Compositor().CreateRoundedRectangleGeometry();
                geometry.CornerRadius({4,4});
                geometry.Size({static_cast<float>(element.ActualWidth()), static_cast<float>(element.ActualHeight())});
                WIDGET_EVENT(element, SizeChanged)([geometry](auto&&, SizeChangedEventArgs const& args) {
                    auto size = args.NewSize();
                    geometry.Size({size.Width, size.Height});
                });
                visual.Clip(visual.Compositor().CreateGeometricClip(geometry));
            }
        }
    }
    for (int i = 0, count = VisualTreeHelper::GetChildrenCount(node); i < count; ++i)
        RoundCardElements(VisualTreeHelper::GetChild(node, i));
}

// replaces the tile's card with a freshly rendered one
static bool RenderInto(Tile& t, const std::wstring& json) {
    if (json == t.shownCard) return true;   // nothing changed

    UINT32 w = (UINT32)t.host.ActualWidth(), h = (UINT32)t.host.ActualHeight();
    if (t.editing) g_renderer->ResetFixedDimensions();
    else if (w > 0 && h > 0) g_renderer->SetFixedDimensions(w, h);   // lets "height: stretch" know how much room there is

    HSTRING hs = MakeHs(json.c_str());
    void* rraw = nullptr;
    HRESULT hr = g_renderer->RenderAdaptiveCardFromJsonString(hs, &rraw);
    WindowsDeleteString(hs);
    if (FAILED(hr) || !rraw) {
        Wh_Log(L"CardHost: rendering the card failed (0x%08X)", (unsigned)hr);
        return false;
    }
    com_ptr<IRenderedAdaptiveCardABI> card;
    card.attach(static_cast<IRenderedAdaptiveCardABI*>(rraw));
    auto rc = card.get();
    LogCardIssues(rc);

    void* feRaw = nullptr;
    if (FAILED(rc->get_FrameworkElement(&feRaw)) || !feRaw) {
        Wh_Log(L"CardHost: the renderer returned no control");
        return false;
    }
    winrt::Windows::Foundation::IUnknown u{feRaw, winrt::take_ownership_from_abi};
    FrameworkElement fe = u.as<FrameworkElement>();
    WIDGET_EVENT(fe, Loaded)([](auto const& sender, auto&&) { RoundCardElements(sender.template as<DependencyObject>()); });
    if (t.editing) {
        ScrollViewer scroll;
        // The Adaptive Cards panel hides overflowing controls during layout.
        // Give the editor a board-sized canvas inside the tile-sized viewport.
        fe.MinHeight(std::max(464.0, static_cast<double>(h)));
        scroll.VerticalScrollBarVisibility(ScrollBarVisibility::Visible);
        scroll.HorizontalScrollMode(ScrollMode::Disabled);
        scroll.VerticalScrollMode(ScrollMode::Enabled);
        scroll.HorizontalScrollBarVisibility(ScrollBarVisibility::Disabled);
        scroll.Content(fe);
        t.host.Child(scroll);
    } else {
        t.host.Child(fe);
    }

    INT64 token = 0;
    rc->add_Action(static_cast<IActionHandlerABI*>(t.handler), &token);
    if (t.rendered) {   // release the previous card
        t.rendered->remove_Action(t.actionToken);
        t.rendered->Release();
    }
    t.rendered = card.detach();
    t.actionToken = token;
    t.shownCard = json;
    return true;
}

// ---- the widget catalog: everything the Windows widget service offers on this PC ----

struct WidgetInfo {
    std::wstring id, title, provider;
    INT32 sizeMask = 0;          // bit 0 small, bit 1 medium, bit 2 large
    bool customizable = false;
    INT32 type = 0;              // 0 native card, 1 web based
};
static std::mutex g_catLock;
static std::vector<WidgetInfo> g_catalog;
static std::atomic<bool> g_catalogReady{false};

// copy of the catalog (for a future "add a widget" picker)
static std::vector<WidgetInfo> Catalog() {
    std::lock_guard<std::mutex> l(g_catLock);
    return g_catalog;
}

static std::wstring SizesText(INT32 mask) {
    std::wstring s;
    if (mask & 1) s += L"S";
    if (mask & 2) s += L"M";
    if (mask & 4) s += L"L";
    return s;
}

static void ReadDefinition(IWidgetDefinitionABI* d, WidgetInfo& w) {
    HSTRING h = nullptr;
    if (SUCCEEDED(d->get_Id(&h)) && h) {
        w.id = HStr(h);
        WindowsDeleteString(h);
    }
    h = nullptr;
    if (SUCCEEDED(d->get_DisplayTitle(&h)) && h) {
        w.title = HStr(h);
        WindowsDeleteString(h);
    }
    IWidgetProviderDefinitionABI* pd = nullptr;
    if (SUCCEEDED(d->get_ProviderDefinition(&pd)) && pd) {
        h = nullptr;
        if (SUCCEEDED(pd->get_DisplayName(&h)) && h) {
            w.provider = HStr(h);
            WindowsDeleteString(h);
        }
        pd->Release();
    }
    UINT32 cn = 0;
    IWidgetCapabilityABI** caps = nullptr;
    if (SUCCEEDED(d->GetWidgetCapabilities(&cn, &caps)) && caps) {
        for (UINT32 k = 0; k < cn; k++) {
            INT32 sz = -1;
            if (caps[k] && SUCCEEDED(caps[k]->get_Size(&sz)) && sz >= 0 && sz <= 2) w.sizeMask |= (1 << sz);
            if (caps[k]) caps[k]->Release();
        }
        CoTaskMemFree(caps);
    }
    IWidgetDefinition2ABI* d2 = nullptr;
    if (SUCCEEDED(d->QueryInterface(kIidWidgetDefinition2, (void**)&d2)) && d2) {
        unsigned char c = 0;
        if (SUCCEEDED(d2->get_IsCustomizable(&c))) w.customizable = c != 0;
        INT32 ty = 0;
        if (SUCCEEDED(d2->get_Type(&ty))) w.type = ty;
        d2->Release();
    }
}

static std::vector<WidgetInfo> ReadCatalog() {
    std::vector<WidgetInfo> list;
    ComUnknown* unk = nullptr;
    if (FAILED(CoCreateInstance(kClsidCatalog, nullptr, CLSCTX_LOCAL_SERVER, kIidIUnknown, (void**)&unk)) || !unk) return list;
    IWidgetCatalogABI* cat = nullptr;
    if (SUCCEEDED(unk->QueryInterface(kClsidCatalog, (void**)&cat)) && cat) {
        UINT32 n = 0;
        void** items = nullptr;
        if (SUCCEEDED(cat->GetWidgetDefinitions(&n, &items)) && items) {
            for (UINT32 i = 0; i < n; i++) {
                IWidgetDefinitionABI* d = (IWidgetDefinitionABI*)items[i];
                if (!d) continue;
                WidgetInfo w;
                ReadDefinition(d, w);
                if (!w.id.empty()) list.push_back(w);
                d->Release();
            }
            CoTaskMemFree(items);
        }
        cat->Release();
    }
    unk->Release();
    return list;
}

static std::wstring TrimKey(std::wstring s) {
    size_t b = 0, e = s.size();
    while (b < e && iswspace(s[b])) b++;
    while (e > b && iswspace(s[e - 1])) e--;
    return s.substr(b, e - b);
}

// a tile's key can be a widget id, a title ("Phone Link") or "Provider|Title" ("Witals|CPU")
static bool ResolveWidget(const std::wstring& keyIn, WidgetInfo& out) {
    std::wstring key = LowerW(TrimKey(WidgetTypeId(keyIn)));
    std::lock_guard<std::mutex> l(g_catLock);
    for (auto const& w : g_catalog) {
        if (LowerW(w.id) == key) { out = w; return true; }
    }
    size_t bar = key.find(L'|');
    if (bar != std::wstring::npos) {
        std::wstring p = TrimKey(key.substr(0, bar)), ti = TrimKey(key.substr(bar + 1));
        for (auto const& w : g_catalog) {
            if (LowerW(w.provider) == p && LowerW(w.title) == ti) { out = w; return true; }
        }
        return false;
    }
    for (auto const& w : g_catalog) {
        if (LowerW(w.title) == key) { out = w; return true; }
    }
    return false;
}

static void LogCatalog(std::vector<WidgetInfo> const& list) {
    Wh_Log(L"CardHost: the widget service offers %u widgets. Use any of these as a tile key:", (unsigned)list.size());
    for (auto const& w : list) {
        Wh_Log(L"CardHost:   \"%s|%s\"  sizes %s%s%s  id %s", w.provider.c_str(), w.title.c_str(), SizesText(w.sizeMask).c_str(),
               w.customizable ? L"  (has settings)" : L"", w.type == 1 ? L"  (web based, not supported)" : L"", w.id.c_str());
    }
}

// Layout edits are previews until the storage write succeeds. The Widgets
// service shares one instance per definition.
static std::mutex g_layoutLock, g_instanceLock;
static std::set<std::wstring> g_savedNative;
static std::map<std::wstring, unsigned> g_pendingDeletes;

static bool SavedNative(const std::wstring& key) {
    std::lock_guard guard(g_layoutLock);
    return g_savedNative.contains(LowerW(WidgetTypeId(key)));
}

static void CommitNativeLayout(std::set<std::wstring> next) {
    {
        std::lock_guard guard(g_layoutLock);
        for (const auto& key : g_savedNative)
            if (!next.contains(key)) g_pendingDeletes[key] = 0;
        for (const auto& key : next) g_pendingDeletes.erase(key);
        g_savedNative.swap(next);
    }
    if (g_catalogWake) SetEvent(g_catalogWake.get());
    std::lock_guard guard(g_tilesLock);
    for (const auto& tile : g_tiles)
        if (tile->actionEvent) SetEvent(tile->actionEvent);
}

// Only enumerate instances belonging to this mod's host. Serialize the
// service calls with EnsureWidget, never with the UI's layout/storage lock.
static void DeleteRemovedWidgets(bool unloading = false) {
    std::set<std::wstring> removed;
    {
        std::lock_guard guard(g_layoutLock);
        // Drop only the in-memory selection. EnsureWidget checks it under
        // g_instanceLock, so no worker can recreate a tile after this pass.
        if (unloading) {
            for (const auto& key : g_savedNative) g_pendingDeletes[key] = 0;
            g_savedNative.clear();
        }
        for (const auto& [key, attempts] : g_pendingDeletes) removed.insert(key);
    }
    if (removed.empty()) return;
    std::lock_guard instances(g_instanceLock);
    HostContextPtr context;
    auto host = ConnectHost(context);
    UINT32 count = 0;
    IWidgetABI** list = nullptr;
    bool complete = host && SUCCEEDED(host->GetWidgets(&count, &list)) && (!count || list);
    std::set<std::wstring> failed;
    if (complete) {
        for (UINT32 i = 0; i < count; ++i) {
            auto widget = list[i];
            if (!widget) { complete = false; continue; }
            HSTRING id = nullptr;
            if (FAILED(widget->get_DefinitionId(&id)) || !id) {
                complete = false;
            } else {
                auto key = LowerW(HStr(id));
                if (removed.contains(key) && !SavedNative(key)) {
                    void* op = nullptr;
                    HRESULT hr = widget->DeleteAsync(&op);
                    if (SUCCEEDED(hr)) hr = op ? AwaitAsync(static_cast<ComUnknown*>(op), 5000) : E_FAIL;
                    if (op) static_cast<ComUnknown*>(op)->Release();
                    if (FAILED(hr)) {
                        failed.insert(key);
                        Wh_Log(L"CardHost: DeleteAsync failed (0x%08X)", unsigned(hr));
                    }
                }
            }
            if (id) WindowsDeleteString(id);
            widget->Release();
        }
        CoTaskMemFree(list);
    }
    context.reset();
    if (host) host->Release();
    std::lock_guard guard(g_layoutLock);
    for (const auto& key : removed) {
        auto it = g_pendingDeletes.find(key);
        if (it == g_pendingDeletes.end()) continue;
        if (complete && !failed.contains(key)) {
            if (unloading) Wh_Log(L"CardHost: widget cleanup complete for %s", key.c_str());
            g_pendingDeletes.erase(it);
        }
        else if (unloading || ++it->second >= 3) {
            Wh_Log(L"CardHost: could not remove widget %s", key.c_str());
            g_pendingDeletes.erase(it);
        }
    }
}

static DWORD WINAPI CatalogWorker(LPVOID) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
        Wh_Log(L"CardHost: catalog COM initialization failed (0x%08X)", unsigned(winrt::to_hresult()));
        return 0;
    }
    ULONGLONG next = 0;
    size_t lastCount = (size_t)-1;
    for (;;) {
        if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
            DeleteRemovedWidgets(true);
            break;
        }
        DeleteRemovedWidgets();
        ULONGLONG now = GetTickCount64();
        bool visible = false;
        {
            std::lock_guard guard(g_tilesLock);
            for (const auto& tile : g_tiles)
                if (tile->active && !tile->retired) { visible = true; break; }
        }
        bool requested = g_catalogRequested.exchange(false);
        if ((visible || requested) && now >= next) {
            std::vector<WidgetInfo> list = ReadCatalog();
            if (!list.empty()) {
                {
                    std::lock_guard<std::mutex> l(g_catLock);
                    g_catalog = list;
                }
                g_catalogReady = true;
                {
                    std::lock_guard guard(g_tilesLock);
                    for (const auto& tile : g_tiles)
                        if (tile->active && tile->actionEvent) SetEvent(tile->actionEvent);
                }
                if (list.size() != lastCount) LogCatalog(list);   // logged at start and whenever widgets are added or removed
                lastCount = list.size();
                next = now + 30000;
            } else {
                next = now + 5000;
            }
        }
        auto after = GetTickCount64();
        DWORD delay = visible ? static_cast<DWORD>(next > after ? next - after : 1) : INFINITE;
        {
            std::lock_guard guard(g_layoutLock);
            if (!g_pendingDeletes.empty()) delay = std::min<DWORD>(delay, 1000);
        }
        HANDLE waits[] = {g_stopEvent, g_catalogWake.get()};
        WaitForMultipleObjects(2, waits, FALSE, delay);
    }
    try {
        winrt::uninit_apartment();
    } catch (...) {
    }
    return 0;
}

// ---- hand-over to the UI thread ----

// Providers supply their own cancel action, which may be nested inside an ActionSet.
static bool FindCancelAction(IJsonValue const& value, PendingAction& result) {
    if (value.ValueType() == JsonValueType::Array) {
        for (auto child : value.GetArray()) if (FindCancelAction(child, result)) return true;
    } else if (value.ValueType() == JsonValueType::Object) {
        auto object = value.GetObject();
        if (JStr(object, L"type") == L"Action.Execute") {
            auto verb = JStr(object, L"verb");
            auto name = LowerW(verb);
            if (name.starts_with(L"cancel") || name == L"exitcustomization") {
                result = {verb, object.HasKey(L"data") ? std::wstring(object.GetNamedValue(L"data").Stringify()) : L"{}"};
                return true;
            }
        }
        for (auto key : {L"body", L"items", L"columns", L"actions", L"selectAction"}) {
            if (object.HasKey(key) && FindCancelAction(object.GetNamedValue(key), result)) return true;
        }
    }
    return false;
}

struct CardFrame {
    bool light = false;
    std::weak_ptr<Tile> tile;
    int version = 0;
    std::wstring title;
    IRandomAccessStream icon{nullptr};
    bool svg = false;
    bool customizable = false;
    bool hasCard = false;
    std::wstring sourceTemplate;
    PendingAction cancelAction;
    bool settingsPayload = false;
    bool emptyHeader = false;
    std::wstring headerIcon;
    std::wstring cardJson;   // the expanded card
    std::wstring status;
};

static void ApplyOnUiThread(std::shared_ptr<CardFrame> f) {
    try {
        auto owner = f->tile.lock();
        if (!owner || owner->retired) return;
        Tile& t = *owner;
        if (!t.wired || t.owner != GetCurrentThreadId()) return;
        if (!t.active || !t.host.IsLoaded()) {   // not on screen yet: remember it, it is drawn as soon as the tile loads
            t.latest = f;
            return;
        }
        if (f->version <= t.applied) return;
        t.applied = f->version;

        if (f->hasCard) {
            if (t.awaitingEditor && f->sourceTemplate != t.normalTemplate) {
                t.awaitingEditor = false;
                if (!t.editing) {
                    t.dismissedTemplate = f->sourceTemplate;
                    if (!f->cancelAction.verb.empty())
                        PostAction(t, f->cancelAction.verb, f->cancelAction.data);
                }
            }
            if (t.editing && !t.currentTemplate.empty() && t.currentTemplate != t.normalTemplate &&
                f->sourceTemplate == t.normalTemplate) t.editing = false;
            if (f->settingsPayload && f->sourceTemplate != t.dismissedTemplate) t.editing = true;
            t.currentTemplate = f->sourceTemplate;
            t.cancelAction = f->cancelAction;
            if (t.normalCard.empty() && !t.cancelAction.verb.empty() && t.dismissedTemplate.empty())
                t.editing = true;
        }
        t.title.Text(winrt::hstring(f->title));
        t.edit.Visibility(f->customizable ? Visibility::Visible : Visibility::Collapsed);
        t.icon.Visibility(Visibility::Collapsed);
        if (!f->headerIcon.empty()) {
            try {
                BitmapImage image(winrt::Windows::Foundation::Uri(f->headerIcon));
                t.icon.Source(image); t.icon.Visibility(Visibility::Visible);
            } catch (hresult_error const&) {}
        }
        if (!f->emptyHeader && f->icon && t.icon.Visibility()!=Visibility::Visible) {
            if (f->svg) {
                SvgImageSource source;
                source.RasterizePixelWidth(32);
                source.SetSourceAsync(f->icon.CloneStream());
                t.icon.Source(source);
            } else {
                BitmapImage source;
                source.SetSourceAsync(f->icon.CloneStream());
                t.icon.Source(source);
            }
            t.icon.Visibility(Visibility::Visible);
        }

        bool drawn = false;
        std::wstring status = f->status;
        if (f->hasCard) {
            if (t.cardLight != f->light) {
                t.cardLight = f->light;
                t.shownCard.clear();
            }
            if (!EnsureRenderer(f->light)) status = g_rendererError;
            else {
                if (!t.editing && f->sourceTemplate != t.dismissedTemplate) {
                    t.normalCard = f->cardJson;
                    t.normalTemplate = f->sourceTemplate;
                    t.dismissedTemplate.clear();
                }
                drawn = RenderInto(t, t.editing || t.normalCard.empty() ? f->cardJson : t.normalCard);
            }
            if (!drawn && status.empty()) status = L"The card could not be drawn";
        }
        if (drawn) {
            t.status.Visibility(Visibility::Collapsed);
        } else {
            t.host.Child(winrt::Windows::UI::Xaml::UIElement{nullptr});
            t.shownCard.clear();
            t.status.Text(winrt::hstring(status));
            t.status.Visibility(Visibility::Visible);
        }
    } catch (winrt::hresult_error const& e) {
        static int shown = 0;
        if (shown++ < 5) Wh_Log(L"CardHost: updating a tile failed: %s", e.message().c_str());
    } catch (...) {
    }
}

static void DispatchToViews(std::shared_ptr<CardFrame> f) {
    VisitStartViews([f] { if (!g_stop) ApplyOnUiThread(f); },CoreDispatcherPriority::Low);
}

// compact view of the expanded card for the log (long strings such as images are shortened)
static void Summarize(IJsonValue const& v, std::wstring& out) {
    switch (v.ValueType()) {
        case JsonValueType::String: {
            std::wstring s = v.GetString().c_str();
            out += L'"';
            if (s.size() > 90) {
                out += s.substr(0, 40);
                out += L"...[" + std::to_wstring(s.size()) + L" chars]";
            } else {
                out += s;
            }
            out += L'"';
            break;
        }
        case JsonValueType::Array: {
            out += L'[';
            bool f = true;
            for (auto const& e : v.GetArray()) {
                if (!f) out += L',';
                f = false;
                Summarize(e, out);
            }
            out += L']';
            break;
        }
        case JsonValueType::Object: {
            out += L'{';
            bool f = true;
            for (auto const& kv : v.GetObject()) {
                if (!f) out += L',';
                f = false;
                out += L'"';
                out += kv.Key().c_str();
                out += L"\":";
                Summarize(kv.Value(), out);
            }
            out += L'}';
            break;
        }
        default: out += std::wstring(v.Stringify().c_str()); break;
    }
}

static std::shared_ptr<CardFrame> BuildFrame(std::shared_ptr<Tile> tile, int version, bool light, const std::wstring& title,
                                             IRandomAccessStream const& icon, bool svg, bool customizable, int size,
                                             const std::wstring& tmpl, const std::wstring& data, const std::wstring& status) {
    auto f = std::make_shared<CardFrame>();
    f->light = light;
    f->tile = tile;
    f->version = version;
    f->title = title;
    f->icon = icon;
    f->svg = svg;
    f->customizable = customizable;
    f->status = status;
    if (!tmpl.empty()) {
        try {
            if (tmpl.size() > kCardInput || data.size() > kCardInput ||
                tmpl.find(L'\0') != std::wstring::npos || data.find(L'\0') != std::wstring::npos)
                throw CardLimit{};
            CheckJsonDepth(tmpl);
            CheckJsonDepth(data);
            JsonObject t;
            if (JsonObject::TryParse(winrt::hstring(tmpl), t)) {
                JsonObject d;
                if (data.empty() || !JsonObject::TryParse(winrt::hstring(data), d)) d = JsonObject();
                JsonObject host;   // what the Widgets Board tells every card about itself
                host.SetNamedValue(L"hostTheme", JsonValue::CreateStringValue(light ? L"light" : L"dark"));
                host.SetNamedValue(L"widgetSize", JsonValue::CreateStringValue(size == 0 ? L"small" : size == 1 ? L"medium" : L"large"));
                host.SetNamedValue(L"isHeaderSupported",JsonValue::CreateBooleanValue(true));
                // Start renders cards in the signed-in desktop, not on the lock screen.
                host.SetNamedValue(L"isUserContextAuthenticated", JsonValue::CreateBooleanValue(true));
                host.SetNamedValue(L"isSettingsPayload", JsonValue::CreateBooleanValue(tile && tile->editing.load()));
                for(auto flag:{L"isHeader",L"isWebSupported"})
                    host.SetNamedValue(flag, JsonValue::CreateBooleanValue(false));
                CardBudget budget;
                Scope sc{budget};
                sc.root = d;
                sc.data = d;
                sc.host = host;
                // Some providers restore an editor after Start closes. Evaluate its
                // root condition in both contexts, independently of the pencil state.
                if (t.HasKey(L"$when")) {
                    auto condition = t.GetNamedValue(L"$when");
                    host.SetNamedValue(L"isSettingsPayload", JsonValue::CreateBooleanValue(false));
                    bool normal = Truthy(FromJson(ExpandValue(condition, sc)));
                    host.SetNamedValue(L"isSettingsPayload", JsonValue::CreateBooleanValue(true));
                    f->settingsPayload = !normal && Truthy(FromJson(ExpandValue(condition, sc)));
                    host.SetNamedValue(L"isSettingsPayload", JsonValue::CreateBooleanValue(f->settingsPayload || (tile && tile->editing.load())));
                }
                IJsonValue card = ExpandValue(t, sc);

                if(card.ValueType()==JsonValueType::Object) {
                    auto object=card.GetObject();
                    if(t.HasKey(L"header")) {
                        host.SetNamedValue(L"isHeader",JsonValue::CreateBooleanValue(true));
                        Scope headerScope = sc;
                        if (t.HasKey(L"$data")) {
                            auto context = ExpandValue(t.GetNamedValue(L"$data"), sc);
                            if (context.ValueType() == JsonValueType::Object) headerScope.data = context;
                        }
                        auto header=ExpandValue(t.GetNamedValue(L"header"),headerScope);
                        if(header.ValueType()==JsonValueType::String) f->title=header.GetString();
                        else if(header.ValueType()==JsonValueType::Object) {
                            auto details=header.GetObject();
                            if(details.HasKey(L"text")) f->title=JStr(details,L"text");
                            f->headerIcon=JStr(details,L"iconUrl");
                        } else if(header.ValueType()==JsonValueType::Null) {
                            f->emptyHeader=true; f->title.clear();
                        }
                        if (object.HasKey(L"header")) object.Remove(L"header");
                    }
                    if(!f->emptyHeader && object.HasKey(L"body") &&
                       object.GetNamedValue(L"body").ValueType()==JsonValueType::Array) {
                        auto reserve=JsonObject::Parse(LR"({"type":"Container","minHeight":"22px","spacing":"none","items":[{"type":"TextBlock","text":"\u200b","size":"small"}]})");
                        auto body = object.GetNamedArray(L"body");
                        if (size == 0 && tile && LowerW(tile->key).find(L"weather") != std::wstring::npos) {
                            for (auto child : body) {
                                if (child.ValueType() != JsonValueType::Object) continue;
                                auto element = child.GetObject();
                                auto spacing = LowerW(JStr(element, L"spacing"));
                                if (spacing == L"large" || spacing == L"medium")
                                    element.SetNamedValue(L"spacing", JsonValue::CreateStringValue(L"small"));
                            }
                        }
                        body.InsertAt(0, reserve);
                    }
                }
                f->sourceTemplate = tmpl;
                auto expanded = card.Stringify();
                if (expanded.size() > kCardOutput) throw CardLimit{};
                f->cardJson = expanded.c_str();
                CheckJsonDepth(f->cardJson);
                FindCancelAction(card, f->cancelAction);
                f->hasCard = true;
                f->status.clear();
                static std::atomic<int> loggedSummaries{0};
                if (g_debugLog && loggedSummaries++ < 3) {
                    std::wstring sm;
                    Summarize(card, sm);
                    LogChunks(L"expanded card (long strings shortened)", sm.substr(0, 6000));
                }
            } else {
                Wh_Log(L"CardHost: a card template is not valid JSON");
            }
        } catch (const CardLimit&) {
            f->hasCard = false;
            f->cardJson.clear();
            f->status = L"Widget content is too large or too deeply nested";
            Wh_Log(L"CardHost: widget exceeded template limits");
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"CardHost: card expansion failed: %s", e.message().c_str());
        } catch (...) {
            Wh_Log(L"CardHost: card expansion failed");
        }
    }
    return f;
}

// TypedEventHandler<Widget, WidgetUpdatedEventArgs> from the Widgets platform metadata.
struct IWidgetUpdatedHandler : ComUnknown {
    virtual HRESULT STDMETHODCALLTYPE Invoke(ComInspectable*, ComInspectable*) = 0;
};
} // namespace cardhost
__CRT_UUID_DECL(cardhost::IWidgetUpdatedHandler, 0x363ffa1c, 0x6a4b, 0x501d, 0xb7, 0x53, 0x56, 0xda, 0x19, 0x91, 0xf5, 0xff)
namespace cardhost {
struct WidgetUpdateWake : winrt::implements<WidgetUpdateWake, IWidgetUpdatedHandler> {
    explicit WidgetUpdateWake(winrt::handle event) : wake(std::move(event)) {}
    HRESULT STDMETHODCALLTYPE Invoke(ComInspectable*, ComInspectable*) noexcept override {
        SetEvent(wake.get());
        return S_OK;
    }
    winrt::handle wake;
};

static constexpr int NativeSize(int width, int height) {
    return width>=3 || height>=3 ? 2 : height>=2 ? 1 : 0;
}

static DWORD WINAPI TileWorker(LPVOID param) {
    Tile* tile = (Tile*)param;
    std::shared_ptr<Tile> self = tile->shared_from_this();
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
        Wh_Log(L"CardHost: tile worker COM initialization failed (0x%08X)", unsigned(winrt::to_hresult()));
        return 0;
    }
    {
        HostContextPtr context;
        IWidgetHostABI* host = nullptr;
        IWidgetABI* widget = nullptr;
        std::wstring defId, title, lastTemplate, lastData, lastStatus;
        IRandomAccessStream icon{nullptr};
        bool svg = false;
        bool customizable = false;
        INT32 sizeMask = 0;
        int appliedSize = -1;
        std::wstring status = L"Looking for the widget...";
        int version = 0;
        INT64 updateToken = 0;
        std::unique_ptr<IWidgetUpdatedHandler, DisconnectAndRelease> handler;
        auto unsubscribe = [&] {
            if (!handler) return;
            widget->remove_WidgetUpdated(updateToken);
            handler.reset();
        };
        auto disconnect = [&] {
            unsubscribe();
            if (widget) widget->Release();
            widget = nullptr;
            context.reset();
            if (host) host->Release();
            host = nullptr;
        };
        ULONGLONG nextConnect = 0;
        bool needFrame = true;
        bool loggedData = false;
        bool light = SystemUsesLightTheme();

        while (WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0) {
            ULONGLONG now = GetTickCount64();

            if (!tile->active) {
                unsubscribe();
                std::vector<PendingAction> pending;
                {
                    std::lock_guard<std::mutex> lock(tile->qLock);
                    pending.swap(tile->queue);
                }
                for (const auto& action : pending)
                    if (widget && action.verb != kCustomizeVerb) NotifyAction(widget, action.verb, action.data);
                // Unload is temporary. Removal permanently retires the worker.
                if (tile->retired) break;
                HANDLE waits[] = {g_stopEvent,tile->actionEvent};
                WaitForMultipleObjects(2,waits,FALSE,INFINITE);
                continue;
            }

            // Also check on resume and periodic wakes in case XAML missed the change.
            if (tile->retryOnOpen.exchange(false)) {
                nextConnect = 0;
                needFrame = true;
            }
            bool currentLight = SystemUsesLightTheme();
            if (currentLight != light) {
                light = currentLight;
                icon = nullptr;
                svg = false;
                if (widget) LoadMeta(light, defId, title, icon, svg, customizable, sizeMask);
                needFrame = true;
            }

            if (defId.empty()) {   // which widget is this tile? (an id, or a name from the catalog)
                WidgetInfo info;
                if (ResolveWidget(tile->key, info)) {
                    defId = info.id;
                    title = info.title;
                    sizeMask = info.sizeMask;
                    customizable = info.customizable;
                    status = L"Connecting to the widget service...";
                    Wh_Log(L"CardHost: tile \"%s\" shows %s", tile->key.c_str(), defId.c_str());
                } else {
                    status = g_catalogReady ? std::wstring(L"Widget not found: ") + tile->key : std::wstring(L"Looking for the widget...");
                }
            }

            if (!defId.empty() && !widget && now >= nextConnect) {
                host = ConnectHost(context);
                if (host) {
                    std::lock_guard instances(g_instanceLock);
                    if (tile->active && !tile->retired && SavedNative(tile->key))
                        widget = EnsureWidget(host, defId, PickSize(tile->sizeWanted.load(), sizeMask));
                }
                if (widget) {
                    sizeMask = 0;
                    appliedSize = -1;
                    LoadMeta(light, defId, title, icon, svg, customizable, sizeMask);
                    status = L"Waiting for the widget...";
                    lastTemplate.clear();
                    lastData.clear();
                    loggedData = false;
                } else {
                    disconnect();
                    nextConnect = now + 15000;
                    status = L"Widget service unavailable";
                }
            }

            if (widget) {
                if (!handler) {
                    HANDLE wake = nullptr;
                    if (DuplicateHandle(GetCurrentProcess(), tile->actionEvent, GetCurrentProcess(),
                                        &wake, 0, FALSE, DUPLICATE_SAME_ACCESS)) {
                        auto sink = winrt::make_self<WidgetUpdateWake>(winrt::handle{wake});
                        handler.reset(static_cast<IWidgetUpdatedHandler*>(sink.detach()));
                        if (FAILED(widget->add_WidgetUpdated(handler.get(), &updateToken)))
                            handler.reset();
                    }
                }
                std::vector<PendingAction> acts;
                {
                    std::lock_guard<std::mutex> l(tile->qLock);
                    acts.swap(tile->queue);
                }
                for (auto const& a : acts) {
                    if (a.verb == kCustomizeVerb) {
                        if (!NotifyCustomization(widget)) tile->editing = false;
                        needFrame = true;
                    }
                    else NotifyAction(widget, a.verb, a.data);
                }

                int want = PickSize(tile->sizeWanted.load(), sizeMask);
                if (want != appliedSize) {   // the tile was (re)sized: tell the widget, so it sends that layout
                    SetWidgetSize(widget, want);
                    appliedSize = want;
                    needFrame = true;
                }

                if (!tile->active) continue;
                std::wstring t, d;
                bool ok = FetchString(widget, true, t);
                if (!tile->active) continue;
                ok = ok && FetchString(widget, false, d);
                if (!ok) {
                    Wh_Log(L"CardHost: lost the widget service for \"%s\", reconnecting", tile->key.c_str());
                    disconnect();
                    nextConnect = now + 5000;
                    status = L"Lost the widget service";
                } else if (t != lastTemplate || d != lastData) {
                    if (g_debugLog && t != lastTemplate) LogChunks(L"card template", t);
                    if (g_debugLog && !loggedData && !d.empty()) {
                        LogChunks(L"card data", d);
                        loggedData = true;
                    }
                    lastTemplate = t;
                    lastData = d;
                    needFrame = true;
                }
            }

            if (status != lastStatus) {
                lastStatus = status;
                needFrame = true;
            }
            if (!tile->active) { needFrame = true; continue; }
            if (tile->redraw.exchange(false)) needFrame = true;
            if (needFrame) {
                DispatchToViews(BuildFrame(self, ++version, light, title, icon, svg, customizable, appliedSize >= 0 ? appliedSize : tile->sizeWanted.load(),
                                           widget ? lastTemplate : std::wstring(), lastData, status));
                needFrame = false;
            }

            HANDLE waits[2] = {g_stopEvent, tile->actionEvent};
            // WidgetUpdated, user input and resizes wake immediately. Poll only
            // as a fallback for providers that miss events or lack a subscription.
            WaitForMultipleObjects(2, waits, FALSE, handler ? 30000 : 1500);
        }
        disconnect();
    }
    try {
        winrt::uninit_apartment();
    } catch (...) {
    }
    return 0;
}

// called on the UI thread right after a card tile has been created
static void Wire(FrameworkElement const& r) {
    std::wstring key = std::wstring(winrt::unbox_value_or<winrt::hstring>(r.Tag(), L"").c_str());
    auto title = Get<TextBlock>(r, L"CardTitle");
    auto status = Get<TextBlock>(r, L"CardStatus");
    auto icon = Get<Image>(r, L"CardIcon");
    auto edit = Get<Button>(r, L"CardEdit");
    auto host = Get<Border>(r, L"CardHost");
    if (key.empty() || !title || !status || !icon || !edit || !host) {
        Wh_Log(L"CardHost: a card tile without a widget key was ignored");
        return;
    }

    if (!g_stopEvent) {
        status.Text(L"Widget service unavailable");
        return;
    }
    // Draft tiles never create a Windows service instance. Rebuild them on Done.
    if (!SavedNative(key)) {
        r.Name(L"WH_NativePreview");
        status.Text(L"Select Done to add this widget.");
        return;
    }
    if (!InitializeRenderer()) {
        status.Text(g_rendererError);
        return;
    }
    std::shared_ptr<Tile> tile;
    {
        std::lock_guard<std::mutex> l(g_tilesLock);
        for (auto& t : g_tiles) {
            if (!t->retired && t->key == key && t->owner == GetCurrentThreadId()) {
                tile = t;
                break;
            }
        }
    }
    bool isNew = !tile;
    if (isNew) {
        tile = std::make_shared<Tile>();
        tile->key = key;
    } else if (tile->rendered) {   // the tile was rebuilt: let go of the old card
        tile->rendered->remove_Action(tile->actionToken);
        tile->rendered->Release();
        tile->rendered = nullptr;
    }
    tile->shownCard.clear();
    tile->latest = nullptr;
    tile->applied = -1;
    tile->title = title;
    tile->status = status;
    tile->icon = icon;
    tile->edit = edit;
    tile->host = host;
    tile->owner = GetCurrentThreadId();
    tile->wired = true;
    tile->active = false;

    auto refreshSize=[tile,root=make_weak(r)] {
        auto el=root.get();
        if(!el || !tile->wired) return;
        int size=NativeSize(Grid::GetColumnSpan(el),Grid::GetRowSpan(el));
        tile->sizeWanted=g_sizeOverride>=0?g_sizeOverride:size;
        tile->shownCard.clear();
        tile->redraw=true;
        if(tile->actionEvent) SetEvent(tile->actionEvent);
    };
    refreshSize();
    WIDGET_EVENT(host, ActualThemeChanged)([tile](auto const& sender, auto&&) {
        if (tile->host && tile->host == sender.template as<Border>() && tile->actionEvent)
            SetEvent(tile->actionEvent);
    });
    WIDGET_EVENT(host, SizeChanged)([refreshSize](auto&&,auto&&){refreshSize();});

    WIDGET_EVENT(edit, Click)([tile](auto&&, auto&&) {
        std::lock_guard<std::mutex> lock(g_tilesLock);
        bool opening = !tile->editing;
        for (auto& other : g_tiles) {
            if (!other->wired || other->owner != GetCurrentThreadId() || !other->editing) continue;
            other->editing = false;
            other->dismissedTemplate = other->currentTemplate;
            if (!other->cancelAction.verb.empty())
                PostAction(*other, other->cancelAction.verb, other->cancelAction.data);
            other->shownCard.clear();
            if (!other->normalCard.empty()) RenderInto(*other, other->normalCard);
        }
        if (opening) {
            tile->editing = true;
            tile->awaitingEditor = true;
            tile->shownCard.clear();
            PostAction(*tile, kCustomizeVerb, L"");
        }
    });
    startvisibility::Bind(host,[tile,weak=make_weak(host)](bool active) {
        if (tile->retired || !tile->host || tile->host != weak.get()) return;
        tile->active = active;
        if (tile->actionEvent) {
            SetEvent(tile->actionEvent);
            if (g_catalogWake) SetEvent(g_catalogWake.get());
        }
        if (active && tile->latest) {
            auto frame = std::exchange(tile->latest, nullptr);
            tile->applied = -1;
            ApplyOnUiThread(frame);
        }
    });

    if (isNew) {
        std::lock_guard<std::mutex> l(g_tilesLock);
        g_tiles.push_back(tile);
        tile->actionEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (!tile->actionEvent) throw_last_error();
        tile->handler = new ActionHandler(tile);
        tile->thread = CreateThread(nullptr, 0, TileWorker, tile.get(), 0, nullptr);
        if (tile->active && g_catalogWake) SetEvent(g_catalogWake.get());
        if (!tile->thread) {
            tile->retired = true;
            tile->wired = false;
            tile->edit = nullptr;
            tile->host = nullptr;
            throw_last_error();
        }
    }
}

static void Detach(const std::wstring& key) {
    std::lock_guard<std::mutex> lock(g_tilesLock);
    for (auto& tile : g_tiles) {
        if (tile->retired || tile->key != key || tile->owner != GetCurrentThreadId()) continue;
        if (tile->editing && !tile->cancelAction.verb.empty())
            PostAction(*tile, tile->cancelAction.verb, tile->cancelAction.data);
        tile->editing = false;
        tile->wired = false;
        tile->retired = true;
        tile->active = false;
        if (g_catalogWake) SetEvent(g_catalogWake.get());
        if (tile->rendered) {
            tile->rendered->remove_Action(tile->actionToken);
            tile->rendered->Release();
            tile->rendered = nullptr;
        }
        tile->latest.reset();
        tile->title=nullptr; tile->status=nullptr; tile->icon=nullptr;
        tile->edit=nullptr; tile->host=nullptr;
        if (tile->actionEvent) SetEvent(tile->actionEvent);
        break;
    }
}

// Reap only after the worker has exited. Never wait on a provider from XAML.
static void ReapRetiredTiles() {
    std::lock_guard guard(g_tilesLock);
    std::erase_if(g_tiles, [](auto const& tile) {
        if (!tile->retired || tile->owner != GetCurrentThreadId()) return false;
        if (tile->thread && WaitForSingleObject(tile->thread,0) != WAIT_OBJECT_0) return false;
        if (tile->thread) CloseHandle(tile->thread);
        tile->thread = nullptr;
        if (tile->actionEvent) CloseHandle(tile->actionEvent);
        tile->actionEvent = nullptr;
        if (tile->handler) tile->handler->Release();
        tile->handler = nullptr;
        return true;
    });
}

// ---- the tile itself: the card fills it, the header (icon, name, settings pencil) sits on top ----

static std::wstring XmlAttr(const std::wstring& s) {
    std::wstring o;
    for (wchar_t c : s) {
        if (c == L'&') o += L"&amp;";
        else if (c == L'<') o += L"&lt;";
        else if (c == L'>') o += L"&gt;";
        else if (c == L'"') o += L"&quot;";
        else o += c;
    }
    return o;
}

// key = widget id, title or "Provider|Title" (see the list in the log)
static std::wstring TileXaml(const wchar_t* key) {
    return std::wstring(LR"X(<Border Tag=")X") + XmlAttr(key) +
           LR"X(" CornerRadius="8" Background="#20888888" BorderBrush="#10000000" BorderThickness="1"><Grid><Border Name="CardHost" /><TextBlock Name="CardStatus" Text="Loading..." FontSize="12" Opacity="0.6" TextWrapping="Wrap" TextAlignment="Center" HorizontalAlignment="Center" VerticalAlignment="Center" Margin="12" /><Grid VerticalAlignment="Top" Margin="12,12,12,0" MinHeight="24"><Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions><StackPanel Orientation="Horizontal" Spacing="8" VerticalAlignment="Center"><Image Name="CardIcon" Width="16" Height="16" Visibility="Collapsed" VerticalAlignment="Center" /><TextBlock Name="CardTitle" Text="" FontSize="13" VerticalAlignment="Center" /></StackPanel><Button Name="CardEdit" Grid.Column="1" Visibility="Collapsed" Width="24" Height="24" MinWidth="0" MinHeight="0" Padding="0" CornerRadius="4" BorderThickness="0" Background="Transparent" FontFamily="Segoe Fluent Icons" FontSize="12" Content="&#xE70F;" /></Grid></Grid></Border>)X";
}

// ---- settings (everything machine specific is a setting, with working defaults) ----

static std::wstring ReadSetting(const wchar_t* name, const wchar_t* def) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring s = v ? v : L"";
    if (v) Wh_FreeStringSetting(v);
    return s.empty() ? std::wstring(def) : s;
}

static void LoadSettings() {
    std::wstring mode = LowerW(ReadSetting(L"cardSizeMode", L"auto"));   // auto = follow each tile's size
    g_sizeOverride = mode == L"large" ? 2 : mode == L"medium" ? 1 : mode == L"small" ? 0 : -1;
    g_debugLog = LowerW(ReadSetting(L"cardDebugLog", L"off")) == L"on";
    PWSTR programFiles = nullptr;
    g_libFolder.clear();
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_ProgramFiles, KF_FLAG_DONT_VERIFY,
                                       nullptr, &programFiles)) && programFiles)
        g_libFolder = std::wstring(programFiles) + L"\\StartMenuWidgets.AdaptiveCards";
    CoTaskMemFree(programFiles);
}

static bool Start() {
    LoadSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return false;
    g_catalogWake.attach(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    if (g_catalogWake) g_catalogThread = CreateThread(nullptr, 0, CatalogWorker, nullptr, 0, nullptr);
    if (!g_catalogThread) {
        g_catalogWake.close();
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return false;
    }
    return true;
}

static void Stop() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    std::vector<std::shared_ptr<Tile>> tiles;
    {
        std::lock_guard<std::mutex> l(g_tilesLock);
        tiles.swap(g_tiles);
    }
    for (auto& t : tiles) {
        if (t->actionEvent) SetEvent(t->actionEvent);
        if (t->thread) {
            WaitForSingleObject(t->thread, INFINITE);
            CloseHandle(t->thread);
            t->thread = nullptr;
        }
    }
    if (g_catalogThread) {
        WaitForSingleObject(g_catalogThread, INFINITE);
        CloseHandle(g_catalogThread);
        g_catalogThread = nullptr;
    }
    g_catalogWake.close();
    for (auto& t : tiles) {
        if (t->actionEvent) {
            CloseHandle(t->actionEvent);
            t->actionEvent = nullptr;
        }
    }
    for (auto& tile:tiles) {
        if (tile->handler) tile->handler->Release();
        tile->handler=nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

}  // namespace cardhost

namespace lyrics {
static ULONGLONG AnimationClockMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

using namespace winrt::Windows::Data::Json;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Media::Imaging;

struct Word {
    std::wstring text;
    double start, end;
    bool operator==(Word const&) const = default;
};
struct Line {
    std::wstring text;
    double start, end;
    std::vector<Word> words;
    double vocalEnd = -1;
    bool marker = false, note = false;
    bool operator==(Line const&) const = default;
};
struct Song { std::wstring uri, art; std::vector<Line> lines; bool synced; double duration; bool karaoke = false; };
struct Face {
    Windows::UI::Text::FontWeight weight{700};
    Windows::UI::Text::FontStyle style = Windows::UI::Text::FontStyle::Normal;
    Windows::UI::Text::FontStretch stretch = Windows::UI::Text::FontStretch::Normal;
};
struct Settings {
    int port, forwardPort, previous, next, size, inactiveOpacity;
    int musicPrevious, musicNext;
    bool karaoke;
    std::wstring family;
    Face face;
};
static Face ReadFace(IDWriteFont* font) {
    return {{static_cast<uint16_t>(font->GetWeight())},
            static_cast<Windows::UI::Text::FontStyle>(font->GetStyle()),
            static_cast<Windows::UI::Text::FontStretch>(font->GetStretch())};
}

// Keep lookup dependent so Windhawk 1.7 headers can omit the 2.0 dropdown APIs.
// The selected style is read from the same string setting in both versions.
template <typename Char>
static void UpdateStyleDropdown(const Char* path, const Char* style = nullptr) {
    if constexpr (requires {
        Wh_ClearDynamicSelectOptions(path);
        Wh_SetDynamicSelectOption(path, style, style);
    }) {
        if (style) Wh_SetDynamicSelectOption(path, style, style);
        else Wh_ClearDynamicSelectOptions(path);
    }
}

static Face FontStyleOptions(std::wstring const& familyName, std::wstring const& selected) {
    constexpr auto path = L"lyrics.style";
    UpdateStyleDropdown(path);
    com_ptr<IDWriteFactory> factory;
    com_ptr<IDWriteFontCollection> collection;
    UINT32 index;
    BOOL found;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),reinterpret_cast<IUnknown**>(factory.put()))) ||
        FAILED(factory->GetSystemFontCollection(collection.put())) ||
        FAILED(collection->FindFamilyName(familyName.c_str(),&index,&found)) || !found) return {};
    com_ptr<IDWriteFontFamily> family;
    if (FAILED(collection->GetFontFamily(index,family.put()))) return {};
    Face result;
    com_ptr<IDWriteFont> closest;
    if (SUCCEEDED(family->GetFirstMatchingFont(DWRITE_FONT_WEIGHT_BOLD,DWRITE_FONT_STRETCH_NORMAL,
                                               DWRITE_FONT_STYLE_NORMAL,closest.put())))
        result = ReadFace(closest.get());
    for (UINT32 i=0;i<family->GetFontCount();++i) {
        com_ptr<IDWriteFont> font;
        com_ptr<IDWriteLocalizedStrings> names;
        if (FAILED(family->GetFont(i,font.put())) || font->GetSimulations()!=DWRITE_FONT_SIMULATIONS_NONE ||
            FAILED(font->GetFaceNames(names.put())) || !names->GetCount()) continue;
        UINT32 locale=0, length;
        if (FAILED(names->FindLocaleName(L"en-us",&locale,&found)) || !found) locale=0;
        if (FAILED(names->GetStringLength(locale,&length))) continue;
        std::wstring name(length+1,L'\0');
        if (FAILED(names->GetString(locale,name.data(),length+1))) continue;
        name.resize(length);
        UpdateStyleDropdown(path, name.c_str());
        if (!_wcsicmp(name.c_str(),selected.c_str())) result=ReadFace(font.get());
    }
    return result;
}
static std::mutex lock;
static Settings settings{};
static std::shared_ptr<const Song> song;
static std::wstring progressUri;
static double position, correction;
static ULONGLONG anchor;
static bool playing;
static std::atomic<bool> stopping{}, listening{};
[[clang::no_destroy]] static std::optional<std::thread> receiver;
[[clang::no_destroy]] static std::optional<std::thread> forwarder;
static std::condition_variable pending;
static std::shared_ptr<const std::string> latestLyrics, latestProgress;
static std::wstring lyricsUri;
static bool relayDirty = false;
static ULONGLONG nextRelayTick = 0; // protected by lock
static double PlaybackPosition(ULONGLONG clock);
static constexpr ULONGLONG kPlayingTimeoutMs = 8000;

// Publish the payload and playback clock under the same lock. Continuous
// updates replace the snapshot; seeks, pauses and track changes wake immediately.
static void WakeRelay(bool immediate) {
    if (!settings.forwardPort || (!immediate && nextRelayTick)) return;
    relayDirty=true;
    pending.notify_one();
}

static bool Forward(HINTERNET session, sysstats::WinHttpHandle& connection, int port,
                    PCWSTR path, const std::string& body) {
    using sysstats::WinHttpHandle;
    if (!connection.h)
        connection.h=WinHttpConnect(session,L"127.0.0.1",static_cast<INTERNET_PORT>(port),0);
    if (!connection.h) return false;
    WinHttpHandle request(WinHttpOpenRequest(connection.h,L"POST",path,nullptr,nullptr,nullptr,0));
    if (!request.h) return false;
    DWORD disabled = WINHTTP_DISABLE_REDIRECTS | WINHTTP_DISABLE_COOKIES;
    DWORD length = static_cast<DWORD>(body.size());
    if (!WinHttpSetOption(request.h,WINHTTP_OPTION_DISABLE_FEATURE,&disabled,sizeof(disabled)) ||
        !WinHttpSendRequest(request.h,L"Content-Type: application/json\r\nX-Lyrics-Relay: 1\r\n",-1L,
                            const_cast<char*>(body.data()),length,length,0) ||
        !WinHttpReceiveResponse(request.h,nullptr)) return false;
    DWORD status = 0, bytes = sizeof(status);
    if (!WinHttpQueryHeaders(request.h,WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             nullptr,&status,&bytes,nullptr) || status<200 || status>=300) return false;
    // Consume small acknowledgements so WinHTTP can reuse the loopback socket.
    // A successful POST remains acknowledged even if reading its body fails.
    char reply[1024];
    for (unsigned i=0;i<8 && !stopping;++i) {
        DWORD read=0;
        if (!WinHttpReadData(request.h,reply,sizeof(reply),&read) || !read) break;
    }
    return true;
}

// Keep one snapshot per endpoint. A slow or absent overlay cannot stall Spotify.
static void RelayLoop() {
    sysstats::WinHttpHandle session(WinHttpOpen(L"StartMenuLyrics",WINHTTP_ACCESS_TYPE_NO_PROXY,nullptr,nullptr,0));
    if (!session.h) return;
    WinHttpSetTimeouts(session.h,300,300,500,500);
    sysstats::WinHttpHandle connection;
    std::shared_ptr<const std::string> delivered, sentProgress;
    constexpr ULONGLONG interval=33;
    int destination = 0;
    int backoff = 100;
    ULONGLONG lastWarning = 0;
    std::unique_lock guard(lock);
    while (!stopping) {
        while (!stopping && !relayDirty) {
            if (!nextRelayTick) {
                pending.wait(guard);
            } else {
                auto now=AnimationClockMs();
                if (now>=nextRelayTick) break;
                pending.wait_for(guard,std::chrono::milliseconds(nextRelayTick-now));
            }
        }
        if (stopping) break;
        auto due=nextRelayTick;
        nextRelayTick=0;
        relayDirty = false;
        if (destination != settings.forwardPort) {
            if (connection.h) {
                guard.unlock();
                WinHttpCloseHandle(connection.h);
                connection.h=nullptr;
                guard.lock();
                if (stopping) break;
            }
            destination = settings.forwardPort;
            delivered.reset();
            sentProgress.reset();
            backoff=100;
        }
        if (!destination) continue;
        auto lyrics = latestLyrics;
        auto started=AnimationClockMs();
        guard.unlock();
        bool ok = true;
        if (lyrics && lyrics != delivered) {
            ok = Forward(session.h,connection,destination,L"/lyrics",*lyrics);
            if (ok) delivered = lyrics;
        }
        // A lyrics POST can span several progress ticks. Re-read the newest
        // position after it completes, without mixing songs or destinations.
        guard.lock();
        if (stopping) break;
        if (destination!=settings.forwardPort || lyrics!=latestLyrics) continue;
        auto progress=latestProgress;
        auto now=AnimationClockMs();
        bool fresh=progress && anchor && now>=anchor &&
                   (!playing || now-anchor<kPlayingTimeoutMs);
        bool ticking=ok && fresh && playing && lyrics && lyricsUri==progressUri;
        bool send=ok && fresh && (ticking || progress!=sentProgress);
        double playhead=send ? PlaybackPosition(now) : 0;
        if (ticking) {
            // Keep a steady cadence without queueing frames behind a slow POST.
            nextRelayTick=(due && due<=now && now-due<interval/2 ? due : now)+interval;
        }
        // Everything received during the lyrics POST is in this snapshot.
        if (ok) relayDirty=false;
        guard.unlock();
        if (send) {
            auto payload=*progress;
            payload+=std::to_string(static_cast<long long>(std::round(playhead)));
            payload+='}';
            ok = Forward(session.h,connection,destination,L"/progress",payload);
            if (ok) sentProgress=progress;
        }
        auto finished=AnimationClockMs();
        if ((!ok || finished-started>150) && (!lastWarning || finished-lastWarning>=5000)) {
            Wh_Log(L"Lyrics relay: %s (%llu ms)",ok ? L"slow response" : L"delivery failed",finished-started);
            lastWarning=finished;
        }
        guard.lock();
        if (!ok) {
            nextRelayTick=0;
            // Keep an acknowledged song on an isolated progress failure.
            // Re-seed after repeated failures in case the overlay restarted.
            if (backoff>=400) { delivered.reset(); sentProgress.reset(); }
            pending.wait_for(guard,std::chrono::milliseconds(backoff),[&]{
                return stopping || settings.forwardPort!=destination || latestLyrics!=lyrics;
            });
            // A pause may be the final packet. Allow two retries even if no
            // new progress arrives, then sleep until the source changes.
            if (backoff<400 && !stopping && destination==settings.forwardPort &&
                (latestLyrics || latestProgress)) relayDirty=true;
            backoff=std::min(1000,backoff*2);
        } else {
            backoff=100;
        }
    }
}
static std::mutex lifecycle;
static unsigned loadedLyricViews = 0;  // protected by lock
static std::condition_variable listenerWake;
static void Listen();

static void EnsureTransport() {
    std::lock_guard guard(lifecycle);
    if (stopping) return;
    if (!forwarder) forwarder.emplace(RelayLoop);
    if (!receiver) receiver.emplace(Listen);
    listenerWake.notify_one();
}

static void LoadSettings() {
    Settings value;
    value.port = Wh_GetIntSetting(L"lyrics.port");
    if (value.port < 1024 || value.port > 65535) value.port = 15000;
    value.forwardPort = Wh_GetIntSetting(L"lyrics.forwardPort");
    if (value.forwardPort<1024 || value.forwardPort>65535 || value.forwardPort==value.port) value.forwardPort=0;
    value.previous = std::clamp(Wh_GetIntSetting(L"lyrics.previous"), 0, 10);
    value.next = std::clamp(Wh_GetIntSetting(L"lyrics.next"), 0, 10);
    value.musicPrevious = std::clamp(Wh_GetIntSetting(L"lyrics.musicPrevious"), 0, 10);
    value.musicNext = std::clamp(Wh_GetIntSetting(L"lyrics.musicNext"), 0, 10);
    value.size = std::clamp(Wh_GetIntSetting(L"lyrics.size"), 8, 72);
    value.karaoke = Wh_GetIntSetting(L"lyrics.karaoke") != 0;
    value.family = sysstats::ReadStringSetting(L"lyrics.family");
    if (value.family.empty()) value.family = L"Segoe UI";
    value.face = FontStyleOptions(value.family,sysstats::ReadStringSetting(L"lyrics.style"));
    value.inactiveOpacity = std::clamp(Wh_GetIntSetting(L"lyrics.inactiveOpacity"),0,100);
    const bool forwarding = value.forwardPort != 0;
    {
        std::lock_guard guard(lock);
        if (settings.port != value.port) {
            song.reset(); anchor = 0; latestLyrics.reset(); latestProgress.reset();
            nextRelayTick=0;
        }
        if (settings.forwardPort != value.forwardPort) {
            relayDirty = true;
            pending.notify_one();
        }
        settings = std::move(value);
    }
    // Startup and settings changes can both precede the first XAML view.
    if (forwarding) EnsureTransport();
    else listenerWake.notify_one();
}

static double PlaybackPosition(ULONGLONG clock) {
    if (!playing) return position;
    double elapsed = double(clock-anchor);
    // Repay small packet timing errors gradually; keep the playhead moving forward.
    return position + elapsed + std::clamp(correction,-elapsed*.18,elapsed*.18);
}
// Estimate timing only for synced lines without provider word timestamps.
static void EstimateWordTimes(Line& line, double nextStart) {
    if (line.marker || !line.words.empty() || line.text.empty()) return;
    double end = line.end > line.start ? line.end : nextStart;
    if (nextStart > line.start) end = std::min(end,nextStart);
    if (end <= line.start) return;
    double step = (end-line.start)/line.text.size();
    size_t begin = 0;
    while (begin < line.text.size()) {
        size_t stop = begin+1;
        while (stop < line.text.size() && !iswspace(line.text[stop])) ++stop;
        while (stop < line.text.size() && iswspace(line.text[stop])) ++stop;
        line.words.push_back({line.text.substr(begin,stop-begin),line.start+begin*step,line.start+stop*step});
        begin = stop;
    }
}
static bool Receive(std::string const& path, std::shared_ptr<const std::string> const& body, int port) {
    auto obj = JsonObject::Parse(winrt::to_hstring(*body));
    std::wstring uri;
    auto trackUri = obj.GetNamedValue(L"trackUri",nullptr);
    if (trackUri && trackUri.ValueType() == JsonValueType::String) uri = trackUri.GetString();
    if (obj.GetNamedString(L"source", L"") != L"ivlyrics") return false;
    if (!uri.empty() && !uri.starts_with(L"spotify:")) return false;
    if (path == "/progress") {
        double pos = obj.GetNamedNumber(L"position");
        bool play = obj.GetNamedBoolean(L"isPlaying");
        if (!std::isfinite(pos) || std::abs(pos)>9e15) return false;
        // Serialize the other fields once per source packet, not per relay tick.
        obj.Remove(L"position");
        auto prefix=winrt::to_string(obj.Stringify());
        prefix.pop_back(); // source and isPlaying are always present
        prefix+=",\"position\":";
        auto progress=std::make_shared<const std::string>(std::move(prefix));
        std::lock_guard guard(lock);
        if (settings.port != port) return false;
        auto clock = AnimationClockMs();
        static ULONGLONG lastGapLog=0;
        if (anchor && play && playing && uri==progressUri && clock-anchor>750 &&
            (!lastGapLog || clock-lastGapLog>=5000)) {
            Wh_Log(L"Lyrics input: %llu ms between playing updates",clock-anchor);
            lastGapLog=clock;
        }
        double predicted = anchor ? PlaybackPosition(clock) : pos;
        bool continuous = anchor && playing && play && uri==progressUri && std::abs(predicted-pos)<350;
        position = continuous ? predicted : pos;
        correction = pos-position;
        progressUri = uri;
        playing = play;
        anchor = clock;
        latestProgress=std::move(progress);
        if (lyricsUri!=progressUri) latestLyrics.reset();
        WakeRelay(!continuous);
        return true;
    }
    auto data = std::make_shared<Song>();
    data->uri = uri;
    auto track = obj.GetNamedObject(L"track");
    auto art = track.GetNamedValue(L"albumArt", nullptr);
    if (art && art.ValueType() == JsonValueType::String) data->art = art.GetString();
    data->duration = track.GetNamedNumber(L"duration",0);
    data->synced = obj.GetNamedBoolean(L"isSynced", true);
    // Bound the XAML work as well as the HTTP body. Syllable strings can
    // contain different text from the displayed line, so count both paths.
    constexpr size_t maxLines = 512, maxLine = 512, maxSong = 16384;
    auto rows = obj.GetNamedArray(L"lyrics");
    if (rows.Size() > maxLines) return false;
    size_t remaining = maxSong;
    size_t vocalBudget = maxSong;
    for (auto item : rows) {
        auto row = item.GetObject();
        Line line{std::wstring(row.GetNamedString(L"text", L"")), row.GetNamedNumber(L"startTime",0), -1, {}};
        if (line.text.size() > maxLine) return false;
        size_t wordChars = 0;
        auto end = row.GetNamedValue(L"endTime", nullptr);
        if (end && end.ValueType() == JsonValueType::Number) line.end = end.GetNumber();
        if (auto vocals = row.GetNamedObject(L"vocals", nullptr)) {
            if (auto backing = vocals.GetNamedArray(L"background",nullptr)) {
                if (backing.Size() > 32) return false;
                for (auto part : backing) {
                    if (auto syllables = part.GetObject().GetNamedArray(L"syllables",nullptr)) {
                        if (syllables.Size() > maxLine || syllables.Size() > vocalBudget) return false;
                        vocalBudget -= syllables.Size();
                        for (auto syllable : syllables)
                            line.vocalEnd = std::max(line.vocalEnd,syllable.GetObject().GetNamedNumber(L"endTime",-1));
                    }
                }
            }
            row = vocals.GetNamedObject(L"lead", row);
        }
        if (auto words = row.GetNamedArray(L"syllables", nullptr)) {
            if (words.Size() > maxLine || words.Size() > vocalBudget) return false;
            vocalBudget -= words.Size();
            for (auto value : words) {
                auto w = value.GetObject();
                auto text = w.GetNamedString(L"text");
                if (text.size() > maxLine - wordChars) return false;
                wordChars += text.size();
                line.words.push_back({std::wstring(text), w.GetNamedNumber(L"startTime"), w.GetNamedNumber(L"endTime")});
            }
        }
        const size_t cost = (std::max)(wordChars, line.text.size());
        if (cost > remaining) return false;
        remaining -= cost;
        for (auto const& w : line.words) line.vocalEnd = std::max(line.vocalEnd,w.end);
        data->karaoke |= line.vocalEnd >= 0;
        if (line.vocalEnd < 0) line.vocalEnd = line.end;
        line.end = std::max(line.end,line.vocalEnd);
        auto marker = line.text.find_first_not_of(L" \t\r\n\u00a0\u200b\u200e\u200f\ufeff");
        line.note = marker != std::wstring::npos && line.text.find_first_of(L"\u2669\u266a\u266b\u266c\u266d\u266e\u266f\U0001f3b5\U0001f3b6") != std::wstring::npos &&
            line.text.find_first_not_of(L" \t\r\n\u00a0\u200b\ufe0f\u2669\u266a\u266b\u266c\u266d\u266e\u266f\U0001f3b5\U0001f3b6()[]-.,") == std::wstring::npos;
        line.marker = marker == std::wstring::npos || line.note;
        data->lines.push_back(std::move(line));
    }
    std::stable_sort(data->lines.begin(), data->lines.end(), [](auto& a, auto& b){ return a.start < b.start; });
    if (data->synced) {
        for (size_t i=0; i<data->lines.size(); ++i) {
            double next = i+1<data->lines.size() ? data->lines[i+1].start : data->duration;
            EstimateWordTimes(data->lines[i],next);
        }
    }
    double latestEnd = -1;
    for (auto& line : data->lines) {
        latestEnd = std::max(latestEnd,line.vocalEnd);
        line.vocalEnd = latestEnd;
    }
    std::lock_guard guard(lock);
    if (settings.port != port) return false;
    song = std::move(data);
    latestLyrics=body;
    lyricsUri=song->uri;
    if (lyricsUri!=progressUri) latestProgress.reset();
    WakeRelay(true);
    return true;
}

// One bounded HTTP request per connection. Only Spotify's origin can submit browser requests.
static void Serve(SOCKET client, int port) {
    DWORD timeout = 700;
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
    setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, (char*)&timeout, sizeof(timeout));
    std::string request;
    char chunk[8192];
    auto read = [&] {
        int n = recv(client, chunk, sizeof(chunk), 0);
        if (n <= 0 || stopping) return false;
        request.append(chunk, n);
        return true;
    };
    size_t split;
    while ((split = request.find("\r\n\r\n")) == std::string::npos)
        if (request.size() > 16384 || !read()) return;
    std::istringstream headers(request.substr(0,split));
    std::string first, method, path, header, origin;
    std::getline(headers, first);
    std::istringstream(first) >> method >> path;
    size_t length = 0;
    while (std::getline(headers, header)) {
        if (header.ends_with('\r')) header.pop_back();
        auto colon = header.find(':');
        if (colon == std::string::npos) continue;
        auto key = header.substr(0,colon);
        std::transform(key.begin(),key.end(),key.begin(), [](unsigned char c){return std::tolower(c);});
        auto val = header.substr(colon+1);
        val.erase(0,val.find_first_not_of(" \t"));
        if (key == "x-lyrics-relay") return;
        if (key == "origin") origin = val;
        if (key == "content-length") length = std::stoull(val);
    }
    bool ok = (origin.empty() || origin == "https://xpui.app.spotify.com" || origin == "https://open.spotify.com") &&
              (path == "/lyrics" || path == "/progress");
    if (ok && method == "POST") {
        if (length > 4*1024*1024) return;
        while (request.size()-split-4 < length) if (!read()) return;
        auto body = std::make_shared<const std::string>(request.substr(split+4,length));
        ok = Receive(path,body,port);
    } else ok = ok && (method == "OPTIONS" || (method == "GET" && path == "/progress"));
    // Protocol 2 lets ivLyrics recover a lost lyric payload on the next progress tick.
    std::string response = R"({"protocol":2})";
    if (ok && method=="POST" && path=="/progress") {
        std::shared_ptr<const Song> held;
        {
            std::lock_guard guard(lock);
            if (port==settings.port && song && song->uri==progressUri) held=song;
        }
        JsonObject receipt;
        receipt.SetNamedValue(L"hasLyrics",JsonValue::CreateBooleanValue(bool(held)));
        if (held) receipt.SetNamedValue(L"lyricsTrackUri",JsonValue::CreateStringValue(held->uri));
        response=winrt::to_string(receipt.Stringify());
    }
    std::string reply = ok ? "HTTP/1.1 200 OK\r\n" : "HTTP/1.1 400 Bad Request\r\n";
    reply += "Access-Control-Allow-Origin: " + (origin.empty() ? std::string("https://xpui.app.spotify.com") : ok ? origin : "null") +
        "\r\nAccess-Control-Allow-Headers: Content-Type\r\nAccess-Control-Allow-Methods: GET, POST, OPTIONS\r\nAccess-Control-Allow-Private-Network: true\r\nContent-Type: application/json\r\nConnection: close\r\n\r\n" + response;
    send(client,reply.data(),(int)reply.size(),0);
}
static void Listen() {
    WSADATA startup;
    if (WSAStartup(MAKEWORD(2,2), &startup)) return;
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    while (!stopping) {
        int port;
        {
            std::unique_lock guard(lock);
            listenerWake.wait(guard,[] { return stopping || settings.forwardPort || loadedLyricViews; });
            if (stopping) break;
            port = settings.port;
        }
        SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        address.sin_port = htons((u_short)port);
        BOOL exclusive = TRUE;
        setsockopt(server,SOL_SOCKET,SO_EXCLUSIVEADDRUSE,(char*)&exclusive,sizeof(exclusive));
        listening = bind(server,(sockaddr*)&address,sizeof(address)) == 0 && listen(server,8) == 0;
        while (listening && !stopping) {
            {
                std::lock_guard guard(lock);
                if (port != settings.port || (!settings.forwardPort && !loadedLyricViews)) break;
            }
            fd_set pending; FD_ZERO(&pending); FD_SET(server,&pending);
            timeval wait{0,250000};
            int ready = select(0,&pending,nullptr,nullptr,&wait);
            if (ready < 0) break;
            if (!ready) continue;
            SOCKET client = accept(server,nullptr,nullptr);
            if (client != INVALID_SOCKET) {
                try { Serve(client,port); } catch (...) {}
                closesocket(client);
            }
        }
        listening = false;
        if (server != INVALID_SOCKET) closesocket(server);
        if (!stopping) {
            std::unique_lock guard(lock);
            listenerWake.wait_for(guard, std::chrono::milliseconds(500), [port] {
                return stopping || port != settings.port || (!settings.forwardPort && !loadedLyricViews);
            });
        }
    }
    winrt::uninit_apartment();
    WSACleanup();
}
static void Stop() {
    std::lock_guard guard(lifecycle);
    { std::lock_guard guard(lock); stopping = true; }
    listenerWake.notify_all();
    pending.notify_all();
    JoinWorker(receiver);
    JoinWorker(forwarder);
}

static std::wstring Build() {
    return std::wstring(L"<Grid>") + AlbumBackdrop() +
        LR"(<Canvas Name="LyricLines" Margin="10,4" IsHitTestVisible="False"/></Grid>)";
}

using namespace winrt::Windows::UI::Xaml::Documents;

struct Segment {
    Grid host;
    TextBlock base, ink;
    CompositeTransform bounce;
    double lastBounce = 0, lastFill = -1;
    RectangleGeometry mask;
    double start, end;
    bool rtl;

};
struct Row {
    Grid host;
    UIElement lyric{nullptr};
    std::vector<Segment> segments;
    std::vector<Border> dots;
    double y = 0, emphasis = 0, opacity = 1, paintedEmphasis = -1;
    std::optional<double> exitY;
    bool placed = false;
};
static TextBlock Label(std::wstring const& text, Settings const& cfg, bool light) {
    TextBlock b;
    auto shade = light ? 26 : 255;
    b.Foreground(mediaw::MakeBrush(255,shade,shade,shade));
    b.FontFamily(FontFamily(cfg.family)); b.FontSize(cfg.size);
    b.FontWeight(cfg.face.weight); b.FontStyle(cfg.face.style); b.FontStretch(cfg.face.stretch);
    b.TextWrapping(TextWrapping::Wrap); b.TextAlignment(TextAlignment::Center); b.Text(text);
    return b;
}
static std::vector<int> LetterBoundaries(std::wstring const& text) {
    int length = static_cast<int>(text.size());
    std::vector<int> boundaries{0};
    std::vector<SCRIPT_ITEM> items(length+2);
    std::vector<SCRIPT_LOGATTR> stops(length);
    int count = 0;
    if (SUCCEEDED(ScriptItemize(text.data(),length,length+1,nullptr,nullptr,items.data(),&count))) {
        for (int i=0; i<count; ++i) {
            int from = items[i].iCharPos, to = items[i+1].iCharPos;
            if (FAILED(ScriptBreak(text.data()+from,to-from,&items[i].a,stops.data()+from))) continue;
            for (int j=std::max(1,from); j<to; ++j)
                if (stops[j].fCharStop && !IS_LOW_SURROGATE(text[j])) boundaries.push_back(j);
        }
    }
    boundaries.push_back(length);
    return boundaries;
}
static void MakeLine(Row& row, Line const& line, Settings const& cfg, bool light, bool synced) {
    if (!cfg.karaoke || !synced || line.words.empty()) {
        row.lyric = Label(line.text,cfg,light);
    } else {
        RichTextBlock text;
        text.TextAlignment(TextAlignment::Center);
        text.FontSize(cfg.size); text.FontFamily(FontFamily(cfg.family));
        text.FontWeight(cfg.face.weight); text.FontStyle(cfg.face.style); text.FontStretch(cfg.face.stretch);
        text.IsTextSelectionEnabled(false);
        Paragraph paragraph;
        size_t cursor = 0;
        auto appendSpace = [&](std::wstring const& space) {
            if (space.empty()) return;
            Run separator;
            separator.Text(space);
            paragraph.Inlines().Append(separator);
        };
        for (size_t i=0;i<line.words.size();++i) {
            auto& w = line.words[i];
            if (w.text.empty()) continue;
            size_t first = 0, last = w.text.size();
            while (first < last && iswspace(w.text[first])) ++first;
            while (last > first && iswspace(w.text[last-1])) --last;
            if (first == last) {
                if (line.text.compare(cursor,first,w.text) == 0) cursor += first;
                appendSpace(w.text);
                continue;
            }
            std::wstring display = w.text.substr(first,last-first);
            std::wstring leading = w.text.substr(0,first);
            size_t match = cursor;
            while (match < line.text.size() && iswspace(line.text[match])) ++match;
            if (line.text.compare(match,display.size(),display) == 0) {
                if (match > cursor) leading = line.text.substr(cursor,match-cursor);
                cursor = match+display.size();
            }
            // Let the paragraph measure and wrap spaces between inline word visuals.
            appendSpace(leading);
            auto trailing = w.text.substr(last);
            if (line.text.compare(cursor,trailing.size(),trailing) == 0) cursor += trailing.size();
            // One inline per timed unit keeps wrapping at word boundaries.
            // Uniscribe caret stops keep combining marks with their base letter.
            auto boundaries = LetterBoundaries(display);
            StackPanel word;
            word.Orientation(Orientation::Horizontal);
            WORD direction{};
            GetStringTypeW(CT_CTYPE2,display.c_str(),1,&direction);
            bool rtl = direction == C2_RIGHTTOLEFT;
            if (rtl) word.FlowDirection(FlowDirection::RightToLeft);
            double step = std::max(1., w.end-w.start)/(boundaries.size()-1);
            for (size_t j=1; j<boundaries.size(); ++j) {
                auto letter = display.substr(boundaries[j-1],boundaries[j]-boundaries[j-1]);
                Segment segment{};
                segment.start = w.start+(j-1)*step;
                segment.end = w.start+j*step;
                segment.rtl = rtl;
                segment.base = Label(letter,cfg,light);
                segment.ink = Label(letter,cfg,light);
                segment.ink.Clip(segment.mask);
                segment.host.RenderTransformOrigin({.5,.8});
                segment.host.RenderTransform(segment.bounce);
                segment.host.Children().Append(segment.base);
                segment.host.Children().Append(segment.ink);
                word.Children().Append(segment.host);
                row.segments.push_back(std::move(segment));
            }
            InlineUIContainer span;
            span.Child(word);
            paragraph.Inlines().Append(span);
            appendSpace(trailing);
        }
        text.Blocks().Append(paragraph);
        row.lyric = text;
    }
    row.host.Children().Append(row.lyric);
}

static void MakeWave(Row& row, Settings const& cfg, bool light) {
    StackPanel wave; wave.Orientation(Orientation::Horizontal);
    wave.HorizontalAlignment(HorizontalAlignment::Center); wave.VerticalAlignment(VerticalAlignment::Center);
    wave.Spacing(cfg.size*.1); row.host.MinHeight(cfg.size*1.35);
    for (int i=0;i<5;++i) {
        Border dot; double size = cfg.size*.14;
        dot.Width(size); dot.Height(size); dot.CornerRadius({size,size,size,size});
        dot.Background(light ? mediaw::MakeBrush(255,26,26,26) : mediaw::MakeBrush(255,255,255,255));
        dot.RenderTransformOrigin({.5,.5}); dot.RenderTransform(CompositeTransform());
        wave.Children().Append(dot); row.dots.push_back(dot);
    }
    row.host.Children().Append(wave);
}

static bool IsLyricGap(double now, double end, double next) {
    return end >= 0 && now >= end && now < next && next-end > 500;
}

static double SmoothMotion(double phase) {
    double t = std::clamp(phase, 0., 1.);
    return t*t*(3.-2.*t);
}

static double LetterJump(double elapsed, double duration) {
    // The fill follows the exact timestamp. Give even short glyphs a visible arc.
    double rise = std::clamp(duration*.65, 65., 145.);
    double peak = std::max(rise, duration*.72);
    if (elapsed < rise) return SmoothMotion(elapsed/rise);
    if (elapsed < peak) return 1.;
    return 1.-SmoothMotion((elapsed-peak)/165.);
}

static void BounceLetter(Segment& seg, double now, double size, double emphasis) {
    double strength = LetterJump(now-seg.start,seg.end-seg.start)*emphasis;
    if (strength == seg.lastBounce) return;
    seg.lastBounce = strength;
    seg.bounce.TranslateY(-size*.22*strength);
    seg.bounce.ScaleX(1.+.065*strength);
    seg.bounce.ScaleY(1.+.12*strength);
}
static void Paint(Row& row, double now, ULONGLONG clock, double size) {
    for (auto& seg : row.segments) {
        double t = std::clamp((now-seg.start)/std::max(1.,seg.end-seg.start),0.,1.);
        BounceLetter(seg,now,size,row.emphasis);
        if (seg.lastFill == t) continue;
        double width = seg.host.ActualWidth();
        if (width <= 0 || seg.host.ActualHeight() <= 0) continue;
        seg.lastFill = t;
        double fill = width*t;
        seg.mask.Rect({float(seg.rtl ? width-fill : 0),0,float(fill),float(seg.host.ActualHeight())});
    }
    for (size_t i=0;i<row.dots.size();++i) {
        auto& dot = row.dots[i];
        double wave = .5-.5*std::cos(6.2831853*((clock%790)/790.-i*.1));
        auto transform = dot.RenderTransform().as<CompositeTransform>();
        transform.TranslateY(size*(.15-.3*wave));
        transform.ScaleX(.7+.3*wave); transform.ScaleY(.7+.3*wave);
        dot.Opacity(.38+.62*wave);
    }
}

static std::shared_ptr<WidgetAnimationClock> LoadingWave(Grid const& panel) {
    Settings cfg;
    cfg.size = 24;
    Row row;
    MakeWave(row,cfg,panel.ActualTheme()==ElementTheme::Light);
    WIDGET_EVENT(panel, ActualThemeChanged)([dots=row.dots](FrameworkElement const& sender, auto&&) {
        auto shade = sender.ActualTheme()==ElementTheme::Light ? 26 : 255;
        auto brush = mediaw::MakeBrush(255,shade,shade,shade);
        for (auto const& dot : dots) dot.Background(brush);
    });
    panel.Children().Append(row.host);
    auto animation = std::make_shared<WidgetAnimationClock>(16,[row=std::move(row)]() mutable {
        if (!g_stop) Paint(row,0,AnimationClockMs(),24);
    });
    startvisibility::Bind(panel,[animation,weak=make_weak(panel)](bool active) {
        auto grid=weak.get();
        if (active && grid && grid.Visibility()==Visibility::Visible) animation->Start();
        else animation->Stop();
    });
    lifetime::TrackTile(panel,[animation] { animation->Stop(); });

    return animation;
}

struct MusicView {
    weak_ref<FrameworkElement> root;
    bool enabled = userstore::GetInt(L"musicShowLyrics",1) != 0;
    bool busy = false, updating = false;
    weak_ref<Border> volumePanel;
    weak_ref<Flyout> volumeFlyout;
    DispatcherTimer dismiss;
    void TouchVolume() {
        dismiss.Stop();
        dismiss.Start();
    }
    std::optional<int> requested;
    std::wstring source;
    double expanded = 1, from = 1, target = 1, width = 0, height = 0;
    std::optional<ULONGLONG> missingSince;
    ULONGLONG started = 0;
    int light = -1, available = -1;
};

static bool MatchesPlayer(DWORD pid, std::wstring const& source) {
    if (!pid || source.empty()) return false;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
    if (!process) return false;
    wchar_t path[1024]{}, id[256]{};
    DWORD length = ARRAYSIZE(path);
    UINT32 capacity = ARRAYSIZE(id);
    using GetId = LONG(WINAPI*)(HANDLE,UINT32*,PWSTR);
    static auto getId = reinterpret_cast<GetId>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"GetApplicationUserModelId"));
    bool match = getId && getId(process,&capacity,id)==ERROR_SUCCESS && !_wcsicmp(id,source.c_str());
    if (!match && QueryFullProcessImageNameW(process,0,path,&length)) {
        auto file = wcsrchr(path,L'\\');
        std::wstring exe = file ? file+1 : path;
        auto player = mediaw::FriendlyAppName(hstring(source));
        auto stem = exe.substr(0,exe.find_last_of(L'.'));
        match = !_wcsicmp(path,source.c_str()) || !_wcsicmp(exe.c_str(),source.c_str()) ||
                !_wcsicmp(stem.c_str(),player.c_str()) ||
                (player==L"Edge" && !_wcsicmp(exe.c_str(),L"msedge.exe")) ||
                (player==L"Media Player" && !_wcsicmp(exe.c_str(),L"Microsoft.Media.Player.exe"));
    }
    CloseHandle(process);
    return match;
}

static int PlayerVolume(std::wstring const& source, std::optional<int> requested) {
    com_ptr<IMMDeviceEnumerator> devices;
    check_hresult(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(devices.put())));
    com_ptr<IMMDeviceCollection> outputs;
    check_hresult(devices->EnumAudioEndpoints(eRender,DEVICE_STATE_ACTIVE,outputs.put()));
    UINT count = 0;
    check_hresult(outputs->GetCount(&count));
    int result = -1;
    for (UINT i=0;i<count;++i) {
        com_ptr<IMMDevice> device;
        com_ptr<IAudioSessionManager2> manager;
        com_ptr<IAudioSessionEnumerator> sessions;
        int total = 0;
        if (FAILED(outputs->Item(i,device.put())) ||
            FAILED(device->Activate(__uuidof(IAudioSessionManager2),CLSCTX_INPROC_SERVER,nullptr,manager.put_void())) ||
            FAILED(manager->GetSessionEnumerator(sessions.put())) || FAILED(sessions->GetCount(&total))) continue;
        for (int j=0;j<total;++j) {
            com_ptr<IAudioSessionControl> control;
            AudioSessionState state;
            if (FAILED(sessions->GetSession(j,control.put())) || FAILED(control->GetState(&state)) ||
                state==AudioSessionStateExpired) continue;
            auto info=control.try_as<IAudioSessionControl2>();
            auto level=control.try_as<ISimpleAudioVolume>();
            DWORD pid=0;
            if (!info || !level || FAILED(info->GetProcessId(&pid)) || !MatchesPlayer(pid,source)) continue;
            if (requested && FAILED(level->SetMasterVolume(*requested/100.f,nullptr))) continue;
            float value=0;
            if (SUCCEEDED(level->GetMasterVolume(&value)) && (result<0 || state==AudioSessionStateActive))
                result=int(std::lround(value*100));
        }
    }
    return result;
}

static fire_and_forget UpdateVolume(std::shared_ptr<MusicView> view) {
    lifetime::Operation operationGuard;
    if (view->busy || g_stop) co_return;
    view->busy=true;
    try {
        apartment_context ui;
        do {
            auto source=view->source;
            auto requested=std::exchange(view->requested,std::nullopt);
            co_await resume_background();
            int value=-1;
            try { value=PlayerVolume(source,requested); } catch (...) {}
            co_await ui;
            auto root=view->root.get();
            if (!root || g_stop) break;
            if (source!=view->source || view->requested) continue;
            auto panel=view->volumePanel.get();
            if (!panel) break;
            auto slider=Get<Slider>(panel,L"AppVolumeLevel");
            view->updating=true;
            slider.IsEnabled(value>=0);
            if (value>=0) slider.Value(value);
            view->updating=false;
            std::wstring name(Get<TextBlock>(root,L"MusicAppName").Text());
            Get<TextBlock>(panel,L"AppVolumeName").Text(name+(value<0 ? L" · Volume unavailable" : L" · "+std::to_wstring(value)+L"%"));
            break;
        } while (!g_stop);
    } catch (...) {}
    view->busy=false;
}

struct PlayerWindow { std::wstring source; HWND window = nullptr; };

static BOOL CALLBACK FindPlayerWindowProc(HWND window, LPARAM data) {
    if (!IsAppWindow(window)) return TRUE;
    auto& player = *reinterpret_cast<PlayerWindow*>(data);
    DWORD pid = 0;
    GetWindowThreadProcessId(window,&pid);
    std::wstring appId, path;
    WindowIdentity(window,appId,path);
    if (_wcsicmp(appId.c_str(),player.source.c_str()) && !MatchesPlayer(pid,player.source)) return TRUE;
    player.window=window;
    return FALSE;
}

static void OpenPlayer(std::wstring source) {
    if (source.empty()) return;
    HWND start = GetForegroundWindow();
    auto startStillActive = [start] {
        DWORD pid = 0;
        return start && GetForegroundWindow() == start &&
               GetWindowThreadProcessId(start,&pid) && pid == GetCurrentProcessId();
    };
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    PlayerWindow player{source};
    EnumWindows(FindPlayerWindowProc, reinterpret_cast<LPARAM>(&player));
    if (player.window) {
        RequestForeground(player.window);
    } else {
        std::wstring target=L"shell:AppsFolder\\"+source;
        if (!IsUwpAumid(source)) {
            HANDLE snapshot=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
            if (snapshot!=INVALID_HANDLE_VALUE) {
                PROCESSENTRY32W entry{sizeof(entry)};
                for (BOOL ok=Process32FirstW(snapshot,&entry); ok; ok=Process32NextW(snapshot,&entry)) {
                    if (!MatchesPlayer(entry.th32ProcessID,source)) continue;
                    HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,entry.th32ProcessID);
                    if (!process) continue;
                    wchar_t path[1024];
                    DWORD length=ARRAYSIZE(path);
                    bool found=QueryFullProcessImageNameW(process,0,path,&length);
                    CloseHandle(process);
                    if (found) { target=path; break; }
                }
                CloseHandle(snapshot);
            }
        }
        auto result = ShellExecuteW(nullptr,L"open",target.c_str(),nullptr,nullptr,SW_SHOWNORMAL);
        if (reinterpret_cast<INT_PTR>(result) > 32) {
            // A background player may take a moment to create or restore its window.
            for (int i=0; i<12 && !g_stop && startStillActive(); ++i) {
                Sleep(100);
                if (g_stop || !startStillActive()) break;
                EnumWindows(FindPlayerWindowProc, reinterpret_cast<LPARAM>(&player));
                if (player.window && !g_stop && startStillActive()) {
                    RequestForeground(player.window);
                    break;
                }
            }
            // Some activations don't expose a matching top-level window.
            if (!g_stop && startStillActive()) {
                PostMessageW(start,WM_KEYDOWN,VK_ESCAPE,0x00010001);
                PostMessageW(start,WM_KEYUP,VK_ESCAPE,0xC0010001);
            }
        }
    }
    winrt::uninit_apartment();
}

static void WireMusic(FrameworkElement const& root, std::shared_ptr<MusicView> view) {
    view->root=make_weak(root);
    auto action=Get<Button>(root,L"MusicOpen");
    const bool openOnly = static_cast<bool>(action);
    if (!action) action=Get<Button>(root,L"MusicLyrics");
    if (action) {
        WIDGET_EVENT(action,Click)([view,openOnly](auto&&,auto&&){
            if (!openOnly && view->available==1) {
                view->enabled=!view->enabled;
                userstore::SetInt(L"musicShowLyrics",view->enabled);
                view->light=-1;
                return;
            }
            if (auto root=view->root.get()) {
                auto source=unbox_value_or<hstring>(Get<TextBlock>(root,L"MusicAppName").Tag(),L"");
                if (!source.empty()) lifetime::Track(std::async(std::launch::async,OpenPlayer,std::wstring(source)));
            }
        });
    }
    auto button=Get<Button>(root,L"MusicVolume");
    auto panel=Markup::XamlReader::Load(LR"X(<Border xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Width="142">
<StackPanel><TextBlock Name="AppVolumeName" FontSize="12" TextTrimming="CharacterEllipsis"/>
<Slider Name="AppVolumeLevel" Minimum="0" Maximum="100" StepFrequency="1" AutomationProperties.Name="App volume"/></StackPanel></Border>)X").as<Border>();
    Flyout flyout;
    flyout.Placement(Windows::UI::Xaml::Controls::Primitives::FlyoutPlacementMode::Top);
    flyout.Content(panel);
    button.Flyout(flyout);
    view->volumePanel=make_weak(panel);
    view->volumeFlyout=make_weak(flyout);
    view->dismiss.Interval(std::chrono::seconds(3));
    WIDGET_EVENT(view->dismiss,Tick)([weak=std::weak_ptr{view}](auto&&,auto&&){
        if (auto v=weak.lock()) {
            v->dismiss.Stop();
            if (auto flyout=v->volumeFlyout.get()) flyout.Hide();
        }
    });
    WIDGET_EVENT(flyout,Opening)([view](auto&&,auto&&){
        auto root=view->root.get();
        auto panel=view->volumePanel.get();
        if (!root || !panel) return;
        auto app=Get<TextBlock>(root,L"MusicAppName");
        view->source=unbox_value_or<hstring>(app.Tag(),L"");
        Get<TextBlock>(panel,L"AppVolumeName").Text(app.Text());
        Get<Slider>(panel,L"AppVolumeLevel").IsEnabled(false);
        view->TouchVolume();
        UpdateVolume(view);
    });
    WIDGET_EVENT(flyout,Closed)([view](auto&&,auto&&){view->dismiss.Stop();});
    WIDGET_EVENT(panel,PointerMoved)([view](auto&&,auto&&){view->TouchVolume();});
    WIDGET_EVENT(panel,PointerPressed)([view](auto&&,auto&&){view->TouchVolume();});
    auto slider=Get<Slider>(panel,L"AppVolumeLevel");
    WIDGET_EVENT(slider,ValueChanged)([view](auto&&,Primitives::RangeBaseValueChangedEventArgs const& args){
        if (view->updating) return;
        auto root=view->root.get();
        if (!root || unbox_value_or<hstring>(Get<TextBlock>(root,L"MusicAppName").Tag(),L"")!=view->source) {
            if (auto popup=view->volumeFlyout.get()) popup.Hide();
            return;
        }
        view->TouchVolume();
        view->requested=int(std::lround(args.NewValue()));
        UpdateVolume(view);
    });
    WIDGET_EVENT(root,Unloaded)([view](auto&&,auto&&){
        view->dismiss.Stop();
        if (auto popup=view->volumeFlyout.get()) popup.Hide();
    });
}
static bool LayoutMusic(FrameworkElement const& root, MusicView& view, bool received, bool playing, bool light, ULONGLONG clock) {
    auto app=Get<TextBlock>(root,L"MusicAppName");
    if (view.dismiss.IsEnabled() && unbox_value_or<hstring>(app.Tag(),L"")!=view.source)
        if (auto popup=view.volumeFlyout.get()) popup.Hide();
    std::wstring name(app.Text());
    std::transform(name.begin(),name.end(),name.begin(),[](wchar_t c){return std::towlower(c);});
    bool spotify=name.find(L"spotify")!=std::wstring::npos;
    bool available=received && spotify;
    bool show=available && playing && view.enabled;
    double width=root.ActualWidth(), height=root.ActualHeight();
    double target=show ? 0. : 1.;
    // Preserve both the button and the last rendered lyrics while Spotify seeks.
    if (spotify && view.available==1 && view.enabled && !show && view.target==0.) {
        if (mediaw::g_dragging) {
            view.missingSince.reset();
            return false;
        }
        if (!view.missingSince) view.missingSince=clock;
        if (clock-*view.missingSince<2000 ||
            (mediaw::g_lastSeek && GetTickCount64()-mediaw::g_lastSeek<2000)) return false;
    } else {
        view.missingSince.reset();
    }
    if (target!=view.target) {
        view.from=view.expanded;
        view.target=target;
        view.started=clock;
    } else if (view.expanded==target && view.width==width && view.height==height &&
               view.available==available && view.light==light) return show;
    view.width=width; view.height=height; view.available=available; view.light=light;
    if (view.expanded!=target)
        view.expanded=std::lerp(view.from,target,SmoothMotion((clock-view.started)/420.));
    double t=view.expanded;
    auto art=Get<Border>(root,L"MusicArt");
    double side=std::lerp(120.,std::max(120.,std::min(width,height)-32),t);
    art.HorizontalAlignment(HorizontalAlignment::Left);
    art.VerticalAlignment(VerticalAlignment::Top);
    art.Width(side); art.Height(side);
    art.Margin({std::lerp(16.,(width-side)*.5,t),std::lerp(16.,(height-side)*.5,t),0,0});
    Get<Border>(root,L"MusicShade").Opacity(t);
    Get<Canvas>(root,L"LyricLines").Opacity(spotify ? 1.-t : 0.);
    auto info=Get<StackPanel>(root,L"MusicInfo");
    double left=std::lerp(152.,16.,t);
    info.Width(std::max(160.,width-left-16));
    info.Margin({left,std::lerp(16.,height-132.,t),0,0});
    auto toggle=Get<Button>(root,L"MusicLyrics");
    toggle.Content(box_value(available ? L"\uE8F2" : L"\uE8A7"));
    hstring hint=available ? L"Toggle lyrics" : L"Open player";
    ToolTipService::SetToolTip(toggle,box_value(hint));
    Automation::AutomationProperties::SetName(toggle,hint);
    toggle.Opacity(!available || view.enabled ? 1. : .62);
    auto shade=light ? uint8_t(26+229*t) : uint8_t(255);
    auto brush=mediaw::MakeBrush(255,shade,shade,shade);
    Get<Button>(root,L"MusicPlayers").Foreground(brush);
    Get<TextBlock>(root,L"MusicAppName").Foreground(brush);
    Get<StackPanel>(root,L"MusicPlayerRow").HorizontalAlignment(t>.5 ? HorizontalAlignment::Center : HorizontalAlignment::Left);
    for (auto name : {L"MusicTitle",L"MusicArtist"}) {
        auto label=Get<TextBlock>(root,name);
        label.Foreground(brush);
        if (t==0. || t==1.) {
            label.Margin({0,0,0,0});
            label.TextAlignment(t==1. ? TextAlignment::Center : TextAlignment::Left);
        } else {
            label.TextAlignment(TextAlignment::Left);
            label.Margin({0,0,0,0});
            label.Measure({float(info.Width()),1000});
            label.Margin({t*std::max(0.,info.Width()-label.DesiredSize().Width)*.5,0,0,0});
        }
    }
    for (auto name : {L"MusicVolume",L"MusicPrev",L"MusicNext",L"MusicLyrics"})
        Get<Button>(root,name).Foreground(brush);
    Get<Border>(root,L"MusicSeekTrack").Background(mediaw::MakeBrush(65,shade,shade,shade));
    return show;
}
static void Wire(FrameworkElement const& root) {
    const bool embedded = static_cast<bool>(root.FindName(L"MusicArt"));
    auto music = embedded ? std::make_shared<MusicView>() : nullptr;
    if (music) WireMusic(root,music);
    auto weak = winrt::make_weak(root);
    auto animation = std::make_shared<WidgetAnimationClock>(16, [weak, embedded, music, rows=std::map<int,Row>(), lastSong=std::shared_ptr<const Song>(),
                signature=std::wstring(), lastArt=std::wstring(), lastLight=-1, previousActive=-3, previousPosition=0., tick=ULONGLONG{}]() mutable {
        try {
            if (g_stop) return;
            auto root = weak.get(); if (!root || !root.IsLoaded()) return;
            Settings cfg; std::shared_ptr<const Song> current;
            double now = 0; bool play = false;
            ULONGLONG clock;
            { std::lock_guard guard(lock); clock=AnimationClockMs(); cfg=settings;
              if (song && anchor && clock >= anchor && clock-anchor < (playing ? kPlayingTimeoutMs : 12000) && progressUri == song->uri) {
                  current=song; play=playing; now=PlaybackPosition(clock);
              }
            }
            bool light = root.ActualTheme()==ElementTheme::Light;
            auto panel = Get<Canvas>(root,L"LyricLines");
            double width=panel.ActualWidth(), height=panel.ActualHeight();
            if (width<=0 || height<=0) return;
            if (embedded) {
                bool received = current && std::any_of(current->lines.begin(),current->lines.end(),
                    [](Line const& line){return !line.marker && !line.text.empty();});
                bool showing = LayoutMusic(root,*music,received,play,light,clock);
                if (!showing) {
                    // Keep the transition clock current while waiting for seek confirmation.
                    if (music->missingSince && tick) tick=clock;
                    if (music->target==1. && music->expanded==1. && !rows.empty()) { panel.Children().Clear(); rows.clear(); tick=0; }
                    return;
                }
                cfg.previous = cfg.musicPrevious;
                cfg.next = cfg.musicNext;
                cfg.size = std::min(cfg.size, 16);
            }
            std::wstring art=current ? current->art : L"";
            if (!art.starts_with(L"https://i.scdn.co/") && !art.starts_with(L"https://image-cdn-ak.spotifycdn.com/")) art.clear();
            if (!embedded && (light!=lastLight || art!=lastArt)) {
                auto bg=Get<Border>(root,L"MusicBg");
                if (art.empty()) bg.Background(light ? mediaw::MakeBrush(255,243,243,243) : mediaw::MakeBrush(255,43,43,43));
                else {
                    BitmapImage image; image.DecodePixelType(DecodePixelType::Logical); image.DecodePixelWidth(24);
                    image.UriSource(Windows::Foundation::Uri(art));
                    ImageBrush brush; brush.ImageSource(image); brush.Stretch(Stretch::UniformToFill); bg.Background(brush);
                }
                Get<Border>(root,L"MusicBgTint").Background(light ? mediaw::MakeBrush(art.empty()?0:0xB0,255,255,255)
                                                                   : mediaw::MakeBrush(art.empty()?0:0x99,0,0,0));
                lastArt=art; lastLight=light;
            }
            std::wostringstream key; key<<cfg.family<<L','<<cfg.face.weight.Weight<<L','<<int(cfg.face.style)<<L','<<int(cfg.face.stretch)<<L','<<cfg.size<<L','<<cfg.karaoke<<L','<<light;
            // ivLyrics can resend the same timed lines after a seek.
            bool newLines = current!=lastSong && (!current || !lastSong ||
                current->uri!=lastSong->uri || current->synced!=lastSong->synced ||
                current->lines!=lastSong->lines);
            lastSong=current;
            if (newLines || key.str()!=signature) {
                panel.Children().Clear(); rows.clear(); signature=key.str(); tick=0;
            }
            RectangleGeometry clip=panel.Clip() ? panel.Clip() : RectangleGeometry();
            clip.Rect({0,0,float(width),float(height)}); if (!panel.Clip()) panel.Clip(clip);
            int count=current ? int(current->lines.size()) : 0;
            int index=-1; bool gap=false, idle=!play || !count;
            if (!idle) {
                auto& lines=current->lines;
                index=current->synced ? int(std::upper_bound(lines.begin(),lines.end(),now,
                    [](double t,Line const& l){return t<l.start;})-lines.begin())-1 : 0;
                double next=index+1<count ? lines[index+1].start : current->duration;
                double end=index<0 ? 0 : lines[index].end;
                bool marker = index>=0 && lines[index].marker;
                if (index<0 || marker) {
                    double start = marker ? lines[index].start : 0.;
                    if (next<=start && marker) next=lines[index].end;
                    gap=current->synced && (marker && lines[index].note ?
                        now>=start && now<next : IsLyricGap(now,start,next));
                } else if (current->synced && current->karaoke && lines[index].vocalEnd>=0 &&
                           (index+1==count || !lines[index+1].marker)) {
                    gap=IsLyricGap(now,lines[index].vocalEnd+2500.,next);
                }
                idle=(index<0 && !gap) || (index+1==count && !gap &&
                     (next>0 ? now>=next : end>=0 && now>=end));
            }
            // Even keys are lyric lines. An odd key is the break immediately after its line.
            constexpr int waiting=-3;
            int active=idle ? waiting : index*2+(gap?1:0);
            std::vector<int> visible;
            if (idle) visible.push_back(waiting);
            else {
                int first=std::max(0,index-cfg.previous+(gap?1:0));
                for(int i=first;i<count && i<=index+cfg.next;++i) visible.push_back(i*2);
                if(gap) visible.insert(std::lower_bound(visible.begin(),visible.end(),active),active);
            }
            bool scroll = tick && !idle && previousActive!=waiting && active!=previousActive;
            bool forward = active>previousActive;
            // Restrict the extra fading slot to adjacent rows during continuous playback.
            bool autoPush = scroll && forward && active-previousActive<=2 &&
                std::abs((now-previousPosition)-double(clock-tick))<100.;
            previousPosition=now;
            previousActive=active;
            double blend=tick ? 1-std::exp(-double(clock-tick)/145.) : 1;
            tick=clock;
            int extraTopLine = visible.front() - (visible.front()%2 ? 1 : 2);
            constexpr double rowSpacing = 3.;
            double y=0, center=0;
            std::map<int,double> positions;
            for(int id:visible) {
                auto [it,added]=rows.try_emplace(id); auto& row=it->second;
                if(added) {
                    if(id==waiting) {
                        auto label=Label(L"Waiting",cfg,light); label.FontSize(10); label.Opacity(.65);
                        row.host.Children().Append(label);
                    } else if(id%2) MakeWave(row,cfg,light);
                    else MakeLine(row,current->lines[id/2],cfg,light,current->synced);
                    panel.Children().Append(row.host);
                }
                row.host.Width(width); row.host.Measure({float(width),100000});
                double h=row.host.DesiredSize().Height;
                positions[id]=y; if(id==active) center=y+h*.5; y+=h+rowSpacing;
            }
            for(auto it=rows.begin();it!=rows.end();) {
                int id=it->first; auto& row=it->second;
                bool shown=positions.contains(id);
                double target=shown ? positions[id]+height*.5-center : id<active ? -row.host.DesiredSize().Height-4 : height+4;
                bool wave = !row.dots.empty();
                double stride = row.host.DesiredSize().Height + rowSpacing;
                if (shown) row.exitY.reset();
                else if (autoPush && row.lyric && id==extraTopLine && !row.exitY)
                    row.exitY = row.y-stride;
                if (row.exitY) target = *row.exitY;
                if (wave && !shown) target = row.y;
                bool finished = wave ? row.emphasis < .005 : idle || id==waiting || (row.opacity<.005 && std::abs(row.y-target)<1);
                if (autoPush && row.exitY && id<extraTopLine) finished=true;
                if(!shown && finished) {
                    uint32_t at; if(panel.Children().IndexOf(row.host,at)) panel.Children().RemoveAt(at);
                    it=rows.erase(it); continue;
                }
                double emphasis=id==active ? 1. : 0.;
                if(!row.placed) {
                    bool entering = scroll && row.lyric;
                    row.y = target;
                    if (entering) row.y = autoPush ? target+stride :
                        (forward ? height+4 : -row.host.DesiredSize().Height-4);
                    row.opacity = entering ? 0. : 1.;
                    row.emphasis=blend==1 ? emphasis : 0.; row.placed=true;
                }
                row.y+=(target-row.y)*blend; row.emphasis+=(emphasis-row.emphasis)*blend;
                Canvas::SetTop(row.host,row.y);
                if(row.lyric) {
                    row.opacity += ((shown ? 1. : 0.)-row.opacity)*blend;
                    row.host.Opacity(row.opacity*std::lerp(cfg.inactiveOpacity/100.,1.,row.emphasis));
                    if (row.emphasis < .005) row.emphasis = 0;
                    if (row.emphasis > .995) row.emphasis = 1;
                    if (row.paintedEmphasis != row.emphasis) {
                        row.paintedEmphasis = row.emphasis;
                        for (auto& segment : row.segments) {
                            if (row.emphasis <= .01 && segment.lastBounce != 0) BounceLetter(segment,now,cfg.size,0);
                            segment.base.Opacity(1.-.48*row.emphasis);
                            segment.ink.Opacity(row.emphasis);
                        }
                    }
                }
                if(!row.dots.empty()) row.host.Opacity(row.emphasis);
                if(wave || id==active || row.emphasis>.01) Paint(row,now,clock,cfg.size);
                ++it;
            }
        } catch (...) {}
    });
    auto loaded = std::make_shared<bool>(false);
    auto start=[loaded] {
        if (*loaded || g_stop) return;
        *loaded = true;
        { std::lock_guard guard(lock); ++loadedLyricViews; }
        EnsureTransport();
    };
    auto stop=[animation,loaded] {
        animation->Stop();
        if (!*loaded) return;
        *loaded = false;
        { std::lock_guard guard(lock); --loadedLyricViews; }
    };
    // Only the view follows Start visibility. LoadSettings and the configured
    // forwarding port own the background transport until the mod unloads.
    startvisibility::Bind(root,[animation,start,stop,loaded](bool active) {
        if (!active || g_stop) { stop(); return; }
        start();
        if (*loaded && !g_stop) animation->Start();
        else stop();
    });
    lifetime::TrackTile(root,stop);
}
} // namespace lyrics
// Direct actions used by the Quick Toggle tile. Queries run off the XAML thread.
namespace quicktoggle {
enum Action { Wifi, Bluetooth, Output, Night, Flight, Theme, Power, Bin, Mute, Count };
const wchar_t* const names[] = {L"Wi-Fi", L"Bluetooth", L"Audio output", L"Night light",
                                L"Airplane", L"Dark mode", L"Power plan", L"Recycle Bin", L"Mute"};
const wchar_t* const icons[] = {L"\uE701",L"\uE702",L"\uE767",L"\uE706",L"\uE709",L"\uE708",L"\uE945",L"\uE74D",L"\uE74F"};
struct State { bool active; std::wstring detail; bool enabled = true; };

static State RadioAction(Action a, bool change) {
    using namespace Windows::Devices::Radios;
    auto kind = a == Wifi ? RadioKind::WiFi : RadioKind::Bluetooth;
    std::vector<Radio> devices;
    bool on = false;
    for (auto radio : Radio::GetRadiosAsync().get()) {
        if (radio.Kind() != kind || radio.State() == RadioState::Disabled ||
            radio.State() == RadioState::Unknown) continue;
        devices.push_back(radio);
        on |= radio.State() == RadioState::On;
    }
    if (devices.empty()) return {false,L"Unavailable",false};
    if (change) {
        for (auto& radio : devices)
            if (radio.SetStateAsync(on ? RadioState::Off : RadioState::On).get() != RadioAccessStatus::Allowed)
                throw hresult_access_denied();
        on = !on;
    }
    return {on,on ? L"On" : L"Off"};
}

// Private Windows interfaces. Request the specific interface version before calling it.
struct RadioManager : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Supported(DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Instances(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetState(int*,int*,DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetState(int) = 0;
};
static State Airplane(bool change) {
    com_ptr<RadioManager> manager;
    check_hresult(CoCreateInstance(guid(L"{581333F6-28DB-41BE-BC7A-FF201F12F3F6}"),nullptr,CLSCTX_LOCAL_SERVER,
        guid(L"{DB3AFBFB-08E6-46C6-AA70-BF9A34C30AB7}"),manager.put_void()));
    int radios, switchState; DWORD reason;
    check_hresult(manager->GetState(&radios,&switchState,&reason));
    if (change) { radios = !radios; check_hresult(manager->SetState(radios)); }
    return {!radios,radios ? L"Off" : L"On"};
}
struct AudioPolicy : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(LPCWSTR, ERole) = 0;
};
static std::wstring DeviceId(IMMDevice* device) {
    LPWSTR id = nullptr;
    check_hresult(device->GetId(&id));
    std::wstring value(id); CoTaskMemFree(id); return value;
}
static State Audio(bool change) {
    com_ptr<IMMDeviceEnumerator> enumerator;
    check_hresult(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(enumerator.put())));
    com_ptr<IMMDevice> current;
    check_hresult(enumerator->GetDefaultAudioEndpoint(eRender,eConsole,current.put()));
    com_ptr<IMMDeviceCollection> devices;
    check_hresult(enumerator->EnumAudioEndpoints(eRender,DEVICE_STATE_ACTIVE,devices.put()));
    UINT count; check_hresult(devices->GetCount(&count));
    if (change && count > 1) {
        auto currentId = DeviceId(current.get());
        for (UINT i=0;i<count;++i) {
            com_ptr<IMMDevice> device;
            check_hresult(devices->Item(i,device.put()));
            if (DeviceId(device.get()) != currentId) continue;
            current = nullptr;
            check_hresult(devices->Item((i+1)%count,current.put()));
            auto id = DeviceId(current.get());
            com_ptr<AudioPolicy> policy;
            check_hresult(CoCreateInstance(guid(L"{870AF99C-171D-4F9E-AF0D-E63DF40C2BC9}"),nullptr,
                CLSCTX_ALL,guid(L"{F8679F50-850A-41CF-9C72-430F290290C8}"),policy.put_void()));
            for (auto role : {eConsole,eMultimedia,eCommunications})
                check_hresult(policy->SetDefaultEndpoint(id.c_str(),role));
            break;
        }
    }
    com_ptr<IPropertyStore> properties;
    check_hresult(current->OpenPropertyStore(STGM_READ,properties.put()));
    PROPVARIANT value{};
    check_hresult(properties->GetValue(PKEY_Device_FriendlyName,&value));
    std::wstring name = value.vt == VT_LPWSTR ? value.pwszVal : L"Audio output";
    PropVariantClear(&value);
    return {false,name,count > 1};
}
static State Plan(bool change) {
    GUID* scheme = nullptr;
    check_win32(PowerGetActiveScheme(nullptr,&scheme));
    GUID current = *scheme; LocalFree(scheme);
    std::vector<GUID> plans;
    for (ULONG index=0;;++index) {
        GUID id; DWORD size = sizeof(id);
        auto err = PowerEnumerate(nullptr,nullptr,nullptr,ACCESS_SCHEME,index,(BYTE*)&id,&size);
        if (err == ERROR_NO_MORE_ITEMS) break;
        check_win32(err); plans.push_back(id);
    }
    if (change && plans.size()>1) {
        auto it = std::find(plans.begin(),plans.end(),current);
        if (it == plans.end() || ++it == plans.end()) it = plans.begin();
        current = *it; check_win32(PowerSetActiveScheme(nullptr,&current));
    }
    wchar_t name[256]{}; DWORD bytes = sizeof(name);
    check_win32(PowerReadFriendlyName(nullptr,&current,nullptr,nullptr,(BYTE*)name,&bytes));
    return {false,name,plans.size()>1};
}
static State Appearance(bool change) {
    constexpr auto key = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    DWORD light=1, size=sizeof(light);
    auto err=RegGetValueW(HKEY_CURRENT_USER,key,L"AppsUseLightTheme",RRF_RT_REG_DWORD,nullptr,&light,&size);
    if (err != ERROR_FILE_NOT_FOUND) check_win32(err);
    if (change) {
        light=!light;
        for (auto name : {L"SystemUsesLightTheme",L"AppsUseLightTheme"})
            check_win32(RegSetKeyValueW(HKEY_CURRENT_USER,key,name,REG_DWORD,&light,sizeof(light)));
        DWORD_PTR result;
        SendMessageTimeoutW(HWND_BROADCAST,WM_SETTINGCHANGE,0,(LPARAM)L"ImmersiveColorSet",
                            SMTO_ABORTIFHUNG,100,&result);
    }
    return {!light,light ? L"Light" : L"Dark"};
}
static void AppendVarint(std::vector<BYTE>& bytes, uint64_t v) {
    while (v>=128) { bytes.push_back((v & 127)|128); v >>= 7; }
    bytes.push_back((BYTE)v);
}
static State NightLight(bool change) {
    // Windows 11 CloudStore CompactBinary v1. Reject unfamiliar envelopes.
    constexpr auto key=LR"(Software\Microsoft\Windows\CurrentVersion\CloudStore\Store\DefaultAccount\Current\default$windows.data.bluelightreduction.bluelightreductionstate\windows.data.bluelightreduction.bluelightreductionstate)";
    BYTE data[128]; DWORD size=sizeof(data);
    check_win32(RegGetValueW(HKEY_CURRENT_USER,key,L"Data",RRF_RT_REG_BINARY,nullptr,data,&size));
    const BYTE prefix[]={0x43,0x42,1,0,10,2,1,0,0x2a,6};
    if (size<25 || memcmp(data,prefix,sizeof(prefix))) throw hresult_invalid_argument();
    unsigned pos=sizeof(prefix), shift=0; uint64_t stamp=0;
    for (;;) {
        if (pos>=size || shift>56) throw hresult_invalid_argument();
        BYTE b=data[pos++]; stamp|=uint64_t(b&127)<<shift;
        if (!(b&128)) break;
        shift+=7;
    }
    const BYTE wrapper[]={0x2a,0x2b,0x0e}, header[]={0x43,0x42,1,0};
    if (pos+11>size || memcmp(data+pos,wrapper,3) || data[pos+3]!=size-pos-7 ||
        memcmp(data+pos+4,header,4) || memcmp(data+size-4,"\0\0\0",4))
        throw hresult_invalid_argument();
    unsigned field=pos+8;
    bool on=data[field]==0x10 && data[field+1]==0;
    if (on) field+=2;
    if (field+3<=size-4 && data[field]==0xd0 && data[field+1]==10 && data[field+2]==2) field+=3;
    if (field+2<size-4 && data[field]==0xc6 && data[field+1]==20) {
        field+=2;
        while (field<size-4 && (data[field++]&128)) {}
    }
    if (field!=size-4) throw hresult_invalid_argument();
    if (change) {
        FILETIME ft; GetSystemTimeAsFileTime(&ft);
        uint64_t now=(uint64_t(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
        std::vector<BYTE> inner(header,header+4);
        if (!on) inner.insert(inner.end(),{0x10,0});
        inner.insert(inner.end(),{0xd0,10,2,0xc6,20});
        AppendVarint(inner,now); inner.push_back(0);
        std::vector<BYTE> record(prefix,prefix+sizeof(prefix));
        AppendVarint(record,std::max<uint64_t>(stamp+1,now/10000000-11644473600ULL));
        record.insert(record.end(),wrapper,wrapper+3);
        record.push_back((BYTE)inner.size()); record.insert(record.end(),inner.begin(),inner.end());
        record.insert(record.end(),3,0);
        check_win32(RegSetKeyValueW(HKEY_CURRENT_USER,key,L"Data",REG_BINARY,record.data(),(DWORD)record.size()));
        on=!on;
    }
    return {on,on ? L"On" : L"Off"};
}
static State Run(Action a,bool change) {
    switch (a) {
    case Wifi: case Bluetooth: return RadioAction(a,change);
    case Output: return Audio(change);
    case Night: return NightLight(change);
    case Flight: return Airplane(change);
    case Theme: return Appearance(change);
    case Power: return Plan(change);
    case Mute: {
        com_ptr<IMMDeviceEnumerator> devices;
        check_hresult(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(devices.put())));
        com_ptr<IMMDevice> device;
        check_hresult(devices->GetDefaultAudioEndpoint(eRender,eConsole,device.put()));
        com_ptr<IAudioEndpointVolume> volume;
        check_hresult(device->Activate(__uuidof(IAudioEndpointVolume),CLSCTX_INPROC_SERVER,nullptr,volume.put_void()));
        BOOL muted;
        check_hresult(volume->GetMute(&muted));
        if (change) { muted=!muted; check_hresult(volume->SetMute(muted,nullptr)); }
        return {bool(muted),muted ? L"On" : L"Off"};
    }
    default:
        if (change) check_hresult(SHEmptyRecycleBinW(nullptr,nullptr,SHERB_NOCONFIRMATION|SHERB_NOPROGRESSUI|SHERB_NOSOUND));
        SHQUERYRBINFO info{sizeof(info)};
        check_hresult(SHQueryRecycleBinW(nullptr,&info));
        return {false,std::to_wstring(info.i64NumItems)+L" items",info.i64NumItems>0};
    }
}
static std::wstring Build() {
    return LR"(<Grid Background="#20888888" CornerRadius="8" BorderBrush="#10000000" BorderThickness="1"><Grid Name="Actions" Margin="5"/></Grid>)";
}
struct View {
    weak_ref<Grid> grid;
    bool busy=false;
    bool radioAccessGranted=false;
    Action pending=Count;
    ULONGLONG confirmUntil=0;
};
static void ShowSelection(Grid const& labels, std::wstring const& selected) {
    using namespace Media::Animation;
    auto caption=labels.Children().GetAt(0).as<TextBlock>();
    auto feedback=labels.Children().GetAt(1).as<TextBlock>();
    feedback.Text(selected);
    Storyboard fade;
    for (bool overlay : {false,true}) {
        DoubleAnimationUsingKeyFrames transition;
        bool smooth=g_smoothAnimation.load();
        auto keyAt=[&](int ms,double opacity) {
            DoubleKeyFrame key = smooth ? LinearDoubleKeyFrame().as<DoubleKeyFrame>()
                                         : DiscreteDoubleKeyFrame().as<DoubleKeyFrame>();
            key.KeyTime({std::chrono::milliseconds(ms)});
            key.Value(overlay ? opacity : 1-opacity);
            transition.KeyFrames().Append(key);
        };
        keyAt(0,0);
        if (!smooth) for(int t=16;t<180;t+=16) keyAt(t,t/180.);
        keyAt(180,1); keyAt(2580,1);
        if (!smooth) for(int t=16;t<220;t+=16) keyAt(2580+t,1-t/220.);
        keyAt(2800,0);
        Storyboard::SetTarget(transition,overlay ? feedback : caption);
        Storyboard::SetTargetProperty(transition,L"Opacity");
        fade.Children().Append(transition);
    }
    fade.Begin();
}
static fire_and_forget Refresh(std::shared_ptr<View> view, Action action=Count) {
    lifetime::Operation operationGuard;
    if (g_stop) co_return;
    if (view->busy) {
        if (action!=Count) view->pending=action;
        co_return;
    }
    view->busy=true;
    try {
        apartment_context ui;
        bool failed=false;
        if ((action==Wifi || action==Bluetooth) && !view->radioAccessGranted) {
            using namespace Windows::Devices::Radios;
            try { view->radioAccessGranted=(co_await Radio::RequestAccessAsync())==RadioAccessStatus::Allowed; }
            catch (...) {}
            failed=!view->radioAccessGranted;
        }
        co_await resume_background();
        State states[Count];
        if (action!=Count && !failed) try { Run(action,true); } catch (...) { failed=true; }
        for (int i=0;i<Count;++i) {
            try { states[i]=Run((Action)i,false); }
            catch (...) { states[i]={false,L"Unavailable",false}; }
        }
        co_await ui;
        if (auto grid=view->grid.get(); grid && startvisibility::visible) for (int i=0;i<Count;++i) {
            auto button=grid.Children().GetAt(i).as<Button>();
            auto stack=button.Content().as<StackPanel>();
            auto badge=stack.Children().GetAt(0).as<Border>();
            auto labels=stack.Children().GetAt(1).as<Grid>();
            auto label=labels.Children().GetAt(0).as<TextBlock>();
            auto& state=states[i];
            bool confirm=i==Bin && GetTickCount64()<view->confirmUntil;
            std::wstring detail=std::wstring(names[i])+L" — "+state.detail;
            if (failed && i==action) detail=L"Could not change "+std::wstring(names[i]);
            if (confirm) detail=L"Click again to empty Recycle Bin";
            badge.Child().as<FontIcon>().Glyph(confirm ? L"\uE8FB" : icons[i]);
            label.Text(confirm ? L"Empty bin?" : names[i]);
            button.IsEnabled(state.enabled);
            if (i==action && !failed && (action==Output || action==Power)) ShowSelection(labels,state.detail);
            auto fill=Media::SolidColorBrush(state.active ?
                Windows::UI::ViewManagement::UISettings().GetColorValue(Windows::UI::ViewManagement::UIColorType::Accent) :
                Windows::UI::Color{55,128,128,128});
            badge.Tag(fill);
            bool square=grid.ColumnDefinitions().Size()==3;
            badge.Background(square ? nullptr : fill);
            button.Background(square ? fill : Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
            Automation::AutomationProperties::SetName(button,detail);
            ToolTipService::SetToolTip(button,box_value(hstring(detail)));
        }
    } catch (...) {}
    view->busy=false;
    auto pending=view->pending;
    view->pending=Count;
    if (pending!=Count && view->grid.get()) Refresh(view,pending);
}
static void ArrangeQuickToggles(Grid const& grid,double width,double height) {
    bool wide=width>1.5*kTile, tall=height>1.5*kTile, square=wide && tall;
    int visible=square ? Count : wide || tall ? 8 : 4;
    int cols=square ? 3 : wide ? 4 : 2, rows=visible/cols;
    grid.ColumnDefinitions().Clear(); grid.RowDefinitions().Clear();
    for (int i=0;i<cols;++i) grid.ColumnDefinitions().Append(ColumnDefinition());
    for (int i=0;i<rows;++i) grid.RowDefinitions().Append(RowDefinition());
    const double cellWidth=width/cols, cellHeight=height/rows;
    const double side=std::max(1.0,square ? std::min(cellWidth,cellHeight)-8 : std::min({cellWidth-4,cellHeight-22,46.0}));
    for (int i=0;i<Count;++i) {
        auto button=grid.Children().GetAt(i).as<Button>();
        button.Visibility(i<visible ? Visibility::Visible : Visibility::Collapsed);
        if (i>=visible) continue;
        Grid::SetColumn(button,i%cols); Grid::SetRow(button,i/cols);
        auto stack=button.Content().as<StackPanel>();
        auto badge=stack.Children().GetAt(0).as<Border>();
        auto labels=stack.Children().GetAt(1).as<Grid>();
        if (square) button.ClearValue(Control::BorderThicknessProperty());
        else button.BorderThickness({0,0,0,0});
        button.Width(square ? side : std::max(1.0,cellWidth-2));
        button.Height(square ? side : side+22);
        button.CornerRadius({7,7,7,7});
        double diameter=square ? 22 : side;
        badge.Width(diameter); badge.Height(diameter);
        double r=diameter/2;
        badge.CornerRadius({r,r,r,r});
        auto fill=badge.Tag().try_as<Media::SolidColorBrush>();
        badge.Background(square ? nullptr : fill);
        button.Background(square ? fill : Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
        labels.Width(std::max(1.0,button.Width()-(square ? 4 : 0)));
        labels.Margin({0,square ? 6.0 : 3.0,0,0});
    }
}
static void Wire(FrameworkElement const& el) {
    auto grid=el.FindName(L"Actions").as<Grid>();
    auto view=std::make_shared<View>(); view->grid=make_weak(grid);
    for (int i=0;i<Count;++i) {
        Button b; b.MinWidth(0); b.MinHeight(0); b.Padding({0,0,0,0}); b.IsEnabled(false);
        b.HorizontalAlignment(HorizontalAlignment::Center); b.VerticalAlignment(VerticalAlignment::Center);
        StackPanel stack;
        FontIcon icon; icon.FontFamily(Media::FontFamily(L"Segoe MDL2 Assets")); icon.Glyph(icons[i]); icon.FontSize(16);
        Border badge; badge.HorizontalAlignment(HorizontalAlignment::Center); badge.Child(icon);
        Grid labels;
        for (bool overlay : {false,true}) {
            TextBlock label;
            label.FontSize(11); label.TextAlignment(TextAlignment::Center);
            label.TextTrimming(TextTrimming::CharacterEllipsis);
            if (overlay) label.Opacity(0); else label.Text(names[i]);
            labels.Children().Append(label);
        }
        stack.Children().Append(badge); stack.Children().Append(labels); b.Content(stack);
        WIDGET_EVENT(b, Click)([view,i](auto const& sender,auto&&) {
            if (i==Bin && GetTickCount64()>=view->confirmUntil) {
                view->confirmUntil=GetTickCount64()+4000;
                auto b=sender.template as<Button>();
                b.Content().template as<StackPanel>().Children().GetAt(0).template as<Border>().Child().template as<FontIcon>().Glyph(L"\uE8FB");
                Automation::AutomationProperties::SetName(b,L"Click again to empty Recycle Bin");
                ToolTipService::SetToolTip(b,box_value(L"Click again to empty Recycle Bin"));
                return;
            }
            view->confirmUntil=0;
            Refresh(view,(Action)i);
        });
        grid.Children().Append(b);
    }
    WIDGET_EVENT(grid, SizeChanged)([](Windows::Foundation::IInspectable const& sender,SizeChangedEventArgs const& e) {
        quicktoggle::ArrangeQuickToggles(sender.as<Grid>(),e.NewSize().Width,e.NewSize().Height);
    });
    DispatcherTimer timer; timer.Interval(std::chrono::seconds(4));
    startvisibility::Poll(grid,timer,[view]{Refresh(view);});
    WIDGET_EVENT(grid, Unloaded)([view](auto&&,auto&&){view->confirmUntil=0;});
}
} // namespace quicktoggle

static void WireWidgetMenu(Button const& button, MenuFlyout const& menu);

static void StyleEmptyLabel(TextBlock const& empty) {
    lyrics::Settings cfg;
    { std::lock_guard guard(lyrics::lock); cfg=lyrics::settings; }
    empty.FontFamily(Media::FontFamily(cfg.family));
    empty.FontWeight(cfg.face.weight);
    empty.FontStyle(cfg.face.style);
    empty.FontStretch(cfg.face.stretch);
    auto tint=[](FrameworkElement const& element) {
        auto shade=element.ActualTheme()==ElementTheme::Light ? 26 : 255;
        element.as<TextBlock>().Foreground(mediaw::MakeBrush(255,shade,shade,shade));
    };
    tint(empty);
    WIDGET_EVENT(empty, ActualThemeChanged)([tint](FrameworkElement const& sender,auto&&){ tint(sender); });
}

static std::wstring HeaderTrashButton(const wchar_t* name, const wchar_t* action, bool topAligned) {
    std::wstring x = L"<Button Name=\"";
    x += name;
    x += L"\" AutomationProperties.Name=\"" + std::wstring(action) + L"\" ToolTipService.ToolTip=\"" + action + L"\"";
    x += topAligned ? LR"X( VerticalAlignment="Top" Margin="0,-3,0,0")X"
                    : LR"X( VerticalAlignment="Center")X";
    return x + LR"X( HorizontalAlignment="Right" Width="22" Height="22" MinWidth="0" MinHeight="0"
 Padding="0" CornerRadius="4" BorderThickness="0" Background="Transparent" IsEnabled="False">
 <Button.Resources>
  <SolidColorBrush xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" x:Key="ButtonBackgroundDisabled" Color="Transparent"/>
 </Button.Resources>
 <FontIcon FontFamily="Segoe Fluent Icons" Glyph="&#xE74D;" FontSize="13"
  Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}"/>
</Button>)X";
}

// Animate the occupied width as well as opacity so adjacent actions move with it.
static void ToggleWidgetAction(FrameworkElement const& element, bool visible,
                               bool horizontal, double extent) {
    using namespace Media::Animation;
    const bool wasVisible=element.Visibility()==Visibility::Visible;
    if (wasVisible==visible && element.IsHitTestVisible()==visible) return;
    const double from=wasVisible ? element.Opacity() : 0.0;
    const double size=wasVisible ? (horizontal ? element.Width() : element.Height()) : 0.0;
    element.IsHitTestVisible(visible);
    element.Opacity(visible ? 1.0 : 0.0);
    if (horizontal) element.Width(visible ? extent : 0.0);
    else element.Height(visible ? extent : 0.0);
    if (!element.IsLoaded() || !g_smoothAnimation) {
        Show(element,visible);
        return;
    }
    Show(element,true);
    Storyboard story;
    auto fade=WidgetTween(from,visible ? 1.0 : 0.0,180,WidgetCurve::Linear,true);
    auto resize=WidgetTween(size,visible ? extent : 0.0,210,WidgetCurve::InOut,true);
    Storyboard::SetTarget(fade,element);
    Storyboard::SetTargetProperty(fade,L"Opacity");
    Storyboard::SetTarget(resize,element);
    Storyboard::SetTargetProperty(resize,horizontal ? L"Width" : L"Height");
    story.Children().Append(fade);
    story.Children().Append(resize);
    if (!visible) {
        WIDGET_EVENT(story,Completed)([weak=make_weak(element)](auto&&,auto&&){
            if (auto el=weak.get(); el && !el.IsHitTestVisible()) Show(el,false);
        });
    }
    story.Begin();
}

static void SetTrashVisible(Button const& button, bool visible) {
    if (button.IsEnabled()==visible) return;
    button.IsEnabled(visible);
    ToggleWidgetAction(button,visible,true,22);
}

// The shell exposes pin state through WindowsUdk. Use its versioned interface IDs
// and retain public clipboard functionality when the shell contract is unavailable.
namespace clipboardhistory {
struct ShellItem : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
};
struct ShellItemInterface {};
}
namespace winrt::impl {
template<> struct category<clipboardhistory::ShellItem> { using type = class_category; };
template<> struct category<clipboardhistory::ShellItemInterface> { using type = interface_category; };
template<> struct default_interface<clipboardhistory::ShellItem> { using type = clipboardhistory::ShellItemInterface; };
template<> inline constexpr auto& name_v<clipboardhistory::ShellItem> = L"WindowsUdk.ApplicationModel.DataTransfer.ClipboardHistoryItem";
template<> inline constexpr guid guid_v<clipboardhistory::ShellItemInterface>{0x38408219,0xbb82,0x5c3d,{0x80,0x3e,0x2a,0x99,0x0f,0x51,0x08,0x5f}};
}
namespace clipboardhistory {
using namespace Windows::ApplicationModel::DataTransfer;
using Windows::Foundation::IAsyncAction;
using Windows::Foundation::IAsyncOperation;
using ShellItems = Windows::Foundation::Collections::IVectorView<ShellItem>;

struct ShellItemAbi : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Id(GUID*) = 0;
    virtual HRESULT STDMETHODCALLTYPE DateCopied(INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Origin(int*) = 0;
    virtual HRESULT STDMETHODCALLTYPE DataPackage(void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsPinned(bool*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CanPinUnpin(bool*) = 0;
};
struct ShellHistory : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Items(void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Select(GUID,int,void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Delete(GUID,bool,bool,void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Pin(GUID,void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Unpin(GUID,void**) = 0;
};
struct ShellStatics : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE IsSupported(bool*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Current(ShellHistory**) = 0;
};
static com_ptr<ShellHistory> OpenShell() {
    constexpr GUID iid{0x00350444,0xd4af,0x581c,{0x93,0x04,0x5e,0x6f,0xca,0x39,0x29,0x89}};
    com_ptr<ShellStatics> factory;
    com_ptr<ShellHistory> shell;
    hstring name(L"WindowsUdk.ApplicationModel.DataTransfer.ClipboardHistory");
    if (SUCCEEDED(WINRT_IMPL_RoGetActivationFactory(get_abi(name),iid,factory.put_void())))
        factory->Current(shell.put());
    return shell;
}

static std::wstring Build() {
    return LR"X(<Border Background="#20888888" BorderThickness="1" BorderBrush="#10000000" CornerRadius="8" Padding="6"><Grid>
<Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="*"/></Grid.RowDefinitions>
<Grid Height="22" Margin="2,0,0,6"><TextBlock Text="Clipboard" FontSize="13" FontWeight="SemiBold" VerticalAlignment="Center"/>)X" + HeaderTrashButton(L"Clear",L"Clear clipboard history",false) + LR"X(</Grid>
<Grid Grid.Row="1" Name="HistoryViewport"><ScrollViewer HorizontalScrollBarVisibility="Disabled" VerticalScrollBarVisibility="Auto"><StackPanel Name="Cards" Spacing="6"/></ScrollViewer></Grid>
<TextBlock Grid.RowSpan="2" Name="ClipboardEmpty" Text="Empty" FontSize="10" Opacity="0.65"
 HorizontalAlignment="Center" VerticalAlignment="Center" Visibility="Collapsed" IsHitTestVisible="False"/>
<TextBlock Grid.Row="1" Name="Status" Text="Loading clipboard history…" FontSize="12" TextWrapping="Wrap" IsHitTestVisible="False"/></Grid></Border>)X";
}
static const wchar_t* cardMarkup = LR"X(<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Height="78" CornerRadius="6">
<Button Name="Delete" Content="&#xE74D;" FontFamily="Segoe Fluent Icons" Width="54" HorizontalAlignment="Right" VerticalAlignment="Stretch" Visibility="Collapsed" AutomationProperties.Name="Delete" ToolTipService.ToolTip="Delete"/>
<Grid Name="Face" CornerRadius="6" Background="{ThemeResource SystemControlBackgroundChromeMediumLowBrush}">
<Grid.RenderTransform><TranslateTransform/></Grid.RenderTransform>
<Button Name="Select" Background="#18888888" HorizontalAlignment="Stretch" VerticalAlignment="Stretch" HorizontalContentAlignment="Stretch" VerticalContentAlignment="Center" Padding="9,4,36,4"><Grid><TextBlock Name="Preview" Text="Clipboard item" FontSize="13" MaxLines="3" TextWrapping="Wrap" TextTrimming="CharacterEllipsis"/><Image Name="Thumbnail" MaxHeight="68" HorizontalAlignment="Left" Stretch="Uniform"/></Grid></Button>
<Button Name="More" Content="&#xE712;" AutomationProperties.Name="More options" ToolTipService.ToolTip="More options" HorizontalAlignment="Right" VerticalAlignment="Top" Margin="2" Width="30" Height="30" MinWidth="0" MinHeight="0" Padding="0" FontSize="13" FontFamily="Segoe Fluent Icons" Background="Transparent" BorderThickness="0"/>
<Button Name="Pin" HorizontalAlignment="Right" VerticalAlignment="Bottom" Margin="2" Width="30" Height="30" MinWidth="0" MinHeight="0" Padding="0" FontSize="14" FontFamily="Segoe Fluent Icons" Background="Transparent" BorderThickness="0" Visibility="Collapsed"/>
 </Grid><Border Name="HoverOutline" CornerRadius="6" BorderThickness="1" BorderBrush="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity="0" IsHitTestVisible="False"/></Grid>)X";

struct View {
    weak_ref<FrameworkElement> root;
    com_ptr<ShellHistory> shell;
    Clipboard::HistoryChanged_revoker history;
    Clipboard::HistoryEnabledChanged_revoker enabled;
    bool active = false;
    bool pending = false;
    bool busy = false;
    unsigned generation = 0;
};
static void Status(std::shared_ptr<View> const& view, const wchar_t* message, bool empty=false) {
    if (auto root = view->root.get()) {
        Show(Get<TextBlock>(root,L"ClipboardEmpty"),empty);
        auto label = root.FindName(L"Status").as<TextBlock>();
        label.Text(message);
        label.Visibility(*message ? Visibility::Visible : Visibility::Collapsed);
    }
}
static fire_and_forget Refresh(std::shared_ptr<View> view);
struct PinState { GUID id{}; bool pinned = false, allowed = false; };

static fire_and_forget TogglePin(std::shared_ptr<View> view, PinState pin) {
    lifetime::Operation operationGuard;
    if (g_stop) co_return;
    try {
        Windows::Foundation::IInspectable operation{nullptr};
        check_hresult(pin.pinned ? view->shell->Unpin(pin.id,put_abi(operation))
                                 : view->shell->Pin(pin.id,put_abi(operation)));
        co_await operation.as<IAsyncAction>();
        Refresh(view);
    } catch (...) { Status(view,L"Could not change this pin."); }
}

static fire_and_forget LoadPreview(Grid card, DataPackageView content) {
    lifetime::Operation operationGuard;
    if (g_stop) co_return;
    try {
        auto text = card.FindName(L"Preview").as<TextBlock>();
        if (content.Contains(StandardDataFormats::Bitmap())) {
            auto bitmap = co_await content.GetBitmapAsync();
            auto stream = co_await bitmap.OpenReadAsync();
            Media::Imaging::BitmapImage source;
            source.DecodePixelHeight(136);
            co_await source.SetSourceAsync(stream);
            card.FindName(L"Thumbnail").as<Image>().Source(source);
            text.Visibility(Visibility::Collapsed);
            Automation::AutomationProperties::SetName(card.FindName(L"Select").as<Button>(),L"Clipboard image");
        } else if (content.Contains(StandardDataFormats::Text())) {
            auto value = co_await content.GetTextAsync();
            size_t length = (std::min<size_t>)(value.size(),512);
            if (length < value.size() && IS_HIGH_SURROGATE(value[length-1])) --length;
            // A truncated view has no trailing NUL for a borrowed WinRT string.
            text.Text(length == value.size() ? value : hstring(value.c_str(), static_cast<uint32_t>(length)));
        }
    } catch (...) {}
}

static Grid MakeListCard(bool allowed, bool pinned) {
    auto card = Markup::XamlReader::Load(cardMarkup).as<Grid>();
    auto face = card.FindName(L"Face").as<Grid>();
    auto remove = card.FindName(L"Delete").as<Button>();
    auto more = card.FindName(L"More").as<Button>();
    auto button = card.FindName(L"Pin").as<Button>();
    auto outline = card.FindName(L"HoverOutline").as<Border>();
    WIDGET_EVENT(card, PointerEntered)([outline](auto&&,auto&&){ outline.Opacity(1); });
    WIDGET_EVENT(card, PointerExited)([outline](auto&&,auto&&){ outline.Opacity(0); });
    if (allowed || pinned) {
        button.Visibility(Visibility::Visible);
        button.IsEnabled(allowed);
        if (pinned) {
            button.Content(Markup::XamlReader::Load(LR"X(<Path xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Width="14" Height="14" Stretch="Uniform" Fill="{ThemeResource SystemControlForegroundBaseHighBrush}" Data="M 8,1 L 15,8 L 13,9 L 12,8 L 9,11 L 9,13 L 8,14 L 5,11 L 1,15 L 0,15 L 4,10 L 2,8 L 3,7 L 5,7 L 8,4 L 7,3 Z"/>)X"));
        } else {
            button.Content(box_value(hstring(L"\xE718")));
        }
        auto name = pinned ? L"Unpin" : L"Pin";
        Automation::AutomationProperties::SetName(button,name);
        ToolTipService::SetToolTip(button,box_value(hstring(name)));
    }
    auto transform = face.RenderTransform().as<Media::TranslateTransform>();
    WIDGET_EVENT(more, Click)([remove,transform](auto&&,auto&&){
        using namespace Media::Animation;
        bool open = remove.Visibility() == Visibility::Collapsed;
        remove.Visibility(open ? Visibility::Visible : Visibility::Collapsed);
        auto slide=WidgetTween(transform.X(),open ? -58.0 : 0.0,160,WidgetCurve::Out);
        Storyboard::SetTarget(slide,transform);
        Storyboard::SetTargetProperty(slide,L"X");
        Storyboard story; story.Children().Append(slide); story.Begin();
    });
    return card;
}

static Grid MakeCard(std::shared_ptr<View> const& view, ClipboardHistoryItem const& item, PinState pin) {
    auto card = MakeListCard(pin.allowed,pin.pinned);
    WIDGET_EVENT(card.FindName(L"Pin").as<Button>(), Click)([view,pin](auto&&,auto&&){ TogglePin(view,pin); });
    auto remove = card.FindName(L"Delete").as<Button>();
    WIDGET_EVENT(remove, Click)([view,item](auto&&,auto&&){
        try { if (Clipboard::DeleteItemFromHistory(item)) { Refresh(view); return; } } catch (...) {}
        Status(view,L"Could not delete this clip.");
    });
    WIDGET_EVENT(card.FindName(L"Select").as<Button>(), Click)([view,item](auto&&,auto&&){
        try { if (Clipboard::SetHistoryItemAsContent(item)==SetHistoryItemAsContentStatus::Success) return; } catch (...) {}
        Status(view,L"Could not select this clip.");
    });
    LoadPreview(card,item.Content());
    return card;
}

static fire_and_forget Refresh(std::shared_ptr<View> view) {
    lifetime::Operation operationGuard;
    if (g_stop) co_return;
    if (!view->active) co_return;
    if (view->busy) { view->pending=true; co_return; }
    view->pending=false;
    view->busy = true;
    auto generation = view->generation;
    try {
        auto history = co_await Clipboard::GetHistoryItemsAsync();
        std::map<std::wstring,PinState> pins;
        if (view->shell && history.Status()==ClipboardHistoryItemsResultStatus::Success) try {
            IAsyncOperation<ShellItems> operation{nullptr};
            check_hresult(view->shell->Items(put_abi(operation)));
            auto items = co_await operation;
            for (auto const& item : items) {
                auto abi = static_cast<ShellItemAbi*>(get_abi(item));
                PinState pin;
                check_hresult(abi->Id(&pin.id));
                check_hresult(abi->IsPinned(&pin.pinned));
                check_hresult(abi->CanPinUnpin(&pin.allowed));
                wchar_t key[40]; StringFromGUID2(pin.id,key,40);
                pins.emplace(key,pin);
            }
        } catch (...) {}
        auto root = view->root.get();
        if (generation == view->generation && root && root.IsLoaded() && startvisibility::visible) {
            auto viewport = root.FindName(L"HistoryViewport").as<Grid>();
            auto rows = root.FindName(L"Cards").as<StackPanel>().Children();
            std::map<hstring,float> previousY;
            for (auto const& row : rows) {
                auto card = row.as<Grid>();
                previousY.emplace(unbox_value<hstring>(card.Tag()),
                    card.TransformToVisual(viewport).TransformPoint({0,0}).Y);
            }
            bool changed = false;
            unsigned index = 0;
            if (history.Status()==ClipboardHistoryItemsResultStatus::Success) for (auto const& item : history.Items()) {
                auto id = item.Id();
                std::wstring normalized(id);
                if (!normalized.empty() && normalized.front()!=L'{') normalized = L"{" + normalized + L"}";
                GUID guid{}; PinState pin;
                if (SUCCEEDED(CLSIDFromString(normalized.c_str(),&guid))) {
                    wchar_t key[40]; StringFromGUID2(guid,key,40);
                    if (auto it=pins.find(key); it!=pins.end()) pin=it->second;
                }
                auto tag = std::wstring(id) + (pin.pinned ? L"/p" : L"/u") + (pin.allowed ? L"+" : L"-");
                // Keep unchanged controls to preserve focus and an open action menu.
                unsigned found=index;
                for (;found<rows.Size();++found)
                    if (unbox_value<hstring>(rows.GetAt(found).as<Grid>().Tag())==tag) break;
                if (found!=index || found==rows.Size()) {
                    Grid card{nullptr};
                    if (found<rows.Size()) { card=rows.GetAt(found).as<Grid>(); rows.RemoveAt(found); }
                    else { card=MakeCard(view,item,pin); card.Tag(box_value(hstring(tag))); }
                    rows.InsertAt(index,card);
                    changed = true;
                }
                ++index;
            }
            changed = changed || rows.Size()>index;
            while (rows.Size()>index) rows.RemoveAtEnd();
            if (changed && index && !previousY.empty()) {
                using namespace Media::Animation;
                viewport.UpdateLayout();
                Storyboard movement;
                for (auto const& row : rows) {
                    auto card = row.as<Grid>();
                    auto old = previousY.find(unbox_value<hstring>(card.Tag()));
                    if (old == previousY.end()) continue;
                    auto transform = card.RenderTransform().try_as<Media::TranslateTransform>();
                    double y = card.TransformToVisual(viewport).TransformPoint({0,0}).Y;
                    double delta = old->second - y;
                    if (std::abs(delta)<0.5) continue;
                    if (transform) delta += transform.Y();
                    else { transform = Media::TranslateTransform(); card.RenderTransform(transform); }
                    double height = viewport.ActualHeight();
                    auto slide=WidgetTween(std::clamp(delta,-height,height),0,250,WidgetCurve::Out);
                    Storyboard::SetTarget(slide,transform); Storyboard::SetTargetProperty(slide,L"Y");
                    movement.Children().Append(slide);
                }
                if (movement.Children().Size()) movement.Begin();
            }
            SetTrashVisible(Get<Button>(root,L"Clear"),index!=0);
            if (index || history.Status()==ClipboardHistoryItemsResultStatus::Success)
                Status(view,L"",index==0);
            else
                Status(view,history.Status()==ClipboardHistoryItemsResultStatus::ClipboardHistoryDisabled ?
                    L"Turn on clipboard history in Windows settings." : L"Clipboard history is unavailable.");
        }
    } catch (...) {
        if (generation == view->generation) Status(view,L"Clipboard history is unavailable.");
    }
    view->busy=false;
    if (view->pending && view->active && !g_stop) Refresh(view);
}

static void Wire(FrameworkElement const& root) {
    auto view=std::make_shared<View>();
    view->root=make_weak(root);
    view->shell=OpenShell();
    StyleEmptyLabel(Get<TextBlock>(root,L"ClipboardEmpty"));
    auto viewport = root.FindName(L"HistoryViewport").as<Grid>();
    auto visual = Hosting::ElementCompositionPreview::GetElementVisual(viewport);
    visual.Clip(visual.Compositor().CreateInsetClip());
    MenuFlyout menu;
    MenuFlyoutItem confirm, cancel;
    confirm.Text(L"Clear clipboard history");
    cancel.Text(L"Cancel");
    WIDGET_EVENT(confirm, Click)([view](auto&&,auto&&){
        try { if (Clipboard::ClearHistory()) { Refresh(view); return; } } catch (...) {}
        Status(view,L"Could not clear clipboard history.");
    });
    menu.Items().Append(confirm);
    menu.Items().Append(cancel);
    Show(Get<Button>(root,L"Clear"),false);
    WireWidgetMenu(Get<Button>(root,L"Clear"),menu);
    startvisibility::Bind(root,[view,dispatcher=root.Dispatcher()](bool active) {
        view->active=active;
        ++view->generation;
        if (!active) {
            view->history.revoke();
            view->enabled.revoke();
            view->pending=false;
            return;
        }
        auto notify=[dispatcher,weak=std::weak_ptr<View>(view),generation=view->generation](auto&&,auto&&) {
            if (g_stop) return;
            try {
                dispatcher.RunAsync(CoreDispatcherPriority::Low,[weak,generation] {
                    auto owner=weak.lock();
                    if (!g_stop && owner && owner->active && generation==owner->generation)
                        Refresh(owner);
                });
            } catch (...) {}
        };
        try { view->history=Clipboard::HistoryChanged(winrt::auto_revoke,notify); }
        catch (...) { Wh_Log(L"Clipboard history notifications unavailable"); }
        try { view->enabled=Clipboard::HistoryEnabledChanged(winrt::auto_revoke,notify); }
        catch (...) { Wh_Log(L"Clipboard history setting notifications unavailable"); }
        Refresh(view);
    });
    WIDGET_EVENT(root, Unloaded)([](auto const& sender,auto&&){
        sender.template as<FrameworkElement>().FindName(L"Cards").template as<StackPanel>().Children().Clear();
        auto clear=Get<Button>(sender.template as<FrameworkElement>(),L"Clear");
        clear.IsEnabled(false);
        Show(clear,false);
    });
}
} // namespace clipboardhistory

namespace widgetstorage {
static Windows::Data::Json::JsonArray Read(PCWSTR file, size_t capacity) {
    using Windows::Data::Json::JsonArray;
    std::string bytes;
    if (!PersonalFolder().Read(file, capacity * 4, bytes, true)) return JsonArray{};
    auto json = winrt::to_hstring(bytes);
    if (json.size() >= capacity || winrt::to_string(json) != bytes)
        throw std::runtime_error("Invalid widget text");
    return JsonArray::Parse(json);
}

static bool Write(PCWSTR file, const winrt::hstring& json) {
    try {
        auto bytes = winrt::to_string(json);
        if (winrt::to_hstring(bytes) != json) return false;
        PersonalFolder().Write(file, bytes.data(), bytes.size());
        return true;
    } catch (...) {
        return false;
    }
}
} // namespace widgetstorage

namespace notes {
using namespace Windows::Data::Json;

static std::wstring Build() {
    std::wstring markup = LR"X(<Border Background="#20888888" CornerRadius="8" Padding="8"><Grid>
<Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="*"/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
<TextBlock Text="Notes" FontSize="13" FontWeight="SemiBold" VerticalAlignment="Center" Margin="2,0"/>
<StackPanel Orientation="Horizontal" HorizontalAlignment="Right">)X";
    auto action = [&](const wchar_t* name, const wchar_t* glyph, const wchar_t* label, bool visible) {
        markup += std::wstring(L"<Button Name='") + name + L"' Content='" + glyph +
            L"' AutomationProperties.Name='" + label + L"' ToolTipService.ToolTip='" + label +
            L"' Visibility='" + (visible ? L"Visible" : L"Collapsed") +
            L"' Width='24' Height='24' MinWidth='0' MinHeight='0' Padding='0' CornerRadius='4' BorderThickness='0' Background='Transparent' FontFamily='Segoe Fluent Icons' FontSize='12'/>";
    };
    action(L"Add", L"&#xE710;", L"Add note", true);
    markup += HeaderTrashButton(L"ClearNotes",L"Delete all notes",false);
    action(L"Save", L"&#xE73E;", L"Save note", false);
    action(L"Discard", L"&#xE733;", L"Discard changes", false);
    return markup + LR"X(</StackPanel>
<Grid Name="List" Grid.Row="1" Margin="0,4,0,0"><ScrollViewer HorizontalScrollBarVisibility="Disabled" VerticalScrollBarVisibility="Auto"><StackPanel Name="Cards" Spacing="6"/></ScrollViewer>
</Grid>
<TextBlock Grid.RowSpan="3" Name="Empty" Text="Empty" FontSize="10" Opacity="0.65" HorizontalAlignment="Center" VerticalAlignment="Center" IsHitTestVisible="False" Visibility="Collapsed"/>
<TextBox Name="Editor" Grid.Row="1" Margin="0,4,0,0" AcceptsReturn="True" TextWrapping="Wrap" PlaceholderText="Write a note" VerticalContentAlignment="Top" Visibility="Collapsed"/>
<TextBlock Grid.Row="2" Name="Error" FontSize="12" TextWrapping="Wrap" Visibility="Collapsed"/></Grid></Border>)X";
}

struct Note { hstring text; bool pinned; };
struct View {
    weak_ref<FrameworkElement> root;
    std::vector<Note> notes;
    size_t editing = 0;
    std::optional<bool> hadNotes;
};

static void Edit(std::shared_ptr<View> const& view, size_t index, bool open) {
    auto root = view->root.get();
    if (!root) return;
    for (auto name : {L"Save", L"Discard", L"Editor"})
        root.FindName(name).as<UIElement>().Visibility(open ? Visibility::Visible : Visibility::Collapsed);
    for (auto name : {L"Add", L"List"})
        root.FindName(name).as<UIElement>().Visibility(open ? Visibility::Collapsed : Visibility::Visible);
    Show(Get<TextBlock>(root,L"Empty"), !open && view->notes.empty());
    Show(Get<Button>(root,L"ClearNotes"), !open && !view->notes.empty());
    root.FindName(L"Error").as<TextBlock>().Visibility(Visibility::Collapsed);
    auto editor = root.FindName(L"Editor").as<TextBox>();
    view->editing = index;
    editor.Text(open && index < view->notes.size() ? view->notes[index].text : hstring());
    if (open) editor.Focus(FocusState::Programmatic);
}

static constexpr size_t capacity = 131072;
static bool Store(std::shared_ptr<View> const& view, std::vector<Note> next) {
    JsonArray entries;
    for (auto const& note : next) {
        JsonObject obj;
        obj.Insert(L"text", JsonValue::CreateStringValue(note.text));
        obj.Insert(L"pinned", JsonValue::CreateBooleanValue(note.pinned));
        entries.Append(obj);
    }
    auto data = entries.Stringify();
    if (data.size() < capacity && widgetstorage::Write(L"notes.json", data)) {
        view->notes = std::move(next);
        return true;
    }
    if (auto root = view->root.get()) {
        auto label = root.FindName(L"Error").as<TextBlock>();
        label.Text(data.size() >= capacity ? L"Notes storage is full." : L"Could not save this change.");
        label.Visibility(Visibility::Visible);
    }
    return false;
}

static StackPanel NotePanel(FrameworkElement const& root) {
    using namespace Media::Animation;
    auto panel=root.FindName(L"Cards").as<StackPanel>();
    auto transitions=panel.ChildrenTransitions();
    if (!transitions) {
        transitions=TransitionCollection();
        panel.ChildrenTransitions(transitions);
    }
    if (!g_smoothAnimation) transitions.Clear();
    else if (!transitions.Size()) transitions.Append(RepositionThemeTransition());
    return panel;
}
static void AnimateNoteActions(FrameworkElement const& root, bool hasNotes) {
    using namespace Media::Animation;
    auto add = Get<Button>(root,L"Add");
    auto clear = Get<Button>(root,L"ClearNotes");
    Media::TranslateTransform shift;
    add.RenderTransform(shift);
    Storyboard motion;
    DoubleAnimation slide;
    slide.From(hasNotes ? clear.Width() : -clear.Width());
    slide.To(0.0);
    Duration duration{};
    duration.Type = DurationType::TimeSpan;
    duration.TimeSpan = std::chrono::milliseconds(210);
    slide.Duration(duration);
    CubicEase ease;
    ease.EasingMode(EasingMode::EaseOut);
    slide.EasingFunction(ease);
    Storyboard::SetTarget(slide,shift);
    Storyboard::SetTargetProperty(slide,L"X");
    motion.Children().Append(slide);
    if (hasNotes) {
        DoubleAnimationUsingKeyFrames fade;
        for (int ms : {0,75,210}) {
            LinearDoubleKeyFrame key;
            key.KeyTime({std::chrono::milliseconds(ms)});
            key.Value(ms == 210 ? 1.0 : 0.0);
            fade.KeyFrames().Append(key);
        }
        Storyboard::SetTarget(fade,clear);
        Storyboard::SetTargetProperty(fade,L"Opacity");
        motion.Children().Append(fade);
    }
    motion.Begin();
}

static void Render(std::shared_ptr<View> const& view) {
    auto root = view->root.get();
    if (!root) return;
    auto rows = NotePanel(root).Children();
    rows.Clear();
    Show(Get<Button>(root,L"ClearNotes"), !view->notes.empty() &&
         Get<Grid>(root,L"List").Visibility()==Visibility::Visible);
    const bool hasNotes = !view->notes.empty();
    if (view->hadNotes && *view->hadNotes != hasNotes && g_smoothAnimation)
        AnimateNoteActions(root,hasNotes);
    view->hadNotes = hasNotes;
    root.FindName(L"Empty").as<TextBlock>().Visibility(view->notes.empty() ? Visibility::Visible : Visibility::Collapsed);
    for (size_t i = 0; i < view->notes.size(); ++i) {
        auto card = clipboardhistory::MakeListCard(true,view->notes[i].pinned);
        auto weakCard = make_weak(card);
        auto indexOfCard = [weakCard]() {
            auto row = weakCard.get();
            uint32_t index;
            if (row) {
                auto panel = row.Parent().try_as<StackPanel>();
                if (panel && panel.Children().IndexOf(row,index)) return index;
            }
            return UINT32_MAX;
        };
        card.FindName(L"Preview").as<TextBlock>().Text(view->notes[i].text);
        WIDGET_EVENT(card.FindName(L"Select").as<Button>(), Click)([view,indexOfCard](Windows::Foundation::IInspectable const&, RoutedEventArgs const&){
            auto index = indexOfCard();
            if (index < view->notes.size()) Edit(view,index,true);
        });
        WIDGET_EVENT(card.FindName(L"Pin").as<Button>(), Click)([view,indexOfCard](Windows::Foundation::IInspectable const&, RoutedEventArgs const&){
            auto index = indexOfCard();
            if (index >= view->notes.size()) return;
            auto next = view->notes;
            next[index].pinned = !next[index].pinned;
            std::stable_partition(next.begin(),next.end(),[](auto const& n){ return n.pinned; });
            if (Store(view,std::move(next))) Render(view);
        });
        WIDGET_EVENT(card.FindName(L"Delete").as<Button>(), Click)([view,indexOfCard](Windows::Foundation::IInspectable const&, RoutedEventArgs const&){
            auto index = indexOfCard();
            auto root = view->root.get();
            if (!root || index >= view->notes.size()) return;
            auto next = view->notes;
            next.erase(next.begin()+index);
            if (Store(view,std::move(next))) {
                NotePanel(root).Children().RemoveAt(index);
                if (view->notes.empty()) Render(view);
            }
        });
        rows.Append(card);
    }
}

static void Wire(FrameworkElement const& root) {
    auto view = std::make_shared<View>();
    view->root = make_weak(root);
    StyleEmptyLabel(Get<TextBlock>(root,L"Empty"));
    KeepTypingInWidget(Get<TextBox>(root,L"Editor"));
    try {
        for (auto entry : widgetstorage::Read(L"notes.json", capacity)) {
            auto obj = entry.GetObject();
            view->notes.push_back({obj.GetNamedString(L"text"),obj.GetNamedBoolean(L"pinned")});
        }
    } catch (...) {
        Show(Get<TextBlock>(root,L"Empty"), false);
        auto error = Get<TextBlock>(root,L"Error");
        error.Text(L"Could not read saved notes.");
        error.Visibility(Visibility::Visible);
        return;
    }
    auto clear = Get<Button>(root,L"ClearNotes");
    clear.IsEnabled(true);
    MenuFlyout menu;
    MenuFlyoutItem unpinned, confirm, cancel;
    unpinned.Text(L"Delete all unpinned notes");
    confirm.Text(L"Delete all notes, including pinned");
    cancel.Text(L"Cancel");
    WIDGET_EVENT(unpinned, Click)([view](auto&&,auto&&) {
        auto next = view->notes;
        if (!std::erase_if(next, [](Note const& note) { return !note.pinned; })) return;
        if (Store(view,std::move(next))) {
            Edit(view,0,false);
            Render(view);
        }
    });
    WIDGET_EVENT(confirm, Click)([view](auto&&,auto&&) {
        if (Store(view,{})) {
            Edit(view,0,false);
            Render(view);
        }
    });
    menu.Items().Append(unpinned);
    menu.Items().Append(confirm);
    menu.Items().Append(cancel);
    WireWidgetMenu(clear,menu);
    WIDGET_EVENT(root.FindName(L"Add").as<Button>(), Click)([view](Windows::Foundation::IInspectable const&, RoutedEventArgs const&){ Edit(view,view->notes.size(),true); });
    WIDGET_EVENT(root.FindName(L"Discard").as<Button>(), Click)([view](Windows::Foundation::IInspectable const&, RoutedEventArgs const&){ Edit(view,0,false); });
    WIDGET_EVENT(root.FindName(L"Save").as<Button>(), Click)([view](Windows::Foundation::IInspectable const&, RoutedEventArgs const&){
        auto root = view->root.get();
        if (!root) return;
        auto text = root.FindName(L"Editor").as<TextBox>().Text();
        if (std::wstring_view(text).find_first_not_of(L" \t\r\n") == std::wstring_view::npos) return;
        auto next = view->notes;
        if (view->editing < next.size()) next[view->editing].text = text;
        else next.insert(std::find_if(next.begin(),next.end(),[](auto const& n){ return !n.pinned; }),{text,false});
        if (Store(view,std::move(next))) { Edit(view,0,false); Render(view); }
    });
    Render(view);
}
} // namespace notes

namespace slideshow {
struct Motion {
    Media::Animation::Storyboard motion{nullptr};
    int effect=-1;
};
static void Transition(Motion& view, FrameworkElement const& root, Media::Imaging::BitmapImage const& bitmap) {
    using namespace Media::Animation;
    auto front=Get<Border>(root,L"PreviousPhoto");
    auto back=Get<Border>(root,L"Preview");
    auto brush=back.Background().as<Media::ImageBrush>();
    auto previous=brush.ImageSource();
    if (view.motion) view.motion.Stop();
    brush.ImageSource(bitmap);
    if (!previous) return;
    front.Background().as<Media::ImageBrush>().ImageSource(previous);
    front.RenderTransformOrigin({.5f,.5f});
    back.RenderTransformOrigin({.5f,.5f});
    Media::CompositeTransform outgoing, incoming;
    front.RenderTransform(outgoing);
    back.RenderTransform(incoming);
    Storyboard story;
    auto animate=[&](DependencyObject const& target,const wchar_t* property,double from,double to) {
        auto tween=WidgetTween(from,to,520,WidgetCurve::InOut);
        tween.FillBehavior(FillBehavior::Stop);
        Storyboard::SetTarget(tween,target);
        Storyboard::SetTargetProperty(tween,property);
        story.Children().Append(tween);
    };
    animate(front,L"Opacity",1.,0.);
    // Crossfade, push in, pull back, or drift horizontally or vertically.
    static thread_local std::mt19937 random{std::random_device{}()};
    int effect=std::uniform_int_distribution<int>(0,4)(random);
    if (effect==view.effect) effect=(effect+1)%5;
    view.effect=effect;
    if (effect) {
        bool push=effect==1;
        auto transform=push ? outgoing : incoming;
        for (auto axis : {L"ScaleX",L"ScaleY"})
            animate(transform,axis,push ? 1. : 1.12,push ? 1.12 : 1.);
        if (effect>=3) {
            double distance=(effect==3 ? root.ActualWidth() : root.ActualHeight())*.05;
            animate(incoming,effect==3 ? L"TranslateX" : L"TranslateY",
                    (random()&1) ? distance : -distance,0.);
        }
    }
    WIDGET_EVENT(story,Completed)([weak=make_weak(front)](auto&&,auto&&){
        if (auto layer=weak.get()) layer.Background().as<Media::ImageBrush>().ImageSource(nullptr);
    });
    view.motion=story;
    story.Begin();
}

} // namespace slideshow

namespace wallpaper {
namespace fs = std::filesystem;
using namespace Windows::Storage;
using namespace Windows::Storage::Streams;

struct Item {
    std::wstring file, thumbnail;
};
struct View : slideshow::Motion {
    weak_ref<FrameworkElement> root;
    std::vector<Item> items;
    std::wstring seed, folder;
    int index = -1, page = 0, lastPage = 1, version = -1;
    bool local = true, busy = false, ready = false;
    std::atomic<bool> visible{false};
    bool advanceOnOpen=false;
    ULONGLONG due=0, closedAt=0, remaining=60000;
};
static std::atomic<int> settingsVersion{0};

static std::wstring NavigationButtons() {
    return LR"(<Button Name="Previous" AutomationProperties.Name="Previous" ToolTipService.ToolTip="Previous" HorizontalAlignment="Left" VerticalAlignment="Center" Margin="4,0" Padding="0" MinWidth="0" Width="20" Height="44" BorderThickness="0" CornerRadius="4"><FontIcon Glyph="&#xE76B;" FontSize="12"/></Button>
<Button Name="Next" AutomationProperties.Name="Next" ToolTipService.ToolTip="Next" HorizontalAlignment="Right" VerticalAlignment="Center" Margin="4,0" Padding="0" MinWidth="0" Width="20" Height="44" BorderThickness="0" CornerRadius="4"><FontIcon Glyph="&#xE76C;" FontSize="12"/></Button>
)";
}

static std::wstring Build() {
    return std::wstring(LR"(<Grid CornerRadius="8" Background="#30888888">
<Grid CornerRadius="8" IsHitTestVisible="False">
<Border Name="Preview" AutomationProperties.Name="Wallpaper preview">
 <Border.Background>
  <ImageBrush Stretch="UniformToFill" AlignmentX="Center" AlignmentY="Center"/>
 </Border.Background>
</Border>
<Border Name="PreviousPhoto" Opacity="0" RenderTransformOrigin="0.5,0.5">
 <Border.Background><ImageBrush Stretch="UniformToFill" AlignmentX="Center" AlignmentY="Center"/></Border.Background>
</Border>
</Grid>
<StackPanel Name="Problem" Visibility="Collapsed" HorizontalAlignment="Center" VerticalAlignment="Center" Spacing="3">
<FontIcon Glyph="&#xE783;" FontSize="20"/><TextBlock Name="WallpaperHint" Text="Something went wrong" FontSize="12" TextWrapping="Wrap" TextAlignment="Center" Margin="8"/></StackPanel>
<StackPanel Orientation="Horizontal" HorizontalAlignment="Right" VerticalAlignment="Top" Margin="8" Spacing="4">
<Button Name="ChooseFolder" Visibility="Collapsed" AutomationProperties.Name="Choose wallpaper folder" ToolTipService.ToolTip="Choose wallpaper folder" Width="28" Height="28" MinWidth="0" MinHeight="0" Padding="0" BorderThickness="0" CornerRadius="4"><FontIcon Glyph="&#xE70F;" FontSize="14"/></Button>
<Button Name="SwitchSource" Width="28" Height="28" MinWidth="0" MinHeight="0" Padding="0" BorderThickness="0" CornerRadius="4"><FontIcon Name="SourceIcon" Glyph="&#xE753;" FontSize="15"/></Button>
</StackPanel>
)")+NavigationButtons()+LR"(
<Button Name="Action" IsEnabled="False" HorizontalAlignment="Stretch" VerticalAlignment="Bottom" Margin="10" Padding="0" MinHeight="0" Height="28" CornerRadius="4" BorderThickness="0"><StackPanel Orientation="Horizontal" Spacing="6"><FontIcon Name="Mark" Glyph="&#xE73E;" FontSize="13"/><TextBlock Name="Caption" Text="Apply" FontSize="12"/></StackPanel></Button>
</Grid>)";
}

static void ReadLocalImages(const std::wstring& folder, std::vector<Item>& items) {
    if (folder.empty()) throw hresult_error(E_INVALIDARG);
    for (const auto& entry : fs::directory_iterator(folder)) {
        if (!entry.is_regular_file()) continue;
        auto ext = entry.path().extension().wstring();
        if (!_wcsicmp(ext.c_str(), L".jpg") || !_wcsicmp(ext.c_str(), L".jpeg") ||
            !_wcsicmp(ext.c_str(), L".png") || !_wcsicmp(ext.c_str(), L".bmp"))
            items.push_back({entry.path().wstring(), {}});
    }
    std::sort(items.begin(), items.end(), [](auto& a, auto& b){ return a.file < b.file; });
}

static void LoadPage(View& v) {
    if (v.local) {
        ReadLocalImages(v.folder,v.items);
        v.page = v.lastPage = 1;
        return;
    }
    if (!v.visible || g_stop || v.version != settingsVersion.load()) throw hresult_error(E_ABORT);
    std::wstring url = L"https://wallhaven.cc/api/v1/search?purity=100&sorting=random&page=" + std::to_wstring(v.page+1);
    if (!v.seed.empty()) url += L"&seed=" + v.seed;
    auto result = weatherw::GetJson(url);
    auto meta = result.GetNamedObject(L"meta");
    for (auto value : result.GetNamedArray(L"data")) {
        auto entry = value.GetObject();
        if (entry.GetNamedString(L"purity", L"") != L"sfw") continue;
        std::wstring file(entry.GetNamedString(L"path")), thumb(entry.GetNamedObject(L"thumbs").GetNamedString(L"large"));
        if (file.starts_with(L"https://w.wallhaven.cc/") && thumb.starts_with(L"https://th.wallhaven.cc/"))
            v.items.push_back({file, thumb});
    }
    v.seed = meta.GetNamedString(L"seed", L"");
    v.lastPage = static_cast<int>(meta.GetNamedNumber(L"last_page"));
    ++v.page;
}

struct Desktop {
    std::vector<std::pair<std::wstring,std::wstring>> monitors;
    com_ptr<IShellItemArray> slideshow;
    DESKTOP_SLIDESHOW_OPTIONS options{};
    UINT interval{};
};
static std::mutex desktopLock;
[[clang::no_destroy]] static Desktop previous;
static Item applied;
static Desktop Capture(IDesktopWallpaper* desktop) {
    Desktop state;
    DESKTOP_SLIDESHOW_STATE status{};
    check_hresult(desktop->GetStatus(&status));
    if (status & DSS_SLIDESHOW) {
        check_hresult(desktop->GetSlideshow(state.slideshow.put()));
        check_hresult(desktop->GetSlideshowOptions(&state.options, &state.interval));
    }
    UINT count{};
    check_hresult(desktop->GetMonitorDevicePathCount(&count));
    for (UINT i = 0; i < count; ++i) {
        wchar_t *id = nullptr, *path = nullptr;
        check_hresult(desktop->GetMonitorDevicePathAt(i, &id));
        auto hr = desktop->GetWallpaper(id, &path);
        if (SUCCEEDED(hr)) state.monitors.emplace_back(id, path ? path : L"");
        CoTaskMemFree(id);
        CoTaskMemFree(path);
        check_hresult(hr);
    }
    if (state.monitors.empty()) throw hresult_error(E_FAIL);
    return state;
}
static void ChangeDesktop(Item const& item, bool local, bool undo) {
    std::lock_guard lock(desktopLock);
    auto desktop = create_instance<IDesktopWallpaper>(CLSID_DesktopWallpaper, CLSCTX_ALL);
    if (undo) {
        if (applied.file != item.file) throw hresult_error(E_FAIL);
        if (previous.slideshow) {
            check_hresult(desktop->SetSlideshow(previous.slideshow.get()));
            check_hresult(desktop->SetSlideshowOptions(previous.options, previous.interval));
        } else {
            for (auto& [monitor, path] : previous.monitors)
                check_hresult(desktop->SetWallpaper(monitor.c_str(), path.c_str()));
        }
        applied = {};
        previous = {};
        return;
    }
    auto snapshot = Capture(desktop.get());
    fs::path path(item.file);
    if (!local) {
        widgetstorage::PersonalFolder directory(L"Wallpaper");
        auto extension = fs::path(item.file).extension().wstring();
        if (_wcsicmp(extension.c_str(), L".jpg") && _wcsicmp(extension.c_str(), L".jpeg") &&
            _wcsicmp(extension.c_str(), L".png") && _wcsicmp(extension.c_str(), L".webp"))
            throw hresult_invalid_argument();
        // Keep only the slots needed for the active desktop and one-step undo.
        unsigned slot = 0;
        do {
            path = directory.Path((L"wallpaper-" + std::to_wstring(slot++) + extension).c_str());
        } while (std::any_of(snapshot.monitors.begin(), snapshot.monitors.end(), [&](auto& m){return !_wcsicmp(m.second.c_str(),path.c_str());}) ||
                 std::any_of(previous.monitors.begin(), previous.monitors.end(), [&](auto& m){return !_wcsicmp(m.second.c_str(),path.c_str());}));
        auto bytes = weatherw::HttpGetBytes(item.file, 128u*1024*1024);
        directory.Write(path.filename().c_str(), bytes.data(), bytes.size());
        check_hresult(desktop->SetWallpaper(nullptr, path.c_str()));
    } else {
        check_hresult(desktop->SetWallpaper(nullptr, path.c_str()));
    }
    previous = std::move(snapshot);
    applied = item;
}

static Item AppliedItem() {
    // Navigation never waits for a full-resolution download on the UI thread.
    std::unique_lock lock(desktopLock, std::try_to_lock);
    return lock.owns_lock() ? applied : Item{};
}

[[clang::no_destroy]] static std::optional<std::thread> pickerThread;
static std::atomic<bool> stopPicker{false};
static std::atomic<DWORD> pickerThreadId{0};

static std::wstring LocalFolder(bool photos=false) {
    std::vector<wchar_t> saved(32768);
    if (!userstore::GetString(photos ? L"photosPickedFolder" : L"wallpaperPickedFolder", saved.data(), saved.size())) return {};
    return saved.data();
}

static bool ChooseFolder(std::wstring current, bool photos) {
    auto dialog = create_instance<IFileOpenDialog>(CLSID_FileOpenDialog, CLSCTX_INPROC_SERVER);
    FILEOPENDIALOGOPTIONS options{};
    check_hresult(dialog->GetOptions(&options));
    check_hresult(dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST));
    dialog->SetTitle(photos ? L"Choose photos folder" : L"Choose wallpaper folder");
    com_ptr<IShellItem> initial;
    if (!current.empty() && SUCCEEDED(SHCreateItemFromParsingName(
            current.c_str(), nullptr, IID_PPV_ARGS(initial.put())))) {
        dialog->SetFolder(initial.get());
    }
    auto result = dialog->Show(nullptr);
    if (result == HRESULT_FROM_WIN32(ERROR_CANCELLED)) return false;
    check_hresult(result);
    com_ptr<IShellItem> folder;
    check_hresult(dialog->GetResult(folder.put()));
    PWSTR path = nullptr;
    check_hresult(folder->GetDisplayName(SIGDN_FILESYSPATH, &path));
    bool saved = userstore::SetString(photos ? L"photosPickedFolder" : L"wallpaperPickedFolder", path);
    CoTaskMemFree(path);
    if (!saved) throw hresult_error(E_FAIL);
    return true;
}

// Publish the helper PID only after the dialog thread is ready. Include it
// in the event names so stale handles cannot target a restarted helper.
static std::wstring PickerKey(PCWSTR name) {
    DWORD session = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    return std::wstring(name) + L"_" + std::to_wstring(session);
}
static winrt::handle pickerStop;
static std::wstring PickerName(DWORD pid, bool photos, bool result) {
    return std::wstring(L"Local\\StartMenuWidgets.Picker.") + std::to_wstring(pid) +
           (photos ? L".Photos" : L".Wallpaper") + (result ? L".Done" : L".Open");
}

static void PickerWorker() {
    auto sid = CurrentUserSid();
    if (sid.empty()) return;
    // The sandboxed Start host can signal requests and wait for a result.
    auto sddl = L"D:(A;;GA;;;SY)(A;;GA;;;" + sid +
                L")(A;;0x100002;;;S-1-15-2-1)S:(ML;;NW;;;LW)";
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &sd, nullptr)) return;
    SECURITY_ATTRIBUTES sa{sizeof(sa), sd, FALSE};
    const DWORD pid = GetCurrentProcessId();
    winrt::handle requests[2], results[2];
    for (int i = 0; i < 2; ++i) {
        requests[i].attach(CreateEventW(&sa, FALSE, FALSE, PickerName(pid,i,false).c_str()));
        results[i].attach(CreateEventW(&sa, FALSE, FALSE, PickerName(pid,i,true).c_str()));
    }
    LocalFree(sd);
    if (!requests[0] || !requests[1] || !results[0] || !results[1]) {
        Wh_Log(L"Could not create folder picker events");
        return;
    }
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return;
    const auto pidKey = PickerKey(L"pickerPid");
    if (!userstore::SetInt(pidKey.c_str(), static_cast<int>(pid))) {
        Wh_Log(L"Cannot publish folder picker PID");
        CoUninitialize();
        return;
    }
    pickerThreadId = GetCurrentThreadId();
    HANDLE waits[] = {pickerStop.get(), requests[0].get(), requests[1].get()};
    while (!stopPicker) {
        DWORD event = WaitForMultipleObjects(3, waits, FALSE, INFINITE);
        if (event != WAIT_OBJECT_0+1 && event != WAIT_OBJECT_0+2) break;
        bool photos = event == WAIT_OBJECT_0+2;
        const auto key = PickerKey(photos ? L"photosPickerRequest" : L"wallpaperPickerRequest");
        int request = userstore::GetInt(key.c_str(), 0);
        if (!request || !userstore::SetInt(key.c_str(), 0) ||
            GetTickCount()-static_cast<DWORD>(request)>=5000 || stopPicker) continue;
        try {
            if (ChooseFolder(LocalFolder(photos),photos)) SetEvent(results[photos].get());
        } catch (...) {
            Wh_Log(L"Folder picker failed: %08X", static_cast<unsigned>(to_hresult().value));
        }
    }
    userstore::Erase(pidKey.c_str());
    pickerThreadId = 0;
    CoUninitialize();
}

static BOOL CALLBACK ClosePickerWindowProc(HWND window, LPARAM) {
    wchar_t name[32]{};
    GetClassNameW(window,name,ARRAYSIZE(name));
    if (wcscmp(name,L"#32770") == 0) PostMessageW(window,WM_CLOSE,0,0);
    return TRUE;
}

static void StopPicker() {
    stopPicker = true;
    if (pickerStop) SetEvent(pickerStop.get());
    while (pickerThreadId.load()) {
        EnumThreadWindows(pickerThreadId.load(), ClosePickerWindowProc, 0);
        Sleep(50);
    }
    JoinWorker(pickerThread);
    pickerStop.close();
}

static std::mutex pickerLock;
static winrt::handle pendingPicker[2];
static int pickerVersion[2]{};

// The tile's existing visible-only timer checks a local handle, never the registry.
static int PickerVersion(bool photos) {
    std::lock_guard guard(pickerLock);
    auto& event = pendingPicker[photos];
    if (event && WaitForSingleObject(event.get(), 0) == WAIT_OBJECT_0) {
        event.close();
        ++pickerVersion[photos];
    }
    return pickerVersion[photos];
}

static void OpenFolderPicker(bool photos=false) {
    DWORD pid = static_cast<DWORD>(userstore::GetInt(PickerKey(L"pickerPid").c_str(), 0));
    if (!pid) {
        Wh_Log(L"Folder picker helper is not ready");
        return;
    }
    winrt::handle request{OpenEventW(EVENT_MODIFY_STATE, FALSE, PickerName(pid,photos,false).c_str())};
    winrt::handle result{OpenEventW(SYNCHRONIZE, FALSE, PickerName(pid,photos,true).c_str())};
    if (!request || !result) {
        Wh_Log(L"Folder picker unavailable (error %lu)", GetLastError());
        return;
    }
    AllowSetForegroundWindow(pid);
    std::lock_guard guard(pickerLock);
    WaitForSingleObject(result.get(), 0);  // consume any stale completion
    const auto key = PickerKey(photos ? L"photosPickerRequest" : L"wallpaperPickerRequest");
    if (userstore::SetInt(key.c_str(), static_cast<int>(GetTickCount())) &&
        SetEvent(request.get())) pendingPicker[photos] = std::move(result);
}

static fire_and_forget Update(std::shared_ptr<View> v, int direction, bool action = false, bool automatic = false) {
    lifetime::Operation operationGuard;
    if (g_stop) co_return;
    auto root = v->root.get();
    if (!root || v->busy || (!action && !v->visible)) co_return;
    if (automatic && (v->local || !v->visible || !v->ready)) co_return;
    const int previousIndex=v->index;
    v->busy = true;
    auto photo = Get<Border>(root,L"Preview").Background().as<Media::ImageBrush>();
    auto button = Get<Button>(root,L"Action");
    auto problem = Get<UIElement>(root,L"Problem");
    apartment_context ui;
    bool failed = false;
    try {
        auto version = settingsVersion.load();
        if (version != v->version) {
            automatic=false;
            v->due=GetTickCount64()+60000;
            v->advanceOnOpen=false;
            v->local = userstore::GetInt(L"wallpaperLocal", 1) != 0;
            auto source = Get<Button>(root,L"SwitchSource");
            auto hint = v->local ? L"Browse online images from Wallhaven" : L"Switch to a local folder";
            ToolTipService::SetToolTip(source, box_value(hstring(hint)));
            Automation::AutomationProperties::SetName(source, hint);
            Get<FontIcon>(root,L"SourceIcon").Glyph(v->local ? L"\uE74E" : L"\uE753");
            Show(Get<Button>(root,L"ChooseFolder"), v->local);
            photo.ImageSource(nullptr);
            v->ready = false;
            v->folder = LocalFolder();
            Get<TextBlock>(root,L"WallpaperHint").Text(v->local && v->folder.empty()
                ? L"Choose a folder or switch to Wallhaven" : L"Could not load wallpaper");
            v->items.clear(); v->index = -1; v->page = 0; v->lastPage = 1; v->seed.clear();
            auto last = AppliedItem();
            if (!v->local && !last.thumbnail.empty()) v->items.push_back(last);
            v->version = version; direction = 1; action = false;
        }
        button.IsEnabled(false);
        Show(problem,false);
        if (action && v->ready) {
            Item item = v->items.at(v->index);
            bool undo = AppliedItem().file == item.file;
            co_await resume_background();
            ChangeDesktop(item, v->local, undo);
        } else {
            v->ready = false;
            double width = root.ActualWidth(), height = root.ActualHeight();
            if (width <= 0) width = Grid::GetColumnSpan(root) * kTile;
            if (height <= 0) height = Grid::GetRowSpan(root) * kTile;
            double scale = root.XamlRoot() ? root.XamlRoot().RasterizationScale() : 1.0;
            co_await resume_background();
            bool firstLocal = v->local && !v->page;
            int target = v->index < 0 ? 0 : v->index + direction;
            if (target >= static_cast<int>(v->items.size()) && v->page < v->lastPage) LoadPage(*v);
            if (firstLocal) {
                auto last = AppliedItem();
                auto it = std::find_if(v->items.begin(),v->items.end(),[&](auto& i){return i.file == last.file;});
                if (it != v->items.end()) target = static_cast<int>(it-v->items.begin());
            }
            if (v->items.empty()) {
                v->page = 0;
                throw hresult_error(E_FAIL);
            }
            if (target >= static_cast<int>(v->items.size())) target = 0;
            if (target < 0) target = static_cast<int>(v->items.size())-1;
            v->index = target;
            Item item = v->items[target];
            IRandomAccessStream stream{nullptr};
            if (v->local) {
                auto file = co_await StorageFile::GetFileFromPathAsync(item.file);
                stream = co_await file.OpenAsync(FileAccessMode::Read);
            } else {
                if (!v->visible || g_stop || version != settingsVersion.load()) throw hresult_error(E_ABORT);
                auto bytes = weatherw::HttpGetBytes(item.thumbnail, 8*1024*1024);
                InMemoryRandomAccessStream memory;
                DataWriter writer(memory);
                writer.WriteBytes(array_view<const uint8_t>(reinterpret_cast<const uint8_t*>(bytes.data()),
                    reinterpret_cast<const uint8_t*>(bytes.data()+bytes.size())));
                co_await writer.StoreAsync();
                writer.DetachStream();
                memory.Seek(0);
                stream = memory;
            }
            auto decoder = co_await Windows::Graphics::Imaging::BitmapDecoder::CreateAsync(stream);
            double w = decoder.OrientedPixelWidth(), h = decoder.OrientedPixelHeight();
            double factor = (std::min)(1.0,(std::max)((std::max)(width,1.0)*scale/w,(std::max)(height,1.0)*scale/h));
            stream.Seek(0);
            co_await ui;
            Media::Imaging::BitmapImage bitmap;
            bitmap.DecodePixelWidth((std::max)(1,static_cast<int>(std::ceil(w*factor))));
            co_await bitmap.SetSourceAsync(stream);
            if (automatic && !v->visible) v->index=previousIndex;
            else slideshow::Transition(*v,root,bitmap);
            v->ready = true;
        }
    } catch (...) { failed = true; }
    co_await ui;
    if (failed && automatic && previousIndex >= 0 && previousIndex < static_cast<int>(v->items.size())) {
        // Keep the current preview and its Apply target on a network failure.
        v->index=previousIndex;
        v->ready=true;
        failed=false;
    }
    if (failed && !v->ready) photo.ImageSource(nullptr);
    Show(problem,failed);
    bool undo = v->ready && AppliedItem().file == v->items[v->index].file;
    Get<TextBlock>(root,L"Caption").Text(undo ? L"Undo" : L"Apply");
    Get<FontIcon>(root,L"Mark").Glyph(undo ? L"\uE7A7" : L"\uE73E");
    button.IsEnabled(v->ready);
    v->busy = false;
}

static void StyleWallpaperButton(FrameworkElement const& element) {
    auto button = element.as<Button>();
    const bool light = button.ActualTheme() == ElementTheme::Light;
    const uint8_t tone = light ? 246 : 38;
    auto brush = [tone](uint8_t alpha) {
        return Media::SolidColorBrush(Windows::UI::Color{alpha,tone,tone,tone});
    };
    button.Background(brush(166));
    button.Resources().Insert(box_value(L"ButtonBackgroundPointerOver"), brush(224));
    button.Resources().Insert(box_value(L"ButtonBackgroundPressed"), brush(250));
    auto foreground = Media::SolidColorBrush(light ? Windows::UI::Colors::Black() : Windows::UI::Colors::White());
    button.Foreground(foreground);
    button.Resources().Insert(box_value(L"ButtonForegroundPointerOver"), foreground);
    button.Resources().Insert(box_value(L"ButtonForegroundPressed"), foreground);
}

static thread_local std::weak_ptr<View> activeWallpaper;
static void VisibilityChanged(bool visible) {
    auto v=activeWallpaper.lock();
    if (!v || g_stop) return;
    auto root=v->root.get();
    visible=visible && root && root.IsLoaded();
    if (visible==v->visible) return;
    v->visible=visible;
    auto now=GetTickCount64();
    if (!visible) {
        v->closedAt=now;
        v->remaining=v->due>now ? v->due-now : 1;
        v->advanceOnOpen=false;
        if (v->motion) v->motion.Stop();
        if (root) Get<Border>(root,L"PreviousPhoto").Background().as<Media::ImageBrush>().ImageSource(nullptr);
        return;
    }
    bool advance=!v->local && v->closedAt && now-v->closedAt>=60000;
    v->due=now+(advance ? 60000 : v->remaining);
    if (v->busy) { v->advanceOnOpen=advance; return; }
    if (!v->ready || v->version!=settingsVersion.load()) Update(v,1);
    else if (advance) Update(v,1,false,true);
}

static void Wire(FrameworkElement const& root) {
    auto v = std::make_shared<View>();
    v->root = make_weak(root);
    for (auto name : {L"Previous", L"Next", L"Action", L"SwitchSource", L"ChooseFolder"}) {
        auto button = Get<Button>(root,name);
        StyleWallpaperButton(button);
        WIDGET_EVENT(button, ActualThemeChanged)([](FrameworkElement const& sender, auto&&){ StyleWallpaperButton(sender); });
    }
    WIDGET_EVENT(Get<Button>(root,L"SwitchSource"), Click)([v](auto&&,auto&&) {
        if (userstore::SetInt(L"wallpaperLocal", !userstore::GetInt(L"wallpaperLocal", 1))) {
            ++settingsVersion;
            Update(v,1);
        }
    });
    WIDGET_EVENT(Get<Button>(root,L"ChooseFolder"), Click)([](auto&&,auto&&) {
        OpenFolderPicker();
    });
    WIDGET_EVENT(Get<Button>(root,L"Previous"), Click)([v](auto&&,auto&&){Update(v,-1);});
    WIDGET_EVENT(Get<Button>(root,L"Next"), Click)([v](auto&&,auto&&){Update(v,1);});
    WIDGET_EVENT(Get<Button>(root,L"Action"), Click)([v](auto&&,auto&&){Update(v,0,true);});
    DispatcherTimer timer;
    timer.Interval(std::chrono::seconds(1));
    WIDGET_EVENT(timer, Tick)([v, result = PickerVersion(false)](auto&&,auto&&) mutable {
        if (v->busy || !v->visible) return;
        if (v->local) {
            int latest = PickerVersion(false);
            if (latest != result) {
                result = latest;
                v->version = -1;
            }
        }
        if (v->version != settingsVersion.load()) Update(v,1);
        else if (!v->local && (v->advanceOnOpen || GetTickCount64()>=v->due)) {
            v->advanceOnOpen=false;
            v->due=GetTickCount64()+60000;
            Update(v,1,false,true);
        }
    });
    startvisibility::Bind(root,[v,timer](bool active) {
        if (active) { activeWallpaper=v; timer.Start(); }
        else timer.Stop();
        if (activeWallpaper.lock()==v) VisibilityChanged(active);
    });
}
} // namespace wallpaper

namespace photos {
static std::wstring Build() {
    return std::wstring(LR"X(<Grid CornerRadius="8" Background="#30888888">
<Grid CornerRadius="8" IsHitTestVisible="False">
<Border Name="Preview" AutomationProperties.Name="Photo preview">
 <Border.Background><ImageBrush Stretch="UniformToFill" AlignmentX="Center" AlignmentY="Center"/></Border.Background>
</Border>
<Border Name="PreviousPhoto" Opacity="0" RenderTransformOrigin="0.5,0.5">
 <Border.Background><ImageBrush Stretch="UniformToFill" AlignmentX="Center" AlignmentY="Center"/></Border.Background>
</Border>
</Grid>
<TextBlock Name="Hint" Text="Choose a folder" FontSize="12" TextAlignment="Center" TextWrapping="Wrap"
 Margin="24,0" HorizontalAlignment="Center" VerticalAlignment="Center" IsHitTestVisible="False"/>
<Button Name="Autoscroll" Visibility="Collapsed" HorizontalAlignment="Right" VerticalAlignment="Top" Margin="0,8,40,0"
 Height="28" MinHeight="0" MinWidth="0" Padding="6,0" BorderThickness="0" CornerRadius="4">
 <StackPanel Orientation="Horizontal" Spacing="4">
  <FontIcon Name="AutoscrollMark" FontSize="12" Width="14"/>
  <TextBlock Text="Autoscroll" FontSize="12" VerticalAlignment="Center"/>
 </StackPanel>
</Button>
<Button Name="ChooseFolder" Visibility="Collapsed" HorizontalAlignment="Right" VerticalAlignment="Top" Margin="8"
 AutomationProperties.Name="Choose photos folder" ToolTipService.ToolTip="Choose photos folder" Width="28" Height="28"
 MinWidth="0" MinHeight="0" Padding="0" BorderThickness="0" CornerRadius="4"><FontIcon Glyph="&#xE70F;" FontSize="14"/></Button>
)X") + wallpaper::NavigationButtons() + L"</Grid>";
}

struct View : slideshow::Motion {
    weak_ref<FrameworkElement> root;
    std::vector<wallpaper::Item> items;
    int index=-1;
    bool busy=false;
    bool hovering=false, visible=false, pendingOpen=false;
    ULONGLONG due=0, closedAt=0, remaining=60000;
    bool autoscroll=userstore::GetInt(L"photosAutoscroll",1)!=0;
    int folderVersion=wallpaper::PickerVersion(true);
    DispatcherTimer timer;
};

static void ShowPhotoControls(FrameworkElement const& root, const View& view) {
    Show(Get<Button>(root,L"ChooseFolder"),view.hovering);
    Show(Get<Button>(root,L"Autoscroll"),view.hovering);
    for (auto name : {L"Previous",L"Next"})
        Show(Get<Button>(root,name),view.hovering && !view.busy && view.items.size()>1);
}

static thread_local std::weak_ptr<View> current;

static fire_and_forget Update(std::shared_ptr<View> view,int direction) {
    lifetime::Operation guard;
    auto root=view->root.get();
    if (!root || g_stop || !view->visible || view->busy) co_return;
    view->busy=true;
    view->pendingOpen=false;
    const bool reload=!direction || view->items.empty();
    int target=-1;
    apartment_context ui;
    auto brush=Get<Border>(root,L"Preview").Background().as<Media::ImageBrush>();
    auto hint=Get<TextBlock>(root,L"Hint");
    const wchar_t* message=nullptr;
    try {
        auto size=root.XamlRoot();
        double scale=size ? size.RasterizationScale() : 1.;
        double width=root.ActualWidth(), height=root.ActualHeight();
        if (width<=0) width=Grid::GetColumnSpan(root)*kTile;
        if (height<=0) height=Grid::GetRowSpan(root)*kTile;
        if (reload) {
            view->items.clear();
            view->index=-1;
            brush.ImageSource(nullptr);
            auto folder=wallpaper::LocalFolder(true);
            if (folder.empty()) message=L"Choose a folder";
            else {
                hint.Text(L"Loading…");
                Show(hint,true);
                co_await resume_background();
                std::vector<wallpaper::Item> files;
                wallpaper::ReadLocalImages(folder,files);
                view->items=std::move(files);
                if (view->items.empty()) message=L"No photos found";
                std::vector<wchar_t> last(32768);
                if (userstore::GetString(L"photosLastFile",last.data(),last.size())) {
                    auto it=std::find_if(view->items.begin(),view->items.end(),
                        [&](const auto& item){return item.file==last.data();});
                    if (it!=view->items.end()) view->index=int(it-view->items.begin());
                }
            }
        }
        int count=static_cast<int>(view->items.size());
        if (count) {
            target=view->index<0 ? 0 : (view->index+direction+count)%count;
            auto file=co_await Windows::Storage::StorageFile::GetFileFromPathAsync(view->items[target].file);
            auto stream=co_await file.OpenAsync(Windows::Storage::FileAccessMode::Read);
            auto decoder=co_await Windows::Graphics::Imaging::BitmapDecoder::CreateAsync(stream);
            double w=decoder.OrientedPixelWidth(), h=decoder.OrientedPixelHeight();
            double factor=std::min(1.,scale*std::max(width/w,height/h));
            stream.Seek(0);
            co_await ui;
            Media::Imaging::BitmapImage bitmap;
            bitmap.DecodePixelWidth(std::max(1,int(std::ceil(w*factor))));
            co_await bitmap.SetSourceAsync(stream);
            if (view->visible && !g_stop && !view->pendingOpen) {
                view->index=target;
                slideshow::Transition(*view,root,bitmap);
                userstore::SetString(L"photosLastFile",view->items[target].file.c_str());
            }
        }
    } catch (...) { message=L"Unable to load photos"; }
    co_await ui;
    if (view->visible && message && target>=0) view->index=target;
    if (message) { brush.ImageSource(nullptr); hint.Text(message); }
    Show(hint,message!=nullptr);
    view->busy=false;
    ShowPhotoControls(root,*view);
    if (view->pendingOpen && view->visible) {
        view->pendingOpen=false;
        if (!view->items.empty()) Update(view,1);
    }
}

static void VisibilityChanged(bool visible) {
    auto view=current.lock();
    if (!view || g_stop) return;
    auto root=view->root.get();
    visible=visible && root && root.IsLoaded();
    if (visible==view->visible) return;
    view->visible=visible;
    const auto now=GetTickCount64();
    if (!visible) {
        view->closedAt=now;
        view->remaining=view->due>now ? view->due-now : 1;
        view->timer.Stop();
        view->pendingOpen=false;
        view->hovering=false;
        if (view->motion) view->motion.Stop();
        if (root) {
            Get<Border>(root,L"PreviousPhoto").Background().as<Media::ImageBrush>().ImageSource(nullptr);
            ShowPhotoControls(root,*view);
        }
        return;
    }
    const bool advance=view->autoscroll && view->closedAt && now-view->closedAt>=60000;
    view->due=now+(advance ? 60000 : view->remaining);
    view->timer.Start();
    if (view->busy) { view->pendingOpen=advance; return; }
    int result=wallpaper::PickerVersion(true);
    if (result!=view->folderVersion) {
        view->folderVersion=result;
        Update(view,0);
    } else if (view->items.empty() || view->index<0) Update(view,0);
    else if (advance && view->items.size()>1) Update(view,1);
}

static void Wire(FrameworkElement const& root) {
    auto view=std::make_shared<View>();
    view->root=make_weak(root);
    auto edit=Get<Button>(root,L"ChooseFolder");
    for (auto name : {L"Previous",L"Next",L"ChooseFolder",L"Autoscroll"}) {
        auto button=Get<Button>(root,name);
        Show(button,false);
        wallpaper::StyleWallpaperButton(button);
        WIDGET_EVENT(button,ActualThemeChanged)([](FrameworkElement const& sender,auto&&){
            wallpaper::StyleWallpaperButton(sender);
        });
    }
    auto mark=Get<FontIcon>(root,L"AutoscrollMark");
    mark.Glyph(view->autoscroll ? L"\uE73E" : L"\uE711");
    WIDGET_EVENT(Get<Button>(root,L"Autoscroll"),Click)([view](auto&&,auto&&) {
        auto tile=view->root.get();
        if (!tile) return;
        view->autoscroll=!view->autoscroll;
        userstore::SetInt(L"photosAutoscroll",view->autoscroll ? 1 : 0);
        Get<FontIcon>(tile,L"AutoscrollMark").Glyph(view->autoscroll ? L"\uE73E" : L"\uE711");
        view->pendingOpen=false;
        view->due=GetTickCount64()+60000;
    });
    auto hover=[view](bool visible) {
        view->hovering=visible;
        if (auto tile=view->root.get()) ShowPhotoControls(tile,*view);
    };
    WIDGET_EVENT(root,PointerEntered)([hover](auto&&,auto&&){hover(true);});
    WIDGET_EVENT(root,PointerExited)([hover](auto&&,auto&&){hover(false);});
    WIDGET_EVENT(edit,Click)([](auto&&,auto&&){wallpaper::OpenFolderPicker(true);});
    WIDGET_EVENT(Get<Button>(root,L"Previous"),Click)([view](auto&&,auto&&){Update(view,-1);});
    WIDGET_EVENT(Get<Button>(root,L"Next"),Click)([view](auto&&,auto&&){Update(view,1);});
    view->timer.Interval(std::chrono::seconds(1));
    WIDGET_EVENT(view->timer,Tick)([weak=std::weak_ptr{view}](auto&&,auto&&) {
        auto v=weak.lock();
        if (!v || !v->visible || v->busy || g_stop) return;
        int result=wallpaper::PickerVersion(true);
        auto now=GetTickCount64();
        if (result!=v->folderVersion) {
            v->folderVersion=result;
            v->due=now+60000;
            Update(v,0);
        } else if (v->autoscroll && now>=v->due) {
            v->due=now+60000;
            if (v->items.size()>1) Update(v,1);
        }
    });
    startvisibility::Bind(root,[view](bool active) {
        if (active) current=view;
        if (current.lock()==view) VisibilityChanged(active);
        if (!active) view->timer.Stop();
    });
}
} // namespace photos


// Start can still be processing the pointer release and focus change when
// Button.Click runs. Open after that input has settled, once per activation.
static void WireWidgetMenu(Button const& button, MenuFlyout const& menu) {
    auto weak=make_weak(button);
    WIDGET_EVENT(button, Click)([weak,menu](auto&&,auto&&) {
        if (menu.IsOpen()) return;
        DispatcherTimer delay;
        delay.Interval(std::chrono::milliseconds(50));
        WIDGET_EVENT(delay, Tick)([weak,menu](auto const& sender,auto&&) {
            sender.template as<DispatcherTimer>().Stop();
            try {
                auto target=weak.get();
                if (!target || !target.IsLoaded() || !target.IsEnabled() ||
                    target.Visibility()!=Visibility::Visible || menu.IsOpen()) return;
                auto root=target.XamlRoot();
                if (!root || !root.IsHostVisible()) return;
                menu.XamlRoot(root);
                lifetime::menus.push_back(make_weak(menu));
                menu.ShowAt(target);
            } catch (hresult_error const& e) {
                Wh_Log(L"Opening widget menu: %s",e.message().c_str());
            }
        });
        delay.Start();
    });
}

namespace tasks {
using namespace Windows::Data::Json;
static std::wstring Build() {
    return std::wstring(kTileOpen) + LR"X(
<Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/><RowDefinition Height="*"/></Grid.RowDefinitions>
<Grid Margin="0,-3,0,3">
<Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
<TextBlock Text="To-Do" FontSize="13" FontWeight="SemiBold" VerticalAlignment="Center" TextTrimming="CharacterEllipsis"/>
<StackPanel Grid.Column="1" Orientation="Horizontal" VerticalAlignment="Center">
<TextBlock Name="Count" Margin="4,0,8,0" VerticalAlignment="Center" FontSize="11" Opacity="0.7"/>
<Button Name="Add" Content="&#xE710;" FontFamily="Segoe Fluent Icons" FontSize="12" AutomationProperties.Name="Add task" ToolTipService.ToolTip="Add task" Width="24" Height="24" MinWidth="0" MinHeight="0" Padding="0" CornerRadius="4" BorderThickness="0" Background="Transparent"/>
)X" + HeaderTrashButton(L"ClearTasks",L"Delete all tasks",false) + LR"X(
</StackPanel></Grid>
<Grid Name="TaskEditor" Grid.Row="1" Visibility="Collapsed" Height="34" ColumnSpacing="2">
<Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="24"/><ColumnDefinition Width="24"/></Grid.ColumnDefinitions>
<TextBox Name="Task" PlaceholderText="Add task" MaxLength="256" FontSize="12" Height="28" MinHeight="0" MinWidth="0" Padding="5,3"/>
<Button Name="SaveTask" Grid.Column="1" Content="&#xE73E;" AutomationProperties.Name="Save task" ToolTipService.ToolTip="Save task" FontFamily="Segoe Fluent Icons" FontSize="12" Width="24" Height="24" MinWidth="0" MinHeight="0" Padding="0" Background="Transparent" BorderThickness="0"/>
<Button Name="CancelTask" Grid.Column="2" Content="&#xE711;" AutomationProperties.Name="Cancel" ToolTipService.ToolTip="Cancel" FontFamily="Segoe Fluent Icons" FontSize="12" Width="24" Height="24" MinWidth="0" MinHeight="0" Padding="0" Background="Transparent" BorderThickness="0"/>
</Grid>
<ScrollViewer Grid.Row="2" Margin="0,0,-9,0" HorizontalScrollBarVisibility="Disabled" VerticalScrollBarVisibility="Auto">
<StackPanel Name="Items" Margin="0,0,16,0" Spacing="3"/></ScrollViewer>
<TextBlock Grid.Row="2" Name="Empty" Text="Empty" FontSize="10" Opacity="0.65" HorizontalAlignment="Center" VerticalAlignment="Center" IsHitTestVisible="False" Visibility="Collapsed"/>
</Grid></Border>)X";
}
struct Task { hstring text; bool done; };
struct View {
    weak_ref<FrameworkElement> root;
    std::vector<Task> items;
};
static constexpr size_t capacity = 65536;
static void Render(std::shared_ptr<View> const& view);
static bool Save(std::shared_ptr<View> const& view, std::vector<Task> next) {
    JsonArray list;
    for (auto& item : next) {
        JsonObject obj;
        obj.Insert(L"text",JsonValue::CreateStringValue(item.text));
        obj.Insert(L"done",JsonValue::CreateBooleanValue(item.done));
        list.Append(obj);
    }
    auto data = list.Stringify();
    if (data.size() >= capacity || !widgetstorage::Write(L"tasks.json", data)) {
        if (auto root=view->root.get()) Get<TextBlock>(root,L"Count").Text(L"Unsaved");
        return false;
    }
    view->items=std::move(next);
    Render(view);
    return true;
}
static void Render(std::shared_ptr<View> const& view) {
    auto root=view->root.get();
    if (!root) return;
    auto rows=Get<StackPanel>(root,L"Items").Children();
    Show(Get<TextBlock>(root,L"Empty"),view->items.empty());
    auto clear = Get<Button>(root,L"ClearTasks");
    SetTrashVisible(clear,!view->items.empty());
    rows.Clear();
    size_t done=0;
    for (size_t i=0;i<view->items.size();++i) {
        auto& item=view->items[i];
        done+=item.done;
        auto row=Markup::XamlReader::Load(LR"X(<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation">
<Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="24"/></Grid.ColumnDefinitions>
<CheckBox Name="Check" MinWidth="0" MinHeight="26" Padding="4,0" HorizontalAlignment="Stretch" VerticalContentAlignment="Center">
<TextBlock Name="Label" FontSize="12" TextWrapping="Wrap" VerticalAlignment="Center"/></CheckBox>
<Button Name="Delete" Grid.Column="1" Width="24" Height="24" MinWidth="0" MinHeight="0" Padding="0" Background="Transparent" BorderThickness="0" Content="&#xD7;"/>
</Grid>)X").as<Grid>();
        auto label=Get<TextBlock>(row,L"Label");
        label.Text(item.text);
        label.Opacity(item.done ? 0.55 : 1);
        auto check=Get<CheckBox>(row,L"Check");
        check.IsChecked(item.done);
        WIDGET_EVENT(check, Click)([view,i](auto const& sender,auto&&){
            auto next=view->items;
            next[i].done=!next[i].done;
            if (!Save(view,std::move(next))) sender.template as<CheckBox>().IsChecked(view->items[i].done);
        });
        auto remove=Get<Button>(row,L"Delete");
        Automation::AutomationProperties::SetName(remove,L"Delete "+item.text);
        WIDGET_EVENT(remove, Click)([view,i](auto&&,auto&&){
            auto next=view->items;
            next.erase(next.begin()+i);
            Save(view,std::move(next));
        });
        rows.Append(row);
    }
    Get<TextBlock>(root,L"Count").Text(std::to_wstring(done)+L"/"+std::to_wstring(view->items.size()));
}
static void Wire(FrameworkElement const& root) {
    auto view=std::make_shared<View>();
    view->root=make_weak(root);
    StyleEmptyLabel(Get<TextBlock>(root,L"Empty"));
    Show(Get<Button>(root,L"ClearTasks"),false);
    try {
        for (auto value : widgetstorage::Read(L"tasks.json", capacity)) {
            auto obj=value.GetObject();
            view->items.push_back({obj.GetNamedString(L"text"),obj.GetNamedBoolean(L"done")});
        }
    } catch (...) {
        Get<TextBlock>(root,L"Count").Text(L"Error");
        return;
    }
    Render(view);
    {
        MenuFlyout menu;
        MenuFlyoutItem confirm;
        confirm.Text(L"Delete all tasks");
        WIDGET_EVENT(confirm, Click)([view](auto&&,auto&&){ Save(view,{}); });
        menu.Items().Append(confirm);
        MenuFlyoutItem cancel;
        cancel.Text(L"Cancel");
        menu.Items().Append(cancel);
        WireWidgetMenu(Get<Button>(root,L"ClearTasks"),menu);
    }
    auto edit=[view](bool open) {
        auto r=view->root.get();
        if (!r) return;
        auto input=Get<TextBox>(r,L"Task");
        auto editor=Get<Grid>(r,L"TaskEditor");
        if (!open) {
            Get<Button>(r,L"Add").Focus(FocusState::Programmatic);
            input.Text(L"");
        }
        ToggleWidgetAction(editor,open,false,34);
        if (open) input.Focus(FocusState::Programmatic);
    };
    auto add=[view,edit] {
        auto r=view->root.get();
        if (!r) return;
        auto input=Get<TextBox>(r,L"Task");
        std::wstring text(input.Text());
        auto first=text.find_first_not_of(L" \t\r\n");
        if (first==text.npos) return;
        auto next=view->items;
        next.insert(next.begin(),Task{hstring(text.substr(first,text.find_last_not_of(L" \t\r\n")-first+1)),false});
        if (Save(view,std::move(next))) edit(false);
    };
    auto button=Get<Button>(root,L"Add");
    WIDGET_EVENT(button, Click)([edit](auto&&,auto&&){edit(true);});
    WIDGET_EVENT(Get<Button>(root,L"SaveTask"), Click)([add](auto&&,auto&&){add();});
    WIDGET_EVENT(Get<Button>(root,L"CancelTask"), Click)([edit](auto&&,auto&&){edit(false);});
    auto taskInput = Get<TextBox>(root,L"Task");
    WIDGET_EVENT(taskInput, KeyDown)([add,edit](auto&&,Input::KeyRoutedEventArgs const& e){
        if (e.Key()==Windows::System::VirtualKey::Enter) {e.Handled(true); add();}
        else if (e.Key()==Windows::System::VirtualKey::Escape) {e.Handled(true); edit(false);}
    });
    KeepTypingInWidget(taskInput);
}
} // namespace tasks

namespace pomodoro {
static std::wstring Build() {
    return kTileOpen + TimeHeader(L"Pomodoro") + LR"X(
<StackPanel Name="TimeFace" VerticalAlignment="Center">
<TextBlock Name="Time" TextAlignment="Center" FontWeight="SemiBold" HorizontalAlignment="Center"/>
<TextBlock Name="Phase" FontSize="12" Opacity="0.85" HorizontalAlignment="Center"/>
</StackPanel>)X" + Btn(L"Start",L"START",kNeutral)
        + BtnPair(L"Running",Btn(L"Skip",L"Skip",kNeutral,0),Btn(L"Pause",L"Pause",kNeutral,1))
        + BtnPair(L"Paused",Btn(L"Reset",L"Reset",L"#B3A53838",0),Btn(L"Resume",L"Resume",L"#B3358A3A",1))
        + L"</Grid></Border>";
}
struct Session {
    int phase=0;
    bool started=false;
    ULONGLONG deadline=0, remaining=25*60000;
    void Advance(ULONGLONG start) {
        phase=(phase+1)%8;
        remaining=(phase==7 ? 15 : phase%2 ? 5 : 25)*60000;
        deadline=start+remaining;
    }
};
static Session session;
static void Wire(FrameworkElement const& root) {
    StyleTimerButtonHover(Get<Button>(root,L"Reset"));
    StyleTimerButtonHover(Get<Button>(root,L"Resume"));
    DispatcherTimer tick;
    tick.Interval(std::chrono::milliseconds(250));
    auto update=[weak=make_weak(root)] {
        auto r=weak.get();
        if (!r) return;
        auto& s=session;
        auto now=GetTickCount64();
        if (s.deadline && now>=s.deadline) {
            while (now>=s.deadline) s.Advance(s.deadline);
            MessageBeep(MB_ICONINFORMATION);
        }
        if (s.deadline) s.remaining=s.deadline-now;
        if (!startvisibility::visible) return;
        auto sec=(s.remaining+999)/1000;
        wchar_t time[24];
        swprintf_s(time,L"%02llu:%02llu",sec/60,sec%60);
        SetTimeText(Get<TextBlock>(r,L"Time"), time);
        std::wstring phase=s.phase==7 ? L"Long break" : s.phase%2 ? L"Break" : L"Focus";
        Get<TextBlock>(r,L"Phase").Text(phase+L"  "+std::to_wstring(s.phase/2+1)+L"/4");
        Show(Get<Button>(r,L"Start"),!s.started);
        Show(Get<Grid>(r,L"Running"),s.deadline!=0);
        Show(Get<Grid>(r,L"Paused"),s.started && !s.deadline);
    };
    for (auto name : {L"Start",L"Resume"})
        WIDGET_EVENT(Get<Button>(root,name), Click)([=](auto&&,auto&&){
            session.started=true;
            session.deadline=GetTickCount64()+session.remaining;
            update(); tick.Start();
        });
    WIDGET_EVENT(Get<Button>(root,L"Pause"), Click)([=](auto&&,auto&&){
        update(); session.deadline=0; tick.Stop(); update();
    });
    WIDGET_EVENT(Get<Button>(root,L"Reset"), Click)([=](auto&&,auto&&){session={}; tick.Stop(); update();});
    WIDGET_EVENT(Get<Button>(root,L"Skip"), Click)([=](auto&&,auto&&){session.Advance(GetTickCount64()); update();});
    auto schedule=[](DispatcherTimer const& clock,bool visible) {
        clock.Stop();
        auto now=GetTickCount64();
        auto delay=visible ? 250ULL : (session.deadline>now ? session.deadline-now : 1ULL);
        clock.Interval(std::chrono::milliseconds(delay));
        if (session.deadline) clock.Start();
    };
    WIDGET_EVENT(tick, Tick)([update,schedule](auto const& sender,auto&&){
        update();
        if (!startvisibility::visible) schedule(sender.template as<DispatcherTimer>(),false);
    });
    startvisibility::Bind(root,[tick,update,schedule](bool active){
        if (active) update();
        schedule(tick,active);
    });
    WIDGET_EVENT(root, Unloaded)([tick](auto&&,auto&&){tick.Stop();});
}
} // namespace pomodoro


namespace mixer {
static std::wstring Build() {
    return std::wstring(kTileOpen)+LR"X(
<Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/><RowDefinition Height="*"/></Grid.RowDefinitions>
<Button Name="Output" HorizontalAlignment="Stretch" HorizontalContentAlignment="Stretch"
 Height="28" MinHeight="0" MinWidth="0" Padding="5,0" CornerRadius="4" Background="#33FFFFFF" BorderThickness="0">
<Grid><FontIcon Name="DeviceIcon" Glyph="&#xE7F5;" FontSize="13" HorizontalAlignment="Left"/>
<TextBlock Name="Device" Text="Audio output" FontSize="12" TextTrimming="CharacterEllipsis" Margin="19,0,16,0"/>
<FontIcon Glyph="&#xE70D;" FontSize="11" HorizontalAlignment="Right"/></Grid></Button>
<Border Grid.Row="1" Name="Master" BorderThickness="0,0,0,1" BorderBrush="#33888888" Padding="0,2,7,2"/>
<Grid Grid.Row="2" Margin="0,0,-9,0">
<Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="16"/></Grid.ColumnDefinitions>
<ScrollViewer Name="Sources" VerticalScrollMode="Enabled" VerticalScrollBarVisibility="Hidden" HorizontalScrollBarVisibility="Disabled">
<StackPanel Name="Channels" Spacing="2"/></ScrollViewer>
<ScrollBar Name="SourceBar" Grid.Column="1" Orientation="Vertical" Width="16" MinWidth="0" MinHeight="0"
 SmallChange="32" IndicatorMode="MouseIndicator" Visibility="Collapsed"/>
</Grid>
<TextBlock Grid.Row="2" Name="Empty" Text="No audio apps" FontSize="12" Opacity="0.7" Margin="0,6,0,0" Visibility="Collapsed"/>
</Grid></Border>)X";
}
struct Channel {
    std::wstring key, label;
    int level;
    bool muted;
    std::wstring path;
    std::shared_ptr<IconData> icon;
};
struct Change { std::optional<int> level; std::optional<bool> mute; };
using Changes=std::map<std::wstring,Change>;
struct Output { std::wstring id,name; const wchar_t* glyph; };
static const wchar_t* DeviceGlyph(IPropertyStore* properties) {
    // Windhawk's uuid library omits PKEY_AudioEndpoint_FormFactor.
    static constexpr PROPERTYKEY formFactor={
        {0x1da5d803,0xd492,0x4edd,{0x8c,0x23,0xe0,0xc0,0xff,0xee,0x7f,0x0e}},0};
    PROPVARIANT type{};
    const wchar_t* glyph=L"\uE7F5";
    if (SUCCEEDED(properties->GetValue(formFactor,&type)) && type.vt==VT_UI4) {
        switch (type.ulVal) {
        case DigitalAudioDisplayDevice: glyph=L"\uE7F4"; break;
        case Headphones:
        case Headset: glyph=L"\uE7F6"; break;
        }
    }
    PropVariantClear(&type);
    return glyph;
}
struct View {
    weak_ref<FrameworkElement> root;
    Changes pending;
    std::vector<Channel> rows;
    std::vector<Output> outputs;
    std::wstring selected, requested;
    bool busy=false, updating=false, wide=false, tall=false, rebuild=true;
};
static std::wstring PinKey(Channel const& c) {
    // Keep pins stable across process restarts.
    auto& text=c.path.empty() ? c.label : c.path;
    uint64_t hash=14695981039346656037ULL;
    for (auto ch:text) hash=(hash^ch)*1099511628211ULL;
    return L"mixerPin"+std::to_wstring(hash);
}
static void SelectOutput(std::wstring const& id) {
    com_ptr<quicktoggle::AudioPolicy> policy;
    check_hresult(CoCreateInstance(guid(L"{870AF99C-171D-4F9E-AF0D-E63DF40C2BC9}"),nullptr,
        CLSCTX_ALL,guid(L"{F8679F50-850A-41CF-9C72-430F290290C8}"),policy.put_void()));
    for (auto role : {eConsole,eMultimedia,eCommunications})
        check_hresult(policy->SetDefaultEndpoint(id.c_str(),role));
}
struct MixerWindowSearch { DWORD pid; HWND window; };

static BOOL CALLBACK FindMixerWindowProc(HWND hwnd, LPARAM data) {
    auto& target=*reinterpret_cast<MixerWindowSearch*>(data);
    DWORD owner=0;
    GetWindowThreadProcessId(hwnd,&owner);
    if (owner!=target.pid || !IsWindowVisible(hwnd) || GetWindow(hwnd,GW_OWNER)) return TRUE;
    target.window=hwnd;
    return FALSE;
}

static void Identify(Channel& c,DWORD pid,std::vector<Channel> const& previous) {
    for (auto& old:previous) if (old.key==c.key) {
        c.label=old.label; c.path=old.path; c.icon=old.icon;
        return;
    }
    c.label=pid ? L"App "+std::to_wstring(pid) : L"System sounds";
    if (!pid) return;
    // Prefer the packaged app or window artwork over a generic host executable.
    MixerWindowSearch search{pid, nullptr};
    EnumWindows(FindMixerWindowProc, reinterpret_cast<LPARAM>(&search));
    AppInfo app;
    if (search.window) WindowIdentity(search.window,app.aumid,app.exe);
    if (app.exe.empty() || app.aumid.empty()) {
        if (HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid)) {
            wchar_t path[1024], id[256];
            DWORD length=ARRAYSIZE(path);
            UINT32 size=ARRAYSIZE(id);
            if (app.exe.empty() && QueryFullProcessImageNameW(process,0,path,&length)) app.exe=path;
            using GetId=LONG(WINAPI*)(HANDLE,UINT32*,PWSTR);
            static auto getId=reinterpret_cast<GetId>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"GetApplicationUserModelId"));
            if (app.aumid.empty() && getId && getId(process,&size,id)==ERROR_SUCCESS) app.aumid=id;
            CloseHandle(process);
        }
    }
    c.path=app.exe;
    auto icon=std::make_shared<IconData>();
    std::wstring name;
    // Prefer the shell's high-resolution asset over a stretched small window icon.
    LoadAppIcon(app,nullptr,*icon,name);
    if (!icon->w && search.window) GrabWindowIcon(search.window,*icon);
    if (!name.empty()) c.label=name;
    if (icon->w>0 && icon->h>0) c.icon=icon;
}
static void Read(std::vector<Channel>& rows, Changes const& changes,
                 std::vector<Output>& outputs, std::wstring& id, std::vector<Channel> const& previous) {
    com_ptr<IMMDeviceEnumerator> devices;
    check_hresult(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(devices.put())));
    com_ptr<IMMDeviceCollection> collection;
    check_hresult(devices->EnumAudioEndpoints(eRender,DEVICE_STATE_ACTIVE,collection.put()));
    UINT n=0;
    check_hresult(collection->GetCount(&n));
    for (UINT i=0;i<n;++i) {
        com_ptr<IMMDevice> item;
        com_ptr<IPropertyStore> props;
        if (FAILED(collection->Item(i,item.put())) || FAILED(item->OpenPropertyStore(STGM_READ,props.put()))) continue;
        auto key=quicktoggle::DeviceId(item.get());
        PROPVARIANT value{};
        if (SUCCEEDED(props->GetValue(PKEY_Device_FriendlyName,&value)) && value.vt==VT_LPWSTR)
            outputs.push_back({key,value.pwszVal,DeviceGlyph(props.get())});
        PropVariantClear(&value);
    }
    com_ptr<IMMDevice> device;
    check_hresult(devices->GetDefaultAudioEndpoint(eRender,eConsole,device.put()));
    id=quicktoggle::DeviceId(device.get());
    com_ptr<IAudioEndpointVolume> master;
    check_hresult(device->Activate(__uuidof(IAudioEndpointVolume),CLSCTX_INPROC_SERVER,nullptr,master.put_void()));
    if (auto it=changes.find(id);it!=changes.end()) {
        auto& change=it->second;
        if (change.level) check_hresult(master->SetMasterVolumeLevelScalar(*change.level/100.f,nullptr));
        if (change.mute) check_hresult(master->SetMute(*change.mute,nullptr));
    }
    float volume=0;
    BOOL muted=FALSE;
    check_hresult(master->GetMasterVolumeLevelScalar(&volume));
    check_hresult(master->GetMute(&muted));
    rows.push_back({id,L"Master volume",int(std::lround(volume*100)),!!muted});
    com_ptr<IAudioSessionManager2> manager;
    check_hresult(device->Activate(__uuidof(IAudioSessionManager2),CLSCTX_INPROC_SERVER,nullptr,manager.put_void()));
    com_ptr<IAudioSessionEnumerator> sessions;
    check_hresult(manager->GetSessionEnumerator(sessions.put()));
    int count=0;
    check_hresult(sessions->GetCount(&count));
    std::set<DWORD> seen;
    for (int i=0;i<count;++i) {
        com_ptr<IAudioSessionControl> control;
        if (FAILED(sessions->GetSession(i,control.put()))) continue;
        AudioSessionState state;
        if (FAILED(control->GetState(&state)) || state==AudioSessionStateExpired) continue;
        auto info=control.try_as<IAudioSessionControl2>();
        auto level=control.try_as<ISimpleAudioVolume>();
        DWORD pid=0;
        if (!info || !level || FAILED(info->GetProcessId(&pid))) continue;
        auto key=id+L"/"+std::to_wstring(pid);
        if (auto it=changes.find(key);it!=changes.end()) {
            auto& change=it->second;
            if (change.level) level->SetMasterVolume(*change.level/100.f,nullptr);
            if (change.mute) level->SetMute(*change.mute,nullptr);
        }
        if (FAILED(level->GetMasterVolume(&volume)) || FAILED(level->GetMute(&muted)) || !seen.insert(pid).second) continue;
        Channel c{key,L"",int(std::lround(volume*100)),!!muted};
        Identify(c,pid,previous);
        rows.push_back(std::move(c));
    }
}
static fire_and_forget Refresh(std::shared_ptr<View> view);
// Average the premultiplied BGRA pixels covered by each display pixel.
static Media::Imaging::WriteableBitmap MixerIcon(const IconData& icon, int target) {
    int w=std::min(icon.w,target), h=std::min(icon.h,target);
    Media::Imaging::WriteableBitmap bitmap(w,h);
    auto buffer=bitmap.PixelBuffer();
    auto dst=buffer.data();
    const double dx=double(icon.w)/w, dy=double(icon.h)/h;
    for (int y=0;y<h;++y) for (int x=0;x<w;++x) {
        double sum[4]{};
        for (int j=int(y*dy);j<icon.h && j<(y+1)*dy;++j) {
            double sy=std::min(j+1.,(y+1)*dy)-std::max(double(j),y*dy);
            for (int i=int(x*dx);i<icon.w && i<(x+1)*dx;++i) {
                double sx=std::min(i+1.,(x+1)*dx)-std::max(double(i),x*dx);
                auto pixel=icon.px.data()+4*(j*icon.w+i);
                for (int k=0;k<4;++k) sum[k]+=pixel[k]*sx*sy;
            }
        }
        for (double channel:sum) *dst++=static_cast<BYTE>(std::lround(channel/(dx*dy)));
    }
    bitmap.Invalidate();
    return bitmap;
}
static Grid MakeRow(std::shared_ptr<View> const& view,Channel const& c,bool master) {
    auto row=Markup::XamlReader::Load(LR"X(<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Background="Transparent">
<Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>
<Border Name="Badge" Background="#20888888" CornerRadius="6" Width="30" Height="30" Margin="0,0,8,0">
<FontIcon Glyph="&#xE8D6;" FontSize="17"/></Border>
<Grid Grid.Column="1">
<Grid VerticalAlignment="Top" Height="21">
<Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/><ColumnDefinition Width="Auto"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
<TextBlock Name="Label" FontSize="12" TextTrimming="CharacterEllipsis" VerticalAlignment="Center"/>
<TextBlock Name="Value" Grid.Column="1" FontSize="11" Opacity="0.8" VerticalAlignment="Center" Margin="2,0"/>
<Button Name="Pin" Grid.Column="2" Background="Transparent" BorderThickness="0" Padding="0" MinHeight="0" MinWidth="0" Width="21" Height="21"><FontIcon Glyph="&#xE718;" FontSize="13"/></Button>
<Button Name="Mute" Grid.Column="3" Background="Transparent" BorderThickness="0" Padding="0" MinHeight="0" MinWidth="0" Width="21" Height="21"><FontIcon FontSize="13"/></Button>
</Grid>
<Grid Name="Track" Margin="3,21,3,0" VerticalAlignment="Center" Height="22">
<Grid Margin="7,0" IsHitTestVisible="False">
<Border Height="4" CornerRadius="2" Background="{ThemeResource SystemControlForegroundBaseHighBrush}" Opacity="0.25"/>
<Border Name="Progress" Height="4" CornerRadius="2" HorizontalAlignment="Left" Width="0" Background="{ThemeResource SystemControlHighlightAccentBrush}"/>
<Ellipse Name="Handle" Width="14" Height="14" Margin="-7,0,0,0" HorizontalAlignment="Left" VerticalAlignment="Center"
 Fill="{ThemeResource SystemControlHighlightAccentBrush}" Stroke="White" StrokeThickness="2"/>
</Grid>
<Slider Name="Level" Opacity="0" Margin="-3,0" Padding="0" Height="22" MinWidth="0" MinHeight="0" Minimum="0" Maximum="100" StepFrequency="1" IsThumbToolTipEnabled="False"/>
</Grid>
</Grid></Grid>)X").as<Grid>();
    const bool full = view->wide && view->tall;
    row.Height(view->tall ? 50 : 33);
    auto track=Get<Grid>(row,L"Track");
    if (!view->tall) {
        track.Margin({3,18,3,0});
        track.Height(15);
        Get<Slider>(row,L"Level").Height(15);
    }
    // Keep native slider input, keyboard handling and accessibility under the Music visuals.
    auto paint=[weak=make_weak(row)] {
        auto r=weak.get();
        if (!r) return;
        auto track=Get<Grid>(r,L"Track");
        double x=std::max(0.,track.ActualWidth()-14.)*Get<Slider>(r,L"Level").Value()/100.;
        Get<Border>(r,L"Progress").Width(x);
        Get<FrameworkElement>(r,L"Handle").Margin({x-7,0,-7,0});
    };
    WIDGET_EVENT(track,SizeChanged)([paint](auto&&,auto&&){paint();});
    auto badge=Get<Border>(row,L"Badge");
    Show(badge,full);
    if (master) badge.Child().as<FontIcon>().Glyph(L"\uE767");
    if (full && c.icon) {
        auto& icon=*c.icon;
        if (icon.w>0 && icon.h>0 && icon.px.size()==size_t(icon.w)*icon.h*4) {
            auto root=view->root.get();
            auto xaml=root.XamlRoot();
            double scale=xaml ? xaml.RasterizationScale() : 1.;
            Image image;
            image.Width(24); image.Height(24);
            image.Source(MixerIcon(icon,std::max(1,int(std::lround(24*scale)))));
            badge.Child(image);
        }
    }
    auto label=Get<TextBlock>(row,L"Label");
    label.Text(master && !view->wide ? L"Master" : c.label);
    if (master) label.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    ToolTipService::SetToolTip(label,box_value(hstring(c.label)));
    auto pin=Get<Button>(row,L"Pin");
    auto mute=Get<Button>(row,L"Mute");
    if (!view->wide) {
        Show(mute,false);
        WIDGET_EVENT(row,PointerEntered)([mute](auto&&,auto&&){Show(mute,true);});
        WIDGET_EVENT(row,PointerExited)([mute](auto&&,auto&&){Show(mute,false);});
    }
    Show(pin,!master && view->wide);
    if (!master && !view->wide) {
        WIDGET_EVENT(row,PointerEntered)([pin](auto&&,auto&&){Show(pin,true);});
        WIDGET_EVENT(row,PointerExited)([pin](auto&&,auto&&){Show(pin,false);});
    }
    if (!master) {
        auto key=PinKey(c);
        bool pinned=userstore::GetInt(key.c_str(),0)!=0;
        if (pinned) pin.Content().as<FontIcon>().Foreground(Media::SolidColorBrush(
            Windows::UI::ViewManagement::UISettings().GetColorValue(Windows::UI::ViewManagement::UIColorType::Accent)));
        auto hint=pinned ? L"Unpin" : L"Pin to top";
        ToolTipService::SetToolTip(pin,box_value(hstring(hint)));
        Automation::AutomationProperties::SetName(pin,hint);
        WIDGET_EVENT(pin, Click)([view,key,pinned](auto&&,auto&&){
            userstore::SetInt(key.c_str(),!pinned);
            view->rebuild=true;
            Refresh(view);
        });
    }
    WIDGET_EVENT(Get<Button>(row,L"Mute"), Click)([view,key=c.key,weak=make_weak(row)](auto&&,auto&&){
        if (auto grid=weak.get()) {
            auto icon=Get<Button>(grid,L"Mute").Content().as<FontIcon>();
            bool mute=icon.Glyph()!=L"\uE74F";
            icon.Glyph(mute ? L"\uE74F" : L"\uE767");
            view->pending[key].mute=mute;
            Refresh(view);
        }
    });
    auto slider=Get<Slider>(row,L"Level");
    Automation::AutomationProperties::SetName(slider,c.label);
    WIDGET_EVENT(slider, ValueChanged)([view,paint,key=c.key,weak=make_weak(row)](auto&&,Primitives::RangeBaseValueChangedEventArgs const& e){
        paint();
        if (view->updating) return;
        int value=int(std::lround(e.NewValue()));
        if (auto grid=weak.get()) Get<TextBlock>(grid,L"Value").Text(std::to_wstring(value)+L"%");
        view->pending[key].level=value;
        Refresh(view);
    });
    return row;
}
static void Display(std::shared_ptr<View> const& view,FrameworkElement const& root) {
    auto children=Get<StackPanel>(root,L"Channels").Children();
    auto master=Get<Border>(root,L"Master");
    auto& rows=view->rows;
    Show(Get<TextBlock>(root,L"Empty"),rows.size()<=1);
    if (view->rebuild) {
        master.Padding(view->tall ? Thickness{0,2,7,2} : Thickness{0,0,7,0});
        Get<ScrollViewer>(root,L"Sources").Margin({0,view->tall ? 6.0 : 0.0,0,0});
        Get<StackPanel>(root,L"Channels").Spacing(view->tall ? 2 : 0);
        children.Clear();
        master.Child(nullptr);
    }
    for (size_t i=0;i<rows.size();++i) {
        auto& c=rows[i];
        if (view->rebuild) {
            auto row=MakeRow(view,c,i==0);
            if (!i) master.Child(row);
            else children.Append(row);
        }
        auto row=(!i ? master.Child() : children.GetAt(i-1)).as<Grid>();
        auto mute=Get<Button>(row,L"Mute");
        mute.Content().as<FontIcon>().Glyph(c.muted ? L"\uE74F" : L"\uE767");
        Automation::AutomationProperties::SetName(mute,(c.muted ? L"Unmute " : L"Mute ")+c.label);
        Get<Slider>(row,L"Level").Value(c.level);
        Get<TextBlock>(row,L"Value").Text(std::to_wstring(c.level)+L"%");
    }
    view->rebuild=false;
}
static fire_and_forget Refresh(std::shared_ptr<View> view) {
    lifetime::Operation operationGuard;
    if (g_stop) co_return;
    if (view->busy) co_return;
    view->busy=true;
    try {
        apartment_context ui;
        Changes changes;
        changes.swap(view->pending);
        std::wstring requested;
        requested.swap(view->requested);
        auto previous=view->rows;
        co_await resume_background();
        std::vector<Channel> rows;
        std::vector<Output> outputs;
        std::wstring selected;
        bool failed=false;
        if (!requested.empty()) try { SelectOutput(requested); } catch (...) { failed=true; }
        try { Read(rows,changes,outputs,selected,previous); } catch (...) { failed=true; }
        co_await ui;
        if (auto root=view->root.get(); root && startvisibility::visible && view->pending.empty() && view->requested.empty()) {
            std::wstring name=L"No output";
            const wchar_t* glyph=L"\uE7F5";
            for (auto& o:outputs) if (o.id==selected) { name=o.name; glyph=o.glyph; }
            Get<FontIcon>(root,L"DeviceIcon").Glyph(glyph);
            view->outputs=std::move(outputs);
            view->selected=selected;
            auto button=Get<Button>(root,L"Output");
            Get<TextBlock>(root,L"Device").Text(failed ? L"Unavailable" : name);
            button.IsEnabled(!view->outputs.empty());
            ToolTipService::SetToolTip(button,box_value(hstring(name)));
            if (rows.size()>1) {
                std::map<std::wstring,bool> pins;
                for (size_t i=1;i<rows.size();++i)
                    pins[rows[i].key]=userstore::GetInt(PinKey(rows[i]).c_str(),0)!=0;
                std::sort(rows.begin()+1,rows.end(),[&](auto& a,auto& b){
                    if (pins.at(a.key)!=pins.at(b.key)) return pins.at(a.key);
                    return a.label==b.label ? a.key<b.key : a.label<b.label;
                });
            }
            view->rebuild|=!std::equal(rows.begin(),rows.end(),previous.begin(),previous.end(),
                [](auto& a,auto& b){return a.key==b.key;});
            view->rows=std::move(rows);
            view->updating=true;
            Display(view,root);
        }
    } catch (...) { view->rebuild=true; }
    view->updating=false;
    view->busy=false;
    if ((!view->pending.empty() || !view->requested.empty()) && view->root.get()) Refresh(view);
}
static void Wire(FrameworkElement const& root) {
    auto view=std::make_shared<View>();
    view->root=make_weak(root);
    auto sources=Get<ScrollViewer>(root,L"Sources");
    auto bar=Get<Primitives::ScrollBar>(root,L"SourceBar");
    auto hovering=std::make_shared<bool>(false);
    auto sync=[weak=make_weak(root),hovering] {
        auto tile=weak.get();
        if (!tile) return;
        auto viewer=Get<ScrollViewer>(tile,L"Sources");
        auto bar=Get<Primitives::ScrollBar>(tile,L"SourceBar");
        // SizeChanged can precede the ScrollViewer's extent update.
        double viewport=viewer.ActualHeight();
        double range=std::max(0.0,Get<StackPanel>(tile,L"Channels").ActualHeight()-viewport);
        if (!*hovering || range<=0 || viewport<=0) {
            Show(bar,false);
            return;
        }
        bar.Maximum(range);
        bar.ViewportSize(viewport);
        bar.LargeChange(viewport);
        bar.Value(viewer.VerticalOffset());
        Show(bar,true);
    };
    WIDGET_EVENT(root,PointerEntered)([hovering,sync](auto&&,auto&&){*hovering=true; sync();});
    WIDGET_EVENT(root,PointerExited)([hovering,sync](auto&&,auto&&){*hovering=false; sync();});
    WIDGET_EVENT(sources,ViewChanged)([sync](auto&&,auto&&){sync();});
    WIDGET_EVENT(sources,SizeChanged)([sync](auto&&,auto&&){sync();});
    WIDGET_EVENT(Get<StackPanel>(root,L"Channels"),SizeChanged)([sync](auto&&,auto&&){sync();});
    WIDGET_EVENT(bar,Scroll)([weak=make_weak(sources)](auto&&,Primitives::ScrollEventArgs const& args){
        if (auto viewer=weak.get()) viewer.ChangeView(nullptr,args.NewValue(),nullptr,true);
    });
    auto output=Get<Button>(root,L"Output");
    output.IsEnabled(false);
    MenuFlyout devices;
    WIDGET_EVENT(devices, Opening)([view](auto const& sender,auto&&){
        auto menu=sender.template as<MenuFlyout>();
        menu.Items().Clear();
        for (auto& device:view->outputs) {
            ToggleMenuFlyoutItem item;
            item.Text(device.name);
            FontIcon icon;
            icon.Glyph(device.glyph);
            item.Icon(icon);
            item.IsChecked(device.id==view->selected);
            WIDGET_EVENT(item, Click)([view,id=device.id](auto&&,auto&&){view->requested=id; Refresh(view);});
            menu.Items().Append(item);
        }
    });
    WireWidgetMenu(output,devices);
    view->wide=Grid::GetColumnSpan(root)>1;
    view->tall=Grid::GetRowSpan(root)>1;
    WIDGET_EVENT(root, SizeChanged)([view](auto const& sender,auto&&){
        auto tile=sender.template as<FrameworkElement>();
        bool wide=Grid::GetColumnSpan(tile)>1, tall=Grid::GetRowSpan(tile)>1;
        if (wide==view->wide && tall==view->tall) return;
        view->wide=wide;
        view->tall=tall;
        view->rebuild=true;
        if (startvisibility::visible) Refresh(view);
    });
    DispatcherTimer timer;
    timer.Interval(std::chrono::seconds(2));
    startvisibility::Poll(root,timer,[view]{Refresh(view);});
}
} // namespace mixer

struct Widget {
    const wchar_t* name;
    int row, col;
    std::wstring (*build)();
    void (*wire)(FrameworkElement const&) = nullptr;
};
static const Widget kWidgets[] = {
    {L"Profile",0,0,ProfileWidget,WireProfile}, {L"Music",0,1,nullptr,mediaw::Wire},
    {L"Weather",0,3,WeatherWidget,weatherw::Wire}, {L"Network",1,0,NetWidget,sysstats::WireNet},
    {L"RAM",1,1,RamWidget,sysstats::WireRam}, {L"Clock",1,2,ClockWidget,WireClock},
    {L"Stopwatch",1,3,StopwatchWidget,WireStopwatch}, {L"CPU",2,0,CpuWidget,sysstats::WireCpu},
    {L"GPU",2,1,GpuWidget,sysstats::WireGpu}, {L"Timer",2,2,TimerWidget,WireTimer},
    {L"Quick launch",2,3,QuickLaunchWidget,WireQuickLaunch},
    {L"Notes",-1,0,notes::Build,notes::Wire},
    {L"Clipboard history",-1,0,clipboardhistory::Build,clipboardhistory::Wire},
    {L"Quick Toggle",-1,0,quicktoggle::Build,quicktoggle::Wire},
    {L"Wallpaper",-1,0,wallpaper::Build,wallpaper::Wire},
    {L"Photos",-1,0,photos::Build,photos::Wire},
    {L"Lyrics",-1,0,lyrics::Build,lyrics::Wire},
    {L"To-Do",-1,0,tasks::Build,tasks::Wire},
    {L"Pomodoro Timer",-1,0,pomodoro::Build,pomodoro::Wire},
    {L"Audio Mixer",-1,0,mixer::Build,mixer::Wire}
};

struct NativeShape { int width, height; };
static constexpr NativeShape kNativeShapes[] = {{2,1},{2,2},{2,3},{3,2}};

static INT32 NativeMask(const std::wstring& id) {
    cardhost::WidgetInfo info;
    return cardhost::ResolveWidget(id,info) ? info.sizeMask : 0;
}
static bool SupportsShape(INT32 mask, int width, int height) {
    for (auto [w,h] : kNativeShapes)
        if (w==width && h==height) return mask & (1 << cardhost::NativeSize(w,h));
    return false;
}
static std::wstring NativeDimensions(INT32 mask) {
    std::wstring result;
    for (auto [w,h] : kNativeShapes) {
        if (!SupportsShape(mask,w,h)) continue;
        if (!result.empty()) result+=L", ";
        result+=std::to_wstring(w)+L"×"+std::to_wstring(h);
    }
    return result.empty() ? L"Sizes unavailable" : result;
}

struct Placement {
    std::wstring id, title;
    int row, col, height, width;
    bool AllowedSize() const {
        if (id.starts_with(L"custom/")) return width>=1 && width<=2 && height>=1 && height<=2;
        return SupportsShape(NativeMask(id),width,height);
    }
};
struct Layout {
    bool showLabels = true;
    int rows = kRows, cols = kCols;
    std::vector<Placement> tiles;
    bool Fits(const Placement& p, int skip = -1, int other = -1) const {
        if (p.row < 0 || p.col < 0 || p.height < 1 || p.width < 1 ||
            p.height > rows || p.width > cols || p.row > rows-p.height || p.col > cols-p.width) return false;
        for (int i = 0; i < (int)tiles.size(); ++i) {
            const auto& q = tiles[i];
            if (i != skip && i != other && p.row < q.row+q.height && q.row < p.row+p.height &&
                p.col < q.col+q.width && q.col < p.col+p.width) return false;
        }
        return true;
    }
    bool Contains(const std::wstring& id) const {
        for (auto& tile : tiles) if (tile.id == id) return true;
        return false;
    }
    bool ContainsType(const std::wstring& id) const {
        for (const auto& tile : tiles) if (WidgetTypeId(tile.id) == id) return true;
        return false;
    }
};
static Placement NewCustomTile(const Widget& widget, int row, int col) {
    return {std::wstring(L"custom/")+widget.name, widget.name, row, col, 1, 1};
}

static Layout DefaultLayout() {
    Layout layout;
    for (auto& w : kWidgets) if (w.row >= 0)
        layout.tiles.push_back(NewCustomTile(w,w.row,w.col));
    return layout;
}
static constexpr int kMaxCells = 16;
static Layout LoadLayout() {
    std::vector<wchar_t> buffer(kPortableTextLimit + 1);
    if (!userstore::GetString(L"widgetLayoutV1",buffer.data(),buffer.size())) return DefaultLayout();
    std::wistringstream input(buffer.data());
    Layout layout;
    size_t count;
    if (!(input >> layout.rows >> layout.cols >> count) || layout.rows < 1 || layout.cols < 1 ||
        layout.rows > kMaxCells || layout.cols > kMaxCells || count > size_t(layout.rows*layout.cols)) return DefaultLayout();
    for (size_t i=0; i<count; ++i) {
        Placement p;
        if (!(input >> std::quoted(p.id) >> std::quoted(p.title) >> p.row >> p.col >> p.height >> p.width)
            || p.id.empty() || !layout.Fits(p)) return DefaultLayout();

        if (layout.Contains(p.id)) return DefaultLayout();
        layout.tiles.push_back(p);
    }
    int labels;
    if (!(input >> labels)) return DefaultLayout();
    layout.showLabels = labels != 0;
    return layout;
}
static void PublishSavedLayout(const Layout& layout) {
    SetQuickLaunchTracking(layout.ContainsType(L"custom/Quick launch"));
    std::set<std::wstring> ids;
    for (const auto& tile : layout.tiles)
        if (!tile.id.starts_with(L"custom/"))
            ids.insert(cardhost::LowerW(WidgetTypeId(tile.id)));
    cardhost::CommitNativeLayout(std::move(ids));
}

static bool SaveLayout(const Layout& layout) {
    std::wostringstream out;
    out << layout.rows << L' ' << layout.cols << L' ' << layout.tiles.size() << L' ';
    for (auto& p : layout.tiles)
        out << std::quoted(p.id) << L' ' << std::quoted(SingleLine(p.title)) << L' ' << p.row << L' ' << p.col
            << L' ' << p.height << L' ' << p.width << L' ';
    out << (layout.showLabels ? 1 : 0);
    auto data = out.str();
    if (data.size() > kPortableTextLimit || data.find_first_of(L"\r\n") != std::wstring::npos ||
        !userstore::SetString(L"widgetLayoutV1",data.c_str())) return false;
    PublishSavedLayout(layout);
    return true;
}

static void SetCells(Grid const& g, const Layout& layout, double size) {
    g.RowDefinitions().Clear();
    g.ColumnDefinitions().Clear();
    for (int i=0; i<layout.rows; ++i) {
        RowDefinition row; row.Height({size,GridUnitType::Pixel}); g.RowDefinitions().Append(row);
    }
    for (int i=0; i<layout.cols; ++i) {
        ColumnDefinition col; col.Width({size,GridUnitType::Pixel});
        g.ColumnDefinitions().Append(col);
    }
}
static void Place(FrameworkElement const& el,const Placement& p) {
    if (Grid::GetRow(el)!=p.row) Grid::SetRow(el,p.row);
    if (Grid::GetColumn(el)!=p.col) Grid::SetColumn(el,p.col);
    if (Grid::GetRowSpan(el)!=p.height) Grid::SetRowSpan(el,p.height);
    if (Grid::GetColumnSpan(el)!=p.width) Grid::SetColumnSpan(el,p.width);
}
static constexpr double kCaptionBand=28;
// Keep only a weak reference so replacing the Start tree can release the old grid.
static thread_local weak_ref<Grid> g_liveWidgets;
static thread_local weak_ref<StackPanel> g_widgetSection;
static thread_local size_t g_expectedChildren = 0;
static void EnsureWidgetBorder(FrameworkElement const& tile) {
    auto border = tile.try_as<Border>();
    if (auto profile = tile.try_as<HyperlinkButton>())
        border = profile.Content().try_as<Border>();
    if (auto grid = tile.try_as<Grid>()) {
        // Overlay the outline so full-bleed photos and charts keep their dimensions.
        if (grid.BorderBrush() && grid.BorderThickness().Left > 0) return;
        border = Border();
        border.IsHitTestVisible(false);
        border.CornerRadius({8,8,8,8});
        Grid::SetRowSpan(border, std::max(1, static_cast<int>(grid.RowDefinitions().Size())));
        Grid::SetColumnSpan(border, std::max(1, static_cast<int>(grid.ColumnDefinitions().Size())));
        grid.Children().Append(border);
    }
    if (!border || (border.BorderBrush() && border.BorderThickness().Left > 0)) return;
    border.BorderBrush(Media::SolidColorBrush(Windows::UI::Color{0x10,0,0,0}));
    border.BorderThickness({1,1,1,1});
}

static void RenderLayout(Grid const& grid, const Layout& layout) {
    g_liveWidgets = make_weak(grid);
    g_expectedChildren = layout.tiles.size() * (layout.showLabels ? 2 : 1);
    grid.Tag(box_value(layout.showLabels));
    double caption=layout.showLabels?kCaptionBand:0;
    double side=layout.showLabels?kTile:152;
    SetCells(grid,layout,side);
    for (auto row:grid.RowDefinitions()) row.Height({side+caption,GridUnitType::Pixel});
    grid.ColumnSpacing(layout.showLabels?kColumnGap:20);
    grid.RowSpacing(layout.showLabels?kRowGap-caption:20);
    auto children = grid.Children();
    std::map<std::wstring, FrameworkElement> retained;
    for (unsigned i=children.Size(); i>0; --i) {
        auto el=children.GetAt(i-1).as<FrameworkElement>();
        if(el.Name()==L"WH_WidgetCaption"){ children.RemoveAt(i-1); continue; }
        std::wstring id(unbox_value_or<hstring>(el.Tag(),L""));
        if (layout.Contains(id) &&
            !(el.Name() == L"WH_NativePreview" && cardhost::SavedNative(id))) {
            retained.insert_or_assign(id,el);
            continue;
        }
        if (id.find(L"custom/") != 0) cardhost::Detach(id);
        else if (WidgetTypeId(id)==L"custom/Weather") weatherw::Detach(id);
        else if (WidgetTypeId(id)==L"custom/Music") {
            std::lock_guard guard(mediaw::g_widgetLock);
            if (mediaw::g_w.ownerThread==GetCurrentThreadId() &&
                mediaw::g_w.play==Get<Button>(el,L"MusicPlay")) {
                mediaw::SetVisible(false);
                if (mediaw::g_w.progressTimer) mediaw::g_w.progressTimer.Stop();
                mediaw::g_w={};
            }
        }
        children.RemoveAt(i-1);
    }
    for (auto& p : layout.tiles) {
        FrameworkElement added{nullptr};
        try {
            FrameworkElement el{nullptr};
            if (auto it=retained.find(p.id); it!=retained.end()) el=it->second;
            if(layout.showLabels) {
                TextBlock label;
                label.Name(L"WH_WidgetCaption"); label.Text(p.title); label.FontSize(12);
                label.TextTrimming(TextTrimming::CharacterEllipsis);
                label.TextAlignment(TextAlignment::Center); label.VerticalAlignment(VerticalAlignment::Bottom);
                label.Margin({4,0,4,1}); label.IsHitTestVisible(false);
                Place(label,p); children.Append(label);
            }
            const auto typeId = WidgetTypeId(p.id);
            const bool music = typeId == L"custom/Music";
            const bool weather = typeId == L"custom/Weather";
            const bool quickLaunch = typeId == L"custom/Quick launch";
            if (el && (music || weather || quickLaunch) && (Grid::GetColumnSpan(el) != p.width ||
                                Grid::GetRowSpan(el) != p.height)) {
                unsigned index;
                if (children.IndexOf(el, index)) children.RemoveAt(index);
                el = nullptr;
            }
            if (el) {
                if (Grid::GetColumnSpan(el) != p.width || Grid::GetRowSpan(el) != p.height)
                    LayoutTimeTile(el,p.width,p.height);
                auto margin=el.Margin();
                if (margin.Left || margin.Top || margin.Right || margin.Bottom!=caption)
                    el.Margin({0,0,0,caption});
                Place(el,p);
                continue;
            }
            const Widget* custom = nullptr;
            for (auto& w : kWidgets) if (typeId == std::wstring(L"custom/")+w.name) { custom=&w; break; }
            auto x = weather ? BuildWeatherWidget(p.width, p.height) : music ? BuildMusicWidget(p.width, p.height) : custom ? custom->build() : cardhost::TileXaml(p.id.c_str());
            x.insert(x.find_first_of(L" >"), kNs);
            el = Markup::XamlReader::Load(x).as<FrameworkElement>();
            EnsureWidgetBorder(el);
            el.Tag(box_value(hstring(p.id))); el.Margin({0,0,0,caption}); Place(el,p); children.Append(el); added=el;
            if (custom) LayoutTimeTile(el,p.width,p.height);
            if (!custom) cardhost::Wire(el);
            else if (custom->wire) custom->wire(el);
            if (music && p.width==2 && p.height==2) lyrics::Wire(el);
            else if (music && p.width==2) lyrics::WireMusic(el,std::make_shared<lyrics::MusicView>());
        } catch (hresult_error const& e) {
            // A half-wired tile would otherwise look complete on the next open.
            if (added && !p.id.starts_with(L"custom/")) cardhost::Detach(p.id);
            if (added && WidgetTypeId(p.id)==L"custom/Weather") weatherw::Detach(p.id);
            unsigned index;
            if (added && children.IndexOf(added,index)) children.RemoveAt(index);
            Wh_Log(L"Widget %s: %s",p.title.c_str(),e.message().c_str());
        }
    }

}

static TextBlock Label(const std::wstring& text, double size) {
    TextBlock label; label.Text(text); label.FontSize(size);
    label.VerticalAlignment(VerticalAlignment::Center);
    return label;
}
static Button MakeButton(const wchar_t* text) {
    Button button; button.Content(box_value(hstring(text))); return button;
}

// The loaded editor page keeps its session alive. Its controls hold weak callbacks.
struct LayoutEditor;
static thread_local std::weak_ptr<LayoutEditor> activeEditor;
struct LayoutEditor : std::enable_shared_from_this<LayoutEditor> {
    Layout draft = LoadLayout();
    Grid live{nullptr}, page, canvas;
    Canvas gridViewport;
    Media::Animation::Storyboard gridMotion{nullptr};
    weak_ref<Grid> host;
    event_token unloaded{};
    TextBlock status;
    int selected = -1;
    Grid selectedFrame{nullptr};
    bool tracking=false;
    unsigned revision=0;
    static constexpr double cell = 96, gap = 4;

    void Message(const wchar_t* text) { status.Text(text); }
    using Vector3=Windows::Foundation::Numerics::float3;
    // Sample the editor's cubic Bezier timing curves for timed mode.
    static float Progress(float t, float x1, float x2) {
        if (t<=0 || t>=1) return t;
        float lo=0, hi=1;
        for(int i=0;i<16;++i) {
            float u=(lo+hi)*0.5f, v=1-u;
            float x=3*v*v*u*x1+3*v*u*u*x2+u*u*u;
            if(x<t) lo=u; else hi=u;
        }
        float u=(lo+hi)*0.5f;
        return u*u*(3-2*u);
    }
    template<class Animation,class Sample>
    static void TimedKeys(Animation const& animation,int ms,Sample sample) {
        auto hold=animation.Compositor().CreateStepEasingFunction(1);
        hold.IsFinalStepSingleFrame(true);
        animation.InsertKeyFrame(0.f,sample(0.f));
        for(int t=16;t<ms;t+=16) {
            float p=float(t)/ms;
            animation.InsertKeyFrame(p,sample(p),hold);
        }
        animation.InsertKeyFrame(1.f,sample(1.f),hold);
    }
    struct HomeState {
        UIElement element;
        Windows::UI::Composition::Visual visual;
        Vector3 scale,center;
        float opacity;
        bool hitTest;
    };
    bool closing=false,finished=false;
    Vector3 editorScale{1,1,1};
    std::vector<HomeState> home;
    Canvas viewportLayer;
    Grid editorFrame;
    Grid header;
    Media::ScaleTransform hostCorrection;
    Windows::Foundation::Rect visible{};
    bool hasViewport=false;

    void FitPage() {
        double width=viewportLayer.ActualWidth(), height=viewportLayer.ActualHeight();
        if (width<=0 || height<=0) return;
        double left=0, top=0, right=width, bottom=height;
        if (hasViewport) {
            left=std::clamp<double>(visible.X,0,width);
            top=std::clamp<double>(visible.Y,0,height);
            right=std::clamp<double>(double(visible.X)+visible.Width,left,width);
            bottom=std::clamp<double>(double(visible.Y)+visible.Height,top,height);
        }
        // Start can magnify the All Apps host independently of display DPI.
        // Measure its XAML units against the launcher root, in logical pixels.
        auto root=viewportLayer.XamlRoot();
        if (!root || !root.Content()) return;
        auto transform=viewportLayer.TransformToVisual(root.Content());
        auto origin=transform.TransformPoint({0,0});
        auto x=transform.TransformPoint({64,0}), y=transform.TransformPoint({0,64});
        double sx=std::hypot(x.X-origin.X,x.Y-origin.Y)/64;
        double sy=std::hypot(y.X-origin.X,y.Y-origin.Y)/64;
        if (!(sx>0 && sy>0)) return;
        hostCorrection.ScaleX(1/sx); hostCorrection.ScaleY(1/sy);
        Canvas::SetLeft(editorFrame,left); Canvas::SetTop(editorFrame,top);
        editorFrame.Width((right-left)*sx); editorFrame.Height((bottom-top)*sy);
    }
    static Button Action(const wchar_t* glyph,const wchar_t* name,bool showName=false) {
        Button button;
        button.Background(Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
        button.BorderThickness({0,0,0,0});
        button.Padding({7,4,7,4});
        FontIcon icon; icon.FontFamily(Media::FontFamily(L"Segoe Fluent Icons"));
        icon.Glyph(glyph); icon.FontSize(13);
        StackPanel content; content.Orientation(Orientation::Horizontal); content.Spacing(6);
        content.Children().Append(icon);
        if (showName) content.Children().Append(Label(name,12));
        button.Content(content);
        Automation::AutomationProperties::SetName(button,name);
        ToolTipService::SetToolTip(button,box_value(hstring(name)));
        return button;
    }
    enum class Gesture { Move, Width, Height };
    struct Slot { Button button; int row,col; bool shown; };
    std::vector<Slot> slots;
    std::vector<Grid> frames;
    int swapTarget=-1;
    static std::pair<double,double> Offset(Grid const& frame) {
        auto t=frame.RenderTransform().try_as<Media::CompositeTransform>();
        if(!t) return {0,0};
        return {t.TranslateX(),t.TranslateY()};
    }
    void Slide(int i,double x,double y,int delay=0) {
        auto& frame=frames[i];
        auto [left,top]=Offset(frame);
        Settle(frame,left,top,frame.Width(),frame.Height(),x,y,delay);
    }
    void PreviewSwap(int index,int target) {
        if(swapTarget==target) return;
        if(swapTarget>=0) Slide(swapTarget,0,0);
        swapTarget=target;
        if(target<0) return;
        auto& from=draft.tiles[index];
        auto& to=draft.tiles[target];
        Slide(target,(from.col-to.col)*(cell+gap),(from.row-to.row)*(cell+gap),150);
    }
    int hoverRow=-1,hoverCol=-1;
    void PreviewDrop(int index,int row,int col) {
        if(row==hoverRow && col==hoverCol) return;
        hoverRow=row; hoverCol=col;
        Layout candidate=draft;
        Move(candidate,index,row,col);
        int target=-1;
        for(int j=0;j<(int)draft.tiles.size();++j){
            if(j!=index && (candidate.tiles[j].row!=draft.tiles[j].row ||
                            candidate.tiles[j].col!=draft.tiles[j].col)){
                target=j; break;
            }
        }
        PreviewSwap(index,target);
        for(auto& slot:slots){
            auto& b=slot.button;
            bool show=candidate.Fits({L"",L"",slot.row,slot.col,1,1});
            if(show==slot.shown) continue;
            slot.shown=show;
            auto v=Hosting::ElementCompositionPreview::GetElementVisual(b);
            auto fade=v.Compositor().CreateScalarKeyFrameAnimation();
            if (g_smoothAnimation) fade.InsertKeyFrame(1,show?1.f:0.f);
            else TimedKeys(fade,120,[show](float t){return show ? t : 1.f-t;});
            fade.Duration(std::chrono::milliseconds(120));
            v.StartAnimation(L"Opacity",fade);
        }
    }
    // Track the pointer in board coordinates even when it leaves the original cell.
    // Commit on release, after routed input has finished using the old controls.
    static double Span(int n) { return n*(cell+gap)-gap; }
    static void Settle(Grid const& frame,double x,double y,double width,double height,
                       double toX=0,double toY=0,int delay=0) {
        using namespace Media::Animation;
        Media::CompositeTransform transform;
        transform.TranslateX(x); transform.TranslateY(y);
        frame.RenderTransform(transform);
        Storyboard story;
        if(delay) story.BeginTime(Windows::Foundation::TimeSpan{std::chrono::milliseconds(delay)});
        auto tween=[&](const wchar_t* property,double from,double to,bool layout=false){
            if(from==to) return;
            auto anim=WidgetTween(from,to,160,WidgetCurve::Out,layout);
            if(layout) Storyboard::SetTarget(anim,frame);
            else Storyboard::SetTarget(anim,transform);
            Storyboard::SetTargetProperty(anim,property);
            story.Children().Append(anim);
        };
        tween(L"TranslateX",x,toX); tween(L"TranslateY",y,toY);
        tween(L"Width",width,frame.Width(),true);
        tween(L"Height",height,frame.Height(),true);
        if(story.Children().Size()) story.Begin();
    }
    void Track(Grid const& frame,Grid const& hit,int index,Gesture kind) {
        struct Capture {
            double width=0,height=0;
            Media::CompositeTransform transform;
            bool active=false;
            uint32_t pointer=0;
            Windows::Foundation::Point origin{};
        };
        auto state=std::make_shared<Capture>();
        auto weak=weak_from_this();
        hit.ManipulationMode(Input::ManipulationModes::None);
        auto owner=make_weak(frame);
        WIDGET_EVENT(hit, PointerPressed)([weak,state,owner](auto const& sender,Input::PointerRoutedEventArgs const& e){
            auto session=weak.lock();
            auto item=owner.get();
            if (!session || !item || session->tracking || session->closing) return;
            auto point=e.GetCurrentPoint(session->canvas);
            if (!point.Properties().IsLeftButtonPressed()) return;
            auto target=sender.template as<Grid>();
            if (!target.CapturePointer(e.Pointer())) return;
            session->tracking=true;
            state->width=item.Width(); state->height=item.Height();
            state->transform=Media::CompositeTransform();
            item.RenderTransform(state->transform);
            Canvas::SetZIndex(item,1);
            item.Opacity(0.85);
            state->active=true; state->pointer=e.Pointer().PointerId();
            state->origin=point.Position(); e.Handled(true);
        });
        auto delta=[state](Windows::Foundation::Point point){
            return std::pair<int,int>{(int)std::round((point.X-state->origin.X)/(cell+gap)),
                                      (int)std::round((point.Y-state->origin.Y)/(cell+gap))};
        };
        WIDGET_EVENT(hit, PointerMoved)([weak,owner,state,delta,index,kind](auto&&,Input::PointerRoutedEventArgs const& e){
            auto session=weak.lock();
            if (!session || !state->active || state->pointer!=e.Pointer().PointerId() ||
                index>=(int)session->draft.tiles.size()) return;
            auto point=e.GetCurrentPoint(session->canvas).Position();
            auto [dx,dy]=delta(point);
            const auto& tile=session->draft.tiles[index];
            double x=point.X-state->origin.X,y=point.Y-state->origin.Y;
            auto& t=state->transform;
            auto item=owner.get();
            if(!item) return;
            if(kind==Gesture::Move) {
                t.TranslateX(x); t.TranslateY(y);
                session->PreviewDrop(index,tile.row+dy,tile.col+dx);
            } else if(kind==Gesture::Width) {
                item.Width(std::clamp(state->width+x,cell,Span(session->draft.cols-tile.col)));
                session->PreviewSize(index,dx,0);
            } else {
                item.Height(std::clamp(state->height+y,cell,Span(session->draft.rows-tile.row)));
                session->PreviewSize(index,0,dy);
            }
            if(kind==Gesture::Move)
                session->status.Text(L"Row "+std::to_wstring(tile.row+dy+1)+L" · Column "+std::to_wstring(tile.col+dx+1));
            else session->status.Text(std::to_wstring(tile.width+(kind==Gesture::Width?dx:0))+L" × "+
                                      std::to_wstring(tile.height+(kind==Gesture::Height?dy:0)));
            e.Handled(true);
        });
        WIDGET_EVENT(hit, PointerReleased)([weak,owner,state,delta,index,kind](auto const& sender,Input::PointerRoutedEventArgs const& e){
            auto session=weak.lock();
            if (!session || !state->active || state->pointer!=e.Pointer().PointerId()) return;
            auto [dx,dy]=delta(e.GetCurrentPoint(session->canvas).Position());
            state->active=false; session->tracking=false; e.Handled(true);
            sender.template as<Grid>().ReleasePointerCapture(e.Pointer());
            if(index>=(int)session->draft.tiles.size()) return;
            auto original=session->draft.tiles[index];
            auto item=owner.get();
            if(!item) return;
            session->canvas.Dispatcher().RunAsync(CoreDispatcherPriority::Normal,[weak,index,kind,dx,dy,original,t=state->transform,rev=session->revision,w=item.Width(),h=item.Height()]{
                auto s=weak.lock();
                if(!s || s->closing || s->finished || rev!=s->revision || !s->page.IsLoaded() ||
                   index>=(int)s->draft.tiles.size() || s->draft.tiles[index].id!=original.id) return;
                s->selected=index;
                const wchar_t* error=nullptr;
                std::vector<std::pair<double,double>> positions;
                if(kind==Gesture::Move) {
                    // Preserve the displayed positions even on release before the hover delay.
                    for(int j=0;j<(int)s->frames.size();++j){
                        auto [x,y]=Offset(s->frames[j]);
                        const auto& p=s->draft.tiles[j];
                        positions.emplace_back(x+p.col*(cell+gap),y+p.row*(cell+gap));
                    }
                    error=Move(s->draft,index,original.row+dy,original.col+dx);
                }
                else {
                    auto next=original;
                    if(kind==Gesture::Width) next.width+=dx; else next.height+=dy;
                    if(!next.AllowedSize()) error=L"This widget does not support that size.";
                    else if(!s->draft.Fits(next,index)) error=L"This size does not fit here.";
                    else s->draft.tiles[index]=next;
                }
                s->Draw();
                for(int j=0;j<(int)positions.size();++j){
                    if(j==index) continue;
                    const auto& q=s->draft.tiles[j];
                    auto [x,y]=positions[j];
                    x-=q.col*(cell+gap); y-=q.row*(cell+gap);
                    if(x!=0 || y!=0) Settle(s->frames[j],x,y,Span(q.width),Span(q.height));
                }
                if(error) s->Message(error);
                const auto& p=s->draft.tiles[index];
                Settle(s->selectedFrame,t.TranslateX()+(original.col-p.col)*(cell+gap),
                       t.TranslateY()+(original.row-p.row)*(cell+gap),
                       w,h);
            });
        });
        auto cancel=[weak,owner,state,index](auto&&,Input::PointerRoutedEventArgs const& e){
            if(!state->active || state->pointer!=e.Pointer().PointerId()) return;
            state->active=false;
            if(auto s=weak.lock()) {
                s->tracking=false; s->Message(L"Gesture canceled.");
                if(index<(int)s->draft.tiles.size()){
                    auto& p=s->draft.tiles[index];
                    s->PreviewDrop(index,p.row,p.col);
                    if(s->sizing==index && !s->closing && !s->finished){
                        s->PreviewSize(index,0,0);
                        s->sizing=-1;
                    }
                }
            }
            if(auto item=owner.get()){
                Canvas::SetZIndex(item,0); item.Opacity(1);
                auto& t=state->transform;
                double w=item.Width(),h=item.Height();
                item.Width(state->width); item.Height(state->height);
                Settle(item,t.TranslateX(),t.TranslateY(),w,h);
            }
        };
        WIDGET_EVENT(hit, PointerCanceled)(cancel);
        WIDGET_EVENT(hit, PointerCaptureLost)(cancel);
    }
    void Grip(Grid const& frame,int index,bool horizontal) {
        Grid hit;
        hit.Background(Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
        Border grip;
        grip.Background(Media::SolidColorBrush(Windows::UI::Color{180,150,150,150}));
        grip.CornerRadius({2,2,2,2});
        grip.Width(horizontal?3:24); grip.Height(horizontal?24:3);
        grip.HorizontalAlignment(HorizontalAlignment::Center);
        grip.VerticalAlignment(VerticalAlignment::Center);
        hit.Children().Append(grip);
        if (horizontal) { hit.Width(16); hit.HorizontalAlignment(HorizontalAlignment::Right); }
        else { hit.Height(16); hit.VerticalAlignment(VerticalAlignment::Bottom); }
        Track(frame,hit,index,horizontal?Gesture::Width:Gesture::Height);
        frame.Children().Append(hit);
    }
    // Keep the same wired controls throughout editing, including tiles that
    // were removed from the draft but may be restored by Discard.
    const Layout savedLayout=draft;
    Layout rendered=draft;
    bool restoreLayout=false;
    int sizing=-1,previewWidth=0,previewHeight=0;
    static FrameworkElement Source(Grid const& host,const std::wstring& id) {
        for(auto child:host.Children()){
            auto el=child.try_as<FrameworkElement>();
            if(el && unbox_value_or<hstring>(el.Tag(),L"")==id.c_str()) return el;
        }
        return nullptr;
    }
    void RestoreSources() {
        if(!restoreLayout) return;
        restoreLayout=false;
        RenderLayout(live,savedLayout);
    }
    void SyncSources() {
        if(closing || finished) return;
        Layout next=draft;
        // Always preview full tiles. Only the returning Start menu uses labels.
        next.showLabels=false;
        for(auto& old:savedLayout.tiles) if(!next.Contains(old.id)){
            next.tiles.push_back(old);
            next.rows=std::max(next.rows,old.row+old.height);
            next.cols=std::max(next.cols,old.col+old.width);
        }
        if(sizing>=0){
            next.tiles[sizing].width=previewWidth;
            next.tiles[sizing].height=previewHeight;
        }
        if(next.rows==rendered.rows && next.cols==rendered.cols &&
           next.showLabels==rendered.showLabels && next.tiles.size()==rendered.tiles.size() &&
           std::equal(next.tiles.begin(),next.tiles.end(),rendered.tiles.begin(),
               [](auto& a,auto& b){ return a.id==b.id && a.row==b.row && a.col==b.col &&
                                          a.width==b.width && a.height==b.height; })) return;
        restoreLayout=true;
        RenderLayout(live,next);
        rendered=std::move(next);
        live.UpdateLayout();
    }
    void PreviewSize(int index,int dx,int dy) {
        auto p=draft.tiles[index];
        p.width+=dx; p.height+=dy;
        if(!p.AllowedSize() || !draft.Fits(p,index)) p=draft.tiles[index];
        if(sizing==index && previewWidth==p.width && previewHeight==p.height) return;
        sizing=index; previewWidth=p.width; previewHeight=p.height;
        SyncSources();
        // Music switches templates at size boundaries, so its source visual
        // can change. Keep the pointer-capturing frame itself in place.
        auto preview=frames[index].Children().GetAt(0).as<Grid>();
        BindPreview(preview,p);
    }
    void AddPreview(Grid const& frame,const Placement& p) {
        Grid preview;
        preview.IsHitTestVisible(false); preview.Opacity(0.4);
        preview.CornerRadius({6,6,6,6});
        frame.Children().Append(preview);
        BindPreview(preview,p);
    }
    void BindPreview(Grid const& preview,const Placement& p) {
        auto source=Source(live,p.id);
        if(!source) return;
        try {
            using namespace Windows::UI::Composition;
            using Hosting::ElementCompositionPreview;
            auto visual=ElementCompositionPreview::GetElementVisual(source);
            auto comp=visual.Compositor();
            auto surface=comp.CreateVisualSurface();
            surface.SourceVisual(visual);
            auto size=comp.CreateExpressionAnimation(L"widget.Size");
            size.SetReferenceParameter(L"widget",visual);
            surface.StartAnimation(L"SourceSize",size);
            auto brush=comp.CreateSurfaceBrush(surface);
            brush.Stretch(CompositionStretch::Uniform);
            brush.HorizontalAlignmentRatio(0.5f);
            brush.VerticalAlignmentRatio(0.5f);
            auto sprite=comp.CreateSpriteVisual();
            sprite.RelativeSizeAdjustment({1,1});
            sprite.Brush(brush);
            ElementCompositionPreview::SetElementChildVisual(preview,sprite);
        } catch(hresult_error const& e) { Wh_Log(L"Live preview: %s",e.message().c_str()); }
    }
    void Draw(const Placement* freed=nullptr) {
        if(closing || finished) return;
        ++revision;
        if(gridMotion){
            gridMotion.Stop();
            gridMotion=nullptr;
        }
        gridViewport.Width(Span(draft.cols));
        gridViewport.Height(Span(draft.rows));
        gridViewport.Clip(nullptr);
        canvas.IsHitTestVisible(true);
        sizing=-1;
        if(!freed) SyncSources();
        swapTarget=-1;
        frames.clear();
        selectedFrame=nullptr;
        canvas.Children().Clear();
        slots.clear(); hoverRow=hoverCol=-1;
        SetCells(canvas,draft,cell);
        Grid group{nullptr};
        if(freed){
            group=Grid();
            Layout area; area.rows=freed->height; area.cols=freed->width;
            SetCells(group,area,cell);
            group.RowSpacing(gap); group.ColumnSpacing(gap);
            Place(group,*freed); canvas.Children().Append(group);
        }
        for (int r=0; r<draft.rows; ++r) for (int c=0; c<draft.cols; ++c) {
            bool empty=draft.Fits({L"",L"",r,c,1,1});
            auto add=Action(L"\uE710",L"Add widget");
            slots.push_back({add,r,c,empty});
            add.HorizontalAlignment(HorizontalAlignment::Stretch); add.VerticalAlignment(VerticalAlignment::Stretch);
            add.CornerRadius({6,6,6,6});
            add.Background(Media::SolidColorBrush(Windows::UI::Color{32,128,128,128}));
            if(!empty){
                add.IsHitTestVisible(false); add.IsTabStop(false);
                Hosting::ElementCompositionPreview::GetElementVisual(add).Opacity(0);
                Grid::SetRow(add,r); Grid::SetColumn(add,c); canvas.Children().Append(add);
                continue;
            }
            // Evaluate placement against the latest draft when the menu opens.
            MenuFlyout choices;
            WIDGET_EVENT(choices, Opening)([weak=weak_from_this(),r,c](auto const& sender,auto&&){
                if (auto session=weak.lock())
                    session->PopulateMenu(sender.template as<MenuFlyout>(),r,c);
            });
            WireWidgetMenu(add,choices);
            if(freed && r>=freed->row && r<freed->row+freed->height &&
               c>=freed->col && c<freed->col+freed->width){
                Grid::SetRow(add,r-freed->row); Grid::SetColumn(add,c-freed->col);
                group.Children().Append(add);
            } else {
                Grid::SetRow(add,r); Grid::SetColumn(add,c); canvas.Children().Append(add);
            }
        }
        if(freed){
            auto visual=Hosting::ElementCompositionPreview::GetElementVisual(group);
            visual.CenterPoint({float(Span(freed->width)/2),float(Span(freed->height)/2),0});
            Animate(visual,visual.Scale(),1.35f,1,0,1);
        }
        for (int i=0; i<(int)draft.tiles.size(); ++i) {
            const auto& p = draft.tiles[i];
            Button tile;
            auto title = Label(p.title,12); title.TextWrapping(TextWrapping::Wrap);
            title.TextAlignment(TextAlignment::Center);
            const bool light=editorFrame.RequestedTheme()==ElementTheme::Light;
            auto black=Media::SolidColorBrush(Windows::UI::Colors::Black());
            auto white=Media::SolidColorBrush(Windows::UI::Colors::White());
            title.Foreground(light?black:white);
            Border nameBackground;
            nameBackground.Background(light?white:Media::SolidColorBrush(Windows::UI::Color{255,56,56,56}));
            nameBackground.Padding({6,2,6,2});
            nameBackground.CornerRadius({4,4,4,4});
            nameBackground.Child(title);
            tile.Background(Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
            tile.Content(nameBackground); tile.HorizontalAlignment(HorizontalAlignment::Stretch);
            tile.VerticalAlignment(VerticalAlignment::Stretch);
            if (selected == i) tile.BorderThickness({3,3,3,3});
            Grid frame; Place(frame,p); canvas.Children().Append(frame);
            frames.push_back(frame);
            // Leave room to grow without clipping at the original cell boundary.
            Grid::SetColumnSpan(frame,draft.cols-p.col);
            Grid::SetRowSpan(frame,draft.rows-p.row);
            frame.HorizontalAlignment(HorizontalAlignment::Left);
            frame.VerticalAlignment(VerticalAlignment::Top);
            frame.Width(Span(p.width)); frame.Height(Span(p.height));
            AddPreview(frame,p);
            frame.Children().Append(tile);
            Grid surface;
            surface.Background(Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
            Track(frame,surface,i,Gesture::Move); frame.Children().Append(surface);
            if (selected==i) {
                selectedFrame=frame;
                const auto& current=draft.tiles[i];
                bool horizontal=current.id.starts_with(L"custom/"), vertical=horizontal;
                if (!horizontal) {
                    auto mask=NativeMask(current.id);
                    for (auto [w,h] : kNativeShapes) {
                        if (!SupportsShape(mask,w,h)) continue;
                        horizontal |= h==current.height && w!=current.width;
                        vertical |= w==current.width && h!=current.height;
                    }
                }
                if (horizontal) Grip(frame,i,true);
                if (vertical) Grip(frame,i,false);
                auto remove=Action(L"\uE738",L"Remove widget");
                remove.Width(24); remove.Height(24); remove.MinWidth(0); remove.MinHeight(0);
                remove.Padding({0,0,0,0}); remove.Margin({4,4,0,0});
                remove.CornerRadius({12,12,12,12});
                remove.Background(Media::SolidColorBrush(Windows::UI::Color{255,184,36,48}));
                remove.Foreground(Media::SolidColorBrush(Windows::UI::Colors::White()));
                remove.HorizontalAlignment(HorizontalAlignment::Left); remove.VerticalAlignment(VerticalAlignment::Top);
                WIDGET_EVENT(remove, Click)([weak=weak_from_this(),i](auto&&,auto&&){
                    if (auto session=weak.lock(); session && !session->tracking && session->selected==i) {
                        if (session->closing || session->finished || !session->selectedFrame ||
                            i<0 || i>=(int)session->draft.tiles.size()) return;
                        auto freed=session->draft.tiles[i];
                        auto outgoing=session->selectedFrame;
                        outgoing.IsHitTestVisible(false);
                        session->draft.tiles.erase(session->draft.tiles.begin()+i);
                        session->selected=-1;
                        session->Draw(&freed);
                        Canvas::SetZIndex(outgoing,2);
                        session->canvas.Children().Append(outgoing);
                        auto visual=Hosting::ElementCompositionPreview::GetElementVisual(outgoing);
                        visual.CenterPoint({float(Span(freed.width)/2),float(Span(freed.height)/2),0});
                        auto batch=visual.Compositor().CreateScopedBatch(Windows::UI::Composition::CompositionBatchTypes::Animation);
                        Animate(visual,visual.Scale(),1,0.55f,1,0,180);
                        lifetime::EndBatch(batch,[weak,outgoing]{
                            if(auto s=weak.lock(); s && !s->closing){
                                uint32_t slot;
                                if(s->canvas.Children().IndexOf(outgoing,slot)){
                                    s->canvas.Children().RemoveAt(slot);
                                    s->SyncSources();
                                }
                            }
                        });
                    }
                });
                frame.Children().Append(remove);
            }
            auto weak = weak_from_this();
            WIDGET_EVENT(tile, Click)([weak,i](auto&&,auto&&){ if (auto s=weak.lock()) { s->selected=i; s->Draw(); } });

        }
        std::wstring text=std::to_wstring(draft.rows)+L" rows × "+std::to_wstring(draft.cols)+L" columns";
        if (selected>=0) {
            auto& p=draft.tiles[selected];
            text+=L"   ·   "+p.title+L"   "+std::to_wstring(p.width)+L" × "+std::to_wstring(p.height);
        }
        if (selected>=0 && !draft.tiles[selected].id.starts_with(L"custom/"))
            text+=L"   ·   "+NativeDimensions(NativeMask(draft.tiles[selected].id));
        status.Text(text);
    }
    static const wchar_t* Move(Layout& draft,int i,int row,int col) {
        auto p=draft.tiles[i]; p.row=row; p.col=col;
        if (!draft.Fits(p,i)) {
            int target=-1;
            for (int j=0;j<(int)draft.tiles.size();++j) {
                auto& q=draft.tiles[j];
                if (j!=i && row>=q.row && row<q.row+q.height && col>=q.col && col<q.col+q.width) { target=j; break; }
            }
            if (target<0) return L"Drop the widget where its full size fits.";
            auto q=draft.tiles[target];
            p.row=q.row; p.col=q.col;
            q.row=draft.tiles[i].row; q.col=draft.tiles[i].col;
            if (!draft.Fits(p,i,target) || !draft.Fits(q,i,target) ||
                (p.row<q.row+q.height && q.row<p.row+p.height && p.col<q.col+q.width && q.col<p.col+p.width)) {
                return L"These widgets do not fit in each other's positions.";
            }
            draft.tiles[target]=q;
        }
        draft.tiles[i]=p; return nullptr;
    }
    void ResizeGrid(int dy,int dx) {
        if(tracking || closing || finished) return;
        int rows=draft.rows+dy, cols=draft.cols+dx;
        if (rows<1 || cols<1 || rows>kMaxCells || cols>kMaxCells) {
            Message(L"Choose between 1 and 16 rows or columns."); return;
        }
        for (const auto& tile:draft.tiles) {
            if (tile.row+tile.height>rows || tile.col+tile.width>cols) {
                Message(L"Move or remove widgets in the last row or column first."); return;
            }
        }
        // Animate the board's measured extent, not its scale. The centered
        // scroll content and both control rails follow the changing edge.
        using namespace Media::Animation;
        double width=gridViewport.ActualWidth(),height=gridViewport.ActualHeight();
        bool adding=dx+dy>0;
        if(gridMotion) Draw();
        draft.rows=rows; draft.cols=cols;
        // Keep the outgoing strip mounted until its fade finishes.
        if(adding) Draw();
        canvas.IsHitTestVisible(false);
        Media::RectangleGeometry clip;
        clip.Rect({0,0,float(width),float(height)});
        gridViewport.Clip(clip);
        gridViewport.Width(Span(cols)); gridViewport.Height(Span(rows));
        gridMotion=Storyboard();
        auto extent=[&](const wchar_t* property,double from,double to){
            if(from==to) return;
            auto motion=WidgetTween(from,to,260,WidgetCurve::InOut,true);
            Storyboard::SetTarget(motion,gridViewport);
            Storyboard::SetTargetProperty(motion,property);
            gridMotion.Children().Append(motion);
        };
        extent(L"Width",width,Span(cols));
        extent(L"Height",height,Span(rows));
        int edge=(dx?cols:rows)-(adding?1:0);
        for(auto& slot:slots){
            if((dx?slot.col:slot.row)!=edge) continue;
            auto visual=Hosting::ElementCompositionPreview::GetElementVisual(slot.button);
            visual.CenterPoint({dx?0.f:float(cell/2),dy?0.f:float(cell/2),0});
            Animate(visual,visual.Scale(),adding?0.72f:1.f,adding?1.f:0.72f,
                    adding?0.f:1.f,adding?1.f:0.f,260);
        }
        WIDGET_EVENT(gridMotion, Completed)([weak=weak_from_this(),rev=revision,adding](auto&&,auto&&){
            if(auto s=weak.lock(); s && s->revision==rev && !s->closing){
                s->gridMotion=nullptr;
                s->gridViewport.Clip(nullptr);
                s->canvas.IsHitTestVisible(true);
                if(!adding) s->Draw();
            }
        });
        if(gridMotion.Children().Size()) gridMotion.Begin();
        else Draw();
    }
    void PopulateMenu(MenuFlyout const& menu,int row,int col) {
        menu.Items().Clear();
        MenuFlyoutSubItem custom,native;
        custom.Text(L"Custom Widgets"); native.Text(L"Native Widgets");
        auto item=[&](MenuFlyoutSubItem const& group,Placement tile,const std::wstring& label){
            MenuFlyoutItem choice; choice.Text(label);
            choice.IsEnabled(!draft.ContainsType(tile.id) && draft.Fits(tile));
            WIDGET_EVENT(choice, Click)([weak=weak_from_this(),tile](auto&&,auto&&){
                if(auto s=weak.lock(); s && !s->draft.ContainsType(tile.id) && s->draft.Fits(tile) && (tile.id.starts_with(L"custom/") || tile.AllowedSize())){
                    s->draft.tiles.push_back(tile); s->selected=(int)s->draft.tiles.size()-1;
                    s->canvas.Dispatcher().RunAsync(CoreDispatcherPriority::Normal,[weak]{if(auto session=weak.lock()) session->Draw();});
                }
            });
            group.Items().Append(choice);
        };
        for(auto& w:kWidgets) item(custom,NewCustomTile(w,row,col),w.name);
        for(auto& w:cardhost::Catalog()) if(!w.type){
            auto name=w.title.empty()?w.id:w.title;
            Placement tile{w.id,name,row,col,0,0};
            for (auto [width,height] : kNativeShapes) {
                if (!SupportsShape(w.sizeMask,width,height)) continue;
                tile.width=width;
                tile.height=height;
                if (draft.Fits(tile)) break;
            }
            auto label=w.provider.empty()?name:name+L" ("+w.provider+L")";
            item(native,tile,label+L"   ·   "+NativeDimensions(w.sizeMask));
        }
        if(!native.Items().Size()){
            cardhost::RequestCatalog();
            MenuFlyoutItem empty;empty.Text(cardhost::g_catalogReady ? L"No native widgets available" : L"Loading widgets. Reopen this menu.");empty.IsEnabled(false);native.Items().Append(empty);
        }
        menu.Items().Append(custom);menu.Items().Append(native);
    }
    static void Animate(Windows::UI::Composition::Visual const& visual,Vector3 base,
                        float from,float to,float alphaFrom,float alphaTo,int zoomMs=320,
                        bool pageTransition=false) {
        auto comp=visual.Compositor();
        auto zoom=comp.CreateVector3KeyFrameAnimation();
        auto fade=comp.CreateScalarKeyFrameAnimation();
        int fadeMs=pageTransition?250:180;
        auto scaleAt=[base](float factor) {
            return Vector3{base.x*factor,base.y*factor,base.z};
        };
        if (g_smoothAnimation) {
            auto ease=comp.CreateCubicBezierEasingFunction({0.2f,0.0f},{0.2f,1.0f});
            auto zoomEase=pageTransition
                ? comp.CreateCubicBezierEasingFunction({0.22f,0.0f},{0.0f,1.0f})
                : ease;
            zoom.InsertKeyFrame(0,scaleAt(from));
            zoom.InsertKeyFrame(1,scaleAt(to),zoomEase);
            fade.InsertKeyFrame(0,alphaFrom);
            fade.InsertKeyFrame(1,alphaTo,ease);
        } else {
            TimedKeys(zoom,zoomMs,[=](float t) {
                float p=pageTransition ? Progress(t,0.22f,0.f) : Progress(t,0.2f,0.2f);
                return scaleAt(from+(to-from)*p);
            });
            TimedKeys(fade,fadeMs,[=](float t) {
                return alphaFrom+(alphaTo-alphaFrom)*Progress(t,0.2f,0.2f);
            });
        }
        zoom.Duration(std::chrono::milliseconds(zoomMs));
        fade.Duration(std::chrono::milliseconds(fadeMs));
        visual.StartAnimation(L"Scale",zoom); visual.StartAnimation(L"Opacity",fade);
    }
    void Transition(bool leaving) {
        // The header is a sibling of the full-page zoom layer.
        if(leaving) header.Opacity(0);
        constexpr int pageZoomMs=450;
        auto pivot=Windows::Foundation::Point{float(page.ActualWidth()/2),float(page.ActualHeight()/2)};
        auto editor=Hosting::ElementCompositionPreview::GetElementVisual(page);
        // Keep close cleanup tied to the same batch in both animation modes.
        auto batch=editor.Compositor().CreateScopedBatch(Windows::UI::Composition::CompositionBatchTypes::Animation);
        // Use the same on-screen pivot for every sibling in a split Start layout.
        // Capture it before any layer moves, and retain it for the reverse transition.
        if (!leaving) {
            for(auto& layer:home) {
                auto center=page.TransformToVisual(layer.element).TransformPoint(pivot);
                layer.visual.CenterPoint({center.X,center.Y,0});
            }
        }
        for(auto& layer:home) {
            Animate(layer.visual,layer.scale,leaving?0.68f:1.f,leaving?1.f:0.68f,
                    leaving?0.f:layer.opacity,leaving?layer.opacity:0.f,pageZoomMs,true);
        }
        if(!leaving) editorScale=editor.Scale();
        editor.CenterPoint({pivot.X,pivot.Y,0});
        Animate(editor,editorScale,leaving?1.f:2.f,leaving?2.f:1.f,leaving?1.f:0.f,leaving?0.f:1.f,pageZoomMs,true);
        if(leaving) lifetime::EndBatch(batch,[weak=weak_from_this()]{if(auto s=weak.lock())s->FinishClose();});
        else batch.End();
    }
    void Close() {
        if(closing || finished) return;
        closing=true; editorFrame.IsHitTestVisible(false);
        RestoreSources();
        Transition(true);
    }
    void FinishClose() {
        if(finished) return;
        finished=true;
        RestoreSources();
        page.Unloaded(unloaded);
        for (auto& saved:home) {
            saved.visual.StopAnimation(L"Scale"); saved.visual.StopAnimation(L"Opacity");
            saved.visual.CenterPoint(saved.center); saved.visual.Scale(saved.scale); saved.visual.Opacity(saved.opacity);
            saved.element.IsHitTestVisible(saved.hitTest);
        }
        home.clear();
        if (auto parent = host.get()) {
            uint32_t index;
            if (parent.Children().IndexOf(viewportLayer,index)) parent.Children().RemoveAt(index);
        }
    }
    void Open(Grid const& widgets) {
        live=widgets;
        Grid parent{nullptr};
        FrameworkElement branch{nullptr}, viewport{nullptr};
        Grid viewportGrid{nullptr};
        // The styler puts both scrolling panes in this wrapper. The stock
        // layout instead exposes the complete list as the AllAppsGrid control.
        for (DependencyObject node=live; node; node=Media::VisualTreeHelper::GetParent(node)) {
            auto el=node.try_as<FrameworkElement>();
            if (!el) continue;
            if (el.Name()==L"SideBySidePinnedWrapper" && (parent=el.try_as<Grid>())) {
                branch=nullptr; break;
            }
            // Older templates can expose just the scrolling viewport. Its
            // presenter already has the exact bounds between search and footer.
            if (el.try_as<ScrollContentPresenter>()) {
                auto owner=Media::VisualTreeHelper::GetParent(el).try_as<Grid>();
                if (owner) { viewport=el; viewportGrid=owner; }
            }
            if (el.Name()==L"AllAppsGrid") branch=el;
            if (branch && el!=branch) {
                parent=el.try_as<Grid>();
                if (parent) break;
                branch=el;
            }
        }
        if (!parent && viewportGrid) { parent=viewportGrid; branch=viewport; }
        if (!parent) { Wh_Log(L"No Start content grid for the widget editor"); return; }
        for (auto child : parent.Children()) {
            auto existing=child.try_as<FrameworkElement>();
            if (existing && existing.Name()==L"WH_WidgetEditor") return;
        }
        host=make_weak(parent);
        viewportLayer.Name(L"WH_WidgetEditor");
        Grid::SetRowSpan(viewportLayer,std::max(1,(int)parent.RowDefinitions().Size()));
        Grid::SetColumnSpan(viewportLayer,std::max(1,(int)parent.ColumnDefinitions().Size()));
        if (branch) {
            Grid::SetRow(viewportLayer,Grid::GetRow(branch)); Grid::SetColumn(viewportLayer,Grid::GetColumn(branch));
            Grid::SetRowSpan(viewportLayer,Grid::GetRowSpan(branch)); Grid::SetColumnSpan(viewportLayer,Grid::GetColumnSpan(branch));
            viewportLayer.Margin(branch.Margin());
        }
        Canvas::SetZIndex(viewportLayer,10000);
        editorFrame.TabFocusNavigation(Input::KeyboardNavigationMode::Cycle);
        editorFrame.RequestedTheme(live.ActualTheme());
        page.Background(Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
        page.Padding({24,12,24,12});
        RowDefinition top; top.Height({0,GridUnitType::Pixel}); page.RowDefinitions().Append(top);
        RowDefinition rest; rest.Height({1,GridUnitType::Star}); page.RowDefinitions().Append(rest);
        header.VerticalAlignment(VerticalAlignment::Top);
        header.Margin({24,12,24,0});
        Canvas::SetZIndex(header,1);
        WIDGET_EVENT(header, SizeChanged)([top](auto&&,SizeChangedEventArgs const& e){
            top.Height({e.NewSize().Height,GridUnitType::Pixel});
        });
        auto heading=Label(L"Edit widgets",14); heading.HorizontalAlignment(HorizontalAlignment::Left);
        header.Children().Append(heading);
        StackPanel actions; actions.Orientation(Orientation::Horizontal);
        actions.HorizontalAlignment(HorizontalAlignment::Right); header.Children().Append(actions);
        auto done=Action(L"\uE73E",L"Done",true), discard=Action(L"\uE733",L"Discard",true);
        WIDGET_EVENT(done, Click)([weak=weak_from_this()](auto&&,auto&&){
            if(auto session=weak.lock()){
                if(session->closing || session->finished) return;
                if(!SaveLayout(session->draft)){ session->Message(L"Could not save the layout."); return; }
                session->restoreLayout=false;
                RenderLayout(session->live,session->draft); session->Close();
            }
        });
        WIDGET_EVENT(discard, Click)([weak=weak_from_this()](auto&&,auto&&){if(auto session=weak.lock()) session->Close();});
        CheckBox labels;
        labels.Content(box_value(L"Show labels")); labels.FontSize(12); labels.MinWidth(0);
        labels.IsChecked(draft.showLabels);
        WIDGET_EVENT(labels, Click)([weak=weak_from_this()](auto const& sender,auto&&){
            if(auto session=weak.lock()){
                session->draft.showLabels=sender.template as<CheckBox>().IsChecked().Value();
            }
        });
        for (Control control : {labels.as<Control>(), done.as<Control>(), discard.as<Control>()}) {
            control.VerticalAlignment(VerticalAlignment::Center);
            control.VerticalContentAlignment(VerticalAlignment::Center);
            control.MinHeight(36);
            control.Padding({7,8,7,8});
        }
        actions.Children().Append(labels);
        actions.Children().Append(done); actions.Children().Append(discard);
        ScrollViewer scroller; scroller.HorizontalScrollMode(ScrollMode::Enabled);
        scroller.VerticalScrollMode(ScrollMode::Enabled);
        scroller.ZoomMode(ZoomMode::Disabled);
        scroller.HorizontalScrollBarVisibility(ScrollBarVisibility::Visible);
        scroller.VerticalScrollBarVisibility(ScrollBarVisibility::Visible);
        WIDGET_EVENT(scroller, SizeChanged)([](auto const& sender,SizeChangedEventArgs const& e){
            Media::RectangleGeometry bounds;
            auto size=e.NewSize(); bounds.Rect({0,0,size.Width,size.Height});
            sender.template as<ScrollViewer>().Clip(bounds);
        });
        Grid::SetRow(scroller,1); page.Children().Append(scroller);
        canvas.HorizontalAlignment(HorizontalAlignment::Left); canvas.VerticalAlignment(VerticalAlignment::Top);
        canvas.RowSpacing(gap); canvas.ColumnSpacing(gap);
        canvas.Background(Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
        scroller.HorizontalContentAlignment(HorizontalAlignment::Center);
        scroller.VerticalContentAlignment(VerticalAlignment::Center);
        Grid board; board.HorizontalAlignment(HorizontalAlignment::Center); board.VerticalAlignment(VerticalAlignment::Center);
        // Reserve space inside the scrollable content for the overlay scrollbars.
        board.Margin({10,10,10,10});
        for(int i=0;i<3;++i){ RowDefinition r;r.Height(GridLengthHelper::Auto());board.RowDefinitions().Append(r); }
        for(int i=0;i<2;++i){ ColumnDefinition c;c.Width(GridLengthHelper::Auto());board.ColumnDefinitions().Append(c); }
        status.FontSize(12); status.Margin({0,0,0,6}); board.Children().Append(status);
        gridViewport.HorizontalAlignment(HorizontalAlignment::Left);
        gridViewport.VerticalAlignment(VerticalAlignment::Top);
        WIDGET_EVENT(gridViewport, SizeChanged)([](auto const& sender,SizeChangedEventArgs const& e){
            if(auto clip=sender.template as<Canvas>().Clip()){
                auto size=e.NewSize();
                clip.Rect({0,0,size.Width,size.Height});
            }
        });
        gridViewport.Children().Append(canvas);
        Grid::SetRow(gridViewport,1); board.Children().Append(gridViewport);
        auto rail=[&](bool columns){
            StackPanel buttons;
            buttons.Orientation(columns?Orientation::Vertical:Orientation::Horizontal);
            buttons.HorizontalAlignment(HorizontalAlignment::Center); buttons.VerticalAlignment(VerticalAlignment::Center);
            for(int delta:{-1,1}){
                auto button=Action(columns?(delta<0?L"\uE76B":L"\uE76C"):(delta<0?L"\uE70E":L"\uE70D"),
                    columns?(delta<0?L"Remove column":L"Add column"):(delta<0?L"Remove row":L"Add row"));
                WIDGET_EVENT(button, Click)([weak=weak_from_this(),columns,delta](auto&&,auto&&){
                    if(auto session=weak.lock()) session->ResizeGrid(columns?0:delta,columns?delta:0);
                });
                buttons.Children().Append(button);
            }
            Grid::SetRow(buttons,columns?1:2); Grid::SetColumn(buttons,columns?1:0);
            board.Children().Append(buttons);
        };
        rail(true); rail(false); scroller.Content(board);
        auto weak=weak_from_this();
        Draw();
        WIDGET_EVENT(editorFrame, KeyDown)([weak](auto&&,Input::KeyRoutedEventArgs const& e){
            if (e.Key()==Windows::System::VirtualKey::Escape) {
                if (auto session=weak.lock()) { e.Handled(true); session->Close(); }
            }
        });
        for (auto child:parent.Children()) {
            if ((!branch || child==branch) && child.Visibility()==Visibility::Visible) {
                auto visual=Hosting::ElementCompositionPreview::GetElementVisual(child);
                home.push_back({child,visual,visual.Scale(),visual.CenterPoint(),visual.Opacity(),child.IsHitTestVisible()});
            }
        }
        // Canvas contributes no desired size to the shell. Preserve the home
        // layout so opening the editor cannot enlarge or collapse its viewport.
        WIDGET_EVENT(viewportLayer, SizeChanged)([weak](auto&&,auto&&){ if(auto s=weak.lock()) s->FitPage(); });
        WIDGET_EVENT(viewportLayer, EffectiveViewportChanged)([weak](auto&&,EffectiveViewportChangedEventArgs const& e){
            if(auto s=weak.lock()){
                s->visible=e.EffectiveViewport(); s->hasViewport=true; s->FitPage();
            }
        });
        editorFrame.RenderTransform(hostCorrection);
        editorFrame.Children().Append(page);
        editorFrame.Children().Append(header);
        viewportLayer.Children().Append(editorFrame);
        parent.Children().Append(viewportLayer);
        for(auto& saved:home) saved.element.IsHitTestVisible(false);
        viewportLayer.UpdateLayout(); FitPage(); page.UpdateLayout(); Transition(false);
        activeEditor=weak_from_this();
        unloaded=page.Unloaded([self=shared_from_this()](auto&&,auto&&){ self->FinishClose(); });
        done.Focus(FocusState::Programmatic);
    }
};
static StackPanel BuildSection(TextBlock const& heading) {
    StackPanel section;
    section.Name(L"WH_WidgetSection");
    // Make the padded sides hit-testable so wheel events reach the page.
    section.Background(Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
    section.Spacing(12);
    section.Margin({0,12,0,20});
    Grid bar,widgets;
    widgets.Name(kRootName); widgets.ColumnSpacing(kColumnGap); widgets.RowSpacing(kRowGap);
    widgets.HorizontalAlignment(HorizontalAlignment::Left);
    // The shell can put the heading inset on a nested template rather than on
    // the Recommended section itself. Measure it in our section's coordinates.
    WIDGET_EVENT(section, LayoutUpdated)([owner=make_weak(section), reference=make_weak(heading)](auto&&,auto&&){
        if (!startvisibility::visible) return;
        auto panel=owner.get();
        auto label=reference.get();
        if (!panel || !label || !label.IsLoaded() || panel.ActualWidth()<=0) return;
        try {
            double inset=label.TransformToVisual(panel).TransformPoint({0,0}).X;
            if (inset<0 || inset>=panel.ActualWidth()/2) return;
            if (std::abs(panel.Padding().Left-inset)>0.5)
                panel.Padding({inset,0,inset,0});
        } catch (hresult_error const&) {}
    });
    auto title=Label(L"Widgets",heading.FontSize());
    title.FontWeight(heading.FontWeight());
    title.HorizontalAlignment(HorizontalAlignment::Left);
    bar.Children().Append(title);
    auto edit=MakeButton(L"Edit widgets");
    StackPanel caption; caption.Orientation(Orientation::Horizontal); caption.Spacing(6);
    FontIcon pencil; pencil.FontFamily(Media::FontFamily(L"Segoe Fluent Icons")); pencil.Glyph(L"\uE70F"); pencil.FontSize(14);
    caption.Children().Append(pencil); caption.Children().Append(Label(L"Edit widgets",13));
    edit.Content(caption); edit.HorizontalAlignment(HorizontalAlignment::Right);
    edit.Background(Media::SolidColorBrush(Windows::UI::Colors::Transparent())); edit.BorderThickness({0,0,0,0});
    WIDGET_EVENT(edit, Click)([weak=make_weak(widgets)](auto&&,auto&&){
        if (auto g=weak.get()) {
            cardhost::RequestCatalog();
            try { std::make_shared<LayoutEditor>()->Open(g); }
            catch(hresult_error const& e){ Wh_Log(L"Opening widget editor: %s",e.message().c_str()); }
        }
    });
    bar.Children().Append(edit);
    ScrollViewer strip;
    strip.HorizontalScrollMode(ScrollMode::Enabled);
    strip.HorizontalScrollBarVisibility(ScrollBarVisibility::Auto);
    strip.VerticalScrollMode(ScrollMode::Disabled);
    strip.VerticalScrollBarVisibility(ScrollBarVisibility::Disabled);
    strip.ZoomMode(ZoomMode::Disabled);
    // Include gaps in the grid's wheel target. Nested controls get first
    // chance at the event, and the side padding is outside this route.
    widgets.Background(Media::SolidColorBrush(Windows::UI::Colors::Transparent()));
    WIDGET_EVENT(widgets, PointerWheelChanged)([weak=make_weak(strip)](auto const&, Input::PointerRoutedEventArgs const& e){
        auto viewer=weak.get();
        if (!viewer || viewer.ScrollableWidth()<=0) return;
        auto props=e.GetCurrentPoint(viewer).Properties();
        if (props.IsHorizontalMouseWheel()) return;
        double offset=viewer.HorizontalOffset()-props.MouseWheelDelta()*48.0/WHEEL_DELTA;
        viewer.ChangeView(std::clamp(offset,0.0,viewer.ScrollableWidth()),nullptr,nullptr,true);
        e.Handled(true);
    });
    // The first open can precede XAML Loaded. Apply cached data once the
    // descendants have joined the tree, without waiting for another poll.
    WIDGET_EVENT(widgets,Loaded)([](auto&&,auto&&) {
        if (g_stop || !startvisibility::visible) return;
        sysstats::RefreshVisible();
        weatherw::RefreshVisible();
    });
    strip.Content(widgets);
    section.Children().Append(bar); section.Children().Append(strip);
    RenderLayout(widgets,LoadLayout());
    return section;
}

// Locate a section boundary using actual ancestors, including templates supplied by stylers.
static bool InsertSection(FrameworkElement const& recommended, TextBlock const& heading) {
    auto branch=recommended;
    while (auto parent=Media::VisualTreeHelper::GetParent(branch)) {
        auto panel=parent.try_as<Panel>();
        uint32_t index=0;
        if (panel && panel.Children().IndexOf(branch,index)) {
            auto stack=panel.try_as<StackPanel>();
            auto grid=panel.try_as<Grid>();
            if (stack && stack.Orientation()==Orientation::Vertical) {
                auto section=BuildSection(heading);
                auto margin=branch.Margin(); section.Margin({margin.Left,12,margin.Right,20});
                stack.Children().InsertAt(index,section);
                lifetime::sections.emplace_back([parent=make_weak(stack), child=make_weak(section)] {
                    auto panel=parent.get();
                    uint32_t index;
                    if (panel && panel.Children().IndexOf(child.get(),index)) panel.Children().RemoveAt(index);
                });
                return true;
            }
            if (grid && grid.RowDefinitions().Size() && (Grid::GetRow(branch)>0 ||
                branch.Name()==L"TopLevelSuggestionsRoot" || branch.Name()==L"TopLevelSuggestionsListHeader")) {
                int row=Grid::GetRow(branch);
                if (row >= (int)grid.RowDefinitions().Size()) return false;
                auto section=BuildSection(heading);
                Grid::SetColumn(section,Grid::GetColumn(branch));
                Grid::SetColumnSpan(section,Grid::GetColumnSpan(branch));
                auto margin=branch.Margin(); section.Margin({margin.Left,12,margin.Right,20});
                RowDefinition def; def.Height(GridLengthHelper::Auto());
                // Use the same typed attached properties as the native Start layout.
                // If insertion fails, undo it before the next attempt.
                auto changes=std::make_shared<std::vector<lifetime::Cleanup>>();
                auto undo=[parent=make_weak(grid), child=make_weak(section), def, changes] {
                    auto panel=parent.get();
                    if (!panel) return;
                    uint32_t index;
                    if (auto item=child.get(); item && panel.Children().IndexOf(item,index))
                        panel.Children().RemoveAt(index);
                    auto rows=panel.RowDefinitions();
                    for (uint32_t i=0;i<rows.Size();++i) {
                        if (rows.GetAt(i)!=def) continue;
                        for (auto& restore:*changes) try { restore(); } catch (...) {}
                        rows.RemoveAt(i);
                        break;
                    }
                };
                grid.RowDefinitions().InsertAt(row,def);
                try {
                    for (auto child:grid.Children()) {
                        auto el=child.try_as<FrameworkElement>(); if(!el) continue;
                        int start=Grid::GetRow(el),span=Grid::GetRowSpan(el);
                        if (start>=row) {
                            changes->emplace_back([weak=make_weak(el),start] {
                                if (auto item=weak.get(); item && Grid::GetRow(item)==start+1)
                                    Grid::SetRow(item,start);
                            });
                            Grid::SetRow(el,start+1);
                        } else if (start+span>row) {
                            changes->emplace_back([weak=make_weak(el),span] {
                                if (auto item=weak.get(); item && Grid::GetRowSpan(item)==span+1)
                                    Grid::SetRowSpan(item,span);
                            });
                            Grid::SetRowSpan(el,span+1);
                        }
                    }
                    Grid::SetRow(section,row);
                    grid.Children().Append(section);
                    lifetime::sections.emplace_back(undo);
                } catch (...) {
                    undo();
                    throw;
                }
                return true;
            }
        }
        branch=parent.try_as<FrameworkElement>(); if(!branch) break;
    }
    return false;
}
static void EnsureClips(Grid const& wr) {
    for (auto c : wr.Children()) {
        auto el = c.try_as<FrameworkElement>();
        if (!el || el.Name()==L"WH_WidgetCaption" || el.ActualWidth() == 0) continue;
        auto vis = Hosting::ElementCompositionPreview::GetElementVisual(el);
        auto clip=vis.Clip().try_as<Windows::UI::Composition::RectangleClip>();
        if (clip && clip.Right()==(float)el.ActualWidth() && clip.Bottom()==(float)el.ActualHeight()) continue;
        Windows::Foundation::Numerics::float2 r{8, 8};
        vis.Clip(vis.Compositor().CreateRectangleClip(0, 0, (float)el.ActualWidth(), (float)el.ActualHeight(), r, r, r, r));
    }
}

static FrameworkElement FindNamed(DependencyObject o, std::wstring_view name) {
    if (auto fe = o.try_as<FrameworkElement>()) {
        if (std::wstring_view(fe.Name()) == name) return fe;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(o);
    for (int i = 0; i < count; i++) {
        if (auto r = FindNamed(Media::VisualTreeHelper::GetChild(o, i), name)) return r;
    }
    return nullptr;
}

// Sample the actual CategoryControl face, excluding its caption. Coordinates
// relative to the widget grid account for independent scaling of the two panes.
static void CategoryFaces(DependencyObject const& node,Grid const& widgets,
                          std::vector<Windows::Foundation::Rect>& faces) {
    if(faces.size()>=12 || node==widgets) return;
    if(auto grid=node.try_as<Grid>(); grid && grid.Name()==L"RootGrid") {
        auto owner=Media::VisualTreeHelper::GetParent(grid);
        if(owner && std::wstring_view(get_class_name(owner)).ends_with(L".CategoryControl")) {
            for(auto child:grid.Children()) {
                auto face=child.try_as<Border>();
                if(!face || face.Visibility()!=Visibility::Visible || face.ActualWidth()<1) continue;
                auto rect=face.TransformToVisual(widgets).TransformBounds(
                    {0,0,(float)face.ActualWidth(),(float)face.ActualHeight()});
                if(rect.Width>=48 && std::abs(rect.Width-rect.Height)<3) {
                    faces.push_back(rect); break;
                }
            }
            return;
        }
    }
    for(int i=0,n=Media::VisualTreeHelper::GetChildrenCount(node);i<n && faces.size()<12;++i)
        CategoryFaces(Media::VisualTreeHelper::GetChild(node,i),widgets,faces);
}
static void MatchCategoryGrid(UIElement const& root,Grid const& widgets) {
    if(!unbox_value_or<bool>(widgets.Tag(),true)) return;
    static thread_local ULONGLONG next=0;
    auto now=GetTickCount64(); if(now<next) return;
    next=now+5000;
    std::vector<Windows::Foundation::Rect> faces;
    CategoryFaces(root,widgets,faces);
    if(faces.empty()) return;
    double side=faces.front().Width;
    double horizontal=10000,vertical=10000;
    for(auto& a:faces) for(auto& b:faces) {
        if(std::abs(a.Y-b.Y)<2 && b.X-a.X>=side-1)
            horizontal=std::min(horizontal,(double)(b.X-a.X)-side);
        if(std::abs(a.X-b.X)<2 && b.Y-a.Y>=side-1)
            vertical=std::min(vertical,(double)(b.Y-a.Y)-side);
    }
    for(auto col:widgets.ColumnDefinitions()) if(std::abs(col.Width().Value-side)>0.5) col.Width({side,GridUnitType::Pixel});
    for(auto row:widgets.RowDefinitions()) if(std::abs(row.Height().Value-side-kCaptionBand)>0.5) row.Height({side+kCaptionBand,GridUnitType::Pixel});
    if(horizontal>=0 && horizontal<side && widgets.ColumnSpacing()!=horizontal)
        widgets.ColumnSpacing(horizontal);
    if(vertical>=0 && vertical<side) {
        auto spacing=std::max(0.0,vertical-kCaptionBand);
        if (widgets.RowSpacing()!=spacing) widgets.RowSpacing(spacing);
    }
}

static void Apply(UIElement root) {
    auto section=g_widgetSection.get();
    if (section) {
        // A styler can detach the section while keeping the same window root.
        DependencyObject node=section;
        while (node && node!=root) node=Media::VisualTreeHelper::GetParent(node);
        if (!node) section=nullptr;
    }
    if (!section) {
        section=FindNamed(root,L"WH_WidgetSection").try_as<StackPanel>();
        if (section) g_widgetSection=make_weak(section);
        else { g_widgetSection={}; g_liveWidgets={}; }
    }
    if (!section) {
        auto heading=FindNamed(root,L"TopLevelSuggestionsListHeaderText").try_as<TextBlock>();
        if (!heading) return;
        auto anchor=FindNamed(root,L"TopLevelSuggestionsRoot");
        if (!anchor) anchor=FindNamed(root,L"TopLevelSuggestionsListHeader");
        if (anchor) InsertSection(anchor,heading);
        return;
    }
    auto widgets=section.Children().GetAt(1).as<ScrollViewer>().Content().as<Grid>();
    if (widgets && g_liveWidgets.get()!=widgets) g_liveWidgets=make_weak(widgets);
    if (startvisibility::visible && widgets && widgets.ActualWidth()>0) {
        MatchCategoryGrid(root,widgets);
        EnsureClips(widgets);
    }
}

// ---------- Mod plumbing ----------

[[clang::no_destroy]] static std::optional<std::thread> g_thread;

static void CheckWidgetsOnOpen() {
    if (g_stop) return;
    auto window=Window::Current();
    if (!window) return;
    auto root=window.Content();
    if (!root) return;
    Apply(root);
    auto grid=g_liveWidgets.get();
    if (!grid || !grid.IsLoaded()) return;
    if (grid.Children().Size() != g_expectedChildren)
        RenderLayout(grid, LoadLayout());

    sysstats::RefreshVisible();
    weatherw::RefreshVisible();

    // Check the cached render result only. Providers and card data stay off the UI thread.
    std::lock_guard<std::mutex> lock(cardhost::g_tilesLock);
    for (auto const& tile : cardhost::g_tiles) {
        if (!tile->wired || tile->owner != GetCurrentThreadId() ||
            !tile->shownCard.empty() || tile->editing || !tile->actionEvent) continue;
        if (!cardhost::g_renderer) cardhost::g_rendererError.clear();
        tile->retryOnOpen = true;
        SetEvent(tile->actionEvent);
    }
}

static thread_local weak_ref<Window> watched;
static winrt::handle g_viewWake;
static std::atomic<bool> g_watchingStart{false};
static void WatchStartWindow(Window const& window) {

    if (watched.get() == window) {
        if (window.Visible()!=startvisibility::visible) {
            startvisibility::Set(window.Visible());
            if (startvisibility::visible) CheckWidgetsOnOpen();
        }
        return;
    }
    startvisibility::Set(window.Visible());
    auto weakWindow = make_weak(window);
    auto token=window.VisibilityChanged([](auto&&, auto const& args) {
        if (g_stop) return;
        startvisibility::Set(args.Visible());
        if (g_viewWake) SetEvent(g_viewWake.get());
        if (!args.Visible()) return;
        try { CheckWidgetsOnOpen(); }
        catch (...) { Wh_Log(L"Start-open refresh failed (%08X)",unsigned(to_hresult())); }
    });
    lifetime::sections.emplace_back([weakWindow,token] {
        if (auto w=weakWindow.get()) w.VisibilityChanged(token);
    });
    watched = weakWindow;
    g_watchingStart = true;
}

static void Worker() {
    bool initialized=false;
    try { init_apartment(apartment_type::multi_threaded); initialized=true; }
    catch (...) { Wh_Log(L"Start worker apartment (%08X)",unsigned(to_hresult())); }
    while (!g_stop) {
        VisitStartViews([] {
            if (g_stop) return;
            try {
                auto window=Window::Current();
                if (!window) return;
                try { WatchStartWindow(window); }
                catch (...) { Wh_Log(L"Visibility subscription failed (%08X)",unsigned(to_hresult())); }
                // Prepare a new window once, then rely on visibility changes while hidden.
                static thread_local weak_ref<Window> prepared;
                if (startvisibility::visible || prepared.get()!=window) {
                    prepared=make_weak(window);
                    if (auto root=window.Content()) Apply(root);
                }
            } catch (...) { Wh_Log(L"Widget update failed (%08X)",unsigned(to_hresult())); }
            try { cardhost::ReapRetiredTiles(); lifetime::Prune(); } catch (...) {}
        },CoreDispatcherPriority::Normal,false,true);
        DWORD delay = g_watchingStart && !startvisibility::visibleWindows ? 15000 : 1000;
        if (g_viewWake) WaitForSingleObject(g_viewWake.get(), delay);
        else Sleep(1000);
    }
    if (initialized) uninit_apartment();
}

static void RemoveWidgets() {
    startvisibility::Set(false);
    startvisibility::bindings.clear();
    for (auto& entry:lifetime::batches) entry->Disconnect();
    lifetime::batches.clear();
    if (auto editor=activeEditor.lock()) {
        try { editor->FinishClose(); } catch (...) {}
    }
    for (auto& weak:lifetime::menus) {
        try { if (auto menu=weak.get()) menu.Hide(); } catch (...) {}
    }
    lifetime::menus.clear();
    for (auto& entry:lifetime::subscriptions) {
        try { if (auto source=entry.source.get()) entry.remove(source); } catch (...) {}
    }
    lifetime::subscriptions.clear();
    activeWidgetEditor = {};
    widgetInputRoot = {};
    for (auto& entry:lifetime::tileCleanups) {
        try { entry.stop(); } catch (...) {}
    }
    lifetime::tileCleanups.clear();
    for (auto& remove:lifetime::sections) {
        try { remove(); } catch (...) { Wh_Log(L"Widget layout cleanup failed"); }
    }
    lifetime::sections.clear();
    watched={};
    g_widgetSection={};
    g_liveWidgets={};
    g_expectedChildren=0;
    sysstats::statsTiles.clear();
    {
        // Release XAML references on their owning thread after unlocking.
        mediaw::Ui retired;
        std::lock_guard guard(mediaw::g_widgetLock);
        if (mediaw::g_w.ownerThread == GetCurrentThreadId())
            retired = std::exchange(mediaw::g_w, mediaw::Ui{});
    }
    {
        std::lock_guard guard(weatherw::g_widgetLock);
        std::erase_if(weatherw::g_views, [](auto const& entry) {
            return entry.first.first == GetCurrentThreadId();
        });
    }
    std::vector<std::wstring> keys;
    {
        std::lock_guard guard(cardhost::g_tilesLock);
        for (auto& t:cardhost::g_tiles)
            if (t->wired && t->owner==GetCurrentThreadId()) keys.push_back(t->key);
    }
    for (auto& key:keys) cardhost::Detach(key);
    if (cardhost::rendererOwner==GetCurrentThreadId() && cardhost::g_renderer) {
        cardhost::g_renderer->Release();
        cardhost::g_renderer=nullptr;
    }
}

// Run on each owning XAML thread after previously posted low-priority work.
static void DrainViews() {
    VisitStartViews(RemoveWidgets,CoreDispatcherPriority::Low,true);
}

static bool g_isStartHost = false;

static bool IsStartHostProcess() {
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    return _wcsicmp(name, L"StartMenuExperienceHost.exe") == 0;
}

static BOOL StartHost_ModInit() {
    if (!userstore::Initialize()) return FALSE;
    g_stop=false;
    g_qlStop=false;
    lyrics::stopping=false;
    sysstats::LoadSettings();
    Wh_Log(L"Init in the Start menu process");
    g_smoothAnimation = Wh_GetIntSetting(L"smoothAnimation") != 0;
    weatherw::LoadSettings();
    sysstats::Start(true);
    lyrics::LoadSettings();
    mediaw::Start();
    weatherw::Start();
    PublishSavedLayout(LoadLayout());
    cardhost::Start();
    g_viewWake.attach(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    g_thread.emplace(Worker);
    return TRUE;
}

static void StartHost_ModSettingsChanged() {
    sysstats::LoadSettings();
    g_smoothAnimation = Wh_GetIntSetting(L"smoothAnimation") != 0;
    lyrics::LoadSettings();
    weatherw::SettingsChanged();
}

static void StartHost_ModUninit() {
    { std::lock_guard lock(g_qlWaitMu); g_qlStop = true; }
    if (g_qlWake) SetEvent(g_qlWake.get());
    g_stop = true;
    if (g_viewWake) SetEvent(g_viewWake.get());
    JoinWorker(g_thread);
    bool initialized=false;
    try { init_apartment(apartment_type::multi_threaded); initialized=true; }
    catch (...) { /* Windhawk may already have initialized a different apartment. */ }
    DrainViews();
    {
        std::vector<std::future<void>> jobs;
        std::lock_guard lock(lifetime::jobsLock);
        jobs.swap(lifetime::jobs);
    }
    lyrics::Stop();
    weatherw::Stop();
    mediaw::Stop();
    sysstats::Stop();
    cardhost::Stop();
    JoinWorker(g_qlThread);
    g_qlWake.close();
    while (lifetime::pending.load()) Sleep(10);
    {
        std::lock_guard guard(wallpaper::desktopLock);
        wallpaper::previous = {};
    }
    DrainViews();
    g_viewWake.close();
    startui::Reset(startui::Current());
    // Only release a library when it reports that no XAML objects still need it.
    for (auto module:{cardhost::g_hRendering,cardhost::g_hObjectModel}) {
        if (!module) continue;
        auto canUnload=reinterpret_cast<HRESULT (WINAPI*)()>(GetProcAddress(module,"DllCanUnloadNow"));
        const auto name = module == cardhost::g_hRendering ? L"Rendering" : L"ObjectModel";
        // Give deferred XAML releases a short chance to finish. Never force
        // an unload while a card or activation factory may still be alive.
        HRESULT ready = canUnload ? canUnload() : E_NOINTERFACE;
        for (int i = 0; ready == S_FALSE && i < 10; ++i) {
            Sleep(20);
            ready = canUnload();
        }
        if (ready == S_OK && FreeLibrary(module))
            Wh_Log(L"CardHost: released AdaptiveCards.%s.Uwp.dll reference", name);
        else
            Wh_Log(L"CardHost: kept AdaptiveCards.%s.Uwp.dll loaded (DllCanUnloadNow 0x%08X)", name, unsigned(ready));
    }
    if (initialized) uninit_apartment();
}

BOOL WhTool_ModInit() {
    if (!userstore::Initialize()) return FALSE;
    sysstats::LoadSettings();
    if (!sysstats::Start(false)) return FALSE;
    wallpaper::stopPicker = false;
    wallpaper::pickerStop.attach(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    if (!wallpaper::pickerStop) {
        sysstats::Stop();
        return FALSE;
    }
    try {
        wallpaper::pickerThread.emplace(wallpaper::PickerWorker);
    } catch (...) {
        wallpaper::pickerStop.close();
        sysstats::Stop();
        return FALSE;
    }
    Wh_Log(L"Started stats and folder picker helper (PID %lu)", GetCurrentProcessId());
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    sysstats::LoadSettings();
}

void WhTool_ModUninit() {
    wallpaper::StopPicker();
    sysstats::Stop();
}

// Windhawk tool-mod template with Start host dispatch before each callback.
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    if (IsStartHostProcess()) {
        g_isStartHost = true;
        return StartHost_ModInit();
    }

    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_isStartHost) {
        return;
    }

    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isStartHost) {
        StartHost_ModSettingsChanged();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isStartHost) {
        StartHost_ModUninit();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
