// ==WindhawkMod==
// @id              lock-screen-video-player
// @name            Lock Screen Video Player
// @description     Hardware-accelerated 60 FPS video wallpaper player, HTC Sense Flip Clock, 3D Weather HUD — compatible with Lock Screen Clock Styler
// @version         1.0.0
// @author          C0dmax
// @github          https://github.com/C0dmax
// @donateUrl       https://c0dmax.github.io/lock-screen-video-player/
// @include         LockApp.exe
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshlwapi -lshcore -lwinhttp -liphlpapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Lock Screen Video Player

> **Full Compatibility with [Lock Screen Clock Styler](https://windhawk.net/mods/lock-screen-clock-styler):** The video layer renders strictly underneath `LockApp.exe`'s XAML clock & widget layer, automatically hiding our built-in Flip Clock when `Lock Screen Clock Styler` is active so you can enjoy 60 FPS video + Weather HUD alongside your custom clocks with zero overlap.

All-in-one **Windows 11 Lock Screen Video Player** with an integrated **HTC Sense / Frutiger Aero** thick-glass Flip Clock, interactive media controls, and 3D Weather & System Telemetry HUD — completely standalone with zero external scripts.

![Lock Screen Video Player Preview](https://raw.githubusercontent.com/C0dmax/lock-screen-video-player/main/preview_1.webp)

![Minimal Player Bar Mode](https://raw.githubusercontent.com/C0dmax/lock-screen-video-player/main/preview_2.webp)

## Features
- **60 FPS Hardware-Accelerated Video Wallpaper:** plays `.mp4`, `.webm`, and `.mkv` videos with audio inside `LockApp.exe`, automatically pausing on unlock (0% desktop GPU/CPU) and remembering playback position per video across locks, playlists, and reboots.
- **Folder Playlist Mode:** leave **Video filename** empty to auto-play all videos in `LocalState` (or auto-advance to the next video when the current one ends).
- **3 HUD Display Modes (`hudMode`):**
  - **Full HUD:** volumetric **HTC Sense / Frutiger Aero** Flip Clock + 3D Weather & Telemetry HUD.
  - **Minimal Player Bar:** compact bottom capsule (`Prev / Play / Next`, seek bar, timer, mute & volume) that auto-dims after 3s of mouse inactivity and wakes on movement.
  - **Clean Ambient:** pure full-screen video wallpaper with all UI hidden and audio muted.
- **HTC Sense Flip Clock & Media Controls:** animated flip-digit tiles, native locale date, keyboard layout & `CAPS` lock indicators, clickable seek bar, volume slider, and media buttons directly on the lock screen.
- **3D Weather & Live Glass Effects:** when **Full HUD** and **Show HTC Weather & Telemetry HUD** are enabled, auto-downloads 3D HTC Sense weather icons (`raw.githubusercontent.com/iamBiB/lovelace-htc-flipclock-weather`), fetches live weather & 4-hour forecast via Open-Meteo (on startup, on settings change, and every 15 minutes while the lock screen is visible; if **Weather location** is empty, resolves approximate coordinates via `http://ip-api.com/json/?fields=lat,lon,city` over plain HTTP), adapts day/night glass tint, and animates raindrops, lightning, snow, wind, and stars on the glass (left-click the weather icon to replay the current weather effect, or right-click to preview all 10 weather scenes with an 8s auto-revert). In **Minimal Player Bar** or **Clean Ambient** modes (or when Weather HUD is disabled), zero network or GPU telemetry requests are made.
- **PC Telemetry & Flexible Layout:** live GPU load/temp, RAM usage, battery status, and network pills. Independently toggle Video, Clock, or Weather HUD, swap Left/Right corners, or move widgets to the Top.
- **Diagnostic Logging:** optional rolling log (disabled by default, max 2 MB) saved inside the mod storage folder (`Logs\lsvp_debug.log`) for easy bug reporting.

## Why a Unified Mod?
While separate mods exist for lock screen video wallpapers or clock styles alone, **Lock Screen Video Player** is built as a single integrated media-HUD experience inside `LockApp.exe`: the video player, interactive on-screen seek/playlist controls, per-video resume, HTC Sense Flip Clock, 3D Weather with live glass animations, and system telemetry share one unified visual language, adaptive day/night glass tint, and `Full HUD / Minimal Player Bar / Clean Ambient` mode switcher.

## Compatibility
- **[Lock Screen Clock Styler](https://windhawk.net/mods/lock-screen-clock-styler):** Our video layer (`ZIndex = 0`) sits strictly below `WindhawkMacosGlassClockContainer` (`ZIndex = 15`) and all `LockApp.exe` XAML widgets. By default (`Lock Screen Clock Styler compatibility = Auto`), our built-in HTC Flip Clock hides automatically whenever `Lock Screen Clock Styler` is active — or you can set it to **Always** (background-only / Styler mode) or **Off** in mod settings.

## Setup
1. Open Explorer or `Win + R` and navigate to:
   `%LocalAppData%\Packages\Microsoft.LockApp_cw5n1h2txyewy\LocalState`
2. **Copy** (`Ctrl+C` -> `Ctrl+V`, do **not** Cut/Move) your `.mp4`, `.webm`, or `.mkv` video files into that folder.
3. Leave **Video filename or full path** empty to auto-play all videos in `LocalState`, or enter a specific filename (e.g. `wallpaper.mp4`).
4. Press `Win + L` to lock your screen and enjoy!
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- videoPath: ""
  $name: Video filename or full path
  $description: Copy (Ctrl+C -> Ctrl+V, do not Cut/Move) your .mp4/.webm/.mkv files into %LocalAppData%\Packages\Microsoft.LockApp_cw5n1h2txyewy\LocalState and enter the filename (e.g. wallpaper.mp4), or leave empty to auto-play all videos in that folder.
- mute: true
  $name: Mute audio
  $description: Mute lock screen video audio.
- volume: 70
  $name: Volume (0-100)
  $description: Audio volume percentage when Mute audio is disabled.
- playbackRate: 100
  $name: Playback speed (%)
  $description: Video playback speed percentage (100 = normal 1.0x speed).
- autoNextInFolder: true
  $name: Auto-play next video in folder
  $description: Automatically play the next .mp4/.webm/.mkv video in the same folder when the current video ends.
- rememberPosPerVideo: true
  $name: Remember playback position per video
  $description: Save and resume each video's playback position when switching between videos in the playlist.
- hudMode: full
  $name: HUD display mode
  $description: Choose Full HTC widgets, compact Minimal Player Bar (night cinema), or Clean ambient mode.
  $options:
  - full: Full HUD (Flip Clock + 3D Weather)
  - minimal: Minimal Player Bar (Night Cinema)
  - clean: Clean Ambient (No UI, No Sound)
- showClock: true
  $name: Show HTC Flip Clock & Media Controls
  $description: Display the volumetric HTC Sense Flip Clock and player controls.
- clockStylerCompat: auto
  $name: Lock Screen Clock Styler compatibility
  $description: Automatically hide the built-in HTC Flip Clock (keeping video + Weather HUD) when Lock Screen Clock Styler is active, or force Background/Styler mode.
  $options:
  - auto: Auto-detect Lock Screen Clock Styler (Recommended)
  - always: Always hide built-in Flip Clock (Background / Styler mode)
  - off: Off (Keep built-in Flip Clock)
- showHud: true
  $name: Show HTC Weather & Telemetry HUD
  $description: Display 3D weather, hourly forecast, rain alert, and GPU/RAM/Battery/Network pills.
- swapWidgets: false
  $name: Swap Left / Right widgets
  $description: Swap positions (Clock on right, Weather on left).
- topWidgets: false
  $name: Place widgets at Top
  $description: Place the Clock and Weather HUD at the top corners instead of the bottom corners (same 32px margin).
- location: ""
  $name: Weather location
  $description: City name (e.g. "London", "Tokyo", "New York"), "lat,lon" coordinates, or leave empty for automatic IP detection.
- dateLang: auto
  $name: Language
  $description: Language for the clock date and weather HUD (defaults to Windows system language).
  $options:
  - auto: System language (Auto)
  - ru: Русский (Russian)
  - en: English
  - es: Español (Spanish)
  - de: Deutsch (German)
  - fr: Français (French)
  - uk: Українська (Ukrainian)
  - it: Italiano (Italian)
  - pt: Português (Portuguese)
  - pl: Polski (Polish)
  - tr: Türkçe (Turkish)
  - ja: 日本語 (Japanese)
  - zh: 中文 (Chinese)
  - ko: 한국어 (Korean)
  - ar: العربية (Arabic)
  - nl: Nederlands (Dutch)
  - sv: Svenska (Swedish)
  - cs: Čeština (Czech)
  - hu: Magyar (Hungarian)
  - ro: Română (Romanian)
  - el: Ελληνικά (Greek)
  - he: עברית (Hebrew)
  - vi: Tiếng Việt (Vietnamese)
  - id: Bahasa Indonesia
  - th: ไทย (Thai)
  - fi: Suomi (Finnish)
  - da: Dansk (Danish)
  - nb: Norsk (Norwegian)
  - hi: हिन्दी (Hindi)
- footerText: LOCKSCREEN
  $name: Clock bottom caption
  $description: Optional small text under the flip clock (leave empty to hide).
- debugLog: false
  $name: Save diagnostic log to mod storage (Logs\lsvp_debug.log)
  $description: Keep a rolling diagnostic log (max 2 MB) in the Windhawk mod storage folder for bug reports.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#undef GetCurrentTime
#include <shlwapi.h>
#include <shcore.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <winhttp.h>
#include <iphlpapi.h>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Media.Core.h>
#include <winrt/Windows.Media.Playback.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <algorithm>
#include <atomic>
#include <cwchar>
#include <mutex>
#include <optional>
#include <sddl.h>
#include <string>
#include <vector>
#include <cstdarg>

namespace wf = winrt::Windows::Foundation;
namespace wmc = winrt::Windows::Media::Core;
namespace wmp = winrt::Windows::Media::Playback;
namespace wss = winrt::Windows::Storage::Streams;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxma = winrt::Windows::UI::Xaml::Media::Animation;
namespace wuxmi = winrt::Windows::UI::Xaml::Media::Imaging;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;


constexpr wchar_t kVideoElementName[] = L"WindhawkLockVideoBg";

std::atomic<HWND> g_coreWindow{nullptr};
std::atomic<HHOOK> g_getMessageHook{nullptr};
HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;
ULONGLONG g_lastTick = 0;

std::mutex g_settingsMutex;
std::wstring g_videoPath;
bool g_mute = false;
int g_volume = 70;
int g_playbackRate = 100;
bool g_autoNext = true;
bool g_rememberPosPerVideo = true;
std::atomic<bool> g_settingsDirty{true};
std::atomic<bool> g_debugLogEnabled{false};
std::atomic<bool> g_isLockProcess{false};

// Accessed only on LockApp's UI thread
[[clang::no_destroy]] wuxc::MediaPlayerElement g_mediaElement{nullptr};
[[clang::no_destroy]] wuxc::Border g_videoBlackBg{nullptr};
[[clang::no_destroy]] wuxc::Border g_videoFadeOverlay{nullptr};
[[clang::no_destroy]] wmp::MediaPlayer g_mediaPlayer{nullptr};
[[clang::no_destroy]] wuxma::Storyboard g_videoFadeSb{nullptr};
std::atomic<bool> g_videoFadeInPending{false};
winrt::event_token g_mediaOpenedToken{};
winrt::event_token g_mediaFailedToken{};
winrt::event_token g_mediaEndedToken{};
ULONGLONG g_lastPosSaveTick = 0;
std::mutex g_seekMutex;
int64_t g_pendingSeekTicks = 0;
std::wstring g_pendingSeekPath;
std::wstring g_activeMediaPath;
std::atomic<bool> g_mediaOpenedOk{false};
std::wstring g_loadedPath;
std::wstring g_lastVideoPathSetting;
bool g_hasVideoPathSetting = false;
std::wstring g_failedPath;
std::wstring g_failedOpenPath;
std::vector<std::wstring> g_playlist;
size_t g_playlistIdx = 0;
bool g_liveMute = false;
int g_liveVolume = 70;
bool g_liveAudioInit = false;
bool g_userPaused = false;
std::atomic<bool> g_mediaEnded{false};
std::atomic<bool> g_rescanPlaylistOnShow{true};
bool g_wasVisible = false;
std::atomic<bool> g_cleanNoSound{false};
std::atomic<bool> g_applyMuteFromSettings{false};
std::atomic<bool> g_applyVolFromSettings{false};

struct SavedOpacity {
    winrt::weak_ref<wux::UIElement> elem;
    double origOpacity = 1.0;
};
struct SavedVisibility {
    winrt::weak_ref<wux::UIElement> elem;
    wux::Visibility origVis = wux::Visibility::Visible;
};
struct SavedPanelBg {
    winrt::weak_ref<wuxc::Panel> panel;
    wuxm::Brush origBg{nullptr};
};
std::vector<SavedOpacity> g_savedOpacities;
std::vector<SavedVisibility> g_savedVisibilities;
[[clang::no_destroy]] std::optional<std::vector<SavedPanelBg>> g_savedPanelBgs;

const std::wstring& GetUserSidSuffix() {
    static std::wstring s_suffix;
    static bool s_init = false;
    if (!s_init) {
        s_init = true;
        HANDLE hTok = nullptr;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hTok)) {
            DWORD len = 0;
            GetTokenInformation(hTok, TokenUser, nullptr, 0, &len);
            if (len > 0) {
                std::vector<BYTE> buf(len);
                if (GetTokenInformation(hTok, TokenUser, buf.data(), len, &len)) {
                    auto* tu = reinterpret_cast<TOKEN_USER*>(buf.data());
                    LPWSTR sidStr = nullptr;
                    if (ConvertSidToStringSidW(tu->User.Sid, &sidStr) && sidStr) {
                        s_suffix = L"_";
                        s_suffix += sidStr;
                        LocalFree(sidStr);
                    }
                }
            }
            CloseHandle(hTok);
        }
    }
    return s_suffix;
}

std::wstring UserScopedFile(const wchar_t* stem, const wchar_t* ext) {
    std::wstring res = stem;
    res += GetUserSidSuffix();
    res += ext;
    return res;
}

std::wstring UserScopedVal(const wchar_t* name) {
    std::wstring res = name;
    res += GetUserSidSuffix();
    return res;
}

void LoadSettings() {
    auto rawPath = WindhawkUtils::StringSetting::make(L"videoPath");
    std::wstring path = rawPath.get();

    bool mute = Wh_GetIntSetting(L"mute") != 0;
    int vol = Wh_GetIntSetting(L"volume");
    if (vol < 0) vol = 0;
    if (vol > 100) vol = 100;

    int rate = Wh_GetIntSetting(L"playbackRate");
    if (rate < 25) rate = 25;
    if (rate > 400) rate = 400;

    bool autoNext = Wh_GetIntSetting(L"autoNextInFolder") != 0;
    bool remPos = Wh_GetIntSetting(L"rememberPosPerVideo") != 0;

    int muteInt = mute ? 1 : 0;
    std::wstring cfgMuteKey = UserScopedVal(L"lsvp_cfg_mute");
    std::wstring muteKey = UserScopedVal(L"lsvp_mute");
    if (Wh_GetIntValue(cfgMuteKey.c_str(), -1) != muteInt) {
        Wh_SetIntValue(cfgMuteKey.c_str(), muteInt);
        Wh_SetIntValue(muteKey.c_str(), muteInt);
        g_applyMuteFromSettings.store(true, std::memory_order_release);
    }
    std::wstring cfgVolKey = UserScopedVal(L"lsvp_cfg_volume");
    std::wstring volKey = UserScopedVal(L"lsvp_volume");
    if (Wh_GetIntValue(cfgVolKey.c_str(), -1) != vol) {
        Wh_SetIntValue(cfgVolKey.c_str(), vol);
        Wh_SetIntValue(volKey.c_str(), vol);
        g_applyVolFromSettings.store(true, std::memory_order_release);
    }

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_videoPath = std::move(path);
        g_mute = mute;
        g_volume = vol;
        g_playbackRate = rate;
        g_autoNext = autoNext;
        g_rememberPosPerVideo = remPos;
    }
    g_debugLogEnabled.store(Wh_GetIntSetting(L"debugLog") != 0, std::memory_order_relaxed);
    g_settingsDirty.store(true, std::memory_order_release);
}

std::wstring GetModStorageFile(const wchar_t* relPath) {
    wchar_t buf[MAX_PATH * 2]{};
    size_t len = Wh_GetModStoragePath(buf, ARRAYSIZE(buf));
    if (len == 0 || len >= ARRAYSIZE(buf)) return L"";
    std::wstring base(buf, len);
    while (!base.empty() && (base.back() == L'\\' || base.back() == L'/')) base.pop_back();
    CreateDirectoryW(base.c_str(), nullptr);
    if (!relPath || !*relPath) return base;
    std::wstring full = base + L"\\" + relPath;
    auto slash = full.find_last_of(L'\\');
    if (slash != std::wstring::npos && slash > base.size()) {
        CreateDirectoryW(full.substr(0, slash).c_str(), nullptr);
    }
    return full;
}

std::wstring GetLockAppLocalStateDir() {
    try {
        std::wstring folder = winrt::Windows::Storage::ApplicationData::Current().LocalFolder().Path().c_str();
        if (!folder.empty()) return folder;
    } catch (...) {}
    return L"";
}

void AppLog(const wchar_t* tag, const wchar_t* fmt, ...) {
    wchar_t msg[1024]{};
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf_s(msg, _TRUNCATE, fmt, ap);
    va_end(ap);

    Wh_Log(L"[%s] %s", tag, msg);
    if (!g_debugLogEnabled.load(std::memory_order_relaxed)) return;

    std::wstring fpath = GetModStorageFile(L"Logs\\lsvp_debug.log");
    if (fpath.empty()) return;

    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t full[1280]{};
    swprintf_s(full, L"[%04u-%02u-%02u %02u:%02u:%02u.%03u] [PID:%lu] [%s] %s\r\n",
               st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds,
               GetCurrentProcessId(), tag, msg);

    int u8len = WideCharToMultiByte(CP_UTF8, 0, full, -1, nullptr, 0, nullptr, nullptr);
    if (u8len <= 1) return;
    std::string u8(u8len - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, full, -1, u8.data(), u8len - 1, nullptr, nullptr);

    constexpr LONGLONG kMaxLogBytes = 2097152LL;
    HANDLE hMux = CreateMutexW(nullptr, FALSE, L"Local\\WindhawkLockScreenLogMutex");
    if (hMux) WaitForSingleObject(hMux, 1000);
    HANDLE h = CreateFileW(fpath.c_str(), GENERIC_READ | GENERIC_WRITE,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        LARGE_INTEGER sz{};
        if (GetFileSizeEx(h, &sz) && sz.QuadPart > kMaxLogBytes) {
            std::string oldBuf(static_cast<size_t>(sz.QuadPart), '\0');
            DWORD rd = 0;
            LARGE_INTEGER zero{};
            SetFilePointerEx(h, zero, nullptr, FILE_BEGIN);
            if (ReadFile(h, oldBuf.data(), static_cast<DWORD>(oldBuf.size()), &rd, nullptr) && rd > 0) {
                oldBuf.resize(rd);
                size_t cut = oldBuf.find('\n', oldBuf.size() / 2);
                std::string tail = (cut != std::string::npos && cut + 1 < oldBuf.size()) ? oldBuf.substr(cut + 1) : std::string();
                tail += u8;
                SetFilePointerEx(h, zero, nullptr, FILE_BEGIN);
                DWORD wr = 0;
                WriteFile(h, tail.data(), static_cast<DWORD>(tail.size()), &wr, nullptr);
                SetEndOfFile(h);
            }
        } else {
            LARGE_INTEGER zero{};
            SetFilePointerEx(h, zero, nullptr, FILE_END);
            DWORD wr = 0;
            WriteFile(h, u8.data(), static_cast<DWORD>(u8.size()), &wr, nullptr);
        }
        CloseHandle(h);
    }
    if (hMux) {
        ReleaseMutex(hMux);
        CloseHandle(hMux);
    }
}

std::wstring GuessMimeType(const std::wstring& path) {
    auto dot = path.find_last_of(L'.');
    if (dot != std::wstring::npos) {
        std::wstring ext = path.substr(dot);
        for (auto& c : ext) c = towlower(c);
        if (ext == L".webm") return L"video/webm";
        if (ext == L".mkv") return L"video/x-matroska";
    }
    return L"video/mp4";
}

std::wstring TryConvertLocalStateToMsAppData(const std::wstring& rawPath) {
    if (rawPath.empty()) return L"";

    wchar_t expanded[MAX_PATH * 2]{};
    std::wstring path = rawPath;
    if (ExpandEnvironmentStringsW(rawPath.c_str(), expanded, ARRAYSIZE(expanded)) > 0) {
        path = expanded;
    }

    auto appendEncoded = [](std::wstring& dst, const std::wstring& seg) {
        for (wchar_t ch : seg) {
            if (ch == L'\\') dst.push_back(L'/');
            else if (ch == L' ') dst.append(L"%20");
            else if (ch == L'%') dst.append(L"%25");
            else if (ch == L'#') dst.append(L"%23");
            else if (ch == L'?') dst.append(L"%3F");
            else dst.push_back(ch);
        }
    };

    if (path.find(L'\\') == std::wstring::npos && path.find(L'/') == std::wstring::npos && path.find(L':') == std::wstring::npos) {
        std::wstring uri = L"ms-appdata:///local/";
        appendEncoded(uri, path);
        return uri;
    }

    const wchar_t marker[] = L"\\Microsoft.LockApp_cw5n1h2txyewy\\LocalState\\";
    std::wstring lower = path;
    for (auto& c : lower) c = towlower(c);
    std::wstring lowerMarker = marker;
    for (auto& c : lowerMarker) c = towlower(c);

    auto pos = lower.find(lowerMarker);
    if (pos == std::wstring::npos) {
        return L"";
    }
    std::wstring rel = path.substr(pos + lowerMarker.size());
    std::wstring uri = L"ms-appdata:///local/";
    appendEncoded(uri, rel);
    return uri;
}

std::string ReadWholeTextFileUtf8(const std::wstring& fpath) {
    if (fpath.empty()) return "";
    HANDLE h = CreateFileW(fpath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return "";
    LARGE_INTEGER sz{};
    std::string out;
    if (GetFileSizeEx(h, &sz) && sz.QuadPart > 0 && sz.QuadPart < 4194304LL) {
        out.resize(static_cast<size_t>(sz.QuadPart));
        DWORD rd = 0;
        if (ReadFile(h, out.data(), static_cast<DWORD>(out.size()), &rd, nullptr)) {
            out.resize(rd);
        } else {
            out.clear();
        }
    }
    CloseHandle(h);
    return out;
}

void SavePerVideoPosition(const std::wstring& path, int64_t ticks) {
    if (path.empty()) return;
    std::wstring dbPath = GetModStorageFile(UserScopedFile(L"video_positions", L".txt").c_str());
    if (dbPath.empty()) return;

    int u8len = WideCharToMultiByte(CP_UTF8, 0, path.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (u8len <= 1) return;
    std::string targetU8(u8len - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, path.c_str(), -1, targetU8.data(), u8len - 1, nullptr, nullptr);

    std::vector<std::string> outLines;
    bool updated = false;
    std::string raw = ReadWholeTextFileUtf8(dbPath);
    if (!raw.empty()) {
        size_t start = 0;
        while (start < raw.size()) {
            size_t end = raw.find('\n', start);
            if (end == std::string::npos) end = raw.size();
            std::string line = raw.substr(start, end - start);
            while (!line.empty() && line.back() == '\r') line.pop_back();
            auto bar = line.rfind('|');
            if (bar != std::string::npos) {
                std::string p8 = line.substr(0, bar);
                if (_stricmp(p8.c_str(), targetU8.c_str()) == 0) {
                    outLines.push_back(targetU8 + "|" + std::to_string(ticks));
                    updated = true;
                } else {
                    outLines.push_back(line);
                }
            }
            if (end == raw.size()) break;
            start = end + 1;
        }
    }
    if (!updated) {
        outLines.push_back(targetU8 + "|" + std::to_string(ticks));
    }
    std::string out;
    for (const auto& l : outLines) {
        out += l;
        out.push_back('\n');
    }
    HANDLE hOut = CreateFileW(dbPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD wr = 0;
        WriteFile(hOut, out.data(), static_cast<DWORD>(out.size()), &wr, nullptr);
        CloseHandle(hOut);
    }
}

int64_t LoadPerVideoPosition(const std::wstring& path) {
    if (path.empty()) return 0;
    std::wstring dbPath = GetModStorageFile(UserScopedFile(L"video_positions", L".txt").c_str());
    std::string raw = ReadWholeTextFileUtf8(dbPath);
    if (raw.empty()) return 0;

    int u8len = WideCharToMultiByte(CP_UTF8, 0, path.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (u8len <= 1) return 0;
    std::string targetU8(u8len - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, path.c_str(), -1, targetU8.data(), u8len - 1, nullptr, nullptr);

    size_t start = 0;
    while (start < raw.size()) {
        size_t end = raw.find('\n', start);
        if (end == std::string::npos) end = raw.size();
        std::string line = raw.substr(start, end - start);
        while (!line.empty() && line.back() == '\r') line.pop_back();
        auto bar = line.rfind('|');
        if (bar != std::string::npos) {
            std::string p8 = line.substr(0, bar);
            if (_stricmp(p8.c_str(), targetU8.c_str()) == 0) {
                try { return std::stoll(line.substr(bar + 1)); } catch (...) { return 0; }
            }
        }
        if (end == raw.size()) break;
        start = end + 1;
    }
    return 0;
}

void SaveVideoPosition() {
    if (!g_mediaPlayer || g_loadedPath.empty()) return;
    try {
        int64_t ticks = g_mediaPlayer.PlaybackSession().Position().count();
        if (ticks < 0) ticks = 0;
        SavePerVideoPosition(g_loadedPath, ticks);
        std::wstring posPath = GetModStorageFile(UserScopedFile(L"last_video", L".txt").c_str());
        if (posPath.empty()) return;
        std::string payload;
        int u8len = WideCharToMultiByte(CP_UTF8, 0, g_loadedPath.c_str(), -1, nullptr, 0, nullptr, nullptr);
        if (u8len > 1) {
            std::string u8path(u8len - 1, '\0');
            WideCharToMultiByte(CP_UTF8, 0, g_loadedPath.c_str(), -1, u8path.data(), u8len - 1, nullptr, nullptr);
            payload = u8path + "\n" + std::to_string(ticks);
        }
        if (!payload.empty()) {
            HANDLE hFile = CreateFileW(posPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (hFile != INVALID_HANDLE_VALUE) {
                DWORD written = 0;
                WriteFile(hFile, payload.data(), static_cast<DWORD>(payload.size()), &written, nullptr);
                CloseHandle(hFile);
            }
        }
    } catch (...) {}
}

int64_t LoadSavedVideoPosition(const std::wstring& path) {
    int64_t perVid = LoadPerVideoPosition(path);
    if (perVid > 0) return perVid;
    std::wstring posPath = GetModStorageFile(UserScopedFile(L"last_video", L".txt").c_str());
    if (posPath.empty()) return 0;
    HANDLE hFile = CreateFileW(posPath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return 0;
    char buf[1024];
    DWORD bytesRead = 0;
    bool ok = ReadFile(hFile, buf, sizeof(buf) - 1, &bytesRead, nullptr) && bytesRead > 0;
    CloseHandle(hFile);
    if (!ok) return 0;
    buf[bytesRead] = '\0';
    std::string raw(buf, bytesRead);
    auto nl = raw.find('\n');
    if (nl == std::string::npos) return 0;
    std::string savedPathUtf8 = raw.substr(0, nl);
    std::string ticksStr = raw.substr(nl + 1);
    int wlen = MultiByteToWideChar(CP_UTF8, 0, savedPathUtf8.c_str(), static_cast<int>(savedPathUtf8.size()), nullptr, 0);
    if (wlen <= 0) return 0;
    std::wstring savedPath(wlen, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, savedPathUtf8.c_str(), static_cast<int>(savedPathUtf8.size()), savedPath.data(), wlen);
    if (_wcsicmp(savedPath.c_str(), path.c_str()) != 0) return 0;
    try {
        return std::stoll(ticksStr);
    } catch (...) {
        return 0;
    }
}

std::wstring LoadSavedLastVideoPath() {
    std::wstring posPath = GetModStorageFile(UserScopedFile(L"last_video", L".txt").c_str());
    if (posPath.empty()) return L"";
    HANDLE hFile = CreateFileW(posPath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return L"";
    char buf[1024];
    DWORD bytesRead = 0;
    bool ok = ReadFile(hFile, buf, sizeof(buf) - 1, &bytesRead, nullptr) && bytesRead > 0;
    CloseHandle(hFile);
    if (!ok) return L"";
    buf[bytesRead] = '\0';
    std::string raw(buf, bytesRead);
    auto nl = raw.find('\n');
    std::string savedPathUtf8 = (nl == std::string::npos) ? raw : raw.substr(0, nl);
    while (!savedPathUtf8.empty() && (savedPathUtf8.back() == '\r' || savedPathUtf8.back() == ' ')) savedPathUtf8.pop_back();
    if (savedPathUtf8.empty()) return L"";
    int wlen = MultiByteToWideChar(CP_UTF8, 0, savedPathUtf8.c_str(), static_cast<int>(savedPathUtf8.size()), nullptr, 0);
    if (wlen <= 0) return L"";
    std::wstring savedPath(wlen, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, savedPathUtf8.c_str(), static_cast<int>(savedPathUtf8.size()), savedPath.data(), wlen);
    return savedPath;
}

wss::IRandomAccessStream OpenFileAsRandomAccessStream(const std::wstring& path) {
    winrt::com_ptr<IStream> comStream;
    HRESULT hr = SHCreateStreamOnFileEx(
        path.c_str(),
        STGM_READ | STGM_SHARE_DENY_NONE,
        FILE_ATTRIBUTE_NORMAL,
        FALSE,
        nullptr,
        comStream.put());
    if (FAILED(hr) || !comStream) {
        if (g_failedPath != path) {
            g_failedPath = path;
            Wh_Log(L"SHCreateStreamOnFileEx failed: 0x%08X for %s", hr, path.c_str());
        }
        return nullptr;
    }

    wss::IRandomAccessStream ras{nullptr};
    hr = CreateRandomAccessStreamOverStream(
        comStream.get(),
        BSOS_DEFAULT,
        winrt::guid_of<wss::IRandomAccessStream>(),
        winrt::put_abi(ras));
    if (FAILED(hr) || !ras) {
        if (g_failedPath != path) {
            g_failedPath = path;
            Wh_Log(L"CreateRandomAccessStreamOverStream failed: 0x%08X", hr);
        }
        return nullptr;
    }
    g_failedPath.clear();
    return ras;
}

wuxc::Panel FindRootPanel(wux::DependencyObject const& node, int depth) {
    if (!node || depth > 8) {
        return nullptr;
    }
    if (auto panel = node.try_as<wuxc::Panel>()) {
        return panel;
    }
    int count = 0;
    try {
        count = wuxm::VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return nullptr;
    }
    for (int i = 0; i < count; i++) {
        try {
            if (auto found = FindRootPanel(wuxm::VisualTreeHelper::GetChild(node, i), depth + 1)) {
                return found;
            }
        } catch (...) {}
    }
    return nullptr;
}

void HideStaticWallpaperImages(wux::DependencyObject const& node, int depth) {
    if (!node || depth > 18) {
        return;
    }
    if (auto fe = node.try_as<wux::FrameworkElement>()) {
        std::wstring feName = fe.Name().c_str();
        if (feName == kVideoElementName || feName == L"WindhawkHtcClockCard" || feName == L"WindhawkLockHudCard") {
            return;
        }
        double w = fe.ActualWidth();
        double h = fe.ActualHeight();
        bool isLarge = (w >= 500.0 && h >= 300.0);

        auto saveAndHideOpacity = [](wux::UIElement const& el) {
            double cur = el.Opacity();
            if (cur != 0.0) {
                bool tracked = false;
                for (const auto& s : g_savedOpacities) {
                    if (auto g = s.elem.get(); g && g == el) { tracked = true; break; }
                }
                if (!tracked) g_savedOpacities.push_back({winrt::make_weak(el), cur});
                el.Opacity(0.0);
            }
        };
        if (auto img = node.try_as<wuxc::Image>()) {
            if (isLarge ||
                feName == L"BackgroundImage" ||
                feName == L"SwapBackgroundImage" ||
                feName == L"BackgroundImagePassword" ||
                feName == L"SwapBackgroundImagePassword") {
                saveAndHideOpacity(img);
            }
        } else if (isLarge) {
            if (auto shape = node.try_as<wuxs::Shape>()) {
                if (shape.Fill() && shape.Fill().try_as<wuxm::ImageBrush>()) {
                    saveAndHideOpacity(shape);
                }
            } else if (auto border = node.try_as<wuxc::Border>()) {
                if (border.Background() && border.Background().try_as<wuxm::ImageBrush>()) {
                    saveAndHideOpacity(border);
                }
            } else if (auto panel = node.try_as<wuxc::Panel>()) {
                if (panel.Background() && panel.Background().try_as<wuxm::ImageBrush>()) {
                    if (!g_savedPanelBgs) g_savedPanelBgs.emplace();
                    bool tracked = false;
                    for (const auto& s : *g_savedPanelBgs) {
                        if (auto g = s.panel.get(); g && g == panel) { tracked = true; break; }
                    }
                    if (!tracked) g_savedPanelBgs->push_back({winrt::make_weak(panel), panel.Background()});
                    panel.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
                }
            }
        }
    }

    int count = 0;
    try {
        count = wuxm::VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return;
    }
    for (int i = 0; i < count; i++) {
        try {
            HideStaticWallpaperImages(wuxm::VisualTreeHelper::GetChild(node, i), depth + 1);
        } catch (...) {}
    }
}

bool IsSupportedVideoExt(const std::wstring& filename) {
    auto dot = filename.find_last_of(L'.');
    if (dot == std::wstring::npos) return false;
    std::wstring ext = filename.substr(dot);
    for (auto& c : ext) c = towlower(c);
    return ext == L".mp4" || ext == L".webm" || ext == L".mkv";
}

std::string g_pendingPlayerCmd;

void QueuePlayerCommand(const std::string& cmd) {
    g_pendingPlayerCmd = cmd;
}

std::vector<std::wstring> ScanFolderVideos(const std::wstring& currentPath) {
    std::vector<std::wstring> list;
    std::wstring dir;
    auto slash = currentPath.find_last_of(L"\\/");
    bool isRelativeLocalState = (slash == std::wstring::npos);
    if (isRelativeLocalState) {
        dir = GetLockAppLocalStateDir();
        if (!dir.empty() && dir.back() == L'\\') dir.pop_back();
    } else {
        dir = currentPath.substr(0, slash);
    }
    if (dir.empty()) return list;

    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return list;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        std::wstring fname = fd.cFileName;
        if (!IsSupportedVideoExt(fname)) continue;
        list.push_back(isRelativeLocalState ? fname : (dir + L"\\" + fname));
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);

    std::sort(list.begin(), list.end(), [](const std::wstring& a, const std::wstring& b) {
        return _wcsicmp(a.c_str(), b.c_str()) < 0;
    });
    return list;
}

void EnsureVideoAttached(wux::UIElement const& content) {
    std::wstring path;
    bool mute = false;
    int volume = 70;
    int rate = 100;
    bool autoNext = true;
    bool rememberPosPerVideo = true;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        path = g_videoPath;
        mute = g_mute;
        volume = g_volume;
        rate = g_playbackRate;
        autoNext = g_autoNext;
        rememberPosPerVideo = g_rememberPosPerVideo;
    }

    if (path.empty()) {
        auto autoList = ScanFolderVideos(L"");
        if (!autoList.empty()) {
            path = autoList[0];
        } else {
            return;
        }
    }

    try {
        if (!g_mediaPlayer) {
            g_mediaPlayer = wmp::MediaPlayer();
            g_mediaPlayer.IsLoopingEnabled(true);
            g_mediaPlayer.AutoPlay(true);
            g_mediaOpenedToken = g_mediaPlayer.MediaOpened([](wmp::MediaPlayer const& sender, winrt::Windows::Foundation::IInspectable const&) {
                g_mediaOpenedOk.store(true, std::memory_order_release);
                g_videoFadeInPending.store(true, std::memory_order_release);
                AppLog(L"PLAYER", L"MediaOpened OK");
                int64_t seekTicks = 0;
                {
                    std::lock_guard<std::mutex> lock(g_seekMutex);
                    if (!g_pendingSeekPath.empty() && _wcsicmp(g_pendingSeekPath.c_str(), g_activeMediaPath.c_str()) == 0) {
                        seekTicks = g_pendingSeekTicks;
                    }
                    g_pendingSeekTicks = 0;
                    g_pendingSeekPath.clear();
                }
                if (seekTicks > 0) {
                    try {
                        auto dur = sender.PlaybackSession().NaturalDuration();
                        if (dur.count() == 0 || seekTicks < dur.count()) {
                            sender.PlaybackSession().Position(wf::TimeSpan{seekTicks});
                        }
                    } catch (...) {}
                }
            });
            g_mediaFailedToken = g_mediaPlayer.MediaFailed([](wmp::MediaPlayer const&, wmp::MediaPlayerFailedEventArgs const& args) {
                g_mediaOpenedOk.store(false, std::memory_order_release);
                AppLog(L"PLAYER", L"MediaFailed err=%d hr=0x%08X msg=%s",
                       static_cast<int>(args.Error()),
                       args.ExtendedErrorCode().value,
                       args.ErrorMessage().c_str());
            });
            g_mediaEndedToken = g_mediaPlayer.MediaEnded([](wmp::MediaPlayer const&, winrt::Windows::Foundation::IInspectable const&) {
                g_mediaEnded.store(true, std::memory_order_release);
            });
        }

        if (!g_mediaElement) {
            g_mediaElement = wuxc::MediaPlayerElement();
            g_mediaElement.Name(kVideoElementName);
            g_mediaElement.Stretch(wuxm::Stretch::UniformToFill);
            g_mediaElement.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            g_mediaElement.VerticalAlignment(wux::VerticalAlignment::Stretch);
            g_mediaElement.IsHitTestVisible(false);
            g_mediaElement.AreTransportControlsEnabled(false);
            g_mediaElement.SetMediaPlayer(g_mediaPlayer);
            wuxc::Canvas::SetZIndex(g_mediaElement, 0);
        }

        if (!g_videoBlackBg) {
            g_videoBlackBg = wuxc::Border();
            g_videoBlackBg.Name(L"WindhawkLockVideoBlackBg");
            g_videoBlackBg.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x00, 0x00, 0x00)));
            g_videoBlackBg.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            g_videoBlackBg.VerticalAlignment(wux::VerticalAlignment::Stretch);
            g_videoBlackBg.IsHitTestVisible(false);
            wuxc::Canvas::SetZIndex(g_videoBlackBg, 0);
        }
        if (!g_videoFadeOverlay) {
            g_videoFadeOverlay = wuxc::Border();
            g_videoFadeOverlay.Name(L"WindhawkLockVideoFade");
            g_videoFadeOverlay.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x00, 0x00, 0x00)));
            g_videoFadeOverlay.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            g_videoFadeOverlay.VerticalAlignment(wux::VerticalAlignment::Stretch);
            g_videoFadeOverlay.IsHitTestVisible(false);
            g_videoFadeOverlay.Opacity(0.0);
            wuxc::Canvas::SetZIndex(g_videoFadeOverlay, 0);
        }

        auto animateVideoOpacity = [](double targetOverlayOp, int durMs) {
            if (!g_videoFadeOverlay) return;
            try {
                if (g_videoFadeSb) {
                    g_videoFadeSb.Stop();
                    g_videoFadeSb = nullptr;
                }
                double fromOp = g_videoFadeOverlay.Opacity();
                wuxma::DoubleAnimation anim;
                anim.From(fromOp);
                anim.To(targetOverlayOp);
                anim.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{static_cast<int64_t>(durMs) * 10000LL}));
                wuxma::SineEase ease;
                ease.EasingMode(wuxma::EasingMode::EaseInOut);
                anim.EasingFunction(ease);
                wuxma::Storyboard sb;
                wuxma::Storyboard::SetTarget(anim, g_videoFadeOverlay);
                wuxma::Storyboard::SetTargetProperty(anim, L"Opacity");
                sb.Children().Append(anim);
                g_videoFadeSb = sb;
                sb.Begin();
            } catch (...) {}
        };

        if (g_videoFadeInPending.exchange(false, std::memory_order_acq_rel)) {
            animateVideoOpacity(0.0, 280);
        }

        auto loadVideo = [&](const std::wstring& targetPath, bool restoreSavedPos) {
            if (_wcsicmp(g_failedOpenPath.c_str(), targetPath.c_str()) == 0) {
                return;
            }
            if (!g_loadedPath.empty() && _wcsicmp(g_loadedPath.c_str(), targetPath.c_str()) != 0) {
                animateVideoOpacity(1.0, 140);
            }
            {
                std::lock_guard<std::mutex> lock(g_seekMutex);
                g_pendingSeekPath = targetPath;
                g_pendingSeekTicks = restoreSavedPos ? LoadSavedVideoPosition(targetPath) : 0;
                g_activeMediaPath = targetPath;
            }
            g_mediaOpenedOk.store(false, std::memory_order_release);
            std::wstring msAppData = TryConvertLocalStateToMsAppData(targetPath);
            if (!msAppData.empty()) {
                wf::Uri uri(msAppData);
                auto source = wmc::MediaSource::CreateFromUri(uri);
                g_mediaPlayer.Source(source);
                g_loadedPath = targetPath;
                g_failedOpenPath.clear();
                AppLog(L"PLAYER", L"Loaded via ms-appdata: %s", msAppData.c_str());
            } else {
                auto ras = OpenFileAsRandomAccessStream(targetPath);
                if (ras) {
                    auto source = wmc::MediaSource::CreateFromStream(ras, GuessMimeType(targetPath));
                    g_mediaPlayer.Source(source);
                    g_loadedPath = targetPath;
                    g_failedOpenPath.clear();
                    AppLog(L"PLAYER", L"Loaded via stream: %s", targetPath.c_str());
                } else {
                    std::lock_guard<std::mutex> lock(g_seekMutex);
                    g_pendingSeekTicks = 0;
                    g_pendingSeekPath.clear();
                    g_failedOpenPath = targetPath;
                }
            }
        };

        bool dirty = g_settingsDirty.exchange(false, std::memory_order_acq_rel);
        if (dirty || g_loadedPath.empty()) {
            if (dirty) g_failedOpenPath.clear();
            bool applyMute = g_applyMuteFromSettings.exchange(false, std::memory_order_acq_rel);
            bool applyVol = g_applyVolFromSettings.exchange(false, std::memory_order_acq_rel);
            if (!g_liveAudioInit || applyMute) {
                g_liveMute = Wh_GetIntValue(UserScopedVal(L"lsvp_mute").c_str(), mute ? 1 : 0) != 0;
            }
            if (!g_liveAudioInit || applyVol) {
                g_liveVolume = Wh_GetIntValue(UserScopedVal(L"lsvp_volume").c_str(), volume);
                if (g_liveVolume < 0) g_liveVolume = 0;
                if (g_liveVolume > 100) g_liveVolume = 100;
            }
            g_liveAudioInit = true;
            bool cleanMute = g_cleanNoSound.load(std::memory_order_relaxed);
            g_mediaPlayer.IsMuted(cleanMute ? true : g_liveMute);
            g_mediaPlayer.Volume(static_cast<double>(g_liveVolume) / 100.0);
            g_mediaPlayer.PlaybackSession().PlaybackRate(static_cast<double>(rate) / 100.0);

            bool videoPathChanged = !g_hasVideoPathSetting || (_wcsicmp(g_lastVideoPathSetting.c_str(), path.c_str()) != 0);
            g_lastVideoPathSetting = path;
            g_hasVideoPathSetting = true;

            std::wstring playlistRef = (!g_loadedPath.empty() && !videoPathChanged) ? g_loadedPath : path;
            g_playlist = autoNext ? ScanFolderVideos(playlistRef) : std::vector<std::wstring>{};
            g_playlistIdx = 0;
            for (size_t i = 0; i < g_playlist.size(); i++) {
                if (_wcsicmp(g_playlist[i].c_str(), playlistRef.c_str()) == 0) {
                    g_playlistIdx = i;
                    break;
                }
            }
            g_mediaPlayer.IsLoopingEnabled(!(autoNext && g_playlist.size() > 1));

            if (g_loadedPath.empty() || videoPathChanged) {
                if (g_loadedPath.empty() && path.empty()) {
                    std::wstring savedTrack = LoadSavedLastVideoPath();
                    std::wstring pick;
                    if (!savedTrack.empty()) {
                        for (size_t i = 0; i < g_playlist.size(); i++) {
                            if (_wcsicmp(g_playlist[i].c_str(), savedTrack.c_str()) == 0) {
                                g_playlistIdx = i;
                                pick = g_playlist[i];
                                break;
                            }
                        }
                    }
                    if (pick.empty() && !g_playlist.empty()) {
                        g_playlistIdx = 0;
                        pick = g_playlist[0];
                    }
                    if (!pick.empty()) {
                        loadVideo(pick, true);
                    }
                } else if (_wcsicmp(g_loadedPath.c_str(), path.c_str()) != 0) {
                    loadVideo(path, true);
                }
            }
        } else {
            if (g_rescanPlaylistOnShow.exchange(false, std::memory_order_acq_rel)) {
                std::wstring scanRef = g_loadedPath.empty() ? path : g_loadedPath;
                g_playlist = autoNext ? ScanFolderVideos(scanRef) : std::vector<std::wstring>{};
                g_playlistIdx = 0;
                for (size_t i = 0; i < g_playlist.size(); i++) {
                    if (_wcsicmp(g_playlist[i].c_str(), scanRef.c_str()) == 0) {
                        g_playlistIdx = i;
                        break;
                    }
                }
                g_mediaPlayer.IsLoopingEnabled(!(autoNext && g_playlist.size() > 1));
                if (g_loadedPath.empty() && !g_playlist.empty()) {
                    loadVideo(g_playlist[0], true);
                }
            }
            bool cleanMute = g_cleanNoSound.load(std::memory_order_relaxed);
            bool effMute = cleanMute ? true : g_liveMute;
            if (g_mediaPlayer.IsMuted() != effMute) {
                g_mediaPlayer.IsMuted(effMute);
            }
            double targetVol = static_cast<double>(g_liveVolume) / 100.0;
            if (std::abs(g_mediaPlayer.Volume() - targetVol) > 0.01) {
                g_mediaPlayer.Volume(targetVol);
            }
            std::string cmd = std::move(g_pendingPlayerCmd);
            g_pendingPlayerCmd.clear();
            if (cmd == "toggle_pause") {
                g_userPaused = !g_userPaused;
            } else if (cmd == "next" || cmd == "prev") {
                g_userPaused = false;
                std::wstring scanRef = g_loadedPath.empty() ? path : g_loadedPath;
                g_playlist = ScanFolderVideos(scanRef);
                for (size_t i = 0; i < g_playlist.size(); i++) {
                    if (_wcsicmp(g_playlist[i].c_str(), scanRef.c_str()) == 0) {
                        g_playlistIdx = i;
                        break;
                    }
                }
                if (g_playlist.size() > 1) {
                    if (rememberPosPerVideo && !g_loadedPath.empty()) {
                        SaveVideoPosition();
                    }
                    if (cmd == "next") {
                        g_playlistIdx = (g_playlistIdx + 1) % g_playlist.size();
                    } else {
                        g_playlistIdx = (g_playlistIdx + g_playlist.size() - 1) % g_playlist.size();
                    }
                    loadVideo(g_playlist[g_playlistIdx], rememberPosPerVideo);
                } else {
                    try { g_mediaPlayer.PlaybackSession().Position(wf::TimeSpan{0}); } catch (...) {}
                }
            } else if (cmd.rfind("seek:", 0) == 0) {
                int64_t targetSec = _atoi64(cmd.c_str() + 5);
                if (targetSec < 0) targetSec = 0;
                try {
                    g_mediaPlayer.PlaybackSession().Position(wf::TimeSpan{targetSec * 10000000LL});
                    SaveVideoPosition();
                } catch (...) {}
            }
            if (autoNext && g_playlist.size() > 1) {
                g_mediaPlayer.IsLoopingEnabled(false);
                if (g_mediaEnded.exchange(false, std::memory_order_acq_rel)) {
                    g_userPaused = false;
                    if (!g_loadedPath.empty()) {
                        SavePerVideoPosition(g_loadedPath, 0);
                    }
                    g_playlistIdx = (g_playlistIdx + 1) % g_playlist.size();
                    loadVideo(g_playlist[g_playlistIdx], rememberPosPerVideo);
                    g_mediaPlayer.Play();
                }
            } else {
                g_mediaEnded.store(false, std::memory_order_release);
                g_mediaPlayer.IsLoopingEnabled(true);
            }
        }

        if (!g_loadedPath.empty() && g_mediaOpenedOk.load(std::memory_order_acquire)) {
            if (!wuxm::VisualTreeHelper::GetParent(g_mediaElement)) {
                if (auto targetPanel = FindRootPanel(content, 0)) {
                    auto children = targetPanel.Children();
                    uint32_t insertIdx = children.Size();
                    for (uint32_t i = 0; i < children.Size(); i++) {
                        if (auto fe = children.GetAt(i).try_as<wux::FrameworkElement>()) {
                            std::wstring n = fe.Name().c_str();
                            if (n == L"WindhawkHtcClockCard" || n == L"WindhawkLockHudCard" || n == L"WindhawkMacosGlassClockContainer") {
                                insertIdx = i;
                                break;
                            }
                            if (n == L"InvokableLockContentControl") {
                                insertIdx = i + 1;
                            }
                        }
                    }
                    if (g_videoBlackBg && !wuxm::VisualTreeHelper::GetParent(g_videoBlackBg)) {
                        children.InsertAt(insertIdx, g_videoBlackBg);
                        insertIdx++;
                    }
                    children.InsertAt(insertIdx, g_mediaElement);
                    if (g_videoFadeOverlay && !wuxm::VisualTreeHelper::GetParent(g_videoFadeOverlay)) {
                        children.InsertAt(insertIdx + 1, g_videoFadeOverlay);
                    }
                    Wh_Log(L"Attached MediaPlayerElement at LockRootGrid[%u / %u]", insertIdx, children.Size());
                }
            }
            HideStaticWallpaperImages(content, 0);
            if (g_userPaused) {
                g_mediaPlayer.Pause();
            } else {
                g_mediaPlayer.Play();
            }
            ULONGLONG nowPos = GetTickCount64();
            if (nowPos - g_lastPosSaveTick >= 5000) {
                g_lastPosSaveTick = nowPos;
                SaveVideoPosition();
            }
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"WinRT error in EnsureVideoAttached: 0x%08X %s", e.code().value, e.message().c_str());
    } catch (...) {}
}

void PauseVideoIfPlaying() {
    SaveVideoPosition();
    AppLog(L"LOCK", L"Lock screen hidden -> paused");
    try {
        if (g_mediaPlayer) {
            g_mediaPlayer.Pause();
        }
    } catch (...) {}
}




constexpr wchar_t kClockCardName[] = L"WindhawkHtcClockCard";
constexpr wchar_t kHudCardName[] = L"WindhawkLockHudCard";


std::mutex g_htcSettingsMutex;
bool g_showClock = true;
std::wstring g_dateLang = L"auto";
std::wstring g_footerText = L"LOCKSCREEN";
bool g_showHud = true;
bool g_swapWidgets = false;
bool g_topWidgets = false;
std::wstring g_hudMode = L"full";
std::wstring g_clockStylerCompat = L"auto";
bool g_clockStylerDetected = false;
[[clang::no_destroy]] wuxc::Border g_minimalBar{nullptr};
[[clang::no_destroy]] wuxc::Button g_minPrevBtn{nullptr};
[[clang::no_destroy]] wuxc::Button g_minPlayBtn{nullptr};
[[clang::no_destroy]] wuxc::Button g_minNextBtn{nullptr};
[[clang::no_destroy]] wuxc::Button g_minMuteBtn{nullptr};
[[clang::no_destroy]] wuxc::Slider g_minSeekSlider{nullptr};
[[clang::no_destroy]] wuxc::Slider g_minVolSlider{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_minTimeTb{nullptr};
POINT g_minLastCursor{0, 0};
ULONGLONG g_minBarLastMoveTick = 0;
bool g_minSyncingUi = false;

// Clock UI (UI thread only)
[[clang::no_destroy]] wuxc::Border g_clockBorder{nullptr};
[[clang::no_destroy]] wuxc::Border g_clockLayoutBadge{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_clockLayoutTb{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_clockDateTb{nullptr};
[[clang::no_destroy]] wuxc::Border g_clockCapsBadge{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_clockCapsTb{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_clockFooterTb{nullptr};
[[clang::no_destroy]] wuxc::Border g_clockMediaPill{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_clockMediaTb{nullptr};
[[clang::no_destroy]] wuxc::Button g_clockPrevBtn{nullptr};
[[clang::no_destroy]] wuxc::Button g_clockPlayBtn{nullptr};
[[clang::no_destroy]] wuxc::Button g_clockMuteBtn{nullptr};
[[clang::no_destroy]] wuxc::Button g_clockNextBtn{nullptr};
[[clang::no_destroy]] wuxc::Border g_clockProgressFill{nullptr};
[[clang::no_destroy]] wuxc::Border g_clockVolumeFill{nullptr};
[[clang::no_destroy]] wuxs::Ellipse g_clockVolumeThumb{nullptr};
bool g_lastMuteUi = false;
bool g_muteUiInit = false;
bool g_lastPausedUi = false;
bool g_lastCapsUi = false;
bool g_capsUiInit = false;
std::wstring g_lastLayoutUi;
struct FlipTileParts {
    wuxc::TextBlock topTb{nullptr};
    wuxc::TextBlock botTb{nullptr};
    wuxc::Grid flapGrid{nullptr};
    wuxc::TextBlock flapTb{nullptr};
    wuxm::PlaneProjection flapProj{nullptr};
    wuxc::Border foldShadow{nullptr};
    wuxma::Storyboard flipSb{nullptr};
    std::wstring currentText;
};
[[clang::no_destroy]] std::optional<std::vector<FlipTileParts>> g_clockFlipTiles;
std::atomic<int> g_lastMinute{-1};
int64_t g_lastDurSec = 0;
ULONGLONG g_lastMediaTick = 0;

// Weather HUD UI (UI thread only)
[[clang::no_destroy]] wuxc::Border g_hudBorder{nullptr};
[[clang::no_destroy]] wuxc::Canvas g_hudAnimCanvas{nullptr};
[[clang::no_destroy]] wuxma::Storyboard g_hudWeatherSb{nullptr};
ULONGLONG g_lastAutoWeatherTick = 0;
ULONGLONG g_hudFirstSeenTick = 0;
int g_hudTempC = 15;
int g_hudWindKmh = 5;
std::wstring g_hudRealRainText;
[[clang::no_destroy]] wuxc::Image g_hudHeroIcon{nullptr};
[[clang::no_destroy]] wuxc::Image g_hudRainIcon{nullptr};
std::wstring g_hudRainIconName;
std::wstring g_hudHeroIconName;
[[clang::no_destroy]] std::optional<std::vector<wuxc::Image>> g_hudHourIcons;
std::vector<std::wstring> g_hudHourIconNames;
[[clang::no_destroy]] std::optional<std::vector<wuxc::TextBlock>> g_hudHourTimes;
[[clang::no_destroy]] std::optional<std::vector<wuxc::TextBlock>> g_hudHourTemps;
[[clang::no_destroy]] std::optional<std::vector<wuxc::TextBlock>> g_hudHourProbs;
[[clang::no_destroy]] std::optional<std::vector<wuxc::TextBlock>> g_hudTelemetryTexts;
[[clang::no_destroy]] std::optional<std::vector<wuxc::TextBlock>> g_hudLines;
ULONGLONG g_lastHudTick = 0;
int g_sunriseMin = 6 * 60 + 15;
int g_sunsetMin = 18 * 60 + 30;
bool g_forceNightTint = false;
double g_lastGlassNightFactor = -1.0;
[[clang::no_destroy]] wux::DispatcherTimer g_weatherPreviewTimer{nullptr};
int g_weatherPreviewIdx = -1;

void LoadHtcSettings() {
    bool showClock = Wh_GetIntSetting(L"showClock") != 0;
    auto langSetting = WindhawkUtils::StringSetting::make(L"dateLang");
    std::wstring langStr = (*langSetting.get()) ? langSetting.get() : L"auto";

    auto footerSetting = WindhawkUtils::StringSetting::make(L"footerText");
    std::wstring footerStr = footerSetting.get();

    bool showHud = Wh_GetIntSetting(L"showHud") != 0;
    bool swapW = Wh_GetIntSetting(L"swapWidgets") != 0;
    bool topW = Wh_GetIntSetting(L"topWidgets") != 0;
    auto modeSetting = WindhawkUtils::StringSetting::make(L"hudMode");
    std::wstring modeStr = (*modeSetting.get()) ? modeSetting.get() : L"full";
    if (modeStr != L"full" && modeStr != L"minimal" && modeStr != L"clean") modeStr = L"full";
    bool clean = (modeStr == L"clean");

    auto compatSetting = WindhawkUtils::StringSetting::make(L"clockStylerCompat");
    std::wstring compatStr = (*compatSetting.get()) ? compatSetting.get() : L"auto";
    if (compatStr != L"auto" && compatStr != L"always" && compatStr != L"off") compatStr = L"auto";

    {
        std::lock_guard<std::mutex> lock(g_htcSettingsMutex);
        g_showClock = showClock;
        g_dateLang = std::move(langStr);
        g_footerText = std::move(footerStr);
        g_showHud = showHud;
        g_swapWidgets = swapW;
        g_topWidgets = topW;
        g_hudMode = std::move(modeStr);
        g_clockStylerCompat = std::move(compatStr);
    }
    g_cleanNoSound.store(clean, std::memory_order_relaxed);
    g_lastMinute.store(-1, std::memory_order_relaxed);
}

bool IsOwnModElement(const std::wstring& name) {
    return name == kClockCardName ||
           name == kHudCardName ||
           name == L"WindhawkLockVideoBg" ||
           name == L"WindhawkLockVideoBlackBg" ||
           name == L"WindhawkLockVideoFade" ||
           name == L"WindhawkMinimalPlayerBar";
}

bool IsExternalWindhawkModElement(const std::wstring& name) {
    return name.rfind(L"Windhawk", 0) == 0 && !IsOwnModElement(name);
}

void HideDefaultClockAndWidgets(wux::DependencyObject const& node, int depth, bool hide) {
    if (!node || depth > 24) return;
    wux::Visibility targetVis = hide ? wux::Visibility::Collapsed : wux::Visibility::Visible;
    if (auto fe = node.try_as<wux::FrameworkElement>()) {
        std::wstring name = fe.Name().c_str();
        if (IsOwnModElement(name) || IsExternalWindhawkModElement(name)) {
            return;
        }
        if (name == L"LockScreenClock" ||
            name == L"DateTimePanel" ||
            name == L"TimeAndDatePanel" ||
            name == L"ClockContainer" ||
            name == L"LargeClock" ||
            name == L"ClockTextBlock" ||
            name == L"TimeTextBlock" ||
            name == L"DateTextBlock") {
            if (fe.Visibility() != targetVis) {
                if (hide) {
                    bool tracked = false;
                    for (const auto& s : g_savedVisibilities) {
                        if (auto g = s.elem.get(); g && g == fe) { tracked = true; break; }
                    }
                    if (!tracked) g_savedVisibilities.push_back({winrt::make_weak(fe.as<wux::UIElement>()), fe.Visibility()});
                }
                fe.Visibility(targetVis);
            }
            return;
        }
        if (hide && (
            name == L"StatusProviderPanel" ||
            name == L"StatusContainer" ||
            name == L"NetworkAndBatteryIcon" ||
            name == L"LockScreenWidgets" ||
            name == L"AlarmPanel" ||
            name == L"WidgetsPanel" ||
            name.find(L"Media") != std::wstring::npos ||
            name.find(L"Smtc") != std::wstring::npos)) {
            if (fe.Visibility() != wux::Visibility::Collapsed) {
                bool tracked = false;
                for (const auto& s : g_savedVisibilities) {
                    if (auto g = s.elem.get(); g && g == fe) { tracked = true; break; }
                }
                if (!tracked) g_savedVisibilities.push_back({winrt::make_weak(fe.as<wux::UIElement>()), fe.Visibility()});
                fe.Visibility(wux::Visibility::Collapsed);
            }
            return;
        }
        // Fallback: toggle large built-in clock TextBlocks (e.g. >= 48pt) + parent StackPanel
        if (auto tb = node.try_as<wuxc::TextBlock>()) {
            if (tb.FontSize() >= 48.0) {
                if (tb.Visibility() != targetVis) {
                    if (hide) {
                        bool tracked = false;
                        for (const auto& s : g_savedVisibilities) {
                            if (auto g = s.elem.get(); g && g == tb) { tracked = true; break; }
                        }
                        if (!tracked) g_savedVisibilities.push_back({winrt::make_weak(tb.as<wux::UIElement>()), tb.Visibility()});
                    }
                    tb.Visibility(targetVis);
                }
                if (auto parentSp = wuxm::VisualTreeHelper::GetParent(tb).try_as<wuxc::StackPanel>()) {
                    if (parentSp.Visibility() != targetVis) {
                        if (hide) {
                            bool tracked = false;
                            for (const auto& s : g_savedVisibilities) {
                                if (auto g = s.elem.get(); g && g == parentSp) { tracked = true; break; }
                            }
                            if (!tracked) g_savedVisibilities.push_back({winrt::make_weak(parentSp.as<wux::UIElement>()), parentSp.Visibility()});
                        }
                        parentSp.Visibility(targetVis);
                    }
                }
            }
        }
    }

    int count = 0;
    try {
        count = wuxm::VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return;
    }
    for (int i = 0; i < count; i++) {
        try {
            HideDefaultClockAndWidgets(wuxm::VisualTreeHelper::GetChild(node, i), depth + 1, hide);
        } catch (...) {}
    }
}

constexpr double kHtcCardWidth = 408.0;
constexpr double kHtcCardHeight = 264.0;

void ApplyThickGlassShell(wuxc::Border const& border, wuxc::Grid& outGrid) {
    border.Width(kHtcCardWidth);
    border.Height(kHtcCardHeight);
    border.Padding(wux::Thickness{0, 0, 0, 0});
    border.CornerRadius(wux::CornerRadius{18, 18, 18, 18});
    border.BorderThickness(wux::Thickness{1.5, 1.5, 1.5, 1.5});
    border.IsHitTestVisible(false);

    // Crystal-clear slightly tinted glass plate: rgba(255, 255, 255, 0.08)
    border.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x14, 0xFF, 0xFF, 0xFF)));

    // Top beveled highlight: #A0FFFFFF -> #00FFFFFF -> subtle #30FFFFFF
    wuxm::LinearGradientBrush borderBrush;
    borderBrush.StartPoint(wf::Point{0.0f, 0.0f});
    borderBrush.EndPoint(wf::Point{0.0f, 1.0f});
    wuxm::GradientStop gs1; gs1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xA0, 0xFF, 0xFF, 0xFF)); gs1.Offset(0.0);
    wuxm::GradientStop gs2; gs2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x14, 0xFF, 0xFF, 0xFF)); gs2.Offset(0.5);
    wuxm::GradientStop gs3; gs3.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x30, 0xFF, 0xFF, 0xFF)); gs3.Offset(1.0);
    borderBrush.GradientStops().Append(gs1);
    borderBrush.GradientStops().Append(gs2);
    borderBrush.GradientStops().Append(gs3);
    border.BorderBrush(borderBrush);

    // Soft diagonal curved glossy sheen overlay (Opacity 0.12)
    wuxc::Border topSheen;
    topSheen.Height(110.0);
    topSheen.VerticalAlignment(wux::VerticalAlignment::Top);
    topSheen.CornerRadius(wux::CornerRadius{17, 17, 48, 48});
    topSheen.Opacity(0.12);
    topSheen.IsHitTestVisible(false);
    wuxm::LinearGradientBrush sheenBrush;
    sheenBrush.StartPoint(wf::Point{0.0f, 0.0f});
    sheenBrush.EndPoint(wf::Point{0.35f, 1.0f});
    wuxm::GradientStop sh1; sh1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)); sh1.Offset(0.0);
    wuxm::GradientStop sh2; sh2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x40, 0xFF, 0xFF, 0xFF)); sh2.Offset(0.55);
    wuxm::GradientStop sh3; sh3.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x00, 0xFF, 0xFF, 0xFF)); sh3.Offset(1.0);
    sheenBrush.GradientStops().Append(sh1);
    sheenBrush.GradientStops().Append(sh2);
    sheenBrush.GradientStops().Append(sh3);
    topSheen.Background(sheenBrush);

    outGrid.Children().Append(topSheen);
    border.Child(outGrid);
}

wuxc::Border BuildHtcFlipDigitTile(FlipTileParts& outParts) {
    wuxc::Border tile;
    tile.Width(66.0);
    tile.Height(90.0);
    tile.CornerRadius(wux::CornerRadius{8, 8, 8, 8});
    tile.BorderThickness(wux::Thickness{1.2, 1.2, 1.2, 1.2});

    wuxm::LinearGradientBrush tileBorder;
    tileBorder.StartPoint(wf::Point{0.0f, 0.0f});
    tileBorder.EndPoint(wf::Point{0.0f, 1.0f});
    wuxm::GradientStop tb1; tb1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x68, 0xFF, 0xFF, 0xFF)); tb1.Offset(0.0);
    wuxm::GradientStop tb2; tb2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x20, 0xFF, 0xFF, 0xFF)); tb2.Offset(1.0);
    tileBorder.GradientStops().Append(tb1);
    tileBorder.GradientStops().Append(tb2);
    tile.BorderBrush(tileBorder);

    wuxm::LinearGradientBrush tileBg;
    tileBg.StartPoint(wf::Point{0.0f, 0.0f});
    tileBg.EndPoint(wf::Point{0.0f, 1.0f});
    wuxm::GradientStop bg1; bg1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xE8, 0x24, 0x29, 0x33)); bg1.Offset(0.0);
    wuxm::GradientStop bg2; bg2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xEC, 0x14, 0x18, 0x20)); bg2.Offset(0.5);
    wuxm::GradientStop bg3; bg3.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xE8, 0x1A, 0x1E, 0x26)); bg3.Offset(1.0);
    tileBg.GradientStops().Append(bg1);
    tileBg.GradientStops().Append(bg2);
    tileBg.GradientStops().Append(bg3);
    tile.Background(tileBg);

    wuxc::Grid g;

    auto makeDigitTb = []() {
        wuxc::TextBlock tb;
        tb.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
        tb.FontSize(58.0);
        tb.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        tb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xF8, 0xFA, 0xFC)));
        tb.HorizontalAlignment(wux::HorizontalAlignment::Center);
        tb.VerticalAlignment(wux::VerticalAlignment::Center);
        tb.Margin(wux::Thickness{0, 2, 0, 0});
        return tb;
    };

    // Static top half (clipped to Y: 0..45)
    wuxc::Grid topHalf;
    wuxm::RectangleGeometry topClip;
    topClip.Rect(wf::Rect{0.0f, 0.0f, 66.0f, 45.0f});
    topHalf.Clip(topClip);
    outParts.topTb = makeDigitTb();
    topHalf.Children().Append(outParts.topTb);

    // Static bottom half (clipped to Y: 45..90)
    wuxc::Grid botHalf;
    wuxm::RectangleGeometry botClip;
    botClip.Rect(wf::Rect{0.0f, 45.0f, 66.0f, 45.0f});
    botHalf.Clip(botClip);
    outParts.botTb = makeDigitTb();
    botHalf.Children().Append(outParts.botTb);

    // Animated folding flap (starts as top half, pivots around center crease Y=45)
    outParts.flapGrid = wuxc::Grid();
    outParts.flapGrid.Width(66.0);
    outParts.flapGrid.Height(90.0);
    wuxm::RectangleGeometry flapClip;
    flapClip.Rect(wf::Rect{0.0f, 0.0f, 66.0f, 45.0f});
    outParts.flapGrid.Clip(flapClip);
    outParts.flapGrid.Background(tileBg);
    outParts.flapTb = makeDigitTb();
    outParts.flapGrid.Children().Append(outParts.flapTb);
    outParts.flapProj = wuxm::PlaneProjection();
    outParts.flapProj.CenterOfRotationY(0.5);
    outParts.flapGrid.Projection(outParts.flapProj);
    outParts.flapGrid.Visibility(wux::Visibility::Collapsed);

    // Fold shadow overlay
    outParts.foldShadow = wuxc::Border();
    outParts.foldShadow.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x00, 0x00, 0x00)));
    outParts.foldShadow.Opacity(0.0);
    outParts.foldShadow.IsHitTestVisible(false);

    // Upper glossy sheen
    wuxc::Border halfSheen;
    halfSheen.Height(44.0);
    halfSheen.VerticalAlignment(wux::VerticalAlignment::Top);
    halfSheen.CornerRadius(wux::CornerRadius{7, 7, 2, 2});
    wuxm::LinearGradientBrush hsBrush;
    hsBrush.StartPoint(wf::Point{0.0f, 0.0f});
    hsBrush.EndPoint(wf::Point{0.0f, 1.0f});
    wuxm::GradientStop hs1; hs1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x2E, 0xFF, 0xFF, 0xFF)); hs1.Offset(0.0);
    wuxm::GradientStop hs2; hs2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x05, 0xFF, 0xFF, 0xFF)); hs2.Offset(1.0);
    hsBrush.GradientStops().Append(hs1);
    hsBrush.GradientStops().Append(hs2);
    halfSheen.Background(hsBrush);

    // Center horizontal flip crease
    wuxc::Border crease;
    crease.Height(2.0);
    crease.VerticalAlignment(wux::VerticalAlignment::Center);
    crease.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x95, 0x00, 0x00, 0x00)));

    // Left & right metallic flip hinges
    wuxc::Border leftHinge;
    leftHinge.Width(4.0);
    leftHinge.Height(14.0);
    leftHinge.CornerRadius(wux::CornerRadius{1.5, 1.5, 1.5, 1.5});
    leftHinge.HorizontalAlignment(wux::HorizontalAlignment::Left);
    leftHinge.VerticalAlignment(wux::VerticalAlignment::Center);
    leftHinge.Margin(wux::Thickness{-1, 0, 0, 0});
    leftHinge.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x52, 0x5B, 0x6B)));
    leftHinge.BorderThickness(wux::Thickness{0.5, 0.5, 0.5, 0.5});
    leftHinge.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x80, 0xFF, 0xFF, 0xFF)));

    wuxc::Border rightHinge;
    rightHinge.Width(4.0);
    rightHinge.Height(14.0);
    rightHinge.CornerRadius(wux::CornerRadius{1.5, 1.5, 1.5, 1.5});
    rightHinge.HorizontalAlignment(wux::HorizontalAlignment::Right);
    rightHinge.VerticalAlignment(wux::VerticalAlignment::Center);
    rightHinge.Margin(wux::Thickness{0, 0, -1, 0});
    rightHinge.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x52, 0x5B, 0x6B)));
    rightHinge.BorderThickness(wux::Thickness{0.5, 0.5, 0.5, 0.5});
    rightHinge.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x80, 0xFF, 0xFF, 0xFF)));

    g.Children().Append(topHalf);
    g.Children().Append(botHalf);
    g.Children().Append(outParts.flapGrid);
    g.Children().Append(outParts.foldShadow);
    g.Children().Append(halfSheen);
    g.Children().Append(crease);
    g.Children().Append(leftHinge);
    g.Children().Append(rightHinge);
    tile.Child(g);
    return tile;
}

std::wstring FormatTrackTitle(std::wstring s) {
    while (!s.empty() && (s.back() == L'\r' || s.back() == L'\n' || s.back() == L' ')) s.pop_back();
    auto slash = s.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
        s = s.substr(slash + 1);
    }
    auto dot = s.find_last_of(L'.');
    if (dot != std::wstring::npos) {
        s = s.substr(0, dot);
    }
    for (auto& ch : s) {
        if (ch == L'_') ch = L' ';
    }
    return s;
}

std::wstring ReadPlayingVideoTitle() {
    if (!g_loadedPath.empty()) return FormatTrackTitle(g_loadedPath);
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return FormatTrackTitle(g_videoPath);
}

bool ReadLocalMuteState() {
    if (g_liveAudioInit) return g_liveMute;
    return Wh_GetIntValue(UserScopedVal(L"lsvp_mute").c_str(), Wh_GetIntSetting(L"mute") != 0 ? 1 : 0) != 0;
}

void WriteLocalMuteState(bool muted) {
    g_liveMute = muted;
    g_liveAudioInit = true;
    Wh_SetIntValue(UserScopedVal(L"lsvp_mute").c_str(), muted ? 1 : 0);
    if (g_mediaPlayer) {
        try {
            g_mediaPlayer.IsMuted(g_cleanNoSound.load(std::memory_order_relaxed) ? true : muted);
        } catch (...) {}
    }
}

void WriteLocalVolumeState(int vol) {
    if (vol < 0) vol = 0;
    if (vol > 100) vol = 100;
    g_liveVolume = vol;
    g_liveAudioInit = true;
    Wh_SetIntValue(UserScopedVal(L"lsvp_volume").c_str(), vol);
    if (g_mediaPlayer) {
        try { g_mediaPlayer.Volume(static_cast<double>(vol) / 100.0); } catch (...) {}
    }
}

int ReadLocalVolumeState() {
    if (g_liveAudioInit) return g_liveVolume;
    int v = Wh_GetIntValue(UserScopedVal(L"lsvp_volume").c_str(), Wh_GetIntSetting(L"volume"));
    if (v < 0) v = 0;
    if (v > 100) v = 100;
    return v;
}

wuxmi::BitmapImage LoadBitmapFromModStorage(const std::wstring& iconName) {
    if (iconName.empty()) return nullptr;
    std::wstring path = GetModStorageFile((L"weather_icons\\" + iconName).c_str());
    if (path.empty()) return nullptr;
    auto ras = OpenFileAsRandomAccessStream(path);
    if (!ras) return nullptr;
    try {
        wuxmi::BitmapImage bmp;
        bmp.SetSource(ras);
        return bmp;
    } catch (...) {
        return nullptr;
    }
}

void ApplyVolumeUi(int vol) {
    if (vol < 0) vol = 0;
    if (vol > 100) vol = 100;
    double ratio = static_cast<double>(vol) / 100.0;
    if (g_clockVolumeFill) g_clockVolumeFill.Width(52.0 * ratio);
    if (g_clockVolumeThumb) g_clockVolumeThumb.Margin(wux::Thickness{42.0 * ratio, 0, 0, 0});
}

void UpdateMuteButtonUi(bool muted) {
    if (!g_clockMuteBtn) return;
    if (!g_muteUiInit || muted != g_lastMuteUi) {
        g_muteUiInit = true;
        g_lastMuteUi = muted;
        g_clockMuteBtn.Content(winrt::box_value(muted ? L"\uE74F" : L"\uE767"));
        g_clockMuteBtn.Foreground(wuxm::SolidColorBrush(
            muted ? winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xF8, 0x71, 0x71)
                  : winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));
    }
}

const wchar_t* ResolveLocaleName(const std::wstring& lang) {
    if (lang.empty() || _wcsicmp(lang.c_str(), L"auto") == 0) return LOCALE_NAME_USER_DEFAULT;
    if (_wcsicmp(lang.c_str(), L"zh") == 0) return L"zh-CN";
    return lang.c_str();
}

std::wstring GetActiveKeyboardLayoutCode() {
    HWND fg = GetForegroundWindow();
    DWORD tid = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    HKL hkl = GetKeyboardLayout(tid);
    if (!hkl) hkl = GetKeyboardLayout(0);
    LANGID lid = LOWORD(reinterpret_cast<UINT_PTR>(hkl));
    WORD prim = PRIMARYLANGID(lid);
    if (prim == LANG_RUSSIAN) return L"RU";
    if (prim == LANG_ENGLISH) return L"EN";
    if (prim == LANG_UKRAINIAN) return L"UK";
    if (prim == LANG_GERMAN) return L"DE";
    if (prim == LANG_FRENCH) return L"FR";
    if (prim == LANG_SPANISH) return L"ES";
    wchar_t iso[16]{};
    if (GetLocaleInfoW(MAKELCID(lid, SORT_DEFAULT), LOCALE_SISO639LANGNAME, iso, 16) > 0) {
        CharUpperW(iso);
        return iso;
    }
    return L"EN";
}

void WriteVideoCommand(const char* cmd) {
    if (cmd) QueuePlayerCommand(cmd);
}

void ReadVideoStatus(int64_t& outPosSec, int64_t& outDurSec, bool& outPaused) {
    outPosSec = 0;
    outDurSec = 0;
    outPaused = g_userPaused;
    if (!g_mediaPlayer || g_loadedPath.empty()) return;
    try {
        outPosSec = g_mediaPlayer.PlaybackSession().Position().count() / 10000000LL;
        outDurSec = g_mediaPlayer.PlaybackSession().NaturalDuration().count() / 10000000LL;
        if (outPosSec < 0) outPosSec = 0;
        if (outDurSec < 0) outDurSec = 0;
    } catch (...) {}
}

void UpdatePlayButtonUi(bool paused) {
    g_lastPausedUi = paused;
    if (!g_clockPlayBtn) return;
    g_clockPlayBtn.Content(winrt::box_value(paused ? L"\uE768" : L"\uE769"));
}

std::wstring FormatMediaDuration(int64_t sec) {
    if (sec < 0) sec = 0;
    wchar_t buf[32]{};
    if (sec >= 3600) {
        swprintf_s(buf, L"%02lld:%02lld:%02lld", sec / 3600, (sec % 3600) / 60, sec % 60);
    } else {
        swprintf_s(buf, L"%02lld:%02lld", sec / 60, sec % 60);
    }
    return buf;
}

void TriggerFlipAnimation(size_t tileIdx, const std::wstring& newD) {
    if (!g_clockFlipTiles || tileIdx >= g_clockFlipTiles->size()) return;
    FlipTileParts& parts = (*g_clockFlipTiles)[tileIdx];
    if (!parts.topTb || !parts.botTb || !parts.flapGrid || !parts.flapProj) return;
    std::wstring oldD = parts.currentText;
    parts.currentText = newD;
    if (oldD.empty()) {
        parts.topTb.Text(newD);
        parts.botTb.Text(newD);
        parts.flapGrid.Visibility(wux::Visibility::Collapsed);
        return;
    }
    if (parts.flipSb) {
        try { parts.flipSb.Stop(); } catch (...) {}
        parts.flipSb = nullptr;
    }
    try {
        parts.topTb.Text(newD);
        parts.botTb.Text(oldD);
        parts.flapTb.Text(oldD);
        wuxm::RectangleGeometry topClip;
        topClip.Rect(wf::Rect{0.0f, 0.0f, 66.0f, 45.0f});
        parts.flapGrid.Clip(topClip);
        parts.flapGrid.Visibility(wux::Visibility::Visible);

        wuxma::DoubleAnimation a1;
        a1.From(0.0);
        a1.To(-90.0);
        a1.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{1200000LL}));
        wuxma::SineEase e1;
        e1.EasingMode(wuxma::EasingMode::EaseIn);
        a1.EasingFunction(e1);

        wuxma::DoubleAnimation s1;
        s1.From(0.0);
        s1.To(0.45);
        s1.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{1200000LL}));

        wuxma::Storyboard sb1;
        wuxma::Storyboard::SetTarget(a1, parts.flapProj);
        wuxma::Storyboard::SetTargetProperty(a1, L"RotationX");
        wuxma::Storyboard::SetTarget(s1, parts.foldShadow);
        wuxma::Storyboard::SetTargetProperty(s1, L"Opacity");
        sb1.Children().Append(a1);
        sb1.Children().Append(s1);

        sb1.Completed([parts, tileIdx, newD](winrt::Windows::Foundation::IInspectable const&, winrt::Windows::Foundation::IInspectable const&) {
            try {
                parts.flapTb.Text(newD);
                wuxm::RectangleGeometry botClip;
                botClip.Rect(wf::Rect{0.0f, 45.0f, 66.0f, 45.0f});
                parts.flapGrid.Clip(botClip);

                wuxma::DoubleAnimation a2;
                a2.From(90.0);
                a2.To(0.0);
                a2.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{2400000LL}));
                wuxma::BackEase e2;
                e2.Amplitude(0.42);
                e2.EasingMode(wuxma::EasingMode::EaseOut);
                a2.EasingFunction(e2);

                wuxma::DoubleAnimation s2;
                s2.From(0.45);
                s2.To(0.0);
                s2.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{2400000LL}));

                wuxma::Storyboard sb2;
                wuxma::Storyboard::SetTarget(a2, parts.flapProj);
                wuxma::Storyboard::SetTargetProperty(a2, L"RotationX");
                wuxma::Storyboard::SetTarget(s2, parts.foldShadow);
                wuxma::Storyboard::SetTargetProperty(s2, L"Opacity");
                sb2.Children().Append(a2);
                sb2.Children().Append(s2);
                sb2.Completed([parts, tileIdx, newD](winrt::Windows::Foundation::IInspectable const&, winrt::Windows::Foundation::IInspectable const&) {
                    parts.botTb.Text(newD);
                    parts.flapGrid.Visibility(wux::Visibility::Collapsed);
                    if (g_clockFlipTiles && tileIdx < g_clockFlipTiles->size()) (*g_clockFlipTiles)[tileIdx].flipSb = nullptr;
                });
                if (g_clockFlipTiles && tileIdx < g_clockFlipTiles->size()) (*g_clockFlipTiles)[tileIdx].flipSb = sb2;
                sb2.Begin();
            } catch (...) {}
        });
        if (g_clockFlipTiles && tileIdx < g_clockFlipTiles->size()) (*g_clockFlipTiles)[tileIdx].flipSb = sb1;
        sb1.Begin();
    } catch (...) {
        parts.topTb.Text(newD);
        parts.botTb.Text(newD);
        parts.flapGrid.Visibility(wux::Visibility::Collapsed);
    }
}

wuxc::Border MakeGaussianGlow(double w, double h, winrt::Windows::UI::Color col, double peakAlpha, float blurRadius) {
    wuxc::Border host;
    host.Width(w);
    host.Height(h);
    host.IsHitTestVisible(false);
    try {
        auto compositor = wux::Hosting::ElementCompositionPreview::GetElementVisual(host).Compositor();
        auto sprite = compositor.CreateSpriteVisual();
        sprite.Size({static_cast<float>(w), static_cast<float>(h)});
        sprite.Offset({-2400.0f, 0.0f, 0.0f});

        auto shadow = compositor.CreateDropShadow();
        double clamped = (peakAlpha < 0.0 ? 0.0 : (peakAlpha > 1.0 ? 1.0 : peakAlpha));
        BYTE a = static_cast<BYTE>(clamped * 255.0);
        shadow.Color(winrt::Windows::UI::ColorHelper::FromArgb(a, col.R, col.G, col.B));
        shadow.BlurRadius(blurRadius);
        shadow.Offset({2400.0f, 0.0f, 0.0f});
        sprite.Shadow(shadow);

        wux::Hosting::ElementCompositionPreview::SetElementChildVisual(host, sprite);
    } catch (...) {}
    return host;
}

void UpdateAdaptiveGlassTint(bool force = false) {
    double t = 0.0;
    if (g_forceNightTint || g_hudHeroIconName == L"night.png") {
        t = 1.0;
    } else {
        SYSTEMTIME st{};
        GetLocalTime(&st);
        int curMin = static_cast<int>(st.wHour) * 60 + static_cast<int>(st.wMinute);
        int dawnStart = g_sunriseMin - 45;
        int dawnEnd = g_sunriseMin + 45;
        int duskStart = g_sunsetMin - 30;
        int duskEnd = g_sunsetMin + 60;
        if (curMin >= dawnEnd && curMin <= duskStart) {
            t = 0.0;
        } else if (curMin > duskStart && curMin < duskEnd) {
            t = static_cast<double>(curMin - duskStart) / static_cast<double>(duskEnd - duskStart);
        } else if (curMin > dawnStart && curMin < dawnEnd) {
            t = 1.0 - static_cast<double>(curMin - dawnStart) / static_cast<double>(dawnEnd - dawnStart);
        } else {
            t = 1.0;
        }
    }
    double diff = t - g_lastGlassNightFactor;
    if (diff < 0.0) diff = -diff;
    if (!force && diff < 0.01) return;
    g_lastGlassNightFactor = t;

    // Interpolate from Day rgba(255,255,255,0.08) to Night rgba(10,14,22,0.58)
    BYTE a = static_cast<BYTE>(20.0 + t * (148.0 - 20.0));
    BYTE r = static_cast<BYTE>(255.0 + t * (10.0 - 255.0));
    BYTE g = static_cast<BYTE>(255.0 + t * (14.0 - 255.0));
    BYTE b = static_cast<BYTE>(255.0 + t * (22.0 - 255.0));
    auto col = winrt::Windows::UI::ColorHelper::FromArgb(a, r, g, b);
    if (g_clockBorder) {
        g_clockBorder.Background(wuxm::SolidColorBrush(col));
    }
    if (g_hudBorder) {
        g_hudBorder.Background(wuxm::SolidColorBrush(col));
    }
}

int ParseFirstInt(const std::wstring& s) {
    size_t i = 0;
    while (i < s.size() && s[i] != L'-' && (s[i] < L'0' || s[i] > L'9')) i++;
    if (i >= s.size()) return 15;
    bool neg = (s[i] == L'-');
    if (neg) i++;
    if (i >= s.size() || s[i] < L'0' || s[i] > L'9') return 15;
    int val = 0;
    while (i < s.size() && s[i] >= L'0' && s[i] <= L'9') {
        val = val * 10 + (s[i] - L'0');
        i++;
    }
    return neg ? -val : val;
}

int ParseWindKmh(const std::wstring& s) {
    size_t bullet = s.find(L"\u2022");
    if (bullet != std::wstring::npos) {
        size_t i = bullet + 1;
        while (i < s.size() && (s[i] < L'0' || s[i] > L'9')) i++;
        if (i < s.size()) {
            int val = 0;
            while (i < s.size() && s[i] >= L'0' && s[i] <= L'9') {
                val = val * 10 + (s[i] - L'0');
                i++;
            }
            return val;
        }
    }
    size_t pos = s.find(L"km/h");
    if (pos == std::wstring::npos) pos = s.find(L"\u043A\u043C/\u0447");
    if (pos == std::wstring::npos) return 0;
    size_t end = pos;
    while (end > 0 && s[end - 1] == L' ') end--;
    size_t start = end;
    while (start > 0 && s[start - 1] >= L'0' && s[start - 1] <= L'9') start--;
    if (start == end) return 0;
    int val = 0;
    for (size_t i = start; i < end; i++) val = val * 10 + (s[i] - L'0');
    return val;
}

bool IsRainOrThunderIcon(const std::wstring& icon) {
    return icon.find(L"pouring") != std::wstring::npos ||
           icon.find(L"rainy") != std::wstring::npos ||
           icon.find(L"thunder") != std::wstring::npos;
}

bool IsSunnyOrClearIcon(const std::wstring& icon) {
    return icon.find(L"sunny") != std::wstring::npos ||
           icon.find(L"partlycloudy") != std::wstring::npos;
}

std::wstring ResolveRealWeatherScene(const std::wstring& iconName) {
    if (iconName.find(L"thunder") != std::wstring::npos) return L"scene:thunder";
    if (iconName.find(L"pouring") != std::wstring::npos || iconName.find(L"rainy") != std::wstring::npos) return L"scene:rain";
    if (iconName.find(L"snow") != std::wstring::npos || iconName.find(L"hail") != std::wstring::npos) return L"scene:snow";
    if (iconName.find(L"fog") != std::wstring::npos) return L"scene:fog";
    if (iconName.find(L"cloudy") != std::wstring::npos && iconName.find(L"partly") == std::wstring::npos) return L"scene:cloudy";
    if (iconName == L"night.png") return L"scene:night";
    SYSTEMTIME st{};
    GetLocalTime(&st);
    int curMin = static_cast<int>(st.wHour) * 60 + static_cast<int>(st.wMinute);
    if (curMin >= g_sunsetMin || curMin < g_sunriseMin) return L"scene:night";
    return L"scene:sunny";
}

void TriggerWeatherEffect(const std::wstring& iconName, bool isPulse = false, bool showRainbow = false,
                          bool windOverlay = false, bool coldOverlay = false, bool hotOverlay = false) {
    if (!g_hudAnimCanvas) return;
    try {
        if (g_hudWeatherSb) {
            g_hudWeatherSb.Stop();
            g_hudWeatherSb = nullptr;
        }
        if (g_hudHeroIcon) {
            g_hudHeroIcon.RenderTransform(nullptr);
        }
        g_hudAnimCanvas.Children().Clear();

        wuxma::Storyboard sb;
        std::wstring mode = iconName;
        if (mode.rfind(L"scene:", 0) != 0) {
            mode = ResolveRealWeatherScene(iconName);
        }
        Wh_Log(L"TriggerWeatherEffect start: icon=%s mode=%s pulse=%d", iconName.c_str(), mode.c_str(), isPulse ? 1 : 0);
        g_forceNightTint = (mode == L"scene:night");
        UpdateAdaptiveGlassTint(true);

        if (mode == L"scene:rain" || mode == L"scene:thunder") {
            bool isThunder = (mode == L"scene:thunder");
            const int dropCount = isPulse ? 10 : (isThunder ? 14 : 16);
            for (int i = 0; i < dropCount; i++) {
                double speedFactor = 0.65 + ((i * 37) % 10) * 0.075;
                double lenFactor = 0.75 + ((i * 23) % 9) * 0.12;
                double opPeak = 0.75 + ((i * 19) % 10) * 0.025;

                wuxs::Rectangle drop;
                drop.Width(2.2);
                drop.Height(20.0 * lenFactor);
                drop.RadiusX(1.1);
                drop.RadiusY(1.1);
                wuxm::LinearGradientBrush dropBrush;
                dropBrush.StartPoint(wf::Point{0.0f, 0.0f});
                dropBrush.EndPoint(wf::Point{0.0f, 1.0f});
                wuxm::GradientStop d1; d1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x20, 0x7D, 0xD3, 0xFC)); d1.Offset(0.0);
                wuxm::GradientStop d2; d2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xE0, 0xF2, 0xFE)); d2.Offset(1.0);
                dropBrush.GradientStops().Append(d1);
                dropBrush.GradientStops().Append(d2);
                drop.Fill(dropBrush);

                wuxm::RotateTransform rot;
                rot.Angle(-9.5);
                drop.RenderTransform(rot);
                double startX = 16.0 + ((i * 29) % 376);
                wuxc::Canvas::SetLeft(drop, startX);
                wuxc::Canvas::SetTop(drop, -24.0);
                g_hudAnimCanvas.Children().Append(drop);

                int64_t beginMs = ((i * 7) % 12) * 85;
                int64_t durMs = static_cast<int64_t>(560.0 / speedFactor);

                wuxma::DoubleAnimation fallY;
                fallY.From(-24.0); fallY.To(268.0);
                fallY.BeginTime(wf::TimeSpan{beginMs * 10000LL});
                fallY.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{durMs * 10000LL}));
                fallY.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(6.0));
                wuxma::Storyboard::SetTarget(fallY, drop);
                wuxma::Storyboard::SetTargetProperty(fallY, L"(Canvas.Top)");
                sb.Children().Append(fallY);

                wuxma::DoubleAnimation driftX;
                driftX.From(startX); driftX.To(startX + 42.0);
                driftX.BeginTime(wf::TimeSpan{beginMs * 10000LL});
                driftX.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{durMs * 10000LL}));
                driftX.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(6.0));
                wuxma::Storyboard::SetTarget(driftX, drop);
                wuxma::Storyboard::SetTargetProperty(driftX, L"(Canvas.Left)");
                sb.Children().Append(driftX);

                wuxma::DoubleAnimation fade;
                fade.From(opPeak); fade.To(0.0);
                fade.BeginTime(wf::TimeSpan{(beginMs + durMs / 2) * 10000LL});
                fade.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{(durMs / 2) * 10000LL}));
                fade.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(6.0));
                wuxma::Storyboard::SetTarget(fade, drop);
                wuxma::Storyboard::SetTargetProperty(fade, L"Opacity");
                sb.Children().Append(fade);
            }
            // LensDrops.kt: glass beads that gain weight & slip + bottom splash rings
            for (int d = 0; d < 6; d++) {
                wuxs::Ellipse bead;
                bead.Width(7.0); bead.Height(10.0);
                bead.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x50, 0xFF, 0xFF, 0xFF)));
                bead.Stroke(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xCC, 0xE0, 0xF2, 0xFE)));
                bead.StrokeThickness(1.2);
                double bx = 38.0 + d * 64.0;
                double by = 16.0 + (d % 3) * 24.0;
                wuxc::Canvas::SetLeft(bead, bx);
                wuxc::Canvas::SetTop(bead, by);
                g_hudAnimCanvas.Children().Append(bead);

                wuxma::DoubleAnimation slide;
                slide.From(by); slide.To(by + 125.0);
                slide.BeginTime(wf::TimeSpan{static_cast<int64_t>(d * 1800000LL)});
                slide.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{20000000LL}));
                wuxma::Storyboard::SetTarget(slide, bead);
                wuxma::Storyboard::SetTargetProperty(slide, L"(Canvas.Top)");
                sb.Children().Append(slide);

                wuxma::DoubleAnimation bf;
                bf.From(0.88); bf.To(0.0);
                bf.BeginTime(wf::TimeSpan{static_cast<int64_t>(d * 1800000LL + 13000000LL)});
                bf.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{7000000LL}));
                wuxma::Storyboard::SetTarget(bf, bead);
                wuxma::Storyboard::SetTargetProperty(bf, L"Opacity");
                sb.Children().Append(bf);
            }
            for (int sp = 0; sp < 4; sp++) {
                wuxs::Ellipse ring;
                ring.Width(10.0); ring.Height(5.0);
                ring.Opacity(0.0);
                ring.Stroke(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xCC, 0xE0, 0xF2, 0xFE)));
                ring.StrokeThickness(1.4);
                wuxc::Canvas::SetLeft(ring, 55.0 + sp * 88.0);
                wuxc::Canvas::SetTop(ring, 248.0);
                g_hudAnimCanvas.Children().Append(ring);

                wuxma::DoubleAnimation rw;
                rw.From(6.0); rw.To(22.0);
                rw.BeginTime(wf::TimeSpan{static_cast<int64_t>(sp * 2800000LL)});
                rw.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{4000000LL}));
                wuxma::Storyboard::SetTarget(rw, ring);
                wuxma::Storyboard::SetTargetProperty(rw, L"Width");
                sb.Children().Append(rw);

                wuxma::DoubleAnimation ro;
                ro.From(0.75); ro.To(0.0);
                ro.BeginTime(wf::TimeSpan{static_cast<int64_t>(sp * 2800000LL)});
                ro.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{4000000LL}));
                wuxma::Storyboard::SetTarget(ro, ring);
                wuxma::Storyboard::SetTargetProperty(ro, L"Opacity");
                sb.Children().Append(ro);
            }
            if (isThunder) {
                wuxs::Rectangle stormBg;
                stormBg.Width(kHtcCardWidth); stormBg.Height(kHtcCardHeight);
                stormBg.RadiusX(18.0); stormBg.RadiusY(18.0);
                stormBg.Opacity(0.42);
                stormBg.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x0B, 0x0F, 0x19)));
                g_hudAnimCanvas.Children().Append(stormBg);

                wuxma::DoubleAnimation stormOut;
                stormOut.From(0.42); stormOut.To(0.0);
                stormOut.BeginTime(wf::TimeSpan{70000000LL});
                stormOut.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{6000000LL}));
                wuxma::Storyboard::SetTarget(stormOut, stormBg);
                wuxma::Storyboard::SetTargetProperty(stormOut, L"Opacity");
                sb.Children().Append(stormOut);

                const double boltOffsets[3] = {235.0, 315.0, 190.0};
                const int64_t boltTimesMs[3] = {400, 2500, 4800};
                const int boltLimit = isPulse ? 1 : 3;
                for (int bi = 0; bi < boltLimit; bi++) {
                    double ox = boltOffsets[bi];
                    int64_t tMs = boltTimesMs[bi];

                    wuxc::Canvas boltGroup;
                    boltGroup.Width(kHtcCardWidth); boltGroup.Height(kHtcCardHeight);
                    boltGroup.Opacity(0.0);

                    const double segs[7][4] = {
                        {ox, 0.0, ox - 16.0, 44.0},
                        {ox - 16.0, 44.0, ox + 14.0, 50.0},
                        {ox + 14.0, 50.0, ox - 14.0, 118.0},
                        {ox - 14.0, 118.0, ox + 10.0, 152.0},
                        {ox + 10.0, 152.0, ox - 8.0, 232.0},
                        {ox + 14.0, 50.0, ox + 36.0, 112.0},
                        {ox - 14.0, 118.0, ox - 38.0, 174.0}
                    };
                    for (int si = 0; si < 7; si++) {
                        wuxs::Line glowLine;
                        glowLine.X1(segs[si][0]); glowLine.Y1(segs[si][1]);
                        glowLine.X2(segs[si][2]); glowLine.Y2(segs[si][3]);
                        glowLine.Stroke(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x80, 0x38, 0xBD, 0xF8)));
                        glowLine.StrokeThickness(10.0);
                        boltGroup.Children().Append(glowLine);

                        wuxs::Line coreLine;
                        coreLine.X1(segs[si][0]); coreLine.Y1(segs[si][1]);
                        coreLine.X2(segs[si][2]); coreLine.Y2(segs[si][3]);
                        coreLine.Stroke(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));
                        coreLine.StrokeThickness(3.0);
                        boltGroup.Children().Append(coreLine);
                    }
                    g_hudAnimCanvas.Children().Append(boltGroup);

                    wuxma::DoubleAnimation ba;
                    ba.From(0.0); ba.To(1.0); ba.AutoReverse(true);
                    ba.BeginTime(wf::TimeSpan{tMs * 10000LL});
                    ba.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{1400000LL}));
                    wuxma::Storyboard::SetTarget(ba, boltGroup);
                    wuxma::Storyboard::SetTargetProperty(ba, L"Opacity");
                    sb.Children().Append(ba);

                    wuxs::Rectangle flash;
                    flash.Width(kHtcCardWidth); flash.Height(kHtcCardHeight);
                    flash.RadiusX(18.0); flash.RadiusY(18.0);
                    flash.Opacity(0.0);
                    flash.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));
                    g_hudAnimCanvas.Children().Append(flash);

                    wuxma::DoubleAnimation fa;
                    fa.From(0.0); fa.To(0.36); fa.AutoReverse(true);
                    fa.BeginTime(wf::TimeSpan{tMs * 10000LL});
                    fa.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{1600000LL}));
                    wuxma::Storyboard::SetTarget(fa, flash);
                    wuxma::Storyboard::SetTargetProperty(fa, L"Opacity");
                    sb.Children().Append(fa);
                }
            }
        } else if (mode == L"scene:sunny") {
            if (g_hudHeroIcon) {
                wuxm::ScaleTransform st;
                st.CenterX(33.0); st.CenterY(33.0);
                g_hudHeroIcon.RenderTransform(st);
                for (const wchar_t* prop : {L"ScaleX", L"ScaleY"}) {
                    wuxma::DoubleAnimation sa;
                    sa.From(1.0); sa.To(1.10); sa.AutoReverse(true);
                    sa.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{18000000LL}));
                    sa.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(2.0));
                    wuxma::Storyboard::SetTarget(sa, st);
                    wuxma::Storyboard::SetTargetProperty(sa, prop);
                    sb.Children().Append(sa);
                }
            }
            wuxc::Border sunnyOverlay;
            sunnyOverlay.Width(kHtcCardWidth); sunnyOverlay.Height(kHtcCardHeight);
            sunnyOverlay.CornerRadius(wux::CornerRadius{18, 18, 18, 18});
            sunnyOverlay.Opacity(0.0);
            wuxm::LinearGradientBrush sg;
            sg.StartPoint(wf::Point{0.0f, 1.0f}); sg.EndPoint(wf::Point{1.0f, 0.0f});
            wuxm::GradientStop s1; s1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFB, 0x92, 0x3C)); s1.Offset(0.0);
            wuxm::GradientStop s2; s2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xB0, 0xFA, 0xCC, 0x15)); s2.Offset(0.5);
            wuxm::GradientStop s3; s3.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x00, 0xFB, 0x92, 0x3C)); s3.Offset(1.0);
            sg.GradientStops().Append(s1); sg.GradientStops().Append(s2); sg.GradientStops().Append(s3);
            sunnyOverlay.Background(sg);
            g_hudAnimCanvas.Children().Append(sunnyOverlay);

            wuxma::DoubleAnimation sf;
            sf.From(0.0); sf.To(0.16); sf.AutoReverse(true);
            wuxma::SineEase se; se.EasingMode(wuxma::EasingMode::EaseInOut);
            sf.EasingFunction(se);
            sf.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{37500000LL}));
            wuxma::Storyboard::SetTarget(sf, sunnyOverlay);
            wuxma::Storyboard::SetTargetProperty(sf, L"Opacity");
            sb.Children().Append(sf);
        } else if (mode == L"scene:windy") {
            for (int s = 0; s < 3; s++) {
                float baseY = static_cast<float>(55 + s * 65);
                wuxm::PathGeometry pg;
                wuxm::PathFigure pf;
                pf.StartPoint(wf::Point{0.0f, baseY});
                pf.IsClosed(false);
                wuxm::BezierSegment bz1;
                bz1.Point1(wf::Point{75.0f, baseY - 22.0f});
                bz1.Point2(wf::Point{145.0f, baseY + 20.0f});
                bz1.Point3(wf::Point{215.0f, baseY - 4.0f});
                wuxm::BezierSegment bz2;
                bz2.Point1(wf::Point{285.0f, baseY - 24.0f});
                bz2.Point2(wf::Point{355.0f, baseY + 18.0f});
                bz2.Point3(wf::Point{420.0f, baseY - 6.0f});
                pf.Segments().Append(bz1);
                pf.Segments().Append(bz2);
                pg.Figures().Append(pf);

                wuxm::LinearGradientBrush windStroke;
                windStroke.StartPoint(wf::Point{0.0f, 0.5f});
                windStroke.EndPoint(wf::Point{1.0f, 0.5f});
                wuxm::GradientStop ws0; ws0.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x00, 0xE2, 0xE8, 0xF0)); ws0.Offset(0.0);
                wuxm::GradientStop ws1; ws1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x75, 0xE2, 0xE8, 0xF0)); ws1.Offset(0.18);
                wuxm::GradientStop ws2; ws2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xB0, 0xF8, 0xFA, 0xFC)); ws2.Offset(0.5);
                wuxm::GradientStop ws3; ws3.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x75, 0xE2, 0xE8, 0xF0)); ws3.Offset(0.82);
                wuxm::GradientStop ws4; ws4.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x00, 0xE2, 0xE8, 0xF0)); ws4.Offset(1.0);
                windStroke.GradientStops().Append(ws0);
                windStroke.GradientStops().Append(ws1);
                windStroke.GradientStops().Append(ws2);
                windStroke.GradientStops().Append(ws3);
                windStroke.GradientStops().Append(ws4);

                wuxs::Path stream;
                stream.Data(pg);
                stream.Stroke(windStroke);
                stream.StrokeThickness(2.0);
                stream.StrokeStartLineCap(wuxm::PenLineCap::Round);
                stream.StrokeEndLineCap(wuxm::PenLineCap::Round);
                stream.Opacity(0.0);
                wuxc::Canvas::SetLeft(stream, -260.0);
                g_hudAnimCanvas.Children().Append(stream);

                wuxma::DoubleAnimation sx;
                sx.From(-260.0); sx.To(380.0);
                sx.BeginTime(wf::TimeSpan{static_cast<int64_t>(s * 11000000LL)});
                sx.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{32000000LL}));
                sx.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(2.0));
                wuxma::Storyboard::SetTarget(sx, stream);
                wuxma::Storyboard::SetTargetProperty(sx, L"(Canvas.Left)");
                sb.Children().Append(sx);

                wuxma::DoubleAnimation so;
                so.From(0.0); so.To(0.75); so.AutoReverse(true);
                so.BeginTime(wf::TimeSpan{static_cast<int64_t>(s * 11000000LL)});
                so.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{16000000LL}));
                so.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(2.0));
                wuxma::Storyboard::SetTarget(so, stream);
                wuxma::Storyboard::SetTargetProperty(so, L"Opacity");
                sb.Children().Append(so);
            }
            for (int i = 0; i < 16; i++) {
                wuxs::Ellipse mote;
                bool isLeaf = (i % 3 == 0);
                bool isYellowLeaf = (i % 6 == 3);
                mote.Width(isLeaf ? 9.0 : 4.5);
                mote.Height(isLeaf ? 4.0 : 2.8);
                mote.Fill(wuxm::SolidColorBrush(isLeaf
                    ? (isYellowLeaf
                        ? winrt::Windows::UI::ColorHelper::FromArgb(0xE0, 0xFD, 0xE0, 0x47)
                        : winrt::Windows::UI::ColorHelper::FromArgb(0xE0, 0x86, 0xEF, 0xAC))
                    : winrt::Windows::UI::ColorHelper::FromArgb(0xC8, 0xFF, 0xFF, 0xFF)));
                double sy = 20.0 + ((i * 15) % 210);
                wuxc::Canvas::SetLeft(mote, -20.0);
                wuxc::Canvas::SetTop(mote, sy);
                g_hudAnimCanvas.Children().Append(mote);

                int64_t bMs = (i % 6) * 450;
                wuxma::DoubleAnimation wx;
                wx.From(-20.0); wx.To(425.0);
                wx.BeginTime(wf::TimeSpan{bMs * 10000LL});
                wx.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{static_cast<int64_t>((1600 + (i % 4) * 250) * 10000LL)}));
                wx.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(2.0));
                wuxma::Storyboard::SetTarget(wx, mote);
                wuxma::Storyboard::SetTargetProperty(wx, L"(Canvas.Left)");
                sb.Children().Append(wx);

                wuxma::DoubleAnimation wy;
                wy.From(sy); wy.To(sy + ((i % 2 == 0) ? -22.0 : 22.0));
                wy.AutoReverse(true);
                wuxma::SineEase waveEase;
                waveEase.EasingMode(wuxma::EasingMode::EaseInOut);
                wy.EasingFunction(waveEase);
                wy.BeginTime(wf::TimeSpan{bMs * 10000LL});
                wy.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{9000000LL}));
                wy.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(4.0));
                wuxma::Storyboard::SetTarget(wy, mote);
                wuxma::Storyboard::SetTargetProperty(wy, L"(Canvas.Top)");
                sb.Children().Append(wy);
            }
        } else if (mode == L"scene:fog") {
            wuxc::Border bottomVeil;
            bottomVeil.Width(kHtcCardWidth); bottomVeil.Height(150.0);
            bottomVeil.Opacity(0.0);
            wuxm::LinearGradientBrush bv;
            bv.StartPoint(wf::Point{0.5f, 1.0f}); bv.EndPoint(wf::Point{0.5f, 0.0f});
            wuxm::GradientStop b1; b1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x66, 0xCB, 0xD5, 0xE1)); b1.Offset(0.0);
            wuxm::GradientStop b2; b2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x28, 0xCB, 0xD5, 0xE1)); b2.Offset(0.55);
            wuxm::GradientStop b3; b3.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x00, 0xCB, 0xD5, 0xE1)); b3.Offset(1.0);
            bv.GradientStops().Append(b1); bv.GradientStops().Append(b2); bv.GradientStops().Append(b3);
            bottomVeil.Background(bv);
            wuxc::Canvas::SetLeft(bottomVeil, 0.0);
            wuxc::Canvas::SetTop(bottomVeil, kHtcCardHeight - 150.0);
            g_hudAnimCanvas.Children().Append(bottomVeil);

            wuxma::DoubleAnimation bf;
            bf.From(0.0); bf.To(0.95); bf.AutoReverse(true);
            bf.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{38000000LL}));
            wuxma::Storyboard::SetTarget(bf, bottomVeil);
            wuxma::Storyboard::SetTargetProperty(bf, L"Opacity");
            sb.Children().Append(bf);

            for (int c = 0; c < 4; c++) {
                bool isUpper = (c % 2 == 0);
                auto col = isUpper
                    ? winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x94, 0xA3, 0xB8)
                    : winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x64, 0x74, 0x8B);
                auto mist = MakeGaussianGlow(260.0, 110.0, col, isUpper ? 0.72 : 0.78, 65.0f);
                mist.Opacity(0.0);
                double startX = (c % 2 == 0) ? -240.0 : 340.0;
                double endX = (c % 2 == 0) ? 340.0 : -240.0;
                wuxc::Canvas::SetLeft(mist, startX);
                wuxc::Canvas::SetTop(mist, 80.0 + c * 32.0);
                g_hudAnimCanvas.Children().Append(mist);

                int64_t durMs = 7500 + c * 1000;
                wuxma::DoubleAnimation drift;
                drift.From(startX); drift.To(endX);
                drift.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{durMs * 10000LL}));
                wuxma::Storyboard::SetTarget(drift, mist);
                wuxma::Storyboard::SetTargetProperty(drift, L"(Canvas.Left)");
                sb.Children().Append(drift);

                wuxma::DoubleAnimation mf;
                mf.From(0.0); mf.To(isUpper ? 0.78 : 0.85); mf.AutoReverse(true);
                mf.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{(durMs / 2) * 10000LL}));
                wuxma::Storyboard::SetTarget(mf, mist);
                wuxma::Storyboard::SetTargetProperty(mf, L"Opacity");
                sb.Children().Append(mf);
            }
        } else if (mode == L"scene:snow") {
            for (int i = 0; i < 26; i++) {
                wuxs::Ellipse flake;
                bool fg = (i % 3 == 0);
                double sz = fg ? 4.5 : 8.0;
                flake.Width(sz); flake.Height(sz);
                flake.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(fg ? 0xFF : 0x90, 0xFF, 0xFF, 0xFF)));
                double startX = 16.0 + ((i * 19) % 372);
                wuxc::Canvas::SetLeft(flake, startX);
                wuxc::Canvas::SetTop(flake, -14.0);
                g_hudAnimCanvas.Children().Append(flake);

                int64_t beginTicks = static_cast<int64_t>((i % 7) * 3500000LL);
                wuxma::DoubleAnimation fall;
                fall.From(-14.0); fall.To(268.0);
                fall.BeginTime(wf::TimeSpan{beginTicks});
                fall.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{28000000LL}));
                fall.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(2.0));
                wuxma::Storyboard::SetTarget(fall, flake);
                wuxma::Storyboard::SetTargetProperty(fall, L"(Canvas.Top)");
                sb.Children().Append(fall);

                wuxma::DoubleAnimation sway;
                sway.From(startX); sway.To(startX + ((i % 2 == 0) ? 20.0 : -20.0));
                sway.AutoReverse(true);
                sway.BeginTime(wf::TimeSpan{beginTicks});
                sway.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{14000000LL}));
                sway.RepeatBehavior(wuxma::RepeatBehaviorHelper::FromCount(2.0));
                wuxma::Storyboard::SetTarget(sway, flake);
                wuxma::Storyboard::SetTargetProperty(sway, L"(Canvas.Left)");
                sb.Children().Append(sway);
            }
        } else if (mode == L"scene:hot") {
            for (int w = 0; w < 2; w++) {
                auto sunWave = MakeGaussianGlow(220.0, 200.0, winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFE, 0xF0, 0x8A), w == 0 ? 0.55 : 0.35, 70.0f);
                sunWave.Opacity(0.0);
                wuxc::Canvas::SetLeft(sunWave, -220.0);
                wuxc::Canvas::SetTop(sunWave, 10.0);
                g_hudAnimCanvas.Children().Append(sunWave);

                int64_t bMs = w * 2800LL;
                wuxma::DoubleAnimation sx;
                sx.From(-220.0); sx.To(380.0);
                sx.BeginTime(wf::TimeSpan{bMs * 10000LL});
                sx.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{44000000LL}));
                wuxma::Storyboard::SetTarget(sx, sunWave);
                wuxma::Storyboard::SetTargetProperty(sx, L"(Canvas.Left)");
                sb.Children().Append(sx);

                wuxma::DoubleAnimation so;
                so.From(0.0); so.To(0.85); so.AutoReverse(true);
                so.BeginTime(wf::TimeSpan{bMs * 10000LL});
                so.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{22000000LL}));
                wuxma::Storyboard::SetTarget(so, sunWave);
                wuxma::Storyboard::SetTargetProperty(so, L"Opacity");
                sb.Children().Append(so);
            }
            for (int b = 0; b < 3; b++) {
                double bsz = 26.0 + b * 14.0;
                auto orb = MakeGaussianGlow(bsz, bsz, winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF), 0.45, 36.0f);
                orb.Opacity(0.0);
                wuxc::Canvas::SetLeft(orb, 40.0 + b * 45.0);
                wuxc::Canvas::SetTop(orb, 28.0 + b * 32.0);
                g_hudAnimCanvas.Children().Append(orb);

                wuxma::DoubleAnimation bx;
                bx.From(40.0 + b * 45.0); bx.To(260.0 + b * 35.0);
                bx.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{70000000LL}));
                wuxma::Storyboard::SetTarget(bx, orb);
                wuxma::Storyboard::SetTargetProperty(bx, L"(Canvas.Left)");
                sb.Children().Append(bx);

                wuxma::DoubleAnimation bo;
                bo.From(0.0); bo.To(0.70); bo.AutoReverse(true);
                bo.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{35000000LL}));
                wuxma::Storyboard::SetTarget(bo, orb);
                wuxma::Storyboard::SetTargetProperty(bo, L"Opacity");
                sb.Children().Append(bo);
            }
        } else if (mode == L"scene:cold") {
            // Frosted ice rim + crystalline corner feathers (7.8s duration)
            wuxc::Canvas frostLayer;
            frostLayer.Width(kHtcCardWidth); frostLayer.Height(kHtcCardHeight);
            frostLayer.Opacity(0.0);

            wuxc::Border frost;
            frost.Width(kHtcCardWidth); frost.Height(kHtcCardHeight);
            frost.CornerRadius(wux::CornerRadius{18, 18, 18, 18});
            frost.BorderThickness(wux::Thickness{10, 10, 10, 10});
            frost.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x90, 0xBA, 0xE6, 0xFD)));
            frostLayer.Children().Append(frost);

            auto addCornerFrost = [&](double cx, double cy, double sx, double sy) {
                auto glow = MakeGaussianGlow(95.0, 95.0, winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xBA, 0xE6, 0xFD), 0.38, 32.0f);
                wuxc::Canvas::SetLeft(glow, cx - 47.5);
                wuxc::Canvas::SetTop(glow, cy - 47.5);
                frostLayer.Children().Append(glow);

                // Three crystalline spines + frost chevrons radiating from corner
                const double angles[3][2] = {{1.0, 0.25}, {0.72, 0.72}, {0.25, 1.0}};
                const double lens[3] = {54.0, 68.0, 48.0};
                for (int k = 0; k < 3; k++) {
                    double ux = angles[k][0] * sx;
                    double uy = angles[k][1] * sy;
                    double len = lens[k];
                    wuxm::PointCollection spPts;
                    spPts.Append(wf::Point{static_cast<float>(cx), static_cast<float>(cy)});
                    spPts.Append(wf::Point{static_cast<float>(cx + ux * len), static_cast<float>(cy + uy * len)});
                    wuxs::Polyline spine;
                    spine.Points(spPts);
                    spine.Stroke(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xCC, 0xE0, 0xF2, 0xFE)));
                    spine.StrokeThickness(1.4);
                    frostLayer.Children().Append(spine);

                    for (int b = 1; b <= 2; b++) {
                        double frac = b * 0.34;
                        double bx = cx + ux * len * frac;
                        double by = cy + uy * len * frac;
                        double px = -uy * 11.0;
                        double py = ux * 11.0;
                        wuxm::PointCollection chPts;
                        chPts.Append(wf::Point{static_cast<float>(bx + px + ux * 8.0), static_cast<float>(by + py + uy * 8.0)});
                        chPts.Append(wf::Point{static_cast<float>(bx), static_cast<float>(by)});
                        chPts.Append(wf::Point{static_cast<float>(bx - px + ux * 8.0), static_cast<float>(by - py + uy * 8.0)});
                        wuxs::Polyline chev;
                        chev.Points(chPts);
                        chev.Stroke(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xA8, 0xBA, 0xE6, 0xFD)));
                        chev.StrokeThickness(1.1);
                        frostLayer.Children().Append(chev);
                    }
                }
            };
            addCornerFrost(8.0, 8.0, 1.0, 1.0);
            addCornerFrost(kHtcCardWidth - 8.0, 8.0, -1.0, 1.0);
            addCornerFrost(8.0, kHtcCardHeight - 8.0, 1.0, -1.0);
            addCornerFrost(kHtcCardWidth - 8.0, kHtcCardHeight - 8.0, -1.0, -1.0);

            g_hudAnimCanvas.Children().Append(frostLayer);

            wuxma::DoubleAnimationUsingKeyFrames fKf;
            auto addFrostKf = [&](int64_t ms, double val) {
                wuxma::LinearDoubleKeyFrame k;
                k.KeyTime(wuxma::KeyTimeHelper::FromTimeSpan(wf::TimeSpan{ms * 10000LL}));
                k.Value(val);
                fKf.KeyFrames().Append(k);
            };
            addFrostKf(0, 0.0);
            addFrostKf(800, 0.95);
            addFrostKf(6700, 0.95);
            addFrostKf(7800, 0.0);
            wuxma::Storyboard::SetTarget(fKf, frostLayer);
            wuxma::Storyboard::SetTargetProperty(fKf, L"Opacity");
            sb.Children().Append(fKf);
        } else if (mode == L"scene:night") {
            // Twinkling stars + shooting meteor
            for (int s = 0; s < 18; s++) {
                wuxs::Ellipse star;
                star.Width(3.5); star.Height(3.5);
                star.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));
                star.Opacity(0.25);
                wuxc::Canvas::SetLeft(star, 20.0 + ((s * 31) % 368));
                wuxc::Canvas::SetTop(star, 12.0 + ((s * 17) % 140));
                g_hudAnimCanvas.Children().Append(star);

                wuxma::DoubleAnimation tw;
                tw.From(0.15); tw.To(1.0); tw.AutoReverse(true);
                tw.BeginTime(wf::TimeSpan{static_cast<int64_t>((s % 6) * 2200000LL)});
                tw.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{static_cast<int64_t>(4500000LL + (s % 4) * 1200000LL)}));
                tw.RepeatBehavior(wuxma::RepeatBehaviorHelper::Forever());
                wuxma::Storyboard::SetTarget(tw, star);
                wuxma::Storyboard::SetTargetProperty(tw, L"Opacity");
                sb.Children().Append(tw);
            }
            wuxs::Rectangle meteor;
            meteor.Width(54.0); meteor.Height(2.8);
            meteor.Opacity(0.0);
            wuxm::RotateTransform mr; mr.Angle(22.0);
            meteor.RenderTransform(mr);
            meteor.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));
            wuxc::Canvas::SetLeft(meteor, 120.0);
            wuxc::Canvas::SetTop(meteor, 10.0);
            g_hudAnimCanvas.Children().Append(meteor);

            wuxma::DoubleAnimation mx; mx.From(120.0); mx.To(360.0);
            mx.BeginTime(wf::TimeSpan{3000000LL}); mx.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{4500000LL}));
            wuxma::Storyboard::SetTarget(mx, meteor); wuxma::Storyboard::SetTargetProperty(mx, L"(Canvas.Left)");
            sb.Children().Append(mx);

            wuxma::DoubleAnimation my; my.From(10.0); my.To(110.0);
            my.BeginTime(wf::TimeSpan{3000000LL}); my.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{4500000LL}));
            wuxma::Storyboard::SetTarget(my, meteor); wuxma::Storyboard::SetTargetProperty(my, L"(Canvas.Top)");
            sb.Children().Append(my);

            wuxma::DoubleAnimation mo; mo.From(0.0); mo.To(1.0); mo.AutoReverse(true);
            mo.BeginTime(wf::TimeSpan{3000000LL}); mo.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{2250000LL}));
            wuxma::Storyboard::SetTarget(mo, meteor); wuxma::Storyboard::SetTargetProperty(mo, L"Opacity");
            sb.Children().Append(mo);
        } else {
            // scene:cloudy - 3 bright drifting Gaussian clouds (swapped from fog)
            for (int c = 0; c < 3; c++) {
                auto cloud = MakeGaussianGlow(240.0, 95.0, winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xE2, 0xE8, 0xF0), 0.70, 65.0f);
                cloud.Opacity(0.0);
                double startX = (c % 2 == 0) ? -220.0 : 320.0;
                double endX = (c % 2 == 0) ? 320.0 : -220.0;
                wuxc::Canvas::SetLeft(cloud, startX);
                wuxc::Canvas::SetTop(cloud, 18.0 + c * 54.0);
                g_hudAnimCanvas.Children().Append(cloud);

                wuxma::DoubleAnimation drift;
                drift.From(startX); drift.To(endX);
                drift.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{static_cast<int64_t>((7500 + c * 800) * 10000LL)}));
                wuxma::Storyboard::SetTarget(drift, cloud);
                wuxma::Storyboard::SetTargetProperty(drift, L"(Canvas.Left)");
                sb.Children().Append(drift);

                wuxma::DoubleAnimation fade;
                fade.From(0.0); fade.To(0.92); fade.AutoReverse(true);
                fade.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{static_cast<int64_t>((3750 + c * 400) * 10000LL)}));
                wuxma::Storyboard::SetTarget(fade, cloud);
                wuxma::Storyboard::SetTargetProperty(fade, L"Opacity");
                sb.Children().Append(fade);
            }
        }

        if (showRainbow && mode == L"scene:sunny") {
            wuxc::Border rainbow;
            rainbow.Width(280.0); rainbow.Height(140.0);
            rainbow.CornerRadius(wux::CornerRadius{140, 140, 0, 0});
            rainbow.BorderThickness(wux::Thickness{14, 14, 14, 0});
            rainbow.Opacity(0.0);
            wuxm::LinearGradientBrush rb;
            rb.StartPoint(wf::Point{0.0f, 0.0f}); rb.EndPoint(wf::Point{1.0f, 1.0f});
            wuxm::GradientStop r1; r1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x45, 0xF8, 0x71, 0x71)); r1.Offset(0.0);
            wuxm::GradientStop r2; r2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x45, 0xFA, 0xCC, 0x15)); r2.Offset(0.33);
            wuxm::GradientStop r3; r3.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x45, 0x4A, 0xDE, 0x80)); r3.Offset(0.66);
            wuxm::GradientStop r4; r4.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x45, 0x60, 0xA5, 0xFA)); r4.Offset(1.0);
            rb.GradientStops().Append(r1); rb.GradientStops().Append(r2); rb.GradientStops().Append(r3); rb.GradientStops().Append(r4);
            rainbow.BorderBrush(rb);
            wuxc::Canvas::SetLeft(rainbow, 65.0);
            wuxc::Canvas::SetTop(rainbow, 36.0);
            g_hudAnimCanvas.Children().Append(rainbow);

            wuxma::DoubleAnimation rba;
            rba.From(0.0); rba.To(0.85); rba.AutoReverse(true);
            rba.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{26000000LL}));
            wuxma::Storyboard::SetTarget(rba, rainbow);
            wuxma::Storyboard::SetTargetProperty(rba, L"Opacity");
            sb.Children().Append(rba);
        }

        if (windOverlay && mode != L"scene:windy") {
            for (int s = 0; s < 2; s++) {
                float baseY = static_cast<float>(70 + s * 95);
                wuxm::PathGeometry pg;
                wuxm::PathFigure pf;
                pf.StartPoint(wf::Point{0.0f, baseY});
                pf.IsClosed(false);
                wuxm::BezierSegment bz1;
                bz1.Point1(wf::Point{75.0f, baseY - 22.0f});
                bz1.Point2(wf::Point{145.0f, baseY + 20.0f});
                bz1.Point3(wf::Point{215.0f, baseY - 4.0f});
                wuxm::BezierSegment bz2;
                bz2.Point1(wf::Point{285.0f, baseY - 24.0f});
                bz2.Point2(wf::Point{355.0f, baseY + 18.0f});
                bz2.Point3(wf::Point{420.0f, baseY - 6.0f});
                pf.Segments().Append(bz1);
                pf.Segments().Append(bz2);
                pg.Figures().Append(pf);

                wuxm::LinearGradientBrush windStroke;
                windStroke.StartPoint(wf::Point{0.0f, 0.5f});
                windStroke.EndPoint(wf::Point{1.0f, 0.5f});
                wuxm::GradientStop ws0; ws0.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x00, 0xE2, 0xE8, 0xF0)); ws0.Offset(0.0);
                wuxm::GradientStop ws1; ws1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x60, 0xE2, 0xE8, 0xF0)); ws1.Offset(0.18);
                wuxm::GradientStop ws2; ws2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x90, 0xF8, 0xFA, 0xFC)); ws2.Offset(0.5);
                wuxm::GradientStop ws3; ws3.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x60, 0xE2, 0xE8, 0xF0)); ws3.Offset(0.82);
                wuxm::GradientStop ws4; ws4.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x00, 0xE2, 0xE8, 0xF0)); ws4.Offset(1.0);
                windStroke.GradientStops().Append(ws0);
                windStroke.GradientStops().Append(ws1);
                windStroke.GradientStops().Append(ws2);
                windStroke.GradientStops().Append(ws3);
                windStroke.GradientStops().Append(ws4);

                wuxs::Path wLine;
                wLine.Data(pg);
                wLine.Stroke(windStroke);
                wLine.StrokeThickness(1.8);
                wLine.StrokeStartLineCap(wuxm::PenLineCap::Round);
                wLine.StrokeEndLineCap(wuxm::PenLineCap::Round);
                wLine.Opacity(0.0);
                wuxc::Canvas::SetLeft(wLine, -260.0);
                g_hudAnimCanvas.Children().Append(wLine);

                wuxma::DoubleAnimation wx;
                wx.From(-260.0); wx.To(380.0);
                wx.BeginTime(wf::TimeSpan{static_cast<int64_t>(s * 12000000LL)});
                wx.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{30000000LL}));
                wuxma::Storyboard::SetTarget(wx, wLine);
                wuxma::Storyboard::SetTargetProperty(wx, L"(Canvas.Left)");
                sb.Children().Append(wx);

                wuxma::DoubleAnimation wo;
                wo.From(0.0); wo.To(0.75); wo.AutoReverse(true);
                wo.BeginTime(wf::TimeSpan{static_cast<int64_t>(s * 12000000LL)});
                wo.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{15000000LL}));
                wuxma::Storyboard::SetTarget(wo, wLine);
                wuxma::Storyboard::SetTargetProperty(wo, L"Opacity");
                sb.Children().Append(wo);
            }
        }

        if (coldOverlay && mode != L"scene:cold") {
            wuxc::Border coldRim;
            coldRim.Width(kHtcCardWidth); coldRim.Height(kHtcCardHeight);
            coldRim.CornerRadius(wux::CornerRadius{18, 18, 18, 18});
            coldRim.BorderThickness(wux::Thickness{8, 8, 8, 8});
            coldRim.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x68, 0xBA, 0xE6, 0xFD)));
            coldRim.Opacity(0.0);
            g_hudAnimCanvas.Children().Append(coldRim);

            wuxma::DoubleAnimation cr;
            cr.From(0.0); cr.To(0.75); cr.AutoReverse(true);
            cr.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{34000000LL}));
            wuxma::Storyboard::SetTarget(cr, coldRim);
            wuxma::Storyboard::SetTargetProperty(cr, L"Opacity");
            sb.Children().Append(cr);
        } else if (hotOverlay && mode != L"scene:hot") {
            wuxs::Rectangle hotTint;
            hotTint.Width(kHtcCardWidth); hotTint.Height(kHtcCardHeight);
            hotTint.RadiusX(18.0); hotTint.RadiusY(18.0);
            hotTint.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFB, 0x92, 0x3C)));
            hotTint.Opacity(0.0);
            g_hudAnimCanvas.Children().Append(hotTint);

            wuxma::DoubleAnimation ht;
            ht.From(0.0); ht.To(0.12); ht.AutoReverse(true);
            ht.Duration(wux::DurationHelper::FromTimeSpan(wf::TimeSpan{32000000LL}));
            wuxma::Storyboard::SetTarget(ht, hotTint);
            wuxma::Storyboard::SetTargetProperty(ht, L"Opacity");
            sb.Children().Append(ht);
        }

        g_hudWeatherSb = sb;
        sb.Begin();
        Wh_Log(L"TriggerWeatherEffect sb.Begin() ok (%u anims)", sb.Children().Size());
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"TriggerWeatherEffect WinRT error: 0x%08X %s", e.code().value, e.message().c_str());
    } catch (...) {
        Wh_Log(L"TriggerWeatherEffect unknown exception");
    }
}

void UpdateClockValues(const std::wstring& dateLang, const std::wstring& footerText) {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    int curMinKey = st.wDay * 1440 + st.wHour * 60 + st.wMinute;
    if (curMinKey != g_lastMinute) {
        g_lastMinute = curMinKey;
        if (g_clockFlipTiles && g_clockFlipTiles->size() == 4) {
            wchar_t vals[4]{
                static_cast<wchar_t>(L'0' + (st.wHour / 10)),
                static_cast<wchar_t>(L'0' + (st.wHour % 10)),
                static_cast<wchar_t>(L'0' + (st.wMinute / 10)),
                static_cast<wchar_t>(L'0' + (st.wMinute % 10))
            };
            for (int i = 0; i < 4; i++) {
                wchar_t d[2]{vals[i], 0};
                if ((*g_clockFlipTiles)[i].currentText != d) {
                    TriggerFlipAnimation(i, d);
                }
            }
        }
        if (g_clockDateTb) {
            wchar_t dateBuf[64]{};
            const wchar_t* loc = ResolveLocaleName(dateLang);
            if (GetDateFormatEx(loc, 0, &st, L"dddd  '\u2022'  MMM d", dateBuf, 64, nullptr) > 0) {
                CharUpperW(dateBuf);
            } else {
                swprintf_s(dateBuf, L"%04d-%02d-%02d", st.wYear, st.wMonth, st.wDay);
            }
            g_clockDateTb.Text(dateBuf);
        }
    }
    if (g_clockLayoutTb) {
        std::wstring lay = GetActiveKeyboardLayoutCode();
        if (lay != g_lastLayoutUi) {
            g_lastLayoutUi = lay;
            g_clockLayoutTb.Text(lay);
        }
    }
    if (g_clockCapsBadge) {
        bool capsOn = (GetKeyState(VK_CAPITAL) & 1) != 0;
        if (!g_capsUiInit || capsOn != g_lastCapsUi) {
            g_capsUiInit = true;
            g_lastCapsUi = capsOn;
            if (capsOn) {
                g_clockCapsBadge.Visibility(wux::Visibility::Visible);
                g_clockCapsBadge.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x59, 0xB4, 0x32, 0x32)));
                g_clockCapsBadge.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xA0, 0xFF, 0x55, 0x55)));
            } else {
                g_clockCapsBadge.Visibility(wux::Visibility::Collapsed);
            }
        }
    }
    if (g_clockFooterTb) {
        g_clockFooterTb.Text(footerText);
        g_clockFooterTb.Visibility(footerText.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
    }
    ULONGLONG now = GetTickCount64();
    if (g_clockMediaPill && g_clockMediaTb && (g_lastMediaTick == 0 || now - g_lastMediaTick >= 800)) {
        g_lastMediaTick = now;
        std::wstring title = ReadPlayingVideoTitle();
        int64_t posSec = 0, durSec = 0;
        bool paused = false;
        ReadVideoStatus(posSec, durSec, paused);
        g_lastDurSec = durSec;
        UpdatePlayButtonUi(paused);
        UpdateMuteButtonUi(ReadLocalMuteState());

        if (title.empty()) {
            g_clockMediaPill.Visibility(wux::Visibility::Collapsed);
        } else {
            std::wstring timeStr = FormatMediaDuration(posSec) + L" / " + FormatMediaDuration(durSec);
            g_clockMediaTb.Text(title + L"  \u2022  " + timeStr);
            g_clockMediaPill.Visibility(wux::Visibility::Visible);
        }
        if (g_clockProgressFill) {
            double ratio = (durSec > 0) ? (static_cast<double>(posSec) / static_cast<double>(durSec)) : 0.0;
            if (ratio < 0.0) ratio = 0.0;
            if (ratio > 1.0) ratio = 1.0;
            g_clockProgressFill.Width(186.0 * ratio);
        }
        ApplyVolumeUi(ReadLocalVolumeState());
    }
}

void EnsureClockAttached(wux::UIElement const& content, bool showClock, bool swapWidgets, bool topWidgets, const std::wstring& dateLang, const std::wstring& footerText) {
    if (!showClock) {
        if (g_clockBorder) g_clockBorder.Visibility(wux::Visibility::Collapsed);
        return;
    }
    if (!g_clockBorder) {
        g_clockBorder = wuxc::Border();
        g_clockBorder.Name(kClockCardName);
        g_clockBorder.HorizontalAlignment(wux::HorizontalAlignment::Left);
        g_clockBorder.VerticalAlignment(wux::VerticalAlignment::Bottom);
        g_clockBorder.Margin(wux::Thickness{32, 0, 0, 32});

        wuxc::Grid rootGrid;
        ApplyThickGlassShell(g_clockBorder, rootGrid);
        g_clockBorder.IsHitTestVisible(true);

        wuxc::StackPanel sp;
        sp.Padding(wux::Thickness{18, 10, 18, 10});
        sp.Spacing(7);
        sp.VerticalAlignment(wux::VerticalAlignment::Center);

        // Top status row: [DATE on left]   [EN] [CAPS] on right
        wuxc::Grid topRow;
        topRow.Width(366.0);
        wuxc::ColumnDefinition tColDate, tColBadges;
        tColDate.Width(wux::GridLength{1.0, wux::GridUnitType::Star});
        tColBadges.Width(wux::GridLength{0.0, wux::GridUnitType::Auto});
        topRow.ColumnDefinitions().Append(tColDate);
        topRow.ColumnDefinitions().Append(tColBadges);

        g_clockDateTb = wuxc::TextBlock();
        g_clockDateTb.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
        g_clockDateTb.FontSize(12.0);
        g_clockDateTb.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        g_clockDateTb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xD0, 0xFF, 0xFF, 0xFF)));
        g_clockDateTb.VerticalAlignment(wux::VerticalAlignment::Center);
        g_clockDateTb.HorizontalAlignment(wux::HorizontalAlignment::Left);
        wuxc::Grid::SetColumn(g_clockDateTb, 0);

        wuxc::StackPanel badgesRow;
        badgesRow.Orientation(wuxc::Orientation::Horizontal);
        badgesRow.Spacing(6);
        badgesRow.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(badgesRow, 1);

        g_clockLayoutBadge = wuxc::Border();
        g_clockLayoutBadge.CornerRadius(wux::CornerRadius{6, 6, 6, 6});
        g_clockLayoutBadge.Padding(wux::Thickness{7, 1, 7, 1});
        g_clockLayoutBadge.BorderThickness(wux::Thickness{1, 1, 1, 1});
        g_clockLayoutBadge.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x35, 0xFF, 0xFF, 0xFF)));
        g_clockLayoutBadge.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x1F, 0xFF, 0xFF, 0xFF)));
        g_clockLayoutBadge.VerticalAlignment(wux::VerticalAlignment::Center);
        g_clockLayoutTb = wuxc::TextBlock();
        g_clockLayoutTb.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
        g_clockLayoutTb.FontSize(10.5);
        g_clockLayoutTb.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        g_clockLayoutTb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xEE, 0xFF, 0xFF, 0xFF)));
        g_clockLayoutBadge.Child(g_clockLayoutTb);

        g_clockCapsBadge = wuxc::Border();
        g_clockCapsBadge.CornerRadius(wux::CornerRadius{6, 6, 6, 6});
        g_clockCapsBadge.Padding(wux::Thickness{7, 1, 7, 1});
        g_clockCapsBadge.BorderThickness(wux::Thickness{1, 1, 1, 1});
        g_clockCapsBadge.VerticalAlignment(wux::VerticalAlignment::Center);
        g_clockCapsTb = wuxc::TextBlock();
        g_clockCapsTb.Text(L"CAPS");
        g_clockCapsTb.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
        g_clockCapsTb.FontSize(10.5);
        g_clockCapsTb.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        g_clockCapsTb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xE8, 0xFF, 0xFF, 0xFF)));
        g_clockCapsBadge.Child(g_clockCapsTb);
        g_capsUiInit = false;

        badgesRow.Children().Append(g_clockLayoutBadge);
        badgesRow.Children().Append(g_clockCapsBadge);
        topRow.Children().Append(g_clockDateTb);
        topRow.Children().Append(badgesRow);
        sp.Children().Append(topRow);

        wuxc::StackPanel digitsRow;
        digitsRow.Orientation(wuxc::Orientation::Horizontal);
        digitsRow.HorizontalAlignment(wux::HorizontalAlignment::Center);
        digitsRow.Spacing(8);

        g_clockFlipTiles.emplace();
        FlipTileParts p0, p1, p2, p3;
        digitsRow.Children().Append(BuildHtcFlipDigitTile(p0));
        digitsRow.Children().Append(BuildHtcFlipDigitTile(p1));

        wuxc::TextBlock colon;
        colon.Text(L":");
        colon.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
        colon.FontSize(50.0);
        colon.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        colon.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xE8, 0xFF, 0xFF, 0xFF)));
        colon.VerticalAlignment(wux::VerticalAlignment::Center);
        colon.Margin(wux::Thickness{2, 0, 2, 6});
        digitsRow.Children().Append(colon);

        digitsRow.Children().Append(BuildHtcFlipDigitTile(p2));
        digitsRow.Children().Append(BuildHtcFlipDigitTile(p3));
        *g_clockFlipTiles = {p0, p1, p2, p3};
        sp.Children().Append(digitsRow);

        g_clockFooterTb = wuxc::TextBlock();
        g_clockFooterTb.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
        g_clockFooterTb.FontSize(10.5);
        g_clockFooterTb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xA8, 0xFF, 0xFF, 0xFF)));
        g_clockFooterTb.HorizontalAlignment(wux::HorizontalAlignment::Center);
        sp.Children().Append(g_clockFooterTb);

        g_clockMediaPill = wuxc::Border();
        g_clockMediaPill.Width(366.0);
        g_clockMediaPill.CornerRadius(wux::CornerRadius{10, 10, 10, 10});
        g_clockMediaPill.Padding(wux::Thickness{10, 5, 10, 5});
        g_clockMediaPill.HorizontalAlignment(wux::HorizontalAlignment::Center);
        g_clockMediaPill.BorderThickness(wux::Thickness{1, 1, 1, 1});
        g_clockMediaPill.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x28, 0xFF, 0xFF, 0xFF)));
        g_clockMediaPill.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x0D, 0xFF, 0xFF, 0xFF)));

        wuxc::StackPanel mediaBox;
        mediaBox.Spacing(4);

        wuxc::StackPanel titleRow;
        titleRow.Orientation(wuxc::Orientation::Horizontal);
        titleRow.Spacing(6);
        titleRow.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxc::TextBlock noteIcon;
        noteIcon.Text(L"\uE8D6");
        noteIcon.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
        noteIcon.FontSize(11.5);
        noteIcon.Opacity(0.75);
        noteIcon.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));
        noteIcon.VerticalAlignment(wux::VerticalAlignment::Center);

        g_clockMediaTb = wuxc::TextBlock();
        g_clockMediaTb.FontFamily(wuxm::FontFamily(L"Segoe UI"));
        g_clockMediaTb.FontSize(11.0);
        g_clockMediaTb.Opacity(0.85);
        g_clockMediaTb.MaxWidth(322.0);
        g_clockMediaTb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xF8, 0xFA, 0xFC)));
        g_clockMediaTb.TextTrimming(wux::TextTrimming::CharacterEllipsis);
        g_clockMediaTb.VerticalAlignment(wux::VerticalAlignment::Center);

        titleRow.Children().Append(noteIcon);
        titleRow.Children().Append(g_clockMediaTb);

        // Bottom row: [Progress bar *]   [⏮] [⏸] [⏭] [🔊]
        wuxc::Grid mediaBottomGrid;
        wuxc::ColumnDefinition colProg, colBtns;
        colProg.Width(wux::GridLength{1.0, wux::GridUnitType::Star});
        colBtns.Width(wux::GridLength{0.0, wux::GridUnitType::Auto});
        mediaBottomGrid.ColumnDefinitions().Append(colProg);
        mediaBottomGrid.ColumnDefinitions().Append(colBtns);

        wuxc::Grid progressHit;
        progressHit.Width(186.0);
        progressHit.Height(14.0);
        progressHit.HorizontalAlignment(wux::HorizontalAlignment::Left);
        progressHit.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
        progressHit.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(progressHit, 0);

        wuxc::Border progressTrack;
        progressTrack.Width(186.0);
        progressTrack.Height(2.5);
        progressTrack.CornerRadius(wux::CornerRadius{1.5, 1.5, 1.5, 1.5});
        progressTrack.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x28, 0xFF, 0xFF, 0xFF)));
        progressTrack.VerticalAlignment(wux::VerticalAlignment::Center);
        progressTrack.IsHitTestVisible(false);

        g_clockProgressFill = wuxc::Border();
        g_clockProgressFill.Width(0.0);
        g_clockProgressFill.Height(2.5);
        g_clockProgressFill.HorizontalAlignment(wux::HorizontalAlignment::Left);
        g_clockProgressFill.CornerRadius(wux::CornerRadius{1.5, 1.5, 1.5, 1.5});
        g_clockProgressFill.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x99, 0x38, 0xBD, 0xF8)));
        progressTrack.Child(g_clockProgressFill);
        progressHit.Children().Append(progressTrack);

        auto seekFromX = [](double x, bool sendCmd) {
            if (g_lastDurSec <= 0) return;
            double ratio = x / 186.0;
            if (ratio < 0.0) ratio = 0.0;
            if (ratio > 1.0) ratio = 1.0;
            if (g_clockProgressFill) g_clockProgressFill.Width(186.0 * ratio);
            if (sendCmd) {
                int64_t targetSec = static_cast<int64_t>(ratio * static_cast<double>(g_lastDurSec));
                char cmdBuf[64]{};
                snprintf(cmdBuf, sizeof(cmdBuf), "seek:%lld", static_cast<long long>(targetSec));
                WriteVideoCommand(cmdBuf);
            }
        };
        static bool s_draggingSeek = false;
        progressHit.PointerPressed([seekFromX](winrt::Windows::Foundation::IInspectable const& sender, wuxi::PointerRoutedEventArgs const& e) {
            if (auto g = sender.try_as<wuxc::Grid>()) {
                s_draggingSeek = true;
                g.CapturePointer(e.Pointer());
                seekFromX(e.GetCurrentPoint(g).Position().X, true);
                e.Handled(true);
            }
        });
        progressHit.PointerMoved([seekFromX](winrt::Windows::Foundation::IInspectable const& sender, wuxi::PointerRoutedEventArgs const& e) {
            if (!s_draggingSeek) return;
            if (auto g = sender.try_as<wuxc::Grid>()) {
                seekFromX(e.GetCurrentPoint(g).Position().X, false);
                e.Handled(true);
            }
        });
        progressHit.PointerReleased([seekFromX](winrt::Windows::Foundation::IInspectable const& sender, wuxi::PointerRoutedEventArgs const& e) {
            if (!s_draggingSeek) return;
            s_draggingSeek = false;
            if (auto g = sender.try_as<wuxc::Grid>()) {
                seekFromX(e.GetCurrentPoint(g).Position().X, true);
                g.ReleasePointerCapture(e.Pointer());
                e.Handled(true);
            }
        });
        progressHit.PointerCaptureLost([](winrt::Windows::Foundation::IInspectable const&, wuxi::PointerRoutedEventArgs const&) {
            s_draggingSeek = false;
        });

        wuxc::StackPanel btnsRow;
        btnsRow.Orientation(wuxc::Orientation::Horizontal);
        btnsRow.Spacing(2);
        btnsRow.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(btnsRow, 1);

        auto styleTranslucentBtn = [](wuxc::Button const& b) {
            b.Padding(wux::Thickness{4, 2, 4, 2});
            b.MinWidth(22.0);
            b.MinHeight(20.0);
            b.CornerRadius(wux::CornerRadius{6, 6, 6, 6});
            b.BorderThickness(wux::Thickness{0, 0, 0, 0});
            b.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
            b.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));
            b.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
            b.FontSize(11.5);
            b.Opacity(0.65);
            b.IsTabStop(false);
            b.VerticalAlignment(wux::VerticalAlignment::Center);
            b.PointerEntered([](winrt::Windows::Foundation::IInspectable const& sender, wuxi::PointerRoutedEventArgs const&) {
                if (auto btn = sender.try_as<wuxc::Button>()) btn.Opacity(1.0);
            });
            b.PointerExited([](winrt::Windows::Foundation::IInspectable const& sender, wuxi::PointerRoutedEventArgs const&) {
                if (auto btn = sender.try_as<wuxc::Button>()) btn.Opacity(0.65);
            });
        };

        g_clockPrevBtn = wuxc::Button();
        styleTranslucentBtn(g_clockPrevBtn);
        g_clockPrevBtn.Content(winrt::box_value(L"\uE892"));
        g_clockPrevBtn.Click([](winrt::Windows::Foundation::IInspectable const&, wux::RoutedEventArgs const&) {
            WriteVideoCommand("prev");
            g_lastMediaTick = 0;
        });

        g_clockPlayBtn = wuxc::Button();
        styleTranslucentBtn(g_clockPlayBtn);
        UpdatePlayButtonUi(false);
        g_clockPlayBtn.Click([](winrt::Windows::Foundation::IInspectable const&, wux::RoutedEventArgs const&) {
            WriteVideoCommand("toggle_pause");
            UpdatePlayButtonUi(!g_lastPausedUi);
        });

        g_clockNextBtn = wuxc::Button();
        styleTranslucentBtn(g_clockNextBtn);
        g_clockNextBtn.Content(winrt::box_value(L"\uE893"));
        g_clockNextBtn.Click([](winrt::Windows::Foundation::IInspectable const&, wux::RoutedEventArgs const&) {
            WriteVideoCommand("next");
            g_lastMediaTick = 0;
        });

        auto handleVolumeWheel = [](winrt::Windows::Foundation::IInspectable const&, wuxi::PointerRoutedEventArgs const& e) {
            int delta = e.GetCurrentPoint(nullptr).Properties().MouseWheelDelta();
            int vol = ReadLocalVolumeState() + (delta > 0 ? 5 : -5);
            if (vol < 0) vol = 0;
            if (vol > 100) vol = 100;
            WriteLocalVolumeState(vol);
            ApplyVolumeUi(vol);
            if (vol > 0 && ReadLocalMuteState()) {
                WriteLocalMuteState(false);
                UpdateMuteButtonUi(false);
            }
            e.Handled(true);
        };

        g_clockMuteBtn = wuxc::Button();
        styleTranslucentBtn(g_clockMuteBtn);
        g_muteUiInit = false;
        UpdateMuteButtonUi(ReadLocalMuteState());
        g_clockMuteBtn.Click([](winrt::Windows::Foundation::IInspectable const&, wux::RoutedEventArgs const&) {
            bool nextMuted = !ReadLocalMuteState();
            WriteLocalMuteState(nextMuted);
            UpdateMuteButtonUi(nextMuted);
        });
        g_clockMuteBtn.PointerWheelChanged(handleVolumeWheel);

        wuxc::Grid volumeHit;
        volumeHit.Width(52.0);
        volumeHit.Height(14.0);
        volumeHit.Margin(wux::Thickness{4, 0, 0, 0});
        volumeHit.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
        volumeHit.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxc::Border volumeTrack;
        volumeTrack.Width(52.0);
        volumeTrack.Height(2.5);
        volumeTrack.CornerRadius(wux::CornerRadius{1.5, 1.5, 1.5, 1.5});
        volumeTrack.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x33, 0xFF, 0xFF, 0xFF)));
        volumeTrack.VerticalAlignment(wux::VerticalAlignment::Center);
        volumeTrack.IsHitTestVisible(false);

        g_clockVolumeFill = wuxc::Border();
        g_clockVolumeFill.Height(2.5);
        g_clockVolumeFill.HorizontalAlignment(wux::HorizontalAlignment::Left);
        g_clockVolumeFill.CornerRadius(wux::CornerRadius{1.5, 1.5, 1.5, 1.5});
        g_clockVolumeFill.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xB0, 0xFF, 0xFF, 0xFF)));
        volumeTrack.Child(g_clockVolumeFill);
        volumeHit.Children().Append(volumeTrack);

        g_clockVolumeThumb = wuxs::Ellipse();
        g_clockVolumeThumb.Width(10.0);
        g_clockVolumeThumb.Height(10.0);
        g_clockVolumeThumb.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));
        g_clockVolumeThumb.Stroke(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x58, 0x00, 0x00, 0x00)));
        g_clockVolumeThumb.StrokeThickness(1.0);
        g_clockVolumeThumb.HorizontalAlignment(wux::HorizontalAlignment::Left);
        g_clockVolumeThumb.VerticalAlignment(wux::VerticalAlignment::Center);
        g_clockVolumeThumb.IsHitTestVisible(false);
        volumeHit.Children().Append(g_clockVolumeThumb);
        ApplyVolumeUi(ReadLocalVolumeState());

        auto setVolumeFromX = [](double x) {
            double ratio = x / 52.0;
            if (ratio < 0.0) ratio = 0.0;
            if (ratio > 1.0) ratio = 1.0;
            int vol = static_cast<int>(ratio * 100.0 + 0.5);
            ApplyVolumeUi(vol);
            WriteLocalVolumeState(vol);
            if (vol > 0 && ReadLocalMuteState()) {
                WriteLocalMuteState(false);
                UpdateMuteButtonUi(false);
            }
        };
        static bool s_draggingVol = false;
        volumeHit.PointerPressed([setVolumeFromX](winrt::Windows::Foundation::IInspectable const& sender, wuxi::PointerRoutedEventArgs const& e) {
            if (auto g = sender.try_as<wuxc::Grid>()) {
                s_draggingVol = true;
                g.CapturePointer(e.Pointer());
                setVolumeFromX(e.GetCurrentPoint(g).Position().X);
                e.Handled(true);
            }
        });
        volumeHit.PointerMoved([setVolumeFromX](winrt::Windows::Foundation::IInspectable const& sender, wuxi::PointerRoutedEventArgs const& e) {
            if (!s_draggingVol) return;
            if (auto g = sender.try_as<wuxc::Grid>()) {
                setVolumeFromX(e.GetCurrentPoint(g).Position().X);
                e.Handled(true);
            }
        });
        volumeHit.PointerReleased([setVolumeFromX](winrt::Windows::Foundation::IInspectable const& sender, wuxi::PointerRoutedEventArgs const& e) {
            if (!s_draggingVol) return;
            s_draggingVol = false;
            if (auto g = sender.try_as<wuxc::Grid>()) {
                setVolumeFromX(e.GetCurrentPoint(g).Position().X);
                g.ReleasePointerCapture(e.Pointer());
                e.Handled(true);
            }
        });
        volumeHit.PointerCaptureLost([](winrt::Windows::Foundation::IInspectable const&, wuxi::PointerRoutedEventArgs const&) {
            s_draggingVol = false;
        });
        volumeHit.PointerWheelChanged(handleVolumeWheel);

        btnsRow.Children().Append(g_clockPrevBtn);
        btnsRow.Children().Append(g_clockPlayBtn);
        btnsRow.Children().Append(g_clockNextBtn);
        btnsRow.Children().Append(g_clockMuteBtn);
        btnsRow.Children().Append(volumeHit);
        mediaBottomGrid.Children().Append(progressHit);
        mediaBottomGrid.Children().Append(btnsRow);

        mediaBox.Children().Append(titleRow);
        mediaBox.Children().Append(mediaBottomGrid);
        g_clockMediaPill.Child(mediaBox);
        sp.Children().Append(g_clockMediaPill);

        rootGrid.Children().Append(sp);
    }

    if (!wuxm::VisualTreeHelper::GetParent(g_clockBorder)) {
        if (auto targetPanel = FindRootPanel(content, 0)) {
            targetPanel.Children().Append(g_clockBorder);
            Wh_Log(L"Attached HTC Flip Clock to LockRootGrid");
        }
    }
    g_clockBorder.HorizontalAlignment(swapWidgets ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Left);
    g_clockBorder.VerticalAlignment(topWidgets ? wux::VerticalAlignment::Top : wux::VerticalAlignment::Bottom);
    g_clockBorder.Margin(wux::Thickness{swapWidgets ? 0.0 : 32.0, topWidgets ? 32.0 : 0.0, swapWidgets ? 32.0 : 0.0, topWidgets ? 0.0 : 32.0});
    g_clockBorder.Visibility(wux::Visibility::Visible);
    wuxc::Canvas::SetZIndex(g_clockBorder, 20);
    UpdateClockValues(dateLang, footerText);
}

void EnsureHudAttached(wux::UIElement const& content, bool showHud, bool swapWidgets, bool topWidgets) {
    if (!showHud) {
        if (g_hudBorder) g_hudBorder.Visibility(wux::Visibility::Collapsed);
        return;
    }

    if (!g_hudBorder) {
        g_hudBorder = wuxc::Border();
        g_hudBorder.Name(kHudCardName);
        g_hudBorder.HorizontalAlignment(wux::HorizontalAlignment::Right);
        g_hudBorder.VerticalAlignment(wux::VerticalAlignment::Bottom);
        g_hudBorder.Margin(wux::Thickness{0, 0, 32, 32});

        wuxc::Grid rootGrid;
        ApplyThickGlassShell(g_hudBorder, rootGrid);
        g_hudBorder.IsHitTestVisible(true);

        wuxc::StackPanel sp;
        sp.Padding(wux::Thickness{18, 12, 18, 12});
        sp.Spacing(2);
        sp.VerticalAlignment(wux::VerticalAlignment::Center);
        g_hudLines.emplace();

        // 1. Top Hero Row: [HTC PNG Weather Icon] [HTC Flip-Card Temp] [City+Desc / Feels+Wind]
        wuxc::StackPanel heroRow;
        heroRow.Orientation(wuxc::Orientation::Horizontal);
        heroRow.Spacing(14);

        wuxc::Grid iconBox;
        iconBox.Width(68.0);
        iconBox.Height(68.0);
        iconBox.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));

        wuxs::Ellipse iconShadow;
        iconShadow.Width(54.0);
        iconShadow.Height(54.0);
        iconShadow.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x45, 0x00, 0x00, 0x00)));
        iconShadow.Margin(wux::Thickness{0, 6, 0, 0});
        g_hudHeroIcon = wuxc::Image();
        g_hudHeroIcon.Width(66.0);
        g_hudHeroIcon.Height(66.0);
        g_hudHeroIcon.Stretch(wuxm::Stretch::Uniform);
        iconBox.Children().Append(iconShadow);
        iconBox.Children().Append(g_hudHeroIcon);

        iconBox.PointerPressed([](winrt::Windows::Foundation::IInspectable const&, wuxi::PointerRoutedEventArgs const& e) {
            try {
                auto pt = e.GetCurrentPoint(nullptr);
                if (pt.Properties().IsLeftButtonPressed()) {
                    if (g_weatherPreviewTimer) g_weatherPreviewTimer.Stop();
                    g_weatherPreviewIdx = -1;
                    g_forceNightTint = false;
                    if (g_hudHeroIcon && !g_hudHeroIconName.empty()) {
                        if (auto b = LoadBitmapFromModStorage(g_hudHeroIconName)) g_hudHeroIcon.Source(b);
                    }
                    TriggerWeatherEffect(g_hudHeroIconName, false, false, g_hudWindKmh > 20, g_hudTempC <= 2, g_hudTempC >= 30);
                }
                e.Handled(true);
            } catch (...) {}
        });
        iconBox.RightTapped([](winrt::Windows::Foundation::IInspectable const&, wuxi::RightTappedRoutedEventArgs const& e) {
            try {
                struct PreviewCase {
                    const wchar_t* scene;
                    const wchar_t* icon;
                    bool rainbow;
                    bool wind;
                    bool cold;
                    bool hot;
                    bool nightTint;
                };
                static const PreviewCase kCases[10] = {
                    { L"scene:sunny",   L"sunny.png",        false, false, false, false, false },
                    { L"scene:windy",   L"partlycloudy.png", false, false, false, false, false },
                    { L"scene:fog",     L"fog.png",          false, false, false, false, false },
                    { L"scene:cloudy",  L"cloudy.png",       false, false, false, false, false },
                    { L"scene:rain",    L"pouring.png",      false, false, false, false, false },
                    { L"scene:thunder", L"thunder.png",      false, false, false, false, false },
                    { L"scene:snow",    L"snowy.png",        false, false, false, false, false },
                    { L"scene:hot",     L"sunny.png",        false, false, false, false, false },
                    { L"scene:cold",    L"hail.png",         false, false, false, false, false },
                    { L"scene:night",   L"night.png",        false, false, false, false, true  }
                };
                g_weatherPreviewIdx = (g_weatherPreviewIdx + 1) % 10;
                const auto& c = kCases[g_weatherPreviewIdx];
                if (g_hudHeroIcon) {
                    if (auto b = LoadBitmapFromModStorage(c.icon)) g_hudHeroIcon.Source(b);
                }
                g_forceNightTint = c.nightTint;
                TriggerWeatherEffect(c.scene, false, c.rainbow, c.wind, c.cold, c.hot);

                if (!g_weatherPreviewTimer) {
                    g_weatherPreviewTimer = wux::DispatcherTimer();
                    g_weatherPreviewTimer.Interval(std::chrono::seconds(8));
                    g_weatherPreviewTimer.Tick([](winrt::Windows::Foundation::IInspectable const&, winrt::Windows::Foundation::IInspectable const&) {
                        if (g_weatherPreviewTimer) g_weatherPreviewTimer.Stop();
                        g_weatherPreviewIdx = -1;
                        g_forceNightTint = false;
                        if (g_hudHeroIcon && !g_hudHeroIconName.empty()) {
                            if (auto b = LoadBitmapFromModStorage(g_hudHeroIconName)) g_hudHeroIcon.Source(b);
                        }
                        TriggerWeatherEffect(g_hudHeroIconName, false, false, g_hudWindKmh > 20, g_hudTempC <= 2, g_hudTempC >= 30);
                    });
                }
                g_weatherPreviewTimer.Stop();
                g_weatherPreviewTimer.Start();
                e.Handled(true);
            } catch (...) {}
        });

        // HTC Sense Flip-Card for Temperature
        wuxc::Border flipCard;
        flipCard.CornerRadius(wux::CornerRadius{12, 12, 12, 12});
        flipCard.BorderThickness(wux::Thickness{1.2, 1.2, 1.2, 1.2});
        flipCard.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x50, 0xFF, 0xFF, 0xFF)));
        flipCard.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxm::LinearGradientBrush flipBg;
        flipBg.StartPoint(wf::Point{0.0f, 0.0f});
        flipBg.EndPoint(wf::Point{0.0f, 1.0f});
        wuxm::GradientStop fb1; fb1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xEC, 0x2A, 0x30, 0x3C)); fb1.Offset(0.0);
        wuxm::GradientStop fb2; fb2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xF2, 0x0E, 0x11, 0x18)); fb2.Offset(1.0);
        flipBg.GradientStops().Append(fb1);
        flipBg.GradientStops().Append(fb2);
        flipCard.Background(flipBg);

        wuxc::Grid flipGrid;
        wuxc::Border flipSheen;
        flipSheen.Height(24.0);
        flipSheen.VerticalAlignment(wux::VerticalAlignment::Top);
        flipSheen.CornerRadius(wux::CornerRadius{11, 11, 2, 2});
        wuxm::LinearGradientBrush flipSheenBrush;
        flipSheenBrush.StartPoint(wf::Point{0.0f, 0.0f});
        flipSheenBrush.EndPoint(wf::Point{0.0f, 1.0f});
        wuxm::GradientStop fs1; fs1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x2C, 0xFF, 0xFF, 0xFF)); fs1.Offset(0.0);
        wuxm::GradientStop fs2; fs2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0x00, 0xFF, 0xFF, 0xFF)); fs2.Offset(1.0);
        flipSheenBrush.GradientStops().Append(fs1);
        flipSheenBrush.GradientStops().Append(fs2);
        flipSheen.Background(flipSheenBrush);

        wuxc::TextBlock tbTemp;
        tbTemp.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
        tbTemp.FontSize(36.0);
        tbTemp.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        tbTemp.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));
        tbTemp.Padding(wux::Thickness{14, 4, 14, 4});
        tbTemp.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxc::Border flipCrease;
        flipCrease.Height(1.5);
        flipCrease.VerticalAlignment(wux::VerticalAlignment::Center);
        flipCrease.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x80, 0x00, 0x00, 0x00)));

        flipGrid.Children().Append(flipSheen);
        flipGrid.Children().Append(tbTemp);
        flipGrid.Children().Append(flipCrease);
        flipCard.Child(flipGrid);

        wuxc::StackPanel metaCol;
        metaCol.VerticalAlignment(wux::VerticalAlignment::Center);
        metaCol.Spacing(3);

        wuxc::TextBlock tbCity;
        tbCity.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
        tbCity.FontSize(14.5);
        tbCity.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        tbCity.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xF8, 0xFF, 0xFF, 0xFF)));

        wuxc::TextBlock tbFeels;
        tbFeels.FontFamily(wuxm::FontFamily(L"Segoe UI"));
        tbFeels.FontSize(12.0);
        tbFeels.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xC8, 0xFF, 0xFF, 0xFF)));

        metaCol.Children().Append(tbCity);
        metaCol.Children().Append(tbFeels);
        heroRow.Children().Append(iconBox);
        heroRow.Children().Append(flipCard);
        heroRow.Children().Append(metaCol);
        sp.Children().Append(heroRow);

        // 2. 4 Hourly Forecast Mini-Capsules (equal-width 4-column Grid)
        wuxc::Grid hourGrid;
        hourGrid.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        hourGrid.ColumnSpacing(8);
        hourGrid.Margin(wux::Thickness{0, 10, 0, 0});
        for (int c = 0; c < 4; c++) {
            wuxc::ColumnDefinition cd;
            cd.Width(wux::GridLength{1.0, wux::GridUnitType::Star});
            hourGrid.ColumnDefinitions().Append(cd);
        }

        g_hudHourIcons.emplace();
        g_hudHourIconNames.assign(4, L"");
        g_hudHourTimes.emplace();
        g_hudHourTemps.emplace();
        g_hudHourProbs.emplace();

        for (int i = 0; i < 4; i++) {
            wuxc::Border cap;
            cap.CornerRadius(wux::CornerRadius{10, 10, 10, 10});
            cap.Padding(wux::Thickness{10, 6, 10, 6});
            cap.MinWidth(82.0);
            cap.BorderThickness(wux::Thickness{1, 1, 1, 1});
            cap.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x40, 0xFF, 0xFF, 0xFF)));
            wuxm::LinearGradientBrush capBg;
            capBg.StartPoint(wf::Point{0.0f, 0.0f});
            capBg.EndPoint(wf::Point{0.0f, 1.0f});
            wuxm::GradientStop cb1; cb1.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xDA, 0x22, 0x26, 0x30)); cb1.Offset(0.0);
            wuxm::GradientStop cb2; cb2.Color(winrt::Windows::UI::ColorHelper::FromArgb(0xE0, 0x14, 0x18, 0x20)); cb2.Offset(1.0);
            capBg.GradientStops().Append(cb1);
            capBg.GradientStops().Append(cb2);
            cap.Background(capBg);

            wuxc::StackPanel csp;
            csp.HorizontalAlignment(wux::HorizontalAlignment::Center);
            csp.Spacing(2);

            wuxc::TextBlock hTime;
            hTime.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
            hTime.FontSize(11.0);
            hTime.HorizontalAlignment(wux::HorizontalAlignment::Center);
            hTime.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xB8, 0xFF, 0xFF, 0xFF)));

            wuxc::Image hIcon;
            hIcon.Width(28.0);
            hIcon.Height(28.0);
            hIcon.Stretch(wuxm::Stretch::Uniform);
            hIcon.HorizontalAlignment(wux::HorizontalAlignment::Center);

            wuxc::TextBlock hTemp;
            hTemp.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
            hTemp.FontSize(14.0);
            hTemp.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            hTemp.HorizontalAlignment(wux::HorizontalAlignment::Center);
            hTemp.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFF, 0xFF, 0xFF)));

            wuxc::TextBlock hProb;
            hProb.FontFamily(wuxm::FontFamily(L"Segoe UI"));
            hProb.FontSize(10.5);
            hProb.HorizontalAlignment(wux::HorizontalAlignment::Center);
            hProb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x7D, 0xD3, 0xFC)));

            csp.Children().Append(hTime);
            csp.Children().Append(hIcon);
            csp.Children().Append(hTemp);
            csp.Children().Append(hProb);
            cap.Child(csp);
            cap.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            wuxc::Grid::SetColumn(cap, i);
            hourGrid.Children().Append(cap);

            g_hudHourIcons->push_back(hIcon);
            g_hudHourTimes->push_back(hTime);
            g_hudHourTemps->push_back(hTemp);
            g_hudHourProbs->push_back(hProb);
        }
        sp.Children().Append(hourGrid);

        // 3. Rain Alert Glossy Pill
        wuxc::Border rainPill;
        rainPill.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        rainPill.CornerRadius(wux::CornerRadius{10, 10, 10, 10});
        rainPill.Padding(wux::Thickness{10, 4, 10, 4});
        rainPill.Margin(wux::Thickness{0, 8, 0, 0});
        rainPill.BorderThickness(wux::Thickness{1, 1, 1, 1});
        rainPill.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x55, 0x38, 0xBD, 0xF8)));
        rainPill.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x26, 0x38, 0xBD, 0xF8)));

        wuxc::StackPanel rainRow;
        rainRow.Orientation(wuxc::Orientation::Horizontal);
        rainRow.Spacing(7);
        rainRow.VerticalAlignment(wux::VerticalAlignment::Center);

        g_hudRainIcon = wuxc::Image();
        g_hudRainIcon.Width(20.0);
        g_hudRainIcon.Height(20.0);
        g_hudRainIcon.Stretch(wuxm::Stretch::Uniform);
        g_hudRainIcon.VerticalAlignment(wux::VerticalAlignment::Center);
        if (auto b = LoadBitmapFromModStorage(L"pouring.png")) g_hudRainIcon.Source(b);

        wuxc::TextBlock tbRain;
        tbRain.FontFamily(wuxm::FontFamily(L"Segoe UI"));
        tbRain.FontSize(12.0);
        tbRain.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        tbRain.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xE0, 0xF2, 0xFE)));
        tbRain.VerticalAlignment(wux::VerticalAlignment::Center);
        rainRow.Children().Append(g_hudRainIcon);
        rainRow.Children().Append(tbRain);
        rainPill.Child(rainRow);
        sp.Children().Append(rainPill);

        // 4. Telemetry Glass Badges (GPU | RAM | Battery | Network) evenly spread across full width
        wuxc::Grid telGrid;
        telGrid.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        telGrid.Margin(wux::Thickness{0, 8, 0, 0});
        for (int c = 0; c < 7; c++) {
            wuxc::ColumnDefinition cd;
            cd.Width((c % 2 == 0) ? wux::GridLength{0.0, wux::GridUnitType::Auto} : wux::GridLength{1.0, wux::GridUnitType::Star});
            telGrid.ColumnDefinitions().Append(cd);
        }

        const winrt::Windows::UI::Color dotColors[4] = {
            winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x38, 0xBD, 0xF8), // GPU: #38BDF8
            winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x81, 0x8C, 0xF8), // RAM: #818CF8
            winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0xFB, 0xBF, 0x24), // Battery: #FBBF24
            winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x2E, 0xE5, 0x9D), // Network: #2EE59D
        };
        g_hudTelemetryTexts.emplace();
        g_hudLines.emplace();
        for (int i = 0; i < 4; i++) {
            wuxc::Border pill;
            pill.CornerRadius(wux::CornerRadius{10, 10, 10, 10});
            pill.Padding(wux::Thickness{8, 4, 8, 4});
            pill.BorderThickness(wux::Thickness{1, 1, 1, 1});
            pill.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x30, 0xFF, 0xFF, 0xFF)));
            pill.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x18, 0x00, 0x00, 0x00)));

            wuxc::StackPanel psp;
            psp.Orientation(wuxc::Orientation::Horizontal);
            psp.Spacing(5);
            psp.VerticalAlignment(wux::VerticalAlignment::Center);

            wuxs::Ellipse dot;
            dot.Width(6.0);
            dot.Height(6.0);
            dot.Fill(wuxm::SolidColorBrush(dotColors[i]));
            dot.VerticalAlignment(wux::VerticalAlignment::Center);

            wuxc::TextBlock ttb;
            ttb.FontFamily(wuxm::FontFamily(L"Bahnschrift"));
            ttb.FontSize(11.5);
            ttb.Margin(wux::Thickness{0, 2, 0, 0});
            ttb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xE8, 0xFF, 0xFF, 0xFF)));
            ttb.VerticalAlignment(wux::VerticalAlignment::Center);

            psp.Children().Append(dot);
            psp.Children().Append(ttb);
            pill.Child(psp);
            wuxc::Grid::SetColumn(pill, i * 2);
            telGrid.Children().Append(pill);
            g_hudTelemetryTexts->push_back(ttb);
        }
        sp.Children().Append(telGrid);

        *g_hudLines = {tbTemp, tbCity, tbFeels, tbRain};
        rootGrid.Children().Append(sp);

        g_hudAnimCanvas = wuxc::Canvas();
        wuxc::Canvas::SetZIndex(g_hudAnimCanvas, 50);
        g_hudAnimCanvas.Width(kHtcCardWidth);
        g_hudAnimCanvas.Height(kHtcCardHeight);
        g_hudAnimCanvas.IsHitTestVisible(false);
        wuxm::RectangleGeometry clipGeom;
        clipGeom.Rect(wf::Rect{0.0f, 0.0f, static_cast<float>(kHtcCardWidth), static_cast<float>(kHtcCardHeight)});
        g_hudAnimCanvas.Clip(clipGeom);
        rootGrid.Children().Append(g_hudAnimCanvas);
    }

    if (!wuxm::VisualTreeHelper::GetParent(g_hudBorder)) {
        if (auto targetPanel = FindRootPanel(content, 0)) {
            targetPanel.Children().Append(g_hudBorder);
            Wh_Log(L"Attached HTC Weather HUD to LockRootGrid");
        }
    }
    g_hudBorder.HorizontalAlignment(swapWidgets ? wux::HorizontalAlignment::Left : wux::HorizontalAlignment::Right);
    g_hudBorder.VerticalAlignment(topWidgets ? wux::VerticalAlignment::Top : wux::VerticalAlignment::Bottom);
    g_hudBorder.Margin(wux::Thickness{swapWidgets ? 32.0 : 0.0, topWidgets ? 32.0 : 0.0, swapWidgets ? 0.0 : 32.0, topWidgets ? 0.0 : 32.0});
    g_hudBorder.Visibility(wux::Visibility::Visible);
    wuxc::Canvas::SetZIndex(g_hudBorder, 20);

    ULONGLONG nowHud = GetTickCount64();
    if (nowHud - g_lastHudTick >= 2000 || g_lastHudTick == 0) {
        g_lastHudTick = nowHud;
        std::wstring hudPath = GetModStorageFile(UserScopedFile(L"hud", L".txt").c_str());
        HANDLE hFile = hudPath.empty() ? INVALID_HANDLE_VALUE : CreateFileW(hudPath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                   nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile != INVALID_HANDLE_VALUE) {
            char buf[2048];
            DWORD bytesRead = 0;
            if (ReadFile(hFile, buf, sizeof(buf) - 1, &bytesRead, nullptr) && bytesRead > 0) {
                buf[bytesRead] = '\0';
                int wlen = MultiByteToWideChar(CP_UTF8, 0, buf, static_cast<int>(bytesRead), nullptr, 0);
                if (wlen > 0) {
                    std::wstring wtext(wlen, L'\0');
                    MultiByteToWideChar(CP_UTF8, 0, buf, static_cast<int>(bytesRead), wtext.data(), wlen);
                    std::vector<std::wstring> lines;
                    size_t start = 0;
                    while (lines.size() < 12 && start <= wtext.size()) {
                        size_t end = wtext.find(L'\n', start);
                        if (end == std::wstring::npos) end = wtext.size();
                        std::wstring line = wtext.substr(start, end - start);
                        if (!line.empty() && line.back() == L'\r') line.pop_back();
                        lines.push_back(std::move(line));
                        if (end == wtext.size()) break;
                        start = end + 1;
                    }
                    if (lines.size() >= 10) {
                        g_hudTempC = ParseFirstInt(lines[1]);
                        g_hudWindKmh = ParseWindKmh(lines[3]);
                        {
                            std::wstring rainRaw = lines[8];
                            auto bar = rainRaw.find(L'|');
                            if (bar != std::wstring::npos) {
                                std::wstring alertIcon = rainRaw.substr(0, bar);
                                if (!alertIcon.empty() && g_hudRainIcon && g_hudRainIconName != alertIcon) {
                                    g_hudRainIconName = alertIcon;
                                    if (auto b = LoadBitmapFromModStorage(alertIcon)) g_hudRainIcon.Source(b);
                                }
                                rainRaw = rainRaw.substr(bar + 1);
                            }
                            size_t pos = 0;
                            while (pos < rainRaw.size() && !iswalnum(rainRaw[pos]) && rainRaw[pos] < 0x0400) {
                                pos++;
                            }
                            if (pos > 0 && pos < rainRaw.size()) {
                                rainRaw = rainRaw.substr(pos);
                            }
                            g_hudRealRainText = rainRaw;
                        }
                        if (g_hudFirstSeenTick == 0) g_hudFirstSeenTick = nowHud;
                        std::wstring prevIcon = g_hudHeroIconName;
                        bool iconChanged = (!lines[0].empty() && g_hudHeroIconName != lines[0]);
                        if (g_hudHeroIcon && iconChanged) {
                            g_hudHeroIconName = lines[0];
                            if (auto b = LoadBitmapFromModStorage(lines[0])) g_hudHeroIcon.Source(b);
                        }
                        if (g_hudLines && g_hudLines->size() >= 4) (*g_hudLines)[3].Text(g_hudRealRainText);
                        if (!g_hudHeroIconName.empty() && (nowHud - g_hudFirstSeenTick >= 600)) {
                            if (iconChanged || g_lastAutoWeatherTick == 0) {
                                g_lastAutoWeatherTick = nowHud;
                                bool rainbow = iconChanged && IsRainOrThunderIcon(prevIcon) && IsSunnyOrClearIcon(g_hudHeroIconName);
                                TriggerWeatherEffect(g_hudHeroIconName, false, rainbow, g_hudWindKmh > 20, g_hudTempC <= 2, g_hudTempC >= 30);
                            } else if (nowHud - g_lastAutoWeatherTick >= 180000) {
                                g_lastAutoWeatherTick = nowHud;
                                TriggerWeatherEffect(g_hudHeroIconName, true, false, g_hudWindKmh > 20, g_hudTempC <= 2, g_hudTempC >= 30);
                            }
                        }
                        if (g_hudLines && g_hudLines->size() >= 4) {
                            (*g_hudLines)[0].Text(lines[1]);
                            (*g_hudLines)[1].Text(lines[2]);
                            (*g_hudLines)[2].Text(lines[3]);
                        }

                        if (g_hudHourIcons && g_hudHourTimes && g_hudHourTemps && g_hudHourProbs &&
                            g_hudHourIcons->size() >= 4 && g_hudHourTimes->size() >= 4 &&
                            g_hudHourTemps->size() >= 4 && g_hudHourProbs->size() >= 4) {
                            for (size_t h = 0; h < 4; h++) {
                                const std::wstring& row = lines[4 + h];
                                size_t p1 = row.find(L'|');
                                size_t p2 = (p1 != std::wstring::npos) ? row.find(L'|', p1 + 1) : std::wstring::npos;
                                size_t p3 = (p2 != std::wstring::npos) ? row.find(L'|', p2 + 1) : std::wstring::npos;
                                if (p1 != std::wstring::npos && p2 != std::wstring::npos && p3 != std::wstring::npos) {
                                    std::wstring ic = row.substr(0, p1);
                                    if (!ic.empty() && g_hudHourIconNames[h] != ic) {
                                        g_hudHourIconNames[h] = ic;
                                        if (auto b = LoadBitmapFromModStorage(ic)) (*g_hudHourIcons)[h].Source(b);
                                    }
                                    (*g_hudHourTimes)[h].Text(row.substr(p1 + 1, p2 - p1 - 1));
                                    (*g_hudHourTemps)[h].Text(row.substr(p2 + 1, p3 - p2 - 1));
                                    std::wstring prob = row.substr(p3 + 1);
                                    (*g_hudHourProbs)[h].Text(prob);
                                    (*g_hudHourProbs)[h].Visibility(prob.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
                                }
                            }
                        }

                        const std::wstring& tel = lines[9];
                        size_t ts = 0;
                        for (size_t t = 0; t < 4 && ts <= tel.size(); t++) {
                            size_t te = tel.find(L'|', ts);
                            if (te == std::wstring::npos) te = tel.size();
                            if (g_hudTelemetryTexts && t < g_hudTelemetryTexts->size()) {
                                (*g_hudTelemetryTexts)[t].Text(tel.substr(ts, te - ts));
                            }
                            if (te == tel.size()) break;
                            ts = te + 1;
                        }
                        if (lines.size() >= 11) {
                            auto parseHm = [](const std::wstring& s, int& outMin) {
                                auto col = s.find(L':');
                                if (col != std::wstring::npos) {
                                    try {
                                        int h = std::stoi(s.substr(0, col));
                                        int m = std::stoi(s.substr(col + 1));
                                        if (h >= 0 && h < 24 && m >= 0 && m < 60) outMin = h * 60 + m;
                                    } catch (...) {}
                                }
                            };
                            auto bar = lines[10].find(L'|');
                            if (bar != std::wstring::npos) {
                                parseHm(lines[10].substr(0, bar), g_sunriseMin);
                                parseHm(lines[10].substr(bar + 1), g_sunsetMin);
                            }
                        }
                    }
                }
            }
            CloseHandle(hFile);
        }
    }
}

void EnsureMinimalBarAttached(wux::UIElement const& content, bool showMinimal) {
    if (!showMinimal) {
        if (g_minimalBar) g_minimalBar.Visibility(wux::Visibility::Collapsed);
        return;
    }

    if (!g_minimalBar) {
        g_minimalBar = wuxc::Border();
        g_minimalBar.Name(L"WindhawkMinimalPlayerBar");
        g_minimalBar.Width(472.0);
        g_minimalBar.Height(38.0);
        g_minimalBar.HorizontalAlignment(wux::HorizontalAlignment::Center);
        g_minimalBar.VerticalAlignment(wux::VerticalAlignment::Bottom);
        g_minimalBar.Margin(wux::Thickness{0, 0, 0, 28});
        g_minimalBar.Padding(wux::Thickness{12, 0, 12, 0});
        g_minimalBar.CornerRadius(wux::CornerRadius{19, 19, 19, 19});
        g_minimalBar.BorderThickness(wux::Thickness{1, 1, 1, 1});
        g_minimalBar.Background(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xB8, 0x0E, 0x12, 0x1A)));
        g_minimalBar.BorderBrush(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0x45, 0xFF, 0xFF, 0xFF)));
        g_minimalBar.IsHitTestVisible(true);
        g_minimalBar.Opacity(0.85);
        g_minBarLastMoveTick = GetTickCount64();

        g_minimalBar.PointerMoved([](winrt::Windows::Foundation::IInspectable const&, wuxi::PointerRoutedEventArgs const&) {
            g_minBarLastMoveTick = GetTickCount64();
            if (g_minimalBar) g_minimalBar.Opacity(0.85);
        });

        wuxc::StackPanel row;
        row.Orientation(wuxc::Orientation::Horizontal);
        row.Spacing(6);
        row.VerticalAlignment(wux::VerticalAlignment::Center);

        auto makeIconBtn = [](const wchar_t* glyph) {
            wuxc::Button b;
            b.Content(winrt::box_value(glyph));
            b.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
            b.FontSize(12.0);
            b.Padding(wux::Thickness{5, 2, 5, 2});
            b.MinWidth(24.0);
            b.MinHeight(24.0);
            b.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
            b.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xEA, 0xFF, 0xFF, 0xFF)));
            b.BorderThickness(wux::Thickness{0, 0, 0, 0});
            b.IsTabStop(false);
            b.VerticalAlignment(wux::VerticalAlignment::Center);
            return b;
        };

        g_minPrevBtn = makeIconBtn(L"\uE892");
        g_minPrevBtn.Click([](winrt::Windows::Foundation::IInspectable const&, wux::RoutedEventArgs const&) {
            WriteVideoCommand("prev");
            g_lastMediaTick = 0;
        });

        g_minPlayBtn = makeIconBtn(L"\uE769");
        g_minPlayBtn.Click([](winrt::Windows::Foundation::IInspectable const&, wux::RoutedEventArgs const&) {
            WriteVideoCommand("toggle_pause");
            bool paused = !g_lastPausedUi;
            if (g_minPlayBtn) g_minPlayBtn.Content(winrt::box_value(paused ? L"\uE768" : L"\uE769"));
        });

        g_minNextBtn = makeIconBtn(L"\uE893");
        g_minNextBtn.Click([](winrt::Windows::Foundation::IInspectable const&, wux::RoutedEventArgs const&) {
            WriteVideoCommand("next");
            g_lastMediaTick = 0;
        });

        g_minSeekSlider = wuxc::Slider();
        g_minSeekSlider.Minimum(0.0);
        g_minSeekSlider.Maximum(1000.0);
        g_minSeekSlider.Width(134.0);
        g_minSeekSlider.IsThumbToolTipEnabled(false);
        g_minSeekSlider.IsTabStop(false);
        g_minSeekSlider.VerticalAlignment(wux::VerticalAlignment::Center);
        g_minSeekSlider.ValueChanged([](winrt::Windows::Foundation::IInspectable const&, wuxc::Primitives::RangeBaseValueChangedEventArgs const& e) {
            if (g_minSyncingUi || g_lastDurSec <= 0) return;
            int64_t targetSec = static_cast<int64_t>((e.NewValue() / 1000.0) * static_cast<double>(g_lastDurSec));
            char cmd[48]{};
            snprintf(cmd, sizeof(cmd), "seek:%lld", static_cast<long long>(targetSec));
            WriteVideoCommand(cmd);
        });

        g_minTimeTb = wuxc::TextBlock();
        g_minTimeTb.FontFamily(wuxm::FontFamily(L"Consolas"));
        g_minTimeTb.FontSize(10.5);
        g_minTimeTb.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::ColorHelper::FromArgb(0xC8, 0xFF, 0xFF, 0xFF)));
        g_minTimeTb.VerticalAlignment(wux::VerticalAlignment::Center);
        g_minTimeTb.Text(L"00:00 / 00:00");

        g_minMuteBtn = makeIconBtn(L"\uE767");
        g_minMuteBtn.Click([](winrt::Windows::Foundation::IInspectable const&, wux::RoutedEventArgs const&) {
            bool nextMuted = !ReadLocalMuteState();
            WriteLocalMuteState(nextMuted);
            if (g_minMuteBtn) g_minMuteBtn.Content(winrt::box_value(nextMuted ? L"\uE74F" : L"\uE767"));
        });

        g_minVolSlider = wuxc::Slider();
        g_minVolSlider.Minimum(0.0);
        g_minVolSlider.Maximum(100.0);
        g_minVolSlider.Width(58.0);
        g_minVolSlider.IsThumbToolTipEnabled(false);
        g_minVolSlider.IsTabStop(false);
        g_minVolSlider.VerticalAlignment(wux::VerticalAlignment::Center);
        g_minVolSlider.Value(static_cast<double>(ReadLocalVolumeState()));
        g_minVolSlider.ValueChanged([](winrt::Windows::Foundation::IInspectable const&, wuxc::Primitives::RangeBaseValueChangedEventArgs const& e) {
            if (g_minSyncingUi) return;
            int vol = static_cast<int>(e.NewValue() + 0.5);
            if (vol < 0) vol = 0;
            if (vol > 100) vol = 100;
            WriteLocalVolumeState(vol);
            if (vol > 0 && ReadLocalMuteState()) {
                WriteLocalMuteState(false);
                if (g_minMuteBtn) g_minMuteBtn.Content(winrt::box_value(L"\uE767"));
            }
        });

        row.Children().Append(g_minPrevBtn);
        row.Children().Append(g_minPlayBtn);
        row.Children().Append(g_minNextBtn);
        row.Children().Append(g_minSeekSlider);
        row.Children().Append(g_minTimeTb);
        row.Children().Append(g_minMuteBtn);
        row.Children().Append(g_minVolSlider);
        g_minimalBar.Child(row);
    }

    if (!wuxm::VisualTreeHelper::GetParent(g_minimalBar)) {
        if (auto targetPanel = FindRootPanel(content, 0)) {
            targetPanel.Children().Append(g_minimalBar);
        }
    }
    g_minimalBar.Visibility(wux::Visibility::Visible);
    wuxc::Canvas::SetZIndex(g_minimalBar, 20);

    // Auto-dim after 3s of mouse inactivity
    POINT pt{};
    if (GetCursorPos(&pt)) {
        if (pt.x != g_minLastCursor.x || pt.y != g_minLastCursor.y) {
            g_minLastCursor = pt;
            g_minBarLastMoveTick = GetTickCount64();
        }
    }
    ULONGLONG now = GetTickCount64();
    double targetOp = (now - g_minBarLastMoveTick < 3000) ? 0.85 : 0.0;
    if (std::abs(g_minimalBar.Opacity() - targetOp) > 0.01) {
        g_minimalBar.Opacity(targetOp);
    }

    int64_t posSec = 0, durSec = 0;
    bool paused = false;
    ReadVideoStatus(posSec, durSec, paused);
    g_lastDurSec = durSec;
    g_lastPausedUi = paused;

    g_minSyncingUi = true;
    if (g_minPlayBtn) g_minPlayBtn.Content(winrt::box_value(paused ? L"\uE768" : L"\uE769"));
    bool muted = ReadLocalMuteState();
    if (g_minMuteBtn) g_minMuteBtn.Content(winrt::box_value(muted ? L"\uE74F" : L"\uE767"));
    if (g_minVolSlider) g_minVolSlider.Value(static_cast<double>(ReadLocalVolumeState()));
    if (g_minSeekSlider && durSec > 0) {
        double ratio = static_cast<double>(posSec) / static_cast<double>(durSec);
        if (ratio < 0.0) ratio = 0.0;
        if (ratio > 1.0) ratio = 1.0;
        g_minSeekSlider.Value(ratio * 1000.0);
    }
    if (g_minTimeTb) {
        auto fmtMmSs = [](int64_t s) -> std::wstring {
            wchar_t b[24]{};
            int64_t m = s / 60, sec = s % 60;
            swprintf_s(b, L"%02lld:%02lld", static_cast<long long>(m), static_cast<long long>(sec));
            return b;
        };
        g_minTimeTb.Text(fmtMmSs(posSec) + L" / " + fmtMmSs(durSec));
    }
    g_minSyncingUi = false;
}

bool SyncClockStylerLayer(wux::UIElement const& content) {
    try {
        if (auto root = FindRootPanel(content, 0)) {
            auto children = root.Children();
            for (uint32_t i = 0; i < children.Size(); i++) {
                if (auto fe = children.GetAt(i).try_as<wux::FrameworkElement>()) {
                    std::wstring name = fe.Name().c_str();
                    if (IsExternalWindhawkModElement(name) &&
                        fe.Visibility() == wux::Visibility::Visible) {
                        return true;
                    }
                }
            }
        }
    } catch (...) {}
    return false;
}

void UpdateLockScreenWidgets(wux::UIElement const& content) {
    bool showClock = true, showHud = true, swapW = false, topW = false;
    std::wstring dateLang, footer, hudMode, compatMode;
    {
        std::lock_guard<std::mutex> lock(g_htcSettingsMutex);
        showClock = g_showClock;
        dateLang = g_dateLang;
        footer = g_footerText;
        showHud = g_showHud;
        swapW = g_swapWidgets;
        topW = g_topWidgets;
        hudMode = g_hudMode;
        compatMode = g_clockStylerCompat;
    }

    try {
        HideDefaultClockAndWidgets(content, 0, true);
        g_clockStylerDetected = SyncClockStylerLayer(content);
        bool hideBuiltInClock = (compatMode == L"always") || (compatMode == L"auto" && g_clockStylerDetected);
        bool fullMode = (hudMode == L"full");
        bool minimalMode = (hudMode == L"minimal");
        EnsureClockAttached(content, fullMode && showClock && !hideBuiltInClock, swapW, topW, dateLang, footer);
        EnsureHudAttached(content, fullMode && showHud, swapW, topW);
        EnsureMinimalBarAttached(content, minimalMode);
        UpdateAdaptiveGlassTint(false);
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"WinRT error in UpdateLockScreenWidgets: 0x%08X %s", e.code().value, e.message().c_str());
    } catch (...) {}
}

namespace ToolHudDaemon {

HANDLE g_stop = nullptr;
HANDLE g_thread = nullptr;
std::atomic<bool> g_dirty{true};
bool g_iconsEnsured = false;
std::atomic<HINTERNET> g_activeHttpSession{nullptr};

std::string HttpGetUtf8(const wchar_t* host, const wchar_t* path, bool useHttps) {
    std::string out;
    if (g_stop && WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) return out;
    HINTERNET hSess = WinHttpOpen(L"WindhawkHtcWidgets/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSess) return out;
    g_activeHttpSession.store(hSess, std::memory_order_release);
    WinHttpSetTimeouts(hSess, 5000, 5000, 5000, 5000);
    HINTERNET hConn = WinHttpConnect(hSess, host, useHttps ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT, 0);
    if (hConn) {
        DWORD flags = useHttps ? WINHTTP_FLAG_SECURE : 0;
        HINTERNET hReq = WinHttpOpenRequest(hConn, L"GET", path, nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
        if (hReq) {
            if (WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
                WinHttpReceiveResponse(hReq, nullptr)) {
                DWORD status = 0, ssz = sizeof(status);
                WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &ssz, WINHTTP_NO_HEADER_INDEX);
                if (status >= 200 && status < 300) {
                    DWORD avail = 0;
                    while (WinHttpQueryDataAvailable(hReq, &avail) && avail > 0) {
                        if (g_stop && WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) break;
                        std::string chunk(avail, '\0');
                        DWORD rd = 0;
                        if (WinHttpReadData(hReq, chunk.data(), avail, &rd) && rd > 0) {
                            out.append(chunk.data(), rd);
                        } else break;
                    }
                }
            }
            WinHttpCloseHandle(hReq);
        }
        WinHttpCloseHandle(hConn);
    }
    if (HINTERNET hs = g_activeHttpSession.exchange(nullptr, std::memory_order_acq_rel)) {
        WinHttpCloseHandle(hs);
    }
    return out;
}

void EnsureIconsDownloaded() {
    if (g_iconsEnsured) return;
    static const wchar_t* kIcons[] = {
        L"sunny.png", L"partlycloudy.png", L"cloudy.png", L"pouring.png",
        L"thunder.png", L"fog.png", L"hail.png", L"snowy.png",
        L"snowy-rainy.png", L"night.png", L"cloudy-night-3.png", L"night-fog.png", L"na.png"
    };
    bool allPresent = true;
    for (const wchar_t* name : kIcons) {
        if (g_stop && WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) return;
        std::wstring dst = GetModStorageFile((std::wstring(L"weather_icons\\") + name).c_str());
        if (dst.empty()) continue;
        if (GetFileAttributesW(dst.c_str()) == INVALID_FILE_ATTRIBUTES) {
            std::wstring urlPath = L"/iamBiB/lovelace-htc-flipclock-weather/master/dist/themes/icons/htc/";
            urlPath += name;
            std::string data = HttpGetUtf8(L"raw.githubusercontent.com", urlPath.c_str(), true);
            if (!data.empty()) {
                HANDLE h = CreateFileW(dst.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
                if (h != INVALID_HANDLE_VALUE) {
                    DWORD wr = 0;
                    WriteFile(h, data.data(), static_cast<DWORD>(data.size()), &wr, nullptr);
                    CloseHandle(h);
                }
            } else {
                allPresent = false;
            }
        }
    }
    g_iconsEnsured = allPresent;
}

bool JsonExtractDouble(const std::string& json, const char* key, size_t startPos, double& outVal) {
    std::string pat = std::string("\"") + key + "\":";
    size_t p = json.find(pat, startPos);
    if (p == std::string::npos) return false;
    p += pat.size();
    while (p < json.size() && (json[p] == ' ' || json[p] == '\t')) p++;
    char* endp = nullptr;
    outVal = strtod(json.c_str() + p, &endp);
    return endp != json.c_str() + p;
}

bool JsonExtractString(const std::string& json, const char* key, size_t startPos, std::string& outStr) {
    std::string pat = std::string("\"") + key + "\":\"";
    size_t p = json.find(pat, startPos);
    if (p == std::string::npos) return false;
    p += pat.size();
    size_t e = json.find('"', p);
    if (e == std::string::npos) return false;
    outStr = json.substr(p, e - p);
    return true;
}

std::vector<double> JsonExtractDoubleArray(const std::string& json, const char* key, size_t startPos) {
    std::vector<double> res;
    std::string pat = std::string("\"") + key + "\":[";
    size_t p = json.find(pat, startPos);
    if (p == std::string::npos) return res;
    p += pat.size();
    size_t e = json.find(']', p);
    if (e == std::string::npos) return res;
    const char* cur = json.c_str() + p;
    const char* stop = json.c_str() + e;
    while (cur < stop) {
        char* endp = nullptr;
        double v = strtod(cur, &endp);
        if (endp == cur) { cur++; continue; }
        res.push_back(v);
        cur = endp;
        if (cur < stop && *cur == ',') cur++;
    }
    return res;
}

std::vector<std::string> JsonExtractStringArray(const std::string& json, const char* key, size_t startPos) {
    std::vector<std::string> res;
    std::string pat = std::string("\"") + key + "\":[";
    size_t p = json.find(pat, startPos);
    if (p == std::string::npos) return res;
    p += pat.size();
    size_t e = json.find(']', p);
    if (e == std::string::npos) return res;
    while (p < e) {
        size_t q1 = json.find('"', p);
        if (q1 == std::string::npos || q1 >= e) break;
        size_t q2 = json.find('"', q1 + 1);
        if (q2 == std::string::npos || q2 > e) break;
        res.push_back(json.substr(q1 + 1, q2 - q1 - 1));
        p = q2 + 1;
    }
    return res;
}

std::string WmoToIcon(int code, int hour) {
    bool isDay = (hour >= 6 && hour < 19);
    if (code == 0) return isDay ? "sunny.png" : "night.png";
    if (code == 1 || code == 2) return isDay ? "partlycloudy.png" : "cloudy-night-3.png";
    if (code == 3) return "cloudy.png";
    if (code == 45 || code == 48) return isDay ? "fog.png" : "night-fog.png";
    if ((code >= 51 && code <= 65) || code == 80 || code == 81) return "pouring.png";
    if (code >= 71 && code <= 75) return "snowy.png";
    if (code == 82 || code == 95) return "thunder.png";
    if (code == 96 || code == 99) return "hail.png";
    return isDay ? "partlycloudy.png" : "cloudy-night-3.png";
}

struct LangPack {
    const char* code;
    const char* feels;
    const char* wind;
    const char* kmh;
    const char* rainAtFmt; // "%s" and "%d%%"
    const char* noRain;
    const char* netOk;
    const char* offline;
    const char* wmo[10]; // clear, mostlyClear, partlyCloudy, overcast, fog, drizzle, rain, snow, thunder, cloudy
};

const LangPack& GetLangPack(const std::string& code) {
    static const LangPack kPacks[] = {
        {"ru", "Ощущается", "Ветер", "км/ч", "Дождь ожидается в %s (%d%%)", "Осадков не ожидается", "Сеть OK", "Оффлайн",
         {"Ясно", "Малооблачно", "Переменная облачность", "Пасмурно", "Туман", "Морось", "Дождь", "Снег", "Гроза", "Облачно"}},
        {"es", "Sensación", "Viento", "km/h", "Lluvia a las %s (%d%%)", "Sin precipitaciones", "Red OK", "Sin red",
         {"Despejado", "Poco nuboso", "Parcialmente nublado", "Nublado", "Niebla", "Llovizna", "Lluvia", "Nieve", "Tormenta", "Nublado"}},
        {"de", "Gefühlt", "Wind", "km/h", "Regen um %s (%d%%)", "Kein Niederschlag", "Netz OK", "Offline",
         {"Klar", "Heiter", "Teilweise bewölkt", "Bedeckt", "Nebel", "Nieselregen", "Regen", "Schnee", "Gewitter", "Bewölkt"}},
        {"fr", "Ressenti", "Vent", "km/h", "Pluie à %s (%d%%)", "Aucune pluie prévue", "Réseau OK", "Hors ligne",
         {"Dégagé", "Peu nuageux", "Partiellement nuageux", "Couvert", "Brouillard", "Bruine", "Pluie", "Neige", "Orage", "Nuageux"}},
        {"uk", "Відчувається", "Вітер", "км/год", "Дощ очікується о %s (%d%%)", "Опадів не очікується", "Мережа OK", "Офлайн",
         {"Ясно", "Малохмарно", "Мінлива хмарність", "Хмарно", "Туман", "Мряка", "Дощ", "Сніг", "Гроза", "Хмарно"}},
        {"it", "Percepita", "Viento", "km/h", "Pioggia alle %s (%d%%)", "Nessuna pioggia", "Rete OK", "Offline",
         {"Sereno", "Poco nuvoloso", "Parzialmente nuvoloso", "Nuvoloso", "Nebbia", "Pioviggine", "Pioggia", "Neve", "Temporale", "Nuvoloso"}},
        {"pt", "Sensação", "Vento", "km/h", "Chuva às %s (%d%%)", "Sem chuva prevista", "Rede OK", "Offline",
         {"Céu limpo", "Poucas nuvens", "Parcialmente nublado", "Nublado", "Nevoeiro", "Chuvisco", "Chuva", "Neve", "Trovoada", "Nublado"}},
        {"pl", "Odczuwalna", "Wiatr", "km/h", "Deszcz o %s (%d%%)", "Brak opadów", "Sieć OK", "Offline",
         {"Bezchmurnie", "Przeważnie pogodnie", "Częściowe zachmurzenie", "Pochmurno", "Mgła", "Mżawka", "Deszcz", "Śnieg", "Burza", "Pochmurno"}},
        {"tr", "Hissedilen", "Rüzgar", "km/s", "%s yağmur (%d%%)", "Yağış beklenmiyor", "Ağ OK", "Çevrimdışı",
         {"Açık", "Az bulutlu", "Parçalı bulutlu", "Kapalı", "Sisli", "Çisenti", "Yağmur", "Kar", "Fırtına", "Bulutlu"}},
        {"ja", "体感", "風速", "km/h", "%s頃に雨 (%d%%)", "降水の予定なし", "接続 OK", "オフライン",
         {"快晴", "晴れ", "一部曇り", "曇り", "霧", "霧雨", "雨", "雪", "雷雨", "曇り"}},
        {"zh", "体感", "风速", "km/h", "预计 %s 有雨 (%d%%)", "无明显降水", "网络正常", "离线",
         {"晴", "少云", "多云", "阴", "雾", "毛毛雨", "雨", "雪", "雷暴", "多云"}},
        {"ko", "체감", "바람", "km/h", "%s 비 예상 (%d%%)", "강수 예정 없음", "네트워크 OK", "오프라인",
         {"맑음", "대체로 맑음", "구름 조금", "흐림", "안개", "이슬비", "비", "눈", "뇌우", "흐림"}},
        {"ar", "المحسوسة", "الرياح", "كم/س", "مطر متوقع %s (%d%%)", "لا أمطار متوقعة", "الشبكة OK", "غير متصل",
         {"صحو", "صافي غالباً", "غائم جزئياً", "غائم", "ضباب", "رذاذ", "مطر", "ثلج", "عاصفة", "غائم"}},
        {"nl", "Gevoel", "Wind", "km/h", "Regen om %s (%d%%)", "Geen neerslag", "Netwerk OK", "Offline",
         {"Helder", "Licht bewolkt", "Half bewolkt", "Bewolkt", "Mist", "Motregen", "Regen", "Sneeuw", "Onweer", "Bewolkt"}},
        {"sv", "Känns som", "Vind", "km/h", "Regn kl %s (%d%%)", "Ingen nederbörd", "Nät OK", "Offline",
         {"Klart", "Mestadels klart", "Halvklart", "Mulet", "Dimma", "Duggregn", "Regn", "Snö", "Åska", "Molnigt"}},
        {"cs", "Pocitově", "Vítr", "km/h", "Déšť v %s (%d%%)", "Bez srážek", "Síť OK", "Offline",
         {"Jasno", "Skoro jasno", "Polojasno", "Zataženo", "Mlha", "Mrholení", "Déšť", "Sníh", "Bouřka", "Oblačno"}},
        {"hu", "Hőérzet", "Szél", "km/h", "Eső %s körül (%d%%)", "Nincs csapadék", "Hálózat OK", "Offline",
         {"Derült", "Gyengén felhős", "Részben felhős", "Borult", "Köd", "Szitálás", "Eső", "Hó", "Zivatar", "Felhős"}},
        {"ro", "Resimțită", "Vânt", "km/h", "Ploaie la %s (%d%%)", "Fără precipitații", "Rețea OK", "Offline",
         {"Senin", "Mai mult senin", "Parțial noros", "Înnorat", "Ceață", "Burniță", "Ploaie", "Ninsoare", "Furtună", "Noros"}},
        {"el", "Αίσθηση", "Άνεμος", "χλμ/ώ", "Βροχή στις %s (%d%%)", "Χωρίς βροχόπτωση", "Δίκτυο OK", "Εκτός σύνδεσης",
         {"Αίθριος", "Κυρίως αίθριος", "Αραιή συννεφιά", "Συννεφιά", "Ομίχλη", "Ψιχάλα", "Βροχή", "Χιόνι", "Καταιγίδα", "Νεφελώδης"}},
        {"he", "מורגשת", "רוח", "קמ״ש", "גשם צפוי ב-%s (%d%%)", "אין צפי למשקעים", "רשת OK", "לא מקוון",
         {"בהיר", "בהיר לרוב", "מעונן חלקית", "מעונן", "ערפל", "טפטוף", "גשם", "שלג", "סופה", "מעונן"}},
        {"vi", "Cảm giác", "Gió", "km/h", "Dự báo mưa lúc %s (%d%%)", "Không có mưa", "Mạng OK", "Ngoại tuyến",
         {"Quang đãng", "Ít mây", "Mây rải rác", "Nhiều mây", "Sương mù", "Mưa phùn", "Mưa", "Tuyết", "Giông", "Có mây"}},
        {"id", "Terasa", "Angin", "km/j", "Hujan pukul %s (%d%%)", "Tidak ada hujan", "Jaringan OK", "Luring",
         {"Cerah", "Cerah berawan", "Berawan sebagian", "Mendung", "Kabut", "Gerimis", "Hujan", "Salju", "Badai", "Berawan"}},
        {"th", "รู้สึกเหมือน", "ลม", "กม./ชม.", "คาดว่ามีฝน %s (%d%%)", "ไม่มีฝนตก", "เน็ต OK", "ออฟไลน์",
         {"ท้องฟ้าแจ่มใส", "โปร่งใส", "มีเมฆบางส่วน", "มีเมฆมาก", "หมอก", "ฝนปรอย", "ฝนตก", "หิมะ", "พายุฝนฟ้าคะนอง", "มีเมฆ"}},
        {"fi", "Tuntuu", "Tuuli", "km/h", "Sadetta klo %s (%d%%)", "Ei sadetta", "Verkko OK", "Offline",
         {"Selkeää", "Melko selkeää", "Puolipilvistä", "Pilvistä", "Sumua", "Tihkua", "Sadetta", "Lunta", "Ukkosta", "Pilvistä"}},
        {"da", "Føles som", "Vind", "km/t", "Regn kl. %s (%d%%)", "Ingen nedbør", "Net OK", "Offline",
         {"Klart", "Mest klart", "Delvist skyet", "Overskyet", "Tåge", "Finregn", "Regn", "Sne", "Tordenvejr", "Skyet"}},
        {"nb", "Føles som", "Vind", "km/t", "Regn kl. %s (%d%%)", "Ingen nedbør", "Nett OK", "Frakoblet",
         {"Klart", "Lettskyet", "Delvis skyet", "Overskyet", "Tåke", "Yr", "Regn", "Snø", "Tordenvær", "Skyet"}},
        {"hi", "महसूस", "हवा", "किमी/घं", "%s बजे बारिश (%d%%)", "बारिश की संभावना नहीं", "नेटवर्क OK", "ऑफ़लाइन",
         {"साफ़", "हल्के बादल", "आंशिक बादल", "घने बादल", "कोहरा", "बूंदाबांदी", "बारिश", "बर्फ़", "आंधी-तूफ़ान", "बादल"}},
        {"en", "Feels like", "Wind", "km/h", "Rain expected at %s (%d%%)", "No precipitation expected", "Net OK", "Offline",
         {"Clear", "Mostly clear", "Partly cloudy", "Overcast", "Fog", "Drizzle", "Rain", "Snow", "Thunderstorm", "Cloudy"}},
    };
    for (const auto& p : kPacks) {
        if (code == p.code) return p;
    }
    return kPacks[sizeof(kPacks) / sizeof(kPacks[0]) - 1]; // en fallback
}

std::string WmoToDesc(int code, const std::string& langCode) {
    const auto& lp = GetLangPack(langCode);
    if (code == 0) return lp.wmo[0];
    if (code == 1) return lp.wmo[1];
    if (code == 2) return lp.wmo[2];
    if (code == 3) return lp.wmo[3];
    if (code == 45 || code == 48) return lp.wmo[4];
    if (code == 51 || code == 53 || code == 55) return lp.wmo[5];
    if (code == 61 || code == 63 || code == 65 || code == 80 || code == 81) return lp.wmo[6];
    if (code == 71 || code == 73 || code == 75) return lp.wmo[7];
    if (code == 82 || code == 95 || code == 96 || code == 99) return lp.wmo[8];
    return lp.wmo[9];
}

std::string UrlEncodeUtf8(const std::string& s) {
    std::string out;
    char hex[4]{};
    for (unsigned char c : s) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.') {
            out.push_back(static_cast<char>(c));
        } else if (c == ' ') {
            out += "%20";
        } else {
            snprintf(hex, sizeof(hex), "%%%02X", c);
            out += hex;
        }
    }
    return out;
}

std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (len <= 1) return "";
    std::string s(len - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, s.data(), len - 1, nullptr, nullptr);
    return s;
}

std::string GetGpuText() {
    HANDLE hRead = nullptr, hWrite = nullptr;
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    if (CreatePipe(&hRead, &hWrite, &sa, 0)) {
        SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);
        STARTUPINFOW si{sizeof(si)};
        si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
        si.hStdOutput = hWrite;
        si.hStdError = hWrite;
        si.wShowWindow = SW_HIDE;
        wchar_t exePath[MAX_PATH]{};
        wchar_t winDir[MAX_PATH]{};
        GetWindowsDirectoryW(winDir, MAX_PATH);
        swprintf_s(exePath, L"%s\\Sysnative\\nvidia-smi.exe", winDir);
        if (GetFileAttributesW(exePath) == INVALID_FILE_ATTRIBUTES) {
            swprintf_s(exePath, L"%s\\System32\\nvidia-smi.exe", winDir);
        }
        PROCESS_INFORMATION pi{};
        wchar_t cmd[] = L"nvidia-smi.exe --query-gpu=utilization.gpu,temperature.gpu --format=csv,noheader,nounits";
        if (GetFileAttributesW(exePath) != INVALID_FILE_ATTRIBUTES &&
            CreateProcessW(exePath, cmd, nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
            CloseHandle(hWrite);
            hWrite = nullptr;
            if (WaitForSingleObject(pi.hProcess, 1500) == WAIT_TIMEOUT) {
                TerminateProcess(pi.hProcess, 1);
            }
            char buf[256]{};
            DWORD rd = 0;
            ReadFile(hRead, buf, sizeof(buf) - 1, &rd, nullptr);
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
            int util = 0, temp = 0;
            if (rd > 0 && sscanf(buf, "%d, %d", &util, &temp) == 2) {
                CloseHandle(hRead);
                char res[64]{};
                snprintf(res, sizeof(res), "GPU %d%% \xE2\x80\xA2 %d\xC2\xB0", util, temp);
                return res;
            }
        }
        if (hWrite) CloseHandle(hWrite);
        CloseHandle(hRead);
    }
    DISPLAY_DEVICEW dd{sizeof(dd)};
    if (EnumDisplayDevicesW(nullptr, 0, &dd, 0)) {
        std::string name = WideToUtf8(dd.DeviceString);
        if (name.size() > 16) name = name.substr(0, 16);
        if (!name.empty()) return name;
    }
    return "GPU OK";
}

std::string GetRamText() {
    MEMORYSTATUSEX ms{sizeof(ms)};
    GlobalMemoryStatusEx(&ms);
    double total = static_cast<double>(ms.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
    double used = static_cast<double>(ms.ullTotalPhys - ms.ullAvailPhys) / (1024.0 * 1024.0 * 1024.0);
    char buf[64]{};
    snprintf(buf, sizeof(buf), "RAM %.1f/%.0fG", used, total);
    return buf;
}

std::string GetBatteryText() {
    SYSTEM_POWER_STATUS sps{};
    GetSystemPowerStatus(&sps);
    if (sps.BatteryLifePercent == 255) return "AC";
    char buf[32]{};
    snprintf(buf, sizeof(buf), "%s %u%%", (sps.ACLineStatus == 1) ? "\xE2\x9A\xA1" : "\xF0\x9F\x94\x8B", sps.BatteryLifePercent);
    return buf;
}

std::string GetNetText(const std::string& langCode) {
    DWORD ifIdx = 0;
    bool online = GetBestInterface(0x08080808, &ifIdx) == NO_ERROR;
    const auto& lp = GetLangPack(langCode);
    return online ? lp.netOk : lp.offline;
}

void FetchWeatherLines(std::vector<std::string>& weatherLines, std::string& sunLine, const std::string& langCode, const std::string& locQuery) {
    double lat = 0.0, lon = 0.0;
    bool hasCoords = false;
    std::string city = "LOCAL";

    if (locQuery.empty()) {
        std::string ipJson = HttpGetUtf8(L"ip-api.com", L"/json/?fields=lat,lon,city", false);
        if (JsonExtractDouble(ipJson, "lat", 0, lat) && JsonExtractDouble(ipJson, "lon", 0, lon)) {
            hasCoords = true;
            JsonExtractString(ipJson, "city", 0, city);
        }
    } else {
        double pLat = 0.0, pLon = 0.0;
        if (sscanf(locQuery.c_str(), "%lf , %lf", &pLat, &pLon) == 2) {
            lat = pLat; lon = pLon; hasCoords = true;
            char cb[48]{};
            snprintf(cb, sizeof(cb), "%.2f, %.2f", lat, lon);
            city = cb;
        } else {
            std::string path = "/v1/search?name=" + UrlEncodeUtf8(locQuery) + "&count=1&format=json";
            std::wstring wpath(path.begin(), path.end());
            std::string geo = HttpGetUtf8(L"geocoding-api.open-meteo.com", wpath.c_str(), true);
            if (JsonExtractDouble(geo, "latitude", 0, lat) && JsonExtractDouble(geo, "longitude", 0, lon)) {
                hasCoords = true;
                JsonExtractString(geo, "name", 0, city);
            }
        }
    }

    if (!hasCoords) return;
    if (g_stop && WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) return;
    for (char& c : city) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));

    wchar_t wpath[320]{};
    swprintf_s(wpath, L"/v1/forecast?latitude=%.4f&longitude=%.4f&current=temperature_2m,apparent_temperature,weather_code,wind_speed_10m,is_day&hourly=temperature_2m,precipitation_probability,weather_code&daily=sunrise,sunset&forecast_days=2&timezone=auto", lat, lon);
    std::string fc = HttpGetUtf8(L"api.open-meteo.com", wpath, true);
    size_t curPos = fc.find("\"current\":{");
    size_t hrPos = fc.find("\"hourly\":{");
    if (curPos == std::string::npos || hrPos == std::string::npos) return;

    double temp = 0, feels = 0, wind = 0, wcode = 0, isDay = 1;
    JsonExtractDouble(fc, "temperature_2m", curPos, temp);
    JsonExtractDouble(fc, "apparent_temperature", curPos, feels);
    JsonExtractDouble(fc, "wind_speed_10m", curPos, wind);
    JsonExtractDouble(fc, "weather_code", curPos, wcode);
    JsonExtractDouble(fc, "is_day", curPos, isDay);

    auto times = JsonExtractStringArray(fc, "time", hrPos);
    auto temps = JsonExtractDoubleArray(fc, "temperature_2m", hrPos);
    auto probs = JsonExtractDoubleArray(fc, "precipitation_probability", hrPos);
    auto codes = JsonExtractDoubleArray(fc, "weather_code", hrPos);

    SYSTEMTIME st{};
    GetLocalTime(&st);
    char nowIso[32]{};
    snprintf(nowIso, sizeof(nowIso), "%04d-%02d-%02dT%02d:%02d", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute);

    const auto& lp = GetLangPack(langCode);
    std::vector<std::string> slots;
    std::string rainAlert;
    std::string alertIcon = "pouring.png";
    std::string fogTime, frostTime;
    int frostTemp = 0;
    bool hasFog = false, hasFrost = false;
    int futureIdx = 0;
    for (size_t i = 0; i < times.size() && i < temps.size() && i < probs.size() && i < codes.size(); i++) {
        if (times[i] <= nowIso) continue;
        std::string hhmm = (times[i].size() >= 16) ? times[i].substr(11, 5) : "00:00";
        int hr = atoi(hhmm.c_str());
        int p = static_cast<int>(probs[i] + 0.5);
        int t = static_cast<int>(temps[i] + (temps[i] >= 0 ? 0.5 : -0.5));
        int wc = static_cast<int>(codes[i]);
        if (slots.size() < 4) {
            char sb[96]{};
            if (p >= 20) {
                snprintf(sb, sizeof(sb), "%s|%s|%d\xC2\xB0|%d%%", WmoToIcon(wc, hr).c_str(), hhmm.c_str(), t, p);
            } else {
                snprintf(sb, sizeof(sb), "%s|%s|%d\xC2\xB0|", WmoToIcon(wc, hr).c_str(), hhmm.c_str(), t);
            }
            slots.push_back(sb);
        }
        if (rainAlert.empty() && p >= 40) {
            char rb[160]{};
            if (wc == 96 || wc == 99) {
                alertIcon = "hail.png";
                snprintf(rb, sizeof(rb), (langCode == "ru") ? "\xD0\x93\xD1\x80\xD0\xB0\xD0\xB4 \xD0\xB2 %s (%d%%)" : "Hail expected at %s (%d%%)", hhmm.c_str(), p);
            } else if (wc >= 95) {
                alertIcon = "thunder.png";
                snprintf(rb, sizeof(rb), "%s: %s (%d%%)", lp.wmo[8], hhmm.c_str(), p);
            } else if ((wc >= 71 && wc <= 77) || wc == 85 || wc == 86) {
                alertIcon = "snowy.png";
                snprintf(rb, sizeof(rb), "%s: %s (%d%%)", lp.wmo[7], hhmm.c_str(), p);
            } else {
                alertIcon = "pouring.png";
                snprintf(rb, sizeof(rb), lp.rainAtFmt, hhmm.c_str(), p);
            }
            rainAlert = rb;
        }
        if (futureIdx < 12) {
            if (!hasFog && (wc == 45 || wc == 48)) { hasFog = true; fogTime = hhmm; }
            if (!hasFrost && t <= 0) { hasFrost = true; frostTime = hhmm; frostTemp = t; }
        }
        futureIdx++;
        if (slots.size() >= 4 && !rainAlert.empty()) break;
    }
    while (slots.size() < 4) slots.push_back("na.png|--:--|--\xC2\xB0|");
    if (rainAlert.empty()) {
        char rb[160]{};
        if (hasFog) {
            alertIcon = "fog.png";
            snprintf(rb, sizeof(rb), "%s: %s", lp.wmo[4], fogTime.c_str());
            rainAlert = rb;
        } else if (hasFrost || temp <= 0.0) {
            alertIcon = "snowy.png";
            int ft = hasFrost ? frostTemp : static_cast<int>(temp + (temp >= 0 ? 0.5 : -0.5));
            if (hasFrost) {
                snprintf(rb, sizeof(rb), (langCode == "ru") ? "\xD0\x97\xD0\xB0\xD0\xBC\xD0\xBE\xD1\x80\xD0\xBE\xD0\xB7\xD0\xBA\xD0\xB8 %d\xC2\xB0 (%s)" : "Frost %d\xC2\xB0 at %s", ft, frostTime.c_str());
            } else {
                snprintf(rb, sizeof(rb), (langCode == "ru") ? "\xD0\x9C\xD0\xBE\xD1\x80\xD0\xBE\xD0\xB7 %d\xC2\xB0" : "Freezing %d\xC2\xB0", ft);
            }
            rainAlert = rb;
        } else if (wind >= 35.0) {
            alertIcon = "partlycloudy.png";
            snprintf(rb, sizeof(rb), "%s %d %s", lp.wind, static_cast<int>(wind + 0.5), lp.kmh);
            rainAlert = rb;
        } else if (temp >= 30.0) {
            alertIcon = "sunny.png";
            snprintf(rb, sizeof(rb), "%s %d\xC2\xB0", lp.feels, static_cast<int>(feels + 0.5));
            rainAlert = rb;
        } else {
            alertIcon = "pouring.png";
            rainAlert = lp.noRain;
        }
    }
    rainAlert = alertIcon + "|" + rainAlert;
    char l1[32]{}, l2[128]{}, l3[128]{};
    snprintf(l1, sizeof(l1), "%d\xC2\xB0", static_cast<int>(temp + (temp >= 0 ? 0.5 : -0.5)));
    snprintf(l2, sizeof(l2), "%s  \xE2\x80\xA2  %s", city.c_str(), WmoToDesc(static_cast<int>(wcode), langCode).c_str());
    snprintf(l3, sizeof(l3), "%s %d\xC2\xB0  \xE2\x80\xA2  %s %d %s",
             lp.feels, static_cast<int>(feels + 0.5),
             lp.wind, static_cast<int>(wind + 0.5), lp.kmh);

    weatherLines = {
        WmoToIcon(static_cast<int>(wcode), (isDay >= 0.5) ? 12 : 0),
        l1, l2, l3,
        slots[0], slots[1], slots[2], slots[3],
        rainAlert
    };

    size_t dailyPos = fc.find("\"daily\":{");
    if (dailyPos != std::string::npos) {
        auto sunrises = JsonExtractStringArray(fc, "sunrise", dailyPos);
        auto sunsets = JsonExtractStringArray(fc, "sunset", dailyPos);
        if (!sunrises.empty() && sunrises[0].size() >= 16 && !sunsets.empty() && sunsets[0].size() >= 16) {
            sunLine = sunrises[0].substr(11, 5) + "|" + sunsets[0].substr(11, 5);
        }
    }
}

DWORD WINAPI DaemonThreadProc(LPVOID) {
    std::vector<std::string> weatherLines = {
        "partlycloudy.png", "--\xC2\xB0", "WEATHER  \xE2\x80\xA2  ...", "--",
        "na.png|--:--|--\xC2\xB0|", "na.png|--:--|--\xC2\xB0|",
        "na.png|--:--|--\xC2\xB0|", "na.png|--:--|--\xC2\xB0|", ""
    };

    std::string sunLine = "06:15|18:30";
    ULONGLONG lastWeatherTick = 0;
    std::wstring lockFlagPath = GetModStorageFile(UserScopedFile(L"lock_visible", L"").c_str());

    do {
        if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) break;

        auto modeSet = WindhawkUtils::StringSetting::make(L"hudMode");
        std::wstring hudMode = (*modeSet.get()) ? modeSet.get() : L"full";
        bool showHud = Wh_GetIntSetting(L"showHud") != 0;
        if (hudMode != L"full" || !showHud) {
            g_dirty.store(false);
            continue;
        }

        if (lockFlagPath.empty()) {
            lockFlagPath = GetModStorageFile(UserScopedFile(L"lock_visible", L"").c_str());
        }
        bool lockVisible = (!lockFlagPath.empty() && GetFileAttributesW(lockFlagPath.c_str()) != INVALID_FILE_ATTRIBUTES);
        bool initialRun = (lastWeatherTick == 0);
        if (!lockVisible && !initialRun && !g_dirty.load()) {
            continue;
        }

        EnsureIconsDownloaded();
        if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) break;

        auto locSet = WindhawkUtils::StringSetting::make(L"location");
        std::string locQuery = WideToUtf8(locSet.get());

        auto langSet = WindhawkUtils::StringSetting::make(L"dateLang");
        std::string langCode = (*langSet.get()) ? WideToUtf8(langSet.get()) : "auto";
        for (char& c : langCode) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        if (langCode.empty() || langCode == "auto") {
            wchar_t iso[16]{};
            if (GetLocaleInfoW(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT), LOCALE_SISO639LANGNAME, iso, 16) > 0) {
                langCode = WideToUtf8(iso);
                for (char& c : langCode) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
            } else {
                langCode = "en";
            }
        }

        ULONGLONG now = GetTickCount64();
        std::wstring dst = GetModStorageFile(UserScopedFile(L"hud", L".txt").c_str());
        bool hudMissing = (!dst.empty() && GetFileAttributesW(dst.c_str()) == INVALID_FILE_ATTRIBUTES);
        bool needWrite = lockVisible || initialRun || hudMissing || g_dirty.load();
        if (g_dirty.exchange(false) || initialRun || (now - lastWeatherTick) >= 900000ULL) {
            FetchWeatherLines(weatherLines, sunLine, langCode, locQuery);
            lastWeatherTick = now;
        }

        if (needWrite) {
            std::string telemetry = GetGpuText() + "|" + GetRamText() + "|" + GetBatteryText() + "|" + GetNetText(langCode);
            std::string out;
            for (const auto& s : weatherLines) { out += s; out.push_back('\n'); }
            out += telemetry + "\n" + sunLine;
            std::wstring tmp = GetModStorageFile(UserScopedFile(L"hud", L".txt.tmp").c_str());
            if (!tmp.empty() && !dst.empty()) {
                HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
                if (h != INVALID_HANDLE_VALUE) {
                    DWORD wr = 0;
                    WriteFile(h, out.data(), static_cast<DWORD>(out.size()), &wr, nullptr);
                    CloseHandle(h);
                    if (MoveFileExW(tmp.c_str(), dst.c_str(), MOVEFILE_REPLACE_EXISTING)) {
                        if (initialRun) AppLog(L"DAEMON", L"Wrote initial hud.txt (%zu bytes)", out.size());
                    }
                }
            }
        }
    } while (WaitForSingleObject(g_stop, 4000) == WAIT_TIMEOUT || g_dirty.load());
    return 0;
}

} // namespace ToolHudDaemon



BOOL CALLBACK FindLockCoreWindowProc(HWND hwnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;
    wchar_t cls[128]{};
    if (GetClassNameW(hwnd, cls, 128) && wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hwnd;
        return FALSE;
    }
    return TRUE;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);
struct RunFromWindowThreadParam {
    RunFromWindowThreadProc_t proc;
    PVOID procParam;
};
static UINT g_runFromWindowThreadMsg = 0;

static LRESULT CALLBACK RunFromWindowThreadHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp->message == g_runFromWindowThreadMsg) {
            auto* param = reinterpret_cast<RunFromWindowThreadParam*>(cwp->lParam);
            param->proc(param->procParam);
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, PVOID procParam) {
    if (!g_runFromWindowThreadMsg) {
        g_runFromWindowThreadMsg = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    }
    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) return false;
    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunFromWindowThreadHookProc, nullptr, dwThreadId);
    if (!hook) return false;
    RunFromWindowThreadParam param{proc, procParam};
    SendMessageW(hWnd, g_runFromWindowThreadMsg, 0, reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

static void RemoveFromParentPanel(wux::UIElement const& elem) {
    if (!elem) return;
    try {
        if (auto parent = wuxm::VisualTreeHelper::GetParent(elem).try_as<wuxc::Panel>()) {
            uint32_t idx = 0;
            if (parent.Children().IndexOf(elem, idx)) {
                parent.Children().RemoveAt(idx);
            }
        }
    } catch (...) {}
}

static void WINAPI TeardownOnUiThread(PVOID) {
    if (HHOOK hook = g_getMessageHook.exchange(nullptr)) {
        UnhookWindowsHookEx(hook);
    }
    try {
        if (g_videoFadeSb) {
            g_videoFadeSb.Stop();
            g_videoFadeSb = nullptr;
        }
        g_videoFadeInPending.store(false, std::memory_order_relaxed);
        if (g_hudWeatherSb) {
            g_hudWeatherSb.Stop();
            g_hudWeatherSb = nullptr;
        }
        if (g_hudAnimCanvas) {
            g_hudAnimCanvas.Children().Clear();
            g_hudAnimCanvas = nullptr;
        }
        if (g_clockFlipTiles) {
            for (auto& t : *g_clockFlipTiles) {
                if (t.flipSb) { try { t.flipSb.Stop(); } catch (...) {} t.flipSb = nullptr; }
                t.topTb = nullptr;
                t.botTb = nullptr;
                t.flapGrid = nullptr;
                t.flapTb = nullptr;
                t.flapProj = nullptr;
                t.foldShadow = nullptr;
            }
            g_clockFlipTiles.reset();
        }
        if (g_mediaPlayer) {
            if (g_mediaOpenedToken.value) { g_mediaPlayer.MediaOpened(g_mediaOpenedToken); g_mediaOpenedToken = {}; }
            if (g_mediaFailedToken.value) { g_mediaPlayer.MediaFailed(g_mediaFailedToken); g_mediaFailedToken = {}; }
            if (g_mediaEndedToken.value) { g_mediaPlayer.MediaEnded(g_mediaEndedToken); g_mediaEndedToken = {}; }
            g_mediaPlayer.Pause();
            g_mediaPlayer.Source(nullptr);
            g_mediaPlayer.Close();
            g_mediaPlayer = nullptr;
        }
        if (g_videoBlackBg) {
            RemoveFromParentPanel(g_videoBlackBg);
            g_videoBlackBg = nullptr;
        }
        if (g_videoFadeOverlay) {
            RemoveFromParentPanel(g_videoFadeOverlay);
            g_videoFadeOverlay = nullptr;
        }
        if (g_mediaElement) {
            g_mediaElement.SetMediaPlayer(nullptr);
            RemoveFromParentPanel(g_mediaElement);
            g_mediaElement = nullptr;
        }
        RemoveFromParentPanel(g_clockBorder);
        RemoveFromParentPanel(g_hudBorder);
        RemoveFromParentPanel(g_minimalBar);
        for (const auto& s : g_savedOpacities) {
            if (auto el = s.elem.get()) { try { el.Opacity(s.origOpacity); } catch (...) {} }
        }
        g_savedOpacities.clear();
        for (const auto& s : g_savedVisibilities) {
            if (auto el = s.elem.get()) { try { el.Visibility(s.origVis); } catch (...) {} }
        }
        g_savedVisibilities.clear();
        if (g_savedPanelBgs) {
            for (const auto& s : *g_savedPanelBgs) {
                if (auto p = s.panel.get()) { try { p.Background(s.origBg); } catch (...) {} }
            }
            g_savedPanelBgs.reset();
        }

        g_minimalBar = nullptr;
        g_minPrevBtn = nullptr; g_minPlayBtn = nullptr; g_minNextBtn = nullptr; g_minMuteBtn = nullptr;
        g_minSeekSlider = nullptr; g_minVolSlider = nullptr; g_minTimeTb = nullptr;
        g_clockBorder = nullptr; g_clockLayoutBadge = nullptr; g_clockLayoutTb = nullptr;
        g_clockDateTb = nullptr; g_clockCapsBadge = nullptr; g_clockCapsTb = nullptr;
        g_clockFooterTb = nullptr; g_clockMediaPill = nullptr; g_clockMediaTb = nullptr;
        g_clockPrevBtn = nullptr; g_clockPlayBtn = nullptr; g_clockMuteBtn = nullptr; g_clockNextBtn = nullptr;
        g_clockProgressFill = nullptr; g_clockVolumeFill = nullptr; g_clockVolumeThumb = nullptr;
        g_hudBorder = nullptr; g_hudHeroIcon = nullptr; g_hudRainIcon = nullptr; g_hudRainIconName.clear();
        if (g_weatherPreviewTimer) { g_weatherPreviewTimer.Stop(); g_weatherPreviewTimer = nullptr; }
        g_weatherPreviewIdx = -1; g_forceNightTint = false;
        g_hudHourIcons.reset();
        g_hudHourTimes.reset();
        g_hudHourTemps.reset();
        g_hudHourProbs.reset();
        g_hudTelemetryTexts.reset();
        g_hudLines.reset();
    } catch (...) {}
}

void SetLockVisibleFlag(bool visible) {
    std::wstring flagPath = GetModStorageFile(UserScopedFile(L"lock_visible", L"").c_str());
    if (flagPath.empty()) return;
    if (visible) {
        HANDLE h = CreateFileW(flagPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                               nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    } else {
        DeleteFileW(flagPath.c_str());
    }
}

LRESULT CALLBACK LockAppGetMessageHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0 && lParam) {
        HWND hwnd = g_coreWindow.load();
        if (hwnd) {
            ULONGLONG now = GetTickCount64();
            static ULONGLONG s_firstHookTick = 0;
            if (s_firstHookTick == 0) s_firstHookTick = now;
            if (now - s_firstHookTick >= 500 && now - g_lastTick >= 350) {
                g_lastTick = now;
                if (IsWindowVisible(hwnd)) {
                    if (!g_wasVisible) {
                        g_wasVisible = true;
                        g_rescanPlaylistOnShow.store(true, std::memory_order_release);
                        g_lastAutoWeatherTick = 0;
                        SetLockVisibleFlag(true);
                    }
                    try {
                        auto win = wux::Window::Current();
                        if (win && win.Content()) {
                            EnsureVideoAttached(win.Content());
                            UpdateLockScreenWidgets(win.Content());
                        }
                    } catch (...) {}
                } else if (g_wasVisible) {
                    g_wasVisible = false;
                    SetLockVisibleFlag(false);
                    PauseVideoIfPlaying();
                }
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

DWORD WINAPI LockAppWorkerThreadProc(LPVOID) {
    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        while (WaitForSingleObject(g_stopEvent, 250) == WAIT_TIMEOUT) {
            HWND hwnd = nullptr;
            EnumWindows(FindLockCoreWindowProc, reinterpret_cast<LPARAM>(&hwnd));
            if (!hwnd) continue;
            DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
            HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, LockAppGetMessageHookProc, nullptr, tid);
            if (hook) {
                g_coreWindow = hwnd;
                g_getMessageHook = hook;
                Wh_Log(L"Hooked LockApp UI thread %u", tid);
                break;
            }
        }
        while (WaitForSingleObject(g_stopEvent, 400) == WAIT_TIMEOUT) {
            HWND hwnd = g_coreWindow.load();
            if (!hwnd || !IsWindow(hwnd)) {
                if (HHOOK hook = g_getMessageHook.exchange(nullptr)) {
                    UnhookWindowsHookEx(hook);
                }
                g_coreWindow = nullptr;
                break;
            }
            PostMessageW(hwnd, WM_NULL, 0, 0);
        }
    }
    return 0;
}

bool g_isToolModProcessLauncher = false;
HANDLE g_toolModProcessMutex = nullptr;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL WhTool_ModInit() {
    ToolHudDaemon::g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ToolHudDaemon::g_stop) return FALSE;
    ToolHudDaemon::g_thread = CreateThread(nullptr, 0, ToolHudDaemon::DaemonThreadProc, nullptr, 0, nullptr);
    return ToolHudDaemon::g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    g_debugLogEnabled.store(Wh_GetIntSetting(L"debugLog") != 0, std::memory_order_relaxed);
    ToolHudDaemon::g_dirty.store(true);
}

void WhTool_ModUninit() {
    if (ToolHudDaemon::g_stop) SetEvent(ToolHudDaemon::g_stop);
    if (HINTERNET hs = ToolHudDaemon::g_activeHttpSession.exchange(nullptr, std::memory_order_acq_rel)) {
        WinHttpCloseHandle(hs);
    }
    if (ToolHudDaemon::g_thread) {
        WaitForSingleObject(ToolHudDaemon::g_thread, INFINITE);
        CloseHandle(ToolHudDaemon::g_thread);
        ToolHudDaemon::g_thread = nullptr;
    }
    if (ToolHudDaemon::g_stop) {
        CloseHandle(ToolHudDaemon::g_stop);
        ToolHudDaemon::g_stop = nullptr;
    }
}

BOOL Wh_ModInit() {
    g_debugLogEnabled.store(Wh_GetIntSetting(L"debugLog") != 0, std::memory_order_relaxed);
    wchar_t exePath[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    const wchar_t* base = wcsrchr(exePath, L'\\');
    base = base ? (base + 1) : exePath;

    if (_wcsicmp(base, L"LockApp.exe") == 0) {
        g_isLockProcess.store(true, std::memory_order_relaxed);
        SetLockVisibleFlag(false);
        LoadSettings();
        LoadHtcSettings();
        g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_stopEvent) return FALSE;
        g_workerThread = CreateThread(nullptr, 0, LockAppWorkerThreadProc, nullptr, 0, nullptr);
        if (!g_workerThread) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
            return FALSE;
        }
        return TRUE;
    }

    DWORD sessionId = 0;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return FALSE;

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
            Wh_Log(L"Tool mod is already running");
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandle(nullptr));
        IMAGE_NT_HEADERS* ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(
            reinterpret_cast<BYTE*>(dosHeader) + dosHeader->e_lfanew);
        void* entryPoint = reinterpret_cast<BYTE*>(dosHeader) +
                           ntHeaders->OptionalHeader.AddressOfEntryPoint;

        Wh_SetFunctionHook(entryPoint, reinterpret_cast<void*>(EntryPoint_Hook),
                           nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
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

    WCHAR commandLine[MAX_PATH + 64];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation, PHANDLE hNewToken);

    CreateProcessInternalW_t pCreateProcessInternalW =
        reinterpret_cast<CreateProcessInternalW_t>(
            GetProcAddress(kernelModule, "CreateProcessInternalW"));
    if (!pCreateProcessInternalW) {
        return;
    }

    STARTUPINFO si = {
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcessInternalW failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isLockProcess.load(std::memory_order_relaxed)) {
        g_debugLogEnabled.store(Wh_GetIntSetting(L"debugLog") != 0, std::memory_order_relaxed);
        LoadSettings();
        LoadHtcSettings();
        HWND hwnd = g_coreWindow.load();
        if (hwnd && IsWindow(hwnd)) {
            PostMessageW(hwnd, WM_NULL, 0, 0);
        }
        return;
    }
    if (g_isToolModProcessLauncher) return;
    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    AppLog(L"UNINIT", L"Wh_ModUninit (isLock=%d)", g_isLockProcess.load(std::memory_order_relaxed) ? 1 : 0);
    if (g_isLockProcess.load(std::memory_order_relaxed)) {
        SetLockVisibleFlag(false);
        if (g_stopEvent) SetEvent(g_stopEvent);
        if (g_workerThread) {
            WaitForSingleObject(g_workerThread, INFINITE);
            CloseHandle(g_workerThread);
            g_workerThread = nullptr;
        }
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        HWND hwnd = g_coreWindow.exchange(nullptr);
        if (hwnd && IsWindow(hwnd)) {
            RunFromWindowThread(hwnd, TeardownOnUiThread, nullptr);
        } else if (HHOOK hook = g_getMessageHook.exchange(nullptr)) {
            UnhookWindowsHookEx(hook);
        }
        return;
    }
    if (g_isToolModProcessLauncher) return;
    WhTool_ModUninit();
    if (g_toolModProcessMutex) {
        CloseHandle(g_toolModProcessMutex);
        g_toolModProcessMutex = nullptr;
    }
    ExitProcess(0);
}
