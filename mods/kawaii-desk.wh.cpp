// ==WindhawkMod==
// @id              kawaii-desk
// @name            Kawaii Desk
// @description     An animated anime girl companion for your desktop: she floats gently, cycles through cute pictures, and is fully customizable - motion, effects, size and picture filters. https://kiraieee.github.io/
// @version         1.3.0
// @author          KiraiEEE
// @github          https://github.com/KiraiEEE
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Kawaii Desk

A floating animated anime girl that hovers over your desktop, gently bobbing
while animating. She cycles through animated pictures from anime imageboards.

Website: https://kiraieee.github.io/

![Screenshot](https://raw.githubusercontent.com/KiraiEEE/kawaii-desk/main/screenshot.png)

## Interactions

* **Drag** the pet with the left mouse button; the position is remembered.
* **Right-click** for a menu: next picture, pause, save the picture, open its
  booru page, or exit.
* Clicks pass through transparent pixels of the sprite.

## Daily new pictures

On by default, the mod downloads a few new pictures once per local day so the
pool keeps growing. This can be turned off with the **Daily new pictures**
setting; **Pictures per day** controls how many (1-20).

When it runs, the mod contacts these hosts over HTTPS:

* `yande.re`, `konachan.net`, `safebooru.org` - one search query each
  (your Preferred tags plus "animated", or `catgirl`/`neko`/`cat_ears` when
  empty), then downloads the selected GIF files.

Nothing but the search query is sent; images and JSON responses are received.
Downloads are filtered for SFW content and stored in mod storage. No other
data leaves your computer.

## Filtering

Preferred and negative booru tags narrow the picture pool. The pool is
SFW-only: pictures marked NSFW are always excluded.
Transparent-background pictures are preferred when that option is on.

Sprite sheets live in `mod-storage\kawaii-desk\frames\`. A few default
pictures are embedded so the mod works out of the box.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- SizePercent: 55
  $name: Size
  $description: >-
    Size in percent of the original picture (30-200). Automatically capped so
    the pet never takes over the screen.
- OpacityPercent: 100
  $name: Opacity
  $description: Overall opacity in percent (20-100).
- AlwaysOnTop: true
  $name: Always on top
  $description: Keep the pet above other windows.
- KeepOnScreen: true
  $name: Keep on screen
  $description: Never let the pet overflow past the edge of the screen.
- FloatEnabled: true
  $name: Gentle floating
  $description: Bob the pet gently up and down.
- FloatAmplitude: 9
  $name: Floating amplitude
  $description: How many pixels the pet bobs up and down (0-40).
- FloatSpeed: 50
  $name: Floating speed
  $description: Speed of the floating motion (10-200).
- AutoSwitch: true
  $name: Cycle pictures
  $description: Automatically switch to another girl from time to time.
- SwitchSeconds: 15
  $name: Switch interval
  $description: Seconds before switching to the next picture (5-300).
- TransparentOnly: false
  $name: Transparent backgrounds only
  $description: >-
    Show only pictures whose background is transparent, so the desktop shows
    through. When nothing in the pool matches, all pictures are shown instead.
- PreferredTags: ''
  $name: Preferred booru tags
  $description: >-
    Comma-separated tags; only girls matching at least one are shown.
    Example: catgirl,neko,twintails. Empty allows everything.
- NegativeTags: ''
  $name: Negative booru tags
  $description: >-
    Comma-separated tags; girls matching any of them are never shown.
    Example: glasses,swimsuit.
- FadeInEffect: true
  $name: Fade-in effect
  $description: Smoothly fade in when a new picture appears.
- WobbleEffect: true
  $name: Wobble effect
  $description: A gentle side-to-side tilt.
- BreathEffect: false
  $name: Breathing effect
  $description: A subtle pulsing scale.
- ShadowEffect: true
  $name: Drop shadow
  $description: A soft shadow behind the pet.
- HeartsEffect: true
  $name: Floating hearts
  $description: Little hearts drifting up from the pet.
- CycleOrder: random
  $name: Cycle order
  $description: How the next picture is picked when cycling.
  $options:
    - Random: random
    - Sequential: sequential
- PauseOnHover: false
  $name: Pause on hover
  $description: Stop switching pictures while the mouse is over the pet.
- SnapDistance: 48
  $name: Edge snap distance
  $description: >-
    How close to a screen edge (pixels) before the pet snaps flush when
    dropped. Set to 0 to disable snapping (0-150).
- HeartColor: '#FF5FA0'
  $name: Heart color
  $description: Color of the floating hearts as a hex value, e.g. #FF5FA0.
- FadeMs: 300
  $name: Fade duration
  $description: Fade-in duration when a new picture appears, in milliseconds (0-2000).
- DefaultCorner: bottom-right
  $name: Default corner
  $description: Corner where the pet appears the first time (remembered after that).
  $options:
    - Bottom right: bottom-right
    - Bottom left: bottom-left
    - Top right: top-right
    - Top left: top-left
- WobbleDegrees: 3
  $name: Wobble intensity
  $description: Maximum side-to-side tilt in degrees (0-15).
- BreathPercent: 3
  $name: Breathing intensity
  $description: How much the pet pulses while breathing, in percent (0-10).
- ShadowOpacity: 45
  $name: Shadow opacity
  $description: Drop shadow strength in percent (0-100).
- HeartSize: 14
  $name: Heart size
  $description: Heart font size in pixels (8-40).
- HeartSpawnMs: 600
  $name: Heart spawn rate
  $description: Milliseconds between heart spawns (200-5000).
- DailyFetch: true
  $name: Daily new pictures
  $description: >-
    Download fresh pictures from anime imageboards once a day so the pet
    always has new content. Turn off to keep using only the current pool.
- DailyFetchCount: 5
  $name: Pictures per day
  $description: How many new pictures to download each day (1-20).
*/
// ==/WindhawkModSettings==

#include <windhawk_api.h>

#include <windowsx.h>
#include <gdiplus.h>
#include <shlobj.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <random>
#include <string>
#include <vector>

namespace {

constexpr UINT_PTR kTimerId = 1;
constexpr UINT kTimerIntervalMs = 40;
constexpr float kBaseFloatSpeed = 0.0011f;
constexpr float kPi = 3.14159265f;
constexpr int kPadX = 24;
constexpr int kPadBottom = 24;
constexpr int kPadTop = 24;
constexpr int kPadTopHearts = 90;
constexpr int kMaxHearts = 16;
constexpr int kScreenUsageCapPercent = 40;
constexpr int kDefaultMarginX = 20;
constexpr int kDefaultMarginY = 40;
constexpr BYTE kHitAlphaThreshold = 16;
constexpr wchar_t kWindowClassName[] = L"KawaiiDeskWindowClass";
constexpr wchar_t kPlacementFileName[] = L"placement.txt";
constexpr UINT kMsgSettingsChanged = WM_APP + 1;
constexpr UINT kMsgFetchDone = WM_APP + 2;

struct Settings {
    int sizePercent = 55;
    int opacityPercent = 100;
    bool alwaysOnTop = true;
    bool keepOnScreen = true;
    bool floatEnabled = true;
    int floatAmplitude = 9;
    int floatSpeed = 50;
    bool autoSwitch = true;
    int switchSeconds = 15;
    bool transparentOnly = false;
    std::wstring preferredTags;
    std::wstring negativeTags;
    bool fadeIn = true;
    bool wobble = true;
    bool breath = false;
    bool shadow = true;
    bool hearts = true;
    std::wstring cycleOrder = L"random";
    bool pauseOnHover = false;
    int snapDistance = 48;
    std::wstring heartColor = L"#FF5FA0";
    int fadeMs = 300;
    std::wstring defaultCorner = L"bottom-right";
    int wobbleDegrees = 3;
    int breathPercent = 3;
    int shadowOpacity = 45;
    int heartSize = 14;
    int heartSpawnMs = 600;
    bool dailyFetch = true;
    int dailyFetchCount = 5;
};

struct Anim {
    std::wstring sheetFile;
    int cols = 1;
    int rows = 1;
    int fw = 0;
    int fh = 0;
    int n = 0;
    std::vector<int> delays;
    std::vector<std::wstring> tags;
    std::wstring sourceUrl;
};

struct Heart {
    float x;
    float y;
    float vx;
    float vy;
    int age;
    int life;
};

Settings g_settings;
std::vector<std::wstring> g_preferredTags;
std::vector<std::wstring> g_negativeTags;
BYTE g_heartR = 255;
BYTE g_heartG = 95;
BYTE g_heartB = 160;
bool g_hovering = false;

std::vector<Anim> g_anims;
std::vector<int> g_visible;
std::wstring g_storageDir;

std::atomic<bool> g_fetchRunning{false};
std::atomic<bool> g_stopping{false};
HANDLE g_fetchThread = nullptr;
std::vector<std::wstring> g_fetchTags;
int g_fetchCount = 5;
UINT g_dpi = 96;

std::atomic<HWND> g_hwnd{nullptr};
HANDLE g_thread = nullptr;
DWORD g_tid = 0;
HANDLE g_readyEvent = nullptr;
ULONG_PTR g_gdiplusToken = 0;

std::vector<Gdiplus::Bitmap*> g_frames;
int g_curAnim = -1;
int g_frame = 0;
int g_frameAge = 0;
int g_dwellMs = 0;
bool g_paused = false;
ULONGLONG g_fadeStart = 0;

HDC g_memDC = nullptr;
HBITMAP g_dib = nullptr;
void* g_dibBits = nullptr;
int g_sw = 0;
int g_sh = 0;
int g_contentW = 0;
int g_contentH = 0;
int g_padTop = kPadTop;

float g_phase = 0.0f;
int g_x = 0;
int g_y = 0;
bool g_dragging = false;
int g_grabDX = 0;
int g_grabDY = 0;
bool g_userPlaced = false;
bool g_windowReady = false;
ULONGLONG g_lastTick = 0;
ULONGLONG g_lastFetchCheck = 0;

Heart g_hearts[kMaxHearts];
int g_heartCount = 0;
int g_heartSpawnAcc = 0;
Gdiplus::Font* g_heartFont = nullptr;

std::mt19937 g_rng{std::random_device{}()};

int ClampInt(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// Reads an integer setting and keeps it inside the documented range. An
// out-of-range value (a hand-edited settings file, a changed range) is
// clamped rather than replaced by the default, so the user's intent is kept
// as closely as the range allows. A missing setting returns the default from
// the settings block, which is always inside the range.
int SettingInt(const wchar_t* name, int def, int lo, int hi) {
    (void)def;
    return ClampInt(Wh_GetIntSetting(name), lo, hi);
}

bool SettingBool(const wchar_t* name, bool def) {
    int v = Wh_GetIntSetting(name);
    if (v != 0 && v != 1) {
        return def;
    }
    return v != 0;
}

std::wstring SettingString(const wchar_t* name) {
    PCWSTR value = Wh_GetStringSetting(name);
    if (!value) {
        return std::wstring();
    }
    std::wstring copy = value;
    Wh_FreeStringSetting(value);
    return copy;
}

// Scales a design-time pixel value to the current DPI. All padding, margins
// and font sizes are authored at 96 DPI so the pet keeps its proportions on
// 150-200 % displays.
int DpiScale(int v) {
    return MulDiv(v, (int)g_dpi, 96);
}

// GetDpiForWindow only exists from Windows 10 1607, so it is resolved at
// runtime and 96 DPI is assumed where it is missing.
UINT WindowDpi(HWND hwnd) {
    using GetDpiForWindowFn = UINT(WINAPI*)(HWND);
    static GetDpiForWindowFn fn = reinterpret_cast<GetDpiForWindowFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    UINT dpi = fn ? fn(hwnd) : 0;
    return dpi ? dpi : 96;
}

int HexDigit(wchar_t c) {
    if (c >= L'0' && c <= L'9') {
        return c - L'0';
    }
    if (c >= L'a' && c <= L'f') {
        return c - L'a' + 10;
    }
    if (c >= L'A' && c <= L'F') {
        return c - L'A' + 10;
    }
    return -1;
}

void ParseHeartColor(const std::wstring& raw) {
    std::wstring s = raw;
    if (!s.empty() && s[0] == L'#') {
        s.erase(0, 1);
    }
    if (s.size() == 6) {
        int v[6];
        bool ok = true;
        for (int i = 0; i < 6; i++) {
            v[i] = HexDigit(s[i]);
            if (v[i] < 0) {
                ok = false;
                break;
            }
        }
        if (ok) {
            g_heartR = (BYTE)(v[0] * 16 + v[1]);
            g_heartG = (BYTE)(v[2] * 16 + v[3]);
            g_heartB = (BYTE)(v[4] * 16 + v[5]);
            return;
        }
    }
    Wh_Log(L"invalid heart color '%s', using default", raw.c_str());
    g_heartR = 255;
    g_heartG = 95;
    g_heartB = 160;
}

std::wstring ToLowerAscii(const std::wstring& s) {
    std::wstring out = s;
    for (auto& c : out) {
        if (c >= L'A' && c <= L'Z') {
            c = c - L'A' + L'a';
        }
    }
    return out;
}

std::vector<std::wstring> ParseTagList(const std::wstring& raw) {
    std::vector<std::wstring> out;
    size_t start = 0;
    while (start <= raw.size()) {
        size_t pos = raw.find(L',', start);
        if (pos == std::wstring::npos) {
            pos = raw.size();
        }
        std::wstring item = raw.substr(start, pos - start);
        size_t b = item.find_first_not_of(L" \t");
        size_t e = item.find_last_not_of(L" \t");
        if (b != std::wstring::npos) {
            out.push_back(ToLowerAscii(item.substr(b, e - b + 1)));
        }
        start = pos + 1;
    }
    return out;
}

void LoadSettings() {
    g_settings.sizePercent = SettingInt(L"SizePercent", 55, 30, 200);
    g_settings.opacityPercent = SettingInt(L"OpacityPercent", 100, 20, 100);
    g_settings.alwaysOnTop = SettingBool(L"AlwaysOnTop", true);
    g_settings.keepOnScreen = SettingBool(L"KeepOnScreen", true);
    g_settings.floatEnabled = SettingBool(L"FloatEnabled", true);
    g_settings.floatAmplitude = SettingInt(L"FloatAmplitude", 9, 0, 40);
    g_settings.floatSpeed = SettingInt(L"FloatSpeed", 50, 10, 200);
    g_settings.autoSwitch = SettingBool(L"AutoSwitch", true);
    g_settings.switchSeconds = SettingInt(L"SwitchSeconds", 15, 5, 300);
    g_settings.transparentOnly = SettingBool(L"TransparentOnly", false);
    g_settings.preferredTags = SettingString(L"PreferredTags");
    g_settings.negativeTags = SettingString(L"NegativeTags");
    g_settings.fadeIn = SettingBool(L"FadeInEffect", true);
    g_settings.wobble = SettingBool(L"WobbleEffect", true);
    g_settings.breath = SettingBool(L"BreathEffect", false);
    g_settings.shadow = SettingBool(L"ShadowEffect", true);
    g_settings.hearts = SettingBool(L"HeartsEffect", true);
    g_settings.cycleOrder = SettingString(L"CycleOrder");
    if (g_settings.cycleOrder != L"sequential") {
        g_settings.cycleOrder = L"random";
    }
    g_settings.pauseOnHover = SettingBool(L"PauseOnHover", false);
    g_settings.snapDistance = SettingInt(L"SnapDistance", 48, 0, 150);
    g_settings.heartColor = SettingString(L"HeartColor");
    g_settings.fadeMs = SettingInt(L"FadeMs", 300, 0, 2000);
    g_settings.defaultCorner = SettingString(L"DefaultCorner");
    if (g_settings.defaultCorner != L"bottom-left" &&
        g_settings.defaultCorner != L"top-right" &&
        g_settings.defaultCorner != L"top-left") {
        g_settings.defaultCorner = L"bottom-right";
    }
    g_settings.wobbleDegrees = SettingInt(L"WobbleDegrees", 3, 0, 15);
    g_settings.breathPercent = SettingInt(L"BreathPercent", 3, 0, 10);
    g_settings.shadowOpacity = SettingInt(L"ShadowOpacity", 45, 0, 100);
    g_settings.heartSize = SettingInt(L"HeartSize", 14, 8, 40);
    g_settings.heartSpawnMs = SettingInt(L"HeartSpawnMs", 600, 200, 5000);
    g_settings.dailyFetch = SettingBool(L"DailyFetch", true);
    g_settings.dailyFetchCount = SettingInt(L"DailyFetchCount", 5, 1, 20);
    ParseHeartColor(g_settings.heartColor);

    g_preferredTags = ParseTagList(g_settings.preferredTags);
    g_negativeTags = ParseTagList(g_settings.negativeTags);
}

std::vector<std::string> SplitAscii(const std::string& s, char sep) {
    std::vector<std::string> out;
    size_t start = 0;
    while (true) {
        size_t pos = s.find(sep, start);
        if (pos == std::string::npos) {
            out.push_back(s.substr(start));
            break;
        }
        out.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    return out;
}

struct EmbeddedSheet {
    const char* name;
    const char* indexLine;
    const char* b64;
};

static const char kEmbIdx0[] = "konachan_133989.png|2|1|300|188|2|2000,2000|animated,blonde_hair,cat_smile,chibi,japanese_clothes,long_hair,monogatari_(series),oshino_shinobu|https://konachan.net/post/show/133989";
static const char kEmbB640[] =
    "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"
    "RU5ErkJggg==";

static const char kEmbIdx1[] = "safebooru_7378541.png|2|1|300|300|2|100,100|1girl,animated,animated_gif,blush,brown_hair,chibi,chibi_only,long_hair,pom_pom,red_skirt,ribbon,solo,smile,transparent_background,touhou|https://safebooru.org/index.php?page=post&s=view&id=7378541";
static const char kEmbB641[] =
    "iVBORw0KGgoAAAANSUhEUgAAAlgAAAEsCAYAAAAfPc2WAAEAAElEQVR4nOx9B3wc5bX9mZntRaveJUuWbblXjMH03gMBAiEhQPLS"
    "A0kIae+9JC//l568l7wQSCONBJIQIHSS0LEN2Ma99ybL6mW1vczM/3fvzKxWsmTLtlxW/k5+G1mr3dlp3O/sveeeCwgICAgICAgI"
    "CAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgI"
    "CAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgI"
    "CAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAgICAhkIPX/U2DQOaGfuvkQEBAQOBUh"
    "4pWAgEBOBCpliOfpOUFEBQQETiWIeCUgIJATkAf9XgygBoA967mhyJeAgIDAiYaIVwICAjkBizi5ZFn+oiRJ6yVJ6pIkKSZJ2C5J"
    "0s8AlJivsZ3E/RQQEBAQ8UpAQCAnYBGmBZIkbZAkSVcURaef9JBl69/YJ8vyB83XikyWgICAiFcCAgICw8AiSudLkhQmMbskSSkA"
    "KgDNfKiQpBSRLPPvP8wiZjZzG4qZspdNXYTQawmcCIj77PSCiFcCuQzpZO+AwInXMMyWgC6TPKXp51VXXa3/8eFH9ccff0q/7bYP"
    "Wl2EqvV3WZa/OsJgaJEwi3gJCBwrrPsqu3Ms+3eBsQkRrwRyEYqIV6cfJDNgOSVJWsfkSpaZPP37v39NT6b0DNKqrt9//891n9dL"
    "JEszM1y6DHwWwNUArgVwAYB5AOoBFB5Cp2XdbIMFqgICI71ns+Ee4jUCYw8iXgnkGkS8Ot1T7bIsf9LQWclMmu6553O6qup6JJLU"
    "+/qiel9fTA+F4ky0nnzyGb2kuMTSZmkSkSxDm2VptOhn0hTHb5Mk6XFJkn6lKMr7AIwfZjEU2S2BEd+v/A9FuUiSpIckSVoqSdJ+"
    "SZJelWXcB6DAfIkg72MPIl4J5BJEvDqNYWmkPLRAybLMOqu5c+bqwWBUj8VSTKqIZNEjHE4w0SLcdNP7uFxIIngA6ayHpdmyyok6"
    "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";

static const EmbeddedSheet kEmbeddedSheets[] = {
    {"konachan_133989.png", kEmbIdx0, kEmbB640},
    {"safebooru_7378541.png", kEmbIdx1, kEmbB641}
};

int B64Val(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

bool DecodeBase64(const char* in, std::vector<unsigned char>& out) {
    out.clear();
    out.reserve(strlen(in) / 4 * 3);
    int val = 0;
    int valb = -8;
    for (const char* p = in; *p; p++) {
        if (*p == '=' || *p == '\n' || *p == '\r') {
            continue;
        }
        int x = B64Val(*p);
        if (x < 0) {
            return false;
        }
        val = (val << 6) + x;
        valb += 6;
        if (valb >= 0) {
            out.push_back((unsigned char)((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return true;
}

void WriteEmbeddedDefaults() {
    std::wstring framesDir = g_storageDir + L"\\frames";
    CreateDirectoryW(g_storageDir.c_str(), nullptr);
    CreateDirectoryW(framesDir.c_str(), nullptr);
    std::wstring indexPath = framesDir + L"\\index.txt";
    std::ofstream idx(indexPath.c_str(), std::ios::trunc);
    if (!idx) {
        Wh_Log(L"cannot create embedded index");
        return;
    }
    for (const auto& s : kEmbeddedSheets) {
        std::vector<unsigned char> png;
        if (!DecodeBase64(s.b64, png) || png.empty()) {
            Wh_Log(L"embedded decode failed for %hs", s.name);
            continue;
        }
        std::wstring path = framesDir + L"\\";
        for (const char* p = s.name; *p; p++) {
            path.push_back((wchar_t)(unsigned char)*p);
        }
        std::ofstream out(path.c_str(), std::ios::binary | std::ios::trunc);
        if (!out) {
            Wh_Log(L"cannot write embedded %hs", s.name);
            continue;
        }
        out.write(reinterpret_cast<const char*>(png.data()),
                  (std::streamsize)png.size());
        out.close();
        idx << s.indexLine << '\n';
        Wh_Log(L"extracted embedded %hs", s.name);
    }
    idx.close();
}

std::wstring TodayDateString() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t buf[16];
    swprintf(buf, 16, L"%04d-%02d-%02d", (int)st.wYear, (int)st.wMonth,
             (int)st.wDay);
    return buf;
}

std::wstring FetchDatePath() {
    return g_storageDir + L"\\last_fetch.txt";
}

std::string ToUtf8(const std::wstring& w) {
    if (w.empty()) {
        return std::string();
    }
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr,
                                0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), n,
                        nullptr, nullptr);
    return s;
}

std::wstring FromUtf8(const std::string& s) {
    if (s.empty()) {
        return std::wstring();
    }
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr,
                                0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), w.data(), n);
    return w;
}

bool ReadFetchDate(std::wstring& out) {
    std::wstring path = FetchDatePath();
    std::ifstream f(path.c_str());
    if (!f) {
        return false;
    }
    std::string line;
    std::getline(f, line);
    out = FromUtf8(line);
    return !out.empty();
}

void WriteFetchDate(const std::wstring& date) {
    std::wstring path = FetchDatePath();
    std::ofstream f(path.c_str(), std::ios::trunc);
    if (f) {
        f << ToUtf8(date);
    }
}

std::string UrlEncode(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (unsigned char c : s) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' ||
            c == '~') {
            out.push_back((char)c);
        } else {
            char buf[4];
            snprintf(buf, sizeof(buf), "%%%02X", c);
            out += buf;
        }
    }
    return out;
}

std::string JsonGetString(const std::string& obj, const char* key) {
    std::string needle = std::string("\"") + key + "\":";
    size_t p = obj.find(needle);
    if (p == std::string::npos) {
        return std::string();
    }
    p += needle.size();
    // Tolerate whitespace after the colon, as JsonGetInt does.
    while (p < obj.size() && (obj[p] == ' ' || obj[p] == '\t')) {
        p++;
    }
    if (p >= obj.size() || obj[p] != '"') {
        return std::string();
    }
    p++;
    std::string out;
    while (p < obj.size() && obj[p] != '"') {
        if (obj[p] == '\\' && p + 1 < obj.size()) {
            p++;
            char c = obj[p];
            if (c == 'n') {
                out += '\n';
            } else if (c == 't') {
                out += '\t';
            } else if (c == 'u' && p + 4 < obj.size()) {
                p += 4;
                out += '?';
            } else {
                out += c;
            }
        } else {
            out += obj[p];
        }
        p++;
    }
    return out;
}

long long JsonGetInt(const std::string& obj, const char* key) {
    std::string needle = std::string("\"") + key + "\":";
    size_t p = obj.find(needle);
    if (p == std::string::npos) {
        return 0;
    }
    p += needle.size();
    while (p < obj.size() && (obj[p] == ' ' || obj[p] == '\t')) {
        p++;
    }
    bool neg = false;
    if (p < obj.size() && obj[p] == '-') {
        neg = true;
        p++;
    }
    long long v = 0;
    bool any = false;
    while (p < obj.size() && obj[p] >= '0' && obj[p] <= '9') {
        v = v * 10 + (obj[p] - '0');
        p++;
        any = true;
    }
    if (!any) {
        return 0;
    }
    return neg ? -v : v;
}

std::vector<std::string> SplitJsonObjects(const std::string& json) {
    std::vector<std::string> out;
    size_t i = json.find('[');
    if (i == std::string::npos) {
        return out;
    }
    i++;
    while (i < json.size()) {
        while (i < json.size() &&
               (json[i] == ' ' || json[i] == '\n' || json[i] == '\r' ||
                json[i] == '\t' || json[i] == ',')) {
            i++;
        }
        if (i >= json.size() || json[i] == ']') {
            break;
        }
        if (json[i] != '{') {
            i++;
            continue;
        }
        int depth = 0;
        size_t start = i;
        for (; i < json.size(); i++) {
            if (json[i] == '{') {
                depth++;
            } else if (json[i] == '}') {
                depth--;
                if (depth == 0) {
                    i++;
                    break;
                }
            } else if (json[i] == '"') {
                i++;
                while (i < json.size() && json[i] != '"') {
                    if (json[i] == '\\') {
                        i++;
                    }
                    i++;
                }
            }
        }
        out.push_back(json.substr(start, i - start));
    }
    return out;
}

bool TagLooksNsfw(const std::string& tags) {
    static const char* kBad[] = {
        "nsfw",        "hentai",   "explicit", "sex",       "porn",
        "nude",        "nipples",  "pussy",    "penis",     "vagina",
        "rape",        "loli",     "shota",    "ecchi",     "lingerie",
        "topless",     "underwear", "spread",  "paizuri",   "fellatio"};
    std::string t = " " + tags + " ";
    for (const char* b : kBad) {
        std::string pad = std::string(" ") + b;
        size_t p = t.find(pad);
        while (p != std::string::npos) {
            char next = t[p + pad.size()];
            if (next == ' ' || next == ',') {
                return true;
            }
            p = t.find(pad, p + 1);
        }
    }
    return false;
}

// Downloads a URL into memory through Windhawk's own HTTPS helper. Nothing
// is written to the shared %TEMP% folder and URLMon's cache is not used, so
// the transfer leaves no traces outside mod storage.
bool HttpGet(const std::wstring& url, std::vector<char>& out,
             unsigned long long maxBytes) {
    const WH_URL_CONTENT* content = Wh_GetUrlContent(url.c_str(), nullptr);
    if (!content) {
        Wh_Log(L"no content for %s", url.c_str());
        return false;
    }
    bool ok = content->statusCode == 200 && content->data && content->length &&
              content->length <= maxBytes;
    if (!ok && content->statusCode != 200) {
        Wh_Log(L"HTTP %d for %s", content->statusCode, url.c_str());
    }
    if (ok) {
        out.assign(content->data, content->data + content->length);
    }
    Wh_FreeUrlContent(content);
    return ok;
}

CLSID PngClsid() {
    CLSID clsid{};
    UINT num = 0, size = 0;
    Gdiplus::GetImageEncodersSize(&num, &size);
    if (size == 0) {
        return clsid;
    }
    std::vector<BYTE> buf(size);
    auto* info = reinterpret_cast<Gdiplus::ImageCodecInfo*>(buf.data());
    if (Gdiplus::GetImageEncoders(num, size, info) != Gdiplus::Ok) {
        return clsid;
    }
    for (UINT i = 0; i < num; i++) {
        if (wcscmp(info[i].MimeType, L"image/png") == 0) {
            clsid = info[i].Clsid;
            break;
        }
    }
    return clsid;
}

bool ConvertGifToSheet(const std::wstring& gifPath, const std::wstring& pngPath,
                       std::vector<int>& delaysOut, int& cols, int& rows,
                       int& fw, int& fh, int& nOut) {
    Gdiplus::Image img(gifPath.c_str());
    if (img.GetLastStatus() != Gdiplus::Ok) {
        return false;
    }
    GUID dim = Gdiplus::FrameDimensionTime;
    UINT count = img.GetFrameCount(&dim);
    if (count == 0) {
        return false;
    }
    if (count > 80) {
        count = 80;
    }
    UINT w = img.GetWidth();
    UINT h = img.GetHeight();
    if (w < 10 || h < 10 || w > 4000 || h > 4000) {
        return false;
    }
    double scale = 1.0;
    if (w > 300 || h > 300) {
        scale = 300.0 / (double)(w > h ? w : h);
    }
    int tw = (int)(w * scale + 0.5);
    int th = (int)(h * scale + 0.5);
    if (tw < 1) {
        tw = 1;
    }
    if (th < 1) {
        th = 1;
    }

    delaysOut.clear();
    UINT propSize = img.GetPropertyItemSize(PropertyTagFrameDelay);
    std::vector<char> propBuf;
    Gdiplus::PropertyItem* prop = nullptr;
    if (propSize > 0) {
        propBuf.resize(propSize);
        if (img.GetPropertyItem(PropertyTagFrameDelay, propSize,
                                reinterpret_cast<Gdiplus::PropertyItem*>(
                                    propBuf.data())) == Gdiplus::Ok) {
            prop = reinterpret_cast<Gdiplus::PropertyItem*>(propBuf.data());
        }
    }
    for (UINT i = 0; i < count; i++) {
        int d = 100;
        if (prop && prop->type == 4 && prop->length >= (i + 1) * 4 &&
            prop->value) {
            d = reinterpret_cast<int*>(prop->value)[i] * 10;
        }
        if (d < 20) {
            d = 100;
        }
        if (d > 2000) {
            d = 2000;
        }
        delaysOut.push_back(d);
    }

    int n = (int)count;
    cols = (int)ceil(sqrt((double)n));
    if (cols < 1) {
        cols = 1;
    }
    rows = (n + cols - 1) / cols;

    Gdiplus::Bitmap sheet(cols * tw, rows * th, PixelFormat32bppARGB);
    if (sheet.GetLastStatus() != Gdiplus::Ok) {
        return false;
    }
    Gdiplus::Graphics g(&sheet);
    g.SetCompositingMode(Gdiplus::CompositingModeSourceOver);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));
    g.SetInterpolationMode(Gdiplus::InterpolationModeNearestNeighbor);
    for (int i = 0; i < n; i++) {
        if (img.SelectActiveFrame(&dim, (UINT)i) != Gdiplus::Ok) {
            continue;
        }
        Gdiplus::Rect dest((i % cols) * tw, (i / cols) * th, tw, th);
        g.DrawImage(&img, dest, 0, 0, w, h, Gdiplus::UnitPixel);
    }
    CLSID pngClsid = PngClsid();
    CLSID nullClsid{};
    if (memcmp(&pngClsid, &nullClsid, sizeof(CLSID)) == 0) {
        return false;
    }
    if (sheet.Save(pngPath.c_str(), &pngClsid, nullptr) != Gdiplus::Ok) {
        return false;
    }
    fw = tw;
    fh = th;
    nOut = n;
    return true;
}

struct FetchPost {
    std::string src;
    long long id = 0;
    std::string fileUrl;
    std::string tags;
    std::string rating;
    int w = 0;
    int h = 0;
};

bool PostIsUsable(const FetchPost& p, const std::string& existingBlob) {
    if (p.id <= 0 || p.fileUrl.empty()) {
        return false;
    }
    std::string lower = p.fileUrl;
    for (auto& c : lower) {
        c = (char)tolower((unsigned char)c);
    }
    if (lower.find(".gif") == std::string::npos) {
        return false;
    }
    if (p.w < 32 || p.h < 32 || p.w > 1600 || p.h > 1600) {
        return false;
    }
    if (TagLooksNsfw(p.tags)) {
        return false;
    }
    // Fail closed: a post whose rating cannot be read is not provably safe.
    // The three sources spell this as "s"/"q"/"e", "safe"/"questionable"/
    // "explicit" or "g"/"s"/"q"/"e", so the first letter is enough.
    char r = p.rating.empty() ? '\0'
                              : (char)tolower((unsigned char)p.rating[0]);
    if (r != 's' && r != 'g') {
        return false;
    }
    char key[64];
    snprintf(key, sizeof(key), "|%s_%lld|", p.src.c_str(), p.id);
    if (existingBlob.find(key) != std::string::npos) {
        return false;
    }
    return true;
}

std::string BuildExistingBlob() {
    std::string blob;
    std::wstring indexPath = g_storageDir + L"\\frames\\index.txt";
    std::ifstream f(indexPath.c_str());
    std::string line;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        size_t bar = line.find('|');
        std::string name =
            bar == std::string::npos ? line : line.substr(0, bar);
        size_t dot = name.find('.');
        if (dot != std::string::npos) {
            name = name.substr(0, dot);
        }
        blob += "|";
        blob += name;
        blob += "|";
    }
    return blob;
}

std::vector<std::string> BuildQueries() {
    std::vector<std::string> queries;
    if (!g_fetchTags.empty()) {
        for (const auto& t : g_fetchTags) {
            queries.push_back(ToUtf8(t) + " animated");
        }
    } else {
        queries.push_back("catgirl animated");
        queries.push_back("neko animated");
        queries.push_back("cat_ears animated");
    }
    return queries;
}

void CollectPosts(const std::string& src, const std::string& json,
                  std::vector<FetchPost>& out) {
    for (const auto& obj : SplitJsonObjects(json)) {
        FetchPost p;
        p.src = src;
        p.id = JsonGetInt(obj, "id");
        p.fileUrl = JsonGetString(obj, "file_url");
        p.tags = JsonGetString(obj, "tags");
        p.rating = JsonGetString(obj, "rating");
        p.w = (int)JsonGetInt(obj, "width");
        p.h = (int)JsonGetInt(obj, "height");
        if (p.fileUrl.empty()) {
            std::string dir = JsonGetString(obj, "directory");
            std::string image = JsonGetString(obj, "image");
            if (!dir.empty() && !image.empty()) {
                p.fileUrl = "https://safebooru.org/images/" + dir + "/" + image;
            }
        }
        out.push_back(std::move(p));
    }
}

bool FetchJson(const std::wstring& url, std::string& out) {
    std::vector<char> body;
    if (!HttpGet(url, body, 4ull * 1024 * 1024)) {
        return false;
    }
    out.assign(body.begin(), body.end());
    return !out.empty();
}

// Writes a downloaded body to a file inside mod storage.
bool WriteFileBytes(const std::wstring& path, const std::vector<char>& data) {
    std::ofstream f(path.c_str(), std::ios::binary | std::ios::trunc);
    if (!f) {
        return false;
    }
    f.write(data.data(), static_cast<std::streamsize>(data.size()));
    return f.good();
}

// Index entry file names are turned into paths, and part of the index comes
// from the network. Only "<source>_<id>.png" is ever accepted, which rules
// out path separators and dot sequences.
bool IsSheetFileName(const std::string& name) {
    const std::string suffix = ".png";
    if (name.size() <= suffix.size() ||
        name.compare(name.size() - suffix.size(), suffix.size(), suffix) !=
            0) {
        return false;
    }
    for (size_t i = 0; i < name.size() - suffix.size(); i++) {
        char c = name[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                  (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

void TrimIndexPool() {
    std::wstring indexPath = g_storageDir + L"\\frames\\index.txt";
    std::ifstream in(indexPath.c_str());
    if (!in) {
        return;
    }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) {
            lines.push_back(line);
        }
    }
    in.close();
    const size_t kMax = 300;
    if (lines.size() <= kMax) {
        return;
    }
    static const char* kKeep[] = {"konachan_133989.png", "safebooru_7378541.png"};
    size_t excess = lines.size() - kMax;
    std::vector<std::string> kept;
    std::vector<std::string> removed;
    for (const auto& l : lines) {
        size_t bar = l.find('|');
        std::string name = bar == std::string::npos ? l : l.substr(0, bar);
        bool protect = false;
        for (const char* k : kKeep) {
            if (name == k) {
                protect = true;
                break;
            }
        }
        if (excess > 0 && !protect) {
            removed.push_back(name);
            excess--;
        } else {
            kept.push_back(l);
        }
    }
    std::ofstream out(indexPath.c_str(), std::ios::trunc);
    for (const auto& l : kept) {
        out << l << '\n';
    }
    out.close();
    for (const auto& name : removed) {
        if (!IsSheetFileName(name)) {
            // The line is dropped from the index either way; only the file
            // removal is skipped, so a crafted line cannot delete a file.
            Wh_Log(L"skipping suspicious index entry during trim");
            continue;
        }
        std::string stem = name.substr(0, name.size() - 4);
        DeleteFileW((g_storageDir + L"\\frames\\" + FromUtf8(name)).c_str());
        // The original GIF is kept only while its sheet is in the pool.
        DeleteFileW(
            (g_storageDir + L"\\gifs\\" + FromUtf8(stem + ".gif")).c_str());
    }
    if (!removed.empty()) {
        Wh_Log(L"trimmed %u old pictures from pool",
               (unsigned)removed.size());
    }
}

// Server strings end up in a line-based index file. Only the characters the
// index format allows are kept, so a hostile response cannot inject an extra
// line or a path separator. Booru tags arrive space separated and the index
// splits the field on commas, so blanks become commas here as well.
std::string SanitizeTagField(const std::string& in) {
    std::string out;
    out.reserve(in.size());
    for (unsigned char c : in) {
        if (c == ' ' || c == '\t') {
            if (!out.empty() && out.back() != ',') {
                out.push_back(',');
            }
        } else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                   (c >= '0' && c <= '9') || c == '_' || c == '(' ||
                   c == ')' || c == '!' || c == '\'' || c == '.' || c == '-') {
            out.push_back(static_cast<char>(c));
        }
    }
    while (!out.empty() && out.back() == ',') {
        out.pop_back();
    }
    return out;
}

void AppendIndexLine(const std::string& line) {
    std::wstring indexPath = g_storageDir + L"\\frames\\index.txt";
    std::ofstream f(indexPath.c_str(), std::ios::app);
    if (f) {
        f << line << '\n';
    }
}

// The fetch runs on its own thread while the UI thread may be closing, so
// the window handle is copied once here instead of being used directly.
void PostFetchDone() {
    HWND hwnd = g_hwnd;
    if (hwnd) {
        PostMessageW(hwnd, kMsgFetchDone, 0, 0);
    }
}

void FetchWorker() {
    Wh_Log(L"daily fetch starting (count=%d)", g_fetchCount);
    // The UI thread draws from g_rng on every tick; shuffling must not
    // share it with that thread.
    std::mt19937 rng{std::random_device{}()};

    std::string existing = BuildExistingBlob();
    std::vector<FetchPost> candidates;
    auto queries = BuildQueries();

    struct Source {
        const char* src;
        const char* fmt;
    };
    const Source kSources[] = {
        {"yandere", "https://yande.re/post.json?tags=%s&limit=100&pid=0"},
        {"konachan", "https://konachan.net/post.json?tags=%s&limit=100&pid=0"},
        {"safebooru",
         "https://safebooru.org/index.php?page=dapi&s=post&q=index&json=1"
         "&tags=%s&limit=100&pid=0"},
    };

    for (const auto& q : queries) {
        if (g_stopping) {
            break;
        }
        std::string enc = UrlEncode(q);
        for (const auto& src : kSources) {
            if (g_stopping) {
                break;
            }
            char url[512];
            snprintf(url, sizeof(url), src.fmt, enc.c_str());
            std::string json;
            if (!FetchJson(FromUtf8(url), json)) {
                continue;
            }
            size_t before = candidates.size();
            CollectPosts(src.src, json, candidates);
            Wh_Log(L"fetch %hs [%hs]: +%u", src.src, q.c_str(),
                   (unsigned)(candidates.size() - before));
        }
    }

    if (g_stopping) {
        // No fetch date is written, so the next start tries again.
        g_fetchRunning = false;
        return;
    }

    std::vector<FetchPost> usable;
    for (const auto& p : candidates) {
        if (PostIsUsable(p, existing)) {
            usable.push_back(p);
        }
    }
    if (usable.empty()) {
        Wh_Log(L"daily fetch: no usable posts");
        WriteFetchDate(TodayDateString());
        g_fetchRunning = false;
        PostFetchDone();
        return;
    }

    std::shuffle(usable.begin(), usable.end(), rng);
    if (g_settings.transparentOnly) {
        // Pictures the transparent-only filter would hide are picked last,
        // so as many downloads as possible actually show up.
        std::stable_partition(
            usable.begin(), usable.end(), [](const FetchPost& p) {
                return p.tags.find("transparent_background") !=
                       std::string::npos;
            });
    }

    int target = g_fetchCount;
    int added = 0;
    std::wstring framesDir = g_storageDir + L"\\frames";
    std::wstring gifsDir = g_storageDir + L"\\gifs";
    CreateDirectoryW(framesDir.c_str(), nullptr);
    CreateDirectoryW(gifsDir.c_str(), nullptr);

    for (const auto& p : usable) {
        if (g_stopping || added >= target) {
            break;
        }
        char nameA[80];
        snprintf(nameA, sizeof(nameA), "%s_%lld", p.src.c_str(), p.id);
        std::string base = nameA;

        std::vector<char> gifData;
        if (!HttpGet(FromUtf8(p.fileUrl), gifData, 6ull * 1024 * 1024)) {
            continue;
        }
        if (gifData.size() < 4 || memcmp(gifData.data(), "GIF8", 4) != 0) {
            Wh_Log(L"not a GIF: %hs", p.fileUrl.c_str());
            continue;
        }

        // The GIF is kept in mod storage: it is the source for "Save
        // picture", and it is deleted together with its sheet later.
        std::wstring gifPath = gifsDir + L"\\" + FromUtf8(base + ".gif");
        if (!WriteFileBytes(gifPath, gifData)) {
            Wh_Log(L"cannot write %hs.gif", base.c_str());
            continue;
        }

        std::wstring pngPath = framesDir + L"\\" + FromUtf8(base + ".png");
        std::vector<int> delays;
        int cols = 1, rows = 1, fw = 0, fh = 0, n = 0;
        if (!ConvertGifToSheet(gifPath, pngPath, delays, cols, rows, fw, fh,
                               n)) {
            DeleteFileW(gifPath.c_str());
            DeleteFileW(pngPath.c_str());
            continue;
        }

        std::string delaysField;
        for (size_t i = 0; i < delays.size(); i++) {
            if (i) {
                delaysField += ",";
            }
            delaysField += std::to_string(delays[i]);
        }
        // Whole tags only: a half tag would never match a filter, and the
        // cut must not break the line format.
        std::string tags = SanitizeTagField(p.tags);
        const size_t kMaxTagField = 400;
        if (tags.size() > kMaxTagField) {
            size_t cut = tags.find_last_of(',', kMaxTagField);
            tags.resize(cut == std::string::npos ? kMaxTagField : cut);
        }
        std::string srcUrl;
        if (p.src == "yandere") {
            srcUrl = "https://yande.re/post/show/" + std::to_string(p.id);
        } else if (p.src == "konachan") {
            srcUrl = "https://konachan.net/post/show/" + std::to_string(p.id);
        } else if (p.src == "safebooru") {
            srcUrl =
                "https://safebooru.org/index.php?page=post&s=view&id=" +
                std::to_string(p.id);
        }
        std::string line = base + ".png|" + std::to_string(cols) + "|" +
                           std::to_string(rows) + "|" + std::to_string(fw) +
                           "|" + std::to_string(fh) + "|" +
                           std::to_string(n) + "|" + delaysField + "|" +
                           tags + "|" + srcUrl;
        AppendIndexLine(line);
        added++;
        Wh_Log(L"daily fetch added %hs (%d frames)", base.c_str(), n);
    }

    TrimIndexPool();
    if (!g_stopping) {
        WriteFetchDate(TodayDateString());
    }
    Wh_Log(L"daily fetch done: +%d pictures", added);
    g_fetchRunning = false;
    PostFetchDone();
}

DWORD WINAPI FetchThreadProc(LPVOID) {
    FetchWorker();
    return 0;
}

// Starts the daily fetch at most once per local date. The thread handle is
// kept so mod uninit can wait for the worker instead of letting it outlive
// the mod.
void MaybeStartDailyFetch() {
    if (g_stopping || !g_settings.dailyFetch || g_storageDir.empty()) {
        return;
    }
    bool expected = false;
    if (!g_fetchRunning.compare_exchange_strong(expected, true)) {
        return;
    }
    std::wstring last;
    if (ReadFetchDate(last) && last == TodayDateString()) {
        g_fetchRunning = false;
        return;
    }
    g_fetchTags = g_preferredTags;
    g_fetchCount = g_settings.dailyFetchCount;
    // g_fetchRunning was false, so a previous worker has finished and its
    // handle can be replaced.
    if (g_fetchThread) {
        CloseHandle(g_fetchThread);
        g_fetchThread = nullptr;
    }
    g_fetchThread =
        CreateThread(nullptr, 0, FetchThreadProc, nullptr, 0, nullptr);
    if (!g_fetchThread) {
        Wh_Log(L"fetch thread create failed: %d", GetLastError());
        g_fetchRunning = false;
    }
}

bool AnimHasTag(const Anim& anim, const std::wstring& tag) {
    for (const auto& t : anim.tags) {
        if (t == tag) {
            return true;
        }
    }
    return false;
}

bool AnimMatchesAny(const Anim& anim, const std::vector<std::wstring>& tags) {
    for (const auto& tag : tags) {
        if (AnimHasTag(anim, tag)) {
            return true;
        }
    }
    return false;
}

bool AnimIsNsfw(const Anim& anim) {
    return AnimHasTag(anim, L"nsfw");
}

bool AnimIsTransparent(const Anim& anim) {
    for (const auto& t : anim.tags) {
        if (t.find(L"transparent") != std::wstring::npos) {
            return true;
        }
    }
    return false;
}

void BuildVisibleList() {
    std::vector<int> list;
    list.reserve(g_anims.size());
    for (int i = 0; i < (int)g_anims.size(); i++) {
        list.push_back(i);
    }

    auto filter = [&](auto predicate) {
        std::vector<int> kept;
        kept.reserve(list.size());
        for (int i : list) {
            if (predicate(g_anims[i])) {
                kept.push_back(i);
            }
        }
        if (!kept.empty()) {
            list = std::move(kept);
        } else {
            Wh_Log(L"filter emptied the pool, keeping previous %u pictures",
                   (unsigned)list.size());
        }
    };

    filter([](const Anim& a) { return !AnimIsNsfw(a); });
    if (g_settings.transparentOnly) {
        filter([](const Anim& a) { return AnimIsTransparent(a); });
    }
    if (!g_preferredTags.empty()) {
        filter([](const Anim& a) { return AnimMatchesAny(a, g_preferredTags); });
    }
    if (!g_negativeTags.empty()) {
        filter([](const Anim& a) { return !AnimMatchesAny(a, g_negativeTags); });
    }

    g_visible = std::move(list);
    Wh_Log(L"visible pictures: %u of %u (transparentOnly=%d)",
           (unsigned)g_visible.size(), (unsigned)g_anims.size(),
           (int)g_settings.transparentOnly);
}

bool LoadIndex() {
    wchar_t buffer[1024] = {};
    size_t len = Wh_GetModStoragePath(buffer, ARRAYSIZE(buffer));
    if (len == 0) {
        Wh_Log(L"Wh_GetModStoragePath failed");
        return false;
    }
    g_storageDir.assign(buffer, len);

    std::wstring indexPath = g_storageDir + L"\\frames\\index.txt";
    if (GetFileAttributesW(indexPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        WriteEmbeddedDefaults();
    }
    std::ifstream file(indexPath.c_str());
    if (!file) {
        Wh_Log(L"index.txt not found in %s", g_storageDir.c_str());
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        auto parts = SplitAscii(line, '|');
        if (parts.size() < 7) {
            continue;
        }
        Anim anim;
        anim.sheetFile.assign(parts[0].begin(), parts[0].end());
        try {
            anim.cols = std::stoi(parts[1]);
            anim.rows = std::stoi(parts[2]);
            anim.fw = std::stoi(parts[3]);
            anim.fh = std::stoi(parts[4]);
            anim.n = std::stoi(parts[5]);
        } catch (...) {
            continue;
        }
        for (const auto& d : SplitAscii(parts[6], ',')) {
            try {
                anim.delays.push_back(std::stoi(d));
            } catch (...) {
            }
        }
        if (anim.n <= 0 || anim.fw <= 0 || anim.fh <= 0 || anim.cols <= 0 ||
            anim.delays.empty()) {
            continue;
        }
        if (parts.size() >= 8) {
            for (const auto& t : SplitAscii(parts[7], ',')) {
                if (!t.empty()) {
                    anim.tags.push_back(ToLowerAscii(
                        std::wstring(t.begin(), t.end())));
                }
            }
        }
        if (parts.size() >= 9) {
            anim.sourceUrl.assign(parts[8].begin(), parts[8].end());
        }
        g_anims.push_back(std::move(anim));
    }
    Wh_Log(L"loaded %u animations", (unsigned)g_anims.size());
    return !g_anims.empty();
}

void FreeFrames() {
    for (auto* frame : g_frames) {
        delete frame;
    }
    g_frames.clear();
    g_curAnim = -1;
}

void FreeSurface() {
    if (g_memDC) {
        DeleteDC(g_memDC);
        g_memDC = nullptr;
    }
    if (g_dib) {
        DeleteObject(g_dib);
    }
    g_dib = nullptr;
    g_dibBits = nullptr;
    g_sw = 0;
    g_sh = 0;
}

bool EnsureSurface(int w, int h) {
    if (g_memDC && g_sw == w && g_sh == h) {
        return true;
    }
    FreeSurface();
    g_memDC = CreateCompatibleDC(nullptr);
    if (!g_memDC) {
        Wh_Log(L"CreateCompatibleDC failed: %d", GetLastError());
        return false;
    }
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    g_dib = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &g_dibBits, nullptr, 0);
    if (!g_dib || !g_dibBits) {
        Wh_Log(L"CreateDIBSection failed: %d", GetLastError());
        FreeSurface();
        return false;
    }
    SelectObject(g_memDC, g_dib);
    g_sw = w;
    g_sh = h;
    return true;
}

// Work area of the monitor the pet is on, so a second monitor behaves like
// the primary one. Falls back to the primary work area while the position is
// still unknown.
RECT GetWorkArea() {
    POINT center = {g_x + g_sw / 2, g_y + g_sh / 2};
    HMONITOR monitor = MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (GetMonitorInfo(monitor, &info)) {
        return info.rcWork;
    }
    RECT rc = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &rc, 0);
    return rc;
}

// Bounds the pet is clamped to. With "Keep on screen" on that is the work
// area of its monitor, so it never hides under the taskbar; with it off the
// pet may leave the work area but never the virtual desktop, so it always
// stays reachable.
RECT GetBounds() {
    if (g_settings.keepOnScreen) {
        return GetWorkArea();
    }
    RECT rc = {};
    rc.left = GetSystemMetrics(SM_XVIRTUALSCREEN);
    rc.top = GetSystemMetrics(SM_YVIRTUALSCREEN);
    rc.right = rc.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    rc.bottom = rc.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    return rc;
}

float CurrentScale() {
    float scale = g_settings.sizePercent / 100.0f;
    RECT workArea = GetWorkArea();
    int availW = workArea.right - workArea.left - 2 * DpiScale(kPadX);
    int availH = workArea.bottom - workArea.top - DpiScale(kPadTopHearts) -
                 DpiScale(kPadBottom);
    const Anim& anim = g_anims[g_curAnim];
    if (anim.fw > 0 && availW * 100 / anim.fw < kScreenUsageCapPercent) {
        scale = (float)(availW * kScreenUsageCapPercent) / (anim.fw * 100);
    }
    if (anim.fh > 0 && availH * 100 / anim.fh < kScreenUsageCapPercent) {
        float cap = (float)(availH * kScreenUsageCapPercent) / (anim.fh * 100);
        if (cap < scale) {
            scale = cap;
        }
    }
    return scale;
}

void LayoutSurface() {
    const Anim& anim = g_anims[g_curAnim];
    float scale = CurrentScale();
    g_contentW = std::max(1, (int)std::lround(anim.fw * scale));
    g_contentH = std::max(1, (int)std::lround(anim.fh * scale));
    g_padTop = g_settings.hearts ? DpiScale(kPadTopHearts) : DpiScale(kPadTop);
    int w = g_contentW + 2 * DpiScale(kPadX);
    int h = g_padTop + g_contentH + DpiScale(kPadBottom);
    EnsureSurface(w, h);
}

void DrawHearts(Gdiplus::Graphics& gfx) {
    if (!g_heartFont) {
        return;
    }
    for (int i = 0; i < g_heartCount; i++) {
        const Heart& h = g_hearts[i];
        float t = (float)h.age / h.life;
        float a = t < 0.25f ? t / 0.25f : (1.0f - t) / 0.75f;
        if (a <= 0.0f) {
            continue;
        }
        Gdiplus::SolidBrush brush(Gdiplus::Color(
            (BYTE)(a * 230.0f), g_heartR, g_heartG, g_heartB));
        gfx.DrawString(L"♥", -1, g_heartFont, Gdiplus::PointF(h.x, h.y),
                       &brush);
    }
}

void RenderFrame(int fi) {
    if (!g_dibBits || g_curAnim < 0 || fi < 0 || fi >= (int)g_frames.size()) {
        return;
    }

    Gdiplus::Bitmap surface(g_sw, g_sh, g_sw * 4, PixelFormat32bppPARGB,
                            static_cast<BYTE*>(g_dibBits));
    Gdiplus::Graphics gfx(&surface);
    gfx.SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
    gfx.Clear(Gdiplus::Color(0, 0, 0, 0));
    gfx.SetCompositingMode(Gdiplus::CompositingModeSourceOver);

    float breathScale = g_settings.breath
                            ? 1.0f + (g_settings.breathPercent / 100.0f) *
                                         std::sin(g_phase * 1.7f)
                            : 1.0f;
    int w = std::max(1, (int)std::lround(g_contentW * breathScale));
    int h = std::max(1, (int)std::lround(g_contentH * breathScale));
    int cx = DpiScale(kPadX) + (g_sw - 2 * DpiScale(kPadX) - w) / 2;
    int cy = g_padTop + (g_sh - g_padTop - DpiScale(kPadBottom) - h) / 2;

    if (g_settings.shadow) {
        Gdiplus::ColorMatrix matrix = {};
        matrix.m[3][3] = g_settings.shadowOpacity / 100.0f;
        Gdiplus::ImageAttributes attrs;
        attrs.SetColorMatrix(&matrix);
        gfx.DrawImage(g_frames[fi],
                      Gdiplus::Rect(cx + 5, cy + 6, w, h), 0, 0,
                      g_anims[g_curAnim].fw, g_anims[g_curAnim].fh,
                      Gdiplus::UnitPixel, &attrs);
    }

    Gdiplus::GraphicsState state = gfx.Save();
    if (g_settings.wobble) {
        float angle = std::sin(g_phase * 1.3f) * (float)g_settings.wobbleDegrees;
        gfx.TranslateTransform(cx + w / 2.0f, cy + h / 2.0f);
        gfx.RotateTransform(angle);
        gfx.TranslateTransform(-(cx + w / 2.0f), -(cy + h / 2.0f));
    }
    bool scaled = w != g_anims[g_curAnim].fw || h != g_anims[g_curAnim].fh;
    gfx.SetInterpolationMode(scaled ? Gdiplus::InterpolationModeHighQualityBicubic
                                    : Gdiplus::InterpolationModeNearestNeighbor);
    gfx.DrawImage(g_frames[fi], Gdiplus::Rect(cx, cy, w, h), 0, 0,
                  g_anims[g_curAnim].fw, g_anims[g_curAnim].fh,
                  Gdiplus::UnitPixel);
    gfx.Restore(state);

    DrawHearts(gfx);
}

void Reposition() {
    RECT workArea = GetWorkArea();
    bool right = g_settings.defaultCorner.find(L"right") != std::wstring::npos;
    bool bottom =
        g_settings.defaultCorner.find(L"bottom") != std::wstring::npos;
    g_x = right ? workArea.right - g_sw - DpiScale(kDefaultMarginX)
                : workArea.left + DpiScale(kDefaultMarginX);
    g_y = bottom ? workArea.bottom - g_sh - DpiScale(kDefaultMarginY)
                 : workArea.top + DpiScale(kDefaultMarginY);
}

int BobAmplitude() {
    return g_settings.floatEnabled ? g_settings.floatAmplitude : 0;
}

void ClampToWorkArea() {
    RECT workArea = GetBounds();
    int amp = BobAmplitude();
    int loX = workArea.left;
    int hiX = workArea.right - g_sw;
    int loY = workArea.top + amp;
    int hiY = workArea.bottom - g_sh - amp;
    if (hiX < loX) {
        g_x = workArea.left;
    } else {
        g_x = ClampInt(g_x, loX, hiX);
    }
    if (hiY < loY) {
        g_y = workArea.top;
    } else {
        g_y = ClampInt(g_y, loY, hiY);
    }
}

void RestoreAnchor(int oldX, int oldY, int oldW, int oldH) {
    RECT workArea = GetBounds();
    int amp = BobAmplitude();
    int lGap = oldX - workArea.left;
    int rGap = workArea.right - (oldX + oldW);
    int tGap = oldY - workArea.top;
    int bGap = workArea.bottom - (oldY + oldH);
    int dockGap = g_settings.snapDistance > 0 ? g_settings.snapDistance : -1;
    if (std::min(lGap, rGap) <= dockGap) {
        g_x = (lGap <= rGap) ? workArea.left : workArea.right - g_sw;
    } else {
        g_x = oldX + (oldW - g_sw) / 2;
    }
    if (std::min(tGap, bGap) <= dockGap) {
        g_y = (tGap <= bGap) ? workArea.top + amp
                             : workArea.bottom - g_sh - amp;
    } else {
        g_y = oldY + (oldH - g_sh) / 2;
    }
    ClampToWorkArea();
}

void SnapToDock() {
    if (g_settings.snapDistance <= 0) {
        ClampToWorkArea();
        return;
    }
    RECT workArea = GetBounds();
    int amp = BobAmplitude();
    int snap = g_settings.snapDistance;
    int lGap = g_x - workArea.left;
    int rGap = workArea.right - (g_x + g_sw);
    if (std::min(lGap, rGap) <= snap) {
        g_x = (lGap <= rGap) ? workArea.left : workArea.right - g_sw;
    }
    int tGap = g_y - workArea.top;
    int bGap = workArea.bottom - (g_y + g_sh);
    if (std::min(tGap, bGap) <= snap) {
        g_y = (tGap <= bGap) ? workArea.top + amp
                             : workArea.bottom - g_sh - amp;
    }
}

int FloatOffsetPx() {
    if (!g_settings.floatEnabled) {
        return 0;
    }
    return (int)std::round(std::sin(g_phase) * g_settings.floatAmplitude);
}

BYTE CurrentWindowAlpha() {
    float fade = 1.0f;
    if (g_settings.fadeIn && g_settings.fadeMs > 0) {
        ULONGLONG elapsed = GetTickCount64() - g_fadeStart;
        if (elapsed < (ULONGLONG)g_settings.fadeMs) {
            fade = (float)elapsed / (float)g_settings.fadeMs;
        }
    }
    int alpha = (int)std::lround(g_settings.opacityPercent * fade * 2.55f);
    return (BYTE)ClampInt(alpha, 1, 255);
}

void Present() {
    if (!g_hwnd || !g_memDC || g_sw <= 0) {
        return;
    }
    // While the pet is being dragged it must be free to cross onto another
    // monitor; clamping resumes on release, against the monitor it landed on.
    if (!g_dragging) {
        ClampToWorkArea();
    }
    POINT pos = {g_x, g_y + FloatOffsetPx()};
    SIZE size = {g_sw, g_sh};
    POINT origin = {0, 0};
    BLENDFUNCTION blend = {};
    blend.BlendOp = AC_SRC_OVER;
    blend.SourceConstantAlpha = CurrentWindowAlpha();
    blend.AlphaFormat = AC_SRC_ALPHA;
    UpdateLayeredWindow(g_hwnd, nullptr, &pos, &size, g_memDC, &origin, 0,
                        &blend, ULW_ALPHA);
}

int PickNextVisible() {
    if (g_visible.size() <= 1) {
        return g_curAnim;
    }
    if (g_settings.cycleOrder == L"sequential") {
        for (size_t i = 0; i < g_visible.size(); i++) {
            if (g_visible[i] == g_curAnim) {
                return g_visible[(i + 1) % g_visible.size()];
            }
        }
        return g_visible[0];
    }
    std::uniform_int_distribution<size_t> dist(0, g_visible.size() - 1);
    int idx = g_curAnim;
    for (int tries = 0; tries < 16 && idx == g_curAnim; tries++) {
        idx = g_visible[dist(g_rng)];
    }
    return idx;
}

bool LoadAnim(int idx) {
    if (idx < 0 || idx >= (int)g_anims.size()) {
        return false;
    }
    const Anim& anim = g_anims[idx];
    std::wstring path = g_storageDir + L"\\frames\\" + anim.sheetFile;
    Gdiplus::Bitmap sheet(path.c_str());
    if (sheet.GetLastStatus() != Gdiplus::Ok) {
        Wh_Log(L"failed to load %s", path.c_str());
        return false;
    }
    std::vector<Gdiplus::Bitmap*> frames;
    for (int i = 0; i < anim.n; i++) {
        int cx = (i % anim.cols) * anim.fw;
        int cy = (i / anim.cols) * anim.fh;
        Gdiplus::Bitmap* frame =
            sheet.Clone(cx, cy, anim.fw, anim.fh, PixelFormat32bppARGB);
        if (!frame || frame->GetLastStatus() != Gdiplus::Ok) {
            delete frame;
            for (auto* f : frames) {
                delete f;
            }
            Wh_Log(L"frame clone failed for %s", anim.sheetFile.c_str());
            return false;
        }
        frames.push_back(frame);
    }
    if (frames.empty()) {
        return false;
    }

    FreeFrames();
    g_frames = std::move(frames);
    g_curAnim = idx;
    g_frame = 0;
    g_frameAge = 0;
    g_dwellMs = 0;
    g_fadeStart = GetTickCount64();
    LayoutSurface();
    RenderFrame(0);
    return true;
}

void SwitchToAnim(int idx) {
    int oldX = g_x;
    int oldY = g_y;
    int oldW = g_sw;
    int oldH = g_sh;
    if (!LoadAnim(idx)) {
        return;
    }
    if (oldW > 0 && oldH > 0) {
        RestoreAnchor(oldX, oldY, oldW, oldH);
    }
    Present();
}

bool IsCurrentVisible() {
    for (int i : g_visible) {
        if (i == g_curAnim) {
            return true;
        }
    }
    return false;
}

void LoadPlacement() {
    std::wstring path = g_storageDir + L"\\" + kPlacementFileName;
    std::ifstream file(path.c_str());
    int x = 0;
    int y = 0;
    if (file >> x >> y) {
        g_x = x;
        g_y = y;
        g_userPlaced = true;
        Wh_Log(L"placement loaded: %d,%d", x, y);
    } else {
        Wh_Log(L"placement not loaded from %s", path.c_str());
    }
}

void SavePlacement() {
    if (!g_userPlaced || g_storageDir.empty()) {
        return;
    }
    std::ofstream file((g_storageDir + L"\\" + kPlacementFileName).c_str(),
                       std::ios::trunc);
    if (!file) {
        Wh_Log(L"cannot write placement file");
        return;
    }
    file << g_x << ' ' << g_y;
}

std::wstring CurrentGifPath() {
    if (g_curAnim < 0) {
        return std::wstring();
    }
    std::wstring sheet = g_anims[g_curAnim].sheetFile;
    if (sheet.size() > 4) {
        sheet.resize(sheet.size() - 4);
    }
    return g_storageDir + L"\\gifs\\" + sheet + L".gif";
}

void SaveCurrentPicture() {
    std::wstring src = CurrentGifPath();
    WCHAR pictures[MAX_PATH] = {};
    if (src.empty() ||
        FAILED(SHGetFolderPathW(nullptr, CSIDL_MYPICTURES | CSIDL_FLAG_CREATE,
                                nullptr, SHGFP_TYPE_CURRENT, pictures))) {
        MessageBoxW(g_hwnd, L"Could not find the Pictures folder.",
                    kWindowClassName, MB_ICONERROR);
        return;
    }
    std::wstring dir = std::wstring(pictures) + L"\\KawaiiDesk";
    CreateDirectoryW(dir.c_str(), nullptr);
    size_t slash = src.find_last_of(L"\\");
    std::wstring dest = dir + L"\\" + (slash == std::wstring::npos ? src : src.substr(slash));
    if (CopyFileW(src.c_str(), dest.c_str(), FALSE)) {
        MessageBoxW(g_hwnd, dest.c_str(), L"Picture saved", MB_OK | MB_ICONINFORMATION);
    } else {
        Wh_Log(L"CopyFile failed: %d", GetLastError());
        MessageBoxW(g_hwnd, L"Could not copy the picture file.",
                    kWindowClassName, MB_ICONERROR);
    }
}

void ViewOnBooru() {
    if (g_curAnim < 0 || g_anims[g_curAnim].sourceUrl.empty()) {
        return;
    }
    HINSTANCE ret = ShellExecuteW(nullptr, L"open",
                                  g_anims[g_curAnim].sourceUrl.c_str(),
                                  nullptr, nullptr, SW_SHOWNORMAL);
    if ((INT_PTR)ret <= 32) {
        Wh_Log(L"ShellExecute failed for %s",
               g_anims[g_curAnim].sourceUrl.c_str());
    }
}

bool UpdateHearts(int dt) {
    if (!g_settings.hearts) {
        bool hadHearts = g_heartCount > 0;
        g_heartCount = 0;
        g_heartSpawnAcc = 0;
        return hadHearts;
    }
    bool changed = false;
    g_heartSpawnAcc += dt;
    if (g_heartSpawnAcc >= g_settings.heartSpawnMs) {
        g_heartSpawnAcc = 0;
        if (g_heartCount < kMaxHearts) {
            std::uniform_int_distribution<int> countDist(1, 2);
            int spawn = std::min(countDist(g_rng), kMaxHearts - g_heartCount);
            std::uniform_int_distribution<int> xDist(0, std::max(1, g_contentW));
            std::uniform_int_distribution<int> yDist(0, std::max(1, g_contentH / 2));
            std::uniform_int_distribution<int> vxDist(-12, 12);
            std::uniform_int_distribution<int> vyDist(-38, -22);
            std::uniform_int_distribution<int> lifeDist(1800, 2400);
            for (int i = 0; i < spawn; i++) {
                Heart& h = g_hearts[g_heartCount++];
                h.x = (float)(DpiScale(kPadX) + xDist(g_rng));
                h.y = (float)(g_padTop + yDist(g_rng));
                h.vx = (float)vxDist(g_rng);
                h.vy = (float)vyDist(g_rng);
                h.age = 0;
                h.life = lifeDist(g_rng);
            }
            changed = true;
        }
    }
    for (int i = 0; i < g_heartCount;) {
        Heart& h = g_hearts[i];
        h.age += dt;
        if (h.age >= h.life) {
            g_hearts[i] = g_hearts[--g_heartCount];
            changed = true;
            continue;
        }
        h.x += h.vx * dt / 1000.0f;
        h.y += h.vy * dt / 1000.0f;
        i++;
    }
    return changed;
}

// (Re)creates the heart font at the current DPI. Safe to call again whenever
// the DPI or the heart size changes.
void CreateHeartFont() {
    delete g_heartFont;
    g_heartFont = nullptr;
    if (!g_settings.hearts) {
        return;
    }
    g_heartFont = new Gdiplus::Font(
        L"Arial", (float)DpiScale(g_settings.heartSize), Gdiplus::FontStyleBold,
        Gdiplus::UnitPixel);
    if (g_heartFont->GetLastStatus() != Gdiplus::Ok) {
        Wh_Log(L"heart font unavailable, hearts disabled");
        delete g_heartFont;
        g_heartFont = nullptr;
    }
}

void OnTick() {
    ULONGLONG now = GetTickCount64();

    // The date is also checked at start-up and on settings changes, but a
    // shell session can run for days, so re-check once an hour.
    if (now - g_lastFetchCheck >= 60ull * 60 * 1000) {
        g_lastFetchCheck = now;
        MaybeStartDailyFetch();
    }

    // Follow the DPI of the display the pet is on; it changes when the pet
    // is dragged to a monitor with a different scale factor.
    bool dpiChanged = false;
    if (g_hwnd && g_curAnim >= 0 && !g_frames.empty()) {
        UINT dpi = WindowDpi(g_hwnd);
        if (dpi != g_dpi) {
            g_dpi = dpi;
            CreateHeartFont();
            LayoutSurface();
            RenderFrame(g_frame);
            dpiChanged = true;
        }
    }

    if (g_paused) {
        if (dpiChanged) {
            Present();
        }
        return;
    }
    int dt = (int)(now - g_lastTick);
    g_lastTick = now;
    if (dt <= 0 || dt > 500) {
        dt = kTimerIntervalMs;
    }

    bool motion = g_settings.floatEnabled || g_settings.wobble || g_settings.breath;
    if (motion) {
        g_phase += dt * kBaseFloatSpeed * (g_settings.floatSpeed / 50.0f);
        if (g_phase > 2.0f * kPi) {
            g_phase = (float)fmod((double)g_phase, (double)(2.0f * kPi));
        }
    }

    bool frameChanged = false;
    if (g_curAnim >= 0 && !g_frames.empty()) {
        const Anim& anim = g_anims[g_curAnim];
        g_frameAge += dt;
        g_dwellMs += dt;
        int guard = 0;
        while (guard++ < 1000) {
            int delay =
                anim.delays[std::min(g_frame, (int)anim.delays.size() - 1)];
            if (g_frameAge < delay) {
                break;
            }
            g_frameAge -= delay;
            g_frame++;
            if (g_frame >= (int)g_frames.size()) {
                g_frame = 0;
                bool hoverBlocked = g_settings.pauseOnHover && g_hovering;
                if (g_settings.autoSwitch && !hoverBlocked &&
                    g_dwellMs >= g_settings.switchSeconds * 1000) {
                    int idx = PickNextVisible();
                    if (idx != g_curAnim) {
                        int oldX = g_x;
                        int oldY = g_y;
                        int oldW = g_sw;
                        int oldH = g_sh;
                        if (LoadAnim(idx)) {
                            if (oldW > 0 && oldH > 0) {
                                RestoreAnchor(oldX, oldY, oldW, oldH);
                            }
                            frameChanged = true;
                        }
                    }
                    break;
                }
            }
            frameChanged = true;
        }
        if (g_frame >= (int)g_frames.size()) {
            g_frame = 0;
        }
    }

    bool heartsChanged = UpdateHearts(dt);
    if (frameChanged || heartsChanged) {
        RenderFrame(g_frame);
    }

    Present();
}

void ShowMenu() {
    POINT cur = {};
    GetCursorPos(&cur);
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }
    AppendMenuW(menu, MF_STRING, 1, L"Next picture");
    AppendMenuW(menu, MF_STRING | (g_paused ? MF_CHECKED : 0), 2, L"Pause");
    AppendMenuW(menu, MF_STRING, 3, L"Save picture");
    UINT booruFlags = MF_STRING;
    if (g_curAnim < 0 || g_anims[g_curAnim].sourceUrl.empty()) {
        booruFlags |= MF_GRAYED;
    }
    AppendMenuW(menu, booruFlags, 4, L"View on booru");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 5, L"Exit");
    // The window is WS_EX_NOACTIVATE, so without claiming the foreground the
    // menu does not close when the user clicks somewhere else.
    SetForegroundWindow(g_hwnd);
    UINT cmd = TrackPopupMenu(menu,
                              TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY,
                              cur.x, cur.y, 0, g_hwnd, nullptr);
    PostMessageW(g_hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
    switch (cmd) {
        case 1: {
            int idx = PickNextVisible();
            if (idx != g_curAnim) {
                SwitchToAnim(idx);
            }
            break;
        }
        case 2:
            g_paused = !g_paused;
            g_lastTick = GetTickCount64();
            break;
        case 3:
            SaveCurrentPicture();
            break;
        case 4:
            ViewOnBooru();
            break;
        case 5:
            DestroyWindow(g_hwnd);
            break;
    }
}

void ApplyAlwaysOnTop() {
    SetWindowPos(g_hwnd, g_settings.alwaysOnTop ? HWND_TOPMOST : HWND_NOTOPMOST,
                 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

void OnSettingsChanged() {
    LoadSettings();
    CreateHeartFont();
    BuildVisibleList();
    ApplyAlwaysOnTop();
    if (g_curAnim >= 0 && IsCurrentVisible()) {
        LayoutSurface();
        ClampToWorkArea();
        RenderFrame(g_frame);
    } else if (!g_visible.empty()) {
        SwitchToAnim(g_visible[0]);
        Present();
        MaybeStartDailyFetch();
        return;
    }
    Present();
    MaybeStartDailyFetch();
}

void OnFetchDone() {
    std::wstring curSheet;
    if (g_curAnim >= 0 && g_curAnim < (int)g_anims.size()) {
        curSheet = g_anims[g_curAnim].sheetFile;
    }
    g_anims.clear();
    g_visible.clear();
    g_curAnim = -1;
    if (!LoadIndex()) {
        Wh_Log(L"reload after fetch failed");
        return;
    }
    BuildVisibleList();
    int restore = -1;
    if (!curSheet.empty()) {
        for (int i = 0; i < (int)g_anims.size(); i++) {
            if (g_anims[i].sheetFile == curSheet) {
                restore = i;
                break;
            }
        }
    }
    if (restore < 0 && !g_visible.empty()) {
        restore = g_visible[std::uniform_int_distribution<size_t>(
            0, g_visible.size() - 1)(g_rng)];
    }
    if (restore >= 0) {
        int oldX = g_x;
        int oldY = g_y;
        int oldW = g_sw;
        int oldH = g_sh;
        if (LoadAnim(restore)) {
            if (oldW > 0 && oldH > 0) {
                RestoreAnchor(oldX, oldY, oldW, oldH);
            }
        }
    }
    Present();
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_NCHITTEST: {
            POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(hwnd, &pt);
            if (pt.x >= 0 && pt.y >= 0 && pt.x < g_sw && pt.y < g_sh &&
                g_dibBits) {
                auto* bits = static_cast<BYTE*>(g_dibBits);
                BYTE alpha = bits[((size_t)pt.y * g_sw + pt.x) * 4 + 3];
                if (alpha >= kHitAlphaThreshold) {
                    return HTCLIENT;
                }
            }
            return HTTRANSPARENT;
        }

        case WM_LBUTTONDOWN: {
            POINT cursor = {};
            GetCursorPos(&cursor);
            ClampToWorkArea();
            g_dragging = true;
            g_userPlaced = true;
            g_grabDX = cursor.x - g_x;
            g_grabDY = cursor.y - (g_y + FloatOffsetPx());
            SetCapture(hwnd);
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (!g_dragging) {
                if (!g_hovering) {
                    g_hovering = true;
                    TRACKMOUSEEVENT tme = {};
                    tme.cbSize = sizeof(tme);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    TrackMouseEvent(&tme);
                }
                return 0;
            }
            POINT cursor = {};
            GetCursorPos(&cursor);
            g_x = cursor.x - g_grabDX;
            g_y = cursor.y - g_grabDY - FloatOffsetPx();
            Present();
            return 0;
        }

        case WM_MOUSELEAVE:
            g_hovering = false;
            return 0;

        case WM_LBUTTONUP:
            if (g_dragging) {
                g_dragging = false;
                ReleaseCapture();
                // Settle on the monitor the pet was dropped on before
                // snapping to its edges.
                ClampToWorkArea();
                SnapToDock();
                Present();
                SavePlacement();
            }
            return 0;

        case WM_RBUTTONUP:
            ShowMenu();
            return 0;

        case kMsgSettingsChanged:
            OnSettingsChanged();
            return 0;

        case kMsgFetchDone:
            OnFetchDone();
            return 0;

        case WM_TIMER:
            if (wp == kTimerId) {
                OnTick();
            }
            return 0;

        case WM_DESTROY:
            KillTimer(hwnd, kTimerId);
            // A window that never showed a picture has no valid position;
            // writing one would overwrite the saved placement with zeros.
            if (g_windowReady) {
                SavePlacement();
            }
            g_hwnd = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Creates the layered window, picks a picture and shows it. Returns false
// when the pet cannot start; whatever was acquired is released by the
// caller's teardown in CatThreadProc.
bool StartPetWindow(HMODULE module) {
    if (!LoadIndex()) {
        Wh_Log(L"no pictures available");
        return false;
    }
    BuildVisibleList();
    if (g_visible.empty()) {
        Wh_Log(L"no picture matches the current filters");
        return false;
    }

    DWORD exStyle = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED;
    if (g_settings.alwaysOnTop) {
        exStyle |= WS_EX_TOPMOST;
    }
    g_hwnd = CreateWindowExW(exStyle, kWindowClassName, L"", WS_POPUP, 0, 0, 0,
                             0, nullptr, nullptr, module, nullptr);
    if (!g_hwnd) {
        Wh_Log(L"CreateWindowEx failed: %d", GetLastError());
        return false;
    }

    // Everything sized in pixels is scaled from here on.
    g_dpi = WindowDpi(g_hwnd);
    CreateHeartFont();

    int start = g_visible[std::uniform_int_distribution<size_t>(
        0, g_visible.size() - 1)(g_rng)];
    if (!LoadAnim(start)) {
        for (size_t i = 0; i < g_visible.size() && g_curAnim < 0; i++) {
            LoadAnim(g_visible[i]);
        }
    }
    if (g_curAnim < 0) {
        Wh_Log(L"no animation could be loaded");
        return false;
    }

    LoadPlacement();
    if (!g_userPlaced) {
        Reposition();
    }
    ClampToWorkArea();
    Present();
    ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
    g_lastTick = GetTickCount64();
    g_lastFetchCheck = g_lastTick;
    SetTimer(g_hwnd, kTimerId, kTimerIntervalMs, nullptr);
    g_windowReady = true;
    return true;
}

DWORD WINAPI CatThreadProc(LPVOID) {
    MSG dummy;
    PeekMessageW(&dummy, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&CatThreadProc), &module);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = module;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kWindowClassName;
    // Any failure is fatal. Treating ERROR_CLASS_ALREADY_EXISTS as success
    // would reuse a class whose WndProc belongs to an earlier copy of this
    // mod, and every failure path below must be able to unregister again.
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassEx failed: %d", GetLastError());
        SetEvent(g_readyEvent);
        return 1;
    }

    bool started = StartPetWindow(module);
    // Manual-reset event: set on every path, because WhTool_ModInit waits
    // for it whatever the outcome is.
    SetEvent(g_readyEvent);

    if (started) {
        MaybeStartDailyFetch();
        while (GetMessageW(&dummy, nullptr, 0, 0) > 0) {
            TranslateMessage(&dummy);
            DispatchMessageW(&dummy);
        }
    }

    // One teardown for every path, run only after the message loop is done,
    // so the class is unregistered while nothing can dispatch into WndProc.
    if (g_hwnd) {
        DestroyWindow(g_hwnd);
        g_hwnd = nullptr;
    }
    FreeFrames();
    FreeSurface();
    delete g_heartFont;
    g_heartFont = nullptr;
    UnregisterClassW(kWindowClassName, module);
    return 0;
}

}  // namespace

// === Mods as tools =========================================================
// The mod installs no hooks: it only runs its own window, timer, downloads
// and GIF decoding. It therefore runs in a dedicated windhawk.exe process
// instead of inside explorer.exe, which keeps a crash or a bad download out
// of the shell.
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process

BOOL WhTool_ModInit() {
    Wh_Log(L"kawaii-desk init");

    LoadSettings();

    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr) !=
        Gdiplus::Ok) {
        Wh_Log(L"GdiplusStartup failed");
        return FALSE;
    }

    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, CatThreadProc, nullptr, 0, &g_tid);
    if (!g_thread) {
        Wh_Log(L"CreateThread failed: %d", GetLastError());
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
        return FALSE;
    }
    WaitForSingleObject(g_readyEvent, 15000);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    HWND hwnd = g_hwnd;
    if (hwnd) {
        PostMessageW(hwnd, kMsgSettingsChanged, 0, 0);
    }
}

// The fetch worker and the UI thread are both stopped and waited for before
// GDI+ is shut down: ConvertGifToSheet decodes GIFs through GDI+, so
// shutting GDI+ down under a running worker would unmount the image it is
// reading and crash the process.
void WhTool_ModUninit() {
    Wh_Log(L"kawaii-desk uninit");
    g_stopping = true;

    if (g_thread) {
        HWND hwnd = g_hwnd;
        if (hwnd) {
            PostMessageW(hwnd, WM_CLOSE, 0, 0);
        } else {
            PostThreadMessageW(g_tid, WM_QUIT, 0, 0);
        }
        if (WaitForSingleObject(g_thread, 8000) == WAIT_TIMEOUT) {
            PostThreadMessageW(g_tid, WM_QUIT, 0, 0);
            WaitForSingleObject(g_thread, 3000);
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }

    // The worker checks g_stopping between requests and before every
    // conversion, so this wait ends with the current request or GIF. The
    // HTTP layer has its own timeouts, so it cannot block forever.
    if (g_fetchThread) {
        WaitForSingleObject(g_fetchThread, INFINITE);
        CloseHandle(g_fetchThread);
        g_fetchThread = nullptr;
    }

    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
}

// The mod will load and run in a dedicated windhawk.exe process.
//
// Callbacks used:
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

    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") /
                           sizeof(WCHAR)) -
                      1];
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

    STARTUPINFO si{};
    si.cb = sizeof(STARTUPINFO);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi{};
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
