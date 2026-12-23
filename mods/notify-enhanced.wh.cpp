// ==WindhawkMod==
// @id              notify-enhanced
// @name            Notify Enhanced
// @description     A Dynamic Island-style notification notch for Windows 11, with fluid animations, glass themes and custom sounds.
// @version         1.2.0
// @author          neel0012-r
// @github          https://github.com/neel0012-r
// @homepage        https://github.com/neel0012-r/NotifyEnhanced
// @license         GPL-3.0
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -ld3d11 -ldxgi -ldwmapi -lshell32 -lole32 -loleaut32 -lruntimeobject -lshlwapi -lshcore -luser32 -lgdi32 -lwindowscodecs -luuid
// ==/WindhawkMod==

// The localized banner title list comes from "Notifications placement" by m417z (GPL-3.0).
// QuietHoursActive, BannerAllowed, IsAppAudioAllowed, IsShellProcessWait, and the
// CreateFileW banner-sound muting hook are adapted from "Compact Notifications" by Wheatlay (GPL-3.0),
// so this mod is licensed under GPL-3.0 as well.

// ==WindhawkModReadme==
/*
# Notify Enhanced

`v1.2.0` · `Windows 11 x64` · `Real-Time Liquid Glass` · `GPL-3.0`

A Dynamic Island-style notification notch for Windows 11 with real-time optical Liquid Glass, chromatic edge dispersion, Fresnel highlights, fluid spring physics, custom sounds, and multi-monitor targeting. The island stays hidden while idle and leaves Notification Center (`Win+N`) untouched.

> ### **TO DISMISS THE NOTIFICATION, RIGHT-CLICK THE NOTIFICATION.**
> The hover close button has been removed for a cleaner layout with full-width text.

## Previews

| Shape & Style | Preview |
| :--- | :---: |
| **Liquid Glass** — Expanded multi-line message | ![Liquid Glass - Expanded multi-line message](https://raw.githubusercontent.com/neel0012-r/NotifyEnhanced/main/previews/liquid-glass-multiline.webp) |
| **Liquid Glass** — Compact single-line pill | ![Liquid Glass - Compact single-line pill](https://raw.githubusercontent.com/neel0012-r/NotifyEnhanced/main/previews/liquid-glass-compact.webp) |
| **Compact full-screen pill** — Slim single-line | ![Compact full-screen pill](https://raw.githubusercontent.com/neel0012-r/NotifyEnhanced/main/previews/fullscreen-compact.webp) |
| **Floating pill** — macOS drop | ![Floating pill - macOS drop](https://raw.githubusercontent.com/neel0012-r/NotifyEnhanced/main/previews/floating-pill-macos.webp) |
| **Attached notch** — iOS Dynamic Island | ![Attached notch - iOS Dynamic Island](https://raw.githubusercontent.com/neel0012-r/NotifyEnhanced/main/previews/attached-notch-ios.webp) |
| **Attached notch** — macOS drop | ![Attached notch - macOS drop](https://raw.githubusercontent.com/neel0012-r/NotifyEnhanced/main/previews/attached-notch-macos.webp) |

## Controls

| Action | Result |
| :--- | :--- |
| **Left-click** | Opens the app or link behind the notification (or dismisses only) |
| **Left-click, hold & drag** | Moves the tactile Liquid Glass specular highlight under your cursor |
| **Right-click anywhere** | Immediately dismisses the notification |
| **Hover** | Pauses auto-hide while reading |

## What's New in v1.2.0

| Change | Details |
| :--- | :--- |
| **Display monitor selector** | Target Primary, Cursor monitor, Active window monitor, or Monitor 1–4 |
| **Refined Liquid Glass** | Real-time desktop refraction, RGB chromatic dispersion, Fresnel rim highlights, and drag-reactive press glow |
| **Symmetric macOS drop** | Smooth 1:1 GPU-composited drop and upward retract with no oval distortion |
| **Full long messages** | Automatically expands card height for multi-line messages (off by default) |
| **High-resolution 96px app icons** | Smart fallback for Win32, portable, and system-tray apps so real app icons display instead of tray numbers |
| **Native toast hover-flash fix** | Four-layer suppression prevents the hidden bottom-right Windows toast from flashing on cursor hover |
| **Screen recording toggle** | Optional *Allow screen recording & screenshots* setting (disabled by default) at the bottom of Settings |

## Features

- **Shapes:** *Floating pill* (rounded gap below the top edge) or *Attached notch* (flush with the top bezel with curved concave shoulders).
- **Animations:** *iOS Dynamic Island* (two-stage icon pill to full card morph) or *macOS drop* (single smooth glide in and out).
- **Themes:** *Auto* follows Windows light or dark mode, or force *Dark* / *Light*.
- **Ambient glow (Beta):** Softly tints the notch with the dominant color extracted from the notification icon.
- **Full-screen compact mode:** Displays a slim single-line island over full-screen apps and games.
- **Custom sounds:** Keep Windows default, *Silent*, or play `.mp3`, `.wav`, `.m4a`, `.aac`, `.wma`, `.flac`, or `.ogg` while cleanly muting the native toast sound.
- **Edge-to-edge typography:** No close button clutter, giving titles and messages full width.

## Good to Know

- While **Liquid Glass effect** is enabled and **Allow screen recording & screenshots** is **OFF** (default), the island uses `WDA_EXCLUDEFROMCAPTURE` so it can refract the live desktop behind itself every frame without capturing itself.
- Enabling **Allow screen recording & screenshots** allows OBS, Game Bar, and screenshots to capture the Liquid Glass notification using a frozen 1:1 pre-show desktop snapshot aligned to the card origin (no self-refraction feedback).
- Notifications are read from the local Windows notification database (`wpndatabase.db`) in read-only mode.
- **Notification-only island:** Nothing remains on screen when idle; the island appears only when a notification arrives and retracts afterward.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- animationStyle: ios
  $name: Animation style
  $description: How notifications enter and leave the screen.
  $options:
  - ios: iOS Dynamic Island
  - mac: macOS drop
- notchShape: floating
  $name: Shape
  $description: Floating pill below the top edge, or attached notch flush with the top bezel.
  $options:
  - floating: Floating pill
  - hanging: Attached notch
- themeMode: auto
  $name: Theme
  $description: Color scheme of the notification. Auto follows Windows light or dark mode.
  $options:
  - auto: Auto (follow Windows)
  - dark: Dark
  - light: Light
- liquidGlass: true
  $name: Liquid Glass effect
  $description: Real-time optical Liquid Glass with desktop refraction, chromatic edge dispersion, Fresnel highlights, and fluid springs.
- glassBackdrop: true
  $name: Frosted glass backdrop
  $description: Enables translucent glass behind the notification (Liquid Glass when enabled, or classic blur when off).
- ambientMode: true
  $name: Ambient glow (Beta)
  $description: Spreads a soft glow across the notch using the dominant color of the notification icon.
- hideDefaultBanner: true
  $name: Hide Windows toast banner
  $description: Completely hides the native bottom-right Windows toast banner. Notification Center (Win+N) is unaffected.
- displayMonitor: primary
  $name: Display monitor
  $description: Choose which screen displays notifications. Overrides "Follow cursor across monitors" when not set to Primary.
  $options:
  - primary: Primary monitor
  - cursor: Monitor with mouse cursor
  - active_window: Monitor with active window
  - monitor_1: Monitor 1
  - monitor_2: Monitor 2
  - monitor_3: Monitor 3
  - monitor_4: Monitor 4
- followCursorMonitor: false
  $name: Follow cursor across monitors
  $description: Legacy toggle. Shows notifications on the cursor's monitor when Display monitor is set to Primary.
- clickAction: open
  $name: Left-click action
  $description: Action on left-clicking the notification. To dismiss the notification, right-click the notification.
  $options:
  - open: Open the app or link, then dismiss
  - dismiss: Dismiss only
- durationMs: 3800
  $name: Display time (ms)
  $description: How long each notification stays visible before retracting.
- pauseOnHover: true
  $name: Pause on hover
  $description: Keeps the notification open while your cursor is over it.
- expandLongMessages: false
  $name: Show full long messages
  $description: Automatically expands card height for multi-line messages (e.g. WhatsApp, Telegram) instead of truncating to one line.
- showInFullscreen: false
  $name: Compact notifications in full-screen
  $description: Shows a slim single-line island over full-screen apps and games instead of hiding notifications.
- bypassQuietHours: false
  $name: Show during Do Not Disturb
  $description: Displays Notify Enhanced notifications even while Windows Do Not Disturb is active.
- soundMode: default
  $name: Notification sound
  $description: Choose the sound to play. Custom file and Silent mute the native Windows toast sound cleanly.
  $options:
  - default: Windows default
  - custom: Custom file
  - silent: Silent
- customSoundPath: ""
  $name: Custom sound file
  $description: Audio file path (.mp3, .wav, .m4a, .aac, .wma, .flac, .ogg) used when Notification sound is set to Custom file.
  #! $format: filePath
- customSoundVolume: 85
  $name: Custom sound volume
  $description: Playback volume for the custom sound (1 to 100).
- widthDip: 380
  $name: Width (px)
  $description: Width of the expanded notification (scales automatically with display DPI).
- heightDip: 60
  $name: Height (px)
  $description: Height of the expanded notification (scales automatically with display DPI).
- cornerRadiusDip: 28
  $name: Corner radius (px)
  $description: Roundness of the notification corners.
- shoulderDip: 16
  $name: Shoulder curve (px)
  $description: Concave curve size where Attached notch meets the top edge.
- topOffsetDip: 10
  $name: Top gap (px)
  $description: Distance between Floating pill and the top edge of the screen.
- customTintColor: ""
  $name: Custom tint color (#RRGGBBAA)
  $description: Optional hex override for the glass tint (e.g. 1C1C1E80). Leave empty for theme default.
- accentColor: "#2BE4EAFF"
  $name: Accent color (#RRGGBBAA)
  $description: Used for the icon tile, fallback bell icon, and fallback ambient glow.
- allowScreenCapture: false
  $name: Allow screen recording & screenshots
  $description: Makes the Liquid Glass notification visible to screen recorders (OBS, Game Bar) and screenshots. Off by default.
*/
// ==/WindhawkModSettings==

#include <unknwn.h>
#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <d3d11.h>
#include <dxgi1_6.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <tlhelp32.h>
#include <knownfolders.h>
#include <wincodec.h>
#include <roapi.h>
#include <windhawk_utils.h>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Media.Core.h>
#include <winrt/Windows.Media.Playback.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <windows.ui.composition.interop.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <deque>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace wf = winrt::Windows::Foundation;
namespace wfn = winrt::Windows::Foundation::Numerics;
namespace wg = winrt::Windows::Graphics;
namespace wgd = winrt::Windows::Graphics::DirectX;
namespace wmc = winrt::Windows::Media::Core;
namespace wmp = winrt::Windows::Media::Playback;
namespace wu = winrt::Windows::UI;
namespace wuc = winrt::Windows::UI::Composition;
namespace wucd = winrt::Windows::UI::Composition::Desktop;

// ---------------------------------------------------------------------------
// Missing MinGW WinRT COM interop interface definitions
// ---------------------------------------------------------------------------

struct ICompositorDesktopInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(
        HWND hwndTarget,
        BOOL isTopmost,
        void** result) = 0;
};

struct ICompositionDrawingSurfaceInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE BeginDraw(
        const RECT* updateRect,
        REFIID iid,
        void** updateObject,
        POINT* updateOffset) = 0;
    virtual HRESULT STDMETHODCALLTYPE EndDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE Resize(SIZE sizePixels) = 0;
    virtual HRESULT STDMETHODCALLTYPE Scroll(
        const RECT* scrollRect,
        const RECT* clipRect,
        int offsetX,
        int offsetY) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResumeDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE SuspendDraw() = 0;
};

struct IGeometrySource2DInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetGeometryUsingFactory(
        ID2D1Factory* factory,
        ID2D1Geometry** value) = 0;
};

__CRT_UUID_DECL(ICompositorDesktopInterop, 0x29E691FA, 0x4567, 0x4DCA, 0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07)
__CRT_UUID_DECL(ICompositionDrawingSurfaceInterop, 0xFD04E6E3, 0xFE0C, 0x4C3C, 0xAB, 0x19, 0xA0, 0x76, 0x01, 0xA5, 0x76, 0xEE)
__CRT_UUID_DECL(IGeometrySource2DInterop, 0x0657AF73, 0x53FD, 0x47CF, 0x84, 0xFF, 0xC8, 0x49, 0x2D, 0x2A, 0x80, 0xA3)

// ---------------------------------------------------------------------------
// Shared Settings & Theme Polarity
// ---------------------------------------------------------------------------

enum class TargetProcess {
    Other,
    Explorer,
    ShellExperienceHost,
};

enum class AnimationStyle {
    IosDynamicIsland,
    MacSmoothDrop,
};

enum class NotchShape {
    Hanging,
    Floating,
};

enum class ThemeMode {
    Auto,
    Dark,
    Light,
};

enum class ClickAction {
    OpenApp,
    DismissOnly,
};

enum class SoundMode {
    WindowsDefault,
    CustomFile,
    Silent,
};

struct Rgba {
    uint8_t r, g, b, a;
};

struct ResolvedTheme {
    bool isLight = false;
    bool useGlass = true;
    Rgba tint{0x1C, 0x1C, 0x1E, 0x80};
    Rgba text{0xFF, 0xFF, 0xFF, 0xFF};
    Rgba subtext{0xFF, 0xFF, 0xFF, 0x99};
    Rgba accent{0x2B, 0xE4, 0xEA, 0xFF};
};

struct ModSettings {
    AnimationStyle animationStyle = AnimationStyle::IosDynamicIsland;
    NotchShape notchShape = NotchShape::Floating;
    ThemeMode themeMode = ThemeMode::Auto;
    bool hideDefaultBanner = true;
    ClickAction clickAction = ClickAction::OpenApp;
    SoundMode soundMode = SoundMode::WindowsDefault;
    std::wstring customSoundPath;
    int customSoundVolume = 85;
    int durationMs = 3800;
    int widthDip = 380;
    int heightDip = 60;
    int cornerRadiusDip = 28;
    int shoulderDip = 16;
    int topOffsetDip = 10;
    bool liquidGlass = true;
    bool glassBackdrop = true;
    bool ambientMode = true;
    bool hasCustomTint = false;
    Rgba customTintColor{0x1C, 0x1C, 0x1E, 0x80};
    Rgba accentColor{0x2B, 0xE4, 0xEA, 0xFF};
    enum class DisplayMonitorMode {
        Primary,
        Cursor,
        ActiveWindow,
        Monitor1,
        Monitor2,
        Monitor3,
        Monitor4,
    };
    DisplayMonitorMode displayMonitor = DisplayMonitorMode::Primary;
    bool followCursorMonitor = false;
    bool pauseOnHover = true;
    bool expandLongMessages = false;
    bool showInFullscreen = false;
    bool bypassQuietHours = false;
    bool allowScreenCapture = false;
};

TargetProcess g_target = TargetProcess::Other;
std::mutex g_settingsMutex;
ModSettings g_settings;
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_hideDefaultBanner{true};
std::atomic<int> g_shellSoundMode{0};
std::atomic<bool> g_showInFullscreen{false};
std::atomic<bool> g_bypassQuietHours{false};

bool ParseHexColor(PCWSTR str, Rgba& out) {
    if (!str || !str[0]) return false;
    if (str[0] == L'#') str++;
    size_t len = wcslen(str);
    if (len != 6 && len != 8) return false;

    auto hexByte = [](WCHAR hi, WCHAR lo, uint8_t& byteOut) -> bool {
        auto val = [](WCHAR c) -> int {
            if (c >= L'0' && c <= L'9') return c - L'0';
            if (c >= L'a' && c <= L'f') return 10 + (c - L'a');
            if (c >= L'A' && c <= L'F') return 10 + (c - L'A');
            return -1;
        };
        int h = val(hi), l = val(lo);
        if (h < 0 || l < 0) return false;
        byteOut = static_cast<uint8_t>((h << 4) | l);
        return true;
    };

    Rgba c{};
    if (!hexByte(str[0], str[1], c.r) ||
        !hexByte(str[2], str[3], c.g) ||
        !hexByte(str[4], str[5], c.b)) {
        return false;
    }
    if (len == 8) {
        if (!hexByte(str[6], str[7], c.a)) return false;
    } else {
        c.a = 0xFF;
    }
    out = c;
    return true;
}

std::wstring TrimOuterQuotesAndSpace(std::wstring s) {
    while (!s.empty() && (iswspace(s.front()) || s.front() == L'"')) {
        s.erase(s.begin());
    }
    while (!s.empty() && (iswspace(s.back()) || s.back() == L'"')) {
        s.pop_back();
    }
    return s;
}

void LoadSettings() {
    ModSettings s;

    auto animStr = WindhawkUtils::StringSetting::make(L"animationStyle");
    if (_wcsicmp(animStr, L"mac") == 0) {
        s.animationStyle = AnimationStyle::MacSmoothDrop;
    } else {
        s.animationStyle = AnimationStyle::IosDynamicIsland;
    }

    auto shapeStr = WindhawkUtils::StringSetting::make(L"notchShape");
    if (_wcsicmp(shapeStr, L"hanging") == 0) {
        s.notchShape = NotchShape::Hanging;
    } else {
        s.notchShape = NotchShape::Floating;
    }

    auto themeStr = WindhawkUtils::StringSetting::make(L"themeMode");
    if (_wcsicmp(themeStr, L"light") == 0) {
        s.themeMode = ThemeMode::Light;
    } else if (_wcsicmp(themeStr, L"dark") == 0) {
        s.themeMode = ThemeMode::Dark;
    } else {
        s.themeMode = ThemeMode::Auto;
    }

    s.hideDefaultBanner = Wh_GetIntSetting(L"hideDefaultBanner") != 0;

    auto clickStr = WindhawkUtils::StringSetting::make(L"clickAction");
    if (_wcsicmp(clickStr, L"dismiss") == 0) {
        s.clickAction = ClickAction::DismissOnly;
    } else {
        s.clickAction = ClickAction::OpenApp;
    }

    auto soundStr = WindhawkUtils::StringSetting::make(L"soundMode");
    if (_wcsicmp(soundStr, L"custom") == 0) {
        s.soundMode = SoundMode::CustomFile;
    } else if (_wcsicmp(soundStr, L"silent") == 0) {
        s.soundMode = SoundMode::Silent;
    } else {
        s.soundMode = SoundMode::WindowsDefault;
    }

    auto soundPathStr = WindhawkUtils::StringSetting::make(L"customSoundPath");
    s.customSoundPath = TrimOuterQuotesAndSpace(soundPathStr.get());

    s.customSoundVolume =
        std::clamp(Wh_GetIntSetting(L"customSoundVolume"), 1, 100);
    s.durationMs = std::clamp(Wh_GetIntSetting(L"durationMs"), 1000, 30000);
    s.widthDip = std::clamp(Wh_GetIntSetting(L"widthDip"), 260, 720);
    s.heightDip = std::clamp(Wh_GetIntSetting(L"heightDip"), 46, 140);
    s.cornerRadiusDip = std::clamp(Wh_GetIntSetting(L"cornerRadiusDip"), 8, 48);
    s.shoulderDip = std::clamp(Wh_GetIntSetting(L"shoulderDip"), 0, 28);
    s.topOffsetDip = std::clamp(Wh_GetIntSetting(L"topOffsetDip"), 2, 48);

    s.liquidGlass = Wh_GetIntSetting(L"liquidGlass") != 0;
    s.glassBackdrop = Wh_GetIntSetting(L"glassBackdrop") != 0;
    s.ambientMode = Wh_GetIntSetting(L"ambientMode") != 0;
    auto monStr = WindhawkUtils::StringSetting::make(L"displayMonitor");
    if (_wcsicmp(monStr, L"cursor") == 0) {
        s.displayMonitor = ModSettings::DisplayMonitorMode::Cursor;
    } else if (_wcsicmp(monStr, L"active_window") == 0) {
        s.displayMonitor = ModSettings::DisplayMonitorMode::ActiveWindow;
    } else if (_wcsicmp(monStr, L"monitor_1") == 0) {
        s.displayMonitor = ModSettings::DisplayMonitorMode::Monitor1;
    } else if (_wcsicmp(monStr, L"monitor_2") == 0) {
        s.displayMonitor = ModSettings::DisplayMonitorMode::Monitor2;
    } else if (_wcsicmp(monStr, L"monitor_3") == 0) {
        s.displayMonitor = ModSettings::DisplayMonitorMode::Monitor3;
    } else if (_wcsicmp(monStr, L"monitor_4") == 0) {
        s.displayMonitor = ModSettings::DisplayMonitorMode::Monitor4;
    } else {
        s.displayMonitor = ModSettings::DisplayMonitorMode::Primary;
    }
    s.followCursorMonitor = Wh_GetIntSetting(L"followCursorMonitor") != 0;
    s.pauseOnHover = Wh_GetIntSetting(L"pauseOnHover") != 0;
    s.expandLongMessages = Wh_GetIntSetting(L"expandLongMessages") != 0;
    s.showInFullscreen = Wh_GetIntSetting(L"showInFullscreen") != 0;
    s.bypassQuietHours = Wh_GetIntSetting(L"bypassQuietHours") != 0;
    s.allowScreenCapture = Wh_GetIntSetting(L"allowScreenCapture") != 0;

    auto tintStr = WindhawkUtils::StringSetting::make(L"customTintColor");
    std::wstring trimmedTint = TrimOuterQuotesAndSpace(tintStr.get());
    s.hasCustomTint = ParseHexColor(trimmedTint.c_str(), s.customTintColor);

    auto accentStr = WindhawkUtils::StringSetting::make(L"accentColor");
    ParseHexColor(accentStr, s.accentColor);

    g_hideDefaultBanner.store(s.hideDefaultBanner);
    g_shellSoundMode.store(static_cast<int>(s.soundMode));
    g_showInFullscreen.store(s.showInFullscreen);
    g_bypassQuietHours.store(s.bypassQuietHours);

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(s);
}

ModSettings GetSettingsCopy() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ---------------------------------------------------------------------------
// Localized Windows Toast Banner Identification
// ---------------------------------------------------------------------------

constexpr const wchar_t* kBannerTitles[] = {
    L"Nuwe kennisgewing",
    L"አዲስ ማሳወቂያ",
    L"নতুন জাননী",
    L"Yeni bildiriş",
    L"Новае апавяшчэнне",
    L"নতুন বিজ্ঞপ্তি",
    L"Novo obavještenje",
    L"Notificació nova",
    L"ᎢᏤᎢ ᎧᏃᎮᏓ",
    L"Hysbysiad newydd",
    L"اعلان جدید",
    L"Bagong notification",
    L"Fógra nua",
    L"Brath ùr",
    L"નવી સૂચના",
    L"नई अधिसूचना",
    L"Նոր ծանուցում",
    L"Ný tilkynning",
    L"ახალი შეტყობინება",
    L"Жаңа хабарландыру",
    L"ការ\u200bជូន\u200bដំណឹង\u200bថ្មី",
    L"ಹೊಸ ಪ್ರಕಟಣೆ",
    L"नवी अधिसुचोवणी",
    L"Nei Notifikatioun",
    L"ການແຈ້ງເຕືອນໃໝ່",
    L"Whakamōhiotanga hōu",
    L"Ново известување",
    L"പുതിയ അറിയിപ്പ്",
    L"नवीन सूचना",
    L"Pemberitahuan baharu",
    L"Notifika ġdida",
    L"नयाँ सूचना",
    L"Nytt varsel",
    L"ନୂତନ ବିଜ୍ଞପ୍ତି",
    L"ਨਵੀਂ ਸੂਚਨਾ",
    L"Musuq willana",
    L"Njoftim i ri",
    L"Ново обавјештење",
    L"Ново обавештење",
    L"புதிய அறிவிப்பு",
    L"కొత్త నోటిఫికేషన్",
    L"Яңа белдерү",
    L"يېڭى ئۇقتۇرۇش",
    L"نئی اطلاع",
    L"Yangi xabarnoma",
    L"\u200f\u200fإعلام جديد",
    L"Ново известие",
    L"Nové oznámení",
    L"Ny meddelelse",
    L"Neue Benachrichtigung",
    L"Νέα ειδοποίηση",
    L"New notification",
    L"Notificación nueva",
    L"Nueva notificación",
    L"Uus teatis",
    L"Jakinarazpen berria",
    L"Uusi ilmoitus",
    L"Nouvelle notification",
    L"Nova notificación",
    L"הודעה חדשה",
    L"Nova obavijesti",
    L"Új értesítés",
    L"Pemberitahuan baru",
    L"Nuova notifica",
    L"新しい通知",
    L"새 알림",
    L"Naujas pranešimas",
    L"Jauns paziņojums",
    L"Ny varsling",
    L"Nieuwe melding",
    L"Nowe powiadomienie",
    L"Nova notificação",
    L"Notificare nouă",
    L"Новое уведомление",
    L"Nové oznámenie",
    L"Novo obvestilo",
    L"Novo obaveštenje",
    L"Nytt meddelande",
    L"การแจ้งให้ทราบใหม่",
    L"Yeni bildirim",
    L"Нове сповіщення",
    L"Thông báo mới",
    L"新通知",
};

bool IsToastWindowTitle(PCWSTR title) {
    if (!title || !title[0]) return false;
    for (const wchar_t* known : kBannerTitles) {
        if (wcscmp(title, known) == 0) return true;
    }
    return false;
}

bool IsCoreWindowClass(HWND hWnd) {
    WCHAR cls[40]{};
    return GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) > 0 &&
           wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0;
}

bool IsBannerTitleHwnd(HWND hWnd) {
    WCHAR title[64]{};
    if (!InternalGetWindowText(hWnd, title, ARRAYSIZE(title))) {
        return false;
    }
    return IsToastWindowTitle(title);
}

bool ProcessIsShellExperienceHost(DWORD pid) {
    if (pid == 0) return false;
    bool result = false;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (h) {
        WCHAR path[MAX_PATH]{};
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(h, 0, path, &size)) {
            const WCHAR* base = wcsrchr(path, L'\\');
            result = _wcsicmp(base ? base + 1 : path,
                              L"ShellExperienceHost.exe") == 0;
        }
        CloseHandle(h);
    }
    return result;
}

DWORD FindBannerProcessPid() {
    struct FindParam {
        DWORD pid = 0;
    } fp;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            if (!IsCoreWindowClass(hWnd) || !IsBannerTitleHwnd(hWnd)) {
                return TRUE;
            }
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            if (ProcessIsShellExperienceHost(pid)) {
                reinterpret_cast<FindParam*>(lParam)->pid = pid;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&fp));
    return fp.pid;
}

constexpr wchar_t kNotchWndClass[] = L"NotifyEnhancedNotchWnd";
constexpr wchar_t kAliveWndClass[] = L"NotifyEnhancedMarkerWnd";

bool QuietHoursActive() {
    using QueryWnf_t = LONG(NTAPI*)(const ULONGLONG*, const void*, const void*,
                                    ULONG*, void*, ULONG*);
    static QueryWnf_t queryWnf = reinterpret_cast<QueryWnf_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryWnfStateData"));
    if (!queryWnf) return false;
    constexpr ULONGLONG kQuietHoursState = 0x0D83063EA3BF1C75ULL;
    ULONG changeStamp = 0;
    ULONG profile = 0;
    ULONG size = sizeof(profile);
    return queryWnf(&kQuietHoursState, nullptr, nullptr, &changeStamp, &profile,
                    &size) >= 0 &&
           size == sizeof(profile) && profile != 0;
}

bool IsWindowFullscreenOnMonitor(HWND hWnd) {
    if (!hWnd || hWnd == GetShellWindow() || hWnd == GetDesktopWindow() ||
        !IsWindowVisible(hWnd) || IsIconic(hWnd)) {
        return false;
    }
    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked) {
        return false;
    }
    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if ((exStyle & (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE)) != 0) {
        return false;
    }
    WCHAR cls[40]{};
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) &&
        (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
         wcscmp(cls, L"Shell_TrayWnd") == 0 ||
         wcscmp(cls, L"SecondaryTrayWnd") == 0 ||
         wcscmp(cls, kNotchWndClass) == 0)) {
        return false;
    }
    RECT rc{};
    if (!GetWindowRect(hWnd, &rc)) return false;
    if ((rc.right - rc.left) < 300 || (rc.bottom - rc.top) < 200) {
        return false;
    }
    HMONITOR mon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL);
    if (!mon) return false;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) return false;
    if (rc.left > mi.rcMonitor.left + 2 || rc.top > mi.rcMonitor.top + 2 ||
        rc.right < mi.rcMonitor.right - 2 ||
        rc.bottom < mi.rcMonitor.bottom - 2) {
        return false;
    }

    // With auto-hide taskbar enabled, normal maximized windows cover the full
    // monitor rect. Reject standard desktop maximized windows (caption +
    // zoomed, or DWM invisible border overhang beyond monitor bounds).
    DWORD style = static_cast<DWORD>(GetWindowLongW(hWnd, GWL_STYLE));
    bool hasCaption = (style & WS_CAPTION) == WS_CAPTION;
    bool frameOverhang = (rc.left < mi.rcMonitor.left - 2 &&
                          rc.top < mi.rcMonitor.top - 2 &&
                          rc.right > mi.rcMonitor.right + 2 &&
                          rc.bottom > mi.rcMonitor.bottom + 2);
    if (frameOverhang || (hasCaption && IsZoomed(hWnd))) {
        return false;
    }
    return true;
}

bool IsFullscreenActive(QUERY_USER_NOTIFICATION_STATE* outState = nullptr) {
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&state))) {
        if (outState) *outState = state;
        if (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN ||
            state == QUNS_PRESENTATION_MODE) {
            return true;
        }
    }
    return IsWindowFullscreenOnMonitor(GetForegroundWindow());
}

// ===========================================================================
// PART 1: ShellExperienceHost.exe — Complete Toast Banner Suppression
// ===========================================================================

namespace ShellToastSuppressor {

constexpr LONG_PTR kGhostExStyle =
    WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;

std::mutex g_toastWndsMutex;
std::vector<HWND> g_toastWnds;
std::unordered_map<HWND, LONG_PTR> g_addedExStyles;
std::atomic<int> g_bannerLastX{INT_MIN};
std::atomic<int> g_bannerLastY{INT_MIN};

int OffscreenX() {
    return GetSystemMetrics(SM_XVIRTUALSCREEN) +
           GetSystemMetrics(SM_CXVIRTUALSCREEN) + 3200;
}

int OffscreenY() {
    return GetSystemMetrics(SM_YVIRTUALSCREEN) +
           GetSystemMetrics(SM_CYVIRTUALSCREEN) + 3200;
}

bool ShouldHideBannerNow() {
    if (!g_hideDefaultBanner.load()) return false;

    // Prefer explorer.exe's desktop-band marker window because
    // ShellExperienceHost runs in an AppContainer where foreground/fullscreen
    // checks can differ from explorer.exe.
    if (HWND marker = FindWindowW(kAliveWndClass, nullptr)) {
        WCHAR state[24]{};
        if (InternalGetWindowText(marker, state, ARRAYSIZE(state)) > 0) {
            return wcsncmp(state, L"hide", 4) == 0;
        }
        return true;
    }

    QUERY_USER_NOTIFICATION_STATE st = QUNS_ACCEPTS_NOTIFICATIONS;
    bool fullscreen = IsFullscreenActive(&st);
    if (st == QUNS_NOT_PRESENT || st == QUNS_PRESENTATION_MODE) {
        return false;
    }
    if (QuietHoursActive() && !g_bypassQuietHours.load()) {
        return g_showInFullscreen.load() && fullscreen;
    }
    if (fullscreen && !g_showInFullscreen.load()) {
        return false;
    }
    return true;
}

bool IsTrackedOrToastWindow(HWND hWnd) {
    if (!hWnd || !IsCoreWindowClass(hWnd)) return false;

    if (IsBannerTitleHwnd(hWnd)) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hWnd, &pid);
        if (g_target == TargetProcess::Explorer &&
            !ProcessIsShellExperienceHost(pid)) {
            return false;
        }
        std::lock_guard<std::mutex> lock(g_toastWndsMutex);
        if (std::find(g_toastWnds.begin(), g_toastWnds.end(), hWnd) ==
            g_toastWnds.end()) {
            g_toastWnds.push_back(hWnd);
        }
        return true;
    }

    std::lock_guard<std::mutex> lock(g_toastWndsMutex);
    return std::find(g_toastWnds.begin(), g_toastWnds.end(), hWnd) !=
           g_toastWnds.end();
}

using DwmSetWindowAttribute_t = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = nullptr;

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD,
                                           LPCWSTR,
                                           LPCWSTR,
                                           DWORD,
                                           int,
                                           int,
                                           int,
                                           int,
                                           HWND,
                                           HMENU,
                                           HINSTANCE,
                                           PVOID,
                                           DWORD);
CreateWindowInBand_t CreateWindowInBand_Original = nullptr;

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD,
                                             LPCWSTR,
                                             LPCWSTR,
                                             DWORD,
                                             int,
                                             int,
                                             int,
                                             int,
                                             HWND,
                                             HMENU,
                                             HINSTANCE,
                                             PVOID,
                                             DWORD,
                                             DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original = nullptr;

using SetWindowPos_t = BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);
SetWindowPos_t SetWindowPos_Original = nullptr;

using DeferWindowPos_t = HDWP(WINAPI*)(HDWP, HWND, HWND, int, int, int, int, UINT);
DeferWindowPos_t DeferWindowPos_Original = nullptr;

using MoveWindow_t = BOOL(WINAPI*)(HWND, int, int, int, int, BOOL);
MoveWindow_t MoveWindow_Original = nullptr;

using ShowWindow_t = BOOL(WINAPI*)(HWND, int);
ShowWindow_t ShowWindow_Original = nullptr;

using ShowWindowAsync_t = BOOL(WINAPI*)(HWND, int);
ShowWindowAsync_t ShowWindowAsync_Original = nullptr;

using SetWindowTextW_t = BOOL(WINAPI*)(HWND, LPCWSTR);
SetWindowTextW_t SetWindowTextW_Original = nullptr;

using CreateFileW_t = decltype(&CreateFileW);
CreateFileW_t CreateFileW_Original = nullptr;

void ApplyCloak(HWND hWnd, bool cloak) {
    BOOL val = cloak ? TRUE : FALSE;
    if (DwmSetWindowAttribute_Original) {
        DwmSetWindowAttribute_Original(hWnd, DWMWA_CLOAK, &val, sizeof(val));
    } else {
        DwmSetWindowAttribute(hWnd, DWMWA_CLOAK, &val, sizeof(val));
    }
}

void CallSetWindowPosSafe(HWND hWnd, int x, int y, UINT extraFlags = 0) {
    UINT flags = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | extraFlags;
    if (g_target == TargetProcess::Explorer) {
        flags |= SWP_ASYNCWINDOWPOS;
    }
    if (SetWindowPos_Original) {
        SetWindowPos_Original(hWnd, nullptr, x, y, 0, 0, flags);
    } else {
        SetWindowPos(hWnd, nullptr, x, y, 0, 0, flags);
    }
}

// Returns true if the window was ghosted by the mod and is now restored
// (or when suppressing). Only modifies styles inside ShellExperienceHost.
bool ApplyToastGhostStyle(HWND hWnd, bool suppress) {
    if (g_target != TargetProcess::ShellExperienceHost || !hWnd ||
        !IsWindow(hWnd)) {
        return false;
    }
    LONG_PTR ex = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if (suppress) {
        LONG_PTR added = kGhostExStyle & ~ex;
        {
            std::lock_guard<std::mutex> lock(g_toastWndsMutex);
            g_addedExStyles[hWnd] |= added;
        }
        if (added) {
            SetWindowLongPtrW(hWnd, GWL_EXSTYLE, ex | added);
        }
        // Alpha = 0 + WS_EX_TRANSPARENT ensures zero 1-frame flash and zero
        // mouse hover hit-testing even if DWM momentarily uncloaks the CoreWindow.
        SetLayeredWindowAttributes(hWnd, 0, 0, LWA_ALPHA);
        return true;
    } else {
        LONG_PTR added = 0;
        {
            std::lock_guard<std::mutex> lock(g_toastWndsMutex);
            auto it = g_addedExStyles.find(hWnd);
            if (it == g_addedExStyles.end()) {
                return false;
            }
            added = it->second;
            g_addedExStyles.erase(it);
        }
        SetLayeredWindowAttributes(hWnd, 0, 255, LWA_ALPHA);
        if (added) {
            SetWindowLongPtrW(hWnd, GWL_EXSTYLE, ex & ~added);
        }
        return true;
    }
}

// Undoes the mod's ghosting and cloak, wherever the window is now.
void UnghostToastWindow(HWND hWnd) {
    if (ApplyToastGhostStyle(hWnd, false)) {
        ApplyCloak(hWnd, false);
    }
}

void RestoreToastPositionIfOffscreen(HWND hWnd) {
    UnghostToastWindow(hWnd);
    int restoreX = g_bannerLastX.load();
    int restoreY = g_bannerLastY.load();
    if (restoreX == INT_MIN) return;
    RECT rc{};
    int offX = OffscreenX();
    if (GetWindowRect(hWnd, &rc) && rc.left >= offX - 500) {
        int y = (restoreY != INT_MIN) ? restoreY : rc.top;
        CallSetWindowPosSafe(hWnd, restoreX, y);
    }
}

void SuppressToastWindowNow(HWND hWnd) {
    ApplyCloak(hWnd, true);
    ApplyToastGhostStyle(hWnd, true);
    RECT rc{};
    int offX = OffscreenX();
    int offY = OffscreenY();
    if (GetWindowRect(hWnd, &rc)) {
        if (rc.left < offX - 500) {
            g_bannerLastX.store(rc.left);
            g_bannerLastY.store(rc.top);
        }
    }
    CallSetWindowPosSafe(hWnd, offX, offY, SWP_HIDEWINDOW);
}

void RefreshTrackedToasts(bool forceUncloak = false) {
    bool hide = !forceUncloak && ShouldHideBannerNow();
    std::vector<HWND> wnds;
    {
        std::lock_guard<std::mutex> lock(g_toastWndsMutex);
        g_toastWnds.erase(
            std::remove_if(g_toastWnds.begin(), g_toastWnds.end(),
                           [](HWND h) { return !IsWindow(h); }),
            g_toastWnds.end());
        for (auto it = g_addedExStyles.begin(); it != g_addedExStyles.end();) {
            if (!IsWindow(it->first)) it = g_addedExStyles.erase(it);
            else ++it;
        }
        wnds = g_toastWnds;
    }
    int offX = OffscreenX();
    int offY = OffscreenY();
    int restoreX = g_bannerLastX.load();
    int restoreY = g_bannerLastY.load();
    for (HWND h : wnds) {
        if (hide) {
            ApplyCloak(h, true);
            ApplyToastGhostStyle(h, true);
            RECT rc{};
            if (GetWindowRect(h, &rc) && rc.left < offX - 500) {
                g_bannerLastX.store(rc.left);
                g_bannerLastY.store(rc.top);
            }
            CallSetWindowPosSafe(h, offX, offY, SWP_HIDEWINDOW);
        } else {
            ApplyToastGhostStyle(h, false);
            ApplyCloak(h, false);
            RECT rc{};
            if (GetWindowRect(h, &rc) && restoreX != INT_MIN && rc.left >= offX - 500) {
                int y = (restoreY != INT_MIN) ? restoreY : rc.top;
                CallSetWindowPosSafe(h, restoreX, y);
            }
        }
    }
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hWnd,
                                          DWORD dwAttribute,
                                          LPCVOID pvAttribute,
                                          DWORD cbAttribute) {
    if (dwAttribute == DWMWA_CLOAK && IsTrackedOrToastWindow(hWnd) &&
        ShouldHideBannerNow()) {
        BOOL cloak = TRUE;
        return DwmSetWindowAttribute_Original(hWnd, dwAttribute, &cloak,
                                              sizeof(cloak));
    }
    return DwmSetWindowAttribute_Original(hWnd, dwAttribute, pvAttribute,
                                          cbAttribute);
}

void OnCreatedCoreWindow(HWND hWnd, LPCWSTR lpClassName, LPCWSTR lpWindowName) {
    if (!hWnd) return;
    bool textClass = (reinterpret_cast<ULONG_PTR>(lpClassName) &
                      ~static_cast<ULONG_PTR>(0xffff)) != 0;
    if (textClass && _wcsicmp(lpClassName, L"Windows.UI.Core.CoreWindow") == 0 &&
        IsToastWindowTitle(lpWindowName)) {
        {
            std::lock_guard<std::mutex> lock(g_toastWndsMutex);
            if (std::find(g_toastWnds.begin(), g_toastWnds.end(), hWnd) ==
                g_toastWnds.end()) {
                g_toastWnds.push_back(hWnd);
            }
        }
        if (ShouldHideBannerNow()) {
            SuppressToastWindowNow(hWnd);
        }
    }
}

HWND WINAPI CreateWindowInBand_Hook(DWORD dwExStyle,
                                    LPCWSTR lpClassName,
                                    LPCWSTR lpWindowName,
                                    DWORD dwStyle,
                                    int X,
                                    int Y,
                                    int nWidth,
                                    int nHeight,
                                    HWND hWndParent,
                                    HMENU hMenu,
                                    HINSTANCE hInstance,
                                    PVOID lpParam,
                                    DWORD dwBand) {
    bool textClass = (reinterpret_cast<ULONG_PTR>(lpClassName) &
                      ~static_cast<ULONG_PTR>(0xffff)) != 0;
    if (textClass &&
        _wcsicmp(lpClassName, L"Windows.UI.Core.CoreWindow") == 0 &&
        IsToastWindowTitle(lpWindowName) && ShouldHideBannerNow()) {
        X = OffscreenX();
    }
    HWND hWnd = CreateWindowInBand_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand);
    OnCreatedCoreWindow(hWnd, lpClassName, lpWindowName);
    return hWnd;
}

HWND WINAPI CreateWindowInBandEx_Hook(DWORD dwExStyle,
                                      LPCWSTR lpClassName,
                                      LPCWSTR lpWindowName,
                                      DWORD dwStyle,
                                      int X,
                                      int Y,
                                      int nWidth,
                                      int nHeight,
                                      HWND hWndParent,
                                      HMENU hMenu,
                                      HINSTANCE hInstance,
                                      PVOID lpParam,
                                      DWORD dwBand,
                                      DWORD dwTypeFlags) {
    bool textClass = (reinterpret_cast<ULONG_PTR>(lpClassName) &
                      ~static_cast<ULONG_PTR>(0xffff)) != 0;
    if (textClass &&
        _wcsicmp(lpClassName, L"Windows.UI.Core.CoreWindow") == 0 &&
        IsToastWindowTitle(lpWindowName) && ShouldHideBannerNow()) {
        X = OffscreenX();
    }
    HWND hWnd = CreateWindowInBandEx_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
    OnCreatedCoreWindow(hWnd, lpClassName, lpWindowName);
    return hWnd;
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    if ((uFlags & SWP_HIDEWINDOW) == 0 && IsTrackedOrToastWindow(hWnd)) {
        if (ShouldHideBannerNow()) {
            ApplyCloak(hWnd, true);
            ApplyToastGhostStyle(hWnd, true);
            int offX = OffscreenX();
            int offY = OffscreenY();
            if (uFlags & SWP_NOMOVE) {
                RECT rc{};
                if (GetWindowRect(hWnd, &rc) && rc.left < offX - 500) {
                    g_bannerLastX.store(rc.left);
                    g_bannerLastY.store(rc.top);
                }
                uFlags &= ~SWP_NOMOVE;
            } else if (X < offX - 500) {
                g_bannerLastX.store(X);
                g_bannerLastY.store(Y);
            }
            X = offX;
            Y = offY;
            uFlags &= ~SWP_SHOWWINDOW;
            uFlags |= SWP_HIDEWINDOW | SWP_NOACTIVATE;
        } else {
            UnghostToastWindow(hWnd);
            if (uFlags & SWP_NOMOVE) {
                int restoreX = g_bannerLastX.load();
                int restoreY = g_bannerLastY.load();
                RECT rc{};
                if (restoreX != INT_MIN && GetWindowRect(hWnd, &rc) &&
                    rc.left >= OffscreenX() - 500) {
                    X = restoreX;
                    Y = (restoreY != INT_MIN) ? restoreY : rc.top;
                    uFlags &= ~SWP_NOMOVE;
                }
            }
        }
    }
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

HDWP WINAPI DeferWindowPos_Hook(HDWP hWinPosInfo,
                                HWND hWnd,
                                HWND hWndInsertAfter,
                                int x,
                                int y,
                                int cx,
                                int cy,
                                UINT uFlags) {
    if ((uFlags & SWP_HIDEWINDOW) == 0 && IsTrackedOrToastWindow(hWnd)) {
        if (ShouldHideBannerNow()) {
            ApplyCloak(hWnd, true);
            ApplyToastGhostStyle(hWnd, true);
            int offX = OffscreenX();
            int offY = OffscreenY();
            if (uFlags & SWP_NOMOVE) {
                RECT rc{};
                if (GetWindowRect(hWnd, &rc) && rc.left < offX - 500) {
                    g_bannerLastX.store(rc.left);
                    g_bannerLastY.store(rc.top);
                }
                uFlags &= ~SWP_NOMOVE;
            } else if (x < offX - 500) {
                g_bannerLastX.store(x);
                g_bannerLastY.store(y);
            }
            x = offX;
            y = offY;
            uFlags &= ~SWP_SHOWWINDOW;
            uFlags |= SWP_HIDEWINDOW | SWP_NOACTIVATE;
        } else {
            UnghostToastWindow(hWnd);
        }
    }
    return DeferWindowPos_Original(hWinPosInfo, hWnd, hWndInsertAfter, x, y,
                                   cx, cy, uFlags);
}

BOOL WINAPI MoveWindow_Hook(HWND hWnd,
                            int X,
                            int Y,
                            int nWidth,
                            int nHeight,
                            BOOL bRepaint) {
    if (IsTrackedOrToastWindow(hWnd)) {
        if (ShouldHideBannerNow()) {
            ApplyCloak(hWnd, true);
            ApplyToastGhostStyle(hWnd, true);
            int offX = OffscreenX();
            int offY = OffscreenY();
            if (X < offX - 500) {
                g_bannerLastX.store(X);
                g_bannerLastY.store(Y);
            }
            X = offX;
            Y = offY;
        } else {
            UnghostToastWindow(hWnd);
        }
    }
    return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
}

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (nCmdShow != SW_HIDE && IsTrackedOrToastWindow(hWnd)) {
        if (ShouldHideBannerNow()) {
            SuppressToastWindowNow(hWnd);
            return ShowWindow_Original(hWnd, SW_HIDE);
        } else {
            RestoreToastPositionIfOffscreen(hWnd);
        }
    }
    return ShowWindow_Original(hWnd, nCmdShow);
}

BOOL WINAPI ShowWindowAsync_Hook(HWND hWnd, int nCmdShow) {
    if (nCmdShow != SW_HIDE && IsTrackedOrToastWindow(hWnd)) {
        if (ShouldHideBannerNow()) {
            SuppressToastWindowNow(hWnd);
            return ShowWindowAsync_Original(hWnd, SW_HIDE);
        } else {
            RestoreToastPositionIfOffscreen(hWnd);
        }
    }
    return ShowWindowAsync_Original(hWnd, nCmdShow);
}

BOOL WINAPI SetWindowTextW_Hook(HWND hWnd, LPCWSTR lpString) {
    BOOL res = SetWindowTextW_Original(hWnd, lpString);
    if (res && IsToastWindowTitle(lpString) && IsCoreWindowClass(hWnd) &&
        ShouldHideBannerNow()) {
        {
            std::lock_guard<std::mutex> lock(g_toastWndsMutex);
            if (std::find(g_toastWnds.begin(), g_toastWnds.end(), hWnd) ==
                g_toastWnds.end()) {
                g_toastWnds.push_back(hWnd);
            }
        }
        SuppressToastWindowNow(hWnd);
    }
    return res;
}

// Intercept Windows toast sound opens inside ShellExperienceHost instead of
// mutating global HKCU registry settings.
HANDLE WINAPI CreateFileW_Hook(LPCWSTR lpFileName,
                               DWORD dwDesiredAccess,
                               DWORD dwShareMode,
                               LPSECURITY_ATTRIBUTES lpSecurityAttributes,
                               DWORD dwCreationDisposition,
                               DWORD dwFlagsAndAttributes,
                               HANDLE hTemplateFile) {
    static const std::wstring mediaDir = []() {
        WCHAR dir[MAX_PATH]{};
        UINT n = GetWindowsDirectoryW(dir, ARRAYSIZE(dir));
        return (n > 0 && n < ARRAYSIZE(dir)) ? (std::wstring(dir) + L"\\Media\\")
                                            : std::wstring{};
    }();
    if (lpFileName && !mediaDir.empty() && g_shellSoundMode.load() != 0) {
        size_t len = wcslen(lpFileName);
        if (len > mediaDir.size() + 4 &&
            _wcsnicmp(lpFileName, mediaDir.c_str(), mediaDir.size()) == 0) {
            const wchar_t* file = lpFileName + mediaDir.size();
            bool shouldMute = false;
            if (HWND marker = FindWindowW(kAliveWndClass, nullptr)) {
                WCHAR state[24]{};
                if (InternalGetWindowText(marker, state, ARRAYSIZE(state)) > 0) {
                    shouldMute = (wcsstr(state, L"+mute") != nullptr);
                } else {
                    shouldMute = true;
                }
            }
            if (_wcsicmp(lpFileName + len - 4, L".wav") == 0 &&
                !wcschr(file, L'\\') && _wcsnicmp(file, L"Alarm", 5) != 0 &&
                _wcsnicmp(file, L"Ring", 4) != 0 && shouldMute) {
                SetLastError(ERROR_FILE_NOT_FOUND);
                return INVALID_HANDLE_VALUE;
            }
        }
    }
    return CreateFileW_Original(lpFileName, dwDesiredAccess, dwShareMode,
                                lpSecurityAttributes, dwCreationDisposition,
                                dwFlagsAndAttributes, hTemplateFile);
}

void TrackExistingToastWindows() {
    DWORD myPid = GetCurrentProcessId();
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            if (pid == static_cast<DWORD>(lParam) &&
                IsTrackedOrToastWindow(hWnd)) {
                if (ShouldHideBannerNow()) {
                    SuppressToastWindowNow(hWnd);
                }
            }
            return TRUE;
        },
        static_cast<LPARAM>(myPid));
}

BOOL Init() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) return FALSE;

    if (auto* p = reinterpret_cast<CreateWindowInBand_t>(
            GetProcAddress(user32, "CreateWindowInBand"))) {
        WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook,
                                       &CreateWindowInBand_Original);
    }
    if (auto* p = reinterpret_cast<CreateWindowInBandEx_t>(
            GetProcAddress(user32, "CreateWindowInBandEx"))) {
        WindhawkUtils::SetFunctionHook(p, CreateWindowInBandEx_Hook,
                                       &CreateWindowInBandEx_Original);
    }

    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                   &SetWindowPos_Original);
    WindhawkUtils::SetFunctionHook(DeferWindowPos, DeferWindowPos_Hook,
                                   &DeferWindowPos_Original);
    WindhawkUtils::SetFunctionHook(MoveWindow, MoveWindow_Hook,
                                   &MoveWindow_Original);
    WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook,
                                   &ShowWindow_Original);
    WindhawkUtils::SetFunctionHook(ShowWindowAsync, ShowWindowAsync_Hook,
                                   &ShowWindowAsync_Original);
    WindhawkUtils::SetFunctionHook(SetWindowTextW, SetWindowTextW_Hook,
                                   &SetWindowTextW_Original);
    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                   DwmSetWindowAttribute_Hook,
                                   &DwmSetWindowAttribute_Original);

    if (HMODULE kernelbase = GetModuleHandleW(L"kernelbase.dll")) {
        if (auto* cf = reinterpret_cast<CreateFileW_t>(
                GetProcAddress(kernelbase, "CreateFileW"))) {
            WindhawkUtils::SetFunctionHook(cf, CreateFileW_Hook,
                                           &CreateFileW_Original);
        }
    } else {
        WindhawkUtils::SetFunctionHook(CreateFileW, CreateFileW_Hook,
                                       &CreateFileW_Original);
    }

    TrackExistingToastWindows();
    return TRUE;
}



}  // namespace ShellToastSuppressor

// ===========================================================================
// PART 2: explorer.exe — Notify Enhanced Engine, Sound & Dynamic Island UI
// ===========================================================================

namespace NotifyIsland {

constexpr UINT WM_APP_NOTIFY = WM_APP + 101;
constexpr UINT WM_APP_ANIM_DONE = WM_APP + 102;
constexpr UINT WM_APP_SETTINGS = WM_APP + 103;

constexpr UINT_PTR TIMER_EXPIRE = 1;
constexpr UINT_PTR TIMER_SETTLE_FALLBACK = 2;
constexpr UINT_PTR TIMER_MORPH_EXPAND = 3;
constexpr UINT_PTR TIMER_MORPH_HIDE = 4;
constexpr UINT_PTR TIMER_CURSOR_POLL = 5;
constexpr UINT_PTR TIMER_HOOK_REFRESH = 6;
constexpr UINT_PTR TIMER_LIQUID_REFRACT = 7;
constexpr UINT_PTR TIMER_MARKER_REFRESH = 8;

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

// ---------------------------------------------------------------------------
// Optical Liquid Glass SDF & Bilinear Backdrop Sampling Helpers
// ---------------------------------------------------------------------------

inline float LgClampF(float v, float lo, float hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

inline uint8_t LgClampByte(float v) {
    if (v <= 0.0f) return 0;
    if (v >= 255.0f) return 255;
    return static_cast<uint8_t>(v + 0.5f);
}

inline float LgSdRoundedBox(float px, float py, float halfW, float halfH, float r) {
    float qx = std::fabs(px) - (halfW - r);
    float qy = std::fabs(py) - (halfH - r);
    float ox = (std::max)(qx, 0.0f);
    float oy = (std::max)(qy, 0.0f);
    return std::sqrt(ox * ox + oy * oy) + (std::min)((std::max)(qx, qy), 0.0f) - r;
}

inline void LgSampleBGRA(const uint8_t* src, int w, int h, float fx, float fy,
                         float& outR, float& outG, float& outB) {
    fx = LgClampF(fx, 0.0f, static_cast<float>(w - 1) - 0.001f);
    fy = LgClampF(fy, 0.0f, static_cast<float>(h - 1) - 0.001f);
    int x0 = static_cast<int>(fx);
    int y0 = static_cast<int>(fy);
    int x1 = (std::min)(x0 + 1, w - 1);
    int y1 = (std::min)(y0 + 1, h - 1);
    float tx = fx - static_cast<float>(x0);
    float ty = fy - static_cast<float>(y0);

    const uint8_t* p00 = src + (y0 * w + x0) * 4;
    const uint8_t* p10 = src + (y0 * w + x1) * 4;
    const uint8_t* p01 = src + (y1 * w + x0) * 4;
    const uint8_t* p11 = src + (y1 * w + x1) * 4;

    float w00 = (1.0f - tx) * (1.0f - ty);
    float w10 = tx * (1.0f - ty);
    float w01 = (1.0f - tx) * ty;
    float w11 = tx * ty;

    outB = p00[0] * w00 + p10[0] * w10 + p01[0] * w01 + p11[0] * w11;
    outG = p00[1] * w00 + p10[1] * w10 + p01[1] * w01 + p11[1] * w11;
    outR = p00[2] * w00 + p10[2] * w10 + p01[2] * w01 + p11[2] * w11;
}

struct NotificationItem {
    std::wstring appName;
    std::wstring title;
    std::wstring body;
    std::wstring aumid;
    std::wstring launchArgs;
    std::wstring activationType;
    std::vector<uint8_t> iconPixels;
    int iconW = 0;
    int iconH = 0;
    bool silentAudio = false;
    bool loopingAudio = false;
    bool minimalFullscreen = false;
};

void PlayCustomSoundForItem(const NotificationItem& item);

std::mutex g_queueMutex;
std::deque<NotificationItem> g_pendingNotifications;
std::atomic<HWND> g_notchHwnd{nullptr};
std::atomic<HWND> g_markerHwnd{nullptr};

void UpdateMarkerWindowState() {
    HWND marker = g_markerHwnd.load();
    if (!marker) return;

    QUERY_USER_NOTIFICATION_STATE st = QUNS_ACCEPTS_NOTIFICATIONS;
    bool fullscreen = IsFullscreenActive(&st);
    bool islandActive = true;
    if (st == QUNS_NOT_PRESENT || st == QUNS_PRESENTATION_MODE) {
        islandActive = false;
    } else if (QuietHoursActive() && !g_bypassQuietHours.load()) {
        islandActive = g_showInFullscreen.load() && fullscreen;
    } else if (fullscreen && !g_showInFullscreen.load()) {
        islandActive = false;
    }

    bool hideBanner = g_hideDefaultBanner.load() && islandActive;
    bool muteNativeSound = (g_shellSoundMode.load() != 0) &&
                           !(QuietHoursActive() && !g_bypassQuietHours.load() &&
                             !(g_showInFullscreen.load() && fullscreen));

    std::wstring state = hideBanner ? L"hide" : L"pass";
    if (muteNativeSound) {
        state += L"+mute";
    }
    static std::wstring s_lastMarkerState;
    if (state != s_lastMarkerState) {
        s_lastMarkerState = state;
        SetWindowTextW(marker, state.c_str());
    }
}
HANDLE g_uiThread = nullptr;
HANDLE g_watcherThread = nullptr;
HANDLE g_stopEvent = nullptr;
HANDLE g_wakeEvent = nullptr;

// ---------------------------------------------------------------------------
// Windows Quiet Hours, Per-App Banner Rules & Audio Eligibility (Read-Only)
// ---------------------------------------------------------------------------

DWORD ReadUserDword(const wchar_t* subkey,
                    const wchar_t* valueName,
                    DWORD defaultVal) {
    DWORD val = defaultVal;
    DWORD sz = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER, subkey, valueName, RRF_RT_REG_DWORD,
                     nullptr, &val, &sz) == ERROR_SUCCESS &&
        sz == sizeof(val)) {
        return val;
    }
    return defaultVal;
}

bool BannerAllowed(const std::wstring& aumid, bool* outFullscreen = nullptr) {
    if (outFullscreen) *outFullscreen = false;
    constexpr wchar_t kNotifSettings[] =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\"
        L"Settings";
    if (!ReadUserDword(
            L"Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications",
            L"ToastEnabled", 1) ||
        !ReadUserDword(kNotifSettings, L"NOC_GLOBAL_SETTING_TOASTS_ENABLED",
                       1)) {
        return false;
    }
    if (!aumid.empty()) {
        std::wstring appSubkey = std::wstring(kNotifSettings) + L"\\" + aumid;
        if (!ReadUserDword(appSubkey.c_str(), L"Enabled", 1) ||
            !ReadUserDword(appSubkey.c_str(), L"ShowBanner", 1)) {
            return false;
        }
    }

    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    bool fullscreen = IsFullscreenActive(&state);
    if (outFullscreen) *outFullscreen = fullscreen;
    if (state == QUNS_NOT_PRESENT || state == QUNS_PRESENTATION_MODE) {
        return false;
    }
    if ((QuietHoursActive() && !g_bypassQuietHours.load()) || fullscreen) {
        return g_showInFullscreen.load() && fullscreen;
    }
    return true;
}

bool IsAppAudioAllowed(const std::wstring& aumid) {
    constexpr wchar_t kNotifSettings[] =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\"
        L"Settings";
    if (!ReadUserDword(kNotifSettings,
                       L"NOC_GLOBAL_SETTING_ALLOW_NOTIFICATION_SOUND", 1)) {
        return false;
    }
    if (!aumid.empty()) {
        std::wstring appSubkey = std::wstring(kNotifSettings) + L"\\" + aumid;
        if (!ReadUserDword(appSubkey.c_str(), L"SoundFile", 1)) {
            return false;
        }
    }
    return true;
}

bool IsShellProcessWait() {
    for (;;) {
        if (HWND shell = GetShellWindow()) {
            DWORD pid = 0;
            GetWindowThreadProcessId(shell, &pid);
            return pid == GetCurrentProcessId();
        }
        if (!g_stopEvent ||
            WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0) {
            return false;
        }
    }
}

// ---------------------------------------------------------------------------
// Custom Sound Player (WinRT MediaPlayer on UI STA thread)
// ---------------------------------------------------------------------------

struct CustomSoundPlayer {
    wmp::MediaPlayer player{nullptr};

    void EnsureInit() {
        if (!player) {
            player = wmp::MediaPlayer();
            player.AutoPlay(true);
        }
    }

    void PlayIfConfigured(const NotificationItem& item) {
        if (item.silentAudio || item.loopingAudio ||
            !IsAppAudioAllowed(item.aumid)) {
            return;
        }
        auto s = GetSettingsCopy();
        const std::wstring& soundPath = s.customSoundPath;
        if (s.soundMode != SoundMode::CustomFile || soundPath.empty()) {
            return;
        }
        DWORD attrs = GetFileAttributesW(soundPath.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES ||
            (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
            return;
        }

        try {
            EnsureInit();
            WCHAR urlBuf[2084]{};
            DWORD urlLen = ARRAYSIZE(urlBuf);
            if (FAILED(UrlCreateFromPathW(soundPath.c_str(), urlBuf,
                                          &urlLen, 0))) {
                return;
            }
            player.Volume(static_cast<double>(s.customSoundVolume) / 100.0);
            auto src = wmc::MediaSource::CreateFromUri(wf::Uri(urlBuf));
            player.Source(src);
            player.Play();
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"CustomSoundPlayer error 0x%08X: %s",
                   static_cast<unsigned>(e.code().value),
                   e.message().c_str());
        }
    }

    void Shutdown() {
        if (player) {
            try {
                player.Pause();
                player.Source(nullptr);
                player.Close();
            } catch (...) {
            }
            player = nullptr;
        }
    }
};

// ---------------------------------------------------------------------------
// UTF-8 / XML Toast Payload Helpers
// ---------------------------------------------------------------------------

std::wstring Utf8ToWide(const char* utf8, int len = -1) {
    if (!utf8) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, utf8, len, nullptr, 0);
    if (needed <= 0) return {};
    std::wstring out(needed, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8, len, out.data(), needed);
    if (len == -1 && !out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}

std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, w.data(),
                                     static_cast<int>(w.size()), nullptr, 0,
                                     nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(needed, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()),
                        out.data(), needed, nullptr, nullptr);
    return out;
}

std::wstring DecodeXmlEntities(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == L'&') {
            auto semi = s.find(L';', i + 1);
            if (semi != std::wstring::npos && semi - i <= 10) {
                std::wstring ent = s.substr(i + 1, semi - i - 1);
                if (ent == L"amp") {
                    out += L'&';
                    i = semi;
                    continue;
                }
                if (ent == L"lt") {
                    out += L'<';
                    i = semi;
                    continue;
                }
                if (ent == L"gt") {
                    out += L'>';
                    i = semi;
                    continue;
                }
                if (ent == L"quot") {
                    out += L'"';
                    i = semi;
                    continue;
                }
                if (ent == L"apos") {
                    out += L'\'';
                    i = semi;
                    continue;
                }
                if (ent.size() >= 2 && ent[0] == L'#') {
                    wchar_t* endPtr = nullptr;
                    unsigned long cp = 0;
                    if (ent[1] == L'x' || ent[1] == L'X') {
                        cp = wcstoul(ent.c_str() + 2, &endPtr, 16);
                    } else {
                        cp = wcstoul(ent.c_str() + 1, &endPtr, 10);
                    }
                    if (endPtr && *endPtr == L'\0' && cp > 0 && cp <= 0xFFFF) {
                        out += static_cast<wchar_t>(cp);
                        i = semi;
                        continue;
                    }
                }
            }
        }
        out += s[i];
    }
    return out;
}

std::wstring Trim(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && iswspace(s[start])) start++;
    size_t end = s.size();
    while (end > start && iswspace(s[end - 1])) end--;
    return s.substr(start, end - start);
}

std::wstring ExtractXmlAttr(const std::wstring& tagText, const wchar_t* attr) {
    std::wstring needle = std::wstring(attr) + L"=";
    size_t pos = tagText.find(needle);
    if (pos == std::wstring::npos) return {};
    pos += needle.size();
    if (pos >= tagText.size()) return {};
    WCHAR q = tagText[pos];
    if (q != L'"' && q != L'\'') return {};
    size_t end = tagText.find(q, pos + 1);
    if (end == std::wstring::npos) return {};
    return DecodeXmlEntities(tagText.substr(pos + 1, end - (pos + 1)));
}

void ParseToastXml(const std::wstring& xml,
                   std::vector<std::wstring>& outLines,
                   std::wstring& outLaunchArgs,
                   std::wstring& outActivationType,
                   std::wstring& outImageSrc,
                   bool& outSilentAudio,
                   bool& outLoopingAudio) {
    outSilentAudio = false;
    outLoopingAudio = false;

    if (size_t tOpen = xml.find(L"<toast"); tOpen != std::wstring::npos) {
        if (size_t tEnd = xml.find(L'>', tOpen); tEnd != std::wstring::npos) {
            std::wstring toastTag = xml.substr(tOpen, tEnd - tOpen + 1);
            outLaunchArgs = ExtractXmlAttr(toastTag, L"launch");
            outActivationType = ExtractXmlAttr(toastTag, L"activationType");
        }
    }

    if (size_t aOpen = xml.find(L"<audio"); aOpen != std::wstring::npos) {
        if (size_t aEnd = xml.find(L'>', aOpen); aEnd != std::wstring::npos) {
            std::wstring audioTag = xml.substr(aOpen, aEnd - aOpen + 1);
            std::wstring silentVal = ExtractXmlAttr(audioTag, L"silent");
            outSilentAudio = (_wcsicmp(silentVal.c_str(), L"true") == 0);
            std::wstring srcVal = ExtractXmlAttr(audioTag, L"src");
            if (srcVal.find(L"Looping") != std::wstring::npos) {
                outLoopingAudio = true;
            }
        }
    }

    size_t imgPos = 0;
    std::wstring fallbackImg;
    while (imgPos < xml.size()) {
        size_t iOpen = xml.find(L"<image", imgPos);
        if (iOpen == std::wstring::npos) break;
        size_t iEnd = xml.find(L'>', iOpen);
        if (iEnd == std::wstring::npos) break;
        std::wstring imgTag = xml.substr(iOpen, iEnd - iOpen + 1);
        std::wstring placement = ExtractXmlAttr(imgTag, L"placement");
        std::wstring src = ExtractXmlAttr(imgTag, L"src");
        if (!src.empty()) {
            if (_wcsicmp(placement.c_str(), L"appLogoOverride") == 0) {
                outImageSrc = src;
                break;
            }
            if (fallbackImg.empty()) fallbackImg = src;
        }
        imgPos = iEnd + 1;
    }
    if (outImageSrc.empty() && !fallbackImg.empty()) {
        if (fallbackImg.find(L"://") == std::wstring::npos ||
            _wcsnicmp(fallbackImg.c_str(), L"file://", 7) == 0) {
            outImageSrc = fallbackImg;
        }
    }

    size_t pos = 0;
    while (pos < xml.size()) {
        size_t open = xml.find(L"<text", pos);
        if (open == std::wstring::npos) break;
        WCHAR nextCh = (open + 5 < xml.size()) ? xml[open + 5] : L'\0';
        if (nextCh != L'>' && !iswspace(nextCh) && nextCh != L'/') {
            pos = open + 5;
            continue;
        }
        size_t gt = xml.find(L'>', open);
        if (gt == std::wstring::npos) break;
        if (gt > open && xml[gt - 1] == L'/') {
            pos = gt + 1;
            continue;
        }
        size_t close = xml.find(L"</text>", gt + 1);
        if (close == std::wstring::npos) break;
        std::wstring raw = xml.substr(gt + 1, close - (gt + 1));
        std::wstring clean = Trim(DecodeXmlEntities(raw));
        if (!clean.empty()) {
            outLines.push_back(std::move(clean));
        }
        pos = close + 7;
    }
}

std::wstring FriendlyNameFromAumid(const std::wstring& aumid) {
    if (aumid.empty()) return L"Notification";

    IShellItem* item = nullptr;
    if (SUCCEEDED(SHCreateItemInKnownFolder(FOLDERID_AppsFolder, 0,
                                            aumid.c_str(), IID_PPV_ARGS(&item))) &&
        item) {
        PWSTR name = nullptr;
        std::wstring resolved;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
            name) {
            resolved = name;
            CoTaskMemFree(name);
        }
        item->Release();
        if (!resolved.empty()) return resolved;
    }

    std::wstring s = aumid;
    if (auto slash = s.find_last_of(L"\\/"); slash != std::wstring::npos) {
        s = s.substr(slash + 1);
    }
    if (auto bang = s.find(L'!'); bang != std::wstring::npos) {
        s = s.substr(0, bang);
    }
    if (_wcsnicmp(s.c_str(), L"NotifyIconGeneratedAumid", 24) == 0) {
        return L"System Tray";
    }
    if (auto underscore = s.find(L'_'); underscore != std::wstring::npos) {
        std::wstring prefix = s.substr(0, underscore);
        if (auto dot = prefix.find_last_of(L'.'); dot != std::wstring::npos) {
            s = prefix.substr(dot + 1);
        } else {
            s = prefix;
        }
    } else if (auto dot = s.find_last_of(L'.'); dot != std::wstring::npos) {
        std::wstring tail = s.substr(dot + 1);
        if (_wcsicmp(tail.c_str(), L"exe") == 0 && dot > 0) {
            s = s.substr(0, dot);
            if (auto dot2 = s.find_last_of(L'.'); dot2 != std::wstring::npos) {
                s = s.substr(dot2 + 1);
            }
        } else {
            s = tail;
        }
    }
    return s.empty() ? L"Notification" : s;
}

// ---------------------------------------------------------------------------
// Notification Activation (Open App / Link on Left-Click)
// ---------------------------------------------------------------------------

bool IsSafeProtocolUri(const std::wstring& raw, UINT* outScheme = nullptr) {
    if (raw.empty()) return false;
    PARSEDURLW pu{sizeof(pu)};
    if (FAILED(ParseURLW(raw.c_str(), &pu)) || pu.cchProtocol <= 1) {
        return false;
    }
    switch (pu.nScheme) {
        case URL_SCHEME_HTTP:
        case URL_SCHEME_HTTPS:
        case URL_SCHEME_MAILTO:
        case URL_SCHEME_UNKNOWN:
            break;
        default:
            return false;
    }
    if (outScheme) *outScheme = pu.nScheme;
    return true;
}

void ActivateNotificationTarget(const NotificationItem& item) {
    if (!item.launchArgs.empty() &&
        _wcsicmp(item.activationType.c_str(), L"protocol") == 0) {
        if (IsSafeProtocolUri(item.launchArgs)) {
            ShellExecuteW(nullptr, L"open", item.launchArgs.c_str(), nullptr,
                          nullptr, SW_SHOWNORMAL);
        }
        return;
    }

    if (!item.aumid.empty()) {
        winrt::com_ptr<IApplicationActivationManager> aam;
        if (SUCCEEDED(CoCreateInstance(CLSID_ApplicationActivationManager,
                                       nullptr, CLSCTX_LOCAL_SERVER,
                                       IID_PPV_ARGS(aam.put()))) &&
            aam) {
            DWORD pid = 0;
            if (!item.launchArgs.empty() &&
                SUCCEEDED(aam->ActivateApplication(
                    item.aumid.c_str(), item.launchArgs.c_str(), AO_NONE,
                    &pid))) {
                return;
            }
            if (SUCCEEDED(aam->ActivateApplication(item.aumid.c_str(), nullptr,
                                                   AO_NONE, &pid))) {
                return;
            }
        }
    }

    if (!item.launchArgs.empty()) {
        size_t httpPos = item.launchArgs.find(L"https://");
        if (httpPos == std::wstring::npos) {
            httpPos = item.launchArgs.find(L"http://");
        }
        if (httpPos != std::wstring::npos) {
            size_t endPos = item.launchArgs.find(L'|', httpPos);
            std::wstring url =
                (endPos == std::wstring::npos)
                    ? item.launchArgs.substr(httpPos)
                    : item.launchArgs.substr(httpPos, endPos - httpPos);
            UINT scheme = URL_SCHEME_INVALID;
            if (IsSafeProtocolUri(url, &scheme) &&
                (scheme == URL_SCHEME_HTTP || scheme == URL_SCHEME_HTTPS)) {
                ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr,
                              SW_SHOWNORMAL);
                return;
            }
        }
    }

    if (!item.aumid.empty()) {
        std::wstring shellTarget = L"shell:AppsFolder\\" + item.aumid;
        HINSTANCE r = ShellExecuteW(nullptr, L"open", shellTarget.c_str(),
                                    nullptr, nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<INT_PTR>(r) > 32) {
            return;
        }
    }

    if (!item.appName.empty() &&
        _wcsicmp(item.appName.c_str(), L"Notification") != 0) {
        struct FindParam {
            const std::wstring* appName;
            HWND found = nullptr;
        } fp{&item.appName};
        EnumWindows(
            [](HWND hWnd, LPARAM lParam) -> BOOL {
                auto* p = reinterpret_cast<FindParam*>(lParam);
                if (!IsWindowVisible(hWnd)) return TRUE;
                WCHAR title[256]{};
                if (GetWindowTextW(hWnd, title, ARRAYSIZE(title)) > 0) {
                    if (wcsstr(title, p->appName->c_str())) {
                        p->found = hWnd;
                        return FALSE;
                    }
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&fp));
        if (fp.found) {
            if (IsIconic(fp.found)) ShowWindow(fp.found, SW_RESTORE);
            SetForegroundWindow(fp.found);
        }
    }
}

// ---------------------------------------------------------------------------
// Background Icon Loaders
// ---------------------------------------------------------------------------

struct CachedIcon {
    std::vector<uint8_t> pixels;
    int w = 0;
    int h = 0;
};

CachedIcon LoadIconFromImageFile(const std::wstring& path, int targetPx) {
    CachedIcon out;
    if (path.empty()) return out;

    std::wstring cleanPath = path;
    if (UrlIsW(cleanPath.c_str(), URLIS_URL)) {
        if (!UrlIsW(cleanPath.c_str(), URLIS_FILEURL)) {
            return out;
        }
        WCHAR buf[MAX_PATH]{};
        DWORD len = ARRAYSIZE(buf);
        if (FAILED(PathCreateFromUrlW(cleanPath.c_str(), buf, &len, 0))) {
            return out;
        }
        cleanPath = buf;
    }

    // Reject UNC / network shares to prevent unintended outbound SMB connections.
    if (cleanPath.empty() || cleanPath.rfind(L"\\\\", 0) == 0 ||
        PathIsUNCW(cleanPath.c_str()) || PathIsNetworkPathW(cleanPath.c_str())) {
        return out;
    }

    DWORD attrs = GetFileAttributesW(cleanPath.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES ||
        (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        return out;
    }

    winrt::com_ptr<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(wic.put()))) ||
        !wic) {
        return out;
    }

    winrt::com_ptr<IWICBitmapDecoder> decoder;
    if (FAILED(wic->CreateDecoderFromFilename(
            cleanPath.c_str(), nullptr, GENERIC_READ,
            WICDecodeMetadataCacheOnLoad, decoder.put())) ||
        !decoder) {
        return out;
    }

    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    if (FAILED(decoder->GetFrame(0, frame.put())) || !frame) return out;

    winrt::com_ptr<IWICBitmapScaler> scaler;
    if (FAILED(wic->CreateBitmapScaler(scaler.put())) || !scaler) return out;
    if (FAILED(scaler->Initialize(
            frame.get(), static_cast<UINT>(targetPx),
            static_cast<UINT>(targetPx),
            WICBitmapInterpolationModeFant))) {
        return out;
    }

    winrt::com_ptr<IWICFormatConverter> conv;
    if (FAILED(wic->CreateFormatConverter(conv.put())) || !conv) return out;
    if (FAILED(conv->Initialize(scaler.get(), GUID_WICPixelFormat32bppPBGRA,
                                WICBitmapDitherTypeNone, nullptr, 0.0,
                                WICBitmapPaletteTypeCustom))) {
        return out;
    }

    out.w = targetPx;
    out.h = targetPx;
    out.pixels.resize(static_cast<size_t>(targetPx) * targetPx * 4);
    if (FAILED(conv->CopyPixels(nullptr, static_cast<UINT>(targetPx * 4),
                                static_cast<UINT>(out.pixels.size()),
                                out.pixels.data()))) {
        out.pixels.clear();
        out.w = 0;
        out.h = 0;
    }
    return out;
}

CachedIcon HBitmapToCachedIcon(HBITMAP hbmp) {
    CachedIcon out;
    if (!hbmp) return out;

    BITMAP bm{};
    GetObjectW(hbmp, sizeof(bm), &bm);
    if (bm.bmWidth <= 0 || bm.bmHeight <= 0) {
        return out;
    }

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = bm.bmWidth;
    bi.bmiHeader.biHeight = -bm.bmHeight;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    out.pixels.resize(static_cast<size_t>(bm.bmWidth) * bm.bmHeight * 4);
    HDC hdc = GetDC(nullptr);
    int got = GetDIBits(hdc, hbmp, 0, bm.bmHeight, out.pixels.data(), &bi,
                        DIB_RGB_COLORS);
    ReleaseDC(nullptr, hdc);
    if (!got) {
        out.pixels.clear();
        return out;
    }

    bool anyAlpha = false;
    for (size_t i = 3; i < out.pixels.size(); i += 4) {
        if (out.pixels[i] != 0) {
            anyAlpha = true;
            break;
        }
    }
    if (!anyAlpha) {
        // Legacy 24-bit / non-alpha icon bitmap: mark non-black pixels opaque.
        for (size_t i = 0; i + 3 < out.pixels.size(); i += 4) {
            if (out.pixels[i] || out.pixels[i + 1] || out.pixels[i + 2]) {
                out.pixels[i + 3] = 255;
            }
        }
    } else {
        for (size_t i = 0; i + 3 < out.pixels.size(); i += 4) {
            uint8_t a = out.pixels[i + 3];
            out.pixels[i + 0] =
                static_cast<uint8_t>((out.pixels[i + 0] * a) / 255);
            out.pixels[i + 1] =
                static_cast<uint8_t>((out.pixels[i + 1] * a) / 255);
            out.pixels[i + 2] =
                static_cast<uint8_t>((out.pixels[i + 2] * a) / 255);
        }
    }
    out.w = bm.bmWidth;
    out.h = bm.bmHeight;
    return out;
}

CachedIcon HIconToCachedIcon(HICON hicon, int pxSize) {
    CachedIcon out;
    if (!hicon || pxSize <= 0) return out;

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = pxSize;
    bi.bmiHeader.biHeight = -pxSize;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);
    HBITMAP dib =
        CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screenDC);
    if (!memDC || !dib || !bits) {
        if (dib) DeleteObject(dib);
        if (memDC) DeleteDC(memDC);
        return out;
    }

    HGDIOBJ oldBmp = SelectObject(memDC, dib);
    memset(bits, 0, static_cast<size_t>(pxSize) * pxSize * 4);
    DrawIconEx(memDC, 0, 0, hicon, pxSize, pxSize, 0, nullptr, DI_NORMAL);
    GdiFlush();

    out.pixels.resize(static_cast<size_t>(pxSize) * pxSize * 4);
    memcpy(out.pixels.data(), bits, out.pixels.size());
    SelectObject(memDC, oldBmp);
    DeleteObject(dib);
    DeleteDC(memDC);

    bool anyAlpha = false;
    bool anyColor = false;
    for (size_t i = 0; i + 3 < out.pixels.size(); i += 4) {
        if (out.pixels[i + 3] != 0) anyAlpha = true;
        if (out.pixels[i] || out.pixels[i + 1] || out.pixels[i + 2])
            anyColor = true;
    }
    if (!anyAlpha && !anyColor) {
        out.pixels.clear();
        return out;
    }
    if (!anyAlpha) {
        for (size_t i = 0; i + 3 < out.pixels.size(); i += 4) {
            if (out.pixels[i] || out.pixels[i + 1] || out.pixels[i + 2]) {
                out.pixels[i + 3] = 255;
            }
        }
    } else {
        for (size_t i = 0; i + 3 < out.pixels.size(); i += 4) {
            uint8_t a = out.pixels[i + 3];
            out.pixels[i + 0] =
                static_cast<uint8_t>((out.pixels[i + 0] * a) / 255);
            out.pixels[i + 1] =
                static_cast<uint8_t>((out.pixels[i + 1] * a) / 255);
            out.pixels[i + 2] =
                static_cast<uint8_t>((out.pixels[i + 2] * a) / 255);
        }
    }
    out.w = pxSize;
    out.h = pxSize;
    return out;
}

std::wstring ExpandKnownFolderAndEnvPath(const std::wstring& raw) {
    std::wstring s = TrimOuterQuotesAndSpace(raw);
    if (s.empty()) return s;

    // Strip file:// URL prefix if present
    if (_wcsnicmp(s.c_str(), L"file://", 7) == 0) {
        WCHAR buf[MAX_PATH]{};
        DWORD len = ARRAYSIZE(buf);
        if (SUCCEEDED(PathCreateFromUrlW(s.c_str(), buf, &len, 0))) {
            s = buf;
        }
    }

    // Expand leading KnownFolder GUID prefix used by Windows wpndatabase.db
    // e.g. {6D809377-6AF0-444B-8957-A3773F02200E}\App\App.exe
    if (s.size() >= 38 && s[0] == L'{' && s[37] == L'}') {
        std::wstring guidStr = s.substr(0, 38);
        GUID kfId{};
        if (SUCCEEDED(CLSIDFromString(guidStr.c_str(), &kfId))) {
            PWSTR kfPath = nullptr;
            if (SUCCEEDED(SHGetKnownFolderPath(kfId, 0, nullptr, &kfPath)) &&
                kfPath) {
                std::wstring rest = s.substr(38);
                s = std::wstring(kfPath) + rest;
                CoTaskMemFree(kfPath);
            }
        }
    }

    // Expand %ENVVAR% if present
    if (s.find(L'%') != std::wstring::npos) {
        WCHAR expBuf[MAX_PATH * 2]{};
        DWORD n = ExpandEnvironmentStringsW(s.c_str(), expBuf,
                                            ARRAYSIZE(expBuf));
        if (n > 0 && n < ARRAYSIZE(expBuf)) {
            s = expBuf;
        }
    }
    return s;
}

CachedIcon LoadIconFromFileOrExecutable(const std::wstring& rawPath,
                                        int pxSize) {
    CachedIcon out;
    if (rawPath.empty()) return out;

    std::wstring expanded = ExpandKnownFolderAndEnvPath(rawPath);
    if (expanded.empty()) return out;

    // Optional ",index" icon resource suffix (e.g. "C:\...\app.exe,-101")
    int iconIndex = 0;
    bool hasExplicitIndex = false;
    if (size_t comma = expanded.rfind(L','); comma != std::wstring::npos) {
        std::wstring tail = expanded.substr(comma + 1);
        bool allNum = !tail.empty();
        for (size_t k = 0; k < tail.size(); ++k) {
            if (k == 0 && (tail[k] == L'-' || tail[k] == L'+')) continue;
            if (!iswdigit(tail[k])) {
                allNum = false;
                break;
            }
        }
        if (allNum) {
            iconIndex = _wtoi(tail.c_str());
            hasExplicitIndex = true;
            expanded = TrimOuterQuotesAndSpace(expanded.substr(0, comma));
        }
    }

    if (expanded.empty() || expanded.rfind(L"\\\\", 0) == 0 ||
        PathIsUNCW(expanded.c_str()) || PathIsNetworkPathW(expanded.c_str())) {
        return out;
    }

    DWORD attrs = GetFileAttributesW(expanded.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES ||
        (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        return out;
    }

    // 1. Direct image files (.png, .jpg, .webp, .ico, .bmp, .gif)
    if (!hasExplicitIndex) {
        out = LoadIconFromImageFile(expanded, pxSize);
        if (!out.pixels.empty()) return out;
    }

    // 2. Shell high-res icon extraction for .exe / .lnk / .ico / .dll
    if (!hasExplicitIndex) {
        winrt::com_ptr<IShellItem> item;
        if (SUCCEEDED(SHCreateItemFromParsingName(expanded.c_str(), nullptr,
                                                  IID_PPV_ARGS(item.put()))) &&
            item) {
            winrt::com_ptr<IShellItemImageFactory> imgFactory;
            if (SUCCEEDED(item->QueryInterface(
                    IID_PPV_ARGS(imgFactory.put()))) &&
                imgFactory) {
                HBITMAP hbmp = nullptr;
                SIZE sz{pxSize, pxSize};
                if (SUCCEEDED(imgFactory->GetImage(
                        sz, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hbmp)) &&
                    hbmp) {
                    out = HBitmapToCachedIcon(hbmp);
                    DeleteObject(hbmp);
                    if (!out.pixels.empty()) return out;
                }
            }
        }
    }

    // 3. Direct Win32 ExtractIconExW fallback (handles portable EXEs & indexed resources)
    HICON hLarge = nullptr;
    if (ExtractIconExW(expanded.c_str(), iconIndex, &hLarge, nullptr, 1) > 0 &&
        hLarge) {
        out = HIconToCachedIcon(hLarge, pxSize);
        DestroyIcon(hLarge);
    }
    return out;
}

CachedIcon LoadIconFromRegistryAumid(const std::wstring& aumid, int pxSize) {
    CachedIcon out;
    if (aumid.empty()) return out;

    const HKEY roots[2] = {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE};
    std::wstring subKey = L"Software\\Classes\\AppUserModelId\\" + aumid;
    for (HKEY root : roots) {
        WCHAR uriBuf[MAX_PATH * 2]{};
        DWORD cb = sizeof(uriBuf);
        if (RegGetValueW(root, subKey.c_str(), L"IconUri",
                         RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND,
                         nullptr, uriBuf, &cb) == ERROR_SUCCESS &&
            uriBuf[0]) {
            out = LoadIconFromFileOrExecutable(uriBuf, pxSize);
            if (!out.pixels.empty()) return out;
        }
    }
    return out;
}

std::wstring NormalizeAlphaNumLower(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (WCHAR c : s) {
        if (iswalnum(c)) out.push_back(static_cast<WCHAR>(towlower(c)));
    }
    return out;
}

CachedIcon LoadIconFromNotifyIconSettings(const std::wstring& aumid,
                                          int pxSize) {
    CachedIcon out;
    if (aumid.empty()) return out;

    HKEY hRoot = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Control Panel\\NotifyIconSettings", 0,
                      KEY_READ, &hRoot) != ERROR_SUCCESS) {
        return out;
    }

    WCHAR subName[128]{};
    DWORD idx = 0;
    for (;;) {
        DWORD subLen = ARRAYSIZE(subName);
        if (RegEnumKeyExW(hRoot, idx++, subName, &subLen, nullptr, nullptr,
                          nullptr, nullptr) != ERROR_SUCCESS) {
            break;
        }
        HKEY hSub = nullptr;
        if (RegOpenKeyExW(hRoot, subName, 0, KEY_READ, &hSub) !=
            ERROR_SUCCESS) {
            continue;
        }
        WCHAR storedAumid[512]{};
        DWORD cbA = sizeof(storedAumid);
        bool match = false;
        if (RegGetValueW(hSub, nullptr, L"AppUserModelId",
                         RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND,
                         nullptr, storedAumid, &cbA) == ERROR_SUCCESS &&
            _wcsicmp(storedAumid, aumid.c_str()) == 0) {
            match = true;
        }
        // Fallback: match numeric suffix of NotifyIconGeneratedAumid_<id>
        if (!match) {
            if (size_t us = aumid.rfind(L'_'); us != std::wstring::npos) {
                std::wstring suffix = aumid.substr(us + 1);
                if (!suffix.empty() &&
                    _wcsicmp(subName, suffix.c_str()) == 0) {
                    match = true;
                }
            }
        }
        if (match) {
            WCHAR exePath[MAX_PATH * 2]{};
            DWORD cbE = sizeof(exePath);
            if (RegGetValueW(hSub, nullptr, L"ExecutablePath",
                             RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND,
                             nullptr, exePath, &cbE) == ERROR_SUCCESS &&
                exePath[0]) {
                out = LoadIconFromFileOrExecutable(exePath, pxSize);
            }
            RegCloseKey(hSub);
            if (!out.pixels.empty()) break;
        } else {
            RegCloseKey(hSub);
        }
    }
    RegCloseKey(hRoot);
    return out;
}

CachedIcon LoadIconFromRunningProcess(const std::wstring& aumid,
                                      const std::wstring& appName,
                                      const std::wstring& titleHint,
                                      int pxSize) {
    CachedIcon out;
    std::vector<std::wstring> needles;
    auto isStopWord = [](const std::wstring& w) -> bool {
        return w.size() < 4 || w == L"system" || w == L"tray" ||
               w == L"systemtray" || w == L"notification" ||
               w == L"notifications" || w == L"new" || w == L"from" ||
               w == L"with" || w == L"your" || w == L"this" || w == L"that" ||
               w == L"have" || w == L"done" || w == L"complete" ||
               w == L"completed" || w == L"info" || w == L"alert" ||
               w == L"warning" || w == L"error" || w == L"message" ||
               w == L"windows" || w == L"optimized" || w == L"cleaned" ||
               w.rfind(L"notifyicongeneratedaumid", 0) == 0;
    };
    auto addTokens = [&](const std::wstring& raw) {
        std::wstring whole = NormalizeAlphaNumLower(raw);
        if (whole.size() >= 4 && !isStopWord(whole)) {
            needles.push_back(std::move(whole));
        }
        std::wstring cur;
        for (WCHAR c : raw) {
            if (iswalnum(c)) {
                cur.push_back(static_cast<WCHAR>(towlower(c)));
            } else if (!cur.empty()) {
                if (cur.size() >= 5 && !isStopWord(cur)) {
                    needles.push_back(cur);
                }
                cur.clear();
            }
        }
        if (cur.size() >= 5 && !isStopWord(cur)) {
            needles.push_back(cur);
        }
    };
    addTokens(appName);
    addTokens(titleHint);
    if (!aumid.empty()) {
        std::wstring tail = aumid;
        if (size_t p = tail.find_last_of(L"\\/.!"); p != std::wstring::npos) {
            tail = tail.substr(p + 1);
        }
        addTokens(tail);
    }
    if (needles.empty()) return out;

    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return out;

    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe)) {
        do {
            std::wstring exeName = pe.szExeFile;
            if (size_t dot = exeName.rfind(L'.'); dot != std::wstring::npos) {
                exeName = exeName.substr(0, dot);
            }
            std::wstring normExe = NormalizeAlphaNumLower(exeName);
            if (normExe.size() < 4) continue;

            bool matched = false;
            for (const auto& needle : needles) {
                if (normExe == needle ||
                    (normExe.size() >= 5 &&
                     needle.find(normExe) != std::wstring::npos) ||
                    (needle.size() >= 5 &&
                     normExe.find(needle) != std::wstring::npos)) {
                    matched = true;
                    break;
                }
            }
            if (!matched) continue;

            HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                       pe.th32ProcessID);
            if (hProc) {
                WCHAR fullPath[MAX_PATH * 2]{};
                DWORD len = ARRAYSIZE(fullPath);
                if (QueryFullProcessImageNameW(hProc, 0, fullPath, &len) &&
                    len > 0) {
                    out = LoadIconFromFileOrExecutable(fullPath, pxSize);
                }
                CloseHandle(hProc);
                if (!out.pixels.empty()) break;
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return out;
}

bool IsTrayGeneratedAumid(const std::wstring& aumid) {
    if (aumid.empty()) return false;
    std::wstring s = aumid;
    if (auto slash = s.find_last_of(L"\\/"); slash != std::wstring::npos) {
        s = s.substr(slash + 1);
    }
    return _wcsnicmp(s.c_str(), L"NotifyIconGeneratedAumid", 24) == 0;
}

CachedIcon LoadAppIconPixels(const std::wstring& aumid,
                             const std::wstring& assetIconUri,
                             const std::wstring& appName,
                             const std::wstring& titleHint,
                             int pxSize) {
    CachedIcon out;
    bool isTray = IsTrayGeneratedAumid(aumid);

    // For system-tray generated notifications (e.g. Windows Memory Cleaner
    // whose tray icon is a single changing RAM % number), grab the real
    // high-resolution app executable icon FIRST so we show the crisp app logo
    // instead of a dynamic tray number badge.
    if (isTray) {
        // Exact Windows 11 Registry mapping: NotifyIconSettings -> ExecutablePath
        out = LoadIconFromNotifyIconSettings(aumid, pxSize);
        if (!out.pixels.empty()) return out;
        // Fallback: smart word-token match against running process EXEs
        // (e.g. "MEMORY OPTIMIZED" -> "WinMemoryCleaner.exe")
        out = LoadIconFromRunningProcess(aumid, appName, titleHint, pxSize);
        if (!out.pixels.empty()) return out;
    }

    // 1. HandlerAssets IconUri directly from Windows wpndatabase.db (non-tray first)
    if (!isTray && !assetIconUri.empty()) {
        out = LoadIconFromFileOrExecutable(assetIconUri, pxSize);
        if (!out.pixels.empty()) return out;
    }

    // 2. Shell AppsFolder lookup (UWP / MSIX / registered Start Menu apps)
    if (!aumid.empty()) {
        winrt::com_ptr<IShellItem> item;
        if (SUCCEEDED(SHCreateItemInKnownFolder(FOLDERID_AppsFolder, 0,
                                                aumid.c_str(),
                                                IID_PPV_ARGS(item.put()))) &&
            item) {
            winrt::com_ptr<IShellItemImageFactory> imgFactory;
            if (SUCCEEDED(item->QueryInterface(
                    IID_PPV_ARGS(imgFactory.put()))) &&
                imgFactory) {
                HBITMAP hbmp = nullptr;
                SIZE sz{pxSize, pxSize};
                if (SUCCEEDED(imgFactory->GetImage(
                        sz, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hbmp)) &&
                    hbmp) {
                    out = HBitmapToCachedIcon(hbmp);
                    DeleteObject(hbmp);
                    if (!out.pixels.empty()) return out;
                }
            }
        }

        // 3. Registry AppUserModelId IconUri
        out = LoadIconFromRegistryAumid(aumid, pxSize);
        if (!out.pixels.empty()) return out;

        // 4. Direct Win32 .exe / KnownFolder-GUID path in PrimaryId
        out = LoadIconFromFileOrExecutable(aumid, pxSize);
        if (!out.pixels.empty()) return out;
    }

    // 5. Running process executable fallback (portable & Win32 apps)
    if (!isTray) {
        out = LoadIconFromRunningProcess(aumid, appName, titleHint, pxSize);
        if (!out.pixels.empty()) return out;
    }

    // 6. Last-resort tray asset fallback if no app executable icon was found
    if (isTray && !assetIconUri.empty()) {
        out = LoadIconFromFileOrExecutable(assetIconUri, pxSize);
    }
    return out;
}

// ---------------------------------------------------------------------------
// winsqlite3.dll Watcher for wpndatabase.db
// ---------------------------------------------------------------------------

struct SqliteApi {
    HMODULE dll = nullptr;
    int (*open_v2)(const char*, void**, int, const char*) = nullptr;
    int (*close)(void*) = nullptr;
    int (*busy_timeout)(void*, int) = nullptr;
    int (*prepare_v2)(void*, const char*, int, void**, const char**) = nullptr;
    int (*bind_int64)(void*, int, int64_t) = nullptr;
    int (*step)(void*) = nullptr;
    int64_t (*column_int64)(void*, int) = nullptr;
    const unsigned char* (*column_text)(void*, int) = nullptr;
    int (*finalize)(void*) = nullptr;

    bool Load() {
        dll = LoadLibraryExW(L"winsqlite3.dll", nullptr,
                             LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!dll) return false;
        open_v2 = reinterpret_cast<decltype(open_v2)>(
            GetProcAddress(dll, "sqlite3_open_v2"));
        close = reinterpret_cast<decltype(close)>(
            GetProcAddress(dll, "sqlite3_close"));
        busy_timeout = reinterpret_cast<decltype(busy_timeout)>(
            GetProcAddress(dll, "sqlite3_busy_timeout"));
        prepare_v2 = reinterpret_cast<decltype(prepare_v2)>(
            GetProcAddress(dll, "sqlite3_prepare_v2"));
        bind_int64 = reinterpret_cast<decltype(bind_int64)>(
            GetProcAddress(dll, "sqlite3_bind_int64"));
        step = reinterpret_cast<decltype(step)>(
            GetProcAddress(dll, "sqlite3_step"));
        column_int64 = reinterpret_cast<decltype(column_int64)>(
            GetProcAddress(dll, "sqlite3_column_int64"));
        column_text = reinterpret_cast<decltype(column_text)>(
            GetProcAddress(dll, "sqlite3_column_text"));
        finalize = reinterpret_cast<decltype(finalize)>(
            GetProcAddress(dll, "sqlite3_finalize"));
        return open_v2 && close && busy_timeout && prepare_v2 && bind_int64 &&
               step && column_int64 && column_text && finalize;
    }
};

constexpr int SQLITE_OK_VAL = 0;
constexpr int SQLITE_ROW_VAL = 100;
constexpr int SQLITE_OPEN_READONLY_VAL = 0x00000001;

void QueryInitialWatermarks(const SqliteApi& sql,
                            const std::string& dbPathUtf8,
                            int64_t& outOrder,
                            int64_t& outId) {
    outOrder = 0;
    outId = 0;
    for (int attempt = 0; attempt < 4; attempt++) {
        void* db = nullptr;
        if (sql.open_v2(dbPathUtf8.c_str(), &db, SQLITE_OPEN_READONLY_VAL,
                        nullptr) == SQLITE_OK_VAL &&
            db) {
            sql.busy_timeout(db, 200);
            void* stmt = nullptr;
            if (sql.prepare_v2(
                    db,
                    "SELECT COALESCE(MAX([Order]), 0), COALESCE(MAX(Id), 0) "
                    "FROM Notification;",
                    -1, &stmt, nullptr) == SQLITE_OK_VAL &&
                stmt) {
                if (sql.step(stmt) == SQLITE_ROW_VAL) {
                    outOrder = sql.column_int64(stmt, 0);
                    outId = sql.column_int64(stmt, 1);
                }
                sql.finalize(stmt);
                sql.close(db);
                return;
            }
            sql.close(db);
        }
        Sleep(25);
    }
}

std::vector<NotificationItem> QueryNewToasts(
    const SqliteApi& sql,
    const std::string& dbPathUtf8,
    int64_t& lastOrder,
    int64_t& lastId,
    std::unordered_map<std::wstring, std::wstring>& appNameCache,
    std::unordered_map<std::wstring, CachedIcon>& iconCache) {
    std::vector<NotificationItem> results;
    void* db = nullptr;
    for (int attempt = 0; attempt < 3; attempt++) {
        if (g_unloading.load()) return results;
        if (sql.open_v2(dbPathUtf8.c_str(), &db, SQLITE_OPEN_READONLY_VAL,
                        nullptr) == SQLITE_OK_VAL &&
            db) {
            break;
        }
        if (db) {
            sql.close(db);
            db = nullptr;
        }
        if (WaitForSingleObject(g_stopEvent, 20) == WAIT_OBJECT_0) {
            return results;
        }
    }
    if (!db) return results;

    sql.busy_timeout(db, 100);

    const char* query =
        "SELECT n.[Order], n.Id, COALESCE(h.PrimaryId, ''), "
        "COALESCE(CAST(n.Payload AS TEXT), ''), COALESCE(n.HandlerId, 0) "
        "FROM Notification n "
        "LEFT JOIN NotificationHandler h ON n.HandlerId = h.RecordId "
        "WHERE (n.[Order] > ?1 OR n.Id > ?2) "
        "AND n.Type IN ('toast', 'toastCondensed') "
        "ORDER BY n.[Order] ASC;";

    auto queryHandlerAsset = [&](int64_t handlerId,
                                 std::wstring& outIconUri,
                                 std::wstring& outDisplayName) {
        if (handlerId <= 0) return;
        void* aStmt = nullptr;
        const char* aSql =
            "SELECT COALESCE(AssetKey, ''), COALESCE(AssetValue, '') "
            "FROM HandlerAssets WHERE HandlerId = ?1;";
        if (sql.prepare_v2(db, aSql, -1, &aStmt, nullptr) == SQLITE_OK_VAL &&
            aStmt) {
            sql.bind_int64(aStmt, 1, handlerId);
            while (sql.step(aStmt) == SQLITE_ROW_VAL) {
                const char* kRaw =
                    reinterpret_cast<const char*>(sql.column_text(aStmt, 0));
                const char* vRaw =
                    reinterpret_cast<const char*>(sql.column_text(aStmt, 1));
                std::wstring key = Utf8ToWide(kRaw);
                std::wstring val = Utf8ToWide(vRaw);
                if (val.empty()) continue;
                if (outIconUri.empty() &&
                    (_wcsicmp(key.c_str(), L"IconUri") == 0 ||
                     _wcsicmp(key.c_str(), L"Square44x44Logo") == 0 ||
                     _wcsicmp(key.c_str(), L"Icon") == 0)) {
                    outIconUri = std::move(val);
                } else if (outDisplayName.empty() &&
                           _wcsicmp(key.c_str(), L"DisplayName") == 0) {
                    outDisplayName = std::move(val);
                }
            }
            sql.finalize(aStmt);
        }
    };

    void* stmt = nullptr;
    if (sql.prepare_v2(db, query, -1, &stmt, nullptr) == SQLITE_OK_VAL &&
        stmt) {
        sql.bind_int64(stmt, 1, lastOrder);
        sql.bind_int64(stmt, 2, lastId);
        while (!g_unloading.load() && sql.step(stmt) == SQLITE_ROW_VAL) {
            int64_t order = sql.column_int64(stmt, 0);
            int64_t id = sql.column_int64(stmt, 1);
            if (order > lastOrder) lastOrder = order;
            if (id > lastId) lastId = id;

            const char* primaryIdRaw =
                reinterpret_cast<const char*>(sql.column_text(stmt, 2));
            const char* payloadRaw =
                reinterpret_cast<const char*>(sql.column_text(stmt, 3));
            int64_t handlerId = sql.column_int64(stmt, 4);

            std::wstring aumid = Utf8ToWide(primaryIdRaw);
            bool wasFullscreen = false;
            if (!BannerAllowed(aumid, &wasFullscreen)) {
                continue;
            }
            std::wstring xml = Utf8ToWide(payloadRaw);

            std::vector<std::wstring> lines;
            std::wstring launchArgs;
            std::wstring activationType;
            std::wstring imgSrc;
            bool silentAudio = false;
            bool loopingAudio = false;
            ParseToastXml(xml, lines, launchArgs, activationType, imgSrc,
                          silentAudio, loopingAudio);

            std::wstring assetIconUri;
            std::wstring assetDisplayName;
            queryHandlerAsset(handlerId, assetIconUri, assetDisplayName);

            std::wstring titleHint = !lines.empty() ? lines[0] : L"";
            std::wstring appName;
            CachedIcon icon;
            if (!aumid.empty()) {
                auto it = appNameCache.find(aumid);
                if (it != appNameCache.end()) {
                    appName = it->second;
                } else {
                    if (!assetDisplayName.empty()) {
                        appName = assetDisplayName;
                    } else {
                        appName = FriendlyNameFromAumid(aumid);
                    }
                    appNameCache.emplace(aumid, appName);
                }

                bool isTray = IsTrayGeneratedAumid(aumid);
                if (!isTray && !imgSrc.empty()) {
                    icon = LoadIconFromFileOrExecutable(imgSrc, 96);
                }
                if (icon.pixels.empty()) {
                    auto iconIt = iconCache.find(aumid);
                    if (iconIt != iconCache.end() &&
                        !iconIt->second.pixels.empty()) {
                        icon = iconIt->second;
                    } else {
                        icon = LoadAppIconPixels(aumid, assetIconUri, appName,
                                                 titleHint, 96);
                        if (!icon.pixels.empty()) {
                            iconCache[aumid] = icon;
                        }
                    }
                }
                if (isTray && icon.pixels.empty() && !imgSrc.empty()) {
                    icon = LoadIconFromFileOrExecutable(imgSrc, 96);
                }
            } else {
                appName = !assetDisplayName.empty() ? assetDisplayName
                                                    : L"Notification";
                if (!imgSrc.empty()) {
                    icon = LoadIconFromFileOrExecutable(imgSrc, 96);
                }
                if (icon.pixels.empty()) {
                    icon = LoadAppIconPixels(L"", assetIconUri, appName,
                                             titleHint, 96);
                }
            }

            NotificationItem item;
            item.aumid = std::move(aumid);
            item.appName = std::move(appName);
            item.launchArgs = std::move(launchArgs);
            item.activationType = std::move(activationType);
            item.silentAudio = silentAudio;
            item.loopingAudio = loopingAudio;
            item.minimalFullscreen = wasFullscreen;
            if (!lines.empty()) {
                item.title = std::move(lines[0]);
                for (size_t i = 1; i < lines.size(); i++) {
                    if (!item.body.empty()) item.body += L"\n";
                    item.body += lines[i];
                }
            } else {
                item.title = item.appName;
                item.body = L"New notification";
            }
            item.iconPixels = std::move(icon.pixels);
            item.iconW = icon.w;
            item.iconH = icon.h;
            results.push_back(std::move(item));
        }
        sql.finalize(stmt);
    }
    sql.close(db);
    return results;
}

DWORD WINAPI WatcherThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (!IsShellProcessWait()) return 0;

    CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    SqliteApi sql;
    if (!sql.Load()) {
        Wh_Log(L"Failed to load winsqlite3.dll");
        CoUninitialize();
        return 0;
    }

    WCHAR localAppData[MAX_PATH]{};
    if (!ExpandEnvironmentStringsW(
            L"%LOCALAPPDATA%\\Microsoft\\Windows\\Notifications",
            localAppData, ARRAYSIZE(localAppData))) {
        FreeLibrary(sql.dll);
        CoUninitialize();
        return 0;
    }

    std::wstring dbPathW = std::wstring(localAppData) + L"\\wpndatabase.db";
    std::wstring walPathW = dbPathW + L"-wal";
    std::string dbPathUtf8 = WideToUtf8(dbPathW);

    int64_t lastOrder = 0;
    int64_t lastId = 0;
    QueryInitialWatermarks(sql, dbPathUtf8, lastOrder, lastId);

    std::unordered_map<std::wstring, std::wstring> appNameCache;
    std::unordered_map<std::wstring, CachedIcon> iconCache;
    Wh_Log(L"Notify Enhanced watcher started (order=%lld, id=%lld)",
           static_cast<long long>(lastOrder), static_cast<long long>(lastId));

    struct FileMeta {
        ULONGLONG writeTime = 0;
        ULONGLONG fileSize = 0;
    };
    auto readMeta = [](const std::wstring& path) -> FileMeta {
        WIN32_FILE_ATTRIBUTE_DATA fad{};
        if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad)) {
            return {};
        }
        FileMeta m;
        m.writeTime =
            (static_cast<ULONGLONG>(fad.ftLastWriteTime.dwHighDateTime) << 32) |
            fad.ftLastWriteTime.dwLowDateTime;
        m.fileSize = (static_cast<ULONGLONG>(fad.nFileSizeHigh) << 32) |
                     fad.nFileSizeLow;
        return m;
    };
    FileMeta lastDbMeta = readMeta(dbPathW);
    FileMeta lastWalMeta = readMeta(walPathW);
    ULONGLONG lastQueryTick = GetTickCount64();

    HANDLE dirChange = FindFirstChangeNotificationW(
        localAppData, FALSE,
        FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_SIZE);
    if (dirChange == INVALID_HANDLE_VALUE) dirChange = nullptr;

    HANDLE handles[3] = {g_stopEvent, g_wakeEvent, dirChange};
    DWORD handleCount = dirChange ? 3 : 2;
    while (!g_unloading.load()) {
        DWORD timeout =
            (g_showInFullscreen.load() && IsFullscreenActive()) ? 300 : 3000;
        DWORD wait =
            WaitForMultipleObjects(handleCount, handles, FALSE, timeout);
        if (wait == WAIT_OBJECT_0 || g_unloading.load()) {
            break;
        }
        bool shouldQuery = false;
        if (dirChange && wait == WAIT_OBJECT_0 + 2) {
            while (FindNextChangeNotification(dirChange) &&
                   WaitForSingleObject(dirChange, 0) == WAIT_OBJECT_0) {
            }
            if (WaitForSingleObject(g_stopEvent, 5) == WAIT_OBJECT_0) break;
            shouldQuery = true;
        } else if (wait == WAIT_OBJECT_0 + 1) {
            if (WaitForSingleObject(g_stopEvent, 5) == WAIT_OBJECT_0) break;
            shouldQuery = true;
        } else {
            FileMeta curDb = readMeta(dbPathW);
            FileMeta curWal = readMeta(walPathW);
            if (curDb.writeTime != lastDbMeta.writeTime ||
                curDb.fileSize != lastDbMeta.fileSize ||
                curWal.writeTime != lastWalMeta.writeTime ||
                curWal.fileSize != lastWalMeta.fileSize) {
                lastDbMeta = curDb;
                lastWalMeta = curWal;
                shouldQuery = true;
            } else if (GetTickCount64() - lastQueryTick >= 3000) {
                shouldQuery = true;
            }
        }
        if (!shouldQuery) continue;

        lastQueryTick = GetTickCount64();
        lastDbMeta = readMeta(dbPathW);
        lastWalMeta = readMeta(walPathW);

        auto items = QueryNewToasts(sql, dbPathUtf8, lastOrder, lastId,
                                    appNameCache, iconCache);
        if (!items.empty()) {
            {
                std::lock_guard<std::mutex> lock(g_queueMutex);
                for (auto& it : items) {
                    g_pendingNotifications.push_back(std::move(it));
                }
            }
            if (HWND hwnd = g_notchHwnd.load()) {
                PostMessageW(hwnd, WM_APP_NOTIFY, 0, 0);
            }
        }
    }

    if (dirChange) FindCloseChangeNotification(dirChange);
    FreeLibrary(sql.dll);
    CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Concave Shoulders Geometry
// ---------------------------------------------------------------------------

struct ShoulderGeometrySource
    : winrt::implements<ShoulderGeometrySource,
                        wg::IGeometrySource2D,
                        IGeometrySource2DInterop> {
    winrt::com_ptr<ID2D1Geometry> geo;
    std::vector<D2D1_POINT_2F> pts;

    ShoulderGeometrySource(winrt::com_ptr<ID2D1Geometry> g,
                           std::vector<D2D1_POINT_2F> p)
        : geo(std::move(g)), pts(std::move(p)) {}

    static HRESULT BuildPolygon(ID2D1Factory* factory,
                                const std::vector<D2D1_POINT_2F>& points,
                                ID2D1Geometry** out) {
        if (!factory || points.empty()) return E_INVALIDARG;
        winrt::com_ptr<ID2D1PathGeometry> path;
        HRESULT hr = factory->CreatePathGeometry(path.put());
        if (FAILED(hr)) return hr;
        winrt::com_ptr<ID2D1GeometrySink> sink;
        hr = path->Open(sink.put());
        if (FAILED(hr)) return hr;
        sink->BeginFigure(points[0], D2D1_FIGURE_BEGIN_FILLED);
        if (points.size() > 1) {
            sink->AddLines(points.data() + 1,
                           static_cast<UINT32>(points.size() - 1));
        }
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        hr = sink->Close();
        if (FAILED(hr)) return hr;
        *out = path.detach();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry** value) override {
        if (!value) return E_POINTER;
        *value = geo.get();
        if (*value) (*value)->AddRef();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE
    TryGetGeometryUsingFactory(ID2D1Factory* factory,
                               ID2D1Geometry** value) override {
        return BuildPolygon(factory, pts, value);
    }
};

std::vector<D2D1_POINT_2F> BuildShoulderPoints(float s, bool left) {
    constexpr int ARC_STEPS = 24;
    constexpr float PI_OVER_2 = 1.57079632679f;
    auto mirror = [s, left](float x) { return left ? x : (s - x); };

    std::vector<D2D1_POINT_2F> pts;
    pts.reserve(3 + ARC_STEPS);
    pts.push_back({mirror(0.0f), 0.0f});
    pts.push_back({mirror(s), 0.0f});
    pts.push_back({mirror(s), s});
    for (int i = 1; i < ARC_STEPS; i++) {
        float t = -PI_OVER_2 * static_cast<float>(i) /
                  static_cast<float>(ARC_STEPS);
        pts.push_back({mirror(s * std::cos(t)), s + s * std::sin(t)});
    }
    return pts;
}

// ---------------------------------------------------------------------------
// Notify Enhanced Composition Renderer
// ---------------------------------------------------------------------------

struct NotchRenderer {
    HWND hwnd = nullptr;
    winrt::com_ptr<ID3D11Device> d3d;
    winrt::com_ptr<ID2D1Factory1> d2dFactory;
    winrt::com_ptr<ID2D1Device> d2d;
    winrt::com_ptr<IDWriteFactory> dwrite;
    winrt::com_ptr<IDWriteTextFormat> titleFmt;
    winrt::com_ptr<IDWriteTextFormat> subFmt;
    winrt::com_ptr<IDWriteTextFormat> subWrapFmt;
    winrt::com_ptr<IDWriteTextFormat> iconFmt;
    winrt::com_ptr<IDWriteTextFormat> slimIconFmt;
    winrt::com_ptr<IDWriteTextFormat> closeFmt;
    winrt::com_ptr<IDWriteTextFormat> slimCloseFmt;

    wuc::Compositor compositor{nullptr};
    wuc::CompositionGraphicsDevice graphics{nullptr};
    wucd::DesktopWindowTarget target{nullptr};

    wuc::ContainerVisual root{nullptr};
    wuc::ContainerVisual island{nullptr};
    wuc::CompositionRoundedRectangleGeometry islandGeo{nullptr};
    wuc::SpriteVisual backdrop{nullptr};
    wuc::SpriteVisual tint{nullptr};
    wuc::SpriteVisual ambientVisual{nullptr};
    wuc::SpriteVisual shimmerVisual{nullptr};
    wuc::SpriteVisual glassRimVisual{nullptr};
    wuc::SpriteVisual iconVisual{nullptr};
    wuc::SpriteVisual textVisual{nullptr};
    wuc::SpriteVisual closeVisual{nullptr};

    wuc::CompositionDrawingSurface liquidGlassSurface{nullptr};
    wuc::CompositionSurfaceBrush liquidGlassBrush{nullptr};
    HDC bgCapDC = nullptr;
    bool bgCapFrozen = false;
    int bgCapFrozenW = 0;
    int bgCapFrozenH = 0;
    int bgCapFrozenX = 0;
    int bgCapFrozenY = 0;
    HBITMAP bgCapBmp = nullptr;
    HGDIOBJ bgCapOld = nullptr;
    uint8_t* bgCapBits = nullptr;
    int bgCapW = 0;
    int bgCapH = 0;
    int lastLiquidSurfW = 0;
    int lastLiquidSurfH = 0;
    UINT liquidTimerIntervalMs = 0;
    std::vector<uint8_t> glassOutBuf;

    // Live morph tracking so liquidGlassSurface matches exact pill dimensions
    // during expand & collapse (prevents oval stretching on retract).
    float morphFromW = 0.0f;
    float morphFromH = 0.0f;
    float morphFromR = 0.0f;
    float morphToW = 0.0f;
    float morphToH = 0.0f;
    float morphToR = 0.0f;
    uint64_t morphStartTick = 0;
    float morphDurationMs = 340.0f;

    // Tactile Liquid Glass click / press-down state
    bool pressed = false;
    float pressLocalX = 0.0f;
    float pressLocalY = 0.0f;
    float pressGlow = 0.0f;

    void BeginGlassMorph(float fromW, float fromH, float fromR,
                         float toW, float toH, float toR, float durMs) {
        morphFromW = fromW;
        morphFromH = fromH;
        morphFromR = fromR;
        morphToW = toW;
        morphToH = toH;
        morphToR = toR;
        morphDurationMs = (durMs > 1.0f) ? durMs : 1.0f;
        morphStartTick = GetTickCount64();
    }

    ~NotchRenderer() {
        CleanupLiquidCapture();
    }

    void CleanupLiquidCapture() {
        if (bgCapDC) {
            if (bgCapOld) {
                SelectObject(bgCapDC, bgCapOld);
                bgCapOld = nullptr;
            }
            if (bgCapBmp) {
                DeleteObject(bgCapBmp);
                bgCapBmp = nullptr;
            }
            DeleteDC(bgCapDC);
            bgCapDC = nullptr;
        }
        bgCapBits = nullptr;
        bgCapW = 0;
        bgCapH = 0;
    }

    bool EnsureBgCaptureBuffer(int w, int h) {
        if (w <= 0 || h <= 0) return false;
        if (bgCapDC && bgCapBmp && bgCapBits && bgCapW == w && bgCapH == h) {
            return true;
        }
        CleanupLiquidCapture();
        HDC screenDC = GetDC(nullptr);
        if (!screenDC) return false;
        bgCapDC = CreateCompatibleDC(screenDC);
        ReleaseDC(nullptr, screenDC);
        if (!bgCapDC) return false;

        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;  // top-down 32-bit BGRA
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        bgCapBmp = CreateDIBSection(bgCapDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bgCapBmp || !bits) {
            CleanupLiquidCapture();
            return false;
        }
        bgCapOld = SelectObject(bgCapDC, bgCapBmp);
        bgCapBits = static_cast<uint8_t*>(bits);
        bgCapW = w;
        bgCapH = h;
        return true;
    }

    wuc::CompositionDrawingSurface ambientSurface{nullptr};
    wuc::CompositionDrawingSurface shimmerSurface{nullptr};
    wuc::CompositionDrawingSurface glassRimSurface{nullptr};
    wuc::CompositionNineGridBrush glassRimNineGrid{nullptr};
    wuc::CompositionDrawingSurface iconSurface{nullptr};
    wuc::CompositionDrawingSurface textSurface{nullptr};
    wuc::CompositionDrawingSurface closeSurface{nullptr};

    wuc::ContainerVisual shoulderRoot[2]{nullptr, nullptr};
    wuc::SpriteVisual shoulderBackdrop[2]{nullptr, nullptr};
    wuc::SpriteVisual shoulderTint[2]{nullptr, nullptr};
    wuc::SpriteVisual shoulderRim[2]{nullptr, nullptr};
    wuc::CompositionDrawingSurface shoulderRimSurface[2]{nullptr, nullptr};
    float cachedShoulderPx = -1.0f;

    enum class Phase {
        Hidden,
        IosIconIn,
        Expanded,
        IosRetractToIcon,
        ClosingOut,
    };

    Phase phase = Phase::Hidden;
    bool hovered = false;
    bool closeBtnHovered = false;
    uint64_t expireAtTick = 0;
    uint64_t remainingMsOnPause = 0;
    float scale = 1.0f;
    RECT frameRect{};
    RECT closeBtnDipRect{};

    ResolvedTheme activeTheme;
    Rgba currentAmbientColor{0x2B, 0xE4, 0xEA, 0xFF};
    float curTotalW = 0.0f;
    float curTotalH = 0.0f;
    float curMarginX = 0.0f;
    float curTopY = 0.0f;
    float curShPx = 0.0f;
    float curRadiusPx = 0.0f;
    float curPillW = 0.0f;
    float curPillH = 0.0f;
    float curIconSizePx = 0.0f;
    float curIconDip = 40.0f;
    float curCloseDip = 22.0f;
    float curCardWDip = 380.0f;
    float curCardHDip = 60.0f;
    float curIconPadPx = 12.0f;
    float curTextLeftPx = 64.0f;
    float curCloseRightPx = 30.0f;
    bool curMinimal = false;
    bool curFloating = false;

    NotificationItem currentItem;
    std::deque<NotificationItem> queue;

    static constexpr float SPRING_DAMPING = 0.86f;
    static constexpr float SPRING_DAMPING_LIQUID_DROP = 0.62f;
    static constexpr float SPRING_DAMPING_LIQUID_EXPAND = 0.66f;
    static constexpr float SPRING_DAMPING_ICON_POP = 0.58f;
    static constexpr float SPRING_DAMPING_LIQUID_HOVER = 0.64f;
    static constexpr float SPRING_DAMPING_LIQUID_CLICK = 0.58f;
    static constexpr float SPRING_DAMPING_RETRACT = 0.86f;
    static constexpr int64_t SPRING_PERIOD_ICON_100NS = 1050000;     // 105 ms
    static constexpr int64_t SPRING_PERIOD_EXPAND_100NS = 980000;    // 98 ms
    static constexpr int64_t SPRING_PERIOD_RETRACT_100NS = 720000;   // 72 ms (snappy 1:1 circle settle)
    static constexpr int64_t SPRING_PERIOD_CLOSE_100NS = 1020000;    // 102 ms
    static constexpr int64_t SPRING_PERIOD_HOVER_100NS = 820000;     // 82 ms
    static constexpr int64_t SPRING_PERIOD_CLICK_100NS = 520000;     // 52 ms

    static wu::Color ToWinrtColor(Rgba c) {
        return wu::Color{c.a, c.r, c.g, c.b};
    }

    static D2D1_COLOR_F ToD2DColor(Rgba c) {
        return D2D1_COLOR_F{c.r / 255.0f, c.g / 255.0f, c.b / 255.0f,
                            c.a / 255.0f};
    }

    static bool IsTransparencyEnabled() {
        DWORD val = 1;
        DWORD size = sizeof(val);
        RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &val, &size);
        return val != 0;
    }

    static bool IsWindowsLightTheme() {
        DWORD val = 0;
        DWORD size = sizeof(val);
        if (RegGetValueW(
                HKEY_CURRENT_USER,
                L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
                &size) == ERROR_SUCCESS) {
            return val != 0;
        }
        return false;
    }

    ResolvedTheme ResolveTheme(const ModSettings& s) {
        ResolvedTheme t;
        t.useGlass = s.glassBackdrop && IsTransparencyEnabled();
        t.accent = s.accentColor;

        switch (s.themeMode) {
            case ThemeMode::Light:
                t.isLight = true;
                break;
            case ThemeMode::Dark:
                t.isLight = false;
                break;
            case ThemeMode::Auto:
            default:
                t.isLight = IsWindowsLightTheme();
                break;
        }

        if (t.isLight) {
            Rgba defaultLightTint = s.liquidGlass
                                        ? Rgba{0xFF, 0xFF, 0xFF, 0x1E}
                                        : Rgba{0xF2, 0xF2, 0xF7, 0xB8};
            t.tint = s.hasCustomTint ? s.customTintColor : defaultLightTint;
            t.text = Rgba{0x12, 0x13, 0x17, 0xFF};
            t.subtext = Rgba{0x12, 0x13, 0x17, 0xCC};
        } else {
            Rgba defaultDarkTint = s.liquidGlass
                                       ? Rgba{0x0A, 0x0E, 0x16, 0x22}
                                       : Rgba{0x1C, 0x1C, 0x1E, 0x86};
            t.tint = s.hasCustomTint ? s.customTintColor : defaultDarkTint;
            t.text = Rgba{0xFF, 0xFF, 0xFF, 0xFF};
            t.subtext = Rgba{0xFF, 0xFF, 0xFF, 0xD2};
        }
        return t;
    }

    bool InitDeviceAndVisuals(HWND hWnd) {
        hwnd = hWnd;

        winrt::com_ptr<IDXGIFactory6> dxgiFactory;
        if (FAILED(CreateDXGIFactory2(0, IID_PPV_ARGS(dxgiFactory.put())))) {
            return false;
        }
        winrt::com_ptr<IDXGIAdapter1> adapter;
        dxgiFactory->EnumAdapterByGpuPreference(
            0, DXGI_GPU_PREFERENCE_MINIMUM_POWER, IID_PPV_ARGS(adapter.put()));

        D3D_FEATURE_LEVEL levels[] = {
            D3D_FEATURE_LEVEL_11_1,
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_0,
        };
        if (FAILED(D3D11CreateDevice(
                adapter.get(),
                adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE,
                nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels,
                ARRAYSIZE(levels), D3D11_SDK_VERSION, d3d.put(), nullptr,
                nullptr))) {
            return false;
        }

        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                     IID_PPV_ARGS(d2dFactory.put())))) {
            return false;
        }
        winrt::com_ptr<IDXGIDevice> dxgiDevice = d3d.as<IDXGIDevice>();
        if (FAILED(d2dFactory->CreateDevice(dxgiDevice.get(), d2d.put()))) {
            return false;
        }
        if (FAILED(DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown**>(dwrite.put())))) {
            return false;
        }

        auto createTextFmt = [&](float size, DWRITE_FONT_WEIGHT weight) {
            winrt::com_ptr<IDWriteTextFormat> fmt;
            if (FAILED(dwrite->CreateTextFormat(
                    L"Segoe UI Variable Text", nullptr, weight,
                    DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size,
                    L"", fmt.put())) ||
                !fmt) {
                dwrite->CreateTextFormat(
                    L"Segoe UI", nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                    DWRITE_FONT_STRETCH_NORMAL, size, L"", fmt.put());
            }
            if (fmt) {
                fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                winrt::com_ptr<IDWriteInlineObject> trimSign;
                if (SUCCEEDED(dwrite->CreateEllipsisTrimmingSign(
                        fmt.get(), trimSign.put()))) {
                    DWRITE_TRIMMING trim{
                        DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                    fmt->SetTrimming(&trim, trimSign.get());
                }
            }
            return fmt;
        };
        titleFmt = createTextFmt(13.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD);
        subFmt = createTextFmt(12.0f, DWRITE_FONT_WEIGHT_NORMAL);
        subWrapFmt = createTextFmt(12.0f, DWRITE_FONT_WEIGHT_NORMAL);
        if (subWrapFmt) {
            subWrapFmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            subWrapFmt->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        }

        dwrite->CreateTextFormat(
            L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 18.0f,
            L"en-US", iconFmt.put());
        if (iconFmt) {
            iconFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }

        dwrite->CreateTextFormat(
            L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f,
            L"en-US", slimIconFmt.put());
        if (slimIconFmt) {
            slimIconFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            slimIconFmt->SetParagraphAlignment(
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }

        dwrite->CreateTextFormat(
            L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 10.0f,
            L"en-US", closeFmt.put());
        if (closeFmt) {
            closeFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            closeFmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }

        dwrite->CreateTextFormat(
            L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 8.5f,
            L"en-US", slimCloseFmt.put());
        if (slimCloseFmt) {
            slimCloseFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            slimCloseFmt->SetParagraphAlignment(
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }

        compositor = wuc::Compositor();
        auto interop =
            compositor.as<ABI::Windows::UI::Composition::ICompositorInterop>();
        winrt::com_ptr<ABI::Windows::UI::Composition::ICompositionGraphicsDevice>
            rawGraphics;
        if (FAILED(interop->CreateGraphicsDevice(d2d.get(),
                                                 rawGraphics.put()))) {
            return false;
        }
        winrt::attach_abi(graphics, rawGraphics.detach());

        auto desktopInterop = compositor.as<ICompositorDesktopInterop>();
        if (FAILED(desktopInterop->CreateDesktopWindowTarget(
                hwnd, TRUE, winrt::put_abi(target)))) {
            return false;
        }

        root = compositor.CreateContainerVisual();
        root.RelativeSizeAdjustment({1.0f, 1.0f});
        root.Opacity(0.0f);
        target.Root(root);

        island = compositor.CreateContainerVisual();
        islandGeo = compositor.CreateRoundedRectangleGeometry();
        island.Clip(compositor.CreateGeometricClip(islandGeo));
        root.Children().InsertAtTop(island);

        backdrop = compositor.CreateSpriteVisual();
        backdrop.RelativeSizeAdjustment({1.0f, 1.0f});
        tint = compositor.CreateSpriteVisual();
        tint.RelativeSizeAdjustment({1.0f, 1.0f});

        ambientVisual = compositor.CreateSpriteVisual();
        shimmerVisual = compositor.CreateSpriteVisual();
        shimmerVisual.Opacity(0.0f);
        glassRimVisual = compositor.CreateSpriteVisual();
        glassRimVisual.IsVisible(false);
        iconVisual = compositor.CreateSpriteVisual();
        textVisual = compositor.CreateSpriteVisual();
        closeVisual = compositor.CreateSpriteVisual();
        closeVisual.Opacity(0.0f);
        closeVisual.IsVisible(false);

        island.Children().InsertAtTop(backdrop);
        island.Children().InsertAtTop(tint);
        island.Children().InsertAtTop(ambientVisual);
        island.Children().InsertAtTop(shimmerVisual);
        island.Children().InsertAtTop(textVisual);
        island.Children().InsertAtTop(iconVisual);
        island.Children().InsertAtTop(closeVisual);
        island.Children().InsertAtTop(glassRimVisual);

        auto bindSurface = [&](wuc::SpriteVisual& v,
                               wuc::CompositionDrawingSurface& s) {
            s = graphics.CreateDrawingSurface(
                {1.0f, 1.0f}, wgd::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                wgd::DirectXAlphaMode::Premultiplied);
            auto b = compositor.CreateSurfaceBrush(s);
            b.Stretch(wuc::CompositionStretch::None);
            b.HorizontalAlignmentRatio(0.0f);
            b.VerticalAlignmentRatio(0.0f);
            v.Brush(b);
        };
        bindSurface(ambientVisual, ambientSurface);
        bindSurface(shimmerVisual, shimmerSurface);
        bindSurface(iconVisual, iconSurface);
        bindSurface(textVisual, textSurface);
        bindSurface(closeVisual, closeSurface);

        liquidGlassSurface = graphics.CreateDrawingSurface(
            {1.0f, 1.0f}, wgd::DirectXPixelFormat::B8G8R8A8UIntNormalized,
            wgd::DirectXAlphaMode::Premultiplied);
        liquidGlassBrush = compositor.CreateSurfaceBrush(liquidGlassSurface);
        liquidGlassBrush.Stretch(wuc::CompositionStretch::Fill);

        glassRimSurface = graphics.CreateDrawingSurface(
            {1.0f, 1.0f}, wgd::DirectXPixelFormat::B8G8R8A8UIntNormalized,
            wgd::DirectXAlphaMode::Premultiplied);
        auto rimSurfBrush = compositor.CreateSurfaceBrush(glassRimSurface);
        rimSurfBrush.Stretch(wuc::CompositionStretch::Fill);
        glassRimNineGrid = compositor.CreateNineGridBrush();
        glassRimNineGrid.Source(rimSurfBrush);
        glassRimVisual.Brush(glassRimNineGrid);

        auto rimSizeExpr = compositor.CreateExpressionAnimation(
            L"Vector2(Max(1.0, island.Size.X - 2.0 * sh), Max(1.0, island.Size.Y))");
        rimSizeExpr.SetReferenceParameter(L"island", island);
        rimSizeExpr.SetScalarParameter(L"sh", 0.0f);
        glassRimVisual.StartAnimation(L"Size", rimSizeExpr);

        // Anchor the icon center at (0.22, 0.50) of the ambient surface so the
        // soft circular halo surrounds all 4 sides of the icon while the wider
        // wash flows horizontally across the card.
        auto ambExpr = compositor.CreateExpressionAnimation(
            L"Vector3(icon.Offset.X + icon.Size.X * 0.5 - amb.Size.X * 0.22, "
            L"icon.Offset.Y + icon.Size.Y * 0.5 - amb.Size.Y * 0.5, 0)");
        ambExpr.SetReferenceParameter(L"icon", iconVisual);
        ambExpr.SetReferenceParameter(L"amb", ambientVisual);
        ambientVisual.StartAnimation(L"Offset", ambExpr);

        for (int i = 0; i < 2; i++) {
            shoulderRoot[i] = compositor.CreateContainerVisual();
            shoulderRoot[i].IsVisible(false);
            shoulderBackdrop[i] = compositor.CreateSpriteVisual();
            shoulderTint[i] = compositor.CreateSpriteVisual();
            shoulderRim[i] = compositor.CreateSpriteVisual();
            shoulderBackdrop[i].RelativeSizeAdjustment({1.0f, 1.0f});
            shoulderTint[i].RelativeSizeAdjustment({1.0f, 1.0f});
            shoulderRim[i].RelativeSizeAdjustment({1.0f, 1.0f});
            shoulderRim[i].IsVisible(false);
            bindSurface(shoulderRim[i], shoulderRimSurface[i]);
            shoulderRoot[i].Children().InsertAtTop(shoulderBackdrop[i]);
            shoulderRoot[i].Children().InsertAtTop(shoulderTint[i]);
            shoulderRoot[i].Children().InsertAtTop(shoulderRim[i]);
            root.Children().InsertAtBottom(shoulderRoot[i]);
        }

        ApplyTheme();
        return true;
    }

    void ApplyTheme() {
        auto s = GetSettingsCopy();
        activeTheme = ResolveTheme(s);
        if (hwnd) {
            SetWindowDisplayAffinity(
                hwnd, (activeTheme.useGlass && s.liquidGlass && !s.allowScreenCapture)
                          ? WDA_EXCLUDEFROMCAPTURE
                          : WDA_NONE);
        }
        if (activeTheme.useGlass) {
            auto tintBrush =
                compositor.CreateColorBrush(ToWinrtColor(activeTheme.tint));
            if (s.liquidGlass) {
                // Real-time optical Liquid Glass: render live desktop refraction,
                // chromatic prism edge dispersion, and Fresnel specular rim into
                // liquidGlassSurface while excluding this window from capture.
                backdrop.Brush(liquidGlassBrush);
                tint.Brush(nullptr);
                for (int i = 0; i < 2; i++) {
                    shoulderBackdrop[i].Brush(nullptr);
                    shoulderTint[i].Brush(tintBrush);
                }
            } else {
                if (hwnd) KillTimer(hwnd, TIMER_LIQUID_REFRACT);
                auto back = compositor.CreateHostBackdropBrush();
                backdrop.Brush(back);
                tint.Brush(tintBrush);
                for (int i = 0; i < 2; i++) {
                    shoulderBackdrop[i].Brush(back);
                    shoulderTint[i].Brush(tintBrush);
                }
            }
        } else {
            if (hwnd) KillTimer(hwnd, TIMER_LIQUID_REFRACT);
            Rgba solid = activeTheme.tint;
            solid.a = static_cast<uint8_t>(std::max<int>(solid.a, 0xEE));
            auto back = compositor.CreateColorBrush(ToWinrtColor(solid));
            backdrop.Brush(back);
            tint.Brush(nullptr);
            for (int i = 0; i < 2; i++) {
                shoulderBackdrop[i].Brush(back);
                shoulderTint[i].Brush(nullptr);
            }
        }
    }

    // Real-time SDF optical Liquid Glass pass: captures the live desktop behind
    // the island, applies convex-edge refraction, subtle RGB chromatic dispersion,
    // Fresnel specular rim highlights, and tactile click ripple.
    void RenderLiquidGlassBackdrop() {
        if (phase == Phase::Hidden || !hwnd || !liquidGlassSurface) return;
        auto s = GetSettingsCopy();
        if (!s.liquidGlass || !activeTheme.useGlass) {
            KillTimer(hwnd, TIMER_LIQUID_REFRACT);
            return;
        }

        // Compute live interpolated dimensions so the refracted glass surface matches
        // the pill's real width/height during expand & collapse (no oval stretching).
        float targetW = curTotalW;
        float targetH = curTotalH;
        float targetR = curRadiusPx;
        if (morphToW > 1.0f && morphToH > 1.0f) {
            float elapsed = static_cast<float>(GetTickCount64() - morphStartTick);
            float u = LgClampF(elapsed / morphDurationMs, 0.0f, 1.0f);
            float inv = 1.0f - u;
            float ease = 1.0f - inv * inv * inv;  // smooth cubic ease-out
            targetW = morphFromW + (morphToW - morphFromW) * ease;
            targetH = morphFromH + (morphToH - morphFromH) * ease;
            targetR = morphFromR + (morphToR - morphFromR) * ease;
        } else if (phase == Phase::IosIconIn ||
                   phase == Phase::IosRetractToIcon ||
                   (phase == Phase::ClosingOut &&
                    s.animationStyle == AnimationStyle::IosDynamicIsland)) {
            targetW = curPillW;
            targetH = curPillH;
            targetR = curPillH * 0.5f;
        }
        float targetOffX = curMarginX + (curTotalW - targetW) * 0.5f;

        int surfW = (std::max)(2, static_cast<int>(std::round(targetW)));
        int surfH = (std::max)(2, static_cast<int>(std::round(targetH)));
        int capPad = (std::max)(8, static_cast<int>(std::ceil(16.0f * scale)));
        int capW = surfW + 2 * capPad;
        int capH = surfH + 2 * capPad;

        int capBufW = capW;
        int capBufH = capH;
        int screenX = frameRect.left + static_cast<int>(std::round(targetOffX)) - capPad;
        int screenY = frameRect.top + static_cast<int>(std::round(curTopY)) - capPad;
        float bgSampleOffX = 0.0f;
        if (s.allowScreenCapture) {
            // Anchor the frozen desktop snapshot at the full expanded card's
            // exact origin (curMarginX, curTopY) so every morph frame aligns 1:1
            // with the pixels directly behind the island (no offset or skew).
            capBufW = (std::max)(capW, static_cast<int>(std::ceil(curTotalW)) + 2 * capPad);
            capBufH = (std::max)(capH, static_cast<int>(std::ceil(curTotalH)) + 2 * capPad);
            screenX = frameRect.left + static_cast<int>(std::round(curMarginX)) - capPad;
            bgSampleOffX = targetOffX - curMarginX;
        }
        if (!EnsureBgCaptureBuffer(capBufW, capBufH)) return;

        if (!s.allowScreenCapture || !bgCapFrozen ||
            bgCapFrozenW != capBufW || bgCapFrozenH != capBufH ||
            bgCapFrozenX != screenX || bgCapFrozenY != screenY) {
            bool tempHide = s.allowScreenCapture && hwnd && IsWindowVisible(hwnd);
            if (tempHide) {
                // Capture clean desktop behind the island once without self-refraction
                BOOL cloak = TRUE;
                DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
            }
            HDC screenDC = GetDC(nullptr);
            if (!screenDC) {
                if (tempHide) {
                    BOOL cloak = FALSE;
                    DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
                }
                return;
            }
            BOOL bltOk = BitBlt(bgCapDC, 0, 0, capBufW, capBufH, screenDC, screenX, screenY,
                                SRCCOPY | CAPTUREBLT);
            ReleaseDC(nullptr, screenDC);
            if (tempHide) {
                BOOL cloak = FALSE;
                DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
            }
            if (!bltOk) return;
            GdiFlush();
            if (s.allowScreenCapture) {
                bgCapFrozen = true;
                bgCapFrozenW = capBufW;
                bgCapFrozenH = capBufH;
                bgCapFrozenX = screenX;
                bgCapFrozenY = screenY;
            }
        }

        const size_t neededBytes = static_cast<size_t>(surfW) * surfH * 4;
        if (glassOutBuf.size() != neededBytes) {
            glassOutBuf.resize(neededBytes);
        }

        // Body geometry inside surfW x surfH (excluding concave shoulders on Hanging)
        const float bodyLeft = curFloating ? 0.0f : curShPx;
        const float bodyRight = curFloating ? static_cast<float>(surfW)
                                            : (static_cast<float>(surfW) - curShPx);
        const float bodyW = (std::max)(2.0f, bodyRight - bodyLeft);
        const float bodyH = static_cast<float>(surfH);
        const float rClamped = (std::min)(targetR, (std::min)(bodyW, bodyH) * 0.5f);

        // For Hanging attached notch, extend SDF top upward by rClamped so the top
        // edge stays flat against the screen bezel while sides & bottom refract.
        const float sdfHalfW = bodyW * 0.5f;
        const float sdfHalfH = curFloating ? (bodyH * 0.5f) : ((bodyH + rClamped) * 0.5f);
        const float sdfCx = (bodyLeft + bodyRight) * 0.5f;
        const float sdfCy = curFloating ? (bodyH * 0.5f) : ((bodyH - rClamped) * 0.5f);

        // Optical refraction and dispersion parameters scaled to display DPI
        const float rimThick = 12.5f * scale;
        const float maxRefract = (13.5f + pressGlow * 2.5f) * scale;
        const float dispDelta = 1.9f * scale;  // subtle RGB chromatic edge dispersion
        const float eps = 0.75f;
        const bool darkTint = !activeTheme.isLight;

        const float customTintAlpha = s.hasCustomTint
                                          ? (static_cast<float>(s.customTintColor.a) / 255.0f) * 0.42f
                                          : 0.0f;
        const float ctR = static_cast<float>(s.customTintColor.r);
        const float ctG = static_cast<float>(s.customTintColor.g);
        const float ctB = static_cast<float>(s.customTintColor.b);

        const bool hasClickFx = (pressGlow > 0.015f);
        const float clickRadius = 56.0f * scale;
        const float invClickRadSq = 1.0f / (clickRadius * clickRadius);

        uint8_t* dst = glassOutBuf.data();
        const uint8_t* bg = bgCapBits;

        for (int y = 0; y < surfH; ++y) {
            uint8_t* row = dst + (y * surfW) * 4;
            const float fyBase = static_cast<float>(y) + 0.5f;
            const float dy = fyBase - sdfCy;

            for (int x = 0; x < surfW; ++x) {
                const float fxBase = static_cast<float>(x) + 0.5f;
                const float dx = fxBase - sdfCx;
                const float sd = LgSdRoundedBox(dx, dy, sdfHalfW, sdfHalfH, rClamped);

                if (sd >= 0.75f) {
                    uint8_t* p = row + x * 4;
                    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0;
                    continue;
                }

                float gx = LgSdRoundedBox(dx + eps, dy, sdfHalfW, sdfHalfH, rClamped) -
                           LgSdRoundedBox(dx - eps, dy, sdfHalfW, sdfHalfH, rClamped);
                float gy = LgSdRoundedBox(dx, dy + eps, sdfHalfW, sdfHalfH, rClamped) -
                           LgSdRoundedBox(dx, dy - eps, sdfHalfW, sdfHalfH, rClamped);
                float gLen = std::sqrt(gx * gx + gy * gy) + 1e-5f;
                float nx = gx / gLen;
                float ny = gy / gLen;

                float depth = (std::max)(0.0f, -sd);
                float edge = LgClampF(1.0f - depth / rimThick, 0.0f, 1.0f);
                float bend = edge * edge * edge;
                constexpr float kMag = 0.035f;

                float sampleX = fxBase + bgSampleOffX + static_cast<float>(capPad) + dx * (-kMag) - nx * (bend * maxRefract);
                float sampleY = fyBase + static_cast<float>(capPad) + dy * (-kMag) - ny * (bend * maxRefract);

                // Tactile click radial glass lens ripple right under the cursor
                float clickSpec = 0.0f;
                if (hasClickFx) {
                    float cdx = fxBase - pressLocalX;
                    float cdy = fyBase - pressLocalY;
                    float distSq = cdx * cdx + cdy * cdy;
                    float falloff = std::exp(-distSq * invClickRadSq * 2.2f);
                    float rippleLens = falloff * pressGlow;
                    sampleX -= cdx * (0.085f * rippleLens);
                    sampleY -= cdy * (0.085f * rippleLens);
                    clickSpec = rippleLens * 0.28f;
                }

                float rC, gC, bC, tmp1, tmp2;
                if (edge > 0.08f) {
                    float dShift = bend * dispDelta;
                    LgSampleBGRA(bg, capBufW, capBufH, sampleX - nx * dShift, sampleY - ny * dShift, rC, tmp1, tmp2);
                    LgSampleBGRA(bg, capBufW, capBufH, sampleX,               sampleY,               tmp1, gC, tmp2);
                    LgSampleBGRA(bg, capBufW, capBufH, sampleX + nx * dShift, sampleY + ny * dShift, tmp1, tmp2, bC);
                } else {
                    LgSampleBGRA(bg, capBufW, capBufH, sampleX, sampleY, rC, gC, bC);
                }

                // Subtle 2-tap crystal micro-diffusion (0.82 / 0.18)
                float br, bgC, bb;
                LgSampleBGRA(bg, capBufW, capBufH, sampleX + 1.6f * scale, sampleY + 1.6f * scale, br, bgC, bb);
                rC = rC * 0.82f + br  * 0.18f;
                gC = gC * 0.82f + bgC * 0.18f;
                bC = bC * 0.82f + bb  * 0.18f;

                // Subtle optical glass tint for text legibility
                if (darkTint) {
                    rC = rC * 0.80f + 16.0f;
                    gC = gC * 0.80f + 18.0f;
                    bC = bC * 0.80f + 24.0f;
                } else {
                    rC = rC * 0.88f + 28.0f;
                    gC = gC * 0.88f + 30.0f;
                    bC = bC * 0.88f + 34.0f;
                }

                if (customTintAlpha > 0.001f) {
                    rC = rC * (1.0f - customTintAlpha) + ctR * customTintAlpha;
                    gC = gC * (1.0f - customTintAlpha) + ctG * customTintAlpha;
                    bC = bC * (1.0f - customTintAlpha) + ctB * customTintAlpha;
                }

                // Directional Fresnel specular rim highlights and inner glass depth
                float dotTL = (std::max)(0.0f, nx * (-0.64f) + ny * (-0.77f));
                float dotBR = (std::max)(0.0f, nx * ( 0.64f) + ny * ( 0.77f));
                float rimBand = LgClampF(1.0f - depth / (2.8f * scale), 0.0f, 1.0f);
                float fresnel = edge * edge * (0.12f + pressGlow * 0.08f);
                float specTL  = (dotTL * dotTL * dotTL) * rimBand * 0.62f;
                float specBR  = (dotBR * dotBR) * rimBand * 0.26f;
                float darkRim = LgClampF(1.0f - depth / (1.4f * scale), 0.0f, 1.0f) *
                                (std::max)(0.0f, ny * 0.85f) * 0.18f;

                float gloss = (specTL + specBR + fresnel + clickSpec) * 255.0f;
                rC = LgClampF(rC + gloss - darkRim * 110.0f, 0.0f, 255.0f);
                gC = LgClampF(gC + gloss - darkRim * 110.0f, 0.0f, 255.0f);
                bC = LgClampF(bC + gloss - darkRim * 100.0f, 0.0f, 255.0f);

                uint8_t* p = row + x * 4;
                p[0] = LgClampByte(bC);
                p[1] = LgClampByte(gC);
                p[2] = LgClampByte(rC);
                p[3] = 255;
            }
        }

        // Smooth decay of click glow once mouse button is released
        if (!pressed && pressGlow > 0.0f) {
            pressGlow *= 0.82f;
            if (pressGlow < 0.015f) pressGlow = 0.0f;
        }

        auto surfInterop = liquidGlassSurface.as<ICompositionDrawingSurfaceInterop>();
        if (surfW != lastLiquidSurfW || surfH != lastLiquidSurfH) {
            surfInterop->Resize({surfW, surfH});
            lastLiquidSurfW = surfW;
            lastLiquidSurfH = surfH;
        }

        // Run at 60 Hz while morphing or pressed; step down to ~12 Hz once settled
        bool needsHighRate =
            (phase != Phase::Expanded) || pressed || (pressGlow > 0.015f) ||
            (morphToW > 1.0f &&
             static_cast<float>(GetTickCount64() - morphStartTick) <
                 morphDurationMs + 32.0f);
        UINT desiredMs = needsHighRate ? 16 : 80;
        if (liquidTimerIntervalMs != desiredMs) {
            liquidTimerIntervalMs = desiredMs;
            SetTimer(hwnd, TIMER_LIQUID_REFRACT, desiredMs, nullptr);
        }
        POINT offset{};
        winrt::com_ptr<ID2D1DeviceContext> ctx;
        if (SUCCEEDED(surfInterop->BeginDraw(nullptr, IID_PPV_ARGS(ctx.put()), &offset))) {
            ctx->SetDpi(96.0f, 96.0f);
            ctx->SetTransform(D2D1::Matrix3x2F::Translation(
                static_cast<float>(offset.x), static_cast<float>(offset.y)));
            D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED));
            winrt::com_ptr<ID2D1Bitmap1> bmp;
            if (SUCCEEDED(ctx->CreateBitmap(
                    D2D1::SizeU(static_cast<UINT32>(surfW), static_cast<UINT32>(surfH)),
                    glassOutBuf.data(), static_cast<UINT32>(surfW * 4), props,
                    bmp.put())) &&
                bmp) {
                ctx->DrawBitmap(bmp.get(),
                                D2D1::RectF(0.0f, 0.0f, static_cast<float>(surfW),
                                            static_cast<float>(surfH)),
                                1.0f, D2D1_INTERPOLATION_MODE_LINEAR);
            }
            surfInterop->EndDraw();
        }
    }

    void UpdateShoulders(float shoulderPx) {
        if (shoulderPx <= 0.5f) {
            for (int i = 0; i < 2; i++) {
                shoulderRoot[i].IsVisible(false);
            }
            cachedShoulderPx = 0.0f;
            return;
        }
        if (std::abs(shoulderPx - cachedShoulderPx) > 0.25f) {
            for (int i = 0; i < 2; i++) {
                bool first = (i == 0);
                shoulderRoot[i].Size({shoulderPx, shoulderPx});
                auto pts = BuildShoulderPoints(shoulderPx, first);
                winrt::com_ptr<ID2D1Geometry> d2dGeo;
                if (SUCCEEDED(ShoulderGeometrySource::BuildPolygon(
                        d2dFactory.get(), pts, d2dGeo.put()))) {
                    auto src = winrt::make<ShoulderGeometrySource>(
                        std::move(d2dGeo), pts);
                    auto compPath = wuc::CompositionPath(src);
                    auto pathGeo =
                        compositor.CreatePathGeometry(compPath);
                    shoulderRoot[i].Clip(
                        compositor.CreateGeometricClip(pathGeo));
                }

                // Draw crisp concave glass rim along the curved shoulder arc
                int sPx = std::max(1, static_cast<int>(std::ceil(shoulderPx)));
                auto rimInterop =
                    shoulderRimSurface[i].as<ICompositionDrawingSurfaceInterop>();
                rimInterop->Resize({sPx, sPx});
                POINT off{};
                winrt::com_ptr<ID2D1DeviceContext> ctx;
                if (SUCCEEDED(rimInterop->BeginDraw(nullptr, IID_PPV_ARGS(ctx.put()),
                                                    &off))) {
                    ctx->SetDpi(96.0f, 96.0f);
                    ctx->SetTransform(D2D1::Matrix3x2F::Translation(
                        static_cast<float>(off.x), static_cast<float>(off.y)));
                    ctx->Clear(D2D1_COLOR_F{0, 0, 0, 0});
                    if (pts.size() >= 4) {
                        winrt::com_ptr<ID2D1PathGeometry> arcPath;
                        if (SUCCEEDED(d2dFactory->CreatePathGeometry(
                                arcPath.put())) &&
                            arcPath) {
                            winrt::com_ptr<ID2D1GeometrySink> sink;
                            if (SUCCEEDED(arcPath->Open(sink.put())) && sink) {
                                sink->BeginFigure(pts[2],
                                                  D2D1_FIGURE_BEGIN_HOLLOW);
                                for (size_t k = 3; k < pts.size(); k++) {
                                    sink->AddLine(pts[k]);
                                }
                                sink->AddLine(pts[0]);
                                sink->EndFigure(D2D1_FIGURE_END_OPEN);
                                sink->Close();
                            }
                            D2D1_GRADIENT_STOP arcStops[3] = {
                                {0.00f,
                                 D2D1::ColorF(1.00f, 1.00f, 1.00f,
                                              activeTheme.isLight ? 0.44f : 0.34f)},
                                {0.55f,
                                 D2D1::ColorF(1.00f, 1.00f, 1.00f,
                                              activeTheme.isLight ? 0.28f : 0.20f)},
                                {1.00f,
                                 D2D1::ColorF(1.00f, 1.00f, 1.00f,
                                              activeTheme.isLight ? 0.14f : 0.10f)},
                            };
                            winrt::com_ptr<ID2D1GradientStopCollection> arcCols;
                            winrt::com_ptr<ID2D1LinearGradientBrush> arcGrad;
                            if (SUCCEEDED(ctx->CreateGradientStopCollection(
                                    arcStops, 3, D2D1_GAMMA_2_2,
                                    D2D1_EXTEND_MODE_CLAMP, arcCols.put())) &&
                                arcCols &&
                                SUCCEEDED(ctx->CreateLinearGradientBrush(
                                    D2D1::LinearGradientBrushProperties(
                                        {0.0f, 0.0f}, {shoulderPx, shoulderPx}),
                                    arcCols.get(), arcGrad.put())) &&
                                arcGrad) {
                                ctx->DrawGeometry(arcPath.get(), arcGrad.get(),
                                                  1.35f * scale);
                            }
                        }
                    }
                    rimInterop->EndDraw();
                }

                float ax = first ? 0.0f : 1.0f;
                auto expr = compositor.CreateExpressionAnimation(
                    L"Vector3(island.Offset.X + ax * (island.Size.X - s), "
                    L"island.Offset.Y, 0)");
                expr.SetReferenceParameter(L"island", island);
                expr.SetScalarParameter(L"ax", ax);
                expr.SetScalarParameter(L"s", shoulderPx);
                shoulderRoot[i].StartAnimation(L"Offset", expr);
            }
            cachedShoulderPx = shoulderPx;
        }
        bool showRim = GetSettingsCopy().liquidGlass;
        for (int i = 0; i < 2; i++) {
            shoulderRoot[i].IsVisible(true);
            shoulderRim[i].IsVisible(showRim);
        }
    }

    struct MonitorEntry {
        HMONITOR hMon;
        int displayNum;
        RECT rc;
    };

    static BOOL CALLBACK EnumMonitorsProc(HMONITOR hMon, HDC, LPRECT, LPARAM lp) {
        auto* list = reinterpret_cast<std::vector<MonitorEntry>*>(lp);
        MONITORINFOEXW mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(hMon, &mi)) {
            int num = 999;
            // Parse trailing number from "\\.\DISPLAY1", "\\.\DISPLAY2", etc.
            const wchar_t* p = mi.szDevice;
            while (*p) {
                if (*p >= L'0' && *p <= L'9') {
                    num = _wtoi(p);
                    break;
                }
                ++p;
            }
            list->push_back({hMon, num, mi.rcMonitor});
        }
        return TRUE;
    }

    HMONITOR PickMonitorByIndex(size_t zeroBasedIndex) {
        std::vector<MonitorEntry> mons;
        EnumDisplayMonitors(nullptr, nullptr, EnumMonitorsProc,
                            reinterpret_cast<LPARAM>(&mons));
        std::sort(mons.begin(), mons.end(),
                  [](const MonitorEntry& a, const MonitorEntry& b) {
                      if (a.displayNum != b.displayNum) {
                          return a.displayNum < b.displayNum;
                      }
                      if (a.rc.left != b.rc.left) return a.rc.left < b.rc.left;
                      return a.rc.top < b.rc.top;
                  });
        if (zeroBasedIndex < mons.size()) {
            return mons[zeroBasedIndex].hMon;
        }
        return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    }

    HMONITOR PickMonitor(const ModSettings& s) {
        using Mode = ModSettings::DisplayMonitorMode;
        switch (s.displayMonitor) {
            case Mode::Cursor: {
                POINT pt{};
                if (GetCursorPos(&pt)) {
                    if (HMONITOR m = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST)) {
                        return m;
                    }
                }
                break;
            }
            case Mode::ActiveWindow: {
                if (HWND fg = GetForegroundWindow()) {
                    if (HMONITOR m = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST)) {
                        return m;
                    }
                }
                break;
            }
            case Mode::Monitor1:
                return PickMonitorByIndex(0);
            case Mode::Monitor2:
                return PickMonitorByIndex(1);
            case Mode::Monitor3:
                return PickMonitorByIndex(2);
            case Mode::Monitor4:
                return PickMonitorByIndex(3);
            case Mode::Primary:
            default:
                if (s.followCursorMonitor) {
                    POINT pt{};
                    if (GetCursorPos(&pt)) {
                        if (HMONITOR m = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST)) {
                            return m;
                        }
                    }
                }
                break;
        }
        return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    }

    std::wstring BuildSubtitleText(const NotificationItem& item,
                                   bool multiline) const {
        std::wstring body = item.body;
        if (!multiline) {
            std::wstring flat;
            flat.reserve(body.size());
            for (size_t i = 0; i < body.size(); ++i) {
                if (body[i] == L'\r') continue;
                if (body[i] == L'\n') {
                    flat += L" \u00B7 ";
                } else {
                    flat.push_back(body[i]);
                }
            }
            body = std::move(flat);
        }
        if (!item.appName.empty() && !body.empty()) {
            return item.appName + L" \u00B7 " + body;
        }
        if (!body.empty()) return body;
        return item.appName;
    }

    void ComputeMetricsAndPlacement(const ModSettings& s) {
        HMONITOR mon = PickMonitor(s);
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(mon, &mi);

        UINT dpiX = 0, dpiY = 0;
        if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) ||
            dpiX == 0) {
            dpiX = GetDpiForWindow(hwnd);
        }
        UINT dpi = dpiX ? dpiX : 96;
        scale = static_cast<float>(dpi) / 96.0f;

        curMinimal = s.showInFullscreen &&
                     (currentItem.minimalFullscreen || IsFullscreenActive());
        curCardWDip = curMinimal ? std::min(static_cast<float>(s.widthDip), 340.0f)
                                 : static_cast<float>(s.widthDip);
        float baseHDip = static_cast<float>(s.heightDip);
        curCardHDip = curMinimal ? 34.0f : baseHDip;

        // Auto-expand card height for long/multi-line messages (e.g. WhatsApp)
        if (!curMinimal && s.expandLongMessages && dwrite && subWrapFmt) {
            std::wstring sub = BuildSubtitleText(currentItem, true);
            if (!sub.empty()) {
                float textW = std::max(20.0f, curCardWDip - 64.0f - 18.0f - 6.0f);
                winrt::com_ptr<IDWriteTextLayout> measureLayout;
                if (SUCCEEDED(dwrite->CreateTextLayout(
                        sub.c_str(), static_cast<UINT32>(sub.size()),
                        subWrapFmt.get(), textW, 240.0f,
                        measureLayout.put())) &&
                    measureLayout) {
                    DWRITE_TEXT_METRICS tm{};
                    if (SUCCEEDED(measureLayout->GetMetrics(&tm))) {
                        float neededHDip =
                            11.0f + 20.0f + std::ceil(tm.height) + 12.0f;
                        if (neededHDip > baseHDip) {
                            curCardHDip = std::clamp<float>(neededHDip, baseHDip,
                                                            260.0f);
                        }
                    }
                }
            }
        }

        curIconDip = curMinimal ? 22.0f : 40.0f;
        curCloseDip = curMinimal ? 18.0f : 22.0f;
        curIconPadPx = (curMinimal ? 7.0f : 12.0f) * scale;
        curTextLeftPx = (curMinimal ? 36.0f : 64.0f) * scale;
        curCloseRightPx = (curMinimal ? 25.0f : 30.0f) * scale;

        curFloating = (s.notchShape == NotchShape::Floating);
        float shDip = curMinimal ? std::min(static_cast<float>(s.shoulderDip), 10.0f)
                                 : static_cast<float>(s.shoulderDip);
        curShPx = curFloating ? 0.0f : shDip * scale;
        curTopY =
            curFloating
                ? (curMinimal ? std::min(static_cast<float>(s.topOffsetDip), 8.0f)
                              : static_cast<float>(s.topOffsetDip)) *
                      scale
                : 0.0f;

        float bodyW = curCardWDip * scale;
        curTotalW = bodyW + 2.0f * curShPx;
        curTotalH = curCardHDip * scale;
        float radiusCapDip = std::min(baseHDip, curCardHDip) * 0.5f;
        curRadiusPx =
            std::min(static_cast<float>(s.cornerRadiusDip), radiusCapDip) *
            scale;

        float pillBodyDip =
            curMinimal
                ? 34.0f
                : std::max(std::min(static_cast<float>(s.heightDip), 54.0f),
                           curIconDip + 12.0f);
        curPillW = std::round(pillBodyDip * scale) + 2.0f * curShPx;
        curPillH = std::round(std::min(curTotalH, pillBodyDip * scale));
        curIconSizePx = std::round(curIconDip * scale);

        // Generous transparent window margin so underdamped Liquid Glass spring
        // overshoot & hover scale never clip flat against the left/right HWND edges.
        curMarginX = std::round(40.0f * scale);
        float extraBottom = std::round(20.0f * scale);

        int winW =
            static_cast<int>(std::ceil(curTotalW + 2.0f * curMarginX));
        int winH =
            static_cast<int>(std::ceil(curTopY + curTotalH + extraBottom));
        int winLeft = mi.rcMonitor.left +
                      ((mi.rcMonitor.right - mi.rcMonitor.left) - winW) / 2;
        int winTop = mi.rcMonitor.top;

        frameRect = {winLeft, winTop, winLeft + winW, winTop + winH};
        SetWindowPos(hwnd, HWND_TOPMOST, winLeft, winTop, winW, winH,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }

    // Geometry clip helper: Hanging shifts top -radius so top is square;
    // Floating keeps offset at {0, 0} so all 4 corners are rounded.
    wfn::float2 ClipOffset(float shPx, float rPx) const {
        return curFloating ? wfn::float2{0.0f, 0.0f} : wfn::float2{shPx, -rPx};
    }

    wfn::float2 ClipSize(float wPx, float hPx, float shPx, float rPx) const {
        if (curFloating) return {std::max(1.0f, wPx), std::max(1.0f, hPx)};
        return {std::max(1.0f, wPx - 2.0f * shPx), std::max(1.0f, hPx + rPx)};
    }

    Rgba ExtractAmbientColor(const NotificationItem& item) const {
        if (item.iconPixels.empty() || item.iconW <= 0 || item.iconH <= 0) {
            return activeTheme.accent;
        }

        double sumR = 0.0, sumG = 0.0, sumB = 0.0, sumW = 0.0;
        double fallbackR = 0.0, fallbackG = 0.0, fallbackB = 0.0, fallbackW = 0.0;
        const auto& px = item.iconPixels;
        for (size_t i = 0; i + 3 < px.size(); i += 4) {
            uint8_t a = px[i + 3];
            if (a < 48) continue;
            float af = static_cast<float>(a) / 255.0f;
            float b = std::min(255.0f, static_cast<float>(px[i + 0]) / af);
            float g = std::min(255.0f, static_cast<float>(px[i + 1]) / af);
            float r = std::min(255.0f, static_cast<float>(px[i + 2]) / af);

            float mx = std::max({r, g, b});
            float mn = std::min({r, g, b});
            float sat = (mx > 1.0f) ? ((mx - mn) / mx) : 0.0f;
            float lum = (0.299f * r + 0.587f * g + 0.114f * b) / 255.0f;

            if (lum > 0.08f && lum < 0.94f) {
                double fw = af * (0.2 + sat);
                fallbackR += r * fw;
                fallbackG += g * fw;
                fallbackB += b * fw;
                fallbackW += fw;
            }
            if (sat > 0.22f && lum > 0.12f && lum < 0.92f) {
                double w = static_cast<double>(sat * sat * af);
                sumR += r * w;
                sumG += g * w;
                sumB += b * w;
                sumW += w;
            }
        }

        auto toRgba = [](double r, double g, double b) -> Rgba {
            return Rgba{
                static_cast<uint8_t>(std::clamp(r, 0.0, 255.0)),
                static_cast<uint8_t>(std::clamp(g, 0.0, 255.0)),
                static_cast<uint8_t>(std::clamp(b, 0.0, 255.0)),
                0xFF,
            };
        };
        if (sumW > 0.0) {
            return toRgba(sumR / sumW, sumG / sumW, sumB / sumW);
        }
        if (fallbackW > 0.0) {
            return toRgba(fallbackR / fallbackW, fallbackG / fallbackW,
                          fallbackB / fallbackW);
        }
        return activeTheme.accent;
    }

    void DrawAmbientLayer(const ModSettings& s) {
        if (!s.ambientMode) {
            ambientVisual.IsVisible(false);
            return;
        }
        ambientVisual.IsVisible(true);

        // Combined horizontal pill wash + subtle all-direction circular halo
        // centered around the icon (anchored at x=0.22, y=0.50).
        float ambW = std::max(260.0f, curCardWDip * 0.88f);
        float ambH = std::max(110.0f, curCardHDip * 2.4f);
        int pxW = std::max(1, static_cast<int>(std::round(ambW * scale)));
        int pxH = std::max(1, static_cast<int>(std::round(ambH * scale)));

        auto surfInterop =
            ambientSurface.as<ICompositionDrawingSurfaceInterop>();
        surfInterop->Resize({pxW, pxH});
        ambientVisual.Size(
            {static_cast<float>(pxW), static_cast<float>(pxH)});

        POINT offset{};
        winrt::com_ptr<ID2D1DeviceContext> ctx;
        if (FAILED(surfInterop->BeginDraw(nullptr, IID_PPV_ARGS(ctx.put()),
                                          &offset))) {
            return;
        }
        ctx->SetDpi(96.0f, 96.0f);
        ctx->SetTransform(D2D1::Matrix3x2F(scale, 0.0f, 0.0f, scale,
                                           static_cast<float>(offset.x),
                                           static_cast<float>(offset.y)));
        ctx->Clear(D2D1_COLOR_F{0, 0, 0, 0});

        float r = currentAmbientColor.r / 255.0f;
        float g = currentAmbientColor.g / 255.0f;
        float b = currentAmbientColor.b / 255.0f;

        auto paintRadial = [&](float cx, float cy, float rx, float ry,
                               float peakA, float midA) {
            D2D1_GRADIENT_STOP stops[4] = {
                {0.00f, D2D1::ColorF(r, g, b, peakA)},
                {0.36f, D2D1::ColorF(r, g, b, midA)},
                {0.72f, D2D1::ColorF(r, g, b, midA * 0.32f)},
                {1.00f, D2D1::ColorF(r, g, b, 0.0f)},
            };
            winrt::com_ptr<ID2D1GradientStopCollection> stopCol;
            if (SUCCEEDED(ctx->CreateGradientStopCollection(
                    stops, 4, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
                    stopCol.put())) &&
                stopCol) {
                D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES props{};
                props.center = D2D1::Point2F(cx, cy);
                props.radiusX = rx;
                props.radiusY = ry;
                winrt::com_ptr<ID2D1RadialGradientBrush> radBrush;
                if (SUCCEEDED(ctx->CreateRadialGradientBrush(
                        props, stopCol.get(), radBrush.put())) &&
                    radBrush) {
                    ctx->FillRectangle({0.0f, 0.0f, ambW, ambH},
                                       radBrush.get());
                }
            }
        };

        // 1. Horizontal ambient flow spreading smoothly across the notch card
        float flowPeak = s.liquidGlass ? (activeTheme.isLight ? 0.11f : 0.16f)
                                       : (activeTheme.isLight ? 0.22f : 0.30f);
        float flowMid = s.liquidGlass ? (activeTheme.isLight ? 0.04f : 0.07f)
                                      : (activeTheme.isLight ? 0.09f : 0.13f);
        paintRadial(ambW * 0.28f, ambH * 0.50f, ambW * 0.68f, ambH * 0.45f,
                    flowPeak, flowMid);

        // 2. Subtle equal 360-degree halo right around the icon center
        float haloR = std::min(ambW * 0.21f, ambH * 0.48f);
        float haloPeak = s.liquidGlass ? (activeTheme.isLight ? 0.09f : 0.13f)
                                       : (activeTheme.isLight ? 0.16f : 0.24f);
        float haloMid = s.liquidGlass ? (activeTheme.isLight ? 0.03f : 0.05f)
                                      : (activeTheme.isLight ? 0.05f : 0.09f);
        paintRadial(ambW * 0.22f, ambH * 0.50f, haloR, haloR, haloPeak,
                    haloMid);
        surfInterop->EndDraw();
    }

    void DrawGlassRimLayer(const ModSettings& s) {
        if (!s.liquidGlass || activeTheme.useGlass) {
            // Optical Liquid Glass renders authentic Fresnel specular highlights
            // and RGB chromatic dispersion directly on liquidGlassSurface.
            glassRimVisual.IsVisible(false);
            return;
        }
        glassRimVisual.IsVisible(true);

        // Position & size glassRimVisual inside card body (excluding shoulders)
        glassRimVisual.Offset({curShPx, 0.0f, 0.0f});
        auto rimSizeExpr = compositor.CreateExpressionAnimation(
            L"Vector2(Max(1.0, island.Size.X - 2.0 * sh), Max(1.0, island.Size.Y))");
        rimSizeExpr.SetReferenceParameter(L"island", island);
        rimSizeExpr.SetScalarParameter(L"sh", curShPx);
        glassRimVisual.StartAnimation(L"Size", rimSizeExpr);

        // Draw a 9-grid pill template so every rounded corner and optical rim
        // stays razor-sharp and perfectly curved at EVERY frame of the morph.
        float shDip = curShPx / scale;
        float rDip = std::min(static_cast<float>(s.cornerRadiusDip),
                              curCardHDip * 0.5f);
        float insetDip = std::max(4.0f, rDip + 1.0f);
        float topSafeDip = curFloating ? insetDip : (shDip + 2.0f);
        float tplW = insetDip * 2.0f + 24.0f;
        float tplH = topSafeDip + insetDip + 8.0f;

        int pxW = std::max(1, static_cast<int>(std::round(tplW * scale)));
        int pxH = std::max(1, static_cast<int>(std::round(tplH * scale)));
        auto surfInterop =
            glassRimSurface.as<ICompositionDrawingSurfaceInterop>();
        surfInterop->Resize({pxW, pxH});

        float insetPx = insetDip * scale;
        float topInsetPx = topSafeDip * scale;
        glassRimNineGrid.LeftInset(insetPx);
        glassRimNineGrid.RightInset(insetPx);
        glassRimNineGrid.TopInset(topInsetPx);
        glassRimNineGrid.BottomInset(insetPx);

        POINT offset{};
        winrt::com_ptr<ID2D1DeviceContext> ctx;
        if (FAILED(surfInterop->BeginDraw(nullptr, IID_PPV_ARGS(ctx.put()),
                                          &offset))) {
            return;
        }
        ctx->SetDpi(96.0f, 96.0f);
        ctx->SetTransform(D2D1::Matrix3x2F(scale, 0.0f, 0.0f, scale,
                                           static_cast<float>(offset.x),
                                           static_cast<float>(offset.y)));
        ctx->Clear(D2D1_COLOR_F{0, 0, 0, 0});

        D2D1_ROUNDED_RECT rr =
            curFloating
                ? D2D1::RoundedRect({0.0f, 0.0f, tplW, tplH}, rDip, rDip)
                : D2D1::RoundedRect({0.0f, -rDip, tplW, tplH}, rDip, rDip);

        // 1. Subtle curved meniscus top-edge specular sheen (keeps center 100% clear)
        {
            D2D1_GRADIENT_STOP glossStops[3] = {
                {0.00f, D2D1::ColorF(1.0f, 1.0f, 1.0f,
                                     activeTheme.isLight ? 0.22f : 0.14f)},
                {0.35f, D2D1::ColorF(0.85f, 0.96f, 1.0f,
                                     activeTheme.isLight ? 0.05f : 0.03f)},
                {1.00f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
            };
            winrt::com_ptr<ID2D1GradientStopCollection> glossCols;
            if (SUCCEEDED(ctx->CreateGradientStopCollection(
                    glossStops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
                    glossCols.put())) &&
                glossCols) {
                winrt::com_ptr<ID2D1LinearGradientBrush> glossBrush;
                if (SUCCEEDED(ctx->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties(
                            {0.0f, 0.0f}, {0.0f, topSafeDip + 8.0f}),
                        glossCols.get(), glossBrush.put())) &&
                    glossBrush) {
                    ctx->FillRoundedRectangle(rr, glossBrush.get());
                }
            }
        }

        auto strokeBezel = [&](ID2D1Brush* br, float inset, float width) {
            if (!br) return;
            if (curFloating) {
                D2D1_ROUNDED_RECT r = rr;
                r.rect.left += inset;
                r.rect.top += inset;
                r.rect.right -= inset;
                r.rect.bottom -= inset;
                r.radiusX = std::max(1.0f, rDip - inset);
                r.radiusY = std::max(1.0f, rDip - inset);
                ctx->DrawRoundedRectangle(r, br, width);
            } else {
                // Attached notch: start/end cleanly below the curved shoulders
                // so no straight vertical rim cuts into the shoulder fillet.
                float startY = std::min(shDip, tplH - rDip);
                float rad = std::max(1.0f, rDip - inset);
                float leftX = inset;
                float rightX = tplW - inset;
                float botY = tplH - inset;
                winrt::com_ptr<ID2D1PathGeometry> path;
                if (SUCCEEDED(d2dFactory->CreatePathGeometry(path.put())) &&
                    path) {
                    winrt::com_ptr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(path->Open(sink.put())) && sink) {
                        sink->BeginFigure({leftX, startY},
                                          D2D1_FIGURE_BEGIN_HOLLOW);
                        sink->AddLine({leftX, botY - rad});
                        sink->AddArc(D2D1::ArcSegment(
                            {leftX + rad, botY}, D2D1::SizeF(rad, rad), 0.0f,
                            D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                            D2D1_ARC_SIZE_SMALL));
                        sink->AddLine({rightX - rad, botY});
                        sink->AddArc(D2D1::ArcSegment(
                            {rightX, botY - rad}, D2D1::SizeF(rad, rad), 0.0f,
                            D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                            D2D1_ARC_SIZE_SMALL));
                        sink->AddLine({rightX, startY});
                        sink->EndFigure(D2D1_FIGURE_END_OPEN);
                        sink->Close();
                    }
                    ctx->DrawGeometry(path.get(), br, width);
                }
            }
        };

        // 2. Dark TIR (total-internal-reflection) inner shadow contour that gives
        // the molded 3D optical glass depth just inside the refractive edge
        {
            winrt::com_ptr<ID2D1SolidColorBrush> tirBrush;
            ctx->CreateSolidColorBrush(
                D2D1::ColorF(0.01f, 0.02f, 0.06f,
                             activeTheme.isLight ? 0.16f : 0.32f),
                tirBrush.put());
            if (tirBrush) {
                strokeBezel(tirBrush.get(), 3.3f, 1.7f);
            }
        }

        // 3. Prismatic optical refraction bevel (cyan -> crystal white -> soft violet -> warm amber)
        {
            float aHi = activeTheme.isLight ? 0.56f : 0.44f;
            float aMid = activeTheme.isLight ? 0.24f : 0.20f;
            D2D1_GRADIENT_STOP thickStops[5] = {
                {0.00f, D2D1::ColorF(0.45f, 0.88f, 1.00f, aHi)},
                {0.22f, D2D1::ColorF(1.00f, 1.00f, 1.00f, aHi * 0.88f)},
                {0.50f, D2D1::ColorF(0.84f, 0.92f, 1.00f, aMid)},
                {0.78f, D2D1::ColorF(0.86f, 0.66f, 1.00f, aMid * 1.15f)},
                {1.00f, D2D1::ColorF(1.00f, 0.72f, 0.38f, aHi)},
            };
            winrt::com_ptr<ID2D1GradientStopCollection> thickCols;
            if (SUCCEEDED(ctx->CreateGradientStopCollection(
                    thickStops, 5, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
                    thickCols.put())) &&
                thickCols) {
                winrt::com_ptr<ID2D1LinearGradientBrush> thickBrush;
                if (SUCCEEDED(ctx->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties({0.0f, 0.0f},
                                                            {tplW, tplH}),
                        thickCols.get(), thickBrush.put())) &&
                    thickBrush) {
                    strokeBezel(thickBrush.get(), 1.9f, 2.8f);
                }
            }
        }

        // 4. Crisp 1.35px outer prismatic Fresnel specular rim
        {
            float eHi = activeTheme.isLight ? 0.98f : 0.94f;
            float eMid = activeTheme.isLight ? 0.54f : 0.44f;
            D2D1_GRADIENT_STOP rimStops[5] = {
                {0.00f, D2D1::ColorF(0.55f, 0.92f, 1.00f, eHi)},
                {0.26f, D2D1::ColorF(1.00f, 1.00f, 1.00f, eHi)},
                {0.52f, D2D1::ColorF(0.88f, 0.94f, 1.00f, eMid)},
                {0.78f, D2D1::ColorF(0.82f, 0.68f, 1.00f, eMid)},
                {1.00f, D2D1::ColorF(1.00f, 0.78f, 0.48f, eHi * 0.92f)},
            };
            winrt::com_ptr<ID2D1GradientStopCollection> rimCols;
            if (SUCCEEDED(ctx->CreateGradientStopCollection(
                    rimStops, 5, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
                    rimCols.put())) &&
                rimCols) {
                winrt::com_ptr<ID2D1LinearGradientBrush> rimBrush;
                if (SUCCEEDED(ctx->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties({0.0f, 0.0f},
                                                            {tplW, tplH}),
                        rimCols.get(), rimBrush.put())) &&
                    rimBrush) {
                    strokeBezel(rimBrush.get(), 0.68f, 1.35f);
                }
            }
        }

        surfInterop->EndDraw();
    }

    void DrawShimmerLayer(const ModSettings& s) {
        if (!s.liquidGlass) {
            shimmerVisual.IsVisible(false);
            return;
        }
        shimmerVisual.IsVisible(true);
        float shimW = 140.0f;
        float shimH = curCardHDip;
        int pxW = std::max(1, static_cast<int>(std::round(shimW * scale)));
        int pxH = std::max(1, static_cast<int>(std::round(shimH * scale)));

        auto surfInterop =
            shimmerSurface.as<ICompositionDrawingSurfaceInterop>();
        surfInterop->Resize({pxW, pxH});
        shimmerVisual.Size({static_cast<float>(pxW), static_cast<float>(pxH)});

        POINT offset{};
        winrt::com_ptr<ID2D1DeviceContext> ctx;
        if (FAILED(surfInterop->BeginDraw(nullptr, IID_PPV_ARGS(ctx.put()),
                                          &offset))) {
            return;
        }
        ctx->SetDpi(96.0f, 96.0f);
        ctx->SetTransform(D2D1::Matrix3x2F(scale, 0.0f, 0.0f, scale,
                                           static_cast<float>(offset.x),
                                           static_cast<float>(offset.y)));
        ctx->Clear(D2D1_COLOR_F{0, 0, 0, 0});

        D2D1_GRADIENT_STOP stops[5] = {
            {0.00f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
            {0.28f, D2D1::ColorF(1.0f, 1.0f, 1.0f,
                                 activeTheme.isLight ? 0.10f : 0.07f)},
            {0.50f, D2D1::ColorF(1.0f, 1.0f, 1.0f,
                                 activeTheme.isLight ? 0.24f : 0.17f)},
            {0.72f, D2D1::ColorF(1.0f, 1.0f, 1.0f,
                                 activeTheme.isLight ? 0.10f : 0.07f)},
            {1.00f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
        };
        winrt::com_ptr<ID2D1GradientStopCollection> stopCol;
        if (SUCCEEDED(ctx->CreateGradientStopCollection(
                stops, 5, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
                stopCol.put())) &&
            stopCol) {
            winrt::com_ptr<ID2D1LinearGradientBrush> brush;
            if (SUCCEEDED(ctx->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(
                        {0.0f, 0.0f}, {shimW, shimH * 0.42f}),
                    stopCol.get(), brush.put())) &&
                brush) {
                ctx->FillRectangle({0.0f, 0.0f, shimW, shimH}, brush.get());
            }
        }
        surfInterop->EndDraw();
    }

    void DrawIconLayer(const NotificationItem& item) {
        auto surfInterop = iconSurface.as<ICompositionDrawingSurfaceInterop>();
        int sidePx = std::max(1, static_cast<int>(std::round(curIconSizePx)));
        surfInterop->Resize({sidePx, sidePx});
        iconVisual.Size(
            {static_cast<float>(sidePx), static_cast<float>(sidePx)});

        POINT offset{};
        winrt::com_ptr<ID2D1DeviceContext> ctx;
        if (FAILED(surfInterop->BeginDraw(nullptr, IID_PPV_ARGS(ctx.put()),
                                          &offset))) {
            return;
        }
        ctx->SetDpi(96.0f, 96.0f);
        ctx->SetTransform(D2D1::Matrix3x2F(scale, 0.0f, 0.0f, scale,
                                           static_cast<float>(offset.x),
                                           static_cast<float>(offset.y)));
        ctx->Clear(D2D1_COLOR_F{0, 0, 0, 0});

        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        ctx->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), brush.put());

        auto curS = GetSettingsCopy();
        D2D1_RECT_F tileRect{0.0f, 0.0f, curIconDip, curIconDip};
        Rgba tileBg = curS.ambientMode ? currentAmbientColor : activeTheme.accent;
        tileBg.a = curS.liquidGlass ? (activeTheme.isLight ? 0x18 : 0x1E)
                                    : (activeTheme.isLight ? 0x4E : 0x3E);
        brush->SetColor(ToD2DColor(tileBg));
        float tileR = curS.liquidGlass ? (curIconDip * 0.46f)
                                       : (curIconDip * 0.30f);
        ctx->FillRoundedRectangle(D2D1::RoundedRect(tileRect, tileR, tileR),
                                  brush.get());

        if (curS.liquidGlass) {
            winrt::com_ptr<ID2D1SolidColorBrush> innerShadow;
            ctx->CreateSolidColorBrush(
                D2D1::ColorF(0.01f, 0.02f, 0.06f,
                             activeTheme.isLight ? 0.16f : 0.34f),
                innerShadow.put());
            if (innerShadow) {
                ctx->DrawRoundedRectangle(
                    D2D1::RoundedRect(
                        {2.1f, 2.1f, curIconDip - 2.1f, curIconDip - 2.1f},
                        std::max(1.0f, tileR - 2.1f),
                        std::max(1.0f, tileR - 2.1f)),
                    innerShadow.get(), 1.5f);
            }

            D2D1_GRADIENT_STOP ringStops[5] = {
                {0.00f, D2D1::ColorF(1.00f, 1.00f, 1.00f,
                                     activeTheme.isLight ? 0.58f : 0.52f)},
                {0.25f, D2D1::ColorF(1.00f, 1.00f, 1.00f,
                                     activeTheme.isLight ? 0.36f : 0.30f)},
                {0.52f, D2D1::ColorF(1.00f, 1.00f, 1.00f, 0.10f)},
                {0.78f, D2D1::ColorF(1.00f, 1.00f, 1.00f, 0.16f)},
                {1.00f, D2D1::ColorF(1.00f, 1.00f, 1.00f,
                                     activeTheme.isLight ? 0.36f : 0.28f)},
            };
            winrt::com_ptr<ID2D1GradientStopCollection> rimCols;
            if (SUCCEEDED(ctx->CreateGradientStopCollection(
                    ringStops, 5, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
                    rimCols.put())) &&
                rimCols) {
                winrt::com_ptr<ID2D1LinearGradientBrush> tileRim;
                if (SUCCEEDED(ctx->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties(
                            {0.0f, 0.0f}, {curIconDip, curIconDip}),
                        rimCols.get(), tileRim.put())) &&
                    tileRim) {
                    ctx->DrawRoundedRectangle(
                        D2D1::RoundedRect(
                            {0.75f, 0.75f, curIconDip - 0.75f,
                             curIconDip - 0.75f},
                            std::max(1.0f, tileR - 0.5f),
                            std::max(1.0f, tileR - 0.5f)),
                        tileRim.get(), 1.55f);
                }
            }
        } else {
            D2D1_GRADIENT_STOP rimStops[3] = {
                {0.00f, D2D1::ColorF(1.0f, 1.0f, 1.0f,
                                     activeTheme.isLight ? 0.55f : 0.26f)},
                {0.50f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f)},
                {1.00f, D2D1::ColorF(1.0f, 1.0f, 1.0f,
                                     activeTheme.isLight ? 0.30f : 0.18f)},
            };
            winrt::com_ptr<ID2D1GradientStopCollection> rimCols;
            if (SUCCEEDED(ctx->CreateGradientStopCollection(
                    rimStops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
                    rimCols.put())) &&
                rimCols) {
                winrt::com_ptr<ID2D1LinearGradientBrush> tileRim;
                if (SUCCEEDED(ctx->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties(
                            {0.0f, 0.0f}, {curIconDip, curIconDip}),
                        rimCols.get(), tileRim.put())) &&
                    tileRim) {
                    ctx->DrawRoundedRectangle(
                        D2D1::RoundedRect(
                            {0.6f, 0.6f, curIconDip - 0.6f, curIconDip - 0.6f},
                            tileR, tileR),
                        tileRim.get(), 1.0f);
                }
            }
        }

        IDWriteTextFormat* activeIconFmt =
            (curMinimal && slimIconFmt) ? slimIconFmt.get() : iconFmt.get();

        if (!item.iconPixels.empty() && item.iconW > 0 && item.iconH > 0) {
            D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED));
            winrt::com_ptr<ID2D1Bitmap1> bmp;
            if (SUCCEEDED(ctx->CreateBitmap(
                    D2D1::SizeU(static_cast<UINT32>(item.iconW),
                                static_cast<UINT32>(item.iconH)),
                    item.iconPixels.data(),
                    static_cast<UINT32>(item.iconW * 4), props, bmp.put())) &&
                bmp) {
                float pad = curIconDip * 0.15f;
                D2D1_RECT_F iconRect{pad, pad, curIconDip - pad,
                                     curIconDip - pad};
                winrt::com_ptr<ID2D1RoundedRectangleGeometry> clipGeo;
                if (SUCCEEDED(d2dFactory->CreateRoundedRectangleGeometry(
                        D2D1::RoundedRect(iconRect, tileR * 0.65f,
                                          tileR * 0.65f),
                        clipGeo.put())) &&
                    clipGeo) {
                    ctx->PushLayer(
                        D2D1::LayerParameters(D2D1::InfiniteRect(),
                                              clipGeo.get()),
                        nullptr);
                    ctx->DrawBitmap(bmp.get(), iconRect, 1.0f,
                                    D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
                    ctx->PopLayer();
                } else {
                    ctx->DrawBitmap(bmp.get(), iconRect, 1.0f,
                                    D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
                }
            }
        } else if (activeIconFmt) {
            Rgba glyphCol = activeTheme.accent;
            if (activeTheme.isLight) {
                // Darken bright cyan slightly on light mode for crisp contrast.
                glyphCol.r = static_cast<uint8_t>(glyphCol.r * 0.55f);
                glyphCol.g = static_cast<uint8_t>(glyphCol.g * 0.55f);
                glyphCol.b = static_cast<uint8_t>(glyphCol.b * 0.65f);
            }
            brush->SetColor(ToD2DColor(glyphCol));
            const wchar_t bellGlyph[] = L"\uEA8F";
            ctx->DrawTextW(bellGlyph, 1, activeIconFmt, tileRect, brush.get());
        }

        surfInterop->EndDraw();
    }

    void DrawTextLayer(const NotificationItem& item, const ModSettings& s) {
        (void)s;
        float textLeftDip = curMinimal ? 36.0f : 64.0f;
        float textRightReserveDip = curMinimal ? 14.0f : 18.0f;
        float textAreaDipW =
            std::max(40.0f, curCardWDip - textLeftDip - textRightReserveDip);
        int pxW =
            std::max(1, static_cast<int>(std::round(textAreaDipW * scale)));
        int pxH = std::max(1, static_cast<int>(std::round(curTotalH)));

        auto surfInterop = textSurface.as<ICompositionDrawingSurfaceInterop>();
        surfInterop->Resize({pxW, pxH});
        textVisual.Size({static_cast<float>(pxW), static_cast<float>(pxH)});

        POINT offset{};
        winrt::com_ptr<ID2D1DeviceContext> ctx;
        if (FAILED(surfInterop->BeginDraw(nullptr, IID_PPV_ARGS(ctx.put()),
                                          &offset))) {
            return;
        }
        ctx->SetDpi(96.0f, 96.0f);
        ctx->SetTransform(D2D1::Matrix3x2F(scale, 0.0f, 0.0f, scale,
                                           static_cast<float>(offset.x),
                                           static_cast<float>(offset.y)));
        ctx->Clear(D2D1_COLOR_F{0, 0, 0, 0});

        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        ctx->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), brush.put());

        bool isExpandedMulti =
            !curMinimal && s.expandLongMessages &&
            (curCardHDip > static_cast<float>(s.heightDip) + 4.0f) &&
            static_cast<bool>(subWrapFmt);
        std::wstring subtitle = BuildSubtitleText(item, isExpandedMulti);

        float textW = std::max(20.0f, textAreaDipW - 6.0f);
        if (curMinimal) {
            std::wstring single = item.title;
            size_t titleLen = single.size();
            if (!subtitle.empty()) {
                single += L" \u00B7 " + subtitle;
            }
            winrt::com_ptr<IDWriteTextLayout> layout;
            if (subFmt &&
                SUCCEEDED(dwrite->CreateTextLayout(
                    single.c_str(), static_cast<UINT32>(single.size()),
                    subFmt.get(), textW, curCardHDip, layout.put())) &&
                layout) {
                DWRITE_TEXT_RANGE titleRange{0, static_cast<UINT32>(titleLen)};
                layout->SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD, titleRange);
                brush->SetColor(ToD2DColor(activeTheme.text));
                layout->SetDrawingEffect(brush.get(), titleRange);
                if (single.size() > titleLen) {
                    DWRITE_TEXT_RANGE subRange{
                        static_cast<UINT32>(titleLen),
                        static_cast<UINT32>(single.size() - titleLen)};
                    winrt::com_ptr<ID2D1SolidColorBrush> subBrush;
                    ctx->CreateSolidColorBrush(ToD2DColor(activeTheme.subtext),
                                               subBrush.put());
                    if (subBrush) {
                        layout->SetDrawingEffect(subBrush.get(), subRange);
                    }
                }
                ctx->DrawTextLayout({0.0f, 0.0f}, layout.get(), brush.get(),
                                    D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT |
                                        D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        } else {
            float titleTop =
                isExpandedMulti ? 11.0f : (curCardHDip - 38.0f) * 0.5f;
            D2D1_COLOR_F lgShadowCol =
                activeTheme.isLight
                    ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.42f)
                    : D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.58f);
            if (titleFmt) {
                D2D1_RECT_F rTitle{0.0f, titleTop, textW, titleTop + 20.0f};
                if (s.liquidGlass) {
                    brush->SetColor(lgShadowCol);
                    D2D1_RECT_F rShadow = rTitle;
                    rShadow.top += 0.8f;
                    rShadow.bottom += 0.8f;
                    ctx->DrawTextW(item.title.c_str(),
                                   static_cast<UINT32>(item.title.size()),
                                   titleFmt.get(), rShadow, brush.get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
                brush->SetColor(ToD2DColor(activeTheme.text));
                ctx->DrawTextW(item.title.c_str(),
                               static_cast<UINT32>(item.title.size()),
                               titleFmt.get(), rTitle, brush.get(),
                               D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT |
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
            IDWriteTextFormat* activeSubFmt =
                isExpandedMulti ? subWrapFmt.get() : subFmt.get();
            if (activeSubFmt && !subtitle.empty()) {
                D2D1_RECT_F rSub =
                    isExpandedMulti
                        ? D2D1_RECT_F{0.0f, titleTop + 21.0f, textW,
                                      std::max(titleTop + 39.0f,
                                               curCardHDip - 10.0f)}
                        : D2D1_RECT_F{0.0f, titleTop + 20.0f, textW,
                                      titleTop + 38.0f};
                if (s.liquidGlass) {
                    D2D1_COLOR_F subShadow = lgShadowCol;
                    subShadow.a *= 0.82f;
                    brush->SetColor(subShadow);
                    D2D1_RECT_F rShadow = rSub;
                    rShadow.top += 0.8f;
                    rShadow.bottom += 0.8f;
                    ctx->DrawTextW(subtitle.c_str(),
                                   static_cast<UINT32>(subtitle.size()),
                                   activeSubFmt, rShadow, brush.get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
                brush->SetColor(ToD2DColor(activeTheme.subtext));
                ctx->DrawTextW(subtitle.c_str(),
                               static_cast<UINT32>(subtitle.size()),
                               activeSubFmt, rSub, brush.get(),
                               D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT |
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }

        surfInterop->EndDraw();
    }

    static constexpr float CLOSE_AMBIENT_PAD_DIP = 8.0f;

    void DrawCloseLayer(bool hover) {
        float surfDip = curCloseDip + 2.0f * CLOSE_AMBIENT_PAD_DIP;
        int sidePx = std::max(1, static_cast<int>(std::round(surfDip * scale)));
        auto surfInterop = closeSurface.as<ICompositionDrawingSurfaceInterop>();
        surfInterop->Resize({sidePx, sidePx});
        closeVisual.Size(
            {static_cast<float>(sidePx), static_cast<float>(sidePx)});

        POINT offset{};
        winrt::com_ptr<ID2D1DeviceContext> ctx;
        if (FAILED(surfInterop->BeginDraw(nullptr, IID_PPV_ARGS(ctx.put()),
                                          &offset))) {
            return;
        }
        ctx->SetDpi(96.0f, 96.0f);
        ctx->SetTransform(D2D1::Matrix3x2F(scale, 0.0f, 0.0f, scale,
                                           static_cast<float>(offset.x),
                                           static_cast<float>(offset.y)));
        ctx->Clear(D2D1_COLOR_F{0, 0, 0, 0});

        float center = surfDip * 0.5f;
        if (hover) {
            float rad = surfDip * 0.48f;
            float peakA = activeTheme.isLight ? 0.44f : 0.54f;
            float midA = activeTheme.isLight ? 0.22f : 0.28f;
            float outerA = activeTheme.isLight ? 0.07f : 0.09f;
            D2D1_GRADIENT_STOP stops[4] = {
                {0.00f, D2D1::ColorF(0.98f, 0.24f, 0.28f, peakA)},
                {0.38f, D2D1::ColorF(0.94f, 0.17f, 0.22f, midA)},
                {0.72f, D2D1::ColorF(0.88f, 0.13f, 0.18f, outerA)},
                {1.00f, D2D1::ColorF(0.88f, 0.13f, 0.18f, 0.0f)},
            };
            winrt::com_ptr<ID2D1GradientStopCollection> stopCol;
            if (SUCCEEDED(ctx->CreateGradientStopCollection(
                    stops, 4, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
                    stopCol.put())) &&
                stopCol) {
                D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES props{};
                props.center = D2D1::Point2F(center, center);
                props.radiusX = rad;
                props.radiusY = rad;
                winrt::com_ptr<ID2D1RadialGradientBrush> radBrush;
                if (SUCCEEDED(ctx->CreateRadialGradientBrush(
                        props, stopCol.get(), radBrush.put())) &&
                    radBrush) {
                    ctx->FillEllipse(
                        D2D1::Ellipse({center, center}, rad, rad),
                        radBrush.get());
                }
            }
        }

        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        ctx->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), brush.put());
        IDWriteTextFormat* activeCloseFmt =
            (curMinimal && slimCloseFmt) ? slimCloseFmt.get() : closeFmt.get();
        if (activeCloseFmt && brush) {
            Rgba fg = activeTheme.text;
            if (hover) {
                fg = activeTheme.isLight ? Rgba{0x7F, 0x12, 0x18, 0xF2}
                                         : Rgba{0xFF, 0xFF, 0xFF, 0xFA};
            } else {
                fg.a = 0xB8;
            }
            brush->SetColor(ToD2DColor(fg));
            const wchar_t closeGlyph[] = L"\uE711";
            D2D1_RECT_F glyphRect{
                CLOSE_AMBIENT_PAD_DIP, CLOSE_AMBIENT_PAD_DIP,
                CLOSE_AMBIENT_PAD_DIP + curCloseDip,
                CLOSE_AMBIENT_PAD_DIP + curCloseDip};
            ctx->DrawTextW(closeGlyph, 1, activeCloseFmt, glyphRect,
                           brush.get());
        }
        surfInterop->EndDraw();
    }

    wuc::Vector2KeyFrameAnimation AtOnce2(wfn::float2 v) {
        auto a = compositor.CreateVector2KeyFrameAnimation();
        a.InsertKeyFrame(0.0f, v);
        a.InsertKeyFrame(1.0f, v);
        a.Duration(wf::TimeSpan{10000});
        return a;
    }

    wuc::Vector3KeyFrameAnimation AtOnce3(wfn::float3 v) {
        auto a = compositor.CreateVector3KeyFrameAnimation();
        a.InsertKeyFrame(0.0f, v);
        a.InsertKeyFrame(1.0f, v);
        a.Duration(wf::TimeSpan{10000});
        return a;
    }

    wuc::SpringVector2NaturalMotionAnimation Spring2(wfn::float2 to,
                                                     int64_t period100ns,
                                                     float damping = SPRING_DAMPING) {
        auto a = compositor.CreateSpringVector2Animation();
        a.FinalValue(to);
        a.DampingRatio(damping);
        a.Period(wf::TimeSpan{period100ns});
        return a;
    }

    wuc::SpringVector3NaturalMotionAnimation Spring3(wfn::float3 to,
                                                     int64_t period100ns,
                                                     float damping = SPRING_DAMPING) {
        auto a = compositor.CreateSpringVector3Animation();
        a.FinalValue(to);
        a.DampingRatio(damping);
        a.Period(wf::TimeSpan{period100ns});
        return a;
    }

    wuc::ScalarKeyFrameAnimation Fade(float to,
                                      int64_t ms,
                                      int64_t delayMs = 0) {
        auto a = compositor.CreateScalarKeyFrameAnimation();
        a.InsertKeyFrame(1.0f, to);
        a.Duration(wf::TimeSpan{ms * 10000});
        if (delayMs > 0) a.DelayTime(wf::TimeSpan{delayMs * 10000});
        return a;
    }

    void StartShimmerSweep(const ModSettings& s) {
        if (!s.liquidGlass || !shimmerVisual) return;
        float shimW = 140.0f * scale;
        float startX = curShPx - shimW;
        float endX = curTotalW - curShPx + 20.0f * scale;

        shimmerVisual.StopAnimation(L"Offset");
        shimmerVisual.StopAnimation(L"Opacity");
        shimmerVisual.Offset({startX, 0.0f, 0.0f});
        shimmerVisual.Opacity(1.0f);

        auto ease = compositor.CreateCubicBezierEasingFunction(
            {0.22f, 1.0f}, {0.36f, 1.0f});
        auto moveAnim = compositor.CreateVector3KeyFrameAnimation();
        moveAnim.InsertKeyFrame(0.0f, {startX, 0.0f, 0.0f});
        moveAnim.InsertKeyFrame(1.0f, {endX, 0.0f, 0.0f}, ease);
        moveAnim.Duration(wf::TimeSpan{820 * 10000});
        moveAnim.DelayTime(wf::TimeSpan{80 * 10000});
        shimmerVisual.StartAnimation(L"Offset", moveAnim);

        auto opAnim = compositor.CreateScalarKeyFrameAnimation();
        opAnim.InsertKeyFrame(0.0f, 0.0f);
        opAnim.InsertKeyFrame(0.25f, 1.0f);
        opAnim.InsertKeyFrame(0.85f, 0.70f);
        opAnim.InsertKeyFrame(1.0f, 0.0f);
        opAnim.Duration(wf::TimeSpan{820 * 10000});
        opAnim.DelayTime(wf::TimeSpan{80 * 10000});
        shimmerVisual.StartAnimation(L"Opacity", opAnim);
    }

    void StopAllNotchAnimations() {
        island.StopAnimation(L"Size");
        island.StopAnimation(L"Offset");
        islandGeo.StopAnimation(L"Size");
        islandGeo.StopAnimation(L"Offset");
        islandGeo.StopAnimation(L"CornerRadius");
        root.StopAnimation(L"Opacity");
        root.StopAnimation(L"Scale");
        iconVisual.StopAnimation(L"Offset");
        iconVisual.StopAnimation(L"Opacity");
        iconVisual.StopAnimation(L"Scale");
        textVisual.StopAnimation(L"Opacity");
        textVisual.StopAnimation(L"Offset");
        closeVisual.StopAnimation(L"Opacity");
        if (shimmerVisual) {
            shimmerVisual.StopAnimation(L"Offset");
            shimmerVisual.StopAnimation(L"Opacity");
            shimmerVisual.Opacity(0.0f);
        }
    }

    // Note: never use SetWindowRgn because 1-bit HRGN clipping creates
    // jagged edges; instead we toggle WS_EX_TRANSPARENT dynamically against
    // IsPointInVisibleNotch so Composition keeps 100% smooth anti-aliasing.
    void UpdateTransparentHitState(bool allowInput) {
        LONG ex = GetWindowLongW(hwnd, GWL_EXSTYLE);
        bool isTrans = (ex & WS_EX_TRANSPARENT) != 0;
        if (allowInput && isTrans) {
            SetWindowLongW(hwnd, GWL_EXSTYLE, ex & ~WS_EX_TRANSPARENT);
        } else if (!allowInput && !isTrans) {
            SetWindowLongW(hwnd, GWL_EXSTYLE, ex | WS_EX_TRANSPARENT);
        }
    }

    void PollCursorHitState() {
        if (phase != Phase::Expanded && phase != Phase::IosIconIn) {
            KillTimer(hwnd, TIMER_CURSOR_POLL);
            UpdateTransparentHitState(false);
            return;
        }
        POINT pt{};
        if (!GetCursorPos(&pt)) return;
        ScreenToClient(hwnd, &pt);
        bool inside = IsPointInVisibleNotch(pt.x, pt.y);
        UpdateTransparentHitState(inside);
        if (inside) {
            OnMouseMove(pt.x, pt.y);
        } else if (hovered) {
            OnMouseLeave();
        }
    }

    bool IsPointInVisibleNotch(int x, int y) const {
        float pad = 2.0f * scale;
        float left = 0.0f, top = curTopY - pad, right = 0.0f, bottom = 0.0f,
              r = 0.0f;
        if (phase == Phase::Expanded) {
            left = curMarginX + curShPx - pad;
            right = curMarginX + curTotalW - curShPx + pad;
            bottom = curTopY + curTotalH + pad;
            r = curRadiusPx;
        } else if (phase == Phase::IosIconIn) {
            left = curMarginX + (curTotalW - curPillW) * 0.5f + curShPx - pad;
            right = left + (curPillW - 2.0f * curShPx) + 2.0f * pad;
            bottom = curTopY + curPillH + pad;
            r = curPillH * 0.5f;
        } else {
            return false;
        }

        float fx = static_cast<float>(x);
        float fy = static_cast<float>(y);
        if (fx < left || fx >= right || fy < top || fy >= bottom) return false;

        if (r > 0.5f) {
            if (fx < left + r && fy >= bottom - r) {
                float dx = (left + r) - fx;
                float dy = fy - (bottom - r);
                if (dx * dx + dy * dy > r * r) return false;
            } else if (fx >= right - r && fy >= bottom - r) {
                float dx = fx - (right - r);
                float dy = fy - (bottom - r);
                if (dx * dx + dy * dy > r * r) return false;
            } else if (curFloating && fx < left + r && fy < top + r) {
                float dx = (left + r) - fx;
                float dy = (top + r) - fy;
                if (dx * dx + dy * dy > r * r) return false;
            } else if (curFloating && fx >= right - r && fy < top + r) {
                float dx = fx - (right - r);
                float dy = (top + r) - fy;
                if (dx * dx + dy * dy > r * r) return false;
            }
        }
        return true;
    }

    void MakeWindowInteractive(bool interactive) {
        if (interactive) {
            SetWindowPos(hwnd, HWND_TOPMOST, frameRect.left, frameRect.top,
                         frameRect.right - frameRect.left,
                         frameRect.bottom - frameRect.top,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_FRAMECHANGED);
            SetTimer(hwnd, TIMER_CURSOR_POLL, 35, nullptr);
            PollCursorHitState();
        } else {
            KillTimer(hwnd, TIMER_CURSOR_POLL);
            UpdateTransparentHitState(false);
        }
    }

    void ShowNotification(const NotificationItem& item) {
        try {
            currentItem = item;
            bool wasHidden =
                (phase == Phase::Hidden || phase == Phase::ClosingOut);
            KillTimer(hwnd, TIMER_SETTLE_FALLBACK);
            KillTimer(hwnd, TIMER_MORPH_EXPAND);
            KillTimer(hwnd, TIMER_MORPH_HIDE);
            KillTimer(hwnd, TIMER_EXPIRE);

            auto s = GetSettingsCopy();
            UpdateMarkerWindowState();
            ApplyTheme();
            ComputeMetricsAndPlacement(s);
            UpdateShoulders(curShPx);

            currentAmbientColor = ExtractAmbientColor(item);
            DrawAmbientLayer(s);
            DrawGlassRimLayer(s);
            DrawShimmerLayer(s);
            DrawIconLayer(item);
            DrawTextLayer(item, s);
            closeBtnHovered = false;
            closeVisual.IsVisible(false);
            closeVisual.Opacity(0.0f);
            iconVisual.CenterPoint(
                {curIconSizePx * 0.5f, curIconSizePx * 0.5f, 0.0f});

            float closeX = curTotalW - curShPx - curCloseRightPx;
            float closeSize = curCloseDip * scale;
            bool isTallCard =
                !curMinimal &&
                (curCardHDip > static_cast<float>(s.heightDip) + 4.0f);
            float baseCardPx = static_cast<float>(s.heightDip) * scale;
            float closeY = isTallCard ? ((baseCardPx - closeSize) * 0.5f)
                                      : ((curTotalH - closeSize) * 0.5f);
            float ambPadPx = CLOSE_AMBIENT_PAD_DIP * scale;
            closeVisual.Offset({closeX - ambPadPx, closeY - ambPadPx, 0.0f});
            closeBtnDipRect = {
                static_cast<LONG>(
                    std::round(curMarginX + closeX - 5.0f * scale)),
                static_cast<LONG>(std::round(curTopY + closeY - 5.0f * scale)),
                static_cast<LONG>(
                    std::round(curMarginX + closeX + closeSize + 5.0f * scale)),
                static_cast<LONG>(std::round(curTopY + closeY + closeSize +
                                             5.0f * scale))};

            root.CenterPoint(
                {curMarginX + curTotalW * 0.5f, curTopY, 0.0f});

            if (s.animationStyle == AnimationStyle::IosDynamicIsland &&
                wasHidden) {
                phase = Phase::IosIconIn;
                float pillOffX = curMarginX + (curTotalW - curPillW) * 0.5f;
                float pillR = curPillH * 0.5f;
                float iconCenterX = (curPillW - curIconSizePx) * 0.5f;
                float iconCenterY = (curPillH - curIconSizePx) * 0.5f;

                // Keep full pill height & center X from start to end so the
                // icon drops smoothly without clipping or horizontal drift.
                float startW = curPillW;
                float startOffX = pillOffX;
                float startH = curPillH;
                float startY = -curPillH - 8.0f * scale;
                float startR = pillR;

                StopAllNotchAnimations();

                island.Size({startW, startH});
                island.Offset({startOffX, startY, 0.0f});
                islandGeo.Size(ClipSize(startW, startH, curShPx, startR));
                islandGeo.Offset(ClipOffset(curShPx, startR));
                islandGeo.CornerRadius({startR, startR});
                root.Opacity(0.0f);
                root.Scale({0.76f, 0.76f, 1.0f});

                iconVisual.Offset({iconCenterX, iconCenterY, 0.0f});
                iconVisual.Scale({1.0f, 1.0f, 1.0f});
                iconVisual.Opacity(1.0f);
                textVisual.Offset(
                    {curShPx + curTextLeftPx + 10.0f * scale, 0.0f, 0.0f});
                textVisual.Opacity(0.0f);
                closeVisual.Opacity(0.0f);

                island.StartAnimation(L"Size", AtOnce2({startW, startH}));
                island.StartAnimation(L"Offset",
                                      AtOnce3({startOffX, startY, 0.0f}));
                islandGeo.StartAnimation(
                    L"Size",
                    AtOnce2(ClipSize(startW, startH, curShPx, startR)));
                islandGeo.StartAnimation(
                    L"Offset", AtOnce2(ClipOffset(curShPx, startR)));
                islandGeo.StartAnimation(L"CornerRadius",
                                         AtOnce2({startR, startR}));
                root.StartAnimation(L"Scale", AtOnce3({0.78f, 0.78f, 1.0f}));
                iconVisual.StartAnimation(
                    L"Offset", AtOnce3({iconCenterX, iconCenterY, 0.0f}));
                iconVisual.StartAnimation(L"Scale",
                                          AtOnce3({1.0f, 1.0f, 1.0f}));

                MakeWindowInteractive(true);

                // Stage 1: compact rounded icon pill drops straight to curTopY
                float dropDamp =
                    s.liquidGlass ? SPRING_DAMPING_LIQUID_DROP : SPRING_DAMPING;
                island.StartAnimation(
                    L"Size",
                    Spring2({curPillW, curPillH}, SPRING_PERIOD_ICON_100NS,
                            dropDamp));
                island.StartAnimation(
                    L"Offset",
                    Spring3({pillOffX, curTopY, 0.0f},
                            SPRING_PERIOD_ICON_100NS, dropDamp));
                islandGeo.StartAnimation(
                    L"Size",
                    Spring2(ClipSize(curPillW, curPillH, curShPx, pillR),
                            SPRING_PERIOD_ICON_100NS, dropDamp));
                islandGeo.StartAnimation(
                    L"Offset",
                    Spring2(ClipOffset(curShPx, pillR),
                            SPRING_PERIOD_ICON_100NS, dropDamp));
                islandGeo.StartAnimation(
                    L"CornerRadius",
                    Spring2({pillR, pillR}, SPRING_PERIOD_ICON_100NS, dropDamp));
                root.StartAnimation(
                    L"Scale",
                    Spring3({1.0f, 1.0f, 1.0f}, SPRING_PERIOD_ICON_100NS,
                            dropDamp));
                root.StartAnimation(L"Opacity", Fade(1.0f, 220));

                if (s.liquidGlass && activeTheme.useGlass) {
                    BeginGlassMorph(curPillW, curPillH, pillR,
                                    curPillW, curPillH, pillR, 1.0f);
                    RenderLiquidGlassBackdrop();
                    liquidTimerIntervalMs = 16;
                    SetTimer(hwnd, TIMER_LIQUID_REFRACT, 16, nullptr);
                }
                PlayCustomSoundForItem(item);
                SetTimer(hwnd, TIMER_MORPH_EXPAND, 360, nullptr);
            } else {
                if (wasHidden) {
                    // Symmetric macOS Drop entry: full card proportions scaled
                    // cleanly from top-center (no pancake crush or shoulder glitch).
                    float startY =
                        curFloating ? (-curTotalH * 0.85f - 8.0f * scale)
                                    : (-curTotalH * 0.90f);
                    float iconX = curShPx + curIconPadPx;
                    float iconY = isTallCard
                                      ? ((baseCardPx - curIconSizePx) * 0.5f)
                                      : ((curTotalH - curIconSizePx) * 0.5f);

                    StopAllNotchAnimations();

                    island.Size({curTotalW, curTotalH});
                    island.Offset({curMarginX, startY, 0.0f});
                    islandGeo.Size(
                        ClipSize(curTotalW, curTotalH, curShPx, curRadiusPx));
                    islandGeo.Offset(ClipOffset(curShPx, curRadiusPx));
                    islandGeo.CornerRadius({curRadiusPx, curRadiusPx});
                    root.Opacity(0.0f);
                    root.Scale({0.88f, 0.84f, 1.0f});
                    iconVisual.Offset({iconX, iconY, 0.0f});
                    iconVisual.Opacity(0.0f);
                    textVisual.Opacity(0.0f);

                    island.StartAnimation(L"Size",
                                          AtOnce2({curTotalW, curTotalH}));
                    island.StartAnimation(
                        L"Offset", AtOnce3({curMarginX, startY, 0.0f}));
                    islandGeo.StartAnimation(
                        L"Size",
                        AtOnce2(ClipSize(curTotalW, curTotalH, curShPx,
                                         curRadiusPx)));
                    islandGeo.StartAnimation(
                        L"Offset", AtOnce2(ClipOffset(curShPx, curRadiusPx)));
                    islandGeo.StartAnimation(
                        L"CornerRadius",
                        AtOnce2({curRadiusPx, curRadiusPx}));
                    root.StartAnimation(L"Scale",
                                        AtOnce3({0.88f, 0.84f, 1.0f}));
                    iconVisual.StartAnimation(
                        L"Offset", AtOnce3({iconX, iconY, 0.0f}));

                    MakeWindowInteractive(true);
                }

                ExpandToFullCard(wasHidden);
                PlayCustomSoundForItem(item);
            }
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"ShowNotification WinRT error 0x%08X: %s",
                   static_cast<unsigned>(e.code().value),
                   e.message().c_str());
        }
    }

    void ExpandToFullCard(bool fromHiddenOrPill) {
        KillTimer(hwnd, TIMER_MORPH_EXPAND);
        phase = Phase::Expanded;
        auto s = GetSettingsCopy();

        float iconX = curShPx + curIconPadPx;
        bool isTallCard =
            !curMinimal &&
            (curCardHDip > static_cast<float>(s.heightDip) + 4.0f);
        float iconY =
            isTallCard
                ? ((static_cast<float>(s.heightDip) * scale - curIconSizePx) *
                   0.5f)
                : ((curTotalH - curIconSizePx) * 0.5f);
        float textX = curShPx + curTextLeftPx;

        if (!fromHiddenOrPill) {
            textVisual.Opacity(0.0f);
            textVisual.Offset({textX + 12.0f * scale, 0.0f, 0.0f});
        } else {
            textVisual.Offset({textX + 14.0f * scale, 0.0f, 0.0f});
        }

        float expDamp =
            s.liquidGlass ? SPRING_DAMPING_LIQUID_EXPAND : SPRING_DAMPING;
        float iconPopDamp =
            s.liquidGlass ? SPRING_DAMPING_ICON_POP : SPRING_DAMPING;
        if (s.liquidGlass && fromHiddenOrPill) {
            iconVisual.Scale({0.84f, 0.84f, 1.0f});
        }

        island.StartAnimation(
            L"Size",
            Spring2({curTotalW, curTotalH}, SPRING_PERIOD_EXPAND_100NS,
                    expDamp));
        island.StartAnimation(
            L"Offset",
            Spring3({curMarginX, curTopY, 0.0f}, SPRING_PERIOD_EXPAND_100NS,
                    expDamp));
        islandGeo.StartAnimation(
            L"Size",
            Spring2(ClipSize(curTotalW, curTotalH, curShPx, curRadiusPx),
                    SPRING_PERIOD_EXPAND_100NS, expDamp));
        islandGeo.StartAnimation(
            L"Offset",
            Spring2(ClipOffset(curShPx, curRadiusPx),
                    SPRING_PERIOD_EXPAND_100NS, expDamp));
        islandGeo.StartAnimation(
            L"CornerRadius",
            Spring2({curRadiusPx, curRadiusPx}, SPRING_PERIOD_EXPAND_100NS,
                    expDamp));

        iconVisual.StartAnimation(
            L"Offset",
            Spring3({iconX, iconY, 0.0f}, SPRING_PERIOD_EXPAND_100NS, expDamp));
        iconVisual.StartAnimation(L"Opacity", Fade(1.0f, 160));
        iconVisual.StartAnimation(
            L"Scale",
            Spring3({1.0f, 1.0f, 1.0f}, SPRING_PERIOD_EXPAND_100NS,
                    iconPopDamp));

        textVisual.StartAnimation(
            L"Offset",
            Spring3({textX, 0.0f, 0.0f}, SPRING_PERIOD_EXPAND_100NS, expDamp));
        textVisual.StartAnimation(
            L"Opacity", Fade(1.0f, 220, fromHiddenOrPill ? 55 : 0));

        root.StartAnimation(
            L"Scale",
            Spring3({1.0f, 1.0f, 1.0f}, SPRING_PERIOD_EXPAND_100NS, expDamp));
        root.StartAnimation(L"Opacity", Fade(1.0f, 200));
        closeVisual.IsVisible(false);
        StartShimmerSweep(s);
        if (s.liquidGlass && activeTheme.useGlass) {
            if (fromHiddenOrPill) {
                if (s.animationStyle == AnimationStyle::MacSmoothDrop) {
                    BeginGlassMorph(curTotalW, curTotalH, curRadiusPx,
                                    curTotalW, curTotalH, curRadiusPx, 1.0f);
                } else {
                    BeginGlassMorph(curPillW, curPillH, curPillH * 0.5f,
                                    curTotalW, curTotalH, curRadiusPx, 340.0f);
                }
            } else {
                BeginGlassMorph(curTotalW, curTotalH, curRadiusPx,
                                curTotalW, curTotalH, curRadiusPx, 1.0f);
            }
            RenderLiquidGlassBackdrop();
            liquidTimerIntervalMs = 16;
            SetTimer(hwnd, TIMER_LIQUID_REFRACT, 16, nullptr);
        }

        remainingMsOnPause = static_cast<uint64_t>(s.durationMs);
        expireAtTick = GetTickCount64() + remainingMsOnPause;
        if (!(hovered && s.pauseOnHover)) {
            SetTimer(hwnd, TIMER_EXPIRE, static_cast<UINT>(s.durationMs),
                     nullptr);
        } else {
            KillTimer(hwnd, TIMER_EXPIRE);
        }
        SetTimer(hwnd, TIMER_CURSOR_POLL, 35, nullptr);
        PollCursorHitState();

    }

    void StartRetract() {
        if (phase == Phase::Hidden || phase == Phase::ClosingOut ||
            phase == Phase::IosRetractToIcon) {
            return;
        }
        hovered = false;
        KillTimer(hwnd, TIMER_EXPIRE);
        KillTimer(hwnd, TIMER_MORPH_EXPAND);
        MakeWindowInteractive(false);

        auto s = GetSettingsCopy();
        if (s.animationStyle == AnimationStyle::IosDynamicIsland &&
            phase == Phase::Expanded) {
            // Stage 1 of iOS retract: use the exact same calm spring as
            // ExpandToFullCard so open and close speeds match, then lift up
            // right as the circle settles (~380ms, matching opening's 360ms).
            phase = Phase::IosRetractToIcon;
            float pillOffX = curMarginX + (curTotalW - curPillW) * 0.5f;
            float pillR = curPillH * 0.5f;
            float iconCenterX = (curPillW - curIconSizePx) * 0.5f;
            float iconCenterY = (curPillH - curIconSizePx) * 0.5f;

            closeVisual.StartAnimation(L"Opacity", Fade(0.0f, 120));
            textVisual.StartAnimation(L"Opacity", Fade(0.0f, 150));
            island.StartAnimation(
                L"Size",
                Spring2({curPillW, curPillH}, SPRING_PERIOD_RETRACT_100NS,
                        SPRING_DAMPING_RETRACT));
            island.StartAnimation(
                L"Offset",
                Spring3({pillOffX, curTopY, 0.0f}, SPRING_PERIOD_RETRACT_100NS,
                        SPRING_DAMPING_RETRACT));
            islandGeo.StartAnimation(
                L"Size",
                Spring2(ClipSize(curPillW, curPillH, curShPx, pillR),
                        SPRING_PERIOD_RETRACT_100NS, SPRING_DAMPING_RETRACT));
            islandGeo.StartAnimation(
                L"Offset",
                Spring2(ClipOffset(curShPx, pillR),
                        SPRING_PERIOD_RETRACT_100NS, SPRING_DAMPING_RETRACT));
            islandGeo.StartAnimation(
                L"CornerRadius",
                Spring2({pillR, pillR}, SPRING_PERIOD_RETRACT_100NS,
                        SPRING_DAMPING_RETRACT));
            iconVisual.StartAnimation(
                L"Offset", Spring3({iconCenterX, iconCenterY, 0.0f},
                                   SPRING_PERIOD_RETRACT_100NS,
                                   SPRING_DAMPING_RETRACT));
            root.StartAnimation(
                L"Scale", Spring3({1.0f, 1.0f, 1.0f},
                                  SPRING_PERIOD_RETRACT_100NS,
                                  SPRING_DAMPING_RETRACT));

            if (s.liquidGlass && activeTheme.useGlass) {
                BeginGlassMorph(curTotalW, curTotalH, curRadiusPx,
                                curPillW, curPillH, pillR, 330.0f);
            }
            SetTimer(hwnd, TIMER_MORPH_HIDE, 430, nullptr);
        } else {
            CompleteRetractUpward();
        }
    }

    void CompleteRetractUpward() {
        KillTimer(hwnd, TIMER_MORPH_HIDE);
        if (phase == Phase::Hidden || phase == Phase::ClosingOut) return;
        bool alreadyCircle = (phase == Phase::IosRetractToIcon);
        auto s = GetSettingsCopy();
        bool isMacDrop = (s.animationStyle == AnimationStyle::MacSmoothDrop);
        phase = Phase::ClosingOut;

        if (isMacDrop) {
            // Exact 1:1 reverse mirror of MacSmoothDrop entry:
            // GPU-composited upward glide + gentle top-center scale + smooth fade
            // (zero oval squish, zero pancake crush, zero shoulder/glass desync).
            float endY =
                curFloating ? (-curTotalH * 0.85f - 8.0f * scale)
                            : (-curTotalH * 0.90f);

            if (s.liquidGlass && activeTheme.useGlass) {
                BeginGlassMorph(curTotalW, curTotalH, curRadiusPx,
                                curTotalW, curTotalH, curRadiusPx, 1.0f);
            }

            auto batch = compositor.CreateScopedBatch(
                wuc::CompositionBatchTypes::Animation);
            closeVisual.StartAnimation(L"Opacity", Fade(0.0f, 90));
            textVisual.StartAnimation(L"Opacity", Fade(0.0f, 150));
            iconVisual.StartAnimation(L"Opacity", Fade(0.0f, 160));
            island.StartAnimation(
                L"Offset",
                Spring3({curMarginX, endY, 0.0f}, SPRING_PERIOD_EXPAND_100NS,
                        SPRING_DAMPING_RETRACT));
            root.StartAnimation(
                L"Scale",
                Spring3({0.88f, 0.84f, 1.0f}, SPRING_PERIOD_EXPAND_100NS,
                        SPRING_DAMPING_RETRACT));
            root.StartAnimation(L"Opacity", Fade(0.0f, 190, 20));
            batch.End();

            HWND targetHwnd = hwnd;
            batch.Completed([targetHwnd](auto const&, auto const&) {
                PostMessageW(targetHwnd, WM_APP_ANIM_DONE, 0, 0);
            });
            SetTimer(hwnd, TIMER_SETTLE_FALLBACK, 1400, nullptr);
            return;
        }

        BeginGlassMorph(curPillW, curPillH, curPillH * 0.5f,
                        curPillW, curPillH, curPillH * 0.5f, 1.0f);

        // Lock width to curPillW and center X on curMarginX + (curTotalW - curPillW)/2
        // so the circle pill travels 100% straight vertically upward.
        float endW = curPillW;
        float endOffX = curMarginX + (curTotalW - endW) * 0.5f;
        float endH = curPillH;
        float endR = curPillH * 0.5f;
        float endY = -endH - 10.0f * scale;
        float iconCenterX = (endW - curIconSizePx) * 0.5f;
        float iconCenterY = (endH - curIconSizePx) * 0.5f;

        if (alreadyCircle) {
            island.StopAnimation(L"Size");
            island.StopAnimation(L"Offset");
            islandGeo.StopAnimation(L"Size");
            islandGeo.StopAnimation(L"Offset");
            islandGeo.StopAnimation(L"CornerRadius");
            iconVisual.StopAnimation(L"Offset");

            island.Size({endW, endH});
            island.Offset({endOffX, curTopY, 0.0f});
            islandGeo.Size(ClipSize(endW, endH, curShPx, endR));
            islandGeo.Offset(ClipOffset(curShPx, endR));
            islandGeo.CornerRadius({endR, endR});
            iconVisual.Offset({iconCenterX, iconCenterY, 0.0f});
        }

        auto batch = compositor.CreateScopedBatch(
            wuc::CompositionBatchTypes::Animation);
        closeVisual.StartAnimation(L"Opacity", Fade(0.0f, 100));
        textVisual.StartAnimation(L"Opacity", Fade(0.0f, 120));
        if (!alreadyCircle) {
            iconVisual.StartAnimation(
                L"Offset", Spring3({iconCenterX, iconCenterY, 0.0f},
                                   SPRING_PERIOD_CLOSE_100NS,
                                   SPRING_DAMPING_RETRACT));
            island.StartAnimation(
                L"Size", Spring2({endW, endH}, SPRING_PERIOD_CLOSE_100NS,
                                 SPRING_DAMPING_RETRACT));
            islandGeo.StartAnimation(
                L"Size", Spring2(ClipSize(endW, endH, curShPx, endR),
                                 SPRING_PERIOD_CLOSE_100NS,
                                 SPRING_DAMPING_RETRACT));
            islandGeo.StartAnimation(
                L"Offset",
                Spring2(ClipOffset(curShPx, endR), SPRING_PERIOD_CLOSE_100NS,
                        SPRING_DAMPING_RETRACT));
            islandGeo.StartAnimation(
                L"CornerRadius",
                Spring2({endR, endR}, SPRING_PERIOD_CLOSE_100NS,
                        SPRING_DAMPING_RETRACT));
        }
        island.StartAnimation(
            L"Offset",
            Spring3({endOffX, endY, 0.0f}, SPRING_PERIOD_CLOSE_100NS,
                    SPRING_DAMPING_RETRACT));
        root.StartAnimation(
            L"Scale",
            Spring3({0.78f, 0.78f, 1.0f}, SPRING_PERIOD_CLOSE_100NS,
                    SPRING_DAMPING_RETRACT));
        root.StartAnimation(L"Opacity", Fade(0.0f, 210, 120));
        batch.End();

        HWND targetHwnd = hwnd;
        batch.Completed([targetHwnd](auto const&, auto const&) {
            PostMessageW(targetHwnd, WM_APP_ANIM_DONE, 0, 0);
        });
        SetTimer(hwnd, TIMER_SETTLE_FALLBACK, 1400, nullptr);
    }

    void FinishHide() {
        KillTimer(hwnd, TIMER_SETTLE_FALLBACK);
        if (phase != Phase::ClosingOut) return;
        phase = Phase::Hidden;
        bgCapFrozen = false;
        if (GetCapture() == hwnd) {
            ReleaseCapture();
        }
        pressed = false;
        pressGlow = 0.0f;
        KillTimer(hwnd, TIMER_CURSOR_POLL);
        KillTimer(hwnd, TIMER_LIQUID_REFRACT);
        liquidTimerIntervalMs = 0;
        UpdateTransparentHitState(false);
        ShowWindow(hwnd, SW_HIDE);

        if (!queue.empty()) {
            auto next = std::move(queue.front());
            queue.pop_front();
            ShowNotification(next);
        }
    }

    void OnNotifyMessage() {
        std::deque<NotificationItem> incoming;
        {
            std::lock_guard<std::mutex> lock(g_queueMutex);
            incoming.swap(g_pendingNotifications);
        }
        if (incoming.empty()) return;

        for (auto& item : incoming) {
            queue.push_back(std::move(item));
        }

        if (phase == Phase::Hidden && !queue.empty()) {
            auto next = std::move(queue.front());
            queue.pop_front();
            ShowNotification(next);
        }
    }

    void OnExpireTimer() {
        KillTimer(hwnd, TIMER_EXPIRE);
        if (!queue.empty()) {
            auto next = std::move(queue.front());
            queue.pop_front();
            ShowNotification(next);
        } else {
            StartRetract();
        }
    }

    void OnMouseMove(int x, int y) {
        if (phase != Phase::Expanded && phase != Phase::IosIconIn) return;
        if (pressed) {
            if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0) {
                pressed = false;
                if (GetCapture() == hwnd) ReleaseCapture();
            } else {
                float targetW = (phase == Phase::IosIconIn) ? curPillW : curTotalW;
                float targetH = (phase == Phase::IosIconIn) ? curPillH : curTotalH;
                float offX = curMarginX + (curTotalW - targetW) * 0.5f;
                pressLocalX = std::clamp<float>(
                    static_cast<float>(x) - offX, 0.0f, targetW);
                pressLocalY = std::clamp<float>(
                    static_cast<float>(y) - curTopY, 0.0f, targetH);
                pressGlow = 1.0f;
                auto s = GetSettingsCopy();
                if (s.liquidGlass && activeTheme.useGlass) {
                    RenderLiquidGlassBackdrop();
                }
                return;
            }
        }
        if (!IsPointInVisibleNotch(x, y)) {
            OnMouseLeave();
            return;
        }
        if (!hovered) {
            hovered = true;
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);

            auto s = GetSettingsCopy();
            if (phase == Phase::Expanded) {
                if (s.liquidGlass) {
                    root.StartAnimation(
                        L"Scale",
                        Spring3({1.022f, 1.022f, 1.0f},
                                SPRING_PERIOD_HOVER_100NS,
                                SPRING_DAMPING_LIQUID_HOVER));
                }
            }
            if (s.pauseOnHover) {
                uint64_t now = GetTickCount64();
                remainingMsOnPause =
                    (expireAtTick > now) ? (expireAtTick - now) : 800;
                KillTimer(hwnd, TIMER_EXPIRE);
            }
        }

    }

    void OnMouseLeave() {
        if (!hovered && !pressed) return;
        hovered = false;
        pressed = false;
        closeBtnHovered = false;
        auto s = GetSettingsCopy();
        if (phase == Phase::Expanded) {
            if (s.liquidGlass) {
                root.StartAnimation(
                    L"Scale",
                    Spring3({1.0f, 1.0f, 1.0f}, SPRING_PERIOD_HOVER_100NS,
                            SPRING_DAMPING_LIQUID_HOVER));
            }
        }
        if (phase == Phase::Expanded || phase == Phase::IosIconIn) {
            if (s.pauseOnHover) {
                UINT waitMs = static_cast<UINT>(
                    std::clamp<uint64_t>(remainingMsOnPause, 700, 30000));
                expireAtTick = GetTickCount64() + waitMs;
                SetTimer(hwnd, TIMER_EXPIRE, waitMs, nullptr);
            }
        }
    }

    void DismissOrAdvance() {
        if (!queue.empty()) {
            auto next = std::move(queue.front());
            queue.pop_front();
            ShowNotification(next);
        } else {
            StartRetract();
        }
    }

    void OnLeftButtonDown(int x, int y) {
        if (phase != Phase::Expanded && phase != Phase::IosIconIn) return;
        if (!IsPointInVisibleNotch(x, y)) return;
        auto s = GetSettingsCopy();
        pressed = true;
        SetCapture(hwnd);
        float targetW = (phase == Phase::IosIconIn) ? curPillW : curTotalW;
        float offX = curMarginX + (curTotalW - targetW) * 0.5f;
        pressLocalX = static_cast<float>(x) - offX;
        pressLocalY = static_cast<float>(y) - curTopY;
        pressGlow = 1.0f;
        if (s.liquidGlass) {
            root.StartAnimation(
                L"Scale",
                Spring3({0.962f, 0.962f, 1.0f}, SPRING_PERIOD_CLICK_100NS,
                        SPRING_DAMPING_LIQUID_CLICK));
            if (activeTheme.useGlass) {
                RenderLiquidGlassBackdrop();
            }
        }
    }

    void OnLeftClick(int x, int y) {
        bool wasPressed = pressed;
        pressed = false;
        if (GetCapture() == hwnd) {
            ReleaseCapture();
        }
        if (phase != Phase::Expanded && phase != Phase::IosIconIn) return;
        if (!IsPointInVisibleNotch(x, y)) {
            if (wasPressed && GetSettingsCopy().liquidGlass) {
                root.StartAnimation(
                    L"Scale",
                    Spring3({1.0f, 1.0f, 1.0f}, SPRING_PERIOD_HOVER_100NS,
                            SPRING_DAMPING_LIQUID_HOVER));
            }
            return;
        }
        bool clickedClose = false;
        auto s = GetSettingsCopy();
        if (s.liquidGlass) {
            pressGlow = 0.85f;
            if (activeTheme.useGlass) {
                RenderLiquidGlassBackdrop();
            }
        }
        if (!clickedClose && s.clickAction == ClickAction::OpenApp) {
            NotificationItem itemCopy = currentItem;
            DismissOrAdvance();
            ActivateNotificationTarget(itemCopy);
        } else {
            DismissOrAdvance();
        }
    }

    void OnRightClick(int x, int y) {
        if (phase != Phase::Expanded && phase != Phase::IosIconIn) return;
        if (!IsPointInVisibleNotch(x, y)) return;
        DismissOrAdvance();
    }
};

NotchRenderer* g_renderer = nullptr;
CustomSoundPlayer* g_soundPlayer = nullptr;
HWINEVENTHOOK g_winHook = nullptr;
DWORD g_winHookPid = 0;

void PlayCustomSoundForItem(const NotificationItem& item) {
    if (g_soundPlayer) {
        g_soundPlayer->PlayIfConfigured(item);
    }
}

void CALLBACK ToastWinEventProc(HWINEVENTHOOK,
                                 DWORD event,
                                 HWND hwnd,
                                 LONG idObject,
                                 LONG idChild,
                                 DWORD,
                                 DWORD) {
    if (!hwnd || idObject != OBJID_WINDOW || idChild != 0) return;
    if (!IsCoreWindowClass(hwnd) || !IsBannerTitleHwnd(hwnd)) return;

    // Cross-process fail-safe: immediately cloak & push the native toast banner
    // offscreen from explorer.exe too (covers cases where ShellExperienceHost
    // was already running before mod injection or uncloaks via DWM).
    if (ShellToastSuppressor::IsTrackedOrToastWindow(hwnd) &&
        ShellToastSuppressor::ShouldHideBannerNow()) {
        RECT rc{};
        BOOL cloaked = FALSE;
        DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        int offX = ShellToastSuppressor::OffscreenX();
        bool onScreen = GetWindowRect(hwnd, &rc) && (rc.left < offX - 500);
        if (onScreen || !cloaked) {
            ShellToastSuppressor::SuppressToastWindowNow(hwnd);
        }
    }

    if (event != 0x8017 /* EVENT_OBJECT_CLOAKED */ && g_wakeEvent) {
        SetEvent(g_wakeEvent);
    }
}

void RefreshBannerWinEventHook() {
    if (g_winHook && g_winHookPid != 0 &&
        ProcessIsShellExperienceHost(g_winHookPid)) {
        return;
    }
    if (g_winHook) {
        UnhookWinEvent(g_winHook);
        g_winHook = nullptr;
        g_winHookPid = 0;
    }
    DWORD pid = FindBannerProcessPid();
    if (pid != 0) {
        constexpr DWORD kEventObjectUncloaked = 0x8018;
        g_winHook = SetWinEventHook(
            EVENT_OBJECT_CREATE, kEventObjectUncloaked, nullptr,
            ToastWinEventProc, pid, 0, WINEVENT_OUTOFCONTEXT);
        if (g_winHook) g_winHookPid = pid;
    }
}

LRESULT CALLBACK NotchWndProc(HWND hWnd,
                              UINT msg,
                              WPARAM wParam,
                              LPARAM lParam) {
    switch (msg) {
        case WM_APP_NOTIFY:
            if (g_renderer) g_renderer->OnNotifyMessage();
            return 0;
        case WM_APP_ANIM_DONE:
            if (g_renderer) g_renderer->FinishHide();
            return 0;
        case WM_APP_SETTINGS:
        case WM_SETTINGCHANGE:
            UpdateMarkerWindowState();
            if (g_renderer) {
                g_renderer->ApplyTheme();
                if (g_renderer->phase != NotchRenderer::Phase::Hidden) {
                    auto curS = GetSettingsCopy();
                    g_renderer->currentAmbientColor =
                        g_renderer->ExtractAmbientColor(g_renderer->currentItem);
                    g_renderer->UpdateShoulders(g_renderer->curShPx);
                    g_renderer->DrawAmbientLayer(curS);
                    g_renderer->DrawGlassRimLayer(curS);
                    g_renderer->DrawShimmerLayer(curS);
                    g_renderer->DrawIconLayer(g_renderer->currentItem);
                    g_renderer->DrawTextLayer(g_renderer->currentItem, curS);
                    g_renderer->closeVisual.IsVisible(false);
                    if (curS.liquidGlass && g_renderer->activeTheme.useGlass) {
                        g_renderer->RenderLiquidGlassBackdrop();
                        g_renderer->liquidTimerIntervalMs = 16;
                        SetTimer(hWnd, TIMER_LIQUID_REFRACT, 16, nullptr);
                    } else {
                        KillTimer(hWnd, TIMER_LIQUID_REFRACT);
                    }
                }
            }
            return 0;
        case WM_TIMER:
            if (wParam == TIMER_HOOK_REFRESH) {
                RefreshBannerWinEventHook();
                UpdateMarkerWindowState();
                return 0;
            }
            if (wParam == TIMER_MARKER_REFRESH) {
                UpdateMarkerWindowState();
                return 0;
            }
            if (g_renderer) {
                if (wParam == TIMER_EXPIRE) g_renderer->OnExpireTimer();
                if (wParam == TIMER_SETTLE_FALLBACK) g_renderer->FinishHide();
                if (wParam == TIMER_MORPH_EXPAND &&
                    g_renderer->phase == NotchRenderer::Phase::IosIconIn) {
                    g_renderer->ExpandToFullCard(true);
                }
                if (wParam == TIMER_MORPH_HIDE &&
                    g_renderer->phase ==
                        NotchRenderer::Phase::IosRetractToIcon) {
                    g_renderer->CompleteRetractUpward();
                }
                if (wParam == TIMER_CURSOR_POLL) {
                    g_renderer->PollCursorHitState();
                }
                if (wParam == TIMER_LIQUID_REFRACT) {
                    g_renderer->RenderLiquidGlassBackdrop();
                }
            }
            return 0;
        case WM_MOUSEMOVE:
            if (g_renderer) {
                g_renderer->OnMouseMove(GET_X_LPARAM(lParam),
                                        GET_Y_LPARAM(lParam));
            }
            return 0;
        case WM_MOUSELEAVE:
            if (g_renderer) {
                POINT pt{};
                if (GetCursorPos(&pt)) {
                    ScreenToClient(hWnd, &pt);
                    if (g_renderer->IsPointInVisibleNotch(pt.x, pt.y)) {
                        return 0;
                    }
                }
                g_renderer->OnMouseLeave();
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (g_renderer) {
                g_renderer->OnLeftButtonDown(GET_X_LPARAM(lParam),
                                             GET_Y_LPARAM(lParam));
            }
            return 0;
        case WM_LBUTTONUP:
            if (g_renderer) {
                g_renderer->OnLeftClick(GET_X_LPARAM(lParam),
                                        GET_Y_LPARAM(lParam));
            }
            return 0;
        case WM_CAPTURECHANGED:
            if (g_renderer && g_renderer->pressed) {
                g_renderer->pressed = false;
                if (GetSettingsCopy().liquidGlass &&
                    g_renderer->phase == NotchRenderer::Phase::Expanded) {
                    g_renderer->root.StartAnimation(
                        L"Scale",
                        g_renderer->Spring3(
                            {1.0f, 1.0f, 1.0f},
                            NotchRenderer::SPRING_PERIOD_HOVER_100NS,
                            NotchRenderer::SPRING_DAMPING_LIQUID_HOVER));
                }
            }
            return 0;
        case WM_RBUTTONUP:
            if (g_renderer) {
                g_renderer->OnRightClick(GET_X_LPARAM(lParam),
                                         GET_Y_LPARAM(lParam));
            }
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_DESTROY:
            return 0;
        default:
            return DefWindowProcW(hWnd, msg, wParam, lParam);
    }
}

struct DispatcherQueueOptionsCompat {
    DWORD dwSize;
    int threadType;
    int apartmentType;
};

using CreateDispatcherQueueController_t =
    HRESULT(WINAPI*)(DispatcherQueueOptionsCompat options,
                     void** dispatcherQueueController);

DWORD WINAPI UiThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (!IsShellProcessWait()) return 0;

    winrt::init_apartment(winrt::apartment_type::single_threaded);

    HMODULE coreMsg = LoadLibraryExW(L"CoreMessaging.dll", nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32);
    void* dqController = nullptr;
    if (coreMsg) {
        auto createDQ = reinterpret_cast<CreateDispatcherQueueController_t>(
            GetProcAddress(coreMsg, "CreateDispatcherQueueController"));
        if (createDQ) {
            DispatcherQueueOptionsCompat opts{
                sizeof(DispatcherQueueOptionsCompat),
                2 /* DQTYPE_THREAD_CURRENT */,
                2 /* DQTAT_COM_STA */};
            createDQ(opts, &dqController);
        }
    }

    auto cleanupCore = [&]() {
        if (dqController) {
            reinterpret_cast<IUnknown*>(dqController)->Release();
            dqController = nullptr;
        }
        if (coreMsg) {
            FreeLibrary(coreMsg);
            coreMsg = nullptr;
        }
        winrt::uninit_apartment();
    };

    if (g_unloading.load() ||
        WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
        cleanupCore();
        return 0;
    }

    HMODULE selfMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&NotchWndProc), &selfMod);

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = NotchWndProc;
    wc.hInstance = selfMod;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kNotchWndClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed (err=%lu)", GetLastError());
        cleanupCore();
        return 0;
    }

    using CreateWindowInBand_t =
        HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND,
                      HMENU, HINSTANCE, PVOID, DWORD);
    constexpr DWORD kBandSystemTools = 16;
    constexpr DWORD kExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                               WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP |
                               WS_EX_LAYERED | WS_EX_TRANSPARENT;

    HWND hwnd = nullptr;
    int createdBand = 0;
    if (HMODULE u32 = GetModuleHandleW(L"user32.dll")) {
        if (auto createInBand = reinterpret_cast<CreateWindowInBand_t>(
                GetProcAddress(u32, "CreateWindowInBand"))) {
            hwnd = createInBand(kExStyle, kNotchWndClass, L"Notify Enhanced",
                                WS_POPUP, 0, 0, 100, 100, nullptr, nullptr,
                                selfMod, nullptr, kBandSystemTools);
            if (hwnd) createdBand = static_cast<int>(kBandSystemTools);
        }
    }
    if (!hwnd) {
        hwnd = CreateWindowExW(kExStyle, kNotchWndClass, L"Notify Enhanced",
                               WS_POPUP, 0, 0, 100, 100, nullptr, nullptr,
                               selfMod, nullptr);
    }

    if (!hwnd) {
        Wh_Log(L"Failed to create Notify Enhanced window");
        UnregisterClassW(kNotchWndClass, selfMod);
        cleanupCore();
        return 0;
    }
    Wh_Log(L"Notify Enhanced island window created (band=%d)", createdBand);

    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    BOOL hostBackdropOn = TRUE;
    DwmSetWindowAttribute(hwnd, 17 /* DWMWA_USE_HOSTBACKDROPBRUSH */,
                          &hostBackdropOn, sizeof(hostBackdropOn));

    auto renderer = new NotchRenderer();
    bool initOk = false;
    try {
        initOk = renderer->InitDeviceAndVisuals(hwnd);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"InitDeviceAndVisuals WinRT error 0x%08X: %s",
               static_cast<unsigned>(e.code().value), e.message().c_str());
    }
    if (!initOk) {
        Wh_Log(L"Failed to initialize Composition/Direct2D renderer");
        delete renderer;
        DestroyWindow(hwnd);
        UnregisterClassW(kNotchWndClass, selfMod);
        cleanupCore();
        return 0;
    }

    WNDCLASSEXW mwc{sizeof(mwc)};
    mwc.lpfnWndProc = DefWindowProcW;
    mwc.hInstance = selfMod;
    mwc.lpszClassName = kAliveWndClass;
    HWND markerHwnd = nullptr;
    if (RegisterClassExW(&mwc)) {
        markerHwnd = CreateWindowExW(
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
            kAliveWndClass, L"hide", WS_POPUP, -32000, -32000, 0, 0, nullptr,
            nullptr, selfMod, nullptr);
    }

    auto soundPlayer = new CustomSoundPlayer();
    g_soundPlayer = soundPlayer;
    g_renderer = renderer;
    g_markerHwnd.store(markerHwnd);
    UpdateMarkerWindowState();
    g_notchHwnd.store(hwnd);
    PostMessageW(hwnd, WM_APP_NOTIFY, 0, 0);

    RefreshBannerWinEventHook();
    SetTimer(hwnd, TIMER_HOOK_REFRESH, 5000, nullptr);
    SetTimer(hwnd, TIMER_MARKER_REFRESH, 500, nullptr);

    bool quit = false;
    while (!quit && !g_unloading.load()) {
        DWORD wait = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE,
                                               QS_ALLINPUT);
        if (wait == WAIT_OBJECT_0 || g_unloading.load()) {
            break;
        }
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    KillTimer(hwnd, TIMER_HOOK_REFRESH);
    KillTimer(hwnd, TIMER_MARKER_REFRESH);
    if (g_winHook) {
        UnhookWinEvent(g_winHook);
        g_winHook = nullptr;
        g_winHookPid = 0;
    }

    g_notchHwnd.store(nullptr);
    g_markerHwnd.store(nullptr);
    if (markerHwnd) {
        DestroyWindow(markerHwnd);
        UnregisterClassW(kAliveWndClass, selfMod);
    }
    g_renderer = nullptr;
    g_soundPlayer = nullptr;
    soundPlayer->Shutdown();
    delete soundPlayer;
    delete renderer;
    DestroyWindow(hwnd);
    UnregisterClassW(kNotchWndClass, selfMod);
    cleanupCore();
    return 0;
}

BOOL Init() {
    if (HWND shell = GetShellWindow()) {
        DWORD pid = 0;
        GetWindowThreadProcessId(shell, &pid);
        if (pid != 0 && pid != GetCurrentProcessId()) {
            return FALSE;
        }
    }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_wakeEvent) return FALSE;

    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    g_watcherThread =
        CreateThread(nullptr, 0, WatcherThreadProc, nullptr, 0, nullptr);
    if (!g_uiThread || !g_watcherThread) {
        g_unloading.store(true);
        SetEvent(g_stopEvent);
        if (g_watcherThread) {
            WaitForSingleObject(g_watcherThread, INFINITE);
            CloseHandle(g_watcherThread);
            g_watcherThread = nullptr;
        }
        if (g_uiThread) {
            WaitForSingleObject(g_uiThread, INFINITE);
            CloseHandle(g_uiThread);
            g_uiThread = nullptr;
        }
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Uninit() {
    g_unloading.store(true);
    if (g_stopEvent) SetEvent(g_stopEvent);

    if (g_watcherThread) {
        WaitForSingleObject(g_watcherThread, INFINITE);
        CloseHandle(g_watcherThread);
        g_watcherThread = nullptr;
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
    ShellToastSuppressor::RefreshTrackedToasts(true);
    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

}  // namespace NotifyIsland

// ===========================================================================
// Windhawk Mod Entrypoints
// ===========================================================================

TargetProcess DetectTargetProcess() {
    WCHAR path[MAX_PATH]{};
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
        return TargetProcess::Other;
    }
    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    if (_wcsicmp(name, L"explorer.exe") == 0) {
        return TargetProcess::Explorer;
    }
    if (_wcsicmp(name, L"ShellExperienceHost.exe") == 0) {
        return TargetProcess::ShellExperienceHost;
    }
    return TargetProcess::Other;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Notify Enhanced %s init", WH_MOD_VERSION);
    g_target = DetectTargetProcess();
    LoadSettings();

    switch (g_target) {
        case TargetProcess::Explorer:
            return NotifyIsland::Init();
        case TargetProcess::ShellExperienceHost:
            return ShellToastSuppressor::Init();
        default:
            return FALSE;
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Notify Enhanced uninit");
    if (g_target == TargetProcess::Explorer) {
        NotifyIsland::Uninit();
    } else if (g_target == TargetProcess::ShellExperienceHost) {
        ShellToastSuppressor::RefreshTrackedToasts(true);
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Notify Enhanced settings changed");
    LoadSettings();
    if (g_target == TargetProcess::ShellExperienceHost) {
        ShellToastSuppressor::RefreshTrackedToasts();
    } else if (g_target == TargetProcess::Explorer) {
        if (HWND hwnd = NotifyIsland::g_notchHwnd.load()) {
            PostMessageW(hwnd, NotifyIsland::WM_APP_SETTINGS, 0, 0);
        }
    }
}
