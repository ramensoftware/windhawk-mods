// ==WindhawkMod==
// @id              winnotch-11
// @name            WinNotch 11
// @description     A MacBook-style notch for Windows 11 with a media player, calendar, camera mirror, volume mixer, live HUDs and snap layouts
// @version         1.0
// @author          takhlong201-code
// @github	    https://github.com/takhlong201-code
// @include         explorer.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lole32 -loleaut32 -lruntimeobject -lmf -lmfplat -lmfreadwrite -lmfuuid -ldwmapi -lshell32 -lversion -lpowrprof -lwbemuuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# WinNotch 11

A MacBook-style **notch** for the top edge of your primary monitor. Most of the time
it is a quiet black pill. Click it (or hover over it) and it grows into a
Dynamic Island-style panel with a media player, calendar, camera mirror and volume
mixer. It also stretches sideways to show short, live toasts: copied text, charging,
and volume / brightness changes.

Everything is drawn with smooth, spring-based animations at about 60 FPS, and almost
every part can be turned on or off in the settings.

## What you get

### Collapsed notch
- A black notch with a rounded bottom and concave "flare" corners that merge into the
  screen edge. Size, corner radius, flare and opacity are all adjustable.
- While music plays, the cover art appears on the left and animated sound bars on the
  right. The notch keeps its normal width.
- **Privacy dots:** an orange dot appears while an app is using the microphone and a
  green dot while an app is using the camera, like on macOS and iOS.

### Expanded panel
Click the notch to open it. Move the mouse away to close it. It has four pages; the
Calendar, Camera and Volume pages can be hidden in the settings:

- **Home (media player):** cover art with a soft glow in the cover's colors, title,
  artist, previous / play-pause / next buttons, and a progress bar you can **click or
  drag to seek**. It works with anything that uses the Windows media controls
  (Spotify, browsers, media players, ...). The battery level is shown in the header.
- **Calendar:** large clock (12 or 24-hour) and a month view. The week can start on
  Monday or Sunday.
- **Camera:** a live mirror. The camera only turns on when you click the preview and
  turns off again when you leave the page or close the panel. Video is only shown on
  screen and is never saved or sent anywhere.
- **Volume:** output and input volume, mute buttons, a button to switch the default
  device, and per-app sliders for the apps that are currently playing sound.

The gear button in the header opens Windhawk.

### Live toasts that expand sideways
- **Copied:** a check mark and "Copied" when you copy text. Only the fact that something
  was copied is used, the clipboard content is never read.
- **Charging:** "Charging" on the left and the battery with its percentage on the right
  when you plug in the charger.
- **Volume and brightness HUD:** change the volume or the screen brightness and the notch
  widens to show an animated level bar. If you change both at the same time, both
  indicators are shown without getting in each other's way.

### Notifications
New Windows toast notifications are mirrored in the notch with the app icon, title,
text and a countdown bar. Hover to keep one open, click to dismiss it.

### Snap layouts
Drag a window by its title bar up to the notch and a bar of layouts appears (halves,
full screen, quarters, ...). Drop the window on a slot to place it there. While you
drag, the cursor is kept a few pixels below the top screen edge so that Windows does
not show its own full-screen "maximize" preview on top of the notch.

## Settings

All settings are grouped so they are easy to find:

| Group | What you can change |
| --- | --- |
| Appearance | Notch size, corner radius, flare, opacity, panel size, font, language |
| Behavior and animation | Open on hover, hover delays, open and close animation speed, hide in fullscreen |
| Panel pages | Show or hide the Calendar, Camera and Volume pages |
| Media player | Cover art and sound bars on the collapsed notch, cover glow strength |
| Calendar | 12 / 24-hour clock, first day of the week |
| Camera | Mirror the image, which camera to use |
| Audio and HUD | Volume HUD, brightness HUD, HUD duration, number of apps in the mixer |
| Power | Battery in the header, charging toast and its duration |
| Clipboard | "Copied" toast and its duration |
| Privacy indicators | Microphone dot, camera dot |
| Notifications | Mirror notifications, how long they stay, a test button |
| Snap layouts | Enable, trigger margin, bar size, apply delay, block drag-to-top maximize |

The language can follow Windows automatically, or be set to English or Vietnamese.

## Notes

- Designed for Windows 11 on the **primary monitor**. The notch hides itself while a
  fullscreen app is in the foreground (can be turned off).
- The brightness HUD works with built-in (laptop) displays.
- Mirroring notifications uses the Windows notification listener. If nothing shows up,
  check *Settings > Privacy & security > Notifications*.
- Windows that run as administrator cannot be moved by the snap bar.
- Microphone and camera dots are based on Windows' own privacy usage data. Cameras that
  Windows does not report may not light the dot.
- Nothing leaves your PC: the mod makes no network connections.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- appearance:
  - width: 160
    $name: Collapsed width (px)
  - height: 32
    $name: Collapsed height (px)
  - cornerRadius: 12
    $name: Bottom corner radius (px)
    $description: Corner radius of the collapsed notch. The open panel uses a larger radius automatically.
  - flareRadius: 8
    $name: Top flare radius (px)
    $description: Concave curves that join the notch to the screen edge. 0 = none.
  - opacity: 255
    $name: Opacity (0-255)
  - panelScale: 85
    $name: Panel size (%)
    $description: Size of the open panel, its pages and the notification card.
  - fontName: Segoe UI
    $name: Font
    $description: Fonts that are not installed fall back to Segoe UI.
    $options:
    - Segoe UI: Segoe UI
    - SF Pro Display: SF Pro Display
    - Inter: Inter
    - Be Vietnam Pro: Be Vietnam Pro
    - Arial: Arial
    - Calibri: Calibri
    - Tahoma: Tahoma
    - Verdana: Verdana
  - customFont: ""
    $name: Custom font name
    $description: Type the name of any installed TrueType font. Leave empty to use the list above.
  - language: auto
    $name: Language
    $description: Language of the text shown in the notch.
    $options:
    - auto: Automatic (follow Windows)
    - en: English
    - vi: Tiếng Việt
  $name: Appearance
- behavior:
  - openOnHover: false
    $name: Open on hover
    $description: Clicking the notch always opens it. This also opens it when the cursor rests on it.
  - hoverOpenDelayMs: 120
    $name: Hover open delay (ms)
  - hoverCloseDelayMs: 300
    $name: Hover close delay (ms)
    $description: How long the cursor must stay away before the panel closes.
  - animationMs: 450
    $name: Open animation duration (ms)
  - closeAnimationMs: 620
    $name: Close animation duration (ms)
  - hideInFullscreen: true
    $name: Hide in fullscreen apps
  $name: Behavior and animation
- pages:
  - showCalendarTab: true
    $name: Show the Calendar page
  - showCameraTab: true
    $name: Show the Camera page
    $description: Turn this off if you never want the notch to be able to open the camera.
  - showVolumeTab: true
    $name: Show the Volume page
  $name: Panel pages
- media:
  - showCollapsedArt: true
    $name: Show cover art on the collapsed notch
  - showSoundBars: true
    $name: Show animated sound bars on the collapsed notch
  - blurStrength: 80
    $name: Cover glow strength (0-100)
    $description: Soft blurred glow behind the cover art in the media player. 0 = off.
  $name: Media player
- calendar:
  - clock24Hour: true
    $name: Use 24-hour clock
  - weekStart: auto
    $name: First day of the week
    $options:
    - auto: Automatic (follow Windows region)
    - monday: Monday
    - sunday: Sunday
  $name: Calendar
- camera:
  - mirror: true
    $name: Mirror the camera image
  - deviceIndex: 0
    $name: Camera to use
    $description: 0 is the first camera Windows lists, 1 the second one, and so on. Falls back to the first camera if the number does not exist.
  $name: Camera
- audio:
  - showVolumeHud: true
    $name: Show volume HUD
  - showBrightnessHud: true
    $name: Show brightness HUD
  - hudDurationMs: 2800
    $name: HUD duration (ms)
    $description: How long the volume and brightness indicators stay visible.
  - maxApps: 3
    $name: Apps shown in the volume page (1-3)
  $name: Audio and HUD
- power:
  - showBatteryInPanel: true
    $name: Show battery level in the panel header
  - showChargeToast: true
    $name: Show charging toast when plugged in
  - chargeToastMs: 2600
    $name: Charging toast duration (ms)
  $name: Power
- clipboard:
  - showCopyToast: true
    $name: Show "Copied" toast when text is copied
  - copyToastMs: 1600
    $name: Copied toast duration (ms)
  $name: Clipboard
- privacy:
  - showMicDot: true
    $name: Show orange dot while the microphone is in use
  - showCameraDot: true
    $name: Show green dot while the camera is in use
  $name: Privacy indicators
- notifications:
  - enabled: true
    $name: Show Windows notifications in the notch
  - seconds: 5
    $name: Notification duration (seconds)
  - test: false
    $name: Test notification
    $description: Turn on and save to show a sample notification.
  $name: Notifications
- snap:
  - enabled: true
    $name: Show snap layouts when dragging a window onto the notch
  - triggerPx: 6
    $name: Trigger margin around the notch (px)
    $description: The layout bar only opens when the cursor touches the notch plus this margin.
  - scale: 112
    $name: Layout bar size (%)
  - applyDelayMs: 120
    $name: Delay before applying a snap after the drop (ms)
  - blockTopEdgeMaximize: true
    $name: Block Windows' drag-to-top maximize preview
    $description: While a window is dragged, the cursor is kept a few pixels below the top screen edge so Windows never shows its full-screen maximize preview. Only works when the main monitor is the top-most one.
  $name: Snap layouts
*/
// ==/WindhawkModSettings==

#define NOMINMAX
#include <windows.h>
#include <winsvc.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audiopolicy.h>
#include <powrprof.h>
#include <wbemidl.h>
#include <comdef.h>
#include <objidl.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfobjects.h>
#include <mfreadwrite.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <vector>

#undef GetCurrentTime
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

#ifndef PBT_POWERSETTINGCHANGE
#define PBT_POWERSETTINGCHANGE 0x8013
#endif

using std::max;
using std::min;
#include <gdiplus.h>
using namespace Gdiplus;

// ---------------------------------------------------------------------------
// Settings & global state
// ---------------------------------------------------------------------------

struct {
    // Appearance
    int width;
    int height;
    int cornerRadius;
    int flareRadius;
    int opacity;
    int panelScale;
    int language;  // 0 = automatic, 1 = English, 2 = Vietnamese
    // Behavior and animation
    bool openOnHover;
    int hoverOpenDelayMs;
    int hoverCloseDelayMs;
    int animationMs;
    int closeAnimationMs;
    bool hideInFullscreen;
    // Panel pages
    bool showCalendarTab;
    bool showCameraTab;
    bool showVolumeTab;
    // Media player
    bool showCollapsedArt;
    bool showSoundBars;
    int blurStrength;
    // Calendar
    bool clock24Hour;
    int weekStart;  // 0 = automatic, 1 = Monday, 2 = Sunday
    // Camera
    bool cameraMirror;
    int cameraDevice;
    // Audio and HUD
    bool showVolumeHud;
    bool showBrightnessHud;
    int hudDurationMs;
    int maxApps;
    // Power
    bool showBatteryInPanel;
    bool showChargeToast;
    int chargeToastMs;
    // Clipboard
    bool showCopyToast;
    int copyToastMs;
    // Privacy indicators
    bool showMicDot;
    bool showCameraDot;
    // Notifications
    bool showNotifications;
    int notificationSeconds;
    bool testNotification;
    // Snap layouts
    bool snapLayouts;
    int snapTriggerPx;
    int snapScale;
    int snapApplyDelayMs;
    bool blockTopEdgeMaximize;
} g_settings;

// Layout of the expanded panel (unscaled px).
static const float EW = 410.0f;
static const float EH = 183.0f;
// Layout of the notification panel (unscaled px).
static const float NW = 483.0f;
static const float NH = 121.0f;
// Layout of the camera page (unscaled px).
static const float CW = 650.0f;
static const float CH = 410.0f;
// Layout of the snap bar: 5 layout groups, enlarged and squarer for crisp snap slots.
static const float kSnapGroupW = 96.0f;
static const float kSnapGroupH = 62.0f;
static const float kSnapGroupGap = 12.0f;
static const float kSnapSlotGap = 4.0f;
static const float SW = kSnapGroupW * 5.0f + kSnapGroupGap * 4.0f + 24.0f;
static const float SH = 82.0f;
struct SnapSlot {
    int group, col, row, cols, rows;
};
static const SnapSlot kSnapSlots[] = {
    {0, 0, 0, 2, 1}, {0, 1, 0, 2, 1},
    {1, 0, 0, 2, 1}, {1, 1, 0, 2, 1},
    {2, 0, 0, 1, 1},
    {3, 0, 0, 2, 1}, {3, 1, 0, 2, 2}, {3, 1, 1, 2, 2},
    {4, 0, 0, 2, 2}, {4, 1, 0, 2, 2}, {4, 0, 1, 2, 2}, {4, 1, 1, 2, 2}};
static const int kSnapZoneCount = 12;
// Calendar and volume pages (unscaled px).
static const float LW = 750.0f;
static const float LH = 290.0f;
static const float VW = 900.0f;
static const float VH = 317.0f;
static const int kMaxApps = 3;

static HANDLE g_uiThread = nullptr;
static HANDLE g_mediaThread = nullptr;
static HANDLE g_notifThread = nullptr;
static HANDLE g_stop = nullptr;
static HWND volatile g_hwnd = nullptr;
static HPOWERNOTIFY g_hPowerSettingNotify = nullptr;

static const WCHAR kClassName[] = L"WinNotch11Wnd";
static const UINT WM_REFRESH = WM_APP + 1;

static const GUID kGuidVideoDisplayBrightness = {
    0xaded5e82, 0xb909, 0x4619, {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xce, 0x8b, 0xd5}};

// Window / monitor
static RECT g_mon = {};
static float g_scale = 1.0f;
static int g_winX = 0, g_winY = 0, g_winW = 0, g_winH = 0;
static bool g_hidden = false;
static bool g_dirty = true;

// Animation / interaction
static double g_curW = 0, g_curH = 0;
static double g_velW = 0, g_velH = 0;
static bool g_panelShown = false;

// "Copied" toast
static ULONGLONG g_copyStart = 0;
static double g_aCopy = 0;

// Charging toast ("Đang sạc" on left, battery + % on right)
static bool g_prevCharging = false;
static bool g_chargeInit = false;
static ULONGLONG g_chargeUntil = 0;
static double g_aCharge = 0;

// Privacy indicators: orange dot = microphone, green dot = camera
static bool g_micInUse = false;
static bool g_camInUse = false;
static double g_aMic = 0;
static double g_aCam = 0;
static ULONGLONG g_lastPrivacyPoll = 0;

// Independent HUD states for volume & brightness
struct HudBarState {
    bool active = false;
    bool muted = false;
    float value = 0.0f;
    float animValue = 0.0f;
    float velocity = 0.0f;
    ULONGLONG until = 0;
    double alpha = 0.0;
};
static HudBarState g_hudVol;
static HudBarState g_hudBright;
static double g_aDual = 0;
static float g_lastSeenVol = -1.0f;
static bool g_lastSeenMute = false;
static int g_lastSeenBright = -1;
static std::atomic<int> g_eventBrightPct{-1};

// Pages: 0 = media, 1 = camera, 2 = calendar, 3 = volume
static int g_lastPage = 1;
static RectF g_tabCal, g_tabVol, g_gearRect;

struct AudioRow {
    std::wstring key;
    std::wstring name;
    std::wstring device;
    float volume = 0;
    bool mute = false;
    bool present = false;
};
struct AudioSnapshot {
    AudioRow out, in;
    std::vector<AudioRow> apps;
};
struct AudioCmd {
    int type;
    std::wstring key;
    float value;
};
static std::mutex g_audioMtx;
static AudioSnapshot g_audioShared;
static std::deque<AudioCmd> g_audioCmds;
static std::atomic<unsigned> g_audioSeq{0};
static std::atomic<bool> g_audioWanted{false};
static HANDLE g_audioThread = nullptr;
static HANDLE g_audioWake = nullptr;
static AudioSnapshot g_audio;
static unsigned g_audioUiSeq = 0;
static int g_volDrag = -1;
static RectF g_volTrack[2 + kMaxApps], g_volMute[2 + kMaxApps], g_volBox[2 + kMaxApps];

// Snap layouts (strictly triggered only when dragging a window onto the notch)
static HWINEVENTHOOK g_moveHook = nullptr;
static HWND g_dragWnd = nullptr;
static RECT g_dragStart = {};
static POINT g_dragFrom = {};
static bool g_dragMayResize = false;
static bool g_snapOn = false;
static int g_snapHover = -1;
static double g_aSnap = 0;
static double g_snapReveal = 0;            // 0..1, drives the staggered slot reveal
static double g_snapHoverAnim[16] = {};    // per-slot hover glow, 0..1
static HWND g_snapTarget = nullptr;
static int g_snapZoneSel = -1;
static ULONGLONG g_snapApplyAt = 0;

// Seek bar animation
static double g_barRatio = 0;
static double g_barGrow = 0;
static double g_barPulse = 1;

// Camera page
static int g_tab = 0;
static double g_camMix = 0;
static ULONGLONG g_graceUntil = 0;
static RectF g_tabHome, g_tabCam, g_camRect;
static HANDLE g_camThread = nullptr;
static HANDLE g_camWake = nullptr;
static std::atomic<bool> g_camWanted{false};
static std::atomic<int> g_camState{0};
static std::mutex g_camMtx;
static std::vector<BYTE> g_camPixels;
static int g_camW = 0, g_camH = 0;
static std::atomic<unsigned> g_camSeq{0};

// Seeking
static HANDLE g_wake = nullptr;
static std::atomic<double> g_seekRequest{-1};
static RectF g_seekHit;
static bool g_dragging = false;
static double g_dragRatio = 0;
static double g_seekTarget = 0;
static ULONGLONG g_seekHoldUntil = 0;
static double g_collW = 0;
static bool g_expanded = false;
static bool g_over = false;
static ULONGLONG g_overSince = 0, g_outSince = 0;
static ULONGLONG g_lastEnv = 0;
static WORD g_lastSec = 0xFFFF;
static double g_frameMs = 50.0;
static double g_aNotif = 0;
static RectF g_btn[3];

// ---------------------------------------------------------------------------
// Media state
// ---------------------------------------------------------------------------

struct MediaState {
    bool active = false;
    bool canSeek = false;
    bool playing = false;
    std::wstring title;
    std::wstring artist;
    double pos = 0;
    double dur = 0;
    ULONGLONG stamp = 0;
    unsigned ver = 0;
    unsigned artVer = 0;
    std::vector<BYTE> art;
};

static std::mutex g_mtx;
static MediaState g_media;
static std::wstring g_fontName = L"Segoe UI";

struct UiMedia {
    bool active = false;
    bool canSeek = false;
    bool playing = false;
    std::wstring title;
    std::wstring artist;
    double pos = 0;
    double dur = 0;
    ULONGLONG stamp = 0;
} g_ui;
static unsigned g_uiVer = 0;
static unsigned g_uiArtVer = 0;
static std::unique_ptr<Bitmap> g_art;
static std::unique_ptr<Bitmap> g_halo;
static const int kArtSizes[4] = {256, 128, 64, 32};
static std::unique_ptr<Bitmap> g_artLevel[4];
static int g_acc[3] = {170, 170, 178};
static float g_accGlow = 0.35f;

// System stats
static double g_cpu = 0;
static int g_ram = 0;
static int g_batt = -1;
static bool g_charging = false;

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

// Settings are grouped in the Windhawk settings page; nested ones are read as "group.name".
static void LoadSettings() {
    auto I = [](PCWSTR name, int lo, int hi) {
        return std::clamp((int)Wh_GetIntSetting(name), lo, hi);
    };
    auto B = [](PCWSTR name) { return Wh_GetIntSetting(name) != 0; };

    g_settings.width = I(L"appearance.width", 60, 600);
    g_settings.height = I(L"appearance.height", 16, 80);
    g_settings.cornerRadius = I(L"appearance.cornerRadius", 0, 40);
    g_settings.flareRadius = I(L"appearance.flareRadius", 0, 30);
    g_settings.opacity = I(L"appearance.opacity", 0, 255);
    g_settings.panelScale = I(L"appearance.panelScale", 60, 130);
    {
        PCWSTR lang = Wh_GetStringSetting(L"appearance.language");
        g_settings.language = !wcscmp(lang, L"en") ? 1 : !wcscmp(lang, L"vi") ? 2 : 0;
        Wh_FreeStringSetting(lang);

        PCWSTR font = Wh_GetStringSetting(L"appearance.fontName");
        PCWSTR custom = Wh_GetStringSetting(L"appearance.customFont");
        std::lock_guard<std::mutex> lk(g_mtx);
        g_fontName = *custom ? custom : (*font ? font : L"Segoe UI");
        Wh_FreeStringSetting(font);
        Wh_FreeStringSetting(custom);
    }

    g_settings.openOnHover = B(L"behavior.openOnHover");
    g_settings.hoverOpenDelayMs = I(L"behavior.hoverOpenDelayMs", 0, 1000);
    g_settings.hoverCloseDelayMs = I(L"behavior.hoverCloseDelayMs", 50, 2000);
    g_settings.animationMs = I(L"behavior.animationMs", 150, 1200);
    g_settings.closeAnimationMs = I(L"behavior.closeAnimationMs", 200, 1500);
    g_settings.hideInFullscreen = B(L"behavior.hideInFullscreen");

    g_settings.showCalendarTab = B(L"pages.showCalendarTab");
    g_settings.showCameraTab = B(L"pages.showCameraTab");
    g_settings.showVolumeTab = B(L"pages.showVolumeTab");

    g_settings.showCollapsedArt = B(L"media.showCollapsedArt");
    g_settings.showSoundBars = B(L"media.showSoundBars");
    g_settings.blurStrength = I(L"media.blurStrength", 0, 100);

    g_settings.clock24Hour = B(L"calendar.clock24Hour");
    {
        PCWSTR week = Wh_GetStringSetting(L"calendar.weekStart");
        g_settings.weekStart = !wcscmp(week, L"monday") ? 1 : !wcscmp(week, L"sunday") ? 2 : 0;
        Wh_FreeStringSetting(week);
    }

    g_settings.cameraMirror = B(L"camera.mirror");
    g_settings.cameraDevice = I(L"camera.deviceIndex", 0, 15);

    g_settings.showVolumeHud = B(L"audio.showVolumeHud");
    g_settings.showBrightnessHud = B(L"audio.showBrightnessHud");
    g_settings.hudDurationMs = I(L"audio.hudDurationMs", 600, 10000);
    g_settings.maxApps = I(L"audio.maxApps", 1, kMaxApps);

    g_settings.showBatteryInPanel = B(L"power.showBatteryInPanel");
    g_settings.showChargeToast = B(L"power.showChargeToast");
    g_settings.chargeToastMs = I(L"power.chargeToastMs", 800, 15000);

    g_settings.showCopyToast = B(L"clipboard.showCopyToast");
    g_settings.copyToastMs = I(L"clipboard.copyToastMs", 600, 10000);

    g_settings.showMicDot = B(L"privacy.showMicDot");
    g_settings.showCameraDot = B(L"privacy.showCameraDot");

    g_settings.showNotifications = B(L"notifications.enabled");
    g_settings.notificationSeconds = I(L"notifications.seconds", 2, 30);
    g_settings.testNotification = B(L"notifications.test");

    g_settings.snapLayouts = B(L"snap.enabled");
    g_settings.snapTriggerPx = I(L"snap.triggerPx", 0, 60);
    g_settings.snapScale = I(L"snap.scale", 80, 160);
    g_settings.snapApplyDelayMs = I(L"snap.applyDelayMs", 0, 600);
    g_settings.blockTopEdgeMaximize = B(L"snap.blockTopEdgeMaximize");
}

// ---------------------------------------------------------------------------
// Language
// ---------------------------------------------------------------------------

struct Strings {
    const wchar_t* copied;
    const wchar_t* charging;
    const wchar_t* now;
    const wchar_t* nothingPlaying;
    const wchar_t* unknownTitle;
    const wchar_t* artistHint;
    const wchar_t* unknownArtist;
    const wchar_t* output;
    const wchar_t* input;
    const wchar_t* noDevice;
    const wchar_t* keepOutput;
    const wchar_t* system;
    const wchar_t* volume;
    const wchar_t* device;
    const wchar_t* apps;
    const wchar_t* routeTo;
    const wchar_t* noApps;
    const wchar_t* camOpening;
    const wchar_t* camFailed;
    const wchar_t* testApp;
    const wchar_t* testTitle;
    const wchar_t* testBody;
};

static const Strings kEnglish = {
    L"Copied",
    L"Charging",
    L"now",
    L"Nothing playing",
    L"Unknown title",
    L"Artist name",
    L"Unknown artist",
    L"Output",
    L"Input",
    L"No device",
    L"Don't switch output",
    L"System",
    L"Volume",
    L"Device",
    L"Apps",
    L"Route audio to",
    L"No app is playing audio",
    L"Opening camera...",
    L"Couldn't open the camera. Check the Windows camera permissions.",
    L"Snipping Tool",
    L"Screenshot copied to clipboard",
    L"Automatically saved to the screenshots folder.",
};

static const Strings kVietnamese = {
    L"Đã sao chép",
    L"Đang sạc",
    L"bây giờ",
    L"Không có nhạc đang phát",
    L"Không rõ tên bài",
    L"Tên nghệ sĩ",
    L"Không rõ nghệ sĩ",
    L"Đầu ra",
    L"Đầu vào",
    L"Không có thiết bị",
    L"Không chuyển đầu ra",
    L"Hệ thống",
    L"Âm lượng",
    L"Thiết bị",
    L"Ứng dụng",
    L"Chuyển âm thanh tới",
    L"Chưa có ứng dụng nào phát âm thanh",
    L"Đang mở camera...",
    L"Không mở được camera. Kiểm tra quyền camera của Windows.",
    L"Công cụ Cắt",
    L"Đã sao chép ảnh chụp màn hình vào bảng tạm",
    L"Tự động lưu vào thư mục ảnh chụp màn hình.",
};

static bool UseVietnamese() {
    if (g_settings.language == 1) return false;
    if (g_settings.language == 2) return true;
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_VIETNAMESE;
}

static const Strings& T() {
    return UseVietnamese() ? kVietnamese : kEnglish;
}

// Calendar text
static void MonthLabel(int month, WCHAR* out, size_t n) {
    static const wchar_t* names[12] = {L"JANUARY",   L"FEBRUARY", L"MARCH",    L"APRIL",
                                       L"MAY",       L"JUNE",     L"JULY",     L"AUGUST",
                                       L"SEPTEMBER", L"OCTOBER",  L"NOVEMBER", L"DECEMBER"};
    month = std::clamp(month, 1, 12);
    if (UseVietnamese()) {
        swprintf(out, n, L"THÁNG %d", month);
    } else {
        wcsncpy(out, names[month - 1], n - 1);
        out[n - 1] = 0;
    }
}

// dow: 0 = Sunday ... 6 = Saturday
static const wchar_t* WeekdayLabel(int dow) {
    static const wchar_t* en[7] = {L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat"};
    static const wchar_t* vi[7] = {L"CN", L"Th 2", L"Th 3", L"Th 4", L"Th 5", L"Th 6", L"Th 7"};
    return UseVietnamese() ? vi[dow % 7] : en[dow % 7];
}

static bool WeekStartsOnSunday() {
    if (g_settings.weekStart == 1) return false;
    if (g_settings.weekStart == 2) return true;
    DWORD first = 0;  // 0 = Monday ... 6 = Sunday
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTDAYOFWEEK | LOCALE_RETURN_NUMBER,
                        (LPWSTR)&first, sizeof(first) / sizeof(WCHAR)) > 0) {
        return first == 6;
    }
    return false;
}

static bool TabEnabled(int tab) {
    switch (tab) {
        case 1: return g_settings.showCameraTab;
        case 2: return g_settings.showCalendarTab;
        case 3: return g_settings.showVolumeTab;
        default: return true;
    }
}

static float PageWidth(int tab) {
    return tab == 1 ? CW : tab == 2 ? LW : tab == 3 ? VW : EW;
}

static float PageHeight(int tab) {
    if (tab == 1) return CH;
    if (tab == 2) return LH;
    if (tab == 3) {
        int extra = std::clamp((int)g_audio.apps.size() - 1, 0, g_settings.maxApps - 1);
        return VH + 45.0f * extra;
    }
    return EH;
}

static float PS() {
    return g_scale * g_settings.panelScale / 100.0f;
}

static float SS() {
    return g_scale * g_settings.snapScale / 100.0f;
}

// ---------------------------------------------------------------------------
// Media thread (Windows Media Session)
// ---------------------------------------------------------------------------

static DWORD WINAPI MediaThread(LPVOID) {
    using namespace winrt::Windows::Media::Control;
    using namespace winrt::Windows::Storage::Streams;

    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }

    GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    try {
        mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
    } catch (...) {
        Wh_Log(L"Media session manager unavailable");
        return 0;
    }

    std::wstring lastKey;

    do {
        try {
            auto sess = mgr.GetCurrentSession();
            if (!sess) {
                {
                    std::lock_guard<std::mutex> lk(g_mtx);
                    if (g_media.active) {
                        g_media.active = false;
                        g_media.playing = false;
                        g_media.ver++;
                    }
                }
                lastKey.clear();
                g_seekRequest = -1;
                if (WaitForSingleObject(g_stop, 600) == WAIT_OBJECT_0) break;
                continue;
            }

            auto info = sess.GetPlaybackInfo();
            bool playing = info.PlaybackStatus() ==
                           GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
            bool paused = info.PlaybackStatus() ==
                          GlobalSystemMediaTransportControlsSessionPlaybackStatus::Paused;
            bool canSeek = info.Controls().IsPlaybackPositionEnabled();
            auto props = sess.TryGetMediaPropertiesAsync().get();
            std::wstring title = props.Title().c_str();
            std::wstring artist = props.Artist().c_str();

            auto tl = sess.GetTimelineProperties();
            double start = tl.StartTime().count() / 1e7;
            double end = tl.EndTime().count() / 1e7;
            double dur = std::max(0.0, end - start);
            double pos = tl.Position().count() / 1e7 - start;

            double seek = g_seekRequest.exchange(-1);
            bool seeked = false;
            if (seek >= 0 && canSeek) {
                int64_t ticks = (int64_t)((start + seek) * 1e7);
                seeked = sess.TryChangePlaybackPositionAsync(ticks).get();
                if (!seeked) Wh_Log(L"Player rejected the seek request");
            }
            if (playing) {
                auto age = winrt::clock::now() - tl.LastUpdatedTime();
                double sec = std::chrono::duration_cast<std::chrono::duration<double>>(age).count();
                if (sec > 0 && sec < 600) pos += sec;
            }
            if (seeked) pos = seek;
            pos = std::max(0.0, pos);
            if (dur > 0) pos = std::min(pos, dur);

            std::wstring key = title + L"\x1f" + artist;
            bool changed = key != lastKey;
            std::vector<BYTE> bytes;
            if (changed) {
                lastKey = key;
                try {
                    auto ref = props.Thumbnail();
                    if (ref) {
                        auto st = ref.OpenReadAsync().get();
                        uint32_t n = (uint32_t)st.Size();
                        if (n > 0 && n < 8 * 1024 * 1024) {
                            DataReader rd(st);
                            rd.LoadAsync(n).get();
                            bytes.resize(n);
                            winrt::array_view<uint8_t> view(bytes.data(), n);
                            rd.ReadBytes(view);
                        }
                    }
                } catch (...) {
                    bytes.clear();
                }
            }

            std::lock_guard<std::mutex> lk(g_mtx);
            g_media.active = playing || paused || !title.empty();
            g_media.playing = playing;
            g_media.canSeek = canSeek;
            g_media.title = title;
            g_media.artist = artist;
            g_media.pos = pos;
            g_media.dur = dur;
            g_media.stamp = GetTickCount64();
            if (changed) {
                g_media.art = std::move(bytes);
                g_media.artVer++;
            }
            g_media.ver++;
        } catch (...) {
        }
        HANDLE waits[2] = {g_stop, g_wake};
        if (WaitForMultipleObjects(2, waits, FALSE, 600) == WAIT_OBJECT_0) break;
    } while (true);

    return 0;
}

static void SendMediaKey(WORD vk) {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = vk;
    in[0].ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
    in[1] = in[0];
    in[1].ki.dwFlags = KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

static std::unique_ptr<Bitmap> BytesToBitmap(const std::vector<BYTE>& bytes) {
    std::unique_ptr<Bitmap> out;
    if (bytes.empty()) return out;
    HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
    if (!h) return out;
    void* p = GlobalLock(h);
    memcpy(p, bytes.data(), bytes.size());
    GlobalUnlock(h);
    IStream* st = nullptr;
    if (CreateStreamOnHGlobal(h, TRUE, &st) != S_OK) {
        GlobalFree(h);
        return out;
    }
    {
        Bitmap src(st);
        if (src.GetLastStatus() == Ok) {
            out.reset(new Bitmap(src.GetWidth(), src.GetHeight(), PixelFormat32bppPARGB));
            Graphics gg(out.get());
            gg.DrawImage(&src, Rect(0, 0, src.GetWidth(), src.GetHeight()));
        }
    }
    st->Release();
    return out;
}

static void LoadArt(const std::vector<BYTE>& bytes) {
    g_art = BytesToBitmap(bytes);
}

static void ComputeAccent() {
    g_acc[0] = 170;
    g_acc[1] = 170;
    g_acc[2] = 178;
    g_accGlow = 0.35f;
    if (!g_art) return;

    const int N = 24;
    Bitmap thumb(N, N, PixelFormat32bppPARGB);
    {
        Graphics gg(&thumb);
        gg.SetInterpolationMode(InterpolationModeHighQualityBilinear);
        gg.DrawImage(g_art.get(), Rect(0, 0, N, N));
    }
    BitmapData bd;
    Rect all(0, 0, N, N);
    if (thumb.LockBits(&all, ImageLockModeRead, PixelFormat32bppPARGB, &bd) != Ok) return;

    double sr = 0, sg = 0, sb = 0, sw = 0;
    for (int y = 0; y < N; y++) {
        const BYTE* row = (const BYTE*)bd.Scan0 + (ptrdiff_t)y * bd.Stride;
        for (int x = 0; x < N; x++) {
            int a = row[x * 4 + 3];
            if (a < 128) continue;
            double b = std::min(255.0, row[x * 4 + 0] * 255.0 / a);
            double g = std::min(255.0, row[x * 4 + 1] * 255.0 / a);
            double r = std::min(255.0, row[x * 4 + 2] * 255.0 / a);
            double mx = std::max(r, std::max(g, b));
            double mn = std::min(r, std::min(g, b));
            double sat = mx > 0 ? (mx - mn) / mx : 0.0;
            double w = sat * sat * (mx / 255.0) + 0.002;
            sr += r * w;
            sg += g * w;
            sb += b * w;
            sw += w;
        }
    }
    thumb.UnlockBits(&bd);
    if (sw <= 0) return;

    double r = sr / sw, g = sg / sw, b = sb / sw;
    double mx = std::max(r, std::max(g, b));
    double mn = std::min(r, std::min(g, b));
    if (mx < 1.0) return;
    double sat = (mx - mn) / mx;
    double lift = 240.0 / mx;
    g_acc[0] = (int)std::min(255.0, r * lift);
    g_acc[1] = (int)std::min(255.0, g * lift);
    g_acc[2] = (int)std::min(255.0, b * lift);
    g_accGlow = 0.35f + 0.65f * (float)std::clamp(sat * 1.5, 0.0, 1.0);
}

static const int kHaloSize = 96;
static const int kHaloInner = 56;

static void BoxBlurLine(const float* src, float* dst, int stride, int radius) {
    for (int i = 0; i < kHaloSize; i++) {
        float sum = 0;
        for (int j = i - radius; j <= i + radius; j++) {
            if (j >= 0 && j < kHaloSize) sum += src[j * stride];
        }
        dst[i * stride] = sum / (2 * radius + 1);
    }
}

static void BuildHalo() {
    g_halo.reset();
    if (!g_art) return;

    std::unique_ptr<Bitmap> bmp(new Bitmap(kHaloSize, kHaloSize, PixelFormat32bppPARGB));
    {
        Graphics gg(bmp.get());
        gg.SetInterpolationMode(InterpolationModeHighQualityBilinear);
        int off = (kHaloSize - kHaloInner) / 2;
        gg.DrawImage(g_art.get(), Rect(off, off, kHaloInner, kHaloInner));
    }
    BitmapData bd;
    Rect all(0, 0, kHaloSize, kHaloSize);
    if (bmp->LockBits(&all, ImageLockModeRead | ImageLockModeWrite, PixelFormat32bppPARGB, &bd) !=
        Ok) {
        return;
    }

    std::vector<float> a(kHaloSize * kHaloSize), b(kHaloSize * kHaloSize);
    for (int c = 0; c < 4; c++) {
        for (int y = 0; y < kHaloSize; y++) {
            const BYTE* row = (const BYTE*)bd.Scan0 + (ptrdiff_t)y * bd.Stride;
            for (int x = 0; x < kHaloSize; x++) a[y * kHaloSize + x] = row[x * 4 + c];
        }
        for (int pass = 0; pass < 3; pass++) {
            for (int y = 0; y < kHaloSize; y++) {
                BoxBlurLine(&a[y * kHaloSize], &b[y * kHaloSize], 1, 6);
            }
            for (int x = 0; x < kHaloSize; x++) BoxBlurLine(&b[x], &a[x], kHaloSize, 6);
        }
        for (int y = 0; y < kHaloSize; y++) {
            BYTE* row = (BYTE*)bd.Scan0 + (ptrdiff_t)y * bd.Stride;
            for (int x = 0; x < kHaloSize; x++) {
                row[x * 4 + c] = (BYTE)std::clamp(a[y * kHaloSize + x], 0.0f, 255.0f);
            }
        }
    }

    const int acc[3] = {g_acc[2], g_acc[1], g_acc[0]};
    for (int y = 0; y < kHaloSize; y++) {
        BYTE* row = (BYTE*)bd.Scan0 + (ptrdiff_t)y * bd.Stride;
        for (int x = 0; x < kHaloSize; x++) {
            int oldAlpha = row[x * 4 + 3];
            int alpha = std::min(255, oldAlpha * 19 / 10);
            for (int c = 0; c < 3; c++) {
                int v = (row[x * 4 + c] + acc[c] * oldAlpha / 255) / 2;
                if (oldAlpha > 0) v = v * alpha / oldAlpha;
                row[x * 4 + c] = (BYTE)std::min(alpha, v * 90 / 100);
            }
            row[x * 4 + 3] = (BYTE)alpha;
        }
    }
    bmp->UnlockBits(&bd);
    g_halo = std::move(bmp);
}

static void DrawHalo(Graphics& g, RectF art, float k) {
    if (!g_halo || !g_ui.active || g_settings.blurStrength <= 0) return;
    float grow = art.Width * (kHaloSize - kHaloInner) / (2.0f * kHaloInner);
    RectF r(art.X - grow, art.Y - grow, art.Width + 2 * grow, art.Height + 2 * grow);
    ImageAttributes ia;
    ColorMatrix cm;
    memset(&cm, 0, sizeof(cm));
    for (int i = 0; i < 5; i++) cm.m[i][i] = 1.0f;
    cm.m[3][3] = k * g_settings.blurStrength / 100.0f;
    ia.SetColorMatrix(&cm);
    ia.SetWrapMode(WrapModeTileFlipXY);
    GraphicsState st = g.Save();
    g.SetInterpolationMode(InterpolationModeBilinear);
    g.DrawImage(g_halo.get(), r, 0.0f, 0.0f, (REAL)kHaloSize, (REAL)kHaloSize, UnitPixel, &ia);
    g.Restore(st);
}

static void BuildArtLevels() {
    for (int i = 0; i < 4; i++) {
        g_artLevel[i].reset();
        if (!g_art) continue;
        int n = kArtSizes[i];
        g_artLevel[i].reset(new Bitmap(n, n, PixelFormat32bppPARGB));
        Graphics gg(g_artLevel[i].get());
        gg.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        gg.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        Bitmap* src = i == 0 ? g_art.get() : g_artLevel[i - 1].get();
        ImageAttributes ia;
        ia.SetWrapMode(WrapModeTileFlipXY);
        gg.DrawImage(src, Rect(0, 0, n, n), 0, 0, src->GetWidth(), src->GetHeight(), UnitPixel,
                     &ia);
    }
}

static void SyncMediaToUi() {
    std::vector<BYTE> artBytes;
    bool artChanged = false;
    {
        std::unique_lock<std::mutex> lk(g_mtx, std::try_to_lock);
        if (!lk.owns_lock() || g_media.ver == g_uiVer) return;
        g_uiVer = g_media.ver;
        g_ui.active = g_media.active;
        g_ui.canSeek = g_media.canSeek;
        g_ui.playing = g_media.playing;
        g_ui.title = g_media.title;
        g_ui.artist = g_media.artist;
        g_ui.pos = g_media.pos;
        g_ui.dur = g_media.dur;
        g_ui.stamp = g_media.stamp;
        ULONGLONG now = GetTickCount64();
        if (now < g_seekHoldUntil && std::fabs(g_ui.pos - g_seekTarget) > 3.0) {
            g_ui.pos = g_seekTarget;
            g_ui.stamp = now;
        }
        if (g_media.artVer != g_uiArtVer) {
            g_uiArtVer = g_media.artVer;
            artBytes = g_media.art;
            artChanged = true;
        }
    }
    if (artChanged) {
        LoadArt(artBytes);
        ComputeAccent();
        BuildHalo();
        BuildArtLevels();
    }
    g_dirty = true;
}

static double CurrentPos() {
    double p = g_ui.pos;
    if (g_ui.playing && g_ui.stamp) {
        p += (GetTickCount64() - g_ui.stamp) / 1000.0;
    }
    if (g_ui.dur > 0) p = std::clamp(p, 0.0, g_ui.dur);
    return p;
}

// ---------------------------------------------------------------------------
// Notifications
// ---------------------------------------------------------------------------

struct Notif {
    std::wstring app;
    std::wstring title;
    std::wstring body;
    std::vector<BYTE> logo;
};

static std::deque<Notif> g_notifQueue;
static Notif g_notif;
static std::unique_ptr<Bitmap> g_notifLogo;
static bool g_notifOn = false;
static double g_notifElapsed = 0;

static void PushNotif(Notif n) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_notifQueue.push_back(std::move(n));
    while (g_notifQueue.size() > 5) g_notifQueue.pop_front();
}

static void PushTestNotif() {
    Notif n;
    n.app = T().testApp;
    n.title = T().testTitle;
    n.body = T().testBody;
    PushNotif(std::move(n));
}

static DWORD WINAPI NotifThread(LPVOID) {
    using namespace winrt::Windows::UI::Notifications;
    using namespace winrt::Windows::UI::Notifications::Management;
    using namespace winrt::Windows::Storage::Streams;

    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }

    UserNotificationListener listener{nullptr};
    try {
        listener = UserNotificationListener::Current();
    } catch (...) {
        Wh_Log(L"Notification listener unavailable");
        return 0;
    }
    try {
        auto access = listener.RequestAccessAsync().get();
        Wh_Log(L"Notification access status: %d", (int)access);
    } catch (...) {
        Wh_Log(L"RequestAccessAsync failed: 0x%08X", (unsigned)winrt::to_hresult());
    }

    std::set<uint32_t> seen;
    bool first = true;
    bool errorLogged = false;

    do {
        try {
            auto list = listener.GetNotificationsAsync(NotificationKinds::Toast).get();
            std::set<uint32_t> now;
            for (auto const& un : list) {
                uint32_t id = un.Id();
                now.insert(id);
                if (first || seen.count(id) || !g_settings.showNotifications) continue;

                Notif n;
                try {
                    auto binding = un.Notification().Visual().GetBinding(
                        KnownNotificationBindings::ToastGeneric());
                    if (binding) {
                        for (auto const& text : binding.GetTextElements()) {
                            std::wstring line = text.Text().c_str();
                            if (n.title.empty()) {
                                n.title = line;
                            } else {
                                if (!n.body.empty()) n.body += L" ";
                                n.body += line;
                            }
                        }
                    }
                } catch (...) {
                }
                try {
                    auto info = un.AppInfo().DisplayInfo();
                    n.app = info.DisplayName().c_str();
                    auto ref = info.GetLogo(winrt::Windows::Foundation::Size{48, 48});
                    if (ref) {
                        auto st = ref.OpenReadAsync().get();
                        uint32_t size = (uint32_t)st.Size();
                        if (size > 0 && size < 2 * 1024 * 1024) {
                            DataReader rd(st);
                            rd.LoadAsync(size).get();
                            n.logo.resize(size);
                            winrt::array_view<uint8_t> view(n.logo.data(), size);
                            rd.ReadBytes(view);
                        }
                    }
                } catch (...) {
                    n.logo.clear();
                }
                if (n.title.empty()) n.title = n.app;
                if (!n.title.empty()) PushNotif(std::move(n));
            }
            seen = std::move(now);
            first = false;
        } catch (...) {
            if (!errorLogged) {
                errorLogged = true;
                Wh_Log(L"Reading notifications failed: 0x%08X", (unsigned)winrt::to_hresult());
            }
        }
    } while (WaitForSingleObject(g_stop, 500) == WAIT_TIMEOUT);

    return 0;
}

// ---------------------------------------------------------------------------
// Camera
// ---------------------------------------------------------------------------

template <class T>
static void SafeRelease(T*& p) {
    if (p) {
        p->Release();
        p = nullptr;
    }
}

static bool CopyFrame(IMFSample* sample, int w, int h, LONG defaultStride) {
    IMFMediaBuffer* buffer = nullptr;
    if (FAILED(sample->ConvertToContiguousBuffer(&buffer))) return false;

    BYTE* data = nullptr;
    DWORD length = 0;
    bool ok = false;
    if (SUCCEEDED(buffer->Lock(&data, nullptr, &length))) {
        LONG stride = defaultStride;
        size_t rowBytes = (size_t)w * 4;
        size_t pitch = (size_t)(stride < 0 ? -stride : stride);
        if (pitch >= rowBytes && (size_t)length >= pitch * h) {
            std::lock_guard<std::mutex> lk(g_camMtx);
            g_camPixels.resize(rowBytes * h);
            for (int y = 0; y < h; y++) {
                const BYTE* src = data + pitch * (stride < 0 ? h - 1 - y : y);
                memcpy(g_camPixels.data() + rowBytes * y, src, rowBytes);
            }
            g_camW = w;
            g_camH = h;
            ok = true;
        }
        buffer->Unlock();
    }
    buffer->Release();
    if (ok) g_camSeq++;
    return ok;
}

static bool ReadFrameFormat(IMFSourceReader* reader, UINT32& w, UINT32& h, LONG& stride) {
    IMFMediaType* type = nullptr;
    if (FAILED(reader->GetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, &type))) {
        return false;
    }
    bool ok = SUCCEEDED(MFGetAttributeSize(type, MF_MT_FRAME_SIZE, &w, &h)) && w && h;
    UINT32 s = 0;
    stride = SUCCEEDED(type->GetUINT32(MF_MT_DEFAULT_STRIDE, &s)) ? (LONG)s : (LONG)(w * 4);
    type->Release();
    return ok;
}

static void CaptureSession() {
    IMFAttributes* attrs = nullptr;
    IMFAttributes* readerAttrs = nullptr;
    IMFActivate** devices = nullptr;
    UINT32 count = 0;
    IMFMediaSource* source = nullptr;
    IMFSourceReader* reader = nullptr;
    IMFMediaType* want = nullptr;
    UINT32 w = 0, h = 0;
    LONG stride = 0;

    HRESULT hr = MFCreateAttributes(&attrs, 1);
    if (SUCCEEDED(hr)) {
        hr = attrs->SetGUID(MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE,
                            MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID);
    }
    if (SUCCEEDED(hr)) hr = MFEnumDeviceSources(attrs, &devices, &count);
    if (SUCCEEDED(hr) && count == 0) hr = E_FAIL;
    UINT32 camIndex = (UINT32)std::max(0, g_settings.cameraDevice);
    if (camIndex >= count) camIndex = 0;  // fall back to the first camera
    if (SUCCEEDED(hr)) hr = devices[camIndex]->ActivateObject(IID_PPV_ARGS(&source));
    if (SUCCEEDED(hr)) hr = MFCreateAttributes(&readerAttrs, 1);
    if (SUCCEEDED(hr)) hr = readerAttrs->SetUINT32(MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING, TRUE);
    if (SUCCEEDED(hr)) hr = MFCreateSourceReaderFromMediaSource(source, readerAttrs, &reader);
    if (SUCCEEDED(hr)) hr = MFCreateMediaType(&want);
    if (SUCCEEDED(hr)) hr = want->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
    if (SUCCEEDED(hr)) hr = want->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32);
    if (SUCCEEDED(hr)) {
        hr = reader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, nullptr, want);
    }
    if (SUCCEEDED(hr) && !ReadFrameFormat(reader, w, h, stride)) hr = E_FAIL;

    while (SUCCEEDED(hr) && g_camWanted && WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) {
        DWORD index = 0, flags = 0;
        LONGLONG ts = 0;
        IMFSample* sample = nullptr;
        hr = reader->ReadSample((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, &index, &flags, &ts,
                                &sample);
        if (SUCCEEDED(hr) && (flags & MF_SOURCE_READERF_ENDOFSTREAM)) hr = E_FAIL;
        if (SUCCEEDED(hr) && (flags & MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED)) {
            if (!ReadFrameFormat(reader, w, h, stride)) hr = E_FAIL;
        }
        if (sample) {
            if (SUCCEEDED(hr) && CopyFrame(sample, (int)w, (int)h, stride)) g_camState = 2;
            sample->Release();
        }
    }

    if (FAILED(hr)) {
        Wh_Log(L"Camera failed: 0x%08X", (unsigned)hr);
        g_camState = 3;
        g_camWanted = false;
    }

    SafeRelease(reader);
    if (source) source->Shutdown();
    SafeRelease(source);
    SafeRelease(want);
    SafeRelease(readerAttrs);
    if (devices) {
        for (UINT32 i = 0; i < count; i++) devices[i]->Release();
        CoTaskMemFree(devices);
    }
    SafeRelease(attrs);
}

static DWORD WINAPI CameraThread(LPVOID) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    bool mf = SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_LITE));
    HANDLE waits[2] = {g_stop, g_camWake};
    while (WaitForMultipleObjects(2, waits, FALSE, INFINITE) == WAIT_OBJECT_0 + 1) {
        if (!g_camWanted) continue;
        if (mf) {
            CaptureSession();
        } else {
            g_camState = 3;
            g_camWanted = false;
        }
        std::lock_guard<std::mutex> lk(g_camMtx);
        g_camPixels.clear();
        g_camW = g_camH = 0;
    }
    if (mf) MFShutdown();
    if (SUCCEEDED(co)) CoUninitialize();
    return 0;
}

static void StartCamera() {
    g_camState = 1;
    g_camWanted = true;
    SetEvent(g_camWake);
    g_dirty = true;
}

static void StopCamera() {
    g_camWanted = false;
    g_camState = 0;
    g_dirty = true;
}

// ---------------------------------------------------------------------------
// Audio
// ---------------------------------------------------------------------------

struct IPolicyConfigNotch : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR id, ERole role) = 0;
};
static const GUID kPolicyConfigClsid = {
    0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
static const GUID kPolicyConfigIid = {
    0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
static const PROPERTYKEY kDeviceName = {
    {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};

static std::wstring DeviceName(IMMDevice* dev) {
    std::wstring out;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &store))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(store->GetValue(kDeviceName, &v)) && v.vt == VT_LPWSTR) out = v.pwszVal;
        PropVariantClear(&v);
        store->Release();
    }
    return out;
}

static std::wstring AppName(const std::wstring& path) {
    DWORD dummy = 0;
    DWORD size = GetFileVersionInfoSizeW(path.c_str(), &dummy);
    if (size) {
        std::vector<BYTE> data(size);
        if (GetFileVersionInfoW(path.c_str(), 0, size, data.data())) {
            struct Lang {
                WORD lang, page;
            }* tr = nullptr;
            UINT len = 0;
            if (VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation", (void**)&tr, &len) &&
                len >= sizeof(Lang)) {
                WCHAR sub[96];
                swprintf(sub, 96, L"\\StringFileInfo\\%04x%04x\\FileDescription", tr->lang,
                         tr->page);
                WCHAR* text = nullptr;
                if (VerQueryValueW(data.data(), sub, (void**)&text, &len) && len > 1) return text;
            }
        }
    }
    size_t slash = path.find_last_of(L'\\');
    std::wstring name = slash == std::wstring::npos ? path : path.substr(slash + 1);
    size_t dot = name.find_last_of(L'.');
    return dot == std::wstring::npos ? name : name.substr(0, dot);
}

template <class F>
static void ForEachSession(IMMDeviceEnumerator* en, F fn) {
    IMMDevice* dev = nullptr;
    if (FAILED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev))) return;
    IAudioSessionManager2* mgr = nullptr;
    IAudioSessionEnumerator* list = nullptr;
    if (SUCCEEDED(dev->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
                                (void**)&mgr)) &&
        SUCCEEDED(mgr->GetSessionEnumerator(&list))) {
        int count = 0;
        list->GetCount(&count);
        for (int i = 0; i < count; i++) {
            IAudioSessionControl* ctl = nullptr;
            if (FAILED(list->GetSession(i, &ctl))) continue;
            IAudioSessionControl2* ctl2 = nullptr;
            ISimpleAudioVolume* vol = nullptr;
            AudioSessionState state = AudioSessionStateExpired;
            ctl->GetState(&state);
            if (state != AudioSessionStateExpired &&
                SUCCEEDED(ctl->QueryInterface(__uuidof(IAudioSessionControl2), (void**)&ctl2)) &&
                ctl2->IsSystemSoundsSession() != S_OK &&
                SUCCEEDED(ctl->QueryInterface(__uuidof(ISimpleAudioVolume), (void**)&vol))) {
                DWORD pid = 0;
                ctl2->GetProcessId(&pid);
                HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                if (proc) {
                    WCHAR path[MAX_PATH * 2];
                    DWORD len = MAX_PATH * 2;
                    if (QueryFullProcessImageNameW(proc, 0, path, &len)) {
                        fn(vol, std::wstring(path));
                    }
                    CloseHandle(proc);
                }
            }
            SafeRelease(vol);
            SafeRelease(ctl2);
            ctl->Release();
        }
    }
    SafeRelease(list);
    SafeRelease(mgr);
    dev->Release();
}

static IAudioEndpointVolume* EndpointVolume(IMMDeviceEnumerator* en, EDataFlow flow,
                                            std::wstring* name) {
    IMMDevice* dev = nullptr;
    if (FAILED(en->GetDefaultAudioEndpoint(flow, eConsole, &dev))) return nullptr;
    IAudioEndpointVolume* vol = nullptr;
    dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, (void**)&vol);
    if (name) *name = DeviceName(dev);
    dev->Release();
    return vol;
}

static void SelectNextDevice(IMMDeviceEnumerator* en, EDataFlow flow) {
    IMMDevice* current = nullptr;
    IMMDeviceCollection* all = nullptr;
    LPWSTR currentId = nullptr;
    if (SUCCEEDED(en->GetDefaultAudioEndpoint(flow, eConsole, &current)) &&
        SUCCEEDED(current->GetId(&currentId)) &&
        SUCCEEDED(en->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, &all))) {
        UINT count = 0, index = 0;
        all->GetCount(&count);
        for (UINT i = 0; i < count; i++) {
            IMMDevice* d = nullptr;
            LPWSTR id = nullptr;
            if (SUCCEEDED(all->Item(i, &d)) && SUCCEEDED(d->GetId(&id)) && !wcscmp(id, currentId)) {
                index = i;
            }
            CoTaskMemFree(id);
            SafeRelease(d);
        }
        IMMDevice* next = nullptr;
        LPWSTR nextId = nullptr;
        if (count > 1 && SUCCEEDED(all->Item((index + 1) % count, &next)) &&
            SUCCEEDED(next->GetId(&nextId))) {
            IPolicyConfigNotch* policy = nullptr;
            HRESULT hr = CoCreateInstance(kPolicyConfigClsid, nullptr, CLSCTX_ALL, kPolicyConfigIid,
                                          (void**)&policy);
            if (SUCCEEDED(hr)) {
                policy->SetDefaultEndpoint(nextId, eConsole);
                policy->SetDefaultEndpoint(nextId, eMultimedia);
                policy->SetDefaultEndpoint(nextId, eCommunications);
                policy->Release();
            } else {
                Wh_Log(L"Cannot switch audio device: 0x%08X", (unsigned)hr);
            }
        }
        CoTaskMemFree(nextId);
        SafeRelease(next);
    }
    CoTaskMemFree(currentId);
    SafeRelease(all);
    SafeRelease(current);
}

static void RunAudioCommand(IMMDeviceEnumerator* en, const AudioCmd& c) {
    if (c.key == L"out" || c.key == L"in") {
        EDataFlow flow = c.key == L"out" ? eRender : eCapture;
        if (c.type == 2) {
            SelectNextDevice(en, flow);
            return;
        }
        IAudioEndpointVolume* v = EndpointVolume(en, flow, nullptr);
        if (!v) return;
        if (c.type == 0) {
            v->SetMasterVolumeLevelScalar(c.value, nullptr);
        } else {
            BOOL mute = FALSE;
            v->GetMute(&mute);
            v->SetMute(!mute, nullptr);
        }
        v->Release();
    } else {
        ForEachSession(en, [&](ISimpleAudioVolume* v, const std::wstring& path) {
            if (path != c.key) return;
            if (c.type == 0) {
                v->SetMasterVolume(c.value, nullptr);
            } else if (c.type == 1) {
                v->SetMute(c.value > 0.5f, nullptr);
            }
        });
    }
}

static void ReadAudio(IMMDeviceEnumerator* en) {
    AudioSnapshot snap;
    snap.out.key = L"out";
    snap.in.key = L"in";
    AudioRow* rows[2] = {&snap.out, &snap.in};
    for (int i = 0; i < 2; i++) {
        IAudioEndpointVolume* v =
            EndpointVolume(en, i == 0 ? eRender : eCapture, &rows[i]->device);
        if (!v) continue;
        BOOL mute = FALSE;
        v->GetMasterVolumeLevelScalar(&rows[i]->volume);
        v->GetMute(&mute);
        rows[i]->mute = mute != FALSE;
        rows[i]->present = true;
        v->Release();
    }
    ForEachSession(en, [&](ISimpleAudioVolume* v, const std::wstring& path) {
        for (auto& a : snap.apps) {
            if (a.key == path) return;
        }
        if ((int)snap.apps.size() >= g_settings.maxApps) return;
        AudioRow row;
        row.key = path;
        row.name = AppName(path);
        BOOL mute = FALSE;
        v->GetMasterVolume(&row.volume);
        v->GetMute(&mute);
        row.mute = mute != FALSE;
        row.present = true;
        snap.apps.push_back(std::move(row));
    });
    std::lock_guard<std::mutex> lk(g_audioMtx);
    g_audioShared = std::move(snap);
    g_audioSeq++;
}

static DWORD WINAPI AudioThread(LPVOID) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IMMDeviceEnumerator* en = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), (void**)&en))) {
        Wh_Log(L"Audio devices unavailable");
    }
    HANDLE waits[2] = {g_stop, g_audioWake};
    for (;;) {
        DWORD r = WaitForMultipleObjects(2, waits, FALSE, g_audioWanted ? 400 : INFINITE);
        if (r == WAIT_OBJECT_0 || r == WAIT_FAILED) break;
        if (!en) continue;
        std::deque<AudioCmd> cmds;
        {
            std::lock_guard<std::mutex> lk(g_audioMtx);
            cmds.swap(g_audioCmds);
        }
        for (auto& c : cmds) RunAudioCommand(en, c);
        if (g_audioWanted) ReadAudio(en);
    }
    SafeRelease(en);
    if (SUCCEEDED(co)) CoUninitialize();
    return 0;
}

static void SendAudio(int type, const std::wstring& key, float value) {
    {
        std::lock_guard<std::mutex> lk(g_audioMtx);
        if (type == 0 && !g_audioCmds.empty() && g_audioCmds.back().type == 0 &&
            g_audioCmds.back().key == key) {
            g_audioCmds.back().value = value;
        } else {
            g_audioCmds.push_back({type, key, value});
        }
    }
    SetEvent(g_audioWake);
}

static void SyncAudioToUi() {
    if (g_volDrag >= 0 || g_audioSeq == g_audioUiSeq) return;
    std::unique_lock<std::mutex> lk(g_audioMtx, std::try_to_lock);
    if (!lk.owns_lock() || !g_audioCmds.empty()) return;
    g_audio = g_audioShared;
    g_audioUiSeq = g_audioSeq;
    g_dirty = true;
}

// ---------------------------------------------------------------------------
// System stats + Volume & Brightness HUD triggers
// ---------------------------------------------------------------------------

static ULONGLONG FtToU64(const FILETIME& ft) {
    return ((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
}

// ---------------------------------------------------------------------------
// Privacy indicators (microphone / camera). Detection runs on its own thread.
//
// Microphone: Windows' privacy registry OR an active capture audio session.
// Camera: Windows' privacy registry (and, only if that registry records nothing at
// all on this PC, whether the Windows Camera Frame Server service is running).
// ---------------------------------------------------------------------------

struct ConsentResult {
    bool inUse = false;
    int tracked = 0;  // entries that have a LastUsedTimeStart value
    std::wstring who;
};

static void ConsentKeyCheck(HKEY key, const wchar_t* name, ConsentResult& out) {
    ULONGLONG start = 0, stop = 0;
    DWORD type = 0, sz = sizeof(start);
    if (RegQueryValueExW(key, L"LastUsedTimeStart", nullptr, &type, (LPBYTE)&start, &sz) !=
            ERROR_SUCCESS ||
        sz != sizeof(start) || start == 0) {
        return;
    }
    out.tracked++;
    sz = sizeof(stop);
    bool hasStop =
        RegQueryValueExW(key, L"LastUsedTimeStop", nullptr, &type, (LPBYTE)&stop, &sz) ==
            ERROR_SUCCESS &&
        sz == sizeof(stop);
    if (!hasStop) stop = 0;
    // While an app is using the device, its Stop value is 0 (older than Start).
    if (stop < start && !out.inUse) {
        out.inUse = true;
        out.who = name;
    }
}

static void ConsentScanKey(HKEY parent, ConsentResult& out) {
    WCHAR name[512];
    for (DWORD i = 0;; i++) {
        DWORD n = 512;
        LONG r = RegEnumKeyExW(parent, i, name, &n, nullptr, nullptr, nullptr, nullptr);
        if (r == ERROR_NO_MORE_ITEMS) break;
        if (r != ERROR_SUCCESS) continue;
        if (!wcscmp(name, L"NonPackaged")) continue;
        HKEY sub = nullptr;
        if (RegOpenKeyExW(parent, name, 0, KEY_READ, &sub) == ERROR_SUCCESS) {
            ConsentKeyCheck(sub, name, out);
            RegCloseKey(sub);
        }
    }
}

static ConsentResult ScanConsent(const wchar_t* capability) {
    ConsentResult res;
    std::wstring path =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\";
    path += capability;
    HKEY hives[2] = {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE};
    for (HKEY hive : hives) {
        HKEY root = nullptr;
        if (RegOpenKeyExW(hive, path.c_str(), 0, KEY_READ, &root) != ERROR_SUCCESS) continue;
        ConsentScanKey(root, res);
        HKEY np = nullptr;
        if (RegOpenKeyExW(root, L"NonPackaged", 0, KEY_READ, &np) == ERROR_SUCCESS) {
            ConsentScanKey(np, res);
            RegCloseKey(np);
        }
        RegCloseKey(root);
    }
    return res;
}

// True when any process other than this one is actively capturing from a microphone.
static bool AudioCaptureActive(IMMDeviceEnumerator* en, std::wstring* who) {
    IMMDeviceCollection* devs = nullptr;
    if (FAILED(en->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE, &devs)) || !devs) return false;
    UINT count = 0;
    devs->GetCount(&count);
    bool active = false;
    DWORD self = GetCurrentProcessId();
    for (UINT i = 0; i < count && !active; i++) {
        IMMDevice* dev = nullptr;
        if (FAILED(devs->Item(i, &dev)) || !dev) continue;
        IAudioSessionManager2* mgr = nullptr;
        if (SUCCEEDED(dev->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
                                    (void**)&mgr)) &&
            mgr) {
            IAudioSessionEnumerator* list = nullptr;
            if (SUCCEEDED(mgr->GetSessionEnumerator(&list)) && list) {
                int n = 0;
                list->GetCount(&n);
                for (int j = 0; j < n && !active; j++) {
                    IAudioSessionControl* ctl = nullptr;
                    if (FAILED(list->GetSession(j, &ctl)) || !ctl) continue;
                    AudioSessionState st = AudioSessionStateInactive;
                    ctl->GetState(&st);
                    if (st == AudioSessionStateActive) {
                        IAudioSessionControl2* c2 = nullptr;
                        if (SUCCEEDED(ctl->QueryInterface(__uuidof(IAudioSessionControl2),
                                                          (void**)&c2)) &&
                            c2) {
                            DWORD pid = 0;
                            c2->GetProcessId(&pid);
                            bool sys = c2->IsSystemSoundsSession() == S_OK;
                            if (!sys && pid != self) {
                                active = true;
                                if (who) *who = L"audio session, pid " + std::to_wstring(pid);
                            }
                            c2->Release();
                        }
                    }
                    ctl->Release();
                }
                list->Release();
            }
            mgr->Release();
        }
        dev->Release();
    }
    devs->Release();
    return active;
}

static bool FrameServerRunning(SC_HANDLE svc) {
    SERVICE_STATUS st = {};
    return svc && QueryServiceStatus(svc, &st) && st.dwCurrentState == SERVICE_RUNNING;
}

static std::atomic<bool> g_privMic{false};
static std::atomic<bool> g_privCam{false};
static HANDLE g_privThread = nullptr;

static DWORD WINAPI PrivacyThread(LPVOID) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IMMDeviceEnumerator* en = nullptr;
    CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                     __uuidof(IMMDeviceEnumerator), (void**)&en);
    SC_HANDLE scm = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
    SC_HANDLE svc = scm ? OpenServiceW(scm, L"FrameServer", SERVICE_QUERY_STATUS) : nullptr;

    bool logged = false;
    int lastMic = -1, lastCam = -1;
    do {
        if (!g_settings.showMicDot && !g_settings.showCameraDot) {
            g_privMic = false;
            g_privCam = false;
            continue;
        }
        ConsentResult micReg = ScanConsent(L"microphone");
        ConsentResult camReg = ScanConsent(L"webcam");
        std::wstring micWho = micReg.who, camWho = camReg.who;

        bool mic = micReg.inUse;
        if (!mic && en) mic = AudioCaptureActive(en, &micWho);
        bool cam = camReg.inUse;
        if (!cam && camReg.tracked == 0 && FrameServerRunning(svc)) {
            cam = true;
            camWho = L"FrameServer service";
        }

        if (!logged) {
            logged = true;
            Wh_Log(L"Privacy scan: %d microphone and %d camera registry entries", micReg.tracked,
                   camReg.tracked);
        }
        if ((int)mic != lastMic || (int)cam != lastCam) {
            lastMic = (int)mic;
            lastCam = (int)cam;
            Wh_Log(L"Privacy: microphone=%d (%s), camera=%d (%s)", (int)mic, micWho.c_str(),
                   (int)cam, camWho.c_str());
        }
        g_privMic = mic;
        g_privCam = cam;
    } while (WaitForSingleObject(g_stop, 500) == WAIT_TIMEOUT);

    if (svc) CloseServiceHandle(svc);
    if (scm) CloseServiceHandle(scm);
    if (en) en->Release();
    if (SUCCEEDED(co)) CoUninitialize();
    return 0;
}

static bool QueryMasterVolume(float& outVol, bool& outMute) {
    IMMDeviceEnumerator* en = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
                                __uuidof(IMMDeviceEnumerator), (void**)&en))) {
        return false;
    }
    IMMDevice* dev = nullptr;
    bool ok = false;
    if (SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev))) {
        IAudioEndpointVolume* ep = nullptr;
        if (SUCCEEDED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_INPROC_SERVER, nullptr,
                                    (void**)&ep))) {
            BOOL m = FALSE;
            if (SUCCEEDED(ep->GetMasterVolumeLevelScalar(&outVol)) && SUCCEEDED(ep->GetMute(&m))) {
                outMute = (m != FALSE);
                ok = true;
            }
            ep->Release();
        }
        dev->Release();
    }
    en->Release();
    return ok;
}

static int QueryWmiBrightnessPct() {
    int result = -1;
    IWbemLocator* loc = nullptr;
    IWbemServices* svc = nullptr;
    IEnumWbemClassObject* enumObj = nullptr;
    if (FAILED(CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER,
                                IID_IWbemLocator, (void**)&loc))) {
        return -1;
    }
    BSTR ns = SysAllocString(L"ROOT\\WMI");
    if (ns && SUCCEEDED(loc->ConnectServer(ns, nullptr, nullptr, nullptr, 0, nullptr, nullptr, &svc)) &&
        svc) {
        HRESULT setSecHr = CoSetProxyBlanket(svc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
                                            RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE,
                                            nullptr, EOAC_NONE);
        BSTR q = SysAllocString(L"SELECT CurrentBrightness FROM WmiMonitorBrightness");
        if (SUCCEEDED(setSecHr) && q &&
            SUCCEEDED(svc->ExecQuery(SysAllocString(L"WQL"), q,
                                     WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
                                     nullptr, &enumObj)) &&
            enumObj) {
            IWbemClassObject* obj = nullptr;
            ULONG ret = 0;
            if (enumObj->Next(WBEM_INFINITE, 1, &obj, &ret) == S_OK && obj) {
                VARIANT vt;
                VariantInit(&vt);
                if (SUCCEEDED(obj->Get(L"CurrentBrightness", 0, &vt, nullptr, nullptr))) {
                    if (vt.vt == VT_UI1) result = std::clamp<int>(vt.bVal, 0, 100);
                    else if (vt.vt == VT_I4) result = std::clamp<int>(vt.lVal, 0, 100);
                    else if (vt.vt == VT_UI4) result = std::clamp<int>(vt.ulVal, 0, 100);
                }
                VariantClear(&vt);
                obj->Release();
            }
        }
        if (q) SysFreeString(q);
    }
    if (ns) SysFreeString(ns);
    SafeRelease(enumObj);
    SafeRelease(svc);
    SafeRelease(loc);
    return result;
}

static int QueryDisplayBrightnessPct(bool ac) {
    static const GUID kVideoSubgroup = {
        0x7516b95f, 0xf776, 0x4464, {0x8c, 0x53, 0x06, 0x16, 0x7f, 0x40, 0xcc, 0x99}};
    static const GUID kBrightnessSetting = {
        0xaded5e82, 0xb909, 0x4619, {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xce, 0x8b, 0xd5}};

    GUID* activeScheme = nullptr;
    if (PowerGetActiveScheme(nullptr, &activeScheme) == ERROR_SUCCESS && activeScheme) {
        DWORD val = 0;
        DWORD type = 0;
        DWORD sz = sizeof(val);
        DWORD rc = ac ? PowerReadACValue(nullptr, activeScheme, &kVideoSubgroup, &kBrightnessSetting,
                                         &type, (LPBYTE)&val, &sz)
                      : PowerReadDCValue(nullptr, activeScheme, &kVideoSubgroup, &kBrightnessSetting,
                                         &type, (LPBYTE)&val, &sz);
        LocalFree(activeScheme);
        if (rc == ERROR_SUCCESS) return (int)std::clamp<DWORD>(val, 0, 100);
    }
    return QueryWmiBrightnessPct();
}

static void TriggerVolHud(float vol, bool mute, ULONGLONG now) {
    if (!g_settings.showVolumeHud) return;
    g_hudVol.active = true;
    g_hudVol.value = std::clamp(vol, 0.0f, 1.0f);
    g_hudVol.muted = mute;
    g_hudVol.until = now + (ULONGLONG)g_settings.hudDurationMs;
    g_dirty = true;
}

static void TriggerBrightHud(int pct, ULONGLONG now) {
    if (!g_settings.showBrightnessHud) return;
    g_hudBright.active = true;
    g_hudBright.value = std::clamp(pct, 0, 100) / 100.0f;
    g_hudBright.muted = false;
    g_hudBright.until = now + (ULONGLONG)g_settings.hudDurationMs;
    g_dirty = true;
}

static void PollVolumeAndBrightness(ULONGLONG now) {
    float vol = 0.0f;
    bool mute = false;
    if (QueryMasterVolume(vol, mute)) {
        if (g_lastSeenVol < 0.0f) {
            g_lastSeenVol = vol;
            g_lastSeenMute = mute;
            g_hudVol.value = g_hudVol.animValue = vol;
        } else if (std::fabs(vol - g_lastSeenVol) > 0.004f || mute != g_lastSeenMute) {
            g_lastSeenVol = vol;
            g_lastSeenMute = mute;
            TriggerVolHud(vol, mute, now);
        }
    }

    auto applyBrightness = [now](int pct) {
        if (g_lastSeenBright < 0) {
            g_hudBright.value = g_hudBright.animValue = pct / 100.0f;
        } else if (pct != g_lastSeenBright) {
            TriggerBrightHud(pct, now);
        }
        g_lastSeenBright = pct;
    };

    static int lastPolled = -1;
    int evBr = g_eventBrightPct.exchange(-1);
    if (evBr >= 0) {
        applyBrightness(evBr);
        return;
    }
    int br = QueryDisplayBrightnessPct(g_charging);
    if (br >= 0 && br != lastPolled) {
        lastPolled = br;
        applyBrightness(br);
    }
}

static void UpdateStats() {
    ULONGLONG now = GetTickCount64();
    static ULONGLONG lastIdle = 0, lastTotal = 0;
    FILETIME idle, kernel, user;
    if (GetSystemTimes(&idle, &kernel, &user)) {
        ULONGLONG i = FtToU64(idle);
        ULONGLONG t = FtToU64(kernel) + FtToU64(user);
        if (lastTotal && t > lastTotal) {
            double di = (double)(i - lastIdle), dt = (double)(t - lastTotal);
            g_cpu = std::clamp(100.0 * (1.0 - di / dt), 0.0, 100.0);
        }
        lastIdle = i;
        lastTotal = t;
    }
    MEMORYSTATUSEX ms = {sizeof(ms)};
    if (GlobalMemoryStatusEx(&ms)) g_ram = (int)ms.dwMemoryLoad;

    SYSTEM_POWER_STATUS sps = {};
    if (GetSystemPowerStatus(&sps) && sps.BatteryLifePercent <= 100 &&
        !(sps.BatteryFlag & 128)) {
        g_batt = sps.BatteryLifePercent;
        g_charging = sps.ACLineStatus == 1;
    } else {
        g_batt = -1;
        g_charging = false;
    }

    if (!g_chargeInit) {
        g_chargeInit = true;
        g_prevCharging = g_charging;
    } else if (g_charging && !g_prevCharging && g_settings.showChargeToast) {
        g_chargeUntil = now + (ULONGLONG)g_settings.chargeToastMs;
        g_dirty = true;
    }
    g_prevCharging = g_charging;
}

// ---------------------------------------------------------------------------
// Rendering resources
// ---------------------------------------------------------------------------

struct Surface {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    void* bits = nullptr;
    int w = 0, h = 0;
} g_surf;

static void FreeSurface() {
    if (g_surf.dc) {
        if (g_surf.old) SelectObject(g_surf.dc, g_surf.old);
        DeleteDC(g_surf.dc);
    }
    if (g_surf.bmp) DeleteObject(g_surf.bmp);
    g_surf = Surface();
}

static bool EnsureSurface(int w, int h) {
    if (g_surf.dc && g_surf.w == w && g_surf.h == h) return true;
    FreeSurface();
    HDC screen = GetDC(nullptr);
    g_surf.dc = CreateCompatibleDC(screen);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    g_surf.bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &g_surf.bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!g_surf.bmp || !g_surf.bits) {
        FreeSurface();
        return false;
    }
    g_surf.old = SelectObject(g_surf.dc, g_surf.bmp);
    g_surf.w = w;
    g_surf.h = h;
    return true;
}

struct Fonts {
    std::unique_ptr<FontFamily> family;
    std::unique_ptr<Gdiplus::Font> title, sub, small, value, nTitle, nBody, avatar, toast, clock,
        cal;
    float scale = 0;
} g_fonts;

static void EnsureFonts() {
    if (g_fonts.scale == PS() && g_fonts.family) return;
    g_fonts = Fonts();
    std::wstring name;
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        name = g_fontName;
    }
    g_fonts.family.reset(new FontFamily(name.c_str()));
    if (!g_fonts.family->IsAvailable() || !g_fonts.family->IsStyleAvailable(FontStyleBold) ||
        !g_fonts.family->IsStyleAvailable(FontStyleRegular)) {
        Wh_Log(L"Font '%s' is not usable, using Segoe UI", name.c_str());
        g_fonts.family.reset(new FontFamily(L"Segoe UI"));
    }
    float s = PS();
    FontFamily* f = g_fonts.family.get();
    g_fonts.title.reset(new Gdiplus::Font(f, 17 * s, FontStyleBold, UnitPixel));
    g_fonts.sub.reset(new Gdiplus::Font(f, 13 * s, FontStyleBold, UnitPixel));
    g_fonts.small.reset(new Gdiplus::Font(f, 12 * s, FontStyleBold, UnitPixel));
    g_fonts.value.reset(new Gdiplus::Font(f, 15.5f * s, FontStyleBold, UnitPixel));
    g_fonts.nTitle.reset(new Gdiplus::Font(f, 15 * s, FontStyleBold, UnitPixel));
    g_fonts.nBody.reset(new Gdiplus::Font(f, 14 * s, FontStyleBold, UnitPixel));
    g_fonts.toast.reset(new Gdiplus::Font(f, 13 * g_scale, FontStyleBold, UnitPixel));
    g_fonts.clock.reset(new Gdiplus::Font(f, 62 * s, FontStyleBold, UnitPixel));
    g_fonts.cal.reset(new Gdiplus::Font(f, 16 * s, FontStyleBold, UnitPixel));
    g_fonts.avatar.reset(new Gdiplus::Font(f, 20 * s, FontStyleRegular, UnitPixel));
    g_fonts.scale = s;
}

// ---------------------------------------------------------------------------
// Drawing helpers
// ---------------------------------------------------------------------------

static Color Ca(int a, int r, int g, int b, float k) {
    return Color((BYTE)std::clamp((int)(a * k), 0, 255), (BYTE)r, (BYTE)g, (BYTE)b);
}

static void AddRoundRect(GraphicsPath& p, RectF r, float rad) {
    rad = std::min(rad, std::min(r.Width, r.Height) / 2);
    float d = rad * 2;
    if (d < 1.0f) {
        p.AddRectangle(r);
        return;
    }
    p.AddArc(r.X, r.Y, d, d, 180, 90);
    p.AddArc(r.GetRight() - d, r.Y, d, d, 270, 90);
    p.AddArc(r.GetRight() - d, r.GetBottom() - d, d, d, 0, 90);
    p.AddArc(r.X, r.GetBottom() - d, d, d, 90, 90);
    p.CloseFigure();
}

static void FillRound(Graphics& g, RectF r, float rad, Color c) {
    GraphicsPath p;
    AddRoundRect(p, r, rad);
    SolidBrush b(c);
    g.FillPath(&b, &p);
}

static void DrawTextAt(Graphics& g, const std::wstring& t, Gdiplus::Font* f, RectF r, Color c,
                       StringAlignment al = StringAlignmentNear) {
    StringFormat fmt;
    fmt.SetAlignment(al);
    fmt.SetLineAlignment(StringAlignmentNear);
    fmt.SetTrimming(StringTrimmingEllipsisCharacter);
    fmt.SetFormatFlags(StringFormatFlagsNoWrap);
    SolidBrush b(c);
    g.DrawString(t.c_str(), -1, f, r, &fmt, &b);
}

static void DrawArt(Graphics& g, RectF r, float rad, float k) {
    GraphicsPath rp;
    AddRoundRect(rp, r, rad);
    if (g_art && g_artLevel[0]) {
        int level = 0;
        while (level < 3 && kArtSizes[level + 1] >= r.Width) level++;
        int n = kArtSizes[level];
        ImageAttributes ia;
        ColorMatrix cm;
        memset(&cm, 0, sizeof(cm));
        for (int i = 0; i < 5; i++) cm.m[i][i] = 1.0f;
        cm.m[3][3] = k;
        ia.SetColorMatrix(&cm);
        ia.SetWrapMode(WrapModeTileFlipXY);
        TextureBrush brush(g_artLevel[level].get(), Rect(0, 0, n, n), &ia);
        brush.SetWrapMode(WrapModeTileFlipXY);
        brush.TranslateTransform(r.X, r.Y);
        brush.ScaleTransform(r.Width / n, r.Height / n);
        GraphicsState st = g.Save();
        g.SetInterpolationMode(InterpolationModeBilinear);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        g.FillPath(&brush, &rp);
        g.Restore(st);
    } else {
        Color c = Ca(255, 125, 125, 130, k);
        SolidBrush n(c);
        float cx = r.X + r.Width / 2, cy = r.Y + r.Height / 2, u = r.Width / 118.0f;
        g.FillEllipse(&n, cx - 17 * u, cy + 8 * u, 15 * u, 11 * u);
        g.FillEllipse(&n, cx + 5 * u, cy + 4 * u, 15 * u, 11 * u);
        g.FillRectangle(&n, cx - 6 * u, cy - 14 * u, 4 * u, 28 * u);
        g.FillRectangle(&n, cx + 16 * u, cy - 18 * u, 4 * u, 28 * u);
        PointF beam[4] = {PointF(cx - 6 * u, cy - 15 * u), PointF(cx + 20 * u, cy - 20 * u),
                          PointF(cx + 20 * u, cy - 11 * u), PointF(cx - 6 * u, cy - 6 * u)};
        g.FillPolygon(&n, beam, 4);
    }
}

static void FmtTime(double sec, WCHAR* out, size_t n) {
    int t = (int)std::max(0.0, sec);
    if (t >= 3600) swprintf(out, n, L"%d:%02d:%02d", t / 3600, (t / 60) % 60, t % 60);
    else swprintf(out, n, L"%d:%02d", t / 60, t % 60);
}

static void DrawPlayIcon(Graphics& g, float cx, float cy, float sz, Color c, bool pause) {
    if (pause) {
        float w = sz * 0.65f, gap = sz * 0.65f, h = sz * 1.82f;
        FillRound(g, RectF(cx - gap / 2 - w, cy - h / 2, w, h), w * 0.48f, c);
        FillRound(g, RectF(cx + gap / 2, cy - h / 2, w, h), w * 0.48f, c);
    } else {
        SolidBrush b(c);
        Pen pen(c, sz * 0.3f);
        pen.SetLineJoin(LineJoinRound);
        PointF p[3] = {PointF(cx - sz * 0.55f, cy - sz * 0.8f),
                       PointF(cx - sz * 0.55f, cy + sz * 0.8f), PointF(cx + sz * 0.85f, cy)};
        g.FillPolygon(&b, p, 3);
        g.DrawPolygon(&pen, p, 3);
    }
}

static void DrawSeekIcon(Graphics& g, float cx, float cy, float sz, Color c, bool next) {
    SolidBrush b(c);
    Pen pen(c, sz * 0.24f);
    pen.SetLineJoin(LineJoinRound);
    float d = next ? 1.0f : -1.0f;
    float th = sz * 0.52f;
    for (int i = 0; i < 2; i++) {
        float bx = cx + d * (i - 1) * sz * 0.92f;
        PointF p[3] = {PointF(bx, cy - th), PointF(bx, cy + th), PointF(bx + d * sz * 0.92f, cy)};
        g.FillPolygon(&b, p, 3);
        g.DrawPolygon(&pen, p, 3);
    }
}

static void DrawHomeIcon(Graphics& g, float cx, float cy, float s, Color c) {
    static const float pts[11][2] = {{0.0f, -9.0f},  {10.0f, -0.5f}, {8.0f, 1.5f},  {8.0f, 8.5f},
                                     {3.5f, 8.5f},   {3.5f, 2.0f},   {-3.5f, 2.0f}, {-3.5f, 8.5f},
                                     {-8.0f, 8.5f},  {-8.0f, 1.5f},  {-10.0f, -0.5f}};
    PointF p[11];
    for (int i = 0; i < 11; i++) p[i] = PointF(cx + pts[i][0] * s, cy + pts[i][1] * s);
    SolidBrush b(c);
    Pen pen(c, 1.0f * s);
    pen.SetLineJoin(LineJoinRound);
    g.FillPolygon(&b, p, 11);
    g.DrawPolygon(&pen, p, 11);
    g.FillRectangle(&b, cx + 4.5f * s, cy - 8.5f * s, 3.0f * s, 5.0f * s);
    g.FillRectangle(&b, cx - 0.5f * s, cy + 4.5f * s, 4.5f * s, 4.0f * s);
}

static void DrawCameraIcon(Graphics& g, float cx, float cy, float s, Color c) {
    SolidBrush b(c);
    FillRound(g, RectF(cx - 5 * s, cy - 8.5f * s, 10 * s, 5 * s), 1.8f * s, c);
    GraphicsPath body;
    AddRoundRect(body, RectF(cx - 9.5f * s, cy - 6 * s, 19 * s, 14 * s), 3.2f * s);
    body.AddEllipse(cx - 4.6f * s, cy - 3.6f * s, 9.2f * s, 9.2f * s);
    g.FillPath(&b, &body);
    g.FillEllipse(&b, cx - 2.2f * s, cy - 1.2f * s, 4.4f * s, 4.4f * s);
}

static void DrawGearIcon(Graphics& g, float cx, float cy, float r, Color c, float s) {
    const float kPi = 3.14159265f;
    const int T = 12;
    PointF p[T * 4];
    for (int i = 0; i < T; i++) {
        float base = i * 2.0f * kPi / T;
        const float ang[4] = {-0.17f, -0.09f, 0.09f, 0.17f};
        const float rad[4] = {0.82f, 1.05f, 1.05f, 0.82f};
        for (int j = 0; j < 4; j++) {
            float a = base + ang[j];
            p[i * 4 + j] = PointF(cx + std::cos(a) * r * rad[j], cy + std::sin(a) * r * rad[j]);
        }
    }
    Pen pen(c, 1.25f * s);
    pen.SetLineJoin(LineJoinRound);
    g.DrawPolygon(&pen, p, T * 4);
    g.DrawEllipse(&pen, cx - r * 0.18f, cy - r * 0.18f, r * 0.36f, r * 0.36f);
    for (int i = 0; i < 3; i++) {
        float a = kPi + i * 2.0f * kPi / 3.0f;
        g.DrawLine(&pen, cx + std::cos(a) * r * 0.18f, cy + std::sin(a) * r * 0.18f,
                   cx + std::cos(a) * r * 0.8f, cy + std::sin(a) * r * 0.8f);
    }
}

static void DrawBolt(Graphics& g, float cx, float cy, float s, float k) {
    static const float pts[6][2] = {{3.0f, -10.5f}, {-6.5f, 1.5f}, {-0.8f, 1.5f},
                                    {-3.0f, 10.5f}, {6.5f, -1.5f}, {0.8f, -1.5f}};
    PointF p[6];
    for (int i = 0; i < 6; i++) p[i] = PointF(cx + pts[i][0] * s, cy + pts[i][1] * s);
    Pen edge(Ca(255, 0, 0, 0, k), 2.8f * s);
    edge.SetLineJoin(LineJoinRound);
    g.DrawPolygon(&edge, p, 6);
    SolidBrush b(Ca(255, 255, 255, 255, k));
    g.FillPolygon(&b, p, 6);
}

static void DrawSunIcon(Graphics& g, float cx, float cy, float s, Color c) {
    SolidBrush b(c);
    float r = 4.2f * s;
    g.FillEllipse(&b, cx - r, cy - r, r * 2, r * 2);
    Pen pen(c, 1.5f * s);
    pen.SetStartCap(LineCapRound);
    pen.SetEndCap(LineCapRound);
    const float kPi = 3.14159265f;
    for (int i = 0; i < 8; i++) {
        float a = i * kPi / 4.0f;
        g.DrawLine(&pen, cx + std::cos(a) * 6.5f * s, cy + std::sin(a) * 6.5f * s,
                   cx + std::cos(a) * 9.0f * s, cy + std::sin(a) * 9.0f * s);
    }
}

static Color Accent(float toWhite, float k) {
    int r = g_acc[0] + (int)((255 - g_acc[0]) * toWhite);
    int gr = g_acc[1] + (int)((255 - g_acc[1]) * toWhite);
    int b = g_acc[2] + (int)((255 - g_acc[2]) * toWhite);
    return Ca(255, r, gr, b, k);
}

// ---------------------------------------------------------------------------
// Expanded panel & pages
// ---------------------------------------------------------------------------

static void DrawClockIcon(Graphics& g, float cx, float cy, float s, Color c) {
    SolidBrush b(c);
    g.FillEllipse(&b, cx - 9 * s, cy - 9 * s, 18 * s, 18 * s);
    Pen hand(Color(c.GetA(), 0, 0, 0), 1.8f * s);
    hand.SetStartCap(LineCapRound);
    hand.SetEndCap(LineCapRound);
    g.DrawLine(&hand, cx, cy - 5 * s, cx, cy);
    g.DrawLine(&hand, cx, cy, cx + 4 * s, cy + 1.5f * s);
}

static void DrawSpeakerIcon(Graphics& g, float cx, float cy, float s, Color c, int waves,
                            bool muted) {
    PointF p[6] = {PointF(cx - 8 * s, cy - 3.5f * s), PointF(cx - 4 * s, cy - 3.5f * s),
                   PointF(cx + 2 * s, cy - 8.5f * s), PointF(cx + 2 * s, cy + 8.5f * s),
                   PointF(cx - 4 * s, cy + 3.5f * s), PointF(cx - 8 * s, cy + 3.5f * s)};
    SolidBrush b(c);
    g.FillPolygon(&b, p, 6);
    Pen pen(c, 1.6f * s);
    if (muted) {
        g.DrawLine(&pen, cx + 4 * s, cy - 4 * s, cx + 10 * s, cy + 4 * s);
        g.DrawLine(&pen, cx + 10 * s, cy - 4 * s, cx + 4 * s, cy + 4 * s);
        return;
    }
    for (int i = 1; i <= waves; i++) {
        float r = (2.5f + 3.2f * i) * s;
        g.DrawArc(&pen, cx - r + 1 * s, cy - r, 2 * r, 2 * r, -45.0f, 90.0f);
    }
}

static void DrawTabIcons(Graphics& g, float edgeL, float s, float topY, float k) {
    Color on = Ca(255, 255, 255, 255, k);
    Color off = Ca(255, 130, 130, 136, k);
    float y = 17 * s + topY;
    g_tabHome = g_tabCam = g_tabCal = g_tabVol = RectF();
    static const int order[4] = {0, 2, 1, 3};  // home, calendar, camera, volume
    int slot = 0;
    for (int n = 0; n < 4; n++) {
        int tab = order[n];
        if (!TabEnabled(tab)) continue;
        float cx = edgeL + (30 + 33 * slot) * s;
        slot++;
        Color c = g_tab == tab ? on : off;
        RectF hit(cx - 16 * s, 0, 32 * s, 34 * s);
        if (tab == 0) {
            DrawHomeIcon(g, cx, y, s, c);
            g_tabHome = hit;
        } else if (tab == 2) {
            DrawClockIcon(g, cx, y, s, c);
            g_tabCal = hit;
        } else if (tab == 1) {
            DrawCameraIcon(g, cx, y, s, c);
            g_tabCam = hit;
        } else {
            DrawSpeakerIcon(g, cx, y, s, c, 1, false);
            g_tabVol = hit;
        }
    }
}

static void DrawPageHeader(Graphics& g, float edgeL, float edgeR, float s, float k) {
    DrawTabIcons(g, edgeL, s, 0, k);
    float gx = edgeR - 31 * s;
    SolidBrush bg(Ca(255, 255, 255, 255, k * 0.13f));
    g.FillEllipse(&bg, gx - 15 * s, 2.5f * s, 30 * s, 30 * s);
    DrawGearIcon(g, gx, 17.5f * s, 9 * s, Ca(255, 235, 235, 240, k), s);
    g_gearRect = RectF(gx - 16 * s, 0, 32 * s, 34 * s);
}

static void DrawCalendarPage(Graphics& g, float xL, float s, float k) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    Color white = Ca(255, 255, 255, 255, k);
    Color red = Ca(255, 255, 69, 58, k);
    auto center = [&](const wchar_t* text, Gdiplus::Font* f, float x, float y, float w, Color c) {
        float h = f->GetSize() * 1.35f;
        DrawTextAt(g, text, f, RectF(xL + x * s - w * s / 2, y * s - h / 2, w * s, h), c,
                   StringAlignmentCenter);
    };

    WCHAR buf[32];
    if (g_settings.clock24Hour) {
        swprintf(buf, 32, L"%d:%02d", now.wHour, now.wMinute);
    } else {
        int h12 = now.wHour % 12;
        if (h12 == 0) h12 = 12;
        swprintf(buf, 32, L"%d:%02d", h12, now.wMinute);
    }
    center(buf, g_fonts.clock.get(), 118, 161, 240, white);

    MonthLabel(now.wMonth, buf, 32);
    DrawTextAt(g, buf, g_fonts.title.get(), RectF(xL + 261 * s, 42 * s, 200 * s, 24 * s), red);

    const bool sundayFirst = WeekStartsOnSunday();
    for (int i = 0; i < 7; i++) {
        int dow = sundayFirst ? i : (i + 1) % 7;  // 0 = Sunday
        center(WeekdayLabel(dow), g_fonts.cal.get(), 280 + i * 68.5f, 81, 66, white);
    }

    SYSTEMTIME first = {};
    first.wYear = now.wYear;
    first.wMonth = now.wMonth;
    first.wDay = 1;
    FILETIME ft;
    SystemTimeToFileTime(&first, &ft);
    FileTimeToSystemTime(&ft, &first);
    int offset = sundayFirst ? first.wDayOfWeek : (first.wDayOfWeek + 6) % 7;
    static const int lengths[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int len = lengths[now.wMonth - 1];
    bool leap = (now.wYear % 4 == 0 && now.wYear % 100 != 0) || now.wYear % 400 == 0;
    if (now.wMonth == 2 && leap) len = 29;

    for (int d = 1; d <= len; d++) {
        int cell = offset + d - 1;
        float x = 280 + (cell % 7) * 68.5f;
        float y = 115 + (cell / 7) * 30.3f;
        if (d == now.wDay) {
            SolidBrush b(red);
            g.FillEllipse(&b, xL + (x - 14) * s, (y - 14) * s, 28 * s, 28 * s);
        }
        swprintf(buf, 32, L"%d", d);
        center(buf, g_fonts.cal.get(), x, y, 44, white);
    }
}

static std::map<std::wstring, std::unique_ptr<Bitmap>> g_appIcons;

static Bitmap* AppIcon(const std::wstring& path) {
    auto it = g_appIcons.find(path);
    if (it != g_appIcons.end()) return it->second.get();
    std::unique_ptr<Bitmap> out;
    HICON icon = nullptr;
    UINT id = 0;
    if (PrivateExtractIconsW(path.c_str(), 0, 48, 48, &icon, &id, 1, 0) == 1 && icon) {
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = 48;
        bi.bmiHeader.biHeight = -48;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        void* bits = nullptr;
        HDC dc = CreateCompatibleDC(nullptr);
        HBITMAP dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (dib && bits) {
            HGDIOBJ old = SelectObject(dc, dib);
            DrawIconEx(dc, 0, 0, icon, 48, 48, 0, nullptr, DI_NORMAL);
            GdiFlush();
            Bitmap view(48, 48, 48 * 4, PixelFormat32bppPARGB, (BYTE*)bits);
            out.reset(new Bitmap(48, 48, PixelFormat32bppPARGB));
            Graphics gg(out.get());
            gg.DrawImage(&view, Rect(0, 0, 48, 48));
            SelectObject(dc, old);
        }
        if (dib) DeleteObject(dib);
        DeleteDC(dc);
        DestroyIcon(icon);
    }
    Bitmap* result = out.get();
    g_appIcons[path] = std::move(out);
    return result;
}

static void DrawMicIcon(Graphics& g, float cx, float cy, float s, Color c) {
    FillRound(g, RectF(cx - 3.5f * s, cy - 9 * s, 7 * s, 12 * s), 3.5f * s, c);
    Pen pen(c, 1.7f * s);
    g.DrawArc(&pen, cx - 6.5f * s, cy - 6 * s, 13 * s, 12 * s, 0.0f, 180.0f);
    g.DrawLine(&pen, cx, cy + 6 * s, cx, cy + 9.5f * s);
}

static void DrawHeadphoneIcon(Graphics& g, float cx, float cy, float s, Color c) {
    Pen pen(c, 2.0f * s);
    g.DrawArc(&pen, cx - 8.5f * s, cy - 8.5f * s, 17 * s, 17 * s, 180.0f, 180.0f);
    g.DrawLine(&pen, cx - 8.5f * s, cy, cx - 8.5f * s, cy + 3 * s);
    g.DrawLine(&pen, cx + 8.5f * s, cy, cx + 8.5f * s, cy + 3 * s);
    FillRound(g, RectF(cx - 9.5f * s, cy + 1 * s, 5 * s, 8 * s), 2 * s, c);
    FillRound(g, RectF(cx + 4.5f * s, cy + 1 * s, 5 * s, 8 * s), 2 * s, c);
}

static void DrawVolumeRow(Graphics& g, int i, const AudioRow& row, float y, float xL, float s,
                          float k) {
    Color white = Ca(255, 255, 255, 255, k);
    Color gray = Ca(255, 135, 135, 140, k);
    float cy = y * s;
    float ix = xL + 34 * s;
    std::wstring label;
    if (i == 0) {
        DrawHeadphoneIcon(g, ix, cy, s, white);
        label = T().output;
    } else if (i == 1) {
        DrawMicIcon(g, ix, cy, s, white);
        label = T().input;
    } else {
        Bitmap* icon = AppIcon(row.key);
        if (icon) {
            ImageAttributes ia;
            ColorMatrix cm;
            memset(&cm, 0, sizeof(cm));
            for (int n = 0; n < 5; n++) cm.m[n][n] = 1.0f;
            cm.m[3][3] = k;
            ia.SetColorMatrix(&cm);
            g.DrawImage(icon, RectF(ix - 11 * s, cy - 11 * s, 22 * s, 22 * s), 0.0f, 0.0f, 48.0f,
                        48.0f, UnitPixel, &ia);
        }
        label = row.name;
    }
    DrawTextAt(g, label, g_fonts.title.get(), RectF(xL + 53 * s, cy - 12 * s, 205 * s, 24 * s),
               white);

    DrawSpeakerIcon(g, xL + 275 * s, cy, 0.85f * s, gray, 2, row.mute);
    g_volMute[i] = RectF(xL + 262 * s, cy - 14 * s, 28 * s, 28 * s);

    float x0 = xL + 299 * s, w = 248 * s;
    g_volTrack[i] = RectF(x0, cy - 14 * s, w, 28 * s);
    FillRound(g, RectF(x0, cy - 2 * s, w, 4 * s), 2 * s, Ca(255, 80, 80, 84, k));
    float v = std::clamp(row.volume, 0.0f, 1.0f);
    if (v > 0.01f) {
        FillRound(g, RectF(x0, cy - 2 * s, w * v, 4 * s), 2 * s,
                  row.mute ? gray : Ca(255, 138, 180, 188, k));
    }
    float d = (g_volDrag == i ? 22.0f : 18.0f) * s;
    SolidBrush knob(white);
    g.FillEllipse(&knob, x0 + w * v - d / 2, cy - d / 2, d, d);

    WCHAR pct[16];
    swprintf(pct, 16, L"%d%%", (int)std::lround(v * 100));
    DrawTextAt(g, pct, g_fonts.value.get(), RectF(xL + 545 * s, cy - 11 * s, 62 * s, 22 * s),
               gray, StringAlignmentFar);

    RectF box(xL + 611 * s, cy - 17 * s, 248 * s, 34 * s);
    g_volBox[i] = box;
    GraphicsPath bp;
    AddRoundRect(bp, box, 8 * s);
    Pen border(Ca(255, 255, 255, 255, k * 0.2f), 1.0f * s);
    g.DrawPath(&border, &bp);
    float bx = box.X + 19 * s;
    RectF text(box.X + 32 * s, cy - 10.5f * s, box.Width - 58 * s, 21 * s);
    if (i < 2) {
        if (i == 0) DrawHeadphoneIcon(g, bx, cy, 0.8f * s, gray);
        else DrawMicIcon(g, bx, cy, 0.8f * s, gray);
        DrawTextAt(g, row.present ? row.device : T().noDevice, g_fonts.value.get(), text,
                   white);
        Pen chev(gray, 1.5f * s);
        float ax = box.X + box.Width - 14 * s;
        g.DrawLine(&chev, ax - 3.5f * s, cy - 2.5f * s, ax, cy - 6 * s);
        g.DrawLine(&chev, ax, cy - 6 * s, ax + 3.5f * s, cy - 2.5f * s);
        g.DrawLine(&chev, ax - 3.5f * s, cy + 2.5f * s, ax, cy + 6 * s);
        g.DrawLine(&chev, ax, cy + 6 * s, ax + 3.5f * s, cy + 2.5f * s);
    } else {
        Pen arrow(gray, 1.7f * s);
        g.DrawLine(&arrow, bx - 6 * s, cy - 8 * s, bx + 6 * s, cy - 8 * s);
        g.DrawLine(&arrow, bx, cy - 4 * s, bx, cy + 8 * s);
        g.DrawLine(&arrow, bx - 5 * s, cy + 1 * s, bx, cy - 4 * s);
        g.DrawLine(&arrow, bx, cy - 4 * s, bx + 5 * s, cy + 1 * s);
        DrawTextAt(g, T().keepOutput, g_fonts.value.get(), text, gray);
    }
}

static void DrawVolumePage(Graphics& g, float xL, float s, float k) {
    Color white = Ca(255, 255, 255, 255, k);
    Color gray = Ca(255, 135, 135, 140, k);
    for (int i = 0; i < 2 + kMaxApps; i++) {
        g_volTrack[i] = g_volMute[i] = g_volBox[i] = RectF();
    }
    auto section = [&](const wchar_t* name, float y) {
        PointF p[3] = {PointF(xL + 24 * s, (y - 3) * s), PointF(xL + 34 * s, (y - 3) * s),
                       PointF(xL + 29 * s, (y + 4) * s)};
        SolidBrush b(gray);
        g.FillPolygon(&b, p, 3);
        DrawTextAt(g, name, g_fonts.title.get(),
                   RectF(xL + 41 * s, (y - 12) * s, 180 * s, 24 * s), white);
    };
    auto column = [&](const wchar_t* name, float x, float y) {
        DrawTextAt(g, name, g_fonts.value.get(),
                   RectF(xL + (x - 120) * s, (y - 11) * s, 240 * s, 22 * s), gray,
                   StringAlignmentCenter);
    };
    section(T().system, 61);
    column(T().volume, 408, 61);
    column(T().device, 739, 61);
    DrawVolumeRow(g, 0, g_audio.out, 106, xL, s, k);
    DrawVolumeRow(g, 1, g_audio.in, 159, xL, s, k);
    section(T().apps, 214);
    column(T().routeTo, 739, 214);
    int n = std::min((int)g_audio.apps.size(), g_settings.maxApps);
    for (int i = 0; i < n; i++) {
        DrawVolumeRow(g, 2 + i, g_audio.apps[i], 259 + 45.0f * i, xL, s, k);
    }
    if (n == 0) {
        DrawTextAt(g, T().noApps, g_fonts.value.get(),
                   RectF(xL + 53 * s, 248 * s, 500 * s, 22 * s), gray);
    }
}

static void DrawCameraPage(Graphics& g, float edgeL, float edgeR, float H, float s, float k) {
    DrawPageHeader(g, edgeL, edgeR, s, k);

    RectF r(edgeL + 20 * s, 45 * s, edgeR - edgeL - 40 * s, H - 65 * s);
    g_camRect = r;
    if (r.Width < 20 || r.Height < 20) return;
    GraphicsPath rp;
    AddRoundRect(rp, r, 22 * s);
    SolidBrush back(Ca(255, 29, 29, 30, k));
    g.FillPath(&back, &rp);

    int state = g_camState;
    if (state == 2) {
        std::lock_guard<std::mutex> lk(g_camMtx);
        if (g_camW > 0 && g_camPixels.size() >= (size_t)g_camW * g_camH * 4) {
            Bitmap frame(g_camW, g_camH, g_camW * 4, PixelFormat32bppRGB, g_camPixels.data());
            ImageAttributes ia;
            ColorMatrix cm;
            memset(&cm, 0, sizeof(cm));
            for (int i = 0; i < 5; i++) cm.m[i][i] = 1.0f;
            cm.m[3][3] = k;
            ia.SetColorMatrix(&cm);
            TextureBrush brush(&frame, Rect(0, 0, g_camW, g_camH), &ia);
            brush.SetWrapMode(WrapModeTileFlipXY);
            float zoom = std::max(r.Width / g_camW, r.Height / g_camH);
            float dx = r.X + (r.Width - g_camW * zoom) / 2;
            float dy = r.Y + (r.Height - g_camH * zoom) / 2;
            if (g_settings.cameraMirror) {
                brush.TranslateTransform(dx + g_camW * zoom, dy);
                brush.ScaleTransform(-zoom, zoom);
            } else {
                brush.TranslateTransform(dx, dy);
                brush.ScaleTransform(zoom, zoom);
            }
            GraphicsState st = g.Save();
            g.SetInterpolationMode(InterpolationModeBilinear);
            g.FillPath(&brush, &rp);
            g.Restore(st);
            return;
        }
    }

    float cx = r.X + r.Width / 2, cy = r.Y + r.Height / 2;
    DrawCameraIcon(g, cx, cy, 1.7f * s, Ca(255, 100, 100, 104, k));
    if (state == 1 || state == 3) {
        const wchar_t* msg = state == 1 ? T().camOpening : T().camFailed;
        DrawTextAt(g, msg, g_fonts.sub.get(), RectF(r.X, cy + 28 * s, r.Width, 22 * s),
                   Ca(255, 150, 150, 156, k), StringAlignmentCenter);
    }
}

static void DrawExpanded(Graphics& g, float xL, float edgeL, float edgeR, float s, float k,
                         float kTop, float topY) {
    auto rc = [&](float x, float y, float w, float h) {
        return RectF(xL + x * s, y * s, w * s, h * s);
    };
    Color white = Ca(255, 255, 255, 255, k);
    Color gray = Ca(255, 160, 160, 168, k);
    Color muted = Ca(255, (g_acc[0] + 160) / 2, (g_acc[1] + 160) / 2, (g_acc[2] + 168) / 2, k);
    Color accent = Accent(0.0f, k);
    Color accentSoft = Accent(0.12f, k);
    Color ctrl = g_ui.active ? Accent(0.82f, k) : white;

    DrawTabIcons(g, edgeL, s, topY, kTop);

    if (g_settings.showBatteryInPanel) {
    WCHAR buf[32];
    if (g_batt >= 0) swprintf(buf, 32, L"%d%%", g_batt);
    else swprintf(buf, 32, L"AC");
    DrawTextAt(g, buf, g_fonts.value.get(), rc(226, 7, 88, 22), white, StringAlignmentFar);
    {
        Color shell = Ca(255, 120, 120, 126, k);
        Pen outline(shell, 1.5f * s);
        GraphicsPath bp;
        AddRoundRect(bp, rc(317, 9, 33, 17), 6 * s);
        g.DrawPath(&outline, &bp);
        FillRound(g, rc(351.5f, 14, 2.5f, 7), 1.2f * s, shell);
        if (g_batt >= 0) {
            Color fc = g_charging ? Ca(255, 48, 209, 88, k)
                                  : (g_batt <= 20 ? Ca(255, 255, 69, 58, k) : white);
            RectF fill = rc(319.5f, 11.5f, 28.0f * g_batt / 100.0f, 12);
            if (fill.Width > 1) FillRound(g, fill, 4 * s, fc);
        }
        if (g_charging) DrawBolt(g, xL + 334 * s, 17.5f * s, s, k);
    }
    }
    DrawGearIcon(g, edgeR - (EW - 379) * s, 17.5f * s + topY, 9 * s,
                 Ca(255, 235, 235, 240, kTop), s);
    g_gearRect = RectF(edgeR - (EW - 379) * s - 16 * s, 0, 32 * s, 34 * s);

    std::wstring title = g_ui.active ? (g_ui.title.empty() ? T().unknownTitle : g_ui.title)
                                     : T().nothingPlaying;
    DrawTextAt(g, title, g_fonts.title.get(), rc(150, 35, 245, 25), white);
    std::wstring artist = !g_ui.active ? T().artistHint
                          : (g_ui.artist.empty() ? T().unknownArtist : g_ui.artist);
    DrawTextAt(g, artist, g_fonts.sub.get(), rc(150, 65, 245, 19), g_ui.active ? muted : gray);

    bool seekable = g_ui.active && g_ui.canSeek && g_ui.dur > 0;
    float grow = (float)g_barGrow;
    float th = 4.0f + 3.5f * grow;
    RectF track = rc(153, 107 - th / 2, 223, th);
    g_seekHit = rc(153, 95, 223, 24);
    FillRound(g, track, track.Height / 2, Ca(255, 255, 255, 255, k * (0.16f + 0.06f * grow)));
    WCHAR t1[16] = L"0:00", t2[16] = L"0:00";
    if (g_ui.active && g_ui.dur > 0) {
        float ratio = (float)std::clamp(g_barRatio, 0.0, 1.0);
        double pos = g_dragging ? g_dragRatio * g_ui.dur : CurrentPos();
        float knobX = track.X + track.Width * ratio;
        float knobY = track.Y + track.Height / 2;
        if (ratio > 0.002f) {
            RectF fill = track;
            fill.Width = std::max(track.Height, track.Width * ratio);
            FillRound(g, fill, track.Height / 2, grow > 0.01f ? Accent(0.35f * grow, k) : accent);
        }
        if (seekable) {
            if (grow > 0.01f) {
                float hd = 24.0f * grow * s;
                SolidBrush halo(Accent(0.3f, k * 0.28f * grow));
                g.FillEllipse(&halo, knobX - hd / 2, knobY - hd / 2, hd, hd);
            }
            if (g_barPulse < 1.0) {
                float u = (float)g_barPulse;
                float pd = (12.0f + 26.0f * u) * s;
                Pen ring(Accent(0.5f, k * (1.0f - u)), 2.0f * s);
                g.DrawEllipse(&ring, knobX - pd / 2, knobY - pd / 2, pd, pd);
            }
            float d = (8.0f + 6.0f * grow) * s;
            SolidBrush knob(white);
            g.FillEllipse(&knob, knobX - d / 2, knobY - d / 2, d, d);
        }
        FmtTime(pos, t1, 16);
        FmtTime(g_ui.dur, t2, 16);

        if (g_dragging && grow > 0.05f) {
            float bw = 48.0f * s, bh = 19.0f * s;
            float bx = std::clamp(knobX - bw / 2, track.X, track.X + track.Width - bw);
            float by = knobY - (14.0f + 14.0f * grow) * s;
            FillRound(g, RectF(bx, by, bw, bh), bh / 2, Ca(255, 245, 245, 248, k * grow));
            DrawTextAt(g, t1, g_fonts.small.get(), RectF(bx - 4 * s, by + 1.5f * s, bw + 8 * s, bh),
                       Ca(255, 10, 10, 12, k * grow), StringAlignmentCenter);
        }
    }
    DrawTextAt(g, t1, g_fonts.small.get(), rc(150, 118, 85, 17), accentSoft);
    DrawTextAt(g, t2, g_fonts.small.get(), rc(294, 118, 85, 17), accentSoft, StringAlignmentFar);

    float cy = 153 * s;
    float cxs[3] = {xL + 172 * s, xL + 264 * s, xL + 356 * s};
    for (int i = 0; i < 3; i++) {
        g_btn[i] = RectF(cxs[i] - 24 * s, cy - 18 * s, 48 * s, 36 * s);
    }
    DrawSeekIcon(g, cxs[0], cy, 10.0f * s, ctrl, false);
    DrawPlayIcon(g, cxs[1], cy, 8.5f * s, ctrl, g_ui.active && g_ui.playing);
    DrawSeekIcon(g, cxs[2], cy, 10.0f * s, ctrl, true);
}

// ---------------------------------------------------------------------------
// Collapsed content
// ---------------------------------------------------------------------------

static void DrawDot(Graphics& g, float cx, float cy, float r, int R, int G, int B, float k) {
    SolidBrush glow(Ca(90, R, G, B, k));
    g.FillEllipse(&glow, cx - r * 1.9f, cy - r * 1.9f, r * 3.8f, r * 3.8f);
    SolidBrush dot(Ca(255, R, G, B, k));
    g.FillEllipse(&dot, cx - r, cy - r, r * 2, r * 2);
}

static void DrawCollapsed(Graphics& g, float xL, float xR, float H, float s, float k,
                          bool withArt) {
    float H0 = g_settings.height * s;
    float ar = H0 - 12 * s;
    if (withArt && g_ui.active && g_settings.showCollapsedArt) {
        DrawArt(g, RectF(xL + 10 * s, (H - ar) / 2, ar, ar), 5 * s, k);
    }

    float aMic = (float)g_aMic, aCam = (float)g_aCam;
    float dots = std::max(aMic, aCam);

    // Sound bars sit where the privacy dots appear, so they step aside for them.
    float barsK = k * (1.0f - dots);
    if (g_ui.active && g_settings.showSoundBars && barsK > 0.01f) {
        const int N = 5;
        float bw = 2.5f * s, gap = 2.0f * s;
        float total = N * bw + (N - 1) * gap;
        float x0 = xR - 14 * s - total;
        float maxh = H0 - 14 * s;
        double t = GetTickCount64() / 1000.0;
        SolidBrush b(Ca(255, 255, 255, 255, barsK));
        for (int i = 0; i < N; i++) {
            float f = g_ui.playing
                          ? (float)(0.3 + 0.7 * (0.5 + 0.5 * std::sin(t * 6.0 + i * 1.7)))
                          : 0.0f;
            float h = std::max(bw, maxh * f);
            g.FillRectangle(&b, x0 + i * (bw + gap), (H - h) / 2, bw, h);
        }
    }

    if (dots > 0.01f) {
        float r = 3.8f * s;
        float cy = H / 2;
        float camX = xR - 16.0f * s - r;
        // The microphone dot slides left when the camera dot appears next to it.
        float micX = camX - aCam * (2 * r + 6.0f * s);
        if (aCam > 0.01f) DrawDot(g, camX, cy, r, 52, 199, 89, k * aCam);
        if (aMic > 0.01f) DrawDot(g, micX, cy, r, 255, 149, 0, k * aMic);
    }
}

// ---------------------------------------------------------------------------
// Notification panel
// ---------------------------------------------------------------------------

static std::wstring Initials(const std::wstring& name) {
    std::wstring out;
    bool start = true;
    for (wchar_t c : name) {
        if (c == L' ') {
            start = true;
        } else if (start) {
            out += c;
            start = false;
            if (out.size() == 2) break;
        }
    }
    if (!out.empty()) CharUpperBuffW(&out[0], (DWORD)out.size());
    return out;
}

static void DrawNotification(Graphics& g, float xL, float s, float k) {
    auto rc = [&](float x, float y, float w, float h) {
        return RectF(xL + x * s, y * s, w * s, h * s);
    };
    Color white = Ca(255, 255, 255, 255, k);
    Color soft = Ca(255, 215, 215, 220, k);
    Color gray = Ca(255, 150, 150, 156, k);

    SolidBrush circle(Ca(255, 99, 99, 104, k));
    g.FillEllipse(&circle, rc(22.5f, 36.5f, 49, 49));
    DrawTextAt(g, Initials(g_notif.app), g_fonts.avatar.get(), rc(17, 47, 60, 30), white,
               StringAlignmentCenter);
    if (g_notifLogo) {
        ImageAttributes ia;
        ColorMatrix cm;
        memset(&cm, 0, sizeof(cm));
        for (int i = 0; i < 5; i++) cm.m[i][i] = 1.0f;
        cm.m[3][3] = k;
        ia.SetColorMatrix(&cm);
        g.DrawImage(g_notifLogo.get(), rc(55, 68, 19, 19), 0.0f, 0.0f,
                    (REAL)g_notifLogo->GetWidth(), (REAL)g_notifLogo->GetHeight(), UnitPixel, &ia);
    }

    DrawTextAt(g, g_notif.title, g_fonts.nTitle.get(), rc(87, 38, 315, 21), white);
    DrawTextAt(g, T().now, g_fonts.small.get(), rc(402, 40, 60, 17), gray, StringAlignmentFar);
    DrawTextAt(g, g_notif.body, g_fonts.nBody.get(), rc(87, 65, 375, 20), soft);

    RectF track = rc(25, 99, 434, 3);
    FillRound(g, track, 1.5f * s, Ca(255, 255, 255, 255, k * 0.18f));
    float ratio = (float)std::clamp(g_notifElapsed / g_settings.notificationSeconds, 0.0, 1.0);
    if (ratio > 0.005f) {
        RectF fill = track;
        fill.Width = track.Width * ratio;
        FillRound(g, fill, 1.5f * s, Ca(255, 180, 180, 186, k));
    }
}

// ---------------------------------------------------------------------------
// Side-expanded toasts: Copy, Charging, Volume & Brightness HUD
// ---------------------------------------------------------------------------

static void DrawCopyToast(Graphics& g, float xL, float xR, float H, float s, float k) {
    double elapsed = g_copyStart ? (GetTickCount64() - g_copyStart) / 1000.0 : 10.0;
    float tick = (float)std::clamp((elapsed - 0.06) / 0.25, 0.0, 1.0);
    float cy = H / 2.0f;
    float ix = xL + 22.0f * s;
    const float u = 1.3f;  // the tick stands alone now, so draw it a bit larger

    PointF a(ix - 3.8f * s * u, cy + 0.2f * s * u), b(ix - 1.0f * s * u, cy + 2.9f * s * u),
        c(ix + 4.1f * s * u, cy - 2.7f * s * u);
    Pen pen(Ca(255, 255, 255, 255, k), 2.2f * s);
    pen.SetLineJoin(LineJoinRound);
    pen.SetStartCap(LineCapRound);
    pen.SetEndCap(LineCapRound);
    if (tick > 0) {
        float u = std::min(1.0f, tick / 0.4f);
        g.DrawLine(&pen, a, PointF(a.X + (b.X - a.X) * u, a.Y + (b.Y - a.Y) * u));
    }
    if (tick > 0.4f) {
        float u = (tick - 0.4f) / 0.6f;
        g.DrawLine(&pen, b, PointF(b.X + (c.X - b.X) * u, b.Y + (c.Y - b.Y) * u));
    }

    DrawTextAt(g, T().copied, g_fonts.toast.get(),
               RectF(xR - 118.0f * s, cy - 8.5f * s, 104.0f * s, 18.0f * s),
               Ca(255, 255, 255, 255, k), StringAlignmentFar);
}

static void DrawChargeToast(Graphics& g, float xL, float xR, float H, float s, float k) {
    float cy = H / 2.0f;
    DrawTextAt(g, T().charging, g_fonts.toast.get(),
               RectF(xL + 14.0f * s, cy - 8.5f * s, 100.0f * s, 18.0f * s),
               Ca(255, 255, 255, 255, k), StringAlignmentNear);

    WCHAR pctBuf[16];
    if (g_batt >= 0) swprintf(pctBuf, 16, L"%d%%", g_batt);
    else swprintf(pctBuf, 16, L"AC");

    float bxW = 24.0f * s;
    float bxH = 12.0f * s;
    float battX = xR - 16.0f * s - bxW;
    float battY = cy - bxH / 2.0f;

    Color shell = Ca(255, 210, 210, 216, k);
    Pen outline(shell, 1.3f * s);
    GraphicsPath bp;
    AddRoundRect(bp, RectF(battX, battY, bxW, bxH), 3.5f * s);
    g.DrawPath(&outline, &bp);
    FillRound(g, RectF(battX + bxW + 1.0f * s, cy - 2.3f * s, 2.0f * s, 4.6f * s), 1.0f * s,
              shell);

    if (g_batt >= 0) {
        float ratio = std::clamp(g_batt / 100.0f, 0.0f, 1.0f);
        Color fc = g_charging ? Ca(255, 48, 209, 88, k) : Ca(255, 235, 235, 240, k);
        float pad = 1.8f * s;
        float fillW = std::max(0.0f, (bxW - pad * 2.0f) * ratio);
        if (fillW > 0.5f) {
            FillRound(g, RectF(battX + pad, battY + pad, fillW, bxH - pad * 2.0f), 2.0f * s, fc);
        }
    }
    if (g_charging) {
        DrawBolt(g, battX + bxW / 2.0f, cy, 0.72f * s, k);
    }

    DrawTextAt(g, pctBuf, g_fonts.toast.get(),
               RectF(battX - 54.0f * s, cy - 8.5f * s, 48.0f * s, 18.0f * s),
               Ca(255, 255, 255, 255, k), StringAlignmentFar);
}

static void DrawSingleHud(Graphics& g, float xL, float xR, float H, float s, float k,
                          bool isVol, const HudBarState& st) {
    float cy = H / 2.0f - (1.0f - k) * 5.0f * s;
    float ix = xL + 22.0f * s;

    if (isVol) {
        DrawSpeakerIcon(g, ix - 2.0f * s, cy, 0.85f * s,
                        Ca(255, 255, 255, 255, k), st.value > 0.5f ? 2 : 1, st.muted);
    } else {
        DrawSunIcon(g, ix, cy, 0.9f * s, Ca(255, 255, 255, 255, k));
    }

    WCHAR label[16];
    int pct = st.muted ? 0 : (int)std::lround(std::clamp(st.animValue, 0.0f, 1.0f) * 100.0f);
    swprintf(label, 16, L"%d%%", pct);
    float pctW = 42.0f * s;
    float barX = xL + 42.0f * s;
    float barEnd = xR - 14.0f * s - pctW - 6.0f * s;
    float barW = std::max(34.0f * s, barEnd - barX);
    float barH = 5.0f * s;

    FillRound(g, RectF(barX, cy - barH / 2.0f, barW, barH), barH / 2.0f,
              Ca(255, 255, 255, 255, k * 0.22f));
    float fillRatio = st.muted ? 0.0f : std::clamp(st.animValue, 0.0f, 1.0f);
    if (fillRatio > 0.005f) {
        float fillW = std::max(barH, barW * fillRatio);
        Color fc = isVol ? Ca(255, 112, 184, 255, k) : Ca(255, 255, 214, 10, k);
        FillRound(g, RectF(barX, cy - barH / 2.0f, fillW, barH), barH / 2.0f, fc);
    }

    DrawTextAt(g, label, g_fonts.toast.get(),
               RectF(xR - 14.0f * s - pctW, cy - 8.5f * s, pctW, 18.0f * s),
               Ca(255, 255, 255, 255, k), StringAlignmentFar);
}

// ---------------------------------------------------------------------------
// Snap layout bar (clean layout without bottom-corner accent strokes)
// ---------------------------------------------------------------------------

static RectF SnapSlotRect(int i, float xL, float s) {
    const SnapSlot& z = kSnapSlots[i];
    float w = z.cols == 2 ? (kSnapGroupW - kSnapSlotGap) / 2 : kSnapGroupW;
    float h = z.rows == 2 ? (kSnapGroupH - kSnapSlotGap) / 2 : kSnapGroupH;
    float total = kSnapGroupW * 5 + kSnapGroupGap * 4;
    float x = (SW - total) / 2 + z.group * (kSnapGroupW + kSnapGroupGap) +
              z.col * (w + kSnapSlotGap);
    float y = (SH - kSnapGroupH) / 2 + z.row * (h + kSnapSlotGap);
    return RectF(xL + x * s, y * s, w * s, h * s);
}

static float EaseOutCubic(float t) {
    t = 1.0f - std::clamp(t, 0.0f, 1.0f);
    return 1.0f - t * t * t;
}

// Borderless tiles: each layout sits on a faint rounded plate and tiles fade in one
// layout after another. The tile under the cursor only becomes brighter.
static void DrawSnapPicker(Graphics& g, float cx, float s, float k) {
    float xL = cx - SW * s / 2.0f;
    float reveal = (float)g_snapReveal;
    float total = kSnapGroupW * 5 + kSnapGroupGap * 4;
    float groupE[5];
    for (int grp = 0; grp < 5; grp++) {
        groupE[grp] = EaseOutCubic(reveal * 1.55f - 0.11f * grp);
    }

    for (int grp = 0; grp < 5; grp++) {
        float e = groupE[grp];
        if (e <= 0.001f) continue;
        float gx = xL + ((SW - total) / 2 + grp * (kSnapGroupW + kSnapGroupGap)) * s;
        float gy = ((SH - kSnapGroupH) / 2) * s;
        RectF plate(gx, gy, kSnapGroupW * s, kSnapGroupH * s);
        plate.Inflate(4.0f * s, 4.0f * s);
        FillRound(g, plate, 11.0f * s, Ca(255, 255, 255, 255, k * e * 0.07f));
    }

    for (int i = 0; i < kSnapZoneCount; i++) {
        const SnapSlot& z = kSnapSlots[i];
        float e = groupE[z.group];
        if (e <= 0.001f) continue;
        float h = (float)g_snapHoverAnim[i];

        RectF r = SnapSlotRect(i, xL, s);
        float sc = 0.88f + 0.12f * e;  // entrance only: hovering never changes the size
        float mx = r.X + r.Width / 2;
        float my = r.Y + r.Height / 2 + (1.0f - e) * 5.0f * s;
        RectF rr(mx - r.Width * sc / 2, my - r.Height * sc / 2, r.Width * sc, r.Height * sc);
        float rad = 6.5f * s;

        FillRound(g, rr, rad, Ca(255, 255, 255, 255, k * e * (0.17f + 0.30f * h)));

        if (z.cols == 1 && z.rows == 1) {  // full screen: corner brackets
            Pen br(Ca(255, 255, 255, 255, k * e * (0.5f + 0.5f * h)), 1.7f * s);
            br.SetStartCap(LineCapRound);
            br.SetEndCap(LineCapRound);
            float in = 9.0f * s, len = 6.0f * s;
            float l = rr.X + in, t = rr.Y + in, rt = rr.GetRight() - in, b = rr.GetBottom() - in;
            g.DrawLine(&br, l, t + len, l, t);
            g.DrawLine(&br, l, t, l + len, t);
            g.DrawLine(&br, rt - len, t, rt, t);
            g.DrawLine(&br, rt, t, rt, t + len);
            g.DrawLine(&br, l, b - len, l, b);
            g.DrawLine(&br, l, b, l + len, b);
            g.DrawLine(&br, rt - len, b, rt, b);
            g.DrawLine(&br, rt, b, rt, b - len);
        }
    }
}

static int SnapZoneAt(POINT pt) {
    float s = SS();
    float xL = g_winW / 2.0f - SW * s / 2.0f;
    float x = (float)(pt.x - g_winX), y = (float)(pt.y - g_winY);
    for (int i = 0; i < kSnapZoneCount; i++) {
        const SnapSlot& z = kSnapSlots[i];
        RectF hit = SnapSlotRect(i, xL, s);
        float half = kSnapSlotGap * s / 2;
        hit.Inflate(half, half);
        if (z.row == 0) {
            hit.Height += hit.Y + 2 * s;
            hit.Y = -2 * s;
        }
        if (z.row == z.rows - 1) hit.Height += 12 * s;
        if (hit.Contains(x, y)) return i;
    }
    return -1;
}

static bool CanSnap(HWND w) {
    if (!w || w == g_hwnd || !IsWindow(w)) return false;
    LONG style = GetWindowLongW(w, GWL_STYLE);
    return (style & WS_THICKFRAME) && !(style & WS_CHILD);
}

static void PlaceWindowRect(HWND w, RECT to) {
    RECT outer, visible;
    if (GetWindowRect(w, &outer) &&
        SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &visible,
                                        sizeof(visible)))) {
        to.left -= std::max(0L, visible.left - outer.left);
        to.top -= std::max(0L, visible.top - outer.top);
        to.right += std::max(0L, outer.right - visible.right);
        to.bottom += std::max(0L, outer.bottom - visible.bottom);
    }
    if (!SetWindowPos(w, nullptr, to.left, to.top, to.right - to.left, to.bottom - to.top,
                      SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS)) {
        Wh_Log(L"Snap failed (%u). Admin windows can't be moved.", (unsigned)GetLastError());
    }
}

static void ApplySnap(HWND w, int zone) {
    if (!CanSnap(w) || zone < 0 || zone >= kSnapZoneCount) return;
    const SnapSlot& z = kSnapSlots[zone];
    if (z.cols == 1 && z.rows == 1) {
        ShowWindowAsync(w, SW_MAXIMIZE);
        return;
    }
    MONITORINFO mi = {sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi)) return;
    if (IsZoomed(w)) ShowWindowAsync(w, SW_RESTORE);

    RECT wa = mi.rcWork;
    LONG workW = wa.right - wa.left;
    LONG workH = wa.bottom - wa.top;
    RECT to;
    to.left = wa.left + workW * z.col / z.cols;
    to.right = wa.left + workW * (z.col + 1) / z.cols;
    to.top = wa.top + workH * z.row / z.rows;
    to.bottom = wa.top + workH * (z.row + 1) / z.rows;
    PlaceWindowRect(w, to);
}

// While a window is dragged, keep the cursor a few pixels below the top screen edge.
// Windows maximizes (and shows its blurred full-screen preview) only when the cursor
// reaches that edge, so the preview never appears; the notch stays reachable.
static bool g_clipActive = false;
static RECT g_clipRect = {};

static void ReleaseTopGuard() {
    if (g_clipActive) {
        ClipCursor(nullptr);
        g_clipActive = false;
    }
}

static void UpdateTopGuard() {
    bool want = g_settings.blockTopEdgeMaximize && g_dragWnd && !g_hidden &&
                (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    if (!want) {
        ReleaseTopGuard();
        return;
    }
    RECT vs;
    vs.left = GetSystemMetrics(SM_XVIRTUALSCREEN);
    vs.top = GetSystemMetrics(SM_YVIRTUALSCREEN);
    vs.right = vs.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    vs.bottom = vs.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (g_mon.top != vs.top) {  // the main monitor is not the top-most one: can't do this safely
        ReleaseTopGuard();
        return;
    }
    POINT pt;
    GetCursorPos(&pt);
    RECT r = vs;
    if (pt.x >= g_mon.left && pt.x < g_mon.right) {
        r.top = g_mon.top + std::max(3, (int)std::lround(3.0f * g_scale));
    }
    if (!g_clipActive || !EqualRect(&r, &g_clipRect)) {
        if (ClipCursor(&r)) {
            g_clipRect = r;
            g_clipActive = true;
        }
    }
}

// The snap bar opens only when the cursor is on the collapsed notch itself
// (plus a small margin), never merely because the dragged window is near the top.
static bool IsNearNotchForSnap(POINT pt, const RECT&) {
    float s = g_scale;
    float notchCenterX = (g_mon.left + g_mon.right) * 0.5f;
    float margin = g_settings.snapTriggerPx * s;
    float halfW = g_settings.width * 0.5f * s + margin;
    float y = (float)(pt.y - g_mon.top);
    return std::fabs((float)pt.x - notchCenterX) <= halfW && y >= -4.0f &&
           y <= g_settings.height * s + margin;
}

static void CALLBACK MoveSizeProc(HWINEVENTHOOK, DWORD event, HWND w, LONG idObject, LONG,
                                  DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || !w) return;
    if (event == EVENT_SYSTEM_MOVESIZESTART) {
        if (g_settings.snapLayouts && CanSnap(w)) {
            g_dragWnd = w;
            GetWindowRect(w, &g_dragStart);
            GetCursorPos(&g_dragFrom);
            g_dragMayResize =
                (g_dragFrom.x <= g_dragStart.left + 8 || g_dragFrom.x >= g_dragStart.right - 8 ||
                 g_dragFrom.y <= g_dragStart.top + 8 || g_dragFrom.y >= g_dragStart.bottom - 8);
            g_snapApplyAt = 0;
            UpdateTopGuard();
        }
    } else if (event == EVENT_SYSTEM_MOVESIZEEND && w == g_dragWnd) {
        POINT pt;
        GetCursorPos(&pt);
        bool cancelled = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
        int zone = g_snapOn ? SnapZoneAt(pt) : -1;
        if (zone >= 0 && zone < kSnapZoneCount && !cancelled) {
            g_snapTarget = w;
            g_snapZoneSel = zone;
            g_snapApplyAt = GetTickCount64() + (ULONGLONG)g_settings.snapApplyDelayMs;
        }
        g_dragWnd = nullptr;
        UpdateTopGuard();
        g_snapOn = false;
        g_snapHover = -1;
        g_dirty = true;
    }
}

static void UpdateSnap(POINT pt, ULONGLONG now) {
    if (g_snapApplyAt && now >= g_snapApplyAt) {
        g_snapApplyAt = 0;
        ApplySnap(g_snapTarget, g_snapZoneSel);
    }
    if (g_dragWnd && (!IsWindow(g_dragWnd) || !g_settings.snapLayouts)) {
        g_dragWnd = nullptr;
    }
    if (!g_dragWnd || (GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0) {
        if (g_snapOn || g_snapHover >= 0) g_dirty = true;
        g_dragWnd = nullptr;
        g_snapOn = false;
        g_snapHover = -1;
        return;
    }

    RECT r = {};
    GetWindowRect(g_dragWnd, &r);
    bool resized = (r.right - r.left != g_dragStart.right - g_dragStart.left) ||
                   (r.bottom - r.top != g_dragStart.bottom - g_dragStart.top);
    bool dragged = std::abs(pt.x - g_dragFrom.x) + std::abs(pt.y - g_dragFrom.y) > 8;
    bool nearNotch = dragged && !(g_dragMayResize && resized) && IsNearNotchForSnap(pt, r);

    if (!g_snapOn) {
        if (nearNotch) {
            g_snapOn = true;
            g_dirty = true;
        }
    } else {
        float ss = SS();
        float margin = 22.0f * g_scale;
        float barHalfW = SW * ss * 0.5f;
        float center = (g_mon.left + g_mon.right) * 0.5f;
        bool cursorOutside = (std::fabs((float)pt.x - center) > barHalfW + margin) ||
                             ((float)(pt.y - g_mon.top) > SH * ss + margin) ||
                             (pt.y < g_mon.top - 4);
        if (!nearNotch && cursorOutside) {
            g_snapOn = false;
            g_dirty = true;
        }
    }

    int hover = g_snapOn ? SnapZoneAt(pt) : -1;
    if (hover != g_snapHover) {
        g_snapHover = hover;
        g_dirty = true;
    }
}

// ---------------------------------------------------------------------------
// Main render
// ---------------------------------------------------------------------------

static void Render() {
    HWND hwnd = g_hwnd;
    if (!hwnd) return;

    float s = g_scale;
    float ss = SS();
    float F = g_settings.flareRadius * s;
    float smallW = std::max(std::max(EW, NW) * PS(), SW * ss);
    float smallH = std::max(EH * PS(), std::max(g_settings.height * s, SH * ss));
    bool big = g_tab != 0 || g_curW > smallW * 1.08 || g_curH > smallH * 1.08;
    float maxW = big ? std::max(std::max(CW, VW) * PS(), smallW) : smallW;
    float maxH = big ? std::max(CH * PS(), smallH) : smallH;
    int WW = (int)std::ceil(maxW * 1.04f + 2 * F);
    int WH = (int)std::ceil(maxH * 1.04f + 1);
    if (!EnsureSurface(WW, WH)) return;
    EnsureFonts();
    memset(g_surf.bits, 0, (size_t)WW * WH * 4);

    {
        Bitmap canvas(WW, WH, WW * 4, PixelFormat32bppPARGB, (BYTE*)g_surf.bits);
        Graphics g(&canvas);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);
        g.SetInterpolationMode(InterpolationModeHighQualityBilinear);

        float W = (float)g_curW, H = (float)g_curH;
        float cx = WW / 2.0f;
        float xL = cx - W / 2, xR = cx + W / 2;

        float H0 = g_settings.height * s;
        float sp = PS();
        float p = (float)std::clamp((g_curH - H0) / std::max(1.0f, NH * sp - H0), 0.0, 1.0);

        float baseR = g_settings.cornerRadius * s;
        float R = baseR + (28 * sp - baseR) * p;
        float snapMix = (float)std::clamp(g_aSnap, 0.0, 1.0);
        R += (12 * ss - R) * snapMix;
        R = std::min(R, std::min(W / 2, H));
        float Fl = std::min(F, H);

        GraphicsPath path;
        path.StartFigure();
        path.AddLine(xL - Fl, 0.0f, xR + Fl, 0.0f);
        if (Fl >= 0.5f) path.AddArc(xR, 0.0f, 2 * Fl, 2 * Fl, 270.0f, -90.0f);
        path.AddLine(xR, Fl, xR, H - R);
        if (R >= 0.5f) path.AddArc(xR - 2 * R, H - 2 * R, 2 * R, 2 * R, 0.0f, 90.0f);
        path.AddLine(xR - R, H, xL + R, H);
        if (R >= 0.5f) path.AddArc(xL, H - 2 * R, 2 * R, 2 * R, 90.0f, 90.0f);
        path.AddLine(xL, H - R, xL, Fl);
        if (Fl >= 0.5f) path.AddArc(xL - 2 * Fl, 0.0f, 2 * Fl, 2 * Fl, 0.0f, -90.0f);
        path.CloseFigure();

        SolidBrush body(Color((BYTE)g_settings.opacity, (BYTE)(30 * snapMix),
                              (BYTE)(32 * snapMix), (BYTE)(35 * snapMix)));
        g.FillPath(&body, &path);
        g.FillRectangle(&body, xL - Fl * 0.6f, -1.0f, W + Fl * 1.2f, 2.0f);

        g.SetClip(&path, CombineModeReplace);

        float aNotif = (float)g_aNotif;
        float aCopy = (float)g_aCopy;
        float aCharge = (float)g_aCharge;
        float aVol = (float)g_hudVol.alpha;
        float aBright = (float)g_hudBright.alpha;

        float m = 0.0f;
        if (g_panelShown) {
            float base = H0 + 4 * s;
            float full = (!g_expanded && g_tab != 0) ? PageHeight(g_tab) * sp : EH * sp;
            m = (float)std::clamp((g_curH - base) / std::max(1.0f, full - base), 0.0, 1.0);
        }
        auto ramp = [](float v, float from, float to) {
            float u = std::clamp((v - from) / (to - from), 0.0f, 1.0f);
            return u * u * (3.0f - 2.0f * u);
        };
        float aText = ramp(m, 0.20f, 1.0f);
        float aTop = ramp(m, 0.08f, 0.90f);
        float cam = (float)g_camMix;
        float home = 1.0f - cam;

        float sideOverlay = std::max({aCopy, aCharge, aVol, aBright});
        float aColl = std::max(0.0f,
                               1.0f - ramp(m, 0.0f, 0.4f) - aNotif * 2.0f - sideOverlay * 1.6f -
                                   (float)g_aSnap * 2.0f);
        if ((g_ui.active || g_aMic > 0.01 || g_aCam > 0.01) && aColl > 0.01f) {
            DrawCollapsed(g, xL, xR, H, s, aColl, !g_panelShown || g_tab != 0);
        }

        if (!g_panelShown) {
            if (aCopy > 0.01f) {
                DrawCopyToast(g, xL, xR, H, s, aCopy);
            } else if (aCharge > 0.01f) {
                DrawChargeToast(g, xL, xR, H, s, aCharge);
            } else if (aVol > 0.01f || aBright > 0.01f) {
                float d = (float)g_aDual;
                float oneW = std::max((float)g_collW, 242.0f * s);
                float twoW = std::max((float)g_collW, 412.0f * s);
                float hudW = oneW + (twoW - oneW) * d;
                float left = cx - hudW / 2, right = cx + hudW / 2;
                float H1 = g_settings.height * s;
                if (aVol > 0.01f) {
                    float end = right + (cx - 4.0f * s - right) * d;
                    DrawSingleHud(g, left, end, H1, s, aVol, true, g_hudVol);
                }
                if (aBright > 0.01f) {
                    float begin = left + (cx + 4.0f * s - left) * d;
                    DrawSingleHud(g, begin, right, H1, s, aBright, false, g_hudBright);
                }
            }
        }

        if (g_panelShown) {
            auto mix = [m](float a, float b) { return a + (b - a) * m; };
            float small = (g_settings.height - 12.0f) * s;
            float side = mix(small, 124.0f * sp);
            float smallY = (std::min(H, H0 + 4 * s) - small) / 2;
            RectF art(xL + mix(10.0f * s, 17.0f * sp), mix(smallY, 41.0f * sp), side, side);
            if (home > 0.01f) DrawHalo(g, art, aText * home);
            if (aTop * home > 0.01f) {
                DrawExpanded(g, cx - EW * sp / 2, xL, xR, sp, aText * home, aTop * home,
                             -(1.0f - m) * 8.0f * sp);
            }
            float aArt = (g_ui.active ? 1.0f : aText) * home;
            if (aArt > 0.01f) DrawArt(g, art, mix(5.0f * s, 14.0f * sp), aArt);
            float aCam = cam * ramp(m, 0.05f, 0.75f);
            if (g_tab != 0) g_lastPage = g_tab;
            if (aCam > 0.01f) {
                float pageL = cx - PageWidth(g_lastPage) * sp / 2;
                if (g_lastPage == 1) {
                    DrawCameraPage(g, xL, xR, H, sp, aCam);
                } else {
                    DrawPageHeader(g, xL, xR, sp, aCam);
                    if (g_lastPage == 2) DrawCalendarPage(g, pageL, sp, aCam);
                    else DrawVolumePage(g, pageL, sp, aCam);
                }
            }
        }
        float aSnap = (float)g_aSnap;
        if (aSnap > 0.01f && !g_panelShown) {
            DrawSnapPicker(g, cx, ss, aSnap);
        }
        if (aNotif > 0.01f) {
            DrawNotification(g, cx - NW * sp / 2, sp, aNotif * aNotif);
        }
    }

    RECT mon = g_mon;
    g_winW = WW;
    g_winH = WH;
    g_winX = mon.left + ((mon.right - mon.left) - WW) / 2;
    g_winY = mon.top;

    POINT pos = {g_winX, g_winY};
    SIZE size = {WW, WH};
    POINT src = {0, 0};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    HDC screen = GetDC(nullptr);
    UpdateLayeredWindow(hwnd, screen, &pos, &size, g_surf.dc, &src, 0, &bf, ULW_ALPHA);
    ReleaseDC(nullptr, screen);
    g_dirty = false;
}

// ---------------------------------------------------------------------------
// Environment
// ---------------------------------------------------------------------------

static bool IsFullscreenForeground() {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == g_hwnd) return false;
    if (!IsWindowVisible(fg) || IsIconic(fg)) return false;

    WCHAR cls[64] = {};
    GetClassNameW(fg, cls, 64);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
        !wcscmp(cls, L"Shell_TrayWnd")) {
        return false;
    }
    LONG style = GetWindowLongW(fg, GWL_STYLE);
    if ((style & WS_CAPTION) == WS_CAPTION) return false;

    RECT r;
    GetWindowRect(fg, &r);
    HMONITOR hm = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(hm, &mi);
    return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top &&
           r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
}

static void UpdateEnv(HWND hwnd) {
    HMONITOR hm = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(hm, &mi);
    HDC screen = GetDC(nullptr);
    int dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(nullptr, screen);
    float scale = dpi / 96.0f;

    if (!EqualRect(&mi.rcMonitor, &g_mon) || scale != g_scale) {
        g_mon = mi.rcMonitor;
        g_scale = scale;
        g_dirty = true;
    }

    bool hide = g_settings.hideInFullscreen && IsFullscreenForeground();
    if (hide && !g_hidden) {
        g_hidden = true;
        g_expanded = false;
        g_notifOn = false;
        g_aNotif = 0;
        g_snapOn = false;
        g_aSnap = 0;
        ReleaseTopGuard();
        g_panelShown = false;
        g_tab = 0;
        g_camMix = 0;
        StopCamera();
        g_audioWanted = false;
        g_volDrag = -1;
        ShowWindow(hwnd, SW_HIDE);
    } else if (!hide) {
        if (g_hidden) {
            g_hidden = false;
            g_dirty = true;
        }
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

// ---------------------------------------------------------------------------
// Interaction / animation
// ---------------------------------------------------------------------------

static bool PointOver(POINT pt) {
    float s = g_scale;
    float F = g_settings.flareRadius * s;
    double x = pt.x - g_winX, y = pt.y - g_winY;
    double halfW = g_curW / 2 + F + 4 * s;
    return std::fabs(x - g_winW / 2.0) <= halfW && y >= -2 && y <= g_curH + 4 * s;
}

static bool StepSpring(double& c, double& v, double target, double omega, double zeta,
                       double dt) {
    int n = (int)std::ceil(dt / 0.002);
    double h = dt / n;
    for (int i = 0; i < n; i++) {
        v += (omega * omega * (target - c) - 2.0 * zeta * omega * v) * h;
        c += v * h;
    }
    if (std::fabs(target - c) < 0.4 && std::fabs(v) < 6.0) {
        c = target;
        v = 0;
        return false;
    }
    return true;
}

static double NowSeconds() {
    static LARGE_INTEGER freq = {};
    if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart / (double)freq.QuadPart;
}

static bool StepHudBar(HudBarState& st, bool isOn, double dt) {
    bool moving = false;
    double targetA = isOn ? 1.0 : 0.0;
    if (st.alpha != targetA) {
        double rate = isOn ? 13.0 : 18.0;
        st.alpha += (targetA - st.alpha) * (1.0 - std::exp(-dt * rate));
        if (std::fabs(targetA - st.alpha) < 0.008) st.alpha = targetA;
        moving = true;
    }
    float diff = st.value - st.animValue;
    if (std::fabs(diff) > 0.001f || std::fabs(st.velocity) > 0.01f) {
        const float omega = 20.0f;
        int n = (int)std::ceil(dt / 0.004);
        float h = (float)(dt / n);
        for (int i = 0; i < n; i++) {
            st.velocity += (omega * omega * (st.value - st.animValue) -
                            2.0f * omega * st.velocity) * h;
            st.animValue += st.velocity * h;
        }
        moving = true;
    } else if (st.animValue != st.value) {
        st.animValue = st.value;
        st.velocity = 0.0f;
        moving = true;
    }
    return moving;
}

static void Tick(HWND hwnd) {
    ULONGLONG now = GetTickCount64();
    static double lastTime = 0;
    static bool wasShown = false;
    static ULONGLONG lastHudPoll = 0;
    double t = NowSeconds();
    double dt = lastTime ? t - lastTime : 1.0 / 60.0;
    lastTime = t;
    dt = std::clamp(dt, 0.001, 0.05);

    if (now - g_lastEnv >= 500 || !g_lastEnv) {
        g_lastEnv = now;
        UpdateEnv(hwnd);
    }
    if (g_hidden) {
        std::lock_guard<std::mutex> lk(g_mtx);
        g_notifQueue.clear();
        g_frameMs = 200;
        return;
    }

    float s = g_scale;

    POINT pt;
    GetCursorPos(&pt);
    bool over = PointOver(pt) || g_dragging || g_volDrag >= 0;
    if (over) {
        if (!g_over) {
            g_over = true;
            g_overSince = now;
        }
        g_outSince = 0;
        g_graceUntil = 0;
        if (g_settings.openOnHover && !g_expanded && !g_notifOn &&
            now - g_overSince >= (ULONGLONG)g_settings.hoverOpenDelayMs) {
            g_expanded = true;
        }
    } else {
        if (g_over) {
            g_over = false;
            g_outSince = now;
        }
        if (g_expanded && now - g_outSince >= (ULONGLONG)g_settings.hoverCloseDelayMs &&
            now >= g_graceUntil) {
            g_expanded = false;
        }
    }

    UpdateSnap(pt, now);
    UpdateTopGuard();
    if (g_dragWnd) g_expanded = false;
    if (g_snapOn) {
        g_notifOn = false;
        g_copyStart = 0;
        g_chargeUntil = 0;
        g_hudVol.active = false;
        g_hudBright.active = false;
    }

    if (now - lastHudPoll >= 85 || !lastHudPoll) {
        lastHudPoll = now;
        PollVolumeAndBrightness(now);
    }
    if (g_hudVol.active && now >= g_hudVol.until) {
        g_hudVol.active = false;
        g_dirty = true;
    }
    if (g_hudBright.active && now >= g_hudBright.until) {
        g_hudBright.active = false;
        g_dirty = true;
    }
    if (g_chargeUntil &&
        (now >= g_chargeUntil || g_expanded || g_notifOn || !g_settings.showChargeToast)) {
        g_chargeUntil = 0;
        g_dirty = true;
    }

    if (g_notifOn) {
        if (!over) g_notifElapsed += dt;
        if (g_notifElapsed >= g_settings.notificationSeconds) {
            g_notifOn = false;
            g_dirty = true;
        }
    } else if (!g_expanded && !g_snapOn && g_aNotif < 0.05) {
        bool got = false;
        {
            std::lock_guard<std::mutex> lk(g_mtx);
            if (!g_notifQueue.empty()) {
                g_notif = std::move(g_notifQueue.front());
                g_notifQueue.pop_front();
                got = true;
            }
        }
        if (got) {
            g_notifLogo = BytesToBitmap(g_notif.logo);
            g_notifElapsed = 0;
            g_notifOn = true;
        }
    }

    if (!g_expanded && g_camWanted) StopCamera();
    bool wantAudio = g_expanded && g_tab == 3;
    if (wantAudio != g_audioWanted) {
        g_audioWanted = wantAudio;
        SetEvent(g_audioWake);
    }
    SyncAudioToUi();
    if (g_copyStart && (now - g_copyStart >= (ULONGLONG)g_settings.copyToastMs || g_expanded || g_notifOn)) {
        g_copyStart = 0;
    }

    SyncMediaToUi();

    SYSTEMTIME st;
    GetLocalTime(&st);
    if (st.wSecond != g_lastSec) {
        g_lastSec = st.wSecond;
        UpdateStats();
        g_dirty = true;
    }

    {
        bool mic = g_settings.showMicDot && g_privMic.load();
        bool cam = g_settings.showCameraDot && g_privCam.load();
        if (mic != g_micInUse || cam != g_camInUse) {
            g_micInUse = mic;
            g_camInUse = cam;
            g_dirty = true;
        }
    }

    bool chargingToastOn = g_settings.showChargeToast && g_chargeUntil && now < g_chargeUntil &&
                           !g_expanded && !g_notifOn && !g_snapOn;
    bool copyToastOn = g_copyStart && now - g_copyStart < (ULONGLONG)g_settings.copyToastMs && !g_expanded && !g_notifOn &&
                       !g_snapOn;
    bool volHudOn =
        g_settings.showVolumeHud && g_hudVol.active && !g_expanded && !g_notifOn && !g_snapOn;
    bool brightHudOn = g_settings.showBrightnessHud && g_hudBright.active && !g_expanded &&
                       !g_notifOn && !g_snapOn;

    double H0 = g_settings.height * s;
    double W0 = g_settings.width * s;
    double sp = PS();
    double ss = SS();
    g_collW = W0;  // music no longer widens the notch
    double tw, th;
    if (g_snapOn) {
        tw = SW * ss;
        th = SH * ss;
    } else if (g_notifOn) {
        tw = NW * sp;
        th = NH * sp;
    } else if (g_expanded && g_tab != 0) {
        tw = PageWidth(g_tab) * sp;
        th = PageHeight(g_tab) * sp;
    } else if (g_expanded) {
        tw = EW * sp;
        th = EH * sp;
    } else if (copyToastOn) {
        tw = std::max(g_collW, 212.0 * s);
        th = H0;
    } else if (chargingToastOn) {
        tw = std::max(g_collW, 236.0 * s);
        th = H0;
    } else if (volHudOn && brightHudOn) {
        tw = std::max(g_collW, 412.0 * s);
        th = H0;
    } else if (volHudOn || brightHudOn) {
        tw = std::max(g_collW, 242.0 * s);
        th = H0;
    } else {
        tw = g_collW;
        th = H0;
    }
    if (g_curW <= 0) {
        g_curW = g_collW;
        g_curH = H0;
    }

    bool anyHudOnly = (volHudOn || brightHudOn) && !copyToastOn && !chargingToastOn;
    bool anySideToast = copyToastOn || chargingToastOn || volHudOn || brightHudOn;
    static bool closing = false;
    if (g_expanded || g_notifOn || anySideToast || g_snapOn) closing = false;
    else if (g_panelShown || g_aNotif > 0 || g_aSnap > 0) closing = true;
    double omega = 22.0 * 450.0 / (closing ? g_settings.closeAnimationMs : g_settings.animationMs);
    double zeta = 1.0;
    if (g_snapOn) {
        omega = 26.0;
        zeta = 1.0;
    } else if (anyHudOnly) {
        omega = 21.0;
        zeta = 0.86;
    } else if (anySideToast) {
        omega = 23.0;
        zeta = 0.8;
    }
    bool movingW = StepSpring(g_curW, g_velW, tw, omega, zeta, dt);
    bool movingH = StepSpring(g_curH, g_velH, th, omega, zeta, dt);
    bool moving = movingW || movingH;
    if (!moving) closing = false;

    if (g_notifOn || g_snapOn) {
        g_panelShown = false;
    } else if (g_expanded) {
        g_panelShown = true;
    } else if (g_curH <= H0 + 4 * s + 0.5) {
        g_panelShown = false;
    }
    if (!g_panelShown && !g_expanded && g_tab != 0) {
        g_tab = 0;
        g_camMix = 0;
    }

    g_curW = std::min(g_curW, (double)std::max({CW, NW, VW}) * sp * 1.08);
    g_curH = std::min(g_curH, std::max(CH * sp, std::max(H0, SH * ss)) * 1.08);

    bool fading = false;
    auto fade = [&](double& a, double target) {
        if (a == target) return;
        a += (target - a) * (1.0 - std::exp(-dt * 15.0));
        if (std::fabs(target - a) < 0.01) a = target;
        fading = true;
    };
    fade(g_aNotif, g_notifOn ? 1.0 : 0.0);
    fade(g_camMix, g_tab != 0 ? 1.0 : 0.0);
    fade(g_aCopy, copyToastOn ? 1.0 : 0.0);
    fade(g_aCharge, chargingToastOn ? 1.0 : 0.0);
    if (StepHudBar(g_hudVol, volHudOn, dt)) fading = true;
    if (StepHudBar(g_hudBright, brightHudOn, dt)) fading = true;
    if (volHudOn || brightHudOn) {
        double dual = volHudOn && brightHudOn ? 1.0 : 0.0;
        if (g_hudVol.alpha < 0.2 && g_hudBright.alpha < 0.2) g_aDual = dual;
        fade(g_aDual, dual);
    }
    fade(g_aSnap, g_snapOn ? 1.0 : 0.0);
    fade(g_aMic, g_micInUse ? 1.0 : 0.0);
    fade(g_aCam, g_camInUse ? 1.0 : 0.0);
    {
        double goal = g_snapOn ? 1.0 : 0.0;
        if (g_snapReveal != goal) {
            double step = dt / (g_snapOn ? 0.34 : 0.16);
            g_snapReveal = g_snapOn ? std::min(1.0, g_snapReveal + step)
                                    : std::max(0.0, g_snapReveal - step);
            fading = true;
        }
        for (int i = 0; i < kSnapZoneCount; i++) {
            double target = (g_snapOn && g_snapHover == i) ? 1.0 : 0.0;
            double a = g_snapHoverAnim[i];
            if (a != target) {
                a += (target - a) * (1.0 - std::exp(-dt * 20.0));
                if (std::fabs(target - a) < 0.01) a = target;
                g_snapHoverAnim[i] = a;
                fading = true;
            }
        }
    }

    bool barMoving = false;
    {
        double real = 0;
        if (g_ui.active && g_ui.dur > 0) {
            real = g_dragging ? g_dragRatio : std::clamp(CurrentPos() / g_ui.dur, 0.0, 1.0);
        }
        double diff = real - g_barRatio;
        if (std::fabs(diff) > 0.004) {
            g_barRatio += diff * (1.0 - std::exp(-dt * (g_dragging ? 30.0 : 11.0)));
            barMoving = true;
        } else {
            if (diff != 0 && g_dragging) barMoving = true;
            g_barRatio = real;
        }
        bool hot = g_dragging ||
                   (g_expanded && g_tab == 0 && g_ui.active && g_ui.canSeek &&
                    g_seekHit.Contains((float)(pt.x - g_winX), (float)(pt.y - g_winY)));
        double goal = hot ? 1.0 : 0.0;
        if (g_barGrow != goal) {
            g_barGrow += (goal - g_barGrow) * (1.0 - std::exp(-dt * 16.0));
            if (std::fabs(goal - g_barGrow) < 0.01) g_barGrow = goal;
            barMoving = true;
        }
        if (g_barPulse < 1.0) {
            g_barPulse = std::min(1.0, g_barPulse + dt / 0.45);
            barMoving = true;
        }
        barMoving = barMoving && g_panelShown && g_tab == 0;
    }

    static unsigned lastSeq = 0;
    static int lastState = 0;
    unsigned seq = g_camSeq;
    int camState = g_camState;
    if (seq != lastSeq || camState != lastState) {
        lastSeq = seq;
        lastState = camState;
        g_dirty = true;
    }

    bool animating = moving || fading || barMoving;
    if (wasShown != g_panelShown) {
        wasShown = g_panelShown;
        g_dirty = true;
    }
    bool bars = g_ui.active && g_ui.playing && !g_panelShown && !g_notifOn && !g_snapOn &&
                g_aSnap < 0.05;
    if (animating || bars || g_notifOn || anySideToast || g_dirty) {
        Render();
    }

    g_frameMs = (animating || g_notifOn || g_dragging || g_volDrag >= 0 || anySideToast ||
                 g_snapOn || g_snapApplyAt)
                    ? 1000.0 / 60.0
                : g_dragWnd                                 ? 33.0
                : (bars || g_camWanted)                     ? 33.0
                                                            : 40.0;
}

static void UpdateDrag(float x) {
    g_dragRatio = std::clamp((x - g_seekHit.X) / std::max(1.0f, g_seekHit.Width), 0.0f, 1.0f);
    g_dirty = true;
}

static bool PanelReady() {
    return g_expanded && !g_notifOn && g_curW > PageWidth(g_tab) * PS() * 0.85;
}

static AudioRow* VolumeRow(int i) {
    if (i == 0) return &g_audio.out;
    if (i == 1) return &g_audio.in;
    if (i - 2 < (int)g_audio.apps.size()) return &g_audio.apps[i - 2];
    return nullptr;
}

static void DragVolume(float x) {
    AudioRow* row = VolumeRow(g_volDrag);
    if (!row || !row->present) return;
    RectF t = g_volTrack[g_volDrag];
    float v = std::clamp((x - t.X) / std::max(1.0f, t.Width), 0.0f, 1.0f);
    row->volume = v;
    SendAudio(0, row->key, v);
    g_dirty = true;
}

static void OpenWindhawk() {
    WCHAR buf[MAX_PATH] = {};
    HMODULE engine = GetModuleHandleW(L"windhawk.dll");
    if (engine && GetModuleFileNameW(engine, buf, MAX_PATH)) {
        std::wstring dir = buf;
        for (int up = 0; up < 6; up++) {
            size_t slash = dir.find_last_of(L'\\');
            if (slash == std::wstring::npos) break;
            dir.resize(slash);
            std::wstring exe = dir + L"\\windhawk.exe";
            if (GetFileAttributesW(exe.c_str()) != INVALID_FILE_ATTRIBUTES) {
                ShellExecuteW(nullptr, L"open", exe.c_str(), nullptr, dir.c_str(), SW_SHOWNORMAL);
                return;
            }
        }
    }
    if (ExpandEnvironmentStringsW(L"%ProgramW6432%\\Windhawk\\windhawk.exe", buf, MAX_PATH) &&
        GetFileAttributesW(buf) != INVALID_FILE_ATTRIBUTES) {
        ShellExecuteW(nullptr, L"open", buf, nullptr, nullptr, SW_SHOWNORMAL);
        return;
    }
    Wh_Log(L"windhawk.exe was not found");
}

static void HandleMouseDown(HWND hwnd, float x, float y) {
    if (PanelReady() && g_tab == 3) {
        for (int i = 0; i < 2 + kMaxApps; i++) {
            if (g_volTrack[i].Contains(x, y) && VolumeRow(i)) {
                g_volDrag = i;
                SetCapture(hwnd);
                DragVolume(x);
                return;
            }
        }
    }
    if (PanelReady() && g_tab == 0 && g_ui.active && g_ui.canSeek && g_ui.dur > 0 &&
        g_seekHit.Contains(x, y)) {
        g_dragging = true;
        SetCapture(hwnd);
        UpdateDrag(x);
    }
}

static void FinishSeek(float x) {
    UpdateDrag(x);
    g_dragging = false;
    ReleaseCapture();
    double target = g_dragRatio * g_ui.dur;
    ULONGLONG now = GetTickCount64();
    g_seekTarget = target;
    g_barPulse = 0;
    g_seekHoldUntil = now + 1500;
    g_ui.pos = target;
    g_ui.stamp = now;
    g_seekRequest = target;
    SetEvent(g_wake);
}

static void HandleClick(float x, float y) {
    if (g_notifOn) {
        g_notifOn = false;
        g_dirty = true;
    } else if (!g_expanded) {
        g_expanded = true;
        g_outSince = 0;
        g_dirty = true;
    } else if (g_panelShown && g_gearRect.Contains(x, y)) {
        g_expanded = false;
        OpenWindhawk();
    } else if (g_panelShown && (g_tabHome.Contains(x, y) || g_tabCam.Contains(x, y) ||
                                g_tabCal.Contains(x, y) || g_tabVol.Contains(x, y))) {
        int tab = g_tabCam.Contains(x, y) ? 1
                  : g_tabCal.Contains(x, y) ? 2
                  : g_tabVol.Contains(x, y) ? 3
                                            : 0;
        if (tab != g_tab) {
            g_tab = tab;
            if (tab != 1) StopCamera();
            g_graceUntil = GetTickCount64() + 2000;
            g_dirty = true;
        }
    } else if (PanelReady() && g_tab == 3) {
        for (int i = 0; i < 2 + kMaxApps; i++) {
            AudioRow* row = VolumeRow(i);
            if (!row) continue;
            if (g_volMute[i].Contains(x, y)) {
                SendAudio(1, row->key, row->mute ? 0.0f : 1.0f);
                row->mute = !row->mute;
            } else if (g_volBox[i].Contains(x, y)) {
                if (i < 2) {
                    SendAudio(2, row->key, 0);
                } else {
                    ShellExecuteW(nullptr, L"open", L"ms-settings:apps-volume", nullptr, nullptr,
                                  SW_SHOWNORMAL);
                }
            }
        }
        g_dirty = true;
    } else if (PanelReady() && g_tab == 2) {
    } else if (PanelReady() && g_tab == 1) {
        if (g_camRect.Contains(x, y)) {
            if (g_camWanted) StopCamera();
            else StartCamera();
        }
    } else if (g_panelShown && g_tab == 0) {
        if (g_btn[0].Contains(x, y)) {
            SendMediaKey(VK_MEDIA_PREV_TRACK);
            SetEvent(g_wake);
            g_dirty = true;
        } else if (g_btn[1].Contains(x, y)) {
            SendMediaKey(VK_MEDIA_PLAY_PAUSE);
            double pos = CurrentPos();
            bool nextPlaying = !g_ui.playing;
            g_ui.playing = nextPlaying;
            g_ui.pos = pos;
            g_ui.stamp = GetTickCount64();
            {
                std::lock_guard<std::mutex> lk(g_mtx);
                g_media.active = true;
                g_media.pos = pos;
                g_media.playing = nextPlaying;
                g_media.stamp = g_ui.stamp;
                g_media.ver++;
            }
            SetEvent(g_wake);
            g_dirty = true;
        } else if (g_btn[2].Contains(x, y)) {
            SendMediaKey(VK_MEDIA_NEXT_TRACK);
            SetEvent(g_wake);
            g_dirty = true;
        }
    }
}

static void OnClipboardChanged() {
    if (!g_settings.showCopyToast || g_hidden || g_expanded || g_notifOn) return;
    if (!IsClipboardFormatAvailable(CF_UNICODETEXT)) return;
    ULONGLONG now = GetTickCount64();
    if (!g_copyStart || now - g_copyStart > 250) {
        g_copyStart = now;
        g_dirty = true;
    }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CLIPBOARDUPDATE:
            OnClipboardChanged();
            return 0;
        case WM_POWERBROADCAST:
            if (wp == PBT_POWERSETTINGCHANGE && lp) {
                auto* ps = (const POWERBROADCAST_SETTING*)lp;
                if (IsEqualGUID(ps->PowerSetting, kGuidVideoDisplayBrightness) &&
                    ps->DataLength >= sizeof(DWORD)) {
                    DWORD rawVal = *(const DWORD*)ps->Data;
                    g_eventBrightPct = (int)std::clamp<DWORD>(rawVal, 0, 100);
                    g_dirty = true;
                }
            }
            return TRUE;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_LBUTTONDOWN:
            HandleMouseDown(hwnd, (float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
            return 0;
        case WM_MOUSEMOVE:
            if (g_dragging) UpdateDrag((float)(short)LOWORD(lp));
            if (g_volDrag >= 0) DragVolume((float)(short)LOWORD(lp));
            return 0;
        case WM_CAPTURECHANGED:
            g_dragging = false;
            g_volDrag = -1;
            g_dirty = true;
            return 0;
        case WM_LBUTTONUP:
            if (g_volDrag >= 0) {
                g_volDrag = -1;
                ReleaseCapture();
                g_dirty = true;
            } else if (g_dragging) FinishSeek((float)(short)LOWORD(lp));
            else HandleClick((float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
            return 0;
        case WM_REFRESH:
            g_fonts = Fonts();
            if (!TabEnabled(g_tab)) g_tab = 0;
            if (!g_settings.showCameraTab || g_tab != 1) StopCamera();
            g_dirty = true;
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            g_lastEnv = 0;
            g_dirty = true;
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            if (g_hPowerSettingNotify) {
                UnregisterPowerSettingNotification(g_hPowerSettingNotify);
                g_hPowerSettingNotify = nullptr;
            }
            RemoveClipboardFormatListener(hwnd);
            if (g_moveHook) {
                UnhookWinEvent(g_moveHook);
                g_moveHook = nullptr;
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Threads / mod lifecycle
// ---------------------------------------------------------------------------

static bool WaitForMainExplorer() {
    for (int i = 0; i < 240; i++) {
        if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) return false;
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (tray) {
            DWORD pid = 0;
            GetWindowThreadProcessId(tray, &pid);
            return pid == GetCurrentProcessId();
        }
        if (WaitForSingleObject(g_stop, 500) == WAIT_OBJECT_0) return false;
    }
    return false;
}

static void RunFrameLoop(HWND hwnd) {
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr,
                                          CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!timer) timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    if (!timer) {
        Wh_Log(L"Cannot create frame timer");
        DestroyWindow(hwnd);
        return;
    }

    double next = NowSeconds();
    for (;;) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                CloseHandle(timer);
                return;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        double t = NowSeconds();
        if (t >= next) {
            if (IsWindow(hwnd)) Tick(hwnd);
            next += g_frameMs / 1000.0;
            double after = NowSeconds();
            if (next < after) next = after + 0.001;
            t = after;
        }

        LARGE_INTEGER due;
        due.QuadPart = -std::max(1LL, (long long)((next - t) * 1e7));
        SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE);
        MsgWaitForMultipleObjectsEx(1, &timer, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
    }
}

static DWORD WINAPI UiThread(LPVOID) {
    if (!WaitForMainExplorer()) return 0;

    GdiplusStartupInput gsi;
    ULONG_PTR gdiToken = 0;
    if (GdiplusStartup(&gdiToken, &gsi, nullptr) != Ok) return 0;

    HINSTANCE hInst = GetModuleHandleW(nullptr);
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kClassName;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    if (RegisterClassW(&wc)) {
        HWND hwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
            kClassName, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, hInst, nullptr);

        if (hwnd) {
            g_hwnd = hwnd;
            if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) {
                DestroyWindow(hwnd);
            } else {
                g_hPowerSettingNotify = RegisterPowerSettingNotification(
                    hwnd, &kGuidVideoDisplayBrightness, DEVICE_NOTIFY_WINDOW_HANDLE);
                g_mediaThread = CreateThread(nullptr, 0, MediaThread, nullptr, 0, nullptr);
                g_notifThread = CreateThread(nullptr, 0, NotifThread, nullptr, 0, nullptr);
                g_camThread = CreateThread(nullptr, 0, CameraThread, nullptr, 0, nullptr);
                g_audioThread = CreateThread(nullptr, 0, AudioThread, nullptr, 0, nullptr);
                g_privThread = CreateThread(nullptr, 0, PrivacyThread, nullptr, 0, nullptr);
                UpdateEnv(hwnd);
                UpdateStats();
                Render();
                ShowWindow(hwnd, SW_SHOWNOACTIVATE);
                if (!AddClipboardFormatListener(hwnd)) Wh_Log(L"Clipboard listener failed");
                g_moveHook = SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND,
                                             nullptr, MoveSizeProc, 0, 0, WINEVENT_OUTOFCONTEXT);
                if (!g_moveHook) Wh_Log(L"Window move hook failed");
                RunFrameLoop(hwnd);
            }
            g_hwnd = nullptr;
        }
        UnregisterClassW(kClassName, hInst);
    }

    if (g_stop) SetEvent(g_stop);
    if (g_mediaThread) {
        WaitForSingleObject(g_mediaThread, 5000);
        CloseHandle(g_mediaThread);
        g_mediaThread = nullptr;
    }
    if (g_notifThread) {
        WaitForSingleObject(g_notifThread, 5000);
        CloseHandle(g_notifThread);
        g_notifThread = nullptr;
    }

    g_camWanted = false;
    if (g_camThread) {
        WaitForSingleObject(g_camThread, INFINITE);
        CloseHandle(g_camThread);
        g_camThread = nullptr;
    }

    if (g_audioThread) {
        WaitForSingleObject(g_audioThread, INFINITE);
        CloseHandle(g_audioThread);
        g_audioThread = nullptr;
    }

    if (g_privThread) {
        WaitForSingleObject(g_privThread, INFINITE);
        CloseHandle(g_privThread);
        g_privThread = nullptr;
    }

    ReleaseTopGuard();
    FreeSurface();
    g_appIcons.clear();
    g_art.reset();
    g_halo.reset();
    for (auto& level : g_artLevel) level.reset();
    g_notifLogo.reset();
    g_fonts = Fonts();
    GdiplusShutdown(gdiToken);
    return 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L"WinNotch 11 starting");
    LoadSettings();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_camWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_audioWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_settings.testNotification) PushTestNotif();
    HWND hwnd = g_hwnd;
    if (hwnd) PostMessageW(hwnd, WM_REFRESH, 0, 0);
}

void Wh_ModBeforeUninit() {
    if (g_stop) SetEvent(g_stop);
    HWND hwnd = g_hwnd;
    if (hwnd) PostMessageW(hwnd, WM_CLOSE, 0, 0);
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 8000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
    if (g_stop) {
        CloseHandle(g_stop);
        g_stop = nullptr;
    }
    if (g_wake) {
        CloseHandle(g_wake);
        g_wake = nullptr;
    }
    if (g_camWake) {
        CloseHandle(g_camWake);
        g_camWake = nullptr;
    }
    if (g_audioWake) {
        CloseHandle(g_audioWake);
        g_audioWake = nullptr;
    }
}