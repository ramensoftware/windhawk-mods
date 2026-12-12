// ==WindhawkMod==
// @id              dynamic-island-lyrics
// @name            Dynamic Island with Lyrics
// @description     A notch-style media island at the top of the screen: hover for a mini player, click for synced lyrics
// @version         1.0.0
// @author          NanonaskdiopADHIPUASHBD
// @github          https://github.com/NanonaskdiopADHIPUASHBD
// @include         explorer.exe
// @compilerOptions -lgdiplus -lgdi32 -lshcore -lole32 -loleaut32 -lruntimeobject -ldwmapi -luser32 -lwinhttp
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dynamic Island with Lyrics

A small black "island" docked at the top-center of the primary screen.

* **Idle:** a small pill (can be hidden in the settings).
* **Media playing:** the pill shows the album art and an animated equalizer.
* **Hover:** it expands into a mini player with art, title, artist, a seekable progress bar and previous / play-pause / next buttons.
* **Click:** it expands further into a synchronized lyrics view. The active line is highlighted, the others fade and blur, and the list scrolls with the song. Click a line to jump to it, scroll with the mouse wheel, click the header to collapse.

It works with any player that reports to Windows media controls (Spotify, Apple Music for Windows, browsers, and so on).

## Network access
When "Download synced lyrics" is on, the mod sends the current track title, artist, album and duration over HTTPS to [lrclib.net](https://lrclib.net) to look up lyrics. Nothing else is sent. Turn the setting off to disable all network access.

## Notes
* The mod runs inside `explorer.exe` and draws its own always-on-top window.
* The island appears on the primary monitor.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- scale: 100
  $name: Size (%)
  $description: 50 - 250
- hoverExpand: true
  $name: Expand to mini player on hover
  $description: If off, click the pill to open the mini player
- showIdlePill: true
  $name: Show small pill when nothing is playing
- autoCollapse: false
  $name: Collapse lyrics when the mouse leaves
  $description: Off = lyrics stay open until you click the header again
- fetchLyrics: true
  $name: Download synced lyrics (lrclib.net)
  $description: Sends track title / artist / album / duration to lrclib.net
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <shcore.h>
#include <winhttp.h>
#include <objidl.h>
#include <gdiplus.h>
#undef GetCurrentTime
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <atomic>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cwchar>

namespace wmc = winrt::Windows::Media::Control;
using Gdiplus::REAL;

// ================================================================ settings
struct {
    int scale = 100;
    bool hover = true, idlePill = true, autoCollapse = false, fetchLyrics = true;
} S;

static void LoadSettings() {
    S.scale = std::clamp((int)Wh_GetIntSetting(L"scale"), 50, 250);
    S.hover = Wh_GetIntSetting(L"hoverExpand") != 0;
    S.idlePill = Wh_GetIntSetting(L"showIdlePill") != 0;
    S.autoCollapse = Wh_GetIntSetting(L"autoCollapse") != 0;
    S.fetchLyrics = Wh_GetIntSetting(L"fetchLyrics") != 0;
}

// ================================================================ globals
static std::atomic<bool> g_quit{false};
static HANDLE g_uiThread = nullptr, g_mediaThread = nullptr, g_lyrThread = nullptr,
              g_lyrEvent = nullptr;
static HWND g_hwnd = nullptr;
static ULONG_PTR g_gdip = 0;
static CRITICAL_SECTION g_cs;

struct Line {
    double t;
    std::wstring text;
};
struct Lyrics {
    std::wstring key;
    int status = 0;
    bool synced = false;
    std::vector<Line> lines;
}; // status 0 loading, 1 synced, 2 plain, 3 none
struct Job {
    std::wstring key, title, artist, album;
    double dur = 0;
    bool pending = false;
};

struct MediaState {
    bool has = false, playing = false;
    std::wstring title, artist, album, key;
    double pos = 0, dur = 0;
    ULONGLONG stamp = 0;
    Gdiplus::Bitmap* art = nullptr;
    BYTE ar = 90, ag = 90, ab = 110; // accent color from artwork
} g_m;
static Lyrics g_lyr;
static Job g_job;
static wmc::GlobalSystemMediaTransportControlsSession g_session{nullptr};

// ================================================================ small helpers
static std::wstring U8(const std::string& s) {
    if (s.empty())
        return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n);
    return w;
}
static void AppendUtf8(std::string& o, unsigned cp) {
    if (cp < 0x80)
        o += (char)cp;
    else if (cp < 0x800) {
        o += (char)(0xC0 | (cp >> 6));
        o += (char)(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        o += (char)(0xE0 | (cp >> 12));
        o += (char)(0x80 | ((cp >> 6) & 0x3F));
        o += (char)(0x80 | (cp & 0x3F));
    } else {
        o += (char)(0xF0 | (cp >> 18));
        o += (char)(0x80 | ((cp >> 12) & 0x3F));
        o += (char)(0x80 | ((cp >> 6) & 0x3F));
        o += (char)(0x80 | (cp & 0x3F));
    }
}
static std::wstring UrlEnc(const std::wstring& w) {
    if (w.empty())
        return L"";
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string u(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &u[0], n, nullptr, nullptr);
    std::wstring o;
    for (unsigned char c : u) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~')
            o += (wchar_t)c;
        else {
            wchar_t b[4];
            swprintf(b, 4, L"%%%02X", c);
            o += b;
        }
    }
    return o;
}

// ================================================================ lyrics (lrclib.net)
static std::string HttpGet(const wchar_t* host, const std::wstring& path) {
    std::string out;
    HINTERNET s = WinHttpOpen(L"DynamicIslandMod/2.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, nullptr,
                              nullptr, 0);
    if (!s)
        return out;
    WinHttpSetTimeouts(s, 3000, 3000, 4000, 4000);
    HINTERNET c = WinHttpConnect(s, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET r = c ? WinHttpOpenRequest(c, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER,
                                         WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE)
                    : nullptr;
    if (r &&
        WinHttpSendRequest(r, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(r, nullptr)) {
        DWORD code = 0, sz = sizeof(code);
        WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &code, &sz, WINHTTP_NO_HEADER_INDEX);
        if (code == 200) {
            DWORD avail = 0;
            while (WinHttpQueryDataAvailable(r, &avail) && avail) {
                std::string buf(avail, 0);
                DWORD rd = 0;
                if (!WinHttpReadData(r, &buf[0], avail, &rd) || !rd)
                    break;
                out.append(buf, 0, rd);
            }
        }
    }
    if (r)
        WinHttpCloseHandle(r);
    if (c)
        WinHttpCloseHandle(c);
    WinHttpCloseHandle(s);
    return out;
}

// finds the first non-null string value for "key" (works for an object or an array of objects)
static bool JsonStr(const std::string& j, const char* key, std::wstring& out) {
    std::string k = std::string("\"") + key + "\":";
    size_t pos = 0;
    while ((pos = j.find(k, pos)) != std::string::npos) {
        size_t p = pos + k.size();
        pos = p;
        while (p < j.size() && j[p] == ' ')
            p++;
        if (p >= j.size() || j[p] != '"')
            continue;
        p++;
        std::string u;
        while (p < j.size() && j[p] != '"') {
            char c = j[p++];
            if (c == '\\' && p < j.size()) {
                char e = j[p++];
                switch (e) {
                case 'n':
                    u += '\n';
                    break;
                case 't':
                    u += '\t';
                    break;
                case 'r':
                    break;
                case 'u': {
                    unsigned cp = (unsigned)strtoul(j.substr(p, 4).c_str(), nullptr, 16);
                    p += 4;
                    if (cp >= 0xD800 && cp < 0xDC00 && p + 6 <= j.size() && j[p] == '\\' &&
                        j[p + 1] == 'u') {
                        unsigned lo = (unsigned)strtoul(j.substr(p + 2, 4).c_str(), nullptr, 16);
                        if (lo >= 0xDC00 && lo < 0xE000) {
                            cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                            p += 6;
                        }
                    }
                    AppendUtf8(u, cp);
                    break;
                }
                default:
                    u += e;
                    break; // \" \\ \/
                }
            } else
                u += c;
        }
        out = U8(u);
        if (!out.empty())
            return true;
    }
    return false;
}

static void ParseLrc(const std::wstring& txt, std::vector<Line>& out) {
    size_t i = 0;
    while (i <= txt.size()) {
        size_t e = txt.find(L'\n', i);
        if (e == std::wstring::npos)
            e = txt.size();
        std::wstring ln = txt.substr(i, e - i);
        i = e + 1;
        std::vector<double> ts;
        size_t p = 0;
        bool bad = false;
        while (p < ln.size() && ln[p] == L'[') {
            size_t q = ln.find(L']', p);
            if (q == std::wstring::npos) {
                bad = true;
                break;
            }
            int mm = 0;
            double ss = 0;
            if (swscanf(ln.c_str() + p + 1, L"%d:%lf", &mm, &ss) == 2)
                ts.push_back(mm * 60.0 + ss);
            else {
                bad = true;
                break;
            } // metadata tag like [ar:...]
            p = q + 1;
        }
        if (bad || ts.empty())
            continue;
        std::wstring tx = ln.substr(p);
        while (!tx.empty() && (tx.back() == L'\r' || tx.back() == L' '))
            tx.pop_back();
        size_t s = 0;
        while (s < tx.size() && tx[s] == L' ')
            s++;
        tx = tx.substr(s);
        if (tx.empty())
            continue;
        for (double t : ts)
            out.push_back({t, tx});
    }
    std::stable_sort(out.begin(), out.end(), [](const Line& a, const Line& b) {
        return a.t < b.t;
    });
}

static void FetchLyrics(const Job& j, Lyrics& out) {
    wchar_t dur[32];
    swprintf(dur, 32, L"%d", (int)std::lround(j.dur));
    std::wstring p1 = L"/api/get?track_name=" + UrlEnc(j.title) + L"&artist_name=" +
                      UrlEnc(j.artist) + L"&album_name=" + UrlEnc(j.album) + L"&duration=" + dur;
    std::string body = HttpGet(L"lrclib.net", p1);
    std::wstring synced, plain;
    JsonStr(body, "syncedLyrics", synced);
    JsonStr(body, "plainLyrics", plain);
    if (synced.empty() && plain.empty() && !g_quit) {
        body = HttpGet(L"lrclib.net", L"/api/search?track_name=" + UrlEnc(j.title) +
                                          L"&artist_name=" + UrlEnc(j.artist));
        JsonStr(body, "syncedLyrics", synced);
        JsonStr(body, "plainLyrics", plain);
    }
    if (!synced.empty()) {
        ParseLrc(synced, out.lines);
        if (!out.lines.empty()) {
            out.synced = true;
            out.status = 1;
            return;
        }
    }
    if (!plain.empty()) {
        size_t i = 0;
        while (i <= plain.size()) {
            size_t e = plain.find(L'\n', i);
            if (e == std::wstring::npos)
                e = plain.size();
            std::wstring ln = plain.substr(i, e - i);
            i = e + 1;
            while (!ln.empty() && (ln.back() == L'\r' || ln.back() == L' '))
                ln.pop_back();
            if (!ln.empty())
                out.lines.push_back({-1.0, ln});
        }
        if (!out.lines.empty())
            out.status = 2;
    }
}

static DWORD WINAPI LyricsThread(LPVOID) {
    while (!g_quit) {
        WaitForSingleObject(g_lyrEvent, 500);
        if (g_quit)
            break;
        Job j;
        bool have = false;
        EnterCriticalSection(&g_cs);
        if (g_job.pending) {
            j = g_job;
            g_job.pending = false;
            have = true;
        }
        LeaveCriticalSection(&g_cs);
        if (!have)
            continue;
        Lyrics res;
        res.key = j.key;
        res.status = 3;
        try {
            FetchLyrics(j, res);
        } catch (...) {
        }
        EnterCriticalSection(&g_cs);
        if (g_lyr.key == j.key)
            g_lyr = std::move(res);
        LeaveCriticalSection(&g_cs);
    }
    return 0;
}

// ================================================================ media (SMTC)
static void ComputeAccent(Gdiplus::Bitmap* b, BYTE& R, BYTE& G, BYTE& B) {
    Gdiplus::BitmapData d;
    Gdiplus::Rect rc(0, 0, (INT)b->GetWidth(), (INT)b->GetHeight());
    if (b->LockBits(&rc, Gdiplus::ImageLockModeRead, PixelFormat32bppPARGB, &d) != Gdiplus::Ok)
        return;
    double sr = 0, sg = 0, sb = 0, sw_ = 0;
    for (UINT y = 0; y < b->GetHeight(); y += 4)
        for (UINT x = 0; x < b->GetWidth(); x += 4) {
            BYTE* p = (BYTE*)d.Scan0 + y * d.Stride + x * 4;
            double bb = p[0], gg = p[1], rr = p[2];
            double mx = std::max({rr, gg, bb}), mn = std::min({rr, gg, bb});
            double sat = mx > 0 ? (mx - mn) / mx : 0;
            double wgt = sat * sat * (mx / 255.0) + 0.01;
            sr += rr * wgt;
            sg += gg * wgt;
            sb += bb * wgt;
            sw_ += wgt;
        }
    b->UnlockBits(&d);
    if (sw_ <= 0)
        return;
    double r = sr / sw_, g = sg / sw_, bl = sb / sw_;
    double mx = std::max({r, g, bl});
    if (mx > 1 && mx < 150) {
        double f = std::min(2.5, 150.0 / mx);
        r *= f;
        g *= f;
        bl *= f;
    }
    R = (BYTE)std::min(255.0, r);
    G = (BYTE)std::min(255.0, g);
    B = (BYTE)std::min(255.0, bl);
}

static Gdiplus::Bitmap*
LoadThumb(const wmc::GlobalSystemMediaTransportControlsSessionMediaProperties& p, BYTE& R, BYTE& G,
          BYTE& B) {
    try {
        auto ref = p.Thumbnail();
        if (!ref)
            return nullptr;
        auto stream = ref.OpenReadAsync().get();
        IStream* is = nullptr;
        if (FAILED(
                CreateStreamOverRandomAccessStream(winrt::get_unknown(stream), IID_PPV_ARGS(&is))))
            return nullptr;
        Gdiplus::Bitmap* out = nullptr;
        {
            Gdiplus::Bitmap src(is);
            if (src.GetLastStatus() == Gdiplus::Ok && src.GetWidth() > 0) {
                const int N = 160;
                out = new Gdiplus::Bitmap(N, N, PixelFormat32bppPARGB);
                Gdiplus::Graphics g(out);
                g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
                UINT w = src.GetWidth(), h = src.GetHeight(), m = std::min(w, h);
                g.DrawImage(&src, Gdiplus::RectF(0, 0, (REAL)N, (REAL)N), (REAL)((w - m) / 2),
                            (REAL)((h - m) / 2), (REAL)m, (REAL)m, Gdiplus::UnitPixel);
            }
        }
        is->Release();
        if (out)
            ComputeAccent(out, R, G, B);
        return out;
    } catch (...) {
        return nullptr;
    }
}

static void PollMedia(const wmc::GlobalSystemMediaTransportControlsSessionManager& mgr) {
    auto s = mgr.GetCurrentSession();
    EnterCriticalSection(&g_cs);
    g_session = s;
    if (!s)
        g_m.has = false;
    LeaveCriticalSection(&g_cs);
    if (!s)
        return;

    bool playing = s.GetPlaybackInfo().PlaybackStatus() ==
                   wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
    auto tl = s.GetTimelineProperties();
    double pos = std::chrono::duration<double>(tl.Position()).count();
    if (playing) { // position is valid at LastUpdatedTime, so add the time since then
        double age =
            std::chrono::duration<double>(winrt::clock::now() - tl.LastUpdatedTime()).count();
        if (age > 0 && age < 21600)
            pos += age;
    }
    double dur = std::chrono::duration<double>(tl.EndTime() - tl.StartTime()).count();
    if (dur > 0)
        pos = std::min(pos, dur);
    auto props = s.TryGetMediaPropertiesAsync().get();
    std::wstring title = props.Title().c_str(), artist = props.Artist().c_str(),
                 album = props.AlbumTitle().c_str();
    std::wstring key = title + L"\x1f" + artist;

    EnterCriticalSection(&g_cs);
    bool newTrack = key != g_m.key;
    LeaveCriticalSection(&g_cs);
    Gdiplus::Bitmap* art = nullptr;
    BYTE R = 90, G = 90, B = 110;
    if (newTrack)
        art = LoadThumb(props, R, G, B);

    EnterCriticalSection(&g_cs);
    g_m.has = !title.empty() || playing;
    g_m.playing = playing;
    g_m.title = title;
    g_m.artist = artist;
    g_m.album = album;
    g_m.pos = pos;
    g_m.dur = dur;
    g_m.stamp = GetTickCount64();
    if (newTrack) {
        delete g_m.art;
        g_m.art = art;
        g_m.key = key;
        g_m.ar = R;
        g_m.ag = G;
        g_m.ab = B;
        g_lyr = Lyrics{};
        g_lyr.key = key;
        if (S.fetchLyrics && !title.empty()) {
            g_job.key = key;
            g_job.title = title;
            g_job.artist = artist;
            g_job.album = album;
            g_job.dur = dur;
            g_job.pending = true;
            SetEvent(g_lyrEvent);
        } else
            g_lyr.status = 3;
    }
    LeaveCriticalSection(&g_cs);
}

static DWORD WINAPI MediaThread(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    try {
        auto mgr = wmc::GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
        while (!g_quit) {
            try {
                PollMedia(mgr);
            } catch (...) {
            }
            for (int i = 0; i < 3 && !g_quit; i++)
                Sleep(100);
        }
    } catch (...) {
    }
    EnterCriticalSection(&g_cs);
    g_session = nullptr;
    delete g_m.art;
    g_m.art = nullptr;
    LeaveCriticalSection(&g_cs);
    winrt::uninit_apartment();
    return 0;
}

static void Cmd(int c, double seekSec = 0) {
    wmc::GlobalSystemMediaTransportControlsSession s{nullptr};
    EnterCriticalSection(&g_cs);
    s = g_session;
    LeaveCriticalSection(&g_cs);
    if (!s)
        return;
    try {
        if (c == 0)
            s.TrySkipPreviousAsync();
        else if (c == 1)
            s.TryTogglePlayPauseAsync();
        else if (c == 2)
            s.TrySkipNextAsync();
        else {
            s.TryChangePlaybackPositionAsync((int64_t)(seekSec * 1e7));
            EnterCriticalSection(&g_cs);
            g_m.pos = seekSec;
            g_m.stamp = GetTickCount64();
            LeaveCriticalSection(&g_cs);
        }
    } catch (...) {
    }
}

// ================================================================ animation state
struct Spring {
    double x = 0, v = 0, target = 0;
    void step(double dt, double k, double d) {
        v += (-k * (x - target) - d * v) * dt;
        x += v * dt;
    }
    bool settled() const {
        return std::fabs(x - target) < 0.2 && std::fabs(v) < 2.0;
    }
};
static Spring sw, sh;
static double Sc = 1.0, g_dt = 0.016;
static int W = 0, H = 0, wx = 0, wy = 0;
static int g_state = 0;           // 0 idle pill, 1 compact, 2 mini player, 3 lyrics
static double g_pe = 0, g_le = 0; // mini-player progress, lyrics progress (0..1)
static bool g_hover = false, g_pinned = false, g_tracking = false, g_lyricsOpen = false;
static ULONGLONG g_lastHover = 0, g_wheelUntil = 0;
static RECT rPrev, rPlay, rNext, rBar;
static double g_bh[4] = {0, 0, 0, 0},
              g_bp[4] = {0, 0, 0, 0}; // hover / press amount per control (prev, play, next, bar)
static int g_mx = -1, g_my = -1;
static bool g_down = false;
static std::vector<RECT> g_lineRects;
static std::vector<double> g_lineT;
static std::vector<double> g_actv;
static double g_scroll = 0, g_wheelOff = 0, g_artS = 1.0, g_ac[3] = {90, 90, 110};
struct LyrLayout {
    std::wstring key;
    int n = -1;
    double sc = 0;
    std::vector<REAL> y, h;
    REAL total = 0;
} g_lay;

static HDC g_screenDC = nullptr, g_memDC = nullptr;
static HBITMAP g_dib = nullptr, g_oldBmp = nullptr;
static void* g_bits = nullptr;
static Gdiplus::Bitmap* g_canvas = nullptr;
static Gdiplus::Font *fTitle = nullptr, *fSub = nullptr, *fTime = nullptr, *fLyric = nullptr;

struct Dm {
    double w, h;
};
static Dm Dim(int st) {
    if (st == 3)
        return {440 * Sc, 380 * Sc};
    if (st == 2)
        return {400 * Sc, 160 * Sc};
    if (st == 1)
        return {236 * Sc, 36 * Sc};
    return S.idlePill ? Dm{120 * Sc, 24 * Sc} : Dm{0, 0};
}
static double sm(double t) {
    t = std::clamp(t, 0.0, 1.0);
    return t * t * (3 - 2 * t);
}

static void Layout() {
    POINT pt{0, 0};
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    UINT dx = g_hwnd ? GetDpiForWindow(g_hwnd) : 0; // window sits on the primary monitor
    if (!dx)
        dx = GetDpiForSystem();
    if (!dx)
        dx = 96;
    Sc = dx / 96.0 * S.scale / 100.0;
    W = (int)std::ceil(500 * Sc);
    H = (int)std::ceil(440 * Sc); // extra margin holds the soft shadow
    wx = mi.rcMonitor.left + ((mi.rcMonitor.right - mi.rcMonitor.left) - W) / 2;
    wy = mi.rcMonitor.top;

    delete g_canvas;
    g_canvas = nullptr;
    if (g_memDC && g_oldBmp)
        SelectObject(g_memDC, g_oldBmp);
    if (g_dib)
        DeleteObject(g_dib);
    if (!g_screenDC)
        g_screenDC = GetDC(nullptr);
    if (!g_memDC)
        g_memDC = CreateCompatibleDC(g_screenDC);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), W, -H, 1, 32, BI_RGB};
    g_dib = CreateDIBSection(g_screenDC, &bi, DIB_RGB_COLORS, &g_bits, nullptr, 0);
    g_oldBmp = (HBITMAP)SelectObject(g_memDC, g_dib);
    g_canvas = new Gdiplus::Bitmap(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)g_bits);

    delete fTitle;
    delete fSub;
    delete fTime;
    delete fLyric;
    fTitle = new Gdiplus::Font(L"Segoe UI Semibold", (REAL)(15 * Sc), Gdiplus::FontStyleRegular,
                               Gdiplus::UnitPixel);
    fSub = new Gdiplus::Font(L"Segoe UI", (REAL)(12.5 * Sc), Gdiplus::FontStyleRegular,
                             Gdiplus::UnitPixel);
    fTime = new Gdiplus::Font(L"Segoe UI", (REAL)(10.5 * Sc), Gdiplus::FontStyleRegular,
                              Gdiplus::UnitPixel);
    fLyric = new Gdiplus::Font(L"Segoe UI Semibold", (REAL)(24 * Sc), Gdiplus::FontStyleRegular,
                               Gdiplus::UnitPixel);
    g_lay.n = -1; // force lyric re-layout

    SetWindowPos(g_hwnd, HWND_TOPMOST, wx, wy, W, H, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

// ================================================================ drawing helpers
static void RoundRect(Gdiplus::GraphicsPath& p, REAL x, REAL y, REAL w, REAL h, REAL r) {
    r = std::min(r, std::min(w, h) / 2);
    if (r < 0.01f) {
        p.AddRectangle(Gdiplus::RectF(x, y, w, h));
        return;
    }
    REAL d = r * 2;
    p.AddArc(x, y, d, d, 180, 90);
    p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
}

static void Blob(Gdiplus::Graphics& g, REAL cx, REAL cy, REAL rx, REAL ry, Gdiplus::Color c) {
    if (c.GetA() < 2)
        return;
    Gdiplus::GraphicsPath p;
    p.AddEllipse(cx - rx, cy - ry, rx * 2, ry * 2);
    Gdiplus::PathGradientBrush pb(&p);
    pb.SetCenterColor(c);
    Gdiplus::Color sur(0, c.GetR(), c.GetG(), c.GetB());
    INT cnt = 1;
    pb.SetSurroundColors(&sur, &cnt);
    g.FillPath(&pb, &p);
}

static void DrawArt(Gdiplus::Graphics& g, Gdiplus::Bitmap* art, REAL x, REAL y, REAL s, REAL r,
                    int a) {
    if (a <= 0)
        return;
    Gdiplus::GraphicsPath p;
    RoundRect(p, x, y, s, s, r);
    auto st = g.Save();
    g.SetClip(&p, Gdiplus::CombineModeIntersect);
    if (art) {
        Gdiplus::ImageAttributes ia;
        Gdiplus::ColorMatrix cm = {{{1, 0, 0, 0, 0},
                                    {0, 1, 0, 0, 0},
                                    {0, 0, 1, 0, 0},
                                    {0, 0, 0, (REAL)(a / 255.0), 0},
                                    {0, 0, 0, 0, 1}}};
        ia.SetColorMatrix(&cm);
        g.DrawImage(art, Gdiplus::RectF(x, y, s, s), 0, 0, (REAL)art->GetWidth(),
                    (REAL)art->GetHeight(), Gdiplus::UnitPixel, &ia);
    } else {
        Gdiplus::SolidBrush b(Gdiplus::Color((BYTE)(a * 0.25), 255, 255, 255));
        g.FillPath(&b, &p);
    }
    g.Restore(st);
}

static void DrawBars(Gdiplus::Graphics& g, REAL x, REAL yc, REAL maxh, int a, bool playing) {
    double t = GetTickCount64() / 1000.0;
    Gdiplus::SolidBrush b(Gdiplus::Color((BYTE)std::clamp(a, 0, 255), 255, 255, 255));
    for (int i = 0; i < 4; i++) {
        double hh = playing
                        ? maxh * (0.3 + 0.7 * std::fabs(std::sin(t * (3.0 + i * 1.3) + i * 1.7)))
                        : maxh * 0.22;
        Gdiplus::GraphicsPath p;
        RoundRect(p, x + (REAL)(i * 4.5 * Sc), yc - (REAL)hh / 2, (REAL)(2.5 * Sc), (REAL)hh,
                  (REAL)(1.25 * Sc));
        g.FillPath(&b, &p);
    }
}

static void Poly(Gdiplus::Graphics& g, const Gdiplus::PointF* pts, int n, int a) {
    Gdiplus::SolidBrush b(Gdiplus::Color((BYTE)std::clamp(a, 0, 255), 255, 255, 255));
    g.FillPolygon(&b, pts, n);
}
static void RectW(Gdiplus::Graphics& g, REAL x, REAL y, REAL w, REAL h, int a) {
    Gdiplus::SolidBrush b(Gdiplus::Color((BYTE)std::clamp(a, 0, 255), 255, 255, 255));
    g.FillRectangle(&b, x, y, w, h);
}

static std::wstring Fmt(double s) {
    if (s < 0)
        s = 0;
    int t = (int)s;
    wchar_t buf[16];
    swprintf(buf, 16, L"%d:%02d", t / 60, t % 60);
    return buf;
}

// one lyric line: scaled about its left-center, optional soft "blur" made of offset taps
static void DrawLyricLine(Gdiplus::Graphics& g, const std::wstring& t, REAL x, REAL ym, REAL w,
                          REAL hh, REAL sc, int alpha, double blur) {
    if (alpha <= 2)
        return;
    auto st = g.Save();
    g.TranslateTransform(x, ym);
    g.ScaleTransform(sc, sc);
    Gdiplus::StringFormat sf;
    sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoClip);
    Gdiplus::RectF rc(0, -hh / 2, w, hh);
    if (blur < 0.4) {
        Gdiplus::SolidBrush b(Gdiplus::Color((BYTE)alpha, 255, 255, 255));
        g.DrawString(t.c_str(), -1, fLyric, rc, &sf, &b);
    } else {
        Gdiplus::SolidBrush b(Gdiplus::Color((BYTE)(alpha * 0.3), 255, 255, 255));
        for (int k = 0; k < 8; k++) {
            double ang = k * 3.14159265 / 4;
            Gdiplus::RectF r2(rc.X + (REAL)(std::cos(ang) * blur),
                              rc.Y + (REAL)(std::sin(ang) * blur), rc.Width, rc.Height);
            g.DrawString(t.c_str(), -1, fLyric, r2, &sf, &b);
        }
        Gdiplus::SolidBrush b2(Gdiplus::Color((BYTE)(alpha * 0.4), 255, 255, 255));
        g.DrawString(t.c_str(), -1, fLyric, rc, &sf, &b2);
    }
    g.Restore(st);
}

static void EnsureLayout(Gdiplus::Graphics& g, const Lyrics& L) {
    size_t n = L.lines.size();
    if (g_lay.key == L.key && g_lay.n == (int)n && g_lay.sc == Sc && !g_lay.y.empty())
        return;
    g_lay.key = L.key;
    g_lay.n = (int)n;
    g_lay.sc = Sc;
    g_lay.y.assign(n, 0);
    g_lay.h.assign(n, 0);
    Gdiplus::StringFormat sf;
    sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoClip);
    REAL wrapW = (REAL)(388 * Sc), yy = (REAL)(6 * Sc), gap = (REAL)(18 * Sc);
    for (size_t i = 0; i < n; i++) {
        Gdiplus::RectF bb;
        g.MeasureString(L.lines[i].text.c_str(), -1, fLyric, Gdiplus::RectF(0, 0, wrapW, 10000),
                        &sf, &bb);
        g_lay.y[i] = yy;
        g_lay.h[i] = bb.Height;
        yy += bb.Height + gap;
    }
    g_lay.total = yy;
    g_actv.assign(n, 0);
    g_scroll = 0;
    g_wheelOff = 0;
}

// ================================================================ render
static void Render() {
    if (!g_canvas)
        return;
    EnterCriticalSection(&g_cs);
    const MediaState& m = g_m;
    Gdiplus::Bitmap* art = m.art;
    double w = sw.x, h = sh.x;
    ULONGLONG nowT = GetTickCount64();
    double tt = nowT / 1000.0;

    double tg[3] = {(double)m.ar, (double)m.ag, (double)m.ab};
    for (int k = 0; k < 3; k++)
        g_ac[k] += (tg[k] - g_ac[k]) * (1 - std::exp(-g_dt * 2.5));
    BYTE AR = (BYTE)g_ac[0], AG = (BYTE)g_ac[1], AB = (BYTE)g_ac[2];

    double pos = m.pos;
    if (m.playing)
        pos += (nowT - m.stamp) / 1000.0;
    if (m.dur > 0)
        pos = std::min(pos, m.dur);
    if (pos < 0)
        pos = 0;

    Gdiplus::Graphics g(g_canvas);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));

    if (h >= 1 && w >= 1) {
        REAL cx = (REAL)(W / 2.0), left = (REAL)(cx - w / 2);
        REAL r = (REAL)std::min(h / 2, 36.0 * Sc);

        Gdiplus::GraphicsPath
            body; // extends above the screen edge so only the bottom corners are visible
        RoundRect(body, left, -r - 2, (REAL)w, (REAL)h + r + 2, r);
        Gdiplus::SolidBrush black(Gdiplus::Color(255, 0, 0, 0));

        // soft drop shadow (stacked translucent layers, heavier below)
        {
            double sf_ = std::min(1.0, h / (60.0 * Sc));
            for (int i = 6; i >= 1; i--) {
                REAL e = (REAL)(i * 3.0 * Sc);
                Gdiplus::GraphicsPath sp;
                RoundRect(sp, left - e * 0.7f, -r - 2, (REAL)w + e * 1.4f,
                          (REAL)h + r + 2 + e * 1.6f + (REAL)(6 * Sc), r + e * 0.8f);
                Gdiplus::SolidBrush sb(Gdiplus::Color((BYTE)(9 * sf_), 0, 0, 0));
                g.FillPath(&sb, &sp);
            }
        }

        g.FillPath(&black, &body);

        // concave "ears" where the island meets the top of the screen, like a real notch
        {
            REAL f = (REAL)std::min(11.0 * Sc, h * 0.5);
            if (f > 1) {
                Gdiplus::GraphicsPath el, er;
                REAL right = left + (REAL)w;
                el.StartFigure();
                el.AddLine(left, 0.0f, left, f);
                el.AddArc(left - 2 * f, 0.0f, 2 * f, 2 * f, 0.0f,
                          -90.0f); // concave curve back up to the screen edge
                el.CloseFigure();
                er.StartFigure();
                er.AddLine(right, 0.0f, right, f);
                er.AddArc(right, 0.0f, 2 * f, 2 * f, 180.0f, 90.0f);
                er.CloseFigure();
                g.FillPath(&black, &el);
                g.FillPath(&black, &er);
            }
        }
        g.SetClip(&body);

        Dm dI = Dim(0), dC = Dim(1), dE = Dim(2), dL = Dim(3);
        double wi = S.idlePill ? dI.w : 0;
        g_pe = sm((h - dC.h) / (dE.h - dC.h));
        double le = sm((h - dE.h) / (dL.h - dE.h));
        g_le = le;
        double cp = std::clamp((w - wi) / (dC.w - wi), 0.0, 1.0);
        int ca = m.has ? (int)(255 * sm((cp - 0.6) / 0.4) * (1 - sm(g_pe / 0.4))) : 0;
        int ea = m.has ? (int)(255 * sm((g_pe - 0.55) / 0.45)) : 0;

        // ---- animated background from the artwork colors
        if (ea > 0) {
            double bgA = (0.26 + 0.34 * le) * (ea / 255.0);
            Gdiplus::Color c1((BYTE)(255 * bgA), AR, AG, AB);
            Gdiplus::Color c2((BYTE)(200 * bgA), (BYTE)(AR * 0.55 + 90), (BYTE)(AG * 0.55 + 60),
                              (BYTE)(AB * 0.55 + 110));
            Blob(g, left + (REAL)(w * (0.25 + 0.08 * std::sin(tt * 0.35))),
                 (REAL)(h * (0.85 + 0.05 * std::cos(tt * 0.3))), (REAL)(w * 0.75), (REAL)(h * 0.55),
                 c1);
            Blob(g, left + (REAL)(w * (0.78 + 0.08 * std::cos(tt * 0.28))),
                 (REAL)(h * (0.25 + 0.08 * std::sin(tt * 0.4))), (REAL)(w * 0.6), (REAL)(h * 0.5),
                 c2);
        }

        // ---- faint top sheen for a glassy feel
        if (ea > 0) {
            REAL sh_ = (REAL)(70 * Sc);
            Gdiplus::LinearGradientBrush sheen(Gdiplus::RectF(left, 0, (REAL)w, sh_),
                                               Gdiplus::Color((BYTE)(16 * ea / 255), 255, 255, 255),
                                               Gdiplus::Color(0, 255, 255, 255),
                                               Gdiplus::LinearGradientModeVertical);
            g.FillRectangle(&sheen, left, 0.0f, (REAL)w, sh_);
        }

        // ---- compact: small art + bars
        if (ca > 0) {
            REAL s = (REAL)(22 * Sc);
            DrawArt(g, art, left + (REAL)(10 * Sc), (REAL)(h / 2 - s / 2), s, (REAL)(6 * Sc), ca);
            DrawBars(g, left + (REAL)(w - 30 * Sc), (REAL)(h / 2), (REAL)(14 * Sc), ca, m.playing);
        }

        // ---- mini player + lyrics (shared header and bottom chrome)
        if (ea > 0) {
            REAL pad = (REAL)(20 * Sc);

            // artwork: breathes when playing, shrinks when paused, soft glow behind
            g_artS += ((m.playing ? 1.0 : 0.86) - g_artS) * (1 - std::exp(-g_dt * 6));
            REAL box = (REAL)(64 * Sc), as = (REAL)(box * g_artS);
            REAL fl = m.playing ? (REAL)(std::sin(tt * 1.1) * 1.2 * Sc) : 0;
            REAL ax = left + pad + (box - as) / 2, ay = (REAL)(22 * Sc) + (box - as) / 2 + fl;
            Blob(g, ax + as / 2, ay + as / 2, (REAL)(80 * Sc), (REAL)(80 * Sc),
                 Gdiplus::Color((BYTE)((m.playing ? 120 : 60) * ea / 255), AR, AG, AB));
            DrawArt(g, art, ax, ay, as, (REAL)(12 * Sc), ea);

            Gdiplus::StringFormat sf;
            sf.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
            sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
            REAL tx = left + (REAL)(96 * Sc), tw = (REAL)(w - 96 * Sc - 56 * Sc);
            Gdiplus::SolidBrush bw(Gdiplus::Color((BYTE)ea, 255, 255, 255));
            Gdiplus::SolidBrush bg(Gdiplus::Color((BYTE)(ea * 0.62), 255, 255, 255));
            g.DrawString(m.title.empty() ? L"—" : m.title.c_str(), -1, fTitle,
                         Gdiplus::RectF(tx, (REAL)(24 * Sc), tw, (REAL)(22 * Sc)), &sf, &bw);
            g.DrawString(m.artist.c_str(), -1, fSub,
                         Gdiplus::RectF(tx, (REAL)(47 * Sc), tw, (REAL)(18 * Sc)), &sf, &bg);
            DrawBars(g, left + (REAL)(w - 44 * Sc), (REAL)(36 * Sc), (REAL)(16 * Sc), ea,
                     m.playing);

            // ---- lyrics region
            REAL regTop = (REAL)(100 * Sc), regBot = (REAL)(h - 74 * Sc);
            g_lineRects.assign(g_lyr.lines.size(), RECT{0, 0, 0, 0});
            g_lineT.assign(g_lyr.lines.size(), -1.0);
            if (le > 0.01 && regBot > regTop + 10) {
                auto st = g.Save();
                g.SetClip(Gdiplus::RectF(left, regTop, (REAL)w, regBot - regTop),
                          Gdiplus::CombineModeIntersect);
                const Lyrics& L = g_lyr;
                int n = (int)L.lines.size();
                if (n == 0) {
                    Gdiplus::StringFormat c;
                    c.SetAlignment(Gdiplus::StringAlignmentCenter);
                    c.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                    Gdiplus::SolidBrush b(Gdiplus::Color((BYTE)(160 * le), 255, 255, 255));
                    g.DrawString(L.status == 3 ? L"No lyrics found" : L"Loading lyrics…", -1, fSub,
                                 Gdiplus::RectF(left, regTop, (REAL)w, regBot - regTop), &c, &b);
                } else {
                    EnsureLayout(g, L);
                    int active = -1;
                    if (L.synced) {
                        for (int i = 0; i < n; i++) {
                            if (L.lines[i].t <= pos + 0.2)
                                active = i;
                            else
                                break;
                        }
                    }
                    REAL regH = regBot - regTop;
                    double autoT =
                        active >= 0 ? g_lay.y[active] + g_lay.h[active] / 2 - regH * 0.32 : 0;
                    double maxS = std::max(0.0, (double)g_lay.total - regH * 0.6);
                    if (nowT > g_wheelUntil)
                        g_wheelOff *= std::exp(-g_dt * 2.5);
                    double target = std::clamp(autoT + g_wheelOff, 0.0, maxS);
                    if (nowT <= g_wheelUntil)
                        g_wheelOff = target - autoT;
                    g_scroll += (target - g_scroll) * (1 - std::exp(-g_dt * 7));

                    REAL wrapW = (REAL)(388 * Sc), x0 = cx - wrapW / 2;
                    for (int i = 0; i < n; i++) {
                        double actT = L.synced ? (i == active ? 1.0 : 0.0) : 0.55;
                        g_actv[i] += (actT - g_actv[i]) * (1 - std::exp(-g_dt * 10));
                        double a = g_actv[i];
                        REAL yTop = regTop + g_lay.y[i] - (REAL)g_scroll, hh = g_lay.h[i],
                             ym = yTop + hh / 2;
                        if (yTop > regBot + 10 || yTop + hh < regTop - 10)
                            continue;
                        double fade = sm((ym - regTop) / (34 * Sc)) * sm((regBot - ym) / (34 * Sc));
                        int d = L.synced ? (active < 0 ? i + 1 : std::abs(i - active)) : 0;
                        double blur = L.synced ? (1 - a) * std::min(d, 4) * 0.8 * Sc : 0;
                        int alpha = (int)(255 * (0.30 + 0.70 * a) * fade * le);
                        REAL sc = (REAL)(0.92 + 0.08 * a);
                        g_lineRects[i] =
                            RECT{(LONG)x0, (LONG)yTop, (LONG)(x0 + wrapW), (LONG)(yTop + hh)};
                        g_lineT[i] = L.lines[i].t;
                        DrawLyricLine(g, L.lines[i].text, x0, ym, wrapW, hh, sc, alpha, blur);
                    }
                }
                g.Restore(st);
            }

            // ---- progress bar (anchored to the bottom so it rides the morph)
            double ratio = m.dur > 0 ? std::clamp(pos / m.dur, 0.0, 1.0) : 0;
            REAL bx = left + pad, bw_ = (REAL)(w - 2 * pad), by = (REAL)(h - 62 * Sc),
                 bh = (REAL)(4 * Sc);
            // hover / press amounts follow the mouse with a short ease
            {
                RECT* rs[4] = {&rPrev, &rPlay, &rNext, &rBar};
                POINT mp{g_mx, g_my};
                bool live = g_state >= 2 && g_pe > 0.85 && g_hover;
                double k = 1 - std::exp(-g_dt * 16);
                for (int i = 0; i < 4; i++) {
                    bool over = live && PtInRect(rs[i], mp);
                    g_bh[i] += ((over ? 1.0 : 0.0) - g_bh[i]) * k;
                    g_bp[i] += ((over && g_down ? 1.0 : 0.0) - g_bp[i]) * k;
                }
            }
            REAL bGrow = (REAL)(bh * 0.8 * g_bh[3]); // bar thickens on hover
            Gdiplus::GraphicsPath track, fill;
            RoundRect(track, bx, by - bGrow / 2, bw_, bh + bGrow, (bh + bGrow) / 2);
            Gdiplus::SolidBrush bt(Gdiplus::Color((BYTE)(ea * 0.25), 255, 255, 255));
            g.FillPath(&bt, &track);
            REAL fw = std::max(bh + bGrow, (REAL)(bw_ * ratio));
            RoundRect(fill, bx, by - bGrow / 2, fw, bh + bGrow, (bh + bGrow) / 2);
            g.FillPath(&bw, &fill);
            if (g_bh[3] > 0.02) { // scrub knob
                REAL kr = (REAL)(5 * Sc * g_bh[3]);
                Gdiplus::SolidBrush kb(Gdiplus::Color((BYTE)(ea * g_bh[3]), 255, 255, 255));
                g.FillEllipse(&kb, bx + fw - kr, by + bh / 2 - kr, kr * 2, kr * 2);
            }
            g.DrawString(Fmt(pos).c_str(), -1, fTime, Gdiplus::PointF(bx, (REAL)(h - 54 * Sc)),
                         &bg);
            std::wstring rem = L"-" + Fmt(m.dur - pos);
            Gdiplus::StringFormat right;
            right.SetAlignment(Gdiplus::StringAlignmentFar);
            g.DrawString(rem.c_str(), -1, fTime,
                         Gdiplus::RectF(bx, (REAL)(h - 54 * Sc), bw_, (REAL)(16 * Sc)), &right,
                         &bg);

            // ---- controls
            REAL cy = (REAL)(h - 26 * Sc), s = (REAL)Sc, gap = (REAL)(64 * Sc);
            REAL nx = cx + gap, px = cx - gap;
            // soft circular highlight + scale for one control (returns state to restore)
            auto beginBtn = [&](int i, REAL bxc) {
                double hv = g_bh[i], pr = g_bp[i];
                REAL rr = (REAL)(21 * s * (0.88 + 0.12 * hv));
                Gdiplus::SolidBrush hb(Gdiplus::Color(
                    (BYTE)std::clamp(ea * (0.12 * hv + 0.12 * pr), 0.0, 255.0), 255, 255, 255));
                g.FillEllipse(&hb, bxc - rr, cy - rr, rr * 2, rr * 2);
                auto st = g.Save();
                REAL sc = (REAL)(1.0 + 0.07 * hv - 0.16 * pr);
                g.TranslateTransform(bxc, cy);
                g.ScaleTransform(sc, sc);
                g.TranslateTransform(-bxc, -cy);
                return st;
            };

            auto stP = beginBtn(1, cx); // play / pause
            if (m.playing) {
                RectW(g, cx - 7 * s, cy - 9 * s, 5 * s, 18 * s, ea);
                RectW(g, cx + 2 * s, cy - 9 * s, 5 * s, 18 * s, ea);
            } else {
                Gdiplus::PointF p[3] = {
                    {cx - 6 * s, cy - 10 * s}, {cx - 6 * s, cy + 10 * s}, {cx + 10 * s, cy}};
                Poly(g, p, 3, ea);
            }
            g.Restore(stP);

            auto stN = beginBtn(2, nx); // next
            Gdiplus::PointF pn[3] = {
                {nx - 9 * s, cy - 8 * s}, {nx - 9 * s, cy + 8 * s}, {nx + 5 * s, cy}};
            Poly(g, pn, 3, ea);
            RectW(g, nx + 6 * s, cy - 8 * s, 2.5f * s, 16 * s, ea);
            g.Restore(stN);

            auto stV = beginBtn(0, px); // previous
            Gdiplus::PointF pp[3] = {
                {px + 9 * s, cy - 8 * s}, {px + 9 * s, cy + 8 * s}, {px - 5 * s, cy}};
            Poly(g, pp, 3, ea);
            RectW(g, px - 8.5f * s, cy - 8 * s, 2.5f * s, 16 * s, ea);
            g.Restore(stV);

            int hs = (int)(22 * Sc);
            rPrev = {(LONG)px - hs, (LONG)cy - hs, (LONG)px + hs, (LONG)cy + hs};
            rPlay = {(LONG)cx - hs, (LONG)cy - hs, (LONG)cx + hs, (LONG)cy + hs};
            rNext = {(LONG)nx - hs, (LONG)cy - hs, (LONG)nx + hs, (LONG)cy + hs};
            rBar = {(LONG)bx, (LONG)(by - 8 * Sc), (LONG)(bx + bw_), (LONG)(by + bh + 8 * Sc)};
        }

        // ---- glass edge
        g.ResetClip();
        Gdiplus::Pen edge(Gdiplus::Color((BYTE)(14 + 22 * (ea / 255.0)), 255, 255, 255),
                          (REAL)std::max(1.0, Sc));
        g.DrawPath(&edge, &body);
    }
    LeaveCriticalSection(&g_cs);
}

static void Present() {
    POINT src{0, 0}, dst{wx, wy};
    SIZE sz{W, H};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_hwnd, g_screenDC, &dst, &sz, g_memDC, &src, 0, &bf, ULW_ALPHA);
}

// ================================================================ state + input
static void UpdateState() {
    EnterCriticalSection(&g_cs);
    bool has = g_m.has;
    LeaveCriticalSection(&g_cs);
    ULONGLONG now = GetTickCount64();
    bool hov = S.hover ? (g_hover || now - g_lastHover < 250) : g_pinned;
    int ns;
    if (!has) {
        ns = 0;
        g_lyricsOpen = false;
    } else if (g_lyricsOpen)
        ns = 3;
    else
        ns = hov ? 2 : 1;
    g_state = ns;
    Dm d = Dim(ns);
    sw.target = d.w;
    sh.target = d.h;
}

static void StepSprings(double dt) {
    bool grow = sh.target > sh.x + 0.5;
    double k = grow ? 320 : 380,
           dmp = grow ? 30 : 38; // ~critically damped: smooth, only a hint of overshoot
    const int n = 4;
    for (int i = 0; i < n; i++) {
        sw.step(dt / n, k, dmp);
        sh.step(dt / n, k * 0.8, dmp * 0.894); // height trails width slightly = fluid morph
    }
}

static void HandleClick(int x, int y) {
    POINT p{x, y};
    if (g_state >= 2 && g_pe > 0.85) {
        if (PtInRect(&rPrev, p)) {
            Cmd(0);
            return;
        }
        if (PtInRect(&rPlay, p)) {
            Cmd(1);
            return;
        }
        if (PtInRect(&rNext, p)) {
            Cmd(2);
            return;
        }
        if (PtInRect(&rBar, p)) {
            EnterCriticalSection(&g_cs);
            double dur = g_m.dur;
            LeaveCriticalSection(&g_cs);
            double r = std::clamp((double)(x - rBar.left) / (rBar.right - rBar.left), 0.0, 1.0);
            if (dur > 0)
                Cmd(3, r * dur);
            return;
        }
        if (g_state == 3 && g_le > 0.85) {
            if (y < (int)(96 * Sc)) {
                g_lyricsOpen = false;
                return;
            } // header click = collapse
            for (size_t i = 0; i < g_lineRects.size(); i++)
                if (PtInRect(&g_lineRects[i], p) && g_lineT[i] >= 0) {
                    Cmd(3, g_lineT[i]);
                    return;
                } // tap a line = seek
            return;
        }
        if (g_state == 2) {
            g_lyricsOpen = true;
            return;
        } // click mini player = open lyrics
    } else if (g_state == 1) {
        if (S.hover)
            g_lyricsOpen = true;
        else
            g_pinned = true;
    }
}

static LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_MOUSEMOVE:
        if (!g_tracking) {
            TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            g_tracking = true;
        }
        g_hover = true;
        g_lastHover = GetTickCount64();
        g_mx = GET_X_LPARAM(lp);
        g_my = GET_Y_LPARAM(lp);
        return 0;
    case WM_LBUTTONDOWN:
        g_down = true;
        return 0;
    case WM_MOUSELEAVE:
        g_tracking = false;
        g_hover = false;
        g_down = false;
        if (!g_lyricsOpen)
            g_pinned = false;
        if (S.autoCollapse) {
            g_lyricsOpen = false;
            g_pinned = false;
        }
        return 0;
    case WM_MOUSEWHEEL:
        if (g_state == 3) {
            short dlt = GET_WHEEL_DELTA_WPARAM(wp);
            g_wheelOff -= dlt / 120.0 * 56 * Sc;
            g_wheelUntil = GetTickCount64() + 3500;
        }
        return 0;
    case WM_LBUTTONUP:
        g_down = false;
        HandleClick(GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
        return 0;
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_APP + 1:
        Layout();
        return 0;
    case WM_CLOSE:
        DestroyWindow(h);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// ================================================================ UI thread
static DWORD WINAPI UiThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HANDLE mtx = CreateMutexW(nullptr, FALSE, L"Local\\WhDynamicIslandCanopy");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (mtx)
            CloseHandle(mtx);
        return 0;
    } // another explorer.exe already owns it
    winrt::init_apartment(winrt::apartment_type::single_threaded);

    HINSTANCE hi = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hi;
    wc.lpszClassName = L"WhDynamicIslandCanopyWnd";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    g_hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                             wc.lpszClassName, L"", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, hi,
                             nullptr);
    Layout();
    Dm d0 = Dim(0);
    sw.x = sw.target = d0.w;
    sh.x = sh.target = d0.h;
    ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);

    LARGE_INTEGER fq, last, now;
    QueryPerformanceFrequency(&fq);
    QueryPerformanceCounter(&last);
    ULONGLONG lastTop = GetTickCount64();
    MSG msg;
    bool done = false;
    while (!done && !g_quit) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                done = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (done || g_quit)
            break;

        QueryPerformanceCounter(&now);
        double dt = std::min(0.05, (double)(now.QuadPart - last.QuadPart) / fq.QuadPart);
        last = now;
        g_dt = dt;

        UpdateState();
        StepSprings(dt);
        Render();
        Present();

        if (GetTickCount64() - lastTop > 2000) { // stay above other topmost windows
            SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            lastTop = GetTickCount64();
        }

        EnterCriticalSection(&g_cs);
        bool playing = g_m.has && g_m.playing;
        LeaveCriticalSection(&g_cs);
        bool busy = !sw.settled() || !sh.settled() || g_state >= 2 || playing;
        if (busy)
            DwmFlush(); // vsync-paced = smooth
        else
            MsgWaitForMultipleObjects(0, nullptr, FALSE, 200, QS_ALLINPUT);
    }

    if (g_hwnd)
        DestroyWindow(g_hwnd);
    g_hwnd = nullptr;
    UnregisterClassW(wc.lpszClassName, hi);
    delete g_canvas;
    g_canvas = nullptr;
    if (g_memDC) {
        if (g_oldBmp)
            SelectObject(g_memDC, g_oldBmp);
        DeleteDC(g_memDC);
        g_memDC = nullptr;
    }
    if (g_dib) {
        DeleteObject(g_dib);
        g_dib = nullptr;
    }
    if (g_screenDC) {
        ReleaseDC(nullptr, g_screenDC);
        g_screenDC = nullptr;
    }
    delete fTitle;
    delete fSub;
    delete fTime;
    delete fLyric;
    fTitle = fSub = fTime = fLyric = nullptr;
    winrt::uninit_apartment();
    CloseHandle(mtx);
    return 0;
}

// ================================================================ Windhawk entry points
BOOL Wh_ModInit() {
    LoadSettings();
    InitializeCriticalSection(&g_cs);
    Gdiplus::GdiplusStartupInput in;
    Gdiplus::GdiplusStartup(&g_gdip, &in, nullptr);
    g_lyrEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_quit = false;
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    g_mediaThread = CreateThread(nullptr, 0, MediaThread, nullptr, 0, nullptr);
    g_lyrThread = CreateThread(nullptr, 0, LyricsThread, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModUninit() {
    g_quit = true;
    if (g_lyrEvent)
        SetEvent(g_lyrEvent);
    if (g_hwnd)
        PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
    HANDLE hs[3] = {g_uiThread, g_mediaThread, g_lyrThread};
    for (HANDLE hd : hs)
        if (hd) {
            WaitForSingleObject(hd, 6000);
            CloseHandle(hd);
        }
    if (g_lyrEvent)
        CloseHandle(g_lyrEvent);
    Gdiplus::GdiplusShutdown(g_gdip);
    DeleteCriticalSection(&g_cs);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_hwnd)
        PostMessageW(g_hwnd, WM_APP + 1, 0, 0);
}
