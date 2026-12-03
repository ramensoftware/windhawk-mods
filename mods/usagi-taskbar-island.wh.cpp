// ==WindhawkMod==
// @id              usagi-taskbar-island
// @name            Usagi Taskbar Island
// @description     Modular Liquid Glass & Fluent Design taskbar island for Windows 11 with a standalone Studio UI, Audio Visualizer, Popup Player, VK Music Bridge, and WireGuard VPN toggle.
// @version         2.0.0
// @author          usagi
// @github          https://github.com/usagi-dead
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lole32 -loleaut32 -lruntimeobject -luuid -luser32 -lgdi32 -lwindowsapp -lshell32 -lshlwapi -lshcore -ladvapi32 -ldwmapi -lwindowscodecs -lws2_32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Usagi Taskbar Island

![Liquid Glass Popup Player](https://raw.githubusercontent.com/usagi-dead/usagi-taskbar-island/main/screenshots/2.png)

A modular **Liquid Glass** & **Fluent Design** island for the **Windows 11 taskbar**, combining a customizable **Media Bar**, **Full-View Popup Player**, real-time **WASAPI Audio Visualizer**, **WireGuard / AmneziaWG VPN Toggle**, and a standalone **Usagi Island Studio** window with live preview.

---

## Visual Showcase

| Style | Preview |
|---|---|
| **Liquid Glass** (Unified Pill) | ![Liquid Glass Taskbar](https://raw.githubusercontent.com/usagi-dead/usagi-taskbar-island/main/screenshots/1.png) |
| **Dynamic Contrast** (Unified Pill) | ![Dynamic Contrast](https://raw.githubusercontent.com/usagi-dead/usagi-taskbar-island/main/screenshots/3.png) |
| **Separate Capsules** (Media & VPN Apart) | ![Separate Capsules](https://raw.githubusercontent.com/usagi-dead/usagi-taskbar-island/main/screenshots/5.png) |
| **Minimal Solid Popup** | ![Minimal Solid Popup](https://raw.githubusercontent.com/usagi-dead/usagi-taskbar-island/main/screenshots/6.png) |

---

## Key Features

- **Standalone Customization Studio (`Usagi Island Studio`):**
  - Right-click the island (`Island Settings...`), click the sliders icon inside the Popup Player, or toggle **Open Customization Studio window on Save** in Windhawk settings.
  - Native Windows 11 Mica XAML window accented with your Windows system color, featuring 5 one-click visual presets, live sliders, color swatches, and an in-app **EN / RU** language switch.
  - Visual settings apply in real time and save to Windhawk's per-mod storage folder (`settings.json`).
- **Distinct Surface Materials & Presets:**
  - **Liquid Glass** (persistent multi-monitor `CompositionHostBackdropBrush` + `ACCENT_ENABLE_HOSTBACKDROP`, diagonal specular rim light, inner frosted sub-card, WIC cover-art dominant color extraction, and GPU `DropShadow` seek glow).
  - **Transparent Borderless** (zero fill/borders on the taskbar with spring hover-reveal transport controls on the left or right).
  - **Pure Blur**, **Fluent Acrylic**, **Frosted Glass**, **Dynamic Contrast**, and **Minimal Solid**.
- **Real-Time WASAPI Audio Visualizer:**
  - 512-pt radix-2 FFT loopback spectrum analyzer with **0% CPU usage** when paused or disabled.
  - Independent styles (**Mirrored Center**, **Spectrum Bars**, **Smooth Wave**) and placements for the taskbar and popup player.
- **WireGuard / AmneziaWG VPN Toggle & Optional VK Music Bridge:**
  - By default, clicking the VPN button toggles the tunnel using a standard UAC elevation prompt without creating persistent system tasks.
  - *(Optional Passwordless Toggle)* Right-click the VPN button → **"Setup / update passwordless toggle (1 time)"** to register `WindhawkVPN_Start` and `WindhawkVPN_Stop` (`/sc ONCE /rl HIGHEST`) in Windows Task Scheduler.
    - **Persistence & security note:** These scheduled tasks remain in Windows Task Scheduler even after the mod is disabled or uninstalled, and any process in your user session can trigger them to install/uninstall the configured `.conf` elevated — always store your `.conf` file in a folder writable only by Administrators.
    - **Cleanup:** Right-click the VPN button → **"Remove passwordless tasks (cleanup)"**, or run elevated: `schtasks /delete /tn WindhawkVPN_Start /f` and `schtasks /delete /tn WindhawkVPN_Stop /f`.
  - Optional loopback VK Music bridge (`127.0.0.1:49321`, disabled by default, requires a shared secret token) for two-way Shuffle, Repeat, and Library sync.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Island:
  - enableMediaPlayer: true
    $name: Enable Media Player module
  - enableVpnButton: true
    $name: Enable VPN button module
  - monitorMode: "single"
    $name: Monitor display mode
    $options:
    - "single": "Single monitor"
    - "all": "All monitors"
  - monitor: 1
    $name: Monitor number (for Single monitor mode)
    $description: "1 = Primary monitor, 2 = Second monitor, etc."
  - openSettingsWindow: false
    $name: Open Customization Studio window on Save
    $description: "Toggle this switch and click Save to open Usagi Island Studio (also accessible anytime via Right-Click on the island -> Island Settings)."
  $name: Core Modules & Monitor

- Connections:
  - wireguardExePath: "C:\\Program Files\\WireGuard\\wireguard.exe"
    $name: Path to wireguard.exe
  - configPath: ""
    $name: Path to WireGuard .conf file
    $description: "Full path to your WireGuard / AmneziaWG .conf file."
  - enableVkBridge: false
    $name: Enable VK Music HTTP Bridge (Shuffle, Repeat, Library)
  - vkBridgePort: 49321
    $name: VK Bridge local port
  - vkBridgeToken: ""
    $name: VK Bridge secret token
    $description: "Set the exact same secret string in vk-music-bridge.user.js."
  $name: VPN & VK Bridge Paths
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <ws2tcpip.h>
#include <unknwn.h>

#undef GetCurrentTime
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <windows.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <dwmapi.h>
#include <wincodec.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <ole2.h>
#include <oleauto.h>
#include <taskschd.h>
#include <winsvc.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <shcore.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cwctype>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Media::Animation;

namespace {

constexpr wchar_t kIslandRootName[]      = L"UsagiTaskbarIsland";
constexpr wchar_t kTaskStartName[]       = L"WindhawkVPN_Start";
constexpr wchar_t kTaskStopName[]        = L"WindhawkVPN_Stop";
constexpr wchar_t kSettingsWndClass[]    = L"UsagiIslandStudioWnd";
constexpr UINT    kNotifIconId           = 0x7788A0;
constexpr int     kMaxVisualizerBands    = 32;
constexpr double  kPi                    = 3.14159265358979323846;

enum class VpnState {
    Disconnected = 0,
    Transitioning = 1,
    Connected = 2
};

enum class RepeatMode {
    Off = 0,
    All = 1,
    One = 2
};

enum class MediaCommand {
    None = 0,
    Prev = 1,
    PlayPause = 2,
    Next = 3,
    Stop = 4,
    Rewind5 = 5,
    Forward5 = 6,
    ToggleShuffle = 7,
    CycleRepeat = 8,
    SetRepeatOff = 9,
    SetRepeatAll = 10,
    SetRepeatOne = 11,
    ToggleLike = 12,
    Seek = 13,
    SwitchNextSession = 14,
    SwitchToSession = 15
};

struct SessionInfo {
    std::wstring aumid;
    std::wstring label;
    bool         isPlaying = false;
};

struct MediaSnapshot {
    bool                     hasMedia = false;
    bool                     isPlaying = false;
    std::wstring             title;
    std::wstring             artist;
    std::wstring             activeAumid;
    int64_t                  positionTicks = 0;
    int64_t                  timelineBasePosTicks = 0;
    ULONGLONG                timelineAnchorTickMs = 0;
    int64_t                  durationTicks = 0;
    bool                     shuffleEnabled = false;
    RepeatMode               repeatMode = RepeatMode::Off;
    bool                     inLibrary = false;
    bool                     vkBridgeConnected = false;
    std::shared_ptr<const std::vector<BYTE>> thumbnailBytes;
    uint64_t                 thumbnailHash = 0;
    bool                     hasDominantColor = false;
    winrt::Windows::UI::Color dominantColor{0xFF, 0x4C, 0xC2, 0xFF};
    std::vector<SessionInfo> sessions;
};

struct VisualizerSnapshot {
    std::array<float, kMaxVisualizerBands> bands{};
    float     bassLevel = 0.0f;
    float     overallLevel = 0.0f;
    ULONGLONG updateTickMs = 0;
};

struct IslandSettings {
    // Windhawk-managed core switches & paths
    bool         enableMediaPlayer = true;
    bool         enableVpnButton   = true;
    std::wstring monitorMode       = L"single";
    int          monitor           = 1;
    std::wstring wgExePath         = L"C:\\Program Files\\WireGuard\\wireguard.exe";
    std::wstring configPath        = L"";
    std::wstring tunnelName        = L"";
    bool         enableVkBridge    = false;
    int          vkBridgePort      = 49321;
    std::wstring vkBridgeToken     = L"";

    // Active preset & Studio UI language ("auto", "en", "ru")
    std::wstring activePreset      = L"liquid_glass";
    std::wstring uiLanguage        = L"en";

    // Island Container & Surface
    std::wstring position          = L"taskbar_left_edge";
    int          edgeMargin        = 6;
    int          islandHeight      = 38;
    int          islandCornerRadius = 11;
    std::wstring capsuleMode       = L"unified";
    // "media_first", "vpn_first"
    std::wstring moduleOrder       = L"media_first";
    int          moduleSpacing     = 6;
    bool         showModuleDivider = false;
    // "liquid_glass", "transparent", "pure_blur", "acrylic", "frosted", "fluent_card", "contrast", "accent", "solid"
    std::wstring backgroundStyle   = L"liquid_glass";
    std::wstring backgroundColorRaw = L"auto";
    bool         hasCustomBgColor  = false;
    winrt::Windows::UI::Color backgroundColor{0xFF, 0x20, 0x22, 0x28};
    int          backgroundOpacity = 58;
    bool         showBorder        = true;
    bool         enableShadow      = true;
    bool         islandCoverTint   = true;

    // Media Bar (Taskbar)
    bool         mediaShowAlbumArt     = true;
    int          mediaArtSize          = 28;
    int          mediaArtRadius        = 7;
    bool         mediaAdaptiveArtWidth = false;
    bool         mediaShrinkArtOnPause = true;
    bool         mediaShowTitle        = true;
    bool         mediaShowArtist       = true;
    int          mediaTextWidth        = 136;
    int          mediaElementSpacing   = 8;
    bool         mediaPadSync          = true;
    int          mediaPadLeft          = 6;
    int          mediaPadRight         = 6;
    int          mediaTitleFontSize    = 12;
    int          mediaArtistFontSize   = 10;
    bool         mediaTitleMarquee     = false;
    bool         mediaArtistMarquee    = false;
    bool         mediaShowPlaybackBtns = true;
    bool         mediaShowShuffleBtn   = false;
    bool         mediaShowRepeatBtn    = false;
    bool         mediaShowLikeBtn      = false;
    std::wstring mediaButtonOrder      = L"prev, play, next, shuffle, repeat, like";
    // "always", "hover", "hidden"
    std::wstring mediaControlsReveal   = L"always";
    // "right", "left"
    std::wstring mediaControlsSide     = L"right";
    int          mediaHoverDelayMs     = 150; // delay before hover-reveal expands (0..1500 ms)
    // "auto", "cover", "custom"
    std::wstring mediaColorMode        = L"auto";
    winrt::Windows::UI::Color mediaTextColor{0xFF, 0xFF, 0xFF, 0xFF};
    winrt::Windows::UI::Color mediaArtistColor{0xFF, 0xC4, 0xC8, 0xD0};
    winrt::Windows::UI::Color mediaButtonColor{0xFF, 0xFF, 0xFF, 0xFF};
    winrt::Windows::UI::Color mediaAccentColor{0xFF, 0x5C, 0xC8, 0xFF};
    // "auto", "subtle", "dark", "light", "off"
    std::wstring mediaHoverEffect      = L"subtle";
    bool         mediaEnableCtxMenu    = true;
    std::wstring mediaWheelAction      = L"none";
    // "popup", "play_pause"
    std::wstring mediaArtClickAction   = L"popup";

    // Mini-Player Popup (Full View)
    bool         mediaEnableMiniPlayer    = true;
    // "liquid_glass", "pure_blur", "translucent", "acrylic", "frosted", "smoke", "accent_glass", "solid"
    std::wstring miniPlayerWindowStyle    = L"liquid_glass";
    int          miniPlayerWidth          = 312;
    int          miniPlayerCornerRadius   = 22;
    bool         miniPlayerShowBorder     = true;
    int          miniPlayerTintOpacity    = 32;
    bool         miniPlayerInnerSubCard   = true;
    bool         miniPlayerAutoCoverAccent = true;
    bool         miniPlayerSeekGlow       = true;
    int          miniPlayerSeekHeight     = 4;
    bool         miniPlayerShowSessionBar = true;
    bool         miniPlayerShowArt        = true;
    int          miniPlayerArtRadius      = 15;
    bool         miniPlayerAdaptiveArt    = true;
    bool         miniPlayerShowArtist     = true;
    bool         miniPlayerShowLike       = true;
    bool         miniPlayerShowSeekBar    = true;
    bool         miniPlayerShowShuffle    = true;
    bool         miniPlayerShowRepeat     = true;
    bool         miniPlayerShowGearBtn    = true;
    std::wstring miniPlayerPlacement      = L"near";
    int          miniPlayerTaskbarGap     = 8;
    std::wstring miniPlayerHAlign         = L"left";
    std::wstring miniPlayerVAlign         = L"bottom";
    // "immersive_spring", "fluent_smooth", "snappy", "off"
    std::wstring miniPlayerOpenAnim       = L"immersive_spring";

    // Audio Visualizer & Motion
    bool         visTaskbarEnabled        = false;
    // "inline", "background", "art_glow"
    std::wstring visTaskbarPlacement      = L"inline";
    // "full", "text" (for background placement)
    std::wstring visTaskbarBgScope        = L"full";
    int          visTaskbarWidth          = 30;
    // "bars", "wave", "mirrored"
    std::wstring visTaskbarStyle          = L"bars";
    bool         visPopupEnabled          = true;
    // "below_art", "over_art", "subcard_bg"
    std::wstring visPopupPlacement        = L"below_art";
    // "bottom", "center", "full" (for over_art placement)
    std::wstring visOverArtAlign          = L"bottom";
    int          visPopupHeight           = 28;
    bool         visPopupEdgeToEdge       = true;
    // "bars", "wave", "mirrored"
    std::wstring visPopupStyle            = L"mirrored";
    int          visBarCount              = 12;
    int          visBarWidth              = 0;   // 0 = auto, 1..12 px
    int          visBarCornerRadius       = 2;
    int          visSensitivity           = 125; // percent 20..300
    int          visSmoothing             = 68;  // percent 10..95
    // "cover", "accent", "text", "gradient", "custom"
    std::wstring visColorMode             = L"cover";
    winrt::Windows::UI::Color visCustomColor{0xFF, 0x60, 0xCD, 0xFF};
    bool         visHideWhenPaused        = true;

    // Motion / Animations: "immersive_spring", "fluent_smooth", "snappy", "off"
    std::wstring animationProfile         = L"immersive_spring";

    // VPN Appearance & Behavior
    bool         showNotifications        = true;
    bool         silentNotifications      = true;
    bool         showTooltip              = false;
    bool         enableContextMenu        = true;
    std::wstring vpnButtonSize            = L"normal";
    bool         showIcon                 = true;
    std::wstring iconConnected            = L"shield_solid";
    std::wstring iconDisconnected         = L"shield";
    std::wstring iconColorConnectedRaw    = L"#FFFFFF";
    std::wstring iconColorTransitioningRaw = L"#F39C12";
    std::wstring iconColorDisconnectedRaw = L"auto";
    bool         hasIconColorConnected     = true;
    bool         hasIconColorTransitioning = true;
    bool         hasIconColorDisconnected  = false;
    winrt::Windows::UI::Color iconColorConnected{0xFF, 0xFF, 0xFF, 0xFF};
    winrt::Windows::UI::Color iconColorTransitioning{0xFF, 0xF3, 0x9C, 0x12};
    winrt::Windows::UI::Color iconColorDisconnected{0xFF, 0xFF, 0xFF, 0xFF};
    bool         showText                 = true;
    std::wstring textConnected            = L"VPN ON";
    std::wstring textDisconnected         = L"VPN OFF";
    int          fontSize                 = 12;
    std::wstring fontWeight               = L"medium";
    std::wstring textColorMode            = L"auto";
    winrt::Windows::UI::Color textColorConnected{0xFF, 0xFF, 0xFF, 0xFF};
    winrt::Windows::UI::Color textColorDisconnected{0xFF, 0xD0, 0xD0, 0xD0};
    bool         showStatusDot            = true;
    std::wstring dotPosition              = L"right";
    winrt::Windows::UI::Color colorConnected{0xFF, 0x2E, 0xCC, 0x71};
    winrt::Windows::UI::Color colorTransitioning{0xFF, 0xF3, 0x9C, 0x12};
    winrt::Windows::UI::Color colorDisconnected{0x90, 0x95, 0xA5, 0xA6};
};

// ===========================================================================
// STRING, COLOR & PRESET UTILITIES
// ===========================================================================
std::atomic<int> g_uiLangOverride{1}; // 0 = auto, 1 = en, 2 = ru

bool IsRussianUi() {
    const int mode = g_uiLangOverride.load();
    if (mode == 2) return true;
    if (mode == 1) return false;
    static const bool kIsRu = (PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_RUSSIAN);
    return kIsRu;
}

void SyncUiLanguageAtomic(std::wstring_view lang) {
    if (lang == L"ru") g_uiLangOverride.store(2);
    else if (lang == L"auto") g_uiLangOverride.store(0);
    else g_uiLangOverride.store(1);
}

std::wstring ToLower(std::wstring s) {
    for (auto& ch : s) {
        ch = static_cast<wchar_t>(towlower(ch));
    }
    return s;
}

std::wstring Trim(std::wstring_view sv) {
    size_t first = sv.find_first_not_of(L" \t\r\n");
    if (first == std::wstring_view::npos) return {};
    size_t last = sv.find_last_not_of(L" \t\r\n");
    return std::wstring(sv.substr(first, last - first + 1));
}

std::wstring StripQuotes(std::wstring s) {
    s = Trim(s);
    if (s.size() >= 2 && s.front() == L'"' && s.back() == L'"') {
        s = s.substr(1, s.size() - 2);
    }
    return Trim(s);
}

std::wstring ExtractTunnelNameFromPath(std::wstring path) {
    path = StripQuotes(std::move(path));
    size_t slash = path.find_last_of(L"\\/");
    std::wstring file = (slash != std::wstring::npos) ? path.substr(slash + 1) : path;
    if (file.size() > 6 && _wcsicmp(file.c_str() + file.size() - 6, L".dpapi") == 0) {
        file.resize(file.size() - 6);
    }
    if (file.size() > 5 && _wcsicmp(file.c_str() + file.size() - 5, L".conf") == 0) {
        file.resize(file.size() - 5);
    }
    return file;
}

std::string WideToUtf8(std::wstring_view ws) {
    if (ws.empty()) return {};
    const int needed = WideCharToMultiByte(
        CP_UTF8, 0, ws.data(), static_cast<int>(ws.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(static_cast<size_t>(needed), '\0');
    WideCharToMultiByte(
        CP_UTF8, 0, ws.data(), static_cast<int>(ws.size()), out.data(), needed, nullptr, nullptr);
    return out;
}

std::wstring Utf8ToWide(std::string_view sv) {
    if (sv.empty()) return {};
    const int needed = MultiByteToWideChar(
        CP_UTF8, 0, sv.data(), static_cast<int>(sv.size()), nullptr, 0);
    if (needed <= 0) return {};
    std::wstring out(static_cast<size_t>(needed), L'\0');
    MultiByteToWideChar(
        CP_UTF8, 0, sv.data(), static_cast<int>(sv.size()), out.data(), needed);
    return out;
}

bool HexDigitVal(wchar_t c, BYTE& out) {
    if (c >= L'0' && c <= L'9') { out = static_cast<BYTE>(c - L'0'); return true; }
    if (c >= L'a' && c <= L'f') { out = static_cast<BYTE>(10 + c - L'a'); return true; }
    if (c >= L'A' && c <= L'F') { out = static_cast<BYTE>(10 + c - L'A'); return true; }
    return false;
}

bool ParseHexByte(std::wstring_view sv, size_t offset, BYTE& out) {
    BYTE hi = 0, lo = 0;
    if (!HexDigitVal(sv[offset], hi) || !HexDigitVal(sv[offset + 1], lo)) return false;
    out = static_cast<BYTE>((hi << 4) | lo);
    return true;
}

bool TryParseColor(std::wstring_view raw, winrt::Windows::UI::Color& out) {
    std::wstring s = Trim(raw);
    if (s.empty()) return false;

    auto asciiLower = [](std::wstring_view v) {
        std::wstring res(v);
        for (wchar_t& c : res) {
            if (c >= L'A' && c <= L'Z') c = static_cast<wchar_t>(c - L'A' + L'a');
        }
        return res;
    };

    bool hadRgba = false;
    bool hadCssFunc = false;
    std::wstring low = asciiLower(s);
    if (low.rfind(L"rgba", 0) == 0 && s.size() > 4 && (s[4] == L'(' || s[4] == L' ')) {
        hadRgba = true;
        hadCssFunc = true;
        s.erase(0, 4);
    } else if (low.rfind(L"rgb", 0) == 0 && s.size() > 3 && (s[3] == L'(' || s[3] == L' ')) {
        hadCssFunc = true;
        s.erase(0, 3);
    }
    s = Trim(s);
    if (s.empty()) return false;

    if (!hadCssFunc && s.front() == L'#') {
        s.erase(s.begin());
    }

    if (!hadCssFunc && s.find_first_of(L" ,;\t()") == std::wstring::npos) {
        if (s.size() == 3) {
            BYTE r = 0, g = 0, b = 0;
            if (HexDigitVal(s[0], r) && HexDigitVal(s[1], g) && HexDigitVal(s[2], b)) {
                out = {0xFF, static_cast<BYTE>(r * 17), static_cast<BYTE>(g * 17), static_cast<BYTE>(b * 17)};
                return true;
            }
            return false;
        }
        if (s.size() == 4) {
            BYTE a = 0, r = 0, g = 0, b = 0;
            if (HexDigitVal(s[0], a) && HexDigitVal(s[1], r) &&
                HexDigitVal(s[2], g) && HexDigitVal(s[3], b)) {
                out = {static_cast<BYTE>(a * 17), static_cast<BYTE>(r * 17),
                       static_cast<BYTE>(g * 17), static_cast<BYTE>(b * 17)};
                return true;
            }
            return false;
        }
        if (s.size() == 6) {
            BYTE r = 0, g = 0, b = 0;
            if (ParseHexByte(s, 0, r) && ParseHexByte(s, 2, g) && ParseHexByte(s, 4, b)) {
                out = {0xFF, r, g, b};
                return true;
            }
            return false;
        }
        if (s.size() == 8) {
            BYTE a = 0, r = 0, g = 0, b = 0;
            if (ParseHexByte(s, 0, a) && ParseHexByte(s, 2, r) &&
                ParseHexByte(s, 4, g) && ParseHexByte(s, 6, b)) {
                out = {a, r, g, b};
                return true;
            }
            return false;
        }
    }

    std::vector<double> parts;
    size_t pos = 0;
    while (pos < s.size()) {
        size_t start = s.find_first_not_of(L" ,;\t()", pos);
        if (start == std::wstring::npos) break;
        size_t end = s.find_first_of(L" ,;\t()", start);
        std::wstring tok = s.substr(start, end == std::wstring::npos ? std::wstring::npos : end - start);
        try {
            parts.push_back(std::stod(tok));
        } catch (...) {
            return false;
        }
        if (end == std::wstring::npos) break;
        pos = end + 1;
    }

    if (parts.size() == 3) {
        out = {
            0xFF,
            static_cast<BYTE>(std::clamp(static_cast<int>(parts[0] + 0.5), 0, 255)),
            static_cast<BYTE>(std::clamp(static_cast<int>(parts[1] + 0.5), 0, 255)),
            static_cast<BYTE>(std::clamp(static_cast<int>(parts[2] + 0.5), 0, 255))
        };
        return true;
    }
    if (parts.size() == 4) {
        if (hadRgba) {
            const double alphaVal = (parts[3] >= 0.0 && parts[3] <= 1.0)
                ? (parts[3] * 255.0)
                : parts[3];
            out = {
                static_cast<BYTE>(std::clamp(static_cast<int>(alphaVal + 0.5), 0, 255)),
                static_cast<BYTE>(std::clamp(static_cast<int>(parts[0] + 0.5), 0, 255)),
                static_cast<BYTE>(std::clamp(static_cast<int>(parts[1] + 0.5), 0, 255)),
                static_cast<BYTE>(std::clamp(static_cast<int>(parts[2] + 0.5), 0, 255))
            };
        } else {
            out = {
                static_cast<BYTE>(std::clamp(static_cast<int>(parts[0] + 0.5), 0, 255)),
                static_cast<BYTE>(std::clamp(static_cast<int>(parts[1] + 0.5), 0, 255)),
                static_cast<BYTE>(std::clamp(static_cast<int>(parts[2] + 0.5), 0, 255)),
                static_cast<BYTE>(std::clamp(static_cast<int>(parts[3] + 0.5), 0, 255))
            };
        }
        return true;
    }
    return false;
}

winrt::Windows::UI::Color ParseColor(std::wstring_view raw, winrt::Windows::UI::Color fallback) {
    winrt::Windows::UI::Color parsed{};
    return TryParseColor(raw, parsed) ? parsed : fallback;
}

bool TryParseCustomColor(std::wstring_view raw, winrt::Windows::UI::Color& out) {
    std::wstring s = Trim(raw);
    if (s.empty()) return false;
    std::wstring low = ToLower(s);
    if (low == L"auto" || low == L"default" || low == L"none") {
        return false;
    }
    return TryParseColor(s, out);
}

std::wstring ColorToHex(winrt::Windows::UI::Color c, bool includeAlpha = false) {
    wchar_t buf[16]{};
    if (includeAlpha && c.A != 0xFF) {
        swprintf_s(buf, L"#%02X%02X%02X%02X", c.A, c.R, c.G, c.B);
    } else {
        swprintf_s(buf, L"#%02X%02X%02X", c.R, c.G, c.B);
    }
    return buf;
}

winrt::Windows::UI::Color MixColor(winrt::Windows::UI::Color a, winrt::Windows::UI::Color b, double t) {
    t = std::clamp(t, 0.0, 1.0);
    auto mixCh = [t](BYTE x, BYTE y) -> BYTE {
        return static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(x * (1.0 - t) + y * t)), 0, 255));
    };
    return {mixCh(a.A, b.A), mixCh(a.R, b.R), mixCh(a.G, b.G), mixCh(a.B, b.B)};
}

void SyncDerivedColorFlags(IslandSettings& s) {
    s.hasCustomBgColor = TryParseCustomColor(s.backgroundColorRaw, s.backgroundColor);
    s.hasIconColorConnected = TryParseCustomColor(s.iconColorConnectedRaw, s.iconColorConnected);
    s.hasIconColorTransitioning = TryParseCustomColor(s.iconColorTransitioningRaw, s.iconColorTransitioning);
    s.hasIconColorDisconnected = TryParseCustomColor(s.iconColorDisconnectedRaw, s.iconColorDisconnected);
}

void ApplyVisualPreset(IslandSettings& s, std::wstring_view presetId) {
    s.activePreset = std::wstring(presetId);
    if (presetId == L"liquid_glass") {
        s.islandHeight = 38;
        s.islandCornerRadius = 12;
        s.capsuleMode = L"unified";
        s.backgroundStyle = L"liquid_glass";
        s.backgroundColorRaw = L"auto";
        s.backgroundOpacity = 54;
        s.showBorder = true;
        s.enableShadow = true;
        s.islandCoverTint = true;
        s.mediaControlsReveal = L"always";
        s.mediaControlsSide = L"right";
        s.mediaHoverEffect = L"subtle";
        s.mediaArtSize = 28;
        s.mediaArtRadius = 7;
        s.mediaShrinkArtOnPause = true;
        s.miniPlayerWindowStyle = L"liquid_glass";
        s.miniPlayerCornerRadius = 22;
        s.miniPlayerArtRadius = 15;
        s.miniPlayerShowBorder = true;
        s.miniPlayerTintOpacity = 30;
        s.miniPlayerInnerSubCard = true;
        s.miniPlayerAutoCoverAccent = true;
        s.miniPlayerSeekGlow = true;
        s.visPopupEnabled = true;
        s.visTaskbarStyle = L"bars";
        s.visPopupStyle = L"mirrored";
        s.visColorMode = L"cover";
        s.animationProfile = L"immersive_spring";
    } else if (presetId == L"transparent_borderless") {
        s.islandHeight = 38;
        s.islandCornerRadius = 8;
        s.capsuleMode = L"separate";
        s.backgroundStyle = L"transparent";
        s.showBorder = false;
        s.enableShadow = false;
        s.islandCoverTint = false;
        s.mediaControlsReveal = L"hover";
        s.mediaControlsSide = L"left";
        s.mediaHoverEffect = L"off";
        s.mediaArtSize = 28;
        s.mediaArtRadius = 7;
        s.mediaShrinkArtOnPause = false;
        s.miniPlayerWindowStyle = L"liquid_glass";
        s.miniPlayerCornerRadius = 22;
        s.miniPlayerArtRadius = 15;
        s.miniPlayerShowBorder = true;
        s.miniPlayerTintOpacity = 24;
        s.miniPlayerInnerSubCard = true;
        s.miniPlayerAutoCoverAccent = true;
        s.miniPlayerSeekGlow = true;
        s.visTaskbarEnabled = false;
        s.visPopupEnabled = true;
        s.visTaskbarStyle = L"bars";
        s.visPopupStyle = L"wave";
        s.visColorMode = L"cover";
        s.animationProfile = L"immersive_spring";
    } else if (presetId == L"dynamic_contrast") {
        s.islandHeight = 36;
        s.islandCornerRadius = 18;
        s.capsuleMode = L"unified";
        s.backgroundStyle = L"contrast";
        s.backgroundColorRaw = L"#0B0C10";
        s.backgroundOpacity = 96;
        s.showBorder = true;
        s.enableShadow = true;
        s.islandCoverTint = false;
        s.mediaControlsReveal = L"hover";
        s.mediaControlsSide = L"right";
        s.mediaHoverEffect = L"subtle";
        s.mediaArtSize = 26;
        s.mediaArtRadius = 13;
        s.mediaShrinkArtOnPause = true;
        s.miniPlayerWindowStyle = L"smoke";
        s.miniPlayerCornerRadius = 24;
        s.miniPlayerArtRadius = 16;
        s.miniPlayerShowBorder = true;
        s.miniPlayerTintOpacity = 76;
        s.miniPlayerInnerSubCard = false;
        s.miniPlayerAutoCoverAccent = true;
        s.miniPlayerSeekGlow = true;
        s.visTaskbarEnabled = true;
        s.visTaskbarPlacement = L"inline";
        s.visPopupEnabled = true;
        s.visTaskbarStyle = L"bars";
        s.visPopupStyle = L"bars";
        s.visBarCount = 6;
        s.visColorMode = L"cover";
        s.animationProfile = L"immersive_spring";
    } else if (presetId == L"fluent_acrylic") {
        s.islandHeight = 38;
        s.islandCornerRadius = 8;
        s.capsuleMode = L"unified";
        s.backgroundStyle = L"acrylic";
        s.backgroundColorRaw = L"auto";
        s.backgroundOpacity = 72;
        s.showBorder = true;
        s.enableShadow = true;
        s.islandCoverTint = false;
        s.mediaControlsReveal = L"always";
        s.mediaControlsSide = L"right";
        s.mediaHoverEffect = L"auto";
        s.mediaArtSize = 28;
        s.mediaArtRadius = 5;
        s.mediaShrinkArtOnPause = false;
        s.miniPlayerWindowStyle = L"acrylic";
        s.miniPlayerCornerRadius = 12;
        s.miniPlayerArtRadius = 8;
        s.miniPlayerShowBorder = true;
        s.miniPlayerTintOpacity = 55;
        s.miniPlayerInnerSubCard = false;
        s.miniPlayerAutoCoverAccent = false;
        s.miniPlayerSeekGlow = false;
        s.visTaskbarEnabled = false;
        s.visPopupEnabled = false;
        s.animationProfile = L"fluent_smooth";
    } else if (presetId == L"minimal_solid") {
        s.islandHeight = 36;
        s.islandCornerRadius = 8;
        s.capsuleMode = L"separate";
        s.backgroundStyle = L"solid";
        s.backgroundColorRaw = L"auto";
        s.backgroundOpacity = 100;
        s.showBorder = true;
        s.enableShadow = false;
        s.islandCoverTint = false;
        s.mediaControlsReveal = L"always";
        s.mediaControlsSide = L"right";
        s.mediaHoverEffect = L"subtle";
        s.mediaArtSize = 26;
        s.mediaArtRadius = 5;
        s.mediaShrinkArtOnPause = false;
        s.miniPlayerWindowStyle = L"solid";
        s.miniPlayerCornerRadius = 14;
        s.miniPlayerArtRadius = 10;
        s.miniPlayerShowBorder = true;
        s.miniPlayerTintOpacity = 98;
        s.miniPlayerInnerSubCard = false;
        s.miniPlayerAutoCoverAccent = true;
        s.miniPlayerSeekGlow = false;
        s.visTaskbarEnabled = false;
        s.visPopupEnabled = false;
        s.animationProfile = L"snappy";
    }
    s.miniPlayerOpenAnim = s.animationProfile;
    SyncDerivedColorFlags(s);
}

// ===========================================================================
// SELF-CONTAINED JSON SETTINGS STORAGE (Windhawk Per-Mod Storage Path)
// ===========================================================================
std::wstring GetSettingsFolderPath() {
    wchar_t modStorage[MAX_PATH]{};
    const size_t len = Wh_GetModStoragePath(modStorage, ARRAYSIZE(modStorage));
    if (len > 0 && len < ARRAYSIZE(modStorage)) {
        std::wstring dir(modStorage, len);
        while (!dir.empty() && (dir.back() == L'\\' || dir.back() == L'/')) {
            dir.pop_back();
        }
        if (!dir.empty()) return dir;
    }
    return {};
}

std::wstring GetSettingsJsonPath() {
    std::wstring dir = GetSettingsFolderPath();
    if (dir.empty()) return {};
    return dir + L"\\settings.json";
}

std::string JsonEscape(std::wstring_view ws) {
    const std::string u8 = WideToUtf8(ws);
    std::string out;
    out.reserve(u8.size() + 8);
    for (unsigned char c : u8) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char hex[8]{};
                    std::snprintf(hex, sizeof(hex), "\\u%04x", static_cast<unsigned>(c));
                    out += hex;
                } else {
                    out.push_back(static_cast<char>(c));
                }
                break;
        }
    }
    return out;
}

std::unordered_map<std::string, std::string> ParseFlatJsonObject(std::string_view src) {
    std::unordered_map<std::string, std::string> map;
    size_t i = 0;
    auto skipWs = [&]() {
        while (i < src.size() && (src[i] == ' ' || src[i] == '\t' || src[i] == '\r' || src[i] == '\n')) {
            ++i;
        }
    };
    auto parseStr = [&](std::string& out) -> bool {
        if (i >= src.size() || src[i] != '"') return false;
        ++i;
        out.clear();
        while (i < src.size()) {
            char c = src[i++];
            if (c == '"') return true;
            if (c == '\\' && i < src.size()) {
                char esc = src[i++];
                switch (esc) {
                    case '"':  out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/':  out.push_back('/'); break;
                    case 'n':  out.push_back('\n'); break;
                    case 'r':  out.push_back('\r'); break;
                    case 't':  out.push_back('\t'); break;
                    case 'u':
                        if (i + 4 <= src.size()) {
                            unsigned code = 0;
                            for (int k = 0; k < 4; ++k) {
                                char hc = src[i + k];
                                code <<= 4;
                                if (hc >= '0' && hc <= '9') code |= (hc - '0');
                                else if (hc >= 'a' && hc <= 'f') code |= (10 + hc - 'a');
                                else if (hc >= 'A' && hc <= 'F') code |= (10 + hc - 'A');
                            }
                            i += 4;
                            if (code < 0x80) {
                                out.push_back(static_cast<char>(code));
                            } else if (code < 0x800) {
                                out.push_back(static_cast<char>(0xC0 | (code >> 6)));
                                out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                            } else {
                                out.push_back(static_cast<char>(0xE0 | (code >> 12)));
                                out.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
                                out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                            }
                        }
                        break;
                    default: out.push_back(esc); break;
                }
            } else {
                out.push_back(c);
            }
        }
        return false;
    };

    skipWs();
    if (i >= src.size() || src[i] != '{') return map;
    ++i;
    while (i < src.size()) {
        skipWs();
        if (i >= src.size() || src[i] == '}') break;
        if (src[i] == ',') { ++i; continue; }
        std::string key;
        if (!parseStr(key)) break;
        skipWs();
        if (i >= src.size() || src[i] != ':') break;
        ++i;
        skipWs();
        if (i >= src.size()) break;
        std::string val;
        if (src[i] == '"') {
            if (!parseStr(val)) break;
        } else {
            size_t start = i;
            while (i < src.size() && src[i] != ',' && src[i] != '}' &&
                   src[i] != ' ' && src[i] != '\t' && src[i] != '\r' && src[i] != '\n') {
                ++i;
            }
            val.assign(src.substr(start, i - start));
        }
        map[std::move(key)] = std::move(val);
    }
    return map;
}

bool SaveCustomSettingsToJson(const IslandSettings& s) {
    const std::wstring dir = GetSettingsFolderPath();
    if (dir.empty()) return false;
    CreateDirectoryW(dir.c_str(), nullptr);

    const std::wstring path = dir + L"\\settings.json";
    const std::wstring tmpPath = path + L".tmp";

    std::string j = "{\n";
    auto addBool = [&](const char* k, bool v) {
        j += "  \""; j += k; j += "\": "; j += (v ? "true" : "false"); j += ",\n";
    };
    auto addInt = [&](const char* k, int v) {
        j += "  \""; j += k; j += "\": "; j += std::to_string(v); j += ",\n";
    };
    auto addStr = [&](const char* k, std::wstring_view v, bool last = false) {
        j += "  \""; j += k; j += "\": \""; j += JsonEscape(v); j += last ? "\"\n" : "\",\n";
    };

    addStr("activePreset", s.activePreset);
    addStr("uiLanguage", s.uiLanguage);
    addStr("position", s.position);
    addInt("edgeMargin", s.edgeMargin);
    addInt("islandHeight", s.islandHeight);
    addInt("islandCornerRadius", s.islandCornerRadius);
    addStr("capsuleMode", s.capsuleMode);
    addStr("moduleOrder", s.moduleOrder);
    addInt("moduleSpacing", s.moduleSpacing);
    addBool("showModuleDivider", s.showModuleDivider);
    addStr("backgroundStyle", s.backgroundStyle);
    addStr("backgroundColor", s.backgroundColorRaw);
    addInt("backgroundOpacity", s.backgroundOpacity);
    addBool("showBorder", s.showBorder);
    addBool("enableShadow", s.enableShadow);
    addBool("islandCoverTint", s.islandCoverTint);

    addBool("mediaShowAlbumArt", s.mediaShowAlbumArt);
    addInt("mediaArtSize", s.mediaArtSize);
    addInt("mediaArtRadius", s.mediaArtRadius);
    addBool("mediaAdaptiveArtWidth", s.mediaAdaptiveArtWidth);
    addBool("mediaShrinkArtOnPause", s.mediaShrinkArtOnPause);
    addBool("mediaShowTitle", s.mediaShowTitle);
    addBool("mediaShowArtist", s.mediaShowArtist);
    addInt("mediaTextWidth", s.mediaTextWidth);
    addInt("mediaElementSpacing", s.mediaElementSpacing);
    addBool("mediaPadSync", s.mediaPadSync);
    addInt("mediaPadLeft", s.mediaPadLeft);
    addInt("mediaPadRight", s.mediaPadRight);
    addInt("mediaTitleFontSize", s.mediaTitleFontSize);
    addInt("mediaArtistFontSize", s.mediaArtistFontSize);
    addBool("mediaTitleMarquee", s.mediaTitleMarquee);
    addBool("mediaArtistMarquee", s.mediaArtistMarquee);
    addBool("mediaShowPlaybackBtns", s.mediaShowPlaybackBtns);
    addBool("mediaShowShuffleBtn", s.mediaShowShuffleBtn);
    addBool("mediaShowRepeatBtn", s.mediaShowRepeatBtn);
    addBool("mediaShowLikeBtn", s.mediaShowLikeBtn);
    addStr("mediaButtonOrder", s.mediaButtonOrder);
    addStr("mediaControlsReveal", s.mediaControlsReveal);
    addStr("mediaControlsSide", s.mediaControlsSide);
    addInt("mediaHoverDelayMs", s.mediaHoverDelayMs);
    addStr("mediaColorMode", s.mediaColorMode);
    addStr("mediaTextColor", ColorToHex(s.mediaTextColor, true));
    addStr("mediaArtistColor", ColorToHex(s.mediaArtistColor, true));
    addStr("mediaButtonColor", ColorToHex(s.mediaButtonColor, true));
    addStr("mediaAccentColor", ColorToHex(s.mediaAccentColor, true));
    addStr("mediaHoverEffect", s.mediaHoverEffect);
    addBool("mediaEnableCtxMenu", s.mediaEnableCtxMenu);
    addStr("mediaWheelAction", s.mediaWheelAction);
    addStr("mediaArtClickAction", s.mediaArtClickAction);

    addBool("mediaEnableMiniPlayer", s.mediaEnableMiniPlayer);
    addStr("miniPlayerWindowStyle", s.miniPlayerWindowStyle);
    addInt("miniPlayerWidth", s.miniPlayerWidth);
    addInt("miniPlayerCornerRadius", s.miniPlayerCornerRadius);
    addBool("miniPlayerShowBorder", s.miniPlayerShowBorder);
    addInt("miniPlayerTintOpacity", s.miniPlayerTintOpacity);
    addBool("miniPlayerInnerSubCard", s.miniPlayerInnerSubCard);
    addBool("miniPlayerAutoCoverAccent", s.miniPlayerAutoCoverAccent);
    addBool("miniPlayerSeekGlow", s.miniPlayerSeekGlow);
    addInt("miniPlayerSeekHeight", s.miniPlayerSeekHeight);
    addBool("miniPlayerShowSessionBar", s.miniPlayerShowSessionBar);
    addBool("miniPlayerShowArt", s.miniPlayerShowArt);
    addInt("miniPlayerArtRadius", s.miniPlayerArtRadius);
    addBool("miniPlayerAdaptiveArt", s.miniPlayerAdaptiveArt);
    addBool("miniPlayerShowArtist", s.miniPlayerShowArtist);
    addBool("miniPlayerShowLike", s.miniPlayerShowLike);
    addBool("miniPlayerShowSeekBar", s.miniPlayerShowSeekBar);
    addBool("miniPlayerShowShuffle", s.miniPlayerShowShuffle);
    addBool("miniPlayerShowRepeat", s.miniPlayerShowRepeat);
    addBool("miniPlayerShowGearBtn", s.miniPlayerShowGearBtn);
    addStr("miniPlayerPlacement", s.miniPlayerPlacement);
    addInt("miniPlayerTaskbarGap", s.miniPlayerTaskbarGap);
    addStr("miniPlayerHAlign", s.miniPlayerHAlign);
    addStr("miniPlayerVAlign", s.miniPlayerVAlign);
    addStr("miniPlayerOpenAnim", s.miniPlayerOpenAnim);

    addBool("visTaskbarEnabled", s.visTaskbarEnabled);
    addStr("visTaskbarPlacement", s.visTaskbarPlacement);
    addStr("visTaskbarBgScope", s.visTaskbarBgScope);
    addInt("visTaskbarWidth", s.visTaskbarWidth);
    addStr("visTaskbarStyle", s.visTaskbarStyle);
    addBool("visPopupEnabled", s.visPopupEnabled);
    addStr("visPopupPlacement", s.visPopupPlacement);
    addStr("visOverArtAlign", s.visOverArtAlign);
    addInt("visPopupHeight", s.visPopupHeight);
    addBool("visPopupEdgeToEdge", s.visPopupEdgeToEdge);
    addStr("visPopupStyle", s.visPopupStyle);
    addInt("visBarCount", s.visBarCount);
    addInt("visBarWidth", s.visBarWidth);
    addInt("visBarCornerRadius", s.visBarCornerRadius);
    addInt("visSensitivity", s.visSensitivity);
    addInt("visSmoothing", s.visSmoothing);
    addStr("visColorMode", s.visColorMode);
    addStr("visCustomColor", ColorToHex(s.visCustomColor, true));
    addBool("visHideWhenPaused", s.visHideWhenPaused);
    addStr("animationProfile", s.animationProfile);

    addBool("showNotifications", s.showNotifications);
    addBool("silentNotifications", s.silentNotifications);
    addBool("showTooltip", s.showTooltip);
    addBool("enableContextMenu", s.enableContextMenu);
    addStr("vpnButtonSize", s.vpnButtonSize);
    addBool("showIcon", s.showIcon);
    addStr("iconConnected", s.iconConnected);
    addStr("iconDisconnected", s.iconDisconnected);
    addStr("iconColorConnected", s.iconColorConnectedRaw);
    addStr("iconColorTransitioning", s.iconColorTransitioningRaw);
    addStr("iconColorDisconnected", s.iconColorDisconnectedRaw);
    addBool("showText", s.showText);
    addStr("textConnected", s.textConnected);
    addStr("textDisconnected", s.textDisconnected);
    addInt("fontSize", s.fontSize);
    addStr("fontWeight", s.fontWeight);
    addStr("textColorMode", s.textColorMode);
    addStr("textColorConnected", ColorToHex(s.textColorConnected, true));
    addStr("textColorDisconnected", ColorToHex(s.textColorDisconnected, true));
    addBool("showStatusDot", s.showStatusDot);
    addStr("dotPosition", s.dotPosition);
    addStr("colorConnected", ColorToHex(s.colorConnected, true));
    addStr("colorTransitioning", ColorToHex(s.colorTransitioning, true));
    addStr("colorDisconnected", ColorToHex(s.colorDisconnected, true), true);
    j += "}\n";

    HANDLE hFile = CreateFileW(tmpPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    const BOOL ok = WriteFile(hFile, j.data(), static_cast<DWORD>(j.size()), &written, nullptr);
    CloseHandle(hFile);
    if (!ok || written != j.size()) {
        DeleteFileW(tmpPath.c_str());
        return false;
    }
    return MoveFileExW(tmpPath.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}

void LoadCustomSettingsFromJson(IslandSettings& s) {
    const std::wstring path = GetSettingsJsonPath();
    if (path.empty()) return;

    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        // Do not create any file on disk until the user actually changes a setting in Studio.
        SyncDerivedColorFlags(s);
        return;
    }

    LARGE_INTEGER sz{};
    if (!GetFileSizeEx(hFile, &sz) || sz.QuadPart <= 0 || sz.QuadPart > 1024 * 512) {
        CloseHandle(hFile);
        return;
    }
    std::string raw(static_cast<size_t>(sz.QuadPart), '\0');
    DWORD bytesRead = 0;
    const BOOL rdOk = ReadFile(hFile, raw.data(), static_cast<DWORD>(raw.size()), &bytesRead, nullptr);
    CloseHandle(hFile);
    if (!rdOk || bytesRead == 0) return;
    raw.resize(bytesRead);

    const auto kv = ParseFlatJsonObject(raw);
    if (kv.empty()) return;

    auto getBool = [&](const char* k, bool& dst) {
        auto it = kv.find(k);
        if (it != kv.end()) {
            dst = (it->second == "true" || it->second == "1");
        }
    };
    auto getInt = [&](const char* k, int& dst, int lo, int hi) {
        auto it = kv.find(k);
        if (it != kv.end()) {
            try { dst = std::clamp(std::stoi(it->second), lo, hi); } catch (...) {}
        }
    };
    auto getStr = [&](const char* k, std::wstring& dst, bool allowEmpty = false) {
        auto it = kv.find(k);
        if (it != kv.end()) {
            std::wstring w = Utf8ToWide(it->second);
            if (allowEmpty || !w.empty()) dst = std::move(w);
        }
    };
    auto getCol = [&](const char* k, winrt::Windows::UI::Color& dst) {
        auto it = kv.find(k);
        if (it != kv.end()) {
            dst = ParseColor(Utf8ToWide(it->second), dst);
        }
    };

    getStr("activePreset", s.activePreset);
    getStr("uiLanguage", s.uiLanguage);
    SyncUiLanguageAtomic(s.uiLanguage);
    getStr("position", s.position);
    getInt("edgeMargin", s.edgeMargin, 0, 500);
    getInt("islandHeight", s.islandHeight, 28, 46);
    getInt("islandCornerRadius", s.islandCornerRadius, 0, 23);
    getStr("capsuleMode", s.capsuleMode);
    getStr("moduleOrder", s.moduleOrder);
    getInt("moduleSpacing", s.moduleSpacing, 0, 32);
    getBool("showModuleDivider", s.showModuleDivider);
    getStr("backgroundStyle", s.backgroundStyle);
    getStr("backgroundColor", s.backgroundColorRaw);
    getInt("backgroundOpacity", s.backgroundOpacity, 5, 100);
    getBool("showBorder", s.showBorder);
    getBool("enableShadow", s.enableShadow);
    getBool("islandCoverTint", s.islandCoverTint);

    getBool("mediaShowAlbumArt", s.mediaShowAlbumArt);
    getInt("mediaArtSize", s.mediaArtSize, 18, 38);
    getInt("mediaArtRadius", s.mediaArtRadius, 0, 19);
    getBool("mediaAdaptiveArtWidth", s.mediaAdaptiveArtWidth);
    getBool("mediaShrinkArtOnPause", s.mediaShrinkArtOnPause);
    getBool("mediaShowTitle", s.mediaShowTitle);
    getBool("mediaShowArtist", s.mediaShowArtist);
    getInt("mediaTextWidth", s.mediaTextWidth, 64, 280);
    getInt("mediaElementSpacing", s.mediaElementSpacing, 2, 24);
    getBool("mediaPadSync", s.mediaPadSync);
    getInt("mediaPadLeft", s.mediaPadLeft, 0, 28);
    getInt("mediaPadRight", s.mediaPadRight, 0, 28);
    getInt("mediaTitleFontSize", s.mediaTitleFontSize, 9, 18);
    getInt("mediaArtistFontSize", s.mediaArtistFontSize, 8, 16);
    getBool("mediaTitleMarquee", s.mediaTitleMarquee);
    getBool("mediaArtistMarquee", s.mediaArtistMarquee);
    getBool("mediaShowPlaybackBtns", s.mediaShowPlaybackBtns);
    getBool("mediaShowShuffleBtn", s.mediaShowShuffleBtn);
    getBool("mediaShowRepeatBtn", s.mediaShowRepeatBtn);
    getBool("mediaShowLikeBtn", s.mediaShowLikeBtn);
    getStr("mediaButtonOrder", s.mediaButtonOrder);
    getStr("mediaControlsReveal", s.mediaControlsReveal);
    getStr("mediaControlsSide", s.mediaControlsSide);
    getInt("mediaHoverDelayMs", s.mediaHoverDelayMs, 0, 1500);
    getStr("mediaColorMode", s.mediaColorMode);
    getCol("mediaTextColor", s.mediaTextColor);
    getCol("mediaArtistColor", s.mediaArtistColor);
    getCol("mediaButtonColor", s.mediaButtonColor);
    getCol("mediaAccentColor", s.mediaAccentColor);
    getStr("mediaHoverEffect", s.mediaHoverEffect);
    getBool("mediaEnableCtxMenu", s.mediaEnableCtxMenu);
    getStr("mediaWheelAction", s.mediaWheelAction);
    getStr("mediaArtClickAction", s.mediaArtClickAction);

    getBool("mediaEnableMiniPlayer", s.mediaEnableMiniPlayer);
    getStr("miniPlayerWindowStyle", s.miniPlayerWindowStyle);
    getInt("miniPlayerWidth", s.miniPlayerWidth, 260, 420);
    getInt("miniPlayerCornerRadius", s.miniPlayerCornerRadius, 6, 30);
    getBool("miniPlayerShowBorder", s.miniPlayerShowBorder);
    getInt("miniPlayerTintOpacity", s.miniPlayerTintOpacity, 4, 98);
    getBool("miniPlayerInnerSubCard", s.miniPlayerInnerSubCard);
    getBool("miniPlayerAutoCoverAccent", s.miniPlayerAutoCoverAccent);
    getBool("miniPlayerSeekGlow", s.miniPlayerSeekGlow);
    getInt("miniPlayerSeekHeight", s.miniPlayerSeekHeight, 2, 10);
    getBool("miniPlayerShowSessionBar", s.miniPlayerShowSessionBar);
    getBool("miniPlayerShowArt", s.miniPlayerShowArt);
    getInt("miniPlayerArtRadius", s.miniPlayerArtRadius, 4, 26);
    getBool("miniPlayerAdaptiveArt", s.miniPlayerAdaptiveArt);
    getBool("miniPlayerShowArtist", s.miniPlayerShowArtist);
    getBool("miniPlayerShowLike", s.miniPlayerShowLike);
    getBool("miniPlayerShowSeekBar", s.miniPlayerShowSeekBar);
    getBool("miniPlayerShowShuffle", s.miniPlayerShowShuffle);
    getBool("miniPlayerShowRepeat", s.miniPlayerShowRepeat);
    getBool("miniPlayerShowGearBtn", s.miniPlayerShowGearBtn);
    getStr("miniPlayerPlacement", s.miniPlayerPlacement);
    getInt("miniPlayerTaskbarGap", s.miniPlayerTaskbarGap, 0, 64);
    getStr("miniPlayerHAlign", s.miniPlayerHAlign);
    getStr("miniPlayerVAlign", s.miniPlayerVAlign);
    getStr("miniPlayerOpenAnim", s.miniPlayerOpenAnim);

    getBool("visTaskbarEnabled", s.visTaskbarEnabled);
    getStr("visTaskbarPlacement", s.visTaskbarPlacement);
    getStr("visTaskbarBgScope", s.visTaskbarBgScope);
    getInt("visTaskbarWidth", s.visTaskbarWidth, 18, 90);
    getStr("visTaskbarStyle", s.visTaskbarStyle);
    getBool("visPopupEnabled", s.visPopupEnabled);
    getStr("visPopupPlacement", s.visPopupPlacement);
    getStr("visOverArtAlign", s.visOverArtAlign);
    getInt("visPopupHeight", s.visPopupHeight, 14, 260);
    getBool("visPopupEdgeToEdge", s.visPopupEdgeToEdge);
    getStr("visPopupStyle", s.visPopupStyle);
    if (s.visTaskbarStyle == L"beat_glow") s.visTaskbarStyle = L"bars";
    if (s.visPopupStyle == L"beat_glow") s.visPopupStyle = L"mirrored";
    getInt("visBarCount", s.visBarCount, 4, kMaxVisualizerBands);
    getInt("visBarWidth", s.visBarWidth, 0, 14);
    getInt("visBarCornerRadius", s.visBarCornerRadius, 0, 8);
    getInt("visSensitivity", s.visSensitivity, 20, 300);
    getInt("visSmoothing", s.visSmoothing, 10, 95);
    getStr("visColorMode", s.visColorMode);
    getCol("visCustomColor", s.visCustomColor);
    getBool("visHideWhenPaused", s.visHideWhenPaused);
    getStr("animationProfile", s.animationProfile);

    getBool("showNotifications", s.showNotifications);
    getBool("silentNotifications", s.silentNotifications);
    getBool("showTooltip", s.showTooltip);
    getBool("enableContextMenu", s.enableContextMenu);
    getStr("vpnButtonSize", s.vpnButtonSize);
    getBool("showIcon", s.showIcon);
    getStr("iconConnected", s.iconConnected);
    getStr("iconDisconnected", s.iconDisconnected);
    getStr("iconColorConnected", s.iconColorConnectedRaw);
    getStr("iconColorTransitioning", s.iconColorTransitioningRaw);
    getStr("iconColorDisconnected", s.iconColorDisconnectedRaw);
    getBool("showText", s.showText);
    getStr("textConnected", s.textConnected, true);
    getStr("textDisconnected", s.textDisconnected, true);
    getInt("fontSize", s.fontSize, 8, 22);
    getStr("fontWeight", s.fontWeight);
    getStr("textColorMode", s.textColorMode);
    getCol("textColorConnected", s.textColorConnected);
    getCol("textColorDisconnected", s.textColorDisconnected);
    getBool("showStatusDot", s.showStatusDot);
    getStr("dotPosition", s.dotPosition);
    getCol("colorConnected", s.colorConnected);
    getCol("colorTransitioning", s.colorTransitioning);
    getCol("colorDisconnected", s.colorDisconnected);

    s.miniPlayerOpenAnim = s.animationProfile;
    SyncDerivedColorFlags(s);
}

void ReadWindhawkCoreSettingsInto(IslandSettings& s) {
    auto ReadRawStr = [](const wchar_t* key) -> std::wstring {
        auto val = WindhawkUtils::StringSetting::make(key);
        return std::wstring(val.get());
    };
    auto ReadStr = [&ReadRawStr](const wchar_t* key, const wchar_t* defVal) -> std::wstring {
        std::wstring res = ReadRawStr(key);
        return res.empty() ? defVal : res;
    };

    s.enableMediaPlayer = Wh_GetIntSetting(L"Island.enableMediaPlayer") != 0;
    s.enableVpnButton   = Wh_GetIntSetting(L"Island.enableVpnButton") != 0;
    s.monitorMode       = ReadStr(L"Island.monitorMode", L"single");
    s.monitor           = std::clamp(Wh_GetIntSetting(L"Island.monitor"), 1, 16);

    s.wgExePath         = StripQuotes(ReadStr(L"Connections.wireguardExePath", L"C:\\Program Files\\WireGuard\\wireguard.exe"));
    s.configPath        = StripQuotes(ReadRawStr(L"Connections.configPath"));
    if (s.configPath.empty()) {
        // Fallback migration from v1 Windhawk setting key if user had it configured
        s.configPath = StripQuotes(ReadRawStr(L"VpnConnection.configPath"));
    }
    s.tunnelName        = ExtractTunnelNameFromPath(s.configPath);

    s.enableVkBridge    = Wh_GetIntSetting(L"Connections.enableVkBridge") != 0;
    int port            = Wh_GetIntSetting(L"Connections.vkBridgePort");
    s.vkBridgePort      = std::clamp(port > 0 ? port : 49321, 1024, 65535);
    s.vkBridgeToken     = Trim(ReadRawStr(L"Connections.vkBridgeToken"));
    if (s.vkBridgeToken.empty()) {
        // Fallback migration from v1 Windhawk setting keys
        const std::wstring oldToken = Trim(ReadRawStr(L"MediaBar.Style.vkBridgeToken"));
        if (!oldToken.empty()) {
            s.vkBridgeToken = oldToken;
            if (!s.enableVkBridge) {
                s.enableVkBridge = (Wh_GetIntSetting(L"MediaBar.Style.enableVkBridge") != 0);
            }
            int oldPort = Wh_GetIntSetting(L"MediaBar.Style.vkBridgePort");
            if (oldPort >= 1024 && oldPort <= 65535) s.vkBridgePort = oldPort;
        }
    }
}

// ===========================================================================
// DOMINANT ALBUM COVER COLOR EXTRACTOR (WIC 16x16 HSV Vibrancy Sampler)
// ===========================================================================
bool ExtractDominantCoverColor(const std::vector<BYTE>& imageBytes, winrt::Windows::UI::Color& outColor) {
    if (imageBytes.empty()) return false;

    IStream* rawStream = SHCreateMemStream(imageBytes.data(), static_cast<UINT>(imageBytes.size()));
    if (!rawStream) return false;
    winrt::com_ptr<IStream> stream;
    stream.attach(rawStream);

    winrt::com_ptr<IWICImagingFactory> factory;
    HRESULT hr = CoCreateInstance(
        CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(factory.put()));
    if (FAILED(hr) || !factory) return false;

    winrt::com_ptr<IWICBitmapDecoder> decoder;
    hr = factory->CreateDecoderFromStream(stream.get(), nullptr, WICDecodeMetadataCacheOnDemand, decoder.put());
    if (FAILED(hr) || !decoder) return false;

    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    hr = decoder->GetFrame(0, frame.put());
    if (FAILED(hr) || !frame) return false;

    constexpr UINT kSampleDim = 16;
    winrt::com_ptr<IWICBitmapScaler> scaler;
    hr = factory->CreateBitmapScaler(scaler.put());
    if (FAILED(hr) || !scaler) return false;
    hr = scaler->Initialize(frame.get(), kSampleDim, kSampleDim, WICBitmapInterpolationModeFant);
    if (FAILED(hr)) {
        hr = scaler->Initialize(frame.get(), kSampleDim, kSampleDim, WICBitmapInterpolationModeNearestNeighbor);
        if (FAILED(hr)) return false;
    }

    winrt::com_ptr<IWICFormatConverter> converter;
    hr = factory->CreateFormatConverter(converter.put());
    if (FAILED(hr) || !converter) return false;
    hr = converter->Initialize(
        scaler.get(), GUID_WICPixelFormat32bppBGRA,
        WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom);
    if (FAILED(hr)) return false;

    std::array<BYTE, kSampleDim * kSampleDim * 4> px{};
    hr = converter->CopyPixels(nullptr, kSampleDim * 4, static_cast<UINT>(px.size()), px.data());
    if (FAILED(hr)) return false;

    // 12-bin hue histogram for vibrant colors + fallback overall average
    struct HueBucket {
        double weight = 0.0;
        double sumR = 0.0;
        double sumG = 0.0;
        double sumB = 0.0;
    };
    std::array<HueBucket, 12> buckets{};
    double fallbackWeight = 0.0, fbR = 0.0, fbG = 0.0, fbB = 0.0;

    for (size_t i = 0; i < px.size(); i += 4) {
        const double b = px[i + 0] / 255.0;
        const double g = px[i + 1] / 255.0;
        const double r = px[i + 2] / 255.0;
        const double a = px[i + 3] / 255.0;
        if (a < 0.25) continue;

        const double maxC = std::max({r, g, b});
        const double minC = std::min({r, g, b});
        const double delta = maxC - minC;
        const double sat = (maxC > 0.001) ? (delta / maxC) : 0.0;
        const double val = maxC;

        const double lumW = a * (0.2 + 0.8 * std::clamp(1.0 - std::abs(val - 0.62) * 1.4, 0.1, 1.0));
        fallbackWeight += lumW;
        fbR += r * lumW;
        fbG += g * lumW;
        fbB += b * lumW;

        if (sat < 0.14 || val < 0.14 || val > 0.98) continue;

        double hue = 0.0;
        if (delta > 0.0001) {
            if (maxC == r) hue = std::fmod((g - b) / delta, 6.0);
            else if (maxC == g) hue = ((b - r) / delta) + 2.0;
            else hue = ((r - g) / delta) + 4.0;
            hue *= 60.0;
            if (hue < 0.0) hue += 360.0;
        }
        const int bin = std::clamp(static_cast<int>(hue / 30.0), 0, 11);
        const double w = a * (sat * sat + 0.25 * sat) * (0.35 + 0.65 * std::sin(std::clamp(val, 0.1, 0.95) * kPi));
        buckets[bin].weight += w;
        buckets[bin].sumR += r * w;
        buckets[bin].sumG += g * w;
        buckets[bin].sumB += b * w;
    }

    int bestBin = -1;
    double bestWeight = 0.0;
    for (int i = 0; i < 12; ++i) {
        if (buckets[i].weight > bestWeight) {
            bestWeight = buckets[i].weight;
            bestBin = i;
        }
    }

    double outR = 0.36, outG = 0.78, outB = 1.0;
    if (bestBin >= 0 && bestWeight > 0.05) {
        outR = buckets[bestBin].sumR / bestWeight;
        outG = buckets[bestBin].sumG / bestWeight;
        outB = buckets[bestBin].sumB / bestWeight;
    } else if (fallbackWeight > 0.01) {
        outR = fbR / fallbackWeight;
        outG = fbG / fallbackWeight;
        outB = fbB / fallbackWeight;
    } else {
        return false;
    }

    // Ensure pleasing legibility & vibrancy for UI accents / glow
    double maxC = std::max({outR, outG, outB});
    double minC = std::min({outR, outG, outB});
    if (maxC < 0.52 && maxC > 0.01) {
        const double boost = 0.68 / maxC;
        outR = std::clamp(outR * boost, 0.0, 1.0);
        outG = std::clamp(outG * boost, 0.0, 1.0);
        outB = std::clamp(outB * boost, 0.0, 1.0);
        maxC = std::max({outR, outG, outB});
        minC = std::min({outR, outG, outB});
    }
    if (maxC - minC > 0.06) {
        // Gentle saturation lift so pastel covers glow nicely like Yorushika covers
        const double mid = (maxC + minC) * 0.5;
        outR = std::clamp(mid + (outR - mid) * 1.18, 0.0, 1.0);
        outG = std::clamp(mid + (outG - mid) * 1.18, 0.0, 1.0);
        outB = std::clamp(mid + (outB - mid) * 1.18, 0.0, 1.0);
    } else {
        // Monochrome cover: keep a clean pearl/champagne accent
        outR = std::clamp(outR * 0.5 + 0.44, 0.55, 0.92);
        outG = std::clamp(outG * 0.5 + 0.45, 0.55, 0.92);
        outB = std::clamp(outB * 0.5 + 0.48, 0.58, 0.95);
    }

    outColor = {
        0xFF,
        static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(outR * 255.0)), 0, 255)),
        static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(outG * 255.0)), 0, 255)),
        static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(outB * 255.0)), 0, 255))
    };
    return true;
}

// ===========================================================================
// GLOBAL STATE & SYNCHRONIZATION
// ===========================================================================
std::mutex     g_settingsMutex;
IslandSettings g_settings;

std::mutex    g_mediaMutex;
MediaSnapshot g_mediaSnapshot;
std::wstring  g_preferredSessionAumid;
std::wstring  g_pendingTargetSessionAumid;
std::unordered_map<std::wstring, std::wstring> g_appNameCache;

std::mutex         g_visMutex;
VisualizerSnapshot g_visSnapshot;

std::atomic<VpnState>  g_vpnState{VpnState::Disconnected};
std::atomic<VpnState>  g_lastStableState{VpnState::Disconnected};
std::atomic<bool>      g_unloading{false};
std::atomic<bool>      g_toggleRequested{false};
std::atomic<bool>      g_rebuildRequested{false};
std::atomic<bool>      g_needsUiUpdate{false};
std::atomic<bool>      g_jsonSavePending{false};
std::atomic<ULONGLONG> g_jsonSaveDueTick{0};
std::atomic<int>       g_pendingMediaCmd{0};
std::atomic<int64_t>   g_pendingSeekTicks{0};
std::atomic<bool>      g_mediaPropsDirty{true};
std::atomic<bool>      g_miniPlayerOpen{false};
std::atomic<bool>      g_mediaIsPlayingAtomic{false};
HWND                   g_miniPlayerAnchorHwnd = nullptr;

// VK Music HTTP Bridge shared state
std::atomic<int>       g_vkPendingCmd{0};
std::atomic<bool>      g_vkShuffle{false};
std::atomic<int>       g_vkRepeat{0};
std::atomic<bool>      g_vkLiked{false};
std::atomic<ULONGLONG> g_vkLastSeenTick{0};
std::atomic<ULONGLONG> g_vkV2SeenTick{0};
std::atomic<ULONGLONG> g_vkLastCmdTick{0};
std::atomic<bool>      g_vkBridgeExtended{false};

HANDLE g_workerThread     = nullptr;
HANDLE g_mediaThread      = nullptr;
HANDLE g_vkBridgeThread   = nullptr;
HANDLE g_visThread        = nullptr;
HANDLE g_settingsThread   = nullptr;
std::mutex g_settingsThreadMutex;
std::atomic<HWND>  g_settingsHwnd{nullptr};
std::atomic<DWORD> g_settingsThreadId{0};

HANDLE g_stopEvent        = nullptr;
HANDLE g_wakeEvent        = nullptr;
HANDLE g_mediaWakeEvent   = nullptr;
HANDLE g_vkWakeEvent      = nullptr;
HANDLE g_visWakeEvent     = nullptr;

std::mutex        g_mountedMutex;
std::vector<HWND> g_mountedHwnds;

using CTaskBand_GetTaskbarHost_t          = void*(WINAPI*)(void*, void*);
using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void*, void*);
using TaskbarHost_FrameHeight_t           = int(WINAPI*)(void*);
using Std_Ref_Decref_t                    = void(WINAPI*)(void*);
using TrayUI_StartTaskbar_t               = void(WINAPI*)(void*);

CTaskBand_GetTaskbarHost_t          CTaskBand_GetTaskbarHost_Original          = nullptr;
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original = nullptr;
TaskbarHost_FrameHeight_t           TaskbarHost_FrameHeight_Original           = nullptr;
Std_Ref_Decref_t                    Std_Ref_Decref_Original                    = nullptr;
TrayUI_StartTaskbar_t               TrayUI_StartTaskbar_Original               = nullptr;
void* CTaskBand_ITaskListWndSite_vftable          = nullptr;
void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;

void OpenOrFocusSettingsWindow();

IslandSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void UpdateSettingsAndNotify(const IslandSettings& next, bool rebuildLayout, bool saveToDisk = true) {
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = next;
        SyncDerivedColorFlags(g_settings);
    }
    if (saveToDisk) {
        g_jsonSaveDueTick.store(GetTickCount64() + 280);
        g_jsonSavePending.store(true);
    }
    if (rebuildLayout) {
        g_rebuildRequested.store(true);
    } else {
        g_needsUiUpdate.store(true);
    }
    if (g_wakeEvent) SetEvent(g_wakeEvent);
    if (g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
    if (g_vkWakeEvent) SetEvent(g_vkWakeEvent);
    if (g_visWakeEvent) SetEvent(g_visWakeEvent);
}

void ReloadAllSettings(bool fromInit) {
    IslandSettings next;
    if (!fromInit) {
        next = GetSettingsSnapshot();
    }
    LoadCustomSettingsFromJson(next);
    ReadWindhawkCoreSettingsInto(next);
    SyncDerivedColorFlags(next);
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(next);
    }
}

MediaSnapshot GetMediaSnapshot() {
    std::lock_guard<std::mutex> lock(g_mediaMutex);
    return g_mediaSnapshot;
}

VisualizerSnapshot GetVisualizerSnapshot() {
    std::lock_guard<std::mutex> lock(g_visMutex);
    return g_visSnapshot;
}

winrt::Windows::UI::Color ResolveEffectiveAccentColor(const IslandSettings& s, const MediaSnapshot& m, bool allowAutoCover) {
    if (allowAutoCover && m.hasDominantColor) {
        return m.dominantColor;
    }
    if (s.mediaColorMode == L"cover" && m.hasDominantColor) {
        return m.dominantColor;
    }
    return s.mediaAccentColor;
}

// ===========================================================================
// WASAPI LOOPBACK AUDIO VISUALIZER ENGINE (512-pt Radix-2 FFT)
// ===========================================================================
void ComputeRadix2Fft512(std::array<float, 512>& re, std::array<float, 512>& im) {
    constexpr int N = 512;
    int j = 0;
    for (int i = 1; i < N; ++i) {
        int bit = N >> 1;
        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;
        if (i < j) {
            std::swap(re[i], re[j]);
            std::swap(im[i], im[j]);
        }
    }

    for (int len = 2; len <= N; len <<= 1) {
        const float ang = static_cast<float>(-2.0 * kPi / len);
        const float wlenRe = std::cos(ang);
        const float wlenIm = std::sin(ang);
        for (int i = 0; i < N; i += len) {
            float wRe = 1.0f;
            float wIm = 0.0f;
            const int half = len >> 1;
            for (int k = 0; k < half; ++k) {
                const float uRe = re[i + k];
                const float uIm = im[i + k];
                const float vRe = re[i + k + half] * wRe - im[i + k + half] * wIm;
                const float vIm = re[i + k + half] * wIm + im[i + k + half] * wRe;
                re[i + k] = uRe + vRe;
                im[i + k] = uIm + vIm;
                re[i + k + half] = uRe - vRe;
                im[i + k + half] = uIm - vIm;
                const float nextWRe = wRe * wlenRe - wIm * wlenIm;
                wIm = wRe * wlenIm + wIm * wlenRe;
                wRe = nextWRe;
            }
        }
    }
}

DWORD WINAPI AudioVisualizerThreadProc(void*) {
    const HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    static constexpr GUID kClsidMMDeviceEnumerator = {
        0xbcde0395, 0xe52f, 0x467c, {0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e}};
    static constexpr GUID kIidIMMDeviceEnumerator = {
        0xa95664d2, 0x9614, 0x4f35, {0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6}};
    static constexpr GUID kIidIAudioClient = {
        0x1cb9ad4c, 0xdbfa, 0x4c32, {0xb1, 0x78, 0xc2, 0xf5, 0x68, 0xa7, 0x03, 0xb2}};
    static constexpr GUID kIidIAudioCaptureClient = {
        0xc8adbd64, 0xe71e, 0x48a0, {0xa4, 0xde, 0x18, 0x5c, 0x39, 0x5c, 0xd3, 0x17}};
    static constexpr GUID kSubtypeIeeeFloat = {
        0x00000003, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};
    static constexpr GUID kSubtypePcm = {
        0x00000001, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};

    winrt::com_ptr<IMMDeviceEnumerator> enumerator;
    winrt::com_ptr<IMMDevice> device;
    winrt::com_ptr<IAudioClient> audioClient;
    winrt::com_ptr<IAudioCaptureClient> captureClient;
    WAVEFORMATEX* mixFmt = nullptr;
    bool isFloatFmt = false;
    bool isPcm16Fmt = false;
    int channels = 2;
    int sampleRate = 48000;
    bool capturing = false;

    std::array<float, 512> ring{};
    size_t ringPos = 0;
    std::array<float, 512> hann{};
    for (int i = 0; i < 512; ++i) {
        hann[i] = 0.5f * (1.0f - static_cast<float>(std::cos(2.0 * kPi * i / 511.0)));
    }

    std::array<float, kMaxVisualizerBands> smoothBands{};
    float smoothBass = 0.0f;
    ULONGLONG lastDeviceCheckTick = 0;

    auto releaseCapture = [&]() {
        if (audioClient && capturing) {
            try { audioClient->Stop(); } catch (...) {}
        }
        capturing = false;
        captureClient = nullptr;
        audioClient = nullptr;
        device = nullptr;
        if (mixFmt) {
            CoTaskMemFree(mixFmt);
            mixFmt = nullptr;
        }
    };

    auto openCapture = [&]() -> bool {
        releaseCapture();
        if (!enumerator) {
            HRESULT hr = CoCreateInstance(
                kClsidMMDeviceEnumerator, nullptr, CLSCTX_INPROC_SERVER,
                kIidIMMDeviceEnumerator, enumerator.put_void());
            if (FAILED(hr) || !enumerator) return false;
        }
        if (FAILED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, device.put())) || !device) {
            return false;
        }
        if (FAILED(device->Activate(kIidIAudioClient, CLSCTX_ALL, nullptr, audioClient.put_void())) || !audioClient) {
            releaseCapture();
            return false;
        }
        if (FAILED(audioClient->GetMixFormat(&mixFmt)) || !mixFmt) {
            releaseCapture();
            return false;
        }

        channels = std::max<int>(1, mixFmt->nChannels);
        sampleRate = std::max<int>(8000, static_cast<int>(mixFmt->nSamplesPerSec));
        isFloatFmt = false;
        isPcm16Fmt = false;
        if (mixFmt->wFormatTag == WAVE_FORMAT_IEEE_FLOAT && mixFmt->wBitsPerSample == 32) {
            isFloatFmt = true;
        } else if (mixFmt->wFormatTag == WAVE_FORMAT_PCM && mixFmt->wBitsPerSample == 16) {
            isPcm16Fmt = true;
        } else if (mixFmt->wFormatTag == WAVE_FORMAT_EXTENSIBLE && mixFmt->cbSize >= 22) {
            const auto* ext = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(mixFmt);
            if (IsEqualGUID(ext->SubFormat, kSubtypeIeeeFloat) && mixFmt->wBitsPerSample == 32) {
                isFloatFmt = true;
            } else if (IsEqualGUID(ext->SubFormat, kSubtypePcm) && mixFmt->wBitsPerSample == 16) {
                isPcm16Fmt = true;
            }
        }
        if (!isFloatFmt && !isPcm16Fmt) {
            releaseCapture();
            return false;
        }

        HRESULT hr = audioClient->Initialize(
            AUDCLNT_SHAREMODE_SHARED,
            AUDCLNT_STREAMFLAGS_LOOPBACK,
            450000, // 45ms buffer
            0,
            mixFmt,
            nullptr);
        if (FAILED(hr)) {
            releaseCapture();
            return false;
        }
        hr = audioClient->GetService(kIidIAudioCaptureClient, captureClient.put_void());
        if (FAILED(hr) || !captureClient) {
            releaseCapture();
            return false;
        }
        if (FAILED(audioClient->Start())) {
            releaseCapture();
            return false;
        }
        capturing = true;
        lastDeviceCheckTick = GetTickCount64();
        return true;
    };

    while (!g_unloading.load()) {
        const IslandSettings s = GetSettingsSnapshot();
        const bool wantVis = s.enableMediaPlayer &&
            (s.visTaskbarEnabled || (s.visPopupEnabled && g_miniPlayerOpen.load()));
        const bool activeAudioNeeded = wantVis &&
            (!s.visHideWhenPaused || g_mediaIsPlayingAtomic.load());

        if (!activeAudioNeeded) {
            bool anyNonZero = (smoothBass > 0.005f);
            for (float v : smoothBands) {
                if (v > 0.005f) { anyNonZero = true; break; }
            }
            if (anyNonZero) {
                for (float& v : smoothBands) v *= 0.72f;
                smoothBass *= 0.72f;
                {
                    std::lock_guard<std::mutex> lock(g_visMutex);
                    g_visSnapshot.bands = smoothBands;
                    g_visSnapshot.bassLevel = smoothBass;
                    g_visSnapshot.overallLevel = 0.0f;
                    g_visSnapshot.updateTickMs = GetTickCount64();
                }
                if (g_stopEvent && WaitForSingleObject(g_stopEvent, 20) == WAIT_OBJECT_0) break;
                continue;
            }

            releaseCapture();
            smoothBands.fill(0.0f);
            smoothBass = 0.0f;
            {
                std::lock_guard<std::mutex> lock(g_visMutex);
                g_visSnapshot = {};
            }

            if (g_stopEvent && g_visWakeEvent) {
                HANDLE handles[] = {g_stopEvent, g_visWakeEvent};
                if (WaitForMultipleObjects(2, handles, FALSE, INFINITE) == WAIT_OBJECT_0) {
                    break;
                }
            } else {
                break;
            }
            continue;
        }

        if (!capturing) {
            if (!openCapture()) {
                if (g_stopEvent && WaitForSingleObject(g_stopEvent, 800) == WAIT_OBJECT_0) {
                    break;
                }
                continue;
            }
        }

        // Periodically verify default endpoint didn't switch (e.g. headphones plugged in)
        const ULONGLONG now = GetTickCount64();
        if (now - lastDeviceCheckTick > 3000 && enumerator && device) {
            lastDeviceCheckTick = now;
            winrt::com_ptr<IMMDevice> curDev;
            if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, curDev.put())) && curDev) {
                LPWSTR id1 = nullptr, id2 = nullptr;
                device->GetId(&id1);
                curDev->GetId(&id2);
                const bool changed = (id1 && id2 && wcscmp(id1, id2) != 0);
                if (id1) CoTaskMemFree(id1);
                if (id2) CoTaskMemFree(id2);
                if (changed) {
                    openCapture();
                }
            }
        }

        bool gotSamples = false;
        if (capturing && captureClient) {
            UINT32 packetLength = 0;
            HRESULT hr = captureClient->GetNextPacketSize(&packetLength);
            if (FAILED(hr)) {
                releaseCapture();
                continue;
            }
            while (packetLength > 0 && !g_unloading.load()) {
                BYTE* data = nullptr;
                UINT32 numFrames = 0;
                DWORD flags = 0;
                hr = captureClient->GetBuffer(&data, &numFrames, &flags, nullptr, nullptr);
                if (FAILED(hr)) {
                    releaseCapture();
                    break;
                }
                const bool silent = (flags & AUDCLNT_BUFFERFLAGS_SILENT) != 0 || !data;
                if (silent) {
                    for (UINT32 f = 0; f < numFrames; ++f) {
                        ring[ringPos] = 0.0f;
                        ringPos = (ringPos + 1) & 511;
                    }
                } else if (isFloatFmt) {
                    const auto* samples = reinterpret_cast<const float*>(data);
                    for (UINT32 f = 0; f < numFrames; ++f) {
                        float sum = 0.0f;
                        const size_t base = static_cast<size_t>(f) * channels;
                        for (int c = 0; c < channels; ++c) {
                            sum += samples[base + c];
                        }
                        ring[ringPos] = sum / static_cast<float>(channels);
                        ringPos = (ringPos + 1) & 511;
                    }
                    gotSamples = true;
                } else if (isPcm16Fmt) {
                    const auto* samples = reinterpret_cast<const int16_t*>(data);
                    for (UINT32 f = 0; f < numFrames; ++f) {
                        float sum = 0.0f;
                        const size_t base = static_cast<size_t>(f) * channels;
                        for (int c = 0; c < channels; ++c) {
                            sum += static_cast<float>(samples[base + c]) / 32768.0f;
                        }
                        ring[ringPos] = sum / static_cast<float>(channels);
                        ringPos = (ringPos + 1) & 511;
                    }
                    gotSamples = true;
                }
                captureClient->ReleaseBuffer(numFrames);
                if (FAILED(captureClient->GetNextPacketSize(&packetLength))) {
                    releaseCapture();
                    break;
                }
            }
        }

        const int bandCount = std::clamp(s.visBarCount, 4, kMaxVisualizerBands);
        const float sens = std::clamp(static_cast<float>(s.visSensitivity) / 100.0f, 0.2f, 3.0f);
        const float smoothRatio = std::clamp(static_cast<float>(s.visSmoothing) / 100.0f, 0.10f, 0.95f);
        const float attackAlpha = std::clamp(1.0f - smoothRatio * 0.55f, 0.22f, 0.88f);
        const float releaseAlpha = std::clamp((1.0f - smoothRatio) * 0.42f, 0.05f, 0.45f);

        std::array<float, kMaxVisualizerBands> targetBands{};
        float targetBass = 0.0f;

        if (gotSamples) {
            std::array<float, 512> re{};
            std::array<float, 512> im{};
            for (int i = 0; i < 512; ++i) {
                re[i] = ring[(ringPos + i) & 511] * hann[i];
            }
            ComputeRadix2Fft512(re, im);

            const float binHz = static_cast<float>(sampleRate) / 512.0f;
            const float minFreq = 42.0f;
            const float maxFreq = std::min(14500.0f, static_cast<float>(sampleRate) * 0.45f);

            // Bass energy (42..160 Hz)
            int bassBinLo = std::max(1, static_cast<int>(42.0f / binHz));
            int bassBinHi = std::min(255, std::max(bassBinLo + 1, static_cast<int>(165.0f / binHz)));
            float bassAccum = 0.0f;
            for (int b = bassBinLo; b <= bassBinHi; ++b) {
                const float mag = std::sqrt(re[b] * re[b] + im[b] * im[b]) / 64.0f;
                bassAccum = std::max(bassAccum, mag);
            }
            targetBass = std::clamp(std::pow(bassAccum * sens * 1.35f, 0.68f), 0.0f, 1.0f);

            for (int i = 0; i < bandCount; ++i) {
                const float t0 = static_cast<float>(i) / static_cast<float>(bandCount);
                const float t1 = static_cast<float>(i + 1) / static_cast<float>(bandCount);
                const float f0 = minFreq * std::pow(maxFreq / minFreq, t0);
                const float f1 = minFreq * std::pow(maxFreq / minFreq, t1);
                int b0 = std::clamp(static_cast<int>(std::floor(f0 / binHz)), 1, 254);
                int b1 = std::clamp(static_cast<int>(std::ceil(f1 / binHz)), b0, 255);

                float peakMag = 0.0f;
                float sumMag = 0.0f;
                for (int b = b0; b <= b1; ++b) {
                    const float mag = std::sqrt(re[b] * re[b] + im[b] * im[b]) / 56.0f;
                    peakMag = std::max(peakMag, mag);
                    sumMag += mag;
                }
                const float avgMag = sumMag / static_cast<float>(b1 - b0 + 1);
                const float combined = peakMag * 0.65f + avgMag * 0.35f;
                // Pink-noise tilt compensation so mids/highs stay lively
                const float freqTilt = 0.82f + 0.95f * t0;
                const float norm = std::pow(std::max(0.0f, combined * freqTilt * sens * 1.45f), 0.62f);
                targetBands[i] = std::clamp(norm, 0.0f, 1.0f);
            }
        }

        float total = 0.0f;
        for (int i = 0; i < kMaxVisualizerBands; ++i) {
            const float tgt = (i < bandCount) ? targetBands[i] : 0.0f;
            const float alpha = (tgt > smoothBands[i]) ? attackAlpha : releaseAlpha;
            smoothBands[i] += (tgt - smoothBands[i]) * alpha;
            if (smoothBands[i] < 0.002f) smoothBands[i] = 0.0f;
            total += smoothBands[i];
        }
        const float bassAlpha = (targetBass > smoothBass) ? (attackAlpha * 1.1f) : releaseAlpha;
        smoothBass += (targetBass - smoothBass) * std::clamp(bassAlpha, 0.05f, 0.92f);

        {
            std::lock_guard<std::mutex> lock(g_visMutex);
            g_visSnapshot.bands = smoothBands;
            g_visSnapshot.bassLevel = smoothBass;
            g_visSnapshot.overallLevel = total / static_cast<float>( std::max(1, bandCount) );
            g_visSnapshot.updateTickMs = now;
        }

        if (g_stopEvent && WaitForSingleObject(g_stopEvent, 16) == WAIT_OBJECT_0) {
            break;
        }
    }

    releaseCapture();
    enumerator = nullptr;
    if (SUCCEEDED(comHr)) {
        CoUninitialize();
    }
    return 0;
}

// ===========================================================================
// COMPOSITION HOSTBACKDROP, LIQUID GLASS & SPRING PHYSICS HELPERS
// ===========================================================================
bool IsSystemLightTheme() {
    DWORD val = 0;
    DWORD size = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"SystemUsesLightTheme",
            RRF_RT_DWORD, nullptr, &val, &size) == ERROR_SUCCESS) {
        return val != 0;
    }
    return false;
}

SolidColorBrush MakeBrush(winrt::Windows::UI::Color color) {
    SolidColorBrush brush;
    brush.Color(color);
    return brush;
}

Brush MakeLinearGradient(winrt::Windows::Foundation::Point startPt,
                         winrt::Windows::Foundation::Point endPt,
                         std::initializer_list<std::pair<double, winrt::Windows::UI::Color>> stops) {
    try {
        LinearGradientBrush lgb;
        lgb.StartPoint(startPt);
        lgb.EndPoint(endPt);
        for (const auto& [offset, col] : stops) {
            GradientStop gs;
            gs.Offset(offset);
            gs.Color(col);
            lgb.GradientStops().Append(gs);
        }
        return lgb;
    } catch (...) {
        if (stops.size() > 0) return MakeBrush(stops.begin()->second);
        return MakeBrush({0x00, 0x00, 0x00, 0x00});
    }
}

Brush MakeVerticalGradientBrush(winrt::Windows::UI::Color topCol, winrt::Windows::UI::Color botCol) {
    return MakeLinearGradient({0.5f, 0.0f}, {0.5f, 1.0f}, {{0.0, topCol}, {1.0, botCol}});
}

Brush MakeLiquidGlassRimBrush(bool isLight, std::optional<winrt::Windows::UI::Color> accentTint = std::nullopt) {
    winrt::Windows::UI::Color topLeft = isLight
        ? winrt::Windows::UI::Color{0xCC, 0xFF, 0xFF, 0xFF}
        : winrt::Windows::UI::Color{0x9E, 0xFF, 0xFF, 0xFF};
    winrt::Windows::UI::Color midA = isLight
        ? winrt::Windows::UI::Color{0x30, 0xFF, 0xFF, 0xFF}
        : winrt::Windows::UI::Color{0x24, 0xFF, 0xFF, 0xFF};
    winrt::Windows::UI::Color midB = isLight
        ? winrt::Windows::UI::Color{0x1E, 0x00, 0x00, 0x00}
        : winrt::Windows::UI::Color{0x12, 0xFF, 0xFF, 0xFF};
    winrt::Windows::UI::Color botRight = isLight
        ? winrt::Windows::UI::Color{0x88, 0xFF, 0xFF, 0xFF}
        : winrt::Windows::UI::Color{0x5C, 0xFF, 0xFF, 0xFF};

    if (accentTint) {
        midA = MixColor(midA, {midA.A, accentTint->R, accentTint->G, accentTint->B}, 0.45);
        botRight = MixColor(botRight, {botRight.A, accentTint->R, accentTint->G, accentTint->B}, 0.35);
    }

    return MakeLinearGradient(
        {0.0f, 0.0f}, {1.0f, 1.0f},
        {{0.0, topLeft}, {0.34, midA}, {0.68, midB}, {1.0, botRight}});
}

Brush MakeLiquidGlassSheenBrush(bool isLight, std::optional<winrt::Windows::UI::Color> coverTint = std::nullopt) {
    winrt::Windows::UI::Color c0 = isLight
        ? winrt::Windows::UI::Color{0x52, 0xFF, 0xFF, 0xFF}
        : winrt::Windows::UI::Color{0x28, 0xFF, 0xFF, 0xFF};
    winrt::Windows::UI::Color c1 = isLight
        ? winrt::Windows::UI::Color{0x10, 0xFF, 0xFF, 0xFF}
        : winrt::Windows::UI::Color{0x05, 0xFF, 0xFF, 0xFF};
    winrt::Windows::UI::Color c2 = isLight
        ? winrt::Windows::UI::Color{0x2C, 0xFF, 0xFF, 0xFF}
        : winrt::Windows::UI::Color{0x14, 0xFF, 0xFF, 0xFF};
    if (coverTint) {
        c1 = {static_cast<BYTE>(isLight ? 0x1E : 0x22), coverTint->R, coverTint->G, coverTint->B};
        c2 = MixColor(c2, {static_cast<BYTE>(isLight ? 0x2E : 0x26), coverTint->R, coverTint->G, coverTint->B}, 0.55);
    }
    return MakeLinearGradient({0.0f, 0.0f}, {1.0f, 1.0f}, {{0.0, c0}, {0.52, c1}, {1.0, c2}});
}

// Enables DWM HostBackdrop composition on a popup HWND so CompositionHostBackdropBrush
// stays active on ALL monitors even when the window is WS_EX_NOACTIVATE / unfocused.
void EnableHostBackdropOnPopupHwnd(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) return;

    struct ACCENT_POLICY {
        int AccentState;
        int AccentFlags;
        DWORD GradientColor;
        int AnimationId;
    };
    struct WINDOWCOMPOSITIONATTRIBDATA {
        DWORD Attrib;
        PVOID pvData;
        SIZE_T cbData;
    };
    using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
    static const auto pSetWca = reinterpret_cast<SetWindowCompositionAttribute_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute"));
    if (!pSetWca) return;

    // 5 = ACCENT_ENABLE_HOSTBACKDROP
    ACCENT_POLICY policy{5, 0, 0, 0};
    WINDOWCOMPOSITIONATTRIBDATA data{19 /*WCA_ACCENT_POLICY*/, &policy, sizeof(policy)};
    pSetWca(hWnd, &data);
}

void EnableHostBackdropForCurrentThreadPopups() {
    const DWORD curTid = GetCurrentThreadId();
    EnumThreadWindows(
        curTid,
        [](HWND hWnd, LPARAM) CALLBACK -> BOOL {
            if (IsWindowVisible(hWnd)) {
                wchar_t cls[64]{};
                if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) &&
                    _wcsicmp(cls, L"Xaml_WindowedPopupClass") == 0) {
                    EnableHostBackdropOnPopupHwnd(hWnd);
                }
            }
            return TRUE;
        },
        0);
}

struct PersistentBackdropHandle {
    Border hostElement{nullptr};
    winrt::event_token sizeToken{};

    void Detach() {
        if (hostElement) {
            if (sizeToken.value) {
                try { hostElement.SizeChanged(sizeToken); } catch (...) {}
                sizeToken = {};
            }
            try {
                winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(hostElement, nullptr);
            } catch (...) {}
            hostElement = nullptr;
        }
    }
};

PersistentBackdropHandle AttachPersistentBackdropVisual(
    Border const& backdropHost,
    double cornerRadius,
    bool useHostBackdrop = true) {
    PersistentBackdropHandle handle;
    if (!backdropHost) return handle;

    try {
        namespace Comp = winrt::Windows::UI::Composition;
        Comp::Visual elemVis = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(backdropHost);
        Comp::Compositor comp = elemVis.Compositor();

        Comp::SpriteVisual sprite = comp.CreateSpriteVisual();
        sprite.Brush(useHostBackdrop ? comp.CreateHostBackdropBrush() : comp.CreateBackdropBrush());

        Comp::CompositionRoundedRectangleGeometry rrect = comp.CreateRoundedRectangleGeometry();
        const float cr = static_cast<float>(std::max(0.0, cornerRadius));
        rrect.CornerRadius({cr, cr});

        const float initW = static_cast<float>(std::max(0.0, backdropHost.ActualWidth()));
        const float initH = static_cast<float>(std::max(0.0, backdropHost.ActualHeight()));
        sprite.Size({initW, initH});
        rrect.Size({initW, initH});
        sprite.Clip(comp.CreateGeometricClip(rrect));

        winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(backdropHost, sprite);

        handle.hostElement = backdropHost;
        handle.sizeToken = backdropHost.SizeChanged([sprite, rrect, cr](auto const&, SizeChangedEventArgs const& e) {
            try {
                const auto sz = e.NewSize();
                sprite.Size({sz.Width, sz.Height});
                rrect.Size({sz.Width, sz.Height});
                rrect.CornerRadius({cr, cr});
            } catch (...) {}
        });
    } catch (...) {}

    return handle;
}

void AnimateElementScaleSpring(UIElement const& elem, float targetScale, const std::wstring& profile, float originX = 0.5f, float originY = 0.5f) {
    if (!elem || profile == L"off") return;
    try {
        namespace Comp = winrt::Windows::UI::Composition;
        Comp::Visual vis = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(elem);
        Comp::Compositor comp = vis.Compositor();
        if (auto fe = elem.try_as<FrameworkElement>()) {
            const float w = static_cast<float>(fe.ActualWidth() > 1.0 ? fe.ActualWidth() : fe.Width());
            const float h = static_cast<float>(fe.ActualHeight() > 1.0 ? fe.ActualHeight() : fe.Height());
            if (w > 0.0f && h > 0.0f) {
                vis.CenterPoint({w * originX, h * originY, 0.0f});
            }
        }
        auto spring = comp.CreateSpringVector3Animation();
        spring.FinalValue(winrt::Windows::Foundation::Numerics::float3{targetScale, targetScale, 1.0f});
        if (profile == L"immersive_spring") {
            spring.DampingRatio(0.56f);
            spring.Period(std::chrono::milliseconds(46));
        } else if (profile == L"snappy") {
            spring.DampingRatio(0.82f);
            spring.Period(std::chrono::milliseconds(30));
        } else {
            spring.DampingRatio(0.76f);
            spring.Period(std::chrono::milliseconds(42));
        }
        vis.StartAnimation(L"Scale", spring);
    } catch (...) {}
}

bool StyleUsesBackdropBlur(std::wstring_view style) {
    return style == L"liquid_glass" ||
           style == L"pure_blur" ||
           style == L"acrylic" ||
           style == L"frosted" ||
           style == L"accent" ||
           style == L"translucent" ||
           style == L"smoke" ||
           style == L"accent_glass";
}

bool IsIslandBackgroundVisible(const IslandSettings& s) {
    return s.backgroundStyle != L"transparent";
}

// ===========================================================================
// AUDIO VISUALIZER XAML WIDGET (4 Modes: Bars, Wave, Beat Glow, Mirrored)
// ===========================================================================
struct VisualizerWidgetUI {
    Grid       root{nullptr};
    StackPanel barsRow{nullptr};
    std::vector<Border> bars;
    winrt::Windows::UI::Xaml::Shapes::Polygon  waveFill{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Polyline waveLine{nullptr};
    Border     beatGlowOuter{nullptr};
    Border     beatGlowInner{nullptr};
    ScaleTransform beatScale{nullptr};
    std::wstring builtStyle;
    int          builtCount = 0;

    bool         isBgCanvas = false;
    bool         reserveLayoutSpace = false;
    double       baseOpacity = 1.0;
    double       currentOpacity = 0.0;

    void Reset() {
        bars.clear();
        barsRow = nullptr;
        waveFill = nullptr;
        waveLine = nullptr;
        beatGlowOuter = nullptr;
        beatGlowInner = nullptr;
        beatScale = nullptr;
        root = nullptr;
        builtStyle.clear();
        builtCount = 0;
        isBgCanvas = false;
        reserveLayoutSpace = false;
        baseOpacity = 1.0;
        currentOpacity = 0.0;
    }
};

VisualizerWidgetUI BuildVisualizerWidget(const IslandSettings& s,
                                         const std::wstring& styleOverride,
                                         double width,
                                         double height,
                                         bool isBackgroundLayer,
                                         bool reserveSpace = false) {
    VisualizerWidgetUI ui;
    ui.builtStyle = styleOverride;
    ui.isBgCanvas = isBackgroundLayer;
    ui.reserveLayoutSpace = reserveSpace;
    ui.baseOpacity = isBackgroundLayer ? 0.34 : 1.0;
    ui.currentOpacity = 0.0;
    const int count = isBackgroundLayer
        ? std::clamp(s.visBarCount, 6, kMaxVisualizerBands)
        : std::clamp(s.visBarCount, 4, 24);
    ui.builtCount = count;

    Grid root;
    root.IsHitTestVisible(false);
    if (width > 0.0) root.Width(width);
    if (height > 0.0) root.Height(height);
    root.HorizontalAlignment(width > 0.0 ? HorizontalAlignment::Center : HorizontalAlignment::Stretch);
    root.VerticalAlignment(height > 0.0 ? VerticalAlignment::Center : VerticalAlignment::Stretch);
    root.Opacity(0.0);

    // Do NOT apply hard rectangular Clip to beat_glow so the aura radiates smoothly!
    if (styleOverride != L"beat_glow") {
        try {
            RectangleGeometry clip;
            root.Clip(clip);
            root.SizeChanged([clip](auto const&, SizeChangedEventArgs const& e) {
                try {
                    const auto sz = e.NewSize();
                    clip.Rect({0.0f, 0.0f, sz.Width, sz.Height});
                } catch (...) {}
            });
        } catch (...) {}
    }

    if (styleOverride == L"wave") {
        // Host wave inside Canvas so StrokeThickness NEVER expands parent Grid DesiredSize!
        Canvas waveCanvas;
        waveCanvas.IsHitTestVisible(false);

        winrt::Windows::UI::Xaml::Shapes::Polygon poly;
        waveCanvas.Children().Append(poly);
        ui.waveFill = poly;

        winrt::Windows::UI::Xaml::Shapes::Polyline line;
        line.StrokeThickness(isBackgroundLayer ? 1.4 : 1.8);
        line.StrokeLineJoin(PenLineJoin::Round);
        waveCanvas.Children().Append(line);
        ui.waveLine = line;

        root.Children().Append(waveCanvas);
    } else if (styleOverride == L"beat_glow") {
        Border outerGlow;
        const double cr = std::min(width > 0 ? width : 40.0, height > 0 ? height : 28.0) * 0.5;
        outerGlow.CornerRadius({cr, cr, cr, cr});
        outerGlow.HorizontalAlignment(HorizontalAlignment::Stretch);
        outerGlow.VerticalAlignment(VerticalAlignment::Stretch);
        outerGlow.Opacity(0.15);

        ScaleTransform st;
        st.ScaleX(1.0);
        st.ScaleY(1.0);
        outerGlow.RenderTransformOrigin({0.5f, 0.5f});
        outerGlow.RenderTransform(st);

        Border innerGlow;
        innerGlow.CornerRadius({cr, cr, cr, cr});
        innerGlow.Margin({3, 3, 3, 3});
        innerGlow.HorizontalAlignment(HorizontalAlignment::Stretch);
        innerGlow.VerticalAlignment(VerticalAlignment::Stretch);
        outerGlow.Child(innerGlow);

        root.Children().Append(outerGlow);
        ui.beatGlowOuter = outerGlow;
        ui.beatGlowInner = innerGlow;
        ui.beatScale = st;
    } else {
        // "bars" or "mirrored"
        const bool mirrored = (styleOverride == L"mirrored");
        const double cr = static_cast<double>(s.visBarCornerRadius);
        if (isBackgroundLayer) {
            // Host background bars in Canvas -> 0x0 DesiredSize, never stretches parent capsule/card!
            Canvas bgCanvas;
            bgCanvas.IsHitTestVisible(false);
            ui.bars.reserve(count);
            for (int i = 0; i < count; ++i) {
                Border bar;
                bar.Width(3.0);
                bar.Height(2.5);
                bar.CornerRadius({cr, cr, cr, cr});
                bgCanvas.Children().Append(bar);
                ui.bars.push_back(bar);
            }
            root.Children().Append(bgCanvas);
        } else {
            StackPanel row;
            row.Orientation(Orientation::Horizontal);
            row.HorizontalAlignment(HorizontalAlignment::Center);
            row.VerticalAlignment(mirrored ? VerticalAlignment::Center : VerticalAlignment::Bottom);
            const double gap = (count > 14) ? 1.5 : 2.0;
            row.Spacing(gap);

            const double estW = (width > 0.0)
                ? std::clamp((width - gap * (count - 1)) / count, 2.0, 6.0)
                : 3.0;

            ui.bars.reserve(count);
            for (int i = 0; i < count; ++i) {
                Border bar;
                bar.Width(estW);
                bar.Height(2.5);
                bar.CornerRadius({cr, cr, cr, cr});
                bar.VerticalAlignment(mirrored ? VerticalAlignment::Center : VerticalAlignment::Bottom);
                row.Children().Append(bar);
                ui.bars.push_back(bar);
            }
            root.Children().Append(row);
            ui.barsRow = row;
        }
    }

    ui.root = root;
    return ui;
}

Brush MakeVisualizerBrush(const IslandSettings& s,
                          const MediaSnapshot& media,
                          winrt::Windows::UI::Color fallbackTextCol,
                          BYTE alpha = 0xEE) {
    winrt::Windows::UI::Color primary = s.mediaAccentColor;
    if (s.visColorMode == L"cover") {
        primary = media.hasDominantColor ? media.dominantColor : s.mediaAccentColor;
    } else if (s.visColorMode == L"text") {
        primary = fallbackTextCol;
    } else if (s.visColorMode == L"custom") {
        primary = s.visCustomColor;
    } else if (s.visColorMode == L"gradient") {
        winrt::Windows::UI::Color top = media.hasDominantColor ? media.dominantColor : s.mediaAccentColor;
        winrt::Windows::UI::Color bot = s.visCustomColor;
        top.A = alpha;
        bot.A = static_cast<BYTE>(alpha * 0.78);
        return MakeVerticalGradientBrush(top, bot);
    }
    primary.A = alpha;
    return MakeBrush(primary);
}

void UpdateVisualizerWidget(VisualizerWidgetUI& ui,
                            const IslandSettings& s,
                            const MediaSnapshot& media,
                            const VisualizerSnapshot& vis,
                            winrt::Windows::UI::Color textCol,
                            bool forceVisibleWhenIdle = false) {
    if (!ui.root) return;

    const bool shouldShow = media.hasMedia &&
        (!s.visHideWhenPaused || media.isPlaying || vis.overallLevel > 0.01f || forceVisibleWhenIdle);
    const double targetOp = shouldShow ? ui.baseOpacity : 0.0;
    // Smooth exponential fade in/out so pausing/resuming never flashes abruptly!
    ui.currentOpacity += (targetOp - ui.currentOpacity) * 0.16;
    if (std::abs(targetOp - ui.currentOpacity) < 0.005) ui.currentOpacity = targetOp;

    if (ui.reserveLayoutSpace) {
        ui.root.Visibility(Visibility::Visible);
        ui.root.Opacity(ui.currentOpacity);
        if (ui.currentOpacity <= 0.004) return;
    } else {
        const bool visOn = (ui.currentOpacity > 0.004);
        ui.root.Visibility(visOn ? Visibility::Visible : Visibility::Collapsed);
        ui.root.Opacity(ui.currentOpacity);
        if (!visOn) return;
    }

    double w = ui.root.ActualWidth();
    if (w < 4.0) w = ui.root.Width() > 0 ? ui.root.Width() : 0.0;
    double h = ui.root.ActualHeight();
    if (h < 4.0) h = ui.root.Height() > 0 ? ui.root.Height() : 0.0;
    if (w < 4.0 || h < 4.0) return;

    if (ui.builtStyle == L"wave" && ui.waveFill && ui.waveLine) {
        const int n = std::max(4, ui.builtCount);
        PointCollection fillPts;
        PointCollection linePts;
        fillPts.Append({0.0f, static_cast<float>(h)});

        auto sampleBand = [&](double normX) -> double {
            const double idxF = normX * (n - 1);
            const int i0 = std::clamp(static_cast<int>(std::floor(idxF)), 0, n - 1);
            const int i1 = std::clamp(i0 + 1, 0, n - 1);
            const double frac = idxF - i0;
            // Smooth cosine interpolation
            const double mu = (1.0 - std::cos(frac * kPi)) * 0.5;
            return vis.bands[i0] * (1.0 - mu) + vis.bands[i1] * mu;
        };

        const int steps = std::max(24, n * 3);
        for (int sIdx = 0; sIdx <= steps; ++sIdx) {
            const double t = static_cast<double>(sIdx) / static_cast<double>(steps);
            const double edgeTaper = ui.isBgCanvas ? 1.0 : (0.35 + 0.65 * std::sin(t * kPi));
            const double amp = sampleBand(t) * edgeTaper;
            const float px = static_cast<float>(t * w);
            const float py = static_cast<float>(h - std::clamp(amp * (h * 0.90), 1.5, h - 1.5));
            fillPts.Append({px, py});
            linePts.Append({px, py});
        }
        fillPts.Append({static_cast<float>(w), static_cast<float>(h)});

        ui.waveFill.Points(fillPts);
        ui.waveLine.Points(linePts);
        ui.waveFill.Fill(MakeVisualizerBrush(s, media, textCol, 0x4A));
        ui.waveLine.Stroke(MakeVisualizerBrush(s, media, textCol, 0xEE));
    } else if (ui.builtStyle == L"beat_glow" && ui.beatGlowOuter) {
        const double pulse = std::clamp<double>(vis.bassLevel, 0.0, 1.0);
        ui.beatGlowOuter.Opacity(0.14 + pulse * 0.68);
        ui.beatGlowOuter.Background(MakeVisualizerBrush(s, media, textCol, 0x72));
        if (ui.beatGlowInner) {
            ui.beatGlowInner.Background(MakeVisualizerBrush(s, media, textCol, 0xAA));
        }
        if (ui.beatScale) {
            const double sc = 0.94 + pulse * 0.22;
            ui.beatScale.ScaleX(sc);
            ui.beatScale.ScaleY(sc);
        }
    } else if (!ui.bars.empty()) {
        const bool mirrored = (ui.builtStyle == L"mirrored");
        const int count = static_cast<int>(ui.bars.size());
        const double gap = (count > 14) ? 1.5 : 2.0;
        const double autoBarW = std::clamp((w - gap * (count - 1)) / count, 2.0, ui.isBgCanvas ? 10.0 : 7.0);
        const double barW = (s.visBarWidth > 0)
            ? std::min(static_cast<double>(s.visBarWidth), std::max(1.5, (w - gap * (count - 1)) / count))
            : autoBarW;
        const double totalBarsW = count * barW + (count - 1) * gap;
        const double startX = std::max(0.0, (w - totalBarsW) * 0.5);
        auto brush = MakeVisualizerBrush(s, media, textCol, 0xE8);

        for (int i = 0; i < count; ++i) {
            int bandIdx = i;
            if (mirrored) {
                const double distFromCenter = std::abs((i + 0.5) - count * 0.5) / (count * 0.5);
                bandIdx = std::clamp(static_cast<int>(std::round(distFromCenter * (count - 1))), 0, count - 1);
            }
            const double val = std::clamp<double>(vis.bands[bandIdx], 0.0, 1.0);
            const double minBarH = mirrored ? 3.0 : 2.5;
            const double barH = std::clamp(minBarH + val * (h - minBarH), minBarH, h);
            ui.bars[i].Width(barW);
            ui.bars[i].Height(barH);
            ui.bars[i].Background(brush);
            if (ui.isBgCanvas) {
                Canvas::SetLeft(ui.bars[i], startX + i * (barW + gap));
                Canvas::SetTop(ui.bars[i], mirrored ? ((h - barH) * 0.5) : (h - barH));
            }
        }
    }
}

// ===========================================================================
// SVG VECTOR PATH DATA (VPN + MEDIA + GEAR STUDIO ICON)
// ===========================================================================
constexpr std::wstring_view kSvgShield =
    L"M11.9999 23.999C11.7902 23.9991 11.5827 23.9551 11.3909 23.87C10.9999 23.699 1.90894 19.568 1.90894 11.999V7.24601C1.90769 6.09129 2.27044 4.96556 2.94563 4.02881C3.62081 3.09206 4.57408 2.39196 5.66994 2.02801L11.5249 0.0760076C11.8334 -0.0259869 12.1665 -0.0259869 12.4749 0.0760076L18.3299 2.02801C19.4257 2.39209 20.3789 3.09223 21.0541 4.02895C21.7292 4.96567 22.092 6.09133 22.0909 7.24601V11.999C22.0909 20.617 12.8669 23.791 12.4749 23.922C12.3218 23.9732 12.1614 23.9993 11.9999 23.999V23.999ZM11.9999 3.08001L6.61894 4.87401C6.121 5.03985 5.68789 5.3582 5.38098 5.78393C5.07407 6.20966 4.90892 6.72118 4.90894 7.24601V11.999C4.90894 16.734 10.3299 19.951 12.0769 20.864C13.8339 20.131 19.0909 17.481 19.0909 11.999V7.24601C19.091 6.72118 18.9258 6.20966 18.6189 5.78393C18.312 5.3582 17.8789 5.03985 17.3809 4.87401L11.9999 3.08001Z";

constexpr std::wstring_view kSvgShieldExclamation =
    L"M12 24.001C11.767 24.001 11.5372 23.9466 11.329 23.842L10.949 23.651C8.852 22.601 2 18.672 2 12.152V7.05199C1.99921 5.94257 2.34835 4.86116 2.99775 3.96166C3.64715 3.06217 4.56371 2.39041 5.617 2.04199L11.528 0.0769917C11.8346 -0.0240363 12.1654 -0.0240363 12.472 0.0769917L18.383 2.03699C19.4363 2.38541 20.3529 3.05717 21.0023 3.95666C21.6517 4.85616 22.0008 5.93757 22 7.04699V12.147C22 19.517 15.078 22.875 12.957 23.728L12.563 23.887C12.3845 23.9611 12.1933 23.9999 12 24.001V24.001ZM12 3.08099L6.561 4.88099C6.10567 5.03134 5.70952 5.32177 5.42916 5.71079C5.1488 6.0998 4.9986 6.56748 5 7.04699V12.147C5 16.754 10.143 19.852 12.068 20.847C13.968 20.039 19 17.403 19 12.147V7.04699C19.0006 6.56816 18.85 6.10138 18.5697 5.71317C18.2894 5.32495 17.8937 5.03512 17.439 4.88499L12 3.08099ZM13.5 12.501V6.50099C13.5 6.10317 13.342 5.72164 13.0607 5.44033C12.7794 5.15903 12.3978 5.00099 12 5.00099C11.6022 5.00099 11.2206 5.15903 10.9393 5.44033C10.658 5.72164 10.5 6.10317 10.5 6.50099V12.501C10.5 12.8988 10.658 13.2803 10.9393 13.5617C11.2206 13.843 11.6022 14.001 12 14.001C12.3978 14.001 12.7794 13.843 13.0607 13.5617C13.342 13.2803 13.5 12.8988 13.5 12.501ZM12 15.001C11.7033 15.001 11.4133 15.089 11.1666 15.2538C10.92 15.4186 10.7277 15.6529 10.6142 15.927C10.5007 16.2011 10.4709 16.5027 10.5288 16.7936C10.5867 17.0846 10.7296 17.3519 10.9393 17.5617C11.1491 17.7714 11.4164 17.9143 11.7074 17.9722C11.9983 18.03 12.2999 18.0003 12.574 17.8868C12.8481 17.7733 13.0824 17.581 13.2472 17.3343C13.412 17.0877 13.5 16.7977 13.5 16.501C13.5 16.1032 13.342 15.7216 13.0607 15.4403C12.7794 15.159 12.3978 15.001 12 15.001V15.001Z";

constexpr std::wstring_view kSvgShieldSolid =
    L"M18.581 2.14073L12.316 0.0517291C12.1109 -0.016592 11.8891 -0.016592 11.684 0.0517291L5.418 2.14073C4.42209 2.47178 3.55582 3.10823 2.94224 3.95967C2.32866 4.81111 1.99897 5.83424 2 6.88373V12.0007C2 19.5637 11.2 23.7407 11.594 23.9147C11.7218 23.9715 11.8601 24.0009 12 24.0009C12.1399 24.0009 12.2782 23.9715 12.406 23.9147C12.8 23.7407 22 19.5637 22 12.0007V6.88373C22.001 5.83412 21.6711 4.81089 21.0574 3.95944C20.4436 3.10799 19.5771 2.47161 18.581 2.14073V2.14073Z";

constexpr std::wstring_view kSvgShieldCheckSolid =
    L"M18.581 2.14073L12.316 0.0517291C12.1109 -0.016592 11.8891 -0.016592 11.684 0.0517291L5.419 2.14073C4.42291 2.47161 3.55642 3.10799 2.94265 3.95944C2.32887 4.81089 1.99904 5.83412 2 6.88373V12.0007C2 19.5637 11.2 23.7407 11.594 23.9147C11.7218 23.9715 11.8601 24.0009 12 24.0009C12.1399 24.0009 12.2782 23.9715 12.406 23.9147C12.8 23.7407 22 19.5637 22 12.0007V6.88373C22.001 5.83412 21.6711 4.81089 21.0574 3.95944C20.4436 3.10799 19.5771 2.47161 18.581 2.14073V2.14073ZM16.718 9.71773L12.446 13.9897C12.2712 14.1657 12.0632 14.3052 11.834 14.4002C11.6048 14.4951 11.3591 14.5435 11.111 14.5427H11.078C10.8249 14.5389 10.5752 14.4837 10.344 14.3806C10.1128 14.2774 9.90498 14.1285 9.733 13.9427L7.427 11.5427C7.32713 11.4501 7.24725 11.338 7.19226 11.2133C7.13726 11.0887 7.10831 10.9542 7.10718 10.8179C7.10606 10.6817 7.13278 10.5467 7.1857 10.4211C7.23863 10.2956 7.31665 10.1822 7.41497 10.0879C7.51329 9.99363 7.62985 9.92042 7.75748 9.87278C7.88511 9.82515 8.02113 9.80409 8.15719 9.81091C8.29325 9.81773 8.42648 9.85227 8.54872 9.91243C8.67095 9.97258 8.7796 10.0571 8.868 10.1607L11.112 12.5007L15.3 8.30073C15.4886 8.11857 15.7412 8.01778 16.0034 8.02006C16.2656 8.02234 16.5164 8.1275 16.7018 8.31291C16.8872 8.49832 16.9924 8.74913 16.9947 9.01133C16.997 9.27353 16.8962 9.52613 16.714 9.71473L16.718 9.71773Z";

constexpr std::wstring_view kSvgShieldExclamationSolid =
    L"M18.581 2.14073L12.316 0.0517291C12.1109 -0.016592 11.8891 -0.016592 11.684 0.0517291L5.418 2.14073C4.42209 2.47178 3.55582 3.10823 2.94224 3.95967C2.32866 4.81111 1.99897 5.83424 2 6.88373V12.0007C2 19.5637 11.2 23.7407 11.594 23.9147C11.7218 23.9715 11.8601 24.0009 12 24.0009C12.1399 24.0009 12.2782 23.9715 12.406 23.9147C12.8 23.7407 22 19.5637 22 12.0007V6.88373C22.001 5.83412 21.6711 4.81089 21.0574 3.95944C20.4436 3.10799 19.5771 2.47161 18.581 2.14073V2.14073ZM12 19.0007C11.8022 19.0007 11.6089 18.9421 11.4444 18.8322C11.28 18.7223 11.1518 18.5661 11.0761 18.3834C11.0004 18.2007 10.9806 17.9996 11.0192 17.8056C11.0578 17.6117 11.153 17.4335 11.2929 17.2936C11.4327 17.1538 11.6109 17.0585 11.8049 17.0199C11.9989 16.9814 12.2 17.0012 12.3827 17.0769C12.5654 17.1525 12.7216 17.2807 12.8315 17.4452C12.9414 17.6096 13 17.8029 13 18.0007C13 18.2659 12.8946 18.5203 12.7071 18.7078C12.5196 18.8954 12.2652 19.0007 12 19.0007ZM13 14.0007C13 14.2659 12.8946 14.5203 12.7071 14.7078C12.5196 14.8954 12.2652 15.0007 12 15.0007C11.7348 15.0007 11.4804 14.8954 11.2929 14.7078C11.1054 14.5203 11 14.2659 11 14.0007V6.00073C11 5.73551 11.1054 5.48116 11.2929 5.29362C11.4804 5.10609 11.7348 5.00073 12 5.00073C12.2652 5.00073 12.5196 5.10609 12.7071 5.29362C12.8946 5.48116 13 5.73551 13 6.00073V14.0007Z";

constexpr std::wstring_view kSvgGlobe =
    L"M12 0C9.62663 0 7.30655 0.703788 5.33316 2.02236C3.35977 3.34094 1.8217 5.21509 0.913451 7.4078C0.00519943 9.60051 -0.232441 12.0133 0.230582 14.3411C0.693605 16.6689 1.83649 18.8071 3.51472 20.4853C5.19295 22.1635 7.33115 23.3064 9.65892 23.7694C11.9867 24.2324 14.3995 23.9948 16.5922 23.0866C18.7849 22.1783 20.6591 20.6402 21.9776 18.6668C23.2962 16.6935 24 14.3734 24 12C23.9966 8.81846 22.7312 5.76821 20.4815 3.51852C18.2318 1.26883 15.1815 0.00344108 12 0V0ZM20.941 11H17.463C17.2362 8.39489 16.4558 5.86823 15.174 3.589C16.7235 4.17499 18.0815 5.17671 19.0989 6.48411C20.1163 7.79151 20.7537 9.35402 20.941 11V11ZM9.68501 14H14.315C13.9213 16.0948 13.1359 18.0964 12 19.9C10.864 18.0965 10.0786 16.0948 9.68501 14V14ZM9.55301 11C9.83307 8.54378 10.67 6.18386 12 4.1C13.3302 6.18379 14.1671 8.54374 14.447 11H9.55301ZM8.82601 3.589C7.54417 5.86823 6.76377 8.39489 6.53701 11H3.05901C3.24635 9.35402 3.88372 7.79151 4.9011 6.48411C5.91847 5.17671 7.2765 4.17499 8.82601 3.589V3.589ZM3.23201 14H6.64101C6.97749 16.2511 7.7177 18.423 8.82601 20.411C7.43814 19.885 6.20149 19.0248 5.22569 17.9064C4.24989 16.7881 3.56509 15.4463 3.23201 14V14ZM15.174 20.411C16.2828 18.4231 17.023 16.2512 17.359 14H20.768C20.4349 15.4463 19.7501 16.7881 18.7743 17.9064C17.7985 19.0248 16.5619 19.885 15.174 20.411V20.411Z";

constexpr std::wstring_view kSvgWorld =
    L"M12 0C9.62663 0 7.30655 0.703788 5.33316 2.02236C3.35977 3.34094 1.8217 5.21509 0.913451 7.4078C0.00519943 9.60051 -0.232441 12.0133 0.230582 14.3411C0.693605 16.6689 1.83649 18.8071 3.51472 20.4853C5.19295 22.1635 7.33115 23.3064 9.65892 23.7694C11.9867 24.2324 14.3995 23.9948 16.5922 23.0866C18.7849 22.1783 20.6591 20.6402 21.9776 18.6668C23.2962 16.6935 24 14.3734 24 12C23.9966 8.81846 22.7312 5.76821 20.4815 3.51852C18.2318 1.26883 15.1815 0.00344108 12 0V0ZM12.5 20.975V19.69C12.5 18.5787 12.0586 17.513 11.2728 16.7272C10.487 15.9414 9.42126 15.5 8.31001 15.5H8.30001C7.88714 15.5 7.47831 15.4187 7.09688 15.2607C6.71545 15.1026 6.36889 14.871 6.07701 14.579L3.02401 11.524C3.10556 9.93535 3.60741 8.39683 4.47829 7.06565C5.34917 5.73447 6.55785 4.65836 7.98081 3.94728C9.40378 3.23621 10.99 2.91566 12.5774 3.01839C14.1649 3.12112 15.6966 3.64345 17.016 4.532C16.7512 4.72633 16.4315 4.83139 16.103 4.832H14.669C14.4645 4.832 14.2621 4.87232 14.0732 4.95065C13.8844 5.02899 13.7128 5.1438 13.5684 5.28851C13.424 5.43322 13.3095 5.605 13.2315 5.79401C13.1535 5.98301 13.1136 6.18554 13.114 6.39V7.432C13.114 7.84441 12.9502 8.23993 12.6586 8.53155C12.3669 8.82317 11.9714 8.987 11.559 8.987V8.987C11.3545 8.98647 11.1518 9.02631 10.9627 9.10422C10.7736 9.18213 10.6017 9.29659 10.4569 9.44103C10.312 9.58548 10.1972 9.75708 10.1188 9.946C10.0404 10.1349 10 10.3375 10 10.542V11.584C10 11.9964 10.1638 12.3919 10.4555 12.6836C10.7471 12.9752 11.1426 13.139 11.555 13.139H15.711C16.1234 13.139 16.5189 13.3028 16.8106 13.5945C17.1022 13.8861 17.266 14.2816 17.266 14.694V16.214C17.266 16.4183 17.3063 16.6206 17.3845 16.8094C17.4628 16.9981 17.5775 17.1696 17.722 17.314L18.555 18.147C16.9767 19.8349 14.8074 20.8481 12.5 20.975Z";

constexpr std::wstring_view kSvgCloudCheck =
    L"M11.671 23.9999C11.212 24.0001 10.7574 23.9096 10.3334 23.7337C9.90934 23.5578 9.5242 23.3 9.20004 22.9749L5.81004 19.5559C5.52998 19.2733 5.37364 18.8911 5.37542 18.4932C5.3772 18.0953 5.53696 17.7145 5.81954 17.4344C6.10213 17.1544 6.4844 16.998 6.88226 16.9998C7.28012 17.0016 7.66098 17.1613 7.94104 17.4439L11.326 20.8579C11.4195 20.9495 11.5452 21.0009 11.676 21.0009C11.8069 21.0009 11.9326 20.9495 12.026 20.8579L17.44 15.4429C17.7214 15.1615 18.1031 15.0034 18.501 15.0034C18.899 15.0034 19.2806 15.1615 19.562 15.4429C19.8434 15.7243 20.0015 16.106 20.0015 16.5039C20.0015 16.9019 19.8434 17.2835 19.562 17.5649L14.147 22.9789C13.822 23.3038 13.4359 23.5613 13.0109 23.7365C12.586 23.9118 12.1307 24.0013 11.671 23.9999V23.9999ZM2.08504 18.8999C2.46834 18.7782 2.78863 18.5111 2.9771 18.1558C3.16557 17.8005 3.2072 17.3855 3.09304 16.9999C2.93659 16.3879 2.99457 15.7408 3.25732 15.1663C3.52007 14.5919 3.97173 14.1248 4.53704 13.8429C5.11534 13.5314 5.54658 13.0034 5.73627 12.3745C5.92596 11.7457 5.85864 11.0673 5.54904 10.4879C5.0335 9.4695 4.87301 8.30802 5.09304 7.18794C5.2821 6.15232 5.78996 5.20163 6.54566 4.46871C7.30135 3.73578 8.26713 3.25724 9.30804 3.09994C9.99248 2.99638 10.6907 3.03051 11.3618 3.20034C12.0329 3.37017 12.6633 3.67227 13.216 4.08894C13.7602 4.49701 14.2174 5.00962 14.5609 5.59673C14.9043 6.18384 15.1271 6.83361 15.216 7.50794C15.2598 7.8345 15.4098 8.13758 15.6429 8.37038C15.8761 8.60317 16.1794 8.75272 16.506 8.79594C17.8205 8.97008 19.0177 9.64276 19.85 10.6748C20.6824 11.7069 21.0863 13.0194 20.978 14.3409V14.3939C20.9644 14.5881 20.9895 14.7831 21.052 14.9675C21.1145 15.1519 21.213 15.322 21.342 15.4678C21.4709 15.6137 21.6276 15.7324 21.8029 15.8171C21.9782 15.9018 22.1686 15.9507 22.363 15.9609C22.7639 15.9822 23.1571 15.8457 23.4586 15.5807C23.76 15.3157 23.9458 14.9432 23.976 14.5429C24.1225 12.6484 23.6033 10.7621 22.508 9.20934C21.4127 7.65658 19.8099 6.53463 17.976 6.03694C17.5022 4.30244 16.4643 2.77511 15.026 1.69595C14.1577 1.03857 13.167 0.561028 12.1118 0.291274C11.0567 0.0215188 9.95832 -0.0350268 8.88104 0.124947C7.22049 0.372024 5.67866 1.13183 4.47111 2.29815C3.26355 3.46446 2.45065 4.97897 2.14604 6.62994C1.8295 8.25545 2.01829 9.93892 2.68704 11.4539C1.65911 12.1044 0.863558 13.0637 0.414443 14.1942C-0.0346712 15.3247 -0.114276 16.5684 0.187044 17.7469L0.234044 17.9209C0.322152 18.2248 0.507457 18.4915 0.76158 18.6801C1.0157 18.8686 1.32463 18.9687 1.64104 18.9649C1.79138 18.9645 1.94088 18.9426 2.08504 18.8999V18.8999Z";

constexpr std::wstring_view kSvgDatabase =
    L"M22.5622 8.5C23.2538 7.79844 23.7225 6.90798 23.9092 5.94068C24.096 4.97338 23.9924 3.97245 23.6117 3.06385C23.2309 2.15524 22.5899 1.37955 21.7694 0.834372C20.9488 0.289197 19.9853 -0.00110165 19.0002 0H5.00016C4.015 -0.00110165 3.05152 0.289197 2.23095 0.834372C1.41038 1.37955 0.769392 2.15524 0.388632 3.06385C0.00787267 3.97245 -0.0956446 4.97338 0.0911059 5.94068C0.277856 6.90798 0.746531 7.79844 1.43816 8.5C0.516762 9.43189 0 10.6895 0 12C0 13.3105 0.516762 14.5681 1.43816 15.5C0.746531 16.2016 0.277856 17.092 0.0911059 18.0593C-0.0956446 19.0266 0.00787267 20.0276 0.388632 20.9362C0.769392 21.8448 1.41038 22.6205 2.23095 23.1656C3.05152 23.7108 4.015 24.0011 5.00016 24H19.0002C19.9853 24.0011 20.9488 23.7108 21.7694 23.1656C22.5899 22.6205 23.2309 21.8448 23.6117 20.9362C23.9924 20.0276 24.096 19.0266 23.9092 18.0593C23.7225 17.092 23.2538 16.2016 22.5622 15.5C23.4836 14.5681 24.0003 13.3105 24.0003 12C24.0003 10.6895 23.4836 9.43189 22.5622 8.5V8.5ZM5.00016 14C4.46972 14 3.96102 13.7893 3.58594 13.4142C3.21087 13.0391 3.00016 12.5304 3.00016 12C3.00016 11.4696 3.21087 10.9609 3.58594 10.5858C3.96102 10.2107 4.46972 10 5.00016 10V10.5C5.00016 10.8978 5.15819 11.2794 5.4395 11.5607C5.7208 11.842 6.10233 12 6.50016 12C6.89798 12 7.27951 11.842 7.56082 11.5607C7.84212 11.2794 8.00016 10.8978 8.00016 10.5V10H10.0002V10.5C10.0002 10.8978 10.1582 11.2794 10.4395 11.5607C10.7208 11.842 11.1023 12 11.5002 12C11.898 12 12.2795 11.842 12.5608 11.5607C12.8421 11.2794 13.0002 10.8978 13.0002 10.5V10H19.0002C19.5306 10 20.0393 10.2107 20.4144 10.5858C20.7894 10.9609 21.0002 11.4696 21.0002 12C21.0002 12.5304 20.7894 13.0391 20.4144 13.4142C20.0393 13.7893 19.5306 14 19.0002 14H5.00016ZM5.00016 3V3.5C5.00016 3.89783 5.15819 4.27936 5.4395 4.56066C5.7208 4.84197 6.10233 5 6.50016 5C6.89798 5 7.27951 4.84197 7.56082 4.56066C7.84212 4.27936 8.00016 3.89783 8.00016 3.5V3H10.0002V3.5C10.0002 3.89783 10.1582 4.27936 10.4395 4.56066C10.7208 4.84197 11.1023 5 11.5002 5C11.898 5 12.2795 4.84197 12.5608 4.56066C12.8421 4.27936 13.0002 3.89783 13.0002 3.5V3H19.0002C19.5306 3 20.0393 3.21072 20.4144 3.58579C20.7894 3.96086 21.0002 4.46957 21.0002 5C21.0002 5.53044 20.7894 6.03914 20.4144 6.41422C20.0393 6.78929 19.5306 7 19.0002 7H5.00016C4.46972 7 3.96102 6.78929 3.58594 6.41422C3.21087 6.03914 3.00016 5.53044 3.00016 5C3.00016 4.46957 3.21087 3.96086 3.58594 3.58579C3.96102 3.21072 4.46972 3 5.00016 3V3ZM19.0002 21H5.00016C4.46972 21 3.96102 20.7893 3.58594 20.4142C3.21087 20.0391 3.00016 19.5304 3.00016 19C3.00016 18.4696 3.21087 17.9609 3.58594 17.5858C3.96102 17.2107 4.46972 17 5.00016 17V17.5C5.00016 17.8978 5.15819 18.2794 5.4395 18.5607C5.7208 18.842 6.10233 19 6.50016 19C6.89798 19 7.27951 18.842 7.56082 18.5607C7.84212 18.2794 8.00016 17.8978 8.00016 17.5V17H10.0002V17.5C10.0002 17.8978 10.1582 18.2794 10.4395 18.5607C10.7208 18.842 11.1023 19 11.5002 19C11.898 19 12.2795 18.842 12.5608 18.5607C12.8421 18.2794 13.0002 17.8978 13.0002 17.5V17H19.0002C19.5306 17 20.0393 17.2107 20.4144 17.5858C20.7894 17.9609 21.0002 18.4696 21.0002 19C21.0002 19.5304 20.7894 20.0391 20.4144 20.4142C20.0393 20.7893 19.5306 21 19.0002 21Z";

constexpr std::wstring_view kSvgPhysics =
    L"M22.4 1.59241C20.588 -0.214594 17.4 -1.16659 11.983 2.60041C6.57096 -1.16559 3.37796 -0.214594 1.56996 1.59241C-0.238037 3.39941 -1.19004 6.59041 2.57796 12.0004C-1.19004 17.4104 -0.237037 20.6004 1.56996 22.4084C2.06847 22.9222 2.6664 23.329 3.32728 23.604C3.98817 23.8791 4.69816 24.0167 5.41396 24.0084C7.11396 24.0084 9.27096 23.3084 11.983 21.4144C14.696 23.3034 16.851 24.0094 18.552 24.0094C19.2678 24.018 19.9779 23.8806 20.6388 23.6055C21.2997 23.3304 21.8976 22.9234 22.396 22.4094C24.2 20.6004 25.157 17.4104 21.388 12.0004C25.157 6.59041 24.2 3.40041 22.4 1.59241V1.59241ZM18.472 3.00841C18.8043 2.99772 19.1353 3.0549 19.4448 3.17646C19.7543 3.29802 20.0357 3.48141 20.272 3.71541C21.627 5.06941 20.857 7.31541 19.449 9.51541C18.743 8.69441 17.962 7.84041 17.049 6.93141C16.136 6.02241 15.285 5.24241 14.464 4.53641C15.6395 3.67824 17.0235 3.15063 18.472 3.00841V3.00841ZM17.617 12.0004C16.649 13.1714 15.659 14.2144 14.929 14.9444C14.199 15.6744 13.154 16.6644 11.983 17.6314C10.812 16.6644 9.76796 15.6754 9.03796 14.9444C8.30796 14.2134 7.31696 13.1714 6.34996 12.0004C7.31696 10.8294 8.30696 9.78641 9.03796 9.05641C9.76896 8.32641 10.811 7.33541 11.983 6.36841C13.155 7.33541 14.198 8.32541 14.929 9.05641C15.66 9.78741 16.649 10.8294 17.617 12.0004ZM3.69396 3.71541C3.93015 3.48136 4.2116 3.29794 4.52109 3.17638C4.83059 3.05482 5.16162 2.99766 5.49396 3.00841C6.94203 3.15123 8.32536 3.67956 9.49996 4.53841C8.67796 5.24441 7.82396 6.02441 6.91496 6.93341C6.00596 7.84241 5.22296 8.70041 4.51696 9.51741C3.10996 7.31341 2.33896 5.06941 3.69396 3.71541V3.71541ZM3.69396 20.2854C2.33896 18.9314 3.10996 16.6854 4.51696 14.4854C5.22296 15.3064 6.00396 16.1604 6.91696 17.0694C7.82996 17.9784 8.67896 18.7694 9.49596 19.4694C7.28996 20.8714 5.04796 21.6384 3.69396 20.2854V20.2854ZM20.272 20.2854C18.917 21.6394 16.672 20.8714 14.472 19.4674C15.29 18.7674 16.148 17.9724 17.053 17.0674C17.958 16.1624 18.743 15.3044 19.453 14.4834C20.857 16.6874 21.627 18.9314 20.272 20.2854V20.2854Z M12 14.0002C13.1046 14.0002 14 13.1048 14 12.0002C14 10.8957 13.1046 10.0002 12 10.0002C10.8954 10.0002 10 10.8957 10 12.0002C10 13.1048 10.8954 14.0002 12 14.0002Z";

constexpr std::wstring_view kSvgExclamation =
    L"M12 0C5.37258 0 0 5.37258 0 12C0 18.6274 5.37258 24 12 24C18.6274 24 24 18.6274 24 12C23.9928 5.37553 18.6245 0.00717187 12 0ZM12 21C7.02942 21 3 16.9706 3 12C3 7.02942 7.02942 3 12 3C16.9706 3 21 7.02942 21 12C20.9945 16.9683 16.9683 20.9945 12 21Z M12 15.091C12.8284 15.091 13.5 14.4195 13.5 13.591V6.59106C13.5 5.76264 12.8284 5.09106 12 5.09106C11.1716 5.09106 10.5 5.76264 10.5 6.59106V13.591C10.5 14.4195 11.1716 15.091 12 15.091Z M12.0051 19C12.8336 19 13.5051 18.3284 13.5051 17.5C13.5051 16.6716 12.8336 16 12.0051 16C11.1767 16 10.5051 16.6716 10.5051 17.5C10.5051 18.3284 11.1767 19 12.0051 19Z";

constexpr std::wstring_view kSvgMediaPlay =
    L"M7.5 4.4C6.6 3.9 5.5 4.5 5.5 5.6V18.4C5.5 19.5 6.6 20.1 7.5 19.6L19.1 13.2C20.1 12.7 20.1 11.3 19.1 10.8L7.5 4.4Z";

constexpr std::wstring_view kSvgMediaPause =
    L"M7 4.5H8C8.83 4.5 9.5 5.17 9.5 6V18C9.5 18.83 8.83 19.5 8 19.5H7C6.17 19.5 5.5 18.83 5.5 18V6C5.5 5.17 6.17 4.5 7 4.5Z M16 4.5H17C17.83 4.5 18.5 5.17 18.5 6V18C18.5 18.83 17.83 19.5 17 19.5H16C15.17 19.5 14.5 18.83 14.5 18V6C14.5 5.17 15.17 4.5 16 4.5Z";

constexpr std::wstring_view kSvgMediaPrev =
    L"M5.75 5C6.44 5 7 5.56 7 6.25V17.75C7 18.44 6.44 19 5.75 19C5.06 19 4.5 18.44 4.5 17.75V6.25C4.5 5.56 5.06 5 5.75 5Z M17.7 5.6L9.1 10.9C8.2 11.4 8.2 12.6 9.1 13.1L17.7 18.4C18.6 18.9 19.5 18.3 19.5 17.3V6.7C19.5 5.7 18.6 5.1 17.7 5.6Z";

constexpr std::wstring_view kSvgMediaNext =
    L"M18.25 5C18.94 5 19.5 5.56 19.5 6.25V17.75C19.5 18.44 18.94 19 18.25 19C17.56 19 17 18.44 17 17.75V6.25C17 5.56 17.56 5 18.25 5Z M6.3 5.6L14.9 10.9C15.8 11.4 15.8 12.6 14.9 13.1L6.3 18.4C5.4 18.9 4.5 18.3 4.5 17.3V6.7C4.5 5.7 5.4 5.1 6.3 5.6Z";

constexpr std::wstring_view kSvgMediaNote =
    L"M14 4.5L19.5 3.1C20.1 2.95 20.6 3.4 20.6 4V6.2C20.6 6.65 20.3 7.05 19.85 7.16L16 8.1V15.5C16 17.43 14.43 19 12.5 19C10.57 19 9 17.43 9 15.5C9 13.57 10.57 12 12.5 12C13.05 12 13.56 12.12 14 12.34V4.5Z";

constexpr std::wstring_view kSvgMediaShuffle =
    L"M16.3 5.2C16.7 4.8 17.3 4.8 17.7 5.2L20.7 8.2C21.1 8.6 21.1 9.2 20.7 9.6L17.7 12.6C17.3 13 16.7 13 16.3 12.6C15.9 12.2 15.9 11.6 16.3 11.2L17.6 9.9H15.2C14.1 9.9 13.1 10.5 12.5 11.4L10.3 14.9C9.3 16.4 7.7 17.3 5.9 17.3H4C3.4 17.3 3 16.9 3 16.3C3 15.7 3.4 15.3 4 15.3H5.9C7 15.3 8 14.7 8.6 13.8L10.8 10.3C11.8 8.8 13.4 7.9 15.2 7.9H17.6L16.3 6.6C15.9 6.2 15.9 5.6 16.3 5.2Z M4 6.7H5.9C7.4 6.7 8.8 7.3 9.7 8.4L8.6 10.1C7.9 9.2 6.9 8.7 5.9 8.7H4C3.4 8.7 3 8.3 3 7.7C3 7.1 3.4 6.7 4 6.7Z M17.7 14.2L20.7 17.2C21.1 17.6 21.1 18.2 20.7 18.6L17.7 21.6C17.3 22 16.7 22 16.3 21.6C15.9 21.2 15.9 20.6 16.3 20.2L17.6 18.9H15.2C13.8 18.9 12.5 18.3 11.5 17.3L12.7 15.6C13.3 16.4 14.2 16.9 15.2 16.9H17.6L16.3 15.6C15.9 15.2 15.9 14.6 16.3 14.2C16.7 13.8 17.3 13.8 17.7 14.2Z";

constexpr std::wstring_view kSvgMediaRepeat =
    L"M17.3 3.3C17.7 2.9 18.3 2.9 18.7 3.3L21.5 6.1C21.9 6.5 21.9 7.1 21.5 7.5L18.7 10.3C18.3 10.7 17.7 10.7 17.3 10.3C16.9 9.9 16.9 9.3 17.3 8.9L18.4 7.8H7.5C5.8 7.8 4.5 9.1 4.5 10.8V12C4.5 12.6 4.1 13 3.5 13C2.9 13 2.5 12.6 2.5 12V10.8C2.5 8 4.7 5.8 7.5 5.8H18.4L17.3 4.7C16.9 4.3 16.9 3.7 17.3 3.3Z M20.5 11C21.1 11 21.5 11.4 21.5 12V13.2C21.5 16 19.3 18.2 16.5 18.2H5.6L6.7 19.3C7.1 19.7 7.1 20.3 6.7 20.7C6.3 21.1 5.7 21.1 5.3 20.7L2.5 17.9C2.1 17.5 2.1 16.9 2.5 16.5L5.3 13.7C5.7 13.3 6.3 13.3 6.7 13.7C7.1 14.1 7.1 14.7 6.7 15.1L5.6 16.2H16.5C18.2 16.2 19.5 14.9 19.5 13.2V12C19.5 11.4 19.9 11 20.5 11Z";

constexpr std::wstring_view kSvgMediaRepeatOne =
    L"M17.3 3.3C17.7 2.9 18.3 2.9 18.7 3.3L21.5 6.1C21.9 6.5 21.9 7.1 21.5 7.5L18.7 10.3C18.3 10.7 17.7 10.7 17.3 10.3C16.9 9.9 16.9 9.3 17.3 8.9L18.4 7.8H7.5C5.8 7.8 4.5 9.1 4.5 10.8V12C4.5 12.6 4.1 13 3.5 13C2.9 13 2.5 12.6 2.5 12V10.8C2.5 8 4.7 5.8 7.5 5.8H18.4L17.3 4.7C16.9 4.3 16.9 3.7 17.3 3.3Z M20.5 11C21.1 11 21.5 11.4 21.5 12V13.2C21.5 16 19.3 18.2 16.5 18.2H5.6L6.7 19.3C7.1 19.7 7.1 20.3 6.7 20.7C6.3 21.1 5.7 21.1 5.3 20.7L2.5 17.9C2.1 17.5 2.1 16.9 2.5 16.5L5.3 13.7C5.7 13.3 6.3 13.3 6.7 13.7C7.1 14.1 7.1 14.7 6.7 15.1L5.6 16.2H16.5C18.2 16.2 19.5 14.9 19.5 13.2V12C19.5 11.4 19.9 11 20.5 11Z M11.2 9.2H12.9V14.8H11.4V10.7L10.3 11.3L9.8 10.2L11.2 9.2Z";

constexpr std::wstring_view kSvgMediaAdd =
    L"M12 4.5C12.55 4.5 13 4.95 13 5.5V11H18.5C19.05 11 19.5 11.45 19.5 12C19.5 12.55 19.05 13 18.5 13H13V18.5C13 19.05 12.55 19.5 12 19.5C11.45 19.5 11 19.05 11 18.5V13H5.5C4.95 13 4.5 12.55 4.5 12C4.5 11.45 4.95 11 5.5 11H11V5.5C11 4.95 11.45 4.5 12 4.5Z";

constexpr std::wstring_view kSvgMediaCheck =
    L"M19.7 6.3C20.1 6.7 20.1 7.3 19.7 7.7L10.4 17C10 17.4 9.4 17.4 9 17L4.3 12.3C3.9 11.9 3.9 11.3 4.3 10.9C4.7 10.5 5.3 10.5 5.7 10.9L9.7 14.9L18.3 6.3C18.7 5.9 19.3 5.9 19.7 6.3Z";

constexpr std::wstring_view kSvgMediaAddBold =
    L"M12 4.5C12.83 4.5 13.5 5.17 13.5 6V10.5H18C18.83 10.5 19.5 11.17 19.5 12C19.5 12.83 18.83 13.5 18 13.5H13.5V18C13.5 18.83 12.83 19.5 12 19.5C11.17 19.5 10.5 18.83 10.5 18V13.5H6C5.17 13.5 4.5 12.83 4.5 12C4.5 11.17 5.17 10.5 6 10.5H10.5V6C10.5 5.17 11.17 4.5 12 4.5Z";

constexpr std::wstring_view kSvgMediaCheckBold =
    L"M20.3 6.2C20.9 6.8 20.9 7.7 20.3 8.3L10.7 17.9C10.1 18.5 9.1 18.5 8.5 17.9L3.7 13.1C3.1 12.5 3.1 11.6 3.7 11.0C4.3 10.4 5.2 10.4 5.8 11.0L9.6 14.8L18.2 6.2C18.8 5.6 19.7 5.6 20.3 6.2Z";

constexpr std::wstring_view kSvgSettingsSliders =
    L"M4 6.5C4 5.95 4.45 5.5 5 5.5H10.1C10.5 4.35 11.6 3.5 12.9 3.5C14.2 3.5 15.3 4.35 15.7 5.5H19C19.55 5.5 20 5.95 20 6.5C20 7.05 19.55 7.5 19 7.5H15.7C15.3 8.65 14.2 9.5 12.9 9.5C11.6 9.5 10.5 8.65 10.1 7.5H5C4.45 7.5 4 7.05 4 6.5ZM12.9 5.3C12.24 5.3 11.7 5.84 11.7 6.5C11.7 7.16 12.24 7.7 12.9 7.7C13.56 7.7 14.1 7.16 14.1 6.5C14.1 5.84 13.56 5.3 12.9 5.3ZM4 17.5C4 16.95 4.45 16.5 5 16.5H8.3C8.7 15.35 9.8 14.5 11.1 14.5C12.4 14.5 13.5 15.35 13.9 16.5H19C19.55 16.5 20 16.95 20 17.5C20 18.05 19.55 18.5 19 18.5H13.9C13.5 19.65 12.4 20.5 11.1 20.5C9.8 20.5 8.7 19.65 8.3 18.5H5C4.45 18.5 4 18.05 4 17.5ZM11.1 16.3C10.44 16.3 9.9 16.84 9.9 17.5C9.9 18.16 10.44 18.7 11.1 18.7C11.76 18.7 12.3 18.16 12.3 17.5C12.3 16.84 11.76 16.3 11.1 16.3Z";

std::wstring_view GetSvgIconPathData(const std::wstring& iconKey) {
    if (iconKey == L"shield_check_solid") return kSvgShieldCheckSolid;
    if (iconKey == L"shield_exclamation_solid") return kSvgShieldExclamationSolid;
    if (iconKey == L"shield_solid") return kSvgShieldSolid;
    if (iconKey == L"shield") return kSvgShield;
    if (iconKey == L"shield_exclamation") return kSvgShieldExclamation;
    if (iconKey == L"globe") return kSvgGlobe;
    if (iconKey == L"world") return kSvgWorld;
    if (iconKey == L"cloud_check") return kSvgCloudCheck;
    if (iconKey == L"database") return kSvgDatabase;
    if (iconKey == L"physics") return kSvgPhysics;
    if (iconKey == L"exclamation") return kSvgExclamation;
    return kSvgShieldCheckSolid;
}

winrt::Windows::UI::Xaml::Shapes::Path CreateSvgIconPath(std::wstring_view pathData, double size) {
    try {
        std::wstring xaml =
            L"<Path xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/presentation\" "
            L"Stretch=\"Uniform\" HorizontalAlignment=\"Center\" VerticalAlignment=\"Center\" "
            L"Data=\"F1 ";
        xaml.append(pathData);
        xaml.append(L"\" />");
        auto obj = winrt::Windows::UI::Xaml::Markup::XamlReader::Load(xaml);
        if (auto p = obj.try_as<winrt::Windows::UI::Xaml::Shapes::Path>()) {
            p.Width(size);
            p.Height(size);
            return p;
        }
    } catch (...) {}
    return nullptr;
}

// ===========================================================================
// EXPLORER UI THREAD DISPATCH, TASKBAR DISCOVERY & WIREGUARD HELPERS
// ===========================================================================
UINT GetRunFromWindowThreadMsg() {
    static const UINT kMsg = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    return kMsg;
}

using WindowThreadProc = void(*)(void*);

bool RunFromWindowThread(HWND hWnd, WindowThreadProc proc, void* param) {
    struct Payload {
        WindowThreadProc proc;
        void* param;
    };

    if (!hWnd || !IsWindow(hWnd)) return false;
    const DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;

    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }

    const UINT msgId = GetRunFromWindowThreadMsg();
    if (!msgId) return false;

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) CALLBACK -> LRESULT {
            if (code == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == GetRunFromWindowThreadMsg()) {
                    auto* p = reinterpret_cast<Payload*>(cwp->lParam);
                    if (p && p->proc) {
                        p->proc(p->param);
                    }
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) return false;

    Payload payload{proc, param};
    SendMessageW(hWnd, msgId, 0, reinterpret_cast<LPARAM>(&payload));
    UnhookWindowsHookEx(hook);
    return true;
}

struct MonitorEntry {
    HMONITOR hMon = nullptr;
    bool isPrimary = false;
    RECT rect{};
};

std::vector<MonitorEntry> GetSortedMonitors() {
    std::vector<MonitorEntry> monitors;
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hMon, HDC, LPRECT lprcMonitor, LPARAM lParam) CALLBACK -> BOOL {
            auto* list = reinterpret_cast<std::vector<MonitorEntry>*>(lParam);
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            bool primary = false;
            RECT rc = lprcMonitor ? *lprcMonitor : RECT{};
            if (GetMonitorInfoW(hMon, &mi)) {
                primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
                rc = mi.rcMonitor;
            }
            list->push_back({hMon, primary, rc});
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&monitors));

    std::sort(monitors.begin(), monitors.end(), [](const MonitorEntry& a, const MonitorEntry& b) {
        if (a.isPrimary != b.isPrimary) return a.isPrimary;
        if (a.rect.left != b.rect.left) return a.rect.left < b.rect.left;
        return a.rect.top < b.rect.top;
    });

    return monitors;
}

HWND FindTaskbarWndForMonitor(HMONITOR targetMonitor) {
    if (!targetMonitor) return nullptr;

    struct Ctx {
        HMONITOR target;
        HWND result;
    } ctx{targetMonitor, nullptr};

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) CALLBACK -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(lParam);
            DWORD pid = 0;
            wchar_t cls[64] = {};
            if (GetWindowThreadProcessId(hWnd, &pid) && pid == GetCurrentProcessId() &&
                GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) &&
                (_wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
                 _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0)) {
                if (MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST) == c->target) {
                    c->result = hWnd;
                    return FALSE;
                }
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));

    return ctx.result;
}

std::vector<HWND> FindTargetTaskbarWnds(const IslandSettings& s) {
    std::vector<HWND> result;
    const auto monitors = GetSortedMonitors();
    if (monitors.empty()) return result;

    if (s.monitorMode == L"all") {
        for (const auto& m : monitors) {
            if (HWND hWnd = FindTaskbarWndForMonitor(m.hMon)) {
                result.push_back(hWnd);
            }
        }
        return result;
    }

    const int idx = s.monitor - 1;
    if (idx >= 0 && static_cast<size_t>(idx) < monitors.size()) {
        if (HWND hWnd = FindTaskbarWndForMonitor(monitors[idx].hMon)) {
            result.push_back(hWnd);
        }
    }
    return result;
}

bool IsReadableMemoryRange(const void* address, size_t size) {
    if (!address || size == 0) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(address, &mbi, sizeof(mbi)) ||
        mbi.State != MEM_COMMIT ||
        (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        return false;
    }
    const auto start = reinterpret_cast<uintptr_t>(address);
    const auto regionStart = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
    const auto regionEnd = regionStart + mbi.RegionSize;
    return start >= regionStart && start <= regionEnd && size <= regionEnd - start;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    wchar_t clsBuf[64] = {};
    if (!GetClassNameW(hTaskbarWnd, clsBuf, ARRAYSIZE(clsBuf))) return nullptr;

    const bool isSecondary = _wcsicmp(clsBuf, L"Shell_SecondaryTrayWnd") == 0;
    HWND hTaskSwWnd = isSecondary
        ? FindWindowExW(hTaskbarWnd, nullptr, L"WorkerW", nullptr)
        : reinterpret_cast<HWND>(GetPropW(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) return nullptr;

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(hTaskSwWnd, 0));
    if (!taskBand) return nullptr;

    void* expectedVftable = isSecondary
        ? CSecondaryTaskBand_ITaskListWndSite_vftable
        : CTaskBand_ITaskListWndSite_vftable;
    auto getTaskbarHost = isSecondary
        ? CSecondaryTaskBand_GetTaskbarHost_Original
        : CTaskBand_GetTaskbarHost_Original;
    if (!expectedVftable || !getTaskbarHost) return nullptr;

    void* site = taskBand;
    for (int i = 0;; ++i) {
        if (!IsReadableMemoryRange(site, sizeof(void*))) return nullptr;
        if (*reinterpret_cast<void**>(site) == expectedVftable) break;
        if (i == 20) return nullptr;
        site = reinterpret_cast<void**>(site) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    getTaskbarHost(site, taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0]) {
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original) {
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
        }
        return nullptr;
    }

    auto releaseHost = [&]() {
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original) {
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
        }
    };

    size_t offset = 0;
    bool offsetOk = false;
#if defined(_M_X64) || defined(__x86_64__)
    const BYTE* bytes = reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
    if (IsReadableMemoryRange(bytes, 8) &&
        bytes[0] == 0x48 && bytes[1] == 0x83 && bytes[2] == 0xEC &&
        bytes[4] == 0x48 && bytes[5] == 0x83 && bytes[6] == 0xC1 && bytes[7] <= 0x7F) {
        offset = bytes[7];
        offsetOk = true;
    }
#elif defined(_M_ARM64) || defined(__aarch64__)
    const DWORD* p = reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
    if (IsReadableMemoryRange(p, sizeof(DWORD) * 4) &&
        p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
        p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        offset = (p[3] >> 12) & 0xFF;
        offsetOk = true;
    }
#endif

    const void* hostElemPtrAddr = reinterpret_cast<const BYTE*>(taskbarHostSharedPtr[0]) + offset;
    if (!offsetOk || !IsReadableMemoryRange(hostElemPtrAddr, sizeof(IUnknown*))) {
        releaseHost();
        return nullptr;
    }

    IUnknown* unk = *reinterpret_cast<IUnknown* const*>(hostElemPtrAddr);
    if (!unk) {
        releaseHost();
        return nullptr;
    }

    FrameworkElement elem{nullptr};
    const HRESULT hr = unk->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(elem));
    XamlRoot xamlRoot = elem ? elem.XamlRoot() : nullptr;
    releaseHost();
    return SUCCEEDED(hr) ? xamlRoot : nullptr;
}

FrameworkElement FindChildByName(FrameworkElement const& root, std::wstring_view name, int depth = 32) {
    if (!root || depth == 0) return nullptr;
    const int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (child.Name() == name) return child;
        if (auto found = FindChildByName(child, name, depth - 1)) return found;
    }
    return nullptr;
}

Grid FindTaskbarRootGrid(FrameworkElement const& root) {
    if (!root) return nullptr;
    const int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (child && winrt::get_class_name(child) == L"Taskbar.TaskbarFrame") {
            auto rootGrid = FindChildByName(child, L"RootGrid");
            return rootGrid ? rootGrid.try_as<Grid>() : nullptr;
        }
    }
    return nullptr;
}

VpnState QueryVpnServiceState(const std::wstring& tunnelName) {
    if (tunnelName.empty()) return VpnState::Disconnected;

    SC_HANDLE hSCM = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
    if (!hSCM) return VpnState::Disconnected;

    const std::wstring wgName = L"WireGuardTunnel$" + tunnelName;
    SC_HANDLE hSvc = OpenServiceW(hSCM, wgName.c_str(), SERVICE_QUERY_STATUS);
    if (!hSvc) {
        const std::wstring amneziaName = L"AmneziaWGTunnel$" + tunnelName;
        hSvc = OpenServiceW(hSCM, amneziaName.c_str(), SERVICE_QUERY_STATUS);
    }

    VpnState result = VpnState::Disconnected;
    if (hSvc) {
        SERVICE_STATUS_PROCESS ssp{};
        DWORD bytesNeeded = 0;
        if (QueryServiceStatusEx(hSvc, SC_STATUS_PROCESS_INFO,
                                 reinterpret_cast<LPBYTE>(&ssp), sizeof(ssp), &bytesNeeded)) {
            if (ssp.dwCurrentState == SERVICE_RUNNING) {
                result = VpnState::Connected;
            } else if (ssp.dwCurrentState == SERVICE_START_PENDING ||
                       ssp.dwCurrentState == SERVICE_STOP_PENDING) {
                result = VpnState::Transitioning;
            }
        }
        CloseServiceHandle(hSvc);
    }

    CloseServiceHandle(hSCM);
    return result;
}

struct BstrGuard {
    BSTR ptr = nullptr;
    BstrGuard() = default;
    explicit BstrGuard(const wchar_t* s) : ptr(s ? SysAllocString(s) : nullptr) {}
    ~BstrGuard() { if (ptr) SysFreeString(ptr); }
    BstrGuard(const BstrGuard&) = delete;
    BstrGuard& operator=(const BstrGuard&) = delete;
};

bool TryRunScheduledTaskCom(const wchar_t* taskName,
                            const std::wstring& expectedExe,
                            const std::wstring& expectedArgSubstr) {
    if (!taskName || expectedExe.empty() || expectedArgSubstr.empty()) return false;

    static constexpr GUID kClsidTaskScheduler = {
        0x0f87369f, 0xa4e5, 0x4cfc, {0xbd, 0x3e, 0x73, 0xe6, 0x15, 0x45, 0x72, 0xdd}};
    static constexpr GUID kIidTaskService = {
        0x2faba4c7, 0x4da9, 0x4013, {0x96, 0x97, 0x20, 0xcc, 0x3f, 0xd4, 0x0f, 0x85}};
    static constexpr GUID kIidExecAction = {
        0x4c3d624d, 0xfd6b, 0x49a3, {0xb9, 0xb7, 0x09, 0xcb, 0x3c, 0xd3, 0xf0, 0x47}};

    winrt::com_ptr<ITaskService> service;
    HRESULT hr = CoCreateInstance(
        kClsidTaskScheduler, nullptr, CLSCTX_INPROC_SERVER,
        kIidTaskService, service.put_void());
    if (FAILED(hr) || !service) return false;

    VARIANT vEmpty;
    VariantInit(&vEmpty);
    if (FAILED(service->Connect(vEmpty, vEmpty, vEmpty, vEmpty))) return false;

    BstrGuard rootPath(L"\\");
    winrt::com_ptr<ITaskFolder> rootFolder;
    if (FAILED(service->GetFolder(rootPath.ptr, rootFolder.put())) || !rootFolder) return false;

    BstrGuard taskPath(taskName);
    winrt::com_ptr<IRegisteredTask> task;
    if (FAILED(rootFolder->GetTask(taskPath.ptr, task.put())) || !task) return false;

    winrt::com_ptr<ITaskDefinition> def;
    if (FAILED(task->get_Definition(def.put())) || !def) return false;

    winrt::com_ptr<IActionCollection> actions;
    if (FAILED(def->get_Actions(actions.put())) || !actions) return false;

    LONG count = 0;
    if (FAILED(actions->get_Count(&count)) || count <= 0) return false;

    const std::wstring exeLower = ToLower(expectedExe);
    const std::wstring argLower = ToLower(expectedArgSubstr);
    bool matched = false;

    for (LONG i = 1; i <= count; ++i) {
        winrt::com_ptr<IAction> action;
        if (FAILED(actions->get_Item(i, action.put())) || !action) continue;
        winrt::com_ptr<IExecAction> execAction;
        if (FAILED(action->QueryInterface(kIidExecAction, execAction.put_void())) || !execAction) continue;

        BstrGuard pathBstr, argsBstr;
        execAction->get_Path(&pathBstr.ptr);
        execAction->get_Arguments(&argsBstr.ptr);
        const std::wstring pathStr = pathBstr.ptr ? ToLower(pathBstr.ptr) : L"";
        const std::wstring argsStr = argsBstr.ptr ? ToLower(argsBstr.ptr) : L"";
        if (pathStr.find(exeLower) != std::wstring::npos &&
            argsStr.find(argLower) != std::wstring::npos) {
            matched = true;
            break;
        }
    }
    if (!matched) return false;

    winrt::com_ptr<IRunningTask> running;
    return SUCCEEDED(task->Run(vEmpty, running.put()));
}

std::wstring GetSystem32ExePath(const wchar_t* exeName) {
    wchar_t sysDir[MAX_PATH]{};
    const UINT len = GetSystemDirectoryW(sysDir, ARRAYSIZE(sysDir));
    if (len == 0 || len >= ARRAYSIZE(sysDir)) return {};
    std::wstring full(sysDir, len);
    if (!full.empty() && full.back() != L'\\') full.push_back(L'\\');
    full += exeName;
    return full;
}

bool HasUnsafeCmdChars(std::wstring_view sv) {
    return sv.find_first_of(L"\"&|<>%^\r\n") != std::wstring_view::npos;
}

void SetupPasswordlessTasks(const IslandSettings& s) {
    if (s.wgExePath.empty() || s.configPath.empty() || s.tunnelName.empty()) return;
    if (HasUnsafeCmdChars(s.wgExePath) || HasUnsafeCmdChars(s.configPath) || HasUnsafeCmdChars(s.tunnelName)) {
        Wh_Log(L"Refusing passwordless task setup: unsupported characters in path");
        return;
    }
    const std::wstring cmdExe = GetSystem32ExePath(L"cmd.exe");
    const std::wstring schtasksExe = GetSystem32ExePath(L"schtasks.exe");
    if (cmdExe.empty() || schtasksExe.empty()) return;

    const std::wstring cmd =
        L"/c \"\"" + schtasksExe + L"\" /create /tn \"" + std::wstring(kTaskStartName) +
        L"\" /tr \"\\\"" + s.wgExePath + L"\\\" /installtunnelservice \\\"" + s.configPath +
        L"\\\"\" /sc ONCE /st 00:00 /rl HIGHEST /f & \"" +
        schtasksExe + L"\" /create /tn \"" + std::wstring(kTaskStopName) +
        L"\" /tr \"\\\"" + s.wgExePath + L"\\\" /uninstalltunnelservice " + s.tunnelName +
        L"\" /sc ONCE /st 00:00 /rl HIGHEST /f\"";

    HWND owner = FindWindowW(L"Shell_TrayWnd", nullptr);
    ShellExecuteW(owner, L"runas", cmdExe.c_str(), cmd.c_str(), nullptr, SW_HIDE);
}

void RemovePasswordlessTasks() {
    const std::wstring cmdExe = GetSystem32ExePath(L"cmd.exe");
    const std::wstring schtasksExe = GetSystem32ExePath(L"schtasks.exe");
    if (cmdExe.empty() || schtasksExe.empty()) return;

    const std::wstring cmd =
        L"/c \"\"" + schtasksExe + L"\" /delete /tn \"" + std::wstring(kTaskStartName) +
        L"\" /f & \"" + schtasksExe + L"\" /delete /tn \"" + std::wstring(kTaskStopName) + L"\" /f\"";

    HWND owner = FindWindowW(L"Shell_TrayWnd", nullptr);
    ShellExecuteW(owner, L"runas", cmdExe.c_str(), cmd.c_str(), nullptr, SW_HIDE);
}

void RequestVpnToggle() {
    if (g_unloading.load()) return;
    g_toggleRequested.store(true);
    if (g_wakeEvent) SetEvent(g_wakeEvent);
}

void RequestMediaCommand(MediaCommand cmd) {
    if (g_unloading.load()) return;
    g_pendingMediaCmd.store(static_cast<int>(cmd));
    if (g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
}

void RequestMediaSeek(int64_t ticks) {
    if (g_unloading.load()) return;
    g_pendingSeekTicks.store(std::max<int64_t>(0, ticks));
    g_pendingMediaCmd.store(static_cast<int>(MediaCommand::Seek));
    if (g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
}

void RequestSessionSwitch(const std::wstring& aumid) {
    if (g_unloading.load()) return;
    {
        std::lock_guard<std::mutex> lock(g_mediaMutex);
        g_pendingTargetSessionAumid = aumid;
    }
    g_pendingMediaCmd.store(static_cast<int>(MediaCommand::SwitchToSession));
    if (g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
}

int64_t ComputeCurrentPositionTicks(const MediaSnapshot& m) {
    if (!m.hasMedia || m.durationTicks <= 0) return 0;
    int64_t pos = m.timelineBasePosTicks;
    if (m.isPlaying && m.timelineAnchorTickMs != 0) {
        const ULONGLONG elapsedMs = GetTickCount64() - m.timelineAnchorTickMs;
        pos += static_cast<int64_t>(elapsedMs) * 10000LL;
    }
    return std::clamp<int64_t>(pos, 0, m.durationTicks);
}

std::wstring FormatTimeFromTicks(int64_t ticks) {
    if (ticks < 0) ticks = 0;
    const int64_t totalSecs = ticks / 10000000LL;
    const int64_t hours = totalSecs / 3600;
    const int64_t mins = (totalSecs % 3600) / 60;
    const int64_t secs = totalSecs % 60;
    wchar_t buf[32]{};
    if (hours > 0) swprintf_s(buf, L"%lld:%02lld:%02lld", hours, mins, secs);
    else swprintf_s(buf, L"%lld:%02lld", mins, secs);
    return buf;
}

bool ContainsTokenWord(std::wstring_view haystackLower, std::wstring_view wordLower) {
    if (wordLower.empty() || haystackLower.size() < wordLower.size()) return false;
    size_t pos = 0;
    while ((pos = haystackLower.find(wordLower, pos)) != std::wstring_view::npos) {
        const bool leftOk = (pos == 0) || !iswalnum(haystackLower[pos - 1]);
        const size_t after = pos + wordLower.size();
        const bool rightOk = (after >= haystackLower.size()) || !iswalnum(haystackLower[after]);
        if (leftOk && rightOk) return true;
        pos += wordLower.size();
    }
    return false;
}

std::wstring ResolveAppDisplayName(const std::wstring& aumid) {
    if (aumid.empty()) return L"Media";
    {
        std::lock_guard<std::mutex> lock(g_mediaMutex);
        auto it = g_appNameCache.find(aumid);
        if (it != g_appNameCache.end()) return it->second;
    }

    std::wstring resolved;
    try {
        const std::wstring shellPath = L"shell:AppsFolder\\" + aumid;
        IShellItem* pItem = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(shellPath.c_str(), nullptr, IID_PPV_ARGS(&pItem))) && pItem) {
            PWSTR pName = nullptr;
            if (SUCCEEDED(pItem->GetDisplayName(SIGDN_NORMALDISPLAY, &pName)) && pName) {
                resolved = Trim(pName);
                CoTaskMemFree(pName);
            }
            pItem->Release();
        }
    } catch (...) {}

    if (resolved.empty()) {
        const std::wstring low = ToLower(aumid);
        if (low.find(L"firefox") != std::wstring::npos ||
            low.find(L"308046b0af4a39cb") != std::wstring::npos ||
            low.find(L"e7cf176e110c211b") != std::wstring::npos ||
            low.find(L"6f193ccc56814779") != std::wstring::npos) resolved = L"Firefox";
        else if (low.find(L"chrome") != std::wstring::npos) resolved = L"Chrome";
        else if (low.find(L"msedge") != std::wstring::npos) resolved = L"Edge";
        else if (low.find(L"opera") != std::wstring::npos) resolved = L"Opera";
        else if (low.find(L"yandex") != std::wstring::npos) resolved = IsRussianUi() ? L"Яндекс" : L"Yandex";
        else if (low.find(L"brave") != std::wstring::npos) resolved = L"Brave";
        else if (low.find(L"vivaldi") != std::wstring::npos) resolved = L"Vivaldi";
        else if (ContainsTokenWord(low, L"zen")) resolved = L"Zen";
        else if (low.find(L"spotify") != std::wstring::npos) resolved = L"Spotify";
        else if (low.find(L"telegram") != std::wstring::npos) resolved = L"Telegram";
        else if (low.find(L"vlc") != std::wstring::npos) resolved = L"VLC";
        else if (low.find(L"foobar") != std::wstring::npos) resolved = L"foobar2000";
        else {
            std::wstring s = aumid;
            const size_t bang = s.find(L'!');
            if (bang != std::wstring::npos) s.resize(bang);
            const size_t semi = s.find(L';');
            if (semi != std::wstring::npos) s.resize(semi);
            const size_t dot = s.rfind(L'.');
            if (dot != std::wstring::npos && s.size() - dot <= 5) s.resize(dot);
            const size_t slash = s.find_last_of(L"\\/");
            if (slash != std::wstring::npos) s = s.substr(slash + 1);
            resolved = s.empty() ? L"Media" : s;
        }
    } else {
        const std::wstring lowRes = ToLower(resolved);
        if (lowRes == L"google chrome") resolved = L"Chrome";
        else if (lowRes == L"microsoft edge") resolved = L"Edge";
    }

    {
        std::lock_guard<std::mutex> lock(g_mediaMutex);
        if (g_appNameCache.size() < 128) g_appNameCache[aumid] = resolved;
    }
    return resolved;
}

bool IsBrowserSession(std::wstring_view aumid, std::wstring_view resolvedName) {
    const std::wstring a = ToLower(std::wstring(aumid));
    const std::wstring r = ToLower(std::wstring(resolvedName));
    static constexpr std::wstring_view kExactBrowsers[] = {
        L"firefox", L"chrome", L"msedge", L"operagx", L"brave",
        L"yandex", L"vivaldi", L"waterfox", L"floorp", L"librewolf",
        L"браузер", L"308046b0af4a39cb", L"e7cf176e110c211b", L"6f193ccc56814779"
    };
    for (const auto needle : kExactBrowsers) {
        if (a.find(needle) != std::wstring::npos || r.find(needle) != std::wstring::npos) return true;
    }
    static constexpr std::wstring_view kWordBrowsers[] = {L"edge", L"opera", L"zen", L"arc", L"browser"};
    for (const auto word : kWordBrowsers) {
        if (ContainsTokenWord(a, word) || ContainsTokenWord(r, word)) return true;
    }
    return false;
}

void ApplyMiniPlayerArtToBrush(ImageBrush const& brush,
                               std::vector<BYTE> const& bytes,
                               bool adaptive,
                               double maxW,
                               double maxH,
                               FrameworkElement const& artBox) {
    if (!brush || bytes.empty()) return;
    try {
        IStream* pRawStream = SHCreateMemStream(bytes.data(), static_cast<UINT>(bytes.size()));
        if (!pRawStream) return;
        winrt::com_ptr<IStream> comStream;
        comStream.attach(pRawStream);

        winrt::Windows::Storage::Streams::IRandomAccessStream rasStream{nullptr};
        const HRESULT hr = ::CreateRandomAccessStreamOverStream(
            comStream.get(), BSOS_DEFAULT,
            winrt::guid_of<winrt::Windows::Storage::Streams::IRandomAccessStream>(),
            winrt::put_abi(rasStream));
        if (FAILED(hr) || !rasStream) return;

        winrt::Windows::UI::Xaml::Media::Imaging::BitmapImage bmp;
        bmp.DecodePixelHeight(380);

        if (artBox) {
            if (!adaptive) {
                const double side = std::min(maxW, maxH);
                artBox.Width(side);
                artBox.Height(side);
            } else {
                const double initSide = std::min(maxW, maxH);
                artBox.Width(initSide);
                artBox.Height(initSide);
                winrt::weak_ref<FrameworkElement> weakBox = winrt::make_weak(artBox);
                bmp.ImageOpened([weakBox, maxW, maxH](auto const& sender, auto const&) {
                    if (g_unloading.load()) return;
                    auto box = weakBox.get();
                    if (!box) return;
                    try {
                        if (auto b = sender.template try_as<winrt::Windows::UI::Xaml::Media::Imaging::BitmapImage>()) {
                            const int pw = b.PixelWidth();
                            const int ph = b.PixelHeight();
                            if (pw > 0 && ph > 0) {
                                const double ratio = static_cast<double>(pw) / static_cast<double>(ph);
                                double w = maxW;
                                double h = maxH;
                                if (ratio >= (maxW / maxH)) {
                                    w = maxW;
                                    h = std::clamp(std::round(maxW / ratio), 120.0, maxH);
                                } else {
                                    h = maxH;
                                    w = std::clamp(std::round(maxH * ratio), 120.0, maxW);
                                }
                                box.Width(w);
                                box.Height(h);
                            }
                        }
                    } catch (...) {}
                });
            }
        }
        brush.ImageSource(bmp);
        bmp.SetSourceAsync(rasStream);
    } catch (...) {}
}

void ApplyAlbumArtToBrush(ImageBrush const& brush,
                          std::vector<BYTE> const& bytes,
                          int decodeHeight,
                          bool adaptiveWidth,
                          double targetHeight,
                          double maxWidth,
                          FrameworkElement const& artBox,
                          FrameworkElement const& artBackdrop,
                          FrameworkElement const& artRect) {
    if (!brush || bytes.empty()) return;
    try {
        IStream* pRawStream = SHCreateMemStream(bytes.data(), static_cast<UINT>(bytes.size()));
        if (!pRawStream) return;
        winrt::com_ptr<IStream> comStream;
        comStream.attach(pRawStream);

        winrt::Windows::Storage::Streams::IRandomAccessStream rasStream{nullptr};
        const HRESULT hr = ::CreateRandomAccessStreamOverStream(
            comStream.get(), BSOS_DEFAULT,
            winrt::guid_of<winrt::Windows::Storage::Streams::IRandomAccessStream>(),
            winrt::put_abi(rasStream));
        if (FAILED(hr) || !rasStream) return;

        winrt::Windows::UI::Xaml::Media::Imaging::BitmapImage bmp;
        bmp.DecodePixelHeight(decodeHeight);
        if (adaptiveWidth && artBox) {
            artBox.Width(targetHeight);
            if (artBackdrop) artBackdrop.Width(targetHeight);
            if (artRect) artRect.Width(targetHeight);
            winrt::weak_ref<FrameworkElement> weakBox = winrt::make_weak(artBox);
            winrt::weak_ref<FrameworkElement> weakBackdrop = winrt::make_weak(artBackdrop);
            winrt::weak_ref<FrameworkElement> weakRect = winrt::make_weak(artRect);
            bmp.ImageOpened([weakBox, weakBackdrop, weakRect, targetHeight, maxWidth](auto const& sender, auto const&) {
                if (g_unloading.load()) return;
                auto box = weakBox.get();
                auto backdrop = weakBackdrop.get();
                auto rect = weakRect.get();
                try {
                    if (auto b = sender.template try_as<winrt::Windows::UI::Xaml::Media::Imaging::BitmapImage>()) {
                        const int pw = b.PixelWidth();
                        const int ph = b.PixelHeight();
                        if (pw > 0 && ph > 0) {
                            const double w = std::clamp(
                                std::round(targetHeight * static_cast<double>(pw) / static_cast<double>(ph)),
                                targetHeight, maxWidth);
                            if (box) box.Width(w);
                            if (backdrop) backdrop.Width(w);
                            if (rect) rect.Width(w);
                        }
                    }
                } catch (...) {}
            });
        }
        brush.ImageSource(bmp);
        bmp.SetSourceAsync(rasStream);
    } catch (...) {}
}

// ===========================================================================
// LAYERED GLASS SURFACE BOX (Supports Liquid Glass, Pure Blur, Acrylic, Solid, Transparent)
// ===========================================================================
struct SurfaceBoxUI {
    Border outerFrame{nullptr};
    Grid   layers{nullptr};
    Border backdropLayer{nullptr};
    Border tintLayer{nullptr};
    Border sheenLayer{nullptr};
    Border contentSlot{nullptr};
    PersistentBackdropHandle backdropHandle;

    void Detach() {
        backdropHandle.Detach();
        contentSlot = nullptr;
        sheenLayer = nullptr;
        tintLayer = nullptr;
        backdropLayer = nullptr;
        layers = nullptr;
        outerFrame = nullptr;
    }
};

SurfaceBoxUI CreateSurfaceBox() {
    SurfaceBoxUI box;
    box.outerFrame = Border();
    box.outerFrame.VerticalAlignment(VerticalAlignment::Stretch);
    box.outerFrame.HorizontalAlignment(HorizontalAlignment::Stretch);

    box.layers = Grid();
    box.layers.VerticalAlignment(VerticalAlignment::Stretch);
    box.layers.HorizontalAlignment(HorizontalAlignment::Stretch);

    box.backdropLayer = Border();
    box.backdropLayer.IsHitTestVisible(false);
    box.backdropLayer.HorizontalAlignment(HorizontalAlignment::Stretch);
    box.backdropLayer.VerticalAlignment(VerticalAlignment::Stretch);
    box.layers.Children().Append(box.backdropLayer);

    box.tintLayer = Border();
    box.tintLayer.IsHitTestVisible(false);
    box.tintLayer.HorizontalAlignment(HorizontalAlignment::Stretch);
    box.tintLayer.VerticalAlignment(VerticalAlignment::Stretch);
    try {
        BrushTransition bt;
        bt.Duration(winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(180)));
        box.tintLayer.BackgroundTransition(bt);
    } catch (...) {}
    box.layers.Children().Append(box.tintLayer);

    box.sheenLayer = Border();
    box.sheenLayer.IsHitTestVisible(false);
    box.sheenLayer.HorizontalAlignment(HorizontalAlignment::Stretch);
    box.sheenLayer.VerticalAlignment(VerticalAlignment::Stretch);
    box.layers.Children().Append(box.sheenLayer);

    box.contentSlot = Border();
    box.contentSlot.HorizontalAlignment(HorizontalAlignment::Stretch);
    box.contentSlot.VerticalAlignment(VerticalAlignment::Stretch);
    box.layers.Children().Append(box.contentSlot);

    box.outerFrame.Child(box.layers);
    return box;
}

void ClearSurfaceBox(SurfaceBoxUI& box) {
    if (!box.outerFrame) return;
    box.backdropHandle.Detach();
    box.outerFrame.Background(MakeBrush({0x00, 0x00, 0x00, 0x00}));
    box.outerFrame.BorderThickness({0, 0, 0, 0});
    box.outerFrame.BorderBrush(nullptr);
    if (box.tintLayer) box.tintLayer.Background(MakeBrush({0x00, 0x00, 0x00, 0x00}));
    if (box.sheenLayer) {
        box.sheenLayer.Background(MakeBrush({0x00, 0x00, 0x00, 0x00}));
        box.sheenLayer.BorderThickness({0, 0, 0, 0});
    }
    if (box.contentSlot) box.contentSlot.Padding({0, 0, 0, 0});
    try {
        box.outerFrame.Shadow(nullptr);
        box.outerFrame.Translation({0.f, 0.f, 0.f});
    } catch (...) {}
}

void ApplySurfaceBoxStyle(SurfaceBoxUI& box,
                          std::wstring_view style,
                          double cornerRadius,
                          int opacityPct,
                          bool showBorder,
                          bool enableShadow,
                          float shadowElevationZ,
                          bool isLight,
                          bool hasCustomColor,
                          winrt::Windows::UI::Color customColor,
                          std::optional<winrt::Windows::UI::Color> dynamicCoverTint) {
    if (!box.outerFrame) return;

    box.outerFrame.CornerRadius({cornerRadius, cornerRadius, cornerRadius, cornerRadius});
    if (box.tintLayer) box.tintLayer.CornerRadius({cornerRadius, cornerRadius, cornerRadius, cornerRadius});
    if (box.sheenLayer) box.sheenLayer.CornerRadius({cornerRadius, cornerRadius, cornerRadius, cornerRadius});

    if (style == L"transparent") {
        ClearSurfaceBox(box);
        return;
    }

    const bool wantsBlur = StyleUsesBackdropBlur(style);
    if (wantsBlur) {
        if (!box.backdropHandle.hostElement && box.backdropLayer) {
            box.backdropHandle = AttachPersistentBackdropVisual(box.backdropLayer, cornerRadius, true);
        }
    } else {
        box.backdropHandle.Detach();
    }

    const double density = std::clamp(static_cast<double>(opacityPct) / 100.0, 0.04, 1.0);
    auto scaleAlpha = [density](int baseA, int minA = 8, int maxA = 255) -> BYTE {
        return static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(baseA * density)), minA, maxA));
    };

    const winrt::Windows::UI::Color baseTint = hasCustomColor
        ? customColor
        : (isLight ? winrt::Windows::UI::Color{0xFF, 0xF6, 0xF7, 0xFA}
                   : winrt::Windows::UI::Color{0xFF, 0x1A, 0x1C, 0x22});

    Brush borderBrush = nullptr;
    double borderThick = showBorder ? 1.0 : 0.0;

    if (box.sheenLayer) {
        box.sheenLayer.Background(MakeBrush({0x00, 0x00, 0x00, 0x00}));
        box.sheenLayer.BorderThickness({0, 0, 0, 0});
    }

    if (style == L"liquid_glass") {
        winrt::Windows::UI::Color glassTint = hasCustomColor
            ? customColor
            : (isLight ? winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF}
                       : winrt::Windows::UI::Color{0xFF, 0x18, 0x1B, 0x22});
        if (dynamicCoverTint && !hasCustomColor) {
            glassTint = MixColor(glassTint, *dynamicCoverTint, isLight ? 0.22 : 0.28);
        }
        const BYTE tintA = scaleAlpha(isLight ? 115 : 110, 12, 210);
        if (box.tintLayer) {
            box.tintLayer.Background(MakeBrush({tintA, glassTint.R, glassTint.G, glassTint.B}));
        }
        if (box.sheenLayer) {
            box.sheenLayer.Background(MakeLiquidGlassSheenBrush(isLight, dynamicCoverTint));
            // Subtle inner top refractive highlight line
            box.sheenLayer.BorderThickness({0.0, 1.0, 0.0, 0.0});
            box.sheenLayer.BorderBrush(MakeBrush(isLight
                ? winrt::Windows::UI::Color{0x66, 0xFF, 0xFF, 0xFF}
                : winrt::Windows::UI::Color{0x38, 0xFF, 0xFF, 0xFF}));
        }
        if (showBorder) {
            borderThick = 1.15;
            borderBrush = MakeLiquidGlassRimBrush(isLight, dynamicCoverTint);
        }
    } else if (style == L"pure_blur") {
        const BYTE minimalA = scaleAlpha(isLight ? 38 : 34, 4, 110);
        if (box.tintLayer) {
            box.tintLayer.Background(MakeBrush({minimalA, baseTint.R, baseTint.G, baseTint.B}));
        }
        if (showBorder) {
            borderBrush = MakeVerticalGradientBrush(
                isLight ? winrt::Windows::UI::Color{0x2C, 0xFF, 0xFF, 0xFF} : winrt::Windows::UI::Color{0x34, 0xFF, 0xFF, 0xFF},
                isLight ? winrt::Windows::UI::Color{0x14, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x10, 0xFF, 0xFF, 0xFF});
        }
    } else if (style == L"frosted") {
        const winrt::Windows::UI::Color frostCol = hasCustomColor
            ? customColor
            : (isLight ? winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF}
                       : winrt::Windows::UI::Color{0xFF, 0x34, 0x38, 0x42});
        const BYTE a = scaleAlpha(165, 36, 235);
        if (box.tintLayer) box.tintLayer.Background(MakeBrush({a, frostCol.R, frostCol.G, frostCol.B}));
        if (showBorder) {
            borderBrush = MakeVerticalGradientBrush(
                {0x48, 0xFF, 0xFF, 0xFF},
                isLight ? winrt::Windows::UI::Color{0x18, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x18, 0xFF, 0xFF, 0xFF});
        }
    } else if (style == L"acrylic" || style == L"translucent") {
        const int baseAlpha = (style == L"translucent") ? 140 : 188;
        const BYTE a = scaleAlpha(baseAlpha, 24, 242);
        if (box.tintLayer) box.tintLayer.Background(MakeBrush({a, baseTint.R, baseTint.G, baseTint.B}));
        if (showBorder) {
            borderBrush = MakeVerticalGradientBrush(
                isLight ? winrt::Windows::UI::Color{0x22, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x34, 0xFF, 0xFF, 0xFF},
                isLight ? winrt::Windows::UI::Color{0x12, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x12, 0xFF, 0xFF, 0xFF});
        }
    } else if (style == L"smoke") {
        const winrt::Windows::UI::Color smokeCol = hasCustomColor
            ? customColor
            : (isLight ? winrt::Windows::UI::Color{0xFF, 0xE6, 0xE8, 0xEE}
                       : winrt::Windows::UI::Color{0xFF, 0x0B, 0x0C, 0x10});
        const BYTE a = scaleAlpha(218, 90, 248);
        if (box.tintLayer) box.tintLayer.Background(MakeBrush({a, smokeCol.R, smokeCol.G, smokeCol.B}));
        if (showBorder) {
            borderBrush = MakeVerticalGradientBrush(
                isLight ? winrt::Windows::UI::Color{0x24, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x32, 0xFF, 0xFF, 0xFF},
                isLight ? winrt::Windows::UI::Color{0x14, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x12, 0xFF, 0xFF, 0xFF});
        }
    } else if (style == L"accent" || style == L"accent_glass") {
        const winrt::Windows::UI::Color ac = dynamicCoverTint.value_or(
            hasCustomColor ? customColor : winrt::Windows::UI::Color{0xFF, 0x4C, 0xC2, 0xFF});
        const winrt::Windows::UI::Color mixed = MixColor(baseTint, ac, isLight ? 0.24 : 0.34);
        const BYTE a = scaleAlpha(172, 35, 238);
        if (box.tintLayer) box.tintLayer.Background(MakeBrush({a, mixed.R, mixed.G, mixed.B}));
        if (showBorder) {
            borderBrush = MakeVerticalGradientBrush({0x78, ac.R, ac.G, ac.B}, {0x26, ac.R, ac.G, ac.B});
        }
    } else if (style == L"contrast") {
        const winrt::Windows::UI::Color cCol = hasCustomColor
            ? customColor
            : (isLight ? winrt::Windows::UI::Color{0xFF, 0xFB, 0xFC, 0xFE}
                       : winrt::Windows::UI::Color{0xFF, 0x0C, 0x0D, 0x11});
        const BYTE a = scaleAlpha(248, 180, 255);
        if (box.tintLayer) box.tintLayer.Background(MakeBrush({a, cCol.R, cCol.G, cCol.B}));
        if (showBorder) {
            borderBrush = MakeVerticalGradientBrush(
                isLight ? winrt::Windows::UI::Color{0x28, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x3C, 0xFF, 0xFF, 0xFF},
                isLight ? winrt::Windows::UI::Color{0x16, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x16, 0xFF, 0xFF, 0xFF});
        }
    } else if (style == L"solid") {
        const BYTE a = scaleAlpha(255, 60, 255);
        if (box.tintLayer) box.tintLayer.Background(MakeBrush({a, baseTint.R, baseTint.G, baseTint.B}));
        if (showBorder) {
            borderBrush = MakeVerticalGradientBrush(
                isLight ? winrt::Windows::UI::Color{0x22, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x2C, 0xFF, 0xFF, 0xFF},
                isLight ? winrt::Windows::UI::Color{0x14, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x14, 0xFF, 0xFF, 0xFF});
        }
    } else {
        // "fluent_card"
        winrt::Windows::UI::Color topBg = isLight
            ? winrt::Windows::UI::Color{scaleAlpha(236, 55, 250), 0xFF, 0xFF, 0xFF}
            : winrt::Windows::UI::Color{scaleAlpha(218, 50, 244), 0x2F, 0x31, 0x38};
        winrt::Windows::UI::Color botBg = isLight
            ? winrt::Windows::UI::Color{scaleAlpha(224, 45, 242), 0xF2, 0xF3, 0xF7}
            : winrt::Windows::UI::Color{scaleAlpha(232, 60, 248), 0x21, 0x22, 0x27};
        if (hasCustomColor) {
            topBg = {scaleAlpha(232, 50, 250), customColor.R, customColor.G, customColor.B};
            botBg = {scaleAlpha(244, 60, 255), customColor.R, customColor.G, customColor.B};
        }
        if (box.tintLayer) box.tintLayer.Background(MakeVerticalGradientBrush(topBg, botBg));
        if (showBorder) {
            borderBrush = MakeVerticalGradientBrush(
                isLight ? winrt::Windows::UI::Color{0x1E, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x36, 0xFF, 0xFF, 0xFF},
                isLight ? winrt::Windows::UI::Color{0x14, 0x00, 0x00, 0x00} : winrt::Windows::UI::Color{0x12, 0xFF, 0xFF, 0xFF});
        }
    }

    if (showBorder && borderBrush) {
        box.outerFrame.BorderThickness({borderThick, borderThick, borderThick, borderThick});
        box.outerFrame.BorderBrush(borderBrush);
    } else {
        box.outerFrame.BorderThickness({0, 0, 0, 0});
        box.outerFrame.BorderBrush(nullptr);
    }

    if (enableShadow) {
        try {
            ThemeShadow shadow;
            box.outerFrame.Shadow(shadow);
            box.outerFrame.Translation({0.f, 0.f, shadowElevationZ});
        } catch (...) {}
    } else {
        try {
            box.outerFrame.Shadow(nullptr);
            box.outerFrame.Translation({0.f, 0.f, 0.f});
        } catch (...) {}
    }
}

// ===========================================================================
// UI STRUCTURES FOR TASKBAR ISLAND & POPUP MINI-PLAYER
// ===========================================================================
struct VpnModuleUI {
    SurfaceBoxUI capsuleBox;
    Grid         slot{nullptr};
    Border       buttonPill{nullptr};
    bool         isHovered = false;
    winrt::Windows::UI::Xaml::Shapes::Path iconPathConnected{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path iconPathDisconnected{nullptr};
    TextBlock    textBlock{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Ellipse statusDot{nullptr};
};

struct MarqueeLine {
    bool               enabled = false;
    double             viewWidth = 130.0;
    double             offset = 0.0;
    bool               forward = true;
    int                pauseTicks = 30;
    TextBlock          textBlock{nullptr};
    TranslateTransform transform{nullptr};
};

struct MediaModuleUI {
    SurfaceBoxUI       capsuleBox;
    Border             hoverPlate{nullptr};
    Grid               slot{nullptr};
    bool               isHovered = false;
    bool               isPressed = false;
    bool               hoverLatched = false;
    ULONGLONG          hoverEnteredTick = 0;
    bool               wasVisible = false;
    int                lastPlayingState = -1;
    Grid               artBox{nullptr};
    Border             artBackdrop{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Rectangle artRect{nullptr};
    ImageBrush         artBrush{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path fallbackNote{nullptr};
    MarqueeLine        titleLine;
    MarqueeLine        artistLine;
    Grid               controlsDrawer{nullptr};
    TranslateTransform controlsSlideTransform{nullptr};
    double             controlsFullWidth = 0.0;
    double             drawerProgress = 1.0;
    double             drawerVelocity = 0.0;
    VisualizerWidgetUI taskbarVis;
    DispatcherTimer    animTimer{nullptr};
    winrt::event_token animTickToken{};
    Border             shuffleBtn{nullptr};
    Border             prevBtn{nullptr};
    Border             playPauseBtn{nullptr};
    Border             nextBtn{nullptr};
    Border             repeatBtn{nullptr};
    Border             likeBtn{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path shufflePath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path prevPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path playPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path pausePath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path nextPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path repeatAllPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path repeatOnePath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path addPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path checkPath{nullptr};
    uint64_t           lastThumbHash = 0;
};

struct MiniPlayerUI {
    Controls::Flyout   flyout{nullptr};
    SurfaceBoxUI       cardSurface;
    Border             innerSubCard{nullptr};
    StackPanel         sessionBar{nullptr};
    Grid               artBox{nullptr};
    Border             artAmbientGlow{nullptr};
    Border             artBackdrop{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Rectangle artRect{nullptr};
    ImageBrush         artBrush{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path fallbackNote{nullptr};
    VisualizerWidgetUI popupVis;
    TextBlock          titleBlock{nullptr};
    TextBlock          artistBlock{nullptr};
    Border             likeBtn{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path likeAddPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path likeCheckPath{nullptr};
    Border             gearBtn{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path gearPath{nullptr};
    Grid               seekHitArea{nullptr};
    Border             seekTrackBg{nullptr};
    Border             seekGlowBar{nullptr};
    winrt::Windows::UI::Composition::SpriteVisual seekGlowVisual{nullptr};
    winrt::Windows::UI::Composition::DropShadow   seekDropShadow{nullptr};
    Border             seekTrackFill{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Ellipse seekKnob{nullptr};
    TranslateTransform seekKnobTransform{nullptr};
    TextBlock          posText{nullptr};
    TextBlock          durText{nullptr};
    Border             shuffleBtn{nullptr};
    Border             prevBtn{nullptr};
    Border             playPauseBtn{nullptr};
    Border             nextBtn{nullptr};
    Border             repeatBtn{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path shufflePath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path prevPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path playPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path pausePath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path nextPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path repeatAllPath{nullptr};
    winrt::Windows::UI::Xaml::Shapes::Path repeatOnePath{nullptr};
    DispatcherTimer    liveTimer{nullptr};
    winrt::event_token liveTickToken{};
    winrt::event_token closedToken{};
    uint64_t           lastThumbHash = 0;
    uint32_t           lastCoverRgb = 0;
    size_t             lastSessionSig = 0;
    bool               isSeeking = false;
    bool               seekHovered = false;
    double             seekRatio = 0.0;

    void Reset() {
        if (liveTimer) {
            try { liveTimer.Stop(); } catch (...) {}
            if (liveTickToken.value) {
                try { liveTimer.Tick(liveTickToken); } catch (...) {}
                liveTickToken = {};
            }
            liveTimer = nullptr;
        }
        if (flyout && closedToken.value) {
            try { flyout.Closed(closedToken); } catch (...) {}
        }
        closedToken = {};
        popupVis.Reset();
        cardSurface.Detach();
        innerSubCard = nullptr;
        repeatOnePath = nullptr;
        repeatAllPath = nullptr;
        nextPath = nullptr;
        pausePath = nullptr;
        playPath = nullptr;
        prevPath = nullptr;
        shufflePath = nullptr;
        repeatBtn = nullptr;
        nextBtn = nullptr;
        playPauseBtn = nullptr;
        prevBtn = nullptr;
        shuffleBtn = nullptr;
        durText = nullptr;
        posText = nullptr;
        seekKnobTransform = nullptr;
        seekKnob = nullptr;
        seekTrackFill = nullptr;
        if (seekGlowBar) {
            try { winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(seekGlowBar, nullptr); } catch (...) {}
        }
        seekDropShadow = nullptr;
        seekGlowVisual = nullptr;
        seekGlowBar = nullptr;
        seekTrackBg = nullptr;
        seekHitArea = nullptr;
        gearPath = nullptr;
        gearBtn = nullptr;
        likeCheckPath = nullptr;
        likeAddPath = nullptr;
        likeBtn = nullptr;
        artistBlock = nullptr;
        titleBlock = nullptr;
        fallbackNote = nullptr;
        artBrush = nullptr;
        artRect = nullptr;
        artBackdrop = nullptr;
        artAmbientGlow = nullptr;
        artBox = nullptr;
        sessionBar = nullptr;
        flyout = nullptr;
        lastThumbHash = 0;
        lastCoverRgb = 0;
        lastSessionSig = 0;
        isSeeking = false;
        seekHovered = false;
        seekRatio = 0.0;
    }
};

struct IslandHost {
    HWND               hWnd = nullptr;
    Grid               injectionParent{nullptr};
    Grid               islandRoot{nullptr};
    SurfaceBoxUI       islandSurface;
    StackPanel         modulesRow{nullptr};
    Border             moduleDivider{nullptr};
    int                injectedColumn = -1;
    int                lastIsLightTheme = -1;
    uint32_t           lastCoverColorSig = 0;
    int                lastBothModulesVisible = -1;
    MediaModuleUI      media;
    VpnModuleUI        vpn;
};

[[clang::no_destroy]] std::optional<std::vector<IslandHost>> g_hosts{std::in_place};
[[clang::no_destroy]] std::optional<MiniPlayerUI> g_miniPlayer{std::in_place};

std::vector<HWND> GetMountedHwndsSnapshot() {
    std::lock_guard<std::mutex> lock(g_mountedMutex);
    return g_mountedHwnds;
}

void AddMountedHwnd(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_mountedMutex);
    if (std::find(g_mountedHwnds.begin(), g_mountedHwnds.end(), hWnd) == g_mountedHwnds.end()) {
        g_mountedHwnds.push_back(hWnd);
    }
}

void RemoveMountedHwnd(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_mountedMutex);
    g_mountedHwnds.erase(std::remove(g_mountedHwnds.begin(), g_mountedHwnds.end(), hWnd),
                         g_mountedHwnds.end());
}

IslandHost* FindHostByHwnd(HWND hWnd) {
    if (!g_hosts) return nullptr;
    for (auto& host : *g_hosts) {
        if (host.hWnd == hWnd) return &host;
    }
    return nullptr;
}

winrt::Windows::UI::Text::FontWeight GetConfiguredFontWeight(const std::wstring& w) {
    if (w == L"regular") return winrt::Windows::UI::Text::FontWeights::Normal();
    if (w == L"medium") return winrt::Windows::UI::Text::FontWeights::Medium();
    return winrt::Windows::UI::Text::FontWeights::SemiBold();
}

std::wstring BuildTooltipText(const IslandSettings& s, VpnState st) {
    const bool ru = IsRussianUi();
    std::wstring statusStr = ru ? L"Выключен" : L"Disconnected";
    if (st == VpnState::Connected) statusStr = ru ? L"Подключён" : L"Connected";
    else if (st == VpnState::Transitioning) statusStr = ru ? L"Переключение..." : L"Transitioning...";

    const std::wstring tunnelDisplay = s.tunnelName.empty()
        ? (ru ? L"не настроен" : L"not configured")
        : s.tunnelName;
    std::wstring tip = L"Usagi Taskbar Island — WireGuard (" + tunnelDisplay + L")\n" +
        (ru ? L"Статус: " : L"Status: ") + statusStr;
    tip += ru ? L"\nЛКМ: вкл/выкл • ПКМ: меню и настройки" : L"\nLeft-click: toggle • Right-click: menu & settings";
    return tip;
}

Border MakeInteractiveIconButton(double size,
                                 double cornerRadius,
                                 bool filledIdle,
                                 winrt::Windows::UI::Xaml::Shapes::Path const& primaryPath,
                                 winrt::Windows::UI::Xaml::Shapes::Path const& secondaryPath,
                                 std::function<void()> onClick) {
    const bool lightAtCreate = IsSystemLightTheme();
    const winrt::Windows::UI::Color idleBg = filledIdle
        ? (lightAtCreate ? winrt::Windows::UI::Color{0x1A, 0x00, 0x00, 0x00}
                         : winrt::Windows::UI::Color{0x22, 0xFF, 0xFF, 0xFF})
        : winrt::Windows::UI::Color{0x00, 0xFF, 0xFF, 0xFF};

    Border btn;
    btn.Width(size);
    btn.Height(size);
    btn.UseLayoutRounding(true);
    btn.CornerRadius({cornerRadius, cornerRadius, cornerRadius, cornerRadius});
    btn.Background(MakeBrush(idleBg));
    btn.BorderThickness({1, 1, 1, 1});
    btn.BorderBrush(MakeBrush(filledIdle
        ? (lightAtCreate ? winrt::Windows::UI::Color{0x14, 0x00, 0x00, 0x00}
                         : winrt::Windows::UI::Color{0x24, 0xFF, 0xFF, 0xFF})
        : winrt::Windows::UI::Color{0x00, 0xFF, 0xFF, 0xFF}));
    btn.VerticalAlignment(VerticalAlignment::Center);
    try {
        BrushTransition bt;
        bt.Duration(winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(110)));
        btn.BackgroundTransition(bt);
    } catch (...) {}

    Grid iconHost;
    iconHost.VerticalAlignment(VerticalAlignment::Center);
    iconHost.HorizontalAlignment(HorizontalAlignment::Center);
    if (primaryPath) iconHost.Children().Append(primaryPath);
    if (secondaryPath) iconHost.Children().Append(secondaryPath);
    btn.Child(iconHost);

    btn.PointerEntered([filledIdle](auto const& sender, auto const&) {
        if (g_unloading.load()) return;
        auto btn = sender.template try_as<Border>();
        if (!btn) return;
        const bool light = IsSystemLightTheme();
        btn.Background(MakeBrush(light
            ? winrt::Windows::UI::Color{static_cast<BYTE>(filledIdle ? 0x2C : 0x50), 0xFF, 0xFF, 0xFF}
            : winrt::Windows::UI::Color{static_cast<BYTE>(filledIdle ? 0x36 : 0x1E), 0xFF, 0xFF, 0xFF}));
        btn.BorderBrush(MakeBrush(light
            ? winrt::Windows::UI::Color{0x18, 0x00, 0x00, 0x00}
            : winrt::Windows::UI::Color{0x30, 0xFF, 0xFF, 0xFF}));
        AnimateElementScaleSpring(btn, 1.07f, GetSettingsSnapshot().animationProfile);
    });

    btn.PointerExited([filledIdle](auto const& sender, auto const&) {
        if (g_unloading.load()) return;
        auto btn = sender.template try_as<Border>();
        if (!btn) return;
        const bool light = IsSystemLightTheme();
        btn.Background(MakeBrush(filledIdle
            ? (light ? winrt::Windows::UI::Color{0x1A, 0x00, 0x00, 0x00}
                     : winrt::Windows::UI::Color{0x22, 0xFF, 0xFF, 0xFF})
            : winrt::Windows::UI::Color{0x00, 0xFF, 0xFF, 0xFF}));
        btn.BorderBrush(MakeBrush(filledIdle
            ? (light ? winrt::Windows::UI::Color{0x14, 0x00, 0x00, 0x00}
                     : winrt::Windows::UI::Color{0x24, 0xFF, 0xFF, 0xFF})
            : winrt::Windows::UI::Color{0x00, 0xFF, 0xFF, 0xFF}));
        AnimateElementScaleSpring(btn, 1.0f, GetSettingsSnapshot().animationProfile);
    });

    btn.PointerPressed([](auto const& sender, Input::PointerRoutedEventArgs const& e) {
        if (g_unloading.load()) return;
        const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
        if (kind != winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonPressed &&
            kind != winrt::Windows::UI::Input::PointerUpdateKind::Other) return;
        if (auto btn = sender.template try_as<Border>()) {
            btn.CapturePointer(e.Pointer());
            AnimateElementScaleSpring(btn, 0.87f, GetSettingsSnapshot().animationProfile);
        }
        e.Handled(true);
    });

    btn.PointerReleased([onClick](auto const& sender, Input::PointerRoutedEventArgs const& e) {
        if (g_unloading.load()) return;
        const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
        const bool isLeft = (kind == winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonReleased ||
                             kind == winrt::Windows::UI::Input::PointerUpdateKind::Other);
        bool inside = false;
        auto btn = sender.template try_as<Border>();
        if (btn) {
            btn.ReleasePointerCapture(e.Pointer());
            const auto pos = e.GetCurrentPoint(btn).Position();
            const auto sz = btn.RenderSize();
            inside = (pos.X >= 0 && pos.X <= sz.Width && pos.Y >= 0 && pos.Y <= sz.Height);
            AnimateElementScaleSpring(btn, inside ? 1.06f : 1.0f, GetSettingsSnapshot().animationProfile);
        }
        if (!isLeft) return;
        if (inside && onClick) onClick();
        e.Handled(true);
    });

    return btn;
}

Border MakeTransportButton(double size,
                           double cornerRadius,
                           bool filledIdle,
                           winrt::Windows::UI::Xaml::Shapes::Path const& primaryPath,
                           winrt::Windows::UI::Xaml::Shapes::Path const& secondaryPath,
                           MediaCommand cmd) {
    return MakeInteractiveIconButton(size, cornerRadius, filledIdle, primaryPath, secondaryPath, [cmd]() {
        RequestMediaCommand(cmd);
    });
}

void UpdateMediaHoverVisual(MediaModuleUI& media, const IslandSettings& s, HWND hostHwnd) {
    if (!media.hoverPlate) return;
    const winrt::Windows::UI::Color transparent{0x00, 0xFF, 0xFF, 0xFF};
    if (s.mediaHoverEffect == L"off") {
        media.hoverPlate.Background(MakeBrush(transparent));
        media.hoverPlate.BorderBrush(MakeBrush(transparent));
        return;
    }

    const bool flyoutActive = g_miniPlayerOpen.load() && (hostHwnd == g_miniPlayerAnchorHwnd);
    const bool hovered = media.isHovered || flyoutActive;
    const bool pressed = media.isPressed;
    const bool light = (s.mediaHoverEffect == L"light") ? true
                     : (s.mediaHoverEffect == L"dark")  ? false
                                                        : IsSystemLightTheme();
    const bool subtle = (s.mediaHoverEffect == L"subtle");

    if (pressed) {
        media.hoverPlate.Background(MakeBrush(light
            ? winrt::Windows::UI::Color{static_cast<BYTE>(subtle ? 0x26 : 0x48), 0xFF, 0xFF, 0xFF}
            : winrt::Windows::UI::Color{0x0B, 0xFF, 0xFF, 0xFF}));
        media.hoverPlate.BorderBrush(MakeBrush(transparent));
    } else if (hovered) {
        media.hoverPlate.Background(MakeBrush(light
            ? winrt::Windows::UI::Color{static_cast<BYTE>(subtle ? 0x40 : 0x80), 0xFF, 0xFF, 0xFF}
            : winrt::Windows::UI::Color{static_cast<BYTE>(subtle ? 0x0C : 0x14), 0xFF, 0xFF, 0xFF}));
        media.hoverPlate.BorderBrush(MakeBrush(subtle
            ? transparent
            : (light ? winrt::Windows::UI::Color{0x12, 0x00, 0x00, 0x00}
                     : winrt::Windows::UI::Color{0x1E, 0xFF, 0xFF, 0xFF})));
    } else {
        media.hoverPlate.Background(MakeBrush(transparent));
        media.hoverPlate.BorderBrush(MakeBrush(transparent));
    }
}

void RefreshMediaHoverForHwnd(HWND hWnd) {
    if (!hWnd || g_unloading.load()) return;
    if (IslandHost* h = FindHostByHwnd(hWnd)) {
        UpdateMediaHoverVisual(h->media, GetSettingsSnapshot(), hWnd);
    }
}

// ===========================================================================
// MINI-PLAYER POPUP (Stable Multi-Monitor HostBackdrop + Liquid Glass + Sub-Card)
// ===========================================================================
void CloseMiniPlayerOnUiThread() {
    HWND prevAnchor = g_miniPlayerAnchorHwnd;
    if (g_miniPlayer && g_miniPlayer->flyout) {
        if (g_miniPlayer->closedToken.value) {
            try { g_miniPlayer->flyout.Closed(g_miniPlayer->closedToken); } catch (...) {}
            g_miniPlayer->closedToken = {};
        }
        try { g_miniPlayer->flyout.Hide(); } catch (...) {}
    }
    g_miniPlayerOpen.store(false);
    g_miniPlayerAnchorHwnd = nullptr;
    if (g_miniPlayer) {
        g_miniPlayer->Reset();
    }
    if (g_visWakeEvent) SetEvent(g_visWakeEvent);
    if (prevAnchor) {
        RefreshMediaHoverForHwnd(prevAnchor);
    }
}

void UpdateSeekBarVisuals(double ratio, int64_t durationTicks) {
    if (!g_miniPlayer || !g_miniPlayer->seekHitArea || !g_miniPlayer->seekTrackFill) return;
    ratio = std::clamp(ratio, 0.0, 1.0);
    double trackW = g_miniPlayer->seekHitArea.ActualWidth();
    if (trackW < 10.0) trackW = 248.0;
    const double fillW = ratio * trackW;
    g_miniPlayer->seekTrackFill.Width(fillW);
    if (g_miniPlayer->seekGlowBar) {
        g_miniPlayer->seekGlowBar.Width(fillW);
        if (g_miniPlayer->seekGlowVisual) {
            const float h = static_cast<float>(std::max(2.0, g_miniPlayer->seekTrackFill.Height()));
            try { g_miniPlayer->seekGlowVisual.Size({static_cast<float>(std::max(0.0, fillW)), h}); } catch (...) {}
        }
    }
    if (g_miniPlayer->seekKnobTransform) {
        const double knobX = std::clamp(fillW - 5.5, 0.0, std::max(0.0, trackW - 11.0));
        g_miniPlayer->seekKnobTransform.X(knobX);
    }
    if (g_miniPlayer->posText) {
        g_miniPlayer->posText.Text(FormatTimeFromTicks(
            static_cast<int64_t>(ratio * static_cast<double>(durationTicks))));
    }
}

void RefreshMiniPlayerUI(const IslandSettings& s, const MediaSnapshot& media) {
    if (!g_miniPlayerOpen.load() || !g_miniPlayer || !g_miniPlayer->cardSurface.outerFrame || g_unloading.load()) return;

    try {
        const bool isLight = IsSystemLightTheme();
        const winrt::Windows::UI::Color titleCol = (s.mediaColorMode == L"custom")
            ? s.mediaTextColor
            : (isLight ? winrt::Windows::UI::Color{0xFF, 0x10, 0x12, 0x16}
                       : winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF});
        const winrt::Windows::UI::Color artistCol = (s.mediaColorMode == L"custom")
            ? s.mediaArtistColor
            : titleCol;
        const winrt::Windows::UI::Color btnCol = (s.mediaColorMode == L"custom")
            ? s.mediaButtonColor
            : titleCol;
        const winrt::Windows::UI::Color accentCol = ResolveEffectiveAccentColor(s, media, s.miniPlayerAutoCoverAccent);

        // Refresh dynamic cover-tinted surface when cover color changes
        const uint32_t coverRgb = media.hasDominantColor
            ? ((static_cast<uint32_t>(media.dominantColor.R) << 16) |
               (static_cast<uint32_t>(media.dominantColor.G) << 8) |
               static_cast<uint32_t>(media.dominantColor.B) | 0x01000000u)
            : 0u;
        if (coverRgb != g_miniPlayer->lastCoverRgb) {
            g_miniPlayer->lastCoverRgb = coverRgb;
            std::optional<winrt::Windows::UI::Color> dynCover = std::nullopt;
            if (s.miniPlayerAutoCoverAccent && media.hasDominantColor) {
                dynCover = media.dominantColor;
            }
            ApplySurfaceBoxStyle(
                g_miniPlayer->cardSurface,
                s.miniPlayerWindowStyle,
                static_cast<double>(s.miniPlayerCornerRadius),
                s.miniPlayerTintOpacity,
                s.miniPlayerShowBorder,
                true,
                32.0f,
                isLight,
                false,
                {},
                dynCover);
        }

        if (g_miniPlayer->artAmbientGlow) {
            if (s.miniPlayerAutoCoverAccent && media.hasDominantColor && media.hasMedia) {
                g_miniPlayer->artAmbientGlow.Visibility(Visibility::Visible);
                g_miniPlayer->artAmbientGlow.Background(MakeBrush(
                    {static_cast<BYTE>(isLight ? 0x30 : 0x3C), accentCol.R, accentCol.G, accentCol.B}));
            } else {
                g_miniPlayer->artAmbientGlow.Visibility(Visibility::Collapsed);
            }
        }

        // Session switcher pills
        if (g_miniPlayer->sessionBar) {
            if (media.sessions.size() > 1) {
                g_miniPlayer->sessionBar.Visibility(Visibility::Visible);
                size_t sig = media.sessions.size();
                for (const auto& sess : media.sessions) {
                    sig = sig * 131 + std::hash<std::wstring>{}(sess.aumid) + (sess.isPlaying ? 7 : 0);
                }
                sig = sig * 131 + std::hash<std::wstring>{}(media.activeAumid) + coverRgb;
                if (sig != g_miniPlayer->lastSessionSig) {
                    g_miniPlayer->lastSessionSig = sig;
                    g_miniPlayer->sessionBar.Children().Clear();
                    for (const auto& sess : media.sessions) {
                        const bool isActive = (sess.aumid == media.activeAumid);
                        Border pill;
                        pill.CornerRadius({11, 11, 11, 11});
                        pill.Padding({10, 4, 10, 4});
                        pill.BorderThickness({1, 1, 1, 1});
                        if (isActive) {
                            pill.Background(MakeBrush({0x36, accentCol.R, accentCol.G, accentCol.B}));
                            pill.BorderBrush(MakeBrush({0xA8, accentCol.R, accentCol.G, accentCol.B}));
                        } else {
                            pill.Background(MakeBrush(isLight
                                ? winrt::Windows::UI::Color{0x12, 0x00, 0x00, 0x00}
                                : winrt::Windows::UI::Color{0x16, 0xFF, 0xFF, 0xFF}));
                            pill.BorderBrush(MakeBrush({0x18, 0xFF, 0xFF, 0xFF}));
                        }

                        TextBlock lbl;
                        lbl.Text(sess.label);
                        lbl.FontFamily(FontFamily(L"Segoe UI Variable Display"));
                        lbl.FontSize(11.0);
                        lbl.FontWeight(isActive
                            ? winrt::Windows::UI::Text::FontWeights::SemiBold()
                            : winrt::Windows::UI::Text::FontWeights::Normal());
                        lbl.Foreground(MakeBrush(titleCol));
                        lbl.Opacity(isActive ? 1.0 : 0.72);
                        pill.Child(lbl);

                        const std::wstring targetAumid = sess.aumid;
                        pill.PointerReleased([targetAumid](auto const&, Input::PointerRoutedEventArgs const& e) {
                            if (g_unloading.load()) return;
                            const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
                            if (kind == winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonReleased ||
                                kind == winrt::Windows::UI::Input::PointerUpdateKind::Other) {
                                RequestSessionSwitch(targetAumid);
                                e.Handled(true);
                            }
                        });
                        g_miniPlayer->sessionBar.Children().Append(pill);
                    }
                }
            } else {
                g_miniPlayer->sessionBar.Visibility(Visibility::Collapsed);
                g_miniPlayer->lastSessionSig = 0;
            }
        }

        // Cover art
        if (g_miniPlayer->artBackdrop) {
            g_miniPlayer->artBackdrop.Background(MakeBrush(isLight
                ? winrt::Windows::UI::Color{0x16, 0x00, 0x00, 0x00}
                : winrt::Windows::UI::Color{0x1C, 0xFF, 0xFF, 0xFF}));
        }
        if (g_miniPlayer->fallbackNote) {
            g_miniPlayer->fallbackNote.Fill(MakeBrush(titleCol));
            g_miniPlayer->fallbackNote.Opacity(0.55);
        }
        if (media.thumbnailHash != g_miniPlayer->lastThumbHash) {
            const double cardW = static_cast<double>(s.miniPlayerWidth);
            const double innerW = std::max(140.0, cardW - 28.0);
            const double maxH = std::min(innerW, 276.0);
            if (media.thumbnailBytes && !media.thumbnailBytes->empty() &&
                g_miniPlayer->artBrush && g_miniPlayer->artRect) {
                ApplyMiniPlayerArtToBrush(g_miniPlayer->artBrush, *media.thumbnailBytes,
                                          s.miniPlayerAdaptiveArt, innerW, maxH, g_miniPlayer->artBox);
                g_miniPlayer->artRect.Visibility(Visibility::Visible);
                if (g_miniPlayer->fallbackNote) g_miniPlayer->fallbackNote.Visibility(Visibility::Collapsed);
                if (g_miniPlayer->artBox) {
                    AnimateElementScaleSpring(g_miniPlayer->artBox, 1.0f, s.animationProfile);
                }
            } else {
                if (g_miniPlayer->artBox) {
                    const double fb = std::min(innerW, 200.0);
                    g_miniPlayer->artBox.Width(fb);
                    g_miniPlayer->artBox.Height(fb);
                }
                if (g_miniPlayer->artBrush) g_miniPlayer->artBrush.ImageSource(nullptr);
                if (g_miniPlayer->artRect) g_miniPlayer->artRect.Visibility(Visibility::Collapsed);
                if (g_miniPlayer->fallbackNote) g_miniPlayer->fallbackNote.Visibility(Visibility::Visible);
            }
            g_miniPlayer->lastThumbHash = media.thumbnailHash;
        }

        // Title & artist
        if (g_miniPlayer->titleBlock) {
            const bool ru = IsRussianUi();
            g_miniPlayer->titleBlock.Text(media.hasMedia
                ? (media.title.empty() ? (ru ? L"Без названия" : L"Untitled") : media.title)
                : (ru ? L"Нет активного медиа" : L"No active media"));
            g_miniPlayer->titleBlock.Foreground(MakeBrush(titleCol));
        }
        if (g_miniPlayer->artistBlock) {
            g_miniPlayer->artistBlock.Text(media.artist.empty() ? L" " : media.artist);
            g_miniPlayer->artistBlock.Foreground(MakeBrush(artistCol));
            g_miniPlayer->artistBlock.Opacity(s.mediaColorMode == L"custom" ? 1.0 : 0.76);
        }

        // Like & Gear buttons
        if (g_miniPlayer->likeBtn) {
            g_miniPlayer->likeBtn.Visibility(media.hasMedia ? Visibility::Visible : Visibility::Collapsed);
        }
        if (g_miniPlayer->likeAddPath && g_miniPlayer->likeCheckPath) {
            g_miniPlayer->likeAddPath.Visibility(media.inLibrary ? Visibility::Collapsed : Visibility::Visible);
            g_miniPlayer->likeCheckPath.Visibility(media.inLibrary ? Visibility::Visible : Visibility::Collapsed);
            g_miniPlayer->likeAddPath.Fill(MakeBrush(btnCol));
            g_miniPlayer->likeAddPath.Opacity(0.80);
            g_miniPlayer->likeCheckPath.Fill(MakeBrush(accentCol));
        }
        if (g_miniPlayer->gearPath) {
            g_miniPlayer->gearPath.Fill(MakeBrush(btnCol));
            g_miniPlayer->gearPath.Opacity(0.68);
        }

        // Seek bar & glowing aura
        if (g_miniPlayer->seekTrackBg) {
            g_miniPlayer->seekTrackBg.Background(MakeBrush(isLight
                ? winrt::Windows::UI::Color{0x24, 0x00, 0x00, 0x00}
                : winrt::Windows::UI::Color{0x2C, 0xFF, 0xFF, 0xFF}));
        }
        if (g_miniPlayer->seekTrackFill) {
            winrt::Windows::UI::Color brightEnd = MixColor(accentCol, {0xFF, 0xFF, 0xFF, 0xFF}, 0.35);
            g_miniPlayer->seekTrackFill.Background(
                MakeLinearGradient({0.0f, 0.5f}, {1.0f, 0.5f}, {{0.0, accentCol}, {1.0, brightEnd}}));
        }
        if (g_miniPlayer->seekGlowBar) {
            g_miniPlayer->seekGlowBar.Visibility(s.miniPlayerSeekGlow ? Visibility::Visible : Visibility::Collapsed);
            if (g_miniPlayer->seekDropShadow) {
                try {
                    g_miniPlayer->seekDropShadow.Color(accentCol);
                    g_miniPlayer->seekDropShadow.BlurRadius(g_miniPlayer->seekHovered ? 18.0f : 13.0f);
                    g_miniPlayer->seekDropShadow.Opacity(g_miniPlayer->seekHovered ? 0.96f : 0.78f);
                } catch (...) {}
            }
        }
        if (g_miniPlayer->seekKnob) {
            g_miniPlayer->seekKnob.Fill(MakeBrush({0xFF, 0xFF, 0xFF, 0xFF}));
        }
        if (g_miniPlayer->posText) g_miniPlayer->posText.Foreground(MakeBrush(titleCol));
        if (g_miniPlayer->durText) {
            g_miniPlayer->durText.Foreground(MakeBrush(titleCol));
            g_miniPlayer->durText.Text(media.durationTicks > 0
                ? FormatTimeFromTicks(media.durationTicks)
                : L"0:00");
        }
        if (!g_miniPlayer->isSeeking) {
            const int64_t curPos = ComputeCurrentPositionTicks(media);
            const double ratio = (media.durationTicks > 0)
                ? std::clamp(static_cast<double>(curPos) / static_cast<double>(media.durationTicks), 0.0, 1.0)
                : 0.0;
            UpdateSeekBarVisuals(ratio, media.durationTicks);
        }

        // Transport buttons
        auto brushBtn = MakeBrush(btnCol);
        auto brushAcc = MakeBrush(accentCol);
        if (g_miniPlayer->prevPath) g_miniPlayer->prevPath.Fill(brushBtn);
        if (g_miniPlayer->nextPath) g_miniPlayer->nextPath.Fill(brushBtn);
        if (g_miniPlayer->playPath) {
            g_miniPlayer->playPath.Fill(brushBtn);
            g_miniPlayer->playPath.Visibility(media.isPlaying ? Visibility::Collapsed : Visibility::Visible);
        }
        if (g_miniPlayer->pausePath) {
            g_miniPlayer->pausePath.Fill(brushBtn);
            g_miniPlayer->pausePath.Visibility(media.isPlaying ? Visibility::Visible : Visibility::Collapsed);
        }
        if (g_miniPlayer->shufflePath) {
            g_miniPlayer->shufflePath.Fill(media.shuffleEnabled ? brushAcc : brushBtn);
            g_miniPlayer->shufflePath.Opacity(media.shuffleEnabled ? 1.0 : 0.45);
        }
        if (g_miniPlayer->repeatAllPath && g_miniPlayer->repeatOnePath) {
            const bool repOn = (media.repeatMode != RepeatMode::Off);
            const bool repOne = (media.repeatMode == RepeatMode::One);
            g_miniPlayer->repeatAllPath.Visibility(repOne ? Visibility::Collapsed : Visibility::Visible);
            g_miniPlayer->repeatOnePath.Visibility(repOne ? Visibility::Visible : Visibility::Collapsed);
            auto& activeRep = repOne ? g_miniPlayer->repeatOnePath : g_miniPlayer->repeatAllPath;
            activeRep.Fill(repOn ? brushAcc : brushBtn);
            activeRep.Opacity(repOn ? 1.0 : 0.45);
        }
    } catch (...) {}
}

void ShowMiniPlayerFlyout(HWND anchorHwnd, FrameworkElement const& target) {
    if (!target || g_unloading.load()) return;

    if (g_miniPlayerOpen.load()) {
        CloseMiniPlayerOnUiThread();
        return;
    }

    try {
        const IslandSettings s = GetSettingsSnapshot();
        const MediaSnapshot media = GetMediaSnapshot();
        const bool isLight = IsSystemLightTheme();

        const double cardWidth = static_cast<double>(s.miniPlayerWidth);
        const double cardRadius = static_cast<double>(s.miniPlayerCornerRadius);

        Controls::Primitives::FlyoutPlacementMode placementMode =
            Controls::Primitives::FlyoutPlacementMode::TopEdgeAlignedLeft;
        winrt::Windows::Foundation::Point anchorPoint{0.f, 0.f};
        FrameworkElement rootContent{nullptr};
        double cardLeftMargin = 14.0;
        double cardRightMargin = 14.0;
        const double gap = static_cast<double>(s.miniPlayerTaskbarGap);
        double cardTopMargin = 14.0;
        double cardBottomMargin = std::min(14.0, gap);
        double animStartY = 28.0;
        float originY = 1.0f;

        try {
            auto xamlRoot = target.XamlRoot();
            if (xamlRoot) rootContent = xamlRoot.Content().try_as<FrameworkElement>();

            bool hasMonInfo = false;
            bool hasWorkArea = false;
            double workLeft = 0.0, workTop = 0.0, workRight = 0.0, workBottom = 0.0;
            POINT originPx{0, 0};
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);

            if (anchorHwnd && IsWindow(anchorHwnd)) {
                HMONITOR mon = MonitorFromWindow(anchorHwnd, MONITOR_DEFAULTTONEAREST);
                if (mon && GetMonitorInfoW(mon, &mi) && ClientToScreen(anchorHwnd, &originPx)) {
                    hasMonInfo = true;
                    double scale = 1.0;
                    try { if (xamlRoot) scale = xamlRoot.RasterizationScale(); } catch (...) {}
                    if (scale <= 0.0) scale = 1.0;
                    workLeft   = static_cast<double>(mi.rcWork.left   - originPx.x) / scale;
                    workTop    = static_cast<double>(mi.rcWork.top    - originPx.y) / scale;
                    workRight  = static_cast<double>(mi.rcWork.right  - originPx.x) / scale;
                    workBottom = static_cast<double>(mi.rcWork.bottom - originPx.y) / scale;
                    hasWorkArea = (workRight > workLeft && workBottom > workTop);
                }
            }

            const bool taskbarAtTop = hasMonInfo && (originPx.y < (mi.rcMonitor.top + mi.rcMonitor.bottom) / 2);
            const double rootH = rootContent ? std::max(0.0, rootContent.ActualHeight()) : 0.0;
            const double bottomTaskbarTopY = hasWorkArea ? std::min(workBottom, 0.0) : 0.0;
            const double topTaskbarBotY = hasWorkArea ? std::max(workTop, rootH) : rootH;

            using FPM = Controls::Primitives::FlyoutPlacementMode;
            const double screenPadX = static_cast<double>(std::max(6, s.edgeMargin));
            const double areaLeft = hasWorkArea ? workLeft : 0.0;
            const double areaRight = hasWorkArea
                ? workRight
                : (rootContent ? std::max(cardWidth + 12.0, rootContent.ActualWidth()) : cardWidth + 12.0);

            if (s.miniPlayerPlacement == L"screen" && hasWorkArea) {
                const bool hLeft  = (s.miniPlayerHAlign == L"left");
                const bool hRight = (s.miniPlayerHAlign == L"right");
                const bool vTop   = (s.miniPlayerVAlign == L"top");
                const bool vBot   = (s.miniPlayerVAlign == L"bottom");

                double anchorX = (areaLeft + areaRight) * 0.5;
                if (hLeft) {
                    cardLeftMargin = std::min(14.0, screenPadX);
                    cardRightMargin = 14.0;
                    anchorX = areaLeft + (screenPadX - cardLeftMargin);
                } else if (hRight) {
                    cardLeftMargin = 14.0;
                    cardRightMargin = std::min(14.0, screenPadX);
                    anchorX = areaRight - (screenPadX - cardRightMargin);
                }
                double anchorY = (workTop + workBottom) * 0.5;
                if (vBot) {
                    placementMode = hLeft ? FPM::TopEdgeAlignedLeft : (hRight ? FPM::TopEdgeAlignedRight : FPM::Top);
                    anchorY = (taskbarAtTop ? workBottom : bottomTaskbarTopY) - std::max(0.0, gap - 14.0);
                    cardTopMargin = 14.0;
                    cardBottomMargin = std::min(14.0, gap);
                    animStartY = 28.0;
                    originY = 1.0f;
                } else if (vTop) {
                    placementMode = hLeft ? FPM::BottomEdgeAlignedLeft : (hRight ? FPM::BottomEdgeAlignedRight : FPM::Bottom);
                    anchorY = (taskbarAtTop ? topTaskbarBotY : workTop) + std::max(0.0, gap - 14.0);
                    cardTopMargin = std::min(14.0, gap);
                    cardBottomMargin = 14.0;
                    animStartY = -28.0;
                    originY = 0.0f;
                } else {
                    placementMode = hLeft ? FPM::Right : (hRight ? FPM::Left : FPM::Top);
                    animStartY = 16.0;
                    originY = 0.5f;
                }
                anchorPoint = {static_cast<float>(anchorX), static_cast<float>(anchorY)};
            } else if (rootContent) {
                auto xform = target.TransformToVisual(rootContent);
                auto pt = xform.TransformPoint({0.f, 0.f});
                const double targetW = std::max(1.0, target.ActualWidth());
                const double centerX = static_cast<double>(pt.X) + targetW * 0.5;

                const double minCardLeft = areaLeft + screenPadX;
                const double maxCardLeft = std::max(minCardLeft, areaRight - screenPadX - cardWidth);
                const double desiredCardLeft = std::clamp(centerX - cardWidth * 0.5, minCardLeft, maxCardLeft);

                cardLeftMargin = std::clamp(desiredCardLeft - areaLeft, 0.0, 14.0);
                cardRightMargin = std::clamp(areaRight - (desiredCardLeft + cardWidth), 0.0, 14.0);
                const double leftEdge = desiredCardLeft - cardLeftMargin;

                double anchorY = 0.0;
                if (taskbarAtTop) {
                    placementMode = FPM::BottomEdgeAlignedLeft;
                    anchorY = topTaskbarBotY + std::max(0.0, gap - 14.0);
                    cardTopMargin = std::min(14.0, gap);
                    cardBottomMargin = 14.0;
                    animStartY = -28.0;
                    originY = 0.0f;
                } else {
                    placementMode = FPM::TopEdgeAlignedLeft;
                    anchorY = bottomTaskbarTopY - std::max(0.0, gap - 14.0);
                    cardTopMargin = 14.0;
                    cardBottomMargin = std::min(14.0, gap);
                    animStartY = 28.0;
                    originY = 1.0f;
                }
                anchorPoint = {static_cast<float>(leftEdge), static_cast<float>(anchorY)};
            }
        } catch (...) {}

        const double totalWidth = cardWidth + cardLeftMargin + cardRightMargin;

        Controls::Flyout flyout;
        try { flyout.AreOpenCloseAnimationsEnabled(false); } catch (...) {}
        Style flyoutStyle(winrt::xaml_typename<Controls::FlyoutPresenter>());
        flyoutStyle.Setters().Append(Setter(
            Controls::Control::BackgroundProperty(),
            winrt::box_value(MakeBrush({0x00, 0x00, 0x00, 0x00}))));
        flyoutStyle.Setters().Append(Setter(
            FrameworkElement::MarginProperty(),
            winrt::box_value(Thickness{0, 0, 0, 0})));
        flyoutStyle.Setters().Append(Setter(
            Controls::Control::PaddingProperty(),
            winrt::box_value(Thickness{0, 0, 0, 0})));
        flyoutStyle.Setters().Append(Setter(
            Controls::Control::BorderThicknessProperty(),
            winrt::box_value(Thickness{0, 0, 0, 0})));
        flyoutStyle.Setters().Append(Setter(
            FrameworkElement::MinWidthProperty(),
            winrt::box_value(totalWidth)));
        flyoutStyle.Setters().Append(Setter(
            FrameworkElement::MaxWidthProperty(),
            winrt::box_value(totalWidth + 24.0)));
        flyoutStyle.Setters().Append(Setter(
            FrameworkElement::MaxHeightProperty(),
            winrt::box_value(10000.0)));
        flyout.FlyoutPresenterStyle(flyoutStyle);

        Grid outerHost;

        SurfaceBoxUI cardSurface = CreateSurfaceBox();
        cardSurface.outerFrame.Width(cardWidth);
        cardSurface.outerFrame.Margin({cardLeftMargin, cardTopMargin, cardRightMargin, cardBottomMargin});
        cardSurface.contentSlot.Padding({14.0, 14.0, 14.0, 14.0});

        std::optional<winrt::Windows::UI::Color> initCoverTint = std::nullopt;
        if (s.miniPlayerAutoCoverAccent && media.hasDominantColor) {
            initCoverTint = media.dominantColor;
        }
        ApplySurfaceBoxStyle(
            cardSurface,
            s.miniPlayerWindowStyle,
            cardRadius,
            s.miniPlayerTintOpacity,
            s.miniPlayerShowBorder,
            true,
            32.0f,
            isLight,
            false,
            {},
            initCoverTint);

        StackPanel rootCol;
        rootCol.Orientation(Orientation::Vertical);
        rootCol.Spacing(12.0);

        StackPanel sessionBar{nullptr};
        if (s.miniPlayerShowSessionBar) {
            sessionBar = StackPanel();
            sessionBar.Orientation(Orientation::Horizontal);
            sessionBar.HorizontalAlignment(HorizontalAlignment::Center);
            sessionBar.Spacing(6);
            sessionBar.Visibility(Visibility::Collapsed);
            rootCol.Children().Append(sessionBar);
        }

        // Cover art + optional ambient glow + optional over_art visualizer
        Grid artBox{nullptr};
        Border artAmbientGlow{nullptr};
        Border artBackdrop{nullptr};
        winrt::Windows::UI::Xaml::Shapes::Rectangle artRect{nullptr};
        ImageBrush artBrush{nullptr};
        winrt::Windows::UI::Xaml::Shapes::Path fallbackNote{nullptr};
        VisualizerWidgetUI popupVis;

        const double innerW = std::max(140.0, cardWidth - 28.0);
        if (s.miniPlayerShowArt) {
            const double maxH = std::min(innerW, 276.0);
            const double artCr = static_cast<double>(s.miniPlayerArtRadius);

            artBox = Grid();
            artBox.Width(maxH);
            artBox.Height(maxH);
            artBox.HorizontalAlignment(HorizontalAlignment::Center);

            artAmbientGlow = Border();
            artAmbientGlow.CornerRadius({artCr + 4.0, artCr + 4.0, artCr + 4.0, artCr + 4.0});
            artAmbientGlow.Margin({-3, 2, -3, -4});
            artAmbientGlow.Opacity(0.55);
            artAmbientGlow.IsHitTestVisible(false);
            artAmbientGlow.Visibility(Visibility::Collapsed);
            artBox.Children().Append(artAmbientGlow);

            artBackdrop = Border();
            artBackdrop.CornerRadius({artCr, artCr, artCr, artCr});
            artBackdrop.HorizontalAlignment(HorizontalAlignment::Stretch);
            artBackdrop.VerticalAlignment(VerticalAlignment::Stretch);
            fallbackNote = CreateSvgIconPath(kSvgMediaNote, 38.0);
            if (fallbackNote) artBackdrop.Child(fallbackNote);
            artBox.Children().Append(artBackdrop);

            artRect = winrt::Windows::UI::Xaml::Shapes::Rectangle();
            artRect.RadiusX(artCr);
            artRect.RadiusY(artCr);
            artRect.HorizontalAlignment(HorizontalAlignment::Stretch);
            artRect.VerticalAlignment(VerticalAlignment::Stretch);
            artRect.Visibility(Visibility::Collapsed);
            artBrush = ImageBrush();
            artBrush.Stretch(Stretch::UniformToFill);
            artRect.Fill(artBrush);
            artBox.Children().Append(artRect);

            // Subtle inner glass rim on album cover
            Border artRim;
            artRim.CornerRadius({artCr, artCr, artCr, artCr});
            artRim.BorderThickness({1, 1, 1, 1});
            artRim.BorderBrush(MakeVerticalGradientBrush(
                {0x34, 0xFF, 0xFF, 0xFF}, {0x0E, 0xFF, 0xFF, 0xFF}));
            artRim.IsHitTestVisible(false);
            artBox.Children().Append(artRim);

            if (s.visPopupEnabled && s.visPopupPlacement == L"over_art") {
                const bool isFull = (s.visOverArtAlign == L"full");
                const bool isCenter = (s.visOverArtAlign == L"center");
                const double visH = isFull ? 0.0 : static_cast<double>(s.visPopupHeight);
                popupVis = BuildVisualizerWidget(s, s.visPopupStyle, 0.0, visH, true);
                if (popupVis.root) {
                    Border overArtWrap;
                    if (s.visPopupEdgeToEdge) {
                        overArtWrap.CornerRadius(isFull
                            ? CornerRadius{artCr, artCr, artCr, artCr}
                            : (isCenter ? CornerRadius{0, 0, 0, 0} : CornerRadius{0.0, 0.0, artCr, artCr}));
                        overArtWrap.Margin({0, 0, 0, 0});
                    } else {
                        overArtWrap.CornerRadius({6.0, 6.0, 6.0, 6.0});
                        overArtWrap.Margin(isFull ? Thickness{10, 10, 10, 10}
                                         : (isCenter ? Thickness{10, 0, 10, 0} : Thickness{10, 0, 10, 10}));
                    }
                    overArtWrap.HorizontalAlignment(HorizontalAlignment::Stretch);
                    overArtWrap.VerticalAlignment(isFull ? VerticalAlignment::Stretch
                                                : (isCenter ? VerticalAlignment::Center : VerticalAlignment::Bottom));
                    overArtWrap.IsHitTestVisible(false);
                    if (!isCenter && !isFull) {
                        overArtWrap.Background(MakeVerticalGradientBrush(
                            {0x00, 0x00, 0x00, 0x00}, {0x66, 0x00, 0x00, 0x00}));
                    }
                    popupVis.baseOpacity = isFull ? 0.72 : 0.92;
                    overArtWrap.Child(popupVis.root);
                    artBox.Children().Append(overArtWrap);
                }
            }

            rootCol.Children().Append(artBox);
        }

        if (s.visPopupEnabled && s.visPopupPlacement == L"below_art") {
            // reserveSpace = true -> popup height NEVER jumps on pause!
            popupVis = BuildVisualizerWidget(s, s.visPopupStyle, 0.0, static_cast<double>(s.visPopupHeight), false, true);
            if (popupVis.root) {
                Border belowWrap;
                belowWrap.HorizontalAlignment(HorizontalAlignment::Stretch);
                belowWrap.Padding(s.visPopupEdgeToEdge ? Thickness{0, 0, 0, 0} : Thickness{6, 0, 6, 0});
                belowWrap.Child(popupVis.root);
                rootCol.Children().Append(belowWrap);
            }
        }

        // Bottom controls container (either direct or wrapped in Inner Glass Sub-Card like Yorushika reference)
        StackPanel lowerCol;
        lowerCol.Orientation(Orientation::Vertical);
        lowerCol.Spacing(10.0);

        // Info Row: Title/Artist + Like + Settings Gear
        Grid infoGrid;
        ColumnDefinition colText;
        colText.Width({1.0, GridUnitType::Star});
        infoGrid.ColumnDefinitions().Append(colText);

        ColumnDefinition colActions;
        colActions.Width({1.0, GridUnitType::Auto});
        infoGrid.ColumnDefinitions().Append(colActions);

        StackPanel textCol;
        textCol.VerticalAlignment(VerticalAlignment::Center);
        textCol.Spacing(2.5);
        textCol.Margin({0, 0, 8.0, 0});

        TextBlock titleBlock;
        titleBlock.FontFamily(FontFamily(L"Segoe UI Variable Display"));
        titleBlock.FontSize(15.0);
        titleBlock.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        titleBlock.TextTrimming(TextTrimming::CharacterEllipsis);
        titleBlock.TextWrapping(TextWrapping::NoWrap);
        textCol.Children().Append(titleBlock);

        TextBlock artistBlock{nullptr};
        if (s.miniPlayerShowArtist) {
            artistBlock = TextBlock();
            artistBlock.FontFamily(FontFamily(L"Segoe UI Variable Display"));
            artistBlock.FontSize(12.0);
            artistBlock.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
            artistBlock.TextTrimming(TextTrimming::CharacterEllipsis);
            artistBlock.TextWrapping(TextWrapping::NoWrap);
            textCol.Children().Append(artistBlock);
        }

        Grid::SetColumn(textCol, 0);
        infoGrid.Children().Append(textCol);

        StackPanel rightBtns;
        rightBtns.Orientation(Orientation::Horizontal);
        rightBtns.VerticalAlignment(VerticalAlignment::Center);
        rightBtns.Spacing(4.0);

        Border likeBtn{nullptr};
        winrt::Windows::UI::Xaml::Shapes::Path likeAddPath{nullptr};
        winrt::Windows::UI::Xaml::Shapes::Path likeCheckPath{nullptr};
        if (s.miniPlayerShowLike) {
            likeAddPath = CreateSvgIconPath(kSvgMediaAdd, 15.5);
            likeCheckPath = CreateSvgIconPath(kSvgMediaCheck, 15.5);
            if (likeCheckPath) likeCheckPath.Visibility(Visibility::Collapsed);
            likeBtn = MakeTransportButton(30.0, 8.0, false, likeAddPath, likeCheckPath, MediaCommand::ToggleLike);
            rightBtns.Children().Append(likeBtn);
        }

        Border gearBtn{nullptr};
        winrt::Windows::UI::Xaml::Shapes::Path gearPath{nullptr};
        if (s.miniPlayerShowGearBtn) {
            gearPath = CreateSvgIconPath(kSvgSettingsSliders, 14.5);
            gearBtn = MakeInteractiveIconButton(30.0, 8.0, false, gearPath, nullptr, []() {
                CloseMiniPlayerOnUiThread();
                OpenOrFocusSettingsWindow();
            });
            ToolTipService::SetToolTip(gearBtn, winrt::box_value(
                IsRussianUi() ? L"Открыть настройки островка" : L"Open Island Settings"));
            rightBtns.Children().Append(gearBtn);
        }

        Grid::SetColumn(rightBtns, 1);
        infoGrid.Children().Append(rightBtns);
        lowerCol.Children().Append(infoGrid);

        // Glowing Seek Bar + Timestamps
        Grid seekHitArea{nullptr};
        Border seekTrackBg{nullptr};
        Border seekGlowBar{nullptr};
        winrt::Windows::UI::Composition::SpriteVisual glowSprite{nullptr};
        winrt::Windows::UI::Composition::DropShadow glowShadow{nullptr};
        Border seekTrackFill{nullptr};
        winrt::Windows::UI::Xaml::Shapes::Ellipse seekKnob{nullptr};
        TranslateTransform knobTransform{nullptr};
        TextBlock posText{nullptr};
        TextBlock durText{nullptr};

        if (s.miniPlayerShowSeekBar) {
            StackPanel seekCol;
            seekCol.Spacing(2.0);

            const double baseSeekH = static_cast<double>(s.miniPlayerSeekHeight);
            const double baseSeekCr = baseSeekH * 0.5;

            seekHitArea = Grid();
            seekHitArea.Height(18.0);
            seekHitArea.Background(MakeBrush({0x00, 0x00, 0x00, 0x00}));
            seekHitArea.HorizontalAlignment(HorizontalAlignment::Stretch);

            seekTrackBg = Border();
            seekTrackBg.Height(baseSeekH);
            seekTrackBg.CornerRadius({baseSeekCr, baseSeekCr, baseSeekCr, baseSeekCr});
            seekTrackBg.VerticalAlignment(VerticalAlignment::Center);
            seekTrackBg.HorizontalAlignment(HorizontalAlignment::Stretch);
            seekHitArea.Children().Append(seekTrackBg);

            seekGlowBar = Border();
            seekGlowBar.Height(baseSeekH);
            seekGlowBar.VerticalAlignment(VerticalAlignment::Center);
            seekGlowBar.HorizontalAlignment(HorizontalAlignment::Left);
            seekGlowBar.Width(0);
            seekGlowBar.IsHitTestVisible(false);
            seekHitArea.Children().Append(seekGlowBar);

            try {
                auto elemVis = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(seekGlowBar);
                auto comp = elemVis.Compositor();
                glowSprite = comp.CreateSpriteVisual();
                glowShadow = comp.CreateDropShadow();
                glowShadow.BlurRadius(14.0f);
                glowShadow.Opacity(0.82f);
                glowShadow.Offset({0.f, 0.f, 0.f});
                glowShadow.Color(ResolveEffectiveAccentColor(s, media, s.miniPlayerAutoCoverAccent));
                glowSprite.Shadow(glowShadow);
                glowSprite.Size({0.f, static_cast<float>(baseSeekH)});
                winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(seekGlowBar, glowSprite);
            } catch (...) {}

            seekTrackFill = Border();
            seekTrackFill.Height(baseSeekH);
            seekTrackFill.CornerRadius({baseSeekCr, baseSeekCr, baseSeekCr, baseSeekCr});
            seekTrackFill.VerticalAlignment(VerticalAlignment::Center);
            seekTrackFill.HorizontalAlignment(HorizontalAlignment::Left);
            seekTrackFill.Width(0);
            seekHitArea.Children().Append(seekTrackFill);

            seekKnob = winrt::Windows::UI::Xaml::Shapes::Ellipse();
            seekKnob.Width(11);
            seekKnob.Height(11);
            seekKnob.Opacity(0.0);
            seekKnob.VerticalAlignment(VerticalAlignment::Center);
            seekKnob.HorizontalAlignment(HorizontalAlignment::Left);
            knobTransform = TranslateTransform();
            seekKnob.RenderTransform(knobTransform);
            seekHitArea.Children().Append(seekKnob);

            seekHitArea.PointerEntered([baseSeekH](auto const&, auto const&) {
                if (!g_miniPlayer || g_unloading.load()) return;
                g_miniPlayer->seekHovered = true;
                const double hoverH = baseSeekH + 2.0;
                const double cr = hoverH * 0.5;
                if (g_miniPlayer->seekTrackBg) {
                    g_miniPlayer->seekTrackBg.Height(hoverH);
                    g_miniPlayer->seekTrackBg.CornerRadius({cr, cr, cr, cr});
                }
                if (g_miniPlayer->seekTrackFill) {
                    g_miniPlayer->seekTrackFill.Height(hoverH);
                    g_miniPlayer->seekTrackFill.CornerRadius({cr, cr, cr, cr});
                }
                if (g_miniPlayer->seekKnob) g_miniPlayer->seekKnob.Opacity(1.0);
            });

            seekHitArea.PointerExited([baseSeekH](auto const&, auto const&) {
                if (!g_miniPlayer || g_unloading.load()) return;
                g_miniPlayer->seekHovered = false;
                if (!g_miniPlayer->isSeeking) {
                    const double cr = baseSeekH * 0.5;
                    if (g_miniPlayer->seekTrackBg) {
                        g_miniPlayer->seekTrackBg.Height(baseSeekH);
                        g_miniPlayer->seekTrackBg.CornerRadius({cr, cr, cr, cr});
                    }
                    if (g_miniPlayer->seekTrackFill) {
                        g_miniPlayer->seekTrackFill.Height(baseSeekH);
                        g_miniPlayer->seekTrackFill.CornerRadius({cr, cr, cr, cr});
                    }
                    if (g_miniPlayer->seekKnob) g_miniPlayer->seekKnob.Opacity(0.0);
                }
            });

            seekHitArea.SizeChanged([](auto const&, auto const&) {
                if (!g_miniPlayerOpen.load() || !g_miniPlayer || g_unloading.load()) return;
                const MediaSnapshot m = GetMediaSnapshot();
                const int64_t curPos = ComputeCurrentPositionTicks(m);
                const double r = g_miniPlayer->isSeeking
                    ? g_miniPlayer->seekRatio
                    : (m.durationTicks > 0 ? static_cast<double>(curPos) / static_cast<double>(m.durationTicks) : 0.0);
                UpdateSeekBarVisuals(r, m.durationTicks);
            });

            seekHitArea.PointerPressed([](auto const& sender, Input::PointerRoutedEventArgs const& e) {
                if (g_unloading.load() || !g_miniPlayer) return;
                const MediaSnapshot m = GetMediaSnapshot();
                if (m.durationTicks <= 0) return;
                if (auto el = sender.template try_as<UIElement>()) {
                    el.CapturePointer(e.Pointer());
                    const double w = el.RenderSize().Width;
                    if (w > 1.0) {
                        const double ratio = std::clamp(e.GetCurrentPoint(el).Position().X / w, 0.0, 1.0);
                        g_miniPlayer->isSeeking = true;
                        g_miniPlayer->seekRatio = ratio;
                        if (g_miniPlayer->seekKnob) g_miniPlayer->seekKnob.Opacity(1.0);
                        UpdateSeekBarVisuals(ratio, m.durationTicks);
                    }
                }
                e.Handled(true);
            });

            seekHitArea.PointerMoved([](auto const& sender, Input::PointerRoutedEventArgs const& e) {
                if (!g_miniPlayer || !g_miniPlayer->isSeeking || g_unloading.load()) return;
                const MediaSnapshot m = GetMediaSnapshot();
                if (auto el = sender.template try_as<UIElement>()) {
                    const double w = el.RenderSize().Width;
                    if (w > 1.0) {
                        const double ratio = std::clamp(e.GetCurrentPoint(el).Position().X / w, 0.0, 1.0);
                        g_miniPlayer->seekRatio = ratio;
                        UpdateSeekBarVisuals(ratio, m.durationTicks);
                    }
                }
                e.Handled(true);
            });

            seekHitArea.PointerReleased([baseSeekH](auto const& sender, Input::PointerRoutedEventArgs const& e) {
                if (!g_miniPlayer || !g_miniPlayer->isSeeking || g_unloading.load()) return;
                const MediaSnapshot m = GetMediaSnapshot();
                double ratio = g_miniPlayer->seekRatio;
                if (auto el = sender.template try_as<UIElement>()) {
                    el.ReleasePointerCapture(e.Pointer());
                    const double w = el.RenderSize().Width;
                    if (w > 1.0) ratio = std::clamp(e.GetCurrentPoint(el).Position().X / w, 0.0, 1.0);
                }
                g_miniPlayer->isSeeking = false;
                if (!g_miniPlayer->seekHovered) {
                    const double cr = baseSeekH * 0.5;
                    if (g_miniPlayer->seekTrackBg) {
                        g_miniPlayer->seekTrackBg.Height(baseSeekH);
                        g_miniPlayer->seekTrackBg.CornerRadius({cr, cr, cr, cr});
                    }
                    if (g_miniPlayer->seekTrackFill) {
                        g_miniPlayer->seekTrackFill.Height(baseSeekH);
                        g_miniPlayer->seekTrackFill.CornerRadius({cr, cr, cr, cr});
                    }
                    if (g_miniPlayer->seekKnob) g_miniPlayer->seekKnob.Opacity(0.0);
                }
                if (m.durationTicks > 0) {
                    RequestMediaSeek(static_cast<int64_t>(ratio * static_cast<double>(m.durationTicks)));
                }
                e.Handled(true);
            });

            seekCol.Children().Append(seekHitArea);

            Grid timeRow;
            posText = TextBlock();
            posText.FontFamily(FontFamily(L"Segoe UI Variable Display"));
            posText.FontSize(11.0);
            posText.HorizontalAlignment(HorizontalAlignment::Left);
            posText.Opacity(0.68);
            posText.Text(L"0:00");
            timeRow.Children().Append(posText);

            durText = TextBlock();
            durText.FontFamily(FontFamily(L"Segoe UI Variable Display"));
            durText.FontSize(11.0);
            durText.HorizontalAlignment(HorizontalAlignment::Right);
            durText.Opacity(0.68);
            durText.Text(L"0:00");
            timeRow.Children().Append(durText);
            seekCol.Children().Append(timeRow);

            lowerCol.Children().Append(seekCol);
        }

        // Transport Buttons Row
        StackPanel controlsRow;
        controlsRow.Orientation(Orientation::Horizontal);
        controlsRow.HorizontalAlignment(HorizontalAlignment::Center);
        controlsRow.Spacing(10.0);

        winrt::Windows::UI::Xaml::Shapes::Path shufflePath{nullptr};
        Border shuffleBtn{nullptr};
        if (s.miniPlayerShowShuffle) {
            shufflePath = CreateSvgIconPath(kSvgMediaShuffle, 15.0);
            shuffleBtn = MakeTransportButton(34.0, 10.0, false, shufflePath, nullptr, MediaCommand::ToggleShuffle);
            controlsRow.Children().Append(shuffleBtn);
        }

        auto prevPath = CreateSvgIconPath(kSvgMediaPrev, 16.0);
        Border prevBtn = MakeTransportButton(38.0, 11.0, false, prevPath, nullptr, MediaCommand::Prev);
        controlsRow.Children().Append(prevBtn);

        auto playPath = CreateSvgIconPath(kSvgMediaPlay, 17.5);
        auto pausePath = CreateSvgIconPath(kSvgMediaPause, 17.5);
        if (pausePath) pausePath.Visibility(Visibility::Collapsed);
        Border playPauseBtn = MakeTransportButton(44.0, 22.0, true, playPath, pausePath, MediaCommand::PlayPause);
        controlsRow.Children().Append(playPauseBtn);

        auto nextPath = CreateSvgIconPath(kSvgMediaNext, 16.0);
        Border nextBtn = MakeTransportButton(38.0, 11.0, false, nextPath, nullptr, MediaCommand::Next);
        controlsRow.Children().Append(nextBtn);

        winrt::Windows::UI::Xaml::Shapes::Path repeatAllPath{nullptr};
        winrt::Windows::UI::Xaml::Shapes::Path repeatOnePath{nullptr};
        Border repeatBtn{nullptr};
        if (s.miniPlayerShowRepeat) {
            repeatAllPath = CreateSvgIconPath(kSvgMediaRepeat, 15.0);
            repeatOnePath = CreateSvgIconPath(kSvgMediaRepeatOne, 15.0);
            if (repeatOnePath) repeatOnePath.Visibility(Visibility::Collapsed);
            repeatBtn = MakeTransportButton(34.0, 10.0, false, repeatAllPath, repeatOnePath, MediaCommand::CycleRepeat);
            controlsRow.Children().Append(repeatBtn);
        }

        lowerCol.Children().Append(controlsRow);

        Border innerSubCard{nullptr};
        if (s.miniPlayerInnerSubCard) {
            const double subCr = std::max(10.0, cardRadius - 6.0);
            innerSubCard = Border();
            innerSubCard.CornerRadius({subCr, subCr, subCr, subCr});
            innerSubCard.Padding({0.0, 0.0, 0.0, 0.0});
            innerSubCard.BorderThickness({1.0, 1.0, 1.0, 1.0});
            innerSubCard.Background(MakeVerticalGradientBrush(
                isLight ? winrt::Windows::UI::Color{0x50, 0xFF, 0xFF, 0xFF}
                        : winrt::Windows::UI::Color{0x28, 0xFF, 0xFF, 0xFF},
                isLight ? winrt::Windows::UI::Color{0x2E, 0xF0, 0xF2, 0xF6}
                        : winrt::Windows::UI::Color{0x14, 0xFF, 0xFF, 0xFF}));
            innerSubCard.BorderBrush(MakeVerticalGradientBrush(
                isLight ? winrt::Windows::UI::Color{0x70, 0xFF, 0xFF, 0xFF}
                        : winrt::Windows::UI::Color{0x38, 0xFF, 0xFF, 0xFF},
                isLight ? winrt::Windows::UI::Color{0x20, 0x00, 0x00, 0x00}
                        : winrt::Windows::UI::Color{0x12, 0xFF, 0xFF, 0xFF}));

            Grid subLayers;
            if (s.visPopupEnabled && s.visPopupPlacement == L"subcard_bg") {
                popupVis = BuildVisualizerWidget(s, s.visPopupStyle, 0.0, 0.0, true);
                if (popupVis.root) {
                    if (!s.visPopupEdgeToEdge) {
                        popupVis.root.Margin({12.0, 8.0, 12.0, 8.0});
                    }
                    subLayers.Children().Append(popupVis.root);
                }
            }
            lowerCol.Margin({14.0, 12.0, 14.0, 12.0});
            subLayers.Children().Append(lowerCol);
            innerSubCard.Child(subLayers);
            rootCol.Children().Append(innerSubCard);
        } else {
            if (s.visPopupEnabled && s.visPopupPlacement == L"subcard_bg") {
                popupVis = BuildVisualizerWidget(s, s.visPopupStyle, innerW, static_cast<double>(s.visPopupHeight), false, true);
                if (popupVis.root) rootCol.Children().Append(popupVis.root);
            }
            rootCol.Children().Append(lowerCol);
        }

        cardSurface.contentSlot.Child(rootCol);
        outerHost.Children().Append(cardSurface.outerFrame);
        flyout.Content(outerHost);

        try {
            winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetIsTranslationEnabled(outerHost, true);
        } catch (...) {}
        if (s.miniPlayerOpenAnim != L"off") {
            try { outerHost.Opacity(0.0); } catch (...) {}
        }

        if (!g_miniPlayer) g_miniPlayer.emplace();
        g_miniPlayer->Reset();
        g_miniPlayer->flyout = flyout;
        g_miniPlayer->cardSurface = std::move(cardSurface);
        g_miniPlayer->innerSubCard = innerSubCard;
        g_miniPlayer->sessionBar = sessionBar;
        g_miniPlayer->artBox = artBox;
        g_miniPlayer->artAmbientGlow = artAmbientGlow;
        g_miniPlayer->artBackdrop = artBackdrop;
        g_miniPlayer->artRect = artRect;
        g_miniPlayer->artBrush = artBrush;
        g_miniPlayer->fallbackNote = fallbackNote;
        g_miniPlayer->popupVis = std::move(popupVis);
        g_miniPlayer->titleBlock = titleBlock;
        g_miniPlayer->artistBlock = artistBlock;
        g_miniPlayer->likeBtn = likeBtn;
        g_miniPlayer->likeAddPath = likeAddPath;
        g_miniPlayer->likeCheckPath = likeCheckPath;
        g_miniPlayer->gearBtn = gearBtn;
        g_miniPlayer->gearPath = gearPath;
        g_miniPlayer->seekHitArea = seekHitArea;
        g_miniPlayer->seekTrackBg = seekTrackBg;
        g_miniPlayer->seekGlowBar = seekGlowBar;
        g_miniPlayer->seekGlowVisual = glowSprite;
        g_miniPlayer->seekDropShadow = glowShadow;
        g_miniPlayer->seekTrackFill = seekTrackFill;
        g_miniPlayer->seekKnob = seekKnob;
        g_miniPlayer->seekKnobTransform = knobTransform;
        g_miniPlayer->posText = posText;
        g_miniPlayer->durText = durText;
        g_miniPlayer->shuffleBtn = shuffleBtn;
        g_miniPlayer->prevBtn = prevBtn;
        g_miniPlayer->playPauseBtn = playPauseBtn;
        g_miniPlayer->nextBtn = nextBtn;
        g_miniPlayer->repeatBtn = repeatBtn;
        g_miniPlayer->shufflePath = shufflePath;
        g_miniPlayer->prevPath = prevPath;
        g_miniPlayer->playPath = playPath;
        g_miniPlayer->pausePath = pausePath;
        g_miniPlayer->nextPath = nextPath;
        g_miniPlayer->repeatAllPath = repeatAllPath;
        g_miniPlayer->repeatOnePath = repeatOnePath;

        const std::wstring animProf = s.miniPlayerOpenAnim;
        const bool needHostBackdrop = StyleUsesBackdropBlur(s.miniPlayerWindowStyle);
        winrt::weak_ref<Border> weakCardFrame = winrt::make_weak(g_miniPlayer->cardSurface.outerFrame);
        winrt::weak_ref<Grid> weakHost = winrt::make_weak(outerHost);

        flyout.Opened([weakCardFrame, weakHost, animProf, animStartY, originY, totalWidth, needHostBackdrop](auto const&, auto const&) {
            if (needHostBackdrop) {
                // Force DWM HostBackdrop on the popup HWND so Monitor 2 / unfocused windows never lose blur!
                EnableHostBackdropForCurrentThreadPopups();
            }

            auto cardFrame = weakCardFrame.get();
            auto host = weakHost.get();
            if (!cardFrame || !host) return;
            try {
                auto node = cardFrame.template try_as<DependencyObject>();
                for (int i = 0; i < 12 && node; ++i) {
                    if (auto p = node.template try_as<Controls::FlyoutPresenter>()) {
                        const int n = VisualTreeHelper::GetChildrenCount(p);
                        for (int j = 0; j < n; ++j) {
                            if (auto b = VisualTreeHelper::GetChild(p, j).template try_as<Border>()) {
                                b.Shadow(nullptr);
                                break;
                            }
                        }
                        break;
                    }
                    node = VisualTreeHelper::GetParent(node);
                }
            } catch (...) {}

            if (!g_unloading.load()) {
                RefreshMiniPlayerUI(GetSettingsSnapshot(), GetMediaSnapshot());
            }

            try { host.Opacity(1.0); } catch (...) {}

            if (animProf != L"off") {
                try {
                    namespace Comp = winrt::Windows::UI::Composition;
                    winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetIsTranslationEnabled(host, true);
                    Comp::Visual visual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(host);
                    Comp::Compositor compositor = visual.Compositor();

                    const float w = static_cast<float>(host.ActualWidth() > 1.0 ? host.ActualWidth() : totalWidth);
                    const float h = static_cast<float>(host.ActualHeight() > 1.0 ? host.ActualHeight() : 400.0);
                    visual.CenterPoint({w * 0.5f, h * originY, 0.f});

                    if (animProf == L"immersive_spring") {
                        visual.Scale({0.87f, 0.84f, 1.0f});
                        auto springScale = compositor.CreateSpringVector3Animation();
                        springScale.FinalValue(winrt::Windows::Foundation::Numerics::float3{1.0f, 1.0f, 1.0f});
                        springScale.DampingRatio(0.66f);
                        springScale.Period(std::chrono::milliseconds(56));
                        visual.StartAnimation(L"Scale", springScale);

                        auto springSlide = compositor.CreateSpringVector3Animation();
                        visual.Properties().InsertVector3(L"Translation", {0.f, static_cast<float>(animStartY * 1.15), 0.f});
                        springSlide.FinalValue(winrt::Windows::Foundation::Numerics::float3{0.f, 0.f, 0.f});
                        springSlide.DampingRatio(0.72f);
                        springSlide.Period(std::chrono::milliseconds(54));
                        visual.StartAnimation(L"Translation", springSlide);
                    } else {
                        const int durMs = (animProf == L"snappy") ? 170 : 260;
                        auto fluentEase = compositor.CreateCubicBezierEasingFunction({0.1f, 0.9f}, {0.2f, 1.0f});

                        auto slideAnim = compositor.CreateVector3KeyFrameAnimation();
                        slideAnim.InsertKeyFrame(0.0f, {0.f, static_cast<float>(animStartY), 0.f});
                        slideAnim.InsertKeyFrame(1.0f, {0.f, 0.f, 0.f}, fluentEase);
                        slideAnim.Duration(std::chrono::milliseconds(durMs));
                        visual.StartAnimation(L"Translation", slideAnim);

                        auto scaleAnim = compositor.CreateVector3KeyFrameAnimation();
                        scaleAnim.InsertKeyFrame(0.0f, {0.94f, 0.94f, 1.0f});
                        scaleAnim.InsertKeyFrame(1.0f, {1.0f, 1.0f, 1.0f}, fluentEase);
                        scaleAnim.Duration(std::chrono::milliseconds(durMs));
                        visual.StartAnimation(L"Scale", scaleAnim);
                    }

                    auto fadeEase = compositor.CreateCubicBezierEasingFunction({0.0f, 0.0f}, {0.2f, 1.0f});
                    auto fadeAnim = compositor.CreateScalarKeyFrameAnimation();
                    fadeAnim.InsertKeyFrame(0.0f, 0.0f);
                    fadeAnim.InsertKeyFrame(1.0f, 1.0f, fadeEase);
                    fadeAnim.Duration(std::chrono::milliseconds(150));
                    visual.StartAnimation(L"Opacity", fadeAnim);
                } catch (...) {
                    try { host.Opacity(1.0); } catch (...) {}
                }
            }
        });

        g_miniPlayer->closedToken = flyout.Closed([](auto const&, auto const&) {
            if (g_unloading.load()) return;
            HWND prevAnchor = g_miniPlayerAnchorHwnd;
            g_miniPlayerOpen.store(false);
            g_miniPlayerAnchorHwnd = nullptr;
            if (g_miniPlayer) {
                g_miniPlayer->closedToken = {};
                g_miniPlayer->Reset();
            }
            if (g_visWakeEvent) SetEvent(g_visWakeEvent);
            if (prevAnchor) {
                RefreshMediaHoverForHwnd(prevAnchor);
            }
        });

        g_miniPlayerOpen.store(true);
        g_miniPlayerAnchorHwnd = anchorHwnd;
        if (g_visWakeEvent) SetEvent(g_visWakeEvent);

        if (s.miniPlayerShowSeekBar || s.visPopupEnabled) {
            try {
                DispatcherTimer liveTimer;
                const int intervalMs = s.visPopupEnabled ? 22 : 250;
                liveTimer.Interval(winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(intervalMs)));
                g_miniPlayer->liveTickToken = liveTimer.Tick([](auto const&, auto const&) {
                    if (!g_miniPlayerOpen.load() || !g_miniPlayer || g_unloading.load()) return;
                    const IslandSettings curS = GetSettingsSnapshot();
                    const MediaSnapshot m = GetMediaSnapshot();
                    if (curS.miniPlayerShowSeekBar && !g_miniPlayer->isSeeking && m.hasMedia && m.durationTicks > 0) {
                        const int64_t curPos = ComputeCurrentPositionTicks(m);
                        const double ratio = std::clamp(
                            static_cast<double>(curPos) / static_cast<double>(m.durationTicks), 0.0, 1.0);
                        UpdateSeekBarVisuals(ratio, m.durationTicks);
                    }
                    if (curS.visPopupEnabled && g_miniPlayer->popupVis.root) {
                        const bool light = IsSystemLightTheme();
                        const winrt::Windows::UI::Color txtCol = (curS.mediaColorMode == L"custom")
                            ? curS.mediaTextColor
                            : (light ? winrt::Windows::UI::Color{0xFF, 0x12, 0x14, 0x18}
                                     : winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF});
                        UpdateVisualizerWidget(g_miniPlayer->popupVis, curS, m, GetVisualizerSnapshot(), txtCol);
                    }
                });
                liveTimer.Start();
                g_miniPlayer->liveTimer = liveTimer;
            } catch (...) {}
        }

        RefreshMiniPlayerUI(s, media);
        RefreshMediaHoverForHwnd(anchorHwnd);

        try {
            if (rootContent) flyout.OverlayInputPassThroughElement(rootContent);
            flyout.ShouldConstrainToRootBounds(false);
            flyout.Placement(placementMode);
        } catch (...) {}

        Controls::Primitives::FlyoutShowOptions opts;
        opts.Placement(placementMode);
        if (rootContent) {
            opts.Position(anchorPoint);
            flyout.ShowAt(rootContent, opts);
        } else {
            flyout.ShowAt(target, opts);
        }
    } catch (...) {
        CloseMiniPlayerOnUiThread();
    }
}

// ===========================================================================
// CONTEXT MENUS (With Direct Studio Settings Entry)
// ===========================================================================
void ShowMediaContextMenu(FrameworkElement const& target) {
    if (!target || g_unloading.load()) return;
    try {
        const bool ru = IsRussianUi();
        const MediaSnapshot media = GetMediaSnapshot();
        MenuFlyout menu;

        MenuFlyoutItem studioItem;
        studioItem.Text(ru ? L"⚙ Настройки островка..." : L"⚙ Island Settings...");
        studioItem.Click([](auto const&, auto const&) { OpenOrFocusSettingsWindow(); });
        menu.Items().Append(studioItem);

        menu.Items().Append(MenuFlyoutSeparator{});

        MenuFlyoutItem playItem;
        playItem.Text(media.isPlaying ? (ru ? L"Пауза" : L"Pause") : (ru ? L"Воспроизвести" : L"Play"));
        playItem.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::PlayPause); });
        menu.Items().Append(playItem);

        MenuFlyoutItem nextItem;
        nextItem.Text(ru ? L"Следующий трек" : L"Next track");
        nextItem.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::Next); });
        menu.Items().Append(nextItem);

        MenuFlyoutItem prevItem;
        prevItem.Text(ru ? L"Предыдущий трек" : L"Previous track");
        prevItem.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::Prev); });
        menu.Items().Append(prevItem);

        MenuFlyoutItem stopItem;
        stopItem.Text(ru ? L"Стоп" : L"Stop");
        stopItem.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::Stop); });
        menu.Items().Append(stopItem);

        menu.Items().Append(MenuFlyoutSeparator{});

        MenuFlyoutItem rwItem;
        rwItem.Text(ru ? L"Назад 5 сек" : L"Rewind 5s");
        rwItem.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::Rewind5); });
        menu.Items().Append(rwItem);

        MenuFlyoutItem fwItem;
        fwItem.Text(ru ? L"Вперёд 5 сек" : L"Forward 5s");
        fwItem.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::Forward5); });
        menu.Items().Append(fwItem);

        menu.Items().Append(MenuFlyoutSeparator{});

        MenuFlyoutItem shuffleItem;
        shuffleItem.Text(media.shuffleEnabled
            ? (ru ? L"Перемешать: Вкл" : L"Shuffle: On")
            : (ru ? L"Перемешать: Выкл" : L"Shuffle: Off"));
        shuffleItem.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::ToggleShuffle); });
        menu.Items().Append(shuffleItem);

        MenuFlyoutSubItem repeatSub;
        repeatSub.Text(ru ? L"Повтор (Repeat)" : L"Repeat");

        ToggleMenuFlyoutItem repOff;
        repOff.Text(ru ? L"Выкл" : L"Off");
        repOff.IsChecked(media.repeatMode == RepeatMode::Off);
        repOff.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::SetRepeatOff); });
        repeatSub.Items().Append(repOff);

        ToggleMenuFlyoutItem repAll;
        repAll.Text(ru ? L"Плейлист" : L"Playlist");
        repAll.IsChecked(media.repeatMode == RepeatMode::All);
        repAll.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::SetRepeatAll); });
        repeatSub.Items().Append(repAll);

        ToggleMenuFlyoutItem repOne;
        repOne.Text(ru ? L"Один трек" : L"One track");
        repOne.IsChecked(media.repeatMode == RepeatMode::One);
        repOne.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::SetRepeatOne); });
        repeatSub.Items().Append(repOne);

        menu.Items().Append(repeatSub);

        MenuFlyoutItem likeItem;
        likeItem.Text(media.inLibrary
            ? (ru ? L"Убрать из библиотеки ВК" : L"Remove from VK Library")
            : (ru ? L"Добавить в библиотеку ВК" : L"Add to VK Library"));
        likeItem.Click([](auto const&, auto const&) { RequestMediaCommand(MediaCommand::ToggleLike); });
        menu.Items().Append(likeItem);

        if (media.sessions.size() > 1) {
            menu.Items().Append(MenuFlyoutSeparator{});
            MenuFlyoutSubItem srcSub;
            srcSub.Text(ru ? L"Источник медиа" : L"Media source");
            for (const auto& sess : media.sessions) {
                ToggleMenuFlyoutItem srcItem;
                srcItem.Text(sess.isPlaying ? (sess.label + L" ▶") : sess.label);
                srcItem.IsChecked(sess.aumid == media.activeAumid);
                std::wstring aumid = sess.aumid;
                srcItem.Click([aumid](auto const&, auto const&) { RequestSessionSwitch(aumid); });
                srcSub.Items().Append(srcItem);
            }
            menu.Items().Append(srcSub);
        }

        try { menu.ShouldConstrainToRootBounds(false); } catch (...) {}
        Controls::Primitives::FlyoutShowOptions opts;
        opts.Placement(Controls::Primitives::FlyoutPlacementMode::Top);
        menu.ShowAt(target, opts);
    } catch (...) {}
}

void ShowVpnContextMenu(FrameworkElement const& target) {
    if (!target || g_unloading.load()) return;
    try {
        const IslandSettings s = GetSettingsSnapshot();
        const VpnState st = g_vpnState.load();
        const bool ru = IsRussianUi();
        MenuFlyout menu;

        MenuFlyoutItem studioItem;
        studioItem.Text(ru ? L"⚙ Настройки островка..." : L"⚙ Island Settings...");
        studioItem.Click([](auto const&, auto const&) { OpenOrFocusSettingsWindow(); });
        menu.Items().Append(studioItem);

        menu.Items().Append(MenuFlyoutSeparator{});

        MenuFlyoutItem toggleItem;
        toggleItem.Text(st == VpnState::Connected
            ? (ru ? L"Отключить VPN" : L"Disconnect VPN")
            : (ru ? L"Включить VPN" : L"Connect VPN"));
        toggleItem.Click([](auto const&, auto const&) { RequestVpnToggle(); });
        menu.Items().Append(toggleItem);

        menu.Items().Append(MenuFlyoutSeparator{});

        MenuFlyoutItem syncTasksItem;
        syncTasksItem.Text(ru
            ? L"Настроить / обновить запуск без UAC (1 раз)"
            : L"Setup / update passwordless toggle (1 time)");
        if (s.configPath.empty() || s.wgExePath.empty()) syncTasksItem.IsEnabled(false);
        syncTasksItem.Click([](auto const&, auto const&) { SetupPasswordlessTasks(GetSettingsSnapshot()); });
        menu.Items().Append(syncTasksItem);

        MenuFlyoutItem removeTasksItem;
        removeTasksItem.Text(ru
            ? L"Удалить задачи без UAC (очистка)"
            : L"Remove passwordless tasks (cleanup)");
        removeTasksItem.Click([](auto const&, auto const&) { RemovePasswordlessTasks(); });
        menu.Items().Append(removeTasksItem);

        MenuFlyoutItem openWgItem;
        openWgItem.Text(ru ? L"Открыть WireGuard" : L"Open WireGuard");
        if (s.wgExePath.empty()) openWgItem.IsEnabled(false);
        openWgItem.Click([exe = s.wgExePath](auto const&, auto const&) {
            ShellExecuteW(nullptr, L"open", exe.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        });
        menu.Items().Append(openWgItem);

        MenuFlyoutItem openConfItem;
        openConfItem.Text(ru ? L"Открыть конфиг (.conf)" : L"Open config (.conf)");
        if (s.configPath.empty()) openConfItem.IsEnabled(false);
        openConfItem.Click([conf = s.configPath](auto const&, auto const&) {
            ShellExecuteW(nullptr, L"open", conf.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        });
        menu.Items().Append(openConfItem);

        try { menu.ShouldConstrainToRootBounds(false); } catch (...) {}
        Controls::Primitives::FlyoutShowOptions opts;
        opts.Placement(Controls::Primitives::FlyoutPlacementMode::Top);
        menu.ShowAt(target, opts);
    } catch (...) {}
}

// ===========================================================================
// TASKBAR ISLAND, VPN MODULE & MEDIA MODULE CONSTRUCTION
// ===========================================================================
void RefreshHostUI(IslandHost& host, const IslandSettings& s) {
    if (!host.islandRoot || g_unloading.load()) return;

    try {
        const VpnState st = g_vpnState.load();
        const VpnState textState = (st == VpnState::Transitioning) ? g_lastStableState.load() : st;
        const bool isConnected = (textState == VpnState::Connected);
        const bool isLight = IsSystemLightTheme();
        const MediaSnapshot media = GetMediaSnapshot();
        const bool showMediaNow = s.enableMediaPlayer && media.hasMedia;
        const bool bothVisible = showMediaNow && s.enableVpnButton;

        std::optional<winrt::Windows::UI::Color> dynCoverTint = std::nullopt;
        if (s.islandCoverTint && showMediaNow && media.hasDominantColor) {
            dynCoverTint = media.dominantColor;
        }

        const uint32_t coverSig = dynCoverTint
            ? ((static_cast<uint32_t>(dynCoverTint->R) << 16) |
               (static_cast<uint32_t>(dynCoverTint->G) << 8) |
               static_cast<uint32_t>(dynCoverTint->B) | 0x01000000u)
            : 0u;
        const int lightFlag = isLight ? 1 : 0;
        const int bothFlag = bothVisible ? 1 : 0;

        if (host.lastIsLightTheme != lightFlag ||
            host.lastCoverColorSig != coverSig ||
            host.lastBothModulesVisible != bothFlag) {
            host.lastIsLightTheme = lightFlag;
            host.lastCoverColorSig = coverSig;
            host.lastBothModulesVisible = bothFlag;

            const double cr = static_cast<double>(s.islandCornerRadius);
            const bool hasBg = IsIslandBackgroundVisible(s);

            if (s.capsuleMode == L"separate") {
                ClearSurfaceBox(host.islandSurface);
                if (host.media.capsuleBox.outerFrame) {
                    ApplySurfaceBoxStyle(
                        host.media.capsuleBox, s.backgroundStyle, cr, s.backgroundOpacity,
                        s.showBorder, s.enableShadow, 8.0f, isLight,
                        s.hasCustomBgColor, s.backgroundColor, dynCoverTint);
                    host.media.capsuleBox.contentSlot.Padding(hasBg ? Thickness{2, 2, 2, 2} : Thickness{0, 0, 0, 0});
                }
                if (host.vpn.capsuleBox.outerFrame) {
                    ApplySurfaceBoxStyle(
                        host.vpn.capsuleBox, s.backgroundStyle, cr, s.backgroundOpacity,
                        s.showBorder, s.enableShadow, 8.0f, isLight,
                        s.hasCustomBgColor, s.backgroundColor, std::nullopt);
                    // Clean zero inner inset when VPN is a standalone capsule -> no nested double-border!
                    host.vpn.capsuleBox.contentSlot.Padding({0, 0, 0, 0});
                }
            } else {
                ApplySurfaceBoxStyle(
                    host.islandSurface, s.backgroundStyle, cr, s.backgroundOpacity,
                    s.showBorder, s.enableShadow, 8.0f, isLight,
                    s.hasCustomBgColor, s.backgroundColor, dynCoverTint);
                // When only VPN is visible inside unified pill, zero padding gives crisp 1:1 square/pill symmetry!
                if (bothVisible && hasBg) {
                    host.islandSurface.contentSlot.Padding({2, 2, 2, 2});
                } else if (showMediaNow && hasBg) {
                    host.islandSurface.contentSlot.Padding({2, 2, 2, 2});
                } else {
                    host.islandSurface.contentSlot.Padding({0, 0, 0, 0});
                }
                if (host.media.capsuleBox.outerFrame) ClearSurfaceBox(host.media.capsuleBox);
                if (host.vpn.capsuleBox.outerFrame) ClearSurfaceBox(host.vpn.capsuleBox);
            }

            if (host.vpn.buttonPill) {
                const double vpnCr = (bothVisible && s.capsuleMode != L"separate" && hasBg)
                    ? std::max(4.0, cr - 2.0)
                    : cr;
                host.vpn.buttonPill.CornerRadius({vpnCr, vpnCr, vpnCr, vpnCr});
            }
        }

        // Fix phantom spacing: apply moduleSpacing ONLY between the two modules when BOTH are visible!
        const bool vpnFirst = (s.moduleOrder == L"vpn_first");
        if (host.media.slot) host.media.slot.Margin({0.0, 0.0, 0.0, 0.0});
        if (host.vpn.slot) host.vpn.slot.Margin({0.0, 0.0, 0.0, 0.0});
        if (bothVisible) {
            if (host.moduleDivider && s.showModuleDivider) {
                const double halfGap = std::max(1.0, s.moduleSpacing * 0.5);
                host.moduleDivider.Margin({halfGap, 0.0, halfGap, 0.0});
            } else {
                Grid secondSlot = vpnFirst ? host.media.slot : host.vpn.slot;
                if (secondSlot) {
                    secondSlot.Margin({static_cast<double>(s.moduleSpacing), 0.0, 0.0, 0.0});
                }
            }
        }

        // VPN State Colors & Content
        winrt::Windows::UI::Color fgColor = (s.textColorMode == L"custom")
            ? (isConnected ? s.textColorConnected : s.textColorDisconnected)
            : (isLight ? winrt::Windows::UI::Color{0xFF, 0x10, 0x12, 0x16}
                       : winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF});

        winrt::Windows::UI::Color dotColor = (st == VpnState::Connected) ? s.colorConnected
            : ((st == VpnState::Transitioning) ? s.colorTransitioning : s.colorDisconnected);

        if (s.enableVpnButton && host.vpn.slot) {
            if (host.vpn.statusDot) {
                host.vpn.statusDot.Fill(MakeBrush(dotColor));
            }

            winrt::Windows::UI::Color iconColor;
            double iconOpacity = 1.0;
            if (st == VpnState::Connected) {
                iconColor = s.hasIconColorConnected ? s.iconColorConnected : s.colorConnected;
            } else if (st == VpnState::Transitioning) {
                iconColor = s.hasIconColorTransitioning ? s.iconColorTransitioning : s.colorTransitioning;
            } else {
                iconColor = s.hasIconColorDisconnected ? s.iconColorDisconnected : fgColor;
                iconOpacity = s.hasIconColorDisconnected ? 1.0 : 0.85;
            }

            if (host.vpn.iconPathConnected) {
                auto iconBrush = MakeBrush(iconColor);
                if (host.vpn.iconPathDisconnected) {
                    if (isConnected) {
                        host.vpn.iconPathConnected.Visibility(Visibility::Visible);
                        host.vpn.iconPathConnected.Fill(iconBrush);
                        host.vpn.iconPathConnected.Opacity(iconOpacity);
                        host.vpn.iconPathDisconnected.Visibility(Visibility::Collapsed);
                    } else {
                        host.vpn.iconPathConnected.Visibility(Visibility::Collapsed);
                        host.vpn.iconPathDisconnected.Visibility(Visibility::Visible);
                        host.vpn.iconPathDisconnected.Fill(iconBrush);
                        host.vpn.iconPathDisconnected.Opacity(iconOpacity);
                    }
                } else {
                    host.vpn.iconPathConnected.Visibility(Visibility::Visible);
                    host.vpn.iconPathConnected.Fill(iconBrush);
                    host.vpn.iconPathConnected.Opacity(iconOpacity);
                }
            }

            if (host.vpn.textBlock) {
                host.vpn.textBlock.Text(isConnected ? s.textConnected : s.textDisconnected);
                host.vpn.textBlock.Foreground(MakeBrush(fgColor));
                host.vpn.textBlock.Opacity((s.textColorMode == L"custom" || isConnected) ? 1.0 : 0.84);
            }

            if (s.showTooltip) {
                ToolTipService::SetToolTip(host.vpn.slot, winrt::box_value(BuildTooltipText(s, st)));
            } else {
                ToolTipService::SetToolTip(host.vpn.slot, nullptr);
            }
        }

        // Media Module Refresh + Immersive Appear/Pause Animations
        if (s.enableMediaPlayer && host.media.slot) {
            const bool justAppeared = showMediaNow && !host.media.wasVisible;
            host.media.wasVisible = showMediaNow;
            host.media.slot.Visibility(showMediaNow ? Visibility::Visible : Visibility::Collapsed);

            if (justAppeared && s.animationProfile != L"off") {
                try {
                    namespace Comp = winrt::Windows::UI::Composition;
                    Comp::Visual v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(host.media.slot);
                    v.Scale({0.88f, 0.88f, 1.0f});
                    AnimateElementScaleSpring(host.media.slot, 1.0f, s.animationProfile, 0.5f, 0.5f);
                } catch (...) {}
            }

            if (showMediaNow) {
                const winrt::Windows::UI::Color mediaTitleCol = (s.mediaColorMode == L"custom")
                    ? s.mediaTextColor
                    : (isLight ? winrt::Windows::UI::Color{0xFF, 0x10, 0x12, 0x16}
                               : winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF});
                const winrt::Windows::UI::Color mediaArtistCol = (s.mediaColorMode == L"custom")
                    ? s.mediaArtistColor
                    : mediaTitleCol;
                const winrt::Windows::UI::Color mediaBtnCol = (s.mediaColorMode == L"custom")
                    ? s.mediaButtonColor
                    : mediaTitleCol;
                const winrt::Windows::UI::Color effAccent = ResolveEffectiveAccentColor(s, media, false);

                if (host.media.artBackdrop) {
                    host.media.artBackdrop.Background(MakeBrush(isLight
                        ? winrt::Windows::UI::Color{0x18, 0x00, 0x00, 0x00}
                        : winrt::Windows::UI::Color{0x1C, 0xFF, 0xFF, 0xFF}));
                }
                if (host.media.fallbackNote) {
                    host.media.fallbackNote.Fill(MakeBrush(mediaTitleCol));
                    host.media.fallbackNote.Opacity(0.65);
                }

                // Pause art shrink micro-animation (iOS Dynamic Island feel)
                const int curPlayFlag = media.isPlaying ? 1 : 0;
                if (host.media.lastPlayingState != curPlayFlag) {
                    host.media.lastPlayingState = curPlayFlag;
                    if (host.media.artBox && s.mediaShrinkArtOnPause) {
                        AnimateElementScaleSpring(
                            host.media.artBox,
                            media.isPlaying ? 1.0f : 0.87f,
                            s.animationProfile);
                    }
                }

                if (host.media.titleLine.textBlock) {
                    if (host.media.titleLine.textBlock.Text() != media.title) {
                        host.media.titleLine.textBlock.Text(media.title);
                        host.media.titleLine.offset = 0.0;
                        host.media.titleLine.forward = true;
                        host.media.titleLine.pauseTicks = 45;
                        if (host.media.titleLine.transform) host.media.titleLine.transform.X(0.0);
                    }
                    host.media.titleLine.textBlock.Foreground(MakeBrush(mediaTitleCol));
                }

                if (host.media.artistLine.textBlock) {
                    if (host.media.artistLine.textBlock.Text() != media.artist) {
                        host.media.artistLine.textBlock.Text(media.artist);
                        host.media.artistLine.offset = 0.0;
                        host.media.artistLine.forward = true;
                        host.media.artistLine.pauseTicks = 45;
                        if (host.media.artistLine.transform) host.media.artistLine.transform.X(0.0);
                    }
                    host.media.artistLine.textBlock.Foreground(MakeBrush(mediaArtistCol));
                    host.media.artistLine.textBlock.Opacity(s.mediaColorMode == L"custom" ? 1.0 : 0.72);
                    host.media.artistLine.textBlock.Visibility(
                        media.artist.empty() ? Visibility::Collapsed : Visibility::Visible);
                }

                auto btnBrush = MakeBrush(mediaBtnCol);
                auto accBrush = MakeBrush(effAccent);
                if (host.media.prevPath) host.media.prevPath.Fill(btnBrush);
                if (host.media.nextPath) host.media.nextPath.Fill(btnBrush);
                if (host.media.playPath) {
                    host.media.playPath.Fill(btnBrush);
                    host.media.playPath.Visibility(media.isPlaying ? Visibility::Collapsed : Visibility::Visible);
                }
                if (host.media.pausePath) {
                    host.media.pausePath.Fill(btnBrush);
                    host.media.pausePath.Visibility(media.isPlaying ? Visibility::Visible : Visibility::Collapsed);
                }
                if (host.media.shufflePath) {
                    host.media.shufflePath.Fill(media.shuffleEnabled ? accBrush : btnBrush);
                    host.media.shufflePath.Opacity(media.shuffleEnabled ? 1.0 : 0.45);
                }
                if (host.media.repeatAllPath && host.media.repeatOnePath) {
                    const bool repOn = (media.repeatMode != RepeatMode::Off);
                    const bool repOne = (media.repeatMode == RepeatMode::One);
                    host.media.repeatAllPath.Visibility(repOne ? Visibility::Collapsed : Visibility::Visible);
                    host.media.repeatOnePath.Visibility(repOne ? Visibility::Visible : Visibility::Collapsed);
                    auto& activeRep = repOne ? host.media.repeatOnePath : host.media.repeatAllPath;
                    activeRep.Fill(repOn ? accBrush : btnBrush);
                    activeRep.Opacity(repOn ? 1.0 : 0.45);
                }
                if (host.media.addPath && host.media.checkPath) {
                    host.media.addPath.Visibility(media.inLibrary ? Visibility::Collapsed : Visibility::Visible);
                    host.media.checkPath.Visibility(media.inLibrary ? Visibility::Visible : Visibility::Collapsed);
                    host.media.addPath.Fill(btnBrush);
                    host.media.addPath.Opacity(0.92);
                    host.media.checkPath.Fill(accBrush);
                }

                if (s.mediaShowAlbumArt && media.thumbnailHash != host.media.lastThumbHash) {
                    const double artH = static_cast<double>(s.mediaArtSize);
                    const double maxArtW = std::round(artH * 1.8);
                    if (media.thumbnailBytes && !media.thumbnailBytes->empty() &&
                        host.media.artBrush && host.media.artRect) {
                        ApplyAlbumArtToBrush(
                            host.media.artBrush, *media.thumbnailBytes, 72,
                            s.mediaAdaptiveArtWidth, artH, maxArtW,
                            host.media.artBox, host.media.artBackdrop, host.media.artRect);
                        host.media.artRect.Visibility(Visibility::Visible);
                        if (host.media.fallbackNote) host.media.fallbackNote.Visibility(Visibility::Collapsed);
                        if (host.media.artBox && s.animationProfile != L"off") {
                            try {
                                auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(host.media.artBox);
                                v.Scale({0.84f, 0.84f, 1.0f});
                                AnimateElementScaleSpring(host.media.artBox, media.isPlaying || !s.mediaShrinkArtOnPause ? 1.0f : 0.87f, s.animationProfile);
                            } catch (...) {}
                        }
                    } else {
                        if (host.media.artBox) host.media.artBox.Width(artH);
                        if (host.media.artBackdrop) host.media.artBackdrop.Width(artH);
                        if (host.media.artRect) {
                            host.media.artRect.Width(artH);
                            host.media.artRect.Visibility(Visibility::Collapsed);
                        }
                        if (host.media.artBrush) host.media.artBrush.ImageSource(nullptr);
                        if (host.media.fallbackNote) host.media.fallbackNote.Visibility(Visibility::Visible);
                    }
                    host.media.lastThumbHash = media.thumbnailHash;
                }
                UpdateMediaHoverVisual(host.media, s, host.hWnd);
            }
        }

        if (host.moduleDivider) {
            host.moduleDivider.Visibility((bothVisible && s.showModuleDivider) ? Visibility::Visible : Visibility::Collapsed);
            host.moduleDivider.Background(MakeBrush(isLight
                ? winrt::Windows::UI::Color{0x24, 0x00, 0x00, 0x00}
                : winrt::Windows::UI::Color{0x28, 0xFF, 0xFF, 0xFF}));
        }

        if (g_miniPlayerOpen.load() && host.hWnd == g_miniPlayerAnchorHwnd) {
            RefreshMiniPlayerUI(s, media);
        }

        const bool anyVisible = s.enableVpnButton || showMediaNow;
        host.islandRoot.Visibility(anyVisible ? Visibility::Visible : Visibility::Collapsed);
    } catch (...) {}
}

VpnModuleUI BuildVpnModuleUI(HWND hostHwnd, const IslandSettings& s) {
    VpnModuleUI ui;

    Grid slot;
    slot.VerticalAlignment(VerticalAlignment::Stretch);

    ui.capsuleBox = CreateSurfaceBox();

    const winrt::Windows::UI::Color transparentColor{0x00, 0xFF, 0xFF, 0xFF};
    const double islandH = static_cast<double>(s.islandHeight);
    const double cr = static_cast<double>(s.islandCornerRadius);

    double btnPadX = 10.0;
    double iconSz = 14.5;
    double forcedMinWidth = 0.0;
    double forcedExactWidth = 0.0;

    if (s.vpnButtonSize == L"square") {
        iconSz = 15.5;
        forcedMinWidth = islandH;
        if (!s.showText && !s.showStatusDot) {
            forcedExactWidth = islandH;
            btnPadX = 0.0;
        } else {
            btnPadX = 8.0;
        }
    } else if (s.vpnButtonSize == L"compact") {
        btnPadX = 7.0;
        iconSz = 13.5;
    } else if (s.vpnButtonSize == L"wide") {
        btnPadX = 14.0;
        iconSz = 15.0;
    } else {
        btnPadX = 10.0;
        iconSz = 14.0;
    }

    Border buttonPill;
    buttonPill.CornerRadius({cr, cr, cr, cr});
    buttonPill.Background(MakeBrush(transparentColor));
    buttonPill.BorderThickness({0, 0, 0, 0}); // Zero inner border -> never conflicts with outer capsule border!
    buttonPill.Padding({btnPadX, 0, btnPadX, 0});
    if (forcedExactWidth > 0.0) {
        buttonPill.Width(forcedExactWidth);
    } else if (forcedMinWidth > 0.0) {
        buttonPill.MinWidth(forcedMinWidth);
    }
    buttonPill.VerticalAlignment(VerticalAlignment::Stretch);
    buttonPill.HorizontalAlignment(HorizontalAlignment::Stretch);
    try {
        BrushTransition bt;
        bt.Duration(winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(110)));
        buttonPill.BackgroundTransition(bt);
    } catch (...) {}

    Grid contentHost;
    contentHost.VerticalAlignment(VerticalAlignment::Center);
    contentHost.HorizontalAlignment(HorizontalAlignment::Center);

    constexpr double kDotSize = 7.0;
    constexpr double kDotGap  = 6.0;
    const auto fw = GetConfiguredFontWeight(s.fontWeight);

    auto populateRow = [&](StackPanel const& targetRow, const std::wstring* sampleText, bool isSpacer) {
        targetRow.Orientation(Orientation::Horizontal);
        targetRow.VerticalAlignment(VerticalAlignment::Center);
        targetRow.HorizontalAlignment(HorizontalAlignment::Center);
        targetRow.Spacing(0);

        auto appendDot = [&]() {
            if (!s.showStatusDot) return;
            winrt::Windows::UI::Xaml::Shapes::Ellipse dot;
            dot.Width(kDotSize);
            dot.Height(kDotSize);
            dot.VerticalAlignment(VerticalAlignment::Center);
            if (s.showText) {
                dot.Margin(s.dotPosition == L"left" ? Thickness{0, 0, kDotGap, 0} : Thickness{kDotGap, 0, 0, 0});
            } else if (s.showIcon) {
                dot.Margin({kDotGap, 0, 0, 0});
            }
            targetRow.Children().Append(dot);
            if (!isSpacer) ui.statusDot = dot;
        };

        if (s.showIcon) {
            const Thickness iconMargin = s.showText ? Thickness{0, 0, 6.0, 0} : Thickness{0, 0, 0, 0};
            if (isSpacer) {
                Border iconSpacer;
                iconSpacer.Width(iconSz);
                iconSpacer.Height(iconSz);
                iconSpacer.VerticalAlignment(VerticalAlignment::Center);
                iconSpacer.Margin(iconMargin);
                targetRow.Children().Append(iconSpacer);
            } else {
                Grid iconHost;
                iconHost.Width(iconSz);
                iconHost.Height(iconSz);
                iconHost.VerticalAlignment(VerticalAlignment::Center);
                iconHost.HorizontalAlignment(HorizontalAlignment::Center);
                iconHost.Margin(iconMargin);

                auto onPath = CreateSvgIconPath(GetSvgIconPathData(s.iconConnected), iconSz);
                if (onPath) {
                    iconHost.Children().Append(onPath);
                    ui.iconPathConnected = onPath;
                }

                const std::wstring effectiveOff = (s.iconDisconnected == L"same")
                    ? s.iconConnected : s.iconDisconnected;
                if (effectiveOff != s.iconConnected) {
                    auto offPath = CreateSvgIconPath(GetSvgIconPathData(effectiveOff), iconSz);
                    if (offPath) {
                        offPath.Visibility(Visibility::Collapsed);
                        iconHost.Children().Append(offPath);
                        ui.iconPathDisconnected = offPath;
                    }
                }
                targetRow.Children().Append(iconHost);
            }
        }

        if (s.dotPosition == L"left") appendDot();

        if (s.showText) {
            TextBlock label;
            label.FontFamily(FontFamily(L"Segoe UI Variable Display"));
            label.FontSize(static_cast<double>(s.fontSize));
            label.FontWeight(fw);
            label.TextLineBounds(TextLineBounds::Tight);
            label.VerticalAlignment(VerticalAlignment::Center);
            label.HorizontalAlignment(HorizontalAlignment::Left);
            if (sampleText) label.Text(*sampleText);
            targetRow.Children().Append(label);
            if (!isSpacer) ui.textBlock = label;
        }

        if (s.dotPosition != L"left") appendDot();
    };

    if (s.showText) {
        for (const auto& txt : {s.textConnected, s.textDisconnected}) {
            StackPanel spacerRow;
            spacerRow.Opacity(0.0);
            spacerRow.IsHitTestVisible(false);
            populateRow(spacerRow, &txt, true);
            contentHost.Children().Append(spacerRow);
        }
    }

    StackPanel row;
    populateRow(row, nullptr, false);
    contentHost.Children().Append(row);

    buttonPill.Child(contentHost);
    ui.capsuleBox.contentSlot.Child(buttonPill);
    slot.Children().Append(ui.capsuleBox.outerFrame);

    const bool enableContextMenu = s.enableContextMenu;
    winrt::weak_ref<Border> weakPill = winrt::make_weak(buttonPill);

    slot.PointerEntered([hostHwnd, weakPill](auto const& sender, auto const&) {
        if (g_unloading.load()) return;
        if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
            h->vpn.isHovered = true;
            if (h->media.isHovered || h->media.isPressed) {
                h->media.isHovered = false;
                h->media.isPressed = false;
                UpdateMediaHoverVisual(h->media, GetSettingsSnapshot(), hostHwnd);
            }
        }
        if (auto pill = weakPill.get()) {
            const bool light = IsSystemLightTheme();
            pill.Background(MakeBrush(light
                ? winrt::Windows::UI::Color{0x52, 0xFF, 0xFF, 0xFF}
                : winrt::Windows::UI::Color{0x16, 0xFF, 0xFF, 0xFF}));
        }
        if (auto el = sender.template try_as<UIElement>()) {
            AnimateElementScaleSpring(el, 1.03f, GetSettingsSnapshot().animationProfile);
        }
    });

    slot.PointerExited([hostHwnd, weakPill, transparentColor](auto const& sender, auto const&) {
        if (g_unloading.load()) return;
        if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
            h->vpn.isHovered = false;
        }
        if (auto pill = weakPill.get()) pill.Background(MakeBrush(transparentColor));
        if (auto el = sender.template try_as<UIElement>()) {
            AnimateElementScaleSpring(el, 1.0f, GetSettingsSnapshot().animationProfile);
        }
    });

    slot.PointerCanceled([hostHwnd, weakPill, transparentColor](auto const& sender, auto const&) {
        if (g_unloading.load()) return;
        if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
            h->vpn.isHovered = false;
        }
        if (auto pill = weakPill.get()) pill.Background(MakeBrush(transparentColor));
        if (auto el = sender.template try_as<UIElement>()) {
            AnimateElementScaleSpring(el, 1.0f, GetSettingsSnapshot().animationProfile);
        }
    });

    slot.PointerPressed([weakPill, enableContextMenu](auto const& sender, Input::PointerRoutedEventArgs const& e) {
        if (g_unloading.load()) return;
        const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
        const bool allowRight = enableContextMenu && (kind == winrt::Windows::UI::Input::PointerUpdateKind::RightButtonPressed);
        const bool allowLeft = (kind == winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonPressed ||
                                kind == winrt::Windows::UI::Input::PointerUpdateKind::Other);
        if (!allowLeft && !allowRight) return;

        if (auto el = sender.template try_as<UIElement>()) {
            el.CapturePointer(e.Pointer());
            if (allowLeft) AnimateElementScaleSpring(el, 0.92f, GetSettingsSnapshot().animationProfile);
        }
        if (auto pill = weakPill.get()) {
            const bool light = IsSystemLightTheme();
            pill.Background(MakeBrush(light
                ? winrt::Windows::UI::Color{0x32, 0xFF, 0xFF, 0xFF}
                : winrt::Windows::UI::Color{0x0C, 0xFF, 0xFF, 0xFF}));
        }
        e.Handled(true);
    });

    slot.PointerReleased([weakPill, enableContextMenu](auto const& sender, Input::PointerRoutedEventArgs const& e) {
        if (g_unloading.load()) return;
        const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
        const bool isRight = (kind == winrt::Windows::UI::Input::PointerUpdateKind::RightButtonReleased);
        const bool isLeft = (kind == winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonReleased ||
                             kind == winrt::Windows::UI::Input::PointerUpdateKind::Other);
        if (isRight && !enableContextMenu) return;

        bool inside = false;
        if (auto el = sender.template try_as<UIElement>()) {
            el.ReleasePointerCapture(e.Pointer());
            const auto pos = e.GetCurrentPoint(el).Position();
            const auto sz = el.RenderSize();
            inside = (pos.X >= 0 && pos.X <= sz.Width && pos.Y >= 0 && pos.Y <= sz.Height);
            AnimateElementScaleSpring(el, inside ? 1.03f : 1.0f, GetSettingsSnapshot().animationProfile);
        }
        if (!isLeft && !isRight) return;

        if (auto pill = weakPill.get()) {
            const bool light = IsSystemLightTheme();
            pill.Background(MakeBrush(inside
                ? (light ? winrt::Windows::UI::Color{0x52, 0xFF, 0xFF, 0xFF}
                         : winrt::Windows::UI::Color{0x16, 0xFF, 0xFF, 0xFF})
                : winrt::Windows::UI::Color{0x00, 0xFF, 0xFF, 0xFF}));
        }

        if (inside) {
            if (isLeft) RequestVpnToggle();
            else if (isRight && enableContextMenu) {
                if (auto fe = sender.template try_as<FrameworkElement>()) ShowVpnContextMenu(fe);
            }
        }
        e.Handled(true);
    });

    ui.slot = slot;
    ui.buttonPill = buttonPill;
    return ui;
}

std::vector<std::wstring> ParseMediaButtonOrder(const std::wstring& raw) {
    static const std::wstring kDefaultOrder[] = {
        L"shuffle", L"prev", L"play", L"next", L"repeat", L"like"
    };
    std::vector<std::wstring> order;
    auto pushUnique = [&order](const std::wstring& key) {
        if (std::find(order.begin(), order.end(), key) == order.end()) order.push_back(key);
    };

    size_t i = 0;
    while (i < raw.size()) {
        while (i < raw.size() &&
               (raw[i] == L',' || raw[i] == L';' || raw[i] == L'|' ||
                raw[i] == L'+' || raw[i] == L'-' || iswspace(raw[i]))) ++i;
        if (i >= raw.size()) break;
        size_t start = i;
        while (i < raw.size() &&
               raw[i] != L',' && raw[i] != L';' && raw[i] != L'|' &&
               raw[i] != L'+' && raw[i] != L'-' && !iswspace(raw[i])) ++i;
        std::wstring tok = ToLower(raw.substr(start, i - start));
        if (tok == L"prev" || tok == L"previous") pushUnique(L"prev");
        else if (tok == L"play" || tok == L"pause" || tok == L"playpause" || tok == L"toggle") pushUnique(L"play");
        else if (tok == L"next") pushUnique(L"next");
        else if (tok == L"shuffle") pushUnique(L"shuffle");
        else if (tok == L"repeat") pushUnique(L"repeat");
        else if (tok == L"like" || tok == L"add" || tok == L"library" || tok == L"vk") pushUnique(L"like");
        else if (tok == L"playback") {
            pushUnique(L"prev"); pushUnique(L"play"); pushUnique(L"next");
        }
    }
    for (const auto& defKey : kDefaultOrder) pushUnique(defKey);
    return order;
}

MediaModuleUI BuildMediaModuleUI(HWND hostHwnd, const IslandSettings& s) {
    MediaModuleUI ui;

    Grid slot;
    slot.VerticalAlignment(VerticalAlignment::Stretch);
    slot.Visibility(Visibility::Collapsed);
    slot.Background(MakeBrush({0x00, 0xFF, 0xFF, 0xFF}));

    ui.capsuleBox = CreateSurfaceBox();

    const double outerCr = static_cast<double>(s.islandCornerRadius);
    const double innerCr = IsIslandBackgroundVisible(s) ? std::max(4.0, outerCr - 2.0) : 6.0;
    const double padL = static_cast<double>(s.mediaPadLeft);
    const double padR = static_cast<double>(s.mediaPadSync ? s.mediaPadLeft : s.mediaPadRight);

    Border hoverPlate;
    hoverPlate.CornerRadius({innerCr, innerCr, innerCr, innerCr});
    hoverPlate.Background(MakeBrush({0x00, 0xFF, 0xFF, 0xFF}));
    hoverPlate.BorderThickness({1, 1, 1, 1});
    hoverPlate.BorderBrush(MakeBrush({0x00, 0xFF, 0xFF, 0xFF}));
    hoverPlate.Padding({padL, 0.0, padR, 0.0});
    hoverPlate.VerticalAlignment(VerticalAlignment::Stretch);
    try {
        BrushTransition bt;
        bt.Duration(winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(100)));
        hoverPlate.BackgroundTransition(bt);
    } catch (...) {}

    Grid moduleLayers;
    moduleLayers.VerticalAlignment(VerticalAlignment::Stretch);

    if (s.visTaskbarEnabled && s.visTaskbarPlacement == L"background" && s.visTaskbarBgScope != L"text") {
        ui.taskbarVis = BuildVisualizerWidget(s, s.visTaskbarStyle, 0.0, 0.0, true);
        if (ui.taskbarVis.root) {
            moduleLayers.Children().Append(ui.taskbarVis.root);
        }
    }

    StackPanel row;
    row.Orientation(Orientation::Horizontal);
    row.VerticalAlignment(VerticalAlignment::Center);
    row.Spacing(0.0); // Manual spacing so hover-reveal drawer has 0px footprint when collapsed!

    const double elemGap = static_cast<double>(s.mediaElementSpacing);

    // Build Transport Controls Drawer (supports Always / Hover-Reveal / Hidden & Left / Right side!)
    StackPanel controlsRow;
    controlsRow.Orientation(Orientation::Horizontal);
    controlsRow.VerticalAlignment(VerticalAlignment::Center);
    constexpr double kBtnGap = 2.0;
    controlsRow.Spacing(kBtnGap);

    constexpr double kBtnSz = 26.0;
    constexpr double kIconSz = 12.0;

    if (s.mediaControlsReveal != L"hidden") {
        for (const auto& btnKey : ParseMediaButtonOrder(s.mediaButtonOrder)) {
            if (btnKey == L"shuffle" && s.mediaShowShuffleBtn) {
                ui.shufflePath = CreateSvgIconPath(kSvgMediaShuffle, kIconSz);
                ui.shuffleBtn = MakeTransportButton(kBtnSz, 6.0, false, ui.shufflePath, nullptr, MediaCommand::ToggleShuffle);
                controlsRow.Children().Append(ui.shuffleBtn);
            } else if (btnKey == L"prev" && s.mediaShowPlaybackBtns) {
                ui.prevPath = CreateSvgIconPath(kSvgMediaPrev, kIconSz);
                ui.prevBtn = MakeTransportButton(kBtnSz, 6.0, false, ui.prevPath, nullptr, MediaCommand::Prev);
                controlsRow.Children().Append(ui.prevBtn);
            } else if (btnKey == L"play" && s.mediaShowPlaybackBtns) {
                ui.playPath = CreateSvgIconPath(kSvgMediaPlay, kIconSz + 1.0);
                ui.pausePath = CreateSvgIconPath(kSvgMediaPause, kIconSz + 1.0);
                if (ui.pausePath) ui.pausePath.Visibility(Visibility::Collapsed);
                ui.playPauseBtn = MakeTransportButton(kBtnSz, 6.0, false, ui.playPath, ui.pausePath, MediaCommand::PlayPause);
                controlsRow.Children().Append(ui.playPauseBtn);
            } else if (btnKey == L"next" && s.mediaShowPlaybackBtns) {
                ui.nextPath = CreateSvgIconPath(kSvgMediaNext, kIconSz);
                ui.nextBtn = MakeTransportButton(kBtnSz, 6.0, false, ui.nextPath, nullptr, MediaCommand::Next);
                controlsRow.Children().Append(ui.nextBtn);
            } else if (btnKey == L"repeat" && s.mediaShowRepeatBtn) {
                ui.repeatAllPath = CreateSvgIconPath(kSvgMediaRepeat, kIconSz);
                ui.repeatOnePath = CreateSvgIconPath(kSvgMediaRepeatOne, kIconSz);
                if (ui.repeatOnePath) ui.repeatOnePath.Visibility(Visibility::Collapsed);
                ui.repeatBtn = MakeTransportButton(kBtnSz, 6.0, false, ui.repeatAllPath, ui.repeatOnePath, MediaCommand::CycleRepeat);
                controlsRow.Children().Append(ui.repeatBtn);
            } else if (btnKey == L"like" && s.mediaShowLikeBtn) {
                ui.addPath = CreateSvgIconPath(kSvgMediaAddBold, 12.0);
                ui.checkPath = CreateSvgIconPath(kSvgMediaCheckBold, 12.0);
                if (ui.checkPath) ui.checkPath.Visibility(Visibility::Collapsed);
                ui.likeBtn = MakeTransportButton(kBtnSz, 6.0, false, ui.addPath, ui.checkPath, MediaCommand::ToggleLike);
                controlsRow.Children().Append(ui.likeBtn);
            }
        }
    }

    const int btnCount = static_cast<int>(controlsRow.Children().Size());
    const bool hasClickInfo = s.mediaShowAlbumArt || s.mediaShowTitle || s.mediaShowArtist ||
                              (s.visTaskbarEnabled && s.visTaskbarPlacement == L"inline");

    if (btnCount > 0) {
        // Extra 4px horizontal breathing room (2px left + 2px right) prevents hover scale clipping!
        controlsRow.Margin({2.0, 0.0, 2.0, 0.0});
        const double fullW = btnCount * kBtnSz + (btnCount - 1) * kBtnGap + 4.0;
        ui.controlsFullWidth = fullW;

        Grid drawer;
        drawer.VerticalAlignment(VerticalAlignment::Center);
        try {
            RectangleGeometry clipGeom;
            drawer.Clip(clipGeom);
            drawer.SizeChanged([clipGeom](auto const&, SizeChangedEventArgs const& e) {
                try {
                    const auto sz = e.NewSize();
                    clipGeom.Rect({0.0f, -4.0f, sz.Width, sz.Height + 8.0f});
                } catch (...) {}
            });
        } catch (...) {}

        TranslateTransform slideTx;
        controlsRow.RenderTransform(slideTx);
        drawer.Children().Append(controlsRow);

        const bool isHoverMode = (s.mediaControlsReveal == L"hover") && hasClickInfo;
        ui.drawerProgress = isHoverMode ? 0.0 : 1.0;
        ui.drawerVelocity = 0.0;
        drawer.Width(isHoverMode ? 0.0 : fullW);
        drawer.Opacity(isHoverMode ? 0.0 : 1.0);
        if (!isHoverMode && hasClickInfo) {
            drawer.Margin(s.mediaControlsSide == L"left"
                ? Thickness{0, 0, elemGap, 0}
                : Thickness{elemGap, 0, 0, 0});
        }

        ui.controlsDrawer = drawer;
        ui.controlsSlideTransform = slideTx;
    }

    if (ui.controlsDrawer && s.mediaControlsSide == L"left") {
        row.Children().Append(ui.controlsDrawer);
    }

    if (hasClickInfo) {
        Grid clickArea;
        clickArea.VerticalAlignment(VerticalAlignment::Center);
        clickArea.Background(MakeBrush({0x00, 0xFF, 0xFF, 0xFF}));

        StackPanel infoRow;
        infoRow.Orientation(Orientation::Horizontal);
        infoRow.VerticalAlignment(VerticalAlignment::Center);
        infoRow.Spacing(elemGap);

        if (s.mediaShowAlbumArt) {
            const double artH = static_cast<double>(s.mediaArtSize);
            const double artCr = static_cast<double>(s.mediaArtRadius);

            Grid artBox;
            artBox.Width(artH);
            artBox.Height(artH);
            artBox.VerticalAlignment(VerticalAlignment::Center);

            if (s.visTaskbarEnabled && s.visTaskbarPlacement == L"art_glow") {
                ui.taskbarVis = BuildVisualizerWidget(s, L"beat_glow", artH + 10.0, artH + 10.0, false, true);
                if (ui.taskbarVis.root) {
                    ui.taskbarVis.root.Margin({-5, -5, -5, -5});
                    artBox.Children().Append(ui.taskbarVis.root);
                }
            }

            Border artBackdrop;
            artBackdrop.Width(artH);
            artBackdrop.Height(artH);
            artBackdrop.CornerRadius({artCr, artCr, artCr, artCr});
            auto fallbackNote = CreateSvgIconPath(kSvgMediaNote, std::max(10.0, artH * 0.44));
            if (fallbackNote) {
                artBackdrop.Child(fallbackNote);
                ui.fallbackNote = fallbackNote;
            }
            artBox.Children().Append(artBackdrop);
            ui.artBackdrop = artBackdrop;

            winrt::Windows::UI::Xaml::Shapes::Rectangle artRect;
            artRect.Width(artH);
            artRect.Height(artH);
            artRect.RadiusX(artCr);
            artRect.RadiusY(artCr);
            artRect.Visibility(Visibility::Collapsed);

            ImageBrush artBrush;
            artBrush.Stretch(Stretch::UniformToFill);
            artRect.Fill(artBrush);
            artBox.Children().Append(artRect);
            ui.artRect = artRect;
            ui.artBrush = artBrush;

            if (s.mediaArtClickAction == L"play_pause") {
                artBox.PointerPressed([](auto const& sender, Input::PointerRoutedEventArgs const& e) {
                    if (g_unloading.load()) return;
                    const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
                    if (kind != winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonPressed &&
                        kind != winrt::Windows::UI::Input::PointerUpdateKind::Other) return;
                    if (auto el = sender.template try_as<UIElement>()) {
                        el.CapturePointer(e.Pointer());
                        AnimateElementScaleSpring(el, 0.88f, GetSettingsSnapshot().animationProfile);
                    }
                    e.Handled(true);
                });
                artBox.PointerReleased([](auto const& sender, Input::PointerRoutedEventArgs const& e) {
                    if (g_unloading.load()) return;
                    const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
                    if (kind != winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonReleased &&
                        kind != winrt::Windows::UI::Input::PointerUpdateKind::Other) return;
                    bool inside = false;
                    if (auto el = sender.template try_as<UIElement>()) {
                        el.ReleasePointerCapture(e.Pointer());
                        const auto pos = e.GetCurrentPoint(el).Position();
                        const auto sz = el.RenderSize();
                        inside = (pos.X >= 0 && pos.X <= sz.Width && pos.Y >= 0 && pos.Y <= sz.Height);
                        AnimateElementScaleSpring(el, 1.0f, GetSettingsSnapshot().animationProfile);
                    }
                    if (inside) {
                        RequestMediaCommand(MediaCommand::PlayPause);
                    }
                    e.Handled(true);
                });
            }

            infoRow.Children().Append(artBox);
            ui.artBox = artBox;
        }

        if (s.mediaShowTitle || s.mediaShowArtist) {
            const double textW = static_cast<double>(s.mediaTextWidth);
            StackPanel textCol;
            textCol.Width(textW);
            textCol.VerticalAlignment(VerticalAlignment::Center);
            textCol.HorizontalAlignment(HorizontalAlignment::Left);
            textCol.Spacing(0);

            auto makeTextLine = [&](double fontSize,
                                    winrt::Windows::UI::Text::FontWeight fw,
                                    Thickness outerMargin,
                                    bool marquee) -> MarqueeLine {
                MarqueeLine line;
                line.enabled = marquee;
                line.viewWidth = textW;
                line.pauseTicks = 45;

                TextBlock tb;
                tb.FontFamily(FontFamily(L"Segoe UI Variable Display"));
                tb.FontSize(fontSize);
                tb.FontWeight(fw);
                tb.TextWrapping(TextWrapping::NoWrap);
                tb.VerticalAlignment(VerticalAlignment::Center);
                tb.HorizontalAlignment(HorizontalAlignment::Left);
                line.textBlock = tb;

                if (marquee) {
                    TranslateTransform tt;
                    tb.RenderTransform(tt);
                    line.transform = tt;

                    Grid clipBox;
                    clipBox.Width(textW);
                    clipBox.Margin(outerMargin);
                    clipBox.HorizontalAlignment(HorizontalAlignment::Left);
                    clipBox.VerticalAlignment(VerticalAlignment::Center);
                    try {
                        RectangleGeometry clipGeom;
                        clipBox.Clip(clipGeom);
                        clipBox.SizeChanged([clipGeom](winrt::Windows::Foundation::IInspectable const&, SizeChangedEventArgs const& e) {
                            try {
                                const auto sz = e.NewSize();
                                clipGeom.Rect({0.0f, -2.0f, sz.Width, sz.Height + 4.0f});
                            } catch (...) {}
                        });
                    } catch (...) {}

                    StackPanel track;
                    track.Orientation(Orientation::Horizontal);
                    track.HorizontalAlignment(HorizontalAlignment::Left);
                    track.VerticalAlignment(VerticalAlignment::Center);
                    track.Children().Append(tb);
                    clipBox.Children().Append(track);
                    textCol.Children().Append(clipBox);
                } else {
                    tb.Margin(outerMargin);
                    tb.TextTrimming(TextTrimming::CharacterEllipsis);
                    textCol.Children().Append(tb);
                }
                return line;
            };

            if (s.mediaShowTitle) {
                ui.titleLine = makeTextLine(
                    static_cast<double>(s.mediaTitleFontSize),
                    winrt::Windows::UI::Text::FontWeights::SemiBold(),
                    {0, 0, 0, 0},
                    s.mediaTitleMarquee);
            }
            if (s.mediaShowArtist) {
                const double topGap = s.mediaShowTitle ? 1.0 : 0.0;
                ui.artistLine = makeTextLine(
                    static_cast<double>(s.mediaArtistFontSize),
                    winrt::Windows::UI::Text::FontWeights::Normal(),
                    {0, topGap, 0, 0},
                    s.mediaArtistMarquee);
                if (ui.artistLine.textBlock) {
                    ui.artistLine.textBlock.Opacity(s.mediaColorMode == L"custom" ? 1.0 : 0.72);
                }
            }
            if (s.visTaskbarEnabled && s.visTaskbarPlacement == L"background" && s.visTaskbarBgScope == L"text") {
                Grid textBgWrap;
                textBgWrap.Width(textW);
                textBgWrap.VerticalAlignment(VerticalAlignment::Stretch);
                ui.taskbarVis = BuildVisualizerWidget(s, s.visTaskbarStyle, 0.0, 0.0, true);
                if (ui.taskbarVis.root) textBgWrap.Children().Append(ui.taskbarVis.root);
                textBgWrap.Children().Append(textCol);
                infoRow.Children().Append(textBgWrap);
            } else {
                infoRow.Children().Append(textCol);
            }
        }

        if (s.visTaskbarEnabled && s.visTaskbarPlacement == L"inline") {
            const double visH = std::max(14.0, static_cast<double>(s.islandHeight) - 16.0);
            ui.taskbarVis = BuildVisualizerWidget(s, s.visTaskbarStyle, static_cast<double>(s.visTaskbarWidth), visH, false, true);
            if (ui.taskbarVis.root) {
                infoRow.Children().Append(ui.taskbarVis.root);
            }
        }

        clickArea.Children().Append(infoRow);

        if (s.mediaEnableMiniPlayer) {
            clickArea.PointerPressed([hostHwnd](auto const& sender, Input::PointerRoutedEventArgs const& e) {
                if (g_unloading.load()) return;
                const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
                if (kind != winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonPressed &&
                    kind != winrt::Windows::UI::Input::PointerUpdateKind::Other) return;
                if (auto el = sender.template try_as<UIElement>()) {
                    el.CapturePointer(e.Pointer());
                }
                if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
                    h->media.isPressed = true;
                    UpdateMediaHoverVisual(h->media, GetSettingsSnapshot(), hostHwnd);
                }
                e.Handled(true);
            });

            winrt::weak_ref<Grid> weakTarget = winrt::make_weak(slot);
            clickArea.PointerReleased([hostHwnd, weakTarget](auto const& sender, Input::PointerRoutedEventArgs const& e) {
                if (g_unloading.load()) return;
                const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
                if (kind != winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonReleased &&
                    kind != winrt::Windows::UI::Input::PointerUpdateKind::Other) return;

                bool inside = false;
                if (auto el = sender.template try_as<UIElement>()) {
                    el.ReleasePointerCapture(e.Pointer());
                    const auto pos = e.GetCurrentPoint(el).Position();
                    const auto sz = el.RenderSize();
                    inside = (pos.X >= 0 && pos.X <= sz.Width && pos.Y >= 0 && pos.Y <= sz.Height);
                }
                if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
                    h->media.isPressed = false;
                    UpdateMediaHoverVisual(h->media, GetSettingsSnapshot(), hostHwnd);
                }
                if (inside) {
                    if (auto targetSlot = weakTarget.get()) {
                        ShowMiniPlayerFlyout(hostHwnd, targetSlot);
                    }
                }
                e.Handled(true);
            });

            clickArea.PointerCaptureLost([hostHwnd](auto const&, auto const&) {
                if (g_unloading.load()) return;
                if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
                    h->media.isPressed = false;
                    UpdateMediaHoverVisual(h->media, GetSettingsSnapshot(), hostHwnd);
                }
            });
        }

        row.Children().Append(clickArea);
    }

    if (ui.controlsDrawer && s.mediaControlsSide != L"left") {
        row.Children().Append(ui.controlsDrawer);
    }

    // Unified 22ms timer for Marquee + Hover-Reveal Spring Drawer + Taskbar Audio Visualizer
    const bool needMarquee = (s.mediaShowTitle && s.mediaTitleMarquee) || (s.mediaShowArtist && s.mediaArtistMarquee);
    const bool needHoverDrawer = (ui.controlsDrawer != nullptr) && (s.mediaControlsReveal == L"hover") && hasClickInfo;
    const bool needVis = s.visTaskbarEnabled && (ui.taskbarVis.root != nullptr);

    if (needMarquee || needHoverDrawer || needVis) {
        try {
            DispatcherTimer timer;
            timer.Interval(winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(20)));
            winrt::weak_ref<Grid> weakSlot = winrt::make_weak(slot);
            ui.animTickToken = timer.Tick([hostHwnd, weakSlot, needMarquee, needHoverDrawer, needVis](auto const&, auto const&) {
                if (g_unloading.load() || !weakSlot.get()) return;
                IslandHost* h = FindHostByHwnd(hostHwnd);
                if (!h || h->media.slot.Visibility() != Visibility::Visible) return;

                const IslandSettings curS = GetSettingsSnapshot();

                // 1. Hover-Reveal Spring Drawer (with configurable hover delay + VPN transition latch!)
                if (needHoverDrawer && h->media.controlsDrawer) {
                    const bool flyoutHere = g_miniPlayerOpen.load() && (hostHwnd == g_miniPlayerAnchorHwnd);
                    const ULONGLONG nowTick = GetTickCount64();
                    if (h->media.isHovered) {
                        if (nowTick - h->media.hoverEnteredTick >= static_cast<ULONGLONG>(std::max(0, curS.mediaHoverDelayMs))) {
                            h->media.hoverLatched = true;
                        }
                    } else if (!h->vpn.isHovered && !flyoutHere) {
                        h->media.hoverLatched = false;
                    }
                    const double target = (h->media.hoverLatched || flyoutHere) ? 1.0 : 0.0;
                    double& pos = h->media.drawerProgress;
                    double& vel = h->media.drawerVelocity;

                    if (std::abs(target - pos) > 0.0015 || std::abs(vel) > 0.0015) {
                        if (curS.animationProfile == L"off") {
                            pos = target;
                            vel = 0.0;
                        } else {
                            const double dt = 0.020;
                            const double stiffness = (curS.animationProfile == L"snappy") ? 460.0
                                                   : (curS.animationProfile == L"immersive_spring") ? 310.0 : 340.0;
                            const double damping = (curS.animationProfile == L"immersive_spring") ? 24.5 : 34.0;
                            const double force = (target - pos) * stiffness - vel * damping;
                            vel += force * dt;
                            pos += vel * dt;
                            if (pos < 0.0 && target == 0.0) { pos = 0.0; vel = 0.0; }
                        }

                        const double clampedW = std::max(0.0, h->media.controlsFullWidth * pos);
                        const double clampedOp = std::clamp((pos - 0.12) / 0.88, 0.0, 1.0);
                        const double gap = static_cast<double>(curS.mediaElementSpacing) * std::clamp(pos, 0.0, 1.0);

                        h->media.controlsDrawer.Width(clampedW);
                        h->media.controlsDrawer.Opacity(clampedOp);
                        h->media.controlsDrawer.Margin(curS.mediaControlsSide == L"left"
                            ? Thickness{0, 0, gap, 0}
                            : Thickness{gap, 0, 0, 0});
                        if (h->media.controlsSlideTransform) {
                            const double slidePx = (1.0 - std::clamp(pos, 0.0, 1.15)) * (curS.mediaControlsSide == L"left" ? -10.0 : 10.0);
                            h->media.controlsSlideTransform.X(slidePx);
                        }
                    }
                }

                // 2. Smooth Marquee
                if (needMarquee) {
                    auto stepMarquee = [](MarqueeLine& line) {
                        if (!line.enabled || !line.textBlock || !line.transform) return;
                        if (line.textBlock.Visibility() != Visibility::Visible) return;
                        double fullW = line.textBlock.ActualWidth();
                        if (fullW < 1.0) fullW = line.textBlock.DesiredSize().Width;
                        const double overflow = fullW - line.viewWidth;
                        if (overflow <= 2.0) {
                            if (line.offset != 0.0) {
                                line.offset = 0.0;
                                line.forward = true;
                                line.pauseTicks = 55;
                                line.transform.X(0.0);
                            }
                            return;
                        }
                        if (line.pauseTicks > 0) { --line.pauseTicks; return; }
                        constexpr double kSpeedPx = 0.55;
                        if (line.forward) {
                            line.offset += kSpeedPx;
                            if (line.offset >= overflow) { line.offset = overflow; line.forward = false; line.pauseTicks = 55; }
                        } else {
                            line.offset -= kSpeedPx;
                            if (line.offset <= 0.0) { line.offset = 0.0; line.forward = true; line.pauseTicks = 55; }
                        }
                        line.transform.X(-line.offset);
                    };
                    stepMarquee(h->media.titleLine);
                    stepMarquee(h->media.artistLine);
                }

                // 3. Taskbar Audio Visualizer
                if (needVis && h->media.taskbarVis.root) {
                    const bool light = IsSystemLightTheme();
                    const winrt::Windows::UI::Color txtCol = (curS.mediaColorMode == L"custom")
                        ? curS.mediaTextColor
                        : (light ? winrt::Windows::UI::Color{0xFF, 0x10, 0x12, 0x16}
                                 : winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF});
                    UpdateVisualizerWidget(h->media.taskbarVis, curS, GetMediaSnapshot(), GetVisualizerSnapshot(), txtCol);
                }
            });
            timer.Start();
            ui.animTimer = timer;
        } catch (...) {}
    }

    if (s.mediaEnableCtxMenu) {
        slot.PointerPressed([](auto const& sender, Input::PointerRoutedEventArgs const& e) {
            if (g_unloading.load()) return;
            if (e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind() !=
                winrt::Windows::UI::Input::PointerUpdateKind::RightButtonPressed) return;
            if (auto el = sender.template try_as<UIElement>()) el.CapturePointer(e.Pointer());
            e.Handled(true);
        });

        slot.PointerReleased([](auto const& sender, Input::PointerRoutedEventArgs const& e) {
            if (g_unloading.load()) return;
            if (e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind() !=
                winrt::Windows::UI::Input::PointerUpdateKind::RightButtonReleased) return;
            bool inside = false;
            if (auto el = sender.template try_as<UIElement>()) {
                el.ReleasePointerCapture(e.Pointer());
                const auto pos = e.GetCurrentPoint(el).Position();
                const auto sz = el.RenderSize();
                inside = (pos.X >= 0 && pos.X <= sz.Width && pos.Y >= 0 && pos.Y <= sz.Height);
            }
            if (inside) {
                if (auto fe = sender.template try_as<FrameworkElement>()) ShowMediaContextMenu(fe);
            }
            e.Handled(true);
        });
    }

    if (s.mediaWheelAction != L"none") {
        const std::wstring wheelAction = s.mediaWheelAction;
        slot.PointerWheelChanged([wheelAction](winrt::Windows::Foundation::IInspectable const&, Input::PointerRoutedEventArgs const& e) {
            if (g_unloading.load()) return;
            const int delta = e.GetCurrentPoint(nullptr).Properties().MouseWheelDelta();
            if (delta == 0) return;
            if (wheelAction == L"track") {
                RequestMediaCommand(delta > 0 ? MediaCommand::Next : MediaCommand::Prev);
                e.Handled(true);
            } else if (wheelAction == L"session") {
                RequestMediaCommand(MediaCommand::SwitchNextSession);
                e.Handled(true);
            }
        });
    }

    slot.PointerEntered([hostHwnd](auto const&, auto const&) {
        if (g_unloading.load()) return;
        if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
            if (!h->media.isHovered) {
                h->media.hoverEnteredTick = GetTickCount64();
            }
            h->media.isHovered = true;
            UpdateMediaHoverVisual(h->media, GetSettingsSnapshot(), hostHwnd);
        }
    });

    slot.PointerExited([hostHwnd](auto const&, auto const&) {
        if (g_unloading.load()) return;
        if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
            h->media.isHovered = false;
            h->media.isPressed = false;
            UpdateMediaHoverVisual(h->media, GetSettingsSnapshot(), hostHwnd);
        }
    });

    slot.PointerCanceled([hostHwnd](auto const&, auto const&) {
        if (g_unloading.load()) return;
        if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
            h->media.isHovered = false;
            h->media.isPressed = false;
            UpdateMediaHoverVisual(h->media, GetSettingsSnapshot(), hostHwnd);
        }
    });

    slot.PointerCaptureLost([hostHwnd](auto const&, auto const&) {
        if (g_unloading.load()) return;
        if (IslandHost* h = FindHostByHwnd(hostHwnd)) {
            // Do NOT clear isHovered here: clicking a child transport button releases
            // pointer capture and bubbles PointerCaptureLost while cursor is still inside!
            h->media.isPressed = false;
            UpdateMediaHoverVisual(h->media, GetSettingsSnapshot(), hostHwnd);
        }
    });

    moduleLayers.Children().Append(row);
    hoverPlate.Child(moduleLayers);
    ui.capsuleBox.contentSlot.Child(hoverPlate);
    slot.Children().Append(ui.capsuleBox.outerFrame);

    ui.hoverPlate = hoverPlate;
    ui.slot = slot;
    return ui;
}

void BuildIslandForHost(IslandHost& host, const IslandSettings& s) {
    Grid root;
    root.Name(kIslandRootName);
    root.Height(static_cast<double>(s.islandHeight));
    root.VerticalAlignment(VerticalAlignment::Center);
    root.HorizontalAlignment(HorizontalAlignment::Left);

    try {
        TransitionCollection transitions;
        RepositionThemeTransition repo;
        transitions.Append(repo);
        root.Transitions(transitions);
    } catch (...) {}

    host.lastIsLightTheme = -1;
    host.lastCoverColorSig = 0xFFFFFFFFu;
    host.lastBothModulesVisible = -1;

    host.islandSurface = CreateSurfaceBox();

    StackPanel modulesRow;
    modulesRow.Orientation(Orientation::Horizontal);
    modulesRow.VerticalAlignment(VerticalAlignment::Stretch);
    modulesRow.Spacing(0.0); // Explicitly 0 -> prevents UWP StackPanel collapsed-child phantom offset!

    const bool vpnFirst = (s.moduleOrder == L"vpn_first");
    if (s.enableMediaPlayer) host.media = BuildMediaModuleUI(host.hWnd, s);
    if (s.enableVpnButton)   host.vpn   = BuildVpnModuleUI(host.hWnd, s);

    if (s.enableMediaPlayer && s.enableVpnButton && s.showModuleDivider) {
        Border div;
        div.Width(1.0);
        div.Height(std::max(12.0, s.islandHeight * 0.44));
        div.VerticalAlignment(VerticalAlignment::Center);
        div.CornerRadius({0.5, 0.5, 0.5, 0.5});
        div.Visibility(Visibility::Collapsed);
        host.moduleDivider = div;
    }

    if (vpnFirst) {
        if (host.vpn.slot) modulesRow.Children().Append(host.vpn.slot);
        if (host.moduleDivider) modulesRow.Children().Append(host.moduleDivider);
        if (host.media.slot) modulesRow.Children().Append(host.media.slot);
    } else {
        if (host.media.slot) modulesRow.Children().Append(host.media.slot);
        if (host.moduleDivider) modulesRow.Children().Append(host.moduleDivider);
        if (host.vpn.slot) modulesRow.Children().Append(host.vpn.slot);
    }

    host.islandSurface.contentSlot.Child(modulesRow);
    root.Children().Append(host.islandSurface.outerFrame);

    host.islandRoot = root;
    host.modulesRow = modulesRow;
}

void RemoveHostUI(IslandHost& host) {
    if (g_miniPlayerOpen.load() && host.hWnd == g_miniPlayerAnchorHwnd) {
        CloseMiniPlayerOnUiThread();
    }
    if (host.injectionParent) {
        try {
            for (int i = static_cast<int>(host.injectionParent.Children().Size()) - 1; i >= 0; --i) {
                auto fe = host.injectionParent.Children().GetAt(i).try_as<FrameworkElement>();
                if (fe && fe.Name() == kIslandRootName) {
                    host.injectionParent.Children().RemoveAt(i);
                }
            }
            if (host.injectedColumn >= 0 &&
                host.injectedColumn < static_cast<int>(host.injectionParent.ColumnDefinitions().Size())) {
                for (uint32_t i = 0; i < host.injectionParent.Children().Size(); ++i) {
                    if (auto child = host.injectionParent.Children().GetAt(i).try_as<FrameworkElement>()) {
                        const int col = Grid::GetColumn(child);
                        if (col > host.injectedColumn) Grid::SetColumn(child, col - 1);
                    }
                }
                host.injectionParent.ColumnDefinitions().RemoveAt(host.injectedColumn);
            }
        } catch (...) {}
    }

    if (host.media.animTimer) {
        try { host.media.animTimer.Stop(); } catch (...) {}
        if (host.media.animTickToken.value) {
            try { host.media.animTimer.Tick(host.media.animTickToken); } catch (...) {}
            host.media.animTickToken = {};
        }
        host.media.animTimer = nullptr;
    }

    host.media.taskbarVis.Reset();
    host.media.capsuleBox.Detach();
    host.media.controlsSlideTransform = nullptr;
    host.media.controlsDrawer = nullptr;
    host.media.checkPath = nullptr;
    host.media.addPath = nullptr;
    host.media.repeatOnePath = nullptr;
    host.media.repeatAllPath = nullptr;
    host.media.nextPath = nullptr;
    host.media.pausePath = nullptr;
    host.media.playPath = nullptr;
    host.media.prevPath = nullptr;
    host.media.shufflePath = nullptr;
    host.media.likeBtn = nullptr;
    host.media.repeatBtn = nullptr;
    host.media.nextBtn = nullptr;
    host.media.playPauseBtn = nullptr;
    host.media.prevBtn = nullptr;
    host.media.shuffleBtn = nullptr;
    host.media.artistLine.transform = nullptr;
    host.media.artistLine.textBlock = nullptr;
    host.media.titleLine.transform = nullptr;
    host.media.titleLine.textBlock = nullptr;
    host.media.fallbackNote = nullptr;
    host.media.artBrush = nullptr;
    host.media.artRect = nullptr;
    host.media.artBackdrop = nullptr;
    host.media.artBox = nullptr;
    host.media.hoverPlate = nullptr;
    host.media.slot = nullptr;
    host.media.lastThumbHash = 0;
    host.media.isHovered = false;
    host.media.isPressed = false;
    host.media.wasVisible = false;
    host.media.lastPlayingState = -1;

    host.vpn.capsuleBox.Detach();
    host.vpn.statusDot = nullptr;
    host.vpn.textBlock = nullptr;
    host.vpn.iconPathDisconnected = nullptr;
    host.vpn.iconPathConnected = nullptr;
    host.vpn.buttonPill = nullptr;
    host.vpn.slot = nullptr;

    host.islandSurface.Detach();
    host.moduleDivider = nullptr;
    host.modulesRow = nullptr;
    host.islandRoot = nullptr;
    host.injectionParent = nullptr;
    host.injectedColumn = -1;
}

void PruneInvalidHostsOnUiThread() {
    if (g_hosts) {
        for (int i = static_cast<int>(g_hosts->size()) - 1; i >= 0; --i) {
            if (!IsWindow((*g_hosts)[i].hWnd)) {
                HWND deadHwnd = (*g_hosts)[i].hWnd;
                (*g_hosts)[i].injectionParent = nullptr;
                RemoveHostUI((*g_hosts)[i]);
                g_hosts->erase(g_hosts->begin() + i);
                RemoveMountedHwnd(deadHwnd);
            }
        }
    }
    if (g_miniPlayerOpen.load() && g_miniPlayerAnchorHwnd && !IsWindow(g_miniPlayerAnchorHwnd)) {
        CloseMiniPlayerOnUiThread();
    }
}

void RemoveHostForHwndOnUiThread(HWND hWnd) {
    PruneInvalidHostsOnUiThread();
    if (g_hosts) {
        for (size_t i = 0; i < g_hosts->size(); ++i) {
            if ((*g_hosts)[i].hWnd == hWnd) {
                RemoveHostUI((*g_hosts)[i]);
                g_hosts->erase(g_hosts->begin() + static_cast<ptrdiff_t>(i));
                break;
            }
        }
    }
    RemoveMountedHwnd(hWnd);
}

void InjectHostForHwndOnUiThread(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd) || g_unloading.load()) return;
    const IslandSettings s = GetSettingsSnapshot();

    RemoveHostForHwndOnUiThread(hWnd);

    try {
        XamlRoot xamlRoot = GetTaskbarXamlRoot(hWnd);
        if (!xamlRoot) return;
        auto root = xamlRoot.Content().try_as<FrameworkElement>();
        if (!root) return;

        Grid targetGrid = nullptr;
        bool isTray = (s.position == L"tray_left" || s.position == L"tray_right");

        if (isTray) {
            if (auto tf = FindChildByName(root, L"SystemTrayFrameGrid")) {
                targetGrid = tf.try_as<Grid>();
            }
        }
        if (!targetGrid) {
            targetGrid = FindTaskbarRootGrid(root);
            isTray = false;
        }
        if (!targetGrid) return;

        for (int i = static_cast<int>(targetGrid.Children().Size()) - 1; i >= 0; --i) {
            auto fe = targetGrid.Children().GetAt(i).try_as<FrameworkElement>();
            if (fe && fe.Name() == kIslandRootName) {
                targetGrid.Children().RemoveAt(i);
            }
        }

        IslandHost host;
        host.hWnd = hWnd;
        host.injectionParent = targetGrid;

        BuildIslandForHost(host, s);
        if (!host.islandRoot) return;

        const double edgeM = static_cast<double>(s.edgeMargin);
        if (isTray) {
            const int insertCol = (s.position == L"tray_left")
                ? 0
                : static_cast<int>(targetGrid.ColumnDefinitions().Size());
            ColumnDefinition newCol;
            newCol.Width({1.0, GridUnitType::Auto});

            if (insertCol >= static_cast<int>(targetGrid.ColumnDefinitions().Size())) {
                targetGrid.ColumnDefinitions().Append(newCol);
            } else {
                targetGrid.ColumnDefinitions().InsertAt(insertCol, newCol);
                for (uint32_t i = 0; i < targetGrid.Children().Size(); ++i) {
                    if (auto child = targetGrid.Children().GetAt(i).try_as<FrameworkElement>()) {
                        const int c = Grid::GetColumn(child);
                        if (c >= insertCol) Grid::SetColumn(child, c + 1);
                    }
                }
            }
            host.islandRoot.Margin({edgeM, 0, edgeM, 0});
            Grid::SetColumn(host.islandRoot, insertCol);
            targetGrid.Children().Append(host.islandRoot);
            host.injectedColumn = insertCol;
        } else {
            double leftM = 0.0;
            double rightM = 0.0;
            if (s.position == L"taskbar_center_edge") {
                host.islandRoot.HorizontalAlignment(HorizontalAlignment::Center);
            } else if (s.position == L"taskbar_right_edge") {
                host.islandRoot.HorizontalAlignment(HorizontalAlignment::Right);
                rightM = edgeM;
                if (auto trayFrame = FindChildByName(targetGrid, L"SystemTrayFrameGrid")) {
                    rightM += trayFrame.ActualWidth() + 4.0;
                }
            } else {
                host.islandRoot.HorizontalAlignment(HorizontalAlignment::Left);
                leftM = edgeM;
            }

            host.islandRoot.Margin({leftM, 0, rightM, 0});
            Grid::SetColumn(host.islandRoot, 0);
            const int colCount = static_cast<int>(targetGrid.ColumnDefinitions().Size());
            if (colCount > 1) Grid::SetColumnSpan(host.islandRoot, colCount);
            Canvas::SetZIndex(host.islandRoot, 1001);
            targetGrid.Children().Append(host.islandRoot);
            host.injectedColumn = -1;
        }

        if (!g_hosts) g_hosts.emplace();
        g_hosts->push_back(std::move(host));
        AddMountedHwnd(hWnd);

        if (IslandHost* mounted = FindHostByHwnd(hWnd)) {
            RefreshHostUI(*mounted, s);
        }
    } catch (...) {
        Wh_Log(L"Exception during InjectHostForHwndOnUiThread for HWND %p", hWnd);
    }
}

void RefreshAllHostsUi(const IslandSettings& s) {
    const auto hwnds = GetMountedHwndsSnapshot();
    for (HWND hWnd : hwnds) {
        if (!IsWindow(hWnd)) continue;
        struct Param {
            HWND hWnd;
            const IslandSettings* settings;
        } param{hWnd, &s};
        RunFromWindowThread(hWnd, [](void* raw) {
            if (g_unloading.load()) return;
            auto* p = reinterpret_cast<Param*>(raw);
            if (IslandHost* host = FindHostByHwnd(p->hWnd)) {
                RefreshHostUI(*host, *p->settings);
            }
        }, &param);
    }
}

void RemoveHostsOnCurrentThread() {
    if (!g_hosts) return;
    const DWORD curTid = GetCurrentThreadId();
    for (int i = static_cast<int>(g_hosts->size()) - 1; i >= 0; --i) {
        if (GetWindowThreadProcessId((*g_hosts)[i].hWnd, nullptr) == curTid) {
            HWND h = (*g_hosts)[i].hWnd;
            RemoveHostUI((*g_hosts)[i]);
            g_hosts->erase(g_hosts->begin() + i);
            RemoveMountedHwnd(h);
        }
    }
}

// ===========================================================================
// STANDALONE CUSTOM XAML STUDIO WINDOW ("Usagi Island Studio")
// ===========================================================================
struct StudioPalette {
    bool isLight = false;
    winrt::Windows::UI::Color windowBg{};
    winrt::Windows::UI::Color sidebarBg{};
    winrt::Windows::UI::Color cardBg{};
    winrt::Windows::UI::Color cardBorder{};
    winrt::Windows::UI::Color chipIdleBg{};
    winrt::Windows::UI::Color chipHoverBg{};
    winrt::Windows::UI::Color chipBorder{};
    winrt::Windows::UI::Color textPrimary{};
    winrt::Windows::UI::Color textSecondary{};
    winrt::Windows::UI::Color accent{};
    winrt::Windows::UI::Color divider{};
};

winrt::Windows::UI::Color GetWindowsSystemAccentColor(bool isLight) {
    DWORD abgr = 0;
    DWORD sz = sizeof(abgr);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\DWM",
            L"AccentColor",
            RRF_RT_DWORD, nullptr, &abgr, &sz) == ERROR_SUCCESS && abgr != 0) {
        BYTE r = static_cast<BYTE>(abgr & 0xFF);
        BYTE g = static_cast<BYTE>((abgr >> 8) & 0xFF);
        BYTE b = static_cast<BYTE>((abgr >> 16) & 0xFF);
        winrt::Windows::UI::Color raw{0xFF, r, g, b};
        // Lift slightly in dark theme so accent stays vibrant & legible like Win11 AccentLight2
        if (!isLight) {
            return MixColor(raw, {0xFF, 0xFF, 0xFF, 0xFF}, 0.24);
        }
        return raw;
    }
    return isLight
        ? winrt::Windows::UI::Color{0xFF, 0x00, 0x67, 0xC0}
        : winrt::Windows::UI::Color{0xFF, 0x5C, 0xC8, 0xFF};
}

StudioPalette GetStudioPalette() {
    StudioPalette p;
    p.isLight = IsSystemLightTheme();
    p.accent = GetWindowsSystemAccentColor(p.isLight);
    if (p.isLight) {
        p.windowBg      = {0xD8, 0xF4, 0xF5, 0xF9};
        p.sidebarBg     = {0x90, 0xEC, 0xEE, 0xF4};
        p.cardBg        = {0xCC, 0xFF, 0xFF, 0xFF};
        p.cardBorder    = {0x16, 0x00, 0x00, 0x00};
        p.chipIdleBg    = {0x10, 0x00, 0x00, 0x00};
        p.chipHoverBg   = {0x1C, 0x00, 0x00, 0x00};
        p.chipBorder    = {0x1A, 0x00, 0x00, 0x00};
        p.textPrimary   = {0xFF, 0x12, 0x14, 0x1A};
        p.textSecondary = {0xFF, 0x5C, 0x62, 0x70};
        p.divider       = {0x14, 0x00, 0x00, 0x00};
    } else {
        p.windowBg      = {0xDC, 0x12, 0x14, 0x1A};
        p.sidebarBg     = {0x88, 0x0D, 0x0F, 0x14};
        p.cardBg        = {0x98, 0x1D, 0x20, 0x29};
        p.cardBorder    = {0x22, 0xFF, 0xFF, 0xFF};
        p.chipIdleBg    = {0x14, 0xFF, 0xFF, 0xFF};
        p.chipHoverBg   = {0x24, 0xFF, 0xFF, 0xFF};
        p.chipBorder    = {0x20, 0xFF, 0xFF, 0xFF};
        p.textPrimary   = {0xFF, 0xF5, 0xF7, 0xFA};
        p.textSecondary = {0xFF, 0x9A, 0xA2, 0xB2};
        p.divider       = {0x16, 0xFF, 0xFF, 0xFF};
    }
    return p;
}

Border MakeStudioSectionCard(const StudioPalette& pal,
                             std::wstring_view title,
                             std::wstring_view subtitle,
                             StackPanel& outBody) {
    Border card;
    card.CornerRadius({12, 12, 12, 12});
    card.Background(MakeBrush(pal.cardBg));
    card.BorderThickness({1, 1, 1, 1});
    card.BorderBrush(MakeBrush(pal.cardBorder));
    card.Padding({18, 16, 18, 16});

    StackPanel col;
    col.Spacing(12);

    if (!title.empty()) {
        StackPanel hdr;
        hdr.Spacing(2);
        TextBlock t;
        t.Text(title);
        t.FontFamily(FontFamily(L"Segoe UI Variable Display"));
        t.FontSize(14.5);
        t.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        t.Foreground(MakeBrush(pal.textPrimary));
        hdr.Children().Append(t);

        if (!subtitle.empty()) {
            TextBlock sub;
            sub.Text(subtitle);
            sub.FontFamily(FontFamily(L"Segoe UI Variable Display"));
            sub.FontSize(11.5);
            sub.Foreground(MakeBrush(pal.textSecondary));
            sub.TextWrapping(TextWrapping::Wrap);
            hdr.Children().Append(sub);
        }
        col.Children().Append(hdr);

        Border sep;
        sep.Height(1);
        sep.Background(MakeBrush(pal.divider));
        col.Children().Append(sep);
    }

    outBody = StackPanel();
    outBody.Spacing(11);
    col.Children().Append(outBody);
    card.Child(col);
    return card;
}

UIElement MakeStudioToggleRow(const StudioPalette& pal,
                              std::wstring_view label,
                              std::wstring_view desc,
                              bool initialValue,
                              std::function<void(bool)> onChanged) {
    Grid row;
    ColumnDefinition c0; c0.Width({1.0, GridUnitType::Star});
    ColumnDefinition c1; c1.Width({1.0, GridUnitType::Auto});
    row.ColumnDefinitions().Append(c0);
    row.ColumnDefinitions().Append(c1);
    row.Margin({0, 2, 0, 2});

    StackPanel txtCol;
    txtCol.VerticalAlignment(VerticalAlignment::Center);
    txtCol.Margin({0, 0, 14, 0});
    txtCol.Spacing(1.5);

    TextBlock lbl;
    lbl.Text(label);
    lbl.FontFamily(FontFamily(L"Segoe UI Variable Display"));
    lbl.FontSize(13.0);
    lbl.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
    lbl.Foreground(MakeBrush(pal.textPrimary));
    lbl.TextWrapping(TextWrapping::Wrap);
    txtCol.Children().Append(lbl);

    if (!desc.empty()) {
        TextBlock sub;
        sub.Text(desc);
        sub.FontFamily(FontFamily(L"Segoe UI Variable Display"));
        sub.FontSize(11.0);
        sub.Foreground(MakeBrush(pal.textSecondary));
        sub.TextWrapping(TextWrapping::Wrap);
        txtCol.Children().Append(sub);
    }
    Grid::SetColumn(txtCol, 0);
    row.Children().Append(txtCol);

    // Custom animated pill switch (42x22)
    auto statePtr = std::make_shared<bool>(initialValue);
    Border track;
    track.Width(42);
    track.Height(22);
    track.CornerRadius({11, 11, 11, 11});
    track.BorderThickness({1, 1, 1, 1});
    track.VerticalAlignment(VerticalAlignment::Center);

    winrt::Windows::UI::Xaml::Shapes::Ellipse knob;
    knob.Width(16);
    knob.Height(16);
    knob.HorizontalAlignment(HorizontalAlignment::Left);
    knob.VerticalAlignment(VerticalAlignment::Center);
    knob.Margin({2, 0, 0, 0});
    TranslateTransform knobTx;
    knob.RenderTransform(knobTx);
    track.Child(knob);

    auto applyVisual = [pal](Border const& t, bool on) {
        if (!t) return;
        auto k = t.Child().try_as<winrt::Windows::UI::Xaml::Shapes::Ellipse>();
        auto tx = k ? k.RenderTransform().try_as<TranslateTransform>() : TranslateTransform{nullptr};
        if (on) {
            t.Background(MakeBrush(pal.accent));
            t.BorderBrush(MakeBrush(pal.accent));
            if (k) {
                k.Fill(MakeBrush(pal.isLight
                    ? winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF}
                    : winrt::Windows::UI::Color{0xFF, 0x0B, 0x10, 0x16}));
            }
            if (tx) tx.X(19.0);
        } else {
            t.Background(MakeBrush(pal.chipIdleBg));
            t.BorderBrush(MakeBrush(pal.chipBorder));
            if (k) k.Fill(MakeBrush(pal.textSecondary));
            if (tx) tx.X(0.0);
        }
    };
    applyVisual(track, initialValue);

    track.PointerReleased([statePtr, applyVisual, onChanged](auto const& sender, Input::PointerRoutedEventArgs const& e) {
        const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
        if (kind != winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonReleased &&
            kind != winrt::Windows::UI::Input::PointerUpdateKind::Other) return;
        *statePtr = !(*statePtr);
        if (auto t = sender.template try_as<Border>()) {
            applyVisual(t, *statePtr);
        }
        if (onChanged) onChanged(*statePtr);
        e.Handled(true);
    });

    Grid::SetColumn(track, 1);
    row.Children().Append(track);
    return row;
}

UIElement MakeStudioSliderRow(const StudioPalette& pal,
                              std::wstring_view label,
                              int minVal,
                              int maxVal,
                              int stepVal,
                              int initialVal,
                              std::wstring_view unitSuffix,
                              std::function<void(int)> onChanged) {
    StackPanel wrap;
    wrap.Spacing(4);

    Grid topRow;
    TextBlock lbl;
    lbl.Text(label);
    lbl.FontFamily(FontFamily(L"Segoe UI Variable Display"));
    lbl.FontSize(13.0);
    lbl.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
    lbl.Foreground(MakeBrush(pal.textPrimary));
    lbl.HorizontalAlignment(HorizontalAlignment::Left);
    topRow.Children().Append(lbl);

    std::wstring suffixStr(unitSuffix);
    TextBlock valBadge;
    valBadge.FontFamily(FontFamily(L"Consolas"));
    valBadge.FontSize(12.0);
    valBadge.Foreground(MakeBrush(pal.accent));
    valBadge.HorizontalAlignment(HorizontalAlignment::Right);
    valBadge.Text(std::to_wstring(initialVal) + suffixStr);
    topRow.Children().Append(valBadge);

    Slider slider;
    slider.Minimum(static_cast<double>(minVal));
    slider.Maximum(static_cast<double>(maxVal));
    slider.StepFrequency(static_cast<double>(std::max(1, stepVal)));
    slider.Value(static_cast<double>(std::clamp(initialVal, minVal, maxVal)));
    slider.HorizontalAlignment(HorizontalAlignment::Stretch);

    auto ready = std::make_shared<bool>(true);
    auto lastSent = std::make_shared<int>(initialVal);
    slider.ValueChanged([ready, lastSent, valBadge, suffixStr, onChanged](auto const&, Controls::Primitives::RangeBaseValueChangedEventArgs const& e) {
        if (!*ready) return;
        const int v = static_cast<int>(std::lround(e.NewValue()));
        valBadge.Text(std::to_wstring(v) + suffixStr);
        if (v != *lastSent) {
            *lastSent = v;
            if (onChanged) onChanged(v);
        }
    });

    wrap.Children().Append(topRow);
    wrap.Children().Append(slider);
    return wrap;
}

struct ChoiceOption {
    std::wstring key;
    std::wstring label;
};

UIElement MakeStudioChoiceChips(const StudioPalette& pal,
                                std::wstring_view label,
                                const std::vector<ChoiceOption>& options,
                                const std::wstring& currentKey,
                                std::function<void(const std::wstring&)> onSelected) {
    StackPanel col;
    col.Spacing(6);

    if (!label.empty()) {
        TextBlock lbl;
        lbl.Text(label);
        lbl.FontFamily(FontFamily(L"Segoe UI Variable Display"));
        lbl.FontSize(13.0);
        lbl.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
        lbl.Foreground(MakeBrush(pal.textPrimary));
        col.Children().Append(lbl);
    }

    // Wrap rows of sleek chips (up to 4 chips per horizontal row so nothing overflows)
    StackPanel rowsHost;
    rowsHost.Spacing(6);

    auto refreshChips = [pal](StackPanel const& host, const std::wstring& activeKey) {
        if (!host) return;
        for (uint32_t r = 0; r < host.Children().Size(); ++r) {
            auto row = host.Children().GetAt(r).try_as<StackPanel>();
            if (!row) continue;
            for (uint32_t c = 0; c < row.Children().Size(); ++c) {
                auto p = row.Children().GetAt(c).try_as<Border>();
                if (!p) continue;
                auto t = p.Child().try_as<TextBlock>();
                if (!t) continue;
                std::wstring itemKey;
                if (auto tagObj = p.Tag()) {
                    if (auto h = tagObj.try_as<winrt::hstring>()) {
                        itemKey = std::wstring(*h);
                    }
                }
                const bool active = (itemKey == activeKey);
                if (active) {
                    p.Background(MakeBrush({0x34, pal.accent.R, pal.accent.G, pal.accent.B}));
                    p.BorderBrush(MakeBrush(pal.accent));
                    t.Foreground(MakeBrush(pal.textPrimary));
                    t.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                } else {
                    p.Background(MakeBrush(pal.chipIdleBg));
                    p.BorderBrush(MakeBrush(pal.chipBorder));
                    t.Foreground(MakeBrush(pal.textSecondary));
                    t.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
                }
            }
        }
    };

    StackPanel curRow{nullptr};
    int rowChars = 0;
    for (const auto& opt : options) {
        const int estChars = static_cast<int>(opt.label.size()) + 4;
        if (!curRow || (rowChars + estChars > 56 && curRow.Children().Size() >= 2)) {
            curRow = StackPanel();
            curRow.Orientation(Orientation::Horizontal);
            curRow.Spacing(6);
            rowsHost.Children().Append(curRow);
            rowChars = 0;
        }
        rowChars += estChars;

        Border pill;
        pill.Tag(winrt::box_value(winrt::hstring(opt.key)));
        pill.CornerRadius({8, 8, 8, 8});
        pill.Padding({11, 6, 11, 6});
        pill.BorderThickness({1, 1, 1, 1});

        TextBlock tb;
        tb.Text(opt.label);
        tb.FontFamily(FontFamily(L"Segoe UI Variable Display"));
        tb.FontSize(12.0);
        pill.Child(tb);

        const std::wstring optKey = opt.key;
        pill.PointerReleased([optKey, refreshChips, onSelected](winrt::Windows::Foundation::IInspectable const& sender, Input::PointerRoutedEventArgs const& e) {
            const auto kind = e.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
            if (kind != winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonReleased &&
                kind != winrt::Windows::UI::Input::PointerUpdateKind::Other) return;
            if (auto p = sender.try_as<Border>()) {
                if (auto rowObj = Media::VisualTreeHelper::GetParent(p)) {
                    if (auto host = Media::VisualTreeHelper::GetParent(rowObj).try_as<StackPanel>()) {
                        refreshChips(host, optKey);
                    }
                }
            }
            if (onSelected) onSelected(optKey);
            e.Handled(true);
        });

        curRow.Children().Append(pill);
    }

    refreshChips(rowsHost, currentKey);
    col.Children().Append(rowsHost);
    return col;
}

UIElement MakeStudioTextOrColorRow(const StudioPalette& pal,
                                   std::wstring_view label,
                                   const std::wstring& initialText,
                                   bool isColorInput,
                                   bool allowAutoKeyword,
                                   std::function<void(const std::wstring&)> onCommitted) {
    StackPanel wrap;
    wrap.Spacing(6);

    Grid row;
    ColumnDefinition c0; c0.Width({1.0, GridUnitType::Star});
    ColumnDefinition c1; c1.Width({1.0, GridUnitType::Auto});
    row.ColumnDefinitions().Append(c0);
    row.ColumnDefinitions().Append(c1);

    TextBlock lbl;
    lbl.Text(label);
    lbl.FontFamily(FontFamily(L"Segoe UI Variable Display"));
    lbl.FontSize(13.0);
    lbl.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
    lbl.Foreground(MakeBrush(pal.textPrimary));
    lbl.VerticalAlignment(VerticalAlignment::Center);
    Grid::SetColumn(lbl, 0);
    row.Children().Append(lbl);

    StackPanel rightGroup;
    rightGroup.Orientation(Orientation::Horizontal);
    rightGroup.Spacing(8);
    rightGroup.VerticalAlignment(VerticalAlignment::Center);

    Border swatch{nullptr};
    if (isColorInput) {
        swatch = Border();
        swatch.Width(22);
        swatch.Height(22);
        swatch.CornerRadius({11, 11, 11, 11});
        swatch.BorderThickness({1, 1, 1, 1});
        swatch.BorderBrush(MakeBrush(pal.cardBorder));
        winrt::Windows::UI::Color parsed{};
        if (TryParseCustomColor(initialText, parsed)) {
            swatch.Background(MakeBrush(parsed));
        } else {
            swatch.Background(MakeLinearGradient({0, 0}, {1, 1},
                {{0.0, {0xFF, 0x5C, 0xC8, 0xFF}}, {1.0, {0xFF, 0xB4, 0x7C, 0xFF}}}));
        }
        rightGroup.Children().Append(swatch);
    }

    TextBox box;
    box.Width(isColorInput ? 132.0 : 220.0);
    box.Text(initialText);
    box.FontFamily(FontFamily(isColorInput ? L"Consolas" : L"Segoe UI Variable Display"));
    box.FontSize(12.5);

    auto updateSwatch = [](Border const& sw, const std::wstring& txt) {
        if (!sw) return;
        winrt::Windows::UI::Color parsed{};
        if (TryParseCustomColor(txt, parsed)) {
            sw.Background(MakeBrush(parsed));
        } else {
            sw.Background(MakeLinearGradient({0, 0}, {1, 1},
                {{0.0, {0xFF, 0x5C, 0xC8, 0xFF}}, {1.0, {0xFF, 0xB4, 0x7C, 0xFF}}}));
        }
    };

    box.TextChanged([isColorInput, allowAutoKeyword, updateSwatch, onCommitted](winrt::Windows::Foundation::IInspectable const& sender, Controls::TextChangedEventArgs const&) {
        auto tb = sender.try_as<TextBox>();
        if (!tb) return;
        std::wstring val(tb.Text());
        if (isColorInput) {
            if (auto rg = Media::VisualTreeHelper::GetParent(tb).try_as<StackPanel>()) {
                if (rg.Children().Size() >= 2) {
                    if (auto sw = rg.Children().GetAt(0).try_as<Border>()) {
                        updateSwatch(sw, val);
                    }
                }
            }
            winrt::Windows::UI::Color dummy{};
            const std::wstring low = ToLower(Trim(val));
            if ((allowAutoKeyword && low == L"auto") || TryParseColor(val, dummy)) {
                if (onCommitted) onCommitted(Trim(val));
            }
        } else {
            if (onCommitted) onCommitted(val);
        }
    });

    rightGroup.Children().Append(box);
    Grid::SetColumn(rightGroup, 1);
    row.Children().Append(rightGroup);
    wrap.Children().Append(row);

    if (isColorInput) {
        StackPanel quickRow;
        quickRow.Orientation(Orientation::Horizontal);
        quickRow.HorizontalAlignment(HorizontalAlignment::Right);
        quickRow.Spacing(5);

        std::vector<std::wstring> presets;
        if (allowAutoKeyword) presets.push_back(L"auto");
        presets.insert(presets.end(), {
            L"#FFFFFF", L"#5CC8FF", L"#7B61FF", L"#2ECC71", L"#FF6B8B", L"#FFB347", L"#181B22"
        });

        for (const auto& hex : presets) {
            Border dot;
            dot.Height(18);
            dot.CornerRadius({9, 9, 9, 9});
            dot.BorderThickness({1, 1, 1, 1});
            dot.BorderBrush(MakeBrush(pal.chipBorder));
            if (hex == L"auto") {
                dot.Padding({7, 1, 7, 1});
                dot.Background(MakeBrush(pal.chipIdleBg));
                TextBlock at;
                at.Text(L"auto");
                at.FontSize(10.5);
                at.Foreground(MakeBrush(pal.textSecondary));
                dot.Child(at);
            } else {
                dot.Width(18);
                dot.Background(MakeBrush(ParseColor(hex, {0xFF, 0xFF, 0xFF, 0xFF})));
            }
            dot.PointerReleased([hex, updateSwatch, onCommitted](winrt::Windows::Foundation::IInspectable const& sender, Input::PointerRoutedEventArgs const& e) {
                if (auto d = sender.try_as<Border>()) {
                    if (auto qr = Media::VisualTreeHelper::GetParent(d)) {
                        if (auto w = Media::VisualTreeHelper::GetParent(qr).try_as<StackPanel>()) {
                            if (w.Children().Size() >= 1) {
                                if (auto r = w.Children().GetAt(0).try_as<Grid>()) {
                                    if (r.Children().Size() >= 2) {
                                        if (auto rg = r.Children().GetAt(1).try_as<StackPanel>()) {
                                            if (rg.Children().Size() >= 2) {
                                                if (auto sw = rg.Children().GetAt(0).try_as<Border>()) {
                                                    updateSwatch(sw, hex);
                                                }
                                                if (auto b = rg.Children().GetAt(1).try_as<TextBox>()) {
                                                    b.Text(hex);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if (onCommitted) onCommitted(hex);
                e.Handled(true);
            });
            quickRow.Children().Append(dot);
        }
        wrap.Children().Append(quickRow);
    }

    return wrap;
}

static thread_local Hosting::DesktopWindowXamlSource* t_studioXamlSource = nullptr;

UIElement BuildStudioRootUI() {
    const StudioPalette pal = GetStudioPalette();
    const bool ru = IsRussianUi();

    Grid root;
    root.RequestedTheme(pal.isLight ? ElementTheme::Light : ElementTheme::Dark);
    root.Background(MakeBrush(pal.windowBg));

    // Bind all native XAML controls (Sliders, TextBoxes, Focus) to the Windows System Accent Color
    try {
        auto res = root.Resources();
        auto accBrush = MakeBrush(pal.accent);
        auto accHover = MakeBrush(MixColor(pal.accent, {0xFF, 0xFF, 0xFF, 0xFF}, 0.14));
        auto accPress = MakeBrush(MixColor(pal.accent, {0xFF, 0x00, 0x00, 0x00}, 0.12));
        res.Insert(winrt::box_value(L"SliderTrackValueFill"), accBrush);
        res.Insert(winrt::box_value(L"SliderTrackValueFillPointerOver"), accHover);
        res.Insert(winrt::box_value(L"SliderTrackValueFillPressed"), accPress);
        res.Insert(winrt::box_value(L"SliderThumbBackground"), accBrush);
        res.Insert(winrt::box_value(L"SliderThumbBackgroundPointerOver"), accHover);
        res.Insert(winrt::box_value(L"SliderThumbBackgroundPressed"), accPress);
        res.Insert(winrt::box_value(L"TextControlBorderBrushFocused"), accBrush);
        res.Insert(winrt::box_value(L"SystemControlHighlightAccentBrush"), accBrush);
    } catch (...) {}

    ColumnDefinition colNav; colNav.Width({228.0, GridUnitType::Pixel});
    ColumnDefinition colMain; colMain.Width({1.0, GridUnitType::Star});
    root.ColumnDefinitions().Append(colNav);
    root.ColumnDefinitions().Append(colMain);

    // Left Navigation Rail
    Border navRail;
    navRail.Background(MakeBrush(pal.sidebarBg));
    navRail.BorderThickness({0, 0, 1, 0});
    navRail.BorderBrush(MakeBrush(pal.divider));
    navRail.Padding({14, 18, 14, 16});

    Grid navGrid;
    RowDefinition nr0; nr0.Height({1.0, GridUnitType::Auto});
    RowDefinition nr1; nr1.Height({1.0, GridUnitType::Star});
    RowDefinition nr2; nr2.Height({1.0, GridUnitType::Auto});
    navGrid.RowDefinitions().Append(nr0);
    navGrid.RowDefinitions().Append(nr1);
    navGrid.RowDefinitions().Append(nr2);

    StackPanel brandCol;
    brandCol.Spacing(2);
    brandCol.Margin({6, 0, 6, 18});
    TextBlock brandTitle;
    brandTitle.Text(L"Usagi Island Studio");
    brandTitle.FontFamily(FontFamily(L"Segoe UI Variable Display"));
    brandTitle.FontSize(16.5);
    brandTitle.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
    brandTitle.Foreground(MakeBrush(pal.textPrimary));
    brandCol.Children().Append(brandTitle);

    TextBlock brandSub;
    brandSub.Text(ru ? L"Кастомизация в реальном времени" : L"Real-time Island Customization");
    brandSub.FontFamily(FontFamily(L"Segoe UI Variable Display"));
    brandSub.FontSize(11.5);
    brandSub.Foreground(MakeBrush(pal.accent));
    brandCol.Children().Append(brandSub);
    Grid::SetRow(brandCol, 0);
    navGrid.Children().Append(brandCol);

    StackPanel navItemsCol;
    navItemsCol.Spacing(4);
    Grid::SetRow(navItemsCol, 1);
    navGrid.Children().Append(navItemsCol);

    // Footer: EN / RU Language Switch + Open JSON Folder
    StackPanel footerCol;
    footerCol.Spacing(8);

    Grid langBar;
    ColumnDefinition lc0; lc0.Width({1.0, GridUnitType::Star});
    ColumnDefinition lc1; lc1.Width({1.0, GridUnitType::Star});
    langBar.ColumnDefinitions().Append(lc0);
    langBar.ColumnDefinitions().Append(lc1);
    langBar.ColumnSpacing(6);

    auto makeLangBtn = [&](const wchar_t* label, const std::wstring& code, bool active) {
        Border b;
        b.CornerRadius({7, 7, 7, 7});
        b.Padding({8, 6, 8, 6});
        b.BorderThickness({1, 1, 1, 1});
        b.Background(MakeBrush(active
            ? winrt::Windows::UI::Color{0x34, pal.accent.R, pal.accent.G, pal.accent.B}
            : pal.chipIdleBg));
        b.BorderBrush(MakeBrush(active ? pal.accent : pal.chipBorder));
        TextBlock tb;
        tb.Text(label);
        tb.FontFamily(FontFamily(L"Segoe UI Variable Display"));
        tb.FontSize(12.0);
        tb.FontWeight(active ? winrt::Windows::UI::Text::FontWeights::SemiBold()
                             : winrt::Windows::UI::Text::FontWeights::Normal());
        tb.Foreground(MakeBrush(active ? pal.textPrimary : pal.textSecondary));
        tb.HorizontalAlignment(HorizontalAlignment::Center);
        b.Child(tb);
        b.PointerReleased([code](auto const&, Input::PointerRoutedEventArgs const& e) {
            IslandSettings next = GetSettingsSnapshot();
            next.uiLanguage = code;
            SyncUiLanguageAtomic(code);
            UpdateSettingsAndNotify(next, false, true);
            if (HWND h = g_settingsHwnd.load(); h && IsWindow(h)) {
                PostMessageW(h, WM_APP + 1, 0, 0);
            }
            e.Handled(true);
        });
        return b;
    };

    Border enBtn = makeLangBtn(L"English", L"en", !ru);
    Border ruBtn = makeLangBtn(L"Русский", L"ru", ru);
    Grid::SetColumn(enBtn, 0);
    Grid::SetColumn(ruBtn, 1);
    langBar.Children().Append(enBtn);
    langBar.Children().Append(ruBtn);
    footerCol.Children().Append(langBar);

    Border openFolderBtn;
    openFolderBtn.CornerRadius({8, 8, 8, 8});
    openFolderBtn.Padding({10, 8, 10, 8});
    openFolderBtn.Background(MakeBrush(pal.chipIdleBg));
    openFolderBtn.BorderThickness({1, 1, 1, 1});
    openFolderBtn.BorderBrush(MakeBrush(pal.chipBorder));
    TextBlock folderTxt;
    folderTxt.Text(ru ? L"📂 Папка settings.json" : L"📂 Open settings.json folder");
    folderTxt.FontFamily(FontFamily(L"Segoe UI Variable Display"));
    folderTxt.FontSize(12.0);
    folderTxt.Foreground(MakeBrush(pal.textSecondary));
    folderTxt.HorizontalAlignment(HorizontalAlignment::Center);
    openFolderBtn.Child(folderTxt);
    openFolderBtn.PointerReleased([](auto const&, auto const&) {
        const std::wstring dir = GetSettingsFolderPath();
        if (!dir.empty()) {
            CreateDirectoryW(dir.c_str(), nullptr);
            ShellExecuteW(nullptr, L"open", dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        }
    });
    footerCol.Children().Append(openFolderBtn);

    Grid::SetRow(footerCol, 2);
    navGrid.Children().Append(footerCol);

    navRail.Child(navGrid);
    Grid::SetColumn(navRail, 0);
    root.Children().Append(navRail);

    // Right Scrollable Content Host
    ScrollViewer scroll;
    scroll.VerticalScrollBarVisibility(ScrollBarVisibility::Auto);
    scroll.Padding({24, 20, 24, 28});
    Border pageHost;
    scroll.Content(pageHost);
    Grid::SetColumn(scroll, 1);
    root.Children().Append(scroll);

    auto activeTab = std::make_shared<int>(0);
    auto renderTabFn = std::make_shared<std::function<void(Border const&, int)>>();
    std::weak_ptr<std::function<void(Border const&, int)>> weakRenderTab = renderTabFn;

    const std::vector<std::wstring> tabTitles = ru
        ? std::vector<std::wstring>{
            L"✦  Пресеты и темы",
            L"🏝  Островок и фон",
            L"🎵  Мини-плеер панели",
            L"🪟  Большой плеер",
            L"📊  Визуализатор и движение",
            L"🛡  Кнопка VPN"}
        : std::vector<std::wstring>{
            L"✦  Visual Presets",
            L"🏝  Island & Surface",
            L"🎵  Taskbar Player",
            L"🪟  Popup Player",
            L"📊  Visualizer & Motion",
            L"🛡  VPN Button"};

    auto updateNavHighlight = [pal](StackPanel const& navCol, int idx) {
        if (!navCol) return;
        for (uint32_t i = 0; i < navCol.Children().Size(); ++i) {
            auto p = navCol.Children().GetAt(i).try_as<Border>();
            if (!p) continue;
            auto r = p.Child().try_as<StackPanel>();
            if (!r || r.Children().Size() < 2) continue;
            auto b = r.Children().GetAt(0).try_as<Border>();
            auto l = r.Children().GetAt(1).try_as<TextBlock>();
            if (!b || !l) continue;
            const bool on = (static_cast<int>(i) == idx);
            p.Background(MakeBrush(on ? pal.chipHoverBg : winrt::Windows::UI::Color{0x00, 0, 0, 0}));
            b.Opacity(on ? 1.0 : 0.0);
            l.Foreground(MakeBrush(on ? pal.textPrimary : pal.textSecondary));
            l.FontWeight(on ? winrt::Windows::UI::Text::FontWeights::SemiBold()
                            : winrt::Windows::UI::Text::FontWeights::Normal());
        }
    };

    for (int i = 0; i < static_cast<int>(tabTitles.size()); ++i) {
        Border pill;
        pill.CornerRadius({8, 8, 8, 8});
        pill.Padding({10, 9, 10, 9});

        StackPanel r;
        r.Orientation(Orientation::Horizontal);
        r.Spacing(10);

        Border accentBar;
        accentBar.Width(3);
        accentBar.Height(16);
        accentBar.CornerRadius({1.5, 1.5, 1.5, 1.5});
        accentBar.Background(MakeBrush(pal.accent));
        accentBar.VerticalAlignment(VerticalAlignment::Center);
        r.Children().Append(accentBar);

        TextBlock lbl;
        lbl.Text(tabTitles[i]);
        lbl.FontFamily(FontFamily(L"Segoe UI Variable Display"));
        lbl.FontSize(13.0);
        lbl.VerticalAlignment(VerticalAlignment::Center);
        r.Children().Append(lbl);

        pill.Child(r);
        pill.PointerReleased([i, activeTab, updateNavHighlight, renderTabFn](winrt::Windows::Foundation::IInspectable const& sender, Input::PointerRoutedEventArgs const& e) {
            *activeTab = i;
            Border targetHost{nullptr};
            if (auto p = sender.try_as<Border>()) {
                if (auto navCol = Media::VisualTreeHelper::GetParent(p).try_as<StackPanel>()) {
                    updateNavHighlight(navCol, i);
                    if (auto navGridObj = Media::VisualTreeHelper::GetParent(navCol)) {
                        if (auto navRailObj = Media::VisualTreeHelper::GetParent(navGridObj)) {
                            if (auto rootGrid = Media::VisualTreeHelper::GetParent(navRailObj).try_as<Grid>()) {
                                if (rootGrid.Children().Size() >= 2) {
                                    if (auto sc = rootGrid.Children().GetAt(1).try_as<ScrollViewer>()) {
                                        sc.ChangeView(nullptr, 0.0, nullptr, true);
                                        targetHost = sc.Content().try_as<Border>();
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (*renderTabFn) (*renderTabFn)(targetHost, i);
            e.Handled(true);
        });
        navItemsCol.Children().Append(pill);
    }

    auto mutateSettings = [](bool rebuild, auto&& fn) {
        IslandSettings next = GetSettingsSnapshot();
        fn(next);
        UpdateSettingsAndNotify(next, rebuild, true);
    };

    *renderTabFn = [pal, ru, mutateSettings, weakRenderTab](Border const& explicitHost, int tabIdx) {
        Border pageHost = explicitHost;
        if (!pageHost && t_studioXamlSource && *t_studioXamlSource) {
            if (auto rootGrid = t_studioXamlSource->Content().try_as<Grid>()) {
                if (rootGrid.Children().Size() >= 2) {
                    if (auto sc = rootGrid.Children().GetAt(1).try_as<ScrollViewer>()) {
                        pageHost = sc.Content().try_as<Border>();
                    }
                }
            }
        }
        if (!pageHost) return;
        auto invokeRender = [weakRenderTab](int idx) {
            if (auto fn = weakRenderTab.lock()) {
                if (*fn) (*fn)(Border{nullptr}, idx);
            }
        };
        const IslandSettings s = GetSettingsSnapshot();
        StackPanel page;
        page.Spacing(16);

        // Page Header
        TextBlock pageHeader;
        pageHeader.FontFamily(FontFamily(L"Segoe UI Variable Display"));
        pageHeader.FontSize(21.0);
        pageHeader.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        pageHeader.Foreground(MakeBrush(pal.textPrimary));
        page.Children().Append(pageHeader);

        if (tabIdx == 0) {
            // ==================== TAB 0: VISUAL PRESETS ====================
            pageHeader.Text(ru ? L"Готовые визуальные пресеты" : L"Curated Visual Presets");

            StackPanel body;
            page.Children().Append(MakeStudioSectionCard(
                pal,
                ru ? L"Выберите базовый характер интерфейса" : L"Choose a Base Look",
                ru ? L"Пресет мгновенно меняет стиль островка, большого плеера, кнопок и анимаций. После выбора любой параметр можно докрутить вручную во вкладках слева."
                   : L"Applies a complete look across the taskbar island, popup card, hover controls, and motion. Every detail remains customizable in the tabs on the left.",
                body));

            struct PresetDesc {
                std::wstring id;
                std::wstring title;
                std::wstring desc;
                winrt::Windows::UI::Color c1;
                winrt::Windows::UI::Color c2;
            };
            const std::vector<PresetDesc> presets = {
                {L"liquid_glass",
                 L"Liquid Glass",
                 ru ? L"Преломляющее стекло с диагональным световым бликом (rim light), внутренней стеклянной подложкой в большом плеере, свечением прогресс-бара и авто-акцентом от обложки."
                    : L"Refractive glass with diagonal specular rim light, inner frosted sub-card on popup, glowing seek bar, and cover-art color adaptation.",
                 {0xFF, 0x62, 0xD0, 0xFF}, {0xFF, 0xA8, 0x8B, 0xFF}},
                {L"transparent_borderless",
                 L"Transparent Borderless",
                 ru ? L"Полностью чистый плеер на панели задач без фона и рамок: в покое видны только обложка и текст, а при наведении слева плавно выезжают кнопки управления."
                    : L"Zero background and zero borders on the taskbar: shows only cover art & text at rest, smoothly sliding controls out on the left when hovered.",
                 {0xFF, 0x38, 0xEF, 0x7D}, {0xFF, 0x11, 0x99, 0x8E}},
                {L"dynamic_contrast",
                 L"Dynamic Island Contrast",
                 ru ? L"Глубокая контрастная чёрная капсула со скруглёнными краями в стиле iOS Dynamic Island, компактным эквалайзером, сжатием обложки на паузе и пружинной физикой."
                    : L"Deep pitch-black pill inspired by iOS Dynamic Island with inline equalizer bars, pause art shrink, hover controls, and spring bounce.",
                 {0xFF, 0x23, 0x25, 0x2E}, {0xFF, 0x5C, 0xC8, 0xFF}},
                {L"fluent_acrylic",
                 L"Fluent Acrylic (Windows 11)",
                 ru ? L"Классический сбалансированный акрил Windows 11 с аккуратной световой рамкой, стандартным расположением кнопок и мягкой плавной анимацией."
                    : L"Balanced native Windows 11 Acrylic surface with subtle elevation border, always-visible transport buttons, and smooth Fluent transitions.",
                 {0xFF, 0x00, 0x78, 0xD4}, {0xFF, 0x4C, 0xC2, 0xFF}},
                {L"minimal_solid",
                 L"Minimal Solid (No Blur)",
                 ru ? L"Строгий матовый плотный цвет без размытия и свечений, раздельные капсулы и мгновенный отклик."
                    : L"Clean opaque matte surface with zero blur, separate capsules, crisp typography, and snappy transitions.",
                 {0xFF, 0x3A, 0x3F, 0x4B}, {0xFF, 0x6C, 0x75, 0x86}}
            };

            for (const auto& pr : presets) {
                const bool isCurrent = (s.activePreset == pr.id);
                Border pCard;
                pCard.CornerRadius({10, 10, 10, 10});
                pCard.Padding({14, 12, 14, 12});
                pCard.BorderThickness({1.5, 1.5, 1.5, 1.5});
                pCard.Background(MakeBrush(isCurrent
                    ? winrt::Windows::UI::Color{0x24, pal.accent.R, pal.accent.G, pal.accent.B}
                    : pal.chipIdleBg));
                pCard.BorderBrush(MakeBrush(isCurrent ? pal.accent : pal.chipBorder));

                Grid g;
                ColumnDefinition gc0; gc0.Width({1.0, GridUnitType::Auto});
                ColumnDefinition gc1; gc1.Width({1.0, GridUnitType::Star});
                g.ColumnDefinitions().Append(gc0);
                g.ColumnDefinitions().Append(gc1);

                Border badge;
                badge.Width(38);
                badge.Height(38);
                badge.CornerRadius({10, 10, 10, 10});
                badge.Margin({0, 0, 14, 0});
                badge.VerticalAlignment(VerticalAlignment::Center);
                badge.Background(MakeLinearGradient({0, 0}, {1, 1}, {{0.0, pr.c1}, {1.0, pr.c2}}));
                Grid::SetColumn(badge, 0);
                g.Children().Append(badge);

                StackPanel tc;
                tc.Spacing(2);
                TextBlock tt;
                tt.Text(isCurrent ? (pr.title + (ru ? L"  •  Активен" : L"  •  Active")) : pr.title);
                tt.FontFamily(FontFamily(L"Segoe UI Variable Display"));
                tt.FontSize(14.0);
                tt.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                tt.Foreground(MakeBrush(pal.textPrimary));
                tc.Children().Append(tt);

                TextBlock td;
                td.Text(pr.desc);
                td.FontFamily(FontFamily(L"Segoe UI Variable Display"));
                td.FontSize(11.5);
                td.Foreground(MakeBrush(pal.textSecondary));
                td.TextWrapping(TextWrapping::Wrap);
                tc.Children().Append(td);
                Grid::SetColumn(tc, 1);
                g.Children().Append(tc);

                pCard.Child(g);
                const std::wstring pid = pr.id;
                pCard.PointerReleased([pid, mutateSettings, invokeRender](auto const&, Input::PointerRoutedEventArgs const& e) {
                    mutateSettings(true, [pid](IslandSettings& st) { ApplyVisualPreset(st, pid); });
                    invokeRender(0);
                    e.Handled(true);
                });
                body.Children().Append(pCard);
            }
        } else if (tabIdx == 1) {
            // ==================== TAB 1: ISLAND & SURFACE ====================
            pageHeader.Text(ru ? L"Островок и поверхность" : L"Island Position & Surface");

            StackPanel posBody;
            page.Children().Append(MakeStudioSectionCard(
                pal,
                ru ? L"Расположение и геометрия капсулы" : L"Placement & Geometry",
                ru ? L"Настройка позиции на панели задач, режима капсул и радиуса скругления."
                   : L"Control taskbar anchor, capsule grouping, height, and corner radius.",
                posBody));

            posBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Позиция на панели задач" : L"Taskbar Position",
                {{L"taskbar_left_edge", ru ? L"Слева" : L"Left Edge"},
                 {L"taskbar_center_edge", ru ? L"По центру" : L"Center"},
                 {L"taskbar_right_edge", ru ? L"Справа" : L"Right Edge"},
                 {L"tray_left", ru ? L"Трей (слева)" : L"Tray Left"},
                 {L"tray_right", ru ? L"Трей (справа)" : L"Tray Right"}},
                s.position,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.position = v; });
                }));

            posBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Режим группировки модулей" : L"Capsule Grouping Mode",
                {{L"unified", ru ? L"Единый островок (общая капсула)" : L"Unified Pill"},
                 {L"separate", ru ? L"Раздельные капсулы (Плеер и VPN отдельно)" : L"Separate Pills"}},
                s.capsuleMode,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.capsuleMode = v; });
                }));

            posBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Порядок модулей на островке" : L"Modules Order",
                {{L"media_first", ru ? L"Плеер → VPN" : L"Media → VPN"},
                 {L"vpn_first", ru ? L"VPN → Плеер" : L"VPN → Media"}},
                s.moduleOrder,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.moduleOrder = v; });
                }));

            posBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Высота островка" : L"Island Height", 28, 46, 1, s.islandHeight, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.islandHeight = v; }); }));

            posBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Скругление углов островка" : L"Corner Radius", 0, 23, 1, s.islandCornerRadius, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.islandCornerRadius = v; }); }));

            posBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Отступ от края панели задач" : L"Outer Edge Margin", 0, 120, 1, s.edgeMargin, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.edgeMargin = v; }); }));

            posBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Расстояние между Плеером и VPN" : L"Spacing Between Media & VPN", 0, 24, 1, s.moduleSpacing, L" px",
                [mutateSettings](int v) { mutateSettings(false, [v](IslandSettings& st) { st.moduleSpacing = v; }); }));

            posBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Вертикальный разделитель между модулями" : L"Show Divider Between Modules",
                ru ? L"Отображается только когда одновременно активны плеер и VPN." : L"Shown only when both Media and VPN are visible.",
                s.showModuleDivider,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.showModuleDivider = v; }); }));

            StackPanel surfBody;
            page.Children().Append(MakeStudioSectionCard(
                pal,
                ru ? L"Материал и эффекты стекла" : L"Surface Material & Glass",
                ru ? L"От полностью прозрачного безрамочного вида до преломляющего Liquid Glass."
                   : L"From clean borderless transparency to refractive Liquid Glass.",
                surfBody));

            surfBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Стиль поверхности" : L"Background Material",
                {{L"liquid_glass", L"Liquid Glass"},
                 {L"transparent", ru ? L"Прозрачный (без заливки)" : L"Transparent Borderless"},
                 {L"pure_blur", ru ? L"Чистый блюр" : L"Pure Blur"},
                 {L"acrylic", L"Fluent Acrylic"},
                 {L"frosted", L"Frosted Glass"},
                 {L"fluent_card", ru ? L"Карточка Win11" : L"Fluent Card"},
                 {L"contrast", ru ? L"Контрастный" : L"Dynamic Contrast"},
                 {L"accent", ru ? L"Акцентное стекло" : L"Accent Glass"},
                 {L"solid", ru ? L"Сплошной цвет" : L"Solid Color"}},
                s.backgroundStyle,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.backgroundStyle = v; });
                }));

            surfBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Плотность / непрозрачность тонировки" : L"Tint Density / Opacity", 5, 100, 1, s.backgroundOpacity, L"%",
                [mutateSettings](int v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.backgroundOpacity = v; });
                }));

            surfBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Световой блик / рамка по контуру" : L"Specular Rim / Elevation Border",
                ru ? L"Для Liquid Glass создаёт диагональное преломление по краям." : L"Draws a refractive diagonal rim highlight in Liquid Glass mode.",
                s.showBorder,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.showBorder = v; }); }));

            surfBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Объёмная тень (ThemeShadow)" : L"Floating Shadow (ThemeShadow)", L"",
                s.enableShadow,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.enableShadow = v; }); }));

            surfBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Лёгкое окрашивание стекла под обложку трека" : L"Subtle Cover-Art Ambient Tint",
                ru ? L"В режимах Liquid Glass и Акцентного стекла добавляет оттенок текущей обложки." : L"Tints Liquid Glass / Accent Glass subtly with the active album cover color.",
                s.islandCoverTint,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.islandCoverTint = v; }); }));

            surfBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Цвет фона (\"auto\" или #RRGGBB)" : L"Custom Tint Color (\"auto\" or #RRGGBB)",
                s.backgroundColorRaw, true, true,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.backgroundColorRaw = v; });
                }));
        } else if (tabIdx == 2) {
            // ==================== TAB 2: TASKBAR MEDIA PLAYER ====================
            pageHeader.Text(ru ? L"Мини-плеер на панели задач" : L"Taskbar Media Player");

            StackPanel ctrlBody;
            page.Children().Append(MakeStudioSectionCard(
                pal,
                ru ? L"Поведение кнопок и элементы" : L"Controls Reveal & Elements",
                ru ? L"Настройте выезд кнопок при наведении (слева или справа) и отображаемые элементы."
                   : L"Configure hover-only reveal controls (left or right) and visible buttons.",
                ctrlBody));

            ctrlBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Режим отображения кнопок управления" : L"Transport Buttons Visibility",
                {{L"always", ru ? L"Всегда видны" : L"Always Visible"},
                 {L"hover", ru ? L"Выезжают только при наведении" : L"Reveal on Hover"},
                 {L"hidden", ru ? L"Скрыты" : L"Hidden"}},
                s.mediaControlsReveal,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.mediaControlsReveal = v; });
                }));

            ctrlBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Сторона расположения кнопок" : L"Buttons Position",
                {{L"right", ru ? L"Справа от текста" : L"Right of Track Info"},
                 {L"left", ru ? L"Слева от обложки" : L"Left of Cover Art"}},
                s.mediaControlsSide,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.mediaControlsSide = v; });
                }));

            ctrlBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Задержка раскрытия кнопок при наведении" : L"Hover-Reveal Activation Delay",
                0, 1500, 50, s.mediaHoverDelayMs, L" ms",
                [mutateSettings](int v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.mediaHoverDelayMs = v; });
                }));

            ctrlBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Обложка трека" : L"Show Album Cover Art", L"", s.mediaShowAlbumArt,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaShowAlbumArt = v; }); }));

            ctrlBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Название трека" : L"Show Track Title", L"", s.mediaShowTitle,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaShowTitle = v; }); }));

            ctrlBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Имя исполнителя" : L"Show Artist Name", L"", s.mediaShowArtist,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaShowArtist = v; }); }));

            ctrlBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Кнопки Пред. / Пауза / След." : L"Show Prev / Play-Pause / Next", L"", s.mediaShowPlaybackBtns,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaShowPlaybackBtns = v; }); }));

            ctrlBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Кнопка «Перемешать» (Shuffle)" : L"Show Shuffle Button", L"", s.mediaShowShuffleBtn,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaShowShuffleBtn = v; }); }));

            ctrlBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Кнопка «Повтор» (Repeat)" : L"Show Repeat Button", L"", s.mediaShowRepeatBtn,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaShowRepeatBtn = v; }); }));

            ctrlBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Кнопка «В библиотеку» (ВК)" : L"Show Add to Library Button (VK)", L"", s.mediaShowLikeBtn,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaShowLikeBtn = v; }); }));

            ctrlBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Порядок кнопок" : L"Button Order", s.mediaButtonOrder, false, false,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.mediaButtonOrder = v; });
                }));

            StackPanel layBody;
            page.Children().Append(MakeStudioSectionCard(
                pal,
                ru ? L"Пропорции, типографика и цвета" : L"Proportions, Typography & Colors", L"", layBody));

            layBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Размер обложки" : L"Cover Art Size", 18, 36, 1, s.mediaArtSize, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaArtSize = v; }); }));

            layBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Скругление обложки" : L"Cover Art Corner Radius", 0, 18, 1, s.mediaArtRadius, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaArtRadius = v; }); }));

            layBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Адаптивная ширина обложки (16:9 для видео)" : L"Adaptive 16:9 Cover Width", L"",
                s.mediaAdaptiveArtWidth,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaAdaptiveArtWidth = v; }); }));

            layBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Пружинное уменьшение обложки на паузе" : L"Shrink Cover Art Slightly When Paused", L"",
                s.mediaShrinkArtOnPause,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.mediaShrinkArtOnPause = v; }); }));

            layBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Ширина текстового блока" : L"Track Text Width", 70, 260, 2, s.mediaTextWidth, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaTextWidth = v; }); }));

            layBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Отступ между элементами" : L"Element Spacing", 3, 20, 1, s.mediaElementSpacing, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaElementSpacing = v; }); }));

            layBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Одинаковые внутренние отступы слева и справа" : L"Symmetric Left & Right Padding",
                ru ? L"Если выключено, отступы слева и справа настраиваются независимо." : L"Turn off to set left and right paddings independently.",
                s.mediaPadSync,
                [mutateSettings, invokeRender](bool v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.mediaPadSync = v; });
                    invokeRender(2);
                }));

            layBody.Children().Append(MakeStudioSliderRow(
                pal, s.mediaPadSync
                    ? (ru ? L"Внутренний отступ по бокам (слева и справа)" : L"Horizontal Inner Padding (Left & Right)")
                    : (ru ? L"Внутренний отступ слева" : L"Inner Left Padding"),
                0, 24, 1, s.mediaPadLeft, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaPadLeft = v; }); }));

            if (!s.mediaPadSync) {
                layBody.Children().Append(MakeStudioSliderRow(
                    pal, ru ? L"Внутренний отступ справа" : L"Inner Right Padding",
                    0, 24, 1, s.mediaPadRight, L" px",
                    [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaPadRight = v; }); }));
            }

            layBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Шрифт названия" : L"Title Font Size", 9, 17, 1, s.mediaTitleFontSize, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaTitleFontSize = v; }); }));

            layBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Шрифт исполнителя" : L"Artist Font Size", 8, 15, 1, s.mediaArtistFontSize, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaArtistFontSize = v; }); }));

            layBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Бегущая строка для длинного названия" : L"Smooth Marquee for Title", L"",
                s.mediaTitleMarquee,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaTitleMarquee = v; }); }));

            layBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Бегущая строка для исполнителя" : L"Smooth Marquee for Artist", L"",
                s.mediaArtistMarquee,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaArtistMarquee = v; }); }));

            layBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Подсветка при наведении" : L"Hover Highlight Plate",
                {{L"subtle", ru ? L"Мягкая деликатная" : L"Subtle"},
                 {L"auto", ru ? L"Плитка Win11" : L"Win11 Tile"},
                 {L"off", ru ? L"Выключена (чистый фон)" : L"Off (Borderless)"}},
                s.mediaHoverEffect,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.mediaHoverEffect = v; });
                }));

            layBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Режим цветов текста и акцента" : L"Color Mode",
                {{L"auto", ru ? L"Авто (по теме Windows)" : L"Auto Theme"},
                 {L"cover", ru ? L"Акцент из обложки трека" : L"Cover-Art Accent"},
                 {L"custom", ru ? L"Свои цвета" : L"Custom Colors"}},
                s.mediaColorMode,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.mediaColorMode = v; });
                }));

            layBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Базовый акцентный цвет" : L"Accent Color", ColorToHex(s.mediaAccentColor), true, false,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.mediaAccentColor = ParseColor(v, st.mediaAccentColor); });
                }));

            layBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Свой цвет названия" : L"Custom Title Color", ColorToHex(s.mediaTextColor), true, false,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.mediaTextColor = ParseColor(v, st.mediaTextColor); });
                }));

            layBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Свой цвет исполнителя" : L"Custom Artist Color", ColorToHex(s.mediaArtistColor), true, false,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.mediaArtistColor = ParseColor(v, st.mediaArtistColor); });
                }));

            layBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Клик по обложке трека на панели задач" : L"Left-Click on Taskbar Cover Art",
                {{L"popup", ru ? L"Открыть большой плеер" : L"Open Popup Player"},
                 {L"play_pause", ru ? L"Пауза / Воспроизвести" : L"Play / Pause"}},
                s.mediaArtClickAction,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.mediaArtClickAction = v; });
                }));

            layBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Действие колеса мыши над плеером" : L"Mouse Wheel Action",
                {{L"none", ru ? L"Выкл" : L"None"},
                 {L"track", ru ? L"След. / Пред. трек" : L"Next / Prev Track"},
                 {L"session", ru ? L"Сменить источник медиа" : L"Switch Media Source"}},
                s.mediaWheelAction,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.mediaWheelAction = v; });
                }));
        } else if (tabIdx == 3) {
            // ==================== TAB 3: FULL-VIEW POPUP PLAYER ====================
            pageHeader.Text(ru ? L"Большой всплывающий плеер" : L"Full-View Popup Player");

            StackPanel winBody;
            page.Children().Append(MakeStudioSectionCard(
                pal,
                ru ? L"Стекло, суб-карточка и свечение" : L"Glass Surface, Sub-Card & Glow",
                ru ? L"Стабильный Composition HostBackdrop блюр на всех мониторах, режим Liquid Glass и внутренняя подложка."
                   : L"Focus-independent multi-monitor HostBackdrop blur, Liquid Glass refraction, and inner sub-card.",
                winBody));

            winBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Открывать большой плеер по клику на обложку / текст" : L"Open Popup on Left-Click", L"",
                s.mediaEnableMiniPlayer,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.mediaEnableMiniPlayer = v; }); }));

            winBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Материал окна большого плеера" : L"Popup Window Material",
                {{L"liquid_glass", L"Liquid Glass"},
                 {L"pure_blur", ru ? L"Чистое размытие" : L"Pure Blur"},
                 {L"translucent", L"Translucent"},
                 {L"acrylic", L"Fluent Acrylic"},
                 {L"frosted", L"Frosted Glass"},
                 {L"smoke", ru ? L"Тёмное стекло" : L"Smoked Glass"},
                 {L"accent_glass", ru ? L"Под цвет обложки" : L"Cover-Tinted Glass"},
                 {L"solid", ru ? L"Сплошной без блюра" : L"Solid (No Blur)"}},
                s.miniPlayerWindowStyle,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) {
                        st.miniPlayerWindowStyle = v;
                    });
                }));

            winBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Плотность тонировки окна" : L"Window Tint Density", 4, 98, 1, s.miniPlayerTintOpacity, L"%",
                [mutateSettings](int v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerTintOpacity = v; });
                }));

            winBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Внутренняя стеклянная суб-карточка под кнопками" : L"Inner Frosted Glass Sub-Card",
                ru ? L"Оборачивает название, прогресс-бар и кнопки управления в отдельную матовую капсулу."
                   : L"Wraps track info, seek bar, and controls inside a nested frosted glass panel.",
                s.miniPlayerInnerSubCard,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerInnerSubCard = v; }); }));

            winBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Анимация появления большого плеера" : L"Popup Open Animation",
                {{L"immersive_spring", ru ? L"Живая пружина (Spring)" : L"Immersive Spring"},
                 {L"fluent_smooth", ru ? L"Плавный Fluent" : L"Fluent Smooth"},
                 {L"snappy", ru ? L"Быстрая" : L"Snappy"},
                 {L"off", ru ? L"Выключена" : L"Disabled"}},
                s.miniPlayerOpenAnim,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerOpenAnim = v; });
                }));

            winBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Авто-акцент и подсветка под цвет обложки" : L"Auto-Extract Cover Art Color & Aura", L"",
                s.miniPlayerAutoCoverAccent,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerAutoCoverAccent = v; }); }));

            winBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Мягкое свечение (glow) полосы прогресса" : L"Glowing Seek Bar", L"",
                s.miniPlayerSeekGlow,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerSeekGlow = v; }); }));

            winBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Преломляющая рамка вокруг окна" : L"Show Window Rim Border", L"",
                s.miniPlayerShowBorder,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerShowBorder = v; }); }));

            winBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Ширина окна" : L"Popup Width", 260, 420, 4, s.miniPlayerWidth, L" px",
                [mutateSettings](int v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerWidth = v; }); }));

            winBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Скругление окна" : L"Window Corner Radius", 8, 30, 1, s.miniPlayerCornerRadius, L" px",
                [mutateSettings](int v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerCornerRadius = v; }); }));

            winBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Скругление большой обложки" : L"Cover Art Corner Radius", 4, 26, 1, s.miniPlayerArtRadius, L" px",
                [mutateSettings](int v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerArtRadius = v; }); }));

            StackPanel elBody;
            page.Children().Append(MakeStudioSectionCard(
                pal, ru ? L"Элементы и позиция на экране" : L"Elements & Screen Placement", L"", elBody));

            elBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Адаптивные пропорции обложки (1:1 / 16:9)" : L"Adaptive Cover Aspect Ratio", L"",
                s.miniPlayerAdaptiveArt,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerAdaptiveArt = v; }); }));

            elBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Переключатель источников медиа" : L"Show Media Source Switcher", L"",
                s.miniPlayerShowSessionBar,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerShowSessionBar = v; }); }));

            elBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Полоса перемотки и таймкоды" : L"Show Seek Bar & Timestamps", L"",
                s.miniPlayerShowSeekBar,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerShowSeekBar = v; }); }));

            elBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Кнопки Шафл и Повтор" : L"Show Shuffle & Repeat", L"",
                s.miniPlayerShowShuffle && s.miniPlayerShowRepeat,
                [mutateSettings](bool v) {
                    mutateSettings(false, [v](IslandSettings& st) {
                        st.miniPlayerShowShuffle = v;
                        st.miniPlayerShowRepeat = v;
                    });
                }));

            elBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Кнопка настроек (⚙) внутри плеера" : L"Show Settings Button (⚙) in Popup", L"",
                s.miniPlayerShowGearBtn,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerShowGearBtn = v; }); }));

            elBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Привязка окна при открытии" : L"Popup Placement",
                {{L"near", ru ? L"Прямо над плеером" : L"Above Player"},
                 {L"screen", ru ? L"Фиксированный угол экрана" : L"Fixed Screen Corner"}},
                s.miniPlayerPlacement,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerPlacement = v; });
                }));

            elBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Отступ от панели задач" : L"Gap from Taskbar", 0, 48, 1, s.miniPlayerTaskbarGap, L" px",
                [mutateSettings](int v) { mutateSettings(false, [v](IslandSettings& st) { st.miniPlayerTaskbarGap = v; }); }));
        } else if (tabIdx == 4) {
            // ==================== TAB 4: AUDIO VISUALIZER & MOTION ====================
            pageHeader.Text(ru ? L"Аудио-визуализатор и физика анимаций" : L"Audio Visualizer & Motion Physics");

            StackPanel animBody;
            page.Children().Append(MakeStudioSectionCard(
                pal,
                ru ? L"Иммерсивность и физика движения" : L"Motion & Spring Physics",
                ru ? L"Управляет пружинным раскрытием островка, выездом кнопок по ховеру, откликом нажатий и открытием большого плеера."
                   : L"Controls spring bounce on island morphs, hover controls, button presses, and popup opening.",
                animBody));

            animBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Профиль анимаций" : L"Animation Profile",
                {{L"immersive_spring", ru ? L"Живая пружина (Immersive Spring)" : L"Immersive Spring"},
                 {L"fluent_smooth", ru ? L"Мягкий Fluent" : L"Fluent Smooth"},
                 {L"snappy", ru ? L"Быстрый и резкий" : L"Snappy"},
                 {L"off", ru ? L"Без анимаций" : L"Disabled"}},
                s.animationProfile,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.animationProfile = v; });
                }));

            StackPanel visWhereBody;
            page.Children().Append(MakeStudioSectionCard(
                pal,
                ru ? L"Расположение аудио-визуализатора (WASAPI)" : L"Audio Visualizer Placement",
                ru ? L"Захватывает системный звук в реальном времени и потребляет 0% CPU на паузе или в выключенном состоянии."
                   : L"Real-time WASAPI loopback spectrum with 0% CPU overhead when paused or disabled.",
                visWhereBody));

            visWhereBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Включить визуализатор на панели задач" : L"Enable Visualizer on Taskbar Island", L"",
                s.visTaskbarEnabled,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.visTaskbarEnabled = v; }); }));

            visWhereBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Позиция на панели задач" : L"Taskbar Visualizer Mode",
                {{L"inline", ru ? L"Компактно рядом с текстом" : L"Inline Next to Text"},
                 {L"background", ru ? L"Фоном внутри капсулы" : L"Capsule Background"},
                 {L"art_glow", ru ? L"Пульсация вокруг обложки" : L"Cover Beat Aura"}},
                s.visTaskbarPlacement,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.visTaskbarPlacement = v; });
                }));

            visWhereBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Стиль визуализатора на панели задач" : L"Taskbar Visualizer Style",
                {{L"bars", ru ? L"Классические столбики" : L"Spectrum Bars"},
                 {L"mirrored", ru ? L"Симметричный по центру" : L"Mirrored Center"},
                 {L"wave", ru ? L"Плавная звуковая волна" : L"Smooth Wave"}},
                s.visTaskbarStyle,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.visTaskbarStyle = v; });
                }));

            visWhereBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Ширина фонового визуализатора панели" : L"Taskbar Background Visualizer Width",
                {{L"full", ru ? L"Вся ширина капсулы (включая ховер)" : L"Full Capsule Width (incl. hover)"},
                 {L"text", ru ? L"Только по ширине текста" : L"Text Block Width Only"}},
                s.visTaskbarBgScope,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.visTaskbarBgScope = v; });
                }));

            visWhereBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Ширина компактного визуализатора панели" : L"Taskbar Inline Visualizer Width",
                18, 80, 2, s.visTaskbarWidth, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.visTaskbarWidth = v; }); }));

            visWhereBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Включить визуализатор в большом плеере" : L"Enable Visualizer in Popup Player", L"",
                s.visPopupEnabled,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.visPopupEnabled = v; }); }));

            visWhereBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Позиция в большом плеере" : L"Popup Visualizer Placement",
                {{L"below_art", ru ? L"Под обложкой" : L"Below Cover Art"},
                 {L"over_art", ru ? L"Внутри обложки" : L"Inside Cover Art"},
                 {L"subcard_bg", ru ? L"Фоном суб-карточки" : L"Sub-Card Background"}},
                s.visPopupPlacement,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.visPopupPlacement = v; });
                }));

            visWhereBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Стиль визуализатора в большом плеере" : L"Popup Visualizer Style",
                {{L"mirrored", ru ? L"Симметричный по центру" : L"Mirrored Center"},
                 {L"bars", ru ? L"Классические столбики" : L"Spectrum Bars"},
                 {L"wave", ru ? L"Плавная звуковая волна" : L"Smooth Wave"}},
                s.visPopupStyle,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.visPopupStyle = v; });
                }));

            visWhereBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Выравнивание «Внутри обложки»" : L"Inside Cover Art Alignment",
                {{L"bottom", ru ? L"Снизу" : L"Bottom"},
                 {L"center", ru ? L"По центру" : L"Center"},
                 {L"full", ru ? L"На всю высоту обложки" : L"Full Cover Height"}},
                s.visOverArtAlign,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.visOverArtAlign = v; });
                }));

            visWhereBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Высота визуализатора в большом плеере" : L"Popup Visualizer Height",
                16, 260, 4, s.visPopupHeight, L" px",
                [mutateSettings](int v) { mutateSettings(false, [v](IslandSettings& st) { st.visPopupHeight = v; }); }));

            visWhereBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Вплотную к краям без отступов" : L"Edge-to-Edge (No Padding)",
                ru ? L"Убирает отступы у визуализатора внутри обложки и на фоне суб-карточки."
                   : L"Removes inner margins for Inside Cover and Sub-Card Background placements.",
                s.visPopupEdgeToEdge,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.visPopupEdgeToEdge = v; }); }));

            StackPanel visStyleBody;
            page.Children().Append(MakeStudioSectionCard(
                pal, ru ? L"Параметры спектра, ширина полос и цвет" : L"Spectrum Tuning, Bar Width & Color", L"", visStyleBody));

            visStyleBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Количество полос спектра" : L"Band / Bar Count", 4, 28, 1, s.visBarCount, L"",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.visBarCount = v; }); }));

            visStyleBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Ширина столбика (0 = авто)" : L"Bar Width (0 = auto)", 0, 14, 1, s.visBarWidth, L" px",
                [mutateSettings](int v) { mutateSettings(true, [v](IslandSettings& st) { st.visBarWidth = v; }); }));

            visStyleBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Чувствительность" : L"Sensitivity", 25, 280, 5, s.visSensitivity, L"%",
                [mutateSettings](int v) { mutateSettings(false, [v](IslandSettings& st) { st.visSensitivity = v; }); }));

            visStyleBody.Children().Append(MakeStudioSliderRow(
                pal, ru ? L"Плавность затухания (сглаживание)" : L"Smoothing / Gravity", 15, 92, 1, s.visSmoothing, L"%",
                [mutateSettings](int v) { mutateSettings(false, [v](IslandSettings& st) { st.visSmoothing = v; }); }));

            visStyleBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Цвет визуализатора" : L"Visualizer Color",
                {{L"cover", ru ? L"Авто из обложки" : L"Cover Art"},
                 {L"accent", ru ? L"Акцентный" : L"Accent"},
                 {L"text", ru ? L"Цвет текста" : L"Text Color"},
                 {L"gradient", ru ? L"Градиент" : L"Gradient"},
                 {L"custom", ru ? L"Свой цвет" : L"Custom"}},
                s.visColorMode,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.visColorMode = v; });
                }));

            visStyleBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Свой / дополнительный цвет спектра" : L"Custom Visualizer Color",
                ColorToHex(s.visCustomColor), true, false,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.visCustomColor = ParseColor(v, st.visCustomColor); });
                }));

            visStyleBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Плавное скрытие визуализатора на паузе" : L"Auto-Hide Visualizer When Paused", L"",
                s.visHideWhenPaused,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.visHideWhenPaused = v; }); }));
        } else {
            // ==================== TAB 5: VPN BUTTON APPEARANCE ====================
            pageHeader.Text(ru ? L"Внешний вид и поведение кнопки VPN" : L"WireGuard VPN Button Appearance");

            StackPanel vpnBody;
            page.Children().Append(MakeStudioSectionCard(
                pal,
                ru ? L"Форма, иконка и текст" : L"Shape, Icon & Label",
                ru ? L"Кнопка автоматически центрируется без лишнего левого отступа, когда плеер не воспроизводит медиа."
                   : L"Symmetrically aligned with zero phantom left offset when no media is playing.",
                vpnBody));

            vpnBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Размер и пропорции кнопки" : L"Button Shape",
                {{L"square", ru ? L"Квадратная 1:1 (идеально для иконки)" : L"Square 1:1"},
                 {L"compact", ru ? L"Компактная" : L"Compact"},
                 {L"normal", ru ? L"Стандартная" : L"Normal"},
                 {L"wide", ru ? L"Широкая" : L"Wide"}},
                s.vpnButtonSize,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.vpnButtonSize = v; });
                }));

            vpnBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Показывать векторную иконку" : L"Show Vector Icon", L"", s.showIcon,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.showIcon = v; }); }));

            const std::vector<ChoiceOption> iconOpts = {
                {L"shield_solid", ru ? L"Щит (залитый)" : L"Shield Solid"},
                {L"shield", ru ? L"Щит (контур)" : L"Shield Outline"},
                {L"shield_check_solid", ru ? L"Щит с галочкой" : L"Shield Check"},
                {L"globe", ru ? L"Глобус" : L"Globe"},
                {L"world", ru ? L"Планета" : L"World"},
                {L"cloud_check", ru ? L"Облако" : L"Cloud Check"},
                {L"database", ru ? L"Сервер" : L"Server"},
                {L"physics", ru ? L"Атом" : L"Atom"}
            };

            vpnBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Иконка (VPN включен)" : L"Connected Icon", iconOpts, s.iconConnected,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.iconConnected = v; });
                }));

            vpnBody.Children().Append(MakeStudioChoiceChips(
                pal, ru ? L"Иконка (VPN выключен)" : L"Disconnected Icon", iconOpts, s.iconDisconnected,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.iconDisconnected = v; });
                }));

            vpnBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Показывать текстовую подпись" : L"Show Text Label", L"", s.showText,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.showText = v; }); }));

            vpnBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Текст (Включен)" : L"Connected Text", s.textConnected, false, false,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.textConnected = v; });
                }));

            vpnBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Текст (Выключен)" : L"Disconnected Text", s.textDisconnected, false, false,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(true, [v](IslandSettings& st) { st.textDisconnected = v; });
                }));

            vpnBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Точка-индикатор статуса" : L"Show Status Dot", L"", s.showStatusDot,
                [mutateSettings](bool v) { mutateSettings(true, [v](IslandSettings& st) { st.showStatusDot = v; }); }));

            vpnBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Цвет индикатора (Включен)" : L"Connected Dot Color", ColorToHex(s.colorConnected), true, false,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.colorConnected = ParseColor(v, st.colorConnected); });
                }));

            vpnBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Цвет иконки Включен (\"auto\" или #HEX)" : L"Connected Icon Color",
                s.iconColorConnectedRaw, true, true,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.iconColorConnectedRaw = v; });
                }));

            vpnBody.Children().Append(MakeStudioTextOrColorRow(
                pal, ru ? L"Цвет иконки Выключен (\"auto\" или #HEX)" : L"Disconnected Icon Color",
                s.iconColorDisconnectedRaw, true, true,
                [mutateSettings](const std::wstring& v) {
                    mutateSettings(false, [v](IslandSettings& st) { st.iconColorDisconnectedRaw = v; });
                }));

            vpnBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Уведомления при смене статуса VPN" : L"Show Tray Notification on State Change", L"",
                s.showNotifications,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.showNotifications = v; }); }));

            vpnBody.Children().Append(MakeStudioToggleRow(
                pal, ru ? L"Всплывающая подсказка при наведении" : L"Show Tooltip on Hover", L"",
                s.showTooltip,
                [mutateSettings](bool v) { mutateSettings(false, [v](IslandSettings& st) { st.showTooltip = v; }); }));
        }

        pageHost.Child(page);
    };

    updateNavHighlight(navItemsCol, 0);
    (*renderTabFn)(pageHost, 0);
    return root;
}

struct SettingsWndContext {
    HWND hXamlChild = nullptr;
};

LRESULT CALLBACK SettingsStudioWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* ctx = reinterpret_cast<SettingsWndContext*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    switch (msg) {
        case WM_NCCREATE: {
            const auto* cs = reinterpret_cast<const CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            break;
        }
        case WM_SIZE: {
            if (ctx && ctx->hXamlChild && IsWindow(ctx->hXamlChild)) {
                RECT rc{};
                GetClientRect(hWnd, &rc);
                SetWindowPos(ctx->hXamlChild, nullptr, 0, 0,
                             rc.right - rc.left, rc.bottom - rc.top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
            return 0;
        }
        case WM_SETFOCUS: {
            if (ctx && ctx->hXamlChild && IsWindow(ctx->hXamlChild)) {
                SetFocus(ctx->hXamlChild);
            }
            return 0;
        }
        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            g_settingsHwnd.store(nullptr);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

HINSTANCE GetThisModInstance() {
    HMODULE hm = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetThisModInstance),
        &hm);
    return hm;
}

DWORD WINAPI SettingsWindowThreadProc(void*) {
    g_settingsThreadId.store(GetCurrentThreadId());
    if (g_unloading.load()) {
        g_settingsThreadId.store(0);
        return 0;
    }

    winrt::init_apartment(winrt::apartment_type::single_threaded);
    const HINSTANCE hModInst = GetThisModInstance();
    bool classRegistered = false;
    {
        try {
            auto xamlMgr = Hosting::WindowsXamlManager::InitializeForCurrentThread();
            Hosting::DesktopWindowXamlSource desktopSource;
            t_studioXamlSource = &desktopSource;

            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = SettingsStudioWndProc;
            wc.hInstance = hModInst;
            wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
            wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
            wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
            wc.lpszClassName = kSettingsWndClass;
            if (RegisterClassExW(&wc) != 0) {
                classRegistered = true;
            } else {
                Wh_Log(L"Failed to register Studio window class (err=%lu)", GetLastError());
            }

            const UINT dpi = GetDpiForSystem();
            const double scale = (dpi > 0) ? (static_cast<double>(dpi) / 96.0) : 1.0;
            const int winW = static_cast<int>(std::lround(940.0 * scale));
            const int winH = static_cast<int>(std::lround(660.0 * scale));

            int posX = CW_USEDEFAULT, posY = CW_USEDEFAULT;
            POINT cursor{};
            if (GetCursorPos(&cursor)) {
                HMONITOR hMon = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
                MONITORINFO mi{};
                mi.cbSize = sizeof(mi);
                if (hMon && GetMonitorInfoW(hMon, &mi)) {
                    posX = mi.rcWork.left + ((mi.rcWork.right - mi.rcWork.left) - winW) / 2;
                    posY = mi.rcWork.top + ((mi.rcWork.bottom - mi.rcWork.top) - winH) / 2;
                }
            }

            SettingsWndContext wndCtx{};
            const wchar_t* title = IsRussianUi()
                ? L"Usagi Island Studio — Настройки островка"
                : L"Usagi Island Studio — Island Settings";
            HWND hWnd = (classRegistered && !g_unloading.load())
                ? CreateWindowExW(
                    WS_EX_NOREDIRECTIONBITMAP,
                    kSettingsWndClass,
                    title,
                    WS_OVERLAPPEDWINDOW,
                    posX, posY, winW, winH,
                    nullptr, nullptr, hModInst, &wndCtx)
                : nullptr;

            if (hWnd) {
                g_settingsHwnd.store(hWnd);

                const BOOL dark = IsSystemLightTheme() ? FALSE : TRUE;
                DwmSetWindowAttribute(hWnd, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &dark, sizeof(dark));
                const int micaBackdrop = 2; // DWMSBT_MAINWINDOW
                DwmSetWindowAttribute(hWnd, 38 /*DWMWA_SYSTEMBACKDROP_TYPE*/, &micaBackdrop, sizeof(micaBackdrop));

                auto native = desktopSource.as<IDesktopWindowXamlSourceNative>();
                if (SUCCEEDED(native->AttachToWindow(hWnd))) {
                    native->get_WindowHandle(&wndCtx.hXamlChild);
                    desktopSource.Content(BuildStudioRootUI());

                    RECT rc{};
                    GetClientRect(hWnd, &rc);
                    if (wndCtx.hXamlChild) {
                        SetWindowPos(wndCtx.hXamlChild, nullptr, 0, 0,
                                     rc.right - rc.left, rc.bottom - rc.top, SWP_SHOWWINDOW);
                    }
                }

                ShowWindow(hWnd, SW_SHOWNORMAL);
                SetForegroundWindow(hWnd);

                auto native2 = desktopSource.try_as<IDesktopWindowXamlSourceNative2>();
                MSG msg{};
                while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
                    if (g_unloading.load()) {
                        DestroyWindow(hWnd);
                        break;
                    }
                    if (msg.message == WM_APP + 1) {
                        try { desktopSource.Content(BuildStudioRootUI()); } catch (...) {}
                        continue;
                    }
                    BOOL handled = FALSE;
                    if (native2) {
                        native2->PreTranslateMessage(&msg, &handled);
                    }
                    if (!handled) {
                        TranslateMessage(&msg);
                        DispatchMessageW(&msg);
                    }
                }
            }

            g_settingsHwnd.store(nullptr);
            t_studioXamlSource = nullptr;
            try { desktopSource.Content(nullptr); } catch (...) {}
            try { desktopSource.Close(); } catch (...) {}
            try { xamlMgr.Close(); } catch (...) {}
        } catch (...) {
            g_settingsHwnd.store(nullptr);
            t_studioXamlSource = nullptr;
        }
    }
    if (classRegistered && hModInst) {
        UnregisterClassW(kSettingsWndClass, hModInst);
    }
    g_settingsThreadId.store(0);
    winrt::uninit_apartment();
    return 0;
}

void OpenOrFocusSettingsWindow() {
    if (g_unloading.load()) return;

    if (HWND existing = g_settingsHwnd.load()) {
        if (IsWindow(existing)) {
            if (IsIconic(existing)) ShowWindow(existing, SW_RESTORE);
            SetForegroundWindow(existing);
            return;
        }
    }

    std::lock_guard<std::mutex> lock(g_settingsThreadMutex);
    if (g_settingsThread) {
        if (WaitForSingleObject(g_settingsThread, 0) == WAIT_OBJECT_0) {
            CloseHandle(g_settingsThread);
            g_settingsThread = nullptr;
        } else {
            if (HWND existing = g_settingsHwnd.load(); existing && IsWindow(existing)) {
                ShowWindow(existing, SW_RESTORE);
                SetForegroundWindow(existing);
            }
            return;
        }
    }

    g_settingsThread = CreateThread(nullptr, 0, SettingsWindowThreadProc, nullptr, 0, nullptr);
}

// ===========================================================================
// WORKER THREAD, VK BRIDGE THREAD & MEDIA WORKER THREAD
// ===========================================================================
void ShowBalloonMessage(HWND& ownerHwnd, const wchar_t* message, bool silent,
                        bool& notifActive, ULONGLONG& notifExpireTick) {
    HWND targetOwner = ownerHwnd;
    if (!targetOwner || !IsWindow(targetOwner)) {
        targetOwner = FindWindowW(L"Shell_TrayWnd", nullptr);
    }
    if (!targetOwner) return;

    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd   = targetOwner;
    nid.uID    = kNotifIconId;
    nid.uFlags = NIF_ICON | NIF_TIP | NIF_INFO;
    nid.hIcon  = LoadIconW(nullptr, IDI_SHIELD);
    wcscpy_s(nid.szTip, L"Usagi Taskbar Island — VPN");
    wcscpy_s(nid.szInfoTitle, L"Usagi Taskbar Island");
    wcsncpy_s(nid.szInfo, message ? message : L"", _TRUNCATE);
    nid.dwInfoFlags = NIIF_INFO | NIIF_RESPECT_QUIET_TIME | (silent ? NIIF_NOSOUND : 0);

    if (notifActive && ownerHwnd == targetOwner) {
        Shell_NotifyIconW(NIM_MODIFY, &nid);
    } else {
        if (notifActive && ownerHwnd && ownerHwnd != targetOwner) {
            NOTIFYICONDATAW oldNid{};
            oldNid.cbSize = sizeof(oldNid);
            oldNid.hWnd = ownerHwnd;
            oldNid.uID = kNotifIconId;
            Shell_NotifyIconW(NIM_DELETE, &oldNid);
        }
        Shell_NotifyIconW(NIM_ADD, &nid);
        Shell_NotifyIconW(NIM_MODIFY, &nid);
    }

    ownerHwnd = targetOwner;
    notifActive = true;
    notifExpireTick = GetTickCount64() + 3500;
}

void ShowBalloonNotification(HWND& ownerHwnd, bool connected, bool silent,
                             bool& notifActive, ULONGLONG& notifExpireTick) {
    const wchar_t* msg = connected
        ? (IsRussianUi() ? L"VPN включен" : L"VPN connected")
        : (IsRussianUi() ? L"VPN выключен" : L"VPN disconnected");
    ShowBalloonMessage(ownerHwnd, msg, silent, notifActive, notifExpireTick);
}

void DismissBalloonNotification(HWND& ownerHwnd, bool& notifActive) {
    if (!notifActive) return;
    if (ownerHwnd) {
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd   = ownerHwnd;
        nid.uID    = kNotifIconId;
        Shell_NotifyIconW(NIM_DELETE, &nid);
    }
    ownerHwnd = nullptr;
    notifActive = false;
}

void ExecuteToggleOnWorkerThread(const IslandSettings& s,
                                 HWND& notifOwnerHwnd, bool& notifActive, ULONGLONG& notifExpireTick) {
    if (s.wgExePath.empty() || s.configPath.empty() || s.tunnelName.empty()) {
        Wh_Log(L"WireGuard configPath or wireguardExePath is empty; skipping toggle");
        if (s.showNotifications && !g_unloading.load()) {
            ShowBalloonMessage(notifOwnerHwnd,
                               IsRussianUi() ? L"Укажите путь к .conf файлу WireGuard в настройках мода Windhawk"
                                             : L"Set your WireGuard .conf path in Windhawk mod settings",
                               s.silentNotifications, notifActive, notifExpireTick);
        }
        g_vpnState.store(VpnState::Disconnected);
        g_needsUiUpdate.store(false);
        RefreshAllHostsUi(s);
        return;
    }

    const VpnState cur = QueryVpnServiceState(s.tunnelName);
    const bool wantStop = (cur == VpnState::Connected);
    const VpnState prevStable = wantStop ? VpnState::Connected : VpnState::Disconnected;

    g_lastStableState.store(prevStable);
    g_vpnState.store(VpnState::Transitioning);
    RefreshAllHostsUi(s);

    const wchar_t* taskName = wantStop ? kTaskStopName : kTaskStartName;
    const std::wstring expectedArg = wantStop
        ? (L"/uninstalltunnelservice " + s.tunnelName)
        : s.configPath;

    const bool ranTask = TryRunScheduledTaskCom(taskName, s.wgExePath, expectedArg);

    if (!ranTask && !g_unloading.load()) {
        Wh_Log(L"Task %s missing, mismatched, or failed; falling back to UAC runas", taskName);
        const std::wstring wgParams = wantStop
            ? (L"/uninstalltunnelservice " + s.tunnelName)
            : (L"/installtunnelservice \"" + s.configPath + L"\"");

        SHELLEXECUTEINFOW sei{};
        sei.cbSize = sizeof(sei);
        sei.hwnd = FindWindowW(L"Shell_TrayWnd", nullptr);
        sei.lpVerb = L"runas";
        sei.lpFile = s.wgExePath.c_str();
        sei.lpParameters = wgParams.c_str();
        sei.nShow = SW_HIDE;
        sei.fMask = SEE_MASK_NOCLOSEPROCESS;

        if (ShellExecuteExW(&sei) && sei.hProcess) {
            bool stopped = false;
            if (g_stopEvent) {
                HANDLE waitHandles[] = {g_stopEvent, sei.hProcess};
                stopped = (WaitForMultipleObjects(2, waitHandles, FALSE, 6000) == WAIT_OBJECT_0);
            } else {
                WaitForSingleObject(sei.hProcess, 6000);
            }
            CloseHandle(sei.hProcess);
            if (stopped || g_unloading.load()) return;
        }
    }

    for (int i = 0; i < 25 && !g_unloading.load(); ++i) {
        if (g_stopEvent && WaitForSingleObject(g_stopEvent, 200) == WAIT_OBJECT_0) return;
        const VpnState st = QueryVpnServiceState(s.tunnelName);
        if ((wantStop && st == VpnState::Disconnected) ||
            (!wantStop && st == VpnState::Connected)) {
            break;
        }
    }

    const VpnState finalState = QueryVpnServiceState(s.tunnelName);
    if (finalState != VpnState::Transitioning) {
        g_lastStableState.store(finalState);
        if (finalState != prevStable && s.showNotifications && !g_unloading.load()) {
            ShowBalloonNotification(notifOwnerHwnd, finalState == VpnState::Connected,
                                    s.silentNotifications, notifActive, notifExpireTick);
        }
    }

    g_vpnState.store(finalState);
    g_needsUiUpdate.store(false);
    RefreshAllHostsUi(s);
}

void SyncMountedIslands(const IslandSettings& s, bool forceRebuild) {
    const std::vector<HWND> targetHwnds = FindTargetTaskbarWnds(s);
    const std::vector<HWND> mountedHwnds = GetMountedHwndsSnapshot();

    auto isTarget = [&](HWND h) {
        return std::find(targetHwnds.begin(), targetHwnds.end(), h) != targetHwnds.end();
    };
    auto isMounted = [&](HWND h) {
        return std::find(mountedHwnds.begin(), mountedHwnds.end(), h) != mountedHwnds.end();
    };

    if (forceRebuild) {
        for (HWND h : mountedHwnds) {
            if (IsWindow(h)) {
                RunFromWindowThread(h, [](void* raw) {
                    RemoveHostForHwndOnUiThread(reinterpret_cast<HWND>(raw));
                }, h);
            } else {
                RemoveMountedHwnd(h);
            }
        }
        for (HWND h : targetHwnds) {
            if (g_unloading.load()) return;
            RunFromWindowThread(h, [](void* raw) {
                InjectHostForHwndOnUiThread(reinterpret_cast<HWND>(raw));
            }, h);
        }
        return;
    }

    for (HWND h : mountedHwnds) {
        if (!IsWindow(h) || !isTarget(h)) {
            if (IsWindow(h)) {
                RunFromWindowThread(h, [](void* raw) {
                    RemoveHostForHwndOnUiThread(reinterpret_cast<HWND>(raw));
                }, h);
            } else {
                RemoveMountedHwnd(h);
            }
        }
    }

    for (HWND h : targetHwnds) {
        if (g_unloading.load()) return;
        if (!isMounted(h)) {
            RunFromWindowThread(h, [](void* raw) {
                InjectHostForHwndOnUiThread(reinterpret_cast<HWND>(raw));
            }, h);
        }
    }
}

DWORD WINAPI WorkerThreadProc(void*) {
    const HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HWND      notifOwnerHwnd = nullptr;
    bool      notifActive = false;
    ULONGLONG notifExpireTick = 0;

    while (!g_unloading.load()) {
        const IslandSettings s = GetSettingsSnapshot();
        const std::vector<HWND> targetHwnds = FindTargetTaskbarWnds(s);
        const std::vector<HWND> mountedHwnds = GetMountedHwndsSnapshot();

        bool allTargetsMounted = !targetHwnds.empty();
        for (HWND h : targetHwnds) {
            if (std::find(mountedHwnds.begin(), mountedHwnds.end(), h) == mountedHwnds.end()) {
                allTargetsMounted = false;
                break;
            }
        }

        DWORD timeoutMs = allTargetsMounted ? 1500 : 500;
        const ULONGLONG now = GetTickCount64();

        if (g_jsonSavePending.load()) {
            const ULONGLONG due = g_jsonSaveDueTick.load();
            if (now >= due) {
                timeoutMs = 10;
            } else {
                timeoutMs = std::min(timeoutMs, static_cast<DWORD>(due - now));
            }
        }

        if (notifActive) {
            if (now >= notifExpireTick) {
                DismissBalloonNotification(notifOwnerHwnd, notifActive);
            } else {
                const DWORD remaining = static_cast<DWORD>(notifExpireTick - now);
                timeoutMs = std::min(timeoutMs, std::max<DWORD>(50, remaining));
            }
        }

        HANDLE waitHandles[] = {g_stopEvent, g_wakeEvent};
        const DWORD wait = WaitForMultipleObjects(2, waitHandles, FALSE, timeoutMs);
        if (wait == WAIT_OBJECT_0 || g_unloading.load()) {
            break;
        }

        if (notifActive && GetTickCount64() >= notifExpireTick) {
            DismissBalloonNotification(notifOwnerHwnd, notifActive);
        }

        const IslandSettings latest = GetSettingsSnapshot();

        if (g_jsonSavePending.load() && GetTickCount64() >= g_jsonSaveDueTick.load()) {
            g_jsonSavePending.store(false);
            SaveCustomSettingsToJson(latest);
        }

        if (g_toggleRequested.exchange(false)) {
            ExecuteToggleOnWorkerThread(latest, notifOwnerHwnd, notifActive, notifExpireTick);
            if (g_unloading.load()) break;
        } else {
            const VpnState actual = QueryVpnServiceState(latest.tunnelName);
            if (actual != VpnState::Transitioning) {
                g_lastStableState.store(actual);
            }
            if (g_vpnState.exchange(actual) != actual) {
                g_needsUiUpdate.store(true);
            }
        }

        const bool rebuild = g_rebuildRequested.exchange(false);
        SyncMountedIslands(latest, rebuild);

        if (!rebuild && g_needsUiUpdate.exchange(false)) {
            RefreshAllHostsUi(latest);
        }
    }

    if (g_jsonSavePending.exchange(false)) {
        SaveCustomSettingsToJson(GetSettingsSnapshot());
    }
    DismissBalloonNotification(notifOwnerHwnd, notifActive);
    if (SUCCEEDED(comHr)) {
        CoUninitialize();
    }
    return 0;
}

uint64_t HashBytesFnv1a(const std::vector<BYTE>& data) {
    if (data.empty()) return 0;
    uint64_t h = 14695981039346656037ULL;
    for (BYTE b : data) {
        h ^= b;
        h *= 1099511628211ULL;
    }
    return h == 0 ? 1 : h;
}

RepeatMode FromWinrtRepeatMode(winrt::Windows::Media::MediaPlaybackAutoRepeatMode m) {
    using M = winrt::Windows::Media::MediaPlaybackAutoRepeatMode;
    if (m == M::List) return RepeatMode::All;
    if (m == M::Track) return RepeatMode::One;
    return RepeatMode::Off;
}

winrt::Windows::Media::MediaPlaybackAutoRepeatMode ToWinrtRepeatMode(RepeatMode m) {
    using M = winrt::Windows::Media::MediaPlaybackAutoRepeatMode;
    if (m == RepeatMode::All) return M::List;
    if (m == RepeatMode::One) return M::Track;
    return M::None;
}

std::string UrlDecodePercentOnly(std::string_view sv) {
    auto hexVal = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    std::string out;
    out.reserve(sv.size());
    for (size_t i = 0; i < sv.size(); ++i) {
        if (sv[i] == '%' && i + 2 < sv.size()) {
            const int hi = hexVal(sv[i + 1]);
            const int lo = hexVal(sv[i + 2]);
            if (hi >= 0 && lo >= 0) {
                out.push_back(static_cast<char>((hi << 4) | lo));
                i += 2;
                continue;
            }
        }
        out.push_back(sv[i]);
    }
    return out;
}

bool ConstantTimeEquals(std::string_view a, std::string_view b) {
    if (a.size() != b.size()) return false;
    unsigned char diff = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        diff |= static_cast<unsigned char>(a[i]) ^ static_cast<unsigned char>(b[i]);
    }
    return diff == 0;
}

DWORD WINAPI VkBridgeThreadProc(void*) {
    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 0;

    SOCKET listenSock = INVALID_SOCKET;
    int boundPort = 0;

    auto closeListen = [&]() {
        if (listenSock != INVALID_SOCKET) {
            closesocket(listenSock);
            listenSock = INVALID_SOCKET;
            boundPort = 0;
        }
    };

    while (!g_unloading.load()) {
        if (g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) break;

        const IslandSettings s = GetSettingsSnapshot();
        const std::string expectedToken = WideToUtf8(s.vkBridgeToken);
        if (!s.enableMediaPlayer || !s.enableVkBridge || expectedToken.empty()) {
            closeListen();
            g_vkLastSeenTick.store(0);
            g_vkV2SeenTick.store(0);
            if (g_stopEvent && g_vkWakeEvent) {
                HANDLE waitHandles[] = {g_stopEvent, g_vkWakeEvent};
                if (WaitForMultipleObjects(2, waitHandles, FALSE, INFINITE) == WAIT_OBJECT_0) break;
            } else if (g_stopEvent) {
                if (WaitForSingleObject(g_stopEvent, INFINITE) == WAIT_OBJECT_0) break;
            } else {
                break;
            }
            continue;
        }

        const int desiredPort = std::clamp(s.vkBridgePort, 1024, 65535);
        if (listenSock == INVALID_SOCKET || boundPort != desiredPort) {
            closeListen();
            listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if (listenSock != INVALID_SOCKET) {
                u_long nb = 1;
                ioctlsocket(listenSock, FIONBIO, &nb);
                BOOL reuse = TRUE;
                setsockopt(listenSock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));
                sockaddr_in addr{};
                addr.sin_family = AF_INET;
                addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
                addr.sin_port = htons(static_cast<u_short>(desiredPort));
                if (bind(listenSock, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr)) == 0 &&
                    listen(listenSock, 8) == 0) {
                    boundPort = desiredPort;
                } else {
                    closeListen();
                }
            }
            if (listenSock == INVALID_SOCKET) {
                if (g_stopEvent && WaitForSingleObject(g_stopEvent, 1000) == WAIT_OBJECT_0) break;
                continue;
            }
        }

        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(listenSock, &readSet);
        timeval tv{0, 100000};
        const int sel = select(0, &readSet, nullptr, nullptr, &tv);
        if (g_unloading.load()) break;
        if (sel <= 0) continue;

        sockaddr_in cliAddr{};
        int cliLen = sizeof(cliAddr);
        SOCKET cli = accept(listenSock, reinterpret_cast<sockaddr*>(&cliAddr), &cliLen);
        if (cli == INVALID_SOCKET) continue;

        DWORD sockTimeout = 200;
        setsockopt(cli, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&sockTimeout), sizeof(sockTimeout));
        setsockopt(cli, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&sockTimeout), sizeof(sockTimeout));
        u_long blockMode = 0;
        ioctlsocket(cli, FIONBIO, &blockMode);

        char reqBuf[1024]{};
        const int received = recv(cli, reqBuf, sizeof(reqBuf) - 1, 0);
        const std::string_view req(reqBuf, received > 0 ? static_cast<size_t>(received) : 0);

        size_t lineEnd = req.find('\r');
        if (lineEnd == std::string_view::npos) lineEnd = req.find('\n');
        const std::string_view firstLine = (lineEnd != std::string_view::npos) ? req.substr(0, lineEnd) : req;

        const bool isGet = (firstLine.rfind("GET ", 0) == 0);
        int statusCode = 403;
        std::string body = "forbidden";

        if (!isGet) {
            statusCode = 405;
            body = "method not allowed";
        } else {
            const size_t q = firstLine.find('?');
            const size_t sp = (q != std::string_view::npos) ? firstLine.find(' ', q) : std::string_view::npos;
            const std::string_view query = (q == std::string_view::npos)
                ? std::string_view{}
                : ((sp != std::string_view::npos) ? firstLine.substr(q + 1, sp - q - 1) : firstLine.substr(q + 1));

            auto getStrParam = [&](std::string_view key, std::string& outVal) -> bool {
                const std::string needle = std::string(key) + "=";
                size_t pos = 0;
                while (pos < query.size()) {
                    if (query.substr(pos).rfind(needle, 0) == 0) {
                        const size_t valStart = pos + needle.size();
                        const size_t valEnd = query.find('&', valStart);
                        const std::string_view raw = (valEnd != std::string_view::npos)
                            ? query.substr(valStart, valEnd - valStart) : query.substr(valStart);
                        outVal = UrlDecodePercentOnly(raw);
                        return true;
                    }
                    const size_t amp = query.find('&', pos);
                    if (amp == std::string_view::npos) break;
                    pos = amp + 1;
                }
                return false;
            };

            auto getParam = [&](std::string_view key, int& outVal) -> bool {
                const std::string needle = std::string(key) + "=";
                size_t pos = 0;
                while (pos < query.size()) {
                    if (query.substr(pos).rfind(needle, 0) == 0) {
                        size_t valPos = pos + needle.size();
                        if (valPos < query.size() && query[valPos] >= '0' && query[valPos] <= '9') {
                            int val = 0;
                            while (valPos < query.size() && query[valPos] >= '0' && query[valPos] <= '9') {
                                val = val * 10 + (query[valPos] - '0');
                                ++valPos;
                            }
                            outVal = val;
                            return true;
                        }
                    }
                    const size_t amp = query.find('&', pos);
                    if (amp == std::string_view::npos) break;
                    pos = amp + 1;
                }
                return false;
            };

            std::string providedToken;
            if (getStrParam("token", providedToken) && ConstantTimeEquals(providedToken, expectedToken)) {
                statusCode = 200;
                body = "none";

                const ULONGLONG now = GetTickCount64();
                int reqVer = 0;
                getParam("v", reqVer);
                if (reqVer >= 2) g_vkV2SeenTick.store(now);
                const ULONGLONG v2Seen = g_vkV2SeenTick.load();
                const bool ignoreLegacy = (reqVer < 2) && (v2Seen != 0) && ((now - v2Seen) < 3000);

                if (!ignoreLegacy) {
                    int hasAudio = 0, shuf = 0, rep = 0, liked = 0;
                    const bool parsedHas = getParam("has", hasAudio);
                    if (!parsedHas || hasAudio != 0) {
                        const ULONGLONG prevSeen = g_vkLastSeenTick.exchange(now);
                        if (prevSeen == 0 && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);

                        const bool hasPendingCmd = (g_vkPendingCmd.load() != 0);
                        const ULONGLONG lastCmd = g_vkLastCmdTick.load();
                        const bool settleWindow = hasPendingCmd || (lastCmd != 0 && (now - lastCmd) < 550);

                        if (getParam("s", shuf) && !settleWindow) {
                            const bool b = (shuf != 0);
                            if (g_vkShuffle.exchange(b) != b && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
                        }
                        if (getParam("r", rep) && !settleWindow) {
                            const int r = std::clamp(rep, 0, 2);
                            if (g_vkRepeat.exchange(r) != r && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
                        }
                        if (getParam("l", liked)) {
                            g_vkBridgeExtended.store(true);
                            if (!settleWindow) {
                                const bool b = (liked != 0);
                                if (g_vkLiked.exchange(b) != b && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
                            }
                        }
                    } else {
                        if (g_vkLastSeenTick.exchange(0) != 0 && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
                    }

                    const int cmd = g_vkPendingCmd.exchange(0);
                    if (cmd != 0) g_vkLastCmdTick.store(GetTickCount64());
                    const bool ext = g_vkBridgeExtended.load();
                    switch (cmd) {
                        case 1: body = "shuffle"; break;
                        case 2: body = "repeat"; break;
                        case 3: body = "add"; break;
                        case 4: body = ext ? "repeat:0" : "repeat"; break;
                        case 5: body = ext ? "repeat:1" : "repeat"; break;
                        case 6: body = ext ? "repeat:2" : "repeat"; break;
                        default: body = "none"; break;
                    }
                }
            }
        }

        const char* statusText = (statusCode == 200) ? "200 OK"
                               : (statusCode == 405) ? "405 Method Not Allowed" : "403 Forbidden";
        char hdr[512]{};
        const int hlen = std::snprintf(hdr, sizeof(hdr),
            "HTTP/1.1 %s\r\n"
            "Content-Type: text/plain; charset=utf-8\r\n"
            "Content-Length: %zu\r\n"
            "Cache-Control: no-store\r\n"
            "Connection: close\r\n\r\n",
            statusText, body.size());
        if (hlen > 0) send(cli, hdr, hlen, 0);
        if (!body.empty()) send(cli, body.data(), static_cast<int>(body.size()), 0);
        closesocket(cli);
    }

    closeListen();
    WSACleanup();
    return 0;
}

winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession SelectActiveSession(
    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager const& mgr,
    const std::wstring& preferredAumid,
    const std::wstring& lastAumid,
    std::vector<SessionInfo>& outSessions) {
    using Session = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession;
    using PlaybackStatus = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

    outSessions.clear();
    if (!mgr) return nullptr;

    Session preferredMatch{nullptr};
    Session playingLastMatch{nullptr};
    Session firstPlaying{nullptr};
    Session idleLastMatch{nullptr};
    Session firstAny{nullptr};

    try {
        auto sessions = mgr.GetSessions();
        const uint32_t count = sessions.Size();
        for (uint32_t i = 0; i < count; ++i) {
            auto s = sessions.GetAt(i);
            if (!s) continue;
            if (!firstAny) firstAny = s;

            std::wstring aumid;
            try { aumid = std::wstring(s.SourceAppUserModelId()); } catch (...) {}

            bool isPlaying = false;
            try {
                auto info = s.GetPlaybackInfo();
                isPlaying = info && info.PlaybackStatus() == PlaybackStatus::Playing;
            } catch (...) {}

            if (!aumid.empty()) {
                bool dup = false;
                for (auto& existing : outSessions) {
                    if (existing.aumid == aumid) {
                        existing.isPlaying = existing.isPlaying || isPlaying;
                        dup = true;
                        break;
                    }
                }
                if (!dup) outSessions.push_back(SessionInfo{aumid, ResolveAppDisplayName(aumid), isPlaying});
            }

            if (!preferredAumid.empty() && aumid == preferredAumid && !preferredMatch) preferredMatch = s;
            if (isPlaying) {
                if (!lastAumid.empty() && aumid == lastAumid && !playingLastMatch) playingLastMatch = s;
                if (!firstPlaying) firstPlaying = s;
            } else if (!lastAumid.empty() && aumid == lastAumid && !idleLastMatch) {
                idleLastMatch = s;
            }
        }
    } catch (...) {}

    if (preferredMatch) return preferredMatch;
    if (playingLastMatch) return playingLastMatch;
    if (firstPlaying) return firstPlaying;
    if (idleLastMatch) return idleLastMatch;

    try {
        if (auto cur = mgr.GetCurrentSession()) return cur;
    } catch (...) {}

    return firstAny;
}

template <typename AsyncT>
bool WaitWinrtAsync(AsyncT const& op, DWORD timeoutMs = 2000) {
    if (!op) return false;
    winrt::handle done{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    if (!done) return false;
    op.Completed([h = done.get()](auto const&, auto const&) { SetEvent(h); });
    DWORD waitRes = WAIT_TIMEOUT;
    if (g_stopEvent) {
        HANDLE handles[] = {done.get(), g_stopEvent};
        waitRes = WaitForMultipleObjects(2, handles, FALSE, timeoutMs);
    } else {
        waitRes = WaitForSingleObject(done.get(), timeoutMs);
    }
    if (waitRes != WAIT_OBJECT_0) {
        try { op.Cancel(); } catch (...) {}
        WaitForSingleObject(done.get(), INFINITE);
        return false;
    }
    return op.Status() == winrt::Windows::Foundation::AsyncStatus::Completed;
}

std::shared_ptr<const std::vector<BYTE>> ReadStreamBytesSync(
    winrt::Windows::Storage::Streams::IRandomAccessStreamReference const& thumbRef) {
    if (!thumbRef) return nullptr;
    try {
        auto openOp = thumbRef.OpenReadAsync();
        if (!WaitWinrtAsync(openOp, 2000)) return nullptr;
        auto stream = openOp.GetResults();
        if (!stream) return nullptr;

        const uint64_t sz64 = stream.Size();
        if (sz64 == 0 || sz64 > 12 * 1024 * 1024) return nullptr;
        const uint32_t sz = static_cast<uint32_t>(sz64);

        winrt::Windows::Storage::Streams::DataReader reader(stream);
        auto loadOp = reader.LoadAsync(sz);
        if (!WaitWinrtAsync(loadOp, 2000)) {
            reader.Close();
            return nullptr;
        }
        const uint32_t loaded = loadOp.GetResults();
        if (loaded == 0) {
            reader.Close();
            return nullptr;
        }

        auto bytes = std::make_shared<std::vector<BYTE>>(loaded);
        reader.ReadBytes(*bytes);
        reader.Close();
        return bytes;
    } catch (...) {
        return nullptr;
    }
}

DWORD WINAPI MediaWorkerThreadProc(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    {
        using SessionManager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
        using Session = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession;
        using PlaybackStatus = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

        SessionManager sessionMgr{nullptr};
        winrt::event_token mgrSessionsToken{};
        winrt::event_token mgrCurrentToken{};
        bool hasMgrTokens = false;

        Session subscribedSession{nullptr};
        winrt::event_token sessPropsToken{};
        winrt::event_token sessPlaybackToken{};
        winrt::event_token sessTimelineToken{};
        bool hasSessTokens = false;

        auto revokeSessionEvents = [&]() {
            if (subscribedSession && hasSessTokens) {
                try { subscribedSession.MediaPropertiesChanged(sessPropsToken); } catch (...) {}
                try { subscribedSession.PlaybackInfoChanged(sessPlaybackToken); } catch (...) {}
                try { subscribedSession.TimelinePropertiesChanged(sessTimelineToken); } catch (...) {}
            }
            hasSessTokens = false;
            sessPropsToken = {};
            sessPlaybackToken = {};
            sessTimelineToken = {};
            subscribedSession = nullptr;
        };

        auto revokeMgrEvents = [&]() {
            revokeSessionEvents();
            if (sessionMgr && hasMgrTokens) {
                try { sessionMgr.SessionsChanged(mgrSessionsToken); } catch (...) {}
                try { sessionMgr.CurrentSessionChanged(mgrCurrentToken); } catch (...) {}
            }
            hasMgrTokens = false;
            mgrSessionsToken = {};
            mgrCurrentToken = {};
            sessionMgr = nullptr;
        };

        std::wstring lastAumid;
        std::wstring cachedTrackKey;
        std::wstring cachedTitle;
        std::wstring cachedArtist;
        std::shared_ptr<const std::vector<BYTE>> cachedThumbBytes;
        uint64_t cachedThumbHash = 0;
        bool cachedHasDomCol = false;
        winrt::Windows::UI::Color cachedDomCol{0xFF, 0x5C, 0xC8, 0xFF};
        bool firstIter = true;
        bool lastVkConnected = false;
        ULONGLONG lastVkConnectedAt = 0;

        while (!g_unloading.load()) {
            const IslandSettings s = GetSettingsSnapshot();
            DWORD timeoutMs = INFINITE;
            if (firstIter) {
                timeoutMs = 0;
            } else if (!s.enableMediaPlayer) {
                timeoutMs = INFINITE;
            } else if (!sessionMgr) {
                timeoutMs = 2000;
            } else if (lastVkConnected) {
                const ULONGLONG now = GetTickCount64();
                const ULONGLONG elapsed = (now >= lastVkConnectedAt) ? (now - lastVkConnectedAt) : 0;
                timeoutMs = (elapsed >= 5100) ? 200 : static_cast<DWORD>(5100 - elapsed);
            }
            firstIter = false;

            HANDLE waitHandles[] = {g_stopEvent, g_mediaWakeEvent};
            const DWORD wait = WaitForMultipleObjects(2, waitHandles, FALSE, timeoutMs);
            if (wait == WAIT_OBJECT_0 || g_unloading.load()) break;

            const IslandSettings latest = GetSettingsSnapshot();
            if (!latest.enableMediaPlayer) {
                revokeMgrEvents();
                g_pendingMediaCmd.store(0);
                g_mediaPropsDirty.store(true);
                g_mediaIsPlayingAtomic.store(false);
                if (g_visWakeEvent) SetEvent(g_visWakeEvent);
                bool hadMedia = false;
                {
                    std::lock_guard<std::mutex> lock(g_mediaMutex);
                    hadMedia = g_mediaSnapshot.hasMedia;
                    if (hadMedia) g_mediaSnapshot = {};
                    g_preferredSessionAumid.clear();
                    g_pendingTargetSessionAumid.clear();
                }
                lastAumid.clear();
                cachedTrackKey.clear();
                cachedTitle.clear();
                cachedArtist.clear();
                cachedThumbBytes.reset();
                cachedThumbHash = 0;
                cachedHasDomCol = false;
                lastVkConnected = false;
                lastVkConnectedAt = 0;
                if (hadMedia) RefreshAllHostsUi(latest);
                continue;
            }

            if (!sessionMgr) {
                try {
                    auto op = SessionManager::RequestAsync();
                    if (WaitWinrtAsync(op, 2000)) sessionMgr = op.GetResults();
                } catch (...) { sessionMgr = nullptr; }
                if (g_unloading.load()) break;

                if (sessionMgr && !hasMgrTokens) {
                    try {
                        mgrSessionsToken = sessionMgr.SessionsChanged([](auto const&, auto const&) {
                            if (!g_unloading.load() && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
                        });
                        mgrCurrentToken = sessionMgr.CurrentSessionChanged([](auto const&, auto const&) {
                            g_mediaPropsDirty.store(true);
                            if (!g_unloading.load() && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
                        });
                        hasMgrTokens = true;
                        g_mediaPropsDirty.store(true);
                    } catch (...) { revokeMgrEvents(); }
                }
            }

            std::wstring preferredAumid;
            {
                std::lock_guard<std::mutex> lock(g_mediaMutex);
                preferredAumid = g_preferredSessionAumid;
            }

            std::vector<SessionInfo> sessions;
            Session session = SelectActiveSession(sessionMgr, preferredAumid, lastAumid, sessions);

            if (!preferredAumid.empty()) {
                bool stillExists = false;
                for (const auto& info : sessions) {
                    if (info.aumid == preferredAumid) { stillExists = true; break; }
                }
                if (!stillExists) {
                    preferredAumid.clear();
                    std::lock_guard<std::mutex> lock(g_mediaMutex);
                    g_preferredSessionAumid.clear();
                }
            }

            bool forcePropsRefresh = false;
            const int cmdVal = g_pendingMediaCmd.exchange(0);
            if (cmdVal != 0) {
                const auto cmd = static_cast<MediaCommand>(cmdVal);
                if (cmd == MediaCommand::SwitchToSession) {
                    std::wstring target;
                    {
                        std::lock_guard<std::mutex> lock(g_mediaMutex);
                        target = std::move(g_pendingTargetSessionAumid);
                        g_pendingTargetSessionAumid.clear();
                        g_preferredSessionAumid = target;
                    }
                    preferredAumid = target;
                    session = SelectActiveSession(sessionMgr, preferredAumid, lastAumid, sessions);
                    forcePropsRefresh = true;
                } else if (cmd == MediaCommand::SwitchNextSession && sessions.size() > 1) {
                    std::wstring curAumid;
                    if (session) {
                        try { curAumid = std::wstring(session.SourceAppUserModelId()); } catch (...) {}
                    }
                    size_t curIdx = 0;
                    for (size_t i = 0; i < sessions.size(); ++i) {
                        if (sessions[i].aumid == curAumid) { curIdx = i; break; }
                    }
                    const std::wstring nextAumid = sessions[(curIdx + 1) % sessions.size()].aumid;
                    {
                        std::lock_guard<std::mutex> lock(g_mediaMutex);
                        g_preferredSessionAumid = nextAumid;
                    }
                    preferredAumid = nextAumid;
                    session = SelectActiveSession(sessionMgr, preferredAumid, lastAumid, sessions);
                    forcePropsRefresh = true;
                } else if (session) {
                    std::wstring curAumid;
                    try { curAumid = std::wstring(session.SourceAppUserModelId()); } catch (...) {}
                    const std::wstring curAppName = ResolveAppDisplayName(curAumid);
                    const ULONGLONG vkSeen = g_vkLastSeenTick.load();
                    const bool useVkBridge = latest.enableVkBridge &&
                                             !latest.vkBridgeToken.empty() &&
                                             (vkSeen != 0) &&
                                             ((GetTickCount64() - vkSeen) < 5000) &&
                                             IsBrowserSession(curAumid, curAppName);
                    try {
                        if (cmd == MediaCommand::Prev) {
                            WaitWinrtAsync(session.TrySkipPreviousAsync(), 2000);
                            forcePropsRefresh = true;
                        } else if (cmd == MediaCommand::PlayPause) {
                            auto info = session.GetPlaybackInfo();
                            const bool playing = info && info.PlaybackStatus() == PlaybackStatus::Playing;
                            if (playing) WaitWinrtAsync(session.TryPauseAsync(), 2000);
                            else WaitWinrtAsync(session.TryPlayAsync(), 2000);
                        } else if (cmd == MediaCommand::Next) {
                            WaitWinrtAsync(session.TrySkipNextAsync(), 2000);
                            forcePropsRefresh = true;
                        } else if (cmd == MediaCommand::Stop) {
                            WaitWinrtAsync(session.TryStopAsync(), 2000);
                            forcePropsRefresh = true;
                        } else if (cmd == MediaCommand::Seek || cmd == MediaCommand::Rewind5 || cmd == MediaCommand::Forward5) {
                            if (auto tl = session.GetTimelineProperties()) {
                                const int64_t startT = tl.StartTime().count();
                                const int64_t endT = tl.EndTime().count();
                                int64_t targetAbs = startT;
                                if (cmd == MediaCommand::Seek) {
                                    int64_t rel = g_pendingSeekTicks.load();
                                    if (endT > startT) rel = std::clamp<int64_t>(rel, 0, endT - startT);
                                    targetAbs = startT + std::max<int64_t>(0, rel);
                                } else {
                                    int64_t curPos = tl.Position().count();
                                    auto info = session.GetPlaybackInfo();
                                    const bool playing = info && info.PlaybackStatus() == PlaybackStatus::Playing;
                                    if (playing) {
                                        FILETIME ftNow{};
                                        GetSystemTimeAsFileTime(&ftNow);
                                        ULARGE_INTEGER uiNow{};
                                        uiNow.LowPart = ftNow.dwLowDateTime;
                                        uiNow.HighPart = ftNow.dwHighDateTime;
                                        const int64_t nowFt = static_cast<int64_t>(uiNow.QuadPart);
                                        const int64_t updFt = tl.LastUpdatedTime().time_since_epoch().count();
                                        if (updFt > 0 && nowFt >= updFt && (nowFt - updFt) < 36000000000LL * 4) {
                                            curPos += (nowFt - updFt);
                                        }
                                    }
                                    const int64_t delta = (cmd == MediaCommand::Forward5) ? 50000000LL : -50000000LL;
                                    targetAbs = curPos + delta;
                                    if (endT > startT) targetAbs = std::clamp(targetAbs, startT, endT);
                                    else targetAbs = std::max(targetAbs, startT);
                                }
                                WaitWinrtAsync(session.TryChangePlaybackPositionAsync(targetAbs), 2000);
                            }
                        } else if (cmd == MediaCommand::ToggleShuffle) {
                            if (useVkBridge) {
                                g_vkLastCmdTick.store(GetTickCount64());
                                g_vkShuffle.store(!g_vkShuffle.load());
                                g_vkPendingCmd.store(1);
                            } else {
                                bool cur = false;
                                if (auto info = session.GetPlaybackInfo()) {
                                    if (auto sh = info.IsShuffleActive()) cur = sh.Value();
                                }
                                WaitWinrtAsync(session.TryChangeShuffleActiveAsync(!cur), 2000);
                            }
                        } else if (cmd == MediaCommand::CycleRepeat ||
                                   cmd == MediaCommand::SetRepeatOff ||
                                   cmd == MediaCommand::SetRepeatAll ||
                                   cmd == MediaCommand::SetRepeatOne) {
                            if (useVkBridge) {
                                g_vkLastCmdTick.store(GetTickCount64());
                                if (cmd == MediaCommand::CycleRepeat) {
                                    g_vkRepeat.store((g_vkRepeat.load() + 1) % 3);
                                    g_vkPendingCmd.store(2);
                                } else if (cmd == MediaCommand::SetRepeatOff) {
                                    g_vkRepeat.store(0); g_vkPendingCmd.store(4);
                                } else if (cmd == MediaCommand::SetRepeatAll) {
                                    g_vkRepeat.store(1); g_vkPendingCmd.store(5);
                                } else {
                                    g_vkRepeat.store(2); g_vkPendingCmd.store(6);
                                }
                            } else {
                                RepeatMode nextMode = RepeatMode::Off;
                                if (cmd == MediaCommand::CycleRepeat) {
                                    RepeatMode cur = RepeatMode::Off;
                                    if (auto info = session.GetPlaybackInfo()) {
                                        if (auto rm = info.AutoRepeatMode()) cur = FromWinrtRepeatMode(rm.Value());
                                    }
                                    nextMode = static_cast<RepeatMode>((static_cast<int>(cur) + 1) % 3);
                                } else if (cmd == MediaCommand::SetRepeatAll) nextMode = RepeatMode::All;
                                else if (cmd == MediaCommand::SetRepeatOne) nextMode = RepeatMode::One;
                                WaitWinrtAsync(session.TryChangeAutoRepeatModeAsync(ToWinrtRepeatMode(nextMode)), 2000);
                            }
                        } else if (cmd == MediaCommand::ToggleLike) {
                            if (useVkBridge) {
                                g_vkLastCmdTick.store(GetTickCount64());
                                g_vkLiked.store(!g_vkLiked.load());
                                g_vkPendingCmd.store(3);
                            }
                        }
                    } catch (...) {}
                }

                if (g_stopEvent && WaitForSingleObject(g_stopEvent, 90) == WAIT_OBJECT_0) break;
                if (g_unloading.load()) break;
                session = SelectActiveSession(sessionMgr, preferredAumid, lastAumid, sessions);
            }

            const bool sessionChanged = (session != subscribedSession);
            if (sessionChanged) {
                revokeSessionEvents();
                g_mediaPropsDirty.store(true);
                if (session) {
                    try {
                        subscribedSession = session;
                        sessPropsToken = subscribedSession.MediaPropertiesChanged([](auto const&, auto const&) {
                            g_mediaPropsDirty.store(true);
                            if (!g_unloading.load() && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
                        });
                        sessPlaybackToken = subscribedSession.PlaybackInfoChanged([](auto const&, auto const&) {
                            if (!g_unloading.load() && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
                        });
                        sessTimelineToken = subscribedSession.TimelinePropertiesChanged([](auto const&, auto const&) {
                            if (!g_unloading.load() && g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
                        });
                        hasSessTokens = true;
                    } catch (...) { revokeSessionEvents(); }
                }
            }

            MediaSnapshot nextSnap;
            nextSnap.sessions = std::move(sessions);

            if (session) {
                std::wstring aumid;
                try { aumid = std::wstring(session.SourceAppUserModelId()); } catch (...) {}
                const std::wstring appName = ResolveAppDisplayName(aumid);
                if (!aumid.empty()) {
                    lastAumid = aumid;
                    nextSnap.activeAumid = aumid;
                }

                const ULONGLONG vkSeen = g_vkLastSeenTick.load();
                const bool vkConnected = latest.enableVkBridge &&
                                         !latest.vkBridgeToken.empty() &&
                                         (vkSeen != 0) &&
                                         ((GetTickCount64() - vkSeen) < 5000) &&
                                         IsBrowserSession(aumid, appName);
                nextSnap.vkBridgeConnected = vkConnected;
                lastVkConnected = vkConnected;
                lastVkConnectedAt = vkSeen;

                try {
                    auto info = session.GetPlaybackInfo();
                    if (info) {
                        nextSnap.isPlaying = (info.PlaybackStatus() == PlaybackStatus::Playing);
                        if (vkConnected) {
                            nextSnap.shuffleEnabled = g_vkShuffle.load();
                            nextSnap.repeatMode = static_cast<RepeatMode>(std::clamp(g_vkRepeat.load(), 0, 2));
                            nextSnap.inLibrary = g_vkLiked.load();
                        } else {
                            if (auto sh = info.IsShuffleActive()) nextSnap.shuffleEnabled = sh.Value();
                            if (auto rm = info.AutoRepeatMode()) nextSnap.repeatMode = FromWinrtRepeatMode(rm.Value());
                        }
                    }
                } catch (...) {}

                try {
                    if (auto tl = session.GetTimelineProperties()) {
                        const int64_t startT = tl.StartTime().count();
                        const int64_t endT = tl.EndTime().count();
                        int64_t posT = tl.Position().count();
                        if (endT > startT) {
                            if (nextSnap.isPlaying) {
                                FILETIME ftNow{};
                                GetSystemTimeAsFileTime(&ftNow);
                                ULARGE_INTEGER uiNow{};
                                uiNow.LowPart = ftNow.dwLowDateTime;
                                uiNow.HighPart = ftNow.dwHighDateTime;
                                const int64_t nowFt = static_cast<int64_t>(uiNow.QuadPart);
                                const int64_t updFt = tl.LastUpdatedTime().time_since_epoch().count();
                                if (updFt > 0 && nowFt >= updFt && (nowFt - updFt) < 36000000000LL * 4) {
                                    posT += (nowFt - updFt);
                                }
                            }
                            nextSnap.durationTicks = endT - startT;
                            nextSnap.positionTicks = std::clamp<int64_t>(posT - startT, 0, nextSnap.durationTicks);
                            nextSnap.timelineBasePosTicks = nextSnap.positionTicks;
                            nextSnap.timelineAnchorTickMs = GetTickCount64();
                        }
                    }
                } catch (...) {}

                const bool needProps = g_mediaPropsDirty.exchange(false) || forcePropsRefresh || cachedTrackKey.empty();
                if (needProps) {
                    try {
                        auto propOp = session.TryGetMediaPropertiesAsync();
                        if (WaitWinrtAsync(propOp, 2000)) {
                            if (auto props = propOp.GetResults()) {
                                cachedTitle = Trim(std::wstring(props.Title()));
                                cachedArtist = Trim(std::wstring(props.Artist()));
                                const std::wstring newKey = aumid + L"|" + cachedTitle + L"|" + cachedArtist;
                                cachedTrackKey = newKey;

                                auto thumbBytes = ReadStreamBytesSync(props.Thumbnail());
                                if (thumbBytes && !thumbBytes->empty()) {
                                    const uint64_t newHash = HashBytesFnv1a(*thumbBytes);
                                    if (newHash != cachedThumbHash) {
                                        cachedThumbBytes = thumbBytes;
                                        cachedThumbHash = newHash;
                                        winrt::Windows::UI::Color dom{};
                                        cachedHasDomCol = ExtractDominantCoverColor(*thumbBytes, dom);
                                        if (cachedHasDomCol) cachedDomCol = dom;
                                    }
                                } else {
                                    cachedThumbBytes.reset();
                                    cachedThumbHash = 0;
                                    cachedHasDomCol = false;
                                }
                            }
                        }
                    } catch (...) {}
                }

                nextSnap.title = cachedTitle;
                nextSnap.artist = cachedArtist;
                nextSnap.thumbnailBytes = cachedThumbBytes;
                nextSnap.thumbnailHash = cachedThumbHash;
                nextSnap.hasDominantColor = cachedHasDomCol;
                nextSnap.dominantColor = cachedDomCol;
                nextSnap.hasMedia = !cachedTitle.empty() || !cachedArtist.empty() || nextSnap.isPlaying;
            } else {
                lastAumid.clear();
                cachedTrackKey.clear();
                cachedTitle.clear();
                cachedArtist.clear();
                cachedThumbBytes.reset();
                cachedThumbHash = 0;
                cachedHasDomCol = false;
                lastVkConnected = false;
            }

            const bool prevPlaying = g_mediaIsPlayingAtomic.exchange(nextSnap.hasMedia && nextSnap.isPlaying);
            if (prevPlaying != (nextSnap.hasMedia && nextSnap.isPlaying) && g_visWakeEvent) {
                SetEvent(g_visWakeEvent);
            }

            {
                std::lock_guard<std::mutex> lock(g_mediaMutex);
                g_mediaSnapshot = std::move(nextSnap);
            }

            if (!g_unloading.load()) {
                RefreshAllHostsUi(latest);
            }
        }

        revokeMgrEvents();
    }
    winrt::uninit_apartment();
    return 0;
}

// ===========================================================================
// TASKBAR SYMBOL HOOKS & WINDHAWK MOD LIFECYCLE
// ===========================================================================
std::atomic<bool> g_lastOpenStudioSwitch{false};

void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    if (g_unloading.load()) return;
    g_rebuildRequested.store(true);
    if (g_wakeEvent) SetEvent(g_wakeEvent);
}

bool HookTaskbarDllSymbols() {
    HMODULE hTaskbar = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hTaskbar) return false;

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CSecondaryTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"}, &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"}, &CSecondaryTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &Std_Ref_Decref_Original},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"}, &TrayUI_StartTaskbar_Original, TrayUI_StartTaskbar_Hook},
    };

    return WindhawkUtils::HookSymbols(hTaskbar, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

}  // namespace

BOOL Wh_ModInit() {
    g_unloading.store(false);
    g_toggleRequested.store(false);
    g_rebuildRequested.store(false);
    g_needsUiUpdate.store(false);
    g_jsonSavePending.store(false);

    ReloadAllSettings(true);
    g_lastOpenStudioSwitch.store(Wh_GetIntSetting(L"Island.openSettingsWindow") != 0);

    if (!HookTaskbarDllSymbols()) {
        Wh_Log(L"Failed to hook taskbar.dll symbols");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    const IslandSettings s = GetSettingsSnapshot();
    const VpnState st = QueryVpnServiceState(s.tunnelName);
    g_vpnState.store(st);
    g_lastStableState.store(st == VpnState::Connected ? VpnState::Connected : VpnState::Disconnected);

    g_stopEvent      = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent      = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_mediaWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_vkWakeEvent    = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_visWakeEvent   = CreateEventW(nullptr, FALSE, FALSE, nullptr);

    SyncMountedIslands(s, false);

    g_workerThread   = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    g_mediaThread    = CreateThread(nullptr, 0, MediaWorkerThreadProc, nullptr, 0, nullptr);
    g_vkBridgeThread = CreateThread(nullptr, 0, VkBridgeThreadProc, nullptr, 0, nullptr);
    g_visThread      = CreateThread(nullptr, 0, AudioVisualizerThreadProc, nullptr, 0, nullptr);
}

void Wh_ModSettingsChanged() {
    if (g_unloading.load()) return;

    ReloadAllSettings(false);
    g_rebuildRequested.store(true);
    if (g_wakeEvent) SetEvent(g_wakeEvent);
    if (g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
    if (g_vkWakeEvent) SetEvent(g_vkWakeEvent);
    if (g_visWakeEvent) SetEvent(g_visWakeEvent);

    const bool curOpenFlag = (Wh_GetIntSetting(L"Island.openSettingsWindow") != 0);
    const bool prevOpenFlag = g_lastOpenStudioSwitch.exchange(curOpenFlag);
    if (curOpenFlag != prevOpenFlag || curOpenFlag) {
        OpenOrFocusSettingsWindow();
    }
}

void Wh_ModUninit() {
    g_unloading.store(true);

    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_wakeEvent) SetEvent(g_wakeEvent);
    if (g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
    if (g_vkWakeEvent) SetEvent(g_vkWakeEvent);
    if (g_visWakeEvent) SetEvent(g_visWakeEvent);

    // Close standalone Settings Studio window reliably before unloading DLL
    if (HWND hStudio = g_settingsHwnd.load()) {
        if (IsWindow(hStudio)) {
            PostMessageW(hStudio, WM_CLOSE, 0, 0);
        }
    }
    if (DWORD studioTid = g_settingsThreadId.load()) {
        PostThreadMessageW(studioTid, WM_QUIT, 0, 0);
    }
    {
        std::lock_guard<std::mutex> lock(g_settingsThreadMutex);
        if (g_settingsThread) {
            WaitForSingleObject(g_settingsThread, INFINITE);
            CloseHandle(g_settingsThread);
            g_settingsThread = nullptr;
        }
    }

    auto joinThread = [](HANDLE& h) {
        if (h) {
            WaitForSingleObject(h, INFINITE);
            CloseHandle(h);
            h = nullptr;
        }
    };
    joinThread(g_visThread);
    joinThread(g_vkBridgeThread);
    joinThread(g_mediaThread);
    joinThread(g_workerThread);

    auto closeEvt = [](HANDLE& e) {
        if (e) {
            CloseHandle(e);
            e = nullptr;
        }
    };
    closeEvt(g_visWakeEvent);
    closeEvt(g_vkWakeEvent);
    closeEvt(g_mediaWakeEvent);
    closeEvt(g_wakeEvent);
    closeEvt(g_stopEvent);

    // Remove all injected XAML elements on their owning taskbar UI threads
    const auto hwnds = GetMountedHwndsSnapshot();
    std::vector<DWORD> visitedTids;
    for (HWND hWnd : hwnds) {
        if (!IsWindow(hWnd)) continue;
        const DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
        if (!tid || std::find(visitedTids.begin(), visitedTids.end(), tid) != visitedTids.end()) continue;
        visitedTids.push_back(tid);
        RunFromWindowThread(hWnd, [](void*) {
            CloseMiniPlayerOnUiThread();
            RemoveHostsOnCurrentThread();
        }, nullptr);
    }

    if (HWND primaryTray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        RunFromWindowThread(primaryTray, [](void*) {
            CloseMiniPlayerOnUiThread();
            RemoveHostsOnCurrentThread();
            if (g_miniPlayer) g_miniPlayer->Reset();
        }, nullptr);
    }

    {
        std::lock_guard<std::mutex> lock(g_mountedMutex);
        g_mountedHwnds.clear();
    }
    {
        std::lock_guard<std::mutex> lock(g_mediaMutex);
        g_mediaSnapshot = {};
        g_appNameCache.clear();
    }
}
