// ==WindhawkMod==
// @id              smart-wallpaper-changer
// @name            Smart Wallpaper Changer
// @description     Automatically rotates Windows 10/11 desktop wallpapers from local folders, Wallhaven, Bing Daily, Wikimedia Commons, NASA Image Library, or Picsum Photos with category, frequency, per-monitor, cache, history, and fit controls.
// @version         0.1.0
// @author          krishnanblr
// @github          https://github.com/krishnanblr
// @include         windhawk.exe
// @compilerOptions -lole32 -luuid -lwinhttp -luser32 -lshell32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Smart Wallpaper Changer

Automatically changes your Windows 10 or Windows 11 desktop wallpaper on a
schedule using your preferred source, categories, ordering, history tracking,
multi-monitor assignment, and fit style.

## Supported Sources

- **Local Folder(s)**: Scans one or more folders (semicolon-separated) with
  optional subfolder/category filtering and recursive scanning.
- **Wallhaven**: Fetches wallpapers via the public Wallhaven v1 API with
  category flags (General, Anime, People), purity filter, sorting, top range,
  minimum resolution, aspect ratios, search query, and optional API key.
- **Bing Daily Wallpaper**: Fetches Bing's daily featured images (up to the
  last 8 days) for your chosen region in UHD or 1080p.
- **Wikimedia Commons (Open Source / CC)**: Fetches high-resolution freely
  licensed photography from featured/quality categories or any custom Commons
  category.
- **NASA Image & Video Library (Public Domain)**: Fetches high-resolution space
  and Earth photography from NASA's public API by topic/query.
- **Picsum Photos (Royalty-Free)**: Fetches curated royalty-free photography at
  your chosen resolution.

## Features

- Configurable rotation interval (minutes), startup change, immediate change
  when saving settings, and a **global hotkey** (`Ctrl+Alt+W` by default) to
  change your wallpaper from anywhere.
- **Random** or **Sequential** order with persistent state across restarts.
- **History tracking** (`history.log` and `history.txt`) to avoid repeating
  recently used wallpapers.
- **Per-monitor mode**: sets a distinct wallpaper on each active monitor.
- **Fit style**: Fill, Fit, Stretch, Tile, Center, or Span.
- **Configurable cache folder** with automatic pruning of oldest files (never
  deletes the currently active wallpaper) and **offline fallback** to cached
  images if an online source is unreachable.

## Notes

- Runs as a **Windhawk tool mod** in a dedicated `windhawk.exe` process rather
  than inside `explorer.exe`.
- **Desktop background changes & restoration:** Changing the wallpaper via
  `IDesktopWallpaper` updates your Windows desktop background and fit style
  (and replaces any active slideshow or Windows Spotlight background). Before
  its first change, the mod saves your previous background path(s) and fit
  style in Windhawk mod storage and restores them when the mod is disabled or
  unloaded. If Windows Spotlight or a slideshow was previously active, static
  fallback settings are restored and you can re-enable Spotlight/slideshow in
  Windows Personalization if desired.
- **Global shortcut:** `Ctrl+Alt+W` is enabled by default and may conflict with
  `AltGr+W` on some keyboard layouts or with other apps. You can rebind or
  disable it under **Settings → Global shortcut**.
- **Per-user state & shared cache:** Wallpaper backup/restore, rotation timer,
  sequential position, and history files are scoped per user SID. In a regular
  Windhawk install, the default downloaded image cache folder is shared across
  users on the machine.
- Enable **Mod logs** in Windhawk's Advanced tab to inspect fetch/selection
  details and troubleshoot API queries.

## Comparison with Similar Mods

- **Fast Wallpaper Switcher** focuses on an interactive picker UI with visual
  transitions, local folders, and Wallhaven.
- **Simple Wallpaper Switcher** focuses on local-folder slideshows and global
  switching shortcuts.
- **Smart Wallpaper Changer** focuses on headless scheduled rotation (no picker
  UI) across additional public-domain/open-license sources (**Bing Daily**,
  **Wikimedia Commons**, **NASA Image Library**, and **Picsum Photos**),
  assigning distinct wallpapers per monitor in a single rotation, persistent
  no-repeat history, and per-source offline cache fallback.

## Network Use and Privacy

Choosing **Local folder(s)** keeps the mod completely offline. Any online source
connects via WinHTTP (using the system proxy, TLS 1.2+, and blocking HTTPS →
HTTP downgrades) with the user agent
`smart-wallpaper-changer/<version> (+https://github.com/krishnanblr)`:

- **Bing Daily (default):** `https://www.bing.com/HPImageArchive.aspx` (sends
  region and archive days) and images from `www.bing.com`.
- **Wallhaven:** `https://wallhaven.cc/api/v1/search` (sends categories, purity,
  sorting, top range, resolution, ratios, query, page, and optional `X-API-Key`
  header) and images from the URL returned in the response (normally
  `w.wallhaven.cc`, **without** the API key).
- **Wikimedia Commons:** `https://commons.wikimedia.org/w/api.php` (sends the
  selected category and max width) and images from `upload.wikimedia.org`.
- **NASA Image Library:** `https://images-api.nasa.gov/search` (sends your
  search query) and asset manifests / images from `images-assets.nasa.gov`.
- **Picsum Photos:** `https://picsum.photos/v2/list` (sends page number) and
  `https://picsum.photos/id/<id>/<w>/<h>` (redirects to `fastly.picsum.photos`).

As with any HTTP request, the destination server sees your IP address.
Connections happen 2.5 s after startup (when **Change wallpaper on startup** is
on or the interval has passed), every **Change frequency** minutes, on hotkey
press, and on settings save (when **Change immediately on settings save** is
on). Failed rotations back off automatically (1, 5, then 15 minutes).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- source: bing
  $name: Wallpaper source
  $description: Choose where wallpapers are loaded or downloaded from.
  $options:
  - local: Local folder(s)
  - wallhaven: Wallhaven API
  - bing: Bing Daily Wallpaper
  - wikimedia: Wikimedia Commons (Open Source / CC)
  - nasa: NASA Image Library (Public Domain)
  - picsum: Picsum Photos (Royalty-Free)

- changeIntervalMinutes: 30
  $name: Change frequency (minutes)
  $description: Minutes between wallpaper changes. Set to 0 to disable periodic rotation (changes only on startup or when settings change).

- changeOnStartup: true
  $name: Change wallpaper on startup
  $description: Apply a new wallpaper shortly after Explorer or the mod starts.

- changeOnSettingsChanged: true
  $name: Change immediately on settings save
  $description: Immediately pick and apply a wallpaper whenever you save settings in Windhawk.

- hotkey:
  - enabled: true
    $name: Enable global shortcut
    $description: Press this shortcut from anywhere to immediately switch to the next wallpaper.
  - modifiers: ctrl_alt
    $name: Modifier keys
    $options:
    - ctrl_alt: Ctrl + Alt
    - ctrl_shift: Ctrl + Shift
    - alt_shift: Alt + Shift
    - ctrl_alt_shift: Ctrl + Alt + Shift
    - win_alt: Win + Alt
    - win_shift: Win + Shift
    - win_ctrl: Win + Ctrl
  - key: W
    $name: Key
    $description: 'Single letter (A-Z), digit (0-9), F1-F12, Right, Left, Up, Down, Space, PageUp, PageDown, Home, End, Insert, or Delete.'
  $name: Global shortcut (change wallpaper from anywhere)

- selectionOrder: random
  $name: Selection order
  $description: Choose random rotation or deterministic sequential order.
  $options:
  - random: Random
  - sequential: Sequential

- avoidRepeats: true
  $name: Avoid repeating recently used wallpapers
  $description: Tracks shown wallpapers and skips them until all available items have been used.

- maxHistoryEntries: 100
  $name: History size (no-repeat window)
  $description: Number of recently used wallpapers to avoid repeating (0 to 5000).

- fitStyle: fill
  $name: Desktop fit style
  $description: How Windows scales and positions the wallpaper on your monitor(s).
  $options:
  - fill: Fill
  - fit: Fit
  - stretch: Stretch
  - tile: Tile
  - center: Center
  - span: Span

- perMonitor: false
  $name: Different wallpaper per monitor
  $description: When enabled, assigns a distinct wallpaper to each connected monitor.

- landscapeOnly: true
  $name: Prefer landscape images (online sources)
  $description: Skips portrait images (width < height) when dimensions are reported by the source API.

- offlineFallbackToCache: true
  $name: Fallback to cache when offline
  $description: If an online source fails (no internet, timeout, or API error), rotate from previously downloaded cache files instead.

- cache:
  - folder: ""
    $name: Cache / download folder
    $description: 'Leave empty to use Windhawk mod storage automatically. Downloads are placed in a smart-wallpaper-changer subfolder. Windhawk does not delete a custom folder when the mod is removed.'
  - keepHistoryFiles: true
    $name: Keep downloaded wallpapers in cache
    $description: When disabled, only keeps the most recent downloaded file(s) needed for active monitors.
  - maxFiles: 200
    $name: Maximum cached files
    $description: Oldest downloaded wallpapers are pruned automatically beyond this count (0 = unlimited). Never deletes active wallpapers.
  $name: Cache & history storage

- local:
  - folders: ""
    $name: Folder path(s)
    $description: 'One or more local folders separated by semicolons (;), e.g. C:\Wallpapers;D:\Photos'
  - categories: ""
    $name: Subfolder categories (optional)
    $description: Comma-separated subfolder names to include, e.g. Nature,Space. Leave empty to include all images.
  - includeSubfolders: true
    $name: Scan subfolders recursively
    $description: Search nested subfolders inside each configured folder.
  - includeWebp: false
    $name: Include .webp images
    $description: Enable if your Windows build supports WebP desktop wallpapers (e.g. Windows 11 24H2+).
  $name: Local folder settings

- wallhaven:
  - general: true
    $name: Category - General
  - anime: false
    $name: Category - Anime
  - people: false
    $name: Category - People
  - purity: sfw
    $name: Purity filter
    $description: Sketchy/NSFW options may require your Wallhaven API key.
    $options:
    - sfw: SFW only
    - sfw_sketchy: SFW + Sketchy
    - all: All (SFW + Sketchy + NSFW)
  - sorting: toplist
    $name: Sorting
    $options:
    - random: Random
    - toplist: Toplist
    - favorites: Favorites
    - views: Views
    - date_added: Date added
    - relevance: Relevance
  - topRange: 1M
    $name: Toplist time range
    $description: Used when Sorting is set to Toplist.
    $options:
    - 1d: Last day
    - 3d: Last 3 days
    - 1w: Last week
    - 1M: Last month
    - 3M: Last 3 months
    - 6M: Last 6 months
    - 1y: Last year
  - minResolution: 1920x1080
    $name: Minimum resolution (optional)
    $description: Format WxH, e.g. 1920x1080, 2560x1440, 3840x2160. Leave empty for any.
  - ratios: 16x9,16x10
    $name: Aspect ratios (optional)
    $description: Comma-separated ratios like 16x9,16x10,21x9. Leave empty for any.
  - query: ""
    $name: Search query / tags (optional)
    $description: 'Example: nature mountains OR cyberpunk -text'
  - apiKey: ""
    $name: API key (optional)
    $description: Required for NSFW results and personal rate limit benefits.
  $name: Wallhaven settings

- bing:
  - region: en-US
    $name: Region / market
    $options:
    - en-US: United States (en-US)
    - en-GB: United Kingdom (en-GB)
    - en-IN: India (en-IN)
    - en-CA: Canada (en-CA)
    - en-AU: Australia (en-AU)
    - de-DE: Germany (de-DE)
    - fr-FR: France (fr-FR)
    - ja-JP: Japan (ja-JP)
    - es-ES: Spain (es-ES)
    - zh-CN: China (zh-CN)
  - archiveDays: 8
    $name: Archive days (1 to 8)
    $description: Number of recent Bing daily images to rotate through.
  - resolution: uhd
    $name: Image resolution
    $options:
    - uhd: UHD / 4K (fallback to 1080p)
    - 1080p: 1920x1080
  $name: Bing Daily settings

- wikimedia:
  - category: Featured_pictures_of_landscapes
    $name: Category preset
    $options:
    - Featured_pictures_of_landscapes: Featured Landscapes
    - Featured_pictures_of_astronomy: Featured Astronomy / Space
    - Featured_pictures_of_architecture: Featured Architecture
    - Featured_pictures_of_nature: Featured Nature
    - Featured_pictures_of_animals: Featured Animals
    - Featured_pictures_of_the_Earth: Featured Earth / Aerial
    - Featured_pictures_of_mountains: Featured Mountains
    - Featured_pictures_of_seascapes: Featured Seascapes
    - Quality_images_of_landscapes: Quality Landscapes
    - custom: Custom category below
  - customCategory: ""
    $name: Custom Commons category
    $description: 'Used when Category preset is set to Custom, e.g. Autumn_landscapes (without "Category:" prefix).'
  - maxWidth: 3840
    $name: Target max download width (px)
    $description: Requests a scaled image if the original is wider than this value (0 = always download original).
  $name: Wikimedia Commons settings

- nasa:
  - query: nebula
    $name: Topic / search query
    $description: 'Examples: nebula, galaxy, earth from space, mars, aurora, james webb, moon.'
  - preferredSize: large
    $name: Preferred image size
    $options:
    - large: Large (fast, high-res JPG)
    - orig: Original (highest resolution)
  $name: NASA Image Library settings

- picsum:
  - width: 3840
    $name: Image width (px)
    $description: Requested image width (e.g. 1920 or 3840).
  - height: 2160
    $name: Image height (px)
    $description: Requested image height (e.g. 1080 or 2160).
  - maxPages: 10
    $name: Page pool (1 to 30)
    $description: Number of catalog pages to sample from for variety (30 images per page).
  $name: Picsum Photos settings
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <objbase.h>
#include <sddl.h>
#include <shellapi.h>
#if !defined(NTDDI_VERSION) || (NTDDI_VERSION < NTDDI_WIN8)
#ifdef NTDDI_VERSION
#undef NTDDI_VERSION
#endif
#define NTDDI_VERSION NTDDI_WIN8
#endif
#include <shobjidl.h>
#include <winhttp.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <random>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

namespace fs = std::filesystem;

namespace {

constexpr wchar_t kUserAgent[] =
    WH_MOD_ID L"/" WH_MOD_VERSION L" (+https://github.com/krishnanblr)";
constexpr wchar_t kCacheNamespaceDir[] = L"smart-wallpaper-changer";
constexpr size_t kMaxHistoryLogLines = 500;
constexpr wchar_t kStateLastChange[] = L"lastChangeEpoch";
constexpr wchar_t kStateLastSeqId[] = L"lastSequentialId";
constexpr wchar_t kStateLastSeqSource[] = L"lastSequentialSource";
constexpr wchar_t kStateLastPicsumPage[] = L"lastPicsumPage";
constexpr wchar_t kStateBackupSaved[] = L"backupSaved";
constexpr wchar_t kStateBackupPosition[] = L"backupPosition";
constexpr wchar_t kStateBackupSlideshow[] = L"backupSlideshow";
constexpr wchar_t kStateBackupWallpaperAll[] = L"backupWallpaperAll";
constexpr wchar_t kStateBackupMonitorCount[] = L"backupMonitorCount";
constexpr DWORD kStartupDelayMs = 2500;
constexpr int kHotkeyId = 1;
constexpr DWORD kMaxDownloadBytes = 40u * 1024u * 1024u;  // 40 MB safety cap
constexpr size_t kMaxJsonBytes = 8u * 1024u * 1024u;      // 8 MB safety cap

struct ModSettings {
    std::wstring source = L"bing";
    int changeIntervalMinutes = 30;
    bool changeOnStartup = true;
    bool changeOnSettingsChanged = true;
    bool hotkeyEnabled = true;
    std::wstring hotkeyModifiers = L"ctrl_alt";
    std::wstring hotkeyKey = L"W";
    std::wstring selectionOrder = L"random";
    bool avoidRepeats = true;
    int maxHistoryEntries = 100;
    std::wstring fitStyle = L"fill";
    bool perMonitor = false;
    bool landscapeOnly = true;
    bool offlineFallbackToCache = true;

    // Cache
    std::wstring cacheFolder;
    bool keepHistoryFiles = true;
    int maxCacheFiles = 200;

    // Local
    std::wstring localFolders;
    std::wstring localCategories;
    bool localIncludeSubfolders = true;
    bool localIncludeWebp = false;

    // Wallhaven
    bool whGeneral = true;
    bool whAnime = false;
    bool whPeople = false;
    std::wstring whPurity = L"sfw";
    std::wstring whSorting = L"toplist";
    std::wstring whTopRange = L"1M";
    std::wstring whMinResolution = L"1920x1080";
    std::wstring whRatios = L"16x9,16x10";
    std::wstring whQuery;
    std::wstring whApiKey;

    // Bing
    std::wstring bingRegion = L"en-US";
    int bingArchiveDays = 8;
    std::wstring bingResolution = L"uhd";

    // Wikimedia
    std::wstring wikiCategory = L"Featured_pictures_of_landscapes";
    std::wstring wikiCustomCategory;
    int wikiMaxWidth = 3840;

    // NASA
    std::wstring nasaQuery = L"nebula";
    std::wstring nasaPreferredSize = L"large";

    // Picsum
    int picsumWidth = 3840;
    int picsumHeight = 2160;
    int picsumMaxPages = 10;
};

struct WallpaperCandidate {
    std::wstring id;          // Unique persistent key (used for history/order)
    std::wstring sourceName;  // e.g. "wallhaven", "bing", "local"
    std::wstring title;
    std::wstring localPath;   // Populated for local or cached files
    std::wstring downloadUrl; // Primary remote URL
    std::wstring fallbackUrl; // Optional fallback URL (e.g. Bing 1080p)
    std::wstring assetManifestUrl; // NASA asset manifest JSON URL
    std::wstring fileExt;     // e.g. ".jpg", ".png"
};

// ============================================================================
// Globals
// ============================================================================

std::mutex g_settingsMutex;
ModSettings g_settings;
HANDLE g_stopEvent = nullptr;
HANDLE g_reloadEvent = nullptr;
HANDLE g_workerThread = nullptr;
std::atomic<bool> g_stopRequested{false};
std::atomic<bool> g_settingsDirty{false};
std::atomic<bool> g_settingsTriggerChange{false};

std::mutex g_httpMutex;
HINTERNET g_activeRequest = nullptr;

// ============================================================================
// String & Utility Helpers
// ============================================================================

std::wstring GetStringSettingOwned(PCWSTR name) {
    auto value = WindhawkUtils::StringSetting::make(name);
    return std::wstring(value.get());
}

std::wstring TrimWide(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && iswspace(s[start])) {
        start++;
    }
    size_t end = s.size();
    while (end > start && iswspace(s[end - 1])) {
        end--;
    }
    return s.substr(start, end - start);
}

std::wstring ToLowerWide(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](wchar_t c) { return static_cast<wchar_t>(towlower(c)); });
    return s;
}

std::string ToLowerAscii(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

std::wstring Utf8ToWide(const std::string& str) {
    if (str.empty()) {
        return L"";
    }
    int len = MultiByteToWideChar(CP_UTF8, 0, str.data(),
                                  static_cast<int>(str.size()), nullptr, 0);
    if (len <= 0) {
        return L"";
    }
    std::wstring out(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, str.data(), static_cast<int>(str.size()),
                        out.data(), len);
    return out;
}

std::string WideToUtf8(const std::wstring& str) {
    if (str.empty()) {
        return "";
    }
    int len = WideCharToMultiByte(CP_UTF8, 0, str.data(),
                                  static_cast<int>(str.size()), nullptr, 0,
                                  nullptr, nullptr);
    if (len <= 0) {
        return "";
    }
    std::string out(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, str.data(), static_cast<int>(str.size()),
                        out.data(), len, nullptr, nullptr);
    return out;
}

std::wstring UrlEncodeWide(const std::wstring& value) {
    std::string utf8 = WideToUtf8(value);
    static constexpr char kHex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(utf8.size() * 3);
    for (unsigned char c : utf8) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(static_cast<char>(c));
        } else {
            out.push_back('%');
            out.push_back(kHex[(c >> 4) & 0xF]);
            out.push_back(kHex[c & 0xF]);
        }
    }
    return Utf8ToWide(out);
}

std::vector<std::wstring> SplitWide(const std::wstring& s, wchar_t delim) {
    std::vector<std::wstring> parts;
    size_t start = 0;
    while (start <= s.size()) {
        size_t pos = s.find(delim, start);
        std::wstring token =
            TrimWide(pos == std::wstring::npos ? s.substr(start)
                                               : s.substr(start, pos - start));
        if (!token.empty()) {
            parts.push_back(std::move(token));
        }
        if (pos == std::wstring::npos) {
            break;
        }
        start = pos + 1;
    }
    return parts;
}

std::wstring SanitizeFileName(const std::wstring& input) {
    std::wstring out;
    out.reserve(input.size());
    for (wchar_t c : input) {
        if (c < 32 || c == L'<' || c == L'>' || c == L':' || c == L'"' ||
            c == L'/' || c == L'\\' || c == L'|' || c == L'?' || c == L'*') {
            out.push_back(L'_');
        } else {
            out.push_back(c);
        }
    }
    while (!out.empty() && (out.back() == L'.' || out.back() == L' ')) {
        out.pop_back();
    }
    if (out.empty()) {
        out = L"wallpaper";
    }
    if (out.size() > 100) {
        out.resize(100);
    }
    return out;
}

std::wstring ExtractExtensionFromUrl(const std::wstring& url,
                                     const std::wstring& fallback = L".jpg") {
    size_t qPos = url.find_first_of(L"?#");
    std::wstring clean =
        (qPos == std::wstring::npos) ? url : url.substr(0, qPos);
    size_t slash = clean.find_last_of(L"/\\");
    size_t dot = clean.find_last_of(L'.');
    if (dot != std::wstring::npos &&
        (slash == std::wstring::npos || dot > slash)) {
        std::wstring ext = ToLowerWide(clean.substr(dot));
        if (ext == L".jpg" || ext == L".jpeg" || ext == L".png" ||
            ext == L".bmp" || ext == L".webp" || ext == L".tif" ||
            ext == L".tiff") {
            return ext;
        }
    }
    return fallback;
}

int64_t GetCurrentEpochSeconds() {
    return std::chrono::duration_cast<std::chrono::seconds>(
               std::chrono::system_clock::now().time_since_epoch())
        .count();
}

std::wstring FormatTimestampUtc() {
    std::time_t now = std::time(nullptr);
    std::tm tmBuf{};
    gmtime_s(&tmBuf, &now);
    wchar_t buf[32]{};
    wcsftime(buf, std::size(buf), L"%Y-%m-%dT%H:%M:%SZ", &tmBuf);
    return buf;
}

std::wstring GetCurrentUserSid() {
    static std::wstring cachedSid = []() -> std::wstring {
        HANDLE hToken = nullptr;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
            return L"default";
        }
        DWORD needed = 0;
        GetTokenInformation(hToken, TokenUser, nullptr, 0, &needed);
        if (needed == 0) {
            CloseHandle(hToken);
            return L"default";
        }
        std::vector<BYTE> buf(needed);
        std::wstring result = L"default";
        if (GetTokenInformation(hToken, TokenUser, buf.data(), needed,
                                &needed)) {
            auto* user = reinterpret_cast<TOKEN_USER*>(buf.data());
            LPWSTR sidStr = nullptr;
            if (ConvertSidToStringSidW(user->User.Sid, &sidStr) && sidStr) {
                result = sidStr;
                LocalFree(sidStr);
            }
        }
        CloseHandle(hToken);
        return result;
    }();
    return cachedSid;
}

std::wstring UserKey(PCWSTR baseKey) {
    return L"u_" + GetCurrentUserSid() + L"_" + baseKey;
}

std::wstring UserFileName(PCWSTR prefix, PCWSTR ext) {
    return std::wstring(prefix) + L"_" + GetCurrentUserSid() + ext;
}

std::wstring GetStoredString(PCWSTR name) {
    wchar_t buf[1024]{};
    size_t len = Wh_GetStringValue(name, buf, std::size(buf));
    if (len == 0) {
        return L"";
    }
    return std::wstring(buf, len);
}

int64_t GetStoredInt64(PCWSTR name, int64_t defaultVal) {
    std::wstring s = GetStoredString(name);
    if (s.empty()) {
        return defaultVal;
    }
    try {
        return std::stoll(s);
    } catch (...) {
        return defaultVal;
    }
}

void SetStoredInt64(PCWSTR name, int64_t val) {
    Wh_SetStringValue(name, std::to_wstring(val).c_str());
}

std::mt19937& GetRng() {
    thread_local std::mt19937 rng{std::random_device{}()};
    return rng;
}

std::wstring ExpandEnvVars(const std::wstring& input) {
    if (input.empty()) {
        return L"";
    }
    DWORD needed = ExpandEnvironmentStringsW(input.c_str(), nullptr, 0);
    if (needed == 0) {
        return input;
    }
    std::wstring out(needed, L'\0');
    DWORD written = ExpandEnvironmentStringsW(input.c_str(), out.data(), needed);
    if (written == 0) {
        return input;
    }
    if (!out.empty() && out.back() == L'\0') {
        out.pop_back();
    }
    return out;
}

// ============================================================================
// Minimal RFC 8259 JSON Parser (Self-Contained, No External Dependencies)
// ============================================================================

struct JsonValue {
    using Array = std::vector<JsonValue>;
    using Object = std::map<std::string, JsonValue>;
    std::variant<std::nullptr_t, bool, double, std::string, Array, Object> data;

    bool isNull() const { return std::holds_alternative<std::nullptr_t>(data); }
    bool isBool() const { return std::holds_alternative<bool>(data); }
    bool isNumber() const { return std::holds_alternative<double>(data); }
    bool isString() const { return std::holds_alternative<std::string>(data); }
    bool isArray() const { return std::holds_alternative<Array>(data); }
    bool isObject() const { return std::holds_alternative<Object>(data); }

    const JsonValue* get(const std::string& key) const {
        if (!isObject()) {
            return nullptr;
        }
        const auto& obj = std::get<Object>(data);
        auto it = obj.find(key);
        return (it != obj.end()) ? &it->second : nullptr;
    }

    std::string asString(const std::string& def = "") const {
        return isString() ? std::get<std::string>(data) : def;
    }

    int asInt(int def = 0) const {
        return isNumber() ? static_cast<int>(std::get<double>(data)) : def;
    }

    double asDouble(double def = 0.0) const {
        return isNumber() ? std::get<double>(data) : def;
    }

    const Array* asArray() const {
        return isArray() ? &std::get<Array>(data) : nullptr;
    }
};

class JsonParser {
   public:
    explicit JsonParser(std::string_view input) : s_(input) {}

    bool parse(JsonValue& out) {
        skipWs();
        if (!parseValue(out, 0)) {
            return false;
        }
        skipWs();
        return pos_ == s_.size();
    }

   private:
    std::string_view s_;
    size_t pos_ = 0;

    static constexpr int kMaxDepth = 64;

    void skipWs() {
        while (pos_ < s_.size()) {
            char c = s_[pos_];
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                pos_++;
            } else {
                break;
            }
        }
    }

    bool consumeLiteral(std::string_view lit) {
        if (s_.substr(pos_, lit.size()) == lit) {
            pos_ += lit.size();
            return true;
        }
        return false;
    }

    static void appendUtf8(std::string& out, uint32_t cp) {
        if (cp <= 0x7F) {
            out.push_back(static_cast<char>(cp));
        } else if (cp <= 0x7FF) {
            out.push_back(static_cast<char>(0xC0 | ((cp >> 6) & 0x1F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        } else if (cp <= 0xFFFF) {
            out.push_back(static_cast<char>(0xE0 | ((cp >> 12) & 0x0F)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        } else if (cp <= 0x10FFFF) {
            out.push_back(static_cast<char>(0xF0 | ((cp >> 18) & 0x07)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
    }

    bool parseHex4(uint32_t& value) {
        if (pos_ + 4 > s_.size()) {
            return false;
        }
        value = 0;
        for (int i = 0; i < 4; i++) {
            char c = s_[pos_++];
            value <<= 4;
            if (c >= '0' && c <= '9') {
                value |= static_cast<uint32_t>(c - '0');
            } else if (c >= 'a' && c <= 'f') {
                value |= static_cast<uint32_t>(c - 'a' + 10);
            } else if (c >= 'A' && c <= 'F') {
                value |= static_cast<uint32_t>(c - 'A' + 10);
            } else {
                return false;
            }
        }
        return true;
    }

    bool parseString(std::string& out) {
        if (pos_ >= s_.size() || s_[pos_] != '"') {
            return false;
        }
        pos_++;
        out.clear();
        while (pos_ < s_.size()) {
            char c = s_[pos_++];
            if (c == '"') {
                return true;
            }
            if (c == '\\') {
                if (pos_ >= s_.size()) {
                    return false;
                }
                char esc = s_[pos_++];
                switch (esc) {
                    case '"':
                        out.push_back('"');
                        break;
                    case '\\':
                        out.push_back('\\');
                        break;
                    case '/':
                        out.push_back('/');
                        break;
                    case 'b':
                        out.push_back('\b');
                        break;
                    case 'f':
                        out.push_back('\f');
                        break;
                    case 'n':
                        out.push_back('\n');
                        break;
                    case 'r':
                        out.push_back('\r');
                        break;
                    case 't':
                        out.push_back('\t');
                        break;
                    case 'u': {
                        uint32_t cp = 0;
                        if (!parseHex4(cp)) {
                            return false;
                        }
                        if (cp >= 0xD800 && cp <= 0xDBFF) {
                            if (pos_ + 2 <= s_.size() && s_[pos_] == '\\' &&
                                s_[pos_ + 1] == 'u') {
                                pos_ += 2;
                                uint32_t low = 0;
                                if (!parseHex4(low) || low < 0xDC00 ||
                                    low > 0xDFFF) {
                                    return false;
                                }
                                cp = 0x10000 +
                                     (((cp - 0xD800) << 10) | (low - 0xDC00));
                            } else {
                                return false;
                            }
                        }
                        appendUtf8(out, cp);
                        break;
                    }
                    default:
                        return false;
                }
            } else if (static_cast<unsigned char>(c) < 0x20) {
                return false;
            } else {
                out.push_back(c);
            }
        }
        return false;
    }

    bool parseNumber(double& out) {
        size_t start = pos_;
        if (pos_ < s_.size() && s_[pos_] == '-') {
            pos_++;
        }
        if (pos_ >= s_.size()) {
            return false;
        }
        if (s_[pos_] == '0') {
            pos_++;
        } else if (s_[pos_] >= '1' && s_[pos_] <= '9') {
            while (pos_ < s_.size() && s_[pos_] >= '0' && s_[pos_] <= '9') {
                pos_++;
            }
        } else {
            return false;
        }
        if (pos_ < s_.size() && s_[pos_] == '.') {
            pos_++;
            if (pos_ >= s_.size() || s_[pos_] < '0' || s_[pos_] > '9') {
                return false;
            }
            while (pos_ < s_.size() && s_[pos_] >= '0' && s_[pos_] <= '9') {
                pos_++;
            }
        }
        if (pos_ < s_.size() && (s_[pos_] == 'e' || s_[pos_] == 'E')) {
            pos_++;
            if (pos_ < s_.size() && (s_[pos_] == '+' || s_[pos_] == '-')) {
                pos_++;
            }
            if (pos_ >= s_.size() || s_[pos_] < '0' || s_[pos_] > '9') {
                return false;
            }
            while (pos_ < s_.size() && s_[pos_] >= '0' && s_[pos_] <= '9') {
                pos_++;
            }
        }
        std::string numStr(s_.substr(start, pos_ - start));
        try {
            out = std::stod(numStr);
        } catch (...) {
            return false;
        }
        return true;
    }

    bool parseValue(JsonValue& out, int depth) {
        if (depth > kMaxDepth || pos_ >= s_.size()) {
            return false;
        }
        skipWs();
        if (pos_ >= s_.size()) {
            return false;
        }
        char c = s_[pos_];
        if (c == 'n') {
            if (consumeLiteral("null")) {
                out.data = nullptr;
                return true;
            }
            return false;
        }
        if (c == 't') {
            if (consumeLiteral("true")) {
                out.data = true;
                return true;
            }
            return false;
        }
        if (c == 'f') {
            if (consumeLiteral("false")) {
                out.data = false;
                return true;
            }
            return false;
        }
        if (c == '"') {
            std::string str;
            if (!parseString(str)) {
                return false;
            }
            out.data = std::move(str);
            return true;
        }
        if (c == '-' || (c >= '0' && c <= '9')) {
            double num = 0.0;
            if (!parseNumber(num)) {
                return false;
            }
            out.data = num;
            return true;
        }
        if (c == '[') {
            pos_++;
            JsonValue::Array arr;
            skipWs();
            if (pos_ < s_.size() && s_[pos_] == ']') {
                pos_++;
                out.data = std::move(arr);
                return true;
            }
            while (true) {
                JsonValue elem;
                if (!parseValue(elem, depth + 1)) {
                    return false;
                }
                arr.push_back(std::move(elem));
                skipWs();
                if (pos_ >= s_.size()) {
                    return false;
                }
                if (s_[pos_] == ',') {
                    pos_++;
                } else if (s_[pos_] == ']') {
                    pos_++;
                    out.data = std::move(arr);
                    return true;
                } else {
                    return false;
                }
            }
        }
        if (c == '{') {
            pos_++;
            JsonValue::Object obj;
            skipWs();
            if (pos_ < s_.size() && s_[pos_] == '}') {
                pos_++;
                out.data = std::move(obj);
                return true;
            }
            while (true) {
                skipWs();
                std::string key;
                if (!parseString(key)) {
                    return false;
                }
                skipWs();
                if (pos_ >= s_.size() || s_[pos_] != ':') {
                    return false;
                }
                pos_++;
                JsonValue val;
                if (!parseValue(val, depth + 1)) {
                    return false;
                }
                obj.insert_or_assign(std::move(key), std::move(val));
                skipWs();
                if (pos_ >= s_.size()) {
                    return false;
                }
                if (s_[pos_] == ',') {
                    pos_++;
                } else if (s_[pos_] == '}') {
                    pos_++;
                    out.data = std::move(obj);
                    return true;
                } else {
                    return false;
                }
            }
        }
        return false;
    }
};

// ============================================================================
// Settings & Cache Path Management
// ============================================================================

ModSettings LoadSettings() {
    ModSettings s;
    s.source = ToLowerWide(TrimWide(GetStringSettingOwned(L"source")));
    if (s.source.empty()) {
        s.source = L"bing";
    }
    s.changeIntervalMinutes = Wh_GetIntSetting(L"changeIntervalMinutes");
    if (s.changeIntervalMinutes < 0) {
        s.changeIntervalMinutes = 0;
    }
    s.changeOnStartup = Wh_GetIntSetting(L"changeOnStartup") != 0;
    s.changeOnSettingsChanged =
        Wh_GetIntSetting(L"changeOnSettingsChanged") != 0;
    s.hotkeyEnabled = Wh_GetIntSetting(L"hotkey.enabled") != 0;
    s.hotkeyModifiers =
        ToLowerWide(TrimWide(GetStringSettingOwned(L"hotkey.modifiers")));
    if (s.hotkeyModifiers.empty()) {
        s.hotkeyModifiers = L"ctrl_alt";
    }
    s.hotkeyKey = TrimWide(GetStringSettingOwned(L"hotkey.key"));
    if (s.hotkeyKey.empty()) {
        s.hotkeyKey = L"W";
    }
    s.selectionOrder =
        ToLowerWide(TrimWide(GetStringSettingOwned(L"selectionOrder")));
    s.avoidRepeats = Wh_GetIntSetting(L"avoidRepeats") != 0;
    s.maxHistoryEntries =
        std::clamp(Wh_GetIntSetting(L"maxHistoryEntries"), 0, 5000);
    s.fitStyle = ToLowerWide(TrimWide(GetStringSettingOwned(L"fitStyle")));
    s.perMonitor = Wh_GetIntSetting(L"perMonitor") != 0;
    s.landscapeOnly = Wh_GetIntSetting(L"landscapeOnly") != 0;
    s.offlineFallbackToCache =
        Wh_GetIntSetting(L"offlineFallbackToCache") != 0;

    s.cacheFolder = ExpandEnvVars(TrimWide(GetStringSettingOwned(L"cache.folder")));
    s.keepHistoryFiles = Wh_GetIntSetting(L"cache.keepHistoryFiles") != 0;
    s.maxCacheFiles = std::max(0, Wh_GetIntSetting(L"cache.maxFiles"));

    s.localFolders =
        ExpandEnvVars(TrimWide(GetStringSettingOwned(L"local.folders")));
    s.localCategories = TrimWide(GetStringSettingOwned(L"local.categories"));
    s.localIncludeSubfolders =
        Wh_GetIntSetting(L"local.includeSubfolders") != 0;
    s.localIncludeWebp = Wh_GetIntSetting(L"local.includeWebp") != 0;

    s.whGeneral = Wh_GetIntSetting(L"wallhaven.general") != 0;
    s.whAnime = Wh_GetIntSetting(L"wallhaven.anime") != 0;
    s.whPeople = Wh_GetIntSetting(L"wallhaven.people") != 0;
    s.whPurity = ToLowerWide(TrimWide(GetStringSettingOwned(L"wallhaven.purity")));
    s.whSorting =
        ToLowerWide(TrimWide(GetStringSettingOwned(L"wallhaven.sorting")));
    s.whTopRange = TrimWide(GetStringSettingOwned(L"wallhaven.topRange"));
    s.whMinResolution =
        TrimWide(GetStringSettingOwned(L"wallhaven.minResolution"));
    s.whRatios = TrimWide(GetStringSettingOwned(L"wallhaven.ratios"));
    s.whQuery = TrimWide(GetStringSettingOwned(L"wallhaven.query"));
    s.whApiKey = TrimWide(GetStringSettingOwned(L"wallhaven.apiKey"));

    s.bingRegion = TrimWide(GetStringSettingOwned(L"bing.region"));
    if (s.bingRegion.empty()) {
        s.bingRegion = L"en-US";
    }
    s.bingArchiveDays = std::clamp(Wh_GetIntSetting(L"bing.archiveDays"), 1, 8);
    s.bingResolution =
        ToLowerWide(TrimWide(GetStringSettingOwned(L"bing.resolution")));

    s.wikiCategory = TrimWide(GetStringSettingOwned(L"wikimedia.category"));
    s.wikiCustomCategory =
        TrimWide(GetStringSettingOwned(L"wikimedia.customCategory"));
    s.wikiMaxWidth = std::max(0, Wh_GetIntSetting(L"wikimedia.maxWidth"));

    s.nasaQuery = TrimWide(GetStringSettingOwned(L"nasa.query"));
    if (s.nasaQuery.empty()) {
        s.nasaQuery = L"nebula";
    }
    s.nasaPreferredSize =
        ToLowerWide(TrimWide(GetStringSettingOwned(L"nasa.preferredSize")));

    s.picsumWidth = std::clamp(Wh_GetIntSetting(L"picsum.width"), 640, 7680);
    s.picsumHeight = std::clamp(Wh_GetIntSetting(L"picsum.height"), 480, 4320);
    s.picsumMaxPages = std::clamp(Wh_GetIntSetting(L"picsum.maxPages"), 1, 30);

    return s;
}

fs::path GetModStorageDir() {
    wchar_t storageBuf[MAX_PATH * 2]{};
    size_t len = Wh_GetModStoragePath(storageBuf, std::size(storageBuf));
    if (len == 0) {
        Wh_Log(L"Wh_GetModStoragePath failed.");
        return {};
    }
    fs::path dir(std::wstring(storageBuf, len));
    std::error_code ec;
    fs::create_directories(dir, ec);
    if (ec) {
        Wh_Log(L"Failed to create mod storage dir: %s", dir.c_str());
        return {};
    }
    return dir;
}

fs::path GetCacheRoot(const ModSettings& s, const fs::path& storageDir) {
    fs::path root;
    if (!s.cacheFolder.empty()) {
        root = fs::path(s.cacheFolder) / kCacheNamespaceDir;
    } else if (!storageDir.empty()) {
        root = storageDir / L"cache" / kCacheNamespaceDir;
    } else {
        return {};
    }
    std::error_code ec;
    fs::create_directories(root, ec);
    if (ec) {
        Wh_Log(L"Failed to create cache dir: %s", root.c_str());
        return {};
    }
    return root;
}

// ============================================================================
// History & Cache Pruning
// ============================================================================

std::vector<std::wstring> LoadHistory(const fs::path& cacheRoot) {
    std::vector<std::wstring> entries;
    fs::path histFile = cacheRoot / UserFileName(L"history", L".txt");
    std::ifstream in(histFile, std::ios::binary);
    if (!in.is_open()) {
        return entries;
    }
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            entries.push_back(Utf8ToWide(line));
        }
    }
    return entries;
}

void SaveHistory(const fs::path& cacheRoot,
                 const std::vector<std::wstring>& entries,
                 int maxEntries) {
    if (maxEntries <= 0) {
        return;
    }
    std::error_code ec;
    fs::create_directories(cacheRoot, ec);
    fs::path histFile = cacheRoot / UserFileName(L"history", L".txt");
    std::ofstream out(histFile, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return;
    }
    size_t start = 0;
    if (entries.size() > static_cast<size_t>(maxEntries)) {
        start = entries.size() - static_cast<size_t>(maxEntries);
    }
    for (size_t i = start; i < entries.size(); i++) {
        std::string utf8 = WideToUtf8(entries[i]);
        out.write(utf8.data(), static_cast<std::streamsize>(utf8.size()));
        out.put('\n');
    }
}

void AppendHistoryLog(const fs::path& storageDir,
                      const WallpaperCandidate& c,
                      const std::wstring& monitorLabel) {
    if (storageDir.empty()) {
        return;
    }
    std::error_code ec;
    fs::create_directories(storageDir, ec);
    fs::path logFile = storageDir / UserFileName(L"history", L".log");

    std::vector<std::string> lines;
    {
        std::ifstream in(logFile, std::ios::binary);
        std::string existing;
        while (in.is_open() && std::getline(in, existing)) {
            if (!existing.empty() && existing.back() == '\r') {
                existing.pop_back();
            }
            if (!existing.empty()) {
                lines.push_back(std::move(existing));
            }
        }
    }

    std::wstring line = FormatTimestampUtc() + L"\t" + c.sourceName + L"\t" +
                        monitorLabel + L"\t" + c.title + L"\t" + c.localPath +
                        L"\t" + c.downloadUrl;
    lines.push_back(WideToUtf8(line));

    std::ofstream out(logFile, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return;
    }
    size_t start = 0;
    if (lines.size() > kMaxHistoryLogLines) {
        start = lines.size() - kMaxHistoryLogLines;
    }
    for (size_t i = start; i < lines.size(); i++) {
        out.write(lines[i].data(), static_cast<std::streamsize>(lines[i].size()));
        out.put('\n');
    }
}

bool IsImageFileExtension(const std::wstring& extLower, bool includeWebp) {
    if (extLower == L".jpg" || extLower == L".jpeg" || extLower == L".png" ||
        extLower == L".bmp" || extLower == L".dib" || extLower == L".tif" ||
        extLower == L".tiff" || extLower == L".jfif" || extLower == L".wdp" ||
        extLower == L".jxr") {
        return true;
    }
    if (includeWebp && extLower == L".webp") {
        return true;
    }
    return false;
}

bool HasValidImageMagic(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }
    unsigned char hdr[16]{};
    in.read(reinterpret_cast<char*>(hdr), sizeof(hdr));
    std::streamsize n = in.gcount();
    if (n < 12) {
        return false;
    }
    // JPEG: FF D8 FF
    if (hdr[0] == 0xFF && hdr[1] == 0xD8 && hdr[2] == 0xFF) {
        return true;
    }
    // PNG: 89 50 4E 47 0D 0A 1A 0A
    if (hdr[0] == 0x89 && hdr[1] == 0x50 && hdr[2] == 0x4E && hdr[3] == 0x47 &&
        hdr[4] == 0x0D && hdr[5] == 0x0A && hdr[6] == 0x1A && hdr[7] == 0x0A) {
        return true;
    }
    // BMP: "BM"
    if (hdr[0] == 'B' && hdr[1] == 'M') {
        return true;
    }
    // GIF: "GIF8"
    if (hdr[0] == 'G' && hdr[1] == 'I' && hdr[2] == 'F' && hdr[3] == '8') {
        return true;
    }
    // WebP: "RIFF"...."WEBP"
    if (hdr[0] == 'R' && hdr[1] == 'I' && hdr[2] == 'F' && hdr[3] == 'F' &&
        hdr[8] == 'W' && hdr[9] == 'E' && hdr[10] == 'B' && hdr[11] == 'P') {
        return true;
    }
    // TIFF: II*\0 or MM\0*
    if ((hdr[0] == 'I' && hdr[1] == 'I' && hdr[2] == 0x2A && hdr[3] == 0x00) ||
        (hdr[0] == 'M' && hdr[1] == 'M' && hdr[2] == 0x00 && hdr[3] == 0x2A)) {
        return true;
    }
    return false;
}

bool IsModOwnedCacheFile(const std::wstring& fileName,
                         const std::wstring& sourceName) {
    std::wstring prefix = ToLowerWide(sourceName) + L"_";
    std::wstring lowerName = ToLowerWide(fileName);
    return lowerName.rfind(prefix, 0) == 0;
}

void PruneCache(const fs::path& cacheRoot,
                const ModSettings& s,
                const std::unordered_set<std::wstring>& activePathsLower) {
    if (cacheRoot.empty()) {
        return;
    }
    int limit = s.keepHistoryFiles ? s.maxCacheFiles : 0;
    if (s.keepHistoryFiles && limit <= 0) {
        return;  // Unlimited
    }

    struct FileInfo {
        fs::path path;
        fs::file_time_type mtime;
    };
    std::vector<FileInfo> files;
    static const wchar_t* kSourceDirs[] = {L"wallhaven", L"bing", L"wikimedia",
                                           L"nasa", L"picsum"};
    for (const wchar_t* sub : kSourceDirs) {
        std::error_code ec;
        fs::path dir = cacheRoot / sub;
        if (!fs::exists(dir, ec) || !fs::is_directory(dir, ec)) {
            continue;
        }
        fs::directory_iterator it(dir, fs::directory_options::skip_permission_denied, ec);
        if (ec) {
            continue;
        }
        fs::directory_iterator end;
        for (; it != end; it.increment(ec)) {
            if (ec) {
                ec.clear();
                break;
            }
            if (g_stopRequested.load()) {
                return;
            }
            std::error_code entryEc;
            if (!it->is_regular_file(entryEc) || entryEc) {
                continue;
            }
            std::wstring fileName = it->path().filename().wstring();
            if (!IsModOwnedCacheFile(fileName, sub)) {
                continue;
            }
            std::wstring ext = ToLowerWide(it->path().extension().wstring());
            if (ext == L".tmp") {
                fs::remove(it->path(), entryEc);
                continue;
            }
            if (!IsImageFileExtension(ext, true)) {
                continue;
            }
            auto t = it->last_write_time(entryEc);
            if (!entryEc) {
                files.push_back({it->path(), t});
            }
        }
    }

    if (files.size() <= static_cast<size_t>(limit)) {
        return;
    }

    std::sort(files.begin(), files.end(),
              [](const FileInfo& a, const FileInfo& b) {
                  return a.mtime < b.mtime;
              });

    size_t toDelete = files.size() - static_cast<size_t>(limit);
    for (const auto& f : files) {
        if (toDelete == 0) {
            break;
        }
        std::wstring lower = ToLowerWide(f.path.wstring());
        if (activePathsLower.count(lower) > 0) {
            continue;
        }
        std::error_code rmEc;
        if (fs::remove(f.path, rmEc)) {
            toDelete--;
        }
    }
}

// ============================================================================
// WinHTTP Client (Timeouts, Default Safe Redirects, Streaming, Abortable)
// ============================================================================

struct ScopedWinHttp {
    HINTERNET h = nullptr;
    explicit ScopedWinHttp(HINTERNET handle = nullptr) : h(handle) {}
    ~ScopedWinHttp() {
        if (h) {
            WinHttpCloseHandle(h);
        }
    }
    ScopedWinHttp(const ScopedWinHttp&) = delete;
    ScopedWinHttp& operator=(const ScopedWinHttp&) = delete;
};

struct ActiveRequestGuard {
    HINTERNET h = nullptr;

    bool registerHandle(HINTERNET req) {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        if (g_stopRequested.load()) {
            WinHttpCloseHandle(req);
            return false;
        }
        g_activeRequest = req;
        h = req;
        return true;
    }

    ~ActiveRequestGuard() {
        HINTERNET toClose = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_httpMutex);
            if (h && g_activeRequest == h) {
                toClose = h;
                g_activeRequest = nullptr;
            }
            h = nullptr;
        }
        if (toClose) {
            WinHttpCloseHandle(toClose);
        }
    }

    ActiveRequestGuard() = default;
    ActiveRequestGuard(const ActiveRequestGuard&) = delete;
    ActiveRequestGuard& operator=(const ActiveRequestGuard&) = delete;
};

void CancelActiveHttpRequest() {
    HINTERNET toClose = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        if (g_activeRequest) {
            toClose = g_activeRequest;
            g_activeRequest = nullptr;
        }
    }
    if (toClose) {
        WinHttpCloseHandle(toClose);
    }
}

bool WinHttpPerformGet(const std::wstring& url,
                       const std::wstring& extraHeaders,
                       std::string* outBody,
                       const fs::path* outFilePath,
                       int* outStatusCode) {
    if (outStatusCode) {
        *outStatusCode = 0;
    }
    if (g_stopRequested.load()) {
        return false;
    }

    URL_COMPONENTSW uc{};
    uc.dwStructSize = sizeof(uc);
    wchar_t hostBuf[256]{};
    wchar_t pathBuf[2048]{};
    wchar_t extraBuf[2048]{};
    uc.lpszHostName = hostBuf;
    uc.dwHostNameLength = static_cast<DWORD>(std::size(hostBuf));
    uc.lpszUrlPath = pathBuf;
    uc.dwUrlPathLength = static_cast<DWORD>(std::size(pathBuf));
    uc.lpszExtraInfo = extraBuf;
    uc.dwExtraInfoLength = static_cast<DWORD>(std::size(extraBuf));

    if (!WinHttpCrackUrl(url.c_str(), static_cast<DWORD>(url.size()), 0, &uc)) {
        Wh_Log(L"WinHttpCrackUrl failed for %s (err=%lu)", url.c_str(),
               GetLastError());
        return false;
    }

    std::wstring requestTarget(uc.lpszUrlPath, uc.dwUrlPathLength);
    if (uc.dwExtraInfoLength > 0 && uc.lpszExtraInfo) {
        requestTarget.append(uc.lpszExtraInfo, uc.dwExtraInfoLength);
    }
    if (requestTarget.empty()) {
        requestTarget = L"/";
    }

    ScopedWinHttp hSession(WinHttpOpen(kUserAgent,
                                       WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                       WINHTTP_NO_PROXY_NAME,
                                       WINHTTP_NO_PROXY_BYPASS, 0));
    if (!hSession.h) {
        Wh_Log(L"WinHttpOpen failed (err=%lu)", GetLastError());
        return false;
    }

    // Responsive timeouts so unload and offline failures remain snappy
    WinHttpSetTimeouts(hSession.h, 5000, 5000, 10000, 15000);

    // Request TLS 1.2+ (fall back to TLS 1.2 on older Windows 10 builds)
    DWORD protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2 |
                      WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_3;
    if (!WinHttpSetOption(hSession.h, WINHTTP_OPTION_SECURE_PROTOCOLS,
                          &protocols, sizeof(protocols))) {
        protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2;
        WinHttpSetOption(hSession.h, WINHTTP_OPTION_SECURE_PROTOCOLS,
                         &protocols, sizeof(protocols));
    }

    ScopedWinHttp hConnect(
        WinHttpConnect(hSession.h, uc.lpszHostName, uc.nPort, 0));
    if (!hConnect.h) {
        Wh_Log(L"WinHttpConnect failed for %s (err=%lu)", uc.lpszHostName,
               GetLastError());
        return false;
    }

    DWORD flags =
        (uc.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    HINTERNET rawReq = WinHttpOpenRequest(
        hConnect.h, L"GET", requestTarget.c_str(), nullptr, WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    if (!rawReq) {
        Wh_Log(L"WinHttpOpenRequest failed (err=%lu)", GetLastError());
        return false;
    }

    ActiveRequestGuard hRequest;
    if (!hRequest.registerHandle(rawReq)) {
        return false;
    }

    // Default WinHTTP redirect policy already allows HTTPS->HTTPS and blocks
    // HTTPS->HTTP downgrades.

    PCWSTR headersPtr =
        extraHeaders.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS
                             : extraHeaders.c_str();
    DWORD headersLen = extraHeaders.empty()
                           ? 0
                           : static_cast<DWORD>(extraHeaders.size());

    if (!WinHttpSendRequest(hRequest.h, headersPtr, headersLen,
                            WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) {
        Wh_Log(L"WinHttpSendRequest failed for %s (err=%lu)", url.c_str(),
               GetLastError());
        return false;
    }

    if (!WinHttpReceiveResponse(hRequest.h, nullptr)) {
        Wh_Log(L"WinHttpReceiveResponse failed for %s (err=%lu)", url.c_str(),
               GetLastError());
        return false;
    }

    DWORD statusCode = 0;
    DWORD statusSize = sizeof(statusCode);
    if (!WinHttpQueryHeaders(
            hRequest.h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &statusSize,
            WINHTTP_NO_HEADER_INDEX)) {
        return false;
    }
    if (outStatusCode) {
        *outStatusCode = static_cast<int>(statusCode);
    }
    if (statusCode < 200 || statusCode >= 300) {
        Wh_Log(L"HTTP %lu for %s", statusCode, url.c_str());
        return false;
    }

    std::ofstream fileOut;
    if (outFilePath) {
        fileOut.open(*outFilePath, std::ios::binary | std::ios::trunc);
        if (!fileOut.is_open()) {
            Wh_Log(L"Failed to open temp file for writing: %s",
                   outFilePath->c_str());
            return false;
        }
    }
    if (outBody) {
        outBody->clear();
    }

    uint64_t totalBytes = 0;
    char buf[32768];
    while (!g_stopRequested.load()) {
        DWORD bytesRead = 0;
        if (!WinHttpReadData(hRequest.h, buf, sizeof(buf), &bytesRead)) {
            Wh_Log(L"WinHttpReadData failed for %s (err=%lu)", url.c_str(),
                   GetLastError());
            return false;
        }
        if (bytesRead == 0) {
            break;
        }
        totalBytes += bytesRead;
        if (outFilePath) {
            if (totalBytes > kMaxDownloadBytes) {
                Wh_Log(L"Download exceeded 40 MB safety cap: %s", url.c_str());
                return false;
            }
            fileOut.write(buf, static_cast<std::streamsize>(bytesRead));
            if (!fileOut.good()) {
                return false;
            }
        } else if (outBody) {
            if (totalBytes > kMaxJsonBytes) {
                Wh_Log(L"JSON response exceeded safety cap: %s", url.c_str());
                return false;
            }
            outBody->append(buf, bytesRead);
        }
    }

    if (g_stopRequested.load()) {
        return false;
    }

    if (outFilePath) {
        fileOut.flush();
        fileOut.close();
    }
    return totalBytes > 0;
}

bool HttpGetJson(const std::wstring& url,
                 JsonValue& outJson,
                 const std::wstring& extraHeaders = L"") {
    std::string body;
    int status = 0;
    std::wstring headers =
        L"Accept: application/json\r\n" + extraHeaders;
    if (!WinHttpPerformGet(url, headers, &body, nullptr, &status)) {
        return false;
    }
    JsonParser parser(body);
    if (!parser.parse(outJson)) {
        Wh_Log(L"Failed to parse JSON from %s", url.c_str());
        return false;
    }
    return true;
}

bool DownloadImageFile(const std::wstring& url,
                       const fs::path& destPath,
                       const std::wstring& extraHeaders = L"") {
    std::error_code ec;
    fs::create_directories(destPath.parent_path(), ec);

    fs::path tmpPath = destPath;
    tmpPath += L".tmp";

    int status = 0;
    bool ok = WinHttpPerformGet(url, extraHeaders, nullptr, &tmpPath, &status);
    if (!ok || !HasValidImageMagic(tmpPath)) {
        fs::remove(tmpPath, ec);
        return false;
    }

    if (!MoveFileExW(tmpPath.c_str(), destPath.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        fs::remove(tmpPath, ec);
        return false;
    }
    return true;
}

// ============================================================================
// Source Providers
// ============================================================================

std::vector<WallpaperCandidate> FetchLocalCandidates(const ModSettings& s) {
    std::vector<WallpaperCandidate> results;
    auto folders = SplitWide(s.localFolders, L';');
    if (folders.empty()) {
        Wh_Log(L"Local source selected, but no folder paths are configured.");
        return results;
    }

    auto categories = SplitWide(s.localCategories, L',');
    std::unordered_set<std::wstring> categorySet;
    for (const auto& c : categories) {
        categorySet.insert(ToLowerWide(c));
    }

    auto matchesCategory = [&](const fs::path& root, const fs::path& filePath) {
        if (categorySet.empty()) {
            return true;
        }
        std::error_code ec;
        fs::path rel = fs::relative(filePath.parent_path(), root, ec);
        if (ec || rel.empty() || rel == L".") {
            return false;
        }
        for (const auto& part : rel) {
            if (categorySet.count(ToLowerWide(part.wstring())) > 0) {
                return true;
            }
        }
        return false;
    };

    for (const auto& folderStr : folders) {
        fs::path root(folderStr);
        std::error_code ec;
        if (!fs::exists(root, ec) || !fs::is_directory(root, ec)) {
            Wh_Log(L"Local folder does not exist: %s", folderStr.c_str());
            continue;
        }

        auto processEntry = [&](const fs::directory_entry& entry) {
            std::error_code entryEc;
            if (!entry.is_regular_file(entryEc)) {
                return;
            }
            std::wstring ext = ToLowerWide(entry.path().extension().wstring());
            if (!IsImageFileExtension(ext, s.localIncludeWebp)) {
                return;
            }
            if (!matchesCategory(root, entry.path())) {
                return;
            }
            WallpaperCandidate c;
            c.id = L"local:" + ToLowerWide(entry.path().wstring());
            c.sourceName = L"local";
            c.title = entry.path().filename().wstring();
            c.localPath = entry.path().wstring();
            c.fileExt = ext;
            results.push_back(std::move(c));
        };

        if (s.localIncludeSubfolders || !categorySet.empty()) {
            for (fs::recursive_directory_iterator
                     it(root, fs::directory_options::skip_permission_denied,
                        ec),
                 end;
                 it != end; it.increment(ec)) {
                if (ec) {
                    ec.clear();
                    continue;
                }
                if (g_stopRequested.load()) {
                    return results;
                }
                processEntry(*it);
            }
        } else {
            for (fs::directory_iterator
                     it(root, fs::directory_options::skip_permission_denied,
                        ec),
                 end;
                 it != end; it.increment(ec)) {
                if (ec) {
                    ec.clear();
                    continue;
                }
                if (g_stopRequested.load()) {
                    return results;
                }
                processEntry(*it);
            }
        }
    }

    Wh_Log(L"Local source found %zu candidate(s).", results.size());
    return results;
}

std::vector<WallpaperCandidate> FetchCachedCandidates(const fs::path& cacheRoot,
                                                      const std::wstring& source,
                                                      bool includeWebp) {
    std::vector<WallpaperCandidate> results;
    if (cacheRoot.empty() || source.empty() || source == L"local") {
        return results;
    }
    std::error_code ec;
    fs::path dir = cacheRoot / source;
    if (!fs::exists(dir, ec) || !fs::is_directory(dir, ec)) {
        return results;
    }
    fs::directory_iterator it(dir, fs::directory_options::skip_permission_denied, ec);
    if (ec) {
        return results;
    }
    fs::directory_iterator end;
    for (; it != end; it.increment(ec)) {
        if (ec) {
            ec.clear();
            break;
        }
        if (g_stopRequested.load()) {
            return results;
        }
        std::error_code entryEc;
        if (!it->is_regular_file(entryEc) || entryEc) {
            continue;
        }
        std::wstring fileName = it->path().filename().wstring();
        if (!IsModOwnedCacheFile(fileName, source)) {
            continue;
        }
        std::wstring ext = ToLowerWide(it->path().extension().wstring());
        if (!IsImageFileExtension(ext, includeWebp)) {
            continue;
        }
        WallpaperCandidate c;
        c.id = source + L":cache:" + fileName;
        c.sourceName = source + L"-cache";
        c.title = fileName;
        c.localPath = it->path().wstring();
        c.fileExt = ext;
        results.push_back(std::move(c));
    }
    return results;
}

std::vector<WallpaperCandidate> FetchWallhavenCandidates(const ModSettings& s) {
    std::vector<WallpaperCandidate> results;

    std::wstring categories;
    categories.push_back(s.whGeneral ? L'1' : L'0');
    categories.push_back(s.whAnime ? L'1' : L'0');
    categories.push_back(s.whPeople ? L'1' : L'0');
    if (categories == L"000") {
        categories = L"100";
    }

    std::wstring purity = L"100";
    if (s.whPurity == L"sfw_sketchy") {
        purity = L"110";
    } else if (s.whPurity == L"all") {
        purity = L"111";
    }

    std::wstring url = L"https://wallhaven.cc/api/v1/search?categories=" +
                       categories + L"&purity=" + purity + L"&sorting=" +
                       UrlEncodeWide(s.whSorting);
    if (s.whSorting == L"toplist" && !s.whTopRange.empty()) {
        url += L"&topRange=" + UrlEncodeWide(s.whTopRange);
    }
    if (!s.whMinResolution.empty()) {
        url += L"&atleast=" + UrlEncodeWide(s.whMinResolution);
    }
    if (!s.whRatios.empty()) {
        url += L"&ratios=" + UrlEncodeWide(s.whRatios);
    }
    if (!s.whQuery.empty()) {
        url += L"&q=" + UrlEncodeWide(s.whQuery);
    }
    if (s.whSorting == L"random") {
        std::uniform_int_distribution<int> dist(1, 5);
        url += L"&page=" + std::to_wstring(dist(GetRng()));
    }

    std::wstring headers;
    if (!s.whApiKey.empty()) {
        headers = L"X-API-Key: " + s.whApiKey + L"\r\n";
    }

    JsonValue json;
    if (!HttpGetJson(url, json, headers)) {
        return results;
    }

    const auto* data = json.get("data");
    if (!data || !data->isArray()) {
        return results;
    }

    for (const auto& item : *data->asArray()) {
        const auto* idNode = item.get("id");
        const auto* pathNode = item.get("path");
        if (!idNode || !pathNode || !idNode->isString() ||
            !pathNode->isString()) {
            continue;
        }
        int w = item.get("dimension_x") ? item.get("dimension_x")->asInt() : 0;
        int h = item.get("dimension_y") ? item.get("dimension_y")->asInt() : 0;
        if (s.landscapeOnly && w > 0 && h > 0 && w < h) {
            continue;
        }
        std::wstring wid = Utf8ToWide(idNode->asString());
        std::wstring imgUrl = Utf8ToWide(pathNode->asString());

        WallpaperCandidate c;
        c.id = L"wallhaven:" + wid;
        c.sourceName = L"wallhaven";
        c.title = L"wallhaven-" + wid;
        c.downloadUrl = imgUrl;
        c.fileExt = ExtractExtensionFromUrl(imgUrl, L".jpg");
        results.push_back(std::move(c));
    }

    Wh_Log(L"Wallhaven returned %zu candidate(s).", results.size());
    return results;
}

std::vector<WallpaperCandidate> FetchBingCandidates(const ModSettings& s) {
    std::vector<WallpaperCandidate> results;

    std::wstring url =
        L"https://www.bing.com/HPImageArchive.aspx?format=js&idx=0&n=" +
        std::to_wstring(s.bingArchiveDays) + L"&mkt=" +
        UrlEncodeWide(s.bingRegion);

    JsonValue json;
    if (!HttpGetJson(url, json)) {
        return results;
    }

    const auto* images = json.get("images");
    if (!images || !images->isArray()) {
        return results;
    }

    for (const auto& img : *images->asArray()) {
        std::string urlBase =
            img.get("urlbase") ? img.get("urlbase")->asString() : "";
        std::string relUrl = img.get("url") ? img.get("url")->asString() : "";
        std::string startDate =
            img.get("startdate") ? img.get("startdate")->asString() : "";
        std::string title =
            img.get("title") ? img.get("title")->asString() : "";
        if (title.empty() && img.get("copyright")) {
            title = img.get("copyright")->asString();
        }
        if (urlBase.empty() && relUrl.empty()) {
            continue;
        }

        std::wstring primaryUrl;
        std::wstring fallbackUrl;
        if (!urlBase.empty()) {
            if (s.bingResolution == L"1080p") {
                primaryUrl =
                    L"https://www.bing.com" + Utf8ToWide(urlBase) +
                    L"_1920x1080.jpg";
            } else {
                primaryUrl =
                    L"https://www.bing.com" + Utf8ToWide(urlBase) + L"_UHD.jpg";
                fallbackUrl = L"https://www.bing.com" + Utf8ToWide(urlBase) +
                              L"_1920x1080.jpg";
            }
        } else {
            primaryUrl = L"https://www.bing.com" + Utf8ToWide(relUrl);
        }
        if (fallbackUrl.empty() && !relUrl.empty()) {
            fallbackUrl = L"https://www.bing.com" + Utf8ToWide(relUrl);
        }

        std::wstring idKey = Utf8ToWide(startDate) + L"_" + s.bingRegion;
        if (!urlBase.empty()) {
            std::wstring baseW = Utf8ToWide(urlBase);
            size_t eq = baseW.find(L"id=");
            if (eq != std::wstring::npos) {
                idKey = baseW.substr(eq + 3);
            }
        }

        WallpaperCandidate c;
        c.id = L"bing:" + idKey;
        c.sourceName = L"bing";
        c.title = title.empty() ? idKey : Utf8ToWide(title);
        c.downloadUrl = std::move(primaryUrl);
        c.fallbackUrl = std::move(fallbackUrl);
        c.fileExt = L".jpg";
        results.push_back(std::move(c));
    }

    Wh_Log(L"Bing returned %zu candidate(s).", results.size());
    return results;
}

std::vector<WallpaperCandidate> FetchWikimediaCandidates(const ModSettings& s) {
    std::vector<WallpaperCandidate> results;

    std::wstring category = s.wikiCategory;
    if (category == L"custom") {
        category = s.wikiCustomCategory;
    }
    if (category.empty()) {
        category = L"Featured_pictures_of_landscapes";
    }
    // Strip optional "Category:" prefix if user typed it
    if (ToLowerWide(category).rfind(L"category:", 0) == 0) {
        category = category.substr(9);
    }

    std::wstring url =
        L"https://commons.wikimedia.org/w/api.php?action=query&format=json"
        L"&generator=categorymembers&gcmtype=file&gcmlimit=50&gcmtitle=" +
        UrlEncodeWide(L"Category:" + category) +
        L"&prop=imageinfo&iiprop=url|size|mime";
    if (s.wikiMaxWidth > 0) {
        url += L"&iiurlwidth=" + std::to_wstring(s.wikiMaxWidth);
    }

    JsonValue json;
    if (!HttpGetJson(url, json)) {
        return results;
    }

    const auto* query = json.get("query");
    const auto* pages = query ? query->get("pages") : nullptr;
    if (!pages || !pages->isObject()) {
        return results;
    }

    for (const auto& [pageId, pageVal] :
         std::get<JsonValue::Object>(pages->data)) {
        const auto* infoArr = pageVal.get("imageinfo");
        if (!infoArr || !infoArr->isArray() || infoArr->asArray()->empty()) {
            continue;
        }
        const auto& info = (*infoArr->asArray())[0];
        std::string mime = ToLowerAscii(
            info.get("mime") ? info.get("mime")->asString() : "");
        if (mime != "image/jpeg" && mime != "image/png") {
            continue;
        }
        int w = info.get("width") ? info.get("width")->asInt() : 0;
        int h = info.get("height") ? info.get("height")->asInt() : 0;
        if (w < 1280 || h < 720) {
            continue;
        }
        if (s.landscapeOnly && w < h) {
            continue;
        }

        std::string origUrl = info.get("url") ? info.get("url")->asString() : "";
        std::string thumbUrl =
            info.get("thumburl") ? info.get("thumburl")->asString() : "";
        std::string chosenUrl =
            (!thumbUrl.empty() && s.wikiMaxWidth > 0 && w > s.wikiMaxWidth)
                ? thumbUrl
                : origUrl;
        if (chosenUrl.empty()) {
            continue;
        }

        std::wstring title =
            pageVal.get("title") ? Utf8ToWide(pageVal.get("title")->asString())
                                 : Utf8ToWide("wikimedia_" + pageId);
        if (ToLowerWide(title).rfind(L"file:", 0) == 0) {
            title = title.substr(5);
        }

        WallpaperCandidate c;
        c.id = L"wikimedia:" + Utf8ToWide(pageId);
        c.sourceName = L"wikimedia";
        c.title = title;
        c.downloadUrl = Utf8ToWide(chosenUrl);
        c.fallbackUrl = Utf8ToWide(origUrl);
        c.fileExt = (mime == "image/png") ? L".png" : L".jpg";
        results.push_back(std::move(c));
    }

    Wh_Log(L"Wikimedia Commons returned %zu candidate(s).", results.size());
    return results;
}

std::vector<WallpaperCandidate> FetchNasaCandidates(const ModSettings& s) {
    std::vector<WallpaperCandidate> results;

    std::wstring url =
        L"https://images-api.nasa.gov/search?media_type=image&page_size=50&q=" +
        UrlEncodeWide(s.nasaQuery);

    JsonValue json;
    if (!HttpGetJson(url, json)) {
        return results;
    }

    const auto* collection = json.get("collection");
    const auto* items = collection ? collection->get("items") : nullptr;
    if (!items || !items->isArray()) {
        return results;
    }

    for (const auto& item : *items->asArray()) {
        std::string manifestHref =
            item.get("href") ? item.get("href")->asString() : "";
        const auto* dataArr = item.get("data");
        if (!dataArr || !dataArr->isArray() || dataArr->asArray()->empty()) {
            continue;
        }
        const auto& meta = (*dataArr->asArray())[0];
        std::string nasaId =
            meta.get("nasa_id") ? meta.get("nasa_id")->asString() : "";
        std::string title =
            meta.get("title") ? meta.get("title")->asString() : nasaId;
        if (nasaId.empty() || manifestHref.empty()) {
            continue;
        }

        WallpaperCandidate c;
        c.id = L"nasa:" + Utf8ToWide(nasaId);
        c.sourceName = L"nasa";
        c.title = Utf8ToWide(title);
        c.assetManifestUrl = Utf8ToWide(manifestHref);
        c.fileExt = L".jpg";
        results.push_back(std::move(c));
    }

    Wh_Log(L"NASA Image Library returned %zu candidate(s).", results.size());
    return results;
}

bool ResolveNasaAssetUrl(WallpaperCandidate& c, const ModSettings& s) {
    if (!c.downloadUrl.empty() || c.assetManifestUrl.empty()) {
        return !c.downloadUrl.empty();
    }
    JsonValue manifest;
    if (!HttpGetJson(c.assetManifestUrl, manifest) || !manifest.isArray()) {
        return false;
    }

    std::wstring origJpg, largeJpg, mediumJpg, origPng;
    for (const auto& entry : *manifest.asArray()) {
        if (!entry.isString()) {
            continue;
        }
        std::wstring u = Utf8ToWide(entry.asString());
        std::wstring lower = ToLowerWide(u);
        if (lower.find(L"~orig.jpg") != std::wstring::npos ||
            lower.find(L"~orig.jpeg") != std::wstring::npos) {
            origJpg = u;
        } else if (lower.find(L"~large.jpg") != std::wstring::npos) {
            largeJpg = u;
        } else if (lower.find(L"~medium.jpg") != std::wstring::npos) {
            mediumJpg = u;
        } else if (lower.find(L"~orig.png") != std::wstring::npos) {
            origPng = u;
        }
    }

    if (s.nasaPreferredSize == L"orig") {
        if (!origJpg.empty()) {
            c.downloadUrl = origJpg;
        } else if (!largeJpg.empty()) {
            c.downloadUrl = largeJpg;
        } else if (!origPng.empty()) {
            c.downloadUrl = origPng;
            c.fileExt = L".png";
        } else if (!mediumJpg.empty()) {
            c.downloadUrl = mediumJpg;
        }
    } else {
        if (!largeJpg.empty()) {
            c.downloadUrl = largeJpg;
        } else if (!origJpg.empty()) {
            c.downloadUrl = origJpg;
        } else if (!mediumJpg.empty()) {
            c.downloadUrl = mediumJpg;
        } else if (!origPng.empty()) {
            c.downloadUrl = origPng;
            c.fileExt = L".png";
        }
    }

    // Ensure https:// (NASA sometimes returns http:// in manifests)
    if (c.downloadUrl.rfind(L"http://", 0) == 0) {
        c.downloadUrl = L"https://" + c.downloadUrl.substr(7);
    }
    return !c.downloadUrl.empty();
}

std::vector<WallpaperCandidate> FetchPicsumCandidates(const ModSettings& s) {
    std::vector<WallpaperCandidate> results;

    int page = 1;
    if (s.selectionOrder == L"sequential") {
        int64_t lastPage = GetStoredInt64(UserKey(kStateLastPicsumPage).c_str(), 0);
        page = static_cast<int>((lastPage % s.picsumMaxPages) + 1);
        SetStoredInt64(UserKey(kStateLastPicsumPage).c_str(), page);
    } else {
        std::uniform_int_distribution<int> dist(1, s.picsumMaxPages);
        page = dist(GetRng());
    }

    std::wstring url = L"https://picsum.photos/v2/list?page=" +
                       std::to_wstring(page) + L"&limit=30";

    JsonValue json;
    if (!HttpGetJson(url, json) || !json.isArray()) {
        return results;
    }

    for (const auto& item : *json.asArray()) {
        std::string id = item.get("id") ? item.get("id")->asString() : "";
        if (id.empty()) {
            continue;
        }
        int w = item.get("width") ? item.get("width")->asInt() : 0;
        int h = item.get("height") ? item.get("height")->asInt() : 0;
        if (s.landscapeOnly && w > 0 && h > 0 && w < h) {
            continue;
        }
        std::string author =
            item.get("author") ? item.get("author")->asString() : "Unknown";

        std::wstring wid = Utf8ToWide(id);
        std::wstring imgUrl = L"https://picsum.photos/id/" + wid + L"/" +
                              std::to_wstring(s.picsumWidth) + L"/" +
                              std::to_wstring(s.picsumHeight);

        WallpaperCandidate c;
        c.id = L"picsum:" + wid + L"_" + std::to_wstring(s.picsumWidth) +
               L"x" + std::to_wstring(s.picsumHeight);
        c.sourceName = L"picsum";
        c.title = L"picsum-" + wid + L" by " + Utf8ToWide(author);
        c.downloadUrl = imgUrl;
        c.fileExt = L".jpg";
        results.push_back(std::move(c));
    }

    Wh_Log(L"Picsum Photos returned %zu candidate(s) (page %d).",
           results.size(), page);
    return results;
}

std::vector<WallpaperCandidate> FetchCandidates(const ModSettings& s) {
    if (s.source == L"local") {
        return FetchLocalCandidates(s);
    }
    if (s.source == L"wallhaven") {
        return FetchWallhavenCandidates(s);
    }
    if (s.source == L"bing") {
        return FetchBingCandidates(s);
    }
    if (s.source == L"wikimedia") {
        return FetchWikimediaCandidates(s);
    }
    if (s.source == L"nasa") {
        return FetchNasaCandidates(s);
    }
    if (s.source == L"picsum") {
        return FetchPicsumCandidates(s);
    }
    Wh_Log(L"Unknown wallpaper source: %s", s.source.c_str());
    return {};
}

// ============================================================================
// Candidate Selection & Download
// ============================================================================

std::vector<size_t> SelectCandidates(
    const std::vector<WallpaperCandidate>& all,
    size_t countNeeded,
    const ModSettings& s,
    const std::unordered_set<std::wstring>& historySet,
    const std::unordered_set<std::wstring>& alreadyPicked) {
    std::vector<size_t> chosen;
    if (all.empty() || countNeeded == 0) {
        return chosen;
    }

    // Build sorted index list for deterministic sequential mode
    std::vector<size_t> ordered(all.size());
    for (size_t i = 0; i < all.size(); i++) {
        ordered[i] = i;
    }

    if (s.selectionOrder == L"sequential") {
        std::sort(ordered.begin(), ordered.end(), [&](size_t a, size_t b) {
            return all[a].id < all[b].id;
        });

        std::wstring lastSource =
            GetStoredString(UserKey(kStateLastSeqSource).c_str());
        std::wstring lastId = GetStoredString(UserKey(kStateLastSeqId).c_str());
        size_t startIdx = 0;
        if (lastSource == s.source && !lastId.empty()) {
            for (size_t i = 0; i < ordered.size(); i++) {
                if (all[ordered[i]].id > lastId) {
                    startIdx = i;
                    break;
                }
            }
        }

        // First pass: skip history & alreadyPicked
        for (size_t pass = 0; pass < 2 && chosen.size() < countNeeded; pass++) {
            for (size_t step = 0;
                 step < ordered.size() && chosen.size() < countNeeded; step++) {
                size_t idx = ordered[(startIdx + step) % ordered.size()];
                const auto& id = all[idx].id;
                if (alreadyPicked.count(id) > 0) {
                    continue;
                }
                if (std::find(chosen.begin(), chosen.end(), idx) !=
                    chosen.end()) {
                    continue;
                }
                if (pass == 0 && s.avoidRepeats && historySet.count(id) > 0) {
                    continue;
                }
                chosen.push_back(idx);
            }
        }
    } else {
        std::shuffle(ordered.begin(), ordered.end(), GetRng());
        for (size_t pass = 0; pass < 2 && chosen.size() < countNeeded; pass++) {
            for (size_t idx : ordered) {
                if (chosen.size() >= countNeeded) {
                    break;
                }
                const auto& id = all[idx].id;
                if (alreadyPicked.count(id) > 0) {
                    continue;
                }
                if (std::find(chosen.begin(), chosen.end(), idx) !=
                    chosen.end()) {
                    continue;
                }
                if (pass == 0 && s.avoidRepeats && historySet.count(id) > 0) {
                    continue;
                }
                chosen.push_back(idx);
            }
        }
    }

    // If monitor count exceeds unique candidates, allow reusing from all
    if (chosen.empty()) {
        chosen.push_back(ordered[0]);
    }
    return chosen;
}

bool EnsureLocalFile(WallpaperCandidate& c,
                     const ModSettings& s,
                     const fs::path& cacheRoot) {
    if (!c.localPath.empty()) {
        std::error_code ec;
        return fs::exists(c.localPath, ec) && fs::is_regular_file(c.localPath, ec);
    }

    if (cacheRoot.empty()) {
        return false;
    }

    std::wstring safeBase = SanitizeFileName(c.id);

    // Resolve NASA asset manifest before checking cache so PNG assets are found
    // under their actual extension without re-fetching every time.
    if (c.sourceName == L"nasa" && c.downloadUrl.empty()) {
        if (!ResolveNasaAssetUrl(c, s)) {
            Wh_Log(L"Could not resolve NASA asset URL for %s", c.id.c_str());
            return false;
        }
    }

    std::wstring ext = c.fileExt.empty() ? L".jpg" : c.fileExt;
    fs::path destPath = cacheRoot / c.sourceName / (safeBase + ext);
    std::error_code ec;
    if (fs::exists(destPath, ec) && fs::file_size(destPath, ec) > 0 &&
        HasValidImageMagic(destPath)) {
        c.localPath = destPath.wstring();
        return true;
    }

    // Never forward API keys to image CDN hosts.
    if (!c.downloadUrl.empty() &&
        DownloadImageFile(c.downloadUrl, destPath)) {
        c.localPath = destPath.wstring();
        return true;
    }

    if (!c.fallbackUrl.empty()) {
        std::wstring fbExt = ExtractExtensionFromUrl(c.fallbackUrl, L".jpg");
        fs::path fbPath = cacheRoot / c.sourceName / (safeBase + fbExt);
        if (DownloadImageFile(c.fallbackUrl, fbPath)) {
            c.localPath = fbPath.wstring();
            c.downloadUrl = c.fallbackUrl;
            return true;
        }
    }

    return false;
}

// ============================================================================
// Desktop Wallpaper Application (COM IDesktopWallpaper)
// ============================================================================

DESKTOP_WALLPAPER_POSITION ParseFitStyle(const std::wstring& fit) {
    if (fit == L"center") {
        return DWPOS_CENTER;
    }
    if (fit == L"tile") {
        return DWPOS_TILE;
    }
    if (fit == L"stretch") {
        return DWPOS_STRETCH;
    }
    if (fit == L"fit") {
        return DWPOS_FIT;
    }
    if (fit == L"span") {
        return DWPOS_SPAN;
    }
    return DWPOS_FILL;
}

std::vector<std::wstring> GetActiveMonitorIds(IDesktopWallpaper* wallpaper) {
    std::vector<std::wstring> monitors;
    UINT count = 0;
    if (FAILED(wallpaper->GetMonitorDevicePathCount(&count))) {
        return monitors;
    }
    for (UINT i = 0; i < count; i++) {
        LPWSTR monitorId = nullptr;
        if (SUCCEEDED(wallpaper->GetMonitorDevicePathAt(i, &monitorId)) &&
            monitorId) {
            RECT rc{};
            if (SUCCEEDED(wallpaper->GetMonitorRECT(monitorId, &rc)) &&
                (rc.right > rc.left) && (rc.bottom > rc.top)) {
                monitors.emplace_back(monitorId);
            }
            CoTaskMemFree(monitorId);
        }
    }
    return monitors;
}

void BackupOriginalWallpaperIfNeeded(IDesktopWallpaper* wallpaper) {
    std::wstring savedKey = UserKey(kStateBackupSaved);
    if (Wh_GetIntValue(savedKey.c_str(), 0) != 0) {
        return;
    }

    DESKTOP_WALLPAPER_POSITION pos = DWPOS_FILL;
    if (SUCCEEDED(wallpaper->GetPosition(&pos))) {
        Wh_SetIntValue(UserKey(kStateBackupPosition).c_str(),
                       static_cast<int>(pos));
    }

    DESKTOP_SLIDESHOW_STATE state = static_cast<DESKTOP_SLIDESHOW_STATE>(0);
    bool slideshowActive = false;
    if (SUCCEEDED(wallpaper->GetStatus(&state))) {
        slideshowActive = (state & DSS_SLIDESHOW) != 0;
    }
    Wh_SetIntValue(UserKey(kStateBackupSlideshow).c_str(),
                   slideshowActive ? 1 : 0);

    LPWSTR allWall = nullptr;
    if (SUCCEEDED(wallpaper->GetWallpaper(nullptr, &allWall)) && allWall) {
        Wh_SetStringValue(UserKey(kStateBackupWallpaperAll).c_str(), allWall);
        CoTaskMemFree(allWall);
    } else {
        Wh_SetStringValue(UserKey(kStateBackupWallpaperAll).c_str(), L"");
    }

    std::vector<std::wstring> monitorIds = GetActiveMonitorIds(wallpaper);
    int savedCount = 0;
    for (size_t i = 0; i < monitorIds.size(); i++) {
        LPWSTR monWall = nullptr;
        if (SUCCEEDED(wallpaper->GetWallpaper(monitorIds[i].c_str(), &monWall)) &&
            monWall) {
            std::wstring idKey =
                UserKey((L"backupMonId_" + std::to_wstring(savedCount)).c_str());
            std::wstring pathKey = UserKey(
                (L"backupMonPath_" + std::to_wstring(savedCount)).c_str());
            Wh_SetStringValue(idKey.c_str(), monitorIds[i].c_str());
            Wh_SetStringValue(pathKey.c_str(), monWall);
            CoTaskMemFree(monWall);
            savedCount++;
        }
    }
    Wh_SetIntValue(UserKey(kStateBackupMonitorCount).c_str(), savedCount);
    Wh_SetIntValue(savedKey.c_str(), 1);
    Wh_Log(L"Saved original desktop wallpaper backup for SID %s (%d monitor(s), slideshow=%s).",
           GetCurrentUserSid().c_str(), savedCount,
           slideshowActive ? L"yes" : L"no");
}

void RestoreOriginalWallpaper() {
    std::wstring savedKey = UserKey(kStateBackupSaved);
    if (Wh_GetIntValue(savedKey.c_str(), 0) == 0) {
        return;
    }

    HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool comInit = SUCCEEDED(comHr);

    std::wstring posKey = UserKey(kStateBackupPosition);
    std::wstring slideshowKey = UserKey(kStateBackupSlideshow);
    std::wstring allKey = UserKey(kStateBackupWallpaperAll);
    std::wstring countKey = UserKey(kStateBackupMonitorCount);

    IDesktopWallpaper* pWallpaper = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                  IID_PPV_ARGS(&pWallpaper));
    if (SUCCEEDED(hr) && pWallpaper) {
        int savedPos =
            Wh_GetIntValue(posKey.c_str(), static_cast<int>(DWPOS_FILL));
        pWallpaper->SetPosition(
            static_cast<DESKTOP_WALLPAPER_POSITION>(savedPos));

        int monCount = Wh_GetIntValue(countKey.c_str(), 0);
        if (monCount > 0) {
            for (int i = 0; i < monCount; i++) {
                std::wstring idKey =
                    UserKey((L"backupMonId_" + std::to_wstring(i)).c_str());
                std::wstring pathKey =
                    UserKey((L"backupMonPath_" + std::to_wstring(i)).c_str());
                std::wstring monId = GetStoredString(idKey.c_str());
                std::wstring monPath = GetStoredString(pathKey.c_str());
                if (!monId.empty() && !monPath.empty()) {
                    pWallpaper->SetWallpaper(monId.c_str(), monPath.c_str());
                }
                Wh_DeleteValue(idKey.c_str());
                Wh_DeleteValue(pathKey.c_str());
            }
        } else {
            std::wstring allPath = GetStoredString(allKey.c_str());
            if (!allPath.empty()) {
                pWallpaper->SetWallpaper(nullptr, allPath.c_str());
            }
        }

        if (Wh_GetIntValue(slideshowKey.c_str(), 0) != 0) {
            Wh_Log(L"Original desktop for SID %s used a slideshow/Spotlight; "
                   L"restored static wallpaper path(s) and fit style.",
                   GetCurrentUserSid().c_str());
        } else {
            Wh_Log(L"Restored original desktop wallpaper and fit style for SID %s.",
                   GetCurrentUserSid().c_str());
        }

        pWallpaper->Release();
    } else {
        Wh_Log(L"Failed to create IDesktopWallpaper for restore: 0x%08lX", hr);
    }

    Wh_DeleteValue(posKey.c_str());
    Wh_DeleteValue(slideshowKey.c_str());
    Wh_DeleteValue(allKey.c_str());
    Wh_DeleteValue(countKey.c_str());
    Wh_SetIntValue(savedKey.c_str(), 0);

    if (comInit) {
        CoUninitialize();
    }
}

bool ApplyRotation(const ModSettings& s) {
    fs::path storageDir = GetModStorageDir();
    if (storageDir.empty()) {
        Wh_Log(L"Skipping rotation: Windhawk mod storage path unavailable.");
        return false;
    }

    fs::path cacheRoot = GetCacheRoot(s, storageDir);
    if (s.source != L"local" && cacheRoot.empty()) {
        Wh_Log(L"Skipping rotation: cache directory unavailable.");
        return false;
    }

    std::vector<std::wstring> historyList = LoadHistory(storageDir);
    std::unordered_set<std::wstring> historySet(historyList.begin(),
                                                historyList.end());

    // Fetch candidates from active source
    std::vector<WallpaperCandidate> candidates = FetchCandidates(s);
    bool usedOfflineFallback = false;

    if (candidates.empty() && s.source != L"local" &&
        s.offlineFallbackToCache) {
        candidates = FetchCachedCandidates(cacheRoot, s.source, true);
        usedOfflineFallback = !candidates.empty();
        if (usedOfflineFallback) {
            Wh_Log(L"Online source '%s' unavailable; falling back to %zu "
                   L"cached wallpaper(s).",
                   s.source.c_str(), candidates.size());
        }
    }

    if (candidates.empty()) {
        Wh_Log(L"No wallpaper candidates available for source '%s'.",
               s.source.c_str());
        return false;
    }

    if (g_stopRequested.load()) {
        return false;
    }

    // Create IDesktopWallpaper COM instance
    IDesktopWallpaper* pWallpaper = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                  IID_PPV_ARGS(&pWallpaper));
    if (FAILED(hr) || !pWallpaper) {
        Wh_Log(L"CoCreateInstance(CLSID_DesktopWallpaper) failed: 0x%08lX", hr);
        return false;
    }

    BackupOriginalWallpaperIfNeeded(pWallpaper);

    DESKTOP_WALLPAPER_POSITION pos = ParseFitStyle(s.fitStyle);
    hr = pWallpaper->SetPosition(pos);
    if (FAILED(hr)) {
        Wh_Log(L"IDesktopWallpaper::SetPosition failed: 0x%08lX", hr);
    }

    std::vector<std::wstring> monitorIds;
    if (s.perMonitor) {
        monitorIds = GetActiveMonitorIds(pWallpaper);
    }
    size_t slotsNeeded = (!monitorIds.empty()) ? monitorIds.size() : 1;

    std::unordered_set<std::wstring> pickedIds;
    std::unordered_set<std::wstring> activePathsLower;
    std::vector<WallpaperCandidate> appliedItems;

    // Try up to 5 attempts per slot so failed downloads seamlessly skip
    // to the next candidate
    for (size_t slot = 0; slot < slotsNeeded; slot++) {
        if (g_stopRequested.load()) {
            break;
        }
        bool slotApplied = false;
        for (int attempt = 0; attempt < 5 && !slotApplied; attempt++) {
            if (g_stopRequested.load()) {
                break;
            }
            auto indices =
                SelectCandidates(candidates, 1, s, historySet, pickedIds);
            if (indices.empty()) {
                break;
            }
            WallpaperCandidate chosen = candidates[indices[0]];
            pickedIds.insert(chosen.id);

            if (!EnsureLocalFile(chosen, s, cacheRoot)) {
                Wh_Log(L"Failed to prepare wallpaper image for '%s'; trying "
                       L"next candidate.",
                       chosen.id.c_str());
                continue;
            }

            PCWSTR targetMonitor =
                (!monitorIds.empty()) ? monitorIds[slot].c_str() : nullptr;
            hr = pWallpaper->SetWallpaper(targetMonitor,
                                          chosen.localPath.c_str());
            if (SUCCEEDED(hr)) {
                std::wstring monLabel =
                    targetMonitor ? (L"monitor#" + std::to_wstring(slot + 1))
                                  : L"all";
                Wh_Log(L"Set wallpaper (%s) -> %s [%s]", monLabel.c_str(),
                       chosen.localPath.c_str(), chosen.title.c_str());

                activePathsLower.insert(ToLowerWide(chosen.localPath));
                appliedItems.push_back(chosen);
                historyList.push_back(chosen.id);
                historySet.insert(chosen.id);
                AppendHistoryLog(storageDir, chosen, monLabel);

                if (s.selectionOrder == L"sequential" && !usedOfflineFallback) {
                    Wh_SetStringValue(UserKey(kStateLastSeqSource).c_str(),
                                      s.source.c_str());
                    Wh_SetStringValue(UserKey(kStateLastSeqId).c_str(),
                                      chosen.id.c_str());
                }
                slotApplied = true;
            } else {
                Wh_Log(L"SetWallpaper failed (0x%08lX) for %s", hr,
                       chosen.localPath.c_str());
            }
        }

        // If every unique candidate was exhausted, stop looping
        if (!slotApplied && pickedIds.size() >= candidates.size()) {
            break;
        }
    }

    pWallpaper->Release();

    if (!appliedItems.empty()) {
        SetStoredInt64(UserKey(kStateLastChange).c_str(),
                       GetCurrentEpochSeconds());
        SaveHistory(storageDir, historyList, s.maxHistoryEntries);
        PruneCache(cacheRoot, s, activePathsLower);
        return true;
    }
    return false;
}

// ============================================================================
// Global Hotkey Support
// ============================================================================

UINT ParseHotkeyModifiers(const std::wstring& modStr) {
    if (modStr == L"ctrl_shift") {
        return MOD_CONTROL | MOD_SHIFT;
    }
    if (modStr == L"alt_shift") {
        return MOD_ALT | MOD_SHIFT;
    }
    if (modStr == L"ctrl_alt_shift") {
        return MOD_CONTROL | MOD_ALT | MOD_SHIFT;
    }
    if (modStr == L"win_alt") {
        return MOD_WIN | MOD_ALT;
    }
    if (modStr == L"win_shift") {
        return MOD_WIN | MOD_SHIFT;
    }
    if (modStr == L"win_ctrl") {
        return MOD_WIN | MOD_CONTROL;
    }
    return MOD_CONTROL | MOD_ALT;
}

UINT ParseVirtualKey(const std::wstring& rawKey) {
    std::wstring k = ToLowerWide(TrimWide(rawKey));
    if (k.size() == 1) {
        wchar_t ch = k[0];
        if (ch >= L'a' && ch <= L'z') {
            return static_cast<UINT>(L'A' + (ch - L'a'));
        }
        if (ch >= L'0' && ch <= L'9') {
            return static_cast<UINT>(ch);
        }
    }
    if (k.size() >= 2 && k[0] == L'f') {
        try {
            int fnum = std::stoi(k.substr(1));
            if (fnum >= 1 && fnum <= 12) {
                return static_cast<UINT>(VK_F1 + (fnum - 1));
            }
        } catch (...) {
        }
    }
    if (k == L"right") return VK_RIGHT;
    if (k == L"left") return VK_LEFT;
    if (k == L"up") return VK_UP;
    if (k == L"down") return VK_DOWN;
    if (k == L"space") return VK_SPACE;
    if (k == L"pageup" || k == L"pgup") return VK_PRIOR;
    if (k == L"pagedown" || k == L"pgdn") return VK_NEXT;
    if (k == L"home") return VK_HOME;
    if (k == L"end") return VK_END;
    if (k == L"insert" || k == L"ins") return VK_INSERT;
    if (k == L"delete" || k == L"del") return VK_DELETE;
    return 0;
}

void UpdateHotkeyRegistration(const ModSettings& s, bool& isRegistered) {
    if (isRegistered) {
        UnregisterHotKey(nullptr, kHotkeyId);
        isRegistered = false;
    }
    if (!s.hotkeyEnabled) {
        Wh_Log(L"Global hotkey disabled.");
        return;
    }
    UINT vk = ParseVirtualKey(s.hotkeyKey);
    if (vk == 0) {
        Wh_Log(L"Invalid hotkey key '%s'; global hotkey not registered.",
               s.hotkeyKey.c_str());
        return;
    }
    UINT mods = ParseHotkeyModifiers(s.hotkeyModifiers);
    if (RegisterHotKey(nullptr, kHotkeyId, mods | MOD_NOREPEAT, vk)) {
        isRegistered = true;
        Wh_Log(L"Registered global hotkey: %s + %s", s.hotkeyModifiers.c_str(),
               s.hotkeyKey.c_str());
    } else {
        Wh_Log(L"Failed to register global hotkey '%s + %s' (err=%lu). Another "
               L"app may already be using it.",
               s.hotkeyModifiers.c_str(), s.hotkeyKey.c_str(), GetLastError());
    }
}

void DrainQueuedHotkeyMessages() {
    MSG msg{};
    while (PeekMessageW(&msg, nullptr, WM_HOTKEY, WM_HOTKEY, PM_REMOVE)) {
        // Discard extra queued presses triggered during rotation
    }
}

// ============================================================================
// Background Worker Thread
// ============================================================================

DWORD ComputeWaitTimeoutMs(const ModSettings& s,
                           int64_t lastAttemptEpoch,
                           int consecutiveFailures) {
    if (s.changeIntervalMinutes <= 0) {
        return INFINITE;
    }
    int64_t intervalSec =
        static_cast<int64_t>(s.changeIntervalMinutes) * 60LL;
    int64_t nowEpoch = GetCurrentEpochSeconds();

    int64_t targetDelaySec = intervalSec;
    int64_t refEpoch = GetStoredInt64(UserKey(kStateLastChange).c_str(), 0);

    if (consecutiveFailures > 0 && lastAttemptEpoch > 0) {
        // Exponential-style backoff after failures: 1m, 5m, 15m (capped at interval)
        static constexpr int64_t kBackoffSec[] = {60, 300, 900};
        size_t idx = std::min(static_cast<size_t>(consecutiveFailures - 1),
                              std::size(kBackoffSec) - 1);
        targetDelaySec = std::min(kBackoffSec[idx], intervalSec);
        refEpoch = lastAttemptEpoch;
    }

    int64_t elapsed = (refEpoch > 0 && nowEpoch >= refEpoch)
                          ? (nowEpoch - refEpoch)
                          : targetDelaySec;
    int64_t remainingSec = targetDelaySec - elapsed;
    if (remainingSec < 1) {
        remainingSec = 1;
    }
    // Cap individual waits at 24 days to avoid DWORD overflow
    constexpr int64_t kMaxWaitMs = 24LL * 24LL * 60LL * 60LL * 1000LL;
    int64_t waitMs = remainingSec * 1000LL;
    if (waitMs > kMaxWaitMs) {
        waitMs = kMaxWaitMs;
    }
    return static_cast<DWORD>(waitMs);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool comInit = SUCCEEDED(comHr);

    // Ensure this thread has a message queue for WM_HOTKEY delivery
    MSG initMsg{};
    PeekMessageW(&initMsg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    // Wait briefly after startup so desktop COM services are ready
    if (WaitForSingleObject(g_stopEvent, kStartupDelayMs) == WAIT_OBJECT_0) {
        if (comInit) {
            CoUninitialize();
        }
        return 0;
    }

    ModSettings currentSettings;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        currentSettings = g_settings;
    }

    bool hotkeyRegistered = false;
    UpdateHotkeyRegistration(currentSettings, hotkeyRegistered);

    int64_t lastAttemptEpoch = 0;
    int consecutiveFailures = 0;

    auto runRotationAttempt = [&]() {
        lastAttemptEpoch = GetCurrentEpochSeconds();
        if (ApplyRotation(currentSettings)) {
            consecutiveFailures = 0;
        } else {
            consecutiveFailures++;
            Wh_Log(L"Rotation attempt failed (consecutive failures: %d); "
                   L"backing off.",
                   consecutiveFailures);
        }
        DrainQueuedHotkeyMessages();
    };

    bool shouldRunNow = false;
    if (currentSettings.changeOnStartup) {
        shouldRunNow = true;
    } else if (currentSettings.changeIntervalMinutes > 0) {
        int64_t lastEpoch = GetStoredInt64(UserKey(kStateLastChange).c_str(), 0);
        int64_t nowEpoch = GetCurrentEpochSeconds();
        int64_t intervalSec =
            static_cast<int64_t>(currentSettings.changeIntervalMinutes) * 60LL;
        if (lastEpoch == 0 || (nowEpoch - lastEpoch) >= intervalSec) {
            shouldRunNow = true;
        }
    }

    if (shouldRunNow && !g_stopRequested.load()) {
        runRotationAttempt();
    }

    HANDLE waitHandles[2] = {g_stopEvent, g_reloadEvent};

    while (!g_stopRequested.load()) {
        DWORD timeoutMs = ComputeWaitTimeoutMs(
            currentSettings, lastAttemptEpoch, consecutiveFailures);
        DWORD waitRes = MsgWaitForMultipleObjects(2, waitHandles, FALSE,
                                                  timeoutMs, QS_ALLINPUT);

        if (waitRes == WAIT_OBJECT_0 || g_stopRequested.load()) {
            break;
        }

        if (waitRes == WAIT_OBJECT_0 + 1) {
            ResetEvent(g_reloadEvent);
            bool triggerNow = g_settingsTriggerChange.exchange(false);
            if (g_settingsDirty.exchange(false)) {
                {
                    std::lock_guard<std::mutex> lock(g_settingsMutex);
                    currentSettings = g_settings;
                }
                UpdateHotkeyRegistration(currentSettings, hotkeyRegistered);
                consecutiveFailures = 0;
            }
            if (triggerNow && !g_stopRequested.load()) {
                runRotationAttempt();
            }
            continue;
        }

        if (waitRes == WAIT_OBJECT_0 + 2) {
            bool hotkeyTriggered = false;
            MSG msg{};
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_HOTKEY && msg.wParam == kHotkeyId) {
                    hotkeyTriggered = true;
                } else {
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
            }
            if (hotkeyTriggered && !g_stopRequested.load()) {
                Wh_Log(L"Global hotkey pressed; rotating wallpaper...");
                runRotationAttempt();
            }
            continue;
        }

        if (waitRes == WAIT_TIMEOUT && !g_stopRequested.load()) {
            runRotationAttempt();
        }
    }

    if (hotkeyRegistered) {
        UnregisterHotKey(nullptr, kHotkeyId);
    }

    if (comInit) {
        CoUninitialize();
    }
    return 0;
}

}  // namespace

// ============================================================================
// Windhawk Tool Mod Lifecycle Callbacks
// ============================================================================

BOOL WhTool_ModInit() {
    Wh_Log(L"Initializing Smart Wallpaper Changer (tool mod)...");

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = LoadSettings();
    }

    g_stopRequested = false;
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_reloadEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !g_reloadEvent) {
        Wh_Log(L"Failed to create synchronization events.");
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        if (g_reloadEvent) {
            CloseHandle(g_reloadEvent);
            g_reloadEvent = nullptr;
        }
        return FALSE;
    }

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"Failed to start worker thread.");
        CloseHandle(g_stopEvent);
        CloseHandle(g_reloadEvent);
        g_stopEvent = nullptr;
        g_reloadEvent = nullptr;
        return FALSE;
    }

    Wh_Log(L"Smart Wallpaper Changer started.");
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    bool triggerNow = false;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = LoadSettings();
        triggerNow = g_settings.changeOnSettingsChanged;
    }
    g_settingsDirty = true;
    g_settingsTriggerChange = triggerNow;
    if (g_reloadEvent) {
        SetEvent(g_reloadEvent);
    }
    Wh_Log(L"Settings reloaded (immediate change: %s).",
           triggerNow ? L"yes" : L"no");
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninitializing Smart Wallpaper Changer...");
    g_stopRequested = true;
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_reloadEvent) {
        SetEvent(g_reloadEvent);
    }
    CancelActiveHttpRequest();
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_reloadEvent) {
        CloseHandle(g_reloadEvent);
        g_reloadEvent = nullptr;
    }
    RestoreOriginalWallpaper();
    Wh_Log(L"Smart Wallpaper Changer stopped.");
}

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
