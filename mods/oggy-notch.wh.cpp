// ==WindhawkMod==
// @id              oggy-notch
// @name            Oggy Notch
// @description     Smooth dynamic notch with animated vector icons, music, side-by-side lyrics, real visualizer, downloads, USB drives, per-app volume, file converter, focus timer, app/URL dock and 15 themes
// @version         0.5.1
// @author          srinath4817r
// @github          https://github.com/srinath4817r
// @homepage        https://github.com/srinath4817r/oggy-notch
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -ld2d1 -ldwrite -ldwmapi -lwindowscodecs -lshlwapi -lshell32 -luser32 -lgdi32 -lpowrprof -lwinhttp -lsetupapi -luuid -lcomdlg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Oggy Notch

A smooth, single-file dynamic notch for Windows powered by Direct2D and spring
physics. Runs in a dedicated `windhawk.exe` tool process so it never crashes
Explorer.

## Features

- **Smart pill behavior:** When hidden, moving the mouse to the top center
  slides out the small collapsed pill first. **Click** to expand, and **click
  outside** to close immediately (dragging a file over the pill still opens
  the Shelf directly).
- **Scroll-wheel page switching:** Flick the mouse wheel over the open panel
  to slide smoothly across **Home, Music, Focus, Shelf, Devices, Alerts**.
  The gear opens Settings.
- **15 Themes & Backdrops:** `Default`, `Liquid`, `Warm`, `Dynamic`, `Frosted`,
  `Nothing`, `Win Mica`, `Titanium`, `Sakura`, `Carbon`, `E-Ink`, `Matrix`,
  `Royal`, `Origami`, and `Ocean` (animated bioluminescent wave) — selectable
  from Windhawk Settings or the 5 × 3 picker inside the notch.
- **Music & Side-by-Side Lyrics:** Album art, dynamic accent color, seek bar,
  real-time 4-bar WASAPI loopback audio equalizer, synced LRCLIB lyrics
  displayed side-by-side on the right, and a minimized lyric bar.
- **Home & App/URL Dock:** Live clock, weather, battery with live wattage
  (or voltage when BIOS hides rate), power mode with animated gauge, labeled
  quick toggles (**Wi-Fi** with SSID & no-internet indicator, **Bluetooth**
  with connected device name, **Alerts**, **Mic** — right-click Wi-Fi or
  Bluetooth for quick device lists!), and a 5-slot **Dock** for pinned **Apps,
  Folders, and URLs** (with auto-fetched real website favicons!).
- **Focus & Utilities:** Focus/Break ring timer, persistent To-Do list, water
  tracker, AI & Translate shortcuts.
- **File Shelf & Converter:** Drag files onto the Shelf, drag them back out,
  or select an image to convert to **JPG / PNG / WebP**, **Compress**, or
  bundle into a **PDF**. Also shows **CPU & RAM** rings and clipboard history.
- **Devices & USB Drives:** Fast Bluetooth & USB peripheral alerts (with
  headset battery %), plus removable USB/SSD drives with free-space bar, Open,
  and safe Eject.
- **Alerts & Real App Icons:** Real Windows app logos for notifications,
  unread badge dot, optional chime toggle, 2-second popups, and live
  **Popup Size slider (70%–140%)**.
- **System Popups & Pills:** Animated liquid charger connect/unplug, hover-
  expandable **Per-App Volume Mixer**, brightness, power mode, energy saver,
  camera/mic privacy dots (click orange mic dot to mute), download & Explorer
  transfer tracker, screen recording/cast pill, compact **Caps / Num / Fn /
  Language** mini pills, and idle ambient mode.

## Privacy

- **Lyrics:** Song title, artist, and duration are sent to `lrclib.net`.
- **Weather:** Only if you enter a city in Settings, it is sent to
  `open-meteo.com`.
- **URL Favicons:** Only for URLs you pin to the Dock, the domain is requested
  from `www.google.com/s2/favicons` to show the site icon.
- **Notifications, files, clipboard, and tasks** stay locally on your PC.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- style: attached
  $name: Notch style
  $options:
    - attached: Notch (joined to the top edge)
    - floating: Floating pill
- theme: default
  $name: Theme & backdrop
  $options:
    - default: Default (Matte Black)
    - liquid: Liquid Glass
    - warm: Warm Amber
    - dynamic: Dynamic Album Glow
    - mica: Frosted Slate
    - nothing: Nothing OS Dot-Matrix
    - winmica: Windows 11 Mica Acrylic
    - titanium: Brushed Titanium Industrial
    - sakura: Sakura Pastel Glass
    - carbon: Carbon Fiber Racing
    - eink: E-Ink Paper Minimalist
    - matrix: Emerald Matrix Terminal
    - royal: Royal Gold & Velvet
    - origami: Origami Folded Geometric
    - ocean: Ocean Bioluminescence Wave
- clickToOpen: true
  $name: Show small pill first (click to open full panel)
- scale: 100
  $name: Size (percent)
- popupScale: 100
  $name: Notification & popup pill size (percent, 70-140)
- topOffset: 0
  $name: Distance from the top (pixels)
- openDelay: 60
  $name: Hover delay when click-to-open is off (ms)
- autoHide: true
  $name: Auto hide when nothing is active
- hideDelay: 1000
  $name: Auto hide delay (ms)
- ambientMinutes: 3
  $name: Idle ambient mode after (minutes, 0 = off)
- popupSeconds: 2
  $name: Notification popup time (seconds)
- city: ""
  $name: City for weather (empty = no weather)
- focusMinutes: 25
  $name: Focus timer (minutes)
- breakMinutes: 5
  $name: Break (minutes)
- clock24: false
  $name: 24-hour clock
- media: true
  $name: Music
- lyrics: true
  $name: Online lyrics
- notifications: true
  $name: Windows notifications
- hideText: false
  $name: Hide notification text
- alertSound: false
  $name: Play chime on new alert
- volume: true
  $name: Volume popup & per-app mixer
- brightness: true
  $name: Brightness popup (laptop screens)
- battery: true
  $name: Charger, wattage and battery popups
- powerMode: true
  $name: Power mode popups
- devices: true
  $name: Device and Wi-Fi popups
- usbDrives: true
  $name: USB drive plug-in alerts & eject
- downloads: true
  $name: Download & file transfer tracker
- privacyDots: true
  $name: Camera & mic privacy dots
- recordingPill: true
  $name: Screen recording / cast pill
- capsLock: true
  $name: Caps/Num/Scroll Lock & language badges
- hideFullscreen: true
  $name: Hide in full screen apps and games
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <windowsx.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <commdlg.h>
#include <d2d1.h>
#include <d2d1helper.h>
#include <dbt.h>
#include <dwrite.h>
#include <dwmapi.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <objidl.h>
#include <ole2.h>
#include <powrprof.h>
#include <psapi.h>
#include <setupapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <wincodec.h>
#include <winhttp.h>
#include <winioctl.h>

#undef GetCurrentTime

#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Data.Xml.Dom.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <deque>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <tuple>
#include <vector>

using std::wstring;
namespace WF = winrt::Windows::Foundation;
namespace WM = winrt::Windows::Media::Control;
namespace WN = winrt::Windows::UI::Notifications;

////////////////////////////////////////////////////////////////////////////////
// Theme & Shared state

enum class Theme {
    Default, Liquid, Warm, Dynamic, Mica,
    Nothing, WinMica, Titanium, Sakura, Carbon,
    EInk, Matrix, Royal, Origami, Ocean
};

static constexpr int kThemeCount = 15;
static const wchar_t* kThemeIds[kThemeCount] = {
    L"default",  L"liquid",  L"warm",   L"dynamic", L"mica",
    L"nothing",  L"winmica", L"titanium", L"sakura", L"carbon",
    L"eink",     L"matrix",  L"royal",  L"origami", L"ocean"};
static const wchar_t* kThemeNames[kThemeCount] = {
    L"Default",  L"Liquid",  L"Warm",   L"Dynamic", L"Frosted",
    L"Nothing",  L"Win Mica", L"Titanium", L"Sakura", L"Carbon",
    L"E-Ink",    L"Matrix",  L"Royal",  L"Origami", L"Ocean"};

struct Settings {
    bool floating = false, clickToOpen = true, clock24 = false, media = true,
         lyrics = true, notifications = true, hideText = false,
         alertSound = false, volume = true, brightness = true, battery = true,
         powerMode = true, devices = true, usbDrives = true, downloads = true,
         privacyDots = true, recordingPill = true, capsLock = true,
         hideFullscreen = true, autoHide = true;
    Theme theme = Theme::Default;
    float scale = 1.0f;
    float popupScale = 1.0f;
    int topOffset = 0, openDelay = 60, popupMs = 3000, hideDelay = 1000,
        ambientMinutes = 3, focusMinutes = 25, breakMinutes = 5;
};

struct LyricLine {
    double time = 0;
    wstring text;
};

struct MediaState {
    bool has = false, playing = false, canSeek = false;
    wstring title, artist;
    double position = 0, duration = 0;
    ULONGLONG tick = 0;
    std::shared_ptr<const std::vector<BYTE>> art;
    int artSerial = 0;
    int trackSerial = 0;
    std::vector<LyricLine> lyrics;
};

struct Notice {
    wstring app, appId, title, body, time;
    std::shared_ptr<const std::vector<BYTE>> iconBytes;
};

struct DriveInfo {
    wchar_t letter = 0;
    wstring label;
    ULONGLONG totalBytes = 0;
    ULONGLONG freeBytes = 0;
};

struct TransferInfo {
    bool active = false;
    bool isExplorer = false;
    wstring name;
    wstring path;       // full path or folder
    ULONGLONG done = 0;
    ULONGLONG total = 0;
    float speedBps = 0;
    float percent = -1; // 0..1 when known, -1 indeterminate
    int etaSec = -1;
};

struct CompletedDownload {
    wstring name;
    wstring path;
};

struct WifiNet {
    wstring ssid;
    int signal = 0;  // 0..100
    bool connected = false;
    bool secured = false;
};

static Settings g_set;
static std::atomic<bool> g_setLyrics{true}, g_setMedia{true},
    g_setNotifications{true}, g_setDownloads{true}, g_setPrivacy{true},
    g_setUsb{true}, g_setRecording{true};
static wstring g_city;  // guarded by g_lock
static std::atomic<bool> g_reload{false}, g_dirty{true};
static std::mutex g_lock;

static MediaState g_media;
static std::deque<Notice> g_history;  // newest first
static std::deque<Notice> g_fresh;    // waiting to be shown as popups
static std::atomic<int> g_unreadAlerts{0};

static std::vector<DriveInfo> g_drives;  // guarded by g_lock
static TransferInfo g_transfer;          // guarded by g_lock
static std::deque<CompletedDownload> g_completedDownloads;

// Wi-Fi status & available networks
static wstring g_wifiSsid;                     // guarded by g_lock
static std::atomic<bool> g_wifiInternet{true}; // false = connected, No internet
static std::vector<WifiNet> g_wifiList;        // guarded by g_lock
static std::atomic<bool> g_scanWifiNow{false};

// Real audio visualizer (12 frequency bands, 0..1)
static std::atomic<float> g_vizBands[12]{};
static std::atomic<bool> g_vizWant{false};

static std::atomic<bool> g_camActive{false}, g_micActive{false};
static std::wstring g_camApp, g_micApp;  // guarded by g_lock

// Recording / Cast detection or manual timer
static std::atomic<bool> g_recDetected{false};
static std::wstring g_recSource;  // guarded by g_lock

// Static media & notification state

// Eject drive request
static std::atomic<wchar_t> g_ejectLetter{0};

enum MediaCommand { kCmdNone, kCmdPrev, kCmdToggle, kCmdNext };
static std::atomic<int> g_command{kCmdNone};
static std::atomic<double> g_seek{-1};

static HANDLE g_stop, g_wake, g_mediaEvent, g_lyricsEvent, g_deviceEvent,
    g_vizEvent;
static HANDLE g_threads[7];

static void Wake() {
    g_dirty = true;
    SetEvent(g_wake);
}

static bool Stopping(DWORD ms) {
    return WaitForSingleObject(g_stop, ms) == WAIT_OBJECT_0;
}

static void ClearMedia() {
    MediaState empty;
    empty.artSerial = g_media.artSerial + 1;
    empty.trackSerial = g_media.trackSerial + 1;
    g_media = std::move(empty);
}

// Switches on the in-notch settings page.
struct Toggle {
    const wchar_t* key;
    const wchar_t* label;
    bool Settings::*field;
};

static const Toggle kToggles[] = {
    {L"floating", L"Floating pill", &Settings::floating},
    {L"clickToOpen", L"Click to open", &Settings::clickToOpen},
    {L"autoHide", L"Auto hide", &Settings::autoHide},
    {L"clock24", L"24-hour clock", &Settings::clock24},
    {L"notifications", L"Notifications", &Settings::notifications},
    {L"hideText", L"Hide msg text", &Settings::hideText},
    {L"alertSound", L"Alert chime", &Settings::alertSound},
    {L"volume", L"Volume mixer", &Settings::volume},
    {L"brightness", L"Brightness", &Settings::brightness},
    {L"battery", L"Charger & W", &Settings::battery},
    {L"powerMode", L"Power mode", &Settings::powerMode},
    {L"devices", L"Device alerts", &Settings::devices},
    {L"usbDrives", L"USB drive alerts", &Settings::usbDrives},
    {L"downloads", L"Downloads", &Settings::downloads},
    {L"privacyDots", L"Privacy dots", &Settings::privacyDots},
    {L"recordingPill", L"Record pill", &Settings::recordingPill},
    {L"capsLock", L"Lock & lang", &Settings::capsLock},
    {L"hideFullscreen", L"Hide fullscreen", &Settings::hideFullscreen},
};

static wstring OverrideName(const Toggle& t) {
    return wstring(L"ui_") + t.key;
}

static Theme ParseTheme(const wchar_t* s) {
    if (!s) return Theme::Default;
    for (int i = 0; i < kThemeCount; i++) {
        if (wcscmp(s, kThemeIds[i]) == 0) {
            return static_cast<Theme>(i);
        }
    }
    return Theme::Default;
}

static void LoadSettings() {
    PCWSTR style = Wh_GetStringSetting(L"style");
    g_set.floating = style && wcscmp(style, L"floating") == 0;
    Wh_FreeStringSetting(style);

    PCWSTR theme = Wh_GetStringSetting(L"theme");
    g_set.theme = ParseTheme(theme);
    Wh_FreeStringSetting(theme);
    int themeOverride = Wh_GetIntValue(L"ui_theme", -1);
    if (themeOverride >= 0 && themeOverride < kThemeCount) {
        g_set.theme = static_cast<Theme>(themeOverride);
    }

    PCWSTR city = Wh_GetStringSetting(L"city");
    {
        std::lock_guard guard(g_lock);
        g_city = city ? city : L"";
    }
    Wh_FreeStringSetting(city);

    g_set.scale = std::clamp(Wh_GetIntSetting(L"scale"), 70, 200) / 100.0f;
    int psOverride = Wh_GetIntValue(L"ui_popupScale", -1);
    int psVal = psOverride >= 70 && psOverride <= 140
                    ? psOverride
                    : Wh_GetIntSetting(L"popupScale");
    if (psVal < 70 || psVal > 140) psVal = 100;
    g_set.popupScale = psVal / 100.0f;
    g_set.topOffset = std::clamp(Wh_GetIntSetting(L"topOffset"), 0, 200);
    g_set.openDelay = std::clamp(Wh_GetIntSetting(L"openDelay"), 0, 2000);
    g_set.hideDelay = std::clamp(Wh_GetIntSetting(L"hideDelay"), 300, 10000);
    g_set.ambientMinutes = std::clamp(Wh_GetIntSetting(L"ambientMinutes"), 0, 30);
    g_set.popupMs = std::clamp(Wh_GetIntSetting(L"popupSeconds"), 2, 15) * 1000;
    g_set.focusMinutes = std::clamp(Wh_GetIntSetting(L"focusMinutes"), 1, 180);
    g_set.breakMinutes = std::clamp(Wh_GetIntSetting(L"breakMinutes"), 1, 60);

    g_set.clickToOpen = Wh_GetIntSetting(L"clickToOpen") != 0;
    g_set.clock24 = Wh_GetIntSetting(L"clock24") != 0;
    g_set.media = Wh_GetIntSetting(L"media") != 0;
    g_set.lyrics = Wh_GetIntSetting(L"lyrics") != 0;
    g_set.notifications = Wh_GetIntSetting(L"notifications") != 0;
    g_set.hideText = Wh_GetIntSetting(L"hideText") != 0;
    g_set.alertSound = Wh_GetIntSetting(L"alertSound") != 0;
    g_set.volume = Wh_GetIntSetting(L"volume") != 0;
    g_set.brightness = Wh_GetIntSetting(L"brightness") != 0;
    g_set.battery = Wh_GetIntSetting(L"battery") != 0;
    g_set.powerMode = Wh_GetIntSetting(L"powerMode") != 0;
    g_set.devices = Wh_GetIntSetting(L"devices") != 0;
    g_set.usbDrives = Wh_GetIntSetting(L"usbDrives") != 0;
    g_set.downloads = Wh_GetIntSetting(L"downloads") != 0;
    g_set.privacyDots = Wh_GetIntSetting(L"privacyDots") != 0;
    g_set.recordingPill = Wh_GetIntSetting(L"recordingPill") != 0;
    g_set.capsLock = Wh_GetIntSetting(L"capsLock") != 0;
    g_set.autoHide = Wh_GetIntSetting(L"autoHide") != 0;
    g_set.hideFullscreen = Wh_GetIntSetting(L"hideFullscreen") != 0;

    for (const Toggle& t : kToggles) {
        int value = Wh_GetIntValue(OverrideName(t).c_str(), -1);
        if (value >= 0) {
            g_set.*t.field = value != 0;
        }
    }
    g_setLyrics = g_set.lyrics;
    g_setMedia = g_set.media;
    g_setNotifications = g_set.notifications;
    g_setDownloads = g_set.downloads;
    g_setPrivacy = g_set.privacyDots;
    g_setUsb = g_set.usbDrives;
    g_setRecording = g_set.recordingPill;
}

static wstring FormatTime(const SYSTEMTIME& st, bool h24) {
    wchar_t buf[32];
    if (h24) {
        swprintf_s(buf, L"%02d:%02d", st.wHour, st.wMinute);
    } else {
        int h = st.wHour % 12 ? st.wHour % 12 : 12;
        swprintf_s(buf, L"%d:%02d %ls", h, st.wMinute,
                   st.wHour < 12 ? L"AM" : L"PM");
    }
    return buf;
}

static wstring FormatBytes(ULONGLONG bytes) {
    wchar_t buf[40];
    double b = static_cast<double>(bytes);
    if (b >= 1073741824.0) {
        swprintf_s(buf, L"%.1f GB", b / 1073741824.0);
    } else if (b >= 1048576.0) {
        swprintf_s(buf, L"%.1f MB", b / 1048576.0);
    } else if (b >= 1024.0) {
        swprintf_s(buf, L"%.0f KB", b / 1024.0);
    } else {
        swprintf_s(buf, L"%llu B", bytes);
    }
    return buf;
}

static wstring FormatWatts(float watts) {
    wchar_t buf[24];
    if (watts >= 10.0f) {
        swprintf_s(buf, L"%.0f W", watts);
    } else {
        swprintf_s(buf, L"%.1f W", watts);
    }
    return buf;
}

static wstring Clock(double seconds) {
    int s = static_cast<int>(std::max(seconds, 0.0));
    wchar_t buf[24];
    if (s >= 3600) {
        swprintf_s(buf, L"%d:%02d:%02d", s / 3600, (s % 3600) / 60, s % 60);
    } else {
        swprintf_s(buf, L"%d:%02d", s / 60, s % 60);
    }
    return buf;
}

static std::string WideToUtf8(const wstring& w) {
    if (w.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, w.c_str(),
                                  static_cast<int>(w.size()), nullptr, 0,
                                  nullptr, nullptr);
    std::string out(len, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()),
                        out.data(), len, nullptr, nullptr);
    return out;
}

////////////////////////////////////////////////////////////////////////////////
// Media thread

static double Seconds(WF::TimeSpan span) {
    return std::chrono::duration<double>(span).count();
}

static std::vector<BYTE> ReadThumbnail(
    winrt::Windows::Storage::Streams::IRandomAccessStreamReference const& ref) {
    using namespace winrt::Windows::Storage::Streams;
    std::vector<BYTE> bytes;
    try {
        if (!ref) return bytes;
        auto stream = ref.OpenReadAsync().get();
        UINT32 size = static_cast<UINT32>(stream.Size());
        if (!size || size > 8 * 1024 * 1024) return bytes;
        Buffer buffer(size);
        auto result =
            stream.ReadAsync(buffer, size, InputStreamOptions::None).get();
        bytes.assign(result.data(), result.data() + result.Length());
    } catch (...) {
    }
    return bytes;
}

static DWORD WINAPI MediaThread(LPVOID) {
    winrt::init_apartment();
    WM::GlobalSystemMediaTransportControlsSessionManager manager{nullptr};
    wstring lastKey;
    int polls = 0;
    HANDLE handles[] = {g_stop, g_mediaEvent};

    while (WaitForMultipleObjects(2, handles, FALSE, 300) != WAIT_OBJECT_0) {
        if (!g_setMedia) {
            std::lock_guard guard(g_lock);
            if (g_media.has) {
                ClearMedia();
                lastKey.clear();
                Wake();
            }
            continue;
        }
        try {
            if (!manager) {
                manager = WM::GlobalSystemMediaTransportControlsSessionManager::
                              RequestAsync()
                                  .get();
            }
            auto session = manager.GetCurrentSession();
            if (!session) {
                std::lock_guard guard(g_lock);
                if (g_media.has) {
                    ClearMedia();
                    lastKey.clear();
                    Wake();
                }
                continue;
            }

            int command = g_command.exchange(kCmdNone);
            if (command == kCmdPrev) {
                session.TrySkipPreviousAsync().get();
            } else if (command == kCmdToggle) {
                session.TryTogglePlayPauseAsync().get();
            } else if (command == kCmdNext) {
                session.TrySkipNextAsync().get();
            }
            double seek = g_seek.exchange(-1);
            if (seek >= 0) {
                session
                    .TryChangePlaybackPositionAsync(
                        static_cast<int64_t>(seek * 10000000.0))
                    .get();
            }

            auto props = session.TryGetMediaPropertiesAsync().get();
            auto info = session.GetPlaybackInfo();
            auto timeline = session.GetTimelineProperties();
            bool playing =
                info.PlaybackStatus() ==
                WM::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                    Playing;
            double duration =
                Seconds(timeline.EndTime() - timeline.StartTime());
            double position = Seconds(timeline.Position());
            if (playing && duration > 0) {
                double age =
                    Seconds(winrt::clock::now() - timeline.LastUpdatedTime());
                if (age > 0 && age < 36000) {
                    position += age;
                }
            }
            position = std::clamp(position, 0.0, std::max(duration, 0.0));

            wstring title{props.Title()};
            wstring artist{props.Artist()};
            wstring key = title + L"\n" + artist;
            bool changed = key != lastKey;
            polls = changed ? 0 : polls + 1;
            lastKey = key;

            std::vector<BYTE> art;
            bool readArt = changed || polls == 3 || polls == 10;
            if (readArt) {
                art = ReadThumbnail(props.Thumbnail());
            }

            {
                std::lock_guard guard(g_lock);
                bool visibleChange =
                    !g_media.has || changed || g_media.playing != playing ||
                    std::fabs(g_media.duration - duration) > 1 ||
                    (!playing && std::fabs(g_media.position - position) > 1);
                g_media.has = !title.empty();
                g_media.title = title;
                g_media.artist = artist;
                g_media.playing = playing;
                g_media.canSeek = info.Controls().IsPlaybackPositionEnabled();
                g_media.position = position;
                g_media.duration = duration;
                g_media.tick = GetTickCount64();
                if (changed) {
                    g_media.trackSerial++;
                    g_media.lyrics.clear();
                    g_media.art = nullptr;
                    g_media.artSerial++;
                }
                if (readArt && !art.empty() &&
                    (!g_media.art || *g_media.art != art)) {
                    g_media.art =
                        std::make_shared<const std::vector<BYTE>>(std::move(art));
                    g_media.artSerial++;
                    visibleChange = true;
                }
                if (visibleChange) {
                    Wake();
                }
            }
            if (polls == 2) {
                SetEvent(g_lyricsEvent);
            }
        } catch (...) {
            manager = nullptr;
        }
    }
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Lyrics & Weather thread

static wstring UrlEncode(const wstring& text) {
    std::string utf8 = WideToUtf8(text);
    wstring out;
    for (unsigned char c : utf8) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out += static_cast<wchar_t>(c);
        } else {
            wchar_t buf[8];
            swprintf_s(buf, L"%%%02X", c);
            out += buf;
        }
    }
    return out;
}

static wstring HttpGet(const wchar_t* host, const wstring& path) {
    std::string body;
    HINTERNET session = WinHttpOpen(L"OggyNotch/0.3 (Windhawk mod)",
                                    WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                    nullptr, nullptr, 0);
    if (!session) return L"";
    WinHttpSetTimeouts(session, 4000, 4000, 4000, 6000);
    HINTERNET connect =
        WinHttpConnect(session, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET request =
        connect ? WinHttpOpenRequest(connect, L"GET", path.c_str(), nullptr,
                                     nullptr, nullptr, WINHTTP_FLAG_SECURE)
                : nullptr;
    if (request && WinHttpSendRequest(request, nullptr, 0, nullptr, 0, 0, 0) &&
        WinHttpReceiveResponse(request, nullptr)) {
        DWORD status = 0, size = sizeof(status);
        WinHttpQueryHeaders(
            request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            nullptr, &status, &size, nullptr);
        DWORD available = 0;
        while (status == 200 && body.size() < 1024 * 1024 &&
               WinHttpQueryDataAvailable(request, &available) && available) {
            std::string chunk(available, 0);
            DWORD read = 0;
            if (!WinHttpReadData(request, chunk.data(), available, &read)) {
                break;
            }
            body.append(chunk.data(), read);
        }
    }
    if (request) WinHttpCloseHandle(request);
    if (connect) WinHttpCloseHandle(connect);
    WinHttpCloseHandle(session);
    return wstring{winrt::to_hstring(body)};
}

static std::vector<LyricLine> ParseLrc(const wstring& lrc) {
    std::vector<LyricLine> lines;
    size_t start = 0;
    while (start < lrc.size()) {
        size_t end = lrc.find(L'\n', start);
        if (end == wstring::npos) end = lrc.size();
        wstring line = lrc.substr(start, end - start);
        start = end + 1;
        int minutes = 0;
        double seconds = 0;
        size_t close = line.find(L']');
        if (close == wstring::npos ||
            swscanf(line.c_str(), L"[%d:%lf", &minutes, &seconds) != 2) {
            continue;
        }
        wstring text = line.substr(close + 1);
        while (!text.empty() && iswspace(text.front())) text.erase(text.begin());
        lines.push_back({minutes * 60 + seconds, text});
    }
    return lines;
}

static wstring SyncedText(winrt::Windows::Data::Json::JsonObject const& object) {
    using winrt::Windows::Data::Json::JsonValueType;
    if (!object.HasKey(L"syncedLyrics") ||
        object.GetNamedValue(L"syncedLyrics").ValueType() !=
            JsonValueType::String) {
        return L"";
    }
    return wstring{object.GetNamedString(L"syncedLyrics")};
}

static wstring g_weather;  // guarded by g_lock

static void UpdateWeather(const wstring& city) {
    using namespace winrt::Windows::Data::Json;
    wstring result;
    try {
        JsonObject place{nullptr};
        if (!city.empty() &&
            JsonObject::TryParse(
                HttpGet(L"geocoding-api.open-meteo.com",
                        L"/v1/search?count=1&name=" + UrlEncode(city)),
                place) &&
            place.HasKey(L"results")) {
            auto first = place.GetNamedArray(L"results").GetObjectAt(0);
            JsonObject forecast{nullptr};
            if (JsonObject::TryParse(
                    HttpGet(L"api.open-meteo.com",
                            L"/v1/forecast?current=temperature_2m,weather_code"
                            L"&latitude=" +
                                std::to_wstring(
                                    first.GetNamedNumber(L"latitude")) +
                                L"&longitude=" +
                                std::to_wstring(
                                    first.GetNamedNumber(L"longitude"))),
                    forecast)) {
                auto now = forecast.GetNamedObject(L"current");
                int code = static_cast<int>(now.GetNamedNumber(L"weather_code"));
                const wchar_t* sky = code == 0    ? L"Clear"
                                     : code <= 3  ? L"Cloudy"
                                     : code <= 48 ? L"Fog"
                                     : code <= 67 ? L"Rain"
                                     : code <= 77 ? L"Snow"
                                     : code <= 82 ? L"Showers"
                                                  : L"Storm";
                wchar_t text[64];
                swprintf_s(text, L"%.0f\u00B0C %ls",
                           now.GetNamedNumber(L"temperature_2m"), sky);
                result = text;
            }
        }
    } catch (...) {
    }
    std::lock_guard guard(g_lock);
    if (g_weather != result) {
        g_weather = result;
        Wake();
    }
}

static std::vector<BYTE> HttpGetBytes(const wchar_t* host,
                                       const wstring& path) {
    std::vector<BYTE> body;
    HINTERNET session = WinHttpOpen(L"OggyNotch/0.4 (Windhawk mod)",
                                    WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                    nullptr, nullptr, 0);
    if (!session) return body;
    WinHttpSetTimeouts(session, 4000, 4000, 4000, 6000);
    HINTERNET connect =
        WinHttpConnect(session, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET request =
        connect ? WinHttpOpenRequest(connect, L"GET", path.c_str(), nullptr,
                                     nullptr, nullptr, WINHTTP_FLAG_SECURE)
                : nullptr;
    if (request && WinHttpSendRequest(request, nullptr, 0, nullptr, 0, 0, 0) &&
        WinHttpReceiveResponse(request, nullptr)) {
        DWORD status = 0, size = sizeof(status);
        WinHttpQueryHeaders(
            request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            nullptr, &status, &size, nullptr);
        DWORD available = 0;
        while (status == 200 && body.size() < 262144 &&
               WinHttpQueryDataAvailable(request, &available) && available) {
            size_t old = body.size();
            body.resize(old + available);
            DWORD read = 0;
            if (!WinHttpReadData(request, body.data() + old, available, &read)) {
                body.resize(old);
                break;
            }
            body.resize(old + read);
        }
    }
    if (request) WinHttpCloseHandle(request);
    if (connect) WinHttpCloseHandle(connect);
    WinHttpCloseHandle(session);
    return body;
}

static std::deque<wstring> g_faviconQueue;
static std::map<wstring, std::shared_ptr<const std::vector<BYTE>>> g_favicons;
static std::set<wstring> g_faviconTried;

static wstring UrlDomain(const wstring& url) {
    wstring u = url;
    size_t p = u.find(L"://");
    if (p != wstring::npos) u.erase(0, p + 3);
    size_t slash = u.find_first_of(L"/?#");
    if (slash != wstring::npos) u.resize(slash);
    return u;
}

static void ProcessFaviconQueue() {
    while (!Stopping(0)) {
        wstring domain;
        {
            std::lock_guard guard(g_lock);
            if (g_faviconQueue.empty()) break;
            domain = g_faviconQueue.front();
            g_faviconQueue.pop_front();
        }
        if (domain.empty()) continue;
        auto bytes = HttpGetBytes(
            L"www.google.com",
            L"/s2/favicons?sz=64&domain=" + UrlEncode(domain));
        if (!bytes.empty()) {
            std::lock_guard guard(g_lock);
            g_favicons[domain] =
                std::make_shared<const std::vector<BYTE>>(std::move(bytes));
            Wake();
        }
    }
}

static DWORD WINAPI LyricsThread(LPVOID) {
    using namespace winrt::Windows::Data::Json;
    winrt::init_apartment();
    HANDLE handles[] = {g_stop, g_lyricsEvent};
    wstring weatherCity;
    ULONGLONG weatherTime = 0;
    DWORD waited;
    while ((waited = WaitForMultipleObjects(2, handles, FALSE, 2000)) !=
           WAIT_OBJECT_0) {
        ProcessFaviconQueue();
        wstring city;
        {
            std::lock_guard guard(g_lock);
            city = g_city;
        }
        ULONGLONG now = GetTickCount64();
        if (city != weatherCity ||
            (!city.empty() && now - weatherTime > 30 * 60 * 1000)) {
            weatherCity = city;
            weatherTime = now;
            UpdateWeather(city);
        }
        if (waited != WAIT_OBJECT_0 + 1 || !g_setLyrics) continue;
        wstring title, artist;
        double duration;
        int serial;
        {
            std::lock_guard guard(g_lock);
            title = g_media.title;
            artist = g_media.artist;
            duration = g_media.duration;
            serial = g_media.trackSerial;
        }
        if (title.empty() || artist.empty()) continue;
        wstring query =
            L"track_name=" + UrlEncode(title) + L"&artist_name=" + UrlEncode(artist);
        std::vector<LyricLine> lines;
        try {
            JsonObject object{nullptr};
            if (duration > 0 &&
                JsonObject::TryParse(
                    HttpGet(L"lrclib.net",
                            L"/api/get?" + query + L"&duration=" +
                                std::to_wstring(static_cast<int>(duration + 0.5))),
                    object)) {
                lines = ParseLrc(SyncedText(object));
            }
            JsonArray array{nullptr};
            if (lines.empty() &&
                JsonArray::TryParse(
                    HttpGet(L"lrclib.net", L"/api/search?" + query), array)) {
                for (auto const& item : array) {
                    auto entry = item.GetObject();
                    double length = entry.GetNamedNumber(L"duration", 0);
                    if (duration > 0 && std::fabs(length - duration) > 4) {
                        continue;
                    }
                    lines = ParseLrc(SyncedText(entry));
                    if (!lines.empty()) break;
                }
            }
        } catch (...) {
        }
        std::lock_guard guard(g_lock);
        if (serial == g_media.trackSerial) {
            g_media.lyrics = std::move(lines);
            Wake();
        }
    }
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Notification thread

struct FoundNotice {
    long long id;
    Notice notice;
};

static wstring TimeFromFileTime(long long value, bool h24) {
    FILETIME ft{static_cast<DWORD>(value), static_cast<DWORD>(value >> 32)};
    SYSTEMTIME utc, local;
    if (!FileTimeToSystemTime(&ft, &utc) ||
        !SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local)) {
        return L"";
    }
    return FormatTime(local, h24);
}

static std::vector<FoundNotice> FromListener(
    WN::Management::UserNotificationListener const& listener) {
    std::vector<FoundNotice> found;
    try {
        auto list =
            listener.GetNotificationsAsync(WN::NotificationKinds::Toast).get();
        for (auto const& item : list) {
            FoundNotice f;
            f.id = item.Id();
            try {
                auto disp = item.AppInfo().DisplayInfo();
                f.notice.app = wstring{disp.DisplayName()};
                f.notice.appId = wstring{item.AppInfo().AppUserModelId()};
                auto logo = disp.GetLogo(WF::Size{64, 64});
                if (logo) {
                    auto bytes = ReadThumbnail(logo);
                    if (!bytes.empty()) {
                        f.notice.iconBytes =
                            std::make_shared<const std::vector<BYTE>>(
                                std::move(bytes));
                    }
                }
            } catch (...) {
                if (f.notice.app.empty()) f.notice.app = L"Notification";
            }
            try {
                auto binding = item.Notification().Visual().GetBinding(
                    WN::KnownNotificationBindings::ToastGeneric());
                if (binding) {
                    for (auto const& element : binding.GetTextElements()) {
                        wstring text{element.Text()};
                        if (f.notice.title.empty()) {
                            f.notice.title = text;
                        } else {
                            f.notice.body +=
                                (f.notice.body.empty() ? L"" : L" ") + text;
                        }
                    }
                }
                f.notice.time = TimeFromFileTime(
                    winrt::clock::to_file_time(item.CreationTime()).value,
                    g_set.clock24);
            } catch (...) {
            }
            found.push_back(std::move(f));
        }
    } catch (...) {
    }
    std::sort(found.begin(), found.end(),
              [](auto& a, auto& b) { return a.id < b.id; });
    return found;
}

struct Sqlite {
    int(WINAPI* open)(const char*, void**, int, const char*);
    int(WINAPI* close)(void*);
    int(WINAPI* busy)(void*, int);
    int(WINAPI* prepare)(void*, const char*, int, void**, const char**);
    int(WINAPI* step)(void*);
    int(WINAPI* finalize)(void*);
    long long(WINAPI* int64)(void*, int);
    const void*(WINAPI* blob)(void*, int);
    int(WINAPI* bytes)(void*, int);
    bool ok = false;

    void Load() {
        HMODULE m = LoadLibraryExW(L"winsqlite3.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!m) return;
        auto get = [m](auto& fn, const char* name) {
            fn = reinterpret_cast<std::remove_reference_t<decltype(fn)>>(
                GetProcAddress(m, name));
            return fn != nullptr;
        };
        ok = get(open, "sqlite3_open_v2") && get(close, "sqlite3_close") &&
             get(busy, "sqlite3_busy_timeout") &&
             get(prepare, "sqlite3_prepare_v2") && get(step, "sqlite3_step") &&
             get(finalize, "sqlite3_finalize") &&
             get(int64, "sqlite3_column_int64") &&
             get(blob, "sqlite3_column_blob") &&
             get(bytes, "sqlite3_column_bytes");
    }
};

static wstring CleanAppName(wstring id) {
    if (size_t p = id.find(L'!'); p != wstring::npos) id.resize(p);
    if (size_t p = id.rfind(L'\\'); p != wstring::npos) id.erase(0, p + 1);
    if (id.size() > 4 && _wcsicmp(id.c_str() + id.size() - 4, L".exe") == 0) {
        id.resize(id.size() - 4);
    }
    if (size_t p = id.find(L'_'); p != wstring::npos) id.resize(p);
    if (size_t p = id.rfind(L'.'); p != wstring::npos) id.erase(0, p + 1);
    return id.empty() ? L"Notification" : id;
}

static std::vector<FoundNotice> FromDatabase(Sqlite& sql) {
    std::vector<FoundNotice> found;
    if (!sql.ok) return found;
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(
            L"%LOCALAPPDATA%\\Microsoft\\Windows\\Notifications\\wpndatabase.db",
            path, MAX_PATH)) {
        return found;
    }
    std::string utf8 = WideToUtf8(path);
    void* db = nullptr;
    if (sql.open(utf8.c_str(), &db, 1, nullptr) != 0) {
        if (db) sql.close(db);
        return found;
    }
    sql.busy(db, 200);
    void* statement = nullptr;
    const char* query =
        "SELECT n.Id, h.PrimaryId, n.Payload, n.ArrivalTime "
        "FROM Notification n JOIN NotificationHandler h "
        "ON h.RecordId = n.HandlerId WHERE n.Type = 'toast' "
        "ORDER BY n.ArrivalTime DESC LIMIT 20";
    if (sql.prepare(db, query, -1, &statement, nullptr) == 0) {
        auto column = [&](int i) {
            const char* data = static_cast<const char*>(sql.blob(statement, i));
            int size = sql.bytes(statement, i);
            return data ? std::string(data, size) : std::string();
        };
        while (sql.step(statement) == 100) {
            FoundNotice f;
            f.id = sql.int64(statement, 0);
            try {
                wstring rawId{winrt::to_hstring(column(1))};
                f.notice.appId = rawId;
                f.notice.app = CleanAppName(rawId);
                winrt::Windows::Data::Xml::Dom::XmlDocument xml;
                xml.LoadXml(winrt::to_hstring(column(2)));
                for (auto const& node : xml.GetElementsByTagName(L"text")) {
                    wstring text{node.InnerText()};
                    if (f.notice.title.empty()) {
                        f.notice.title = text;
                    } else {
                        f.notice.body +=
                            (f.notice.body.empty() ? L"" : L" ") + text;
                    }
                }
                f.notice.time = TimeFromFileTime(sql.int64(statement, 3),
                                                 g_set.clock24);
            } catch (...) {
            }
            if (!f.notice.title.empty()) found.push_back(std::move(f));
        }
        sql.finalize(statement);
    }
    sql.close(db);
    std::reverse(found.begin(), found.end());
    return found;
}

static DWORD WINAPI NotificationThread(LPVOID) {
    winrt::init_apartment();
    WN::Management::UserNotificationListener listener{nullptr};
    try {
        listener = WN::Management::UserNotificationListener::Current();
        listener.RequestAccessAsync().get();
    } catch (...) {
    }
    Sqlite sql;
    sql.Load();

    struct Source {
        std::set<long long> seen;
    } fromListener, fromDatabase;
    bool listenerWorks = false, primed = false;

    while (!Stopping(1200)) {
        if (!g_setNotifications) continue;
        std::vector<FoundNotice> found;
        if (listener) {
            found = FromListener(listener);
            listenerWorks = listenerWorks || !found.empty();
        }
        Source* source = &fromListener;
        if (!listenerWorks) {
            found = FromDatabase(sql);
            source = &fromDatabase;
        }
        std::set<long long> now;
        std::lock_guard guard(g_lock);
        bool anyNew = false;
        for (auto& f : found) {
            now.insert(f.id);
            if (source->seen.count(f.id)) continue;
            g_history.push_front(f.notice);
            if (primed) {
                g_fresh.push_back(f.notice);
                g_unreadAlerts++;
                anyNew = true;
            }
        }
        while (g_history.size() > 20) g_history.pop_back();
        while (g_fresh.size() > 5) g_fresh.pop_front();
        source->seen = std::move(now);
        primed = true;
        if (anyNew) Wake();
    }
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Popups, icons and colors

enum class PopupKind {
    Info, Power, Charge, Unplug, Battery, Volume, Brightness, Notice, Device,
    Drive, Download, Wifi, Caps, Mic, Language
};

struct Popup {
    PopupKind kind = PopupKind::Info;
    wstring title, detail;
    wchar_t icon = 0;
    UINT32 color = 0xFFFFFF;
    float level = -1;  // 0..1 bar/ring/liquid level
    bool on = true;
    float watts = 0;        // charging/discharging watts
    wchar_t driveLetter = 0;
    wstring actionPath;     // folder/file path for Open Folder
    wstring badge;          // short badge text e.g. "EN", "NUM"
};

static const wchar_t kIconPrev = 0xE892, kIconNext = 0xE893,
                     kIconPlay = 0xE768, kIconPause = 0xE769,
                     kIconStop = 0xE71A, kIconVolume = 0xE767,
                     kIconMute = 0xE74F, kIconBolt = 0xE945,
                     kIconBattery = 0xE83F, kIconLow = 0xE851,
                     kIconSlow = 0xEC48, kIconMedium = 0xEC49,
                     kIconFast = 0xEC4A, kIconBell = 0xEA8F,
                     kIconMusic = 0xE8D6, kIconCheck = 0xE73E,
                     kIconGear = 0xE713, kIconWifi = 0xE701,
                     kIconBluetooth = 0xE702, kIconMic = 0xE720,
                     kIconLyrics = 0xE8BD,
                     kIconKeyboard = 0xE765, kIconMouse = 0xE962,
                     kIconHeadphone = 0xE7F6, kIconUsb = 0xE88E,
                     kIconPhone = 0xE8EA, kIconFile = 0xE8A5,
                     kIconFolder = 0xE8B7, kIconClose = 0xE711,
                     kIconReset = 0xE72C, kIconAdd = 0xE710,
                     kIconLock = 0xE72E, kIconDownload = 0xE896,
                     kIconEject = 0xF847, kIconDrive = 0xEDA2, kIconSun = 0xE706,
                     kIconGlobe = 0xE774;

static const UINT32 kWhite = 0xFFFFFF, kGray = 0x9A9AA2, kGreen = 0x32D74B,
                    kOrange = 0xFF9F0A, kRed = 0xFF453A, kBlue = 0x0A84FF,
                    kPurple = 0xBF5AF2, kCard = 0x17171A, kLine = 0x2C2C31,
                    kAmber = 0xFFB340, kCyan = 0x40C8E0;

////////////////////////////////////////////////////////////////////////////////
// Theme palette helper

struct Palette {
    UINT32 bg, card, line, text, muted, rim, highlight, accent;
    float bgAlpha, rimAlpha, cardAlpha;
};

static UINT32 LerpColor(UINT32 a, UINT32 b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    int ar = (a >> 16) & 255, ag = (a >> 8) & 255, ab = a & 255;
    int br = (b >> 16) & 255, bg = (b >> 8) & 255, bb = b & 255;
    int r = static_cast<int>(ar + (br - ar) * t);
    int g = static_cast<int>(ag + (bg - ag) * t);
    int bl = static_cast<int>(ab + (bb - ab) * t);
    return (r << 16) | (g << 8) | bl;
}

static Palette GetPalette(Theme theme, UINT32 songAccent) {
    switch (theme) {
        case Theme::Liquid:
            return {0x0B0E14, 0x18202C, 0x3C4B60, 0xF6F8FC, 0x9AA9C0,
                    0xB8D8FF, 0x7EC8FF, 0x5CC8FF, 0.87f,    0.26f,  0.65f};
        case Theme::Warm:
            return {0x140F0B, 0x231A13, 0x402F22, 0xFFF3E4, 0xBCA38C,
                    0xFFB36B, 0xFF9F4A, 0xFFB340, 0.96f,    0.20f,  0.90f};
        case Theme::Dynamic:
            return {LerpColor(0x060608, songAccent, 0.14f),
                    LerpColor(0x141418, songAccent, 0.16f),
                    LerpColor(0x2C2C32, songAccent, 0.28f),
                    0xFFFFFF,
                    0xB0B0BA,
                    songAccent,
                    songAccent,
                    songAccent,
                    0.95f,
                    0.28f,
                    0.88f};
        case Theme::Mica:
            return {0x151820, 0x222633, 0x444B5F, 0xF4F6FB, 0xA0A8BD,
                    0xDCE5FF, 0xC4D2FF, 0x7FA8FF, 0.86f,    0.22f,  0.70f};
        case Theme::Nothing:
            return {0x060607, 0x121215, 0x34343A, 0xF6F6F8, 0x8F8F98,
                    0x4A4A52, 0xFFFFFF, 0xFF2E2E, 0.98f,    0.45f,  0.92f};
        case Theme::WinMica:
            return {0x415262, 0x536678, 0x7A90A4, 0xF7FBFF, 0xCFDFEE,
                    0xB8D4EA, 0xFFFFFF, 0x62E69E, 0.88f,    0.40f,  0.62f};
        case Theme::Titanium:
            return {0xC7CCD1, 0xD8DCE0, 0x8E959C, 0x171A1E, 0x4D545C,
                    0xFFFFFF, 0xFFFFFF, 0x2EBA5A, 0.98f,    0.55f,  0.85f};
        case Theme::Sakura:
            return {0xB89BA8, 0xCCAEC0, 0xE2CBD6, 0x231620, 0x583E4D,
                    0xFFEAF3, 0xFFFFFF, 0x7AE59A, 0.90f,    0.55f,  0.68f};
        case Theme::Carbon:
            return {0x101114, 0x1B1D22, 0x343740, 0xF7F8FA, 0xA1A5B0,
                    0xFFC828, 0xFF3B30, 0xFFC828, 0.98f,    0.42f,  0.88f};
        case Theme::EInk:
            return {0xECE8DB, 0xE3DEC9, 0x4D4A40, 0x1A1916, 0x5C594F,
                    0x2E2C26, 0xFFFFFF, 0x1A1916, 0.99f,    0.65f,  0.82f};
        case Theme::Matrix:
            return {0x041008, 0x0A1E12, 0x1E6B38, 0x45FF86, 0x28A855,
                    0x3EFF7B, 0x45FF86, 0x3EFF7B, 0.96f,    0.55f,  0.84f};
        case Theme::Royal:
            return {0x10121D, 0x191C2B, 0x6E5B35, 0xFBF3DE, 0xB8A67E,
                    0xDFC178, 0xF7DE9C, 0xDFC178, 0.98f,    0.62f,  0.86f};
        case Theme::Origami:
            return {0x222933, 0x2D3642, 0x485463, 0xF2F5F9, 0xA4B0BE,
                    0x8FA0B2, 0xD0DCE8, 0x8EB8E5, 0.97f,    0.34f,  0.76f};
        case Theme::Ocean:
            return {0x071B26, 0x0E2B3A, 0x1E5E72, 0xECFCFF, 0x8CCAD6,
                    0x38F2D6, 0x63F5FF, 0x38F2D6, 0.94f,    0.48f,  0.70f};
        default:
            return {0x050506, 0x17171A, 0x2C2C31, 0xFFFFFF, 0x9A9AA2,
                    0xFFFFFF, 0xFFFFFF, songAccent, 0.98f,  0.10f,  1.0f};
    }
}

////////////////////////////////////////////////////////////////////////////////
// Device, USB Drives & Privacy thread

struct Device {
    wstring id, name, type;
    wchar_t icon = 0;
    int battery = -1;
    bool operator==(const Device& o) const {
        return id == o.id && name == o.name && type == o.type &&
               battery == o.battery;
    }
};

static std::vector<Device> g_devices;    // guarded by g_lock
static std::deque<Popup> g_events;       // guarded by g_lock
static std::atomic<int> g_wifiOn{-1}, g_btOn{-1};
static std::atomic<int> g_toggleRadio{0};  // 1 = Wi-Fi, 2 = Bluetooth

static wchar_t DeviceIcon(const wstring& name, wchar_t fallback) {
    wstring lower = name;
    CharLowerBuffW(lower.data(), static_cast<DWORD>(lower.size()));
    auto has = [&](const wchar_t* word) {
        return lower.find(word) != wstring::npos;
    };
    if (has(L"mouse")) return kIconMouse;
    if (has(L"keyboard")) return kIconKeyboard;
    if (has(L"buds") || has(L"pods") || has(L"head") || has(L"audio"))
        return kIconHeadphone;
    if (has(L"phone")) return kIconPhone;
    return fallback;
}

static void AddBluetooth(std::vector<Device>& out,
                         winrt::hstring const& filter) {
    try {
        auto found = winrt::Windows::Devices::Enumeration::DeviceInformation::
                         FindAllAsync(filter)
                             .get();
        for (auto const& info : found) {
            wstring name{info.Name()};
            bool duplicate = name.empty();
            for (const Device& d : out) {
                duplicate = duplicate || d.name == name;
            }
            if (!duplicate) {
                out.push_back({wstring{info.Id()}, name, L"Bluetooth",
                               DeviceIcon(name, kIconBluetooth)});
            }
        }
    } catch (...) {
    }
}

static wstring DeviceText(HDEVINFO set, SP_DEVINFO_DATA& data,
                          const DEVPROPKEY& key) {
    wchar_t buffer[256]{};
    DEVPROPTYPE type = 0;
    if (!SetupDiGetDevicePropertyW(set, &data, &key, &type,
                                   reinterpret_cast<BYTE*>(buffer),
                                   sizeof(buffer) - sizeof(wchar_t), nullptr,
                                   0)) {
        return L"";
    }
    return buffer;
}

static const DEVPROPKEY kBusName = {
    {0x540b947e, 0x8b40, 0x45bc, {0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2}},
    4};
static const DEVPROPKEY kFriendly = {
    {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
    14};
static const DEVPROPKEY kBtBattery = {
    {0x104ea319, 0x6ee2, 0x4701, {0xbd, 0x47, 0x8d, 0xdb, 0xf4, 0x25, 0xbb, 0xe5}},
    2};

static void AddUsb(std::vector<Device>& out) {
    HDEVINFO set = SetupDiGetClassDevsW(nullptr, L"USB", nullptr,
                                        DIGCF_PRESENT | DIGCF_ALLCLASSES);
    if (set == INVALID_HANDLE_VALUE) return;
    SP_DEVINFO_DATA data{sizeof(data)};
    for (DWORD i = 0; SetupDiEnumDeviceInfo(set, i, &data); i++) {
        DWORD caps = 0;
        SetupDiGetDeviceRegistryPropertyW(
            set, &data, SPDRP_CAPABILITIES, nullptr,
            reinterpret_cast<BYTE*>(&caps), sizeof(caps), nullptr);
        if (!(caps & 0x4)) continue;
        wchar_t id[300]{};
        SetupDiGetDeviceInstanceIdW(set, &data, id, 299, nullptr);
        if (wcsstr(id, L"&MI_")) continue;
        wstring name = DeviceText(set, data, kBusName);
        if (name.empty()) name = DeviceText(set, data, kFriendly);
        if (name.empty() || name.find(L"Hub") != wstring::npos) continue;
        out.push_back({id, name, L"USB", DeviceIcon(name, kIconUsb)});
    }
    SetupDiDestroyDeviceInfoList(set);
}

static void AddBatteries(std::vector<Device>& devices) {
    HDEVINFO set = SetupDiGetClassDevsW(nullptr, L"BTHENUM", nullptr,
                                        DIGCF_PRESENT | DIGCF_ALLCLASSES);
    if (set == INVALID_HANDLE_VALUE) return;
    SP_DEVINFO_DATA data{sizeof(data)};
    for (DWORD i = 0; SetupDiEnumDeviceInfo(set, i, &data); i++) {
        BYTE level = 0;
        DEVPROPTYPE type = 0;
        if (!SetupDiGetDevicePropertyW(set, &data, &kBtBattery, &type, &level,
                                       sizeof(level), nullptr, 0) ||
            level > 100) {
            continue;
        }
        wstring name = DeviceText(set, data, kFriendly);
        for (Device& d : devices) {
            if (d.type == L"Bluetooth" && name.find(d.name) != wstring::npos) {
                d.battery = level;
            }
        }
    }
    SetupDiDestroyDeviceInfoList(set);
}

static bool IsUsbVolume(wchar_t letter) {
    wchar_t volPath[] = L"\\\\.\\X:";
    volPath[4] = letter;
    HANDLE h = CreateFileW(volPath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    STORAGE_PROPERTY_QUERY q{};
    q.PropertyId = StorageDeviceProperty;
    q.QueryType = PropertyStandardQuery;
    BYTE buf[512]{};
    DWORD ret = 0;
    bool usb = false;
    if (DeviceIoControl(h, IOCTL_STORAGE_QUERY_PROPERTY, &q, sizeof(q), buf,
                        sizeof(buf), &ret, nullptr) &&
        ret >= sizeof(STORAGE_DEVICE_DESCRIPTOR)) {
        auto* desc = reinterpret_cast<STORAGE_DEVICE_DESCRIPTOR*>(buf);
        usb = (desc->BusType == BusTypeUsb || desc->BusType == BusTypeSd ||
               desc->BusType == BusTypeMmc);
    }
    CloseHandle(h);
    return usb;
}

static std::vector<DriveInfo> ScanDrives() {
    std::vector<DriveInfo> out;
    DWORD mask = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        if (!(mask & (1u << i))) continue;
        wchar_t letter = static_cast<wchar_t>(L'A' + i);
        if (letter == L'A' || letter == L'B') continue;
        wchar_t root[] = L"X:\\";
        root[0] = letter;
        UINT type = GetDriveTypeW(root);
        bool removable = (type == DRIVE_REMOVABLE);
        if (!removable && type == DRIVE_FIXED) {
            removable = IsUsbVolume(letter);
        }
        if (!removable) continue;
        wchar_t label[MAX_PATH]{};
        GetVolumeInformationW(root, label, MAX_PATH, nullptr, nullptr, nullptr,
                              nullptr, 0);
        ULARGE_INTEGER freeAvail{}, total{}, freeAll{};
        GetDiskFreeSpaceExW(root, &freeAvail, &total, &freeAll);
        DriveInfo d;
        d.letter = letter;
        d.label = label[0] ? label : L"USB Drive";
        d.totalBytes = total.QuadPart;
        d.freeBytes = freeAll.QuadPart;
        out.push_back(std::move(d));
    }
    return out;
}

static bool EjectVolume(wchar_t letter, wstring& message) {
    wchar_t volPath[] = L"\\\\.\\X:";
    volPath[4] = letter;
    HANDLE h = CreateFileW(volPath, GENERIC_READ | GENERIC_WRITE,
                           FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        message = L"Could not access drive";
        return false;
    }
    DWORD bytes = 0;
    bool locked = false;
    for (int tries = 0; tries < 3; tries++) {
        if (DeviceIoControl(h, FSCTL_LOCK_VOLUME, nullptr, 0, nullptr, 0,
                            &bytes, nullptr)) {
            locked = true;
            break;
        }
        Sleep(120);
    }
    if (!locked) {
        CloseHandle(h);
        message = L"Drive is in use";
        return false;
    }
    DeviceIoControl(h, FSCTL_DISMOUNT_VOLUME, nullptr, 0, nullptr, 0, &bytes,
                    nullptr);
    PREVENT_MEDIA_REMOVAL pmr{FALSE};
    DeviceIoControl(h, IOCTL_STORAGE_MEDIA_REMOVAL, &pmr, sizeof(pmr), nullptr,
                    0, &bytes, nullptr);
    BOOL ok = DeviceIoControl(h, IOCTL_STORAGE_EJECT_MEDIA, nullptr, 0, nullptr,
                              0, &bytes, nullptr);
    CloseHandle(h);
    message = ok ? L"Safe to remove" : L"Ejected volume";
    return true;
}

// Check Windows CapabilityAccessManager registry for active camera / mic use.
static bool CheckConsentKey(HKEY root, const wchar_t* subkey,
                            wstring& activeApp) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(root, subkey, 0, KEY_READ, &key) != ERROR_SUCCESS) {
        return false;
    }
    bool found = false;
    DWORD index = 0;
    wchar_t name[256];
    DWORD nameLen = 256;
    while (!found && RegEnumKeyExW(key, index++, name, &nameLen, nullptr,
                                   nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
        if (_wcsicmp(name, L"NonPackaged") == 0) {
            wstring nested = wstring(subkey) + L"\\NonPackaged";
            found = CheckConsentKey(root, nested.c_str(), activeApp);
        } else {
            HKEY app = nullptr;
            if (RegOpenKeyExW(key, name, 0, KEY_READ, &app) == ERROR_SUCCESS) {
                ULONGLONG start = 0, stop = 0;
                DWORD sz = sizeof(ULONGLONG);
                if (RegQueryValueExW(app, L"LastUsedTimeStart", nullptr,
                                     nullptr, reinterpret_cast<BYTE*>(&start),
                                     &sz) == ERROR_SUCCESS) {
                    sz = sizeof(ULONGLONG);
                    LONG rs = RegQueryValueExW(
                        app, L"LastUsedTimeStop", nullptr, nullptr,
                        reinterpret_cast<BYTE*>(&stop), &sz);
                    if (start > 0 && (rs != ERROR_SUCCESS || stop == 0)) {
                        found = true;
                        wstring clean = name;
                        size_t hash = clean.rfind(L'#');
                        if (hash != wstring::npos) clean.erase(0, hash + 1);
                        activeApp = CleanAppName(clean);
                    }
                }
                RegCloseKey(app);
            }
        }
        nameLen = 256;
    }
    RegCloseKey(key);
    return found;
}

static BOOL CALLBACK EnumRecWindow(HWND hwnd, LPARAM lParam) {
    if (!IsWindowVisible(hwnd)) return TRUE;
    wchar_t cls[128]{}, title[256]{};
    GetClassNameW(hwnd, cls, 128);
    GetWindowTextW(hwnd, title, 256);
    wstring t = title;
    wstring c = cls;
    wstring* found = reinterpret_cast<wstring*>(lParam);
    if (c == L"OBSStudioWindow" || t.find(L"OBS ") == 0) {
        // Check if OBS title or child mentions recording/streaming
        if (t.find(L"Recording") != wstring::npos ||
            t.find(L"Streaming") != wstring::npos) {
            *found = L"OBS";
            return FALSE;
        }
    }
    if (t.find(L"Game Bar") != wstring::npos &&
        t.find(L"Capture") != wstring::npos) {
        *found = L"Game Bar";
        return FALSE;
    }
    if (t.find(L"is sharing your screen") != wstring::npos ||
        t.find(L"You are sharing") != wstring::npos ||
        t.find(L"Screen sharing") != wstring::npos) {
        *found = L"Screen Share";
        return FALSE;
    }
    return TRUE;
}

// Dynamic wlanapi.dll loader so no extra linker flag is needed.
static void ScanWifiNetworks(const wstring& currentSsid) {
    struct WlanName {
        ULONG len;
        UCHAR ssid[32];
    };
    struct WlanAvail {
        WCHAR profile[256];
        WlanName dot11Ssid;
        ULONG bssType;
        ULONG numBssids;
        BOOL connectable;
        ULONG notConnectableReason;
        ULONG numPhyTypes;
        ULONG phyTypes[8];
        BOOL morePhyTypes;
        ULONG signalQuality;
        BOOL securityEnabled;
        ULONG defaultAuth;
        ULONG defaultCipher;
        ULONG flags;
        ULONG reserved;
    };
    struct WlanAvailList {
        DWORD numItems;
        DWORD index;
        WlanAvail items[1];
    };
    struct WlanIfInfo {
        GUID guid;
        WCHAR desc[256];
        ULONG state;
    };
    struct WlanIfList {
        DWORD numItems;
        DWORD index;
        WlanIfInfo items[1];
    };

    using Open_t = DWORD(WINAPI*)(DWORD, PVOID, PDWORD, PHANDLE);
    using Close_t = DWORD(WINAPI*)(HANDLE, PVOID);
    using EnumIf_t = DWORD(WINAPI*)(HANDLE, PVOID, WlanIfList**);
    using GetAvail_t = DWORD(WINAPI*)(HANDLE, const GUID*, DWORD, PVOID,
                                      WlanAvailList**);
    using Free_t = void(WINAPI*)(PVOID);

    static HMODULE dll = LoadLibraryExW(L"wlanapi.dll", nullptr,
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!dll) return;
    static auto pOpen = reinterpret_cast<Open_t>(GetProcAddress(dll, "WlanOpenHandle"));
    static auto pClose = reinterpret_cast<Close_t>(GetProcAddress(dll, "WlanCloseHandle"));
    static auto pEnumIf = reinterpret_cast<EnumIf_t>(GetProcAddress(dll, "WlanEnumInterfaces"));
    static auto pGetAvail = reinterpret_cast<GetAvail_t>(GetProcAddress(dll, "WlanGetAvailableNetworkList"));
    static auto pFree = reinterpret_cast<Free_t>(GetProcAddress(dll, "WlanFreeMemory"));
    if (!pOpen || !pClose || !pEnumIf || !pGetAvail || !pFree) return;

    DWORD ver = 0;
    HANDLE client = nullptr;
    if (pOpen(2, nullptr, &ver, &client) != ERROR_SUCCESS) return;
    std::vector<WifiNet> found;
    WlanIfList* ifs = nullptr;
    if (pEnumIf(client, nullptr, &ifs) == ERROR_SUCCESS && ifs) {
        for (DWORD i = 0; i < ifs->numItems; i++) {
            WlanAvailList* list = nullptr;
            if (pGetAvail(client, &ifs->items[i].guid, 0, nullptr, &list) ==
                    ERROR_SUCCESS &&
                list) {
                for (DWORD j = 0; j < list->numItems; j++) {
                    const auto& it = list->items[j];
                    if (it.dot11Ssid.len == 0) continue;
                    std::string raw(reinterpret_cast<const char*>(it.dot11Ssid.ssid),
                                    std::min<ULONG>(it.dot11Ssid.len, 32));
                    wstring ssid{winrt::to_hstring(raw)};
                    if (ssid.empty()) continue;
                    bool dup = false;
                    for (auto& ex : found) {
                        if (ex.ssid == ssid) {
                            if (static_cast<int>(it.signalQuality) > ex.signal)
                                ex.signal = static_cast<int>(it.signalQuality);
                            dup = true;
                            break;
                        }
                    }
                    if (!dup) {
                        found.push_back({ssid,
                                         static_cast<int>(it.signalQuality),
                                         ssid == currentSsid || (it.flags & 1),
                                         it.securityEnabled != FALSE});
                    }
                }
                pFree(list);
            }
        }
        pFree(ifs);
    }
    pClose(client, nullptr);
    std::sort(found.begin(), found.end(), [](const WifiNet& a, const WifiNet& b) {
        if (a.connected != b.connected) return a.connected > b.connected;
        return a.signal > b.signal;
    });
    if (found.size() > 6) found.resize(6);
    std::lock_guard guard(g_lock);
    g_wifiList = std::move(found);
}

static DWORD WINAPI DeviceThread(LPVOID) {
    using namespace winrt::Windows::Devices::Bluetooth;
    using namespace winrt::Windows::Devices::Radios;
    using namespace winrt::Windows::Networking::Connectivity;
    winrt::init_apartment();
    std::map<wstring, Device> before;
    std::map<wchar_t, DriveInfo> beforeDrives;
    std::vector<Device> lastDevices;
    std::vector<DriveInfo> lastDrives;
    wstring network;
    bool lastInternet = true;
    int lastWifi = -1, lastBt = -1;
    bool primed = false;
    ULONGLONG lastRadioTick = 0, lastWifiScan = 0, lastDriveTick = 0,
              lastPrivacyTick = 0;
    HANDLE handles[] = {g_stop, g_deviceEvent};

    do {
        ULONGLONG now = GetTickCount64();

        // Handle pending eject request immediately
        wchar_t eject = g_ejectLetter.exchange(0);
        if (eject) {
            wstring msg;
            bool ok = EjectVolume(eject, msg);
            std::lock_guard guard(g_lock);
            g_events.push_back({PopupKind::Drive,
                                wstring(1, eject) + L": " +
                                    (ok ? L"Ejected" : L"Busy"),
                                msg, kIconEject, ok ? kGreen : kOrange, -1, ok});
            Wake();
        }

        int toggle = g_toggleRadio.exchange(0);
        int wifiNow = g_wifiOn, btNow = g_btOn;
        if (toggle != 0 || !primed || now - lastRadioTick >= 1800) {
            lastRadioTick = now;
            try {
                for (auto const& radio : Radio::GetRadiosAsync().get()) {
                    bool wifi = radio.Kind() == RadioKind::WiFi;
                    if (!wifi && radio.Kind() != RadioKind::Bluetooth) continue;
                    bool on = radio.State() == RadioState::On;
                    if (toggle == (wifi ? 1 : 2)) {
                        Radio::RequestAccessAsync().get();
                        if (radio.SetStateAsync(on ? RadioState::Off
                                                   : RadioState::On)
                                .get() == RadioAccessStatus::Allowed) {
                            on = !on;
                        }
                    }
                    if (wifi)
                        wifiNow = on ? 1 : 0;
                    else
                        btNow = on ? 1 : 0;
                }
            } catch (...) {
            }
            g_wifiOn = wifiNow;
            g_btOn = btNow;
        }

        // Check connected Wi-Fi SSID AND real internet connectivity!
        wstring current;
        bool hasInternet = false;
        try {
            auto profile = NetworkInformation::GetInternetConnectionProfile();
            if (profile && profile.IsWlanConnectionProfile()) {
                current = wstring{profile.ProfileName()};
                auto lvl = profile.GetNetworkConnectivityLevel();
                hasInternet = (lvl == NetworkConnectivityLevel::InternetAccess);
            } else {
                // Check all WLAN profiles in case connected with NO internet
                for (auto const& p : NetworkInformation::GetConnectionProfiles()) {
                    if (p.IsWlanConnectionProfile()) {
                        auto lvl = p.GetNetworkConnectivityLevel();
                        if (lvl != NetworkConnectivityLevel::None) {
                            current = wstring{p.ProfileName()};
                            hasInternet =
                                (lvl == NetworkConnectivityLevel::InternetAccess);
                            break;
                        }
                    }
                }
            }
        } catch (...) {
        }
        g_wifiInternet = hasInternet;
        {
            std::lock_guard guard(g_lock);
            g_wifiSsid = current;
        }

        if (g_scanWifiNow.exchange(false) ||
            (wifiNow == 1 && (!primed || now - lastWifiScan >= 12000))) {
            lastWifiScan = now;
            ScanWifiNetworks(current);
            Wake();
        }

        // Fast Bluetooth & USB peripheral polling (every ~600ms!)
        std::vector<Device> devices;
        try {
            AddBluetooth(devices,
                         BluetoothDevice::GetDeviceSelectorFromConnectionStatus(
                             BluetoothConnectionStatus::Connected));
            AddBluetooth(
                devices,
                BluetoothLEDevice::GetDeviceSelectorFromConnectionStatus(
                    BluetoothConnectionStatus::Connected));
        } catch (...) {
        }
        AddUsb(devices);
        AddBatteries(devices);

        std::map<wstring, Device> after;
        for (const Device& d : devices) after[d.id] = d;
        // NOTE: Built-in speaker output intentionally NOT added to Devices list.

        std::vector<DriveInfo> drives = lastDrives;
        if (!primed || now - lastDriveTick >= 1400) {
            lastDriveTick = now;
            drives = ScanDrives();
        }
        std::map<wchar_t, DriveInfo> afterDrives;
        for (const DriveInfo& dr : drives) afterDrives[dr.letter] = dr;

        // Privacy dots check
        if (now - lastPrivacyTick >= 1100) {
            lastPrivacyTick = now;
            if (g_setPrivacy) {
                wstring camApp, micApp;
                bool cam = CheckConsentKey(
                    HKEY_CURRENT_USER,
                    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\"
                    L"CapabilityAccessManager\\ConsentStore\\webcam",
                    camApp);
                bool mic = CheckConsentKey(
                    HKEY_CURRENT_USER,
                    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\"
                    L"CapabilityAccessManager\\ConsentStore\\microphone",
                    micApp);
                bool prevCam = g_camActive.exchange(cam);
                bool prevMic = g_micActive.exchange(mic);
                {
                    std::lock_guard guard(g_lock);
                    g_camApp = camApp;
                    g_micApp = micApp;
                }
                if (cam != prevCam || mic != prevMic) Wake();
            } else {
                if (g_camActive.exchange(false) || g_micActive.exchange(false)) {
                    Wake();
                }
            }

            if (g_setRecording) {
                wstring src;
                EnumWindows(EnumRecWindow, reinterpret_cast<LPARAM>(&src));
                bool active = !src.empty();
                bool prev = g_recDetected.exchange(active);
                {
                    std::lock_guard guard(g_lock);
                    g_recSource = src;
                }
                if (active != prev) Wake();
            } else if (g_recDetected.exchange(false)) {
                Wake();
            }
        }

        bool changed = (devices != lastDevices) || (current != network) ||
                       (hasInternet != lastInternet) ||
                       (wifiNow != lastWifi) || (btNow != lastBt) ||
                       (drives.size() != lastDrives.size());
        if (!changed && drives.size() == lastDrives.size()) {
            for (size_t i = 0; i < drives.size(); i++) {
                if (drives[i].letter != lastDrives[i].letter ||
                    drives[i].label != lastDrives[i].label ||
                    (drives[i].freeBytes >> 24) !=
                        (lastDrives[i].freeBytes >> 24)) {
                    changed = true;
                    break;
                }
            }
        }

        if (changed || !primed) {
            std::lock_guard guard(g_lock);
            if (primed) {
                for (auto& [id, d] : after) {
                    if (!before.count(id)) {
                        g_events.push_back(
                            {PopupKind::Device, d.name, d.type + L" connected",
                             d.icon, kBlue,
                             d.battery < 0 ? -1 : d.battery / 100.0f, true});
                    }
                }
                for (auto& [id, d] : before) {
                    if (!after.count(id)) {
                        g_events.push_back({PopupKind::Device, d.name,
                                            d.type + L" disconnected", d.icon,
                                            kRed, -1, false});
                    }
                }
                if (g_setUsb) {
                    for (auto& [lt, dr] : afterDrives) {
                        if (!beforeDrives.count(lt)) {
                            float used =
                                dr.totalBytes > 0
                                    ? static_cast<float>(dr.totalBytes -
                                                         dr.freeBytes) /
                                          dr.totalBytes
                                    : 0.0f;
                            Popup p;
                            p.kind = PopupKind::Drive;
                            p.title = dr.label + L" (" + lt + L":)";
                            p.detail = FormatBytes(dr.freeBytes) + L" free of " +
                                       FormatBytes(dr.totalBytes);
                            p.icon = kIconDrive;
                            p.color = kCyan;
                            p.level = used;
                            p.on = true;
                            p.driveLetter = lt;
                            p.actionPath = wstring(1, lt) + L":\\";
                            g_events.push_back(std::move(p));
                        }
                    }
                    for (auto& [lt, dr] : beforeDrives) {
                        if (!afterDrives.count(lt)) {
                            Popup p;
                            p.kind = PopupKind::Drive;
                            p.title = dr.label + L" (" + lt + L":)";
                            p.detail = L"Drive removed";
                            p.icon = kIconDrive;
                            p.color = kOrange;
                            p.level = -1;
                            p.on = false;
                            g_events.push_back(std::move(p));
                        }
                    }
                }
                if (current != network) {
                    if (current.empty()) {
                        g_events.push_back(
                            {PopupKind::Wifi, L"Wi-Fi disconnected", network,
                             kIconWifi, kRed, -1, false});
                    } else {
                        g_events.push_back({PopupKind::Wifi, current,
                                            hasInternet ? L"Connected"
                                                        : L"No internet access",
                                            kIconWifi,
                                            hasInternet ? kGreen : kOrange, -1,
                                            true});
                    }
                } else if (!current.empty() && hasInternet != lastInternet) {
                    g_events.push_back({PopupKind::Wifi, current,
                                        hasInternet ? L"Internet restored"
                                                    : L"No internet access",
                                        kIconWifi,
                                        hasInternet ? kGreen : kOrange, -1,
                                        true});
                }
            }
            before = std::move(after);
            beforeDrives = std::move(afterDrives);
            lastDevices = devices;
            lastDrives = drives;
            lastWifi = wifiNow;
            lastBt = btNow;
            lastInternet = hasInternet;
            network = current;
            primed = true;
            g_devices = std::move(devices);
            g_drives = std::move(drives);
            Wake();
        }
    } while (WaitForMultipleObjects(2, handles, FALSE, 600) != WAIT_OBJECT_0);

    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Downloads & Explorer Transfer Tracker thread

static wstring GetDownloadsFolder() {
    PWSTR path = nullptr;
    wstring out;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &path)) &&
        path) {
        out = path;
        CoTaskMemFree(path);
    }
    return out;
}

static bool IsTempDownloadExt(const wstring& name) {
    const wchar_t* ext = PathFindExtensionW(name.c_str());
    if (!ext || !ext[0]) return false;
    return _wcsicmp(ext, L".crdownload") == 0 || _wcsicmp(ext, L".part") == 0 ||
           _wcsicmp(ext, L".opdownload") == 0 ||
           _wcsicmp(ext, L".download") == 0 || _wcsicmp(ext, L".tmp") == 0;
}

struct DownloadSample {
    ULONGLONG size = 0;
    ULONGLONG tick = 0;
    float speed = 0;
    wstring displayName;
};

static bool PollExplorerTransfer(TransferInfo& out) {
    HWND op = FindWindowW(L"OperationStatusWindow", nullptr);
    if (!op || !IsWindowVisible(op)) return false;
    wchar_t title[256]{};
    GetWindowTextW(op, title, 256);
    wstring t = title;
    if (t.empty()) return false;
    int pct = -1;
    size_t p = t.find(L'%');
    if (p != wstring::npos && p > 0) {
        size_t s = p;
        while (s > 0 && iswdigit(t[s - 1])) s--;
        if (s < p) pct = _wtoi(t.substr(s, p - s).c_str());
    }
    out.active = true;
    out.isExplorer = true;
    out.name = t;
    out.percent = pct >= 0 ? std::clamp(pct, 0, 100) / 100.0f : -1.0f;
    return true;
}

static DWORD WINAPI DownloadThread(LPVOID) {
    wstring folder = GetDownloadsFolder();
    std::map<wstring, DownloadSample> active;
    bool wasActive = false;

    while (!Stopping(700)) {
        if (!g_setDownloads) {
            if (wasActive) {
                std::lock_guard guard(g_lock);
                g_transfer = {};
                wasActive = false;
                Wake();
            }
            continue;
        }
        TransferInfo current;
        if (!PollExplorerTransfer(current) && !folder.empty()) {
            ULONGLONG now = GetTickCount64();
            WIN32_FIND_DATAW fd{};
            HANDLE hFind =
                FindFirstFileW((folder + L"\\*").c_str(), &fd);
            std::set<wstring> seen;
            if (hFind != INVALID_HANDLE_VALUE) {
                do {
                    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
                    wstring name = fd.cFileName;
                    if (!IsTempDownloadExt(name)) continue;
                    ULONGLONG size =
                        (static_cast<ULONGLONG>(fd.nFileSizeHigh) << 32) |
                        fd.nFileSizeLow;
                    seen.insert(name);
                    auto& s = active[name];
                    if (s.tick == 0) {
                        s.size = size;
                        s.tick = now;
                        s.speed = 0;
                        wstring stripped = name;
                        size_t dot = stripped.rfind(L'.');
                        if (dot != wstring::npos) stripped.resize(dot);
                        s.displayName = stripped.empty() ? name : stripped;
                    } else if (now > s.tick) {
                        double dt = (now - s.tick) / 1000.0;
                        double inst =
                            size > s.size ? (size - s.size) / dt : 0.0;
                        s.speed =
                            static_cast<float>(s.speed * 0.55 + inst * 0.45);
                        s.size = size;
                        s.tick = now;
                    }
                    if (!current.active || size > current.done) {
                        current.active = true;
                        current.isExplorer = false;
                        current.name = s.displayName;
                        current.path = folder + L"\\" + s.displayName;
                        current.done = size;
                        current.speedBps = s.speed;
                        current.percent = -1;
                    }
                } while (FindNextFileW(hFind, &fd));
                FindClose(hFind);
            }
            // Detect completed downloads
            for (auto it = active.begin(); it != active.end();) {
                if (!seen.count(it->first)) {
                    wstring finalPath = folder + L"\\" + it->second.displayName;
                    if (GetFileAttributesW(finalPath.c_str()) !=
                        INVALID_FILE_ATTRIBUTES) {
                        std::lock_guard guard(g_lock);
                        g_completedDownloads.push_back(
                            {it->second.displayName, finalPath});
                    }
                    it = active.erase(it);
                } else {
                    ++it;
                }
            }
        }
        bool changed = current.active != wasActive || current.active;
        if (changed) {
            std::lock_guard guard(g_lock);
            g_transfer = current;
            wasActive = current.active;
            Wake();
        }
    }
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// Real-time WASAPI loopback audio visualizer (12 frequency bands via Hann DFT)

static DWORD WINAPI VisualizerThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    static constexpr int kN = 128;
    static constexpr int kBands = 12;
    static const int kBinStart[kBands] = {1, 2, 3, 4, 6, 8, 11, 15, 20, 27, 36, 48};
    static const int kBinEnd[kBands]   = {2, 3, 4, 6, 8, 11, 15, 20, 27, 36, 48, 63};

    float hann[kN];
    for (int i = 0; i < kN; i++) {
        hann[i] = 0.5f * (1.0f - std::cos(6.2831853f * i / (kN - 1)));
    }
    float ring[kN]{};
    int ringPos = 0;
    float smooth[kBands]{};
    HANDLE handles[] = {g_stop, g_vizEvent};

    while (WaitForMultipleObjects(2, handles, FALSE, 250) != WAIT_OBJECT_0) {
        if (!g_vizWant) {
            bool any = false;
            for (int b = 0; b < kBands; b++) {
                smooth[b] *= 0.6f;
                if (smooth[b] < 0.01f) smooth[b] = 0;
                else any = true;
                g_vizBands[b] = smooth[b];
            }
            if (any) Wake();
            continue;
        }

        IMMDeviceEnumerator* en = nullptr;
        IMMDevice* dev = nullptr;
        IAudioClient* client = nullptr;
        IAudioCaptureClient* cap = nullptr;
        WAVEFORMATEX* pwfx = nullptr;

        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                       CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                       reinterpret_cast<void**>(&en))) &&
            SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, &dev)) &&
            SUCCEEDED(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                    reinterpret_cast<void**>(&client))) &&
            SUCCEEDED(client->GetMixFormat(&pwfx)) &&
            SUCCEEDED(client->Initialize(
                AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK,
                400000, 0, pwfx, nullptr)) &&
            SUCCEEDED(client->GetService(__uuidof(IAudioCaptureClient),
                                         reinterpret_cast<void**>(&cap))) &&
            SUCCEEDED(client->Start())) {
            UINT16 channels = pwfx->nChannels;
            bool isFloat = (pwfx->wFormatTag == WAVE_FORMAT_IEEE_FLOAT);
            if (pwfx->wFormatTag == WAVE_FORMAT_EXTENSIBLE &&
                pwfx->cbSize >= 22) {
                static const GUID kSubTypeIeeeFloat = {
                    0x00000003,
                    0x0000,
                    0x0010,
                    {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};
                auto* ext = reinterpret_cast<WAVEFORMATEXTENSIBLE*>(pwfx);
                isFloat = IsEqualGUID(ext->SubFormat, kSubTypeIeeeFloat);
            }
            int decim = std::max(1, static_cast<int>(pwfx->nSamplesPerSec / 12000));
            int decimCount = 0;

            while (g_vizWant && !Stopping(0)) {
                UINT32 packet = 0;
                bool gotAudio = false;
                if (SUCCEEDED(cap->GetNextPacketSize(&packet))) {
                    while (packet > 0) {
                        BYTE* data = nullptr;
                        UINT32 frames = 0;
                        DWORD flags = 0;
                        if (SUCCEEDED(cap->GetBuffer(&data, &frames, &flags,
                                                     nullptr, nullptr))) {
                            for (UINT32 i = 0; i < frames; i++) {
                                if (++decimCount < decim) continue;
                                decimCount = 0;
                                float sample = 0;
                                if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT) &&
                                    data) {
                                    if (isFloat) {
                                        float* f =
                                            reinterpret_cast<float*>(data) +
                                            i * channels;
                                        for (UINT16 c = 0; c < channels; c++)
                                            sample += f[c];
                                        sample /= channels;
                                    } else if (pwfx->wBitsPerSample == 16) {
                                        int16_t* s =
                                            reinterpret_cast<int16_t*>(data) +
                                            i * channels;
                                        for (UINT16 c = 0; c < channels; c++)
                                            sample += s[c] / 32768.0f;
                                        sample /= channels;
                                    }
                                    gotAudio = true;
                                }
                                ring[ringPos] = sample;
                                ringPos = (ringPos + 1) % kN;
                            }
                            cap->ReleaseBuffer(frames);
                        }
                        if (FAILED(cap->GetNextPacketSize(&packet))) break;
                    }
                }

                // Compute 12-band magnitude spectrum via windowed DFT
                float win[kN];
                for (int i = 0; i < kN; i++) {
                    win[i] = ring[(ringPos + i) % kN] * hann[i];
                }
                for (int b = 0; b < kBands; b++) {
                    float peak = 0;
                    if (gotAudio) {
                        for (int k = kBinStart[b]; k < kBinEnd[b]; k++) {
                            float re = 0, im = 0;
                            float wfreq = 6.2831853f * k / kN;
                            for (int n = 0; n < kN; n += 2) {
                                float ang = wfreq * n;
                                re += win[n] * std::cos(ang);
                                im -= win[n] * std::sin(ang);
                            }
                            float mag = std::sqrt(re * re + im * im) / (kN * 0.25f);
                            // Slight treble lift for balanced visual look
                            mag *= (1.0f + b * 0.22f);
                            if (mag > peak) peak = mag;
                        }
                    }
                    float norm = std::clamp(std::sqrt(peak) * 1.45f, 0.0f, 1.0f);
                    float coeff = norm > smooth[b] ? 0.55f : 0.20f;
                    smooth[b] += (norm - smooth[b]) * coeff;
                    g_vizBands[b] = smooth[b];
                }
                Sleep(28);
            }
            client->Stop();
        }
        if (pwfx) CoTaskMemFree(pwfx);
        if (cap) cap->Release();
        if (client) client->Release();
        if (dev) dev->Release();
        if (en) en->Release();
    }

    CoUninitialize();
    return 0;
}
////////////////////////////////////////////////////////////////////////////////
// File Converter helpers (WIC + Pure C++ PDF 1.4 writer)

static const GUID kGuidWebp = {
    0xe094b0e2, 0x67f2, 0x45b3, {0xb0, 0xea, 0x11, 0x53, 0x37, 0xca, 0x7c, 0xf3}};

static bool EncodeImageWithWic(IWICImagingFactory* wic, const wstring& srcPath,
                               const GUID& container, int jpegQuality,
                               int maxDim, std::vector<BYTE>& outBytes,
                               UINT& outW, UINT& outH) {
    outBytes.clear();
    outW = outH = 0;
    if (!wic) return false;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* conv = nullptr;
    IWICBitmapEncoder* encoder = nullptr;
    IWICBitmapFrameEncode* encFrame = nullptr;
    IPropertyBag2* props = nullptr;
    IStream* mem = nullptr;
    bool ok = false;

    if (SUCCEEDED(wic->CreateDecoderFromFilename(
            srcPath.c_str(), nullptr, GENERIC_READ,
            WICDecodeMetadataCacheOnLoad, &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) &&
        SUCCEEDED(frame->GetSize(&outW, &outH)) && outW > 0 && outH > 0) {
        IWICBitmapSource* source = frame;
        if (maxDim > 0 &&
            (outW > static_cast<UINT>(maxDim) ||
             outH > static_cast<UINT>(maxDim))) {
            double ratio = std::min(static_cast<double>(maxDim) / outW,
                                    static_cast<double>(maxDim) / outH);
            UINT nw = std::max(1u, static_cast<UINT>(outW * ratio));
            UINT nh = std::max(1u, static_cast<UINT>(outH * ratio));
            if (SUCCEEDED(wic->CreateBitmapScaler(&scaler)) &&
                SUCCEEDED(scaler->Initialize(
                    frame, nw, nh, WICBitmapInterpolationModeFant))) {
                source = scaler;
                outW = nw;
                outH = nh;
            }
        }
        WICPixelFormatGUID dstFmt = IsEqualGUID(container, GUID_ContainerFormatJpeg)
                                        ? GUID_WICPixelFormat24bppBGR
                                        : GUID_WICPixelFormat32bppBGRA;
        if (SUCCEEDED(wic->CreateFormatConverter(&conv)) &&
            SUCCEEDED(conv->Initialize(source, dstFmt, WICBitmapDitherTypeNone,
                                       nullptr, 0,
                                       WICBitmapPaletteTypeCustom)) &&
            SUCCEEDED(CreateStreamOnHGlobal(nullptr, TRUE, &mem)) &&
            SUCCEEDED(wic->CreateEncoder(container, nullptr, &encoder)) &&
            SUCCEEDED(encoder->Initialize(mem, WICBitmapEncoderNoCache)) &&
            SUCCEEDED(encoder->CreateNewFrame(&encFrame, &props))) {
            if (props && IsEqualGUID(container, GUID_ContainerFormatJpeg)) {
                PROPBAG2 opt{};
                opt.pstrName = const_cast<LPOLESTR>(L"ImageQuality");
                VARIANT var;
                VariantInit(&var);
                var.vt = VT_R4;
                var.fltVal = std::clamp(jpegQuality / 100.0f, 0.1f, 1.0f);
                props->Write(1, &opt, &var);
            }
            if (SUCCEEDED(encFrame->Initialize(props)) &&
                SUCCEEDED(encFrame->SetSize(outW, outH)) &&
                SUCCEEDED(encFrame->WriteSource(conv, nullptr)) &&
                SUCCEEDED(encFrame->Commit()) &&
                SUCCEEDED(encoder->Commit())) {
                STATSTG st{};
                if (SUCCEEDED(mem->Stat(&st, STATFLAG_NONAME)) &&
                    st.cbSize.QuadPart > 0) {
                    LARGE_INTEGER zero{};
                    mem->Seek(zero, STREAM_SEEK_SET, nullptr);
                    outBytes.resize(static_cast<size_t>(st.cbSize.QuadPart));
                    ULONG read = 0;
                    ok = SUCCEEDED(mem->Read(outBytes.data(),
                                             static_cast<ULONG>(outBytes.size()),
                                             &read)) &&
                         read == outBytes.size();
                }
            }
        }
    }

    for (IUnknown* u : {static_cast<IUnknown*>(mem),
                        static_cast<IUnknown*>(props),
                        static_cast<IUnknown*>(encFrame),
                        static_cast<IUnknown*>(encoder),
                        static_cast<IUnknown*>(conv),
                        static_cast<IUnknown*>(scaler),
                        static_cast<IUnknown*>(frame),
                        static_cast<IUnknown*>(decoder)}) {
        if (u) u->Release();
    }
    return ok;
}

static bool IsImageFile(const wstring& path) {
    const wchar_t* ext = PathFindExtensionW(path.c_str());
    if (!ext) return false;
    return _wcsicmp(ext, L".png") == 0 || _wcsicmp(ext, L".jpg") == 0 ||
           _wcsicmp(ext, L".jpeg") == 0 || _wcsicmp(ext, L".bmp") == 0 ||
           _wcsicmp(ext, L".webp") == 0 || _wcsicmp(ext, L".tif") == 0 ||
           _wcsicmp(ext, L".tiff") == 0 || _wcsicmp(ext, L".gif") == 0;
}

static wstring ReplacePathSuffix(const wstring& src, const wstring& suffix,
                                 const wstring& newExt) {
    wstring out = src;
    size_t dot = out.rfind(L'.');
    size_t slash = out.rfind(L'\\');
    if (dot != wstring::npos && (slash == wstring::npos || dot > slash)) {
        out.resize(dot);
    }
    return out + suffix + newExt;
}

static bool WriteBytesToFile(const wstring& path, const std::vector<BYTE>& b) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    BOOL ok = WriteFile(h, b.data(), static_cast<DWORD>(b.size()), &written,
                        nullptr);
    CloseHandle(h);
    return ok && written == b.size();
}

static bool WriteImagesToPdf(IWICImagingFactory* wic,
                             const std::vector<wstring>& paths,
                             const wstring& dstPdf) {
    struct PageImg {
        std::vector<BYTE> jpeg;
        UINT w, h;
    };
    std::vector<PageImg> imgs;
    for (const wstring& p : paths) {
        if (!IsImageFile(p)) continue;
        PageImg pi;
        if (EncodeImageWithWic(wic, p, GUID_ContainerFormatJpeg, 85, 2200,
                               pi.jpeg, pi.w, pi.h)) {
            imgs.push_back(std::move(pi));
        }
    }
    if (imgs.empty()) return false;

    std::string pdf = "%PDF-1.4\n%\xE2\xE3\xCF\xD3\n";
    std::vector<size_t> offsets;
    offsets.push_back(0);  // object 0

    auto beginObj = [&](int num) {
        offsets.push_back(pdf.size());
        pdf += std::to_string(num) + " 0 obj\n";
    };

    // Object 1: Catalog, Object 2: Pages
    beginObj(1);
    pdf += "<< /Type /Catalog /Pages 2 0 R >>\nendobj\n";

    std::string kids;
    int objNum = 3;
    std::vector<int> pageObjs;
    for (size_t i = 0; i < imgs.size(); i++) {
        pageObjs.push_back(objNum + static_cast<int>(i) * 3);
        kids += std::to_string(pageObjs.back()) + " 0 R ";
    }
    beginObj(2);
    pdf += "<< /Type /Pages /Kids [ " + kids + "] /Count " +
           std::to_string(imgs.size()) + " >>\nendobj\n";

    for (size_t i = 0; i < imgs.size(); i++) {
        int pageId = 3 + static_cast<int>(i) * 3;
        int imgId = pageId + 1;
        int contentId = pageId + 2;
        double pw = 595.0, ph = 842.0;  // A4 pt
        if (imgs[i].w > imgs[i].h) std::swap(pw, ph);
        double scale =
            std::min((pw - 36.0) / imgs[i].w, (ph - 36.0) / imgs[i].h);
        double dw = imgs[i].w * scale, dh = imgs[i].h * scale;
        double dx = (pw - dw) / 2.0, dy = (ph - dh) / 2.0;

        char buf[256];
        snprintf(buf, sizeof(buf),
                 "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %.1f %.1f] "
                 "/Resources << /XObject << /Im0 %d 0 R >> >> "
                 "/Contents %d 0 R >>\nendobj\n",
                 pw, ph, imgId, contentId);
        beginObj(pageId);
        pdf += buf;

        snprintf(buf, sizeof(buf),
                 "<< /Type /XObject /Subtype /Image /Width %u /Height %u "
                 "/ColorSpace /DeviceRGB /BitsPerComponent 8 "
                 "/Filter /DCTDecode /Length %zu >>\nstream\n",
                 imgs[i].w, imgs[i].h, imgs[i].jpeg.size());
        beginObj(imgId);
        pdf += buf;
        pdf.append(reinterpret_cast<const char*>(imgs[i].jpeg.data()),
                   imgs[i].jpeg.size());
        pdf += "\nendstream\nendobj\n";

        char stream[160];
        snprintf(stream, sizeof(stream), "q %.2f 0 0 %.2f %.2f %.2f cm /Im0 Do Q\n",
                 dw, dh, dx, dy);
        beginObj(contentId);
        pdf += "<< /Length " + std::to_string(strlen(stream)) +
               " >>\nstream\n" + stream + "endstream\nendobj\n";
    }

    size_t xrefPos = pdf.size();
    pdf += "xref\n0 " + std::to_string(offsets.size()) + "\n";
    pdf += "0000000000 65535 f \n";
    for (size_t i = 1; i < offsets.size(); i++) {
        char line[32];
        snprintf(line, sizeof(line), "%010zu 00000 n \n", offsets[i]);
        pdf += line;
    }
    pdf += "trailer\n<< /Size " + std::to_string(offsets.size()) +
           " /Root 1 0 R >>\nstartxref\n" + std::to_string(xrefPos) +
           "\n%%EOF\n";

    std::vector<BYTE> bytes(pdf.begin(), pdf.end());
    return WriteBytesToFile(dstPdf, bytes);
}

////////////////////////////////////////////////////////////////////////////////
// UI: animation and types

struct Spring {
    float x = 0, v = 0, target = 0, k = 680, d = 44;

    void Step(float dt) {
        int steps = std::max(1, static_cast<int>(std::ceil(dt * 300)));
        float h = dt / steps;
        for (int i = 0; i < steps; i++) {
            v += (-k * (x - target) - d * v) * h;
            x += v * h;
        }
        if (Resting()) {
            x = target;
            v = 0;
        }
    }
    bool Resting() const {
        return std::fabs(x - target) <
                   0.004f * std::max(1.0f, std::fabs(target) * 0.05f) &&
               std::fabs(v) < 0.05f;
    }
};

enum class View {
    Idle, Ambient, Mini, Lyric, Timer, Recording, Download, Popup,
    Home, Music, Focus, Shelf, Devices, Alerts, Config
};

enum Action {
    kNone, kPrev, kToggle, kNext, kSeek, kLyricToggle, kTab, kConfig,
    kThemeCycle, kClear, kAlertDelete, kAlertTest, kAlertSoundToggle,
    kOpenPopup, kOpenFolder, kEjectDrive, kWifi, kBluetooth, kWifiSettings,
    kBtSettings, kPopupClose, kDnd, kMic, kRecordPause, kRecordStop,
    kPowerCard, kTimerPlay, kTimerReset, kTimerLess, kTimerMore, kTaskAdd,
    kTaskCheck, kTaskDelete, kWater, kAi, kTranslate, kFileOpen, kFileSelect,
    kFileRemove, kFilesClear, kConvJpg, kConvPng, kConvWebp, kConvCompress,
    kConvPdf, kClipCopy, kDockLaunch, kDockAdd, kDockPickApp, kDockPickFolder,
    kDockPickUrl, kDockRemove, kMixerSlider, kMixerMute, kMasterSlider,
    kPopupScaleSlider, kCollapse, kSwitch
};

struct Hit {
    D2D1_RECT_F rect{};
    int action = kNone;
    int index = 0;
};

struct Task {
    bool done = false;
    wstring text;
};

struct FileItem {
    wstring path, name;
    ID2D1Bitmap* icon = nullptr;
    ULONGLONG added = 0;
};

struct DockItem {
    wstring path, name;
    bool isUrl = false;
    UINT32 color = 0x0A84FF;
    ID2D1Bitmap* icon = nullptr;
};

struct AppAudio {
    wstring name;
    ISimpleAudioVolume* vol = nullptr;
    float level = 1.0f;
    BOOL muted = FALSE;
};

static const float kCanvasW = 680, kCanvasH = 468, kWide = 532;

static void Open(const wchar_t* target) {
    ShellExecuteW(nullptr, L"open", target, nullptr, nullptr, SW_SHOWNORMAL);
}

static void OpenAndSelect(const wstring& path) {
    if (path.empty()) return;
    DWORD attr = GetFileAttributesW(path.c_str());
    if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
        wstring args = L"/select,\"" + path + L"\"";
        ShellExecuteW(nullptr, L"open", L"explorer.exe", args.c_str(), nullptr,
                      SW_SHOWNORMAL);
    } else if (attr != INVALID_FILE_ATTRIBUTES) {
        Open(path.c_str());
    } else {
        size_t slash = path.rfind(L'\\');
        if (slash != wstring::npos) {
            Open(path.substr(0, slash).c_str());
        }
    }
}

static void SendWinAltKey(WORD vk) {
    INPUT in[6]{};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = VK_LWIN;
    in[1].type = INPUT_KEYBOARD;
    in[1].ki.wVk = VK_LMENU;
    in[2].type = INPUT_KEYBOARD;
    in[2].ki.wVk = vk;
    in[3] = in[2];
    in[3].ki.dwFlags = KEYEVENTF_KEYUP;
    in[4] = in[1];
    in[4].ki.dwFlags = KEYEVENTF_KEYUP;
    in[5] = in[0];
    in[5].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(6, in, sizeof(INPUT));
}

////////////////////////////////////////////////////////////////////////////////
// UI: system power & wattage

struct PowerInfo {
    bool hasBattery = false, ac = true, charging = false, saver = false;
    bool estimatedWatts = false;
    int percent = 100;
    float watts = 0;    // live charge or discharge wattage (0 = unavailable)
    float volts = 0;    // battery voltage in V (when available)
    wstring mode = L"Balanced";
};

static wstring ReadPowerMode() {
    static const GUID efficiency = {
        0x961cc777, 0x2547, 0x4f9d, {0x81, 0x74, 0x7d, 0x86, 0x18, 0x1b, 0x8a, 0x7a}};
    static const GUID better = {
        0x3af9b8d9, 0x7c97, 0x431d, {0xad, 0x78, 0x34, 0xa8, 0xbf, 0xea, 0x43, 0x9f}};
    static const GUID best = {
        0xded574b5, 0x45a0, 0x4f42, {0x87, 0x37, 0x46, 0x34, 0x5c, 0x09, 0xc2, 0x38}};
    static const GUID saverPlan = {
        0xa1841308, 0x3541, 0x4fab, {0xbc, 0x81, 0xf7, 0x15, 0x56, 0xf2, 0x0b, 0x4a}};
    static const GUID highPlan = {
        0x8c5e7fda, 0xe8bf, 0x4a96, {0x9a, 0x85, 0xa6, 0xe2, 0x3a, 0x8c, 0x63, 0x5c}};

    using Overlay_t = DWORD(WINAPI*)(GUID*);
    static auto overlay = reinterpret_cast<Overlay_t>(GetProcAddress(
        GetModuleHandleW(L"powrprof.dll"), "PowerGetEffectiveOverlayScheme"));
    GUID id{};
    if (overlay && overlay(&id) == 0) {
        if (IsEqualGUID(id, efficiency)) return L"Economy";
        if (IsEqualGUID(id, better)) return L"Better performance";
        if (IsEqualGUID(id, best)) return L"Performance";
    }
    wstring mode = L"Balanced";
    GUID* plan = nullptr;
    if (PowerGetActiveScheme(nullptr, &plan) == 0 && plan) {
        if (IsEqualGUID(*plan, saverPlan)) mode = L"Economy";
        if (IsEqualGUID(*plan, highPlan)) mode = L"Performance";
        LocalFree(plan);
    }
    return mode;
}

static void ReadBatteryTelemetry(bool ac, float& outWatts, bool& outEst,
                                 float& outVolts) {
    outWatts = 0.0f;
    outEst = false;
    outVolts = 0.0f;

    SYSTEM_BATTERY_STATE state{};
    if (CallNtPowerInformation(SystemBatteryState, nullptr, 0, &state,
                               sizeof(state)) == 0) {
        ULONG rawRate = state.Rate;
        if (rawRate != 0 && rawRate != 0x80000000u && rawRate != 0xFFFFFFFFu) {
            LONG signedRate = static_cast<LONG>(rawRate);
            if (std::abs(signedRate) >= 100 && std::abs(signedRate) < 350000) {
                outWatts = std::abs(signedRate) / 1000.0f;
            }
        }

        // If BIOS reports unknown/0 rate, estimate live watts from ΔmWh / Δhours!
        static ULONGLONG prevTick = 0;
        static ULONG prevCap = 0;
        static bool prevAc = false;
        static float estWatts = 0.0f;
        ULONGLONG now = GetTickCount64();
        ULONG cap = state.RemainingCapacity;
        if (cap > 0 && cap != 0xFFFFFFFFu) {
            if (prevTick == 0 || prevAc != ac) {
                prevTick = now;
                prevCap = cap;
                prevAc = ac;
                estWatts = 0.0f;
            } else if (now - prevTick >= 6000) {
                long long diffMwh =
                    static_cast<long long>(cap) - static_cast<long long>(prevCap);
                double hours = (now - prevTick) / 3600000.0;
                if (diffMwh != 0 && hours > 0.0) {
                    float w = static_cast<float>(std::fabs(diffMwh) / hours / 1000.0);
                    if (w >= 0.5f && w <= 240.0f) {
                        estWatts = estWatts > 0.1f ? (estWatts * 0.6f + w * 0.4f) : w;
                    }
                    prevTick = now;
                    prevCap = cap;
                } else if (now - prevTick >= 25000) {
                    prevTick = now;
                    prevCap = cap;
                }
            }
        }
        if (outWatts < 0.1f && estWatts >= 0.5f) {
            outWatts = estWatts;
            outEst = true;
        }
    }

    // Try direct battery driver IOCTL_BATTERY_QUERY_STATUS for voltage & exact rate.
    static const GUID kBatteryGuid = {
        0x72631e54, 0x78a4, 0x11d0,
        {0xbc, 0xf7, 0x00, 0xaa, 0x00, 0xb7, 0xb3, 0x2a}};
    HDEVINFO hdev = SetupDiGetClassDevsW(&kBatteryGuid, nullptr, nullptr,
                                         DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (hdev != INVALID_HANDLE_VALUE) {
        SP_DEVICE_INTERFACE_DATA did{sizeof(did)};
        if (SetupDiEnumDeviceInterfaces(hdev, nullptr, &kBatteryGuid, 0, &did)) {
            DWORD needed = 0;
            SetupDiGetDeviceInterfaceDetailW(hdev, &did, nullptr, 0, &needed,
                                             nullptr);
            if (needed > 0 && needed < 4096) {
                std::vector<BYTE> buf(needed);
                auto* detail =
                    reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(
                        buf.data());
                detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
                if (SetupDiGetDeviceInterfaceDetailW(hdev, &did, detail, needed,
                                                     nullptr, nullptr)) {
                    HANDLE hBat = CreateFileW(
                        detail->DevicePath, GENERIC_READ | GENERIC_WRITE,
                        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
                    if (hBat != INVALID_HANDLE_VALUE) {
                        DWORD wait = 0, tag = 0, ret = 0;
                        // IOCTL_BATTERY_QUERY_TAG = 0x294040
                        if (DeviceIoControl(hBat, 0x294040, &wait, sizeof(wait),
                                            &tag, sizeof(tag), &ret, nullptr) &&
                            tag != 0) {
                            struct {
                                ULONG BatteryTag;
                                ULONG Timeout;
                                LONG Rate;
                            } bws{tag, 0, 0};
                            struct {
                                ULONG PowerState;
                                ULONG Capacity;
                                ULONG Voltage;
                                LONG Rate;
                            } bs{};
                            // IOCTL_BATTERY_QUERY_STATUS = 0x29404C
                            if (DeviceIoControl(hBat, 0x29404C, &bws,
                                                sizeof(bws), &bs, sizeof(bs),
                                                &ret, nullptr)) {
                                if (bs.Voltage > 0 && bs.Voltage < 100000) {
                                    outVolts = bs.Voltage / 1000.0f;
                                }
                                if (bs.Rate != 0 &&
                                    bs.Rate != static_cast<LONG>(0x80000000) &&
                                    bs.Rate != -1 &&
                                    std::abs(bs.Rate) >= 100 &&
                                    std::abs(bs.Rate) < 350000) {
                                    outWatts = std::abs(bs.Rate) / 1000.0f;
                                    outEst = false;
                                }
                            }
                        }
                        CloseHandle(hBat);
                    }
                }
            }
        }
        SetupDiDestroyDeviceInfoList(hdev);
    }
}

static PowerInfo ReadPower(bool readMode) {
    static wstring cachedMode = L"Balanced";
    PowerInfo info;
    SYSTEM_POWER_STATUS s{};
    if (GetSystemPowerStatus(&s)) {
        info.hasBattery = !(s.BatteryFlag & 128) && s.BatteryLifePercent <= 100;
        info.ac = s.ACLineStatus != 0;
        info.charging = s.BatteryFlag != 255 && (s.BatteryFlag & 8);
        info.saver = s.SystemStatusFlag == 1;
        if (info.hasBattery) {
            info.percent = s.BatteryLifePercent;
            ReadBatteryTelemetry(info.ac, info.watts, info.estimatedWatts,
                                 info.volts);
        }
    }
    if (readMode) cachedMode = ReadPowerMode();
    info.mode = cachedMode;
    return info;
}

////////////////////////////////////////////////////////////////////////////////
// UI: main Notch class

class Notch : public IDropTarget {
public:
    bool Create(HINSTANCE instance);
    void Run();
    void Destroy();
    LRESULT Message(HWND, UINT, WPARAM, LPARAM);
    LRESULT InputMessage(HWND, UINT, WPARAM, LPARAM);
    void FinishInput(bool save);

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        if (IsEqualGUID(id, IID_IUnknown) || IsEqualGUID(id, IID_IDropTarget)) {
            *out = static_cast<IDropTarget*>(this);
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data, DWORD, POINTL,
                                        DWORD* effect) override;
    HRESULT STDMETHODCALLTYPE DragOver(DWORD, POINTL, DWORD* effect) override;
    HRESULT STDMETHODCALLTYPE DragLeave() override;
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data, DWORD, POINTL,
                                   DWORD* effect) override;

private:
    HWND hwnd = nullptr, input = nullptr, edit = nullptr;
    HINSTANCE inst = nullptr;
    HDC memDc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    HFONT editFont = nullptr;
    HBRUSH editBrush = nullptr;
    HPOWERNOTIFY notify[3]{};
    int pxW = 0, pxH = 0, winX = 0, winY = 0, monitorTop = 0;
    float scale = 1;

    ID2D1Factory* d2d = nullptr;
    ID2D1DCRenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    ID2D1StrokeStyle* dashed = nullptr;
    ID2D1StrokeStyle* round = nullptr;
    ID2D1Layer* clipLayer = nullptr;
    ID2D1PathGeometry* cachedBody = nullptr;
    float bodyL = -1, bodyT = -1, bodyR = -1, bodyB = -1, bodyRad = -1,
          bodyEar = -1;
    bool bodyFloat = false;

    IDWriteFactory* dwrite = nullptr;
    IWICImagingFactory* wic = nullptr;
    ID2D1Bitmap* art = nullptr;
    ID2D1BitmapBrush* artBrush = nullptr;
    int artSerial = -1;

    // Cached theme gradient brush (eliminates per-frame GPU allocation lag!)
    ID2D1RadialGradientBrush* cachedGlow = nullptr;
    ID2D1LinearGradientBrush* cachedMica = nullptr;
    Theme cachedGlowTheme = Theme::Default;
    UINT32 cachedGlowAccent = 0;
    float cachedGlowW = -1, cachedGlowH = -1;

    // Animated SVG helpers
    void DrawAnimWifi(float cx, float cy, float sz, UINT32 color, float a, bool active, bool alert);
    void DrawAnimBluetooth(float cx, float cy, float sz, UINT32 color, float a, bool connected);
    void DrawAnimBell(float cx, float cy, float sz, UINT32 color, float a, bool ring);
    void DrawAnimMic(float cx, float cy, float sz, UINT32 color, float a, bool muted_);
    void DrawAnimBolt(float cx, float cy, float sz, UINT32 color, float a, bool charging);
    void DrawAnimGauge(float cx, float cy, float sz, UINT32 color, float a, float pos);
    void DrawAnimMouse(float cx, float cy, float sz, UINT32 color, float a);
    void DrawAnimPlayPause(float cx, float cy, float sz, UINT32 color, float a, bool playing);

    // Quick overlay popups inside Home (right-click Wi-Fi/BT, click Dock +)
    bool wifiPopup = false, btPopup = false, dockMenu = false;
    int inputMode = 0;  // 0 = new task, 1 = new dock URL

    // Cached bitmaps for real Alert app icons & URL favicons
    std::map<wstring, ID2D1Bitmap*> alertIcons;
    std::map<wstring, ID2D1Bitmap*> urlIcons;
    ID2D1Bitmap* BitmapFromBytes(const std::vector<BYTE>& bytes);
    ID2D1Bitmap* LoadAlertIcon(const Notice& n);

    UINT32 accentTarget = kPurple;
    float accR = 191, accG = 90, accB = 242;
    bool fluent = false;
    std::map<std::tuple<int, int, int, bool>, IDWriteTextFormat*> formats;

    IMMDeviceEnumerator* audio = nullptr;
    IAudioEndpointVolume* speaker = nullptr;
    IAudioEndpointVolume* mic = nullptr;
    std::vector<AppAudio> mixerApps;
    ULONGLONG mixerPoll = 0;
    bool volumeExpanded = false;
    int dragSlider = -2;  // -2=none, -1=master, >=0 app index
    D2D1_RECT_F activeSliderRect{};

    float volume = -1;
    wstring speakerId, measured;
    float measuredWidth = 0;
    BOOL muted = FALSE, micMuted = FALSE;
    bool micKnown = false;
    int brightness = -1, caps = -1, numLock = -1, scrollLock = -1;
    HKL lastLayout = nullptr;
    ULONGLONG endpointTime = 0, volumePoll = 0, powerPoll = 0, modePoll = 0,
              shellPoll = 0, systemPoll = 0, acChanged = 0, topMostTick = 0;

    PowerInfo power;
    bool lowWarned = false, fullWarned = false;

    Spring width, height, fade, grow, hide, level, pageSlide, hoverGlow;
    View shown = View::Idle, wanted = View::Idle, page = View::Home;
    int lastPageIdx = 0;
    bool expanded = false, fullscreen = false, visible = true, hidden = false,
         inside = false, dragOver = false, draggingOut = false,
         lyricMode = false, ambient = false, modalOpen = false;
    ULONGLONG hoverSince = 0, leaveSince = 0, activity = 0, popupUntil = 0,
              popupStart = 0;
    std::deque<Popup> popups;
    Popup current{};
    bool popupActive = false;
    std::vector<Hit> hits;
    MediaState media;
    std::deque<Notice> history;
    std::vector<Device> devices;
    std::vector<DriveInfo> drives;
    TransferInfo transfer;
    wstring weather;
    D2D1_RECT_F seekRect{};
    ULONGLONG lastDraw = 0;
    int lastMinute = -1, lyricLine = -1;

    // Built-in manual screen record timer
    bool recManual = false, recPaused = false;
    ULONGLONG recStart = 0, recAccum = 0;

    std::vector<Task> tasks;
    std::vector<FileItem> files;
    int selectedFile = -1;
    std::vector<DockItem> dock;
    std::deque<wstring> clips;
    int water = 0, waterDay = 0;
    bool timerRunning = false, timerBreak = false;
    ULONGLONG timerEnd = 0, timerLeft = 0, timerTotal = 1;
    float cpu = 0, ram = 0;
    ULONGLONG lastIdle = 0, lastTotal = 0;
    int pressedFile = -1;
    POINT pressedAt{};

    void Place();
    bool CreateDevice();
    void DropDevice();
    void UpdateBodyPath(D2D1_RECT_F b, float radius, float ear, bool floating);
    void Poll(ULONGLONG now);
    void PollPower(bool readMode);
    void PollAudio(ULONGLONG now);
    void PollMixer();
    void FreeMixer();
    void PollSystem();
    void PollTimer(ULONGLONG now);
    void Push(Popup popup);
    void Present(const Popup& popup);
    void Hover(ULONGLONG now);
    void Decide(ULONGLONG now);
    D2D1_SIZE_F SizeOf(View view);
    D2D1_RECT_F Body();
    void Render();
    void LoadArt();
    ID2D1Bitmap* LoadShellIcon(const wstring& path, bool small);
    void DrawContent(float x, float y, float w, float h, float a,
                     const Palette& pal);
    void DrawPopup(float x, float y, float w, float h, float a,
                   const Palette& pal);
    void DrawPage(float x, float y, float w, float h, float a,
                  const Palette& pal);
    IDWriteTextFormat* GetFormat(float size, int weight, int align, bool icon);
    void Text(const wstring& text, D2D1_RECT_F r, float size, UINT32 color,
              float a, int weight = 400, int align = 0, bool icon = false);
    float TextWidth(const wstring& text, float size, int weight);
    void Icon(wchar_t c, float cx, float cy, float size, UINT32 color, float a);
    void Fill(D2D1_RECT_F r, float radius, UINT32 color, float a);
    void Stroke(D2D1_RECT_F r, float radius, UINT32 color, float a,
                bool dash = false, float thickness = 1.0f);
    void Circle(float x, float y, float radius, UINT32 color, float a);
    void Line(float x1, float y1, float x2, float y2, UINT32 color, float a,
              float thickness);
    void Ring(float cx, float cy, float radius, float part, UINT32 color,
              float a, float thickness, UINT32 trackColor = kLine);
    void Art(D2D1_RECT_F r, float radius, float a);
    void Bars(float x, float y, float a, UINT32 color);
    void PrivacyDots(float x, float y, float h, float a);
    double Position();
    int CurrentLine(double position);
    void Click(float x, float y, bool rightClick);
    void ApplySliderDrag(float x);
    void SwitchPage(View next);
    void RunConvert(int action);
    void AddDockDialog(bool folder);
    void AddDockUrl(const wstring& raw);
    void SaveTasks();
    void SaveFiles();
    void SaveDock();
    void LoadData();
    void AddFile(const wstring& path);
    void RemoveFile(size_t index);
    void DragOut(size_t index);
    void ReadClipboard();
    void CopyText(const wstring& text);
    void OpenInput(int mode = 0);
    ULONGLONG TimerRemaining(ULONGLONG now);
    ULONGLONG RecordElapsed(ULONGLONG now);
    void TimerSet(bool isBreak);
    void ApplyThemeSprings();
    UINT32 CurrentAccent() const;
};

static Notch* g_notch;

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (g_notch) return g_notch->Message(h, m, w, l);
    return DefWindowProcW(h, m, w, l);
}

static LRESULT CALLBACK InputProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (g_notch) return g_notch->InputMessage(h, m, w, l);
    return DefWindowProcW(h, m, w, l);
}

////////////////////////////////////////////////////////////////////////////////
// UI: messages, drag and drop, persistence

LRESULT Notch::Message(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_LBUTTONDOWN:
            Click(GET_X_LPARAM(l) / scale, GET_Y_LPARAM(l) / scale, false);
            return 0;
        case WM_RBUTTONDOWN:
            Click(GET_X_LPARAM(l) / scale, GET_Y_LPARAM(l) / scale, true);
            return 0;
        case WM_MOUSEMOVE:
            if (dragSlider != -2 && (w & MK_LBUTTON)) {
                ApplySliderDrag(GET_X_LPARAM(l) / scale);
                return 0;
            }
            if (pressedFile >= 0 && (w & MK_LBUTTON) &&
                std::abs(GET_X_LPARAM(l) - pressedAt.x) +
                        std::abs(GET_Y_LPARAM(l) - pressedAt.y) >
                    8) {
                size_t index = static_cast<size_t>(pressedFile);
                pressedFile = -1;
                ReleaseCapture();
                DragOut(index);
            }
            return 0;
        case WM_LBUTTONUP:
            if (dragSlider != -2) {
                dragSlider = -2;
                ReleaseCapture();
                return 0;
            }
            if (pressedFile >= 0) {
                if (static_cast<size_t>(pressedFile) < files.size()) {
                    if (selectedFile == pressedFile &&
                        IsImageFile(files[pressedFile].path)) {
                        Open(files[pressedFile].path.c_str());
                    } else if (IsImageFile(files[pressedFile].path)) {
                        selectedFile = pressedFile;
                    } else {
                        Open(files[pressedFile].path.c_str());
                    }
                }
                pressedFile = -1;
                ReleaseCapture();
                g_dirty = true;
            }
            return 0;
        case WM_MOUSEWHEEL:
            if (expanded && page != View::Config) {
                int first = static_cast<int>(View::Home);
                int last = static_cast<int>(View::Alerts);
                int p = static_cast<int>(page) +
                        (GET_WHEEL_DELTA_WPARAM(w) < 0 ? 1 : -1);
                SwitchPage(static_cast<View>(std::clamp(p, first, last)));
            }
            return 0;
        case WM_CLIPBOARDUPDATE:
            ReadClipboard();
            return 0;
        case WM_DEVICECHANGE:
            SetEvent(g_deviceEvent);
            break;
        case WM_POWERBROADCAST:
            if (w == PBT_POWERSETTINGCHANGE && l) {
                auto* s = reinterpret_cast<POWERBROADCAST_SETTING*>(l);
                static const GUID source = {
                    0x5d3e9a59, 0xe9d5, 0x4b00,
                    {0xa6, 0xbd, 0xff, 0x34, 0xff, 0x51, 0x65, 0x48}};
                if (!IsEqualGUID(s->PowerSetting, source) &&
                    s->DataLength >= 4) {
                    int value = *reinterpret_cast<DWORD*>(s->Data);
                    if (value >= 0 && value <= 100) {
                        if (brightness >= 0 && value != brightness &&
                            g_set.brightness) {
                            Push({PopupKind::Brightness, L"Brightness",
                                  std::to_wstring(value) + L"%", kIconSun,
                                  kAmber, value / 100.0f});
                        }
                        brightness = value;
                    }
                }
            }
            PollPower(true);
            return TRUE;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
        case WM_SETTINGCHANGE:
            Place();
            g_dirty = true;
            break;
    }
    return DefWindowProcW(h, m, w, l);
}

static bool HasFiles(IDataObject* data) {
    FORMATETC format{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    return data && data->QueryGetData(&format) == S_OK;
}

static DWORD DropEffect(DWORD allowed) {
    return (allowed & DROPEFFECT_LINK)   ? DROPEFFECT_LINK
           : (allowed & DROPEFFECT_COPY) ? DROPEFFECT_COPY
                                         : DROPEFFECT_NONE;
}

HRESULT Notch::DragEnter(IDataObject* data, DWORD, POINTL, DWORD* effect) {
    if (draggingOut || !HasFiles(data)) {
        *effect = DROPEFFECT_NONE;
        return S_OK;
    }
    dragOver = true;
    hidden = false;
    expanded = true;
    SwitchPage(View::Shelf);
    *effect = DropEffect(*effect);
    return S_OK;
}

HRESULT Notch::DragOver(DWORD, POINTL, DWORD* effect) {
    *effect = dragOver ? DropEffect(*effect) : DROPEFFECT_NONE;
    return S_OK;
}

HRESULT Notch::DragLeave() {
    dragOver = false;
    g_dirty = true;
    return S_OK;
}

HRESULT Notch::Drop(IDataObject* data, DWORD, POINTL, DWORD* effect) {
    FORMATETC format{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM medium{};
    DWORD result = DROPEFFECT_NONE;
    if (dragOver && SUCCEEDED(data->GetData(&format, &medium))) {
        HDROP drop = static_cast<HDROP>(medium.hGlobal);
        UINT count = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
        for (UINT i = 0; i < count; i++) {
            wchar_t path[1024];
            if (DragQueryFileW(drop, i, path, 1024)) {
                AddFile(path);
            }
        }
        if (!files.empty() && IsImageFile(files[0].path)) selectedFile = 0;
        ReleaseStgMedium(&medium);
        SaveFiles();
        result = DropEffect(*effect);
    }
    dragOver = false;
    g_dirty = true;
    *effect = result;
    return S_OK;
}

void Notch::AddFile(const wstring& path) {
    for (const FileItem& f : files) {
        if (f.path == path) return;
    }
    FileItem item;
    item.path = path;
    item.name = PathFindFileNameW(path.c_str());
    item.added = GetTickCount64();
    files.insert(files.begin(), std::move(item));
    while (files.size() > 6) RemoveFile(files.size() - 1);
}

void Notch::RemoveFile(size_t index) {
    if (index >= files.size()) return;
    if (files[index].icon) files[index].icon->Release();
    files.erase(files.begin() + index);
    if (selectedFile >= static_cast<int>(files.size())) selectedFile = -1;
}

void Notch::DragOut(size_t index) {
    if (index >= files.size()) return;
    PIDLIST_ABSOLUTE id = nullptr;
    if (FAILED(SHParseDisplayName(files[index].path.c_str(), nullptr, &id, 0,
                                  nullptr))) {
        return;
    }
    IShellItemArray* items = nullptr;
    PCIDLIST_ABSOLUTE list[] = {id};
    IDataObject* data = nullptr;
    if (SUCCEEDED(SHCreateShellItemArrayFromIDLists(1, list, &items))) {
        items->BindToHandler(nullptr, BHID_DataObject, IID_IDataObject,
                             reinterpret_cast<void**>(&data));
        items->Release();
    }
    CoTaskMemFree(id);
    if (data) {
        draggingOut = true;
        DWORD effect = 0;
        SHDoDragDrop(hwnd, data, nullptr, DROPEFFECT_COPY | DROPEFFECT_LINK,
                     &effect);
        draggingOut = false;
        data->Release();
    }
}

void Notch::SaveTasks() {
    wstring all;
    for (const Task& t : tasks) all += (t.done ? L"1" : L"0") + t.text + L"\n";
    Wh_SetStringValue(L"tasks", all.c_str());
}

void Notch::SaveFiles() {
    wstring all;
    for (const FileItem& f : files) all += f.path + L"\n";
    Wh_SetStringValue(L"files", all.c_str());
}

void Notch::SaveDock() {
    wstring all;
    for (const DockItem& d : dock) {
        all += (d.isUrl ? L"U" : L"P") + d.path + L"\n";
    }
    Wh_SetStringValue(L"dock", all.c_str());
}

static UINT32 UrlAccent(const wstring& s) {
    static const UINT32 kPalette[] = {0x0A84FF, 0x32D74B, 0xFF9F0A,
                                      0xBF5AF2, 0xFF453A, 0x40C8E0};
    unsigned h = 0;
    for (wchar_t c : s) h = h * 31 + static_cast<unsigned>(c);
    return kPalette[h % 6];
}

static wstring FriendlyUrlName(const wstring& url) {
    wstring u = url;
    size_t p = u.find(L"://");
    if (p != wstring::npos) u.erase(0, p + 3);
    if (u.find(L"www.") == 0) u.erase(0, 4);
    size_t slash = u.find_first_of(L"/?#");
    if (slash != wstring::npos) u.resize(slash);
    size_t dot = u.find(L'.');
    if (dot != wstring::npos && dot > 0) u.resize(dot);
    if (!u.empty()) u[0] = towupper(u[0]);
    return u.empty() ? L"Link" : u;
}

void Notch::AddDockUrl(const wstring& raw) {
    if (dock.size() >= 5 || raw.empty()) return;
    wstring url = raw;
    while (!url.empty() && iswspace(url.front())) url.erase(url.begin());
    while (!url.empty() && iswspace(url.back())) url.pop_back();
    if (url.empty()) return;
    if (url.find(L"://") == wstring::npos) url = L"https://" + url;
    DockItem d;
    d.path = url;
    d.name = FriendlyUrlName(url);
    d.isUrl = true;
    d.color = UrlAccent(d.name);
    dock.push_back(std::move(d));
    SaveDock();
    g_dirty = true;
}

void Notch::LoadData() {
    std::vector<wchar_t> buffer(16384);
    auto lines = [&](const wchar_t* name) {
        std::vector<wstring> out;
        buffer[0] = 0;
        Wh_GetStringValue(name, buffer.data(), buffer.size());
        wstring all = buffer.data();
        size_t start = 0, end;
        while ((end = all.find(L'\n', start)) != wstring::npos) {
            out.push_back(all.substr(start, end - start));
            start = end + 1;
        }
        return out;
    };
    for (const wstring& line : lines(L"tasks")) {
        if (line.size() > 1) tasks.push_back({line[0] == L'1', line.substr(1)});
    }
    std::vector<wstring> saved = lines(L"files");
    for (auto it = saved.rbegin(); it != saved.rend(); ++it) {
        if (!it->empty()) AddFile(*it);
    }
    for (const wstring& raw : lines(L"dock")) {
        if (raw.empty() || dock.size() >= 5) continue;
        bool isUrl = false;
        wstring p = raw;
        if (p.size() > 2 && (p[0] == L'U' || p[0] == L'P') &&
            (p[1] == L'h' || p[1] == L'H' || p[2] == L':')) {
            isUrl = (p[0] == L'U');
            p.erase(0, 1);
        } else if (p.find(L"://") != wstring::npos) {
            isUrl = true;
        }
        DockItem d;
        d.path = p;
        d.isUrl = isUrl;
        if (isUrl) {
            d.name = FriendlyUrlName(p);
            d.color = UrlAccent(d.name);
        } else {
            d.name = PathFindFileNameW(p.c_str());
            if (d.name.empty()) d.name = p;
        }
        dock.push_back(std::move(d));
    }
    water = Wh_GetIntValue(L"water", 0);
    waterDay = Wh_GetIntValue(L"waterDay", 0);
    lyricMode = Wh_GetIntValue(L"lyricMode", 0) != 0;
}

void Notch::AddDockDialog(bool folder) {
    if (dock.size() >= 5) return;
    modalOpen = true;
    wstring chosen;
    if (folder) {
        BROWSEINFOW bi{};
        bi.hwndOwner = hwnd;
        bi.lpszTitle = L"Pin a folder to Oggy Notch Dock";
        bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
        PIDLIST_ABSOLUTE pidl = SHBrowseForFolderW(&bi);
        if (pidl) {
            wchar_t path[MAX_PATH]{};
            if (SHGetPathFromIDListW(pidl, path)) chosen = path;
            CoTaskMemFree(pidl);
        }
    } else {
        wchar_t path[MAX_PATH]{};
        OPENFILENAMEW ofn{sizeof(ofn)};
        ofn.hwndOwner = hwnd;
        ofn.lpstrFile = path;
        ofn.nMaxFile = MAX_PATH;
        ofn.lpstrFilter = L"Apps & Shortcuts\0*.exe;*.lnk;*.bat;*.cmd\0All Files\0*.*\0";
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
        if (GetOpenFileNameW(&ofn)) chosen = path;
    }
    modalOpen = false;
    if (!chosen.empty()) {
        DockItem d;
        d.path = chosen;
        d.name = PathFindFileNameW(chosen.c_str());
        if (d.name.empty()) d.name = chosen;
        size_t dot = d.name.rfind(L'.');
        if (dot != wstring::npos) d.name.resize(dot);
        dock.push_back(std::move(d));
        SaveDock();
        g_dirty = true;
    }
}

void Notch::ReadClipboard() {
    static UINT exclude = RegisterClipboardFormatW(
        L"ExcludeClipboardContentFromMonitorProcessing");
    static UINT allowHistory =
        RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");
    if (IsClipboardFormatAvailable(exclude) || !OpenClipboard(hwnd)) return;
    bool allowed = true;
    if (HANDLE h = GetClipboardData(allowHistory)) {
        if (auto* value = static_cast<DWORD*>(GlobalLock(h))) {
            allowed = *value != 0;
            GlobalUnlock(h);
        }
    }
    HANDLE h = allowed ? GetClipboardData(CF_UNICODETEXT) : nullptr;
    if (h) {
        if (auto* text = static_cast<const wchar_t*>(GlobalLock(h))) {
            wstring copy(text, wcsnlen(text, std::min<size_t>(
                                                 GlobalSize(h) / 2, 4000)));
            GlobalUnlock(h);
            if (!copy.empty()) {
                std::erase(clips, copy);
                clips.push_front(copy);
                while (clips.size() > 3) clips.pop_back();
                g_dirty = true;
            }
        }
    }
    CloseClipboard();
}

void Notch::CopyText(const wstring& text) {
    if (!OpenClipboard(hwnd)) return;
    EmptyClipboard();
    size_t size = (text.size() + 1) * sizeof(wchar_t);
    if (HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, size)) {
        memcpy(GlobalLock(memory), text.c_str(), size);
        GlobalUnlock(memory);
        if (!SetClipboardData(CF_UNICODETEXT, memory)) GlobalFree(memory);
    }
    CloseClipboard();
}

void Notch::OpenInput(int mode) {
    inputMode = mode;
    if (input) {
        SetForegroundWindow(input);
        return;
    }
    int w = static_cast<int>(350 * scale), h = static_cast<int>(40 * scale);
    input = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"OggyNotchInput",
        mode == 1 ? L"Add URL" : L"New task", WS_POPUP | WS_BORDER,
        winX + (pxW - w) / 2, winY + static_cast<int>(310 * scale), w, h,
        nullptr, nullptr, inst, nullptr);
    if (!input) return;
    editFont = CreateFontW(-static_cast<int>(15 * scale), 0, 0, 0, FW_NORMAL, 0,
                           0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0,
                           L"Segoe UI");
    edit = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                           static_cast<int>(10 * scale),
                           static_cast<int>(9 * scale),
                           w - static_cast<int>(22 * scale),
                           static_cast<int>(22 * scale), input, nullptr, inst,
                           nullptr);
    SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(editFont), TRUE);
    SendMessageW(edit, EM_SETLIMITTEXT, 220, 0);
    SendMessageW(edit, EM_SETCUEBANNER, TRUE,
                 reinterpret_cast<LPARAM>(
                     mode == 1 ? L"Enter URL (e.g. youtube.com), then Enter"
                               : L"New task, then press Enter"));
    ShowWindow(input, SW_SHOW);
    SetForegroundWindow(input);
    SetFocus(edit);
}

void Notch::FinishInput(bool save) {
    if (!input) return;
    if (save) {
        wchar_t text[260]{};
        GetWindowTextW(edit, text, 260);
        if (text[0]) {
            if (inputMode == 1) {
                AddDockUrl(text);
            } else {
                tasks.insert(tasks.begin(), {false, text});
                if (tasks.size() > 20) tasks.pop_back();
                SaveTasks();
            }
        }
    }
    HWND window = input;
    input = edit = nullptr;
    inputMode = 0;
    DestroyWindow(window);
    if (editFont) {
        DeleteObject(editFont);
        editFont = nullptr;
    }
    g_dirty = true;
}

LRESULT Notch::InputMessage(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_CTLCOLOREDIT: {
            HDC dc = reinterpret_cast<HDC>(w);
            SetTextColor(dc, RGB(255, 255, 255));
            SetBkColor(dc, RGB(23, 23, 26));
            return reinterpret_cast<LRESULT>(editBrush);
        }
        case WM_ERASEBKGND: {
            RECT r;
            GetClientRect(h, &r);
            FillRect(reinterpret_cast<HDC>(w), &r, editBrush);
            return 1;
        }
        case WM_ACTIVATE:
            if (LOWORD(w) == WA_INACTIVE && h == input) {
                PostMessageW(h, WM_CLOSE, 0, 0);
            }
            break;
        case WM_CLOSE:
            FinishInput(false);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

////////////////////////////////////////////////////////////////////////////////
// UI: window & D2D device

void Notch::Place() {
    POINT origin{0, 0};
    HMONITOR monitor = MonitorFromPoint(origin, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(monitor, &mi);

    UINT dpi = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static HMODULE shcore = LoadLibraryExW(L"shcore.dll", nullptr,
                                           LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (auto fn = reinterpret_cast<GetDpiForMonitor_t>(
            shcore ? GetProcAddress(shcore, "GetDpiForMonitor") : nullptr)) {
        UINT dpiY;
        fn(monitor, 0, &dpi, &dpiY);
    }
    scale = dpi / 96.0f * g_set.scale;
    int w = static_cast<int>(kCanvasW * scale);
    int h = static_cast<int>(kCanvasH * scale);
    winX = mi.rcMonitor.left + (mi.rcMonitor.right - mi.rcMonitor.left - w) / 2;
    monitorTop = mi.rcMonitor.top;
    winY = monitorTop + g_set.topOffset;

    if (w != pxW || h != pxH) {
        if (!memDc) memDc = CreateCompatibleDC(nullptr);
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        void* bits;
        HBITMAP fresh =
            CreateDIBSection(memDc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        HGDIOBJ previous = SelectObject(memDc, fresh);
        if (dib)
            DeleteObject(dib);
        else
            oldBitmap = previous;
        dib = fresh;
        pxW = w;
        pxH = h;
    }
    SetWindowPos(hwnd, HWND_TOPMOST, winX, winY, pxW, pxH, SWP_NOACTIVATE);
}

bool Notch::CreateDevice() {
    if (rt) return true;
    auto props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED));
    if (FAILED(d2d->CreateDCRenderTarget(&props, &rt))) return false;
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    rt->CreateSolidColorBrush(D2D1::ColorF(0xFFFFFF), &brush);
    rt->CreateLayer(&clipLayer);
    return true;
}

void Notch::DropDevice() {
    if (artBrush) {
        artBrush->Release();
        artBrush = nullptr;
    }
    if (art) {
        art->Release();
        art = nullptr;
        artSerial = -1;
    }
    if (cachedGlow) {
        cachedGlow->Release();
        cachedGlow = nullptr;
    }
    if (cachedMica) {
        cachedMica->Release();
        cachedMica = nullptr;
    }
    cachedGlowW = cachedGlowH = -1;
    for (FileItem& f : files) {
        if (f.icon) {
            f.icon->Release();
            f.icon = nullptr;
        }
    }
    for (DockItem& d : dock) {
        if (d.icon) {
            d.icon->Release();
            d.icon = nullptr;
        }
    }
    for (auto& [k, bmp] : alertIcons) {
        if (bmp) bmp->Release();
    }
    alertIcons.clear();
    for (auto& [k, bmp] : urlIcons) {
        if (bmp) bmp->Release();
    }
    urlIcons.clear();
    if (clipLayer) {
        clipLayer->Release();
        clipLayer = nullptr;
    }
    if (brush) {
        brush->Release();
        brush = nullptr;
    }
    if (rt) {
        rt->Release();
        rt = nullptr;
    }
}

void Notch::ApplyThemeSprings() {
    if (g_set.theme == Theme::Liquid) {
        width.k = 560;
        width.d = 34;
        height.k = 560;
        height.d = 34;
        hide.k = 520;
        hide.d = 34;
    } else {
        width.k = 720;
        width.d = 46;
        height.k = 720;
        height.d = 46;
        hide.k = 600;
        hide.d = 42;
    }
    fade.k = 1200;
    fade.d = 68;
    grow.k = 520;
    grow.d = 40;
    level.k = 460;
    level.d = 34;
    pageSlide.k = 680;
    pageSlide.d = 46;
    hoverGlow.k = 500;
    hoverGlow.d = 38;
}

bool Notch::Create(HINSTANCE instance) {
    inst = instance;
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &d2d)) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
                                   __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(&dwrite)))) {
        return false;
    }
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                     IID_PPV_ARGS(&wic));
    CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                     __uuidof(IMMDeviceEnumerator),
                     reinterpret_cast<void**>(&audio));
    auto dash = D2D1::StrokeStyleProperties();
    dash.dashStyle = D2D1_DASH_STYLE_DASH;
    d2d->CreateStrokeStyle(dash, nullptr, 0, &dashed);
    auto caps_ = D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND,
                                             D2D1_CAP_STYLE_ROUND);
    d2d->CreateStrokeStyle(caps_, nullptr, 0, &round);

    IDWriteFontCollection* fonts = nullptr;
    if (SUCCEEDED(dwrite->GetSystemFontCollection(&fonts))) {
        UINT32 index;
        BOOL exists = FALSE;
        fonts->FindFamilyName(L"Segoe Fluent Icons", &index, &exists);
        fluent = exists;
        fonts->Release();
    }

    editBrush = CreateSolidBrush(RGB(23, 23, 26));
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = L"OggyNotchWindow";
    RegisterClassW(&wc);
    wc.lpfnWndProc = InputProc;
    wc.lpszClassName = L"OggyNotchInput";
    RegisterClassW(&wc);
    hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        L"OggyNotchWindow", L"Oggy Notch", WS_POPUP, 0, 0, 1, 1, nullptr,
        nullptr, inst, nullptr);
    if (!hwnd) return false;

    width.x = width.target = 196;
    height.x = height.target = 32;
    fade.x = fade.target = 1;
    ApplyThemeSprings();

    Place();
    power = ReadPower(true);
    LoadData();
    TimerSet(false);
    RegisterDragDrop(hwnd, this);
    AddClipboardFormatListener(hwnd);
    static const GUID settings[] = {
        {0x5d3e9a59, 0xe9d5, 0x4b00, {0xa6, 0xbd, 0xff, 0x34, 0xff, 0x51, 0x65, 0x48}},
        {0x8ffee2c6, 0x2d01, 0x46be, {0xad, 0xb9, 0x39, 0x8a, 0xdd, 0xc5, 0xb4, 0xff}},
        {0xaded5e82, 0xb909, 0x4619, {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xac, 0x0b, 0xcb}}};
    for (int i = 0; i < 3; i++) {
        notify[i] = RegisterPowerSettingNotification(hwnd, &settings[i],
                                                     DEVICE_NOTIFY_WINDOW_HANDLE);
    }
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    activity = GetTickCount64();
    lastLayout = GetKeyboardLayout(
        GetWindowThreadProcessId(GetForegroundWindow(), nullptr));
    Push({PopupKind::Info, L"Oggy Notch 0.3",
          g_set.clickToOpen ? L"Click pill to open" : L"Hover to open",
          kIconCheck, kGreen});
    return CreateDevice();
}

void Notch::Destroy() {
    FinishInput(false);
    FreeMixer();
    DropDevice();
    if (cachedBody) {
        cachedBody->Release();
        cachedBody = nullptr;
    }
    for (auto& [key, format] : formats) format->Release();
    formats.clear();
    for (IUnknown* object : {static_cast<IUnknown*>(speaker),
                             static_cast<IUnknown*>(mic),
                             static_cast<IUnknown*>(audio),
                             static_cast<IUnknown*>(wic),
                             static_cast<IUnknown*>(dwrite),
                             static_cast<IUnknown*>(dashed),
                             static_cast<IUnknown*>(round),
                             static_cast<IUnknown*>(d2d)}) {
        if (object) object->Release();
    }
    if (hwnd) {
        for (HPOWERNOTIFY n : notify) {
            if (n) UnregisterPowerSettingNotification(n);
        }
        RemoveClipboardFormatListener(hwnd);
        RevokeDragDrop(hwnd);
        DestroyWindow(hwnd);
        UnregisterClassW(L"OggyNotchWindow", inst);
        UnregisterClassW(L"OggyNotchInput", inst);
    }
    if (editBrush) DeleteObject(editBrush);
    if (memDc) {
        SelectObject(memDc, oldBitmap);
        DeleteDC(memDc);
        DeleteObject(dib);
    }
}

void Notch::FreeMixer() {
    for (auto& m : mixerApps) {
        if (m.vol) m.vol->Release();
    }
    mixerApps.clear();
}

void Notch::PollMixer() {
    FreeMixer();
    if (!audio) return;
    IMMDevice* dev = nullptr;
    if (FAILED(audio->GetDefaultAudioEndpoint(eRender, eMultimedia, &dev)))
        return;
    IAudioSessionManager2* mgr = nullptr;
    if (SUCCEEDED(dev->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL,
                                nullptr, reinterpret_cast<void**>(&mgr)))) {
        IAudioSessionEnumerator* en = nullptr;
        if (SUCCEEDED(mgr->GetSessionEnumerator(&en))) {
            int count = 0;
            en->GetCount(&count);
            for (int i = 0; i < count && mixerApps.size() < 4; i++) {
                IAudioSessionControl* ctrl = nullptr;
                if (FAILED(en->GetSession(i, &ctrl))) continue;
                IAudioSessionControl2* ctrl2 = nullptr;
                ISimpleAudioVolume* vol = nullptr;
                AudioSessionState state = AudioSessionStateInactive;
                ctrl->GetState(&state);
                if (state == AudioSessionStateActive &&
                    SUCCEEDED(ctrl->QueryInterface(IID_PPV_ARGS(&ctrl2))) &&
                    SUCCEEDED(ctrl->QueryInterface(IID_PPV_ARGS(&vol)))) {
                    DWORD pid = 0;
                    ctrl2->GetProcessId(&pid);
                    wstring appName = L"System";
                    if (pid > 0) {
                        HANDLE p = OpenProcess(
                            PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                        if (p) {
                            wchar_t exe[MAX_PATH]{};
                            DWORD sz = MAX_PATH;
                            if (QueryFullProcessImageNameW(p, 0, exe, &sz)) {
                                appName = CleanAppName(exe);
                            }
                            CloseHandle(p);
                        }
                    }
                    bool dup = false;
                    for (const auto& existing : mixerApps)
                        if (existing.name == appName) dup = true;
                    if (!dup) {
                        float lvl = 1.0f;
                        BOOL mt = FALSE;
                        vol->GetMasterVolume(&lvl);
                        vol->GetMute(&mt);
                        mixerApps.push_back({appName, vol, lvl, mt});
                        vol = nullptr;  // owned by mixerApps
                    }
                }
                if (vol) vol->Release();
                if (ctrl2) ctrl2->Release();
                ctrl->Release();
            }
            en->Release();
        }
        mgr->Release();
    }
    dev->Release();
}

////////////////////////////////////////////////////////////////////////////////
// UI: status, popups and polling

void Notch::Present(const Popup& popup) {
    bool same = popupActive && current.kind == popup.kind;
    bool wasVol = same && popup.kind == PopupKind::Volume;
    current = popup;
    popupActive = true;
    ULONGLONG now = GetTickCount64();
    bool slider = popup.kind == PopupKind::Volume ||
                  popup.kind == PopupKind::Brightness;
    bool actionPill = popup.kind == PopupKind::Drive ||
                      popup.kind == PopupKind::Download;
    bool isNotice = popup.kind == PopupKind::Notice;
    bool isMiniBadge = popup.kind == PopupKind::Caps ||
                       popup.kind == PopupKind::Language ||
                       popup.kind == PopupKind::Mic;
    popupUntil = now + (isMiniBadge  ? 1300
                        : isNotice   ? 2000
                        : slider     ? (volumeExpanded ? 4000 : 1800)
                        : actionPill ? std::max(g_set.popupMs, 3500)
                                     : g_set.popupMs);
    level.target = std::max(popup.level, 0.0f);
    bool liquid = popup.kind == PopupKind::Charge ||
                  popup.kind == PopupKind::Unplug;
    level.k = liquid ? 65.0f : 480.0f;
    level.d = liquid ? 14.0f : 34.0f;
    if (!same) {
        popupStart = now;
        volumeExpanded = false;
        if (popup.kind == PopupKind::Charge) {
            level.x = 0;
        } else if (popup.kind == PopupKind::Unplug) {
            level.x = 1;
        } else if (!slider) {
            level.x = 0;
        } else {
            level.x = level.target;
        }
        level.v = 0;
        if (shown == View::Popup) fade.x = 0.25f;
    } else if (wasVol && volumeExpanded) {
        PollMixer();
    }
    g_dirty = true;
}

void Notch::Push(Popup popup) {
    if (popup.kind == PopupKind::Notice) {
        popups.push_back(std::move(popup));
        while (popups.size() > 5) popups.pop_front();
        return;
    }
    if (expanded && (popup.kind == PopupKind::Volume ||
                     popup.kind == PopupKind::Brightness)) {
        return;
    }
    if (popupActive && current.kind == PopupKind::Notice) {
        popups.push_front(current);
        popupActive = false;
    }
    Present(popup);
}

void Notch::PollPower(bool readMode) {
    PowerInfo now = ReadPower(readMode);
    wstring percent = std::to_wstring(now.percent) + L"%";
    wstring wStr = now.watts > 0.2f ? (L"  \u2022  " + FormatWatts(now.watts)) : L"";
    ULONGLONG tick = GetTickCount64();
    bool plugChanged = now.hasBattery && now.ac != power.ac;
    bool modeChanged = now.mode != power.mode || now.saver != power.saver;

    if (plugChanged) {
        acChanged = tick;
        if (g_set.battery) {
            if (now.ac) {
                Popup p;
                p.kind = PopupKind::Charge;
                p.title = now.watts >= 30.0f ? L"Fast charging"
                                             : L"Charger connected";
                p.detail = percent + L"  \u2022  " + now.mode;
                p.icon = kIconBolt;
                p.color = kGreen;
                p.level = now.percent / 100.0f;
                p.watts = now.watts;
                Push(std::move(p));
            } else {
                Popup p;
                p.kind = PopupKind::Unplug;
                p.title = L"Charger unplugged";
                p.detail = percent + L"  \u2022  " + now.mode;
                p.icon = kIconBattery;
                p.color = kOrange;
                p.level = now.percent / 100.0f;
                p.on = false;
                p.watts = now.watts;
                Push(std::move(p));
            }
        }
    } else if (modeChanged) {
        if (popupActive && tick - acChanged < 2500 &&
            (current.kind == PopupKind::Charge ||
             current.kind == PopupKind::Unplug)) {
            current.detail = percent + L"  \u2022  " + now.mode;
            if (now.watts > 0.2f) current.watts = now.watts;
        } else if (g_set.powerMode) {
            bool slow = now.saver || now.mode == L"Economy";
            bool fast = !slow && now.mode != L"Balanced";
            wstring title = now.saver != power.saver
                                ? (now.saver ? L"Energy saver on"
                                             : L"Energy saver off")
                                : now.mode + L" mode";
            Push({PopupKind::Power, title, L"Power mode: " + now.mode,
                  slow   ? kIconSlow
                  : fast ? kIconFast
                         : kIconMedium,
                  slow ? kGreen : fast ? kOrange : kBlue,
                  slow ? 0.33f : fast ? 1.0f : 0.66f});
        }
    } else if (popupActive &&
               (current.kind == PopupKind::Charge ||
                current.kind == PopupKind::Unplug) &&
               std::fabs(now.watts - current.watts) > 0.5f) {
        current.watts = now.watts;
        if (current.kind == PopupKind::Charge && now.watts >= 30.0f) {
            current.title = L"Fast charging";
        }
        g_dirty = true;
    }

    if (g_set.battery && now.hasBattery) {
        if (!now.ac && now.percent <= 20) {
            if (!lowWarned || (now.percent <= 10 && power.percent > 10)) {
                Push({PopupKind::Battery, L"Low battery",
                      percent + L" left" + wStr, kIconLow, kRed,
                      now.percent / 100.0f, true, now.watts});
                lowWarned = true;
            }
        } else {
            lowWarned = false;
        }
        if (now.ac && now.percent == 100) {
            if (!fullWarned && power.percent < 100) {
                Push({PopupKind::Battery, L"Fully charged",
                      L"You can unplug the charger", kIconBattery, kGreen, 1});
            }
            fullWarned = true;
        } else {
            fullWarned = false;
        }
    }
    if (plugChanged || modeChanged || now.percent != power.percent ||
        std::fabs(now.watts - power.watts) > 0.8f) {
        g_dirty = true;
    }
    power = now;
}

static IAudioEndpointVolume* Endpoint(IMMDeviceEnumerator* audio,
                                      EDataFlow flow) {
    IMMDevice* device = nullptr;
    IAudioEndpointVolume* result = nullptr;
    if (SUCCEEDED(audio->GetDefaultAudioEndpoint(flow, eMultimedia, &device))) {
        device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                         reinterpret_cast<void**>(&result));
        device->Release();
    }
    return result;
}

void Notch::PollAudio(ULONGLONG now) {
    if (!audio) return;
    if (!speaker || now - endpointTime > 3000) {
        if (speaker) speaker->Release();
        if (mic) mic->Release();
        speaker = Endpoint(audio, eRender);
        wstring id;
        IMMDevice* device = nullptr;
        if (SUCCEEDED(audio->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                     &device))) {
            LPWSTR text = nullptr;
            if (SUCCEEDED(device->GetId(&text))) {
                id = text;
                CoTaskMemFree(text);
            }
            device->Release();
        }
        if (id != speakerId) {
            speakerId = id;
            volume = -1;
        }
        mic = Endpoint(audio, eCapture);
        endpointTime = now;
    }
    float value = 0;
    BOOL mute = FALSE;
    if (speaker && SUCCEEDED(speaker->GetMasterVolumeLevelScalar(&value)) &&
        SUCCEEDED(speaker->GetMute(&mute))) {
        if (volume >= 0 && g_set.volume && dragSlider == -2 &&
            (std::fabs(value - volume) > 0.004f || mute != muted)) {
            int percent = static_cast<int>(value * 100 + 0.5f);
            Push({PopupKind::Volume, mute ? L"Muted" : L"Volume",
                  std::to_wstring(percent) + L"%",
                  mute || !percent ? kIconMute : kIconVolume, kCyan,
                  mute ? 0 : value});
        }
        volume = value;
        muted = mute;
    }
    if (mic && SUCCEEDED(mic->GetMute(&mute))) {
        if (micKnown && mute != micMuted && g_set.devices) {
            Push({PopupKind::Mic, mute ? L"Microphone muted" : L"Microphone on",
                  L"", kIconMic, mute ? kRed : kGreen, -1, !mute});
        }
        micMuted = mute;
        micKnown = true;
    }
}

void Notch::PollSystem() {
    FILETIME idle, kernel, user;
    if (GetSystemTimes(&idle, &kernel, &user)) {
        auto value = [](FILETIME f) {
            return (static_cast<ULONGLONG>(f.dwHighDateTime) << 32) |
                   f.dwLowDateTime;
        };
        ULONGLONG i = value(idle), total = value(kernel) + value(user);
        if (lastTotal && total > lastTotal) {
            cpu = 1 - static_cast<float>(i - lastIdle) / (total - lastTotal);
        }
        lastIdle = i;
        lastTotal = total;
    }
    MEMORYSTATUSEX memory{sizeof(memory)};
    if (GlobalMemoryStatusEx(&memory)) ram = memory.dwMemoryLoad / 100.0f;
    g_dirty = true;
}

void Notch::TimerSet(bool isBreak) {
    timerBreak = isBreak;
    timerRunning = false;
    timerTotal = (isBreak ? g_set.breakMinutes : g_set.focusMinutes) * 60000ULL;
    timerLeft = timerTotal;
}

ULONGLONG Notch::TimerRemaining(ULONGLONG now) {
    if (!timerRunning) return timerLeft;
    return timerEnd > now ? timerEnd - now : 0;
}

ULONGLONG Notch::RecordElapsed(ULONGLONG now) {
    if (!recManual) return 0;
    return recAccum + (recPaused ? 0 : (now - recStart));
}

void Notch::PollTimer(ULONGLONG now) {
    if (timerRunning && now >= timerEnd) {
        bool wasBreak = timerBreak;
        TimerSet(!wasBreak);
        MessageBeep(MB_ICONASTERISK);
        Push({PopupKind::Info, wasBreak ? L"Break is over" : L"Focus done",
              wasBreak ? L"Ready for the next round" : L"Take a short break",
              kIconCheck, kOrange});
    }
}

static wstring LayoutBadge(HKL layout, wstring& fullName) {
    LANGID langId = LOWORD(reinterpret_cast<ULONG_PTR>(layout));
    LCID lcid = MAKELCID(langId, SORT_DEFAULT);
    wchar_t iso[16]{}, name[64]{};
    GetLocaleInfoW(lcid, LOCALE_SISO639LANGNAME, iso, 16);
    GetLocaleInfoW(lcid, LOCALE_SENGLISHLANGUAGENAME, name, 64);
    CharUpperBuffW(iso, static_cast<DWORD>(wcslen(iso)));
    fullName = name;
    return iso[0] ? wstring(iso) : L"KB";
}

void Notch::Poll(ULONGLONG now) {
    if (now - powerPoll >= 100) {
        powerPoll = now;
        bool readMode = (now - modePoll >= 900);
        if (readMode) modePoll = now;
        PollPower(readMode);
    }
    if (now - volumePoll >= 90) {
        volumePoll = now;
        PollAudio(now);
    }
    if (volumeExpanded && now - mixerPoll >= 1200) {
        mixerPoll = now;
        PollMixer();
        g_dirty = true;
    }

    // Keyboard locks & Input language
    int capsNow = GetKeyState(VK_CAPITAL) & 1;
    int numNow = GetKeyState(VK_NUMLOCK) & 1;
    int scrlNow = GetKeyState(VK_SCROLL) & 1;
    if (g_set.capsLock) {
        if (caps >= 0 && capsNow != caps) {
            Popup p{PopupKind::Caps,
                    capsNow ? L"Caps Lock ON" : L"Caps Lock OFF", L"",
                    kIconLock, capsNow ? kBlue : kGray, -1, capsNow != 0};
            p.badge = L"A";
            Push(std::move(p));
        }
        if (numLock >= 0 && numNow != numLock) {
            Popup p{PopupKind::Caps, numNow ? L"Num Lock ON" : L"Num Lock OFF",
                    L"", kIconKeyboard, numNow ? kCyan : kGray, -1,
                    numNow != 0};
            p.badge = L"123";
            Push(std::move(p));
        }
        if (scrollLock >= 0 && scrlNow != scrollLock) {
            Popup p{PopupKind::Caps,
                    scrlNow ? L"Scroll / Fn Lock ON" : L"Scroll / Fn Lock OFF",
                    L"", kIconKeyboard, scrlNow ? kAmber : kGray, -1,
                    scrlNow != 0};
            p.badge = L"FN";
            Push(std::move(p));
        }
        HWND fg = GetForegroundWindow();
        if (fg) {
            HKL cur = GetKeyboardLayout(GetWindowThreadProcessId(fg, nullptr));
            if (cur && lastLayout && cur != lastLayout) {
                wstring full;
                wstring iso = LayoutBadge(cur, full);
                Popup p{PopupKind::Language, full.empty() ? L"Language" : full,
                        L"Keyboard layout switched", kIconGlobe, kPurple, -1,
                        true};
                p.badge = iso;
                Push(std::move(p));
            }
            if (cur) lastLayout = cur;
        }
    }
    caps = capsNow;
    numLock = numNow;
    scrollLock = scrlNow;

    PollTimer(now);
    if (now - systemPoll >= 1000) {
        systemPoll = now;
        if (expanded && page == View::Shelf) PollSystem();
        if (timerRunning || recManual || g_recDetected) g_dirty = true;
    }
    if (now - shellPoll >= 700) {
        shellPoll = now;
        QUERY_USER_NOTIFICATION_STATE state{};
        bool wasFs = fullscreen;
        fullscreen = g_set.hideFullscreen &&
                     SUCCEEDED(SHQueryUserNotificationState(&state)) &&
                     (state == QUNS_BUSY ||
                      state == QUNS_RUNNING_D3D_FULL_SCREEN ||
                      state == QUNS_PRESENTATION_MODE);
        if (!fullscreen && !input && !modalOpen &&
            (wasFs || now - topMostTick > 2500)) {
            topMostTick = now;
            SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    }

    // Idle ambient check
    if (g_set.ambientMinutes > 0 && !expanded && !popupActive && !inside) {
        LASTINPUTINFO lii{sizeof(lii)};
        if (GetLastInputInfo(&lii)) {
            DWORD idleMs = GetTickCount() - lii.dwTime;
            bool wantAmbient =
                idleMs >= static_cast<DWORD>(g_set.ambientMinutes) * 60000u;
            if (wantAmbient != ambient) {
                ambient = wantAmbient;
                g_dirty = true;
            }
        }
    } else if (ambient) {
        ambient = false;
        g_dirty = true;
    }

    // Pull shared data from worker threads
    std::deque<Popup> events;
    std::deque<Notice> fresh;
    std::deque<CompletedDownload> doneDls;
    {
        std::lock_guard guard(g_lock);
        media = g_media;
        history = g_history;
        devices = g_devices;
        drives = g_drives;
        transfer = g_transfer;
        weather = g_weather;
        events.swap(g_events);
        fresh.swap(g_fresh);
        doneDls.swap(g_completedDownloads);
    }
    for (const Popup& e : events) {
        if ((e.kind == PopupKind::Drive && g_set.usbDrives) ||
            (e.kind != PopupKind::Drive && g_set.devices)) {
            Push(e);
        }
    }
    for (const CompletedDownload& dl : doneDls) {
        Popup p;
        p.kind = PopupKind::Download;
        p.title = L"Download complete";
        p.detail = dl.name;
        p.icon = kIconDownload;
        p.color = kGreen;
        p.level = 1.0f;
        p.actionPath = dl.path;
        Push(std::move(p));
    }
    for (const Notice& n : fresh) {
        if (g_set.alertSound) MessageBeep(MB_OK);
        Push({PopupKind::Notice, n.app,
              g_set.hideText ? L"New notification"
                             : n.title + (n.body.empty() ? L"" : L": " + n.body),
              kIconBell, kBlue});
    }
}

D2D1_RECT_F Notch::Body() {
    float w = std::max(44.0f, width.x), h = std::max(1.0f, height.x);
    float top = g_set.floating ? 8.0f : 0.0f;
    top -= std::clamp(hide.x, 0.0f, 1.0f) * (h + top + 6);
    return D2D1::RectF((kCanvasW - w) / 2, top, (kCanvasW + w) / 2, top + h);
}

double Notch::Position() {
    double p = media.position;
    if (media.playing) p += (GetTickCount64() - media.tick) / 1000.0;
    return media.duration > 0 ? std::min(p, media.duration) : p;
}

int Notch::CurrentLine(double position) {
    int line = -1;
    for (size_t i = 0; i < media.lyrics.size(); i++) {
        if (media.lyrics[i].time <= position + 0.25) line = static_cast<int>(i);
    }
    return line;
}

UINT32 Notch::CurrentAccent() const {
    return (static_cast<UINT32>(std::clamp(accR, 0.0f, 255.0f)) << 16) |
           (static_cast<UINT32>(std::clamp(accG, 0.0f, 255.0f)) << 8) |
           static_cast<UINT32>(std::clamp(accB, 0.0f, 255.0f));
}

D2D1_SIZE_F Notch::SizeOf(View view) {
    bool dots = g_set.privacyDots && (g_camActive || g_micActive);
    float dotPad = dots ? 24.0f : 0.0f;
    switch (view) {
        case View::Idle:
            return {196 + dotPad, 32};
        case View::Ambient:
            return {weather.empty() ? 180.0f : 250.0f, 28};
        case View::Recording:
            return {224, 34};
        case View::Download:
            return {260, 34};
        case View::Mini:
            return {284 + dotPad, 34};
        case View::Lyric: {
            int line = CurrentLine(Position());
            wstring words = line >= 0 ? media.lyrics[line].text : L"";
            if (words != measured) {
                measured = words;
                measuredWidth = TextWidth(words, 13, 600);
            }
            return {std::clamp(measuredWidth + 114 + dotPad, 284.0f, 560.0f),
                    38};
        }
        case View::Timer:
            return {214 + dotPad, 34};
        case View::Popup: {
            float ps = g_set.popupScale;
            if (current.kind == PopupKind::Caps ||
                current.kind == PopupKind::Mic ||
                current.kind == PopupKind::Language) {
                return {current.kind == PopupKind::Language ? 168.0f : 150.0f,
                        32};
            }
            if (current.kind == PopupKind::Volume && volumeExpanded) {
                float extra =
                    static_cast<float>(mixerApps.size()) * 32.0f + 12.0f;
                return {356 * ps, (52 + std::max(extra, 36.0f)) * std::max(0.85f, ps)};
            }
            if (current.kind == PopupKind::Drive ||
                current.kind == PopupKind::Download) {
                return {348 * ps, 58 * ps};
            }
            if (current.kind == PopupKind::Volume) {
                return {316 * ps, 48 * ps};
            }
            if (current.kind == PopupKind::Notice) {
                return {328 * ps, 60 * ps};
            }
            return {318 * ps, 52 * ps};
        }
        case View::Music:
            return {kWide, lyricMode ? 208.0f : 184.0f};
        case View::Config:
            return {kWide, 452};
        case View::Shelf:
            return {kWide, 294};
        default:
            return {kWide, 288};
    }
}

void Notch::SwitchPage(View next) {
    if (next == page) return;
    int oldIdx = static_cast<int>(page);
    int newIdx = static_cast<int>(next);
    page = next;
    pageSlide.x = newIdx > oldIdx ? 34.0f : -34.0f;
    pageSlide.target = 0;
    lastPageIdx = newIdx;
    wifiPopup = false;
    btPopup = false;
    dockMenu = false;
    if (page == View::Alerts) g_unreadAlerts = 0;
    g_dirty = true;
}

////////////////////////////////////////////////////////////////////////////////
// UI: smart pill behavior

void Notch::Hover(ULONGLONG now) {
    POINT p;
    GetCursorPos(&p);
    float x = (p.x - winX) / scale, y = (p.y - winY) / scale;
    bool wasInside = inside;
    if (hidden) {
        // Touch the top edge in the middle: wake to the SMALL collapsed pill.
        inside = std::fabs(x - kCanvasW / 2) < 130 && p.y >= monitorTop &&
                 p.y <= monitorTop + 5;
        if (inside) {
            hidden = false;
            activity = now;
            ambient = false;
            g_dirty = true;
        }
    } else {
        D2D1_RECT_F r = Body();
        float top = expanded ? r.top : -static_cast<float>(g_set.topOffset);
        inside = x >= r.left - 5 && x <= r.right + 5 &&
                 y >= std::min(top, r.top) &&
                 y <= r.bottom + (expanded ? 12 : 4);
    }

    hoverGlow.target = inside && !expanded ? 1.0f : 0.0f;

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    LONG_PTR next = inside && !hidden ? style & ~WS_EX_TRANSPARENT
                                      : style | WS_EX_TRANSPARENT;
    if (style != next) SetWindowLongPtrW(hwnd, GWL_EXSTYLE, next);

    bool button = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    if (inside) {
        leaveSince = 0;
        activity = now;
        if (!hoverSince || !wasInside) hoverSince = now;

        // Hover-expand Volume Mixer popup when hovering over it!
        if (popupActive && current.kind == PopupKind::Volume &&
            !volumeExpanded && now - hoverSince >= 180) {
            volumeExpanded = true;
            mixerPoll = now;
            PollMixer();
            popupUntil = std::max(popupUntil, now + 4000);
            g_dirty = true;
        }

        // Only auto-expand on hover if clickToOpen is disabled
        if (!g_set.clickToOpen && !expanded && !popupActive && !button &&
            now - hoverSince >= static_cast<ULONGLONG>(g_set.openDelay)) {
            expanded = true;
            SwitchPage(media.has && media.playing ? View::Music : View::Home);
        }
        if (popupActive && current.kind != PopupKind::Notice) {
            popupUntil = std::max(popupUntil, now + 1200);
        }
    } else {
        hoverSince = 0;
        if (dragSlider == -2 && volumeExpanded && popupActive &&
            current.kind == PopupKind::Volume) {
            volumeExpanded = false;
            g_dirty = true;
        }
        if (expanded) {
            // Instant close when clicking outside the open notch!
            if (button && !input && !modalOpen && !dragOver && !draggingOut) {
                expanded = false;
                wifiPopup = btPopup = dockMenu = false;
                leaveSince = 0;
                activity = 0;
                g_dirty = true;
            } else {
                if (!leaveSince) leaveSince = now;
                if (input || modalOpen || dragOver || draggingOut || button) {
                    leaveSince = now;
                } else if (now - leaveSince >
                           static_cast<ULONGLONG>(g_set.hideDelay)) {
                    expanded = false;
                    activity = 0;
                }
            }
        }
    }
}

void Notch::Decide(ULONGLONG now) {
    if (expanded) {
        std::erase_if(popups, [](const Popup& p) {
            return p.kind == PopupKind::Notice;
        });
    }
    if (popupActive && now >= popupUntil && dragSlider == -2) {
        popupActive = false;
        volumeExpanded = false;
        activity = now;
    }
    if (!popupActive && !popups.empty() && !expanded) {
        Popup next = popups.front();
        popups.pop_front();
        Present(next);
    }

    bool playing = media.has && media.playing;
    bool lyricBar = playing && lyricMode && !media.lyrics.empty();
    bool recording = g_set.recordingPill && (recManual || g_recDetected);
    bool downloading = g_set.downloads && transfer.active;

    View view = expanded      ? page
                : popupActive ? View::Popup
                : recording   ? View::Recording
                : downloading ? View::Download
                : lyricBar    ? View::Lyric
                : playing     ? View::Mini
                : timerRunning ? View::Timer
                : ambient     ? View::Ambient
                              : View::Idle;
    if (view != wanted) {
        wanted = view;
        g_dirty = true;
    }

    bool keep = expanded || popupActive || playing || timerRunning ||
                recording || downloading || inside || ambient ||
                (g_set.privacyDots && (g_camActive || g_micActive));
    if (keep) activity = now;
    bool hideNow = g_set.autoHide && !keep &&
                   now - activity >= static_cast<ULONGLONG>(g_set.hideDelay);
    if (hideNow != hidden) {
        hidden = hideNow;
        g_dirty = true;
    }
    hide.target = hidden ? 1.0f : 0.0f;

    D2D1_SIZE_F size = SizeOf(wanted);
    width.target = size.width;
    height.target = size.height;
    grow.target = expanded ? 1.0f : 0.0f;

    if (shown != wanted) {
        fade.target = 0;
        if (fade.x < 0.25f) {
            shown = wanted;
            fade.target = 1;
        }
    } else {
        fade.target = 1;
    }
}

void Notch::ApplySliderDrag(float x) {
    float span = std::max(1.0f, activeSliderRect.right - activeSliderRect.left);
    float val = std::clamp((x - activeSliderRect.left) / span, 0.0f, 1.0f);
    if (dragSlider == -3) {
        int pct = std::clamp(static_cast<int>(70 + val * 70 + 0.5f), 70, 140);
        g_set.popupScale = pct / 100.0f;
        Wh_SetIntValue(L"ui_popupScale", pct);
        g_dirty = true;
        return;
    }
    if (dragSlider == -1 && speaker) {
        speaker->SetMasterVolumeLevelScalar(val, nullptr);
        if (val > 0.01f && muted) speaker->SetMute(FALSE, nullptr);
        volume = val;
        muted = FALSE;
        current.level = val;
        current.detail = std::to_wstring(static_cast<int>(val * 100 + 0.5f)) + L"%";
        level.target = level.x = val;
        popupUntil = GetTickCount64() + 3000;
    } else if (dragSlider >= 0 &&
               static_cast<size_t>(dragSlider) < mixerApps.size()) {
        auto& app = mixerApps[dragSlider];
        if (app.vol) {
            app.vol->SetMasterVolume(val, nullptr);
            if (val > 0.01f && app.muted) app.vol->SetMute(FALSE, nullptr);
            app.level = val;
            app.muted = FALSE;
        }
        popupUntil = GetTickCount64() + 3000;
    }
    g_dirty = true;
}

void Notch::RunConvert(int action) {
    if (action == kConvPdf) {
        std::vector<wstring> imgs;
        if (selectedFile >= 0 && static_cast<size_t>(selectedFile) < files.size() &&
            IsImageFile(files[selectedFile].path)) {
            imgs.push_back(files[selectedFile].path);
        }
        for (const auto& f : files) {
            if (IsImageFile(f.path) &&
                std::find(imgs.begin(), imgs.end(), f.path) == imgs.end()) {
                imgs.push_back(f.path);
            }
        }
        if (imgs.empty()) return;
        wstring dst = ReplacePathSuffix(imgs[0], L"_converted", L".pdf");
        bool ok = WriteImagesToPdf(wic, imgs, dst);
        if (ok) {
            AddFile(dst);
            SaveFiles();
            Push({PopupKind::Download, L"PDF created",
                  PathFindFileNameW(dst.c_str()), kIconFile, kGreen, 1.0f,
                  true, 0, 0, dst});
        } else {
            Push({PopupKind::Info, L"PDF conversion failed",
                  L"Check image format", kIconClose, kRed});
        }
        return;
    }

    if (selectedFile < 0 || static_cast<size_t>(selectedFile) >= files.size())
        return;
    wstring src = files[selectedFile].path;
    if (!IsImageFile(src)) return;

    GUID fmt = GUID_ContainerFormatJpeg;
    wstring suffix = L"_converted", ext = L".jpg";
    int quality = 90, maxDim = 0;
    if (action == kConvPng) {
        fmt = GUID_ContainerFormatPng;
        ext = L".png";
    } else if (action == kConvWebp) {
        fmt = kGuidWebp;
        ext = L".webp";
    } else if (action == kConvCompress) {
        fmt = GUID_ContainerFormatJpeg;
        suffix = L"_compressed";
        ext = L".jpg";
        quality = 58;
        maxDim = 1600;
    }

    std::vector<BYTE> out;
    UINT w = 0, h = 0;
    bool ok = EncodeImageWithWic(wic, src, fmt, quality, maxDim, out, w, h);
    if (!ok && action == kConvWebp) {
        Push({PopupKind::Info, L"WebP encoder unavailable",
              L"Install WebP extension or use JPG", kIconClose, kOrange});
        return;
    }
    wstring dst = ReplacePathSuffix(src, suffix, ext);
    if (ok && WriteBytesToFile(dst, out)) {
        AddFile(dst);
        SaveFiles();
        wstring detail = PathFindFileNameW(dst.c_str());
        detail += L" (" + FormatBytes(out.size()) + L")";
        Push({PopupKind::Download,
              action == kConvCompress ? L"Compressed!" : L"Converted!", detail,
              kIconCheck, kGreen, 1.0f, true, 0, 0, dst});
    } else {
        Push({PopupKind::Info, L"Conversion failed", L"Could not save file",
              kIconClose, kRed});
    }
}

void Notch::Click(float x, float y, bool rightClick) {
    for (auto it = hits.rbegin(); it != hits.rend(); ++it) {
        const Hit hit = *it;
        if (x < hit.rect.left || x > hit.rect.right || y < hit.rect.top ||
            y > hit.rect.bottom) {
            continue;
        }
        ULONGLONG now = GetTickCount64();
        size_t index = static_cast<size_t>(hit.index);
        switch (hit.action) {
            case kOpenPopup:
                if (popupActive) {
                    if (current.kind == PopupKind::Notice) {
                        SwitchPage(View::Alerts);
                    } else if (current.kind == PopupKind::Device ||
                               current.kind == PopupKind::Drive) {
                        SwitchPage(View::Devices);
                    } else {
                        SwitchPage(View::Home);
                    }
                    popupActive = false;
                    expanded = true;
                } else {
                    // Collapsed pill click -> expand full panel!
                    expanded = true;
                    SwitchPage(media.has && media.playing ? View::Music
                               : transfer.active          ? View::Shelf
                                                          : View::Home);
                }
                break;
            case kCollapse:
                expanded = false;
                break;
            case kPrev:
            case kToggle:
            case kNext:
                g_command = hit.action == kPrev     ? kCmdPrev
                            : hit.action == kToggle ? kCmdToggle
                                                    : kCmdNext;
                SetEvent(g_mediaEvent);
                break;
            case kSeek: {
                double part = std::clamp(
                    (x - seekRect.left) / (seekRect.right - seekRect.left), 0.0f,
                    1.0f);
                g_seek = part * media.duration;
                SetEvent(g_mediaEvent);
                break;
            }
            case kLyricToggle:
                lyricMode = !lyricMode;
                Wh_SetIntValue(L"lyricMode", lyricMode);
                if (lyricMode && media.lyrics.empty()) SetEvent(g_lyricsEvent);
                break;
            case kTab:
                SwitchPage(static_cast<View>(hit.index));
                break;
            case kConfig:
                SwitchPage(page == View::Config ? View::Home : View::Config);
                break;
            case kThemeCycle: {
                int next = hit.index >= 0
                               ? hit.index
                               : (static_cast<int>(g_set.theme) + 1) % kThemeCount;
                g_set.theme = static_cast<Theme>(std::clamp(next, 0, kThemeCount - 1));
                Wh_SetIntValue(L"ui_theme", static_cast<int>(g_set.theme));
                ApplyThemeSprings();
                break;
            }
            case kSwitch: {
                const Toggle& t = kToggles[index];
                bool value = !(g_set.*t.field);
                Wh_SetIntValue(OverrideName(t).c_str(), value);
                g_reload = true;
                break;
            }
            case kClear: {
                std::lock_guard guard(g_lock);
                g_history.clear();
                history.clear();
                g_unreadAlerts = 0;
                break;
            }
            case kAlertDelete: {
                std::lock_guard guard(g_lock);
                if (index < g_history.size()) {
                    g_history.erase(g_history.begin() + index);
                }
                if (index < history.size()) {
                    history.erase(history.begin() + index);
                }
                break;
            }
            case kAlertTest: {
                Notice n{L"Oggy Notch", L"Test alert",
                         L"Alerts and sound chime check", L"Now"};
                {
                    std::lock_guard guard(g_lock);
                    g_history.push_front(n);
                }
                if (g_set.alertSound) MessageBeep(MB_OK);
                Push({PopupKind::Notice, n.app, n.title + L": " + n.body,
                      kIconBell, kBlue});
                break;
            }
            case kAlertSoundToggle:
                g_set.alertSound = !g_set.alertSound;
                Wh_SetIntValue(L"ui_alertSound", g_set.alertSound ? 1 : 0);
                if (g_set.alertSound) MessageBeep(MB_OK);
                break;
            case kOpenFolder:
                OpenAndSelect(current.actionPath.empty() ? transfer.path
                                                         : current.actionPath);
                popupActive = false;
                break;
            case kEjectDrive: {
                wchar_t letter = hit.index ? static_cast<wchar_t>(hit.index)
                                           : current.driveLetter;
                if (letter) {
                    g_ejectLetter = letter;
                    SetEvent(g_deviceEvent);
                }
                break;
            }
            case kWifi:
                if (rightClick) {
                    btPopup = false;
                    dockMenu = false;
                    wifiPopup = !wifiPopup;
                    if (wifiPopup) {
                        g_scanWifiNow = true;
                        SetEvent(g_deviceEvent);
                    }
                } else {
                    g_toggleRadio = 1;
                    SetEvent(g_deviceEvent);
                }
                break;
            case kBluetooth:
                if (rightClick) {
                    wifiPopup = false;
                    dockMenu = false;
                    btPopup = !btPopup;
                    SetEvent(g_deviceEvent);
                } else {
                    g_toggleRadio = 2;
                    SetEvent(g_deviceEvent);
                }
                break;
            case kWifiSettings:
                Open(L"ms-settings:network-wifi");
                wifiPopup = false;
                break;
            case kBtSettings:
                Open(L"ms-settings:bluetooth");
                btPopup = false;
                break;
            case kPopupClose:
                wifiPopup = btPopup = dockMenu = false;
                break;
            case kDnd:
                SwitchPage(View::Alerts);
                break;
            case kMic:
                if (mic) {
                    mic->SetMute(!micMuted, nullptr);
                    micMuted = !micMuted;
                }
                break;
            case kRecordPause:
                if (recManual) {
                    if (recPaused) {
                        recStart = now;
                        recPaused = false;
                    } else {
                        recAccum += now - recStart;
                        recPaused = true;
                    }
                }
                break;
            case kRecordStop:
                recManual = false;
                recPaused = false;
                recAccum = 0;
                SendWinAltKey('R');
                break;
            case kPowerCard:
                Open(L"ms-settings:powersleep");
                break;
            case kTimerPlay:
                if (timerRunning) {
                    timerLeft = TimerRemaining(now);
                    timerRunning = false;
                } else {
                    timerEnd = now + timerLeft;
                    timerRunning = true;
                }
                break;
            case kTimerReset:
                TimerSet(false);
                break;
            case kTimerLess:
            case kTimerMore: {
                long long ms = static_cast<long long>(timerTotal) +
                               (hit.action == kTimerMore ? 300000 : -300000);
                timerTotal = std::clamp<long long>(ms, 60000, 180 * 60000);
                timerLeft = timerTotal;
                timerRunning = false;
                break;
            }
            case kTaskAdd:
                OpenInput();
                break;
            case kTaskCheck:
                if (index < tasks.size()) {
                    tasks[index].done = !tasks[index].done;
                    SaveTasks();
                }
                break;
            case kTaskDelete:
                if (index < tasks.size()) {
                    tasks.erase(tasks.begin() + index);
                    SaveTasks();
                }
                break;
            case kWater:
                water += 250;
                Wh_SetIntValue(L"water", water);
                break;
            case kAi:
                Open(L"https://gemini.google.com/");
                break;
            case kTranslate:
                Open(L"https://translate.google.com/");
                break;
            case kFileOpen:
                pressedFile = hit.index;
                pressedAt = {static_cast<LONG>(x * scale),
                             static_cast<LONG>(y * scale)};
                SetCapture(hwnd);
                break;
            case kFileRemove:
                RemoveFile(index);
                SaveFiles();
                break;
            case kFilesClear:
                while (!files.empty()) RemoveFile(0);
                SaveFiles();
                break;
            case kConvJpg:
            case kConvPng:
            case kConvWebp:
            case kConvCompress:
            case kConvPdf:
                RunConvert(hit.action);
                break;
            case kClipCopy:
                if (index < clips.size()) CopyText(wstring(clips[index]));
                break;
            case kDockLaunch:
                if (rightClick) {
                    if (index < dock.size()) {
                        if (dock[index].icon) dock[index].icon->Release();
                        dock.erase(dock.begin() + index);
                        SaveDock();
                    }
                } else if (index < dock.size()) {
                    Open(dock[index].path.c_str());
                }
                break;
            case kDockAdd:
                wifiPopup = btPopup = false;
                dockMenu = !dockMenu;
                break;
            case kDockPickApp:
                dockMenu = false;
                AddDockDialog(false);
                break;
            case kDockPickFolder:
                dockMenu = false;
                AddDockDialog(true);
                break;
            case kDockPickUrl:
                dockMenu = false;
                OpenInput(1);
                break;
            case kPopupScaleSlider:
                dragSlider = -3;
                activeSliderRect = hit.rect;
                SetCapture(hwnd);
                ApplySliderDrag(x);
                break;
            case kMasterSlider:
                dragSlider = -1;
                activeSliderRect = hit.rect;
                SetCapture(hwnd);
                ApplySliderDrag(x);
                break;
            case kMixerSlider:
                dragSlider = hit.index;
                activeSliderRect = hit.rect;
                SetCapture(hwnd);
                ApplySliderDrag(x);
                break;
            case kMixerMute:
                if (index < mixerApps.size() && mixerApps[index].vol) {
                    mixerApps[index].muted = !mixerApps[index].muted;
                    mixerApps[index].vol->SetMute(mixerApps[index].muted,
                                                  nullptr);
                }
                break;
        }
        g_dirty = true;
        return;
    }
}

////////////////////////////////////////////////////////////////////////////////
// UI: drawing helpers

IDWriteTextFormat* Notch::GetFormat(float size, int weight, int align,
                                    bool icon) {
    auto key = std::make_tuple(static_cast<int>(size * 10), weight, align, icon);
    IDWriteTextFormat*& format = formats[key];
    if (!format) {
        const wchar_t* family = !icon    ? L"Segoe UI"
                                : fluent ? L"Segoe Fluent Icons"
                                         : L"Segoe MDL2 Assets";
        dwrite->CreateTextFormat(
            family, nullptr, static_cast<DWRITE_FONT_WEIGHT>(weight),
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size,
            L"en-us", &format);
        if (!format) {
            formats.erase(key);
            return nullptr;
        }
        format->SetTextAlignment(align == 1   ? DWRITE_TEXT_ALIGNMENT_CENTER
                                 : align == 2 ? DWRITE_TEXT_ALIGNMENT_TRAILING
                                              : DWRITE_TEXT_ALIGNMENT_LEADING);
        format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        IDWriteInlineObject* dots = nullptr;
        dwrite->CreateEllipsisTrimmingSign(format, &dots);
        format->SetTrimming(&trim, dots);
        if (dots) dots->Release();
    }
    return format;
}

void Notch::Text(const wstring& text, D2D1_RECT_F r, float size, UINT32 color,
                 float a, int weight, int align, bool icon) {
    if (text.empty() || a <= 0.01f) return;
    IDWriteTextFormat* format = GetFormat(size, weight, align, icon);
    if (!format) return;
    brush->SetColor(D2D1::ColorF(color, a));
    rt->DrawText(text.c_str(), static_cast<UINT32>(text.size()), format, r,
                 brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
}

float Notch::TextWidth(const wstring& text, float size, int weight) {
    if (text.empty()) return 0;
    IDWriteTextFormat* format = GetFormat(size, weight, 0, false);
    if (!format) return 0;
    IDWriteTextLayout* layout = nullptr;
    float result = 0;
    if (SUCCEEDED(dwrite->CreateTextLayout(
            text.c_str(), static_cast<UINT32>(text.size()), format, 2000, 100,
            &layout))) {
        DWRITE_TEXT_METRICS metrics{};
        layout->GetMetrics(&metrics);
        result = metrics.width;
        layout->Release();
    }
    return result;
}

void Notch::Icon(wchar_t c, float cx, float cy, float size, UINT32 color,
                 float a) {
    Text(wstring(1, c), D2D1::RectF(cx - size, cy - size, cx + size, cy + size),
         size, color, a, 400, 1, true);
}

void Notch::Fill(D2D1_RECT_F r, float radius, UINT32 color, float a) {
    brush->SetColor(D2D1::ColorF(color, a));
    rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), brush);
}

void Notch::Stroke(D2D1_RECT_F r, float radius, UINT32 color, float a,
                   bool dash, float thickness) {
    brush->SetColor(D2D1::ColorF(color, a));
    rt->DrawRoundedRectangle(D2D1::RoundedRect(r, radius, radius), brush,
                             thickness, dash ? dashed : nullptr);
}

void Notch::Circle(float x, float y, float radius, UINT32 color, float a) {
    brush->SetColor(D2D1::ColorF(color, a));
    rt->FillEllipse(D2D1::Ellipse({x, y}, radius, radius), brush);
}

void Notch::Line(float x1, float y1, float x2, float y2, UINT32 color, float a,
                 float thickness) {
    brush->SetColor(D2D1::ColorF(color, a));
    rt->DrawLine({x1, y1}, {x2, y2}, brush, thickness, round);
}

void Notch::Ring(float cx, float cy, float radius, float part, UINT32 color,
                 float a, float thickness, UINT32 trackColor) {
    brush->SetColor(D2D1::ColorF(trackColor, a));
    rt->DrawEllipse(D2D1::Ellipse({cx, cy}, radius, radius), brush, thickness);
    part = std::clamp(part, 0.0f, 0.999f);
    if (part < 0.005f) return;
    ID2D1PathGeometry* path = nullptr;
    ID2D1GeometrySink* sink = nullptr;
    if (FAILED(d2d->CreatePathGeometry(&path))) return;
    path->Open(&sink);
    float angle = part * 6.2831853f;
    sink->BeginFigure({cx, cy - radius}, D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddArc(D2D1::ArcSegment(
        {cx + radius * std::sin(angle), cy - radius * std::cos(angle)},
        {radius, radius}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
        part > 0.5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    sink->Close();
    sink->Release();
    brush->SetColor(D2D1::ColorF(color, a * 0.25f));
    rt->DrawGeometry(path, brush, thickness * 2.2f, round);
    brush->SetColor(D2D1::ColorF(color, a));
    rt->DrawGeometry(path, brush, thickness, round);
    path->Release();
}

ID2D1Bitmap* Notch::BitmapFromBytes(const std::vector<BYTE>& bytes) {
    if (!wic || bytes.empty() || !rt) return nullptr;
    IStream* stream =
        SHCreateMemStream(bytes.data(), static_cast<UINT>(bytes.size()));
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICFormatConverter* conv = nullptr;
    ID2D1Bitmap* out = nullptr;
    if (stream &&
        SUCCEEDED(wic->CreateDecoderFromStream(
            stream, nullptr, WICDecodeMetadataCacheOnLoad, &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) &&
        SUCCEEDED(wic->CreateFormatConverter(&conv)) &&
        SUCCEEDED(conv->Initialize(frame, GUID_WICPixelFormat32bppPBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0,
                                   WICBitmapPaletteTypeCustom))) {
        rt->CreateBitmapFromWicBitmap(conv, nullptr, &out);
    }
    if (conv) conv->Release();
    if (frame) frame->Release();
    if (decoder) decoder->Release();
    if (stream) stream->Release();
    return out;
}

ID2D1Bitmap* Notch::LoadAlertIcon(const Notice& n) {
    wstring key = !n.appId.empty() ? n.appId : n.app;
    if (key.empty()) return nullptr;
    auto it = alertIcons.find(key);
    if (it != alertIcons.end()) return it->second;

    ID2D1Bitmap* bmp = nullptr;
    // 1. Real PNG logo from Windows UserNotificationListener
    if (n.iconBytes && !n.iconBytes->empty()) {
        bmp = BitmapFromBytes(*n.iconBytes);
    }
    // 2. Fallback: exact Windows app icon from shell:AppsFolder\<AUMID> or exe path!
    if (!bmp && !n.appId.empty() && wic && rt) {
        wstring parseName = n.appId;
        bool isPath = (parseName.find(L'\\') != wstring::npos &&
                       GetFileAttributesW(parseName.c_str()) !=
                           INVALID_FILE_ATTRIBUTES);
        if (isPath) {
            bmp = LoadShellIcon(parseName, false);
        } else {
            wstring shellPath = L"shell:AppsFolder\\" + parseName;
            IShellItemImageFactory* factory = nullptr;
            if (SUCCEEDED(SHCreateItemFromParsingName(
                    shellPath.c_str(), nullptr, IID_PPV_ARGS(&factory)))) {
                HBITMAP hbmp = nullptr;
                SIZE sz{48, 48};
                if (SUCCEEDED(factory->GetImage(
                        sz, SIIGBF_BIGGERSIZEOK | SIIGBF_ICONONLY, &hbmp)) &&
                    hbmp) {
                    IWICBitmap* wbmp = nullptr;
                    IWICFormatConverter* conv = nullptr;
                    if (SUCCEEDED(wic->CreateBitmapFromHBITMAP(
                            hbmp, nullptr, WICBitmapUseAlpha, &wbmp)) &&
                        SUCCEEDED(wic->CreateFormatConverter(&conv)) &&
                        SUCCEEDED(conv->Initialize(
                            wbmp, GUID_WICPixelFormat32bppPBGRA,
                            WICBitmapDitherTypeNone, nullptr, 0,
                            WICBitmapPaletteTypeCustom))) {
                        rt->CreateBitmapFromWicBitmap(conv, nullptr, &bmp);
                    }
                    if (conv) conv->Release();
                    if (wbmp) wbmp->Release();
                    DeleteObject(hbmp);
                }
                factory->Release();
            }
        }
    }
    alertIcons[key] = bmp;  // cache nullptr too so we don't retry every frame
    return bmp;
}

ID2D1Bitmap* Notch::LoadShellIcon(const wstring& path, bool small) {
    if (!wic || path.empty()) return nullptr;
    SHFILEINFOW info{};
    if (!SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                        SHGFI_ICON | (small ? SHGFI_SMALLICON : SHGFI_LARGEICON)))
        return nullptr;
    ID2D1Bitmap* out = nullptr;
    IWICBitmap* bitmap = nullptr;
    IWICFormatConverter* converter = nullptr;
    if (SUCCEEDED(wic->CreateBitmapFromHICON(info.hIcon, &bitmap)) &&
        SUCCEEDED(wic->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(bitmap, GUID_WICPixelFormat32bppPBGRA,
                                        WICBitmapDitherTypeNone, nullptr, 0,
                                        WICBitmapPaletteTypeCustom))) {
        rt->CreateBitmapFromWicBitmap(converter, nullptr, &out);
    }
    if (converter) converter->Release();
    if (bitmap) bitmap->Release();
    DestroyIcon(info.hIcon);
    return out;
}

// Animated Vector SVG-style Direct2D Icons!
void Notch::DrawAnimWifi(float cx, float cy, float sz, UINT32 color, float a,
                         bool active, bool alert) {
    float t = GetTickCount64() / 1000.0f;
    float s = sz / 16.0f;
    float wave = active ? std::fmod(t * 2.2f, 4.0f) : -1.0f;
    float dotA = active ? (wave > 0.0f ? 1.0f : 0.45f) : 0.35f;
    Circle(cx, cy + 5.0f * s, 1.8f * s, color, a * dotA);
    for (int i = 1; i <= 3; i++) {
        float r = (3.4f + i * 3.1f) * s;
        float arcA = active ? (0.35f + 0.65f * std::clamp(wave - i + 1.0f, 0.0f, 1.0f))
                            : 0.25f;
        ID2D1PathGeometry* path = nullptr;
        ID2D1GeometrySink* sink = nullptr;
        if (SUCCEEDED(d2d->CreatePathGeometry(&path))) {
            path->Open(&sink);
            float ang = 0.785398f;  // 45 deg
            sink->BeginFigure({cx - r * std::sin(ang), cy + 5.0f * s - r * std::cos(ang)},
                              D2D1_FIGURE_BEGIN_HOLLOW);
            sink->AddArc(D2D1::ArcSegment(
                {cx + r * std::sin(ang), cy + 5.0f * s - r * std::cos(ang)},
                {r, r}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                D2D1_ARC_SIZE_SMALL));
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
            sink->Close();
            sink->Release();
            brush->SetColor(D2D1::ColorF(color, a * arcA));
            rt->DrawGeometry(path, brush, 1.7f * s, round);
            path->Release();
        }
    }
    if (alert) Circle(cx + 6.5f * s, cy - 5.5f * s, 2.5f * s, kOrange, a);
}

void Notch::DrawAnimBluetooth(float cx, float cy, float sz, UINT32 color,
                              float a, bool connected) {
    float t = GetTickCount64() / 1000.0f;
    float s = sz / 16.0f;
    float glow = connected ? (0.65f + 0.35f * std::sin(t * 3.6f)) : 0.45f;
    float ox = 0.0f, oy = 0.0f;
    if (connected) {
        brush->SetColor(D2D1::ColorF(color, a * 0.25f * glow));
        rt->DrawEllipse(D2D1::Ellipse({cx, cy}, 8.5f * s, 8.5f * s), brush, 1.2f);
    }
    // Crisp Bluetooth rune drawn in vector lines
    Line(cx + ox, cy - 6.8f * s + oy, cx + ox, cy + 6.8f * s + oy, color,
         a * glow, 1.7f * s);
    Line(cx, cy - 6.8f * s, cx + 4.4f * s, cy - 3.2f * s, color, a * glow,
         1.7f * s);
    Line(cx + 4.4f * s, cy - 3.2f * s, cx - 4.0f * s, cy + 3.2f * s, color,
         a * glow, 1.7f * s);
    Line(cx, cy + 6.8f * s, cx + 4.4f * s, cy + 3.2f * s, color, a * glow,
         1.7f * s);
    Line(cx + 4.4f * s, cy + 3.2f * s, cx - 4.0f * s, cy - 3.2f * s, color,
         a * glow, 1.7f * s);
}

void Notch::DrawAnimBell(float cx, float cy, float sz, UINT32 color, float a,
                         bool ring) {
    float t = GetTickCount64() / 1000.0f;
    float s = sz / 16.0f;
    float swing = ring ? std::sin(t * 11.0f) * 14.0f : std::sin(t * 2.0f) * 2.0f;
    D2D1::Matrix3x2F oldTx;
    rt->GetTransform(&oldTx);
    rt->SetTransform(
        D2D1::Matrix3x2F::Rotation(swing, {cx, cy - 6.0f * s}) * oldTx);
    // Dome
    ID2D1PathGeometry* path = nullptr;
    ID2D1GeometrySink* sink = nullptr;
    if (SUCCEEDED(d2d->CreatePathGeometry(&path))) {
        path->Open(&sink);
        sink->BeginFigure({cx - 5.2f * s, cy + 3.2f * s},
                          D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddLine({cx - 4.0f * s, cy - 2.6f * s});
        sink->AddArc(D2D1::ArcSegment({cx + 4.0f * s, cy - 2.6f * s},
                                      {4.0f * s, 4.0f * s}, 0,
                                      D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                      D2D1_ARC_SIZE_SMALL));
        sink->AddLine({cx + 5.2f * s, cy + 3.2f * s});
        sink->AddLine({cx - 5.2f * s, cy + 3.2f * s});
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close();
        sink->Release();
        brush->SetColor(D2D1::ColorF(color, a));
        rt->DrawGeometry(path, brush, 1.6f * s, round);
        path->Release();
    }
    Circle(cx, cy + 5.4f * s, 1.5f * s, color, a);
    rt->SetTransform(oldTx);
}

void Notch::DrawAnimMic(float cx, float cy, float sz, UINT32 color, float a,
                        bool muted_) {
    float t = GetTickCount64() / 1000.0f;
    float s = sz / 16.0f;
    float pulse = muted_ ? 0.0f : (0.5f + 0.5f * std::sin(t * 4.5f));
    if (!muted_ && pulse > 0.1f) {
        brush->SetColor(D2D1::ColorF(color, a * 0.28f * pulse));
        rt->DrawEllipse(
            D2D1::Ellipse({cx, cy - 1.5f * s}, (5.5f + 2.5f * pulse) * s,
                          (6.5f + 2.5f * pulse) * s),
            brush, 1.2f);
    }
    Fill(D2D1::RectF(cx - 2.8f * s, cy - 6.8f * s, cx + 2.8f * s, cy + 1.2f * s),
         2.8f * s, color, a);
    Stroke(D2D1::RectF(cx - 5.2f * s, cy - 2.0f * s, cx + 5.2f * s, cy + 3.8f * s),
           5.0f * s, color, a, false, 1.5f * s);
    Line(cx, cy + 3.8f * s, cx, cy + 6.6f * s, color, a, 1.5f * s);
    Line(cx - 3.2f * s, cy + 6.6f * s, cx + 3.2f * s, cy + 6.6f * s, color, a,
         1.5f * s);
    if (muted_) {
        Line(cx - 6.5f * s, cy - 6.5f * s, cx + 6.5f * s, cy + 6.5f * s, kRed,
             a, 2.2f * s);
    }
}

void Notch::DrawAnimBolt(float cx, float cy, float sz, UINT32 color, float a,
                         bool charging) {
    float t = GetTickCount64() / 1000.0f;
    float s = sz / 16.0f;
    float glow = charging ? (0.70f + 0.30f * std::sin(t * 6.0f)) : 0.9f;
    ID2D1PathGeometry* path = nullptr;
    ID2D1GeometrySink* sink = nullptr;
    if (SUCCEEDED(d2d->CreatePathGeometry(&path))) {
        path->Open(&sink);
        sink->BeginFigure({cx + 1.4f * s, cy - 7.5f * s},
                          D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine({cx - 5.0f * s, cy + 1.0f * s});
        sink->AddLine({cx - 0.2f * s, cy + 1.0f * s});
        sink->AddLine({cx - 1.6f * s, cy + 7.5f * s});
        sink->AddLine({cx + 5.0f * s, cy - 1.0f * s});
        sink->AddLine({cx + 0.2f * s, cy - 1.0f * s});
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
        sink->Release();
        brush->SetColor(D2D1::ColorF(color, a * 0.26f * glow));
        rt->DrawGeometry(path, brush, 3.8f * s, round);
        brush->SetColor(D2D1::ColorF(color, a * glow));
        rt->FillGeometry(path, brush);
        path->Release();
    }
}

void Notch::DrawAnimGauge(float cx, float cy, float sz, UINT32 color, float a,
                          float pos) {
    float t = GetTickCount64() / 1000.0f;
    float s = sz / 16.0f;
    float r = 6.8f * s;
    ID2D1PathGeometry* path = nullptr;
    ID2D1GeometrySink* sink = nullptr;
    if (SUCCEEDED(d2d->CreatePathGeometry(&path))) {
        path->Open(&sink);
        sink->BeginFigure({cx - r, cy + 3.0f * s}, D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddArc(D2D1::ArcSegment({cx + r, cy + 3.0f * s}, {r, r}, 0,
                                      D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                      D2D1_ARC_SIZE_SMALL));
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close();
        sink->Release();
        brush->SetColor(D2D1::ColorF(color, a * 0.7f));
        rt->DrawGeometry(path, brush, 1.8f * s, round);
        path->Release();
    }
    float wobble = std::sin(t * 3.0f) * 0.08f;
    float ang = (std::clamp(pos + wobble, 0.0f, 1.0f) - 0.5f) * 2.4f;
    Line(cx, cy + 3.0f * s, cx + std::sin(ang) * 5.6f * s,
         cy + 3.0f * s - std::cos(ang) * 5.6f * s, kWhite, a, 1.7f * s);
    Circle(cx, cy + 3.0f * s, 1.6f * s, color, a);
}

void Notch::DrawAnimMouse(float cx, float cy, float sz, UINT32 color, float a) {
    float t = GetTickCount64() / 1000.0f;
    float s = sz / 16.0f;
    Stroke(D2D1::RectF(cx - 4.6f * s, cy - 6.8f * s, cx + 4.6f * s, cy + 6.8f * s),
           4.6f * s, color, a, false, 1.5f * s);
    float wy = cy - 3.0f * s + std::fmod(t * 2.5f, 1.0f) * 2.6f * s;
    Line(cx, wy, cx, wy + 2.0f * s, kWhite, a, 1.5f * s);
}

void Notch::DrawAnimPlayPause(float cx, float cy, float sz, UINT32 color,
                              float a, bool playing) {
    float s = sz / 18.0f;
    if (playing) {
        float t = GetTickCount64() / 1000.0f;
        float bob = 0.4f * std::sin(t * 4.5f);
        Fill(D2D1::RectF(cx - 5.2f * s, cy - (6.0f + bob) * s, cx - 1.6f * s,
                         cy + (6.0f + bob) * s),
             1.6f * s, color, a);
        Fill(D2D1::RectF(cx + 1.6f * s, cy - (6.0f - bob) * s, cx + 5.2f * s,
                         cy + (6.0f - bob) * s),
             1.6f * s, color, a);
    } else {
        ID2D1PathGeometry* tri = nullptr;
        ID2D1GeometrySink* sink = nullptr;
        if (SUCCEEDED(d2d->CreatePathGeometry(&tri))) {
            tri->Open(&sink);
            sink->BeginFigure({cx - 4.5f * s, cy - 6.5f * s},
                              D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine({cx + 6.5f * s, cy});
            sink->AddLine({cx - 4.5f * s, cy + 6.5f * s});
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
            sink->Release();
            brush->SetColor(D2D1::ColorF(color, a));
            rt->FillGeometry(tri, brush);
            tri->Release();
        }
    }
}

void Notch::LoadArt() {
    if (media.artSerial == artSerial) return;
    artSerial = media.artSerial;
    if (artBrush) {
        artBrush->Release();
        artBrush = nullptr;
    }
    if (art) {
        art->Release();
        art = nullptr;
    }
    accentTarget = kPurple;
    if (!media.art || media.art->empty() || !wic) return;
    IStream* stream = SHCreateMemStream(media.art->data(),
                                        static_cast<UINT>(media.art->size()));
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* converter = nullptr;
    const UINT side = 192;
    if (stream &&
        SUCCEEDED(wic->CreateDecoderFromStream(
            stream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) &&
        SUCCEEDED(wic->CreateBitmapScaler(&scaler)) &&
        SUCCEEDED(scaler->Initialize(frame, side, side,
                                     WICBitmapInterpolationModeFant)) &&
        SUCCEEDED(wic->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(
            scaler, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
            nullptr, 0, WICBitmapPaletteTypeCustom))) {
        if (SUCCEEDED(rt->CreateBitmapFromWicBitmap(converter, nullptr, &art))) {
            rt->CreateBitmapBrush(art, &artBrush);
        }
        std::vector<BYTE> pixels(side * side * 4);
        if (SUCCEEDED(converter->CopyPixels(
                nullptr, side * 4, static_cast<UINT>(pixels.size()),
                pixels.data()))) {
            double r = 0, g = 0, b = 0, total = 0;
            for (size_t i = 0; i < pixels.size(); i += 64) {
                int pb = pixels[i], pg = pixels[i + 1], pr = pixels[i + 2];
                int spread = std::max({pr, pg, pb}) - std::min({pr, pg, pb});
                double weight = spread * spread + 1;
                r += pr * weight;
                g += pg * weight;
                b += pb * weight;
                total += weight;
            }
            r /= total;
            g /= total;
            b /= total;
            double lift = 230 / std::max({r, g, b, 1.0});
            accentTarget = (static_cast<UINT32>(std::min(r * lift, 255.0)) << 16) |
                           (static_cast<UINT32>(std::min(g * lift, 255.0)) << 8) |
                           static_cast<UINT32>(std::min(b * lift, 255.0));
        }
    }
    for (IUnknown* object : {static_cast<IUnknown*>(converter),
                             static_cast<IUnknown*>(scaler),
                             static_cast<IUnknown*>(frame),
                             static_cast<IUnknown*>(decoder),
                             static_cast<IUnknown*>(stream)}) {
        if (object) object->Release();
    }
}

void Notch::Art(D2D1_RECT_F r, float radius, float a) {
    if (art && artBrush) {
        D2D1_SIZE_F size = art->GetSize();
        artBrush->SetTransform(
            D2D1::Matrix3x2F::Scale((r.right - r.left) / size.width,
                                    (r.bottom - r.top) / size.height) *
            D2D1::Matrix3x2F::Translation(r.left, r.top));
        artBrush->SetOpacity(a);
        rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), artBrush);
        return;
    }
    Fill(r, radius, kCard, a);
    Icon(kIconMusic, (r.left + r.right) / 2, (r.top + r.bottom) / 2,
         (r.bottom - r.top) * 0.5f, kGray, a);
}

void Notch::Bars(float x, float y, float a, UINT32 color) {
    static const int kSampleBands[4] = {1, 3, 6, 9};
    for (int i = 0; i < 4; i++) {
        float lvl = g_vizBands[kSampleBands[i]].load();
        float h = media.playing ? (3.0f + 13.0f * lvl) : 3.0f;
        Fill(D2D1::RectF(x + i * 5.0f, y - h / 2, x + i * 5.0f + 3, y + h / 2),
             1.5f, color, a);
    }
}

void Notch::PrivacyDots(float x, float y, float h, float a) {
    if (!g_set.privacyDots) return;
    double t = GetTickCount64() / 1000.0;
    float pulse = 0.7f + 0.3f * static_cast<float>(std::sin(t * 4.0));
    float dx = x;
    if (g_camActive) {
        Circle(dx, y + h / 2, 5.5f, kGreen, a * 0.28f * pulse);
        Circle(dx, y + h / 2, 3.2f, kGreen, a);
        dx -= 11;
    }
    if (g_micActive) {
        Circle(dx, y + h / 2, 5.5f, kOrange, a * 0.28f * pulse);
        Circle(dx, y + h / 2, 3.2f, kOrange, a);
        // Click orange dot directly to mute/unmute mic!
        hits.push_back({D2D1::RectF(dx - 8, y, dx + 8, y + h), kMic, 0});
    }
}

void Notch::UpdateBodyPath(D2D1_RECT_F b, float radius, float ear,
                           bool floating) {
    if (cachedBody && std::fabs(bodyL - b.left) < 0.05f &&
        std::fabs(bodyT - b.top) < 0.05f &&
        std::fabs(bodyR - b.right) < 0.05f &&
        std::fabs(bodyB - b.bottom) < 0.05f &&
        std::fabs(bodyRad - radius) < 0.05f &&
        std::fabs(bodyEar - ear) < 0.05f && bodyFloat == floating) {
        return;
    }
    if (cachedBody) cachedBody->Release();
    cachedBody = nullptr;
    bodyL = b.left;
    bodyT = b.top;
    bodyR = b.right;
    bodyB = b.bottom;
    bodyRad = radius;
    bodyEar = ear;
    bodyFloat = floating;

    ID2D1GeometrySink* sink = nullptr;
    d2d->CreatePathGeometry(&cachedBody);
    cachedBody->Open(&sink);
    auto arc = [&](float ax, float ay, float r, bool clockwise) {
        sink->AddArc(D2D1::ArcSegment(
            {ax, ay}, {r, r}, 0,
            clockwise ? D2D1_SWEEP_DIRECTION_CLOCKWISE
                      : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
            D2D1_ARC_SIZE_SMALL));
    };
    if (floating) {
        sink->BeginFigure({b.left + radius, b.top}, D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine({b.right - radius, b.top});
        arc(b.right, b.top + radius, radius, true);
        sink->AddLine({b.right, b.bottom - radius});
        arc(b.right - radius, b.bottom, radius, true);
        sink->AddLine({b.left + radius, b.bottom});
        arc(b.left, b.bottom - radius, radius, true);
        sink->AddLine({b.left, b.top + radius});
        arc(b.left + radius, b.top, radius, true);
    } else {
        sink->BeginFigure({b.left - ear, b.top}, D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine({b.right + ear, b.top});
        arc(b.right, b.top + ear, ear, false);
        sink->AddLine({b.right, b.bottom - radius});
        arc(b.right - radius, b.bottom, radius, true);
        sink->AddLine({b.left + radius, b.bottom});
        arc(b.left, b.bottom - radius, radius, true);
        sink->AddLine({b.left, b.top + ear});
        arc(b.left - ear, b.top, ear, false);
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
    sink->Release();
}

////////////////////////////////////////////////////////////////////////////////
// UI: popups (liquid charge with wattage, per-app volume mixer, drives, etc.)

void Notch::DrawPopup(float x, float y, float w, float h, float a,
                      const Palette& pal) {
    float t = (GetTickCount64() - popupStart) / 1000.0f;
    float headH = (current.kind == PopupKind::Volume && volumeExpanded) ? 64.0f
                                                                         : h;
    float cy = y + headH / 2, ix = x + 36;
    float value = std::clamp(level.x, 0.0f, 1.0f);
    const Popup& p = current;
    hits.push_back({D2D1::RectF(x, y, x + w, y + headH), kOpenPopup, 0});

    auto pulse = [&](UINT32 color) {
        for (int i = 0; i < 2; i++) {
            float phase = std::fmod(t * 1.15f + i * 0.5f, 1.0f);
            brush->SetColor(D2D1::ColorF(color, a * (1 - phase) * 0.55f));
            float r = 14 + 14 * phase;
            rt->DrawEllipse(D2D1::Ellipse({ix, cy}, r, r), brush, 1.5f);
        }
    };

    // Fast GPU path-geometry liquid wave for Charge / Unplug + Wattage readout
    if (p.kind == PopupKind::Charge || p.kind == PopupKind::Unplug) {
        float edge = x + 22 + (w - 22) * value;
        float calm = std::exp(-t * 0.7f);
        for (int layer = 0; layer < 2; layer++) {
            float amp = 3.0f + 8.5f * calm + layer * 2.0f;
            ID2D1PathGeometry* wave = nullptr;
            ID2D1GeometrySink* sink = nullptr;
            if (SUCCEEDED(d2d->CreatePathGeometry(&wave))) {
                wave->Open(&sink);
                sink->BeginFigure({x, y}, D2D1_FIGURE_BEGIN_FILLED);
                for (float row = 0; row <= h; row += 6.0f) {
                    float wx = edge - layer * 8.0f +
                               std::sin(row * 0.11f +
                                        t * (5.2f - layer * 1.5f) +
                                        layer * 2.1f) *
                                   amp;
                    sink->AddLine({std::max(x, wx), y + row});
                }
                sink->AddLine({x, y + h});
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();
                sink->Release();
                brush->SetColor(
                    D2D1::ColorF(p.color, a * (layer == 0 ? 0.28f : 0.16f)));
                rt->FillGeometry(wave, brush);
                wave->Release();
            }
        }
        int dir = p.kind == PopupKind::Charge ? 1 : -1;
        for (int i = 0; i < 8; i++) {
            float phase =
                std::fmod(t * (0.48f + i % 3 * 0.12f) + i * 0.137f, 1.0f);
            float bx = x + (dir > 0 ? phase : 1 - phase) *
                               std::max(edge - x - 10, 0.0f);
            float by = y + 10 + std::fmod(i * 21.0f, h - 20);
            Circle(bx, by, 1.6f + i % 3, p.color, a * 0.6f);
        }
        pulse(p.color);
        Circle(ix, cy, 17, p.color, a * 0.35f);
        Icon(p.icon, ix, cy, 18, kWhite, a);
        Text(p.title, D2D1::RectF(x + 66, y + 11, x + w - 108, y + 34), 14,
             kWhite, a, 700);
        Text(p.detail, D2D1::RectF(x + 66, y + 34, x + w - 108, y + 54), 12,
             0xD4D4DC, a);

        // Percentage + Live Wattage!
        Text(std::to_wstring(static_cast<int>(value * 100 + 0.5f)) + L"%",
             D2D1::RectF(x + w - 106, y + 9, x + w - 20, y + 38), 21, kWhite, a,
             700, 2);
        if (p.watts > 0.2f) {
            wstring wLabel = FormatWatts(p.watts);
            if (p.kind == PopupKind::Unplug) wLabel = L"-" + wLabel;
            Text(wLabel, D2D1::RectF(x + w - 106, y + 38, x + w - 20, y + 58),
                 11, p.color, a, 700, 2);
        }
        return;
    }

    // Volume (with hover-expanded Per-App Mixer!) & Brightness
    if (p.kind == PopupKind::Volume || p.kind == PopupKind::Brightness) {
        float left = x + 152, right = x + w - 64;
        float knob = left + (right - left) * value;
        Text(p.title, D2D1::RectF(x + 64, y, x + 146, y + headH), 14, pal.text,
             a, 600);
        Text(p.detail, D2D1::RectF(x + w - 58, y, x + w - 16, y + headH), 14,
             pal.text, a, 600, 2);
        Circle(ix, cy, 16 + 5 * value, p.color, a * 0.18f);
        if (p.kind == PopupKind::Brightness) {
            Circle(ix, cy, 5 + 2 * value, p.color, a);
            for (int i = 0; i < 8; i++) {
                float angle = i * 0.7853982f + value * 3.14f + t * 0.6f;
                float from = 10, to = 12 + 6 * value;
                Line(ix + std::cos(angle) * from, cy + std::sin(angle) * from,
                     ix + std::cos(angle) * to, cy + std::sin(angle) * to,
                     p.color, a, 2);
            }
            Fill(D2D1::RectF(left, cy - 4, right, cy + 4), 4, pal.line, a);
            Fill(D2D1::RectF(left, cy - 9, knob, cy + 9), 9, p.color, a * 0.12f);
            Fill(D2D1::RectF(left, cy - 4, std::max(knob, left + 8), cy + 4), 4,
                 p.color, a);
        } else {
            pulse(p.color);
            Icon(p.icon, ix, cy, 18, p.color, a);
            float px = left, py = cy;
            for (float sx = left; sx <= knob; sx += 4) {
                float part = (sx - left) / std::max(right - left, 1.0f);
                float envelope = std::fabs(std::sin(part * 14 - t * 3));
                float ny = cy + std::sin(sx * 0.35f - t * 14) *
                                    (2 + 9 * value) * envelope;
                Line(px, py, sx, ny, p.color, a, 1.8f);
                px = sx;
                py = ny;
            }
            for (float sx = knob + 8; sx <= right; sx += 6) {
                Line(sx, cy - 2, sx, cy + 2, pal.muted, a * 0.5f, 2);
            }
            hits.push_back(
                {D2D1::RectF(left - 6, cy - 14, right + 6, cy + 14),
                 kMasterSlider, -1});
        }
        Circle(knob, cy, 12, p.color, a * 0.3f);
        Circle(knob, cy, 6.5f, kWhite, a);

        if (p.kind == PopupKind::Volume && volumeExpanded) {
            Line(x + 20, y + 62, x + w - 20, y + 62, pal.line, a * 0.8f, 1);
            if (mixerApps.empty()) {
                Text(L"No active app audio streams",
                     D2D1::RectF(x + 20, y + 68, x + w - 20, y + h - 8), 11,
                     pal.muted, a, 400, 1);
            }
            for (size_t i = 0; i < mixerApps.size(); i++) {
                const auto& app = mixerApps[i];
                float ry = y + 70 + i * 34.0f;
                float rcy = ry + 14;
                Icon(app.muted ? kIconMute : kIconVolume, x + 28, rcy, 13,
                     app.muted ? kRed : pal.muted, a);
                hits.push_back({D2D1::RectF(x + 14, ry, x + 44, ry + 28),
                                kMixerMute, static_cast<int>(i)});
                Text(app.name, D2D1::RectF(x + 48, ry, x + 150, ry + 28), 12,
                     pal.text, a, 600);
                float sl = x + 158, sr = x + w - 62;
                float lv = app.muted ? 0.0f : app.level;
                Fill(D2D1::RectF(sl, rcy - 3, sr, rcy + 3), 3, pal.line, a);
                Fill(D2D1::RectF(sl, rcy - 3, sl + (sr - sl) * lv, rcy + 3), 3,
                     app.muted ? kGray : kCyan, a);
                Circle(sl + (sr - sl) * lv, rcy, 5.5f, kWhite, a);
                hits.push_back({D2D1::RectF(sl - 6, ry, sr + 6, ry + 28),
                                kMixerSlider, static_cast<int>(i)});
                Text(std::to_wstring(static_cast<int>(lv * 100 + 0.5f)) + L"%",
                     D2D1::RectF(x + w - 56, ry, x + w - 16, ry + 28), 11,
                     pal.muted, a, 600, 2);
            }
        }
        return;
    }

    // Drive plug-in / Download complete action pills
    if (p.kind == PopupKind::Drive || p.kind == PopupKind::Download) {
        if (p.on) pulse(p.color);
        Circle(ix, cy, 17, p.color, a * 0.22f);
        Icon(p.icon, ix, cy, 17, p.color, a);
        float btnRight = x + w - 16;
        if (!p.actionPath.empty()) {
            D2D1_RECT_F openBtn =
                D2D1::RectF(btnRight - 58, cy - 13, btnRight, cy + 13);
            Fill(openBtn, 9, pal.card, a);
            Stroke(openBtn, 9, pal.line, a);
            Text(L"Open", openBtn, 11, pal.text, a, 600, 1);
            hits.push_back({openBtn, kOpenFolder, 0});
            btnRight -= 64;
        }
        if (p.kind == PopupKind::Drive && p.driveLetter) {
            D2D1_RECT_F ejBtn =
                D2D1::RectF(btnRight - 56, cy - 13, btnRight, cy + 13);
            Fill(ejBtn, 9, pal.card, a);
            Stroke(ejBtn, 9, kOrange, a * 0.5f);
            Text(L"Eject", ejBtn, 11, kOrange, a, 600, 1);
            hits.push_back(
                {ejBtn, kEjectDrive, static_cast<int>(p.driveLetter)});
            btnRight -= 62;
        }
        Text(p.title, D2D1::RectF(x + 64, y + 10, btnRight - 6, y + 32), 13,
             pal.text, a, 700);
        Text(p.detail, D2D1::RectF(x + 64, y + 32, btnRight - 6, y + 50), 11,
             pal.muted, a);
        if (p.level >= 0) {
            Fill(D2D1::RectF(x + 64, y + 54, btnRight - 6, y + 60), 3, pal.line,
                 a);
            Fill(D2D1::RectF(x + 64, y + 54,
                             x + 64 + (btnRight - x - 70) * value, y + 60),
                 3, p.color, a);
        }
        return;
    }

    if (p.kind == PopupKind::Caps || p.kind == PopupKind::Language ||
        p.kind == PopupKind::Mic) {
        // Ultra-compact mini pill (matches resting notch height, zero clipping!)
        float bx = x + 21, by = y + h / 2;
        Fill(D2D1::RectF(bx - 11, by - 9, bx + 11, by + 9), 5.5f, p.color,
             a * (p.on ? 0.30f : 0.16f));
        if (!p.badge.empty()) {
            Text(p.badge, D2D1::RectF(bx - 11, by - 9, bx + 11, by + 9), 9.5f,
                 p.on ? kWhite : pal.muted, a, 700, 1);
        } else {
            Icon(p.icon, bx, by, 11, p.color, a);
        }
        wstring shortLabel = p.title;
        if (shortLabel == L"Caps Lock ON") shortLabel = L"Caps ON";
        else if (shortLabel == L"Caps Lock OFF") shortLabel = L"Caps OFF";
        else if (shortLabel == L"Num Lock ON") shortLabel = L"Num ON";
        else if (shortLabel == L"Num Lock OFF") shortLabel = L"Num OFF";
        else if (shortLabel == L"Scroll / Fn Lock ON") shortLabel = L"Fn ON";
        else if (shortLabel == L"Scroll / Fn Lock OFF") shortLabel = L"Fn OFF";
        else if (shortLabel == L"Microphone muted") shortLabel = L"Mic muted";
        else if (shortLabel == L"Microphone on") shortLabel = L"Mic ON";
        Text(shortLabel, D2D1::RectF(x + 38, y, x + w - 12, y + h), 11.5f,
             p.on || p.kind == PopupKind::Mic ? pal.text : pal.muted, a, 600,
             0);
        Circle(x + w - 16, by, 3.0f, p.on ? p.color : pal.line, a);
        return;
    }

    if (p.on) pulse(p.color);
    Circle(ix, cy, 16, p.color, a * 0.22f);
    if (!p.badge.empty()) {
        Text(p.badge, D2D1::RectF(ix - 16, cy - 12, ix + 16, cy + 12), 12,
             p.on ? kWhite : kGray, a, 700, 1);
    } else {
        float pop = std::min(1.0f, t * 6);
        Icon(p.icon, ix, cy, 12 + 6 * pop, p.color, a);
        if (!p.on && p.kind != PopupKind::Unplug) {
            Line(ix - 10, cy - 10, ix + 10, cy + 10, kRed, a * pop, 2.5f);
        }
    }

    if (p.kind == PopupKind::Notice) {
        Text(p.title, D2D1::RectF(x + 66, y + 12, x + w - 20, y + 34), 12,
             pal.muted, a, 600);
        Text(p.detail, D2D1::RectF(x + 66, y + 38, x + w - 20, y + 66), 14,
             pal.text, a, 600);
        return;
    }
    Text(p.title, D2D1::RectF(x + 66, y + 12, x + w - 68, y + 35), 14, pal.text,
         a, 600);
    Text(p.detail, D2D1::RectF(x + 66, y + 35, x + w - 68, y + 56), 12,
         p.on ? p.color : kRed, a);
    if (p.level >= 0) {
        Ring(x + w - 36, cy, 17, value, p.color, a, 3.5f, pal.line);
        Text(std::to_wstring(static_cast<int>(value * 100 + 0.5f)),
             D2D1::RectF(x + w - 54, cy - 10, x + w - 18, cy + 10), 11,
             pal.text, a, 700, 1);
    }
}

////////////////////////////////////////////////////////////////////////////////
// UI: collapsed notch pills

void Notch::DrawContent(float x, float y, float w, float h, float a,
                        const Palette& pal) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    ULONGLONG now = GetTickCount64();
    auto R = [&](float l, float t, float r, float b) {
        return D2D1::RectF(x + l, y + t, x + r, y + b);
    };
    bool dots = g_set.privacyDots && (g_camActive || g_micActive);
    float dotShift = dots ? 22.0f : 0.0f;

    if (shown == View::Popup) {
        DrawPopup(x, y, w, h, a, pal);
        return;
    }
    if (shown >= View::Home) {
        DrawPage(x, y, w, h, a, pal);
        return;
    }

    // Clicking anywhere on collapsed pill opens the full panel
    hits.push_back({D2D1::RectF(x, y, x + w, y + h), kOpenPopup, 0});

    if (shown == View::Ambient) {
        float dim = 0.62f;
        Text(FormatTime(st, g_set.clock24), R(16, 0, 96, h), 12, pal.text,
             a * dim, 600);
        if (!weather.empty()) {
            Text(weather, R(84, 0, w - 52, h), 11, pal.muted, a * dim, 400, 1);
        }
        float pulse = 0.55f + 0.45f * static_cast<float>(std::sin(now / 600.0));
        UINT32 col = power.ac ? kGreen : (power.percent <= 20 ? kRed : pal.muted);
        Circle(x + w - 20, y + h / 2, 3.8f, col, a * pulse * (power.ac ? 1.0f : 0.7f));
        if (power.hasBattery) {
            wstring bat = std::to_wstring(power.percent) + L"%";
            Text(bat, R(w - 64, 0, w - 28, h), 11, col, a * dim, 600, 2);
        }
    } else if (shown == View::Recording) {
        float pulse = 0.4f + 0.6f * static_cast<float>(std::sin(now / 260.0));
        Circle(x + 20, y + h / 2, 5.5f, kRed, a * (recPaused ? 0.4f : pulse));
        wstring label = recManual ? Clock(RecordElapsed(now) / 1000.0) : L"REC";
        if (!recManual) {
            std::lock_guard guard(g_lock);
            if (!g_recSource.empty()) label = g_recSource;
        }
        Text(recPaused ? L"PAUSED" : label, R(34, 0, w - 68, h), 12, kWhite, a,
             700);
        if (recManual) {
            Icon(recPaused ? kIconPlay : kIconPause, x + w - 48, y + h / 2, 13,
                 kWhite, a);
            hits.push_back({R(w - 60, 0, w - 34, h), kRecordPause, 0});
        }
        Icon(kIconStop, x + w - 22, y + h / 2, 12, kRed, a);
        hits.push_back({R(w - 34, 0, w - 6, h), kRecordStop, 0});
    } else if (shown == View::Download) {
        float frac = transfer.percent >= 0
                         ? transfer.percent
                         : std::fmod(now / 1200.0f, 1.0f);
        Ring(x + 22, y + h / 2, 9, frac, kCyan, a, 2.8f, pal.line);
        Text(transfer.name, R(40, 0, w - 82, h), 12, pal.text, a, 600);
        wstring rightText =
            transfer.percent >= 0
                ? (std::to_wstring(static_cast<int>(transfer.percent * 100)) +
                   L"%")
                : (transfer.speedBps > 1000
                       ? FormatBytes(static_cast<ULONGLONG>(transfer.speedBps)) +
                             L"/s"
                       : FormatBytes(transfer.done));
        Text(rightText, R(w - 82, 0, w - 14, h), 10, kCyan, a, 700, 2);
    } else if (shown == View::Idle) {
        UINT32 color = power.ac              ? kGreen
                       : power.percent <= 20 ? kRed
                                             : pal.text;
        Text(FormatTime(st, g_set.clock24), R(18, 0, w - 18 - dotShift, h), 13,
             pal.text, a, 600, power.hasBattery ? 0 : 1);
        if (power.hasBattery) {
            Text(std::to_wstring(power.percent) + L"%",
                 R(w - 80 - dotShift, 0, w - 36 - dotShift, h), 12, color, a,
                 600, 2);
            Icon(power.ac ? kIconBolt : kIconBattery,
                 x + w - 25 - dotShift, y + h / 2, 13, color, a);
        }
        PrivacyDots(x + w - 12, y, h, a);
    } else if (shown == View::Mini) {
        Art(R(12, 5, 36, 29), 7, a);
        Text(media.title, R(46, 0, w - 46 - dotShift, h), 12, pal.text, a, 600,
             1);
        Bars(x + w - 34 - dotShift, y + h / 2, a, pal.accent);
        PrivacyDots(x + w - 12, y, h, a);
    } else if (shown == View::Lyric) {
        Art(R(12, 7, 36, 31), 7, a);
        double position = Position();
        int line = CurrentLine(position);
        float t = line >= 0
                      ? static_cast<float>(std::clamp(
                            (position + 0.25 - media.lyrics[line].time) / 0.22,
                            0.0, 1.0))
                      : 1;
        float rise = 14 * std::pow(1 - t, 3.0f);
        wstring text = line >= 0 ? media.lyrics[line].text : L"";
        Text(text.empty() ? L"\u266A" : text,
             R(44, rise, w - 44 - dotShift, h + rise), 13, pal.text,
             a * (0.3f + 0.7f * t), 600, 1);
        Bars(x + w - 34 - dotShift, y + h / 2, a, pal.accent);
        PrivacyDots(x + w - 12, y, h, a);
    } else if (shown == View::Timer) {
        ULONGLONG left = TimerRemaining(now);
        Ring(x + 24, y + h / 2, 9, static_cast<float>(left) / timerTotal,
             timerBreak ? kGreen : kAmber, a, 3, pal.line);
        Text(timerBreak ? L"Break" : L"Focus", R(42, 0, 110, h), 12, pal.muted,
             a, 600);
        Text(Clock((left + 999) / 1000), R(100, 0, w - 18 - dotShift, h), 14,
             pal.text, a, 700, 2);
        PrivacyDots(x + w - 12, y, h, a);
    }
}

////////////////////////////////////////////////////////////////////////////////
// UI: open pages

void Notch::DrawPage(float x, float y, float w, float h, float a,
                     const Palette& pal) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    ULONGLONG now = GetTickCount64();
    float slideX = pageSlide.x;
    auto R = [&](float l, float t, float r, float b) {
        return D2D1::RectF(x + l, y + t, x + r, y + b);
    };
    auto SR = [&](float l, float t, float r, float b) {
        return D2D1::RectF(x + l + slideX, y + t, x + r + slideX, y + b);
    };
    auto hit = [&](D2D1_RECT_F r, int action, int index = 0) {
        hits.push_back({r, action, index});
    };
    auto card = [&](D2D1_RECT_F r) {
        Fill(r, 14, pal.card, a * pal.cardAlpha);
        Stroke(r, 14, pal.line, a);
    };

    // 6 clean tabs + gear icon
    const wchar_t* names[] = {L"Home",  L"Music",   L"Focus",
                              L"Shelf", L"Devices", L"Alerts"};
    float tabW = 73.0f;
    for (int i = 0; i < 6; i++) {
        View view = static_cast<View>(static_cast<int>(View::Home) + i);
        D2D1_RECT_F tab = R(16 + i * (tabW + 4), 10, 16 + i * (tabW + 4) + tabW,
                            34);
        if (view == shown) Fill(tab, 11, pal.line, a * 0.9f);
        Text(names[i], tab, 11.5f, view == shown ? pal.text : pal.muted, a, 600,
             1);
        if (view == View::Alerts && g_unreadAlerts > 0 && shown != View::Alerts) {
            Circle(tab.right - 7, tab.top + 7, 3.5f, kRed, a);
        }
        hit(tab, kTab, static_cast<int>(view));
        if (shown != View::Config) {
            Circle(x + w / 2 - 30 + i * 12.0f, y + h - 8, 2.2f,
                   view == shown ? pal.accent : pal.line, a);
        }
    }
    Icon(kIconGear, x + w - 26, y + 22, 15,
         shown == View::Config ? pal.accent : pal.muted, a);
    hit(R(w - 44, 6, w - 10, 38), kConfig);

    // Subtle divider under tabs
    Line(x + 16, y + 40, x + w - 16, y + 40, pal.line, a * 0.45f, 1);

    if (shown == View::Home) {
        Text(FormatTime(st, g_set.clock24), SR(20, 46, 250, 92), 34, pal.text,
             a, 700);
        wchar_t date[80] = L"";
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"ddd, d MMM", date,
                        80, nullptr);
        Text(date, SR(22, 92, 250, 112), 12.5f, pal.muted, a);
        if (!weather.empty()) {
            Text(weather, SR(22, 114, 250, 134), 12.5f, pal.text, a);
        }

        // Battery card with animated bolt + iridescent charging bar!
        card(SR(260, 48, w - 18, 108));
        UINT32 batCol = power.ac              ? 0x3FE0FF
                        : power.percent <= 20 ? kRed
                                              : pal.text;
        DrawAnimBolt(x + slideX + 284, y + 76, 18, batCol, a, power.ac);
        wstring batTop =
            power.hasBattery ? std::to_wstring(power.percent) + L"%" : L"AC";
        Text(batTop, SR(308, 53, w - 96, 75), 16, pal.text, a, 700);
        if (power.hasBattery) {
            wstring rightStat;
            if (power.watts > 0.2f) {
                rightStat = (power.estimatedWatts ? L"~" : L"") +
                            wstring(power.ac ? L"+" : L"-") +
                            FormatWatts(power.watts);
            } else if (power.volts > 1.0f) {
                wchar_t vb[24];
                swprintf_s(vb, L"%.1f V", power.volts);
                rightStat = vb;
            }
            if (!rightStat.empty()) {
                Text(rightStat, SR(w - 122, 54, w - 30, 74), 12,
                     power.ac ? kGreen : batCol, a, 700, 2);
            }
        }
        wstring batSub = power.ac ? (power.charging ? L"Charging" : L"Plugged in")
                                  : L"On battery";
        Text(batSub, SR(308, 73, w - 30, 90), 10.5f, pal.muted, a);
        D2D1_RECT_F barBg = SR(308, 94, w - 32, 101);
        D2D1_RECT_F barFg = SR(308, 94, 308 + (w - 340) * power.percent / 100.0f,
                               101);
        Fill(barBg, 3.5f, pal.line, a);
        Fill(barFg, 3.5f, batCol, a);

        // Power mode card with animated gauge needle!
        D2D1_RECT_F mode = SR(260, 114, w - 18, 168);
        card(mode);
        bool slow = power.mode == L"Economy";
        bool fast = !slow && power.mode != L"Balanced";
        DrawAnimGauge(x + slideX + 284, y + 141, 18,
                      slow ? kGreen : fast ? kOrange : 0x8B5CF6, a,
                      slow ? 0.15f : fast ? 0.88f : 0.50f);
        Text(power.mode, SR(308, 120, w - 28, 141), 13, pal.text, a, 700);
        Text(power.saver ? L"Energy saver on" : L"Power mode",
             SR(308, 140, w - 28, 159), 11, pal.muted, a);
        hit(mode, kPowerCard);

        // Read live Wi-Fi SSID & connected BT device name for labels
        wstring wifiName, btName;
        std::vector<WifiNet> wifiNets;
        {
            std::lock_guard guard(g_lock);
            wifiName = g_wifiSsid;
            wifiNets = g_wifiList;
            for (const auto& d : devices) {
                if (d.type == L"Bluetooth") {
                    btName = d.name;
                    break;
                }
            }
        }
        bool wifiNoNet = (g_wifiOn == 1 && !wifiName.empty() && !g_wifiInternet);
        wstring wifiLabel = g_wifiOn == 0    ? L"Off"
                            : wifiName.empty() ? L"Wi-Fi"
                            : wifiNoNet        ? (wifiName + L" !")
                                               : wifiName;
        wstring btLabel = g_btOn == 0     ? L"Off"
                          : !btName.empty() ? btName
                                            : L"Bluetooth";

        // 4 Animated Quick Toggles (Wi-Fi, Bluetooth, Alerts, Mic)
        struct Quick {
            wstring label;
            bool on;
            UINT32 onColor;
            int action;
        } quick[] = {
            {wifiLabel, g_wifiOn == 1, wifiNoNet ? kOrange : kBlue, kWifi},
            {btLabel, g_btOn == 1, kBlue, kBluetooth},
            {L"Alerts", g_unreadAlerts > 0, kPurple, kDnd},
            {micMuted ? L"Muted" : L"Mic", !micMuted, kGreen, kMic}};
        for (int i = 0; i < 4; i++) {
            float cx = x + slideX + w * (i * 2 + 1) / 8.0f;
            float cy = y + 194;
            if (quick[i].on) {
                Circle(cx, cy, 20, quick[i].onColor, a * 0.28f);
            }
            Circle(cx, cy, 17, quick[i].on ? quick[i].onColor : pal.card, a);
            if (!quick[i].on) {
                brush->SetColor(D2D1::ColorF(pal.line, a));
                rt->DrawEllipse(D2D1::Ellipse({cx, cy}, 17, 17), brush, 1);
            }
            if (i == 0)
                DrawAnimWifi(cx, cy, 16, kWhite, a, g_wifiOn == 1, wifiNoNet);
            else if (i == 1)
                DrawAnimBluetooth(cx, cy, 16, kWhite, a, !btName.empty());
            else if (i == 2)
                DrawAnimBell(cx, cy, 16, kWhite, a, g_unreadAlerts > 0);
            else
                DrawAnimMic(cx, cy, 16, kWhite, a, micMuted != FALSE);
            Text(quick[i].label,
                 D2D1::RectF(cx - 56, cy + 19, cx + 56, cy + 33), 9.5f,
                 (i == 0 && wifiNoNet)
                     ? kOrange
                     : (quick[i].on ? pal.text : pal.muted),
                 a, 600, 1);
            hit(D2D1::RectF(cx - 38, cy - 20, cx + 38, cy + 34),
                quick[i].action);
        }

        // Quick App, Folder & URL Dock (up to 5 circular pinned icons)
        Line(x + 20, y + 232, x + w - 20, y + 232, pal.line, a * 0.4f, 1);
        Text(L"DOCK", SR(22, 238, 70, 268), 9.5f, pal.muted, a, 700);
        for (size_t i = 0; i < dock.size(); i++) {
            DockItem& d = dock[i];
            if (!d.isUrl && !d.icon) d.icon = LoadShellIcon(d.path, false);
            ID2D1Bitmap* fav = nullptr;
            if (d.isUrl) {
                wstring domain = UrlDomain(d.path);
                auto fit = urlIcons.find(domain);
                if (fit != urlIcons.end()) {
                    fav = fit->second;
                } else {
                    std::shared_ptr<const std::vector<BYTE>> raw;
                    bool queueIt = false;
                    {
                        std::lock_guard guard(g_lock);
                        auto git = g_favicons.find(domain);
                        if (git != g_favicons.end()) {
                            raw = git->second;
                        } else if (!g_faviconTried.count(domain)) {
                            g_faviconTried.insert(domain);
                            g_faviconQueue.push_back(domain);
                            queueIt = true;
                        }
                    }
                    if (queueIt) SetEvent(g_lyricsEvent);
                    if (raw) {
                        fav = BitmapFromBytes(*raw);
                        urlIcons[domain] = fav;
                    }
                }
            }
            float cx = x + slideX + 86 + i * 52.0f, cy = y + 253;
            Circle(cx, cy, 16, d.isUrl ? (fav ? pal.card : d.color) : pal.card,
                   (d.isUrl && !fav) ? a * 0.26f : a);
            if (d.isUrl && fav) {
                rt->DrawBitmap(
                    fav, D2D1::RectF(cx - 10.5f, cy - 10.5f, cx + 10.5f, cy + 10.5f),
                    a);
            } else if (d.isUrl) {
                brush->SetColor(D2D1::ColorF(d.color, a * 0.7f));
                rt->DrawEllipse(D2D1::Ellipse({cx, cy}, 16, 16), brush, 1.2f);
                wstring initial = d.name.empty() ? L"U" : d.name.substr(0, 1);
                Text(initial, D2D1::RectF(cx - 14, cy - 12, cx + 14, cy + 12),
                     13, kWhite, a, 700, 1);
            } else if (d.icon) {
                rt->DrawBitmap(
                    d.icon,
                    D2D1::RectF(cx - 10, cy - 10, cx + 10, cy + 10), a);
            } else {
                Icon(kIconFolder, cx, cy, 13, pal.accent, a);
            }
            hit(D2D1::RectF(cx - 18, cy - 18, cx + 18, cy + 18), kDockLaunch,
                static_cast<int>(i));
        }
        if (dock.size() < 5) {
            float cx = x + slideX + 86 + dock.size() * 52.0f, cy = y + 253;
            Circle(cx, cy, 16, dockMenu ? pal.accent : pal.card,
                   dockMenu ? a * 0.35f : a * 0.7f);
            brush->SetColor(D2D1::ColorF(dockMenu ? pal.accent : pal.line, a));
            rt->DrawEllipse(D2D1::Ellipse({cx, cy}, 16, 16), brush, 1, dashed);
            Icon(dockMenu ? kIconClose : kIconAdd, cx, cy, 12,
                 dockMenu ? kWhite : pal.muted, a);
            hit(D2D1::RectF(cx - 18, cy - 18, cx + 18, cy + 18), kDockAdd, 0);
        }
        if (dockMenu) {
            D2D1_RECT_F appB = SR(w - 208, 240, w - 150, 266);
            D2D1_RECT_F fldB = SR(w - 144, 240, w - 82, 266);
            D2D1_RECT_F urlB = SR(w - 76, 240, w - 18, 266);
            Fill(appB, 8, pal.line, a);
            Fill(fldB, 8, pal.line, a);
            Fill(urlB, 8, pal.accent, a * 0.35f);
            Text(L"App", appB, 10.5f, pal.text, a, 600, 1);
            Text(L"Folder", fldB, 10.5f, pal.text, a, 600, 1);
            Text(L"URL", urlB, 10.5f, kWhite, a, 700, 1);
            hit(appB, kDockPickApp);
            hit(fldB, kDockPickFolder);
            hit(urlB, kDockPickUrl);
        } else {
            Text(L"R-click Wi-Fi / BT list  \u2022  R-click icon unpin",
                 SR(w - 230, 238, w - 18, 268), 9.5f, pal.muted, a * 0.72f, 400,
                 2);
        }

        // Right-click Wi-Fi or Bluetooth overlay panel inside Home!
        if (wifiPopup || btPopup) {
            D2D1_RECT_F ov = SR(18, 48, w - 18, 224);
            Fill(ov, 14, pal.bg, a * 0.96f);
            Stroke(ov, 14, pal.accent, a * 0.55f, false, 1.2f);
            Text(wifiPopup ? L"WI-FI NETWORKS" : L"BLUETOOTH DEVICES",
                 SR(32, 54, 240, 74), 10.5f, pal.accent, a, 700);
            D2D1_RECT_F openSet = SR(w - 134, 53, w - 50, 73);
            Fill(openSet, 8, pal.line, a);
            Text(L"Open Settings", openSet, 10, pal.text, a, 600, 1);
            hit(openSet, wifiPopup ? kWifiSettings : kBtSettings);
            Icon(kIconClose, x + slideX + w - 34, y + 63, 10, pal.muted, a);
            hit(SR(w - 48, 50, w - 20, 76), kPopupClose);

            if (wifiPopup) {
                if (wifiNets.empty()) {
                    Text(g_wifiOn == 0 ? L"Wi-Fi is turned off"
                                       : L"Scanning nearby networks...",
                         SR(32, 90, w - 32, 200), 12, pal.muted, a, 400, 1);
                } else {
                    for (size_t i = 0; i < wifiNets.size() && i < 5; i++) {
                        const auto& n = wifiNets[i];
                        float ry = 80 + i * 27.0f;
                        Fill(SR(28, ry, w - 28, ry + 23), 7,
                             n.connected ? pal.accent : pal.card,
                             n.connected ? a * 0.22f : a * 0.85f);
                        Icon(kIconWifi, x + slideX + 42, y + ry + 11.5f, 12,
                             n.connected ? (wifiNoNet ? kOrange : kGreen)
                                         : pal.muted,
                             a);
                        Text(n.ssid, SR(58, ry, w - 160, ry + 23), 11.5f,
                             pal.text, a, n.connected ? 700 : 500);
                        wstring stTxt =
                            n.connected ? (wifiNoNet ? L"No internet" : L"Connected")
                                        : (std::to_wstring(n.signal) + L"%");
                        Text(stTxt, SR(w - 156, ry, w - 38, ry + 23), 10,
                             n.connected ? (wifiNoNet ? kOrange : kGreen)
                                         : pal.muted,
                             a, 600, 2);
                    }
                }
            } else {
                int shownBt = 0;
                for (const auto& d : devices) {
                    if (d.type != L"Bluetooth" || shownBt >= 5) continue;
                    float ry = 80 + shownBt * 27.0f;
                    Fill(SR(28, ry, w - 28, ry + 23), 7, pal.card, a * 0.9f);
                    Icon(d.icon, x + slideX + 42, y + ry + 11.5f, 12, kCyan, a);
                    Text(d.name, SR(58, ry, w - 110, ry + 23), 11.5f, pal.text,
                         a, 600);
                    wstring bat = d.battery >= 0
                                      ? (std::to_wstring(d.battery) + L"%")
                                      : L"Connected";
                    Text(bat, SR(w - 110, ry, w - 38, ry + 23), 10, kGreen, a,
                         600, 2);
                    shownBt++;
                }
                if (shownBt == 0) {
                    Text(g_btOn == 0 ? L"Bluetooth is turned off"
                                     : L"No Bluetooth devices connected",
                         SR(32, 90, w - 32, 200), 12, pal.muted, a, 400, 1);
                }
            }
        }
    } else if (shown == View::Music) {
        if (!media.has) {
            Text(L"Nothing is playing", SR(0, 48, w, 150), 14, pal.muted, a,
                 400, 1);
        } else {
            // Side-by-side layout when lyrics are ON!
            float pW = lyricMode ? 276.0f : w;
            float artSz = lyricMode ? 64.0f : 86.0f;
            Art(SR(20, 52, 20 + artSz, 52 + artSz), 12, a);
            float tx = 20 + artSz + 14;
            Text(media.title, SR(tx, 52, pW - 44, 74), lyricMode ? 14.0f : 16.0f,
                 pal.text, a, 700);
            Text(media.artist, SR(tx, 74, pW - 44, 92), 11.5f, pal.muted, a);
            Bars(x + slideX + pW - 38, y + 63, a, pal.accent);

            float btnY = lyricMode ? 132.0f : 122.0f;
            float btnBase = lyricMode ? 70.0f : 206.0f;
            float btnGap = lyricMode ? 48.0f : 60.0f;
            const std::pair<wchar_t, int> buttons[] = {
                {kIconPrev, kPrev}, {0, kToggle}, {kIconNext, kNext}};
            for (int i = 0; i < 3; i++) {
                float cx = x + slideX + btnBase + i * btnGap, cy = y + btnY;
                if (i == 1) {
                    Circle(cx, cy, lyricMode ? 17.0f : 19.0f, pal.accent,
                           a * 0.22f);
                    DrawAnimPlayPause(cx, cy, lyricMode ? 15.0f : 18.0f,
                                      kWhite, a, media.playing);
                } else {
                    Icon(buttons[i].first, cx, cy, lyricMode ? 14.0f : 16.0f,
                         pal.text, a);
                }
                hit(D2D1::RectF(cx - 20, cy - 20, cx + 20, cy + 20),
                    buttons[i].second);
            }
            float lyrX = pW - 36.0f;
            Circle(x + slideX + lyrX, y + btnY, 15,
                   lyricMode ? pal.accent : pal.card,
                   lyricMode ? a * 0.4f : a);
            Icon(kIconLyrics, x + slideX + lyrX, y + btnY, 13, kWhite, a);
            hit(SR(lyrX - 18, btnY - 18, lyrX + 18, btnY + 18), kLyricToggle);

            double position = Position();
            float seekY = lyricMode ? 170.0f : 158.0f;
            float left = 54, right = pW - 54;
            float done =
                media.duration > 0
                    ? static_cast<float>(std::min(position / media.duration, 1.0))
                    : 0;
            Text(Clock(position), SR(14, seekY - 8, 48, seekY + 8), 10,
                 pal.muted, a, 400, 2);
            Text(Clock(media.duration), SR(pW - 48, seekY - 8, pW - 12, seekY + 8),
                 10, pal.muted, a);
            Fill(SR(left, seekY - 2.5f, right, seekY + 2.5f), 2.5f, pal.line, a);
            if (done > 0.005f) {
                Fill(SR(left, seekY - 2.5f, left + (right - left) * done,
                        seekY + 2.5f),
                     2.5f, pal.accent, a);
                Circle(x + slideX + left + (right - left) * done, y + seekY,
                       4.5f, kWhite, a);
            }
            if (media.canSeek && media.duration > 0) {
                seekRect = SR(left, seekY - 12, right, seekY + 12);
                hit(seekRect, kSeek);
            }

            if (lyricMode) {
                // Sleek vertical divider + side-by-side synced lyrics!
                Line(x + slideX + 278, y + 54, x + slideX + 278, y + h - 22,
                     pal.line, a * 0.55f, 1);
                D2D1_RECT_F lBox = SR(288, 52, w - 16, h - 20);
                if (media.lyrics.empty()) {
                    Text(g_set.lyrics ? L"No synced lyrics"
                                      : L"Lyrics off",
                         lBox, 12, pal.muted, a, 400, 1);
                } else {
                    int line = CurrentLine(position);
                    auto at = [&](int i) {
                        return i >= 0 &&
                                       i < static_cast<int>(media.lyrics.size())
                                   ? media.lyrics[i].text
                                   : wstring();
                    };
                    float t = line >= 0
                                  ? static_cast<float>(std::clamp(
                                        (position + 0.25 -
                                         media.lyrics[line].time) /
                                            0.25,
                                        0.0, 1.0))
                                  : 1;
                    float rise = 14 * std::pow(1 - t, 3.0f);
                    float cyL = (lBox.top + lBox.bottom) * 0.5f;
                    Text(at(line - 1),
                         D2D1::RectF(lBox.left, cyL - 44 + rise, lBox.right,
                                     cyL - 18 + rise),
                         11, pal.muted, a * 0.58f, 500, 1);
                    Text(line >= 0 ? at(line) : L"\u266A",
                         D2D1::RectF(lBox.left, cyL - 18 + rise, lBox.right,
                                     cyL + 18 + rise),
                         14, pal.text, a, 700, 1);
                    Text(at(line + 1),
                         D2D1::RectF(lBox.left, cyL + 18 + rise, lBox.right,
                                     cyL + 44 + rise),
                         11.5f, pal.muted, a * 0.80f, 600, 1);
                }
            }
        }
    } else if (shown == View::Focus) {
        card(SR(18, 50, 198, 266));
        Text(timerBreak ? L"BREAK" : L"FOCUS TIMER", SR(30, 56, 184, 74), 11,
             pal.muted, a, 700);
        ULONGLONG left = TimerRemaining(now);
        Ring(x + slideX + 108, y + 144, 54,
             static_cast<float>(left) / timerTotal,
             timerBreak ? kGreen : kAmber, a, 7, pal.line);
        Text(Clock((left + 999) / 1000), SR(58, 130, 158, 158), 22, pal.text, a,
             700, 1);
        const std::pair<wchar_t, int> buttons[] = {
            {0, kTimerLess},
            {timerRunning ? kIconPause : kIconPlay, kTimerPlay},
            {kIconReset, kTimerReset},
            {0, kTimerMore}};
        for (int i = 0; i < 4; i++) {
            float cx = x + slideX + 48 + i * 40.0f, cy = y + 234;
            Circle(cx, cy, 15, pal.line, a * 0.8f);
            if (buttons[i].first) {
                Icon(buttons[i].first, cx, cy, 13, pal.text, a);
            } else {
                Text(i == 0 ? L"-5" : L"+5",
                     D2D1::RectF(cx - 15, cy - 10, cx + 15, cy + 10), 11,
                     pal.text, a, 600, 1);
            }
            hit(D2D1::RectF(cx - 17, cy - 17, cx + 17, cy + 17),
                buttons[i].second);
        }

        card(SR(208, 50, w - 18, 210));
        Text(L"TO-DO", SR(222, 56, 304, 76), 11, pal.muted, a, 700);
        Icon(kIconAdd, x + slideX + w - 38, y + 66, 13, pal.text, a);
        hit(SR(w - 52, 54, w - 24, 80), kTaskAdd);
        if (tasks.empty()) {
            Text(L"Press + to add a task", SR(208, 96, w - 18, 178), 12,
                 pal.muted, a, 400, 1);
        }
        for (size_t i = 0; i < tasks.size() && i < 4; i++) {
            float top = 84 + i * 28.0f;
            float cx = x + slideX + 230, cy = y + top + 13;
            if (tasks[i].done) {
                Circle(cx, cy, 8, kGreen, a);
                Icon(kIconCheck, cx, cy, 9, 0x000000, a);
            } else {
                brush->SetColor(D2D1::ColorF(pal.muted, a));
                rt->DrawEllipse(D2D1::Ellipse({cx, cy}, 7.5f, 7.5f), brush,
                                1.5f);
            }
            Text(tasks[i].text, SR(246, top, w - 52, top + 26), 13,
                 tasks[i].done ? pal.muted : pal.text, a);
            Icon(kIconClose, x + slideX + w - 38, cy, 9, pal.muted, a);
            hit(SR(218, top, w - 52, top + 26), kTaskCheck, static_cast<int>(i));
            hit(SR(w - 50, top, w - 24, top + 26), kTaskDelete,
                static_cast<int>(i));
        }

        D2D1_RECT_F drink = SR(208, 220, 326, 266);
        card(drink);
        wchar_t text[32];
        swprintf_s(text, L"+ Water  %.2f L", water / 1000.0);
        Text(text, drink, 12, kCyan, a, 600, 1);
        hit(drink, kWater);
        D2D1_RECT_F ai = SR(334, 220, 398, 266);
        card(ai);
        Text(L"AI", ai, 13, pal.text, a, 700, 1);
        hit(ai, kAi);
        D2D1_RECT_F translate = SR(406, 220, w - 18, 266);
        card(translate);
        Text(L"Translate", translate, 13, pal.text, a, 700, 1);
        hit(translate, kTranslate);
    } else if (shown == View::Shelf) {
        D2D1_RECT_F zone = SR(18, 50, 314, 234);
        Fill(zone, 14, dragOver ? 0x17395C : 0x101820, a * 0.9f);
        Stroke(zone, 14, kBlue, a * (dragOver ? 1.0f : 0.55f), true);
        Text(L"FILE SHELF", SR(30, 56, 180, 72), 11, pal.muted, a, 700);
        if (!files.empty()) {
            D2D1_RECT_F clear = SR(254, 54, 306, 74);
            Text(L"Clear", clear, 11, pal.muted, a, 600, 1);
            hit(clear, kFilesClear);
        }
        if (files.empty()) {
            float bob = dragOver ? 5 * std::sin(now / 110.0f) : 0;
            Icon(kIconFile, x + slideX + 166, y + 132 + bob, 28,
                 dragOver ? kWhite : pal.muted, a);
            Text(dragOver ? L"Drop files here" : L"Drag files or images here",
                 SR(18, 162, 314, 192), 12.5f, dragOver ? kWhite : pal.muted, a,
                 600, 1);
        }
        for (size_t i = 0; i < files.size(); i++) {
            FileItem& f = files[i];
            float left = 26 + (i % 3) * 95.0f, top = 78 + (i / 3) * 74.0f;
            float t = std::min(1.0f, (now - f.added) / 300.0f);
            float k = 1 - std::pow(1 - t, 3.0f) + std::sin(t * 3.14159f) * 0.1f;
            float cx = x + slideX + left + 45, cy = y + top + 34;
            D2D1_RECT_F chip = D2D1::RectF(cx - 43 * k, cy - 33 * k,
                                           cx + 43 * k, cy + 33 * k);
            bool sel = (static_cast<int>(i) == selectedFile);
            Fill(chip, 10, sel ? 0x243B55 : 0x1F2A36, a * t);
            if (sel) Stroke(chip, 10, pal.accent, a * t, false, 1.5f);
            if (!f.icon) f.icon = LoadShellIcon(f.path, false);
            if (f.icon) {
                rt->DrawBitmap(f.icon,
                               D2D1::RectF(cx - 16 * k, cy - 26 * k,
                                           cx + 16 * k, cy + 6 * k),
                               a * t);
            } else {
                Icon(kIconFile, cx, cy - 10, 22, kBlue, a * t);
            }
            Text(f.name, D2D1::RectF(cx - 40, cy + 9, cx + 40, cy + 29), 9.5f,
                 kWhite, a * t, 400, 1);
            Icon(kIconClose, x + slideX + left + 79, y + top + 9, 8, pal.muted,
                 a * t);
            hit(SR(left, top, left + 90, top + 68), kFileOpen,
                static_cast<int>(i));
            hit(SR(left + 68, top, left + 90, top + 20), kFileRemove,
                static_cast<int>(i));
        }

        // One-click Image Converter bar!
        D2D1_RECT_F convCard = SR(18, 240, 314, 276);
        card(convCard);
        bool hasImg =
            selectedFile >= 0 && static_cast<size_t>(selectedFile) < files.size() &&
            IsImageFile(files[selectedFile].path);
        const std::pair<const wchar_t*, int> convs[] = {
            {L"JPG", kConvJpg},
            {L"PNG", kConvPng},
            {L"WebP", kConvWebp},
            {L"Shrink", kConvCompress},
            {L"\u2192 PDF", kConvPdf}};
        if (!hasImg) {
            Text(L"Drop or click an image to convert (JPG / PNG / WebP / PDF)",
                 convCard, 10, pal.muted, a * 0.85f, 400, 1);
        } else {
            for (int i = 0; i < 5; i++) {
                D2D1_RECT_F cb = SR(24 + i * 57.0f, 246, 77 + i * 57.0f, 270);
                Fill(cb, 8, pal.line, a * 0.95f);
                Text(convs[i].first, cb, 10.5f, pal.text, a, 600, 1);
                hit(cb, convs[i].second);
            }
        }

        card(SR(324, 50, w - 18, 144));
        Text(L"SYSTEM", SR(336, 54, 430, 72), 11, pal.muted, a, 700);
        const float values[] = {cpu, ram};
        for (int i = 0; i < 2; i++) {
            float cx = x + slideX + 372 + i * 92.0f, cy = y + 106;
            Ring(cx, cy, 27, values[i], i ? kBlue : kGreen, a, 5, pal.line);
            Text(i ? L"RAM" : L"CPU",
                 D2D1::RectF(cx - 25, cy - 16, cx + 25, cy), 9, pal.muted, a,
                 600, 1);
            Text(std::to_wstring(static_cast<int>(values[i] * 100 + 0.5f)) +
                     L"%",
                 D2D1::RectF(cx - 25, cy - 2, cx + 25, cy + 16), 12, pal.text, a,
                 700, 1);
        }
        card(SR(324, 152, w - 18, 276));
        Text(L"CLIPBOARD (click to copy)", SR(336, 156, w - 24, 174), 10,
             pal.muted, a, 700);
        if (clips.empty()) {
            Text(L"Copy some text", SR(324, 186, w - 18, 246), 12, pal.muted, a,
                 400, 1);
        }
        for (size_t i = 0; i < clips.size(); i++) {
            float top = 178 + i * 30.0f;
            D2D1_RECT_F row = SR(334, top, w - 28, top + 25);
            Fill(row, 8, pal.line, a * 0.7f);
            wstring one = clips[i].substr(0, 60);
            std::replace(one.begin(), one.end(), L'\n', L' ');
            std::replace(one.begin(), one.end(), L'\r', L' ');
            Text(one, SR(342, top, w - 34, top + 25), 11, pal.text, a);
            hit(row, kClipCopy, static_cast<int>(i));
        }
    } else if (shown == View::Devices) {
        float yTop = 50;
        if (!drives.empty()) {
            Text(L"REMOVABLE DRIVES", SR(22, yTop, 200, yTop + 16), 10,
                 pal.muted, a, 700);
            yTop += 18;
            for (size_t i = 0; i < drives.size() && i < 2; i++) {
                const auto& dr = drives[i];
                float used = dr.totalBytes > 0
                                 ? static_cast<float>(dr.totalBytes -
                                                      dr.freeBytes) /
                                       dr.totalBytes
                                 : 0;
                card(SR(18, yTop, w - 18, yTop + 44));
                Icon(kIconDrive, x + slideX + 40, y + yTop + 22, 18, kCyan, a);
                Text(dr.label + L" (" + dr.letter + L":)",
                     SR(62, yTop + 4, w - 144, yTop + 22), 12, pal.text, a,
                     700);
                Text(FormatBytes(dr.freeBytes) + L" free of " +
                         FormatBytes(dr.totalBytes),
                     SR(62, yTop + 22, w - 144, yTop + 37), 10, pal.muted, a);
                Fill(SR(w - 250, yTop + 36, w - 144, yTop + 40), 2, pal.line, a);
                Fill(SR(w - 250, yTop + 36, w - 250 + 106 * used, yTop + 40), 2,
                     used > 0.85f ? kRed : kCyan, a);
                D2D1_RECT_F ej = SR(w - 82, yTop + 9, w - 26, yTop + 35);
                Fill(ej, 8, pal.line, a);
                Text(L"Eject", ej, 11, kOrange, a, 600, 1);
                hit(ej, kEjectDrive, static_cast<int>(dr.letter));
                yTop += 50;
            }
        }
        Text(L"CONNECTED DEVICES", SR(22, yTop, 220, yTop + 16), 10, pal.muted,
             a, 700);
        yTop += 18;
        if (devices.empty()) {
            Text(L"No connected devices found", SR(0, yTop + 20, w, h - 20), 13,
                 pal.muted, a, 400, 1);
        }
        int maxDev = drives.empty() ? 8 : 6;
        for (size_t i = 0; i < devices.size() && static_cast<int>(i) < maxDev;
             i++) {
            const Device& d = devices[i];
            float left = 18 + (i % 2) * 252.0f, top = yTop + (i / 2) * 50.0f;
            card(SR(left, top, left + 244, top + 44));
            Circle(x + slideX + left + 24, y + top + 22, 14, kBlue, a * 0.22f);
            if (d.icon == kIconMouse)
                DrawAnimMouse(x + slideX + left + 24, y + top + 22, 15, kCyan, a);
            else if (d.type == L"Bluetooth")
                DrawAnimBluetooth(x + slideX + left + 24, y + top + 22, 15,
                                  0x3FE0FF, a, true);
            else
                Icon(d.icon, x + slideX + left + 24, y + top + 22, 15, kBlue, a);
            Text(d.name, SR(left + 46, top + 4, left + 236, top + 24), 12,
                 pal.text, a, 600);
            wstring detail = d.type;
            if (d.battery >= 0) {
                detail += L"  \u2022  " + std::to_wstring(d.battery) + L"%";
            }
            Text(detail, SR(left + 46, top + 23, left + 236, top + 40), 10,
                 pal.muted, a);
        }
    } else if (shown == View::Alerts) {
        D2D1_RECT_F sndBtn = SR(18, 48, 112, 71);
        Fill(sndBtn, 9, g_set.alertSound ? kGreen : pal.card,
             g_set.alertSound ? a * 0.25f : a);
        Stroke(sndBtn, 9, g_set.alertSound ? kGreen : pal.line, a);
        Text(g_set.alertSound ? L"Sound: ON" : L"Sound: OFF", sndBtn, 10.5f,
             g_set.alertSound ? kWhite : pal.muted, a, 600, 1);
        hit(sndBtn, kAlertSoundToggle);

        D2D1_RECT_F testBtn = SR(120, 48, 198, 71);
        Fill(testBtn, 9, pal.card, a);
        Stroke(testBtn, 9, pal.line, a);
        Text(L"Test alert", testBtn, 10.5f, pal.text, a, 600, 1);
        hit(testBtn, kAlertTest);

        if (!history.empty()) {
            D2D1_RECT_F clear = SR(w - 86, 48, w - 18, 71);
            Fill(clear, 9, pal.card, a);
            Stroke(clear, 9, pal.line, a);
            Text(L"Clear all", clear, 10.5f, pal.muted, a, 600, 1);
            hit(clear, kClear);
        }
        if (history.empty()) {
            Icon(kIconBell, x + slideX + w / 2, y + 148, 26, pal.muted, a * 0.6f);
            Text(g_set.notifications ? L"You're all caught up"
                                     : L"Notifications are off in Settings",
                 SR(0, 170, w, 200), 13.5f, pal.muted, a, 600, 1);
            return;
        }
        for (size_t i = 0; i < history.size() && i < 3; i++) {
            float top = 80 + i * 63.0f;
            const Notice& n = history[i];
            card(SR(18, top, w - 18, top + 57));
            ID2D1Bitmap* appIcon = LoadAlertIcon(n);
            if (appIcon) {
                rt->DrawBitmap(appIcon,
                               SR(28, top + 14.5f, 56, top + 42.5f), a);
            } else {
                UINT32 avCol = UrlAccent(n.app);
                Circle(x + slideX + 42, y + top + 28.5f, 15, avCol, a * 0.25f);
                wstring init = n.app.empty() ? L"N" : n.app.substr(0, 1);
                Text(init, SR(28, top + 14, 56, top + 43), 13, avCol, a, 700, 1);
            }

            Text(n.app, SR(66, top + 5, w - 126, top + 21), 11, pal.accent, a,
                 700);
            Text(n.time, SR(w - 130, top + 5, w - 50, top + 21), 10, pal.muted,
                 a, 400, 2);
            Icon(kIconClose, x + slideX + w - 34, y + top + 14, 9, pal.muted,
                 a);
            hit(SR(w - 48, top + 2, w - 20, top + 26), kAlertDelete,
                static_cast<int>(i));
            Text(g_set.hideText ? L"Text hidden" : n.title,
                 SR(66, top + 21, w - 30, top + 38), 12, pal.text, a, 600);
            Text(g_set.hideText ? L"" : n.body,
                 SR(66, top + 37, w - 30, top + 54), 10.5f, pal.muted, a);
        }
    } else if (shown == View::Config) {
        // 15-Theme Picker (clean 5 x 3 compact grid!)
        Text(L"THEME", SR(22, 46, 80, 62), 9.5f, pal.muted, a, 700);
        for (int i = 0; i < kThemeCount; i++) {
            int col = i % 5, rowIdx = i / 5;
            float px = 18 + col * 100.0f;
            float py = 62 + rowIdx * 26.0f;
            D2D1_RECT_F pill = SR(px, py, px + 95.0f, py + 22.0f);
            bool active = static_cast<int>(g_set.theme) == i;
            Fill(pill, 7, active ? pal.accent : pal.card,
                 active ? a * 0.34f : a);
            Stroke(pill, 7, active ? pal.accent : pal.line, a);
            Text(kThemeNames[i], pill, 10, active ? pal.text : pal.muted, a,
                 active ? 700 : 600, 1);
            hit(pill, kThemeCycle, i);
        }

        int count = static_cast<int>(std::size(kToggles));
        for (int i = 0; i < count; i++) {
            float left = 18 + (i % 3) * 168.0f, top = 148 + (i / 3) * 39.0f;
            D2D1_RECT_F row = SR(left, top, left + 160, top + 32);
            card(row);
            Text(kToggles[i].label, SR(left + 10, top, left + 114, top + 32),
                 11, pal.text, a);
            bool on = g_set.*kToggles[i].field;
            Fill(SR(left + 118, top + 7.5f, left + 150, top + 24.5f), 8.5f,
                 on ? kGreen : pal.line, a);
            Circle(x + slideX + left + (on ? 142 : 126), y + top + 16, 6.5f,
                   kWhite, a);
            hit(row, kSwitch, i);
        }

        // Live Notification & Popup Pill Size Slider (70% - 140%)!
        float sTop = 392.0f;
        card(SR(18, sTop, w - 18, sTop + 42));
        Text(L"POPUP SIZE", SR(30, sTop, 130, sTop + 42), 10.5f, pal.muted, a,
             700);
        float slL = x + slideX + 132, slR = x + slideX + w - 78;
        float slCy = y + sTop + 21;
        float slFrac = std::clamp((g_set.popupScale - 0.70f) / 0.70f, 0.0f, 1.0f);
        Fill(D2D1::RectF(slL, slCy - 3, slR, slCy + 3), 3, pal.line, a);
        Fill(D2D1::RectF(slL, slCy - 3, slL + (slR - slL) * slFrac, slCy + 3),
             3, pal.accent, a);
        Circle(slL + (slR - slL) * slFrac, slCy, 10, pal.accent, a * 0.28f);
        Circle(slL + (slR - slL) * slFrac, slCy, 6.2f, kWhite, a);
        hit(D2D1::RectF(slL - 8, y + sTop, slR + 8, y + sTop + 42),
            kPopupScaleSlider, 0);
        Text(std::to_wstring(static_cast<int>(g_set.popupScale * 100 + 0.5f)) +
                 L"%",
             SR(w - 72, sTop, w - 28, sTop + 42), 11.5f, pal.text, a, 700, 2);
    }
}

////////////////////////////////////////////////////////////////////////////////
// UI: frame render

void Notch::Render() {
    if (!CreateDevice()) return;
    RECT bounds{0, 0, pxW, pxH};
    rt->BindDC(memDc, &bounds);
    rt->SetDpi(96 * scale, 96 * scale);
    LoadArt();
    hits.clear();

    UINT32 liveAccent = CurrentAccent();
    Palette pal = GetPalette(g_set.theme, liveAccent);

    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0.0f));

    D2D1_RECT_F b = Body();
    float w = b.right - b.left, h = b.bottom - b.top;
    float open = std::clamp((h - 32) / 110.0f, 0.0f, 1.0f);
    float radius = std::min({17 + 11 * open, h / 2, w / 2});
    float ear = std::max(0.1f, std::min(10 + 8 * open, h - radius));
    UpdateBodyPath(b, radius, ear, g_set.floating);

    // Shadow
    float shadow = std::clamp(grow.x + hoverGlow.x * 0.25f, 0.0f, 1.0f);
    for (int i = 1; i <= 5 && shadow > 0.01f; i++) {
        brush->SetColor(D2D1::ColorF(0, 0.055f * shadow));
        rt->DrawGeometry(cachedBody, brush, i * 3.2f);
    }

    // Main body fill
    brush->SetColor(D2D1::ColorF(pal.bg, pal.bgAlpha));
    rt->FillGeometry(cachedBody, brush);

    // Clip content + theme sheen inside notch geometry
    if (clipLayer) {
        rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), cachedBody),
                      clipLayer);
    }

    // Cached theme-specific glow brush (zero per-frame allocation!)
    if (g_set.theme == Theme::Mica) {
        if (!cachedMica || cachedGlowTheme != g_set.theme ||
            std::fabs(cachedGlowH - h) > 2.0f) {
            if (cachedMica) cachedMica->Release();
            cachedMica = nullptr;
            ID2D1GradientStopCollection* stops = nullptr;
            D2D1_GRADIENT_STOP gs[2] = {
                {0.0f, D2D1::ColorF(0xFFFFFF, 0.09f)},
                {1.0f, D2D1::ColorF(0xFFFFFF, 0.0f)}};
            if (SUCCEEDED(rt->CreateGradientStopCollection(gs, 2, &stops))) {
                rt->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(
                        {0, 0}, {0, std::min(h, 90.0f)}),
                    stops, &cachedMica);
                stops->Release();
            }
            cachedGlowTheme = g_set.theme;
            cachedGlowH = h;
        }
        if (cachedMica) {
            cachedMica->SetStartPoint({b.left, b.top});
            cachedMica->SetEndPoint({b.left, b.top + std::min(h, 90.0f)});
            rt->FillRectangle(b, cachedMica);
        }
    } else if (g_set.theme == Theme::Liquid ||
               g_set.theme == Theme::Warm ||
               (g_set.theme == Theme::Dynamic && media.has)) {
        UINT32 glowCol = g_set.theme == Theme::Liquid  ? pal.highlight
                         : g_set.theme == Theme::Warm  ? 0xFF9F4A
                                                       : liveAccent;
        float glowAlpha = g_set.theme == Theme::Liquid  ? 0.16f
                          : g_set.theme == Theme::Warm  ? 0.14f
                                                        : 0.22f;
        bool needNew = !cachedGlow || cachedGlowTheme != g_set.theme ||
                       (g_set.theme == Theme::Dynamic &&
                        cachedGlowAccent != glowCol) ||
                       std::fabs(cachedGlowW - w) > 2.0f ||
                       std::fabs(cachedGlowH - h) > 2.0f;
        if (needNew) {
            if (cachedGlow) cachedGlow->Release();
            cachedGlow = nullptr;
            ID2D1GradientStopCollection* stops = nullptr;
            D2D1_GRADIENT_STOP gs[2] = {
                {0.0f, D2D1::ColorF(glowCol, glowAlpha)},
                {1.0f, D2D1::ColorF(glowCol, 0.0f)}};
            if (SUCCEEDED(rt->CreateGradientStopCollection(gs, 2, &stops))) {
                rt->CreateRadialGradientBrush(
                    D2D1::RadialGradientBrushProperties(
                        {b.left + w * 0.5f, b.top + h * 0.15f}, {0, 0},
                        w * 0.60f, std::max(h * 0.80f, 30.0f)),
                    stops, &cachedGlow);
                stops->Release();
            }
            cachedGlowTheme = g_set.theme;
            cachedGlowAccent = glowCol;
            cachedGlowW = w;
            cachedGlowH = h;
        }
        if (cachedGlow) {
            float drift = g_set.theme == Theme::Liquid
                              ? std::sin(GetTickCount64() / 1150.0f) * (w * 0.18f)
                              : 0.0f;
            cachedGlow->SetCenter(
                {b.left + w * 0.5f + drift, b.top + h * 0.12f});
            rt->FillRectangle(b, cachedGlow);
        }
        if (g_set.theme == Theme::Liquid) {
            Line(b.left + radius, b.top + 1.2f, b.right - radius, b.top + 1.2f,
                 0xE6F4FF, 0.34f, 1.5f);
        }
    } else if (g_set.theme == Theme::Nothing) {
        // Subtle dot-matrix glyph grid + signature Nothing red dot!
        brush->SetColor(D2D1::ColorF(0xFFFFFF, 0.055f));
        for (float dy = b.top + 8; dy < b.bottom - 4; dy += 8) {
            for (float dx = b.left + 8; dx < b.right - 4; dx += 8) {
                rt->FillRectangle(D2D1::RectF(dx, dy, dx + 1.5f, dy + 1.5f),
                                  brush);
            }
        }
        if (expanded) Circle(b.right - 14, b.top + 14, 3.0f, 0xFF2E2E, 0.9f);
    } else if (g_set.theme == Theme::WinMica) {
        Line(b.left + radius, b.top + 1.2f, b.right - radius, b.top + 1.2f,
             0xFFFFFF, 0.45f, 1.4f);
        brush->SetColor(D2D1::ColorF(0xDCEBFF, 0.08f));
        rt->FillRectangle(D2D1::RectF(b.left, b.top, b.right, b.top + h * 0.45f),
                          brush);
    } else if (g_set.theme == Theme::Titanium) {
        // Brushed horizontal aluminum hairlines + 4 corner industrial rivets!
        brush->SetColor(D2D1::ColorF(0xFFFFFF, 0.14f));
        for (float ry = b.top + 2; ry < b.bottom; ry += 4) {
            rt->DrawLine({b.left, ry}, {b.right, ry}, brush, 1.0f);
        }
        float rOff = expanded ? 12.0f : 11.0f;
        UINT32 rivet = 0x7A828A;
        Circle(b.left + rOff, b.top + rOff, 2.2f, rivet, 0.85f);
        Circle(b.right - rOff, b.top + rOff, 2.2f, rivet, 0.85f);
        if (expanded) {
            Circle(b.left + rOff, b.bottom - rOff, 2.2f, rivet, 0.85f);
            Circle(b.right - rOff, b.bottom - rOff, 2.2f, rivet, 0.85f);
        }
    } else if (g_set.theme == Theme::Sakura) {
        // Soft luminous pastel rose-lavender top highlight
        brush->SetColor(D2D1::ColorF(0xFFEAF3, 0.18f));
        rt->FillRectangle(D2D1::RectF(b.left, b.top, b.right, b.top + h * 0.4f),
                          brush);
        Line(b.left + radius, b.top + 1.2f, b.right - radius, b.top + 1.2f,
             0xFFFFFF, 0.55f, 1.5f);
    } else if (g_set.theme == Theme::Carbon) {
        // Diagonal carbon fiber weave + racing gold/red telemetry trim bar!
        brush->SetColor(D2D1::ColorF(0xFFFFFF, 0.045f));
        for (float dx = -h; dx < w + h; dx += 10) {
            rt->DrawLine({b.left + dx, b.bottom}, {b.left + dx + h, b.top},
                         brush, 1.0f);
        }
        Line(b.left + radius, b.bottom - 1.5f, b.left + w * 0.55f,
             b.bottom - 1.5f, 0xFFC828, 0.9f, 2.0f);
        Line(b.left + w * 0.58f, b.bottom - 1.5f, b.right - radius,
             b.bottom - 1.5f, 0xFF3B30, 0.9f, 2.0f);
    } else if (g_set.theme == Theme::EInk) {
        // Crisp double-line matte paper print border
        Stroke(D2D1::RectF(b.left + 3, b.top + 3, b.right - 3, b.bottom - 3),
               std::max(4.0f, radius - 3), 0x3A3832, 0.45f, false, 1.0f);
    } else if (g_set.theme == Theme::Matrix) {
        // Subtle CRT phosphor emerald scanlines
        brush->SetColor(D2D1::ColorF(0x3EFF7B, 0.055f));
        for (float sy = b.top + 2; sy < b.bottom; sy += 4) {
            rt->DrawLine({b.left, sy}, {b.right, sy}, brush, 1.0f);
        }
    } else if (g_set.theme == Theme::Royal) {
        // Luxury velvet inner champagne-gold pinstripe frame
        Stroke(D2D1::RectF(b.left + 4, b.top + 4, b.right - 4, b.bottom - 4),
               std::max(4.0f, radius - 4), 0xDFC178, 0.40f, false, 1.0f);
    } else if (g_set.theme == Theme::Origami) {
        // Layered low-poly folded geometric facets & sharp crease lines
        ID2D1PathGeometry* tri = nullptr;
        ID2D1GeometrySink* sink = nullptr;
        if (SUCCEEDED(d2d->CreatePathGeometry(&tri))) {
            tri->Open(&sink);
            sink->BeginFigure({b.left, b.top}, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine({b.left + w * 0.36f, b.top});
            sink->AddLine({b.left + w * 0.14f, b.bottom});
            sink->AddLine({b.left, b.bottom});
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
            sink->Release();
            brush->SetColor(D2D1::ColorF(0xFFFFFF, 0.05f));
            rt->FillGeometry(tri, brush);
            tri->Release();
        }
        if (SUCCEEDED(d2d->CreatePathGeometry(&tri))) {
            tri->Open(&sink);
            sink->BeginFigure({b.right - w * 0.32f, b.top},
                              D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine({b.right, b.top});
            sink->AddLine({b.right, b.bottom});
            sink->AddLine({b.right - w * 0.18f, b.bottom});
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
            sink->Release();
            brush->SetColor(D2D1::ColorF(0x000000, 0.16f));
            rt->FillGeometry(tri, brush);
            tri->Release();
        }
        Line(b.left + w * 0.36f, b.top, b.left + w * 0.14f, b.bottom, 0xC8D8E8,
             0.14f, 1.0f);
        Line(b.right - w * 0.32f, b.top, b.right - w * 0.18f, b.bottom,
             0xC8D8E8, 0.10f, 1.0f);
    } else if (g_set.theme == Theme::Ocean) {
        // Animated bioluminescent teal wave ribbon undulating along the bottom!
        float t = GetTickCount64() / 1000.0f;
        for (int layer = 0; layer < 2; layer++) {
            ID2D1PathGeometry* wave = nullptr;
            ID2D1GeometrySink* sink = nullptr;
            if (SUCCEEDED(d2d->CreatePathGeometry(&wave))) {
                sink = nullptr;
                wave->Open(&sink);
                float baseY = b.bottom - (layer == 0 ? 11.0f : 6.0f);
                sink->BeginFigure({b.left, b.bottom}, D2D1_FIGURE_BEGIN_FILLED);
                for (float wx = 0; wx <= w; wx += 14.0f) {
                    float wy = baseY +
                               std::sin(wx * 0.032f + t * (1.8f + layer * 0.9f) +
                                        layer * 2.0f) *
                                   (expanded ? 7.0f : 3.5f);
                    sink->AddLine({b.left + wx, wy});
                }
                sink->AddLine({b.right, b.bottom});
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();
                sink->Release();
                brush->SetColor(
                    D2D1::ColorF(layer == 0 ? 0x38F2D6 : 0x0AA8B8,
                                 layer == 0 ? 0.16f : 0.20f));
                rt->FillGeometry(wave, brush);
                wave->Release();
            }
        }
    }

    // Subtle hover highlight on collapsed pill so user knows it's clickable
    if (!expanded && hoverGlow.x > 0.02f) {
        brush->SetColor(D2D1::ColorF(pal.rim, 0.08f * hoverGlow.x));
        rt->FillRectangle(b, brush);
    }

    D2D1_SIZE_F size = SizeOf(shown);
    float a = std::clamp(fade.x, 0.0f, 1.0f);
    float zoom = 0.95f + 0.05f * a;
    rt->SetTransform(D2D1::Matrix3x2F::Scale(
        zoom, zoom, D2D1::Point2F(kCanvasW / 2, b.top + h / 2)));
    float contentW = shown == View::Lyric ? w : size.width;
    DrawContent((kCanvasW - contentW) / 2, b.top, contentW, size.height, a, pal);
    rt->SetTransform(D2D1::Matrix3x2F::Identity());

    if (clipLayer) rt->PopLayer();

    // Rim outline
    float rimAlpha =
        (g_set.floating || expanded || g_set.theme != Theme::Default)
            ? pal.rimAlpha
            : (0.14f * hoverGlow.x);
    if (rimAlpha > 0.01f) {
        brush->SetColor(D2D1::ColorF(pal.rim, rimAlpha));
        rt->DrawGeometry(cachedBody, brush, 1.0f);
    }

    if (rt->EndDraw() == D2DERR_RECREATE_TARGET) {
        DropDevice();
        g_dirty = true;
        return;
    }
    POINT source{0, 0}, position{winX, winY};
    SIZE windowSize{pxW, pxH};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, nullptr, &position, &windowSize, memDc, &source, 0,
                        &blend, ULW_ALPHA);
}

void Notch::Run() {
    LARGE_INTEGER frequency, previous, counter;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&previous);
    bool animating = true;

    while (!Stopping(0)) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (input && msg.hwnd == edit && msg.message == WM_KEYDOWN &&
                (msg.wParam == VK_RETURN || msg.wParam == VK_ESCAPE)) {
                FinishInput(msg.wParam == VK_RETURN);
                continue;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_reload.exchange(false)) {
            bool wasIdle = !timerRunning && timerLeft == timerTotal;
            LoadSettings();
            ApplyThemeSprings();
            if (wasIdle) TimerSet(timerBreak);
            Place();
            g_dirty = true;
        }

        QueryPerformanceCounter(&counter);
        float dt = std::min(
            0.05f, static_cast<float>(counter.QuadPart - previous.QuadPart) /
                       frequency.QuadPart);
        previous = counter;
        if (!animating) dt = 1.0f / 120.0f;

        // Smooth dynamic album accent color interpolation
        float tr = static_cast<float>((accentTarget >> 16) & 255);
        float tg = static_cast<float>((accentTarget >> 8) & 255);
        float tb = static_cast<float>(accentTarget & 255);
        float lerpAmt = std::min(1.0f, dt * 6.0f);
        bool colorMoving = std::fabs(accR - tr) + std::fabs(accG - tg) +
                               std::fabs(accB - tb) >
                           1.5f;
        if (colorMoving) {
            accR += (tr - accR) * lerpAmt;
            accG += (tg - accG) * lerpAmt;
            accB += (tb - accB) * lerpAmt;
        }

        SYSTEMTIME st;
        GetLocalTime(&st);
        if (st.wMinute != lastMinute) {
            lastMinute = st.wMinute;
            int today = st.wYear * 10000 + st.wMonth * 100 + st.wDay;
            if (today != waterDay) {
                waterDay = today;
                water = 0;
                Wh_SetIntValue(L"water", 0);
                Wh_SetIntValue(L"waterDay", today);
            }
            g_dirty = true;
        }

        ULONGLONG now = GetTickCount64();
        Poll(now);
        Hover(now);
        Decide(now);

        if (fullscreen == visible) {
            visible = !fullscreen;
            ShowWindow(hwnd, visible ? SW_SHOWNOACTIVATE : SW_HIDE);
            g_dirty = true;
        }

        Spring* springs[] = {&width, &height, &fade,      &grow,
                             &hide,  &level,  &pageSlide, &hoverGlow};
        animating = shown != wanted || colorMoving;
        for (Spring* s : springs) {
            s->Step(dt);
            animating = animating || !s->Resting();
        }
        bool dropping =
            shown == View::Shelf &&
            (dragOver || (!files.empty() && now - files[0].added < 380));
        bool liquidThemeAnim =
            (g_set.theme == Theme::Liquid || g_set.theme == Theme::Ocean) &&
            !hidden;
        bool recAnim = shown == View::Recording && !hidden;
        bool dlAnim = shown == View::Download && !hidden;
        bool ambAnim = shown == View::Ambient && !hidden;
        bool playingView = shown == View::Mini || shown == View::Lyric ||
                           shown == View::Music || shown == View::Home;
        bool wantViz = media.has && media.playing && playingView && !hidden &&
                       visible;
        if (wantViz != g_vizWant.load()) {
            g_vizWant = wantViz;
            if (wantViz) SetEvent(g_vizEvent);
        }
        animating = animating || shown == View::Popup || dropping || recAnim ||
                    dlAnim;
        if (media.has && media.playing && playingView) {
            int line = CurrentLine(Position());
            if (line != lyricLine) {
                lyricLine = line;
                g_dirty = true;
            }
            if (shown == View::Lyric && !media.lyrics.empty() && line >= 0 &&
                Position() - media.lyrics[line].time < 0.4) {
                animating = true;
            }
        }
        bool ticking =
            ((media.has && media.playing && playingView) || liquidThemeAnim ||
             ambAnim) &&
            !hidden && now - lastDraw >= 33;

        if (visible && (animating || ticking || g_dirty.exchange(false))) {
            Render();
            lastDraw = now;
        }

        if (animating && visible) {
            if (FAILED(DwmFlush())) Sleep(8);
        } else {
            HANDLE handles[] = {g_stop, g_wake};
            DWORD waitMs = visible ? (ticking ? 24 : 60) : 200;
            MsgWaitForMultipleObjects(2, handles, FALSE, waitMs, QS_ALLINPUT);
        }
    }
}

static DWORD WINAPI UiThread(LPVOID) {
    using SetAwareness_t = HANDLE(WINAPI*)(HANDLE);
    if (auto fn = reinterpret_cast<SetAwareness_t>(GetProcAddress(
            GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"))) {
        fn(reinterpret_cast<HANDLE>(-4));
    }
    HRESULT ole = OleInitialize(nullptr);

    HINSTANCE instance = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&WndProc), &instance);
    {
        Notch notch;
        g_notch = &notch;
        if (notch.Create(instance)) {
            notch.Run();
        } else {
            Wh_Log(L"Could not create the notch window");
        }
        notch.Destroy();
        g_notch = nullptr;
    }
    if (SUCCEEDED(ole)) OleUninitialize();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Mod callbacks

BOOL WhTool_ModInit() {
    LoadSettings();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_mediaEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_lyricsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_deviceEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_vizEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    LPTHREAD_START_ROUTINE routines[] = {
        UiThread,     MediaThread,  LyricsThread, NotificationThread,
        DeviceThread, DownloadThread, VisualizerThread};
    for (int i = 0; i < 7; i++) {
        g_threads[i] =
            CreateThread(nullptr, 0, routines[i], nullptr, 0, nullptr);
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    for (const Toggle& t : kToggles) {
        Wh_SetIntValue(OverrideName(t).c_str(), -1);
    }
    Wh_SetIntValue(L"ui_theme", -1);
    Wh_SetIntValue(L"ui_popupScale", -1);
    g_reload = true;
    Wake();
}

void WhTool_ModUninit() {
    SetEvent(g_stop);
    for (HANDLE thread : g_threads) {
        if (thread) {
            WaitForSingleObject(thread, 3000);
            CloseHandle(thread);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation: runs in its own windhawk.exe process.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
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

    if (isExcluded) return FALSE;

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }
        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }
        if (!WhTool_ModInit()) ExitProcess(1);
        auto* dos =
            reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
        auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(
            reinterpret_cast<BYTE*>(dos) + dos->e_lfanew);
        void* entryPoint = reinterpret_cast<BYTE*>(dos) +
                           nt->OptionalHeader.AddressOfEntryPoint;
        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) return FALSE;

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) return;
    WCHAR path[MAX_PATH];
    switch (GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
        case 0:
        case ARRAYSIZE(path):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }
    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") /
                       sizeof(WCHAR)) -
                      1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", path, WH_MOD_ID);

    HMODULE kernel = GetModuleHandleW(L"kernelbase.dll");
    if (!kernel) kernel = GetModuleHandleW(L"kernel32.dll");
    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION,
        PHANDLE);
    auto createProcess = reinterpret_cast<CreateProcessInternalW_t>(
        GetProcAddress(kernel, "CreateProcessInternalW"));
    if (!createProcess) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi;
    if (!createProcess(nullptr, path, commandLine, nullptr, nullptr, FALSE,
                       NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi,
                       nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) return;
    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) return;
    WhTool_ModUninit();
    ExitProcess(0);
}
