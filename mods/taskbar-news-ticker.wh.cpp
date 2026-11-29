// ==WindhawkMod==
// @id              taskbar-news-ticker
// @name            Taskbar News Ticker
// @description     Scrolling news headlines from RSS feeds (BBC, Al Jazeera, France 24, DW) right on the taskbar
// @version         1.0
// @author          DineroOne
// @github          https://github.com/DineroOne
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @include         windhawk-mod-uiaccess.exe
// @compilerOptions -lwinhttp -lgdiplus -lgdi32 -lshell32 -lole32 -ladvapi32 -ldwmapi -loleaut32 -lwtsapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar News Ticker
![Illustration of the news ticker](https://raw.githubusercontent.com/DineroOne/windhawk-taskbar-news-ticker/main/screenshot.png)

Scrolling news headlines with colored source and category labels in the free
space of the taskbar. The ticker starts after the last taskbar icon and ends
before the system tray.

## Mouse controls
- **Hover** pauses the scrolling and shows the arrow buttons.
- **Arrows** scroll to the previous or next headline.
- **Left click** a headline to open the article in the browser.
- **Right click** to scroll back to the first headline.
- **Middle click** to refresh the feeds now.

## Sources
BBC, Al Jazeera, France 24 and DW are set up by default. You can add your own
sources, each with any number of RSS feed URLs, label texts and label colors.

Every round takes one headline from each feed. **Shuffle** mixes the order of
the feeds randomly in every round. Headlines can be limited to the last N hours.

Headlines belong to their publishers.

## Network access
The mod requests every RSS feed URL listed in the settings. By default that is
12 feeds on 4 hosts: `feeds.bbci.co.uk`, `www.aljazeera.com`,
`www.france24.com` and `rss.dw.com` (redirects are followed).

Requests are made when the mod starts (including after a settings change), every
**Refresh interval** minutes (5 by default), every 30 seconds while no feed
returns any headline, and on middle click. Each request reveals your IP address
to the host, with the user agent `TaskbarNewsTicker/1.0`, which identifies this
mod. No other data is sent. To stop requests to a host, remove its feeds or
disable the mod.

## Notes
- Only the primary taskbar is supported.
- The ticker is hidden when there is not enough free space and while a
  full screen app is active.
- Turn **Auto left edge** off to use a fixed **Left offset** instead.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- sources:
  - - name: BBC
      $name: Source name
    - feeds:
      - - label: TOP
          $name: Label
        - url: https://feeds.bbci.co.uk/news/rss.xml
          $name: RSS URL
        - color: "#B71C1C"
          $name: Label color
      - - label: WORLD
        - url: https://feeds.bbci.co.uk/news/world/rss.xml
        - color: "#6A1B9A"
      - - label: TECH
        - url: https://feeds.bbci.co.uk/news/technology/rss.xml
        - color: "#0063B1"
      - - label: ECONOMY
        - url: https://feeds.bbci.co.uk/news/business/rss.xml
        - color: "#278A1E"
      - - label: SCIENCE
        - url: https://feeds.bbci.co.uk/news/science_and_environment/rss.xml
        - color: "#00796B"
      $name: Feeds
  - - name: Al Jazeera
    - feeds:
      - - label: NEWS
        - url: https://www.aljazeera.com/xml/rss/all.xml
        - color: "#B26A00"
  - - name: France 24
    - feeds:
      - - label: TOP
        - url: https://www.france24.com/en/rss
        - color: "#B71C1C"
      - - label: EUROPE
        - url: https://www.france24.com/en/europe/rss
        - color: "#6A1B9A"
      - - label: ECONOMY
        - url: https://www.france24.com/en/business-tech/rss
        - color: "#278A1E"
  - - name: DW
    - feeds:
      - - label: TOP
        - url: https://rss.dw.com/rdf/rss-en-top
        - color: "#B71C1C"
      - - label: EUROPE
        - url: https://rss.dw.com/rdf/rss-en-eu
        - color: "#6A1B9A"
      - - label: ECONOMY
        - url: https://rss.dw.com/rdf/rss-en-bus
        - color: "#278A1E"
  $name: Sources
- autoLeft: true
  $name: Auto left edge
  $description: Start right after the last taskbar icon
- leftOffset: 550
  $name: Left offset (px at 100% scaling)
  $description: Used when auto left edge is off or detection fails
- rightOffset: 8
  $name: Right gap (px)
  $description: Gap before the system tray
- speed: 50
  $name: Scroll speed (px per second)
- fontName: Segoe UI
  $name: Font
- fontSize: 17
  $name: Font size
- labelSize: 75
  $name: Label size (%)
  $description: Size of the category labels and their text, 50-200, independent of the font size
- newsSpacing: 12
  $name: Spacing between news (px)
  $description: Gap between the end of a headline and the next label, 0-500
- textColor: ""
  $name: Text color
  $description: "#RRGGBB, empty = follow the taskbar theme"
- edgeDelay: 2
  $name: Delay on first and last headline (seconds)
  $description: Scrolling stops there so it can be read, 0 = off
- sortByDate: true
  $name: Newest first
  $description: Sort the headlines of every feed by publication date
- maxAgeHours: 12
  $name: Show news from the last (hours)
  $description: 0 = no limit. Headlines without a date are always shown
- shuffle: true
  $name: Shuffle
  $description: Random order of sources and categories in every round
- refreshMinutes: 5
  $name: Refresh interval (minutes)
*/
// ==/WindhawkModSettings==

// Windhawk 2 ships the tool mod launcher as a header. Windhawk 1.x does not,
// so it gets the launcher at the end of this file.
#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif

#include <windows.h>
#include <windowsx.h>
#include <objidl.h>
#include <winhttp.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <wtsapi32.h>
#include <uiautomation.h>
#include <algorithm>
using std::max;
using std::min;
#include <gdiplus.h>
#include <atomic>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <vector>

// ---------------- RSS parsing ----------------

struct Entry {
    std::wstring title, link;
    long long time = 0;  // Unix seconds UTC, 0 = unknown
};

static std::wstring Utf8ToWide(const std::string& s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n);
    return w;
}

static std::wstring DecodeEntities(const std::wstring& s) {
    std::wstring out;
    for (size_t i = 0; i < s.size(); i++) {
        size_t end = s[i] == L'&' ? s.find(L';', i) : std::wstring::npos;
        if (end == std::wstring::npos || end - i > 10) {
            out += (s[i] == L'\n' || s[i] == L'\r' || s[i] == L'\t') ? L' ' : s[i];
            continue;
        }
        std::wstring e = s.substr(i + 1, end - i - 1);
        unsigned long code = 0;
        if (e == L"amp") code = L'&';
        else if (e == L"lt") code = L'<';
        else if (e == L"gt") code = L'>';
        else if (e == L"quot") code = L'"';
        else if (e == L"apos") code = L'\'';
        else if (e.size() > 2 && e[0] == L'#' && (e[1] == L'x' || e[1] == L'X'))
            code = wcstoul(e.c_str() + 2, nullptr, 16);
        else if (e.size() > 1 && e[0] == L'#')
            code = wcstoul(e.c_str() + 1, nullptr, 10);
        if (!code || code > 0xFFFF) {
            out += s[i];
            continue;
        }
        out += (wchar_t)code;
        i = end;
    }
    return out;
}

static std::wstring TagText(const std::string& item, const char* tag) {
    std::string open = std::string("<") + tag + ">";
    std::string close = std::string("</") + tag + ">";
    size_t a = item.find(open);
    if (a == std::string::npos) return L"";
    a += open.size();
    size_t b = item.find(close, a);
    if (b == std::string::npos) return L"";
    std::string v = item.substr(a, b - a);
    size_t c = v.find("<![CDATA[");
    if (c != std::string::npos) {
        size_t d = v.find("]]>", c);
        if (d != std::string::npos) return DecodeEntities(Utf8ToWide(v.substr(c + 9, d - c - 9)));
    }
    return DecodeEntities(Utf8ToWide(v));
}

// RSS "Sat, 28 Nov 2026 19:00:00 +0100" or ISO "2026-11-28T19:00:00+01:00".
static long long ParseDate(const std::wstring& s) {
    int y = 0, mo = 0, d = 0, h = 0, mi = 0, sec = 0, used = 0;
    wchar_t month[4] = {};
    if (swscanf(s.c_str(), L"%d-%d-%dT%d:%d:%d%n", &y, &mo, &d, &h, &mi, &sec, &used) != 6) {
        size_t a = s.find(L',');
        const wchar_t* p = s.c_str() + (a == std::wstring::npos ? 0 : a + 1);
        used = 0;
        if (swscanf(p, L" %d %3ls %d %d:%d:%d%n", &d, month, &y, &h, &mi, &sec, &used) != 6) return 0;
        used += (int)(p - s.c_str());
        const wchar_t* names = L"JanFebMarAprMayJunJulAugSepOctNovDec";
        const wchar_t* found = wcsstr(names, month);
        mo = found ? (int)(found - names) / 3 + 1 : 0;
    }
    if (mo < 1 || mo > 12 || y < 1970 || used <= 0 || used > (int)s.size()) return 0;
    size_t z = s.find_first_of(L"+-", used);
    int offset = 0;
    if (z != std::wstring::npos) {
        int zh = 0, zm = 0;
        if (swscanf(s.c_str() + z + 1, L"%2d:%2d", &zh, &zm) != 2) swscanf(s.c_str() + z + 1, L"%2d%2d", &zh, &zm);
        offset = (zh * 3600 + zm * 60) * (s[z] == L'-' ? -1 : 1);
    }
    // Days since 1970-01-01.
    int yy = y - (mo <= 2);
    int era = yy / 400, yoe = yy - era * 400;
    int doy = (153 * (mo + (mo > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    long long days = era * 146097LL + yoe * 365 + yoe / 4 - yoe / 100 + doy - 719468;
    return days * 86400 + h * 3600 + mi * 60 + sec - offset;
}

static std::vector<Entry> ParseRss(const std::string& xml, size_t limit) {
    std::vector<Entry> result;
    size_t pos = 0;
    while (result.size() < limit) {
        size_t a = xml.find("<item", pos);
        if (a == std::string::npos) break;
        // DW's RDF feeds have an <items> list that must not count as an item.
        if (xml.compare(a, 6, "<items") == 0) {
            pos = a + 6;
            continue;
        }
        size_t b = xml.find("</item>", a);
        if (b == std::string::npos) break;
        std::string item = xml.substr(a, b - a);
        Entry e{TagText(item, "title"), TagText(item, "link")};
        std::wstring date = TagText(item, "pubDate");
        e.time = ParseDate(date.empty() ? TagText(item, "dc:date") : date);
        if (e.title.size() > 300) e.title = e.title.substr(0, 300) + L"\u2026";
        if (!e.title.empty()) result.push_back(e);
        pos = b + 7;
    }
    return result;
}

// ---------------- State ----------------

struct Feed {
    std::wstring label, url;
    COLORREF color;
};

struct News {
    size_t feed;
    Entry entry;
    float labelW = 0, titleW = 0, width = 0;
    std::shared_ptr<Gdiplus::Bitmap> image;  // drawn once, while on screen
};

static struct {
    std::vector<Feed> feeds;
    int leftOffset, rightOffset, speed, fontSize, labelSize, newsSpacing, refreshMinutes, edgeDelay, maxAgeHours;
    bool shuffle, sortByDate;
    std::wstring fontName, textColor;
} g_cfg;

static HANDLE g_stop, g_refresh, g_uiThread;
static std::atomic<int> g_iconsRight;  // screen x of the last taskbar icon, 0 = unknown
static std::atomic<HWND> g_taskbar;
static std::atomic<bool> g_suspended;  // session locked or display off
static bool g_autoLeft;
static std::mutex g_mutex;
static std::vector<News> g_pending;
static bool g_hasPending, g_loaded;

// Used by the UI thread only.
static bool g_locked, g_displayOff, g_lightTheme;
static bool g_redraw;  // something other than the scroll position changed
static HDC g_dc;       // back buffer, kept between frames
static HBITMAP g_bitmap;
static HGDIOBJ g_oldBitmap;
static void* g_bits;
static SIZE g_bufferSize;
static std::vector<News> g_news;
static float g_offset, g_total, g_scale = 1;
static int g_width, g_height;
static bool g_hover, g_measure;
static std::wstring g_anchor;  // headline at the left edge when the list was replaced
static float g_anchorDelta;
static float g_pause;  // seconds left to stand still
static float g_buttonAlpha;  // arrows fade in on hover, 0..1
static float g_rewind = -1, g_rewindFrom, g_rewindTo, g_rewindTime;  // progress 0..1, -1 = no animation

static float ButtonWidth() { return roundf(22 * g_scale); }
// Where a headline starts when it is "first": after the left button and fade.
static float Lead() { return ButtonWidth() + roundf(24 * g_scale); }

// Screen x of g_news[0] in the cycle that begins at or left of the window edge.
static float FirstX() {
    float x = -floorf(fmodf(g_offset, g_total));
    return x > 0 ? x - g_total : x;
}

static void Animate(float to, float seconds) {
    g_rewind = 0;
    g_rewindFrom = g_offset;
    g_rewindTo = to;
    g_rewindTime = seconds;
    g_pause = 0;
}

// Smooth scroll to the previous (-1) or next (+1) headline.
static void Step(int dir) {
    if (g_measure || g_news.empty() || g_total <= 0) return;
    // Repeated clicks continue from the target of the running animation.
    float base = g_rewind >= 0 ? g_rewindTo : g_offset;
    float shift = floorf((base + Lead()) / g_total) * g_total;
    base -= shift;
    g_offset -= shift;
    float start = -Lead(), target = dir > 0 ? g_total - Lead() : -Lead() - g_news.back().width;
    for (const News& n : g_news) {
        if (dir > 0 && start > base + 1) {
            target = start;
            break;
        }
        if (dir < 0 && start < base - 1) target = start;
        start += n.width;
    }
    Animate(target, 0.4f);
}

static COLORREF ParseColor(const std::wstring& s, COLORREF fallback) {
    if (s.size() != 7 || s[0] != L'#') return fallback;
    unsigned long v = wcstoul(s.c_str() + 1, nullptr, 16);
    return RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
}

static std::wstring StringSetting(PCWSTR name) {
    PCWSTR p = Wh_GetStringSetting(name);
    std::wstring s = p;
    Wh_FreeStringSetting(p);
    return s;
}

static void LoadSettings() {
    g_cfg.feeds.clear();
    for (int i = 0; i < 20; i++) {
        PCWSTR p = Wh_GetStringSetting(L"sources[%d].name", i);
        std::wstring name = p;
        Wh_FreeStringSetting(p);
        int count = 0;
        for (; count < 20; count++) {
            PCWSTR url = Wh_GetStringSetting(L"sources[%d].feeds[%d].url", i, count);
            PCWSTR label = Wh_GetStringSetting(L"sources[%d].feeds[%d].label", i, count);
            PCWSTR color = Wh_GetStringSetting(L"sources[%d].feeds[%d].color", i, count);
            bool done = !*url;
            if (!done) {
                std::wstring text = name;
                if (!name.empty() && *label) text += L" \u00B7 ";
                text += label;
                g_cfg.feeds.push_back({text, url, ParseColor(color, RGB(80, 80, 80))});
            }
            Wh_FreeStringSetting(url);
            Wh_FreeStringSetting(label);
            Wh_FreeStringSetting(color);
            if (done) break;
        }
        if (!count && name.empty()) break;
    }
    g_autoLeft = Wh_GetIntSetting(L"autoLeft") != 0;
    g_cfg.leftOffset = max(0, Wh_GetIntSetting(L"leftOffset"));
    g_cfg.rightOffset = max(0, Wh_GetIntSetting(L"rightOffset"));
    g_cfg.speed = min(500, max(0, Wh_GetIntSetting(L"speed")));
    g_cfg.fontSize = min(40, max(8, Wh_GetIntSetting(L"fontSize")));
    g_cfg.labelSize = min(200, max(50, Wh_GetIntSetting(L"labelSize")));
    g_cfg.newsSpacing = min(500, max(0, Wh_GetIntSetting(L"newsSpacing")));
    g_cfg.edgeDelay = min(60, max(0, Wh_GetIntSetting(L"edgeDelay")));
    g_cfg.sortByDate = Wh_GetIntSetting(L"sortByDate") != 0;
    g_cfg.maxAgeHours = min(8760, max(0, Wh_GetIntSetting(L"maxAgeHours")));
    g_cfg.shuffle = Wh_GetIntSetting(L"shuffle") != 0;
    g_cfg.refreshMinutes = min(1440, max(2, Wh_GetIntSetting(L"refreshMinutes")));
    g_cfg.fontName = StringSetting(L"fontName");
    g_cfg.textColor = StringSetting(L"textColor");
}

// ---------------- Download ----------------

static std::string HttpGet(const std::wstring& url) {
    std::string body;
    URL_COMPONENTS u = {sizeof(u)};
    wchar_t host[256], path[2048];
    u.lpszHostName = host;
    u.dwHostNameLength = ARRAYSIZE(host);
    u.lpszUrlPath = path;
    u.dwUrlPathLength = ARRAYSIZE(path);
    wchar_t extra[1024];
    u.lpszExtraInfo = extra;
    u.dwExtraInfoLength = ARRAYSIZE(extra);
    if (!WinHttpCrackUrl(url.c_str(), 0, 0, &u)) return body;
    std::wstring object = std::wstring(path) + extra;

    HINTERNET s = WinHttpOpen(L"TaskbarNewsTicker/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                              WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!s) return body;
    WinHttpSetTimeouts(s, 5000, 5000, 5000, 5000);
    HINTERNET c = WinHttpConnect(s, host, u.nPort, 0);
    HINTERNET r = c ? WinHttpOpenRequest(c, L"GET", object.c_str(), nullptr, WINHTTP_NO_REFERER,
                                         WINHTTP_DEFAULT_ACCEPT_TYPES,
                                         u.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0)
                  : nullptr;
    DWORD status = 0, size = sizeof(status);
    if (r && WinHttpSendRequest(r, WINHTTP_NO_ADDITIONAL_HEADERS, 0, nullptr, 0, 0, 0) &&
        WinHttpReceiveResponse(r, nullptr) &&
        WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX) &&
        status == 200) {
        char buf[8192];
        DWORD read = 0;
        while (WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT && body.size() < 2000000 &&
               WinHttpReadData(r, buf, sizeof(buf), &read) && read) {
            body.append(buf, read);
        }
    }
    if (r) WinHttpCloseHandle(r);
    if (c) WinHttpCloseHandle(c);
    WinHttpCloseHandle(s);
    return body;
}

static DWORD WINAPI FetchThread(void*) {
    HANDLE events[] = {g_stop, g_refresh};
    std::vector<std::vector<Entry>> cache(g_cfg.feeds.size());
    unsigned seed = (unsigned)GetTickCount64();
    for (;;) {
        bool any = false;
        for (size_t i = 0; i < g_cfg.feeds.size(); i++) {
            if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) return 0;
            auto entries = ParseRss(HttpGet(g_cfg.feeds[i].url), 300);  // cap: untrusted input
            Wh_Log(L"%s: %d headlines", g_cfg.feeds[i].label.c_str(), (int)entries.size());
            if (!entries.empty()) {  // keep old ones on failure
                cache[i] = entries;
                any = true;
            }
        }
        // Age filter and order, applied to cached feeds too.
        FILETIME ft;
        GetSystemTimeAsFileTime(&ft);
        long long now = (long long)((((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime) / 10000000ULL) -
                        11644473600LL;
        std::vector<std::vector<Entry>> shown = cache;
        for (auto& entries : shown) {
            if (g_cfg.maxAgeHours) {
                long long oldest = now - g_cfg.maxAgeHours * 3600LL;
                entries.erase(std::remove_if(entries.begin(), entries.end(),
                                             [&](const Entry& e) { return e.time && e.time < oldest; }),
                              entries.end());
            }
            if (g_cfg.sortByDate) {
                std::stable_sort(entries.begin(), entries.end(),
                                 [](const Entry& a, const Entry& b) { return a.time > b.time; });
            }
        }
        // One headline from every feed in settings order, then the next round.
        std::vector<News> list;
        std::vector<std::wstring> seen;
        size_t rounds = 0;
        for (const auto& entries : shown) rounds = max(rounds, entries.size());
        for (size_t n = 0; n < rounds; n++) {
            std::vector<size_t> order(shown.size());
            for (size_t i = 0; i < order.size(); i++) order[i] = i;
            // Seeded per round, so a refresh does not reorder what is on screen.
            if (g_cfg.shuffle) std::shuffle(order.begin(), order.end(), std::mt19937(seed + (unsigned)n));
            for (size_t i : order) {
                if (n >= shown[i].size()) continue;
                const Entry& e = shown[i][n];
                if (std::find(seen.begin(), seen.end(), e.title) != seen.end()) continue;
                seen.push_back(e.title);
                list.push_back({i, e});
            }
        }
        if (any) {
            std::lock_guard<std::mutex> lock(g_mutex);
            g_pending = list;
            g_hasPending = true;
        }
        DWORD wait = any ? g_cfg.refreshMinutes * 60000 : 30000;  // retry sooner when offline
        if (WaitForMultipleObjects(2, events, FALSE, wait) == WAIT_OBJECT_0) return 0;
    }
}

// ---------------- Taskbar icons ----------------

// Right edge of the rightmost button left of the tray. UI Automation covers both
// the classic and the Windows 11 XAML taskbar.
static int FindIconsRight(IUIAutomation* uia, IUIAutomationCondition* buttons,
                          IUIAutomationCacheRequest* cache, HWND taskbar) {
    RECT tb, tr;
    GetWindowRect(taskbar, &tb);
    HWND tray = FindWindowExW(taskbar, nullptr, L"TrayNotifyWnd", nullptr);
    int limit = tray && GetWindowRect(tray, &tr) && tr.left > tb.left ? tr.left : tb.right;
    IUIAutomationElement* root = nullptr;
    IUIAutomationElementArray* found = nullptr;
    int result = 0, count = 0;
    if (SUCCEEDED(uia->ElementFromHandle(taskbar, &root)) && root &&
        SUCCEEDED(root->FindAllBuildCache(TreeScope_Descendants, buttons, cache, &found)) && found) {
        found->get_Length(&count);
    }
    for (int i = 0; i < count; i++) {
        IUIAutomationElement* e = nullptr;
        if (FAILED(found->GetElement(i, &e)) || !e) continue;
        RECT r = {};
        BOOL offscreen = FALSE;
        BSTR id = nullptr;
        e->get_CachedBoundingRectangle(&r);
        e->get_CachedIsOffscreen(&offscreen);
        e->get_CachedAutomationId(&id);
        // The widgets button can sit apart from the icons.
        bool widgets = id && !wcscmp(id, L"WidgetsButton");
        if (!offscreen && !widgets && r.right > r.left && r.left >= tb.left && r.right <= limit &&
            (r.top + r.bottom) / 2 > tb.top && (r.top + r.bottom) / 2 < tb.bottom) {
            result = max(result, (int)r.right);
        }
        SysFreeString(id);
        e->Release();
    }
    if (found) found->Release();
    if (root) root->Release();
    return result;
}

// Separate thread: UI Automation is slow and must not stall the animation.
static DWORD WINAPI IconThread(void*) {
    // Physical coordinates, whatever the DPI awareness of the host process.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return 0;
    IUIAutomation* uia = nullptr;
    IUIAutomationCondition* buttons = nullptr;
    IUIAutomationCacheRequest* cache = nullptr;
    VARIANT type = {};
    type.vt = VT_I4;
    type.lVal = UIA_ButtonControlTypeId;
    if (SUCCEEDED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                                   __uuidof(IUIAutomation), (void**)&uia)) &&
        SUCCEEDED(uia->CreatePropertyCondition(UIA_ControlTypePropertyId, type, &buttons)) &&
        SUCCEEDED(uia->CreateCacheRequest(&cache))) {
        cache->AddProperty(UIA_BoundingRectanglePropertyId);
        cache->AddProperty(UIA_IsOffscreenPropertyId);
        cache->AddProperty(UIA_AutomationIdPropertyId);
        do {
            HWND taskbar = g_taskbar;
            if (taskbar && !g_suspended) g_iconsRight = FindIconsRight(uia, buttons, cache, taskbar);
        } while (WaitForSingleObject(g_stop, 1000) == WAIT_TIMEOUT);
    }
    if (cache) cache->Release();
    if (buttons) buttons->Release();
    if (uia) uia->Release();
    CoUninitialize();
    return 0;
}

// ---------------- Drawing ----------------

static bool ReadLightTheme() {
    DWORD v = 0, size = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &size);
    return v != 0;
}

static Gdiplus::Color ToColor(COLORREF c) {
    return Gdiplus::Color(255, GetRValue(c), GetGValue(c), GetBValue(c));
}

static Gdiplus::Color TextColor() {
    return ToColor(ParseColor(g_cfg.textColor, g_lightTheme ? RGB(25, 25, 25) : RGB(240, 240, 240)));
}

static void SetupFormat(Gdiplus::StringFormat& fmt) {
    using namespace Gdiplus;
    fmt.SetFormatFlags(fmt.GetFormatFlags() | StringFormatFlagsMeasureTrailingSpaces |
                       StringFormatFlagsNoWrap);
    fmt.SetLineAlignment(StringAlignmentCenter);
}

static void Measure(Gdiplus::Graphics& g) {
    using namespace Gdiplus;
    float label = g_scale * g_cfg.labelSize / 100.0f;
    Font font(g_cfg.fontName.c_str(), g_cfg.fontSize * g_scale, FontStyleRegular, UnitPixel);
    Font bold(g_cfg.fontName.c_str(), 12 * label, FontStyleBold, UnitPixel);
    StringFormat fmt(StringFormat::GenericTypographic());
    SetupFormat(fmt);
    // Whole pixels everywhere, otherwise glyphs shimmer while moving.
    float spacing = roundf(g_cfg.newsSpacing * g_scale);
    g_total = 0;
    for (News& n : g_news) {
        RectF box;
        g.MeasureString(g_cfg.feeds[n.feed].label.c_str(), -1, &bold, PointF(0, 0), &fmt, &box);
        n.labelW = ceilf(box.Width) + roundf(8 * label) * 2;
        g.MeasureString(n.entry.title.c_str(), -1, &font, PointF(0, 0), &fmt, &box);
        n.titleW = ceilf(box.Width) + 2;
        n.width = n.labelW + roundf(8 * g_scale) + n.titleW + spacing;
        n.image.reset();
        g_total += n.width;
    }
}

// Label and headline of one item, rendered once and then only copied.
static std::shared_ptr<Gdiplus::Bitmap> DrawItem(const News& n) {
    using namespace Gdiplus;
    float gap = roundf(8 * g_scale);
    auto image = std::shared_ptr<Bitmap>(
        new Bitmap((INT)(n.labelW + gap + n.titleW), g_height, PixelFormat32bppPARGB));
    Graphics g(image.get());
    g.Clear(Color(0, 0, 0, 0));
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);

    float label = g_scale * g_cfg.labelSize / 100.0f;
    Font font(g_cfg.fontName.c_str(), g_cfg.fontSize * g_scale, FontStyleRegular, UnitPixel);
    Font bold(g_cfg.fontName.c_str(), 12 * label, FontStyleBold, UnitPixel);
    StringFormat fmt(StringFormat::GenericTypographic());
    SetupFormat(fmt);
    StringFormat center(&fmt);
    center.SetAlignment(StringAlignmentCenter);

    const Feed& f = g_cfg.feeds[n.feed];
    float h = roundf(23 * label), r = 6 * label, y = g_height / 2.0f - h / 2;
    GraphicsPath pill;
    pill.AddArc(0.0f, y, r, r, 180, 90);
    pill.AddArc(n.labelW - r, y, r, r, 270, 90);
    pill.AddArc(n.labelW - r, y + h - r, r, r, 0, 90);
    pill.AddArc(0.0f, y + h - r, r, r, 90, 90);
    pill.CloseFigure();
    SolidBrush fill(ToColor(f.color)), white(Color(255, 255, 255, 255)), text(TextColor());
    g.FillPath(&fill, &pill);
    g.DrawString(f.label.c_str(), -1, &bold, RectF(0, y, n.labelW, h), &center, &white);
    g.DrawString(n.entry.title.c_str(), -1, &font, RectF(n.labelW + gap, 0, n.titleW, (float)g_height),
                 &fmt, &text);
    return image;
}

static void FreeBuffer() {
    if (g_bitmap) {
        SelectObject(g_dc, g_oldBitmap);
        DeleteObject(g_bitmap);
        g_bitmap = nullptr;
    }
    if (g_dc) {
        DeleteDC(g_dc);
        g_dc = nullptr;
    }
    g_bufferSize = {};
}

static bool EnsureBuffer() {
    if (g_bitmap && g_bufferSize.cx == g_width && g_bufferSize.cy == g_height) return true;
    FreeBuffer();
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = g_width;
    bi.bmiHeader.biHeight = -g_height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    g_dc = CreateCompatibleDC(nullptr);
    if (!g_dc) return false;
    g_bitmap = CreateDIBSection(g_dc, &bi, DIB_RGB_COLORS, &g_bits, nullptr, 0);
    if (!g_bitmap) {
        FreeBuffer();
        return false;
    }
    g_oldBitmap = SelectObject(g_dc, g_bitmap);
    g_bufferSize = {g_width, g_height};
    return true;
}

static void Render(HWND hwnd, POINT pos) {
    using namespace Gdiplus;
    if (!EnsureBuffer()) return;
    {
        Bitmap surface(g_width, g_height, g_width * 4, PixelFormat32bppPARGB, (BYTE*)g_bits);
        Graphics g(&surface);
        // Alpha 1: invisible, but the window still receives the mouse.
        g.Clear(Color(1, 0, 0, 0));
        if (g_measure) {
            Measure(g);
            g_measure = false;
            // shortcut: if that headline left the feeds, start over; try its neighbours if this annoys.
            float start = 0;
            bool found = false;
            for (const News& n : g_news) {
                if (n.entry.title == g_anchor) {
                    g_offset = start + g_anchorDelta;
                    found = true;
                    break;
                }
                start += n.width;
            }
            g_anchor.clear();
            if (!found) {  // starting from the first headline
                g_offset = -Lead();
                g_pause = (float)g_cfg.edgeDelay;
            }
        }

        if (g_news.empty()) {
            g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
            Font font(g_cfg.fontName.c_str(), g_cfg.fontSize * g_scale, FontStyleRegular, UnitPixel);
            StringFormat fmt(StringFormat::GenericTypographic());
            SetupFormat(fmt);
            SolidBrush text(TextColor());
            g.DrawString(g_loaded ? L"No news for this period" : L"Loading news…", -1, &font,
                         RectF(roundf(8 * g_scale) + ButtonWidth(), 0, (float)g_width, (float)g_height),
                         &fmt, &text);
        } else if (g_total > 0) {
            std::vector<bool> visible(g_news.size());
            float x = FirstX();
            for (size_t i = 0; x < g_width; i = (i + 1) % g_news.size()) {
                News& n = g_news[i];
                if (x + n.width > 0) {
                    if (!n.image) n.image = DrawItem(n);
                    g.DrawImage(n.image.get(), (INT)x, 0, (INT)n.image->GetWidth(), g_height);
                    visible[i] = true;
                }
                x += n.width;
            }
            for (size_t i = 0; i < g_news.size(); i++) {
                if (!visible[i]) g_news[i].image.reset();
            }
        }
    }
    GdiFlush();
    // Fade both edges (premultiplied alpha: scale all four channels). On
    // hover the button areas empty out gradually; alpha 1 keeps them clickable.
    int button = (int)ButtonWidth();
    int fade = max(1, min(g_width / 4, (int)(24 * g_scale)));
    BYTE* p = (BYTE*)g_bits;
    for (int y = 0; y < g_height; y++) {
        for (int x = 0; x < min(g_width / 2, button + fade); x++) {
            BYTE* left = p + (y * g_width + x) * 4;
            BYTE* right = p + (y * g_width + g_width - 1 - x) * 4;
            // Without hover only the plain edge fade remains.
            float plain = min(1.0f, (float)x / fade);
            float hovered = min(1.0f, max(0.0f, (float)(x - button) / fade));
            float k = plain + (hovered - plain) * g_buttonAlpha;
            for (int c = 0; c < 4; c++) {
                left[c] = (BYTE)max(c == 3 ? 1 : 0, (int)(left[c] * k));
                right[c] = (BYTE)max(c == 3 ? 1 : 0, (int)(right[c] * k));
            }
        }
    }
    {
        Bitmap surface(g_width, g_height, g_width * 4, PixelFormat32bppPARGB, (BYTE*)g_bits);
        Graphics g(&surface);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        Color c = TextColor();
        Pen pen(Color((BYTE)(255 * g_buttonAlpha), c.GetR(), c.GetG(), c.GetB()), 1.6f * g_scale);
        float mid = g_height / 2.0f, w = 3 * g_scale, h = 5 * g_scale;
        for (int side : {-1, 1}) {
            float cx = side < 0 ? button / 2.0f : g_width - button / 2.0f;
            PointF arrow[] = {PointF(cx - side * w, mid - h), PointF(cx + side * w, mid),
                              PointF(cx - side * w, mid + h)};
            g.DrawLines(&pen, arrow, 3);
        }
    }
    GdiFlush();
    SIZE size = {g_width, g_height};
    POINT src = {0, 0};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, nullptr, &pos, &size, g_dc, &src, 0, &blend, ULW_ALPHA);
}

// ---------------- Window ----------------

static bool FullscreenAppOnTop(HMONITOR monitor) {
    HWND fg = GetForegroundWindow();
    if (!fg || MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST) != monitor) return false;
    wchar_t cls[64] = {};
    GetClassNameW(fg, cls, ARRAYSIZE(cls));
    for (PCWSTR shell : {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Windows.UI.Core.CoreWindow",
                         L"XamlExplorerHostIslandWindow"}) {
        if (!wcscmp(cls, shell)) return false;
    }
    RECT r;
    MONITORINFO mi = {sizeof(mi)};
    GetWindowRect(fg, &r);
    GetMonitorInfoW(monitor, &mi);
    return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top &&
           r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
}

// Keeps the unowned window above the taskbar when the shell raises the latter.
static void StayAbove(HWND hwnd, HWND taskbar) {
    for (HWND w = GetWindow(hwnd, GW_HWNDPREV); w; w = GetWindow(w, GW_HWNDPREV)) {
        if (w == taskbar) {
            SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            break;
        }
    }
}

// Returns true while something moves, so the caller paces by the monitor.
static bool Tick(HWND hwnd, HWND taskbar) {
    static LARGE_INTEGER freq, last;
    LARGE_INTEGER now;
    if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&now);
    float dt = min(0.15f, (float)(now.QuadPart - last.QuadPart) / freq.QuadPart);
    static bool wasAnimating;
    last = now;

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (g_hasPending) {
            if (!g_measure) {  // widths of the old list are valid
                float start = 0;
                for (const News& n : g_news) {
                    if (g_offset < start + n.width) {
                        g_anchor = n.entry.title;
                        g_anchorDelta = g_offset - start;
                        break;
                    }
                    start += n.width;
                }
            }
            g_news = std::move(g_pending);  // frees the old images here, on the UI thread
            g_pending.clear();
            g_hasPending = false;
            g_loaded = true;
            g_measure = true;
            g_redraw = true;
            g_offset = 0;
            g_rewind = -1;
        }
    }

    RECT tb, visible;
    HMONITOR monitor = MonitorFromWindow(taskbar, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(monitor, &mi);
    GetWindowRect(taskbar, &tb);
    bool show = IsWindowVisible(taskbar) && IntersectRect(&visible, &tb, &mi.rcMonitor) &&
                visible.bottom - visible.top >= (tb.bottom - tb.top) / 2 &&
                !FullscreenAppOnTop(monitor);

    float scale = GetDpiForWindow(taskbar) / 96.0f;
    if (scale != g_scale) {
        g_scale = scale;
        g_measure = true;
        g_redraw = true;
    }
    int icons = g_iconsRight;
    int left = g_autoLeft && icons > tb.left ? icons + (int)(12 * g_scale)
                                             : tb.left + (int)(g_cfg.leftOffset * g_scale);
    int right = tb.right - (int)(300 * g_scale);
    HWND tray = FindWindowExW(taskbar, nullptr, L"TrayNotifyWnd", nullptr);
    RECT tr;
    if (tray && GetWindowRect(tray, &tr) && tr.left > tb.left) right = tr.left;
    right -= (int)(g_cfg.rightOffset * g_scale);
    g_width = right - left;
    g_height = tb.bottom - tb.top;

    bool hide = !show || g_width < 100 || g_height < 16 || g_height > 300;
    static bool wasHidden;
    if (hide != wasHidden) {
        wasHidden = hide;
        Wh_Log(L"hidden=%d show=%d width=%d height=%d icons=%d", hide, show, g_width, g_height, icons);
    }
    if (hide) {
        ShowWindow(hwnd, SW_HIDE);
        wasAnimating = false;
        return false;
    }
    float fadeStep = dt / 0.25f;
    g_buttonAlpha = g_hover ? min(1.0f, g_buttonAlpha + fadeStep) : max(0.0f, g_buttonAlpha - fadeStep);
    if (g_rewind >= 0) {
        g_rewind = min(1.0f, g_rewind + dt / g_rewindTime);
        float ease = g_rewind * g_rewind * (3 - 2 * g_rewind);
        g_offset = g_rewindFrom + (g_rewindTo - g_rewindFrom) * ease;
        if (g_rewind >= 1) {
            g_rewind = -1;
            if (g_rewindTime > 0.5f) g_pause = (float)g_cfg.edgeDelay;  // after a full rewind
        }
    } else if (g_pause > 0) {
        g_pause -= dt;
    } else if (!g_hover && !g_measure && !g_news.empty() && g_total > 0) {
        // No jump on the first frame after standing still.
        float next = g_offset + g_cfg.speed * g_scale * (wasAnimating ? dt : min(dt, 0.016f));
        // Offsets that put the first or the last headline right after the left fade.
        float first = g_total - Lead();
        float lastOne = first - g_news.back().width;
        for (float stop : {lastOne, first}) {
            if (g_cfg.edgeDelay && g_offset < stop && next >= stop) {
                next = stop;
                g_pause = (float)g_cfg.edgeDelay;
                break;
            }
        }
        g_offset = next;
    }
    // Drop whole items that scrolled out, so the offset stays within one cycle.
    if (g_total > 0 && g_rewind < 0) {
        while (g_offset >= g_total) g_offset -= g_total;
        while (g_offset < -Lead()) g_offset += g_total;
    }
    // Draw only when the picture or its position differs from the last one.
    static RECT drawnAt;
    static int drawnOffset, drawnAlpha;
    RECT at = {left, tb.top, left + g_width, tb.top + g_height};
    int offset = (int)floorf(g_offset), alpha = (int)(g_buttonAlpha * 255);
    if (!EqualRect(&at, &drawnAt)) {
        if (at.bottom - at.top != drawnAt.bottom - drawnAt.top) {
            for (News& n : g_news) n.image.reset();
        }
        g_redraw = true;
    }
    if (g_redraw || g_measure || offset != drawnOffset || alpha != drawnAlpha) {
        Render(hwnd, POINT{left, tb.top});
        drawnAt = at;
        drawnOffset = (int)floorf(g_offset);
        drawnAlpha = alpha;
        g_redraw = false;
    }
    if (!IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_SHOWNA);
    StayAbove(hwnd, taskbar);

    bool scrolling = !g_hover && g_pause <= 0 && g_cfg.speed > 0 && g_total > 0 && !g_news.empty();
    wasAnimating = g_rewind >= 0 || g_buttonAlpha != (g_hover ? 1.0f : 0.0f) || scrolling;
    return wasAnimating;
}

static void OpenAt(int mouseX) {
    if (g_measure || g_news.empty() || g_total <= 0) return;
    float x = FirstX();
    for (size_t i = 0; x < g_width; i = (i + 1) % g_news.size()) {
        if (mouseX >= x && mouseX < x + g_news[i].width) {
            const std::wstring& link = g_news[i].entry.link;
            // Only web links: feed content is untrusted.
            if (link.rfind(L"https://", 0) == 0 || link.rfind(L"http://", 0) == 0) {
                ShellExecuteW(nullptr, L"open", link.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            return;
        }
        x += g_news[i].width;
    }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_SETTINGCHANGE:
            if (lp && !wcscmp((PCWSTR)lp, L"ImmersiveColorSet")) {
                g_lightTheme = ReadLightTheme();
                for (News& n : g_news) n.image.reset();
                g_redraw = true;
            }
            break;
        case WM_WTSSESSION_CHANGE:
            if (wp == WTS_SESSION_LOCK) g_locked = true;
            if (wp == WTS_SESSION_UNLOCK) g_locked = false;
            g_suspended = g_locked || g_displayOff;
            return 0;
        case WM_POWERBROADCAST:
            if (wp == PBT_POWERSETTINGCHANGE) {
                auto* setting = (const POWERBROADCAST_SETTING*)lp;
                // Data: 0 = off, 1 = on, 2 = dimmed. Only one setting is registered.
                g_displayOff = setting->Data[0] == 0;
                g_suspended = g_locked || g_displayOff;
            }
            return TRUE;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            g_hover = true;
            TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&t);
            return 0;
        }
        case WM_MOUSELEAVE:
            g_hover = false;
            return 0;
        case WM_LBUTTONUP:
            if (GET_X_LPARAM(lp) < ButtonWidth()) {
                Step(-1);
            } else if (GET_X_LPARAM(lp) >= g_width - ButtonWidth()) {
                Step(1);
            } else {
                OpenAt(GET_X_LPARAM(lp));
            }
            return 0;
        case WM_RBUTTONUP:
            if (!g_measure && g_total > 0) Animate(-Lead(), 0.8f);
            return 0;
        case WM_MBUTTONUP:
            SetEvent(g_refresh);
            return 0;
        case WM_SETCURSOR:
            SetCursor(LoadCursor(nullptr, IDC_HAND));
            return TRUE;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI UiThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    g_lightTheme = ReadLightTheme();
    WCHAR host[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, host, ARRAYSIZE(host));
    Wh_Log(L"host: %s", host);

    HWND taskbar;
    while (!(taskbar = FindWindowW(L"Shell_TrayWnd", nullptr))) {
        if (WaitForSingleObject(g_stop, 1000) == WAIT_OBJECT_0) return 0;
    }

    // ShellExecute may need COM on the thread that opens the article.
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token = 0;
    Gdiplus::GdiplusStartup(&token, &input, nullptr);

    HINSTANCE instance = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&WndProc, &instance);
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = instance;
    wc.lpszClassName = L"WindhawkTaskbarNewsTicker";
    RegisterClassW(&wc);

    HANDLE fetch = CreateThread(nullptr, 0, FetchThread, nullptr, 0, nullptr);
    HANDLE iconThread = g_autoLeft ? CreateThread(nullptr, 0, IconThread, nullptr, 0, nullptr) : nullptr;
    HWND hwnd = nullptr;
    HPOWERNOTIFY power = nullptr;
    // GUID_CONSOLE_DISPLAY_STATE
    static const GUID displayState = {0x6fe69556, 0x704a, 0x47a0, {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};
    bool animating = false;
    while (WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) {
        // One frame per monitor refresh while moving; otherwise wait for input or a slow poll.
        if (g_suspended) {
            MsgWaitForMultipleObjects(1, &g_stop, FALSE, INFINITE, QS_ALLINPUT);
        } else if (!animating) {
            MsgWaitForMultipleObjects(1, &g_stop, FALSE, 100, QS_ALLINPUT);
        } else if (FAILED(DwmFlush())) {
            Sleep(15);
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_suspended) continue;
        if (!IsWindow(taskbar)) taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        g_taskbar = taskbar;
        if (!taskbar) {
            animating = false;
            if (IsWindow(hwnd)) ShowWindow(hwnd, SW_HIDE);
            continue;
        }
        if (!IsWindow(hwnd)) {
            // No owner: owning another process' window would attach the input queues.
            hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
                                   wc.lpszClassName, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                   instance, nullptr);
            if (!hwnd) {
                animating = false;
                continue;
            }
            // Hovering a thumbnail starts Aero Peek, which hides all windows not excluded.
            BOOL exclude = TRUE;
            DwmSetWindowAttribute(hwnd, DWMWA_EXCLUDED_FROM_PEEK, &exclude, sizeof(exclude));
            // With UIAccess, UIPI would otherwise drop the theme change broadcast.
            ChangeWindowMessageFilterEx(hwnd, WM_SETTINGCHANGE, MSGFLT_ALLOW, nullptr);
            WTSRegisterSessionNotification(hwnd, NOTIFY_FOR_THIS_SESSION);
            power = RegisterPowerSettingNotification(hwnd, &displayState, DEVICE_NOTIFY_WINDOW_HANDLE);
            g_redraw = true;
        }
        animating = Tick(hwnd, taskbar);
    }

    if (power) UnregisterPowerSettingNotification(power);
    if (IsWindow(hwnd)) WTSUnRegisterSessionNotification(hwnd);
    if (IsWindow(hwnd)) DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName, instance);
    if (fetch) {
        WaitForSingleObject(fetch, INFINITE);
        CloseHandle(fetch);
    }
    if (iconThread) {
        WaitForSingleObject(iconThread, INFINITE);
        CloseHandle(iconThread);
    }
    // GDI+ objects must go before GDI+ does.
    g_news.clear();
    g_pending.clear();
    FreeBuffer();
    Gdiplus::GdiplusShutdown(token);
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

static void Start() {
    LoadSettings();
    g_pending.clear();
    g_hasPending = g_loaded = g_hover = false;
    g_locked = g_displayOff = g_suspended = false;
    g_offset = g_total = g_pause = g_buttonAlpha = 0;
    g_anchor.clear();
    g_measure = false;
    g_rewind = -1;
    g_iconsRight = 0;
    g_taskbar = nullptr;
    ResetEvent(g_stop);
    ResetEvent(g_refresh);
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
}

static void Stop() {
    SetEvent(g_stop);
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
}

BOOL WhTool_ModInit() {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_refresh = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stop || !g_refresh) return FALSE;
    Start();
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Stop();
    Start();
}

void WhTool_ModUninit() {
    Stop();
    CloseHandle(g_stop);
    CloseHandle(g_refresh);
}

#if !__has_include(<windhawk_tool_mod.h>)

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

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
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

#endif
