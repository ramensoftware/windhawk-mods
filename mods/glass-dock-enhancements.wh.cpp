// ==WindhawkMod==
// @id              glass-dock-enhancements
// @name            Glass Dock Enhancements
// @description     Enhances Glass Dock with an Apple Music split-screen Music Scene, synced lyrics, compact clock, dock auto-hide, smoother animations, volume scroll, elevated-app fix, and analytics blocking
// @version         1.0
// @author          mkasem06
// @github          https://github.com/mkasem06
// @homepage        https://github.com/mkasem06/glass-dock-enhancements
// @license         MIT
// @include         Glass Dock.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -luser32 -lole32 -ld3d11 -ldxgi -lwindowscodecs -lwinhttp -lwinmm -lcomctl32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Glass Dock Enhancements

Enhances **[Glass Dock](https://github.com/Nixouuu/glass-dock)** (`Glass Dock.exe` v2.1.1+) on Windows 11 with every feature and fix individually toggleable in **Settings**:

![Glass Dock Enhancements Music Scene](https://raw.githubusercontent.com/mkasem06/glass-dock-enhancements/main/assets/preview.jpg)

- **Apple Music Split-Screen Music Scene & Synced Lyrics:** Single-pass dynamic cover-color backdrop, left rounded-square high-res cover art via Windows SMTC, and a wide right column with 60fps animated synced lyrics (supports native Arabic RTL and Latin LTR).
- **Compact Un-Squished Clock:** Replaces Glass Dock's oversized horizontally squished `Bahnschrift` clock with a clean compact clock matching the date font (`Segoe UI` Bold by default), customizable in font, weight, width, and size.
- **Auto-Hide Dock During Music Scene:** Smoothly glides the dock off-screen while the Music Scene is open and slides it back up on bottom-edge hover.
- **Smoother Dock & App-Opening Animations:** Raises timer resolution to 1ms, enables DWM MMCSS & `ABOVE_NORMAL` process priority (restoring the previous priority on disable/unload), and adapts Glass Dock's 15ms UI animation timer/sleeps to your display's native refresh rate.
- **Scroll-on-Dock Volume & Middle-Click Mute:** Scroll over Glass Dock to adjust system volume (with high-resolution wheel/touchpad `WHEEL_DELTA` accumulation) and middle-click to toggle mute.
- **Elevated-App Stuck Dock Fix:** Keeps Glass Dock auto-hiding and re-revealing on bottom-edge hover over Administrator windows (such as Windhawk and Task Manager) by dispatching mouse updates safely on Glass Dock's hook-owning UI thread.
- **Analytics & Telemetry Blocker:** Blocks Glass Dock's Aptabase telemetry (`us.aptabase.com` via `WinHttpConnect`) purely in memory without writing any files to disk.

### Tip: Hiding the Windows 11 Volume Popup
If you use Glass Dock's Dynamic Island volume slider and also want to hide Windows 11's built-in volume popup (without hiding brightness, airplane mode, or camera indicators), install **[On-Screen Indicator Position](https://windhawk.net/mods/on-screen-indicator-position)** and set its volume indicator to hidden.

### Network & Privacy Notes
- **When requests are made:** Online lyrics lookups run **only while the Music Scene is open** (without a video clip), both **Apple Music split-screen Music Scene** and **Fetch synced lyrics online** are enabled, and the track is not already in the local cache. Any in-flight lookup is cancelled immediately if the Music Scene closes, so no requests run while it is closed.
- **Hosts contacted (HTTPS via WinHTTP, tried in order until lyrics are found):**
  - `lyricsplus.binimum.org` (`/v2/lyrics/get`)
  - `lrclib.net` (`/api/get`, `/api/search`)
  - `music.163.com` (`/api/search/get`, `/api/song/lyric`)
- **Data sent:** The current Windows SMTC media session's track title, artist, and duration. Only plain text/JSON lyrics are received and parsed for display.
- **Local cache & disabling:** Fetched lyrics are cached inside Windhawk's mod storage folder (automatically cleaned up if the mod is removed). Disable **Fetch synced lyrics online** in Settings to keep the split-screen Music Scene and cover art with zero network access.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- musicSceneRevamp: true
  $name: Apple Music split-screen Music Scene + reworked lyrics
  $description: Single-pass cover-color background, left rounded-square cover art, and right-side animated synced lyrics (when no YouTube clip is active)
- fetchLyricsOnline: true
  $name: Fetch synced lyrics online
  $description: Queries lyricsplus.binimum.org, lrclib.net, and music.163.com with the active SMTC track title, artist, and duration only while the Music Scene is open. Turn off to use the split-screen Music Scene with zero network requests
- autoHideDockInMusicScene: true
  $name: Auto-hide dock during Music Scene
  $description: Smoothly hides the dock while Music Scene is open and slides it back up when you hover the bottom edge of the screen
- lyricsFont: dubai
  $name: Lyrics font
  $options:
  - dubai: Dubai (Modern Arabic + Latin - Recommended)
  - segoe_display: Segoe UI Variable Display
  - segoe_ui: Segoe UI
  - calibri: Calibri
  - georgia: Georgia
  - tahoma: Tahoma
- lyricsFontCustom: ""
  $name: Custom lyrics font name (optional)
  $description: Type any installed Windows font family name to override the preset above
- lyricsFontSize: 42
  $name: Active lyrics font size (px)
  $description: Base size of the active lyric line (28 to 60, default 42)
- lyricsOffsetMs: 0
  $name: Lyrics timing offset (ms)
  $description: Fine-tune lyrics sync (-2000 to +2000 ms; positive shows lyrics earlier)
- customClockFont: true
  $name: Customize & un-squish Music Scene clock
  $description: Replace Glass Dock's giant horizontally squished Bahnschrift clock with a crisp compact clock matching the Date font
- clockFont: segoe_ui
  $name: Clock font
  $options:
  - segoe_ui: Segoe UI (Matches Date Font - Recommended)
  - segoe_display: Segoe UI Variable Display
  - segoe_light: Segoe UI Light (Minimal)
  - dubai: Dubai
  - georgia: Georgia (Classic Serif)
  - trebuchet: Trebuchet MS (Geometric)
  - cascadia: Cascadia Mono (Tech)
  - calibri: Calibri (Soft Rounded)
  - bahnschrift: Bahnschrift (Original)
- clockFontCustom: ""
  $name: Custom clock font name (optional)
  $description: Type any installed Windows font family name to override the preset above
- clockWeight: bold
  $name: Clock font weight
  $options:
  - bold: Bold (700 - Matches Date)
  - semibold: SemiBold (600)
  - regular: Regular (400)
  - light: Light (300)
- clockStretch: normal
  $name: Clock font width
  $options:
  - normal: Normal (Recommended)
  - semicondensed: Semi-Condensed
  - condensed: Condensed (Original)
- clockSizeScale: 100
  $name: Clock size scale (%)
  $description: Scale Music Scene compact clock size (60 to 140, default 100)
- smoothAnimations: true
  $name: Smoother dock & app-opening animations
  $description: Uses 1ms timer resolution, DWM MMCSS, ABOVE_NORMAL process priority, and native monitor refresh rate timing so dock and app-opening animations stay fluid
- scrollVolume: true
  $name: Scroll dock for volume
  $description: Scroll mouse wheel over Glass Dock to change system volume
- middleClickMute: true
  $name: Middle-click dock to mute
  $description: Middle-click over Glass Dock to toggle system mute
- fixElevatedAppStuck: true
  $name: Fix dock stuck / hover reveal on elevated apps
  $description: Keeps Glass Dock auto-hiding and re-revealing on bottom-edge hover over Administrator windows (Windhawk, Task Manager). Takes effect after restarting Glass Dock if it was already running
- blockAnalytics: true
  $name: Block Glass Dock analytics & telemetry
  $description: Blocks Glass Dock's Aptabase telemetry (us.aptabase.com) in memory at WinHttpConnect without writing any files to disk
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <mmsystem.h>
#include <winhttp.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <d3d11.h>
#include <dxgi.h>
#include <wincodec.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

// ============================================================================
// SETTINGS (Hot-path atomics + font/style struct for rare/per-frame reads)
// ============================================================================
struct FontSettings {
    std::wstring lyricsFont = L"Dubai";
    std::wstring clockFont = L"Segoe UI";
    DWRITE_FONT_WEIGHT clockWeight = DWRITE_FONT_WEIGHT_BOLD;
    DWRITE_FONT_STRETCH clockStretch = DWRITE_FONT_STRETCH_NORMAL;
};

static std::atomic<bool> g_optMusicSceneRevamp{true};
static std::atomic<bool> g_optFetchLyricsOnline{true};
static std::atomic<bool> g_optAutoHideDock{true};
static std::atomic<bool> g_optSmoothAnimations{true};
static std::atomic<bool> g_optScrollVolume{true};
static std::atomic<bool> g_optMiddleClickMute{true};
static std::atomic<bool> g_optFixElevatedAppStuck{true};
static std::atomic<bool> g_optBlockAnalytics{true};
static std::atomic<bool> g_optCustomClockFont{true};
static std::atomic<float> g_optLyricsFontSize{42.0f};
static std::atomic<int> g_optLyricsOffsetMs{0};
static std::atomic<float> g_optClockSizeScale{1.0f};

static std::mutex g_fontCfgMtx;
static FontSettings g_fontCfg;

static void LoadSettings() {
    g_optMusicSceneRevamp.store(Wh_GetIntSetting(L"musicSceneRevamp") != 0, std::memory_order_relaxed);
    g_optFetchLyricsOnline.store(Wh_GetIntSetting(L"fetchLyricsOnline") != 0, std::memory_order_relaxed);
    g_optAutoHideDock.store(Wh_GetIntSetting(L"autoHideDockInMusicScene") != 0, std::memory_order_relaxed);
    g_optSmoothAnimations.store(Wh_GetIntSetting(L"smoothAnimations") != 0, std::memory_order_relaxed);
    g_optScrollVolume.store(Wh_GetIntSetting(L"scrollVolume") != 0, std::memory_order_relaxed);
    g_optMiddleClickMute.store(Wh_GetIntSetting(L"middleClickMute") != 0, std::memory_order_relaxed);
    g_optFixElevatedAppStuck.store(Wh_GetIntSetting(L"fixElevatedAppStuck") != 0, std::memory_order_relaxed);
    g_optBlockAnalytics.store(Wh_GetIntSetting(L"blockAnalytics") != 0, std::memory_order_relaxed);
    g_optCustomClockFont.store(Wh_GetIntSetting(L"customClockFont") != 0, std::memory_order_relaxed);

    int lfs = Wh_GetIntSetting(L"lyricsFontSize");
    g_optLyricsFontSize.store((lfs >= 28 && lfs <= 60) ? (float)lfs : 42.0f, std::memory_order_relaxed);

    int loff = Wh_GetIntSetting(L"lyricsOffsetMs");
    g_optLyricsOffsetMs.store(std::clamp(loff, -2000, 2000), std::memory_order_relaxed);

    int scale = Wh_GetIntSetting(L"clockSizeScale");
    if (scale < 60 || scale > 140) scale = 100;
    g_optClockSizeScale.store(scale / 100.0f, std::memory_order_relaxed);

    FontSettings fs;
    auto customLyr = WindhawkUtils::StringSetting::make(L"lyricsFontCustom");
    if (customLyr[0] != L'\0') {
        fs.lyricsFont = customLyr.get();
    } else {
        auto lp = WindhawkUtils::StringSetting::make(L"lyricsFont");
        if (wcscmp(lp, L"segoe_display") == 0) fs.lyricsFont = L"Segoe UI Variable Display";
        else if (wcscmp(lp, L"segoe_ui") == 0) fs.lyricsFont = L"Segoe UI";
        else if (wcscmp(lp, L"calibri") == 0) fs.lyricsFont = L"Calibri";
        else if (wcscmp(lp, L"georgia") == 0) fs.lyricsFont = L"Georgia";
        else if (wcscmp(lp, L"tahoma") == 0) fs.lyricsFont = L"Tahoma";
        else fs.lyricsFont = L"Dubai";
    }

    auto customFont = WindhawkUtils::StringSetting::make(L"clockFontCustom");
    if (customFont[0] != L'\0') {
        fs.clockFont = customFont.get();
    } else {
        auto preset = WindhawkUtils::StringSetting::make(L"clockFont");
        if (wcscmp(preset, L"segoe_display") == 0) fs.clockFont = L"Segoe UI Variable Display";
        else if (wcscmp(preset, L"segoe_light") == 0) fs.clockFont = L"Segoe UI Light";
        else if (wcscmp(preset, L"dubai") == 0) fs.clockFont = L"Dubai";
        else if (wcscmp(preset, L"georgia") == 0) fs.clockFont = L"Georgia";
        else if (wcscmp(preset, L"trebuchet") == 0) fs.clockFont = L"Trebuchet MS";
        else if (wcscmp(preset, L"cascadia") == 0) fs.clockFont = L"Cascadia Mono";
        else if (wcscmp(preset, L"calibri") == 0) fs.clockFont = L"Calibri";
        else if (wcscmp(preset, L"bahnschrift") == 0) fs.clockFont = L"Bahnschrift";
        else fs.clockFont = L"Segoe UI";
    }

    auto wt = WindhawkUtils::StringSetting::make(L"clockWeight");
    if (wcscmp(wt, L"light") == 0) fs.clockWeight = DWRITE_FONT_WEIGHT_LIGHT;
    else if (wcscmp(wt, L"regular") == 0) fs.clockWeight = DWRITE_FONT_WEIGHT_NORMAL;
    else if (wcscmp(wt, L"semibold") == 0) fs.clockWeight = DWRITE_FONT_WEIGHT_SEMI_BOLD;
    else fs.clockWeight = DWRITE_FONT_WEIGHT_BOLD;

    auto st = WindhawkUtils::StringSetting::make(L"clockStretch");
    if (wcscmp(st, L"semicondensed") == 0) fs.clockStretch = DWRITE_FONT_STRETCH_SEMI_CONDENSED;
    else if (wcscmp(st, L"condensed") == 0) fs.clockStretch = DWRITE_FONT_STRETCH_CONDENSED;
    else fs.clockStretch = DWRITE_FONT_STRETCH_NORMAL;

    std::lock_guard<std::mutex> lk(g_fontCfgMtx);
    g_fontCfg = std::move(fs);
}

static FontSettings GetFontSettingsCopy() {
    std::lock_guard<std::mutex> lk(g_fontCfgMtx);
    return g_fontCfg;
}

static bool NeedsMouseHookThread() {
    return g_optScrollVolume.load(std::memory_order_relaxed) ||
           g_optMiddleClickMute.load(std::memory_order_relaxed) ||
           g_optAutoHideDock.load(std::memory_order_relaxed) ||
           g_optFixElevatedAppStuck.load(std::memory_order_relaxed) ||
           g_optMusicSceneRevamp.load(std::memory_order_relaxed) ||
           g_optCustomClockFont.load(std::memory_order_relaxed);
}

// ============================================================================
// UNICODE / ARABIC / UTF-8 / URL / JSON HELPERS
// ============================================================================
static bool IsArabicCodePoint(wchar_t c) {
    return (c >= 0x0600 && c <= 0x06FF) ||
           (c >= 0x0750 && c <= 0x077F) ||
           (c >= 0x08A0 && c <= 0x08FF) ||
           (c >= 0xFB50 && c <= 0xFDFF) ||
           (c >= 0xFE70 && c <= 0xFEFF);
}

static bool ContainsArabic(const std::wstring& s) {
    for (wchar_t c : s) {
        if (IsArabicCodePoint(c)) return true;
    }
    return false;
}

static D2D1_POINT_2F TransformPt(const D2D1_MATRIX_3X2_F& m, D2D1_POINT_2F p) {
    return D2D1::Point2F(p.x * m._11 + p.y * m._21 + m._31, p.x * m._12 + p.y * m._22 + m._32);
}

static std::string WideToUtf8(const std::wstring& ws) {
    if (ws.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, ws.data(), (int)ws.size(), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, ws.data(), (int)ws.size(), s.data(), n, nullptr, nullptr);
    return s;
}

static std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    if (n <= 0) return {};
    std::wstring ws(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), ws.data(), n);
    return ws;
}

static std::wstring UrlEncodeWide(const std::wstring& ws) {
    std::string u8 = WideToUtf8(ws);
    std::wstring out;
    const wchar_t hex[] = L"0123456789ABCDEF";
    for (unsigned char c : u8) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back((wchar_t)c);
        } else {
            out.push_back(L'%');
            out.push_back(hex[c >> 4]);
            out.push_back(hex[c & 15]);
        }
    }
    return out;
}

static std::wstring TrimW(const std::wstring& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == L' ' || s[a] == L'\t' || s[a] == L'\r' || s[a] == L'\n')) a++;
    while (b > a && (s[b - 1] == L' ' || s[b - 1] == L'\t' || s[b - 1] == L'\r' || s[b - 1] == L'\n')) b--;
    return s.substr(a, b - a);
}

static std::string DecodeJsonStringAt(const std::string& json, size_t openQuotePos, size_t* outEndPos) {
    std::string out;
    size_t i = openQuotePos + 1;
    while (i < json.size()) {
        char c = json[i++];
        if (c == '"') {
            if (outEndPos) *outEndPos = i;
            return out;
        }
        if (c == '\\' && i < json.size()) {
            char e = json[i++];
            if (e == '"' || e == '\\' || e == '/') out.push_back(e);
            else if (e == 'n') out.push_back('\n');
            else if (e == 'r') out.push_back('\r');
            else if (e == 't') out.push_back('\t');
            else if (e == 'u' && i + 4 <= json.size()) {
                uint32_t cp = 0;
                for (int k = 0; k < 4; k++) {
                    char h = json[i + k];
                    cp <<= 4;
                    if (h >= '0' && h <= '9') cp |= (uint32_t)(h - '0');
                    else if (h >= 'a' && h <= 'f') cp |= (uint32_t)(h - 'a' + 10);
                    else if (h >= 'A' && h <= 'F') cp |= (uint32_t)(h - 'A' + 10);
                }
                i += 4;
                if (cp >= 0xD800 && cp <= 0xDBFF && i + 6 <= json.size() && json[i] == '\\' && json[i + 1] == 'u') {
                    uint32_t lo = 0;
                    for (int k = 0; k < 4; k++) {
                        char h = json[i + 2 + k];
                        lo <<= 4;
                        if (h >= '0' && h <= '9') lo |= (uint32_t)(h - '0');
                        else if (h >= 'a' && h <= 'f') lo |= (uint32_t)(h - 'a' + 10);
                        else if (h >= 'A' && h <= 'F') lo |= (uint32_t)(h - 'A' + 10);
                    }
                    if (lo >= 0xDC00 && lo <= 0xDFFF) {
                        cp = 0x10000 + (((cp - 0xD800) << 10) | (lo - 0xDC00));
                        i += 6;
                    }
                }
                if (cp < 0x80) out.push_back((char)cp);
                else if (cp < 0x800) {
                    out.push_back((char)(0xC0 | (cp >> 6)));
                    out.push_back((char)(0x80 | (cp & 0x3F)));
                } else if (cp < 0x10000) {
                    out.push_back((char)(0xE0 | (cp >> 12)));
                    out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
                    out.push_back((char)(0x80 | (cp & 0x3F)));
                } else {
                    out.push_back((char)(0xF0 | (cp >> 18)));
                    out.push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
                    out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
                    out.push_back((char)(0x80 | (cp & 0x3F)));
                }
            }
        } else {
            out.push_back(c);
        }
    }
    if (outEndPos) *outEndPos = i;
    return out;
}

static bool ExtractJsonStringField(const std::string& json, size_t startPos, size_t endPos, const char* key, std::string* outVal, size_t* outNext = nullptr) {
    std::string pat = std::string("\"") + key + "\"";
    size_t p = json.find(pat, startPos);
    if (p == std::string::npos || p >= endPos) return false;
    p = json.find(':', p + pat.size());
    if (p == std::string::npos || p >= endPos) return false;
    p++;
    while (p < endPos && (json[p] == ' ' || json[p] == '\t' || json[p] == '\r' || json[p] == '\n')) p++;
    if (p >= endPos || json[p] != '"') return false;
    size_t next = p;
    *outVal = DecodeJsonStringAt(json, p, &next);
    if (outNext) *outNext = next;
    return true;
}

static bool ExtractJsonIntField(const std::string& json, size_t startPos, size_t endPos, const char* key, int64_t* outVal) {
    std::string pat = std::string("\"") + key + "\"";
    size_t p = json.find(pat, startPos);
    if (p == std::string::npos || p >= endPos) return false;
    p = json.find(':', p + pat.size());
    if (p == std::string::npos || p >= endPos) return false;
    p++;
    while (p < endPos && (json[p] == ' ' || json[p] == '\t' || json[p] == '\r' || json[p] == '\n')) p++;
    if (p >= endPos) return false;
    char* endPtr = nullptr;
    double v = strtod(json.c_str() + p, &endPtr);
    if (endPtr == json.c_str() + p) return false;
    *outVal = (int64_t)std::llround(v);
    return true;
}

// ============================================================================
// PRIVACY: PURE IN-MEMORY TELEMETRY BLOCKER (WinHttpConnect)
// ============================================================================
using FnWinHttpConnect = HINTERNET(WINAPI*)(HINTERNET, LPCWSTR, INTERNET_PORT, DWORD);
static FnWinHttpConnect g_origWinHttpConnect = nullptr;

static bool HostMatchesDomain(const std::wstring& host, const wchar_t* domain) {
    size_t hlen = host.size();
    size_t dlen = wcslen(domain);
    if (hlen == dlen) return host == domain;
    if (hlen > dlen && host[hlen - dlen - 1] == L'.') {
        return host.compare(hlen - dlen, dlen, domain) == 0;
    }
    return false;
}

static bool IsBlockedTelemetryHost(LPCWSTR serverName) {
    if (!serverName || !serverName[0]) return false;
    std::wstring h;
    for (const wchar_t* p = serverName; *p; ++p) h.push_back((wchar_t)towlower(*p));
    while (!h.empty() && h.back() == L'.') h.pop_back();
    static const wchar_t* kBlockedDomains[] = {
        L"aptabase.com",
        L"sentry.io",
        L"posthog.com",
        L"plausible.io",
        L"mixpanel.com",
        L"amplitude.com",
        L"google-analytics.com",
        L"analytics.google.com"
    };
    for (const wchar_t* d : kBlockedDomains) {
        if (HostMatchesDomain(h, d)) return true;
    }
    return false;
}

static HINTERNET WINAPI Hook_WinHttpConnect(HINTERNET hSession, LPCWSTR pswzServerName, INTERNET_PORT nServerPort, DWORD dwReserved) {
    if (g_optBlockAnalytics.load(std::memory_order_relaxed) && IsBlockedTelemetryHost(pswzServerName)) {
        Wh_Log(L"Blocked telemetry connection to '%ls'", pswzServerName);
        SetLastError(ERROR_WINHTTP_CANNOT_CONNECT);
        return nullptr;
    }
    return g_origWinHttpConnect(hSession, pswzServerName, nServerPort, dwReserved);
}

// ============================================================================
// REWORKED MULTI-SOURCE SYNCED LYRICS ENGINE + PURE-COM WINDOWS SMTC SYNC
// ============================================================================
struct LyricLine {
    int64_t timeMs = 0;
    int64_t durationMs = 3500;
    std::wstring text;
    bool isRtl = false;
};

struct LiveLyricsState {
    std::wstring trackKey;
    std::wstring title;
    std::wstring artist;
    std::wstring sourceLabel;
    int64_t durationMs = 0;
    int64_t basePosMs = 0;
    int64_t lastUpdateFileTime = 0;
    bool isPlaying = false;
    bool loading = false;
    bool isSynced = false;
    std::vector<LyricLine> lines;
};

struct LyricsFetchJob {
    std::wstring trackKey;
    std::wstring title;
    std::wstring artist;
    int64_t durationMs = 0;
    bool hasJob = false;
};

static std::mutex g_lyrMtx;
static LiveLyricsState g_lyr;
static std::mutex g_fetchJobMtx;
static LyricsFetchJob g_pendingFetchJob;

static HANDLE g_smtcThread = nullptr;
static HANDLE g_lyricsFetchThread = nullptr;
static HANDLE g_smtcStopEvent = nullptr;
static HANDLE g_smtcWakeEvent = nullptr;
static HANDLE g_lyricsFetchWakeEvent = nullptr;
static std::atomic<bool> g_smtcStop{false};

// Abortable WinHTTP state so Wh_ModUninit cancels in-flight requests immediately
static std::mutex g_httpMtx;
static HINTERNET g_activeHttpReq = nullptr;
static HINTERNET g_activeHttpConn = nullptr;
static HINTERNET g_activeHttpSess = nullptr;

static void AbortPendingHttpRequest() {
    std::lock_guard<std::mutex> lk(g_httpMtx);
    if (g_activeHttpReq) { WinHttpCloseHandle(g_activeHttpReq); g_activeHttpReq = nullptr; }
    if (g_activeHttpConn) { WinHttpCloseHandle(g_activeHttpConn); g_activeHttpConn = nullptr; }
    if (g_activeHttpSess) { WinHttpCloseHandle(g_activeHttpSess); g_activeHttpSess = nullptr; }
}

// Smooth 60fps animation state for the right-side Apple Music lyrics renderer
struct LyricsAnimState {
    std::wstring trackKey;
    float smoothLineIdx = 0.0f;
    ULONGLONG lastFrameTick = 0;
    std::vector<float> lineScale;
    std::vector<float> lineAlpha;
};
static LyricsAnimState g_lyrAnim;

static int64_t NowWindowsFileTime() {
    FILETIME ft{};
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER u{};
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    return (int64_t)u.QuadPart;
}

static int64_t ComputeInterpolatedPositionMs(const LiveLyricsState& st, int offsetMs) {
    int64_t pos = st.basePosMs;
    if (st.isPlaying && st.lastUpdateFileTime > 0) {
        int64_t delta100ns = NowWindowsFileTime() - st.lastUpdateFileTime;
        if (delta100ns > 0 && delta100ns < 6000000000LL) {
            pos += delta100ns / 10000LL;
        }
    }
    pos += offsetMs;
    if (pos < 0) pos = 0;
    return pos;
}

static bool IsMusicSceneOpenWithoutVideo(); // forward decl

static std::string WinHttpGetString(const wchar_t* host, const wchar_t* pathAndQuery, bool useHttps = true) {
    std::string result;
    if (g_smtcStop.load(std::memory_order_relaxed) || !IsMusicSceneOpenWithoutVideo()) return result;

    HINTERNET hSess = WinHttpOpen(L"GlassDockEnhancements/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSess) return result;
    WinHttpSetTimeouts(hSess, 2000, 2500, 2500, 3000);

    {
        std::lock_guard<std::mutex> lk(g_httpMtx);
        if (g_smtcStop.load(std::memory_order_relaxed) || !IsMusicSceneOpenWithoutVideo()) {
            WinHttpCloseHandle(hSess);
            return result;
        }
        g_activeHttpSess = hSess;
    }

    HINTERNET hConn = (g_origWinHttpConnect ? g_origWinHttpConnect : WinHttpConnect)(
        hSess, host, useHttps ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT, 0);
    if (hConn) {
        bool aborted = false;
        {
            std::lock_guard<std::mutex> lk(g_httpMtx);
            if (g_smtcStop.load(std::memory_order_relaxed) || !IsMusicSceneOpenWithoutVideo()) {
                WinHttpCloseHandle(hConn);
                hConn = nullptr;
                aborted = true;
            } else {
                g_activeHttpConn = hConn;
            }
        }
        if (!aborted && hConn) {
            HINTERNET hReq = WinHttpOpenRequest(hConn, L"GET", pathAndQuery, nullptr, WINHTTP_NO_REFERER,
                WINHTTP_DEFAULT_ACCEPT_TYPES, useHttps ? WINHTTP_FLAG_SECURE : 0);
            if (hReq) {
                {
                    std::lock_guard<std::mutex> lk(g_httpMtx);
                    if (g_smtcStop.load(std::memory_order_relaxed) || !IsMusicSceneOpenWithoutVideo()) {
                        WinHttpCloseHandle(hReq);
                        hReq = nullptr;
                        aborted = true;
                    } else {
                        g_activeHttpReq = hReq;
                    }
                }
                if (!aborted && hReq &&
                    WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
                    WinHttpReceiveResponse(hReq, nullptr)) {
                    DWORD statusCode = 0, sz = sizeof(statusCode);
                    WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                        WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &sz, WINHTTP_NO_HEADER_INDEX);
                    if (statusCode == 200) {
                        DWORD avail = 0;
                        while (!g_smtcStop.load(std::memory_order_relaxed) &&
                               IsMusicSceneOpenWithoutVideo() &&
                               WinHttpQueryDataAvailable(hReq, &avail) && avail > 0 && result.size() < 512 * 1024) {
                            size_t cur = result.size();
                            result.resize(cur + avail);
                            DWORD read = 0;
                            if (WinHttpReadData(hReq, result.data() + cur, avail, &read)) {
                                result.resize(cur + read);
                            } else {
                                result.resize(cur);
                                break;
                            }
                        }
                    }
                }
                std::lock_guard<std::mutex> lk(g_httpMtx);
                if (g_activeHttpReq) { WinHttpCloseHandle(g_activeHttpReq); g_activeHttpReq = nullptr; }
            }
            std::lock_guard<std::mutex> lk(g_httpMtx);
            if (g_activeHttpConn) { WinHttpCloseHandle(g_activeHttpConn); g_activeHttpConn = nullptr; }
        }
    }
    {
        std::lock_guard<std::mutex> lk(g_httpMtx);
        if (g_activeHttpSess) { WinHttpCloseHandle(g_activeHttpSess); g_activeHttpSess = nullptr; }
    }
    return result;
}

static std::vector<LyricLine> ParseLrcText(const std::wstring& lrc) {
    std::vector<LyricLine> out;
    size_t pos = 0;
    while (pos < lrc.size()) {
        size_t nl = lrc.find(L'\n', pos);
        if (nl == std::wstring::npos) nl = lrc.size();
        std::wstring line = TrimW(lrc.substr(pos, nl - pos));
        pos = nl + 1;
        if (line.empty()) continue;

        std::vector<int64_t> stamps;
        size_t p = 0;
        while (p < line.size() && line[p] == L'[') {
            size_t cl = line.find(L']', p);
            if (cl == std::wstring::npos) break;
            std::wstring tag = line.substr(p + 1, cl - p - 1);
            int mm = 0, ss = 0, frac = 0;
            size_t colon = tag.find(L':');
            if (colon != std::wstring::npos && colon >= 1 && iswdigit(tag[0])) {
                mm = _wtoi(tag.substr(0, colon).c_str());
                std::wstring rest = tag.substr(colon + 1);
                size_t dot = rest.find_first_of(L".:");
                if (dot != std::wstring::npos) {
                    ss = _wtoi(rest.substr(0, dot).c_str());
                    std::wstring fstr = rest.substr(dot + 1);
                    if (fstr.size() == 1) frac = _wtoi(fstr.c_str()) * 100;
                    else if (fstr.size() == 2) frac = _wtoi(fstr.c_str()) * 10;
                    else frac = _wtoi(fstr.substr(0, 3).c_str());
                } else {
                    ss = _wtoi(rest.c_str());
                }
                stamps.push_back((int64_t)mm * 60000LL + (int64_t)ss * 1000LL + frac);
            }
            p = cl + 1;
        }
        std::wstring text = TrimW(line.substr(p));
        if (!stamps.empty() && !text.empty()) {
            for (int64_t ts : stamps) {
                out.push_back(LyricLine{ ts, 3500, text, ContainsArabic(text) });
            }
        }
    }
    std::sort(out.begin(), out.end(), [](const LyricLine& a, const LyricLine& b) { return a.timeMs < b.timeMs; });
    for (size_t i = 0; i + 1 < out.size(); i++) {
        int64_t d = out[i + 1].timeMs - out[i].timeMs;
        out[i].durationMs = std::clamp(d, 800LL, 12000LL);
    }
    return out;
}

static std::vector<LyricLine> ParseLyricsPlusJson(const std::string& json, std::wstring* outSource) {
    std::vector<LyricLine> out;
    std::string src;
    if (ExtractJsonStringField(json, 0, std::min<size_t>(json.size(), 600), "source", &src) && !src.empty()) {
        *outSource = Utf8ToWide(src);
    } else {
        *outSource = L"LyricsPlus";
    }

    size_t arrPos = json.find("\"lyrics\"");
    if (arrPos == std::string::npos) return out;
    arrPos = json.find('[', arrPos);
    if (arrPos == std::string::npos) return out;

    size_t i = arrPos + 1;
    while (i < json.size()) {
        while (i < json.size() && (json[i] == ' ' || json[i] == '\t' || json[i] == '\r' || json[i] == '\n' || json[i] == ',')) i++;
        if (i >= json.size() || json[i] == ']') break;
        if (json[i] != '{') { i++; continue; }

        int depth = 0;
        bool inStr = false;
        size_t objStart = i;
        while (i < json.size()) {
            char c = json[i++];
            if (inStr) {
                if (c == '\\' && i < json.size()) i++;
                else if (c == '"') inStr = false;
            } else {
                if (c == '"') inStr = true;
                else if (c == '{') depth++;
                else if (c == '}') { depth--; if (depth == 0) break; }
            }
        }
        size_t objEnd = i;

        int64_t timeMs = -1, durMs = 3500;
        std::string txtU8;
        size_t sylPos = json.find("\"syllabus\"", objStart);
        size_t searchEnd = (sylPos != std::string::npos && sylPos < objEnd) ? sylPos : objEnd;
        bool hasTime = ExtractJsonIntField(json, objStart, searchEnd, "time", &timeMs);
        ExtractJsonIntField(json, objStart, searchEnd, "duration", &durMs);
        bool hasText = ExtractJsonStringField(json, objStart, searchEnd, "text", &txtU8);
        if (!hasText && searchEnd < objEnd) {
            size_t tail = json.rfind("\"text\"", objEnd);
            if (tail != std::string::npos && tail > sylPos) {
                hasText = ExtractJsonStringField(json, tail, objEnd, "text", &txtU8);
            }
        }
        if (hasTime && hasText) {
            std::wstring wt = TrimW(Utf8ToWide(txtU8));
            if (!wt.empty()) {
                out.push_back(LyricLine{ timeMs, std::clamp(durMs, 800LL, 15000LL), wt, ContainsArabic(wt) });
            }
        }
    }
    std::sort(out.begin(), out.end(), [](const LyricLine& a, const LyricLine& b) { return a.timeMs < b.timeMs; });
    return out;
}

static uint64_t Fnv1aHashW(const std::wstring& s) {
    uint64_t h = 14695981039346656037ULL;
    for (wchar_t c : s) {
        h ^= (uint64_t)towlower(c);
        h *= 1099511628211ULL;
    }
    return h;
}

static std::wstring GetLyricsCacheDir() {
    WCHAR dir[MAX_PATH]{};
    size_t len = Wh_GetModStoragePath(dir, ARRAYSIZE(dir));
    if (len == 0 || len >= ARRAYSIZE(dir)) return {};
    CreateDirectoryW(dir, nullptr);
    std::wstring path = std::wstring(dir) + L"\\lyrics-cache";
    CreateDirectoryW(path.c_str(), nullptr);
    return path;
}

static std::wstring GetLyricsCacheFilePath(const std::wstring& trackKey) {
    std::wstring dir = GetLyricsCacheDir();
    if (dir.empty()) return {};
    wchar_t hex[32]{};
    swprintf_s(hex, L"\\%016llx.txt", (unsigned long long)Fnv1aHashW(trackKey));
    return dir + hex;
}

static void PruneLyricsCacheIfNeeded(const std::wstring& dir) {
    if (dir.empty()) return;
    struct CacheEntry {
        std::wstring name;
        ULONGLONG writeTime;
    };
    std::vector<CacheEntry> entries;
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW((dir + L"\\*.txt").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            ULARGE_INTEGER u{};
            u.LowPart = fd.ftLastWriteTime.dwLowDateTime;
            u.HighPart = fd.ftLastWriteTime.dwHighDateTime;
            entries.push_back(CacheEntry{ fd.cFileName, u.QuadPart });
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);

    constexpr size_t kMaxCacheFiles = 500;
    if (entries.size() <= kMaxCacheFiles) return;
    std::sort(entries.begin(), entries.end(), [](const CacheEntry& a, const CacheEntry& b) {
        return a.writeTime < b.writeTime;
    });
    size_t toDelete = entries.size() - kMaxCacheFiles;
    for (size_t i = 0; i < toDelete; i++) {
        DeleteFileW((dir + L"\\" + entries[i].name).c_str());
    }
}

static bool LoadLyricsFromDiskCache(const std::wstring& trackKey, std::vector<LyricLine>* outLines, bool* outSynced, std::wstring* outSource) {
    std::wstring path = GetLyricsCacheFilePath(trackKey);
    if (path.empty()) return false;
    FILE* f = nullptr;
    if (_wfopen_s(&f, path.c_str(), L"rb") != 0 || !f) return false;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz <= 0 || sz > 512 * 1024) { fclose(f); return false; }
    std::string data(sz, '\0');
    fread(data.data(), 1, sz, f);
    fclose(f);

    std::wstring ws = Utf8ToWide(data);
    size_t pos = 0;
    size_t nl = ws.find(L'\n');
    if (nl == std::wstring::npos) return false;
    std::wstring hdr = TrimW(ws.substr(0, nl));
    size_t tab = hdr.find(L'\t');
    *outSynced = (hdr.rfind(L"SYNCED", 0) == 0);
    *outSource = (tab != std::wstring::npos) ? (hdr.substr(tab + 1) + L" (Cached)") : L"Cached";
    pos = nl + 1;

    outLines->clear();
    while (pos < ws.size()) {
        size_t e = ws.find(L'\n', pos);
        if (e == std::wstring::npos) e = ws.size();
        std::wstring ln = TrimW(ws.substr(pos, e - pos));
        pos = e + 1;
        size_t t1 = ln.find(L'\t');
        if (t1 == std::wstring::npos) continue;
        size_t t2 = ln.find(L'\t', t1 + 1);
        if (t2 == std::wstring::npos) continue;
        int64_t ts = _wtoi64(ln.substr(0, t1).c_str());
        int64_t dur = _wtoi64(ln.substr(t1 + 1, t2 - t1 - 1).c_str());
        std::wstring txt = ln.substr(t2 + 1);
        if (!txt.empty()) {
            outLines->push_back(LyricLine{ ts, dur, txt, ContainsArabic(txt) });
        }
    }
    return !outLines->empty();
}

static void SaveLyricsToDiskCache(const std::wstring& trackKey, const std::vector<LyricLine>& lines, bool synced, const std::wstring& source) {
    if (lines.empty()) return;
    std::wstring dir = GetLyricsCacheDir();
    if (dir.empty()) return;
    std::wstring path = GetLyricsCacheFilePath(trackKey);
    if (path.empty()) return;
    std::wstring out = (synced ? L"SYNCED\t" : L"PLAIN\t") + source + L"\n";
    for (const auto& ln : lines) {
        wchar_t buf[64]{};
        swprintf_s(buf, L"%lld\t%lld\t", (long long)ln.timeMs, (long long)ln.durationMs);
        out += buf;
        out += ln.text;
        out += L"\n";
    }
    std::string u8 = WideToUtf8(out);
    FILE* f = nullptr;
    if (_wfopen_s(&f, path.c_str(), L"wb") == 0 && f) {
        fwrite(u8.data(), 1, u8.size(), f);
        fclose(f);
        PruneLyricsCacheIfNeeded(dir);
    }
}

static bool ShouldContinueLyricsFetch(const std::wstring& trackKey) {
    if (g_smtcStop.load(std::memory_order_relaxed)) return false;
    if (!g_optFetchLyricsOnline.load(std::memory_order_relaxed)) return false;
    if (!IsMusicSceneOpenWithoutVideo()) return false;
    std::lock_guard<std::mutex> lk(g_lyrMtx);
    return g_lyr.trackKey == trackKey;
}

static std::atomic<bool> g_lyricsFetchAbortedByClose{false};

static void FetchBestLyricsForTrack(const std::wstring& trackKey, const std::wstring& title, const std::wstring& artist, int64_t durationMs) {
    std::vector<LyricLine> lines;
    bool synced = false;
    std::wstring source;

    // 0. Local disk cache (0 KB network, <1ms)
    if (LoadLyricsFromDiskCache(trackKey, &lines, &synced, &source)) {
        std::lock_guard<std::mutex> lk(g_lyrMtx);
        if (g_lyr.trackKey == trackKey) {
            g_lyr.lines = std::move(lines);
            g_lyr.isSynced = synced;
            g_lyr.sourceLabel = source;
            g_lyr.loading = false;
        }
        return;
    }

    if (!ShouldContinueLyricsFetch(trackKey)) {
        if (!IsMusicSceneOpenWithoutVideo()) g_lyricsFetchAbortedByClose.store(true, std::memory_order_relaxed);
        std::lock_guard<std::mutex> lk(g_lyrMtx);
        if (g_lyr.trackKey == trackKey) g_lyr.loading = false;
        return;
    }

    int64_t durSec = durationMs / 1000;
    std::wstring encT = UrlEncodeWide(title);
    std::wstring encA = UrlEncodeWide(artist);

    // 1. Primary: LyricsPlus v2
    if (ShouldContinueLyricsFetch(trackKey)) {
        std::wstring q = L"/v2/lyrics/get?title=" + encT + L"&artist=" + encA;
        if (durSec > 10) q += L"&duration=" + std::to_wstring(durSec);
        std::string resp = WinHttpGetString(L"lyricsplus.binimum.org", q.c_str(), true);
        if (!resp.empty()) {
            lines = ParseLyricsPlusJson(resp, &source);
            if (!lines.empty()) synced = true;
        }
    }

    // 2. Fallback: LRCLIB (/api/get exact -> /api/search fuzzy with duration preference)
    if (lines.empty() && ShouldContinueLyricsFetch(trackKey)) {
        std::wstring q = L"/api/get?track_name=" + encT + L"&artist_name=" + encA;
        if (durSec > 10) q += L"&duration=" + std::to_wstring(durSec);
        std::string resp = WinHttpGetString(L"lrclib.net", q.c_str(), true);
        if (!resp.empty()) {
            std::string syncU8, plainU8;
            if (ExtractJsonStringField(resp, 0, resp.size(), "syncedLyrics", &syncU8) && !syncU8.empty()) {
                lines = ParseLrcText(Utf8ToWide(syncU8));
                if (!lines.empty()) { synced = true; source = L"LRCLIB"; }
            } else if (ExtractJsonStringField(resp, 0, resp.size(), "plainLyrics", &plainU8) && !plainU8.empty()) {
                std::wstring pl = Utf8ToWide(plainU8);
                size_t p = 0; int64_t idx = 0;
                while (p < pl.size()) {
                    size_t nl = pl.find(L'\n', p);
                    if (nl == std::wstring::npos) nl = pl.size();
                    std::wstring ln = TrimW(pl.substr(p, nl - p));
                    p = nl + 1;
                    if (!ln.empty()) lines.push_back(LyricLine{ idx++ * 4000, 4000, ln, ContainsArabic(ln) });
                }
                if (!lines.empty()) { synced = false; source = L"LRCLIB (Unsynced)"; }
            }
        }
    }
    if (lines.empty() && ShouldContinueLyricsFetch(trackKey)) {
        std::wstring q = L"/api/search?q=" + UrlEncodeWide(artist + L" " + title);
        std::string resp = WinHttpGetString(L"lrclib.net", q.c_str(), true);
        if (!resp.empty() && resp[0] == '[') {
            size_t i = 1;
            int64_t bestDiff = 999999;
            std::vector<LyricLine> bestLines;
            while (i < resp.size()) {
                size_t os = resp.find('{', i);
                if (os == std::string::npos) break;
                int depth = 0; bool inStr = false; size_t j = os;
                while (j < resp.size()) {
                    char c = resp[j++];
                    if (inStr) { if (c == '\\' && j < resp.size()) j++; else if (c == '"') inStr = false; }
                    else { if (c == '"') inStr = true; else if (c == '{') depth++; else if (c == '}') { depth--; if (depth == 0) break; } }
                }
                i = j;
                std::string syncU8;
                if (ExtractJsonStringField(resp, os, j, "syncedLyrics", &syncU8) && !syncU8.empty()) {
                    int64_t d = durSec;
                    ExtractJsonIntField(resp, os, j, "duration", &d);
                    int64_t diff = std::llabs(d - durSec);
                    if (diff < bestDiff) {
                        auto parsed = ParseLrcText(Utf8ToWide(syncU8));
                        if (!parsed.empty()) {
                            bestDiff = diff;
                            bestLines = std::move(parsed);
                        }
                    }
                }
            }
            if (!bestLines.empty()) {
                lines = std::move(bestLines);
                synced = true;
                source = L"LRCLIB";
            }
        }
    }

    // 3. Fallback: NetEase Cloud Music synced LRC
    if (lines.empty() && ShouldContinueLyricsFetch(trackKey)) {
        std::wstring q = L"/api/search/get?type=1&limit=3&s=" + UrlEncodeWide(artist + L" " + title);
        std::string resp = WinHttpGetString(L"music.163.com", q.c_str(), true);
        int64_t songId = 0;
        size_t songsPos = resp.find("\"songs\"");
        if (songsPos != std::string::npos && ExtractJsonIntField(resp, songsPos, resp.size(), "id", &songId) && songId > 0 &&
            ShouldContinueLyricsFetch(trackKey)) {
            std::wstring lq = L"/api/song/lyric?id=" + std::to_wstring(songId) + L"&lv=1";
            std::string lresp = WinHttpGetString(L"music.163.com", lq.c_str(), true);
            size_t lrcPos = lresp.find("\"lrc\"");
            std::string lrcU8;
            if (lrcPos != std::string::npos && ExtractJsonStringField(lresp, lrcPos, lresp.size(), "lyric", &lrcU8) && !lrcU8.empty()) {
                lines = ParseLrcText(Utf8ToWide(lrcU8));
                if (!lines.empty()) { synced = true; source = L"NetEase"; }
            }
        }
    }

    if (g_smtcStop.load(std::memory_order_relaxed)) return;

    if (lines.empty() && !IsMusicSceneOpenWithoutVideo()) {
        // Scene closed mid-lookup; mark so reopening the Music Scene retries this track
        g_lyricsFetchAbortedByClose.store(true, std::memory_order_relaxed);
    }

    if (!lines.empty()) {
        SaveLyricsToDiskCache(trackKey, lines, synced, source);
        Wh_Log(L"Loaded %zu lyrics lines (%ls) for '%ls - %ls' from %ls",
            lines.size(), synced ? L"synced" : L"plain", artist.c_str(), title.c_str(), source.c_str());
    } else {
        Wh_Log(L"No lyrics found for '%ls - %ls'", artist.c_str(), title.c_str());
    }

    std::lock_guard<std::mutex> lk(g_lyrMtx);
    if (g_lyr.trackKey == trackKey) {
        g_lyr.lines = std::move(lines);
        g_lyr.isSynced = synced;
        g_lyr.sourceLabel = source;
        g_lyr.loading = false;
    }
}

static DWORD WINAPI LyricsFetchWorkerThread(LPVOID) {
    HANDLE handles[2] = { g_smtcStopEvent, g_lyricsFetchWakeEvent };
    while (!g_smtcStop.load(std::memory_order_relaxed)) {
        DWORD wr = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
        if (wr == WAIT_OBJECT_0 || g_smtcStop.load(std::memory_order_relaxed)) break;

        LyricsFetchJob job;
        {
            std::lock_guard<std::mutex> lk(g_fetchJobMtx);
            if (!g_pendingFetchJob.hasJob) continue;
            job = std::move(g_pendingFetchJob);
            g_pendingFetchJob.hasJob = false;
        }
        if (!job.trackKey.empty()) {
            FetchBestLyricsForTrack(job.trackKey, job.title, job.artist, job.durationMs);
        }
    }
    return 0;
}

static void EnqueueLyricsFetchJob(const std::wstring& trackKey, const std::wstring& title, const std::wstring& artist, int64_t durationMs) {
    {
        std::lock_guard<std::mutex> lk(g_fetchJobMtx);
        g_pendingFetchJob.trackKey = trackKey;
        g_pendingFetchJob.title = title;
        g_pendingFetchJob.artist = artist;
        g_pendingFetchJob.durationMs = durationMs;
        g_pendingFetchJob.hasJob = true;
    }
    if (g_lyricsFetchWakeEvent) SetEvent(g_lyricsFetchWakeEvent);
}

// Pure-COM ABI Windows SMTC polling thread (polls ONLY while Music Scene is open!)
struct HSTRING_RAW { int unused; };
typedef HSTRING_RAW* HSTRING_PTR;
struct RawComObj { void** vtbl; };

static const GUID IID_IAsyncInfo_Raw = {0x00000036,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};
static const GUID IID_SMTCStatics_Raw = {0x2050c4ee,0x11a0,0x57de,{0xae,0xd7,0xc9,0x7c,0x70,0x33,0x82,0x45}};
static const GUID IID_IStream_Raw = {0x0000000c,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};

static void SetLatestCoverFromSmtcPixels(const uint8_t* bgra, uint32_t w, uint32_t h);
static bool IsMusicSceneOpenWithoutVideo();

static bool WaitWinRtAsyncOp(RawComObj* op, int maxMs = 1500) {
    if (!op) return false;
    using FnQI = HRESULT(STDMETHODCALLTYPE*)(void*, REFIID, void**);
    using FnGetStatus = HRESULT(STDMETHODCALLTYPE*)(void*, int*);
    using FnRel = ULONG(STDMETHODCALLTYPE*)(void*);
    RawComObj* ai = nullptr;
    if (FAILED(((FnQI)op->vtbl[0])(op, IID_IAsyncInfo_Raw, (void**)&ai)) || !ai) return false;
    int status = 0;
    for (int i = 0; i < maxMs / 10; i++) {
        if (g_smtcStop.load(std::memory_order_relaxed)) break;
        status = 0;
        ((FnGetStatus)ai->vtbl[7])(ai, &status);
        if (status != 0) break;
        if (g_smtcStopEvent) {
            if (WaitForSingleObject(g_smtcStopEvent, 10) == WAIT_OBJECT_0) break;
        } else {
            Sleep(10);
        }
    }
    ((FnRel)ai->vtbl[2])(ai);
    return status == 1 && !g_smtcStop.load(std::memory_order_relaxed);
}

static bool LoadSmtcThumbnailCover(RawComObj* mp) {
    if (!mp || g_smtcStop.load(std::memory_order_relaxed)) return false;
    static HMODULE hShcore = LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    using FnCreateStream = HRESULT(WINAPI*)(IUnknown*, REFIID, void**);
    static auto pCreateStream = hShcore ? (FnCreateStream)GetProcAddress(hShcore, "CreateStreamOverRandomAccessStream") : nullptr;
    if (!pCreateStream) return false;

    using FnReq = HRESULT(STDMETHODCALLTYPE*)(void*, void**);
    using FnRel = ULONG(STDMETHODCALLTYPE*)(void*);
    RawComObj* thumb = nullptr;
    if (FAILED(((FnReq)mp->vtbl[15])(mp, (void**)&thumb)) || !thumb) return false;

    bool ok = false;
    RawComObj* opStream = nullptr;
    if (SUCCEEDED(((FnReq)thumb->vtbl[6])(thumb, (void**)&opStream)) && opStream) {
        if (WaitWinRtAsyncOp(opStream, 1500)) {
            RawComObj* ras = nullptr;
            if (SUCCEEDED(((FnReq)opStream->vtbl[8])(opStream, (void**)&ras)) && ras) {
                IStream* istm = nullptr;
                if (SUCCEEDED(pCreateStream((IUnknown*)ras, IID_IStream_Raw, (void**)&istm)) && istm) {
                    IWICImagingFactory* wf = nullptr;
                    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wf))) && wf) {
                        IWICBitmapDecoder* dec = nullptr;
                        if (SUCCEEDED(wf->CreateDecoderFromStream(istm, nullptr, WICDecodeMetadataCacheOnLoad, &dec)) && dec) {
                            IWICBitmapFrameDecode* fr = nullptr;
                            if (SUCCEEDED(dec->GetFrame(0, &fr)) && fr) {
                                UINT w = 0, h = 0;
                                if (SUCCEEDED(fr->GetSize(&w, &h)) && w >= 32 && h >= 32 && w <= 2048 && h <= 2048) {
                                    IWICFormatConverter* conv = nullptr;
                                    if (SUCCEEDED(wf->CreateFormatConverter(&conv)) && conv) {
                                        if (SUCCEEDED(conv->Initialize(fr, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0f, WICBitmapPaletteTypeMedianCut))) {
                                            UINT stride = w * 4;
                                            std::vector<uint8_t> buf((size_t)stride * h);
                                            if (SUCCEEDED(conv->CopyPixels(nullptr, stride, (UINT)buf.size(), buf.data()))) {
                                                SetLatestCoverFromSmtcPixels(buf.data(), (uint32_t)w, (uint32_t)h);
                                                ok = true;
                                            }
                                        }
                                        conv->Release();
                                    }
                                }
                                fr->Release();
                            }
                            dec->Release();
                        }
                        wf->Release();
                    }
                    istm->Release();
                }
                ((FnRel)ras->vtbl[2])(ras);
            }
        }
        ((FnRel)opStream->vtbl[2])(opStream);
    }
    ((FnRel)thumb->vtbl[2])(thumb);
    return ok;
}

static DWORD WINAPI SmtcLyricsWorkerThread(LPVOID) {
    HMODULE hComb = GetModuleHandleW(L"combase.dll");
    if (!hComb) hComb = LoadLibraryExW(L"combase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hComb) return 0;

    using FnRoInit = HRESULT(WINAPI*)(int);
    using FnRoUninit = void(WINAPI*)();
    using FnRoGetAF = HRESULT(WINAPI*)(HSTRING_PTR, REFIID, void**);
    using FnCreateStr = HRESULT(WINAPI*)(const wchar_t*, UINT32, HSTRING_PTR*);
    using FnDelStr = HRESULT(WINAPI*)(HSTRING_PTR);
    using FnGetRaw = const wchar_t*(WINAPI*)(HSTRING_PTR, UINT32*);
    using FnReqAsync = HRESULT(STDMETHODCALLTYPE*)(void*, void**);
    using FnGetRes = HRESULT(STDMETHODCALLTYPE*)(void*, void**);
    using FnGetI32 = HRESULT(STDMETHODCALLTYPE*)(void*, int32_t*);
    using FnGetI64 = HRESULT(STDMETHODCALLTYPE*)(void*, int64_t*);
    using FnGetStr = HRESULT(STDMETHODCALLTYPE*)(void*, HSTRING_PTR*);
    using FnRel = ULONG(STDMETHODCALLTYPE*)(void*);

    auto pRoInit = (FnRoInit)GetProcAddress(hComb, "RoInitialize");
    auto pRoUninit = (FnRoUninit)GetProcAddress(hComb, "RoUninitialize");
    auto pRoGetAF = (FnRoGetAF)GetProcAddress(hComb, "RoGetActivationFactory");
    auto pCreateStr = (FnCreateStr)GetProcAddress(hComb, "WindowsCreateString");
    auto pDelStr = (FnDelStr)GetProcAddress(hComb, "WindowsDeleteString");
    auto pGetRaw = (FnGetRaw)GetProcAddress(hComb, "WindowsGetStringRawBuffer");
    if (!pRoInit || !pRoUninit || !pRoGetAF || !pCreateStr || !pDelStr || !pGetRaw) return 0;

    HRESULT hrRo = pRoInit(1); // RO_INIT_MULTITHREADED
    bool roInited = SUCCEEDED(hrRo);

    auto cleanupRo = [&]() {
        if (roInited) pRoUninit();
    };

    const wchar_t* cls = L"Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager";
    HSTRING_PTR hCls = nullptr;
    pCreateStr(cls, (UINT32)wcslen(cls), &hCls);
    RawComObj* statics = nullptr;
    HRESULT hr = pRoGetAF(hCls, IID_SMTCStatics_Raw, (void**)&statics);
    pDelStr(hCls);
    if (FAILED(hr) || !statics) {
        cleanupRo();
        return 0;
    }

    RawComObj* mgr = nullptr;
    RawComObj* opMgr = nullptr;
    if (SUCCEEDED(((FnReqAsync)statics->vtbl[6])(statics, (void**)&opMgr)) && opMgr) {
        if (WaitWinRtAsyncOp(opMgr, 3000)) {
            ((FnGetRes)opMgr->vtbl[8])(opMgr, (void**)&mgr);
        }
        ((FnRel)opMgr->vtbl[2])(opMgr);
    }
    ((FnRel)statics->vtbl[2])(statics);
    if (!mgr) {
        cleanupRo();
        return 0;
    }

    HANDLE wakeHandles[2] = { g_smtcStopEvent, g_smtcWakeEvent };
    std::wstring lastKey;
    while (!g_smtcStop.load(std::memory_order_relaxed)) {
        bool sceneActive = IsMusicSceneOpenWithoutVideo();
        bool revampOn = g_optMusicSceneRevamp.load(std::memory_order_relaxed);
        if (!revampOn || !sceneActive) {
            // Sleep completely idle (0 WinRT calls, 0 CPU) until Music Scene opens or mod unloads!
            DWORD wr = WaitForMultipleObjects(2, wakeHandles, FALSE, INFINITE);
            if (wr == WAIT_OBJECT_0 || g_smtcStop.load(std::memory_order_relaxed)) break;
            continue;
        }

        RawComObj* sess = nullptr;
        if (SUCCEEDED(((FnGetRes)mgr->vtbl[6])(mgr, (void**)&sess)) && sess) {
            bool isPlaying = false;
            int64_t posMs = 0, durMs = 0, updFt = 0;

            RawComObj* pb = nullptr;
            if (SUCCEEDED(((FnGetRes)sess->vtbl[9])(sess, (void**)&pb)) && pb) {
                int32_t st = 0;
                ((FnGetI32)pb->vtbl[7])(pb, &st);
                isPlaying = (st == 4);
                ((FnRel)pb->vtbl[2])(pb);
            }

            RawComObj* tl = nullptr;
            if (SUCCEEDED(((FnGetRes)sess->vtbl[8])(sess, (void**)&tl)) && tl) {
                int64_t endT = 0, posT = 0;
                ((FnGetI64)tl->vtbl[7])(tl, &endT);
                ((FnGetI64)tl->vtbl[10])(tl, &posT);
                ((FnGetI64)tl->vtbl[11])(tl, &updFt);
                durMs = endT / 10000LL;
                posMs = posT / 10000LL;
                ((FnRel)tl->vtbl[2])(tl);
            }

            std::wstring title, artist;
            RawComObj* opProps = nullptr;
            if (SUCCEEDED(((FnReqAsync)sess->vtbl[7])(sess, (void**)&opProps)) && opProps) {
                if (WaitWinRtAsyncOp(opProps, 800)) {
                    RawComObj* mp = nullptr;
                    if (SUCCEEDED(((FnGetRes)opProps->vtbl[8])(opProps, (void**)&mp)) && mp) {
                        HSTRING_PTR hsT = nullptr, hsA = nullptr;
                        ((FnGetStr)mp->vtbl[6])(mp, &hsT);
                        ((FnGetStr)mp->vtbl[9])(mp, &hsA);
                        UINT32 lt = 0, la = 0;
                        if (hsT) { title = pGetRaw(hsT, &lt); pDelStr(hsT); }
                        if (hsA) { artist = pGetRaw(hsA, &la); pDelStr(hsA); }
                        if (!title.empty()) {
                            std::wstring probeKey = artist + L"||" + title;
                            if (probeKey != lastKey) {
                                LoadSmtcThumbnailCover(mp);
                            }
                        }
                        ((FnRel)mp->vtbl[2])(mp);
                    }
                }
                ((FnRel)opProps->vtbl[2])(opProps);
            }
            ((FnRel)sess->vtbl[2])(sess);

            if (!title.empty()) {
                std::wstring key = artist + L"||" + title;
                bool retryAfterAbort = g_lyricsFetchAbortedByClose.exchange(false, std::memory_order_relaxed);
                bool trackChanged = (key != lastKey) || retryAfterAbort;
                {
                    std::lock_guard<std::mutex> lk(g_lyrMtx);
                    g_lyr.basePosMs = posMs;
                    g_lyr.durationMs = durMs;
                    g_lyr.lastUpdateFileTime = updFt > 0 ? updFt : NowWindowsFileTime();
                    g_lyr.isPlaying = isPlaying;
                    if (trackChanged) {
                        g_lyr.trackKey = key;
                        g_lyr.title = title;
                        g_lyr.artist = artist;
                        g_lyr.lines.clear();
                        g_lyr.isSynced = false;
                        g_lyr.sourceLabel.clear();
                        g_lyr.loading = true;
                    }
                }
                if (trackChanged) {
                    lastKey = key;
                    // Run network/cache lookup on dedicated fetch thread so SMTC position updates never freeze!
                    EnqueueLyricsFetchJob(key, title, artist, durMs);
                }
            }
        }

        if (WaitForSingleObject(g_smtcStopEvent, 250) == WAIT_OBJECT_0) break;
    }

    ((FnRel)mgr->vtbl[2])(mgr);
    cleanupRo();
    return 0;
}

// ============================================================================
// SMOOTHER ANIMATIONS (1ms Resolution / MMCSS / Saved Process Priority)
// ============================================================================
using FnSetTimer = UINT_PTR(WINAPI*)(HWND, UINT_PTR, UINT, TIMERPROC);
using FnSleep = void(WINAPI*)(DWORD);
static FnSetTimer g_origSetTimer = nullptr;
static FnSleep g_origSleep = nullptr;
static std::atomic<bool> g_timerPeriodActive{false};
static std::atomic<UINT> g_nativeFrameMs{8};
static std::atomic<DWORD> g_savedPriorityClass{0};
static std::atomic<bool> g_priorityElevatedByMod{false};

static UINT RefreshNativeFrameIntervalMs() {
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    UINT hz = 60;
    if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &dm) &&
        dm.dmDisplayFrequency >= 48 && dm.dmDisplayFrequency <= 480) {
        hz = dm.dmDisplayFrequency;
    }
    UINT ms = (UINT)std::clamp<int>((int)std::floor(1000.0 / (double)hz), 4, 15);
    g_nativeFrameMs.store(ms, std::memory_order_relaxed);
    return ms;
}

static void ApplySmoothAnimationsMode(bool enable) {
    RefreshNativeFrameIntervalMs();
    using FnDwmEnableMMCSS = HRESULT(WINAPI*)(BOOL);
    static HMODULE hDwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    static auto pDwmEnableMMCSS = hDwm ? (FnDwmEnableMMCSS)GetProcAddress(hDwm, "DwmEnableMMCSS") : nullptr;

    if (enable) {
        if (!g_timerPeriodActive.exchange(true)) {
            timeBeginPeriod(1);
        }
        if (!g_priorityElevatedByMod.exchange(true)) {
            DWORD prev = GetPriorityClass(GetCurrentProcess());
            if (prev != 0) g_savedPriorityClass.store(prev, std::memory_order_relaxed);
            SetPriorityClass(GetCurrentProcess(), ABOVE_NORMAL_PRIORITY_CLASS);
        }
        if (pDwmEnableMMCSS) pDwmEnableMMCSS(TRUE);
    } else {
        if (g_timerPeriodActive.exchange(false)) {
            timeEndPeriod(1);
        }
        if (g_priorityElevatedByMod.exchange(false)) {
            DWORD prev = g_savedPriorityClass.load(std::memory_order_relaxed);
            if (prev != 0) SetPriorityClass(GetCurrentProcess(), prev);
        }
        if (pDwmEnableMMCSS) pDwmEnableMMCSS(FALSE);
    }
}

static UINT_PTR WINAPI Hook_SetTimer(HWND hWnd, UINT_PTR nIDEvent, UINT uElapse, TIMERPROC lpTimerFunc) {
    if (g_optSmoothAnimations.load(std::memory_order_relaxed) && uElapse >= 10 && uElapse <= 20) {
        UINT nativeMs = std::max<UINT>(USER_TIMER_MINIMUM, g_nativeFrameMs.load(std::memory_order_relaxed));
        if (nativeMs < uElapse) uElapse = nativeMs;
    }
    return g_origSetTimer(hWnd, nIDEvent, uElapse, lpTimerFunc);
}

static void WINAPI Hook_Sleep(DWORD dwMilliseconds) {
    if (g_optSmoothAnimations.load(std::memory_order_relaxed) && dwMilliseconds >= 14 && dwMilliseconds <= 20) {
        UINT nativeMs = g_nativeFrameMs.load(std::memory_order_relaxed);
        if (nativeMs < dwMilliseconds) dwMilliseconds = nativeMs;
    }
    g_origSleep(dwMilliseconds);
}

// ============================================================================
// MUSIC SCENE WINDOW DETECTION (Event-Driven via SetWinEventHook + InternalGetWindowText)
// ============================================================================
static std::atomic<bool> g_sceneAnyOpen{false};
static std::atomic<bool> g_sceneNoVideo{false};
static std::atomic<ULONGLONG> g_sceneLastEnumTick{0};

struct SceneWinCtx {
    DWORD pid;
    bool hasBarre;
    bool hasScene;
    bool hasClip;
};

static BOOL CALLBACK EnumSceneWindowsProc(HWND hwnd, LPARAM lp) {
    auto* c = (SceneWinCtx*)lp;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != c->pid || !IsWindowVisible(hwnd)) return TRUE;

    wchar_t title[128]{};
    // InternalGetWindowText reads title safely without sending blocking WM_GETTEXT
    InternalGetWindowText(hwnd, title, ARRAYSIZE(title));
    if (wcscmp(title, L"Glass Dock barre") == 0) {
        c->hasBarre = true;
    } else if (wcscmp(title, L"Glass Dock scene") == 0) {
        c->hasScene = true;
    } else if (wcscmp(title, L"Glass Dock clip") == 0) {
        c->hasClip = true;
    } else {
        wchar_t cls[128]{};
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        if (wcsstr(cls, L"Chrome_WidgetWin") != nullptr) {
            RECT r{};
            if (GetWindowRect(hwnd, &r) && (r.right - r.left) > 400 && (r.bottom - r.top) > 300) {
                c->hasClip = true;
            }
        }
    }
    return TRUE;
}

static bool IsGlassDockSceneChildVisible(DWORD myPid) {
    HWND pm = FindWindowW(L"Progman", nullptr);
    if (pm) {
        HWND sc = FindWindowExW(pm, nullptr, nullptr, L"Glass Dock scene");
        if (sc && IsWindowVisible(sc)) {
            DWORD p = 0; GetWindowThreadProcessId(sc, &p);
            if (p == myPid) return true;
        }
    }
    HWND w = nullptr;
    while ((w = FindWindowExW(nullptr, w, L"WorkerW", nullptr)) != nullptr) {
        HWND sc = FindWindowExW(w, nullptr, nullptr, L"Glass Dock scene");
        if (sc && IsWindowVisible(sc)) {
            DWORD p = 0; GetWindowThreadProcessId(sc, &p);
            if (p == myPid) return true;
        }
    }
    return false;
}

static void ClearSceneLayoutsOnClose(); // forward decl

static void RefreshSceneWindowStateNow() {
    DWORD myPid = GetCurrentProcessId();
    SceneWinCtx ctx{ myPid, false, false, false };
    EnumWindows(EnumSceneWindowsProc, (LPARAM)&ctx);
    if (!ctx.hasScene && !ctx.hasBarre) {
        ctx.hasScene = IsGlassDockSceneChildVisible(myPid);
    }
    bool any = (ctx.hasBarre || ctx.hasScene);
    bool noVid = (any && !ctx.hasClip);
    bool prevNoVid = g_sceneNoVideo.exchange(noVid, std::memory_order_relaxed);
    g_sceneAnyOpen.store(any, std::memory_order_relaxed);
    g_sceneLastEnumTick.store(GetTickCount64(), std::memory_order_relaxed);

    if (noVid && !prevNoVid && g_smtcWakeEvent) {
        SetEvent(g_smtcWakeEvent);
    } else if (!noVid && prevNoVid) {
        // Immediately cancel any in-flight lyrics lookup and clear stale layout pointers when Music Scene closes
        AbortPendingHttpRequest();
        ClearSceneLayoutsOnClose();
    }
}

static bool IsAnyMusicSceneOpen() {
    if (g_sceneLastEnumTick.load(std::memory_order_relaxed) == 0) {
        RefreshSceneWindowStateNow();
    }
    return g_sceneAnyOpen.load(std::memory_order_relaxed);
}

static bool IsMusicSceneOpenWithoutVideo() {
    if (g_sceneLastEnumTick.load(std::memory_order_relaxed) == 0) {
        RefreshSceneWindowStateNow();
    }
    return g_sceneNoVideo.load(std::memory_order_relaxed);
}

// Multi-monitor aware fullscreen RT detection (supports primary and secondary monitors)
static std::mutex g_monMtx;
static std::vector<D2D1_SIZE_U> g_monitorSizes;
static ULONGLONG g_monitorLastRefresh = 0;

static BOOL CALLBACK EnumMonitorSizesProc(HMONITOR, HDC, LPRECT lprcMonitor, LPARAM lp) {
    auto* vec = (std::vector<D2D1_SIZE_U>*)lp;
    if (lprcMonitor) {
        int w = lprcMonitor->right - lprcMonitor->left;
        int h = lprcMonitor->bottom - lprcMonitor->top;
        if (w >= 800 && h >= 600) {
            vec->push_back(D2D1::SizeU((UINT32)w, (UINT32)h));
        }
    }
    return TRUE;
}

static bool IsTrueFullscreenRenderTarget(ID2D1RenderTarget* rt) {
    if (!rt) return false;
    D2D1_SIZE_U pix = rt->GetPixelSize();
    if (pix.width < 750 || pix.height < 550) return false;

    ULONGLONG now = GetTickCount64();
    std::lock_guard<std::mutex> lk(g_monMtx);
    if (g_monitorSizes.empty() || now - g_monitorLastRefresh >= 5000) {
        g_monitorSizes.clear();
        EnumDisplayMonitors(nullptr, nullptr, EnumMonitorSizesProc, (LPARAM)&g_monitorSizes);
        g_monitorLastRefresh = now;
    }
    for (const auto& ms : g_monitorSizes) {
        if (pix.width >= (UINT32)(ms.width * 0.94f) && pix.width <= (UINT32)(ms.width * 1.06f) &&
            pix.height >= (UINT32)(ms.height * 0.94f) && pix.height <= (UINT32)(ms.height * 1.06f)) {
            return true;
        }
    }
    return false;
}

static bool IsClockOverlayRenderTarget(ID2D1RenderTarget* rt) {
    if (!rt) return false;
    D2D1_SIZE_F sz = rt->GetSize();
    return sz.width >= 600.0f && sz.width <= 1400.0f && sz.height >= 260.0f && sz.height <= 640.0f;
}

// ============================================================================
// DPI HELPER + SENDINPUT VOLUME KEYS
// ============================================================================
static float GetWindowDpiScale(HWND hwnd) {
    using FnGetDpiForWindow = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = (FnGetDpiForWindow)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi >= 96 && dpi <= 480) return (float)dpi / 96.0f;
    }
    return 1.0f;
}

static void SendMediaVirtualKey(WORD vk) {
    INPUT inputs[2]{};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = vk;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = vk;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

// ============================================================================
// MOUSE HOOK + THREAD-SAFE ELEVATED-APP FIX + ADAPTIVE TIMER AUTO-HIDE
// ============================================================================
static HANDLE g_mouseThread = nullptr;
static HANDLE g_mouseQueueReadyEvent = nullptr;
static DWORD g_mouseThreadId = 0;
static HHOOK g_mouseHook = nullptr;
static std::mutex g_mouseThreadMtx;
static std::atomic<int> g_wheelDeltaAccum{0};

static bool IsElevatedWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0 || pid == GetCurrentProcessId()) return false;

    HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hp) {
        return GetLastError() == ERROR_ACCESS_DENIED;
    }
    HANDLE hTok = nullptr;
    bool elevated = false;
    if (OpenProcessToken(hp, TOKEN_QUERY, &hTok)) {
        TOKEN_ELEVATION te{};
        DWORD retLen = 0;
        if (GetTokenInformation(hTok, TokenElevation, &te, sizeof(te), &retLen)) {
            elevated = (te.TokenIsElevated != 0);
        }
        CloseHandle(hTok);
    } else if (GetLastError() == ERROR_ACCESS_DENIED) {
        // UIPI denies Medium IL from querying a High IL process's token
        elevated = true;
    }
    CloseHandle(hp);
    return elevated;
}

static bool IsDesktopOrShellWindow(HWND hwnd) {
    if (!hwnd) return true;
    wchar_t cls[64]{};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    return wcscmp(cls, L"Progman") == 0 ||
           wcscmp(cls, L"WorkerW") == 0 ||
           wcscmp(cls, L"Shell_TrayWnd") == 0 ||
           wcsncmp(cls, L"GlassDock", 9) == 0;
}

static std::atomic<int> g_dockSlideOffsetPx{0};
static std::atomic<bool> g_modMovingDock{false};

static bool IsCursorOverGlassDockPill(POINT pt) {
    if (g_dockSlideOffsetPx.load(std::memory_order_relaxed) > 15) return false;
    HWND hDock = FindWindowW(L"GlassDockRust", L"Glass Dock");
    if (!hDock || !IsWindowVisible(hDock)) return false;

    HWND hMenu = FindWindowW(L"GlassDockRust", L"Glass Dock menu");
    if (hMenu && IsWindowVisible(hMenu)) {
        RECT mr{};
        if (GetWindowRect(hMenu, &mr) && PtInRect(&mr, pt)) return false;
    }

    RECT dr{};
    if (!GetWindowRect(hDock, &dr)) return false;
    float dpiScale = GetWindowDpiScale(hDock);
    int dockHitH = std::max<int>((int)(dr.bottom - dr.top), (int)std::lround(98.0f * dpiScale));
    if (pt.y < dr.bottom - dockHitH || pt.y > dr.bottom) return false;
    int w = dr.right - dr.left;
    int margin = (int)(w * 0.06);
    return pt.x >= dr.left + margin && pt.x <= dr.right - margin;
}

static LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* ms = (MSLLHOOKSTRUCT*)lParam;
        if (wParam == WM_MOUSEWHEEL && g_optScrollVolume.load(std::memory_order_relaxed) &&
            IsCursorOverGlassDockPill(ms->pt)) {
            int delta = (short)HIWORD(ms->mouseData);
            int acc = g_wheelDeltaAccum.fetch_add(delta, std::memory_order_relaxed) + delta;
            if ((delta > 0 && acc < delta) || (delta < 0 && acc > delta)) {
                // Direction reversed: reset remainder cleanly
                acc = delta;
                g_wheelDeltaAccum.store(acc, std::memory_order_relaxed);
            }
            int steps = acc / WHEEL_DELTA;
            if (steps != 0) {
                g_wheelDeltaAccum.fetch_sub(steps * WHEEL_DELTA, std::memory_order_relaxed);
                WORD vk = steps > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN;
                int count = std::min(std::abs(steps), 4);
                for (int i = 0; i < count; i++) SendMediaVirtualKey(vk);
            }
            return 1;
        }
        if (wParam == WM_MBUTTONDOWN && g_optMiddleClickMute.load(std::memory_order_relaxed) &&
            IsCursorOverGlassDockPill(ms->pt)) {
            SendMediaVirtualKey(VK_VOLUME_MUTE);
            return 1;
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

// Thread-safe dispatch of Glass Dock's WH_MOUSE_LL callback on its hook-owning UI thread
using FnSetWindowsHookExW = HHOOK(WINAPI*)(int, HOOKPROC, HINSTANCE, DWORD);
static FnSetWindowsHookExW g_origSetWindowsHookExW = nullptr;
static std::atomic<HOOKPROC> g_gdMouseHookProc{nullptr};
static std::atomic<DWORD> g_gdMouseHookTid{0};
static std::atomic<HWND> g_gdSubclassedHwnd{nullptr};
static UINT g_msgDispatchGdMouse = 0;

static LRESULT CALLBACK GdMouseDispatchSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (uMsg == g_msgDispatchGdMouse && g_msgDispatchGdMouse != 0) {
        HOOKPROC gdProc = g_gdMouseHookProc.load(std::memory_order_relaxed);
        if (gdProc && g_optFixElevatedAppStuck.load(std::memory_order_relaxed)) {
            MSLLHOOKSTRUCT synth{};
            synth.pt.x = (LONG)(intptr_t)wParam;
            synth.pt.y = (LONG)(intptr_t)lParam;
            synth.time = GetTickCount();
            gdProc(HC_ACTION, WM_MOUSEMOVE, (LPARAM)&synth);
        }
        return 0;
    }
    if (uMsg == WM_NCDESTROY) {
        HWND expected = hWnd;
        g_gdSubclassedHwnd.compare_exchange_strong(expected, nullptr);
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

static BOOL CALLBACK FindThreadWindowProc(HWND hwnd, LPARAM lp) {
    auto* outHwnd = (HWND*)lp;
    *outHwnd = hwnd;
    return FALSE;
}

static HWND EnsureGdHookThreadWindowSubclassed() {
    HWND cur = g_gdSubclassedHwnd.load(std::memory_order_relaxed);
    if (cur && IsWindow(cur)) return cur;

    // Only dispatch when the exact hook-owning thread was captured by Hook_SetWindowsHookExW
    DWORD hookTid = g_gdMouseHookTid.load(std::memory_order_relaxed);
    if (hookTid == 0) {
        static std::atomic<bool> s_loggedInactive{false};
        if (!s_loggedInactive.exchange(true, std::memory_order_relaxed)) {
            Wh_Log(L"Elevated-app mouse-hook forwarding is inactive until Glass Dock is restarted (hook thread unknown)");
        }
        return nullptr;
    }

    HWND hDock = FindWindowW(L"GlassDockRust", L"Glass Dock");
    HWND target = nullptr;
    if (hDock && IsWindow(hDock) && GetWindowThreadProcessId(hDock, nullptr) == hookTid) {
        target = hDock;
    }
    if (!target) {
        EnumThreadWindows(hookTid, FindThreadWindowProc, (LPARAM)&target);
    }
    if (!target || !IsWindow(target)) return nullptr;

    if (WindhawkUtils::SetWindowSubclassFromAnyThread(target, GdMouseDispatchSubclassProc, 0)) {
        g_gdSubclassedHwnd.store(target, std::memory_order_relaxed);
        return target;
    }
    return nullptr;
}

static HHOOK WINAPI Hook_SetWindowsHookExW(int idHook, HOOKPROC lpfn, HINSTANCE hmod, DWORD dwThreadId) {
    if (idHook == WH_MOUSE_LL && lpfn && lpfn != LowLevelMouseProc) {
        g_gdMouseHookProc.store(lpfn, std::memory_order_relaxed);
        g_gdMouseHookTid.store(GetCurrentThreadId(), std::memory_order_relaxed);
    }
    return g_origSetWindowsHookExW(idHook, lpfn, hmod, dwThreadId);
}

// Returns true if an elevated window is currently active/under cursor (needs responsive timer)
static bool CheckElevatedAppDockStuck() {
    if (!g_optFixElevatedAppStuck.load(std::memory_order_relaxed)) return false;

    static POINT s_lastPt{ -9999, -9999 };
    static bool s_sentLeaveOnce = false;
    static HWND s_cachedFg = nullptr;
    static bool s_cachedFgElev = false;
    static HWND s_cachedUnder = nullptr;
    static bool s_cachedUnderElev = false;

    POINT pt{};
    if (!GetCursorPos(&pt)) return false;

    HWND hFg = GetForegroundWindow();
    if (hFg != s_cachedFg) {
        s_cachedFg = hFg;
        s_cachedFgElev = !IsDesktopOrShellWindow(hFg) && IsElevatedWindow(hFg);
    }
    HWND hUnder = GetAncestor(WindowFromPoint(pt), GA_ROOT);
    if (hUnder != s_cachedUnder) {
        s_cachedUnder = hUnder;
        s_cachedUnderElev = !IsDesktopOrShellWindow(hUnder) && IsElevatedWindow(hUnder);
    }

    if (!s_cachedFgElev && !s_cachedUnderElev) {
        s_lastPt = pt;
        s_sentLeaveOnce = false;
        return false;
    }

    HWND hDock = FindWindowW(L"GlassDockRust", L"Glass Dock");
    float dpiScale = GetWindowDpiScale(hDock);
    int edgeRevealPx = (int)std::lround(16.0f * dpiScale);
    int leaveZonePx = (int)std::lround(110.0f * dpiScale);

    HMONITOR hm = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    int screenBot = GetMonitorInfoW(hm, &mi) ? mi.rcMonitor.bottom : GetSystemMetrics(SM_CYSCREEN);
    bool atBottomEdge = (pt.y >= screenBot - edgeRevealPx);
    if (pt.y >= screenBot - leaveZonePx) {
        s_sentLeaveOnce = false;
    }

    bool moved = (pt.x != s_lastPt.x || pt.y != s_lastPt.y);
    if (!moved && !atBottomEdge && s_sentLeaveOnce) return true;
    s_lastPt = pt;

    // Safely dispatch onto Glass Dock's hook-owning UI thread via subclassed window message
    HWND hSub = EnsureGdHookThreadWindowSubclassed();
    if (hSub && g_gdMouseHookProc.load(std::memory_order_relaxed) && g_msgDispatchGdMouse != 0) {
        PostMessageW(hSub, g_msgDispatchGdMouse, (WPARAM)(intptr_t)pt.x, (LPARAM)(intptr_t)pt.y);
    }

    if (hDock && IsWindowVisible(hDock)) {
        RECT dr{};
        if (GetWindowRect(hDock, &dr) && pt.y < dr.bottom - leaveZonePx && !s_sentLeaveOnce) {
            s_sentLeaveOnce = true;
            PostMessageW(hDock, WM_MOUSEMOVE, 0, MAKELPARAM(0, 0));
            PostMessageW(hDock, WM_MOUSELEAVE, 0, 0);
        }
    }
    return true;
}

using FnSetWindowPos = BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);
static FnSetWindowPos g_origSetWindowPos = nullptr;

static void RestoreDockPositionImmediately(bool useDirectApi) {
    g_dockSlideOffsetPx.store(0, std::memory_order_relaxed);
    HWND hDock = FindWindowW(L"GlassDockRust", L"Glass Dock");
    if (!hDock) return;
    RECT dr{};
    if (!GetWindowRect(hDock, &dr)) return;
    HMONITOR hm = MonitorFromWindow(hDock, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hm, &mi)) return;
    int dockH = dr.bottom - dr.top;
    int normalTop = mi.rcMonitor.bottom - dockH;
    if (dr.top != normalTop) {
        g_modMovingDock.store(true, std::memory_order_relaxed);
        FnSetWindowPos fn = (!useDirectApi && g_origSetWindowPos) ? g_origSetWindowPos : SetWindowPos;
        fn(hDock, nullptr, dr.left, normalTop, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
        g_modMovingDock.store(false, std::memory_order_relaxed);
    }
}

// Returns true while Music Scene is open or dock is actively sliding
static bool UpdateMusicSceneDockAutoHide() {
    static float s_curOff = 0.0f;
    static bool s_revealed = false;
    static ULONGLONG s_leftZoneTick = 0;

    bool sceneOpen = g_optAutoHideDock.load(std::memory_order_relaxed) && IsAnyMusicSceneOpen();
    if (!sceneOpen && s_curOff == 0.0f) {
        s_revealed = false;
        s_leftZoneTick = 0;
        g_dockSlideOffsetPx.store(0, std::memory_order_relaxed);
        return false;
    }

    HWND hDock = FindWindowW(L"GlassDockRust", L"Glass Dock");
    if (!hDock || !IsWindowVisible(hDock)) {
        s_curOff = 0.0f;
        s_revealed = false;
        g_dockSlideOffsetPx.store(0, std::memory_order_relaxed);
        return sceneOpen;
    }

    RECT dr{};
    if (!GetWindowRect(hDock, &dr)) return sceneOpen;
    HMONITOR hm = MonitorFromWindow(hDock, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hm, &mi)) return sceneOpen;

    int dockH = dr.bottom - dr.top;
    int normalTop = mi.rcMonitor.bottom - dockH;
    int screenBot = mi.rcMonitor.bottom;
    if (dockH < 40 || dockH > 900) return sceneOpen;

    float dpiScale = GetWindowDpiScale(hDock);
    int revealTriggerPx = (int)std::lround(8.0f * dpiScale);
    int stayOpenZonePx = std::max(dockH + (int)std::lround(28.0f * dpiScale), (int)std::lround(135.0f * dpiScale));

    HWND hMenu = FindWindowW(L"GlassDockRust", L"Glass Dock menu");
    bool menuOpen = (hMenu && IsWindowVisible(hMenu));

    bool shouldHide = sceneOpen && !menuOpen;
    if (shouldHide) {
        POINT pt{};
        GetCursorPos(&pt);
        ULONGLONG now = GetTickCount64();
        if (!s_revealed) {
            if (pt.y >= screenBot - revealTriggerPx && pt.x >= mi.rcMonitor.left && pt.x <= mi.rcMonitor.right) {
                s_revealed = true;
                s_leftZoneTick = 0;
            }
        } else {
            if (pt.y >= screenBot - stayOpenZonePx && pt.x >= mi.rcMonitor.left && pt.x <= mi.rcMonitor.right) {
                s_leftZoneTick = 0;
            } else {
                if (s_leftZoneTick == 0) s_leftZoneTick = now;
                else if (now - s_leftZoneTick >= 320) {
                    s_revealed = false;
                    s_leftZoneTick = 0;
                }
            }
        }
    } else {
        s_revealed = false;
        s_leftZoneTick = 0;
    }

    float maxSlidePx = (float)std::max(dockH + (int)std::lround(24.0f * dpiScale), (int)std::lround(130.0f * dpiScale));
    float targetOff = (shouldHide && !s_revealed) ? maxSlidePx : 0.0f;
    s_curOff += (targetOff - s_curOff) * 0.28f;
    if (std::fabs(targetOff - s_curOff) < 0.8f) s_curOff = targetOff;

    int offInt = (int)std::lround(s_curOff);
    g_dockSlideOffsetPx.store(offInt, std::memory_order_relaxed);

    int desiredTop = normalTop + offInt;
    if (dr.top != desiredTop) {
        g_modMovingDock.store(true, std::memory_order_relaxed);
        (g_origSetWindowPos ? g_origSetWindowPos : SetWindowPos)(
            hDock, nullptr, dr.left, desiredTop, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
        g_modMovingDock.store(false, std::memory_order_relaxed);
    }

    return sceneOpen || (s_curOff > 0.0f);
}

static UINT_PTR g_mouseTimerId = 0;
static UINT g_mouseTimerIntervalMs = 0;

static void SetMouseThreadTimerInterval(UINT ms) {
    if (g_mouseTimerIntervalMs == ms && g_mouseTimerId != 0) return;
    if (g_mouseTimerId) KillTimer(nullptr, g_mouseTimerId);
    g_mouseTimerId = SetTimer(nullptr, 0, ms, nullptr);
    g_mouseTimerIntervalMs = ms;
}

static void CALLBACK WinEventSceneProc(
    HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG, DWORD, DWORD)
{
    if (idObject != OBJID_WINDOW || !hwnd) return;
    wchar_t title[64]{};
    InternalGetWindowText(hwnd, title, ARRAYSIZE(title));
    bool relevant = (wcscmp(title, L"Glass Dock barre") == 0 ||
                     wcscmp(title, L"Glass Dock scene") == 0 ||
                     wcscmp(title, L"Glass Dock clip") == 0);
    if (!relevant) {
        wchar_t cls[64]{};
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        if (wcsstr(cls, L"Chrome_WidgetWin") != nullptr) relevant = true;
    }
    if (relevant) {
        RefreshSceneWindowStateNow();
        if (g_sceneAnyOpen.load(std::memory_order_relaxed)) {
            SetMouseThreadTimerInterval(16);
        }
    }
}

static constexpr UINT kMsgSyncMouseHook = WM_APP + 1;

static void SyncLowLevelMouseHookOnThread() {
    bool wantHook = g_optScrollVolume.load(std::memory_order_relaxed) ||
                    g_optMiddleClickMute.load(std::memory_order_relaxed);
    if (wantHook && !g_mouseHook) {
        g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, nullptr, 0);
    } else if (!wantHook && g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
}

static DWORD WINAPI MouseHookThreadProc(LPVOID) {
    // Guarantee message queue exists before Wh_ModInit returns so WM_QUIT is never dropped
    MSG initMsg{};
    PeekMessageW(&initMsg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    if (g_mouseQueueReadyEvent) SetEvent(g_mouseQueueReadyEvent);

    SyncLowLevelMouseHookOnThread();
    HWINEVENTHOOK hWinEvent = SetWinEventHook(
        EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE, nullptr, WinEventSceneProc,
        GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);

    RefreshSceneWindowStateNow();
    SetMouseThreadTimerInterval(g_sceneAnyOpen.load(std::memory_order_relaxed) ? 16 : 250);

    int elevTick = 0;
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kMsgSyncMouseHook && msg.hwnd == nullptr) {
            SyncLowLevelMouseHookOnThread();
            continue;
        }
        if (msg.message == WM_TIMER && msg.hwnd == nullptr) {
            bool activeAutoHide = UpdateMusicSceneDockAutoHide();
            bool needFastElev = false;
            if (g_mouseTimerIntervalMs <= 32) {
                if (++elevTick >= 2) {
                    elevTick = 0;
                    needFastElev = CheckElevatedAppDockStuck();
                }
            } else {
                elevTick = 0;
                needFastElev = CheckElevatedAppDockStuck();
            }

            UINT desiredMs = activeAutoHide ? 16 : (needFastElev ? 64 : 250);
            SetMouseThreadTimerInterval(desiredMs);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_mouseTimerId) {
        KillTimer(nullptr, g_mouseTimerId);
        g_mouseTimerId = 0;
        g_mouseTimerIntervalMs = 0;
    }
    if (hWinEvent) {
        UnhookWinEvent(hWinEvent);
    }
    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    return 0;
}

static void EnsureMouseThreadRunning(bool shouldRun) {
    std::lock_guard<std::mutex> lk(g_mouseThreadMtx);
    if (shouldRun) {
        if (g_mouseThread) {
            PostThreadMessageW(g_mouseThreadId, kMsgSyncMouseHook, 0, 0);
            return;
        }
        if (!g_mouseQueueReadyEvent) {
            g_mouseQueueReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        } else {
            ResetEvent(g_mouseQueueReadyEvent);
        }
        g_mouseThread = CreateThread(nullptr, 0, MouseHookThreadProc, nullptr, 0, &g_mouseThreadId);
        if (g_mouseThread && g_mouseQueueReadyEvent) {
            WaitForSingleObject(g_mouseQueueReadyEvent, INFINITE);
        }
    } else {
        if (!g_mouseThread) return;
        PostThreadMessageW(g_mouseThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_mouseThread, INFINITE);
        CloseHandle(g_mouseThread);
        g_mouseThread = nullptr;
        g_mouseThreadId = 0;
    }
}

static BOOL WINAPI Hook_SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (!g_modMovingDock.load(std::memory_order_relaxed) && !(uFlags & SWP_NOMOVE)) {
        int slideOff = g_dockSlideOffsetPx.load(std::memory_order_relaxed);
        if (slideOff > 0 && hWnd == FindWindowW(L"GlassDockRust", L"Glass Dock")) {
            Y += slideOff;
        }
    }
    BOOL ok = g_origSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    if (!ok && GetLastError() == ERROR_ACCESS_DENIED &&
        g_optFixElevatedAppStuck.load(std::memory_order_relaxed) &&
        hWndInsertAfter != HWND_TOP && hWndInsertAfter != HWND_BOTTOM &&
        hWndInsertAfter != HWND_TOPMOST && hWndInsertAfter != HWND_NOTOPMOST &&
        IsElevatedWindow(hWndInsertAfter)) {
        // HWND_TOP retries the move while preserving a topmost window's topmost z-order
        return g_origSetWindowPos(hWnd, HWND_TOP, X, Y, cx, cy, uFlags);
    }
    return ok;
}

// ============================================================================
// DIRECT2D 1.1 & DIRECTWRITE STATE + SINGLE-BITMAP COVER ART CACHE
// ============================================================================
struct LayoutMeta {
    std::wstring text;
    float fontSize = 14.0f;
};

struct BitmapPalette {
    D2D1_COLOR_F deep;
    D2D1_COLOR_F mid;
    D2D1_COLOR_F accent;
};

struct GlobalCoverCache {
    std::vector<uint8_t> bgra;
    uint32_t w = 0, h = 0;
    BitmapPalette pal{
        D2D1::ColorF(0.08f, 0.08f, 0.18f, 1.0f),
        D2D1::ColorF(0.24f, 0.19f, 0.48f, 1.0f),
        D2D1::ColorF(0.55f, 0.44f, 0.92f, 1.0f)
    };
    uint64_t version = 0;
    bool fromSmtc = false;
};

struct FrameState {
    bool sceneRevampDrawnThisFrame = false;
    bool rtUsesClear = false;
    bool capturedSceneClock = false;
    float clockDateBottomY = 0.0f;
    std::wstring sceneClockText;
};

static std::mutex g_gfxMtx;
static IDWriteFactory* g_dwriteFactory = nullptr;
static GlobalCoverCache g_latestCover;
static std::unordered_map<IDWriteTextLayout*, LayoutMeta> g_layouts;
static std::unordered_map<ID2D1RenderTarget*, FrameState> g_frames;

// Single cached GPU cover bitmap keyed by owning ID2D1Device (prevents leaks, multi-monitor re-upload, and pointer-reuse mismatches)
static ID2D1Device* g_cachedCoverDev = nullptr;
static ID2D1RenderTarget* g_cachedCoverRt = nullptr;
static ID2D1Bitmap* g_cachedCoverBmp = nullptr;
static uint64_t g_cachedCoverVer = 0;
static BitmapPalette g_cachedCoverPal{
    D2D1::ColorF(0.08f, 0.08f, 0.18f, 1.0f),
    D2D1::ColorF(0.24f, 0.19f, 0.48f, 1.0f),
    D2D1::ColorF(0.55f, 0.44f, 0.92f, 1.0f)
};

static ID2D1Device* GetRenderTargetDeviceAddRef(ID2D1RenderTarget* rt) {
    if (!rt) return nullptr;
    ID2D1DeviceContext* dc = nullptr;
    ID2D1Device* dev = nullptr;
    if (SUCCEEDED(rt->QueryInterface(__uuidof(ID2D1DeviceContext), (void**)&dc)) && dc) {
        dc->GetDevice(&dev);
        dc->Release();
    }
    return dev;
}

static void ReleaseCachedCoverBitmapLocked() {
    if (g_cachedCoverBmp) {
        ID2D1Factory* fac = nullptr;
        g_cachedCoverBmp->GetFactory(&fac);
        ID2D1Multithread* mt = nullptr;
        if (fac) {
            fac->QueryInterface(__uuidof(ID2D1Multithread), (void**)&mt);
            fac->Release();
        }
        if (mt) mt->Enter();
        g_cachedCoverBmp->Release();
        g_cachedCoverBmp = nullptr;
        if (mt) { mt->Leave(); mt->Release(); }
    }
    if (g_cachedCoverDev) {
        g_cachedCoverDev->Release();
        g_cachedCoverDev = nullptr;
    }
    g_cachedCoverRt = nullptr;
    g_cachedCoverVer = 0;
}

static void ClearLayoutsLocked() {
    g_layouts.clear();
}

static void ClearSceneLayoutsOnClose() {
    std::lock_guard<std::mutex> lk(g_gfxMtx);
    ClearLayoutsLocked();
}

using FnDWriteCreateFactory = HRESULT(WINAPI*)(DWRITE_FACTORY_TYPE, REFIID, IUnknown**);
using FnD2D1CreateFactory = HRESULT(WINAPI*)(D2D1_FACTORY_TYPE, REFIID, const D2D1_FACTORY_OPTIONS*, void**);

using FnCreateTextFormat = HRESULT(STDMETHODCALLTYPE*)(IDWriteFactory*, const WCHAR*, IDWriteFontCollection*,
    DWRITE_FONT_WEIGHT, DWRITE_FONT_STYLE, DWRITE_FONT_STRETCH, FLOAT, const WCHAR*, IDWriteTextFormat**);
using FnCreateTextLayout = HRESULT(STDMETHODCALLTYPE*)(IDWriteFactory*, const WCHAR*, UINT32, IDWriteTextFormat*,
    FLOAT, FLOAT, IDWriteTextLayout**);

using FnCreateDxgiSurfaceRT = HRESULT(STDMETHODCALLTYPE*)(ID2D1Factory*, IDXGISurface*, const D2D1_RENDER_TARGET_PROPERTIES*, ID2D1RenderTarget**);
using FnCreateDevice = HRESULT(STDMETHODCALLTYPE*)(ID2D1Factory1*, IDXGIDevice*, ID2D1Device**);
using FnCreateDeviceContext = HRESULT(STDMETHODCALLTYPE*)(ID2D1Device*, D2D1_DEVICE_CONTEXT_OPTIONS, ID2D1DeviceContext**);

using FnCreateBitmapRT = HRESULT(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, D2D1_SIZE_U, const void*, UINT32, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
using FnCreateBitmapFromWicRT = HRESULT(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, IWICBitmapSource*, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
using FnCreateBitmapDC = HRESULT(STDMETHODCALLTYPE*)(ID2D1DeviceContext*, D2D1_SIZE_U, const void*, UINT32, const D2D1_BITMAP_PROPERTIES1*, ID2D1Bitmap1**);
using FnCreateBitmapFromWicDC = HRESULT(STDMETHODCALLTYPE*)(ID2D1DeviceContext*, IWICBitmapSource*, const D2D1_BITMAP_PROPERTIES1*, ID2D1Bitmap1**);
using FnClear = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, const D2D1_COLOR_F*);
using FnBeginDraw = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*);
using FnDrawBitmapRT = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, ID2D1Bitmap*, const D2D1_RECT_F*, FLOAT, D2D1_BITMAP_INTERPOLATION_MODE, const D2D1_RECT_F*);
using FnDrawImageDC = void(STDMETHODCALLTYPE*)(ID2D1DeviceContext*, ID2D1Image*, const D2D1_POINT_2F*, const D2D1_RECT_F*, D2D1_INTERPOLATION_MODE, D2D1_COMPOSITE_MODE);
using FnDrawBitmapDC = void(STDMETHODCALLTYPE*)(ID2D1DeviceContext*, ID2D1Bitmap*, const D2D1_RECT_F*, FLOAT, D2D1_INTERPOLATION_MODE, const D2D1_RECT_F*, const D2D1_MATRIX_4X4_F*);
using FnDrawText = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, const WCHAR*, UINT32, IDWriteTextFormat*, const D2D1_RECT_F*, ID2D1Brush*, D2D1_DRAW_TEXT_OPTIONS, DWRITE_MEASURING_MODE);
using FnDrawTextLayout = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, D2D1_POINT_2F, IDWriteTextLayout*, ID2D1Brush*, D2D1_DRAW_TEXT_OPTIONS);
using FnEndDraw = HRESULT(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, D2D1_TAG*, D2D1_TAG*);

static FnDWriteCreateFactory g_origDWriteCreateFactory = nullptr;
static FnD2D1CreateFactory g_origD2D1CreateFactory = nullptr;
static FnCreateTextFormat g_origCreateTextFormat = nullptr;
static FnCreateTextLayout g_origCreateTextLayout = nullptr;
static FnCreateDxgiSurfaceRT g_origCreateDxgiRT = nullptr;
static FnCreateDevice g_origCreateDevice = nullptr;
static FnCreateDeviceContext g_origCreateDeviceContext = nullptr;
static FnCreateBitmapRT g_origCreateBitmapRT = nullptr;
static FnCreateBitmapFromWicRT g_origCreateBitmapFromWicRT = nullptr;
static FnCreateBitmapDC g_origCreateBitmapDC = nullptr;
static FnCreateBitmapFromWicDC g_origCreateBitmapFromWicDC = nullptr;
static FnClear g_origClear = nullptr;
static FnBeginDraw g_origBeginDraw = nullptr;
static FnDrawBitmapRT g_origDrawBitmapRT = nullptr;
static FnDrawImageDC g_origDrawImageDC = nullptr;
static FnDrawBitmapDC g_origDrawBitmapDC = nullptr;
static FnDrawText g_origDrawText = nullptr;
static FnDrawTextLayout g_origDrawTextLayout = nullptr;
static FnEndDraw g_origEndDraw = nullptr;

static std::atomic<bool> g_dwVtableHooked{false};
static std::atomic<bool> g_d2dFactoryHooked{false};
static std::atomic<bool> g_d2dDeviceHooked{false};
static std::atomic<bool> g_d2dRtHooked{false};
static std::atomic<bool> g_d2dDcExtraHooked{false};

static bool IsOpaqueCoverArt(const uint8_t* data, uint32_t w, uint32_t h, uint32_t pitch) {
    if (!data || w < 100 || h < 100 || w > 1200 || h > 1200 || pitch < w * 4) return false;
    if (std::abs((int)w - (int)h) > 24) return false;
    int opaqueCorners = 0;
    uint32_t pts[4][2] = { {4, 4}, {w - 5, 4}, {4, h - 5}, {w - 5, h - 5} };
    for (auto& pt : pts) {
        uint8_t a = data[(size_t)pt[1] * pitch + pt[0] * 4 + 3];
        if (a >= 245) opaqueCorners++;
    }
    return opaqueCorners >= 3;
}

static BitmapPalette SampleBgRaPalette(const uint8_t* data, uint32_t w, uint32_t h, uint32_t pitch) {
    BitmapPalette pal{
        D2D1::ColorF(0.08f, 0.08f, 0.18f, 1.0f),
        D2D1::ColorF(0.24f, 0.19f, 0.48f, 1.0f),
        D2D1::ColorF(0.55f, 0.44f, 0.92f, 1.0f)
    };
    if (!data || w < 16 || h < 16 || pitch < w * 4) return pal;

    double sumR = 0, sumG = 0, sumB = 0, sumW = 0;
    double bestSat = -1.0, accR = 0.55, accG = 0.44, accB = 0.92;
    uint32_t stepX = std::max(1u, w / 24u);
    uint32_t stepY = std::max(1u, h / 24u);

    for (uint32_t y = 0; y < h; y += stepY) {
        const uint8_t* row = data + (size_t)y * pitch;
        for (uint32_t x = 0; x < w; x += stepX) {
            double b = row[x * 4 + 0] / 255.0;
            double g = row[x * 4 + 1] / 255.0;
            double r = row[x * 4 + 2] / 255.0;
            double a = row[x * 4 + 3] / 255.0;
            if (a < 0.5) continue;
            double mx = std::max(r, std::max(g, b));
            double mn = std::min(r, std::min(g, b));
            double sat = mx > 0.02 ? (mx - mn) / mx : 0.0;
            double lum = 0.299 * r + 0.587 * g + 0.114 * b;
            if (lum < 0.05) continue;

            double wt = 0.35 + sat * 3.5 + (lum > 0.15 && lum < 0.85 ? 0.7 : 0.1);
            sumR += r * wt; sumG += g * wt; sumB += b * wt; sumW += wt;

            double score = sat * 2.4 + (lum > 0.22 && lum < 0.82 ? 0.5 : 0.0);
            if (score > bestSat) { bestSat = score; accR = r; accG = g; accB = b; }
        }
    }

    if (sumW > 0.01) {
        float mr = std::clamp((float)(sumR / sumW), 0.08f, 0.86f);
        float mg = std::clamp((float)(sumG / sumW), 0.08f, 0.86f);
        float mb = std::clamp((float)(sumB / sumW), 0.08f, 0.86f);
        pal.deep = D2D1::ColorF(std::clamp(mr * 0.28f, 0.04f, 0.26f), std::clamp(mg * 0.28f, 0.04f, 0.26f), std::clamp(mb * 0.32f, 0.05f, 0.30f), 1.0f);
        pal.mid  = D2D1::ColorF(std::clamp(mr * 0.65f, 0.12f, 0.62f), std::clamp(mg * 0.65f, 0.12f, 0.62f), std::clamp(mb * 0.68f, 0.14f, 0.65f), 1.0f);
        pal.accent = D2D1::ColorF(std::clamp((float)accR, 0.22f, 0.96f), std::clamp((float)accG, 0.22f, 0.96f), std::clamp((float)accB, 0.22f, 0.96f), 1.0f);
    }
    return pal;
}

static void SetLatestCoverFromSmtcPixels(const uint8_t* bgra, uint32_t w, uint32_t h) {
    if (!bgra || w < 32 || h < 32) return;
    BitmapPalette pal = SampleBgRaPalette(bgra, w, h, w * 4);
    std::lock_guard<std::mutex> lk(g_gfxMtx);
    g_latestCover.bgra.assign(bgra, bgra + (size_t)w * h * 4);
    g_latestCover.w = w;
    g_latestCover.h = h;
    g_latestCover.pal = pal;
    g_latestCover.fromSmtc = true;
    g_latestCover.version++;
}

static void RecordBitmapPixels(const void* srcData, D2D1_SIZE_U size, UINT32 pitch) {
    if (!srcData || size.width < 32 || size.height < 32) return;
    if (std::abs((int)size.width - (int)size.height) > 24) return;
    const uint8_t* bytes = (const uint8_t*)srcData;
    if (!IsOpaqueCoverArt(bytes, size.width, size.height, pitch)) return;

    BitmapPalette pal = SampleBgRaPalette(bytes, size.width, size.height, pitch);
    std::lock_guard<std::mutex> lk(g_gfxMtx);
    if (!g_latestCover.fromSmtc) {
        uint32_t dstPitch = size.width * 4;
        g_latestCover.bgra.resize((size_t)dstPitch * size.height);
        for (uint32_t y = 0; y < size.height; y++) {
            memcpy(g_latestCover.bgra.data() + (size_t)y * dstPitch, bytes + (size_t)y * pitch, dstPitch);
        }
        g_latestCover.w = size.width;
        g_latestCover.h = size.height;
        g_latestCover.pal = pal;
        g_latestCover.version++;
    }
}

static void RecordWicBitmapPixels(IWICBitmapSource* wic) {
    if (!wic) return;
    UINT w = 0, h = 0;
    if (FAILED(wic->GetSize(&w, &h)) || w < 100 || h < 100 || w > 1200 || h > 1200) return;
    if (std::abs((int)w - (int)h) > 24) return;
    WICPixelFormatGUID pf{};
    if (FAILED(wic->GetPixelFormat(&pf))) return;
    if (pf != GUID_WICPixelFormat32bppPBGRA && pf != GUID_WICPixelFormat32bppBGRA) return;
    UINT stride = w * 4;
    std::vector<uint8_t> buf((size_t)stride * h);
    if (SUCCEEDED(wic->CopyPixels(nullptr, stride, (UINT)buf.size(), buf.data()))) {
        RecordBitmapPixels(buf.data(), D2D1::SizeU(w, h), stride);
    }
}

static HRESULT STDMETHODCALLTYPE Hook_CreateBitmapRT(
    ID2D1RenderTarget* rt, D2D1_SIZE_U size, const void* srcData, UINT32 pitch,
    const D2D1_BITMAP_PROPERTIES* props, ID2D1Bitmap** bitmap)
{
    HRESULT hr = g_origCreateBitmapRT(rt, size, srcData, pitch, props, bitmap);
    if (SUCCEEDED(hr) && bitmap && *bitmap) RecordBitmapPixels(srcData, size, pitch);
    return hr;
}

static HRESULT STDMETHODCALLTYPE Hook_CreateBitmapFromWicRT(
    ID2D1RenderTarget* rt, IWICBitmapSource* wic, const D2D1_BITMAP_PROPERTIES* props, ID2D1Bitmap** bitmap)
{
    HRESULT hr = g_origCreateBitmapFromWicRT(rt, wic, props, bitmap);
    if (SUCCEEDED(hr) && bitmap && *bitmap) RecordWicBitmapPixels(wic);
    return hr;
}

static HRESULT STDMETHODCALLTYPE Hook_CreateBitmapDC(
    ID2D1DeviceContext* dc, D2D1_SIZE_U size, const void* srcData, UINT32 pitch,
    const D2D1_BITMAP_PROPERTIES1* props, ID2D1Bitmap1** bitmap)
{
    HRESULT hr = g_origCreateBitmapDC(dc, size, srcData, pitch, props, bitmap);
    if (SUCCEEDED(hr) && bitmap && *bitmap) RecordBitmapPixels(srcData, size, pitch);
    return hr;
}

static HRESULT STDMETHODCALLTYPE Hook_CreateBitmapFromWicDC(
    ID2D1DeviceContext* dc, IWICBitmapSource* wic, const D2D1_BITMAP_PROPERTIES1* props, ID2D1Bitmap1** bitmap)
{
    HRESULT hr = g_origCreateBitmapFromWicDC(dc, wic, props, bitmap);
    if (SUCCEEDED(hr) && bitmap && *bitmap) RecordWicBitmapPixels(wic);
    return hr;
}

static ID2D1Bitmap* EnsureLocalCoverBitmap(ID2D1RenderTarget* rt, BitmapPalette* outPal) {
    std::vector<uint8_t> pixelsCopy;
    uint32_t w = 0, h = 0;
    uint64_t ver = 0;
    BitmapPalette pal{};
    ID2D1Device* rtDev = GetRenderTargetDeviceAddRef(rt);

    {
        std::lock_guard<std::mutex> lk(g_gfxMtx);
        bool domainMatch = rtDev
            ? (g_cachedCoverDev == rtDev)
            : (g_cachedCoverDev == nullptr && g_cachedCoverRt == rt);
        if (g_latestCover.version > 0 &&
            domainMatch &&
            g_cachedCoverVer == g_latestCover.version &&
            g_cachedCoverBmp) {
            ID2D1Bitmap* existing = g_cachedCoverBmp;
            existing->AddRef();
            if (outPal) *outPal = g_cachedCoverPal;
            if (rtDev) rtDev->Release();
            return existing;
        }
        if (g_latestCover.version > 0 && !g_latestCover.bgra.empty()) {
            pixelsCopy = g_latestCover.bgra;
            w = g_latestCover.w;
            h = g_latestCover.h;
            ver = g_latestCover.version;
            pal = g_latestCover.pal;
        } else if (outPal) {
            *outPal = g_latestCover.pal;
        }
    }

    if (pixelsCopy.empty() || w == 0 || h == 0) {
        if (rtDev) rtDev->Release();
        return nullptr;
    }

    D2D1_BITMAP_PROPERTIES bp = D2D1::BitmapProperties(
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    ID2D1Bitmap* fresh = nullptr;
    if (SUCCEEDED(g_origCreateBitmapRT(rt, D2D1::SizeU(w, h), pixelsCopy.data(), w * 4, &bp, &fresh)) && fresh) {
        std::lock_guard<std::mutex> lk(g_gfxMtx);
        ReleaseCachedCoverBitmapLocked();
        g_cachedCoverDev = rtDev; // transfers ownership of AddRef'd rtDev
        g_cachedCoverRt = rt;
        g_cachedCoverBmp = fresh;
        g_cachedCoverBmp->AddRef();
        g_cachedCoverVer = ver;
        g_cachedCoverPal = pal;
        if (outPal) *outPal = pal;
        return fresh;
    }
    if (rtDev) rtDev->Release();
    return nullptr;
}

// ============================================================================
// SINGLE-PASS APPLE MUSIC SPLIT-SCREEN BACKDROP + LEFT ARTWORK + RIGHT KINETIC LYRICS
// ============================================================================
static void DrawSplitScreenBackdropAndArtwork(ID2D1RenderTarget* rt, const FontSettings& fcfg) {
    if (!rt) return;

    BitmapPalette pal{};
    ID2D1Bitmap* coverBmp = EnsureLocalCoverBitmap(rt, &pal);

    ID2D1Factory* rtFactory = nullptr;
    rt->GetFactory(&rtFactory);
    if (!rtFactory) { if (coverBmp) coverBmp->Release(); return; }

    D2D1_SIZE_F sz = rt->GetSize();
    D2D1_MATRIX_3X2_F savedXform;
    rt->GetTransform(&savedXform);
    rt->SetTransform(D2D1::Matrix3x2F::Identity());

    // 1. Single-pass full replacement: Clear() wipes Glass Dock's zoomed background buffer
    D2D1_COLOR_F clearCol = D2D1::ColorF(pal.deep.r * 0.45f, pal.deep.g * 0.45f, pal.deep.b * 0.55f, 1.0f);
    g_origClear(rt, &clearCol);

    ID2D1GradientStopCollection* bgStops = nullptr;
    D2D1_GRADIENT_STOP bgs[3] = {
        { 0.00f, D2D1::ColorF(pal.deep.r * 1.15f, pal.deep.g * 1.15f, pal.deep.b * 1.28f, 1.0f) },
        { 0.52f, D2D1::ColorF(pal.deep.r * 0.72f, pal.deep.g * 0.72f, pal.deep.b * 0.82f, 1.0f) },
        { 1.00f, D2D1::ColorF(pal.deep.r * 0.38f, pal.deep.g * 0.38f, pal.deep.b * 0.46f, 1.0f) }
    };
    if (SUCCEEDED(rt->CreateGradientStopCollection(bgs, 3, &bgStops)) && bgStops) {
        ID2D1LinearGradientBrush* lin = nullptr;
        if (SUCCEEDED(rt->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(D2D1::Point2F(0, 0), D2D1::Point2F(sz.width, sz.height)),
            bgStops, &lin)) && lin) {
            rt->FillRectangle(D2D1::RectF(0, 0, sz.width, sz.height), lin);
            lin->Release();
        }
        bgStops->Release();
    }

    auto drawBloom = [&](float bx, float by, float rx, float ry, D2D1_COLOR_F col) {
        ID2D1GradientStopCollection* st = nullptr;
        D2D1_GRADIENT_STOP gs[2] = { {0.0f, col}, {1.0f, D2D1::ColorF(col.r, col.g, col.b, 0.0f)} };
        if (SUCCEEDED(rt->CreateGradientStopCollection(gs, 2, &st)) && st) {
            ID2D1RadialGradientBrush* rb = nullptr;
            if (SUCCEEDED(rt->CreateRadialGradientBrush(
                D2D1::RadialGradientBrushProperties(D2D1::Point2F(bx, by), D2D1::Point2F(0, 0), rx, ry),
                st, &rb)) && rb) {
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(bx, by), rx, ry), rb);
                rb->Release();
            }
            st->Release();
        }
    };
    drawBloom(sz.width * 0.32f, sz.height * 0.48f, sz.width * 0.30f, sz.height * 0.46f,
        D2D1::ColorF(pal.mid.r, pal.mid.g, pal.mid.b, 0.42f));
    drawBloom(sz.width * 0.72f, sz.height * 0.46f, sz.width * 0.32f, sz.height * 0.48f,
        D2D1::ColorF(pal.accent.r, pal.accent.g, pal.accent.b, 0.20f));

    float pulse = 0.5f + 0.5f * std::sin((float)(GetTickCount64() % 6000) * (6.283185f / 6000.0f));
    ID2D1SolidColorBrush* edgeBrush = nullptr;
    if (SUCCEEDED(rt->CreateSolidColorBrush(
        D2D1::ColorF(pal.accent.r, pal.accent.g, pal.accent.b, 0.22f + pulse * 0.14f), &edgeBrush)) && edgeBrush) {
        rt->DrawRectangle(D2D1::RectF(3.0f, 3.0f, sz.width - 3.0f, sz.height - 3.0f), edgeBrush, 6.0f);
        edgeBrush->Release();
    }

    // 2. Left-of-center rounded-square album artwork (scales cleanly in DIPs)
    float coverSz = std::clamp(sz.height * 0.345f, 200.0f, 400.0f);
    float covX = sz.width * 0.224f;
    float covY = sz.height * 0.305f;
    float covCx = covX + coverSz * 0.5f;
    float covCy = covY + coverSz * 0.5f;
    float rad = std::clamp(coverSz * 0.085f, 18.0f, 34.0f);

    drawBloom(covCx, covCy + 10.0f, coverSz * 0.85f, coverSz * 0.85f,
        D2D1::ColorF(pal.accent.r, pal.accent.g, pal.accent.b, 0.34f));

    ID2D1SolidColorBrush* shBrush = nullptr;
    if (SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0.34f), &shBrush)) && shBrush) {
        D2D1_ROUNDED_RECT sr = D2D1::RoundedRect(
            D2D1::RectF(covX + 6.0f, covY + 16.0f, covX + coverSz - 6.0f, covY + coverSz + 18.0f), rad, rad);
        rt->FillRoundedRectangle(&sr, shBrush);
        shBrush->Release();
    }

    D2D1_ROUNDED_RECT coverRR = D2D1::RoundedRect(D2D1::RectF(covX, covY, covX + coverSz, covY + coverSz), rad, rad);
    if (coverBmp) {
        ID2D1RoundedRectangleGeometry* clipGeo = nullptr;
        if (SUCCEEDED(rtFactory->CreateRoundedRectangleGeometry(coverRR, &clipGeo)) && clipGeo) {
            ID2D1Layer* layer = nullptr;
            if (SUCCEEDED(rt->CreateLayer(&layer)) && layer) {
                rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), clipGeo), layer);
                D2D1_RECT_F dst = D2D1::RectF(covX, covY, covX + coverSz, covY + coverSz);
                g_origDrawBitmapRT(rt, coverBmp, &dst, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
                rt->PopLayer();
                layer->Release();
            }
            clipGeo->Release();
        }
    } else {
        ID2D1SolidColorBrush* phBrush = nullptr;
        if (SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(pal.mid.r, pal.mid.g, pal.mid.b, 0.55f), &phBrush)) && phBrush) {
            rt->FillRoundedRectangle(&coverRR, phBrush);
            phBrush->Release();
        }
    }

    ID2D1SolidColorBrush* rimBrush = nullptr;
    if (SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.24f), &rimBrush)) && rimBrush) {
        rt->DrawRoundedRectangle(coverRR, rimBrush, 1.4f);
        rimBrush->Release();
    }

    // Track Title & Artist centered under the rounded square
    std::wstring title, artist;
    {
        std::lock_guard<std::mutex> lk(g_lyrMtx);
        title = g_lyr.title;
        artist = g_lyr.artist;
    }
    if (g_dwriteFactory && !title.empty()) {
        float boxW = coverSz + 40.0f;
        float boxX = covCx - boxW * 0.5f;
        float titleSz = std::clamp(sz.height * 0.026f, 22.0f, 32.0f);
        float artistSz = std::clamp(sz.height * 0.017f, 15.0f, 22.0f);

        IDWriteTextFormat* tfTitle = nullptr;
        if (SUCCEEDED(g_origCreateTextFormat(g_dwriteFactory, fcfg.lyricsFont.c_str(), nullptr,
            DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
            titleSz, L"", &tfTitle)) && tfTitle) {
            IDWriteTextLayout* layT = nullptr;
            if (SUCCEEDED(g_origCreateTextLayout(g_dwriteFactory, title.c_str(), (UINT32)title.size(), tfTitle, boxW, 52.0f, &layT)) && layT) {
                if (ContainsArabic(title)) layT->SetReadingDirection(DWRITE_READING_DIRECTION_RIGHT_TO_LEFT);
                layT->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                layT->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                ID2D1SolidColorBrush* wh = nullptr;
                if (SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.96f), &wh)) && wh) {
                    g_origDrawTextLayout(rt, D2D1::Point2F(boxX, covY + coverSz + 18.0f), layT, wh, D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
                    wh->Release();
                }
                layT->Release();
            }
            tfTitle->Release();
        }
        if (!artist.empty()) {
            IDWriteTextFormat* tfArt = nullptr;
            if (SUCCEEDED(g_origCreateTextFormat(g_dwriteFactory, L"Segoe UI", nullptr,
                DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                artistSz, L"", &tfArt)) && tfArt) {
                IDWriteTextLayout* layA = nullptr;
                if (SUCCEEDED(g_origCreateTextLayout(g_dwriteFactory, artist.c_str(), (UINT32)artist.size(), tfArt, boxW, 34.0f, &layA)) && layA) {
                    if (ContainsArabic(artist)) layA->SetReadingDirection(DWRITE_READING_DIRECTION_RIGHT_TO_LEFT);
                    layA->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    layA->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                    ID2D1SolidColorBrush* sub = nullptr;
                    if (SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(0.86f, 0.88f, 0.96f, 0.72f), &sub)) && sub) {
                        g_origDrawTextLayout(rt, D2D1::Point2F(boxX, covY + coverSz + 58.0f), layA, sub, D2D1_DRAW_TEXT_OPTIONS_NONE);
                        sub->Release();
                    }
                    layA->Release();
                }
                tfArt->Release();
            }
        }
    }

    rt->SetTransform(savedXform);
    rtFactory->Release();
    if (coverBmp) coverBmp->Release();
}

static void DrawKineticRightColumnLyrics(ID2D1RenderTarget* rt, const FontSettings& fcfg) {
    if (!rt || !g_dwriteFactory) return;

    LiveLyricsState st;
    BitmapPalette pal{};
    {
        std::lock_guard<std::mutex> lk(g_lyrMtx);
        st = g_lyr;
    }
    {
        std::lock_guard<std::mutex> lk(g_gfxMtx);
        pal = g_latestCover.pal;
    }

    D2D1_SIZE_F sz = rt->GetSize();
    float colLeft = sz.width * 0.468f;
    float colRight = sz.width * 0.945f;
    float colW = colRight - colLeft;
    float colTop = sz.height * 0.22f;
    float colBottom = sz.height * 0.81f;
    float centerY = (colTop + colBottom) * 0.50f;

    D2D1_MATRIX_3X2_F savedXform;
    rt->GetTransform(&savedXform);
    rt->SetTransform(D2D1::Matrix3x2F::Identity());

    rt->PushAxisAlignedClip(D2D1::RectF(colLeft - 24.0f, colTop, colRight + 24.0f, colBottom), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

    if (st.lines.empty()) {
        std::wstring msg;
        if (st.loading) {
            msg = L"Finding synced lyrics...";
        } else if (!st.title.empty()) {
            msg = g_optFetchLyricsOnline.load(std::memory_order_relaxed)
                ? L"\u266A  No synced lyrics available"
                : L"\u266A  Online lyrics disabled";
        }
        if (!msg.empty()) {
            IDWriteTextFormat* tf = nullptr;
            if (SUCCEEDED(g_origCreateTextFormat(g_dwriteFactory, fcfg.lyricsFont.c_str(), nullptr,
                DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                28.0f, L"", &tf)) && tf) {
                IDWriteTextLayout* lay = nullptr;
                if (SUCCEEDED(g_origCreateTextLayout(g_dwriteFactory, msg.c_str(), (UINT32)msg.size(), tf, colW, 60.0f, &lay)) && lay) {
                    lay->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    ID2D1SolidColorBrush* br = nullptr;
                    if (SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(0.88f, 0.90f, 0.98f, 0.45f), &br)) && br) {
                        g_origDrawTextLayout(rt, D2D1::Point2F(colLeft, centerY - 22.0f), lay, br, D2D1_DRAW_TEXT_OPTIONS_NONE);
                        br->Release();
                    }
                    lay->Release();
                }
                tf->Release();
            }
        }
        rt->PopAxisAlignedClip();
        rt->SetTransform(savedXform);
        return;
    }

    int64_t posMs = ComputeInterpolatedPositionMs(st, g_optLyricsOffsetMs.load(std::memory_order_relaxed));
    int activeIdx = 0;
    if (st.isSynced) {
        activeIdx = -1;
        for (int i = 0; i < (int)st.lines.size(); i++) {
            if (posMs >= st.lines[i].timeMs) activeIdx = i;
            else break;
        }
        if (activeIdx < 0) activeIdx = 0;
    } else if (st.durationMs > 1000) {
        float frac = std::clamp((float)posMs / (float)st.durationMs, 0.0f, 0.999f);
        activeIdx = (int)(frac * (float)st.lines.size());
    }

    ULONGLONG now = GetTickCount64();
    float dt = (g_lyrAnim.lastFrameTick > 0) ? std::clamp((float)(now - g_lyrAnim.lastFrameTick) / 1000.0f, 0.004f, 0.08f) : 0.016f;
    g_lyrAnim.lastFrameTick = now;

    if (g_lyrAnim.trackKey != st.trackKey || g_lyrAnim.lineScale.size() != st.lines.size()) {
        g_lyrAnim.trackKey = st.trackKey;
        g_lyrAnim.smoothLineIdx = (float)activeIdx;
        g_lyrAnim.lineScale.assign(st.lines.size(), 0.86f);
        g_lyrAnim.lineAlpha.assign(st.lines.size(), 0.30f);
        if (activeIdx >= 0 && activeIdx < (int)st.lines.size()) {
            g_lyrAnim.lineScale[activeIdx] = 1.0f;
            g_lyrAnim.lineAlpha[activeIdx] = 1.0f;
        }
    }

    float scrollEase = 1.0f - std::exp(-7.5f * dt);
    g_lyrAnim.smoothLineIdx += ((float)activeIdx - g_lyrAnim.smoothLineIdx) * scrollEase;

    int rtlCount = 0;
    for (const auto& l : st.lines) if (l.isRtl) rtlCount++;
    bool mostlyRtl = (rtlCount * 2 >= (int)st.lines.size());

    float baseSize = g_optLyricsFontSize.load(std::memory_order_relaxed);
    float rowStep = baseSize * 2.25f;

    IDWriteTextFormat* tfActive = nullptr;
    IDWriteTextFormat* tfRegular = nullptr;
    g_origCreateTextFormat(g_dwriteFactory, fcfg.lyricsFont.c_str(), nullptr,
        DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, baseSize, L"", &tfActive);
    g_origCreateTextFormat(g_dwriteFactory, fcfg.lyricsFont.c_str(), nullptr,
        DWRITE_FONT_WEIGHT_MEDIUM, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, baseSize * 0.84f, L"", &tfRegular);

    int minDraw = std::max(0, activeIdx - 3);
    int maxDraw = std::min((int)st.lines.size() - 1, activeIdx + 4);

    for (int i = minDraw; i <= maxDraw; i++) {
        float dist = (float)i - g_lyrAnim.smoothLineIdx;
        float absDist = std::fabs(dist);

        float targetScale = (i == activeIdx) ? 1.08f : std::max(0.86f, 0.96f - absDist * 0.04f);
        float targetAlpha = (i == activeIdx) ? 1.00f
            : (absDist <= 1.2f ? (dist < 0 ? 0.44f : 0.56f)
            : (absDist <= 2.3f ? 0.24f : 0.10f));

        float paramEase = 1.0f - std::exp(-9.0f * dt);
        g_lyrAnim.lineScale[i] += (targetScale - g_lyrAnim.lineScale[i]) * paramEase;
        g_lyrAnim.lineAlpha[i] += (targetAlpha - g_lyrAnim.lineAlpha[i]) * paramEase;

        float sc = g_lyrAnim.lineScale[i];
        float al = g_lyrAnim.lineAlpha[i];
        float yPos = centerY + dist * rowStep - baseSize * 0.72f;
        if (yPos < colTop - rowStep || yPos > colBottom + rowStep) continue;

        const auto& ln = st.lines[i];
        IDWriteTextFormat* useTf = (i == activeIdx && tfActive) ? tfActive : (tfRegular ? tfRegular : tfActive);
        if (!useTf) continue;

        IDWriteTextLayout* lay = nullptr;
        if (SUCCEEDED(g_origCreateTextLayout(g_dwriteFactory, ln.text.c_str(), (UINT32)ln.text.size(), useTf, colW / sc, rowStep * 1.4f, &lay)) && lay) {
            bool lineRtl = ln.isRtl || mostlyRtl;
            lay->SetReadingDirection(lineRtl ? DWRITE_READING_DIRECTION_RIGHT_TO_LEFT : DWRITE_READING_DIRECTION_LEFT_TO_RIGHT);
            lay->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            lay->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);

            float pivotX = lineRtl ? colRight : colLeft;
            float pivotY = yPos + baseSize * 0.65f;
            rt->SetTransform(D2D1::Matrix3x2F::Scale(sc, sc, D2D1::Point2F(pivotX, pivotY)));
            float drawX = lineRtl ? (colRight - colW / sc) : colLeft;

            if (i == activeIdx) {
                ID2D1SolidColorBrush* glowBr = nullptr;
                if (SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(pal.accent.r * 0.85f + 0.15f, pal.accent.g * 0.85f + 0.15f, pal.accent.b * 0.85f + 0.15f, 0.22f * al), &glowBr)) && glowBr) {
                    const float offs[4][2] = { {-2.5f, 0}, {2.5f, 0}, {0, -2.5f}, {0, 2.5f} };
                    for (auto& o : offs) {
                        g_origDrawTextLayout(rt, D2D1::Point2F(drawX + o[0], yPos + o[1]), lay, glowBr, D2D1_DRAW_TEXT_OPTIONS_NONE);
                    }
                    glowBr->Release();
                }
            }

            ID2D1SolidColorBrush* textBr = nullptr;
            D2D1_COLOR_F tcol = (i == activeIdx)
                ? D2D1::ColorF(1.0f, 1.0f, 1.0f, al)
                : D2D1::ColorF(0.90f, 0.92f, 1.0f, al);
            if (SUCCEEDED(rt->CreateSolidColorBrush(tcol, &textBr)) && textBr) {
                g_origDrawTextLayout(rt, D2D1::Point2F(drawX, yPos), lay, textBr, D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
                textBr->Release();
            }
            lay->Release();
        }
    }

    rt->SetTransform(D2D1::Matrix3x2F::Identity());
    rt->PopAxisAlignedClip();

    if (!st.sourceLabel.empty()) {
        std::wstring badge = (st.isSynced ? L"Synced \u2022 " : L"Lyrics \u2022 ") + st.sourceLabel;
        IDWriteTextFormat* tfB = nullptr;
        if (SUCCEEDED(g_origCreateTextFormat(g_dwriteFactory, L"Segoe UI", nullptr,
            DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f, L"", &tfB)) && tfB) {
            IDWriteTextLayout* layB = nullptr;
            if (SUCCEEDED(g_origCreateTextLayout(g_dwriteFactory, badge.c_str(), (UINT32)badge.size(), tfB, 340.0f, 22.0f, &layB)) && layB) {
                layB->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                ID2D1SolidColorBrush* brB = nullptr;
                if (SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(0.85f, 0.88f, 0.98f, 0.34f), &brB)) && brB) {
                    g_origDrawTextLayout(rt, D2D1::Point2F(colRight - 340.0f, colBottom + 8.0f), layB, brB, D2D1_DRAW_TEXT_OPTIONS_NONE);
                    brB->Release();
                }
                layB->Release();
            }
            tfB->Release();
        }
    }

    if (tfActive) tfActive->Release();
    if (tfRegular) tfRegular->Release();
    rt->SetTransform(savedXform);
}

static bool TrySuppressFullscreenSceneBg(ID2D1RenderTarget* rt, float w, float h) {
    if (!g_optMusicSceneRevamp.load(std::memory_order_relaxed)) return false;
    if (!IsTrueFullscreenRenderTarget(rt) || !IsMusicSceneOpenWithoutVideo()) return false;
    D2D1_SIZE_F rtSz = rt->GetSize();
    return (w >= rtSz.width * 0.70f && h >= rtSz.height * 0.70f);
}

static void STDMETHODCALLTYPE Hook_DrawBitmapRT(
    ID2D1RenderTarget* rt, ID2D1Bitmap* bmp, const D2D1_RECT_F* dst,
    FLOAT opacity, D2D1_BITMAP_INTERPOLATION_MODE mode, const D2D1_RECT_F* src)
{
    if (bmp && g_optMusicSceneRevamp.load(std::memory_order_relaxed) &&
        IsTrueFullscreenRenderTarget(rt) && IsMusicSceneOpenWithoutVideo()) {
        D2D1_RECT_F lr = dst ? *dst : D2D1::RectF(0, 0, bmp->GetSize().width, bmp->GetSize().height);
        D2D1_MATRIX_3X2_F xf; rt->GetTransform(&xf);
        D2D1_POINT_2F p0 = TransformPt(xf, D2D1::Point2F(lr.left, lr.top));
        D2D1_POINT_2F p1 = TransformPt(xf, D2D1::Point2F(lr.right, lr.bottom));
        if (TrySuppressFullscreenSceneBg(rt, std::fabs(p1.x - p0.x), std::fabs(p1.y - p0.y))) return;
    }
    g_origDrawBitmapRT(rt, bmp, dst, opacity, mode, src);
}

static void STDMETHODCALLTYPE Hook_DrawBitmapDC(
    ID2D1DeviceContext* dc, ID2D1Bitmap* bmp, const D2D1_RECT_F* dst,
    FLOAT opacity, D2D1_INTERPOLATION_MODE mode, const D2D1_RECT_F* src, const D2D1_MATRIX_4X4_F* xform)
{
    if (bmp && g_optMusicSceneRevamp.load(std::memory_order_relaxed) &&
        IsTrueFullscreenRenderTarget(dc) && IsMusicSceneOpenWithoutVideo()) {
        D2D1_RECT_F lr = dst ? *dst : D2D1::RectF(0, 0, bmp->GetSize().width, bmp->GetSize().height);
        D2D1_MATRIX_3X2_F xf; dc->GetTransform(&xf);
        D2D1_POINT_2F p0 = TransformPt(xf, D2D1::Point2F(lr.left, lr.top));
        D2D1_POINT_2F p1 = TransformPt(xf, D2D1::Point2F(lr.right, lr.bottom));
        if (TrySuppressFullscreenSceneBg(dc, std::fabs(p1.x - p0.x), std::fabs(p1.y - p0.y))) return;
    }
    g_origDrawBitmapDC(dc, bmp, dst, opacity, mode, src, xform);
}

static void STDMETHODCALLTYPE Hook_DrawImageDC(
    ID2D1DeviceContext* dc, ID2D1Image* image, const D2D1_POINT_2F* targetOffset,
    const D2D1_RECT_F* imageRect, D2D1_INTERPOLATION_MODE interpMode, D2D1_COMPOSITE_MODE compMode)
{
    if (image && g_optMusicSceneRevamp.load(std::memory_order_relaxed) &&
        IsTrueFullscreenRenderTarget(dc) && IsMusicSceneOpenWithoutVideo()) {
        D2D1_RECT_F wb{};
        if (SUCCEEDED(dc->GetImageWorldBounds(image, &wb))) {
            if (TrySuppressFullscreenSceneBg(dc, wb.right - wb.left, wb.bottom - wb.top)) return;
        }
    }
    g_origDrawImageDC(dc, image, targetOffset, imageRect, interpMode, compMode);
}

static void STDMETHODCALLTYPE Hook_Clear(ID2D1RenderTarget* rt, const D2D1_COLOR_F* color) {
    if (g_optMusicSceneRevamp.load(std::memory_order_relaxed) &&
        IsTrueFullscreenRenderTarget(rt) && IsMusicSceneOpenWithoutVideo()) {
        {
            std::lock_guard<std::mutex> lk(g_gfxMtx);
            auto& fs = g_frames[rt];
            fs.rtUsesClear = true;
            fs.sceneRevampDrawnThisFrame = true;
        }
        FontSettings fcfg = GetFontSettingsCopy();
        DrawSplitScreenBackdropAndArtwork(rt, fcfg);
        return;
    }
    g_origClear(rt, color);
}

// ============================================================================
// DIRECTWRITE HOOKS: Clock Font + Layout Tracking
// ============================================================================
static HRESULT STDMETHODCALLTYPE Hook_CreateTextFormat(
    IDWriteFactory* self, const WCHAR* fontFamilyName, IDWriteFontCollection* fontCollection,
    DWRITE_FONT_WEIGHT weight, DWRITE_FONT_STYLE style, DWRITE_FONT_STRETCH stretch,
    FLOAT fontSize, const WCHAR* localeName, IDWriteTextFormat** textFormat)
{
    FontSettings fcfg;
    const WCHAR* useFont = fontFamilyName;
    // Target only Glass Dock's oversized Bahnschrift clock format (not smaller UI labels)
    if (g_optCustomClockFont.load(std::memory_order_relaxed) &&
        fontFamilyName && fontSize >= 48.0f && _wcsicmp(fontFamilyName, L"Bahnschrift") == 0) {
        fcfg = GetFontSettingsCopy();
        useFont = fcfg.clockFont.c_str();
        weight = fcfg.clockWeight;
        stretch = fcfg.clockStretch;
        fontSize *= g_optClockSizeScale.load(std::memory_order_relaxed);
    }
    return g_origCreateTextFormat(self, useFont, fontCollection, weight, style, stretch, fontSize, localeName, textFormat);
}

static HRESULT STDMETHODCALLTYPE Hook_CreateTextLayout(
    IDWriteFactory* self, const WCHAR* str, UINT32 len, IDWriteTextFormat* fmt,
    FLOAT maxW, FLOAT maxH, IDWriteTextLayout** layout)
{
    HRESULT hr = g_origCreateTextLayout(self, str, len, fmt, maxW, maxH, layout);
    if (SUCCEEDED(hr) && layout && *layout && str && len > 0 &&
        (g_optMusicSceneRevamp.load(std::memory_order_relaxed) || g_optCustomClockFont.load(std::memory_order_relaxed)) &&
        IsMusicSceneOpenWithoutVideo()) {
        std::wstring text(str, len);
        float sz = fmt ? fmt->GetFontSize() : 14.0f;
        std::lock_guard<std::mutex> lk(g_gfxMtx);
        if (g_layouts.size() > 2048) ClearLayoutsLocked();
        g_layouts[*layout] = LayoutMeta{ std::move(text), sz };
    }
    return hr;
}

static bool InterceptTextDraw(
    ID2D1RenderTarget* rt, const std::wstring& text,
    float fontSize, D2D1_POINT_2F origin, float boxH)
{
    bool revampOn = g_optMusicSceneRevamp.load(std::memory_order_relaxed);
    bool customClock = g_optCustomClockFont.load(std::memory_order_relaxed);
    if (!revampOn && !customClock) return false;
    if (!IsMusicSceneOpenWithoutVideo()) return false;

    D2D1_MATRIX_3X2_F xform;
    rt->GetTransform(&xform);
    D2D1_POINT_2F wp = TransformPt(xform, origin);
    float scale = std::max(std::fabs(xform._11), 0.1f);
    float effSize = fontSize * scale;

    // 0a. Suppress Glass Dock's built-in lyrics on the fullscreen Music Scene RT
    if (revampOn && IsTrueFullscreenRenderTarget(rt)) {
        D2D1_SIZE_F sz = rt->GetSize();
        if (wp.y >= sz.height * 0.28f && wp.y <= sz.height * 0.88f) {
            return true;
        }
    }

    // 0b. Intercept Glass Dock's giant squished clock on dedicated clock overlay or fullscreen RT
    if (customClock) {
        float scaleY = std::max(std::fabs(xform._22), scale);
        float effH = std::max(effSize, boxH * scaleY);
        if ((IsClockOverlayRenderTarget(rt) || IsTrueFullscreenRenderTarget(rt)) &&
            effH >= 10.0f && effH <= 36.0f && wp.y >= 0.0f && wp.y <= 140.0f) {
            std::lock_guard<std::mutex> lk(g_gfxMtx);
            auto& fs = g_frames[rt];
            float bot = wp.y + std::max(effH, boxH * scaleY);
            if (bot > fs.clockDateBottomY && bot < 160.0f) fs.clockDateBottomY = bot;
        }
        if (effH >= 58.0f) {
            std::lock_guard<std::mutex> lk(g_gfxMtx);
            auto& fs = g_frames[rt];
            fs.capturedSceneClock = true;
            if (text.find(L':') != std::wstring::npos && text.size() <= 10) {
                fs.sceneClockText = text;
            }
            return true;
        }
    }

    return false;
}

static void STDMETHODCALLTYPE Hook_BeginDraw(ID2D1RenderTarget* rt) {
    g_origBeginDraw(rt);
    bool rtUsesClear = false;
    {
        std::lock_guard<std::mutex> lk(g_gfxMtx);
        auto& fs = g_frames[rt];
        fs.sceneRevampDrawnThisFrame = false;
        fs.capturedSceneClock = false;
        fs.clockDateBottomY = 0.0f;
        fs.sceneClockText.clear();
        rtUsesClear = fs.rtUsesClear;
    }

    // Avoid drawing twice per frame on render targets that call Clear()
    if (!rtUsesClear && g_optMusicSceneRevamp.load(std::memory_order_relaxed) &&
        IsTrueFullscreenRenderTarget(rt) && IsMusicSceneOpenWithoutVideo()) {
        {
            std::lock_guard<std::mutex> lk(g_gfxMtx);
            g_frames[rt].sceneRevampDrawnThisFrame = true;
        }
        FontSettings fcfg = GetFontSettingsCopy();
        DrawSplitScreenBackdropAndArtwork(rt, fcfg);
    }
}

static void STDMETHODCALLTYPE Hook_DrawText(
    ID2D1RenderTarget* rt, const WCHAR* str, UINT32 len, IDWriteTextFormat* fmt,
    const D2D1_RECT_F* rect, ID2D1Brush* brush, D2D1_DRAW_TEXT_OPTIONS opts, DWRITE_MEASURING_MODE mode)
{
    if (str && len > 0 && rect && fmt) {
        std::wstring text(str, len);
        float sz = fmt->GetFontSize();
        float bh = rect->bottom - rect->top;
        if (InterceptTextDraw(rt, text, sz, D2D1::Point2F(rect->left, rect->top), bh)) {
            return;
        }
    }
    g_origDrawText(rt, str, len, fmt, rect, brush, opts, mode);
}

static void STDMETHODCALLTYPE Hook_DrawTextLayout(
    ID2D1RenderTarget* rt, D2D1_POINT_2F origin, IDWriteTextLayout* layout,
    ID2D1Brush* brush, D2D1_DRAW_TEXT_OPTIONS opts)
{
    if ((g_optMusicSceneRevamp.load(std::memory_order_relaxed) || g_optCustomClockFont.load(std::memory_order_relaxed)) &&
        IsMusicSceneOpenWithoutVideo()) {
        LayoutMeta meta;
        bool found = false;
        {
            std::lock_guard<std::mutex> lk(g_gfxMtx);
            auto it = g_layouts.find(layout);
            if (it != g_layouts.end()) {
                meta = it->second;
                found = true;
            }
        }

        if (found) {
            float bh = 0.0f;
            D2D1_POINT_2F adjOrigin = origin;
            DWRITE_TEXT_METRICS tm{};
            if (layout && SUCCEEDED(layout->GetMetrics(&tm))) {
                adjOrigin.x += tm.left;
                adjOrigin.y += tm.top;
                bh = tm.height;
            }
            if (InterceptTextDraw(rt, meta.text, meta.fontSize, adjOrigin, bh)) return;
        } else if (layout) {
            float bh = 0.0f;
            D2D1_POINT_2F adjOrigin = origin;
            DWRITE_TEXT_METRICS tm{};
            if (SUCCEEDED(layout->GetMetrics(&tm))) {
                adjOrigin.x += tm.left;
                adjOrigin.y += tm.top;
                bh = tm.height;
            }
            float layFontSz = 0.0f;
            layout->GetFontSize(0, &layFontSz);
            if (layFontSz <= 0.1f) layFontSz = static_cast<IDWriteTextFormat*>(layout)->GetFontSize();
            if (InterceptTextDraw(rt, L"", layFontSz, adjOrigin, bh)) {
                return;
            }
        }
    }

    g_origDrawTextLayout(rt, origin, layout, brush, opts);
}

static std::wstring FormatLocaleClockFallback() {
    SYSTEMTIME stNow{};
    GetLocalTime(&stNow);
    wchar_t tbuf[32]{};
    if (GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS | TIME_NOTIMEMARKER, &stNow, nullptr, tbuf, ARRAYSIZE(tbuf)) > 0) {
        return TrimW(tbuf);
    }
    swprintf_s(tbuf, L"%02d:%02d", (int)stNow.wHour, (int)stNow.wMinute);
    return tbuf;
}

static HRESULT STDMETHODCALLTYPE Hook_EndDraw(ID2D1RenderTarget* rt, D2D1_TAG* t1, D2D1_TAG* t2) {
    bool drewScene = false;
    bool capturedClock = false;
    float dateBottomY = 0.0f;
    std::wstring clockTextCopy;
    {
        std::lock_guard<std::mutex> lk(g_gfxMtx);
        auto it = g_frames.find(rt);
        if (it != g_frames.end()) {
            drewScene = it->second.sceneRevampDrawnThisFrame;
            capturedClock = it->second.capturedSceneClock;
            dateBottomY = it->second.clockDateBottomY;
            clockTextCopy = it->second.sceneClockText;
        }
    }

    bool customClock = g_optCustomClockFont.load(std::memory_order_relaxed);
    bool revampOn = g_optMusicSceneRevamp.load(std::memory_order_relaxed);
    FontSettings fcfg;
    if ((capturedClock && customClock) || (drewScene && revampOn)) {
        fcfg = GetFontSettingsCopy();
    }

    // 1. Render crisp, un-squished compact clock matching the Date font
    if (capturedClock && customClock && g_dwriteFactory) {
        if (clockTextCopy.empty()) {
            clockTextCopy = FormatLocaleClockFallback();
        }
        D2D1_SIZE_F sz = rt->GetSize();
        D2D1_MATRIX_3X2_F savedXf;
        rt->GetTransform(&savedXf);
        rt->SetTransform(D2D1::Matrix3x2F::Identity());

        float clkScale = g_optClockSizeScale.load(std::memory_order_relaxed);
        float clkSize = (IsClockOverlayRenderTarget(rt) ? 104.0f : std::clamp(sz.height * 0.095f, 64.0f, 114.0f)) * clkScale;
        float clkTop = (dateBottomY > 10.0f) ? (dateBottomY + 4.0f) : (IsClockOverlayRenderTarget(rt) ? 58.0f : sz.height * 0.072f);

        BitmapPalette clkPal{};
        {
            std::lock_guard<std::mutex> lk(g_gfxMtx);
            clkPal = g_latestCover.pal;
        }
        IDWriteTextFormat* tfClk = nullptr;
        if (SUCCEEDED(g_origCreateTextFormat(g_dwriteFactory, fcfg.clockFont.c_str(), nullptr,
            fcfg.clockWeight, DWRITE_FONT_STYLE_NORMAL, fcfg.clockStretch, clkSize, L"", &tfClk)) && tfClk) {
            IDWriteTextLayout* layC = nullptr;
            if (SUCCEEDED(g_origCreateTextLayout(g_dwriteFactory, clockTextCopy.c_str(), (UINT32)clockTextCopy.size(),
                tfClk, sz.width, clkSize * 1.45f, &layC)) && layC) {
                layC->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                layC->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);

                ID2D1SolidColorBrush* shBr = nullptr;
                if (SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.36f), &shBr)) && shBr) {
                    g_origDrawTextLayout(rt, D2D1::Point2F(0.0f, clkTop + 3.0f), layC, shBr, D2D1_DRAW_TEXT_OPTIONS_NONE);
                    shBr->Release();
                }
                D2D1_COLOR_F fg = D2D1::ColorF(
                    std::clamp(0.86f + clkPal.accent.r * 0.14f, 0.84f, 1.0f),
                    std::clamp(0.86f + clkPal.accent.g * 0.14f, 0.84f, 1.0f),
                    std::clamp(0.86f + clkPal.accent.b * 0.14f, 0.84f, 1.0f),
                    0.98f);
                ID2D1SolidColorBrush* fgBr = nullptr;
                if (SUCCEEDED(rt->CreateSolidColorBrush(fg, &fgBr)) && fgBr) {
                    g_origDrawTextLayout(rt, D2D1::Point2F(0.0f, clkTop), layC, fgBr, D2D1_DRAW_TEXT_OPTIONS_NONE);
                    fgBr->Release();
                }
                layC->Release();
            }
            tfClk->Release();
        }
        rt->SetTransform(savedXf);
    }

    // 2. Render reworked right-column Apple Music kinetic lyrics on the fullscreen Music Scene
    if (drewScene && revampOn) {
        DrawKineticRightColumnLyrics(rt, fcfg);
    }

    HRESULT hr = g_origEndDraw(rt, t1, t2);
    if (FAILED(hr) && hr == (HRESULT)D2DERR_RECREATE_TARGET) {
        ID2D1Device* rtDev = GetRenderTargetDeviceAddRef(rt);
        std::lock_guard<std::mutex> lk(g_gfxMtx);
        if (g_cachedCoverRt == rt || (rtDev && g_cachedCoverDev == rtDev)) {
            ReleaseCachedCoverBitmapLocked();
        }
        g_frames.erase(rt);
        if (rtDev) rtDev->Release();
    }
    return hr;
}

static void HookRenderTargetVtable(ID2D1RenderTarget* rt, bool isDeviceContext, bool applyNow) {
    if (!rt) return;
    void** vtbl = *(void***)rt;
    bool needApply = false;
    if (!g_d2dRtHooked.exchange(true)) {
        WindhawkUtils::SetFunctionHook((FnCreateBitmapRT)vtbl[4],        Hook_CreateBitmapRT,        &g_origCreateBitmapRT);
        WindhawkUtils::SetFunctionHook((FnCreateBitmapFromWicRT)vtbl[5], Hook_CreateBitmapFromWicRT, &g_origCreateBitmapFromWicRT);
        WindhawkUtils::SetFunctionHook((FnDrawBitmapRT)vtbl[26],         Hook_DrawBitmapRT,          &g_origDrawBitmapRT);
        WindhawkUtils::SetFunctionHook((FnDrawText)vtbl[27],             Hook_DrawText,              &g_origDrawText);
        WindhawkUtils::SetFunctionHook((FnDrawTextLayout)vtbl[28],       Hook_DrawTextLayout,        &g_origDrawTextLayout);
        WindhawkUtils::SetFunctionHook((FnClear)vtbl[47],                Hook_Clear,                 &g_origClear);
        WindhawkUtils::SetFunctionHook((FnBeginDraw)vtbl[48],            Hook_BeginDraw,             &g_origBeginDraw);
        WindhawkUtils::SetFunctionHook((FnEndDraw)vtbl[49],              Hook_EndDraw,               &g_origEndDraw);
        needApply = true;
    }
    if (isDeviceContext && !g_d2dDcExtraHooked.exchange(true)) {
        WindhawkUtils::SetFunctionHook((FnCreateBitmapDC)vtbl[57],        Hook_CreateBitmapDC,        &g_origCreateBitmapDC);
        WindhawkUtils::SetFunctionHook((FnCreateBitmapFromWicDC)vtbl[58], Hook_CreateBitmapFromWicDC, &g_origCreateBitmapFromWicDC);
        WindhawkUtils::SetFunctionHook((FnDrawImageDC)vtbl[83],           Hook_DrawImageDC,           &g_origDrawImageDC);
        WindhawkUtils::SetFunctionHook((FnDrawBitmapDC)vtbl[85],          Hook_DrawBitmapDC,          &g_origDrawBitmapDC);
        needApply = true;
    }
    if (needApply && applyNow) Wh_ApplyHookOperations();
}

static HRESULT STDMETHODCALLTYPE Hook_CreateDxgiSurfaceRT(
    ID2D1Factory* self, IDXGISurface* surf, const D2D1_RENDER_TARGET_PROPERTIES* props, ID2D1RenderTarget** rt)
{
    HRESULT hr = g_origCreateDxgiRT(self, surf, props, rt);
    if (SUCCEEDED(hr) && rt && *rt) HookRenderTargetVtable(*rt, false, true);
    return hr;
}

static HRESULT STDMETHODCALLTYPE Hook_CreateDeviceContext(
    ID2D1Device* self, D2D1_DEVICE_CONTEXT_OPTIONS opts, ID2D1DeviceContext** dc)
{
    HRESULT hr = g_origCreateDeviceContext(self, opts, dc);
    if (SUCCEEDED(hr) && dc && *dc) HookRenderTargetVtable(*dc, true, true);
    return hr;
}

static HRESULT STDMETHODCALLTYPE Hook_CreateDevice(
    ID2D1Factory1* self, IDXGIDevice* dxgiDev, ID2D1Device** d2dDev)
{
    HRESULT hr = g_origCreateDevice(self, dxgiDev, d2dDev);
    if (SUCCEEDED(hr) && d2dDev && *d2dDev && !g_d2dDeviceHooked.exchange(true)) {
        void** vtbl = *(void***)(*d2dDev);
        WindhawkUtils::SetFunctionHook((FnCreateDeviceContext)vtbl[4], Hook_CreateDeviceContext, &g_origCreateDeviceContext);
        Wh_ApplyHookOperations();
    }
    return hr;
}

static HRESULT WINAPI Hook_DWriteCreateFactory(DWRITE_FACTORY_TYPE type, REFIID iid, IUnknown** factory) {
    HRESULT hr = g_origDWriteCreateFactory(type, iid, factory);
    if (SUCCEEDED(hr) && factory && *factory) {
        g_dwriteFactory = (IDWriteFactory*)(*factory);
        if (!g_dwVtableHooked.exchange(true)) {
            void** vtbl = *(void***)(*factory);
            WindhawkUtils::SetFunctionHook((FnCreateTextFormat)vtbl[15], Hook_CreateTextFormat, &g_origCreateTextFormat);
            WindhawkUtils::SetFunctionHook((FnCreateTextLayout)vtbl[18], Hook_CreateTextLayout, &g_origCreateTextLayout);
            Wh_ApplyHookOperations();
        }
    }
    return hr;
}

static HRESULT WINAPI Hook_D2D1CreateFactory(D2D1_FACTORY_TYPE type, REFIID iid, const D2D1_FACTORY_OPTIONS* opts, void** factory) {
    HRESULT hr = g_origD2D1CreateFactory(type, iid, opts, factory);
    if (SUCCEEDED(hr) && factory && *factory) {
        if (!g_d2dFactoryHooked.exchange(true)) {
            void** vtbl = *(void***)(*factory);
            WindhawkUtils::SetFunctionHook((FnCreateDxgiSurfaceRT)vtbl[15], Hook_CreateDxgiSurfaceRT, &g_origCreateDxgiRT);
            ID2D1Factory1* f1 = nullptr;
            if (SUCCEEDED(((IUnknown*)(*factory))->QueryInterface(__uuidof(ID2D1Factory1), (void**)&f1)) && f1) {
                void** vtbl1 = *(void***)f1;
                WindhawkUtils::SetFunctionHook((FnCreateDevice)vtbl1[17], Hook_CreateDevice, &g_origCreateDevice);
                f1->Release();
            }
            Wh_ApplyHookOperations();
        }
    }
    return hr;
}

static void ProbeD2D1DeviceContextVtable() {
    ID2D1Factory1* f1 = nullptr;
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1), nullptr, (void**)&f1)) || !f1) return;

    ID3D11Device* d3dDev = nullptr;
    D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0;
    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, &d3dDev, &fl, nullptr);
    if (FAILED(hr) || !d3dDev) {
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, &d3dDev, &fl, nullptr);
    }
    if (SUCCEEDED(hr) && d3dDev) {
        IDXGIDevice* dxgiDev = nullptr;
        if (SUCCEEDED(d3dDev->QueryInterface(__uuidof(IDXGIDevice), (void**)&dxgiDev)) && dxgiDev) {
            ID2D1Device* d2dDev = nullptr;
            if (SUCCEEDED(f1->CreateDevice(dxgiDev, &d2dDev)) && d2dDev) {
                ID2D1DeviceContext* dc = nullptr;
                if (SUCCEEDED(d2dDev->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &dc)) && dc) {
                    HookRenderTargetVtable(dc, true, false);
                    dc->Release();
                }
                d2dDev->Release();
            }
            dxgiDev->Release();
        }
        d3dDev->Release();
    }
    f1->Release();
}

static IDWriteFactory* g_ownedDwriteFactory = nullptr;

// ============================================================================
// WINDHAWK LIFECYCLE
// ============================================================================
BOOL Wh_ModInit() {
    const wchar_t* cmd = GetCommandLineW();
    if (cmd && wcsstr(cmd, L"--garde") != nullptr) return FALSE;

    g_msgDispatchGdMouse = RegisterWindowMessageW(L"GlassDockEnhancements_DispatchMouseMove");

    LoadSettings();
    ApplySmoothAnimationsMode(g_optSmoothAnimations.load(std::memory_order_relaxed));

    IUnknown* tmpDw = nullptr;
    if (SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), &tmpDw)) && tmpDw) {
        g_dwriteFactory = (IDWriteFactory*)tmpDw;
        g_ownedDwriteFactory = g_dwriteFactory;
        if (!g_dwVtableHooked.exchange(true)) {
            void** vtbl = *(void***)tmpDw;
            WindhawkUtils::SetFunctionHook((FnCreateTextFormat)vtbl[15], Hook_CreateTextFormat, &g_origCreateTextFormat);
            WindhawkUtils::SetFunctionHook((FnCreateTextLayout)vtbl[18], Hook_CreateTextLayout, &g_origCreateTextLayout);
        }
    }
    ProbeD2D1DeviceContextVtable();

    WindhawkUtils::SetFunctionHook(DWriteCreateFactory, Hook_DWriteCreateFactory, &g_origDWriteCreateFactory);
    FnD2D1CreateFactory pD2DCreate = &D2D1CreateFactory;
    WindhawkUtils::SetFunctionHook(pD2DCreate, Hook_D2D1CreateFactory, &g_origD2D1CreateFactory);
    WindhawkUtils::SetFunctionHook(SetWindowPos, Hook_SetWindowPos, &g_origSetWindowPos);
    WindhawkUtils::SetFunctionHook(SetWindowsHookExW, Hook_SetWindowsHookExW, &g_origSetWindowsHookExW);
    WindhawkUtils::SetFunctionHook(WinHttpConnect, Hook_WinHttpConnect, &g_origWinHttpConnect);
    WindhawkUtils::SetFunctionHook(SetTimer, Hook_SetTimer, &g_origSetTimer);
    WindhawkUtils::SetFunctionHook(Sleep, Hook_Sleep, &g_origSleep);

    g_smtcStop.store(false, std::memory_order_relaxed);
    g_smtcStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_smtcWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_lyricsFetchWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_lyricsFetchThread = CreateThread(nullptr, 0, LyricsFetchWorkerThread, nullptr, 0, nullptr);
    g_smtcThread = CreateThread(nullptr, 0, SmtcLyricsWorkerThread, nullptr, 0, nullptr);

    if (NeedsMouseHookThread()) {
        EnsureMouseThreadRunning(true);
    }

    Wh_Log(L"Glass Dock Enhancements v1.0 initialized");
    return TRUE;
}

void Wh_ModUninit() {
    g_smtcStop.store(true, std::memory_order_relaxed);
    if (g_smtcStopEvent) SetEvent(g_smtcStopEvent);
    if (g_smtcWakeEvent) SetEvent(g_smtcWakeEvent);
    if (g_lyricsFetchWakeEvent) SetEvent(g_lyricsFetchWakeEvent);
    AbortPendingHttpRequest();

    if (g_lyricsFetchThread) {
        WaitForSingleObject(g_lyricsFetchThread, INFINITE);
        CloseHandle(g_lyricsFetchThread);
        g_lyricsFetchThread = nullptr;
    }
    if (g_smtcThread) {
        WaitForSingleObject(g_smtcThread, INFINITE);
        CloseHandle(g_smtcThread);
        g_smtcThread = nullptr;
    }

    EnsureMouseThreadRunning(false);

    if (g_smtcStopEvent) { CloseHandle(g_smtcStopEvent); g_smtcStopEvent = nullptr; }
    if (g_smtcWakeEvent) { CloseHandle(g_smtcWakeEvent); g_smtcWakeEvent = nullptr; }
    if (g_lyricsFetchWakeEvent) { CloseHandle(g_lyricsFetchWakeEvent); g_lyricsFetchWakeEvent = nullptr; }
    if (g_mouseQueueReadyEvent) { CloseHandle(g_mouseQueueReadyEvent); g_mouseQueueReadyEvent = nullptr; }

    HWND hSub = g_gdSubclassedHwnd.exchange(nullptr);
    if (hSub && IsWindow(hSub)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hSub, GdMouseDispatchSubclassProc);
    }

    ApplySmoothAnimationsMode(false);
    RestoreDockPositionImmediately(true);

    std::lock_guard<std::mutex> lk(g_gfxMtx);
    ReleaseCachedCoverBitmapLocked();
    g_frames.clear();
    ClearLayoutsLocked();
    g_latestCover.bgra.clear();
    if (g_ownedDwriteFactory) {
        if (g_dwriteFactory == g_ownedDwriteFactory) g_dwriteFactory = nullptr;
        g_ownedDwriteFactory->Release();
        g_ownedDwriteFactory = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    ApplySmoothAnimationsMode(g_optSmoothAnimations.load(std::memory_order_relaxed));
    EnsureMouseThreadRunning(NeedsMouseHookThread());
    if (g_optMusicSceneRevamp.load(std::memory_order_relaxed) && g_smtcWakeEvent) {
        RefreshSceneWindowStateNow();
        SetEvent(g_smtcWakeEvent);
    }
    if (!g_optAutoHideDock.load(std::memory_order_relaxed)) {
        RestoreDockPositionImmediately(false);
    }
}
