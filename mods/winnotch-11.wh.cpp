// ==WindhawkMod==
// @id              winnotch-11
// @name            WinNotch 11
// @description     A MacBook-style notch for Windows 11 with a media player, calendar, camera mirror, volume mixer, live HUDs and snap layouts
// @version         2.17
// @author          takhlong201-code
// @github	    https://github.com/takhlong201-code
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lole32 -loleaut32 -lruntimeobject -lmf -lmfplat -lmfreadwrite -lmfuuid -ldwmapi -lshell32 -lversion -lwinhttp -lshcore -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# WinNotch 11

![WinNotch 11 demo](https://raw.githubusercontent.com/takhlong201-code/winnotch-assets/main/winnotch-demo.gif)

A MacBook-style **notch** for the top edge of your primary monitor. Most of the time
it is a quiet black pill. Click it (or hover over it) and it grows into a
Dynamic Island-style panel with a media player, calendar, camera mirror and volume
mixer. It also stretches sideways to show short, live toasts: copied text, charging,
and volume changes.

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
  artist, previous / play-pause / next buttons, and a clean progress bar you can **click
  or drag to seek**. It works with anything that uses the Windows media controls
  (Spotify, browsers, media players, ...).
- **Calendar:** large clock (12 or 24-hour) with the weekday and full date, and a month
  view that highlights today and shows the neighbouring days faintly. The week can start
  on Monday or Sunday.
- **Camera:** a live mirror. The camera only turns on when you click the preview and
  turns off again when you leave the page or close the panel. Video is only shown on
  screen and is never saved or sent anywhere.
- **Volume:** output and input volume, mute buttons, a button to switch the default
  device, and per-app sliders for the apps that are currently playing sound.

Right-click the notch to open Windhawk.

### Live toasts that expand sideways
- **Copied:** a check mark and "Copied" when you copy text. Only the fact that something
  was copied is used, the clipboard content is never read.
- **Charging:** the word "Charging" on the left and a lightning bolt on the right when
  you plug in the charger.
- **Volume HUD:** change the volume and the notch widens to show an animated level bar.

### Notifications
New Windows toast notifications are mirrored in the notch with the app icon, title,
text and a countdown bar. Hover to keep one open, click to dismiss it.

### Snap layouts
Drag a window by its title bar up to the notch and a bar of layouts appears (halves,
full screen, quarters, ...). Drop the window on a slot to place it there. While you
drag, the cursor is kept a few pixels below the top screen edge so that Windows does
not show its own full-screen "maximize" preview on top of the notch.

## Similar mods

[Dynamic Island for Windows](https://windhawk.net/mods/dynamic-island-for-windows) and
Mac Island & Dock also draw a notch or island at the top of the screen. WinNotch 11 adds
snap layouts by dragging a window onto the notch and a live camera mirror.

## Settings

All settings are grouped so they are easy to find:

| Group | What you can change |
| --- | --- |
| Appearance | Notch size, corner radius, flare, opacity, panel size, font, language |
| Behavior and animation | Open on hover, hover delays, open and close animation speed, hide in fullscreen |
| Panel pages | Show or hide the Calendar, Camera and Volume pages |
| Media player | Cover art and sound bars on the collapsed notch, lyrics (on the closed notch, in the open notch, boldness), cover glow strength |
| Calendar | 12 / 24-hour clock, first day of the week |
| Camera | Mirror the image, which camera to use |
| Audio and HUD | Volume HUD, HUD duration, bar color, number of apps in the mixer |
| Power | Focus toast, charging toast and its duration |
| Clipboard | "Copied" toast and its duration |
| Privacy indicators | Microphone dot, camera dot |
| Notifications | Mirror notifications, how long they stay, a test switch |
| Snap layouts | Enable, trigger margin, bar size, apply delay, block drag-to-top maximize |

The language can follow Windows automatically, or be set to English or Vietnamese.

## Notes

- Designed for Windows 11 on the **primary monitor**. The notch hides itself while a
  fullscreen app is in the foreground (can be turned off).
- Clicking the device name on the Volume page changes the Windows default audio device.
  This is a Windows setting, so it stays after the mod is turned off or removed.
- Mirroring notifications uses the Windows notification listener. If nothing shows up,
  check *Settings > Privacy & security > Notifications*.
- Windows that run as administrator cannot be moved by the snap bar.
- Microphone and camera dots are based on Windows' own privacy usage data. Cameras that
  Windows does not report may not light the dot.
- Lyrics are **on by default**. While they are on, the title, artist and length of whatever
  Windows reports as playing (songs, but also videos in a browser) are sent to lrclib.net
  to find synced lyrics. Turn off *Show lyrics on the notch* in the settings to stop this.
  Camera video, the clipboard and your notifications never leave your PC.
- The mod runs as a tool mod in its own windhawk.exe process, not inside Explorer.
- Every setting lists its default value in its description.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- appearance:
  - width: 190
    $name: Collapsed width (px)
    $description: "Default: 190."
  - height: 26
    $name: Collapsed height (px)
    $description: "Default: 26."
  - cornerRadius: 12
    $name: Bottom corner radius (px)
    $description: "Corner radius of the collapsed notch. The open panel uses a larger radius automatically. Default: 12."
  - flareRadius: 8
    $name: Top flare radius (px)
    $description: "Concave curves that join the notch to the screen edge. 0 = none. Default: 8."
  - opacity: 255
    $name: Opacity (0-255)
    $description: "Default: 255."
  - shadowStrength: 0
    $name: Notch shadow strength (0-100)
    $description: "Soft shadow around the notch. 0 turns it off. Default: 0."
  - shadowSize: 2
    $name: Notch shadow size (px)
    $description: "Default: 2."
  - openGlow: 0
    $name: Soft glow under the notch when it opens (0-100)
    $description: "A faint blurred shadow that appears below the notch while it is open. 0 turns it off. Default: 0."
  - openGlowSize: 100
    $name: Glow size (px)
    $description: "Default: 100."
  - panelScale: 90
    $name: Panel size (%)
    $description: "Size of the open panel, its pages and the notification card. Default: 90."
  - pageScale: 85
    $name: Calendar, Camera and Volume page size (%)
    $description: "Scales those three pages down from the media panel size. Default: 85."
  - fontName: Calibri
    $name: Font
    $description: "Fonts that are not installed fall back to Segoe UI. Default: Calibri."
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
    $description: "Type the name of any installed TrueType font. Leave empty to use the list above. Default: empty."
  - textBoldness: 0
    $name: Text boldness (0-100)
    $description: "Makes all the text in the notch heavier than the normal bold font. 0 = normal bold. Default: 0."
  - language: auto
    $name: Language
    $description: "Language of the text shown in the notch. Default: Automatic (follow Windows)."
    $options:
    - auto: Automatic (follow Windows)
    - en: English
    - vi: Tiếng Việt
  $name: Appearance
- behavior:
  - openOnHover: false
    $name: Open on hover
    $description: "Clicking the notch always opens it. This also opens it when the cursor rests on it. Default: off."
  - hoverOpenDelayMs: 400
    $name: Hover open delay (ms)
    $description: "Default: 400."
  - hoverCloseDelayMs: 0
    $name: Hover close delay (ms)
    $description: "How long the cursor must stay away before the panel closes. Values below 50 count as 50. Default: 0."
  - animationMs: 600
    $name: Open animation duration (ms)
    $description: "Default: 600."
  - closeAnimationMs: 620
    $name: Close animation duration (ms)
    $description: "Default: 620."
  - hideInFullscreen: false
    $name: Hide in fullscreen apps
    $description: "Default: off."
  $name: Behavior and animation
- pages:
  - showCalendarTab: true
    $name: Show the Calendar page
    $description: "Default: on."
  - showCameraTab: true
    $name: Show the Camera page
    $description: "Turn this off if you never want the notch to be able to open the camera. Default: on."
  - showVolumeTab: true
    $name: Show the Volume page
    $description: "Default: on."
  - showPageDots: true
    $name: Show page dots at the top right of the panel
    $description: "Small dots in the top right corner of the open notch showing which page you are on while scrolling. Default: on."
  - tabOrder: "media,calendar,camera,volume"
    $name: Page order when scrolling
    $description: "Scroll the mouse wheel on the open notch to switch pages. Separate the words with commas, using media, calendar, camera and volume. Pages you leave out are added at the end. Default: media,calendar,camera,volume."
  $name: Panel pages
- media:
  - showCollapsedArt: true
    $name: Show cover art on the collapsed notch
    $description: "Default: on."
  - showSoundBars: true
    $name: Show sound bars on the collapsed notch
    $description: "The bars follow the real audio level playing on this PC. Default: on."
  - musicExtraWidth: 10
    $name: Extra width on each side while music plays (px)
    $description: "Total notch width while music plays = collapsed width + 2 x this value. 0 keeps the normal width, up to 120. Default: 10."
  - showPanelDots: true
    $name: Show the equalizer dots at the top right of the open panel
    $description: "Default: on."
  - showLyrics: true
    $name: Show lyrics on the notch
    $description: "Synced lyrics (from lrclib.net) in the notch, in the color of the song. While on, you can also hide them for now by right-clicking the notch. Turning this off stops all lyrics requests. Default: on."
  - showLyricsInPanel: false
    $name: Show lyrics when the notch is open
    $description: "Turn off to keep the open notch at its normal size, without the lyrics column. The lyrics still show on the closed notch. Default: off."
  - lyricsBoldness: 0
    $name: Lyrics boldness (0-100)
    $description: "Makes the lyrics text a little heavier than the normal bold font. 0 = normal bold. Default: 0."
  - lyricsAutoWidth: true
    $name: Fit the closed notch to the lyric line
    $description: "The notch grows and shrinks to match the length of the current line, between the minimum width below and the maximum width. Turn off to always use the minimum width. Default: on."
  - lyricsWidth: 240
    $name: Minimum notch width while lyrics show on the closed notch (px)
    $description: "Default: 240."
  - lyricsMaxWidth: 600
    $name: Maximum notch width for long lyric lines (px)
    $description: "A line that is still longer than this follows the singing and scrolls across. Default: 600."
  - lyricsPanelWidth: 160
    $name: Width of the lyrics column in the open notch (px)
    $description: "The open notch grows to the right by this much to make room for the lyrics. Default: 160."
  - lyricsOffsetMs: 0
    $name: Lyrics timing offset (ms)
    $description: "Starting value. Negative makes the lyrics appear later, positive earlier. Right-click the notch to nudge it by 0.25 s until the mod restarts or settings change. Default: 0."
  - lyricsLeadMs: 500
    $name: Show each lyric line earlier by (ms)
    $description: "A new line starts to slide in this long before its time, so it is fully there when the singing starts. Fast songs with short lines get a smaller lead automatically. 0 = exactly on time. Default: 500."
  - barsUseAccent: true
    $name: Sound bars use the color of the song
    $description: "The bars take the main color of the cover art. Turn off for white bars. Default: on."
  - barSensitivity: 100
    $name: Sound bar sensitivity (%)
    $description: "Lower it if the bars reach full height too easily, raise it if they stay small. Default: 100."
  - blurStrength: 100
    $name: Cover glow strength (0-100)
    $description: "Soft blurred glow behind the cover art in the media player. 0 = off. Default: 100."
  $name: Media player
- calendar:
  - clock24Hour: true
    $name: Use 24-hour clock
    $description: "Default: on."
  - weekStart: auto
    $name: First day of the week
    $description: "Default: Automatic (follow Windows region)."
    $options:
    - auto: Automatic (follow Windows region)
    - monday: Monday
    - sunday: Sunday
  $name: Calendar
- camera:
  - mirror: true
    $name: Mirror the camera image
    $description: "Default: on."
  - deviceIndex: 0
    $name: Camera to use
    $description: "0 is the first camera Windows lists, 1 the second one, and so on. Falls back to the first camera if the number does not exist. Default: 0."
  $name: Camera
- audio:
  - showVolumeHud: true
    $name: Show volume HUD
    $description: "Default: on."
  - hudDurationMs: 2300
    $name: HUD duration (ms)
    $description: "How long the volume indicator stays visible. Default: 2300."
  - volumeBarColor: "#806A6B"
    $name: Volume bar color
    $description: "Color of the volume bar, as #RRGGBB. Default: #806A6B."
  - maxApps: 3
    $name: Apps shown in the volume page (1-3)
    $description: "Default: 3."
  $name: Audio and HUD
- power:
  - showFocusToast: true
    $name: Show a toast when Focus (Do not disturb) turns on or off
    $description: "Default: on."
  - showChargeToast: true
    $name: Show charging toast when plugged in
    $description: "Default: on."
  - chargeToastMs: 2600
    $name: Charging toast duration (ms)
    $description: "Default: 2600."
  $name: Power
- clipboard:
  - showCopyToast: true
    $name: Show "Copied" toast when text is copied
    $description: "Default: on."
  - copyToastMs: 1600
    $name: Copied toast duration (ms)
    $description: "Default: 1600."
  $name: Clipboard
- privacy:
  - showMicDot: true
    $name: Show orange dot while the microphone is in use
    $description: "Default: on."
  - showCameraDot: true
    $name: Show green dot while the camera is in use
    $description: "Default: on."
  $name: Privacy indicators
- notifications:
  - enabled: true
    $name: Show Windows notifications in the notch
    $description: "Default: on."
  - seconds: 5
    $name: Notification duration (seconds)
    $description: "Default: 5."
  - test: false
    $name: Test notification
    $description: "Turn on and save to show a sample notification. Default: off."
  $name: Notifications
- snap:
  - enabled: true
    $name: Show snap layouts when dragging a window onto the notch
    $description: "Default: on."
  - triggerPx: 6
    $name: Trigger margin around the notch (px)
    $description: "The layout bar only opens when the cursor touches the notch plus this margin. Default: 6."
  - scale: 112
    $name: Layout bar size (%)
    $description: "Default: 112."
  - windowAnimMs: 240
    $name: Window snap animation (ms)
    $description: "The window glides into its place after you drop it on a layout. 0 = it jumps at once. Default: 240."
  - applyDelayMs: 120
    $name: Delay before applying a snap after the drop (ms)
    $description: "Default: 120."
  - blockTopEdgeMaximize: true
    $name: Block Windows' drag-to-top maximize preview
    $description: "While a window is dragged, the cursor is kept a few pixels below the top screen edge so Windows never shows its full-screen maximize preview. Only works when the main monitor is the top-most one. Default: on."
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
#include <shellscalingapi.h>
#include <shlobj.h>
#include <knownfolders.h>
#include <winhttp.h>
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

using std::max;  // NOLINT(misc-unused-using-decls) - needed by gdiplus.h
using std::min;  // NOLINT(misc-unused-using-decls)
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
    int shadowStrength;
    int shadowSize;
    int openGlow;
    int openGlowSize;
    bool showPanelDots;
    bool showLyrics;
    bool showLyricsInPanel;
    int lyricsBoldness;
    int textBoldness;
    int lyricsWidth;
    bool lyricsAutoWidth;
    int lyricsMaxWidth;
    int lyricsPanelWidth;
    int lyricsOffsetMs;
    int lyricsLeadMs;
    int snapWindowAnimMs;
    bool barsUseAccent;
    int barSensitivity;
    unsigned volBarRgb;
    int panelScale;
    int pageScale;
    int musicExtraWidth;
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
    int hudDurationMs;
    int maxApps;
    // Power
    bool showFocusToast;
    bool showPageDots;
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
static const float EW = 320.0f;
static const float EH = 160.0f;
// Layout of the notification panel (unscaled px).
static const float NW = 483.0f;
static const float NH = 121.0f;
// Layout of the camera page (unscaled px).
static const float CW = 650.0f;
static const float CH = 445.0f;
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
static const float VW = 520.0f;
static const float VH = 214.0f;
static const int kMaxApps = 3;

static HANDLE g_uiThread = nullptr;
static HANDLE g_mediaThread = nullptr;
static HANDLE g_notifThread = nullptr;
static HANDLE g_stop = nullptr;
static HWND volatile g_hwnd = nullptr;

static const WCHAR kClassName[] = L"WinNotch11Wnd";
static const UINT WM_REFRESH = WM_APP + 1;
static const UINT WM_VOLUME_CHANGED = WM_APP + 2;
static const UINT WM_AUDIO_DEVICE_CHANGED = WM_APP + 3;


// Window / monitor
static RECT g_mon = {};
static float g_scale = 1.0f;
static int g_winX = 0, g_winY = 0, g_winW = 0;
static bool g_hidden = false;
static bool g_dirty = true;

// Animation / interaction
static double g_curW = 0, g_curH = 0;
static double g_velW = 0, g_velH = 0;
static bool g_panelShown = false;

// "Copied" toast
static ULONGLONG g_copyStart = 0;
static double g_aCopy = 0;

// Charging toast ("Charging" on the left, lightning bolt on the right)
static bool g_prevCharging = false;
static bool g_chargeInit = false;
static ULONGLONG g_chargeUntil = 0;
static double g_aCharge = 0;

// Privacy indicators: orange dot = microphone, green dot = camera
static bool g_micInUse = false;
static bool g_camInUse = false;
static double g_aMic = 0;
static double g_aCam = 0;

// Real audio level for the collapsed sound bars
// Own minimal declaration: Windhawk's mingw headers only forward-declare IAudioMeterInformation.
struct IMyAudioMeter : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* pfPeak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* pnChannelCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 u32ChannelCount, float* afPeakValues) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* pdwHardwareSupportMask) = 0;
};
static const GUID kIidAudioMeter = {0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};
static IMyAudioMeter* g_meter = nullptr;
static ULONGLONG g_meterMade = 0;
static float g_hist[5] = {};   // newest level on the right
static float g_level[5] = {};  // smoothed bar heights, 0..1
static float g_peakRef = 0.1f; // slowly falling reference so quiet and loud audio both show
static float g_histMax = 0;
static double g_histClock = 0;

// Independent HUD states for volume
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
static float g_lastSeenVol = -1.0f;
static bool g_lastSeenMute = false;

// Pages: 0 = media, 1 = camera, 2 = calendar, 3 = volume
static int g_lastPage = 1;
static RectF g_tabCal, g_tabVol;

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
static double g_hdrSec = 0.0;     // header animation clock in seconds (0 = closed)
static double g_hdrHalfW = 0.0;   // half width of the panel the header icons are laid out for
static const double kHdrDur = 0.37;
static bool g_vsync = false;     // true while animating: frames are paced by the display
static double g_vsyncDt = 0.0;   // exact time between two display refreshes (0 = unknown)
static double g_aNotif = 0;
static RectF g_btn[3];
static double g_btnT[3] = {1.0, 1.0, 1.0};  // 0 = just pressed, 1 = at rest
static double g_playMorph = 0.0;            // 0 = play icon, 1 = pause icon
static double g_eqMix = 0.0;                // 0 = dots, 1 = live bars (top right of the panel)
static double g_trackT = 1.0;               // progress of the "new track" text slide
static std::wstring g_trackKey;
static bool g_focusOn = false;
static ULONGLONG g_focusStart = 0;
static double g_aFocus = 0.0;
struct LyricLine {
    double t;
    std::wstring text;
};
struct LyricsData {
    std::wstring key;
    std::vector<LyricLine> lines;
};
static std::mutex g_lyrMtx;
static std::shared_ptr<const LyricsData> g_lyrData;
static std::wstring g_lyrWantTitle, g_lyrWantArtist, g_lyrWantKey;
static int g_lyrWantDur = 0;
static bool g_lyrWantOn = false;
static HANDLE g_lyrWake = nullptr;
static HANDLE g_lyrThread = nullptr;
static bool g_lyricsOn = false;            // switched with the right-click menu
static bool g_lyrHave = false;             // lyrics for the current song are loaded
static std::wstring g_lyrKeyUi, g_lyrText, g_lyrPrev;
static int g_lyrIdx = -2;
static double g_lyrT = 1.0;                // 0 -> 1: the new line slides in
static double g_aLyr = 0.0;
static std::shared_ptr<const LyricsData> g_lyrCur;  // lyrics of the song on screen (UI thread)
static bool g_lyrMarquee = false;           // the closed-notch line is scrolling (needs redraws)
static double g_lyrScroll = 0.0;           // fractional line index shown in the middle of the column
static int g_lyrOffsetMs = 0;
static double g_pw0 = 320.0;               // animated width of the open panel, unscaled px
static float PanelW0() {
    return 320.0f + ((g_lyricsOn && g_lyrHave && g_settings.showLyricsInPanel)
                         ? (float)g_settings.lyricsPanelWidth
                         : 0.0f);
}
static bool g_hudDrag = false;          // dragging the volume bar of the HUD
static RectF g_hudVolBar;               // track of the volume HUD, window coordinates
static ULONGLONG g_hudUserUntil = 0;    // the user just set the volume: ignore stale readings
static std::atomic<unsigned> g_tabOrderPacked{0x3120};  // nibble i = tab at position i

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

// System stats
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
    g_settings.shadowStrength = I(L"appearance.shadowStrength", 0, 100);
    g_settings.shadowSize = I(L"appearance.shadowSize", 2, 30);
    g_settings.openGlow = I(L"appearance.openGlow", 0, 100);
    g_settings.openGlowSize = I(L"appearance.openGlowSize", 4, 100);
    g_settings.showPanelDots = B(L"media.showPanelDots");
    g_settings.showLyrics = B(L"media.showLyrics");
    g_settings.showLyricsInPanel = B(L"media.showLyricsInPanel");
    g_settings.lyricsBoldness = I(L"media.lyricsBoldness", 0, 100);
    g_settings.textBoldness = I(L"appearance.textBoldness", 0, 100);
    g_settings.lyricsWidth = I(L"media.lyricsWidth", 200, 800);
    g_settings.lyricsAutoWidth = B(L"media.lyricsAutoWidth");
    g_settings.lyricsMaxWidth = I(L"media.lyricsMaxWidth", 300, 1400);
    g_settings.lyricsPanelWidth = I(L"media.lyricsPanelWidth", 120, 420);
    g_settings.lyricsOffsetMs = I(L"media.lyricsOffsetMs", -5000, 5000);
    g_settings.lyricsLeadMs = I(L"media.lyricsLeadMs", 0, 1500);
    g_settings.snapWindowAnimMs = I(L"snap.windowAnimMs", 0, 600);
    g_settings.barsUseAccent = B(L"media.barsUseAccent");
    g_settings.barSensitivity = I(L"media.barSensitivity", 20, 300);
    {
        auto parse = [](PCWSTR name, unsigned def) {
            PCWSTR v = Wh_GetStringSetting(name);
            unsigned out = def;
            if (v) {
                const wchar_t* t = v;
                if (*t == L'#') t++;
                wchar_t* end = nullptr;
                unsigned long n = wcstoul(t, &end, 16);
                if (end && end != t && *end == 0 && wcslen(t) == 6) out = (unsigned)n;
                Wh_FreeStringSetting(v);
            }
            return out;
        };
        g_settings.volBarRgb = parse(L"audio.volumeBarColor", 0x70B8FF);
    }
    g_settings.panelScale = I(L"appearance.panelScale", 60, 130);
    g_settings.pageScale = I(L"appearance.pageScale", 60, 110);
    g_settings.musicExtraWidth = I(L"media.musicExtraWidth", 0, 120);
    {
        PCWSTR ord = Wh_GetStringSetting(L"pages.tabOrder");
        std::wstring o = ord ? ord : L"";
        Wh_FreeStringSetting(ord);
        for (auto& ch : o) ch = (wchar_t)towlower(ch);
        bool seen[4] = {false, false, false, false};
        unsigned packed = 0;
        int n = 0;
        auto add = [&](int tab) {
            if (seen[tab]) return;
            seen[tab] = true;
            packed |= (unsigned)tab << (4 * n);
            n++;
        };
        size_t pos = 0;
        while (pos < o.size()) {
            size_t e = o.find_first_of(L",;| ", pos);
            std::wstring tok = o.substr(pos, e == std::wstring::npos ? std::wstring::npos : e - pos);
            pos = e == std::wstring::npos ? o.size() : e + 1;
            if (tok == L"media" || tok == L"home" || tok == L"music") add(0);
            else if (tok == L"camera" || tok == L"cam") add(1);
            else if (tok == L"calendar" || tok == L"clock" || tok == L"date") add(2);
            else if (tok == L"volume" || tok == L"sound" || tok == L"audio") add(3);
        }
        add(0);
        add(2);
        add(1);
        add(3);
        g_tabOrderPacked = packed;
    }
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
    g_settings.hudDurationMs = I(L"audio.hudDurationMs", 600, 10000);
    g_settings.maxApps = I(L"audio.maxApps", 1, kMaxApps);

    g_settings.showFocusToast = B(L"power.showFocusToast");
    g_settings.showPageDots = B(L"pages.showPageDots");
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
    // Follow the Windows display language: the first entry of the user's preferred
    // UI languages.
    ULONG count = 0;
    WCHAR langs[512];
    ULONG size = ARRAYSIZE(langs);
    if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &count, langs, &size) && count > 0) {
        return _wcsnicmp(langs, L"vi", 2) == 0 && (langs[2] == L'-' || langs[2] == 0);
    }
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
    return tab == 1 ? CW : tab == 2 ? LW : tab == 3 ? VW : PanelW0();
}

static float PageHeight(int tab) {
    if (tab == 1) return CH;
    if (tab == 2) return LH;
    if (tab == 3) {
        int extra = std::clamp((int)g_audio.apps.size() - 1, 0, g_settings.maxApps - 1);
        return VH + 50.0f * extra;
    }
    return EH;
}

static float PG(int tab);
static float PG() {
    return g_settings.pageScale / 100.0f;
}

// The camera and volume pages are drawn a little smaller than the calendar.
static float PG(int tab) {
    return PG() * (tab == 1 ? 0.92f : 1.0f);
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
    std::vector<BYTE> lastArt;

    // Player events wake this thread; the revokers unsubscribe when replaced or destroyed.
    static std::atomic<bool> propsChanged{false};
    GlobalSystemMediaTransportControlsSessionManager::CurrentSessionChanged_revoker onSession;
    GlobalSystemMediaTransportControlsSession watched{nullptr};
    GlobalSystemMediaTransportControlsSession::MediaPropertiesChanged_revoker onProps;
    GlobalSystemMediaTransportControlsSession::PlaybackInfoChanged_revoker onPlayback;
    GlobalSystemMediaTransportControlsSession::TimelinePropertiesChanged_revoker onTimeline;
    try {
        onSession = mgr.CurrentSessionChanged(winrt::auto_revoke,
                                              [](auto&&, auto&&) { SetEvent(g_wake); });
    } catch (...) {
    }

    do {
        try {
            auto sess = mgr.GetCurrentSession();
            if (sess != watched) {
                onProps.revoke();
                onPlayback.revoke();
                onTimeline.revoke();
                watched = sess;
                if (sess) {
                    onProps = sess.MediaPropertiesChanged(winrt::auto_revoke, [](auto&&, auto&&) {
                        propsChanged = true;
                        SetEvent(g_wake);
                    });
                    onPlayback = sess.PlaybackInfoChanged(
                        winrt::auto_revoke, [](auto&&, auto&&) { SetEvent(g_wake); });
                    onTimeline = sess.TimelinePropertiesChanged(
                        winrt::auto_revoke, [](auto&&, auto&&) { SetEvent(g_wake); });
                }
            }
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
                HANDLE idle[2] = {g_stop, g_wake};
                if (WaitForMultipleObjects(2, idle, FALSE, 5000) == WAIT_OBJECT_0) break;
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
            bool reloadArt = propsChanged.exchange(false) || changed;
            if (reloadArt) {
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

            // The cover often arrives after the title, so compare the picture itself.
            bool artUpdated = reloadArt && (changed || (!bytes.empty() && bytes != lastArt));
            if (artUpdated) lastArt = bytes;

            std::lock_guard<std::mutex> lk(g_mtx);
            g_media.active = playing || paused || !title.empty();
            g_media.playing = playing;
            g_media.canSeek = canSeek;
            g_media.title = title;
            g_media.artist = artist;
            g_media.pos = pos;
            g_media.dur = dur;
            g_media.stamp = GetTickCount64();
            if (artUpdated) {
                g_media.art = std::move(bytes);
                g_media.artVer++;
            }
            g_media.ver++;
        } catch (...) {
        }
        HANDLE waits[2] = {g_stop, g_wake};
        if (WaitForMultipleObjects(2, waits, FALSE, 5000) == WAIT_OBJECT_0) break;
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
    if (mx < 1.0) return;
    double lift = 240.0 / mx;
    g_acc[0] = (int)std::min(255.0, r * lift);
    g_acc[1] = (int)std::min(255.0, g * lift);
    g_acc[2] = (int)std::min(255.0, b * lift);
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

// The app's name as the Start menu shows it, for when the notification API cannot tell.
static std::wstring ShellAppName(PCWSTR appUserModelId) {
    std::wstring name;
    IShellItem* item = nullptr;
    if (SUCCEEDED(SHCreateItemInKnownFolder(FOLDERID_AppsFolder, 0, appUserModelId,
                                            __uuidof(IShellItem), (void**)&item))) {
        PWSTR text = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &text))) {
            name = text;
            CoTaskMemFree(text);
        }
        item->Release();
    }
    return name;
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
                if (n.app.empty()) {
                    try {
                        n.app = ShellAppName(un.AppInfo().AppUserModelId().c_str());
                    } catch (...) {
                    }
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
// System stats + volume HUD triggers
// ---------------------------------------------------------------------------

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
        REGSAM view = hive == HKEY_LOCAL_MACHINE ? KEY_WOW64_64KEY : 0;
        if (RegOpenKeyExW(hive, path.c_str(), 0, KEY_READ | view, &root) != ERROR_SUCCESS) {
            continue;
        }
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

    // Wake up when Windows changes its privacy usage records.
    HKEY watchKeys[2] = {};
    HANDLE waits[3] = {g_stop};
    DWORD waitCount = 1;
    HKEY watchHives[2] = {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE};
    auto arm = [](HKEY key, HANDLE event) {
        RegNotifyChangeKeyValue(key, TRUE, REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET,
                                event, TRUE);
    };
    for (int i = 0; i < 2; i++) {
        REGSAM view = i == 1 ? KEY_WOW64_64KEY : 0;
        HKEY key = nullptr;
        if (RegOpenKeyExW(watchHives[i],
                          L"Software\\Microsoft\\Windows\\CurrentVersion\\"
                          L"CapabilityAccessManager\\ConsentStore",
                          0, KEY_NOTIFY | view, &key) != ERROR_SUCCESS) {
            continue;
        }
        HANDLE event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        arm(key, event);
        watchKeys[waitCount - 1] = key;
        waits[waitCount++] = event;
    }

    bool logged = false;
    int lastMic = -1, lastCam = -1;
    DWORD woke = WAIT_TIMEOUT;
    do {
        if (woke > WAIT_OBJECT_0 && woke < WAIT_OBJECT_0 + waitCount) {
            DWORD i = woke - WAIT_OBJECT_0;
            arm(watchKeys[i - 1], waits[i]);  // before reading, so no change is missed
        }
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
        // Capture sessions without a registry record have no notification, so keep a slow
        // fallback check: every second while a dot is lit, every 5 seconds otherwise.
    } while ((woke = WaitForMultipleObjects(waitCount, waits, FALSE,
                                            g_privMic || g_privCam ? 1000 : 5000)) !=
                 WAIT_OBJECT_0 &&
             woke != WAIT_FAILED);

    for (DWORD i = 1; i < waitCount; i++) {
        RegCloseKey(watchKeys[i - 1]);
        CloseHandle(waits[i]);
    }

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



static void TriggerVolHud(float vol, bool mute, ULONGLONG now) {
    if (!g_settings.showVolumeHud) return;
    if (now < g_hudUserUntil) {
        g_hudVol.until = std::max(g_hudVol.until, now + (ULONGLONG)g_settings.hudDurationMs);
        return;
    }
    g_hudVol.active = true;
    g_hudVol.value = std::clamp(vol, 0.0f, 1.0f);
    g_hudVol.muted = mute;
    g_hudVol.until = now + (ULONGLONG)g_settings.hudDurationMs;
    g_dirty = true;
}


// Core Audio calls these on its own threads, so they only post a message to the UI thread.
// The objects are static, so reference counting does nothing.
static std::atomic<HWND> g_volumeTarget{nullptr};

class VolumeCallback : public IAudioEndpointVolumeCallback {
  public:
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (iid == __uuidof(IUnknown) || iid == __uuidof(IAudioEndpointVolumeCallback)) {
            *out = static_cast<IAudioEndpointVolumeCallback*>(this);
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        PostMessageW(g_volumeTarget, WM_VOLUME_CHANGED, 0, 0);
        return S_OK;
    }
};

class DeviceCallback : public IMMNotificationClient {
  public:
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (iid == __uuidof(IUnknown) || iid == __uuidof(IMMNotificationClient)) {
            *out = static_cast<IMMNotificationClient*>(this);
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role,
                                                     LPCWSTR) override {
        if (flow == eRender && role == eConsole) {
            PostMessageW(g_volumeTarget, WM_AUDIO_DEVICE_CHANGED, 0, 0);
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;
    }
};

static VolumeCallback g_volumeCallback;
static DeviceCallback g_deviceCallback;
static IMMDeviceEnumerator* g_volumeEnum = nullptr;
static IAudioEndpointVolume* g_volumeEndpoint = nullptr;

static void UnwatchEndpoint() {
    if (g_volumeEndpoint) {
        g_volumeEndpoint->UnregisterControlChangeNotify(&g_volumeCallback);
        g_volumeEndpoint->Release();
        g_volumeEndpoint = nullptr;
    }
}

static void WatchDefaultEndpoint() {
    UnwatchEndpoint();
    IMMDevice* dev = nullptr;
    if (!g_volumeEnum ||
        FAILED(g_volumeEnum->GetDefaultAudioEndpoint(eRender, eConsole, &dev))) {
        return;
    }
    if (SUCCEEDED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_INPROC_SERVER, nullptr,
                                (void**)&g_volumeEndpoint))) {
        g_volumeEndpoint->RegisterControlChangeNotify(&g_volumeCallback);
    }
    dev->Release();
}

static void StartVolumeWatch(HWND hwnd) {
    g_volumeTarget = hwnd;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
                                   __uuidof(IMMDeviceEnumerator), (void**)&g_volumeEnum))) {
        g_volumeEnum->RegisterEndpointNotificationCallback(&g_deviceCallback);
        WatchDefaultEndpoint();
    }
}

static void StopVolumeWatch() {
    UnwatchEndpoint();
    if (g_volumeEnum) {
        g_volumeEnum->UnregisterEndpointNotificationCallback(&g_deviceCallback);
        g_volumeEnum->Release();
        g_volumeEnum = nullptr;
    }
}

// Reads the master volume and shows the HUD if it changed. Runs when Windows reports a change.
static void CheckVolume() {
    float vol = 0.0f;
    bool mute = false;
    if (!QueryMasterVolume(vol, mute)) return;
    if (g_lastSeenVol < 0.0f) {
        g_lastSeenVol = vol;
        g_lastSeenMute = mute;
        g_hudVol.value = g_hudVol.animValue = vol;
    } else if (std::fabs(vol - g_lastSeenVol) > 0.004f || mute != g_lastSeenMute) {
        g_lastSeenVol = vol;
        g_lastSeenMute = mute;
        TriggerVolHud(vol, mute, GetTickCount64());
    }
}


static void UpdateStats() {
    ULONGLONG now = GetTickCount64();
    SYSTEM_POWER_STATUS sps = {};
    g_charging = GetSystemPowerStatus(&sps) && !(sps.BatteryFlag & 128) && sps.ACLineStatus == 1;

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
        cal, lyr, lyrBig;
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
    g_fonts.lyr.reset(new Gdiplus::Font(f, 14 * s, FontStyleBold, UnitPixel));
    g_fonts.lyrBig.reset(new Gdiplus::Font(f, 16 * s, FontStyleBold, UnitPixel));
    g_fonts.scale = s;
}

// ---------------------------------------------------------------------------
// Drawing helpers
// ---------------------------------------------------------------------------

static Color Ca(int a, int r, int g, int b, float k) {
    return Color((BYTE)std::clamp((int)(a * k), 0, 255), (BYTE)r, (BYTE)g, (BYTE)b);
}

static Color Aw(Color c, float a) {
    return Color((BYTE)std::clamp((int)(c.GetA() * a), 0, 255), c.GetR(), c.GetG(), c.GetB());
}

static float SmoothStep01(float u) {
    u = std::clamp(u, 0.0f, 1.0f);
    return u * u * (3.0f - 2.0f * u);
}

static float PopCurve(float u) {  // 0 -> 1 with a small overshoot
    u = std::clamp(u, 0.0f, 1.0f);
    float v = u - 1.0f;
    return 1.0f + 2.4f * v * v * v + 1.4f * v * v;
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
    float bo = g_settings.textBoldness / 100.0f * 0.7f * PS();  // heavier text: a second pass
    if (bo > 0.05f) {
        RectF r2 = r;
        r2.X += bo;
        r2.Y += bo * 0.4f;
        g.DrawString(t.c_str(), -1, f, r2, &fmt, &b);
    }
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

static void DrawCameraIcon(Graphics& g, float cx, float cy, float s, Color c) {
    SolidBrush b(c);
    FillRound(g, RectF(cx - 5 * s, cy - 8.5f * s, 10 * s, 5 * s), 1.8f * s, c);
    GraphicsPath body;
    AddRoundRect(body, RectF(cx - 9.5f * s, cy - 6 * s, 19 * s, 14 * s), 3.2f * s);
    body.AddEllipse(cx - 4.6f * s, cy - 3.6f * s, 9.2f * s, 9.2f * s);
    g.FillPath(&b, &body);
    g.FillEllipse(&b, cx - 2.2f * s, cy - 1.2f * s, 4.4f * s, 4.4f * s);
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


static Color Accent(float toWhite, float k) {
    int r = g_acc[0] + (int)((255 - g_acc[0]) * toWhite);
    int gr = g_acc[1] + (int)((255 - g_acc[1]) * toWhite);
    int b = g_acc[2] + (int)((255 - g_acc[2]) * toWhite);
    return Ca(255, r, gr, b, k);
}

// ---------------------------------------------------------------------------
// Expanded panel & pages
// ---------------------------------------------------------------------------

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

// Header animation. It runs on its own clock (g_hdrSec), so it does not depend on the
// spring that moves the panel edges. Opening plays at normal speed, closing about
// three times faster.
static float HdrProgress(float delay, float span) {
    return (float)std::clamp((g_hdrSec - delay) / span, 0.0, 1.0);
}

static float EaseOutQuad(float u) {
    return u * (2.0f - u);
}

static int DaysInMonth(int year, int month) {
    static const int lengths[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    return (month == 2 && leap) ? 29 : lengths[std::clamp(month, 1, 12) - 1];
}

static void DrawCalendarPage(Graphics& g, float xL, float s, float k) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    const bool vi = UseVietnamese();
    Color white = Ca(255, 255, 255, 255, k);
    Color red = Ca(255, 255, 69, 58, k);
    Color dim = Ca(255, 135, 135, 140, k);
    Color weekend = Ca(255, 255, 255, 255, k * 0.58f);
    Color faint = Ca(255, 255, 255, 255, k * 0.2f);
    auto center = [&](const wchar_t* text, Gdiplus::Font* f, float x, float y, float w, Color c) {
        float h = f->GetSize() * 1.35f;
        DrawTextAt(g, text, f, RectF(xL + x * s - w * s / 2, y * s - h / 2, w * s, h), c,
                   StringAlignmentCenter);
    };

    // ----- Left: weekday, big clock, full date -----
    static const wchar_t* dayEn[7] = {L"SUNDAY",   L"MONDAY", L"TUESDAY", L"WEDNESDAY",
                                      L"THURSDAY", L"FRIDAY", L"SATURDAY"};
    static const wchar_t* dayVi[7] = {L"CHỦ NHẬT", L"THỨ HAI",  L"THỨ BA",  L"THỨ TƯ",
                                      L"THỨ NĂM",  L"THỨ SÁU", L"THỨ BẢY"};
    static const wchar_t* monEn[12] = {L"January", L"February", L"March",     L"April",
                                       L"May",     L"June",     L"July",      L"August",
                                       L"September", L"October", L"November", L"December"};
    WCHAR buf[48];
    center(vi ? dayVi[now.wDayOfWeek % 7] : dayEn[now.wDayOfWeek % 7], g_fonts.sub.get(), 118,
           106, 220, red);

    if (g_settings.clock24Hour) {
        swprintf(buf, 48, L"%d:%02d", now.wHour, now.wMinute);
    } else {
        int h12 = now.wHour % 12;
        if (h12 == 0) h12 = 12;
        swprintf(buf, 48, L"%d:%02d", h12, now.wMinute);
    }
    center(buf, g_fonts.clock.get(), 118, 161, 240, white);

    if (vi) {
        swprintf(buf, 48, L"%d tháng %d, %d", now.wDay, now.wMonth, now.wYear);
    } else {
        swprintf(buf, 48, L"%d %s %d", now.wDay, monEn[std::clamp((int)now.wMonth, 1, 12) - 1],
                 now.wYear);
    }
    center(buf, g_fonts.value.get(), 118, 216, 230, dim);

    // A soft vertical divider between the clock and the month.
    {
        float dx = xL + 250.0f * s;
        Color cols[3] = {Ca(0, 255, 255, 255, k), Ca(70, 255, 255, 255, k),
                         Ca(0, 255, 255, 255, k)};
        REAL pos[3] = {0.0f, 0.5f, 1.0f};
        LinearGradientBrush lg(PointF(dx, 58.0f * s), PointF(dx, 272.0f * s), cols[0], cols[2]);
        lg.SetInterpolationColors(cols, pos, 3);
        g.FillRectangle(&lg, dx, 58.0f * s, 1.0f * s, 214.0f * s);
    }

    // ----- Right: month and year, weekday row, day grid -----
    MonthLabel(now.wMonth, buf, 48);
    DrawTextAt(g, buf, g_fonts.title.get(), RectF(xL + 254 * s, 42 * s, 220 * s, 24 * s), red);
    swprintf(buf, 48, L"%d", now.wYear);
    DrawTextAt(g, buf, g_fonts.title.get(), RectF(xL + 505 * s, 42 * s, 220 * s, 24 * s), dim,
               StringAlignmentFar);

    const bool sundayFirst = WeekStartsOnSunday();
    for (int i = 0; i < 7; i++) {
        int dow = sundayFirst ? i : (i + 1) % 7;  // 0 = Sunday
        center(WeekdayLabel(dow), g_fonts.cal.get(), 280 + i * 68.5f, 81, 66,
               dow == (int)now.wDayOfWeek ? red : dim);
    }
    FillRound(g, RectF(xL + 254 * s, 96 * s, 471 * s, 1.0f * s), 0.5f * s,
              Ca(255, 255, 255, 255, k * 0.1f));

    SYSTEMTIME first = {};
    first.wYear = now.wYear;
    first.wMonth = now.wMonth;
    first.wDay = 1;
    FILETIME ft;
    SystemTimeToFileTime(&first, &ft);
    FileTimeToSystemTime(&ft, &first);
    int offset = sundayFirst ? first.wDayOfWeek : (first.wDayOfWeek + 6) % 7;
    int len = DaysInMonth(now.wYear, now.wMonth);
    int prevLen = now.wMonth == 1 ? 31 : DaysInMonth(now.wYear, now.wMonth - 1);
    int rows = (offset + len + 6) / 7;

    for (int cell = 0; cell < rows * 7; cell++) {
        int col = cell % 7, row = cell / 7;
        int dow = sundayFirst ? col : (col + 1) % 7;
        float x = 280 + col * 68.5f;
        float y = 117 + row * 30.0f;
        int day = cell - offset + 1;
        Color tc = (dow == 0 || dow == 6) ? weekend : white;
        if (day < 1) {
            day = prevLen + day;
            tc = faint;
        } else if (day > len) {
            day -= len;
            tc = faint;
        } else if (day == now.wDay) {
            SolidBrush halo(Ca(60, 255, 69, 58, k));
            g.FillEllipse(&halo, xL + (x - 19) * s, (y - 19) * s, 38 * s, 38 * s);
            SolidBrush b(red);
            g.FillEllipse(&b, xL + (x - 14) * s, (y - 14) * s, 28 * s, 28 * s);
            tc = white;
        }
        swprintf(buf, 48, L"%d", day);
        center(buf, g_fonts.cal.get(), x, y, 44, tc);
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
    Color dim = Ca(255, 135, 135, 140, k);
    Color ic = row.mute ? dim : white;
    float cy = y * s;
    float ix = xL + 36 * s;
    std::wstring label;
    if (i == 0) {
        DrawHeadphoneIcon(g, ix, cy, s, ic);
        label = row.present ? row.device : T().noDevice;
    } else if (i == 1) {
        DrawMicIcon(g, ix, cy, s, ic);
        label = row.present ? row.device : T().noDevice;
    } else {
        Bitmap* icon = AppIcon(row.key);
        if (icon) {
            ImageAttributes ia;
            ColorMatrix cm;
            memset(&cm, 0, sizeof(cm));
            for (int n = 0; n < 5; n++) cm.m[n][n] = 1.0f;
            cm.m[3][3] = k * (row.mute ? 0.45f : 1.0f);
            ia.SetColorMatrix(&cm);
            g.DrawImage(icon, RectF(ix - 12 * s, cy - 12 * s, 24 * s, 24 * s), 0.0f, 0.0f, 48.0f,
                        48.0f, UnitPixel, &ia);
        }
        label = row.name;
    }
    // The icon mutes, the name switches the device (or opens the app's sound settings).
    g_volMute[i] = RectF(ix - 17 * s, cy - 17 * s, 34 * s, 34 * s);
    g_volBox[i] = RectF(xL + 62 * s, cy - 16 * s, 124 * s, 32 * s);
    DrawTextAt(g, label, g_fonts.value.get(), RectF(xL + 62 * s, cy - 10 * s, 124 * s, 22 * s),
               row.mute ? dim : white);

    float x0 = xL + 196 * s, w = 250 * s;
    g_volTrack[i] = RectF(x0, cy - 16 * s, w, 32 * s);
    FillRound(g, RectF(x0, cy - 2.5f * s, w, 5 * s), 2.5f * s, Ca(255, 80, 80, 84, k));
    float v = std::clamp(row.volume, 0.0f, 1.0f);
    if (v > 0.01f) {
        FillRound(g, RectF(x0, cy - 2.5f * s, w * v, 5 * s), 2.5f * s,
                  row.mute ? dim : Ca(255, 138, 180, 188, k));
    }
    float d = (g_volDrag == i ? 20.0f : 16.0f) * s;
    SolidBrush knob(white);
    g.FillEllipse(&knob, x0 + w * v - d / 2, cy - d / 2, d, d);

    WCHAR pct[16];
    swprintf(pct, 16, L"%d", (int)std::lround(v * 100));
    DrawTextAt(g, pct, g_fonts.value.get(), RectF(xL + 452 * s, cy - 10 * s, 44 * s, 22 * s), dim,
               StringAlignmentFar);
}

static void DrawVolumePage(Graphics& g, float xL, float s, float k) {
    Color dim = Ca(255, 135, 135, 140, k);
    for (int i = 0; i < 2 + kMaxApps; i++) {
        g_volTrack[i] = g_volMute[i] = g_volBox[i] = RectF();
    }
    DrawVolumeRow(g, 0, g_audio.out, 48, xL, s, k);
    DrawVolumeRow(g, 1, g_audio.in, 100, xL, s, k);
    FillRound(g, RectF(xL + 26 * s, 132 * s, 468 * s, 1 * s), 0.5f * s,
              Ca(255, 255, 255, 255, k * 0.12f));
    int n = std::min((int)g_audio.apps.size(), g_settings.maxApps);
    for (int i = 0; i < n; i++) {
        DrawVolumeRow(g, 2 + i, g_audio.apps[i], 168 + 50.0f * i, xL, s, k);
    }
    if (n == 0) {
        DrawTextAt(g, T().noApps, g_fonts.value.get(), RectF(xL + 36 * s, 156 * s, 440 * s, 22 * s),
                   dim);
    }
}

static void DrawCameraPage(Graphics& g, float edgeL, float edgeR, float H, float s, float k) {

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

// A plain rounded sound bar.
static void FillGlossBar(Graphics& g, RectF r, Color c, float s) {
    (void)s;
    if (r.Width < 0.5f || r.Height < 0.5f || c.GetA() == 0) return;
    FillRound(g, r, r.Width / 2.0f, c);
}

// Lyrics text, a little heavier than the normal bold font: fill plus a thin outline.
static void DrawLyricGlyphs(Graphics& g, const std::wstring& t, Gdiplus::Font* f, float x, float y,
                            Color c, float s) {
    if (t.empty() || c.GetA() == 0 || !g_fonts.family) return;
    GraphicsPath p;
    p.AddString(t.c_str(), -1, g_fonts.family.get(), (INT)f->GetStyle(), f->GetSize(),
                PointF(x, y), StringFormat::GenericTypographic());
    SolidBrush b(c);
    g.FillPath(&b, &p);
    float th = std::max(g_settings.lyricsBoldness, g_settings.textBoldness) / 100.0f * 1.2f * s;
    if (th > 0.05f) {
        Pen pen(c, th);
        pen.SetLineJoin(LineJoinRound);
        g.DrawPath(&pen, &p);
    }
}

static float MeasureLyricW(Graphics& g, const std::wstring& t, Gdiplus::Font* f) {
    RectF box;
    g.MeasureString(t.c_str(), -1, f, PointF(0.0f, 0.0f), StringFormat::GenericTypographic(), &box);
    return box.Width;
}

// Words of the current closed-notch line with their x positions (cached).
struct LyrWord {
    std::wstring w;
    float x;
    float wd;
};
struct LyrLayout {
    std::wstring text;
    float fs = 0.0f;
    float width = 0.0f;
    std::vector<LyrWord> words;
};
static LyrLayout g_lyrLay;

static void BuildLyrLayout(Graphics& g, const std::wstring& text, Gdiplus::Font* f, LyrLayout& lay) {
    lay.text = text;
    lay.fs = f->GetSize();
    lay.words.clear();
    lay.width = MeasureLyricW(g, text, f);
    size_t i = 0, n = text.size();
    while (i < n) {
        while (i < n && text[i] == L' ') i++;
        if (i >= n) break;
        size_t j = i;
        if (text[i] >= 0x2E80) {
            j = i + 1;
        } else {
            while (j < n && text[j] != L' ' && text[j] < 0x2E80) j++;
        }
        std::wstring tok = text.substr(i, j - i);
        float wd = MeasureLyricW(g, tok, f);
        float x = MeasureLyricW(g, text.substr(0, j), f) - wd;
        lay.words.push_back({tok, std::max(0.0f, x), wd});
        i = j;
    }
}

// Width the closed notch needs for the current line (used for the automatic width).
static double LyricWantedWidth(double s) {
    double minW = g_settings.lyricsWidth * s;
    if (!g_settings.lyricsAutoWidth || g_lyrText.empty()) return minW;
    static std::wstring cText;
    static float cFs = 0.0f;
    static float cW = 0.0f;
    EnsureFonts();
    Gdiplus::Font* f = g_fonts.lyr.get();
    if (!f) return minW;
    if (cText != g_lyrText || cFs != f->GetSize()) {
        HDC dc = GetDC(nullptr);
        {
            Graphics gg(dc);
            cW = MeasureLyricW(gg, g_lyrText, f);
        }
        ReleaseDC(nullptr, dc);
        cText = g_lyrText;
        cFs = f->GetSize();
    }
    float art = g_settings.height * (float)s - 12.0f * (float)s;
    double need = cW + 10.0 * s + art + 10.0 * s + 44.0 * s + 8.0 * s;
    double maxW = std::max((double)g_settings.lyricsMaxWidth * s, minW);
    return std::clamp(need, minW, maxW);
}

// The current line on the closed notch. Words rise in one after another, the part that is
// being sung lights up as the song goes, and a line that is still too long follows the
// singing across the notch.
static void DrawLyricLine(Graphics& g, RectF area, float k, float s) {
    g_lyrMarquee = false;
    if (k <= 0.01f || area.Width < 10.0f) return;
    Gdiplus::Font* f = g_fonts.lyr.get();
    if (!f) return;
    float u = std::clamp((float)g_lyrT, 0.0f, 1.0f);
    float ue = 1.0f - (1.0f - u) * (1.0f - u) * (1.0f - u);
    float fh = f->GetHeight(&g);
    float ty = area.Y + (area.Height - fh) / 2.0f;

    // How far the song is through the current line (only used to scroll a line that is too long).
    float kp = 0.0f;
    std::shared_ptr<const LyricsData> d = g_lyrCur;
    if (d && g_lyrIdx >= 0 && g_lyrIdx < (int)d->lines.size()) {
        double t0 = d->lines[g_lyrIdx].t;
        double t1 = (g_lyrIdx + 1 < (int)d->lines.size()) ? d->lines[g_lyrIdx + 1].t : t0 + 5.0;
        double dur = std::max(0.6, t1 - t0);
        double e = CurrentPos() + g_lyrOffsetMs / 1000.0 - t0;
        kp = (float)std::clamp(e / dur, 0.0, 1.0);
    }

    GraphicsState st = g.Save();
    g.SetClip(area, CombineModeIntersect);

    if (!g_lyrPrev.empty() && u < 1.0f) {
        float w = MeasureLyricW(g, g_lyrPrev, f);
        float x = w > area.Width ? area.X + area.Width - w : area.X + (area.Width - w) / 2.0f;
        DrawLyricGlyphs(g, g_lyrPrev, f, x, ty - ue * area.Height * 0.7f,
                        Accent(0.62f, k * (1.0f - ue)), s);
    }

    if (!g_lyrText.empty()) {
        if (g_lyrLay.text != g_lyrText || g_lyrLay.fs != f->GetSize()) {
            BuildLyrLayout(g, g_lyrText, f, g_lyrLay);
        }
        const LyrLayout& lay = g_lyrLay;
        float over = std::max(0.0f, lay.width - area.Width);
        float x0;
        bool scrolling = false;
        if (over > 0.0f) {
            // The start stays readable first, then the line glides across and its end is in
            // view when it is sung.
            float pr = std::clamp((kp - 0.10f) / 0.78f, 0.0f, 1.0f);
            pr = pr * pr * (3.0f - 2.0f * pr);
            x0 = area.X - over * pr;
            scrolling = kp < 0.9f;
        } else {
            x0 = area.X + (area.Width - lay.width) / 2.0f;
        }
        int nw = (int)lay.words.size();
        const float stag = 0.6f;
        float edge = 18.0f * s;
        for (int i = 0; i < nw; i++) {
            const LyrWord& wd = lay.words[i];
            float delay = stag * (nw > 1 ? (float)i / (float)(nw - 1) : 0.0f);
            float ti = std::clamp((ue - delay) / (1.0f - stag), 0.0f, 1.0f);
            if (ti <= 0.0f) continue;
            float yo = (1.0f - PopCurve(ti)) * 9.0f * s;
            float wx = x0 + wd.x;
            float a = k * ti;
            if (over > 0.0f) {
                float cxw = wx + wd.wd / 2.0f;
                float fe = std::min(std::clamp((cxw - area.X) / edge, 0.0f, 1.0f),
                                    std::clamp((area.GetRight() - cxw) / edge, 0.0f, 1.0f));
                a *= fe;
            }
            if (a <= 0.01f) continue;
            DrawLyricGlyphs(g, wd.w, f, wx, ty + yo, Accent(0.62f, a), s);
        }
        if (scrolling) g_lyrMarquee = true;
        if (u < 1.0f) g_lyrMarquee = true;
    }
    g.Restore(st);
}

// Splits one lyric line into several short lines that fit `maxW`.
static void WrapLyricText(Graphics& g, const std::wstring& text, Gdiplus::Font* f, float maxW,
                          std::vector<std::wstring>& out) {
    out.clear();
    std::wstring cur;
    size_t i = 0, n = text.size();
    while (i < n) {
        bool sp = false;
        while (i < n && text[i] == L' ') {
            sp = true;
            i++;
        }
        if (i >= n) break;
        size_t j = i;
        if (text[i] >= 0x2E80) {
            j = i + 1;
        } else {
            while (j < n && text[j] != L' ' && text[j] < 0x2E80) j++;
        }
        std::wstring tok = text.substr(i, j - i);
        i = j;
        std::wstring cand = cur.empty() ? tok : (sp ? cur + L" " + tok : cur + tok);
        if (MeasureLyricW(g, cand, f) <= maxW) {
            cur = cand;
            continue;
        }
        if (!cur.empty()) {
            out.push_back(cur);
            cur.clear();
        }
        if (MeasureLyricW(g, tok, f) <= maxW) {
            cur = tok;
            continue;
        }
        std::wstring part;
        for (wchar_t ch : tok) {
            if (!part.empty() && MeasureLyricW(g, part + ch, f) > maxW) {
                out.push_back(part);
                part.clear();
            }
            part += ch;
        }
        cur = part;
    }
    if (!cur.empty()) out.push_back(cur);
    if (out.empty()) out.push_back(text);
}

struct LyrWrapCache {
    std::wstring text;
    int w = -1;
    float fs = 0.0f;
    std::vector<std::wstring> lines;
};
static LyrWrapCache g_wrapCur, g_wrapPrev;

static const std::vector<std::wstring>& WrapCached(Graphics& g, LyrWrapCache& c, const std::wstring& t,
                                                   Gdiplus::Font* f, float room) {
    if (c.text != t || c.w != (int)room || c.fs != f->GetSize()) {
        c.text = t;
        c.w = (int)room;
        c.fs = f->GetSize();
        WrapLyricText(g, t, f, room, c.lines);
    }
    return c.lines;
}

// One block of left-aligned wrapped text, with a soft shadow so it stays readable on the cover.
static void DrawLyricBlock(Graphics& g, const std::vector<std::wstring>& ls, Gdiplus::Font* f,
                           RectF col, float cy, float lh, float a, float s) {
    if (a <= 0.01f || ls.empty()) return;
    float top = cy - (float)ls.size() * lh / 2.0f;
    for (size_t i = 0; i < ls.size(); i++) {
        float x = col.GetRight() - 18.0f * s - MeasureLyricW(g, ls[i], f);  // right aligned
        float y = top + (float)i * lh;
        DrawLyricGlyphs(g, ls[i], f, x + 0.8f * s, y + 1.2f * s, Ca(255, 0, 0, 0, a * 0.4f), s);
        DrawLyricGlyphs(g, ls[i], f, x, y, Accent(0.88f, a), s);
    }
}

// The lyrics column on the right of the open notch: a blurred copy of the cover as the
// background and only the current line, large and centred. The line changes with a soft slide.
static void DrawLyricColumn(Graphics& g, float x, float w, float s, float k) {
    Gdiplus::Font* f = g_fonts.lyrBig.get();
    if (!f || w < 40.0f * s || k <= 0.01f) return;
    RectF col(x, 6.0f * s, w - 6.0f * s, EH * s - 12.0f * s);
    GraphicsState st = g.Save();
    GraphicsPath cp;
    AddRoundRect(cp, col, 18.0f * s);
    g.SetClip(&cp, CombineModeIntersect);
    // Background: a dark tint of the song colour with the cover very faintly on top (it is the
    // small 32 px copy, so it is soft), then a black feathered edge that melts into the notch.
    {
        SolidBrush base(Ca(255, (int)(g_acc[0] * 0.09f), (int)(g_acc[1] * 0.09f), (int)(g_acc[2] * 0.09f), k));
        g.FillRectangle(&base, col);
        if (g_halo) {
            // The smooth, pre-blurred copy of the cover (no visible pixels), very faint.
            ImageAttributes ia;
            ColorMatrix cm;
            memset(&cm, 0, sizeof(cm));
            for (int i = 0; i < 5; i++) cm.m[i][i] = 1.0f;
            cm.m[3][3] = k * 0.30f;
            ia.SetColorMatrix(&cm);
            ia.SetWrapMode(WrapModeClamp);
            GraphicsState s2 = g.Save();
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            g.DrawImage(g_halo.get(), col, 0.0f, 0.0f, (REAL)kHaloSize, (REAL)kHaloSize, UnitPixel, &ia);
            g.Restore(s2);
        }
        SolidBrush veil(Ca(255, 0, 0, 0, k * 0.38f));
        g.FillRectangle(&veil, col);
        // Feathered edge: each layer darkens everything outside a slightly smaller rounded
        // rectangle, so the darkness is highest at the rim and fades smoothly inwards.
        const int layers = 28;
        const float step = 1.0f * s;
        const float aLayer = 1.0f - std::pow(0.06f, 1.0f / (float)layers);
        for (int i = 0; i < layers; i++) {
            float inset = (float)(i + 1) * step;
            RectF inner(col.X + inset, col.Y + inset, col.Width - 2.0f * inset, col.Height - 2.0f * inset);
            if (inner.Width < 8.0f * s || inner.Height < 8.0f * s) break;
            GraphicsPath ring;
            ring.SetFillMode(FillModeAlternate);
            AddRoundRect(ring, col, 18.0f * s);
            AddRoundRect(ring, inner, std::max(2.0f * s, 18.0f * s - inset));
            SolidBrush rb(Ca(255, 0, 0, 0, k * aLayer));
            g.FillPath(&rb, &ring);
        }
    }

    const float padX = 18.0f * s;
    const float room = std::max(20.0f * s, col.Width - 2.0f * padX);
    const float lh = f->GetSize() * 1.28f;
    const float availH = col.Height - 20.0f * s;
    float u = SmoothStep01((float)g_lyrT);
    float cy = col.Y + col.Height / 2.0f;

    auto drawOne = [&](const std::wstring& text, LyrWrapCache& cache, float a, float dy) {
        if (text.empty() || a <= 0.01f) return;
        const std::vector<std::wstring>& ls = WrapCached(g, cache, text, f, room);
        float totalH = (float)ls.size() * lh;
        float fit = totalH > availH ? availH / totalH : 1.0f;  // very long lines shrink a little
        GraphicsState s3 = g.Save();
        g.TranslateTransform(col.GetRight(), cy + dy);
        g.ScaleTransform(fit, fit);
        g.TranslateTransform(-col.GetRight(), -cy);
        DrawLyricBlock(g, ls, f, col, cy, lh, a, s);
        g.Restore(s3);
    };
    float slide = 16.0f * s;
    // Before the first line (or in an empty gap) the next line is shown, a little dimmer.
    static std::wstring lastPreview;
    std::wstring shown = g_lyrText;
    bool preview = false;
    if (shown.empty() && g_lyrCur) {
        int nl = (int)g_lyrCur->lines.size();
        for (int j = std::max(0, g_lyrIdx + 1); j < nl; j++) {
            if (!g_lyrCur->lines[j].text.empty()) {
                shown = g_lyrCur->lines[j].text;
                preview = true;
                break;
            }
        }
    }
    if (!g_lyrPrev.empty() && u < 1.0f) drawOne(g_lyrPrev, g_wrapPrev, k * (1.0f - u), -u * slide);
    if (preview) {
        lastPreview = shown;
        drawOne(shown, g_wrapCur, k * u * 0.55f, (1.0f - u) * slide);
    } else if (g_lyrPrev.empty() && !shown.empty() && shown == lastPreview) {
        drawOne(shown, g_wrapCur, k * (0.55f + 0.45f * u), 0.0f);  // the preview becomes the line
    } else {
        drawOne(shown, g_wrapCur, k * u, (1.0f - u) * slide);
    }
    g.Restore(st);
}

// The collapsed notch widens and shows the current line between the cover and the bars.
static void DrawLyricsCollapsed(Graphics& g, float xL, float xR, float H, float s, float k) {
    float H0 = g_settings.height * s;
    float ar = H0 - 12 * s;
    float left = xL + 10 * s + ar + 10 * s;
    float right = xR - 44 * s;
    DrawLyricLine(g, RectF(left, (H - 22 * s) / 2, right - left, 22 * s), k, s);
}

static void DrawExpanded(Graphics& g, float xL, float edgeL, float edgeR, float s, float k,
                         float kTop, float topY) {
    (void)edgeL;
    (void)edgeR;
    (void)kTop;
    (void)topY;
    const float oy = 5.0f * s;  // the whole layout sits a little lower
    auto rc = [&](float x, float y, float w, float h) {
        return RectF(xL + x * s, y * s + oy, w * s, h * s);
    };
    Color white = Ca(255, 255, 255, 255, k);
    Color accent = Accent(0.0f, k);
    Color accentSoft = Accent(0.12f, k);
    Color ctrl = g_ui.active ? Accent(0.82f, k) : white;

    // When the track changes the text slides in from the right.
    float tk = SmoothStep01((float)g_trackT);
    float tdx = (1.0f - tk) * 14.0f * s;
    float kt = k * tk;
    Color whiteT = Ca(255, 255, 255, 255, kt);
    Color grayT = Ca(255, 160, 160, 168, kt);
    Color mutedT = Ca(255, (g_acc[0] + 160) / 2, (g_acc[1] + 160) / 2, (g_acc[2] + 168) / 2, kt);

    std::wstring title = g_ui.active ? (g_ui.title.empty() ? T().unknownTitle : g_ui.title)
                                     : T().nothingPlaying;
    DrawTextAt(g, title, g_fonts.title.get(), RectF(xL + 76 * s + tdx, 15 * s + oy, 186 * s, 24 * s),
               whiteT);
    std::wstring artist = !g_ui.active ? T().artistHint
                          : (g_ui.artist.empty() ? T().unknownArtist : g_ui.artist);
    DrawTextAt(g, artist, g_fonts.sub.get(), RectF(xL + 76 * s + tdx, 39 * s + oy, 186 * s, 19 * s),
               g_ui.active ? mutedT : grayT);

    if (g_lyricsOn && g_lyrHave && g_settings.showLyricsInPanel) {
        DrawLyricColumn(g, xL + EW * s, g_settings.lyricsPanelWidth * s, s, k);
    }

    // Equalizer at the top right: dots while paused, live bars while playing.
    if (g_settings.showPanelDots) {
        float em = (float)g_eqMix;
        const int N = 4;
        float bw = 2.6f * s, gp = 2.4f * s;
        float tot = N * bw + (N - 1) * gp;
        float x0 = xL + (EW - 20) * s - tot;
        float cy2 = 28.0f * s + oy, maxh = 18.0f * s;
        float ek = k * (0.5f + 0.5f * em);
        Color ec = g_settings.barsUseAccent ? Accent(0.3f, ek) : Ca(255, 255, 255, 255, ek);
        for (int i = 0; i < N; i++) {
            float lv = std::max(bw, maxh * g_level[i]);
            float h = bw + (lv - bw) * em;
            FillGlossBar(g, RectF(x0 + i * (bw + gp), cy2 - h / 2, bw, h), ec, s);
        }
    }

    bool seekable = g_ui.active && g_ui.canSeek && g_ui.dur > 0;
    float grow = (float)g_barGrow;
    float th = 4.0f + 5.5f * grow;
    const float trackX = 62.0f, trackW = EW - 62.0f - 68.0f;
    RectF track = rc(trackX, 83 - th / 2, trackW, th);
    g_seekHit = rc(trackX - 6, 71, trackW + 12, 24);
    FillRound(g, track, track.Height / 2, Ca(255, 255, 255, 255, k * (0.16f + 0.06f * grow)));
    WCHAR t1[16] = L"0:00", t2[20] = L"-0:00";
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
        (void)seekable;  // no knob dot: the filled bar alone shows the position
        FmtTime(pos, t1, 16);
        WCHAR rem[16];
        FmtTime(std::max(0.0, g_ui.dur - pos), rem, 16);
        swprintf(t2, 20, L"-%s", rem);

        if (g_dragging && grow > 0.05f) {
            float bw = 48.0f * s, bh = 19.0f * s;
            float bx = std::clamp(knobX - bw / 2, track.X, track.X + track.Width - bw);
            float by = knobY - (14.0f + 14.0f * grow) * s;
            FillRound(g, RectF(bx, by, bw, bh), bh / 2, Ca(255, 245, 245, 248, k * grow));
            DrawTextAt(g, t1, g_fonts.small.get(), RectF(bx - 4 * s, by + 1.5f * s, bw + 8 * s, bh),
                       Ca(255, 10, 10, 12, k * grow), StringAlignmentCenter);
        }
    }
    DrawTextAt(g, t1, g_fonts.small.get(), rc(18, 74, 44, 17), accentSoft);
    DrawTextAt(g, t2, g_fonts.small.get(), rc(EW - 66, 74, 48, 17), accentSoft, StringAlignmentFar);

    // Controls: previous, play / pause, next. While the seek bar is hot (hover or drag) it
    // grows and the controls below soften: they fade and are drawn as a faint ghost.
    float cy = 120 * s + oy;
    float cxs[3] = {xL + (EW / 2 - 62) * s, xL + (EW / 2) * s, xL + (EW / 2 + 62) * s};
    float dimK = 1.0f - 0.72f * grow;
    float blurR = 2.8f * s * grow;
    auto icons = [&](int i, Color c) {
        if (i == 1) {
            float m = SmoothStep01((float)g_playMorph);
            if (m < 0.99f) {
                GraphicsState s2 = g.Save();
                float q = 0.75f + 0.25f * (1.0f - m);
                g.ScaleTransform(q, q);
                DrawPlayIcon(g, 0, 0, 8.5f * s, Aw(c, 1.0f - m), false);
                g.Restore(s2);
            }
            if (m > 0.01f) {
                GraphicsState s2 = g.Save();
                float q = 0.75f + 0.25f * m;
                g.ScaleTransform(q, q);
                DrawPlayIcon(g, 0, 0, 8.5f * s, Aw(c, m), true);
                g.Restore(s2);
            }
        } else {
            DrawSeekIcon(g, 0, 0, 10.0f * s, c, i == 2);
        }
    };
    for (int i = 0; i < 3; i++) {
        g_btn[i] = RectF(cxs[i] - 26 * s, cy - 20 * s, 52 * s, 40 * s);
        float t = (float)g_btnT[i];
        float press = 1.0f - SmoothStep01(t);
        float wave = std::sin(3.14159265f * std::min(1.0f, t));
        if (press > 0.01f) {
            FillRound(g, RectF(cxs[i] - 20 * s, cy - 20 * s, 40 * s, 40 * s), 12 * s,
                      Ca(255, 255, 255, 255, k * 0.20f * press * dimK));
        }
        float dx = i == 0 ? -wave * 6.0f * s : (i == 2 ? wave * 6.0f * s : 0.0f);
        float sc = 1.0f - 0.14f * wave;
        auto at = [&](float ox, float oy2, Color c) {
            GraphicsState st = g.Save();
            g.TranslateTransform(cxs[i] + dx + ox, cy + oy2);
            g.ScaleTransform(sc, sc);
            icons(i, c);
            g.Restore(st);
        };
        if (grow > 0.04f) {
            const float off[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
            for (auto& o : off) at(o[0] * blurR, o[1] * blurR, Aw(ctrl, dimK * 0.3f));
            at(0, 0, Aw(ctrl, dimK * 0.55f));
        } else {
            at(0, 0, Aw(ctrl, dimK));
        }
    }
}

// Small dots at the bottom: which page of the scroll order is showing.
static void DrawPageDots(Graphics& g, float cx, float H, float s, float k) {
    if (k <= 0.01f || !g_settings.showPageDots) return;
    unsigned packed = g_tabOrderPacked.load();
    int list[4];
    int n = 0;
    for (int i = 0; i < 4; i++) {
        int tab = (int)((packed >> (4 * i)) & 0xF);
        if (TabEnabled(tab)) list[n++] = tab;
    }
    if (n < 2) return;
    (void)H;
    float r = 2.3f * s, gap = 10.0f * s;
    float x0 = cx + (float)g_curW / 2.0f - 18.0f * s - (n - 1) * gap;
    float y = 12.0f * s;
    for (int i = 0; i < n; i++) {
        bool on = list[i] == g_tab;
        float rr = on ? r * 1.15f : r;
        SolidBrush b(Ca(255, 255, 255, 255, k * (on ? 0.9f : 0.28f)));
        g.FillEllipse(&b, x0 + i * gap - rr, y - rr, rr * 2, rr * 2);
    }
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
        float bw = 3.0f * s, gap = 2.2f * s;
        float total = N * bw + (N - 1) * gap;
        float x0 = xR - 14 * s - total;
        float maxh = H0 - 14 * s;
        Color bc = g_settings.barsUseAccent ? Accent(0.3f, barsK) : Ca(255, 255, 255, 255, barsK);
        for (int i = 0; i < N; i++) {
            float h = std::max(bw, maxh * g_level[i]);
            FillGlossBar(g, RectF(x0 + i * (bw + gap), (H - h) / 2, bw, h), bc, s);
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
    // The card settles in layers: the avatar first, then the texts, then the timer bar.
    float kT = std::clamp((k - 0.2f) / 0.8f, 0.0f, 1.0f);
    float kB = std::clamp((k - 0.4f) / 0.6f, 0.0f, 1.0f);
    float sc = 0.94f + 0.06f * SmoothStep01(k);
    float midX = xL + NW * s / 2;
    GraphicsState ns = g.Save();
    g.TranslateTransform(midX, 0.0f);
    g.ScaleTransform(sc, sc);
    g.TranslateTransform(-midX, (1.0f - SmoothStep01(kT)) * 6.0f * s);

    auto rc = [&](float x, float y, float w, float h) {
        return RectF(xL + x * s, y * s, w * s, h * s);
    };
    Color white = Ca(255, 255, 255, 255, k);
    Color whiteT = Ca(255, 255, 255, 255, kT);
    Color soft = Ca(255, 215, 215, 220, kT);
    Color gray = Ca(255, 150, 150, 156, kT);

    SolidBrush circle(Ca(255, 99, 99, 104, k));
    g.FillEllipse(&circle, rc(22.5f, 36.5f, 49, 49));
    // With no app name, use the title, so the circle is never empty.
    DrawTextAt(g, Initials(g_notif.app.empty() ? g_notif.title : g_notif.app), g_fonts.avatar.get(), rc(17, 47, 60, 30), white,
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

    DrawTextAt(g, g_notif.title, g_fonts.nTitle.get(), rc(87, 38, 315, 21), whiteT);
    DrawTextAt(g, T().now, g_fonts.small.get(), rc(402, 40, 60, 17), gray, StringAlignmentFar);
    DrawTextAt(g, g_notif.body, g_fonts.nBody.get(), rc(87, 65, 375, 20), soft);

    RectF track = rc(25, 99, 434, 3);
    FillRound(g, track, 1.5f * s, Ca(255, 255, 255, 255, kB * 0.18f));
    float ratio = (float)std::clamp(g_notifElapsed / g_settings.notificationSeconds, 0.0, 1.0);
    if (ratio > 0.005f) {
        RectF fill = track;
        fill.Width = track.Width * ratio;
        FillRound(g, fill, 1.5f * s, Ca(255, 180, 180, 186, kB));
    }
    g.Restore(ns);
}

// ---------------------------------------------------------------------------
// Side-expanded toasts: Copy, Charging, volume HUD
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

// A number whose digits roll up or down like a counter. `value` may be fractional: the
// ones digit then sits between two digits and slides while the value changes.
static void DrawRollNumber(Graphics& g, float xRight, float cy, float s, float k, float value,
                           bool pct) {
    value = std::clamp(value, 0.0f, 100.0f);
    float fl = std::floor(value);
    value = fl + SmoothStep01((value - fl - 0.3f) / 0.4f);
    const float lineH = 18.0f * s, dw = 8.0f * s, pw = pct ? 13.0f * s : 0.0f;
    int nd = value >= 99.5f ? 3 : (value >= 9.5f ? 2 : 1);
    float x0 = xRight - nd * dw - pw;
    Gdiplus::Font* font = g_fonts.toast.get();
    const float bold = 0.55f * s;  // faux-bold: the glyph is drawn twice, slightly apart
    if (pct) {
        for (int b = 0; b < 2; b++) {
            DrawTextAt(g, L"%", font, RectF(x0 + nd * dw + b * bold, cy - 8.5f * s, pw + 6 * s, lineH),
                       Ca(255, 255, 255, 255, k));
        }
    }
    static const float p10[3] = {1.0f, 10.0f, 100.0f};
    for (int p = nd - 1; p >= 0; p--) {
        float x = x0 + (nd - 1 - p) * dw;
        float q = value / p10[p];
        float base = std::floor(q);
        float f = q - base;
        // A higher digit only turns while the digit below it wraps from 9 to 0.
        float carry = 1.0f / p10[p];
        float slide = p == 0 ? f : std::clamp((f - (1.0f - carry)) / carry, 0.0f, 1.0f);
        int cur = (int)base % 10, nxt = ((int)base + 1) % 10;
        GraphicsState st = g.Save();
        g.SetClip(RectF(x - 1 * s, cy - lineH / 2, dw + 2 * s, lineH), CombineModeIntersect);
        WCHAR c1[2] = {(WCHAR)(L'0' + cur), 0}, c2[2] = {(WCHAR)(L'0' + nxt), 0};
        bool showCur = !(p > 0 && base < 1.0f);
        for (int b = 0; b < 2; b++) {
            float bx = x + b * bold;
            if (showCur) {
                DrawTextAt(g, c1, font, RectF(bx, cy - 8.5f * s - slide * lineH, dw, lineH),
                           Ca(255, 255, 255, 255, k * (1.0f - slide)), StringAlignmentCenter);
            }
            if (slide > 0.01f) {
                DrawTextAt(g, c2, font, RectF(bx, cy - 8.5f * s + (1.0f - slide) * lineH, dw, lineH),
                           Ca(255, 255, 255, 255, k * slide), StringAlignmentCenter);
            }
        }
        g.Restore(st);
    }
}

static void DrawChargeToast(Graphics& g, float xL, float xR, float H, float s, float k) {
    float cy = H / 2.0f;
    double el = g_chargeUntil
                    ? ((double)GetTickCount64() - (double)g_chargeUntil +
                       (double)g_settings.chargeToastMs) / 1000.0
                    : 10.0;
    float boltScale = 0.72f * (0.35f + 0.65f * PopCurve((float)(el - 0.05) / 0.45f));

    // Only the word on the left and a lightning bolt on the right.
    DrawTextAt(g, T().charging, g_fonts.toast.get(),
               RectF(xL + 14.0f * s, cy - 8.5f * s, 100.0f * s, 18.0f * s),
               Ca(255, 255, 255, 255, k), StringAlignmentNear);
    DrawBolt(g, xR - 22.0f * s, cy, boltScale * s, k);
}

static void DrawFocusToast(Graphics& g, float xL, float xR, float H, float s, float k) {
    float cy = H / 2.0f;
    double el = g_focusStart ? (double)(GetTickCount64() - g_focusStart) / 1000.0 : 10.0;
    float pop = 0.35f + 0.65f * PopCurve((float)(el - 0.04) / 0.45f);
    Color moon = g_focusOn ? Ca(255, 175, 130, 255, k) : Ca(255, 150, 150, 158, k);
    {
        GraphicsState st = g.Save();
        g.TranslateTransform(xL + 22.0f * s, cy);
        g.ScaleTransform(pop, pop);
        SolidBrush mb(moon);
        g.FillEllipse(&mb, -7.5f * s, -7.5f * s, 15.0f * s, 15.0f * s);
        SolidBrush cut(Ca(255, 0, 0, 0, k));
        g.FillEllipse(&cut, -3.0f * s, -10.0f * s, 13.0f * s, 13.0f * s);
        g.Restore(st);
    }
    const wchar_t* label = UseVietnamese() ? L"Tập trung" : L"Focus";
    DrawTextAt(g, label, g_fonts.toast.get(),
               RectF(xL + 40.0f * s, cy - 8.5f * s, 110.0f * s, 18.0f * s),
               Ca(255, 255, 255, 255, k));

    float w = 34.0f * s, h = 18.0f * s;
    float x = xR - 16.0f * s - w, y = cy - h / 2;
    float t = SmoothStep01((float)(el / 0.35));
    float posK = g_focusOn ? t : 1.0f - t;
    int cr = (int)(86 + (175 - 86) * posK), cg = (int)(86 + (130 - 86) * posK),
        cb = (int)(92 + (255 - 92) * posK);
    FillRound(g, RectF(x, y, w, h), h / 2, Ca(255, cr, cg, cb, k));
    float d = 14.0f * s;
    SolidBrush knob(Ca(255, 255, 255, 255, k));
    g.FillEllipse(&knob, x + 2.0f * s + posK * (w - 4.0f * s - d), y + (h - d) / 2, d, d);
}

static void DrawSingleHud(Graphics& g, float xL, float xR, float H, float s, float k,
                          bool isVol, const HudBarState& st) {
    float cy = H / 2.0f;
    float ix = xL + 22.0f * s;

    DrawSpeakerIcon(g, ix - 2.0f * s, cy, 0.85f * s, Ca(255, 255, 255, 255, k),
                    st.value > 0.5f ? 2 : 1, st.muted);

    float pctW = 28.0f * s;
    float barX = xL + 42.0f * s;
    float barEnd = xR - 14.0f * s - pctW - 6.0f * s;
    float barW = std::max(34.0f * s, barEnd - barX);
    float barH = 5.0f * s;

    if (isVol) g_hudVolBar = RectF(barX, 0.0f, barW, H);
    FillRound(g, RectF(barX, cy - barH / 2.0f, barW, barH), barH / 2.0f,
              Ca(255, 255, 255, 255, k * 0.22f));
    float fillRatio = st.muted ? 0.0f : std::clamp(st.animValue, 0.0f, 1.0f);
    if (fillRatio > 0.005f) {
        float fillW = std::max(barH, barW * fillRatio);
        unsigned rgb = g_settings.volBarRgb;
        Color fc = Ca(255, (int)((rgb >> 16) & 0xFF), (int)((rgb >> 8) & 0xFF), (int)(rgb & 0xFF), k);
        FillRound(g, RectF(barX, cy - barH / 2.0f, fillW, barH), barH / 2.0f, fc);
    }

    DrawRollNumber(g, xR - 14.0f * s, cy, s, k,
                   st.muted ? 0.0f : std::clamp(st.animValue, 0.0f, 1.0f) * 100.0f, false);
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
        groupE[grp] = EaseOutCubic(reveal * 1.6f - 0.16f * (float)std::abs(grp - 2));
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
        float sc = 0.80f + 0.20f * PopCurve(e);  // entrance only: hovering never changes the size
        float mx = r.X + r.Width / 2;
        float my = r.Y + r.Height / 2 + (1.0f - e) * 7.0f * s;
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

// After a drop on a layout the window glides to its place instead of jumping.
static HWND g_swaWnd = nullptr;
static RECT g_swaFrom = {}, g_swaTo = {};
static ULONGLONG g_swaT0 = 0;
static bool g_swaOn = false;

static void PlaceWindowRect(HWND w, RECT to, bool animate) {
    RECT outer, visible;
    if (GetWindowRect(w, &outer) &&
        SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &visible,
                                        sizeof(visible)))) {
        to.left -= std::max(0L, visible.left - outer.left);
        to.top -= std::max(0L, visible.top - outer.top);
        to.right += std::max(0L, outer.right - visible.right);
        to.bottom += std::max(0L, outer.bottom - visible.bottom);
    }
    if (animate && g_settings.snapWindowAnimMs > 0 && !IsZoomed(w) && GetWindowRect(w, &g_swaFrom) &&
        (g_swaFrom.left != to.left || g_swaFrom.top != to.top || g_swaFrom.right != to.right ||
         g_swaFrom.bottom != to.bottom)) {
        g_swaWnd = w;
        g_swaTo = to;
        g_swaT0 = GetTickCount64();
        g_swaOn = true;
        return;
    }
    if (!SetWindowPos(w, nullptr, to.left, to.top, to.right - to.left, to.bottom - to.top,
                      SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS)) {
        Wh_Log(L"Snap failed (%u). Admin windows can't be moved.", (unsigned)GetLastError());
    }
}

// One frame of the glide (ease-out, no overshoot so the window never leaves the screen).
static void StepSnapWindow(ULONGLONG now) {
    if (!g_swaOn) return;
    if (!g_swaWnd || !IsWindow(g_swaWnd) || g_settings.snapWindowAnimMs <= 0) {
        g_swaOn = false;
        return;
    }
    double t = (double)(now - g_swaT0) / (double)g_settings.snapWindowAnimMs;
    bool done = t >= 1.0;
    t = std::clamp(t, 0.0, 1.0);
    double e = 1.0 - std::pow(1.0 - t, 4.0);
    auto lerp = [&](LONG a, LONG b) { return a + (LONG)std::lround((double)(b - a) * e); };
    RECT r;
    if (done) {
        r = g_swaTo;
        g_swaOn = false;
    } else {
        r.left = lerp(g_swaFrom.left, g_swaTo.left);
        r.top = lerp(g_swaFrom.top, g_swaTo.top);
        r.right = lerp(g_swaFrom.right, g_swaTo.right);
        r.bottom = lerp(g_swaFrom.bottom, g_swaTo.bottom);
    }
    SetWindowPos(g_swaWnd, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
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
    bool wasZoomed = IsZoomed(w) != FALSE;
    if (wasZoomed) ShowWindowAsync(w, SW_RESTORE);

    RECT wa = mi.rcWork;
    LONG workW = wa.right - wa.left;
    LONG workH = wa.bottom - wa.top;
    RECT to;
    to.left = wa.left + workW * z.col / z.cols;
    to.right = wa.left + workW * (z.col + 1) / z.cols;
    to.top = wa.top + workH * z.row / z.rows;
    to.bottom = wa.top + workH * (z.row + 1) / z.rows;
    PlaceWindowRect(w, to, !wasZoomed);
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
    float smallW = std::max(std::max(PanelW0(), NW) * PS(), SW * ss);
    if (g_lyricsOn) {
        smallW = std::max(smallW, (float)std::max(g_settings.lyricsWidth, g_settings.lyricsMaxWidth) * s + 16.0f * s);
    }
    float smallH = std::max(EH * PS(), std::max(g_settings.height * s, SH * ss));
    bool big = g_tab != 0 || g_curW > smallW * 1.08 || g_curH > smallH * 1.08;
    float maxW = big ? std::max(std::max(CW, VW) * PS(), smallW) : smallW;
    float maxH = big ? std::max(CH * PS(), smallH) : smallH;
    float shmS = g_settings.shadowStrength > 0 ? g_settings.shadowSize * 1.4f : 0.0f;
    float shmG = g_settings.openGlow > 0 ? g_settings.openGlowSize * 1.95f : 0.0f;
    float shm = std::ceil(std::max(shmS, shmG) * s);
    int WW = (int)std::ceil(maxW * 1.04f + 2 * F + 2 * shm);
    int WH = (int)std::ceil(maxH * 1.04f + 1 + shm);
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
        float pr = (float)std::clamp((g_curH - H0) / (36.0f * s), 0.0, 1.0);
        float R = baseR + (28 * sp - baseR) * std::max(p, pr);
        float snapMix = (float)std::clamp(g_aSnap, 0.0, 1.0);
        R += (12 * ss - R) * snapMix;
        R = std::min(R, std::min(W / 2, H));
        float openK = (g_notifOn || g_snapOn || g_aNotif > 0.05 || g_aSnap > 0.05)
                          ? 0.0f
                          : (float)std::clamp((g_curH - H0) / (24.0f * s), 0.0, 1.0);
        float Fl = std::min(F, H);  // the top flare stays when the notch is open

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

        if (g_settings.openGlow > 0 && openK > 0.01f) {
            // The notch leaves a faint blurred glow below it while it is open.
            const int layers = 10;
            float sz = g_settings.openGlowSize * s;
            int a = (int)(255.0f * g_settings.openGlow / 100.0f * 0.12f * openK);
            for (int i = layers; i >= 1; i--) {
                Pen gp(Color((BYTE)std::clamp(a, 0, 255), 0, 0, 0), sz * 2.0f * i / layers);
                gp.SetLineJoin(LineJoinRound);
                GraphicsState gst = g.Save();
                g.TranslateTransform(0.0f, sz * 0.55f);
                g.DrawPath(&gp, &path);
                g.Restore(gst);
            }
        }
        if (g_settings.shadowStrength > 0) {
            // A soft shadow: several widening, faint outlines drawn a little below the shape.
            const int layers = 8;
            float sz = g_settings.shadowSize * s;
            int a = (int)(255.0f * g_settings.shadowStrength / 100.0f * 0.16f);
            for (int i = layers; i >= 1; i--) {
                Pen sp2(Color((BYTE)std::clamp(a, 0, 255), 0, 0, 0), sz * 2.0f * i / layers);
                sp2.SetLineJoin(LineJoinRound);
                GraphicsState sst = g.Save();
                g.TranslateTransform(0.0f, sz * 0.35f);
                g.DrawPath(&sp2, &path);
                g.Restore(sst);
            }
        }
        SolidBrush body(Color((BYTE)g_settings.opacity, (BYTE)(30 * snapMix),
                              (BYTE)(32 * snapMix), (BYTE)(35 * snapMix)));
        g.FillPath(&body, &path);
        g.FillRectangle(&body, xL - Fl * 0.6f, -1.0f, W + Fl * 1.2f, 2.0f);

        g.SetClip(&path, CombineModeReplace);

        float aNotif = (float)g_aNotif;
        float aCopy = (float)g_aCopy;
        float aCharge = (float)g_aCharge;
        float aFocus = (float)g_aFocus;
        float aLyr = (float)g_aLyr;
        float aVol = (float)g_hudVol.alpha;

        float m = 0.0f;
        if (g_panelShown) {
            float base = H0 + 4 * s;
            float full = (!g_expanded && g_tab != 0) ? PageHeight(g_tab) * sp * PG(g_tab) : EH * sp;
            m = (float)std::clamp((g_curH - base) / std::max(1.0f, full - base), 0.0, 1.0);
        }
        auto ramp = [](float v, float from, float to) {
            float u = std::clamp((v - from) / (to - from), 0.0f, 1.0f);
            return u * u * (3.0f - 2.0f * u);
        };
        const bool closingPanel = g_panelShown && !g_expanded;
        float aText = closingPanel ? ramp(m, 0.45f, 0.95f) : ramp(m, 0.30f, 0.90f);
        // The header fades in a little after the tab icons, on the same clock.
        float aTop = EaseOutQuad(HdrProgress(0.14f, 0.20f));
        float cam = (float)g_camMix;
        float home = 1.0f - cam;

        float sideOverlay = std::max({aCopy, aCharge, aFocus, aVol});
        float aColl = std::max(0.0f,
                               1.0f - ramp(m, 0.0f, 0.4f) - aNotif * 2.0f - sideOverlay * 1.6f -
                                   (float)g_aSnap * 2.0f);
        if ((g_ui.active || g_aMic > 0.01 || g_aCam > 0.01) && aColl > 0.01f) {
            DrawCollapsed(g, xL, xR, H, s, aColl, !g_panelShown || g_tab != 0);
        }
        if (aLyr > 0.01f && !g_panelShown && aColl > 0.01f) {
            DrawLyricsCollapsed(g, xL, xR, H, s, aLyr * aColl);
        }

        if (!g_panelShown) {
            if (aCopy > 0.01f) {
                DrawCopyToast(g, xL, xR, H, s, aCopy);
            } else if (aCharge > 0.01f) {
                DrawChargeToast(g, xL, xR, H, s, aCharge);
            } else if (aFocus > 0.01f) {
                DrawFocusToast(g, xL, xR, H, s, aFocus);
            } else if (aVol > 0.01f) {
                // The content follows the growing edges, so the icon and the
                // percentage slide out from the middle to the left and right.
                float H1 = g_settings.height * s;
                DrawSingleHud(g, xL, xR, H1, s, aVol, true, g_hudVol);
            }
        }

        if (g_panelShown) {
            auto mix = [m](float a, float b) { return a + (b - a) * m; };
            float small = (g_settings.height - 12.0f) * s;
            float smallY = (std::min(H, H0 + 4 * s) - small) / 2;
            float artPop = 0.9f + 0.1f * SmoothStep01((float)g_trackT);
            float sideFull = mix(small, 46.0f * sp);
            float side = sideFull * (1.0f - (1.0f - artPop) * m);
            float artOff = (sideFull - side) / 2;
            RectF art(xL + mix(10.0f * s, 18.0f * sp) + artOff, mix(smallY, 23.0f * sp) + artOff,
                      side, side);
            if (home > 0.01f) DrawHalo(g, art, aText * home);
            if (home > 0.01f && (aTop > 0.01f || aText > 0.01f)) {
                float cs = 0.93f + 0.07f * ramp(m, 0.25f, 0.9f);
                GraphicsState es = g.Save();
                g.TranslateTransform(cx, 0.0f);
                g.ScaleTransform(cs, cs);
                g.TranslateTransform(-cx, 0.0f);
                DrawExpanded(g, cx - (float)g_pw0 * sp / 2, xL, xR, sp, aText * home, 0.0f, 0.0f);
                g.Restore(es);
            }
            float aArt = (g_ui.active ? 1.0f : aText) * home;
            if (aArt > 0.01f) DrawArt(g, art, mix(5.0f * s, 11.0f * sp), aArt);
            float aCam = cam * (closingPanel ? ramp(m, 0.50f, 0.92f) : ramp(m, 0.05f, 0.75f));
            if (g_tab != 0) g_lastPage = g_tab;
            if (aCam > 0.01f) {
                // The header keeps its size; the page body is drawn smaller, scaled
                // about the top centre. Mouse positions are mapped back in ToPage().
                float f = PG(g_lastPage);
                float pageL = cx - PageWidth(g_lastPage) * sp / 2;
                float xLv = cx + (xL - cx) / f, xRv = cx + (xR - cx) / f, Hv = H / f;
                GraphicsState pageState = g.Save();
                g.TranslateTransform(cx, 0.0f);
                g.ScaleTransform(f, f);
                g.TranslateTransform(-cx, 0.0f);
                if (g_lastPage == 1) DrawCameraPage(g, xLv, xRv, Hv, sp, aCam);
                else if (g_lastPage == 2) DrawCalendarPage(g, pageL, sp, aCam);
                else DrawVolumePage(g, pageL, sp, aCam);
                g.Restore(pageState);
            }
            DrawPageDots(g, cx, H, sp, ramp(m, 0.6f, 1.0f));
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
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(hm, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    float scale = dpiX / 96.0f;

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
        bool wasHidden = g_hidden;
        if (g_hidden) {
            g_hidden = false;
            g_dirty = true;
        }
        // Re-asserting the z-order can cost a frame, so skip it while animating.
        if (wasHidden || !g_vsync || !IsWindowVisible(hwnd)) {
            SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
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

static void ReleaseMeter() {
    if (g_meter) {
        g_meter->Release();
        g_meter = nullptr;
    }
}

// Reads the peak level of whatever the default speakers are playing.
// Returns true while the bars are still changing.
static bool UpdateMeter(bool wanted, ULONGLONG now, double dt) {
    if (!wanted) {
        ReleaseMeter();
        bool any = false;
        for (int i = 0; i < 5; i++) {
            if (g_level[i] != 0 || g_hist[i] != 0) any = true;
            g_level[i] = g_hist[i] = 0;
        }
        return any;
    }
    if (!g_meter || now - g_meterMade > 3000) {  // the default device can change
        ReleaseMeter();
        g_meterMade = now;
        IMMDeviceEnumerator* en = nullptr;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
                                       __uuidof(IMMDeviceEnumerator), (void**)&en))) {
            IMMDevice* dev = nullptr;
            if (SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev))) {
                dev->Activate(kIidAudioMeter, CLSCTX_INPROC_SERVER, nullptr,
                              (void**)&g_meter);
                dev->Release();
            }
            en->Release();
        }
    }

    float peak = 0;
    if (g_meter) g_meter->GetPeakValue(&peak);
    // Normalise against a slowly falling maximum, so the bars use their full
    // height at any system volume.
    // The reference never drops below a floor, so a quiet passage stays small and only
    // genuinely loud peaks reach full height.
    float floorRef = 0.5f * 100.0f / (float)g_settings.barSensitivity;
    g_peakRef = std::max(std::max(peak, floorRef), g_peakRef * (float)std::exp(-dt * 0.12));
    float v = peak <= 0.002f ? 0.0f
                             : 0.92f * std::pow(std::clamp(peak / g_peakRef, 0.0f, 1.0f), 1.1f);
    g_histMax = std::max(g_histMax, v);

    // A new sample every 55 ms: the bars show the last five levels, oldest on the left.
    g_histClock += dt;
    if (g_histClock >= 0.055) {
        g_histClock = std::fmod(g_histClock, 0.055);
        for (int i = 0; i < 4; i++) g_hist[i] = g_hist[i + 1];
        g_hist[4] = g_histMax;
        g_histMax = 0;
    }

    bool changed = false;
    for (int i = 0; i < 5; i++) {
        float old = g_level[i];
        float rate = g_hist[i] > old ? 38.0f : 9.0f;  // quick attack, slow release
        float next = old + (g_hist[i] - old) * (1.0f - (float)std::exp(-dt * rate));
        if (next < 0.004f && g_hist[i] == 0) next = 0;
        if (std::fabs(next - old) > 0.0004f) changed = true;
        g_level[i] = next;
    }
    return changed;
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
        const float omega = 26.0f;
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

// Focus (Do not disturb) state through the Windows notification facility. Returns -1 when
// it cannot be read, 0 for off and 1 for on.
static std::string Utf8(const std::wstring& w) {
    if (w.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string o(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), &o[0], n, nullptr, nullptr);
    return o;
}

static std::wstring FromUtf8(const std::string& b) {
    if (b.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, b.data(), (int)b.size(), nullptr, 0);
    std::wstring o(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, b.data(), (int)b.size(), &o[0], n);
    return o;
}

static std::wstring UrlEnc(const std::wstring& w) {
    static const char* hex = "0123456789ABCDEF";
    std::string u = Utf8(w);
    std::wstring o;
    for (unsigned char c : u) {
        bool plain = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                     c == '-' || c == '_' || c == '.' || c == '~';
        if (plain) {
            o += (wchar_t)c;
        } else {
            o += L'%';
            o += (wchar_t)hex[c >> 4];
            o += (wchar_t)hex[c & 15];
        }
    }
    return o;
}

static bool HttpGetLrclib(const std::wstring& path, std::string& out) {
    out.clear();
    bool ok = false;
    HINTERNET ses = WinHttpOpen(L"WinNotch11/2.4", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!ses) return false;
    WinHttpSetTimeouts(ses, 3000, 3000, 3000, 4000);
    HINTERNET con = WinHttpConnect(ses, L"lrclib.net", INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET req = con ? WinHttpOpenRequest(con, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER,
                                             WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE)
                        : nullptr;
    if (req && WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0,
                                  0, 0) &&
        WinHttpReceiveResponse(req, nullptr)) {
        DWORD status = 0, sz = sizeof(status);
        WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX);
        if (status == 200) {
            ok = true;
            for (;;) {
                DWORD avail = 0;
                if (!WinHttpQueryDataAvailable(req, &avail) || avail == 0) break;
                std::string chunk(avail, 0);
                DWORD got = 0;
                if (!WinHttpReadData(req, &chunk[0], avail, &got) || got == 0) break;
                out.append(chunk.data(), got);
                if (out.size() > 2000000) break;
            }
        }
    }
    if (req) WinHttpCloseHandle(req);
    if (con) WinHttpCloseHandle(con);
    WinHttpCloseHandle(ses);
    return ok;
}

// First non-empty "syncedLyrics" string in a lrclib answer (one object or a list).
static std::wstring ExtractSynced(const std::wstring& b) {
    const std::wstring tag = L"\"syncedLyrics\"";
    size_t pos = 0;
    while ((pos = b.find(tag, pos)) != std::wstring::npos) {
        pos += tag.size();
        while (pos < b.size() && (b[pos] == L' ' || b[pos] == L':')) pos++;
        if (pos < b.size() && b[pos] == L'"') {
            pos++;
            std::wstring o;
            while (pos < b.size() && b[pos] != L'"') {
                wchar_t c = b[pos++];
                if (c == L'\\' && pos < b.size()) {
                    wchar_t e = b[pos++];
                    if (e == L'n') o += L'\n';
                    else if (e == L't') o += L' ';
                    else if (e == L'r') {}
                    else if (e == L'u' && pos + 4 <= b.size()) {
                        o += (wchar_t)wcstoul(b.substr(pos, 4).c_str(), nullptr, 16);
                        pos += 4;
                    } else {
                        o += e;
                    }
                } else {
                    o += c;
                }
            }
            if (!o.empty()) return o;
        }
    }
    return std::wstring();
}

static void ParseLrc(const std::wstring& lrc, std::vector<LyricLine>& out) {
    size_t pos = 0;
    while (pos <= lrc.size()) {
        size_t e = lrc.find(L'\n', pos);
        std::wstring line = lrc.substr(pos, e == std::wstring::npos ? std::wstring::npos : e - pos);
        pos = e == std::wstring::npos ? lrc.size() + 1 : e + 1;
        std::vector<double> times;
        size_t i = 0;
        while (i < line.size() && line[i] == L'[') {
            size_t close = line.find(L']', i);
            if (close == std::wstring::npos) break;
            std::wstring tag = line.substr(i + 1, close - i - 1);
            size_t colon = tag.find(L':');
            if (colon == std::wstring::npos || tag.empty() || !iswdigit(tag[0])) {
                times.clear();  // a tag such as [ar:Name]
                i = line.size();
                break;
            }
            double mm = (double)wcstol(tag.c_str(), nullptr, 10);
            double ss = wcstod(tag.c_str() + colon + 1, nullptr);
            times.push_back(mm * 60.0 + ss);
            i = close + 1;
        }
        if (times.empty()) continue;
        std::wstring text = line.substr(i);
        while (!text.empty() && (text.back() == L'\r' || text.back() == L' ')) text.pop_back();
        size_t a = 0;
        while (a < text.size() && text[a] == L' ') a++;
        text = text.substr(a);
        for (double t : times) out.push_back({t, text});
    }
    std::stable_sort(out.begin(), out.end(),
                     [](const LyricLine& a, const LyricLine& b) { return a.t < b.t; });
}

// Among the results of a lrclib search, the synced lyrics whose duration is closest to the song
// (a different version of the song has shifted timing, which makes the lyrics run early or late).
static std::wstring PickSyncedByDuration(const std::wstring& body, int durSec) {
    std::wstring best;
    double bestDiff = 1e9;
    const std::wstring idTag = L"\"id\":";
    size_t pos = body.find(idTag);
    while (pos != std::wstring::npos) {
        size_t next = body.find(idTag, pos + idTag.size());
        std::wstring chunk = body.substr(pos, next == std::wstring::npos ? std::wstring::npos : next - pos);
        std::wstring lrc = ExtractSynced(chunk);
        if (!lrc.empty()) {
            double d = -1.0;
            size_t dp = chunk.find(L"\"duration\":");
            if (dp != std::wstring::npos) d = wcstod(chunk.c_str() + dp + 11, nullptr);
            double diff = (durSec > 0 && d > 0) ? std::fabs(d - durSec) : (durSec > 0 ? 50.0 : 0.0);
            if (diff < bestDiff) {
                bestDiff = diff;
                best = lrc;
            }
        }
        pos = next;
    }
    if (durSec > 0 && bestDiff > 6.0) return std::wstring();  // another version: better none than wrong
    return best;
}

static DWORD WINAPI LyricsThread(LPVOID) {
    std::wstring doneKey;
    HANDLE waits[2] = {g_stop, g_lyrWake};
    for (;;) {
        DWORD r = WaitForMultipleObjects(2, waits, FALSE, 1500);
        if (r == WAIT_OBJECT_0 || r == WAIT_FAILED) break;
        std::wstring title, artist, key;
        int dur = 0;
        bool on = false;
        {
            std::lock_guard<std::mutex> lk(g_lyrMtx);
            title = g_lyrWantTitle;
            artist = g_lyrWantArtist;
            key = g_lyrWantKey;
            dur = g_lyrWantDur;
            on = g_lyrWantOn;
        }
        if (!on || !g_settings.showLyrics || key.empty() || key == doneKey) continue;
        doneKey = key;
        auto data = std::make_shared<LyricsData>();
        data->key = key;
        std::wstring q = L"/api/get?artist_name=" + UrlEnc(artist) + L"&track_name=" + UrlEnc(title);
        if (dur > 0) q += L"&duration=" + std::to_wstring(dur);
        std::string body;
        std::wstring lrc;
        if (HttpGetLrclib(q, body)) lrc = ExtractSynced(FromUtf8(body));
        if (lrc.empty() && g_settings.showLyrics &&
            WaitForSingleObject(g_stop, 0) != WAIT_OBJECT_0) {
            std::wstring q2 = L"/api/search?q=" + UrlEnc(artist + L" " + title);
            if (HttpGetLrclib(q2, body)) lrc = PickSyncedByDuration(FromUtf8(body), dur);
        }
        ParseLrc(lrc, data->lines);
        {
            std::lock_guard<std::mutex> lk(g_lyrMtx);
            g_lyrData = data;
        }
        g_dirty = true;
    }
    return 0;
}

static int QueryFocusState() {
    typedef LONG(NTAPI * Fn)(const void* StateName, void* TypeId, const void* ExplicitScope,
                             PULONG ChangeStamp, PVOID Buffer, PULONG BufferSize);
    static Fn fn = (Fn)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryWnfStateData");
    if (!fn) return -1;
    struct {
        ULONG a, b;
    } name = {0xA3BF1C75u, 0x0D83063Eu};
    ULONG stamp = 0, buf[4] = {}, size = sizeof(buf);
    LONG st = fn(&name, nullptr, nullptr, &stamp, buf, &size);
    if (st < 0) return -1;
    return (size >= 4 && buf[0] != 0) ? 1 : 0;
}

static void Tick(HWND hwnd) {
    ULONGLONG now = GetTickCount64();
    static double lastTime = 0;
    static bool wasShown = false;
    double t = NowSeconds();
    double dt = lastTime ? t - lastTime : 1.0 / 60.0;
    lastTime = t;
    if (g_vsyncDt > 0.0) {  // frames are paced by the display: use its exact timing
        dt = g_vsyncDt;
        g_vsyncDt = 0.0;
    }
    dt = std::clamp(dt, 0.001, 0.05);

    if (now - g_lastEnv >= 500 || !g_lastEnv) {
        g_lastEnv = now;
        UpdateEnv(hwnd);
    }
    if (g_hidden) {
        std::lock_guard<std::mutex> lk(g_mtx);
        g_notifQueue.clear();
        g_frameMs = 200;
        g_vsync = false;
        return;
    }

    float s = g_scale;

    POINT pt;
    GetCursorPos(&pt);
    bool over = PointOver(pt) || g_dragging || g_volDrag >= 0 || g_hudDrag;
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
    StepSnapWindow(now);
    UpdateTopGuard();
    if (g_dragWnd) g_expanded = false;
    if (g_snapOn) {
        g_notifOn = false;
        g_copyStart = 0;
        g_chargeUntil = 0;
        g_hudVol.active = false;
    }

    if (g_hudVol.active && (g_hudDrag || over) && !g_expanded) {
        g_hudVol.until = std::max(g_hudVol.until, now + 900);  // stays while the cursor is on it
    }
    if (g_hudVol.active && now >= g_hudVol.until) {
        g_hudVol.active = false;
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

    {
        static ULONGLONG lastFocusPoll = 0;
        static bool focusInit = false;
        if (now - lastFocusPoll >= 500) {
            lastFocusPoll = now;
            int fs = QueryFocusState();
            if (fs >= 0) {
                bool on = fs != 0;
                if (!focusInit) {
                    focusInit = true;
                    g_focusOn = on;
                } else if (on != g_focusOn) {
                    g_focusOn = on;
                    if (g_settings.showFocusToast) g_focusStart = now;
                    g_dirty = true;
                }
            }
        }
    }

    {
        bool want = g_lyricsOn && g_ui.active && !g_ui.title.empty();
        int durSec = (int)std::lround(g_ui.dur);
        std::wstring key = want ? g_ui.title + L"\x1f" + g_ui.artist + L"\x1f" + std::to_wstring(durSec)
                                : std::wstring();
        if (key != g_lyrKeyUi) {
            g_lyrKeyUi = key;
            g_lyrIdx = -2;
            g_lyrText.clear();
            g_lyrPrev.clear();
            g_lyrT = 1.0;
            {
                std::lock_guard<std::mutex> lk(g_lyrMtx);
                g_lyrWantOn = want;
                g_lyrWantKey = key;
                g_lyrWantTitle = g_ui.title;
                g_lyrWantArtist = g_ui.artist;
                g_lyrWantDur = durSec;
            }
            if (g_lyrWake) SetEvent(g_lyrWake);
        }
        bool have = false;
        if (want) {
            std::shared_ptr<const LyricsData> d;
            {
                std::lock_guard<std::mutex> lk(g_lyrMtx);
                d = g_lyrData;
            }
            if (d && d->key == key && !d->lines.empty()) {
                have = true;
                g_lyrCur = d;
                double basePos = CurrentPos() + g_lyrOffsetMs / 1000.0;
                double lead = g_settings.lyricsLeadMs / 1000.0;
                double pos = basePos + lead;
                size_t lo = 0, hi = d->lines.size();
                while (lo < hi) {
                    size_t mid = (lo + hi) / 2;
                    if (d->lines[mid].t <= pos) lo = mid + 1;
                    else hi = mid;
                }
                int idx = (int)lo - 1;
                // A short previous line (fast singing) only gets a small lead, so quick songs
                // do not run ahead of the music.
                while (idx >= 1 && basePos < d->lines[idx].t &&
                       basePos + std::min(lead, 0.3 * (d->lines[idx].t - d->lines[idx - 1].t)) <
                           d->lines[idx].t) {
                    idx--;
                }
                if (idx != g_lyrIdx) {
                    g_lyrIdx = idx;
                    g_lyrPrev = g_lyrText;
                    g_lyrText = idx >= 0 ? d->lines[idx].text : std::wstring();
                    g_lyrT = 0.0;
                }
            }
        }
        g_lyrHave = have;
        if (!have) g_lyrCur.reset();
    }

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
    bool focusToastOn = g_settings.showFocusToast && g_focusStart &&
                        now - g_focusStart < 2400 && !g_expanded && !g_notifOn && !g_snapOn;
    bool volHudOn =
        g_settings.showVolumeHud && g_hudVol.active && !g_expanded && !g_notifOn && !g_snapOn;

    bool lyricWide = g_lyricsOn && g_lyrHave && g_ui.active && !g_expanded && !g_notifOn &&
                     !g_snapOn && !copyToastOn && !chargingToastOn && !focusToastOn && !volHudOn;

    double H0 = g_settings.height * s;
    double W0 = g_settings.width * s;
    double sp = PS();
    double ss = SS();
    bool musicWide = g_ui.active && (g_settings.showCollapsedArt || g_settings.showSoundBars);
    g_collW = W0 + (musicWide ? 2.0 * g_settings.musicExtraWidth * s : 0.0);
    double tw, th;
    if (g_snapOn) {
        tw = SW * ss;
        th = SH * ss;
    } else if (g_notifOn) {
        tw = NW * sp;
        th = NH * sp;
    } else if (g_expanded && g_tab != 0) {
        tw = PageWidth(g_tab) * sp * PG(g_tab);
        th = PageHeight(g_tab) * sp * PG(g_tab);
    } else if (g_expanded) {
        tw = PanelW0() * sp;
        th = EH * sp;
    } else if (copyToastOn) {
        tw = std::max(g_collW, 212.0 * s);
        th = H0;
    } else if (chargingToastOn) {
        tw = std::max(g_collW, 200.0 * s);
        th = H0;
    } else if (focusToastOn) {
        tw = std::max(g_collW, 236.0 * s);
        th = H0;
    } else if (volHudOn) {
        tw = std::max(g_collW, 242.0 * s);
        th = H0;
    } else if (lyricWide) {
        bool lift = g_over && !g_dragWnd;
        tw = std::max(g_collW, LyricWantedWidth((double)s)) + (lift ? 14.0 * s : 0.0);
        th = H0 + (lift ? 3.0 * s : 0.0);
    } else if (g_over && !g_dragWnd) {
        // The notch floats a little towards the cursor.
        tw = g_collW + 14.0 * s;
        th = H0 + 3.0 * s;
    } else {
        tw = g_collW;
        th = H0;
    }
    if (g_curW <= 0) {
        g_curW = g_collW;
        g_curH = H0;
    }

    bool anyHudOnly = volHudOn && !copyToastOn && !chargingToastOn && !focusToastOn;
    bool anySideToast = copyToastOn || chargingToastOn || focusToastOn || volHudOn;
    static bool closing = false;
    if (g_expanded || g_notifOn || anySideToast || g_snapOn) closing = false;
    else if (g_panelShown || g_aNotif > 0 || g_aSnap > 0) closing = true;
    double omega = 22.0 * 450.0 / (closing ? g_settings.closeAnimationMs : g_settings.animationMs);
    double zeta = 1.0;
    if (g_expanded && g_tab == 0 && !g_notifOn) zeta = 0.8;  // opens with a small overshoot
    if (g_snapOn) {
        omega = 24.0;
        zeta = 0.82;  // a soft little overshoot
    } else if (g_notifOn) {
        omega = 24.0;
        zeta = 0.8;
    } else if (!g_expanded && g_over && !closing && !anySideToast) {
        omega = 26.0;
        zeta = 0.62;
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

    g_curW = std::min(g_curW, std::max((double)std::max({CW, NW, VW}) * sp,
                                       (double)std::max(g_settings.lyricsWidth, g_settings.lyricsMaxWidth) * s + 16.0 * s) * 1.08);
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
    fade(g_aFocus, focusToastOn ? 1.0 : 0.0);
    fade(g_aLyr, lyricWide ? 1.0 : 0.0);
    if (StepHudBar(g_hudVol, volHudOn, dt)) fading = true;
    fade(g_aSnap, g_snapOn ? 1.0 : 0.0);
    fade(g_aMic, g_micInUse ? 1.0 : 0.0);
    fade(g_aCam, g_camInUse ? 1.0 : 0.0);
    {
        double goal = g_snapOn ? 1.0 : 0.0;
        if (g_snapReveal != goal) {
            if (g_snapOn) {
                // The tiles come out while the notch is still growing, never ahead of it.
                double full = SW * ss - g_collW;
                double grown = full > 1.0 ? std::clamp((g_curW - g_collW) / full, 0.0, 1.0) : 1.0;
                double cap = std::clamp((grown - 0.30) / 0.60, 0.0, 1.0);
                g_snapReveal = std::min(cap, std::min(1.0, g_snapReveal + dt / 0.45));
            } else {
                g_snapReveal = std::max(0.0, g_snapReveal - dt / 0.16);
            }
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

    bool hdrMoving = false;
    {
        if (g_expanded) {
            if (g_hdrSec < kHdrDur) {
                g_hdrSec = std::min(kHdrDur, g_hdrSec + dt);
                hdrMoving = true;
            }
        } else if (g_hdrSec > 0.0) {
            g_hdrSec = std::max(0.0, g_hdrSec - dt * 3.5);
            hdrMoving = true;
        }
        // The icons are laid out for the panel they belong to. When the page changes
        // (for example home -> camera) they glide to the new layout instead of jumping.
        double hw = (g_tab == 0 ? EW * sp : PageWidth(g_tab) * sp * PG(g_tab)) / 2.0;
        if (g_hdrSec <= 0.0 || g_hdrHalfW <= 0.0) {
            g_hdrHalfW = hw;
        } else if (std::fabs(hw - g_hdrHalfW) > 0.3) {
            g_hdrHalfW += (hw - g_hdrHalfW) * (1.0 - std::exp(-dt * 16.0));
            hdrMoving = true;
        } else {
            g_hdrHalfW = hw;
        }
    }
    bool btnMoving = false;
    {
        bool playing = g_ui.active && g_ui.playing;
        double pm = playing ? 1.0 : 0.0;
        std::wstring key = g_ui.title + L"\x1f" + g_ui.artist;
        if (key != g_trackKey) {
            bool first = g_trackKey.empty();
            g_trackKey = key;
            if (!first && g_panelShown) g_trackT = 0.0;
        }
        if (!g_panelShown) {
            g_playMorph = pm;
            g_eqMix = pm;
            g_trackT = 1.0;
            for (int i = 0; i < 3; i++) g_btnT[i] = 1.0;
        } else {
            for (int i = 0; i < 3; i++) {
                if (g_btnT[i] < 1.0) {
                    g_btnT[i] = std::min(1.0, g_btnT[i] + dt / 0.45);
                    btnMoving = true;
                }
            }
            if (g_playMorph != pm) {
                double stp = dt / 0.24;
                g_playMorph = pm > g_playMorph ? std::min(pm, g_playMorph + stp)
                                               : std::max(pm, g_playMorph - stp);
                btnMoving = true;
            }
            if (g_eqMix != pm) {
                double stp = dt / 0.3;
                g_eqMix = pm > g_eqMix ? std::min(pm, g_eqMix + stp) : std::max(pm, g_eqMix - stp);
                btnMoving = true;
            }
            if (g_trackT < 1.0) {
                g_trackT = std::min(1.0, g_trackT + dt / 0.5);
                btnMoving = true;
            }
        }
    }
    bool lyrMoving = false;
    if (g_lyrHave) {
        double target = (double)std::max(0, g_lyrIdx);
        double diff = target - g_lyrScroll;
        if (std::fabs(diff) > 6.0) g_lyrScroll = target;
        else g_lyrScroll += diff * (1.0 - std::exp(-dt * 7.5));
        if (std::fabs(target - g_lyrScroll) > 0.002) lyrMoving = true;
    }
    {
        double want = (double)PanelW0();
        if (std::fabs(want - g_pw0) > 0.05) {
            g_pw0 += (want - g_pw0) * (1.0 - std::exp(-dt * 14.0));
            lyrMoving = true;
        } else {
            g_pw0 = want;
        }
    }
    if (g_lyrT < 1.0) {
        g_lyrT = std::min(1.0, g_lyrT + dt / 0.4);
        lyrMoving = true;
    }
    if (g_lyrMarquee && g_lyrHave && g_ui.playing && !g_panelShown && g_aLyr > 0.01) lyrMoving = true;
    bool animating = moving || fading || barMoving || hdrMoving || btnMoving || lyrMoving;
    if (wasShown != g_panelShown) {
        wasShown = g_panelShown;
        g_dirty = true;
    }
    bool barsWanted = g_ui.active && g_settings.showSoundBars && !g_panelShown && !g_notifOn &&
                      !g_snapOn && g_aSnap < 0.05;
    if (g_ui.active && g_ui.playing && g_panelShown && g_tab == 0 && !g_notifOn &&
        g_settings.showPanelDots) {
        barsWanted = true;
    }
    bool bars = UpdateMeter(barsWanted, now, dt);
    if (animating || bars || g_notifOn || anySideToast || g_dirty) {
        Render();
    }

    g_vsync = animating || g_dragging || g_volDrag >= 0 || anySideToast || g_snapOn;
    g_frameMs = (animating || g_notifOn || g_dragging || g_volDrag >= 0 || anySideToast ||
                 g_snapOn || g_snapApplyAt || g_swaOn)
                    ? 1000.0 / 60.0
                : g_dragWnd                                 ? 33.0
                : bars                                      ? 1000.0 / 60.0
                : g_camWanted                               ? 33.0
                : (g_lyrHave && g_ui.playing) || over || g_expanded || g_copyStart ||
                        g_chargeUntil || g_focusStart + 2400 > now
                    ? 40.0
                    : 100.0;
}

static void UpdateDrag(float x) {
    g_dragRatio = std::clamp((x - g_seekHit.X) / std::max(1.0f, g_seekHit.Width), 0.0f, 1.0f);
    g_dirty = true;
}

static bool PanelReady() {
    return g_expanded && !g_notifOn && g_curW > PageWidth(g_tab) * PS() * (g_tab != 0 ? PG(g_tab) : 1.0f) * 0.85;
}

// Page bodies are drawn scaled about the top centre; map a window position back.
static void ToPage(float& x, float& y) {
    if (g_tab == 0) return;
    float f = PG(g_tab), cx = g_winW / 2.0f;
    x = cx + (x - cx) / f;
    y = y / f;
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
    float unusedY = 0;
    ToPage(x, unusedY);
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

static void SetHudVolumeFromX(float x) {
    if (g_hudVolBar.Width < 1.0f) return;
    float v = std::clamp((x - g_hudVolBar.X) / g_hudVolBar.Width, 0.0f, 1.0f);
    ULONGLONG now = GetTickCount64();
    g_hudVol.value = v;
    g_hudVol.muted = false;
    g_hudVol.until = now + (ULONGLONG)g_settings.hudDurationMs;
    g_hudUserUntil = now + 600;
    SendAudio(0, L"out", v);
    g_dirty = true;
}

static void HandleMouseDown(HWND hwnd, float x, float y) {
    if (!g_expanded && !g_notifOn && g_hudVol.active && g_hudVol.alpha > 0.5 &&
        g_hudVolBar.Width > 1.0f && x >= g_hudVolBar.X - 10 * g_scale &&
        x <= g_hudVolBar.GetRight() + 10 * g_scale) {
        g_hudDrag = true;
        SetCapture(hwnd);
        SetHudVolumeFromX(x);
        return;
    }
    if (PanelReady() && g_tab == 3) {
        float px = x, py = y;
        ToPage(px, py);
        for (int i = 0; i < 2 + kMaxApps; i++) {
            if (g_volTrack[i].Contains(px, py) && VolumeRow(i)) {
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
        float px = x, py = y;
        ToPage(px, py);
        for (int i = 0; i < 2 + kMaxApps; i++) {
            AudioRow* row = VolumeRow(i);
            if (!row) continue;
            if (g_volMute[i].Contains(px, py)) {
                SendAudio(1, row->key, row->mute ? 0.0f : 1.0f);
                row->mute = !row->mute;
            } else if (g_volBox[i].Contains(px, py)) {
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
        float px = x, py = y;
        ToPage(px, py);
        if (g_camRect.Contains(px, py)) {
            if (g_camWanted) StopCamera();
            else StartCamera();
        }
    } else if (g_panelShown && g_tab == 0) {
        if (g_btn[0].Contains(x, y)) {
            SendMediaKey(VK_MEDIA_PREV_TRACK);
            g_btnT[0] = 0.0;
            SetEvent(g_wake);
            g_dirty = true;
        } else if (g_btn[1].Contains(x, y)) {
            SendMediaKey(VK_MEDIA_PLAY_PAUSE);
            g_btnT[1] = 0.0;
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
            g_btnT[2] = 0.0;
            SetEvent(g_wake);
            g_dirty = true;
        }
    }
}

// Scroll wheel: move to the next / previous page in the configured order.
static void SwitchTab(int dir) {
    unsigned packed = g_tabOrderPacked.load();
    int list[4];
    int n = 0, cur = -1;
    for (int i = 0; i < 4; i++) {
        int tab = (int)((packed >> (4 * i)) & 0xF);
        if (!TabEnabled(tab)) continue;
        if (tab == g_tab) cur = n;
        list[n++] = tab;
    }
    if (n < 2) return;
    if (cur < 0) cur = 0;
    int next = list[(cur + dir + n) % n];
    if (next == g_tab) return;
    g_tab = next;
    if (next != 1) StopCamera();
    g_graceUntil = GetTickCount64() + 2000;
    g_dirty = true;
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
        case WM_VOLUME_CHANGED:
            CheckVolume();
            return 0;
        case WM_AUDIO_DEVICE_CHANGED:
            WatchDefaultEndpoint();
            CheckVolume();
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                SetCursor(LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
            break;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_RBUTTONUP: {
            POINT pt;
            GetCursorPos(&pt);
            if (!PointOver(pt)) return 0;
            bool vi = UseVietnamese();
            HMENU menu = CreatePopupMenu();
            UINT lyricsFlags = MF_STRING | (g_lyricsOn ? MF_CHECKED : MF_UNCHECKED) |
                               (g_settings.showLyrics ? 0 : MF_GRAYED);
            AppendMenuW(menu, lyricsFlags, 1,
                        vi ? L"Hiện lời bài hát trên notch" : L"Show lyrics on the notch");
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            WCHAR info[96];
            swprintf(info, 96, vi ? L"Lệch thời gian lời: %+d ms" : L"Lyrics timing: %+d ms",
                     g_lyrOffsetMs);
            AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, info);
            AppendMenuW(menu, MF_STRING, 3, vi ? L"Lời hiện muộn hơn 0,25 giây" : L"Show lyrics 0.25 s later");
            AppendMenuW(menu, MF_STRING, 4, vi ? L"Lời hiện sớm hơn 0,25 giây" : L"Show lyrics 0.25 s earlier");
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            AppendMenuW(menu, MF_STRING, 2, vi ? L"Mở cài đặt Windhawk" : L"Open Windhawk");
            SetForegroundWindow(hwnd);
            int cmd = (int)TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                          pt.x, pt.y + 6, 0, hwnd, nullptr);
            DestroyMenu(menu);
            PostMessageW(hwnd, WM_NULL, 0, 0);
            if (cmd == 1) {
                g_lyricsOn = !g_lyricsOn;  // until the mod restarts or settings change
                g_dirty = true;
            } else if (cmd == 2) {
                OpenWindhawk();
            } else if (cmd == 3 || cmd == 4) {
                g_lyrOffsetMs = std::clamp(g_lyrOffsetMs + (cmd == 3 ? -250 : 250), -10000, 10000);
                g_lyrIdx = -2;  // recompute the line at once
                g_dirty = true;
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (!g_expanded && !g_notifOn && g_hudVol.active && g_hudVol.alpha > 0.3) {
                float step = GET_WHEEL_DELTA_WPARAM(wp) > 0 ? 0.04f : -0.04f;
                float v = std::clamp(g_hudVol.value + step, 0.0f, 1.0f);
                ULONGLONG now = GetTickCount64();
                g_hudVol.value = v;
                g_hudVol.muted = false;
                g_hudVol.until = now + (ULONGLONG)g_settings.hudDurationMs;
                g_hudUserUntil = now + 600;
                SendAudio(0, L"out", v);
                g_dirty = true;
                return 0;
            }
            if (!g_expanded || g_notifOn || !g_panelShown || g_dragging || g_volDrag >= 0) return 0;
            static int accum = 0;
            accum += GET_WHEEL_DELTA_WPARAM(wp);
            while (accum >= WHEEL_DELTA) {
                accum -= WHEEL_DELTA;
                SwitchTab(-1);
            }
            while (accum <= -WHEEL_DELTA) {
                accum += WHEEL_DELTA;
                SwitchTab(1);
            }
            return 0;
        }
        case WM_LBUTTONDOWN:
            HandleMouseDown(hwnd, (float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
            return 0;
        case WM_MOUSEMOVE:
            if (g_hudDrag) SetHudVolumeFromX((float)(short)LOWORD(lp));
            if (g_dragging) UpdateDrag((float)(short)LOWORD(lp));
            if (g_volDrag >= 0) DragVolume((float)(short)LOWORD(lp));
            return 0;
        case WM_CAPTURECHANGED:
            g_hudDrag = false;
            g_dragging = false;
            g_volDrag = -1;
            g_dirty = true;
            return 0;
        case WM_LBUTTONUP:
            if (g_hudDrag) {
                g_hudDrag = false;
                ReleaseCapture();
                g_dirty = true;
            } else if (g_volDrag >= 0) {
                g_volDrag = -1;
                ReleaseCapture();
                g_dirty = true;
            } else if (g_dragging) FinishSeek((float)(short)LOWORD(lp));
            else HandleClick((float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
            return 0;
        case WM_REFRESH:
            g_lyricsOn = g_settings.showLyrics;
            g_lyrOffsetMs = g_settings.lyricsOffsetMs;
            g_lyrIdx = -2;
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


static void RunFrameLoop(HWND hwnd) {
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr,
                                          CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!timer) timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    if (!timer) {
        Wh_Log(L"Cannot create frame timer");
        DestroyWindow(hwnd);
        return;
    }

    LARGE_INTEGER qpcFreq = {};
    QueryPerformanceFrequency(&qpcFreq);
    LONGLONG lastVBlank = 0;
    double next = NowSeconds();
    for (;;) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message != WM_MOUSEMOVE) next = NowSeconds();  // update now
            if (msg.message == WM_QUIT) {
                CloseHandle(timer);
                return;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (g_vsync && IsWindow(hwnd)) {
            // Animating: draw one frame per display refresh. DwmFlush returns right
            // after the compositor has shown our frame, and the time between two
            // refreshes becomes the exact animation time step, so motion stays even
            // on 60, 120 or 144 Hz screens and when a frame is late.
            Tick(hwnd);
            double flushStart = NowSeconds();
            HRESULT hr = DwmFlush();
            DWM_TIMING_INFO ti = {};
            ti.cbSize = sizeof(ti);
            if (SUCCEEDED(hr) && SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &ti)) &&
                ti.qpcVBlank != 0 && qpcFreq.QuadPart > 0) {
                if (lastVBlank) {
                    double d = (double)((LONGLONG)ti.qpcVBlank - lastVBlank) /
                               (double)qpcFreq.QuadPart;
                    if (d > 0.002 && d < 0.1) g_vsyncDt = d;
                }
                lastVBlank = (LONGLONG)ti.qpcVBlank;
            } else {
                lastVBlank = 0;
            }
            // DwmFlush can return at once when the compositor is idle: never spin.
            if (FAILED(hr)) {
                Sleep(8);
            } else if (NowSeconds() - flushStart < 0.0015) {
                Sleep(2);
            }
            next = NowSeconds();
            continue;
        }
        lastVBlank = 0;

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
    // This process is windhawk.exe, so set up what Explorer used to provide.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    GdiplusStartupInput gsi;
    ULONG_PTR gdiToken = 0;
    if (GdiplusStartup(&gdiToken, &gsi, nullptr) != Ok) {
        if (SUCCEEDED(co)) CoUninitialize();
        return 0;
    }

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
                g_mediaThread = CreateThread(nullptr, 0, MediaThread, nullptr, 0, nullptr);
                g_notifThread = CreateThread(nullptr, 0, NotifThread, nullptr, 0, nullptr);
                g_camThread = CreateThread(nullptr, 0, CameraThread, nullptr, 0, nullptr);
                g_audioThread = CreateThread(nullptr, 0, AudioThread, nullptr, 0, nullptr);
                g_privThread = CreateThread(nullptr, 0, PrivacyThread, nullptr, 0, nullptr);
                g_lyrThread = CreateThread(nullptr, 0, LyricsThread, nullptr, 0, nullptr);
                UpdateEnv(hwnd);
                UpdateStats();
                Render();
                ShowWindow(hwnd, SW_SHOWNOACTIVATE);
                if (!AddClipboardFormatListener(hwnd)) Wh_Log(L"Clipboard listener failed");
                g_moveHook = SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND,
                                             nullptr, MoveSizeProc, 0, 0, WINEVENT_OUTOFCONTEXT);
                if (!g_moveHook) Wh_Log(L"Window move hook failed");
                StartVolumeWatch(hwnd);
                CheckVolume();
                RunFrameLoop(hwnd);
                StopVolumeWatch();
            }
            g_hwnd = nullptr;
        }
        UnregisterClassW(kClassName, hInst);
    }

    ReleaseMeter();
    if (g_stop) SetEvent(g_stop);
    // Join every thread without a timeout: none may run after the mod is unloaded.
    g_camWanted = false;
    for (HANDLE* t : {&g_mediaThread, &g_notifThread, &g_camThread, &g_audioThread,
                      &g_lyrThread, &g_privThread}) {
        if (*t) {
            WaitForSingleObject(*t, INFINITE);
            CloseHandle(*t);
            *t = nullptr;
        }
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
    if (SUCCEEDED(co)) CoUninitialize();
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L"WinNotch 11 starting");
    LoadSettings();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_camWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_audioWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_lyrWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_lyricsOn = g_settings.showLyrics;
    g_lyrOffsetMs = g_settings.lyricsOffsetMs;
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
    if (g_settings.testNotification) PushTestNotif();
    HWND hwnd = g_hwnd;
    if (hwnd) PostMessageW(hwnd, WM_REFRESH, 0, 0);
}


void WhTool_ModUninit() {
    Wh_Log(L"Uninit");
    if (g_stop) SetEvent(g_stop);
    HWND window = g_hwnd;
    if (window) PostMessageW(window, WM_CLOSE, 0, 0);
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, INFINITE);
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
    if (g_lyrWake) {
        CloseHandle(g_lyrWake);
        g_lyrWake = nullptr;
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
