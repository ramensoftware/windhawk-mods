// ==WindhawkMod==
// @id              vision-glass-taskbar-player
// @name            Vision Glass Taskbar Player
// @description     Frosted glass media player mod embedded inside the Windows 11 taskbar with Search-pill styling, hover-expanding controls, album art, vertical popup card, and synced LRCLIB lyrics.
// @version         3.3.0
// @author          Aditya-0x
// @github          https://github.com/Aditya-0x
// @homepage        https://github.com/Aditya-0x/TaskbarMusicPlayer
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lruntimeobject -luuid -luser32 -lwindowsapp -lwinhttp
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Vision Glass Taskbar Player

A frosted glass media player embedded directly inside the Windows 11 XAML taskbar (`Taskbar.TaskbarFrame`), styled to blend in with the built-in Search pill.

![Compact taskbar pill](https://raw.githubusercontent.com/Aditya-0x/TaskbarMusicPlayer/main/assets/pill-collapsed.png)

![Hover-expanded taskbar pill next to Search](https://raw.githubusercontent.com/Aditya-0x/TaskbarMusicPlayer/main/assets/pill-expanded.png)

![Popup card tabs: Now Playing, Lyrics, and Apps](https://raw.githubusercontent.com/Aditya-0x/TaskbarMusicPlayer/main/assets/popup-showcase.png)

- **Playing (compact):** Single `32px` milky-glass capsule (`208px`) with concentric `22×22` circular album art, song title, artist, and a hairline progress bar.
- **Idle / paused (`32×32` mini orb):** With **Shrink to mini orb when not playing** enabled (on by default), smoothly tucks into a circular `32×32` glass disc when idle or paused for `4s`.
- **On hover:** Smoothly brightens and glides open (`364px`) to reveal monochrome transport controls (`Prev / Play-Pause / Next`), `•••`, `Lyrics`, and `Apps`. Buttons on the pill stay clickable even while the popup card is open.
- **Popup Card (click title/art or `•••`):** Vertical glass card with `Now Playing | Lyrics | Apps` tabs, rounded album art with a softly blurred Ambient Mode glow behind the artwork (keeping the taskbar pill monochrome), monochrome seek slider with coalesced preview-while-dragging seeking, aligned Shuffle/Repeat controls (including `Repeat One`), automatic `-10s / +10s` skip fallback and dimming with hover tooltips when an app disables a control, and time-synced lyrics from [LRCLIB](https://lrclib.net) (with an optional **Prefer Latin / Romanized lyrics** toggle, variant-mismatch scoring, and duration-overrun filtering).
- **Event-driven & lightweight:** Subscribes to Windows SMTC change events across active media sessions (auto-switching when another app starts playing while a paused app was selected, keeping **Apps** markers live) instead of polling, and runs its UI progress timer only while playing or while the popup card is open (`100ms` while open, `500ms` while closed).
- **Taskbar & theme friendly:** Strictly targets `Taskbar.TaskbarFrame`'s `RootGrid` (never `SystemTray`) on both primary and secondary monitor taskbars, defaults to the **Right** edge (clear of Windows Widgets on centered taskbars, switchable to **Left**) with a `0–2000 px` auto-clamped margin, auto-hides natively with the taskbar, pairs cleanly with TranslucentTB, and supports Spotify, Apple Music (including `"Artist — Album"` metadata cleanup), browsers, VLC, and Windows Media Player via Windows SMTC.
- **Tested on:** Windows 11 build `26300` (125% DPI, auto-hide taskbar, TranslucentTB).

### Privacy & network access
**Fetch synced lyrics from LRCLIB** is **on by default** and can be disabled in settings. To avoid leaking tracks you never look at, requests are only sent **when the popup card is opened** (and on subsequent track changes while the card remains open).

When triggered, the mod sends outbound HTTPS GET requests to `https://lrclib.net` over a reused keep-alive connection (first `/api/get`, then up to two `/api/search` fallbacks if no matching synced lyrics are found, if `/api/get` returns a variant mismatch or timestamps past track duration, or when **Prefer Latin / Romanized lyrics** is turned on and `/api/get` returns non-Latin script — up to **3 lookups per track**, each retried once if the cached connection drops) containing the **cleaned track title**, **first artist**, and **track duration in seconds**, with `User-Agent: VisionGlassTaskbarPlayer/3.3`. Because SMTC reports any active media session, opening the card while a browser video/tab is active sends that media session's reported title. Only `syncedLyrics` / `plainLyrics` are displayed as text; no telemetry or credentials are transmitted.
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
- position: right
  $name: Taskbar position
  $description: Anchor the pill to the right edge (next to the system tray, clear of Windows Widgets on centered taskbars) or the left edge.
  $options:
  - left: Left edge
  - right: Right edge
- leftMargin: 8
  $name: Horizontal margin (px)
  $description: Distance from the anchored edge (0-2000 px). Automatically clamped to the taskbar width so the pill never goes off-screen.
- hideWhenIdle: false
  $name: Hide when no media session is active
- shrinkWhenNotPlaying: true
  $name: Shrink to mini orb when not playing
  $description: Smoothly shrinks the pill into a 32x32 circular glass disc when idle or paused for 4 seconds. Hover to expand, click to open the popup.
- enableLyrics: true
  $name: Fetch synced lyrics from LRCLIB
  $description: Sends cleaned track title, first artist, and duration to lrclib.net only when the popup card is open.
- preferLatinLyrics: false
  $name: Prefer Latin / Romanized lyrics
  $description: When LRCLIB has multiple uploads (e.g. Urdu, Devanagari, and Romanized Hinglish), prefer synced Latin-script lyrics within 10s of track duration. Falls back to the original script if none exist.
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
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.h>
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
#include <map>
#include <mutex>
#include <optional>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::Graphics::Imaging;
using namespace winrt::Windows::Media;
using namespace winrt::Windows::Media::Control;
using namespace winrt::Windows::Storage::Streams;
using namespace winrt::Windows::UI;
using namespace winrt::Windows::UI::Text;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Controls::Primitives;
using namespace winrt::Windows::UI::Xaml::Input;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Media::Animation;
using namespace winrt::Windows::UI::Xaml::Media::Imaging;
using namespace winrt::Windows::UI::Xaml::Shapes;

using XamlEllipse = winrt::Windows::UI::Xaml::Shapes::Ellipse;
using XamlControl = winrt::Windows::UI::Xaml::Controls::Control;

// ===========================================================================
// Settings & Shared State (no_destroy avoids teardown aborts on process exit)
// ===========================================================================
enum class PillPosition {
    Left,
    Right,
};

struct PillLayout {
    bool alignRight = false;
    double marginLeft = 0.0;
    double marginRight = 0.0;
    bool popupAlignRight = false;
};

static constexpr int kMaxTaskbarMargin = 2000;
static constexpr double kOrbSize = 32.0;
static constexpr int kOrbPauseDelayMs = 4000;

enum class PillVisualState {
    Orb,
    Compact,
    Expanded,
};

struct ModConfig {
    int collapsedWidth = 208;
    int pillWidth = 364;
    PillPosition position = PillPosition::Right;
    int leftMargin = 8;
    bool hideWhenIdle = false;
    bool shrinkWhenNotPlaying = true;
    bool enableLyrics = true;
    bool preferLatinLyrics = false;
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
    bool canPrev = false;
    bool canNext = false;
    bool canSeek = false;
    bool canShuffle = false;
    bool canRepeat = false;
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

// All UI-thread XAML objects live inside one optional struct so they are only
// destroyed in RemoveFromTaskbar() on the UI thread, never on process exit.
struct UiState {
    HWND hwnd = nullptr;
    Grid rootGrid{nullptr};
    Border pill{nullptr};
    SolidColorBrush pillBgBrush{nullptr};
    StackPanel leftControls{nullptr};
    StackPanel rightControls{nullptr};
    Button moreBtn{nullptr};
    bool hovered = false;
    PillVisualState pillState = PillVisualState::Compact;
    bool orbExpired = false;
    DispatcherTimer collapseTimer{nullptr};
    DispatcherTimer hideIconsTimer{nullptr};
    DispatcherTimer orbShrinkTimer{nullptr};
    DispatcherTimer progressTimer{nullptr};
    Storyboard expandSb{nullptr};
    CompositeTransform leftTrans{nullptr};
    CompositeTransform rightTrans{nullptr};
    Border card{nullptr};
    Border ambientLayer{nullptr};
    CompositeTransform cardTrans{nullptr};
    CompositeTransform progScale{nullptr};
    Grid artHost{nullptr};
    StackPanel pillTextPanel{nullptr};
    XamlEllipse artEllipse{nullptr};
    FontIcon artFallback{nullptr};
    TextBlock pillTitle{nullptr};
    TextBlock pillArtist{nullptr};
    FontIcon pillPlayIcon{nullptr};
    Button pillPrevBtn{nullptr};
    Button pillNextBtn{nullptr};
    FontIcon pillPrevIcon{nullptr};
    FontIcon pillNextIcon{nullptr};
    Border pillProgTrack{nullptr};
    Border pillProgFill{nullptr};
    Flyout flyout{nullptr};
    winrt::event_token flyoutOpenedToken{};
    bool hasFlyoutOpenedToken = false;
    winrt::event_token flyoutClosedToken{};
    bool hasFlyoutClosedToken = false;
    winrt::event_token rootGridSizeChangedToken{};
    bool hasRootGridSizeToken = false;
    bool flyoutOpen = false;
    int activeTab = 0;
    Border tabNowLine{nullptr};
    Border tabLyrLine{nullptr};
    Border tabAppsLine{nullptr};
    Button tabNowBtn{nullptr};
    Button tabLyrBtn{nullptr};
    Button tabAppsBtn{nullptr};
    Grid pageNow{nullptr};
    Grid pageLyr{nullptr};
    Grid pageApps{nullptr};
    Border fArtBorder{nullptr};
    FontIcon fArtFallback{nullptr};
    TextBlock fApp{nullptr};
    TextBlock fTitle{nullptr};
    TextBlock fArtist{nullptr};
    TextBlock fElapsed{nullptr};
    TextBlock fDuration{nullptr};
    TextBlock fMiniLyric{nullptr};
    Slider fSeek{nullptr};
    StackPanel seekWrap{nullptr};
    Grid shufWrap{nullptr};
    Grid repWrap{nullptr};
    Button fPrevBtn{nullptr};
    Button fNextBtn{nullptr};
    FontIcon fPrevIcon{nullptr};
    FontIcon fNextIcon{nullptr};
    FontIcon fPlayIcon{nullptr};
    Button fShuffleBtn{nullptr};
    Button fRepeatBtn{nullptr};
    FontIcon fRepeatIcon{nullptr};
    XamlEllipse fShuffleDot{nullptr};
    XamlEllipse fRepeatDot{nullptr};
    ScrollViewer lyrScroll{nullptr};
    StackPanel lyrPanel{nullptr};
    TextBlock lyrStatusBlock{nullptr};
    std::vector<TextBlock> lyrBlocks;
    std::vector<CompositeTransform> lyrTransforms;
    int lastLyrHighlight = -1;
    bool lyrNeedsScroll = false;
    std::wstring lastMiniLyric;
    StackPanel appsPanel{nullptr};
    bool seeking = false;
    bool updatingSeekUi = false;
    uint64_t appliedThumbVersion = 0;
    std::wstring uiThumbKey;
    std::wstring uiLyricKey;
    std::wstring lastAppsSig;
    std::wstring lastTipKey;
};

static std::mutex g_uiMapMutex;
[[clang::no_destroy]] static std::optional<std::map<HWND, UiState>> g_uis;

static ModConfig g_cfg;
static std::atomic<bool> g_unloading{false};
static std::atomic<bool> g_reinjectRequested{false};
static std::atomic<int> g_openCardCount{0};
static std::atomic<uint64_t> g_thumbVersion{0};
static std::atomic<bool> g_workersStarted{false};

static std::mutex g_stateMutex;
static MediaState g_media;
static std::wstring g_preferredSessionId;
static std::wstring g_lastThumbKey;
static std::wstring g_lastLyricKey;
static std::wstring g_loadedLyricKey;
static std::vector<LyricLine> g_lyrics;
static std::wstring g_lyricStatus = L"Open popup to load lyrics";
[[clang::no_destroy]] static IRandomAccessStream g_thumbStream{nullptr};
[[clang::no_destroy]] static IRandomAccessStream g_ambientStream{nullptr};
static std::wstring g_thumbKey;
static bool g_thumbCleared = false;
static std::chrono::steady_clock::time_point g_optShuffleUntil{};
static bool g_optShuffleVal = false;
static std::chrono::steady_clock::time_point g_optRepeatUntil{};
static int g_optRepeatVal = 0;
static std::chrono::steady_clock::time_point g_optSeekUntil{};
static std::chrono::steady_clock::time_point g_optSeekAt{};
static double g_optSeekVal = 0.0;

[[clang::no_destroy]] static std::optional<std::thread> g_worker;
[[clang::no_destroy]] static std::optional<std::thread> g_cmdWorker;
[[clang::no_destroy]] static std::optional<std::thread> g_lyricWorker;

static std::mutex g_smtcMutex;
static std::condition_variable g_smtcCv;
static bool g_smtcDirty = false;

static std::mutex g_cmdMutex;
static std::condition_variable g_cmdCv;
static std::queue<MediaCommand> g_cmdQueue;

static std::mutex g_lyricMutex;
static std::condition_variable g_lyricCv;
static LyricRequest g_pendingLyricReq;
static bool g_hasPendingLyricReq = false;

static std::mutex g_httpMutex;
static HINTERNET g_httpSession = nullptr;
static HINTERNET g_httpConn = nullptr;
static HINTERNET g_activeHttpReq = nullptr;

// taskbar.dll symbol hooks (Windows 11 24H2-26H2 TaskbarFrame pattern)
static void* CTaskBand_ITaskListWndSite_vftable = nullptr;
using GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void* sharedPtrOut);
static GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
static void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;
static GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original = nullptr;
using FrameHeight_t = int(WINAPI*)(void* pThis);
static FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
using Decref_t = void(WINAPI*)(void* pThis);
static Decref_t Std_Ref_Decref_Original = nullptr;
using StartTaskbar_t = void(WINAPI*)(void* pThis);
static StartTaskbar_t TrayUI_StartTaskbar_Original = nullptr;

// ===========================================================================
// Helpers
// ===========================================================================
static void NotifySmtcWorker() {
    {
        std::lock_guard<std::mutex> lk(g_smtcMutex);
        g_smtcDirty = true;
    }
    g_smtcCv.notify_one();
}

static PillLayout ComputePillLayout(const ModConfig& cfg, double rootWidth) {
    PillLayout out;
    double rawMargin = static_cast<double>(std::clamp(cfg.leftMargin, 0, kMaxTaskbarMargin));
    double maxReserve = static_cast<double>(std::max(cfg.collapsedWidth, cfg.pillWidth));
    double effMargin = rawMargin;
    bool validRoot = std::isfinite(rootWidth) && rootWidth > 0.0;
    if (validRoot) {
        double maxAllowed = std::max(0.0, rootWidth - maxReserve);
        effMargin = std::clamp(rawMargin, 0.0, maxAllowed);
    }
    if (cfg.position == PillPosition::Right) {
        out.alignRight = true;
        out.marginLeft = 0.0;
        out.marginRight = effMargin;
        out.popupAlignRight = true;
    } else {
        out.alignRight = false;
        out.marginLeft = effMargin;
        out.marginRight = 0.0;
        double pillCenter = effMargin + static_cast<double>(cfg.collapsedWidth) * 0.5;
        out.popupAlignRight = validRoot && (pillCenter > rootWidth * 0.5);
    }
    return out;
}

static PillVisualState ComputeRestingPillState(bool shrinkWhenNotPlaying,
                                               bool hasSession,
                                               bool isPlaying,
                                               bool orbExpired) {
    if (!shrinkWhenNotPlaying || (hasSession && isPlaying)) return PillVisualState::Compact;
    if (!hasSession || orbExpired) return PillVisualState::Orb;
    return PillVisualState::Compact;
}

static void LoadSettings() {
    ModConfig c;
    c.collapsedWidth = std::clamp(Wh_GetIntSetting(L"collapsedWidth"), 150, 300);
    c.pillWidth = std::max(c.collapsedWidth, std::clamp(Wh_GetIntSetting(L"pillWidth"), 320, 500));
    auto pos = WindhawkUtils::StringSetting::make(L"position");
    c.position = (wcscmp(pos, L"right") == 0) ? PillPosition::Right : PillPosition::Left;
    c.leftMargin = std::clamp(Wh_GetIntSetting(L"leftMargin"), 0, kMaxTaskbarMargin);
    c.hideWhenIdle = Wh_GetIntSetting(L"hideWhenIdle") != 0;
    c.shrinkWhenNotPlaying = Wh_GetIntSetting(L"shrinkWhenNotPlaying") != 0;
    c.enableLyrics = Wh_GetIntSetting(L"enableLyrics") != 0;
    c.preferLatinLyrics = Wh_GetIntSetting(L"preferLatinLyrics") != 0;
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
    GradientStop s0;
    s0.Color(Color{topA, 255, 255, 255});
    s0.Offset(0.0);
    GradientStop s1;
    s1.Color(Color{midA, 255, 255, 255});
    s1.Offset(0.45);
    GradientStop s2;
    s2.Color(Color{botA, 255, 255, 255});
    s2.Offset(1.0);
    br.GradientStops().Append(s0);
    br.GradientStops().Append(s1);
    br.GradientStops().Append(s2);
    return br;
}

static std::wstring FmtTime(double sec) {
    if (sec < 0 || std::isnan(sec) || std::isinf(sec)) return L"0:00";
    int total = static_cast<int>(sec);
    int h = total / 3600;
    int m = (total % 3600) / 60;
    int s = total % 60;
    wchar_t buf[32];
    if (h > 0) swprintf_s(buf, L"%d:%02d:%02d", h, m, s);
    else swprintf_s(buf, L"%d:%02d", m, s);
    return buf;
}

static std::wstring FriendlyAppName(std::wstring const& aumid) {
    std::wstring lo = aumid;
    for (auto& c : lo) c = towlower(c);
    if (lo.find(L"spotify") != std::wstring::npos) return L"Spotify";
    if (lo.find(L"applemusic") != std::wstring::npos || lo.find(L"apple.music") != std::wstring::npos ||
        lo.find(L"itunes") != std::wstring::npos) {
        return L"Apple Music";
    }
    if (lo.find(L"chrome") != std::wstring::npos) return L"Chrome";
    if (lo.find(L"msedge") != std::wstring::npos || lo.find(L"edge") != std::wstring::npos) return L"Edge";
    if (lo.find(L"brave") != std::wstring::npos) return L"Brave";
    if (lo.find(L"firefox") != std::wstring::npos) return L"Firefox";
    if (lo.find(L"vlc") != std::wstring::npos) return L"VLC";
    if (lo.find(L"zunemusic") != std::wstring::npos || lo.find(L"mediaplayer") != std::wstring::npos) {
        return L"Media Player";
    }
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
            ch == '-' || ch == '_' || ch == '.' || ch == '~') {
            out.push_back(static_cast<char>(ch));
        } else {
            char hex[4];
            snprintf(hex, sizeof(hex), "%%%02X", ch);
            out += hex;
        }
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

static void AppendCodePointUtf8(std::string& out, uint32_t cp) {
    if (cp < 0x80) {
        out.push_back(static_cast<char>(cp));
    } else if (cp < 0x800) {
        out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp < 0x10000) {
        out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp <= 0x10FFFF) {
        out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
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
                    i += 4;
                    if (cp >= 0xD800 && cp <= 0xDBFF && i + 6 < in.size() &&
                        in[i + 1] == '\\' && in[i + 2] == 'u') {
                        unsigned low = 0;
                        if (sscanf_s(in.c_str() + i + 3, "%4x", &low) == 1 &&
                            low >= 0xDC00 && low <= 0xDFFF) {
                            uint32_t full = 0x10000 + (((cp - 0xD800) << 10) | (low - 0xDC00));
                            AppendCodePointUtf8(out, full);
                            i += 6;
                            continue;
                        }
                    }
                    AppendCodePointUtf8(out, cp);
                } else {
                    i += 4;
                }
            }
        } else {
            out.push_back(in[i]);
        }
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
        if (c == '\\' && pos < json.size()) {
            raw.push_back(c);
            raw.push_back(json[pos++]);
        } else if (c == '"') {
            break;
        } else {
            raw.push_back(c);
        }
    }
    return JsonUnescape(raw);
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

// ===========================================================================
// LRCLIB Client (cancellable synchronous WinHTTP, runs on lyric worker only)
// ===========================================================================
static void AbortActiveHttpRequest() {
    HINTERNET toClose = nullptr;
    {
        std::lock_guard<std::mutex> lk(g_httpMutex);
        toClose = g_activeHttpReq;
        g_activeHttpReq = nullptr;
    }
    if (toClose) WinHttpCloseHandle(toClose);
}

static void CloseHttpHandlesOnUnload() {
    HINTERNET req = nullptr, conn = nullptr, sess = nullptr;
    {
        std::lock_guard<std::mutex> lk(g_httpMutex);
        req = g_activeHttpReq;
        g_activeHttpReq = nullptr;
        conn = g_httpConn;
        g_httpConn = nullptr;
        sess = g_httpSession;
        g_httpSession = nullptr;
    }
    if (req) WinHttpCloseHandle(req);
    if (conn) WinHttpCloseHandle(conn);
    if (sess) WinHttpCloseHandle(sess);
}

static std::string HttpGetLrclib(std::string const& path) {
    if (g_unloading) return "";
    std::wstring wpath = Utf8ToWide(path);
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (g_unloading) return "";
        HINTERNET hConn = nullptr;
        {
            std::lock_guard<std::mutex> lk(g_httpMutex);
            if (g_unloading) return "";
            if (!g_httpSession) {
                g_httpSession = WinHttpOpen(L"VisionGlassTaskbarPlayer/3.3",
                                            WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                            nullptr, nullptr, 0);
                if (!g_httpSession) return "";
                WinHttpSetTimeouts(g_httpSession, 5000, 6000, 6000, 12000);
            }
            if (!g_httpConn) {
                g_httpConn = WinHttpConnect(g_httpSession, L"lrclib.net",
                                            INTERNET_DEFAULT_HTTPS_PORT, 0);
                if (!g_httpConn) return "";
            }
            hConn = g_httpConn;
        }
        HINTERNET hReq = WinHttpOpenRequest(hConn, L"GET", wpath.c_str(), nullptr,
                                            WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                            WINHTTP_FLAG_SECURE);
        if (hReq) {
            std::lock_guard<std::mutex> lk(g_httpMutex);
            if (g_unloading) {
                WinHttpCloseHandle(hReq);
                return "";
            }
            g_activeHttpReq = hReq;
        }
        std::string body;
        bool transportOk = false;
        if (hReq &&
            WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, nullptr, 0, 0, 0) &&
            WinHttpReceiveResponse(hReq, nullptr)) {
            transportOk = true;
            DWORD status = 0;
            DWORD sz = sizeof(status);
            WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                nullptr, &status, &sz, nullptr);
            if (status == 200) {
                DWORD avail = 0;
                while (!g_unloading && WinHttpQueryDataAvailable(hReq, &avail) &&
                       avail > 0 && body.size() < 2 * 1024 * 1024) {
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
        if (transportOk || g_unloading) return body;
        // Stale keep-alive socket: drop cached connection and retry once.
        HINTERNET deadConn = nullptr;
        {
            std::lock_guard<std::mutex> lk(g_httpMutex);
            if (g_httpConn == hConn) {
                deadConn = g_httpConn;
                g_httpConn = nullptr;
            }
        }
        if (deadConn) WinHttpCloseHandle(deadConn);
    }
    return "";
}

static std::vector<LyricLine> ParseLrcText(std::string const& synced, std::string const& plain) {
    std::vector<LyricLine> out;
    if (!synced.empty()) {
        std::istringstream iss(synced);
        std::string line;
        while (std::getline(iss, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            std::vector<double> times;
            size_t pos = 0;
            while (pos < line.size() && line[pos] == '[') {
                size_t cb = line.find(']', pos + 1);
                if (cb == std::string::npos) break;
                std::string tag = line.substr(pos + 1, cb - pos - 1);
                size_t cl = tag.find(':');
                if (cl != std::string::npos && cl > 0 && isdigit(static_cast<unsigned char>(tag[0]))) {
                    double mn = atof(tag.substr(0, cl).c_str());
                    double sc = atof(tag.substr(cl + 1).c_str());
                    times.push_back(mn * 60.0 + sc);
                    pos = cb + 1;
                } else {
                    break;
                }
            }
            if (!times.empty()) {
                std::wstring txt = Utf8ToWide(line.substr(pos));
                while (!txt.empty() && (txt.front() == L' ' || txt.front() == L'\t')) {
                    txt.erase(txt.begin());
                }
                if (!txt.empty()) {
                    for (double t : times) out.push_back({t, txt});
                }
            }
        }
        std::sort(out.begin(), out.end(), [](LyricLine const& a, LyricLine const& b) {
            return a.timeSec < b.timeSec;
        });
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
    for (wchar_t const* sep :
         {L"(", L"[", L"|", L" - From", L" - Single", L" - EP", L" - Remaster", L" - Live"}) {
        size_t p = s.find(sep);
        if (p != std::wstring::npos && p > 1) s.resize(p);
    }
    while (!s.empty() && (s.back() == L' ' || s.back() == L'-' || s.back() == L'|')) {
        s.pop_back();
    }
    return s;
}

static std::wstring CleanDisplayArtist(std::wstring s) {
    // Strip Apple Music's " — Album" suffix concatenated inside SMTC Artist().
    size_t p = s.find(L" \u2014 ");
    if (p != std::wstring::npos && p > 0) s.resize(p);
    while (!s.empty() && s.back() == L' ') s.pop_back();
    return s;
}

static std::wstring FirstArtist(std::wstring s) {
    // Apple Music for Windows concatenates "Artist — Album" inside Artist().
    for (wchar_t const* sep :
         {L"\u2014", L"\u2013", L" - ", L";", L",", L"&", L" \u2022 ", L" feat", L" ft.", L" x "}) {
        size_t p = s.find(sep);
        if (p != std::wstring::npos && p > 1) s.resize(p);
    }
    while (!s.empty() && (s.back() == L' ' || s.back() == L'-' || s.back() == L'\u2014' ||
                          s.back() == L'\u2013' || s.back() == L'\u2022')) {
        s.pop_back();
    }
    return s;
}

static constexpr double kMaxLatinDurationDiffSec = 10.0;
static constexpr double kMaxTimestampOverrunSec = 10.0;

struct ScriptCounts {
    size_t latin = 0;
    size_t nonLatin = 0;
};

static ScriptCounts CountScriptLetters(std::vector<LyricLine> const& lines) {
    ScriptCounts out;
    for (auto const& line : lines) {
        for (wchar_t ch : line.text) {
            uint32_t cp = static_cast<uint32_t>(ch);
            // Ignore ASCII digits, punctuation, whitespace, symbols, and surrogate pairs.
            if (cp < 0x0041 || (cp > 0x005A && cp < 0x0061) || (cp > 0x007A && cp < 0x00C0)) {
                continue;
            }
            if (cp == 0x00D7 || cp == 0x00F7) continue;
            if ((cp >= 0x2000 && cp <= 0x2BFF) || (cp >= 0x3000 && cp <= 0x303F) ||
                (cp >= 0xD800 && cp <= 0xDFFF) || (cp >= 0xFE00 && cp <= 0xFE0F) ||
                cp == 0xFEFF || (cp >= 0xFF00 && cp <= 0xFF64)) {
                continue;
            }
            if ((cp >= 0x0041 && cp <= 0x005A) || (cp >= 0x0061 && cp <= 0x007A) ||
                (cp >= 0x00C0 && cp <= 0x024F) || (cp >= 0x1E00 && cp <= 0x1EFF)) {
                ++out.latin;
            } else {
                ++out.nonLatin;
            }
        }
    }
    return out;
}

static bool IsMostlyLatinLyrics(std::vector<LyricLine> const& lines) {
    ScriptCounts sc = CountScriptLetters(lines);
    size_t total = sc.latin + sc.nonLatin;
    return total > 0 && sc.latin * 10 >= total * 7;
}

static bool HasSubstantialNonLatin(std::vector<LyricLine> const& lines) {
    ScriptCounts sc = CountScriptLetters(lines);
    size_t total = sc.latin + sc.nonLatin;
    return total > 0 && sc.nonLatin > 0 && sc.latin * 10 < total * 7;
}

// Rejects mislabeled LRCLIB uploads whose timestamps run well past the track length.
static bool LyricsFitDuration(std::vector<LyricLine> const& lines, double durSec) {
    if (durSec <= 10.0 || lines.empty() || lines.back().timeSec < 0.0) return true;
    return lines.back().timeSec <= durSec + kMaxTimestampOverrunSec;
}

static std::wstring ToLowerAscii(std::wstring s) {
    for (auto& ch : s) {
        if (ch >= L'A' && ch <= L'Z') ch = static_cast<wchar_t>(ch - L'A' + L'a');
    }
    return s;
}

static bool ContainsToken(std::wstring const& haystack, const wchar_t* needle) {
    size_t nlen = wcslen(needle);
    if (nlen == 0) return false;
    size_t pos = 0;
    while ((pos = haystack.find(needle, pos)) != std::wstring::npos) {
        bool leftOk = (pos == 0) || !iswalnum(haystack[pos - 1]);
        size_t end = pos + nlen;
        bool rightOk = (end >= haystack.size()) || !iswalnum(haystack[end]);
        if (leftOk && rightOk) return true;
        pos += 1;
    }
    return false;
}

static bool ContainsVariantToken(std::wstring const& low, const wchar_t* v) {
    if (wcscmp(v, L"lofi") == 0) {
        return ContainsToken(low, L"lofi") || ContainsToken(low, L"lo-fi");
    }
    return ContainsToken(low, v);
}

static std::wstring StripVariantDashSuffix(std::wstring s, const wchar_t* const* variants,
                                           size_t variantCount) {
    size_t dash = s.rfind(L" - ");
    while (dash != std::wstring::npos && dash > 1) {
        std::wstring tail = s.substr(dash + 3);
        bool hasVariant = false;
        for (size_t i = 0; i < variantCount; ++i) {
            if (ContainsVariantToken(tail, variants[i])) {
                hasVariant = true;
                break;
            }
        }
        if (!hasVariant) break;
        s.resize(dash);
        while (!s.empty() && (s.back() == L' ' || s.back() == L'-')) s.pop_back();
        dash = s.rfind(L" - ");
    }
    return s;
}

// Penalizes mismatched track variants (e.g. Remix/Reprise/Lofi/Live vs original)
// so a 2s-closer remix cannot beat the real song with a different intro length.
static double ComputeTitleMismatchPenalty(std::wstring const& playingTitle,
                                          std::wstring const& candTitle) {
    if (candTitle.empty()) return 0.0;
    std::wstring pLow = ToLowerAscii(playingTitle);
    std::wstring cLow = ToLowerAscii(candTitle);
    static const wchar_t* const kVariants[] = {
        L"remix",        L"reprise",  L"lofi",      L"slowed",    L"reverb",
        L"sped up",      L"live",     L"acoustic",  L"instrumental", L"karaoke",
        L"unplugged",    L"cover",    L"mashup",    L"dj",        L"mix",
        L"edit",         L"redux",    L"flip",      L"bootleg",   L"nightcore",
        L"8d",
    };
    const size_t kVariantCount = sizeof(kVariants) / sizeof(kVariants[0]);
    double penalty = 0.0;
    for (size_t i = 0; i < kVariantCount; ++i) {
        if (ContainsVariantToken(pLow, kVariants[i]) !=
            ContainsVariantToken(cLow, kVariants[i])) {
            penalty += 15.0;
        }
    }
    std::wstring pBase = StripVariantDashSuffix(ToLowerAscii(CleanTrackPart(playingTitle)),
                                                kVariants, kVariantCount);
    std::wstring cBase = StripVariantDashSuffix(ToLowerAscii(CleanTrackPart(candTitle)),
                                                kVariants, kVariantCount);
    if (!pBase.empty() && !cBase.empty() && pBase != cBase) {
        penalty += 3.0;
    }
    return penalty;
}

static std::vector<LyricLine> FetchSyncedLyrics(std::wstring const& title,
                                                std::wstring const& artist,
                                                double durSec) {
    const ModConfig cfg = GetConfig();
    if (g_unloading || !cfg.enableLyrics || title.empty()) return {};
    const bool preferLatin = cfg.preferLatinLyrics;
    std::wstring cleanTitle = CleanTrackPart(title);
    std::wstring firstArt = FirstArtist(artist);

    // 1) Exact match via /api/get
    std::string getPath = "/api/get?track_name=" + UrlEncodeUtf8(cleanTitle) +
                          "&artist_name=" + UrlEncodeUtf8(firstArt);
    if (durSec > 10.0) getPath += "&duration=" + std::to_string((int)std::round(durSec));
    std::string body = HttpGetLrclib(getPath);
    if (g_unloading) return {};
    std::vector<LyricLine> bestSynced;
    double bestSyncedScore = 1e9;
    std::vector<LyricLine> bestLatinSynced;
    double bestLatinScore = 1e9;
    std::vector<LyricLine> bestOobSynced;
    double bestOobScore = 1e9;
    std::vector<LyricLine> bestAnyPlain;
    std::vector<LyricLine> bestLatinPlain;

    if (!body.empty()) {
        auto parsed = ParseLrcText(ExtractJsonField(body, "syncedLyrics"), "");
        if (!parsed.empty()) {
            bool fits = LyricsFitDuration(parsed, durSec);
            std::wstring getTitle = Utf8ToWide(ExtractJsonField(body, "trackName"));
            double penalty = ComputeTitleMismatchPenalty(title, getTitle);
            if (fits && penalty == 0.0 && (!preferLatin || !HasSubstantialNonLatin(parsed))) {
                return parsed;
            }
            double d = ExtractJsonNumber(body, "duration", 0);
            double diff = (durSec > 10.0) ? ((d > 0.0) ? std::fabs(d - durSec) : 1e6) : 0.0;
            double score = diff + penalty;
            if (fits) {
                bestSyncedScore = score;
                bestSynced = std::move(parsed);
            } else {
                bestOobScore = score;
                bestOobSynced = std::move(parsed);
            }
        } else {
            auto parsedPlain = ParseLrcText("", ExtractJsonField(body, "plainLyrics"));
            if (!parsedPlain.empty()) {
                if (preferLatin && IsMostlyLatinLyrics(parsedPlain)) {
                    bestLatinPlain = std::move(parsedPlain);
                } else {
                    bestAnyPlain = std::move(parsedPlain);
                }
            }
        }
    }

    // 2) Fallback fuzzy search (/api/search) — also runs for non-Latin or overrun /api/get
    std::vector<std::string> queries;
    if (!firstArt.empty()) {
        queries.push_back("/api/search?q=" + UrlEncodeUtf8(cleanTitle + L" " + firstArt));
    }
    queries.push_back("/api/search?q=" + UrlEncodeUtf8(cleanTitle));

    for (auto const& q : queries) {
        if (g_unloading) return {};
        std::string arr = HttpGetLrclib(q);
        if (arr.size() < 5 || arr[0] != '[') continue;
        size_t pos = 0;
        while ((pos = arr.find("{\"id\":", pos)) != std::string::npos) {
            size_t nextObj = arr.find("{\"id\":", pos + 6);
            std::string obj = arr.substr(
                pos, nextObj == std::string::npos ? std::string::npos : (nextObj - pos));
            std::string sy = ExtractJsonField(obj, "syncedLyrics");
            std::wstring candTitle = Utf8ToWide(ExtractJsonField(obj, "trackName"));
            double penalty = ComputeTitleMismatchPenalty(title, candTitle);
            double d = ExtractJsonNumber(obj, "duration", 0);
            double diff = (durSec > 10.0) ? ((d > 0.0) ? std::fabs(d - durSec) : 1e6) : 0.0;
            double score = diff + penalty;
            if (!sy.empty()) {
                auto parsed = ParseLrcText(sy, "");
                if (!parsed.empty()) {
                    bool fits = LyricsFitDuration(parsed, durSec);
                    bool closeEnough = (durSec <= 10.0 || diff <= kMaxLatinDurationDiffSec);
                    if (fits) {
                        if ((bestOobSynced.empty() || closeEnough) && score < bestSyncedScore) {
                            bestSyncedScore = score;
                            bestSynced = parsed;
                        }
                        if (preferLatin && closeEnough &&
                            IsMostlyLatinLyrics(parsed) && score < bestLatinScore) {
                            bestLatinScore = score;
                            bestLatinSynced = std::move(parsed);
                        }
                    } else if (score < bestOobScore) {
                        bestOobScore = score;
                        bestOobSynced = std::move(parsed);
                    }
                }
            } else {
                std::string pl = ExtractJsonField(obj, "plainLyrics");
                if (!pl.empty()) {
                    auto parsedPlain = ParseLrcText("", pl);
                    if (!parsedPlain.empty()) {
                        if (bestAnyPlain.empty()) bestAnyPlain = parsedPlain;
                        if (preferLatin && bestLatinPlain.empty() &&
                            (durSec <= 10.0 || diff <= kMaxLatinDurationDiffSec) &&
                            IsMostlyLatinLyrics(parsedPlain)) {
                            bestLatinPlain = std::move(parsedPlain);
                        }
                    }
                }
            }
            if (nextObj == std::string::npos) break;
            pos = nextObj;
        }
        if (preferLatin) {
            if (!bestLatinSynced.empty()) return bestLatinSynced;
        } else if (!bestSynced.empty()) {
            return bestSynced;
        }
    }
    if (preferLatin && !bestLatinSynced.empty()) return bestLatinSynced;
    if (!bestSynced.empty()) return bestSynced;
    if (!bestOobSynced.empty()) return bestOobSynced;
    if (preferLatin && !bestLatinPlain.empty()) return bestLatinPlain;
    if (!bestAnyPlain.empty()) return bestAnyPlain;
    if (!body.empty()) return ParseLrcText("", ExtractJsonField(body, "plainLyrics"));
    return {};
}

// Builds a softly Gaussian-blurred, saturation-boosted 32-bit top-down BMP
// from a 16x16 BGRA buffer so XAML's ImageBrush renders a true multi-color
// YouTube Ambient Mode halo around the album art with zero extra dependencies.
static std::vector<uint8_t> BuildBlurredAmbientBmp(const uint8_t* srcBgra, int w, int h) {
    if (!srcBgra || w <= 0 || h <= 0) return {};
    size_t count = static_cast<size_t>(w) * static_cast<size_t>(h);
    std::vector<float> buf(count * 3);
    std::vector<float> tmp(count * 3);
    for (size_t i = 0; i < count; ++i) {
        buf[i * 3 + 0] = static_cast<float>(srcBgra[i * 4 + 0]);
        buf[i * 3 + 1] = static_cast<float>(srcBgra[i * 4 + 1]);
        buf[i * 3 + 2] = static_cast<float>(srcBgra[i * 4 + 2]);
    }
    for (int pass = 0; pass < 3; ++pass) {
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                float s0 = 0.f, s1 = 0.f, s2 = 0.f;
                for (int dy = -1; dy <= 1; ++dy) {
                    int yy = std::clamp(y + dy, 0, h - 1);
                    for (int dx = -1; dx <= 1; ++dx) {
                        int xx = std::clamp(x + dx, 0, w - 1);
                        size_t k = (static_cast<size_t>(yy) * w + xx) * 3;
                        s0 += buf[k + 0];
                        s1 += buf[k + 1];
                        s2 += buf[k + 2];
                    }
                }
                size_t dst = (static_cast<size_t>(y) * w + x) * 3;
                tmp[dst + 0] = s0 / 9.f;
                tmp[dst + 1] = s1 / 9.f;
                tmp[dst + 2] = s2 / 9.f;
            }
        }
        buf.swap(tmp);
    }

    const uint32_t dataSize = static_cast<uint32_t>(count * 4);
    const uint32_t fileSize = 54 + dataSize;
    std::vector<uint8_t> bmp(fileSize, 0);
    auto put16 = [&](size_t off, uint16_t v) {
        bmp[off] = static_cast<uint8_t>(v & 0xFF);
        bmp[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
    };
    auto put32 = [&](size_t off, uint32_t v) {
        bmp[off] = static_cast<uint8_t>(v & 0xFF);
        bmp[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
        bmp[off + 2] = static_cast<uint8_t>((v >> 16) & 0xFF);
        bmp[off + 3] = static_cast<uint8_t>((v >> 24) & 0xFF);
    };
    bmp[0] = 'B';
    bmp[1] = 'M';
    put32(2, fileSize);
    put32(10, 54);
    put32(14, 40);
    put32(18, static_cast<uint32_t>(w));
    put32(22, static_cast<uint32_t>(-h)); // negative height = top-down rows
    put16(26, 1);
    put16(28, 32);
    put32(34, dataSize);

    for (size_t i = 0; i < count; ++i) {
        float b = buf[i * 3 + 0];
        float g = buf[i * 3 + 1];
        float r = buf[i * 3 + 2];
        float lum = 0.0722f * b + 0.7152f * g + 0.2126f * r;
        const float satBoost = 1.45f;
        b = std::clamp(lum + (b - lum) * satBoost, 0.f, 255.f);
        g = std::clamp(lum + (g - lum) * satBoost, 0.f, 255.f);
        r = std::clamp(lum + (r - lum) * satBoost, 0.f, 255.f);
        bmp[54 + i * 4 + 0] = static_cast<uint8_t>(std::lround(b));
        bmp[54 + i * 4 + 1] = static_cast<uint8_t>(std::lround(g));
        bmp[54 + i * 4 + 2] = static_cast<uint8_t>(std::lround(r));
        bmp[54 + i * 4 + 3] = 255;
    }
    return bmp;
}

static bool AnyCardOpen() {
    return g_openCardCount.load() > 0;
}

static UiState* FindUiOnThread(HWND hw) {
    std::lock_guard<std::mutex> lk(g_uiMapMutex);
    if (!g_uis || !hw) return nullptr;
    auto it = g_uis->find(hw);
    return it == g_uis->end() ? nullptr : &it->second;
}

static std::vector<HWND> GetAllInjectedWnds() {
    std::vector<HWND> out;
    std::lock_guard<std::mutex> lk(g_uiMapMutex);
    if (!g_uis) return out;
    for (auto const& kv : *g_uis) out.push_back(kv.first);
    return out;
}

static std::vector<HWND> GetDeadInjectedWnds() {
    std::vector<HWND> out;
    std::lock_guard<std::mutex> lk(g_uiMapMutex);
    if (!g_uis) return out;
    for (auto const& kv : *g_uis) {
        if (!kv.first || !IsWindow(kv.first)) out.push_back(kv.first);
    }
    return out;
}

static std::vector<HWND> GetLiveInjectedWnds() {
    std::vector<HWND> out;
    std::lock_guard<std::mutex> lk(g_uiMapMutex);
    if (!g_uis) return out;
    for (auto const& kv : *g_uis) {
        if (kv.first && IsWindow(kv.first)) out.push_back(kv.first);
    }
    return out;
}

static bool HasInjectedWnd(HWND hw) {
    std::lock_guard<std::mutex> lk(g_uiMapMutex);
    return g_uis && g_uis->find(hw) != g_uis->end();
}

static void RequestLyricsForCurrentTrackIfNeeded(bool forceOpen = false) {
    if (g_unloading || (!forceOpen && !AnyCardOpen())) return;
    LyricRequest req;
    bool enqueue = false;
    {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        if (!g_cfg.enableLyrics) {
            g_lyricStatus = L"Lyrics disabled in settings";
            return;
        }
        if (!g_media.hasSession || g_media.title.empty()) return;
        std::wstring key = g_media.title + L"|" + g_media.artist;
        if (key == g_lastLyricKey) return;
        g_lastLyricKey = key;
        g_loadedLyricKey.clear();
        g_lyrics.clear();
        g_lyricStatus = L"Loading lyrics…";
        req = {key, g_media.title, g_media.artist, g_media.durSec};
        enqueue = true;
    }
    if (enqueue) {
        {
            std::lock_guard<std::mutex> lk(g_lyricMutex);
            g_pendingLyricReq = std::move(req);
            g_hasPendingLyricReq = true;
        }
        g_lyricCv.notify_one();
    }
}

// ===========================================================================
// Run lambda safely on Shell_TrayWnd's real XAML UI thread
// ===========================================================================
using WindowThreadProc = void(*)(void*);

static bool RunFromWindowThread(HWND hWnd, WindowThreadProc proc, void* param) {
    static const UINT RUN_MSG = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct Payload {
        WindowThreadProc proc;
        void* param;
    };
    static std::mutex s_mtx;
    static std::set<const void*> s_live;

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        try { proc(param); } catch (...) {}
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM w, LPARAM l) CALLBACK -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(l);
                if (cwp->message == RUN_MSG) {
                    auto* p = reinterpret_cast<Payload*>(cwp->lParam);
                    bool ours = false;
                    {
                        std::lock_guard<std::mutex> lk(s_mtx);
                        ours = s_live.erase(p) == 1;
                    }
                    if (ours && p && p->proc) {
                        try { p->proc(p->param); } catch (...) {}
                    }
                }
            }
            return CallNextHookEx(nullptr, code, w, l);
        },
        nullptr, tid);
    if (!hook) return false;

    Payload pay{proc, param};
    {
        std::lock_guard<std::mutex> lk(s_mtx);
        s_live.insert(&pay);
    }
    SendMessageW(hWnd, RUN_MSG, 0, reinterpret_cast<LPARAM>(&pay));
    {
        std::lock_guard<std::mutex> lk(s_mtx);
        s_live.erase(&pay);
    }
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

static std::vector<HWND> FindCurrentProcessTaskbarWnds() {
    std::vector<HWND> found;
    EnumWindows(
        [](HWND hw, LPARAM lp) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hw, &pid);
            if (pid != GetCurrentProcessId()) return TRUE;
            wchar_t cls[64]{};
            GetClassNameW(hw, cls, 64);
            if (_wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
                _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                reinterpret_cast<std::vector<HWND>*>(lp)->push_back(hw);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found;
}

static XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    try {
        if (!hTaskbarWnd) return nullptr;
        wchar_t clsBuf[64]{};
        GetClassNameW(hTaskbarWnd, clsBuf, ARRAYSIZE(clsBuf));
        bool isSecondary = (_wcsicmp(clsBuf, L"Shell_SecondaryTrayWnd") == 0);
        HWND hSw = isSecondary
                       ? FindWindowExW(hTaskbarWnd, nullptr, L"WorkerW", nullptr)
                       : (HWND)GetPropW(hTaskbarWnd, L"TaskbandHWND");
        if (!hSw) return nullptr;
        void* tb = (void*)GetWindowLongPtrW(hSw, 0);
        void* expectedVftable = isSecondary
                                    ? CSecondaryTaskBand_ITaskListWndSite_vftable
                                    : CTaskBand_ITaskListWndSite_vftable;
        auto getTaskbarHost = isSecondary
                                  ? CSecondaryTaskBand_GetTaskbarHost_Original
                                  : CTaskBand_GetTaskbarHost_Original;
        if (!tb || !expectedVftable || !getTaskbarHost) {
            return nullptr;
        }

        void* site = tb;
        for (int i = 0;; ++i) {
            if (!IsReadableMemoryRange(site, sizeof(void*))) return nullptr;
            if (*(void**)site == expectedVftable) break;
            if (i == 20) return nullptr;
            site = (void**)site + 1;
        }

        void* hostPtr[2]{};
        getTaskbarHost(site, hostPtr);
        if (!hostPtr[0]) return nullptr;

        size_t taskbarElementIUnknownOffset = 0x10;
#if defined(_M_X64)
        {
            const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
            if (b && b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC &&
                b[4] == 0x48 && b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
                taskbarElementIUnknownOffset = b[7];
            } else {
                Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
            }
        }
#elif defined(_M_ARM64)
        {
            const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
            if (p && p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
                p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
                taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
            } else {
                Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
            }
        }
#else
#error "Unsupported architecture"
#endif

        auto* unk = *(::IUnknown**)((BYTE*)hostPtr[0] + taskbarElementIUnknownOffset);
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
        if (nm == L"SystemTrayFrameGrid" || nm == L"NotificationAreaIcons" || nm == L"SystemTrayIcon") {
            return true;
        }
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
                    fe && (winrt::get_class_name(fe) == L"Taskbar.TaskbarFrame" ||
                           fe.Name() == L"TaskbarFrame")) {
                    frame = fe;
                } else {
                    next.push_back(ch);
                }
            }
        }
        lvl.swap(next);
    }
    if (!frame) {
        Wh_Log(L"Taskbar.TaskbarFrame not found yet; waiting for XAML init");
        return nullptr;
    }

    // Never fall back to a global RootGrid search (which could hit SystemTrayFrameGrid).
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
                        Wh_Log(L"Target verified -> %s::%s (cols=%d, %.0fx%.0f, repeater=1)",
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
        Wh_Log(L"Target inside TaskbarFrame -> %s::%s (cols=%d, %.0fx%.0f, repeater=0)",
               winrt::get_class_name(fallbackInFrame).c_str(), fallbackInFrame.Name().c_str(),
               (int)fallbackInFrame.ColumnDefinitions().Size(),
               fallbackInFrame.ActualWidth(), fallbackInFrame.ActualHeight());
        return fallbackInFrame;
    }
    Wh_Log(L"TaskbarFrame found, but its RootGrid is not ready yet");
    return nullptr;
}

// ===========================================================================
// SMTC Session Picking, Event-Driven Workers & Thumbnail Loader
// ===========================================================================
static bool IsSessionPlaying(GlobalSystemMediaTransportControlsSession const& s) {
    if (!s) return false;
    try {
        auto pb = s.GetPlaybackInfo();
        return pb && pb.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
    } catch (...) {
        return false;
    }
}

static GlobalSystemMediaTransportControlsSession PickSession(
    GlobalSystemMediaTransportControlsSessionManager const& mgr,
    winrt::Windows::Foundation::Collections::IVectorView<GlobalSystemMediaTransportControlsSession> const& all) {
    std::wstring pref;
    {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        pref = g_preferredSessionId;
    }
    auto cur = mgr.GetCurrentSession();
    if (!pref.empty() && all) {
        for (auto const& s : all) {
            if (std::wstring(s.SourceAppUserModelId().c_str()) == pref) return s;
        }
        // Pinned session closed — clear preference so auto-switching resumes.
        std::lock_guard<std::mutex> lk(g_stateMutex);
        if (g_preferredSessionId == pref) g_preferredSessionId.clear();
    }
    if (cur && IsSessionPlaying(cur)) return cur;
    if (all) {
        for (auto const& s : all) {
            if (IsSessionPlaying(s)) return s;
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
        {
            std::lock_guard<std::mutex> lk(g_stateMutex);
            g_preferredSessionId = targetSession;
            g_lastThumbKey.clear();
        }
        NotifySmtcWorker();
        return;
    }
    if (cmd == L"prev" || cmd == L"next") {
        bool doSeek = false;
        double targetSec = 0.0;
        {
            std::lock_guard<std::mutex> lk(g_stateMutex);
            if (!g_media.hasSession) return;
            bool isPrev = (cmd == L"prev");
            bool canSkip = isPrev ? g_media.canPrev : g_media.canNext;
            if (!canSkip) {
                if (!g_media.canSeek) return;
                auto now = std::chrono::steady_clock::now();
                double cur = g_media.posSec;
                if (g_media.isPlaying && g_media.capturedAt.time_since_epoch().count() > 0) {
                    cur += std::chrono::duration<double>(now - g_media.capturedAt).count();
                }
                double delta = isPrev ? -10.0 : 10.0;
                targetSec = std::max(0.0, cur + delta);
                if (g_media.durSec > 0.0 && targetSec > g_media.durSec) targetSec = g_media.durSec;
                g_optSeekVal = targetSec;
                g_optSeekAt = now;
                g_optSeekUntil = now + std::chrono::milliseconds(1500);
                g_media.posSec = targetSec;
                g_media.capturedAt = now;
                doSeek = true;
            }
        }
        if (doSeek) {
            EnqueueMediaCommand({L"seek", targetSec, false, 0});
        } else {
            EnqueueMediaCommand({std::move(cmd), 0.0, false, 0});
        }
        return;
    }
    if (cmd == L"shuffle") {
        bool nextVal = false;
        {
            std::lock_guard<std::mutex> lk(g_stateMutex);
            if (!g_media.hasSession || !g_media.canShuffle) return;
            bool base = (std::chrono::steady_clock::now() < g_optShuffleUntil)
                            ? g_optShuffleVal
                            : g_media.isShuffling;
            nextVal = !base;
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
            if (!g_media.hasSession || !g_media.canRepeat) return;
            int cur = (std::chrono::steady_clock::now() < g_optRepeatUntil)
                          ? g_optRepeatVal
                          : g_media.repeatMode;
            nextMode = (cur == 0) ? 2 : (cur == 2 ? 1 : 0); // Off -> All -> One -> Off
            g_optRepeatVal = nextMode;
            g_optRepeatUntil = std::chrono::steady_clock::now() + std::chrono::seconds(3);
            g_media.repeatMode = nextMode;
        }
        EnqueueMediaCommand({L"repeat", 0.0, false, nextMode});
        return;
    }
    if (cmd == L"seek") {
        double clamped = seekSec;
        {
            std::lock_guard<std::mutex> lk(g_stateMutex);
            if (!g_media.hasSession || !g_media.canSeek) return;
            auto now = std::chrono::steady_clock::now();
            clamped = (g_media.durSec > 0.0)
                          ? std::clamp(seekSec, 0.0, g_media.durSec)
                          : std::max(0.0, seekSec);
            g_optSeekVal = clamped;
            g_optSeekAt = now;
            g_optSeekUntil = now + std::chrono::milliseconds(1500);
            g_media.posSec = clamped;
            g_media.capturedAt = now;
        }
        EnqueueMediaCommand({L"seek", clamped, false, 0});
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
            // Coalesce consecutive seek commands so only the newest target executes.
            if (mc.cmd == L"seek") {
                while (!g_cmdQueue.empty() && g_cmdQueue.front().cmd == L"seek") {
                    mc = std::move(g_cmdQueue.front());
                    g_cmdQueue.pop();
                }
            }
        }
        try {
            auto mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            if (!mgr) continue;
            auto s = PickSession(mgr, mgr.GetSessions());
            if (!s) continue;
            if (mc.cmd == L"shuffle") {
                bool ok = s.TryChangeShuffleActiveAsync(mc.boolVal).get();
                Wh_Log(L"Shuffle(%d) -> %d", mc.boolVal ? 1 : 0, ok ? 1 : 0);
            } else if (mc.cmd == L"repeat") {
                auto mode = mc.intVal == 1
                                ? MediaPlaybackAutoRepeatMode::Track
                                : (mc.intVal == 2 ? MediaPlaybackAutoRepeatMode::List
                                                  : MediaPlaybackAutoRepeatMode::None);
                bool ok = s.TryChangeAutoRepeatModeAsync(mode).get();
                Wh_Log(L"Repeat(%d) -> %d", mc.intVal, ok ? 1 : 0);
            } else if (mc.cmd == L"toggle") {
                (void)s.TryTogglePlayPauseAsync().get();
            } else if (mc.cmd == L"prev") {
                (void)s.TrySkipPreviousAsync().get();
            } else if (mc.cmd == L"next") {
                (void)s.TrySkipNextAsync().get();
            } else if (mc.cmd == L"seek") {
                auto pb = s.GetPlaybackInfo();
                if (!pb || !pb.Controls() || !pb.Controls().IsPlaybackPositionEnabled()) {
                    {
                        std::lock_guard<std::mutex> lk(g_stateMutex);
                        g_optSeekUntil = {};
                    }
                    Wh_Log(L"Seek(%.2fs) skipped: session reports CanSeek=0", mc.seekSec);
                    NotifySmtcWorker();
                    continue;
                }
                int64_t relTicks = static_cast<int64_t>(std::llround(mc.seekSec * 10000000.0));
                int64_t startTicks = 0;
                if (auto tl = s.GetTimelineProperties()) {
                    startTicks = tl.StartTime().count();
                }
                int64_t absTicks = startTicks + relTicks;
                bool ok = s.TryChangePlaybackPositionAsync(absTicks).get();
                if (!ok && absTicks != relTicks) {
                    ok = s.TryChangePlaybackPositionAsync(relTicks).get();
                }
                if (!ok) {
                    {
                        std::lock_guard<std::mutex> lk(g_stateMutex);
                        g_optSeekUntil = {};
                    }
                    NotifySmtcWorker();
                }
                Wh_Log(L"Seek(%.2fs, abs=%lld) -> %d", mc.seekSec, (long long)absTicks, ok ? 1 : 0);
            }
        } catch (...) {}
    }
    winrt::uninit_apartment();
}

static void RefreshUiOnThread(HWND hw);

static void NotifyLiveTaskbarsRefresh() {
    if (g_unloading) return;
    for (HWND curHw : GetLiveInjectedWnds()) {
        if (g_unloading) break;
        if (curHw && IsWindow(curHw)) {
            RunFromWindowThread(
                curHw,
                [](void* p) { RefreshUiOnThread(reinterpret_cast<HWND>(p)); },
                curHw);
        }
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
            bool updated = false;
            {
                std::lock_guard<std::mutex> lk(g_stateMutex);
                if (g_cfg.enableLyrics && (g_media.title + L"|" + g_media.artist) == req.key) {
                    g_lyrics = std::move(fetched);
                    g_loadedLyricKey = req.key;
                    g_lyricStatus = g_lyrics.empty() ? L"No synced lyrics found" : L"";
                    updated = true;
                }
            }
            if (updated) NotifyLiveTaskbarsRefresh();
        } catch (...) {
            bool updated = false;
            {
                std::lock_guard<std::mutex> lk(g_stateMutex);
                if (g_cfg.enableLyrics && (g_media.title + L"|" + g_media.artist) == req.key) {
                    g_loadedLyricKey = req.key;
                    g_lyricStatus = L"Lyrics request failed";
                    updated = true;
                }
            }
            if (updated) NotifyLiveTaskbarsRefresh();
        }
    }
}

static uint64_t HashThumbBytes(const uint8_t* data, size_t len) {
    uint64_t h = 14695981039346656037ULL;
    for (size_t i = 0; i < len; ++i) {
        h ^= static_cast<uint64_t>(data[i]);
        h *= 1099511628211ULL;
    }
    return h;
}

enum class ThumbResult { Updated, StillOld, Missing };

static ThumbResult FetchThumbnailOnWorker(
    winrt::Windows::Storage::Streams::IRandomAccessStreamReference const& thumbRef,
    std::wstring const& cacheKey,
    uint64_t avoidHash,
    bool allowSameHash,
    uint64_t& outHash) {
    outHash = 0;
    try {
        if (!thumbRef) return ThumbResult::Missing;
        auto stream = thumbRef.OpenReadAsync().get();
        if (!stream || stream.Size() == 0 || stream.Size() > 5 * 1024 * 1024) {
            return ThumbResult::Missing;
        }
        uint32_t sz = static_cast<uint32_t>(stream.Size());
        DataReader reader(stream.GetInputStreamAt(0));
        uint32_t loaded = reader.LoadAsync(sz).get();
        if (loaded == 0) return ThumbResult::Missing;
        std::vector<uint8_t> buf(loaded);
        reader.ReadBytes(winrt::array_view<uint8_t>(buf));

        uint64_t h = HashThumbBytes(buf.data(), buf.size());
        outHash = h;
        // Apple Music often updates props.Title() before swapping props.Thumbnail();
        // hold off on displaying the previous track's exact bytes until retry or timeout.
        if (!allowSameHash && avoidHash != 0 && h == avoidHash) {
            return ThumbResult::StillOld;
        }

        // Write into an agile InMemoryRandomAccessStream on the worker thread so
        // UI threads only clone the stream and call BitmapImage::SetSource() synchronously.
        InMemoryRandomAccessStream mem;
        DataWriter writer(mem.GetOutputStreamAt(0));
        writer.WriteBytes(winrt::array_view<uint8_t const>(buf));
        writer.StoreAsync().get();
        writer.DetachStream();
        mem.Seek(0);

        InMemoryRandomAccessStream ambientMem{nullptr};
        try {
            auto decoder = BitmapDecoder::CreateAsync(mem).get();
            BitmapTransform xform;
            xform.ScaledWidth(16);
            xform.ScaledHeight(16);
            xform.InterpolationMode(BitmapInterpolationMode::Linear);
            auto pixelData = decoder.GetPixelDataAsync(
                BitmapPixelFormat::Bgra8,
                BitmapAlphaMode::Ignore,
                xform,
                ExifOrientationMode::RespectExifOrientation,
                ColorManagementMode::ColorManageToSRgb).get();
            auto px = pixelData.DetachPixelData();
            if (px.size() == 16u * 16u * 4u) {
                auto bmpBytes = BuildBlurredAmbientBmp(px.data(), 16, 16);
                if (!bmpBytes.empty()) {
                    InMemoryRandomAccessStream am;
                    DataWriter aw(am.GetOutputStreamAt(0));
                    aw.WriteBytes(winrt::array_view<uint8_t const>(bmpBytes));
                    aw.StoreAsync().get();
                    aw.DetachStream();
                    am.Seek(0);
                    ambientMem = am;
                }
            }
        } catch (...) {}
        mem.Seek(0);

        std::lock_guard<std::mutex> lk(g_stateMutex);
        g_thumbStream = mem;
        g_ambientStream = ambientMem;
        g_thumbKey = cacheKey;
        g_thumbCleared = false;
        g_thumbVersion.fetch_add(1);
        return ThumbResult::Updated;
    } catch (...) {
        return ThumbResult::Missing;
    }
}

// ===========================================================================
// UI Builders & Sync (per-taskbar UI thread; looked up safely by HWND)
// ===========================================================================
static void RefreshUiOnThread(HWND hw);

static void ApplyThumbnailOnUiThread(UiState& ui) {
    uint64_t ver = g_thumbVersion.load();
    if (ui.appliedThumbVersion == ver) return;
    IRandomAccessStream stream{nullptr};
    IRandomAccessStream ambientStream{nullptr};
    std::wstring key;
    bool cleared = false;
    {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        stream = g_thumbStream;
        ambientStream = g_ambientStream;
        key = g_thumbKey;
        cleared = g_thumbCleared;
    }
    if (!ui.artEllipse || !ui.fArtBorder) return;
    if (cleared || !stream) {
        ui.artEllipse.Fill(nullptr);
        ui.artEllipse.Visibility(Visibility::Collapsed);
        ui.artFallback.Visibility(Visibility::Visible);
        ui.fArtBorder.Background(BrushARGB(34, 255, 255, 255));
        ui.fArtFallback.Visibility(Visibility::Visible);
        if (ui.ambientLayer) {
            ui.ambientLayer.Background(nullptr);
            ui.ambientLayer.Opacity(0.0);
        }
        ui.uiThumbKey = key;
        ui.appliedThumbVersion = ver;
        return;
    }
    try {
        auto cloned = stream.CloneStream();
        cloned.Seek(0);
        BitmapImage bmp;
        bmp.DecodePixelWidth(160);
        bmp.SetSource(cloned);
        ImageBrush b1;
        b1.ImageSource(bmp);
        b1.Stretch(Stretch::UniformToFill);
        ImageBrush b2;
        b2.ImageSource(bmp);
        b2.Stretch(Stretch::UniformToFill);
        ui.artEllipse.Fill(b1);
        ui.artEllipse.Visibility(Visibility::Visible);
        ui.artFallback.Visibility(Visibility::Collapsed);
        ui.fArtBorder.Background(b2);
        ui.fArtFallback.Visibility(Visibility::Collapsed);
        if (ui.ambientLayer) {
            if (ambientStream) {
                auto ambClone = ambientStream.CloneStream();
                ambClone.Seek(0);
                BitmapImage ambBmp;
                ambBmp.SetSource(ambClone);
                ImageBrush ab;
                ab.ImageSource(ambBmp);
                ab.Stretch(Stretch::UniformToFill);
                ui.ambientLayer.Background(ab);
                try {
                    ui.ambientLayer.Opacity(0.0);
                    Storyboard asb;
                    DoubleAnimation aa;
                    aa.From(0.0);
                    aa.To(0.48);
                    aa.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(220)));
                    CubicEase ae;
                    ae.EasingMode(EasingMode::EaseOut);
                    aa.EasingFunction(ae);
                    Storyboard::SetTarget(aa, ui.ambientLayer);
                    Storyboard::SetTargetProperty(aa, L"Opacity");
                    asb.Children().Append(aa);
                    asb.Begin();
                } catch (...) {
                    ui.ambientLayer.Opacity(0.48);
                }
            } else {
                ui.ambientLayer.Background(nullptr);
                ui.ambientLayer.Opacity(0.0);
            }
        }
        ui.uiThumbKey = key;
        ui.appliedThumbVersion = ver;
    } catch (...) {}
}

static Button MakeIconButton(const wchar_t* glyph, double glyphSize, double btnSize,
                             uint8_t alpha, std::function<void()> onClick) {
    FontIcon fi;
    fi.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    fi.Glyph(glyph);
    fi.FontSize(glyphSize);
    fi.Foreground(BrushARGB(alpha, 255, 255, 255));
    Button b;
    b.Content(fi);
    b.Width(btnSize);
    b.Height(btnSize);
    b.Padding({0, 0, 0, 0});
    b.Background(BrushARGB(0, 0, 0, 0));
    b.BorderThickness({0, 0, 0, 0});
    b.CornerRadius({btnSize / 2.0, btnSize / 2.0, btnSize / 2.0, btnSize / 2.0});
    b.Click([onClick](IInspectable const&, RoutedEventArgs const&) {
        if (onClick && !g_unloading) onClick();
    });
    return b;
}

static void SelectTab(HWND hw, int idx) {
    UiState* uip = FindUiOnThread(hw);
    if (!uip) return;
    auto& ui = *uip;
    ui.activeTab = idx;
    if (!ui.pageNow) return;
    Grid target = (idx == 0 ? ui.pageNow : (idx == 1 ? ui.pageLyr : ui.pageApps));
    ui.pageNow.Visibility(idx == 0 ? Visibility::Visible : Visibility::Collapsed);
    ui.pageLyr.Visibility(idx == 1 ? Visibility::Visible : Visibility::Collapsed);
    ui.pageApps.Visibility(idx == 2 ? Visibility::Visible : Visibility::Collapsed);
    ui.tabNowLine.Opacity(idx == 0 ? 1.0 : 0.0);
    ui.tabLyrLine.Opacity(idx == 1 ? 1.0 : 0.0);
    ui.tabAppsLine.Opacity(idx == 2 ? 1.0 : 0.0);
    ui.tabNowBtn.Opacity(idx == 0 ? 1.0 : 0.55);
    ui.tabLyrBtn.Opacity(idx == 1 ? 1.0 : 0.55);
    ui.tabAppsBtn.Opacity(idx == 2 ? 1.0 : 0.55);
    if (idx == 1) {
        ui.lastLyrHighlight = -1;
        ui.lyrNeedsScroll = true;
    }
    try {
        target.Opacity(0.0);
        Storyboard sb;
        DoubleAnimation fa;
        fa.From(0.0);
        fa.To(1.0);
        fa.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(190)));
        CubicEase ce;
        ce.EasingMode(EasingMode::EaseOut);
        fa.EasingFunction(ce);
        Storyboard::SetTarget(fa, target);
        Storyboard::SetTargetProperty(fa, L"Opacity");
        sb.Children().Append(fa);
        sb.Begin();
    } catch (...) {
        target.Opacity(1.0);
    }
    if (idx == 1 && ui.flyoutOpen) RefreshUiOnThread(hw);
}

static Button MakeTabButton(HWND hw, const wchar_t* label, int idx, Border& underlineOut) {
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
    u.Height(1.6);
    u.Width(18);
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
    b.Click([hw, idx](IInspectable const&, RoutedEventArgs const&) {
        if (!g_unloading) SelectTab(hw, idx);
    });
    return b;
}

static PillVisualState GetRestingPillState(HWND hw) {
    ModConfig cfg;
    bool hasSession = false;
    bool isPlaying = false;
    {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        cfg = g_cfg;
        hasSession = g_media.hasSession;
        isPlaying = g_media.isPlaying;
    }
    UiState* uip = FindUiOnThread(hw);
    bool orbExpired = uip ? uip->orbExpired : false;
    return ComputeRestingPillState(cfg.shrinkWhenNotPlaying, hasSession, isPlaying, orbExpired);
}

static void TransitionPillState(HWND hw, PillVisualState next) {
    UiState* uip = FindUiOnThread(hw);
    if (!uip || !uip->pill || g_unloading) return;
    auto& ui = *uip;
    try {
        bool expand = (next == PillVisualState::Expanded);
        bool toOrb = (next == PillVisualState::Orb);
        ui.hovered = expand;
        ui.pillState = next;
        if (ui.hideIconsTimer) ui.hideIconsTimer.Stop();

        double curW = ui.pill.ActualWidth() > 0 ? ui.pill.ActualWidth() : ui.pill.Width();
        if (ui.expandSb) {
            ui.expandSb.Stop();
            ui.expandSb = nullptr;
        }

        const ModConfig cfg = GetConfig();
        double targetW = expand ? (double)cfg.pillWidth
                                : (toOrb ? kOrbSize : (double)cfg.collapsedWidth);
        if (!toOrb) {
            ui.pill.Padding({4, 0, 6, 0});
            if (ui.artHost) ui.artHost.Margin({0, 0, 8, 0});
            if (ui.pillTextPanel) ui.pillTextPanel.Visibility(Visibility::Visible);
        }
        if (expand) {
            if (ui.leftControls) ui.leftControls.Visibility(Visibility::Visible);
            if (ui.rightControls) ui.rightControls.Visibility(Visibility::Visible);
            if (ui.moreBtn) ui.moreBtn.Visibility(Visibility::Visible);
        }
        if (ui.pillProgTrack) {
            if (toOrb) {
                ui.pillProgTrack.Visibility(Visibility::Collapsed);
            } else {
                ui.pillProgTrack.Margin(
                    expand ? Thickness{30, 0, 4, 1.5} : Thickness{30, 0, 12, 1.5});
            }
        }

        Storyboard sb;
        auto wDur = DurationHelper::FromTimeSpan(
            std::chrono::milliseconds(expand ? 340 : (toOrb ? 300 : 260)));
        DoubleAnimation wAnim;
        wAnim.From(curW);
        wAnim.To(targetW);
        wAnim.Duration(wDur);
        if (expand || toOrb) {
            ExponentialEase ee;
            ee.Exponent(expand ? 4.8 : 4.6);
            ee.EasingMode(EasingMode::EaseOut);
            wAnim.EasingFunction(ee);
        } else {
            CubicEase ce;
            ce.EasingMode(EasingMode::EaseInOut);
            wAnim.EasingFunction(ce);
        }
        wAnim.EnableDependentAnimation(true);
        Storyboard::SetTarget(wAnim, ui.pill);
        Storyboard::SetTargetProperty(wAnim, L"Width");
        sb.Children().Append(wAnim);

        // Gentle hover wash brighten matching Windows 11's native Search pill (13% -> 20% white)
        if (ui.pillBgBrush) {
            ColorAnimation bgAnim;
            bgAnim.To(Color{static_cast<uint8_t>(expand ? 52 : 34), 255, 255, 255});
            bgAnim.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(expand ? 180 : 200)));
            CubicEase bgEase;
            bgEase.EasingMode(EasingMode::EaseOut);
            bgAnim.EasingFunction(bgEase);
            bgAnim.EnableDependentAnimation(true);
            Storyboard::SetTarget(bgAnim, ui.pillBgBrush);
            Storyboard::SetTargetProperty(bgAnim, L"Color");
            sb.Children().Append(bgAnim);
        }

        if (ui.artHost) {
            DoubleAnimation artOp;
            artOp.To(toOrb ? 0.78 : 1.0);
            artOp.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(toOrb ? 220 : 180)));
            CubicEase artEase;
            artEase.EasingMode(EasingMode::EaseOut);
            artOp.EasingFunction(artEase);
            Storyboard::SetTarget(artOp, ui.artHost);
            Storyboard::SetTargetProperty(artOp, L"Opacity");
            sb.Children().Append(artOp);
        }

        if (ui.pillTextPanel) {
            DoubleAnimation txtOp;
            txtOp.To(toOrb ? 0.0 : 1.0);
            txtOp.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(toOrb ? 110 : 200)));
            txtOp.BeginTime(TimeSpan{std::chrono::milliseconds(toOrb ? 0 : 40)});
            CubicEase txtEase;
            txtEase.EasingMode(toOrb ? EasingMode::EaseIn : EasingMode::EaseOut);
            txtOp.EasingFunction(txtEase);
            Storyboard::SetTarget(txtOp, ui.pillTextPanel);
            Storyboard::SetTargetProperty(txtOp, L"Opacity");
            sb.Children().Append(txtOp);
        }

        auto fDur = DurationHelper::FromTimeSpan(std::chrono::milliseconds(expand ? 240 : 110));
        auto fDelay = TimeSpan{std::chrono::milliseconds(expand ? 55 : 0)};
        CubicEase fEase;
        fEase.EasingMode(expand ? EasingMode::EaseOut : EasingMode::EaseIn);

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

        addFadeSlide(ui.leftControls, ui.leftTrans, -8.0);
        addFadeSlide(ui.rightControls, ui.rightTrans, 8.0);
        addFadeSlide(ui.moreBtn, nullptr, 0.0);

        ui.expandSb = sb;
        sb.Begin();

        if (!expand && ui.hideIconsTimer) ui.hideIconsTimer.Start();
    } catch (...) {}
}

static void ApplyPillPlacement(UiState& ui, const ModConfig& cfg) {
    double rootW = 0.0;
    if (ui.rootGrid) rootW = ui.rootGrid.ActualWidth();
    PillLayout lay = ComputePillLayout(cfg, rootW);
    if (ui.pill) {
        ui.pill.HorizontalAlignment(lay.alignRight ? HorizontalAlignment::Right
                                                   : HorizontalAlignment::Left);
        ui.pill.Margin({lay.marginLeft, 0.0, lay.marginRight, 0.0});
    }
    if (ui.flyout) {
        auto fp = lay.popupAlignRight ? FlyoutPlacementMode::TopEdgeAlignedRight
                                      : FlyoutPlacementMode::TopEdgeAlignedLeft;
        ui.flyout.Placement(fp);
    }
}

static void OpenPopup(HWND hw, int tabIdx) {
    try {
        UiState* uip = FindUiOnThread(hw);
        if (!uip || !uip->flyout || !uip->pill || g_unloading) return;
        RequestLyricsForCurrentTrackIfNeeded(true);
        SelectTab(hw, tabIdx);
        if (uip->flyoutOpen) return;
        const ModConfig cfg = GetConfig();
        ApplyPillPlacement(*uip, cfg);
        try {
            uip->flyout.OverlayInputPassThroughElement(uip->pill);
        } catch (...) {}
        double rootW = uip->rootGrid ? uip->rootGrid.ActualWidth() : 0.0;
        PillLayout lay = ComputePillLayout(cfg, rootW);
        FlyoutShowOptions opts;
        opts.Placement(lay.popupAlignRight ? FlyoutPlacementMode::TopEdgeAlignedRight
                                           : FlyoutPlacementMode::TopEdgeAlignedLeft);
        opts.ShowMode(FlyoutShowMode::Standard);
        uip->flyout.ShowAt(uip->pill, opts);
    } catch (...) {}
}

static void StyleSeekSliderMonochrome(Slider const& sl) {
    auto res = sl.Resources();
    auto white = BrushARGB(255, 255, 255, 255);
    auto track = BrushARGB(68, 255, 255, 255);
    auto thumbRim = BrushARGB(160, 255, 255, 255);
    for (auto k : {L"SliderTrackValueFill", L"SliderTrackValueFillPointerOver", L"SliderTrackValueFillPressed"}) {
        res.Insert(winrt::box_value(k), white);
    }
    for (auto k : {L"SliderTrackFill", L"SliderTrackFillPointerOver", L"SliderTrackFillPressed"}) {
        res.Insert(winrt::box_value(k), track);
    }
    for (auto k : {L"SliderThumbBackground", L"SliderThumbBackgroundPointerOver", L"SliderThumbBackgroundPressed"}) {
        res.Insert(winrt::box_value(k), white);
    }
    res.Insert(winrt::box_value(L"SliderOuterThumbBackground"), thumbRim);
}

static void BuildFlyout(UiState& ui) {
    ui.flyout = Flyout();
    const ModConfig initCfg = GetConfig();
    ui.flyout.Placement(initCfg.position == PillPosition::Right
                            ? FlyoutPlacementMode::TopEdgeAlignedRight
                            : FlyoutPlacementMode::TopEdgeAlignedLeft);
    ui.flyout.ShouldConstrainToRootBounds(false);
    try {
        ui.flyout.LightDismissOverlayMode(LightDismissOverlayMode::Off);
    } catch (...) {}
    HWND hw = ui.hwnd;
    ui.flyoutOpenedToken = ui.flyout.Opened([hw](IInspectable const&, IInspectable const&) {
        UiState* uip = FindUiOnThread(hw);
        if (!uip || g_unloading) return;
        auto& u = *uip;
        if (!u.flyoutOpen) {
            u.flyoutOpen = true;
            g_openCardCount.fetch_add(1);
        }
        RequestLyricsForCurrentTrackIfNeeded();
        if (u.progressTimer && !u.progressTimer.IsEnabled()) u.progressTimer.Start();
        try {
            if (u.card && u.cardTrans) {
                u.card.Opacity(0.0);
                u.cardTrans.TranslateY(18.0);
                u.cardTrans.ScaleX(0.95);
                u.cardTrans.ScaleY(0.95);
                Storyboard sb;
                ExponentialEase ee;
                ee.Exponent(4.2);
                ee.EasingMode(EasingMode::EaseOut);
                auto dur = DurationHelper::FromTimeSpan(std::chrono::milliseconds(300));
                DoubleAnimation op;
                op.From(0.0);
                op.To(1.0);
                op.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(220)));
                op.EasingFunction(ee);
                DoubleAnimation ty;
                ty.From(18.0);
                ty.To(0.0);
                ty.Duration(dur);
                ty.EasingFunction(ee);
                DoubleAnimation sx;
                sx.From(0.95);
                sx.To(1.0);
                sx.Duration(dur);
                sx.EasingFunction(ee);
                DoubleAnimation sy;
                sy.From(0.95);
                sy.To(1.0);
                sy.Duration(dur);
                sy.EasingFunction(ee);
                Storyboard::SetTarget(op, u.card);
                Storyboard::SetTargetProperty(op, L"Opacity");
                Storyboard::SetTarget(ty, u.cardTrans);
                Storyboard::SetTargetProperty(ty, L"TranslateY");
                Storyboard::SetTarget(sx, u.cardTrans);
                Storyboard::SetTargetProperty(sx, L"ScaleX");
                Storyboard::SetTarget(sy, u.cardTrans);
                Storyboard::SetTargetProperty(sy, L"ScaleY");
                sb.Children().Append(op);
                sb.Children().Append(ty);
                sb.Children().Append(sx);
                sb.Children().Append(sy);
                sb.Begin();
            }
        } catch (...) {
            if (u.card) u.card.Opacity(1.0);
        }
        RefreshUiOnThread(hw);
    });
    ui.hasFlyoutOpenedToken = true;
    ui.flyoutClosedToken = ui.flyout.Closed([hw](IInspectable const&, IInspectable const&) {
        UiState* uip = FindUiOnThread(hw);
        if (!uip || g_unloading) return;
        if (uip->flyoutOpen) {
            uip->flyoutOpen = false;
            int prev = g_openCardCount.load();
            while (prev > 0 && !g_openCardCount.compare_exchange_weak(prev, prev - 1)) {}
        }
        if (uip->collapseTimer) uip->collapseTimer.Start();
    });
    ui.hasFlyoutClosedToken = true;

    Style ps;
    ps.TargetType(winrt::xaml_typename<FlyoutPresenter>());
    ps.Setters().Append(Setter(XamlControl::BackgroundProperty(), BrushARGB(0, 0, 0, 0)));
    ps.Setters().Append(Setter(XamlControl::BorderThicknessProperty(), winrt::box_value(Thickness{0, 0, 0, 0})));
    ps.Setters().Append(Setter(XamlControl::PaddingProperty(), winrt::box_value(Thickness{0, 0, 0, 0})));
    ps.Setters().Append(Setter(FrameworkElement::MaxWidthProperty(), winrt::box_value(420.0)));
    ps.Setters().Append(Setter(FrameworkElement::MaxHeightProperty(), winrt::box_value(560.0)));
    ps.Setters().Append(Setter(ScrollViewer::VerticalScrollBarVisibilityProperty(),
                               winrt::box_value(ScrollBarVisibility::Disabled)));
    ps.Setters().Append(Setter(ScrollViewer::HorizontalScrollBarVisibilityProperty(),
                               winrt::box_value(ScrollBarVisibility::Disabled)));
    ui.flyout.FlyoutPresenterStyle(ps);

    // Tall vertical smoked-glass card with a multi-color YouTube Ambient Mode halo
    ui.card = Border();
    ui.cardTrans = CompositeTransform();
    ui.card.RenderTransformOrigin({0.5, 1.0});
    ui.card.RenderTransform(ui.cardTrans);
    ui.card.Width(308);
    ui.card.Height(486);
    ui.card.Margin({0, 0, 0, 10});
    ui.card.CornerRadius({24, 24, 24, 24});
    ui.card.Background(BrushARGB(245, 16, 18, 24));
    ui.card.BorderBrush(MakeGlassRimBrush(92, 50, 28));
    ui.card.BorderThickness({1, 1, 1, 1});
    ui.card.Padding({0, 0, 0, 0});

    Grid root;
    root.Margin({22, 16, 22, 18});
    RowDefinition r0;
    r0.Height(GridLengthHelper::Auto());
    RowDefinition r1;
    r1.Height({1, GridUnitType::Star});
    root.RowDefinitions().Append(r0);
    root.RowDefinitions().Append(r1);

    StackPanel tabs;
    tabs.Orientation(Orientation::Horizontal);
    tabs.HorizontalAlignment(HorizontalAlignment::Center);
    tabs.Margin({0, 0, 0, 14});
    ui.tabNowBtn = MakeTabButton(hw, L"Now Playing", 0, ui.tabNowLine);
    ui.tabLyrBtn = MakeTabButton(hw, L"Lyrics", 1, ui.tabLyrLine);
    ui.tabAppsBtn = MakeTabButton(hw, L"Apps", 2, ui.tabAppsLine);
    tabs.Children().Append(ui.tabNowBtn);
    tabs.Children().Append(ui.tabLyrBtn);
    tabs.Children().Append(ui.tabAppsBtn);
    Grid::SetRow(tabs, 0);
    root.Children().Append(tabs);

    Grid host;
    Grid::SetRow(host, 1);
    root.Children().Append(host);

    // Tab 0: Vertical Now Playing card
    ui.pageNow = Grid();
    for (int i = 0; i < 5; ++i) {
        RowDefinition rd;
        rd.Height(i == 4 ? GridLength{1, GridUnitType::Star} : GridLengthHelper::Auto());
        ui.pageNow.RowDefinitions().Append(rd);
    }

    ui.fArtBorder = Border();
    ui.fArtBorder.Width(162);
    ui.fArtBorder.Height(162);
    ui.fArtBorder.CornerRadius({22, 22, 22, 22});
    ui.fArtBorder.HorizontalAlignment(HorizontalAlignment::Center);
    ui.fArtBorder.Background(BrushARGB(34, 255, 255, 255));
    ui.fArtBorder.BorderBrush(MakeGlassRimBrush(64, 34, 18));
    ui.fArtBorder.BorderThickness({1, 1, 1, 1});
    ui.fArtBorder.Margin({0, 0, 0, 12});
    ui.fArtFallback = FontIcon();
    ui.fArtFallback.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    ui.fArtFallback.Glyph(L"\uE8D6");
    ui.fArtFallback.FontSize(46);
    ui.fArtFallback.Foreground(BrushARGB(200, 255, 255, 255));
    ui.fArtBorder.Child(ui.fArtFallback);
    Grid::SetRow(ui.fArtBorder, 0);
    ui.pageNow.Children().Append(ui.fArtBorder);

    StackPanel meta;
    meta.HorizontalAlignment(HorizontalAlignment::Center);
    meta.Margin({0, 0, 0, 12});

    ui.fApp = TextBlock();
    ui.fApp.Text(L"MEDIA");
    ui.fApp.FontSize(9.5);
    ui.fApp.FontWeight(FontWeights::SemiBold());
    ui.fApp.Foreground(BrushARGB(145, 255, 255, 255));
    ui.fApp.HorizontalAlignment(HorizontalAlignment::Center);

    ui.fTitle = TextBlock();
    ui.fTitle.Text(L"Nothing playing");
    ui.fTitle.FontFamily(FontFamily(L"Segoe UI Variable Display"));
    ui.fTitle.FontSize(18);
    ui.fTitle.FontWeight(FontWeights::SemiBold());
    ui.fTitle.Foreground(BrushARGB(255, 255, 255, 255));
    ui.fTitle.HorizontalAlignment(HorizontalAlignment::Center);
    ui.fTitle.TextTrimming(TextTrimming::CharacterEllipsis);
    ui.fTitle.MaxWidth(260);

    ui.fArtist = TextBlock();
    ui.fArtist.Text(L"Spotify, Apple Music, or browser");
    ui.fArtist.FontFamily(FontFamily(L"Segoe UI Variable Text"));
    ui.fArtist.FontSize(12.5);
    ui.fArtist.Foreground(BrushARGB(175, 255, 255, 255));
    ui.fArtist.HorizontalAlignment(HorizontalAlignment::Center);
    ui.fArtist.TextTrimming(TextTrimming::CharacterEllipsis);
    ui.fArtist.MaxWidth(260);

    meta.Children().Append(ui.fApp);
    meta.Children().Append(ui.fTitle);
    meta.Children().Append(ui.fArtist);
    Grid::SetRow(meta, 1);
    ui.pageNow.Children().Append(meta);

    // Seek slider: wire both handled pointer events and ValueChanged so click, drag, wheel,
    // and keyboard seeks all work reliably across Windows 11 XAML Slider internals.
    ui.seekWrap = StackPanel();
    ui.seekWrap.Margin({0, 0, 0, 10});
    ui.seekWrap.Background(BrushARGB(0, 0, 0, 0));
    ui.fSeek = Slider();
    ui.fSeek.Minimum(0);
    ui.fSeek.Maximum(100);
    ui.fSeek.Value(0);
    ui.fSeek.IsThumbToolTipEnabled(false);
    StyleSeekSliderMonochrome(ui.fSeek);
    auto commitSeek = [hw]() {
        UiState* uip = FindUiOnThread(hw);
        if (!uip || !uip->seeking || !uip->fSeek) return;
        uip->seeking = false;
        double target = uip->fSeek.Value();
        if (uip->fElapsed) uip->fElapsed.Text(FmtTime(target));
        SendMediaCommand(L"seek", target);
        RefreshUiOnThread(hw);
    };
    auto pressH = PointerEventHandler([hw](IInspectable const&, PointerRoutedEventArgs const&) {
        if (UiState* uip = FindUiOnThread(hw)) uip->seeking = true;
    });
    auto releaseH = PointerEventHandler([commitSeek](IInspectable const&, PointerRoutedEventArgs const&) {
        commitSeek();
    });
    auto lostH = PointerEventHandler([commitSeek](IInspectable const&, PointerRoutedEventArgs const&) {
        commitSeek();
    });
    auto cancelH = PointerEventHandler([hw](IInspectable const&, PointerRoutedEventArgs const&) {
        if (UiState* uip = FindUiOnThread(hw)) uip->seeking = false;
    });
    ui.fSeek.AddHandler(UIElement::PointerPressedEvent(), winrt::box_value(pressH), true);
    ui.fSeek.AddHandler(UIElement::PointerReleasedEvent(), winrt::box_value(releaseH), true);
    ui.fSeek.AddHandler(UIElement::PointerCaptureLostEvent(), winrt::box_value(lostH), true);
    ui.fSeek.AddHandler(UIElement::PointerCanceledEvent(), winrt::box_value(cancelH), true);
    ui.fSeek.ValueChanged([hw](IInspectable const&, RangeBaseValueChangedEventArgs const& e) {
        UiState* uip = FindUiOnThread(hw);
        if (!uip || !uip->seeking || uip->updatingSeekUi || g_unloading) return;
        if (uip->fElapsed) uip->fElapsed.Text(FmtTime(e.NewValue()));
    });

    Grid timesRow;
    timesRow.IsHitTestVisible(false);
    ui.fElapsed = TextBlock();
    ui.fElapsed.Text(L"0:00");
    ui.fElapsed.FontSize(10.5);
    ui.fElapsed.Foreground(BrushARGB(160, 255, 255, 255));
    ui.fElapsed.HorizontalAlignment(HorizontalAlignment::Left);

    ui.fDuration = TextBlock();
    ui.fDuration.Text(L"0:00");
    ui.fDuration.FontSize(10.5);
    ui.fDuration.Foreground(BrushARGB(160, 255, 255, 255));
    ui.fDuration.HorizontalAlignment(HorizontalAlignment::Right);

    timesRow.Margin({0, -4, 0, 0});
    timesRow.Children().Append(ui.fElapsed);
    timesRow.Children().Append(ui.fDuration);
    ui.seekWrap.Children().Append(ui.fSeek);
    ui.seekWrap.Children().Append(timesRow);
    Grid::SetRow(ui.seekWrap, 2);
    ui.pageNow.Children().Append(ui.seekWrap);

    // Centered transport row with aligned 36x48 shuffle/repeat containers
    StackPanel ctrl;
    ctrl.Orientation(Orientation::Horizontal);
    ctrl.HorizontalAlignment(HorizontalAlignment::Center);
    ctrl.VerticalAlignment(VerticalAlignment::Center);
    ctrl.Height(52);
    ctrl.Margin({0, 2, 0, 4});

    ui.shufWrap = Grid();
    ui.shufWrap.Width(36);
    ui.shufWrap.Height(48);
    ui.shufWrap.VerticalAlignment(VerticalAlignment::Center);
    ui.shufWrap.Background(BrushARGB(0, 0, 0, 0));
    ui.fShuffleBtn = MakeIconButton(L"\uE8B1", 13.5, 32, 240, []() { SendMediaCommand(L"shuffle"); });
    ui.fShuffleBtn.Opacity(0.45);
    ui.fShuffleBtn.HorizontalAlignment(HorizontalAlignment::Center);
    ui.fShuffleBtn.VerticalAlignment(VerticalAlignment::Center);
    ui.fShuffleDot = XamlEllipse();
    ui.fShuffleDot.Width(4);
    ui.fShuffleDot.Height(4);
    ui.fShuffleDot.Fill(BrushARGB(255, 255, 255, 255));
    ui.fShuffleDot.HorizontalAlignment(HorizontalAlignment::Center);
    ui.fShuffleDot.VerticalAlignment(VerticalAlignment::Bottom);
    ui.fShuffleDot.Margin({0, 0, 0, 2});
    ui.fShuffleDot.Visibility(Visibility::Collapsed);
    ui.shufWrap.Children().Append(ui.fShuffleBtn);
    ui.shufWrap.Children().Append(ui.fShuffleDot);

    ui.fPrevBtn = MakeIconButton(L"\uE892", 16, 36, 245, []() { SendMediaCommand(L"prev"); });
    ui.fPrevIcon = ui.fPrevBtn.Content().try_as<FontIcon>();
    ui.fPrevBtn.VerticalAlignment(VerticalAlignment::Center);
    ui.fPrevBtn.Margin({12, 0, 12, 0});

    ui.fPlayIcon = FontIcon();
    ui.fPlayIcon.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    ui.fPlayIcon.Glyph(L"\uE768");
    ui.fPlayIcon.FontSize(17);
    ui.fPlayIcon.Foreground(BrushARGB(255, 255, 255, 255));
    Button playB;
    playB.Content(ui.fPlayIcon);
    playB.Width(48);
    playB.Height(48);
    playB.CornerRadius({24, 24, 24, 24});
    playB.VerticalAlignment(VerticalAlignment::Center);
    playB.Background(BrushARGB(40, 255, 255, 255));
    playB.BorderBrush(MakeGlassRimBrush(72, 38, 20));
    playB.BorderThickness({1, 1, 1, 1});
    playB.Click([](IInspectable const&, RoutedEventArgs const&) {
        if (!g_unloading) SendMediaCommand(L"toggle");
    });

    ui.fNextBtn = MakeIconButton(L"\uE893", 16, 36, 245, []() { SendMediaCommand(L"next"); });
    ui.fNextIcon = ui.fNextBtn.Content().try_as<FontIcon>();
    ui.fNextBtn.VerticalAlignment(VerticalAlignment::Center);
    ui.fNextBtn.Margin({12, 0, 12, 0});

    ui.repWrap = Grid();
    ui.repWrap.Width(36);
    ui.repWrap.Height(48);
    ui.repWrap.VerticalAlignment(VerticalAlignment::Center);
    ui.repWrap.Background(BrushARGB(0, 0, 0, 0));
    ui.fRepeatIcon = FontIcon();
    ui.fRepeatIcon.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    ui.fRepeatIcon.Glyph(L"\uE8EE");
    ui.fRepeatIcon.FontSize(13.5);
    ui.fRepeatIcon.Foreground(BrushARGB(240, 255, 255, 255));
    ui.fRepeatBtn = Button();
    ui.fRepeatBtn.Content(ui.fRepeatIcon);
    ui.fRepeatBtn.Width(32);
    ui.fRepeatBtn.Height(32);
    ui.fRepeatBtn.Padding({0, 0, 0, 0});
    ui.fRepeatBtn.HorizontalAlignment(HorizontalAlignment::Center);
    ui.fRepeatBtn.VerticalAlignment(VerticalAlignment::Center);
    ui.fRepeatBtn.Background(BrushARGB(0, 0, 0, 0));
    ui.fRepeatBtn.BorderThickness({0, 0, 0, 0});
    ui.fRepeatBtn.CornerRadius({16, 16, 16, 16});
    ui.fRepeatBtn.Opacity(0.45);
    ui.fRepeatBtn.Click([](IInspectable const&, RoutedEventArgs const&) {
        if (!g_unloading) SendMediaCommand(L"repeat");
    });
    ui.fRepeatDot = XamlEllipse();
    ui.fRepeatDot.Width(4);
    ui.fRepeatDot.Height(4);
    ui.fRepeatDot.Fill(BrushARGB(255, 255, 255, 255));
    ui.fRepeatDot.HorizontalAlignment(HorizontalAlignment::Center);
    ui.fRepeatDot.VerticalAlignment(VerticalAlignment::Bottom);
    ui.fRepeatDot.Margin({0, 0, 0, 2});
    ui.fRepeatDot.Visibility(Visibility::Collapsed);
    ui.repWrap.Children().Append(ui.fRepeatBtn);
    ui.repWrap.Children().Append(ui.fRepeatDot);

    ctrl.Children().Append(ui.shufWrap);
    ctrl.Children().Append(ui.fPrevBtn);
    ctrl.Children().Append(playB);
    ctrl.Children().Append(ui.fNextBtn);
    ctrl.Children().Append(ui.repWrap);
    Grid::SetRow(ctrl, 3);
    ui.pageNow.Children().Append(ctrl);

    ui.fMiniLyric = TextBlock();
    ui.fMiniLyric.FontFamily(FontFamily(L"Segoe UI Variable Text"));
    ui.fMiniLyric.FontSize(12);
    ui.fMiniLyric.MinHeight(34);
    ui.fMiniLyric.Margin({4, 6, 4, 0});
    ui.fMiniLyric.Foreground(BrushARGB(205, 255, 255, 255));
    ui.fMiniLyric.HorizontalAlignment(HorizontalAlignment::Center);
    ui.fMiniLyric.VerticalAlignment(VerticalAlignment::Center);
    ui.fMiniLyric.TextAlignment(TextAlignment::Center);
    ui.fMiniLyric.TextWrapping(TextWrapping::Wrap);
    ui.fMiniLyric.MaxLines(2);
    Grid::SetRow(ui.fMiniLyric, 4);
    ui.pageNow.Children().Append(ui.fMiniLyric);
    host.Children().Append(ui.pageNow);

    // Tab 1: Synced lyrics (click any line to seek)
    ui.pageLyr = Grid();
    ui.lyrPanel = StackPanel();
    ui.lyrPanel.Margin({4, 24, 4, 80});
    ui.lyrScroll = ScrollViewer();
    ui.lyrScroll.VerticalScrollBarVisibility(ScrollBarVisibility::Hidden);
    ui.lyrScroll.Content(ui.lyrPanel);
    ui.lyrStatusBlock = TextBlock();
    ui.lyrStatusBlock.Text(L"Open popup to load lyrics");
    ui.lyrStatusBlock.FontSize(12);
    ui.lyrStatusBlock.Foreground(BrushARGB(170, 255, 255, 255));
    ui.lyrStatusBlock.HorizontalAlignment(HorizontalAlignment::Center);
    ui.lyrStatusBlock.VerticalAlignment(VerticalAlignment::Center);
    ui.lyrStatusBlock.TextWrapping(TextWrapping::Wrap);
    ui.lyrStatusBlock.TextAlignment(TextAlignment::Center);
    ui.pageLyr.Children().Append(ui.lyrScroll);
    ui.pageLyr.Children().Append(ui.lyrStatusBlock);
    host.Children().Append(ui.pageLyr);

    // Tab 2: Active media apps
    ui.pageApps = Grid();
    ui.appsPanel = StackPanel();
    ScrollViewer appScroll;
    appScroll.VerticalScrollBarVisibility(ScrollBarVisibility::Hidden);
    appScroll.Content(ui.appsPanel);
    ui.pageApps.Children().Append(appScroll);
    host.Children().Append(ui.pageApps);

    Grid cardHost;
    ui.ambientLayer = Border();
    ui.ambientLayer.CornerRadius({23, 23, 23, 23});
    ui.ambientLayer.Opacity(0.0);
    ui.ambientLayer.IsHitTestVisible(false);

    Border ambientVignette;
    ambientVignette.CornerRadius({23, 23, 23, 23});
    ambientVignette.IsHitTestVisible(false);
    LinearGradientBrush vigBrush;
    vigBrush.StartPoint({0.5f, 0.0f});
    vigBrush.EndPoint({0.5f, 1.0f});
    auto addVigStop = [&](uint8_t a, double off) {
        GradientStop gs;
        gs.Color(Color{a, 16, 18, 24});
        gs.Offset(off);
        vigBrush.GradientStops().Append(gs);
    };
    addVigStop(105, 0.0);
    addVigStop(18, 0.24);
    addVigStop(220, 0.56);
    addVigStop(245, 1.0);
    ambientVignette.Background(vigBrush);

    cardHost.Children().Append(ui.ambientLayer);
    cardHost.Children().Append(ambientVignette);
    cardHost.Children().Append(root);
    ui.card.Child(cardHost);
    ui.flyout.Content(ui.card);
    SelectTab(hw, 0);
}

static void RemoveFromTaskbar(HWND hTaskbarWnd);

static void RefreshUiOnThread(HWND hw) {
    if (g_unloading) return;
    if (!hw || !IsWindow(hw)) {
        RemoveFromTaskbar(hw);
        return;
    }
    UiState* uip = FindUiOnThread(hw);
    if (!uip || !uip->pill) return;
    auto& ui = *uip;
    ApplyThumbnailOnUiThread(ui);

    MediaState m;
    std::vector<LyricLine> lyr;
    std::wstring lyrStatus;
    std::wstring lyrKey;
    ModConfig cfg;
    {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        cfg = g_cfg;
        if (ui.flyoutOpen) {
            m = g_media;
            lyr = g_lyrics;
            lyrStatus = g_lyricStatus;
            lyrKey = g_loadedLyricKey;
        } else {
            // Skip copying session list and lyrics vectors while the card is closed.
            m.hasSession = g_media.hasSession;
            m.isPlaying = g_media.isPlaying;
            m.canPrev = g_media.canPrev;
            m.canNext = g_media.canNext;
            m.canSeek = g_media.canSeek;
            m.appName = g_media.appName;
            m.title = g_media.title;
            m.artist = g_media.artist;
            m.durSec = g_media.durSec;
            m.posSec = g_media.posSec;
            m.capturedAt = g_media.capturedAt;
        }
    }

    // Run progress timer only while playing or while the popup card is open:
    // 100ms for smooth lyric highlight & seek slider when open, 500ms when closed.
    bool needTick = ui.flyoutOpen || (m.hasSession && m.isPlaying);
    if (ui.progressTimer) {
        TimeSpan want{std::chrono::milliseconds(ui.flyoutOpen ? 100 : 500)};
        if (ui.progressTimer.Interval() != want) ui.progressTimer.Interval(want);
        if (needTick && !ui.progressTimer.IsEnabled()) ui.progressTimer.Start();
        else if (!needTick && ui.progressTimer.IsEnabled()) ui.progressTimer.Stop();
    }

    if (cfg.hideWhenIdle && !m.hasSession) {
        ui.pill.Visibility(Visibility::Collapsed);
        return;
    }
    ui.pill.Visibility(Visibility::Visible);

    double elapsed = m.posSec;
    if (m.hasSession && m.isPlaying && m.capturedAt.time_since_epoch().count() > 0) {
        elapsed += std::chrono::duration<double>(std::chrono::steady_clock::now() - m.capturedAt).count();
    }
    if (elapsed < 0) elapsed = 0;
    if (m.durSec > 0 && elapsed > m.durSec) elapsed = m.durSec;

    std::wstring displayArtist = CleanDisplayArtist(m.artist);
    ui.pillTitle.Text(m.hasSession ? (m.title.empty() ? m.appName : m.title) : L"Nothing playing");
    ui.pillArtist.Text(m.hasSession ? (displayArtist.empty() ? m.appName : displayArtist) : L"Ready for media");
    ui.pillPlayIcon.Glyph(m.isPlaying ? L"\uE769" : L"\uE768");

    auto applySkipButton = [](Button const& btn, FontIcon const& icon, bool hasSession,
                              bool canSkip, bool canSeek, const wchar_t* skipGlyph,
                              const wchar_t* fallbackGlyph) {
        if (!btn) return;
        bool active = hasSession && (canSkip || canSeek);
        bool usingFallback = hasSession && !canSkip && canSeek;
        btn.IsEnabled(active);
        btn.Opacity(canSkip && hasSession ? 1.0 : (usingFallback ? 0.88 : 0.28));
        if (icon) icon.Glyph(usingFallback ? fallbackGlyph : skipGlyph);
    };
    applySkipButton(ui.pillPrevBtn, ui.pillPrevIcon, m.hasSession, m.canPrev, m.canSeek,
                    L"\uE892", L"\uEB9E");
    applySkipButton(ui.pillNextBtn, ui.pillNextIcon, m.hasSession, m.canNext, m.canSeek,
                    L"\uE893", L"\uEB9D");

    if (!m.hasSession) {
        ui.artEllipse.Fill(nullptr);
        ui.artEllipse.Visibility(Visibility::Collapsed);
        ui.artFallback.Visibility(Visibility::Visible);
        ui.fArtBorder.Background(BrushARGB(34, 255, 255, 255));
        ui.fArtFallback.Visibility(Visibility::Visible);
        if (ui.ambientLayer) {
            ui.ambientLayer.Background(nullptr);
            ui.ambientLayer.Opacity(0.0);
        }
        ui.uiThumbKey.clear();
    }

    if (m.hasSession && m.durSec > 0 && ui.pillState != PillVisualState::Orb) {
        ui.pillProgTrack.Visibility(Visibility::Visible);
        if (ui.progScale) ui.progScale.ScaleX(std::clamp(elapsed / m.durSec, 0.0, 1.0));
    } else {
        ui.pillProgTrack.Visibility(Visibility::Collapsed);
        if (ui.progScale) ui.progScale.ScaleX(0.0);
    }

    // Apple-style 32x32 mini orb when idle (immediate) or paused (after grace delay).
    if (!cfg.shrinkWhenNotPlaying || (m.hasSession && m.isPlaying)) {
        ui.orbExpired = false;
        if (ui.orbShrinkTimer && ui.orbShrinkTimer.IsEnabled()) ui.orbShrinkTimer.Stop();
        if (!ui.hovered && !ui.flyoutOpen && ui.pillState == PillVisualState::Orb) {
            TransitionPillState(hw, PillVisualState::Compact);
        }
    } else if (!m.hasSession) {
        ui.orbExpired = true;
        if (ui.orbShrinkTimer && ui.orbShrinkTimer.IsEnabled()) ui.orbShrinkTimer.Stop();
        if (!ui.hovered && !ui.flyoutOpen && ui.pillState != PillVisualState::Orb) {
            TransitionPillState(hw, PillVisualState::Orb);
        }
    } else if (!ui.hovered && !ui.flyoutOpen) {
        if (ui.orbExpired) {
            if (ui.pillState != PillVisualState::Orb) TransitionPillState(hw, PillVisualState::Orb);
        } else if (ui.orbShrinkTimer && !ui.orbShrinkTimer.IsEnabled()) {
            ui.orbShrinkTimer.Start();
        }
    } else if (ui.orbShrinkTimer && ui.orbShrinkTimer.IsEnabled()) {
        ui.orbShrinkTimer.Stop();
    }

    if (!ui.flyoutOpen) return;

    ui.fApp.Text(m.hasSession ? m.appName : L"MEDIA");
    ui.fTitle.Text(m.hasSession ? (m.title.empty() ? m.appName : m.title) : L"Nothing playing");
    ui.fArtist.Text(m.hasSession ? (displayArtist.empty() ? m.appName : displayArtist)
                                 : L"Spotify, Apple Music, or browser");
    ui.fPlayIcon.Glyph(m.isPlaying ? L"\uE769" : L"\uE768");
    applySkipButton(ui.fPrevBtn, ui.fPrevIcon, m.hasSession, m.canPrev, m.canSeek,
                    L"\uE892", L"\uEB9E");
    applySkipButton(ui.fNextBtn, ui.fNextIcon, m.hasSession, m.canNext, m.canSeek,
                    L"\uE893", L"\uEB9D");
    bool shufOk = m.hasSession && m.canShuffle;
    ui.fShuffleBtn.IsEnabled(shufOk);
    ui.fShuffleBtn.Opacity(shufOk ? (m.isShuffling ? 1.0 : 0.45) : 0.22);
    ui.fShuffleDot.Visibility((shufOk && m.isShuffling) ? Visibility::Visible : Visibility::Collapsed);
    bool repOk = m.hasSession && m.canRepeat;
    ui.fRepeatBtn.IsEnabled(repOk);
    ui.fRepeatBtn.Opacity(repOk ? (m.repeatMode > 0 ? 1.0 : 0.45) : 0.22);
    ui.fRepeatDot.Visibility((repOk && m.repeatMode > 0) ? Visibility::Visible : Visibility::Collapsed);
    ui.fRepeatIcon.Glyph(m.repeatMode == 1 ? L"\uE8ED" : L"\uE8EE");
    bool seekOk = m.hasSession && m.canSeek;
    ui.fSeek.IsEnabled(seekOk);
    ui.fSeek.Opacity(seekOk ? 1.0 : 0.40);
    std::wstring tipKey = (m.hasSession ? m.appName : L"none") + L"|" +
                          std::to_wstring((int)m.canPrev) + std::to_wstring((int)m.canNext) +
                          std::to_wstring((int)m.canSeek) + std::to_wstring((int)m.canShuffle) +
                          std::to_wstring((int)m.canRepeat) + std::to_wstring((int)m.isShuffling) +
                          std::to_wstring(m.repeatMode);
    if (tipKey != ui.lastTipKey) {
        ui.lastTipKey = tipKey;
        auto setTip = [](DependencyObject const& el, std::wstring const& text) {
            if (!el) return;
            try {
                if (text.empty()) ToolTipService::SetToolTip(el, nullptr);
                else ToolTipService::SetToolTip(el, winrt::box_value(text));
            } catch (...) {}
        };
        std::wstring prevTip = !m.hasSession ? L"No active media"
                               : (m.canPrev ? L"Previous"
                                  : (m.canSeek ? L"Back 10s"
                                     : (L"Not supported by " + m.appName)));
        std::wstring nextTip = !m.hasSession ? L"No active media"
                               : (m.canNext ? L"Next"
                                  : (m.canSeek ? L"Forward 10s"
                                     : (L"Not supported by " + m.appName)));
        std::wstring shufTip = !m.hasSession ? L"No active media"
                               : (m.canShuffle ? (m.isShuffling ? L"Shuffle: On" : L"Shuffle: Off")
                                  : (L"Shuffle not supported by " + m.appName + L" via Windows"));
        std::wstring repTip = !m.hasSession ? L"No active media"
                              : (m.canRepeat ? (m.repeatMode == 1 ? L"Repeat: One"
                                                : (m.repeatMode == 2 ? L"Repeat: All" : L"Repeat: Off"))
                                 : (L"Repeat not supported by " + m.appName + L" via Windows"));
        std::wstring seekTip = !m.hasSession ? L""
                               : (m.canSeek ? L""
                                  : (L"Seeking not supported by " + m.appName + L" via Windows"));
        setTip(ui.pillPrevBtn, prevTip);
        setTip(ui.pillNextBtn, nextTip);
        setTip(ui.fPrevBtn, prevTip);
        setTip(ui.fNextBtn, nextTip);
        setTip(ui.shufWrap, shufTip);
        setTip(ui.repWrap, repTip);
        setTip(ui.seekWrap, seekTip);
    }
    if (!ui.seeking) {
        ui.fElapsed.Text(FmtTime(elapsed));
        ui.fDuration.Text(m.durSec > 0 ? FmtTime(m.durSec) : L"--:--");
        ui.updatingSeekUi = true;
        try {
            ui.fSeek.Maximum(m.durSec > 0 ? m.durSec : 100.0);
            ui.fSeek.Value(m.durSec > 0 ? elapsed : 0.0);
        } catch (...) {}
        ui.updatingSeekUi = false;
    }

    if (ui.uiLyricKey != lyrKey || ui.lyrBlocks.size() != lyr.size()) {
        ui.uiLyricKey = lyrKey;
        ui.lyrPanel.Children().Clear();
        ui.lyrBlocks.clear();
        ui.lyrTransforms.clear();
        ui.lastLyrHighlight = -1;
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
                tb.Tapped([hw, ts](IInspectable const&, TappedRoutedEventArgs const&) {
                    if (g_unloading) return;
                    double target = std::max(0.0, ts - (GetConfig().lyricOffsetMs / 1000.0));
                    SendMediaCommand(L"seek", target);
                    RefreshUiOnThread(hw);
                });
            }
            ui.lyrBlocks.push_back(tb);
            ui.lyrTransforms.push_back(ct);
            ui.lyrPanel.Children().Append(tb);
        }
    }
    ui.lyrStatusBlock.Visibility(lyr.empty() ? Visibility::Visible : Visibility::Collapsed);
    ui.lyrStatusBlock.Text(lyrStatus);

    int activeIdx = -1;
    std::wstring curLyric;
    double displayTime = (ui.seeking && ui.fSeek) ? ui.fSeek.Value() : elapsed;
    double lyrTime = displayTime + (cfg.lyricOffsetMs / 1000.0);
    if (!lyr.empty() && lyr[0].timeSec >= 0) {
        for (int i = 0; i < (int)lyr.size(); ++i) {
            if (lyr[i].timeSec <= lyrTime + 0.15) activeIdx = i;
            else break;
        }
        if (activeIdx >= 0) curLyric = lyr[activeIdx].text;
    }

    if (curLyric != ui.lastMiniLyric) {
        ui.lastMiniLyric = curLyric;
        ui.fMiniLyric.Text(curLyric);
        try {
            if (!curLyric.empty()) {
                ui.fMiniLyric.Opacity(0.0);
                Storyboard msb;
                DoubleAnimation ma;
                ma.From(0.0);
                ma.To(1.0);
                ma.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(140)));
                CubicEase me;
                me.EasingMode(EasingMode::EaseOut);
                ma.EasingFunction(me);
                Storyboard::SetTarget(ma, ui.fMiniLyric);
                Storyboard::SetTargetProperty(ma, L"Opacity");
                msb.Children().Append(ma);
                msb.Begin();
            }
        } catch (...) {
            ui.fMiniLyric.Opacity(1.0);
        }
    }

    if (activeIdx >= 0 && activeIdx != ui.lastLyrHighlight && activeIdx < (int)ui.lyrBlocks.size()) {
        auto animLyric = [&](int idx, bool active) {
            if (idx < 0 || idx >= (int)ui.lyrBlocks.size() || idx >= (int)ui.lyrTransforms.size()) return;
            try {
                Storyboard lsb;
                auto dur = DurationHelper::FromTimeSpan(std::chrono::milliseconds(active ? 180 : 160));
                CubicEase ease;
                ease.EasingMode(EasingMode::EaseOut);
                DoubleAnimation op;
                op.To(active ? 1.0 : 0.56);
                op.Duration(dur);
                op.EasingFunction(ease);
                DoubleAnimation sx;
                sx.To(active ? 1.035 : 1.0);
                sx.Duration(dur);
                sx.EasingFunction(ease);
                DoubleAnimation sy;
                sy.To(active ? 1.035 : 1.0);
                sy.Duration(dur);
                sy.EasingFunction(ease);
                Storyboard::SetTarget(op, ui.lyrBlocks[idx]);
                Storyboard::SetTargetProperty(op, L"Opacity");
                Storyboard::SetTarget(sx, ui.lyrTransforms[idx]);
                Storyboard::SetTargetProperty(sx, L"ScaleX");
                Storyboard::SetTarget(sy, ui.lyrTransforms[idx]);
                Storyboard::SetTargetProperty(sy, L"ScaleY");
                lsb.Children().Append(op);
                lsb.Children().Append(sx);
                lsb.Children().Append(sy);
                lsb.Begin();
            } catch (...) {
                ui.lyrBlocks[idx].Opacity(active ? 1.0 : 0.56);
            }
        };
        animLyric(ui.lastLyrHighlight, false);
        animLyric(activeIdx, true);
        ui.lastLyrHighlight = activeIdx;
        ui.lyrNeedsScroll = true;
    }
    if (ui.lyrNeedsScroll && ui.activeTab == 1 && ui.lyrScroll &&
        ui.lastLyrHighlight >= 0 && ui.lastLyrHighlight < (int)ui.lyrBlocks.size()) {
        try {
            double vpH = ui.lyrScroll.ViewportHeight();
            if (vpH > 0.0) {
                auto pt = ui.lyrBlocks[ui.lastLyrHighlight]
                              .TransformToVisual(ui.lyrPanel)
                              .TransformPoint({0, 0});
                double targetY = std::max(0.0, (double)pt.Y - (vpH * 0.36));
                ui.lyrScroll.ChangeView(nullptr, targetY, nullptr, false);
                ui.lyrNeedsScroll = false;
            }
        } catch (...) {}
    }

    std::wstring appsSig;
    for (auto const& s : m.sessions) {
        appsSig += s.id + L"|" + s.title + L"|" + (s.isPlaying ? L"1" : L"0") +
                   (s.isSelected ? L"1;" : L"0;");
    }
    if (appsSig != ui.lastAppsSig) {
        ui.lastAppsSig = appsSig;
        ui.appsPanel.Children().Clear();
        if (m.sessions.empty()) {
            TextBlock empty;
            empty.Text(L"No active media sessions");
            empty.Foreground(BrushARGB(140, 255, 255, 255));
            empty.FontSize(12);
            ui.appsPanel.Children().Append(empty);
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

                std::wstring dispArt = CleanDisplayArtist(s.artist);
                TextBlock t2;
                t2.Text(s.appName + (dispArt.empty() ? L"" : (L" · " + dispArt)) +
                        (s.isPlaying ? L"  • Playing" : L""));
                t2.Foreground(BrushARGB(160, 255, 255, 255));
                t2.FontSize(10.5);
                t2.TextTrimming(TextTrimming::CharacterEllipsis);

                sp.Children().Append(t1);
                sp.Children().Append(t2);
                item.Content(sp);
                std::wstring sid = s.id;
                item.Click([sid](IInspectable const&, RoutedEventArgs const&) {
                    if (!g_unloading) SendMediaCommand(L"switch", 0, sid);
                });
                ui.appsPanel.Children().Append(item);
            }
        }
    }
}

static void RemoveFromTaskbar(HWND hTaskbarWnd);

static bool InjectIntoTaskbar(HWND hTaskbarWnd) {
    try {
        if (!hTaskbarWnd || g_unloading) return false;
        auto xamlRoot = GetTaskbarXamlRoot(hTaskbarWnd);
        if (!xamlRoot) {
            Wh_Log(L"GetTaskbarXamlRoot returned null (hwnd=%p)", hTaskbarWnd);
            return false;
        }
        auto rootFe = xamlRoot.Content().try_as<FrameworkElement>();
        auto grid = FindTaskbarRootGrid(rootFe);
        if (!grid) {
            Wh_Log(L"FindTaskbarRootGrid returned null (hwnd=%p)", hTaskbarWnd);
            return false;
        }
        const ModConfig cfg = GetConfig();
        Wh_Log(L"Found RootGrid (hwnd=%p), injecting pill (width=%d)", hTaskbarWnd, cfg.pillWidth);

        if (UiState* existing = FindUiOnThread(hTaskbarWnd)) {
            if (existing->pill && existing->rootGrid == grid) return true;
            RemoveFromTaskbar(hTaskbarWnd);
        }

        UiState* uip = nullptr;
        {
            std::lock_guard<std::mutex> lk(g_uiMapMutex);
            if (!g_uis) g_uis.emplace();
            auto res = g_uis->emplace(hTaskbarWnd, UiState{});
            uip = &res.first->second;
            uip->hwnd = hTaskbarWnd;
        }
        auto& ui = *uip;
        ui.rootGrid = grid;
        BuildFlyout(ui);

        bool initHasSession = false;
        bool initIsPlaying = false;
        {
            std::lock_guard<std::mutex> lk(g_stateMutex);
            initHasSession = g_media.hasSession;
            initIsPlaying = g_media.isPlaying;
        }
        bool startAsOrb = cfg.shrinkWhenNotPlaying && (!initHasSession || !initIsPlaying);
        ui.pillState = startAsOrb ? PillVisualState::Orb : PillVisualState::Compact;
        ui.orbExpired = startAsOrb;

        // Single-layer native Windows 11 glass capsule matching the built-in Search pill (32px, r=16)
        ui.pillBgBrush = BrushARGB(34, 255, 255, 255);
        ui.pill = Border();
        ui.pill.Name(L"VisionGlassPlayerPill");
        ui.pill.Width(startAsOrb ? kOrbSize : (double)cfg.collapsedWidth);
        ui.pill.Height(32);
        ui.pill.CornerRadius({16, 16, 16, 16});
        ui.pill.Background(ui.pillBgBrush);
        ui.pill.BorderBrush(MakeGlassRimBrush(62, 36, 22));
        ui.pill.BorderThickness({1, 1, 1, 1});
        ui.pill.VerticalAlignment(VerticalAlignment::Center);
        ui.pill.Padding(startAsOrb ? Thickness{4, 0, 4, 0} : Thickness{4, 0, 6, 0});
        try {
            ui.flyout.OverlayInputPassThroughElement(ui.pill);
        } catch (...) {}
        ApplyPillPlacement(ui, cfg);

        ui.collapseTimer = DispatcherTimer();
        ui.collapseTimer.Interval(std::chrono::milliseconds(260));
        ui.collapseTimer.Tick([hTaskbarWnd](IInspectable const&, IInspectable const&) {
            UiState* uip = FindUiOnThread(hTaskbarWnd);
            if (!uip || g_unloading) return;
            uip->collapseTimer.Stop();
            if (!uip->flyoutOpen && uip->hovered) {
                TransitionPillState(hTaskbarWnd, GetRestingPillState(hTaskbarWnd));
                RefreshUiOnThread(hTaskbarWnd);
            }
        });
        ui.hideIconsTimer = DispatcherTimer();
        ui.hideIconsTimer.Interval(std::chrono::milliseconds(120));
        ui.hideIconsTimer.Tick([hTaskbarWnd](IInspectable const&, IInspectable const&) {
            UiState* uip = FindUiOnThread(hTaskbarWnd);
            if (!uip || g_unloading) return;
            uip->hideIconsTimer.Stop();
            if (!uip->hovered && !uip->flyoutOpen) {
                if (uip->leftControls) uip->leftControls.Visibility(Visibility::Collapsed);
                if (uip->rightControls) uip->rightControls.Visibility(Visibility::Collapsed);
                if (uip->moreBtn) uip->moreBtn.Visibility(Visibility::Collapsed);
                if (uip->pillState == PillVisualState::Orb) {
                    if (uip->pillTextPanel) uip->pillTextPanel.Visibility(Visibility::Collapsed);
                    if (uip->artHost) uip->artHost.Margin({0, 0, 0, 0});
                    if (uip->pill) uip->pill.Padding({4, 0, 4, 0});
                }
            }
        });
        ui.orbShrinkTimer = DispatcherTimer();
        ui.orbShrinkTimer.Interval(std::chrono::milliseconds(kOrbPauseDelayMs));
        ui.orbShrinkTimer.Tick([hTaskbarWnd](IInspectable const&, IInspectable const&) {
            UiState* uip = FindUiOnThread(hTaskbarWnd);
            if (!uip || g_unloading) return;
            uip->orbShrinkTimer.Stop();
            if (uip->hovered || uip->flyoutOpen) return;
            ModConfig c;
            bool playing = false;
            {
                std::lock_guard<std::mutex> lk(g_stateMutex);
                c = g_cfg;
                playing = g_media.hasSession && g_media.isPlaying;
            }
            if (c.shrinkWhenNotPlaying && !playing) {
                uip->orbExpired = true;
                TransitionPillState(hTaskbarWnd, PillVisualState::Orb);
            }
        });
        ui.progressTimer = DispatcherTimer();
        ui.progressTimer.Interval(std::chrono::milliseconds(500));
        ui.progressTimer.Tick([hTaskbarWnd](IInspectable const&, IInspectable const&) {
            try {
                if (!g_unloading && FindUiOnThread(hTaskbarWnd)) RefreshUiOnThread(hTaskbarWnd);
            } catch (...) {}
        });

        ui.pill.PointerEntered([hTaskbarWnd](IInspectable const&, PointerRoutedEventArgs const&) {
            UiState* uip = FindUiOnThread(hTaskbarWnd);
            if (!uip || g_unloading) return;
            if (uip->collapseTimer) uip->collapseTimer.Stop();
            if (uip->hideIconsTimer) uip->hideIconsTimer.Stop();
            if (uip->orbShrinkTimer) uip->orbShrinkTimer.Stop();
            if (!uip->hovered) TransitionPillState(hTaskbarWnd, PillVisualState::Expanded);
        });
        ui.pill.PointerExited([hTaskbarWnd](IInspectable const&, PointerRoutedEventArgs const&) {
            UiState* uip = FindUiOnThread(hTaskbarWnd);
            if (!uip || g_unloading) return;
            if (!uip->flyoutOpen && uip->collapseTimer) uip->collapseTimer.Start();
        });

        Grid row;
        ColumnDefinition c0;
        c0.Width(GridLengthHelper::Auto());
        ColumnDefinition c1;
        c1.Width({1, GridUnitType::Star});
        ColumnDefinition c2;
        c2.Width(GridLengthHelper::Auto());
        ColumnDefinition c3;
        c3.Width(GridLengthHelper::Auto());
        row.ColumnDefinitions().Append(c0);
        row.ColumnDefinitions().Append(c1);
        row.ColumnDefinitions().Append(c2);
        row.ColumnDefinitions().Append(c3);

        ui.leftControls = StackPanel();
        ui.leftControls.Orientation(Orientation::Horizontal);
        ui.leftControls.VerticalAlignment(VerticalAlignment::Center);
        ui.leftControls.Margin({2, 0, 5, 0});
        ui.leftControls.Opacity(0.0);
        ui.leftTrans = CompositeTransform();
        ui.leftTrans.TranslateX(-8.0);
        ui.leftControls.RenderTransform(ui.leftTrans);
        ui.leftControls.Visibility(Visibility::Collapsed);
        ui.pillPrevBtn = MakeIconButton(L"\uE892", 11, 22, 220, []() { SendMediaCommand(L"prev"); });
        ui.pillPrevIcon = ui.pillPrevBtn.Content().try_as<FontIcon>();
        ui.leftControls.Children().Append(ui.pillPrevBtn);
        ui.pillPlayIcon = FontIcon();
        ui.pillPlayIcon.FontFamily(FontFamily(L"Segoe Fluent Icons"));
        ui.pillPlayIcon.Glyph(L"\uE768");
        ui.pillPlayIcon.FontSize(12);
        ui.pillPlayIcon.Foreground(BrushARGB(240, 255, 255, 255));
        Button playBtn;
        playBtn.Content(ui.pillPlayIcon);
        playBtn.Width(24);
        playBtn.Height(24);
        playBtn.Padding({0, 0, 0, 0});
        playBtn.Background(BrushARGB(0, 0, 0, 0));
        playBtn.BorderThickness({0, 0, 0, 0});
        playBtn.CornerRadius({12, 12, 12, 12});
        playBtn.Click([](IInspectable const&, RoutedEventArgs const&) {
            if (!g_unloading) SendMediaCommand(L"toggle");
        });
        ui.leftControls.Children().Append(playBtn);
        ui.pillNextBtn = MakeIconButton(L"\uE893", 11, 22, 220, []() { SendMediaCommand(L"next"); });
        ui.pillNextIcon = ui.pillNextBtn.Content().try_as<FontIcon>();
        ui.leftControls.Children().Append(ui.pillNextBtn);
        Grid::SetColumn(ui.leftControls, 0);
        row.Children().Append(ui.leftControls);

        Grid midGrid;
        midGrid.Background(BrushARGB(0, 0, 0, 0));
        midGrid.VerticalAlignment(VerticalAlignment::Stretch);
        midGrid.Tapped([hTaskbarWnd](IInspectable const&, TappedRoutedEventArgs const&) {
            if (!g_unloading) OpenPopup(hTaskbarWnd, 0);
        });
        ColumnDefinition mc0;
        mc0.Width(GridLengthHelper::Auto());
        ColumnDefinition mc1;
        mc1.Width({1, GridUnitType::Star});
        midGrid.ColumnDefinitions().Append(mc0);
        midGrid.ColumnDefinitions().Append(mc1);

        ui.artHost = Grid();
        ui.artHost.Width(22);
        ui.artHost.Height(22);
        ui.artHost.Margin(startAsOrb ? Thickness{0, 0, 0, 0} : Thickness{0, 0, 8, 0});
        ui.artHost.HorizontalAlignment(HorizontalAlignment::Center);
        ui.artHost.VerticalAlignment(VerticalAlignment::Center);
        ui.artHost.Opacity(startAsOrb ? 0.78 : 1.0);
        ui.artEllipse = XamlEllipse();
        ui.artEllipse.Width(22);
        ui.artEllipse.Height(22);
        ui.artEllipse.Visibility(Visibility::Collapsed);
        ui.artFallback = FontIcon();
        ui.artFallback.FontFamily(FontFamily(L"Segoe Fluent Icons"));
        ui.artFallback.Glyph(L"\uE8D6");
        ui.artFallback.FontSize(11);
        ui.artFallback.Foreground(BrushARGB(215, 255, 255, 255));
        ui.artHost.Children().Append(ui.artEllipse);
        ui.artHost.Children().Append(ui.artFallback);
        Grid::SetColumn(ui.artHost, 0);
        midGrid.Children().Append(ui.artHost);

        ui.pillTextPanel = StackPanel();
        ui.pillTextPanel.VerticalAlignment(VerticalAlignment::Center);
        ui.pillTextPanel.Margin({0, 0, 6, 2});
        ui.pillTextPanel.Opacity(startAsOrb ? 0.0 : 1.0);
        ui.pillTextPanel.Visibility(startAsOrb ? Visibility::Collapsed : Visibility::Visible);
        ui.pillTitle = TextBlock();
        ui.pillTitle.Text(L"Nothing playing");
        ui.pillTitle.FontFamily(FontFamily(L"Segoe UI Variable Text"));
        ui.pillTitle.FontSize(11.5);
        ui.pillTitle.FontWeight(FontWeights::SemiBold());
        ui.pillTitle.Foreground(BrushARGB(245, 255, 255, 255));
        ui.pillTitle.LineHeight(12.5);
        ui.pillTitle.LineStackingStrategy(LineStackingStrategy::BlockLineHeight);
        ui.pillTitle.TextTrimming(TextTrimming::CharacterEllipsis);
        ui.pillArtist = TextBlock();
        ui.pillArtist.Text(L"Ready for media");
        ui.pillArtist.FontFamily(FontFamily(L"Segoe UI Variable Text"));
        ui.pillArtist.FontSize(9.5);
        ui.pillArtist.Foreground(BrushARGB(172, 255, 255, 255));
        ui.pillArtist.LineHeight(10.5);
        ui.pillArtist.LineStackingStrategy(LineStackingStrategy::BlockLineHeight);
        ui.pillArtist.TextTrimming(TextTrimming::CharacterEllipsis);
        ui.pillTextPanel.Children().Append(ui.pillTitle);
        ui.pillTextPanel.Children().Append(ui.pillArtist);
        Grid::SetColumn(ui.pillTextPanel, 1);
        midGrid.Children().Append(ui.pillTextPanel);

        ui.pillProgTrack = Border();
        ui.pillProgTrack.Height(1.5);
        ui.pillProgTrack.CornerRadius({0.75, 0.75, 0.75, 0.75});
        ui.pillProgTrack.Background(BrushARGB(40, 255, 255, 255));
        ui.pillProgTrack.VerticalAlignment(VerticalAlignment::Bottom);
        ui.pillProgTrack.Margin({30, 0, 12, 1.5});
        ui.pillProgTrack.Visibility(Visibility::Collapsed);
        ui.pillProgFill = Border();
        ui.pillProgFill.Height(1.5);
        ui.pillProgFill.CornerRadius({0.75, 0.75, 0.75, 0.75});
        ui.pillProgFill.HorizontalAlignment(HorizontalAlignment::Stretch);
        ui.pillProgFill.Background(BrushARGB(210, 255, 255, 255));
        ui.progScale = CompositeTransform();
        ui.progScale.ScaleX(0.0);
        ui.pillProgFill.RenderTransformOrigin({0.0, 0.5});
        ui.pillProgFill.RenderTransform(ui.progScale);
        ui.pillProgTrack.Child(ui.pillProgFill);
        Grid::SetColumnSpan(ui.pillProgTrack, 2);
        midGrid.Children().Append(ui.pillProgTrack);

        Grid::SetColumn(midGrid, 1);
        row.Children().Append(midGrid);

        ui.moreBtn = MakeIconButton(L"\uE712", 10.5, 20, 200, [hTaskbarWnd]() {
            OpenPopup(hTaskbarWnd, 0);
        });
        ui.moreBtn.Opacity(0.0);
        ui.moreBtn.VerticalAlignment(VerticalAlignment::Center);
        ui.moreBtn.Visibility(Visibility::Collapsed);
        Grid::SetColumn(ui.moreBtn, 2);
        row.Children().Append(ui.moreBtn);

        ui.rightControls = StackPanel();
        ui.rightControls.Orientation(Orientation::Horizontal);
        ui.rightControls.VerticalAlignment(VerticalAlignment::Center);
        ui.rightControls.Margin({3, 0, 1, 0});
        ui.rightControls.Opacity(0.0);
        ui.rightTrans = CompositeTransform();
        ui.rightTrans.TranslateX(8.0);
        ui.rightControls.RenderTransform(ui.rightTrans);
        ui.rightControls.Visibility(Visibility::Collapsed);
        ui.rightControls.Children().Append(
            MakeIconButton(L"\uE8BD", 11, 22, 215, [hTaskbarWnd]() { OpenPopup(hTaskbarWnd, 1); }));
        ui.rightControls.Children().Append(
            MakeIconButton(L"\uE8FD", 11, 22, 215, [hTaskbarWnd]() { OpenPopup(hTaskbarWnd, 2); }));
        Grid::SetColumn(ui.rightControls, 3);
        row.Children().Append(ui.rightControls);

        ui.pill.Child(row);
        int colSpan = std::max(1, (int)grid.ColumnDefinitions().Size());
        Grid::SetColumn(ui.pill, 0);
        Grid::SetColumnSpan(ui.pill, colSpan);
        Canvas::SetZIndex(ui.pill, 10);
        grid.Children().Append(ui.pill);
        ui.rootGridSizeChangedToken = grid.SizeChanged(
            [hTaskbarWnd](IInspectable const&, SizeChangedEventArgs const&) {
                UiState* uip = FindUiOnThread(hTaskbarWnd);
                if (!uip || !uip->pill || g_unloading) return;
                ApplyPillPlacement(*uip, GetConfig());
            });
        ui.hasRootGridSizeToken = true;
        RefreshUiOnThread(hTaskbarWnd);
        Wh_Log(L"Pill injected cleanly (hwnd=%p)", hTaskbarWnd);
        return true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Inject hresult_error 0x%08X: %s", ex.code().value, ex.message().c_str());
        RemoveFromTaskbar(hTaskbarWnd);
        return false;
    } catch (...) {
        Wh_Log(L"Inject unknown exception");
        RemoveFromTaskbar(hTaskbarWnd);
        return false;
    }
}

static void RemoveFromTaskbar(HWND hTaskbarWnd) {
    std::optional<UiState> doomed;
    {
        std::lock_guard<std::mutex> lk(g_uiMapMutex);
        if (g_uis) {
            auto it = g_uis->find(hTaskbarWnd);
            if (it != g_uis->end()) {
                doomed.emplace(std::move(it->second));
                g_uis->erase(it);
            }
        }
    }
    if (doomed) {
        auto& ui = *doomed;
        if (ui.flyoutOpen) {
            ui.flyoutOpen = false;
            int prev = g_openCardCount.load();
            while (prev > 0 && !g_openCardCount.compare_exchange_weak(prev, prev - 1)) {}
        }
        try { if (ui.collapseTimer) ui.collapseTimer.Stop(); } catch (...) {}
        try { if (ui.hideIconsTimer) ui.hideIconsTimer.Stop(); } catch (...) {}
        try { if (ui.orbShrinkTimer) ui.orbShrinkTimer.Stop(); } catch (...) {}
        try { if (ui.progressTimer) ui.progressTimer.Stop(); } catch (...) {}
        try { if (ui.expandSb) ui.expandSb.Stop(); } catch (...) {}
        if (ui.hasRootGridSizeToken && ui.rootGrid) {
            try { ui.rootGrid.SizeChanged(ui.rootGridSizeChangedToken); } catch (...) {}
            ui.hasRootGridSizeToken = false;
        }
        if (ui.flyout) {
            if (ui.hasFlyoutOpenedToken) {
                try { ui.flyout.Opened(ui.flyoutOpenedToken); } catch (...) {}
                ui.hasFlyoutOpenedToken = false;
            }
            if (ui.hasFlyoutClosedToken) {
                try { ui.flyout.Closed(ui.flyoutClosedToken); } catch (...) {}
                ui.hasFlyoutClosedToken = false;
            }
            try { ui.flyout.OverlayInputPassThroughElement(nullptr); } catch (...) {}
            if (hTaskbarWnd && IsWindow(hTaskbarWnd)) {
                try { ui.flyout.Hide(); } catch (...) {}
            }
        }
        if (hTaskbarWnd && IsWindow(hTaskbarWnd) && ui.pill && ui.rootGrid) {
            try {
                uint32_t idx = 0;
                if (ui.rootGrid.Children().IndexOf(ui.pill, idx)) {
                    ui.rootGrid.Children().RemoveAt(idx);
                }
            } catch (...) {}
        }
        try { doomed.reset(); } catch (...) {}
    }
}

// ===========================================================================
// Event-Driven SMTC Worker Thread
// ===========================================================================
static void WorkerLoop() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    winrt::event_token sessionsTok{};
    winrt::event_token curSessionTok{};
    bool mgrSubscribed = false;

    GlobalSystemMediaTransportControlsSession watchedSession{nullptr};
    winrt::event_token propsTok{};
    winrt::event_token pbTok{};
    winrt::event_token tlTok{};
    bool sessionSubscribed = false;

    struct BgSub {
        GlobalSystemMediaTransportControlsSession session{nullptr};
        std::wstring id;
        winrt::event_token pbTok{};
        winrt::event_token propsTok{};
    };
    std::vector<BgSub> bgSubs;
    std::set<std::wstring> prevPlayingIds;
    uint64_t prevTrackThumbHash = 0;
    uint64_t curTrackThumbHash = 0;
    std::wstring thumbRetrySessionId;
    std::wstring thumbRetryCacheKey;
    int thumbRetriesLeft = 0;
    std::chrono::steady_clock::time_point thumbRetryAt{};

    auto unsubBgSessions = [&]() {
        for (auto& sub : bgSubs) {
            if (!sub.session) continue;
            try { sub.session.PlaybackInfoChanged(sub.pbTok); } catch (...) {}
            try { sub.session.MediaPropertiesChanged(sub.propsTok); } catch (...) {}
        }
        bgSubs.clear();
    };

    auto unsubSession = [&]() {
        if (watchedSession && sessionSubscribed) {
            try {
                watchedSession.MediaPropertiesChanged(propsTok);
                watchedSession.PlaybackInfoChanged(pbTok);
                watchedSession.TimelinePropertiesChanged(tlTok);
            } catch (...) {}
        }
        watchedSession = nullptr;
        sessionSubscribed = false;
    };

    auto unsubManager = [&]() {
        if (mgr && mgrSubscribed) {
            try {
                mgr.SessionsChanged(sessionsTok);
                mgr.CurrentSessionChanged(curSessionTok);
            } catch (...) {}
        }
        mgrSubscribed = false;
    };

    bool checkSmtc = true;
    while (!g_unloading) {
        try {
            bool needReinject = g_reinjectRequested.exchange(false);
            auto allTaskbars = FindCurrentProcessTaskbarWnds();
            if (!allTaskbars.empty() && !GetDeadInjectedWnds().empty()) {
                for (HWND tb : allTaskbars) {
                    if (g_unloading) break;
                    if (!tb || !IsWindow(tb)) continue;
                    if (RunFromWindowThread(
                            tb,
                            [](void*) {
                                for (HWND dhw : GetDeadInjectedWnds()) RemoveFromTaskbar(dhw);
                            },
                            nullptr)) {
                        break;
                    }
                }
            }

            std::vector<HWND> newlyInjected;
            for (HWND hw : allTaskbars) {
                if (g_unloading) break;
                if (!hw || !IsWindow(hw)) continue;
                bool wasInjected = HasInjectedWnd(hw);
                if (needReinject || !wasInjected) {
                    RunFromWindowThread(
                        hw,
                        [](void* p) {
                            HWND w = reinterpret_cast<HWND>(p);
                            if (!g_unloading) InjectIntoTaskbar(w);
                        },
                        hw);
                    if (!wasInjected && HasInjectedWnd(hw)) newlyInjected.push_back(hw);
                }
            }

            auto liveWnds = GetLiveInjectedWnds();
            if (liveWnds.empty()) {
                std::unique_lock<std::mutex> lk(g_smtcMutex);
                g_smtcCv.wait_for(lk, std::chrono::seconds(1), []() {
                    return g_unloading || g_smtcDirty;
                });
                g_smtcDirty = false;
                checkSmtc = true;
                continue;
            }

            if (!checkSmtc && !needReinject) {
                for (HWND newHw : newlyInjected) {
                    if (g_unloading) break;
                    if (newHw && IsWindow(newHw)) {
                        RunFromWindowThread(
                            newHw,
                            [](void* p) { RefreshUiOnThread(reinterpret_cast<HWND>(p)); },
                            newHw);
                    }
                }
                auto now = std::chrono::steady_clock::now();
                if (thumbRetriesLeft > 0 && now >= thumbRetryAt && watchedSession) {
                    std::wstring curKey;
                    {
                        std::lock_guard<std::mutex> lk(g_stateMutex);
                        curKey = g_media.cacheKey;
                    }
                    std::wstring wId = watchedSession.SourceAppUserModelId().c_str();
                    if (wId == thumbRetrySessionId && curKey == thumbRetryCacheKey) {
                        uint64_t outHash = 0;
                        bool lastTry = (thumbRetriesLeft == 1);
                        winrt::Windows::Storage::Streams::IRandomAccessStreamReference tRef{nullptr};
                        try {
                            if (auto rp = watchedSession.TryGetMediaPropertiesAsync().get()) {
                                tRef = rp.Thumbnail();
                            }
                        } catch (...) {}
                        ThumbResult tr = FetchThumbnailOnWorker(
                            tRef, thumbRetryCacheKey, prevTrackThumbHash, lastTry, outHash);
                        if (tr == ThumbResult::Updated) {
                            curTrackThumbHash = outHash;
                            thumbRetriesLeft = 0;
                            NotifyLiveTaskbarsRefresh();
                        } else {
                            --thumbRetriesLeft;
                            if (thumbRetriesLeft == 2) thumbRetryAt = now + std::chrono::milliseconds(500);
                            else if (thumbRetriesLeft == 1) thumbRetryAt = now + std::chrono::milliseconds(900);
                        }
                    } else {
                        thumbRetriesLeft = 0;
                    }
                }
                auto waitDur = std::chrono::milliseconds(2000);
                if (thumbRetriesLeft > 0) {
                    auto rem = std::chrono::duration_cast<std::chrono::milliseconds>(
                        thumbRetryAt - std::chrono::steady_clock::now());
                    waitDur = std::clamp(rem, std::chrono::milliseconds(50), std::chrono::milliseconds(2000));
                }
                std::unique_lock<std::mutex> lk(g_smtcMutex);
                checkSmtc = g_smtcCv.wait_for(lk, waitDur, []() {
                    return g_unloading || g_smtcDirty;
                });
                g_smtcDirty = false;
                continue;
            }

            if (!mgr) {
                mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
                if (mgr && !mgrSubscribed) {
                    sessionsTok = mgr.SessionsChanged([](auto const&, auto const&) {
                        NotifySmtcWorker();
                    });
                    curSessionTok = mgr.CurrentSessionChanged([](auto const&, auto const&) {
                        NotifySmtcWorker();
                    });
                    mgrSubscribed = true;
                }
            }

            MediaState next;
            GlobalSystemMediaTransportControlsSession chosen{nullptr};
            GlobalSystemMediaTransportControlsSessionMediaProperties chosenProps{nullptr};
            if (mgr) {
                auto all = mgr.GetSessions();
                // If another app newly starts playing while the manually pinned app is paused,
                // release the pin so playback auto-switches without breaking manual clicks onto paused apps.
                std::set<std::wstring> nowPlayingIds;
                bool prefIsPlaying = false;
                std::wstring curPref;
                {
                    std::lock_guard<std::mutex> lk(g_stateMutex);
                    curPref = g_preferredSessionId;
                }
                if (all) {
                    for (auto const& s : all) {
                        if (!IsSessionPlaying(s)) continue;
                        std::wstring sid = s.SourceAppUserModelId().c_str();
                        nowPlayingIds.insert(sid);
                        if (sid == curPref) prefIsPlaying = true;
                    }
                }
                if (!curPref.empty() && !prefIsPlaying) {
                    for (auto const& sid : nowPlayingIds) {
                        if (sid != curPref && !prevPlayingIds.count(sid)) {
                            std::lock_guard<std::mutex> lk(g_stateMutex);
                            if (g_preferredSessionId == curPref) g_preferredSessionId.clear();
                            break;
                        }
                    }
                }
                prevPlayingIds = std::move(nowPlayingIds);

                chosen = PickSession(mgr, all);
                std::wstring chosenIdTmp =
                    chosen ? std::wstring(chosen.SourceAppUserModelId().c_str()) : L"";
                if (all) {
                    for (auto const& s : all) {
                        try {
                            auto p = s.TryGetMediaPropertiesAsync().get();
                            auto pb = s.GetPlaybackInfo();
                            std::wstring sid = s.SourceAppUserModelId().c_str();
                            bool isSel = !chosenIdTmp.empty() && sid == chosenIdTmp;
                            if (isSel) chosenProps = p;
                            next.sessions.push_back({
                                sid,
                                FriendlyAppName(sid),
                                p ? std::wstring(p.Title().c_str()) : L"",
                                p ? std::wstring(p.Artist().c_str()) : L"",
                                pb && pb.PlaybackStatus() ==
                                          GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing,
                                isSel
                            });
                        } catch (...) {}
                    }
                }

                // Re-subscribe only when the selected SMTC session changes.
                std::wstring chosenId = chosen ? std::wstring(chosen.SourceAppUserModelId().c_str()) : L"";
                std::wstring watchedId = watchedSession
                                             ? std::wstring(watchedSession.SourceAppUserModelId().c_str())
                                             : L"";
                if (chosenId != watchedId) {
                    unsubSession();
                    if (chosen) {
                        bool hasProps = false, hasPb = false, hasTl = false;
                        try {
                            propsTok = chosen.MediaPropertiesChanged([](auto const&, auto const&) {
                                NotifySmtcWorker();
                            });
                            hasProps = true;
                            pbTok = chosen.PlaybackInfoChanged([](auto const&, auto const&) {
                                NotifySmtcWorker();
                            });
                            hasPb = true;
                            tlTok = chosen.TimelinePropertiesChanged([](auto const&, auto const&) {
                                NotifySmtcWorker();
                            });
                            hasTl = true;
                            watchedSession = chosen;
                            sessionSubscribed = true;
                        } catch (...) {
                            if (hasProps) try { chosen.MediaPropertiesChanged(propsTok); } catch (...) {}
                            if (hasPb) try { chosen.PlaybackInfoChanged(pbTok); } catch (...) {}
                            if (hasTl) try { chosen.TimelinePropertiesChanged(tlTok); } catch (...) {}
                        }
                    }
                }

                // Watch PlaybackInfo/MediaProperties on background sessions too so starting
                // another app (e.g. Apple Music) auto-switches immediately and keeps Apps tab live.
                std::set<std::wstring> wantedBg;
                std::set<std::wstring> currentBg;
                if (all) {
                    for (auto const& s : all) {
                        std::wstring sid = s.SourceAppUserModelId().c_str();
                        if (!sid.empty() && sid != chosenId) wantedBg.insert(sid);
                    }
                }
                for (auto const& sub : bgSubs) currentBg.insert(sub.id);
                if (wantedBg != currentBg) {
                    unsubBgSessions();
                    if (all) {
                        for (auto const& s : all) {
                            std::wstring sid = s.SourceAppUserModelId().c_str();
                            if (sid.empty() || sid == chosenId) continue;
                            BgSub sub;
                            bool hasPb = false, hasProps = false;
                            try {
                                sub.session = s;
                                sub.id = std::move(sid);
                                sub.pbTok = s.PlaybackInfoChanged([](auto const&, auto const&) {
                                    NotifySmtcWorker();
                                });
                                hasPb = true;
                                sub.propsTok = s.MediaPropertiesChanged([](auto const&, auto const&) {
                                    NotifySmtcWorker();
                                });
                                hasProps = true;
                                bgSubs.push_back(std::move(sub));
                            } catch (...) {
                                if (hasPb) try { s.PlaybackInfoChanged(sub.pbTok); } catch (...) {}
                                if (hasProps) try { s.MediaPropertiesChanged(sub.propsTok); } catch (...) {}
                            }
                        }
                    }
                }

                if (chosen) {
                    next.hasSession = true;
                    next.sessionId = chosenId;
                    next.appName = FriendlyAppName(next.sessionId);
                    auto pb = chosen.GetPlaybackInfo();
                    if (pb) {
                        next.isPlaying =
                            pb.PlaybackStatus() ==
                            GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                        next.isShuffling = pb.IsShuffleActive() && pb.IsShuffleActive().Value();
                        if (pb.AutoRepeatMode()) {
                            auto rm = pb.AutoRepeatMode().Value();
                            next.repeatMode = rm == MediaPlaybackAutoRepeatMode::Track
                                                  ? 1
                                                  : (rm == MediaPlaybackAutoRepeatMode::List ? 2 : 0);
                        }
                        if (auto ctrls = pb.Controls()) {
                            next.canPrev = ctrls.IsPreviousEnabled();
                            next.canNext = ctrls.IsNextEnabled();
                            next.canSeek = ctrls.IsPlaybackPositionEnabled();
                            next.canShuffle = ctrls.IsShuffleEnabled();
                            next.canRepeat = ctrls.IsRepeatEnabled();
                        }
                    }
                    auto tl = chosen.GetTimelineProperties();
                    if (tl) {
                        auto dur = tl.EndTime() > tl.StartTime()
                                       ? (tl.EndTime() - tl.StartTime())
                                       : tl.EndTime();
                        auto relPos = tl.Position() > tl.StartTime()
                                          ? (tl.Position() - tl.StartTime())
                                          : tl.Position();
                        double basePos = std::chrono::duration<double>(relPos).count();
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
                    if (!chosenProps) {
                        try { chosenProps = chosen.TryGetMediaPropertiesAsync().get(); } catch (...) {}
                    }
                    if (chosenProps) {
                        next.title = chosenProps.Title().c_str();
                        next.artist = chosenProps.Artist().c_str();
                        next.cacheKey = next.sessionId + L"|" + next.title + L"|" + next.artist;
                    }
                }
            }

            bool needThumb = false;
            {
                std::lock_guard<std::mutex> lk(g_stateMutex);
                auto now = std::chrono::steady_clock::now();
                if (now < g_optShuffleUntil) next.isShuffling = g_optShuffleVal;
                if (now < g_optRepeatUntil) next.repeatMode = g_optRepeatVal;
                if (now < g_optSeekUntil) {
                    double adv = next.isPlaying
                                     ? std::chrono::duration<double>(now - g_optSeekAt).count()
                                     : 0.0;
                    double expected = g_optSeekVal + std::max(0.0, adv);
                    if (std::fabs(next.posSec - expected) < 3.0) {
                        g_optSeekUntil = {};
                    } else {
                        next.posSec = (next.durSec > 0.0)
                                          ? std::clamp(expected, 0.0, next.durSec)
                                          : expected;
                        next.capturedAt = now;
                    }
                }
                bool trackChanged = (next.title + L"|" + next.artist) !=
                                    (g_media.title + L"|" + g_media.artist);
                g_media = next;
                if (next.hasSession && !next.cacheKey.empty() && next.cacheKey != g_lastThumbKey) {
                    g_lastThumbKey = next.cacheKey;
                    needThumb = true;
                    // Clear stale previous-track art right away so the old cover never lingers
                    // underneath the new song title while fetching or waiting on Apple Music.
                    g_thumbStream = nullptr;
                    g_ambientStream = nullptr;
                    g_thumbKey = next.cacheKey;
                    g_thumbCleared = true;
                    g_thumbVersion.fetch_add(1);
                }
                if (trackChanged) {
                    g_optSeekUntil = {};
                    g_lastLyricKey.clear();
                    g_loadedLyricKey.clear();
                    g_lyrics.clear();
                    g_lyricStatus = g_cfg.enableLyrics ? L"Open popup to load lyrics"
                                                       : L"Lyrics disabled in settings";
                }
            }

            // Dispatch lyrics and instant UI refresh BEFORE reading/decoding album art.
            if (AnyCardOpen()) {
                RequestLyricsForCurrentTrackIfNeeded();
            }
            NotifyLiveTaskbarsRefresh();

            if (needThumb && chosen) {
                prevTrackThumbHash = curTrackThumbHash;
                curTrackThumbHash = 0;
                uint64_t outHash = 0;
                ThumbResult tr = FetchThumbnailOnWorker(
                    chosenProps ? chosenProps.Thumbnail() : nullptr,
                    next.cacheKey, prevTrackThumbHash, false, outHash);
                if (tr == ThumbResult::Updated) {
                    curTrackThumbHash = outHash;
                    thumbRetriesLeft = 0;
                    NotifyLiveTaskbarsRefresh();
                } else {
                    thumbRetrySessionId = next.sessionId;
                    thumbRetryCacheKey = next.cacheKey;
                    thumbRetriesLeft = 3;
                    thumbRetryAt = std::chrono::steady_clock::now() + std::chrono::milliseconds(250);
                }
            }
        } catch (...) {}

        if (g_unloading) break;

        auto waitDur = std::chrono::milliseconds(2000);
        if (GetLiveInjectedWnds().empty()) {
            waitDur = std::chrono::milliseconds(1000);
        } else if (thumbRetriesLeft > 0) {
            auto rem = std::chrono::duration_cast<std::chrono::milliseconds>(
                thumbRetryAt - std::chrono::steady_clock::now());
            waitDur = std::clamp(rem, std::chrono::milliseconds(50), std::chrono::milliseconds(2000));
        }
        std::unique_lock<std::mutex> lk(g_smtcMutex);
        // Periodic lightweight wake handles added/removed secondary monitors and delayed
        // Apple Music cover-art swaps without polling SMTC when idle.
        checkSmtc = g_smtcCv.wait_for(lk, waitDur, []() {
            return g_unloading || g_smtcDirty;
        });
        g_smtcDirty = false;
    }

    unsubBgSessions();
    unsubSession();
    unsubManager();
    winrt::uninit_apartment();
}

// ===========================================================================
// Windhawk Lifecycle & Hooks
// ===========================================================================
static void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    if (g_unloading) return;
    g_reinjectRequested.store(true);
    NotifySmtcWorker();
}

static bool HookTaskbarDll() {
    HMODULE h = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!h) return false;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"}, &CTaskBand_GetTaskbarHost_Original},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CSecondaryTaskBand_ITaskListWndSite_vftable, nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"}, &CSecondaryTaskBand_GetTaskbarHost_Original, nullptr, true},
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
    if (!g_workersStarted.exchange(true)) {
        g_worker.emplace(WorkerLoop);
        g_cmdWorker.emplace(CommandWorkerLoop);
        g_lyricWorker.emplace(LyricWorkerLoop);
    }
}

void Wh_ModSettingsChanged() {
    const ModConfig prevCfg = GetConfig();
    LoadSettings();
    const ModConfig nowCfg = GetConfig();
    if (prevCfg.enableLyrics != nowCfg.enableLyrics ||
        prevCfg.preferLatinLyrics != nowCfg.preferLatinLyrics) {
        {
            std::lock_guard<std::mutex> lk(g_stateMutex);
            g_lastLyricKey.clear();
            g_loadedLyricKey.clear();
            g_lyrics.clear();
            g_lyricStatus = nowCfg.enableLyrics ? L"Open popup to load lyrics"
                                                : L"Lyrics disabled in settings";
        }
        if (nowCfg.enableLyrics && AnyCardOpen()) {
            RequestLyricsForCurrentTrackIfNeeded();
        }
    }
    bool moved = (prevCfg.position != nowCfg.position) ||
                 (std::abs(prevCfg.leftMargin - nowCfg.leftMargin) > 20);
    if (g_unloading) return;
    struct SettingsApplyCtx {
        HWND hw;
        bool hideFlyout;
    };
    for (HWND hw : GetLiveInjectedWnds()) {
        SettingsApplyCtx ctx{hw, moved};
        RunFromWindowThread(
            hw,
            [](void* p) {
                auto* ctx = reinterpret_cast<SettingsApplyCtx*>(p);
                UiState* uip = FindUiOnThread(ctx->hw);
                if (!uip || !uip->pill) return;
                auto& ui = *uip;
                if (ctx->hideFlyout && ui.flyoutOpen && ui.flyout) {
                    try {
                        ui.flyout.OverlayInputPassThroughElement(nullptr);
                    } catch (...) {}
                    ui.flyout.Hide();
                }
                if (ui.expandSb) {
                    ui.expandSb.Stop();
                    ui.expandSb = nullptr;
                }
                if (ui.orbShrinkTimer) ui.orbShrinkTimer.Stop();
                const ModConfig cfg = GetConfig();
                if (!ui.hovered && !ui.flyoutOpen) {
                    bool hasSess = false;
                    bool playing = false;
                    {
                        std::lock_guard<std::mutex> lk(g_stateMutex);
                        hasSess = g_media.hasSession;
                        playing = g_media.isPlaying;
                    }
                    bool wantOrb = cfg.shrinkWhenNotPlaying && (!hasSess || !playing);
                    ui.orbExpired = wantOrb;
                    ui.pillState = wantOrb ? PillVisualState::Orb : PillVisualState::Compact;
                    ui.pill.Padding(wantOrb ? Thickness{4, 0, 4, 0} : Thickness{4, 0, 6, 0});
                    if (ui.artHost) {
                        ui.artHost.Margin(wantOrb ? Thickness{0, 0, 0, 0} : Thickness{0, 0, 8, 0});
                        ui.artHost.Opacity(wantOrb ? 0.78 : 1.0);
                    }
                    if (ui.pillTextPanel) {
                        ui.pillTextPanel.Visibility(wantOrb ? Visibility::Collapsed : Visibility::Visible);
                        ui.pillTextPanel.Opacity(wantOrb ? 0.0 : 1.0);
                    }
                }
                double targetW = (ui.pillState == PillVisualState::Expanded)
                                     ? (double)cfg.pillWidth
                                     : (ui.pillState == PillVisualState::Orb
                                            ? kOrbSize
                                            : (double)cfg.collapsedWidth);
                ui.pill.Width(targetW);
                ApplyPillPlacement(ui, cfg);
                RefreshUiOnThread(ctx->hw);
            },
            &ctx);
    }
}

void Wh_ModUninit() {
    try {
        g_unloading = true;
        AbortActiveHttpRequest();
        // Acquire each mutex between storing g_unloading and notify_all() to prevent lost wakeups.
        { std::lock_guard<std::mutex> lk(g_smtcMutex); }
        g_smtcCv.notify_all();
        { std::lock_guard<std::mutex> lk(g_cmdMutex); }
        g_cmdCv.notify_all();
        { std::lock_guard<std::mutex> lk(g_lyricMutex); }
        g_lyricCv.notify_all();

        if (g_worker && g_worker->joinable()) g_worker->join();
        g_worker.reset();
        if (g_cmdWorker && g_cmdWorker->joinable()) g_cmdWorker->join();
        g_cmdWorker.reset();
        if (g_lyricWorker && g_lyricWorker->joinable()) g_lyricWorker->join();
        g_lyricWorker.reset();
        CloseHttpHandlesOnUnload();

        auto taskbars = FindCurrentProcessTaskbarWnds();
        for (HWND tb : taskbars) {
            if (!tb || !IsWindow(tb)) continue;
            if (RunFromWindowThread(
                    tb,
                    [](void*) {
                        for (HWND hw : GetAllInjectedWnds()) RemoveFromTaskbar(hw);
                    },
                    nullptr)) {
                break;
            }
        }
        // Release agile streams after workers have joined so they never leak or tear down on exit.
        g_thumbStream = nullptr;
        g_ambientStream = nullptr;
    } catch (...) {}
}
