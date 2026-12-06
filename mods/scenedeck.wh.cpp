// ==WindhawkMod==
// @id              scenedeck
// @name            SceneDeck
// @description     Horizontal card deck for Windows 11 virtual desktops with per-desktop Lively Wallpaper switching, Rainmeter layouts, and widget accent colors.
// @version         1.0.0
// @author          metanoid18
// @github          https://github.com/Metanoid18
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ldwrite -ldwmapi -lole32 -luuid -lshell32 -luser32 -lgdi32 -ladvapi32 -lpsapi -lcomdlg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# SceneDeck

SceneDeck is a virtual desktop card deck for Windows 11. It can attach a Lively Wallpaper
target, Rainmeter layout, or temporary Rainmeter color accent to each desktop. The mod runs
in Windhawk's tool process (`windhawk.exe`), outside Explorer.

## Screenshot

![SceneDeck virtual desktop deck](https://raw.githubusercontent.com/Metanoid18/windhawk-mods/scenedeck-shots/screenshots/scenedeck.png)

## Using SceneDeck

- `Ctrl + Alt + Space` opens the deck. Select a desktop with the pointer or keyboard, or
  use the final card to create a new desktop.
- `N` creates a reusable setup without creating a desktop. Use `E`, `F2`, or a card's
  context menu to edit a desktop and apply a saved setup.
- Browse copies selected video and image files into Lively's library when Lively is
  available. Static images can be kept in SceneDeck's Windhawk storage. Those copies keep
  a setup working after the original file moves or is deleted.
- Slideshow mode rotates through Lively's library or a selected folder.
- Rainmeter accents use `!SetVariable`, `!SetOption`, `!UpdateMeter`, and `!Redraw` in
  the running Rainmeter process. SceneDeck does not rewrite installed skin `.ini` or
  `.inc` files.

## Data and cleanup

- Profiles, saved setups, recovery state, copied static images, and cached still frames
  are stored in a per-user SID folder inside `Wh_GetModStoragePath`. SceneDeck falls back
  to the mod-storage root if it cannot create that SID folder.
- Saving a Rainmeter snapshot creates `SD_<name>` in Rainmeter's `Layouts` directory.
  This is a user-requested capture and remains after SceneDeck is disabled. Temporary
  `SD_Restore_<pid>_<n>` layouts are removed after a successful restore.
- Browsing animated or video media imports a copy into Lively's `Library\wallpapers`
  directory. Lively keeps those imported entries after SceneDeck is disabled.
- SceneDeck records the Rainmeter layout, resolved Lively wallpaper, and Windows
  per-desktop wallpaper before changing them. On unload it restores that state when the
  relevant service is available, or leaves the existing Lively wallpaper running if no
  baseline target was captured. If Explorer virtual desktop COM, Rainmeter, or Lively is
  unavailable, `session_state.ini` keeps the recovery work for the next start.
- Lively and Rainmeter processes started by SceneDeck continue running after unload.

## Requirements and limits

- SceneDeck enables virtual desktop commands only on the Windows 11 virtual-desktop
  interface layouts it recognizes: 22621/22631 with UBR 3085 or later, 26100, and 26200.
  On another build, it leaves those commands disabled.
- Virtual desktop COM, Rainmeter, and Lively are external processes. A desktop change can
  pause while one of them starts, restarts, or stops responding. SceneDeck uses bounded waits
  around external work. If a dependency is not ready, reopen the deck or switch again after it
  has recovered.
- SceneDeck can restore a Lively wallpaper only when it can locate the original package in the
  current Lively library. If a package moves, a URL target changes, or Lively uses a
  multi-monitor layout, verify the result in Lively after unloading the mod.
- Video still-frame extraction and large media imports can take time. Imports run in the
  background; a still frame may appear after the deck opens.

## Hotkey

The default binding is `Ctrl + Alt + Space`; Windows `Win + Tab` keeps its normal Task View
behavior. Choose another binding in Settings, or set `none` for tray-only use. If Windows or
another application already owns the selected shortcut, `RegisterHotKey` fails and SceneDeck
leaves the shortcut inactive. The tray icon remains available.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: Ctrl+Alt+Space
  $name: Toggle Hotkey
  $description: >-
    Global shortcut to open/close SceneDeck (e.g. Ctrl+Alt+Space, Alt+Shift+D).
    Uses RegisterHotKey without hijacking Win+Tab or already-taken bindings: if a shortcut
    is already claimed, that hotkey will not activate. Set to "none" for tray-only.
- showTrayIcon: true
  $name: Show System Tray Icon
  $description: Show the system tray icon for quick mouse access to the deck and active slideshows.
- syncExternalSwitches: true
  $name: Sync Setups on External Switches
  $description: >-
    Apply per-desktop Lively Wallpaper, Rainmeter layouts, and accent colors
    when switching virtual desktops externally (e.g. Win+Tab or Ctrl+Win+Left/Right).
- fullscreenSuppression: true
  $name: Suppress Hotkey in Fullscreen Apps
  $description: Prevent the global hotkey from interrupting fullscreen games or exclusive fullscreen apps.
- themeMode: auto
  $name: Overlay & Glass Theme
  $description: >-
    Choose Auto to match light/dark glass from the active desktop wallpaper,
    or lock both the deck and setup modal to Frosted Dark or Frosted Light.
  $options:
  - auto: Auto (Match Wallpaper)
  - dark: Frosted Dark
  - light: Frosted Light
- glassOpacity: 68
  $name: Modal Glass Opacity (%)
  $description: Frosted Acrylic opacity of the setup editor modal (25-95%). Lower values show more of the desktop deck behind the modal.
- animationSpeed: 100
  $name: Animation Speed (%)
  $description: Speed multiplier for spring open/close/scroll transitions (50-200%).
- cardScale: 100
  $name: Card Size Scale (%)
  $description: Vertical and proportional scale of desktop cards in the horizontal deck (75-130%).
- cardSkew: 100
  $name: Card Parallelogram Slant (%)
  $description: Horizontal slant angle of desktop cards (0-150%). Set 0 for upright vertical cards.
- cardSpacing: 100
  $name: Deck Card Spacing (%)
  $description: Horizontal overlap spacing between adjacent cards in the deck (60-115%).
- showWindowPreviews: true
  $name: Show Window Previews in Cards
  $description: Render miniature live/cached window thumbnails inside desktop cards.
- showAppDock: true
  $name: Show App Icon Dock in Cards
  $description: Display the compact running-app icon dock along the bottom of desktop cards.
- slideshowInterval: 60
  $name: Slideshow Interval (Seconds)
  $description: How often desktops set to Slideshow mode advance to the next wallpaper (10-3600 seconds).
- slideshowShuffle: false
  $name: Shuffle Slideshow Order
  $description: Pick random wallpapers instead of sequential order when advancing Slideshow mode.
*/
// ==/WindhawkModSettings==

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#ifndef WINVER
#define WINVER 0x0A00
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <inspectable.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <objbase.h>
#include <objectarray.h>
#include <psapi.h>
#include <sddl.h>
#include <servprov.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <tlhelp32.h>
#include <wincodec.h>

#if __has_include(<winstring.h>)
#include <winstring.h>
#else
DECLARE_HANDLE(HSTRING__);
typedef HSTRING__* HSTRING;
#endif

#ifndef PW_RENDERFULLCONTENT
#define PW_RENDERFULLCONTENT 0x00000002
#endif

#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <deque>
#include <functional>
#include <future>
#include <iterator>
#include <memory>
#include <mutex>
#include <optional>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Bundled from src/core/al_types.hpp
// ---------------------------------------------------------------------------
namespace al {

struct PixelRect {
    int left = 0;
    int top = 0;
    int right = 0;
    int bottom = 0;

    int width() const { return right - left; }
    int height() const { return bottom - top; }
    bool empty() const { return width() <= 0 || height() <= 0; }
};

struct FloatRect {
    float left = 0.0f;
    float top = 0.0f;
    float right = 0.0f;
    float bottom = 0.0f;

    float width() const { return right - left; }
    float height() const { return bottom - top; }
    bool empty() const { return width() <= 0.0f || height() <= 0.0f; }
};

enum class WindowPreviewMode {
    LiveDwmEligible,
    MinimizedStructural,
    InactiveCloakedStructural,
    ElevatedStructural
};


enum class WallpaperKind {
    Inherit = 0,
    Lively = 1,
    Static = 2,
    Slideshow = 3
};

inline const wchar_t* WallpaperKindToString(WallpaperKind k) {
    switch (k) {
        case WallpaperKind::Inherit: return L"inherit";
        case WallpaperKind::Lively: return L"lively";
        case WallpaperKind::Static: return L"static";
        case WallpaperKind::Slideshow: return L"slideshow";
    }
    return L"inherit";
}

inline WallpaperKind ParseWallpaperKind(const std::wstring& s) {
    if (s == L"lively") return WallpaperKind::Lively;
    if (s == L"static") return WallpaperKind::Static;
    if (s == L"slideshow") return WallpaperKind::Slideshow;
    return WallpaperKind::Inherit;
}

enum class RainmeterMode {
    Inherit = 0,
    Layout = 1,
    Clear = 2
};

inline const wchar_t* RainmeterModeToString(RainmeterMode m) {
    switch (m) {
        case RainmeterMode::Inherit: return L"inherit";
        case RainmeterMode::Layout: return L"layout";
        case RainmeterMode::Clear: return L"clear";
    }
    return L"inherit";
}

inline RainmeterMode ParseRainmeterMode(const std::wstring& s) {
    if (s == L"layout") return RainmeterMode::Layout;
    if (s == L"clear") return RainmeterMode::Clear;
    return RainmeterMode::Inherit;
}

enum class ThemeMode {
    Auto = 0,
    Dark = 1,
    Light = 2
};

inline ThemeMode ParseThemeMode(const std::wstring& s) {
    std::wstring low;
    low.reserve(s.size());
    for (wchar_t ch : s) {
        if (!std::iswspace(ch)) {
            low.push_back(static_cast<wchar_t>(std::towlower(ch)));
        }
    }
    if (low == L"dark") return ThemeMode::Dark;
    if (low == L"light") return ThemeMode::Light;
    return ThemeMode::Auto;
}

struct OverlayPreferences {
    ThemeMode themeMode = ThemeMode::Auto;
    int glassOpacityPct = 68;         // 25..95 (%)
    int cardScalePct = 100;           // 75..130 (%)
    int cardSkewPct = 100;            // 0..150 (%)
    int cardSpacingPct = 100;         // 60..115 (%)
    int animationSpeedPct = 100;      // 50..200 (%)
    bool showWindowPreviews = true;
    bool showAppDock = true;
    bool fullscreenSuppression = true;
    bool syncExternalSwitches = true;
    int slideshowIntervalSec = 60;    // 10..3600 (seconds)
    bool slideshowShuffle = false;

    OverlayPreferences Clamped() const {
        OverlayPreferences out = *this;
        out.glassOpacityPct = std::clamp(out.glassOpacityPct, 25, 95);
        out.cardScalePct = std::clamp(out.cardScalePct, 75, 130);
        out.cardSkewPct = std::clamp(out.cardSkewPct, 0, 150);
        out.cardSpacingPct = std::clamp(out.cardSpacingPct, 60, 115);
        out.animationSpeedPct = std::clamp(out.animationSpeedPct, 50, 200);
        out.slideshowIntervalSec = std::clamp(out.slideshowIntervalSec, 10, 3600);
        return out;
    }

    float GlassOpacity01() const {
        return static_cast<float>(std::clamp(glassOpacityPct, 25, 95)) / 100.0f;
    }

    float CardHeightRatio() const {
        return 0.535f * (static_cast<float>(std::clamp(cardScalePct, 75, 130)) / 100.0f);
    }

    float CardSkewRatio() const {
        return 0.267f * (static_cast<float>(std::clamp(cardSkewPct, 0, 150)) / 100.0f);
    }

    float CardOverlapStepRatio() const {
        return 0.78f * (static_cast<float>(std::clamp(cardSpacingPct, 60, 115)) / 100.0f);
    }

    float AnimationSpeedScale() const {
        return static_cast<float>(std::clamp(animationSpeedPct, 50, 200)) / 100.0f;
    }
};

struct DesktopGuid {
    std::uint32_t data1 = 0;
    std::uint16_t data2 = 0;
    std::uint16_t data3 = 0;
    std::uint8_t data4[8]{};

    bool operator==(const DesktopGuid& o) const {
        if (data1 != o.data1 || data2 != o.data2 || data3 != o.data3) return false;
        for (int i = 0; i < 8; ++i) {
            if (data4[i] != o.data4[i]) return false;
        }
        return true;
    }
    bool operator!=(const DesktopGuid& o) const { return !(*this == o); }
    bool isZero() const {
        if (data1 != 0 || data2 != 0 || data3 != 0) return false;
        for (std::uint8_t b : data4) {
            if (b != 0) return false;
        }
        return true;
    }
};

struct DesktopProfile {
    std::wstring desktopKey;          // Canonical {GUID} uppercase string
    int lastKnownIndex = 0;
    std::wstring customName;          // Optional friendly setup name

    WallpaperKind wallpaperKind = WallpaperKind::Inherit;
    std::wstring wallpaperTarget;     // Lively folder/media path or static image path
    std::wstring livelyTitle;         // Display title from LivelyInfo.json
    std::wstring previewImagePath;    // Card preview/backdrop image (Lively thumbnail/preview or static)

    RainmeterMode rainmeterMode = RainmeterMode::Inherit;
    std::wstring rainmeterLayout;     // Saved Rainmeter layout name (or AL_* managed layout)
    std::wstring accentHex;           // "#RRGGBB" or empty for layout default
    std::wstring colorVarFilter;      // Empty = auto-detect color vars; or comma list

    bool HasAnyOverride() const {
        return wallpaperKind != WallpaperKind::Inherit ||
               rainmeterMode != RainmeterMode::Inherit ||
               !accentHex.empty();
    }
};

struct SavedSetupPreset {
    std::wstring presetId;            // Stable key (sanitized slug)
    std::wstring name;                // Display name in Saved Setups list

    WallpaperKind wallpaperKind = WallpaperKind::Inherit;
    std::wstring wallpaperTarget;
    std::wstring livelyTitle;
    std::wstring previewImagePath;

    RainmeterMode rainmeterMode = RainmeterMode::Inherit;
    std::wstring rainmeterLayout;
    std::wstring accentHex;
    std::wstring colorVarFilter;
};

struct LivelyWallpaperItem {
    std::wstring title;
    std::wstring targetPath;       // Folder containing LivelyInfo.json or media file
    std::wstring thumbnailPath;    // Thumbnail or Preview image path
    std::wstring type;             // video, web, gif, app, etc.
};

struct RainmeterLayoutInfo {
    std::wstring name;
    std::wstring iniPath;
    int activeSkinCount = 0;
    bool isManagedSnapshot = false;
};

struct SetupEnvironmentInfo {
    std::wstring livelyExePath;
    std::wstring livelyCuPath;
    bool livelyRunning = false;
    bool livelyHasRealCli = false;      // True only if genuine livelycu.exe / Lively.Commandline.exe exists
    bool livelyStorePackaged = false;   // True if Store/AppX Lively (12030rocksdanister.LivelyWallpaper)
    std::wstring livelyLibraryDir;
    std::wstring livelyLayoutJsonPath;

    std::wstring rainmeterExePath;
    bool rainmeterRunning = false;
    std::wstring rainmeterAppDataDir;
    std::wstring rainmeterIniPath;
    std::wstring rainmeterLayoutsDir;
    std::wstring rainmeterSkinsDir;

    std::wstring profilesIniPath;
};

struct AppWindowInfo {
    std::uintptr_t hwndValue = 0;
    std::wstring title;
    std::wstring className;
    std::wstring processName;
    std::uint32_t pid = 0;
    DesktopGuid desktopId{};
    PixelRect windowRect{};
    bool isMinimized = false;
    bool isOnCurrentDesktop = false;
    bool isCloakedByShell = false;
    bool isCloakedByOther = false;
    bool isElevated = false;
    WindowPreviewMode previewMode = WindowPreviewMode::InactiveCloakedStructural;
};

struct DesktopSnapshot {
    DesktopGuid id{};
    int index = 0;
    std::wstring rawName;
    std::wstring displayName;
    std::wstring wallpaperPath;         // Windows desktop wallpaper path (with global fallback for UI preview)
    std::wstring rawPerDesktopWallpaperPath;  // Actual per-desktop wallpaper path from IVirtualDesktop (empty if inheriting global)
    std::wstring cardPreviewPath;       // Lively thumbnail/preview if configured, else wallpaperPath
    std::wstring setupSummary;          // Compact summary badge (e.g. "Lively: Fluid · #38BDF8")
    std::wstring accentHex;             // Active Rainmeter/desktop accent color (#RRGGBB) if set
    bool hasCustomSetup = false;
    bool hasLivelySetup = false;
    bool hasRainmeterSetup = false;
    bool hasSlideshowSetup = false;
    bool isCurrent = false;
    std::vector<AppWindowInfo> windows;
};

struct RuntimeMetrics {
    std::wstring osBuildString;
    std::uint64_t discoveryMs = 0;
    double lastOpenLatencyMs = 0.0;
    double lastRenderFrameMs = 0.0;
    double workingSetMb = 0.0;
    std::uint64_t openCount = 0;
    std::uint64_t dismissCount = 0;
    std::uint64_t failedApiCalls = 0;
    std::uint64_t setupSwitches = 0;
    bool hotkeyRegistered = false;
    bool comReady = false;
    bool livelyDetected = false;
    bool rainmeterDetected = false;
    std::wstring lastError;
};

inline std::wstring ResolveDesktopDisplayName(const std::wstring& rawName, int oneBasedIndex) {
    if (!rawName.empty()) {
        return rawName;
    }
    return L"Desktop " + std::to_wstring(oneBasedIndex);
}

inline WindowPreviewMode ClassifyWindowPreviewMode(
    bool isOnCurrentDesktop,
    bool isCloakedByShell,
    bool isMinimized,
    bool isElevated) {
    if (isElevated) {
        return WindowPreviewMode::ElevatedStructural;
    }
    if (!isOnCurrentDesktop || isCloakedByShell) {
        return WindowPreviewMode::InactiveCloakedStructural;
    }
    if (isMinimized) {
        return WindowPreviewMode::MinimizedStructural;
    }
    return WindowPreviewMode::LiveDwmEligible;
}

inline bool IsWindowCoveringMonitor(const PixelRect& winRect, const PixelRect& monitorRect, int tolerancePx = 2) {
    if (winRect.empty() || monitorRect.empty()) {
        return false;
    }
    return winRect.left <= monitorRect.left + tolerancePx &&
           winRect.top <= monitorRect.top + tolerancePx &&
           winRect.right >= monitorRect.right - tolerancePx &&
           winRect.bottom >= monitorRect.bottom - tolerancePx;
}

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/core/al_hotkey.hpp
// ---------------------------------------------------------------------------
namespace al {

struct ParsedHotkey {
    bool valid = false;
    std::uint32_t modifiers = 0;  // MOD_ALT=0x1, MOD_CONTROL=0x2, MOD_SHIFT=0x4, MOD_WIN=0x8
    std::uint32_t vk = 0;
    std::wstring canonical;
};

namespace detail {

inline std::wstring TrimUpper(const std::wstring& s) {
    size_t a = 0;
    while (a < s.size() && std::iswspace(s[a])) ++a;
    size_t b = s.size();
    while (b > a && std::iswspace(s[b - 1])) --b;
    std::wstring out;
    out.reserve(b - a);
    for (size_t i = a; i < b; ++i) {
        out.push_back(static_cast<wchar_t>(std::towupper(s[i])));
    }
    return out;
}

inline std::uint32_t ParseKeyToken(const std::wstring& tok, std::wstring* canonicalOut = nullptr) {
    auto ret = [&](std::uint32_t vk, const wchar_t* canon = nullptr) -> std::uint32_t {
        if (canonicalOut) {
            *canonicalOut = canon ? std::wstring(canon) : tok;
        }
        return vk;
    };

    if (tok == L"SPACE") return ret(0x20);
    if (tok == L"TAB") return ret(0x09);
    if (tok == L"ENTER" || tok == L"RETURN") return ret(0x0D, L"ENTER");
    if (tok == L"ESC" || tok == L"ESCAPE") return ret(0x1B, L"ESC");
    if (tok == L"BACK" || tok == L"BACKSPACE") return ret(0x08, L"BACKSPACE");
    if (tok == L"LEFT") return ret(0x25);
    if (tok == L"UP") return ret(0x26);
    if (tok == L"RIGHT") return ret(0x27);
    if (tok == L"DOWN") return ret(0x28);
    if (tok == L"PAGEUP" || tok == L"PGUP" || tok == L"PRIOR") return ret(0x21, L"PGUP");
    if (tok == L"PAGEDOWN" || tok == L"PGDN" || tok == L"NEXT") return ret(0x22, L"PGDN");
    if (tok == L"END") return ret(0x23);
    if (tok == L"HOME") return ret(0x24);
    if (tok == L"INSERT" || tok == L"INS") return ret(0x2D, L"INS");
    if (tok == L"DELETE" || tok == L"DEL") return ret(0x2E, L"DEL");
    if (tok == L"PRINTSCREEN" || tok == L"PRTSC" || tok == L"SNAPSHOT") return ret(0x2C, L"PRTSC");
    if (tok == L"PAUSE") return ret(0x13);
    if (tok == L"CAPSLOCK" || tok == L"CAPITAL") return ret(0x14, L"CAPSLOCK");
    if (tok == L"NUMLOCK") return ret(0x90);
    if (tok == L"SCROLLLOCK" || tok == L"SCROLL") return ret(0x91, L"SCROLLLOCK");

    // Numpad keys
    if (tok.rfind(L"NUMPAD", 0) == 0 && tok.size() == 7 && tok[6] >= L'0' && tok[6] <= L'9') {
        std::wstring canon = L"NUM";
        canon.push_back(tok[6]);
        if (canonicalOut) *canonicalOut = canon;
        return static_cast<std::uint32_t>(0x60 + (tok[6] - L'0'));
    }
    if (tok.rfind(L"NUM", 0) == 0 && tok.size() == 4 && tok[3] >= L'0' && tok[3] <= L'9') {
        return ret(static_cast<std::uint32_t>(0x60 + (tok[3] - L'0')));
    }
    if (tok == L"MULTIPLY" || tok == L"NUMPAD*") return ret(0x6A, L"NUM*");
    if (tok == L"ADD" || tok == L"NUMPADADD") return ret(0x6B, L"NUM+");
    if (tok == L"SEPARATOR") return ret(0x6C);
    if (tok == L"SUBTRACT" || tok == L"NUMPAD-") return ret(0x6D, L"NUM-");
    if (tok == L"DECIMAL" || tok == L"NUMPAD.") return ret(0x6E, L"NUM.");
    if (tok == L"DIVIDE" || tok == L"NUMPAD/") return ret(0x6F, L"NUM/");

    // OEM / punctuation keys
    if (tok == L"SEMICOLON" || tok == L";" || tok == L"OEM_1" || tok == L"OEM1") return ret(0xBA, L";");
    if (tok == L"EQUALS" || tok == L"EQUAL" || tok == L"PLUS" || tok == L"=" || tok == L"OEM_PLUS" || tok == L"OEMPLUS") return ret(0xBB, L"=");
    if (tok == L"COMMA" || tok == L"," || tok == L"OEM_COMMA" || tok == L"OEMCOMMA") return ret(0xBC, L",");
    if (tok == L"MINUS" || tok == L"DASH" || tok == L"-" || tok == L"OEM_MINUS" || tok == L"OEMMINUS") return ret(0xBD, L"-");
    if (tok == L"PERIOD" || tok == L"DOT" || tok == L"." || tok == L"OEM_PERIOD" || tok == L"OEMPERIOD") return ret(0xBE, L".");
    if (tok == L"SLASH" || tok == L"/" || tok == L"OEM_2" || tok == L"OEM2") return ret(0xBF, L"/");
    if (tok == L"TILDE" || tok == L"GRAVE" || tok == L"BACKQUOTE" || tok == L"`" || tok == L"~" || tok == L"OEM_3" || tok == L"OEM3") return ret(0xC0, L"`");
    if (tok == L"LBRACKET" || tok == L"[" || tok == L"OEM_4" || tok == L"OEM4") return ret(0xDB, L"[");
    if (tok == L"BACKSLASH" || tok == L"\\" || tok == L"OEM_5" || tok == L"OEM5") return ret(0xDC, L"\\");
    if (tok == L"RBRACKET" || tok == L"]" || tok == L"OEM_6" || tok == L"OEM6") return ret(0xDD, L"]");
    if (tok == L"QUOTE" || tok == L"APOSTROPHE" || tok == L"'" || tok == L"OEM_7" || tok == L"OEM7") return ret(0xDE, L"'");
    if (tok == L"OEM_8" || tok == L"OEM8") return ret(0xDF, L"OEM8");
    if (tok == L"OEM_102" || tok == L"OEM102") return ret(0xE2, L"OEM102");

    if (tok.size() == 1) {
        wchar_t c = tok[0];
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) {
            return ret(static_cast<std::uint32_t>(c));
        }
    }
    if (tok.size() >= 2 && tok.size() <= 3 && tok[0] == L'F') {
        int fnum = 0;
        bool digits = true;
        for (size_t i = 1; i < tok.size(); ++i) {
            if (tok[i] < L'0' || tok[i] > L'9') {
                digits = false;
                break;
            }
            fnum = fnum * 10 + (tok[i] - L'0');
        }
        if (digits && fnum >= 1 && fnum <= 24) {
            return ret(static_cast<std::uint32_t>(0x70 + (fnum - 1)));
        }
    }
    return 0;
}

}  // namespace detail

inline ParsedHotkey ParseHotkeyString(const std::wstring& spec) {
    ParsedHotkey res;
    std::vector<std::wstring> parts;
    size_t start = 0;
    while (start <= spec.size()) {
        size_t pos = spec.find(L'+', start);
        if (pos == std::wstring::npos) pos = spec.size();
        std::wstring tok = detail::TrimUpper(spec.substr(start, pos - start));
        if (!tok.empty()) parts.push_back(tok);
        if (pos == spec.size()) break;
        start = pos + 1;
    }
    if (parts.size() < 2) {
        return res;
    }
    std::uint32_t mods = 0;
    for (size_t i = 0; i + 1 < parts.size(); ++i) {
        const auto& m = parts[i];
        if (m == L"ALT") mods |= 0x0001u;
        else if (m == L"CTRL" || m == L"CONTROL") mods |= 0x0002u;
        else if (m == L"SHIFT") mods |= 0x0004u;
        else if (m == L"WIN" || m == L"SUPER") mods |= 0x0008u;
        else return res;
    }
    std::wstring canonKey;
    std::uint32_t vk = detail::ParseKeyToken(parts.back(), &canonKey);
    // Require Alt, Ctrl, or Win (reject Shift-only bindings such as Shift+A).
    if ((mods & 0x000Bu) == 0 || vk == 0) {
        return res;
    }
    res.valid = true;
    res.modifiers = mods;
    res.vk = vk;
    if (mods & 0x0002u) res.canonical += L"Ctrl+";
    if (mods & 0x0001u) res.canonical += L"Alt+";
    if (mods & 0x0004u) res.canonical += L"Shift+";
    if (mods & 0x0008u) res.canonical += L"Win+";
    res.canonical += canonKey;
    return res;
}

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/core/al_profile.hpp
// ---------------------------------------------------------------------------
namespace al {

inline std::wstring DesktopGuidToKey(const DesktopGuid& g) {
    wchar_t buf[64]{};
    std::swprintf(
        buf, 64,
        L"{%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}",
        static_cast<unsigned int>(g.data1),
        static_cast<unsigned int>(g.data2),
        static_cast<unsigned int>(g.data3),
        static_cast<unsigned int>(g.data4[0]),
        static_cast<unsigned int>(g.data4[1]),
        static_cast<unsigned int>(g.data4[2]),
        static_cast<unsigned int>(g.data4[3]),
        static_cast<unsigned int>(g.data4[4]),
        static_cast<unsigned int>(g.data4[5]),
        static_cast<unsigned int>(g.data4[6]),
        static_cast<unsigned int>(g.data4[7]));
    return buf;
}

inline bool TryParseDesktopKey(const std::wstring& key, DesktopGuid& outId) {
    outId = {};
    if (key.empty()) return false;
    unsigned int d1 = 0, d2 = 0, d3 = 0;
    unsigned int b[8]{};
    const int n = std::swscanf(
        key.c_str(),
        L"{%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}",
        &d1, &d2, &d3,
        &b[0], &b[1], &b[2], &b[3], &b[4], &b[5], &b[6], &b[7]);
    if (n != 11) return false;
    outId.data1 = static_cast<std::uint32_t>(d1);
    outId.data2 = static_cast<std::uint16_t>(d2);
    outId.data3 = static_cast<std::uint16_t>(d3);
    for (int i = 0; i < 8; ++i) {
        outId.data4[i] = static_cast<std::uint8_t>(b[i]);
    }
    return !outId.isZero();
}

inline std::wstring TrimW(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == L' ' || s[start] == L'\t' || s[start] == L'\r' || s[start] == L'\n')) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && (s[end - 1] == L' ' || s[end - 1] == L'\t' || s[end - 1] == L'\r' || s[end - 1] == L'\n')) {
        --end;
    }
    return s.substr(start, end - start);
}

inline std::wstring ToLowerW(std::wstring s) {
    for (wchar_t& ch : s) {
        ch = static_cast<wchar_t>(std::towlower(ch));
    }
    return s;
}

inline std::wstring NormalizePathForCompareW(std::wstring p) {
    p = TrimW(p);
    for (wchar_t& ch : p) {
        if (ch == L'/') ch = L'\\';
        else ch = static_cast<wchar_t>(std::towlower(ch));
    }
    while (p.size() > 3 && p.back() == L'\\') {
        p.pop_back();
    }
    if (p.size() > 1 && p[1] != L':' && p.back() == L'\\') {
        p.pop_back();
    }
    return p;
}

inline bool IsLikelyImageFilePathW(const std::wstring& path) {
    std::wstring low = ToLowerW(TrimW(path));
    return low.ends_with(L".jpg") || low.ends_with(L".jpeg") ||
           low.ends_with(L".png") || low.ends_with(L".bmp") ||
           low.ends_with(L".webp") || low.ends_with(L".tif") ||
           low.ends_with(L".tiff");
}

inline bool IsBackgroundWallpaperOrWidgetWindow(
    const std::wstring& className,
    const std::wstring& processName,
    const std::wstring& title) {
    const std::wstring lowCls = ToLowerW(TrimW(className));
    const std::wstring lowProc = ToLowerW(TrimW(processName));
    const std::wstring lowTitle = ToLowerW(TrimW(title));

    if (lowProc == L"rainmeter.exe" ||
        lowProc == L"lively.exe" ||
        lowProc == L"livelywpf.exe" ||
        lowProc == L"lively.ui.winui.exe" ||
        lowProc.rfind(L"lively.player", 0) == 0 ||
        lowProc.rfind(L"lively.", 0) == 0) {
        return true;
    }
    if (lowCls == L"rainmetermeterwindow" ||
        lowCls == L"dummyrainwclass" ||
        lowCls.rfind(L"lively.", 0) == 0) {
        return true;
    }
    if (lowTitle == L"form1" &&
        (lowCls.rfind(L"windowsforms10.", 0) == 0 || lowProc.find(L"lively") != std::wstring::npos)) {
        return true;
    }
    return false;
}

inline std::wstring SanitizeLayoutFolderName(const std::wstring& name, int fallbackIndex = 1) {
    std::wstring clean;
    for (wchar_t ch : name) {
        if ((ch >= L'a' && ch <= L'z') || (ch >= L'A' && ch <= L'Z') ||
            (ch >= L'0' && ch <= L'9') || ch == L'-' || ch == L'_') {
            clean.push_back(ch);
        } else if (ch == L' ') {
            if (clean.empty() || clean.back() != L'_') {
                clean.push_back(L'_');
            }
        }
    }
    while (!clean.empty() && clean.back() == L'_') {
        clean.pop_back();
    }
    if (clean.empty()) {
        clean = L"Desktop_" + std::to_wstring(std::max(1, fallbackIndex));
    }
    if (clean.rfind(L"SD_", 0) != 0) {
        clean = L"SD_" + clean;
    }
    if (clean.size() > 48) {
        clean.resize(48);
    }
    return clean;
}

inline bool IsInternalManagedRainmeterLayoutName(const std::wstring& layoutName) {
    const std::wstring low = ToLowerW(TrimW(layoutName));
    return low == L"sd_blank" || low == L"sd_baseline" ||
           low == L"al_blank" || low == L"al_baseline";
}

inline std::vector<RainmeterLayoutInfo> FilterUserRainmeterLayouts(std::vector<RainmeterLayoutInfo> layouts) {
    layouts.erase(
        std::remove_if(layouts.begin(), layouts.end(), [](const RainmeterLayoutInfo& info) {
            return IsInternalManagedRainmeterLayoutName(info.name);
        }),
        layouts.end());
    return layouts;
}

// --- Accent Color Helpers ---

inline bool ParseHexColorRgb(const std::wstring& raw, int& outR, int& outG, int& outB) {
    std::wstring s = TrimW(raw);
    if (s.empty()) return false;
    if (s[0] == L'#') s.erase(0, 1);

    // Also accept "R,G,B" or "R,G,B,A"
    if (s.find(L',') != std::wstring::npos) {
        int r = -1, g = -1, b = -1;
        if (std::swscanf(s.c_str(), L"%d , %d , %d", &r, &g, &b) == 3 &&
            r >= 0 && r <= 255 && g >= 0 && g <= 255 && b >= 0 && b <= 255) {
            outR = r;
            outG = g;
            outB = b;
            return true;
        }
        return false;
    }

    if (s.size() != 6 && s.size() != 8) return false;
    unsigned int val = 0;
    for (size_t i = 0; i < 6; ++i) {
        wchar_t c = s[i];
        unsigned int nib = 0;
        if (c >= L'0' && c <= L'9') nib = static_cast<unsigned int>(c - L'0');
        else if (c >= L'a' && c <= L'f') nib = static_cast<unsigned int>(10 + (c - L'a'));
        else if (c >= L'A' && c <= L'F') nib = static_cast<unsigned int>(10 + (c - L'A'));
        else return false;
        val = (val << 4) | nib;
    }
    outR = static_cast<int>((val >> 16) & 0xFFu);
    outG = static_cast<int>((val >> 8) & 0xFFu);
    outB = static_cast<int>(val & 0xFFu);
    return true;
}

inline std::wstring NormalizeHexColor(const std::wstring& raw) {
    int r = 0, g = 0, b = 0;
    if (!ParseHexColorRgb(raw, r, g, b)) {
        return L"";
    }
    wchar_t buf[16]{};
    std::swprintf(buf, 16, L"#%02X%02X%02X", r, g, b);
    return buf;
}

inline std::uint32_t HexToRgbU32(const std::wstring& raw, std::uint32_t fallback = 0x38BDF8u) {
    int r = 0, g = 0, b = 0;
    if (!ParseHexColorRgb(raw, r, g, b)) {
        return fallback;
    }
    return (static_cast<std::uint32_t>(r) << 16) |
           (static_cast<std::uint32_t>(g) << 8) |
           static_cast<std::uint32_t>(b);
}

// Unwraps matching single or double outer quotes if present.
inline std::wstring UnwrapIniQuotes(const std::wstring& val, wchar_t* outQuote = nullptr) {
    if (outQuote) *outQuote = L'\0';
    std::wstring s = TrimW(val);
    if (s.size() >= 2 &&
        ((s.front() == L'"' && s.back() == L'"') ||
         (s.front() == L'\'' && s.back() == L'\''))) {
        if (outQuote) *outQuote = s.front();
        return TrimW(s.substr(1, s.size() - 2));
    }
    return s;
}

// Extracts `[SectionName]` from a trimmed INI line even when followed by `; inline comment`.
inline bool ExtractIniSectionHeader(const std::wstring& trimmedLine, std::wstring& outSection) {
    if (trimmedLine.size() < 3 || trimmedLine.front() != L'[') return false;
    size_t closePos = trimmedLine.find(L']');
    if (closePos == std::wstring::npos || closePos < 2) return false;
    std::wstring after = TrimW(trimmedLine.substr(closePos + 1));
    if (!after.empty() && after[0] != L';' && after[0] != L'#') return false;
    outSection = TrimW(trimmedLine.substr(1, closePos - 1));
    return !outSection.empty();
}

// Formats target #RRGGBB to match an existing Rainmeter color value style:
// - "255,255,255" -> "R,G,B"
// - "255, 255, 255, 180" -> "R,G,B,180" (preserves existing alpha channel!)
// - "#FFFFFF" / "FFFFFF" -> "#RRGGBB" or "RRGGBB"
// - "#FFFFFFCC" -> "#RRGGBBCC"
// Preserves surrounding quotes (`"..."` / `'...'`) if present on existingValue.
inline std::wstring FormatRainmeterColorLike(const std::wstring& accentHex, const std::wstring& existingValue) {
    int nr = 0, ng = 0, nb = 0;
    if (!ParseHexColorRgb(accentHex, nr, ng, nb)) {
        return existingValue;
    }
    wchar_t quoteCh = L'\0';
    std::wstring ex = UnwrapIniQuotes(existingValue, &quoteCh);
    std::wstring formatted;
    if (ex.find(L',') != std::wstring::npos) {
        int r = 0, g = 0, b = 0, a = -1;
        int n = std::swscanf(ex.c_str(), L"%d , %d , %d , %d", &r, &g, &b, &a);
        wchar_t buf[48]{};
        if (n >= 4 && a >= 0 && a <= 255) {
            std::swprintf(buf, 48, L"%d,%d,%d,%d", nr, ng, nb, a);
        } else {
            std::swprintf(buf, 48, L"%d,%d,%d", nr, ng, nb);
        }
        formatted = buf;
    } else if (!ex.empty() && ex[0] == L'#') {
        if (ex.size() == 9) {
            wchar_t buf[16]{};
            std::swprintf(buf, 16, L"#%02X%02X%02X%ls", nr, ng, nb, ex.substr(7, 2).c_str());
            formatted = buf;
        } else {
            wchar_t buf[16]{};
            std::swprintf(buf, 16, L"#%02X%02X%02X", nr, ng, nb);
            formatted = buf;
        }
    } else if (ex.size() == 6 || ex.size() == 8) {
        wchar_t buf[16]{};
        if (ex.size() == 8) {
            std::swprintf(buf, 16, L"%02X%02X%02X%ls", nr, ng, nb, ex.substr(6, 2).c_str());
        } else {
            std::swprintf(buf, 16, L"%02X%02X%02X", nr, ng, nb);
        }
        formatted = buf;
    } else {
        wchar_t buf[32]{};
        std::swprintf(buf, 32, L"%d,%d,%d", nr, ng, nb);
        formatted = buf;
    }
    if (quoteCh != L'\0') {
        return std::wstring(1, quoteCh) + formatted + std::wstring(1, quoteCh);
    }
    return formatted;
}

// Formats ColorMatrix5 (`r;g;b;0;1`) using invariant ASCII `.` decimals regardless of user Windows locale.
inline std::wstring FormatRainmeterColorMatrix5(const std::wstring& accentHex) {
    int r = 0, g = 0, b = 0;
    if (!ParseHexColorRgb(accentHex, r, g, b)) {
        return L"0;0;0;0;1";
    }
    auto fmtComp = [](int ch) -> std::wstring {
        const unsigned int v = (static_cast<unsigned int>(std::clamp(ch, 0, 255)) * 10000u + 127u) / 255u;
        if (v >= 10000u) return L"1";
        if (v == 0u) return L"0";
        wchar_t buf[16]{};
        std::swprintf(buf, 16, L"0.%04u", v);
        return buf;
    };
    return fmtComp(r) + L";" + fmtComp(g) + L";" + fmtComp(b) + L";0;1";
}

inline bool LooksLikeRainmeterColorValue(const std::wstring& val) {
    std::wstring s = UnwrapIniQuotes(val);
    if (s.empty()) return false;
    if (s.find(L',') != std::wstring::npos) {
        int r = -1, g = -1, b = -1, a = 255;
        int count = std::swscanf(s.c_str(), L"%d , %d , %d , %d", &r, &g, &b, &a);
        if (count >= 3 && r >= 0 && r <= 255 && g >= 0 && g <= 255 && b >= 0 && b <= 255) {
            if (count == 3 || (a >= 0 && a <= 255)) {
                for (wchar_t c : s) {
                    if (!(c >= L'0' && c <= L'9') && c != L',' && c != L' ') {
                        return false;
                    }
                }
                return true;
            }
        }
        return false;
    }
    std::wstring hex = (s[0] == L'#') ? s.substr(1) : s;
    if (hex.size() != 6 && hex.size() != 8) return false;
    for (wchar_t c : hex) {
        if (!std::iswxdigit(c)) return false;
    }
    return true;
}

struct RainmeterColorVarEntry {
    std::wstring section = L"Variables";
    std::wstring key;
    std::wstring value;
};

struct RainmeterImageMeterRef {
    std::wstring section;
    std::wstring imagePathRaw;
    std::wstring imageNameRaw;
    std::wstring meterStyle;
    bool hasColorMatrix = false;
    bool hasCustomColorMatrix = false;
};

inline bool IsSkippedBackgroundOrShadowKey(const std::wstring& lowerKey) {
    return lowerKey.find(L"shadow") != std::wstring::npos ||
           lowerKey.find(L"background") != std::wstring::npos ||
           lowerKey.rfind(L"bg", 0) == 0 ||
           lowerKey.find(L"_bg") != std::wstring::npos ||
           lowerKey.find(L"backcolor") != std::wstring::npos ||
           lowerKey.find(L"padding") != std::wstring::npos ||
           lowerKey.find(L"margin") != std::wstring::npos ||
           lowerKey.find(L"offset") != std::wstring::npos ||
           lowerKey.find(L"position") != std::wstring::npos;
}

inline int ExtractRainmeterAlphaOrDefault(const std::wstring& val) {
    std::wstring s = UnwrapIniQuotes(val);
    if (s.empty()) return 255;
    if (s.find(L',') != std::wstring::npos) {
        int r = 0, g = 0, b = 0, a = 255;
        int cnt = std::swscanf(s.c_str(), L"%d , %d , %d , %d", &r, &g, &b, &a);
        return (cnt >= 4) ? a : 255;
    }
    std::wstring hex = (s[0] == L'#') ? s.substr(1) : s;
    if (hex.size() == 8) {
        unsigned int a = 255;
        if (std::swscanf(hex.substr(6, 2).c_str(), L"%x", &a) == 1) {
            return static_cast<int>(a);
        }
    }
    return 255;
}

inline size_t FindUnquotedSemicolon(const std::wstring& val, size_t start = 0) {
    wchar_t inQuote = L'\0';
    for (size_t i = start; i < val.size(); ++i) {
        wchar_t ch = val[i];
        if (ch == L'"' || ch == L'\'') {
            if (inQuote == L'\0') inQuote = ch;
            else if (inQuote == ch) inQuote = L'\0';
        } else if (ch == L';' && inQuote == L'\0') {
            return i;
        }
    }
    return std::wstring::npos;
}

inline std::wstring StripIniInlineComment(const std::wstring& val) {
    // Rainmeter gradients/shapes use `;` as gradient color-stop delimiter (`R,G,B ; 0.0`).
    // Never truncate on `;` when the value contains `|` or `[!SetOption`.
    std::wstring low = ToLowerW(val);
    if (val.find(L'|') != std::wstring::npos || low.find(L"[!setoption") != std::wstring::npos) {
        return TrimW(val);
    }
    size_t semi = FindUnquotedSemicolon(val);
    if (semi != std::wstring::npos) {
        return TrimW(val.substr(0, semi));
    }
    return TrimW(val);
}

inline bool IsForegroundColorOptionKey(const std::wstring& lowKey) {
    return lowKey == L"fontcolor" || lowKey == L"imagetint" || lowKey == L"linecolor" ||
           lowKey == L"linecolor2" || lowKey == L"barcolor" || lowKey == L"barcolor2" ||
           lowKey == L"foregroundcolor" || lowKey == L"metercolor" || lowKey == L"fonteffectcolor" ||
           lowKey == L"primarycolor" || lowKey == L"secondarycolor" || lowKey == L"bothcolor" ||
           lowKey == L"tint" || lowKey == L"fillcolor" || lowKey == L"strokecolor" ||
           lowKey == L"bordercolor" || lowKey == L"activecolor" || lowKey == L"accentcolor" ||
           lowKey == L"highlightcolor" || lowKey == L"hovercolor" || lowKey == L"pressedcolor" ||
           lowKey == L"focuscolor" || lowKey == L"solidcolor2";
}

inline std::wstring ReplaceColorsInShapeValue(const std::wstring& shapeRaw, const std::wstring& accentHex, bool& outChanged) {
    outChanged = false;
    if (accentHex.empty()) {
        return shapeRaw;
    }
    std::wstring result;
    result.reserve(shapeRaw.size() + 16);
    size_t pos = 0;
    bool first = true;
    while (pos <= shapeRaw.size()) {
        size_t bar = shapeRaw.find(L'|', pos);
        std::wstring seg = (bar == std::wstring::npos) ? shapeRaw.substr(pos) : shapeRaw.substr(pos, bar - pos);
        std::wstring leadWs;
        size_t s0 = 0;
        while (s0 < seg.size() && (seg[s0] == L' ' || seg[s0] == L'\t')) {
            leadWs.push_back(seg[s0++]);
        }
        std::wstring trailWs;
        size_t s1 = seg.size();
        while (s1 > s0 && (seg[s1 - 1] == L' ' || seg[s1 - 1] == L'\t')) {
            trailWs.insert(trailWs.begin(), seg[--s1]);
        }
        std::wstring core = seg.substr(s0, s1 - s0);
        std::wstring lowCore = ToLowerW(core);

        auto tryPatchVerbColor = [&](const wchar_t* verbLower, size_t verbLen) -> bool {
            if (lowCore.rfind(verbLower, 0) != 0) return false;
            size_t p = verbLen;
            if (p >= core.size() || (core[p] != L' ' && core[p] != L'\t')) return false;
            while (p < core.size() && (core[p] == L' ' || core[p] == L'\t')) ++p;
            if (lowCore.compare(p, 5, L"color") != 0) return false;
            p += 5;
            if (p >= core.size() || (core[p] != L' ' && core[p] != L'\t')) return false;
            while (p < core.size() && (core[p] == L' ' || core[p] == L'\t')) ++p;

            std::wstring after = TrimW(core.substr(p));
            if (LooksLikeRainmeterColorValue(after) && ExtractRainmeterAlphaOrDefault(after) > 5) {
                std::wstring formatted = FormatRainmeterColorLike(accentHex, after);
                if (formatted != after) {
                    core = core.substr(0, p) + formatted;
                    outChanged = true;
                }
                return true;
            }
            return false;
        };
        if (!tryPatchVerbColor(L"fill", 4)) {
            tryPatchVerbColor(L"stroke", 6);
        }

        if (!first) result += L"|";
        first = false;
        result += leadWs + core + trailWs;
        if (bar == std::wstring::npos) break;
        pos = bar + 1;
    }
    return result;
}

inline std::wstring ReplaceColorsInGradientOrInline(const std::wstring& rawVal, const std::wstring& accentHex, bool& outChanged) {
    outChanged = false;
    if (accentHex.empty() || rawVal.find(L'|') == std::wstring::npos) {
        return rawVal;
    }
    // Handles:
    // - InlineSetting=Color | R,G,B,A
    // - InlineSetting=GradientColor | Angle | C1 ; p1 | C2 ; p2
    // - GradientDef=Angle | C1 ; p1 | C2 ; p2
    std::wstring lowFull = ToLowerW(TrimW(rawVal));
    const bool isInlineColor = (lowFull.rfind(L"color", 0) == 0);
    const bool isInlineGrad = (lowFull.rfind(L"gradientcolor", 0) == 0);

    std::wstring result;
    result.reserve(rawVal.size() + 16);
    size_t pos = 0;
    size_t segIdx = 0;
    bool anyLiteral = false;
    while (pos <= rawVal.size()) {
        size_t bar = rawVal.find(L'|', pos);
        std::wstring seg = (bar == std::wstring::npos) ? rawVal.substr(pos) : rawVal.substr(pos, bar - pos);
        std::wstring leadWs;
        size_t s0 = 0;
        while (s0 < seg.size() && (seg[s0] == L' ' || seg[s0] == L'\t')) {
            leadWs.push_back(seg[s0++]);
        }
        std::wstring trailWs;
        size_t s1 = seg.size();
        while (s1 > s0 && (seg[s1 - 1] == L' ' || seg[s1 - 1] == L'\t')) {
            trailWs.insert(trailWs.begin(), seg[--s1]);
        }
        std::wstring core = seg.substr(s0, s1 - s0);

        bool shouldCheckStop = false;
        if (isInlineColor && segIdx == 1) shouldCheckStop = true;
        else if (isInlineGrad && segIdx >= 2) shouldCheckStop = true;
        else if (!isInlineColor && !isInlineGrad && segIdx >= 1) shouldCheckStop = true;

        if (shouldCheckStop && !core.empty()) {
            size_t semi = FindUnquotedSemicolon(core);
            std::wstring colorPart = TrimW(semi == std::wstring::npos ? core : core.substr(0, semi));
            std::wstring suffixPart = (semi == std::wstring::npos) ? L"" : (L" " + TrimW(core.substr(semi)));
            if (LooksLikeRainmeterColorValue(colorPart)) {
                anyLiteral = true;
                if (ExtractRainmeterAlphaOrDefault(colorPart) > 5) {
                    std::wstring rep = FormatRainmeterColorLike(accentHex, colorPart);
                    if (rep != colorPart) {
                        core = rep + suffixPart;
                        outChanged = true;
                    }
                }
            }
        }

        if (segIdx > 0) result += L"|";
        result += leadWs + core + trailWs;
        ++segIdx;
        if (bar == std::wstring::npos) break;
        pos = bar + 1;
    }
    return anyLiteral ? result : rawVal;
}

inline std::wstring ReplaceColorsInActionBangs(const std::wstring& actionRaw, const std::wstring& accentHex, bool& outChanged, bool* outHasAnyLiteral = nullptr) {
    outChanged = false;
    if (outHasAnyLiteral) *outHasAnyLiteral = false;
    std::wstring low = ToLowerW(actionRaw);
    if (low.find(L"[!setoption") == std::wstring::npos) {
        return actionRaw;
    }

    std::wstring result;
    result.reserve(actionRaw.size() + 16);
    size_t pos = 0;
    while (pos < actionRaw.size()) {
        size_t bangPos = low.find(L"[!setoption", pos);
        if (bangPos == std::wstring::npos) {
            result += actionRaw.substr(pos);
            break;
        }
        result += actionRaw.substr(pos, bangPos - pos);
        size_t closePos = std::wstring::npos;
        wchar_t inQuote = L'\0';
        for (size_t i = bangPos + 11; i < actionRaw.size(); ++i) {
            wchar_t ch = actionRaw[i];
            if (ch == L'"' || ch == L'\'') {
                if (inQuote == L'\0') inQuote = ch;
                else if (inQuote == ch) inQuote = L'\0';
            } else if (ch == L']' && inQuote == L'\0') {
                closePos = i;
                break;
            }
        }
        if (closePos == std::wstring::npos) {
            result += actionRaw.substr(bangPos);
            break;
        }

        // Tokenize arguments inside `[!SetOption <meter> <opt> <val> [cfg]]` keeping exact spans
        struct Span { size_t start; size_t end; };
        std::vector<Span> toks;
        size_t ti = bangPos + 1;  // skip '['
        while (ti < closePos) {
            while (ti < closePos && (actionRaw[ti] == L' ' || actionRaw[ti] == L'\t')) ++ti;
            if (ti >= closePos) break;
            size_t ts = ti;
            if (actionRaw[ti] == L'"' || actionRaw[ti] == L'\'') {
                wchar_t q = actionRaw[ti++];
                while (ti < closePos && actionRaw[ti] != q) ++ti;
                if (ti < closePos && actionRaw[ti] == q) ++ti;
            } else {
                while (ti < closePos && actionRaw[ti] != L' ' && actionRaw[ti] != L'\t') ++ti;
            }
            toks.push_back(Span{ts, ti});
        }

        std::wstring chunk = actionRaw.substr(bangPos, closePos - bangPos + 1);
        // toks[0]=!SetOption, toks[1]=Meter, toks[2]=Option, toks[3]=Value
        if (toks.size() >= 4) {
            std::wstring optKey = ToLowerW(UnwrapIniQuotes(actionRaw.substr(toks[2].start, toks[2].end - toks[2].start)));
            std::wstring optValRaw = actionRaw.substr(toks[3].start, toks[3].end - toks[3].start);
            if (IsForegroundColorOptionKey(optKey) &&
                LooksLikeRainmeterColorValue(optValRaw) &&
                ExtractRainmeterAlphaOrDefault(optValRaw) > 5) {
                if (outHasAnyLiteral) *outHasAnyLiteral = true;
                if (!accentHex.empty()) {
                    std::wstring rep = FormatRainmeterColorLike(accentHex, optValRaw);
                    if (rep != optValRaw) {
                        size_t relS = toks[3].start - bangPos;
                        size_t relE = toks[3].end - bangPos;
                        chunk = chunk.substr(0, relS) + rep + chunk.substr(relE);
                        outChanged = true;
                    }
                }
            }
        }
        result += chunk;
        pos = closePos + 1;
    }
    return result;
}

inline bool LooksLikeRainmeterShapeColorTarget(const std::wstring& val) {
    bool dummy = false;
    std::wstring test = ReplaceColorsInShapeValue(val, L"#123456", dummy);
    std::wstring test2 = ReplaceColorsInShapeValue(val, L"#654321", dummy);
    return (test != val) || (test2 != val);
}

inline bool LooksLikeRainmeterGradientOrInlineColor(const std::wstring& lowKey, const std::wstring& val) {
    if (val.find(L'|') == std::wstring::npos) return false;
    std::wstring low = ToLowerW(TrimW(val));
    if (lowKey.rfind(L"inlinesetting", 0) == 0) {
        if (low.rfind(L"color", 0) != 0 && low.rfind(L"gradientcolor", 0) != 0) {
            return false;
        }
    }
    bool ch1 = false, ch2 = false;
    std::wstring r1 = ReplaceColorsInGradientOrInline(val, L"#123456", ch1);
    std::wstring r2 = ReplaceColorsInGradientOrInline(val, L"#654321", ch2);
    return (r1 != val) || (r2 != val);
}

inline bool IsInspectableRainmeterActionKey(const std::wstring& lowKey) {
    return lowKey == L"onrefreshaction" || lowKey == L"mouseleaveaction" ||
           lowKey == L"iftrueaction" || lowKey == L"iffalseaction" ||
           lowKey == L"ifaboveaction" || lowKey == L"ifbelowaction" ||
           lowKey == L"ifequalaction";
}

inline std::wstring FormatRainmeterTargetValue(
    const std::wstring& key,
    const std::wstring& accentHex,
    const std::wstring& baseOrig) {
    std::wstring lowKey = ToLowerW(TrimW(key));
    if (IsInspectableRainmeterActionKey(lowKey)) {
        bool dummy = false;
        return ReplaceColorsInActionBangs(baseOrig, accentHex, dummy);
    }
    if ((lowKey.rfind(L"shape", 0) == 0 || LooksLikeRainmeterShapeColorTarget(baseOrig)) &&
        !LooksLikeRainmeterColorValue(baseOrig)) {
        bool dummy = false;
        return ReplaceColorsInShapeValue(baseOrig, accentHex, dummy);
    }
    if (baseOrig.find(L'|') != std::wstring::npos) {
        bool dummy = false;
        return ReplaceColorsInGradientOrInline(baseOrig, accentHex, dummy);
    }
    return FormatRainmeterColorLike(accentHex, baseOrig);
}

// Scans `[Variables]` section in a Rainmeter .ini or .inc file for color variables.
inline std::vector<RainmeterColorVarEntry> DetectColorVariableEntries(
    const std::wstring& iniText,
    const std::wstring& customFilterCsv = L"") {
    std::vector<RainmeterColorVarEntry> out;
    std::vector<std::wstring> customTokens;
    if (!customFilterCsv.empty()) {
        std::wstringstream fs(customFilterCsv);
        std::wstring tok;
        while (std::getline(fs, tok, L',')) {
            tok = ToLowerW(TrimW(tok));
            if (!tok.empty()) customTokens.push_back(tok);
        }
    }

    auto keyMatches = [&](const std::wstring& lowerKey) -> bool {
        if (!customTokens.empty()) {
            for (const auto& t : customTokens) {
                if (lowerKey == t) return true;
            }
            return false;
        }
        if (IsSkippedBackgroundOrShadowKey(lowerKey)) {
            return false;
        }
        if (lowerKey.find(L"rect") != std::wstring::npos ||
            lowerKey.find(L"bounds") != std::wstring::npos ||
            lowerKey.find(L"area") != std::wstring::npos ||
            lowerKey.find(L"crop") != std::wstring::npos ||
            lowerKey.find(L"clip") != std::wstring::npos ||
            lowerKey.find(L"size") != std::wstring::npos ||
            lowerKey.find(L"coord") != std::wstring::npos ||
            lowerKey.find(L"width") != std::wstring::npos ||
            lowerKey.find(L"height") != std::wstring::npos ||
            lowerKey.find(L"radius") != std::wstring::npos ||
            lowerKey.find(L"angle") != std::wstring::npos) {
            return false;
        }
        return true;
    };

    bool inVars = false;
    std::wstringstream ss(iniText);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring trimmed = TrimW(line);
        if (trimmed.empty() || trimmed[0] == L';' || trimmed[0] == L'#') {
            continue;
        }
        std::wstring secName;
        if (ExtractIniSectionHeader(trimmed, secName)) {
            inVars = (ToLowerW(secName) == L"variables");
            continue;
        }
        if (!inVars) continue;
        size_t eq = trimmed.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring key = TrimW(trimmed.substr(0, eq));
        std::wstring val = StripIniInlineComment(trimmed.substr(eq + 1));
        if (!key.empty() && keyMatches(ToLowerW(key)) &&
            LooksLikeRainmeterColorValue(val) &&
            ExtractRainmeterAlphaOrDefault(val) > 5) {
            // In Rainmeter, later duplicate keys in the same [Variables] section override earlier ones.
            const std::wstring lowK = ToLowerW(key);
            bool replacedExisting = false;
            for (auto& existing : out) {
                if (ToLowerW(existing.key) == lowK) {
                    existing.key = key;
                    existing.value = val;
                    replacedExisting = true;
                    break;
                }
            }
            if (!replacedExisting) {
                out.push_back(RainmeterColorVarEntry{L"Variables", key, val});
            }
        }
    }
    return out;
}

// Scans non-[Variables] Meter/Style sections for hardcoded foreground colors,
// Shape Fill/Stroke colors, InlineSetting Color/GradientColor, LinearGradient defs,
// !SetOption action color overrides, and thin opaque divider lines.
inline std::vector<RainmeterColorVarEntry> DetectDirectMeterColorTargets(const std::wstring& iniText) {
    std::vector<RainmeterColorVarEntry> out;
    std::wstring curSection;
    std::wstring curMeterType;
    bool hasImageName = false;
    int meterW = -1;
    int meterH = -1;
    std::wstring pendingSolidKey;
    std::wstring pendingSolidVal;
    std::vector<RainmeterColorVarEntry> sectionMatches;
    std::vector<std::pair<std::wstring, std::wstring>> complexEntries;

    auto upsertSectionMatch = [&](const std::wstring& sec, const std::wstring& k, const std::wstring& v) {
        const std::wstring lk = ToLowerW(k);
        for (auto& ex : sectionMatches) {
            if (ToLowerW(ex.section) == ToLowerW(sec) && ToLowerW(ex.key) == lk) {
                ex.key = k;
                ex.value = v;
                return;
            }
        }
        sectionMatches.push_back(RainmeterColorVarEntry{sec, k, v});
    };

    auto upsertComplex = [&](const std::wstring& k, const std::wstring& v) {
        const std::wstring lk = ToLowerW(k);
        for (auto& kv : complexEntries) {
            if (ToLowerW(kv.first) == lk) {
                kv.first = k;
                kv.second = v;
                return;
            }
        }
        complexEntries.emplace_back(k, v);
    };

    auto parseIntOrNeg = [](const std::wstring& s) -> int {
        std::wstring t = TrimW(s);
        if (t.empty()) return -1;
        for (wchar_t c : t) {
            if (c < L'0' || c > L'9') return -1;
        }
        return static_cast<int>(std::wcstol(t.c_str(), nullptr, 10));
    };

    auto flushSection = [&]() {
        std::wstring lowSec = ToLowerW(curSection);
        if (!curSection.empty() && lowSec != L"rainmeter" && lowSec != L"variables" && lowSec != L"metadata") {
            // Check thin opaque divider rule on Image / String meters without ImageName
            if (!pendingSolidKey.empty() && !hasImageName &&
                curMeterType != L"bar" && curMeterType != L"histogram" &&
                curMeterType != L"roundline" && curMeterType != L"rotator") {
                const bool isThinRule = (meterH >= 1 && meterH <= 8) || (meterW >= 1 && meterW <= 8);
                const bool isOpaqueRule = ExtractRainmeterAlphaOrDefault(pendingSolidVal) >= 180;
                if (isThinRule && isOpaqueRule) {
                    upsertSectionMatch(curSection, pendingSolidKey, pendingSolidVal);
                }
            }
            for (auto& m : sectionMatches) {
                out.push_back(std::move(m));
            }
            for (const auto& [pk, pv] : complexEntries) {
                std::wstring lowPk = ToLowerW(pk);
                if (LooksLikeRainmeterShapeColorTarget(pv)) {
                    out.push_back(RainmeterColorVarEntry{curSection, pk, pv});
                } else if (IsInspectableRainmeterActionKey(lowPk)) {
                    bool dummy = false, hasLit = false;
                    ReplaceColorsInActionBangs(pv, L"#123456", dummy, &hasLit);
                    if (hasLit) {
                        out.push_back(RainmeterColorVarEntry{curSection, pk, pv});
                    }
                } else if (LooksLikeRainmeterGradientOrInlineColor(lowPk, pv)) {
                    out.push_back(RainmeterColorVarEntry{curSection, pk, pv});
                }
            }
        }
        sectionMatches.clear();
        complexEntries.clear();
        curMeterType.clear();
        hasImageName = false;
        meterW = -1;
        meterH = -1;
        pendingSolidKey.clear();
        pendingSolidVal.clear();
    };

    std::wstringstream ss(iniText);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring trimmed = TrimW(line);
        if (trimmed.empty() || trimmed[0] == L';' || trimmed[0] == L'#') {
            continue;
        }
        std::wstring secName;
        if (ExtractIniSectionHeader(trimmed, secName)) {
            flushSection();
            curSection = std::move(secName);
            continue;
        }
        if (curSection.empty()) continue;
        size_t eq = trimmed.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring key = TrimW(trimmed.substr(0, eq));
        std::wstring lowKey = ToLowerW(key);
        std::wstring val = StripIniInlineComment(trimmed.substr(eq + 1));

        if (lowKey == L"meter") {
            curMeterType = ToLowerW(val);
            continue;
        }
        if (lowKey == L"imagename" && !val.empty()) {
            hasImageName = true;
            continue;
        }
        if (lowKey == L"w") {
            meterW = parseIntOrNeg(val);
            continue;
        }
        if (lowKey == L"h") {
            meterH = parseIntOrNeg(val);
            continue;
        }
        if (lowKey == L"solidcolor" &&
            LooksLikeRainmeterColorValue(val) &&
            ExtractRainmeterAlphaOrDefault(val) > 5) {
            if (curMeterType == L"bar" || curMeterType == L"histogram" ||
                curMeterType == L"roundline" || curMeterType == L"rotator") {
                upsertSectionMatch(curSection, key, val);
            } else {
                pendingSolidKey = key;
                pendingSolidVal = val;
            }
            continue;
        }
        if (val.find(L'|') != std::wstring::npos ||
            LooksLikeRainmeterShapeColorTarget(val) ||
            IsInspectableRainmeterActionKey(lowKey)) {
            upsertComplex(key, val);
            continue;
        }
        if (IsForegroundColorOptionKey(lowKey) &&
            LooksLikeRainmeterColorValue(val) &&
            ExtractRainmeterAlphaOrDefault(val) > 5) {
            upsertSectionMatch(curSection, key, val);
        }
    }
    flushSection();
    return out;
}

// Maps lowercased `[StyleSection]` names to all `[Meter...]` section names that inherit them via `MeterStyle=`.
inline std::vector<std::pair<std::wstring, std::vector<std::wstring>>> ExtractMeterStyleConsumers(
    const std::wstring& iniText) {
    struct SecInfo {
        std::wstring name;
        std::wstring lowName;
        bool hasMeter = false;
        std::vector<std::wstring> styles;
    };
    std::vector<SecInfo> secs;
    SecInfo cur;
    auto flush = [&]() {
        if (!cur.name.empty()) {
            cur.lowName = ToLowerW(cur.name);
            secs.push_back(std::move(cur));
        }
        cur = SecInfo{};
    };
    std::wstringstream ss(iniText);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring t = TrimW(line);
        if (t.empty() || t[0] == L';' || t[0] == L'#') continue;
        std::wstring secName;
        if (ExtractIniSectionHeader(t, secName)) {
            flush();
            cur.name = std::move(secName);
            continue;
        }
        if (cur.name.empty()) continue;
        size_t eq = t.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring lk = ToLowerW(TrimW(t.substr(0, eq)));
        std::wstring v = UnwrapIniQuotes(StripIniInlineComment(t.substr(eq + 1)));
        if (lk == L"meter" && !v.empty()) {
            cur.hasMeter = true;
        } else if (lk == L"meterstyle" && !v.empty()) {
            size_t pos = 0;
            while (pos <= v.size()) {
                size_t bar = v.find(L'|', pos);
                if (bar == std::wstring::npos) bar = v.size();
                std::wstring st = ToLowerW(TrimW(v.substr(pos, bar - pos)));
                if (!st.empty()) cur.styles.push_back(std::move(st));
                if (bar == v.size()) break;
                pos = bar + 1;
            }
        }
    }
    flush();

    std::unordered_map<std::wstring, size_t> secByLow;
    secByLow.reserve(secs.size());
    std::set<std::wstring> referencedAsStyle;
    for (size_t i = 0; i < secs.size(); ++i) {
        if (!secByLow.contains(secs[i].lowName)) {
            secByLow.emplace(secs[i].lowName, i);
        }
        for (const auto& st : secs[i].styles) {
            referencedAsStyle.insert(st);
        }
    }

    std::vector<std::pair<std::wstring, std::vector<std::wstring>>> out;
    auto addConsumer = [&](const std::wstring& styleLow, const std::wstring& meterName) {
        for (auto& kv : out) {
            if (kv.first == styleLow) {
                for (const auto& existing : kv.second) {
                    if (ToLowerW(existing) == ToLowerW(meterName)) return;
                }
                kv.second.push_back(meterName);
                return;
            }
        }
        out.emplace_back(styleLow, std::vector<std::wstring>{meterName});
    };
    for (const auto& sec : secs) {
        if (sec.styles.empty()) continue;
        // Skip intermediate style-only helper sections referenced by other meters/styles unless they explicitly declare Meter=.
        if (!sec.hasMeter && referencedAsStyle.contains(sec.lowName)) continue;

        std::set<std::wstring> visited;
        std::vector<std::wstring> stack = sec.styles;
        while (!stack.empty()) {
            std::wstring st = std::move(stack.back());
            stack.pop_back();
            if (!visited.insert(st).second) continue;
            addConsumer(st, sec.name);
            auto it = secByLow.find(st);
            if (it != secByLow.end()) {
                for (const auto& parentSt : secs[it->second].styles) {
                    if (!visited.contains(parentSt)) {
                        stack.push_back(parentSt);
                    }
                }
            }
        }
    }
    return out;
}

// Formats a parameter value for Rainmeter `[!SetVariable]` / `[!SetOption]` bangs.
inline std::wstring FormatRainmeterBangArg(const std::wstring& rawVal) {
    std::wstring val = UnwrapIniQuotes(TrimW(rawVal));
    if (val.find(L'"') == std::wstring::npos) {
        return L"\"" + val + L"\"";
    }
    // Rainmeter uses triple double-quotes when an argument itself embeds quotes (e.g. Action bangs).
    return L"\"\"\"" + val + L"\"\"\"";
}

// Extracts `[Meter]` entries that draw an ImageName/ButtonImage (resolving MeterStyle inheritance).
inline std::vector<RainmeterImageMeterRef> DetectImageMeterRefs(const std::wstring& iniText) {
    struct ParsedImgSec {
        std::wstring section;
        std::wstring lowSection;
        std::wstring meterType;
        std::wstring meterStyle;
        std::wstring imagePath;
        std::wstring imageName;
        std::wstring buttonImage;
        bool hasColorMatrix = false;
        bool hasCustomColorMatrix = false;
    };
    std::vector<ParsedImgSec> sections;
    ParsedImgSec cur;

    auto isLikelyBackgroundOrDecorationSection = [](const std::wstring& lowSec) -> bool {
        return IsSkippedBackgroundOrShadowKey(lowSec) ||
               lowSec.find(L"panel") != std::wstring::npos ||
               lowSec.find(L"mask") != std::wstring::npos ||
               lowSec.find(L"vignette") != std::wstring::npos ||
               lowSec.find(L"glow") != std::wstring::npos ||
               lowSec.find(L"wallpaper") != std::wstring::npos;
    };

    auto normalizeMat = [](std::wstring s) {
        s = UnwrapIniQuotes(s);
        std::wstring clean;
        clean.reserve(s.size());
        for (wchar_t c : s) {
            if (c != L' ' && c != L'\t') clean.push_back(c);
        }
        return clean;
    };

    auto flush = [&]() {
        if (!cur.section.empty()) {
            cur.lowSection = ToLowerW(cur.section);
            sections.push_back(std::move(cur));
        }
        cur = ParsedImgSec{};
    };

    std::wstringstream ss(iniText);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring t = TrimW(line);
        if (t.empty() || t[0] == L';' || t[0] == L'#') continue;
        std::wstring secName;
        if (ExtractIniSectionHeader(t, secName)) {
            flush();
            cur.section = std::move(secName);
            continue;
        }
        if (cur.section.empty()) continue;
        size_t eq = t.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring lowKey = ToLowerW(TrimW(t.substr(0, eq)));
        std::wstring rawRhs = t.substr(eq + 1);
        std::wstring val = (lowKey.rfind(L"colormatrix", 0) == 0)
            ? TrimW(rawRhs)
            : StripIniInlineComment(rawRhs);
        if (lowKey == L"meter") {
            cur.meterType = ToLowerW(val);
        } else if (lowKey == L"meterstyle") {
            cur.meterStyle = UnwrapIniQuotes(val);
        } else if (lowKey == L"imagepath") {
            cur.imagePath = UnwrapIniQuotes(val);
        } else if (lowKey == L"imagename") {
            cur.imageName = UnwrapIniQuotes(val);
        } else if (lowKey == L"buttonimage") {
            cur.buttonImage = UnwrapIniQuotes(val);
        } else if (lowKey.rfind(L"colormatrix", 0) == 0 && !val.empty()) {
            cur.hasColorMatrix = true;
            std::wstring n = normalizeMat(val);
            if ((lowKey == L"colormatrix1" || lowKey == L"colormatrix2" || lowKey == L"colormatrix3") &&
                n != L"0;0;0;0;0") {
                cur.hasCustomColorMatrix = true;
            } else if (lowKey == L"colormatrix4" && n != L"0;0;0;1;0") {
                cur.hasCustomColorMatrix = true;
            }
        }
    }
    flush();

    auto findSec = [&](const std::wstring& name) -> const ParsedImgSec* {
        std::wstring low = ToLowerW(TrimW(name));
        for (const auto& sec : sections) {
            if (sec.lowSection == low) return &sec;
        }
        return nullptr;
    };

    std::vector<RainmeterImageMeterRef> out;
    for (const auto& s : sections) {
        if (s.lowSection == L"rainmeter" || s.lowSection == L"variables" || s.lowSection == L"metadata") {
            continue;
        }
        if (isLikelyBackgroundOrDecorationSection(s.lowSection)) {
            continue;
        }

        std::wstring effMeter = s.meterType;
        std::wstring effPath = s.imagePath;
        std::wstring effName = !s.imageName.empty() ? s.imageName : s.buttonImage;
        bool effCustomMat = s.hasCustomColorMatrix;

        // Rainmeter applies MeterStyle=StyleA | StyleB left-to-right (later overrides earlier; own section wins).
        if (!s.meterStyle.empty()) {
            std::wstringstream mss(s.meterStyle);
            std::wstring styleTok;
            std::wstring styleMeter, stylePath, styleName;
            bool styleCustomMat = false;
            while (std::getline(mss, styleTok, L'|')) {
                styleTok = TrimW(styleTok);
                if (styleTok.empty()) continue;
                if (const ParsedImgSec* st = findSec(styleTok)) {
                    if (!st->meterType.empty()) styleMeter = st->meterType;
                    if (!st->imagePath.empty()) stylePath = st->imagePath;
                    if (!st->imageName.empty()) styleName = st->imageName;
                    else if (!st->buttonImage.empty()) styleName = st->buttonImage;
                    if (st->hasCustomColorMatrix) styleCustomMat = true;
                }
            }
            if (effMeter.empty()) effMeter = styleMeter;
            if (effPath.empty()) effPath = stylePath;
            if (effName.empty()) effName = styleName;
            if (!s.hasColorMatrix && styleCustomMat) effCustomMat = true;
        }

        const bool imageCapableMeter =
            effMeter == L"image" || effMeter == L"rotator" || effMeter == L"button";
        if (imageCapableMeter && !effName.empty()) {
            out.push_back(RainmeterImageMeterRef{
                s.section, effPath, effName, s.meterStyle, s.hasColorMatrix, effCustomMat});
        }
    }
    return out;
}

// Collects all raw key=value pairs in [Variables] for path/token expansion (#@#Icons\#Name#).
inline void CollectAllIniVariables(
    const std::wstring& iniText,
    std::vector<std::pair<std::wstring, std::wstring>>& outVars) {
    bool inVars = false;
    std::wstringstream ss(iniText);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring t = TrimW(line);
        if (t.empty() || t[0] == L';' || t[0] == L'#') continue;
        std::wstring secName;
        if (ExtractIniSectionHeader(t, secName)) {
            inVars = (ToLowerW(secName) == L"variables");
            continue;
        }
        if (!inVars) continue;
        size_t eq = t.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring k = ToLowerW(TrimW(t.substr(0, eq)));
        std::wstring v = UnwrapIniQuotes(StripIniInlineComment(t.substr(eq + 1)));
        if (k.empty()) continue;
        bool found = false;
        for (auto& kv : outVars) {
            if (kv.first == k) {
                kv.second = v;
                found = true;
                break;
            }
        }
        if (!found) {
            outVars.emplace_back(k, v);
        }
    }
}

inline std::vector<std::wstring> ExtractRainmeterIncludes(const std::wstring& iniText) {
    std::vector<std::wstring> includes;
    std::wstringstream ss(iniText);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring t = TrimW(line);
        if (t.empty() || t[0] == L';') continue;
        size_t eq = t.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring lowKey = ToLowerW(TrimW(t.substr(0, eq)));
        if (lowKey.rfind(L"@include", 0) == 0) {
            std::wstring val = TrimW(t.substr(eq + 1));
            size_t semi = FindUnquotedSemicolon(val);
            if (semi != std::wstring::npos) val = TrimW(val.substr(0, semi));
            if (!val.empty()) includes.push_back(std::move(val));
        }
    }
    return includes;
}

inline std::vector<std::pair<std::wstring, int>> ParseActiveRainmeterConfigSlots(const std::wstring& iniText) {
    std::vector<std::pair<std::wstring, int>> activeConfigs;
    std::wstring curSection;
    int curActive = 0;

    auto flush = [&]() {
        if (!curSection.empty() && curActive > 0) {
            std::wstring low = ToLowerW(curSection);
            if (low != L"rainmeter" && low != L"traymeasure") {
                activeConfigs.emplace_back(curSection, curActive);
            }
        }
        curSection.clear();
        curActive = 0;
    };

    std::wstringstream ss(iniText);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring t = TrimW(line);
        if (t.empty() || t[0] == L';') continue;
        std::wstring secName;
        if (ExtractIniSectionHeader(t, secName)) {
            flush();
            curSection = std::move(secName);
            continue;
        }
        if (curSection.empty()) continue;
        size_t eq = t.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring k = ToLowerW(TrimW(t.substr(0, eq)));
        std::wstring v = StripIniInlineComment(t.substr(eq + 1));
        if (k == L"active") {
            long actVal = std::wcstol(v.c_str(), nullptr, 10);
            curActive = (actVal > 0) ? static_cast<int>(actVal) : 0;
        }
    }
    flush();
    return activeConfigs;
}

inline std::vector<std::wstring> ParseActiveRainmeterConfigs(const std::wstring& iniText) {
    auto slots = ParseActiveRainmeterConfigSlots(iniText);
    std::vector<std::wstring> names;
    names.reserve(slots.size());
    for (auto& s : slots) {
        names.push_back(std::move(s.first));
    }
    return names;
}

inline bool TryParseExactIntW(const std::wstring& raw, int& outVal) {
    std::wstring s = TrimW(raw);
    if (s.empty()) return false;
    size_t i = 0;
    if (s[i] == L'-' || s[i] == L'+') {
        ++i;
    }
    if (i >= s.size()) return false;
    for (; i < s.size(); ++i) {
        if (s[i] < L'0' || s[i] > L'9') return false;
    }
    wchar_t* endPtr = nullptr;
    long v = std::wcstol(s.c_str(), &endPtr, 10);
    if (!endPtr || *endPtr != L'\0') return false;
    outVal = static_cast<int>(v);
    return true;
}

struct RainmeterLayoutSectionState {
    std::wstring configName;
    std::wstring lowConfigName;
    int activeSlot = 0;
    bool hasWindowX = false;
    bool hasWindowY = false;
    bool windowXIsInt = false;
    bool windowYIsInt = false;
    int windowX = 0;
    int windowY = 0;
    std::wstring extraOptionsSig;
};

inline std::vector<RainmeterLayoutSectionState> ParseRainmeterLayoutSections(const std::wstring& iniText) {
    std::vector<RainmeterLayoutSectionState> sections;
    std::wstring curSection;
    int curActive = 0;
    bool hasX = false, hasY = false, xIsInt = false, yIsInt = false;
    int winX = 0, winY = 0;
    std::vector<std::pair<std::wstring, std::wstring>> extraOpts;

    auto setOpt = [&](const std::wstring& lk, const std::wstring& v) {
        for (auto& kv : extraOpts) {
            if (kv.first == lk) {
                kv.second = v;
                return;
            }
        }
        extraOpts.emplace_back(lk, v);
    };

    auto flush = [&]() {
        if (!curSection.empty()) {
            std::wstring low = ToLowerW(curSection);
            if (low != L"rainmeter" && low != L"traymeasure") {
                std::sort(extraOpts.begin(), extraOpts.end(),
                          [](const auto& a, const auto& b) { return a.first < b.first; });
                std::wstring sig;
                for (size_t i = 0; i < extraOpts.size(); ++i) {
                    if (i > 0) sig.push_back(L'|');
                    sig += extraOpts[i].first;
                    sig.push_back(L'=');
                    sig += extraOpts[i].second;
                }
                RainmeterLayoutSectionState st;
                st.configName = curSection;
                st.lowConfigName = low;
                st.activeSlot = curActive;
                st.hasWindowX = hasX;
                st.hasWindowY = hasY;
                st.windowXIsInt = xIsInt;
                st.windowYIsInt = yIsInt;
                st.windowX = winX;
                st.windowY = winY;
                st.extraOptionsSig = std::move(sig);

                bool updated = false;
                for (auto& existing : sections) {
                    if (existing.lowConfigName == st.lowConfigName) {
                        existing = std::move(st);
                        updated = true;
                        break;
                    }
                }
                if (!updated) {
                    sections.push_back(std::move(st));
                }
            }
        }
        curSection.clear();
        curActive = 0;
        hasX = false;
        hasY = false;
        xIsInt = false;
        yIsInt = false;
        winX = 0;
        winY = 0;
        extraOpts.clear();
    };

    std::wstringstream ss(iniText);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring t = TrimW(line);
        if (t.empty() || t[0] == L';') continue;
        std::wstring secName;
        if (ExtractIniSectionHeader(t, secName)) {
            flush();
            curSection = std::move(secName);
            continue;
        }
        if (curSection.empty()) continue;
        size_t eq = t.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring k = ToLowerW(TrimW(t.substr(0, eq)));
        std::wstring v = StripIniInlineComment(t.substr(eq + 1));
        if (k.empty()) continue;
        if (k == L"active") {
            long actVal = std::wcstol(v.c_str(), nullptr, 10);
            curActive = (actVal > 0) ? static_cast<int>(actVal) : 0;
        } else if (k == L"windowx") {
            hasX = true;
            xIsInt = TryParseExactIntW(v, winX);
        } else if (k == L"windowy") {
            hasY = true;
            yIsInt = TryParseExactIntW(v, winY);
        } else {
            setOpt(k, v);
        }
    }
    flush();
    return sections;
}

inline bool SameRainmeterSkinLayoutSections(
    std::vector<RainmeterLayoutSectionState> a,
    std::vector<RainmeterLayoutSectionState> b) {
    const auto byName = [](const RainmeterLayoutSectionState& lhs,
                           const RainmeterLayoutSectionState& rhs) {
        return lhs.lowConfigName < rhs.lowConfigName;
    };
    std::sort(a.begin(), a.end(), byName);
    std::sort(b.begin(), b.end(), byName);
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        const auto& lhs = a[i];
        const auto& rhs = b[i];
        if (lhs.lowConfigName != rhs.lowConfigName ||
            lhs.activeSlot != rhs.activeSlot ||
            lhs.hasWindowX != rhs.hasWindowX || lhs.hasWindowY != rhs.hasWindowY ||
            lhs.windowXIsInt != rhs.windowXIsInt || lhs.windowYIsInt != rhs.windowYIsInt ||
            lhs.windowX != rhs.windowX || lhs.windowY != rhs.windowY ||
            lhs.extraOptionsSig != rhs.extraOptionsSig) {
            return false;
        }
    }
    return true;
}

// --- Minimal Safe JSON String Field Extractor (for LivelyInfo.json & WallpaperLayout.json) ---

namespace json_detail {

inline std::string UnescapeJsonString(const std::string& raw, size_t start, size_t& outNextPos) {
    std::string out;
    size_t i = start;
    while (i < raw.size()) {
        char c = raw[i++];
        if (c == '"') {
            outNextPos = i;
            return out;
        }
        if (c == '\\' && i < raw.size()) {
            char esc = raw[i++];
            switch (esc) {
                case '"': out.push_back('"'); break;
                case '\\': out.push_back('\\'); break;
                case '/': out.push_back('/'); break;
                case 'b': out.push_back('\b'); break;
                case 'f': out.push_back('\f'); break;
                case 'n': out.push_back('\n'); break;
                case 'r': out.push_back('\r'); break;
                case 't': out.push_back('\t'); break;
                case 'u':
                    if (i + 4 <= raw.size()) {
                        auto parseHex4 = [&](size_t pos, unsigned int& cpOut) -> bool {
                            unsigned int cp = 0;
                            for (int k = 0; k < 4; ++k) {
                                char hc = raw[pos + static_cast<size_t>(k)];
                                cp <<= 4;
                                if (hc >= '0' && hc <= '9') cp |= static_cast<unsigned int>(hc - '0');
                                else if (hc >= 'a' && hc <= 'f') cp |= static_cast<unsigned int>(10 + hc - 'a');
                                else if (hc >= 'A' && hc <= 'F') cp |= static_cast<unsigned int>(10 + hc - 'A');
                                else return false;
                            }
                            cpOut = cp;
                            return true;
                        };
                        unsigned int cp = 0;
                        if (!parseHex4(i, cp)) {
                            // Keep malformed escape literal without skipping ahead into adjacent quotes.
                            out.push_back('\\');
                            out.push_back('u');
                            break;
                        }
                        i += 4;
                        // Combine valid UTF-16 surrogate pair into a single 4-byte UTF-8 sequence.
                        if (cp >= 0xD800u && cp <= 0xDBFFu &&
                            i + 6 <= raw.size() && raw[i] == '\\' && raw[i + 1] == 'u') {
                            unsigned int lo = 0;
                            if (parseHex4(i + 2, lo) && lo >= 0xDC00u && lo <= 0xDFFFu) {
                                cp = 0x10000u + (((cp - 0xD800u) << 10) | (lo - 0xDC00u));
                                i += 6;
                            } else {
                                cp = 0xFFFDu;
                            }
                        } else if (cp >= 0xD800u && cp <= 0xDFFFu) {
                            cp = 0xFFFDu;
                        }
                        if (cp < 0x80u) {
                            out.push_back(static_cast<char>(cp));
                        } else if (cp < 0x800u) {
                            out.push_back(static_cast<char>(0xC0u | (cp >> 6)));
                            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                        } else if (cp < 0x10000u) {
                            out.push_back(static_cast<char>(0xE0u | (cp >> 12)));
                            out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
                            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                        } else {
                            out.push_back(static_cast<char>(0xF0u | (cp >> 18)));
                            out.push_back(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
                            out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
                            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                        }
                    } else {
                        out.push_back('\\');
                        out.push_back('u');
                    }
                    break;
                default:
                    out.push_back(esc);
                    break;
            }
        } else {
            out.push_back(c);
        }
    }
    outNextPos = raw.size();
    return out;
}

inline std::vector<std::string> ExtractAllJsonStringFieldsUtf8(const std::string& json, const char* keyName) {
    std::vector<std::string> results;
    if (!keyName || keyName[0] == '\0') return results;
    const std::string targetKey(keyName);

    size_t i = 0;
    while (i < json.size()) {
        if (json[i] != '"') {
            ++i;
            continue;
        }
        size_t next = i + 1;
        std::string key = UnescapeJsonString(json, i + 1, next);
        i = next;
        while (i < json.size() && (json[i] == ' ' || json[i] == '\t' || json[i] == '\r' || json[i] == '\n')) {
            ++i;
        }
        if (i >= json.size() || json[i] != ':') {
            continue;
        }
        ++i;
        while (i < json.size() && (json[i] == ' ' || json[i] == '\t' || json[i] == '\r' || json[i] == '\n')) {
            ++i;
        }
        if (i < json.size() && json[i] == '"') {
            size_t valNext = i + 1;
            std::string val = UnescapeJsonString(json, i + 1, valNext);
            i = valNext;
            if (key == targetKey) {
                results.push_back(std::move(val));
            }
        }
    }
    return results;
}

}  // namespace json_detail

inline std::string ExtractJsonStringFieldUtf8(const std::string& json, const char* keyName) {
    auto all = json_detail::ExtractAllJsonStringFieldsUtf8(json, keyName);
    return all.empty() ? std::string{} : all.front();
}

inline std::vector<std::string> ExtractAllJsonStringFieldsUtf8(const std::string& json, const char* keyName) {
    return json_detail::ExtractAllJsonStringFieldsUtf8(json, keyName);
}

// --- Profiles INI Serialization (Lossless UTF-8-friendly wide INI) ---

inline std::wstring EscapeIniValue(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t c : s) {
        if (c == L'\\') out += L"\\\\";
        else if (c == L'\n') out += L"\\n";
        else if (c == L'\r') out += L"\\r";
        else out.push_back(c);
    }
    return out;
}

inline std::wstring UnescapeIniValue(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == L'\\' && i + 1 < s.size()) {
            wchar_t n = s[i + 1];
            if (n == L'\\') { out.push_back(L'\\'); ++i; continue; }
            if (n == L'n') { out.push_back(L'\n'); ++i; continue; }
            if (n == L'r') { out.push_back(L'\r'); ++i; continue; }
        }
        out.push_back(s[i]);
    }
    return out;
}

inline std::wstring SerializeProfilesIni(const std::vector<DesktopProfile>& profiles) {
    std::wstringstream ss;
    ss << L"# SceneDeck Per-Desktop Setup Profiles\n\n";
    for (const auto& p : profiles) {
        if (p.desktopKey.empty()) continue;
        ss << L"[Desktop." << p.desktopKey << L"]\n";
        ss << L"LastIndex=" << p.lastKnownIndex << L"\n";
        ss << L"CustomName=" << EscapeIniValue(p.customName) << L"\n";
        ss << L"WallpaperKind=" << WallpaperKindToString(p.wallpaperKind) << L"\n";
        ss << L"WallpaperTarget=" << EscapeIniValue(p.wallpaperTarget) << L"\n";
        ss << L"LivelyTitle=" << EscapeIniValue(p.livelyTitle) << L"\n";
        ss << L"PreviewImagePath=" << EscapeIniValue(p.previewImagePath) << L"\n";
        ss << L"RainmeterMode=" << RainmeterModeToString(p.rainmeterMode) << L"\n";
        ss << L"RainmeterLayout=" << EscapeIniValue(p.rainmeterLayout) << L"\n";
        ss << L"AccentHex=" << EscapeIniValue(p.accentHex) << L"\n";
        ss << L"ColorVarFilter=" << EscapeIniValue(p.colorVarFilter) << L"\n\n";
    }
    return ss.str();
}

inline std::vector<DesktopProfile> ParseProfilesIni(const std::wstring& text) {
    std::vector<DesktopProfile> profiles;
    DesktopProfile cur;
    bool inEntry = false;

    auto flush = [&]() {
        if (inEntry && !cur.desktopKey.empty()) {
            profiles.push_back(cur);
        }
        cur = DesktopProfile{};
        inEntry = false;
    };

    std::wstringstream ss(text);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring t = TrimW(line);
        if (t.empty() || t[0] == L'#' || t[0] == L';') {
            continue;
        }
        std::wstring secHeader;
        if (ExtractIniSectionHeader(t, secHeader)) {
            flush();
            if (secHeader.rfind(L"Desktop.", 0) == 0 && secHeader.size() > 8) {
                cur.desktopKey = secHeader.substr(8);
                inEntry = true;
            }
            continue;
        }
        if (!inEntry) continue;
        size_t eq = t.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring k = TrimW(t.substr(0, eq));
        std::wstring v = UnescapeIniValue(TrimW(t.substr(eq + 1)));
        if (k == L"LastIndex") {
            cur.lastKnownIndex = static_cast<int>(std::wcstol(v.c_str(), nullptr, 10));
        } else if (k == L"CustomName") {
            cur.customName = v;
        } else if (k == L"WallpaperKind") {
            cur.wallpaperKind = ParseWallpaperKind(v);
        } else if (k == L"WallpaperTarget") {
            cur.wallpaperTarget = v;
        } else if (k == L"LivelyTitle") {
            cur.livelyTitle = v;
        } else if (k == L"PreviewImagePath") {
            cur.previewImagePath = v;
        } else if (k == L"RainmeterMode") {
            cur.rainmeterMode = ParseRainmeterMode(v);
        } else if (k == L"RainmeterLayout") {
            cur.rainmeterLayout = v;
        } else if (k == L"AccentHex") {
            cur.accentHex = NormalizeHexColor(v);
        } else if (k == L"ColorVarFilter") {
            cur.colorVarFilter = v;
        }
    }
    flush();
    return profiles;
}

inline std::wstring CreatePresetIdFromName(const std::wstring& name, int fallbackIndex = 1) {
    std::wstring clean;
    for (wchar_t ch : name) {
        if (ch >= L'A' && ch <= L'Z') {
            clean.push_back(static_cast<wchar_t>(ch - L'A' + L'a'));
        } else if ((ch >= L'a' && ch <= L'z') || (ch >= L'0' && ch <= L'9') || ch == L'-' || ch == L'_') {
            clean.push_back(ch);
        } else if (ch == L' ') {
            if (!clean.empty() && clean.back() != L'_') {
                clean.push_back(L'_');
            }
        }
    }
    while (!clean.empty() && clean.back() == L'_') {
        clean.pop_back();
    }
    if (clean.empty()) {
        clean = L"setup_" + std::to_wstring(std::max(1, fallbackIndex));
    }
    if (clean.size() > 48) {
        clean.resize(48);
    }
    return clean;
}

inline std::wstring SerializeSavedSetupsIni(const std::vector<SavedSetupPreset>& presets) {
    std::wstringstream ss;
    ss << L"# SceneDeck Saved Reusable Setups\n\n";
    for (const auto& s : presets) {
        if (s.presetId.empty()) continue;
        ss << L"[Preset." << s.presetId << L"]\n";
        ss << L"Name=" << EscapeIniValue(s.name) << L"\n";
        ss << L"WallpaperKind=" << WallpaperKindToString(s.wallpaperKind) << L"\n";
        ss << L"WallpaperTarget=" << EscapeIniValue(s.wallpaperTarget) << L"\n";
        ss << L"LivelyTitle=" << EscapeIniValue(s.livelyTitle) << L"\n";
        ss << L"PreviewImagePath=" << EscapeIniValue(s.previewImagePath) << L"\n";
        ss << L"RainmeterMode=" << RainmeterModeToString(s.rainmeterMode) << L"\n";
        ss << L"RainmeterLayout=" << EscapeIniValue(s.rainmeterLayout) << L"\n";
        ss << L"AccentHex=" << EscapeIniValue(s.accentHex) << L"\n";
        ss << L"ColorVarFilter=" << EscapeIniValue(s.colorVarFilter) << L"\n\n";
    }
    return ss.str();
}

inline std::vector<SavedSetupPreset> ParseSavedSetupsIni(const std::wstring& text) {
    std::vector<SavedSetupPreset> presets;
    SavedSetupPreset cur;
    bool inEntry = false;

    auto flush = [&]() {
        if (inEntry && !cur.presetId.empty()) {
            if (cur.name.empty()) {
                cur.name = cur.presetId;
            }
            presets.push_back(cur);
        }
        cur = SavedSetupPreset{};
        inEntry = false;
    };

    std::wstringstream ss(text);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring t = TrimW(line);
        if (t.empty() || t[0] == L'#' || t[0] == L';') {
            continue;
        }
        std::wstring secHeader;
        if (ExtractIniSectionHeader(t, secHeader)) {
            flush();
            if (secHeader.rfind(L"Preset.", 0) == 0 && secHeader.size() > 7) {
                cur.presetId = secHeader.substr(7);
                inEntry = true;
            }
            continue;
        }
        if (!inEntry) continue;
        size_t eq = t.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring k = TrimW(t.substr(0, eq));
        std::wstring v = UnescapeIniValue(TrimW(t.substr(eq + 1)));
        if (k == L"Name") {
            cur.name = v;
        } else if (k == L"WallpaperKind") {
            cur.wallpaperKind = ParseWallpaperKind(v);
        } else if (k == L"WallpaperTarget") {
            cur.wallpaperTarget = v;
        } else if (k == L"LivelyTitle") {
            cur.livelyTitle = v;
        } else if (k == L"PreviewImagePath") {
            cur.previewImagePath = v;
        } else if (k == L"RainmeterMode") {
            cur.rainmeterMode = ParseRainmeterMode(v);
        } else if (k == L"RainmeterLayout") {
            cur.rainmeterLayout = v;
        } else if (k == L"AccentHex") {
            cur.accentHex = NormalizeHexColor(v);
        } else if (k == L"ColorVarFilter") {
            cur.colorVarFilter = v;
        }
    }
    flush();
    return presets;
}

inline SavedSetupPreset MakeSavedSetupPresetFromDraft(
    const DesktopProfile& draft,
    const std::wstring& fallbackName,
    int fallbackIndex = 1) {
    SavedSetupPreset s;
    std::wstring cleanName = TrimW(draft.customName);
    if (cleanName.empty()) {
        cleanName = TrimW(fallbackName);
    }
    if (cleanName.empty()) {
        cleanName = L"Setup " + std::to_wstring(std::max(1, fallbackIndex));
    }
    s.name = cleanName;
    s.presetId = CreatePresetIdFromName(cleanName, fallbackIndex);
    s.wallpaperKind = draft.wallpaperKind;
    s.wallpaperTarget = (draft.wallpaperKind == WallpaperKind::Inherit) ? L"" : draft.wallpaperTarget;
    s.livelyTitle = (draft.wallpaperKind == WallpaperKind::Lively) ? draft.livelyTitle : L"";
    s.previewImagePath = (draft.wallpaperKind == WallpaperKind::Inherit) ? L"" : draft.previewImagePath;
    s.rainmeterMode = draft.rainmeterMode;
    s.rainmeterLayout = (draft.rainmeterMode == RainmeterMode::Layout) ? draft.rainmeterLayout : L"";
    s.accentHex = NormalizeHexColor(draft.accentHex);
    s.colorVarFilter = draft.colorVarFilter;
    return s;
}

inline void ApplySavedSetupPresetToDraft(
    const SavedSetupPreset& preset,
    DesktopProfile& draft,
    const std::wstring& originalDisplayName = L"",
    const std::vector<SavedSetupPreset>& knownPresets = {}) {
    const std::wstring curLow = ToLowerW(TrimW(draft.customName));
    const std::wstring origLow = ToLowerW(TrimW(originalDisplayName));
    bool matchesKnownPreset = false;
    for (const auto& kp : knownPresets) {
        if (!curLow.empty() && ToLowerW(TrimW(kp.name)) == curLow) {
            matchesKnownPreset = true;
            break;
        }
    }
    if (curLow.empty() || (!origLow.empty() && curLow == origLow) || matchesKnownPreset) {
        draft.customName = preset.name;
    }

    draft.wallpaperKind = preset.wallpaperKind;
    draft.wallpaperTarget = preset.wallpaperTarget;
    draft.livelyTitle = preset.livelyTitle;
    draft.previewImagePath = preset.previewImagePath;
    draft.rainmeterMode = preset.rainmeterMode;
    draft.rainmeterLayout = preset.rainmeterLayout;
    draft.accentHex = preset.accentHex;
    draft.colorVarFilter = preset.colorVarFilter;
}

struct SessionApplyState {
    RainmeterMode lastRmMode = RainmeterMode::Inherit;
    bool lastWpOverridden = false;
    bool wasLayoutOverridden = false;
    bool initialLivelyStateKnown = false;
    bool initialLivelyActive = false;
    std::wstring initialLivelyTarget;
    std::vector<std::wstring> activeAccentConfigs;
    std::vector<std::pair<std::wstring, std::wstring>> originalWallpapers;

    bool HasAnyRecoveryWork() const {
        return lastRmMode != RainmeterMode::Inherit ||
               lastWpOverridden ||
               wasLayoutOverridden ||
               !activeAccentConfigs.empty() ||
               !originalWallpapers.empty();
    }
};

inline std::wstring SerializeSessionStateIni(const SessionApplyState& s) {
    std::wstringstream ss;
    ss << L"[Session]\n";
    ss << L"LastRmMode=" << RainmeterModeToString(s.lastRmMode) << L"\n";
    ss << L"LastWpOverridden=" << (s.lastWpOverridden ? L"1" : L"0") << L"\n";
    ss << L"WasLayoutOverridden=" << (s.wasLayoutOverridden ? L"1" : L"0") << L"\n";
    ss << L"InitialLivelyStateKnown=" << (s.initialLivelyStateKnown ? L"1" : L"0") << L"\n";
    ss << L"InitialLivelyActive=" << (s.initialLivelyActive ? L"1" : L"0") << L"\n";
    ss << L"InitialLivelyTarget=" << EscapeIniValue(s.initialLivelyTarget) << L"\n";
    ss << L"AccentConfigCount=" << s.activeAccentConfigs.size() << L"\n";
    for (size_t i = 0; i < s.activeAccentConfigs.size(); ++i) {
        ss << L"AccentConfig." << i << L"=" << EscapeIniValue(s.activeAccentConfigs[i]) << L"\n";
    }
    ss << L"\n[OriginalWallpapers]\n";
    for (const auto& [k, v] : s.originalWallpapers) {
        if (!k.empty()) {
            ss << k << L"=" << EscapeIniValue(v) << L"\n";
        }
    }
    return ss.str();
}

inline SessionApplyState ParseSessionStateIni(const std::wstring& text) {
    SessionApplyState s;
    std::wstring curSec = L"session";
    std::wstringstream ss(text);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring t = TrimW(line);
        if (t.empty() || t[0] == L'#' || t[0] == L';') continue;
        std::wstring secHeader;
        if (ExtractIniSectionHeader(t, secHeader)) {
            curSec = ToLowerW(secHeader);
            continue;
        }
        size_t eq = t.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring k = TrimW(t.substr(0, eq));
        std::wstring v = UnescapeIniValue(TrimW(t.substr(eq + 1)));
        if (curSec == L"originalwallpapers") {
            if (!k.empty()) {
                s.originalWallpapers.emplace_back(k, v);
            }
            continue;
        }
        if (k == L"LastRmMode") {
            s.lastRmMode = ParseRainmeterMode(ToLowerW(v));
        } else if (k == L"LastWpOverridden") {
            s.lastWpOverridden = (v == L"1" || ToLowerW(v) == L"true");
        } else if (k == L"WasLayoutOverridden") {
            s.wasLayoutOverridden = (v == L"1" || ToLowerW(v) == L"true");
        } else if (k == L"InitialLivelyStateKnown") {
            s.initialLivelyStateKnown = (v == L"1" || ToLowerW(v) == L"true");
        } else if (k == L"InitialLivelyActive") {
            s.initialLivelyActive = (v == L"1" || ToLowerW(v) == L"true");
        } else if (k == L"InitialLivelyTarget") {
            s.initialLivelyTarget = v;
        } else if (k.rfind(L"AccentConfig.", 0) == 0 && !v.empty()) {
            s.activeAccentConfigs.push_back(v);
        }
    }
    return s;
}

inline constexpr const wchar_t* kLivelyLibrarySlideshowToken = L"__LIVELY_LIBRARY__";

inline bool IsLivelyLibrarySlideshowTarget(const std::wstring& target) {
    std::wstring t = TrimW(target);
    return t.empty() || t == kLivelyLibrarySlideshowToken;
}

inline std::wstring ExtractPathBaseNameW(const std::wstring& path) {
    if (path.empty()) return L"";
    size_t end = path.size();
    while (end > 0 && (path[end - 1] == L'\\' || path[end - 1] == L'/')) {
        --end;
    }
    if (end == 0) return path;
    size_t sl = path.find_last_of(L"\\/", end - 1);
    return (sl == std::wstring::npos) ? path.substr(0, end) : path.substr(sl + 1, end - sl - 1);
}

inline std::wstring ExtractPathStemW(const std::wstring& path) {
    std::wstring base = ExtractPathBaseNameW(path);
    size_t dot = base.find_last_of(L'.');
    if (dot != std::wstring::npos && dot > 0) {
        return base.substr(0, dot);
    }
    return base;
}

inline std::wstring InferLivelyWallpaperTypeFromFileName(const std::wstring& fileName) {
    std::wstring low = ToLowerW(TrimW(fileName));
    if (low.ends_with(L".gif")) return L"gif";
    if (low.ends_with(L".html") || low.ends_with(L".htm")) return L"web";
    if (low.ends_with(L".jpg") || low.ends_with(L".jpeg") ||
        low.ends_with(L".png") || low.ends_with(L".bmp") ||
        low.ends_with(L".webp") || low.ends_with(L".tif") ||
        low.ends_with(L".tiff")) {
        return L"picture";
    }
    return L"video";
}

inline std::wstring CreateLibraryFolderSlug(const std::wstring& baseTitle, std::uint64_t hashVal) {
    std::wstring clean;
    for (wchar_t ch : baseTitle) {
        if (ch >= L'A' && ch <= L'Z') {
            clean.push_back(static_cast<wchar_t>(ch - L'A' + L'a'));
        } else if ((ch >= L'a' && ch <= L'z') || (ch >= L'0' && ch <= L'9')) {
            clean.push_back(ch);
        } else if (ch == L' ' || ch == L'-' || ch == L'_') {
            if (!clean.empty() && clean.back() != L'_') {
                clean.push_back(L'_');
            }
        }
    }
    while (!clean.empty() && clean.back() == L'_') {
        clean.pop_back();
    }
    if (clean.empty()) {
        clean = L"wallpaper";
    }
    if (clean.size() > 28) {
        clean.resize(28);
        while (!clean.empty() && clean.back() == L'_') {
            clean.pop_back();
        }
    }
    wchar_t hexBuf[16]{};
    std::swprintf(hexBuf, 16, L"%08x", static_cast<unsigned int>(hashVal & 0xFFFFFFFFu));
    return L"sd_" + clean + L"_" + hexBuf;
}

inline std::string EncodeWideToEscapedJsonUtf8(const std::wstring& ws) {
    std::string out;
    out.reserve(ws.size() + 8);
    for (size_t i = 0; i < ws.size(); ++i) {
        std::uint32_t cp = static_cast<std::uint32_t>(ws[i]);
        // Handle UTF-16 surrogate pairs on Windows (sizeof(wchar_t) == 2)
        if (cp >= 0xD800u && cp <= 0xDBFFu && i + 1 < ws.size()) {
            std::uint32_t lo = static_cast<std::uint32_t>(ws[i + 1]);
            if (lo >= 0xDC00u && lo <= 0xDFFFu) {
                cp = 0x10000u + (((cp - 0xD800u) << 10) | (lo - 0xDC00u));
                ++i;
            }
        }
        if (cp == '\\') {
            out += "\\\\";
        } else if (cp == '"') {
            out += "\\\"";
        } else if (cp == '\n') {
            out += "\\n";
        } else if (cp == '\r') {
            out += "\\r";
        } else if (cp == '\t') {
            out += "\\t";
        } else if (cp < 0x20u) {
            char buf[8]{};
            std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned int>(cp));
            out += buf;
        } else if (cp < 0x80u) {
            out.push_back(static_cast<char>(cp));
        } else if (cp < 0x800u) {
            out.push_back(static_cast<char>(0xC0u | (cp >> 6)));
            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
        } else if (cp < 0x10000u) {
            out.push_back(static_cast<char>(0xE0u | (cp >> 12)));
            out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
        } else {
            out.push_back(static_cast<char>(0xF0u | (cp >> 18)));
            out.push_back(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
            out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
        }
    }
    return out;
}

inline std::string BuildLivelyInfoJsonUtf8(
    const std::wstring& title,
    const std::wstring& fileName,
    const std::wstring& type,
    const std::wstring& thumbRelName,
    bool isAbsolutePath = false) {
    const std::string escTitle = EncodeWideToEscapedJsonUtf8(title.empty() ? L"Wallpaper" : title);
    const std::string escFile = EncodeWideToEscapedJsonUtf8(fileName);
    const std::string escType = EncodeWideToEscapedJsonUtf8(type.empty() ? L"video" : type);
    const std::string escThumb = EncodeWideToEscapedJsonUtf8(thumbRelName);
    std::string json = "{\n";
    json += "  \"AppVersion\": \"2.0.0.0\",\n";
    json += "  \"Title\": \"" + escTitle + "\",\n";
    json += "  \"Thumbnail\": \"" + escThumb + "\",\n";
    json += "  \"Preview\": \"" + escThumb + "\",\n";
    json += "  \"Desc\": \"Imported by SceneDeck\",\n";
    json += "  \"Author\": \"\",\n";
    json += "  \"License\": \"\",\n";
    json += "  \"Contact\": \"\",\n";
    json += "  \"Type\": \"" + escType + "\",\n";
    json += "  \"FileName\": \"" + escFile + "\",\n";
    json += "  \"Arguments\": \"\",\n";
    json += std::string("  \"IsAbsolutePath\": ") + (isAbsolutePath ? "true\n" : "false\n");
    json += "}\n";
    return json;
}

inline std::wstring BuildDesktopSetupSummary(const DesktopProfile* p) {
    if (!p || !p->HasAnyOverride()) {
        return L"Default Desktop";
    }
    std::wstring out;
    if (p->wallpaperKind == WallpaperKind::Lively) {
        out += L"Lively: ";
        out += !p->livelyTitle.empty() ? p->livelyTitle : L"Custom";
    } else if (p->wallpaperKind == WallpaperKind::Static) {
        out += L"Static Wallpaper";
    } else if (p->wallpaperKind == WallpaperKind::Slideshow) {
        out += L"Slideshow: ";
        out += IsLivelyLibrarySlideshowTarget(p->wallpaperTarget)
            ? L"Lively Library"
            : ExtractPathBaseNameW(p->wallpaperTarget);
    }
    if (p->rainmeterMode == RainmeterMode::Layout) {
        if (!out.empty()) out += L"  |  ";
        out += L"Widgets: ";
        out += !p->rainmeterLayout.empty() ? p->rainmeterLayout : L"Saved";
    } else if (p->rainmeterMode == RainmeterMode::Clear) {
        if (!out.empty()) out += L"  |  ";
        out += L"Widgets: Hidden";
    }
    if (!p->accentHex.empty()) {
        if (!out.empty()) out += L"  |  ";
        out += p->accentHex;
    }
    return out;
}

// Computes vibrant dominant accent RGB from an image's PBGRA pixels.
inline std::uint32_t ComputeDominantAccentRgb(const std::uint8_t* pbgra, size_t pixelCount) {
    if (!pbgra || pixelCount == 0) {
        return 0x38BDF8u;
    }
    double sumR = 0.0, sumG = 0.0, sumB = 0.0, totalW = 0.0;
    double avgR = 0.0, avgG = 0.0, avgB = 0.0;
    for (size_t i = 0; i < pixelCount; ++i) {
        const float b = static_cast<float>(pbgra[i * 4 + 0]) / 255.0f;
        const float g = static_cast<float>(pbgra[i * 4 + 1]) / 255.0f;
        const float r = static_cast<float>(pbgra[i * 4 + 2]) / 255.0f;
        avgR += r;
        avgG += g;
        avgB += b;
        const float mx = std::max(r, std::max(g, b));
        const float mn = std::min(r, std::min(g, b));
        const float sat = (mx > 0.02f) ? ((mx - mn) / mx) : 0.0f;
        const float luma = 0.2126f * r + 0.7152f * g + 0.0722f * b;
        const float lumaWeight = (luma > 0.14f && luma < 0.88f) ? 1.0f : 0.25f;
        const double w = static_cast<double>(sat * sat * lumaWeight);
        if (w > 0.01) {
            sumR += r * w;
            sumG += g * w;
            sumB += b * w;
            totalW += w;
        }
    }
    float outR = 0.22f, outG = 0.74f, outB = 0.97f;
    if (totalW > 1.0) {
        outR = static_cast<float>(sumR / totalW);
        outG = static_cast<float>(sumG / totalW);
        outB = static_cast<float>(sumB / totalW);
    } else {
        outR = static_cast<float>(avgR / static_cast<double>(pixelCount));
        outG = static_cast<float>(avgG / static_cast<double>(pixelCount));
        outB = static_cast<float>(avgB / static_cast<double>(pixelCount));
    }
    const float mx = std::max(outR, std::max(outG, outB));
    const float mn = std::min(outR, std::min(outG, outB));
    const float sat = (mx > 0.02f) ? ((mx - mn) / mx) : 0.0f;
    if ((mx - mn) < 0.12f || sat < 0.20f) {
        const float avgLuma = static_cast<float>(
            (0.2126 * avgR + 0.7152 * avgG + 0.0722 * avgB) / static_cast<double>(pixelCount));
        return avgLuma >= 0.52f ? 0x2563EBu : 0x38BDF8u;
    }
    // Boost vividness slightly for readable Rainmeter widget accents
    const float luma = 0.2126f * outR + 0.7152f * outG + 0.0722f * outB;
    if (luma < 0.30f) {
        const float boost = 0.35f / std::max(0.08f, luma);
        outR = std::min(1.0f, outR * std::min(boost, 2.2f));
        outG = std::min(1.0f, outG * std::min(boost, 2.2f));
        outB = std::min(1.0f, outB * std::min(boost, 2.2f));
    }
    auto toByte = [](float c) -> std::uint32_t {
        return static_cast<std::uint32_t>(std::clamp(std::lround(c * 255.0f), 0L, 255L));
    };
    return (toByte(outR) << 16) | (toByte(outG) << 8) | toByte(outB);
}

inline std::wstring U32RgbToHex(std::uint32_t rgb) {
    wchar_t buf[16]{};
    std::swprintf(
        buf, 16, L"#%02X%02X%02X",
        static_cast<unsigned int>((rgb >> 16) & 0xFFu),
        static_cast<unsigned int>((rgb >> 8) & 0xFFu),
        static_cast<unsigned int>(rgb & 0xFFu));
    return buf;
}

inline bool RewritePathPrefixInsensitiveW(
    std::wstring& path,
    const std::wstring& oldPrefix,
    const std::wstring& newPrefix) {
    std::wstring trimmed = TrimW(path);
    std::wstring normP = NormalizePathForCompareW(trimmed);
    std::wstring normOld = NormalizePathForCompareW(oldPrefix);
    if (normP.empty() || normOld.empty()) return false;
    while (normOld.size() > 3 && normOld.back() == L'\\') {
        normOld.pop_back();
    }
    if (normP.rfind(normOld, 0) != 0) {
        return false;
    }
    if (normP.size() > normOld.size() && normP[normOld.size()] != L'\\') {
        return false;
    }

    std::wstring cleanNew = TrimW(newPrefix);
    while (cleanNew.size() > 3 && (cleanNew.back() == L'\\' || cleanNew.back() == L'/')) {
        cleanNew.pop_back();
    }
    std::wstring tail;
    if (trimmed.size() > normOld.size()) {
        tail = trimmed.substr(normOld.size());
        for (wchar_t& ch : tail) {
            if (ch == L'/') ch = L'\\';
        }
    }
    std::wstring nextPath = cleanNew + tail;
    if (nextPath == path) return false;
    path = std::move(nextPath);
    return true;
}

inline bool ContainsRainmeterColorVarRef(
    const std::wstring& val,
    const std::vector<RainmeterColorVarEntry>& colorVars) {
    if (colorVars.empty() || val.find(L'#') == std::wstring::npos) {
        return false;
    }
    const std::wstring lowVal = ToLowerW(val);
    for (const auto& cv : colorVars) {
        if (cv.key.empty()) continue;
        const std::wstring needle = L"#" + ToLowerW(cv.key) + L"#";
        if (lowVal.find(needle) != std::wstring::npos) {
            return true;
        }
    }
    return false;
}

inline std::wstring SubstituteRainmeterColorVarsWithAccent(
    const std::wstring& rawVal,
    const std::vector<RainmeterColorVarEntry>& colorVars,
    const std::wstring& accentHex,
    bool& outChanged) {
    outChanged = false;
    if (rawVal.empty() || accentHex.empty() || colorVars.empty() ||
        rawVal.find(L'#') == std::wstring::npos) {
        return rawVal;
    }

    std::wstring cur = rawVal;
    for (const auto& cv : colorVars) {
        if (cv.key.empty()) continue;
        const std::wstring needle = L"#" + ToLowerW(cv.key) + L"#";
        if (ToLowerW(cur).find(needle) == std::wstring::npos) {
            continue;
        }
        const std::wstring rep = UnwrapIniQuotes(
            FormatRainmeterTargetValue(cv.key, accentHex, cv.value));
        if (rep.empty()) continue;

        size_t pos = 0;
        for (;;) {
            const std::wstring lowCur = ToLowerW(cur);
            const size_t hit = lowCur.find(needle, pos);
            if (hit == std::wstring::npos) break;
            cur.replace(hit, needle.size(), rep);
            pos = hit + rep.size();
            outChanged = true;
        }
    }
    return cur;
}

// Finds non-[Variables] Meter/Style options that reference detected #ColorVar# names
// so [!SetOption] still recolors skins lacking DynamicVariables=1.
inline std::vector<RainmeterColorVarEntry> DetectVariableBoundMeterColorTargets(
    const std::wstring& iniText,
    const std::vector<RainmeterColorVarEntry>& colorVars) {
    std::vector<RainmeterColorVarEntry> out;
    if (colorVars.empty() || iniText.find(L'#') == std::wstring::npos) {
        return out;
    }

    std::wstring curSection;
    std::wstring curMeterType;
    bool hasImageName = false;
    int meterW = -1;
    int meterH = -1;
    std::wstring pendingSolidKey;
    std::wstring pendingSolidVal;
    std::vector<RainmeterColorVarEntry> sectionMatches;

    auto upsertSectionMatch = [&](const std::wstring& sec, const std::wstring& k, const std::wstring& v) {
        const std::wstring lk = ToLowerW(k);
        const std::wstring lsec = ToLowerW(sec);
        for (auto& ex : sectionMatches) {
            if (ToLowerW(ex.section) == lsec && ToLowerW(ex.key) == lk) {
                ex.key = k;
                ex.value = v;
                return;
            }
        }
        sectionMatches.push_back(RainmeterColorVarEntry{sec, k, v});
    };

    auto parseIntOrNeg = [](const std::wstring& s) -> int {
        std::wstring t = TrimW(s);
        if (t.empty()) return -1;
        for (wchar_t c : t) {
            if (c < L'0' || c > L'9') return -1;
        }
        return static_cast<int>(std::wcstol(t.c_str(), nullptr, 10));
    };

    auto flushSection = [&]() {
        const std::wstring lowSec = ToLowerW(curSection);
        if (!curSection.empty() && lowSec != L"rainmeter" && lowSec != L"variables" && lowSec != L"metadata") {
            if (!pendingSolidKey.empty() && !hasImageName &&
                curMeterType != L"bar" && curMeterType != L"histogram" &&
                curMeterType != L"roundline" && curMeterType != L"rotator") {
                const bool isThinRule = (meterH >= 1 && meterH <= 8) || (meterW >= 1 && meterW <= 8);
                if (isThinRule) {
                    upsertSectionMatch(curSection, pendingSolidKey, pendingSolidVal);
                }
            }
            for (auto& m : sectionMatches) {
                out.push_back(std::move(m));
            }
        }
        sectionMatches.clear();
        curMeterType.clear();
        hasImageName = false;
        meterW = -1;
        meterH = -1;
        pendingSolidKey.clear();
        pendingSolidVal.clear();
    };

    std::wstringstream ss(iniText);
    std::wstring line;
    while (std::getline(ss, line)) {
        std::wstring trimmed = TrimW(line);
        if (trimmed.empty() || trimmed[0] == L';' || trimmed[0] == L'#') {
            continue;
        }
        std::wstring secName;
        if (ExtractIniSectionHeader(trimmed, secName)) {
            flushSection();
            curSection = std::move(secName);
            continue;
        }
        if (curSection.empty()) continue;
        size_t eq = trimmed.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring key = TrimW(trimmed.substr(0, eq));
        std::wstring lowKey = ToLowerW(key);
        std::wstring val = StripIniInlineComment(trimmed.substr(eq + 1));

        if (lowKey == L"meter") {
            curMeterType = ToLowerW(val);
            continue;
        }
        if (lowKey == L"imagename" && !val.empty()) {
            hasImageName = true;
            continue;
        }
        if (lowKey == L"w") {
            meterW = parseIntOrNeg(val);
            continue;
        }
        if (lowKey == L"h") {
            meterH = parseIntOrNeg(val);
            continue;
        }
        if (!ContainsRainmeterColorVarRef(val, colorVars)) {
            continue;
        }

        if (lowKey == L"solidcolor") {
            if (curMeterType == L"bar" || curMeterType == L"histogram" ||
                curMeterType == L"roundline" || curMeterType == L"rotator") {
                upsertSectionMatch(curSection, key, val);
            } else {
                pendingSolidKey = key;
                pendingSolidVal = val;
            }
            continue;
        }
        if (IsForegroundColorOptionKey(lowKey) ||
            lowKey.rfind(L"shape", 0) == 0 ||
            lowKey.rfind(L"inlinesetting", 0) == 0 ||
            IsInspectableRainmeterActionKey(lowKey) ||
            val.find(L'|') != std::wstring::npos) {
            upsertSectionMatch(curSection, key, val);
        }
    }
    flushSection();
    return out;
}

inline bool HasAnyConfiguredDesktopProfile(const std::vector<DesktopProfile>& profiles) {
    for (const auto& p : profiles) {
        if (p.HasAnyOverride() || !TrimW(p.customName).empty()) {
            return true;
        }
    }
    return false;
}

// Rebinds orphaned configured profiles (whose old GUID no longer exists in liveDesktops)
// onto unmatched live desktops at the same lastKnownIndex so Windows reboots / Explorer
// Virtual Desktop GUID resets never wipe saved wallpapers or Rainmeter settings.
inline bool ReconcileDesktopProfilesWithLiveSlots(
    std::vector<DesktopProfile>& profiles,
    const std::vector<DesktopSnapshot>& liveDesktops,
    std::vector<std::pair<std::wstring, std::wstring>>* outKeyRemaps = nullptr) {
    if (outKeyRemaps) outKeyRemaps->clear();
    if (profiles.empty() || liveDesktops.empty()) return false;

    std::vector<std::wstring> liveKeys(liveDesktops.size());
    std::set<std::wstring> liveKeySet;
    for (size_t i = 0; i < liveDesktops.size(); ++i) {
        if (!liveDesktops[i].id.isZero()) {
            liveKeys[i] = DesktopGuidToKey(liveDesktops[i].id);
            liveKeySet.insert(liveKeys[i]);
        }
    }

    std::vector<bool> matchedLive(liveDesktops.size(), false);
    std::vector<bool> claimedProf(profiles.size(), false);
    for (size_t i = 0; i < liveDesktops.size(); ++i) {
        if (liveKeys[i].empty()) continue;
        for (size_t j = 0; j < profiles.size(); ++j) {
            if (!claimedProf[j] && profiles[j].desktopKey == liveKeys[i]) {
                matchedLive[i] = true;
                claimedProf[j] = true;
                break;
            }
        }
    }

    // Only fall back to index matching when NO saved profile matches any live desktop
    // (indicating a full Explorer / reboot GUID reset rather than individual desktop deletion).
    bool anyMatchedLive = false;
    for (size_t j = 0; j < profiles.size(); ++j) {
        if (claimedProf[j]) {
            anyMatchedLive = true;
            break;
        }
    }
    if (anyMatchedLive) {
        return false;
    }

    bool changed = false;
    for (size_t i = 0; i < liveDesktops.size(); ++i) {
        if (matchedLive[i] || liveKeys[i].empty()) continue;

        size_t bestIdx = profiles.size();
        for (size_t j = 0; j < profiles.size(); ++j) {
            if (claimedProf[j]) continue;
            const auto& cand = profiles[j];
            if (!(cand.HasAnyOverride() || !TrimW(cand.customName).empty())) continue;
            if (!cand.desktopKey.empty() && liveKeySet.find(cand.desktopKey) != liveKeySet.end()) {
                continue;  // Still belongs to a live desktop elsewhere
            }
            if (cand.lastKnownIndex == liveDesktops[i].index) {
                bestIdx = j;
                break;
            }
        }

        if (bestIdx < profiles.size()) {
            const std::wstring oldKey = profiles[bestIdx].desktopKey;
            profiles[bestIdx].desktopKey = liveKeys[i];
            profiles[bestIdx].lastKnownIndex = liveDesktops[i].index;
            claimedProf[bestIdx] = true;
            matchedLive[i] = true;
            changed = true;
            if (outKeyRemaps && !oldKey.empty()) {
                outKeyRemaps->emplace_back(oldKey, liveKeys[i]);
            }
        }
    }
    return changed;
}

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/core/al_deck_layout.hpp
// ---------------------------------------------------------------------------
namespace al {

struct ParallelogramQuad {
    float topLeftX = 0.0f;
    float topRightX = 0.0f;
    float bottomRightX = 0.0f;
    float bottomLeftX = 0.0f;
    float topY = 0.0f;
    float bottomY = 0.0f;

    float leftAtY(float py) const {
        float h = bottomY - topY;
        if (h <= 0.0f) return topLeftX;
        float t = std::clamp((py - topY) / h, 0.0f, 1.0f);
        return topLeftX + t * (bottomLeftX - topLeftX);
    }

    float rightAtY(float py) const {
        float h = bottomY - topY;
        if (h <= 0.0f) return topRightX;
        float t = std::clamp((py - topY) / h, 0.0f, 1.0f);
        return topRightX + t * (bottomRightX - topRightX);
    }

    bool containsPoint(float px, float py) const {
        float h = bottomY - topY;
        if (h <= 0.0f || py < topY || py > bottomY) {
            return false;
        }
        float leftAt = leftAtY(py);
        float rightAt = rightAtY(py);
        return px >= leftAt && px <= rightAt;
    }
};

struct DeckCardLayout {
    int slotIndex = 0;       // 0..N-1 for desktops, N for trailing New Desktop card
    bool isNewDesktop = false;
    float distance = 0.0f;   // |slotIndex - focusedPos|
    float focusWeight = 0.0f;// Smooth C1 [0..1] focus curve for jar-free label & pill blending
    float scale = 1.0f;
    float opacity = 1.0f;    // Card fade during fullscreen exit
    float shadowAlpha = 1.0f;// Smooth drop-shadow fadeout as card stretches to screen edges
    float interiorAlpha = 1.0f;
    float labelAlpha = 1.0f;
    float zDepth = 0.0f;     // Lower = drawn later (in front); zooming target = -1
    ParallelogramQuad quad{};
    FloatRect bodySafeRect{};
    FloatRect labelRect{};   // Positioned cleanly beneath the card bottom edge
};

struct DeckLayout {
    FloatRect viewport{};
    FloatRect deckBounds{};
    std::vector<DeckCardLayout> cards;  // Ordered back-to-front (painter's order; active card last)
};

struct DeckConfig {
    float uiScale = 1.0f;
    float openProgress = 1.0f;     // Backdrop fade [0, 1]
    float expandY = 1.0f;          // Vertical card expansion [0, 1] (leads on open)
    float expandX = 1.0f;          // Horizontal card + fan-out expansion [0, 1] (follows delayed)
    float zoomToFullY = 0.0f;      // Fullscreen vertical target expansion [0, 1] on desktop entry
    float zoomToFullX = 0.0f;      // Fullscreen horizontal target expansion [0, 1] on desktop entry
    int zoomTargetSlot = -1;       // Explicit slot expanding to fullscreen (-1 when not entering)
    float heightRatio = 0.535f;    // Matched to Figma 412/768 active card height
    float aspectRatio = 0.66f;     // Matched to Figma 272/412 card aspect
    float skewRatio = 0.267f;      // Matched to Figma 110/412 parallel slant
    float scaleDecay = 0.93f;      // Smooth perspective cascade away from focused card
    float overlapStepRatio = 0.78f;// Horizontal center-to-center step as fraction of baseW
    float accordionPartPx = 14.0f; // Gentle outward parting around active/hovered card
    float contentPadPx = 16.0f;
    bool includeNewDesktop = true;
};

inline DeckLayout ComputeDeckLayout(
    const FloatRect& viewport,
    size_t desktopCount,
    float focusedPos,
    float scrollOffsetPx = 0.0f,
    const DeckConfig& cfg = {}) {
    DeckLayout out;
    out.viewport = viewport;
    if (viewport.empty()) {
        return out;
    }

    const size_t totalCards = desktopCount + (cfg.includeNewDesktop ? 1 : 0);
    if (totalCards == 0) {
        return out;
    }

    const float s = std::clamp(cfg.uiScale, 0.75f, 3.0f);
    const float eY = std::clamp(cfg.expandY, 0.02f, 1.0f);
    const float eX = std::clamp(cfg.expandX, 0.02f, 1.0f);
    const float zY = std::clamp(cfg.zoomToFullY, 0.0f, 1.0f);
    const float zX = std::clamp(cfg.zoomToFullX, 0.0f, 1.0f);

    const float vpW = viewport.width();
    const float vpH = viewport.height();
    const float vpCenterX = viewport.left + 0.5f * vpW;
    const float vpCenterY = viewport.top + 0.485f * vpH;

    const float fullH = std::clamp(vpH * cfg.heightRatio, 150.0f * s, vpH * 0.74f);
    const float fullW = std::clamp(fullH * cfg.aspectRatio, 110.0f * s, vpW * 0.30f);
    const float fullStepX = fullW * cfg.overlapStepRatio;

    const float baseH = fullH * (0.04f + 0.96f * eY);
    const float baseW = fullW * (0.08f + 0.92f * eX);
    const float stepX = fullStepX * eX;

    const float maxSlotF = static_cast<float>(totalCards - 1);
    const float clampedFocus = std::clamp(focusedPos, 0.0f, maxSlotF);
    const float midSlot = 0.5f * maxSlotF;

    const float totalDeckSpan = fullW + fullH * cfg.skewRatio + maxSlotF * fullStepX;
    float cameraShiftX = 0.0f;
    if (totalDeckSpan <= vpW * 0.88f) {
        cameraShiftX = -0.14f * (clampedFocus - midSlot) * stepX;
    } else {
        float halfMargin = std::max(0.0f, 0.5f * (totalDeckSpan - vpW * 0.84f));
        float desiredShift = -(clampedFocus - midSlot) * fullStepX;
        cameraShiftX = std::clamp(desiredShift, -halfMargin, halfMargin) * eX;
    }
    cameraShiftX += scrollOffsetPx;

    float minX = 1e9f;
    float minY = 1e9f;
    float maxX = -1e9f;
    float maxY = -1e9f;

    const float interiorVis = std::clamp((eX - 0.30f) / 0.70f, 0.0f, 1.0f);
    const float labelVis = std::clamp((eX - 0.20f) / 0.80f, 0.0f, 1.0f) * (1.0f - std::clamp(zY * 1.4f, 0.0f, 1.0f));
    const float otherFade = 1.0f - std::clamp(zY * 1.6f, 0.0f, 1.0f);

    out.cards.reserve(totalCards);
    for (size_t i = 0; i < totalCards; ++i) {
        const float delta = static_cast<float>(i) - clampedFocus;
        const float absD = std::abs(delta);
        const float signD = (delta > 0.0001f) ? 1.0f : ((delta < -0.0001f) ? -1.0f : 0.0f);

        const float focusU = std::clamp(1.0f - absD / 0.85f, 0.0f, 1.0f);
        const float focusWeight = focusU * focusU * (3.0f - 2.0f * focusU);

        const float scale = std::max(0.62f, std::pow(cfg.scaleDecay, absD));
        const float cardH = baseH * scale;
        const float cardW = baseW * scale;
        const float skewPx = cardH * cfg.skewRatio * (0.25f + 0.75f * eX);

        const float partOffset = signD * cfg.accordionPartPx * s * eX * (1.0f - std::exp(-1.4f * absD));
        const float exitPushX = signD * 44.0f * s * zX;
        const float cardCenterX =
            vpCenterX + cameraShiftX + (static_cast<float>(i) - midSlot) * stepX + partOffset + exitPushX;

        float topY = vpCenterY - 0.5f * cardH;
        float botY = vpCenterY + 0.5f * cardH;
        float bottomLeftX = cardCenterX - 0.5f * (cardW + skewPx);
        float bottomRightX = bottomLeftX + cardW;
        float topLeftX = bottomLeftX + skewPx;
        float topRightX = bottomRightX + skewPx;

        // When entering the chosen desktop, stretch top/bottom vertically to monitor edges first (zY),
        // then sweep left/right walls & flatten slant to fill viewport (zX).
        const bool isTargetDesktop =
            (cfg.zoomTargetSlot >= 0) ? (static_cast<int>(i) == cfg.zoomTargetSlot)
                                      : ((zY > 0.0f || zX > 0.0f) && (absD < 0.45f));
        if (isTargetDesktop && (zY > 0.0f || zX > 0.0f)) {
            topY = topY + (viewport.top - topY) * zY;
            botY = botY + (viewport.bottom - botY) * zY;

            const float expandedBL = bottomLeftX + (viewport.left - bottomLeftX) * zX;
            const float expandedBR = bottomRightX + (viewport.right - bottomRightX) * zX;
            const float expandedTL = topLeftX + (viewport.left - topLeftX) * zX;
            const float expandedTR = topRightX + (viewport.right - topRightX) * zX;
            bottomLeftX = expandedBL;
            bottomRightX = expandedBR;
            topLeftX = expandedTL;
            topRightX = expandedTR;
        }

        DeckCardLayout card;
        card.slotIndex = static_cast<int>(i);
        card.isNewDesktop = cfg.includeNewDesktop && (i == desktopCount);
        card.distance = absD;
        card.focusWeight = focusWeight;
        card.scale = scale;
        card.zDepth = isTargetDesktop ? -1.0f : absD;
        card.opacity = isTargetDesktop ? 1.0f : otherFade;
        card.shadowAlpha = isTargetDesktop ? (1.0f - std::clamp(zY * 1.25f, 0.0f, 1.0f)) : otherFade;
        card.interiorAlpha = interiorVis * (isTargetDesktop ? (1.0f - zX) : otherFade);
        card.labelAlpha = labelVis * (isTargetDesktop ? 1.0f : otherFade);
        card.quad = ParallelogramQuad{
            topLeftX,
            topRightX,
            bottomRightX,
            bottomLeftX,
            topY,
            botY};

        // Axis-aligned inner safe rectangle strictly inside slanted walls
        const float pad = cfg.contentPadPx * s * scale;
        const float bodyTop = topY + 14.0f * s * scale;
        const float bodyBot = std::max(bodyTop, botY - 14.0f * s * scale);
        const float curSkew = topLeftX - bottomLeftX;
        const float curH = std::max(1.0f, botY - topY);
        if (bodyBot > bodyTop) {
            float tTop = std::clamp((bodyTop - topY) / curH, 0.0f, 1.0f);
            float tBot = std::clamp((bodyBot - topY) / curH, 0.0f, 1.0f);
            float sl = bottomLeftX + (1.0f - tTop) * curSkew + pad;
            float sr = bottomRightX + (1.0f - tBot) * curSkew - pad;
            if (sr > sl) {
                card.bodySafeRect = FloatRect{sl, bodyTop, sr, bodyBot};
            } else {
                float mid = 0.5f * (sl + sr);
                card.bodySafeRect = FloatRect{mid, bodyTop, mid, bodyBot};
            }
        }

        // Smoothly interpolated label width (eliminates jump at absD == 0.35f)
        const float labelYSlide = (1.0f - labelVis) * 8.0f * s;
        const float labelTop = botY + 14.0f * s * scale + labelYSlide;
        const float labelH = 24.0f * s;
        const float curCardW = std::max(40.0f, bottomRightX - bottomLeftX);
        const float unfocusedW = std::min(curCardW * 0.78f, std::max(68.0f * s, fullStepX * eX - 8.0f * s));
        const float focusedW = curCardW * 0.86f;
        const float smoothLabelW = unfocusedW + (focusedW - unfocusedW) * focusWeight;
        const float botMidX = 0.5f * (bottomLeftX + bottomRightX);
        card.labelRect = FloatRect{
            botMidX - 0.5f * smoothLabelW,
            labelTop,
            botMidX + 0.5f * smoothLabelW,
            labelTop + labelH};

        minX = std::min(minX, card.quad.bottomLeftX);
        minY = std::min(minY, card.quad.topY);
        maxX = std::max(maxX, card.quad.topRightX);
        maxY = std::max(maxY, card.labelRect.bottom);

        out.cards.push_back(card);
    }

    if (minX <= maxX && minY <= maxY) {
        out.deckBounds = FloatRect{minX, minY, maxX, maxY};
    }

    // Painter's order: draw furthest cards first, frontmost active card last
    std::stable_sort(out.cards.begin(), out.cards.end(), [](const DeckCardLayout& a, const DeckCardLayout& b) {
        if (a.zDepth != b.zDepth) {
            return a.zDepth > b.zDepth;
        }
        return a.slotIndex < b.slotIndex;
    });

    return out;
}

inline bool RectContainsPoint(const FloatRect& r, float px, float py) {
    return !r.empty() && px >= r.left && px <= r.right && py >= r.top && py <= r.bottom;
}

inline int HitTestDeckCards(const DeckLayout& layout, float px, float py) {
    for (auto it = layout.cards.rbegin(); it != layout.cards.rend(); ++it) {
        if (it->quad.containsPoint(px, py) || RectContainsPoint(it->labelRect, px, py)) {
            return it->slotIndex;
        }
    }
    return -1;
}

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/core/al_animator.hpp
// ---------------------------------------------------------------------------
namespace al {

enum class OverlayPhase {
    Hidden,
    Opening,
    Open,
    Closing,
    EnteringDesktop
};

// Analytical critically damped spring step (unconditionally stable, C1 smooth velocity).
inline void StepCriticallyDampedSpring(
    float& value,
    float& velocity,
    float target,
    float omega,
    float dt) {
    if (dt <= 0.0f) return;
    const float y0 = value - target;
    const float c2 = velocity + omega * y0;
    const float e = std::exp(-omega * dt);
    const float yNew = (y0 + c2 * dt) * e;
    value = target + yNew;
    velocity = c2 * e - omega * yNew;
}

// Manages staggered anisotropic entrance/exit choreography (vertical leads, horizontal follows),
// desktop-zoom exit, and critically damped horizontal slide/drag physics.
class DeckAnimator {
public:
    void SyncCount(size_t count, int targetIndex, bool snap = false) {
        maxIndex_ = (count > 0) ? static_cast<int>(count) - 1 : 0;
        targetIndex_ = std::clamp(targetIndex, 0, maxIndex_);
        if (snap || !initialized_) {
            focusedPos_ = static_cast<float>(targetIndex_);
            focusedVel_ = 0.0f;
            initialized_ = true;
        }
    }

    void SetTargetIndex(int index) {
        scrollGliding_ = false;
        scrollIdleSec_ = 0.0f;
        targetIndex_ = std::clamp(index, 0, maxIndex_);
        scrollTargetPos_ = static_cast<float>(targetIndex_);
    }

    void StepDiscreteScroll(int dir) {
        if (phase_ == OverlayPhase::Hidden || IsClosing() || maxIndex_ <= 0) {
            return;
        }
        const int base = scrollGliding_ ? static_cast<int>(std::lround(focusedPos_)) : targetIndex_;
        scrollGliding_ = false;
        scrollIdleSec_ = 0.0f;
        targetIndex_ = std::clamp(base + dir, 0, maxIndex_);
        scrollTargetPos_ = static_cast<float>(targetIndex_);
    }

    void AddScrollGlide(float deltaSlots) {
        if (phase_ == OverlayPhase::Hidden || IsClosing() || maxIndex_ <= 0) {
            return;
        }
        dragging_ = false;
        targetScrollPx_ = 0.0f;
        if (!scrollGliding_) {
            scrollTargetPos_ = focusedPos_;
        }
        scrollGliding_ = true;
        scrollIdleSec_ = 0.0f;
        scrollTargetPos_ = std::clamp(scrollTargetPos_ + deltaSlots, 0.0f, static_cast<float>(maxIndex_));
        targetIndex_ = std::clamp(static_cast<int>(std::lround(scrollTargetPos_)), 0, maxIndex_);
    }

    void SetImmediateDrag(float scrollPx, float focusedPosOverride) {
        dragging_ = true;
        scrollGliding_ = false;
        scrollIdleSec_ = 0.0f;
        scrollPx_ = scrollPx;
        scrollVel_ = 0.0f;
        targetScrollPx_ = scrollPx;
        focusedPos_ = std::clamp(focusedPosOverride, 0.0f, static_cast<float>(maxIndex_));
        focusedVel_ = 0.0f;
        scrollTargetPos_ = focusedPos_;
        targetIndex_ = std::clamp(static_cast<int>(std::lround(focusedPos_)), 0, maxIndex_);
    }

    void EndDragAndSnap(int snapIndex, float releaseVelocitySlotsPerSec = 0.0f) {
        dragging_ = false;
        scrollGliding_ = false;
        scrollIdleSec_ = 0.0f;
        targetScrollPx_ = 0.0f;
        targetIndex_ = std::clamp(snapIndex, 0, maxIndex_);
        scrollTargetPos_ = static_cast<float>(targetIndex_);
        focusedVel_ = std::clamp(releaseVelocitySlotsPerSec, -12.0f, 12.0f);
    }

    void TriggerOpen(int initialIndex, bool preserveCurrentProgress = false) {
        targetIndex_ = std::clamp(initialIndex, 0, maxIndex_);
        scrollGliding_ = false;
        scrollIdleSec_ = 0.0f;
        scrollTargetPos_ = static_cast<float>(targetIndex_);
        if (!preserveCurrentProgress || phase_ == OverlayPhase::Hidden) {
            focusedPos_ = static_cast<float>(targetIndex_);
            focusedVel_ = 0.0f;
            expandY_ = 0.04f;
            expandYVel_ = 0.0f;
            expandX_ = 0.06f;
            expandXVel_ = 0.0f;
            bgProgress_ = 0.0f;
            bgVel_ = 0.0f;
            zoomY_ = 0.0f;
            zoomYVel_ = 0.0f;
            zoomX_ = 0.0f;
            zoomXVel_ = 0.0f;
            scrollPx_ = 0.0f;
            scrollVel_ = 0.0f;
            targetScrollPx_ = 0.0f;
        }
        phaseElapsed_ = 0.0f;
        initialized_ = true;
        dragging_ = false;
        phase_ = OverlayPhase::Opening;
    }

    void TriggerClose() {
        if (phase_ == OverlayPhase::Hidden || phase_ == OverlayPhase::Closing) return;
        dragging_ = false;
        scrollGliding_ = false;
        scrollIdleSec_ = 0.0f;
        targetScrollPx_ = 0.0f;
        phaseElapsed_ = 0.0f;
        phase_ = OverlayPhase::Closing;
    }

    void TriggerEnterDesktop(int slotIndex) {
        if (phase_ == OverlayPhase::Hidden) return;
        targetIndex_ = std::clamp(slotIndex, 0, maxIndex_);
        dragging_ = false;
        scrollGliding_ = false;
        scrollIdleSec_ = 0.0f;
        scrollTargetPos_ = static_cast<float>(targetIndex_);
        targetScrollPx_ = 0.0f;
        zoomY_ = 0.0f;
        zoomYVel_ = 0.0f;
        zoomX_ = 0.0f;
        zoomXVel_ = 0.0f;
        phaseElapsed_ = 0.0f;
        phase_ = OverlayPhase::EnteringDesktop;
    }

    void ResetHidden() {
        phase_ = OverlayPhase::Hidden;
        phaseElapsed_ = 0.0f;
        expandY_ = 0.0f;
        expandYVel_ = 0.0f;
        expandX_ = 0.0f;
        expandXVel_ = 0.0f;
        bgProgress_ = 0.0f;
        bgVel_ = 0.0f;
        zoomY_ = 0.0f;
        zoomYVel_ = 0.0f;
        zoomX_ = 0.0f;
        zoomXVel_ = 0.0f;
        focusedVel_ = 0.0f;
        scrollPx_ = 0.0f;
        scrollVel_ = 0.0f;
        targetScrollPx_ = 0.0f;
        dragging_ = false;
        scrollGliding_ = false;
        scrollIdleSec_ = 0.0f;
        scrollTargetPos_ = focusedPos_;
    }

    void SetSpeedScale(float scale) {
        speedScale_ = std::clamp(scale, 0.5f, 2.0f);
    }
    float SpeedScale() const { return speedScale_; }

    // Advances springs by dtSeconds; returns true while any spring is still moving.
    bool Step(float dtSeconds) {
        dtSeconds = std::clamp(std::clamp(dtSeconds, 0.0f, 0.05f) * speedScale_, 0.0f, 0.075f);
        phaseElapsed_ += dtSeconds;

        constexpr float kSlideOmega = 20.0f;
        constexpr float kGlideOmega = 26.0f;
        constexpr float kScrollOmega = 22.0f;

        bool active = false;

        if (phase_ == OverlayPhase::Opening) {
            // Backdrop settles quickly while card expands vertically FIRST and horizontally slightly delayed
            StepCriticallyDampedSpring(bgProgress_, bgVel_, 1.0f, 38.0f, dtSeconds);
            bgProgress_ = std::clamp(bgProgress_, 0.0f, 1.0f);

            StepCriticallyDampedSpring(expandY_, expandYVel_, 1.0f, 20.0f, dtSeconds);
            expandY_ = std::clamp(expandY_, 0.0f, 1.0f);

            if (zoomY_ > 0.001f || std::abs(zoomYVel_) > 0.005f ||
                zoomX_ > 0.001f || std::abs(zoomXVel_) > 0.005f) {
                StepCriticallyDampedSpring(zoomY_, zoomYVel_, 0.0f, 24.0f, dtSeconds);
                StepCriticallyDampedSpring(zoomX_, zoomXVel_, 0.0f, 24.0f, dtSeconds);
                zoomY_ = std::clamp(zoomY_, 0.0f, 1.0f);
                zoomX_ = std::clamp(zoomX_, 0.0f, 1.0f);
                active = true;
            } else {
                zoomY_ = 0.0f;
                zoomYVel_ = 0.0f;
                zoomX_ = 0.0f;
                zoomXVel_ = 0.0f;
            }

            if (phaseElapsed_ >= 0.075f) {
                StepCriticallyDampedSpring(expandX_, expandXVel_, 1.0f, 17.0f, dtSeconds);
                expandX_ = std::clamp(expandX_, 0.0f, 1.0f);
            } else {
                active = true;
            }

            if (std::abs(1.0f - bgProgress_) > 0.002f || std::abs(bgVel_) > 0.01f ||
                std::abs(1.0f - expandY_) > 0.002f || std::abs(expandYVel_) > 0.01f ||
                std::abs(1.0f - expandX_) > 0.002f || std::abs(expandXVel_) > 0.01f ||
                active) {
                active = true;
            } else {
                bgProgress_ = 1.0f;
                bgVel_ = 0.0f;
                expandY_ = 1.0f;
                expandYVel_ = 0.0f;
                expandX_ = 1.0f;
                expandXVel_ = 0.0f;
                phase_ = OverlayPhase::Open;
            }
        } else if (phase_ == OverlayPhase::Closing) {
            // Reverse fold: horizontal tucks first, vertical follows, backdrop crossfades out cleanly
            StepCriticallyDampedSpring(expandX_, expandXVel_, 0.06f, 25.0f, dtSeconds);
            expandX_ = std::clamp(expandX_, 0.0f, 1.0f);

            if (phaseElapsed_ >= 0.040f) {
                StepCriticallyDampedSpring(expandY_, expandYVel_, 0.04f, 23.0f, dtSeconds);
                expandY_ = std::clamp(expandY_, 0.0f, 1.0f);
            } else {
                active = true;
            }

            if (phaseElapsed_ >= 0.060f) {
                StepCriticallyDampedSpring(bgProgress_, bgVel_, 0.0f, 22.0f, dtSeconds);
                bgProgress_ = std::clamp(bgProgress_, 0.0f, 1.0f);
            } else {
                active = true;
            }

            if (phaseElapsed_ >= 1.25f) {
                ResetHidden();
            } else if (bgProgress_ > 0.003f || std::abs(bgVel_) > 0.01f ||
                       expandY_ > 0.045f || std::abs(expandYVel_) > 0.01f ||
                       expandX_ > 0.065f || std::abs(expandXVel_) > 0.01f) {
                active = true;
            } else {
                ResetHidden();
            }
        } else if (phase_ == OverlayPhase::EnteringDesktop) {
            // Deliberate, legible Win+Tab-inspired expansion:
            // 1) Top & bottom stretch vertically to screen edges first (zoomY)
            // 2) Left & right walls sweep outward ~100ms delayed to fill screen width (zoomX)
            // 3) Keep overlay fully visible until horizontal expansion nearly completes, then dissolve cleanly
            StepCriticallyDampedSpring(zoomY_, zoomYVel_, 1.0f, 15.0f, dtSeconds);
            zoomY_ = std::clamp(zoomY_, 0.0f, 1.0f);

            if (phaseElapsed_ >= 0.100f) {
                StepCriticallyDampedSpring(zoomX_, zoomXVel_, 1.0f, 14.0f, dtSeconds);
                zoomX_ = std::clamp(zoomX_, 0.0f, 1.0f);
            } else {
                active = true;
            }

            if (zoomX_ >= 0.86f || phaseElapsed_ >= 0.340f) {
                StepCriticallyDampedSpring(bgProgress_, bgVel_, 0.0f, 22.0f, dtSeconds);
                bgProgress_ = std::clamp(bgProgress_, 0.0f, 1.0f);
            } else {
                active = true;
            }

            if (phaseElapsed_ >= 1.25f) {
                ResetHidden();
            } else if (bgProgress_ > 0.003f || std::abs(bgVel_) > 0.01f ||
                       std::abs(1.0f - zoomY_) > 0.005f || std::abs(1.0f - zoomX_) > 0.005f) {
                active = true;
            } else {
                ResetHidden();
            }
        }

        if (!dragging_ && phase_ != OverlayPhase::Hidden) {
            if (scrollGliding_) {
                scrollIdleSec_ += dtSeconds;
                if (scrollIdleSec_ < 0.095f) {
                    StepCriticallyDampedSpring(focusedPos_, focusedVel_, scrollTargetPos_, kGlideOmega, dtSeconds);
                    if (focusedPos_ <= 0.0f && focusedVel_ < 0.0f) {
                        focusedPos_ = 0.0f;
                        focusedVel_ = 0.0f;
                    } else if (focusedPos_ >= static_cast<float>(maxIndex_) && focusedVel_ > 0.0f) {
                        focusedPos_ = static_cast<float>(maxIndex_);
                        focusedVel_ = 0.0f;
                    } else {
                        focusedPos_ = std::clamp(focusedPos_, 0.0f, static_cast<float>(maxIndex_));
                    }
                    targetIndex_ = std::clamp(static_cast<int>(std::lround(focusedPos_)), 0, maxIndex_);
                    active = true;
                } else {
                    scrollGliding_ = false;
                    targetIndex_ = std::clamp(
                        static_cast<int>(std::lround(scrollTargetPos_ + focusedVel_ * 0.045f)),
                        0, maxIndex_);
                }
            }
            if (!scrollGliding_) {
                const float targetPos = static_cast<float>(targetIndex_);
                StepCriticallyDampedSpring(focusedPos_, focusedVel_, targetPos, kSlideOmega, dtSeconds);
                if (std::abs(targetPos - focusedPos_) > 0.001f || std::abs(focusedVel_) > 0.005f) {
                    active = true;
                } else {
                    focusedPos_ = targetPos;
                    focusedVel_ = 0.0f;
                }
            }

            StepCriticallyDampedSpring(scrollPx_, scrollVel_, targetScrollPx_, kScrollOmega, dtSeconds);
            if (std::abs(targetScrollPx_ - scrollPx_) > 0.2f || std::abs(scrollVel_) > 1.0f) {
                active = true;
            } else {
                scrollPx_ = targetScrollPx_;
                scrollVel_ = 0.0f;
            }
        }

        return active;
    }

    OverlayPhase Phase() const { return phase_; }
    bool IsClosing() const {
        return phase_ == OverlayPhase::Closing || phase_ == OverlayPhase::EnteringDesktop;
    }
    bool IsHidden() const { return phase_ == OverlayPhase::Hidden; }
    bool IsScrollGliding() const { return scrollGliding_; }
    float OpenProgress() const { return std::clamp(bgProgress_, 0.0f, 1.0f); }
    float BgProgress() const { return std::clamp(bgProgress_, 0.0f, 1.0f); }
    float ExpandY() const { return std::clamp(expandY_, 0.0f, 1.0f); }
    float ExpandX() const { return std::clamp(expandX_, 0.0f, 1.0f); }
    float ZoomY() const { return std::clamp(zoomY_, 0.0f, 1.0f); }
    float ZoomX() const { return std::clamp(zoomX_, 0.0f, 1.0f); }
    float FocusedPos() const { return focusedPos_; }
    float ScrollOffsetPx() const { return scrollPx_; }
    int TargetIndex() const { return targetIndex_; }

private:
    bool initialized_ = false;
    bool dragging_ = false;
    bool scrollGliding_ = false;
    OverlayPhase phase_ = OverlayPhase::Hidden;
    int maxIndex_ = 0;
    int targetIndex_ = 0;
    float phaseElapsed_ = 0.0f;
    float scrollIdleSec_ = 0.0f;
    float speedScale_ = 1.0f;

    float expandY_ = 0.0f;
    float expandYVel_ = 0.0f;
    float expandX_ = 0.0f;
    float expandXVel_ = 0.0f;
    float bgProgress_ = 0.0f;
    float bgVel_ = 0.0f;
    float zoomY_ = 0.0f;
    float zoomYVel_ = 0.0f;
    float zoomX_ = 0.0f;
    float zoomXVel_ = 0.0f;

    float focusedPos_ = 0.0f;
    float focusedVel_ = 0.0f;
    float scrollTargetPos_ = 0.0f;
    float scrollPx_ = 0.0f;
    float scrollVel_ = 0.0f;
    float targetScrollPx_ = 0.0f;
};

// Routes discrete notched mouse wheel detents 1-to-1 and drives continuous rate-normalized
// touchpad / horizontal scroll streams into DeckAnimator without edge wraparound.
class ScrollGlideController {
public:
    void Reset() {
        hLastMsgSec_ = -1.0;
        vLastMsgSec_ = -1.0;
        vDiscreteAccum_ = 0;
        vContinuous_ = false;
    }

    void ApplyScroll(bool isHorizontal, int rawDelta, double nowSec, DeckAnimator& anim) {
        if (rawDelta == 0) {
            return;
        }

        if (!isHorizontal) {
            const bool gapExpired = (vLastMsgSec_ < 0.0) || ((nowSec - vLastMsgSec_) > 0.18);
            if (gapExpired) {
                vDiscreteAccum_ = 0;
                vContinuous_ = false;
            }
            if ((rawDelta % 120) != 0) {
                vContinuous_ = true;
                vDiscreteAccum_ = 0;
            }

            if (vContinuous_) {
                const float clampedDt = gapExpired
                    ? 0.08f
                    : std::clamp(static_cast<float>(nowSec - vLastMsgSec_), 0.005f, 0.08f);
                vLastMsgSec_ = nowSec;
                const float maxStep = 9.5f * clampedDt;
                const float deltaSlots = std::clamp(-static_cast<float>(rawDelta) / 180.0f, -maxStep, maxStep);
                anim.AddScrollGlide(deltaSlots);
                return;
            }

            vLastMsgSec_ = nowSec;
            vDiscreteAccum_ = std::clamp(vDiscreteAccum_ + rawDelta, -240, 240);
            constexpr int kVStep = 120;
            if (vDiscreteAccum_ >= kVStep) {
                vDiscreteAccum_ -= kVStep;
                anim.StepDiscreteScroll(-1);
            } else if (vDiscreteAccum_ <= -kVStep) {
                vDiscreteAccum_ += kVStep;
                anim.StepDiscreteScroll(+1);
            }
            return;
        }

        const bool gapExpired = (hLastMsgSec_ < 0.0) || ((nowSec - hLastMsgSec_) > 0.14);
        const float clampedDt = gapExpired
            ? 0.08f
            : std::clamp(static_cast<float>(nowSec - hLastMsgSec_), 0.005f, 0.08f);
        hLastMsgSec_ = nowSec;
        const float maxStep = 9.5f * clampedDt;
        const float deltaSlots = std::clamp(static_cast<float>(rawDelta) / 180.0f, -maxStep, maxStep);
        anim.AddScrollGlide(deltaSlots);
    }

private:
    double hLastMsgSec_ = -1.0;
    double vLastMsgSec_ = -1.0;
    int vDiscreteAccum_ = 0;
    bool vContinuous_ = false;
};

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/core/al_editor_model.hpp
// ---------------------------------------------------------------------------
namespace al {

enum class EditorFocusField {
    None = 0,
    Name = 1,
    HexColor = 2
};

enum class EditorControlId {
    None = 0,
    Close = 1,
    CaptureAll = 2,
    NameInput = 3,
    SavePreset = 4,
    PresetPrev = 5,
    PresetNext = 6,

    WpInherit = 10,
    WpLively = 11,
    WpStatic = 12,
    WpBrowse = 13,
    WpSlideshow = 14,
    LivelyPrev = 20,
    LivelyNext = 21,
    LivelyTile0 = 22,
    LivelyTile1 = 23,
    LivelyTile2 = 24,
    SlideshowUseLively = 25,
    SlideshowPickFolder = 26,
    SlideshowNext = 27,

    RmInherit = 30,
    RmLayout = 31,
    RmClear = 32,
    LayoutPrev = 40,
    LayoutNext = 41,
    LayoutChip0 = 42,
    LayoutChip1 = 43,
    LayoutChip2 = 44,
    RmCapture = 48,
    RmManage = 49,

    Swatch0 = 50,
    Swatch1 = 51,
    Swatch2 = 52,
    Swatch3 = 53,
    Swatch4 = 54,
    Swatch5 = 55,
    Swatch6 = 56,
    Swatch7 = 57,
    Swatch8 = 58,
    HexInput = 60,

    Delete = 70,
    SaveAsNew = 71,
    Cancel = 72,
    Apply = 73,

    PresetItem0 = 80,
    PresetItem1 = 81,
    PresetItem2 = 82,
    PresetDelete0 = 85,
    PresetDelete1 = 86,
    PresetDelete2 = 87
};

struct EditorState {
    bool open = false;
    bool isNewPresetMode = false;
    int slotIndex = 0;
    DesktopGuid desktopId{};
    std::wstring originalDisplayName;
    std::wstring inheritPreviewPath;

    DesktopProfile draft{};
    std::wstring hexInputBuffer;
    std::uint32_t autoWallpaperAccentRgb = 0x38BDF8u;

    EditorFocusField focusField = EditorFocusField::None;
    int livelyPageOffset = 0;
    int layoutPageOffset = 0;
    int presetPageOffset = 0;
    std::wstring activePresetId;
    std::wstring statusNotice;

    bool livelyCliReady = true;
    bool livelyHasRealCli = false;
    bool livelyStorePackaged = false;
    bool rainmeterReady = true;
    bool rainmeterRunning = false;

    std::vector<LivelyWallpaperItem> livelyLibrary;
    std::vector<RainmeterLayoutInfo> rainmeterLayouts;
    std::vector<SavedSetupPreset> savedPresets;
    int detectedColorVarCount = 0;

    int slideshowItemCount = 0;
    std::wstring slideshowCurrentTitle;
    std::wstring slideshowCurrentPreviewPath;
};

struct DeckActionBarRects {
    FloatRect editBtnRect{};
    FloatRect newBtnRect{};
};

inline DeckActionBarRects ComputeDeckActionBarRects(float vpW, float vpH, float uiScale, bool hasDesktops) {
    DeckActionBarRects r;
    const float s = std::clamp(uiScale, 0.75f, 3.0f);
    const float btnH = 32.0f * s;
    const float editW = 104.0f * s;
    const float newW = 104.0f * s;
    const float gap = 10.0f * s;

    const float cx = 0.5f * vpW;
    const float bot = vpH - 24.0f * s;
    const float btnT = bot - btnH;
    if (hasDesktops) {
        const float totalW = editW + gap + newW;
        const float startX = cx - 0.5f * totalW;
        r.editBtnRect = FloatRect{startX, btnT, startX + editW, bot};
        r.newBtnRect = FloatRect{r.editBtnRect.right + gap, btnT, r.editBtnRect.right + gap + newW, bot};
    } else {
        r.newBtnRect = FloatRect{cx - 0.5f * newW, btnT, cx + 0.5f * newW, bot};
    }
    return r;
}

struct SetupEditorRects {
    static constexpr size_t kMaxLivelyTiles = 3;
    static constexpr size_t kMaxLayoutChips = 3;
    static constexpr size_t kMaxPresetRows = 3;
    static constexpr size_t kSwatchCount = 9;  // [Off], [Auto], + 7 colors

    FloatRect panelRect{};
    float headerDividerY = 0.0f;
    float footerDividerY = 0.0f;
    float sidebarDividerX = 0.0f;

    // Header
    FloatRect captureBtnRect{};
    FloatRect closeBtnRect{};

    // Left Column: Pure Preview + Underline Name + Saved Setups
    FloatRect previewCardRect{};
    FloatRect previewCaptionRect{};
    FloatRect nameInputRect{};

    FloatRect savePresetBtnRect{};
    FloatRect presetPrevBtn{};
    FloatRect presetNextBtn{};
    FloatRect presetsAreaRect{};
    std::array<FloatRect, kMaxPresetRows> presetRowRects{};
    std::array<FloatRect, kMaxPresetRows> presetDeleteRects{};

    // Right Column: Open Unboxed Section Stack
    float wpDividerY = 0.0f;
    float rmDividerY = 0.0f;

    // Section 1: Wallpaper
    FloatRect wpSectionRect{};
    FloatRect wpInheritBtn{};
    FloatRect wpLivelyBtn{};
    FloatRect wpStaticBtn{};
    FloatRect wpSlideshowBtn{};
    FloatRect wpBrowseBtn{};
    float wpTabsRuleY = 0.0f;
    FloatRect wpGalleryRect{};
    FloatRect livelyPrevBtn{};
    FloatRect livelyNextBtn{};
    std::array<FloatRect, kMaxLivelyTiles> livelyTileRects{};
    FloatRect slideshowLivelyBtn{};
    FloatRect slideshowFolderBtn{};
    FloatRect slideshowNextBtn{};

    // Section 2: Rainmeter Widgets
    FloatRect rmSectionRect{};
    FloatRect rmCaptureBtn{};
    FloatRect rmManageBtn{};
    FloatRect rmInheritBtn{};
    FloatRect rmLayoutBtn{};
    FloatRect rmClearBtn{};
    float rmTabsRuleY = 0.0f;
    FloatRect rmGalleryRect{};
    FloatRect layoutPrevBtn{};
    FloatRect layoutNextBtn{};
    std::array<FloatRect, kMaxLayoutChips> layoutChipRects{};

    // Section 3: Accent
    FloatRect accentSectionRect{};
    std::array<FloatRect, kSwatchCount> swatchRects{};
    FloatRect hexInputRect{};

    // Footer
    FloatRect deleteBtnRect{};
    FloatRect statusNoticeRect{};
    FloatRect saveAsNewBtnRect{};
    FloatRect cancelBtnRect{};
    FloatRect applyBtnRect{};
};

inline constexpr std::array<std::uint32_t, 7> kCuratedAccentPalette = {
    0xF8FAFCu,  // Crisp White
    0x38BDF8u,  // Sky Cyan
    0x3B82F6u,  // Cobalt Blue
    0x10B981u,  // Emerald
    0xF59E0Bu,  // Amber
    0xF43F5Eu,  // Rose
    0xA855F7u   // Violet
};

inline SetupEditorRects ComputeSetupEditorRects(float vpW, float vpH, float uiScale) {
    SetupEditorRects e;
    const float s = std::clamp(uiScale, 0.75f, 3.0f);
    const float panelW = std::min(vpW - 36.0f * s, 848.0f * s);
    const float panelH = std::min(vpH - 36.0f * s, 524.0f * s);
    const float left = 0.5f * (vpW - panelW);
    const float top = 0.5f * (vpH - panelH);
    e.panelRect = FloatRect{left, top, left + panelW, top + panelH};

    const float edgePad = 24.0f * s;
    const float innerL = left + edgePad;
    const float innerR = left + panelW - edgePad;

    // Header
    e.headerDividerY = top + 52.0f * s;
    const float hdrBtnH = 26.0f * s;
    const float hdrBtnY = top + 13.0f * s;
    e.closeBtnRect = FloatRect{innerR - hdrBtnH, hdrBtnY, innerR, hdrBtnY + hdrBtnH};
    e.captureBtnRect = FloatRect{e.closeBtnRect.left - 118.0f * s, hdrBtnY, e.closeBtnRect.left - 8.0f * s, hdrBtnY + hdrBtnH};

    // Footer
    e.footerDividerY = top + panelH - 54.0f * s;
    const float footBtnH = 30.0f * s;
    const float footBtnY = e.footerDividerY + 12.0f * s;
    e.deleteBtnRect = FloatRect{innerL, footBtnY, innerL + 114.0f * s, footBtnY + footBtnH};
    e.applyBtnRect = FloatRect{innerR - 114.0f * s, footBtnY, innerR, footBtnY + footBtnH};
    e.cancelBtnRect = FloatRect{e.applyBtnRect.left - 74.0f * s, footBtnY, e.applyBtnRect.left - 8.0f * s, footBtnY + footBtnH};
    e.saveAsNewBtnRect = FloatRect{e.cancelBtnRect.left - 126.0f * s, footBtnY, e.cancelBtnRect.left - 8.0f * s, footBtnY + footBtnH};
    e.statusNoticeRect = FloatRect{e.deleteBtnRect.right + 12.0f * s, footBtnY, e.saveAsNewBtnRect.left - 10.0f * s, footBtnY + footBtnH};

    // Split Editorial Layout (open whitespace + hairline vertical divider)
    const float railW = std::clamp(panelW * 0.34f, 248.0f * s, 288.0f * s);
    e.sidebarDividerX = left + railW;

    const float bodyTop = e.headerDividerY + 18.0f * s;
    const float bodyBot = e.footerDividerY - 16.0f * s;

    // Left Column: Pure Preview -> Underline Name -> Saved Setups
    const float railL = innerL;
    const float railR = e.sidebarDividerX - 20.0f * s;
    const float railInnerW = railR - railL;
    const float prevH = std::round(railInnerW * 9.0f / 16.0f);
    e.previewCardRect = FloatRect{railL, bodyTop, railR, bodyTop + prevH};
    e.previewCaptionRect = FloatRect{railL, e.previewCardRect.bottom + 5.0f * s, railR, e.previewCardRect.bottom + 20.0f * s};

    const float nameTop = e.previewCaptionRect.bottom + 20.0f * s;
    e.nameInputRect = FloatRect{railL, nameTop, railR, nameTop + 26.0f * s};

    // Saved Setups Shelf
    const float presetHdrTop = e.nameInputRect.bottom + 16.0f * s;
    const float presetHdrH = 22.0f * s;
    e.savePresetBtnRect = FloatRect{railR - 72.0f * s, presetHdrTop, railR, presetHdrTop + presetHdrH};
    const float pArrW = 18.0f * s;
    e.presetNextBtn = FloatRect{e.savePresetBtnRect.left - 4.0f * s - pArrW, presetHdrTop + 1.0f * s,
                                e.savePresetBtnRect.left - 4.0f * s, presetHdrTop + presetHdrH - 1.0f * s};
    e.presetPrevBtn = FloatRect{e.presetNextBtn.left - 3.0f * s - pArrW, presetHdrTop + 1.0f * s,
                                e.presetNextBtn.left - 3.0f * s, presetHdrTop + presetHdrH - 1.0f * s};

    const float presetListTop = presetHdrTop + presetHdrH + 6.0f * s;
    const float presetAvailH = std::max(72.0f * s, bodyBot - presetListTop);
    e.presetsAreaRect = FloatRect{railL, presetListTop, railR, bodyBot};
    const float rowGap = 3.0f * s;
    const float rowH = std::clamp(
        (presetAvailH - rowGap * static_cast<float>(SetupEditorRects::kMaxPresetRows - 1)) /
            static_cast<float>(SetupEditorRects::kMaxPresetRows),
        24.0f * s,
        34.0f * s);
    const float delW = 22.0f * s;
    for (size_t i = 0; i < SetupEditorRects::kMaxPresetRows; ++i) {
        const float rt = presetListTop + static_cast<float>(i) * (rowH + rowGap);
        e.presetRowRects[i] = FloatRect{railL, rt, railR, rt + rowH};
        e.presetDeleteRects[i] = FloatRect{railR - delW, rt, railR, rt + rowH};
    }

    // Right Column: Unboxed 3-Section Flow separated by clean hairlines
    const float rightL = e.sidebarDividerX + 22.0f * s;
    const float rightR = innerR;
    const float rightW = rightR - rightL;
    const float availH = std::max(296.0f * s, bodyBot - bodyTop);
    const float secGap = 18.0f * s;
    const float accentH = 62.0f * s;
    const float rmH = 104.0f * s;
    const float wpH = std::max(138.0f * s, availH - rmH - accentH - 2.0f * secGap);

    e.wpSectionRect = FloatRect{rightL, bodyTop, rightR, bodyTop + wpH};
    e.wpDividerY = e.wpSectionRect.bottom + 0.5f * secGap;

    e.rmSectionRect = FloatRect{rightL, e.wpSectionRect.bottom + secGap, rightR, e.wpSectionRect.bottom + secGap + rmH};
    e.rmDividerY = e.rmSectionRect.bottom + 0.5f * secGap;

    e.accentSectionRect = FloatRect{rightL, e.rmSectionRect.bottom + secGap, rightR, std::min(bodyBot, e.rmSectionRect.bottom + secGap + accentH)};

    // Section 1: Wallpaper
    const float wpHdrH = 22.0f * s;
    e.wpBrowseBtn = FloatRect{rightR - 74.0f * s, e.wpSectionRect.top, rightR, e.wpSectionRect.top + wpHdrH};

    const float wpTabsTop = e.wpSectionRect.top + 26.0f * s;
    const float tabH = 26.0f * s;
    e.wpTabsRuleY = wpTabsTop + tabH;
    const float wpTabGap = 10.0f * s;
    const float wpTabW = std::min(88.0f * s, (rightW - 3.0f * wpTabGap) / 4.0f);
    e.wpInheritBtn = FloatRect{rightL, wpTabsTop, rightL + wpTabW, e.wpTabsRuleY};
    e.wpLivelyBtn = FloatRect{e.wpInheritBtn.right + wpTabGap, wpTabsTop, e.wpInheritBtn.right + wpTabGap + wpTabW, e.wpTabsRuleY};
    e.wpStaticBtn = FloatRect{e.wpLivelyBtn.right + wpTabGap, wpTabsTop, e.wpLivelyBtn.right + wpTabGap + wpTabW, e.wpTabsRuleY};
    e.wpSlideshowBtn = FloatRect{e.wpStaticBtn.right + wpTabGap, wpTabsTop, e.wpStaticBtn.right + wpTabGap + wpTabW, e.wpTabsRuleY};

    const float wpGalTop = e.wpTabsRuleY + 10.0f * s;
    const float wpGalBot = e.wpSectionRect.bottom;
    const float wpGalH = std::max(54.0f * s, wpGalBot - wpGalTop);
    e.wpGalleryRect = FloatRect{rightL, wpGalTop, rightR, wpGalTop + wpGalH};

    const float arrowW = 20.0f * s;
    const float arrowPadY = std::max(4.0f * s, 0.5f * (wpGalH - 28.0f * s));
    e.livelyPrevBtn = FloatRect{rightL, wpGalTop + arrowPadY, rightL + arrowW, wpGalTop + wpGalH - arrowPadY};
    e.livelyNextBtn = FloatRect{rightR - arrowW, wpGalTop + arrowPadY, rightR, wpGalTop + wpGalH - arrowPadY};
    const float tilesL = e.livelyPrevBtn.right + 8.0f * s;
    const float tilesR = e.livelyNextBtn.left - 8.0f * s;
    const float tileGap = 10.0f * s;
    const float tileW = (tilesR - tilesL - tileGap * (SetupEditorRects::kMaxLivelyTiles - 1)) /
                        static_cast<float>(SetupEditorRects::kMaxLivelyTiles);
    for (size_t i = 0; i < SetupEditorRects::kMaxLivelyTiles; ++i) {
        const float tl = tilesL + static_cast<float>(i) * (tileW + tileGap);
        e.livelyTileRects[i] = FloatRect{tl, wpGalTop, tl + tileW, wpGalTop + wpGalH};
    }

    const float ssBtnH = 26.0f * s;
    const float ssBtnBot = wpGalBot - 2.0f * s;
    const float ssBtnTop = ssBtnBot - ssBtnH;
    const float ssGap = 8.0f * s;
    const float ssBtnW = std::min(138.0f * s, (rightW - 2.0f * ssGap) / 3.0f);
    e.slideshowLivelyBtn = FloatRect{rightL, ssBtnTop, rightL + ssBtnW, ssBtnBot};
    e.slideshowFolderBtn = FloatRect{e.slideshowLivelyBtn.right + ssGap, ssBtnTop,
                                     e.slideshowLivelyBtn.right + ssGap + ssBtnW, ssBtnBot};
    e.slideshowNextBtn = FloatRect{e.slideshowFolderBtn.right + ssGap, ssBtnTop,
                                   e.slideshowFolderBtn.right + ssGap + ssBtnW, ssBtnBot};

    // Section 2: Widgets
    e.rmManageBtn = FloatRect{rightR - 74.0f * s, e.rmSectionRect.top, rightR, e.rmSectionRect.top + wpHdrH};
    e.rmCaptureBtn = FloatRect{e.rmManageBtn.left - 88.0f * s, e.rmSectionRect.top, e.rmManageBtn.left - 8.0f * s, e.rmSectionRect.top + wpHdrH};

    const float rmTabsTop = e.rmSectionRect.top + 26.0f * s;
    e.rmTabsRuleY = rmTabsTop + tabH;
    const float rmTabW1 = std::min(108.0f * s, rightW * 0.30f);
    const float rmTabW2 = std::min(108.0f * s, rightW * 0.30f);
    const float rmTabW3 = std::min(88.0f * s, rightW * 0.25f);
    e.rmInheritBtn = FloatRect{rightL, rmTabsTop, rightL + rmTabW1, e.rmTabsRuleY};
    e.rmLayoutBtn = FloatRect{e.rmInheritBtn.right + 14.0f * s, rmTabsTop, e.rmInheritBtn.right + 14.0f * s + rmTabW2, e.rmTabsRuleY};
    e.rmClearBtn = FloatRect{e.rmLayoutBtn.right + 14.0f * s, rmTabsTop, e.rmLayoutBtn.right + 14.0f * s + rmTabW3, e.rmTabsRuleY};

    const float rmGalTop = e.rmTabsRuleY + 10.0f * s;
    const float rmGalH = std::max(28.0f * s, e.rmSectionRect.bottom - rmGalTop);
    e.rmGalleryRect = FloatRect{rightL, rmGalTop, rightR, rmGalTop + rmGalH};
    e.layoutPrevBtn = FloatRect{rightL, rmGalTop + 2.0f * s, rightL + arrowW, rmGalTop + rmGalH - 2.0f * s};
    e.layoutNextBtn = FloatRect{rightR - arrowW, rmGalTop + 2.0f * s, rightR, rmGalTop + rmGalH - 2.0f * s};
    const float chipsL = e.layoutPrevBtn.right + 8.0f * s;
    const float chipsR = e.layoutNextBtn.left - 8.0f * s;
    const float chipGap = 8.0f * s;
    const float chipW = (chipsR - chipsL - chipGap * (SetupEditorRects::kMaxLayoutChips - 1)) /
                        static_cast<float>(SetupEditorRects::kMaxLayoutChips);
    for (size_t i = 0; i < SetupEditorRects::kMaxLayoutChips; ++i) {
        const float cl = chipsL + static_cast<float>(i) * (chipW + chipGap);
        e.layoutChipRects[i] = FloatRect{cl, rmGalTop, cl + chipW, rmGalTop + rmGalH};
    }

    // Section 3: Accent
    const float colRowTop = e.accentSectionRect.top + 28.0f * s;
    const float hexW = 98.0f * s;
    const float hexH = 26.0f * s;
    e.hexInputRect = FloatRect{rightR - hexW, colRowTop, rightR, colRowTop + hexH};

    const float swAvailW = e.hexInputRect.left - 16.0f * s - rightL;
    const float swSz = std::min(26.0f * s, swAvailW / static_cast<float>(SetupEditorRects::kSwatchCount));
    const float swGap = std::max(3.0f * s, (swAvailW - swSz * SetupEditorRects::kSwatchCount) /
                                             static_cast<float>(SetupEditorRects::kSwatchCount - 1));
    const float swY = colRowTop + 0.5f * (hexH - swSz);
    for (size_t i = 0; i < SetupEditorRects::kSwatchCount; ++i) {
        const float sl = rightL + static_cast<float>(i) * (swSz + swGap);
        e.swatchRects[i] = FloatRect{sl, swY, sl + swSz, swY + swSz};
    }

    return e;
}

inline EditorControlId HitTestEditorControl(
    const SetupEditorRects& r,
    const EditorState& ed,
    size_t desktopCount,
    float px,
    float py) {
    if (!RectContainsPoint(r.panelRect, px, py)) return EditorControlId::None;
    if (RectContainsPoint(r.closeBtnRect, px, py)) return EditorControlId::Close;
    if (RectContainsPoint(r.captureBtnRect, px, py)) return EditorControlId::CaptureAll;
    if (RectContainsPoint(r.nameInputRect, px, py)) return EditorControlId::NameInput;

    if (RectContainsPoint(r.savePresetBtnRect, px, py)) return EditorControlId::SavePreset;
    if (!ed.savedPresets.empty()) {
        if (ed.savedPresets.size() > SetupEditorRects::kMaxPresetRows) {
            if (RectContainsPoint(r.presetPrevBtn, px, py)) return EditorControlId::PresetPrev;
            if (RectContainsPoint(r.presetNextBtn, px, py)) return EditorControlId::PresetNext;
        }
        for (size_t i = 0; i < SetupEditorRects::kMaxPresetRows; ++i) {
            const size_t idx = static_cast<size_t>(std::max(0, ed.presetPageOffset)) + i;
            if (idx < ed.savedPresets.size()) {
                if (RectContainsPoint(r.presetDeleteRects[i], px, py)) {
                    return static_cast<EditorControlId>(static_cast<int>(EditorControlId::PresetDelete0) + static_cast<int>(i));
                }
                if (RectContainsPoint(r.presetRowRects[i], px, py)) {
                    return static_cast<EditorControlId>(static_cast<int>(EditorControlId::PresetItem0) + static_cast<int>(i));
                }
            }
        }
    }

    if (RectContainsPoint(r.rmCaptureBtn, px, py)) return EditorControlId::RmCapture;
    if (RectContainsPoint(r.rmManageBtn, px, py)) return EditorControlId::RmManage;

    if (RectContainsPoint(r.wpInheritBtn, px, py)) return EditorControlId::WpInherit;
    if (RectContainsPoint(r.wpLivelyBtn, px, py)) return EditorControlId::WpLively;
    if (RectContainsPoint(r.wpStaticBtn, px, py)) return EditorControlId::WpStatic;
    if (RectContainsPoint(r.wpSlideshowBtn, px, py)) return EditorControlId::WpSlideshow;
    if (RectContainsPoint(r.wpBrowseBtn, px, py)) return EditorControlId::WpBrowse;

    if (ed.draft.wallpaperKind == WallpaperKind::Lively && !ed.livelyLibrary.empty()) {
        if (RectContainsPoint(r.livelyPrevBtn, px, py)) return EditorControlId::LivelyPrev;
        if (RectContainsPoint(r.livelyNextBtn, px, py)) return EditorControlId::LivelyNext;
        for (size_t i = 0; i < SetupEditorRects::kMaxLivelyTiles; ++i) {
            const size_t idx = static_cast<size_t>(std::max(0, ed.livelyPageOffset)) + i;
            if (idx < ed.livelyLibrary.size() && RectContainsPoint(r.livelyTileRects[i], px, py)) {
                return static_cast<EditorControlId>(static_cast<int>(EditorControlId::LivelyTile0) + static_cast<int>(i));
            }
        }
    } else if (ed.draft.wallpaperKind == WallpaperKind::Slideshow) {
        if (RectContainsPoint(r.slideshowLivelyBtn, px, py)) return EditorControlId::SlideshowUseLively;
        if (RectContainsPoint(r.slideshowFolderBtn, px, py)) return EditorControlId::SlideshowPickFolder;
        if (RectContainsPoint(r.slideshowNextBtn, px, py)) return EditorControlId::SlideshowNext;
    } else if ((ed.draft.wallpaperKind == WallpaperKind::Static || ed.draft.wallpaperKind == WallpaperKind::Lively) &&
               RectContainsPoint(r.wpGalleryRect, px, py)) {
        return EditorControlId::WpBrowse;
    }

    if (RectContainsPoint(r.rmInheritBtn, px, py)) return EditorControlId::RmInherit;
    if (RectContainsPoint(r.rmLayoutBtn, px, py)) return EditorControlId::RmLayout;
    if (RectContainsPoint(r.rmClearBtn, px, py)) return EditorControlId::RmClear;

    if (ed.draft.rainmeterMode == RainmeterMode::Layout && !ed.rainmeterLayouts.empty()) {
        if (RectContainsPoint(r.layoutPrevBtn, px, py)) return EditorControlId::LayoutPrev;
        if (RectContainsPoint(r.layoutNextBtn, px, py)) return EditorControlId::LayoutNext;
        for (size_t i = 0; i < SetupEditorRects::kMaxLayoutChips; ++i) {
            const size_t idx = static_cast<size_t>(std::max(0, ed.layoutPageOffset)) + i;
            if (idx < ed.rainmeterLayouts.size() && RectContainsPoint(r.layoutChipRects[i], px, py)) {
                return static_cast<EditorControlId>(static_cast<int>(EditorControlId::LayoutChip0) + static_cast<int>(i));
            }
        }
    }

    for (size_t i = 0; i < SetupEditorRects::kSwatchCount; ++i) {
        if (RectContainsPoint(r.swatchRects[i], px, py)) {
            return static_cast<EditorControlId>(static_cast<int>(EditorControlId::Swatch0) + static_cast<int>(i));
        }
    }
    if (RectContainsPoint(r.hexInputRect, px, py)) return EditorControlId::HexInput;

    if (!ed.isNewPresetMode && desktopCount > 1 && RectContainsPoint(r.deleteBtnRect, px, py)) return EditorControlId::Delete;
    if (RectContainsPoint(r.saveAsNewBtnRect, px, py)) return EditorControlId::SaveAsNew;
    if (RectContainsPoint(r.cancelBtnRect, px, py)) return EditorControlId::Cancel;
    if (RectContainsPoint(r.applyBtnRect, px, py)) return EditorControlId::Apply;

    return EditorControlId::None;
}

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/platform/al_win_env.hpp
// ---------------------------------------------------------------------------
namespace al {

template <typename Fn>
inline Fn LoadProcDynamic(const wchar_t* dllName, const char* procName) {
    HMODULE mod = GetModuleHandleW(dllName);
    if (!mod) {
        mod = LoadLibraryW(dllName);
    }
    if (!mod) {
        return nullptr;
    }
    return reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(mod, procName)));
}


struct OsBuildDetails {
    DWORD major = 0;
    DWORD minor = 0;
    DWORD build = 0;
    DWORD ubr = 0;
    bool ubrOk = false;
    std::wstring displayVersion;
    std::wstring editionId;
    std::wstring arch;

    std::wstring Summary() const {
        wchar_t buf[160]{};
        std::swprintf(
            buf, 160,
            L"Windows %lu.%lu Build %lu.%lu (%ls / %ls / %ls)",
            static_cast<unsigned long>(major),
            static_cast<unsigned long>(minor),
            static_cast<unsigned long>(build),
            static_cast<unsigned long>(ubr),
            displayVersion.empty() ? L"?" : displayVersion.c_str(),
            editionId.empty() ? L"?" : editionId.c_str(),
            arch.empty() ? L"?" : arch.c_str());
        return buf;
    }
};

inline std::wstring ReadRegString(HKEY root, const wchar_t* subkey, const wchar_t* valueName, REGSAM extraFlags = 0) {
    HKEY hk = nullptr;
    if (RegOpenKeyExW(root, subkey, 0, KEY_READ | extraFlags, &hk) != ERROR_SUCCESS) {
        return L"";
    }
    DWORD type = 0;
    DWORD cb = 0;
    std::wstring out;
    if (RegQueryValueExW(hk, valueName, nullptr, &type, nullptr, &cb) == ERROR_SUCCESS &&
        (type == REG_SZ || type == REG_EXPAND_SZ) && cb >= sizeof(wchar_t)) {
        out.resize(cb / sizeof(wchar_t));
        if (RegQueryValueExW(hk, valueName, nullptr, &type,
                             reinterpret_cast<LPBYTE>(out.data()), &cb) == ERROR_SUCCESS) {
            while (!out.empty() && out.back() == L'\0') {
                out.pop_back();
            }
        } else {
            out.clear();
        }
    }
    RegCloseKey(hk);
    return out;
}

inline bool ReadRegDword(HKEY root, const wchar_t* subkey, const wchar_t* valueName, DWORD& outVal, REGSAM extraFlags = 0) {
    HKEY hk = nullptr;
    if (RegOpenKeyExW(root, subkey, 0, KEY_READ | extraFlags, &hk) != ERROR_SUCCESS) {
        return false;
    }
    DWORD type = 0;
    DWORD cb = sizeof(DWORD);
    DWORD val = 0;
    bool ok = (RegQueryValueExW(hk, valueName, nullptr, &type,
                                reinterpret_cast<LPBYTE>(&val), &cb) == ERROR_SUCCESS &&
               type == REG_DWORD);
    RegCloseKey(hk);
    if (ok) outVal = val;
    return ok;
}

inline OsBuildDetails QueryOsBuildDetails() {
    OsBuildDetails d;
    struct RtlOsVer {
        DWORD dwOSVersionInfoSize;
        DWORD dwMajorVersion;
        DWORD dwMinorVersion;
        DWORD dwBuildNumber;
        DWORD dwPlatformId;
        WCHAR szCSDVersion[128];
    };
    using RtlGetVerFn = LONG(WINAPI*)(RtlOsVer*);
    auto pRtl = LoadProcDynamic<RtlGetVerFn>(L"ntdll.dll", "RtlGetVersion");
    if (pRtl) {
        RtlOsVer v{};
        v.dwOSVersionInfoSize = sizeof(v);
        if (pRtl(&v) == 0) {
            d.major = v.dwMajorVersion;
            d.minor = v.dwMinorVersion;
            d.build = v.dwBuildNumber;
        }
    }
    const wchar_t* cv = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
    DWORD ubr = 0;
    if (ReadRegDword(HKEY_LOCAL_MACHINE, cv, L"UBR", ubr, KEY_WOW64_64KEY)) {
        d.ubr = ubr;
        d.ubrOk = true;
    }
    d.displayVersion = ReadRegString(HKEY_LOCAL_MACHINE, cv, L"DisplayVersion", KEY_WOW64_64KEY);
    d.editionId = ReadRegString(HKEY_LOCAL_MACHINE, cv, L"EditionID", KEY_WOW64_64KEY);
    SYSTEM_INFO si{};
    GetNativeSystemInfo(&si);
    switch (si.wProcessorArchitecture) {
        case PROCESSOR_ARCHITECTURE_AMD64: d.arch = L"x64"; break;
        case PROCESSOR_ARCHITECTURE_ARM64: d.arch = L"ARM64"; break;
        case PROCESSOR_ARCHITECTURE_INTEL: d.arch = L"x86"; break;
        default: d.arch = L"Unknown"; break;
    }
    return d;
}


namespace detail {

using GetDpiForMonitorFn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);


}  // namespace detail


inline UINT QueryMonitorDpi(HMONITOR hmon) {
    auto pGetDpi = LoadProcDynamic<detail::GetDpiForMonitorFn>(L"shcore.dll", "GetDpiForMonitor");
    if (pGetDpi && hmon) {
        UINT dx = 96;
        UINT dy = 96;
        if (SUCCEEDED(pGetDpi(hmon, 0, &dx, &dy)) && dx > 0) {
            return dx;
        }
    }
    return 96;
}

struct FullscreenProbeResult {
    bool suppressed = false;
    int qunsState = -1;
    bool foregroundCoversMonitor = false;
    HWND foregroundHwnd = nullptr;
    std::wstring reason;
};

inline FullscreenProbeResult CheckFullscreenSuppression(HWND ignoreOwnHwnd = nullptr) {
    FullscreenProbeResult out;
    using QueryStateFn = HRESULT(WINAPI*)(int*);
    auto pQuns = LoadProcDynamic<QueryStateFn>(L"shell32.dll", "SHQueryUserNotificationState");
    if (pQuns) {
        int q = 0;
        if (SUCCEEDED(pQuns(&q))) {
            out.qunsState = q;
            // 3 = QUNS_RUNNING_D3D_FULL_SCREEN, 4 = QUNS_PRESENTATION_MODE
            if (q == 3) {
                out.suppressed = true;
                out.reason = L"QUNS_RUNNING_D3D_FULL_SCREEN";
                return out;
            }
            if (q == 4) {
                out.suppressed = true;
                out.reason = L"QUNS_PRESENTATION_MODE";
                return out;
            }
        }
    }

    HWND fg = GetForegroundWindow();
    out.foregroundHwnd = fg;
    if (fg && fg != ignoreOwnHwnd && IsWindowVisible(fg) && !IsIconic(fg)) {
        wchar_t cls[128]{};
        GetClassNameW(fg, cls, 128);
        if (_wcsicmp(cls, L"Progman") != 0 &&
            _wcsicmp(cls, L"WorkerW") != 0 &&
            _wcsicmp(cls, L"Shell_TrayWnd") != 0 &&
            _wcsicmp(cls, L"Shell_SecondaryTrayWnd") != 0) {
            RECT wr{};
            HMONITOR hm = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (GetWindowRect(fg, &wr) && hm && GetMonitorInfoW(hm, &mi)) {
                PixelRect pWin{wr.left, wr.top, wr.right, wr.bottom};
                PixelRect pMon{mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right, mi.rcMonitor.bottom};
                LONG_PTR style = GetWindowLongPtrW(fg, GWL_STYLE);
                bool hasCaption = (style & WS_CAPTION) == WS_CAPTION;
                if (!hasCaption && IsWindowCoveringMonitor(pWin, pMon, 2)) {
                    out.foregroundCoversMonitor = true;
                    out.suppressed = true;
                    out.reason = L"BORDERLESS_FULLSCREEN_FOREGROUND";
                    return out;
                }
            }
        }
    }
    out.reason = L"ALLOWED";
    return out;
}

inline bool CheckExplorerResponsive(DWORD timeoutMs = 500) {
    HWND shellWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!shellWnd) {
        shellWnd = FindWindowW(L"Progman", nullptr);
    }
    if (!shellWnd) {
        return false;
    }
    DWORD_PTR res = 0;
    return SendMessageTimeoutW(shellWnd, WM_NULL, 0, 0,
                               SMTO_ABORTIFHUNG | SMTO_BLOCK, timeoutMs, &res) != 0;
}

inline double QueryWorkingSetMb() {
    PROCESS_MEMORY_COUNTERS pmc{};
    pmc.cb = sizeof(pmc);
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return static_cast<double>(pmc.WorkingSetSize) / (1024.0 * 1024.0);
    }
    return 0.0;
}

inline std::wstring GetUserSidStringW() {
    HANDLE tok = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok)) {
        return L"";
    }
    DWORD needed = 0;
    GetTokenInformation(tok, TokenUser, nullptr, 0, &needed);
    std::wstring sidStr;
    if (needed > 0) {
        std::vector<BYTE> buf(needed);
        if (GetTokenInformation(tok, TokenUser, buf.data(), needed, &needed)) {
            const TOKEN_USER* tu = reinterpret_cast<const TOKEN_USER*>(buf.data());
            LPWSTR pSid = nullptr;
            if (tu && tu->User.Sid && ConvertSidToStringSidW(tu->User.Sid, &pSid) && pSid) {
                sidStr = pSid;
                LocalFree(pSid);
            }
        }
    }
    CloseHandle(tok);
    return sidStr;
}

inline std::wstring GetModDataRootDir() {
    static std::once_flag s_once;
    static wchar_t s_cachedDir[1024]{};
    std::call_once(s_once, []() {
        auto trimSlash = [](std::wstring p) {
            while (p.size() > 3 && (p.back() == L'\\' || p.back() == L'/')) {
                p.pop_back();
            }
            return p;
        };
        auto createTreeAndVerifyWritable = [](const std::wstring& dir) -> bool {
            if (dir.empty()) return false;
            auto isDir = [](const std::wstring& p) -> bool {
                DWORD a = GetFileAttributesW(p.c_str());
                return (a != INVALID_FILE_ATTRIBUTES) && ((a & FILE_ATTRIBUTE_DIRECTORY) != 0);
            };
            auto mkRec = [&](auto& self, const std::wstring& target) -> bool {
                if (isDir(target)) return true;
                size_t sl = target.find_last_of(L"\\/");
                if (sl != std::wstring::npos && sl > 2) {
                    self(self, target.substr(0, sl));
                }
                CreateDirectoryW(target.c_str(), nullptr);
                return isDir(target);
            };
            if (!mkRec(mkRec, dir)) {
                return false;
            }
            const std::wstring probe = dir + L"\\.__sd_write_probe_" +
                                       std::to_wstring(static_cast<unsigned long>(GetCurrentProcessId())) +
                                       L"_" + std::to_wstring(static_cast<unsigned long>(GetCurrentThreadId()));
            HANDLE h = CreateFileW(
                probe.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                nullptr, CREATE_ALWAYS,
                FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr);
            if (h == INVALID_HANDLE_VALUE) {
                return false;
            }
            CloseHandle(h);
            return true;
        };

        std::wstring resolved;
        wchar_t storageBuf[MAX_PATH * 2]{};
        const size_t nStorage = Wh_GetModStoragePath(storageBuf, ARRAYSIZE(storageBuf));
        if (nStorage > 0 && nStorage < ARRAYSIZE(storageBuf)) {
            const std::wstring base = trimSlash(storageBuf);
            const std::wstring sid = GetUserSidStringW();
            if (!sid.empty()) {
                const std::wstring perUser = base + L"\\" + sid;
                if (createTreeAndVerifyWritable(perUser)) {
                    resolved = perUser;
                }
            }
            if (resolved.empty() && createTreeAndVerifyWritable(base)) {
                resolved = base;
            }
        }
        if (resolved.empty()) {
            Wh_Log(L"[WARN] SceneDeck: Wh_GetModStoragePath unavailable or unwritable");
        }
        if (!resolved.empty() && resolved.size() < ARRAYSIZE(s_cachedDir)) {
            std::wmemcpy(s_cachedDir, resolved.c_str(), resolved.size());
            s_cachedDir[resolved.size()] = L'\0';
        }
    });
    return std::wstring(s_cachedDir);
}

inline std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()),
                                     nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(static_cast<size_t>(needed), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()),
                        out.data(), needed, nullptr, nullptr);
    return out;
}

inline DesktopGuid ToDesktopGuid(const GUID& g) {
    DesktopGuid out;
    out.data1 = static_cast<std::uint32_t>(g.Data1);
    out.data2 = static_cast<std::uint16_t>(g.Data2);
    out.data3 = static_cast<std::uint16_t>(g.Data3);
    for (int i = 0; i < 8; ++i) {
        out.data4[i] = static_cast<std::uint8_t>(g.Data4[i]);
    }
    return out;
}

inline GUID ToWinGuid(const DesktopGuid& g) {
    GUID out{};
    out.Data1 = static_cast<unsigned long>(g.data1);
    out.Data2 = static_cast<unsigned short>(g.data2);
    out.Data3 = static_cast<unsigned short>(g.data3);
    for (int i = 0; i < 8; ++i) {
        out.Data4[i] = static_cast<unsigned char>(g.data4[i]);
    }
    return out;
}


class AppLogger {
public:

    void Write(const wchar_t* level, const std::wstring& msg) {
        Wh_Log(L"[%ls] %ls", level ? level : L"INFO", msg.c_str());
    }

};

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/platform/al_vd_service.hpp
// ---------------------------------------------------------------------------
namespace al {

template <typename T>
class ComPtr {
public:
    ComPtr() = default;
    ~ComPtr() { reset(); }
    ComPtr(const ComPtr& o) : ptr_(o.ptr_) {
        if (ptr_) ptr_->AddRef();
    }
    ComPtr(ComPtr&& o) noexcept : ptr_(o.ptr_) { o.ptr_ = nullptr; }
    ComPtr& operator=(const ComPtr& o) {
        if (this != &o) {
            reset();
            ptr_ = o.ptr_;
            if (ptr_) ptr_->AddRef();
        }
        return *this;
    }
    ComPtr& operator=(ComPtr&& o) noexcept {
        if (this != &o) {
            reset();
            ptr_ = o.ptr_;
            o.ptr_ = nullptr;
        }
        return *this;
    }

    T* get() const { return ptr_; }
    T* operator->() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }
    T** put() {
        reset();
        return &ptr_;
    }
    void attach(T* p) {
        reset();
        ptr_ = p;
    }
    void reset() {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
    }

private:
    T* ptr_ = nullptr;
};

class HStringApi {
public:
    HStringApi() {
        HMODULE mod = GetModuleHandleW(L"combase.dll");
        if (!mod) mod = LoadLibraryW(L"combase.dll");
        if (!mod) mod = LoadLibraryW(L"api-ms-win-core-winrt-string-l1-1-0.dll");
        if (mod) {
            create_ = reinterpret_cast<CreateFn>(reinterpret_cast<void*>(GetProcAddress(mod, "WindowsCreateString")));
            del_ = reinterpret_cast<DeleteFn>(reinterpret_cast<void*>(GetProcAddress(mod, "WindowsDeleteString")));
            buf_ = reinterpret_cast<BufFn>(reinterpret_cast<void*>(GetProcAddress(mod, "WindowsGetStringRawBuffer")));
        }
    }

    bool ok() const { return create_ && del_ && buf_; }

    HSTRING Create(const std::wstring& s) const {
        if (!create_) return nullptr;
        HSTRING hs = nullptr;
        if (FAILED(create_(s.c_str(), static_cast<UINT32>(s.size()), &hs))) {
            return nullptr;
        }
        return hs;
    }

    std::wstring ToWString(HSTRING hs) const {
        if (!hs || !buf_) return L"";
        UINT32 len = 0;
        PCWSTR raw = buf_(hs, &len);
        return raw ? std::wstring(raw, len) : std::wstring{};
    }

    void Delete(HSTRING hs) const {
        if (hs && del_) del_(hs);
    }

private:
    using CreateFn = HRESULT(WINAPI*)(PCWSTR, UINT32, HSTRING*);
    using DeleteFn = HRESULT(WINAPI*)(HSTRING);
    using BufFn = PCWSTR(WINAPI*)(HSTRING, UINT32*);
    CreateFn create_ = nullptr;
    DeleteFn del_ = nullptr;
    BufFn buf_ = nullptr;
};

// Windows 11 Virtual Desktop COM contracts (strictly gated by OS build & UBR).
struct IApplicationViewAl : public IInspectable {};

struct IVirtualDesktopAl : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsViewVisible(IApplicationViewAl* view, BOOL* pfVisible) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetId(GUID* pGuid) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetName(HSTRING* pName) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWallpaperPath(HSTRING* pPath) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsRemote(BOOL* pfRemote) = 0;
};

// Windows 11 22H2/23H2 (22621.3085+ / 22631.3085+) and 24H2 (< 26100.2605): no SwitchDesktopAndMoveForegroundView.
struct IVirtualDesktopManagerInternal22631Al : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(UINT* pCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveViewToDesktop(IApplicationViewAl* view, IVirtualDesktopAl* desktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE CanViewMoveDesktops(IApplicationViewAl* view, BOOL* pfCan) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentDesktop(IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktops(IObjectArray** ppDesktops) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAdjacentDesktop(IVirtualDesktopAl* from, UINT direction, IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktop(IVirtualDesktopAl* desktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateDesktop(IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveDesktop(IVirtualDesktopAl* desktop, UINT nIndex) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveDesktop(IVirtualDesktopAl* desktop, IVirtualDesktopAl* fallback) = 0;
    virtual HRESULT STDMETHODCALLTYPE FindDesktop(const GUID* pGuid, IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktopSwitchIncludeExcludeViews(IVirtualDesktopAl* desktop, IObjectArray** ppInc, IObjectArray** ppExc) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDesktopName(IVirtualDesktopAl* desktop, HSTRING name) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDesktopWallpaper(IVirtualDesktopAl* desktop, HSTRING path) = 0;
    virtual HRESULT STDMETHODCALLTYPE UpdateWallpaperPathForAllDesktops(HSTRING path) = 0;
    virtual HRESULT STDMETHODCALLTYPE CopyDesktopState(IApplicationViewAl* pView0, IApplicationViewAl* pView1) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateRemoteDesktop(HSTRING path, IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchRemoteDesktop(IVirtualDesktopAl* desktop, void* switchType) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktopWithAnimation(IVirtualDesktopAl* desktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetLastActiveDesktop(IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE WaitForAnimationToComplete() = 0;
};

// Windows 11 24H2 (26100.2605+) and 25H2 (26200): includes SwitchDesktopAndMoveForegroundView at slot 7.
struct IVirtualDesktopManagerInternal26100Al : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(UINT* pCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveViewToDesktop(IApplicationViewAl* view, IVirtualDesktopAl* desktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE CanViewMoveDesktops(IApplicationViewAl* view, BOOL* pfCan) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentDesktop(IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktops(IObjectArray** ppDesktops) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAdjacentDesktop(IVirtualDesktopAl* from, UINT direction, IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktop(IVirtualDesktopAl* desktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktopAndMoveForegroundView(IVirtualDesktopAl* desktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateDesktop(IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveDesktop(IVirtualDesktopAl* desktop, UINT nIndex) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveDesktop(IVirtualDesktopAl* desktop, IVirtualDesktopAl* fallback) = 0;
    virtual HRESULT STDMETHODCALLTYPE FindDesktop(const GUID* pGuid, IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktopSwitchIncludeExcludeViews(IVirtualDesktopAl* desktop, IObjectArray** ppInc, IObjectArray** ppExc) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDesktopName(IVirtualDesktopAl* desktop, HSTRING name) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDesktopWallpaper(IVirtualDesktopAl* desktop, HSTRING path) = 0;
    virtual HRESULT STDMETHODCALLTYPE UpdateWallpaperPathForAllDesktops(HSTRING path) = 0;
    virtual HRESULT STDMETHODCALLTYPE CopyDesktopState(IApplicationViewAl* pView0, IApplicationViewAl* pView1) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateRemoteDesktop(HSTRING path, IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchRemoteDesktop(IVirtualDesktopAl* desktop, void* switchType) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktopWithAnimation(IVirtualDesktopAl* desktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetLastActiveDesktop(IVirtualDesktopAl** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE WaitForAnimationToComplete() = 0;
};

struct IVirtualDesktopNotificationAl : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopCreated(IVirtualDesktopAl* desktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyBegin(IVirtualDesktopAl* destroyed, IVirtualDesktopAl* fallback) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyFailed(IVirtualDesktopAl* destroyed, IVirtualDesktopAl* fallback) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyed(IVirtualDesktopAl* destroyed, IVirtualDesktopAl* fallback) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopMoved(IVirtualDesktopAl* desktop, INT64 oldIdx, INT64 newIdx) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopNameChanged(IVirtualDesktopAl* desktop, HSTRING name) = 0;
    virtual HRESULT STDMETHODCALLTYPE ViewVirtualDesktopChanged(IApplicationViewAl* view) = 0;
    virtual HRESULT STDMETHODCALLTYPE CurrentVirtualDesktopChanged(IVirtualDesktopAl* oldD, IVirtualDesktopAl* newD) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopWallpaperChanged(IVirtualDesktopAl* desktop, HSTRING path) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopSwitched(IVirtualDesktopAl* desktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoteVirtualDesktopConnected(IVirtualDesktopAl* desktop) = 0;
};

struct IVirtualDesktopNotificationServiceAl : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Register(IVirtualDesktopNotificationAl* pNotification, DWORD* pdwCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE Unregister(DWORD dwCookie) = 0;
};

inline constexpr CLSID kClsidImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
inline constexpr GUID kSidVirtualDesktopManagerInternal = {
    0xC5E0CDCA, 0x7B6E, 0x41B2, {0x9F, 0xC4, 0xD9, 0x39, 0x75, 0xCC, 0x46, 0x7B}};
inline constexpr GUID kSidVirtualDesktopNotificationService = {
    0xA501FDEC, 0x4A09, 0x464C, {0xAE, 0x4E, 0x1B, 0x9C, 0x21, 0xB8, 0x49, 0x18}};
inline constexpr CLSID kClsidVirtualDesktopManager = {
    0xAA509086, 0x5CA9, 0x4C25, {0x8F, 0x95, 0x58, 0x9D, 0x3C, 0x07, 0xB4, 0x8A}};

inline constexpr IID kIidIVirtualDesktop26100 = {
    0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}};
inline constexpr IID kIidIVirtualDesktopManagerInternal26100 = {
    0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}};
inline constexpr IID kIidIVirtualDesktopNotification26100 = {
    0xB9E5E94D, 0x233E, 0x49AB, {0xAF, 0x5C, 0x2B, 0x45, 0x41, 0xC3, 0xAA, 0xDE}};
inline constexpr IID kIidIVirtualDesktopNotificationService = {
    0x0CD45E71, 0xD927, 0x4F15, {0x8B, 0x0A, 0x8F, 0xEF, 0x52, 0x53, 0x37, 0xBF}};
inline constexpr IID kIidIVirtualDesktopManagerPublic = {
    0xA5CD92FF, 0x29BE, 0x454C, {0x8D, 0x04, 0xD8, 0x28, 0x79, 0xFB, 0x3F, 0x1B}};

enum class InternalVdVtableLayout {
    Unsupported = 0,
    Build22631_3085 = 1,
    Build26100_2605 = 2
};

inline InternalVdVtableLayout DetectSupportedInternalVtableLayout(const OsBuildDetails& os) {
    if ((os.build == 22621 || os.build == 22631) && os.ubrOk && os.ubr >= 3085) {
        return InternalVdVtableLayout::Build22631_3085;
    }
    if (os.build == 26100) {
        if (!os.ubrOk || os.ubr == 0) {
            return InternalVdVtableLayout::Unsupported;
        }
        return (os.ubr >= 2605)
            ? InternalVdVtableLayout::Build26100_2605
            : InternalVdVtableLayout::Build22631_3085;
    }
    if (os.build == 26200 && os.ubrOk) {
        return InternalVdVtableLayout::Build26100_2605;
    }
    return InternalVdVtableLayout::Unsupported;
}

struct VdComDiscoveryReport {
    HRESULT hrCoCreateShell = E_FAIL;
    HRESULT hrMgrInternal = E_FAIL;
    HRESULT hrNotifSvc = E_FAIL;
    HRESULT hrPublicMgr = E_FAIL;
    HRESULT hrNotifRegister = E_FAIL;
    bool hstringOk = false;
    bool internalBuildSupported = false;
    DWORD osBuild = 0;
    DWORD osUbr = 0;

    bool CoreReady() const {
        return internalBuildSupported && SUCCEEDED(hrCoCreateShell) && SUCCEEDED(hrMgrInternal) &&
               SUCCEEDED(hrPublicMgr) && hstringOk;
    }

    bool AllReady() const {
        return CoreReady() && SUCCEEDED(hrNotifSvc) && SUCCEEDED(hrNotifRegister);
    }
};

namespace detail {

inline bool IsShellBoilerplateClass(const wchar_t* cls) {
    if (!cls || cls[0] == L'\0') return true;
    return _wcsicmp(cls, L"Progman") == 0 ||
           _wcsicmp(cls, L"WorkerW") == 0 ||
           _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
           _wcsicmp(cls, L"DV2ControlHost") == 0 ||
           _wcsicmp(cls, L"NotifyIconOverflowWindow") == 0 ||
           _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0;
}

inline std::wstring QueryProcessBaseName(DWORD pid, bool& outElevated) {
    outElevated = false;
    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!proc) {
        if (GetLastError() == ERROR_ACCESS_DENIED) {
            outElevated = true;
        }
        return L"";
    }
    HANDLE tok = nullptr;
    if (OpenProcessToken(proc, TOKEN_QUERY, &tok)) {
        TOKEN_ELEVATION elev{};
        DWORD cb = 0;
        if (GetTokenInformation(tok, TokenElevation, &elev, sizeof(elev), &cb)) {
            outElevated = (elev.TokenIsElevated != 0);
        }
        CloseHandle(tok);
    } else if (GetLastError() == ERROR_ACCESS_DENIED) {
        outElevated = true;
    }

    wchar_t path[MAX_PATH]{};
    DWORD len = MAX_PATH;
    std::wstring name;
    if (QueryFullProcessImageNameW(proc, 0, path, &len) && len > 0) {
        std::wstring full(path, len);
        size_t pos = full.find_last_of(L"\\/");
        name = (pos == std::wstring::npos) ? full : full.substr(pos + 1);
    }
    CloseHandle(proc);
    return name;
}

}  // namespace detail

class VdComSession {
public:
    class NotificationSink final : public IVirtualDesktopNotificationAl {
    public:
        using Callback = std::function<void(const wchar_t* eventName, const DesktopGuid& desktopId)>;
        explicit NotificationSink(Callback cb) : cb_(std::move(cb)) {}

        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
            if (!ppv) return E_POINTER;
            if (riid == IID_IUnknown || riid == kIidIVirtualDesktopNotification26100) {
                *ppv = static_cast<IVirtualDesktopNotificationAl*>(this);
                AddRef();
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        ULONG STDMETHODCALLTYPE AddRef() override { return ++ref_; }
        ULONG STDMETHODCALLTYPE Release() override {
            ULONG r = --ref_;
            if (r == 0) delete this;
            return r;
        }

        HRESULT STDMETHODCALLTYPE VirtualDesktopCreated(IVirtualDesktopAl* desktop) override {
            Notify(L"Created", ReadDesktopGuid(desktop));
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyBegin(IVirtualDesktopAl*, IVirtualDesktopAl*) override {
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyFailed(IVirtualDesktopAl*, IVirtualDesktopAl*) override {
            Notify(L"DestroyFailed");
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyed(IVirtualDesktopAl*, IVirtualDesktopAl*) override {
            Notify(L"Destroyed");
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE VirtualDesktopMoved(IVirtualDesktopAl* desktop, INT64, INT64) override {
            Notify(L"Moved", ReadDesktopGuid(desktop));
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE VirtualDesktopNameChanged(IVirtualDesktopAl* desktop, HSTRING) override {
            Notify(L"NameChanged", ReadDesktopGuid(desktop));
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE ViewVirtualDesktopChanged(IApplicationViewAl*) override {
            Notify(L"ViewChanged");
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE CurrentVirtualDesktopChanged(IVirtualDesktopAl*, IVirtualDesktopAl* newD) override {
            Notify(L"CurrentChanged", ReadDesktopGuid(newD));
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE VirtualDesktopWallpaperChanged(IVirtualDesktopAl* desktop, HSTRING) override {
            Notify(L"WallpaperChanged", ReadDesktopGuid(desktop));
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE VirtualDesktopSwitched(IVirtualDesktopAl* desktop) override {
            Notify(L"Switched", ReadDesktopGuid(desktop));
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE RemoteVirtualDesktopConnected(IVirtualDesktopAl*) override {
            return S_OK;
        }

    private:
        static DesktopGuid ReadDesktopGuid(IVirtualDesktopAl* desktop) {
            if (!desktop) return {};
            GUID g{};
            if (SUCCEEDED(desktop->GetId(&g))) {
                return ToDesktopGuid(g);
            }
            return {};
        }
        void Notify(const wchar_t* ev, const DesktopGuid& dg = {}) {
            if (cb_) cb_(ev, dg);
        }
        std::atomic<ULONG> ref_{1};
        Callback cb_;
    };

    VdComDiscoveryReport Init(NotificationSink::Callback onEvent = nullptr) {
        Shutdown();
        VdComDiscoveryReport r;
        r.hstringOk = hs_.ok();

        const OsBuildDetails os = QueryOsBuildDetails();
        r.osBuild = os.build;
        r.osUbr = os.ubr;
        vtableLayout_ = DetectSupportedInternalVtableLayout(os);
        r.internalBuildSupported = (vtableLayout_ != InternalVdVtableLayout::Unsupported);

        ComPtr<IServiceProvider> shell;
        r.hrCoCreateShell = CoCreateInstance(
            kClsidImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
            IID_IServiceProvider, reinterpret_cast<void**>(shell.put()));
        if (FAILED(r.hrCoCreateShell) || !shell) return r;

        if (vtableLayout_ == InternalVdVtableLayout::Build22631_3085) {
            r.hrMgrInternal = shell->QueryService(
                kSidVirtualDesktopManagerInternal, kIidIVirtualDesktopManagerInternal26100,
                reinterpret_cast<void**>(mgr22631_.put()));
        } else if (vtableLayout_ == InternalVdVtableLayout::Build26100_2605) {
            r.hrMgrInternal = shell->QueryService(
                kSidVirtualDesktopManagerInternal, kIidIVirtualDesktopManagerInternal26100,
                reinterpret_cast<void**>(mgr26100_.put()));
        } else {
            r.hrMgrInternal = E_NOTIMPL;
        }
        r.hrNotifSvc = shell->QueryService(
            kSidVirtualDesktopNotificationService, kIidIVirtualDesktopNotificationService,
            reinterpret_cast<void**>(notifSvc_.put()));
        r.hrPublicMgr = CoCreateInstance(
            kClsidVirtualDesktopManager, nullptr, CLSCTX_ALL,
            kIidIVirtualDesktopManagerPublic, reinterpret_cast<void**>(pub_.put()));

        if (r.internalBuildSupported && SUCCEEDED(r.hrNotifSvc) && notifSvc_) {
            ComPtr<NotificationSink> sink;
            sink.attach(new NotificationSink(std::move(onEvent)));
            r.hrNotifRegister = notifSvc_->Register(sink.get(), &cookie_);
        }
        return r;
    }

    void Shutdown() {
        if (notifSvc_ && cookie_ != 0) {
            if (CheckExplorerResponsive(150)) {
                notifSvc_->Unregister(cookie_);
            }
            cookie_ = 0;
        }
        notifSvc_.reset();
        pub_.reset();
        mgr26100_.reset();
        mgr22631_.reset();
        vtableLayout_ = InternalVdVtableLayout::Unsupported;
    }

    bool Ready() const { return (mgr26100_ || mgr22631_) && static_cast<bool>(pub_); }

    HRESULT GetCurrentDesktopId(DesktopGuid& outId) const {
        outId = {};
        if (!HasInternalMgr()) return E_UNEXPECTED;
        ComPtr<IVirtualDesktopAl> cur;
        HRESULT hr = MgrGetCurrentDesktop(cur.put());
        if (FAILED(hr) || !cur) {
            return FAILED(hr) ? hr : E_FAIL;
        }
        GUID curGuid{};
        hr = cur->GetId(&curGuid);
        if (SUCCEEDED(hr)) {
            outId = ToDesktopGuid(curGuid);
        }
        return hr;
    }

    HRESULT EnumerateSnapshot(HWND ignoreOwnHwnd, std::vector<DesktopSnapshot>& outDesktops, int& outCurrentIdx) {
        outDesktops.clear();
        outCurrentIdx = -1;
        if (!HasInternalMgr() || !pub_) return E_UNEXPECTED;

        ComPtr<IVirtualDesktopAl> cur;
        HRESULT hr = MgrGetCurrentDesktop(cur.put());
        if (FAILED(hr)) return hr;
        GUID curGuid{};
        if (cur) cur->GetId(&curGuid);

        ComPtr<IObjectArray> arr;
        hr = MgrGetDesktops(arr.put());
        if (FAILED(hr) || !arr) return hr;

        wchar_t globalWall[MAX_PATH]{};
        SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, globalWall, 0);

        UINT count = 0;
        arr->GetCount(&count);
        outDesktops.reserve(count);
        for (UINT i = 0; i < count; ++i) {
            ComPtr<IVirtualDesktopAl> vd;
            if (FAILED(arr->GetAt(i, kIidIVirtualDesktop26100,
                                  reinterpret_cast<void**>(vd.put()))) || !vd) {
                continue;
            }
            GUID id{};
            vd->GetId(&id);
            DesktopSnapshot snap;
            snap.id = ToDesktopGuid(id);
            snap.index = static_cast<int>(outDesktops.size());
            snap.isCurrent = (IsEqualGUID(id, curGuid) != FALSE);
            if (snap.isCurrent) {
                outCurrentIdx = snap.index;
            }
            HSTRING hsName = nullptr;
            if (SUCCEEDED(vd->GetName(&hsName)) && hsName) {
                snap.rawName = hs_.ToWString(hsName);
                hs_.Delete(hsName);
            }
            HSTRING hsWall = nullptr;
            if (SUCCEEDED(vd->GetWallpaperPath(&hsWall)) && hsWall) {
                snap.rawPerDesktopWallpaperPath = hs_.ToWString(hsWall);
                hs_.Delete(hsWall);
            }
            snap.wallpaperPath = snap.rawPerDesktopWallpaperPath;
            if (snap.wallpaperPath.empty() && globalWall[0] != L'\0') {
                snap.wallpaperPath = globalWall;
            }
            snap.displayName = ResolveDesktopDisplayName(snap.rawName, snap.index + 1);
            outDesktops.push_back(std::move(snap));
        }

        if (outDesktops.empty()) {
            return S_OK;
        }

        WindowEnumCtx ctx{this, ignoreOwnHwnd, &outDesktops};
        EnumWindows(&VdComSession::EnumTopWindowsProc, reinterpret_cast<LPARAM>(&ctx));
        return S_OK;
    }

    HRESULT SwitchToDesktop(const DesktopGuid& targetId, bool& outWasAlreadyCurrent) {
        outWasAlreadyCurrent = false;
        if (!HasInternalMgr()) return E_UNEXPECTED;

        GUID targetGuid = ToWinGuid(targetId);
        ComPtr<IVirtualDesktopAl> cur;
        if (SUCCEEDED(MgrGetCurrentDesktop(cur.put())) && cur) {
            GUID curGuid{};
            if (SUCCEEDED(cur->GetId(&curGuid)) && IsEqualGUID(curGuid, targetGuid)) {
                outWasAlreadyCurrent = true;
                return S_OK;
            }
        }

        ComPtr<IVirtualDesktopAl> vd;
        HRESULT hr = MgrFindDesktop(&targetGuid, vd.put());
        if (FAILED(hr) || !vd) {
            return FAILED(hr) ? hr : E_FAIL;
        }
        return MgrSwitchDesktop(vd.get());
    }

    HRESULT CreateNewDesktop(DesktopGuid& outNewId) {
        outNewId = {};
        if (!HasInternalMgr()) return E_UNEXPECTED;
        ComPtr<IVirtualDesktopAl> vd;
        HRESULT hr = MgrCreateDesktop(vd.put());
        if (FAILED(hr) || !vd) {
            return FAILED(hr) ? hr : E_FAIL;
        }
        GUID id{};
        if (SUCCEEDED(vd->GetId(&id))) {
            outNewId = ToDesktopGuid(id);
        }
        return S_OK;
    }

    HRESULT RenameDesktop(const DesktopGuid& targetId, const std::wstring& newName) {
        if (!HasInternalMgr() || !hs_.ok()) return E_UNEXPECTED;
        GUID targetGuid = ToWinGuid(targetId);
        ComPtr<IVirtualDesktopAl> vd;
        HRESULT hr = MgrFindDesktop(&targetGuid, vd.put());
        if (FAILED(hr) || !vd) {
            return FAILED(hr) ? hr : E_FAIL;
        }
        HSTRING hs = hs_.Create(newName);
        if (!hs && !newName.empty()) return E_OUTOFMEMORY;
        hr = MgrSetDesktopName(vd.get(), hs);
        hs_.Delete(hs);
        return hr;
    }

    HRESULT GetDesktopWallpaper(const DesktopGuid& targetId, std::wstring& outWallpaper) const {
        outWallpaper.clear();
        if (!HasInternalMgr() || !hs_.ok()) return E_UNEXPECTED;
        GUID targetGuid = ToWinGuid(targetId);
        ComPtr<IVirtualDesktopAl> vd;
        HRESULT hr = MgrFindDesktop(&targetGuid, vd.put());
        if (FAILED(hr) || !vd) {
            return FAILED(hr) ? hr : E_FAIL;
        }
        HSTRING hsWall = nullptr;
        hr = vd->GetWallpaperPath(&hsWall);
        if (SUCCEEDED(hr) && hsWall) {
            outWallpaper = hs_.ToWString(hsWall);
            hs_.Delete(hsWall);
        }
        return hr;
    }

    HRESULT SetDesktopWallpaper(const DesktopGuid& targetId, const std::wstring& wallpaperPath) {
        if (!HasInternalMgr() || !hs_.ok()) return E_UNEXPECTED;
        GUID targetGuid = ToWinGuid(targetId);
        ComPtr<IVirtualDesktopAl> vd;
        HRESULT hr = MgrFindDesktop(&targetGuid, vd.put());
        if (FAILED(hr) || !vd) {
            return FAILED(hr) ? hr : E_FAIL;
        }
        HSTRING hs = hs_.Create(wallpaperPath);
        if (!hs && !wallpaperPath.empty()) return E_OUTOFMEMORY;
        hr = MgrSetDesktopWallpaper(vd.get(), hs);
        hs_.Delete(hs);
        return hr;
    }

    // Uses Explorer's internal SetDesktopWallpaper with a null HSTRING to clear a
    // per-desktop override back to the shared wallpaper. Note: depends on undocumented
    // Explorer COM behavior and should be confirmed at runtime on target Win11 builds.
    HRESULT ClearDesktopWallpaper(const DesktopGuid& targetId) {
        if (!HasInternalMgr()) return E_UNEXPECTED;
        GUID targetGuid = ToWinGuid(targetId);
        ComPtr<IVirtualDesktopAl> vd;
        HRESULT hr = MgrFindDesktop(&targetGuid, vd.put());
        if (FAILED(hr) || !vd) {
            return FAILED(hr) ? hr : E_FAIL;
        }
        return MgrSetDesktopWallpaper(vd.get(), nullptr);
    }

    HRESULT RemoveDesktop(const DesktopGuid& targetId) {
        if (!HasInternalMgr()) return E_UNEXPECTED;
        GUID targetGuid = ToWinGuid(targetId);
        ComPtr<IVirtualDesktopAl> vd;
        HRESULT hr = MgrFindDesktop(&targetGuid, vd.put());
        if (FAILED(hr) || !vd) {
            return FAILED(hr) ? hr : E_FAIL;
        }
        ComPtr<IObjectArray> arr;
        hr = MgrGetDesktops(arr.put());
        if (FAILED(hr) || !arr) {
            return FAILED(hr) ? hr : E_FAIL;
        }
        UINT count = 0;
        arr->GetCount(&count);
        if (count <= 1) {
            return E_FAIL;
        }
        ComPtr<IVirtualDesktopAl> fallback;
        for (UINT i = 0; i < count; ++i) {
            ComPtr<IVirtualDesktopAl> cand;
            if (SUCCEEDED(arr->GetAt(i, kIidIVirtualDesktop26100, reinterpret_cast<void**>(cand.put()))) && cand) {
                GUID cid{};
                if (SUCCEEDED(cand->GetId(&cid)) && !IsEqualGUID(cid, targetGuid)) {
                    fallback = cand;
                    break;
                }
            }
        }
        if (!fallback) return E_FAIL;
        return MgrRemoveDesktop(vd.get(), fallback.get());
    }

private:
    bool HasInternalMgr() const { return static_cast<bool>(mgr26100_) || static_cast<bool>(mgr22631_); }

    HRESULT MgrGetCurrentDesktop(IVirtualDesktopAl** ppOut) const {
        return mgr26100_ ? mgr26100_->GetCurrentDesktop(ppOut) : mgr22631_->GetCurrentDesktop(ppOut);
    }
    HRESULT MgrGetDesktops(IObjectArray** ppOut) const {
        return mgr26100_ ? mgr26100_->GetDesktops(ppOut) : mgr22631_->GetDesktops(ppOut);
    }
    HRESULT MgrFindDesktop(const GUID* pGuid, IVirtualDesktopAl** ppOut) const {
        return mgr26100_ ? mgr26100_->FindDesktop(pGuid, ppOut) : mgr22631_->FindDesktop(pGuid, ppOut);
    }
    HRESULT MgrSwitchDesktop(IVirtualDesktopAl* vd) const {
        return mgr26100_ ? mgr26100_->SwitchDesktop(vd) : mgr22631_->SwitchDesktop(vd);
    }
    HRESULT MgrCreateDesktop(IVirtualDesktopAl** ppOut) const {
        return mgr26100_ ? mgr26100_->CreateDesktop(ppOut) : mgr22631_->CreateDesktop(ppOut);
    }
    HRESULT MgrSetDesktopName(IVirtualDesktopAl* vd, HSTRING name) const {
        return mgr26100_ ? mgr26100_->SetDesktopName(vd, name) : mgr22631_->SetDesktopName(vd, name);
    }
    HRESULT MgrSetDesktopWallpaper(IVirtualDesktopAl* vd, HSTRING path) const {
        return mgr26100_ ? mgr26100_->SetDesktopWallpaper(vd, path) : mgr22631_->SetDesktopWallpaper(vd, path);
    }
    HRESULT MgrRemoveDesktop(IVirtualDesktopAl* vd, IVirtualDesktopAl* fallback) const {
        return mgr26100_ ? mgr26100_->RemoveDesktop(vd, fallback) : mgr22631_->RemoveDesktop(vd, fallback);
    }

    struct WindowEnumCtx {
        const VdComSession* session = nullptr;
        HWND ignoreOwnHwnd = nullptr;
        std::vector<DesktopSnapshot>* desktops = nullptr;
    };

    static BOOL CALLBACK EnumTopWindowsProc(HWND hwnd, LPARAM lp) {
        auto* ctx = reinterpret_cast<WindowEnumCtx*>(lp);
        if (!ctx || !ctx->session || !ctx->desktops) {
            return FALSE;
        }
        if (hwnd == ctx->ignoreOwnHwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd)) {
            return TRUE;
        }
        if (GetWindow(hwnd, GW_OWNER) != nullptr) {
            return TRUE;
        }
        LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if ((style & WS_CHILD) != 0 ||
            (exStyle & WS_EX_TOOLWINDOW) != 0 ||
            (exStyle & WS_EX_NOACTIVATE) != 0) {
            return TRUE;
        }

        wchar_t cls[128]{};
        GetClassNameW(hwnd, cls, 128);
        if (detail::IsShellBoilerplateClass(cls)) {
            return TRUE;
        }

        bool isMinimized = (IsIconic(hwnd) != FALSE);
        RECT wr{};
        if (!GetWindowRect(hwnd, &wr)) {
            return TRUE;
        }
        if (!isMinimized && (wr.right <= wr.left || wr.bottom <= wr.top)) {
            return TRUE;
        }

        DWORD cloaked = 0;
        DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        // Skip suspended Store app/inherited frames (DWM_CLOAKED_APP = 1, DWM_CLOAKED_INHERITED = 4).
        if ((cloaked & 0x1u) != 0 || (cloaked & 0x4u) != 0) {
            return TRUE;
        }

        GUID deskGuid{};
        if (FAILED(ctx->session->pub_->GetWindowDesktopId(hwnd, &deskGuid))) {
            return TRUE;
        }
        DesktopGuid dg = ToDesktopGuid(deskGuid);
        if (dg.isZero()) {
            return TRUE;
        }

        DesktopSnapshot* targetDesktop = nullptr;
        for (auto& d : *ctx->desktops) {
            if (d.id == dg) {
                targetDesktop = &d;
                break;
            }
        }
        if (!targetDesktop) {
            return TRUE;
        }

        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        bool isElevated = false;
        std::wstring procName = detail::QueryProcessBaseName(pid, isElevated);
        if (IsBackgroundWallpaperOrWidgetWindow(cls, procName, L"")) {
            return TRUE;
        }

        wchar_t titleBuf[512]{};
        const int copiedChars = GetWindowTextW(hwnd, titleBuf, static_cast<int>(ARRAYSIZE(titleBuf)));
        if (copiedChars <= 0 || titleBuf[0] == L'\0') {
            return TRUE;
        }
        std::wstring title(titleBuf, static_cast<size_t>(copiedChars));
        if (IsBackgroundWallpaperOrWidgetWindow(cls, procName, title)) {
            return TRUE;
        }

        BOOL onCurrent = FALSE;
        ctx->session->pub_->IsWindowOnCurrentVirtualDesktop(hwnd, &onCurrent);

        AppWindowInfo win;
        win.hwndValue = reinterpret_cast<std::uintptr_t>(hwnd);
        win.title = std::move(title);
        win.className = cls;
        win.processName = std::move(procName);
        win.pid = static_cast<std::uint32_t>(pid);
        win.desktopId = dg;
        win.windowRect = PixelRect{wr.left, wr.top, wr.right, wr.bottom};
        win.isMinimized = isMinimized;
        win.isOnCurrentDesktop = (onCurrent != FALSE);
        win.isCloakedByShell = (cloaked & 0x2u) != 0;  // DWM_CLOAKED_SHELL
        win.isCloakedByOther = (cloaked & ~0x2u) != 0;
        win.isElevated = isElevated;
        win.previewMode = ClassifyWindowPreviewMode(
            win.isOnCurrentDesktop, win.isCloakedByShell, win.isMinimized, win.isElevated);

        targetDesktop->windows.push_back(std::move(win));
        return TRUE;
    }

    HStringApi hs_;
    InternalVdVtableLayout vtableLayout_ = InternalVdVtableLayout::Unsupported;
    ComPtr<IVirtualDesktopManagerInternal26100Al> mgr26100_;
    ComPtr<IVirtualDesktopManagerInternal22631Al> mgr22631_;
    ComPtr<IVirtualDesktopNotificationServiceAl> notifSvc_;
    ComPtr<IVirtualDesktopManager> pub_;
    DWORD cookie_ = 0;
};

class StaComWorker {
public:
    ~StaComWorker() { Stop(); }

    bool Start(VdComSession::NotificationSink::Callback onEvent = nullptr) {
        Stop();
        auto state = std::make_shared<SharedState>();
        {
            std::lock_guard<std::mutex> lk(mu_);
            state_ = state;
        }
        auto readyPromise = std::make_shared<std::promise<bool>>();
        auto readyFuture = readyPromise->get_future();

        auto* ctx = new StartCtx{state, std::move(onEvent), readyPromise};
        thread_ = CreateThread(
            nullptr, 0,
            &StaComWorker::WorkerThreadProc,
            ctx,
            0, &threadId_);

        if (!thread_) {
            delete ctx;
            return false;
        }
        if (readyFuture.wait_for(std::chrono::milliseconds(5000)) != std::future_status::ready) {
            return false;
        }
        return readyFuture.get();
    }

    template <typename Fn>
    auto Invoke(Fn&& fn, DWORD timeoutMs = 1500) -> decltype(fn(std::declval<VdComSession&>())) {
        using R = decltype(fn(std::declval<VdComSession&>()));
        auto cancelledResult = []() -> R {
            if constexpr (std::is_void_v<R>) {
                return;
            } else if constexpr (std::is_same_v<R, HRESULT>) {
                return E_ABORT;
            } else {
                return R{};
            }
        };

        std::shared_ptr<SharedState> state;
        DWORD tid = 0;
        {
            std::lock_guard<std::mutex> lk(mu_);
            state = state_;
            if (!state || state->stopRequested.load() || !thread_ || threadId_ == 0) {
                return cancelledResult();
            }
            tid = threadId_;
        }

        bool expected = false;
        // A hung shell COM call cannot be cancelled safely. Keep only one outstanding
        // call so UI events fail fast rather than queueing a long chain of stale work.
        if (!state->taskInFlight.compare_exchange_strong(expected, true)) {
            return cancelledResult();
        }

        auto promisePtr = std::make_shared<std::promise<R>>();
        auto f = promisePtr->get_future();
        {
            std::lock_guard<std::mutex> lk(state->mu);
            if (state->stopRequested.load()) {
                state->taskInFlight.store(false);
                return cancelledResult();
            }
            state->tasks.push([state, fn = std::forward<Fn>(fn), promisePtr](VdComSession& sess) mutable {
                struct FlightGuard {
                    std::atomic<bool>& flag;
                    bool active = true;
                    void Release() {
                        if (active) {
                            active = false;
                            flag.store(false);
                        }
                    }
                    ~FlightGuard() { Release(); }
                } guard{state->taskInFlight};
                if constexpr (std::is_void_v<R>) {
                    fn(sess);
                    // Clear before signaling so the caller can immediately issue a follow-up Invoke().
                    guard.Release();
                    promisePtr->set_value();
                } else {
                    R res = fn(sess);
                    guard.Release();
                    promisePtr->set_value(std::move(res));
                }
            });
        }
        PostThreadMessageW(tid, WM_APP + 1, 0, 0);
        if (f.wait_for(std::chrono::milliseconds(timeoutMs)) != std::future_status::ready) {
            if constexpr (std::is_void_v<R>) {
                return;
            } else if constexpr (std::is_same_v<R, HRESULT>) {
                return HRESULT_FROM_WIN32(WAIT_TIMEOUT);
            } else {
                return R{};
            }
        }
        return f.get();
    }

    VdComDiscoveryReport Reinit(VdComSession::NotificationSink::Callback onEvent = nullptr) {
        std::shared_ptr<SharedState> state;
        {
            std::lock_guard<std::mutex> lk(mu_);
            state = state_;
        }
        return Invoke([state, cb = std::move(onEvent)](VdComSession& sess) mutable {
            VdComDiscoveryReport r = sess.Init(std::move(cb));
            if (state) {
                std::lock_guard<std::mutex> lk(state->mu);
                state->discovery = r;
            }
            return r;
        }, 2500);
    }

    VdComDiscoveryReport LastDiscoveryReport() const {
        std::shared_ptr<SharedState> state;
        {
            std::lock_guard<std::mutex> lk(mu_);
            state = state_;
        }
        if (!state) return {};
        std::lock_guard<std::mutex> lk(state->mu);
        return state->discovery;
    }

    void Stop() {
        HANDLE hThread = nullptr;
        DWORD tid = 0;
        std::shared_ptr<SharedState> state;
        {
            std::lock_guard<std::mutex> lk(mu_);
            if (!thread_) return;
            state = state_;
            hThread = thread_;
            tid = threadId_;
            thread_ = nullptr;
            threadId_ = 0;
        }
        if (state) {
            state->stopRequested.store(true);
            std::lock_guard<std::mutex> slk(state->mu);
            std::queue<std::function<void(VdComSession&)>> empty;
            state->tasks.swap(empty);
            state->taskInFlight.store(false);
        }
        if (tid != 0) {
            PostThreadMessageW(tid, WM_QUIT, 0, 0);
        }
        if (hThread) {
            if (WaitForSingleObject(hThread, 4000) == WAIT_TIMEOUT) {
                Wh_Log(L"[WARN] StaComWorker stop wait timed out");
            }
            CloseHandle(hThread);
        }
    }

private:
    struct SharedState {
        mutable std::mutex mu;
        std::queue<std::function<void(VdComSession&)>> tasks;
        VdComDiscoveryReport discovery;
        std::atomic<bool> stopRequested{false};
        std::atomic<bool> taskInFlight{false};
    };

    struct StartCtx {
        std::shared_ptr<SharedState> state;
        VdComSession::NotificationSink::Callback onEvent;
        std::shared_ptr<std::promise<bool>> ready;
    };

    static DWORD WINAPI WorkerThreadProc(LPVOID param) {
        auto* ctx = static_cast<StartCtx*>(param);
        if (!ctx || !ctx->state) {
            delete ctx;
            return 1;
        }
        ThreadProc(std::move(ctx->state), std::move(ctx->onEvent), std::move(ctx->ready));
        delete ctx;
        return 0;
    }

    static void DrainTasks(const std::shared_ptr<SharedState>& state, VdComSession& sess) {
        for (;;) {
            std::function<void(VdComSession&)> task;
            {
                std::lock_guard<std::mutex> lk(state->mu);
                if (state->tasks.empty() || state->stopRequested.load()) break;
                task = std::move(state->tasks.front());
                state->tasks.pop();
            }
            if (task) task(sess);
        }
    }

    static void ThreadProc(
        std::shared_ptr<SharedState> state,
        VdComSession::NotificationSink::Callback onEvent,
        std::shared_ptr<std::promise<bool>> ready) {
        HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        MSG forceQueue{};
        PeekMessageW(&forceQueue, nullptr, 0, 0, PM_NOREMOVE);

        VdComSession sess;
        VdComDiscoveryReport disc = sess.Init(std::move(onEvent));
        {
            std::lock_guard<std::mutex> lk(state->mu);
            state->discovery = disc;
        }
        if (ready) {
            ready->set_value(SUCCEEDED(hrCo));
        }

        while (!state->stopRequested.load()) {
            DrainTasks(state, sess);
            if (state->stopRequested.load()) break;
            DWORD wait = MsgWaitForMultipleObjectsEx(0, nullptr, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            (void)wait;
            MSG msg{};
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    state->stopRequested.store(true);
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            DrainTasks(state, sess);
        }

        sess.Shutdown();
        if (SUCCEEDED(hrCo)) {
            CoUninitialize();
        }
    }

    mutable std::mutex mu_;
    std::shared_ptr<SharedState> state_ = std::make_shared<SharedState>();
    HANDLE thread_ = nullptr;
    DWORD threadId_ = 0;
};

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/platform/al_setup_engine.hpp
// ---------------------------------------------------------------------------
namespace al {

inline bool FileExistsW(const std::wstring& path) {
    if (path.empty()) return false;
    DWORD attr = GetFileAttributesW(path.c_str());
    return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0);
}

inline bool DirExistsW(const std::wstring& path) {
    if (path.empty()) return false;
    DWORD attr = GetFileAttributesW(path.c_str());
    return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) != 0);
}

inline std::wstring ExpandEnvW(const std::wstring& raw) {
    if (raw.empty()) return L"";
    DWORD needed = ExpandEnvironmentStringsW(raw.c_str(), nullptr, 0);
    if (needed == 0) return raw;
    std::wstring out(needed, L'\0');
    DWORD written = ExpandEnvironmentStringsW(raw.c_str(), out.data(), needed);
    if (written == 0) return raw;
    while (!out.empty() && out.back() == L'\0') {
        out.pop_back();
    }
    return out;
}

inline std::wstring GetEnvW(const wchar_t* name) {
    DWORD n = GetEnvironmentVariableW(name, nullptr, 0);
    if (n == 0) return L"";
    std::wstring out(n, L'\0');
    DWORD r = GetEnvironmentVariableW(name, out.data(), n);
    if (r == 0) return L"";
    while (!out.empty() && out.back() == L'\0') {
        out.pop_back();
    }
    return out;
}

inline std::wstring JoinPathW(const std::wstring& a, const std::wstring& b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    if (a.back() == L'\\' || a.back() == L'/') return a + b;
    return a + L"\\" + b;
}

inline std::wstring ParentDirW(const std::wstring& p) {
    size_t pos = p.find_last_of(L"\\/");
    return (pos == std::wstring::npos) ? L"" : p.substr(0, pos);
}

inline bool CreateDirectoryRecursiveW(const std::wstring& dir) {
    if (dir.empty()) return false;
    if (DirExistsW(dir)) return true;
    std::wstring clean = dir;
    while (clean.size() > 3 && (clean.back() == L'\\' || clean.back() == L'/')) {
        clean.pop_back();
    }
    if (DirExistsW(clean)) return true;
    std::wstring parent = ParentDirW(clean);
    if (!parent.empty() && NormalizePathForCompareW(parent) != NormalizePathForCompareW(clean)) {
        CreateDirectoryRecursiveW(parent);
    }
    CreateDirectoryW(clean.c_str(), nullptr);
    return DirExistsW(clean);
}

inline std::uint64_t QueryFileSizeBytesW(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (path.empty() || !GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad)) {
        return 0;
    }
    ULARGE_INTEGER sz{};
    sz.LowPart = fad.nFileSizeLow;
    sz.HighPart = fad.nFileSizeHigh;
    return sz.QuadPart;
}

inline std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (needed <= 0) return {};
    std::wstring out(static_cast<size_t>(needed), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), out.data(), needed);
    return out;
}

inline std::vector<std::uint8_t> ReadFileBytesW(const std::wstring& path) {
    HANDLE h = CreateFileW(
        path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return {};
    }
    LARGE_INTEGER sz{};
    std::vector<std::uint8_t> buf;
    if (GetFileSizeEx(h, &sz) && sz.QuadPart > 0 && sz.QuadPart <= 16 * 1024 * 1024) {
        buf.resize(static_cast<size_t>(sz.QuadPart));
        DWORD readBytes = 0;
        if (!ReadFile(h, buf.data(), static_cast<DWORD>(buf.size()), &readBytes, nullptr)) {
            buf.clear();
        } else {
            buf.resize(readBytes);
        }
    }
    CloseHandle(h);
    return buf;
}

inline bool WriteFileBytesW(const std::wstring& path, const void* data, size_t size) {
    HANDLE h = CreateFileW(
        path.c_str(), GENERIC_WRITE, FILE_SHARE_READ,
        nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD written = 0;
    BOOL ok = TRUE;
    if (size > 0) {
        ok = WriteFile(h, data, static_cast<DWORD>(size), &written, nullptr);
    }
    CloseHandle(h);
    return ok != FALSE && written == size;
}

inline bool WriteFileBytesAtomicW(const std::wstring& path, const void* data, size_t size) {
    if (path.empty()) return false;
    const std::wstring parent = ParentDirW(path);
    if (!parent.empty()) {
        CreateDirectoryRecursiveW(parent);
    }
    const std::wstring tmpPath =
        path + L".tmp." +
        std::to_wstring(static_cast<unsigned long>(GetCurrentProcessId())) + L"." +
        std::to_wstring(static_cast<unsigned long>(GetCurrentThreadId()));
    HANDLE h = CreateFileW(
        tmpPath.c_str(), GENERIC_WRITE, 0,
        nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD written = 0;
    BOOL ok = TRUE;
    if (size > 0) {
        ok = WriteFile(h, data, static_cast<DWORD>(size), &written, nullptr);
    }
    if (ok) {
        FlushFileBuffers(h);
    }
    CloseHandle(h);
    if (!ok || written != size) {
        DeleteFileW(tmpPath.c_str());
        return false;
    }
    if (!MoveFileExW(tmpPath.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tmpPath.c_str());
        return false;
    }
    return true;
}

inline std::wstring DecodeTextAutoEncoding(const std::vector<std::uint8_t>& bytes) {
    if (bytes.empty()) return L"";
    if (bytes.size() >= 2 && bytes[0] == 0xFF && bytes[1] == 0xFE) {
        size_t wlen = (bytes.size() - 2) / 2;
        std::wstring out(wlen, L'\0');
        std::memcpy(out.data(), bytes.data() + 2, wlen * sizeof(wchar_t));
        return out;
    }
    size_t offset = 0;
    if (bytes.size() >= 3 && bytes[0] == 0xEF && bytes[1] == 0xBB && bytes[2] == 0xBF) {
        offset = 3;
    }
    const char* raw = reinterpret_cast<const char*>(bytes.data() + offset);
    const int len = static_cast<int>(bytes.size() - offset);
    if (len <= 0) return L"";
    int needed = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, raw, len, nullptr, 0);
    UINT cp = CP_UTF8;
    if (needed <= 0) {
        cp = CP_ACP;
        needed = MultiByteToWideChar(cp, 0, raw, len, nullptr, 0);
    }
    if (needed <= 0) return L"";
    std::wstring out(static_cast<size_t>(needed), L'\0');
    MultiByteToWideChar(cp, 0, raw, len, out.data(), needed);
    return out;
}

inline std::wstring ReadTextFileAutoW(const std::wstring& path) {
    return DecodeTextAutoEncoding(ReadFileBytesW(path));
}

inline bool WriteTextFileUtf8W(const std::wstring& path, const std::wstring& text) {
    std::string u8 = WideToUtf8(text);
    return WriteFileBytesW(path, u8.data(), u8.size());
}

inline bool WriteTextFileUtf8AtomicW(const std::wstring& path, const std::wstring& text) {
    std::string u8 = WideToUtf8(text);
    return WriteFileBytesAtomicW(path, u8.data(), u8.size());
}

inline std::wstring FindRunningProcessExePath(const wchar_t* const* names, size_t count) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return L"";
    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    std::wstring found;
    if (Process32FirstW(snap, &pe)) {
        do {
            for (size_t i = 0; i < count; ++i) {
                if (_wcsicmp(pe.szExeFile, names[i]) == 0) {
                    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
                    if (proc) {
                        wchar_t buf[MAX_PATH]{};
                        DWORD len = MAX_PATH;
                        if (QueryFullProcessImageNameW(proc, 0, buf, &len) && len > 0) {
                            found.assign(buf, len);
                        }
                        CloseHandle(proc);
                    }
                    if (!found.empty()) break;
                }
            }
            if (!found.empty()) break;
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

inline bool PathContainsInsensitive(const std::wstring& path, const wchar_t* subLower) {
    return ToLowerW(path).find(subLower) != std::wstring::npos;
}

inline DWORD PumpedWaitForSingleObject(
    HANDLE hHandle,
    DWORD timeoutMs,
    const std::function<void()>& onPollTick = {}) {
    if (!hHandle) return WAIT_FAILED;
    const auto startClock = std::chrono::steady_clock::now();
    for (;;) {
        const auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - startClock).count();
        if (elapsedMs >= static_cast<long long>(timeoutMs)) {
            return WAIT_TIMEOUT;
        }
        const DWORD remaining = static_cast<DWORD>(static_cast<long long>(timeoutMs) - elapsedMs);
        const DWORD sliceMs = std::min<DWORD>(remaining, onPollTick ? 20u : 50u);
        DWORD wr = MsgWaitForMultipleObjectsEx(1, &hHandle, sliceMs, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wr == WAIT_OBJECT_0) {
            return WAIT_OBJECT_0;
        }
        if (wr == WAIT_OBJECT_0 + 1) {
            MSG msg{};
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    PostQuitMessage(static_cast<int>(msg.wParam));
                    return WAIT_TIMEOUT;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        } else if (wr == WAIT_FAILED) {
            return WaitForSingleObject(hHandle, remaining);
        }
        if (onPollTick) {
            onPollTick();
        }
    }
}

inline bool RunProcessHiddenWait(
    const std::wstring& exePath,
    const std::wstring& args,
    DWORD timeoutMs = 4500,
    DWORD* outExitCode = nullptr,
    DWORD* outWin32Err = nullptr,
    bool* outUsedShell = nullptr,
    bool* outTimedOut = nullptr,
    std::function<void()> onPollTick = {},
    bool terminateOnTimeout = false) {
    if (outExitCode) *outExitCode = 1;
    if (outWin32Err) *outWin32Err = 0;
    if (outUsedShell) *outUsedShell = false;
    if (outTimedOut) *outTimedOut = false;
    if (!FileExistsW(exePath)) {
        if (outWin32Err) *outWin32Err = ERROR_FILE_NOT_FOUND;
        return false;
    }

    const bool isWindowsApps = PathContainsInsensitive(exePath, L"\\windowsapps\\");
    if (!isWindowsApps) {
        std::wstring cmd = L"\"" + exePath + L"\"";
        if (!args.empty()) {
            cmd += L" " + args;
        }
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        PROCESS_INFORMATION pi{};
        std::wstring mutableCmd = cmd;
        BOOL ok = CreateProcessW(
            exePath.c_str(),
            mutableCmd.data(),
            nullptr, nullptr, FALSE,
            CREATE_NO_WINDOW,
            nullptr, nullptr, &si, &pi);
        if (ok) {
            DWORD wr = PumpedWaitForSingleObject(pi.hProcess, timeoutMs, onPollTick);
            DWORD exitCode = 0;
            GetExitCodeProcess(pi.hProcess, &exitCode);
            if (wr == WAIT_TIMEOUT && exitCode == STILL_ACTIVE) {
                if (terminateOnTimeout) {
                    TerminateProcess(pi.hProcess, 1);
                }
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
                if (outExitCode) *outExitCode = exitCode;
                if (outTimedOut) *outTimedOut = true;
                return false;
            }
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
            if (outExitCode) *outExitCode = exitCode;
            return exitCode == 0;
        }
        if (outWin32Err) *outWin32Err = GetLastError();
    }

    // Fallback (and primary path for Windows Store / WindowsApps AppExecutionAliases):
    if (outUsedShell) *outUsedShell = true;
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_FLAG_NO_UI | SEE_MASK_NOASYNC;
    sei.lpVerb = L"open";
    sei.lpFile = exePath.c_str();
    sei.lpParameters = args.empty() ? nullptr : args.c_str();
    sei.nShow = SW_HIDE;
    if (!ShellExecuteExW(&sei)) {
        if (outWin32Err) *outWin32Err = GetLastError();
        return false;
    }
    DWORD exitCode = 0;
    if (sei.hProcess) {
        DWORD wr = PumpedWaitForSingleObject(sei.hProcess, timeoutMs, onPollTick);
        GetExitCodeProcess(sei.hProcess, &exitCode);
        if (wr == WAIT_TIMEOUT && exitCode == STILL_ACTIVE) {
            if (terminateOnTimeout) {
                TerminateProcess(sei.hProcess, 1);
            }
            CloseHandle(sei.hProcess);
            if (outExitCode) *outExitCode = STILL_ACTIVE;
            if (outTimedOut) *outTimedOut = true;
            return false;
        }
        CloseHandle(sei.hProcess);
    }
    if (outExitCode) *outExitCode = exitCode;
    return exitCode == 0;
}

inline bool LaunchBackgroundApp(const std::wstring& exePath, const std::wstring& args = L"") {
    if (!FileExistsW(exePath)) return false;
    if (PathContainsInsensitive(exePath, L"\\windowsapps\\")) {
        SHELLEXECUTEINFOW sei{};
        sei.cbSize = sizeof(sei);
        sei.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOASYNC;
        sei.lpVerb = L"open";
        sei.lpFile = exePath.c_str();
        sei.lpParameters = args.empty() ? nullptr : args.c_str();
        sei.nShow = SW_SHOWMINNOACTIVE;
        return ShellExecuteExW(&sei) != FALSE;
    }
    std::wstring cmd = L"\"" + exePath + L"\"";
    if (!args.empty()) cmd += L" " + args;
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOWMINNOACTIVE;
    PROCESS_INFORMATION pi{};
    std::wstring mutableCmd = cmd;
    BOOL ok = CreateProcessW(
        exePath.c_str(),
        mutableCmd.data(),
        nullptr, nullptr, FALSE,
        0,
        nullptr, nullptr, &si, &pi);
    if (!ok) return false;
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}

inline std::wstring FindLivelyCliInTree(const std::wstring& rootDir, int maxDepth = 2) {
    if (rootDir.empty() || !DirExistsW(rootDir)) return L"";
    const std::wstring c1 = JoinPathW(rootDir, L"livelycu.exe");
    if (FileExistsW(c1)) return c1;
    const std::wstring c2 = JoinPathW(rootDir, L"Lively.Commandline.exe");
    if (FileExistsW(c2)) return c2;
    if (maxDepth <= 0) return L"";

    std::wstring pat = JoinPathW(rootDir, L"*");
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(pat.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return L"";
    std::vector<std::wstring> subDirs;
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) continue;
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        subDirs.push_back(JoinPathW(rootDir, fd.cFileName));
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);

    for (const auto& sub : subDirs) {
        std::wstring hit = FindLivelyCliInTree(sub, maxDepth - 1);
        if (!hit.empty()) return hit;
    }
    return L"";
}

inline SetupEnvironmentInfo DiscoverSetupEnvironment() {
    SetupEnvironmentInfo env;
    const std::wstring localApp = GetEnvW(L"LOCALAPPDATA");
    const std::wstring roamingApp = GetEnvW(L"APPDATA");
    std::wstring progFiles = GetEnvW(L"ProgramW6432");
    if (progFiles.empty()) {
        progFiles = GetEnvW(L"ProgramFiles");
    }
    const std::wstring progFiles86 = GetEnvW(L"ProgramFiles(x86)");
    const std::wstring userProfile = GetEnvW(L"USERPROFILE");

    const std::wstring modDataDir = GetModDataRootDir();
    if (!modDataDir.empty()) {
        CreateDirectoryRecursiveW(modDataDir);
        env.profilesIniPath = JoinPathW(modDataDir, L"profiles.ini");
    }

    // --- 1. Lively Wallpaper Discovery (core Lively.exe / livelywpf.exe only; never Lively.UI.WinUI.exe) ---
    const wchar_t* livelyNames[] = {L"Lively.exe", L"livelywpf.exe"};
    std::wstring runningLively = FindRunningProcessExePath(livelyNames, 2);
    if (!runningLively.empty()) {
        env.livelyRunning = true;
        env.livelyExePath = runningLively;
    }

    if (env.livelyExePath.empty()) {
        std::vector<std::wstring> livelyExeCandidates = {
            JoinPathW(localApp, L"Programs\\Lively Wallpaper\\Lively.exe"),
            JoinPathW(localApp, L"Lively Wallpaper\\Lively.exe"),
            JoinPathW(progFiles, L"Lively Wallpaper\\Lively.exe"),
            JoinPathW(progFiles86, L"Lively Wallpaper\\Lively.exe"),
            JoinPathW(localApp, L"Microsoft\\WindowsApps\\lively.exe")
        };
        for (const auto& c : livelyExeCandidates) {
            if (FileExistsW(c)) {
                env.livelyExePath = c;
                break;
            }
        }
    }

    const bool exeIsWindowsAppsNow = PathContainsInsensitive(env.livelyExePath, L"\\windowsapps\\");
    std::vector<std::wstring> livelyCuCandidates;
    if ((exeIsWindowsAppsNow || env.livelyExePath.empty()) && !localApp.empty()) {
        livelyCuCandidates.push_back(JoinPathW(localApp, L"Microsoft\\WindowsApps\\livelycu.exe"));
    }
    if (!env.livelyExePath.empty() && !exeIsWindowsAppsNow) {
        const std::wstring parent = ParentDirW(env.livelyExePath);
        const std::wstring grandParent = ParentDirW(parent);
        livelyCuCandidates.push_back(JoinPathW(parent, L"Plugins\\Commandline\\Lively.Commandline.exe"));
        livelyCuCandidates.push_back(JoinPathW(parent, L"Plugins\\Lively.Commandline\\Lively.Commandline.exe"));
        livelyCuCandidates.push_back(JoinPathW(parent, L"Commandline\\Lively.Commandline.exe"));
        livelyCuCandidates.push_back(JoinPathW(parent, L"Lively.Commandline.exe"));
        livelyCuCandidates.push_back(JoinPathW(parent, L"livelycu.exe"));
        livelyCuCandidates.push_back(JoinPathW(parent, L"Plugins\\Commandline\\livelycu.exe"));
        if (!grandParent.empty()) {
            livelyCuCandidates.push_back(JoinPathW(grandParent, L"Plugins\\Commandline\\Lively.Commandline.exe"));
            livelyCuCandidates.push_back(JoinPathW(grandParent, L"Plugins\\Commandline\\livelycu.exe"));
            livelyCuCandidates.push_back(JoinPathW(grandParent, L"Lively.Commandline.exe"));
            livelyCuCandidates.push_back(JoinPathW(grandParent, L"livelycu.exe"));
        }
    }
    if (!localApp.empty()) {
        livelyCuCandidates.push_back(JoinPathW(localApp, L"Programs\\Lively Wallpaper\\livelycu.exe"));
        livelyCuCandidates.push_back(JoinPathW(localApp, L"Programs\\Lively Wallpaper\\Lively.Commandline.exe"));
        livelyCuCandidates.push_back(JoinPathW(localApp, L"Programs\\Lively Wallpaper\\Plugins\\Commandline\\Lively.Commandline.exe"));
        livelyCuCandidates.push_back(JoinPathW(localApp, L"Lively Wallpaper\\livelycu.exe"));
        livelyCuCandidates.push_back(JoinPathW(localApp, L"Lively Wallpaper\\Lively.Commandline.exe"));
        std::wstring wgPat = JoinPathW(localApp, L"Microsoft\\WinGet\\Packages\\rocksdanister.LivelyWallpaper*");
        WIN32_FIND_DATAW fd{};
        HANDLE hFind = FindFirstFileW(wgPat.c_str(), &fd);
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
                    std::wstring wgRoot = JoinPathW(JoinPathW(localApp, L"Microsoft\\WinGet\\Packages"), fd.cFileName);
                    livelyCuCandidates.push_back(JoinPathW(wgRoot, L"livelycu.exe"));
                    livelyCuCandidates.push_back(JoinPathW(wgRoot, L"Lively.Commandline.exe"));
                }
            } while (FindNextFileW(hFind, &fd));
            FindClose(hFind);
        }
    }
    if (!progFiles.empty()) {
        livelyCuCandidates.push_back(JoinPathW(progFiles, L"Lively Wallpaper\\livelycu.exe"));
        livelyCuCandidates.push_back(JoinPathW(progFiles, L"Lively Wallpaper\\Lively.Commandline.exe"));
        livelyCuCandidates.push_back(JoinPathW(progFiles, L"Lively Wallpaper\\Plugins\\Commandline\\Lively.Commandline.exe"));
    }
    if (!progFiles86.empty()) {
        livelyCuCandidates.push_back(JoinPathW(progFiles86, L"Lively Wallpaper\\livelycu.exe"));
        livelyCuCandidates.push_back(JoinPathW(progFiles86, L"Lively Wallpaper\\Lively.Commandline.exe"));
    }
    if (!exeIsWindowsAppsNow && !env.livelyExePath.empty() && !localApp.empty()) {
        livelyCuCandidates.push_back(JoinPathW(localApp, L"Microsoft\\WindowsApps\\livelycu.exe"));
    }

    for (const auto& c : livelyCuCandidates) {
        if (FileExistsW(c)) {
            env.livelyCuPath = c;
            env.livelyHasRealCli = true;
            break;
        }
    }
    if (!env.livelyHasRealCli) {
        std::vector<std::wstring> searchRoots;
        if (!env.livelyExePath.empty() && !PathContainsInsensitive(env.livelyExePath, L"\\windowsapps\\")) {
            searchRoots.push_back(ParentDirW(env.livelyExePath));
        }
        if (!localApp.empty()) {
            searchRoots.push_back(JoinPathW(localApp, L"Programs\\Lively Wallpaper"));
        }
        if (!progFiles.empty()) {
            searchRoots.push_back(JoinPathW(progFiles, L"Lively Wallpaper"));
        }
        for (const auto& root : searchRoots) {
            std::wstring hit = FindLivelyCliInTree(root, 2);
            if (!hit.empty()) {
                env.livelyCuPath = hit;
                env.livelyHasRealCli = true;
                break;
            }
        }
    }

    const bool exeIsWindowsApps = PathContainsInsensitive(env.livelyExePath, L"\\windowsapps\\");
    const bool storeAliasExists = (!localApp.empty() && FileExistsW(JoinPathW(localApp, L"Microsoft\\WindowsApps\\lively.exe")));
    bool storePackageExists = false;

    std::vector<std::wstring> desktopDataRoots;
    if (!localApp.empty()) {
        desktopDataRoots.push_back(JoinPathW(localApp, L"Lively Wallpaper"));
    }
    std::vector<std::wstring> storeDataRoots;
    if (!localApp.empty()) {
        std::wstring pkgPattern = JoinPathW(localApp, L"Packages\\12030rocksdanister.LivelyWallpaper_*");
        WIN32_FIND_DATAW fd{};
        HANDLE hFind = FindFirstFileW(pkgPattern.c_str(), &fd);
        if (hFind != INVALID_HANDLE_VALUE) {
            storePackageExists = true;
            do {
                if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
                    storeDataRoots.push_back(JoinPathW(
                        JoinPathW(localApp, L"Packages"),
                        JoinPathW(fd.cFileName, L"LocalCache\\Local\\Lively Wallpaper")));
                }
            } while (FindNextFileW(hFind, &fd));
            FindClose(hFind);
        }
    }
    // Only mark Store-packaged if the active Lively binary is WindowsApps OR no Desktop binary exists
    if (exeIsWindowsApps || (env.livelyExePath.empty() && (storeAliasExists || storePackageExists))) {
        env.livelyStorePackaged = true;
    }

    std::vector<std::wstring> livelyDataRoots;
    if (env.livelyStorePackaged) {
        livelyDataRoots.insert(livelyDataRoots.end(), storeDataRoots.begin(), storeDataRoots.end());
        livelyDataRoots.insert(livelyDataRoots.end(), desktopDataRoots.begin(), desktopDataRoots.end());
    } else {
        livelyDataRoots.insert(livelyDataRoots.end(), desktopDataRoots.begin(), desktopDataRoots.end());
        livelyDataRoots.insert(livelyDataRoots.end(), storeDataRoots.begin(), storeDataRoots.end());
    }

    for (const auto& root : livelyDataRoots) {
        std::wstring lib = JoinPathW(root, L"Library\\wallpapers");
        if (env.livelyLibraryDir.empty() && DirExistsW(lib)) {
            env.livelyLibraryDir = lib;
        }
        const std::wstring layoutCandidates[3] = {
            JoinPathW(root, L"Library\\SaveData\\wpdata\\WallpaperLayout.json"),
            JoinPathW(root, L"SaveData\\wpdata\\WallpaperLayout.json"),
            JoinPathW(root, L"WallpaperLayout.json")
        };
        for (const auto& layoutJson : layoutCandidates) {
            if (env.livelyLayoutJsonPath.empty() && FileExistsW(layoutJson)) {
                env.livelyLayoutJsonPath = layoutJson;
                break;
            }
        }
    }
    if (env.livelyLibraryDir.empty()) {
        for (const auto& root : livelyDataRoots) {
            if (DirExistsW(root)) {
                env.livelyLibraryDir = JoinPathW(root, L"Library\\wallpapers");
                break;
            }
        }
    }

    // --- 2. Rainmeter Discovery ---
    const wchar_t* rmNames[] = {L"Rainmeter.exe"};
    std::wstring runningRm = FindRunningProcessExePath(rmNames, 1);
    if (!runningRm.empty()) {
        env.rainmeterRunning = true;
        env.rainmeterExePath = runningRm;
    }
    if (env.rainmeterExePath.empty()) {
        std::vector<std::wstring> rmCandidates = {
            JoinPathW(progFiles, L"Rainmeter\\Rainmeter.exe"),
            JoinPathW(progFiles86, L"Rainmeter\\Rainmeter.exe"),
            JoinPathW(localApp, L"Rainmeter\\Rainmeter.exe")
        };
        std::wstring regPath64 = ReadRegString(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Rainmeter", L"", KEY_WOW64_64KEY);
        if (!regPath64.empty()) rmCandidates.insert(rmCandidates.begin(), JoinPathW(regPath64, L"Rainmeter.exe"));
        std::wstring regPath32 = ReadRegString(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Rainmeter", L"", KEY_WOW64_32KEY);
        if (!regPath32.empty()) rmCandidates.insert(rmCandidates.begin(), JoinPathW(regPath32, L"Rainmeter.exe"));
        for (const auto& c : rmCandidates) {
            if (FileExistsW(c)) {
                env.rainmeterExePath = c;
                break;
            }
        }
    }

    std::wstring rmApp = JoinPathW(roamingApp, L"Rainmeter");
    if (DirExistsW(rmApp)) {
        env.rainmeterAppDataDir = rmApp;
        std::wstring rmIni = JoinPathW(rmApp, L"Rainmeter.ini");
        if (FileExistsW(rmIni)) {
            env.rainmeterIniPath = rmIni;
        }
        std::wstring layouts = JoinPathW(rmApp, L"Layouts");
        env.rainmeterLayoutsDir = layouts;
    }
    if (env.rainmeterIniPath.empty() && !env.rainmeterExePath.empty()) {
        std::wstring rmPortableDir = ParentDirW(env.rainmeterExePath);
        std::wstring rmPortableIni = JoinPathW(rmPortableDir, L"Rainmeter.ini");
        if (FileExistsW(rmPortableIni)) {
            env.rainmeterAppDataDir = rmPortableDir;
            env.rainmeterIniPath = rmPortableIni;
            if (env.rainmeterLayoutsDir.empty()) {
                env.rainmeterLayoutsDir = JoinPathW(rmPortableDir, L"Layouts");
            }
        }
    }

    // Resolve SkinsDir (prefer SkinPath= from Rainmeter.ini, then Documents\Rainmeter\Skins, then portable/AppData)
    if (!env.rainmeterIniPath.empty()) {
        std::wstring iniText = ReadTextFileAutoW(env.rainmeterIniPath);
        std::wstringstream ss(iniText);
        std::wstring line;
        bool inRm = false;
        while (std::getline(ss, line)) {
            std::wstring t = TrimW(line);
            if (t.empty() || t[0] == L';') continue;
            std::wstring secHeader;
            if (ExtractIniSectionHeader(t, secHeader)) {
                inRm = (ToLowerW(secHeader) == L"rainmeter");
                continue;
            }
            if (!inRm) continue;
            size_t eq = t.find(L'=');
            if (eq == std::wstring::npos) continue;
            if (ToLowerW(TrimW(t.substr(0, eq))) == L"skinpath") {
                std::wstring sp = ExpandEnvW(UnwrapIniQuotes(TrimW(t.substr(eq + 1))));
                while (sp.size() > 3 && (sp.back() == L'\\' || sp.back() == L'/')) sp.pop_back();
                if (DirExistsW(sp)) {
                    env.rainmeterSkinsDir = sp;
                }
                break;
            }
        }
    }
    if (env.rainmeterSkinsDir.empty()) {
        std::wstring docsRaw = ReadRegString(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\User Shell Folders",
            L"Personal");
        std::wstring docs = ExpandEnvW(docsRaw);
        if (docs.empty() && !userProfile.empty()) {
            docs = JoinPathW(userProfile, L"Documents");
        }
        if (!docs.empty()) {
            std::wstring candidate = JoinPathW(docs, L"Rainmeter\\Skins");
            if (DirExistsW(candidate)) {
                env.rainmeterSkinsDir = candidate;
            }
        }
    }
    if (env.rainmeterSkinsDir.empty() && !env.rainmeterExePath.empty()) {
        std::wstring portableSkins = JoinPathW(ParentDirW(env.rainmeterExePath), L"Skins");
        if (DirExistsW(portableSkins)) {
            env.rainmeterSkinsDir = portableSkins;
        }
    }
    if (env.rainmeterSkinsDir.empty() && !rmApp.empty()) {
        std::wstring appDataSkins = JoinPathW(rmApp, L"Skins");
        if (DirExistsW(appDataSkins)) {
            env.rainmeterSkinsDir = appDataSkins;
        }
    }

    return env;
}

inline bool ParseLivelyInfoFile(const std::wstring& infoPath, LivelyWallpaperItem& outItem) {
    auto bytes = ReadFileBytesW(infoPath);
    if (bytes.empty()) return false;
    std::string utf8(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    std::wstring folder = ParentDirW(infoPath);
    std::wstring title = Utf8ToWide(ExtractJsonStringFieldUtf8(utf8, "Title"));
    std::wstring type = Utf8ToWide(ExtractJsonStringFieldUtf8(utf8, "Type"));
    std::wstring thumb = Utf8ToWide(ExtractJsonStringFieldUtf8(utf8, "Thumbnail"));
    std::wstring preview = Utf8ToWide(ExtractJsonStringFieldUtf8(utf8, "Preview"));
    std::wstring fileName = Utf8ToWide(ExtractJsonStringFieldUtf8(utf8, "FileName"));

    auto resolveImg = [&](const std::wstring& rel) -> std::wstring {
        if (rel.empty()) return L"";
        if (FileExistsW(rel)) return rel;
        std::wstring combined = JoinPathW(folder, rel);
        return FileExistsW(combined) ? combined : L"";
    };

    std::wstring thumbResolved = resolveImg(thumb);
    if (thumbResolved.empty()) {
        thumbResolved = resolveImg(preview);
    }
    if (thumbResolved.empty() && !fileName.empty()) {
        std::wstring low = ToLowerW(fileName);
        if (low.ends_with(L".jpg") || low.ends_with(L".jpeg") ||
            low.ends_with(L".png") || low.ends_with(L".bmp") || low.ends_with(L".webp")) {
            thumbResolved = resolveImg(fileName);
        }
    }

    if (title.empty()) {
        size_t pos = folder.find_last_of(L"\\/");
        title = (pos == std::wstring::npos) ? L"Wallpaper" : folder.substr(pos + 1);
    }

    outItem.title = std::move(title);
    outItem.targetPath = folder;
    outItem.thumbnailPath = std::move(thumbResolved);
    outItem.type = std::move(type);
    return true;
}

inline std::wstring GetManagedWallpapersFallbackDir() {
    const std::wstring base = GetModDataRootDir();
    if (base.empty()) return L"";
    return JoinPathW(base, L"wallpapers");
}

inline std::wstring EnsureManagedStaticWallpapersDir() {
    const std::wstring base = GetManagedWallpapersFallbackDir();
    if (base.empty()) return L"";
    const std::wstring staticDir = JoinPathW(base, L"static");
    return CreateDirectoryRecursiveW(staticDir) ? staticDir : L"";
}

inline std::wstring ResolveOrCreateManagedLivelyLibraryDir(const SetupEnvironmentInfo& env) {
    if (!env.livelyLibraryDir.empty() && CreateDirectoryRecursiveW(env.livelyLibraryDir)) {
        return env.livelyLibraryDir;
    }
    const std::wstring fallback = GetManagedWallpapersFallbackDir();
    if (!fallback.empty() && CreateDirectoryRecursiveW(fallback)) {
        return fallback;
    }
    return L"";
}

inline bool IsLivelyInfoPackageValidOnDisk(const std::wstring& infoPath) {
    if (infoPath.empty() || !FileExistsW(infoPath)) return false;
    auto bytes = ReadFileBytesW(infoPath);
    if (bytes.empty()) return false;
    std::string utf8(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    std::wstring type = ToLowerW(TrimW(Utf8ToWide(ExtractJsonStringFieldUtf8(utf8, "Type"))));
    std::wstring fn = TrimW(Utf8ToWide(ExtractJsonStringFieldUtf8(utf8, "FileName")));
    if (fn.empty()) return false;
    std::wstring lowFn = ToLowerW(fn);
    if (lowFn.rfind(L"http://", 0) == 0 || lowFn.rfind(L"https://", 0) == 0) {
        return true;
    }
    if (type == L"web" || type == L"webaudio" || type == L"url") {
        if (FileExistsW(fn)) return true;
        return FileExistsW(JoinPathW(ParentDirW(infoPath), fn));
    }
    if (FileExistsW(fn)) return true;
    return FileExistsW(JoinPathW(ParentDirW(infoPath), fn));
}

inline bool IsLivelyTargetValidOnDisk(const std::wstring& targetPath) {
    if (targetPath.empty()) return false;
    std::wstring low = ToLowerW(TrimW(targetPath));
    if (low.rfind(L"http://", 0) == 0 || low.rfind(L"https://", 0) == 0) {
        return true;
    }
    if (DirExistsW(targetPath)) {
        return IsLivelyInfoPackageValidOnDisk(JoinPathW(targetPath, L"LivelyInfo.json"));
    }
    if (low.ends_with(L"livelyinfo.json")) {
        return IsLivelyInfoPackageValidOnDisk(targetPath);
    }
    return FileExistsW(targetPath);
}

inline void AppendLivelyPackagesFromDir(
    const std::wstring& dir,
    std::vector<LivelyWallpaperItem>& outItems) {
    if (dir.empty() || !DirExistsW(dir)) return;
    std::wstring pattern = JoinPathW(dir, L"*");
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) continue;
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        if (_wcsicmp(fd.cFileName, L"static") == 0) continue;
        std::wstring sub = JoinPathW(dir, fd.cFileName);
        std::wstring infoPath = JoinPathW(sub, L"LivelyInfo.json");
        if (FileExistsW(infoPath) && IsLivelyInfoPackageValidOnDisk(infoPath)) {
            LivelyWallpaperItem item;
            if (ParseLivelyInfoFile(infoPath, item)) {
                const std::wstring normTgt = NormalizePathForCompareW(item.targetPath);
                bool dup = false;
                for (const auto& ex : outItems) {
                    if (NormalizePathForCompareW(ex.targetPath) == normTgt) {
                        dup = true;
                        break;
                    }
                }
                if (!dup) {
                    outItems.push_back(std::move(item));
                }
            }
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);
}

inline std::wstring ResolveLivelyDirectMediaTarget(const std::wstring& folderOrFile) {
    if (folderOrFile.empty()) return L"";
    std::wstring infoPath = ToLowerW(folderOrFile).ends_with(L"livelyinfo.json")
        ? folderOrFile
        : JoinPathW(folderOrFile, L"LivelyInfo.json");
    if (!FileExistsW(infoPath)) return L"";
    std::wstring baseDir = ParentDirW(infoPath);
    auto bytes = ReadFileBytesW(infoPath);
    if (bytes.empty()) return L"";
    std::string utf8(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    std::wstring fn = Utf8ToWide(ExtractJsonStringFieldUtf8(utf8, "FileName"));
    if (fn.empty()) return L"";
    if (FileExistsW(fn)) return fn;
    std::wstring combined = JoinPathW(baseDir, fn);
    return FileExistsW(combined) ? combined : L"";
}

inline bool IsLivelyPackageAutoStubDesc(const std::wstring& infoPath) {
    auto bytes = ReadFileBytesW(infoPath);
    if (bytes.empty()) return false;
    std::string utf8(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    const std::wstring desc = TrimW(Utf8ToWide(ExtractJsonStringFieldUtf8(utf8, "Desc")));
    return desc.empty() || desc == L"---";
}

inline std::vector<LivelyWallpaperItem> ScanLivelyLibrary(const SetupEnvironmentInfo& env) {
    std::vector<LivelyWallpaperItem> rawItems;
    AppendLivelyPackagesFromDir(env.livelyLibraryDir, rawItems);
    const std::wstring fallbackDir = GetManagedWallpapersFallbackDir();
    if (!fallbackDir.empty() &&
        NormalizePathForCompareW(fallbackDir) != NormalizePathForCompareW(env.livelyLibraryDir)) {
        AppendLivelyPackagesFromDir(fallbackDir, rawItems);
    }

    // Collapse duplicate Lively library folders (e.g. auto-imported "---" copies)
    // to one canonical entry per underlying media file + size, preferring non-"---" packages.
    struct RankedItem {
        LivelyWallpaperItem item;
        int score = 0;
    };
    std::unordered_map<std::wstring, RankedItem> deduped;
    std::vector<std::wstring> order;
    for (auto& it : rawItems) {
        std::wstring media = ResolveLivelyDirectMediaTarget(it.targetPath);
        std::wstring dedupKey;
        if (!media.empty() && FileExistsW(media)) {
            const std::uint64_t sz = QueryFileSizeBytesW(media);
            dedupKey = L"m|" + ToLowerW(ExtractPathBaseNameW(media)) + L"|" + std::to_wstring(sz);
        } else {
            dedupKey = L"t|" + ToLowerW(TrimW(it.title)) + L"|" + ToLowerW(TrimW(it.type));
        }

        const std::wstring infoPath = JoinPathW(it.targetPath, L"LivelyInfo.json");
        int score = 0;
        if (!IsLivelyPackageAutoStubDesc(infoPath)) score += 4;
        if (!it.thumbnailPath.empty() && FileExistsW(it.thumbnailPath)) score += 2;
        if (!env.livelyLibraryDir.empty() &&
            NormalizePathForCompareW(it.targetPath).rfind(
                NormalizePathForCompareW(env.livelyLibraryDir) + L"\\", 0) == 0) {
            score += 1;
        }

        auto existingIt = deduped.find(dedupKey);
        if (existingIt == deduped.end()) {
            order.push_back(dedupKey);
            deduped.emplace(dedupKey, RankedItem{std::move(it), score});
        } else if (score > existingIt->second.score) {
            existingIt->second.item = std::move(it);
            existingIt->second.score = score;
        }
    }

    std::vector<LivelyWallpaperItem> items;
    items.reserve(order.size());
    for (const auto& k : order) {
        auto it = deduped.find(k);
        if (it != deduped.end()) {
            items.push_back(std::move(it->second.item));
        }
    }

    std::sort(items.begin(), items.end(), [](const LivelyWallpaperItem& a, const LivelyWallpaperItem& b) {
        return ToLowerW(a.title) < ToLowerW(b.title);
    });
    return items;
}

enum class LivelyLayoutState {
    Unknown,
    Empty,
    SingleResolved
};

struct LivelyLayoutSnapshot {
    LivelyLayoutState state = LivelyLayoutState::Unknown;
    LivelyWallpaperItem item;
};

// Only report an empty layout when the JSON is the unambiguous, empty array that
// Lively writes. Any entry that SceneDeck cannot restore (URLs, moved packages,
// malformed metadata, or multiple monitor entries) deliberately remains unknown.
inline LivelyLayoutSnapshot InspectLivelyLayout(const SetupEnvironmentInfo& env) {
    LivelyLayoutSnapshot snapshot;
    if (env.livelyLayoutJsonPath.empty() || !FileExistsW(env.livelyLayoutJsonPath)) {
        return snapshot;
    }
    auto bytes = ReadFileBytesW(env.livelyLayoutJsonPath);
    if (bytes.empty()) return snapshot;
    std::string utf8(reinterpret_cast<const char*>(bytes.data()), bytes.size());

    auto infoPaths = ExtractAllJsonStringFieldsUtf8(utf8, "LivelyInfoPath");
    if (!infoPaths.empty()) {
        if (infoPaths.size() != 1) return snapshot;
        const std::wstring wp = Utf8ToWide(infoPaths.front());
        if (FileExistsW(wp) && IsLivelyInfoPackageValidOnDisk(wp) &&
            ParseLivelyInfoFile(wp, snapshot.item) && !snapshot.item.targetPath.empty()) {
            snapshot.state = LivelyLayoutState::SingleResolved;
        }
        return snapshot;
    }

    auto filePaths = ExtractAllJsonStringFieldsUtf8(utf8, "FilePath");
    if (!filePaths.empty()) {
        if (filePaths.size() != 1) return snapshot;
        const std::wstring fp = Utf8ToWide(filePaths.front());
        if (fp.empty()) return snapshot;
        const std::wstring lowFp = ToLowerW(fp);
        if (lowFp.rfind(L"http://", 0) == 0 || lowFp.rfind(L"https://", 0) == 0) {
            return snapshot;
        }
        const std::wstring siblingInfo = JoinPathW(ParentDirW(fp), L"LivelyInfo.json");
        if (FileExistsW(siblingInfo) && IsLivelyInfoPackageValidOnDisk(siblingInfo) &&
            ParseLivelyInfoFile(siblingInfo, snapshot.item) && !snapshot.item.targetPath.empty()) {
            snapshot.state = LivelyLayoutState::SingleResolved;
            return snapshot;
        }
        if (FileExistsW(fp)) {
            const size_t sl = fp.find_last_of(L"\\/");
            snapshot.item.title = (sl == std::wstring::npos) ? fp : fp.substr(sl + 1);
            snapshot.item.targetPath = fp;
            snapshot.item.thumbnailPath.clear();
            snapshot.item.type = L"video";
            snapshot.state = LivelyLayoutState::SingleResolved;
        }
        return snapshot;
    }

    std::string compact;
    compact.reserve(utf8.size());
    for (unsigned char c : utf8) {
        if (!std::isspace(c)) compact.push_back(static_cast<char>(c));
    }
    if (compact == "[]") {
        snapshot.state = LivelyLayoutState::Empty;
    }
    return snapshot;
}

inline bool DetectCurrentLivelyWallpaper(const SetupEnvironmentInfo& env, LivelyWallpaperItem& outItem) {
    const LivelyLayoutSnapshot snapshot = InspectLivelyLayout(env);
    if (snapshot.state != LivelyLayoutState::SingleResolved) {
        return false;
    }
    outItem = snapshot.item;
    return true;
}

inline bool RecoverMissingWallpaperTarget(const SetupEnvironmentInfo& env, DesktopProfile& prof) {
    if (prof.wallpaperKind == WallpaperKind::Static) {
        if (!prof.wallpaperTarget.empty() && FileExistsW(prof.wallpaperTarget)) {
            return false;
        }
        const std::wstring base = ToLowerW(ExtractPathBaseNameW(prof.wallpaperTarget));
        if (base.empty()) return false;
        const std::wstring staticDir = EnsureManagedStaticWallpapersDir();
        if (!staticDir.empty()) {
            const std::wstring directCand = JoinPathW(staticDir, ExtractPathBaseNameW(prof.wallpaperTarget));
            if (FileExistsW(directCand)) {
                prof.wallpaperTarget = directCand;
                prof.previewImagePath = directCand;
                return true;
            }
            const std::wstring stemLow = ToLowerW(ExtractPathStemW(prof.wallpaperTarget));
            WIN32_FIND_DATAW fd{};
            HANDLE hFind = FindFirstFileW(JoinPathW(staticDir, L"*").c_str(), &fd);
            if (hFind != INVALID_HANDLE_VALUE) {
                std::wstring hit;
                do {
                    if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) continue;
                    std::wstring fn = fd.cFileName;
                    std::wstring fnLow = ToLowerW(fn);
                    if (fnLow == base || (!stemLow.empty() && fnLow.rfind(stemLow + L"_", 0) == 0)) {
                        hit = JoinPathW(staticDir, fn);
                        break;
                    }
                } while (FindNextFileW(hFind, &fd));
                FindClose(hFind);
                if (!hit.empty() && FileExistsW(hit)) {
                    prof.wallpaperTarget = hit;
                    prof.previewImagePath = hit;
                    return true;
                }
            }
        }
        return false;
    }

    if (prof.wallpaperKind != WallpaperKind::Lively || prof.wallpaperTarget.empty()) {
        return false;
    }
    if (IsLivelyTargetValidOnDisk(prof.wallpaperTarget)) {
        return false;
    }

    const std::wstring targetBaseLow = ToLowerW(ExtractPathBaseNameW(prof.wallpaperTarget));
    const std::wstring targetStemLow = ToLowerW(ExtractPathStemW(prof.wallpaperTarget));
    std::wstring titleLow = ToLowerW(TrimW(prof.livelyTitle));
    while (titleLow.size() > 3 && titleLow.ends_with(L"...")) {
        titleLow.resize(titleLow.size() - 3);
    }

    const auto items = ScanLivelyLibrary(env);
    for (const auto& item : items) {
        const std::wstring itemFolderLow = ToLowerW(ExtractPathBaseNameW(item.targetPath));
        const std::wstring mediaFile = ResolveLivelyDirectMediaTarget(item.targetPath);
        const std::wstring mediaBaseLow = ToLowerW(ExtractPathBaseNameW(mediaFile));
        const std::wstring mediaStemLow = ToLowerW(ExtractPathStemW(mediaFile));
        const std::wstring itemTitleLow = ToLowerW(TrimW(item.title));

        const bool titlePrefixMatch =
            (titleLow.size() >= 6 && !itemTitleLow.empty() &&
             (itemTitleLow.rfind(titleLow, 0) == 0 || titleLow.rfind(itemTitleLow, 0) == 0)) ||
            (titleLow.size() >= 6 && !mediaStemLow.empty() &&
             (mediaStemLow.rfind(titleLow, 0) == 0 || titleLow.rfind(mediaStemLow, 0) == 0));

        const bool matched =
            (!targetBaseLow.empty() &&
             (itemFolderLow == targetBaseLow || mediaBaseLow == targetBaseLow)) ||
            (!targetStemLow.empty() && !itemTitleLow.empty() && itemTitleLow == targetStemLow) ||
            (!targetStemLow.empty() && !mediaStemLow.empty() && mediaStemLow == targetStemLow) ||
            (!titleLow.empty() && !itemTitleLow.empty() && itemTitleLow == titleLow) ||
            titlePrefixMatch;
        if (matched) {
            prof.wallpaperTarget = item.targetPath;
            if (!item.title.empty()) prof.livelyTitle = item.title;
            if (!item.thumbnailPath.empty() && FileExistsW(item.thumbnailPath)) {
                prof.previewImagePath = item.thumbnailPath;
            }
            return true;
        }
    }
    return false;
}

namespace setup_detail {

inline constexpr CLSID kClsidWicFactorySetup = {
    0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
inline constexpr IID kIidWicFactorySetup = {
    0xec5ec8a9, 0xc395, 0x4314, {0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70}};
inline constexpr GUID kContainerPngSetup = {
    0x1b7cfaf4, 0x713f, 0x473c, {0xbb, 0xcd, 0x61, 0x37, 0x42, 0x5f, 0xae, 0xaf}};
inline constexpr GUID kWicPixelFormat32bppPbgraSetup = {
    0x6fddc324, 0x4e03, 0x4bfe, {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x10}};
inline constexpr IID kIidIShellItemImageFactorySetup = {
    0xbcc18b79, 0xba16, 0x442f, {0x80, 0xc4, 0x8a, 0x59, 0xc3, 0x0c, 0x46, 0x3b}};
inline constexpr CLSID kClsidFileOpenDialogSetup = {
    0xdc1c5a9c, 0xe88a, 0x4dde, {0xa5, 0xa1, 0x60, 0xf8, 0x2a, 0x20, 0xae, 0xf7}};
inline constexpr IID kIidIFileOpenDialogSetup = {
    0xd57c7288, 0xd4ad, 0x4768, {0xbe, 0x02, 0x9d, 0x96, 0x95, 0x32, 0xd9, 0x60}};

inline constexpr GUID kMfMtMajorTypeSetup = {
    0x48eba18e, 0xf8c9, 0x4687, {0xbf, 0x11, 0x0a, 0x74, 0xc9, 0xf9, 0x6a, 0x8f}};
inline constexpr GUID kMfMtSubtypeSetup = {
    0xf7e34c9a, 0x42e8, 0x4714, {0xb7, 0x4b, 0xcb, 0x29, 0xd7, 0x2c, 0x35, 0xe5}};
inline constexpr GUID kMfMediaTypeVideoSetup = {
    0x73646976, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};
inline constexpr GUID kMfVideoFormatRgb32Setup = {
    0x00000016, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};
inline constexpr GUID kMfMtFrameSizeSetup = {
    0x1652c33d, 0xd6b2, 0x4012, {0xb8, 0x34, 0x72, 0x03, 0x08, 0x49, 0xa3, 0x7d}};
inline constexpr GUID kMfMtDefaultStrideSetup = {
    0x644b4e48, 0x1e02, 0x4516, {0xb0, 0xeb, 0xc0, 0x1c, 0xa9, 0xd4, 0x9a, 0xc6}};
inline constexpr GUID kMfSourceReaderEnableVideoProcSetup = {
    0xfb394f3d, 0xccf1, 0x42ee, {0xbb, 0xb3, 0xf9, 0xb8, 0x45, 0xd5, 0x68, 0x1d}};
inline constexpr IID kIidImf2DBufferSetup = {
    0x7dc9d5f9, 0x9ed9, 0x44ec, {0x9b, 0xbf, 0x06, 0x00, 0xbb, 0x58, 0x9f, 0xbb}};
inline constexpr GUID kMfGuidNullSetup = {
    0x00000000, 0x0000, 0x0000, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}};

struct IShellItemImageFactorySetup : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetImage(SIZE size, int flags, HBITMAP* phbm) = 0;
};

struct ScopedComApt {
    HRESULT hr = E_FAIL;
    bool needUninit = false;
    ScopedComApt() {
        hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        needUninit = SUCCEEDED(hr);
    }
    ~ScopedComApt() {
        if (needUninit) {
            CoUninitialize();
        }
    }
};

struct ScopedComMta {
    HRESULT hr = E_FAIL;
    bool needUninit = false;
    ScopedComMta() {
        hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        needUninit = SUCCEEDED(hr);
    }
    ~ScopedComMta() {
        if (needUninit) {
            CoUninitialize();
        }
    }
};

inline std::uint64_t Fnv1a64W(const std::wstring& s) {
    std::uint64_t h = 14695981039346656037ULL;
    for (wchar_t ch : s) {
        h ^= static_cast<std::uint64_t>(ch);
        h *= 1099511628211ULL;
    }
    return h;
}

inline bool IsLikelyVideoFilePathW(const std::wstring& path) {
    if (path.empty()) return false;
    std::wstring low = ToLowerW(TrimW(path));
    return low.ends_with(L".mp4") || low.ends_with(L".mkv") ||
           low.ends_with(L".webm") || low.ends_with(L".mov") ||
           low.ends_with(L".avi") || low.ends_with(L".m4v") ||
           low.ends_with(L".wmv");
}

inline bool SaveWicSourceAsPng(
    IWICImagingFactory* wic,
    IWICBitmapSource* src,
    UINT dstW,
    UINT dstH,
    const std::wstring& outPngPath) {
    if (!wic || !src || dstW == 0 || dstH == 0 || outPngPath.empty()) return false;

    ComPtr<IWICBitmapScaler> scaler;
    IWICBitmapSource* encodedSrc = src;
    UINT srcW = 0, srcH = 0;
    if (FAILED(src->GetSize(&srcW, &srcH)) || srcW == 0 || srcH == 0) {
        return false;
    }
    if (srcW != dstW || srcH != dstH) {
        if (FAILED(wic->CreateBitmapScaler(scaler.put())) || !scaler ||
            FAILED(scaler->Initialize(src, dstW, dstH, WICBitmapInterpolationModeFant))) {
            return false;
        }
        encodedSrc = scaler.get();
    }

    std::wstring tmpPath = outPngPath + L".tmp";
    bool writeOk = false;
    {
        ComPtr<IWICStream> stream;
        ComPtr<IWICBitmapEncoder> encoder;
        ComPtr<IWICBitmapFrameEncode> frame;
        if (SUCCEEDED(wic->CreateStream(stream.put())) && stream &&
            SUCCEEDED(stream->InitializeFromFilename(tmpPath.c_str(), GENERIC_WRITE)) &&
            SUCCEEDED(wic->CreateEncoder(kContainerPngSetup, nullptr, encoder.put())) && encoder &&
            SUCCEEDED(encoder->Initialize(stream.get(), WICBitmapEncoderNoCache)) &&
            SUCCEEDED(encoder->CreateNewFrame(frame.put(), nullptr)) && frame &&
            SUCCEEDED(frame->Initialize(nullptr))) {
            frame->SetSize(dstW, dstH);
            WICPixelFormatGUID fmt = kWicPixelFormat32bppPbgraSetup;
            frame->SetPixelFormat(&fmt);
            writeOk = SUCCEEDED(frame->WriteSource(encodedSrc, nullptr)) &&
                      SUCCEEDED(frame->Commit()) &&
                      SUCCEEDED(encoder->Commit());
        }
    }
    if (!writeOk) {
        DeleteFileW(tmpPath.c_str());
        return false;
    }
    if (!MoveFileExW(tmpPath.c_str(), outPngPath.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(tmpPath.c_str());
        return false;
    }
    return FileExistsW(outPngPath);
}

inline bool SavePbgraBufferAsPngWic(
    const std::uint8_t* pbgra,
    UINT srcW,
    UINT srcH,
    UINT srcStride,
    const std::wstring& outPngPath) {
    if (!pbgra || srcW == 0 || srcH == 0 || srcStride < srcW * 4u || outPngPath.empty()) {
        return false;
    }
    ScopedComApt com;
    (void)com;
    ComPtr<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(
            kClsidWicFactorySetup, nullptr, CLSCTX_INPROC_SERVER,
            kIidWicFactorySetup, reinterpret_cast<void**>(wic.put()))) ||
        !wic) {
        return false;
    }
    ComPtr<IWICBitmap> wicBmp;
    if (FAILED(wic->CreateBitmapFromMemory(
            srcW, srcH, kWicPixelFormat32bppPbgraSetup,
            srcStride, srcStride * srcH,
            const_cast<BYTE*>(pbgra), wicBmp.put())) ||
        !wicBmp) {
        return false;
    }
    UINT dstW = srcW;
    UINT dstH = srcH;
    if (srcW > 960u) {
        dstW = 960u;
        dstH = std::max<UINT>(1u, (dstW * srcH) / srcW);
    }
    return SaveWicSourceAsPng(wic.get(), wicBmp.get(), dstW, dstH, outPngPath);
}

inline bool ExtractImageFirstFrameToPngWic(const std::wstring& imagePath, const std::wstring& outPngPath) {
    if (imagePath.empty() || outPngPath.empty() || !FileExistsW(imagePath)) return false;
    ScopedComApt com;
    (void)com;
    ComPtr<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(
            kClsidWicFactorySetup, nullptr, CLSCTX_INPROC_SERVER,
            kIidWicFactorySetup, reinterpret_cast<void**>(wic.put()))) ||
        !wic) {
        return false;
    }
    ComPtr<IWICBitmapDecoder> decoder;
    if (FAILED(wic->CreateDecoderFromFilename(
            imagePath.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, decoder.put())) ||
        !decoder) {
        return false;
    }
    ComPtr<IWICBitmapFrameDecode> frame;
    if (FAILED(decoder->GetFrame(0, frame.put())) || !frame) {
        return false;
    }
    ComPtr<IWICFormatConverter> conv;
    if (FAILED(wic->CreateFormatConverter(conv.put())) || !conv ||
        FAILED(conv->Initialize(
            frame.get(), kWicPixelFormat32bppPbgraSetup,
            WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom))) {
        return false;
    }
    UINT srcW = 0, srcH = 0;
    if (FAILED(conv->GetSize(&srcW, &srcH)) || srcW < 16u || srcH < 16u) {
        return false;
    }
    UINT dstW = srcW;
    UINT dstH = srcH;
    if (srcW > 960u) {
        dstW = 960u;
        dstH = std::max<UINT>(1u, (dstW * srcH) / srcW);
    }
    return SaveWicSourceAsPng(wic.get(), conv.get(), dstW, dstH, outPngPath);
}

struct ScopedDllModule {
    HMODULE mod = nullptr;
    bool owned = false;
    ScopedDllModule() = default;
    ~ScopedDllModule() {
        if (owned && mod) {
            FreeLibrary(mod);
        }
    }
    ScopedDllModule(const ScopedDllModule&) = delete;
    ScopedDllModule& operator=(const ScopedDllModule&) = delete;

    HMODULE LoadSystem32(const wchar_t* name) {
        mod = GetModuleHandleW(name);
        if (mod) {
            owned = false;
            return mod;
        }
        mod = LoadLibraryExW(name, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        owned = (mod != nullptr);
        return mod;
    }
};

inline bool ExtractVideoFrameToPngMf(
    const std::wstring& videoPath,
    const std::wstring& outPngPath,
    const std::atomic<bool>* cancelFlag = nullptr) {
    if (videoPath.empty() || outPngPath.empty() || !FileExistsW(videoPath)) return false;
    if (cancelFlag && cancelFlag->load()) return false;

    ScopedDllModule mfPlatMod;
    ScopedDllModule mfRwMod;
    HMODULE hMfPlat = mfPlatMod.LoadSystem32(L"mfplat.dll");
    HMODULE hMfRw = mfRwMod.LoadSystem32(L"mfreadwrite.dll");
    if (!hMfPlat || !hMfRw) return false;

    using PfnMFStartup = HRESULT(WINAPI*)(ULONG, DWORD);
    using PfnMFShutdown = HRESULT(WINAPI*)();
    using PfnMFCreateAttributes = HRESULT(WINAPI*)(IMFAttributes**, UINT32);
    using PfnMFCreateMediaType = HRESULT(WINAPI*)(IMFMediaType**);
    using PfnMFCreateSourceReaderFromURL = HRESULT(WINAPI*)(LPCWSTR, IMFAttributes*, IMFSourceReader**);

    auto pMFStartup = reinterpret_cast<PfnMFStartup>(reinterpret_cast<void*>(GetProcAddress(hMfPlat, "MFStartup")));
    auto pMFShutdown = reinterpret_cast<PfnMFShutdown>(reinterpret_cast<void*>(GetProcAddress(hMfPlat, "MFShutdown")));
    auto pMFCreateAttributes = reinterpret_cast<PfnMFCreateAttributes>(reinterpret_cast<void*>(GetProcAddress(hMfPlat, "MFCreateAttributes")));
    auto pMFCreateMediaType = reinterpret_cast<PfnMFCreateMediaType>(reinterpret_cast<void*>(GetProcAddress(hMfPlat, "MFCreateMediaType")));
    auto pMFCreateReader = reinterpret_cast<PfnMFCreateSourceReaderFromURL>(
        reinterpret_cast<void*>(GetProcAddress(hMfRw, "MFCreateSourceReaderFromURL")));
    if (!pMFStartup || !pMFShutdown || !pMFCreateAttributes || !pMFCreateMediaType || !pMFCreateReader) {
        return false;
    }

    ScopedComApt com;
    (void)com;
    constexpr ULONG kMfSdkVer = (0x0002u << 16) | 0x0070u;
    if (FAILED(pMFStartup(kMfSdkVer, 1u /*MFSTARTUP_NOSOCKET*/))) {
        return false;
    }

    std::vector<std::uint8_t> bestBgra;
    UINT bestW = 0;
    UINT bestH = 0;
    double bestLuma = -1.0;

    {
        ComPtr<IMFAttributes> attrs;
        if (SUCCEEDED(pMFCreateAttributes(attrs.put(), 1)) && attrs) {
            attrs->SetUINT32(kMfSourceReaderEnableVideoProcSetup, TRUE);
        }

        ComPtr<IMFSourceReader> reader;
        if (SUCCEEDED(pMFCreateReader(videoPath.c_str(), attrs.get(), reader.put())) && reader) {
            ComPtr<IMFMediaType> reqType;
            if (SUCCEEDED(pMFCreateMediaType(reqType.put())) && reqType) {
                reqType->SetGUID(kMfMtMajorTypeSetup, kMfMediaTypeVideoSetup);
                reqType->SetGUID(kMfMtSubtypeSetup, kMfVideoFormatRgb32Setup);

                constexpr DWORD vidStream = 0xFFFFFFFCu;  // MF_SOURCE_READER_FIRST_VIDEO_STREAM
                if (SUCCEEDED(reader->SetCurrentMediaType(vidStream, nullptr, reqType.get()))) {
                    auto readVideoDims = [&](UINT& w, UINT& h, LONG& defStride) -> bool {
                        ComPtr<IMFMediaType> outType;
                        if (FAILED(reader->GetCurrentMediaType(vidStream, outType.put())) || !outType) {
                            return false;
                        }
                        UINT64 frameSize = 0;
                        if (FAILED(outType->GetUINT64(kMfMtFrameSizeSetup, &frameSize))) {
                            return false;
                        }
                        w = static_cast<UINT>(frameSize >> 32);
                        h = static_cast<UINT>(frameSize & 0xFFFFFFFFu);
                        if (w < 32u || h < 32u || w > 8192u || h > 8192u) {
                            return false;
                        }
                        UINT32 rawStride = static_cast<UINT32>(w * 4u);
                        if (SUCCEEDED(outType->GetUINT32(kMfMtDefaultStrideSetup, &rawStride))) {
                            defStride = static_cast<LONG>(rawStride);
                        } else {
                            defStride = static_cast<LONG>(w * 4u);
                        }
                        return true;
                    };

                    UINT w = 0, h = 0;
                    LONG defStride = 0;
                    if (readVideoDims(w, h, defStride)) {
                        PROPVARIANT varPos{};
                        varPos.vt = VT_I8;
                        varPos.hVal.QuadPart = 8000000LL;  // ~0.8s in 100ns units
                        reader->SetCurrentPosition(kMfGuidNullSetup, varPos);

                        for (int f = 0; f < 24; ++f) {
                            if (cancelFlag && cancelFlag->load()) {
                                break;
                            }
                            DWORD actualIdx = 0;
                            DWORD streamFlags = 0;
                            LONGLONG ts = 0;
                            ComPtr<IMFSample> sample;
                            HRESULT hrRead = reader->ReadSample(
                                vidStream, 0, &actualIdx, &streamFlags, &ts, sample.put());
                            if (FAILED(hrRead) || (streamFlags & 0x00000001u /*MF_SOURCE_READERF_ERROR*/) != 0) {
                                break;
                            }
                            if ((streamFlags & 0x00000020u /*MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED*/) != 0) {
                                if (!readVideoDims(w, h, defStride)) {
                                    break;
                                }
                            }
                            if (sample) {
                                ComPtr<IMFMediaBuffer> buf;
                                if (SUCCEEDED(sample->ConvertToContiguousBuffer(buf.put())) && buf) {
                                    const size_t rowBytes = static_cast<size_t>(w) * 4u;
                                    std::vector<std::uint8_t> cand(rowBytes * h);
                                    bool copied = false;

                                    ComPtr<IMF2DBuffer> buf2d;
                                    if (SUCCEEDED(buf->QueryInterface(
                                            kIidImf2DBufferSetup, reinterpret_cast<void**>(buf2d.put()))) &&
                                        buf2d) {
                                        BYTE* scan0 = nullptr;
                                        LONG pitch = 0;
                                        if (SUCCEEDED(buf2d->Lock2D(&scan0, &pitch)) && scan0) {
                                            for (UINT y = 0; y < h; ++y) {
                                                const BYTE* srcRow = scan0 + static_cast<std::ptrdiff_t>(y) * pitch;
                                                std::uint8_t* dstRow = cand.data() + static_cast<size_t>(y) * rowBytes;
                                                for (UINT x = 0; x < w; ++x) {
                                                    dstRow[x * 4 + 0] = srcRow[x * 4 + 0];
                                                    dstRow[x * 4 + 1] = srcRow[x * 4 + 1];
                                                    dstRow[x * 4 + 2] = srcRow[x * 4 + 2];
                                                    dstRow[x * 4 + 3] = 255u;
                                                }
                                            }
                                            buf2d->Unlock2D();
                                            copied = true;
                                        }
                                    }

                                    if (!copied) {
                                        BYTE* pData = nullptr;
                                        DWORD cbLen = 0;
                                        if (SUCCEEDED(buf->Lock(&pData, nullptr, &cbLen)) && pData) {
                                            const LONG absStride = (defStride >= 0) ? defStride : -defStride;
                                            const DWORD minRowBytes = static_cast<DWORD>(rowBytes);
                                            const DWORD strideEff = (absStride >= static_cast<LONG>(minRowBytes))
                                                ? static_cast<DWORD>(absStride)
                                                : minRowBytes;
                                            if (static_cast<std::uint64_t>(cbLen) >=
                                                static_cast<std::uint64_t>(strideEff) * h) {
                                                for (UINT y = 0; y < h; ++y) {
                                                    const UINT srcY = (defStride < 0) ? (h - 1u - y) : y;
                                                    const BYTE* srcRow = pData + static_cast<size_t>(srcY) * strideEff;
                                                    std::uint8_t* dstRow = cand.data() + static_cast<size_t>(y) * rowBytes;
                                                    for (UINT x = 0; x < w; ++x) {
                                                        dstRow[x * 4 + 0] = srcRow[x * 4 + 0];
                                                        dstRow[x * 4 + 1] = srcRow[x * 4 + 1];
                                                        dstRow[x * 4 + 2] = srcRow[x * 4 + 2];
                                                        dstRow[x * 4 + 3] = 255u;
                                                    }
                                                }
                                                copied = true;
                                            }
                                            buf->Unlock();
                                        }
                                    }

                                    if (copied) {
                                        double sum = 0.0;
                                        size_t cnt = 0;
                                        const UINT stepY = std::max<UINT>(1u, h / 24u);
                                        const UINT stepX = std::max<UINT>(1u, w / 32u);
                                        for (UINT y = 0; y < h; y += stepY) {
                                            const std::uint8_t* row = cand.data() + static_cast<size_t>(y) * rowBytes;
                                            for (UINT x = 0; x < w; x += stepX) {
                                                sum += static_cast<double>(row[x * 4 + 0]) +
                                                       static_cast<double>(row[x * 4 + 1]) +
                                                       static_cast<double>(row[x * 4 + 2]);
                                                cnt += 3;
                                            }
                                        }
                                        const double avgChan = (cnt > 0) ? (sum / static_cast<double>(cnt)) : 0.0;
                                        if (avgChan > bestLuma) {
                                            bestLuma = avgChan;
                                            bestW = w;
                                            bestH = h;
                                            bestBgra = std::move(cand);
                                        }
                                        if (avgChan >= 12.0) {
                                            break;
                                        }
                                    }
                                }
                            }
                            if ((streamFlags & 0x00000002u /*MF_SOURCE_READERF_ENDOFSTREAM*/) != 0) {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    pMFShutdown();

    if (cancelFlag && cancelFlag->load()) {
        return false;
    }
    if (!bestBgra.empty() && bestW > 0 && bestH > 0) {
        return SavePbgraBufferAsPngWic(bestBgra.data(), bestW, bestH, bestW * 4u, outPngPath);
    }
    return false;
}

inline bool SaveHbitmapAsPngWic(HBITMAP hbm, const std::wstring& outPngPath) {
    if (!hbm || outPngPath.empty()) return false;
    BITMAP bm{};
    if (GetObjectW(hbm, sizeof(bm), &bm) == 0 || bm.bmWidth <= 0 || bm.bmHeight <= 0) {
        return false;
    }

    ComPtr<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(
            kClsidWicFactorySetup, nullptr, CLSCTX_INPROC_SERVER,
            kIidWicFactorySetup, reinterpret_cast<void**>(wic.put()))) ||
        !wic) {
        return false;
    }

    ComPtr<IWICBitmap> wicBmp;
    if (FAILED(wic->CreateBitmapFromHBITMAP(hbm, nullptr, WICBitmapIgnoreAlpha, wicBmp.put())) || !wicBmp) {
        return false;
    }

    return SaveWicSourceAsPng(
        wic.get(), wicBmp.get(),
        static_cast<UINT>(bm.bmWidth), static_cast<UINT>(bm.bmHeight), outPngPath);
}

inline bool IsDarkMonochromeCutoutIconWic(const std::wstring& imagePath) {
    if (imagePath.empty() || !FileExistsW(imagePath)) {
        return false;
    }
    const std::wstring key = NormalizePathForCompareW(imagePath);

#if defined(__clang__)
    [[clang::no_destroy]] static std::mutex s_mu;
    [[clang::no_destroy]] static std::unordered_map<std::wstring, bool> s_cache;
#else
    static std::mutex s_mu;
    static std::unordered_map<std::wstring, bool> s_cache;
#endif
    {
        std::lock_guard<std::mutex> lk(s_mu);
        auto it = s_cache.find(key);
        if (it != s_cache.end()) {
            return it->second;
        }
    }

    bool isCutout = false;
    ComPtr<IWICImagingFactory> wic;
    if (SUCCEEDED(CoCreateInstance(
            kClsidWicFactorySetup, nullptr, CLSCTX_INPROC_SERVER,
            kIidWicFactorySetup, reinterpret_cast<void**>(wic.put()))) &&
        wic) {
        ComPtr<IWICBitmapDecoder> decoder;
        if (SUCCEEDED(wic->CreateDecoderFromFilename(
                imagePath.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, decoder.put())) &&
            decoder) {
            ComPtr<IWICBitmapFrameDecode> frame;
            if (SUCCEEDED(decoder->GetFrame(0, frame.put())) && frame) {
                UINT srcW = 0, srcH = 0;
                if (SUCCEEDED(frame->GetSize(&srcW, &srcH)) && srcW >= 8 && srcW <= 2048 && srcH >= 8 && srcH <= 2048) {
                    ComPtr<IWICFormatConverter> conv;
                    if (SUCCEEDED(wic->CreateFormatConverter(conv.put())) && conv &&
                        SUCCEEDED(conv->Initialize(
                            frame.get(), kWicPixelFormat32bppPbgraSetup,
                            WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom))) {
                        UINT sampleW = srcW;
                        UINT sampleH = srcH;
                        ComPtr<IWICBitmapScaler> scaler;
                        IWICBitmapSource* sampleSrc = conv.get();
                        if (srcW > 96u || srcH > 96u) {
                            if (srcW >= srcH) {
                                sampleW = 96u;
                                sampleH = std::max<UINT>(8u, (96u * srcH) / srcW);
                            } else {
                                sampleH = 96u;
                                sampleW = std::max<UINT>(8u, (96u * srcW) / srcH);
                            }
                            if (SUCCEEDED(wic->CreateBitmapScaler(scaler.put())) && scaler &&
                                SUCCEEDED(scaler->Initialize(
                                    conv.get(), sampleW, sampleH, WICBitmapInterpolationModeLinear))) {
                                sampleSrc = scaler.get();
                            } else {
                                sampleW = srcW;
                                sampleH = srcH;
                            }
                        }

                        const UINT stride = sampleW * 4u;
                        std::vector<std::uint8_t> px(static_cast<size_t>(stride) * sampleH);
                        if (SUCCEEDED(sampleSrc->CopyPixels(nullptr, stride, static_cast<UINT>(px.size()), px.data()))) {
                            const size_t total = static_cast<size_t>(sampleW) * sampleH;
                            size_t transparentCount = 0;
                            size_t visibleCount = 0;
                            size_t darkVisibleCount = 0;
                            for (size_t i = 0; i < total; ++i) {
                                const std::uint32_t b = px[i * 4 + 0];
                                const std::uint32_t g = px[i * 4 + 1];
                                const std::uint32_t r = px[i * 4 + 2];
                                const std::uint32_t a = px[i * 4 + 3];
                                if (a < 245u) {
                                    ++transparentCount;
                                }
                                if (a >= 24u) {
                                    ++visibleCount;
                                    const std::uint32_t ur = std::min<std::uint32_t>(255u, (r * 255u) / a);
                                    const std::uint32_t ug = std::min<std::uint32_t>(255u, (g * 255u) / a);
                                    const std::uint32_t ub = std::min<std::uint32_t>(255u, (b * 255u) / a);
                                    const std::uint32_t maxC = std::max({ur, ug, ub});
                                    const std::uint32_t minC = std::min({ur, ug, ub});
                                    if (ur <= 85u && ug <= 85u && ub <= 85u && (maxC - minC) <= 36u) {
                                        ++darkVisibleCount;
                                    }
                                }
                            }
                            if (transparentCount * 100u >= total * 2u &&
                                visibleCount > 0 &&
                                darkVisibleCount * 100u >= visibleCount * 75u) {
                                isCutout = true;
                            }
                        }
                    }
                }
            }
        }
    }

    {
        std::lock_guard<std::mutex> lk(s_mu);
        if (s_cache.size() > 512) {
            s_cache.clear();
        }
        s_cache[key] = isCutout;
    }
    return isCutout;
}

}  // namespace setup_detail

inline void PruneCacheDirectory(const std::wstring& cacheDir, size_t maxEntries = 48) {
    if (cacheDir.empty() || !DirExistsW(cacheDir)) return;
    struct CacheEntryStamp {
        std::wstring path;
        ULARGE_INTEGER writeTime{};
    };
    std::vector<CacheEntryStamp> entries;
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(JoinPathW(cacheDir, L"wp_*.png").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) continue;
        CacheEntryStamp es;
        es.path = JoinPathW(cacheDir, fd.cFileName);
        es.writeTime.LowPart = fd.ftLastWriteTime.dwLowDateTime;
        es.writeTime.HighPart = fd.ftLastWriteTime.dwHighDateTime;
        entries.push_back(std::move(es));
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);

    if (entries.size() <= maxEntries) return;
    std::sort(entries.begin(), entries.end(), [](const CacheEntryStamp& a, const CacheEntryStamp& b) {
        return a.writeTime.QuadPart > b.writeTime.QuadPart;
    });
    for (size_t i = maxEntries; i < entries.size(); ++i) {
        DeleteFileW(entries[i].path.c_str());
    }
}

inline bool EnsureLivelyStillFrameCachePath(
    const std::wstring& targetPath,
    std::wstring& outPngPath,
    bool allowHeavyExtract = true,
    const std::atomic<bool>* cancelFlag = nullptr) {
    outPngPath.clear();
    if (targetPath.empty() || (cancelFlag && cancelFlag->load())) return false;

    std::wstring mediaPath = targetPath;
    if (IsLikelyImageFilePathW(mediaPath) && FileExistsW(mediaPath)) {
        outPngPath = mediaPath;
        return true;
    }

    if (DirExistsW(targetPath) || ToLowerW(targetPath).ends_with(L"livelyinfo.json")) {
        std::wstring infoPath = ToLowerW(targetPath).ends_with(L"livelyinfo.json")
            ? targetPath
            : JoinPathW(targetPath, L"LivelyInfo.json");
        LivelyWallpaperItem item{};
        if (FileExistsW(infoPath) && ParseLivelyInfoFile(infoPath, item)) {
            if (!item.thumbnailPath.empty() && FileExistsW(item.thumbnailPath)) {
                outPngPath = item.thumbnailPath;
                return true;
            }
        }
        std::wstring directMedia = ResolveLivelyDirectMediaTarget(targetPath);
        if (directMedia.empty()) return false;
        mediaPath = directMedia;
    }

    if (IsLikelyImageFilePathW(mediaPath) && FileExistsW(mediaPath)) {
        outPngPath = mediaPath;
        return true;
    }
    if (!FileExistsW(mediaPath)) {
        return false;
    }

    const std::wstring baseDir = GetModDataRootDir();
    if (baseDir.empty()) return false;
    const std::wstring cacheDir = JoinPathW(baseDir, L"cache");
    if (!allowHeavyExtract && !DirExistsW(cacheDir)) {
        return false;
    }
    if (!CreateDirectoryRecursiveW(cacheDir)) return false;

    WIN32_FILE_ATTRIBUTE_DATA fad{};
    std::uint64_t sig = setup_detail::Fnv1a64W(NormalizePathForCompareW(mediaPath));
    if (GetFileAttributesExW(mediaPath.c_str(), GetFileExInfoStandard, &fad)) {
        sig ^= (static_cast<std::uint64_t>(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
        sig *= 1099511628211ULL;
        sig ^= (static_cast<std::uint64_t>(fad.ftLastWriteTime.dwHighDateTime) << 32) |
               fad.ftLastWriteTime.dwLowDateTime;
    }
    wchar_t fname[48]{};
    std::swprintf(fname, 48, L"wp_%016llx.png", static_cast<unsigned long long>(sig));
    std::wstring cacheFile = JoinPathW(cacheDir, fname);
    if (FileExistsW(cacheFile)) {
        outPngPath = cacheFile;
        return true;
    }
    if (!allowHeavyExtract) {
        return false;
    }

    PruneCacheDirectory(cacheDir, 47);

    // 1. Primary video extractor via Media Foundation (0.8s seek + non-black frame check)
    if (cancelFlag && cancelFlag->load()) return false;
    if (setup_detail::IsLikelyVideoFilePathW(mediaPath) &&
        setup_detail::ExtractVideoFrameToPngMf(mediaPath, cacheFile, cancelFlag)) {
        outPngPath = cacheFile;
        return true;
    }

    // 2. Animated image / GIF first frame via WIC
    if (cancelFlag && cancelFlag->load()) return false;
    if (setup_detail::ExtractImageFirstFrameToPngWic(mediaPath, cacheFile)) {
        outPngPath = cacheFile;
        return true;
    }

    // 3. Fallback: Explorer shell thumbnail cache
    if (cancelFlag && cancelFlag->load()) return false;
    using PfnSHCreateItemFromParsingName = HRESULT(WINAPI*)(PCWSTR, IBindCtx*, REFIID, void**);
    setup_detail::ScopedDllModule shellMod;
    HMODULE hShell32 = shellMod.LoadSystem32(L"shell32.dll");
    if (!hShell32) return false;
    auto pSHCreate = reinterpret_cast<PfnSHCreateItemFromParsingName>(
        reinterpret_cast<void*>(GetProcAddress(hShell32, "SHCreateItemFromParsingName")));
    if (!pSHCreate) return false;

    ComPtr<setup_detail::IShellItemImageFactorySetup> imgFactory;
    HRESULT hrCreate = pSHCreate(
        mediaPath.c_str(),
        nullptr,
        setup_detail::kIidIShellItemImageFactorySetup,
        reinterpret_cast<void**>(imgFactory.put()));
    if (FAILED(hrCreate) || !imgFactory || (cancelFlag && cancelFlag->load())) {
        return false;
    }

    HBITMAP hbm = nullptr;
    // 0x09 = SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY, 0x08 = SIIGBF_THUMBNAILONLY
    if (FAILED(imgFactory->GetImage(SIZE{1366, 768}, 0x09, &hbm)) || !hbm) {
        if (cancelFlag && cancelFlag->load()) return false;
        if (FAILED(imgFactory->GetImage(SIZE{960, 540}, 0x08, &hbm)) || !hbm) {
            if (cancelFlag && cancelFlag->load()) return false;
            if (FAILED(imgFactory->GetImage(SIZE{512, 288}, 0x08, &hbm)) || !hbm) {
                return false;
            }
        }
    }

    BITMAP bm{};
    bool saved = false;
    if (!(cancelFlag && cancelFlag->load()) &&
        GetObjectW(hbm, sizeof(bm), &bm) != 0 && bm.bmWidth >= 96 && bm.bmHeight >= 54) {
        saved = setup_detail::SaveHbitmapAsPngWic(hbm, cacheFile);
    }
    DeleteObject(hbm);

    if (saved) {
        outPngPath = cacheFile;
        return true;
    }
    return false;
}

inline DWORD CALLBACK CopyCancelProgressRoutine(
    LARGE_INTEGER,
    LARGE_INTEGER,
    LARGE_INTEGER,
    LARGE_INTEGER,
    DWORD,
    DWORD,
    HANDLE,
    HANDLE,
    LPVOID lpData) {
    const auto* cancelFlag = static_cast<const std::atomic<bool>*>(lpData);
    if (cancelFlag && cancelFlag->load()) {
        return PROGRESS_CANCEL;
    }
    return PROGRESS_CONTINUE;
}

inline bool CopyFileCancelableW(
    const std::wstring& srcPath,
    const std::wstring& dstPath,
    const std::atomic<bool>* cancelFlag = nullptr) {
    if (cancelFlag && cancelFlag->load()) return false;
    BOOL cancelBool = FALSE;
    return CopyFileExW(
        srcPath.c_str(),
        dstPath.c_str(),
        cancelFlag ? &CopyCancelProgressRoutine : nullptr,
        const_cast<std::atomic<bool>*>(cancelFlag),
        &cancelBool,
        0) != FALSE;
}

inline bool IsDedicatedHtmlBundleFolderSafe(const std::wstring& srcDir) {
    if (srcDir.empty() || !DirExistsW(srcDir)) return false;
    std::wstring norm = NormalizePathForCompareW(srcDir);
    if (norm.size() <= 3) return false;  // Drive root or UNC root
    auto checkForbidden = [&](const std::wstring& cand) {
        return !cand.empty() && NormalizePathForCompareW(cand) == norm;
    };
    const std::wstring userProf = GetEnvW(L"USERPROFILE");
    if (checkForbidden(userProf) ||
        checkForbidden(GetEnvW(L"LOCALAPPDATA")) ||
        checkForbidden(GetEnvW(L"APPDATA")) ||
        checkForbidden(GetEnvW(L"TEMP")) ||
        checkForbidden(GetEnvW(L"TMP")) ||
        checkForbidden(GetEnvW(L"OneDrive")) ||
        checkForbidden(GetEnvW(L"OneDriveCommercial")) ||
        checkForbidden(GetEnvW(L"OneDriveConsumer"))) {
        return false;
    }
    if (!userProf.empty()) {
        const wchar_t* userFolders[] = {
            L"Desktop", L"Downloads", L"Documents", L"Pictures", L"Videos", L"Music", L"OneDrive"
        };
        for (const wchar_t* uf : userFolders) {
            if (checkForbidden(JoinPathW(userProf, uf))) return false;
        }
    }

    // Check KNOWNFOLDERIDs (catches OneDrive-redirected Desktop/Documents/Pictures/etc.)
    using ShGetKnownFolderPathFn = HRESULT(WINAPI*)(const GUID&, DWORD, HANDLE, PWSTR*);
    if (auto pShGetKnown = LoadProcDynamic<ShGetKnownFolderPathFn>(L"shell32.dll", "SHGetKnownFolderPath")) {
        static constexpr GUID kBlockedKnownFolders[] = {
            {0xB4BFCC3A, 0xDB2C, 0x424C, {0xB0, 0x29, 0x7F, 0xE9, 0x9A, 0x87, 0xC6, 0x41}},  // Desktop
            {0xFDD39AD0, 0x238F, 0x46AF, {0xAD, 0xB4, 0x6C, 0x85, 0x48, 0x03, 0x69, 0xC7}},  // Documents
            {0x374DE290, 0x123F, 0x4565, {0x91, 0x64, 0x39, 0xC4, 0x92, 0x5E, 0x46, 0x7B}},  // Downloads
            {0x33E28130, 0x4E1E, 0x4676, {0x83, 0x5A, 0x98, 0x39, 0x5C, 0x3B, 0xC3, 0xBB}},  // Pictures
            {0x18989B1D, 0x99B5, 0x455B, {0x84, 0x1C, 0xAB, 0x7C, 0x74, 0xE4, 0xDD, 0xFC}},  // Videos
            {0x4BD8D571, 0x6D19, 0x48D3, {0xBE, 0x97, 0x42, 0x22, 0x20, 0x08, 0x0E, 0x43}},  // Music
            {0x5E6C858F, 0x0E22, 0x4760, {0x9A, 0xFE, 0xEA, 0x33, 0x17, 0xB6, 0x71, 0x73}},  // Profile
            {0xF1B32785, 0x6FBA, 0x4FCF, {0x9D, 0x55, 0x7B, 0x8E, 0x7F, 0x15, 0x70, 0x91}},  // LocalAppData
            {0x3EB685DB, 0x65F9, 0x4CF6, {0xA0, 0x3A, 0xE3, 0xEF, 0x65, 0x72, 0x9F, 0x3D}},  // RoamingAppData
        };
        for (const auto& kf : kBlockedKnownFolders) {
            PWSTR kfPath = nullptr;
            if (SUCCEEDED(pShGetKnown(kf, 0, nullptr, &kfPath)) && kfPath) {
                const bool blocked = checkForbidden(kfPath);
                CoTaskMemFree(kfPath);
                if (blocked) return false;
            }
        }
    }

    // Measure bounded size & count recursively before deciding to copy
    size_t fileCount = 0;
    std::uint64_t totalBytes = 0;
    std::function<bool(const std::wstring&, int)> inspectDir = [&](const std::wstring& d, int depth) -> bool {
        if (depth > 4) return false;
        WIN32_FIND_DATAW fd{};
        HANDLE hFind = FindFirstFileW(JoinPathW(d, L"*").c_str(), &fd);
        if (hFind == INVALID_HANDLE_VALUE) return true;
        bool ok = true;
        do {
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) continue;
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
                if (_wcsicmp(fd.cFileName, L".git") == 0 || _wcsicmp(fd.cFileName, L"node_modules") == 0) continue;
                if (!inspectDir(JoinPathW(d, fd.cFileName), depth + 1)) {
                    ok = false;
                    break;
                }
            } else {
                ++fileCount;
                totalBytes += (static_cast<std::uint64_t>(fd.nFileSizeHigh) << 32) | fd.nFileSizeLow;
                if (fileCount > 128u || totalBytes > 32ULL * 1024ULL * 1024ULL) {
                    ok = false;
                    break;
                }
            }
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
        return ok;
    };
    return inspectDir(srcDir, 0);
}

inline bool CopyFolderContentsBoundedW(
    const std::wstring& srcDir,
    const std::wstring& dstDir,
    int depth = 0,
    const std::atomic<bool>* cancelFlag = nullptr) {
    if ((cancelFlag && cancelFlag->load()) || depth > 4 || !CreateDirectoryRecursiveW(dstDir)) return false;
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(JoinPathW(srcDir, L"*").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return false;
    bool ok = true;
    do {
        if (cancelFlag && cancelFlag->load()) {
            ok = false;
            break;
        }
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) continue;
        const std::wstring sPath = JoinPathW(srcDir, fd.cFileName);
        const std::wstring dPath = JoinPathW(dstDir, fd.cFileName);
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            if (_wcsicmp(fd.cFileName, L".git") == 0 || _wcsicmp(fd.cFileName, L"node_modules") == 0) continue;
            if (!CopyFolderContentsBoundedW(sPath, dPath, depth + 1, cancelFlag)) {
                ok = false;
                break;
            }
        } else {
            if (!CopyFileCancelableW(sPath, dPath, cancelFlag)) {
                ok = false;
                break;
            }
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);
    return ok;
}

inline bool ImportMediaIntoLivelyLibrary(
    const SetupEnvironmentInfo& env,
    const std::wstring& srcPath,
    LivelyWallpaperItem& outItem,
    const std::atomic<bool>* cancelFlag = nullptr) {
    outItem = LivelyWallpaperItem{};
    if (srcPath.empty() || (cancelFlag && cancelFlag->load())) return false;

    const std::wstring destLibDir = ResolveOrCreateManagedLivelyLibraryDir(env);
    const std::wstring fallbackLibDir = GetManagedWallpapersFallbackDir();

    auto isInsideManagedDir = [&](const std::wstring& folderPath) -> bool {
        const std::wstring nf = NormalizePathForCompareW(folderPath);
        if (!destLibDir.empty() && nf.rfind(NormalizePathForCompareW(destLibDir) + L"\\", 0) == 0) {
            return true;
        }
        if (!fallbackLibDir.empty() && nf.rfind(NormalizePathForCompareW(fallbackLibDir) + L"\\", 0) == 0) {
            return true;
        }
        return false;
    };

    if (ToLowerW(srcPath).ends_with(L"livelyinfo.json") || DirExistsW(srcPath)) {
        const std::wstring infoPath = ToLowerW(srcPath).ends_with(L"livelyinfo.json")
            ? srcPath
            : JoinPathW(srcPath, L"LivelyInfo.json");
        const std::wstring folder = ParentDirW(infoPath);
        if (FileExistsW(infoPath) && IsLivelyInfoPackageValidOnDisk(infoPath) &&
            isInsideManagedDir(folder) && ParseLivelyInfoFile(infoPath, outItem)) {
            return true;
        }
        const std::wstring resolvedMedia = ResolveLivelyDirectMediaTarget(folder);
        if (!resolvedMedia.empty() && FileExistsW(resolvedMedia)) {
            return ImportMediaIntoLivelyLibrary(env, resolvedMedia, outItem, cancelFlag);
        }
        if (FileExistsW(infoPath) && ParseLivelyInfoFile(infoPath, outItem)) {
            return true;
        }
        return false;
    }

    if (!FileExistsW(srcPath)) return false;

    // If the file already sits inside a valid Lively library package, reuse it directly
    const std::wstring parentInfo = JoinPathW(ParentDirW(srcPath), L"LivelyInfo.json");
    if (FileExistsW(parentInfo) && isInsideManagedDir(ParentDirW(srcPath)) &&
        IsLivelyInfoPackageValidOnDisk(parentInfo) && ParseLivelyInfoFile(parentInfo, outItem)) {
        return true;
    }

    if (destLibDir.empty()) return false;

    const std::wstring srcBase = ExtractPathBaseNameW(srcPath);
    const std::wstring srcStem = ExtractPathStemW(srcPath);
    const std::uint64_t srcSize = QueryFileSizeBytesW(srcPath);
    const std::wstring srcBaseLow = ToLowerW(srcBase);

    // Deduplicate against existing Lively/managed library items matching basename + non-zero size
    const auto existingItems = ScanLivelyLibrary(env);
    for (const auto& ex : existingItems) {
        if (cancelFlag && cancelFlag->load()) return false;
        const std::wstring exMedia = ResolveLivelyDirectMediaTarget(ex.targetPath);
        if (!exMedia.empty() && FileExistsW(exMedia) &&
            ToLowerW(ExtractPathBaseNameW(exMedia)) == srcBaseLow &&
            (srcSize > 0 && QueryFileSizeBytesW(exMedia) == srcSize)) {
            outItem = ex;
            return true;
        }
    }

    if (cancelFlag && cancelFlag->load()) return false;

    const std::wstring sigInput = NormalizePathForCompareW(srcPath) + L"#" + std::to_wstring(srcSize);
    const std::uint64_t hashVal = setup_detail::Fnv1a64W(sigInput);
    const std::wstring pkgFolderName = CreateLibraryFolderSlug(srcStem.empty() ? srcBase : srcStem, hashVal);
    const std::wstring pkgDir = JoinPathW(destLibDir, pkgFolderName);
    if (!CreateDirectoryRecursiveW(pkgDir)) {
        return false;
    }

    const std::wstring type = InferLivelyWallpaperTypeFromFileName(srcBase);
    bool isAbsoluteRef = false;
    std::wstring manifestFileName = srcBase;
    std::wstring mediaForThumb = JoinPathW(pkgDir, srcBase);

    if (type == L"web") {
        const std::wstring srcDir = ParentDirW(srcPath);
        if (IsDedicatedHtmlBundleFolderSafe(srcDir) && CopyFolderContentsBoundedW(srcDir, pkgDir, 0, cancelFlag)) {
            isAbsoluteRef = false;
        } else if (cancelFlag && cancelFlag->load()) {
            return false;
        } else {
            // Do not orphan HTML files from shared/huge directories like Downloads/Desktop: point Lively directly.
            isAbsoluteRef = true;
            manifestFileName = srcPath;
            mediaForThumb = srcPath;
        }
    } else {
        if (!FileExistsW(mediaForThumb) || (srcSize > 0 && QueryFileSizeBytesW(mediaForThumb) != srcSize)) {
            if (!CopyFileCancelableW(srcPath, mediaForThumb, cancelFlag)) {
                return false;
            }
        }
    }

    if (cancelFlag && cancelFlag->load()) return false;

    std::wstring thumbRel;
    std::wstring stillFrame;
    if (EnsureLivelyStillFrameCachePath(mediaForThumb, stillFrame) &&
        !stillFrame.empty() && FileExistsW(stillFrame)) {
        if (!isAbsoluteRef && NormalizePathForCompareW(stillFrame) == NormalizePathForCompareW(mediaForThumb)) {
            thumbRel = srcBase;
        } else {
            const std::wstring destThumb = JoinPathW(pkgDir, L"thumb.png");
            if (CopyFileCancelableW(stillFrame, destThumb, cancelFlag)) {
                thumbRel = L"thumb.png";
            }
        }
    }

    const std::wstring title = srcStem.empty() ? srcBase : srcStem;
    const std::wstring infoPath = JoinPathW(pkgDir, L"LivelyInfo.json");
    const std::string json = BuildLivelyInfoJsonUtf8(title, manifestFileName, type, thumbRel, isAbsoluteRef);
    if (!WriteFileBytesAtomicW(infoPath, json.data(), json.size())) {
        return false;
    }

    return ParseLivelyInfoFile(infoPath, outItem);
}

inline bool ImportStaticWallpaperToManagedStore(
    const std::wstring& srcPath,
    std::wstring& outManagedPath,
    const std::atomic<bool>* cancelFlag = nullptr) {
    outManagedPath.clear();
    if (srcPath.empty() || !FileExistsW(srcPath) || (cancelFlag && cancelFlag->load())) return false;
    const std::wstring staticDir = EnsureManagedStaticWallpapersDir();
    if (staticDir.empty()) return false;

    if (NormalizePathForCompareW(ParentDirW(srcPath)) == NormalizePathForCompareW(staticDir)) {
        outManagedPath = srcPath;
        return true;
    }

    const std::wstring base = ExtractPathBaseNameW(srcPath);
    const std::wstring stem = ExtractPathStemW(srcPath);
    std::wstring ext;
    const size_t dot = base.find_last_of(L'.');
    if (dot != std::wstring::npos) {
        ext = base.substr(dot);
    }
    const std::uint64_t srcSize = QueryFileSizeBytesW(srcPath);
    const std::uint64_t hashVal = setup_detail::Fnv1a64W(
        NormalizePathForCompareW(srcPath) + L"#" + std::to_wstring(srcSize));
    wchar_t suffix[16]{};
    std::swprintf(suffix, 16, L"_%08x", static_cast<unsigned int>(hashVal & 0xFFFFFFFFu));
    const std::wstring destFile = JoinPathW(staticDir, (stem.empty() ? L"wallpaper" : stem) + suffix + ext);
    if (FileExistsW(destFile) && (srcSize > 0 && QueryFileSizeBytesW(destFile) == srcSize)) {
        outManagedPath = destFile;
        return true;
    }
    if (!CopyFileCancelableW(srcPath, destFile, cancelFlag)) {
        return false;
    }
    outManagedPath = destFile;
    return true;
}

struct SlideshowCandidate {
    std::wstring targetPath;
    std::wstring title;
    std::wstring thumbnailPath;
    bool isLivelyOrVideo = false;
};

inline bool IsLikelyGifFilePathW(const std::wstring& path) {
    return ToLowerW(TrimW(path)).ends_with(L".gif");
}

inline std::vector<SlideshowCandidate> ScanSlideshowCandidates(
    const SetupEnvironmentInfo& env,
    const std::wstring& target) {
    std::vector<SlideshowCandidate> out;
    if (IsLivelyLibrarySlideshowTarget(target)) {
        auto items = ScanLivelyLibrary(env);
        out.reserve(items.size());
        for (auto& item : items) {
            SlideshowCandidate c;
            c.targetPath = std::move(item.targetPath);
            c.title = std::move(item.title);
            c.thumbnailPath = std::move(item.thumbnailPath);
            c.isLivelyOrVideo = true;
            out.push_back(std::move(c));
        }
        return out;
    }

    if (!DirExistsW(target)) {
        return out;
    }

    std::vector<std::wstring> fileNames;
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(JoinPathW(target, L"*").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        return out;
    }
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) continue;
        std::wstring fn = fd.cFileName;
        if (IsLikelyImageFilePathW(fn) ||
            setup_detail::IsLikelyVideoFilePathW(fn) ||
            IsLikelyGifFilePathW(fn)) {
            fileNames.push_back(std::move(fn));
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);

    std::sort(fileNames.begin(), fileNames.end(), [](const std::wstring& a, const std::wstring& b) {
        return ToLowerW(a) < ToLowerW(b);
    });
    if (fileNames.size() > 512) {
        fileNames.resize(512);
    }

    out.reserve(fileNames.size());
    for (const auto& fn : fileNames) {
        const std::wstring full = JoinPathW(target, fn);
        const bool isImg = IsLikelyImageFilePathW(fn);
        SlideshowCandidate c;
        c.targetPath = full;
        c.title = ExtractPathStemW(fn);
        if (c.title.empty()) c.title = fn;
        if (isImg) {
            c.thumbnailPath = full;
            c.isLivelyOrVideo = false;
        } else {
            c.isLivelyOrVideo = true;
        }
        out.push_back(std::move(c));
    }
    return out;
}

inline std::vector<RainmeterLayoutInfo> ScanRainmeterLayouts(const SetupEnvironmentInfo& env) {
    std::vector<RainmeterLayoutInfo> out;
    if (env.rainmeterLayoutsDir.empty() || !DirExistsW(env.rainmeterLayoutsDir)) {
        return out;
    }
    std::wstring pattern = JoinPathW(env.rainmeterLayoutsDir, L"*");
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        return out;
    }
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) continue;
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        std::wstring name = fd.cFileName;
        std::wstring iniPath = JoinPathW(JoinPathW(env.rainmeterLayoutsDir, name), L"Rainmeter.ini");
        if (FileExistsW(iniPath)) {
            RainmeterLayoutInfo info;
            info.name = name;
            info.iniPath = iniPath;
            info.isManagedSnapshot = (name.rfind(L"SD_", 0) == 0 || name.rfind(L"AL_", 0) == 0);
            std::wstring txt = ReadTextFileAutoW(iniPath);
            info.activeSkinCount = static_cast<int>(ParseActiveRainmeterConfigs(txt).size());
            out.push_back(std::move(info));
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);

    std::sort(out.begin(), out.end(), [](const RainmeterLayoutInfo& a, const RainmeterLayoutInfo& b) {
        return ToLowerW(a.name) < ToLowerW(b.name);
    });
    return out;
}

inline bool CaptureLiveRainmeterLayout(
    const SetupEnvironmentInfo& env,
    const std::wstring& desktopName,
    int slotIndex,
    std::wstring& outLayoutName,
    const std::wstring& desktopKey = L"") {
    if (env.rainmeterIniPath.empty() || !FileExistsW(env.rainmeterIniPath) || env.rainmeterLayoutsDir.empty()) {
        return false;
    }
    CreateDirectoryRecursiveW(env.rainmeterLayoutsDir);
    std::wstring baseName = SanitizeLayoutFolderName(desktopName, slotIndex + 1);
    if (IsInternalManagedRainmeterLayoutName(baseName)) {
        baseName = L"Custom_" + baseName;
    }

    auto resolveDest = [&]() -> std::wstring {
        for (int attempt = 1; attempt <= 64; ++attempt) {
            std::wstring cand = (attempt == 1) ? baseName : (baseName + L"_" + std::to_wstring(attempt));
            if (IsInternalManagedRainmeterLayoutName(cand)) continue;
            std::wstring candDir = JoinPathW(env.rainmeterLayoutsDir, cand);
            std::wstring candIni = JoinPathW(candDir, L"Rainmeter.ini");
            if (!FileExistsW(candIni)) {
                return cand;
            }
            if (!desktopKey.empty()) {
                std::wstring ownerFile = JoinPathW(candDir, L".scenedeck_owner");
                if (FileExistsW(ownerFile) && TrimW(ReadTextFileAutoW(ownerFile)) == desktopKey) {
                    return cand;
                }
            }
        }
        return baseName + L"_" + std::to_wstring(static_cast<unsigned long>(GetTickCount64() & 0xFFFFu));
    };

    outLayoutName = resolveDest();
    std::wstring destDir = JoinPathW(env.rainmeterLayoutsDir, outLayoutName);
    CreateDirectoryRecursiveW(destDir);
    std::wstring destIni = JoinPathW(destDir, L"Rainmeter.ini");
    auto bytes = ReadFileBytesW(env.rainmeterIniPath);
    if (bytes.empty()) return false;
    if (!WriteFileBytesAtomicW(destIni, bytes.data(), bytes.size())) return false;
    if (!desktopKey.empty()) {
        WriteTextFileUtf8AtomicW(JoinPathW(destDir, L".scenedeck_owner"), desktopKey);
    }
    return true;
}

inline std::wstring GetBaselineRainmeterIniPath(const SetupEnvironmentInfo& env) {
    if (env.rainmeterExePath.empty()) return L"";
    const std::wstring base = GetModDataRootDir();
    if (base.empty()) return L"";
    return JoinPathW(JoinPathW(base, L"rainmeter"), L"SD_Baseline.ini");
}

inline bool CaptureBaselineRainmeterLayout(const SetupEnvironmentInfo& env) {
    if (env.rainmeterExePath.empty() || env.rainmeterIniPath.empty() || !FileExistsW(env.rainmeterIniPath)) {
        return false;
    }
    const std::wstring destIni = GetBaselineRainmeterIniPath(env);
    if (destIni.empty()) return false;
    if (!CreateDirectoryRecursiveW(ParentDirW(destIni))) return false;
    auto bytes = ReadFileBytesW(env.rainmeterIniPath);
    if (bytes.empty()) return false;
    return WriteFileBytesAtomicW(destIni, bytes.data(), bytes.size());
}

struct ColorPatchTarget {
    std::wstring configName;   // Primary Rainmeter config folder
    std::wstring filePath;     // Full path to .ini or .inc file
    std::wstring section;      // [Variables] or [MeterFoo]/[StyleFoo]
    std::wstring key;          // Variable or meter option key
    std::wstring origValue;    // Original raw value
    std::vector<std::wstring> dependentConfigs; // Other active configs sharing this file/target
    std::vector<std::wstring> consumerSections; // Expanded Meter names if section is a MeterStyle
};

inline void ScanFilesInDirRecursive(
    const std::wstring& dir,
    const wchar_t* extLower,
    std::vector<std::wstring>& outFiles,
    int depth = 0,
    size_t maxFiles = 256) {
    if (depth > 4 || outFiles.size() >= maxFiles || !DirExistsW(dir)) return;
    std::wstring pat = JoinPathW(dir, L"*");
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(pat.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;
    std::vector<std::wstring> subDirs;
    std::vector<std::wstring> matched;
    do {
        std::wstring fname = fd.cFileName;
        if (fname == L"." || fname == L"..") continue;
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            subDirs.push_back(JoinPathW(dir, fname));
            continue;
        }
        if (ToLowerW(fname).ends_with(extLower)) {
            matched.push_back(JoinPathW(dir, fname));
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);

    std::sort(matched.begin(), matched.end(), [](const std::wstring& a, const std::wstring& b) {
        return ToLowerW(a) < ToLowerW(b);
    });
    for (auto& m : matched) {
        if (outFiles.size() >= maxFiles) break;
        outFiles.push_back(std::move(m));
    }

    std::sort(subDirs.begin(), subDirs.end(), [](const std::wstring& a, const std::wstring& b) {
        return ToLowerW(a) < ToLowerW(b);
    });
    for (auto& sub : subDirs) {
        if (outFiles.size() >= maxFiles) break;
        ScanFilesInDirRecursive(sub, extLower, outFiles, depth + 1, maxFiles);
    }
}

inline std::wstring ExpandRainmeterPathTokens(
    const std::wstring& rawVal,
    const std::wstring& currentFileDir,
    const std::wstring& skinsDir,
    const std::wstring& packRoot,
    const std::vector<std::pair<std::wstring, std::wstring>>& vars = {},
    const std::wstring& currentSection = L"",
    const std::wstring& currentConfig = L"",
    const std::wstring& currentFileName = L"") {
    std::wstring s = UnwrapIniQuotes(rawVal);
    if (s.empty()) return L"";
    const std::wstring resDir = JoinPathW(JoinPathW(skinsDir, packRoot), L"@Resources");
    auto replaceToken = [&](const wchar_t* tok, const std::wstring& rep, bool ensureTrailingSlash, bool& changed) {
        if (rep.empty()) return;
        std::wstring cleanedRep = rep;
        while (!cleanedRep.empty() && (cleanedRep.back() == L'\\' || cleanedRep.back() == L'/')) {
            cleanedRep.pop_back();
        }
        if (ensureTrailingSlash && !cleanedRep.empty()) {
            cleanedRep.push_back(L'\\');
        }
        std::wstring lowTok = ToLowerW(tok);
        for (int iter = 0; iter < 4; ++iter) {
            std::wstring lowS = ToLowerW(s);
            size_t pos = lowS.find(lowTok);
            if (pos == std::wstring::npos) break;
            s.replace(pos, lowTok.size(), cleanedRep);
            changed = true;
        }
    };

    for (int pass = 0; pass < 4 && s.find(L'#') != std::wstring::npos; ++pass) {
        bool replacedAny = false;
        replaceToken(L"#@#", resDir, true, replacedAny);
        replaceToken(L"#currentpath#", currentFileDir, true, replacedAny);
        replaceToken(L"#rootconfigpath#", JoinPathW(skinsDir, packRoot), true, replacedAny);
        replaceToken(L"#skinspath#", skinsDir, true, replacedAny);
        replaceToken(L"#currentsection#", currentSection, false, replacedAny);
        replaceToken(L"#currentconfig#", currentConfig, false, replacedAny);
        replaceToken(L"#rootconfig#", packRoot, false, replacedAny);
        replaceToken(L"#currentfile#", currentFileName, false, replacedAny);

        for (const auto& [vk, vv] : vars) {
            if (vk.empty()) continue;
            std::wstring needle = L"#" + vk + L"#";
            for (int iter = 0; iter < 4; ++iter) {
                std::wstring lowS = ToLowerW(s);
                size_t pos = lowS.find(needle);
                if (pos == std::wstring::npos) break;
                s.replace(pos, needle.size(), vv);
                replacedAny = true;
            }
        }
        if (!replacedAny) break;
    }

    for (wchar_t& ch : s) {
        if (ch == L'/') ch = L'\\';
    }
    return s;
}

inline std::wstring ResolveRainmeterIncludePath(
    const std::wstring& rawInclude,
    const std::wstring& currentFileDir,
    const std::wstring& skinsDir,
    const std::wstring& packRoot,
    const std::vector<std::pair<std::wstring, std::wstring>>& vars = {},
    const std::wstring& currentConfig = L"",
    const std::wstring& currentFileName = L"") {
    std::wstring s = ExpandRainmeterPathTokens(
        rawInclude, currentFileDir, skinsDir, packRoot, vars, L"", currentConfig, currentFileName);
    if (s.empty()) return L"";
    if (s.size() >= 2 && s[1] == L':') {
        return FileExistsW(s) ? s : L"";
    }
    std::wstring rel = JoinPathW(currentFileDir, s);
    return FileExistsW(rel) ? rel : L"";
}

inline std::wstring ResolveRainmeterImageAssetPath(
    const std::wstring& imagePathRaw,
    const std::wstring& imageNameRaw,
    const std::wstring& currentFileDir,
    const std::wstring& skinsDir,
    const std::wstring& packRoot,
    const std::vector<std::pair<std::wstring, std::wstring>>& vars,
    const std::wstring& currentSection = L"",
    const std::wstring& currentConfig = L"",
    const std::wstring& currentFileName = L"") {
    auto tryCandidate = [&](std::wstring cand) -> std::wstring {
        if (cand.empty()) return L"";
        if (!(cand.size() >= 2 && cand[1] == L':')) {
            cand = JoinPathW(currentFileDir, cand);
        }
        if (FileExistsW(cand)) return cand;
        if (!IsLikelyImageFilePathW(cand)) {
            if (FileExistsW(cand + L".png")) return cand + L".png";
            if (FileExistsW(cand + L".ico")) return cand + L".ico";
        }
        return L"";
    };

    std::wstring expName = ExpandRainmeterPathTokens(
        imageNameRaw, currentFileDir, skinsDir, packRoot, vars, currentSection, currentConfig, currentFileName);
    if (!imagePathRaw.empty() && !(expName.size() >= 2 && expName[1] == L':')) {
        std::wstring expDir = ExpandRainmeterPathTokens(
            imagePathRaw, currentFileDir, skinsDir, packRoot, vars, currentSection, currentConfig, currentFileName);
        std::wstring combined = JoinPathW(expDir, expName);
        if (std::wstring hit = tryCandidate(combined); !hit.empty()) {
            return hit;
        }
    }
    return tryCandidate(expName);
}

inline std::vector<std::wstring> ListDirectRainmeterIniPaths(const std::wstring& cfgDir) {
    std::vector<std::wstring> directInis;
    if (cfgDir.empty() || !DirExistsW(cfgDir)) {
        return directInis;
    }
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(JoinPathW(cfgDir, L"*.ini").c_str(), &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
                directInis.push_back(JoinPathW(cfgDir, fd.cFileName));
            }
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }
    std::sort(directInis.begin(), directInis.end(), [](const std::wstring& a, const std::wstring& b) {
        return ToLowerW(a) < ToLowerW(b);
    });
    return directInis;
}

inline std::wstring ResolveRainmeterConfigIniFileName(
    const std::wstring& skinsDir,
    const std::wstring& configName,
    int activeSlot) {
    if (skinsDir.empty() || configName.empty() || activeSlot <= 0) {
        return L"";
    }
    std::wstring cfgDir = JoinPathW(skinsDir, configName);
    auto directInis = ListDirectRainmeterIniPaths(cfgDir);
    if (static_cast<size_t>(activeSlot) > directInis.size()) {
        return L"";
    }
    const std::wstring& full = directInis[static_cast<size_t>(activeSlot - 1)];
    size_t sl = full.find_last_of(L"\\/");
    return (sl == std::wstring::npos) ? full : full.substr(sl + 1);
}

inline std::vector<ColorPatchTarget> DiscoverRainmeterColorTargets(
    const SetupEnvironmentInfo& env,
    const std::wstring& targetIniPath,
    const std::wstring& varFilterCsv) {
    std::vector<ColorPatchTarget> targets;
    if (env.rainmeterSkinsDir.empty() || !FileExistsW(targetIniPath)) {
        return targets;
    }
    std::wstring iniText = ReadTextFileAutoW(targetIniPath);
    auto activeSlots = ParseActiveRainmeterConfigSlots(iniText);
    std::unordered_map<std::wstring, size_t> seenTargetIdx;

    struct PendingImageRef {
        std::wstring filePath;
        RainmeterImageMeterRef ref;
    };

    for (const auto& [cfg, activeSlot] : activeSlots) {
        std::wstring cfgDir = JoinPathW(env.rainmeterSkinsDir, cfg);
        std::vector<std::wstring> queueFiles;
        std::set<std::wstring> visitedFiles;

        // List depth-0 .ini files directly inside cfgDir so Active=N maps accurately
        auto directInis = ListDirectRainmeterIniPaths(cfgDir);
        if (activeSlot >= 1 && static_cast<size_t>(activeSlot) <= directInis.size()) {
            queueFiles.push_back(directInis[static_cast<size_t>(activeSlot - 1)]);
        } else {
            for (auto& di : directInis) {
                queueFiles.push_back(std::move(di));
            }
        }
        if (queueFiles.empty()) {
            ScanFilesInDirRecursive(cfgDir, L".ini", queueFiles, 0, 256);
        }

        size_t slash = cfg.find_first_of(L"\\/");
        std::wstring packRoot = (slash == std::wstring::npos) ? cfg : cfg.substr(0, slash);
        std::wstring resDir = JoinPathW(JoinPathW(env.rainmeterSkinsDir, packRoot), L"@Resources");
        ScanFilesInDirRecursive(resDir, L".inc", queueFiles, 0, 256);
        ScanFilesInDirRecursive(resDir, L".ini", queueFiles, 0, 256);
        ScanFilesInDirRecursive(cfgDir, L".inc", queueFiles, 0, 256);

        struct ParsedConfigFile {
            std::wstring fp;
            std::wstring txt;
        };
        std::vector<ParsedConfigFile> parsedFiles;
        std::vector<RainmeterColorVarEntry> cfgColorVars;
        std::vector<std::pair<std::wstring, std::wstring>> cfgVars;
        std::vector<PendingImageRef> pendingImages;
        std::unordered_map<std::wstring, std::vector<std::wstring>> styleConsumers;
        const size_t cfgStartIdx = targets.size();

        auto recordTarget = [&](const std::wstring& fp, const std::wstring& sec,
                                const std::wstring& key, const std::wstring& val) {
            std::wstring dedupeKey = ToLowerW(fp) + L"|" + ToLowerW(sec) + L"|" + ToLowerW(key);
            auto [it, inserted] = seenTargetIdx.emplace(dedupeKey, targets.size());
            if (inserted) {
                targets.push_back(ColorPatchTarget{cfg, fp, sec, key, val, {}, {}});
            } else {
                auto& deps = targets[it->second].dependentConfigs;
                if (targets[it->second].configName != cfg &&
                    std::find(deps.begin(), deps.end(), cfg) == deps.end()) {
                    deps.push_back(cfg);
                }
            }
        };

        for (size_t qi = 0; qi < queueFiles.size() && qi < 256; ++qi) {
            const std::wstring fp = queueFiles[qi];
            if (!visitedFiles.insert(ToLowerW(fp)).second) continue;

            std::wstring ftxt = ReadTextFileAutoW(fp);
            if (ftxt.empty()) continue;

            CollectAllIniVariables(ftxt, cfgVars);

            // Track any [Meter...] sections inheriting a [Style...] section in this config tree
            for (const auto& [stLow, meters] : ExtractMeterStyleConsumers(ftxt)) {
                auto& dstList = styleConsumers[stLow];
                for (const auto& m : meters) {
                    bool dupM = false;
                    for (const auto& exM : dstList) {
                        if (ToLowerW(exM) == ToLowerW(m)) {
                            dupM = true;
                            break;
                        }
                    }
                    if (!dupM) dstList.push_back(m);
                }
            }

            // Follow recursive @Include directives (up to queue cap 256)
            const std::wstring curDir = ParentDirW(fp);
            const size_t fnSlash = fp.find_last_of(L"\\/");
            const std::wstring curFn = (fnSlash == std::wstring::npos) ? fp : fp.substr(fnSlash + 1);
            for (const auto& incRaw : ExtractRainmeterIncludes(ftxt)) {
                std::wstring incResolved = ResolveRainmeterIncludePath(
                    incRaw, curDir, env.rainmeterSkinsDir, packRoot, cfgVars, cfg, curFn);
                if (!incResolved.empty() && visitedFiles.find(ToLowerW(incResolved)) == visitedFiles.end()) {
                    queueFiles.push_back(std::move(incResolved));
                }
            }

            // 1. [Variables] color entries
            auto entries = DetectColorVariableEntries(ftxt, varFilterCsv);
            for (const auto& e : entries) {
                recordTarget(fp, e.section, e.key, e.value);
                const std::wstring lowK = ToLowerW(e.key);
                bool replaced = false;
                for (auto& existing : cfgColorVars) {
                    if (ToLowerW(existing.key) == lowK) {
                        existing = e;
                        replaced = true;
                        break;
                    }
                }
                if (!replaced) {
                    cfgColorVars.push_back(e);
                }
            }

            // 2. Direct hardcoded Meter/Style foreground colors + image refs
            if (varFilterCsv.empty()) {
                auto meterEntries = DetectDirectMeterColorTargets(ftxt);
                for (const auto& e : meterEntries) {
                    recordTarget(fp, e.section, e.key, e.value);
                }
                for (auto& imgRef : DetectImageMeterRefs(ftxt)) {
                    pendingImages.push_back(PendingImageRef{fp, std::move(imgRef)});
                }
            }

            parsedFiles.push_back(ParsedConfigFile{fp, std::move(ftxt)});
        }

        // 2b. Variable-bound Meter/Style options (#ColorVar#), enabling [!SetOption] even when skins omit DynamicVariables=1
        if (!cfgColorVars.empty()) {
            for (const auto& pf : parsedFiles) {
                auto varMeterTargets = DetectVariableBoundMeterColorTargets(pf.txt, cfgColorVars);
                for (const auto& ve : varMeterTargets) {
                    recordTarget(pf.fp, ve.section, ve.key, ve.value);
                }
            }
        }

        // 3. Resolve Meter=Image cutouts after all skin/include [Variables] have been collected
        for (const auto& pImg : pendingImages) {
            if (pImg.ref.hasCustomColorMatrix) continue;
            const std::wstring curDir = ParentDirW(pImg.filePath);
            const size_t fnSlash = pImg.filePath.find_last_of(L"\\/");
            const std::wstring curFn = (fnSlash == std::wstring::npos) ? pImg.filePath : pImg.filePath.substr(fnSlash + 1);
            std::wstring resolvedImg = ResolveRainmeterImageAssetPath(
                pImg.ref.imagePathRaw, pImg.ref.imageNameRaw,
                curDir, env.rainmeterSkinsDir, packRoot, cfgVars,
                pImg.ref.section, cfg, curFn);
            if (!resolvedImg.empty() && setup_detail::IsDarkMonochromeCutoutIconWic(resolvedImg)) {
                recordTarget(pImg.filePath, pImg.ref.section, L"__AL_COLORMATRIX__", L"__ABSENT__");
            }
        }

        // Populate MeterStyle consumer section expansion on targets belonging to this config
        for (size_t ti = cfgStartIdx; ti < targets.size(); ++ti) {
            const std::wstring lowSec = ToLowerW(targets[ti].section);
            if (lowSec == L"variables") continue;
            auto scIt = styleConsumers.find(lowSec);
            if (scIt != styleConsumers.end()) {
                for (const auto& m : scIt->second) {
                    targets[ti].consumerSections.push_back(m);
                }
            }
        }
    }
    return targets;
}

inline bool SendRainmeterBangsToRunning(
    const std::wstring& chainedBangs,
    DWORD* outCopyDataErr = nullptr) {
    if (outCopyDataErr) *outCopyDataErr = 0;
    if (chainedBangs.empty()) return true;
    HWND hRm = FindWindowW(L"DummyRainWClass", nullptr);
    if (!hRm) return false;
    COPYDATASTRUCT cds{};
    cds.dwData = 1;
    cds.cbData = static_cast<DWORD>((chainedBangs.size() + 1) * sizeof(wchar_t));
    cds.lpData = const_cast<wchar_t*>(chainedBangs.c_str());
    DWORD_PTR res = 0;
    if (SendMessageTimeoutW(hRm, WM_COPYDATA, 0, reinterpret_cast<LPARAM>(&cds),
                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 2000, &res)) {
        return true;
    }
    if (outCopyDataErr) *outCopyDataErr = GetLastError();
    return false;
}

inline bool SendRainmeterBangsFast(
    const std::wstring& /*exePath*/,
    const std::wstring& chainedBangs,
    DWORD* outCopyDataErr = nullptr) {
    if (outCopyDataErr) *outCopyDataErr = 0;
    if (chainedBangs.empty()) return true;
    // Running Rainmeter.exe with a bang can start its main process and then kill it on
    // timeout. Only send commands to an already-running Rainmeter instance.
    return SendRainmeterBangsToRunning(chainedBangs, outCopyDataErr);
}

// Applies only changed skins (Deactivate/Activate/Refresh/Move) when Rainmeter is already running,
// avoiding !LoadLayout's full unload/reload blink across unchanged shared skins.
inline bool TryApplyRainmeterLayoutDiffFast(
    const SetupEnvironmentInfo& env,
    const std::wstring& targetIniPath,
    bool targetIsEmptyClear,
    const std::set<std::wstring>& affectedConfigs,
    AppLogger* logger,
    int modifiedCount,
    const wchar_t* layoutLabel,
    bool* outHadActivationOrRefresh = nullptr,
    bool allowBestEffortDiff = false) {
    if (outHadActivationOrRefresh) *outHadActivationOrRefresh = false;
    if (!FindWindowW(L"DummyRainWClass", nullptr)) {
        return false;
    }
    if (env.rainmeterIniPath.empty() || !FileExistsW(env.rainmeterIniPath)) {
        return false;
    }
    if (!targetIsEmptyClear && (targetIniPath.empty() || !FileExistsW(targetIniPath) || env.rainmeterSkinsDir.empty())) {
        return false;
    }

    const auto curSections = ParseRainmeterLayoutSections(ReadTextFileAutoW(env.rainmeterIniPath));
    const auto targetSections = targetIsEmptyClear
        ? std::vector<RainmeterLayoutSectionState>{}
        : ParseRainmeterLayoutSections(ReadTextFileAutoW(targetIniPath));

    auto findByLow = [](const std::vector<RainmeterLayoutSectionState>& list,
                        const std::wstring& lowCfg) -> const RainmeterLayoutSectionState* {
        for (const auto& s : list) {
            if (s.lowConfigName == lowCfg) return &s;
        }
        return nullptr;
    };

    struct ActivateOp {
        std::wstring configName;
        std::wstring iniFileName;
    };
    struct MoveOp {
        std::wstring configName;
        int x = 0;
        int y = 0;
    };
    std::vector<std::wstring> deactivateConfigs;
    std::vector<ActivateOp> activateOps;
    std::vector<std::wstring> refreshConfigs;
    std::vector<MoveOp> moveOps;

    std::set<std::wstring> lowerAffected;
    for (const auto& a : affectedConfigs) {
        lowerAffected.insert(ToLowerW(a));
    }

    for (const auto& tgt : targetSections) {
        if (tgt.activeSlot <= 0) continue;
        const RainmeterLayoutSectionState* cur = findByLow(curSections, tgt.lowConfigName);
        if (!cur) {
            if (!allowBestEffortDiff &&
                (!tgt.extraOptionsSig.empty() ||
                 (tgt.hasWindowX && !tgt.windowXIsInt) ||
                 (tgt.hasWindowY && !tgt.windowYIsInt))) {
                return false;
            }
            std::wstring iniFile = ResolveRainmeterConfigIniFileName(env.rainmeterSkinsDir, tgt.configName, tgt.activeSlot);
            if (iniFile.empty()) {
                return false;
            }
            activateOps.push_back(ActivateOp{tgt.configName, std::move(iniFile)});
            if (tgt.hasWindowX && tgt.hasWindowY && tgt.windowXIsInt && tgt.windowYIsInt) {
                moveOps.push_back(MoveOp{tgt.configName, tgt.windowX, tgt.windowY});
            }
            continue;
        }
        if (!allowBestEffortDiff && tgt.extraOptionsSig != cur->extraOptionsSig) {
            return false;
        }
        if (!allowBestEffortDiff &&
            ((tgt.hasWindowX && !tgt.windowXIsInt) || (tgt.hasWindowY && !tgt.windowYIsInt))) {
            return false;
        }

        const bool needActivate = (cur->activeSlot == 0 || cur->activeSlot != tgt.activeSlot);
        if (needActivate) {
            std::wstring iniFile = ResolveRainmeterConfigIniFileName(env.rainmeterSkinsDir, tgt.configName, tgt.activeSlot);
            if (iniFile.empty()) {
                return false;
            }
            activateOps.push_back(ActivateOp{tgt.configName, std::move(iniFile)});
        } else if (lowerAffected.find(tgt.lowConfigName) != lowerAffected.end()) {
            refreshConfigs.push_back(tgt.configName);
        }

        if (tgt.hasWindowX && tgt.hasWindowY && tgt.windowXIsInt && tgt.windowYIsInt) {
            const bool posChanged =
                !cur->hasWindowX || !cur->hasWindowY ||
                !cur->windowXIsInt || !cur->windowYIsInt ||
                cur->windowX != tgt.windowX || cur->windowY != tgt.windowY;
            if (posChanged) {
                moveOps.push_back(MoveOp{tgt.configName, tgt.windowX, tgt.windowY});
            }
        } else if (!allowBestEffortDiff && (tgt.hasWindowX != cur->hasWindowX || tgt.hasWindowY != cur->hasWindowY)) {
            return false;
        }
    }

    for (const auto& cur : curSections) {
        if (cur.activeSlot <= 0) continue;
        const RainmeterLayoutSectionState* tgt = findByLow(targetSections, cur.lowConfigName);
        if (!tgt || tgt->activeSlot <= 0) {
            deactivateConfigs.push_back(cur.configName);
        }
    }

    std::wstring bangs;
    for (const auto& cfg : deactivateConfigs) {
        bangs += L"[!DeactivateConfig \"" + cfg + L"\"]";
    }
    for (const auto& act : activateOps) {
        bangs += L"[!ActivateConfig \"" + act.configName + L"\" \"" + act.iniFileName + L"\"]";
    }
    for (const auto& cfg : refreshConfigs) {
        bangs += L"[!Refresh \"" + cfg + L"\"]";
    }
    for (const auto& mv : moveOps) {
        bangs += L"[!Move " + std::to_wstring(mv.x) + L" " + std::to_wstring(mv.y) +
                 L" \"" + mv.configName + L"\"]";
    }

    if (!bangs.empty()) {
        if (!SendRainmeterBangsFast(env.rainmeterExePath, bangs)) {
            return false;
        }
    }
    if (outHadActivationOrRefresh) {
        *outHadActivationOrRefresh = (!activateOps.empty() || !refreshConfigs.empty());
    }

    if (logger) {
        std::wstring lbl = layoutLabel ? layoutLabel : L"layout";
        logger->Write(
            L"INFO",
            L"Rainmeter fast-diff " + lbl +
            L" (deactivate=" + std::to_wstring(deactivateConfigs.size()) +
            L" activate=" + std::to_wstring(activateOps.size()) +
            L" refresh=" + std::to_wstring(refreshConfigs.size()) +
            L" move=" + std::to_wstring(moveOps.size()) +
            L" modified=" + std::to_wstring(modifiedCount) + L")");
    }
    return true;
}

// Rainmeter layouts contain options that don't have equivalent bang commands. Loading a
// private temporary layout restores the baseline exactly. Wait until Rainmeter has copied
// it into place before removing the private copy.
inline bool RestoreRainmeterLayoutExactly(
    const SetupEnvironmentInfo& env,
    const std::wstring& baselineIniPath,
    AppLogger* logger) {
    if (!FindWindowW(L"DummyRainWClass", nullptr) || baselineIniPath.empty() ||
        !FileExistsW(baselineIniPath) || env.rainmeterLayoutsDir.empty()) {
        return false;
    }
    const auto bytes = ReadFileBytesW(baselineIniPath);
    if (bytes.empty()) return false;
    const auto baselineSections = ParseRainmeterLayoutSections(ReadTextFileAutoW(baselineIniPath));

    const std::wstring layoutName =
        L"SD_Restore_" + std::to_wstring(static_cast<unsigned long>(GetCurrentProcessId())) +
        L"_" + std::to_wstring(static_cast<unsigned long>(GetTickCount64() & 0xFFFFu));
    const std::wstring layoutDir = JoinPathW(env.rainmeterLayoutsDir, layoutName);
    const std::wstring layoutIni = JoinPathW(layoutDir, L"Rainmeter.ini");
    if (!CreateDirectoryRecursiveW(layoutDir) ||
        !WriteFileBytesAtomicW(layoutIni, bytes.data(), bytes.size())) {
        return false;
    }

    DWORD err = 0;
    const bool accepted = SendRainmeterBangsToRunning(L"[!LoadLayout \"" + layoutName + L"\"]", &err);
    bool restored = false;
    if (accepted && !env.rainmeterIniPath.empty()) {
        // WM_COPYDATA only confirms that Rainmeter received the bang. Its layout load is
        // asynchronous, so deleting the temporary layout immediately can make the load fail.
        // A fast SceneDeck layout apply can also leave the on-disk INI at the baseline while
        // Rainmeter's in-memory layout differs, so do not use the file comparison until the
        // load has had time to complete.
        Sleep(650);
        for (int attempt = 0; attempt < 12; ++attempt) {
            Sleep(50);
            if (SameRainmeterSkinLayoutSections(
                    ParseRainmeterLayoutSections(ReadTextFileAutoW(env.rainmeterIniPath)),
                    baselineSections)) {
                restored = true;
                break;
            }
        }
    }
    DeleteFileW(layoutIni.c_str());
    RemoveDirectoryW(layoutDir.c_str());
    if (logger) {
        logger->Write(
            restored ? L"INFO" : L"WARN",
            restored ? L"Rainmeter restored exact baseline layout"
                     : L"Rainmeter exact baseline restore did not complete err=" + std::to_wstring(err));
    }
    return restored;
}

class ProfileStore {
public:
    void SetPath(const std::wstring& iniPath) {
        std::lock_guard<std::mutex> lk(mu_);
        path_ = iniPath;
        setupsPath_.clear();
        sessionStatePath_.clear();
        if (!iniPath.empty()) {
            const std::wstring dir = ParentDirW(iniPath);
            setupsPath_ = JoinPathW(dir, L"setups.ini");
            sessionStatePath_ = JoinPathW(dir, L"session_state.ini");
        }
    }

    std::wstring Path() const {
        std::lock_guard<std::mutex> lk(mu_);
        return path_;
    }
    std::wstring MigratedFromDir() const {
        std::lock_guard<std::mutex> lk(mu_);
        return migratedFromDir_;
    }
    size_t ProfileCount() const {
        std::lock_guard<std::mutex> lk(mu_);
        return profiles_.size();
    }
    size_t PresetCount() const {
        std::lock_guard<std::mutex> lk(mu_);
        return presets_.size();
    }

    void Load() {
        std::lock_guard<std::mutex> lk(mu_);
        profiles_.clear();
        presets_.clear();
        sessionState_ = SessionApplyState{};
        migratedFromDir_.clear();

        if (!path_.empty() && FileExistsW(path_)) {
            profiles_ = ParseProfilesIni(ReadTextFileAutoW(path_));
        }
        if (!setupsPath_.empty() && FileExistsW(setupsPath_)) {
            presets_ = ParseSavedSetupsIni(ReadTextFileAutoW(setupsPath_));
        }

        const bool needProfilesRecovery = !HasAnyConfiguredDesktopProfile(profiles_);
        const bool needPresetsRecovery = presets_.empty();
        std::wstring recoveredProfDir;
        std::wstring recoveredSetupsDir;

        const std::wstring curDir = path_.empty() ? L"" : ParentDirW(path_);
        const std::wstring migratedMarker = curDir.empty() ? L"" : JoinPathW(curDir, L".migrated_legacy_v1");
        if (!path_.empty() && (migratedMarker.empty() || !FileExistsW(migratedMarker))) {
            if (needProfilesRecovery || needPresetsRecovery) {
                RecoverFromLegacyDirsLocked(
                    needProfilesRecovery, needPresetsRecovery, recoveredProfDir, recoveredSetupsDir);
                if (!recoveredProfDir.empty() && FileExistsW(path_)) {
                    auto loadedRecovered = ParseProfilesIni(ReadTextFileAutoW(path_));
                    if (HasAnyConfiguredDesktopProfile(loadedRecovered)) {
                        profiles_ = std::move(loadedRecovered);
                        migratedFromDir_ = recoveredProfDir;
                    }
                }
                if (!recoveredSetupsDir.empty() && !setupsPath_.empty() && FileExistsW(setupsPath_)) {
                    auto loadedSetups = ParseSavedSetupsIni(ReadTextFileAutoW(setupsPath_));
                    if (!loadedSetups.empty()) {
                        presets_ = std::move(loadedSetups);
                        if (migratedFromDir_.empty()) {
                            migratedFromDir_ = recoveredSetupsDir;
                        }
                    }
                }
            }
            // Stamp the migration marker even when the first install already has profiles
            // so clearing them later will not re-import an older %LOCALAPPDATA% setup.
            if (!migratedMarker.empty() && CreateDirectoryRecursiveW(curDir)) {
                WriteTextFileUtf8AtomicW(migratedMarker, L"1\n");
            }
        }

        if (!sessionStatePath_.empty() && FileExistsW(sessionStatePath_)) {
            sessionState_ = ParseSessionStateIni(ReadTextFileAutoW(sessionStatePath_));
        }

        if (!curDir.empty()) {
            const std::wstring newWp = JoinPathW(curDir, L"wallpapers");
            const std::wstring newCache = JoinPathW(curDir, L"cache");

            if (!recoveredProfDir.empty() &&
                NormalizePathForCompareW(recoveredProfDir) != NormalizePathForCompareW(curDir)) {
                const std::wstring oldWp = JoinPathW(recoveredProfDir, L"wallpapers");
                const std::wstring oldCache = JoinPathW(recoveredProfDir, L"cache");
                bool profChanged = false;
                for (auto& p : profiles_) {
                    if (RewritePathPrefixInsensitiveW(p.wallpaperTarget, oldWp, newWp)) profChanged = true;
                    if (RewritePathPrefixInsensitiveW(p.wallpaperTarget, oldCache, newCache)) profChanged = true;
                    if (RewritePathPrefixInsensitiveW(p.previewImagePath, oldWp, newWp)) profChanged = true;
                    if (RewritePathPrefixInsensitiveW(p.previewImagePath, oldCache, newCache)) profChanged = true;
                }
                if (profChanged) {
                    SaveLocked();
                }
            }

            if (!recoveredSetupsDir.empty() &&
                NormalizePathForCompareW(recoveredSetupsDir) != NormalizePathForCompareW(curDir)) {
                const std::wstring oldWp = JoinPathW(recoveredSetupsDir, L"wallpapers");
                const std::wstring oldCache = JoinPathW(recoveredSetupsDir, L"cache");
                bool presetChanged = false;
                for (auto& s : presets_) {
                    if (RewritePathPrefixInsensitiveW(s.wallpaperTarget, oldWp, newWp)) presetChanged = true;
                    if (RewritePathPrefixInsensitiveW(s.wallpaperTarget, oldCache, newCache)) presetChanged = true;
                    if (RewritePathPrefixInsensitiveW(s.previewImagePath, oldWp, newWp)) presetChanged = true;
                    if (RewritePathPrefixInsensitiveW(s.previewImagePath, oldCache, newCache)) presetChanged = true;
                }
                if (presetChanged) {
                    SavePresetsLocked();
                }
            }
        }
    }

    SessionApplyState SessionState() const {
        std::lock_guard<std::mutex> lk(mu_);
        return sessionState_;
    }

    bool RecordOriginalWallpaper(const std::wstring& desktopKey, const std::wstring& origPath) {
        if (desktopKey.empty()) return false;
        std::lock_guard<std::mutex> lk(mu_);
        for (const auto& [k, v] : sessionState_.originalWallpapers) {
            if (k == desktopKey) {
                return false;  // Already captured pre-mod wallpaper for this desktop
            }
        }
        sessionState_.originalWallpapers.emplace_back(desktopKey, origPath);
        PersistSessionStateLocked();
        return true;
    }

    bool RemoveOriginalWallpaper(const std::wstring& desktopKey, std::wstring& outOrigPath) {
        outOrigPath.clear();
        std::lock_guard<std::mutex> lk(mu_);
        for (auto it = sessionState_.originalWallpapers.begin();
             it != sessionState_.originalWallpapers.end(); ++it) {
            if (it->first == desktopKey) {
                outOrigPath = it->second;
                sessionState_.originalWallpapers.erase(it);
                PersistSessionStateLocked();
                return true;
            }
        }
        return false;
    }

    bool HasAnySlideshowProfile() const {
        std::lock_guard<std::mutex> lk(mu_);
        for (const auto& p : profiles_) {
            if (p.wallpaperKind == WallpaperKind::Slideshow) {
                return true;
            }
        }
        return false;
    }

    void SaveSessionState(
        RainmeterMode rmMode,
        bool wpOverridden,
        bool wasLayoutOverridden,
        bool initialLivelyStateKnown,
        bool initialLivelyActive,
        const std::wstring& initialLivelyTarget,
        const std::vector<std::wstring>& activeAccentConfigs) {
        std::lock_guard<std::mutex> lk(mu_);
        if (sessionState_.lastRmMode == rmMode &&
            sessionState_.lastWpOverridden == wpOverridden &&
            sessionState_.wasLayoutOverridden == wasLayoutOverridden &&
            sessionState_.initialLivelyStateKnown == initialLivelyStateKnown &&
            sessionState_.initialLivelyActive == initialLivelyActive &&
            sessionState_.initialLivelyTarget == initialLivelyTarget &&
            sessionState_.activeAccentConfigs == activeAccentConfigs) {
            return;
        }
        sessionState_.lastRmMode = rmMode;
        sessionState_.lastWpOverridden = wpOverridden;
        sessionState_.wasLayoutOverridden = wasLayoutOverridden;
        sessionState_.initialLivelyStateKnown = initialLivelyStateKnown;
        sessionState_.initialLivelyActive = initialLivelyActive;
        sessionState_.initialLivelyTarget = initialLivelyTarget;
        sessionState_.activeAccentConfigs = activeAccentConfigs;
        PersistSessionStateLocked();
    }

    void FinalizeUnloadSessionState(bool rmRestored, bool livelyRestored) {
        std::lock_guard<std::mutex> lk(mu_);
        if (rmRestored) {
            sessionState_.lastRmMode = RainmeterMode::Inherit;
            sessionState_.wasLayoutOverridden = false;
            sessionState_.activeAccentConfigs.clear();
        }
        if (livelyRestored) {
            sessionState_.lastWpOverridden = false;
            sessionState_.initialLivelyStateKnown = false;
            sessionState_.initialLivelyActive = false;
            sessionState_.initialLivelyTarget.clear();
        }
        if (!sessionState_.HasAnyRecoveryWork()) {
            sessionState_ = SessionApplyState{};
            if (!sessionStatePath_.empty() && FileExistsW(sessionStatePath_)) {
                DeleteFileW(sessionStatePath_.c_str());
            }
        } else {
            PersistSessionStateLocked();
        }
    }

    void Save() const {
        std::lock_guard<std::mutex> lk(mu_);
        SaveLocked();
    }

    void SavePresets() const {
        std::lock_guard<std::mutex> lk(mu_);
        SavePresetsLocked();
    }

    bool ReconcileLiveDesktops(const std::vector<DesktopSnapshot>& liveDesktops) {
        std::lock_guard<std::mutex> lk(mu_);
        std::vector<std::pair<std::wstring, std::wstring>> remaps;
        if (!ReconcileDesktopProfilesWithLiveSlots(profiles_, liveDesktops, &remaps)) {
            return false;
        }
        if (!remaps.empty()) {
            bool stateChanged = false;
            for (const auto& [oldKey, newKey] : remaps) {
                for (auto& [origKey, origWp] : sessionState_.originalWallpapers) {
                    if (origKey == oldKey) {
                        origKey = newKey;
                        stateChanged = true;
                    }
                }
            }
            if (stateChanged) {
                PersistSessionStateLocked();
            }
        }
        SaveLocked();
        return true;
    }

    std::vector<SavedSetupPreset> Presets() const {
        std::lock_guard<std::mutex> lk(mu_);
        return presets_;
    }

    SavedSetupPreset UpsertPresetFromDraft(const DesktopProfile& draft, const std::wstring& fallbackName) {
        std::lock_guard<std::mutex> lk(mu_);
        SavedSetupPreset next = MakeSavedSetupPresetFromDraft(
            draft, fallbackName, static_cast<int>(presets_.size()) + 1);
        const std::wstring targetLow = ToLowerW(TrimW(next.name));

        for (auto& existing : presets_) {
            if (ToLowerW(TrimW(existing.name)) == targetLow) {
                next.presetId = existing.presetId;
                existing = next;
                SavePresetsLocked();
                return next;
            }
        }

        // Ensure unique presetId
        std::wstring baseId = next.presetId;
        int suffix = 2;
        auto idExists = [&](const std::wstring& cand) {
            for (const auto& p : presets_) {
                if (ToLowerW(p.presetId) == ToLowerW(cand)) return true;
            }
            return false;
        };
        while (idExists(next.presetId)) {
            next.presetId = baseId + L"_" + std::to_wstring(suffix++);
        }

        presets_.insert(presets_.begin(), next);
        SavePresetsLocked();
        return next;
    }

    bool RemovePresetById(const std::wstring& presetId) {
        std::lock_guard<std::mutex> lk(mu_);
        const size_t before = presets_.size();
        presets_.erase(
            std::remove_if(presets_.begin(), presets_.end(), [&](const SavedSetupPreset& s) {
                return s.presetId == presetId;
            }),
            presets_.end());
        if (presets_.size() != before) {
            SavePresetsLocked();
            return true;
        }
        return false;
    }

    std::optional<DesktopProfile> FindByDesktop(const DesktopGuid& id, int indexHint) const {
        std::lock_guard<std::mutex> lk(mu_);
        if (const DesktopProfile* p = FindByDesktopLocked(id, indexHint)) {
            return *p;
        }
        return std::nullopt;
    }

    DesktopProfile GetOrCreateForDesktop(const DesktopSnapshot& snap) {
        std::lock_guard<std::mutex> lk(mu_);
        if (const DesktopProfile* existing = FindByDesktopLocked(snap.id, snap.index)) {
            DesktopProfile copy = *existing;
            if (copy.customName.empty()) {
                copy.customName = snap.displayName;
            }
            return copy;
        }
        DesktopProfile p;
        p.desktopKey = DesktopGuidToKey(snap.id);
        p.lastKnownIndex = snap.index;
        p.customName = snap.displayName;
        return p;
    }

    void Upsert(const DesktopProfile& profile) {
        std::lock_guard<std::mutex> lk(mu_);
        for (auto& existing : profiles_) {
            if (existing.desktopKey == profile.desktopKey) {
                existing = profile;
                SaveLocked();
                return;
            }
        }
        profiles_.push_back(profile);
        SaveLocked();
    }

    void RemoveByDesktop(const DesktopGuid& id) {
        std::lock_guard<std::mutex> lk(mu_);
        std::wstring key = DesktopGuidToKey(id);
        profiles_.erase(
            std::remove_if(profiles_.begin(), profiles_.end(), [&](const DesktopProfile& p) {
                return p.desktopKey == key;
            }),
            profiles_.end());
        SaveLocked();
    }

    void UpdateDesktopIndexHint(const DesktopGuid& id, int idx) {
        std::lock_guard<std::mutex> lk(mu_);
        std::wstring key = DesktopGuidToKey(id);
        for (auto& p : profiles_) {
            if (p.desktopKey == key) {
                p.lastKnownIndex = idx;
                return;
            }
        }
    }

private:
    const DesktopProfile* FindByDesktopLocked(const DesktopGuid& id, int indexHint) const {
        std::wstring key = DesktopGuidToKey(id);
        for (const auto& p : profiles_) {
            if (!key.empty() && p.desktopKey == key) {
                return &p;
            }
        }
        if (indexHint >= 0) {
            for (const auto& p : profiles_) {
                if (p.lastKnownIndex == indexHint && p.desktopKey.empty()) {
                    return &p;
                }
            }
        }
        return nullptr;
    }

    void SaveLocked() const {
        if (path_.empty()) return;
        std::wstring parent = ParentDirW(path_);
        if (!parent.empty()) CreateDirectoryRecursiveW(parent);
        WriteTextFileUtf8AtomicW(path_, SerializeProfilesIni(profiles_));
    }

    void SavePresetsLocked() const {
        if (setupsPath_.empty()) return;
        std::wstring parent = ParentDirW(setupsPath_);
        if (!parent.empty()) CreateDirectoryRecursiveW(parent);
        WriteTextFileUtf8AtomicW(setupsPath_, SerializeSavedSetupsIni(presets_));
    }

    static void CopyTreeNonDestructive(
        const std::wstring& srcDir,
        const std::wstring& dstDir,
        int depth,
        size_t& copiedBudget) {
        if (depth > 6 || copiedBudget == 0 || srcDir.empty() || dstDir.empty() || !DirExistsW(srcDir)) {
            return;
        }
        DWORD dirAttr = GetFileAttributesW(srcDir.c_str());
        if (dirAttr == INVALID_FILE_ATTRIBUTES || (dirAttr & FILE_ATTRIBUTE_REPARSE_POINT) != 0) {
            return;
        }
        if (!CreateDirectoryRecursiveW(dstDir)) {
            return;
        }
        WIN32_FIND_DATAW fd{};
        HANDLE hFind = FindFirstFileW(JoinPathW(srcDir, L"*").c_str(), &fd);
        if (hFind == INVALID_HANDLE_VALUE) return;
        do {
            if (copiedBudget == 0) break;
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) continue;
            const std::wstring srcItem = JoinPathW(srcDir, fd.cFileName);
            const std::wstring dstItem = JoinPathW(dstDir, fd.cFileName);
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
                CopyTreeNonDestructive(srcItem, dstItem, depth + 1, copiedBudget);
            } else {
                if (!FileExistsW(dstItem) && CopyFileW(srcItem.c_str(), dstItem.c_str(), TRUE)) {
                    --copiedBudget;
                }
            }
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }

    static bool QueryFileWriteTimeW(const std::wstring& filePath, FILETIME& outFt) {
        outFt = FILETIME{};
        WIN32_FILE_ATTRIBUTE_DATA fad{};
        if (filePath.empty() || !GetFileAttributesExW(filePath.c_str(), GetFileExInfoStandard, &fad)) {
            return false;
        }
        if ((fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            return false;
        }
        outFt = fad.ftLastWriteTime;
        return true;
    }

    std::vector<std::wstring> BuildRecoveryCandidateDirs(const std::wstring& curDir) const {
        std::vector<std::wstring> dirs;
        auto pushUnique = [&](const std::wstring& d) {
            if (d.empty() || !DirExistsW(d)) return;
            const std::wstring nd = NormalizePathForCompareW(d);
            if (nd == NormalizePathForCompareW(curDir)) return;
            for (const auto& ex : dirs) {
                if (NormalizePathForCompareW(ex) == nd) return;
            }
            dirs.push_back(d);
        };

        const std::wstring localApp = GetEnvW(L"LOCALAPPDATA");
        if (!localApp.empty()) {
            pushUnique(JoinPathW(JoinPathW(localApp, L"SceneDeck"), L"backup"));
            pushUnique(JoinPathW(localApp, L"SceneDeck"));
            pushUnique(JoinPathW(localApp, L"ActivitiesLayer"));
        }
        return dirs;
    }

    void RecoverFromLegacyDirsLocked(
        bool recoverProfiles,
        bool recoverPresets,
        std::wstring& outProfSourceDir,
        std::wstring& outPresetsSourceDir) {
        outProfSourceDir.clear();
        outPresetsSourceDir.clear();
        const std::wstring curDir = ParentDirW(path_);
        if (curDir.empty()) return;

        const auto candidates = BuildRecoveryCandidateDirs(curDir);
        if (candidates.empty()) return;

        if (recoverProfiles) {
            FILETIME bestFt{};
            size_t bestCount = 0;
            std::wstring bestDir;
            for (const auto& cand : candidates) {
                const std::wstring profFile = JoinPathW(cand, L"profiles.ini");
                FILETIME ft{};
                if (!QueryFileWriteTimeW(profFile, ft)) continue;
                auto parsed = ParseProfilesIni(ReadTextFileAutoW(profFile));
                if (!HasAnyConfiguredDesktopProfile(parsed)) continue;
                const LONG cmp = bestDir.empty() ? 1 : CompareFileTime(&ft, &bestFt);
                if (cmp > 0 || (cmp == 0 && parsed.size() > bestCount)) {
                    bestFt = ft;
                    bestCount = parsed.size();
                    bestDir = cand;
                }
            }
            if (!bestDir.empty() && CreateDirectoryRecursiveW(curDir)) {
                const std::wstring srcProf = JoinPathW(bestDir, L"profiles.ini");
                if (CopyFileW(srcProf.c_str(), path_.c_str(), FALSE)) {
                    outProfSourceDir = bestDir;
                    size_t copyBudget = 1024;
                    CopyTreeNonDestructive(JoinPathW(bestDir, L"wallpapers"), JoinPathW(curDir, L"wallpapers"), 0, copyBudget);
                    CopyTreeNonDestructive(JoinPathW(bestDir, L"cache"), JoinPathW(curDir, L"cache"), 0, copyBudget);
                }
            }
        }

        if (recoverPresets && !setupsPath_.empty()) {
            FILETIME bestFt{};
            size_t bestCount = 0;
            std::wstring bestDir;
            for (const auto& cand : candidates) {
                const std::wstring setupFile = JoinPathW(cand, L"setups.ini");
                FILETIME ft{};
                if (!QueryFileWriteTimeW(setupFile, ft)) continue;
                auto parsed = ParseSavedSetupsIni(ReadTextFileAutoW(setupFile));
                if (parsed.empty()) continue;
                const LONG cmp = bestDir.empty() ? 1 : CompareFileTime(&ft, &bestFt);
                if (cmp > 0 || (cmp == 0 && parsed.size() > bestCount)) {
                    bestFt = ft;
                    bestCount = parsed.size();
                    bestDir = cand;
                }
            }
            if (!bestDir.empty() && CreateDirectoryRecursiveW(curDir)) {
                const std::wstring srcSetups = JoinPathW(bestDir, L"setups.ini");
                if (CopyFileW(srcSetups.c_str(), setupsPath_.c_str(), FALSE)) {
                    outPresetsSourceDir = bestDir;
                    size_t copyBudget = 1024;
                    CopyTreeNonDestructive(JoinPathW(bestDir, L"wallpapers"), JoinPathW(curDir, L"wallpapers"), 0, copyBudget);
                    CopyTreeNonDestructive(JoinPathW(bestDir, L"cache"), JoinPathW(curDir, L"cache"), 0, copyBudget);
                }
            }
        }
    }

    void PersistSessionStateLocked() const {
        if (sessionStatePath_.empty()) return;
        std::wstring parent = ParentDirW(sessionStatePath_);
        if (!parent.empty()) CreateDirectoryRecursiveW(parent);
        WriteTextFileUtf8AtomicW(sessionStatePath_, SerializeSessionStateIni(sessionState_));
    }

    mutable std::mutex mu_;
    std::wstring path_;
    std::wstring setupsPath_;
    std::wstring sessionStatePath_;
    std::wstring migratedFromDir_;
    SessionApplyState sessionState_{};
    std::vector<DesktopProfile> profiles_;
    std::vector<SavedSetupPreset> presets_;
};

struct SetupApplyTask {
    DesktopGuid desktopId{};
    DesktopProfile profile;
    bool forceApply = false;
};

// Serialized latest-wins background worker applying Lively Wallpaper, Rainmeter Layouts,
// and in-memory Rainmeter accents without modifying skin files on disk.
class SetupApplyWorker {
public:
    ~SetupApplyWorker() { Stop(); }

    void Start(
        SetupEnvironmentInfo env,
        ProfileStore* store,
        AppLogger* logger,
        RainmeterMode initialDesktopMode = RainmeterMode::Inherit,
        bool initialDesktopHasWpOverride = false,
        bool vdComReady = true) {
        Stop();
        {
            std::lock_guard<std::mutex> lk(mu_);
            std::lock_guard<std::mutex> plk(playerMu_);
            env_ = std::move(env);
            store_ = store;
            logger_ = logger;
            stopping_ = false;
            hasPending_ = false;
            lastRainmeterSig_.clear();
            lastWallpaperSig_.clear();
            lastRmHwnd_ = nullptr;
            lastFullLoadLayoutTime_ = {};
            wasAccentOverridden_ = false;
            wasLayoutOverridden_ = false;
            lastWallpaperOverridden_ = false;
            initialLivelyStateKnown_ = false;
            initialLivelyActive_ = false;
            initialLivelyTarget_.clear();
            currentLivelyTarget_.clear();
            activeAccentConfigs_.clear();
            baselineCaptured_ = false;
            everOverrodeWallpaper_ = false;
            startupDiscovered_ = vdComReady;
            keepLivelyPlayersHiddenOnStop_ = false;
            targetCache_.clear();
            invalidateCache_.store(false);

            if (vdComReady) {
                InitStartupBaselineLocked(initialDesktopMode, initialDesktopHasWpOverride);
            }
        }
        worker_ = std::thread(&SetupApplyWorker::ThreadLoop, this);
    }

    // Called once Virtual Desktop COM finishes initializing on delayed Windows boot.
    // Returns true if current startup desktop is Inherit while Rainmeter was left in a prior custom layout.
    bool NotifyStartupDesktopDiscovered(
        RainmeterMode initialDesktopMode,
        bool initialDesktopHasWpOverride) {
        std::lock_guard<std::mutex> lk(mu_);
        std::lock_guard<std::mutex> plk(playerMu_);
        if (startupDiscovered_) {
            return (wasLayoutOverridden_ || !activeAccentConfigs_.empty()) &&
                   (initialDesktopMode == RainmeterMode::Inherit);
        }
        startupDiscovered_ = true;
        InitStartupBaselineLocked(initialDesktopMode, initialDesktopHasWpOverride);
        return (wasLayoutOverridden_ || !activeAccentConfigs_.empty()) &&
               (initialDesktopMode == RainmeterMode::Inherit);
    }

    bool NeedsInitialInheritBaselineRestore() const {
        std::lock_guard<std::mutex> lk(mu_);
        return startupDiscovered_ && (wasLayoutOverridden_ || !activeAccentConfigs_.empty());
    }

    void SanitizeActiveLivelyPlayers() {
        SanitizeAllDesktopLivelyPlayers();
    }

    void RequestSanitize() {
        sanitizeRequested_.store(true);
        cv_.notify_one();
    }

    struct UnloadRevertResult {
        bool rainmeterRestored = true;
        bool livelyRestored = true;
    };

    // Synchronously restores Rainmeter accents, baseline Rainmeter layout, and Lively state before mod unload.
    UnloadRevertResult RevertBaselineForUnload() {
        StopWorkerThreadOnly();

        SetupEnvironmentInfo env;
        std::vector<std::wstring> accentConfigs;
        bool restoreLayout = false;
        bool restoreLively = false;
        bool startupDiscovered = false;
        bool initialLivelyStateKnown = false;
        bool initialLivelyActive = false;
        bool hasInitLively = false;
        bool usedLivelyInSession = false;
        std::wstring initLivelyTarget;
        {
            std::lock_guard<std::mutex> lk(mu_);
            std::lock_guard<std::mutex> plk(playerMu_);
            env = env_;
            accentConfigs = activeAccentConfigs_;
            activeAccentConfigs_.clear();
            restoreLayout = wasLayoutOverridden_;
            wasAccentOverridden_ = false;
            restoreLively = lastWallpaperOverridden_ || everOverrodeWallpaper_;
            startupDiscovered = startupDiscovered_;
            initialLivelyStateKnown = initialLivelyStateKnown_;
            initialLivelyActive = initialLivelyActive_;
            hasInitLively = initialLivelyActive_ && !initialLivelyTarget_.empty();
            usedLivelyInSession = !currentLivelyTarget_.empty() || !hiddenLivelyHwnds_.empty();
            initLivelyTarget = initialLivelyTarget_;
        }

        UnloadRevertResult res;
        if (!startupDiscovered) {
            res.rainmeterRestored = false;
            res.livelyRestored = false;
            return res;
        }
        if (!env.rainmeterExePath.empty() && (restoreLayout || !accentConfigs.empty())) {
            const bool rmAlive = (FindWindowW(L"DummyRainWClass", nullptr) != nullptr);
            if (!rmAlive) {
                res.rainmeterRestored = false;
            } else {
                bool okRm = true;
                if (!accentConfigs.empty()) {
                    if (!RefreshRainmeterConfigList(env.rainmeterExePath, accentConfigs, logger_)) {
                        okRm = false;
                    }
                }
                if (restoreLayout) {
                    const std::wstring baselineIni = GetBaselineRainmeterIniPath(env);
                    if (!baselineIni.empty() && FileExistsW(baselineIni)) {
                        if (!RestoreRainmeterLayoutExactly(env, baselineIni, logger_)) {
                            okRm = false;
                        } else {
                            DeleteFileW(baselineIni.c_str());
                        }
                    } else {
                        okRm = false;
                        if (logger_) {
                            logger_->Write(
                                L"WARN",
                                L"Rainmeter baseline is unavailable; preserving the current layout on unload");
                        }
                    }
                }
                res.rainmeterRestored = okRm;
            }
        }

        if (restoreLively) {
            const wchar_t* livelyProcNames[] = {L"Lively.exe", L"livelywpf.exe"};
            const bool livelyAlive = !FindRunningProcessExePath(livelyProcNames, 2).empty();
            auto takeTrackedPlayers = [&]() {
                std::lock_guard<std::mutex> plk(playerMu_);
                std::vector<HWND> tracked;
                tracked.swap(hiddenLivelyHwnds_);
                return tracked;
            };
            if (hasInitLively && IsLivelyTargetValidOnDisk(initLivelyTarget)) {
                res.livelyRestored = livelyAlive && SetLivelyTargetFast(env, initLivelyTarget, logger_, {});
                if (res.livelyRestored) {
                    RestoreLivelyWorkerWPlayersOutsideLock(takeTrackedPlayers());
                }
            } else if (initialLivelyStateKnown && initialLivelyActive) {
                // The original wallpaper existed, but it can no longer be restored. Never
                // replace an unknown user state with an empty Lively layout on unload.
                res.livelyRestored = false;
                RestoreLivelyWorkerWPlayersOutsideLock(takeTrackedPlayers());
                if (logger_) {
                    logger_->Write(
                        L"WARN",
                        L"Original Lively wallpaper can no longer be resolved; preserving the current wallpaper on unload");
                }
            } else if (livelyAlive && initialLivelyStateKnown && !initialLivelyActive) {
                const std::wstring cli = PickLivelyCliOrSingleDesktopFallback(env);
                res.livelyRestored = !cli.empty() && TryInvokeLivelyCli(
                    cli, L"closewp --monitor -1",
                    env.livelyHasRealCli ? 4000 : 5000, logger_, nullptr, {});
                if (res.livelyRestored) {
                    std::lock_guard<std::mutex> plk(playerMu_);
                    keepLivelyPlayersHiddenOnStop_ = true;
                } else {
                    RestoreLivelyWorkerWPlayersOutsideLock(takeTrackedPlayers());
                }
            } else if (livelyAlive) {
                res.livelyRestored = false;
                RestoreLivelyWorkerWPlayersOutsideLock(takeTrackedPlayers());
                if (logger_) {
                    logger_->Write(
                        L"WARN",
                        L"Original Lively state is unknown; preserving the current Lively wallpaper on unload");
                }
            } else if (usedLivelyInSession) {
                res.livelyRestored = false;
            }
        }
        return res;
    }

    void Stop() {
        StopWorkerThreadOnly();
        std::vector<HWND> tracked;
        bool shouldRestore = false;
        {
            std::lock_guard<std::mutex> plk(playerMu_);
            shouldRestore = !keepLivelyPlayersHiddenOnStop_;
            if (shouldRestore) {
                tracked.swap(hiddenLivelyHwnds_);
            }
        }
        if (shouldRestore) {
            RestoreLivelyWorkerWPlayersOutsideLock(tracked);
        }
    }

    void RefreshEnvironment(SetupEnvironmentInfo env) {
        std::lock_guard<std::mutex> lk(mu_);
        env_ = std::move(env);
        invalidateCache_.store(true);
    }

    // Fast non-blocking pre-switch guard: hides existing desktop-hosted Lively players asynchronously
    // before switching desktops without blocking the UI thread on locks, EnumWindows, or DwmFlush().
    void PrepareForWallpaperSwitch(const DesktopProfile& nextProf, bool /*syncFlush*/ = false) {
        bool skipHide = false;
        {
            std::unique_lock<std::mutex> plk(playerMu_, std::try_to_lock);
            if (!plk.owns_lock()) {
                return;
            }
            if (nextProf.wallpaperKind == WallpaperKind::Lively &&
                !nextProf.wallpaperTarget.empty() &&
                !currentLivelyTarget_.empty() &&
                AreLivelyTargetsEquivalent(nextProf.wallpaperTarget, currentLivelyTarget_)) {
                skipHide = true;
            } else if (nextProf.wallpaperKind == WallpaperKind::Inherit &&
                       initialLivelyActive_ &&
                       !initialLivelyTarget_.empty() &&
                       !currentLivelyTarget_.empty() &&
                       AreLivelyTargetsEquivalent(initialLivelyTarget_, currentLivelyTarget_)) {
                skipHide = true;
            }
        }
        if (skipHide) {
            return;
        }
        std::vector<HWND> hiddenNow = HideLivelyWorkerWPlayersOutsideLock();
        if (!hiddenNow.empty()) {
            std::unique_lock<std::mutex> plk(playerMu_, std::try_to_lock);
            if (plk.owns_lock()) {
                MergeHiddenHwndsLocked(hiddenNow);
            }
        }
    }

    // Restores Lively players if SwitchToDesktop failed after PrepareForWallpaperSwitch hid them.
    void RollbackPreparedWallpaperHide() {
        std::vector<HWND> toShow;
        {
            std::unique_lock<std::mutex> plk(playerMu_, std::try_to_lock);
            if (!plk.owns_lock()) {
                RequestSanitize();
                return;
            }
            toShow.swap(hiddenLivelyHwnds_);
        }
        for (HWND hw : toShow) {
            if (hw && IsWindow(hw) && HasDesktopHostAncestor(hw) && !IsWindowVisible(hw)) {
                ShowWindowAsync(hw, SW_SHOWNOACTIVATE);
            }
        }
    }

    void Enqueue(SetupApplyTask task) {
        std::lock_guard<std::mutex> lk(mu_);
        pending_ = std::move(task);
        hasPending_ = true;
        cv_.notify_one();
    }

private:

    void StopWorkerThreadOnly() {
        {
            std::lock_guard<std::mutex> lk(mu_);
            stopping_ = true;
            cv_.notify_all();
        }
        if (worker_.joinable()) {
            worker_.join();
        }
    }

    bool SleepInterruptible(DWORD ms, bool abortOnNewPending) const {
        std::unique_lock<std::mutex> lk(mu_);
        return cv_.wait_for(lk, std::chrono::milliseconds(ms), [&]() {
            return stopping_ || (abortOnNewPending && hasPending_);
        });
    }

    bool IsAbortRequested(bool checkPending = true) const {
        std::lock_guard<std::mutex> lk(mu_);
        return stopping_ || (checkPending && hasPending_);
    }

    void InitStartupBaselineLocked(RainmeterMode initialDesktopMode, bool initialDesktopHasWpOverride) {
        const SessionApplyState prevState = store_ ? store_->SessionState() : SessionApplyState{};
        activeAccentConfigs_ = prevState.activeAccentConfigs;
        wasAccentOverridden_ = !activeAccentConfigs_.empty();
        initialLivelyStateKnown_ = prevState.initialLivelyStateKnown;

        if (initialDesktopMode != RainmeterMode::Inherit) {
            wasLayoutOverridden_ = true;
            if (!env_.rainmeterIniPath.empty() && !prevState.wasLayoutOverridden) {
                CaptureBaselineRainmeterLayout(env_);
            }
        } else if (prevState.wasLayoutOverridden || prevState.lastRmMode != RainmeterMode::Inherit) {
            wasLayoutOverridden_ = true;
        } else {
            wasLayoutOverridden_ = false;
            if (!env_.rainmeterIniPath.empty()) {
                CaptureBaselineRainmeterLayout(env_);
            }
        }

        lastWallpaperOverridden_ = initialDesktopHasWpOverride || prevState.lastWpOverridden;
        baselineCaptured_ = initialDesktopHasWpOverride || prevState.lastWpOverridden;
        everOverrodeWallpaper_ = initialDesktopHasWpOverride || prevState.lastWpOverridden;

        if (prevState.initialLivelyStateKnown) {
            initialLivelyActive_ = prevState.initialLivelyActive;
            initialLivelyTarget_ = prevState.initialLivelyTarget;
            if (initialLivelyActive_) {
                currentLivelyTarget_ = initialLivelyTarget_;
            }
        } else if (!initialDesktopHasWpOverride && !prevState.lastWpOverridden) {
            const wchar_t* livelyProcNames[] = {L"Lively.exe", L"livelywpf.exe"};
            const bool livelyAliveNow = !FindRunningProcessExePath(livelyProcNames, 2).empty();
            if (livelyAliveNow) {
                CaptureInitialLivelyLayoutLocked(InspectLivelyLayout(env_));
            }
        }
    }

    static std::wstring FileBaseNameLowerW(const std::wstring& path) {
        std::wstring norm = NormalizePathForCompareW(path);
        size_t sl = norm.find_last_of(L'\\');
        return (sl == std::wstring::npos) ? norm : norm.substr(sl + 1);
    }

    static bool AreLivelyTargetsEquivalent(const std::wstring& a, const std::wstring& b) {
        if (a.empty() || b.empty()) return false;
        const std::wstring na = NormalizePathForCompareW(a);
        const std::wstring nb = NormalizePathForCompareW(b);
        if (na == nb) return true;

        std::wstring ra = ResolveLivelyDirectMediaTarget(a);
        if (ra.empty()) ra = a;
        std::wstring rb = ResolveLivelyDirectMediaTarget(b);
        if (rb.empty()) rb = b;
        const std::wstring nra = NormalizePathForCompareW(ra);
        const std::wstring nrb = NormalizePathForCompareW(rb);
        if (nra == nrb) return true;

        const std::wstring ba = FileBaseNameLowerW(nra);
        const std::wstring bb = FileBaseNameLowerW(nrb);
        if (!ba.empty() && ba == bb) {
            const std::uint64_t sa = QueryFileSizeBytesW(ra);
            const std::uint64_t sb = QueryFileSizeBytesW(rb);
            if (sa > 0 && sa == sb) {
                return true;
            }
        }
        return false;
    }

    static std::wstring BuildWallpaperSignature(const DesktopProfile& p) {
        return std::wstring(WallpaperKindToString(p.wallpaperKind)) + L"|" + p.wallpaperTarget;
    }

    static std::wstring BuildRainmeterSignature(const DesktopProfile& p) {
        return std::wstring(RainmeterModeToString(p.rainmeterMode)) + L"|" +
               p.rainmeterLayout + L"|" +
               p.accentHex + L"|" +
               p.colorVarFilter;
    }

    static bool TryInvokeLivelyCli(
        const std::wstring& cliExe,
        const std::wstring& args,
        DWORD timeoutMs,
        AppLogger* logger,
        bool* outTimedOut = nullptr,
        std::function<void()> onPollTick = {}) {
        DWORD exitCode = 1, win32Err = 0;
        bool usedShell = false;
        bool timedOut = false;
        bool ok = RunProcessHiddenWait(
            cliExe, args, timeoutMs, &exitCode, &win32Err, &usedShell, &timedOut, std::move(onPollTick), true);
        if (outTimedOut) *outTimedOut = timedOut;
        if (logger) {
            wchar_t logBuf[256]{};
            std::swprintf(
                logBuf, 256,
                L"Lively CLI (%ls): %ls %ls -> ok=%d timedOut=%d exit=%lu err=%lu",
                usedShell ? L"ShellEx" : L"CreateProc",
                cliExe.c_str(), args.c_str(),
                ok ? 1 : 0,
                timedOut ? 1 : 0,
                static_cast<unsigned long>(exitCode),
                static_cast<unsigned long>(win32Err));
            logger->Write(ok ? L"INFO" : L"WARN", logBuf);
        }
        return ok;
    }

    static std::wstring PickLivelyCliOrSingleDesktopFallback(const SetupEnvironmentInfo& env) {
        if (env.livelyHasRealCli && !env.livelyCuPath.empty() && FileExistsW(env.livelyCuPath)) {
            return env.livelyCuPath;
        }
        // Only try standalone desktop Lively.exe once if NOT Store-sandboxed AppX.
        if (!env.livelyStorePackaged && !env.livelyExePath.empty() &&
            !PathContainsInsensitive(env.livelyExePath, L"\\windowsapps\\") &&
            FileExistsW(env.livelyExePath)) {
            return env.livelyExePath;
        }
        return L"";
    }

    static bool HasDesktopHostAncestor(HWND hw) {
        HWND cur = hw;
        for (int depth = 0; depth < 4; ++depth) {
            HWND parent = GetAncestor(cur, GA_PARENT);
            if (!parent) return false;
            wchar_t pcls[96]{};
            GetClassNameW(parent, pcls, 96);
            if (_wcsicmp(pcls, L"Progman") == 0 || _wcsicmp(pcls, L"WorkerW") == 0) {
                return true;
            }
            cur = parent;
        }
        return false;
    }

    static bool IsWindowResponsiveQuick(HWND hw, DWORD timeoutMs = 20) {
        if (!hw || !IsWindow(hw)) return false;
        DWORD_PTR res = 0;
        return SendMessageTimeoutW(
                   hw, WM_NULL, 0, 0,
                   SMTO_ABORTIFHUNG | SMTO_BLOCK, timeoutMs, &res) != 0;
    }

    static bool IsDirectDesktopWallpaperPlayer(HWND hw) {
        if (!hw || !IsWindow(hw)) return false;
        if (!HasDesktopHostAncestor(hw)) {
            return false;
        }
        wchar_t cls[128]{};
        GetClassNameW(hw, cls, 128);
        if (_wcsicmp(cls, L"SHELLDLL_DefView") == 0 ||
            _wcsicmp(cls, L"SysListView32") == 0 ||
            _wcsicmp(cls, L"WorkerW") == 0 ||
            _wcsicmp(cls, L"Progman") == 0) {
            return false;
        }

        DWORD pid = 0;
        GetWindowThreadProcessId(hw, &pid);
        if (pid == 0 || pid == GetCurrentProcessId()) return false;

        std::wstring lowExe;
        HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (proc) {
            wchar_t buf[MAX_PATH]{};
            DWORD len = MAX_PATH;
            if (QueryFullProcessImageNameW(proc, 0, buf, &len) && len > 0) {
                lowExe = ToLowerW(std::wstring(buf, len));
            }
            CloseHandle(proc);
        }
        if (lowExe.empty() ||
            lowExe.ends_with(L"\\explorer.exe") ||
            lowExe.ends_with(L"\\rainmeter.exe") ||
            lowExe.ends_with(L"\\livelycu.exe") ||
            lowExe.ends_with(L"\\lively.commandline.exe") ||
            lowExe.ends_with(L"\\lively.ui.winui.exe")) {
            return false;
        }

        const bool isLivelyHost =
            lowExe.ends_with(L"\\lively.exe") ||
            lowExe.ends_with(L"\\livelywpf.exe") ||
            lowExe.find(L"\\lively.player") != std::wstring::npos;
        const bool isMediaPlayer =
            lowExe.ends_with(L"\\mpv.exe") ||
            lowExe.ends_with(L"\\ffplay.exe");
        const bool isHostedRenderer =
            lowExe.ends_with(L"\\msedgewebview2.exe") ||
            lowExe.find(L"cefsharp") != std::wstring::npos ||
            lowExe.ends_with(L"\\vlc.exe");

        return isLivelyHost || isMediaPlayer || isHostedRenderer ||
               (lowExe.find(L"lively") != std::wstring::npos);
    }

    struct LivelyPlayerEnumCtx {
        std::vector<HWND>* list;
    };

    static BOOL CALLBACK VisitLivelyPlayerProc(HWND child, LPARAM lp) {
        auto* c = reinterpret_cast<LivelyPlayerEnumCtx*>(lp);
        if (IsDirectDesktopWallpaperPlayer(child)) {
            if (std::find(c->list->begin(), c->list->end(), child) == c->list->end()) {
                c->list->push_back(child);
            }
        }
        return TRUE;
    }

    static void CollectDirectLivelyPlayerWindows(std::vector<HWND>& outPlayers) {
        outPlayers.clear();
        LivelyPlayerEnumCtx ctx{&outPlayers};

        // Win11 24H2 places desktop WorkerW as a child of Progman; earlier builds place WorkerW top-level.
        if (HWND progman = FindWindowW(L"Progman", nullptr)) {
            EnumChildWindows(progman, &SetupApplyWorker::VisitLivelyPlayerProc, reinterpret_cast<LPARAM>(&ctx));
        }
        HWND ww = nullptr;
        while ((ww = FindWindowExW(nullptr, ww, L"WorkerW", nullptr)) != nullptr) {
            EnumChildWindows(ww, &SetupApplyWorker::VisitLivelyPlayerProc, reinterpret_cast<LPARAM>(&ctx));
        }
    }

    static void PruneDeadHwnds(std::vector<HWND>& list) {
        list.erase(
            std::remove_if(list.begin(), list.end(), [](HWND hw) { return !hw || !IsWindow(hw); }),
            list.end());
    }

    static bool HasAnyLivelyWorkerWPlayer(std::vector<HWND>& hiddenList) {
        PruneDeadHwnds(hiddenList);
        if (!hiddenList.empty()) {
            return true;
        }
        std::vector<HWND> live;
        CollectDirectLivelyPlayerWindows(live);
        return !live.empty();
    }

    static void SanitizeLivelyDesktopPlayerWindow(HWND hw) {
        if (!hw || !IsWindow(hw) || !HasDesktopHostAncestor(hw) || !IsWindowResponsiveQuick(hw, 20)) {
            return;
        }
        constexpr LONG_PTR kFrameStyleMask =
            static_cast<LONG_PTR>(WS_CAPTION | WS_THICKFRAME | WS_MINIMIZEBOX |
                                  WS_MAXIMIZEBOX | WS_BORDER | WS_DLGFRAME | WS_SYSMENU);
        constexpr LONG_PTR kFrameExStyleMask =
            static_cast<LONG_PTR>(WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE |
                                  WS_EX_DLGMODALFRAME | WS_EX_STATICEDGE);

        const LONG_PTR style = GetWindowLongPtrW(hw, GWL_STYLE);
        const LONG_PTR newStyle = style & ~kFrameStyleMask;
        const bool styleChanged = (newStyle != style);
        if (styleChanged) {
            SetWindowLongPtrW(hw, GWL_STYLE, newStyle);
        }

        const LONG_PTR exStyle = GetWindowLongPtrW(hw, GWL_EXSTYLE);
        const LONG_PTR newExStyle = exStyle & ~kFrameExStyleMask;
        const bool exStyleChanged = (newExStyle != exStyle);
        if (exStyleChanged) {
            SetWindowLongPtrW(hw, GWL_EXSTYLE, newExStyle);
        }

        RECT wr{};
        if (GetWindowRect(hw, &wr)) {
            HMONITOR hmon = MonitorFromRect(&wr, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (hmon && GetMonitorInfoW(hmon, &mi)) {
                const LONG winW = wr.right - wr.left;
                const LONG winH = wr.bottom - wr.top;
                const LONG monW = mi.rcMonitor.right - mi.rcMonitor.left;
                const LONG monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
                const bool notMultiMonitorSpan = (winW <= monW + 32 && winH <= monH + 32);
                const bool wrongBounds =
                    (wr.left != mi.rcMonitor.left || wr.top != mi.rcMonitor.top ||
                     winW != monW || winH != monH);
                HWND parent = GetAncestor(hw, GA_PARENT);
                if (parent && notMultiMonitorSpan && (styleChanged || exStyleChanged || wrongBounds)) {
                    RECT desired = mi.rcMonitor;
                    MapWindowPoints(nullptr, parent, reinterpret_cast<LPPOINT>(&desired), 2);
                    SetWindowPos(
                        hw, nullptr,
                        desired.left, desired.top,
                        desired.right - desired.left,
                        desired.bottom - desired.top,
                        SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED | SWP_ASYNCWINDOWPOS);
                    return;
                }
            }
        }
        if (styleChanged || exStyleChanged) {
            SetWindowPos(
                hw, nullptr, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED | SWP_ASYNCWINDOWPOS);
        }
    }

    static void SanitizeAllDesktopLivelyPlayers() {
        std::vector<HWND> players;
        CollectDirectLivelyPlayerWindows(players);
        // Restrict strictly to outer player hosts parented directly under Progman/WorkerW
        // so inner GPU/Chromium/mpv sub-windows are never mutated.
        for (HWND hw : players) {
            HWND parent = GetAncestor(hw, GA_PARENT);
            if (parent) {
                wchar_t pcls[64]{};
                GetClassNameW(parent, pcls, 64);
                if (_wcsicmp(pcls, L"Progman") == 0 || _wcsicmp(pcls, L"WorkerW") == 0) {
                    SanitizeLivelyDesktopPlayerWindow(hw);
                }
            }
        }
    }

    void MergeHiddenHwndsLocked(const std::vector<HWND>& hiddenNow) {
        for (HWND child : hiddenNow) {
            if (std::find(hiddenLivelyHwnds_.begin(), hiddenLivelyHwnds_.end(), child) ==
                hiddenLivelyHwnds_.end()) {
                hiddenLivelyHwnds_.push_back(child);
            }
        }
    }

    static std::vector<HWND> HideLivelyWorkerWPlayersOutsideLock() {
        std::vector<HWND> players;
        CollectDirectLivelyPlayerWindows(players);
        std::vector<HWND> hiddenNow;
        for (HWND child : players) {
            if (!IsWindowVisible(child)) continue;
            hiddenNow.push_back(child);
            ShowWindowAsync(child, SW_HIDE);
        }
        return hiddenNow;
    }

    static bool RestoreLivelyWorkerWPlayersOutsideLock(const std::vector<HWND>& tracked) {
        bool showedAny = false;
        for (HWND hw : tracked) {
            if (hw && IsWindow(hw) && HasDesktopHostAncestor(hw) && !IsWindowVisible(hw)) {
                ShowWindowAsync(hw, SW_SHOWNOACTIVATE);
                showedAny = true;
            }
        }

        // Also ensure any player windows embedded inside Progman/WorkerW that were hidden remain visible
        std::vector<HWND> players;
        CollectDirectLivelyPlayerWindows(players);
        for (HWND hw : players) {
            if (!IsWindowVisible(hw)) {
                ShowWindowAsync(hw, SW_SHOWNOACTIVATE);
                showedAny = true;
            }
        }

        // Strip any stray WS_THICKFRAME / WS_BORDER / WS_CAPTION resize frames on outer hosts
        SanitizeAllDesktopLivelyPlayers();
        return showedAny;
    }

    void CaptureInitialLivelyLayoutLocked(const LivelyLayoutSnapshot& snapshot) {
        if (snapshot.state == LivelyLayoutState::Unknown) return;
        if (initialLivelyStateKnown_) return;
        initialLivelyStateKnown_ = true;
        initialLivelyActive_ = (snapshot.state == LivelyLayoutState::SingleResolved);
        initialLivelyTarget_ = initialLivelyActive_ ? snapshot.item.targetPath : L"";
        if (initialLivelyActive_) {
            currentLivelyTarget_ = initialLivelyTarget_;
        }
        // A known empty layout is a valid baseline too. Do not try to recapture it
        // after SceneDeck has applied its own wallpaper.
        baselineCaptured_ = true;
    }

    void CaptureInitialLivelyLayoutIfNeeded(const SetupEnvironmentInfo& env) {
        const LivelyLayoutSnapshot snapshot = InspectLivelyLayout(env);
        if (snapshot.state == LivelyLayoutState::Unknown) return;

        std::lock_guard<std::mutex> plk(playerMu_);
        CaptureInitialLivelyLayoutLocked(snapshot);
    }

    bool SetLivelyTargetFast(
        const SetupEnvironmentInfo& env,
        const std::wstring& targetPath,
        AppLogger* logger,
        std::function<void()> onPollTick = {}) {
        if (targetPath.empty()) return false;
        const std::wstring cli = PickLivelyCliOrSingleDesktopFallback(env);
        if (cli.empty()) {
            if (logger) {
                logger->Write(
                    L"WARN",
                    env.livelyStorePackaged
                        ? L"Lively Store AppX detected without livelycu.exe; skipping Store CLI stall"
                        : L"No Lively CLI executable found");
            }
            return false;
        }

        const wchar_t* livelyProcNames[] = {L"Lively.exe", L"livelywpf.exe"};
        const bool livelyWasRunning = !FindRunningProcessExePath(livelyProcNames, 2).empty();
        if (!livelyWasRunning && !env.livelyExePath.empty()) {
            // Lively restores its saved layout as it starts. Capture that layout before
            // launching it so unload can restore it rather than closing the user's wallpaper.
            CaptureInitialLivelyLayoutIfNeeded(env);
            LaunchBackgroundApp(env.livelyExePath);
            for (int waitIter = 0; waitIter < 96; ++waitIter) {
                if (onPollTick) onPollTick();
                if (SleepInterruptible(25, true)) return false;
                if (!FindRunningProcessExePath(livelyProcNames, 2).empty()) {
                    break;
                }
            }
            for (int settleIter = 0; settleIter < 36; ++settleIter) {
                if (onPollTick) onPollTick();
                if (SleepInterruptible(25, true)) return false;
            }
        }

        std::wstring cliTarget = targetPath;
        while (cliTarget.size() > 3 && (cliTarget.back() == L'\\' || cliTarget.back() == L'/')) {
            cliTarget.pop_back();
        }
        if (ToLowerW(cliTarget).ends_with(L"\\livelyinfo.json") ||
            ToLowerW(cliTarget).ends_with(L"/livelyinfo.json")) {
            cliTarget = ParentDirW(cliTarget);
        }
        const bool isPackageFolder =
            DirExistsW(cliTarget) && FileExistsW(JoinPathW(cliTarget, L"LivelyInfo.json"));

        const DWORD timeoutMs = env.livelyHasRealCli ? 4000 : 5000;
        bool ok = TryInvokeLivelyCli(
            cli, L"setwp --file \"" + cliTarget + L"\"", timeoutMs, logger, nullptr, onPollTick);
        if (ok) {
            std::lock_guard<std::mutex> plk(playerMu_);
            currentLivelyTarget_ = targetPath;
            return true;
        }

        // Never fall back to passing the raw media file inside an existing LivelyInfo.json package:
        // Lively treats raw video paths passed via setwp --file as a new import and creates duplicate
        // "---" entries in Lively's Library. Retry the canonical package folder once instead.
        if (isPackageFolder) {
            for (int rIter = 0; rIter < 8; ++rIter) {
                if (onPollTick) onPollTick();
                if (SleepInterruptible(25, true)) return false;
            }
            bool okRetry = TryInvokeLivelyCli(
                cli, L"setwp --file \"" + cliTarget + L"\"", timeoutMs, logger, nullptr, onPollTick);
            if (okRetry) {
                std::lock_guard<std::mutex> plk(playerMu_);
                currentLivelyTarget_ = targetPath;
                return true;
            }
        }
        return false;
    }

    bool ApplyWallpaperLayer(
        const SetupEnvironmentInfo& env,
        const DesktopProfile& prof,
        AppLogger* logger) {
        const wchar_t* livelyProcNames[] = {L"Lively.exe", L"livelywpf.exe"};
        const bool livelyAlive = !FindRunningProcessExePath(livelyProcNames, 2).empty();

        // Capture live initial Lively state if Lively started after SceneDeck booted
        bool everOverrodeWpNow = false;
        {
            std::lock_guard<std::mutex> lk(mu_);
            everOverrodeWpNow = everOverrodeWallpaper_;
        }
        if (!everOverrodeWpNow && livelyAlive) {
            CaptureInitialLivelyLayoutIfNeeded(env);
        }

        auto applyLivelyTargetCleanly = [&](const std::wstring& targetPath) -> bool {
            if (!IsLivelyTargetValidOnDisk(targetPath)) {
                const std::vector<HWND> hiddenNow = HideLivelyWorkerWPlayersOutsideLock();
                {
                    std::lock_guard<std::mutex> plk(playerMu_);
                    MergeHiddenHwndsLocked(hiddenNow);
                    currentLivelyTarget_.clear();
                }
                if (logger) {
                    logger->Write(L"WARN", L"Missing Lively target on disk; keeping player hidden: " + targetPath);
                }
                return true;
            }

            bool sameTarget = false;
            bool needDwmFlush = false;
            std::vector<HWND> trackedToRestore;
            std::vector<HWND> prevPlayers;
            {
                std::lock_guard<std::mutex> plk(playerMu_);
                sameTarget =
                    livelyAlive &&
                    !currentLivelyTarget_.empty() &&
                    AreLivelyTargetsEquivalent(targetPath, currentLivelyTarget_) &&
                    HasAnyLivelyWorkerWPlayer(hiddenLivelyHwnds_);
                if (sameTarget) {
                    trackedToRestore.swap(hiddenLivelyHwnds_);
                } else {
                    PruneDeadHwnds(hiddenLivelyHwnds_);
                    prevPlayers = hiddenLivelyHwnds_;
                }
            }
            if (sameTarget) {
                needDwmFlush = RestoreLivelyWorkerWPlayersOutsideLock(trackedToRestore);
                if (needDwmFlush) {
                    DwmFlush();
                }
                if (logger) {
                    logger->Write(L"INFO", L"Lively warm-restored player without re-invoking setwp");
                }
                return true;
            }

            const std::vector<HWND> hiddenNow = HideLivelyWorkerWPlayersOutsideLock();
            CollectDirectLivelyPlayerWindows(prevPlayers);
            if (!hiddenNow.empty()) {
                std::lock_guard<std::mutex> plk(playerMu_);
                MergeHiddenHwndsLocked(hiddenNow);
                for (HWND hw : hiddenLivelyHwnds_) {
                    if (std::find(prevPlayers.begin(), prevPlayers.end(), hw) == prevPlayers.end()) {
                        prevPlayers.push_back(hw);
                    }
                }
            }

            auto lastSuppressTick = std::chrono::steady_clock::now();
            auto keepSuppressedTick = [&]() {
                auto now = std::chrono::steady_clock::now();
                if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastSuppressTick).count() < 120) {
                    return;
                }
                lastSuppressTick = now;
                const std::vector<HWND> suppressed = HideLivelyWorkerWPlayersOutsideLock();
                if (!suppressed.empty()) {
                    std::unique_lock<std::mutex> plk(playerMu_, std::try_to_lock);
                    if (plk.owns_lock()) {
                        MergeHiddenHwndsLocked(suppressed);
                    }
                }
            };
            const bool cliOk = SetLivelyTargetFast(env, targetPath, logger, keepSuppressedTick);
            if (cliOk) {
                bool sawNewPlayer = false;
                for (int w = 0; w < 18; ++w) {
                    if (IsAbortRequested()) {
                        return false;
                    }
                    keepSuppressedTick();
                    if (SleepInterruptible(25, true)) {
                        return false;
                    }
                    std::vector<HWND> curPlayers;
                    CollectDirectLivelyPlayerWindows(curPlayers);
                    for (HWND cw : curPlayers) {
                        if (std::find(prevPlayers.begin(), prevPlayers.end(), cw) == prevPlayers.end()) {
                            sawNewPlayer = true;
                            break;
                        }
                    }
                    if (sawNewPlayer) {
                        break;
                    }
                }
                const int settleSlices = sawNewPlayer ? 16 : 6;
                for (int sIter = 0; sIter < settleSlices; ++sIter) {
                    if (IsAbortRequested()) {
                        return false;
                    }
                    keepSuppressedTick();
                    if (SleepInterruptible(25, true)) {
                        return false;
                    }
                }
            }
            if (IsAbortRequested()) {
                return false;
            }
            bool flushedAfterRestore = false;
            if (cliOk) {
                std::vector<HWND> restoreList;
                {
                    std::lock_guard<std::mutex> plk(playerMu_);
                    restoreList.swap(hiddenLivelyHwnds_);
                }
                flushedAfterRestore = RestoreLivelyWorkerWPlayersOutsideLock(restoreList);
            } else {
                const std::vector<HWND> hideList = HideLivelyWorkerWPlayersOutsideLock();
                std::lock_guard<std::mutex> plk(playerMu_);
                MergeHiddenHwndsLocked(hideList);
                currentLivelyTarget_.clear();
            }
            if (flushedAfterRestore) {
                DwmFlush();
            }
            if (!cliOk && logger) {
                logger->Write(L"WARN", L"Lively CLI switch failed; kept previous player hidden");
            }
            return true;
        };

        if (prof.wallpaperKind == WallpaperKind::Lively && !prof.wallpaperTarget.empty()) {
            DesktopProfile resolvedProf = prof;
            if (!IsLivelyTargetValidOnDisk(resolvedProf.wallpaperTarget)) {
                RecoverMissingWallpaperTarget(env, resolvedProf);
            }
            const bool done = applyLivelyTargetCleanly(resolvedProf.wallpaperTarget);
            std::lock_guard<std::mutex> lk(mu_);
            everOverrodeWallpaper_ = true;
            lastWallpaperOverridden_ = true;
            return done;
        }

        if (prof.wallpaperKind == WallpaperKind::Static) {
            if (livelyAlive) {
                const std::vector<HWND> hideList = HideLivelyWorkerWPlayersOutsideLock();
                if (!hideList.empty()) {
                    std::lock_guard<std::mutex> plk(playerMu_);
                    MergeHiddenHwndsLocked(hideList);
                }
            }
            std::lock_guard<std::mutex> lk(mu_);
            everOverrodeWallpaper_ = true;
            lastWallpaperOverridden_ = true;
            return true;
        }

        bool wasWpOverridden = false;
        {
            std::lock_guard<std::mutex> lk(mu_);
            wasWpOverridden = lastWallpaperOverridden_;
        }
        bool done = true;
        if (wasWpOverridden) {
            bool hasInitLively = false;
            std::wstring initTarget;
            {
                std::lock_guard<std::mutex> plk(playerMu_);
                hasInitLively = initialLivelyActive_ && !initialLivelyTarget_.empty();
                initTarget = initialLivelyTarget_;
            }
            if (hasInitLively && IsLivelyTargetValidOnDisk(initTarget)) {
                done = applyLivelyTargetCleanly(initTarget);
            } else if (livelyAlive) {
                const std::vector<HWND> hideList = HideLivelyWorkerWPlayersOutsideLock();
                if (!hideList.empty()) {
                    std::lock_guard<std::mutex> plk(playerMu_);
                    MergeHiddenHwndsLocked(hideList);
                }
            }
            if (done) {
                std::lock_guard<std::mutex> lk(mu_);
                lastWallpaperOverridden_ = false;
            }
        }
        return done;
    }

    struct TaggedRainmeterBang {
        std::wstring configName;
        std::wstring bang;
    };

    static bool SendTaggedRainmeterBangListChunked(
        const std::wstring& exePath,
        const std::vector<TaggedRainmeterBang>& items,
        const std::set<std::wstring>& redrawConfigs,
        AppLogger* logger = nullptr,
        const std::function<bool()>& shouldAbort = {},
        std::set<std::wstring>* outDispatchedLowerConfigs = nullptr) {
        if (outDispatchedLowerConfigs) outDispatchedLowerConfigs->clear();
        if (exePath.empty() || (items.empty() && redrawConfigs.empty())) return false;
        constexpr size_t kMaxChunkChars = 2400;
        std::wstring buf;
        std::vector<std::wstring> chunkConfigs;
        bool ok = true;
        auto flushChunk = [&]() -> bool {
            if (buf.empty()) return true;
            if (shouldAbort && shouldAbort()) {
                ok = false;
                return false;
            }
            DWORD err = 0;
            if (!SendRainmeterBangsFast(exePath, buf, &err)) {
                ok = false;
                if (logger) {
                    logger->Write(L"WARN", L"Rainmeter bang chunk failed err=" + std::to_wstring(err));
                }
            } else if (outDispatchedLowerConfigs) {
                for (const auto& cfg : chunkConfigs) {
                    if (!cfg.empty()) {
                        outDispatchedLowerConfigs->insert(ToLowerW(cfg));
                    }
                }
            }
            buf.clear();
            chunkConfigs.clear();
            return true;
        };
        for (const auto& item : items) {
            if (!buf.empty() && buf.size() + item.bang.size() > kMaxChunkChars) {
                if (!flushChunk()) return false;
            }
            buf += item.bang;
            chunkConfigs.push_back(item.configName);
        }
        if (!flushChunk()) return false;
        for (const auto& cfg : redrawConfigs) {
            std::wstring redraw = L"[!UpdateMeter * \"" + cfg + L"\"][!Redraw \"" + cfg + L"\"]";
            if (!buf.empty() && buf.size() + redraw.size() > kMaxChunkChars) {
                if (!flushChunk()) return false;
            }
            buf += redraw;
        }
        if (!flushChunk()) return false;
        return ok;
    }

    static bool RefreshRainmeterConfigList(
        const std::wstring& exePath,
        const std::vector<std::wstring>& configs,
        AppLogger* logger = nullptr,
        const std::function<bool()>& shouldAbort = {},
        std::set<std::wstring>* outRefreshedLowerConfigs = nullptr) {
        if (outRefreshedLowerConfigs) outRefreshedLowerConfigs->clear();
        if (exePath.empty() || configs.empty()) return false;
        std::vector<TaggedRainmeterBang> items;
        items.reserve(configs.size());
        for (const auto& cfg : configs) {
            if (!cfg.empty()) {
                items.push_back(TaggedRainmeterBang{cfg, L"[!Refresh \"" + cfg + L"\"]"});
            }
        }
        return SendTaggedRainmeterBangListChunked(
            exePath, items, {}, logger, shouldAbort, outRefreshedLowerConfigs);
    }

    static bool ApplyRainmeterAccentsInMemory(
        const SetupEnvironmentInfo& env,
        const std::vector<ColorPatchTarget>& targets,
        const std::wstring& accentHex,
        std::set<std::wstring>& outAffectedConfigs,
        int& outModifiedCount,
        AppLogger* logger = nullptr,
        const std::function<bool()>& shouldAbort = {},
        std::set<std::wstring>* outDispatchedLowerConfigs = nullptr) {
        outAffectedConfigs.clear();
        outModifiedCount = 0;
        if (outDispatchedLowerConfigs) outDispatchedLowerConfigs->clear();
        if (targets.empty() || accentHex.empty() || env.rainmeterExePath.empty()) return false;

        std::vector<TaggedRainmeterBang> items;
        auto addCfg = [&](const std::wstring& cfg) {
            if (!cfg.empty()) outAffectedConfigs.insert(cfg);
        };

        std::unordered_map<std::wstring, std::vector<RainmeterColorVarEntry>> varsByCfg;
        for (const auto& t : targets) {
            if (ToLowerW(t.section) != L"variables") continue;
            auto appendVarForCfg = [&](const std::wstring& cfg) {
                if (cfg.empty()) return;
                auto& vec = varsByCfg[ToLowerW(cfg)];
                const std::wstring lowK = ToLowerW(t.key);
                for (auto& existing : vec) {
                    if (ToLowerW(existing.key) == lowK) {
                        existing = RainmeterColorVarEntry{t.section, t.key, t.origValue};
                        return;
                    }
                }
                vec.push_back(RainmeterColorVarEntry{t.section, t.key, t.origValue});
            };
            appendVarForCfg(t.configName);
            for (const auto& dc : t.dependentConfigs) {
                appendVarForCfg(dc);
            }
        }

        for (const auto& t : targets) {
            std::vector<std::wstring> cfgs;
            cfgs.push_back(t.configName);
            for (const auto& dc : t.dependentConfigs) {
                cfgs.push_back(dc);
            }

            const std::wstring lowSec = ToLowerW(t.section);
            if (lowSec == L"variables") {
                const std::wstring newVal = FormatRainmeterTargetValue(t.key, accentHex, t.origValue);
                const std::wstring quotedArg = FormatRainmeterBangArg(newVal);
                for (const auto& cfg : cfgs) {
                    items.push_back(TaggedRainmeterBang{
                        cfg,
                        L"[!SetVariable \"" + t.key + L"\" " + quotedArg + L" \"" + cfg + L"\"]"});
                    addCfg(cfg);
                    ++outModifiedCount;
                }
                continue;
            }

            // Build consumer list for SetOption: if MeterStyle consumers exist, broadcast to all inheriting meters;
            // also include t.section itself in case t.section is a direct meter.
            std::vector<std::wstring> destSections;
            if (!t.section.empty()) {
                destSections.push_back(t.section);
            }
            for (const auto& m : t.consumerSections) {
                bool dup = false;
                for (const auto& existing : destSections) {
                    if (ToLowerW(existing) == ToLowerW(m)) {
                        dup = true;
                        break;
                    }
                }
                if (!dup) destSections.push_back(m);
            }

            if (t.key == L"__AL_COLORMATRIX__") {
                const std::wstring cm5 = FormatRainmeterColorMatrix5(accentHex);
                for (const auto& cfg : cfgs) {
                    for (const auto& sec : destSections) {
                        items.push_back(TaggedRainmeterBang{cfg, L"[!SetOption \"" + sec + L"\" ColorMatrix1 \"0;0;0;0;0\" \"" + cfg + L"\"]"});
                        items.push_back(TaggedRainmeterBang{cfg, L"[!SetOption \"" + sec + L"\" ColorMatrix2 \"0;0;0;0;0\" \"" + cfg + L"\"]"});
                        items.push_back(TaggedRainmeterBang{cfg, L"[!SetOption \"" + sec + L"\" ColorMatrix3 \"0;0;0;0;0\" \"" + cfg + L"\"]"});
                        items.push_back(TaggedRainmeterBang{cfg, L"[!SetOption \"" + sec + L"\" ColorMatrix4 \"0;0;0;1;0\" \"" + cfg + L"\"]"});
                        items.push_back(TaggedRainmeterBang{cfg, L"[!SetOption \"" + sec + L"\" ColorMatrix5 " + FormatRainmeterBangArg(cm5) + L" \"" + cfg + L"\"]"});
                        ++outModifiedCount;
                    }
                    addCfg(cfg);
                }
            } else {
                const auto varIt = varsByCfg.find(ToLowerW(t.configName));
                std::wstring resolvedOrig = t.origValue;
                if (varIt != varsByCfg.end()) {
                    bool varSub = false;
                    std::wstring substituted = SubstituteRainmeterColorVarsWithAccent(
                        t.origValue, varIt->second, accentHex, varSub);
                    if (varSub) {
                        resolvedOrig = std::move(substituted);
                    }
                }
                const std::wstring newVal = FormatRainmeterTargetValue(t.key, accentHex, resolvedOrig);
                const std::wstring quotedArg = FormatRainmeterBangArg(newVal);
                for (const auto& cfg : cfgs) {
                    for (const auto& sec : destSections) {
                        items.push_back(TaggedRainmeterBang{
                            cfg,
                            L"[!SetOption \"" + sec + L"\" \"" + t.key + L"\" " + quotedArg + L" \"" + cfg + L"\"]"});
                        ++outModifiedCount;
                    }
                    addCfg(cfg);
                }
            }
        }

        return SendTaggedRainmeterBangListChunked(
            env.rainmeterExePath, items, outAffectedConfigs, logger, shouldAbort, outDispatchedLowerConfigs);
    }

    static bool QueryFileStampW(const std::wstring& path, FILETIME& outMtime, std::uint64_t& outSize) {
        outMtime = FILETIME{};
        outSize = 0;
        WIN32_FILE_ATTRIBUTE_DATA fad{};
        if (path.empty() || !GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad)) {
            return false;
        }
        outMtime = fad.ftLastWriteTime;
        ULARGE_INTEGER sz{};
        sz.LowPart = fad.nFileSizeLow;
        sz.HighPart = fad.nFileSizeHigh;
        outSize = sz.QuadPart;
        return true;
    }

    std::vector<ColorPatchTarget> GetCachedRainmeterColorTargets(
        const SetupEnvironmentInfo& env,
        const std::wstring& iniPath,
        const std::wstring& varFilterCsv,
        bool forceRescan) {
        if (invalidateCache_.exchange(false)) {
            std::lock_guard<std::mutex> lk(mu_);
            targetCache_.clear();
        }
        const std::wstring normPath = NormalizePathForCompareW(iniPath);
        const std::wstring lowFilter = ToLowerW(varFilterCsv);
        FILETIME ft{};
        std::uint64_t fsz = 0;
        const bool haveStamp = QueryFileStampW(iniPath, ft, fsz);

        if (!forceRescan && haveStamp) {
            std::lock_guard<std::mutex> lk(mu_);
            for (const auto& entry : targetCache_) {
                if (entry.normIniPath == normPath &&
                    entry.lowerVarFilter == lowFilter &&
                    entry.fileSize == fsz &&
                    entry.mtime.dwLowDateTime == ft.dwLowDateTime &&
                    entry.mtime.dwHighDateTime == ft.dwHighDateTime) {
                    return entry.targets;
                }
            }
        }

        auto scanned = DiscoverRainmeterColorTargets(env, iniPath, varFilterCsv);
        if (haveStamp) {
            std::lock_guard<std::mutex> lk(mu_);
            for (auto& entry : targetCache_) {
                if (entry.normIniPath == normPath && entry.lowerVarFilter == lowFilter) {
                    entry.mtime = ft;
                    entry.fileSize = fsz;
                    entry.targets = scanned;
                    return scanned;
                }
            }
            targetCache_.push_back(CachedColorTargetsEntry{normPath, lowFilter, ft, fsz, scanned});
        }
        return scanned;
    }

    void ExecuteTask(const SetupApplyTask& task, SetupEnvironmentInfo env, ProfileStore* store, AppLogger* logger) {
        const std::wstring rmSig = BuildRainmeterSignature(task.profile);
        const std::wstring wpSig = BuildWallpaperSignature(task.profile);

        bool curWasAccentOverridden = false;
        bool curWasLayoutOverridden = false;
        bool curStartupDiscovered = false;
        std::vector<std::wstring> prevAccentConfigs;
        std::wstring prevRmSig;
        std::wstring prevWpSig;
        HWND prevRmHwnd = nullptr;
        bool curLastWpOverridden = false;
        {
            std::lock_guard<std::mutex> lk(mu_);
            curWasAccentOverridden = wasAccentOverridden_;
            curWasLayoutOverridden = wasLayoutOverridden_;
            curStartupDiscovered = startupDiscovered_;
            prevAccentConfigs = activeAccentConfigs_;
            prevRmSig = lastRainmeterSig_;
            prevWpSig = lastWallpaperSig_;
            prevRmHwnd = lastRmHwnd_;
            curLastWpOverridden = lastWallpaperOverridden_;
        }

        // 1. Rainmeter FIRST (<25ms via WM_COPYDATA): never allow Lively CLI stalls to starve widgets.
        const HWND curRmHwndNow = FindWindowW(L"DummyRainWClass", nullptr);
        const bool rmRestartedForAccent =
            !task.profile.accentHex.empty() &&
            curRmHwndNow != nullptr &&
            prevRmHwnd != nullptr &&
            curRmHwndNow != prevRmHwnd;

        const bool rmRelevant =
            task.forceApply ||
            task.profile.rainmeterMode != RainmeterMode::Inherit ||
            !task.profile.accentHex.empty() ||
            curWasAccentOverridden ||
            !prevAccentConfigs.empty() ||
            curWasLayoutOverridden ||
            !prevRmSig.empty();

        const bool needAccentRestore =
            task.profile.accentHex.empty() &&
            (curWasAccentOverridden || !prevAccentConfigs.empty());
        const bool needLayoutRestore =
            (task.profile.rainmeterMode == RainmeterMode::Inherit && curWasLayoutOverridden);

        bool rmWaitAborted = false;
        auto ensureRainmeterStarted = [&]() -> bool {
            if (FindWindowW(L"DummyRainWClass", nullptr)) return false;
            if (!env.rainmeterExePath.empty() && FileExistsW(env.rainmeterExePath)) {
                LaunchBackgroundApp(env.rainmeterExePath);
                for (int w = 0; w < 50; ++w) {
                    if (SleepInterruptible(50, true)) {
                        rmWaitAborted = true;
                        return false;
                    }
                    if (FindWindowW(L"DummyRainWClass", nullptr)) {
                        return true;
                    }
                }
            }
            return false;
        };

        auto persistRecoveryStateBeforeExternalApply = [&]() {
            if (!store) return;
            bool initLivelyKnown = false;
            bool initLively = false;
            std::wstring initTarget;
            std::vector<std::wstring> accentCfgs;
            {
                std::lock_guard<std::mutex> lk(mu_);
                std::lock_guard<std::mutex> plk(playerMu_);
                initLivelyKnown = initialLivelyStateKnown_;
                initLively = initialLivelyActive_;
                initTarget = initialLivelyTarget_;
                accentCfgs = activeAccentConfigs_;
            }
            store->SaveSessionState(
                task.profile.rainmeterMode,
                curLastWpOverridden || task.profile.wallpaperKind != WallpaperKind::Inherit,
                curWasLayoutOverridden,
                initLivelyKnown,
                initLively,
                initTarget,
                accentCfgs);
        };

        if (!env.rainmeterExePath.empty() && rmRelevant &&
            (task.forceApply || rmSig != prevRmSig || needAccentRestore || needLayoutRestore || rmRestartedForAccent)) {
            if (curStartupDiscovered &&
                task.profile.rainmeterMode != RainmeterMode::Inherit &&
                !curWasLayoutOverridden) {
                if (!CaptureBaselineRainmeterLayout(env)) {
                    if (logger) {
                        logger->Write(
                            L"WARN",
                            L"Rainmeter baseline capture failed; refusing to replace the current layout");
                    }
                    return;
                }
                curWasLayoutOverridden = true;
            }

            if ((task.profile.rainmeterMode != RainmeterMode::Inherit || curWasLayoutOverridden) &&
                !GetBaselineRainmeterIniPath(env).empty() &&
                !FileExistsW(GetBaselineRainmeterIniPath(env))) {
                if (logger) {
                    logger->Write(
                        L"WARN",
                        L"Rainmeter baseline is unavailable; preserving the current layout");
                }
                return;
            }
            persistRecoveryStateBeforeExternalApply();

            std::wstring iniToScan = env.rainmeterIniPath;
            const std::wstring baselineIni = GetBaselineRainmeterIniPath(env);
            if (task.profile.rainmeterMode == RainmeterMode::Layout &&
                !task.profile.rainmeterLayout.empty() &&
                !env.rainmeterLayoutsDir.empty()) {
                std::wstring layIni = JoinPathW(JoinPathW(env.rainmeterLayoutsDir, task.profile.rainmeterLayout), L"Rainmeter.ini");
                if (FileExistsW(layIni)) iniToScan = layIni;
            } else if (needLayoutRestore && !baselineIni.empty() && FileExistsW(baselineIni)) {
                iniToScan = baselineIni;
            }

            // Avoid diffing stale Rainmeter.ini right after a !LoadLayout command (<1.2s)
            const auto nowClock = std::chrono::steady_clock::now();
            const bool recentFullLoad =
                (lastFullLoadLayoutTime_.time_since_epoch().count() != 0) &&
                (std::chrono::duration_cast<std::chrono::milliseconds>(nowClock - lastFullLoadLayoutTime_).count() < 1200);

            std::set<std::wstring> prevAccentSet(prevAccentConfigs.begin(), prevAccentConfigs.end());

            // Step A: Apply / restore Rainmeter layout FIRST so target configs are active in memory
            bool rmColdStarted = false;
            bool usedFullLoadLayout = false;
            bool fastReloaded = false;
            bool didStepALayoutOp = false;

            auto sendLoadLayout = [&](const std::wstring& layoutName) {
                DWORD rmErr = 0;
                const bool sent = SendRainmeterBangsFast(
                    env.rainmeterExePath, L"[!LoadLayout \"" + layoutName + L"\"]", &rmErr);
                if (sent) {
                    lastFullLoadLayoutTime_ = std::chrono::steady_clock::now();
                    usedFullLoadLayout = true;
                    if (logger) {
                        logger->Write(L"INFO", L"Rainmeter !LoadLayout " + layoutName);
                    }
                } else if (logger) {
                    logger->Write(
                        L"WARN",
                        L"Rainmeter !LoadLayout failed (" + layoutName + L") err=" + std::to_wstring(rmErr));
                }
            };

            if (task.profile.rainmeterMode == RainmeterMode::Layout && !task.profile.rainmeterLayout.empty()) {
                didStepALayoutOp = true;
                rmColdStarted = ensureRainmeterStarted();
                if (rmWaitAborted || IsAbortRequested()) return;
                if (FindWindowW(L"DummyRainWClass", nullptr)) {
                    if (recentFullLoad || !TryApplyRainmeterLayoutDiffFast(
                            env, iniToScan, false, prevAccentSet, logger, 0,
                            task.profile.rainmeterLayout.c_str(), &fastReloaded)) {
                        sendLoadLayout(task.profile.rainmeterLayout);
                    }
                    curWasLayoutOverridden = true;
                }
            } else if (task.profile.rainmeterMode == RainmeterMode::Clear) {
                didStepALayoutOp = true;
                rmColdStarted = ensureRainmeterStarted();
                if (rmWaitAborted || IsAbortRequested()) return;
                if (recentFullLoad && SleepInterruptible(450, true)) return;
                if (FindWindowW(L"DummyRainWClass", nullptr)) {
                    TryApplyRainmeterLayoutDiffFast(
                        env, L"", true, prevAccentSet, logger, 0, L"Clear", nullptr, true);
                    curWasLayoutOverridden = true;
                }
            } else if (needLayoutRestore && !baselineIni.empty() && FileExistsW(baselineIni)) {
                didStepALayoutOp = true;
                rmColdStarted = ensureRainmeterStarted();
                if (rmWaitAborted || IsAbortRequested()) return;
                if (RestoreRainmeterLayoutExactly(env, baselineIni, logger)) {
                    curWasLayoutOverridden = false;
                    DeleteFileW(baselineIni.c_str());
                }
            } else if (needLayoutRestore) {
                if (logger) {
                    logger->Write(
                        L"WARN",
                        L"Rainmeter baseline is unavailable; preserving the current layout on Inherit switch");
                }
            } else if (!task.profile.accentHex.empty()) {
                rmColdStarted = ensureRainmeterStarted();
                if (rmWaitAborted || IsAbortRequested()) return;
            }

            const bool rainmeterCommandsAvailable =
                FindWindowW(L"DummyRainWClass", nullptr) != nullptr;
            if (!rainmeterCommandsAvailable && logger) {
                logger->Write(
                    L"WARN",
                    L"Rainmeter is not ready; skipping layout and accent commands until a later desktop apply");
            }

            if (rainmeterCommandsAvailable) {
                auto commitPartialRainmeterState = [&](const std::vector<std::wstring>& retainedAccents) {
                    {
                        std::lock_guard<std::mutex> lk(mu_);
                        wasLayoutOverridden_ = curWasLayoutOverridden;
                        activeAccentConfigs_ = retainedAccents;
                        wasAccentOverridden_ = !activeAccentConfigs_.empty();
                        lastRmHwnd_ = FindWindowW(L"DummyRainWClass", nullptr);
                        lastRainmeterSig_ = L"__partial__";
                    }
                    persistRecoveryStateBeforeExternalApply();
                };

                if (task.profile.rainmeterMode != RainmeterMode::Clear) {
                    DWORD stepASettleMs = 0;
                    if (rmColdStarted) {
                        stepASettleMs = 550;
                    } else if (usedFullLoadLayout) {
                        stepASettleMs = 420;
                    } else if (fastReloaded) {
                        stepASettleMs = 280;
                    }
                    if (stepASettleMs > 0 && SleepInterruptible(stepASettleMs, true)) {
                        const std::vector<std::wstring> emptyRetained;
                        commitPartialRainmeterState(didStepALayoutOp ? emptyRetained : prevAccentConfigs);
                        return;
                    }
                }

                // Step B: Restore previously accented configs when staying on the same Inherit layout or returning to default colors,
                // then push new accent bangs in memory (never mutating .ini/.inc skin files on disk).
                std::set<std::wstring> affectedConfigs;
                int modifiedCount = 0;
                std::vector<std::wstring> nextAccentConfigs;
                const auto abortCheck = [this]() { return IsAbortRequested(); };
                std::vector<std::wstring> remainingPrevAccents;
                if (!didStepALayoutOp && task.profile.rainmeterMode != RainmeterMode::Clear) {
                    remainingPrevAccents = prevAccentConfigs;
                }
                auto subtractDispatched = [](std::vector<std::wstring>& list,
                                             const std::set<std::wstring>& dispatchedLower) {
                    list.erase(
                        std::remove_if(list.begin(), list.end(), [&](const std::wstring& cfg) {
                            return dispatchedLower.find(ToLowerW(cfg)) != dispatchedLower.end();
                        }),
                        list.end());
                };
                auto mergeAccentLists = [](const std::vector<std::wstring>& base,
                                           const std::set<std::wstring>& extraLower,
                                           const std::set<std::wstring>& sourceNames) {
                    std::vector<std::wstring> merged = base;
                    std::set<std::wstring> seen;
                    for (const auto& c : merged) {
                        seen.insert(ToLowerW(c));
                    }
                    for (const auto& name : sourceNames) {
                        const std::wstring low = ToLowerW(name);
                        if (extraLower.find(low) != extraLower.end() && seen.insert(low).second) {
                            merged.push_back(name);
                        }
                    }
                    return merged;
                };

                if (task.profile.rainmeterMode != RainmeterMode::Clear && !task.profile.accentHex.empty()) {
                    auto targets = GetCachedRainmeterColorTargets(
                        env, iniToScan, task.profile.colorVarFilter, task.forceApply || rmRestartedForAccent);
                    if (!prevAccentConfigs.empty() && !didStepALayoutOp && !rmColdStarted && !rmRestartedForAccent) {
                        std::set<std::wstring> refreshedLower;
                        const bool refreshOk = RefreshRainmeterConfigList(
                            env.rainmeterExePath, prevAccentConfigs, logger, abortCheck, &refreshedLower);
                        subtractDispatched(remainingPrevAccents, refreshedLower);
                        if (IsAbortRequested() || (!refreshOk && abortCheck())) {
                            commitPartialRainmeterState(remainingPrevAccents);
                            return;
                        }
                        if (refreshOk && SleepInterruptible(280, true)) {
                            commitPartialRainmeterState(remainingPrevAccents);
                            return;
                        }
                    } else if (didStepALayoutOp || rmColdStarted || rmRestartedForAccent) {
                        remainingPrevAccents.clear();
                    }

                    std::set<std::wstring> dispatchedNewLower;
                    const bool accentOk = ApplyRainmeterAccentsInMemory(
                        env, targets, task.profile.accentHex, affectedConfigs, modifiedCount,
                        logger, abortCheck, &dispatchedNewLower);
                    if (IsAbortRequested()) {
                        commitPartialRainmeterState(
                            mergeAccentLists(remainingPrevAccents, dispatchedNewLower, affectedConfigs));
                        return;
                    }
                    for (const auto& cfg : affectedConfigs) {
                        if (dispatchedNewLower.find(ToLowerW(cfg)) != dispatchedNewLower.end()) {
                            nextAccentConfigs.push_back(cfg);
                        }
                    }
                    for (const auto& remCfg : remainingPrevAccents) {
                        const std::wstring low = ToLowerW(remCfg);
                        bool dup = false;
                        for (const auto& nc : nextAccentConfigs) {
                            if (ToLowerW(nc) == low) {
                                dup = true;
                                break;
                            }
                        }
                        if (!dup) nextAccentConfigs.push_back(remCfg);
                    }
                    curWasAccentOverridden = accentOk && !nextAccentConfigs.empty();
                    if (logger) {
                        logger->Write(
                            accentOk ? L"INFO" : L"WARN",
                            L"Rainmeter in-memory accent " + task.profile.accentHex +
                            L" across " + std::to_wstring(affectedConfigs.size()) +
                            L" config(s), targets=" + std::to_wstring(targets.size()) +
                            L", bangs=" + std::to_wstring(modifiedCount) +
                            (accentOk ? L"" : L" (send failed)"));
                    }
                } else {
                    if (!prevAccentConfigs.empty() && !didStepALayoutOp) {
                        std::set<std::wstring> refreshedLower;
                        RefreshRainmeterConfigList(
                            env.rainmeterExePath, prevAccentConfigs, logger, abortCheck, &refreshedLower);
                        subtractDispatched(remainingPrevAccents, refreshedLower);
                        if (IsAbortRequested()) {
                            commitPartialRainmeterState(remainingPrevAccents);
                            return;
                        }
                        if (logger) {
                            logger->Write(L"INFO", L"Rainmeter restored on-disk colors for " +
                                          std::to_wstring(prevAccentConfigs.size()) + L" config(s)");
                        }
                        nextAccentConfigs = std::move(remainingPrevAccents);
                    }
                    curWasAccentOverridden = !nextAccentConfigs.empty();
                }

                {
                    std::lock_guard<std::mutex> lk(mu_);
                    wasLayoutOverridden_ = curWasLayoutOverridden;
                    wasAccentOverridden_ = curWasAccentOverridden;
                    activeAccentConfigs_ = std::move(nextAccentConfigs);
                    lastRmHwnd_ = FindWindowW(L"DummyRainWClass", nullptr);
                    lastRainmeterSig_ = rmSig;
                }
            }
        }

        if (IsAbortRequested()) return;

        // 2. Wallpaper Layer SECOND (Lively / Static / Inherit restore)
        const bool wpRelevant =
            task.forceApply ||
            task.profile.wallpaperKind != WallpaperKind::Inherit ||
            curLastWpOverridden;
        if (wpRelevant && (task.forceApply || wpSig != prevWpSig)) {
            // Persist the intended wallpaper override before invoking Lively so an
            // interrupted tool process cannot mistake SceneDeck's wallpaper for a
            // user baseline on its next start.
            if (store) {
                bool initLivelyKnown = false;
                bool initLively = false;
                bool layoutOverridden = false;
                std::wstring initTarget;
                std::vector<std::wstring> accentCfgs;
                {
                    std::lock_guard<std::mutex> lk(mu_);
                    std::lock_guard<std::mutex> plk(playerMu_);
                    initLivelyKnown = initialLivelyStateKnown_;
                    initLively = initialLivelyActive_;
                    layoutOverridden = wasLayoutOverridden_;
                    initTarget = initialLivelyTarget_;
                    accentCfgs = activeAccentConfigs_;
                }
                store->SaveSessionState(
                    task.profile.rainmeterMode,
                    curLastWpOverridden || task.profile.wallpaperKind != WallpaperKind::Inherit,
                    layoutOverridden,
                    initLivelyKnown,
                    initLively,
                    initTarget,
                    accentCfgs);
            }
            if (ApplyWallpaperLayer(env, task.profile, logger) && !IsAbortRequested()) {
                std::lock_guard<std::mutex> lk(mu_);
                lastWallpaperSig_ = wpSig;
            }
        }

        if (store) {
            bool wpOver = false;
            bool layOver = false;
            bool initLivelyKnown = false;
            bool initLively = false;
            std::wstring initTarget;
            std::vector<std::wstring> accentCfgs;
            {
                std::lock_guard<std::mutex> lk(mu_);
                std::lock_guard<std::mutex> plk(playerMu_);
                wpOver = lastWallpaperOverridden_;
                layOver = wasLayoutOverridden_;
                initLivelyKnown = initialLivelyStateKnown_;
                initLively = initialLivelyActive_;
                initTarget = initialLivelyTarget_;
                accentCfgs = activeAccentConfigs_;
            }
            store->SaveSessionState(
                task.profile.rainmeterMode,
                wpOver || (task.profile.wallpaperKind != WallpaperKind::Inherit),
                layOver,
                initLivelyKnown,
                initLively,
                initTarget,
                accentCfgs);
        }
    }

    void ThreadLoop() {
        setup_detail::ScopedComApt comSta;
        for (;;) {
            SetupApplyTask task;
            bool runTask = false;
            bool runSanitize = false;
            SetupEnvironmentInfo env;
            ProfileStore* store = nullptr;
            AppLogger* logger = nullptr;
            {
                std::unique_lock<std::mutex> lk(mu_);
                cv_.wait(lk, [&]() {
                    return stopping_ || hasPending_ || sanitizeRequested_.load();
                });
                if (stopping_) break;
                if (sanitizeRequested_.exchange(false)) {
                    runSanitize = true;
                }
                if (hasPending_) {
                    task = std::move(pending_);
                    hasPending_ = false;
                    runTask = true;
                    env = env_;
                    store = store_;
                    logger = logger_;
                }
            }
            if (runSanitize) {
                SanitizeActiveLivelyPlayers();
            }
            if (runTask) {
                ExecuteTask(task, env, store, logger);
            }
        }
    }

    struct CachedColorTargetsEntry {
        std::wstring normIniPath;
        std::wstring lowerVarFilter;
        FILETIME mtime{};
        std::uint64_t fileSize = 0;
        std::vector<ColorPatchTarget> targets;
    };

    mutable std::mutex mu_;
    mutable std::mutex playerMu_;
    mutable std::condition_variable cv_;
    std::thread worker_;
    SetupEnvironmentInfo env_;
    ProfileStore* store_ = nullptr;
    AppLogger* logger_ = nullptr;
    SetupApplyTask pending_;
    bool hasPending_ = false;
    bool stopping_ = false;
    bool wasAccentOverridden_ = false;
    bool wasLayoutOverridden_ = false;
    bool lastWallpaperOverridden_ = false;
    bool initialLivelyStateKnown_ = false;
    bool initialLivelyActive_ = false;
    bool baselineCaptured_ = false;
    bool everOverrodeWallpaper_ = false;
    bool startupDiscovered_ = false;
    bool keepLivelyPlayersHiddenOnStop_ = false;
    std::atomic<bool> invalidateCache_{false};
    std::atomic<bool> sanitizeRequested_{false};
    std::vector<CachedColorTargetsEntry> targetCache_;
    std::vector<std::wstring> activeAccentConfigs_;
    std::wstring initialLivelyTarget_;
    std::wstring currentLivelyTarget_;
    std::wstring lastRainmeterSig_;
    std::wstring lastWallpaperSig_;
    HWND lastRmHwnd_ = nullptr;
    std::chrono::steady_clock::time_point lastFullLoadLayoutTime_{};
    std::vector<HWND> hiddenLivelyHwnds_;
};

inline std::wstring BrowseForMediaOrImageFile(HWND owner, bool livelyMode) {
    wchar_t fileBuf[MAX_PATH]{};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    if (livelyMode) {
        ofn.lpstrFilter =
            L"Lively Media & Web (*.mp4;*.webm;*.mkv;*.gif;*.html;*.htm)\0*.mp4;*.webm;*.mkv;*.gif;*.html;*.htm\0"
            L"Lively Manifest (LivelyInfo.json)\0LivelyInfo.json\0"
            L"All Files (*.*)\0*.*\0";
        ofn.lpstrTitle = L"Choose Lively Wallpaper File";
    } else {
        ofn.lpstrFilter =
            L"Wallpaper Images (*.jpg;*.jpeg;*.png;*.webp;*.bmp)\0*.jpg;*.jpeg;*.png;*.webp;*.bmp\0"
            L"All Files (*.*)\0*.*\0";
        ofn.lpstrTitle = L"Choose Desktop Wallpaper Image";
    }
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileNameW(&ofn)) {
        return fileBuf;
    }
    return L"";
}

inline std::wstring BrowseForWallpaperFolder(HWND owner) {
    setup_detail::ScopedComApt com;
    (void)com;
    ComPtr<IFileOpenDialog> dlg;
    HRESULT hr = CoCreateInstance(
        setup_detail::kClsidFileOpenDialogSetup,
        nullptr,
        CLSCTX_INPROC_SERVER,
        setup_detail::kIidIFileOpenDialogSetup,
        reinterpret_cast<void**>(dlg.put()));
    if (FAILED(hr) || !dlg) {
        return L"";
    }
    DWORD opts = 0;
    if (SUCCEEDED(dlg->GetOptions(&opts))) {
        dlg->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
    }
    dlg->SetTitle(L"Choose Slideshow Wallpaper Folder");
    if (SUCCEEDED(dlg->Show(owner))) {
        ComPtr<IShellItem> item;
        if (SUCCEEDED(dlg->GetResult(item.put())) && item) {
            PWSTR path = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
                std::wstring out = path;
                CoTaskMemFree(path);
                return out;
            }
        }
    }
    return L"";
}

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/platform/al_d2d_renderer.hpp
// ---------------------------------------------------------------------------
namespace al {

inline constexpr IID kIidID2D1FactoryAl = {
    0x06152247, 0x6f50, 0x465a, {0x92, 0x45, 0x11, 0x8b, 0xfd, 0x3b, 0x60, 0x07}};
inline constexpr IID kIidIDWriteFactoryAl = {
    0xb859ee5a, 0xd838, 0x4b5b, {0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48}};
inline constexpr CLSID kClsidWicImagingFactoryAl = {
    0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
inline constexpr IID kIidWicImagingFactoryAl = {
    0xec5ec8a9, 0xc395, 0x4314, {0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70}};
inline constexpr GUID kWicPixelFormat32bppPbgraAl = {
    0x6fddc324, 0x4e03, 0x4bfe, {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x10}};

namespace d2d_detail {

inline D2D1_COLOR_F MakeColor(float r, float g, float b, float a = 1.0f) {
    D2D1_COLOR_F c{};
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}

inline D2D1_COLOR_F HexColor(std::uint32_t rgb, float a = 1.0f) {
    float r = static_cast<float>((rgb >> 16) & 0xFFu) / 255.0f;
    float g = static_cast<float>((rgb >> 8) & 0xFFu) / 255.0f;
    float b = static_cast<float>(rgb & 0xFFu) / 255.0f;
    return MakeColor(r, g, b, a);
}

inline D2D1_COLOR_F LerpColor(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t) {
    float k = std::clamp(t, 0.0f, 1.0f);
    return MakeColor(
        a.r + (b.r - a.r) * k,
        a.g + (b.g - a.g) * k,
        a.b + (b.b - a.b) * k,
        a.a + (b.a - a.a) * k);
}

inline D2D1_RECT_F MakeRect(float l, float t, float r, float b) {
    D2D1_RECT_F rc{};
    rc.left = l;
    rc.top = t;
    rc.right = r;
    rc.bottom = b;
    return rc;
}

inline D2D1_ROUNDED_RECT MakeRoundedRect(float l, float t, float r, float b, float rx, float ry) {
    D2D1_ROUNDED_RECT rr{};
    rr.rect = MakeRect(l, t, r, b);
    rr.radiusX = rx;
    rr.radiusY = ry;
    return rr;
}

inline D2D1_POINT_2F MakePoint(float x, float y) {
    D2D1_POINT_2F pt{};
    pt.x = x;
    pt.y = y;
    return pt;
}

inline D2D1_MATRIX_3X2_F MakeIdentityMatrix() {
    D2D1_MATRIX_3X2_F m{};
    m._11 = 1.0f;
    m._22 = 1.0f;
    return m;
}

inline D2D1_COLOR_F ReadDesktopFallbackBgColor(float& outLuma) {
    std::wstring val = ReadRegString(HKEY_CURRENT_USER, L"Control Panel\\Colors", L"Background");
    unsigned r = 229, g = 229, b = 229;
    if (!val.empty() && std::swscanf(val.c_str(), L"%u %u %u", &r, &g, &b) == 3) {
        float rf = std::clamp(static_cast<float>(r) / 255.0f, 0.0f, 1.0f);
        float gf = std::clamp(static_cast<float>(g) / 255.0f, 0.0f, 1.0f);
        float bf = std::clamp(static_cast<float>(b) / 255.0f, 0.0f, 1.0f);
        outLuma = 0.2126f * rf + 0.7152f * gf + 0.0722f * bf;
        return MakeColor(rf, gf, bf, 1.0f);
    }
    outLuma = 0.85f;
    return HexColor(0xE5E5E5, 1.0f);
}

// Performs a silky two-pass separable Gaussian blur once on load in premultiplied BGRA order,
// avoiding bilinear pixelation blocks while computing perceptual luminance for adaptive Acrylic glass.
inline void GaussianBlurPbgraAndLuminance(
    const std::vector<std::uint8_t>& src,
    UINT width,
    UINT height,
    int radius,
    float sigma,
    std::vector<std::uint8_t>& dst,
    float& outAvgLuminance) {
    dst.resize(src.size());
    if (width == 0 || height == 0 || src.size() < static_cast<size_t>(width) * height * 4) {
        outAvgLuminance = 0.85f;
        return;
    }

    const size_t pixelCount = static_cast<size_t>(width) * height;
    double lumaSum = 0.0;
    for (size_t idx = 0; idx < pixelCount; ++idx) {
        const float b = static_cast<float>(src[idx * 4 + 0]) / 255.0f;
        const float g = static_cast<float>(src[idx * 4 + 1]) / 255.0f;
        const float r = static_cast<float>(src[idx * 4 + 2]) / 255.0f;
        lumaSum += 0.2126 * r + 0.7152 * g + 0.0722 * b;
    }
    outAvgLuminance = static_cast<float>(lumaSum / static_cast<double>(pixelCount));

    std::vector<float> kernel(static_cast<size_t>(2 * radius + 1), 0.0f);
    float kSum = 0.0f;
    const float invTwoSigma2 = 1.0f / (2.0f * sigma * sigma);
    for (int k = -radius; k <= radius; ++k) {
        float w = std::exp(-static_cast<float>(k * k) * invTwoSigma2);
        kernel[static_cast<size_t>(k + radius)] = w;
        kSum += w;
    }
    for (float& w : kernel) {
        w /= kSum;
    }

    std::vector<float> tmp(pixelCount * 4, 0.0f);
    const int iw = static_cast<int>(width);
    const int ih = static_cast<int>(height);

    // Horizontal pass
    for (int y = 0; y < ih; ++y) {
        const size_t rowBase = static_cast<size_t>(y) * width * 4;
        for (int x = 0; x < iw; ++x) {
            float b = 0.0f, g = 0.0f, r = 0.0f, a = 0.0f;
            for (int k = -radius; k <= radius; ++k) {
                int sx = std::clamp(x + k, 0, iw - 1);
                const float w = kernel[static_cast<size_t>(k + radius)];
                const size_t si = rowBase + static_cast<size_t>(sx) * 4;
                b += w * static_cast<float>(src[si + 0]);
                g += w * static_cast<float>(src[si + 1]);
                r += w * static_cast<float>(src[si + 2]);
                a += w * static_cast<float>(src[si + 3]);
            }
            const size_t di = rowBase + static_cast<size_t>(x) * 4;
            tmp[di + 0] = b;
            tmp[di + 1] = g;
            tmp[di + 2] = r;
            tmp[di + 3] = a;
        }
    }

    // Vertical pass
    for (int y = 0; y < ih; ++y) {
        const size_t rowBase = static_cast<size_t>(y) * width * 4;
        for (int x = 0; x < iw; ++x) {
            float b = 0.0f, g = 0.0f, r = 0.0f, a = 0.0f;
            for (int k = -radius; k <= radius; ++k) {
                int sy = std::clamp(y + k, 0, ih - 1);
                const float w = kernel[static_cast<size_t>(k + radius)];
                const size_t si = (static_cast<size_t>(sy) * width + static_cast<size_t>(x)) * 4;
                b += w * tmp[si + 0];
                g += w * tmp[si + 1];
                r += w * tmp[si + 2];
                a += w * tmp[si + 3];
            }
            const size_t di = rowBase + static_cast<size_t>(x) * 4;
            dst[di + 0] = static_cast<std::uint8_t>(std::clamp(std::lround(b), 0L, 255L));
            dst[di + 1] = static_cast<std::uint8_t>(std::clamp(std::lround(g), 0L, 255L));
            dst[di + 2] = static_cast<std::uint8_t>(std::clamp(std::lround(r), 0L, 255L));
            dst[di + 3] = static_cast<std::uint8_t>(std::clamp(std::lround(a), 0L, 255L));
        }
    }
}

inline void BuildCanonicalBlurredShadowPbgra(
    UINT texW,
    UINT texH,
    float margin,
    float canonW,
    float canonH,
    float canonSkew,
    int radius,
    float sigma,
    std::vector<std::uint8_t>& outPbgra) {
    const size_t pixelCount = static_cast<size_t>(texW) * texH;
    std::vector<float> alpha(pixelCount, 0.0f);

    const float topY = margin;
    const float botY = margin + canonH;
    const float blX = margin;

    // 4x4 subpixel antialiased rasterization of the canonical parallelogram shadow caster
    for (UINT y = 0; y < texH; ++y) {
        for (UINT x = 0; x < texW; ++x) {
            int hits = 0;
            for (int sy = 0; sy < 4; ++sy) {
                const float py = static_cast<float>(y) + (static_cast<float>(sy) + 0.5f) * 0.25f;
                if (py < topY || py > botY) continue;
                const float t = (py - topY) / canonH;
                const float lx = blX + (1.0f - t) * canonSkew;
                const float rx = lx + canonW;
                for (int sx = 0; sx < 4; ++sx) {
                    const float px = static_cast<float>(x) + (static_cast<float>(sx) + 0.5f) * 0.25f;
                    if (px >= lx && px <= rx) {
                        ++hits;
                    }
                }
            }
            if (hits > 0) {
                alpha[static_cast<size_t>(y) * texW + x] = static_cast<float>(hits) / 16.0f;
            }
        }
    }

    std::vector<float> kernel(static_cast<size_t>(2 * radius + 1), 0.0f);
    float kSum = 0.0f;
    const float invTwoSigma2 = 1.0f / (2.0f * sigma * sigma);
    for (int k = -radius; k <= radius; ++k) {
        float w = std::exp(-static_cast<float>(k * k) * invTwoSigma2);
        kernel[static_cast<size_t>(k + radius)] = w;
        kSum += w;
    }
    for (float& w : kernel) {
        w /= kSum;
    }

    std::vector<float> tmp(pixelCount, 0.0f);
    const int iw = static_cast<int>(texW);
    const int ih = static_cast<int>(texH);

    for (int y = 0; y < ih; ++y) {
        const size_t row = static_cast<size_t>(y) * texW;
        for (int x = 0; x < iw; ++x) {
            float acc = 0.0f;
            for (int k = -radius; k <= radius; ++k) {
                int sx = std::clamp(x + k, 0, iw - 1);
                acc += kernel[static_cast<size_t>(k + radius)] * alpha[row + static_cast<size_t>(sx)];
            }
            tmp[row + static_cast<size_t>(x)] = acc;
        }
    }

    outPbgra.assign(pixelCount * 4, 0);
    for (int y = 0; y < ih; ++y) {
        const size_t row = static_cast<size_t>(y) * texW;
        for (int x = 0; x < iw; ++x) {
            float acc = 0.0f;
            for (int k = -radius; k <= radius; ++k) {
                int sy = std::clamp(y + k, 0, ih - 1);
                acc += kernel[static_cast<size_t>(k + radius)] * tmp[static_cast<size_t>(sy) * texW + static_cast<size_t>(x)];
            }
            const std::uint8_t a = static_cast<std::uint8_t>(std::clamp(std::lround(acc * 255.0f), 0L, 255L));
            // Premultiplied pure black shadow: RGB = 0, A = a
            outPbgra[(row + static_cast<size_t>(x)) * 4 + 3] = a;
        }
    }
}

}  // namespace d2d_detail

struct OverlayRenderState {
    std::vector<DesktopSnapshot> desktops;
    DeckLayout deck{};
    int selectedSlotIndex = 0;
    int hoveredSlotIndex = -1;
    int hoveredControlId = -1;
    float focusedPos = 0.0f;
    float openProgress = 1.0f;
    float uiScale = 1.0f;
    UINT dpi = 96;
    bool skipNewWindowCaptures = false;
    OverlayPreferences prefs{};
    RuntimeMetrics metrics{};
    EditorState editor{};
};

class D2dRenderer {
public:
    ~D2dRenderer() { Shutdown(); }

    bool EnsureFactories(std::wstring& outDetail) {
        if (!d2dFactory_) {
            HRESULT hr = D2D1CreateFactory(
                D2D1_FACTORY_TYPE_SINGLE_THREADED,
                kIidID2D1FactoryAl,
                nullptr,
                reinterpret_cast<void**>(d2dFactory_.put()));
            if (FAILED(hr) || !d2dFactory_) {
                wchar_t buf[96]{};
                std::swprintf(buf, 96, L"D2D1CreateFactory failed hr=0x%08lX", static_cast<unsigned long>(hr));
                outDetail = buf;
                return false;
            }
        }
        if (!dwriteFactory_) {
            HRESULT hr = DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED,
                kIidIDWriteFactoryAl,
                reinterpret_cast<IUnknown**>(dwriteFactory_.put()));
            if (FAILED(hr) || !dwriteFactory_) {
                wchar_t buf[96]{};
                std::swprintf(buf, 96, L"DWriteCreateFactory failed hr=0x%08lX", static_cast<unsigned long>(hr));
                outDetail = buf;
                return false;
            }
        }
        if (!wicFactory_) {
            CoCreateInstance(
                kClsidWicImagingFactoryAl,
                nullptr,
                CLSCTX_INPROC_SERVER,
                kIidWicImagingFactoryAl,
                reinterpret_cast<void**>(wicFactory_.put()));
        }
        outDetail = L"Direct2D1 + DirectWrite factories ready";
        return true;
    }

    void DiscardDeviceResources() {
        wallpaperCache_.clear();
        failedWallpaperDecodeUntil_.clear();
        cacheUseSeq_ = 0;
        iconCache_.clear();
        failedIconUntil_.clear();
        windowPreviewCache_.clear();
        failedWindowPreviewUntil_.clear();
        shadowBmp_.reset();
        fmtWinRow_.reset();
        fmtLabel_.reset();
        fmtSmall_.reset();
        fmtSmallWrap_.reset();
        fmtTitle_.reset();
        brush_.reset();
        rt_.reset();
        cachedScale_ = 0.0f;
        fallbackCached_ = false;
    }

    std::uint32_t QueryWallpaperDominantAccent(const std::wstring& path) {
        if (auto e = GetOrLoadWallpaper(path)) {
            return e->dominantAccentRgb;
        }
        return 0x38BDF8u;
    }

    void PrewarmStartup(
        HWND hwnd,
        UINT widthPx,
        UINT heightPx,
        float uiScale,
        const std::vector<std::wstring>& wallpaperPaths) {
        if (!hwnd || widthPx == 0 || heightPx == 0) return;
        std::wstring err;
        if (!EnsureFactories(err)) return;
        if (EnsureDeviceResources(hwnd, widthPx, heightPx, uiScale)) {
            hwndCacheReady_ = true;
            for (const auto& wp : wallpaperPaths) {
                if (!wp.empty()) {
                    GetOrLoadWallpaper(wp);
                }
            }
        }
    }

    void PruneStaleWindowPreviews(const std::vector<DesktopSnapshot>& desktops) {
        const auto now = std::chrono::steady_clock::now();
        if (!failedWindowPreviewUntil_.empty()) {
            for (auto it = failedWindowPreviewUntil_.begin(); it != failedWindowPreviewUntil_.end();) {
                if (now >= it->second) {
                    it = failedWindowPreviewUntil_.erase(it);
                } else {
                    ++it;
                }
            }
            if (failedWindowPreviewUntil_.size() > 64) {
                failedWindowPreviewUntil_.clear();
            }
        }
        std::unordered_map<std::uintptr_t, CachedWindowPreview> kept;
        for (const auto& d : desktops) {
            for (const auto& w : d.windows) {
                if (w.hwndValue == 0 || w.isMinimized || w.isElevated) continue;
                HWND hwnd = reinterpret_cast<HWND>(w.hwndValue);
                if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) continue;
                auto it = windowPreviewCache_.find(w.hwndValue);
                if (it != windowPreviewCache_.end() &&
                    (now - it->second.capturedAt) < std::chrono::seconds(5)) {
                    kept[w.hwndValue] = std::move(it->second);
                }
            }
        }
        windowPreviewCache_ = std::move(kept);
        pendingWindowPreview_ = false;
    }

    bool HasPendingWindowPreviews() const {
        return pendingWindowPreview_;
    }

    void PrewarmDesktopPreview(const DesktopSnapshot& desk) {
        if (!hwndCacheReady_ || desk.windows.empty()) return;
        size_t activeIdx = 0;
        for (size_t i = 0; i < desk.windows.size(); ++i) {
            if (!desk.windows[i].isMinimized) {
                activeIdx = i;
                break;
            }
        }
        skipNewWindowCaptures_ = false;
        captureBudgetRemaining_ = 2;
        GetOrCaptureWindowPreview(desk.windows[activeIdx]);
        GetOrLoadWindowIcon(desk.windows[activeIdx]);
    }

    void PruneStaleWindowIcons(const std::vector<DesktopSnapshot>& desktops) {
        if (iconCache_.size() > 48) {
            std::unordered_map<std::uintptr_t, ComPtr<ID2D1Bitmap>> kept;
            for (const auto& d : desktops) {
                for (const auto& w : d.windows) {
                    auto it = iconCache_.find(w.hwndValue);
                    if (it != iconCache_.end()) {
                        kept[w.hwndValue] = std::move(it->second);
                    }
                }
            }
            iconCache_ = std::move(kept);
        }
        if (!failedIconUntil_.empty()) {
            const auto now = std::chrono::steady_clock::now();
            for (auto it = failedIconUntil_.begin(); it != failedIconUntil_.end();) {
                if (now >= it->second) {
                    it = failedIconUntil_.erase(it);
                } else {
                    ++it;
                }
            }
            if (failedIconUntil_.size() > 64) {
                failedIconUntil_.clear();
            }
        }
        if (windowPreviewCache_.size() > 16) {
            std::unordered_map<std::uintptr_t, CachedWindowPreview> keptPrev;
            for (const auto& d : desktops) {
                for (const auto& w : d.windows) {
                    auto it = windowPreviewCache_.find(w.hwndValue);
                    if (it != windowPreviewCache_.end()) {
                        keptPrev[w.hwndValue] = std::move(it->second);
                    }
                }
            }
            windowPreviewCache_ = std::move(keptPrev);
        }
    }

    void Shutdown() {
        DiscardDeviceResources();
        wicFactory_.reset();
        dwriteFactory_.reset();
        d2dFactory_.reset();
    }

    bool Render(HWND hwnd, UINT widthPx, UINT heightPx, const OverlayRenderState& state) {
        if (!hwnd || widthPx == 0 || heightPx == 0) {
            return false;
        }
        std::wstring err;
        if (!EnsureFactories(err)) {
            return false;
        }

        const float w = static_cast<float>(widthPx);
        const float h = static_cast<float>(heightPx);
        const float s = std::clamp(state.uiScale, 0.75f, 3.0f);
        const float bgScale = 1.0f + 0.03f * (1.0f - std::clamp(state.openProgress, 0.0f, 1.0f));

        for (int attempt = 0; attempt < 2; ++attempt) {
            if (!EnsureDeviceResources(hwnd, widthPx, heightPx, state.uiScale)) {
                return false;
            }
            hwndCacheReady_ = true;

            D2D1_SIZE_U curSize = rt_->GetPixelSize();
            if (curSize.width != widthPx || curSize.height != heightPx) {
                D2D1_SIZE_U sz{widthPx, heightPx};
                rt_->Resize(&sz);
            }

            skipNewWindowCaptures_ = state.skipNewWindowCaptures;
            captureBudgetRemaining_ = 1;
            pendingWindowPreview_ = false;
            PruneWallpaperCacheIfNeeded();

            std::optional<CachedWallpaperEntry> bgEntryAStorage;
            std::optional<CachedWallpaperEntry> bgEntryBStorage;
            const CachedWallpaperEntry* bgEntryA = nullptr;
            const CachedWallpaperEntry* bgEntryB = nullptr;
            float bgBlend = 0.0f;
            float themeLight = (fallbackLuma_ >= 0.48f) ? 1.0f : 0.0f;
            if (!state.desktops.empty()) {
                const float maxDesk = static_cast<float>(state.desktops.size() - 1);
                const float clampedFP = std::clamp(state.focusedPos, 0.0f, maxDesk);
                const size_t idxA = static_cast<size_t>(std::floor(clampedFP));
                const size_t idxB = std::min(state.desktops.size() - 1, idxA + 1);
                bgBlend = std::clamp(clampedFP - static_cast<float>(idxA), 0.0f, 1.0f);
                const auto& dA = state.desktops[idxA];
                const auto& dB = state.desktops[idxB];
                const std::wstring& pathA = dA.cardPreviewPath.empty() ? dA.wallpaperPath : dA.cardPreviewPath;
                const std::wstring& pathB = dB.cardPreviewPath.empty() ? dB.wallpaperPath : dB.cardPreviewPath;
                bgEntryAStorage = GetOrLoadWallpaper(pathA);
                bgEntryBStorage = (idxB != idxA) ? GetOrLoadWallpaper(pathB) : bgEntryAStorage;
                bgEntryA = bgEntryAStorage ? &*bgEntryAStorage : nullptr;
                bgEntryB = bgEntryBStorage ? &*bgEntryBStorage : nullptr;
                const float lumaA = (bgEntryA && bgEntryA->blurred) ? bgEntryA->avgLuminance : fallbackLuma_;
                const float lumaB = (bgEntryB && bgEntryB->blurred) ? bgEntryB->avgLuminance : lumaA;
                const float lightA = (lumaA >= 0.48f) ? 1.0f : 0.0f;
                const float lightB = (lumaB >= 0.48f) ? 1.0f : 0.0f;
                themeLight = lightA + (lightB - lightA) * bgBlend;
            }
            if (state.prefs.themeMode == ThemeMode::Dark) {
                themeLight = 0.0f;
            } else if (state.prefs.themeMode == ThemeMode::Light) {
                themeLight = 1.0f;
            }

            rt_->BeginDraw();
            rt_->SetTransform(d2d_detail::MakeIdentityMatrix());
            rt_->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            rt_->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

            // 1. Silky Gaussian-Blurred Real Wallpaper + Smooth Crossfade Across Desktops
            DrawWallpaperBackdrop(w, h, bgScale, fallbackBgColor_, bgEntryA, bgEntryB, bgBlend, themeLight, 1.0f);

            // 2. Translucent Frosted Glass Parallelograms (Painter's Z-order: Back-to-Front)
            for (const auto& card : state.deck.cards) {
                if (card.opacity <= 0.01f) continue;
                const DesktopSnapshot* deskPtr = nullptr;
                if (!card.isNewDesktop &&
                    card.slotIndex >= 0 &&
                    static_cast<size_t>(card.slotIndex) < state.desktops.size()) {
                    deskPtr = &state.desktops[static_cast<size_t>(card.slotIndex)];
                }
                const bool isHovered = !state.editor.open && (card.slotIndex == state.hoveredSlotIndex);
                const bool isFocused = (card.slotIndex == state.selectedSlotIndex) || (card.distance < 0.35f);
                DrawParallelogramDeckCard(s, card.opacity, themeLight, state.prefs, card, deskPtr, isFocused, isHovered);
            }

            // 3. Smooth Typographic Desktop Labels Beneath Each Accordion Frame
            for (const auto& card : state.deck.cards) {
                if (card.labelAlpha <= 0.01f) continue;
                std::wstring label = L"New desktop";
                const DesktopSnapshot* deskPtr = nullptr;
                if (!card.isNewDesktop) {
                    if (card.slotIndex >= 0 && static_cast<size_t>(card.slotIndex) < state.desktops.size()) {
                        deskPtr = &state.desktops[static_cast<size_t>(card.slotIndex)];
                        label = deskPtr->displayName;
                    } else {
                        label = L"Desktop " + std::to_wstring(card.slotIndex + 1);
                    }
                }
                const bool isHovered = !state.editor.open && (card.slotIndex == state.hoveredSlotIndex);
                DrawCardLabelBelow(s, card.labelAlpha, themeLight, card, label, deskPtr, isHovered);
            }

            // 4. Bottom Action Strip (Deck Mode) or Inline Glass Setup Editor Modal
            const float deckBarVis = state.deck.cards.empty() ? 1.0f : state.deck.cards.back().labelAlpha;
            if (!state.editor.open && deckBarVis > 0.05f) {
                DrawDeckActionBar(w, h, s, deckBarVis, themeLight, state);
            } else if (state.editor.open) {
                DrawSetupEditorModal(w, h, s, themeLight, bgEntryA, bgEntryB, bgBlend, state);
            }

            HRESULT hr = rt_->EndDraw();
            if (hr == D2DERR_RECREATE_TARGET) {
                hwndCacheReady_ = false;
                DiscardDeviceResources();
                continue;
            }
            return SUCCEEDED(hr);
        }
        return false;
    }

private:
    struct CachedWindowPreview {
        ComPtr<ID2D1Bitmap> bmp;
        ComPtr<ID2D1BitmapBrush> brush;
        std::chrono::steady_clock::time_point capturedAt{};
    };

    struct CachedWallpaperEntry {
        ComPtr<ID2D1Bitmap> sharp;
        ComPtr<ID2D1BitmapBrush> sharpBrush;
        ComPtr<ID2D1Bitmap> blurred;
        ComPtr<ID2D1BitmapBrush> blurredBrush;
        float avgLuminance = 0.85f;
        std::uint32_t dominantAccentRgb = 0x38BDF8u;
        std::uint64_t lastUsedSeq = 0;
    };

    bool CreateTextFormatTrimmed(float ptSize, DWRITE_FONT_WEIGHT weight, ComPtr<IDWriteTextFormat>& out) {
        out.reset();
        HRESULT hr = dwriteFactory_->CreateTextFormat(
            L"Segoe UI",
            nullptr,
            weight,
            DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL,
            ptSize,
            L"",
            out.put());
        if (FAILED(hr) || !out) return false;
        out->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        out->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        ComPtr<IDWriteInlineObject> ellipsis;
        if (SUCCEEDED(dwriteFactory_->CreateEllipsisTrimmingSign(out.get(), ellipsis.put())) && ellipsis) {
            out->SetTrimming(&trim, ellipsis.get());
        }
        return true;
    }

    bool EnsureDeviceResources(HWND hwnd, UINT widthPx, UINT heightPx, float uiScale) {
        if (!rt_) {
            D2D1_RENDER_TARGET_PROPERTIES rtProps{};
            rtProps.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
            rtProps.pixelFormat.format = DXGI_FORMAT_UNKNOWN;
            rtProps.pixelFormat.alphaMode = D2D1_ALPHA_MODE_IGNORE;
            rtProps.dpiX = 96.0f;
            rtProps.dpiY = 96.0f;
            rtProps.usage = D2D1_RENDER_TARGET_USAGE_NONE;
            rtProps.minLevel = D2D1_FEATURE_LEVEL_DEFAULT;

            D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps{};
            hwndProps.hwnd = hwnd;
            hwndProps.pixelSize = D2D1_SIZE_U{widthPx, heightPx};
            hwndProps.presentOptions = D2D1_PRESENT_OPTIONS_NONE;

            HRESULT hr = d2dFactory_->CreateHwndRenderTarget(&rtProps, &hwndProps, rt_.put());
            if (FAILED(hr) || !rt_) {
                return false;
            }
            rt_->SetDpi(96.0f, 96.0f);
        }

        if (!brush_) {
            D2D1_COLOR_F c = d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 1.0f);
            if (FAILED(rt_->CreateSolidColorBrush(&c, nullptr, brush_.put())) || !brush_) {
                return false;
            }
        }
        if (!fallbackCached_) {
            fallbackBgColor_ = d2d_detail::ReadDesktopFallbackBgColor(fallbackLuma_);
            fallbackCached_ = true;
        }
        if (!shadowBmp_) {
            std::vector<std::uint8_t> shadowBuf;
            d2d_detail::BuildCanonicalBlurredShadowPbgra(
                kShadowTexW, kShadowTexH, kShadowMargin,
                kShadowCanonW, kShadowCanonH, kShadowCanonSkew,
                22, 9.0f, shadowBuf);
            D2D1_BITMAP_PROPERTIES sp{};
            sp.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
            sp.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
            sp.dpiX = 96.0f;
            sp.dpiY = 96.0f;
            rt_->CreateBitmap(
                D2D1_SIZE_U{kShadowTexW, kShadowTexH},
                shadowBuf.data(),
                kShadowTexW * 4,
                &sp,
                shadowBmp_.put());
        }

        float s = std::clamp(uiScale, 0.75f, 3.0f);
        if (std::abs(s - cachedScale_) > 0.01f || !fmtWinRow_ || !fmtSmall_ || !fmtSmallWrap_ || !fmtTitle_) {
            if (!CreateTextFormatTrimmed(12.0f * s, DWRITE_FONT_WEIGHT_SEMI_BOLD, fmtWinRow_) ||
                !CreateTextFormatTrimmed(12.5f * s, DWRITE_FONT_WEIGHT_MEDIUM, fmtLabel_) ||
                !CreateTextFormatTrimmed(11.0f * s, DWRITE_FONT_WEIGHT_MEDIUM, fmtSmall_) ||
                !CreateTextFormatTrimmed(11.0f * s, DWRITE_FONT_WEIGHT_NORMAL, fmtSmallWrap_) ||
                !CreateTextFormatTrimmed(15.0f * s, DWRITE_FONT_WEIGHT_SEMI_BOLD, fmtTitle_)) {
                return false;
            }
            fmtSmallWrap_->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
            cachedScale_ = s;
        }
        return true;
    }

    ComPtr<ID2D1PathGeometry> BuildParallelogramGeometry(const ParallelogramQuad& q) {
        ComPtr<ID2D1PathGeometry> geo;
        if (FAILED(d2dFactory_->CreatePathGeometry(geo.put())) || !geo) {
            return {};
        }
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(geo->Open(sink.put())) || !sink) {
            return {};
        }
        sink->BeginFigure(d2d_detail::MakePoint(q.topLeftX, q.topY), D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine(d2d_detail::MakePoint(q.topRightX, q.topY));
        sink->AddLine(d2d_detail::MakePoint(q.bottomRightX, q.bottomY));
        sink->AddLine(d2d_detail::MakePoint(q.bottomLeftX, q.bottomY));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        if (FAILED(sink->Close())) {
            return {};
        }
        return geo;
    }

    void PruneWallpaperCacheIfNeeded() {
        constexpr size_t kMaxCachedWallpapers = 24;
        while (wallpaperCache_.size() > kMaxCachedWallpapers) {
            auto oldest = wallpaperCache_.begin();
            for (auto it = std::next(oldest); it != wallpaperCache_.end(); ++it) {
                if (it->second.lastUsedSeq < oldest->second.lastUsedSeq) {
                    oldest = it;
                }
            }
            wallpaperCache_.erase(oldest);
        }
        const auto now = std::chrono::steady_clock::now();
        for (auto it = failedWallpaperDecodeUntil_.begin(); it != failedWallpaperDecodeUntil_.end();) {
            if (it->second <= now) {
                it = failedWallpaperDecodeUntil_.erase(it);
            } else {
                ++it;
            }
        }
    }

    std::optional<CachedWallpaperEntry> GetOrLoadWallpaper(const std::wstring& path) {
        if (path.empty() || !wicFactory_ || !rt_) {
            return std::nullopt;
        }
        auto it = wallpaperCache_.find(path);
        if (it != wallpaperCache_.end()) {
            it->second.lastUsedSeq = ++cacheUseSeq_;
            return it->second;
        }
        const auto now = std::chrono::steady_clock::now();
        auto failIt = failedWallpaperDecodeUntil_.find(path);
        if (failIt != failedWallpaperDecodeUntil_.end()) {
            if (now < failIt->second) {
                return std::nullopt;
            }
            failedWallpaperDecodeUntil_.erase(failIt);
        }

        CachedWallpaperEntry entry;
        ComPtr<IWICBitmapDecoder> decoder;
        if (SUCCEEDED(wicFactory_->CreateDecoderFromFilename(
                path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, decoder.put())) &&
            decoder) {
            ComPtr<IWICBitmapFrameDecode> frame;
            if (SUCCEEDED(decoder->GetFrame(0, frame.put())) && frame) {
                ComPtr<IWICFormatConverter> converter;
                if (SUCCEEDED(wicFactory_->CreateFormatConverter(converter.put())) && converter &&
                    SUCCEEDED(converter->Initialize(
                        frame.get(), kWicPixelFormat32bppPbgraAl,
                        WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom))) {
                    UINT srcW = 0, srcH = 0;
                    if (SUCCEEDED(converter->GetSize(&srcW, &srcH)) && srcW > 0 && srcH > 0) {
                        D2D1_BITMAP_PROPERTIES bmpProps{};
                        bmpProps.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
                        bmpProps.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
                        bmpProps.dpiX = 96.0f;
                        bmpProps.dpiY = 96.0f;

                        // 1) Single-pass WIC decode into sharp miniature buffer bounded to 720x720
                        UINT sharpW = srcW;
                        UINT sharpH = srcH;
                        if (sharpW < 240u && sharpH < 240u) {
                            const std::uint64_t maxDim = std::max<UINT>(srcW, srcH);
                            sharpW = static_cast<UINT>(std::clamp<std::uint64_t>(
                                (static_cast<std::uint64_t>(srcW) * 240u) / maxDim, 1u, 720u));
                            sharpH = static_cast<UINT>(std::clamp<std::uint64_t>(
                                (static_cast<std::uint64_t>(srcH) * 240u) / maxDim, 1u, 720u));
                        }
                        if (sharpW > 720u) {
                            sharpH = static_cast<UINT>(std::max<std::uint64_t>(
                                1u, (static_cast<std::uint64_t>(sharpH) * 720u) / sharpW));
                            sharpW = 720u;
                        }
                        if (sharpH > 720u) {
                            sharpW = static_cast<UINT>(std::max<std::uint64_t>(
                                1u, (static_cast<std::uint64_t>(sharpW) * 720u) / sharpH));
                            sharpH = 720u;
                        }
                        const UINT sharpStride = sharpW * 4;
                        std::vector<std::uint8_t> sharpBuf;
                        ComPtr<IWICBitmapScaler> sharpScaler;
                        if (SUCCEEDED(wicFactory_->CreateBitmapScaler(sharpScaler.put())) && sharpScaler &&
                            SUCCEEDED(sharpScaler->Initialize(
                                converter.get(), sharpW, sharpH, WICBitmapInterpolationModeFant))) {
                            sharpBuf.resize(static_cast<size_t>(sharpStride) * sharpH);
                            if (SUCCEEDED(sharpScaler->CopyPixels(
                                    nullptr, sharpStride, static_cast<UINT>(sharpBuf.size()), sharpBuf.data()))) {
                                if (SUCCEEDED(rt_->CreateBitmap(
                                        D2D1_SIZE_U{sharpW, sharpH},
                                        sharpBuf.data(),
                                        sharpStride,
                                        &bmpProps,
                                        entry.sharp.put())) &&
                                    entry.sharp) {
                                    D2D1_BITMAP_BRUSH_PROPERTIES sbp{};
                                    sbp.extendModeX = D2D1_EXTEND_MODE_CLAMP;
                                    sbp.extendModeY = D2D1_EXTEND_MODE_CLAMP;
                                    sbp.interpolationMode = D2D1_BITMAP_INTERPOLATION_MODE_LINEAR;
                                    rt_->CreateBitmapBrush(
                                        entry.sharp.get(), &sbp, nullptr, entry.sharpBrush.put());
                                }
                            } else {
                                sharpBuf.clear();
                            }
                        }

                        // 2) Downscale in-memory sharpBuf for Gaussian blur + luminance + accent (bounded to 288x288)
                        if (!sharpBuf.empty()) {
                            UINT blurW = sharpW;
                            UINT blurH = sharpH;
                            if (blurW > 288u) {
                                blurH = static_cast<UINT>(std::max<std::uint64_t>(
                                    1u, (static_cast<std::uint64_t>(blurH) * 288u) / blurW));
                                blurW = 288u;
                            }
                            if (blurH > 288u) {
                                blurW = static_cast<UINT>(std::max<std::uint64_t>(
                                    1u, (static_cast<std::uint64_t>(blurW) * 288u) / blurH));
                                blurH = 288u;
                            }
                            const UINT stride = blurW * 4;
                            std::vector<std::uint8_t> rawBuf;
                            if (blurW == sharpW && blurH == sharpH) {
                                rawBuf = sharpBuf;
                            } else {
                                ComPtr<IWICBitmap> memBmp;
                                if (SUCCEEDED(wicFactory_->CreateBitmapFromMemory(
                                        sharpW, sharpH, kWicPixelFormat32bppPbgraAl,
                                        sharpStride, static_cast<UINT>(sharpBuf.size()),
                                        sharpBuf.data(), memBmp.put())) &&
                                    memBmp) {
                                    ComPtr<IWICBitmapScaler> scaler;
                                    if (SUCCEEDED(wicFactory_->CreateBitmapScaler(scaler.put())) && scaler &&
                                        SUCCEEDED(scaler->Initialize(
                                            memBmp.get(), blurW, blurH, WICBitmapInterpolationModeFant))) {
                                        rawBuf.resize(static_cast<size_t>(stride) * blurH);
                                        if (FAILED(scaler->CopyPixels(
                                                nullptr, stride, static_cast<UINT>(rawBuf.size()), rawBuf.data()))) {
                                            rawBuf.clear();
                                        }
                                    }
                                }
                            }

                            if (!rawBuf.empty()) {
                                std::vector<std::uint8_t> blurredBuf;
                                entry.dominantAccentRgb = ComputeDominantAccentRgb(
                                    rawBuf.data(), static_cast<size_t>(blurW) * blurH);
                                d2d_detail::GaussianBlurPbgraAndLuminance(
                                    rawBuf, blurW, blurH, 7, 3.0f, blurredBuf, entry.avgLuminance);

                                if (SUCCEEDED(rt_->CreateBitmap(
                                        D2D1_SIZE_U{blurW, blurH},
                                        blurredBuf.data(),
                                        stride,
                                        &bmpProps,
                                        entry.blurred.put())) &&
                                    entry.blurred) {
                                    D2D1_BITMAP_BRUSH_PROPERTIES bbp{};
                                    bbp.extendModeX = D2D1_EXTEND_MODE_CLAMP;
                                    bbp.extendModeY = D2D1_EXTEND_MODE_CLAMP;
                                    bbp.interpolationMode = D2D1_BITMAP_INTERPOLATION_MODE_LINEAR;
                                    rt_->CreateBitmapBrush(
                                        entry.blurred.get(), &bbp, nullptr, entry.blurredBrush.put());
                                }
                            }
                        }
                    }
                }
            }
        }
        if (!entry.sharp && !entry.blurred) {
            failedWallpaperDecodeUntil_[path] = now + std::chrono::seconds(5);
            return std::nullopt;
        }
        failedWallpaperDecodeUntil_.erase(path);
        entry.lastUsedSeq = ++cacheUseSeq_;
        auto [insIt, ok] = wallpaperCache_.emplace(path, std::move(entry));
        (void)ok;
        return insIt->second;
    }

    const CachedWindowPreview* GetOrCaptureWindowPreview(const AppWindowInfo& win) {
        if (!rt_ || win.hwndValue == 0 || win.isMinimized || win.isElevated) {
            return nullptr;
        }
        auto it = windowPreviewCache_.find(win.hwndValue);
        if (it != windowPreviewCache_.end()) {
            return it->second.bmp ? &it->second : nullptr;
        }
        const auto now = std::chrono::steady_clock::now();
        auto failIt = failedWindowPreviewUntil_.find(win.hwndValue);
        if (failIt != failedWindowPreviewUntil_.end()) {
            if (now < failIt->second) {
                return nullptr;
            }
            failedWindowPreviewUntil_.erase(failIt);
        }
        if (skipNewWindowCaptures_) {
            return nullptr;
        }
        if (captureBudgetRemaining_ <= 0) {
            pendingWindowPreview_ = true;
            return nullptr;
        }
        --captureBudgetRemaining_;

        CachedWindowPreview entry;
        HWND hwnd = reinterpret_cast<HWND>(win.hwndValue);
        if (IsWindow(hwnd) && IsWindowVisible(hwnd) && !IsIconic(hwnd)) {
            DWORD_PTR res = 0;
            if (SendMessageTimeoutW(hwnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 25, &res)) {
                RECT wr{};
                if (GetWindowRect(hwnd, &wr) && wr.right > wr.left && wr.bottom > wr.top) {
                    constexpr int kMaxCaptureW = 3840;
                    constexpr int kMaxCaptureH = 2160;
                    const int winW = std::min<int>(kMaxCaptureW, wr.right - wr.left);
                    const int winH = std::min<int>(kMaxCaptureH, wr.bottom - wr.top);
                    if (winW >= 32 && winH >= 32) {
                        RECT frameRc = wr;
                        DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &frameRc, sizeof(frameRc));
                        int cropL = 0;
                        int cropT = 0;
                        int cropR = winW;
                        int cropB = winH;
                        if (frameRc.right > frameRc.left && frameRc.bottom > frameRc.top) {
                            cropL = std::clamp<int>(frameRc.left - wr.left, 0, winW - 16);
                            cropT = std::clamp<int>(frameRc.top - wr.top, 0, winH - 16);
                            cropR = std::clamp<int>(frameRc.right - wr.left, cropL + 16, winW);
                            cropB = std::clamp<int>(frameRc.bottom - wr.top, cropT + 16, winH);
                        }

                        HDC screenDc = GetDC(nullptr);
                        HDC memDc = screenDc ? CreateCompatibleDC(screenDc) : nullptr;
                        if (screenDc && memDc) {
                            BITMAPINFO bmi{};
                            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                            bmi.bmiHeader.biWidth = winW;
                            bmi.bmiHeader.biHeight = -winH;
                            bmi.bmiHeader.biPlanes = 1;
                            bmi.bmiHeader.biBitCount = 32;
                            bmi.bmiHeader.biCompression = BI_RGB;
                            void* bits = nullptr;
                            HBITMAP hDib = CreateDIBSection(screenDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
                            if (hDib && bits) {
                                HGDIOBJ oldObj = SelectObject(memDc, hDib);
                                std::memset(bits, 0, static_cast<size_t>(winW) * winH * 4);
                                BOOL okPrint = PrintWindow(hwnd, memDc, PW_RENDERFULLCONTENT);
                                if (!okPrint) {
                                    okPrint = PrintWindow(hwnd, memDc, 0);
                                }
                                GdiFlush();
                                SelectObject(memDc, oldObj);

                                if (okPrint) {
                                    const auto* src = static_cast<const std::uint8_t*>(bits);
                                    const int cropW = cropR - cropL;
                                    const int cropH = cropB - cropT;
                                    bool hasContent = false;
                                    for (int gy = 1; gy <= 7 && !hasContent; ++gy) {
                                        const int sy = cropT + (cropH * gy) / 8;
                                        for (int gx = 1; gx <= 7; ++gx) {
                                            const int sx = cropL + (cropW * gx) / 8;
                                            const size_t idx = (static_cast<size_t>(sy) * winW + sx) * 4;
                                            if (src[idx + 0] != 0 || src[idx + 1] != 0 ||
                                                src[idx + 2] != 0 || src[idx + 3] != 0) {
                                                hasContent = true;
                                                break;
                                            }
                                        }
                                    }
                                    if (hasContent && cropW >= 16 && cropH >= 16) {
                                        UINT dstW = static_cast<UINT>(cropW);
                                        UINT dstH = static_cast<UINT>(cropH);
                                        if (dstW > 420u) {
                                            dstH = static_cast<UINT>(std::max<std::uint64_t>(
                                                1u, (static_cast<std::uint64_t>(dstH) * 420u) / dstW));
                                            dstW = 420u;
                                        }
                                        if (dstH > 420u) {
                                            dstW = static_cast<UINT>(std::max<std::uint64_t>(
                                                1u, (static_cast<std::uint64_t>(dstW) * 420u) / dstH));
                                            dstH = 420u;
                                        }
                                        std::vector<std::uint8_t> scaled(static_cast<size_t>(dstW) * dstH * 4);
                                        for (UINT dy = 0; dy < dstH; ++dy) {
                                            const int sy0 = cropT + static_cast<int>(
                                                (static_cast<std::uint64_t>(dy) * cropH) / dstH);
                                            const int sy1 = std::min(
                                                cropB,
                                                std::max(sy0 + 1,
                                                         cropT + static_cast<int>(
                                                             (static_cast<std::uint64_t>(dy + 1) * cropH) / dstH)));
                                            const size_t dstRow = static_cast<size_t>(dy) * dstW;
                                            for (UINT dx = 0; dx < dstW; ++dx) {
                                                const int sx0 = cropL + static_cast<int>(
                                                    (static_cast<std::uint64_t>(dx) * cropW) / dstW);
                                                const int sx1 = std::min(
                                                    cropR,
                                                    std::max(sx0 + 1,
                                                             cropL + static_cast<int>(
                                                                 (static_cast<std::uint64_t>(dx + 1) * cropW) / dstW)));
                                                std::uint32_t sumB = 0;
                                                std::uint32_t sumG = 0;
                                                std::uint32_t sumR = 0;
                                                std::uint32_t cnt = 0;
                                                for (int sy = sy0; sy < sy1; ++sy) {
                                                    const size_t srcRow = static_cast<size_t>(sy) * winW;
                                                    for (int sx = sx0; sx < sx1; ++sx) {
                                                        const size_t si = (srcRow + static_cast<size_t>(sx)) * 4;
                                                        sumB += src[si + 0];
                                                        sumG += src[si + 1];
                                                        sumR += src[si + 2];
                                                        ++cnt;
                                                    }
                                                }
                                                const size_t di = (dstRow + static_cast<size_t>(dx)) * 4;
                                                scaled[di + 0] = static_cast<std::uint8_t>(sumB / cnt);
                                                scaled[di + 1] = static_cast<std::uint8_t>(sumG / cnt);
                                                scaled[di + 2] = static_cast<std::uint8_t>(sumR / cnt);
                                                scaled[di + 3] = 255;
                                            }
                                        }
                                        D2D1_BITMAP_PROPERTIES bp{};
                                        bp.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
                                        bp.pixelFormat.alphaMode = D2D1_ALPHA_MODE_IGNORE;
                                        bp.dpiX = 96.0f;
                                        bp.dpiY = 96.0f;
                                        if (SUCCEEDED(rt_->CreateBitmap(
                                                D2D1_SIZE_U{dstW, dstH}, scaled.data(), dstW * 4, &bp, entry.bmp.put())) &&
                                            entry.bmp) {
                                            D2D1_BITMAP_BRUSH_PROPERTIES bbp{};
                                            bbp.extendModeX = D2D1_EXTEND_MODE_CLAMP;
                                            bbp.extendModeY = D2D1_EXTEND_MODE_CLAMP;
                                            bbp.interpolationMode = D2D1_BITMAP_INTERPOLATION_MODE_LINEAR;
                                            rt_->CreateBitmapBrush(entry.bmp.get(), &bbp, nullptr, entry.brush.put());
                                        }
                                    }
                                }
                                DeleteObject(hDib);
                            }
                        }
                        if (memDc) DeleteDC(memDc);
                        if (screenDc) ReleaseDC(nullptr, screenDc);
                    }
                }
            }
        }

        if (!entry.bmp) {
            failedWindowPreviewUntil_[win.hwndValue] = now + std::chrono::seconds(4);
            return nullptr;
        }
        entry.capturedAt = now;
        failedWindowPreviewUntil_.erase(win.hwndValue);
        auto [insIt, ok] = windowPreviewCache_.emplace(win.hwndValue, std::move(entry));
        (void)ok;
        return insIt->second.bmp ? &insIt->second : nullptr;
    }

    ID2D1Bitmap* GetOrLoadWindowIcon(const AppWindowInfo& win) {
        if (!wicFactory_ || !rt_ || win.hwndValue == 0) {
            return nullptr;
        }
        auto it = iconCache_.find(win.hwndValue);
        if (it != iconCache_.end()) {
            return it->second.get();
        }
        const auto now = std::chrono::steady_clock::now();
        auto failIt = failedIconUntil_.find(win.hwndValue);
        if (failIt != failedIconUntil_.end()) {
            if (now < failIt->second) {
                return nullptr;
            }
            failedIconUntil_.erase(failIt);
        }

        HWND hwnd = reinterpret_cast<HWND>(win.hwndValue);
        HICON hIcon = nullptr;
        bool ownsIcon = false;

        DWORD_PTR res = 0;
        if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0,
                                SMTO_ABORTIFHUNG | SMTO_BLOCK, 30, &res) && res) {
            hIcon = reinterpret_cast<HICON>(res);
        } else if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL, 0,
                                       SMTO_ABORTIFHUNG | SMTO_BLOCK, 30, &res) && res) {
            hIcon = reinterpret_cast<HICON>(res);
        } else if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0,
                                       SMTO_ABORTIFHUNG | SMTO_BLOCK, 30, &res) && res) {
            hIcon = reinterpret_cast<HICON>(res);
        }
        if (!hIcon) {
            hIcon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICONSM));
        }
        if (!hIcon) {
            hIcon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICON));
        }
        if (!hIcon && win.pid != 0) {
            HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, win.pid);
            if (proc) {
                wchar_t exePath[MAX_PATH]{};
                DWORD len = MAX_PATH;
                if (QueryFullProcessImageNameW(proc, 0, exePath, &len) && len > 0) {
                    SHFILEINFOW sfi{};
                    if (SHGetFileInfoW(exePath, 0, &sfi, sizeof(sfi),
                                       SHGFI_ICON | SHGFI_SMALLICON) && sfi.hIcon) {
                        hIcon = sfi.hIcon;
                        ownsIcon = true;
                    }
                }
                CloseHandle(proc);
            }
        }

        ComPtr<ID2D1Bitmap> d2dIcon;
        if (hIcon) {
            ComPtr<IWICBitmap> wicBmp;
            if (SUCCEEDED(wicFactory_->CreateBitmapFromHICON(hIcon, wicBmp.put())) && wicBmp) {
                ComPtr<IWICFormatConverter> converter;
                if (SUCCEEDED(wicFactory_->CreateFormatConverter(converter.put())) && converter &&
                    SUCCEEDED(converter->Initialize(
                        wicBmp.get(), kWicPixelFormat32bppPbgraAl,
                        WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom))) {
                    rt_->CreateBitmapFromWicBitmap(converter.get(), nullptr, d2dIcon.put());
                }
            }
        }
        if (ownsIcon && hIcon) {
            DestroyIcon(hIcon);
        }

        ID2D1Bitmap* raw = d2dIcon.get();
        if (d2dIcon) {
            failedIconUntil_.erase(win.hwndValue);
            iconCache_[win.hwndValue] = std::move(d2dIcon);
        } else {
            failedIconUntil_[win.hwndValue] = now + std::chrono::seconds(5);
        }
        return raw;
    }

    void DrawBitmapAspectFill(ID2D1Bitmap* bmp, const D2D1_RECT_F& dest, float opacity) {
        if (!bmp) return;
        D2D1_SIZE_F bmpSz = bmp->GetSize();
        float dstW = dest.right - dest.left;
        float dstH = dest.bottom - dest.top;
        if (bmpSz.width <= 0.0f || bmpSz.height <= 0.0f || dstW <= 0.0f || dstH <= 0.0f) {
            return;
        }
        float srcAspect = bmpSz.width / bmpSz.height;
        float dstAspect = dstW / dstH;
        D2D1_RECT_F srcRect = d2d_detail::MakeRect(0.0f, 0.0f, bmpSz.width, bmpSz.height);
        if (srcAspect > dstAspect) {
            float keepW = bmpSz.height * dstAspect;
            float xOff = 0.5f * (bmpSz.width - keepW);
            srcRect = d2d_detail::MakeRect(xOff, 0.0f, xOff + keepW, bmpSz.height);
        } else {
            float keepH = bmpSz.width / dstAspect;
            float yOff = 0.5f * (bmpSz.height - keepH);
            srcRect = d2d_detail::MakeRect(0.0f, yOff, bmpSz.width, yOff + keepH);
        }
        rt_->DrawBitmap(bmp, &dest, opacity, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &srcRect);
    }

    void DrawWallpaperBackdrop(
        float w,
        float h,
        float bgScale,
        const D2D1_COLOR_F& fallbackColor,
        const CachedWallpaperEntry* bgEntryA,
        const CachedWallpaperEntry* bgEntryB,
        float bgBlend,
        float themeLight,
        float alpha) {
        rt_->Clear(&fallbackColor);

        const float sw = w * bgScale;
        const float sh = h * bgScale;
        const float ox = 0.5f * (w - sw);
        const float oy = 0.5f * (h - sh);
        D2D1_RECT_F fullRc = d2d_detail::MakeRect(ox, oy, ox + sw, oy + sh);

        const bool hasA = (bgEntryA && bgEntryA->blurred);
        const bool hasB = (bgEntryB && bgEntryB->blurred && (!bgEntryA || bgEntryB->blurred.get() != bgEntryA->blurred.get()));
        if (hasA && hasB) {
            const float mix = std::clamp(bgBlend, 0.0f, 1.0f);
            if (mix <= 0.01f) {
                DrawBitmapAspectFill(bgEntryA->blurred.get(), fullRc, 0.96f * alpha);
            } else if (mix >= 0.99f) {
                DrawBitmapAspectFill(bgEntryB->blurred.get(), fullRc, 0.96f * alpha);
            } else {
                ComPtr<ID2D1Layer> fadeLayer;
                if (SUCCEEDED(rt_->CreateLayer(nullptr, fadeLayer.put())) && fadeLayer) {
                    D2D1_LAYER_PARAMETERS lp{};
                    lp.contentBounds = fullRc;
                    lp.maskAntialiasMode = D2D1_ANTIALIAS_MODE_ALIASED;
                    lp.maskTransform = d2d_detail::MakeIdentityMatrix();
                    lp.opacity = 0.96f * alpha;
                    rt_->PushLayer(&lp, fadeLayer.get());
                    DrawBitmapAspectFill(bgEntryA->blurred.get(), fullRc, 1.0f);
                    DrawBitmapAspectFill(bgEntryB->blurred.get(), fullRc, mix);
                    rt_->PopLayer();
                } else {
                    DrawBitmapAspectFill(bgEntryA->blurred.get(), fullRc, 0.96f * (1.0f - mix) * alpha);
                    DrawBitmapAspectFill(bgEntryB->blurred.get(), fullRc, 0.96f * mix * alpha);
                }
            }
        } else if (hasA) {
            DrawBitmapAspectFill(bgEntryA->blurred.get(), fullRc, 0.96f * alpha);
        } else if (bgEntryB && bgEntryB->blurred) {
            DrawBitmapAspectFill(bgEntryB->blurred.get(), fullRc, 0.96f * alpha);
        }

        // Theme-adaptive Fluent Acrylic veil smoothly blended along focusedPos
        brush_->SetColor(d2d_detail::LerpColor(
            d2d_detail::HexColor(0x101014, 0.36f * alpha),
            d2d_detail::HexColor(0xECECEF, 0.34f * alpha),
            themeLight));
        D2D1_RECT_F veil = d2d_detail::MakeRect(0.0f, 0.0f, w, h);
        rt_->FillRectangle(&veil, brush_.get());
    }

    void DrawParallelogramDropShadow(
        const ParallelogramQuad& q,
        float focusWeight,
        float scale,
        float s,
        float alpha,
        float skewRatio) {
        const float qH = std::max(4.0f, q.bottomY - q.topY);
        const float yDrop = (9.0f + 6.0f * focusWeight) * s * scale;
        const float shadowOpacity = (0.14f + 0.12f * focusWeight) * alpha;

        if (shadowBmp_ && std::abs(skewRatio - 0.267f) <= 0.045f) {
            const float qW = std::max(4.0f, q.topRightX - q.bottomLeftX);
            const float canonBboxW = kShadowCanonW + kShadowCanonSkew;
            const float sx = qW / canonBboxW;
            const float sy = qH / kShadowCanonH;

            const float dstL = q.bottomLeftX - kShadowMargin * sx;
            const float dstT = q.topY - kShadowMargin * sy + yDrop;
            const float dstR = dstL + static_cast<float>(kShadowTexW) * sx;
            const float dstB = dstT + static_cast<float>(kShadowTexH) * sy;

            D2D1_RECT_F dstRc = d2d_detail::MakeRect(dstL, dstT, dstR, dstB);
            rt_->DrawBitmap(shadowBmp_.get(), &dstRc, shadowOpacity, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
            return;
        }

        // Exact multi-ring soft drop shadow for custom Card Slant presets (0% vertical .. 150% steep slant)
        for (int ring = 4; ring >= 0; --ring) {
            const float ex = (2.5f + static_cast<float>(ring) * 4.5f) * s * scale;
            const float dy = yDrop * 0.55f + static_cast<float>(ring) * 1.4f * s * scale;
            ParallelogramQuad sq{
                q.topLeftX - ex, q.topRightX + ex,
                q.bottomRightX + ex, q.bottomLeftX - ex,
                q.topY + dy - ex * 0.65f, q.bottomY + dy + ex};
            if (ComPtr<ID2D1PathGeometry> sgeo = BuildParallelogramGeometry(sq)) {
                const float rAlpha = (0.095f - static_cast<float>(ring) * 0.017f) * (1.0f + 0.35f * focusWeight) * alpha;
                brush_->SetColor(d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, std::max(0.0f, rAlpha)));
                rt_->FillGeometry(sgeo.get(), brush_.get(), nullptr);
            }
        }
    }

    void FillLinearGradientQuad(
        ID2D1PathGeometry* geo,
        const ParallelogramQuad& q,
        const D2D1_COLOR_F& topColor,
        const D2D1_COLOR_F& botColor,
        bool verticalOnly = false) {
        D2D1_GRADIENT_STOP stops[2]{};
        stops[0].position = 0.0f;
        stops[0].color = topColor;
        stops[1].position = 1.0f;
        stops[1].color = botColor;

        ComPtr<ID2D1GradientStopCollection> stopCol;
        if (SUCCEEDED(rt_->CreateGradientStopCollection(
                stops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, stopCol.put())) &&
            stopCol) {
            D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES gradProps{};
            if (verticalOnly) {
                const float midX = 0.5f * (q.topLeftX + q.bottomRightX);
                gradProps.startPoint = d2d_detail::MakePoint(midX, q.topY);
                gradProps.endPoint = d2d_detail::MakePoint(midX, q.bottomY);
            } else {
                gradProps.startPoint = d2d_detail::MakePoint(q.topLeftX, q.topY);
                gradProps.endPoint = d2d_detail::MakePoint(q.bottomRightX, q.bottomY);
            }
            ComPtr<ID2D1LinearGradientBrush> gradBrush;
            if (SUCCEEDED(rt_->CreateLinearGradientBrush(&gradProps, nullptr, stopCol.get(), gradBrush.put())) &&
                gradBrush) {
                rt_->FillGeometry(geo, gradBrush.get(), nullptr);
                return;
            }
        }
        brush_->SetColor(topColor);
        rt_->FillGeometry(geo, brush_.get(), nullptr);
    }

    void DrawParallelogramDeckCard(
        float s,
        float alpha,
        float backdropLight,
        const OverlayPreferences& prefs,
        const DeckCardLayout& card,
        const DesktopSnapshot* desk,
        bool isFocused,
        bool isHovered) {
        ComPtr<ID2D1PathGeometry> geo = BuildParallelogramGeometry(card.quad);
        if (!geo) return;

        if (card.shadowAlpha > 0.01f) {
            DrawParallelogramDropShadow(
                card.quad, card.focusWeight, card.scale, s, alpha * card.shadowAlpha, prefs.CardSkewRatio());
        }

        // Render each desktop's real wallpaper inside its slanted parallelogram frame,
        // and keep this card's interior theme anchored to its OWN wallpaper luminance unless locked by prefs.
        bool drewWallpaper = false;
        float cardLight = backdropLight;
        const std::wstring cardWallPath = (desk && !desk->cardPreviewPath.empty())
            ? desk->cardPreviewPath
            : (desk ? desk->wallpaperPath : std::wstring{});
        if (!card.isNewDesktop && desk && !cardWallPath.empty()) {
            std::optional<CachedWallpaperEntry> cardBg = GetOrLoadWallpaper(cardWallPath);
            if (cardBg && cardBg->blurred && prefs.themeMode == ThemeMode::Auto) {
                cardLight = (cardBg->avgLuminance >= 0.48f) ? 1.0f : 0.0f;
            }
            ID2D1Bitmap* wallBmp = (cardBg && cardBg->sharp) ? cardBg->sharp.get() : (cardBg ? cardBg->blurred.get() : nullptr);
            ID2D1BitmapBrush* wallBrush = (cardBg && cardBg->sharpBrush) ? cardBg->sharpBrush.get() : (cardBg ? cardBg->blurredBrush.get() : nullptr);
            if (wallBmp && wallBrush) {
                brush_->SetColor(d2d_detail::LerpColor(
                    d2d_detail::HexColor(0x16161B, 0.92f * alpha),
                    d2d_detail::HexColor(0xF4F4F6, 0.92f * alpha),
                    cardLight));
                rt_->FillGeometry(geo.get(), brush_.get(), nullptr);

                D2D1_SIZE_F bmpSz = wallBmp->GetSize();
                const float dstL = card.quad.bottomLeftX;
                const float dstT = card.quad.topY;
                const float dstW = card.quad.topRightX - dstL;
                const float dstH = card.quad.bottomY - dstT;
                if (bmpSz.width > 0.0f && bmpSz.height > 0.0f && dstW > 0.0f && dstH > 0.0f) {
                    const float fillScale = std::max(dstW / bmpSz.width, dstH / bmpSz.height);
                    D2D1_MATRIX_3X2_F bm{};
                    bm._11 = fillScale;
                    bm._22 = fillScale;
                    bm._31 = dstL + 0.5f * (dstW - bmpSz.width * fillScale);
                    bm._32 = dstT + 0.5f * (dstH - bmpSz.height * fillScale);
                    wallBrush->SetTransform(&bm);
                    const float wallVis = (0.78f + 0.22f * card.focusWeight + (isHovered ? 0.08f : 0.0f));
                    wallBrush->SetOpacity(std::min(1.0f, wallVis) * alpha);
                    rt_->FillGeometry(geo.get(), wallBrush, nullptr);
                    drewWallpaper = true;
                }
            }
        }
        const bool cardIsLightTheme = (cardLight >= 0.5f);

        // Translucent Frosted Glass Sheen
        const float hoverBoost = isHovered ? 0.08f : 0.0f;
        D2D1_COLOR_F glassTop{};
        D2D1_COLOR_F glassBot{};
        if (card.isNewDesktop || !drewWallpaper) {
            const float t = card.focusWeight;
            const D2D1_COLOR_F darkTop = d2d_detail::HexColor(0x3A3A40, std::min(0.88f, 0.48f + 0.20f * t + hoverBoost) * alpha);
            const D2D1_COLOR_F darkBot = d2d_detail::HexColor(0x28282E, std::min(0.82f, 0.40f + 0.18f * t + hoverBoost) * alpha);
            const D2D1_COLOR_F lightTop = d2d_detail::HexColor(0xF6F6F8, std::min(0.88f, 0.52f + 0.18f * t + hoverBoost) * alpha);
            const D2D1_COLOR_F lightBot = d2d_detail::HexColor(0xE2E2E6, std::min(0.82f, 0.44f + 0.14f * t + hoverBoost) * alpha);
            glassTop = d2d_detail::LerpColor(darkTop, lightTop, cardLight);
            glassBot = d2d_detail::LerpColor(darkBot, lightBot, cardLight);
        } else {
            const bool hasWins = (desk && !desk->windows.empty());
            const float dimLight = hasWins ? 0.18f : 0.07f;
            const float dimDark = hasWins ? 0.24f : 0.08f;
            const float unfocDim = (1.0f - card.focusWeight) * 0.10f;
            const D2D1_COLOR_F lightTop = d2d_detail::HexColor(0xFFFFFF, std::max(0.03f, dimLight * 0.6f + unfocDim - hoverBoost * 0.4f) * alpha);
            const D2D1_COLOR_F lightBot = d2d_detail::HexColor(0x18181B, (0.04f + dimLight * 0.4f + unfocDim) * alpha);
            const D2D1_COLOR_F darkTop = d2d_detail::HexColor(0x141418, std::max(0.04f, dimDark * 0.6f + unfocDim * 1.2f - hoverBoost * 0.4f) * alpha);
            const D2D1_COLOR_F darkBot = d2d_detail::HexColor(0x0A0A0E, (0.06f + dimDark + unfocDim * 1.2f) * alpha);
            glassTop = d2d_detail::LerpColor(darkTop, lightTop, cardLight);
            glassBot = d2d_detail::LerpColor(darkBot, lightBot, cardLight);
        }
        FillLinearGradientQuad(geo.get(), card.quad, glassTop, glassBot);

        // Card contents fade gently during unfold & desktop-entry zoom
        const float intAlpha = alpha * std::clamp(card.interiorAlpha, 0.0f, 1.0f);
        if (intAlpha > 0.02f) {
            if (card.isNewDesktop) {
                DrawNewDesktopInterior(card, s, intAlpha, cardLight, isHovered || isFocused);
            } else if (desk) {
                DrawDesktopCardInterior(card, *desk, prefs, s, intAlpha, cardIsLightTheme, isFocused);
            }
        }

        // Specular top-edge & left-slant inner glass bevel
        brush_->SetColor(d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, (0.24f + 0.48f * cardLight) * alpha));
        rt_->DrawLine(
            d2d_detail::MakePoint(card.quad.topLeftX + 1.0f, card.quad.topY + 0.75f),
            d2d_detail::MakePoint(card.quad.topRightX - 1.0f, card.quad.topY + 0.75f),
            brush_.get(), 1.25f * s, nullptr);
        rt_->DrawLine(
            d2d_detail::MakePoint(card.quad.topLeftX + 0.75f, card.quad.topY + 1.0f),
            d2d_detail::MakePoint(card.quad.bottomLeftX + 0.75f, card.quad.bottomY - 1.0f),
            brush_.get(), 1.1f * s, nullptr);

        // Crisp hairline border smoothly fading by focusWeight/hover
        const float focusBorder = std::max(card.focusWeight, isHovered ? 0.60f : 0.0f);
        if (focusBorder > 0.05f) {
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::HexColor(0xF4F4F5, 0.82f * focusBorder * alpha),
                d2d_detail::HexColor(0x3F3F46, 0.90f * focusBorder * alpha),
                cardLight));
            rt_->DrawGeometry(geo.get(), brush_.get(), 1.25f * s, nullptr);
        }
        const float whiteEdge = (1.0f - focusBorder) * (0.22f + 0.56f * cardLight) * alpha;
        if (whiteEdge > 0.02f) {
            brush_->SetColor(d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, whiteEdge));
            rt_->DrawGeometry(geo.get(), brush_.get(), 1.0f * s, nullptr);
        }
    }

    void DrawNewDesktopInterior(const DeckCardLayout& card, float s, float intAlpha, float cardLight, bool emphasized) {
        const float cx = 0.5f * (card.quad.topLeftX + card.quad.bottomRightX);
        const float cy = 0.5f * (card.quad.topY + card.quad.bottomY);
        const float arm = 14.0f * s * card.scale;
        const float thick = std::max(1.4f, 1.8f * s * card.scale);

        brush_->SetColor(d2d_detail::LerpColor(
            d2d_detail::HexColor(emphasized ? 0xFAFAFA : 0xD4D4D8, (emphasized ? 0.90f : 0.65f) * intAlpha),
            d2d_detail::HexColor(emphasized ? 0x27272A : 0x52525B, (emphasized ? 0.88f : 0.65f) * intAlpha),
            cardLight));
        D2D1_RECT_F hBar = d2d_detail::MakeRect(cx - arm, cy - 0.5f * thick, cx + arm, cy + 0.5f * thick);
        D2D1_RECT_F vBar = d2d_detail::MakeRect(cx - 0.5f * thick, cy - arm, cx + 0.5f * thick, cy + arm);
        rt_->FillRectangle(&hBar, brush_.get());
        rt_->FillRectangle(&vBar, brush_.get());
    }

    void DrawDesktopCardInterior(
        const DeckCardLayout& card,
        const DesktopSnapshot& desk,
        const OverlayPreferences& prefs,
        float s,
        float intAlpha,
        bool isLightTheme,
        bool isFocused) {
        (void)isFocused;
        if (desk.windows.empty() || (!prefs.showWindowPreviews && !prefs.showAppDock)) return;

        const float cardH = card.quad.bottomY - card.quad.topY;
        const float cardW = card.quad.bottomRightX - card.quad.bottomLeftX;
        if (cardH < 90.0f * s || cardW < 80.0f * s) return;

        // Count non-minimized windows and locate topmost active window in Z-order
        size_t activeIdx = 0;
        size_t nonMinCount = 0;
        bool foundFirstActive = false;
        for (size_t i = 0; i < desk.windows.size(); ++i) {
            if (!desk.windows[i].isMinimized) {
                ++nonMinCount;
                if (!foundFirstActive) {
                    activeIdx = i;
                    foundFirstActive = true;
                }
            }
        }
        const auto& activeWin = desk.windows[activeIdx];
        const CachedWindowPreview* preview = prefs.showWindowPreviews ? GetOrCaptureWindowPreview(activeWin) : nullptr;
        ID2D1Bitmap* activeIcon = GetOrLoadWindowIcon(activeWin);

        const float fw = std::clamp(card.focusWeight, 0.0f, 1.0f);
        float winAspect = 1.72f;
        if (preview && preview->bmp) {
            D2D1_SIZE_F ps = preview->bmp->GetSize();
            if (ps.width > 0.0f && ps.height > 0.0f) {
                winAspect = std::clamp(ps.width / ps.height, 1.35f, 1.92f);
            }
        } else if (!activeWin.windowRect.empty()) {
            const float rw = static_cast<float>(activeWin.windowRect.width());
            const float rh = static_cast<float>(activeWin.windowRect.height());
            if (rw > 0.0f && rh > 0.0f) {
                winAspect = std::clamp(rw / rh, 1.35f, 1.92f);
            }
        }

        // Minimal frosted app-icon dock anchored near the bottom edge
        std::vector<size_t> dockIndices;
        dockIndices.push_back(activeIdx);
        for (size_t i = 0; i < desk.windows.size() && dockIndices.size() < 5; ++i) {
            if (i != activeIdx) {
                dockIndices.push_back(i);
            }
        }
        const float dockH = 26.0f * s * card.scale;
        const float dockBot = card.quad.bottomY - 14.0f * s * card.scale;
        const float dockTop = dockBot - dockH;
        const float dockMidY = 0.5f * (dockTop + dockBot);
        const float stageBot = prefs.showAppDock
            ? (dockTop - 10.0f * s * card.scale)
            : (card.quad.bottomY - 14.0f * s * card.scale);

        // Sheared miniature active window framed strictly parallel to the parallelogram's walls
        // so zero corners are cropped off and the desktop's wallpaper cleanly frames the window.
        const float cardSkewRatio = (card.quad.topLeftX - card.quad.bottomLeftX) / std::max(1.0f, cardH);
        const float sidePad = 14.0f * s * card.scale;
        const float winW = std::max(44.0f * s, cardW - 2.0f * sidePad);
        const float availStageH = std::max(40.0f * s, (stageBot - card.quad.topY) - 18.0f * s * card.scale);
        const float winH = std::clamp(
            winW / winAspect,
            std::min(96.0f * s * card.scale, availStageH * 0.72f),
            std::min(cardH * (prefs.showAppDock ? 0.43f : 0.52f), availStageH * 0.86f));
        const float winTop = card.quad.topY + std::max(18.0f * s * card.scale, 0.42f * ((stageBot - card.quad.topY) - winH));
        const float winBot = winTop + winH;

        if (prefs.showWindowPreviews && winBot <= stageBot + 2.0f && winBot > winTop + 36.0f * s) {
            const float cardVis = (0.90f + 0.10f * fw) * intAlpha;
            ParallelogramQuad winQuad{
                card.quad.leftAtY(winTop) + sidePad,
                card.quad.rightAtY(winTop) - sidePad,
                card.quad.rightAtY(winBot) - sidePad,
                card.quad.leftAtY(winBot) + sidePad,
                winTop,
                winBot};

            // Feathered multi-ring ambient drop shadow beneath the floating window card
            for (int ring = 3; ring >= 0; --ring) {
                const float expand = (1.5f + static_cast<float>(ring) * 2.8f) * s * card.scale;
                const float dy = (2.0f + static_cast<float>(ring) * 1.8f) * s * card.scale;
                const float shTop = std::max(card.quad.topY + 2.0f, winTop + dy - expand * 0.35f);
                const float shBot = std::min(card.quad.bottomY - 4.0f, winBot + dy + expand);
                const float shLTop = std::max(card.quad.leftAtY(shTop) + 2.0f, card.quad.leftAtY(shTop) + sidePad - expand);
                const float shRTop = std::min(card.quad.rightAtY(shTop) - 2.0f, card.quad.rightAtY(shTop) - sidePad + expand);
                const float shLBot = std::max(card.quad.leftAtY(shBot) + 2.0f, card.quad.leftAtY(shBot) + sidePad - expand);
                const float shRBot = std::min(card.quad.rightAtY(shBot) - 2.0f, card.quad.rightAtY(shBot) - sidePad + expand);
                if (shBot > shTop && shRTop > shLTop && shRBot > shLBot) {
                    ParallelogramQuad shQuad{shLTop, shRTop, shRBot, shLBot, shTop, shBot};
                    if (ComPtr<ID2D1PathGeometry> shGeo = BuildParallelogramGeometry(shQuad)) {
                        const float ringAlpha = (0.055f - static_cast<float>(ring) * 0.011f) * (isLightTheme ? 1.0f : 1.75f);
                        brush_->SetColor(d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, ringAlpha * cardVis));
                        rt_->FillGeometry(shGeo.get(), brush_.get(), nullptr);
                    }
                }
            }

            // Subtle peeking secondary window edge when 2+ non-minimized windows are open
            if (nonMinCount >= 2) {
                const float backLift = 7.0f * s * card.scale;
                const float backInsetX = 6.0f * s * card.scale;
                const float backTop = std::max(card.quad.topY + 6.0f * s * card.scale, winTop - backLift);
                const float backBot = winBot - backLift;
                if (backBot > backTop + 20.0f * s) {
                    ParallelogramQuad backQuad{
                        card.quad.leftAtY(backTop) + sidePad + backInsetX,
                        card.quad.rightAtY(backTop) - sidePad - backInsetX,
                        card.quad.rightAtY(backBot) - sidePad - backInsetX,
                        card.quad.leftAtY(backBot) + sidePad + backInsetX,
                        backTop,
                        backBot};
                    if (ComPtr<ID2D1PathGeometry> backGeo = BuildParallelogramGeometry(backQuad)) {
                        brush_->SetColor(isLightTheme
                                             ? d2d_detail::HexColor(0xF8F8FA, 0.72f * cardVis)
                                             : d2d_detail::HexColor(0x2A2A32, 0.78f * cardVis));
                        rt_->FillGeometry(backGeo.get(), brush_.get(), nullptr);
                        brush_->SetColor(isLightTheme
                                             ? d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, 0.14f * cardVis)
                                             : d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.16f * cardVis));
                        rt_->DrawGeometry(backGeo.get(), brush_.get(), 0.85f * s, nullptr);
                    }
                }
            }

            if (ComPtr<ID2D1PathGeometry> winGeo = BuildParallelogramGeometry(winQuad)) {
                if (preview && preview->bmp && preview->brush) {
                    D2D1_SIZE_F bmpSz = preview->bmp->GetSize();
                    if (bmpSz.width > 0.0f && bmpSz.height > 0.0f && winW > 0.0f && winH > 0.0f) {
                        const float uScale = std::max(winW / bmpSz.width, winH / bmpSz.height);
                        const float scaledW = bmpSz.width * uScale;
                        const float scaledH = bmpSz.height * uScale;
                        const float offX = 0.5f * (winW - scaledW);
                        const float offY = 0.25f * (winH - scaledH);
                        D2D1_MATRIX_3X2_F bm{};
                        bm._11 = uScale;
                        bm._12 = 0.0f;
                        bm._21 = -cardSkewRatio * uScale;
                        bm._22 = uScale;
                        bm._31 = winQuad.topLeftX + offX - cardSkewRatio * offY;
                        bm._32 = winTop + offY;
                        preview->brush->SetTransform(&bm);
                        preview->brush->SetOpacity(cardVis);
                        rt_->FillGeometry(winGeo.get(), preview->brush.get(), nullptr);
                    }
                } else {
                    brush_->SetColor(isLightTheme
                                         ? d2d_detail::HexColor(0xF6F6F9, 0.88f * cardVis)
                                         : d2d_detail::HexColor(0x1E1E25, 0.88f * cardVis));
                    rt_->FillGeometry(winGeo.get(), brush_.get(), nullptr);

                    const float midY = 0.5f * (winTop + winBot);
                    const float spineX = 0.5f * (card.quad.leftAtY(midY) + card.quad.rightAtY(midY));
                    const float bigIcon = 28.0f * s * card.scale;
                    if (activeIcon) {
                        D2D1_RECT_F iconRc = d2d_detail::MakeRect(
                            spineX - 0.5f * bigIcon, midY - 0.5f * bigIcon - 10.0f * s * card.scale,
                            spineX + 0.5f * bigIcon, midY + 0.5f * bigIcon - 10.0f * s * card.scale);
                        rt_->DrawBitmap(activeIcon, &iconRc, cardVis, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
                    }
                    brush_->SetColor(isLightTheme
                                         ? d2d_detail::HexColor(0x18181B, 0.90f * cardVis)
                                         : d2d_detail::HexColor(0xF4F4F5, 0.90f * cardVis));
                    fmtWinRow_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    D2D1_RECT_F txtRc = d2d_detail::MakeRect(
                        card.quad.leftAtY(midY) + sidePad + 12.0f * s * card.scale, midY + 10.0f * s * card.scale,
                        card.quad.rightAtY(midY) - sidePad - 12.0f * s * card.scale, winBot - 6.0f * s * card.scale);
                    rt_->DrawText(activeWin.title.c_str(), static_cast<UINT32>(activeWin.title.size()),
                                  fmtWinRow_.get(), &txtRc, brush_.get(),
                                  D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
                    fmtWinRow_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                }

                // Refined hairline frame + top specular sheen around the floating window card
                brush_->SetColor(d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, (isLightTheme ? 0.55f : 0.24f) * cardVis));
                rt_->DrawLine(
                    d2d_detail::MakePoint(winQuad.topLeftX + 1.0f, winTop + 0.75f),
                    d2d_detail::MakePoint(winQuad.topRightX - 1.0f, winTop + 0.75f),
                    brush_.get(), 1.0f * s, nullptr);
                brush_->SetColor(isLightTheme
                                     ? d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, 0.22f * cardVis)
                                     : d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.22f * cardVis));
                rt_->DrawGeometry(winGeo.get(), brush_.get(), 1.0f * s, nullptr);
            }
        }

        if (prefs.showAppDock && (!prefs.showWindowPreviews || dockTop > winBot + 4.0f * s * card.scale)) {
            const float iconSz = 16.0f * s * card.scale;
            const float iconGap = 7.0f * s * card.scale;
            const float padX = 11.0f * s * card.scale;
            const size_t n = dockIndices.size();
            const float contentW = static_cast<float>(n) * iconSz + static_cast<float>(n - 1) * iconGap;
            const float dockW = contentW + 2.0f * padX;

            const float spineX = 0.5f * (card.quad.leftAtY(dockMidY) + card.quad.rightAtY(dockMidY));
            const float safeL = card.quad.leftAtY(dockTop) + 10.0f * s * card.scale;
            const float safeR = card.quad.rightAtY(dockBot) - 10.0f * s * card.scale;
            const float availDockW = safeR - safeL;
            const float actualDockW = std::min(availDockW, dockW);
            const float dockL = std::clamp(spineX - 0.5f * actualDockW, safeL, std::max(safeL, safeR - actualDockW));
            const float dockR = dockL + actualDockW;
            if (actualDockW + 1.0f >= iconSz + 2.0f * padX) {
                const float dockVis = (0.62f + 0.38f * fw) * intAlpha;
                const float cr = 0.5f * dockH;
                D2D1_ROUNDED_RECT dockSh = d2d_detail::MakeRoundedRect(
                    dockL, dockTop + 2.0f * s, dockR, dockBot + 3.0f * s, cr, cr);
                brush_->SetColor(d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, (isLightTheme ? 0.12f : 0.30f) * dockVis));
                rt_->FillRoundedRectangle(&dockSh, brush_.get());

                D2D1_ROUNDED_RECT dockRr = d2d_detail::MakeRoundedRect(dockL, dockTop, dockR, dockBot, cr, cr);
                brush_->SetColor(isLightTheme
                                     ? d2d_detail::HexColor(0xFFFFFF, 0.80f * dockVis)
                                     : d2d_detail::HexColor(0x1E1E24, 0.82f * dockVis));
                rt_->FillRoundedRectangle(&dockRr, brush_.get());

                brush_->SetColor(isLightTheme
                                     ? d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, 0.10f * dockVis)
                                     : d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.14f * dockVis));
                rt_->DrawRoundedRectangle(&dockRr, brush_.get(), 0.85f * s, nullptr);

                const float actualW = dockR - dockL;
                const size_t fitN = std::min<size_t>(
                    n, static_cast<size_t>(std::max(1.0f, std::floor((actualW - 2.0f * padX + iconGap) / (iconSz + iconGap) + 0.02f))));
                const float usedW = static_cast<float>(fitN) * iconSz + static_cast<float>(fitN - 1) * iconGap;
                float ix = 0.5f * (dockL + dockR) - 0.5f * usedW;
                const float iy = dockTop + 0.5f * (dockH - iconSz) - 0.5f * s * card.scale;

                for (size_t k = 0; k < fitN; ++k) {
                    const size_t winIdx = dockIndices[k];
                    ID2D1Bitmap* ic = GetOrLoadWindowIcon(desk.windows[winIdx]);
                    D2D1_RECT_F irc = d2d_detail::MakeRect(ix, iy, ix + iconSz, iy + iconSz);
                    const float icAlpha = (winIdx == activeIdx) ? dockVis : (0.82f * dockVis);
                    if (ic) {
                        rt_->DrawBitmap(ic, &irc, icAlpha, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
                    } else {
                        brush_->SetColor(d2d_detail::HexColor(0x71717A, 0.75f * icAlpha));
                        D2D1_ROUNDED_RECT fb = d2d_detail::MakeRoundedRect(
                            irc.left, irc.top, irc.right, irc.bottom, 3.0f * s, 3.0f * s);
                        rt_->FillRoundedRectangle(&fb, brush_.get());
                    }

                    if (winIdx == activeIdx) {
                        const float barW = 5.0f * s * card.scale;
                        const float barH = 2.0f * s * card.scale;
                        const float barCx = ix + 0.5f * iconSz;
                        const float barY = dockBot - 3.8f * s * card.scale;
                        D2D1_ROUNDED_RECT ind = d2d_detail::MakeRoundedRect(
                            barCx - 0.5f * barW, barY, barCx + 0.5f * barW, barY + barH,
                            0.5f * barH, 0.5f * barH);
                        brush_->SetColor(isLightTheme
                                             ? d2d_detail::HexColor(0x27272A, 0.85f * dockVis)
                                             : d2d_detail::HexColor(0xF4F4F5, 0.90f * dockVis));
                        rt_->FillRoundedRectangle(&ind, brush_.get());
                    }

                    ix += iconSz + iconGap;
                }
            }
        }
    }

    void DrawCardLabelBelow(
        float s,
        float alpha,
        float themeLight,
        const DeckCardLayout& card,
        const std::wstring& label,
        const DesktopSnapshot* desk,
        bool isHovered) {
        if (card.labelRect.empty()) return;

        // Smooth continuous pill intensity & theme blending (zero snap across mixed-theme desktops)
        const float pillStrength = std::clamp(
            card.focusWeight + (isHovered ? 0.45f * (1.0f - card.focusWeight) : 0.0f),
            0.0f, 1.0f);

        if (pillStrength > 0.02f) {
            const float r = 12.0f * s;
            D2D1_ROUNDED_RECT pill = d2d_detail::MakeRoundedRect(
                card.labelRect.left, card.labelRect.top,
                card.labelRect.right, card.labelRect.bottom,
                r, r);
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::HexColor(0x27272C, 0.78f * pillStrength * alpha),
                d2d_detail::HexColor(0xFFFFFF, 0.78f * pillStrength * alpha),
                themeLight));
            rt_->FillRoundedRectangle(&pill, brush_.get());
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.16f * pillStrength * alpha),
                d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, 0.12f * pillStrength * alpha),
                themeLight));
            rt_->DrawRoundedRectangle(&pill, brush_.get(), 0.9f * s, nullptr);
        }

        if (desk && !desk->accentHex.empty() && !card.isNewDesktop) {
            const float dotR = 3.5f * s;
            const float dotX = card.labelRect.left + 12.0f * s;
            const float dotY = 0.5f * (card.labelRect.top + card.labelRect.bottom);
            D2D1_ELLIPSE dot{d2d_detail::MakePoint(dotX, dotY), dotR, dotR};
            brush_->SetColor(d2d_detail::HexColor(HexToRgbU32(desk->accentHex), alpha * 0.95f));
            rt_->FillEllipse(&dot, brush_.get());
        }

        fmtLabel_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);

        const float leftPad = (desk && !desk->accentHex.empty() && !card.isNewDesktop) ? 18.0f * s : 6.0f * s;
        D2D1_RECT_F textRc = d2d_detail::MakeRect(
            card.labelRect.left + leftPad, card.labelRect.top,
            card.labelRect.right - 6.0f * s, card.labelRect.bottom);

        const float haloFade = (1.0f - pillStrength) * 0.50f * alpha;
        if (haloFade > 0.02f) {
            D2D1_RECT_F haloRc = d2d_detail::MakeRect(
                textRc.left, textRc.top + 0.8f * s,
                textRc.right, textRc.bottom + 0.8f * s);
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, haloFade),
                d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, haloFade),
                themeLight));
            rt_->DrawText(label.c_str(), static_cast<UINT32>(label.size()), fmtLabel_.get(),
                          &haloRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
        }

        const float textAlpha = (0.68f + 0.28f * pillStrength) * alpha;
        brush_->SetColor(d2d_detail::LerpColor(
            d2d_detail::HexColor(0xF4F4F5, textAlpha),
            d2d_detail::HexColor(0x18181B, textAlpha),
            themeLight));
        rt_->DrawText(label.c_str(), static_cast<UINT32>(label.size()), fmtLabel_.get(),
                      &textRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
        fmtLabel_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    }

    void FillLinearGradientRoundedRect(
        const D2D1_ROUNDED_RECT& rr,
        const D2D1_COLOR_F& topCol,
        const D2D1_COLOR_F& botCol) {
        D2D1_GRADIENT_STOP stops[2]{};
        stops[0].position = 0.0f;
        stops[0].color = topCol;
        stops[1].position = 1.0f;
        stops[1].color = botCol;

        ComPtr<ID2D1GradientStopCollection> stopCol;
        if (SUCCEEDED(rt_->CreateGradientStopCollection(
                stops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, stopCol.put())) &&
            stopCol) {
            D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES gp{};
            const float midX = 0.5f * (rr.rect.left + rr.rect.right);
            gp.startPoint = d2d_detail::MakePoint(midX, rr.rect.top);
            gp.endPoint = d2d_detail::MakePoint(midX, rr.rect.bottom);
            ComPtr<ID2D1LinearGradientBrush> gb;
            if (SUCCEEDED(rt_->CreateLinearGradientBrush(&gp, nullptr, stopCol.get(), gb.put())) && gb) {
                rt_->FillRoundedRectangle(&rr, gb.get());
                return;
            }
        }
        brush_->SetColor(topCol);
        rt_->FillRoundedRectangle(&rr, brush_.get());
    }

    static std::uint32_t DarkenRgb(std::uint32_t rgb, float factor) {
        auto ch = [&](int shift) -> std::uint32_t {
            float v = static_cast<float>((rgb >> shift) & 0xFFu) * factor;
            return static_cast<std::uint32_t>(std::clamp(std::lround(v), 0L, 255L));
        };
        return (ch(16) << 16) | (ch(8) << 8) | ch(0);
    }

    static std::uint32_t LightenRgb(std::uint32_t rgb, float amount) {
        auto ch = [&](int shift) -> std::uint32_t {
            float c = static_cast<float>((rgb >> shift) & 0xFFu);
            float v = c + (255.0f - c) * amount;
            return static_cast<std::uint32_t>(std::clamp(std::lround(v), 0L, 255L));
        };
        return (ch(16) << 16) | (ch(8) << 8) | ch(0);
    }

    static bool IsLightRgb(std::uint32_t rgb) {
        float r = static_cast<float>((rgb >> 16) & 0xFFu) / 255.0f;
        float g = static_cast<float>((rgb >> 8) & 0xFFu) / 255.0f;
        float b = static_cast<float>(rgb & 0xFFu) / 255.0f;
        return (0.2126f * r + 0.7152f * g + 0.0722f * b) >= 0.60f;
    }

    void DrawIconCloseX(float cx, float cy, float r, float s, const D2D1_COLOR_F& col) {
        brush_->SetColor(col);
        rt_->DrawLine(d2d_detail::MakePoint(cx - r, cy - r), d2d_detail::MakePoint(cx + r, cy + r), brush_.get(), 1.45f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(cx + r, cy - r), d2d_detail::MakePoint(cx - r, cy + r), brush_.get(), 1.45f * s, nullptr);
    }

    void DrawIconChevron(float cx, float cy, float r, float s, bool rightDir, const D2D1_COLOR_F& col) {
        brush_->SetColor(col);
        const float dx = rightDir ? r * 0.65f : -r * 0.65f;
        rt_->DrawLine(d2d_detail::MakePoint(cx - dx, cy - r), d2d_detail::MakePoint(cx + dx, cy), brush_.get(), 1.5f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(cx + dx, cy), d2d_detail::MakePoint(cx - dx, cy + r), brush_.get(), 1.5f * s, nullptr);
    }

    void DrawIconCheck(float cx, float cy, float r, float s, const D2D1_COLOR_F& col) {
        brush_->SetColor(col);
        rt_->DrawLine(d2d_detail::MakePoint(cx - r * 0.85f, cy + r * 0.05f),
                      d2d_detail::MakePoint(cx - r * 0.15f, cy + r * 0.72f), brush_.get(), 1.65f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(cx - r * 0.15f, cy + r * 0.72f),
                      d2d_detail::MakePoint(cx + r * 0.90f, cy - r * 0.60f), brush_.get(), 1.65f * s, nullptr);
    }

    void DrawIconPicture(float cx, float cy, float s, const D2D1_COLOR_F& col) {
        brush_->SetColor(col);
        D2D1_ROUNDED_RECT fr = d2d_detail::MakeRoundedRect(cx - 6.0f * s, cy - 4.8f * s, cx + 6.0f * s, cy + 4.8f * s, 1.5f * s, 1.5f * s);
        rt_->DrawRoundedRectangle(&fr, brush_.get(), 1.2f * s, nullptr);
        D2D1_ELLIPSE sun{d2d_detail::MakePoint(cx - 2.4f * s, cy - 1.8f * s), 1.1f * s, 1.1f * s};
        rt_->FillEllipse(&sun, brush_.get());
        rt_->DrawLine(d2d_detail::MakePoint(cx - 5.2f * s, cy + 3.5f * s), d2d_detail::MakePoint(cx - 1.0f * s, cy + 0.2f * s), brush_.get(), 1.1f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(cx - 1.0f * s, cy + 0.2f * s), d2d_detail::MakePoint(cx + 1.4f * s, cy + 2.1f * s), brush_.get(), 1.1f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(cx + 1.4f * s, cy + 2.1f * s), d2d_detail::MakePoint(cx + 3.5f * s, cy - 0.5f * s), brush_.get(), 1.1f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(cx + 3.5f * s, cy - 0.5f * s), d2d_detail::MakePoint(cx + 5.2f * s, cy + 2.8f * s), brush_.get(), 1.1f * s, nullptr);
    }

    void DrawStandaloneActionBtn(
        const FloatRect& rc,
        float s,
        float alpha,
        float themeLight,
        const std::wstring& text,
        bool hovered,
        std::uint32_t accentRgb) {
        if (rc.empty()) return;
        const float r = 7.0f * s;
        D2D1_ROUNDED_RECT sh = d2d_detail::MakeRoundedRect(
            rc.left, rc.top + 2.5f * s, rc.right, rc.bottom + 4.5f * s, r, r);
        brush_->SetColor(d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, (0.26f - 0.10f * themeLight) * alpha));
        rt_->FillRoundedRectangle(&sh, brush_.get());

        D2D1_ROUNDED_RECT rr = d2d_detail::MakeRoundedRect(rc.left, rc.top, rc.right, rc.bottom, r, r);
        D2D1_COLOR_F glassTop = d2d_detail::LerpColor(
            d2d_detail::HexColor(hovered ? 0x242A38 : 0x1A1F2B, (hovered ? 0.82f : 0.64f) * alpha),
            d2d_detail::HexColor(0xFFFFFF, (hovered ? 0.90f : 0.72f) * alpha),
            themeLight);
        D2D1_COLOR_F glassBot = d2d_detail::LerpColor(
            d2d_detail::HexColor(hovered ? 0x171B26 : 0x11151E, (hovered ? 0.86f : 0.68f) * alpha),
            d2d_detail::HexColor(0xECEFF6, (hovered ? 0.86f : 0.66f) * alpha),
            themeLight);
        FillLinearGradientRoundedRect(rr, glassTop, glassBot);

        // Top glass specular catchlight
        brush_->SetColor(d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, std::min(1.0f, ((hovered ? 0.36f : 0.22f) + 0.46f * themeLight) * alpha)));
        rt_->DrawLine(
            d2d_detail::MakePoint(rc.left + r * 0.6f, rc.top + 0.75f * s),
            d2d_detail::MakePoint(rc.right - r * 0.6f, rc.top + 0.75f * s),
            brush_.get(), 0.95f * s, nullptr);

        D2D1_COLOR_F borderCol = hovered
            ? d2d_detail::HexColor(accentRgb, 0.88f * alpha)
            : d2d_detail::LerpColor(
                  d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.20f * alpha),
                  d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, 0.16f * alpha),
                  themeLight);
        brush_->SetColor(borderCol);
        rt_->DrawRoundedRectangle(&rr, brush_.get(), hovered ? 1.25f * s : 0.85f * s, nullptr);

        brush_->SetColor(d2d_detail::LerpColor(
            d2d_detail::HexColor(0xF8FAFC, (hovered ? 0.98f : 0.90f) * alpha),
            d2d_detail::HexColor(0x0F172A, (hovered ? 0.98f : 0.90f) * alpha),
            themeLight));
        fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        D2D1_RECT_F tr = d2d_detail::MakeRect(rc.left + 6.0f * s, rc.top, rc.right - 6.0f * s, rc.bottom);
        rt_->DrawText(text.c_str(), static_cast<UINT32>(text.size()), fmtSmall_.get(),
                      &tr, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
        fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    }

    void DrawDeckActionBar(
        float w,
        float h,
        float s,
        float alpha,
        float themeLight,
        const OverlayRenderState& state) {
        const size_t deskCount = state.desktops.size();
        const int targetSlot = std::clamp(
            state.selectedSlotIndex,
            0,
            std::max(0, static_cast<int>(deskCount) - 1));
        const bool hasValidDesktop = (deskCount > 0 && state.selectedSlotIndex < static_cast<int>(deskCount));
        const DeckActionBarRects rects = ComputeDeckActionBarRects(w, h, s, hasValidDesktop);
        const DesktopSnapshot* focusedDesk = hasValidDesktop ? &state.desktops[static_cast<size_t>(targetSlot)] : nullptr;

        std::uint32_t deskAccentRgb = 0x38BDF8u;
        if (focusedDesk && !focusedDesk->accentHex.empty()) {
            deskAccentRgb = HexToRgbU32(focusedDesk->accentHex, 0x38BDF8u);
        }

        if (hasValidDesktop) {
            DrawStandaloneActionBtn(
                rects.editBtnRect, s, alpha, themeLight, L"Edit Setup",
                state.hoveredControlId == 1001, deskAccentRgb);
        }
        DrawStandaloneActionBtn(
            rects.newBtnRect, s, alpha, themeLight, L"New Setup",
            state.hoveredControlId == 1002, deskAccentRgb);
    }

    void DrawRoundedBitmapFill(
        ID2D1Bitmap* bmp,
        ID2D1BitmapBrush* bmpBrush,
        const D2D1_ROUNDED_RECT& rr,
        float opacity) {
        if (!bmp || !bmpBrush) return;
        D2D1_SIZE_F bmpSz = bmp->GetSize();
        const float dstL = rr.rect.left;
        const float dstT = rr.rect.top;
        const float dstW = rr.rect.right - dstL;
        const float dstH = rr.rect.bottom - dstT;
        if (bmpSz.width <= 0.0f || bmpSz.height <= 0.0f || dstW <= 0.0f || dstH <= 0.0f) return;
        const float fillScale = std::max(dstW / bmpSz.width, dstH / bmpSz.height);
        D2D1_MATRIX_3X2_F bm{};
        bm._11 = fillScale;
        bm._22 = fillScale;
        bm._31 = dstL + 0.5f * (dstW - bmpSz.width * fillScale);
        bm._32 = dstT + 0.5f * (dstH - bmpSz.height * fillScale);
        bmpBrush->SetTransform(&bm);
        bmpBrush->SetOpacity(opacity);
        rt_->FillRoundedRectangle(&rr, bmpBrush);
    }

    void DrawEditorialBtn(
        const FloatRect& rc,
        float s,
        float themeLight,
        const std::wstring& text,
        bool active,
        bool hovered,
        std::uint32_t accentRgb,
        int variant = 0) {
        // variant: 0 = frosted glass pill, 1 = primary luminous accent CTA, 2 = bare ghost (hover glass only), 3 = danger ghost
        if (rc.empty()) return;
        const float r = 6.0f * s;
        D2D1_ROUNDED_RECT rr = d2d_detail::MakeRoundedRect(rc.left, rc.top, rc.right, rc.bottom, r, r);

        D2D1_COLOR_F fgCol{};
        if (variant == 1) {
            D2D1_ROUNDED_RECT glow = d2d_detail::MakeRoundedRect(
                rc.left - 1.5f * s, rc.top + 1.5f * s, rc.right + 1.5f * s, rc.bottom + 4.5f * s, r + 2.0f * s, r + 2.0f * s);
            brush_->SetColor(d2d_detail::HexColor(accentRgb, hovered ? 0.30f : 0.20f));
            rt_->FillRoundedRectangle(&glow, brush_.get());

            std::uint32_t topRgb = LightenRgb(accentRgb, hovered ? 0.16f : 0.08f);
            std::uint32_t botRgb = DarkenRgb(accentRgb, hovered ? 0.90f : 0.82f);
            FillLinearGradientRoundedRect(rr, d2d_detail::HexColor(topRgb, 0.96f), d2d_detail::HexColor(botRgb, 0.96f));

            brush_->SetColor(d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, hovered ? 0.44f : 0.30f));
            rt_->DrawLine(
                d2d_detail::MakePoint(rc.left + r * 0.65f, rc.top + 0.8f * s),
                d2d_detail::MakePoint(rc.right - r * 0.65f, rc.top + 0.8f * s),
                brush_.get(), 0.95f * s, nullptr);

            fgCol = IsLightRgb(accentRgb)
                ? d2d_detail::HexColor(0x0F172A, 0.96f)
                : d2d_detail::HexColor(0xFFFFFF, 0.99f);
        } else if (variant == 3) {
            if (hovered) {
                brush_->SetColor(d2d_detail::HexColor(0xEF4444, themeLight >= 0.5f ? 0.14f : 0.20f));
                rt_->FillRoundedRectangle(&rr, brush_.get());
                brush_->SetColor(d2d_detail::HexColor(0xEF4444, 0.38f));
                rt_->DrawRoundedRectangle(&rr, brush_.get(), 0.9f * s, nullptr);
            }
            fgCol = d2d_detail::LerpColor(
                d2d_detail::HexColor(0xFCA5A5, hovered ? 0.98f : 0.82f),
                d2d_detail::HexColor(0xDC2626, hovered ? 0.98f : 0.84f),
                themeLight);
        } else if (variant == 2) {
            if (hovered || active) {
                brush_->SetColor(d2d_detail::LerpColor(
                    d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, active ? 0.14f : 0.09f),
                    d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, active ? 0.52f : 0.34f),
                    themeLight));
                rt_->FillRoundedRectangle(&rr, brush_.get());
                brush_->SetColor(d2d_detail::LerpColor(
                    d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.18f),
                    d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, 0.14f),
                    themeLight));
                rt_->DrawRoundedRectangle(&rr, brush_.get(), 0.8f * s, nullptr);
            }
            fgCol = d2d_detail::LerpColor(
                d2d_detail::HexColor(0xE2E8F0, hovered ? 0.98f : 0.78f),
                d2d_detail::HexColor(0x1E293B, hovered ? 0.98f : 0.78f),
                themeLight);
        } else {
            D2D1_COLOR_F gTop = active
                ? d2d_detail::HexColor(accentRgb, themeLight >= 0.5f ? 0.22f : 0.28f)
                : d2d_detail::LerpColor(
                      d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, hovered ? 0.14f : 0.065f),
                      d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, hovered ? 0.70f : 0.44f),
                      themeLight);
            D2D1_COLOR_F gBot = active
                ? d2d_detail::HexColor(accentRgb, themeLight >= 0.5f ? 0.12f : 0.16f)
                : d2d_detail::LerpColor(
                      d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, hovered ? 0.06f : 0.025f),
                      d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, hovered ? 0.45f : 0.24f),
                      themeLight);
            FillLinearGradientRoundedRect(rr, gTop, gBot);

            brush_->SetColor(d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, active ? 0.34f : (0.14f + 0.44f * themeLight)));
            rt_->DrawLine(
                d2d_detail::MakePoint(rc.left + r * 0.65f, rc.top + 0.75f * s),
                d2d_detail::MakePoint(rc.right - r * 0.65f, rc.top + 0.75f * s),
                brush_.get(), 0.85f * s, nullptr);

            D2D1_COLOR_F borderCol = active
                ? d2d_detail::HexColor(accentRgb, 0.90f)
                : d2d_detail::LerpColor(
                      d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, hovered ? 0.28f : 0.14f),
                      d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, hovered ? 0.24f : 0.13f),
                      themeLight);
            brush_->SetColor(borderCol);
            rt_->DrawRoundedRectangle(&rr, brush_.get(), active ? 1.3f * s : 0.85f * s, nullptr);

            fgCol = active
                ? d2d_detail::LerpColor(d2d_detail::HexColor(0xFFFFFF, 0.98f), d2d_detail::HexColor(0x0F172A, 0.96f), themeLight)
                : d2d_detail::LerpColor(d2d_detail::HexColor(0xF1F5F9, 0.92f), d2d_detail::HexColor(0x0F172A, 0.90f), themeLight);
        }

        if (!text.empty()) {
            brush_->SetColor(fgCol);
            fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            D2D1_RECT_F tr = d2d_detail::MakeRect(rc.left + 6.0f * s, rc.top, rc.right - 6.0f * s, rc.bottom);
            rt_->DrawText(text.c_str(), static_cast<UINT32>(text.size()), fmtSmall_.get(),
                          &tr, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
            fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
    }

    void DrawUnderlineTab(
        const FloatRect& rc,
        float s,
        float themeLight,
        const std::wstring& text,
        bool active,
        bool hovered,
        std::uint32_t accentRgb) {
        if (rc.empty()) return;
        if (active) {
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::HexColor(0xFFFFFF, 0.98f),
                d2d_detail::HexColor(0x0F172A, 0.98f),
                themeLight));
        } else {
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::HexColor(0x94A3B8, hovered ? 0.95f : 0.72f),
                d2d_detail::HexColor(0x475569, hovered ? 0.95f : 0.74f),
                themeLight));
        }
        fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        D2D1_RECT_F tr = d2d_detail::MakeRect(rc.left + 2.0f * s, rc.top, rc.right - 2.0f * s, rc.bottom - 3.0f * s);
        rt_->DrawText(text.c_str(), static_cast<UINT32>(text.size()), fmtSmall_.get(),
                      &tr, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
        fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);

        if (active) {
            brush_->SetColor(d2d_detail::HexColor(accentRgb, 0.96f));
            rt_->DrawLine(
                d2d_detail::MakePoint(rc.left, rc.bottom),
                d2d_detail::MakePoint(rc.right, rc.bottom),
                brush_.get(), 2.0f * s, nullptr);
        } else if (hovered) {
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.25f),
                d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, 0.22f),
                themeLight));
            rt_->DrawLine(
                d2d_detail::MakePoint(rc.left, rc.bottom),
                d2d_detail::MakePoint(rc.right, rc.bottom),
                brush_.get(), 1.4f * s, nullptr);
        }
    }

    void DrawSetupEditorModal(
        float w,
        float h,
        float s,
        float themeLight,
        const CachedWallpaperEntry* bgEntryA,
        const CachedWallpaperEntry* bgEntryB,
        float bgBlend,
        const OverlayRenderState& state) {
        // Gentle luminous scrim over the deck so slanted cards stay subtly visible through frosted glass
        brush_->SetColor(d2d_detail::LerpColor(
            d2d_detail::MakeColor(0.02f, 0.03f, 0.06f, 0.36f),
            d2d_detail::MakeColor(0.06f, 0.08f, 0.14f, 0.18f),
            themeLight));
        D2D1_RECT_F full = d2d_detail::MakeRect(0.0f, 0.0f, w, h);
        rt_->FillRectangle(&full, brush_.get());

        const SetupEditorRects r = ComputeSetupEditorRects(w, h, s);
        const EditorState& ed = state.editor;
        const auto isHov = [&](EditorControlId id) -> bool {
            return state.hoveredControlId == static_cast<int>(id);
        };
        const std::uint32_t uiAccent = !ed.draft.accentHex.empty()
            ? HexToRgbU32(ed.draft.accentHex, ed.autoWallpaperAccentRgb)
            : ed.autoWallpaperAccentRgb;
        const std::uint32_t ctaAccent = (uiAccent == 0xF8FAFCu || IsLightRgb(uiAccent)) ? 0x2563EBu : uiAccent;

        // Ambient multi-layer glass shadow beneath modal
        const float rad = 8.0f * s;
        for (int ring = 4; ring >= 0; --ring) {
            float ex = (4.0f + static_cast<float>(ring) * 8.5f) * s;
            D2D1_ROUNDED_RECT sh = d2d_detail::MakeRoundedRect(
                r.panelRect.left - ex * 0.22f, r.panelRect.top + 3.0f * s - ex * 0.05f,
                r.panelRect.right + ex * 0.22f, r.panelRect.bottom + ex * 1.05f,
                rad + ex * 0.14f, rad + ex * 0.14f);
            brush_->SetColor(d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, (0.14f - 0.025f * static_cast<float>(ring)) * (1.0f - 0.22f * themeLight)));
            rt_->FillRoundedRectangle(&sh, brush_.get());
        }

        // Unified frosted Acrylic glass canvas (refraction + specular sheen + bevel rim)
        D2D1_ROUNDED_RECT panel = d2d_detail::MakeRoundedRect(
            r.panelRect.left, r.panelRect.top, r.panelRect.right, r.panelRect.bottom, rad, rad);

        ComPtr<ID2D1RoundedRectangleGeometry> panelClipGeo;
        ComPtr<ID2D1Layer> panelLayer;
        bool pushedLayer = false;
        if (SUCCEEDED(d2dFactory_->CreateRoundedRectangleGeometry(&panel, panelClipGeo.put())) &&
            panelClipGeo &&
            SUCCEEDED(rt_->CreateLayer(nullptr, panelLayer.put())) &&
            panelLayer) {
            D2D1_LAYER_PARAMETERS lp{};
            lp.contentBounds = panel.rect;
            lp.geometricMask = panelClipGeo.get();
            lp.maskAntialiasMode = D2D1_ANTIALIAS_MODE_PER_PRIMITIVE;
            lp.maskTransform = d2d_detail::MakeIdentityMatrix();
            lp.opacity = 1.0f;
            rt_->PushLayer(&lp, panelLayer.get());
            pushedLayer = true;
        }

        // 1) Frosted blur refraction of active wallpaper (diffuses the deck silhouettes behind the glass)
        const float glassK = state.prefs.GlassOpacity01();  // default ~0.68
        const float frostBlurAlpha = std::clamp(0.28f + 0.44f * glassK, 0.30f, 0.72f);
        const bool hasA = (bgEntryA && bgEntryA->blurred);
        const bool hasB = (bgEntryB && bgEntryB->blurred && (!bgEntryA || bgEntryB->blurred.get() != bgEntryA->blurred.get()));
        if (hasA && hasB) {
            const float mix = std::clamp(bgBlend, 0.0f, 1.0f);
            if (mix <= 0.01f) {
                DrawBitmapAspectFill(bgEntryA->blurred.get(), full, frostBlurAlpha);
            } else if (mix >= 0.99f) {
                DrawBitmapAspectFill(bgEntryB->blurred.get(), full, frostBlurAlpha);
            } else {
                ComPtr<ID2D1Layer> fadeLayer;
                if (SUCCEEDED(rt_->CreateLayer(nullptr, fadeLayer.put())) && fadeLayer) {
                    D2D1_LAYER_PARAMETERS lp{};
                    lp.contentBounds = full;
                    lp.maskAntialiasMode = D2D1_ANTIALIAS_MODE_ALIASED;
                    lp.maskTransform = d2d_detail::MakeIdentityMatrix();
                    lp.opacity = frostBlurAlpha;
                    rt_->PushLayer(&lp, fadeLayer.get());
                    DrawBitmapAspectFill(bgEntryA->blurred.get(), full, 1.0f);
                    DrawBitmapAspectFill(bgEntryB->blurred.get(), full, mix);
                    rt_->PopLayer();
                } else {
                    DrawBitmapAspectFill(bgEntryA->blurred.get(), full, frostBlurAlpha * (1.0f - mix));
                    DrawBitmapAspectFill(bgEntryB->blurred.get(), full, frostBlurAlpha * mix);
                }
            }
        } else if (hasA) {
            DrawBitmapAspectFill(bgEntryA->blurred.get(), full, frostBlurAlpha);
        } else if (bgEntryB && bgEntryB->blurred) {
            DrawBitmapAspectFill(bgEntryB->blurred.get(), full, frostBlurAlpha);
        }

        // 2) Translucent Acrylic glass tint wash controlled by glassOpacity preference
        const float normGlass = std::clamp((glassK - 0.25f) / 0.70f, 0.0f, 1.0f);
        const float darkTopAlpha = 0.42f + 0.44f * normGlass;
        const float darkBotAlpha = 0.50f + 0.42f * normGlass;
        const float lightTopAlpha = 0.40f + 0.44f * normGlass;
        const float lightBotAlpha = 0.44f + 0.42f * normGlass;
        FillLinearGradientRoundedRect(
            panel,
            d2d_detail::LerpColor(
                d2d_detail::HexColor(0x131724, darkTopAlpha),
                d2d_detail::HexColor(0xFAFBFD, lightTopAlpha),
                themeLight),
            d2d_detail::LerpColor(
                d2d_detail::HexColor(0x0B0E17, darkBotAlpha),
                d2d_detail::HexColor(0xEAEFF7, lightBotAlpha),
                themeLight));

        // 3) Subtle left-rail frost step (same glass slab, faintly deeper left rail without heavy borders)
        {
            D2D1_RECT_F sidePlane = d2d_detail::MakeRect(
                r.panelRect.left, r.headerDividerY, r.sidebarDividerX, r.footerDividerY);
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.025f),
                d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.16f),
                themeLight));
            rt_->FillRectangle(&sidePlane, brush_.get());
        }

        // 4) Diagonal Acrylic crystal specular sheen from top-left toward center
        {
            D2D1_GRADIENT_STOP sheenStops[3]{};
            sheenStops[0].position = 0.0f;
            sheenStops[0].color = d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.13f + 0.26f * themeLight);
            sheenStops[1].position = 0.42f;
            sheenStops[1].color = d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.025f + 0.07f * themeLight);
            sheenStops[2].position = 1.0f;
            sheenStops[2].color = d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.0f);
            ComPtr<ID2D1GradientStopCollection> ssc;
            if (SUCCEEDED(rt_->CreateGradientStopCollection(
                    sheenStops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, ssc.put())) &&
                ssc) {
                D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES sp{};
                sp.startPoint = d2d_detail::MakePoint(r.panelRect.left, r.panelRect.top);
                sp.endPoint = d2d_detail::MakePoint(
                    r.panelRect.left + 0.72f * r.panelRect.width(),
                    r.panelRect.top + 0.78f * r.panelRect.height());
                ComPtr<ID2D1LinearGradientBrush> sb;
                if (SUCCEEDED(rt_->CreateLinearGradientBrush(&sp, nullptr, ssc.get(), sb.put())) && sb) {
                    rt_->FillRoundedRectangle(&panel, sb.get());
                }
            }
        }

        // 5) Dual-point atmospheric accent aurora wash
        {
            D2D1_GRADIENT_STOP washStops[2]{};
            washStops[0].position = 0.0f;
            washStops[0].color = d2d_detail::HexColor(ctaAccent, themeLight >= 0.5f ? 0.09f : 0.14f);
            washStops[1].position = 1.0f;
            washStops[1].color = d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, 0.0f);
            ComPtr<ID2D1GradientStopCollection> wsc;
            if (SUCCEEDED(rt_->CreateGradientStopCollection(
                    washStops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, wsc.put())) &&
                wsc) {
                D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES wp{};
                wp.startPoint = d2d_detail::MakePoint(r.panelRect.left, r.panelRect.top);
                wp.endPoint = d2d_detail::MakePoint(r.sidebarDividerX + 60.0f * s, r.footerDividerY);
                ComPtr<ID2D1LinearGradientBrush> wb;
                if (SUCCEEDED(rt_->CreateLinearGradientBrush(&wp, nullptr, wsc.get(), wb.put())) && wb) {
                    D2D1_RECT_F washRc = d2d_detail::MakeRect(
                        r.panelRect.left, r.panelRect.top, r.sidebarDividerX + 60.0f * s, r.footerDividerY);
                    rt_->FillRectangle(&washRc, wb.get());
                }
            }

            D2D1_GRADIENT_STOP brStops[2]{};
            brStops[0].position = 0.0f;
            brStops[0].color = d2d_detail::HexColor(ctaAccent, themeLight >= 0.5f ? 0.05f : 0.07f);
            brStops[1].position = 1.0f;
            brStops[1].color = d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, 0.0f);
            ComPtr<ID2D1GradientStopCollection> bsc;
            if (SUCCEEDED(rt_->CreateGradientStopCollection(
                    brStops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, bsc.put())) &&
                bsc) {
                D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES bp{};
                bp.startPoint = d2d_detail::MakePoint(r.panelRect.right, r.panelRect.bottom);
                bp.endPoint = d2d_detail::MakePoint(r.sidebarDividerX, r.headerDividerY + 80.0f * s);
                ComPtr<ID2D1LinearGradientBrush> bb;
                if (SUCCEEDED(rt_->CreateLinearGradientBrush(&bp, nullptr, bsc.get(), bb.put())) && bb) {
                    rt_->FillRoundedRectangle(&panel, bb.get());
                }
            }
        }

        if (pushedLayer) {
            rt_->PopLayer();
        }

        // Delicate etched glass hairlines (muted groove + adjacent specular highlight)
        const D2D1_COLOR_F ruleCol = d2d_detail::LerpColor(
            d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.09f),
            d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, 0.10f),
            themeLight);
        const D2D1_COLOR_F specGrooveCol = d2d_detail::LerpColor(
            d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.035f),
            d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.42f),
            themeLight);
        brush_->SetColor(ruleCol);
        rt_->DrawLine(d2d_detail::MakePoint(r.panelRect.left + 1.0f, r.headerDividerY),
                      d2d_detail::MakePoint(r.panelRect.right - 1.0f, r.headerDividerY), brush_.get(), 1.0f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(r.panelRect.left + 1.0f, r.footerDividerY),
                      d2d_detail::MakePoint(r.panelRect.right - 1.0f, r.footerDividerY), brush_.get(), 1.0f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(r.sidebarDividerX, r.headerDividerY + 14.0f * s),
                      d2d_detail::MakePoint(r.sidebarDividerX, r.footerDividerY - 14.0f * s), brush_.get(), 1.0f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(r.wpSectionRect.left, r.wpDividerY),
                      d2d_detail::MakePoint(r.wpSectionRect.right, r.wpDividerY), brush_.get(), 1.0f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(r.rmSectionRect.left, r.rmDividerY),
                      d2d_detail::MakePoint(r.rmSectionRect.right, r.rmDividerY), brush_.get(), 1.0f * s, nullptr);

        brush_->SetColor(specGrooveCol);
        rt_->DrawLine(d2d_detail::MakePoint(r.panelRect.left + 1.0f, r.headerDividerY + 1.0f * s),
                      d2d_detail::MakePoint(r.panelRect.right - 1.0f, r.headerDividerY + 1.0f * s), brush_.get(), 0.7f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(r.panelRect.left + 1.0f, r.footerDividerY + 1.0f * s),
                      d2d_detail::MakePoint(r.panelRect.right - 1.0f, r.footerDividerY + 1.0f * s), brush_.get(), 0.7f * s, nullptr);
        rt_->DrawLine(d2d_detail::MakePoint(r.sidebarDividerX + 1.0f * s, r.headerDividerY + 14.0f * s),
                      d2d_detail::MakePoint(r.sidebarDividerX + 1.0f * s, r.footerDividerY - 14.0f * s), brush_.get(), 0.7f * s, nullptr);

        // Luminous top/left glass bevel catchlight + crisp outer Acrylic edge
        brush_->SetColor(d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.34f + 0.56f * themeLight));
        rt_->DrawLine(
            d2d_detail::MakePoint(r.panelRect.left + rad, r.panelRect.top + 0.9f * s),
            d2d_detail::MakePoint(r.panelRect.right - rad, r.panelRect.top + 0.9f * s),
            brush_.get(), 1.15f * s, nullptr);
        brush_->SetColor(d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.18f + 0.42f * themeLight));
        rt_->DrawLine(
            d2d_detail::MakePoint(r.panelRect.left + 0.9f * s, r.panelRect.top + rad),
            d2d_detail::MakePoint(r.panelRect.left + 0.9f * s, r.panelRect.bottom - rad),
            brush_.get(), 1.0f * s, nullptr);

        brush_->SetColor(d2d_detail::LerpColor(
            d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.22f),
            d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.72f),
            themeLight));
        rt_->DrawRoundedRectangle(&panel, brush_.get(), 1.0f * s, nullptr);

        auto textPrimary = [&]() {
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::HexColor(0xF8FAFC, 0.96f),
                d2d_detail::HexColor(0x0F172A, 0.96f),
                themeLight));
        };
        auto textMuted = [&]() {
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::HexColor(0xCBD5E1, 0.76f),
                d2d_detail::HexColor(0x475569, 0.88f),
                themeLight));
        };

        // --- Header (open typography, no desktop pill badge) ---
        {
            const std::wstring deskLabel = ed.originalDisplayName.empty() ? L"Desktop" : ed.originalDisplayName;
            textPrimary();
            D2D1_RECT_F hdrRc = d2d_detail::MakeRect(
                r.previewCardRect.left, r.panelRect.top + 8.0f * s,
                r.captureBtnRect.left - 12.0f * s, r.headerDividerY - 6.0f * s);
            const std::wstring hdrText = ed.isNewPresetMode
                ? L"New Setup   /   Preset"
                : (deskLabel + L"   /   Setup");
            rt_->DrawText(hdrText.c_str(), static_cast<UINT32>(hdrText.size()), fmtTitle_.get(),
                          &hdrRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);

            DrawEditorialBtn(r.captureBtnRect, s, themeLight, L"Capture Active", false,
                             isHov(EditorControlId::CaptureAll), ctaAccent, 2);

            DrawEditorialBtn(r.closeBtnRect, s, themeLight, L"", false,
                             isHov(EditorControlId::Close), ctaAccent, 2);
            D2D1_COLOR_F closeFg = d2d_detail::LerpColor(
                d2d_detail::HexColor(0xE2E8F0, 0.88f),
                d2d_detail::HexColor(0x1E293B, 0.86f),
                themeLight);
            DrawIconCloseX(0.5f * (r.closeBtnRect.left + r.closeBtnRect.right),
                           0.5f * (r.closeBtnRect.top + r.closeBtnRect.bottom), 4.2f * s, s, closeFg);
        }

        // --- Left Column: Pure Floating Wallpaper Preview (zero fake widgets, zero overlay capsule) ---
        {
            const float prRad = 6.0f * s;
            for (int ring = 2; ring >= 0; --ring) {
                const float ex = (2.0f + static_cast<float>(ring) * 3.0f) * s;
                D2D1_ROUNDED_RECT pSh = d2d_detail::MakeRoundedRect(
                    r.previewCardRect.left - ex * 0.2f, r.previewCardRect.top + 2.0f * s,
                    r.previewCardRect.right + ex * 0.2f, r.previewCardRect.bottom + ex,
                    prRad + ex * 0.12f, prRad + ex * 0.12f);
                brush_->SetColor(d2d_detail::MakeColor(0.0f, 0.0f, 0.0f, (0.14f - 0.035f * static_cast<float>(ring)) * (1.0f - 0.30f * themeLight)));
                rt_->FillRoundedRectangle(&pSh, brush_.get());
            }

            D2D1_ROUNDED_RECT prevRr = d2d_detail::MakeRoundedRect(
                r.previewCardRect.left, r.previewCardRect.top,
                r.previewCardRect.right, r.previewCardRect.bottom, prRad, prRad);
            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::HexColor(0x181C28, 0.82f),
                d2d_detail::HexColor(0xE2E6EE, 0.84f),
                themeLight));
            rt_->FillRoundedRectangle(&prevRr, brush_.get());

            std::wstring prevPath;
            if (ed.draft.wallpaperKind == WallpaperKind::Inherit) {
                prevPath = ed.isNewPresetMode ? std::wstring{} : ed.inheritPreviewPath;
            } else if (ed.draft.wallpaperKind == WallpaperKind::Lively) {
                if (!ed.draft.previewImagePath.empty()) {
                    prevPath = ed.draft.previewImagePath;
                }
            } else if (ed.draft.wallpaperKind == WallpaperKind::Static && !ed.draft.wallpaperTarget.empty()) {
                prevPath = ed.draft.wallpaperTarget;
            } else if (ed.draft.wallpaperKind == WallpaperKind::Slideshow) {
                if (!ed.slideshowCurrentPreviewPath.empty()) {
                    prevPath = ed.slideshowCurrentPreviewPath;
                } else if (!ed.draft.previewImagePath.empty()) {
                    prevPath = ed.draft.previewImagePath;
                }
            }
            bool drewPreview = false;
            if (!prevPath.empty()) {
                if (auto pEntry = GetOrLoadWallpaper(prevPath)) {
                    ID2D1Bitmap* pbmp = pEntry->sharp ? pEntry->sharp.get() : pEntry->blurred.get();
                    ID2D1BitmapBrush* pbrush = pEntry->sharpBrush ? pEntry->sharpBrush.get() : pEntry->blurredBrush.get();
                    DrawRoundedBitmapFill(pbmp, pbrush, prevRr, 0.99f);
                    drewPreview = (pbmp != nullptr);
                }
            }
            if (!drewPreview) {
                DrawIconPicture(
                    0.5f * (r.previewCardRect.left + r.previewCardRect.right),
                    0.5f * (r.previewCardRect.top + r.previewCardRect.bottom),
                    1.35f * s,
                    d2d_detail::HexColor(ctaAccent, 0.56f));
            }

            brush_->SetColor(d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.24f + 0.42f * themeLight));
            rt_->DrawLine(
                d2d_detail::MakePoint(r.previewCardRect.left + prRad, r.previewCardRect.top + 0.8f * s),
                d2d_detail::MakePoint(r.previewCardRect.right - prRad, r.previewCardRect.top + 0.8f * s),
                brush_.get(), 0.9f * s, nullptr);

            brush_->SetColor(d2d_detail::LerpColor(
                d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.20f),
                d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.65f),
                themeLight));
            rt_->DrawRoundedRectangle(&prevRr, brush_.get(), 0.95f * s, nullptr);

            // Quiet bare caption directly below artwork
            std::wstring cap;
            if (ed.draft.wallpaperKind == WallpaperKind::Lively) {
                cap = !ed.draft.livelyTitle.empty() ? (L"Lively  \x00B7  " + ed.draft.livelyTitle) : L"Lively Animated";
            } else if (ed.draft.wallpaperKind == WallpaperKind::Static) {
                size_t sl = ed.draft.wallpaperTarget.find_last_of(L"\\/");
                std::wstring fn = (sl == std::wstring::npos) ? ed.draft.wallpaperTarget : ed.draft.wallpaperTarget.substr(sl + 1);
                cap = fn.empty() ? L"Static Wallpaper" : (L"Static  \x00B7  " + fn);
            } else if (ed.draft.wallpaperKind == WallpaperKind::Slideshow) {
                const std::wstring srcLabel = IsLivelyLibrarySlideshowTarget(ed.draft.wallpaperTarget)
                    ? L"Lively Library"
                    : ExtractPathBaseNameW(ed.draft.wallpaperTarget);
                if (!ed.slideshowCurrentTitle.empty()) {
                    cap = L"Slideshow  \x00B7  " + ed.slideshowCurrentTitle;
                } else if (!srcLabel.empty()) {
                    cap = L"Slideshow  \x00B7  " + srcLabel;
                } else {
                    cap = L"Wallpaper Slideshow";
                }
            } else {
                cap = ed.isNewPresetMode ? L"No wallpaper override" : L"System Default Wallpaper";
            }
            textMuted();
            D2D1_RECT_F capRc = d2d_detail::MakeRect(
                r.previewCaptionRect.left, r.previewCaptionRect.top,
                r.previewCaptionRect.right, r.previewCaptionRect.bottom);
            rt_->DrawText(cap.c_str(), static_cast<UINT32>(cap.size()), fmtSmall_.get(),
                          &capRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
        }

        // --- Left Column: Open Underline Name Field ---
        {
            textMuted();
            D2D1_RECT_F lblRc = d2d_detail::MakeRect(
                r.nameInputRect.left, r.nameInputRect.top - 15.0f * s,
                r.nameInputRect.right, r.nameInputRect.top);
            rt_->DrawText(L"NAME", 4, fmtSmall_.get(), &lblRc, brush_.get(),
                          D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);

            const bool nameFocused = (ed.focusField == EditorFocusField::Name);
            const bool nameHov = isHov(EditorControlId::NameInput);
            if (nameHov && !nameFocused) {
                brush_->SetColor(d2d_detail::LerpColor(
                    d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.03f),
                    d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, 0.03f),
                    themeLight));
                D2D1_RECT_F hr = d2d_detail::MakeRect(r.nameInputRect.left, r.nameInputRect.top, r.nameInputRect.right, r.nameInputRect.bottom);
                rt_->FillRectangle(&hr, brush_.get());
            }

            std::wstring nameShown = ed.draft.customName + (nameFocused ? L"|" : L"");
            if (nameShown.empty()) {
                textMuted();
                nameShown = ed.isNewPresetMode ? L"Setup name..." : L"Desktop name...";
            } else {
                textPrimary();
            }
            D2D1_RECT_F nameTxtRc = d2d_detail::MakeRect(
                r.nameInputRect.left, r.nameInputRect.top,
                r.nameInputRect.right, r.nameInputRect.bottom - 2.0f * s);
            rt_->DrawText(nameShown.c_str(), static_cast<UINT32>(nameShown.size()), fmtLabel_.get(),
                          &nameTxtRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);

            brush_->SetColor(nameFocused
                ? d2d_detail::HexColor(ctaAccent, 0.96f)
                : d2d_detail::LerpColor(
                      d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, nameHov ? 0.30f : 0.14f),
                      d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, nameHov ? 0.28f : 0.15f),
                      themeLight));
            rt_->DrawLine(
                d2d_detail::MakePoint(r.nameInputRect.left, r.nameInputRect.bottom),
                d2d_detail::MakePoint(r.nameInputRect.right, r.nameInputRect.bottom),
                brush_.get(), nameFocused ? 1.8f * s : 1.0f * s, nullptr);
        }

        // --- Left Column: Persistent Saved Setups Shelf (apply to any desktop, survive desktop deletion) ---
        {
            textMuted();
            D2D1_RECT_F hdrRc = d2d_detail::MakeRect(
                r.previewCardRect.left, r.savePresetBtnRect.top,
                r.presetPrevBtn.left - 4.0f * s, r.savePresetBtnRect.bottom);
            rt_->DrawText(L"SAVED SETUPS", 12, fmtSmall_.get(), &hdrRc, brush_.get(),
                          D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);

            if (ed.savedPresets.size() > SetupEditorRects::kMaxPresetRows) {
                D2D1_COLOR_F arrFg = d2d_detail::LerpColor(
                    d2d_detail::HexColor(0xE2E8F0, 0.85f),
                    d2d_detail::HexColor(0x334155, 0.85f),
                    themeLight);
                DrawEditorialBtn(r.presetPrevBtn, s, themeLight, L"", false, isHov(EditorControlId::PresetPrev), ctaAccent, 2);
                DrawIconChevron(0.5f * (r.presetPrevBtn.left + r.presetPrevBtn.right),
                                0.5f * (r.presetPrevBtn.top + r.presetPrevBtn.bottom), 3.0f * s, s, false, arrFg);
                DrawEditorialBtn(r.presetNextBtn, s, themeLight, L"", false, isHov(EditorControlId::PresetNext), ctaAccent, 2);
                DrawIconChevron(0.5f * (r.presetNextBtn.left + r.presetNextBtn.right),
                                0.5f * (r.presetNextBtn.top + r.presetNextBtn.bottom), 3.0f * s, s, true, arrFg);
            }

            DrawEditorialBtn(r.savePresetBtnRect, s, themeLight, L"+ Save", false,
                             isHov(EditorControlId::SavePreset), ctaAccent, 0);

            if (ed.savedPresets.empty()) {
                textMuted();
                D2D1_RECT_F emptyRc = d2d_detail::MakeRect(
                    r.presetsAreaRect.left, r.presetsAreaRect.top + 6.0f * s,
                    r.presetsAreaRect.right, r.presetsAreaRect.bottom);
                const wchar_t* msg = L"Save this setup to apply it to any desktop later.";
                rt_->DrawText(msg, static_cast<UINT32>(wcslen(msg)), fmtSmallWrap_.get(),
                              &emptyRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
            } else {
                for (size_t i = 0; i < SetupEditorRects::kMaxPresetRows; ++i) {
                    const size_t idx = static_cast<size_t>(std::max(0, ed.presetPageOffset)) + i;
                    if (idx >= ed.savedPresets.size()) break;
                    const auto& preset = ed.savedPresets[idx];
                    const FloatRect& rr = r.presetRowRects[i];
                    const FloatRect& dr = r.presetDeleteRects[i];
                    const EditorControlId rowId = static_cast<EditorControlId>(
                        static_cast<int>(EditorControlId::PresetItem0) + static_cast<int>(i));
                    const EditorControlId delId = static_cast<EditorControlId>(
                        static_cast<int>(EditorControlId::PresetDelete0) + static_cast<int>(i));
                    const bool rowHov = isHov(rowId) || isHov(delId);
                    const bool delHov = isHov(delId);
                    const bool isSel = (!ed.activePresetId.empty() && ed.activePresetId == preset.presetId);

                    if (isSel || rowHov) {
                        D2D1_RECT_F bg = d2d_detail::MakeRect(rr.left, rr.top, rr.right, rr.bottom);
                        brush_->SetColor(isSel
                            ? d2d_detail::HexColor(ctaAccent, themeLight >= 0.5f ? 0.11f : 0.16f)
                            : d2d_detail::LerpColor(
                                  d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.05f),
                                  d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, 0.05f),
                                  themeLight));
                        rt_->FillRectangle(&bg, brush_.get());
                    }
                    if (isSel) {
                        brush_->SetColor(d2d_detail::HexColor(ctaAccent, 0.96f));
                        rt_->DrawLine(d2d_detail::MakePoint(rr.left, rr.top + 3.0f * s),
                                      d2d_detail::MakePoint(rr.left, rr.bottom - 3.0f * s),
                                      brush_.get(), 2.2f * s, nullptr);
                    }

                    // Bottom hairline between preset rows
                    brush_->SetColor(ruleCol);
                    rt_->DrawLine(d2d_detail::MakePoint(rr.left, rr.bottom),
                                  d2d_detail::MakePoint(rr.right, rr.bottom),
                                  brush_.get(), 0.8f * s, nullptr);

                    // Accent swatch dot (subtle preset signature)
                    const float dotCx = rr.left + 10.0f * s;
                    const float dotCy = 0.5f * (rr.top + rr.bottom);
                    D2D1_ELLIPSE dot{d2d_detail::MakePoint(dotCx, dotCy), 3.0f * s, 3.0f * s};
                    if (!preset.accentHex.empty()) {
                        brush_->SetColor(d2d_detail::HexColor(HexToRgbU32(preset.accentHex), 0.95f));
                        rt_->FillEllipse(&dot, brush_.get());
                    } else {
                        brush_->SetColor(d2d_detail::LerpColor(
                            d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.30f),
                            d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, 0.28f),
                            themeLight));
                        rt_->DrawEllipse(&dot, brush_.get(), 1.0f * s, nullptr);
                    }

                    if (isSel) textPrimary(); else {
                        brush_->SetColor(d2d_detail::LerpColor(
                            d2d_detail::HexColor(0xE2E8F0, 0.92f),
                            d2d_detail::HexColor(0x1E293B, 0.90f),
                            themeLight));
                    }
                    D2D1_RECT_F pNameRc = d2d_detail::MakeRect(
                        rr.left + 20.0f * s, rr.top,
                        dr.left - 42.0f * s, rr.bottom);
                    rt_->DrawText(preset.name.c_str(), static_cast<UINT32>(preset.name.size()), fmtSmall_.get(),
                                  &pNameRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);

                    const wchar_t* tag = L"Default";
                    if (preset.wallpaperKind == WallpaperKind::Lively) tag = L"Lively";
                    else if (preset.wallpaperKind == WallpaperKind::Static) tag = L"Static";
                    else if (preset.wallpaperKind == WallpaperKind::Slideshow) tag = L"Slideshow";
                    textMuted();
                    fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                    D2D1_RECT_F tagRc = d2d_detail::MakeRect(dr.left - 44.0f * s, rr.top, dr.left - 2.0f * s, rr.bottom);
                    rt_->DrawText(tag, static_cast<UINT32>(wcslen(tag)), fmtSmall_.get(),
                                  &tagRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
                    fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);

                    D2D1_COLOR_F delCol = delHov
                        ? d2d_detail::HexColor(0xEF4444, 0.96f)
                        : d2d_detail::LerpColor(
                              d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, rowHov ? 0.55f : 0.28f),
                              d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, rowHov ? 0.55f : 0.28f),
                              themeLight);
                    DrawIconCloseX(0.5f * (dr.left + dr.right), 0.5f * (dr.top + dr.bottom), 3.1f * s, s * 0.85f, delCol);
                }
            }
        }

        // --- Right Section 1: Wallpaper (Unboxed + Underline Tabs) ---
        {
            textPrimary();
            D2D1_RECT_F titleRc = d2d_detail::MakeRect(
                r.wpSectionRect.left, r.wpSectionRect.top,
                r.wpBrowseBtn.left - 8.0f * s, r.wpBrowseBtn.bottom);
            rt_->DrawText(L"Wallpaper", 9, fmtLabel_.get(), &titleRc, brush_.get(),
                          D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);

            const wchar_t* browseLabel = (ed.draft.wallpaperKind == WallpaperKind::Slideshow) ? L"Folder..." : L"Browse...";
            DrawEditorialBtn(r.wpBrowseBtn, s, themeLight, browseLabel, false, isHov(EditorControlId::WpBrowse), ctaAccent, 2);

            brush_->SetColor(ruleCol);
            rt_->DrawLine(d2d_detail::MakePoint(r.wpSectionRect.left, r.wpTabsRuleY),
                          d2d_detail::MakePoint(r.wpSectionRect.right, r.wpTabsRuleY), brush_.get(), 1.0f * s, nullptr);

            DrawUnderlineTab(r.wpInheritBtn, s, themeLight, L"Default",
                             ed.draft.wallpaperKind == WallpaperKind::Inherit,
                             isHov(EditorControlId::WpInherit), ctaAccent);
            DrawUnderlineTab(r.wpLivelyBtn, s, themeLight, L"Lively",
                             ed.draft.wallpaperKind == WallpaperKind::Lively,
                             isHov(EditorControlId::WpLively), ctaAccent);
            DrawUnderlineTab(r.wpStaticBtn, s, themeLight, L"Static",
                             ed.draft.wallpaperKind == WallpaperKind::Static,
                             isHov(EditorControlId::WpStatic), ctaAccent);
            DrawUnderlineTab(r.wpSlideshowBtn, s, themeLight, L"Slideshow",
                             ed.draft.wallpaperKind == WallpaperKind::Slideshow,
                             isHov(EditorControlId::WpSlideshow), ctaAccent);

            if (ed.draft.wallpaperKind == WallpaperKind::Lively && !ed.livelyLibrary.empty()) {
                DrawEditorialBtn(r.livelyPrevBtn, s, themeLight, L"", false, isHov(EditorControlId::LivelyPrev), ctaAccent, 2);
                D2D1_COLOR_F arrFg = d2d_detail::LerpColor(d2d_detail::HexColor(0xE2E8F0, 0.86f), d2d_detail::HexColor(0x334155, 0.86f), themeLight);
                DrawIconChevron(0.5f * (r.livelyPrevBtn.left + r.livelyPrevBtn.right),
                                0.5f * (r.livelyPrevBtn.top + r.livelyPrevBtn.bottom), 3.8f * s, s, false, arrFg);

                DrawEditorialBtn(r.livelyNextBtn, s, themeLight, L"", false, isHov(EditorControlId::LivelyNext), ctaAccent, 2);
                DrawIconChevron(0.5f * (r.livelyNextBtn.left + r.livelyNextBtn.right),
                                0.5f * (r.livelyNextBtn.top + r.livelyNextBtn.bottom), 3.8f * s, s, true, arrFg);

                for (size_t i = 0; i < SetupEditorRects::kMaxLivelyTiles; ++i) {
                    const size_t idx = static_cast<size_t>(std::max(0, ed.livelyPageOffset)) + i;
                    if (idx >= ed.livelyLibrary.size()) break;
                    const auto& item = ed.livelyLibrary[idx];
                    const FloatRect& tr = r.livelyTileRects[i];
                    const bool selected =
                        !ed.draft.wallpaperTarget.empty() &&
                        (NormalizePathForCompareW(ed.draft.wallpaperTarget) ==
                         NormalizePathForCompareW(item.targetPath));
                    const EditorControlId tileId = static_cast<EditorControlId>(
                        static_cast<int>(EditorControlId::LivelyTile0) + static_cast<int>(i));
                    const bool hovered = isHov(tileId);

                    D2D1_ROUNDED_RECT tileRr = d2d_detail::MakeRoundedRect(tr.left, tr.top, tr.right, tr.bottom, 4.0f * s, 4.0f * s);
                    brush_->SetColor(d2d_detail::LerpColor(
                        d2d_detail::HexColor(0x181B24, 0.96f),
                        d2d_detail::HexColor(0xE2E8F0, 0.96f),
                        themeLight));
                    rt_->FillRoundedRectangle(&tileRr, brush_.get());

                    bool drewThumb = false;
                    if (!item.thumbnailPath.empty()) {
                        if (auto thumb = GetOrLoadWallpaper(item.thumbnailPath)) {
                            ID2D1Bitmap* tbmp = thumb->sharp ? thumb->sharp.get() : thumb->blurred.get();
                            ID2D1BitmapBrush* tbrush = thumb->sharpBrush ? thumb->sharpBrush.get() : thumb->blurredBrush.get();
                            DrawRoundedBitmapFill(tbmp, tbrush, tileRr, 0.98f);
                            drewThumb = true;
                        }
                    }
                    if (!drewThumb) {
                        DrawIconPicture(
                            0.5f * (tr.left + tr.right),
                            0.5f * (tr.top + tr.bottom) - 6.0f * s,
                            s * 1.1f,
                            d2d_detail::HexColor(ctaAccent, 0.55f));
                    }

                    D2D1_ROUNDED_RECT capRr = d2d_detail::MakeRoundedRect(
                        tr.left + 1.0f, tr.bottom - 22.0f * s, tr.right - 1.0f, tr.bottom - 1.0f, 3.0f * s, 3.0f * s);
                    FillLinearGradientRoundedRect(
                        capRr, d2d_detail::MakeColor(0.03f, 0.05f, 0.10f, 0.08f), d2d_detail::MakeColor(0.03f, 0.05f, 0.10f, 0.84f));

                    brush_->SetColor(selected
                        ? d2d_detail::HexColor(ctaAccent, 0.98f)
                        : d2d_detail::LerpColor(
                              d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, hovered ? 0.42f : 0.14f),
                              d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, hovered ? 0.34f : 0.14f),
                              themeLight));
                    rt_->DrawRoundedRectangle(&tileRr, brush_.get(), selected ? 2.0f * s : (hovered ? 1.3f * s : 0.85f * s), nullptr);

                    brush_->SetColor(d2d_detail::HexColor(0xF8FAFC, 0.96f));
                    fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    D2D1_RECT_F tLblRc = d2d_detail::MakeRect(
                        tr.left + 6.0f * s, tr.bottom - 20.0f * s, tr.right - 6.0f * s, tr.bottom - 2.0f * s);
                    rt_->DrawText(item.title.c_str(), static_cast<UINT32>(item.title.size()), fmtSmall_.get(),
                                  &tLblRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
                    fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                }
            } else if (ed.draft.wallpaperKind == WallpaperKind::Slideshow) {
                const bool useLivelyLib = IsLivelyLibrarySlideshowTarget(ed.draft.wallpaperTarget);
                const std::wstring folderLabel = useLivelyLib
                    ? L"Lively Library"
                    : ExtractPathBaseNameW(ed.draft.wallpaperTarget);
                std::wstring infoLine;
                if (ed.slideshowItemCount > 0) {
                    infoLine = (useLivelyLib ? L"Source: Lively Library  \x00B7  " : (L"Folder: " + folderLabel + L"  \x00B7  ")) +
                               std::to_wstring(ed.slideshowItemCount) +
                               (ed.slideshowItemCount == 1 ? L" wallpaper" : L" wallpapers") +
                               L"  \x00B7  " + std::to_wstring(state.prefs.slideshowIntervalSec) + L"s";
                } else {
                    infoLine = useLivelyLib
                        ? L"Source: Lively Library (no wallpapers found yet)"
                        : (L"Folder \"" + folderLabel + L"\" has no supported images or videos.");
                }
                textMuted();
                D2D1_RECT_F infoRc = d2d_detail::MakeRect(
                    r.wpGalleryRect.left, r.wpGalleryRect.top + 4.0f * s,
                    r.wpGalleryRect.right, r.slideshowLivelyBtn.top - 6.0f * s);
                rt_->DrawText(infoLine.c_str(), static_cast<UINT32>(infoLine.size()), fmtSmallWrap_.get(),
                              &infoRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);

                DrawEditorialBtn(r.slideshowLivelyBtn, s, themeLight, L"Lively Library",
                                 useLivelyLib, isHov(EditorControlId::SlideshowUseLively), ctaAccent, useLivelyLib ? 0 : 2);
                DrawEditorialBtn(r.slideshowFolderBtn, s, themeLight, L"Choose Folder...",
                                 !useLivelyLib, isHov(EditorControlId::SlideshowPickFolder), ctaAccent, !useLivelyLib ? 0 : 2);
                DrawEditorialBtn(r.slideshowNextBtn, s, themeLight, L"Next Slide",
                                 false, isHov(EditorControlId::SlideshowNext), ctaAccent, 2);
            } else {
                const bool galHov = isHov(EditorControlId::WpBrowse) && (ed.draft.wallpaperKind != WallpaperKind::Inherit);
                float txtL = r.wpGalleryRect.left;
                std::wstring msg;
                if (ed.draft.wallpaperKind == WallpaperKind::Static) {
                    if (!ed.draft.wallpaperTarget.empty()) {
                        if (auto stat = GetOrLoadWallpaper(ed.draft.wallpaperTarget)) {
                            ID2D1Bitmap* sbmp = stat->sharp ? stat->sharp.get() : stat->blurred.get();
                            ID2D1BitmapBrush* sbrush = stat->sharpBrush ? stat->sharpBrush.get() : stat->blurredBrush.get();
                            D2D1_ROUNDED_RECT pr = d2d_detail::MakeRoundedRect(
                                r.wpGalleryRect.left, r.wpGalleryRect.top + 4.0f * s,
                                r.wpGalleryRect.left + 132.0f * s, r.wpGalleryRect.bottom - 4.0f * s, 4.0f * s, 4.0f * s);
                            DrawRoundedBitmapFill(sbmp, sbrush, pr, 0.98f);
                            txtL = pr.rect.right + 14.0f * s;
                        }
                        msg = ed.draft.wallpaperTarget;
                    } else {
                        msg = L"Choose a static image via Browse... or click here to pick a file.";
                    }
                } else if (ed.draft.wallpaperKind == WallpaperKind::Lively) {
                    msg = !ed.draft.wallpaperTarget.empty()
                        ? (L"Lively source: " + ed.draft.wallpaperTarget)
                        : L"Click Browse... to select any .mp4, .gif, or .html wallpaper.";
                } else {
                    msg = L"Leaves this desktop's Windows wallpaper untouched.";
                }
                if (galHov) textPrimary(); else textMuted();
                D2D1_RECT_F txtRc = d2d_detail::MakeRect(
                    txtL, r.wpGalleryRect.top + 8.0f * s,
                    r.wpGalleryRect.right, r.wpGalleryRect.bottom - 6.0f * s);
                rt_->DrawText(msg.c_str(), static_cast<UINT32>(msg.size()), fmtSmallWrap_.get(),
                              &txtRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
            }
        }

        // --- Right Section 2: Rainmeter Widgets (Unboxed + Underline Tabs) ---
        {
            textPrimary();
            D2D1_RECT_F titleRc = d2d_detail::MakeRect(
                r.rmSectionRect.left, r.rmSectionRect.top,
                r.rmCaptureBtn.left - 8.0f * s, r.rmCaptureBtn.bottom);
            rt_->DrawText(L"Widgets", 7, fmtLabel_.get(), &titleRc, brush_.get(),
                          D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);

            DrawEditorialBtn(r.rmCaptureBtn, s, themeLight, L"Snapshot", false, isHov(EditorControlId::RmCapture), ctaAccent, 2);
            DrawEditorialBtn(r.rmManageBtn, s, themeLight, L"Rainmeter", false, isHov(EditorControlId::RmManage), ctaAccent, 2);

            brush_->SetColor(ruleCol);
            rt_->DrawLine(d2d_detail::MakePoint(r.rmSectionRect.left, r.rmTabsRuleY),
                          d2d_detail::MakePoint(r.rmSectionRect.right, r.rmTabsRuleY), brush_.get(), 1.0f * s, nullptr);

            DrawUnderlineTab(r.rmInheritBtn, s, themeLight, L"Keep Current",
                             ed.draft.rainmeterMode == RainmeterMode::Inherit,
                             isHov(EditorControlId::RmInherit), ctaAccent);
            DrawUnderlineTab(r.rmLayoutBtn, s, themeLight, L"Saved Layout",
                             ed.draft.rainmeterMode == RainmeterMode::Layout,
                             isHov(EditorControlId::RmLayout), ctaAccent);
            DrawUnderlineTab(r.rmClearBtn, s, themeLight, L"Hide All",
                             ed.draft.rainmeterMode == RainmeterMode::Clear,
                             isHov(EditorControlId::RmClear), ctaAccent);

            if (ed.draft.rainmeterMode == RainmeterMode::Layout) {
                DrawEditorialBtn(r.layoutPrevBtn, s, themeLight, L"", false, isHov(EditorControlId::LayoutPrev), ctaAccent, 2);
                D2D1_COLOR_F arrFg = d2d_detail::LerpColor(d2d_detail::HexColor(0xE2E8F0, 0.86f), d2d_detail::HexColor(0x334155, 0.86f), themeLight);
                DrawIconChevron(0.5f * (r.layoutPrevBtn.left + r.layoutPrevBtn.right),
                                0.5f * (r.layoutPrevBtn.top + r.layoutPrevBtn.bottom), 3.4f * s, s, false, arrFg);

                DrawEditorialBtn(r.layoutNextBtn, s, themeLight, L"", false, isHov(EditorControlId::LayoutNext), ctaAccent, 2);
                DrawIconChevron(0.5f * (r.layoutNextBtn.left + r.layoutNextBtn.right),
                                0.5f * (r.layoutNextBtn.top + r.layoutNextBtn.bottom), 3.4f * s, s, true, arrFg);

                if (ed.rainmeterLayouts.empty()) {
                    textMuted();
                    const wchar_t* noLay = L"No layouts saved yet — click Snapshot above to capture active skins.";
                    D2D1_RECT_F nlRc = d2d_detail::MakeRect(
                        r.layoutChipRects[0].left, r.rmGalleryRect.top,
                        r.layoutChipRects.back().right, r.rmGalleryRect.bottom);
                    rt_->DrawText(noLay, static_cast<UINT32>(wcslen(noLay)), fmtSmall_.get(),
                                  &nlRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
                } else {
                    for (size_t i = 0; i < SetupEditorRects::kMaxLayoutChips; ++i) {
                        const size_t idx = static_cast<size_t>(std::max(0, ed.layoutPageOffset)) + i;
                        if (idx >= ed.rainmeterLayouts.size()) break;
                        const auto& lay = ed.rainmeterLayouts[idx];
                        const bool sel = (ed.draft.rainmeterLayout == lay.name);
                        const EditorControlId chipId = static_cast<EditorControlId>(
                            static_cast<int>(EditorControlId::LayoutChip0) + static_cast<int>(i));
                        std::wstring chipTxt = lay.name + L" (" + std::to_wstring(lay.activeSkinCount) + L")";
                        DrawEditorialBtn(r.layoutChipRects[i], s, themeLight, chipTxt, sel, isHov(chipId), ctaAccent, 0);
                    }
                }
            } else {
                const wchar_t* rmHint = (ed.draft.rainmeterMode == RainmeterMode::Clear)
                    ? L"Unloads active Rainmeter skins when entering this desktop."
                    : L"Keeps running widgets active and applies Accent color if chosen.";
                textMuted();
                D2D1_RECT_F rmHintRc = d2d_detail::MakeRect(
                    r.rmGalleryRect.left, r.rmGalleryRect.top,
                    r.rmGalleryRect.right, r.rmGalleryRect.bottom);
                rt_->DrawText(rmHint, static_cast<UINT32>(wcslen(rmHint)), fmtSmall_.get(),
                              &rmHintRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
            }
        }

        // --- Right Section 3: Accent (Unboxed Swatches + Underline Hex) ---
        {
            textPrimary();
            D2D1_RECT_F titleRc = d2d_detail::MakeRect(
                r.accentSectionRect.left, r.accentSectionRect.top,
                r.hexInputRect.left - 8.0f * s, r.accentSectionRect.top + 22.0f * s);
            rt_->DrawText(L"Accent", 6, fmtLabel_.get(), &titleRc, brush_.get(),
                          D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);

            std::wstring modeTag = ed.draft.accentHex.empty()
                ? L"Default"
                : (ed.draft.accentHex == U32RgbToHex(ed.autoWallpaperAccentRgb) ? L"Wallpaper Auto" : ed.draft.accentHex);
            textMuted();
            fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
            D2D1_RECT_F tagRc = d2d_detail::MakeRect(
                r.hexInputRect.left - 20.0f * s, r.accentSectionRect.top,
                r.hexInputRect.right, r.accentSectionRect.top + 22.0f * s);
            rt_->DrawText(modeTag.c_str(), static_cast<UINT32>(modeTag.size()), fmtSmall_.get(),
                          &tagRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
            fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);

            for (size_t i = 0; i < SetupEditorRects::kSwatchCount; ++i) {
                const FloatRect& sr = r.swatchRects[i];
                const float cx = 0.5f * (sr.left + sr.right);
                const float cy = 0.5f * (sr.top + sr.bottom);
                const EditorControlId swId = static_cast<EditorControlId>(
                    static_cast<int>(EditorControlId::Swatch0) + static_cast<int>(i));
                const bool hovered = isHov(swId);
                const float swR = 0.5f * std::min(sr.width(), sr.height()) - (hovered ? 1.5f : 2.5f) * s;
                D2D1_ELLIPSE ell{d2d_detail::MakePoint(cx, cy), swR, swR};

                bool isSelected = false;
                if (i == 0) {
                    isSelected = ed.draft.accentHex.empty();
                    brush_->SetColor(d2d_detail::LerpColor(
                        d2d_detail::HexColor(0x272934, 0.94f),
                        d2d_detail::HexColor(0xE2E8F0, 0.96f),
                        themeLight));
                    rt_->FillEllipse(&ell, brush_.get());
                    brush_->SetColor(d2d_detail::HexColor(0xEF4444, 0.88f));
                    rt_->DrawLine(
                        d2d_detail::MakePoint(cx - 0.50f * swR, cy + 0.50f * swR),
                        d2d_detail::MakePoint(cx + 0.50f * swR, cy - 0.50f * swR),
                        brush_.get(), 1.4f * s, nullptr);
                } else {
                    const std::uint32_t rgb = (i == 1)
                        ? ed.autoWallpaperAccentRgb
                        : kCuratedAccentPalette[i - 2];
                    const std::wstring hex = U32RgbToHex(rgb);
                    isSelected = (ed.draft.accentHex == hex);
                    brush_->SetColor(d2d_detail::HexColor(rgb, 0.98f));
                    rt_->FillEllipse(&ell, brush_.get());
                    if (rgb == 0xF8FAFCu) {
                        brush_->SetColor(d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, 0.18f));
                        rt_->DrawEllipse(&ell, brush_.get(), 0.9f * s, nullptr);
                    }
                    if (isSelected) {
                        DrawIconCheck(cx, cy, 3.6f * s, s,
                                      IsLightRgb(rgb) ? d2d_detail::HexColor(0x0F172A, 0.96f) : d2d_detail::HexColor(0xFFFFFF, 0.98f));
                    } else if (i == 1) {
                        D2D1_ELLIPSE inner{d2d_detail::MakePoint(cx, cy), 2.6f * s, 2.6f * s};
                        brush_->SetColor(IsLightRgb(rgb) ? d2d_detail::HexColor(0x0F172A, 0.85f) : d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, 0.92f));
                        rt_->FillEllipse(&inner, brush_.get());
                    }
                }
                if (isSelected || hovered) {
                    D2D1_ELLIPSE ring{d2d_detail::MakePoint(cx, cy), swR + 2.3f * s, swR + 2.3f * s};
                    brush_->SetColor(d2d_detail::LerpColor(
                        d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, isSelected ? 0.95f : 0.45f),
                        d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, isSelected ? 0.88f : 0.42f),
                        themeLight));
                    rt_->DrawEllipse(&ring, brush_.get(), isSelected ? 1.6f * s : 1.0f * s, nullptr);
                }
            }

            {
                const bool hexFocused = (ed.focusField == EditorFocusField::HexColor);
                const bool hexHov = isHov(EditorControlId::HexInput);

                const float dotCx = r.hexInputRect.left + 8.0f * s;
                const float dotCy = 0.5f * (r.hexInputRect.top + r.hexInputRect.bottom);
                D2D1_ELLIPSE cDot{d2d_detail::MakePoint(dotCx, dotCy), 3.6f * s, 3.6f * s};
                brush_->SetColor(!ed.draft.accentHex.empty()
                    ? d2d_detail::HexColor(HexToRgbU32(ed.draft.accentHex), 0.96f)
                    : d2d_detail::HexColor(0x94A3B8, 0.45f));
                rt_->FillEllipse(&cDot, brush_.get());

                std::wstring hexText = (ed.hexInputBuffer.empty() ? std::wstring(L"#RRGGBB") : ed.hexInputBuffer) +
                                       (hexFocused ? L"|" : L"");
                if (ed.hexInputBuffer.empty() && !hexFocused) textMuted(); else textPrimary();
                fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                D2D1_RECT_F hexTxtRc = d2d_detail::MakeRect(
                    r.hexInputRect.left + 14.0f * s, r.hexInputRect.top,
                    r.hexInputRect.right, r.hexInputRect.bottom - 2.0f * s);
                rt_->DrawText(hexText.c_str(), static_cast<UINT32>(hexText.size()), fmtSmall_.get(),
                              &hexTxtRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
                fmtSmall_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);

                brush_->SetColor(hexFocused
                    ? d2d_detail::HexColor(ctaAccent, 0.96f)
                    : d2d_detail::LerpColor(
                          d2d_detail::MakeColor(1.0f, 1.0f, 1.0f, hexHov ? 0.30f : 0.14f),
                          d2d_detail::MakeColor(0.06f, 0.09f, 0.16f, hexHov ? 0.28f : 0.15f),
                          themeLight));
                rt_->DrawLine(
                    d2d_detail::MakePoint(r.hexInputRect.left, r.hexInputRect.bottom),
                    d2d_detail::MakePoint(r.hexInputRect.right, r.hexInputRect.bottom),
                    brush_.get(), hexFocused ? 1.8f * s : 1.0f * s, nullptr);
            }
        }

        // --- Footer Actions ---
        const bool showDeleteDesktop = (!ed.isNewPresetMode && state.desktops.size() > 1);
        if (showDeleteDesktop) {
            DrawEditorialBtn(r.deleteBtnRect, s, themeLight, L"Delete Desktop", false,
                             isHov(EditorControlId::Delete), 0xEF4444u, 3);
        }
        if (!ed.statusNotice.empty()) {
            brush_->SetColor(d2d_detail::HexColor(ctaAccent, 0.94f));
            D2D1_RECT_F nRc = d2d_detail::MakeRect(
                showDeleteDesktop ? r.statusNoticeRect.left : r.deleteBtnRect.left,
                r.statusNoticeRect.top,
                r.statusNoticeRect.right,
                r.statusNoticeRect.bottom);
            rt_->DrawText(ed.statusNotice.c_str(), static_cast<UINT32>(ed.statusNotice.size()), fmtSmall_.get(),
                          &nRc, brush_.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
        }

        DrawEditorialBtn(r.saveAsNewBtnRect, s, themeLight,
                         ed.isNewPresetMode ? L"To New Desktop" : L"Save as New",
                         false, isHov(EditorControlId::SaveAsNew), ctaAccent, 0);
        DrawEditorialBtn(r.cancelBtnRect, s, themeLight, L"Cancel", false,
                         isHov(EditorControlId::Cancel), ctaAccent, 2);
        DrawEditorialBtn(r.applyBtnRect, s, themeLight,
                         ed.isNewPresetMode ? L"Save Setup" : L"Apply Setup",
                         true, isHov(EditorControlId::Apply), ctaAccent, 1);
    }

    static constexpr UINT kShadowTexW = 370;
    static constexpr UINT kShadowTexH = 390;
    static constexpr float kShadowMargin = 64.0f;
    static constexpr float kShadowCanonH = 260.0f;
    static constexpr float kShadowCanonW = 260.0f * 0.66f;
    static constexpr float kShadowCanonSkew = 260.0f * 0.267f;

    ComPtr<ID2D1Factory> d2dFactory_;
    ComPtr<IDWriteFactory> dwriteFactory_;
    ComPtr<IWICImagingFactory> wicFactory_;
    ComPtr<ID2D1HwndRenderTarget> rt_;
    ComPtr<ID2D1SolidColorBrush> brush_;
    ComPtr<ID2D1Bitmap> shadowBmp_;
    ComPtr<IDWriteTextFormat> fmtWinRow_;
    ComPtr<IDWriteTextFormat> fmtLabel_;
    ComPtr<IDWriteTextFormat> fmtSmall_;
    ComPtr<IDWriteTextFormat> fmtSmallWrap_;
    ComPtr<IDWriteTextFormat> fmtTitle_;
    std::unordered_map<std::wstring, CachedWallpaperEntry> wallpaperCache_;
    std::unordered_map<std::wstring, std::chrono::steady_clock::time_point> failedWallpaperDecodeUntil_;
    std::uint64_t cacheUseSeq_ = 0;
    std::unordered_map<std::uintptr_t, ComPtr<ID2D1Bitmap>> iconCache_;
    std::unordered_map<std::uintptr_t, std::chrono::steady_clock::time_point> failedIconUntil_;
    std::unordered_map<std::uintptr_t, CachedWindowPreview> windowPreviewCache_;
    std::unordered_map<std::uintptr_t, std::chrono::steady_clock::time_point> failedWindowPreviewUntil_;
    float cachedScale_ = 0.0f;
    bool hwndCacheReady_ = false;
    bool skipNewWindowCaptures_ = false;
    bool pendingWindowPreview_ = false;
    int captureBudgetRemaining_ = 1;
    bool fallbackCached_ = false;
    float fallbackLuma_ = 0.85f;
    D2D1_COLOR_F fallbackBgColor_{};
};

}  // namespace al

// ---------------------------------------------------------------------------
// Bundled from src/platform/al_app_host.hpp
// ---------------------------------------------------------------------------
namespace al {

struct AppLaunchOptions {
    bool showImmediately = false;
    bool showTrayIcon = true;
    std::wstring hotkeySpec = L"Ctrl+Alt+Space";
    OverlayPreferences prefs{};
};


class AppHost {
public:
    static constexpr int kHotkeyId = 0x414C;  // 'AL'
    static constexpr UINT kTrayCallbackMsg = WM_APP + 10;
    static constexpr UINT kVdChangedMsg = WM_APP + 11;
    static constexpr UINT kExternalShutdownMsg = WM_APP + 21;
    static constexpr UINT kReloadSettingsMsg = WM_APP + 22;
    static constexpr UINT kMediaImportDoneMsg = WM_APP + 23;
    static constexpr UINT kStillCacheDoneMsg = WM_APP + 24;
    static constexpr UINT_PTR kAnimTimerId = 1;
    static constexpr UINT_PTR kStartupSyncTimerId = 2;
    static constexpr UINT_PTR kSlideshowTimerId = 3;
    static constexpr UINT_PTR kRainmeterManageTimerId = 4;
    static constexpr UINT kAnimIntervalMs = 8;
    static constexpr UINT kTrayIconId = 101;
    static constexpr UINT kMenuOpenId = 2001;
    static constexpr UINT kMenuNextSlideId = 2005;

    ~AppHost() { Cleanup(); }

    using LiveSettingsCallback = std::function<void(
        std::wstring& outHotkeySpec,
        bool& outShowTrayIcon,
        OverlayPreferences& outPrefs)>;
    using WindowHandleCallback = std::function<void(HWND)>;
    using SettingsGenerationCallback = std::function<std::uint64_t()>;
    using StopRequestedCallback = std::function<bool()>;

    void SetLiveSettingsCallback(LiveSettingsCallback cb) { liveSettingsCb_ = std::move(cb); }
    void SetWindowHandleCallback(WindowHandleCallback cb) { windowHandleCb_ = std::move(cb); }
    void SetSettingsGenerationTracker(SettingsGenerationCallback cb, std::uint64_t initialGen) {
        settingsGenCb_ = std::move(cb);
        initialSettingsGen_ = initialGen;
    }
    void SetStopRequestedCallback(StopRequestedCallback cb) { stopRequestedCb_ = std::move(cb); }


    int Run(HINSTANCE hInst, const AppLaunchOptions& opts) {
        hInst_ = hInst;
        launchOpts_ = opts;
        launchOpts_.prefs = launchOpts_.prefs.Clamped();
        state_.prefs = launchOpts_.prefs;
        animator_.SetSpeedScale(state_.prefs.AnimationSpeedScale());
        if (stopRequestedCb_ && stopRequestedCb_()) {
            return 0;
        }

        parsedHotkey_ = ParseHotkeyString(opts.hotkeySpec);
        state_.metrics.osBuildString = QueryOsBuildDetails().Summary();

        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = &AppHost::StaticWndProc;
        wc.hInstance = hInst_;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
        wc.lpszClassName = kWindowClass;
        if (!RegisterClassExW(&wc)) {
            logger_.Write(L"ERROR", L"RegisterClassExW failed");
            Cleanup();
            return 1;
        }
        classRegistered_ = true;

        hwnd_ = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED,
            kWindowClass,
            L"SceneDeck",
            WS_POPUP,
            0, 0, 640, 480,
            nullptr, nullptr, hInst_, this);
        if (!hwnd_) {
            logger_.Write(L"ERROR", L"CreateWindowExW failed");
            Cleanup();
            if (classRegistered_ && hInst_) {
                UnregisterClassW(kWindowClass, hInst_);
                classRegistered_ = false;
            }
            return 1;
        }
        SetLayeredWindowAttributes(hwnd_, 0, 0, LWA_ALPHA);
        if (windowHandleCb_) {
            windowHandleCb_(hwnd_);
        }

        taskbarCreatedMsg_ = RegisterWindowMessageW(L"TaskbarCreated");

        setupEnv_ = DiscoverSetupEnvironment();
        profileStore_.SetPath(setupEnv_.profilesIniPath);
        profileStore_.Load();
        {
            std::wstring loadMsg =
                L"Loaded " + std::to_wstring(profileStore_.ProfileCount()) +
                L" desktop profile(s), " + std::to_wstring(profileStore_.PresetCount()) +
                L" saved setup(s) from " + ParentDirW(setupEnv_.profilesIniPath);
            if (!profileStore_.MigratedFromDir().empty()) {
                loadMsg += L" (migrated from " + profileStore_.MigratedFromDir() + L")";
            }
            logger_.Write(L"INFO", loadMsg);
            if (!setupEnv_.rainmeterExePath.empty()) {
                logger_.Write(L"INFO", L"Rainmeter detected: " + setupEnv_.rainmeterExePath);
            }
            if (!setupEnv_.livelyCuPath.empty() || !setupEnv_.livelyExePath.empty()) {
                logger_.Write(
                    L"INFO",
                    L"Lively detected: cli=" +
                    (setupEnv_.livelyCuPath.empty() ? L"(none)" : setupEnv_.livelyCuPath) +
                    L" exe=" +
                    (setupEnv_.livelyExePath.empty() ? L"(none)" : setupEnv_.livelyExePath));
            }
        }
        state_.metrics.livelyDetected = (!setupEnv_.livelyCuPath.empty() || !setupEnv_.livelyExePath.empty());
        state_.metrics.rainmeterDetected = !setupEnv_.rainmeterExePath.empty();

        auto notifShared = std::make_shared<VdNotifShared>();
        notifShared->targetHwnd = hwnd_;
        vdNotifState_ = notifShared;
        vdNotifCb_ = [notifShared](const wchar_t* evName, const DesktopGuid& desktopId) {
            if (!notifShared || notifShared->stopped.load()) return;
            const bool isCur = (evName && (wcscmp(evName, L"CurrentChanged") == 0 ||
                                           wcscmp(evName, L"Switched") == 0));
            HWND h = nullptr;
            {
                std::lock_guard<std::mutex> lk(notifShared->mu);
                if (notifShared->stopped.load()) return;
                if (isCur) {
                    notifShared->notifiedCurrentId = desktopId;
                }
                h = notifShared->targetHwnd;
            }
            if (h) {
                PostMessageW(h, kVdChangedMsg, isCur ? 1 : 0, 0);
            }
        };

        if (!vdWorker_.Start(vdNotifCb_)) {
            logger_.Write(L"ERROR", L"StaComWorker failed to start");
        }
        StartStillCacheWorker();

        VdComDiscoveryReport disc = vdWorker_.LastDiscoveryReport();
        vdComCoreReady_ = disc.CoreReady();
        vdComAllReady_ = disc.AllReady();
        state_.metrics.comReady = vdComCoreReady_;
        std::vector<std::wstring> startupWarmWps;
        RainmeterMode initialRmMode = RainmeterMode::Inherit;
        DesktopProfile startupProfile;
        bool hasStartupProfile = false;
        DesktopGuid startupDesktopId{};

        if (!vdComCoreReady_) {
            state_.metrics.lastError = L"Virtual Desktop COM waiting for shell startup";
            logger_.Write(L"WARN", state_.metrics.lastError);
        } else {
            RefreshSnapshot(true);
            RestoreInheritWallpapersOnStartup();
            for (auto& d : state_.desktops) {
                if (auto p = profileStore_.FindByDesktop(d.id, d.index)) {
                    if (p->wallpaperKind == WallpaperKind::Lively && !p->wallpaperTarget.empty()) {
                        DesktopProfile copy = *p;
                        if (RecoverMissingWallpaperTarget(setupEnv_, copy)) {
                            profileStore_.Upsert(copy);
                        }
                        SyncLivelyStillFrameForProfile(
                            d.id, copy, d.wallpaperPath,
                            std::optional<std::wstring>(d.rawPerDesktopWallpaperPath));
                        if (!copy.previewImagePath.empty() && FileExistsW(copy.previewImagePath)) {
                            d.cardPreviewPath = copy.previewImagePath;
                        }
                    } else if (p->wallpaperKind == WallpaperKind::Static && !p->wallpaperTarget.empty()) {
                        DesktopProfile copy = *p;
                        if (RecoverMissingWallpaperTarget(setupEnv_, copy)) {
                            profileStore_.Upsert(copy);
                            d.cardPreviewPath = copy.wallpaperTarget;
                        }
                    }
                }
            }
            auto pushWarmWp = [&](const std::wstring& wp) {
                if (wp.empty()) return;
                std::wstring norm = NormalizePathForCompareW(wp);
                for (const auto& ex : startupWarmWps) {
                    if (NormalizePathForCompareW(ex) == norm) return;
                }
                startupWarmWps.push_back(wp);
            };
            for (const auto& d : state_.desktops) {
                if (d.isCurrent) {
                    lastObservedCurrentId_ = d.id;
                    startupDesktopId = d.id;
                    pushWarmWp(!d.cardPreviewPath.empty() ? d.cardPreviewPath : d.wallpaperPath);
                    if (auto p = profileStore_.FindByDesktop(d.id, d.index)) {
                        initialRmMode = p->rainmeterMode;
                        startupProfile = *p;
                        hasStartupProfile = true;
                    }
                    break;
                }
            }
            for (const auto& d : state_.desktops) {
                pushWarmWp(!d.cardPreviewPath.empty() ? d.cardPreviewPath : d.wallpaperPath);
            }
        }

        const bool initialHasWpOverride =
            hasStartupProfile && (startupProfile.wallpaperKind != WallpaperKind::Inherit);
        const wchar_t* livelyProcNames[] = {L"Lively.exe", L"livelywpf.exe"};
        startupLivelySeenRunning_ = !FindRunningProcessExePath(livelyProcNames, 2).empty();
        startupRmSeenRunning_ = (FindWindowW(L"DummyRainWClass", nullptr) != nullptr);
        startupWatchTicks_ = 0;
        startupInitApplied_ = false;
        startupLivelyReassertDelayTicks_ = 0;

        applyWorker_.Start(setupEnv_, &profileStore_, &logger_, initialRmMode, initialHasWpOverride, vdComCoreReady_);
        if (vdComCoreReady_ &&
            ((hasStartupProfile && startupProfile.HasAnyOverride()) ||
             applyWorker_.NeedsInitialInheritBaselineRestore())) {
            DesktopProfile initProf = hasStartupProfile ? startupProfile : DesktopProfile{};
            if (initProf.desktopKey.empty() && !startupDesktopId.isZero()) {
                initProf.desktopKey = DesktopGuidToKey(startupDesktopId);
            }
            std::wstring resolvedPrev;
            DesktopProfile effectiveStartup = ResolveEffectiveDesktopProfile(
                startupDesktopId, initProf, resolvedPrev, false, false);
            applyWorker_.PrepareForWallpaperSwitch(effectiveStartup, false);
            applyWorker_.Enqueue(SetupApplyTask{startupDesktopId, effectiveStartup, true});
            startupInitApplied_ = true;
        }
        if (startupLivelySeenRunning_) {
            applyWorker_.RequestSanitize();
        }

        RegisterOrReloadHotkey(true);

        if (launchOpts_.showTrayIcon || !state_.metrics.hotkeyRegistered) {
            AddTrayIcon();
        }

        if (settingsGenCb_ && settingsGenCb_() != initialSettingsGen_) {
            PostMessageW(hwnd_, kReloadSettingsMsg, 0, 0);
        }

        if (stopRequestedCb_ && stopRequestedCb_()) {
            Cleanup();
            if (hwnd_) {
                DestroyWindow(hwnd_);
                hwnd_ = nullptr;
            }
            if (classRegistered_ && hInst_) {
                UnregisterClassW(kWindowClass, hInst_);
                classRegistered_ = false;
            }
            if (windowHandleCb_) {
                windowHandleCb_(nullptr);
            }
            return 0;
        }

        SetTimer(hwnd_, kStartupSyncTimerId, 1500, nullptr);
        SyncSlideshowTimer();

        if (!opts.showImmediately) {
            POINT cur{};
            GetCursorPos(&cur);
            HMONITOR hmon = MonitorFromPoint(cur, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            RECT warmRc{0, 0, 1366, 768};
            if (hmon && GetMonitorInfoW(hmon, &mi)) {
                warmRc = mi.rcMonitor;
            }
            const UINT warmW = static_cast<UINT>(std::max<LONG>(320, warmRc.right - warmRc.left));
            const UINT warmH = static_cast<UINT>(std::max<LONG>(240, warmRc.bottom - warmRc.top));
            const float warmScale = static_cast<float>(QueryMonitorDpi(hmon)) / 96.0f;
            SetWindowPos(
                hwnd_, nullptr,
                warmRc.left, warmRc.top,
                static_cast<int>(warmW), static_cast<int>(warmH),
                SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOREDRAW);
            widthPx_ = warmW;
            heightPx_ = warmH;
            renderer_.PrewarmStartup(hwnd_, warmW, warmH, warmScale, startupWarmWps);
        } else {
            ShowOverlay();
        }

        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        Cleanup();
        if (classRegistered_ && hInst_) {
            UnregisterClassW(kWindowClass, hInst_);
            classRegistered_ = false;
        }
        if (windowHandleCb_) {
            windowHandleCb_(nullptr);
        }
        return static_cast<int>(msg.wParam);
    }

private:
    static constexpr const wchar_t* kWindowClass = L"SceneDeckOverlayHost";

    struct PendingStillCacheResult {
        std::wstring normTarget;
        std::wstring stillPng;
    };

    struct StillCacheShared {
        std::mutex mu;
        std::condition_variable cv;
        std::atomic<bool> abort{false};
        bool stopping = false;
        bool finished = false;
        std::deque<std::wstring> pending;
        std::vector<std::wstring> queuedNorms;
        std::vector<PendingStillCacheResult> done;
        HWND targetHwnd = nullptr;
    };

    struct VdNotifShared {
        std::mutex mu;
        DesktopGuid notifiedCurrentId{};
        HWND targetHwnd = nullptr;
        std::atomic<bool> stopped{false};
    };

    struct PendingMediaImportResult {
        std::uint64_t generation = 0;
        bool ready = false;
        bool chooseStatic = false;
        bool copiedToLively = false;
        std::wstring targetPath;
        std::wstring livelyTitle;
        std::wstring previewImagePath;
        std::vector<LivelyWallpaperItem> livelyLibrary;
    };

    static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
        AppHost* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
            self = static_cast<AppHost*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
            if (self) self->hwnd_ = hwnd;
        } else {
            self = reinterpret_cast<AppHost*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        }
        if (self) {
            return self->WndProc(hwnd, msg, wp, lp);
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

    void RegisterOrReloadHotkey(bool logSuccess = true) {
        if (!hwnd_) return;
        if (state_.metrics.hotkeyRegistered) {
            UnregisterHotKey(hwnd_, kHotkeyId);
            state_.metrics.hotkeyRegistered = false;
        }
        const std::wstring spec = TrimW(launchOpts_.hotkeySpec);
        const std::wstring lowSpec = ToLowerW(spec);
        if (spec.empty() || lowSpec == L"none" || lowSpec == L"disabled") {
            parsedHotkey_ = ParsedHotkey{};
            parsedHotkey_.canonical = L"Tray Only";
            UpdateTrayTooltip();
            logger_.Write(L"INFO", L"Hotkey disabled by configuration; use tray icon to open.");
            return;
        }
        ParsedHotkey parsed = ParseHotkeyString(spec);
        if (!parsed.valid) {
            wchar_t warnBuf[224]{};
            std::swprintf(
                warnBuf, 224,
                L"Invalid hotkey spec '%ls' (leaving unbound; use Ctrl+Alt+Space or another unused shortcut)",
                spec.c_str());
            state_.metrics.lastError = warnBuf;
            parsedHotkey_ = ParsedHotkey{};
            parsedHotkey_.canonical = spec;
            UpdateTrayTooltip();
            logger_.Write(L"WARN", warnBuf);
            return;
        }
        parsedHotkey_ = parsed;
        state_.metrics.hotkeyRegistered = (RegisterHotKey(
            hwnd_, kHotkeyId, parsedHotkey_.modifiers | MOD_NOREPEAT, parsedHotkey_.vk) != FALSE);
        if (!state_.metrics.hotkeyRegistered) {
            const DWORD err = GetLastError();
            wchar_t errBuf[224]{};
            std::swprintf(
                errBuf, 224,
                L"RegisterHotKey(%ls) declined err=%lu (binding already claimed; not hijacking)",
                parsedHotkey_.canonical.c_str(),
                static_cast<unsigned long>(err));
            state_.metrics.lastError = errBuf;
            logger_.Write(L"WARN", errBuf);
        } else if (logSuccess) {
            logger_.Write(L"INFO", L"Registered global hotkey: " + parsedHotkey_.canonical);
        }
        UpdateTrayTooltip();
    }

    std::wstring BuildTrayTooltipText() const {
        if (parsedHotkey_.canonical.empty()) {
            return L"SceneDeck";
        }
        std::wstring tip = L"SceneDeck (" + parsedHotkey_.canonical + L")";
        if (tip.size() > 127) tip.resize(127);
        return tip;
    }

    void AddTrayIcon() {
        if (trayAdded_ || !hwnd_) return;
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = hwnd_;
        nid.uID = kTrayIconId;
        nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
        nid.uCallbackMessage = kTrayCallbackMsg;
        nid.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
        std::wstring tip = BuildTrayTooltipText();
        std::wcsncpy(nid.szTip, tip.c_str(), 127);
        trayAdded_ = (Shell_NotifyIconW(NIM_ADD, &nid) != FALSE);
    }

    void UpdateTrayTooltip() {
        if (!trayAdded_ || !hwnd_) return;
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = hwnd_;
        nid.uID = kTrayIconId;
        nid.uFlags = NIF_TIP;
        std::wstring tip = BuildTrayTooltipText();
        std::wcsncpy(nid.szTip, tip.c_str(), 127);
        Shell_NotifyIconW(NIM_MODIFY, &nid);
    }

    void RemoveTrayIcon() {
        if (!trayAdded_ || !hwnd_) return;
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = hwnd_;
        nid.uID = kTrayIconId;
        Shell_NotifyIconW(NIM_DELETE, &nid);
        trayAdded_ = false;
    }

    void ShowTrayMenu() {
        POINT pt{};
        GetCursorPos(&pt);
        HMENU menu = CreatePopupMenu();
        if (!menu) return;
        std::wstring openLabel = parsedHotkey_.canonical.empty()
            ? L"Open SceneDeck"
            : (L"Open SceneDeck (" + parsedHotkey_.canonical + L")");
        AppendMenuW(menu, MF_STRING, kMenuOpenId, openLabel.c_str());

        bool activeSlideshow = false;
        if (!lastObservedCurrentId_.isZero()) {
            if (auto curProf = profileStore_.FindByDesktop(lastObservedCurrentId_, -1)) {
                activeSlideshow = (curProf->wallpaperKind == WallpaperKind::Slideshow);
            }
        }
        if (activeSlideshow) {
            AppendMenuW(menu, MF_STRING, kMenuNextSlideId, L"Next Slideshow Wallpaper");
        }


        SetForegroundWindow(hwnd_);
        UINT cmd = static_cast<UINT>(TrackPopupMenu(
            menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
            pt.x, pt.y, 0, hwnd_, nullptr));
        PostMessageW(hwnd_, WM_NULL, 0, 0);
        DestroyMenu(menu);

        switch (cmd) {
            case kMenuOpenId:
                ShowOverlay();
                break;
            case kMenuNextSlideId:
                AdvanceActiveDesktopSlideshow(true);
                break;
            default:
                break;
        }
    }

    size_t TotalDeckSlots() const {
        return state_.desktops.size() + 1;
    }

    float EstimatedCardStepPx() const {
        const float s = std::clamp(state_.uiScale, 0.75f, 3.0f);
        const float vpW = static_cast<float>(widthPx_);
        const float vpH = static_cast<float>(heightPx_);
        const float baseH = std::clamp(vpH * state_.prefs.CardHeightRatio(), 150.0f * s, vpH * 0.74f);
        const float baseW = std::clamp(baseH * 0.66f, 110.0f * s, vpW * 0.30f);
        return std::max(54.0f, baseW * state_.prefs.CardOverlapStepRatio());
    }

    struct SlideshowDesktopState {
        size_t index = 0;
        double nextAdvanceSec = 0.0;
        std::wstring resolvedSourceKey;
        std::vector<SlideshowCandidate> candidates;
        std::wstring activeTargetPath;
        std::wstring activeTitle;
        std::wstring activePreviewPath;
        std::uint64_t rngState = 0x9E3779B97F4A7C15ULL;
    };

    static std::uint64_t NextSplitMix64(std::uint64_t& state) {
        state += 0x9E3779B97F4A7C15ULL;
        std::uint64_t z = state;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }

    DesktopProfile ResolveEffectiveDesktopProfile(
        const DesktopGuid& id,
        const DesktopProfile& prof,
        std::wstring& outResolvedCardPreview,
        bool advanceSlide = false,
        bool forceRescanCandidates = false) {
        DesktopProfile effective = prof;
        outResolvedCardPreview.clear();

        if (effective.wallpaperKind == WallpaperKind::Lively && !effective.wallpaperTarget.empty()) {
            if (!IsLivelyTargetValidOnDisk(effective.wallpaperTarget)) {
                if (RecoverMissingWallpaperTarget(setupEnv_, effective)) {
                    if (!effective.desktopKey.empty()) {
                        profileStore_.Upsert(effective);
                    }
                    logger_.Write(L"INFO", L"Recovered missing Lively target -> " + effective.wallpaperTarget);
                }
            }
            std::wstring resolvedStill;
            if (EnsureLivelyStillFrameCachePath(effective.wallpaperTarget, resolvedStill, false) &&
                !resolvedStill.empty() && FileExistsW(resolvedStill)) {
                effective.previewImagePath = resolvedStill;
                outResolvedCardPreview = resolvedStill;
            } else {
                QueueBackgroundStillFrameExtract(effective.wallpaperTarget);
                if (!effective.previewImagePath.empty() && FileExistsW(effective.previewImagePath) &&
                    NormalizePathForCompareW(effective.previewImagePath).find(L"\\library\\wallpapers\\") ==
                        std::wstring::npos) {
                    outResolvedCardPreview = effective.previewImagePath;
                }
            }
            return effective;
        }

        if (effective.wallpaperKind == WallpaperKind::Static && !effective.wallpaperTarget.empty()) {
            if (!FileExistsW(effective.wallpaperTarget)) {
                if (RecoverMissingWallpaperTarget(setupEnv_, effective) && !effective.desktopKey.empty()) {
                    profileStore_.Upsert(effective);
                }
            }
            if (FileExistsW(effective.wallpaperTarget)) {
                outResolvedCardPreview = effective.wallpaperTarget;
            }
            return effective;
        }

        if (effective.wallpaperKind == WallpaperKind::Slideshow) {
            std::wstring key = effective.desktopKey.empty() ? DesktopGuidToKey(id) : effective.desktopKey;
            SlideshowDesktopState& ss = slideshowStates_[key];
            const std::wstring srcKey = IsLivelyLibrarySlideshowTarget(effective.wallpaperTarget)
                ? L"__lively_library__"
                : NormalizePathForCompareW(effective.wallpaperTarget);

            if (forceRescanCandidates || ss.resolvedSourceKey != srcKey || ss.candidates.empty()) {
                const std::wstring prevTargetNorm = NormalizePathForCompareW(ss.activeTargetPath);
                ss.candidates = ScanSlideshowCandidates(setupEnv_, effective.wallpaperTarget);
                ss.resolvedSourceKey = srcKey;
                if (!prevTargetNorm.empty() && !ss.candidates.empty()) {
                    size_t matchedIdx = 0;
                    for (size_t i = 0; i < ss.candidates.size(); ++i) {
                        if (NormalizePathForCompareW(ss.candidates[i].targetPath) == prevTargetNorm) {
                            matchedIdx = i;
                            break;
                        }
                    }
                    ss.index = matchedIdx;
                } else {
                    ss.index = 0;
                }
            }

            if (ss.candidates.empty()) {
                ss.activeTargetPath.clear();
                ss.activeTitle.clear();
                ss.activePreviewPath.clear();
                effective.wallpaperKind = WallpaperKind::Static;
                effective.wallpaperTarget.clear();
                effective.previewImagePath.clear();
                return effective;
            }

            if (ss.index >= ss.candidates.size()) {
                ss.index = 0;
            }

            if (advanceSlide) {
                if (state_.prefs.slideshowShuffle && ss.candidates.size() > 1) {
                    ss.rngState ^= static_cast<std::uint64_t>(GetTickCount64());
                    size_t pick = static_cast<size_t>(NextSplitMix64(ss.rngState) % ss.candidates.size());
                    if (pick == ss.index) {
                        pick = (pick + 1) % ss.candidates.size();
                    }
                    ss.index = pick;
                } else {
                    ss.index = (ss.index + 1) % ss.candidates.size();
                }
                ss.nextAdvanceSec = NowSec() + static_cast<double>(std::max(10, state_.prefs.slideshowIntervalSec));
            } else if (ss.nextAdvanceSec <= 0.0) {
                ss.nextAdvanceSec = NowSec() + static_cast<double>(std::max(10, state_.prefs.slideshowIntervalSec));
            }

            const SlideshowCandidate& cand = ss.candidates[ss.index];
            ss.activeTargetPath = cand.targetPath;
            ss.activeTitle = cand.title;
            std::wstring slidePrev = cand.thumbnailPath;
            if (slidePrev.empty() || !FileExistsW(slidePrev)) {
                if (!EnsureLivelyStillFrameCachePath(cand.targetPath, slidePrev, false) ||
                    slidePrev.empty() || !FileExistsW(slidePrev)) {
                    QueueBackgroundStillFrameExtract(cand.targetPath);
                }
            }
            ss.activePreviewPath = (!slidePrev.empty() && FileExistsW(slidePrev)) ? slidePrev : L"";

            effective.wallpaperKind = cand.isLivelyOrVideo ? WallpaperKind::Lively : WallpaperKind::Static;
            effective.wallpaperTarget = cand.targetPath;
            effective.livelyTitle = cand.title;
            effective.previewImagePath = ss.activePreviewPath;
            outResolvedCardPreview = ss.activePreviewPath;
            return effective;
        }

        return effective;
    }

    static bool IsVdComDisconnectedHr(HRESULT hr) {
        return hr == RPC_E_DISCONNECTED ||
               hr == RPC_E_SERVER_DIED ||
               hr == HRESULT_FROM_WIN32(RPC_S_SERVER_UNAVAILABLE) ||
               hr == HRESULT_FROM_WIN32(RPC_S_CALL_FAILED) ||
               hr == RPC_E_SERVER_DIED_DNE ||
               hr == CO_E_OBJNOTCONNECTED;
    }

    HRESULT ProbeVdCom() {
        return vdWorker_.Invoke([](VdComSession& sess) {
            DesktopGuid current{};
            return sess.GetCurrentDesktopId(current);
        }, 300);
    }

    // This must run whether COM becomes ready through the startup timer or an
    // early TaskbarCreated broadcast. Both paths need the same recovery and
    // baseline capture before any profile is reapplied.
    bool CompleteDeferredStartupDiscovery() {
        if (!vdComCoreReady_) return false;
        RefreshSnapshot(true);
        RestoreInheritWallpapersOnStartup();
        for (const auto& desktop : state_.desktops) {
            if (!desktop.isCurrent) continue;
            lastObservedCurrentId_ = desktop.id;
            DesktopProfile profile = profileStore_.GetOrCreateForDesktop(desktop);
            const bool needsBaselineRestore = applyWorker_.NotifyStartupDesktopDiscovered(
                profile.rainmeterMode, profile.wallpaperKind != WallpaperKind::Inherit);
            return profile.HasAnyOverride() || needsBaselineRestore;
        }
        return false;
    }

    bool TryRecoverVdComAfterShellRestart(bool forceReapply = false) {
        const bool wasCoreReady = vdComCoreReady_;
        VdComDiscoveryReport disc = vdWorker_.Reinit(vdNotifCb_);
        vdComCoreReady_ = disc.CoreReady();
        vdComAllReady_ = disc.AllReady();
        state_.metrics.comReady = vdComCoreReady_;
        if (!vdComCoreReady_) {
            state_.metrics.lastError = L"Virtual Desktop COM waiting for shell restart";
            if (hwnd_) {
                startupWatchTicks_ = 0;
                SetTimer(hwnd_, kStartupSyncTimerId, 1500, nullptr);
            }
            return false;
        }
        state_.metrics.lastError.clear();
        logger_.Write(L"INFO", L"Virtual Desktop COM re-initialized after shell restart");
        const bool completedDeferredStartup =
            !wasCoreReady && vdComCoreReady_ && CompleteDeferredStartupDiscovery();
        if (forceReapply) {
            if (!completedDeferredStartup) {
                RefreshSnapshot(false);
            }
            ApplyCurrentDesktopProfileIfNeeded(true);
            if (!animator_.IsHidden() && !animator_.IsClosing()) {
                RecomputeLayout();
                InvalidateRect(hwnd_, nullptr, FALSE);
            }
        }
        return true;
    }

    HRESULT ApplyAndRecordDesktopWallpaper(
        const DesktopGuid& id,
        const std::wstring& newWp,
        const std::optional<std::wstring>& knownRawOrig = std::nullopt) {
        const std::wstring key = DesktopGuidToKey(id);
        std::optional<std::wstring> snapshotRawOrig = knownRawOrig;
        if (!snapshotRawOrig.has_value()) {
            for (const auto& desktop : state_.desktops) {
                if (desktop.id == id) {
                    snapshotRawOrig = desktop.rawPerDesktopWallpaperPath;
                    break;
                }
            }
        }
        bool newlyRecorded = false;
        HRESULT hr = E_FAIL;

        if (snapshotRawOrig.has_value()) {
            newlyRecorded = profileStore_.RecordOriginalWallpaper(key, *snapshotRawOrig);
            hr = vdWorker_.Invoke([id, newWp](VdComSession& sess) {
                return sess.SetDesktopWallpaper(id, newWp);
            });
        } else {
            struct GetSetRes {
                HRESULT hrGet = E_FAIL;
                std::wstring origWp;
                HRESULT hrSet = E_FAIL;
            };
            GetSetRes res = vdWorker_.Invoke([id, newWp](VdComSession& sess) {
                GetSetRes r;
                r.hrGet = sess.GetDesktopWallpaper(id, r.origWp);
                r.hrSet = sess.SetDesktopWallpaper(id, newWp);
                return r;
            });
            if (SUCCEEDED(res.hrGet)) {
                newlyRecorded = profileStore_.RecordOriginalWallpaper(key, res.origWp);
            }
            hr = res.hrSet;
        }

        if (FAILED(hr) && hr != HRESULT_FROM_WIN32(WAIT_TIMEOUT) && newlyRecorded) {
            std::wstring dummy;
            profileStore_.RemoveOriginalWallpaper(key, dummy);
        }
        if (IsVdComDisconnectedHr(hr)) {
            TryRecoverVdComAfterShellRestart(false);
        }
        return hr;
    }

    bool AdvanceActiveDesktopSlideshow(bool forceRescanCandidates) {
        if (lastObservedCurrentId_.isZero()) return false;
        auto stored = profileStore_.FindByDesktop(lastObservedCurrentId_, -1);
        if (!stored || stored->wallpaperKind != WallpaperKind::Slideshow) {
            return false;
        }
        std::wstring slidePrev;
        DesktopProfile effective = ResolveEffectiveDesktopProfile(
            lastObservedCurrentId_, *stored, slidePrev, true, forceRescanCandidates);
        if (!slidePrev.empty() && FileExistsW(slidePrev)) {
            ApplyAndRecordDesktopWallpaper(lastObservedCurrentId_, slidePrev);
        }
        applyWorker_.PrepareForWallpaperSwitch(effective, false);
        applyWorker_.Enqueue(SetupApplyTask{lastObservedCurrentId_, effective, false});
        ++state_.metrics.setupSwitches;
        if (!animator_.IsHidden() && !animator_.IsClosing()) {
            RefreshSnapshot(false);
            RecomputeLayout();
            InvalidateRect(hwnd_, nullptr, FALSE);
        }
        logger_.Write(
            L"INFO",
            L"Slideshow advanced -> " + (effective.livelyTitle.empty() ? effective.wallpaperTarget : effective.livelyTitle));
        return true;
    }

    void RefreshSnapshot(bool snapToCurrentDesktop) {
        struct SnapRes {
            HRESULT hr = E_FAIL;
            std::vector<DesktopSnapshot> snaps;
            int curIdx = -1;
        };
        SnapRes snapRes = vdWorker_.Invoke([hwnd = hwnd_](VdComSession& sess) {
            SnapRes r;
            r.hr = sess.EnumerateSnapshot(hwnd, r.snaps, r.curIdx);
            return r;
        });
        if (FAILED(snapRes.hr) && IsVdComDisconnectedHr(snapRes.hr) &&
            TryRecoverVdComAfterShellRestart(false)) {
            snapRes = vdWorker_.Invoke([hwnd = hwnd_](VdComSession& sess) {
                SnapRes r;
                r.hr = sess.EnumerateSnapshot(hwnd, r.snaps, r.curIdx);
                return r;
            });
        }
        HRESULT hr = snapRes.hr;
        std::vector<DesktopSnapshot> snaps = std::move(snapRes.snaps);
        int curIdx = snapRes.curIdx;
        if (FAILED(hr)) {
            ++state_.metrics.failedApiCalls;
            wchar_t buf[96]{};
            std::swprintf(buf, 96, L"EnumerateSnapshot failed hr=0x%08lX", static_cast<unsigned long>(hr));
            state_.metrics.lastError = buf;
            logger_.Write(L"ERROR", buf);
            lastSnapshotSucceeded_ = false;
            return;
        }
        lastSnapshotSucceeded_ = true;
        state_.desktops = std::move(snaps);
        if (profileStore_.ReconcileLiveDesktops(state_.desktops)) {
            logger_.Write(L"INFO", L"Reconciled virtual desktop profiles after GUID change");
        }
        for (auto& d : state_.desktops) {
            profileStore_.UpdateDesktopIndexHint(d.id, d.index);
            auto prof = profileStore_.FindByDesktop(d.id, d.index);
            if (prof) {
                DesktopProfile localCopy = *prof;
                if ((localCopy.wallpaperKind == WallpaperKind::Lively ||
                     localCopy.wallpaperKind == WallpaperKind::Static) &&
                    !localCopy.wallpaperTarget.empty() &&
                    RecoverMissingWallpaperTarget(setupEnv_, localCopy)) {
                    profileStore_.Upsert(localCopy);
                }
                if (!localCopy.customName.empty()) {
                    d.displayName = localCopy.customName;
                }
                d.hasCustomSetup = localCopy.HasAnyOverride();
                d.hasLivelySetup = (localCopy.wallpaperKind == WallpaperKind::Lively);
                d.hasSlideshowSetup = (localCopy.wallpaperKind == WallpaperKind::Slideshow);
                d.hasRainmeterSetup = (localCopy.rainmeterMode != RainmeterMode::Inherit);
                d.accentHex = localCopy.accentHex;
                d.setupSummary = BuildDesktopSetupSummary(&localCopy);

                std::wstring resolvedPrev;
                ResolveEffectiveDesktopProfile(d.id, localCopy, resolvedPrev, false, false);
                d.cardPreviewPath = (!resolvedPrev.empty() && FileExistsW(resolvedPrev))
                    ? resolvedPrev
                    : d.wallpaperPath;
            } else {
                d.cardPreviewPath = d.wallpaperPath;
                d.setupSummary = L"Default Desktop";
            }
        }
        renderer_.PruneStaleWindowIcons(state_.desktops);

        const int maxSlot = static_cast<int>(TotalDeckSlots()) - 1;
        if (state_.desktops.empty()) {
            state_.selectedSlotIndex = 0;
        } else if (snapToCurrentDesktop || state_.selectedSlotIndex < 0 || state_.selectedSlotIndex > maxSlot) {
            state_.selectedSlotIndex = (curIdx >= 0) ? curIdx : 0;
        }
        animator_.SyncCount(TotalDeckSlots(), state_.selectedSlotIndex, snapToCurrentDesktop);
    }

    void SyncLivelyStillFrameForProfile(
        const DesktopGuid& id,
        DesktopProfile& prof,
        const std::wstring& curDesktopWp,
        const std::optional<std::wstring>& knownRawOrig = std::nullopt) {
        if (prof.wallpaperKind != WallpaperKind::Lively || prof.wallpaperTarget.empty()) {
            return;
        }
        std::wstring stillPng;
        if (!EnsureLivelyStillFrameCachePath(prof.wallpaperTarget, stillPng, false) ||
            stillPng.empty() || !FileExistsW(stillPng)) {
            QueueBackgroundStillFrameExtract(prof.wallpaperTarget);
            if (!prof.previewImagePath.empty() && !FileExistsW(prof.previewImagePath)) {
                prof.previewImagePath.clear();
                profileStore_.Upsert(prof);
            }
            return;
        }
        if (NormalizePathForCompareW(prof.previewImagePath) != NormalizePathForCompareW(stillPng)) {
            prof.previewImagePath = stillPng;
            profileStore_.Upsert(prof);
        }
        if (curDesktopWp.empty() || NormalizePathForCompareW(curDesktopWp) != NormalizePathForCompareW(stillPng)) {
            ApplyAndRecordDesktopWallpaper(id, stillPng, knownRawOrig);
        }
    }

    void ApplyCurrentDesktopProfileIfNeeded(bool forceApply = false) {
        for (const auto& d : state_.desktops) {
            if (d.isCurrent) {
                const bool switched = (d.id != lastObservedCurrentId_);
                lastObservedCurrentId_ = d.id;
                if (switched || forceApply) {
                    DesktopProfile prof = profileStore_.GetOrCreateForDesktop(d);
                    std::wstring resolvedPrev;
                    DesktopProfile effective = ResolveEffectiveDesktopProfile(
                        d.id, prof, resolvedPrev, false, forceApply);
                    if (!resolvedPrev.empty() && FileExistsW(resolvedPrev) &&
                        NormalizePathForCompareW(d.wallpaperPath) != NormalizePathForCompareW(resolvedPrev) &&
                        (prof.wallpaperKind == WallpaperKind::Slideshow ||
                         prof.wallpaperKind == WallpaperKind::Lively ||
                         prof.wallpaperKind == WallpaperKind::Static)) {
                        ApplyAndRecordDesktopWallpaper(
                            d.id, resolvedPrev, std::optional<std::wstring>(d.rawPerDesktopWallpaperPath));
                    }
                    applyWorker_.PrepareForWallpaperSwitch(effective);
                    applyWorker_.Enqueue(SetupApplyTask{d.id, effective, forceApply});
                    ++state_.metrics.setupSwitches;
                }
                break;
            }
        }
    }

    int CountEditorColorVars(const DesktopProfile& draft) const {
        if (setupEnv_.rainmeterSkinsDir.empty()) return 0;
        std::wstring iniToScan = setupEnv_.rainmeterIniPath;
        if (draft.rainmeterMode == RainmeterMode::Layout && !draft.rainmeterLayout.empty() &&
            !setupEnv_.rainmeterLayoutsDir.empty()) {
            std::wstring layIni = JoinPathW(
                JoinPathW(setupEnv_.rainmeterLayoutsDir, draft.rainmeterLayout), L"Rainmeter.ini");
            if (FileExistsW(layIni)) iniToScan = layIni;
        }
        if (iniToScan.empty() || !FileExistsW(iniToScan)) return 0;
        return static_cast<int>(DiscoverRainmeterColorTargets(setupEnv_, iniToScan, draft.colorVarFilter).size());
    }

    static void SyncCustomLivelyGalleryEntry(EditorState& ed, bool focusSelectedPage) {
        ed.livelyLibrary.erase(
            std::remove_if(ed.livelyLibrary.begin(), ed.livelyLibrary.end(), [](const LivelyWallpaperItem& it) {
                return it.type == L"custom";
            }),
            ed.livelyLibrary.end());

        if (ed.draft.wallpaperKind != WallpaperKind::Lively || ed.draft.wallpaperTarget.empty()) {
            return;
        }

        const std::wstring targetNorm = NormalizePathForCompareW(ed.draft.wallpaperTarget);
        for (size_t i = 0; i < ed.livelyLibrary.size(); ++i) {
            if (NormalizePathForCompareW(ed.livelyLibrary[i].targetPath) == targetNorm) {
                if (ed.livelyLibrary[i].thumbnailPath.empty() && !ed.draft.previewImagePath.empty()) {
                    ed.livelyLibrary[i].thumbnailPath = ed.draft.previewImagePath;
                }
                if (focusSelectedPage) {
                    const size_t page = i / SetupEditorRects::kMaxLivelyTiles;
                    const int maxOff = std::max(0, static_cast<int>(ed.livelyLibrary.size()) -
                                                   static_cast<int>(SetupEditorRects::kMaxLivelyTiles));
                    ed.livelyPageOffset = std::min(maxOff, static_cast<int>(page * SetupEditorRects::kMaxLivelyTiles));
                }
                return;
            }
        }

        LivelyWallpaperItem customItem;
        if (!ed.draft.livelyTitle.empty()) {
            customItem.title = ed.draft.livelyTitle;
        } else {
            size_t sl = ed.draft.wallpaperTarget.find_last_of(L"\\/");
            customItem.title = (sl == std::wstring::npos)
                ? ed.draft.wallpaperTarget
                : ed.draft.wallpaperTarget.substr(sl + 1);
        }
        customItem.targetPath = ed.draft.wallpaperTarget;
        customItem.thumbnailPath = ed.draft.previewImagePath;
        customItem.type = L"custom";
        ed.livelyLibrary.insert(ed.livelyLibrary.begin(), std::move(customItem));
        if (focusSelectedPage) {
            ed.livelyPageOffset = 0;
        }
    }

    void RefreshEditorSlideshowPreview(EditorState& ed, bool advanceSlide) {
        if (ed.draft.wallpaperKind != WallpaperKind::Slideshow) {
            ed.slideshowItemCount = 0;
            ed.slideshowCurrentTitle.clear();
            ed.slideshowCurrentPreviewPath.clear();
            return;
        }
        if (ed.draft.wallpaperTarget.empty()) {
            ed.draft.wallpaperTarget = kLivelyLibrarySlideshowToken;
        }

        const std::wstring deskKey = !ed.isNewPresetMode ? DesktopGuidToKey(ed.desktopId) : std::wstring{};
        std::vector<SlideshowCandidate> cands = ScanSlideshowCandidates(setupEnv_, ed.draft.wallpaperTarget);
        ed.slideshowItemCount = static_cast<int>(cands.size());
        if (cands.empty()) {
            ed.slideshowCurrentTitle.clear();
            ed.slideshowCurrentPreviewPath.clear();
            ed.draft.previewImagePath.clear();
            return;
        }

        size_t idx = 0;
        if (!deskKey.empty()) {
            SlideshowDesktopState& ss = slideshowStates_[deskKey];
            const std::wstring srcKey = IsLivelyLibrarySlideshowTarget(ed.draft.wallpaperTarget)
                ? L"__lively_library__"
                : NormalizePathForCompareW(ed.draft.wallpaperTarget);
            if (ss.resolvedSourceKey == srcKey && ss.index < cands.size()) {
                idx = ss.index;
            }
            if (advanceSlide) {
                if (state_.prefs.slideshowShuffle && cands.size() > 1) {
                    ss.rngState ^= static_cast<std::uint64_t>(GetTickCount64());
                    size_t pick = static_cast<size_t>(NextSplitMix64(ss.rngState) % cands.size());
                    if (pick == idx) pick = (pick + 1) % cands.size();
                    idx = pick;
                } else {
                    idx = (idx + 1) % cands.size();
                }
                ss.nextAdvanceSec = NowSec() + static_cast<double>(std::max(10, state_.prefs.slideshowIntervalSec));
            }
            ss.resolvedSourceKey = srcKey;
            ss.candidates = cands;
            ss.index = idx;
        } else if (advanceSlide) {
            for (size_t i = 0; i < cands.size(); ++i) {
                if (!ed.slideshowCurrentTitle.empty() && cands[i].title == ed.slideshowCurrentTitle) {
                    idx = (i + 1) % cands.size();
                    break;
                }
            }
        }

        const SlideshowCandidate& cur = cands[idx % cands.size()];
        ed.slideshowCurrentTitle = cur.title;
        std::wstring prev = cur.thumbnailPath;
        if (prev.empty() || !FileExistsW(prev)) {
            if (!EnsureLivelyStillFrameCachePath(cur.targetPath, prev, false) ||
                prev.empty() || !FileExistsW(prev)) {
                QueueBackgroundStillFrameExtract(cur.targetPath);
            }
        }
        if (!prev.empty() && FileExistsW(prev)) {
            ed.slideshowCurrentPreviewPath = prev;
            ed.draft.previewImagePath = prev;
            ed.autoWallpaperAccentRgb = renderer_.QueryWallpaperDominantAccent(prev);
        } else {
            ed.slideshowCurrentPreviewPath.clear();
        }
        if (!deskKey.empty()) {
            auto& ss = slideshowStates_[deskKey];
            ss.activeTargetPath = cur.targetPath;
            ss.activeTitle = cur.title;
            ss.activePreviewPath = ed.slideshowCurrentPreviewPath;
        }
    }

    void OpenEditorForSlot(int slotIndex) {
        if (state_.desktops.empty()) return;
        const int idx = std::clamp(slotIndex, 0, static_cast<int>(state_.desktops.size()) - 1);
        SelectSlot(idx);
        const auto& desk = state_.desktops[static_cast<size_t>(idx)];

        setupEnv_ = DiscoverSetupEnvironment();
        applyWorker_.RefreshEnvironment(setupEnv_);

        EditorState ed;
        ed.open = true;
        ed.slotIndex = idx;
        ed.desktopId = desk.id;
        ed.originalDisplayName = desk.displayName;
        ed.inheritPreviewPath = desk.wallpaperPath;
        ed.draft = profileStore_.GetOrCreateForDesktop(desk);
        if (ed.draft.customName.empty()) {
            ed.draft.customName = desk.displayName;
        }
        if (ed.draft.wallpaperKind == WallpaperKind::Lively && !ed.draft.wallpaperTarget.empty()) {
            if (!IsLivelyTargetValidOnDisk(ed.draft.wallpaperTarget) &&
                RecoverMissingWallpaperTarget(setupEnv_, ed.draft)) {
                profileStore_.Upsert(ed.draft);
            }
            std::wstring resolvedStill;
            if (EnsureLivelyStillFrameCachePath(ed.draft.wallpaperTarget, resolvedStill, false) &&
                !resolvedStill.empty() && FileExistsW(resolvedStill)) {
                ed.draft.previewImagePath = resolvedStill;
            } else {
                QueueBackgroundStillFrameExtract(ed.draft.wallpaperTarget);
                ed.draft.previewImagePath.clear();
            }
        } else if (ed.draft.wallpaperKind == WallpaperKind::Static && !ed.draft.wallpaperTarget.empty()) {
            if (!FileExistsW(ed.draft.wallpaperTarget) &&
                RecoverMissingWallpaperTarget(setupEnv_, ed.draft)) {
                profileStore_.Upsert(ed.draft);
            }
        }
        ed.hexInputBuffer = ed.draft.accentHex;
        ed.livelyCliReady = (setupEnv_.livelyHasRealCli || !setupEnv_.livelyExePath.empty());
        ed.livelyHasRealCli = setupEnv_.livelyHasRealCli;
        ed.livelyStorePackaged = setupEnv_.livelyStorePackaged;
        ed.rainmeterReady = !setupEnv_.rainmeterExePath.empty();
        ed.rainmeterRunning = setupEnv_.rainmeterRunning || (FindWindowW(L"DummyRainWClass", nullptr) != nullptr);
        ed.livelyLibrary = ScanLivelyLibrary(setupEnv_);
        SyncCustomLivelyGalleryEntry(ed, true);
        if (ed.draft.wallpaperKind == WallpaperKind::Slideshow) {
            RefreshEditorSlideshowPreview(ed, false);
        }
        const std::wstring& prevImg =
            (ed.draft.wallpaperKind == WallpaperKind::Slideshow && !ed.slideshowCurrentPreviewPath.empty())
                ? ed.slideshowCurrentPreviewPath
                : ((ed.draft.wallpaperKind == WallpaperKind::Lively && !ed.draft.previewImagePath.empty())
                       ? ed.draft.previewImagePath
                       : ((ed.draft.wallpaperKind == WallpaperKind::Static && !ed.draft.wallpaperTarget.empty())
                              ? ed.draft.wallpaperTarget
                              : (!desk.cardPreviewPath.empty() ? desk.cardPreviewPath : desk.wallpaperPath)));
        ed.autoWallpaperAccentRgb = renderer_.QueryWallpaperDominantAccent(prevImg);
        ed.rainmeterLayouts = FilterUserRainmeterLayouts(ScanRainmeterLayouts(setupEnv_));
        FocusSelectedLayoutPage(ed);
        ed.savedPresets = profileStore_.Presets();
        for (const auto& preset : ed.savedPresets) {
            if (preset.wallpaperKind == ed.draft.wallpaperKind &&
                NormalizePathForCompareW(preset.wallpaperTarget) == NormalizePathForCompareW(ed.draft.wallpaperTarget) &&
                preset.rainmeterMode == ed.draft.rainmeterMode &&
                preset.rainmeterLayout == ed.draft.rainmeterLayout &&
                preset.accentHex == ed.draft.accentHex) {
                ed.activePresetId = preset.presetId;
                break;
            }
        }
        ed.detectedColorVarCount = CountEditorColorVars(ed.draft);
        state_.editor = std::move(ed);
        state_.hoveredSlotIndex = -1;
        state_.hoveredControlId = static_cast<int>(EditorControlId::None);
        ForceAcquireKeyboardFocus(hwnd_);
        PresentNow();
    }

    void CloseEditor() {
        if (!state_.editor.open) return;
        ++browseJobGen_;
        state_.editor = EditorState{};
        state_.hoveredControlId = -1;
        RecomputeLayout();
        PresentNow();
    }

    void CaptureCurrentLookIntoEditor() {
        auto& ed = state_.editor;
        setupEnv_ = DiscoverSetupEnvironment();
        applyWorker_.RefreshEnvironment(setupEnv_);
        ed.livelyCliReady = (setupEnv_.livelyHasRealCli || !setupEnv_.livelyExePath.empty());
        ed.livelyHasRealCli = setupEnv_.livelyHasRealCli;
        ed.livelyStorePackaged = setupEnv_.livelyStorePackaged;
        ed.rainmeterReady = !setupEnv_.rainmeterExePath.empty();
        ed.rainmeterRunning = setupEnv_.rainmeterRunning || (FindWindowW(L"DummyRainWClass", nullptr) != nullptr);

        bool capturedAny = false;
        LivelyWallpaperItem curLively{};
        if (DetectCurrentLivelyWallpaper(setupEnv_, curLively)) {
            ed.draft.wallpaperKind = WallpaperKind::Lively;
            ed.draft.wallpaperTarget = curLively.targetPath;
            ed.draft.livelyTitle = curLively.title;
            ed.draft.previewImagePath.clear();
            std::wstring stillFrame = curLively.thumbnailPath;
            if (stillFrame.empty() || !FileExistsW(stillFrame)) {
                if (!EnsureLivelyStillFrameCachePath(curLively.targetPath, stillFrame, false) ||
                    stillFrame.empty() || !FileExistsW(stillFrame)) {
                    QueueBackgroundStillFrameExtract(curLively.targetPath);
                }
            }
            if (!stillFrame.empty() && FileExistsW(stillFrame)) {
                ed.draft.previewImagePath = stillFrame;
                ed.autoWallpaperAccentRgb = renderer_.QueryWallpaperDominantAccent(stillFrame);
            }
            SyncCustomLivelyGalleryEntry(ed, true);
            capturedAny = true;
        }

        std::wstring capturedLayout;
        const std::wstring baseName = ed.draft.customName.empty() ? ed.originalDisplayName : ed.draft.customName;
        if (CaptureLiveRainmeterLayout(setupEnv_, baseName, ed.slotIndex, capturedLayout, ed.draft.desktopKey)) {
            ed.draft.rainmeterMode = RainmeterMode::Layout;
            ed.draft.rainmeterLayout = capturedLayout;
            ed.rainmeterLayouts = FilterUserRainmeterLayouts(ScanRainmeterLayouts(setupEnv_));
            ed.detectedColorVarCount = CountEditorColorVars(ed.draft);
            capturedAny = true;
        }

        ed.statusNotice = capturedAny
            ? L"Captured live Lively & Rainmeter look"
            : L"Nothing active found to capture";
        ed.activePresetId.clear();
        PresentNow();
    }

    static void FocusSelectedLayoutPage(EditorState& ed) {
        if (ed.draft.rainmeterMode != RainmeterMode::Layout ||
            ed.draft.rainmeterLayout.empty() ||
            ed.rainmeterLayouts.empty()) {
            return;
        }
        for (size_t i = 0; i < ed.rainmeterLayouts.size(); ++i) {
            if (ed.rainmeterLayouts[i].name == ed.draft.rainmeterLayout) {
                const size_t page = i / SetupEditorRects::kMaxLayoutChips;
                const int maxOff = std::max(0, static_cast<int>(ed.rainmeterLayouts.size()) -
                                               static_cast<int>(SetupEditorRects::kMaxLayoutChips));
                ed.layoutPageOffset = std::min(maxOff, static_cast<int>(page * SetupEditorRects::kMaxLayoutChips));
                return;
            }
        }
    }

    void SaveCurrentDraftAsPreset() {
        EditorState& ed = state_.editor;
        if (!ed.hexInputBuffer.empty()) {
            std::wstring normHex = NormalizeHexColor(ed.hexInputBuffer);
            if (!normHex.empty()) {
                ed.draft.accentHex = normHex;
                ed.hexInputBuffer = normHex;
            }
        }
        if (ed.draft.wallpaperKind == WallpaperKind::Lively &&
            !ed.draft.wallpaperTarget.empty() &&
            ed.draft.previewImagePath.empty()) {
            std::wstring stillPng;
            if (EnsureLivelyStillFrameCachePath(ed.draft.wallpaperTarget, stillPng, false) &&
                !stillPng.empty() && FileExistsW(stillPng)) {
                ed.draft.previewImagePath = stillPng;
            } else {
                QueueBackgroundStillFrameExtract(ed.draft.wallpaperTarget);
            }
        }
        const std::wstring fallbackName = ed.isNewPresetMode ? L"Custom Setup" : ed.originalDisplayName;
        SavedSetupPreset saved = profileStore_.UpsertPresetFromDraft(ed.draft, fallbackName);
        ed.savedPresets = profileStore_.Presets();
        ed.activePresetId = saved.presetId;
        ed.presetPageOffset = 0;
        for (size_t i = 0; i < ed.savedPresets.size(); ++i) {
            if (ed.savedPresets[i].presetId == saved.presetId) {
                const size_t page = i / SetupEditorRects::kMaxPresetRows;
                const int maxOff = std::max(0, static_cast<int>(ed.savedPresets.size()) -
                                               static_cast<int>(SetupEditorRects::kMaxPresetRows));
                ed.presetPageOffset = std::min(maxOff, static_cast<int>(page * SetupEditorRects::kMaxPresetRows));
                break;
            }
        }
        ed.statusNotice = L"Saved setup: " + saved.name;
        PresentNow();
    }

    void ApplySavedPresetAtIndex(size_t idx) {
        EditorState& ed = state_.editor;
        if (idx >= ed.savedPresets.size()) return;
        const SavedSetupPreset preset = ed.savedPresets[idx];
        ApplySavedSetupPresetToDraft(
            preset,
            ed.draft,
            ed.isNewPresetMode ? std::wstring{} : ed.originalDisplayName,
            ed.savedPresets);
        ed.activePresetId = preset.presetId;
        ed.hexInputBuffer = ed.draft.accentHex;

        if (ed.draft.wallpaperKind == WallpaperKind::Lively && !ed.draft.wallpaperTarget.empty()) {
            if (!IsLivelyTargetValidOnDisk(ed.draft.wallpaperTarget)) {
                RecoverMissingWallpaperTarget(setupEnv_, ed.draft);
            }
            std::wstring stillPng = ed.draft.previewImagePath;
            if (stillPng.empty() || !FileExistsW(stillPng)) {
                if (!EnsureLivelyStillFrameCachePath(ed.draft.wallpaperTarget, stillPng, false) ||
                    stillPng.empty() || !FileExistsW(stillPng)) {
                    QueueBackgroundStillFrameExtract(ed.draft.wallpaperTarget);
                }
            }
            ed.draft.previewImagePath = (!stillPng.empty() && FileExistsW(stillPng)) ? stillPng : L"";
        } else if (ed.draft.wallpaperKind == WallpaperKind::Static && !ed.draft.wallpaperTarget.empty()) {
            if (!FileExistsW(ed.draft.wallpaperTarget)) {
                RecoverMissingWallpaperTarget(setupEnv_, ed.draft);
            }
            ed.draft.previewImagePath = ed.draft.wallpaperTarget;
        } else if (ed.draft.wallpaperKind == WallpaperKind::Slideshow) {
            RefreshEditorSlideshowPreview(ed, false);
        }

        const std::wstring& prevImg =
            (ed.draft.wallpaperKind == WallpaperKind::Slideshow && !ed.slideshowCurrentPreviewPath.empty())
                ? ed.slideshowCurrentPreviewPath
                : ((ed.draft.wallpaperKind == WallpaperKind::Lively && !ed.draft.previewImagePath.empty())
                       ? ed.draft.previewImagePath
                       : ((ed.draft.wallpaperKind == WallpaperKind::Static && !ed.draft.wallpaperTarget.empty())
                              ? ed.draft.wallpaperTarget
                              : (ed.isNewPresetMode ? std::wstring{} : ed.inheritPreviewPath)));
        ed.autoWallpaperAccentRgb = prevImg.empty()
            ? 0x38BDF8u
            : renderer_.QueryWallpaperDominantAccent(prevImg);

        SyncCustomLivelyGalleryEntry(ed, true);
        FocusSelectedLayoutPage(ed);
        ed.detectedColorVarCount = CountEditorColorVars(ed.draft);
        ed.statusNotice = L"Loaded setup: " + preset.name;
        PresentNow();
    }

    void DeleteSavedPresetAtIndex(size_t idx) {
        EditorState& ed = state_.editor;
        if (idx >= ed.savedPresets.size()) return;
        const std::wstring delId = ed.savedPresets[idx].presetId;
        profileStore_.RemovePresetById(delId);
        ed.savedPresets = profileStore_.Presets();
        if (ed.activePresetId == delId) {
            ed.activePresetId.clear();
        }
        const int maxOff = std::max(0, static_cast<int>(ed.savedPresets.size()) -
                                       static_cast<int>(SetupEditorRects::kMaxPresetRows));
        ed.presetPageOffset = std::clamp(ed.presetPageOffset, 0, maxOff);
        ed.statusNotice = L"Deleted saved setup";
        PresentNow();
    }

    void CommitEditorSave(bool saveAsNewDesktop) {
        EditorState& ed = state_.editor;
        std::wstring cleanName = TrimW(ed.draft.customName);
        if (!ed.hexInputBuffer.empty()) {
            std::wstring normHex = NormalizeHexColor(ed.hexInputBuffer);
            if (!normHex.empty()) {
                ed.draft.accentHex = normHex;
            }
        }
        ed.draft.customName = cleanName;

        // Preset-first New Setup mode: Save Setup directly to setups.ini without creating any desktop.
        if (ed.isNewPresetMode && !saveAsNewDesktop) {
            if (ed.draft.wallpaperKind == WallpaperKind::Inherit) {
                ed.draft.wallpaperTarget.clear();
                ed.draft.livelyTitle.clear();
                ed.draft.previewImagePath.clear();
            } else if (ed.draft.wallpaperKind == WallpaperKind::Static && !ed.draft.wallpaperTarget.empty()) {
                ed.draft.livelyTitle.clear();
                ed.draft.previewImagePath = ed.draft.wallpaperTarget;
            } else if (ed.draft.wallpaperKind == WallpaperKind::Lively && !ed.draft.wallpaperTarget.empty()) {
                std::wstring stillPng;
                if (EnsureLivelyStillFrameCachePath(ed.draft.wallpaperTarget, stillPng, false) &&
                    !stillPng.empty() && FileExistsW(stillPng)) {
                    ed.draft.previewImagePath = stillPng;
                } else {
                    QueueBackgroundStillFrameExtract(ed.draft.wallpaperTarget);
                }
            } else if (ed.draft.wallpaperKind == WallpaperKind::Slideshow) {
                if (ed.draft.wallpaperTarget.empty()) {
                    ed.draft.wallpaperTarget = kLivelyLibrarySlideshowToken;
                }
                ed.draft.livelyTitle.clear();
                if (!ed.slideshowCurrentPreviewPath.empty()) {
                    ed.draft.previewImagePath = ed.slideshowCurrentPreviewPath;
                }
            }
            profileStore_.UpsertPresetFromDraft(ed.draft, L"Custom Setup");
            CloseEditor();
            RecomputeLayout();
            PresentNow();
            return;
        }

        if (ed.isNewPresetMode && saveAsNewDesktop) {
            if (ed.draft.wallpaperKind == WallpaperKind::Lively &&
                !ed.draft.wallpaperTarget.empty() &&
                ed.draft.previewImagePath.empty()) {
                std::wstring stillPng;
                if (EnsureLivelyStillFrameCachePath(ed.draft.wallpaperTarget, stillPng, false) &&
                    !stillPng.empty() && FileExistsW(stillPng)) {
                    ed.draft.previewImagePath = stillPng;
                } else {
                    QueueBackgroundStillFrameExtract(ed.draft.wallpaperTarget);
                }
            } else if (ed.draft.wallpaperKind == WallpaperKind::Slideshow &&
                       ed.draft.wallpaperTarget.empty()) {
                ed.draft.wallpaperTarget = kLivelyLibrarySlideshowToken;
            }
            profileStore_.UpsertPresetFromDraft(ed.draft, L"Custom Setup");
        }

        DesktopGuid targetId = ed.desktopId;
        int targetSlot = ed.slotIndex;
        if (saveAsNewDesktop) {
            struct NewDeskRes {
                HRESULT hr = E_FAIL;
                DesktopGuid newId{};
            };
            NewDeskRes newRes = vdWorker_.Invoke([](VdComSession& sess) {
                NewDeskRes r;
                r.hr = sess.CreateNewDesktop(r.newId);
                return r;
            });
            HRESULT hrNew = newRes.hr;
            DesktopGuid newId = newRes.newId;
            if (FAILED(hrNew) || newId.isZero()) {
                ed.statusNotice = L"Failed to create new desktop";
                PresentNow();
                return;
            }
            targetId = newId;
            if (!ed.isNewPresetMode && (cleanName.empty() || cleanName == ed.originalDisplayName)) {
                cleanName = ed.originalDisplayName + L" Copy";
                ed.draft.customName = cleanName;
            }
            ed.draft.desktopKey = DesktopGuidToKey(targetId);
        }

        if (!cleanName.empty()) {
            HRESULT hrRename = vdWorker_.Invoke([targetId, name = cleanName](VdComSession& sess) {
                return sess.RenameDesktop(targetId, name);
            });
            if (IsVdComDisconnectedHr(hrRename)) {
                TryRecoverVdComAfterShellRestart(false);
            }
        }
        if (ed.draft.wallpaperKind == WallpaperKind::Inherit) {
            ed.draft.wallpaperTarget.clear();
            ed.draft.livelyTitle.clear();
            ed.draft.previewImagePath.clear();
            if (!saveAsNewDesktop) {
                const std::wstring targetKey = DesktopGuidToKey(targetId);
                const auto savedOrig = profileStore_.SessionState().originalWallpapers;
                for (const auto& [k, origWp] : savedOrig) {
                    if (k == targetKey) {
                        HRESULT hrRestore = vdWorker_.Invoke([targetId, origWp](VdComSession& sess) {
                            return origWp.empty() ? sess.ClearDesktopWallpaper(targetId)
                                                  : sess.SetDesktopWallpaper(targetId, origWp);
                        });
                        if (SUCCEEDED(hrRestore)) {
                            std::wstring dummy;
                            profileStore_.RemoveOriginalWallpaper(targetKey, dummy);
                        } else if (IsVdComDisconnectedHr(hrRestore)) {
                            TryRecoverVdComAfterShellRestart(false);
                        }
                        break;
                    }
                }
            }
        } else if (ed.draft.wallpaperKind == WallpaperKind::Static && !ed.draft.wallpaperTarget.empty()) {
            ed.draft.livelyTitle.clear();
            ed.draft.previewImagePath = ed.draft.wallpaperTarget;
            ApplyAndRecordDesktopWallpaper(targetId, ed.draft.wallpaperTarget);
        } else if (ed.draft.wallpaperKind == WallpaperKind::Lively && !ed.draft.wallpaperTarget.empty()) {
            SyncLivelyStillFrameForProfile(targetId, ed.draft, L"", std::nullopt);
        } else if (ed.draft.wallpaperKind == WallpaperKind::Slideshow) {
            if (ed.draft.wallpaperTarget.empty()) {
                ed.draft.wallpaperTarget = kLivelyLibrarySlideshowToken;
            }
            ed.draft.livelyTitle.clear();
            std::wstring slidePrev;
            ResolveEffectiveDesktopProfile(targetId, ed.draft, slidePrev, false, true);
            if (!slidePrev.empty() && FileExistsW(slidePrev)) {
                ed.draft.previewImagePath = slidePrev;
                ApplyAndRecordDesktopWallpaper(targetId, slidePrev);
            }
        }

        DesktopProfile committed = ed.draft;
        committed.desktopKey = DesktopGuidToKey(targetId);
        profileStore_.Upsert(committed);
        SyncSlideshowTimer();

        // Find whether target desktop is current; if current, apply immediately!
        CloseEditor();
        RefreshSnapshot(false);
        for (size_t i = 0; i < state_.desktops.size(); ++i) {
            if (state_.desktops[i].id == targetId) {
                targetSlot = static_cast<int>(i);
                if (state_.desktops[i].isCurrent) {
                    ignoreInactiveUntilSec_ = NowSec() + 1.4;
                    applyWorker_.RefreshEnvironment(setupEnv_);
                    std::wstring resolvedPrev;
                    DesktopProfile effective = ResolveEffectiveDesktopProfile(
                        targetId, committed, resolvedPrev, false, true);
                    applyWorker_.PrepareForWallpaperSwitch(effective, true);
                    applyWorker_.Enqueue(SetupApplyTask{targetId, effective, true});
                    ++state_.metrics.setupSwitches;
                }
                break;
            }
        }
        SelectSlot(targetSlot);
        RecomputeLayout();
        PresentNow();
    }

    void DeleteEditorDesktop() {
        if (state_.desktops.size() <= 1) return;
        const DesktopGuid delId = state_.editor.desktopId;
        struct HrRes {
            HRESULT hr = E_FAIL;
        };
        HRESULT hr = vdWorker_.Invoke([delId](VdComSession& sess) {
            HrRes r;
            r.hr = sess.RemoveDesktop(delId);
            return r;
        }).hr;
        if (SUCCEEDED(hr)) {
            std::wstring dummyOrig;
            profileStore_.RemoveOriginalWallpaper(DesktopGuidToKey(delId), dummyOrig);
            profileStore_.RemoveByDesktop(delId);
            SyncSlideshowTimer();
            CloseEditor();
            RefreshSnapshot(false);
            if (!state_.desktops.empty() &&
                state_.selectedSlotIndex >= static_cast<int>(state_.desktops.size())) {
                state_.selectedSlotIndex = static_cast<int>(state_.desktops.size()) - 1;
                animator_.SyncCount(TotalDeckSlots(), state_.selectedSlotIndex, true);
            }
            RecomputeLayout();
            PresentNow();
        } else {
            state_.editor.statusNotice = L"Unable to delete desktop";
            PresentNow();
        }
    }

    void RecomputeLayout() {
        if (widthPx_ == 0 || heightPx_ == 0) return;
        FloatRect vp{0.0f, 0.0f, static_cast<float>(widthPx_), static_cast<float>(heightPx_)};
        DeckConfig cfg;
        cfg.uiScale = state_.uiScale;
        cfg.heightRatio = state_.prefs.CardHeightRatio();
        cfg.skewRatio = state_.prefs.CardSkewRatio();
        cfg.overlapStepRatio = state_.prefs.CardOverlapStepRatio();
        cfg.openProgress = animator_.BgProgress();
        cfg.expandY = animator_.ExpandY();
        cfg.expandX = animator_.ExpandX();
        cfg.zoomToFullY = animator_.ZoomY();
        cfg.zoomToFullX = animator_.ZoomX();
        cfg.zoomTargetSlot =
            (animator_.Phase() == OverlayPhase::EnteringDesktop) ? animator_.TargetIndex() : -1;
        cfg.includeNewDesktop = true;
        state_.deck = ComputeDeckLayout(
            vp, state_.desktops.size(), animator_.FocusedPos(), animator_.ScrollOffsetPx(), cfg);
        state_.focusedPos = animator_.FocusedPos();
        if (!animator_.IsClosing()) {
            const int target = animator_.TargetIndex();
            if (target != state_.selectedSlotIndex) {
                state_.selectedSlotIndex = target;
                lastSlotChangeSec_ = std::chrono::duration<double>(
                    std::chrono::steady_clock::now().time_since_epoch()).count();
            }
        }
        state_.openProgress = animator_.BgProgress();
        const OverlayPhase phase = animator_.Phase();
        state_.skipNewWindowCaptures =
            (phase == OverlayPhase::Opening ||
             phase == OverlayPhase::Closing ||
             phase == OverlayPhase::EnteringDesktop);
        if (!animator_.IsClosing() && !pointerDown_ && hasMousePos_ && !state_.editor.open) {
            const float px = static_cast<float>(lastMousePos_.x);
            const float py = static_cast<float>(lastMousePos_.y);
            const bool hasDesk = !state_.desktops.empty() && state_.selectedSlotIndex < static_cast<int>(state_.desktops.size());
            const DeckActionBarRects bar = ComputeDeckActionBarRects(
                static_cast<float>(widthPx_), static_cast<float>(heightPx_), state_.uiScale, hasDesk);
            if (hasDesk && RectContainsPoint(bar.editBtnRect, px, py)) {
                state_.hoveredControlId = 1001;
                state_.hoveredSlotIndex = -1;
            } else if (RectContainsPoint(bar.newBtnRect, px, py)) {
                state_.hoveredControlId = 1002;
                state_.hoveredSlotIndex = -1;
            } else {
                state_.hoveredControlId = -1;
                state_.hoveredSlotIndex = HitTestDeckCards(state_.deck, px, py);
            }
        }
    }

    void SyncWindowOpacity() {
        if (!hwnd_) return;
        const float p = std::clamp(animator_.OpenProgress(), 0.0f, 1.0f);
        BYTE alphaByte = static_cast<BYTE>(std::lround(p * 255.0f));
        if (alphaByte != lastAlphaByte_) {
            SetLayeredWindowAttributes(hwnd_, 0, alphaByte, LWA_ALPHA);
            lastAlphaByte_ = alphaByte;
        }
    }

    void StartAnimTimer() {
        if (animTimerActive_ || !hwnd_) return;
        lastTick_ = std::chrono::steady_clock::now();
        SetTimer(hwnd_, kAnimTimerId, kAnimIntervalMs, nullptr);
        animTimerActive_ = true;
    }

    void KillAnimTimer() {
        if (!animTimerActive_ || !hwnd_) return;
        KillTimer(hwnd_, kAnimTimerId);
        animTimerActive_ = false;
    }

    static void ForceAcquireKeyboardFocus(HWND hwnd) {
        if (!hwnd || !IsWindow(hwnd)) return;
        HWND fg = GetForegroundWindow();
        if (fg != hwnd) {
            BringWindowToTop(hwnd);
            SetForegroundWindow(hwnd);
            if (GetForegroundWindow() != hwnd) {
                INPUT zeroMove{};
                zeroMove.type = INPUT_MOUSE;
                zeroMove.mi.dwFlags = MOUSEEVENTF_MOVE;
                SendInput(1, &zeroMove, sizeof(INPUT));
                BringWindowToTop(hwnd);
                SetForegroundWindow(hwnd);
            }
        }
        SetActiveWindow(hwnd);
        SetFocus(hwnd);
    }

    void ShowOverlay() {
        if (animator_.IsClosing()) {
            // Seamlessly reverse exit animation back into open state preserving spring momentum
            animator_.TriggerOpen(state_.selectedSlotIndex, true);
            ignoreInactiveUntilSec_ = NowSec() + 0.25;
            if (lastAlphaByte_ == 0) {
                SetLayeredWindowAttributes(hwnd_, 0, 1, LWA_ALPHA);
                lastAlphaByte_ = 1;
            }
            SetWindowPos(
                hwnd_, HWND_TOPMOST, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
            ForceAcquireKeyboardFocus(hwnd_);
            StartAnimTimer();
            return;
        }

        if (state_.prefs.fullscreenSuppression) {
            FullscreenProbeResult fs = CheckFullscreenSuppression(hwnd_);
            if (fs.suppressed) {
                logger_.Write(L"INFO", L"Hotkey suppressed by fullscreen guard: " + fs.reason);
                return;
            }
        }

        auto tStart = std::chrono::steady_clock::now();

        HWND fg = GetForegroundWindow();
        if (fg && fg != hwnd_) {
            prevForegroundHwnd_ = fg;
        }

        POINT cur{};
        GetCursorPos(&cur);
        HMONITOR hmon = MonitorFromPoint(cur, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        RECT targetRc{0, 0, 1366, 768};
        if (hmon && GetMonitorInfoW(hmon, &mi)) {
            targetRc = mi.rcMonitor;
        }
        state_.dpi = QueryMonitorDpi(hmon);
        state_.uiScale = static_cast<float>(state_.dpi) / 96.0f;

        RefreshSnapshot(true);
        renderer_.PruneStaleWindowPreviews(state_.desktops);
        scrollController_.Reset();
        pointerDown_ = false;
        isDragging_ = false;
        dragVelSlotsPerSec_ = 0.0f;
        lastMousePos_.x = cur.x - targetRc.left;
        lastMousePos_.y = cur.y - targetRc.top;
        hasMousePos_ = true;
        state_.hoveredSlotIndex = -1;
        state_.hoveredControlId = -1;
        state_.editor = EditorState{};
        animator_.TriggerOpen(state_.selectedSlotIndex, false);

        widthPx_ = static_cast<UINT>(std::max<LONG>(320, targetRc.right - targetRc.left));
        heightPx_ = static_cast<UINT>(std::max<LONG>(240, targetRc.bottom - targetRc.top));

        // Pre-warm blurred wallpaper and GPU frame while transparent (0 alpha) to eliminate first-frame hitch
        SetLayeredWindowAttributes(hwnd_, 0, 0, LWA_ALPHA);
        lastAlphaByte_ = 0;

        SetWindowPos(
            hwnd_,
            HWND_TOPMOST,
            targetRc.left,
            targetRc.top,
            static_cast<int>(widthPx_),
            static_cast<int>(heightPx_),
            SWP_SHOWWINDOW | SWP_NOACTIVATE);

        RecomputeLayout();
        PresentNow();

        // Pre-warm focused desktop active window thumbnail while overlay is still transparent (alpha == 0)
        if (state_.selectedSlotIndex >= 0 &&
            static_cast<size_t>(state_.selectedSlotIndex) < state_.desktops.size()) {
            renderer_.PrewarmDesktopPreview(state_.desktops[static_cast<size_t>(state_.selectedSlotIndex)]);
        }

        // Promote layered window alpha to non-zero before foreground/focus acquisition
        SetLayeredWindowAttributes(hwnd_, 0, 1, LWA_ALPHA);
        lastAlphaByte_ = 1;
        ignoreInactiveUntilSec_ = NowSec() + 0.25;
        SetWindowPos(
            hwnd_,
            HWND_TOPMOST,
            targetRc.left,
            targetRc.top,
            static_cast<int>(widthPx_),
            static_cast<int>(heightPx_),
            SWP_SHOWWINDOW);
        ForceAcquireKeyboardFocus(hwnd_);

        // Reset clock AFTER initial heavy resource warm-up so spring starts cleanly from t=0
        lastTick_ = std::chrono::steady_clock::now();
        StartAnimTimer();

        auto tEnd = std::chrono::steady_clock::now();
        state_.metrics.lastOpenLatencyMs = std::chrono::duration<double, std::milli>(tEnd - tStart).count();
        ++state_.metrics.openCount;
        state_.metrics.workingSetMb = QueryWorkingSetMb();

        wchar_t logBuf[128]{};
        std::swprintf(
            logBuf, 128,
            L"Overlay opened: desktops=%zu openMs=%.2f frameMs=%.2f ram=%.1f MB",
            state_.desktops.size(),
            state_.metrics.lastOpenLatencyMs,
            state_.metrics.lastRenderFrameMs,
            state_.metrics.workingSetMb);
        logger_.Write(L"INFO", logBuf);
    }

    void BeginCloseOverlay(bool restorePreviousFocus) {
        if (animator_.IsHidden() || animator_.IsClosing()) return;
        state_.editor = EditorState{};
        pendingRestoreFocus_ = restorePreviousFocus;
        if (pointerDown_) {
            pointerDown_ = false;
            isDragging_ = false;
            ReleaseCapture();
        }
        state_.hoveredSlotIndex = -1;
        state_.hoveredControlId = -1;
        animator_.TriggerClose();
        StartAnimTimer();
    }

    void BeginEnterDesktopOverlay(int slotIndex, bool restorePreviousFocus) {
        if (animator_.IsHidden() || animator_.IsClosing()) return;
        pendingRestoreFocus_ = restorePreviousFocus;
        if (pointerDown_) {
            pointerDown_ = false;
            isDragging_ = false;
            ReleaseCapture();
        }
        state_.hoveredSlotIndex = -1;
        const int maxSlot = std::max(0, static_cast<int>(TotalDeckSlots()) - 1);
        state_.selectedSlotIndex = std::clamp(slotIndex, 0, maxSlot);
        animator_.TriggerEnterDesktop(state_.selectedSlotIndex);
        StartAnimTimer();
    }

    void FinishHideOverlay() {
        ++browseJobGen_;
        KillAnimTimer();
        animator_.ResetHidden();
        SetLayeredWindowAttributes(hwnd_, 0, 0, LWA_ALPHA);
        lastAlphaByte_ = 0;
        ShowWindow(hwnd_, SW_HIDE);
        ++state_.metrics.dismissCount;

        if (pendingRestoreFocus_ && prevForegroundHwnd_ &&
            prevForegroundHwnd_ != hwnd_ &&
            IsWindow(prevForegroundHwnd_) &&
            IsWindowVisible(prevForegroundHwnd_) &&
            !IsIconic(prevForegroundHwnd_)) {
            SetForegroundWindow(prevForegroundHwnd_);
        }
        prevForegroundHwnd_ = nullptr;
        pendingRestoreFocus_ = false;
    }

    void SelectSlot(int slotIndex) {
        const int total = static_cast<int>(TotalDeckSlots());
        if (total <= 0) return;
        int clamped = std::clamp(slotIndex, 0, total - 1);
        if (clamped == state_.selectedSlotIndex &&
            std::abs(animator_.FocusedPos() - static_cast<float>(clamped)) < 0.005f) {
            return;
        }
        if (clamped != state_.selectedSlotIndex) {
            lastSlotChangeSec_ = std::chrono::duration<double>(
                std::chrono::steady_clock::now().time_since_epoch()).count();
        }
        state_.selectedSlotIndex = clamped;
        animator_.SetTargetIndex(clamped);
        StartAnimTimer();
    }

    void ActivateSlot(int slotIndex) {
        const size_t desktopCount = state_.desktops.size();
        if (slotIndex < 0) return;

        // '+ New desktop' card -> create real virtual desktop & slide cleanly to it
        if (static_cast<size_t>(slotIndex) == desktopCount) {
            struct NewDeskRes {
                HRESULT hr = E_FAIL;
                DesktopGuid newId{};
            };
            NewDeskRes newRes = vdWorker_.Invoke([](VdComSession& sess) {
                NewDeskRes r;
                r.hr = sess.CreateNewDesktop(r.newId);
                return r;
            });
            HRESULT hr = newRes.hr;
            DesktopGuid newId = newRes.newId;
            if (FAILED(hr)) {
                ++state_.metrics.failedApiCalls;
                wchar_t buf[96]{};
                std::swprintf(buf, 96, L"CreateNewDesktop failed hr=0x%08lX", static_cast<unsigned long>(hr));
                state_.metrics.lastError = buf;
                logger_.Write(L"ERROR", buf);
                return;
            }
            logger_.Write(L"INFO", L"Created new virtual desktop");
            RefreshSnapshot(false);
            int targetIdx = static_cast<int>(state_.desktops.size()) - 1;
            for (size_t i = 0; i < state_.desktops.size(); ++i) {
                if (state_.desktops[i].id == newId) {
                    targetIdx = static_cast<int>(i);
                    break;
                }
            }
            if (targetIdx >= 0) {
                SelectSlot(targetIdx);
            }
            return;
        }

        // Existing desktop -> hide the old Lively player asynchronously, then switch VD.
        if (static_cast<size_t>(slotIndex) < desktopCount) {
            const auto& targetDesk = state_.desktops[static_cast<size_t>(slotIndex)];
            const DesktopGuid targetId = targetDesk.id;
            DesktopProfile rawProf = profileStore_.GetOrCreateForDesktop(targetDesk);
            std::wstring resolvedPrev;
            DesktopProfile effective = ResolveEffectiveDesktopProfile(
                targetId, rawProf, resolvedPrev, false, false);
            if (!targetDesk.isCurrent) {
                applyWorker_.PrepareForWallpaperSwitch(effective, false);
            }

            struct SwitchRes {
                HRESULT hr = E_FAIL;
                bool alreadyCurrent = false;
            };
            SwitchRes swRes = vdWorker_.Invoke([targetId](VdComSession& sess) {
                SwitchRes r;
                r.hr = sess.SwitchToDesktop(targetId, r.alreadyCurrent);
                return r;
            });
            HRESULT hr = swRes.hr;
            bool alreadyCurrent = swRes.alreadyCurrent;
            if (FAILED(hr)) {
                if (IsVdComDisconnectedHr(hr)) {
                    TryRecoverVdComAfterShellRestart(false);
                }
                applyWorker_.RollbackPreparedWallpaperHide();
                ++state_.metrics.failedApiCalls;
                wchar_t buf[96]{};
                std::swprintf(buf, 96, L"SwitchToDesktop failed hr=0x%08lX", static_cast<unsigned long>(hr));
                state_.metrics.lastError = buf;
                logger_.Write(L"ERROR", buf);
                return;
            }
            // Do not advertise a new current desktop to event handlers until the COM
            // switch has completed. Doing so allowed a stale observer to apply another
            // desktop's static wallpaper during the handoff.
            lastObservedCurrentId_ = targetId;
            if (!alreadyCurrent) {
                // Do not restore old-desktop foreground HWND after switching to a new desktop
                prevForegroundHwnd_ = nullptr;
                BeginEnterDesktopOverlay(slotIndex, false);
                logger_.Write(
                    L"INFO",
                    L"Switching to slot " + std::to_wstring(slotIndex + 1) +
                    L" (" + targetDesk.displayName + L"): " + BuildDesktopSetupSummary(&effective));
                applyWorker_.Enqueue(SetupApplyTask{targetId, effective, false});
                ++state_.metrics.setupSwitches;
            } else {
                BeginEnterDesktopOverlay(slotIndex, true);
            }
        }
    }

    void OpenNewSetupPresetEditor() {
        setupEnv_ = DiscoverSetupEnvironment();
        applyWorker_.RefreshEnvironment(setupEnv_);

        EditorState ed;
        ed.open = true;
        ed.isNewPresetMode = true;
        ed.slotIndex = std::clamp(
            state_.selectedSlotIndex, 0,
            std::max(0, static_cast<int>(state_.desktops.size()) - 1));
        if (!state_.desktops.empty()) {
            const auto& curDesk = state_.desktops[static_cast<size_t>(ed.slotIndex)];
            ed.desktopId = curDesk.id;
            ed.inheritPreviewPath = curDesk.wallpaperPath;
        }
        ed.originalDisplayName = L"New Setup";

        ed.draft = DesktopProfile{};
        ed.draft.wallpaperKind = WallpaperKind::Inherit;
        ed.draft.rainmeterMode = RainmeterMode::Inherit;
        ed.hexInputBuffer.clear();
        ed.autoWallpaperAccentRgb = 0x38BDF8u;

        ed.livelyCliReady = (setupEnv_.livelyHasRealCli || !setupEnv_.livelyExePath.empty());
        ed.livelyHasRealCli = setupEnv_.livelyHasRealCli;
        ed.livelyStorePackaged = setupEnv_.livelyStorePackaged;
        ed.rainmeterReady = !setupEnv_.rainmeterExePath.empty();
        ed.rainmeterRunning = setupEnv_.rainmeterRunning || (FindWindowW(L"DummyRainWClass", nullptr) != nullptr);
        ed.livelyLibrary = ScanLivelyLibrary(setupEnv_);
        ed.rainmeterLayouts = FilterUserRainmeterLayouts(ScanRainmeterLayouts(setupEnv_));
        ed.savedPresets = profileStore_.Presets();
        ed.detectedColorVarCount = CountEditorColorVars(ed.draft);
        ed.focusField = EditorFocusField::Name;

        state_.editor = std::move(ed);
        state_.hoveredSlotIndex = -1;
        state_.hoveredControlId = static_cast<int>(EditorControlId::None);
        ForceAcquireKeyboardFocus(hwnd_);
        PresentNow();
    }

    void HandleEditorClick(float px, float py) {
        const float w = static_cast<float>(widthPx_);
        const float h = static_cast<float>(heightPx_);
        const SetupEditorRects r = ComputeSetupEditorRects(w, h, state_.uiScale);
        EditorState& ed = state_.editor;

        if (!RectContainsPoint(r.panelRect, px, py)) {
            CloseEditor();
            return;
        }

        const EditorControlId hit = HitTestEditorControl(r, ed, state_.desktops.size(), px, py);
        if (hit == EditorControlId::Close || hit == EditorControlId::Cancel) {
            CloseEditor();
            return;
        }
        if (hit == EditorControlId::CaptureAll) {
            ed.focusField = EditorFocusField::None;
            CaptureCurrentLookIntoEditor();
            return;
        }
        if (hit == EditorControlId::NameInput) {
            ed.focusField = EditorFocusField::Name;
            PresentNow();
            return;
        }
        if (hit == EditorControlId::HexInput) {
            ed.focusField = EditorFocusField::HexColor;
            PresentNow();
            return;
        }
        ed.focusField = EditorFocusField::None;

        switch (hit) {
            case EditorControlId::SavePreset:
                SaveCurrentDraftAsPreset();
                return;
            case EditorControlId::PresetPrev:
                ed.presetPageOffset = std::max(0, ed.presetPageOffset - static_cast<int>(SetupEditorRects::kMaxPresetRows));
                PresentNow();
                return;
            case EditorControlId::PresetNext: {
                int maxOff = std::max(0, static_cast<int>(ed.savedPresets.size()) -
                                         static_cast<int>(SetupEditorRects::kMaxPresetRows));
                ed.presetPageOffset = std::min(maxOff, ed.presetPageOffset + static_cast<int>(SetupEditorRects::kMaxPresetRows));
                PresentNow();
                return;
            }
            case EditorControlId::PresetItem0:
            case EditorControlId::PresetItem1:
            case EditorControlId::PresetItem2: {
                const size_t rowIdx = static_cast<size_t>(static_cast<int>(hit) - static_cast<int>(EditorControlId::PresetItem0));
                const size_t idx = static_cast<size_t>(std::max(0, ed.presetPageOffset)) + rowIdx;
                ApplySavedPresetAtIndex(idx);
                return;
            }
            case EditorControlId::PresetDelete0:
            case EditorControlId::PresetDelete1:
            case EditorControlId::PresetDelete2: {
                const size_t rowIdx = static_cast<size_t>(static_cast<int>(hit) - static_cast<int>(EditorControlId::PresetDelete0));
                const size_t idx = static_cast<size_t>(std::max(0, ed.presetPageOffset)) + rowIdx;
                DeleteSavedPresetAtIndex(idx);
                return;
            }
            case EditorControlId::WpInherit:
                ed.draft.wallpaperKind = WallpaperKind::Inherit;
                ed.activePresetId.clear();
                PresentNow();
                return;
            case EditorControlId::WpLively:
                ed.draft.wallpaperKind = WallpaperKind::Lively;
                ed.activePresetId.clear();
                PresentNow();
                return;
            case EditorControlId::WpStatic:
                ed.draft.wallpaperKind = WallpaperKind::Static;
                ed.activePresetId.clear();
                PresentNow();
                return;
            case EditorControlId::WpSlideshow:
                ed.draft.wallpaperKind = WallpaperKind::Slideshow;
                if (ed.draft.wallpaperTarget.empty() ||
                    (!IsLivelyLibrarySlideshowTarget(ed.draft.wallpaperTarget) &&
                     !DirExistsW(ed.draft.wallpaperTarget))) {
                    ed.draft.wallpaperTarget = kLivelyLibrarySlideshowToken;
                }
                ed.activePresetId.clear();
                RefreshEditorSlideshowPreview(ed, false);
                PresentNow();
                return;
            case EditorControlId::SlideshowUseLively:
                ed.draft.wallpaperKind = WallpaperKind::Slideshow;
                ed.draft.wallpaperTarget = kLivelyLibrarySlideshowToken;
                ed.activePresetId.clear();
                RefreshEditorSlideshowPreview(ed, false);
                ed.statusNotice = L"Slideshow source: Lively Library";
                PresentNow();
                return;
            case EditorControlId::SlideshowPickFolder: {
                browseModalOpen_ = true;
                std::wstring folder = BrowseForWallpaperFolder(hwnd_);
                browseModalOpen_ = false;
                ForceAcquireKeyboardFocus(hwnd_);
                if (!folder.empty()) {
                    ed.draft.wallpaperKind = WallpaperKind::Slideshow;
                    ed.draft.wallpaperTarget = folder;
                    ed.activePresetId.clear();
                    RefreshEditorSlideshowPreview(ed, false);
                    ed.statusNotice = L"Slideshow folder selected";
                }
                PresentNow();
                return;
            }
            case EditorControlId::SlideshowNext:
                RefreshEditorSlideshowPreview(ed, true);
                ed.statusNotice = ed.slideshowCurrentTitle.empty()
                    ? L"No slideshow items found"
                    : (L"Slide: " + ed.slideshowCurrentTitle);
                PresentNow();
                return;
            case EditorControlId::WpBrowse: {
                if (ed.draft.wallpaperKind == WallpaperKind::Slideshow) {
                    browseModalOpen_ = true;
                    std::wstring folder = BrowseForWallpaperFolder(hwnd_);
                    browseModalOpen_ = false;
                    ForceAcquireKeyboardFocus(hwnd_);
                    if (!folder.empty()) {
                        ed.draft.wallpaperTarget = folder;
                        ed.activePresetId.clear();
                        RefreshEditorSlideshowPreview(ed, false);
                        ed.statusNotice = L"Slideshow folder selected";
                    }
                    PresentNow();
                    return;
                }
                const bool isLively = (ed.draft.wallpaperKind == WallpaperKind::Lively);
                browseModalOpen_ = true;
                std::wstring chosen = BrowseForMediaOrImageFile(hwnd_, isLively);
                browseModalOpen_ = false;
                ForceAcquireKeyboardFocus(hwnd_);
                if (!chosen.empty()) {
                    const bool chooseStatic =
                        (ed.draft.wallpaperKind == WallpaperKind::Static) ||
                        (ed.draft.wallpaperKind == WallpaperKind::Inherit && IsLikelyImageFilePathW(chosen));
                    ed.draft.previewImagePath.clear();
                    ed.draft.livelyTitle.clear();
                    ed.draft.wallpaperKind = chooseStatic ? WallpaperKind::Static : WallpaperKind::Lively;
                    ed.activePresetId.clear();
                    ed.statusNotice = L"Importing wallpaper...";
                    StartAsyncMediaImport(chosen, chooseStatic);
                }
                PresentNow();
                return;
            }
            case EditorControlId::LivelyPrev:
                ed.livelyPageOffset = std::max(0, ed.livelyPageOffset - static_cast<int>(SetupEditorRects::kMaxLivelyTiles));
                PresentNow();
                return;
            case EditorControlId::LivelyNext: {
                int maxOff = std::max(0, static_cast<int>(ed.livelyLibrary.size()) - static_cast<int>(SetupEditorRects::kMaxLivelyTiles));
                ed.livelyPageOffset = std::min(maxOff, ed.livelyPageOffset + static_cast<int>(SetupEditorRects::kMaxLivelyTiles));
                PresentNow();
                return;
            }
            case EditorControlId::LivelyTile0:
            case EditorControlId::LivelyTile1:
            case EditorControlId::LivelyTile2: {
                const size_t tileIdx = static_cast<size_t>(static_cast<int>(hit) - static_cast<int>(EditorControlId::LivelyTile0));
                const size_t idx = static_cast<size_t>(std::max(0, ed.livelyPageOffset)) + tileIdx;
                if (idx < ed.livelyLibrary.size()) {
                    const auto& item = ed.livelyLibrary[idx];
                    ed.draft.wallpaperKind = WallpaperKind::Lively;
                    ed.draft.wallpaperTarget = item.targetPath;
                    ed.draft.livelyTitle = item.title;
                    ed.draft.previewImagePath.clear();
                    std::wstring stillFrame = item.thumbnailPath;
                    if (stillFrame.empty() || !FileExistsW(stillFrame)) {
                        if (!EnsureLivelyStillFrameCachePath(item.targetPath, stillFrame, false) ||
                            stillFrame.empty() || !FileExistsW(stillFrame)) {
                            QueueBackgroundStillFrameExtract(item.targetPath);
                        }
                    }
                    if (!stillFrame.empty() && FileExistsW(stillFrame)) {
                        ed.draft.previewImagePath = stillFrame;
                        ed.autoWallpaperAccentRgb = renderer_.QueryWallpaperDominantAccent(stillFrame);
                    }
                    ed.activePresetId.clear();
                    PresentNow();
                }
                return;
            }
            case EditorControlId::RmInherit:
                ed.draft.rainmeterMode = RainmeterMode::Inherit;
                ed.detectedColorVarCount = CountEditorColorVars(ed.draft);
                ed.activePresetId.clear();
                PresentNow();
                return;
            case EditorControlId::RmLayout:
                ed.draft.rainmeterMode = RainmeterMode::Layout;
                if (ed.draft.rainmeterLayout.empty() && !ed.rainmeterLayouts.empty()) {
                    ed.draft.rainmeterLayout = ed.rainmeterLayouts.front().name;
                }
                FocusSelectedLayoutPage(ed);
                ed.detectedColorVarCount = CountEditorColorVars(ed.draft);
                ed.activePresetId.clear();
                PresentNow();
                return;
            case EditorControlId::RmClear:
                ed.draft.rainmeterMode = RainmeterMode::Clear;
                ed.detectedColorVarCount = 0;
                ed.activePresetId.clear();
                PresentNow();
                return;
            case EditorControlId::LayoutPrev:
                ed.layoutPageOffset = std::max(0, ed.layoutPageOffset - static_cast<int>(SetupEditorRects::kMaxLayoutChips));
                PresentNow();
                return;
            case EditorControlId::LayoutNext: {
                int maxOff = std::max(0, static_cast<int>(ed.rainmeterLayouts.size()) - static_cast<int>(SetupEditorRects::kMaxLayoutChips));
                ed.layoutPageOffset = std::min(maxOff, ed.layoutPageOffset + static_cast<int>(SetupEditorRects::kMaxLayoutChips));
                PresentNow();
                return;
            }
            case EditorControlId::LayoutChip0:
            case EditorControlId::LayoutChip1:
            case EditorControlId::LayoutChip2: {
                const size_t chipIdx = static_cast<size_t>(static_cast<int>(hit) - static_cast<int>(EditorControlId::LayoutChip0));
                const size_t idx = static_cast<size_t>(std::max(0, ed.layoutPageOffset)) + chipIdx;
                if (idx < ed.rainmeterLayouts.size()) {
                    ed.draft.rainmeterLayout = ed.rainmeterLayouts[idx].name;
                    ed.detectedColorVarCount = CountEditorColorVars(ed.draft);
                    ed.activePresetId.clear();
                    PresentNow();
                }
                return;
            }
            case EditorControlId::RmCapture: {
                std::wstring capName;
                const std::wstring baseName = ed.draft.customName.empty() ? ed.originalDisplayName : ed.draft.customName;
                if (CaptureLiveRainmeterLayout(setupEnv_, baseName, ed.slotIndex, capName, ed.draft.desktopKey)) {
                    applyWorker_.RefreshEnvironment(setupEnv_);
                    ed.draft.rainmeterMode = RainmeterMode::Layout;
                    ed.draft.rainmeterLayout = capName;
                    ed.rainmeterLayouts = FilterUserRainmeterLayouts(ScanRainmeterLayouts(setupEnv_));
                    FocusSelectedLayoutPage(ed);
                    ed.detectedColorVarCount = CountEditorColorVars(ed.draft);
                    ed.activePresetId.clear();
                    ed.statusNotice = L"Saved layout: " + capName;
                } else {
                    ed.statusNotice = L"Rainmeter.ini not found";
                }
                PresentNow();
                return;
            }
            case EditorControlId::RmManage:
                if (!setupEnv_.rainmeterExePath.empty()) {
                    if (SendRainmeterBangsToRunning(L"[!Manage]")) {
                        ed.statusNotice = L"Opened Rainmeter Manager";
                    } else if (LaunchBackgroundApp(setupEnv_.rainmeterExePath)) {
                        pendingRainmeterManage_ = true;
                        pendingRainmeterManageAttempts_ = 0;
                        SetTimer(hwnd_, kRainmeterManageTimerId, 100, nullptr);
                        ed.statusNotice = L"Starting Rainmeter Manager";
                    } else {
                        ed.statusNotice = L"Could not start Rainmeter";
                    }
                } else {
                    ed.statusNotice = L"Rainmeter.exe not detected";
                }
                PresentNow();
                return;
            case EditorControlId::Swatch0:
                ed.draft.accentHex.clear();
                ed.hexInputBuffer.clear();
                ed.activePresetId.clear();
                PresentNow();
                return;
            case EditorControlId::Swatch1:
            case EditorControlId::Swatch2:
            case EditorControlId::Swatch3:
            case EditorControlId::Swatch4:
            case EditorControlId::Swatch5:
            case EditorControlId::Swatch6:
            case EditorControlId::Swatch7:
            case EditorControlId::Swatch8: {
                const size_t swIdx = static_cast<size_t>(static_cast<int>(hit) - static_cast<int>(EditorControlId::Swatch0));
                std::uint32_t rgb = (swIdx == 1) ? ed.autoWallpaperAccentRgb : kCuratedAccentPalette[swIdx - 2];
                ed.draft.accentHex = U32RgbToHex(rgb);
                ed.hexInputBuffer = ed.draft.accentHex;
                ed.activePresetId.clear();
                PresentNow();
                return;
            }
            case EditorControlId::Delete:
                DeleteEditorDesktop();
                return;
            case EditorControlId::SaveAsNew:
                CommitEditorSave(true);
                return;
            case EditorControlId::Apply:
                CommitEditorSave(false);
                return;
            default:
                PresentNow();
                return;
        }
    }

    static double NowSec() {
        return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    void RedrawNow() {
        auto t0 = std::chrono::steady_clock::now();
        renderer_.Render(hwnd_, widthPx_, heightPx_, state_);
        auto t1 = std::chrono::steady_clock::now();
        state_.metrics.lastRenderFrameMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
        state_.metrics.workingSetMb = QueryWorkingSetMb();
    }

    void PresentNow() {
        RedrawNow();
        if (hwnd_) {
            ValidateRect(hwnd_, nullptr);
        }
    }

    LRESULT WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
        if (cleanedUp_ && msg != WM_DESTROY && msg != WM_NCDESTROY) {
            return DefWindowProcW(hwnd, msg, wp, lp);
        }
        switch (msg) {
            case WM_HOTKEY:
                if (wp == static_cast<WPARAM>(kHotkeyId)) {
                    if (animator_.IsHidden() || animator_.IsClosing()) {
                        ShowOverlay();
                    } else {
                        BeginCloseOverlay(true);
                    }
                    return 0;
                }
                break;


            case kExternalShutdownMsg:
                DestroyWindow(hwnd);
                return 0;

            case kReloadSettingsMsg: {
                if (liveSettingsCb_) {
                    std::wstring nextHotkey = launchOpts_.hotkeySpec;
                    bool nextTray = launchOpts_.showTrayIcon;
                    OverlayPreferences nextPrefs = state_.prefs;
                    liveSettingsCb_(nextHotkey, nextTray, nextPrefs);
                    const bool hkChanged = (nextHotkey != launchOpts_.hotkeySpec);
                    launchOpts_.hotkeySpec = nextHotkey;
                    launchOpts_.showTrayIcon = nextTray;
                    launchOpts_.prefs = nextPrefs.Clamped();
                    state_.prefs = launchOpts_.prefs;
                    animator_.SetSpeedScale(state_.prefs.AnimationSpeedScale());
                    if (hkChanged || !state_.metrics.hotkeyRegistered) {
                        RegisterOrReloadHotkey(true);
                    }
                    const bool wantTray = launchOpts_.showTrayIcon || !state_.metrics.hotkeyRegistered;
                    if (wantTray && !trayAdded_) {
                        AddTrayIcon();
                    } else if (!wantTray && trayAdded_) {
                        RemoveTrayIcon();
                    }
                    SyncSlideshowTimer();
                    if (!animator_.IsHidden()) {
                        RecomputeLayout();
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                }
                return 0;
            }

            case kMediaImportDoneMsg: {
                PendingMediaImportResult res{};
                bool valid = false;
                {
                    std::lock_guard<std::mutex> lk(browseMu_);
                    if (static_cast<std::uint64_t>(wp) == browseJobGen_ &&
                        browseResult_.ready &&
                        browseResult_.generation == browseJobGen_) {
                        res = std::move(browseResult_);
                        browseResult_ = PendingMediaImportResult{};
                        valid = true;
                    }
                }
                if (valid && state_.editor.open && !animator_.IsHidden() && !animator_.IsClosing()) {
                    EditorState& ed = state_.editor;
                    ed.draft.previewImagePath.clear();
                    ed.draft.livelyTitle.clear();
                    if (res.chooseStatic) {
                        ed.draft.wallpaperKind = WallpaperKind::Static;
                        ed.draft.wallpaperTarget = res.targetPath;
                        ed.draft.previewImagePath = res.previewImagePath;
                        ed.autoWallpaperAccentRgb = renderer_.QueryWallpaperDominantAccent(res.targetPath);
                        SyncCustomLivelyGalleryEntry(ed, false);
                        ed.statusNotice = L"Loaded static wallpaper";
                    } else {
                        ed.draft.wallpaperKind = WallpaperKind::Lively;
                        ed.draft.wallpaperTarget = res.targetPath;
                        ed.draft.livelyTitle = res.livelyTitle;
                        ed.draft.previewImagePath = res.previewImagePath;
                        if (!res.previewImagePath.empty() && FileExistsW(res.previewImagePath)) {
                            ed.autoWallpaperAccentRgb = renderer_.QueryWallpaperDominantAccent(res.previewImagePath);
                        }
                        if (res.copiedToLively && !res.livelyLibrary.empty()) {
                            ed.livelyLibrary = std::move(res.livelyLibrary);
                            ed.statusNotice = L"Copied into Lively Library";
                        } else {
                            ed.statusNotice = L"Loaded animated wallpaper";
                        }
                        SyncCustomLivelyGalleryEntry(ed, true);
                    }
                    ed.activePresetId.clear();
                    PresentNow();
                }
                return 0;
            }

            case kStillCacheDoneMsg: {
                std::vector<PendingStillCacheResult> completed;
                if (auto sc = stillCache_) {
                    std::lock_guard<std::mutex> lk(sc->mu);
                    completed.swap(sc->done);
                }
                if (!completed.empty()) {
                    bool updatedVisible = false;
                    for (const auto& item : completed) {
                        if (item.stillPng.empty() || !FileExistsW(item.stillPng)) continue;
                        for (auto& d : state_.desktops) {
                            auto p = profileStore_.FindByDesktop(d.id, d.index);
                            if (p && p->wallpaperKind == WallpaperKind::Lively &&
                                NormalizePathForCompareW(p->wallpaperTarget) == item.normTarget) {
                                if (NormalizePathForCompareW(p->previewImagePath) !=
                                    NormalizePathForCompareW(item.stillPng)) {
                                    DesktopProfile updated = *p;
                                    updated.previewImagePath = item.stillPng;
                                    profileStore_.Upsert(updated);
                                }
                                if (NormalizePathForCompareW(d.cardPreviewPath) !=
                                    NormalizePathForCompareW(item.stillPng)) {
                                    d.cardPreviewPath = item.stillPng;
                                    updatedVisible = true;
                                }
                                if (d.wallpaperPath.empty() ||
                                    NormalizePathForCompareW(d.wallpaperPath) !=
                                        NormalizePathForCompareW(item.stillPng)) {
                                    ApplyAndRecordDesktopWallpaper(
                                        d.id, item.stillPng,
                                        std::optional<std::wstring>(d.rawPerDesktopWallpaperPath));
                                }
                            }
                        }
                        if (state_.editor.open) {
                            EditorState& ed = state_.editor;
                            for (auto& lib : ed.livelyLibrary) {
                                if (NormalizePathForCompareW(lib.targetPath) == item.normTarget &&
                                    (lib.thumbnailPath.empty() || !FileExistsW(lib.thumbnailPath))) {
                                    lib.thumbnailPath = item.stillPng;
                                    updatedVisible = true;
                                }
                            }
                            if (ed.draft.wallpaperKind == WallpaperKind::Lively &&
                                NormalizePathForCompareW(ed.draft.wallpaperTarget) == item.normTarget) {
                                ed.draft.previewImagePath = item.stillPng;
                                ed.autoWallpaperAccentRgb = renderer_.QueryWallpaperDominantAccent(item.stillPng);
                                updatedVisible = true;
                            }
                        }
                    }
                    if (updatedVisible && !animator_.IsHidden() && !animator_.IsClosing()) {
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                }
                return 0;
            }

            case kTrayCallbackMsg:
                if (LOWORD(lp) == WM_RBUTTONUP || LOWORD(lp) == WM_CONTEXTMENU) {
                    ShowTrayMenu();
                } else if (LOWORD(lp) == WM_LBUTTONUP) {
                    if (animator_.IsHidden() || animator_.IsClosing()) ShowOverlay();
                    else BeginCloseOverlay(true);
                }
                return 0;

            case kVdChangedMsg: {
                const bool isCurrentChanged = (wp == 1);
                if (isCurrentChanged) {
                    if (animator_.IsHidden() || animator_.IsClosing()) {
                        // Fast lightweight path using desktop GUID pushed by NotificationSink (fallback query if zero)
                        DesktopGuid curId{};
                        if (auto ns = vdNotifState_) {
                            std::lock_guard<std::mutex> lk(ns->mu);
                            curId = ns->notifiedCurrentId;
                        }
                        if (curId.isZero()) {
                            struct CurDeskRes {
                                HRESULT hr = E_FAIL;
                                DesktopGuid id{};
                            };
                            CurDeskRes curRes = vdWorker_.Invoke([](VdComSession& sess) {
                                CurDeskRes r;
                                r.hr = sess.GetCurrentDesktopId(r.id);
                                return r;
                            });
                            curId = SUCCEEDED(curRes.hr) ? curRes.id : DesktopGuid{};
                        }
                        if (!curId.isZero() && curId != lastObservedCurrentId_) {
                            lastObservedCurrentId_ = curId;
                            if (state_.prefs.syncExternalSwitches) {
                                DesktopProfile rawProf;
                                if (auto existing = profileStore_.FindByDesktop(curId, -1)) {
                                    rawProf = *existing;
                                } else {
                                    rawProf.desktopKey = DesktopGuidToKey(curId);
                                }
                                std::wstring resolvedPrev;
                                DesktopProfile effective = ResolveEffectiveDesktopProfile(
                                    curId, rawProf, resolvedPrev, false, false);
                                if (rawProf.wallpaperKind == WallpaperKind::Slideshow &&
                                    !resolvedPrev.empty() && FileExistsW(resolvedPrev)) {
                                    ApplyAndRecordDesktopWallpaper(curId, resolvedPrev);
                                }
                                applyWorker_.PrepareForWallpaperSwitch(effective, false);
                                logger_.Write(
                                    L"INFO",
                                    L"External desktop switch detected: " + BuildDesktopSetupSummary(&effective));
                                applyWorker_.Enqueue(SetupApplyTask{curId, effective, false});
                                ++state_.metrics.setupSwitches;
                            }
                        }
                    } else {
                        RefreshSnapshot(false);
                        if (!animator_.IsClosing()) {
                            ApplyCurrentDesktopProfileIfNeeded(false);
                        }
                        if (!state_.editor.open) {
                            RecomputeLayout();
                            InvalidateRect(hwnd, nullptr, FALSE);
                        }
                    }
                } else if (!animator_.IsHidden() && !animator_.IsClosing() && !state_.editor.open) {
                    const double now = NowSec();
                    if ((now - lastSnapshotRefreshSec_) >= 0.25) {
                        lastSnapshotRefreshSec_ = now;
                        RefreshSnapshot(false);
                        RecomputeLayout();
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                }
                return 0;
            }

            case WM_SIZE:
                widthPx_ = static_cast<UINT>(LOWORD(lp));
                heightPx_ = static_cast<UINT>(HIWORD(lp));
                if (!animator_.IsHidden()) {
                    RecomputeLayout();
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                return 0;

            case WM_DPICHANGED: {
                state_.dpi = HIWORD(wp);
                state_.uiScale = static_cast<float>(state_.dpi) / 96.0f;
                const RECT* suggested = reinterpret_cast<const RECT*>(lp);
                if (suggested && !animator_.IsHidden()) {
                    SetWindowPos(
                        hwnd, nullptr,
                        suggested->left, suggested->top,
                        suggested->right - suggested->left,
                        suggested->bottom - suggested->top,
                        SWP_NOZORDER | SWP_NOACTIVATE);
                }
                return 0;
            }

            case WM_TIMER:
                if (wp == kAnimTimerId && !animator_.IsHidden()) {
                    if (!animator_.IsClosing() && GetForegroundWindow() == hwnd_ && GetFocus() != hwnd_) {
                        SetFocus(hwnd_);
                    }
                    auto now = std::chrono::steady_clock::now();
                    float dt = std::chrono::duration<float>(now - lastTick_).count();
                    dt = std::clamp(dt, 0.001f, 0.033f);
                    lastTick_ = now;
                    bool animating = animator_.Step(dt);
                    if (animator_.IsHidden()) {
                        FinishHideOverlay();
                        return 0;
                    }
                    // Render & update DWM window opacity in lockstep for tear-free VSync fade/slide
                    RecomputeLayout();
                    PresentNow();
                    SyncWindowOpacity();
                    if (!animating) {
                        KillAnimTimer();
                        if (renderer_.HasPendingWindowPreviews()) {
                            InvalidateRect(hwnd_, nullptr, FALSE);
                        }
                    }
                } else if (wp == kStartupSyncTimerId) {
                    ++startupWatchTicks_;
                    bool shouldReassertCurrent = false;

                    if (!vdComAllReady_ && startupWatchTicks_ <= 40) {
                        const bool wasCore = vdComCoreReady_;
                        VdComDiscoveryReport disc = vdWorker_.Reinit(vdNotifCb_);
                        vdComCoreReady_ = disc.CoreReady();
                        vdComAllReady_ = disc.AllReady();
                        state_.metrics.comReady = vdComCoreReady_;
                        if (!wasCore && vdComCoreReady_) {
                            state_.metrics.lastError.clear();
                            logger_.Write(L"INFO", L"Virtual Desktop COM initialized after startup delay");
                            shouldReassertCurrent = CompleteDeferredStartupDiscovery();
                        }
                        if (vdComAllReady_) {
                            logger_.Write(L"INFO", L"Virtual Desktop notification sink registered");
                        }
                    }

                    const wchar_t* livelyProcNames[] = {L"Lively.exe", L"livelywpf.exe"};
                    const bool livelyNow = !FindRunningProcessExePath(livelyProcNames, 2).empty();
                    const bool rmNow = (FindWindowW(L"DummyRainWClass", nullptr) != nullptr);
                    bool triggeredLivelyOrRmNow = false;
                    if (startupWatchTicks_ <= 24) {
                        if ((!startupLivelySeenRunning_ && livelyNow) ||
                            (!startupRmSeenRunning_ && rmNow)) {
                            startupLivelySeenRunning_ = startupLivelySeenRunning_ || livelyNow;
                            startupRmSeenRunning_ = startupRmSeenRunning_ || rmNow;
                            setupEnv_ = DiscoverSetupEnvironment();
                            applyWorker_.RefreshEnvironment(setupEnv_);
                            state_.metrics.livelyDetected =
                                (!setupEnv_.livelyCuPath.empty() || !setupEnv_.livelyExePath.empty());
                            state_.metrics.rainmeterDetected = !setupEnv_.rainmeterExePath.empty();
                            if (livelyNow) {
                                applyWorker_.RequestSanitize();
                            }
                            // Re-assert immediately AND once more ~3s later after Lively/Rainmeter finish loading their startup state
                            startupLivelyReassertDelayTicks_ = 2;
                            shouldReassertCurrent = true;
                            triggeredLivelyOrRmNow = true;
                        }
                    }
                    if (!triggeredLivelyOrRmNow && startupLivelyReassertDelayTicks_ > 0) {
                        --startupLivelyReassertDelayTicks_;
                        if (startupLivelyReassertDelayTicks_ == 0) {
                            if (livelyNow) {
                                applyWorker_.RequestSanitize();
                            }
                            shouldReassertCurrent = true;
                        }
                    }

                    if (shouldReassertCurrent && vdComCoreReady_) {
                        DesktopGuid curId = lastObservedCurrentId_;
                        if (curId.isZero()) {
                            struct CurDeskRes {
                                HRESULT hr = E_FAIL;
                                DesktopGuid id{};
                            };
                            CurDeskRes curRes = vdWorker_.Invoke([](VdComSession& sess) {
                                CurDeskRes r;
                                r.hr = sess.GetCurrentDesktopId(r.id);
                                return r;
                            });
                            if (SUCCEEDED(curRes.hr)) {
                                curId = curRes.id;
                                lastObservedCurrentId_ = curId;
                            }
                        }
                        if (!curId.isZero()) {
                            auto optCurProf = profileStore_.FindByDesktop(curId, -1);
                            DesktopProfile curProf = optCurProf ? *optCurProf : DesktopProfile{};
                            if (curProf.desktopKey.empty()) {
                                curProf.desktopKey = DesktopGuidToKey(curId);
                            }
                            applyWorker_.NotifyStartupDesktopDiscovered(
                                curProf.rainmeterMode, curProf.wallpaperKind != WallpaperKind::Inherit);
                            if (curProf.HasAnyOverride() ||
                                applyWorker_.NeedsInitialInheritBaselineRestore()) {
                                std::wstring resolvedPrev;
                                DesktopProfile effective = ResolveEffectiveDesktopProfile(
                                    curId, curProf, resolvedPrev, false, true);
                                if (!resolvedPrev.empty() && FileExistsW(resolvedPrev)) {
                                    ApplyAndRecordDesktopWallpaper(curId, resolvedPrev);
                                }
                                applyWorker_.PrepareForWallpaperSwitch(effective, false);
                                applyWorker_.Enqueue(SetupApplyTask{curId, effective, true});
                                startupInitApplied_ = true;
                                logger_.Write(L"INFO", L"Re-asserted active desktop setup during Windows startup");
                            }
                        }
                    }

                    if ((vdComAllReady_ || startupWatchTicks_ >= 40) &&
                        startupWatchTicks_ >= 24 &&
                        startupLivelyReassertDelayTicks_ == 0) {
                        KillTimer(hwnd_, kStartupSyncTimerId);
                    }
                } else if (wp == kRainmeterManageTimerId) {
                    if (!pendingRainmeterManage_) {
                        KillTimer(hwnd_, kRainmeterManageTimerId);
                    } else if (SendRainmeterBangsToRunning(L"[!Manage]")) {
                        pendingRainmeterManage_ = false;
                        KillTimer(hwnd_, kRainmeterManageTimerId);
                        if (state_.editor.open) {
                            state_.editor.statusNotice = L"Opened Rainmeter Manager";
                            PresentNow();
                        }
                    } else if (++pendingRainmeterManageAttempts_ >= 30) {
                        pendingRainmeterManage_ = false;
                        KillTimer(hwnd_, kRainmeterManageTimerId);
                        if (state_.editor.open) {
                            state_.editor.statusNotice = L"Rainmeter did not finish starting";
                            PresentNow();
                        }
                    }
                } else if (wp == kSlideshowTimerId) {
                    if (vdComCoreReady_ && animator_.IsHidden() && !browseModalOpen_ &&
                        !lastObservedCurrentId_.isZero()) {
                        auto curProf = profileStore_.FindByDesktop(lastObservedCurrentId_, -1);
                        if (curProf && curProf->wallpaperKind == WallpaperKind::Slideshow) {
                            const bool suppressed = state_.prefs.fullscreenSuppression &&
                                                    CheckFullscreenSuppression(hwnd_).suppressed;
                            if (!suppressed) {
                                const std::wstring key = curProf->desktopKey.empty()
                                    ? DesktopGuidToKey(lastObservedCurrentId_)
                                    : curProf->desktopKey;
                                auto it = slideshowStates_.find(key);
                                if (it == slideshowStates_.end()) {
                                    std::wstring dummy;
                                    ResolveEffectiveDesktopProfile(lastObservedCurrentId_, *curProf, dummy, false, false);
                                } else if (!it->second.candidates.empty() && NowSec() >= it->second.nextAdvanceSec) {
                                    AdvanceActiveDesktopSlideshow(false);
                                }
                            }
                        }
                    }
                }
                return 0;

            case WM_PAINT: {
                PAINTSTRUCT ps{};
                BeginPaint(hwnd, &ps);
                if (!animator_.IsHidden()) {
                    RedrawNow();
                    SyncWindowOpacity();
                    if (renderer_.HasPendingWindowPreviews() && !animTimerActive_ && !state_.skipNewWindowCaptures) {
                        InvalidateRect(hwnd_, nullptr, FALSE);
                    }
                }
                EndPaint(hwnd, &ps);
                return 0;
            }

            case WM_ERASEBKGND:
                return 1;

            case WM_MOUSEMOVE:
                if (!animator_.IsHidden() && !animator_.IsClosing()) {
                    const int ix = GET_X_LPARAM(lp);
                    const int iy = GET_Y_LPARAM(lp);
                    const float px = static_cast<float>(ix);
                    const float py = static_cast<float>(iy);

                    if (state_.editor.open) {
                        lastMousePos_.x = ix;
                        lastMousePos_.y = iy;
                        hasMousePos_ = true;
                        const SetupEditorRects er = ComputeSetupEditorRects(
                            static_cast<float>(widthPx_), static_cast<float>(heightPx_), state_.uiScale);
                        const int nextCtrl = static_cast<int>(
                            HitTestEditorControl(er, state_.editor, state_.desktops.size(), px, py));
                        if (nextCtrl != state_.hoveredControlId) {
                            state_.hoveredControlId = nextCtrl;
                            InvalidateRect(hwnd, nullptr, FALSE);
                        }
                        return 0;
                    }

                    if (pointerDown_) {
                        const float dx = px - dragStartX_;
                        if (!isDragging_ && std::abs(dx) > 6.0f) {
                            isDragging_ = true;
                        }
                        if (isDragging_) {
                            auto now = std::chrono::steady_clock::now();
                            float dt = std::clamp(std::chrono::duration<float>(now - dragLastTime_).count(), 0.002f, 0.05f);
                            const float stepPx = EstimatedCardStepPx();
                            float instVel = -(px - dragLastX_) / (stepPx * dt);
                            dragVelSlotsPerSec_ = 0.65f * dragVelSlotsPerSec_ + 0.35f * std::clamp(instVel, -10.0f, 10.0f);
                            dragLastX_ = px;
                            dragLastTime_ = now;

                            const float maxF = static_cast<float>(std::max<size_t>(1, TotalDeckSlots()) - 1);
                            float rawFocus = dragStartFocus_ - (dx / stepPx);
                            float clampedFocus = std::clamp(rawFocus, 0.0f, maxF);
                            float overflowPx = (rawFocus - clampedFocus) * (-stepPx) * 0.32f;
                            animator_.SetImmediateDrag(overflowPx, clampedFocus);
                            state_.selectedSlotIndex = animator_.TargetIndex();
                            state_.hoveredSlotIndex = -1;
                            RecomputeLayout();
                            RedrawNow();
                            ValidateRect(hwnd, nullptr);
                        }
                        return 0;
                    }

                    lastMousePos_.x = ix;
                    lastMousePos_.y = iy;
                    hasMousePos_ = true;
                    const bool hasDesk = !state_.desktops.empty() && state_.selectedSlotIndex < static_cast<int>(state_.desktops.size());
                    const DeckActionBarRects bar = ComputeDeckActionBarRects(
                        static_cast<float>(widthPx_), static_cast<float>(heightPx_), state_.uiScale, hasDesk);
                    int nextCtrl = -1;
                    int nextHit = -1;
                    if (hasDesk && RectContainsPoint(bar.editBtnRect, px, py)) {
                        nextCtrl = 1001;
                    } else if (RectContainsPoint(bar.newBtnRect, px, py)) {
                        nextCtrl = 1002;
                    } else {
                        nextHit = HitTestDeckCards(state_.deck, px, py);
                    }
                    if (nextHit != state_.hoveredSlotIndex || nextCtrl != state_.hoveredControlId) {
                        state_.hoveredSlotIndex = nextHit;
                        state_.hoveredControlId = nextCtrl;
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                }
                return 0;

            case WM_LBUTTONDOWN:
                if (!animator_.IsHidden() && !animator_.IsClosing()) {
                    if (GetForegroundWindow() != hwnd || GetFocus() != hwnd) {
                        ForceAcquireKeyboardFocus(hwnd);
                    }
                    const float px = static_cast<float>(GET_X_LPARAM(lp));
                    const float py = static_cast<float>(GET_Y_LPARAM(lp));
                    if (state_.editor.open) {
                        HandleEditorClick(px, py);
                        return 0;
                    }

                    const bool hasDesk = !state_.desktops.empty() && state_.selectedSlotIndex < static_cast<int>(state_.desktops.size());
                    const DeckActionBarRects bar = ComputeDeckActionBarRects(
                        static_cast<float>(widthPx_), static_cast<float>(heightPx_), state_.uiScale, hasDesk);
                    if (hasDesk && RectContainsPoint(bar.editBtnRect, px, py)) {
                        OpenEditorForSlot(state_.selectedSlotIndex);
                        return 0;
                    }
                    if (RectContainsPoint(bar.newBtnRect, px, py)) {
                        OpenNewSetupPresetEditor();
                        return 0;
                    }

                    pointerDown_ = true;
                    isDragging_ = false;
                    dragStartX_ = px;
                    dragLastX_ = px;
                    dragLastTime_ = std::chrono::steady_clock::now();
                    dragVelSlotsPerSec_ = 0.0f;
                    dragStartFocus_ = animator_.FocusedPos();
                    hitDownSlot_ = HitTestDeckCards(state_.deck, px, py);
                    SetCapture(hwnd);
                }
                return 0;

            case WM_RBUTTONUP:
                if (!animator_.IsHidden() && !animator_.IsClosing() && !state_.editor.open) {
                    const float px = static_cast<float>(GET_X_LPARAM(lp));
                    const float py = static_cast<float>(GET_Y_LPARAM(lp));
                    int hit = HitTestDeckCards(state_.deck, px, py);
                    if (hit >= 0 && static_cast<size_t>(hit) < state_.desktops.size()) {
                        OpenEditorForSlot(hit);
                    }
                }
                return 0;

            case WM_LBUTTONUP:
                if (pointerDown_) {
                    bool wasDragging = isDragging_;
                    int clickedSlot = hitDownSlot_;
                    pointerDown_ = false;
                    isDragging_ = false;
                    ReleaseCapture();

                    if (wasDragging) {
                        const float projected = animator_.FocusedPos() + dragVelSlotsPerSec_ * 0.07f;
                        int snapIdx = static_cast<int>(std::lround(projected));
                        snapIdx = std::clamp(snapIdx, 0, static_cast<int>(TotalDeckSlots()) - 1);
                        state_.selectedSlotIndex = snapIdx;
                        animator_.EndDragAndSnap(snapIdx, dragVelSlotsPerSec_);
                        StartAnimTimer();
                    } else if (clickedSlot >= 0) {
                        ActivateSlot(clickedSlot);
                    } else {
                        BeginCloseOverlay(true);
                    }
                }
                return 0;

            case WM_CAPTURECHANGED:
                pointerDown_ = false;
                isDragging_ = false;
                return 0;

            case WM_MOUSEWHEEL:
            case WM_MOUSEHWHEEL:
                if (!animator_.IsHidden() && !animator_.IsClosing()) {
                    const int delta = GET_WHEEL_DELTA_WPARAM(wp);
                    if (state_.editor.open) {
                        if (delta != 0) {
                            int dir = (delta > 0) ? -1 : +1;
                            const SetupEditorRects er = ComputeSetupEditorRects(
                                static_cast<float>(widthPx_), static_cast<float>(heightPx_), state_.uiScale);
                            const float mx = static_cast<float>(lastMousePos_.x);
                            const float my = static_cast<float>(lastMousePos_.y);
                            if (!state_.editor.savedPresets.empty() &&
                                RectContainsPoint(er.presetsAreaRect, mx, my)) {
                                int maxOff = std::max(0, static_cast<int>(state_.editor.savedPresets.size()) -
                                                         static_cast<int>(SetupEditorRects::kMaxPresetRows));
                                state_.editor.presetPageOffset = std::clamp(state_.editor.presetPageOffset + dir, 0, maxOff);
                                PresentNow();
                            } else if (state_.editor.draft.rainmeterMode == RainmeterMode::Layout &&
                                       !state_.editor.rainmeterLayouts.empty() &&
                                       RectContainsPoint(er.rmGalleryRect, mx, my)) {
                                int maxOff = std::max(0, static_cast<int>(state_.editor.rainmeterLayouts.size()) -
                                                         static_cast<int>(SetupEditorRects::kMaxLayoutChips));
                                state_.editor.layoutPageOffset = std::clamp(state_.editor.layoutPageOffset + dir, 0, maxOff);
                                PresentNow();
                            } else if (state_.editor.draft.wallpaperKind == WallpaperKind::Lively &&
                                       !state_.editor.livelyLibrary.empty()) {
                                int maxOff = std::max(0, static_cast<int>(state_.editor.livelyLibrary.size()) -
                                                         static_cast<int>(SetupEditorRects::kMaxLivelyTiles));
                                state_.editor.livelyPageOffset = std::clamp(state_.editor.livelyPageOffset + dir, 0, maxOff);
                                PresentNow();
                            }
                        }
                        return 0;
                    }
                    const double nowSec = NowSec();
                    const int prevTarget = animator_.TargetIndex();
                    scrollController_.ApplyScroll(msg == WM_MOUSEHWHEEL, delta, nowSec, animator_);
                    if (animator_.TargetIndex() != prevTarget) {
                        lastSlotChangeSec_ = nowSec;
                    }
                    state_.selectedSlotIndex = animator_.TargetIndex();
                    StartAnimTimer();
                }
                return 0;

            case WM_HSCROLL:
                return 0;

            case WM_CHAR:
                if (!animator_.IsHidden() && !animator_.IsClosing() && state_.editor.open) {
                    const wchar_t ch = static_cast<wchar_t>(wp);
                    if (ch >= L' ' && ch != 127) {
                        EditorState& ed = state_.editor;
                        if (ed.focusField == EditorFocusField::Name) {
                            if (ed.draft.customName.size() < 36) {
                                ed.draft.customName.push_back(ch);
                                PresentNow();
                            }
                        } else if (ed.focusField == EditorFocusField::HexColor) {
                            if (ed.hexInputBuffer.size() < 7 &&
                                (ch == L'#' || std::iswxdigit(ch))) {
                                if (ch == L'#' && !ed.hexInputBuffer.empty()) {
                                    return 0;
                                }
                                ed.hexInputBuffer.push_back(static_cast<wchar_t>(std::towupper(ch)));
                                std::wstring norm = NormalizeHexColor(ed.hexInputBuffer);
                                if (!norm.empty()) {
                                    ed.draft.accentHex = norm;
                                }
                                PresentNow();
                            }
                        }
                    }
                    return 0;
                }
                break;

            case WM_KEYDOWN:
                if (!animator_.IsHidden() && !animator_.IsClosing()) {
                    if (state_.editor.open) {
                        EditorState& ed = state_.editor;
                        if (wp == VK_ESCAPE) {
                            if (ed.focusField != EditorFocusField::None) {
                                ed.focusField = EditorFocusField::None;
                                PresentNow();
                            } else {
                                CloseEditor();
                            }
                            return 0;
                        }
                        if (wp == VK_BACK) {
                            if (ed.focusField == EditorFocusField::Name && !ed.draft.customName.empty()) {
                                ed.draft.customName.pop_back();
                                PresentNow();
                            } else if (ed.focusField == EditorFocusField::HexColor && !ed.hexInputBuffer.empty()) {
                                ed.hexInputBuffer.pop_back();
                                std::wstring norm = NormalizeHexColor(ed.hexInputBuffer);
                                if (!norm.empty()) {
                                    ed.draft.accentHex = norm;
                                } else if (ed.hexInputBuffer.empty()) {
                                    ed.draft.accentHex.clear();
                                }
                                PresentNow();
                            }
                            return 0;
                        }
                        if (wp == VK_TAB) {
                            ed.focusField = (ed.focusField == EditorFocusField::Name)
                                ? EditorFocusField::HexColor
                                : EditorFocusField::Name;
                            PresentNow();
                            return 0;
                        }
                        if (wp == VK_RETURN) {
                            if (ed.focusField == EditorFocusField::HexColor) {
                                std::wstring norm = NormalizeHexColor(ed.hexInputBuffer);
                                if (!norm.empty()) {
                                    ed.draft.accentHex = norm;
                                    ed.hexInputBuffer = norm;
                                }
                                ed.focusField = EditorFocusField::None;
                                PresentNow();
                            } else {
                                CommitEditorSave(false);
                            }
                            return 0;
                        }
                        return 0;
                    }

                    if (wp == VK_ESCAPE) {
                        BeginCloseOverlay(true);
                        return 0;
                    }
                    if (wp == 'E' || wp == VK_F2) {
                        if (state_.selectedSlotIndex >= 0 &&
                            static_cast<size_t>(state_.selectedSlotIndex) < state_.desktops.size()) {
                            OpenEditorForSlot(state_.selectedSlotIndex);
                        }
                        return 0;
                    }
                    if (wp == 'N') {
                        OpenNewSetupPresetEditor();
                        return 0;
                    }
                    if (wp == VK_RETURN || wp == VK_SPACE) {
                        ActivateSlot(state_.selectedSlotIndex);
                        return 0;
                    }
                    if (wp == VK_LEFT || wp == VK_RIGHT) {
                        const UINT scanCode = (static_cast<UINT>(lp) >> 16) & 0xFFu;
                        const bool physicalDown = ((GetKeyState(static_cast<int>(wp)) & 0x8000) != 0);
                        const double nowSec = std::chrono::duration<double>(
                            std::chrono::steady_clock::now().time_since_epoch()).count();
                        const int total = static_cast<int>(TotalDeckSlots());
                        if (scanCode == 0 || !physicalDown) {
                            // Touchpad/mouse scroll drivers lacking WS_HSCROLL synthesize VK_LEFT/VK_RIGHT:
                            // glide smoothly via ScrollGlideController without wrapping.
                            const int prevTarget = animator_.TargetIndex();
                            scrollController_.ApplyScroll(true, (wp == VK_RIGHT) ? +100 : -100, nowSec, animator_);
                            if (animator_.TargetIndex() != prevTarget) {
                                lastSlotChangeSec_ = nowSec;
                            }
                            state_.selectedSlotIndex = animator_.TargetIndex();
                            StartAnimTimer();
                            return 0;
                        }

                        if (total > 0) {
                            const bool isRepeat = ((lp & (static_cast<LPARAM>(1) << 30)) != 0);
                            if (wp == VK_LEFT) {
                                if (state_.selectedSlotIndex > 0) {
                                    SelectSlot(state_.selectedSlotIndex - 1);
                                } else if (!isRepeat &&
                                           (nowSec - lastSlotChangeSec_) >= 0.24 &&
                                           (nowSec - lastKeyWrapSec_) >= 0.24) {
                                    lastKeyWrapSec_ = nowSec;
                                    SelectSlot(total - 1);
                                }
                            } else {
                                if (state_.selectedSlotIndex + 1 < total) {
                                    SelectSlot(state_.selectedSlotIndex + 1);
                                } else if (!isRepeat &&
                                           (nowSec - lastSlotChangeSec_) >= 0.24 &&
                                           (nowSec - lastKeyWrapSec_) >= 0.24) {
                                    lastKeyWrapSec_ = nowSec;
                                    SelectSlot(0);
                                }
                            }
                        }
                        return 0;
                    }
                    if (wp == VK_TAB) {
                        const int total = static_cast<int>(TotalDeckSlots());
                        if (total > 0) {
                            const bool isRepeat = ((lp & (static_cast<LPARAM>(1) << 30)) != 0);
                            const bool shiftDown = ((GetKeyState(VK_SHIFT) & 0x8000) != 0);
                            const double nowSec = std::chrono::duration<double>(
                                std::chrono::steady_clock::now().time_since_epoch()).count();
                            if (shiftDown) {
                                if (state_.selectedSlotIndex > 0) {
                                    SelectSlot(state_.selectedSlotIndex - 1);
                                } else if (!isRepeat &&
                                           (nowSec - lastSlotChangeSec_) >= 0.24 &&
                                           (nowSec - lastKeyWrapSec_) >= 0.24) {
                                    lastKeyWrapSec_ = nowSec;
                                    SelectSlot(total - 1);
                                }
                            } else {
                                if (state_.selectedSlotIndex + 1 < total) {
                                    SelectSlot(state_.selectedSlotIndex + 1);
                                } else if (!isRepeat &&
                                           (nowSec - lastSlotChangeSec_) >= 0.24 &&
                                           (nowSec - lastKeyWrapSec_) >= 0.24) {
                                    lastKeyWrapSec_ = nowSec;
                                    SelectSlot(0);
                                }
                            }
                        }
                        return 0;
                    }
                }
                break;

            case WM_MOUSEACTIVATE:
                if (!animator_.IsHidden() && !animator_.IsClosing()) {
                    SetFocus(hwnd);
                    return MA_ACTIVATE;
                }
                break;

            case WM_GETDLGCODE:
                return DLGC_WANTALLKEYS | DLGC_WANTARROWS | DLGC_WANTCHARS | DLGC_WANTTAB;

            case WM_ACTIVATE:
                if (LOWORD(wp) == WA_INACTIVE) {
                    if (!animator_.IsHidden() && !animator_.IsClosing() && !browseModalOpen_) {
                        if (NowSec() >= ignoreInactiveUntilSec_) {
                            BeginCloseOverlay(false);
                        }
                    }
                    return 0;
                }
                SetFocus(hwnd);
                return DefWindowProcW(hwnd, msg, wp, lp);

            case WM_CLOSE:
                BeginCloseOverlay(true);
                return 0;

            case WM_DESTROY:
                Cleanup();
                hwnd_ = nullptr;
                PostQuitMessage(0);
                return 0;

            case WM_NCDESTROY:
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
                return DefWindowProcW(hwnd, msg, wp, lp);

            default:
                if (taskbarCreatedMsg_ != 0 && msg == taskbarCreatedMsg_) {
                    if (launchOpts_.showTrayIcon || !state_.metrics.hotkeyRegistered) {
                        trayAdded_ = false;
                        AddTrayIcon();
                    }
                    // Explorer can broadcast TaskbarCreated while virtual-desktop COM is
                    // healthy. Probe first; rebuilding the session and force-applying every
                    // desktop setup on every broadcast causes visible, needless churn.
                    const HRESULT probeHr = vdComCoreReady_ ? ProbeVdCom() : E_ABORT;
                    if (!vdComCoreReady_ || IsVdComDisconnectedHr(probeHr)) {
                        TryRecoverVdComAfterShellRestart(true);
                    }
                    return 0;
                }
                break;
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

    void SyncSlideshowTimer() {
        if (!hwnd_) return;
        const bool needTimer = profileStore_.HasAnySlideshowProfile();
        if (needTimer && !slideshowTimerActive_) {
            SetTimer(hwnd_, kSlideshowTimerId, 2000, nullptr);
            slideshowTimerActive_ = true;
        } else if (!needTimer && slideshowTimerActive_) {
            KillTimer(hwnd_, kSlideshowTimerId);
            slideshowTimerActive_ = false;
        }
    }

    void RestoreInheritWallpapersOnStartup() {
        if (!vdComCoreReady_) return;
        if (!lastSnapshotSucceeded_) return;
        const auto savedOrig = profileStore_.SessionState().originalWallpapers;
        for (const auto& [key, origWp] : savedOrig) {
            DesktopGuid gid{};
            if (!TryParseDesktopKey(key, gid)) continue;
            const bool desktopStillExists = std::any_of(
                state_.desktops.begin(), state_.desktops.end(),
                [&gid](const DesktopSnapshot& d) { return d.id == gid; });
            if (!desktopStillExists) {
                std::wstring dummy;
                profileStore_.RemoveOriginalWallpaper(key, dummy);
                continue;
            }
            auto p = profileStore_.FindByDesktop(gid, -1);
            if (!p || p->wallpaperKind == WallpaperKind::Inherit) {
                HRESULT hr = vdWorker_.Invoke([gid, wp = origWp](VdComSession& sess) {
                    return wp.empty() ? sess.ClearDesktopWallpaper(gid)
                                      : sess.SetDesktopWallpaper(gid, wp);
                });
                if (SUCCEEDED(hr)) {
                    std::wstring dummy;
                    profileStore_.RemoveOriginalWallpaper(key, dummy);
                }
            }
        }
    }

    void RestoreAllOriginalWallpapersOnUnload() {
        if (!vdComCoreReady_) return;
        RefreshSnapshot(false);
        if (!lastSnapshotSucceeded_) return;
        const auto savedOrig = profileStore_.SessionState().originalWallpapers;
        for (const auto& [key, origWp] : savedOrig) {
            DesktopGuid gid{};
            if (!TryParseDesktopKey(key, gid)) continue;
            const bool desktopStillExists = std::any_of(
                state_.desktops.begin(), state_.desktops.end(),
                [&gid](const DesktopSnapshot& d) { return d.id == gid; });
            if (!desktopStillExists) {
                std::wstring dummy;
                profileStore_.RemoveOriginalWallpaper(key, dummy);
                continue;
            }
            HRESULT hr = vdWorker_.Invoke([gid, wp = origWp](VdComSession& sess) {
                return wp.empty() ? sess.ClearDesktopWallpaper(gid)
                                  : sess.SetDesktopWallpaper(gid, wp);
            });
            if (SUCCEEDED(hr)) {
                std::wstring dummy;
                profileStore_.RemoveOriginalWallpaper(key, dummy);
            }
        }
    }

    void StartStillCacheWorker() {
        StopStillCacheWorker();
        auto shared = std::make_shared<StillCacheShared>();
        shared->targetHwnd = hwnd_;
        stillCache_ = shared;
        stillCacheThread_ = std::thread(&AppHost::StillCacheThreadLoop, shared);
    }

    void StopStillCacheWorker() {
        auto shared = stillCache_;
        bool finishedInTime = true;
        if (shared) {
            shared->abort.store(true);
            std::unique_lock<std::mutex> lk(shared->mu);
            shared->stopping = true;
            shared->targetHwnd = nullptr;
            shared->pending.clear();
            shared->cv.notify_all();
            if (stillCacheThread_.joinable()) {
                finishedInTime = shared->cv.wait_for(
                    lk, std::chrono::milliseconds(1200),
                    [&]() { return shared->finished; });
            }
        }
        if (stillCacheThread_.joinable()) {
            if (finishedInTime) {
                stillCacheThread_.join();
            } else {
                logger_.Write(L"WARN", L"StillCacheWorker stop wait timed out; detaching");
                stillCacheThread_.detach();
            }
        }
        stillCache_.reset();
    }

    void QueueBackgroundStillFrameExtract(const std::wstring& targetPath) {
        if (targetPath.empty() || cleanedUp_) return;
        auto shared = stillCache_;
        if (!shared) return;
        const std::wstring norm = NormalizePathForCompareW(targetPath);
        if (norm.empty()) return;
        std::lock_guard<std::mutex> lk(shared->mu);
        if (shared->stopping) return;
        for (const auto& seen : shared->queuedNorms) {
            if (seen == norm) return;
        }
        shared->queuedNorms.push_back(norm);
        shared->pending.push_back(targetPath);
        shared->cv.notify_one();
    }

    static void StillCacheThreadLoop(std::shared_ptr<StillCacheShared> shared) {
        if (!shared) return;
        struct FinishGuard {
            std::shared_ptr<StillCacheShared> s;
            ~FinishGuard() {
                if (s) {
                    std::lock_guard<std::mutex> lk(s->mu);
                    s->finished = true;
                    s->cv.notify_all();
                }
            }
        } finishGuard{shared};

        setup_detail::ScopedComApt com;
        for (;;) {
            std::wstring target;
            {
                std::unique_lock<std::mutex> lk(shared->mu);
                shared->cv.wait(lk, [&]() {
                    return shared->stopping || !shared->pending.empty();
                });
                if (shared->stopping) break;
                target = std::move(shared->pending.front());
                shared->pending.pop_front();
            }
            if (target.empty()) continue;
            std::wstring stillPng;
            if (EnsureLivelyStillFrameCachePath(target, stillPng, true, &shared->abort) &&
                !stillPng.empty() && FileExistsW(stillPng)) {
                HWND h = nullptr;
                bool shouldNotify = false;
                {
                    std::lock_guard<std::mutex> lk(shared->mu);
                    if (!shared->stopping) {
                        shared->done.push_back(PendingStillCacheResult{
                            NormalizePathForCompareW(target), stillPng});
                        h = shared->targetHwnd;
                        shouldNotify = true;
                    }
                }
                if (shouldNotify && h && IsWindow(h)) {
                    PostMessageW(h, kStillCacheDoneMsg, 0, 0);
                }
            }
        }
    }

    void StartAsyncMediaImport(const std::wstring& chosen, bool chooseStatic) {
        if (cleanedUp_) return;
        browseAborted_.store(true);
        if (browseWorkerThread_.joinable()) {
            browseWorkerThread_.join();
        }
        browseAborted_.store(false);
        const std::uint64_t gen = ++browseJobGen_;
        const SetupEnvironmentInfo envCopy = setupEnv_;
        HWND targetHwnd = hwnd_;

        browseWorkerThread_ = std::thread([this, envCopy, chosen, chooseStatic, gen, targetHwnd]() {
            setup_detail::ScopedComApt com;
            PendingMediaImportResult res;
            res.generation = gen;
            res.chooseStatic = chooseStatic;
            res.ready = true;

            if (chooseStatic) {
                std::wstring managedStatic;
                std::wstring finalPath = chosen;
                if (ImportStaticWallpaperToManagedStore(chosen, managedStatic, &browseAborted_) &&
                    !managedStatic.empty()) {
                    finalPath = managedStatic;
                }
                res.targetPath = finalPath;
                res.previewImagePath = finalPath;
            } else {
                LivelyWallpaperItem imported{};
                if (ImportMediaIntoLivelyLibrary(envCopy, chosen, imported, &browseAborted_) &&
                    !imported.targetPath.empty()) {
                    res.targetPath = imported.targetPath;
                    res.livelyTitle = imported.title;
                    std::wstring stillFrame = imported.thumbnailPath;
                    if (stillFrame.empty() || !FileExistsW(stillFrame)) {
                        EnsureLivelyStillFrameCachePath(imported.targetPath, stillFrame, true, &browseAborted_);
                    }
                    if (!stillFrame.empty() && FileExistsW(stillFrame)) {
                        res.previewImagePath = stillFrame;
                    }
                    res.livelyLibrary = ScanLivelyLibrary(envCopy);
                    res.copiedToLively = true;
                } else if (ToLowerW(chosen).ends_with(L"livelyinfo.json")) {
                    LivelyWallpaperItem item;
                    if (ParseLivelyInfoFile(chosen, item)) {
                        res.targetPath = item.targetPath;
                        res.livelyTitle = item.title;
                        std::wstring stillFrame = item.thumbnailPath;
                        if (stillFrame.empty() || !FileExistsW(stillFrame)) {
                            EnsureLivelyStillFrameCachePath(item.targetPath, stillFrame, true, &browseAborted_);
                        }
                        if (!stillFrame.empty() && FileExistsW(stillFrame)) {
                            res.previewImagePath = stillFrame;
                        }
                    } else {
                        res.targetPath = ParentDirW(chosen);
                    }
                } else {
                    res.targetPath = chosen;
                    res.livelyTitle = ExtractPathBaseNameW(chosen);
                    std::wstring stillFrame;
                    if (EnsureLivelyStillFrameCachePath(chosen, stillFrame, true, &browseAborted_) &&
                        !stillFrame.empty() && FileExistsW(stillFrame)) {
                        res.previewImagePath = stillFrame;
                    }
                }
            }

            {
                std::lock_guard<std::mutex> lk(browseMu_);
                browseResult_ = std::move(res);
            }
            if (!browseAborted_.load() && targetHwnd && IsWindow(targetHwnd)) {
                PostMessageW(targetHwnd, kMediaImportDoneMsg, static_cast<WPARAM>(gen), 0);
            }
        });
    }

    void Cleanup() {
        if (cleanedUp_) return;
        cleanedUp_ = true;
        StopStillCacheWorker();
        browseAborted_.store(true);
        ++browseJobGen_;
        if (browseWorkerThread_.joinable()) {
            browseWorkerThread_.join();
        }
        if (hwnd_) {
            KillAnimTimer();
            KillTimer(hwnd_, kStartupSyncTimerId);
            KillTimer(hwnd_, kRainmeterManageTimerId);
            if (slideshowTimerActive_) {
                KillTimer(hwnd_, kSlideshowTimerId);
                slideshowTimerActive_ = false;
            }
            if (state_.metrics.hotkeyRegistered) {
                UnregisterHotKey(hwnd_, kHotkeyId);
                state_.metrics.hotkeyRegistered = false;
            }
            RemoveTrayIcon();
        }
        auto rev = applyWorker_.RevertBaselineForUnload();
        applyWorker_.Stop();
        RestoreAllOriginalWallpapersOnUnload();
        profileStore_.FinalizeUnloadSessionState(rev.rainmeterRestored, rev.livelyRestored);
        renderer_.Shutdown();
        if (vdNotifState_) {
            vdNotifState_->stopped.store(true);
            std::lock_guard<std::mutex> lk(vdNotifState_->mu);
            vdNotifState_->targetHwnd = nullptr;
        }
        vdWorker_.Stop();
    }

    HINSTANCE hInst_ = nullptr;
    HWND hwnd_ = nullptr;
    HWND prevForegroundHwnd_ = nullptr;
    bool classRegistered_ = false;
    bool pendingRestoreFocus_ = false;
    bool trayAdded_ = false;
    bool cleanedUp_ = false;
    bool browseModalOpen_ = false;
    bool animTimerActive_ = false;
    bool slideshowTimerActive_ = false;
    bool pointerDown_ = false;
    bool isDragging_ = false;
    float dragStartX_ = 0.0f;
    float dragLastX_ = 0.0f;
    float dragStartFocus_ = 0.0f;
    float dragVelSlotsPerSec_ = 0.0f;
    bool hasMousePos_ = false;
    int hitDownSlot_ = -1;
    ScrollGlideController scrollController_{};
    double lastKeyWrapSec_ = -1.0;
    double lastSlotChangeSec_ = -1.0;
    double lastSnapshotRefreshSec_ = -1.0;
    bool lastSnapshotSucceeded_ = false;
    double ignoreInactiveUntilSec_ = -1.0;
    BYTE lastAlphaByte_ = 0;
    POINT lastMousePos_{};
    UINT widthPx_ = 0;
    UINT heightPx_ = 0;

    LiveSettingsCallback liveSettingsCb_;
    WindowHandleCallback windowHandleCb_;
    SettingsGenerationCallback settingsGenCb_;
    StopRequestedCallback stopRequestedCb_;
    std::uint64_t initialSettingsGen_ = 0;
    std::uint64_t browseJobGen_ = 0;
    std::atomic<bool> browseAborted_{false};
    std::mutex browseMu_;
    PendingMediaImportResult browseResult_{};
    std::thread browseWorkerThread_;
    std::shared_ptr<StillCacheShared> stillCache_;
    std::thread stillCacheThread_;
    AppLaunchOptions launchOpts_;
    ParsedHotkey parsedHotkey_;
    AppLogger logger_;
    SetupEnvironmentInfo setupEnv_;
    ProfileStore profileStore_;
    SetupApplyWorker applyWorker_;
    DesktopGuid lastObservedCurrentId_{};
    std::shared_ptr<VdNotifShared> vdNotifState_;
    VdComSession::NotificationSink::Callback vdNotifCb_;
    UINT taskbarCreatedMsg_ = 0;
    bool vdComCoreReady_ = false;
    bool vdComAllReady_ = false;
    bool startupLivelySeenRunning_ = false;
    bool startupRmSeenRunning_ = false;
    bool startupInitApplied_ = false;
    int startupWatchTicks_ = 0;
    int startupLivelyReassertDelayTicks_ = 0;
    bool pendingRainmeterManage_ = false;
    int pendingRainmeterManageAttempts_ = 0;
    std::unordered_map<std::wstring, SlideshowDesktopState> slideshowStates_;
    StaComWorker vdWorker_;
    D2dRenderer renderer_;
    DeckAnimator animator_;
    OverlayRenderState state_;
    std::chrono::steady_clock::time_point lastTick_{};
    std::chrono::steady_clock::time_point dragLastTime_{};
};

}  // namespace al
namespace {

std::mutex g_settingsMu;
wchar_t g_hotkeySpec[128] = L"Ctrl+Alt+Space";
bool g_showTrayIcon = true;
al::OverlayPreferences g_prefs{};
HWND g_hostHwnd = nullptr;
std::atomic<bool> g_stopRequested{false};
std::atomic<std::uint64_t> g_settingsGeneration{0};
[[clang::no_destroy]] std::optional<std::thread> g_workerThread;

void LoadModSettingsLocked() {
    auto rawHotkey = WindhawkUtils::StringSetting::make(L"hotkey");
    const std::wstring trimmed = rawHotkey ? al::TrimW(rawHotkey.get()) : std::wstring(L"Ctrl+Alt+Space");
    std::wcsncpy(g_hotkeySpec, trimmed.c_str(), ARRAYSIZE(g_hotkeySpec) - 1);
    g_hotkeySpec[ARRAYSIZE(g_hotkeySpec) - 1] = L'\0';
    g_showTrayIcon = (Wh_GetIntSetting(L"showTrayIcon") != 0);

    al::OverlayPreferences p;
    auto rawTheme = WindhawkUtils::StringSetting::make(L"themeMode");
    if (rawTheme) {
        p.themeMode = al::ParseThemeMode(rawTheme.get());
    }
    p.glassOpacityPct = Wh_GetIntSetting(L"glassOpacity");
    p.animationSpeedPct = Wh_GetIntSetting(L"animationSpeed");
    p.cardScalePct = Wh_GetIntSetting(L"cardScale");
    p.cardSkewPct = Wh_GetIntSetting(L"cardSkew");
    p.cardSpacingPct = Wh_GetIntSetting(L"cardSpacing");
    p.showWindowPreviews = (Wh_GetIntSetting(L"showWindowPreviews") != 0);
    p.showAppDock = (Wh_GetIntSetting(L"showAppDock") != 0);
    p.fullscreenSuppression = (Wh_GetIntSetting(L"fullscreenSuppression") != 0);
    p.syncExternalSwitches = (Wh_GetIntSetting(L"syncExternalSwitches") != 0);
    p.slideshowIntervalSec = Wh_GetIntSetting(L"slideshowInterval");
    p.slideshowShuffle = (Wh_GetIntSetting(L"slideshowShuffle") != 0);
    g_prefs = p.Clamped();
}

void ModWorkerMain(HINSTANCE modInst) {
    if (g_stopRequested.load()) {
        return;
    }

    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    {
        al::AppLaunchOptions opts;
        std::uint64_t initGen = 0;
        {
            std::lock_guard<std::mutex> lk(g_settingsMu);
            opts.hotkeySpec = g_hotkeySpec;
            opts.showTrayIcon = g_showTrayIcon;
            opts.prefs = g_prefs;
            initGen = g_settingsGeneration.load();
        }

        al::AppHost host;
        host.SetStopRequestedCallback([]() {
            return g_stopRequested.load();
        });
        host.SetSettingsGenerationTracker([]() {
            return g_settingsGeneration.load();
        }, initGen);
        host.SetLiveSettingsCallback([](std::wstring& outHotkeySpec, bool& outShowTrayIcon, al::OverlayPreferences& outPrefs) {
            std::lock_guard<std::mutex> lk(g_settingsMu);
            outHotkeySpec = g_hotkeySpec;
            outShowTrayIcon = g_showTrayIcon;
            outPrefs = g_prefs;
        });
        host.SetWindowHandleCallback([](HWND hwnd) {
            bool shouldCloseEarly = false;
            {
                std::lock_guard<std::mutex> lk(g_settingsMu);
                g_hostHwnd = hwnd;
                shouldCloseEarly = (hwnd != nullptr && g_stopRequested.load());
            }
            if (shouldCloseEarly) {
                PostMessageW(hwnd, al::AppHost::kExternalShutdownMsg, 0, 0);
            }
        });

        Wh_Log(L"SceneDeck: starting host (hotkey=%ls)", opts.hotkeySpec.c_str());
        int rc = host.Run(modInst, opts);
        Wh_Log(L"SceneDeck: host stopped (rc=%d)", rc);

        {
            std::lock_guard<std::mutex> lk(g_settingsMu);
            g_hostHwnd = nullptr;
        }
    }

    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }
}

}  // namespace

BOOL WhTool_ModInit() {
    g_stopRequested.store(false);
    {
        std::lock_guard<std::mutex> lk(g_settingsMu);
        g_hostHwnd = nullptr;
        LoadModSettingsLocked();
    }

    HINSTANCE modInst = GetModuleHandleW(nullptr);
    g_workerThread.emplace(ModWorkerMain, modInst);
    return TRUE;
}

void WhTool_ModUninit() {
    g_stopRequested.store(true);
    HWND hw = nullptr;
    {
        std::lock_guard<std::mutex> lk(g_settingsMu);
        hw = g_hostHwnd;
    }
    if (hw && IsWindow(hw)) {
        PostMessageW(hw, al::AppHost::kExternalShutdownMsg, 0, 0);
    }
    if (g_workerThread && g_workerThread->joinable()) {
        g_workerThread->join();
    }
    g_workerThread.reset();
}

void WhTool_ModSettingsChanged() {
    HWND hw = nullptr;
    {
        std::lock_guard<std::mutex> lk(g_settingsMu);
        LoadModSettingsLocked();
        g_settingsGeneration.fetch_add(1);
        hw = g_hostHwnd;
    }
    if (hw && IsWindow(hw)) {
        PostMessageW(hw, al::AppHost::kReloadSettingsMsg, 0, 0);
    }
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
