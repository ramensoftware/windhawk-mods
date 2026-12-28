// ==WindhawkMod==
// @id              start-everything-discord-addon
// @name            Discord addon for Everything & Power Tools
// @description     Adds "d name" Discord server and DM search to bardelyne's start-everything search window, with recents, favorites (Ctrl+Enter), headings and settings.
// @version         0.12.1
// @author          royalking159
// @github https://github.com/royalking159
// @include         explorer.exe
// @architecture    x86-64
// @license         GPL-3.0
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32 -luser32 -lgdi32 -lcomctl32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Discord addon for Everything & Power Tools

Adds `d <name>` Discord search to the **Everything & Power Tools in the Start
Menu** (`start-everything`) search window by bardelyne, version 2.2.1. It
jumps to Discord servers and direct messages (DMs) with Discord's Quick
Switcher. Channels are not listed.

## Use

Type `d ` (d and a space) in the search window. `d` without a space does
nothing.

For the first grab (on a fresh install or after a clear), open Discord and
type `d ` (d and a space) in the normal Windows search window. This lets the
addon grab all the relevant data (servers and DMs) from Discord for the first
time. Later grabs run every grab interval.

| Input | What it does |
| --- | --- |
| `d ` | Shows matching favorites, recents, servers and DMs. |
| `d mi` | Narrows the list as you type (for example the server `minecraft` or the DM `miya`). |
| Up / Down | Moves the selection. Headings are skipped. |
| Tab | Puts the selected row into the search box (`d name`). |
| Enter | Jumps to the selected server or DM in Discord. |
| Ctrl+Enter | Adds the selected row to Favorites, or removes it from Favorites. |
| Esc | Clears the text; a second Esc closes the search window (base mod behavior). |
| Click | Jumps to the clicked row. |

Rows are grouped under `Favorites`, `Recents`, `Servers` and `Direct
Messages` headings. A heading shows only when its group has rows. The
`Search Discord for "..."` fallback row (`d <text>` with no match) stays last.
Headings are labels only: Up, Down, Tab, Enter and clicks skip them.

## Favorites and recents

- Select a row and press **Ctrl+Enter** to pin it under `Favorites`. Press
  Ctrl+Enter again on the row (or its Favorites row) to unpin it. The footer
  hint shows the key. Favorites work for servers, DMs and saved raw queries,
  are saved in this PC's mod storage, and stay when Discord is closed.
- Every successful jump is saved under `Recents`, newest first. Use
  **Recent rows to show** to set how many recent rows appear (0 hides the
  group; up to 20 are saved).
- A favorite that is also a recent or a directory row is listed only under
  `Favorites`, whatever the heading order. In the default `Best match` row
  order, favorites keep their saved order and recents stay newest first;
  `A to Z` and `Z to A` sort the rows inside each group by name.

## Where the data comes from

- **Servers** are read from Discord's own window with Windows UI Automation:
  the server rail, plus each collapsed folder (opened once in the background
  and closed again). Controls such as Discover, Read All, Favorites, Home,
  Shop, Nitro and Add a Server, unread badges and status text are skipped.
- **DMs** are read from Discord's Direct Messages view. When that view is not
  on screen, the addon opens it in the background, reads the DM rows, then
  clicks your previous server to go back. This only runs while Discord is not
  the foreground window and when the addon knows which server to return to.
- A server row jumps with `*name` in the Quick Switcher. A DM row uses
  `@name`. The addon checks that the Quick Switcher opened before it types.
- No Discord token, Discord API call, screen capture or screen reader is used.
  The addon reads Discord's UI Automation tree only.
- If Discord is closed and the saved server list is empty (and
  `discord-guilds.txt` has no servers), the scan starts Discord minimized to
  read the list, and minimizes it again when the scan ends. Discord that was
  already open on screen is left alone.
- The optional `discord-guilds.txt` file (one server name per line, from the
  planned official sign-in app) and the companion **Discord Quick Switcher
  from Start Search** mod can add server, DM and recent rows.
- Each row shows the Discord logo. Per-server and per-DM icons are not
  available: UI Automation gives no image data, and the addon takes no
  screenshots and uses no token.

## Settings

- **Grab interval (minutes)** (default 30): how often the scan reads servers
  and DMs from Discord again while you type `d `. The DM view switch uses the
  same interval. Between grabs the list comes from the saved cache, favorites
  and recents.
- **Search for**: `Servers and DMs` (default), `Servers only`, `DMs only`, or
  `Recents only`. `Recents only` shows only favorites and recents and stops
  the scan: servers and DMs are not fetched, and Discord is not started.
- **Recent rows to show** (default 5, 0 to 20): how many recent rows appear.
- **Row order**: `Best match` (default), `A to Z`, or `Z to A`, inside each
  group.
- **Heading order**: order of the four group headings, separated by commas or
  spaces. Use `favorites`, `recents`, `servers`, `dms` (or `direct
  messages`). Default: `favorites, recents, servers, dms`. A group you leave
  out goes last in the default order.
- **Clear recent destinations now**, **Clear favourites now**, **Clear saved
  servers and DMs now**, **Clear all history now**: check boxes that act as
  buttons. Tick one and save to clear once; an open list refreshes at once.
  Then untick it and save again so it can run the next time. While a box stays
  ticked, saving other settings does not clear again. If the mod loads again
  (for example after Explorer restarts), a box that is still ticked clears
  once more.
- Settings apply without a restart. If the search window is open on a `d `
  query, the list refreshes on the next timer tick.

## Storage

- `discordRecentTargets`: recent jumps (up to 20).
- `discordFavorites`: favorites (up to 32).
- `discordAutoDirectory`: saved servers and DMs from the window scan.

All are in Windhawk's per-mod local storage. Discord's own files, tokens and
databases are never read or written.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- grabMinutes: 30  # keep in sync with kDefaultGrabMinutes
  $name: Grab interval (minutes)
  $description: How often the addon reads servers and DMs from Discord again while you type "d ". Default 30.
- searchFor: both
  $name: Search for
  $description: Which groups the "d " search shows. Recents only stops the background scan, so servers and DMs are not fetched.
  $options:
    - both: Servers and DMs
    - servers: Servers only
    - dms: DMs only
    - recents: Recents only
- recentCount: 5
  $name: Recent rows to show
  $description: How many recent jumps the "d " search shows, from 0 to 20. 0 hides the Recents group. Up to 20 recents are saved.
- orderBy: match
  $name: Row order
  $description: How rows are ordered inside each group.
  $options:
    - match: Best match
    - az: A to Z
    - za: Z to A
- headingOrder: favorites, recents, servers, dms
  $name: Heading order
  $description: Order of the group headings, separated by commas or spaces. Use favorites, recents, servers, dms (or direct messages), for example "recents, servers, dms, favorites". A group you leave out goes last in the default order.
- clearRecents: false
  $name: Clear recent destinations now
  $description: Tick and save to clear the saved recent jumps once. Then untick and save again, so it can run the next time.
- clearFavorites: false
  $name: Clear favourites now
  $description: Tick and save to clear all favourites once. Then untick and save again, so it can run the next time.
- clearCache: false
  $name: Clear saved servers and DMs now
  $description: Tick and save to clear the saved server and DM list once. Then untick and save again, so it can run the next time.
- clearAll: false
  $name: Clear all history now
  $description: Tick and save to clear recents, favourites and the saved server and DM list once. Then untick and save again, so it can run the next time.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <oleauto.h>
#include <shellapi.h>
#include <robuffer.h>
#include <uiautomationclient.h>
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#pragma push_macro("GetCurrentTime")
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#pragma pop_macro("GetCurrentTime")

#include <windhawk_utils.h>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxmi = winrt::Windows::UI::Xaml::Media::Imaging;

// Names used by the base mod (start-everything 2.2.1). Update these if a base
// update renames them.
constexpr wchar_t kHostClass[] = L"StartEverything_SearchWindowPrototype";
constexpr wchar_t kBoxName[] = L"WindhawkStartSearchBox";
constexpr wchar_t kRootName[] = L"WindhawkEverythingResults";

// ---- Shared with the Discord Quick Switcher mod (layout must match) ----
// File mapping: Local\WindhawkDiscordDirectoryV1
// Mutex:        Local\WindhawkDiscordDirectoryLock
// kind:         0 = channel, 1 = server, 2 = direct message
constexpr DWORD kCapacity = 96, kRecentCapacity = 8, kSignature = 0x44534331;
struct SharedEntry { wchar_t label[96]; wchar_t target[128]; DWORD kind; };
struct SharedDirectory {
    DWORD signature, count, recentCount;
    SharedEntry entries[kCapacity];
    wchar_t recents[kRecentCapacity][128];
};

enum EntryKind : DWORD { kKindChannel = 0, kKindServer = 1, kKindDirectMessage = 2 };

struct Result {
    std::wstring title, subtitle, target;
    bool rawQuery = false;  // type target directly; do not parse "Server #channel"
    bool heading = false;   // section label; not selectable
};
struct LaunchRequest {
    std::wstring target;
    bool rawQuery = false;
};
struct Recent {
    std::wstring target;
    bool rawQuery = false;
};
struct AutoEntry {
    std::wstring name;
    DWORD kind = kKindServer;
};

// One row of the overlay list. Rows are reused while typing: only changed
// text and style are set, and rows are added or removed at the end, so the
// list is not cleared and rebuilt on each keystroke.
struct RowWidget {
    wuxc::Button button{nullptr};
    wux::UIElement logo{nullptr};
    wuxc::TextBlock title{nullptr};
    wuxc::TextBlock subtitle{nullptr};
    wuxc::Button::Click_revoker click;
    int style = -1;         // 0 = normal row, 1 = heading
    bool light = false;     // theme the row was styled for
    bool selected = false;  // highlight state
};

HANDLE g_marker{};
HANDLE g_stopEvent{};  // set on unload so worker waits end early
HWND g_host{};
HHOOK g_messageHook{};
std::atomic<bool> g_unloading{false};
std::mutex g_recentsMutex;  // guards recents and favorites storage calls
bool g_active = false;
int g_selected = -1;
std::vector<Result> g_results;

// Servers and direct messages are read from Discord's own window, from the
// companion mod, and (servers only) from the discord-guilds.txt file written
// by the official OAuth2 sign-in app. The file lives in the mod storage
// folder. No user token is used.
constexpr wchar_t kGuildListFile[] = L"discord-guilds.txt";
std::mutex g_directoryMutex;
std::vector<AutoEntry> g_autoDirectory;
bool g_autoDirectoryLoaded = false;
std::atomic<unsigned long long> g_directoryGeneration{0};
unsigned long long g_seenDirectoryGeneration = 0;  // UI thread
std::atomic<bool> g_scanRunning{false};
std::atomic<ULONGLONG> g_lastScanTick{0};
std::atomic<ULONGLONG> g_dmSwitchAllowedAt{0};
std::atomic<ULONGLONG> g_lastDmRefreshAt{0};
std::atomic<bool> g_lastScanHadEntries{false};
constexpr size_t kMaxAutoEntries = 1000;

// ---- Settings ----
// Default grab interval. Keep in sync with the grabMinutes default in the
// settings block above.
constexpr int kDefaultGrabMinutes = 30;
std::atomic<ULONGLONG> g_grabIntervalMs{static_cast<ULONGLONG>(kDefaultGrabMinutes) * 60 * 1000};
std::atomic<int> g_searchMode{0};  // 0 = servers and DMs, 1 = servers only, 2 = DMs only, 3 = recents only
std::atomic<int> g_recentLimit{5};  // recent rows shown, 0 to 20
std::atomic<int> g_orderMode{0};    // 0 = best match, 1 = A to Z, 2 = Z to A
// Heading order packed in four 4-bit fields: 0 = Favorites, 1 = Recents,
// 2 = Servers, 3 = Direct Messages. Default: Favorites, Recents, Servers, DMs.
std::atomic<int> g_headingOrder{0x3210};
int g_lastThemeTag = -1;  // UI thread: ElementTheme the rows were styled for
// Set by LoadSettings (init and settings-change thread only). Each clear box
// runs its action once, when it changes from unticked to ticked.
bool g_clearRecentsApplied = false;
bool g_clearFavoritesApplied = false;
bool g_clearCacheApplied = false;
bool g_clearAllApplied = false;
// Serializes changes to Discord's view between the directory scan and a jump.
std::mutex g_discordUiMutex;
std::atomic<bool> g_jumpActive{false};

std::mutex g_threadsMutex;
std::vector<HANDLE> g_threads;  // guarded by g_threadsMutex

[[clang::no_destroy]] wuxi::FocusManager::GotFocus_revoker g_gotFocus;
[[clang::no_destroy]] wuxc::TextBox::TextChanged_revoker g_textChanged;
[[clang::no_destroy]] wux::DispatcherTimer::Tick_revoker g_tick;
[[clang::no_destroy]] std::vector<RowWidget> g_rows;
[[clang::no_destroy]] std::vector<std::pair<int, wuxmi::WriteableBitmap>> g_logoCache;
[[clang::no_destroy]] wux::DispatcherTimer g_timer{nullptr};
[[clang::no_destroy]] wuxc::TextBox g_box{nullptr};
[[clang::no_destroy]] wuxc::Grid g_root{nullptr}, g_resultsGrid{nullptr}, g_overlay{nullptr};
[[clang::no_destroy]] wux::FrameworkElement g_footer{nullptr};
[[clang::no_destroy]] wuxc::StackPanel g_list{nullptr};
[[clang::no_destroy]] wuxc::ScrollViewer g_scroll{nullptr};
[[clang::no_destroy]] wuxc::RowDefinition g_overlaySpacer{nullptr};
double g_overlaySpacerHeight = -1;

// Saved state of the base results area while the Discord overlay covers it.
bool g_baseCaptured = false;
int64_t g_resultsVisibilityToken = 0;
int64_t g_footerVisibilityToken = 0;
wux::Visibility g_savedResultsVisibility = wux::Visibility::Visible;
wux::Visibility g_savedFooterVisibility = wux::Visibility::Visible;
double g_savedResultsOpacity = 1, g_savedFooterOpacity = 1;
bool g_savedResultsHit = true, g_savedFooterHit = true;

UINT DetachMessage() {
    static UINT m = RegisterWindowMessageW(L"StartEverythingDiscordAddon.Detach");
    return m;
}

bool Stopping() {
    return g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0;
}

// Sleeps on the stop event, so unload does not wait for a full timeout.
void SleepShort(DWORD ms) {
    if (g_stopEvent)
        WaitForSingleObject(g_stopEvent, ms);
    else
        Sleep(ms);
}

std::wstring Lower(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(s.data(), static_cast<DWORD>(s.size()));
    return s;
}

std::wstring Trim(std::wstring s) {
    const size_t first = s.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) return {};
    const size_t last = s.find_last_not_of(L" \t\r\n");
    return s.substr(first, last - first + 1);
}

// Discord labels can contain invisible direction marks. Remove them for
// comparisons and for matching window titles.
std::wstring StripBidi(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t c : s) {
        if (c == 0x200E || c == 0x200F || (c >= 0x202A && c <= 0x202E) ||
            (c >= 0x2066 && c <= 0x2069))
            continue;
        out.push_back(c);
    }
    return out;
}

// True when the window title holds name as one whole part. Discord separates
// title parts with " | ", " - ", or an em dash, so "Test" does not match
// "Test 2" or "Latest". Ported from Openbar's titles_name.
bool TitlesName(const std::wstring& title, const std::wstring& name) {
    if (name.empty()) return false;
    auto separator = [](wchar_t c) {
        return c == L'|' || c == L'-' || c == L'\u2013' || c == L'\u2014' || c == L')';
    };
    auto space = [](wchar_t c) { return iswspace(static_cast<wint_t>(c)) != 0; };
    for (size_t pos = title.find(name); pos != std::wstring::npos; pos = title.find(name, pos + 1)) {
        const size_t endPos = pos + name.size();
        bool edgeBefore = pos == 0;
        if (!edgeBefore) {
            const size_t before = title.find_last_not_of(L" \t\r\n", pos - 1);
            edgeBefore = space(title[pos - 1]) && before != std::wstring::npos && separator(title[before]);
        }
        bool edgeAfter = endPos >= title.size();
        if (!edgeAfter) {
            const size_t after = title.find_first_not_of(L" \t\r\n", endPos);
            edgeAfter = space(title[endPos]) && after != std::wstring::npos && separator(title[after]);
        }
        if (edgeBefore && edgeAfter) return true;
    }
    return false;
}

std::wstring TakeBstr(BSTR value) {
    if (!value) return {};
    std::wstring text(value, SysStringLen(value));
    SysFreeString(value);
    return text;
}

// ---- Official logo, taken from the installed Discord client ----
std::wstring FindDiscordIconFile() {
    wchar_t local[MAX_PATH]{};
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH)) return {};
    for (const wchar_t* channel : {L"Discord", L"DiscordPTB", L"DiscordCanary"}) {
        const std::wstring base = std::wstring(local) + L"\\" + channel;
        const std::wstring ico = base + L"\\app.ico";
        if (GetFileAttributesW(ico.c_str()) != INVALID_FILE_ATTRIBUTES) return ico;
        WIN32_FIND_DATAW entry{};
        HANDLE find = FindFirstFileW((base + L"\\app-*").c_str(), &entry);
        if (find == INVALID_HANDLE_VALUE) continue;
        std::wstring newest;
        FILETIME time{};
        do {
            if ((entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                CompareFileTime(&entry.ftLastWriteTime, &time) >= 0) {
                time = entry.ftLastWriteTime;
                newest = entry.cFileName;
            }
        } while (FindNextFileW(find, &entry));
        FindClose(find);
        const std::wstring exe = base + L"\\" + newest + L"\\" + channel + L".exe";
        if (!newest.empty() && GetFileAttributesW(exe.c_str()) != INVALID_FILE_ATTRIBUTES) return exe;
    }
    return {};
}

int LogoPixels(double dip) {
    const UINT dpi = g_host ? GetDpiForWindow(g_host) : 96;
    return std::clamp(static_cast<int>(dip * (dpi ? dpi : 96) / 96.0 + 0.5), 8, 256);
}

wuxmi::WriteableBitmap RenderLogo(int target) {
    const std::wstring file = FindDiscordIconFile();
    if (file.empty()) return nullptr;
    HICON icon = nullptr;
    if (PrivateExtractIconsW(file.c_str(), 0, 256, 256, &icon, nullptr, 1, LR_DEFAULTCOLOR) != 1 || !icon)
        return nullptr;

    constexpr int S = 256;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = S;
    info.bmiHeader.biHeight = -S;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP dib = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    std::vector<BYTE> source;
    if (dc && dib && bits) {
        HGDIOBJ old = SelectObject(dc, dib);
        memset(bits, 0, S * S * 4);
        if (DrawIconEx(dc, 0, 0, icon, S, S, 0, nullptr, DI_NORMAL)) {
            GdiFlush();
            source.assign(static_cast<BYTE*>(bits), static_cast<BYTE*>(bits) + S * S * 4);
        }
        SelectObject(dc, old);
    }
    if (dib) DeleteObject(dib);
    if (dc) DeleteDC(dc);
    DestroyIcon(icon);
    if (source.empty()) return nullptr;

    bool straight = false;
    for (size_t i = 0; i < source.size(); i += 4)
        straight |= source[i] > source[i + 3] || source[i + 1] > source[i + 3] || source[i + 2] > source[i + 3];
    if (straight)
        for (size_t i = 0; i < source.size(); i += 4)
            for (int c = 0; c < 3; ++c) source[i + c] = (source[i + c] * source[i + 3] + 127) / 255;

    wuxmi::WriteableBitmap bitmap{target, target};
    BYTE* out = nullptr;
    winrt::check_hresult(
        bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>()->Buffer(&out));
    const double step = static_cast<double>(S) / target;
    for (int y = 0; y < target; ++y) {
        for (int x = 0; x < target; ++x) {
            double sum[4]{};
            const double x0 = x * step, x1 = x0 + step, y0 = y * step, y1 = y0 + step;
            for (int sy = static_cast<int>(y0); sy < S && sy < y1; ++sy) {
                const double h = std::min<double>(sy + 1, y1) - std::max<double>(sy, y0);
                for (int sx = static_cast<int>(x0); sx < S && sx < x1; ++sx) {
                    const double w = std::min<double>(sx + 1, x1) - std::max<double>(sx, x0);
                    for (int c = 0; c < 4; ++c) sum[c] += source[(sy * S + sx) * 4 + c] * w * h;
                }
            }
            for (int c = 0; c < 4; ++c)
                out[(y * target + x) * 4 + c] =
                    static_cast<BYTE>(std::min(255.0, sum[c] / (step * step) + 0.5));
        }
    }
    bitmap.Invalidate();
    return bitmap;
}

// Decoding and resampling the icon costs more than building a row. Cache one
// bitmap per pixel size; rows are updated while typing.
wuxmi::WriteableBitmap LogoSource(double dip) {
    const int target = LogoPixels(dip);
    for (auto const& cached : g_logoCache)
        if (cached.first == target) return cached.second;
    auto bitmap = RenderLogo(target);
    g_logoCache.emplace_back(target, bitmap);
    return bitmap;
}

// ---- Recents ----
// Stored line format: "R\t<query>" for a raw Quick Switcher query, or
// "T\t<target>" for a normal target. Plain lines from older versions are read
// too; a plain line that looks like "Server #channel" is a normal target.
// Local recents limit. The shared-memory recents array (kRecentCapacity, 8)
// keeps its layout for the companion mod.
constexpr size_t kMaxRecentSaved = 20;

// LoadRecents, LoadFavorites and the writes below must run with
// g_recentsMutex held.
std::vector<Recent> ParseRecents(const std::wstring& saved) {
    std::vector<Recent> items;
    for (size_t start = 0; start < saved.size();) {
        size_t end = saved.find(L'\n', start);
        if (end == std::wstring::npos) end = saved.size();
        std::wstring line = saved.substr(start, end - start);
        start = end + 1;
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        bool raw = false;
        if (line.size() >= 2 && (line[0] == L'R' || line[0] == L'T') && line[1] == L'\t') {
            raw = line[0] == L'R';
            line.erase(0, 2);
        } else if (!line.empty() && line[0] != L'@' && line[0] != L'#' && line[0] != L'!' &&
                   line[0] != L'*' && line.find(L" #") == std::wstring::npos &&
                   line.find(L" !") == std::wstring::npos) {
            raw = true;  // legacy plain query
        }
        line = Trim(std::move(line));
        if (!line.empty()) items.push_back({std::move(line), raw});
    }
    return items;
}

std::vector<Recent> LoadRecentList(const wchar_t* key, size_t capacity) {
    std::vector<wchar_t> buffer(capacity, L'\0');
    Wh_GetStringValue(key, buffer.data(), buffer.size());
    return ParseRecents(buffer.data());
}

// Saves recents or favorites in the same line format that ParseRecents reads.
void SaveRecentList(const wchar_t* key, const std::vector<Recent>& items) {
    std::wstring value;
    for (auto const& r : items) {
        value += r.rawQuery ? L"R\t" : L"T\t";
        value += r.target;
        value += L"\n";
    }
    Wh_SetStringValue(key, value.c_str());
}

std::vector<Recent> LoadRecents() {
    return LoadRecentList(L"discordRecentTargets", 4096);
}

std::vector<Recent> SavedRecents() {
    std::lock_guard lock(g_recentsMutex);
    return LoadRecents();
}

void Remember(const std::wstring& target, bool rawQuery) {
    if (target.empty()) return;
    std::lock_guard lock(g_recentsMutex);
    auto items = LoadRecents();
    std::erase_if(items, [&](Recent const& r) { return _wcsicmp(r.target.c_str(), target.c_str()) == 0; });
    items.insert(items.begin(), {target, rawQuery});
    if (items.size() > kMaxRecentSaved) items.resize(kMaxRecentSaved);
    SaveRecentList(L"discordRecentTargets", items);
}

// ---- Favorites ----
// Stored under the key discordFavorites in the same line format as recents.
// Ctrl+Enter in the search window adds or removes the selected row.
constexpr size_t kMaxFavorites = 32;

std::vector<Recent> LoadFavorites() {
    // Room for kMaxFavorites long names or queries.
    return LoadRecentList(L"discordFavorites", 16384);
}

std::vector<Recent> SavedFavorites() {
    std::lock_guard lock(g_recentsMutex);
    return LoadFavorites();
}

// Adds the target to Favorites, or removes it when it is already there.
// Returns true when the target is a favorite after the call.
bool ToggleFavorite(const std::wstring& target, bool rawQuery) {
    if (target.empty()) return false;
    std::lock_guard lock(g_recentsMutex);
    auto items = LoadFavorites();
    const auto it = std::find_if(items.begin(), items.end(), [&](Recent const& r) {
        return _wcsicmp(r.target.c_str(), target.c_str()) == 0;
    });
    bool added = false;
    if (it != items.end()) {
        items.erase(it);
    } else {
        items.insert(items.begin(), {target, rawQuery});
        if (items.size() > kMaxFavorites) items.resize(kMaxFavorites);
        added = true;
    }
    SaveRecentList(L"discordFavorites", items);
    return added;
}

void ClearFavorites() {
    std::lock_guard lock(g_recentsMutex);
    Wh_SetStringValue(L"discordFavorites", L"");
    ++g_directoryGeneration;  // refresh an open list
}

// ---- Discord directory read from Discord's window ----
bool IsDiscordSearchText(const std::wstring& text) {
    return text.size() >= 2 && (text[0] == L'd' || text[0] == L'D') && text[1] == L' ';
}

// Cleans invisible characters, non-breaking spaces and repeated spaces so
// control names such as "Nitro" or "Shop" match even when Discord decorates
// them.
std::wstring NormalizeControlName(const std::wstring& raw) {
    std::wstring out;
    out.reserve(raw.size());
    bool pendingSpace = false;
    for (wchar_t c : StripBidi(raw)) {
        // Zero-width characters are removed, not turned into spaces, so
        // "Ni<zero-width>tro" still matches "nitro".
        if (c == 0x200B || c == 0x200C || c == 0x200D || c == 0x2060 || c == 0xFEFF ||
            c == 0xFE0F)
            continue;
        if (c == 0x00A0 || c == L'\t' || c == L'\r' || c == L'\n' || c == L' ') {
            pendingSpace = true;
            continue;
        }
        if (pendingSpace && !out.empty()) out.push_back(L' ');
        pendingSpace = false;
        out.push_back(c);
    }
    return out;
}

// Rail entries that are Discord controls, not servers. "Favorites" is the
// star button that Discord added to the server rail in 2026. Shop, Nitro and
// the other nitro/store pages are controls too.
bool IsReservedServerName(const std::wstring& lowerName) {
    static const wchar_t* reserved[] = {
        L"direct messages", L"direct message", L"dms", L"dm", L"home",
        L"favorites", L"favourites", L"favorite", L"favourite",
        L"servers", L"discover", L"read all", L"mark all as read", L"mark as read",
        L"add a server", L"add server", L"create a server", L"join a server",
        L"explore discoverable servers", L"explore servers", L"explore",
        L"nitro", L"shop", L"store", L"quests", L"quest", L"library",
        L"discord shop", L"shop for nitro", L"nitro shop", L"nitro home",
        L"discord nitro", L"buy nitro", L"get nitro", L"nitro gift",
        L"nitro classic", L"nitro basic", L"nitro perks", L"send a gift",
        L"gift inventory", L"server boost", L"server boosts", L"boost a server",
        L"download apps", L"update",
        L"online", L"offline", L"idle", L"dnd", L"do not disturb", L"invisible", L"away",
    };
    static const wchar_t* bases[] = {
        L"shop", L"nitro", L"quests", L"quest", L"store", L"library", L"discover", L"discord",
    };
    static const wchar_t* suffixWords[] = {
        L"new", L"unread", L"item", L"items", L"message", L"messages", L"offer", L"offers",
        L"deal", L"deals", L"free", L"gift", L"gifts", L"sale", L"discord", L"nitro", L"shop",
        L"store", L"home", L"official", L"page", L"tab", L"perks", L"premium", L"boost",
        L"boosts", L"quest", L"quests", L"and", L"more", L"for", L"a", L"the", L"online",
        L"offline", L"idle", L"dnd", L"away", L"invisible", L"muted", L"deafened", L"classic",
        L"basic", L"buy", L"get", L"send", L"server", L"app", L"apps", L"library", L"discover",
        L"explore", L"browse", L"view", L"open", L"now", L"save", L"off", L"up", L"to",
    };
    auto clean = [](const std::wstring& value) {
        static const wchar_t* marks = L"#@!*:|,.;- \u2022\u00B7\u2013\u2014()&";
        const size_t first = value.find_first_not_of(marks);
        if (first == std::wstring::npos) return std::wstring{};
        const size_t last = value.find_last_not_of(marks);
        return value.substr(first, last - first + 1);
    };
    auto matches = [&](const std::wstring& value) {
        if (value.empty()) return false;
        for (auto const* name : reserved)
            if (value == name) return true;
        return false;
    };
    const std::wstring normalized = Lower(Trim(NormalizeControlName(lowerName)));
    if (normalized.empty()) return true;
    const std::wstring name = clean(normalized);
    if (name.empty() || matches(name)) return true;
    // A control name can carry a short state or page suffix, for example
    // "Shop New", "Nitro - Free", "Nitro & Shop", "Shop (New)",
    // "Shop, 1 new item", "Discord Nitro Gift" or "Nitro, Online". Every
    // word after the base name must be a known state word. A number alone
    // ("Nitro 64", "Store 24") or an unknown word ("Nitro Squad",
    // "Nitro, Inc.", "Shop Class") keeps the name as a real entry.
    size_t baseEnd = 0;
    while (baseEnd < name.size() && name[baseEnd] >= L'a' && name[baseEnd] <= L'z') ++baseEnd;
    const std::wstring base = name.substr(0, baseEnd);
    bool baseKnown = false;
    for (auto const* item : bases)
        if (base == item) {
            baseKnown = true;
            break;
        }
    if (!baseKnown || baseEnd >= name.size()) return false;
    const std::wstring rest = name.substr(baseEnd);
    bool sawWord = false;
    size_t start = 0;
    while (start < rest.size()) {
        while (start < rest.size() &&
               !((rest[start] >= L'a' && rest[start] <= L'z') ||
                 (rest[start] >= L'0' && rest[start] <= L'9')))
            ++start;
        if (start >= rest.size()) break;
        size_t end = start;
        while (end < rest.size() &&
               ((rest[end] >= L'a' && rest[end] <= L'z') ||
                (rest[end] >= L'0' && rest[end] <= L'9')))
            ++end;
        const std::wstring token = rest.substr(start, end - start);
        start = end;
        bool digits = true;
        for (wchar_t c : token)
            if (c < L'0' || c > L'9') {
                digits = false;
                break;
            }
        if (digits) continue;
        bool known = false;
        for (auto const* word : suffixWords)
            if (token == word) {
                known = true;
                break;
            }
        if (!known) return false;
        sawWord = true;
    }
    return sawWord;
}

// A bare count such as "4" or "99+" is an unread or mention badge that sits
// inside a server tile, not a server name.
bool IsCountText(const std::wstring& raw) {
    const std::wstring text = Trim(raw);
    if (text.empty() || text.size() > 8) return false;
    bool digit = false;
    for (wchar_t c : text) {
        if (c >= L'0' && c <= L'9') {
            digit = true;
        } else if (c == L'+' || c == L' ' || c == L'\t') {
            continue;
        } else {
            return false;
        }
    }
    return digit;
}

// True when every word in the text is a Discord state word, such as
// "Screenshare active Voice call active". At least two words are needed, so a
// server that is really called "Live" or "Voice" is kept.
bool IsStateOnlyPhrase(const std::wstring& lowerText) {
    static const wchar_t* words[] = {
        L"screenshare", L"screensharing", L"screen", L"share", L"sharing", L"active",
        L"voice", L"video", L"call", L"stream", L"streaming", L"live", L"connected",
        L"broadcasting", L"camera", L"muted", L"deafened", L"deaf", L"unread", L"new",
        L"message", L"messages", L"mention", L"mentions", L"ping", L"pings",
        L"online", L"offline", L"idle", L"dnd", L"away", L"do", L"not", L"disturb",
        L"activity", L"playing", L"listening", L"watching", L"game", L"stage",
        L"paused", L"in", L"to", L"and", L"a", L"the", L"for", L"on", L"is", L"now",
        L"soundboard",
    };
    size_t tokens = 0;
    for (size_t start = 0; start < lowerText.size();) {
        while (start < lowerText.size() && iswspace(static_cast<wint_t>(lowerText[start]))) ++start;
        if (start >= lowerText.size()) break;
        size_t end = start;
        while (end < lowerText.size() && !iswspace(static_cast<wint_t>(lowerText[end]))) ++end;
        const std::wstring token = lowerText.substr(start, end - start);
        ++tokens;
        bool digits = true;
        for (wchar_t c : token)
            if (c < L'0' || c > L'9') {
                digits = false;
                break;
            }
        if (!digits) {
            bool known = false;
            for (auto const* word : words)
                if (token == word) {
                    known = true;
                    break;
                }
            if (!known) return false;
        }
        start = end;
    }
    return tokens >= 2;
}

// Names that describe state only, such as "new", "unread" or "3 mentions".
// Unlike IsStatePart this checks a whole cleaned name, so a server that is
// really called "Live" or "Voice" is kept.
bool IsBadgeOnlyName(const std::wstring& lowerName) {
    static const wchar_t* names[] = {
        L"new", L"unread", L"unread messages", L"unread message", L"mention",
        L"mentions", L"new messages", L"new message", L"level", L"ping", L"pings",
        L"online", L"offline", L"idle", L"dnd", L"do not disturb", L"invisible", L"away",
        L"screenshare active", L"screen share active", L"voice call active",
        L"video call active", L"streaming", L"connected", L"muted", L"deafened",
        L"screen sharing",
    };
    if (IsCountText(lowerName)) return true;
    for (auto const* name : names)
        if (lowerName == name) return true;
    if (IsStateOnlyPhrase(lowerName)) return true;
    if (lowerName.empty() || lowerName[0] < L'0' || lowerName[0] > L'9') return false;
    return lowerName.find(L"unread") != std::wstring::npos ||
           lowerName.find(L"mention") != std::wstring::npos ||
           lowerName.find(L"new message") != std::wstring::npos ||
           lowerName.find(L"ping") != std::wstring::npos;
}

// True only for a whole comma-separated part that Discord uses as state text,
// such as "unread" or "3 unread messages". Substring checks on generic words
// such as "voice" or "new" would damage real server names.
bool IsStatePart(const std::wstring& raw) {
    const std::wstring part = Lower(Trim(raw));
    if (part.empty()) return true;
    static const wchar_t* exact[] = {
        L"unread", L"unread messages", L"new", L"new messages", L"mention", L"mentions",
        L"ping", L"pings", L"online", L"idle", L"offline", L"invisible", L"dnd",
        L"do not disturb", L"muted", L"active", L"live", L"voice",
    };
    for (auto const* word : exact)
        if (part == word) return true;
    if (IsStateOnlyPhrase(part)) return true;
    if (part[0] >= L'0' && part[0] <= L'9' &&
        (part.find(L"unread") != std::wstring::npos || part.find(L"mention") != std::wstring::npos ||
         part.find(L"new message") != std::wstring::npos || part.find(L"ping") != std::wstring::npos))
        return true;
    return false;
}

// Removes accessible-name state parts Discord adds to an item, such as
// "unread, " or ", 3 unread messages". Other comma-separated parts are kept.
std::wstring CleanStateParts(const std::wstring& raw) {
    const std::wstring clean = Trim(StripBidi(raw));
    if (clean.empty()) return {};
    std::vector<std::wstring> kept;
    bool removed = false;
    for (size_t start = 0;;) {
        const size_t comma = clean.find(L',', start);
        const std::wstring part = Trim(comma == std::wstring::npos
                                           ? clean.substr(start)
                                           : clean.substr(start, comma - start));
        if (!part.empty()) {
            if (IsStatePart(part)) removed = true;
            else kept.push_back(part);
        }
        if (comma == std::wstring::npos) break;
        start = comma + 1;
    }
    if (!removed) return clean;
    std::wstring out;
    for (auto const& part : kept) {
        if (!out.empty()) out += L", ";
        out += part;
    }
    return Trim(out);
}

// "Unread messages (Server)" and "3 mentions (Server)" wrap the real name.
// Unwrap only when the text before the bracket is state text, so a name such
// as "The Unread (EU)" stays unchanged.
std::wstring UnwrapStateName(const std::wstring& clean, bool& unwrapped) {
    unwrapped = false;
    const size_t open = clean.find(L'(');
    if (open == std::wstring::npos || open == 0 || clean.back() != L')') return clean;
    const std::wstring prefix = Lower(Trim(clean.substr(0, open)));
    const std::wstring inner = Trim(clean.substr(open + 1, clean.size() - open - 2));
    auto starts = [&](const wchar_t* text) { return prefix.rfind(text, 0) == 0; };
    auto ends = [&](const wchar_t* text) {
        const size_t length = wcslen(text);
        return prefix.size() >= length &&
               prefix.compare(prefix.size() - length, length, text) == 0;
    };
    const bool statePrefix = starts(L"unread") || starts(L"new message") ||
                             ends(L"new message") || ends(L"new messages") ||
                             ends(L"mention") || ends(L"mentions") ||
                             ends(L"ping") || ends(L"pings");
    if (inner.empty() || !statePrefix) return clean;
    unwrapped = true;
    return inner;
}

std::wstring CleanServerName(std::wstring name) {
    const std::wstring raw = Trim(StripBidi(name));
    std::wstring clean = CleanStateParts(raw);
    bool unwrapped = false;
    if (!clean.empty()) {
        clean = UnwrapStateName(clean, unwrapped);
        if (unwrapped) clean = CleanStateParts(clean);
    } else {
        // CleanStateParts drops the whole text when it starts with a count
        // ("3 mentions (Server)"). Try the wrapper on the raw name then.
        clean = UnwrapStateName(raw, unwrapped);
        if (!unwrapped) return {};
        clean = CleanStateParts(clean);
    }
    // "Server (4 unread)" / "Server (3 mentions)": state in a trailing bracket.
    const size_t trailing = clean.rfind(L'(');
    if (trailing != std::wstring::npos && trailing > 0 && clean.back() == L')') {
        const std::wstring inner = Lower(Trim(clean.substr(trailing + 1, clean.size() - trailing - 2)));
        if (inner.find(L"unread") != std::wstring::npos ||
            inner.find(L"mention") != std::wstring::npos ||
            inner.find(L"new message") != std::wstring::npos ||
            inner.find(L"ping") != std::wstring::npos)
            clean = Trim(clean.substr(0, trailing));
    }
    return Trim(clean);
}

bool IsReservedDmUiName(const std::wstring& lowerName) {
    static const wchar_t* names[] = {
        L"friends",          L"nitro",            L"shop",             L"favorites",
        L"favourites",       L"store",            L"quests",
        L"message requests", L"message request", L"spam", L"add a friend",
        L"find or start a conversation",         L"direct messages",
        L"direct message",   L"group message",    L"group dm",
        L"group dms",        L"new group dm",     L"create dm",
        L"new dm",           L"start a dm",       L"online",
        L"offline",          L"all",              L"pending",
        L"blocked",
    };
    for (auto const* name : names)
        if (lowerName == name) return true;
    return IsReservedServerName(lowerName);
}

// Single check for reserved control labels, used by recents, the cached
// directory, the companion directory and the rail. When directMessage is true
// it also checks DM-only control names such as Friends, Spam and Pending.
// Guild names from discord-guilds.txt come from Discord itself and skip this
// check.
bool IsReservedEntryLabel(const std::wstring& rawLabel, bool directMessage) {
    const std::wstring value = Trim(StripBidi(rawLabel));
    if (value.empty()) return true;
    if (directMessage && IsReservedDmUiName(Lower(value))) return true;
    if (IsReservedServerName(Lower(value))) return true;
    const std::wstring cleaned = CleanServerName(value);
    if (cleaned.empty()) return false;
    if (directMessage && IsReservedDmUiName(Lower(cleaned))) return true;
    return IsReservedServerName(Lower(cleaned));
}

// Reads the user name from a Discord direct-message link label, for example
// "Crow (direct message), Online", "Doe, Jane (direct message), Online",
// "Crow, direct message, Online" or "Direct message with Crow". Group
// messages return an empty string: an @name Quick Switcher query opens a
// one-to-one DM, not a group. English Discord labels are recognized.
std::wstring ParseDmName(const std::wstring& raw) {
    const std::wstring clean = Trim(StripBidi(raw));
    if (clean.empty()) return {};
    const std::wstring lower = Lower(clean);
    if (lower.find(L"group message") != std::wstring::npos ||
        lower.find(L"group dm") != std::wstring::npos)
        return {};
    size_t marker = lower.find(L"direct message");
    if (marker == std::wstring::npos) return {};
    if (marker + 14 < lower.size() && lower[marker + 14] == L's') return {};  // "Direct Messages"
    std::wstring name;
    auto trimPrefix = [](std::wstring value) {
        while (!value.empty()) {
            const wchar_t c = value.back();
            if (c == L'(' || c == L'-' || c == L'\u2013' || c == L'\u2014' || c == L':' ||
                c == L',' || c == L' ' || c == L'\t')
                value.pop_back();
            else
                break;
        }
        return value;
    };
    if (marker > 0) name = trimPrefix(CleanStateParts(clean.substr(0, marker)));
    if (name.empty()) {
        std::wstring rest = clean.substr(marker + 14);
        rest = Trim(rest);
        while (!rest.empty() && (rest[0] == L'(' || rest[0] == L'-' || rest[0] == L':' ||
                                 rest[0] == L',' || rest[0] == L' ' || rest[0] == L'\t'))
            rest.erase(0, 1);
        const std::wstring lowerRest = Lower(rest);
        if (lowerRest.rfind(L"with ", 0) == 0) rest.erase(0, 5);
        name = CleanStateParts(rest);
    }
    if (!name.empty() && name[0] == L'@') name.erase(0, 1);
    name = Trim(name);
    if (name.empty()) return {};
    if (IsReservedDmUiName(Lower(name))) return {};
    return name;
}

// Cached servers and direct messages, stored as "S\t<server>" or
// "D\t<user>" lines under the discordAutoDirectory key. The cache lives in
// memory after the first read, so FindResults does not touch local storage
// for every keystroke.
void EnsureAutoDirectoryLoadedLocked() {
    if (g_autoDirectoryLoaded) return;
    g_autoDirectoryLoaded = true;
    std::vector<wchar_t> buffer(65536, L'\0');
    Wh_GetStringValue(L"discordAutoDirectory", buffer.data(), buffer.size());
    const std::wstring saved = buffer.data();
    for (size_t start = 0; start < saved.size();) {
        size_t end = saved.find(L'\n', start);
        if (end == std::wstring::npos) end = saved.size();
        std::wstring line = saved.substr(start, end - start);
        start = end + 1;
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (line.size() < 3 || line[1] != L'\t') continue;
        DWORD kind = 0;
        if (line[0] == L'S') kind = kKindServer;
        else if (line[0] == L'D') kind = kKindDirectMessage;
        if (!kind) continue;
        std::wstring name = Trim(line.substr(2));
        if (kind == kKindServer) name = CleanServerName(name);
        if (name.empty()) continue;
        const std::wstring lower = Lower(name);
        if (IsReservedEntryLabel(name, kind == kKindDirectMessage) || IsBadgeOnlyName(lower))
            continue;
        if (g_autoDirectory.size() >= kMaxAutoEntries) break;
        g_autoDirectory.push_back({std::move(name), kind});
    }
}

void SaveAutoDirectoryLocked() {
    std::wstring value;
    for (auto const& entry : g_autoDirectory) {
        value += entry.kind == kKindServer ? L"S\t" : L"D\t";
        value += entry.name;
        value += L'\n';
    }
    Wh_SetStringValue(L"discordAutoDirectory", value.c_str());
}

std::vector<AutoEntry> AutoDirectorySnapshot() {
    std::lock_guard lock(g_directoryMutex);
    EnsureAutoDirectoryLoadedLocked();
    return g_autoDirectory;
}

void UpdateAutoDirectory(bool gotServers, const std::vector<std::wstring>& servers,
                         bool gotDms, const std::vector<std::wstring>& dms) {
    if (!gotServers && !gotDms) return;
    std::lock_guard lock(g_directoryMutex);
    EnsureAutoDirectoryLoadedLocked();
    std::vector<AutoEntry> next;
    if (gotServers && !servers.empty()) {
        for (auto const& name : servers) {
            if (name.empty() || IsReservedEntryLabel(name, false)) continue;
            next.push_back({name, kKindServer});
            if (next.size() >= kMaxAutoEntries) break;
        }
    } else {
        for (auto const& old : g_autoDirectory)
            if (old.kind == kKindServer) next.push_back(old);
    }
    // Direct messages are combined with earlier scans. Discord can render
    // only part of a long DM list, and an old DM target still works. New DMs
    // go before old ones so the cache limit drops the oldest DMs first.
    auto addDmUnique = [&](const std::wstring& name) {
        if (IsReservedEntryLabel(name, true)) return;
        for (auto const& old : next) {
            if (old.kind == kKindDirectMessage && _wcsicmp(old.name.c_str(), name.c_str()) == 0)
                return;
        }
        next.push_back({name, kKindDirectMessage});
    };
    if (gotDms) {
        for (auto const& name : dms) addDmUnique(name);
    }
    for (auto const& old : g_autoDirectory)
        if (old.kind == kKindDirectMessage) addDmUnique(old.name);
    if (next.size() > kMaxAutoEntries) next.resize(kMaxAutoEntries);
    bool same = next.size() == g_autoDirectory.size();
    if (same) {
        for (size_t i = 0; i < next.size(); ++i) {
            if (next[i].kind != g_autoDirectory[i].kind ||
                _wcsicmp(next[i].name.c_str(), g_autoDirectory[i].name.c_str()) != 0) {
                same = false;
                break;
            }
        }
    }
    if (same) return;
    g_autoDirectory = std::move(next);
    SaveAutoDirectoryLocked();
    ++g_directoryGeneration;
    Wh_Log(L"directory updated: %zu entries", g_autoDirectory.size());
}

void ClearRecents() {
    std::lock_guard lock(g_recentsMutex);
    Wh_SetStringValue(L"discordRecentTargets", L"");
    ++g_directoryGeneration;  // refresh an open list
}

// Clears the saved servers and DMs and asks the UI to rebuild its list.
void ClearSavedDirectory() {
    std::lock_guard lock(g_directoryMutex);
    g_autoDirectory.clear();
    g_autoDirectoryLoaded = true;
    Wh_SetStringValue(L"discordAutoDirectory", L"");
    ++g_directoryGeneration;
    g_lastScanTick.store(0);
    g_lastDmRefreshAt.store(0);
    g_lastScanHadEntries.store(false);
    Wh_Log(L"history cleared: saved servers and DMs");
}

// Packs the "Heading order" setting into four 4-bit fields (first heading in
// the lowest nibble). Names: favorites (also favourite, favourites, fav),
// recents (recent), servers (server), dms (dm, direct messages, direct
// message). A group that is left out goes last in the default order.
int ParseHeadingOrder(const std::wstring& text) {
    struct Alias {
        const wchar_t* name;
        int id;
    };
    static constexpr Alias kAliases[] = {
        {L"favorites", 0}, {L"favorite", 0}, {L"favourites", 0}, {L"favourite", 0},
        {L"favs", 0},      {L"fav", 0},
        {L"recents", 1},   {L"recent", 1},
        {L"servers", 2},   {L"server", 2},
        {L"dms", 3},       {L"dm", 3},
    };
    bool used[4]{};
    int packed = 0, pos = 0;
    auto addToken = [&](std::wstring token) {
        if (token.empty() || pos >= 4) return;
        const std::wstring lower = Lower(std::move(token));
        for (auto const& alias : kAliases) {
            if (lower != alias.name) continue;
            if (!used[alias.id]) {
                used[alias.id] = true;
                packed |= alias.id << (pos * 4);
                ++pos;
            }
            return;
        }
    };
    // Split on commas, semicolons, pipes, and whitespace. "direct messages"
    // and "direct message" stay one name and mean dms.
    std::vector<std::wstring> tokens;
    std::wstring current;
    auto flush = [&]() {
        if (!current.empty()) {
            tokens.push_back(std::move(current));
            current.clear();
        }
    };
    for (wchar_t ch : text) {
        if (ch == L',' || ch == L';' || ch == L'|' || ch == L' ' || ch == L'\t' ||
            ch == L'\r' || ch == L'\n')
            flush();
        else
            current.push_back(ch);
    }
    flush();
    for (size_t i = 0; i < tokens.size(); ++i) {
        std::wstring token = tokens[i];
        if (Lower(token) == L"direct" && i + 1 < tokens.size()) {
            const std::wstring next = Lower(tokens[i + 1]);
            if (next == L"messages" || next == L"message") {
                token = L"dms";
                ++i;
            }
        }
        addToken(std::move(token));
    }
    for (int id = 0; id < 4 && pos < 4; ++id) {
        if (used[id]) continue;
        packed |= id << (pos * 4);
        ++pos;
    }
    return packed;
}

// Reads a string setting and returns the index of the matching choice, or 0
// when the value is empty or unknown.
int ReadChoiceSetting(const wchar_t* key, std::initializer_list<const wchar_t*> choices) {
    PCWSTR value = Wh_GetStringSetting(key);
    int result = 0;
    if (value) {
        int index = 0;
        for (const wchar_t* choice : choices) {
            if (!_wcsicmp(value, choice)) {
                result = index;
                break;
            }
            ++index;
        }
    }
    Wh_FreeStringSetting(value);
    return result;
}

void LoadSettings() {
    // 0 means the setting is missing: use the default interval.
    const int rawMinutes = Wh_GetIntSetting(L"grabMinutes");
    const int minutes = std::clamp(rawMinutes == 0 ? kDefaultGrabMinutes : rawMinutes, 1, 1440);
    g_grabIntervalMs.store(static_cast<ULONGLONG>(minutes) * 60ULL * 1000ULL);
    const int searchMode =
        ReadChoiceSetting(L"searchFor", {L"both", L"servers", L"dms", L"recents"});
    g_searchMode.store(searchMode);
    const int orderMode = ReadChoiceSetting(L"orderBy", {L"match", L"az", L"za"});
    g_orderMode.store(orderMode);
    PCWSTR heading = Wh_GetStringSetting(L"headingOrder");
    const int headingOrder = ParseHeadingOrder(heading ? std::wstring(heading) : std::wstring());
    Wh_FreeStringSetting(heading);
    g_headingOrder.store(headingOrder);
    const int recentLimit =
        std::clamp(Wh_GetIntSetting(L"recentCount"), 0, static_cast<int>(kMaxRecentSaved));
    g_recentLimit.store(recentLimit);

    // A clear box runs its action once, when it changes from unticked to
    // ticked. Remember the new state so a still-ticked box does not run again.
    auto runClearOnce = [](bool checked, bool& applied) {
        const bool run = checked && !applied;
        applied = checked;
        return run;
    };
    if (runClearOnce(Wh_GetIntSetting(L"clearRecents") != 0, g_clearRecentsApplied)) {
        ClearRecents();
        Wh_Log(L"history cleared: recent destinations");
    }
    if (runClearOnce(Wh_GetIntSetting(L"clearFavorites") != 0, g_clearFavoritesApplied)) {
        ClearFavorites();
        Wh_Log(L"history cleared: favourites");
    }
    if (runClearOnce(Wh_GetIntSetting(L"clearCache") != 0, g_clearCacheApplied))
        ClearSavedDirectory();
    if (runClearOnce(Wh_GetIntSetting(L"clearAll") != 0, g_clearAllApplied)) {
        ClearRecents();
        ClearFavorites();
        ClearSavedDirectory();
    }
    ++g_directoryGeneration;  // an open list picks up settings changes at once
    Wh_Log(L"settings: grab every %d min, searchFor=%d, recents=%d, order=%d, headings=0x%X",
           minutes, searchMode, recentLimit, orderMode, headingOrder);
}

// ---- Destinations ----
const wchar_t* KindSubtitle(DWORD kind) {
    // Channels are rejected before this is called.
    return kind == kKindDirectMessage ? L"Discord \u2022 Direct Message"
                                      : L"Discord \u2022 Server";
}

std::wstring DisplayTarget(const std::wstring& target) {
    // Server targets start with '*', DM targets with '@'.
    if (!target.empty() && (target[0] == L'*' || target[0] == L'@')) return target.substr(1);
    return target;
}

int MatchRank(const std::wstring& text, const std::wstring& needle) {
    if (needle.empty()) return 0;
    const std::wstring lower = Lower(text);
    const size_t pos = lower.find(needle);
    if (pos == std::wstring::npos) return -1;
    if (pos == 0) return 0;
    const wchar_t before = lower[pos - 1];
    if (before == L' ' || before == L'\t' || before == L'#' || before == L'@' || before == L'!' ||
        before == L'*' || before == L'-' || before == L'_')
        return 1;
    return 2;
}

int EntryRank(const std::wstring& label, const std::wstring& target, const std::wstring& needle) {
    const int labelRank = MatchRank(label, needle);
    const int targetRank = MatchRank(target, needle);
    if (labelRank < 0 && targetRank < 0) return -1;
    if (labelRank < 0) return 3 + targetRank;
    if (targetRank < 0) return labelRank;
    return std::min(labelRank, targetRank + 1);
}

// Splits the guild list text into server names: one name per line, blank lines
// and lines that start with '#' are skipped, duplicates are removed. The names
// come from Discord itself, so they are only trimmed (state cleaning and the
// reserved-control filter do not apply).
std::vector<std::wstring> ParseGuildList(const std::wstring& text) {
    std::vector<std::wstring> names;
    for (size_t start = 0; start < text.size();) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = Trim(text.substr(start, end - start));
        start = end + 1;
        if (!line.empty() && line[0] == L'\uFEFF') line = Trim(line.substr(1));
        if (line.empty() || line[0] == L'#') continue;
        bool seen = false;
        for (auto const& old : names)
            if (_wcsicmp(old.c_str(), line.c_str()) == 0) {
                seen = true;
                break;
            }
        if (!seen) names.push_back(line);
    }
    return names;
}

// Reads the server list written by the official OAuth2 sign-in app:
// <mod storage>\discord-guilds.txt, one server name per line. The parser
// accepts UTF-8 (with or without a byte order mark) and UTF-16 little endian
// with a byte order mark.
std::vector<std::wstring> ReadGuildListFile() {
    wchar_t storage[1024]{};
    const size_t len = Wh_GetModStoragePath(storage, ARRAYSIZE(storage));
    if (len == 0 || len >= ARRAYSIZE(storage)) return {};
    std::wstring path(storage, len);
    if (path.back() != L'\\' && path.back() != L'/') path += L'\\';
    path += kGuildListFile;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return {};
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 || size.QuadPart > 262144) {
        CloseHandle(file);
        return {};
    }
    std::string bytes(static_cast<size_t>(size.QuadPart), '\0');
    DWORD read = 0;
    const BOOL ok = ReadFile(file, bytes.data(), static_cast<DWORD>(bytes.size()), &read, nullptr);
    CloseHandle(file);
    if (!ok || read == 0) return {};
    bytes.resize(read);
    std::wstring text;
    if (bytes.size() >= 3 && static_cast<unsigned char>(bytes[0]) == 0xEF &&
        static_cast<unsigned char>(bytes[1]) == 0xBB && static_cast<unsigned char>(bytes[2]) == 0xBF) {
        text = winrt::to_hstring(std::string_view(bytes).substr(3)).c_str();
    } else if (bytes.size() >= 2 && static_cast<unsigned char>(bytes[0]) == 0xFF &&
               static_cast<unsigned char>(bytes[1]) == 0xFE) {
        const size_t chars = (bytes.size() - 2) / 2;
        text.resize(chars);
        if (chars) memcpy(text.data(), bytes.data() + 2, chars * 2);
    } else {
        text = winrt::to_hstring(std::string_view(bytes)).c_str();
    }
    return ParseGuildList(text);
}

std::vector<Result> FindResults(const std::wstring& query) {
    std::vector<Result> results;
    const std::wstring needle = Lower(query);
    // Search filter setting: 0 = servers and DMs, 1 = servers only, 2 = DMs only,
    // 3 = recents only. Recents only shows recents and does not fetch or show
    // servers and DMs.
    const int searchMode = g_searchMode.load();
    const bool recentsOnly = searchMode == 3;
    const bool allowServers = searchMode == 0 || searchMode == 1;
    const bool allowDms = searchMode == 0 || searchMode == 2;
    auto hasTarget = [](std::vector<Result> const& rows, const std::wstring& target) {
        for (auto const& row : rows)
            if (_wcsicmp(row.target.c_str(), target.c_str()) == 0) return true;
        return false;
    };
    auto add = [&](Result r) {
        if (hasTarget(results, r.target)) return;
        results.push_back(std::move(r));
    };
    auto logSkipped = [](const wchar_t* source, const std::wstring& label) {
        static std::atomic<int> logs{0};
        if (logs.fetch_add(1) < 20)
            Wh_Log(L"directory: skipped reserved entry from %s: '%s'", source, label.c_str());
    };
    // Saved rows (favorites and recents) must be server or DM targets that
    // the search filter allows. Old channel targets ('#', '!', 'Server
    // #channel') are skipped.
    auto savedTargetAllowed = [&](const Recent& r) {
        if (r.target.empty() || EntryRank(r.target, r.target, needle) < 0) return false;
        if (!r.rawQuery) {
            if (r.target[0] != L'*' && r.target[0] != L'@') return false;
            if (!recentsOnly && r.target[0] == L'*' && !allowServers) return false;
            if (!recentsOnly && r.target[0] == L'@' && !allowDms) return false;
        }
        return true;
    };
    std::vector<Result> favoriteRows;
    auto addFavorite = [&](const Recent& r) {
        if (!savedTargetAllowed(r)) return;
        const bool server = !r.rawQuery && r.target[0] == L'*';
        const bool dm = !r.rawQuery && r.target[0] == L'@';
        for (auto const& old : favoriteRows)
            if (_wcsicmp(old.target.c_str(), r.target.c_str()) == 0) return;
        const std::wstring shown = r.rawQuery ? r.target : DisplayTarget(r.target);
        favoriteRows.push_back({shown,
                                server ? L"Discord \u2022 Server"
                                       : (dm ? L"Discord \u2022 Direct Message"
                                             : L"Discord \u2022 Quick Switcher"),
                                r.target, r.rawQuery});
    };
    for (auto const& r : SavedFavorites()) addFavorite(r);

    const int recentLimit = g_recentLimit.load();
    std::vector<Result> recentRows;
    auto addRecent = [&](const Recent& r) {
        if (!savedTargetAllowed(r)) return;
        for (auto const& old : recentRows)
            if (_wcsicmp(old.target.c_str(), r.target.c_str()) == 0) return;
        if (static_cast<int>(recentRows.size()) >= recentLimit) return;
        const std::wstring shown = DisplayTarget(r.target);
        recentRows.push_back({shown, L"Discord \u2022 Recent destination", r.target, r.rawQuery});
    };
    for (auto const& r : SavedRecents()) addRecent(r);

    struct Ranked {
        Result result;
        int rank;
        bool dm;
    };
    std::vector<Ranked> ranked;
    auto addEntry = [&](const std::wstring& label, std::wstring target, DWORD kind,
                        bool filterReserved) {
        if (label.empty() || target.empty()) return;
        // Servers and direct messages only. Channels are not listed.
        if (kind != kKindServer && kind != kKindDirectMessage) return;
        if (kind == kKindServer && !allowServers) return;
        if (kind == kKindDirectMessage && !allowDms) return;
        const bool dm = kind == kKindDirectMessage;
        if (filterReserved && IsReservedEntryLabel(label, dm)) {
            logSkipped(dm ? L"direct messages" : L"servers", label);
            return;
        }
        if (dm) {
            if (target[0] != L'@') target.insert(0, 1, L'@');
        } else if (target[0] != L'*') {
            target.insert(0, 1, L'*');
        }
        const int rank = EntryRank(label, target, needle);
        if (rank < 0) return;
        ranked.push_back({{label, KindSubtitle(kind), std::move(target), false, false}, rank, dm});
    };
    if (!recentsOnly) {
        // Servers and direct messages read from the Discord window.
        for (auto const& entry : AutoDirectorySnapshot()) {
            const std::wstring target =
                entry.kind == kKindServer ? L"*" + entry.name : L"@" + entry.name;
            addEntry(entry.name, target, entry.kind, true);
        }
        // Servers from the official OAuth2 sign-in list (one name per line).
        // These names come from Discord itself, so the reserved-control filter
        // is skipped.
        for (auto const& name : ReadGuildListFile())
            addEntry(name, L"*" + name, kKindServer, false);
    }

    // Shared directory from the companion mod. Server and DM rows are kept;
    // channel rows are skipped.
    struct SharedRow {
        std::wstring label, target;
        DWORD kind;
    };
    std::vector<SharedRow> sharedRows;
    std::vector<Recent> sharedRecents;
    HANDLE mutex = OpenMutexW(SYNCHRONIZE | MUTEX_MODIFY_STATE, FALSE, L"Local\\WindhawkDiscordDirectoryLock");
    HANDLE map = OpenFileMappingW(FILE_MAP_READ, FALSE, L"Local\\WindhawkDiscordDirectoryV1");
    auto* shared = map ? static_cast<const SharedDirectory*>(
                             MapViewOfFile(map, FILE_MAP_READ, 0, 0, sizeof(SharedDirectory)))
                       : nullptr;
    if (mutex && shared) {
        const DWORD wait = WaitForSingleObject(mutex, 20);
        if (wait == WAIT_OBJECT_0 || wait == WAIT_ABANDONED) {
            if (shared->signature == kSignature) {
                for (DWORD i = 0; i < std::min(shared->recentCount, kRecentCapacity); ++i)
                    sharedRecents.push_back(
                        {std::wstring(shared->recents[i], wcsnlen(shared->recents[i], 128)), false});
                for (DWORD i = 0; i < std::min(shared->count, kCapacity); ++i) {
                    auto const& e = shared->entries[i];
                    std::wstring label(e.label, wcsnlen(e.label, 96));
                    std::wstring target(e.target, wcsnlen(e.target, 128));
                    if (label.empty() || target.empty()) continue;
                    if (e.kind != kKindServer && e.kind != kKindDirectMessage) continue;
                    sharedRows.push_back({std::move(label), std::move(target), e.kind});
                }
            }
            ReleaseMutex(mutex);
        }
    }
    if (shared) UnmapViewOfFile(shared);
    if (map) CloseHandle(map);
    if (mutex) CloseHandle(mutex);
    for (auto& r : sharedRecents) {
        // Companion recents hold channel ("Server #channel"), direct message
        // ("@user") and server targets. Keep server and DM targets only.
        if (r.target.empty() || r.target[0] == L'#' || r.target[0] == L'!') continue;
        if (r.target[0] == L'@') {
            addRecent(r);
            continue;
        }
        if (r.target[0] != L'*' && (r.target.find(L" #") != std::wstring::npos ||
                                    r.target.find(L" !") != std::wstring::npos))
            continue;
        if (r.target[0] != L'*') r.target.insert(0, 1, L'*');
        addRecent(r);
    }
    if (!recentsOnly)
        for (auto const& row : sharedRows) addEntry(row.label, row.target, row.kind, true);

    std::stable_sort(ranked.begin(), ranked.end(),
                     [](Ranked const& a, Ranked const& b) { return a.rank < b.rank; });
    // Rows go under Favorites, Recents, Servers and Direct Messages headings.
    // A heading shows only when its group has rows. The raw-query fallback
    // stays last, with no heading.
    std::vector<Result> serverRows, dmRows;
    for (auto& item : ranked) (item.dm ? dmRows : serverRows).push_back(std::move(item.result));
    // Row order setting: 0 = best match (groups keep their saved order for
    // favorites and recents; servers and DMs are sorted by match), 1 = A to Z,
    // 2 = Z to A. Alphabetical order applies inside every group.
    const int order = g_orderMode.load();
    if (order != 0) {
        auto byTitle = [order](Result const& a, Result const& b) {
            const int c = _wcsicmp(a.title.c_str(), b.title.c_str());
            return order == 1 ? c < 0 : c > 0;
        };
        std::stable_sort(favoriteRows.begin(), favoriteRows.end(), byTitle);
        std::stable_sort(recentRows.begin(), recentRows.end(), byTitle);
        std::stable_sort(serverRows.begin(), serverRows.end(), byTitle);
        std::stable_sort(dmRows.begin(), dmRows.end(), byTitle);
    }
    // Duplicates resolve by kind, not by heading order: a favorite shows only
    // under Favorites, and a recent shows before a server or DM row of the
    // same target, whatever order the headings are in.
    std::erase_if(recentRows, [&](Result const& r) { return hasTarget(favoriteRows, r.target); });
    std::erase_if(serverRows, [&](Result const& r) {
        return hasTarget(favoriteRows, r.target) || hasTarget(recentRows, r.target);
    });
    std::erase_if(dmRows, [&](Result const& r) {
        return hasTarget(favoriteRows, r.target) || hasTarget(recentRows, r.target);
    });
    auto addSection = [&](const wchar_t* heading, std::vector<Result>& rows) {
        if (rows.empty()) return;
        Result label;
        label.title = heading;
        label.heading = true;
        results.push_back(std::move(label));
        for (auto& row : rows) add(std::move(row));
    };
    std::vector<Result>* groups[4] = {&favoriteRows, &recentRows, &serverRows, &dmRows};
    const wchar_t* headings[4] = {L"Favorites", L"Recents", L"Servers", L"Direct Messages"};
    const int headingOrder = g_headingOrder.load();
    for (int pos = 0; pos < 4; ++pos) {
        const int id = (headingOrder >> (pos * 4)) & 0xF;
        if (id >= 0 && id < 4) addSection(headings[id], *groups[id]);
    }

    if (results.empty() && !query.empty() && !recentsOnly)
        results.push_back({L"Search Discord for \"" + query + L"\"",
                           L"Discord Quick Switcher \u2022 Press Enter to open", query, true});
    return results;
}

// ---- Discord window ----
bool IsDiscordWindow(HWND hwnd) {
    DWORD pid = 0;
    if (!hwnd || !IsWindowVisible(hwnd) || !GetWindowThreadProcessId(hwnd, &pid)) return false;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;
    wchar_t path[MAX_PATH]{};
    DWORD size = MAX_PATH;
    const bool ok = QueryFullProcessImageNameW(process, 0, path, &size);
    CloseHandle(process);
    if (!ok) return false;
    const wchar_t* slash = wcsrchr(path, L'\\');
    const wchar_t* name = slash ? slash + 1 : path;
    return !_wcsicmp(name, L"Discord.exe") || !_wcsicmp(name, L"DiscordPTB.exe") ||
           !_wcsicmp(name, L"DiscordCanary.exe");
}

struct FindDiscordContext {
    HWND best{};
    long long bestScore = -1;
};

// The main window is the largest Discord window. A pop-out call or stream
// window is smaller.
BOOL CALLBACK FindDiscord(HWND hwnd, LPARAM param) {
    auto* ctx = reinterpret_cast<FindDiscordContext*>(param);
    if (!GetWindowTextLengthW(hwnd) || !IsDiscordWindow(hwnd)) return TRUE;
    long long score = 0;
    if (IsIconic(hwnd)) {
        score = 1LL << 60;
    } else {
        RECT rect{};
        if (GetWindowRect(hwnd, &rect)) {
            const long long width = std::max<long long>(0, rect.right - rect.left);
            const long long height = std::max<long long>(0, rect.bottom - rect.top);
            score = width * height;
        }
    }
    if (score > ctx->bestScore) {
        ctx->bestScore = score;
        ctx->best = hwnd;
    }
    return TRUE;
}

HWND FindDiscordWindow() {
    FindDiscordContext ctx;
    EnumWindows(FindDiscord, reinterpret_cast<LPARAM>(&ctx));
    return ctx.best;
}

// ---- Keyboard input ----
bool SendKeys(INPUT const* inputs, UINT count) {
    return SendInput(count, const_cast<INPUT*>(inputs), sizeof(INPUT)) == count;
}

bool TapKey(WORD key) {
    INPUT in[2]{};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = in[1].ki.wVk = key;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    return SendKeys(in, 2);
}

bool CtrlK() {
    INPUT in[4]{};
    for (auto& i : in) i.type = INPUT_KEYBOARD;
    in[0].ki.wVk = VK_CONTROL;
    in[1].ki.wVk = 'K';
    in[2].ki.wVk = 'K';
    in[2].ki.dwFlags = KEYEVENTF_KEYUP;
    in[3].ki.wVk = VK_CONTROL;
    in[3].ki.dwFlags = KEYEVENTF_KEYUP;
    return SendKeys(in, 4);
}

// ---- UI Automation used to check Discord's Quick Switcher ----
struct ComScope {
    bool initialized = false;
    ComScope() {
        const HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        initialized = SUCCEEDED(hr);
    }
    ~ComScope() {
        if (initialized) CoUninitialize();
    }
};

struct Switcher {
    HWND discord{};
    winrt::com_ptr<IUIAutomation> uia;
    winrt::com_ptr<IUIAutomationElement> root;
    winrt::com_ptr<IUIAutomationCondition> listItems;
};

bool DiscordForeground(Switcher const& s) {
    return s.discord && GetForegroundWindow() == s.discord;
}

std::wstring ElementName(IUIAutomationElement* element) {
    BSTR value = nullptr;
    return element && SUCCEEDED(element->get_CurrentName(&value)) ? TakeBstr(value) : std::wstring{};
}

std::wstring ElementAutomationId(IUIAutomationElement* element) {
    BSTR value = nullptr;
    return element && SUCCEEDED(element->get_CurrentAutomationId(&value)) ? TakeBstr(value) : std::wstring{};
}

CONTROLTYPEID ElementType(IUIAutomationElement* element) {
    CONTROLTYPEID type = 0;
    return element && SUCCEEDED(element->get_CurrentControlType(&type)) ? type : 0;
}

bool FocusedElement(Switcher const& s, winrt::com_ptr<IUIAutomationElement>& element) {
    element = nullptr;
    return s.uia && SUCCEEDED(s.uia->GetFocusedElement(element.put())) && element;
}

bool SetupSwitcher(Switcher& s, HWND discord) {
    s.discord = discord;
    const HRESULT created = CoCreateInstance(CLSID_CUIAutomation8, nullptr, CLSCTX_INPROC_SERVER,
                                             IID_IUIAutomation, s.uia.put_void());
    if (FAILED(created) || !s.uia) {
        Wh_Log(L"UI Automation is unavailable: %08X", static_cast<unsigned>(created));
        return false;
    }
    const HRESULT rootHr = s.uia->ElementFromHandle(discord, s.root.put());
    if (FAILED(rootHr) || !s.root) {
        Wh_Log(L"could not read the Discord window: %08X", static_cast<unsigned>(rootHr));
        return false;
    }
    VARIANT value;
    VariantInit(&value);
    value.vt = VT_I4;
    value.lVal = UIA_ListItemControlTypeId;
    const HRESULT conditionHr =
        s.uia->CreatePropertyCondition(UIA_ControlTypePropertyId, value, s.listItems.put());
    if (FAILED(conditionHr) || !s.listItems) {
        Wh_Log(L"could not create the UI Automation condition: %08X", static_cast<unsigned>(conditionHr));
        return false;
    }
    return true;
}

struct SwitcherItem {
    std::wstring id, name;
};

// The Quick Switcher lists results with automation ids like
// "quick-switcher-...-item-...". Returns a signature of the visible results
// (their names, in order) so the caller can tell when the list has settled.
std::wstring SwitcherResults(Switcher const& s, std::vector<SwitcherItem>* results = nullptr) {
    std::wstring signature;
    if (!s.root || !s.listItems) return signature;
    winrt::com_ptr<IUIAutomationElementArray> items;
    if (FAILED(s.root->FindAll(TreeScope_Descendants, s.listItems.get(), items.put())) || !items)
        return signature;
    int count = 0;
    if (FAILED(items->get_Length(&count))) return signature;
    for (int i = 0; i < count; ++i) {
        winrt::com_ptr<IUIAutomationElement> item;
        if (FAILED(items->GetElement(i, item.put())) || !item) continue;
        const std::wstring id = ElementAutomationId(item.get());
        if (id.rfind(L"quick-switcher-", 0) != 0 || id.find(L"-item-") == std::wstring::npos) continue;
        const std::wstring name = ElementName(item.get());
        if (results) results->push_back({id, name});
        signature += name;
        signature.push_back(L'\n');
    }
    return signature;
}

// ---- Discord window directory (servers) ----
// The window scan uses UI Automation only. It does not read tokens or call
// the Discord API.
constexpr PROPERTYID kAriaRolePropertyId = 30101;

std::wstring ElementRole(IUIAutomationElement* element) {
    VARIANT value;
    VariantInit(&value);
    std::wstring role;
    if (element && SUCCEEDED(element->GetCurrentPropertyValue(kAriaRolePropertyId, &value)) &&
        value.vt == VT_BSTR && value.bstrVal)
        role = value.bstrVal;
    VariantClear(&value);
    return role;
}

winrt::com_ptr<IUIAutomationCondition> RoleCondition(Switcher const& s, const wchar_t* role) {
    winrt::com_ptr<IUIAutomationCondition> condition;
    if (!s.uia) return condition;
    VARIANT value;
    VariantInit(&value);
    value.vt = VT_BSTR;
    value.bstrVal = SysAllocString(role);
    if (!value.bstrVal) return condition;
    s.uia->CreatePropertyConditionEx(kAriaRolePropertyId, value,
                                     PropertyConditionFlags_IgnoreCase, condition.put());
    VariantClear(&value);
    return condition;
}

winrt::com_ptr<IUIAutomationCondition> ControlTypeCondition(Switcher const& s, CONTROLTYPEID type) {
    winrt::com_ptr<IUIAutomationCondition> condition;
    if (!s.uia) return condition;
    VARIANT value;
    VariantInit(&value);
    value.vt = VT_I4;
    value.lVal = static_cast<LONG>(type);
    s.uia->CreatePropertyCondition(UIA_ControlTypePropertyId, value, condition.put());
    return condition;
}

std::vector<winrt::com_ptr<IUIAutomationElement>> FindElements(IUIAutomationElement* root,
                                                              IUIAutomationCondition* condition) {
    std::vector<winrt::com_ptr<IUIAutomationElement>> out;
    if (!root || !condition) return out;
    winrt::com_ptr<IUIAutomationElementArray> array;
    if (FAILED(root->FindAll(TreeScope_Descendants, condition, array.put())) || !array) return out;
    int count = 0;
    if (FAILED(array->get_Length(&count))) return out;
    count = std::min(count, 20000);
    out.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        winrt::com_ptr<IUIAutomationElement> element;
        if (SUCCEEDED(array->GetElement(i, element.put())) && element)
            out.push_back(std::move(element));
    }
    return out;
}

// Server folders expand and collapse. Server icons are leaf tree items. A
// tree item that exposes ExpandCollapse still counts as a server when its
// state is LeafNode.
bool IsFolderItem(IUIAutomationElement* element) {
    winrt::com_ptr<IUIAutomationExpandCollapsePattern> pattern;
    if (!element ||
        FAILED(element->GetCurrentPatternAs(UIA_ExpandCollapsePatternId,
                                            IID_IUIAutomationExpandCollapsePattern,
                                            pattern.put_void())) ||
        !pattern)
        return false;
    ExpandCollapseState state = ExpandCollapseState_LeafNode;
    if (FAILED(pattern->get_CurrentExpandCollapseState(&state))) return false;
    return state != ExpandCollapseState_LeafNode;
}

bool IsSelectedItem(IUIAutomationElement* element) {
    winrt::com_ptr<IUIAutomationSelectionItemPattern> pattern;
    if (!element ||
        FAILED(element->GetCurrentPatternAs(UIA_SelectionItemPatternId,
                                            IID_IUIAutomationSelectionItemPattern,
                                            pattern.put_void())) ||
        !pattern)
        return false;
    BOOL selected = FALSE;
    return SUCCEEDED(pattern->get_CurrentIsSelected(&selected)) && selected;
}

enum class ClickMethod { None, Invoke, DefaultAction, PostedClick };

// Posts a mouse click to Discord at the element's centre. Used only when the
// element's UI Automation patterns do not change the view. The real mouse
// and the foreground window are not touched. Some labels have no bounds of
// their own, so the nearest parent with bounds is used.
bool PostClick(Switcher const& s, IUIAutomationElement* element) {
    if (!s.discord || !element || IsIconic(s.discord)) return false;
    RECT client{};
    if (!GetClientRect(s.discord, &client) || client.right <= client.left) return false;
    // A row or tile is small. A rect covering half the window belongs to a
    // container, not to the item that should be clicked.
    const LONG maxW = std::max<LONG>(120, (client.right - client.left) / 2);
    const LONG maxH = std::max<LONG>(120, (client.bottom - client.top) / 2);
    auto clientPoint = [&](IUIAutomationElement* el, POINT& out) -> bool {
        RECT rect{};
        if (FAILED(el->get_CurrentBoundingRectangle(&rect))) return false;
        if (rect.right <= rect.left || rect.bottom <= rect.top) return false;
        if (rect.right - rect.left > maxW || rect.bottom - rect.top > maxH) return false;
        POINT point{(rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2};
        if (!ScreenToClient(s.discord, &point)) return false;
        out = point;
        return true;
    };
    POINT point{};
    bool found = false;
    winrt::com_ptr<IUIAutomationElement> current;
    current.copy_from(element);
    winrt::com_ptr<IUIAutomationTreeWalker> walker;
    if (s.uia) s.uia->get_ControlViewWalker(walker.put());
    for (int depth = 0; depth < 4 && current; ++depth) {
        if (clientPoint(current.get(), point)) {
            found = true;
            break;
        }
        if (!walker) break;
        winrt::com_ptr<IUIAutomationElement> parent;
        if (FAILED(walker->GetParentElement(current.get(), parent.put())) || !parent) break;
        current = parent;
    }
    if (!found) return false;
    if (!PtInRect(&client, point)) return false;
    const LPARAM where = MAKELPARAM(point.x, point.y);
    PostMessageW(s.discord, WM_MOUSEMOVE, 0, where);
    PostMessageW(s.discord, WM_LBUTTONDOWN, MK_LBUTTON, where);
    PostMessageW(s.discord, WM_LBUTTONUP, 0, where);
    return true;
}

// Clicks an element without moving the real mouse: Invoke first, then the
// legacy default action, then a posted mouse click. If the element itself
// has no action, its parent tile is tried. UI Automation patterns can report
// success without changing Discord's view, so callers check the result
// before they trust it.
ClickMethod ClickElement(Switcher const& s, IUIAutomationElement* element) {
    if (!element) return ClickMethod::None;
    winrt::com_ptr<IUIAutomationTreeWalker> walker;
    if (s.uia) s.uia->get_ControlViewWalker(walker.put());
    winrt::com_ptr<IUIAutomationElement> current;
    current.copy_from(element);
    for (int depth = 0; depth < 4 && current; ++depth) {
        winrt::com_ptr<IUIAutomationInvokePattern> invoke;
        if (SUCCEEDED(current->GetCurrentPatternAs(UIA_InvokePatternId,
                                                   IID_IUIAutomationInvokePattern, invoke.put_void())) &&
            invoke && SUCCEEDED(invoke->Invoke()))
            return ClickMethod::Invoke;
        winrt::com_ptr<IUIAutomationLegacyIAccessiblePattern> legacy;
        if (SUCCEEDED(current->GetCurrentPatternAs(UIA_LegacyIAccessiblePatternId,
                                                   IID_IUIAutomationLegacyIAccessiblePattern,
                                                   legacy.put_void())) &&
            legacy) {
            BSTR action = nullptr;
            const std::wstring actionText = SUCCEEDED(legacy->get_CurrentDefaultAction(&action))
                                                ? TakeBstr(action)
                                                : std::wstring{};
            if (!Trim(actionText).empty() && SUCCEEDED(legacy->DoDefaultAction()))
                return ClickMethod::DefaultAction;
        }
        if (!walker) break;
        winrt::com_ptr<IUIAutomationElement> parent;
        if (FAILED(walker->GetParentElement(current.get(), parent.put())) || !parent) break;
        current = parent;
    }
    if (PostClick(s, element)) return ClickMethod::PostedClick;
    return ClickMethod::None;
}

bool HasActionPattern(IUIAutomationElement* element) {
    if (!element) return false;
    auto has = [&](PROPERTYID id, const IID& iid) {
        winrt::com_ptr<IUnknown> pattern;
        return SUCCEEDED(element->GetCurrentPatternAs(id, iid, pattern.put_void())) && pattern;
    };
    return has(UIA_InvokePatternId, IID_IUIAutomationInvokePattern) ||
           has(UIA_SelectionItemPatternId, IID_IUIAutomationSelectionItemPattern) ||
           has(UIA_ExpandCollapsePatternId, IID_IUIAutomationExpandCollapsePattern);
}

// True when the legacy pattern has a real default action (click) to run.
bool HasLegacyDefaultAction(IUIAutomationElement* element) {
    winrt::com_ptr<IUIAutomationLegacyIAccessiblePattern> legacy;
    if (!element ||
        FAILED(element->GetCurrentPatternAs(UIA_LegacyIAccessiblePatternId,
                                            IID_IUIAutomationLegacyIAccessiblePattern,
                                            legacy.put_void())) ||
        !legacy)
        return false;
    BSTR action = nullptr;
    if (FAILED(legacy->get_CurrentDefaultAction(&action))) return false;
    return !Trim(TakeBstr(action)).empty();
}

struct ServerTree {
    winrt::com_ptr<IUIAutomationElement> root;
    std::vector<winrt::com_ptr<IUIAutomationElement>> items;
};

// Rail items are the roles that take a click: Direct Messages home, the
// Favorites button, server folders, servers, and the trailing Add/Explore
// controls. Reading only these roles keeps unread count badges ("4") out.
winrt::com_ptr<IUIAutomationCondition> RailItemCondition(Switcher const& s) {
    std::vector<winrt::com_ptr<IUIAutomationCondition>> parts;
    auto add = [&](winrt::com_ptr<IUIAutomationCondition> condition) {
        if (condition) parts.push_back(std::move(condition));
    };
    for (CONTROLTYPEID type : {UIA_TreeItemControlTypeId, UIA_ListItemControlTypeId,
                               UIA_ButtonControlTypeId, UIA_HyperlinkControlTypeId,
                               UIA_MenuItemControlTypeId, UIA_TabItemControlTypeId})
        add(ControlTypeCondition(s, type));
    for (const wchar_t* role : {L"treeitem", L"listitem", L"button", L"link", L"menuitem", L"tab"})
        add(RoleCondition(s, role));
    if (parts.empty() || !s.uia) return nullptr;
    winrt::com_ptr<IUIAutomationCondition> result = parts.front();
    for (size_t i = 1; i < parts.size(); ++i) {
        winrt::com_ptr<IUIAutomationCondition> combined;
        if (FAILED(s.uia->CreateOrCondition(result.get(), parts[i].get(), combined.put())) ||
            !combined)
            break;
        result = std::move(combined);
    }
    return result;
}

// Finds Discord's server sidebar: the leftmost tree that holds rail items.
// Chromium builds differ in what they expose, so the fallbacks try the
// ControlType tree, the leftmost navigation/list landmark, then tree items.
ServerTree ReadServerTree(Switcher const& s, bool quiet = false) {
    ServerTree best;
    if (!s.root || !s.uia) return best;
    auto itemCondition = RailItemCondition(s);
    if (!itemCondition) return best;
    bool found = false;
    LONG bestLeft = LONG_MAX;
    auto consider = [&](winrt::com_ptr<IUIAutomationElement> const& root, const wchar_t* how) {
        if (!root) return;
        auto items = FindElements(root.get(), itemCondition.get());
        size_t named = 0;
        for (auto const& item : items)
            if (!ElementName(item.get()).empty()) ++named;
        if (named == 0) return;
        RECT rect{};
        if (FAILED(root->get_CurrentBoundingRectangle(&rect)) || rect.right <= rect.left)
            rect.left = LONG_MAX - 1;
        if (!quiet)
            Wh_Log(L"directory: rail root via %s: items=%zu named=%zu left=%ld", how, items.size(),
                   named, rect.left);
        if (!found || rect.left < bestLeft ||
            (rect.left == bestLeft && items.size() > best.items.size())) {
            found = true;
            bestLeft = rect.left;
            best.root = root;
            best.items = std::move(items);
        }
    };
    auto roleTree = RoleCondition(s, L"tree");
    for (auto const& tree : FindElements(s.root.get(), roleTree.get()))
        consider(tree, L"ARIA tree");
    if (!found) {
        auto typeTree = ControlTypeCondition(s, UIA_TreeControlTypeId);
        for (auto const& tree : FindElements(s.root.get(), typeTree.get()))
            consider(tree, L"ControlType tree");
    }
    if (!found) {
        for (const wchar_t* role : {L"navigation", L"list", L"group"}) {
            auto condition = RoleCondition(s, role);
            for (auto const& element : FindElements(s.root.get(), condition.get())) {
                consider(element, role);
                if (found) break;
            }
            if (found) break;
        }
    }
    if (!found) {
        // No rail item roles at all: use the leftmost ARIA tree that holds
        // named elements, so plain text rows can still be read.
        winrt::com_ptr<IUIAutomationCondition> any;
        if (SUCCEEDED(s.uia->CreateTrueCondition(any.put())) && any) {
            for (auto const& tree : FindElements(s.root.get(), roleTree.get())) {
                auto all = FindElements(tree.get(), any.get());
                size_t named = 0;
                for (auto const& element : all)
                    if (!ElementName(element.get()).empty()) ++named;
                if (named == 0) continue;
                RECT rect{};
                if (FAILED(tree->get_CurrentBoundingRectangle(&rect)) || rect.right <= rect.left)
                    rect.left = LONG_MAX - 1;
                if (!best.root || rect.left < bestLeft) {
                    bestLeft = rect.left;
                    best.root = tree;
                    best.items = FindElements(tree.get(), itemCondition.get());
                    if (!quiet)
                        Wh_Log(L"directory: rail root via ARIA tree (no item roles): named=%zu left=%ld",
                               named, rect.left);
                }
            }
        }
    }
    if (!best.root) {
        auto roleItem = RoleCondition(s, L"treeitem");
        best.items = FindElements(s.root.get(), roleItem.get());
        if (best.items.empty()) {
            auto typeItem = ControlTypeCondition(s, UIA_TreeItemControlTypeId);
            best.items = FindElements(s.root.get(), typeItem.get());
        }
        if (!quiet) Wh_Log(L"directory: no rail root; tree items only: %zu", best.items.size());
    }
    return best;
}

bool IsDmHomeName(const std::wstring& raw) {
    const std::wstring name = Lower(CleanServerName(raw));
    return name == L"direct messages" || name == L"direct message" || name == L"home" ||
           name == L"dms" || name == L"dm";
}

// Finds the Direct Messages home item. The name is English; if it does not
// match, an element with that name anywhere in the rail is used, then the
// topmost rail item (the home button is localized there).
winrt::com_ptr<IUIAutomationElement> FindDmHomeItem(Switcher const& s, const ServerTree& tree,
                                                    size_t* index = nullptr,
                                                    bool* usedFallback = nullptr) {
    if (usedFallback) *usedFallback = false;
    for (size_t i = 0; i < tree.items.size(); ++i) {
        if (IsFolderItem(tree.items[i].get())) continue;
        if (IsDmHomeName(ElementName(tree.items[i].get()))) {
            if (index) *index = i;
            return tree.items[i];
        }
    }
    if (!tree.root || !s.uia) return nullptr;
    for (const wchar_t* wanted : {L"Direct Messages", L"Home"}) {
        VARIANT value;
        VariantInit(&value);
        value.vt = VT_BSTR;
        value.bstrVal = SysAllocString(wanted);
        if (!value.bstrVal) continue;
        winrt::com_ptr<IUIAutomationCondition> condition;
        s.uia->CreatePropertyConditionEx(UIA_NamePropertyId, value,
                                         PropertyConditionFlags_IgnoreCase, condition.put());
        VariantClear(&value);
        for (auto const& match : FindElements(tree.root.get(), condition.get())) {
            if (IsFolderItem(match.get())) continue;
            Wh_Log(L"directory: DM home found by name '%s'", wanted);
            if (index) *index = 0;
            if (usedFallback) *usedFallback = true;
            return match;
        }
    }
    winrt::com_ptr<IUIAutomationElement> top;
    LONG topY = LONG_MAX;
    for (size_t i = 0; i < tree.items.size(); ++i) {
        auto* element = tree.items[i].get();
        if (!element || IsFolderItem(element) || ElementName(element).empty()) continue;
        if (!HasActionPattern(element) && !HasLegacyDefaultAction(element)) continue;
        RECT rect{};
        if (FAILED(element->get_CurrentBoundingRectangle(&rect)) || rect.bottom <= rect.top) continue;
        if (!top || rect.top < topY) {
            topY = rect.top;
            top.copy_from(element);
            if (index) *index = i;
        }
    }
    if (top) {
        Wh_Log(L"directory: DM home fallback to topmost rail item '%s'",
               ElementName(top.get()).c_str());
        if (usedFallback) *usedFallback = true;
    }
    return top;
}

// Refreshes the rail items and logs them when the set changes. Runs after the
// first read and again after server folders open.
void CollectRailItems(Switcher const& s, ServerTree& tree) {
    if (tree.root && s.uia) {
        auto itemCondition = RailItemCondition(s);
        if (itemCondition) {
            auto items = FindElements(tree.root.get(), itemCondition.get());
            if (!items.empty()) tree.items = std::move(items);
        }
    }
    size_t folders = 0;
    unsigned long long signature = 1469598103934665603ULL;
    for (auto const& item : tree.items) {
        const std::wstring raw = ElementName(item.get());
        const bool folder = IsFolderItem(item.get());
        if (folder) ++folders;
        for (wchar_t c : raw) signature = (signature ^ static_cast<unsigned>(c)) * 1099511628211ULL;
        signature = (signature ^ (folder ? 1 : 0)) * 1099511628211ULL;
    }
    static std::atomic<unsigned long long> lastSignature{0};
    static std::atomic<int> detailLogs{0};
    const bool first = lastSignature.load() == 0;
    const bool changed = signature != lastSignature.load();
    if (changed) lastSignature.store(signature);
    if (!first && !changed) return;
    Wh_Log(L"directory: rail items=%zu folders=%zu", tree.items.size(), folders);
    if (first || detailLogs.load() < 4) {
        detailLogs.fetch_add(1);
        for (size_t i = 0; i < tree.items.size() && i < 80; ++i) {
            auto* element = tree.items[i].get();
            Wh_Log(L"directory: rail %zu type=%d role='%s' folder=%d selected=%d raw='%s' clean='%s'",
                   i, static_cast<int>(ElementType(element)), ElementRole(element).c_str(),
                   IsFolderItem(element) ? 1 : 0, IsSelectedItem(element) ? 1 : 0,
                   ElementName(element).c_str(), CleanServerName(ElementName(element)).c_str());
        }
    }
}

std::wstring LabelKey(const std::wstring& raw) {
    return Lower(Trim(StripBidi(raw)));
}

// True when "Longer, state text" is the same server as "Longer". Discord
// shows two labels for one server when it has voice or screenshare activity:
// "Server" and "Unread messages, Server, Screenshare active Voice call active".
bool IsStateExtensionOf(const std::wstring& longerLower, const std::wstring& baseLower) {
    if (baseLower.empty() || longerLower.size() <= baseLower.size() + 1) return false;
    if (longerLower.compare(0, baseLower.size(), baseLower) != 0) return false;
    if (longerLower[baseLower.size()] != L',') return false;
    const std::wstring rest = longerLower.substr(baseLower.size() + 1);
    for (size_t start = 0;;) {
        const size_t comma = rest.find(L',', start);
        const std::wstring part = Trim(comma == std::wstring::npos ? rest.substr(start)
                                                                    : rest.substr(start, comma - start));
        if (part.empty() || !IsStatePart(part)) return false;
        if (comma == std::wstring::npos) break;
        start = comma + 1;
    }
    return true;
}

struct RailCandidate {
    std::wstring raw;
    std::wstring name;
    winrt::com_ptr<IUIAutomationElement> element;
    LONG top = LONG_MAX;
    bool folder = false;
};

// Reads every named element in the server rail tree, not only items with an
// item role. Current Discord builds expose server names as plain description
// rows and put only folders in the ARIA tree. Controls, counts, status text
// and folder labels are dropped here; folders are kept for LearnFolderMembers.
std::vector<RailCandidate> CollectRailCandidates(Switcher const& s, const ServerTree& tree) {
    std::vector<RailCandidate> all;
    if (!tree.root || !s.uia) return all;
    winrt::com_ptr<IUIAutomationCondition> any;
    if (FAILED(s.uia->CreateTrueCondition(any.put())) || !any) return all;
    auto elements = FindElements(tree.root.get(), any.get());
    for (auto const& item : tree.items) {
        bool present = false;
        for (auto const& element : elements)
            if (element.get() == item.get()) {
                present = true;
                break;
            }
        if (!present) elements.push_back(item);
    }
    for (auto& element : elements) {
        const std::wstring raw = Trim(StripBidi(ElementName(element.get())));
        if (raw.empty()) continue;
        RECT rect{};
        const LONG top =
            SUCCEEDED(element->get_CurrentBoundingRectangle(&rect)) && rect.bottom > rect.top
                ? rect.top
                : LONG_MAX;
        if (IsFolderItem(element.get())) {
            RailCandidate folder;
            folder.raw = raw;
            folder.name = CleanServerName(raw);
            folder.element = element;
            folder.top = top;
            folder.folder = true;
            all.push_back(std::move(folder));
            continue;
        }
        const std::wstring name = CleanServerName(raw);
        const std::wstring lower = Lower(name);
        if (name.empty() || IsReservedServerName(lower) || IsBadgeOnlyName(lower)) continue;
        RailCandidate candidate;
        candidate.raw = raw;
        candidate.name = name;
        candidate.element = element;
        candidate.top = top;
        all.push_back(std::move(candidate));
    }
    std::vector<bool> drop(all.size(), false);
    for (size_t i = 0; i < all.size(); ++i) {
        if (all[i].folder) continue;
        const std::wstring lower = Lower(all[i].name);
        for (size_t j = 0; j < all.size(); ++j) {
            if (i == j || all[j].folder) continue;
            if (IsStateExtensionOf(lower, Lower(all[j].name))) {
                drop[i] = true;
                break;
            }
        }
    }
    std::vector<RailCandidate> out;
    for (size_t i = 0; i < all.size(); ++i) {
        if (drop[i]) continue;
        if (all[i].folder) {
            out.push_back(std::move(all[i]));
            continue;
        }
        bool duplicate = false;
        for (auto& old : out) {
            if (old.folder || _wcsicmp(old.name.c_str(), all[i].name.c_str()) != 0) continue;
            // Keep the plain label over a state label for the same server.
            if (all[i].raw.size() < old.raw.size()) old = std::move(all[i]);
            duplicate = true;
            break;
        }
        if (!duplicate) out.push_back(std::move(all[i]));
    }
    return out;
}

std::vector<std::wstring> NamesFromCandidates(const std::vector<RailCandidate>& candidates) {
    std::vector<std::wstring> names;
    for (auto const& c : candidates) {
        if (c.folder) continue;
        bool seen = false;
        for (auto const& old : names)
            if (_wcsicmp(old.c_str(), c.name.c_str()) == 0) {
                seen = true;
                break;
            }
        if (!seen) names.push_back(c.name);
    }
    return names;
}

const RailCandidate* FindFolderCandidate(const std::vector<RailCandidate>& candidates,
                                         const std::wstring& key) {
    for (auto const& c : candidates)
        if (c.folder && LabelKey(c.raw) == key) return &c;
    return nullptr;
}

// Fallback for a folder that could not be opened. Discord names an unnamed
// folder after its servers ("Test server, Club entertainment"), so its label
// still holds the server names. A named folder only gives its own name; that
// name is kept only when it looks like a server name, not a plain folder name.
std::vector<std::wstring> FolderMembersFromLabel(const std::wstring& raw) {
    std::wstring text = Trim(StripBidi(raw));
    const std::wstring lower = Lower(text);
    const std::wstring suffix = L"folder";
    if (lower.size() > suffix.size() &&
        lower.compare(lower.size() - suffix.size(), suffix.size(), suffix) == 0) {
        text = Trim(text.substr(0, text.size() - suffix.size()));
        while (!text.empty() && (text.back() == L',' || text.back() == L';' ||
                                 text.back() == L'-' || text.back() == L' '))
            text.pop_back();
        text = Trim(text);
    }
    if (text.empty()) return {};
    std::vector<std::wstring> parts;
    for (size_t start = 0;;) {
        const size_t comma = text.find(L',', start);
        std::wstring part = Trim(comma == std::wstring::npos ? text.substr(start)
                                                              : text.substr(start, comma - start));
        if (!part.empty()) parts.push_back(std::move(part));
        if (comma == std::wstring::npos) break;
        start = comma + 1;
    }
    std::vector<std::wstring> members;
    auto add = [&](const std::wstring& value) {
        const std::wstring name = CleanServerName(value);
        const std::wstring low = Lower(name);
        if (name.empty() || IsReservedServerName(low) || IsBadgeOnlyName(low)) return;
        for (auto const& old : members)
            if (_wcsicmp(old.c_str(), name.c_str()) == 0) return;
        members.push_back(name);
    };
    if (parts.size() >= 2) {
        for (auto const& part : parts) add(part);
    } else if (parts.size() == 1 &&
               (parts[0].find(L'|') != std::wstring::npos ||
                parts[0].find(L'#') != std::wstring::npos)) {
        add(parts[0]);
    }
    return members;
}

struct FolderInfo {
    std::wstring raw;
    std::wstring key;
    std::wstring label;
    std::vector<std::wstring> members;
    winrt::com_ptr<IUIAutomationElement> element;
    bool resolved = false;
};

struct FolderCacheEntry {
    std::wstring key;
    std::vector<std::wstring> members;
};

// One scan runs at a time, so this cache needs no lock. It stops the addon
// from opening the same folder on every scan.
std::vector<FolderCacheEntry> g_folderCache;

// A folder that failed to open is tried again after a delay instead of on
// every scan.
struct FolderRetry {
    std::wstring key;
    ULONGLONG at = 0;
};
std::vector<FolderRetry> g_folderRetryAt;
constexpr ULONGLONG kFolderRetryDelayMs = 5ULL * 60 * 1000;

bool FolderRetryReady(const std::wstring& key, ULONGLONG now) {
    for (auto const& retry : g_folderRetryAt)
        if (retry.key == key) return now >= retry.at;
    return true;
}

void DeferFolderRetry(const std::wstring& key, ULONGLONG now) {
    for (auto& retry : g_folderRetryAt) {
        if (retry.key == key) {
            retry.at = now + kFolderRetryDelayMs;
            return;
        }
    }
    g_folderRetryAt.push_back({key, now + kFolderRetryDelayMs});
}

void ClearFolderRetry(const std::wstring& key) {
    std::erase_if(g_folderRetryAt, [&](FolderRetry const& retry) { return retry.key == key; });
}

bool FolderIsExpanded(IUIAutomationElement* element) {
    winrt::com_ptr<IUIAutomationExpandCollapsePattern> pattern;
    if (!element ||
        FAILED(element->GetCurrentPatternAs(UIA_ExpandCollapsePatternId,
                                            IID_IUIAutomationExpandCollapsePattern,
                                            pattern.put_void())) ||
        !pattern)
        return false;
    ExpandCollapseState state = ExpandCollapseState_LeafNode;
    if (FAILED(pattern->get_CurrentExpandCollapseState(&state))) return false;
    return state == ExpandCollapseState_Expanded || state == ExpandCollapseState_PartiallyExpanded;
}

bool FolderShowsChange(Switcher const& s, const std::wstring& key, IUIAutomationElement* folder,
                       const std::vector<std::wstring>& before) {
    if (FolderIsExpanded(folder)) return true;
    ServerTree cur = ReadServerTree(s, true);
    auto candidates = CollectRailCandidates(s, cur);
    if (const RailCandidate* found = FindFolderCandidate(candidates, key)) {
        if (FolderIsExpanded(found->element.get())) return true;
    }
    const auto now = NamesFromCandidates(candidates);
    for (auto const& name : now) {
        bool had = false;
        for (auto const& old : before)
            if (_wcsicmp(old.c_str(), name.c_str()) == 0) {
                had = true;
                break;
            }
        if (!had) return true;
    }
    return false;
}

// Opens one folder without moving the real mouse. ExpandCollapsePattern.Expand
// reports success but does not open Discord's folder, so the legacy default
// action (which Chromium sends as a click), Invoke, and a posted click are
// tried in turn. Each is checked against the rail before the next is used.
bool OpenFolder(Switcher const& s, const FolderInfo& folder,
                winrt::com_ptr<IUIAutomationElement> element,
                const std::vector<std::wstring>& before) {
    for (int method = 0; method < 3; ++method) {
        if (Stopping() || g_jumpActive.load()) return false;
        const wchar_t* label = method == 0   ? L"default-action"
                               : method == 1 ? L"invoke"
                                             : L"posted-click";
        HRESULT hr = E_FAIL;
        bool tried = false;
        if (method == 0) {
            winrt::com_ptr<IUIAutomationLegacyIAccessiblePattern> legacy;
            if (SUCCEEDED(element->GetCurrentPatternAs(UIA_LegacyIAccessiblePatternId,
                                                       IID_IUIAutomationLegacyIAccessiblePattern,
                                                       legacy.put_void())) &&
                legacy) {
                BSTR action = nullptr;
                const std::wstring text = SUCCEEDED(legacy->get_CurrentDefaultAction(&action))
                                              ? TakeBstr(action)
                                              : std::wstring{};
                if (!Trim(text).empty()) {
                    tried = true;
                    hr = legacy->DoDefaultAction();
                }
            }
        } else if (method == 1) {
            winrt::com_ptr<IUIAutomationInvokePattern> invoke;
            if (SUCCEEDED(element->GetCurrentPatternAs(UIA_InvokePatternId,
                                                       IID_IUIAutomationInvokePattern,
                                                       invoke.put_void())) &&
                invoke) {
                tried = true;
                hr = invoke->Invoke();
            }
        } else {
            tried = PostClick(s, element.get());
            hr = tried ? S_OK : E_FAIL;
        }
        if (!tried) continue;
        Wh_Log(L"directory: folder '%s' %s hr=%08X", folder.label.c_str(), label,
               static_cast<unsigned>(hr));
        if (FAILED(hr)) continue;
        for (int i = 0; i < 15 && !Stopping() && !g_jumpActive.load(); ++i) {
            SleepShort(100);
            if (FolderShowsChange(s, folder.key, element.get(), before)) {
                Wh_Log(L"directory: folder '%s' opened with %s", folder.label.c_str(), label);
                return true;
            }
        }
    }
    return false;
}

// Resolves each folder to its member server names. A folder already in the
// session cache is not opened again. New folders are opened once, their newly
// visible server rows are read, and the folders are closed later by
// CollapseFolders. If a folder cannot be opened, its label is used instead.
void LearnFolderMembers(Switcher const& s, const ServerTree& tree,
                        const std::vector<RailCandidate>& candidates,
                        std::vector<FolderInfo>& folders,
                        std::vector<std::wstring>& openedKeys) {
    folders.clear();
    openedKeys.clear();
    for (auto const& c : candidates) {
        if (!c.folder) continue;
        const std::wstring key = LabelKey(c.raw);
        bool seen = false;
        for (auto const& f : folders)
            if (f.key == key) {
                seen = true;
                break;
            }
        if (seen) continue;
        FolderInfo f;
        f.raw = c.raw;
        f.key = key;
        f.label = c.name.empty() ? c.raw : c.name;
        f.element = c.element;
        folders.push_back(std::move(f));
    }
    if (folders.empty()) return;
    size_t unresolved = 0;
    for (auto& f : folders) {
        for (auto const& entry : g_folderCache) {
            if (entry.key == f.key) {
                f.members = entry.members;
                f.resolved = true;
                break;
            }
        }
        if (f.resolved) {
            std::wstring list;
            for (auto const& m : f.members) {
                if (!list.empty()) list += L" | ";
                list += m;
            }
            Wh_Log(L"directory: folder '%s' cached: %zu members: %s", f.label.c_str(),
                   f.members.size(), list.c_str());
        } else {
            ++unresolved;
        }
    }
    if (!unresolved) return;

    auto useLabel = [&](FolderInfo& f, const wchar_t* why, bool cache, bool log = true) {
        if (f.resolved) return;
        f.members = FolderMembersFromLabel(f.raw);
        f.resolved = true;
        bool cached = false;
        for (auto const& entry : g_folderCache)
            if (entry.key == f.key) cached = true;
        // Only a real result is kept in the session cache. A label-derived
        // name list for an unnamed folder is real. An empty list (a named
        // folder that did not open) is not cached, so the folder is retried.
        if (cache && !f.members.empty() && !cached)
            g_folderCache.push_back({f.key, f.members});
        if (!log) return;
        Wh_Log(L"directory: folder '%s' members from label (%s): %zu", f.label.c_str(), why,
               f.members.size());
        std::wstring list;
        for (auto const& m : f.members) {
            if (!list.empty()) list += L" | ";
            list += m;
        }
        if (!list.empty()) Wh_Log(L"directory: folder '%s' names: %s", f.label.c_str(), list.c_str());
    };

    if (g_jumpActive.load() || Stopping()) {
        for (auto& f : folders) useLabel(f, L"busy", false);
        return;
    }
    if (GetForegroundWindow() == s.discord) {
        Wh_Log(L"directory: server folders not opened while Discord is in front");
        for (auto& f : folders) useLabel(f, L"Discord in front", false);
        return;
    }
    std::unique_lock<std::mutex> uiLock(g_discordUiMutex, std::try_to_lock);
    if (!uiLock.owns_lock()) {
        for (auto& f : folders) useLabel(f, L"Discord busy", false);
        return;
    }

    const ULONGLONG loopNow = GetTickCount64();
    for (size_t i = 0; i < folders.size(); ++i) {
        FolderInfo& folder = folders[i];
        if (folder.resolved) continue;
        if (Stopping() || g_jumpActive.load()) break;
        if (!FolderRetryReady(folder.key, loopNow)) {
            useLabel(folder, L"waiting to retry", false, false);
            continue;
        }
        ServerTree cur = ReadServerTree(s, true);
        if (!cur.root) cur = tree;
        auto curCandidates = CollectRailCandidates(s, cur);
        const RailCandidate* found = FindFolderCandidate(curCandidates, folder.key);
        if (!found) {
            useLabel(folder, L"folder not in the rail", false);
            DeferFolderRetry(folder.key, GetTickCount64());
            continue;
        }
        if (FolderIsExpanded(found->element.get())) {
            // Already open by the user: its server rows are visible in the rail.
            folder.resolved = true;
            ClearFolderRetry(folder.key);
            Wh_Log(L"directory: folder '%s' already open", folder.label.c_str());
            continue;
        }
        const std::vector<std::wstring> before = NamesFromCandidates(curCandidates);
        winrt::com_ptr<IUIAutomationElement> folderElement = found->element;
        bool opened = OpenFolder(s, folder, folderElement, before);
        if (!opened) {
            // The click may have opened it without a new name being seen.
            ServerTree afterTree = ReadServerTree(s, true);
            for (auto const& c : CollectRailCandidates(s, afterTree))
                if (c.folder) {
                    const std::wstring key = LabelKey(c.raw);
                    if ((key == folder.key || key.rfind(folder.key, 0) == 0) &&
                        FolderIsExpanded(c.element.get()))
                        opened = true;
                }
        }
        if (!opened) {
            useLabel(folder, L"folder did not open", false);
            DeferFolderRetry(folder.key, GetTickCount64());
            continue;
        }
        openedKeys.push_back(folder.key);
        ServerTree afterTree = ReadServerTree(s, true);
        auto afterCandidates = CollectRailCandidates(s, afterTree);
        const auto after = NamesFromCandidates(afterCandidates);
        std::vector<std::wstring> members;
        for (auto const& name : after) {
            bool had = false;
            for (auto const& old : before)
                if (_wcsicmp(old.c_str(), name.c_str()) == 0) {
                    had = true;
                    break;
                }
            if (!had) members.push_back(name);
        }
        if (members.empty()) {
            useLabel(folder, L"no new server rows", true);
            if (folder.members.empty()) DeferFolderRetry(folder.key, GetTickCount64());
            continue;
        }
        folder.members = members;
        folder.resolved = true;
        ClearFolderRetry(folder.key);
        bool cached = false;
        for (auto const& entry : g_folderCache)
            if (entry.key == folder.key) cached = true;
        if (!cached) g_folderCache.push_back({folder.key, members});
        std::wstring list;
        for (auto const& m : members) {
            if (!list.empty()) list += L" | ";
            list += m;
        }
        Wh_Log(L"directory: folder '%s' members: %zu: %s", folder.label.c_str(), members.size(),
               list.c_str());
    }
    for (auto& f : folders) useLabel(f, L"stopped early", false);
}

LONG RailRightOf(const ServerTree& tree, IUIAutomationElement* home) {
    RECT rect{};
    if (tree.root && SUCCEEDED(tree.root->get_CurrentBoundingRectangle(&rect)) &&
        rect.right > rect.left)
        return rect.right;
    LONG best = 0;
    auto consider = [&](IUIAutomationElement* element) {
        RECT itemRect{};
        if (element && SUCCEEDED(element->get_CurrentBoundingRectangle(&itemRect)) &&
            itemRect.right > itemRect.left)
            best = std::max(best, itemRect.right);
    };
    for (auto const& item : tree.items) consider(item.get());
    consider(home);
    return best > 0 ? best + 12 : 0;
}

// Closes one folder opened for the scan. Tries Collapse first; because
// ExpandCollapsePattern can report success without closing Discord's folder,
// the folder state is checked again, then a click is tried. The folder is
// looked up by label before each try because its element can go stale.
bool CloseFolder(Switcher const& s, const FolderInfo& folder) {
    auto stillOpen = [&](const std::vector<RailCandidate>& candidates) {
        // Fresh candidates are the truth. The old handle is used only when
        // no current folder matches the old label.
        bool matched = false;
        for (auto const& c : candidates) {
            if (!c.folder) continue;
            const std::wstring key = LabelKey(c.raw);
            if (key != folder.key && key.rfind(folder.key, 0) != 0) continue;
            matched = true;
            if (FolderIsExpanded(c.element.get())) return true;
        }
        if (matched) return false;
        return folder.element && FolderIsExpanded(folder.element.get());
    };
    for (int method = 0; method < 4; ++method) {
        if (Stopping()) return false;
        ServerTree cur = ReadServerTree(s, true);
        auto candidates = CollectRailCandidates(s, cur);
        if (!stillOpen(candidates)) return true;
        const RailCandidate* found = FindFolderCandidate(candidates, folder.key);
        winrt::com_ptr<IUIAutomationElement> target;
        if (found) {
            target = found->element;
        } else {
            // The label can change while a folder is open. Use an open folder
            // whose label still starts with the old label, or the old handle.
            for (auto const& c : candidates) {
                if (!c.folder || !FolderIsExpanded(c.element.get())) continue;
                if (LabelKey(c.raw).rfind(folder.key, 0) == 0) {
                    target = c.element;
                    break;
                }
            }
            if (!target && folder.element && FolderIsExpanded(folder.element.get()))
                target = folder.element;
            if (!target) return false;
        }
        bool tried = false;
        if (method == 0) {
            winrt::com_ptr<IUIAutomationExpandCollapsePattern> pattern;
            if (SUCCEEDED(target->GetCurrentPatternAs(UIA_ExpandCollapsePatternId,
                                                      IID_IUIAutomationExpandCollapsePattern,
                                                      pattern.put_void())) &&
                pattern) {
                const HRESULT hr = pattern->Collapse();
                Wh_Log(L"directory: folder '%s' collapse hr=%08X", folder.label.c_str(),
                       static_cast<unsigned>(hr));
                tried = SUCCEEDED(hr);
            }
        } else if (method == 1) {
            winrt::com_ptr<IUIAutomationInvokePattern> invoke;
            if (SUCCEEDED(target->GetCurrentPatternAs(UIA_InvokePatternId,
                                                      IID_IUIAutomationInvokePattern,
                                                      invoke.put_void())) &&
                invoke) {
                const HRESULT hr = invoke->Invoke();
                Wh_Log(L"directory: folder '%s' collapse invoke hr=%08X", folder.label.c_str(),
                       static_cast<unsigned>(hr));
                tried = SUCCEEDED(hr);
            }
        } else if (method == 2) {
            winrt::com_ptr<IUIAutomationLegacyIAccessiblePattern> legacy;
            if (SUCCEEDED(target->GetCurrentPatternAs(UIA_LegacyIAccessiblePatternId,
                                                      IID_IUIAutomationLegacyIAccessiblePattern,
                                                      legacy.put_void())) &&
                legacy) {
                BSTR action = nullptr;
                const std::wstring text = SUCCEEDED(legacy->get_CurrentDefaultAction(&action))
                                              ? TakeBstr(action)
                                              : std::wstring{};
                if (!Trim(text).empty()) {
                    const HRESULT hr = legacy->DoDefaultAction();
                    Wh_Log(L"directory: folder '%s' collapse default-action hr=%08X",
                           folder.label.c_str(), static_cast<unsigned>(hr));
                    tried = SUCCEEDED(hr);
                }
            }
        } else {
            tried = PostClick(s, target.get());
            Wh_Log(L"directory: folder '%s' collapse posted-click=%d", folder.label.c_str(),
                   tried ? 1 : 0);
        }
        if (!tried) continue;
        for (int i = 0; i < 12 && !Stopping(); ++i) {
            SleepShort(100);
            ServerTree now = ReadServerTree(s, true);
            auto nowCandidates = CollectRailCandidates(s, now);
            if (!stillOpen(nowCandidates)) return true;
        }
    }
    return false;
}

void CollapseFolders(Switcher const& s, const std::vector<FolderInfo>& folders,
                     const std::vector<std::wstring>& openedKeys) {
    if (openedKeys.empty()) return;
    std::unique_lock<std::mutex> lock(g_discordUiMutex, std::defer_lock);
    // A jump can hold this lock while it brings Discord forward and uses
    // Quick Switcher. Wait for it, then close the folders behind the jump.
    for (int i = 0; i < 250 && !lock.owns_lock() && !Stopping(); ++i) {
        lock.try_lock();
        if (!lock.owns_lock()) SleepShort(100);
    }
    if (!lock.owns_lock()) {
        Wh_Log(L"directory: could not collapse %zu server folders (Discord busy)", openedKeys.size());
        return;
    }
    size_t failed = 0;
    for (auto const& key : openedKeys) {
        if (Stopping()) {
            ++failed;
            continue;
        }
        const FolderInfo* folder = nullptr;
        for (auto const& f : folders)
            if (f.key == key) {
                folder = &f;
                break;
            }
        if (!folder) continue;
        if (!CloseFolder(s, *folder)) {
            ++failed;
            Wh_Log(L"directory: folder still open '%s'", folder->label.c_str());
        }
    }
    if (failed) Wh_Log(L"directory: could not collapse %zu server folders", failed);
}

// Server names in rail order. Servers inside a folder take the folder's place.
std::vector<std::wstring> BuildServerNames(const std::vector<RailCandidate>& candidates,
                                           const std::vector<FolderInfo>& folders) {
    std::vector<std::wstring> names;
    auto add = [&](const std::wstring& value) {
        if (value.empty()) return;
        for (auto const& old : names)
            if (_wcsicmp(old.c_str(), value.c_str()) == 0) return;
        names.push_back(value);
    };
    for (auto const& c : candidates) {
        if (!c.folder) {
            add(c.name);
            continue;
        }
        const std::wstring key = LabelKey(c.raw);
        for (auto const& f : folders)
            if (f.key == key)
                for (auto const& member : f.members) add(member);
    }
    return names;
}

// Discord's title names the current server as a whole part, for example
// "#talk | My Server - Discord". Picks the longest server name that matches.
std::wstring SelectedServerFromTitle(const std::vector<std::wstring>& servers,
                                     const std::wstring& title) {
    const std::wstring lowerTitle = Lower(StripBidi(title));
    std::wstring best;
    for (auto const& name : servers) {
        if (name.size() <= best.size()) continue;
        if (TitlesName(lowerTitle, Lower(name))) best = name;
    }
    return best;
}

// Right edge of the Direct Messages list. The "Find or start a conversation"
// button spans almost the full sidebar width, so its right edge marks where
// the chat pane starts. Without that button a narrow band next to the rail is
// used.
LONG DmSidebarRight(Switcher const& s, LONG railRight) {
    if (railRight <= 0) return 0;
    LONG best = 0;
    if (s.root && s.uia) {
        VARIANT value;
        VariantInit(&value);
        value.vt = VT_BSTR;
        value.bstrVal = SysAllocString(L"Find or start a conversation");
        if (value.bstrVal) {
            winrt::com_ptr<IUIAutomationCondition> condition;
            if (SUCCEEDED(s.uia->CreatePropertyConditionEx(UIA_NamePropertyId, value,
                                                           PropertyConditionFlags_IgnoreCase,
                                                           condition.put())) &&
                condition) {
                for (auto const& match : FindElements(s.root.get(), condition.get())) {
                    RECT rect{};
                    if (FAILED(match->get_CurrentBoundingRectangle(&rect))) continue;
                    if (rect.right <= rect.left) continue;
                    if (rect.left < railRight - 8 || rect.left >= railRight + 420) continue;
                    best = std::max(best, rect.right);
                }
            }
            VariantClear(&value);
        }
    }
    if (best > railRight) return std::min(best + 8, railRight + 420);
    return railRight + 300;
}

bool InDmSidebar(IUIAutomationElement* element, LONG railRight, LONG sidebarRight) {
    if (railRight <= 0 || sidebarRight <= railRight) return false;
    RECT rect{};
    if (FAILED(element->get_CurrentBoundingRectangle(&rect)) || rect.right <= rect.left) return false;
    return rect.left >= railRight - 8 && rect.left < sidebarRight;
}

bool DmViewActive(Switcher const& s, IUIAutomationElement* home) {
    if (home && IsSelectedItem(home)) return true;
    wchar_t title[512]{};
    GetWindowTextW(s.discord, title, ARRAYSIZE(title));
    const std::wstring clean = StripBidi(title);
    const std::wstring lower = Lower(clean);
    if (lower.find(L"direct messages") != std::wstring::npos ||
        lower.find(L"friends") != std::wstring::npos)
        return true;
    // A server view title looks like "#channel | Server - Discord". A DM
    // conversation title ("Crow - Discord") has no vertical bar.
    return !clean.empty() && clean.find(L" | ") == std::wstring::npos &&
           lower.rfind(L"discord", 0) != 0 && clean[0] != L'#';
}

// True when the Direct Messages sidebar is on screen: it has a heading
// "Direct Messages" or a "Find or start a conversation" button to the right
// of the server rail. A server's channel sidebar has neither.
bool DmSidebarLooksOpen(Switcher const& s, LONG railRight) {
    if (!s.root || !s.uia || railRight <= 0) return false;
    for (const wchar_t* wanted : {L"Find or start a conversation", L"Direct Messages"}) {
        VARIANT value;
        VariantInit(&value);
        value.vt = VT_BSTR;
        value.bstrVal = SysAllocString(wanted);
        if (!value.bstrVal) continue;
        winrt::com_ptr<IUIAutomationCondition> condition;
        s.uia->CreatePropertyConditionEx(UIA_NamePropertyId, value,
                                         PropertyConditionFlags_IgnoreCase, condition.put());
        VariantClear(&value);
        for (auto const& match : FindElements(s.root.get(), condition.get())) {
            RECT rect{};
            if (FAILED(match->get_CurrentBoundingRectangle(&rect)) || rect.right <= rect.left) continue;
            if (rect.left >= railRight - 8 && rect.left < railRight + 420) return true;
        }
    }
    return false;
}

// Labels that belong to the channel sidebar or to group DMs. Used only for
// unmarked sidebar rows, so a channel is never taken for a direct message.
bool LooksLikeNonDmLabel(const std::wstring& raw) {
    const std::wstring lower = Lower(StripBidi(raw));
    if (lower.find(L"channel") != std::wstring::npos ||
        lower.find(L"(category") != std::wstring::npos ||
        lower.find(L"group message") != std::wstring::npos ||
        lower.find(L"group dm") != std::wstring::npos ||
        lower.find(L"direct message") != std::wstring::npos ||
        lower.find(L"(thread") != std::wstring::npos ||
        lower.find(L" / ") != std::wstring::npos)
        return true;
    // Chat header buttons and message links can sit close to the DM list.
    if (lower.rfind(L"http://", 0) == 0 || lower.rfind(L"https://", 0) == 0 ||
        lower.rfind(L"www.", 0) == 0 || lower.rfind(L"start voice call", 0) == 0 ||
        lower.rfind(L"start video call", 0) == 0 || lower == L"pinned messages" ||
        lower == L"add friends to dm" || lower == L"add to group dm" ||
        lower == L"remove friend" || lower == L"add friend" || lower == L"block" ||
        lower == L"unblock" || lower == L"close dm" || lower == L"direct messages" ||
        lower == L"find or start a conversation")
        return true;
    // A voice channel row with a call timer ends in "12:34" or "1:02:03".
    const size_t space = lower.find_last_of(L" \t");
    const std::wstring last = space == std::wstring::npos ? lower : lower.substr(space + 1);
    if (last.size() >= 4 && last.find(L':') != std::wstring::npos) {
        size_t colons = 0;
        bool timeLike = true;
        for (wchar_t c : last) {
            if (c == L':') {
                ++colons;
            } else if (c < L'0' || c > L'9') {
                timeLike = false;
                break;
            }
        }
        if (timeLike && colons >= 1 && colons <= 2) return true;
    }
    return false;
}

std::vector<std::wstring> ReadDmNames(Switcher const& s, bool diagnose = true,
                                      bool allowUnmarked = false, LONG railRight = 0) {
    std::vector<std::wstring> names;
    if (!s.root || !s.uia) return names;
    auto add = [&](std::wstring name) {
        name = Trim(StripBidi(name));
        if (!name.empty() && name[0] == L'@') name.erase(0, 1);
        name = Trim(std::move(name));
        const std::wstring lower = Lower(name);
        if (name.empty() || IsReservedDmUiName(lower) || IsBadgeOnlyName(lower)) return;
        // "5 more" rows open the rest of a long DM list; they are not people.
        if (lower.size() > 5 && lower.back() == L'r') {
            const size_t more = lower.find(L" more");
            if (more != std::wstring::npos && more > 0) {
                bool digits = true;
                for (size_t i = 0; i < more; ++i)
                    if (lower[i] < L'0' || lower[i] > L'9') {
                        digits = false;
                        break;
                    }
                if (digits) return;
            }
        }
        for (auto const& old : names)
            if (_wcsicmp(old.c_str(), name.c_str()) == 0) return;
        names.push_back(std::move(name));
    };
    const LONG sidebarRight = allowUnmarked ? DmSidebarRight(s, railRight) : 0;
    auto collect = [&](const std::vector<winrt::com_ptr<IUIAutomationElement>>& elements,
                       bool unmarked) {
        for (auto const& element : elements) {
            const std::wstring raw = Trim(StripBidi(ElementName(element.get())));
            if (raw.empty()) continue;
            std::wstring name = ParseDmName(raw);
            if (name.empty()) {
                if (!unmarked || !allowUnmarked ||
                    !InDmSidebar(element.get(), railRight, sidebarRight))
                    continue;
                if (LooksLikeNonDmLabel(raw)) continue;
                name = CleanStateParts(raw);
            }
            add(std::move(name));
        }
    };
    auto linkCondition = RoleCondition(s, L"link");
    auto links = FindElements(s.root.get(), linkCondition.get());
    collect(links, allowUnmarked);
    if (diagnose)
        Wh_Log(L"directory: DM links via ARIA role: %zu links, %zu DMs (unmarked=%d railRight=%ld)",
               links.size(), names.size(), allowUnmarked ? 1 : 0, railRight);
    if (names.empty()) {
        // Some Electron/Chromium builds expose links only as Hyperlink controls.
        // It also catches links that have no ARIA role value.
        auto typeCondition = ControlTypeCondition(s, UIA_HyperlinkControlTypeId);
        auto typed = FindElements(s.root.get(), typeCondition.get());
        const size_t before = names.size();
        collect(typed, allowUnmarked);
        if (diagnose)
            Wh_Log(L"directory: DM links via ControlType: %zu links, %zu new DMs", typed.size(),
                   names.size() - before);
    }
    if (names.empty() && allowUnmarked) {
        // DM list rows may be buttons or list items in some Discord builds.
        const CONTROLTYPEID types[] = {UIA_ListItemControlTypeId, UIA_ButtonControlTypeId,
                                       UIA_TreeItemControlTypeId};
        for (CONTROLTYPEID type : types) {
            auto condition = ControlTypeCondition(s, type);
            auto items = FindElements(s.root.get(), condition.get());
            const size_t before = names.size();
            collect(items, true);
            if (diagnose && names.size() != before)
                Wh_Log(L"directory: DM controls type=%d: %zu items, %zu new DMs",
                       static_cast<int>(type), items.size(), names.size() - before);
            if (!names.empty()) break;
        }
    }
    if (names.empty() && allowUnmarked) {
        // Last resort: clickable named elements inside the DM sidebar. Plain
        // message previews are not clickable, so they are skipped.
        winrt::com_ptr<IUIAutomationCondition> all;
        if (SUCCEEDED(s.uia->CreateTrueCondition(all.put())) && all) {
            auto elements = FindElements(s.root.get(), all.get());
            static std::atomic<bool> dumpedSidebar{false};
            const bool dump = diagnose && !dumpedSidebar.exchange(true);
            size_t inSidebar = 0;
            for (auto const& element : elements) {
                const std::wstring raw = Trim(StripBidi(ElementName(element.get())));
                if (raw.empty() || !InDmSidebar(element.get(), railRight, sidebarRight)) continue;
                ++inSidebar;
                if (dump) {
                    RECT rect{};
                    element->get_CurrentBoundingRectangle(&rect);
                    Wh_Log(L"directory: DM sidebar element type=%d role='%s' action=%d legacy=%d name='%s' left=%ld",
                           static_cast<int>(ElementType(element.get())), ElementRole(element.get()).c_str(),
                           HasActionPattern(element.get()) ? 1 : 0,
                           HasLegacyDefaultAction(element.get()) ? 1 : 0, raw.c_str(), rect.left);
                }
                if (LooksLikeNonDmLabel(raw)) continue;
                if (!HasActionPattern(element.get()) && !HasLegacyDefaultAction(element.get())) continue;
                add(CleanStateParts(raw));
            }
            if (diagnose)
                Wh_Log(L"directory: DM sidebar elements=%zu, DMs=%zu", inSidebar, names.size());
        }
    }
    return names;
}

// Logs the top-level UI Automation children when a scan finds nothing. This
// shows whether Discord exposed a tree at all or used a different structure.
void LogScanRoot(Switcher const& s) {
    if (!s.root || !s.uia) return;
    winrt::com_ptr<IUIAutomationCondition> all;
    if (FAILED(s.uia->CreateTrueCondition(all.put())) || !all) return;
    winrt::com_ptr<IUIAutomationElementArray> children;
    if (FAILED(s.root->FindAll(TreeScope_Children, all.get(), children.put())) || !children) return;
    int count = 0;
    if (FAILED(children->get_Length(&count))) return;
    Wh_Log(L"directory: root type=%d children=%d", static_cast<int>(ElementType(s.root.get())), count);
    for (int i = 0; i < std::min(count, 12); ++i) {
        winrt::com_ptr<IUIAutomationElement> child;
        if (FAILED(children->GetElement(i, child.put())) || !child) continue;
        VARIANT role;
        VariantInit(&role);
        std::wstring roleText;
        if (SUCCEEDED(child->GetCurrentPropertyValue(kAriaRolePropertyId, &role)) &&
            role.vt == VT_BSTR && role.bstrVal)
            roleText = role.bstrVal;
        VariantClear(&role);
        Wh_Log(L"directory: root child %d type=%d role='%s' name='%s'", i,
               static_cast<int>(ElementType(child.get())), roleText.c_str(),
               ElementName(child.get()).c_str());
    }
}

// Opens the Direct Messages view through UI Automation when Discord is in the
// background, reads the DM list, and selects the previous view again.
// Runs only when the previous view is known, so the view can be restored.
bool SwitchToDmViewAndRead(Switcher const& s, const ServerTree& tree,
                           const std::wstring& restoreName,
                           const std::vector<FolderInfo>& folders,
                           std::vector<std::wstring>& dms,
                           std::vector<std::wstring>& openedFolders) {
    if (!tree.root || g_jumpActive.load()) return false;
    std::unique_lock<std::mutex> uiLock(g_discordUiMutex, std::try_to_lock);
    if (!uiLock.owns_lock()) return false;
    if (GetForegroundWindow() == s.discord) return false;  // do not disturb active Discord
    if (Stopping() || g_jumpActive.load()) return false;
    const ULONGLONG now = GetTickCount64();
    if (now < g_dmSwitchAllowedAt.load()) return false;

    const std::wstring restoreLower = Lower(restoreName);
    const bool favoritesTarget = restoreLower == L"favorites" || restoreLower == L"favourites";
    if (restoreName.empty() && !favoritesTarget) return false;  // do not leave Discord on the DM view

    // Server tiles are plain description rows in current Discord builds, so
    // look for the restore target among all rail rows, not only item roles.
    auto findRestore = [&](winrt::com_ptr<IUIAutomationElement>& element) -> bool {
        ServerTree cur = ReadServerTree(s, true);
        if (!cur.root) cur = tree;
        auto candidates = CollectRailCandidates(s, cur);
        if (!restoreName.empty()) {
            for (auto const& c : candidates) {
                if (c.folder) continue;
                if (_wcsicmp(c.name.c_str(), restoreName.c_str()) == 0) {
                    element = c.element;
                    return true;
                }
            }
        }
        for (auto const& item : cur.items) {
            if (IsFolderItem(item.get())) continue;
            const std::wstring name = CleanServerName(ElementName(item.get()));
            if (name.empty()) continue;
            if (!restoreName.empty()) {
                if (_wcsicmp(name.c_str(), restoreName.c_str()) == 0) {
                    element = item;
                    return true;
                }
            } else if (favoritesTarget &&
                       (Lower(name) == L"favorites" || Lower(name) == L"favourites")) {
                element = item;
                return true;
            }
        }
        if (favoritesTarget) {
            // Favorites is a reserved name, so candidates do not hold it.
            for (const wchar_t* wanted : {L"Favorites", L"Favourites"}) {
                VARIANT value;
                VariantInit(&value);
                value.vt = VT_BSTR;
                value.bstrVal = SysAllocString(wanted);
                if (!value.bstrVal) continue;
                winrt::com_ptr<IUIAutomationCondition> condition;
                s.uia->CreatePropertyConditionEx(UIA_NamePropertyId, value,
                                                 PropertyConditionFlags_IgnoreCase, condition.put());
                VariantClear(&value);
                for (auto const& match : FindElements(cur.root.get(), condition.get())) {
                    if (IsFolderItem(match.get())) continue;
                    element = match;
                    return true;
                }
            }
        }
        return false;
    };
    {
        winrt::com_ptr<IUIAutomationElement> probe;
        if (!findRestore(probe)) {
            // The selected server can be inside a collapsed folder. Its
            // members are known from the folder scan, so open that folder for
            // the switch; CollapseFolders closes it again afterward.
            bool opened = false;
            for (auto const& folder : folders) {
                if (!folder.resolved || folder.members.empty()) continue;
                bool has = false;
                for (auto const& member : folder.members)
                    if (_wcsicmp(member.c_str(), restoreName.c_str()) == 0) {
                        has = true;
                        break;
                    }
                if (!has) continue;
                ServerTree cur = ReadServerTree(s, true);
                if (!cur.root) cur = tree;
                auto candidates = CollectRailCandidates(s, cur);
                const RailCandidate* found = FindFolderCandidate(candidates, folder.key);
                if (!found) continue;
                if (FolderIsExpanded(found->element.get())) {
                    opened = true;
                    break;
                }
                FolderInfo info;
                info.raw = found->raw;
                info.key = folder.key;
                info.label = found->name.empty() ? found->raw : found->name;
                info.element = found->element;
                const auto before = NamesFromCandidates(candidates);
                if (!OpenFolder(s, info, info.element, before)) continue;
                bool seen = false;
                for (auto const& key : openedFolders)
                    if (key == folder.key) seen = true;
                if (!seen) openedFolders.push_back(folder.key);
                opened = true;
                break;
            }
            if (opened) {
                Wh_Log(L"directory: DM switch opened a folder that holds '%s'", restoreName.c_str());
                SleepShort(150);
            }
            if (!opened || !findRestore(probe)) {
                Wh_Log(L"directory: DM switch skipped: server tile '%s' is not in the rail",
                       restoreName.c_str());
                g_dmSwitchAllowedAt.store(now + 15000);
                return false;
            }
        }
    }

    size_t homeIndex = 0;
    bool homeFallback = false;
    auto home = FindDmHomeItem(s, tree, &homeIndex, &homeFallback);
    if (!home) {
        Wh_Log(L"directory scan: Direct Messages button not found in the server rail");
        g_dmSwitchAllowedAt.store(now + 15000);
        return false;
    }
    const LONG railRight = RailRightOf(tree, home.get());
    g_dmSwitchAllowedAt.store(now + 15000);
    dms.clear();
    bool clicked = false;
    bool dmConfirmed = false;
    auto readOnce = [&]() {
        const bool confirmed = DmViewActive(s, home.get()) || DmSidebarLooksOpen(s, railRight);
        dmConfirmed = dmConfirmed || confirmed;
        dms = ReadDmNames(s, false, confirmed, railRight);
    };
    auto tryHome = [&](bool postedOnly) -> bool {
        ServerTree fresh = ReadServerTree(s, true);
        if (!fresh.root) fresh = tree;
        winrt::com_ptr<IUIAutomationElement> target = FindDmHomeItem(s, fresh);
        if (!target) target = home;
        if (!target) return false;
        ClickMethod method = ClickMethod::None;
        if (postedOnly) {
            if (!IsIconic(s.discord) && PostClick(s, target.get())) method = ClickMethod::PostedClick;
        } else {
            method = ClickElement(s, target.get());
        }
        Wh_Log(L"directory: DM view switch: home='%s' index=%zu fallback=%d click=%d%s",
               ElementName(target.get()).c_str(), homeIndex, homeFallback ? 1 : 0,
               static_cast<int>(method), postedOnly ? L" (posted fallback)" : L"");
        if (method == ClickMethod::None) return false;
        clicked = true;
        for (int i = 0; i < 25 && !Stopping() && !g_jumpActive.load(); ++i) {
            SleepShort(100);
            readOnce();
            if (!dms.empty()) return true;
        }
        return false;
    };
    bool got = tryHome(false);
    if (!got && !g_jumpActive.load() && !Stopping()) got = tryHome(true);
    (void)got;
    if (clicked) {
        // A second read picks up rows that rendered just after the first.
        SleepShort(200);
        if (!g_jumpActive.load() && !Stopping()) {
            for (auto& name : ReadDmNames(s, false, dmConfirmed || DmViewActive(s, home.get()) ||
                                                          DmSidebarLooksOpen(s, railRight),
                                          railRight)) {
                bool seen = false;
                for (auto const& old : dms)
                    if (_wcsicmp(old.c_str(), name.c_str()) == 0) {
                        seen = true;
                        break;
                    }
                if (!seen) dms.push_back(std::move(name));
            }
        }
    }
    {
        wchar_t title[512]{};
        GetWindowTextW(s.discord, title, ARRAYSIZE(title));
        Wh_Log(L"directory: DM view read: %zu DMs, title='%s'", dms.size(), title);
    }
    SleepShort(120);

    if (clicked) {
        // The server rail stays in place while the DM sidebar shows, so the
        // same server row usually still works. Re-find it before each try.
        bool restored = false;
        for (int attempt = 0; attempt < 3 && !restored && !Stopping(); ++attempt) {
            winrt::com_ptr<IUIAutomationElement> target;
            if (!findRestore(target)) {
                Wh_Log(L"directory: DM restore target '%s' not found (attempt %d)",
                       restoreName.c_str(), attempt + 1);
                SleepShort(150);
                continue;
            }
            const ClickMethod click = ClickElement(s, target.get());
            Wh_Log(L"directory: DM restore: '%s' click=%d (attempt %d)", restoreName.c_str(),
                   static_cast<int>(click), attempt + 1);
            if (click == ClickMethod::None) {
                SleepShort(100);
                continue;
            }
            const int tries = click == ClickMethod::PostedClick ? 20 : 12;
            for (int i = 0; i < tries && !Stopping(); ++i) {
                SleepShort(100);
                wchar_t title[512]{};
                GetWindowTextW(s.discord, title, ARRAYSIZE(title));
                const std::wstring lowerTitle = Lower(StripBidi(title));
                if (!restoreName.empty() && TitlesName(lowerTitle, restoreLower)) {
                    restored = true;
                    break;
                }
                if (favoritesTarget &&
                    (lowerTitle.find(L"favorites") != std::wstring::npos ||
                     lowerTitle.find(L"favourites") != std::wstring::npos)) {
                    restored = true;
                    break;
                }
            }
        }
        if (!restored) Wh_Log(L"directory scan: could not restore the Discord server view");
        SleepShort(150);
    }
    g_lastDmRefreshAt.store(GetTickCount64());
    return true;
}

void ScanDiscordDirectory(Switcher& s) {
    ServerTree tree = ReadServerTree(s);
    CollectRailItems(s, tree);
    std::vector<RailCandidate> candidates = CollectRailCandidates(s, tree);
    if (!candidates.empty()) {
        static std::atomic<int> candidateLogs{0};
        if (candidateLogs.fetch_add(1) < 3) {
            for (auto const& c : candidates) {
                Wh_Log(L"directory: rail candidate folder=%d type=%d role='%s' raw='%s' clean='%s'",
                       c.folder ? 1 : 0, static_cast<int>(ElementType(c.element.get())),
                       ElementRole(c.element.get()).c_str(), c.raw.c_str(), c.name.c_str());
            }
        }
    }

    std::vector<FolderInfo> folders;
    std::vector<std::wstring> openedFolders;
    LearnFolderMembers(s, tree, candidates, folders, openedFolders);
    std::vector<std::wstring> servers = BuildServerNames(candidates, folders);

    auto home = FindDmHomeItem(s, tree);
    const LONG railRight = RailRightOf(tree, home.get());
    bool dmView = DmViewActive(s, home.get());
    if (!dmView && DmSidebarLooksOpen(s, railRight)) dmView = true;
    // Unmarked sidebar rows are read only when the DM view is confirmed by the
    // "Find or start a conversation" / "Direct Messages" elements or by the
    // selected home item, so a server channel sidebar is never read as DMs.
    const bool dmSidebarConfirmed =
        DmSidebarLooksOpen(s, railRight) || (home && IsSelectedItem(home.get()));

    wchar_t title[512]{};
    GetWindowTextW(s.discord, title, ARRAYSIZE(title));
    std::wstring selectedName;
    for (auto const& c : candidates) {
        if (!c.folder && IsSelectedItem(c.element.get())) {
            selectedName = c.name;
            break;
        }
    }
    if (selectedName.empty() && !dmView) {
        selectedName = SelectedServerFromTitle(servers, title);
        if (selectedName.empty()) {
            const std::wstring lowerTitle = Lower(StripBidi(title));
            if (lowerTitle.find(L"favorites") != std::wstring::npos ||
                lowerTitle.find(L"favourites") != std::wstring::npos)
                selectedName = L"Favorites";
        }
    }
    Wh_Log(L"directory scan: selected='%s' title='%s'", selectedName.c_str(), title);

    std::vector<std::wstring> dms = ReadDmNames(s, true, false, railRight);
    if (dms.empty() && dmSidebarConfirmed) dms = ReadDmNames(s, true, true, railRight);
    const ULONGLONG now = GetTickCount64();
    if (!dms.empty()) g_lastDmRefreshAt.store(now);
    const ULONGLONG lastDm = g_lastDmRefreshAt.load();
    // Refresh the DM list once per session and then every grab interval, so a
    // scan does not switch Discord's view on every keystroke. A switch that
    // runs but finds no DMs still records the time, so an empty DM list does
    // not start a switch on each scan.
    const bool dmDue = lastDm == 0 || now - lastDm >= g_grabIntervalMs.load();
    if (dms.empty() && dmDue) {
        std::vector<std::wstring> scraped;
        if (SwitchToDmViewAndRead(s, tree, selectedName, folders, scraped, openedFolders)) {
            dms = std::move(scraped);
        } else if (selectedName.empty()) {
            Wh_Log(L"directory scan: selected Discord server not found for DM view restore");
        }
    }
    CollapseFolders(s, folders, openedFolders);
    const bool hadEntries = !servers.empty() || !dms.empty();
    g_lastScanHadEntries.store(hadEntries);
    UpdateAutoDirectory(!servers.empty(), servers, !dms.empty(), dms);
    Wh_Log(L"directory scan: %zu servers, %zu DMs (rail candidates=%zu, dm view=%d)",
           servers.size(), dms.size(), candidates.size(), dmView ? 1 : 0);
    if (!hadEntries) LogScanRoot(s);
}

// Gives the foreground back to the window that had it before the scan.
void RestoreForeground(HWND foreground, HWND exclude) {
    if (foreground && foreground != exclude && IsWindow(foreground))
        SetForegroundWindow(foreground);
}

// A Discord started by the scan that is slow to show its window: wait for the
// window, then minimize it so it does not stay open after the grab.
DWORD WINAPI MinimizeSlowDiscordThread(void*) {
    for (int i = 0; i < 900 && !Stopping(); ++i) {
        HWND discord = FindDiscordWindow();
        if (!discord) {
            SleepShort(100);
            continue;
        }
        SleepShort(2000);
        HWND target = FindDiscordWindow();
        if (!target) target = discord;
        ShowWindow(target, SW_MINIMIZE);
        if (discord != target && IsWindow(discord)) ShowWindow(discord, SW_MINIMIZE);
        return 0;
    }
    return 0;
}

DWORD WINAPI DirectoryThread(void*) {
    struct Reset {
        ~Reset() { g_scanRunning.store(false); }
    } reset;
    if (Stopping()) return 0;
    HWND previousForeground = GetForegroundWindow();
    HWND discord = FindDiscordWindow();
    bool launchedByUs = false;
    if (!discord) {
        bool haveServers = false;
        for (auto const& entry : AutoDirectorySnapshot()) {
            if (entry.kind == kKindServer) haveServers = true;
        }
        if (!haveServers) haveServers = !ReadGuildListFile().empty();
        // When Discord is closed and the saved server list is empty, start it
        // minimized so the directory scan can read the servers and DMs.
        static std::atomic<ULONGLONG> lastLaunch{0};
        const ULONGLONG now = GetTickCount64();
        const ULONGLONG launchedAt = lastLaunch.load();
        if (!haveServers && (launchedAt == 0 || now - launchedAt > 60000)) {
            lastLaunch.store(now);
            Wh_Log(L"directory scan: Discord is not open, starting it minimized");
            const HINSTANCE launched =
                ShellExecuteW(nullptr, L"open", L"discord://", nullptr, nullptr, SW_SHOWMINNOACTIVE);
            if (reinterpret_cast<INT_PTR>(launched) <= 32) {
                Wh_Log(L"directory scan: could not start Discord (%lld)",
                       static_cast<long long>(reinterpret_cast<INT_PTR>(launched)));
            } else {
                launchedByUs = true;
                for (int i = 0; i < 250 && !Stopping(); ++i) {
                    SleepShort(100);
                    discord = FindDiscordWindow();
                    if (discord) break;
                }
                if (discord) {
                    ShowWindow(discord, SW_MINIMIZE);
                    RestoreForeground(previousForeground, discord);
                    SleepShort(2500);
                }
            }
        }
        if (!discord) {
            Wh_Log(L"directory scan: Discord window not found");
            if (launchedByUs) {
                // Very slow cold start: keep watching for the window and
                // minimize it when it shows, so it does not stay open.
                HANDLE helper = CreateThread(nullptr, 0, MinimizeSlowDiscordThread, nullptr, 0, nullptr);
                if (helper) CloseHandle(helper);
            }
            return 0;
        }
    }
    const bool wasIconic = IsIconic(discord) != FALSE;
    // Discord was minimized, or this scan started Discord (closed before):
    // show it behind other windows for the scan, then minimize it again when
    // the scan ends. A freshly started Discord can replace its main window
    // while it loads, so the window is looked up again when minimizing; this
    // is why a started Discord could stay open after the grab.
    struct RestoreMinimized {
        HWND window{};
        HWND foreground{};
        bool active = false;
        ~RestoreMinimized() {
            if (!active) return;
            HWND target = FindDiscordWindow();
            if (!target && window && IsWindow(window)) target = window;
            if (target) ShowWindow(target, SW_MINIMIZE);
            if (window && IsWindow(window) && window != target) ShowWindow(window, SW_MINIMIZE);
            if (foreground && foreground != target && IsWindow(foreground))
                SetForegroundWindow(foreground);
        }
    } minimized;
    if ((wasIconic || launchedByUs) && discord) {
        // A minimized window, or one started by this scan (for example after a
        // slow cold start), has no usable element bounds and ignores posted
        // clicks. Show it without activation at the bottom of the z-order for
        // the scan, then minimize it again when this thread ends.
        ShowWindow(discord, SW_SHOWNOACTIVATE);
        SetWindowPos(discord, HWND_BOTTOM, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        RestoreForeground(previousForeground, discord);
        minimized.window = discord;
        minimized.foreground = previousForeground;
        minimized.active = true;
        SleepShort(wasIconic ? 800 : 400);
    }
    ComScope com;
    Switcher s;
    if (!SetupSwitcher(s, discord)) return 0;
    if (Stopping()) return 0;
    ScanDiscordDirectory(s);
    if (launchedByUs) {
        // A new Discord window can replace the handled one while it loads;
        // the RestoreMinimized destructor looks the window up again and
        // minimizes it after this short pause.
        SleepShort(1500);
    }
    return 0;
}

void CleanupThreads();

// Starts one background directory read at most every grab interval while a
// "d " query is active.
void KickDirectoryScan() {
    // Recents only: do not fetch servers or DMs from Discord.
    if (g_searchMode.load() == 3) return;
    const ULONGLONG now = GetTickCount64();
    const ULONGLONG last = g_lastScanTick.load();
    if (g_jumpActive.load()) return;
    // Retry sooner while the scan finds nothing (Discord may still be loading
    // its accessibility tree, or may not be open yet).
    const ULONGLONG interval = g_grabIntervalMs.load();
    const ULONGLONG cooldown = g_lastScanHadEntries.load()
                                   ? interval
                                   : std::min<ULONGLONG>(interval, 3000);
    if (last != 0 && now - last < cooldown) return;
    if (g_scanRunning.exchange(true)) return;
    g_lastScanTick.store(now);
    CleanupThreads();
    if (Stopping()) {
        g_scanRunning.store(false);
        return;
    }
    HANDLE thread = CreateThread(nullptr, 0, DirectoryThread, nullptr, 0, nullptr);
    if (!thread) {
        g_scanRunning.store(false);
        return;
    }
    std::lock_guard lock(g_threadsMutex);
    g_threads.push_back(thread);
}

// Reads the Quick Switcher text box. Returns false when Discord does not
// expose a value for it.
bool ReadEditorText(IUIAutomationElement* field, std::wstring& text) {
    if (!field) return false;
    winrt::com_ptr<IUIAutomationValuePattern> valuePattern;
    if (SUCCEEDED(field->GetCurrentPatternAs(UIA_ValuePatternId, IID_IUIAutomationValuePattern,
                                             valuePattern.put_void())) &&
        valuePattern) {
        BSTR value = nullptr;
        if (SUCCEEDED(valuePattern->get_CurrentValue(&value))) {
            text = TakeBstr(value);
            return true;
        }
    }
    winrt::com_ptr<IUIAutomationTextPattern> textPattern;
    if (SUCCEEDED(field->GetCurrentPatternAs(UIA_TextPatternId, IID_IUIAutomationTextPattern,
                                             textPattern.put_void())) &&
        textPattern) {
        winrt::com_ptr<IUIAutomationTextRange> range;
        if (SUCCEEDED(textPattern->get_DocumentRange(range.put())) && range) {
            BSTR value = nullptr;
            if (SUCCEEDED(range->GetText(-1, &value))) {
                text = TakeBstr(value);
                return true;
            }
        }
    }
    return false;
}

bool FieldShowsQuery(IUIAutomationElement* field, const std::wstring& query) {
    std::wstring value;
    if (!ReadEditorText(field, value)) return true;  // cannot read: rely on the results list
    return Lower(Trim(StripBidi(value))) == Lower(Trim(StripBidi(query)));
}

// True when a Quick Switcher result label names the query. Result labels look
// like "general, text channel, Server" or "friend, direct message".
bool QueryInResults(const std::wstring& query, const std::vector<SwitcherItem>& items) {
    std::wstring needle = Lower(Trim(StripBidi(query)));
    size_t first = 0;
    while (first < needle.size() &&
           (needle[first] == L'*' || needle[first] == L'@' || needle[first] == L'#' ||
            needle[first] == L'!' || needle[first] == L' '))
        ++first;
    needle.erase(0, first);
    if (needle.empty()) return true;
    for (auto const& item : items)
        if (Lower(StripBidi(item.name)).find(needle) != std::wstring::npos) return true;
    return false;
}

bool TypeUnicode(Switcher const& s, const std::wstring& text) {
    std::vector<INPUT> batch;
    batch.reserve(64);
    auto addUnit = [&](wchar_t c) {
        INPUT down{};
        down.type = INPUT_KEYBOARD;
        down.ki.wScan = c;
        down.ki.dwFlags = KEYEVENTF_UNICODE;
        INPUT up = down;
        up.ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
        batch.push_back(down);
        batch.push_back(up);
    };
    auto flush = [&]() -> bool {
        if (batch.empty()) return true;
        if (!DiscordForeground(s) || !SendKeys(batch.data(), static_cast<UINT>(batch.size()))) return false;
        batch.clear();
        return true;
    };
    for (size_t i = 0; i < text.size(); ++i) {
        const wchar_t c = text[i];
        addUnit(c);
        // Keep a surrogate pair in the same batch.
        if (c >= 0xD800 && c <= 0xDBFF && i + 1 < text.size() && text[i + 1] >= 0xDC00 &&
            text[i + 1] <= 0xDFFF)
            addUnit(text[++i]);
        if (batch.size() >= 60 && !flush()) return false;
    }
    return flush();
}

bool OpenSwitcher(Switcher& s, winrt::com_ptr<IUIAutomationElement>& field) {
    for (int attempt = 0; attempt < 4 && DiscordForeground(s) && !Stopping(); ++attempt) {
        if (!CtrlK()) return false;
        for (int i = 0; i < 20; ++i) {  // up to 600 ms per attempt
            if (!DiscordForeground(s) || Stopping()) return false;
            SleepShort(30);
            winrt::com_ptr<IUIAutomationElement> focused;
            if (FocusedElement(s, focused) && ElementType(focused.get()) == UIA_ComboBoxControlTypeId) {
                field = focused;
                return true;
            }
        }
    }
    return false;
}

void DismissSwitcher(Switcher const& s) {
    if (DiscordForeground(s)) {
        TapKey(VK_ESCAPE);
        SleepShort(80);
    }
}

// The Quick Switcher is open only while its input keeps focus.
bool WaitForSwitcherClose(Switcher const& s) {
    for (int i = 0; i < 40 && !Stopping(); ++i) {  // up to 1.6 s
        SleepShort(40);
        if (!DiscordForeground(s)) return false;
        winrt::com_ptr<IUIAutomationElement> focused;
        if (!FocusedElement(s, focused) || !focused) continue;
        if (ElementType(focused.get()) != UIA_ComboBoxControlTypeId) return true;
    }
    return false;
}

struct PickHint {
    std::wstring serverName;   // "My Server" for a server result
};

// "My Server" from "My Server, server" or "*My Server, server".
std::wstring FirstField(const std::wstring& label) {
    const size_t comma = label.find(L',');
    std::wstring first = Trim(StripBidi(comma == std::wstring::npos ? label : label.substr(0, comma)));
    size_t start = 0;
    while (start < first.size() && (first[start] == L'#' || first[start] == L'*'))
        ++start;
    return Trim(first.substr(start));
}

enum class PickMatch { NoHint, Matched, NotFound };
struct PickResult {
    PickMatch match = PickMatch::NoHint;
    const SwitcherItem* item = nullptr;
};

// Finds the result row for the requested server. NoHint means "use Discord's
// top result"; NotFound means the caller asked for a named result and the list
// has none, so the caller must close the switcher instead of opening another
// result.
PickResult FindWanted(const std::vector<SwitcherItem>& items, const std::wstring& query,
                      const PickHint& hint) {
    const std::wstring lowerServer = Lower(StripBidi(hint.serverName));
    const std::wstring lowerQuery = Lower(Trim(StripBidi(query)));
    const bool serverQuery = !lowerServer.empty() && !lowerQuery.empty() && lowerQuery[0] == L'*';
    if (!serverQuery) return {PickMatch::NoHint, nullptr};

    // The server name must be the whole first label field (or the whole
    // label), never another row's server column.
    for (auto const& item : items) {
        if (Lower(FirstField(item.name)) == lowerServer ||
            Lower(Trim(StripBidi(item.name))) == lowerServer)
            return {PickMatch::Matched, &item};
    }
    return {PickMatch::NotFound, nullptr};
}

// Walks Discord's highlight down to the wanted result, then presses Enter.
// With no wanted result, Enter opens Discord's top result.
bool PickWanted(Switcher& s, const std::vector<SwitcherItem>& items, const SwitcherItem* wanted) {
    if (!wanted) return TapKey(VK_RETURN);
    for (size_t step = 0; step <= items.size() && !Stopping(); ++step) {
        if (!DiscordForeground(s)) return false;
        winrt::com_ptr<IUIAutomationElement> focused;
        if (FocusedElement(s, focused) && ElementAutomationId(focused.get()) == wanted->id)
            return TapKey(VK_RETURN);
        if (!TapKey(VK_DOWN)) return false;
        SleepShort(60);
    }
    return false;
}

// Opens the Quick Switcher, types query, waits for the result list to answer
// the query, and opens the wanted (or top) result. Returns true only after the
// Quick Switcher closes. It never types unless the Quick Switcher took focus.
//
// Discord keeps its recent conversations listed for a while after typing, so
// an unchanged list counts only when it is not the opening list and either
// names the query or contains the wanted server. Opening the switcher's stale
// top row would open the wrong chat.
bool SwitchTo(Switcher& s, const std::wstring& query, const PickHint& hint = {}) {
    if (query.empty() || !DiscordForeground(s)) return false;
    winrt::com_ptr<IUIAutomationElement> field;
    if (!OpenSwitcher(s, field)) {
        Wh_Log(L"quick switcher did not open");
        return false;  // do not press Esc unless the switcher is confirmed open
    }

    // Read the opening list before typing so the recent conversations can be
    // told apart from the answer list. Stop after two equal non-empty reads.
    std::wstring opened;
    for (int i = 0; i < 10 && DiscordForeground(s) && !Stopping(); ++i) {
        SleepShort(60);
        const std::wstring reading = SwitcherResults(s);
        if (reading.empty()) continue;
        if (reading == opened) break;
        opened = reading;
    }
    if (!DiscordForeground(s) || Stopping()) return false;
    if (!TypeUnicode(s, query)) {
        Wh_Log(L"quick switcher: could not type");
        DismissSwitcher(s);
        return false;
    }

    bool accepted = false;
    bool hasQuery = false;
    bool lastNamed = false;
    std::wstring previous;
    std::vector<SwitcherItem> finalItems, lastItems;
    const ULONGLONG start = GetTickCount64();
    while (GetTickCount64() - start < 4000 && !Stopping()) {
        SleepShort(50);
        if (!DiscordForeground(s)) return false;
        const ULONGLONG elapsed = GetTickCount64() - start;
        if (!FieldShowsQuery(field.get(), query)) {
            previous.clear();
            hasQuery = false;
            lastNamed = false;
            lastItems.clear();
            continue;
        }
        hasQuery = true;
        std::vector<SwitcherItem> items;
        const std::wstring current = SwitcherResults(s, &items);
        if (current.empty()) {
            previous.clear();
            lastNamed = false;
            lastItems.clear();
            continue;
        }
        const PickResult pick = FindWanted(items, query, hint);
        const bool named = pick.match == PickMatch::NoHint ? QueryInResults(query, items)
                                                           : pick.match == PickMatch::Matched;
        lastNamed = named;
        lastItems = items;
        // The unchanged opening list counts only when it already holds the
        // exact server, or after 1.5 s for a list that names the query
        // (Discord may return the same rows as the recents list).
        const bool notOpening = current != opened || pick.match == PickMatch::Matched || elapsed >= 1500;
        if (named && current == previous && notOpening) {
            accepted = true;
            finalItems = std::move(items);
            break;
        }
        previous = current;
    }
    if (!accepted && hasQuery && lastNamed && !lastItems.empty()) {
        // Out of time: accept the last list, which names the query or the
        // wanted server.
        accepted = true;
        finalItems = std::move(lastItems);
    }
    if (!accepted) {
        Wh_Log(L"quick switcher: no result for the query");
        DismissSwitcher(s);
        return false;
    }

    const PickResult pick = FindWanted(finalItems, query, hint);
    if (pick.match == PickMatch::NotFound) {
        Wh_Log(L"quick switcher: requested server not in the results");
        DismissSwitcher(s);
        return false;
    }
    if (!PickWanted(s, finalItems, pick.item) || !WaitForSwitcherClose(s)) {
        DismissSwitcher(s);
        Wh_Log(L"quick switcher: selection did not close");
        return false;
    }
    return true;
}

// ---- Quick Switcher plan ----
struct Destination {
    std::wstring serverName;   // "My Server" without the prefix
    std::wstring query;        // Quick Switcher query, e.g. "*My Server"
};

Destination PlanDestination(const std::wstring& target, bool rawQuery) {
    Destination plan;
    plan.query = target;
    if (!rawQuery && target.size() > 1 && target[0] == L'*') plan.serverName = target.substr(1);
    return plan;
}

// Waits until Discord's window title shows the server as a whole title part.
// A failed check counts as a failed jump.
bool WaitForServerTitle(Switcher const& s, const std::wstring& serverName) {
    const std::wstring want = Lower(StripBidi(serverName));
    if (want.empty()) return true;
    for (int i = 0; i < 80 && !Stopping(); ++i) {  // up to 2 s
        if (!DiscordForeground(s)) return false;
        wchar_t title[512]{};
        GetWindowTextW(s.discord, title, ARRAYSIZE(title));
        if (TitlesName(Lower(StripBidi(title)), want)) {
            SleepShort(80);
            return true;
        }
        SleepShort(25);
    }
    Wh_Log(L"Discord title did not show the server");
    return false;
}

bool BringDiscordToFront(Switcher const& s) {
    if (!s.discord) return false;
    if (IsIconic(s.discord)) ShowWindow(s.discord, SW_RESTORE);
    if (GetForegroundWindow() != s.discord) {
        if (!SetForegroundWindow(s.discord)) {
            TapKey(VK_MENU);
            SetForegroundWindow(s.discord);
        }
    }
    for (int i = 0; i < 160 && !Stopping(); ++i) {  // up to 4 s
        if (DiscordForeground(s)) {
            SleepShort(100);
            return DiscordForeground(s);
        }
        if (i % 40 == 0) {
            TapKey(VK_MENU);
            SetForegroundWindow(s.discord);
        }
        SleepShort(25);
    }
    Wh_Log(L"Discord did not take the foreground");
    return false;
}

DWORD WINAPI LaunchThread(void* param) {
    std::unique_ptr<LaunchRequest> request(static_cast<LaunchRequest*>(param));
    const std::wstring target = request->target;
    const bool rawQuery = request->rawQuery;

    struct JumpGuard {
        JumpGuard() { g_jumpActive.store(true); }
        ~JumpGuard() { g_jumpActive.store(false); }
    } jumpGuard;
    std::unique_lock<std::mutex> uiLock(g_discordUiMutex);

    HWND discord = FindDiscordWindow();
    if (!discord) {
        const HINSTANCE launched = ShellExecuteW(nullptr, L"open", L"discord://", nullptr, nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<INT_PTR>(launched) <= 32) {
            Wh_Log(L"could not start Discord");
            return 0;
        }
        for (int i = 0; i < 150 && !discord && !Stopping(); ++i) {  // up to 15 s
            SleepShort(100);
            discord = FindDiscordWindow();
        }
        if (discord) SleepShort(500);  // let the Discord UI finish opening
    }
    if (!discord || Stopping()) {
        if (!Stopping()) Wh_Log(L"Discord window not found");
        return 0;
    }

    bool success = false;
    {
        ComScope com;
        Switcher switcher;
        if (SetupSwitcher(switcher, discord) && BringDiscordToFront(switcher)) {
            const Destination plan = PlanDestination(target, rawQuery);
            PickHint hint;
            hint.serverName = plan.serverName;
            success = SwitchTo(switcher, plan.query, hint);
            // A server jump must show the server in the window title too.
            if (success && !plan.serverName.empty() && !plan.query.empty() &&
                plan.query[0] == L'*')
                success = WaitForServerTitle(switcher, plan.serverName);
        }
    }
    if (success) Remember(target, rawQuery);
    return 0;
}

// ---- UI ----
wuxm::SolidColorBrush Brush(BYTE a, BYTE r, BYTE g, BYTE b) {
    return wuxm::SolidColorBrush{winrt::Windows::UI::ColorHelper::FromArgb(a, r, g, b)};
}

double UiScale() {
    if (!g_box) return 1.0;
    return std::clamp(g_box.FontSize() / 14.0, 0.75, 2.0);
}

// Solid text color for the overlay. The base mod's automatic text contrast
// paints its own text with a background-sampled image brush; the overlay is
// kept out of that pass, so it uses a plain theme color instead.
wuxm::SolidColorBrush TextColor() {
    const bool light = g_box && g_box.ActualTheme() == wux::ElementTheme::Light;
    const BYTE value = light ? 0x1A : 0xFF;
    return Brush(0xFF, value, value, value);
}

wuxc::TextBlock Text(std::wstring const& value, double size, double opacity) {
    wuxc::TextBlock text;
    text.Text(value);
    text.FontSize(size * UiScale());
    text.Opacity(opacity);
    text.Foreground(TextColor());
    text.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    return text;
}

wux::UIElement Logo(double dip, double gap) {
    const double size = dip * UiScale();
    const double margin = gap * UiScale();
    if (auto source = LogoSource(size)) {
        wuxc::Image image;
        image.Source(source);
        image.Width(size);
        image.Height(size);
        image.Margin(wux::ThicknessHelper::FromLengths(0, 0, margin, 0));
        image.VerticalAlignment(wux::VerticalAlignment::Center);
        return image;
    }
    wuxc::FontIcon icon;
    icon.Glyph(L"\uE8BD");  // message bubble fallback when Discord's icon is missing
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    icon.FontSize(size * 0.9);
    icon.Foreground(TextColor());
    icon.Opacity(0.7);
    icon.Width(size);
    icon.Height(size);
    icon.Margin(wux::ThicknessHelper::FromLengths(0, 0, margin, 0));
    icon.VerticalAlignment(wux::VerticalAlignment::Center);
    icon.HorizontalAlignment(wux::HorizontalAlignment::Center);
    return icon;
}

// Keeps the overlay aligned with the base root's content box and its search
// bar row; the overlay's spacer row stands in for that row.
void SyncOverlayLayout() {
    if (!g_root || !g_overlay || !g_overlaySpacer) return;
    const auto margin = g_root.Margin();
    const auto currentMargin = g_overlay.Margin();
    if (currentMargin.Left != margin.Left || currentMargin.Top != margin.Top ||
        currentMargin.Right != margin.Right || currentMargin.Bottom != margin.Bottom)
        g_overlay.Margin(margin);
    const auto padding = g_root.Padding();
    const auto currentPadding = g_overlay.Padding();
    if (currentPadding.Left != padding.Left || currentPadding.Top != padding.Top ||
        currentPadding.Right != padding.Right || currentPadding.Bottom != padding.Bottom)
        g_overlay.Padding(padding);
    double row0 = 0;
    if (g_root.RowDefinitions().Size() >= 1)
        row0 = g_root.RowDefinitions().GetAt(0).ActualHeight();
    if (row0 <= 0 && g_root.Children().Size() >= 1) {
        if (auto first = g_root.Children().GetAt(0).try_as<wux::FrameworkElement>()) {
            if (first.ActualHeight() > 0)
                row0 = first.ActualHeight() + first.Margin().Top + first.Margin().Bottom;
        }
    }
    if (row0 > 0 && std::abs(row0 - g_overlaySpacerHeight) > 0.5) {
        g_overlaySpacerHeight = row0;
        g_overlaySpacer.Height(
            wux::GridLengthHelper::FromValueAndType(row0, wux::GridUnitType::Pixel));
    }
}

// Sets a property only when it changes, so repeated calls do not invalidate
// layout or redraw the base results area.
void SetElementShown(wux::UIElement const& element, wux::Visibility visibility, double opacity,
                     bool hitTest) {
    if (element.Visibility() != visibility) element.Visibility(visibility);
    if (element.Opacity() != opacity) element.Opacity(opacity);
    if (element.IsHitTestVisible() != hitTest) element.IsHitTestVisible(hitTest);
}

void ShowBase(bool show) {
    if (!g_overlay) return;
    SyncOverlayLayout();
    if (show) {
        if (g_baseCaptured) {
            if (g_resultsGrid)
                SetElementShown(g_resultsGrid, g_savedResultsVisibility, g_savedResultsOpacity,
                                g_savedResultsHit);
            if (g_footer)
                SetElementShown(g_footer, g_savedFooterVisibility, g_savedFooterOpacity,
                                g_savedFooterHit);
            g_baseCaptured = false;
        }
        if (g_overlay.Visibility() != wux::Visibility::Collapsed)
            g_overlay.Visibility(wux::Visibility::Collapsed);
    } else {
        if (!g_baseCaptured && g_resultsGrid && g_footer) {
            // Remember the base state once, so the restore matches it.
            g_savedResultsVisibility = g_resultsGrid.Visibility();
            g_savedResultsOpacity = g_resultsGrid.Opacity();
            g_savedResultsHit = g_resultsGrid.IsHitTestVisible();
            g_savedFooterVisibility = g_footer.Visibility();
            g_savedFooterOpacity = g_footer.Opacity();
            g_savedFooterHit = g_footer.IsHitTestVisible();
            g_baseCaptured = true;
        }
        // Hide both Visibility and Opacity: the base mod may set its results
        // panel back to Visible while the Discord list is showing.
        if (g_resultsGrid) SetElementShown(g_resultsGrid, wux::Visibility::Collapsed, 0, false);
        if (g_footer) SetElementShown(g_footer, wux::Visibility::Collapsed, 0, false);
        if (g_overlay.Visibility() != wux::Visibility::Visible)
            g_overlay.Visibility(wux::Visibility::Visible);
    }
}

void ClearRows() {
    for (auto& row : g_rows) row.click.revoke();
    g_rows.clear();
    if (g_list) g_list.Children().Clear();
}

// Updates one built row in place. Properties are set only when they change,
// so Paint and same-list refreshes do not redraw the row.
void UpdateRow(RowWidget& row, const Result& r, bool selected, bool light) {
    if (!row.button) return;
    if (std::wstring{row.title.Text()} != r.title) row.title.Text(r.title);
    if (std::wstring{row.subtitle.Text()} != r.subtitle) row.subtitle.Text(r.subtitle);
    const bool wantHeading = r.heading;
    if (row.style != static_cast<int>(wantHeading) || row.light != light) {
        row.style = wantHeading ? 1 : 0;
        row.light = light;
        row.selected = !selected;
        row.title.Foreground(TextColor());
        row.subtitle.Foreground(TextColor());
        auto transparent = Brush(0, 0, 0, 0);
        auto resources = row.button.Resources();
        if (wantHeading) {
            row.logo.Visibility(wux::Visibility::Collapsed);
            row.subtitle.Visibility(wux::Visibility::Collapsed);
            row.title.FontSize(11 * UiScale());
            row.title.Opacity(0.55);
            row.title.Margin(wux::ThicknessHelper::FromLengths(2, 0, 0, 0));
            row.button.Padding(wux::ThicknessHelper::FromLengths(12, 8, 10, 2));
            resources.Insert(winrt::box_value(L"ButtonBackgroundPointerOver"), transparent);
            resources.Insert(winrt::box_value(L"ButtonBackgroundPressed"), transparent);
            resources.Insert(winrt::box_value(L"ButtonBorderBrushPointerOver"), transparent);
            resources.Insert(winrt::box_value(L"ButtonBorderBrushPressed"), transparent);
        } else {
            row.logo.Visibility(wux::Visibility::Visible);
            row.subtitle.Visibility(wux::Visibility::Visible);
            row.title.FontSize(12.5 * UiScale());
            row.title.Opacity(1);
            row.title.Margin(wux::ThicknessHelper::FromUniformLength(0));
            row.button.Padding(wux::ThicknessHelper::FromLengths(10, 6, 10, 6));
            const BYTE value = light ? 0 : 255;
            const BYTE selectedAlpha = light ? 0x18 : 0x28;
            resources.Insert(winrt::box_value(L"ButtonBackgroundPointerOver"),
                             Brush(selectedAlpha, value, value, value));
            resources.Insert(winrt::box_value(L"ButtonBackgroundPressed"),
                             Brush(light ? 0x22 : 0x1E, value, value, value));
            auto border = Brush(selectedAlpha + (light ? 0x10 : 0x18), value, value, value);
            resources.Insert(winrt::box_value(L"ButtonBorderBrushPointerOver"), border);
            resources.Insert(winrt::box_value(L"ButtonBorderBrushPressed"), border);
        }
    }
    if (row.selected != selected) {
        row.selected = selected;
        const bool on = selected && !wantHeading;
        const BYTE value = light ? 0 : 255;
        const BYTE selectedAlpha = light ? 0x18 : 0x28;
        row.button.Background(on ? Brush(selectedAlpha, value, value, value) : Brush(0, 0, 0, 0));
        row.button.BorderBrush(on ? Brush(selectedAlpha + (light ? 0x10 : 0x18), value, value, value)
                                  : Brush(0, 0, 0, 0));
        if (!on) {
            try {
                wux::VisualStateManager::GoToState(row.button, L"Normal", false);
            } catch (...) {
            }
        }
    }
}

void Paint() {
    if (!g_box) return;
    const bool light = g_box.ActualTheme() == wux::ElementTheme::Light;
    const size_t count = std::min(g_rows.size(), g_results.size());
    for (size_t i = 0; i < count; ++i)
        UpdateRow(g_rows[i], g_results[i], static_cast<int>(i) == g_selected, light);
}

void BringSelectedIntoView() {
    if (g_selected >= 0 && g_selected < static_cast<int>(g_rows.size()))
        g_rows[g_selected].button.StartBringIntoView();
}

// Index of the first row that can be selected, or -1.
int FirstSelectable() {
    for (size_t i = 0; i < g_results.size(); ++i)
        if (!g_results[i].heading) return static_cast<int>(i);
    return -1;
}

// Moves the selection by step rows and skips headings. Stays at the ends.
int MoveSelection(int from, int step) {
    int index = from;
    for (;;) {
        index += step;
        if (index < 0 || index >= static_cast<int>(g_results.size())) return from;
        if (!g_results[index].heading) return index;
    }
}

void StopThread(HANDLE thread) {
    if (!thread) return;
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
}

void CleanupThreads() {
    std::lock_guard lock(g_threadsMutex);
    std::erase_if(g_threads, [](HANDLE thread) {
        if (WaitForSingleObject(thread, 0) != WAIT_OBJECT_0) return false;
        CloseHandle(thread);
        return true;
    });
}

void Activate(int index) {
    if (!g_host || index < 0 || index >= static_cast<int>(g_results.size())) return;
    if (g_results[index].heading) return;
    auto* request = new LaunchRequest{g_results[index].target, g_results[index].rawQuery};
    CleanupThreads();
    HANDLE thread = CreateThread(nullptr, 0, LaunchThread, request, 0, nullptr);
    if (!thread) {
        delete request;
        return;
    }
    {
        std::lock_guard lock(g_threadsMutex);
        g_threads.push_back(thread);
    }
    g_active = false;
    g_timer.Stop();
    PostMessageW(g_host, WM_CLOSE, 0, 0);  // the base mod hides its window
}

RowWidget MakeRow(size_t index) {
    RowWidget row;
    wuxc::Grid grid;
    wuxc::ColumnDefinition iconColumn, textColumn;
    iconColumn.Width(wux::GridLengthHelper::Auto());
    textColumn.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
    grid.ColumnDefinitions().Append(iconColumn);
    grid.ColumnDefinitions().Append(textColumn);
    row.logo = Logo(24, 10);
    grid.Children().Append(row.logo);
    wuxc::StackPanel labels;
    labels.VerticalAlignment(wux::VerticalAlignment::Center);
    row.title = Text(L"", 12.5, 1);
    row.title.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    labels.Children().Append(row.title);
    row.subtitle = Text(L"", 10.5, 0.45);
    labels.Children().Append(row.subtitle);
    wuxc::Grid::SetColumn(labels, 1);
    grid.Children().Append(labels);
    row.button = wuxc::Button{};
    row.button.Content(grid);
    row.button.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    row.button.HorizontalContentAlignment(wux::HorizontalAlignment::Left);
    row.button.Padding(wux::ThicknessHelper::FromLengths(10, 6, 10, 6));
    row.button.Margin(wux::ThicknessHelper::FromLengths(2, 1, 2, 1));
    row.button.CornerRadius(wux::CornerRadius{6, 6, 6, 6});
    row.button.BorderThickness(wux::ThicknessHelper::FromUniformLength(1));
    row.button.Background(Brush(0, 0, 0, 0));
    row.button.BorderBrush(Brush(0, 0, 0, 0));
    row.button.MinHeight(0);
    row.button.IsTabStop(false);
    row.button.AllowFocusOnInteraction(false);
    // The handler keeps its row position: rows keep their index while the list
    // is updated in place, and a removed row's handler is revoked.
    row.click = row.button.Click(winrt::auto_revoke, [index](auto&&, auto&&) {
        Activate(static_cast<int>(index));
    });
    return row;
}

bool SameResults(const std::vector<Result>& a, const std::vector<Result>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i].heading != b[i].heading || a[i].title != b[i].title ||
            a[i].subtitle != b[i].subtitle || a[i].target != b[i].target ||
            a[i].rawQuery != b[i].rawQuery)
            return false;
    }
    return true;
}

void OnText() {
    if (!g_box || !g_list) return;
    const std::wstring text{g_box.Text()};
    const bool discordQuery = IsDiscordSearchText(text);
    std::vector<Result> fresh;
    if (discordQuery) {
        g_seenDirectoryGeneration = g_directoryGeneration.load();
        fresh = FindResults(Trim(text.substr(2)));
        KickDirectoryScan();
    }
    // Same rows as the list on screen: keep the built rows, so typing and
    // directory refreshes do not clear and rebuild the list for no change.
    const bool same = discordQuery && g_active && SameResults(fresh, g_results);
    g_results = std::move(fresh);
    g_active = !g_results.empty();
    if (same) {
        ShowBase(false);
        Paint();
        g_timer.Start();
        return;
    }
    ShowBase(!g_active);
    if (!discordQuery || !g_active) {
        ClearRows();
        g_selected = -1;
        if (!discordQuery) {
            g_timer.Stop();
        } else {
            g_timer.Start();  // keep ticking so new directory entries appear
        }
        return;
    }

    const bool light = g_box.ActualTheme() == wux::ElementTheme::Light;
    g_lastThemeTag = static_cast<int>(g_box.ActualTheme());
    const size_t wanted = g_results.size();
    // Reuse the built rows: add or remove rows at the end only, then set the
    // changed text and style. Clearing and rebuilding all rows on each
    // keystroke made the list flicker.
    while (g_rows.size() < wanted) {
        RowWidget row = MakeRow(g_rows.size());
        g_list.Children().Append(row.button);
        g_rows.push_back(std::move(row));
    }
    while (g_rows.size() > wanted) {
        g_rows.back().click.revoke();
        g_list.Children().RemoveAt(static_cast<uint32_t>(g_rows.size() - 1));
        g_rows.pop_back();
    }
    g_selected = FirstSelectable();
    for (size_t i = 0; i < wanted; ++i)
        UpdateRow(g_rows[i], g_results[i], static_cast<int>(i) == g_selected, light);
    if (g_scroll) {
        try {
            if (g_scroll.VerticalOffset() != 0) g_scroll.ChangeView(nullptr, 0.0, nullptr, true);
        } catch (...) {
        }
    }
    g_timer.Start();
}

void UnregisterVisibilityCallback(wux::UIElement const& element, int64_t& token) {
    if (element && token) {
        try {
            element.UnregisterPropertyChangedCallback(wux::UIElement::VisibilityProperty(), token);
        } catch (...) {
        }
    }
    token = 0;
}

void Unbind() {
    if (!g_box) return;
    g_textChanged.revoke();
    g_tick.revoke();
    g_timer.Stop();
    ClearRows();
    UnregisterVisibilityCallback(g_resultsGrid, g_resultsVisibilityToken);
    UnregisterVisibilityCallback(g_footer, g_footerVisibilityToken);
    if (g_overlay) {
        ShowBase(true);
        if (auto parent = wuxm::VisualTreeHelper::GetParent(g_overlay).try_as<wuxc::Panel>()) {
            uint32_t index = 0;
            if (parent.Children().IndexOf(g_overlay, index)) parent.Children().RemoveAt(index);
        }
    }
    g_overlay = nullptr;
    g_overlaySpacer = nullptr;
    g_overlaySpacerHeight = -1;
    g_root = g_resultsGrid = nullptr;
    g_footer = nullptr;
    g_box = nullptr;
    g_list = nullptr;
    g_scroll = nullptr;
    g_timer = nullptr;
    g_logoCache.clear();
    g_active = false;
    g_selected = -1;
}

void Bind(wuxc::TextBox const& box) try {
    wux::DependencyObject node = box;
    while (node) {
        auto element = node.try_as<wux::FrameworkElement>();
        if (element && element.Name() == kRootName) break;
        node = wuxm::VisualTreeHelper::GetParent(node);
    }
    if (!node) return;
    auto root = node.as<wuxc::Grid>();
    if (root.Children().Size() < 3) {
        Wh_Log(L"unexpected start-everything layout: root has %u children", root.Children().Size());
        return;
    }
    auto results = root.Children().GetAt(1).try_as<wuxc::Grid>();
    auto footer = root.Children().GetAt(2).try_as<wux::FrameworkElement>();
    if (!results || !footer) {
        Wh_Log(L"unexpected start-everything layout: results or footer changed");
        return;
    }
    // The overlay is a sibling of the base results grid (a child of the window
    // root panel), not a child of the results grid. The base mod's automatic
    // text contrast recolours every text element under its results grid with a
    // background map brush whose offsets do not follow this overlay's scroll
    // view, which made the overlay text smear and flicker while typing and
    // scrolling. Outside that grid, the overlay keeps its own plain color.
    auto owner = wuxm::VisualTreeHelper::GetParent(root).try_as<wuxc::Panel>();
    if (!owner) {
        Wh_Log(L"unexpected start-everything layout: window root panel not found");
        return;
    }
    g_box = box;
    g_root = root;
    g_resultsGrid = results;
    g_footer = footer;

    g_overlay = wuxc::Grid{};
    // Same box and padding as the base root, with a spacer row as tall as the
    // base search bar row, so the overlay rows line up with the base results
    // area and footer.
    g_overlay.Margin(g_root.Margin());
    g_overlay.Padding(g_root.Padding());
    g_overlay.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    g_overlay.VerticalAlignment(wux::VerticalAlignment::Stretch);
    wuxc::RowDefinition spacer, head, body, hints;
    spacer.Height(wux::GridLengthHelper::FromValueAndType(48, wux::GridUnitType::Pixel));
    head.Height(wux::GridLengthHelper::Auto());
    body.Height(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
    hints.Height(wux::GridLengthHelper::Auto());
    g_overlay.RowDefinitions().Append(spacer);
    g_overlay.RowDefinitions().Append(head);
    g_overlay.RowDefinitions().Append(body);
    g_overlay.RowDefinitions().Append(hints);
    g_overlaySpacer = spacer;
    g_overlaySpacerHeight = 48;

    wuxc::StackPanel header;
    header.Orientation(wuxc::Orientation::Horizontal);
    header.Margin(wux::ThicknessHelper::FromLengths(12, 5, 10, 11));
    header.Children().Append(Logo(14, 6));
    auto headerText = Text(L"Discord", 11, 0.65);
    headerText.VerticalAlignment(wux::VerticalAlignment::Center);
    header.Children().Append(headerText);
    wuxc::Grid::SetRow(header, 1);
    g_overlay.Children().Append(header);

    g_list = wuxc::StackPanel{};
    g_scroll = wuxc::ScrollViewer{};
    g_scroll.IsTabStop(false);
    g_scroll.HorizontalScrollBarVisibility(wuxc::ScrollBarVisibility::Disabled);
    g_scroll.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Auto);
    g_scroll.Content(g_list);
    wuxc::Grid::SetRow(g_scroll, 2);
    g_overlay.Children().Append(g_scroll);

    wuxc::StackPanel footerHints;
    footerHints.Orientation(wuxc::Orientation::Horizontal);
    footerHints.HorizontalAlignment(wux::HorizontalAlignment::Right);
    footerHints.Margin(wux::ThicknessHelper::FromLengths(10, 6, 10, 2));
    footerHints.Children().Append(Text(
        L"\u2191\u2193 Select    Tab Autofill    Enter Open    Ctrl+Enter Favorite    Esc Clear / Close",
        10, 0.45));
    wuxc::Grid::SetRow(footerHints, 3);
    g_overlay.Children().Append(footerHints);

    g_overlay.Visibility(wux::Visibility::Collapsed);
    owner.Children().Append(g_overlay);

    // Hide the base results in the same frame they are shown again: the base
    // mod updates its results asynchronously while a "d " query is active, and
    // both lists on screen at once look like a flicker.
    auto hideBaseWhenShown = [](wux::DependencyObject const& sender,
                                wux::DependencyProperty const&) {
        try {
            if (!g_active) return;
            auto element = sender.try_as<wux::UIElement>();
            if (element && element.Visibility() == wux::Visibility::Visible) ShowBase(false);
        } catch (...) {
        }
    };
    g_resultsVisibilityToken = g_resultsGrid.RegisterPropertyChangedCallback(
        wux::UIElement::VisibilityProperty(), hideBaseWhenShown);
    g_footerVisibilityToken = g_footer.RegisterPropertyChangedCallback(
        wux::UIElement::VisibilityProperty(), hideBaseWhenShown);

    // The base mod may open a file preview or reset its results panel while
    // the Discord list covers it.
    g_timer = wux::DispatcherTimer{};
    g_timer.Interval(std::chrono::milliseconds(100));
    g_tick = g_timer.Tick(winrt::auto_revoke, [](auto&&, auto&&) {
        try {
            if (!g_box) return;
            SyncOverlayLayout();
            if (g_active && static_cast<int>(g_box.ActualTheme()) != g_lastThemeTag) {
                g_lastThemeTag = static_cast<int>(g_box.ActualTheme());
                Paint();
            }
            if (IsDiscordSearchText(std::wstring{g_box.Text()})) KickDirectoryScan();
            const unsigned long long generation = g_directoryGeneration.load();
            if (generation != g_seenDirectoryGeneration) {
                g_seenDirectoryGeneration = generation;
                const std::wstring text{g_box.Text()};
                if (IsDiscordSearchText(text)) {
                    const int keep = g_selected;
                    OnText();
                    if (keep >= 0 && keep < static_cast<int>(g_results.size()) &&
                        !g_results[keep].heading) {
                        g_selected = keep;
                        Paint();
                        BringSelectedIntoView();
                    }
                }
            }
            if (!g_active || !g_box) return;
            if ((g_resultsGrid && g_resultsGrid.Visibility() != wux::Visibility::Collapsed) ||
                (g_footer && g_footer.Visibility() != wux::Visibility::Collapsed) ||
                (g_resultsGrid && g_resultsGrid.Opacity() != 0) ||
                (g_footer && g_footer.Opacity() != 0))
                ShowBase(false);
            for (auto const& popup : wuxm::VisualTreeHelper::GetOpenPopupsForXamlRoot(g_box.XamlRoot()))
                if (!popup.IsLightDismissEnabled()) popup.IsOpen(false);
        } catch (...) {
        }
    });
    g_textChanged = g_box.TextChanged(winrt::auto_revoke, [](auto&&, auto&&) {
        try {
            OnText();
        } catch (...) {
            Wh_Log(L"render failed");
            // Leave the base window usable if building the Discord list fails.
            try {
                g_active = false;
                g_selected = -1;
                g_results.clear();
                ClearRows();
                if (g_timer) g_timer.Stop();
                ShowBase(true);
            } catch (...) {
            }
        }
    });
    OnText();
    Wh_Log(L"attached to start-everything");
} catch (...) {
    Wh_Log(L"could not attach: %08X", static_cast<unsigned>(winrt::to_hresult()));
    try {
        Unbind();
    } catch (...) {
    }
}

// Sees keys before the base mod's message loop does.
LRESULT CALLBACK MessageHook(int code, WPARAM wParam, LPARAM lParam) {
    auto* msg = reinterpret_cast<MSG*>(lParam);
    if (code >= 0 && wParam == PM_REMOVE && g_active && msg->message == WM_KEYDOWN &&
        GetForegroundWindow() == g_host) {
        try {
            const int count = static_cast<int>(g_results.size());
            bool used = true;
            if (msg->wParam == VK_DOWN || msg->wParam == VK_UP) {
                g_selected = MoveSelection(g_selected, msg->wParam == VK_DOWN ? 1 : -1);
                Paint();
                BringSelectedIntoView();
            } else if (msg->wParam == VK_RETURN && (GetKeyState(VK_CONTROL) < 0)) {
                // Ctrl+Enter adds or removes the selected row in Favorites.
                if (g_selected >= 0 && g_selected < count && !g_results[g_selected].heading) {
                    const std::wstring target = g_results[g_selected].target;
                    const bool raw = g_results[g_selected].rawQuery;
                    const bool added = ToggleFavorite(target, raw);
                    Wh_Log(L"favorite %s: '%s'", added ? L"added" : L"removed", target.c_str());
                    OnText();
                    // Keep the same row selected; a new Favorites group can
                    // move it to a different index. If the row is gone (a
                    // removed raw-query favorite), keep the first row.
                    int targetIndex = -1;
                    for (size_t i = 0; i < g_results.size(); ++i) {
                        if (!g_results[i].heading && g_results[i].target == target) {
                            targetIndex = static_cast<int>(i);
                            break;
                        }
                    }
                    if (targetIndex >= 0) {
                        g_selected = targetIndex;
                        Paint();
                        BringSelectedIntoView();
                    }
                }
            } else if (msg->wParam == VK_RETURN) {
                Activate(g_selected);
            } else if (msg->wParam == VK_TAB && g_selected >= 0 && g_selected < count &&
                       !g_results[g_selected].heading &&
                       GetKeyState(VK_SHIFT) >= 0 && GetKeyState(VK_CONTROL) >= 0) {
                const std::wstring completed = L"d " + DisplayTarget(g_results[g_selected].target);
                g_box.Text(completed);
                g_box.SelectionStart(static_cast<int32_t>(completed.size()));
            } else {
                used = msg->wParam == VK_TAB ||
                       (msg->wParam == VK_RIGHT &&
                        g_box.SelectionStart() >= static_cast<int32_t>(g_box.Text().size()));
            }
            if (used) msg->message = WM_NULL;
        } catch (...) {
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// UI thread only.
void Detach() {
    try {
        g_gotFocus.revoke();
        Unbind();
    } catch (...) {
    }
    if (g_messageHook) UnhookWindowsHookEx(g_messageHook);
    g_messageHook = nullptr;
    g_host = nullptr;
}

LRESULT CALLBACK HostSubclass(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (message == DetachMessage() || message == WM_DESTROY) Detach();
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

void Attach(HWND host) try {
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(host, HostSubclass, 0)) return;
    g_host = host;
    g_messageHook = SetWindowsHookExW(WH_GETMESSAGE, MessageHook, nullptr, GetCurrentThreadId());
    if (!g_messageHook) Wh_Log(L"keyboard message hook failed: %lu", GetLastError());
    g_gotFocus = wuxi::FocusManager::GotFocus(winrt::auto_revoke, [](auto&&, auto const& args) {
        auto box = args.NewFocusedElement().template try_as<wuxc::TextBox>();
        if (box && box.Name() == kBoxName && box != g_box) {
            Unbind();
            Bind(box);
        }
    });
} catch (...) {
    Wh_Log(L"attach failed: %08X", static_cast<unsigned>(winrt::to_hresult()));
}

// The base mod shows its window after XAML is ready and before focusing the box.
using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_Original;
BOOL WINAPI ShowWindow_Hook(HWND hwnd, int command) {
    if (!ShowWindow_Original) return FALSE;
    wchar_t name[64]{};
    if (command != SW_HIDE && !g_host && !g_unloading.load() &&
        GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId() &&
        GetClassNameW(hwnd, name, ARRAYSIZE(name)) && !wcscmp(name, kHostClass)) {
        Attach(hwnd);
    }
    return ShowWindow_Original(hwnd, command);
}

BOOL Wh_ModInit() {
    LoadSettings();
    // Tells the Discord Quick Switcher mod to stand aside for Start search.
    g_marker = CreateMutexW(nullptr, FALSE, L"Local\\WindhawkEverythingPowerToolsDiscordIntegration");
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Original)) {
        if (g_marker) CloseHandle(g_marker);
        g_marker = nullptr;
        if (g_stopEvent) CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    g_unloading = true;
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (HWND host = g_host) {
        SendMessageW(host, DetachMessage(), 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(host, HostSubclass);
    }
    for (;;) {
        std::vector<HANDLE> pending;
        {
            std::lock_guard lock(g_threadsMutex);
            pending.swap(g_threads);
        }
        if (pending.empty()) break;
        for (HANDLE thread : pending) StopThread(thread);
    }
    if (g_stopEvent) CloseHandle(g_stopEvent);
    g_stopEvent = nullptr;
    if (g_marker) CloseHandle(g_marker);
    g_marker = nullptr;
}

// The mod settings were changed in Windhawk: apply them without a reload.
void Wh_ModSettingsChanged() {
    LoadSettings();
}
