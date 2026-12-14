// ==WindhawkMod==
// @id              vision-glass-taskbar-player
// @name            Vision Glass Taskbar Player
// @description     Frosted glass media player mod embedded inside the Windows 11 taskbar with Search-pill styling, hover-expanding controls, album art, vertical popup card, and synced LRCLIB lyrics.
// @version         3.1.0
// @author          Aditya-0x
// @github          https://github.com/Aditya-0x
// @homepage        https://github.com/Aditya-0x/TaskbarMusicPlayer
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid -luser32 -lwindowsapp -lshell32 -lgdi32 -lwinhttp
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Vision Glass Taskbar Player

A frosted glass media player embedded directly inside the Windows 11 XAML taskbar (`Taskbar.TaskbarFrame`), styled to blend in with the built-in Search pill.

- **Idle (compact):** Single `32px` milky-glass capsule with concentric `22×22` circular album art, song title, artist, and a hairline progress bar.
- **On hover:** Smoothly brightens and glides open (`208px → 364px`) to reveal monochrome transport controls (`Prev / Play-Pause / Next`), `•••`, `Lyrics`, and `Apps`.
- **Popup Card (click title/art or `•••`):** Vertical glass card with `Now Playing | Lyrics | Apps` tabs, rounded album art, monochrome seek slider, aligned Shuffle/Repeat controls (including `Repeat One`), and time-synced lyrics from [LRCLIB](https://lrclib.net).
- **Taskbar & theme friendly:** Strictly targets `Taskbar.TaskbarFrame`'s `RootGrid` (never `SystemTray`), auto-hides natively with the taskbar, pairs cleanly with TranslucentTB, and supports Spotify, Apple Music, browsers, VLC, and Windows Media Player via Windows SMTC.
- **Tested on:** Windows 11 build `26300` (125% DPI, auto-hide taskbar, TranslucentTB).

### Privacy & network access
When **Fetch synced lyrics from LRCLIB** is enabled (can be turned off in settings), the mod sends outbound HTTPS requests to `https://lrclib.net` containing only the current track's **title** and **artist**. No telemetry or credentials are transmitted.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- collapsedWidth: 208
  $name: Collapsed pill width (px)
  $description: Width when not hovering (shows album art, song title, artist, and hairline progress bar).
- pillWidth: 364
  $name: Expanded pill width on hover (px)
  $description: Width when hovering over the pill (reveals prev, play/pause, next, lyrics, apps). Keep around 350-380 to stay clear of the centered Start button.
- leftMargin: 8
  $name: Left margin (px)
  $description: Distance from the left edge of the taskbar.
- hideWhenIdle: false
  $name: Hide when no media session is active
- enableLyrics: true
  $name: Fetch synced lyrics from LRCLIB
  $description: Fetches time-synced lyrics from lrclib.net when a track changes (only sends title and artist).
- lyricOffsetMs: 0
  $name: Lyric sync offset (ms)
  $description: Fine-tune synced lyric timing (positive = earlier, negative = later, -5000 to 5000).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <unknwn.h>
#include <winhttp.h>
#include <windhawk_utils.h>
#ifdef GetCurrentTime
#undef GetCurrentTime
#endif

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <mutex>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::Media;
using namespace winrt::Windows::Media::Control;
using namespace winrt::Windows::Storage::Streams;
using namespace winrt::Windows::UI;
using namespace winrt::Windows::UI::Core;
using namespace winrt::Windows::UI::Text;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Controls::Primitives;
using namespace winrt::Windows::UI::Xaml::Input;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Media::Animation;
using namespace winrt::Windows::UI::Xaml::Media::Imaging;
using namespace winrt::Windows::UI::Xaml::Shapes;

// ===========================================================================
// Settings & State
// ===========================================================================
struct ModConfig {
    int collapsedWidth = 208;
    int pillWidth = 364;
    int leftMargin = 8;
    bool hideWhenIdle = false;
    bool enableLyrics = true;
    int lyricOffsetMs = 0;
};

struct LyricLine {
    double timeSec = -1.0;
    std::wstring text;
};

struct SessionInfo {
    std::wstring id;
    std::wstring appName;
    std::wstring title;
    std::wstring artist;
    bool isPlaying = false;
    bool isSelected = false;
};

struct MediaState {
    bool hasSession = false;
    std::wstring sessionId;
    std::wstring appName = L"Media";
    std::wstring title;
    std::wstring artist;
    std::wstring cacheKey;
    bool isPlaying = false;
    bool isShuffling = false;
    int repeatMode = 0; // 0=none, 1=track, 2=list
    double posSec = 0.0;
    double durSec = 0.0;
    std::chrono::steady_clock::time_point capturedAt{};
    std::vector<SessionInfo> sessions;
};

struct MediaCommand {
    std::wstring cmd;
    double seekSec = 0.0;
    bool boolVal = false;
    int intVal = 0;
};

struct LyricRequest {
    std::wstring key;
    std::wstring title;
    std::wstring artist;
    double durSec = 0.0;
};

static ModConfig g_cfg;
static std::atomic<bool> g_unloading{false};
static std::mutex g_stateMutex;
static MediaState g_media;
static std::wstring g_preferredSessionId;
static std::wstring g_lastThumbKey;
static std::wstring g_lastLyricKey;
static std::wstring g_loadedLyricKey;
static std::vector<LyricLine> g_lyrics;
static std::wstring g_lyricStatus = L"Play a song for synced lyrics";
static std::chrono::steady_clock::time_point g_optShuffleUntil{};
static bool g_optShuffleVal = false;
static std::chrono::steady_clock::time_point g_optRepeatUntil{};
static int g_optRepeatVal = 0;

static std::atomic<HWND> g_taskbarWnd{nullptr};
static std::thread g_worker;
static std::thread g_cmdWorker;
static std::thread g_lyricWorker;
static std::atomic<bool> g_workersStarted{false};

static std::mutex g_cmdMutex;
static std::condition_variable g_cmdCv;
static std::queue<MediaCommand> g_cmdQueue;

static std::mutex g_lyricMutex;
static std::condition_variable g_lyricCv;
static LyricRequest g_pendingLyricReq;
static bool g_hasPendingLyricReq = false;

static std::mutex g_httpMutex;
static HINTERNET g_activeHttpReq = nullptr;

// XAML references (UI thread only)
using XamlEllipse = winrt::Windows::UI::Xaml::Shapes::Ellipse;
using XamlControl = winrt::Windows::UI::Xaml::Controls::Control;

static Grid g_rootGrid{nullptr};
static Border g_pill{nullptr};
static SolidColorBrush g_pillBgBrush{nullptr};
static StackPanel g_leftControls{nullptr};
static StackPanel g_rightControls{nullptr};
static Button g_moreBtn{nullptr};
static bool g_hovered = false;
static DispatcherTimer g_collapseTimer{nullptr};
static DispatcherTimer g_hideIconsTimer{nullptr};
static DispatcherTimer g_smoothTimer{nullptr};
static Storyboard g_expandSb{nullptr};
static CompositeTransform g_leftTrans{nullptr};
static CompositeTransform g_rightTrans{nullptr};
static Border g_card{nullptr};
static CompositeTransform g_cardTrans{nullptr};
static CompositeTransform g_progScale{nullptr};
static double g_progCurRatio = 0.0;
static XamlEllipse g_artEllipse{nullptr};
static FontIcon g_artFallback{nullptr};
static TextBlock g_pillTitle{nullptr};
static TextBlock g_pillArtist{nullptr};
static FontIcon g_pillPlayIcon{nullptr};
static Border g_pillProgTrack{nullptr};
static Border g_pillProgFill{nullptr};
static Flyout g_flyout{nullptr};
static bool g_flyoutOpen = false;
static int g_activeTab = 0;
static Border g_tabNowLine{nullptr}, g_tabLyrLine{nullptr}, g_tabAppsLine{nullptr};
static Button g_tabNowBtn{nullptr}, g_tabLyrBtn{nullptr}, g_tabAppsBtn{nullptr};
static Grid g_pageNow{nullptr}, g_pageLyr{nullptr}, g_pageApps{nullptr};
static Border g_fArtBorder{nullptr};
static FontIcon g_fArtFallback{nullptr};
static TextBlock g_fApp{nullptr}, g_fTitle{nullptr}, g_fArtist{nullptr};
static TextBlock g_fElapsed{nullptr}, g_fDuration{nullptr}, g_fMiniLyric{nullptr};
static Slider g_fSeek{nullptr};
static FontIcon g_fPlayIcon{nullptr};
static Button g_fShuffleBtn{nullptr}, g_fRepeatBtn{nullptr};
static FontIcon g_fRepeatIcon{nullptr};
static XamlEllipse g_fShuffleDot{nullptr}, g_fRepeatDot{nullptr};
static ScrollViewer g_lyrScroll{nullptr};
static StackPanel g_lyrPanel{nullptr};
static TextBlock g_lyrStatusBlock{nullptr};
static std::vector<TextBlock> g_lyrBlocks;
static std::vector<CompositeTransform> g_lyrTransforms;
static int g_lastLyrHighlight = -1;
static std::wstring g_lastMiniLyric;
static StackPanel g_appsPanel{nullptr};
static bool g_seeking = false;
static std::wstring g_uiThumbKey;
static std::wstring g_uiLyricKey;
static std::wstring g_lastAppsSig;
static IAsyncOperation<uint32_t> g_activeThumbOp{nullptr};

// taskbar.dll symbol hooks (identical to Windows 11 24H2-26H2 TaskbarFrame pattern)
static void* CTaskBand_ITaskListWndSite_vftable = nullptr;
using GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void* sharedPtrOut);
static GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
using FrameHeight_t = int(WINAPI*)(void* pThis);
static FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
using Decref_t = void(WINAPI*)(void* pThis);
static Decref_t Std_Ref_Decref_Original = nullptr;
using StartTaskbar_t = void(WINAPI*)(void* pThis);
static StartTaskbar_t TrayUI_StartTaskbar_Original = nullptr;

// ===========================================================================
// Helpers
// ===========================================================================
static void LoadSettings() {
    ModConfig c;
    c.collapsedWidth = std::clamp(Wh_GetIntSetting(L"collapsedWidth"), 150, 300);
    c.pillWidth = std::clamp(Wh_GetIntSetting(L"pillWidth"), 320, 500);
    c.leftMargin = std::clamp(Wh_GetIntSetting(L"leftMargin"), 0, 200);
    c.hideWhenIdle = Wh_GetIntSetting(L"hideWhenIdle") != 0;
    c.enableLyrics = Wh_GetIntSetting(L"enableLyrics") != 0;
    c.lyricOffsetMs = std::clamp(Wh_GetIntSetting(L"lyricOffsetMs"), -5000, 5000);
    std::lock_guard<std::mutex> lk(g_stateMutex);
    g_cfg = c;
}

static ModConfig GetConfig() {
    std::lock_guard<std::mutex> lk(g_stateMutex);
    return g_cfg;
}

static SolidColorBrush BrushARGB(uint8_t a, uint8_t r, uint8_t g, uint8_t b) {
    return SolidColorBrush(Color{a, r, g, b});
}

static LinearGradientBrush MakeGlassRimBrush(uint8_t topA, uint8_t midA, uint8_t botA) {
    LinearGradientBrush br;
    br.StartPoint({0.0, 0.0});
    br.EndPoint({0.0, 1.0});
    GradientStop s0; s0.Color(Color{topA, 255, 255, 255}); s0.Offset(0.0);
    GradientStop s1; s1.Color(Color{midA, 255, 255, 255}); s1.Offset(0.45);
    GradientStop s2; s2.Color(Color{botA, 255, 255, 255}); s2.Offset(1.0);
    br.GradientStops().Append(s0);
    br.GradientStops().Append(s1);
    br.GradientStops().Append(s2);
    return br;
}

static std::wstring FmtTime(double sec) {
    if (sec < 0 || std::isnan(sec) || std::isinf(sec)) return L"0:00";
    int total = static_cast<int>(sec);
    int h = total / 3600, m = (total % 3600) / 60, s = total % 60;
    wchar_t buf[32];
    if (h > 0) swprintf_s(buf, L"%d:%02d:%02d", h, m, s);
    else swprintf_s(buf, L"%d:%02d", m, s);
    return buf;
}

static std::wstring FriendlyAppName(std::wstring const& aumid) {
    std::wstring lo = aumid;
    for (auto& c : lo) c = towlower(c);
    if (lo.find(L"spotify") != std::wstring::npos) return L"Spotify";
    if (lo.find(L"applemusic") != std::wstring::npos || lo.find(L"apple.music") != std::wstring::npos || lo.find(L"itunes") != std::wstring::npos) return L"Apple Music";
    if (lo.find(L"chrome") != std::wstring::npos) return L"Chrome";
    if (lo.find(L"msedge") != std::wstring::npos || lo.find(L"edge") != std::wstring::npos) return L"Edge";
    if (lo.find(L"brave") != std::wstring::npos) return L"Brave";
    if (lo.find(L"firefox") != std::wstring::npos) return L"Firefox";
    if (lo.find(L"vlc") != std::wstring::npos) return L"VLC";
    if (lo.find(L"zunemusic") != std::wstring::npos || lo.find(L"mediaplayer") != std::wstring::npos) return L"Media Player";
    auto bang = aumid.find(L'!');
    std::wstring raw = (bang != std::wstring::npos && bang + 1 < aumid.size()) ? aumid.substr(bang + 1) : aumid;
    if (raw.size() > 4) {
        std::wstring tail = raw.substr(raw.size() - 4);
        for (auto& c : tail) c = towlower(c);
        if (tail == L".exe") raw.resize(raw.size() - 4);
    }
    return raw.empty() ? L"Media" : raw;
}

static std::string UrlEncodeUtf8(std::wstring const& ws) {
    if (ws.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (len <= 1) return "";
    std::string u8(len - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), -1, u8.data(), len, nullptr, nullptr);
    std::string out;
    for (unsigned char ch : u8) {
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
            ch == '-' || ch == '_' || ch == '.' || ch == '~') out.push_back(static_cast<char>(ch));
        else { char hex[4]; snprintf(hex, sizeof(hex), "%%%02X", ch); out += hex; }
    }
    return out;
}

static std::wstring Utf8ToWide(std::string const& s) {
    if (s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    if (n <= 0) return L"";
    std::wstring ws(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), ws.data(), n);
    return ws;
}

static std::string JsonUnescape(std::string const& in) {
    std::string out;
    out.reserve(in.size());
    for (size_t i = 0; i < in.size(); ++i) {
        if (in[i] == '\\' && i + 1 < in.size()) {
            char c = in[++i];
            if (c == 'n') out.push_back('\n');
            else if (c == 'r') out.push_back('\r');
            else if (c == 't') out.push_back('\t');
            else if (c == '"' || c == '\\' || c == '/') out.push_back(c);
            else if (c == 'u' && i + 4 < in.size()) {
                unsigned cp = 0;
                if (sscanf_s(in.c_str() + i + 1, "%4x", &cp) == 1) {
                    if (cp < 0x80) out.push_back((char)cp);
                    else if (cp < 0x800) { out.push_back((char)(0xC0 | (cp >> 6))); out.push_back((char)(0x80 | (cp & 0x3F))); }
                    else { out.push_back((char)(0xE0 | (cp >> 12))); out.push_back((char)(0x80 | ((cp >> 6) & 0x3F))); out.push_back((char)(0x80 | (cp & 0x3F))); }
                }
                i += 4;
            }
        } else out.push_back(in[i]);
    }
    return out;
}

static std::string ExtractJsonField(std::string const& json, const char* key) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle);
    if (pos == std::string::npos) return "";
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return "";
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t')) ++pos;
    if (pos >= json.size() || json[pos] != '"') return "";
    ++pos;
    std::string raw;
    while (pos < json.size()) {
        char c = json[pos++];
        if (c == '\\' && pos < json.size()) { raw.push_back(c); raw.push_back(json[pos++]); }
        else if (c == '"') break;
        else raw.push_back(c);
    }
    return JsonUnescape(raw);
}

static void AbortActiveHttpRequest() {
    HINTERNET toClose = nullptr;
    {
        std::lock_guard<std::mutex> lk(g_httpMutex);
        toClose = g_activeHttpReq;
        g_activeHttpReq = nullptr;
    }
    if (toClose) WinHttpCloseHandle(toClose);
}

static std::string HttpGetLrclib(std::string const& path) {
    if (g_unloading) return "";
    HINTERNET hSess = WinHttpOpen(L"VisionGlassTaskbarPlayer/3.1", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, nullptr, nullptr, 0);
    if (!hSess) return "";
    WinHttpSetTimeouts(hSess, 4000, 4000, 4000, 4000);
    HINTERNET hConn = WinHttpConnect(hSess, L"lrclib.net", INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!hConn) { WinHttpCloseHandle(hSess); return ""; }
    std::wstring wpath = Utf8ToWide(path);
    HINTERNET hReq = WinHttpOpenRequest(hConn, L"GET", wpath.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (hReq) {
        std::lock_guard<std::mutex> lk(g_httpMutex);
        if (g_unloading) {
            WinHttpCloseHandle(hReq);
            hReq = nullptr;
        } else {
            g_activeHttpReq = hReq;
        }
    }
    std::string body;
    if (hReq && WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, nullptr, 0, 0, 0) && WinHttpReceiveResponse(hReq, nullptr)) {
        DWORD status = 0, sz = sizeof(status);
        WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &status, &sz, nullptr);
        if (status == 200) {
            DWORD avail = 0;
            while (!g_unloading && WinHttpQueryDataAvailable(hReq, &avail) && avail > 0 && body.size() < 512 * 1024) {
                std::string chunk(avail, '\0');
                DWORD read = 0;
                if (!WinHttpReadData(hReq, chunk.data(), avail, &read) || read == 0) break;
                chunk.resize(read);
                body += chunk;
            }
        }
    }
    if (hReq) {
        HINTERNET toClose = nullptr;
        {
            std::lock_guard<std::mutex> lk(g_httpMutex);
            if (g_activeHttpReq == hReq) {
                g_activeHttpReq = nullptr;
                toClose = hReq;
            }
        }
        if (toClose) WinHttpCloseHandle(toClose);
    }
    WinHttpCloseHandle(hConn);
    WinHttpCloseHandle(hSess);
    return body;
}

static std::vector<LyricLine> ParseLrcText(std::string const& synced, std::string const& plain) {
    std::vector<LyricLine> out;
    if (!synced.empty()) {
        std::istringstream iss(synced);
        std::string line;
        while (std::getline(iss, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.size() > 6 && line[0] == '[') {
                size_t cb = line.find(']');
                size_t cl = line.find(':');
                if (cb != std::string::npos && cl != std::string::npos && cl < cb) {
                    double mn = atof(line.substr(1, cl - 1).c_str());
                    double sc = atof(line.substr(cl + 1, cb - cl - 1).c_str());
                    std::wstring txt = Utf8ToWide(line.substr(cb + 1));
                    while (!txt.empty() && (txt.front() == L' ' || txt.front() == L'\t')) txt.erase(txt.begin());
                    if (!txt.empty()) out.push_back({mn * 60.0 + sc, txt});
                }
            }
        }
        std::sort(out.begin(), out.end(), [](LyricLine const& a, LyricLine const& b) { return a.timeSec < b.timeSec; });
    } else if (!plain.empty()) {
        std::istringstream iss(plain);
        std::string line;
        while (std::getline(iss, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) out.push_back({-1.0, Utf8ToWide(line)});
        }
    }
    return out;
}

static std::wstring CleanTrackPart(std::wstring s) {
    for (wchar_t const* sep : {L"(", L"[", L"|", L" - From", L" - Single", L" - Remaster", L" - Live"}) {
        size_t p = s.find(sep);
        if (p != std::wstring::npos && p > 1) s.resize(p);
    }
    while (!s.empty() && (s.back() == L' ' || s.back() == L'-' || s.back() == L'|')) s.pop_back();
    return s;
}

static std::wstring FirstArtist(std::wstring s) {
    for (wchar_t const* sep : {L",", L"&", L" feat", L" ft.", L" x "}) {
        size_t p = s.find(sep);
        if (p != std::wstring::npos && p > 1) s.resize(p);
    }
    while (!s.empty() && s.back() == L' ') s.pop_back();
    return s;
}

static double ExtractJsonNumber(std::string const& json, const char* key, size_t startAt) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle, startAt);
    if (pos == std::string::npos) return -1.0;
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return -1.0;
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t')) ++pos;
    return atof(json.c_str() + pos);
}

static std::vector<LyricLine> FetchSyncedLyrics(std::wstring const& title, std::wstring const& artist, double durSec) {
    if (g_unloading || !GetConfig().enableLyrics || title.empty()) return {};
    std::wstring cleanTitle = CleanTrackPart(title);
    std::wstring firstArt = FirstArtist(artist);

    // 1) Exact match via /api/get
    std::string getPath = "/api/get?track_name=" + UrlEncodeUtf8(cleanTitle) + "&artist_name=" + UrlEncodeUtf8(firstArt);
    if (durSec > 10.0) getPath += "&duration=" + std::to_string((int)std::round(durSec));
    std::string body = HttpGetLrclib(getPath);
    if (g_unloading) return {};
    if (!body.empty()) {
        auto parsed = ParseLrcText(ExtractJsonField(body, "syncedLyrics"), "");
        if (!parsed.empty()) return parsed;
    }

    // 2) Fallback fuzzy search (/api/search) — hugely improves hit rate on Spotify / regional tracks
    std::vector<std::string> queries;
    if (!firstArt.empty()) queries.push_back("/api/search?q=" + UrlEncodeUtf8(cleanTitle + L" " + firstArt));
    queries.push_back("/api/search?q=" + UrlEncodeUtf8(cleanTitle));

    std::string bestPlain;
    for (auto const& q : queries) {
        if (g_unloading) return {};
        std::string arr = HttpGetLrclib(q);
        if (arr.size() < 5 || arr[0] != '[') continue;
        double bestDiff = 1e9;
        std::string bestSynced;
        size_t pos = 0;
        while ((pos = arr.find("{\"id\":", pos)) != std::string::npos) {
            size_t nextObj = arr.find("{\"id\":", pos + 6);
            std::string obj = arr.substr(pos, nextObj == std::string::npos ? std::string::npos : (nextObj - pos));
            std::string sy = ExtractJsonField(obj, "syncedLyrics");
            if (!sy.empty()) {
                double d = ExtractJsonNumber(obj, "duration", 0);
                double diff = (durSec > 10.0 && d > 0) ? std::fabs(d - durSec) : 0.0;
                if (diff < bestDiff) { bestDiff = diff; bestSynced = sy; }
            } else if (bestPlain.empty()) {
                bestPlain = ExtractJsonField(obj, "plainLyrics");
            }
            if (nextObj == std::string::npos) break;
            pos = nextObj;
        }
        if (!bestSynced.empty()) return ParseLrcText(bestSynced, "");
    }
    if (!bestPlain.empty()) return ParseLrcText("", bestPlain);
    if (!body.empty()) return ParseLrcText("", ExtractJsonField(body, "plainLyrics"));
    return {};
}

static std::vector<uint8_t> g_thumbBytes;
static std::wstring g_thumbBytesKey;
static std::atomic<bool> g_thumbDirty{false};
static std::atomic<bool> g_injected{false};

// ===========================================================================
// Run lambda safely on Shell_TrayWnd's real XAML UI thread
// ===========================================================================
using WindowThreadProc = void(*)(void*);

static bool RunFromWindowThread(HWND hWnd, WindowThreadProc proc, void* param) {
    static const UINT RUN_MSG = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct Payload { WindowThreadProc proc; void* param; };
    static std::mutex s_mtx;
    static std::set<const void*> s_live;

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        try { proc(param); } catch (...) {}
        return true;
    }

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC,
        [](int code, WPARAM w, LPARAM l) CALLBACK -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(l);
                if (cwp->message == RUN_MSG) {
                    auto* p = reinterpret_cast<Payload*>(cwp->lParam);
                    bool ours = false;
                    { std::lock_guard<std::mutex> lk(s_mtx); ours = s_live.erase(p) == 1; }
                    if (ours && p && p->proc) {
                        try { p->proc(p->param); } catch (...) {}
                    }
                }
            }
            return CallNextHookEx(nullptr, code, w, l);
        }, nullptr, tid);
    if (!hook) return false;

    Payload pay{proc, param};
    { std::lock_guard<std::mutex> lk(s_mtx); s_live.insert(&pay); }
    SendMessageW(hWnd, RUN_MSG, 0, reinterpret_cast<LPARAM>(&pay));
    { std::lock_guard<std::mutex> lk(s_mtx); s_live.erase(&pay); }
    UnhookWindowsHookEx(hook);
    return true;
}

static bool IsReadableMemoryRange(const void* ptr, size_t size) {
    if (!ptr) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(ptr, &mbi, sizeof(mbi))) return false;
    if (mbi.State != MEM_COMMIT) return false;
    if (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return false;
    auto base = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
    auto p = reinterpret_cast<uintptr_t>(ptr);
    return p >= base && (p - base) + size <= mbi.RegionSize;
}

static HWND FindCurrentProcessTaskbarWnd() {
    HWND found = nullptr;
    EnumWindows([](HWND hw, LPARAM lp) -> BOOL {
        DWORD pid = 0;
        GetWindowThreadProcessId(hw, &pid);
        if (pid != GetCurrentProcessId()) return TRUE;
        wchar_t cls[64]{};
        GetClassNameW(hw, cls, 64);
        if (_wcsicmp(cls, L"Shell_TrayWnd") == 0) {
            *reinterpret_cast<HWND*>(lp) = hw;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&found));
    return found;
}

static XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    try {
        if (!hTaskbarWnd) return nullptr;
        HWND hSw = (HWND)GetPropW(hTaskbarWnd, L"TaskbandHWND");
        if (!hSw) return nullptr;
        void* tb = (void*)GetWindowLongPtrW(hSw, 0);
        if (!tb || !CTaskBand_ITaskListWndSite_vftable || !CTaskBand_GetTaskbarHost_Original) return nullptr;

        void* site = tb;
        for (int i = 0;; ++i) {
            if (!IsReadableMemoryRange(site, sizeof(void*))) return nullptr;
            if (*(void**)site == CTaskBand_ITaskListWndSite_vftable) break;
            if (i == 20) return nullptr;
            site = (void**)site + 1;
        }

        void* hostPtr[2]{};
        CTaskBand_GetTaskbarHost_Original(site, hostPtr);
        if (!hostPtr[0]) return nullptr;

        size_t offset = 0x10;
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b && b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 && b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F)
            offset = b[7];

        auto* unk = *(::IUnknown**)((BYTE*)hostPtr[0] + offset);
        XamlRoot res{nullptr};
        if (unk) {
            FrameworkElement el{nullptr};
            unk->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(el));
            if (el) res = el.XamlRoot();
        }
        if (hostPtr[1] && Std_Ref_Decref_Original) Std_Ref_Decref_Original(hostPtr[1]);
        return res;
    } catch (...) {
        return nullptr;
    }
}

static bool IsSystemTrayElement(DependencyObject const& obj) {
    if (!obj) return false;
    auto cls = std::wstring(winrt::get_class_name(obj).c_str());
    if (cls.find(L"SystemTray") != std::wstring::npos) return true;
    if (auto fe = obj.try_as<FrameworkElement>()) {
        auto nm = std::wstring(fe.Name().c_str());
        if (nm == L"SystemTrayFrameGrid" || nm == L"NotificationAreaIcons" || nm == L"SystemTrayIcon")
            return true;
    }
    return false;
}

static bool IsInsideSystemTray(DependencyObject const& obj) {
    DependencyObject cur = obj;
    for (int d = 0; d < 24 && cur; ++d) {
        if (IsSystemTrayElement(cur)) return true;
        cur = VisualTreeHelper::GetParent(cur);
    }
    return false;
}

static bool ContainsDescendantName(DependencyObject const& root, const wchar_t* name, int maxDepth = 10) {
    if (!root) return false;
    std::vector<DependencyObject> lvl{root};
    for (int d = 0; d < maxDepth && !lvl.empty(); ++d) {
        std::vector<DependencyObject> next;
        for (auto const& n : lvl) {
            int cnt = VisualTreeHelper::GetChildrenCount(n);
            for (int i = 0; i < cnt; ++i) {
                auto ch = VisualTreeHelper::GetChild(n, i);
                if (IsSystemTrayElement(ch)) continue;
                if (auto fe = ch.try_as<FrameworkElement>(); fe && fe.Name() == name) return true;
                next.push_back(ch);
            }
        }
        lvl.swap(next);
    }
    return false;
}

static Grid FindTaskbarRootGrid(FrameworkElement const& root) {
    if (!root) return nullptr;
    // Locate Taskbar.TaskbarFrame explicitly, skipping any SystemTray subtree.
    FrameworkElement frame{nullptr};
    if (!IsSystemTrayElement(root) &&
        (winrt::get_class_name(root) == L"Taskbar.TaskbarFrame" || root.Name() == L"TaskbarFrame")) {
        frame = root;
    }
    std::vector<DependencyObject> lvl{root};
    for (int d = 0; d < 16 && !frame && !lvl.empty(); ++d) {
        std::vector<DependencyObject> next;
        for (auto const& n : lvl) {
            if (IsSystemTrayElement(n)) continue;
            int cnt = VisualTreeHelper::GetChildrenCount(n);
            for (int i = 0; i < cnt && !frame; ++i) {
                auto ch = VisualTreeHelper::GetChild(n, i);
                if (IsSystemTrayElement(ch)) continue;
                if (auto fe = ch.try_as<FrameworkElement>();
                    fe && (winrt::get_class_name(fe) == L"Taskbar.TaskbarFrame" || fe.Name() == L"TaskbarFrame")) {
                    frame = fe;
                } else {
                    next.push_back(ch);
                }
            }
        }
        lvl.swap(next);
    }
    if (!frame) {
        Wh_Log(L"VisionGlass: Taskbar.TaskbarFrame not found yet; waiting for XAML init");
        return nullptr;
    }

    // Never fall back to a global RootGrid search (which could hit SystemTrayFrameGrid!).
    Grid fallbackInFrame{nullptr};
    std::vector<DependencyObject> flvl{frame};
    for (int d = 0; d < 8 && !flvl.empty(); ++d) {
        std::vector<DependencyObject> fnext;
        for (auto const& n : flvl) {
            if (IsSystemTrayElement(n)) continue;
            int cnt = VisualTreeHelper::GetChildrenCount(n);
            for (int i = 0; i < cnt; ++i) {
                auto ch = VisualTreeHelper::GetChild(n, i);
                if (IsSystemTrayElement(ch)) continue;
                if (auto g = ch.try_as<Grid>(); g && g.Name() == L"RootGrid" && !IsInsideSystemTray(g)) {
                    if (ContainsDescendantName(g, L"TaskbarFrameRepeater", 8)) {
                        Wh_Log(L"VisionGlass: Target verified -> %s::%s (cols=%d, %.0fx%.0f, repeater=1)",
                               winrt::get_class_name(g).c_str(), g.Name().c_str(),
                               (int)g.ColumnDefinitions().Size(), g.ActualWidth(), g.ActualHeight());
                        return g;
                    }
                    if (!fallbackInFrame) fallbackInFrame = g;
                }
                fnext.push_back(ch);
            }
        }
        flvl.swap(fnext);
    }
    if (fallbackInFrame) {
        Wh_Log(L"VisionGlass: Target inside TaskbarFrame -> %s::%s (cols=%d, %.0fx%.0f, repeater=0)",
               winrt::get_class_name(fallbackInFrame).c_str(), fallbackInFrame.Name().c_str(),
               (int)fallbackInFrame.ColumnDefinitions().Size(), fallbackInFrame.ActualWidth(), fallbackInFrame.ActualHeight());
        return fallbackInFrame;
    }
    Wh_Log(L"VisionGlass: TaskbarFrame found, but its RootGrid is not ready yet");
    return nullptr;
}

// ===========================================================================
// SMTC Actions & Background Polling
// ===========================================================================
static GlobalSystemMediaTransportControlsSession PickSession(
    GlobalSystemMediaTransportControlsSessionManager const& mgr,
    winrt::Windows::Foundation::Collections::IVectorView<GlobalSystemMediaTransportControlsSession> const& all) {
    std::wstring pref;
    { std::lock_guard<std::mutex> lk(g_stateMutex); pref = g_preferredSessionId; }
    if (!pref.empty() && all) {
        for (auto const& s : all)
            if (std::wstring(s.SourceAppUserModelId().c_str()) == pref) return s;
    }
    auto cur = mgr.GetCurrentSession();
    if (cur) {
        if (auto pb = cur.GetPlaybackInfo(); pb && pb.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing)
            return cur;
    }
    if (all) {
        for (auto const& s : all) {
            if (auto pb = s.GetPlaybackInfo(); pb && pb.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing)
                return s;
        }
        if (cur) return cur;
        if (all.Size() > 0) return all.GetAt(0);
    }
    return cur;
}

static void EnqueueMediaCommand(MediaCommand mc) {
    if (g_unloading) return;
    {
        std::lock_guard<std::mutex> lk(g_cmdMutex);
        g_cmdQueue.push(std::move(mc));
    }
    g_cmdCv.notify_one();
}

static void SendMediaCommand(std::wstring cmd, double seekSec = 0.0, std::wstring targetSession = L"") {
    if (cmd == L"switch") {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        g_preferredSessionId = targetSession;
        g_lastThumbKey.clear();
        return;
    }
    if (cmd == L"shuffle") {
        bool nextVal = false;
        {
            std::lock_guard<std::mutex> lk(g_stateMutex);
            nextVal = !((std::chrono::steady_clock::now() < g_optShuffleUntil) ? g_optShuffleVal : g_media.isShuffling);
            g_optShuffleVal = nextVal;
            g_optShuffleUntil = std::chrono::steady_clock::now() + std::chrono::seconds(3);
            g_media.isShuffling = nextVal;
        }
        EnqueueMediaCommand({L"shuffle", 0.0, nextVal, 0});
        return;
    }
    if (cmd == L"repeat") {
        int nextMode = 0;
        {
            std::lock_guard<std::mutex> lk(g_stateMutex);
            int cur = (std::chrono::steady_clock::now() < g_optRepeatUntil) ? g_optRepeatVal : g_media.repeatMode;
            nextMode = (cur == 0) ? 2 : (cur == 2 ? 1 : 0); // Off -> All -> One -> Off
            g_optRepeatVal = nextMode;
            g_optRepeatUntil = std::chrono::steady_clock::now() + std::chrono::seconds(3);
            g_media.repeatMode = nextMode;
        }
        EnqueueMediaCommand({L"repeat", 0.0, false, nextMode});
        return;
    }
    EnqueueMediaCommand({std::move(cmd), seekSec, false, 0});
}

static void CommandWorkerLoop() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    while (!g_unloading) {
        MediaCommand mc;
        {
            std::unique_lock<std::mutex> lk(g_cmdMutex);
            g_cmdCv.wait(lk, []() { return g_unloading || !g_cmdQueue.empty(); });
            if (g_unloading) break;
            mc = std::move(g_cmdQueue.front());
            g_cmdQueue.pop();
        }
        try {
            auto mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            if (!mgr) continue;
            auto s = PickSession(mgr, mgr.GetSessions());
            if (!s) continue;
            if (mc.cmd == L"shuffle") {
                bool ok = s.TryChangeShuffleActiveAsync(mc.boolVal).get();
                Wh_Log(L"VisionGlass: Shuffle(%d) -> %d", mc.boolVal ? 1 : 0, ok ? 1 : 0);
            } else if (mc.cmd == L"repeat") {
                auto mode = mc.intVal == 1 ? MediaPlaybackAutoRepeatMode::Track
                          : (mc.intVal == 2 ? MediaPlaybackAutoRepeatMode::List : MediaPlaybackAutoRepeatMode::None);
                bool ok = s.TryChangeAutoRepeatModeAsync(mode).get();
                Wh_Log(L"VisionGlass: Repeat(%d) -> %d", mc.intVal, ok ? 1 : 0);
            } else if (mc.cmd == L"toggle") {
                (void)s.TryTogglePlayPauseAsync().get();
            } else if (mc.cmd == L"prev") {
                (void)s.TrySkipPreviousAsync().get();
            } else if (mc.cmd == L"next") {
                (void)s.TrySkipNextAsync().get();
            } else if (mc.cmd == L"seek") {
                (void)s.TryChangePlaybackPositionAsync((int64_t)(mc.seekSec * 10000000.0)).get();
            }
        } catch (...) {}
    }
}

static void LyricWorkerLoop() {
    while (!g_unloading) {
        LyricRequest req;
        {
            std::unique_lock<std::mutex> lk(g_lyricMutex);
            g_lyricCv.wait(lk, []() { return g_unloading || g_hasPendingLyricReq; });
            if (g_unloading) break;
            req = std::move(g_pendingLyricReq);
            g_hasPendingLyricReq = false;
        }
        try {
            auto fetched = FetchSyncedLyrics(req.title, req.artist, req.durSec);
            if (g_unloading) break;
            std::lock_guard<std::mutex> lk(g_stateMutex);
            if ((g_media.title + L"|" + g_media.artist) == req.key) {
                g_lyrics = std::move(fetched);
                g_loadedLyricKey = req.key;
                g_lyricStatus = g_lyrics.empty() ? L"No synced lyrics found" : L"";
            }
        } catch (...) {}
    }
}

static void FetchThumbnailBytes(std::wstring const& cacheKey) {
    try {
        auto mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
        auto s = mgr ? PickSession(mgr, mgr.GetSessions()) : nullptr;
        if (!s) return;
        auto props = s.TryGetMediaPropertiesAsync().get();
        if (!props || !props.Thumbnail()) return;
        auto stream = props.Thumbnail().OpenReadAsync().get();
        if (!stream || stream.Size() == 0 || stream.Size() > 5 * 1024 * 1024) return;
        uint32_t sz = static_cast<uint32_t>(stream.Size());
        DataReader reader(stream.GetInputStreamAt(0));
        uint32_t loaded = reader.LoadAsync(sz).get();
        if (loaded == 0) return;
        std::vector<uint8_t> buf(loaded);
        reader.ReadBytes(winrt::array_view<uint8_t>(buf));
        std::lock_guard<std::mutex> lk(g_stateMutex);
        g_thumbBytes = std::move(buf);
        g_thumbBytesKey = cacheKey;
        g_thumbDirty = true;
    } catch (...) {}
}

static void ApplyThumbnailOnUiThread() {
    if (!g_thumbDirty.exchange(false)) return;
    std::vector<uint8_t> buf;
    std::wstring key;
    {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        buf = g_thumbBytes;
        key = g_thumbBytesKey;
    }
    if (buf.empty() || !g_artEllipse || !g_fArtBorder) return;
    try {
        if (g_activeThumbOp) {
            try { g_activeThumbOp.Cancel(); } catch (...) {}
            g_activeThumbOp = nullptr;
        }
        InMemoryRandomAccessStream mem;
        DataWriter writer(mem.GetOutputStreamAt(0));
        writer.WriteBytes(winrt::array_view<uint8_t const>(buf));
        auto storeOp = writer.StoreAsync();
        g_activeThumbOp = storeOp;
        storeOp.Completed([mem, writer, key](IAsyncOperation<uint32_t> const& op, AsyncStatus st) mutable {
            if (g_activeThumbOp == op) g_activeThumbOp = nullptr;
            if (st != AsyncStatus::Completed || g_unloading || !g_artEllipse || !g_fArtBorder) return;
            try {
                writer.DetachStream();
                mem.Seek(0);
                BitmapImage bmp;
                bmp.DecodePixelWidth(160);
                bmp.SetSource(mem);
                ImageBrush b1; b1.ImageSource(bmp); b1.Stretch(Stretch::UniformToFill);
                ImageBrush b2; b2.ImageSource(bmp); b2.Stretch(Stretch::UniformToFill);
                g_artEllipse.Fill(b1);
                g_artEllipse.Visibility(Visibility::Visible);
                g_artFallback.Visibility(Visibility::Collapsed);
                g_fArtBorder.Background(b2);
                g_fArtFallback.Visibility(Visibility::Collapsed);
                g_uiThumbKey = key;
            } catch (...) {}
        });
    } catch (...) {}
}

// ===========================================================================
// UI Builders & Sync
// ===========================================================================
static Button MakeIconButton(const wchar_t* glyph, double glyphSize, double btnSize, uint8_t alpha, std::function<void()> onClick) {
    FontIcon fi;
    fi.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    fi.Glyph(glyph);
    fi.FontSize(glyphSize);
    fi.Foreground(BrushARGB(alpha, 255, 255, 255));
    Button b;
    b.Content(fi);
    b.Width(btnSize); b.Height(btnSize);
    b.Padding({0, 0, 0, 0});
    b.Background(BrushARGB(0, 0, 0, 0));
    b.BorderThickness({0, 0, 0, 0});
    b.CornerRadius({btnSize / 2.0, btnSize / 2.0, btnSize / 2.0, btnSize / 2.0});
    b.Click([onClick](IInspectable const&, RoutedEventArgs const&) { if (onClick) onClick(); });
    return b;
}

static void SelectTab(int idx) {
    g_activeTab = idx;
    if (!g_pageNow) return;
    Grid target = (idx == 0 ? g_pageNow : (idx == 1 ? g_pageLyr : g_pageApps));
    g_pageNow.Visibility(idx == 0 ? Visibility::Visible : Visibility::Collapsed);
    g_pageLyr.Visibility(idx == 1 ? Visibility::Visible : Visibility::Collapsed);
    g_pageApps.Visibility(idx == 2 ? Visibility::Visible : Visibility::Collapsed);
    g_tabNowLine.Opacity(idx == 0 ? 1.0 : 0.0);
    g_tabLyrLine.Opacity(idx == 1 ? 1.0 : 0.0);
    g_tabAppsLine.Opacity(idx == 2 ? 1.0 : 0.0);
    g_tabNowBtn.Opacity(idx == 0 ? 1.0 : 0.55);
    g_tabLyrBtn.Opacity(idx == 1 ? 1.0 : 0.55);
    g_tabAppsBtn.Opacity(idx == 2 ? 1.0 : 0.55);
    if (idx == 1) g_lastLyrHighlight = -1; // immediately re-center active lyric when opening Lyrics tab
    try {
        target.Opacity(0.0);
        Storyboard sb;
        DoubleAnimation fa; fa.From(0.0); fa.To(1.0);
        fa.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(190)));
        CubicEase ce; ce.EasingMode(EasingMode::EaseOut); fa.EasingFunction(ce);
        Storyboard::SetTarget(fa, target);
        Storyboard::SetTargetProperty(fa, L"Opacity");
        sb.Children().Append(fa);
        sb.Begin();
    } catch (...) { target.Opacity(1.0); }
}

static Button MakeTabButton(const wchar_t* label, int idx, Border& underlineOut) {
    StackPanel sp;
    sp.Orientation(Orientation::Vertical);
    sp.Margin({10, 2, 10, 0});
    TextBlock tb;
    tb.Text(label);
    tb.Foreground(BrushARGB(255, 255, 255, 255));
    tb.FontFamily(FontFamily(L"Segoe UI Variable Text"));
    tb.FontSize(12);
    tb.FontWeight(FontWeights::Medium());
    tb.HorizontalAlignment(HorizontalAlignment::Center);
    Border u;
    u.Height(1.6); u.Width(18);
    u.CornerRadius({1, 1, 1, 1});
    u.Background(BrushARGB(255, 255, 255, 255));
    u.Margin({0, 4, 0, 0});
    u.HorizontalAlignment(HorizontalAlignment::Center);
    sp.Children().Append(tb);
    sp.Children().Append(u);
    underlineOut = u;

    Button b;
    b.Content(sp);
    b.Background(BrushARGB(0, 0, 0, 0));
    b.BorderThickness({0, 0, 0, 0});
    b.Padding({0, 0, 0, 0});
    b.Click([idx](IInspectable const&, RoutedEventArgs const&) { SelectTab(idx); });
    return b;
}

static void SetPillExpanded(bool expand) {
    if (!g_pill || g_unloading) return;
    try {
        g_hovered = expand;
        if (g_hideIconsTimer) g_hideIconsTimer.Stop();

        // Capture live animated width/opacity so mid-flight reversal is 100% seamless
        double curW = g_pill.ActualWidth() > 0 ? g_pill.ActualWidth() : g_pill.Width();
        if (g_expandSb) { g_expandSb.Stop(); g_expandSb = nullptr; }

        const ModConfig cfg = GetConfig();
        double targetW = expand ? (double)cfg.pillWidth : (double)cfg.collapsedWidth;
        if (expand) {
            if (g_leftControls) g_leftControls.Visibility(Visibility::Visible);
            if (g_rightControls) g_rightControls.Visibility(Visibility::Visible);
            if (g_moreBtn) g_moreBtn.Visibility(Visibility::Visible);
        }
        if (g_pillProgTrack) g_pillProgTrack.Margin(expand ? Thickness{30, 0, 4, 1.5} : Thickness{30, 0, 12, 1.5});

        Storyboard sb;
        // Silky Dynamic-Island deceleration on open, gentle symmetrical ease on close
        auto wDur = DurationHelper::FromTimeSpan(std::chrono::milliseconds(expand ? 340 : 260));
        DoubleAnimation wAnim;
        wAnim.From(curW);
        wAnim.To(targetW);
        wAnim.Duration(wDur);
        if (expand) {
            ExponentialEase ee; ee.Exponent(4.8); ee.EasingMode(EasingMode::EaseOut);
            wAnim.EasingFunction(ee);
        } else {
            CubicEase ce; ce.EasingMode(EasingMode::EaseInOut);
            wAnim.EasingFunction(ce);
        }
        wAnim.EnableDependentAnimation(true);
        Storyboard::SetTarget(wAnim, g_pill);
        Storyboard::SetTargetProperty(wAnim, L"Width");
        sb.Children().Append(wAnim);

        // Gentle hover wash brighten matching Windows 11's native Search pill (13% -> 20% white)
        if (g_pillBgBrush) {
            ColorAnimation bgAnim;
            bgAnim.To(Color{static_cast<uint8_t>(expand ? 52 : 34), 255, 255, 255});
            bgAnim.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(expand ? 180 : 200)));
            CubicEase bgEase; bgEase.EasingMode(EasingMode::EaseOut);
            bgAnim.EasingFunction(bgEase);
            bgAnim.EnableDependentAnimation(true);
            Storyboard::SetTarget(bgAnim, g_pillBgBrush);
            Storyboard::SetTargetProperty(bgAnim, L"Color");
            sb.Children().Append(bgAnim);
        }

        // GPU-composited opacity + subtle horizontal slide for buttons (zero jarring pop!)
        auto fDur = DurationHelper::FromTimeSpan(std::chrono::milliseconds(expand ? 240 : 120));
        auto fDelay = TimeSpan{std::chrono::milliseconds(expand ? 55 : 0)};
        CubicEase fEase; fEase.EasingMode(expand ? EasingMode::EaseOut : EasingMode::EaseIn);

        auto addFadeSlide = [&](UIElement const& el, CompositeTransform const& tr, double fromOff) {
            if (!el) return;
            DoubleAnimation fa;
            fa.To(expand ? 1.0 : 0.0);
            fa.Duration(fDur);
            fa.BeginTime(fDelay);
            fa.EasingFunction(fEase);
            Storyboard::SetTarget(fa, el);
            Storyboard::SetTargetProperty(fa, L"Opacity");
            sb.Children().Append(fa);

            if (tr) {
                DoubleAnimation xa;
                xa.To(expand ? 0.0 : fromOff);
                xa.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(expand ? 280 : 140)));
                xa.BeginTime(fDelay);
                xa.EasingFunction(fEase);
                Storyboard::SetTarget(xa, tr);
                Storyboard::SetTargetProperty(xa, L"TranslateX");
                sb.Children().Append(xa);
            }
        };

        addFadeSlide(g_leftControls, g_leftTrans, -8.0);
        addFadeSlide(g_rightControls, g_rightTrans, 8.0);
        addFadeSlide(g_moreBtn, nullptr, 0.0);

        g_expandSb = sb;
        sb.Begin();

        // Collapse Visibility only AFTER the smooth fade-out finishes
        if (!expand && g_hideIconsTimer) g_hideIconsTimer.Start();
    } catch (...) {}
}

static void OpenPopup(int tabIdx) {
    try {
        if (!g_flyout || !g_pill) return;
        SelectTab(tabIdx);
        FlyoutShowOptions opts;
        opts.Placement(FlyoutPlacementMode::Top);
        opts.ShowMode(FlyoutShowMode::Standard);
        g_flyout.ShowAt(g_pill, opts);
    } catch (...) {}
}

static void StyleSeekSliderMonochrome(Slider const& sl) {
    auto res = sl.Resources();
    auto white = BrushARGB(255, 255, 255, 255);
    auto track = BrushARGB(68, 255, 255, 255);
    auto thumbRim = BrushARGB(160, 255, 255, 255);
    for (auto k : {L"SliderTrackValueFill", L"SliderTrackValueFillPointerOver", L"SliderTrackValueFillPressed"})
        res.Insert(winrt::box_value(k), white);
    for (auto k : {L"SliderTrackFill", L"SliderTrackFillPointerOver", L"SliderTrackFillPressed"})
        res.Insert(winrt::box_value(k), track);
    for (auto k : {L"SliderThumbBackground", L"SliderThumbBackgroundPointerOver", L"SliderThumbBackgroundPressed"})
        res.Insert(winrt::box_value(k), white);
    res.Insert(winrt::box_value(L"SliderOuterThumbBackground"), thumbRim);
}

static void BuildFlyout() {
    g_flyout = Flyout();
    g_flyout.Placement(FlyoutPlacementMode::Top);
    // Crucial: taskbar XAML root is ~48px tall; allow floating above taskbar without clipping!
    g_flyout.ShouldConstrainToRootBounds(false);
    g_flyout.Opened([](IInspectable const&, IInspectable const&) {
        g_flyoutOpen = true;
        try {
            if (!g_card || !g_cardTrans) return;
            g_card.Opacity(0.0);
            g_cardTrans.TranslateY(18.0);
            g_cardTrans.ScaleX(0.95);
            g_cardTrans.ScaleY(0.95);
            Storyboard sb;
            ExponentialEase ee; ee.Exponent(4.2); ee.EasingMode(EasingMode::EaseOut);
            auto dur = DurationHelper::FromTimeSpan(std::chrono::milliseconds(300));
            DoubleAnimation op; op.From(0.0); op.To(1.0); op.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(220))); op.EasingFunction(ee);
            DoubleAnimation ty; ty.From(18.0); ty.To(0.0); ty.Duration(dur); ty.EasingFunction(ee);
            DoubleAnimation sx; sx.From(0.95); sx.To(1.0); sx.Duration(dur); sx.EasingFunction(ee);
            DoubleAnimation sy; sy.From(0.95); sy.To(1.0); sy.Duration(dur); sy.EasingFunction(ee);
            Storyboard::SetTarget(op, g_card); Storyboard::SetTargetProperty(op, L"Opacity");
            Storyboard::SetTarget(ty, g_cardTrans); Storyboard::SetTargetProperty(ty, L"TranslateY");
            Storyboard::SetTarget(sx, g_cardTrans); Storyboard::SetTargetProperty(sx, L"ScaleX");
            Storyboard::SetTarget(sy, g_cardTrans); Storyboard::SetTargetProperty(sy, L"ScaleY");
            sb.Children().Append(op); sb.Children().Append(ty); sb.Children().Append(sx); sb.Children().Append(sy);
            sb.Begin();
        } catch (...) { if (g_card) g_card.Opacity(1.0); }
    });
    g_flyout.Closed([](IInspectable const&, IInspectable const&) {
        g_flyoutOpen = false;
        if (g_collapseTimer) g_collapseTimer.Start();
    });

    Style ps;
    ps.TargetType(winrt::xaml_typename<FlyoutPresenter>());
    ps.Setters().Append(Setter(XamlControl::BackgroundProperty(), BrushARGB(0, 0, 0, 0)));
    ps.Setters().Append(Setter(XamlControl::BorderThicknessProperty(), winrt::box_value(Thickness{0, 0, 0, 0})));
    ps.Setters().Append(Setter(XamlControl::PaddingProperty(), winrt::box_value(Thickness{0, 0, 0, 0})));
    ps.Setters().Append(Setter(FrameworkElement::MaxWidthProperty(), winrt::box_value(420.0)));
    ps.Setters().Append(Setter(FrameworkElement::MaxHeightProperty(), winrt::box_value(560.0)));
    ps.Setters().Append(Setter(ScrollViewer::VerticalScrollBarVisibilityProperty(), winrt::box_value(ScrollBarVisibility::Disabled)));
    ps.Setters().Append(Setter(ScrollViewer::HorizontalScrollBarVisibilityProperty(), winrt::box_value(ScrollBarVisibility::Disabled)));
    g_flyout.FlyoutPresenterStyle(ps);

    // Tall vertical Vision Pro glass card floating 10px above the taskbar pill
    g_card = Border();
    auto& card = g_card;
    g_cardTrans = CompositeTransform();
    card.RenderTransformOrigin({0.5, 1.0});
    card.RenderTransform(g_cardTrans);
    card.Width(308);
    card.Height(486);
    card.Margin({0, 0, 0, 10});
    card.CornerRadius({24, 24, 24, 24});
    card.Background(BrushARGB(245, 16, 18, 24));
    card.BorderBrush(MakeGlassRimBrush(92, 50, 28));
    card.BorderThickness({1, 1, 1, 1});
    card.Padding({22, 16, 22, 18});

    Grid root;
    RowDefinition r0; r0.Height(GridLengthHelper::Auto());
    RowDefinition r1; r1.Height({1, GridUnitType::Star});
    root.RowDefinitions().Append(r0);
    root.RowDefinitions().Append(r1);

    StackPanel tabs;
    tabs.Orientation(Orientation::Horizontal);
    tabs.HorizontalAlignment(HorizontalAlignment::Center);
    tabs.Margin({0, 0, 0, 14});
    g_tabNowBtn = MakeTabButton(L"Now Playing", 0, g_tabNowLine);
    g_tabLyrBtn = MakeTabButton(L"Lyrics", 1, g_tabLyrLine);
    g_tabAppsBtn = MakeTabButton(L"Apps", 2, g_tabAppsLine);
    tabs.Children().Append(g_tabNowBtn);
    tabs.Children().Append(g_tabLyrBtn);
    tabs.Children().Append(g_tabAppsBtn);
    Grid::SetRow(tabs, 0);
    root.Children().Append(tabs);

    Grid host;
    Grid::SetRow(host, 1);
    root.Children().Append(host);

    // Tab 0: Vertical Now Playing card
    g_pageNow = Grid();
    for (int i = 0; i < 5; ++i) {
        RowDefinition rd;
        rd.Height(i == 4 ? GridLength{1, GridUnitType::Star} : GridLengthHelper::Auto());
        g_pageNow.RowDefinitions().Append(rd);
    }

    // Large centered rounded album art
    g_fArtBorder = Border();
    g_fArtBorder.Width(162); g_fArtBorder.Height(162);
    g_fArtBorder.CornerRadius({22, 22, 22, 22});
    g_fArtBorder.HorizontalAlignment(HorizontalAlignment::Center);
    g_fArtBorder.Background(BrushARGB(34, 255, 255, 255));
    g_fArtBorder.BorderBrush(MakeGlassRimBrush(64, 34, 18));
    g_fArtBorder.BorderThickness({1, 1, 1, 1});
    g_fArtBorder.Margin({0, 0, 0, 12});
    g_fArtFallback = FontIcon();
    g_fArtFallback.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    g_fArtFallback.Glyph(L"\uE8D6");
    g_fArtFallback.FontSize(46);
    g_fArtFallback.Foreground(BrushARGB(200, 255, 255, 255));
    g_fArtBorder.Child(g_fArtFallback);
    Grid::SetRow(g_fArtBorder, 0);
    g_pageNow.Children().Append(g_fArtBorder);

    // Centered app + title + artist
    StackPanel meta;
    meta.HorizontalAlignment(HorizontalAlignment::Center);
    meta.Margin({0, 0, 0, 12});
    g_fApp = TextBlock();
    g_fApp.Text(L"MEDIA");
    g_fApp.FontSize(9.5);
    g_fApp.FontWeight(FontWeights::SemiBold());
    g_fApp.Foreground(BrushARGB(145, 255, 255, 255));
    g_fApp.HorizontalAlignment(HorizontalAlignment::Center);

    g_fTitle = TextBlock();
    g_fTitle.Text(L"Nothing playing");
    g_fTitle.FontFamily(FontFamily(L"Segoe UI Variable Display"));
    g_fTitle.FontSize(18);
    g_fTitle.FontWeight(FontWeights::SemiBold());
    g_fTitle.Foreground(BrushARGB(255, 255, 255, 255));
    g_fTitle.HorizontalAlignment(HorizontalAlignment::Center);
    g_fTitle.TextTrimming(TextTrimming::CharacterEllipsis);
    g_fTitle.MaxWidth(260);

    g_fArtist = TextBlock();
    g_fArtist.Text(L"Spotify, Apple Music, or browser");
    g_fArtist.FontFamily(FontFamily(L"Segoe UI Variable Text"));
    g_fArtist.FontSize(12.5);
    g_fArtist.Foreground(BrushARGB(175, 255, 255, 255));
    g_fArtist.HorizontalAlignment(HorizontalAlignment::Center);
    g_fArtist.TextTrimming(TextTrimming::CharacterEllipsis);
    g_fArtist.MaxWidth(260);

    meta.Children().Append(g_fApp);
    meta.Children().Append(g_fTitle);
    meta.Children().Append(g_fArtist);
    Grid::SetRow(meta, 1);
    g_pageNow.Children().Append(meta);

    // Full-width monochrome seek slider + timestamps beneath
    StackPanel seekStack;
    seekStack.Margin({0, 0, 0, 10});
    g_fSeek = Slider();
    g_fSeek.Minimum(0); g_fSeek.Maximum(100); g_fSeek.Value(0);
    StyleSeekSliderMonochrome(g_fSeek);
    g_fSeek.PointerPressed([](IInspectable const&, PointerRoutedEventArgs const&) { g_seeking = true; });
    g_fSeek.PointerReleased([](IInspectable const&, PointerRoutedEventArgs const&) {
        g_seeking = false;
        SendMediaCommand(L"seek", g_fSeek.Value());
    });
    g_fSeek.PointerCaptureLost([](IInspectable const&, PointerRoutedEventArgs const&) {
        if (g_seeking) { g_seeking = false; SendMediaCommand(L"seek", g_fSeek.Value()); }
    });
    Grid timesRow;
    g_fElapsed = TextBlock();
    g_fElapsed.Text(L"0:00");
    g_fElapsed.FontSize(10.5);
    g_fElapsed.Foreground(BrushARGB(160, 255, 255, 255));
    g_fElapsed.HorizontalAlignment(HorizontalAlignment::Left);

    g_fDuration = TextBlock();
    g_fDuration.Text(L"0:00");
    g_fDuration.FontSize(10.5);
    g_fDuration.Foreground(BrushARGB(160, 255, 255, 255));
    g_fDuration.HorizontalAlignment(HorizontalAlignment::Right);
    timesRow.Margin({0, -4, 0, 0});
    timesRow.Children().Append(g_fElapsed);
    timesRow.Children().Append(g_fDuration);
    seekStack.Children().Append(g_fSeek);
    seekStack.Children().Append(timesRow);
    Grid::SetRow(seekStack, 2);
    g_pageNow.Children().Append(seekStack);

    // Centered transport row: every button center locked onto the exact same horizontal midline!
    StackPanel ctrl;
    ctrl.Orientation(Orientation::Horizontal);
    ctrl.HorizontalAlignment(HorizontalAlignment::Center);
    ctrl.VerticalAlignment(VerticalAlignment::Center);
    ctrl.Height(52);
    ctrl.Margin({0, 2, 0, 4});

    Grid shufWrap;
    shufWrap.Width(36); shufWrap.Height(48);
    shufWrap.VerticalAlignment(VerticalAlignment::Center);
    g_fShuffleBtn = MakeIconButton(L"\uE8B1", 13.5, 32, 240, []() { SendMediaCommand(L"shuffle"); });
    g_fShuffleBtn.Opacity(0.45);
    g_fShuffleBtn.HorizontalAlignment(HorizontalAlignment::Center);
    g_fShuffleBtn.VerticalAlignment(VerticalAlignment::Center);
    g_fShuffleDot = XamlEllipse();
    g_fShuffleDot.Width(4); g_fShuffleDot.Height(4);
    g_fShuffleDot.Fill(BrushARGB(255, 255, 255, 255));
    g_fShuffleDot.HorizontalAlignment(HorizontalAlignment::Center);
    g_fShuffleDot.VerticalAlignment(VerticalAlignment::Bottom);
    g_fShuffleDot.Margin({0, 0, 0, 2});
    g_fShuffleDot.Visibility(Visibility::Collapsed);
    shufWrap.Children().Append(g_fShuffleBtn);
    shufWrap.Children().Append(g_fShuffleDot);

    auto prevB = MakeIconButton(L"\uE892", 16, 36, 245, []() { SendMediaCommand(L"prev"); });
    prevB.VerticalAlignment(VerticalAlignment::Center);
    prevB.Margin({12, 0, 12, 0});

    g_fPlayIcon = FontIcon();
    g_fPlayIcon.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    g_fPlayIcon.Glyph(L"\uE768");
    g_fPlayIcon.FontSize(17);
    g_fPlayIcon.Foreground(BrushARGB(255, 255, 255, 255));
    Button playB;
    playB.Content(g_fPlayIcon);
    playB.Width(48); playB.Height(48);
    playB.CornerRadius({24, 24, 24, 24});
    playB.VerticalAlignment(VerticalAlignment::Center);
    playB.Background(BrushARGB(40, 255, 255, 255));
    playB.BorderBrush(MakeGlassRimBrush(72, 38, 20));
    playB.BorderThickness({1, 1, 1, 1});
    playB.Click([](IInspectable const&, RoutedEventArgs const&) { SendMediaCommand(L"toggle"); });

    auto nextB = MakeIconButton(L"\uE893", 16, 36, 245, []() { SendMediaCommand(L"next"); });
    nextB.VerticalAlignment(VerticalAlignment::Center);
    nextB.Margin({12, 0, 12, 0});

    Grid repWrap;
    repWrap.Width(36); repWrap.Height(48);
    repWrap.VerticalAlignment(VerticalAlignment::Center);
    g_fRepeatIcon = FontIcon();
    g_fRepeatIcon.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    g_fRepeatIcon.Glyph(L"\uE8EE");
    g_fRepeatIcon.FontSize(13.5);
    g_fRepeatIcon.Foreground(BrushARGB(240, 255, 255, 255));
    g_fRepeatBtn = Button();
    g_fRepeatBtn.Content(g_fRepeatIcon);
    g_fRepeatBtn.Width(32); g_fRepeatBtn.Height(32); g_fRepeatBtn.Padding({0, 0, 0, 0});
    g_fRepeatBtn.HorizontalAlignment(HorizontalAlignment::Center);
    g_fRepeatBtn.VerticalAlignment(VerticalAlignment::Center);
    g_fRepeatBtn.Background(BrushARGB(0, 0, 0, 0)); g_fRepeatBtn.BorderThickness({0, 0, 0, 0});
    g_fRepeatBtn.CornerRadius({16, 16, 16, 16});
    g_fRepeatBtn.Opacity(0.45);
    g_fRepeatBtn.Click([](IInspectable const&, RoutedEventArgs const&) { SendMediaCommand(L"repeat"); });
    g_fRepeatDot = XamlEllipse();
    g_fRepeatDot.Width(4); g_fRepeatDot.Height(4);
    g_fRepeatDot.Fill(BrushARGB(255, 255, 255, 255));
    g_fRepeatDot.HorizontalAlignment(HorizontalAlignment::Center);
    g_fRepeatDot.VerticalAlignment(VerticalAlignment::Bottom);
    g_fRepeatDot.Margin({0, 0, 0, 2});
    g_fRepeatDot.Visibility(Visibility::Collapsed);
    repWrap.Children().Append(g_fRepeatBtn);
    repWrap.Children().Append(g_fRepeatDot);

    ctrl.Children().Append(shufWrap);
    ctrl.Children().Append(prevB);
    ctrl.Children().Append(playB);
    ctrl.Children().Append(nextB);
    ctrl.Children().Append(repWrap);
    Grid::SetRow(ctrl, 3);
    g_pageNow.Children().Append(ctrl);

    g_fMiniLyric = TextBlock();
    g_fMiniLyric.FontFamily(FontFamily(L"Segoe UI Variable Text"));
    g_fMiniLyric.FontSize(12);
    g_fMiniLyric.MinHeight(34);
    g_fMiniLyric.Margin({4, 6, 4, 0});
    g_fMiniLyric.Foreground(BrushARGB(205, 255, 255, 255));
    g_fMiniLyric.HorizontalAlignment(HorizontalAlignment::Center);
    g_fMiniLyric.VerticalAlignment(VerticalAlignment::Center);
    g_fMiniLyric.TextAlignment(TextAlignment::Center);
    g_fMiniLyric.TextWrapping(TextWrapping::Wrap);
    g_fMiniLyric.MaxLines(2);
    Grid::SetRow(g_fMiniLyric, 4);
    g_pageNow.Children().Append(g_fMiniLyric);
    host.Children().Append(g_pageNow);

    // Tab 1: Tall vertical synced lyrics (click any line to seek!)
    g_pageLyr = Grid();
    g_lyrPanel = StackPanel();
    g_lyrPanel.Margin({4, 24, 4, 80});
    g_lyrScroll = ScrollViewer();
    g_lyrScroll.VerticalScrollBarVisibility(ScrollBarVisibility::Hidden);
    g_lyrScroll.Content(g_lyrPanel);
    g_lyrStatusBlock = TextBlock();
    g_lyrStatusBlock.Text(g_lyricStatus);
    g_lyrStatusBlock.FontSize(12);
    g_lyrStatusBlock.Foreground(BrushARGB(155, 255, 255, 255));
    g_lyrStatusBlock.HorizontalAlignment(HorizontalAlignment::Center);
    g_lyrStatusBlock.VerticalAlignment(VerticalAlignment::Center);
    g_lyrStatusBlock.TextWrapping(TextWrapping::Wrap);
    g_lyrStatusBlock.TextAlignment(TextAlignment::Center);
    g_pageLyr.Children().Append(g_lyrScroll);
    g_pageLyr.Children().Append(g_lyrStatusBlock);
    host.Children().Append(g_pageLyr);

    // Tab 2: Active Media Apps
    g_pageApps = Grid();
    g_appsPanel = StackPanel();
    ScrollViewer appScroll;
    appScroll.VerticalScrollBarVisibility(ScrollBarVisibility::Hidden);
    appScroll.Content(g_appsPanel);
    g_pageApps.Children().Append(appScroll);
    host.Children().Append(g_pageApps);

    card.Child(root);
    g_flyout.Content(card);
    SelectTab(0);
}

static void RefreshUiOnThread() {
    if (g_unloading || !g_pill) return;
    ApplyThumbnailOnUiThread();
    MediaState m;
    std::vector<LyricLine> lyr;
    std::wstring lyrStatus;
    std::wstring lyrKey;
    ModConfig cfg;
    {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        m = g_media;
        lyr = g_lyrics;
        lyrStatus = g_lyricStatus;
        lyrKey = g_loadedLyricKey;
        cfg = g_cfg;
    }

    if (cfg.hideWhenIdle && !m.hasSession) {
        g_pill.Visibility(Visibility::Collapsed);
        return;
    }
    g_pill.Visibility(Visibility::Visible);

    double elapsed = m.posSec;
    if (m.hasSession && m.isPlaying && m.capturedAt.time_since_epoch().count() > 0) {
        elapsed += std::chrono::duration<double>(std::chrono::steady_clock::now() - m.capturedAt).count();
    }
    if (elapsed < 0) elapsed = 0;
    if (m.durSec > 0 && elapsed > m.durSec) elapsed = m.durSec;

    g_pillTitle.Text(m.hasSession ? (m.title.empty() ? m.appName : m.title) : L"Nothing playing");
    g_pillArtist.Text(m.hasSession ? (m.artist.empty() ? m.appName : m.artist) : L"Ready for media");
    g_pillPlayIcon.Glyph(m.isPlaying ? L"\uE769" : L"\uE768");

    if (!m.hasSession) {
        g_artEllipse.Visibility(Visibility::Collapsed);
        g_artFallback.Visibility(Visibility::Visible);
        g_fArtBorder.Background(BrushARGB(42, 255, 255, 255));
        g_fArtFallback.Visibility(Visibility::Visible);
        g_uiThumbKey.clear();
    }

    if (m.hasSession && m.durSec > 0) {
        g_pillProgTrack.Visibility(Visibility::Visible);
        double targetR = std::clamp(elapsed / m.durSec, 0.0, 1.0);
        // Smooth GPU ScaleX lerp (zero layout recalculation!)
        if (std::fabs(targetR - g_progCurRatio) > 0.08) g_progCurRatio = targetR;
        else g_progCurRatio += (targetR - g_progCurRatio) * 0.28;
        if (g_progScale) g_progScale.ScaleX(g_progCurRatio);
    } else {
        g_pillProgTrack.Visibility(Visibility::Collapsed);
        g_progCurRatio = 0.0;
    }

    // Flyout content
    g_fApp.Text(m.hasSession ? m.appName : L"MEDIA");
    g_fTitle.Text(m.hasSession ? (m.title.empty() ? m.appName : m.title) : L"Nothing playing");
    g_fArtist.Text(m.hasSession ? (m.artist.empty() ? m.appName : m.artist) : L"Spotify, Apple Music, or browser");
    g_fPlayIcon.Glyph(m.isPlaying ? L"\uE769" : L"\uE768");
    g_fShuffleBtn.Opacity(m.isShuffling ? 1.0 : 0.45);
    g_fShuffleDot.Visibility(m.isShuffling ? Visibility::Visible : Visibility::Collapsed);
    g_fRepeatBtn.Opacity(m.repeatMode > 0 ? 1.0 : 0.45);
    g_fRepeatDot.Visibility(m.repeatMode > 0 ? Visibility::Visible : Visibility::Collapsed);
    g_fRepeatIcon.Glyph(m.repeatMode == 1 ? L"\uE8ED" : L"\uE8EE");
    if (!g_seeking) {
        g_fElapsed.Text(FmtTime(elapsed));
        g_fDuration.Text(m.durSec > 0 ? FmtTime(m.durSec) : L"--:--");
        g_fSeek.Maximum(m.durSec > 0 ? m.durSec : 100.0);
        g_fSeek.Value(m.durSec > 0 ? elapsed : 0.0);
    }

    // Lyrics list rebuild when track or line count changes (each synced line is click-to-seek; fixed font size = zero jump!)
    if (g_uiLyricKey != lyrKey || g_lyrBlocks.size() != lyr.size()) {
        g_uiLyricKey = lyrKey;
        g_lyrPanel.Children().Clear();
        g_lyrBlocks.clear();
        g_lyrTransforms.clear();
        g_lastLyrHighlight = -1;
        for (auto const& ln : lyr) {
            TextBlock tb;
            tb.Text(ln.text);
            tb.FontFamily(FontFamily(L"Segoe UI Variable Display"));
            tb.FontSize(14.5);
            tb.FontWeight(FontWeights::SemiBold());
            tb.Foreground(BrushARGB(255, 255, 255, 255));
            tb.Opacity(0.56);
            tb.TextWrapping(TextWrapping::Wrap);
            tb.Margin({2, 6, 4, 6});
            CompositeTransform ct;
            ct.ScaleX(1.0);
            ct.ScaleY(1.0);
            tb.RenderTransformOrigin({0.0, 0.5});
            tb.RenderTransform(ct);
            if (ln.timeSec >= 0) {
                double ts = ln.timeSec;
                tb.Tapped([ts](IInspectable const&, TappedRoutedEventArgs const&) { SendMediaCommand(L"seek", ts); });
            }
            g_lyrBlocks.push_back(tb);
            g_lyrTransforms.push_back(ct);
            g_lyrPanel.Children().Append(tb);
        }
    }
    g_lyrStatusBlock.Visibility(lyr.empty() ? Visibility::Visible : Visibility::Collapsed);
    g_lyrStatusBlock.Text(lyrStatus);

    int activeIdx = -1;
    std::wstring curLyric;
    double lyrTime = elapsed + (cfg.lyricOffsetMs / 1000.0);
    if (!lyr.empty() && lyr[0].timeSec >= 0) {
        for (int i = 0; i < (int)lyr.size(); ++i) {
            if (lyr[i].timeSec <= lyrTime + 0.15) activeIdx = i;
            else break;
        }
        if (activeIdx >= 0) curLyric = lyr[activeIdx].text;
    }

    // Subtle soft cross-fade on Now Playing bottom mini-lyric
    if (curLyric != g_lastMiniLyric) {
        g_lastMiniLyric = curLyric;
        g_fMiniLyric.Text(curLyric);
        try {
            if (!curLyric.empty()) {
                g_fMiniLyric.Opacity(0.0);
                Storyboard msb;
                DoubleAnimation ma; ma.From(0.0); ma.To(1.0);
                ma.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(280)));
                CubicEase me; me.EasingMode(EasingMode::EaseOut); ma.EasingFunction(me);
                Storyboard::SetTarget(ma, g_fMiniLyric);
                Storyboard::SetTargetProperty(ma, L"Opacity");
                msb.Children().Append(ma);
                msb.Begin();
            }
        } catch (...) { g_fMiniLyric.Opacity(1.0); }
    }

    // Subtle GPU-composited lyric highlight (smooth opacity fade + barely-there 3.5% lift, zero layout shift!)
    if (activeIdx >= 0 && activeIdx != g_lastLyrHighlight && activeIdx < (int)g_lyrBlocks.size()) {
        auto animLyric = [&](int idx, bool active) {
            if (idx < 0 || idx >= (int)g_lyrBlocks.size() || idx >= (int)g_lyrTransforms.size()) return;
            try {
                Storyboard lsb;
                auto dur = DurationHelper::FromTimeSpan(std::chrono::milliseconds(active ? 380 : 340));
                CubicEase ease; ease.EasingMode(EasingMode::EaseOut);
                DoubleAnimation op; op.To(active ? 1.0 : 0.56); op.Duration(dur); op.EasingFunction(ease);
                DoubleAnimation sx; sx.To(active ? 1.035 : 1.0); sx.Duration(dur); sx.EasingFunction(ease);
                DoubleAnimation sy; sy.To(active ? 1.035 : 1.0); sy.Duration(dur); sy.EasingFunction(ease);
                Storyboard::SetTarget(op, g_lyrBlocks[idx]); Storyboard::SetTargetProperty(op, L"Opacity");
                Storyboard::SetTarget(sx, g_lyrTransforms[idx]); Storyboard::SetTargetProperty(sx, L"ScaleX");
                Storyboard::SetTarget(sy, g_lyrTransforms[idx]); Storyboard::SetTargetProperty(sy, L"ScaleY");
                lsb.Children().Append(op); lsb.Children().Append(sx); lsb.Children().Append(sy);
                lsb.Begin();
            } catch (...) {
                g_lyrBlocks[idx].Opacity(active ? 1.0 : 0.56);
            }
        };
        animLyric(g_lastLyrHighlight, false);
        animLyric(activeIdx, true);
        g_lastLyrHighlight = activeIdx;
        try {
            if (g_activeTab == 1 && g_flyoutOpen && g_lyrScroll) {
                auto pt = g_lyrBlocks[activeIdx].TransformToVisual(g_lyrPanel).TransformPoint({0, 0});
                double vpH = g_lyrScroll.ViewportHeight();
                double targetY = std::max(0.0, (double)pt.Y - (vpH * 0.36));
                g_lyrScroll.ChangeView(nullptr, targetY, nullptr, false);
            }
        } catch (...) {}
    }

    // Apps list (only rebuild when session list or playback state changes!)
    std::wstring appsSig;
    for (auto const& s : m.sessions)
        appsSig += s.id + L"|" + s.title + L"|" + (s.isPlaying ? L"1" : L"0") + (s.isSelected ? L"1;" : L"0;");
    if (appsSig != g_lastAppsSig) {
        g_lastAppsSig = appsSig;
        g_appsPanel.Children().Clear();
        if (m.sessions.empty()) {
            TextBlock empty;
            empty.Text(L"No active media sessions");
            empty.Foreground(BrushARGB(140, 255, 255, 255));
            empty.FontSize(12);
            g_appsPanel.Children().Append(empty);
        } else {
            for (auto const& s : m.sessions) {
                Button item;
                item.HorizontalAlignment(HorizontalAlignment::Stretch);
                item.HorizontalContentAlignment(HorizontalAlignment::Stretch);
                item.Margin({0, 0, 0, 6});
                item.Padding({12, 8, 12, 8});
                item.CornerRadius({12, 12, 12, 12});
                item.Background(BrushARGB(s.isSelected ? 52 : 22, 255, 255, 255));
                item.BorderBrush(BrushARGB(s.isSelected ? 95 : 28, 255, 255, 255));
                item.BorderThickness({1, 1, 1, 1});
                StackPanel sp;
                TextBlock t1;
                t1.Text(s.title.empty() ? s.appName : s.title);
                t1.Foreground(BrushARGB(255, 255, 255, 255));
                t1.FontSize(12);
                t1.FontWeight(FontWeights::SemiBold());
                t1.TextTrimming(TextTrimming::CharacterEllipsis);

                TextBlock t2;
                t2.Text(s.appName + (s.artist.empty() ? L"" : (L" · " + s.artist)) + (s.isPlaying ? L"  • Playing" : L""));
                t2.Foreground(BrushARGB(160, 255, 255, 255));
                t2.FontSize(10.5);
                t2.TextTrimming(TextTrimming::CharacterEllipsis);

                sp.Children().Append(t1);
                sp.Children().Append(t2);
                item.Content(sp);
                std::wstring sid = s.id;
                item.Click([sid](IInspectable const&, RoutedEventArgs const&) { SendMediaCommand(L"switch", 0, sid); });
                g_appsPanel.Children().Append(item);
            }
        }
    }
}

static bool InjectIntoTaskbar(HWND hTaskbarWnd) {
    try {
        if (!hTaskbarWnd || g_unloading) return false;
        auto xamlRoot = GetTaskbarXamlRoot(hTaskbarWnd);
        if (!xamlRoot) { Wh_Log(L"VisionGlass: GetTaskbarXamlRoot returned null (hwnd=%p)", hTaskbarWnd); return false; }
        auto rootFe = xamlRoot.Content().try_as<FrameworkElement>();
        auto grid = FindTaskbarRootGrid(rootFe);
        if (!grid) { Wh_Log(L"VisionGlass: FindTaskbarRootGrid returned null"); return false; }
        const ModConfig cfg = GetConfig();
        Wh_Log(L"VisionGlass: Found RootGrid, injecting pill (width=%d)", cfg.pillWidth);

        if (g_pill && g_rootGrid == grid) return true;
        if (g_pill && g_rootGrid) {
            uint32_t idx = 0;
            if (g_rootGrid.Children().IndexOf(g_pill, idx)) g_rootGrid.Children().RemoveAt(idx);
        }

        BuildFlyout();

        // Single-layer native Windows 11 glass capsule matching the built-in Search pill (32px, r=16)
        g_pillBgBrush = BrushARGB(34, 255, 255, 255);
        g_pill = Border();
        g_pill.Name(L"VisionGlassPlayerPill");
        g_pill.Width((double)cfg.collapsedWidth);
        g_pill.Height(32);
        g_pill.CornerRadius({16, 16, 16, 16});
        g_pill.Background(g_pillBgBrush);
        g_pill.BorderBrush(MakeGlassRimBrush(62, 36, 22));
        g_pill.BorderThickness({1, 1, 1, 1});
        g_pill.HorizontalAlignment(HorizontalAlignment::Left);
        g_pill.VerticalAlignment(VerticalAlignment::Center);
        g_pill.Margin({(double)cfg.leftMargin, 0, 0, 0});
        g_pill.Padding({4, 0, 6, 0});

        g_collapseTimer = DispatcherTimer();
        g_collapseTimer.Interval(std::chrono::milliseconds(260));
        g_collapseTimer.Tick([](IInspectable const&, IInspectable const&) {
            g_collapseTimer.Stop();
            if (!g_flyoutOpen && g_hovered) SetPillExpanded(false);
        });
        g_hideIconsTimer = DispatcherTimer();
        g_hideIconsTimer.Interval(std::chrono::milliseconds(145));
        g_hideIconsTimer.Tick([](IInspectable const&, IInspectable const&) {
            g_hideIconsTimer.Stop();
            if (!g_hovered && !g_flyoutOpen) {
                if (g_leftControls) g_leftControls.Visibility(Visibility::Collapsed);
                if (g_rightControls) g_rightControls.Visibility(Visibility::Collapsed);
                if (g_moreBtn) g_moreBtn.Visibility(Visibility::Collapsed);
            }
        });
        g_pill.PointerEntered([](IInspectable const&, PointerRoutedEventArgs const&) {
            if (g_collapseTimer) g_collapseTimer.Stop();
            if (g_hideIconsTimer) g_hideIconsTimer.Stop();
            if (!g_hovered) SetPillExpanded(true);
        });
        g_pill.PointerExited([](IInspectable const&, PointerRoutedEventArgs const&) {
            if (!g_flyoutOpen && g_collapseTimer) g_collapseTimer.Start();
        });

        g_smoothTimer = DispatcherTimer();
        g_smoothTimer.Interval(std::chrono::milliseconds(50));
        g_smoothTimer.Tick([](IInspectable const&, IInspectable const&) {
            try { if (!g_unloading && g_injected) RefreshUiOnThread(); } catch (...) {}
        });
        g_smoothTimer.Start();

        // Flat single-row layout directly inside the capsule (no nested double border!)
        Grid row;
        ColumnDefinition c0; c0.Width(GridLengthHelper::Auto()); // left transport
        ColumnDefinition c1; c1.Width({1, GridUnitType::Star});  // tappable art + title + progress
        ColumnDefinition c2; c2.Width(GridLengthHelper::Auto()); // more (...)
        ColumnDefinition c3; c3.Width(GridLengthHelper::Auto()); // right icons
        row.ColumnDefinitions().Append(c0);
        row.ColumnDefinitions().Append(c1);
        row.ColumnDefinitions().Append(c2);
        row.ColumnDefinitions().Append(c3);

        // Left: monochrome transport (smooth fade + slide on hover)
        g_leftControls = StackPanel();
        g_leftControls.Orientation(Orientation::Horizontal);
        g_leftControls.VerticalAlignment(VerticalAlignment::Center);
        g_leftControls.Margin({2, 0, 5, 0});
        g_leftControls.Opacity(0.0);
        g_leftTrans = CompositeTransform();
        g_leftTrans.TranslateX(-8.0);
        g_leftControls.RenderTransform(g_leftTrans);
        g_leftControls.Visibility(Visibility::Collapsed);
        g_leftControls.Children().Append(MakeIconButton(L"\uE892", 11, 22, 220, []() { SendMediaCommand(L"prev"); }));
        g_pillPlayIcon = FontIcon();
        g_pillPlayIcon.FontFamily(FontFamily(L"Segoe Fluent Icons"));
        g_pillPlayIcon.Glyph(L"\uE768");
        g_pillPlayIcon.FontSize(12);
        g_pillPlayIcon.Foreground(BrushARGB(240, 255, 255, 255));
        Button playBtn;
        playBtn.Content(g_pillPlayIcon);
        playBtn.Width(24); playBtn.Height(24);
        playBtn.Padding({0, 0, 0, 0});
        playBtn.Background(BrushARGB(0, 0, 0, 0));
        playBtn.BorderThickness({0, 0, 0, 0});
        playBtn.CornerRadius({12, 12, 12, 12});
        playBtn.Click([](IInspectable const&, RoutedEventArgs const&) { SendMediaCommand(L"toggle"); });
        g_leftControls.Children().Append(playBtn);
        g_leftControls.Children().Append(MakeIconButton(L"\uE893", 11, 22, 220, []() { SendMediaCommand(L"next"); }));
        Grid::SetColumn(g_leftControls, 0);
        row.Children().Append(g_leftControls);

        // Center: tappable art + title/artist + hairline progress bar inside the same glass pill
        Grid midGrid;
        midGrid.Background(BrushARGB(0, 0, 0, 0)); // ensure transparent hit target across text area
        midGrid.VerticalAlignment(VerticalAlignment::Stretch);
        midGrid.Tapped([](IInspectable const&, TappedRoutedEventArgs const&) { OpenPopup(0); });
        ColumnDefinition mc0; mc0.Width(GridLengthHelper::Auto());
        ColumnDefinition mc1; mc1.Width({1, GridUnitType::Star});
        midGrid.ColumnDefinitions().Append(mc0);
        midGrid.ColumnDefinitions().Append(mc1);

        Grid artHost;
        artHost.Width(22); artHost.Height(22);
        artHost.Margin({0, 0, 8, 0});
        artHost.VerticalAlignment(VerticalAlignment::Center);
        g_artEllipse = XamlEllipse();
        g_artEllipse.Width(22); g_artEllipse.Height(22);
        g_artEllipse.Visibility(Visibility::Collapsed);
        g_artFallback = FontIcon();
        g_artFallback.FontFamily(FontFamily(L"Segoe Fluent Icons"));
        g_artFallback.Glyph(L"\uE8D6");
        g_artFallback.FontSize(11);
        g_artFallback.Foreground(BrushARGB(215, 255, 255, 255));
        artHost.Children().Append(g_artEllipse);
        artHost.Children().Append(g_artFallback);
        Grid::SetColumn(artHost, 0);
        midGrid.Children().Append(artHost);

        StackPanel txt;
        txt.VerticalAlignment(VerticalAlignment::Center);
        txt.Margin({0, 0, 6, 2});
        g_pillTitle = TextBlock();
        g_pillTitle.Text(L"Nothing playing");
        g_pillTitle.FontFamily(FontFamily(L"Segoe UI Variable Text"));
        g_pillTitle.FontSize(11.5);
        g_pillTitle.FontWeight(FontWeights::SemiBold());
        g_pillTitle.Foreground(BrushARGB(245, 255, 255, 255));
        g_pillTitle.LineHeight(12.5);
        g_pillTitle.LineStackingStrategy(LineStackingStrategy::BlockLineHeight);
        g_pillTitle.TextTrimming(TextTrimming::CharacterEllipsis);
        g_pillArtist = TextBlock();
        g_pillArtist.Text(L"Ready for media");
        g_pillArtist.FontFamily(FontFamily(L"Segoe UI Variable Text"));
        g_pillArtist.FontSize(9.5);
        g_pillArtist.Foreground(BrushARGB(172, 255, 255, 255));
        g_pillArtist.LineHeight(10.5);
        g_pillArtist.LineStackingStrategy(LineStackingStrategy::BlockLineHeight);
        g_pillArtist.TextTrimming(TextTrimming::CharacterEllipsis);
        txt.Children().Append(g_pillTitle);
        txt.Children().Append(g_pillArtist);
        Grid::SetColumn(txt, 1);
        midGrid.Children().Append(txt);

        g_pillProgTrack = Border();
        g_pillProgTrack.Height(1.5);
        g_pillProgTrack.CornerRadius({0.75, 0.75, 0.75, 0.75});
        g_pillProgTrack.Background(BrushARGB(40, 255, 255, 255));
        g_pillProgTrack.VerticalAlignment(VerticalAlignment::Bottom);
        g_pillProgTrack.Margin({30, 0, 12, 1.5});
        g_pillProgTrack.Visibility(Visibility::Collapsed);
        g_pillProgFill = Border();
        g_pillProgFill.Height(1.5);
        g_pillProgFill.CornerRadius({0.75, 0.75, 0.75, 0.75});
        g_pillProgFill.HorizontalAlignment(HorizontalAlignment::Stretch);
        g_pillProgFill.Background(BrushARGB(210, 255, 255, 255));
        g_progScale = CompositeTransform();
        g_progScale.ScaleX(0.0);
        g_pillProgFill.RenderTransformOrigin({0.0, 0.5});
        g_pillProgFill.RenderTransform(g_progScale);
        g_pillProgTrack.Child(g_pillProgFill);
        Grid::SetColumnSpan(g_pillProgTrack, 2);
        midGrid.Children().Append(g_pillProgTrack);

        Grid::SetColumn(midGrid, 1);
        row.Children().Append(midGrid);

        g_moreBtn = MakeIconButton(L"\uE712", 10.5, 20, 200, []() { OpenPopup(0); });
        g_moreBtn.Opacity(0.0);
        g_moreBtn.VerticalAlignment(VerticalAlignment::Center);
        g_moreBtn.Visibility(Visibility::Collapsed);
        Grid::SetColumn(g_moreBtn, 2);
        row.Children().Append(g_moreBtn);

        // Right: Lyrics & Apps icons (smooth fade + slide on hover)
        g_rightControls = StackPanel();
        g_rightControls.Orientation(Orientation::Horizontal);
        g_rightControls.VerticalAlignment(VerticalAlignment::Center);
        g_rightControls.Margin({3, 0, 1, 0});
        g_rightControls.Opacity(0.0);
        g_rightTrans = CompositeTransform();
        g_rightTrans.TranslateX(8.0);
        g_rightControls.RenderTransform(g_rightTrans);
        g_rightControls.Visibility(Visibility::Collapsed);
        g_rightControls.Children().Append(MakeIconButton(L"\uE8BD", 11, 22, 215, []() { OpenPopup(1); }));
        g_rightControls.Children().Append(MakeIconButton(L"\uE8FD", 11, 22, 215, []() { OpenPopup(2); }));
        Grid::SetColumn(g_rightControls, 3);
        row.Children().Append(g_rightControls);

        g_pill.Child(row);
        int colSpan = std::max(1, (int)grid.ColumnDefinitions().Size());
        Grid::SetColumn(g_pill, 0);
        Grid::SetColumnSpan(g_pill, colSpan);
        Canvas::SetZIndex(g_pill, 10);
        grid.Children().Append(g_pill);
        g_rootGrid = grid;
        g_injected = true;
        RefreshUiOnThread();
        Wh_Log(L"VisionGlass: Pill injected cleanly!");
        return true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"VisionGlass: Inject hresult_error 0x%08X: %s", ex.code().value, ex.message().c_str());
        return false;
    } catch (...) {
        Wh_Log(L"VisionGlass: Inject unknown exception");
        return false;
    }
}

static void RemoveFromTaskbar() {
    try {
        if (g_activeThumbOp) { g_activeThumbOp.Cancel(); g_activeThumbOp = nullptr; }
        if (g_collapseTimer) { g_collapseTimer.Stop(); g_collapseTimer = nullptr; }
        if (g_hideIconsTimer) { g_hideIconsTimer.Stop(); g_hideIconsTimer = nullptr; }
        if (g_smoothTimer) { g_smoothTimer.Stop(); g_smoothTimer = nullptr; }
        if (g_expandSb) { g_expandSb.Stop(); g_expandSb = nullptr; }
        if (g_flyout) { g_flyout.Hide(); g_flyout = nullptr; }
        if (g_pill && g_rootGrid) {
            uint32_t idx = 0;
            if (g_rootGrid.Children().IndexOf(g_pill, idx)) g_rootGrid.Children().RemoveAt(idx);
        }
    } catch (...) {}
    g_rootGrid = nullptr;
    g_pill = nullptr;
    g_pillBgBrush = nullptr;
    g_leftControls = nullptr;
    g_rightControls = nullptr;
    g_moreBtn = nullptr;
    g_card = nullptr;
    g_cardTrans = nullptr;
    g_leftTrans = nullptr;
    g_rightTrans = nullptr;
    g_progScale = nullptr;
    g_artEllipse = nullptr;
    g_artFallback = nullptr;
    g_pillTitle = nullptr;
    g_pillArtist = nullptr;
    g_pillPlayIcon = nullptr;
    g_pillProgTrack = nullptr;
    g_pillProgFill = nullptr;
    g_tabNowLine = nullptr; g_tabLyrLine = nullptr; g_tabAppsLine = nullptr;
    g_tabNowBtn = nullptr; g_tabLyrBtn = nullptr; g_tabAppsBtn = nullptr;
    g_pageNow = nullptr; g_pageLyr = nullptr; g_pageApps = nullptr;
    g_fArtBorder = nullptr;
    g_fArtFallback = nullptr;
    g_fApp = nullptr; g_fTitle = nullptr; g_fArtist = nullptr;
    g_fElapsed = nullptr; g_fDuration = nullptr; g_fMiniLyric = nullptr;
    g_fSeek = nullptr;
    g_fPlayIcon = nullptr;
    g_fShuffleBtn = nullptr; g_fRepeatBtn = nullptr;
    g_fRepeatIcon = nullptr;
    g_fShuffleDot = nullptr; g_fRepeatDot = nullptr;
    g_lyrScroll = nullptr;
    g_lyrPanel = nullptr;
    g_lyrStatusBlock = nullptr;
    g_lyrBlocks.clear();
    g_lyrTransforms.clear();
    g_appsPanel = nullptr;
    g_uiThumbKey.clear();
    g_uiLyricKey.clear();
    g_lastAppsSig.clear();
    g_lastMiniLyric.clear();
    g_lastLyrHighlight = -1;
    g_injected = false;
    g_hovered = false;
    g_flyoutOpen = false;
    g_seeking = false;
}

static void WorkerLoop() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    while (!g_unloading) {
        try {
            HWND hw = g_taskbarWnd.load();
            if (!hw || !IsWindow(hw)) {
                hw = FindCurrentProcessTaskbarWnd();
                g_taskbarWnd.store(hw);
            }

            // Inject directly on Shell_TrayWnd's real XAML UI thread!
            if (hw && !g_injected) {
                RunFromWindowThread(hw, [](void* p) {
                    HWND w = reinterpret_cast<HWND>(p);
                    if (!g_unloading) InjectIntoTaskbar(w);
                }, hw);
            }

            if (!mgr) mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            MediaState next;
            if (mgr) {
                auto all = mgr.GetSessions();
                auto chosen = PickSession(mgr, all);
                if (all) {
                    for (auto const& s : all) {
                        try {
                            auto p = s.TryGetMediaPropertiesAsync().get();
                            auto pb = s.GetPlaybackInfo();
                            next.sessions.push_back({
                                s.SourceAppUserModelId().c_str(),
                                FriendlyAppName(s.SourceAppUserModelId().c_str()),
                                p ? std::wstring(p.Title().c_str()) : L"",
                                p ? std::wstring(p.Artist().c_str()) : L"",
                                pb && pb.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing,
                                chosen && chosen.SourceAppUserModelId() == s.SourceAppUserModelId()
                            });
                        } catch (...) {}
                    }
                }
                if (chosen) {
                    next.hasSession = true;
                    next.sessionId = chosen.SourceAppUserModelId().c_str();
                    next.appName = FriendlyAppName(next.sessionId);
                    auto pb = chosen.GetPlaybackInfo();
                    if (pb) {
                        next.isPlaying = pb.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                        next.isShuffling = pb.IsShuffleActive() && pb.IsShuffleActive().Value();
                        if (pb.AutoRepeatMode()) {
                            auto rm = pb.AutoRepeatMode().Value();
                            next.repeatMode = rm == MediaPlaybackAutoRepeatMode::Track ? 1 : (rm == MediaPlaybackAutoRepeatMode::List ? 2 : 0);
                        }
                    }
                    auto tl = chosen.GetTimelineProperties();
                    if (tl) {
                        auto dur = tl.EndTime() > tl.StartTime() ? (tl.EndTime() - tl.StartTime()) : tl.EndTime();
                        double basePos = std::chrono::duration<double>(tl.Position()).count();
                        double ageSec = 0.0;
                        auto lastUpd = tl.LastUpdatedTime();
                        if (next.isPlaying && lastUpd.time_since_epoch().count() > 0) {
                            double d = std::chrono::duration<double>(winrt::clock::now() - lastUpd).count();
                            if (d > 0.0 && d < 600.0) ageSec = d;
                        }
                        next.durSec = std::chrono::duration<double>(dur).count();
                        next.posSec = basePos + ageSec;
                        if (next.durSec > 0 && next.posSec > next.durSec) next.posSec = next.durSec;
                        next.capturedAt = std::chrono::steady_clock::now();
                    }
                    if (auto props = chosen.TryGetMediaPropertiesAsync().get()) {
                        next.title = props.Title().c_str();
                        next.artist = props.Artist().c_str();
                        next.cacheKey = next.sessionId + L"|" + next.title + L"|" + next.artist;
                    }
                }
            }

            bool needThumb = false, needLyric = false;
            std::wstring lt, la; double ld = 0;
            {
                std::lock_guard<std::mutex> lk(g_stateMutex);
                auto now = std::chrono::steady_clock::now();
                if (now < g_optShuffleUntil) next.isShuffling = g_optShuffleVal;
                if (now < g_optRepeatUntil) next.repeatMode = g_optRepeatVal;
                g_media = next;
                if (next.hasSession && !next.cacheKey.empty() && next.cacheKey != g_lastThumbKey) {
                    g_lastThumbKey = next.cacheKey;
                    needThumb = true;
                }
                std::wstring lkKey = next.title + L"|" + next.artist;
                if (next.hasSession && !next.title.empty() && lkKey != g_lastLyricKey) {
                    g_lastLyricKey = lkKey;
                    g_loadedLyricKey.clear();
                    g_lyrics.clear();
                    g_lyricStatus = g_cfg.enableLyrics ? L"Loading lyrics…" : L"Lyrics disabled in settings";
                    lt = next.title; la = next.artist; ld = next.durSec;
                    needLyric = g_cfg.enableLyrics;
                }
            }
            if (needThumb) FetchThumbnailBytes(next.cacheKey);
            if (needLyric) {
                {
                    std::lock_guard<std::mutex> lk(g_lyricMutex);
                    g_pendingLyricReq = {lt + L"|" + la, lt, la, ld};
                    g_hasPendingLyricReq = true;
                }
                g_lyricCv.notify_one();
            }

            if (g_injected && !g_unloading) {
                HWND hw = g_taskbarWnd.load();
                if (hw && IsWindow(hw)) {
                    RunFromWindowThread(hw, [](void*) { RefreshUiOnThread(); }, nullptr);
                }
            }
        } catch (...) {}

        for (int i = 0; i < 6 && !g_unloading; ++i) Sleep(100);
    }
}

// ===========================================================================
// Windhawk Lifecycle & Hooks
// ===========================================================================
static void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    if (g_unloading) return;
    RemoveFromTaskbar();
    g_taskbarWnd.store(FindCurrentProcessTaskbarWnd());
}

static bool HookTaskbarDll() {
    HMODULE h = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!h) return false;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"}, &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &Std_Ref_Decref_Original},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"}, &TrayUI_StartTaskbar_Original, TrayUI_StartTaskbar_Hook},
    };
    return WindhawkUtils::HookSymbols(h, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

BOOL Wh_ModInit() {
    const wchar_t* rawCmd = GetCommandLineW();
    if (rawCmd) {
        std::wstring cmd = rawCmd;
        for (auto& c : cmd) c = towlower(c);
        if (cmd.find(L"/factory,") != std::wstring::npos) return FALSE;
    }
    g_unloading = false;
    LoadSettings();
    return HookTaskbarDll() ? TRUE : FALSE;
}

void Wh_ModAfterInit() {
    g_taskbarWnd.store(FindCurrentProcessTaskbarWnd());
    if (!g_workersStarted.exchange(true)) {
        g_worker = std::thread(WorkerLoop);
        g_cmdWorker = std::thread(CommandWorkerLoop);
        g_lyricWorker = std::thread(LyricWorkerLoop);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    HWND hw = g_taskbarWnd.load();
    if (g_injected && hw && IsWindow(hw) && !g_unloading) {
        RunFromWindowThread(hw, [](void*) {
            if (!g_pill) return;
            const ModConfig cfg = GetConfig();
            g_pill.Width(g_hovered ? (double)cfg.pillWidth : (double)cfg.collapsedWidth);
            g_pill.Margin({(double)cfg.leftMargin, 0, 0, 0});
            RefreshUiOnThread();
        }, nullptr);
    }
}

void Wh_ModUninit() {
    try {
        g_unloading = true;
        AbortActiveHttpRequest();
        g_cmdCv.notify_all();
        g_lyricCv.notify_all();
        if (g_workersStarted) {
            if (g_worker.joinable()) g_worker.join();
            if (g_cmdWorker.joinable()) g_cmdWorker.join();
            if (g_lyricWorker.joinable()) g_lyricWorker.join();
        }
        HWND hw = g_taskbarWnd.load();
        if (hw && IsWindow(hw)) {
            RunFromWindowThread(hw, [](void*) { RemoveFromTaskbar(); }, nullptr);
        }
    } catch (...) {}
}
