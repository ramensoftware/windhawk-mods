// ==WindhawkMod==
// @id           better-volume-mixer
// @name         Better Volume Mixer
// @description  A customizable volume mixer for master and per-app volume, right from the system tray
// @version      1.7.1
// @author       0Allu
// @github       https://github.com/0Allu
// @homepage     https://github.com/0Allu/better-volume-mixer
// @donateUrl    https://ko-fi.com/0allu
// @include      windhawk.exe
// @compilerOptions -lole32 -lshell32 -lgdi32 -luser32 -ldwmapi -ladvapi32 -lmsimg32 -lgdiplus -ld2d1 -ldwrite -lshlwapi -lruntimeobject -loleaut32
// @license      MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Better Volume Mixer

A compact volume mixer for Windows 11. Change master volume, each app's volume
and the playback device from the system tray.

![Better Volume Mixer demo](https://raw.githubusercontent.com/0Allu/better-volume-mixer/main/assets/better-volume-mixer.png)

Click the speaker icon in the system tray to open or close the mixer. If it is
hidden, open the tray overflow menu and drag the icon onto the taskbar.

## Features

* Master and per-app volume controls
* Quick playback device switching, with an option to switch the communication
  device too
* Mute buttons and middle-click mute, or click an app's icon to mute it
* Optional alert sound when you change the volume
* Muted master-volume indicator in the mixer
* Tray icon that shows the master volume level
* Optionally show the volume percentage as the tray icon, with adjustable size
* Use your own .ico, .svg or image file as the tray icon, or a folder with one for each volume level
* Middle-click the tray icon to toggle master mute
* Scroll over the tray icon to change master volume
* Mouse-wheel volume adjustment
* Exact volume entry
* Keyboard controls
* Pin apps to the top of the mixer
* Right-click an app to copy its process name or hide it temporarily
* Open the classic Sound control panel from the tray menu
* Custom app names and default volumes
* Hide selected applications
* Full-name tooltips for shortened app and device names
* Compact mode
* Light, dark, and system themes
* Optional accent-colored background that matches the taskbar
* Windows 11 and Windows 10 visual styles
* Background transparency, blur, and animations
* Configurable apps per page

Temporary hides last until the mod restarts. To undo them sooner, right-click
the tray icon and choose **Restore temporarily hidden sources**. Hiding a source
does not mute it.

You can change most of the mixer's look and behavior in the mod settings.

Some features might not work while an elevated (administrator) program has the
focus.

## Custom tray icons

Set **Custom tray icon** to a single file to always show that icon, or to a
folder to change the icon with the volume. In a folder, name the files after the
levels they are for:

* `muted`
* `zero`: 0%
* `low`: 1 to 32%
* `medium`: 33 to 65%
* `high`: 66% and up

For example, `low.ico` or `low.svg`. You don't need all of them. If a level has
no icon, the closest one is used, and without `muted` the default mute icon
shows. Save the settings again after changing the files.

## Dismissal behavior

If the mixer closes prematurely over fullscreen applications, turn off
**Close when focus is lost** and enable **Close on outside click** and
**Close on app switch** in the mod settings. These independent options
allow dismissal without requiring successful initial foreground activation.
App-switch dismissal waits for the opening transition to settle. Native
context menus retain their normal dismissal behavior. Existing installations
may need to update their saved settings.

## Hide the Windows volume icon

To avoid having two volume icons, install
[Taskbar tray system icon tweaks](https://windhawk.net/mods/taskbar-tray-system-icon-tweaks)
and enable **Hide volume icon** in its settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- compactMode: false
  $name: Compact mode
  $description: Shorter rows and a narrower window, so more apps fit.
- theme: system
  $name: Theme
  $description: Follow the Windows theme or choose one.
  $options:
  - system: Follow Windows
  - dark: Dark
  - light: Light
- visualStyle: windows11
  $name: Visual style
  $description: Windows 11 has rounded corners and a round slider. Windows 10 has square corners, gray colors and a flat slider.
  $options:
  - windows11: Windows 11
  - windows10: Windows 10
- accentBackground: false
  $name: Accent color background
  $description: Match the taskbar's accent color when "Show accent color on Start and taskbar" is on in Windows. Otherwise the theme colors are used.
- backgroundOpacity: 85
  $name: Background opacity
  $description: 0 to 100 percent. Text and controls stay opaque.
- backgroundEffect: blur
  $name: Background effect
  $description: Used when opacity is below 100. Frosted glass keeps text readable over bright backgrounds; plain blur can wash it out.
  $options:
  - glass: Frosted glass
  - blur: Blur
  - none: No blur
- cornerRadius: auto
  $name: Window corners
  $description: For the mixer, its popups and highlights, in either visual style. "Match the visual style" is 8 px for Windows 11 and square for Windows 10.
  $options:
  - auto: Match the visual style
  - "0": Square
  - "4": Small (4 px)
  - "8": Windows 11 (8 px)
  - "12": Large (12 px)
  - "16": Larger (16 px)
- windowBorder: true
  $name: Window border
  $description: Show the thin outline Windows draws around the mixer.
- trayIcon: icon
  $name: Tray icon
  $description: Show a speaker icon, or the master volume as a number. The thin icon is loaded from Windows (SndVolSSO.dll) and has finer lines at 125% and 150% scaling.
  $options:
  - icon: Volume icon
  - thin: Thin volume icon
  - percent: Volume percentage
- trayNumberSize: 100
  $name: Tray percentage size
  $description: From 50 to 100 percent of the largest size that fits in the tray.
- customTrayIcon: ""
  $name: Custom tray icon
  $description: Full path to an .ico, .svg or image file, or to a folder with an icon for each volume level. Name those muted, zero, low, medium and high, like low.ico. Only the icon being shown is kept in memory. If it's blank or can't be read, the default icon shows.
- outputSwitchMode: playback
  $name: Output switching mode
  $description: Also make the chosen output the communication device, used for calls. Switching back doesn't restore the previous one.
  $options:
  - playback: Playback only
  - all: Playback and communication
- maxVisibleOutputs: "6"
  $name: Output list height
  $description: Outputs shown before the list scrolls, if they fit on screen.
  $options:
  - "3": "3"
  - "4": "4"
  - "5": "5"
  - "6": "6"
  - "7": "7"
  - "8": "8"
  - "9": "9"
  - "10": "10"
- volumeStep: 5
  $name: Mouse-wheel volume step
  $description: Percent per wheel step over a row or the tray icon, from 1 to 20.
- keyboardControls: false
  $name: Keyboard controls
  $description: Up/Down selects a row, Left/Right changes its volume, and M mutes it.
- exactVolumeEntry: false
  $name: Exact volume entry
  $description: Click a percentage to type a volume from 0 to 100.
- muteWithIcon: false
  $name: Click icons to mute
  $description: Click an app's icon to mute it, instead of using mute buttons.
- volumeSound: off
  $name: Volume change sound
  $description: Play the Windows alert sound after changing master volume or System sounds.
  $options:
  - off: Off
  - noWheel: Exclude mouse wheel
  - always: Always play
- animations: true
  $name: Enable animations
  $description: Animate opening, closing, hover effects and volume changes. Follows the Windows animation setting.
- closeWhenFocusIsLost: false
  $name: Close when focus is lost
  $description: Close when another window gets focus. Turn off if the mixer closes right away over fullscreen apps.
- closeOnOutsideClick: true
  $name: Close on outside click
  $description: Close when you click outside the mixer, even if it never got focus.
- closeOnAppSwitch: false
  $name: Close on app switch
  $description: Close when you switch apps, for example with Alt+Tab or Start.
- closeButton: true
  $name: Close button
  $description: Show the X button in the mixer's top corner.
- maxVisibleApps: "7"
  $name: Applications per page
  $description: App rows per page, limited by screen space. Master volume is not counted.
  $options:
  - "1": "1"
  - "2": "2"
  - "3": "3"
  - "4": "4"
  - "5": "5"
  - "6": "6"
  - "7": "7"
  - "8": "8"
  - "9": "9"
  - "10": "10"
  - "11": "11"
  - "12": "12"
  - "13": "13"
  - "14": "14"
  - "15": "15"
- moveNotifications: true
  $name: Move notifications out of the way
  $description: While the mixer is open, notifications that would cover it are moved aside.
- showAllSessions: false
  $name: Show all audio sessions
  $description: List every session on every device, including idle ones, instead of one row per app.
- customApps:
  - - app: ""
      $name: App name
      $description: Executable (e.g. Spotify.exe), full path, or the name shown in the mixer.
    - displayName: ""
      $name: Custom display name
      $description: Leave blank to keep the original name.
    - defaultVolume: -1
      $name: Default volume percentage
      $description: 0 to 100, or -1 to leave it unchanged. Set once for each new session, even with the mixer closed.
  $name: Custom app configuration
  $description: The first matching entry wins. Up to 256 entries.
- hiddenApps: [""]
  $name: Hidden applications
  $description: Executables, full paths, or names shown in the mixer. Up to 256 entries.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <dwmapi.h>
#include <propsys.h>
#include <objidl.h>
#include <gdiplus.h>
#include <d2d1.h>
#include <d2d1_3.h>
#include <dwrite.h>
#include <tlhelp32.h>
#include <dispatcherqueue.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// Some Windhawk/MinGW headers only forward-declare this Core Audio interface.
// Define the standard COM method table, in ABI order, when it is missing.
// Keep this at global scope so it completes the header's forward declaration.
#ifndef __IAudioMeterInformation_INTERFACE_DEFINED__
#define __IAudioMeterInformation_INTERFACE_DEFINED__
MIDL_INTERFACE("c02216f6-8c67-4b5b-9d00-d008e73e0064")
IAudioMeterInformation : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(
        UINT count, float* peaks) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* mask) = 0;
};
#ifdef __CRT_UUID_DECL
__CRT_UUID_DECL(IAudioMeterInformation, 0xc02216f6, 0x8c67, 0x4b5b,
                0x9d, 0x00, 0xd0, 0x08, 0xe7, 0x3e, 0x00, 0x64)
#endif
#endif

namespace {

constexpr PROPERTYKEY kDeviceFriendlyName = {
    {0xa45c254e, 0xdf1c, 0x4efd,
     {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
    14};
// PKEY_AudioEndpoint_FormFactor.
constexpr PROPERTYKEY kEndpointFormFactor = {
    {0x1da5d803, 0xd492, 0x4edd,
     {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}},
    0};

#ifndef NOTIFYICON_VERSION_4
#define NOTIFYICON_VERSION_4 4
#endif
#ifndef NIF_GUID
#define NIF_GUID 0x00000020
#endif
#ifndef NIF_SHOWTIP
#define NIF_SHOWTIP 0x00000080
#endif
#ifndef NIN_SELECT
#define NIN_SELECT (WM_USER + 0)
#endif
#ifndef NINF_KEY
#define NINF_KEY 0x1
#endif
#ifndef NIN_KEYSELECT
#define NIN_KEYSELECT (NIN_SELECT | NINF_KEY)
#endif

constexpr UINT WM_APP_TRAY = WM_APP + 1;
constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 2;
constexpr UINT WM_APP_SHOW_MIXER = WM_APP + 3;
constexpr UINT WM_APP_FINISH_VOLUME_ENTRY = WM_APP + 4;
constexpr UINT WM_APP_AUDIO_CHANGED = WM_APP + 5;
constexpr UINT WM_APP_MASTER_STATE_CHANGED = WM_APP + 6;
constexpr UINT WM_APP_DEFAULT_OUTPUT_CHANGED = WM_APP + 7;
constexpr UINT WM_APP_TRAY_WHEEL = WM_APP + 8;
constexpr UINT WM_APP_OUTSIDE_CLICK = WM_APP + 9;
constexpr UINT_PTR TIMER_METERS = 1;
constexpr UINT_PTR TIMER_REFRESH = 2;
constexpr UINT_PTR TIMER_CHECK_FOCUS = 3;
constexpr UINT_PTR TIMER_NAME_TOOLTIP = 4;
constexpr UINT_PTR TIMER_TRIM = 5;
constexpr UINT_PTR TIMER_TRAY_WATCH = 6;
constexpr UINT_PTR TIMER_VOLUME_INDICATOR = 7;
constexpr UINT_PTR TIMER_VOLUME_SOUND = 8;
constexpr UINT_PTR TIMER_FOREGROUND_SWITCH = 9;
constexpr UINT_PTR TIMER_OUTPUT_SCROLL = 10; // On the output list's window.
constexpr UINT FOREGROUND_SWITCH_INTERVAL = 100;
constexpr ULONGLONG FOREGROUND_OPEN_GRACE_MS = 350;
constexpr ULONGLONG FOREGROUND_TRAY_GRACE_MS = 350;
constexpr UINT VOLUME_INDICATOR_TIME = 1500;
constexpr UINT NAME_TOOLTIP_DELAY = 1000;
constexpr UINT TRAY_ICON_ID = 0x4D58;
// Generated once for this mod. Never regenerate it on startup or on updates.
constexpr GUID MIXER_TRAY_GUID = {
    0x6bb7d04a, 0xc78a, 0x4a7a,
    {0xac, 0x7a, 0x81, 0x7b, 0x68, 0x0f, 0xfd, 0x51}};

constexpr UINT MENU_OPEN = 1;
constexpr UINT MENU_REFRESH = 2;
constexpr UINT MENU_SOUND_SETTINGS = 3;
constexpr UINT MENU_WINDOWS_MIXER = 4;
constexpr UINT MENU_CLASSIC_SOUND = 5;
constexpr UINT MENU_RESTORE_HIDDEN = 6;
constexpr UINT MENU_SOURCE_COPY_PROCESS = 7;
constexpr UINT MENU_SOURCE_HIDE = 8;

constexpr int DRAG_NONE = -2;
constexpr int DRAG_MASTER = -1;

struct CustomApp {
    std::wstring app;
    std::wstring displayName;
    int defaultVolume = -1;
};

struct Settings {
    std::wstring theme = L"system";
    bool windows10Style = false;
    bool accentBackground = false;
    bool showAllSessions = false;
    bool compactMode = false;
    bool windowBorder = true;
    int cornerRadius = -1; // In pixels at 100% scaling; -1 follows the visual style.
    bool closeWhenFocusIsLost = false;
    bool closeOnOutsideClick = true;
    bool closeOnAppSwitch = false;
    bool closeButton = true;
    bool trayPercent = false;
    bool trayThinIcon = false;
    int trayNumberSize = 100;
    std::wstring customTrayIcon; // A cleaned-up path; empty for none.
    bool moveNotifications = true;
    bool animations = true;
    int backgroundOpacity = 85;
    std::wstring backgroundEffect = L"blur";
    int maxVisibleApps = 7;
    int volumeStep = 5;
    bool keyboardControls = false;
    bool exactVolumeEntry = false;
    bool muteWithIcon = false;
    bool volumeSound = false;
    bool volumeSoundOnWheel = false;
    bool switchCommunicationsOutput = false;
    int maxVisibleOutputs = 6;
    std::vector<CustomApp> customApps;
    std::vector<std::wstring> hiddenApps;
};

struct Theme {
    COLORREF background;
    COLORREF panel;
    COLORREF text;
    COLORREF secondaryText;
    COLORREF accent;
    COLORREF muted;
    COLORREF thumb;
    COLORREF sliderFill;
};

struct AppSession {
    DWORD processId = 0;
    std::wstring name;
    std::wstring executablePath;
    std::wstring pinKey;
    // Per-output pin keys saved before rows were merged across outputs.
    std::vector<std::wstring> legacyPinKeys;
    bool pinned = false;
    bool active = false;
    bool systemSounds = false;
    // Set while scanning: whether any session qualifies the row to be shown,
    // whether a hide rule matched, and which session named and leveled it.
    bool listed = false;
    bool hidden = false;
    int namePriority = -1;
    int levelPriority = -1;
    float volume = 1.0f;
    bool muted = false;
    HICON icon = nullptr;
    std::vector<ISimpleAudioVolume*> volumeControls;
    std::vector<IAudioMeterInformation*> meters;

    AppSession() = default;
    AppSession(const AppSession&) = delete;
    AppSession& operator=(const AppSession&) = delete;

    AppSession(AppSession&& other) noexcept {
        *this = std::move(other);
    }

    AppSession& operator=(AppSession&& other) noexcept {
        if (this != &other) {
            Reset();
            processId = other.processId;
            name = std::move(other.name);
            executablePath = std::move(other.executablePath);
            pinKey = std::move(other.pinKey);
            legacyPinKeys = std::move(other.legacyPinKeys);
            pinned = other.pinned;
            active = other.active;
            systemSounds = other.systemSounds;
            listed = other.listed;
            hidden = other.hidden;
            namePriority = other.namePriority;
            levelPriority = other.levelPriority;
            volume = other.volume;
            muted = other.muted;
            icon = other.icon;
            volumeControls = std::move(other.volumeControls);
            meters = std::move(other.meters);
            other.icon = nullptr;
            other.volumeControls.clear();
            other.meters.clear();
        }
        return *this;
    }

    ~AppSession() {
        Reset();
    }

    void Reset() {
        for (auto* control : volumeControls) {
            control->Release();
        }
        volumeControls.clear();
        for (auto* meter : meters) {
            meter->Release();
        }
        meters.clear();
        if (icon) {
            DestroyIcon(icon);
            icon = nullptr;
        }
    }
};

class EndpointVolumeNotification final : public IAudioEndpointVolumeCallback {
public:
    explicit EndpointVolumeNotification(HWND window) : m_window(window) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override {
        if (!object) return E_POINTER;
        *object = nullptr;
        if (iid != __uuidof(IUnknown) &&
            iid != __uuidof(IAudioEndpointVolumeCallback)) {
            return E_NOINTERFACE;
        }
        *object = static_cast<IAudioEndpointVolumeCallback*>(this);
        AddRef();
        return S_OK;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&m_references));
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG remaining = static_cast<ULONG>(InterlockedDecrement(&m_references));
        if (!remaining) delete this;
        return remaining;
    }

    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        HWND window = m_window.load();
        if (window) PostMessageW(window, WM_APP_MASTER_STATE_CHANGED, 0, 0);
        return S_OK;
    }

    void SetWindow(HWND window) { m_window.store(window); }

private:
    ~EndpointVolumeNotification() = default;
    LONG m_references = 1;
    std::atomic<HWND> m_window{nullptr};
};

Settings g_settings;
Theme g_theme;
bool g_lightTheme;

HANDLE g_thread;
HANDLE g_windowReadyEvent;
std::atomic<HWND> g_hWnd;
UINT g_taskbarCreatedMessage;

HICON g_trayIcon;
HICON g_customTrayIcon;          // The custom tray icon as loaded, or null.
std::wstring g_customTrayIconKey; // The path, size and level it was loaded for.
HICON g_masterIcon;
std::unordered_map<std::wstring, HICON> g_iconCache;
HFONT g_titleFont;
HFONT g_bodyFont;
HFONT g_smallFont;
HFONT g_symbolFont;
HFONT g_entryFont; // For the exact volume entry box, which Windows draws.
HFONT g_badgeFont; // The mute glyph on an app icon.
ULONG_PTR g_gdiplusToken;
Gdiplus::Font* g_titleTypography;
Gdiplus::Font* g_bodyTypography;
Gdiplus::Font* g_smallTypography;

// Scale of the thumb's accent dot in each pointer state, as used by the
// native Windows 11 slider.
constexpr float THUMB_DOT_REST = 0.86f;
constexpr float THUMB_DOT_HOVER = 1.167f;
constexpr float THUMB_DOT_PRESSED = 0.71f;

enum class ThumbState { Rest, Hover, Pressed };

struct RowVisual {
    float hover = 0.0f;
    float volume = 0.0f;
    float peak = 0.0f;
    float thumbDot = THUMB_DOT_REST;
    ThumbState thumbState = ThumbState::Rest;
    bool initialized = false;
};
std::unordered_map<std::wstring, RowVisual> g_rowVisuals;
bool g_motionEnabled;
bool g_closeHovered;
int g_hoverPageButton = -1;
float g_closeHoverAmount;
float g_frameSeconds = 0.016f;
// Animation times are AnimationClock() values, in microseconds.
ULONGLONG g_lastPaintTime;
ULONGLONG g_openTime;  // Start of the opening animation, while it runs.
ULONGLONG g_closeTime; // Start of the closing animation, while it runs.
bool g_openWarmup; // The first frame of the opening animation is still due.
bool g_closeQueued; // A close was asked for while the flyout was opening.
ULONGLONG g_frameRenderTime; // When the translucent frame was drawn; 0: none.
ULONGLONG g_pacedSince;
// The flyout opens and closes by sliding towards the taskbar edge its tray
// icon is on. Distances are in pixels, positions in screen coordinates.
RECT g_restRect{};     // Where the open flyout rests.
RECT g_slideClip{};    // The flyout is cut off outside this area as it slides.
int g_slideTravel;     // How far from its resting place a closed flyout is.
bool g_slideFromAbove; // The taskbar is above the flyout rather than below.
// Where the running animation set off from and what the last frame showed,
// so that an interrupted animation carries on from where the flyout is.
float g_slideStart;
float g_fadeStart = 1.0f;
float g_slideOffset;
float g_fadeOpacity = 1.0f;
int g_paintMatte = -1; // -1: opaque, 0/1: black/white alpha-recovery pass.
bool g_transparencyFailed;
bool g_cornerBackdropFailed; // The blur behind larger corners; see CornerBackdrop.
float g_masterPaintVolume;
bool g_masterPaintMuted;
bool g_frameAnimating;
bool g_frameHasAudio;
UINT g_paintTimerInterval;

IAudioEndpointVolume* g_endpointVolume;
EndpointVolumeNotification* g_endpointVolumeCallback;
bool g_masterIconMuted;
PCWSTR g_trayIconGlyph;    // The volume glyph the tray icon shows.
int g_trayIconPercent = -1; // The number it shows in percentage mode.
std::wstring g_trayTip;
PCWSTR g_symbolFace = L"Segoe MDL2 Assets"; // The icon font in use.
std::wstring g_endpointName;
PCWSTR g_endpointGlyph = L"\uE7F5"; // The default output's kind, as in the list.
// COM interfaces and icons must never be released by a process-exit destructor.
// Refresh clears the contents; the UI thread resets storage on controlled exit.
[[clang::no_destroy]] std::optional<std::vector<AppSession>> g_apps{std::in_place};
// Session instance IDs are unique across app instances. Do not remember PIDs:
// they can be reused, and one process can have sessions on multiple outputs.
std::unordered_set<std::wstring> g_activatedSessions;
std::unordered_set<std::wstring> g_liveSessions;
// Session instance IDs survive UI refreshes and distinguish restarted apps.
// Access is shared by the UI and Core Audio notification threads.
SRWLOCK g_defaultVolumeLock = SRWLOCK_INIT;
std::unordered_map<std::wstring, int> g_appliedDefaultVolumes;
std::unordered_set<std::wstring> g_liveDefaultSessions;

HANDLE g_audioNotificationThread;
HANDLE g_audioNotificationStopEvent;
HANDLE g_audioNotificationRebuildEvent;
HANDLE g_audioNotificationSessionEvent;
std::atomic<bool> g_audioUiRefreshPosted;

// Lifetime IMMNotificationClient used on the UI thread. It exists for the
// window's whole lifetime so default-output changes are always observed, even
// while the mixer is hidden. It posts WM_APP_DEFAULT_OUTPUT_CHANGED.
IMMDeviceEnumerator* g_uiDeviceEnumerator = nullptr;
class EndpointNotification;

int g_dpi = 96;
int g_scrollRow;
int g_availableAppRows = 15;
int g_hoverRow = DRAG_NONE;
bool g_hoverThumb; // The pointer is over the slider thumb of g_hoverRow.
bool g_hoverIcon;  // The pointer is over the icon of g_hoverRow, which mutes.
POINT g_pointer{}; // Last pointer position, in client coordinates.
int g_dragRow = DRAG_NONE;
bool g_mouseTracking;
bool g_audioAvailable;
bool g_trayVersion4;
bool g_trayUsesGuid = true;
bool g_showRequestPending;
bool g_closeRequestPending;
bool g_trayPressKnown;
bool g_trayPressWasVisible;
ULONGLONG g_trayPressTime; // UI thread; bounded tray-toggle suppression.
std::atomic<bool> g_trayWheelArmed; // Listening to the wheel over the tray icon.
int g_trayWheelRemainder;  // Wheel movement short of a whole step.
bool g_showingMixer;
bool g_outputMenuOpen;
bool g_sourceMenuOpen;
bool g_trayContextMenuOpen;
bool g_outputHovered;
bool g_pendingDefaultOutputChange;
std::unordered_set<std::wstring> g_temporarilyHiddenSources;
HWND g_nameTooltip;
std::wstring g_nameTooltipText;
RECT g_nameTooltipRect{};
bool g_nameTooltipClipped;
ULONGLONG g_nameTooltipSince;

void CancelNameTooltip(HWND window);

int g_selectedRow = DRAG_MASTER;
DWORD g_selectedProcessId;
std::wstring g_selectedPinKey;
HWND g_volumeEntry;
HWND g_volumeEdit;
int g_volumeEntryRow = DRAG_NONE;
ULONG_PTR g_volumeEntryGeneration;
constexpr PCWSTR VOLUME_ENTRY_CLASS = L"WindhawkBetterVolumeMixerEntry";
constexpr PCWSTR NAME_TOOLTIP_CLASS = L"WindhawkBetterVolumeMixerTooltip";
constexpr PCWSTR VOLUME_INDICATOR_CLASS = L"WindhawkBetterVolumeMixerIndicator";
constexpr PCWSTR OUTPUT_LIST_CLASS = L"WindhawkBetterVolumeMixerOutputs";
HWND g_volumeIndicator;

void SelectRow(int row) {
    g_selectedRow = row;
    g_selectedPinKey.clear();
    if (row >= 0 && row < static_cast<int>(g_apps->size())) {
        g_selectedProcessId = (*g_apps)[row].processId;
        g_selectedPinKey = (*g_apps)[row].pinKey;
    }
}

void RestoreSelectedRow() {
    if (g_selectedRow < 0) return;
    for (size_t i = 0; i < g_apps->size(); ++i) {
        const auto& app = (*g_apps)[i];
        if (app.processId == g_selectedProcessId && app.pinKey == g_selectedPinKey) {
            g_selectedRow = static_cast<int>(i);
            return;
        }
    }
    SelectRow(DRAG_MASTER);
}


int Scale(int value) {
    return MulDiv(value, g_dpi, 96);
}

bool IsWindows10Style() {
    return g_settings.windows10Style;
}

// Corner radius for the current visual style: the Windows 10 style is square.
int Radius(int value) {
    return IsWindows10Style() ? 0 : Scale(value);
}

int ClampInt(int value, int minimum, int maximum) {
    return value < minimum ? minimum : (value > maximum ? maximum : value);
}

float ClampVolume(float value) {
    return value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
}

std::wstring TrimSetting(const wchar_t* value) {
    std::wstring text = value ? value : L"";
    size_t first = text.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) return {};
    return text.substr(first, text.find_last_not_of(L" \t\r\n") - first + 1);
}

std::wstring CustomTrayIconPath(const std::wstring& setting);

bool HasDefaultVolumeRules() {
    return std::any_of(g_settings.customApps.begin(), g_settings.customApps.end(),
                      [](const CustomApp& rule) { return rule.defaultVolume >= 0; });
}

void LoadSettings() {
    WindhawkUtils::StringSetting theme =
        WindhawkUtils::StringSetting::make(L"theme");
    g_settings.theme = theme.get();
    if (g_settings.theme != L"dark" && g_settings.theme != L"light") {
        g_settings.theme = L"system";
    }
    WindhawkUtils::StringSetting style =
        WindhawkUtils::StringSetting::make(L"visualStyle");
    g_settings.windows10Style = wcscmp(style.get(), L"windows10") == 0;
    g_settings.accentBackground = Wh_GetIntSetting(L"accentBackground") != 0;

    g_settings.showAllSessions =
        Wh_GetIntSetting(L"showAllSessions") != 0;
    g_settings.closeWhenFocusIsLost =
        Wh_GetIntSetting(L"closeWhenFocusIsLost") != 0;
    g_settings.closeOnOutsideClick = Wh_GetIntSetting(L"closeOnOutsideClick") != 0;
    g_settings.closeOnAppSwitch = Wh_GetIntSetting(L"closeOnAppSwitch") != 0;
    g_settings.closeButton = Wh_GetIntSetting(L"closeButton") != 0;
    WindhawkUtils::StringSetting tray = WindhawkUtils::StringSetting::make(L"trayIcon");
    g_settings.trayPercent = wcscmp(tray.get(), L"percent") == 0;
    g_settings.trayThinIcon = wcscmp(tray.get(), L"thin") == 0;
    g_settings.trayNumberSize = ClampInt(Wh_GetIntSetting(L"trayNumberSize"), 50, 100);
    WindhawkUtils::StringSetting customIcon =
        WindhawkUtils::StringSetting::make(L"customTrayIcon");
    g_settings.customTrayIcon = CustomTrayIconPath(customIcon.get());
    // Saving the settings loads the file again, so a fixed or replaced file
    // shows without changing the path.
    g_customTrayIconKey.clear();
    g_settings.moveNotifications = Wh_GetIntSetting(L"moveNotifications") != 0;
    g_settings.animations = Wh_GetIntSetting(L"animations") != 0;
    g_settings.backgroundOpacity = ClampInt(Wh_GetIntSetting(L"backgroundOpacity"), 0, 100);
    WindhawkUtils::StringSetting effect =
        WindhawkUtils::StringSetting::make(L"backgroundEffect");
    g_settings.backgroundEffect = effect.get();
    if (g_settings.backgroundEffect != L"glass" &&
        g_settings.backgroundEffect != L"none") {
        g_settings.backgroundEffect = L"blur";
    }
    WindhawkUtils::StringSetting pageSize =
        WindhawkUtils::StringSetting::make(L"maxVisibleApps");
    g_settings.maxVisibleApps = ClampInt(_wtoi(pageSize.get()), 1, 15);
    g_settings.compactMode = Wh_GetIntSetting(L"compactMode") != 0;
    g_settings.windowBorder = Wh_GetIntSetting(L"windowBorder") != 0;
    // Windows rounds windows by 4 or 8 pixels; the mod draws larger corners.
    WindhawkUtils::StringSetting corners =
        WindhawkUtils::StringSetting::make(L"cornerRadius");
    if (wcscmp(corners.get(), L"auto") == 0 || !corners.get()[0]) {
        g_settings.cornerRadius = -1;
    } else {
        int radius = _wtoi(corners.get());
        g_settings.cornerRadius = radius <= 0 ? 0 : radius <= 4 ? 4 : radius <= 8 ? 8
                                : radius <= 12 ? 12 : 16;
    }
    g_settings.keyboardControls = Wh_GetIntSetting(L"keyboardControls") != 0;
    g_settings.exactVolumeEntry = Wh_GetIntSetting(L"exactVolumeEntry") != 0;
    g_settings.muteWithIcon = Wh_GetIntSetting(L"muteWithIcon") != 0;
    WindhawkUtils::StringSetting sound =
        WindhawkUtils::StringSetting::make(L"volumeSound");
    g_settings.volumeSound = wcscmp(sound.get(), L"noWheel") == 0 ||
                             wcscmp(sound.get(), L"always") == 0;
    g_settings.volumeSoundOnWheel = wcscmp(sound.get(), L"always") == 0;
    WindhawkUtils::StringSetting outputMode =
        WindhawkUtils::StringSetting::make(L"outputSwitchMode");
    g_settings.switchCommunicationsOutput = wcscmp(outputMode.get(), L"all") == 0;
    WindhawkUtils::StringSetting outputRows =
        WindhawkUtils::StringSetting::make(L"maxVisibleOutputs");
    g_settings.maxVisibleOutputs = ClampInt(_wtoi(outputRows.get()), 3, 10);
    g_settings.volumeStep =
        ClampInt(Wh_GetIntSetting(L"volumeStep"), 1, 20);

    g_settings.customApps.clear();
    // The settings API has no array length query. Scan a bounded range so a
    // blank entry does not hide valid entries placed after it.
    for (int i = 0; i < 256; ++i) {
        auto app = WindhawkUtils::StringSetting::make(L"customApps[%d].app", i);
        CustomApp rule;
        rule.app = TrimSetting(app.get());
        if (rule.app.empty()) continue;
        auto name = WindhawkUtils::StringSetting::make(L"customApps[%d].displayName", i);
        rule.displayName = TrimSetting(name.get());
        int volume = Wh_GetIntSetting(L"customApps[%d].defaultVolume", i);
        rule.defaultVolume = volume >= 0 && volume <= 100 ? volume : -1;
        g_settings.customApps.push_back(std::move(rule));
    }
    g_settings.hiddenApps.clear();
    for (int i = 0; i < 256; ++i) {
        auto app = WindhawkUtils::StringSetting::make(L"hiddenApps[%d]", i);
        std::wstring name = TrimSetting(app.get());
        if (!name.empty()) g_settings.hiddenApps.push_back(std::move(name));
    }
}

enum class AccentState : int {
    Disabled = 0,
    BlurBehind = 3,
    AcrylicBlurBehind = 4,
};

struct AccentPolicy {
    AccentState state;
    DWORD flags;
    DWORD gradientColor;
    DWORD animationId;
};

struct WindowCompositionAttributeData {
    int attribute;
    void* data;
    SIZE_T size;
};

// Whether Windows blurs what is behind the mixer and its popups.
bool BackdropBlurred() {
    return g_settings.backgroundOpacity < 100 && !g_transparencyFailed &&
           g_settings.backgroundEffect != L"none";
}

bool UsesCornerBackdrop();

void ApplyBackdropBlur(HWND hWnd) {
    using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(
        HWND, const WindowCompositionAttributeData*);

    static auto setWindowCompositionAttribute =
        reinterpret_cast<SetWindowCompositionAttribute_t>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"),
                           "SetWindowCompositionAttribute"));

    if (!setWindowCompositionAttribute) {
        return;
    }

    // A CornerBackdrop blurs the backdrop instead.
    bool blur = BackdropBlurred() && !UsesCornerBackdrop();
    AccentPolicy policy{};
    WindowCompositionAttributeData data{19, &policy, sizeof(policy)};  // WCA_ACCENT_POLICY.

    if (blur && g_settings.backgroundEffect == L"glass") {
        // Acrylic blurs the backdrop and also pulls its brightness towards
        // the tint, so a bright or busy background cannot wash out the text.
        // The tint is nearly clear (ABGR, alpha 1; 0 would disable the
        // effect): the mixer paints its own translucent background on top,
        // which is what backgroundOpacity controls.
        policy.state = AccentState::AcrylicBlurBehind;
        policy.flags = 2;  // Use gradientColor as the tint.
        policy.gradientColor = 0x01000000 | (g_theme.background & 0x00FFFFFF);
        if (setWindowCompositionAttribute(hWnd, &data)) {
            return;
        }
        Wh_Log(L"Mixer: frosted glass backdrop unavailable; using plain blur");
        policy = {};
    }

    // Keep the plain blur untinted, because the mixer already paints its own
    // theme-aware translucent background on top.
    policy.state = blur ? AccentState::BlurBehind : AccentState::Disabled;
    if (!setWindowCompositionAttribute(hWnd, &data) && blur) {
        Wh_Log(L"Mixer: backdrop blur unavailable; using transparency without blur");
    }
}

// The radius of the window corners, in pixels at 100% scaling. Windows blurs
// a window's backdrop in the window's own shape, rounded by at most 8 pixels,
// so larger corners get their blur from a CornerBackdrop. Without one, the
// blur would show past them, so they stop at 8 pixels.
int WindowCornerRadius() {
    if (g_settings.cornerRadius >= 0) {
        return BackdropBlurred() && g_cornerBackdropFailed
            ? std::min(g_settings.cornerRadius, 8) : g_settings.cornerRadius;
    }
    return IsWindows10Style() ? 0 : 8;
}

// Corner size, as a diameter, for the surfaces inside the window that light
// up: rows, buttons and list items. They are as rounded at 8-pixel window
// corners as in Windows 11. Smaller window corners shrink them in proportion,
// down to square; larger ones round them only half as fast, so they don't
// turn into pills: 1.5 times as round at 16 pixels.
int SurfaceRadius(int value) {
    int corners = WindowCornerRadius();
    return MulDiv(Scale(value), corners <= 8 ? 2 * corners : 8 + corners, 16);
}

// For DrawSurface and CreateRoundRectRgn, which take the corners' diameter.
int WindowCornerDiameter() {
    return Scale(2 * WindowCornerRadius());
}

// Windows rounds windows by at most 8 pixels. Larger corners are drawn by the
// mod, smoothed, which needs a window with per-pixel transparency. Windows
// still rounds the window by 8 pixels, for its shadow, but the mod draws the
// border, so that it follows the corners.
bool DrawsOwnCorners() {
    return WindowCornerRadius() > 8 && g_gdiplusToken && !g_transparencyFailed;
}

// Whether the mixer is drawn with per-pixel transparency: for a translucent
// background, or for corners the mod draws.
bool LayeredMixer() {
    return (g_settings.backgroundOpacity < 100 || DrawsOwnCorners()) && !g_transparencyFailed;
}

// Whether the mod draws the window border instead of Windows. Windows' border
// stays opaque on a see-through flyout, so it stands out from the background.
bool DrawsOwnBorder() {
    return g_settings.windowBorder && g_gdiplusToken && LayeredMixer();
}

// Windows blurs the backdrop of a window only in the window's own shape,
// rounded by at most 8 pixels, and ignores a window region. For larger
// corners, the blur comes from a separate window just below the flyout
// instead. It holds a composition visual of the blurred backdrop, clipped to
// the flyout's corners and smoothed, which Windows draws on the GPU, as it
// does Acrylic. It lets clicks through, to whatever is behind the flyout's
// transparent corners.
bool UsesCornerBackdrop() {
    return DrawsOwnCorners() && BackdropBlurred() && !g_cornerBackdropFailed;
}

// Missing from MinGW's headers.
struct ICompositorDesktopInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(
        HWND window, BOOL topmost, void** target) = 0;
    virtual HRESULT STDMETHODCALLTYPE EnsureOnThread(DWORD threadId) = 0;
};

constexpr PCWSTR CORNER_BACKDROP_CLASS = L"WindhawkBetterVolumeMixerBackdrop";

struct CornerBackdrop {
    HWND window = nullptr;
    winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget target{nullptr};
    winrt::Windows::UI::Composition::SpriteVisual visual{nullptr};
    winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry shape{nullptr};
    // Frosted glass: a layer of the theme's background over the blur.
    winrt::Windows::UI::Composition::SpriteVisual tint{nullptr};
    winrt::Windows::UI::Composition::CompositionColorBrush tintBrush{nullptr};
    // What it last showed, so that a frame that changes nothing costs nothing.
    RECT bounds{};
    POINT origin{};
    SIZE size{};
    float radius = -1.0f;
    float opacity = -1.0f;
    COLORREF tintColor = CLR_INVALID;
    float tintAmount = -1.0f;
};

// Allocated, and freed by the UI thread when it ends: composition objects must
// never be released by a process-exit destructor.
struct CornerBackdrops {
    ABI::Windows::System::IDispatcherQueueController* queue = nullptr;
    winrt::Windows::UI::Composition::Compositor compositor{nullptr};
    CornerBackdrop mixer, list, indicator;
};
CornerBackdrops* g_cornerBackdrops;

void HideCornerBackdrop(CornerBackdrop& backdrop) {
    if (backdrop.window && IsWindowVisible(backdrop.window)) {
        ShowWindow(backdrop.window, SW_HIDE);
    }
}

void DestroyCornerBackdrop(CornerBackdrop& backdrop) {
    backdrop.target = nullptr;
    backdrop.tint = nullptr;
    backdrop.tintBrush = nullptr;
    backdrop.visual = nullptr;
    backdrop.shape = nullptr;
    if (backdrop.window) DestroyWindow(backdrop.window);
    backdrop = {};
}

// Composition needs a dispatcher queue on the thread that uses it.
bool EnsureCompositor() {
    if (g_cornerBackdropFailed) return false;
    if (g_cornerBackdrops) return true;
    using CreateQueue = HRESULT(WINAPI*)(DispatcherQueueOptions,
                                          ABI::Windows::System::IDispatcherQueueController**);
    HMODULE messaging = LoadLibraryExW(L"CoreMessaging.dll", nullptr,
                                       LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto createQueue = messaging ? reinterpret_cast<CreateQueue>(
        GetProcAddress(messaging, "CreateDispatcherQueueController")) : nullptr;
    if (!createQueue) return false;
    auto backdrops = std::make_unique<CornerBackdrops>();
    DispatcherQueueOptions options{sizeof(options), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE};
    if (FAILED(createQueue(options, &backdrops->queue))) return false;
    try {
        backdrops->compositor = winrt::Windows::UI::Composition::Compositor();
    } catch (...) {
        backdrops->queue->Release();
        return false;
    }
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = DefWindowProcW;
    windowClass.hInstance = GetModuleHandleW(nullptr);
    windowClass.lpszClassName = CORNER_BACKDROP_CLASS;
    if (!RegisterClassExW(&windowClass) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        backdrops->compositor = nullptr;
        backdrops->queue->Release();
        return false;
    }
    g_cornerBackdrops = backdrops.release();
    return true;
}

bool CreateCornerBackdrop(CornerBackdrop& backdrop) {
    namespace wuc = winrt::Windows::UI::Composition;
    backdrop.window = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED |
            WS_EX_TRANSPARENT | WS_EX_NOREDIRECTIONBITMAP,
        CORNER_BACKDROP_CLASS, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!backdrop.window) return false;
    SetLayeredWindowAttributes(backdrop.window, 0, 255, LWA_ALPHA);
    // Square, without a border or a shadow of its own: the flyout has those.
    DWORD square = 1; // DWMWCP_DONOTROUND
    DwmSetWindowAttribute(backdrop.window, 33, &square, sizeof(square));
    COLORREF noBorder = 0xFFFFFFFE; // DWMWA_COLOR_NONE
    DwmSetWindowAttribute(backdrop.window, 34, &noBorder, sizeof(noBorder));
    DWMNCRENDERINGPOLICY policy = DWMNCRP_DISABLED;
    DwmSetWindowAttribute(backdrop.window, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));
    BOOL hostBackdrop = TRUE; // DWMWA_USE_HOSTBACKDROPBRUSH
    DwmSetWindowAttribute(backdrop.window, 17, &hostBackdrop, sizeof(hostBackdrop));
    try {
        wuc::Compositor compositor = g_cornerBackdrops->compositor;
        static const GUID interopId = {0x29E691FA, 0x4567, 0x4DCA,
                                       {0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07}};
        ICompositorDesktopInterop* interop = nullptr;
        winrt::check_hresult(static_cast<IUnknown*>(winrt::get_abi(compositor))
                                 ->QueryInterface(interopId, reinterpret_cast<void**>(&interop)));
        HRESULT result = interop->CreateDesktopWindowTarget(
            backdrop.window, FALSE, winrt::put_abi(backdrop.target));
        interop->Release();
        winrt::check_hresult(result);
        backdrop.visual = compositor.CreateSpriteVisual();
        backdrop.visual.Brush(compositor.CreateHostBackdropBrush());
        backdrop.shape = compositor.CreateRoundedRectangleGeometry();
        backdrop.visual.Clip(compositor.CreateGeometricClip(backdrop.shape));
        backdrop.tintBrush = compositor.CreateColorBrush();
        backdrop.tint = compositor.CreateSpriteVisual();
        backdrop.tint.RelativeSizeAdjustment({1.0f, 1.0f});
        backdrop.tint.Brush(backdrop.tintBrush);
        backdrop.visual.Children().InsertAtTop(backdrop.tint);
        backdrop.target.Root(backdrop.visual);
    } catch (...) {
        DestroyCornerBackdrop(backdrop);
        return false;
    }
    return true;
}

void ApplyWindowFrame(HWND hWnd);
void ApplyTransparencyStyle(HWND hWnd);

// Without the blur for larger corners, the corners stop at 8 pixels, and
// Windows blurs the flyouts again.
void FailCornerBackdrop(HWND flyout) {
    Wh_Log(L"Mixer: blur for large corners unavailable; corners stop at 8 pixels");
    g_cornerBackdropFailed = true;
    HWND mixer = GetAncestor(flyout, GA_ROOTOWNER);
    if (flyout != mixer) {
        ApplyWindowFrame(flyout);
        ApplyBackdropBlur(flyout);
    }
    if (mixer) {
        ApplyTransparencyStyle(mixer);
        ApplyWindowFrame(mixer);
        InvalidateRect(mixer, nullptr, FALSE);
    }
}

// Puts the blur right below `flyout`, whose window shows `bounds` on screen.
// Those are the part of the whole flyout, `size` large, that starts at
// `origin` within it: a flyout sliding in from the taskbar shows only part.
void PlaceCornerBackdrop(CornerBackdrop& backdrop, HWND flyout, const RECT& bounds,
                         POINT origin, SIZE size, float opacity) {
    if (!UsesCornerBackdrop() || !IsWindowVisible(flyout) || IsRectEmpty(&bounds)) {
        HideCornerBackdrop(backdrop);
        return;
    }
    if (!backdrop.window && !CreateCornerBackdrop(backdrop)) {
        FailCornerBackdrop(flyout);
        return;
    }
    float radius = WindowCornerRadius() * g_dpi / 96.0f;
    try {
        if (size.cx != backdrop.size.cx || size.cy != backdrop.size.cy ||
            radius != backdrop.radius) {
            winrt::Windows::Foundation::Numerics::float2 extent{
                static_cast<float>(size.cx), static_cast<float>(size.cy)};
            backdrop.visual.Size(extent);
            backdrop.shape.Size(extent);
            backdrop.shape.CornerRadius({radius, radius});
            backdrop.size = size;
            backdrop.radius = radius;
        }
        if (origin.x != backdrop.origin.x || origin.y != backdrop.origin.y) {
            backdrop.visual.Offset({static_cast<float>(-origin.x),
                                    static_cast<float>(-origin.y), 0.0f});
            backdrop.origin = origin;
        }
        if (opacity != backdrop.opacity) {
            backdrop.visual.Opacity(opacity);
            backdrop.opacity = opacity;
        }
        // Plain blur shows the blurred backdrop as it is. Frosted glass, like
        // Acrylic, lays the theme's background over it too, which evens out
        // its brightness, so that a bright or busy background cannot wash out
        // the text. The mixer paints its own translucent background on top.
        COLORREF tintColor = g_theme.background;
        float tintAmount = g_settings.backgroundEffect == L"glass" ? 0.5f : 0.0f;
        if (tintColor != backdrop.tintColor) {
            backdrop.tintBrush.Color({255, GetRValue(tintColor), GetGValue(tintColor),
                                      GetBValue(tintColor)});
            backdrop.tintColor = tintColor;
        }
        if (tintAmount != backdrop.tintAmount) {
            backdrop.tint.Opacity(tintAmount);
            backdrop.tintAmount = tintAmount;
        }
    } catch (...) {
    }
    // Directly below the flyout, so that nothing comes between the two.
    bool placed = IsWindowVisible(backdrop.window) && EqualRect(&bounds, &backdrop.bounds) &&
                  GetWindow(flyout, GW_HWNDNEXT) == backdrop.window;
    if (!placed) {
        SetWindowPos(backdrop.window, flyout, bounds.left, bounds.top,
                     bounds.right - bounds.left, bounds.bottom - bounds.top,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
        backdrop.bounds = bounds;
    }
}

// For a flyout shown whole, where its window is.
void SyncCornerBackdrop(CornerBackdrop& backdrop, HWND flyout) {
    RECT bounds{};
    if (!GetWindowRect(flyout, &bounds)) {
        HideCornerBackdrop(backdrop);
        return;
    }
    PlaceCornerBackdrop(backdrop, flyout, bounds, {},
                        {bounds.right - bounds.left, bounds.bottom - bounds.top}, 1.0f);
}

enum class Flyout { Mixer, List, Indicator };

// The backdrop of a flyout, made the first time a flyout needs one. Null when
// there is none, nor should be.
CornerBackdrop* CornerBackdropFor(Flyout flyout, HWND window) {
    if (!g_cornerBackdrops) {
        if (!UsesCornerBackdrop() || !IsWindowVisible(window)) return nullptr;
        if (!EnsureCompositor()) {
            FailCornerBackdrop(window);
            return nullptr;
        }
    }
    return flyout == Flyout::Mixer ? &g_cornerBackdrops->mixer
         : flyout == Flyout::List ? &g_cornerBackdrops->list
         : &g_cornerBackdrops->indicator;
}

// After a flyout moved, showed or hid: the backdrop follows it or hides.
void SyncCornerBackdrop(Flyout flyout, HWND window) {
    if (CornerBackdrop* backdrop = CornerBackdropFor(flyout, window)) {
        SyncCornerBackdrop(*backdrop, window);
    }
}

void HideCornerBackdrop(Flyout flyout) {
    if (!g_cornerBackdrops) return;
    HideCornerBackdrop(flyout == Flyout::Mixer ? g_cornerBackdrops->mixer
                       : flyout == Flyout::List ? g_cornerBackdrops->list
                       : g_cornerBackdrops->indicator);
}

void FreeCornerBackdrops() {
    if (!g_cornerBackdrops) return;
    DestroyCornerBackdrop(g_cornerBackdrops->mixer);
    DestroyCornerBackdrop(g_cornerBackdrops->list);
    DestroyCornerBackdrop(g_cornerBackdrops->indicator);
    g_cornerBackdrops->compositor = nullptr;
    if (g_cornerBackdrops->queue) g_cornerBackdrops->queue->Release();
    delete g_cornerBackdrops;
    g_cornerBackdrops = nullptr;
    UnregisterClassW(CORNER_BACKDROP_CLASS, GetModuleHandleW(nullptr));
}

// Windows 11 rounds the window on request and outlines it with a thin border
// unless told not to.
void ApplyWindowFrame(HWND hWnd) {
    // DWMWA_WINDOW_CORNER_PREFERENCE: DWMWCP_DONOTROUND, DWMWCP_ROUNDSMALL or
    // DWMWCP_ROUND.
    int radius = WindowCornerRadius();
    DWORD corner = radius == 0 ? 1 : radius == 4 ? 3 : 2;
    DwmSetWindowAttribute(hWnd, 33, &corner, sizeof(corner));
    // DWMWA_BORDER_COLOR: DWMWA_COLOR_DEFAULT or DWMWA_COLOR_NONE.
    COLORREF color = g_settings.windowBorder && !DrawsOwnBorder() ? 0xFFFFFFFF : 0xFFFFFFFE;
    DwmSetWindowAttribute(hWnd, 34, &color, sizeof(color));
}

void ApplyTransparencyStyle(HWND hWnd) {
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    bool transparent = LayeredMixer();
    LONG_PTR next = transparent ? style | WS_EX_LAYERED : style & ~WS_EX_LAYERED;
    if (style != next) {
        SetLastError(0);
        if (!SetWindowLongPtrW(hWnd, GWL_EXSTYLE, next) && GetLastError()) {
            g_transparencyFailed = true;
            ApplyWindowFrame(hWnd);  // Windows draws the border again.
            Wh_Log(L"Mixer: could not enable background transparency");
        }
        SetWindowPos(hWnd, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
    ApplyBackdropBlur(hWnd);
}

void SetPaintTimer(HWND hWnd, UINT interval) {
    if (g_paintTimerInterval != interval &&
        SetTimer(hWnd, TIMER_METERS, interval, nullptr)) {
        g_paintTimerInterval = interval;
    }
}

UINT ChoosePaintInterval(bool motion, bool animating, bool audio) {
    if (motion && animating) return 16;
    if (audio) return motion ? 33 : 80;
    return 200;
}

void UpdatePaintTimer(HWND hWnd) {
    if (!IsWindowVisible(hWnd)) return;
    SetPaintTimer(hWnd, ChoosePaintInterval(g_motionEnabled,
        g_frameAnimating || g_openTime || g_closeTime || g_dragRow != DRAG_NONE,
        g_frameHasAudio));
}

// Microseconds from a steady high-resolution clock. GetTickCount64 advances
// in steps of about 16 ms, which is too coarse to time animation frames.
ULONGLONG AnimationClock() {
    static const LONGLONG frequency = [] {
        LARGE_INTEGER value;
        QueryPerformanceFrequency(&value);
        return value.QuadPart;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return static_cast<ULONGLONG>(counter.QuadPart / frequency * 1000000 +
                                  counter.QuadPart % frequency * 1000000 / frequency);
}

// Call after presenting a frame. Timer messages arrive on a coarse and uneven
// 15 or 31 ms cadence, which makes short animations stutter. While something
// is animating, wait for the compositor to show this frame and then request
// the next one straight away, so frames follow the display's refresh rate.
void PaceAnimation(HWND hWnd) {
    if (g_openWarmup) {
        // The first frame after opening is slow, because caches are cold, and
        // was presented fully transparent. Start the animation only now.
        g_openWarmup = false;
        if (g_openTime) g_openTime = AnimationClock();
    }
    if (!g_motionEnabled || !(g_frameAnimating || g_openTime || g_closeTime) ||
        !IsWindowVisible(hWnd)) {
        g_pacedSince = 0;
        return;
    }
    // Paint messages outrank timer messages. Should an animation ever fail
    // to settle, fall back to the paint timer rather than starve the others.
    ULONGLONG now = AnimationClock();
    if (!g_pacedSince) g_pacedSince = now;
    if (now - g_pacedSince < 2000000 && SUCCEEDED(DwmFlush())) {
        InvalidateRect(hWnd, nullptr, FALSE);
    }
}

// Windows 11's entrance curve, cubic-bezier(0, 0, 0, 1): quick off the mark,
// then a long settle. Its exit curve, cubic-bezier(1, 0, 1, 1), is the same
// motion run backwards.
float EntranceEase(float progress) {
    float t = std::cbrt(progress);
    return t * t * (3.0f - 2.0f * t);
}

struct FlyoutFrame {
    float offset; // Distance from the resting place, towards the taskbar.
    float opacity;
    bool finished;
};

// The taskbar flyouts of Windows 11 slide all the way out from the taskbar's
// edge and back again, without fading. Those of Windows 10 fade in while they
// slide a short distance, and close without an animation (see HideMixer).
FlyoutFrame FlyoutFrameAt(ULONGLONG now) {
    bool closing = g_closeTime != 0;
    bool windows10 = IsWindows10Style();
    ULONGLONG start = closing ? g_closeTime : g_openTime;
    float offset = closing ? static_cast<float>(g_slideTravel) : 0.0f;
    if (!start || !g_motionEnabled) return {offset, 1.0f, true};
    float duration = closing ? 167000.0f : windows10 ? 370000.0f : 250000.0f;
    float progress = now > start
        ? ClampVolume(static_cast<float>(now - start) / duration) : 0.0f;
    float eased = closing ? 1.0f - EntranceEase(1.0f - progress)
        : windows10 ? 1.0f - std::pow(1.0f - progress, 5.0f)
        : EntranceEase(progress);
    return {g_slideStart + (offset - g_slideStart) * eased,
            g_fadeStart + (1.0f - g_fadeStart) * eased, progress >= 1.0f};
}

// The part of the flyout that shows when it is `offset` pixels away from its
// resting place, and where that part starts within the flyout.
RECT FlyoutBounds(float offset, POINT* origin) {
    int shift = static_cast<int>(std::lround(offset));
    RECT whole = g_restRect;
    OffsetRect(&whole, 0, g_slideFromAbove ? -shift : shift);
    RECT shown = whole;
    if (!IntersectRect(&shown, &whole, &g_slideClip)) shown = whole;
    *origin = {shown.left - whole.left, shown.top - whole.top};
    return shown;
}

// Moves an opaque flyout's window to where this frame of the animation has
// it, and returns where the window starts within the flyout. A translucent
// flyout is moved along with its contents instead; see PaintTransparentMixer.
POINT PlaceFlyoutFrame(HWND hWnd, const FlyoutFrame& frame) {
    POINT origin{};
    RECT bounds = FlyoutBounds(frame.offset, &origin);
    SetWindowPos(hWnd, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                 bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE);
    g_slideOffset = frame.offset;
    g_fadeOpacity = frame.opacity;
    return origin;
}

// Puts the window in the flyout's resting place, whole.
void RestFlyoutWindow(HWND hWnd) {
    UINT flags = SWP_NOOWNERZORDER | SWP_NOACTIVATE;
    if (IsRectEmpty(&g_restRect)) flags |= SWP_NOMOVE | SWP_NOSIZE;
    SetWindowPos(hWnd, HWND_TOPMOST, g_restRect.left, g_restRect.top,
                 g_restRect.right - g_restRect.left,
                 g_restRect.bottom - g_restRect.top, flags);
}

// Ends the opening animation with the flyout in place.
void SettleFlyout(HWND hWnd) {
    g_openTime = 0;
    g_openWarmup = false;
    g_slideOffset = 0.0f;
    g_fadeOpacity = 1.0f;
    RestFlyoutWindow(hWnd);
    InvalidateRect(hWnd, nullptr, FALSE);
}

void CompleteHide(HWND hWnd);
void HideMixer(HWND hWnd);
void HideVolumeIndicator(HWND owner);
void SetOutsideClickWatch(bool enabled);
void SetForegroundSwitchWatch(HWND window, bool enabled);

// Jumps to the end of whichever of the two animations is running.
void FinishFlyoutMotion(HWND hWnd) {
    if (g_closeTime) {
        CompleteHide(hWnd);
    } else if (g_openTime) {
        SettleFlyout(hWnd);
    }
}

// Like the taskbar's own flyouts, the mixer finishes opening before it
// closes. Call after a frame, to carry out a close that had to wait.
void RunQueuedClose(HWND hWnd) {
    if (g_closeQueued && !g_openTime) {
        g_closeQueued = false;
        HideMixer(hWnd);
    }
}

// The flyout's whole size. Its window can be cut short while it slides.
RECT MixerContentRect(HWND hWnd) {
    RECT rect{};
    if (g_openTime || g_closeTime) {
        rect.right = g_restRect.right - g_restRect.left;
        rect.bottom = g_restRect.bottom - g_restRect.top;
    } else {
        GetClientRect(hWnd, &rect);
    }
    return rect;
}

// Open as far as the user is concerned: on screen and not on its way out.
bool MixerOpen(HWND hWnd) {
    return IsWindowVisible(hWnd) && !g_closeTime;
}

void UpdateMotionPreference(HWND hWnd) {
    BOOL enabled = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0);
    g_motionEnabled = g_settings.animations && enabled;
    if (!g_motionEnabled) {
        FinishFlyoutMotion(hWnd);
    }
    if (IsWindowVisible(hWnd)) {
        SetPaintTimer(hWnd, g_motionEnabled ? 16 : 80);
    }
}

bool WindowsUsesLightTheme() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    LSTATUS result = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return result == ERROR_SUCCESS && value != 0;
}

// AccentPalette holds eight RGBA entries, ordered from the lightest shade to
// the darkest, with the base accent color at index 3. Windows 11 controls use
// a lighter shade (1) on dark surfaces and a darker one (4) on light surfaces.
bool ReadAccentShade(int index, COLORREF* color) {
    BYTE palette[32];
    DWORD size = sizeof(palette);
    LSTATUS result = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
        L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette, &size);
    if (result != ERROR_SUCCESS || size < sizeof(palette)) return false;
    const BYTE* shade = palette + index * 4;
    *color = RGB(shade[0], shade[1], shade[2]);
    return true;
}

// The color of Start and the taskbar, while Windows shows the accent color on
// them. Windows only offers that in dark mode, but the registry value can
// outlast a switch to light mode, so check both.
bool ReadTaskbarAccent(COLORREF* color) {
    PCWSTR personalize =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    DWORD prevalence = 0, lightSystem = 0, size = sizeof(DWORD);
    if (RegGetValueW(HKEY_CURRENT_USER, personalize, L"ColorPrevalence", RRF_RT_REG_DWORD,
                     nullptr, &prevalence, &size) != ERROR_SUCCESS || !prevalence) {
        return false;
    }
    size = sizeof(DWORD);
    RegGetValueW(HKEY_CURRENT_USER, personalize, L"SystemUsesLightTheme", RRF_RT_REG_DWORD,
                 nullptr, &lightSystem, &size);
    if (lightSystem) return false;
    // ABGR, so the low three bytes are a COLORREF. It is the palette's
    // darker shade at index 4.
    DWORD value = 0;
    size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
            L"StartColorMenu", RRF_RT_REG_DWORD, nullptr, &value, &size) == ERROR_SUCCESS) {
        *color = value & 0x00FFFFFF;
        return true;
    }
    return ReadAccentShade(4, color);
}

int ColorLuma(COLORREF color) {
    return (GetRValue(color) * 299 + GetGValue(color) * 587 + GetBValue(color) * 114) / 1000;
}

void ClearTextCache();
COLORREF MixColor(COLORREF from, COLORREF to, float amount);

void UpdateTheme() {
    ClearTextCache();
    COLORREF taskbar = 0;
    bool accentBackground = g_settings.accentBackground && ReadTaskbarAccent(&taskbar);
    // On the accent color, the theme follows its brightness so the text stays
    // readable, the way the taskbar's own text does.
    bool light = accentBackground
        ? ColorLuma(taskbar) > 140
        : g_settings.theme == L"light" ||
          (g_settings.theme == L"system" && WindowsUsesLightTheme());
    g_lightTheme = light;

    DWORD colorization = 0;
    BOOL opaque = FALSE;
    COLORREF accent = RGB(0, 120, 212);
    if (SUCCEEDED(DwmGetColorizationColor(&colorization, &opaque))) {
        accent = RGB((colorization >> 16) & 0xFF,
                     (colorization >> 8) & 0xFF,
                     colorization & 0xFF);
    }
    // Prefer the shade the native controls use; keep the DWM color otherwise.
    ReadAccentShade(light ? 4 : 1, &accent);
    // Windows 10 sliders use the base accent color in both themes.
    COLORREF sliderFill = accent;
    if (IsWindows10Style()) ReadAccentShade(3, &sliderFill);

    if (IsWindows10Style()) {
        // The neutral grays of the Windows 10 flyouts.
        if (light) {
            g_theme = {RGB(230, 230, 230), RGB(242, 242, 242),
                       RGB(0, 0, 0), RGB(95, 95, 95),
                       accent, RGB(120, 120, 120),
                       RGB(255, 255, 255), sliderFill};
        } else {
            g_theme = {RGB(31, 31, 31), RGB(43, 43, 43),
                       RGB(255, 255, 255), RGB(170, 170, 170),
                       accent, RGB(140, 140, 140),
                       RGB(69, 69, 69), sliderFill};
        }
    } else if (light) {
        // The slider thumb uses the native Windows 11 solid control color.
        g_theme = {RGB(247, 248, 250), RGB(255, 255, 255),
                   RGB(27, 31, 38), RGB(98, 105, 117),
                   accent, RGB(115, 122, 134),
                   RGB(255, 255, 255), sliderFill};
    } else {
        g_theme = {RGB(27, 29, 34), RGB(38, 41, 48),
                   RGB(242, 244, 248), RGB(159, 168, 183),
                   accent, RGB(138, 146, 159),
                   RGB(69, 69, 69), sliderFill};
    }

    if (accentBackground) {
        // The panels stand out from the background by about as much as the
        // theme's own gray ones do.
        g_theme.background = taskbar;
        g_theme.panel = MixColor(taskbar, RGB(255, 255, 255), light ? 0.4f : 0.07f);
    }
}

void DeleteFonts() {
    ClearTextCache();
    delete g_titleTypography;
    delete g_bodyTypography;
    delete g_smallTypography;
    g_titleTypography = g_bodyTypography = g_smallTypography = nullptr;
    if (g_symbolFont) {
        DeleteObject(g_symbolFont);
        g_symbolFont = nullptr;
    }
    if (g_titleFont) {
        DeleteObject(g_titleFont);
        g_titleFont = nullptr;
    }
    if (g_bodyFont) {
        DeleteObject(g_bodyFont);
        g_bodyFont = nullptr;
    }
    if (g_smallFont) {
        DeleteObject(g_smallFont);
        g_smallFont = nullptr;
    }
    if (g_entryFont) {
        DeleteObject(g_entryFont);
        g_entryFont = nullptr;
    }
    if (g_badgeFont) {
        DeleteObject(g_badgeFont);
        g_badgeFont = nullptr;
    }
}

Gdiplus::Font* CreateTypographyFont(PCWSTR preferredFamily, float pixels) {
    Gdiplus::FontFamily family(preferredFamily);
    Gdiplus::Font* font = nullptr;
    if (family.GetLastStatus() == Gdiplus::Ok &&
        family.IsStyleAvailable(Gdiplus::FontStyleRegular)) {
        font = new Gdiplus::Font(&family, pixels, Gdiplus::FontStyleRegular,
                                 Gdiplus::UnitPixel);
        if (font->GetLastStatus() == Gdiplus::Ok) return font;
        delete font;
    }
    font = new Gdiplus::Font(L"Segoe UI", pixels, Gdiplus::FontStyleRegular,
                             Gdiplus::UnitPixel);
    if (font->GetLastStatus() == Gdiplus::Ok) return font;
    delete font;
    return nullptr; // DrawLabel retains a GDI fallback.
}

int CALLBACK FontFound(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM found) {
    *reinterpret_cast<bool*>(found) = true;
    return 0;
}

bool FontInstalled(PCWSTR face) {
    LOGFONTW request{};
    request.lfCharSet = DEFAULT_CHARSET;
    lstrcpynW(request.lfFaceName, face, LF_FACESIZE);
    bool found = false;
    HDC dc = GetDC(nullptr);
    EnumFontFamiliesExW(dc, &request, FontFound, reinterpret_cast<LPARAM>(&found), 0);
    ReleaseDC(nullptr, dc);
    return found;
}

void CreateFonts(HWND hWnd) {
    DeleteFonts();
    g_dpi = static_cast<int>(GetDpiForWindow(hWnd));
    if (!g_dpi) {
        g_dpi = 96;
    }

    // Windows 10 does not come with the Windows 11 icon font. Its own has the
    // same icons at the same code points; without it, they would be missing.
    bool fluentIcons = !IsWindows10Style() && FontInstalled(L"Segoe Fluent Icons");
    g_symbolFace = fluentIcons ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";

    g_titleFont = CreateFontW(
        -MulDiv(15, g_dpi, 72), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_bodyFont = CreateFontW(
        -MulDiv(10, g_dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_smallFont = CreateFontW(
        -MulDiv(9, g_dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_symbolFont = CreateFontW(
        -MulDiv(13, g_dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, g_symbolFace);
    g_badgeFont = CreateFontW(
        -MulDiv(10, g_dpi, 96), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, g_symbolFace);
    // The entry box is an ordinary opaque window, so it can have ClearType,
    // and the same family and size as the percentage it replaces. Plain
    // antialiasing renders Segoe UI unevenly at this size.
    bool variableText = !IsWindows10Style() && FontInstalled(L"Segoe UI Variable Text");
    g_entryFont = CreateFontW(
        -MulDiv(14, g_dpi, 96), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
        variableText ? L"Segoe UI Variable Text" : L"Segoe UI");
    if (g_gdiplusToken) {
        float density = g_dpi / 96.0f;
        PCWSTR textFamily = IsWindows10Style() ? L"Segoe UI" : L"Segoe UI Variable Text";
        g_titleTypography = CreateTypographyFont(L"Segoe UI Semibold", 20.0f * density);
        g_bodyTypography = CreateTypographyFont(textFamily, 14.0f * density);
        g_smallTypography = CreateTypographyFont(textFamily, 12.0f * density);
    }
}

std::wstring BaseNameWithoutExtension(const std::wstring& path) {
    size_t slash = path.find_last_of(L"\\/");
    std::wstring name = slash == std::wstring::npos ? path : path.substr(slash + 1);
    size_t dot = name.find_last_of(L'.');
    if (dot != std::wstring::npos) {
        name.resize(dot);
    }
    return name;
}

std::wstring GetProcessPath(DWORD processId) {
    if (!processId) {
        return {};
    }

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                 processId);
    if (!process) {
        return {};
    }

    std::vector<WCHAR> buffer(32768);
    DWORD size = static_cast<DWORD>(buffer.size());
    std::wstring result;
    if (QueryFullProcessImageNameW(process, 0, buffer.data(), &size)) {
        result.assign(buffer.data(), size);
    }
    CloseHandle(process);
    return result;
}

bool IsAudioEngineSession(const std::wstring& processPath, bool systemSounds) {
    if (systemSounds || processPath.empty()) {
        return false;
    }
    size_t slash = processPath.find_last_of(L"\\/");
    const wchar_t* filename = processPath.c_str() +
        (slash == std::wstring::npos ? 0 : slash + 1);
    return _wcsicmp(filename, L"audiodg.exe") == 0;
}

void ClearIconCache() {
    for (const auto& entry : g_iconCache) {
        if (entry.second) {
            DestroyIcon(entry.second);
        }
    }
    g_iconCache.clear();
}

HICON ExtractSizedIcon(const std::wstring& path, int pixels) {
    if (path.empty()) {
        return nullptr;
    }

    HICON icon = nullptr;
    HRESULT hr = SHDefExtractIconW(path.c_str(), 0, 0, &icon, nullptr,
                                   MAKELONG(pixels, 0));
    if (SUCCEEDED(hr) && icon) {
        return icon;
    }
    if (icon) {
        DestroyIcon(icon);
    }

    SHFILEINFOW info = {};
    if (SHGetFileInfoW(path.c_str(), FILE_ATTRIBUTE_NORMAL, &info, sizeof(info),
                       SHGFI_ICON | SHGFI_LARGEICON)) {
        return info.hIcon;
    }
    return nullptr;
}

HICON GetExecutableIcon(const std::wstring& path) {
    if (path.empty()) {
        return nullptr;
    }
    int pixels = Scale(24);
    std::wstring key = std::to_wstring(pixels) + L":" + path;
    auto found = g_iconCache.find(key);
    if (found != g_iconCache.end()) {
        return found->second ? CopyIcon(found->second) : nullptr;
    }
    if (g_iconCache.size() >= 256) {
        ClearIconCache();
    }
    HICON icon = ExtractSizedIcon(path, pixels);
    g_iconCache.emplace(std::move(key), icon);
    return icon ? CopyIcon(icon) : nullptr;
}

std::wstring GetSessionDisplayName(IAudioSessionControl* control,
                                   DWORD processId,
                                   bool systemSounds,
                                   std::wstring* processPath) {
    if (systemSounds) {
        return L"System sounds";
    }

    LPWSTR displayName = nullptr;
    if (SUCCEEDED(control->GetDisplayName(&displayName)) && displayName) {
        std::wstring value = displayName;
        CoTaskMemFree(displayName);
        if (!value.empty() && value.front() != L'@') {
            return value;
        }
    }

    if (processPath->empty()) {
        *processPath = GetProcessPath(processId);
    }
    std::wstring name = BaseNameWithoutExtension(*processPath);
    return name.empty() ? L"Unknown application" : name;
}

std::wstring ReadEndpointName(IMMDevice* device) {
    IPropertyStore* store = nullptr;
    if (FAILED(device->OpenPropertyStore(STGM_READ, &store)) || !store) {
        return L"Default output";
    }

    PROPVARIANT value;
    PropVariantInit(&value);
    std::wstring result = L"Default output";
    if (SUCCEEDED(store->GetValue(kDeviceFriendlyName, &value)) &&
        value.vt == VT_LPWSTR && value.pwszVal) {
        result = value.pwszVal;
    }
    PropVariantClear(&value);
    store->Release();
    return result;
}

void ReleaseDefaultEndpointVolume() {
    if (g_endpointVolumeCallback) {
        g_endpointVolumeCallback->SetWindow(nullptr);
        if (g_endpointVolume) {
            g_endpointVolume->UnregisterControlChangeNotify(g_endpointVolumeCallback);
        }
        g_endpointVolumeCallback->Release();
        g_endpointVolumeCallback = nullptr;
    }
    if (g_endpointVolume) {
        g_endpointVolume->Release();
        g_endpointVolume = nullptr;
    }
}

// Binds the given endpoint, replacing any previous binding. Registers the
// IAudioEndpointVolumeCallback against the supplied window so that mute and
// volume changes propagate even when the mixer is hidden.
PCWSTR ReadEndpointGlyph(IMMDevice* device);

bool BindDefaultEndpointVolumeFromDevice(IMMDevice* device, HWND hWnd) {
    if (!device) return false;

    g_endpointName = ReadEndpointName(device);
    g_endpointGlyph = ReadEndpointGlyph(device);

    HRESULT hr = device->Activate(
        __uuidof(IAudioEndpointVolume), CLSCTX_INPROC_SERVER, nullptr,
        reinterpret_cast<void**>(&g_endpointVolume));
    if (FAILED(hr) || !g_endpointVolume) {
        g_endpointVolume = nullptr;
        g_endpointName.clear();
        return false;
    }

    auto* callback = new EndpointVolumeNotification(hWnd);
    if (SUCCEEDED(g_endpointVolume->RegisterControlChangeNotify(callback))) {
        g_endpointVolumeCallback = callback;
    } else {
        callback->Release();
    }
    return true;
}

// Resolves the current eRender/eMultimedia endpoint and binds it, releasing
// any previous binding first. Safe to call while the mixer is hidden.
bool BindDefaultEndpointVolume(HWND hWnd) {
    ReleaseDefaultEndpointVolume();

    IMMDeviceEnumerator* enumerator = nullptr;
    HRESULT hr = CoCreateInstance(
        __uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
        __uuidof(IMMDeviceEnumerator),
        reinterpret_cast<void**>(&enumerator));
    if (FAILED(hr) || !enumerator) return false;

    IMMDevice* device = nullptr;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device);
    enumerator->Release();
    if (FAILED(hr) || !device) return false;

    bool result = BindDefaultEndpointVolumeFromDevice(device, hWnd);
    device->Release();
    return result;
}

void ReleaseAudioData() {
    g_apps->clear();
    ReleaseDefaultEndpointVolume();
    g_endpointName.clear();
    g_audioAvailable = false;
}

bool ShouldIncludeSession(AudioSessionState state, const std::wstring& id,
                          bool isDefault) {
    if (state == AudioSessionStateExpired) {
        return false;
    }
    if (!id.empty()) {
        g_liveSessions.insert(id);
        if (state == AudioSessionStateActive) {
            g_activatedSessions.insert(id);
        }
    }
    // Every session of the default output is listed. Other outputs only list
    // sessions that have played, so their idle ones do not flood the list.
    // Muted apps still count as playing, so they can be unmuted here. If the
    // ID query failed, show active sessions without remembering them.
    return isDefault || g_settings.showAllSessions ||
           state == AudioSessionStateActive ||
           (!id.empty() && g_activatedSessions.count(id) != 0);
}

void PrunePlaybackHistory() {
    for (auto it = g_activatedSessions.begin(); it != g_activatedSessions.end();) {
        if (!g_liveSessions.count(*it)) {
            it = g_activatedSessions.erase(it);
        } else {
            ++it;
        }
    }
    g_liveSessions.clear();
}

std::wstring SourcePinKey(std::wstring path, const std::wstring& name,
                          const std::wstring& endpoint, bool systemSounds) {
    for (auto& c : path) c = static_cast<wchar_t>(std::towlower(c));
    std::wstring identity = systemSounds ? L"system" :
        (path.empty() ? L"name:" + name : L"exe:" + path);
    identity += L"|output:" + endpoint;
    unsigned long long hash = 14695981039346656037ULL;
    for (wchar_t c : identity) {
        hash ^= static_cast<unsigned short>(c);
        hash *= 1099511628211ULL;
    }
    return L"sourcePin_v1_" + std::to_wstring(hash);
}

bool AppSortOrder(const AppSession& left, const AppSession& right) {
    if (left.pinned != right.pinned) return left.pinned > right.pinned;
    if (!left.pinned && left.active != right.active) return left.active > right.active;
    int nameOrder = _wcsicmp(left.name.c_str(), right.name.c_str());
    return nameOrder ? nameOrder < 0 : left.pinKey < right.pinKey;
}

void ToggleSourcePin(HWND window, int row) {
    CancelNameTooltip(window);
    if (row < 0 || row >= static_cast<int>(g_apps->size())) return;
    std::wstring key = (*g_apps)[row].pinKey;
    bool pinned = !(*g_apps)[row].pinned;
    BOOL saved = pinned ? Wh_SetIntValue(key.c_str(), 1)
                        : Wh_DeleteValue(key.c_str());
    if (!pinned) {
        // A merged row can still be pinned through its older per-output keys.
        for (const auto& legacy : (*g_apps)[row].legacyPinKeys) {
            saved |= Wh_DeleteValue(legacy.c_str());
        }
        (*g_apps)[row].legacyPinKeys.clear();
    }
    if (!saved) {
        Wh_Log(L"Mixer: could not save source pin");
        return;
    }
    for (auto& app : *g_apps) if (app.pinKey == key) app.pinned = pinned;
    std::stable_sort(g_apps->begin(), g_apps->end(), AppSortOrder);
    g_scrollRow = 0;
    SelectRow(DRAG_MASTER);
    g_hoverRow = DRAG_NONE;
    InvalidateRect(window, nullptr, FALSE);
}

bool MatchesAppName(const std::wstring& target, const std::wstring& path,
                    const std::wstring& name) {
    if (target.empty()) return false;
    if (_wcsicmp(target.c_str(), name.c_str()) == 0) return true;
    if (path.empty()) return false;
    size_t slash = path.find_last_of(L"\\/");
    const wchar_t* filename = path.c_str() + (slash == std::wstring::npos ? 0 : slash + 1);
    return _wcsicmp(target.c_str(), path.c_str()) == 0 ||
           _wcsicmp(target.c_str(), filename) == 0 ||
           _wcsicmp(target.c_str(), BaseNameWithoutExtension(path).c_str()) == 0;
}

const CustomApp* FindCustomAppInRules(const std::vector<CustomApp>& rules,
                                           const std::wstring& path,
                                           const std::wstring& name) {
    for (const auto& rule : rules) {
        if (MatchesAppName(rule.app, path, name)) return &rule;
    }
    return nullptr;
}

const CustomApp* FindCustomApp(const std::wstring& path, const std::wstring& name) {
    return FindCustomAppInRules(g_settings.customApps, path, name);
}

bool IsAppHidden(const std::wstring& path, const std::wstring& name) {
    return std::any_of(g_settings.hiddenApps.begin(), g_settings.hiddenApps.end(),
        [&](const std::wstring& target) { return MatchesAppName(target, path, name); });
}

void ForgetAppliedDefaultVolume(const std::wstring& instanceId) {
    if (instanceId.empty()) return;
    AcquireSRWLockExclusive(&g_defaultVolumeLock);
    g_appliedDefaultVolumes.erase(instanceId);
    ReleaseSRWLockExclusive(&g_defaultVolumeLock);
}

bool ApplyTrackedDefaultVolume(const std::wstring& instanceId, int percent,
                               ISimpleAudioVolume* volume) {
    if (instanceId.empty() || !volume || percent < 0 || percent > 100) return false;

    AcquireSRWLockShared(&g_defaultVolumeLock);
    auto previous = g_appliedDefaultVolumes.find(instanceId);
    bool alreadyApplied = previous != g_appliedDefaultVolumes.end() &&
                          previous->second == percent;
    ReleaseSRWLockShared(&g_defaultVolumeLock);
    if (alreadyApplied) return false;

    HRESULT result = volume->SetMasterVolume(percent / 100.0f, nullptr);
    if (FAILED(result)) return false;

    AcquireSRWLockExclusive(&g_defaultVolumeLock);
    g_appliedDefaultVolumes[instanceId] = percent;
    ReleaseSRWLockExclusive(&g_defaultVolumeLock);
    return true;
}

void QueueAudioUiRefresh(HWND window) {
    bool expected = false;
    if (!g_audioUiRefreshPosted.compare_exchange_strong(expected, true)) return;
    if (!window || !PostMessageW(window, WM_APP_AUDIO_CHANGED, 0, 0)) {
        g_audioUiRefreshPosted.store(false);
    }
}

void ApplyDefaultRuleToSession(IAudioSessionControl* control,
                               const std::vector<CustomApp>& rules) {
    if (!control) return;

    IAudioSessionControl2* control2 = nullptr;
    ISimpleAudioVolume* volume = nullptr;
    if (FAILED(control->QueryInterface(__uuidof(IAudioSessionControl2),
                                       reinterpret_cast<void**>(&control2))) ||
        FAILED(control->QueryInterface(__uuidof(ISimpleAudioVolume),
                                       reinterpret_cast<void**>(&volume))) ||
        !control2 || !volume) {
        if (control2) control2->Release();
        if (volume) volume->Release();
        return;
    }

    LPWSTR rawInstanceId = nullptr;
    std::wstring instanceId;
    if (SUCCEEDED(control2->GetSessionInstanceIdentifier(&rawInstanceId)) &&
        rawInstanceId) {
        instanceId = rawInstanceId;
    }
    if (rawInstanceId) CoTaskMemFree(rawInstanceId);

    DWORD processId = 0;
    HRESULT processResult = control2->GetProcessId(&processId);
    bool systemSounds = control2->IsSystemSoundsSession() == S_OK;
    std::wstring processPath = SUCCEEDED(processResult)
        ? GetProcessPath(processId) : std::wstring();
    if (!IsAudioEngineSession(processPath, systemSounds)) {
        std::wstring displayName = GetSessionDisplayName(
            control, processId, systemSounds, &processPath);
        const CustomApp* rule = FindCustomAppInRules(rules, processPath, displayName);
        if (rule && rule->defaultVolume >= 0) {
            ApplyTrackedDefaultVolume(instanceId, rule->defaultVolume, volume);
        } else {
            ForgetAppliedDefaultVolume(instanceId);
        }
    }

    volume->Release();
    control2->Release();
}

struct AudioNotificationContext {
    HWND window;
    HANDLE stopEvent;
    HANDLE rebuildEvent;
    HANDLE sessionEvent;
    SRWLOCK pendingLock = SRWLOCK_INIT;
    std::vector<IAudioSessionControl*> pendingSessions;
    std::vector<CustomApp> rules;
};

class AudioSessionNotification final : public IAudioSessionNotification {
public:
    explicit AudioSessionNotification(AudioNotificationContext* context)
        : m_context(context) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override {
        if (!object) return E_POINTER;
        *object = nullptr;
        if (iid == __uuidof(IUnknown) || iid == __uuidof(IAudioSessionNotification)) {
            *object = static_cast<IAudioSessionNotification*>(this);
            AddRef();
            return S_OK;
        }
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&m_references));
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG remaining = static_cast<ULONG>(InterlockedDecrement(&m_references));
        if (!remaining) delete this;
        return remaining;
    }

    HRESULT STDMETHODCALLTYPE OnSessionCreated(IAudioSessionControl* newSession) override {
        if (!newSession || !m_context) return S_OK;

        newSession->AddRef();
        AcquireSRWLockExclusive(&m_context->pendingLock);
        m_context->pendingSessions.push_back(newSession);
        ReleaseSRWLockExclusive(&m_context->pendingLock);
        SetEvent(m_context->sessionEvent);
        return S_OK;
    }

private:
    ~AudioSessionNotification() = default;
    LONG m_references = 1;
    AudioNotificationContext* m_context;
};

// Generic IMMNotificationClient with two optional sinks: an event for the
// background audio-notification thread, and a window for the UI thread.
// Construct with either; the other sink stays unused.
class EndpointNotification final : public IMMNotificationClient {
public:
    explicit EndpointNotification(HANDLE rebuildEvent)
        : m_rebuildEvent(rebuildEvent) {}

    void SetWindow(HWND window) { m_window.store(window); }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override {
        if (!object) return E_POINTER;
        *object = nullptr;
        if (iid == __uuidof(IUnknown) || iid == __uuidof(IMMNotificationClient)) {
            *object = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&m_references));
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG remaining = static_cast<ULONG>(InterlockedDecrement(&m_references));
        if (!remaining) delete this;
        return remaining;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override {
        SignalRebuild();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override {
        SignalRebuild();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override {
        SignalRebuild();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole,
                                                     LPCWSTR) override {
        if (flow == eRender || flow == eAll) SignalRebuild();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;
    }

private:
    ~EndpointNotification() = default;

    void SignalRebuild() {
        if (m_rebuildEvent) SetEvent(m_rebuildEvent);
        HWND window = m_window.load();
        if (window) PostMessageW(window, WM_APP_DEFAULT_OUTPUT_CHANGED, 0, 0);
    }

    LONG m_references = 1;
    HANDLE m_rebuildEvent = nullptr;
    std::atomic<HWND> m_window{nullptr};
};

EndpointNotification* g_uiEndpointNotification = nullptr;

struct AudioSessionWatcher {
    IAudioSessionManager2* manager = nullptr;
    AudioSessionNotification* notification = nullptr;

    ~AudioSessionWatcher() {
        if (manager && notification) {
            manager->UnregisterSessionNotification(notification);
        }
        if (notification) notification->Release();
        if (manager) manager->Release();
    }
};

void PrimeSessionManager(IAudioSessionManager2* manager,
                         const std::vector<CustomApp>& rules) {
    IAudioSessionEnumerator* sessions = nullptr;
    if (FAILED(manager->GetSessionEnumerator(&sessions)) || !sessions) return;

    int count = 0;
    if (SUCCEEDED(sessions->GetCount(&count))) {
        for (int i = 0; i < count; ++i) {
            IAudioSessionControl* control = nullptr;
            if (SUCCEEDED(sessions->GetSession(i, &control)) && control) {
                ApplyDefaultRuleToSession(control, rules);
                control->Release();
            }
        }
    }
    sessions->Release();
}

void RebuildAudioSessionWatchers(
        IMMDeviceEnumerator* enumerator, AudioNotificationContext* context,
        std::vector<std::unique_ptr<AudioSessionWatcher>>& watchers) {
    watchers.clear();

    IMMDeviceCollection* devices = nullptr;
    HRESULT hr = enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &devices);
    if (FAILED(hr) || !devices) {
        Wh_Log(L"Mixer: notification endpoint enumeration failed: 0x%08lX",
               static_cast<unsigned long>(hr));
        return;
    }

    UINT count = 0;
    if (FAILED(devices->GetCount(&count))) count = 0;
    for (UINT i = 0; i < count; ++i) {
        IMMDevice* device = nullptr;
        if (FAILED(devices->Item(i, &device)) || !device) continue;

        IAudioSessionManager2* manager = nullptr;
        hr = device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_INPROC_SERVER,
                              nullptr, reinterpret_cast<void**>(&manager));
        device->Release();
        if (FAILED(hr) || !manager) continue;

        auto* notification = new AudioSessionNotification(context);
        hr = manager->RegisterSessionNotification(notification);
        if (FAILED(hr)) {
            notification->Release();
            manager->Release();
            continue;
        }

        auto watcher = std::make_unique<AudioSessionWatcher>();
        watcher->manager = manager;
        watcher->notification = notification;
        PrimeSessionManager(manager, context->rules);
        watchers.push_back(std::move(watcher));
    }
    devices->Release();
}

void DrainPendingAudioSessions(AudioNotificationContext* context, bool applyRules) {
    std::vector<IAudioSessionControl*> pending;
    AcquireSRWLockExclusive(&context->pendingLock);
    pending.swap(context->pendingSessions);
    ReleaseSRWLockExclusive(&context->pendingLock);

    for (IAudioSessionControl* control : pending) {
        if (applyRules) {
            ApplyDefaultRuleToSession(control, context->rules);
        }
        control->Release();
    }

    if (applyRules && !pending.empty()) {
        QueueAudioUiRefresh(context->window);
    }
}

DWORD WINAPI AudioNotificationThreadProc(LPVOID parameter) {
    std::unique_ptr<AudioNotificationContext> context(
        static_cast<AudioNotificationContext*>(parameter));
    HRESULT comResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(comResult)) {
        Wh_Log(L"Mixer: audio notification COM initialization failed: 0x%08lX",
               static_cast<unsigned long>(comResult));
        return 1;
    }

    IMMDeviceEnumerator* enumerator = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_INPROC_SERVER,
                                  __uuidof(IMMDeviceEnumerator),
                                  reinterpret_cast<void**>(&enumerator));
    if (FAILED(hr) || !enumerator) {
        Wh_Log(L"Mixer: audio notification device enumerator failed: 0x%08lX",
               static_cast<unsigned long>(hr));
        CoUninitialize();
        return 1;
    }

    auto* endpointNotification = new EndpointNotification(context->rebuildEvent);
    bool endpointRegistered = SUCCEEDED(
        enumerator->RegisterEndpointNotificationCallback(endpointNotification));
    if (!endpointRegistered) {
        Wh_Log(L"Mixer: endpoint notification registration failed");
    }

    std::vector<std::unique_ptr<AudioSessionWatcher>> watchers;
    RebuildAudioSessionWatchers(enumerator, context.get(), watchers);

    HANDLE events[] = {
        context->stopEvent, context->rebuildEvent, context->sessionEvent};
    while (true) {
        DWORD wait = WaitForMultipleObjects(3, events, FALSE, INFINITE);
        if (wait == WAIT_OBJECT_0) break;
        if (wait == WAIT_OBJECT_0 + 1) {
            RebuildAudioSessionWatchers(enumerator, context.get(), watchers);
            QueueAudioUiRefresh(context->window);
            continue;
        }
        if (wait == WAIT_OBJECT_0 + 2) {
            DrainPendingAudioSessions(context.get(), true);
            continue;
        }
        break;
    }

    watchers.clear();
    DrainPendingAudioSessions(context.get(), false);
    if (endpointRegistered) {
        enumerator->UnregisterEndpointNotificationCallback(endpointNotification);
    }
    endpointNotification->Release();
    enumerator->Release();
    CoUninitialize();
    return 0;
}

bool StopDefaultVolumeNotifications() {
    if (!g_audioNotificationThread) return true;

    if (g_audioNotificationStopEvent) SetEvent(g_audioNotificationStopEvent);
    DWORD wait = WaitForSingleObject(g_audioNotificationThread, 5000);
    if (wait != WAIT_OBJECT_0) {
        Wh_Log(L"Mixer: audio notification thread did not stop in time");
        return false;
    }

    CloseHandle(g_audioNotificationThread);
    g_audioNotificationThread = nullptr;
    if (g_audioNotificationStopEvent) {
        CloseHandle(g_audioNotificationStopEvent);
        g_audioNotificationStopEvent = nullptr;
    }
    if (g_audioNotificationRebuildEvent) {
        CloseHandle(g_audioNotificationRebuildEvent);
        g_audioNotificationRebuildEvent = nullptr;
    }
    if (g_audioNotificationSessionEvent) {
        CloseHandle(g_audioNotificationSessionEvent);
        g_audioNotificationSessionEvent = nullptr;
    }
    g_audioUiRefreshPosted.store(false);
    return true;
}

void StartDefaultVolumeNotifications(HWND window) {
    if (!HasDefaultVolumeRules() || g_audioNotificationThread) return;

    g_audioNotificationStopEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_audioNotificationRebuildEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_audioNotificationSessionEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_audioNotificationStopEvent || !g_audioNotificationRebuildEvent ||
        !g_audioNotificationSessionEvent) {
        Wh_Log(L"Mixer: could not create audio notification events");
        if (g_audioNotificationStopEvent) CloseHandle(g_audioNotificationStopEvent);
        if (g_audioNotificationRebuildEvent) CloseHandle(g_audioNotificationRebuildEvent);
        if (g_audioNotificationSessionEvent) CloseHandle(g_audioNotificationSessionEvent);
        g_audioNotificationStopEvent = nullptr;
        g_audioNotificationRebuildEvent = nullptr;
        g_audioNotificationSessionEvent = nullptr;
        return;
    }

    auto* context = new AudioNotificationContext;
    context->window = window;
    context->stopEvent = g_audioNotificationStopEvent;
    context->rebuildEvent = g_audioNotificationRebuildEvent;
    context->sessionEvent = g_audioNotificationSessionEvent;
    context->rules = g_settings.customApps;
    g_audioNotificationThread = CreateThread(
        nullptr, 0, AudioNotificationThreadProc, context, 0, nullptr);
    if (!g_audioNotificationThread) {
        Wh_Log(L"Mixer: could not start audio notification thread, error %lu",
               GetLastError());
        delete context;
        CloseHandle(g_audioNotificationStopEvent);
        CloseHandle(g_audioNotificationRebuildEvent);
        CloseHandle(g_audioNotificationSessionEvent);
        g_audioNotificationStopEvent = nullptr;
        g_audioNotificationRebuildEvent = nullptr;
        g_audioNotificationSessionEvent = nullptr;
    }
}

void ApplyDefaultVolume(const CustomApp* rule, const std::wstring& instanceId,
                        ISimpleAudioVolume* volume) {
    if (instanceId.empty()) return;
    if (!rule || rule->defaultVolume < 0) {
        ForgetAppliedDefaultVolume(instanceId);
        return;
    }
    ApplyTrackedDefaultVolume(instanceId, rule->defaultVolume, volume);
}

void PruneDefaultVolumes(bool completeScan) {
    // An unavailable device/service is not evidence that a session ended.
    if (!completeScan) return;
    AcquireSRWLockExclusive(&g_defaultVolumeLock);
    for (auto it = g_appliedDefaultVolumes.begin(); it != g_appliedDefaultVolumes.end();) {
        if (!g_liveDefaultSessions.count(it->first)) it = g_appliedDefaultVolumes.erase(it);
        else ++it;
    }
    ReleaseSRWLockExclusive(&g_defaultVolumeLock);
}

bool AppendDeviceSessions(IMMDevice* device, bool isDefault, bool diagnostics,
                          bool buildRows,
                          std::unordered_map<std::wstring, size_t>& groups) {
    std::wstring endpointName = ReadEndpointName(device);
    std::wstring endpointId = endpointName;
    LPWSTR rawEndpointId = nullptr;
    if (SUCCEEDED(device->GetId(&rawEndpointId)) && rawEndpointId) endpointId = rawEndpointId;
    if (rawEndpointId) CoTaskMemFree(rawEndpointId);
    IAudioSessionManager2* manager = nullptr;
    HRESULT hr = device->Activate(__uuidof(IAudioSessionManager2),
                                  CLSCTX_INPROC_SERVER, nullptr,
                                  reinterpret_cast<void**>(&manager));
    if (FAILED(hr) || !manager) {
        if (diagnostics) {
            Wh_Log(L"Mixer: session manager failed for '%s': 0x%08lX",
                   endpointName.c_str(), static_cast<unsigned long>(hr));
        }
        return false;
    }

    IAudioSessionEnumerator* sessions = nullptr;
    hr = manager->GetSessionEnumerator(&sessions);
    manager->Release();
    if (FAILED(hr) || !sessions) {
        if (diagnostics) {
            Wh_Log(L"Mixer: session enumeration failed for '%s': 0x%08lX",
                   endpointName.c_str(), static_cast<unsigned long>(hr));
        }
        return false;
    }

    int count = 0;
    hr = sessions->GetCount(&count);
    bool complete = SUCCEEDED(hr);
    if (diagnostics) {
        Wh_Log(L"Mixer: output '%s', default=%d, sessions=%d, result=0x%08lX",
               endpointName.c_str(), isDefault, count,
               static_cast<unsigned long>(hr));
    }
    for (int i = 0; i < count; i++) {
        IAudioSessionControl* control = nullptr;
        if (FAILED(sessions->GetSession(i, &control)) || !control) {
            complete = false;
            continue;
        }

        AudioSessionState state = AudioSessionStateExpired;
        if (FAILED(control->GetState(&state))) complete = false;
        if (state == AudioSessionStateExpired) {
            control->Release();
            continue;
        }

        IAudioSessionControl2* control2 = nullptr;
        ISimpleAudioVolume* volume = nullptr;
        if (FAILED(control->QueryInterface(__uuidof(IAudioSessionControl2),
                                           reinterpret_cast<void**>(&control2))) ||
            FAILED(control->QueryInterface(__uuidof(ISimpleAudioVolume),
                                           reinterpret_cast<void**>(&volume))) ||
            !control2 || !volume) {
            complete = false;
            if (control2) {
                control2->Release();
            }
            if (volume) {
                volume->Release();
            }
            control->Release();
            continue;
        }

        DWORD processId = 0;
        HRESULT processResult = control2->GetProcessId(&processId);
        bool systemSounds = control2->IsSystemSoundsSession() == S_OK;
        std::wstring processPath = SUCCEEDED(processResult)
            ? GetProcessPath(processId) : std::wstring();
        if (IsAudioEngineSession(processPath, systemSounds)) {
            if (diagnostics) {
                Wh_Log(L"Mixer: hiding audio engine session, PID=%lu, output='%s'",
                       processId, endpointName.c_str());
            }
            volume->Release();
            control2->Release();
            control->Release();
            continue;
        }

        std::wstring displayName = GetSessionDisplayName(control, processId,
                                                         systemSounds, &processPath);
        // A name the session supplied beats the executable-name fallback.
        int namePriority =
            displayName != BaseNameWithoutExtension(processPath) ? 1 : 0;
        // Like the Windows volume mixer, show one row per app: sessions of
        // the same executable are merged, including across outputs, where
        // audio routers leave idle duplicates behind. System sounds, sessions
        // without a readable path, and everything when showAllSessions is on,
        // stay scoped to their own output.
        bool scoped = g_settings.showAllSessions || systemSounds ||
                      processPath.empty();
        std::wstring outputPinKey =
            SourcePinKey(processPath, displayName, endpointId, systemSounds);
        std::wstring pinKey = scoped
            ? outputPinKey : SourcePinKey(processPath, displayName, L"", false);
        bool pinned = buildRows && Wh_GetIntValue(pinKey.c_str(), 0) != 0;
        bool legacyPinned = buildRows && !scoped &&
                            Wh_GetIntValue(outputPinKey.c_str(), 0) != 0;
        LPWSTR rawInstanceId = nullptr;
        std::wstring instanceId;
        if (SUCCEEDED(control2->GetSessionInstanceIdentifier(&rawInstanceId)) &&
            rawInstanceId) {
            instanceId = rawInstanceId;
        }
        if (rawInstanceId) {
            CoTaskMemFree(rawInstanceId);
        }
        if (instanceId.empty()) complete = false;
        else g_liveDefaultSessions.insert(instanceId);
        bool hidden = IsAppHidden(processPath, displayName) ||
                      g_temporarilyHiddenSources.count(pinKey) != 0;
        const CustomApp* custom = FindCustomApp(processPath, displayName);
        ApplyDefaultVolume(custom, instanceId, volume);
        // Build identity before applying the alias, so renaming keeps pins and
        // keyboard selection attached to the original source.
        if (custom && !custom->displayName.empty()) {
            displayName = custom->displayName;
            namePriority = 2;
        }
        bool include = ShouldIncludeSession(state, instanceId, isDefault);
        if (!buildRows) {
            volume->Release();
            control2->Release();
            control->Release();
            continue;
        }

        // The pin key already identifies the executable, per output when the
        // row is scoped. Sessions without a readable path are only grouped by
        // process, and are never merged into System sounds.
        std::wstring groupKey = pinKey;
        if (!systemSounds && processPath.empty()) {
            groupKey = (SUCCEEDED(processResult) && processId
                ? L"pid:" + std::to_wstring(processId)
                : L"session:" + std::to_wstring(i)) + L"|" + endpointId;
        }

        // Every session joins its row, so the slider also reaches sessions
        // that would not be listed on their own. Rows nothing qualifies are
        // dropped once all outputs are scanned.
        auto existing = groups.find(groupKey);
        if (existing == groups.end()) {
            AppSession created;
            created.processId = processId;
            created.executablePath = processPath;
            created.pinKey = pinKey;
            created.systemSounds = systemSounds;
            if (diagnostics) {
                Wh_Log(L"Mixer: app '%s', PID=%lu, active=%d, output='%s'",
                       displayName.c_str(), processId,
                       state == AudioSessionStateActive, endpointName.c_str());
            }
            existing = groups.emplace(groupKey, g_apps->size()).first;
            g_apps->push_back(std::move(created));
        }
        AppSession& app = (*g_apps)[existing->second];
        app.listed |= include || pinned || legacyPinned;
        app.hidden |= hidden;
        app.pinned |= pinned || legacyPinned;
        if (legacyPinned) app.legacyPinKeys.push_back(std::move(outputPinKey));
        app.active |= state == AudioSessionStateActive;
        if (namePriority > app.namePriority) {
            app.namePriority = namePriority;
            app.name = displayName;
            if (scoped && !isDefault) {
                app.name += L" [" + endpointName + L"]";
            }
        }
        // Show the level of the session that is most likely audible.
        int levelPriority = state == AudioSessionStateActive ? 2
                            : isDefault ? 1 : 0;
        if (levelPriority > app.levelPriority) {
            app.levelPriority = levelPriority;
            volume->GetMasterVolume(&app.volume);
            BOOL muted = FALSE;
            volume->GetMute(&muted);
            app.muted = muted != FALSE;
        }
        app.volumeControls.push_back(volume);

        IAudioMeterInformation* meter = nullptr;
        if (SUCCEEDED(control->QueryInterface(__uuidof(IAudioMeterInformation),
                                              reinterpret_cast<void**>(&meter))) &&
            meter) {
            app.meters.push_back(meter);
        }

        control2->Release();
        control->Release();
    }
    sessions->Release();
    return complete;
}

void ClampPageOffset();

void RefreshMasterIcons(HWND hWnd, bool force = false);

void RefreshAudioSessions(HWND hWnd, bool diagnostics = false) {
    if (g_dragRow != DRAG_NONE || g_volumeEntry || g_sourceMenuOpen) {
        return;
    }

    bool buildRows = IsWindowVisible(hWnd) || diagnostics;
    g_liveSessions.clear();
    g_liveDefaultSessions.clear();
    ReleaseAudioData();
    IMMDeviceEnumerator* enumerator = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_INPROC_SERVER,
                                  __uuidof(IMMDeviceEnumerator),
                                  reinterpret_cast<void**>(&enumerator));
    if (FAILED(hr) || !enumerator) {
        if (diagnostics) {
            Wh_Log(L"Mixer: device enumeration failed: 0x%08lX",
                   static_cast<unsigned long>(hr));
        }
        RestoreSelectedRow();
        ClampPageOffset();
        InvalidateRect(hWnd, nullptr, FALSE);
        return;
    }

    std::wstring defaultId;
    IMMDevice* defaultDevice = nullptr;
    if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(
            eRender, eMultimedia, &defaultDevice)) && defaultDevice) {
        LPWSTR id = nullptr;
        if (SUCCEEDED(defaultDevice->GetId(&id)) && id) {
            defaultId = id;
            CoTaskMemFree(id);
        }
        // The helper releases any previous binding (via ReleaseAudioData
        // above) and re-registers the endpoint callback against this window.
        BindDefaultEndpointVolumeFromDevice(defaultDevice, hWnd);
    }

    bool completeScan = true;
    std::unordered_map<std::wstring, size_t> groups;
    IMMDeviceCollection* devices = nullptr;
    hr = enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &devices);
    if (SUCCEEDED(hr) && devices) {
        UINT count = 0;
        if (FAILED(devices->GetCount(&count))) completeScan = false;
        if (diagnostics) {
            Wh_Log(L"Mixer: scanning %u active playback outputs", count);
        }
        for (UINT i = 0; i < count; ++i) {
            IMMDevice* device = nullptr;
            if (FAILED(devices->Item(i, &device)) || !device) {
                completeScan = false;
                continue;
            }
            LPWSTR id = nullptr;
            bool isDefault = false;
            if (SUCCEEDED(device->GetId(&id)) && id) {
                isDefault = !defaultId.empty() && defaultId == id;
                CoTaskMemFree(id);
            }
            if (!AppendDeviceSessions(device, isDefault, diagnostics, buildRows,
                                      groups)) {
                completeScan = false;
            }
            device->Release();
        }
        devices->Release();
    } else {
        completeScan = false;
        if (diagnostics) {
            Wh_Log(L"Mixer: playback collection failed: 0x%08lX",
                   static_cast<unsigned long>(hr));
        }
        // Preserve default-device functionality if collection enumeration fails.
        if (defaultDevice) {
            AppendDeviceSessions(defaultDevice, true, diagnostics, buildRows,
                                 groups);
        }
    }
    if (defaultDevice) {
        defaultDevice->Release();
    }
    enumerator->Release();

    PruneDefaultVolumes(completeScan);
    g_liveDefaultSessions.clear();
    PrunePlaybackHistory();

    std::erase_if(*g_apps, [](const AppSession& app) {
        return !app.listed || app.hidden;
    });
    for (auto& app : *g_apps) {
        app.icon = GetExecutableIcon(app.executablePath);
    }
    std::stable_sort(g_apps->begin(), g_apps->end(), AppSortOrder);

    RestoreSelectedRow();
    g_audioAvailable = g_endpointVolume != nullptr || !g_apps->empty();
    ClampPageOffset();
    RefreshMasterIcons(hWnd);
    InvalidateRect(hWnd, nullptr, FALSE);
}

bool EnsureDefaultEndpointVolume() {
    if (g_endpointVolume) {
        return true;
    }
    // Nothing is bound yet. Bind through the helper so the callback goes to
    // the current window.
    return BindDefaultEndpointVolume(g_hWnd.load());
}

float GetMasterVolume() {
    float value = 0.0f;
    if (EnsureDefaultEndpointVolume()) {
        g_endpointVolume->GetMasterVolumeLevelScalar(&value);
    }
    return value;
}

bool GetMasterMuted() {
    BOOL muted = FALSE;
    if (EnsureDefaultEndpointVolume()) {
        g_endpointVolume->GetMute(&muted);
    }
    return muted != FALSE;
}

float GetAppPeak(const AppSession& app) {
    float peak = 0.0f;
    for (auto* meter : app.meters) {
        float value = 0.0f;
        if (SUCCEEDED(meter->GetPeakValue(&value))) {
            peak = std::max(peak, value);
        }
    }
    return peak;
}

void SetRowVolume(int row, float value) {
    value = ClampVolume(value);
    if (row == DRAG_MASTER) {
        if (g_endpointVolume) {
            g_endpointVolume->SetMasterVolumeLevelScalar(value, nullptr);
            if (value > 0.0f) {
                g_endpointVolume->SetMute(FALSE, nullptr);
            }
            RefreshMasterIcons(g_hWnd.load(), false);
        }
        return;
    }

    if (row < 0 || row >= static_cast<int>(g_apps->size())) {
        return;
    }
    AppSession& app = (*g_apps)[row];
    for (auto* control : app.volumeControls) {
        control->SetMasterVolume(value, nullptr);
        if (value > 0.0f) {
            control->SetMute(FALSE, nullptr);
        }
    }
    app.volume = value;
    if (value > 0.0f) {
        app.muted = false;
    }
}

void ToggleRowMute(int row) {
    if (row == DRAG_MASTER) {
        if (EnsureDefaultEndpointVolume()) {
            bool muted = GetMasterMuted();
            g_endpointVolume->SetMute(!muted, nullptr);
            RefreshMasterIcons(g_hWnd.load(), false);
            InvalidateRect(g_hWnd.load(), nullptr, FALSE);
        }
        return;
    }

    if (row < 0 || row >= static_cast<int>(g_apps->size())) {
        return;
    }
    AppSession& app = (*g_apps)[row];
    bool newMuted = !app.muted;
    for (auto* control : app.volumeControls) {
        control->SetMute(newMuted, nullptr);
    }
    app.muted = newMuted;
}

enum class VolumeInput { Release, Keys, Wheel };

// Like the Windows volume slider, beeps once a change is done. The beep plays
// through System sounds, so only that row and master volume set its loudness.
void PlayVolumeSound(int row, VolumeInput input) {
    if (!g_settings.volumeSound ||
        (input == VolumeInput::Wheel && !g_settings.volumeSoundOnWheel)) return;
    if (row != DRAG_MASTER &&
        (row < 0 || row >= static_cast<int>(g_apps->size()) ||
         !(*g_apps)[row].systemSounds)) return;
    HWND window = g_hWnd.load();
    if (input == VolumeInput::Release) {
        KillTimer(window, TIMER_VOLUME_SOUND);
        MessageBeep(MB_OK);
        return;
    }
    // Each notch or key repeat restarts the wait, so one beep follows the last.
    SetTimer(window, TIMER_VOLUME_SOUND, 200, nullptr);
}

bool IsCompact() {
    return g_settings.compactMode;
}

// The margin around the picker and the rows. Compact mode keeps it tight.
int Edge() {
    return Scale(IsCompact() ? 6 : 12);
}

// In the Windows 10 style, rows reach the window's sides, so the margin
// around them is gone, and their contents move this much closer to the
// sides. Compact mode is tight already.
int SideTrim() {
    return IsWindows10Style() && !IsCompact() ? Scale(8) : 0;
}

// With the side margin trimmed, the header moves up as much, so the title is
// about as far from the top as from the side.
int TopTrim() {
    return SideTrim() ? Scale(6) : 0;
}

int HeaderHeight() {
    // In compact mode, the picker ends 4 pixels above the master row.
    return Scale(IsCompact() ? 38 : 82) - TopTrim();
}

int RowHeight() {
    // Compact Windows 10 rows are taller to fit the bar-shaped thumb.
    if (IsCompact()) return Scale(IsWindows10Style() ? 56 : 48);
    return Scale(62);
}

// Between master volume and the apps, with a faint line halfway.
int SectionGap() {
    return Scale(10);
}

int FooterHeight(bool paged) {
    // Without page buttons, the footer leaves as much room under the last
    // row as there is beside the rows: the footer plus the 2 a row ends short.
    // In the Windows 10 style, where rows reach the sides, the last one
    // reaches the bottom too: the footer takes back those 2.
    if (!paged && IsWindows10Style()) return -Scale(2);
    if (IsCompact()) {
        return Scale(paged ? 36 : 4);
    }
    return Scale(paged ? 48 : 10);
}

int RowTop(int visibleRow) {
    return HeaderHeight() + visibleRow * RowHeight() +
           (visibleRow > 0 ? SectionGap() : 0);
}

int PopupWidth() {
    return Scale(IsCompact() ? 360 : 400);
}

RECT TitleRect(int width) {
    return {Scale(24) - SideTrim(), Scale(11) - TopTrim(), width - Scale(60) + SideTrim(),
            Scale(39) - TopTrim()};
}

// Empty when the close button is turned off.
RECT CloseButtonRect(int width) {
    if (!g_settings.closeButton) return {};
    if (IsCompact()) {
        // A square as tall as the picker, at the same margin from the edge.
        return {width - Scale(34), Scale(6), width - Scale(6), Scale(34)};
    }
    // Centered over the arrow of the output picker below.
    return {width - Scale(47) + SideTrim(), Scale(9) - TopTrim(), width - Scale(15) + SideTrim(),
            Scale(41) - TopTrim()};
}

RECT OutputPickerRect(int width) {
    if (IsCompact()) {
        // As far from the top edge as from the side. Without the close
        // button, it takes the button's place too.
        return {Scale(6), Scale(6), width - Scale(g_settings.closeButton ? 38 : 6),
                Scale(34)};
    }
    return {Scale(12) - SideTrim(), Scale(44) - TopTrim(), width - Scale(12) + SideTrim(),
            Scale(74) - TopTrim()};
}

RECT DeviceNameRect(int width) {
    RECT picker = OutputPickerRect(width);
    return {picker.left + Scale(34), picker.top,
            picker.right - Scale(34), picker.bottom};
}

int PageSize() {
    return std::min(g_settings.maxVisibleApps, g_availableAppRows);
}

int AppRowsForHeight(int availableHeight) {
    int fixedHeight = HeaderHeight() + RowHeight() + SectionGap() +
                      FooterHeight(true);
    return ClampInt((availableHeight - fixedHeight) / RowHeight(), 1, 15);
}

int PageCount() {
    return std::max(1, (static_cast<int>(g_apps->size()) +
                       PageSize() - 1) / PageSize());
}

void ClampPageOffset() {
    int page = ClampInt(g_scrollRow / PageSize(), 0, PageCount() - 1);
    g_scrollRow = page * PageSize();
    if (g_settings.keyboardControls && g_selectedRow >= 0) {
        g_scrollRow = (g_selectedRow / PageSize()) * PageSize();
    }
}

void ChangePage(HWND window, int delta) {
    CancelNameTooltip(window);
    if (g_dragRow != DRAG_NONE || g_volumeEntry || PageCount() <= 1) return;
    int pages = PageCount();
    int page = (g_scrollRow / PageSize() + delta % pages + pages) % pages;
    g_scrollRow = page * PageSize();
    SelectRow(g_scrollRow);
    g_hoverRow = DRAG_NONE;
    InvalidateRect(window, nullptr, FALSE);
}

int VisibleAppCount() {
    return std::min(std::max(0, static_cast<int>(g_apps->size()) - g_scrollRow),
                    PageSize());
}

int PopupHeight() {
    int slots = std::max(1, std::min(static_cast<int>(g_apps->size()),
                                   PageSize()));
    return HeaderHeight() + RowHeight() * (1 + slots) + SectionGap() +
           FooterHeight(PageCount() > 1);
}

RECT PageButtonRect(bool next, const RECT& client) {
    if (IsCompact()) {
        int left = next ? client.right - Scale(114) : Scale(14);
        return {left, client.bottom - Scale(34), left + Scale(100),
                client.bottom - Scale(6)};
    }
    int left = next ? client.right - Scale(120) + SideTrim() : Scale(20) - SideTrim();
    return {left, client.bottom - Scale(44), left + Scale(100),
            client.bottom - Scale(12)};
}

RECT IconTileRectForRow(int visibleRow) {
    int top = RowTop(visibleRow);
    if (IsCompact()) {
        int offset = Scale(IsWindows10Style() ? 12 : 8);
        return {Scale(16), top + offset, Scale(46), top + offset + Scale(30)};
    }
    return {Scale(22) - SideTrim(), top + Scale(12), Scale(58) - SideTrim(), top + Scale(48)};
}

RECT PercentRectForRow(int visibleRow, int clientWidth);

RECT NameRectForRow(int visibleRow, int clientWidth) {
    int top = RowTop(visibleRow);
    // Without mute buttons the name runs up to the percentage.
    int right = g_settings.muteWithIcon
        ? PercentRectForRow(visibleRow, clientWidth).left - Scale(8)
        : clientWidth - Scale(IsCompact() ? 126 : 132) + SideTrim();
    if (IsCompact()) {
        return {Scale(56), top + Scale(2), right, top + Scale(26)};
    }
    return {Scale(68) - SideTrim(), top + Scale(7), right, top + Scale(31)};
}

RECT PercentRectForRow(int visibleRow, int clientWidth) {
    int top = RowTop(visibleRow);
    if (g_settings.muteWithIcon) {
        // Master volume lines up with the end of its slider; apps leave room
        // for the pin.
        int right = clientWidth - Scale(IsCompact() ? (visibleRow ? 44 : 22)
                                                    : (visibleRow ? 60 : 28)) +
                    SideTrim();
        int offset = Scale(IsCompact() ? 2 : 7);
        return {right - Scale(48), top + offset, right, top + offset + Scale(24)};
    }
    if (IsCompact()) {
        if (visibleRow == 0) {
            return {clientWidth - Scale(94), top + Scale(2),
                    clientWidth - Scale(44), top + Scale(26)};
        }
        return {clientWidth - Scale(118), top + Scale(2),
                clientWidth - Scale(70), top + Scale(26)};
    }
    return {clientWidth - Scale(124) + SideTrim(), top + Scale(7),
            clientWidth - Scale(78) + SideTrim(), top + Scale(31)};
}

RECT SliderRectForRow(int visibleRow, int clientWidth) {
    int top = RowTop(visibleRow);
    if (IsCompact()) {
        int offset = Scale(IsWindows10Style() ? 36 : 30);
        return {Scale(56), top + offset, clientWidth - Scale(22),
                top + offset + Scale(8)};
    }
    return {Scale(68) - SideTrim(), top + Scale(38),
            clientWidth - Scale(g_settings.muteWithIcon ? 28 : 78) + SideTrim(), top + Scale(46)};
}

// Empty when the icons mute instead.
RECT MuteRectForRow(int visibleRow, int clientWidth) {
    int top = RowTop(visibleRow);
    if (g_settings.muteWithIcon) return {};
    if (IsCompact()) {
        return {clientWidth - Scale(40), top + Scale(2),
                clientWidth - Scale(16), top + Scale(26)};
    }
    return {clientWidth - Scale(58) + SideTrim(), top + Scale(visibleRow ? 28 : 12),
            clientWidth - Scale(22) + SideTrim(), top + Scale(visibleRow ? 58 : 48)};
}

RECT PinRectForRow(int visibleRow, int clientWidth) {
    int top = RowTop(visibleRow);
    if (g_settings.muteWithIcon) {
        // In the mute button's place, level with the name.
        if (IsCompact()) {
            return {clientWidth - Scale(40), top + Scale(2),
                    clientWidth - Scale(16), top + Scale(26)};
        }
        return {clientWidth - Scale(56) + SideTrim(), top + Scale(5),
                clientWidth - Scale(24) + SideTrim(), top + Scale(33)};
    }
    if (IsCompact()) {
        return {clientWidth - Scale(66), top + Scale(2),
                clientWidth - Scale(42), top + Scale(26)};
    }
    return {clientWidth - Scale(56) + SideTrim(), top + Scale(1),
            clientWidth - Scale(24) + SideTrim(), top + Scale(28)};
}

// Outer thumb size in pixels: the round Windows 11 thumb, border included, or
// the bar-shaped Windows 10 one.
float SliderThumbWidth() {
    return (IsWindows10Style() ? 8.0f : 20.0f) * g_dpi / 96.0f;
}

float SliderThumbHeight() {
    return (IsWindows10Style() ? 24.0f : 20.0f) * g_dpi / 96.0f;
}

// Distance from either end of the rail to the thumb's center at 0% and 100%.
// As in the native sliders, the thumb stays within the rail instead of being
// centered on its ends. The solid surface of the Windows 11 thumb still
// overlaps each end by a pixel, so no sliver of the rail shows through its
// translucent border.
float SliderThumbInset() {
    float half = SliderThumbWidth() * 0.5f;
    return IsWindows10Style() ? half : half - 2.0f * g_dpi / 96.0f;
}

// Horizontal center of the thumb for a volume in the 0 to 1 range.
float SliderThumbCenter(const RECT& slider, float volume) {
    float inset = SliderThumbInset();
    float travel = std::max(
        0.0f, static_cast<float>(slider.right - slider.left) - 2.0f * inset);
    return slider.left + inset + travel * ClampVolume(volume);
}

bool SliderThumbContains(const RECT& slider, float volume, POINT point) {
    float dx = point.x + 0.5f - SliderThumbCenter(slider, volume);
    float dy = point.y + 0.5f - (slider.top + slider.bottom) * 0.5f;
    if (IsWindows10Style()) {
        // The bar is narrow, so allow a little slack on either side.
        return std::abs(dx) <= SliderThumbWidth() * 0.5f + 2.0f * g_dpi / 96.0f &&
               std::abs(dy) <= SliderThumbHeight() * 0.5f;
    }
    float radius = SliderThumbWidth() * 0.5f;
    return dx * dx + dy * dy <= radius * radius;
}

RECT SliderHitRect(int visibleRow, int clientWidth) {
    RECT rect = SliderRectForRow(visibleRow, clientWidth);
    int vertical = IsCompact() ? 8 : 12;
    InflateRect(&rect, Scale(10), Scale(vertical));
    return rect;
}

int RowFromPoint(POINT point) {
    if (point.y < HeaderHeight()) {
        return DRAG_NONE;
    }
    int relative = point.y - HeaderHeight();
    int visibleRow = 0;
    if (relative >= RowHeight()) {
        if (relative < RowHeight() + SectionGap()) {
            return DRAG_NONE;
        }
        visibleRow = 1 + (relative - RowHeight() - SectionGap()) / RowHeight();
    }
    if (visibleRow > VisibleAppCount()) {
        return DRAG_NONE;
    }
    if (visibleRow == 0) {
        return DRAG_MASTER;
    }
    int appIndex = g_scrollRow + visibleRow - 1;
    return appIndex >= 0 && appIndex < static_cast<int>(g_apps->size())
               ? appIndex
               : DRAG_NONE;
}

int VisibleRowForDataRow(int row) {
    return row == DRAG_MASTER ? 0 : row - g_scrollRow + 1;
}

// A separate owned popup keeps the native text editor visible over the
// UpdateLayeredWindow surface. Audio enumeration is paused until it closes.
bool ParseVolumePercent(const std::wstring& text, int& value) {
    if (text.empty() || text.size() > 3) return false;
    int parsed = 0;
    for (wchar_t c : text) {
        if (c < L'0' || c > L'9') return false;
        parsed = parsed * 10 + (c - L'0');
    }
    if (parsed > 100) return false;
    value = parsed;
    return true;
}

bool FinishVolumeEntry(HWND owner, bool commit, bool returnFocus) {
    if (!g_volumeEntry) return true;
    if (commit) {
        WCHAR text[32]{};
        GetWindowTextW(g_volumeEdit, text, ARRAYSIZE(text));
        int percent;
        if (!ParseVolumePercent(text, percent)) {
            MessageBeep(MB_ICONWARNING);
            SendMessageW(g_volumeEdit, EM_SETSEL, 0, -1);
            return false;
        }
        SetRowVolume(g_volumeEntryRow, percent / 100.0f);
        PlayVolumeSound(g_volumeEntryRow, VolumeInput::Release);
    }
    HWND entry = g_volumeEntry;
    g_volumeEntry = nullptr;
    g_volumeEdit = nullptr;
    g_volumeEntryRow = DRAG_NONE;
    ++g_volumeEntryGeneration;
    DestroyWindow(entry);
    if (returnFocus && IsWindowVisible(owner)) SetFocus(owner);
    InvalidateRect(owner, nullptr, FALSE);
    return true;
}

LRESULT CALLBACK VolumeEntryProc(HWND window, UINT message, WPARAM wParam,
                                 LPARAM lParam) {
    HWND owner = GetWindow(window, GW_OWNER);
    switch (message) {
        case WM_SETFOCUS:
            if (g_volumeEdit) SetFocus(g_volumeEdit);
            return 0;
        case WM_COMMAND:
            if (HIWORD(wParam) != EN_KILLFOCUS) break;
            PostMessageW(owner, WM_APP_FINISH_VOLUME_ENTRY, 0,
                         static_cast<LPARAM>(g_volumeEntryGeneration));
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                PostMessageW(owner, WM_APP_FINISH_VOLUME_ENTRY, 0,
                             static_cast<LPARAM>(g_volumeEntryGeneration));
                SetTimer(owner, TIMER_CHECK_FOCUS, 150, nullptr);
            }
            break;
        case WM_CLOSE:
            PostMessageW(owner, WM_APP_FINISH_VOLUME_ENTRY, 0,
                         static_cast<LPARAM>(g_volumeEntryGeneration));
            return 0;
        case WM_CTLCOLOREDIT: {
            HDC dc = reinterpret_cast<HDC>(wParam);
            SetTextColor(dc, g_theme.text);
            SetBkColor(dc, g_theme.panel);
            SetDCBrushColor(dc, g_theme.panel);
            return reinterpret_cast<LRESULT>(GetStockObject(DC_BRUSH));
        }
        case WM_ERASEBKGND: {
            RECT rect{};
            GetClientRect(window, &rect);
            HDC dc = reinterpret_cast<HDC>(wParam);
            SetDCBrushColor(dc, g_theme.panel);
            FillRect(dc, &rect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
            return 1;
        }
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

void BeginVolumeEntry(HWND owner, int row) {
    if (!g_settings.exactVolumeEntry || g_dragRow != DRAG_NONE ||
        (row == DRAG_MASTER && !g_endpointVolume)) return;
    FinishVolumeEntry(owner, false, false);
    RECT client{};
    GetClientRect(owner, &client);
    RECT rect = PercentRectForRow(VisibleRowForDataRow(row), client.right);
    POINT origin{rect.left, rect.top};
    ClientToScreen(owner, &origin);
    HINSTANCE instance = GetModuleHandleW(nullptr);
    g_volumeEntryRow = row;
    ++g_volumeEntryGeneration;
    g_volumeEntry = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        VOLUME_ENTRY_CLASS, L"Volume (0-100%)", WS_POPUP | WS_BORDER,
        origin.x, origin.y, rect.right - rect.left, rect.bottom - rect.top,
        owner, nullptr, instance, nullptr);
    if (!g_volumeEntry) {
        g_volumeEntryRow = DRAG_NONE;
        return;
    }
    GetClientRect(g_volumeEntry, &client);
    g_volumeEdit = CreateWindowExW(0, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | ES_CENTER | ES_NUMBER | ES_AUTOHSCROLL,
        0, 0, client.right, client.bottom,
        g_volumeEntry, nullptr, instance, nullptr);
    if (!g_volumeEdit) {
        FinishVolumeEntry(owner, false, false);
        return;
    }
    SendMessageW(g_volumeEdit, EM_SETLIMITTEXT, 16, 0);
    SendMessageW(g_volumeEdit, WM_SETFONT,
                 reinterpret_cast<WPARAM>(g_entryFont ? g_entryFont : g_bodyFont), TRUE);
    float volume = row == DRAG_MASTER ? GetMasterVolume() : (*g_apps)[row].volume;
    std::wstring text = std::to_wstring(static_cast<int>(volume * 100.0f + 0.5f));
    SetWindowTextW(g_volumeEdit, text.c_str());
    SendMessageW(g_volumeEdit, EM_SETSEL, 0, -1);
    ShowWindow(g_volumeEntry, SW_SHOW);
    SetFocus(g_volumeEdit);
}

void MoveKeyboardSelection(HWND window, int direction) {
    CancelNameTooltip(window);
    int row = g_selectedRow;
    if (row == DRAG_MASTER && direction > 0 && !g_apps->empty()) {
        row = g_scrollRow;
    } else {
        row = ClampInt(row + direction, DRAG_MASTER,
                       static_cast<int>(g_apps->size()) - 1);
    }
    SelectRow(row);
    ClampPageOffset();
    InvalidateRect(window, nullptr, FALSE);
}

bool HandleRowKey(HWND window, WPARAM key, LPARAM flags) {
    if (!g_settings.keyboardControls || g_volumeEntry || g_dragRow != DRAG_NONE ||
        (GetKeyState(VK_CONTROL) & 0x8000) || (GetKeyState(VK_MENU) & 0x8000)) {
        return false;
    }
    if (key == VK_UP || key == VK_DOWN) {
        MoveKeyboardSelection(window, key == VK_DOWN ? 1 : -1);
        return true;
    }
    if (key == VK_LEFT || key == VK_RIGHT) {
        float volume = g_selectedRow == DRAG_MASTER ? GetMasterVolume()
            : (*g_apps)[g_selectedRow].volume;
        SetRowVolume(g_selectedRow, volume +
            (key == VK_RIGHT ? 1 : -1) * g_settings.volumeStep / 100.0f);
        PlayVolumeSound(g_selectedRow, VolumeInput::Keys);
        InvalidateRect(window, nullptr, FALSE);
        return true;
    }
    if (key == 'M') {
        if (!(flags & (1LL << 30))) ToggleRowMute(g_selectedRow);
        InvalidateRect(window, nullptr, FALSE);
        return true;
    }
    return false;
}

void ApplyVolumeFromPoint(HWND hWnd, int row, int x) {
    RECT client;
    GetClientRect(hWnd, &client);
    RECT slider = SliderRectForRow(VisibleRowForDataRow(row), client.right);
    float inset = SliderThumbInset();
    float travel = static_cast<float>(slider.right - slider.left) - 2.0f * inset;
    if (travel <= 0.0f) return;
    float value = (static_cast<float>(x - slider.left) - inset) / travel;
    SetRowVolume(row, value);
    InvalidateRect(hWnd, nullptr, FALSE);
}

void FillSolidRect(HDC dc, const RECT& rect, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(dc, &rect, brush);
    DeleteObject(brush);
}

void DrawRoundedRect(HDC dc, const RECT& rect, int radius, COLORREF color) {
    if (radius <= 0) {
        // Unlike RoundRect with a null pen, this fills the last row and column.
        FillSolidRect(dc, rect, color);
        return;
    }
    HBRUSH brush = CreateSolidBrush(color);
    HPEN pen = CreatePen(PS_NULL, 0, color);
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    RoundRect(dc, rect.left, rect.top, rect.right, rect.bottom, radius, radius);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

struct CachedLabel {
    std::wstring text;
    HFONT font = nullptr;
    UINT format = 0;
    COLORREF color = 0;
    int width = 0, height = 0;
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    ~CachedLabel() {
        if (dc && previous) SelectObject(dc, previous);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
    }
};
struct LabelCache {
    std::vector<std::unique_ptr<CachedLabel>> labels;
    size_t bytes = 0;
};
struct TextCaches {
    LabelCache general;
    LabelCache percentages;
};
std::optional<TextCaches> g_textCache;
constexpr int TEXT_SUPERSAMPLE = 6;

void ClearTextCache() {
    GdiFlush();
    g_textCache.reset();
}

// Average the supersampled coverage mask, then construct premultiplied BGRA.
// The same coverage is used against both mattes, without colored ClearType fringes.
DWORD TextCoveragePixel(const BYTE* scan, int stride, int x, int y, COLORREF color) {
    unsigned sum = 0;
    for (int dy = 0; dy < TEXT_SUPERSAMPLE; ++dy) {
        const BYTE* row = scan + static_cast<std::ptrdiff_t>(
            y * TEXT_SUPERSAMPLE + dy) * stride;
        for (int dx = 0; dx < TEXT_SUPERSAMPLE; ++dx) {
            sum += row[(x * TEXT_SUPERSAMPLE + dx) * 4];
        }
    }
    constexpr unsigned samples = TEXT_SUPERSAMPLE * TEXT_SUPERSAMPLE;
    DWORD alpha = (sum + samples / 2) / samples;
    return (alpha << 24) |
        (((GetRValue(color) * alpha + 127) / 255) << 16) |
        (((GetGValue(color) * alpha + 127) / 255) << 8) |
        ((GetBValue(color) * alpha + 127) / 255);
}

bool DrawSmoothLabel(HDC dc, const std::wstring& text, const RECT& rect,
                     HFONT font, Gdiplus::Font* typography, COLORREF color, UINT format,
                     bool percentage) {
    int width = rect.right - rect.left, height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0 || text.empty()) return true;
    if (width > 4096 || height > 1024 || static_cast<size_t>(width) * height > 262144)
        return false;
    auto blend = [&](const CachedLabel& label) {
        BLENDFUNCTION operation{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        return AlphaBlend(dc, rect.left, rect.top, width, height,
                          label.dc, 0, 0, width, height, operation) != FALSE;
    };
    if (!g_textCache) g_textCache.emplace();
    LabelCache& cache = percentage ? g_textCache->percentages : g_textCache->general;
    for (const auto& label : cache.labels) {
        if (label->font == font && label->format == format && label->color == color &&
            label->width == width && label->height == height && label->text == text)
            return blend(*label);
    }

    Gdiplus::Bitmap mask(width * TEXT_SUPERSAMPLE, height * TEXT_SUPERSAMPLE,
                         PixelFormat32bppARGB);
    if (mask.GetLastStatus() != Gdiplus::Ok) return false;
    {
        Gdiplus::Graphics graphics(&mask);
        graphics.SetPageUnit(Gdiplus::UnitPixel);
        graphics.Clear(Gdiplus::Color(255, 0, 0, 0));
        graphics.ScaleTransform(static_cast<float>(TEXT_SUPERSAMPLE),
                                static_cast<float>(TEXT_SUPERSAMPLE));
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        Gdiplus::StringFormat layout(Gdiplus::StringFormat::GenericTypographic());
        layout.SetFormatFlags(Gdiplus::StringFormatFlagsNoFitBlackBox |
            ((format & DT_SINGLELINE) ? Gdiplus::StringFormatFlagsNoWrap
                                       : Gdiplus::StringFormatFlagsLineLimit));
        layout.SetAlignment((format & DT_CENTER) ? Gdiplus::StringAlignmentCenter :
            (format & DT_RIGHT) ? Gdiplus::StringAlignmentFar : Gdiplus::StringAlignmentNear);
        layout.SetLineAlignment((format & DT_VCENTER) ? Gdiplus::StringAlignmentCenter :
            Gdiplus::StringAlignmentNear);
        layout.SetTrimming((format & DT_END_ELLIPSIS) ? Gdiplus::StringTrimmingEllipsisCharacter :
            Gdiplus::StringTrimmingNone);
        Gdiplus::SolidBrush brush(Gdiplus::Color(255, 255, 255, 255));
        Gdiplus::RectF bounds(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height));
        if (graphics.DrawString(text.c_str(), static_cast<int>(text.size()), typography,
                                bounds, &layout, &brush) != Gdiplus::Ok) return false;
        graphics.Flush(Gdiplus::FlushIntentionSync);
    }

    auto label = std::make_unique<CachedLabel>();
    label->text = text; label->font = font; label->format = format; label->color = color;
    label->width = width; label->height = height;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    label->bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    label->dc = CreateCompatibleDC(nullptr);
    if (!label->bitmap || !bits || !label->dc) return false;
    HGDIOBJ previous = SelectObject(label->dc, label->bitmap);
    if (!previous || previous == HGDI_ERROR) return false;
    label->previous = previous;

    Gdiplus::Rect area(0, 0, width * TEXT_SUPERSAMPLE,
                       height * TEXT_SUPERSAMPLE);
    Gdiplus::BitmapData data{};
    if (mask.LockBits(&area, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB,
                      &data) != Gdiplus::Ok) return false;
    auto* pixels = static_cast<DWORD*>(bits);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            pixels[static_cast<size_t>(y) * width + x] = TextCoveragePixel(
                static_cast<const BYTE*>(data.Scan0), data.Stride, x, y, color);
        }
    }
    mask.UnlockBits(&data);

    size_t bytes = static_cast<size_t>(width) * height * sizeof(DWORD);
    GdiFlush();
    while (!cache.labels.empty() &&
           (cache.labels.size() >= 128 || cache.bytes + bytes > 8 * 1024 * 1024)) {
        const auto& oldest = cache.labels.front();
        cache.bytes -= static_cast<size_t>(oldest->width) * oldest->height * sizeof(DWORD);
        cache.labels.erase(cache.labels.begin());
    }
    cache.bytes += bytes;
    cache.labels.push_back(std::move(label));
    return blend(*cache.labels.back());
}

void DrawLabel(HDC dc, const std::wstring& text, RECT rect, HFONT font,
               COLORREF color, UINT format, bool percentage = false) {
    Gdiplus::Font* typography = font == g_titleFont ? g_titleTypography :
        font == g_bodyFont ? g_bodyTypography :
        font == g_smallFont ? g_smallTypography : nullptr;
    if (typography && typography->GetLastStatus() == Gdiplus::Ok &&
        DrawSmoothLabel(dc, text, rect, font, typography, color, format, percentage)) return;
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetTextColor(dc, color);
    SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, text.c_str(), -1, &rect, format | DT_NOPREFIX);
    SelectObject(dc, oldFont);
}

void CancelNameTooltip(HWND window) {
    KillTimer(window, TIMER_NAME_TOOLTIP);
    if (g_nameTooltip && IsWindowVisible(g_nameTooltip)) {
        ShowWindow(g_nameTooltip, SW_HIDE);
    }
    g_nameTooltipText.clear();
    g_nameTooltipClipped = false;
    g_nameTooltipSince = 0;
}

bool NameIsClipped(HWND window, const std::wstring& text, const RECT& rect) {
    int width = rect.right - rect.left;
    if (text.empty() || width <= 0) return false;

    if (g_bodyTypography && g_bodyTypography->GetLastStatus() == Gdiplus::Ok) {
        Gdiplus::Bitmap bitmap(1, 1, PixelFormat32bppARGB);
        Gdiplus::Graphics graphics(&bitmap);
        graphics.SetPageUnit(Gdiplus::UnitPixel);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

        Gdiplus::StringFormat layout(Gdiplus::StringFormat::GenericTypographic());
        layout.SetFormatFlags(Gdiplus::StringFormatFlagsNoFitBlackBox |
                              Gdiplus::StringFormatFlagsNoWrap);
        layout.SetTrimming(Gdiplus::StringTrimmingNone);

        Gdiplus::RectF measured{};
        if (graphics.MeasureString(
                text.c_str(), static_cast<int>(text.size()), g_bodyTypography,
                Gdiplus::PointF(0.0f, 0.0f), &layout, &measured) == Gdiplus::Ok) {
            return measured.Width > static_cast<float>(width);
        }
    }

    HDC dc = GetDC(window);
    if (!dc) return false;
    HGDIOBJ oldFont = SelectObject(dc, g_bodyFont);
    RECT measured{};
    DrawTextW(dc, text.c_str(), -1, &measured,
              DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(dc, oldFont);
    ReleaseDC(window, dc);
    return measured.right - measured.left > width;
}

void UpdateNameTooltip(HWND window, POINT point) {
    // The output list has the tooltip while it is open.
    if (g_outputMenuOpen) return;
    if (!IsWindowVisible(window) || g_volumeEntry ||
        g_dragRow != DRAG_NONE) {
        CancelNameTooltip(window);
        return;
    }

    RECT client{};
    GetClientRect(window, &client);
    RECT rect = DeviceNameRect(client.right);
    std::wstring text;

    if (PtInRect(&rect, point)) {
        text = g_endpointName.empty() ? L"No output device" : g_endpointName;
    } else if (PtInRect(&client, point)) {
        int row = RowFromPoint(point);
        if (row != DRAG_NONE) {
            rect = NameRectForRow(VisibleRowForDataRow(row), client.right);
            if (PtInRect(&rect, point)) {
                text = row == DRAG_MASTER
                    ? (g_endpointVolume ? L"Master volume" : L"Output unavailable")
                    : (*g_apps)[row].name;
            }
        }
    }

    if (text == g_nameTooltipText && EqualRect(&rect, &g_nameTooltipRect)) return;

    CancelNameTooltip(window);
    g_nameTooltipText = std::move(text);
    g_nameTooltipRect = rect;
    g_nameTooltipClipped = NameIsClipped(window, g_nameTooltipText, rect);

    if (g_nameTooltipClipped) {
        g_nameTooltipSince = GetTickCount64();
        SetTimer(window, TIMER_NAME_TOOLTIP, NAME_TOOLTIP_DELAY, nullptr);
    }
}

void PaintNameTooltip(HWND window, HDC dc) {
    RECT client{};
    GetClientRect(window, &client);

    HBRUSH background = CreateSolidBrush(g_theme.panel);
    FillRect(dc, &client, background);
    DeleteObject(background);

    RECT textRect = client;
    InflateRect(&textRect, -Scale(8), -Scale(3));

    DrawLabel(dc, g_nameTooltipText, textRect, g_bodyFont, g_theme.text,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

SIZE MeasureNameTooltipText() {
    SIZE result{0, 0};
    if (g_nameTooltipText.empty()) return result;

    if (g_bodyTypography && g_bodyTypography->GetLastStatus() == Gdiplus::Ok) {
        Gdiplus::Bitmap bitmap(1, 1, PixelFormat32bppARGB);
        Gdiplus::Graphics graphics(&bitmap);
        graphics.SetPageUnit(Gdiplus::UnitPixel);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

        Gdiplus::StringFormat layout(Gdiplus::StringFormat::GenericTypographic());
        layout.SetFormatFlags(Gdiplus::StringFormatFlagsNoFitBlackBox |
                              Gdiplus::StringFormatFlagsNoWrap);
        layout.SetTrimming(Gdiplus::StringTrimmingNone);

        Gdiplus::RectF measured{};
        if (graphics.MeasureString(
                g_nameTooltipText.c_str(),
                static_cast<int>(g_nameTooltipText.size()),
                g_bodyTypography,
                Gdiplus::PointF(0.0f, 0.0f),
                &layout,
                &measured) == Gdiplus::Ok) {
            result.cx = static_cast<LONG>(std::ceil(measured.Width));
            result.cy = static_cast<LONG>(std::ceil(measured.Height)) + Scale(2);
            return result;
        }
    }

    HWND owner = g_hWnd.load();
    HDC dc = owner ? GetDC(owner) : nullptr;
    if (!dc) return result;

    HGDIOBJ oldFont = SelectObject(dc, g_bodyFont);
    RECT measured{};
    DrawTextW(dc, g_nameTooltipText.c_str(), -1, &measured,
              DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(dc, oldFont);
    ReleaseDC(owner, dc);

    result.cx = measured.right - measured.left;
    result.cy = measured.bottom - measured.top;
    return result;
}

void ApplyNameTooltipWindowStyle() {
    if (!g_nameTooltip) return;

    LONG_PTR exStyle = GetWindowLongPtrW(g_nameTooltip, GWL_EXSTYLE);

    if (g_settings.backgroundOpacity < 100) {
        if (!(exStyle & WS_EX_LAYERED)) {
            exStyle |= WS_EX_LAYERED;
            SetWindowLongPtrW(g_nameTooltip, GWL_EXSTYLE, exStyle);
        }

        int tooltipOpacity = std::max(85, g_settings.backgroundOpacity);
        BYTE alpha = static_cast<BYTE>(MulDiv(255, tooltipOpacity, 100));
        SetLayeredWindowAttributes(g_nameTooltip, 0, alpha, LWA_ALPHA);
    } else if (exStyle & WS_EX_LAYERED) {
        exStyle &= ~WS_EX_LAYERED;
        SetWindowLongPtrW(g_nameTooltip, GWL_EXSTYLE, exStyle);
    }

    RECT bounds{};
    if (GetWindowRect(g_nameTooltip, &bounds)) {
        int width = bounds.right - bounds.left;
        int height = bounds.bottom - bounds.top;
        int radius = std::min(WindowCornerDiameter(), Scale(16));

        HRGN region = CreateRoundRectRgn(
            0, 0, width + 1, height + 1, radius, radius);

        if (region && !SetWindowRgn(g_nameTooltip, region, TRUE)) {
            DeleteObject(region);
        }
    }
}

void PositionNameTooltip(POINT cursor) {
    if (!g_nameTooltip || g_nameTooltipText.empty()) return;

    SIZE measured = MeasureNameTooltipText();

    int width = std::max(
        Scale(28), static_cast<int>(measured.cx) + Scale(16));
    int height = std::max(
        Scale(26), static_cast<int>(measured.cy) + Scale(6));

    int x = cursor.x + Scale(12);
    int y = cursor.y + Scale(20);

    HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{sizeof(monitorInfo)};

    if (monitor && GetMonitorInfoW(monitor, &monitorInfo)) {
        const RECT& work = monitorInfo.rcWork;
        int workWidth = work.right - work.left;

        width = std::min(width, std::max(Scale(40), workWidth - Scale(16)));

        if (x + width > work.right - Scale(8)) {
            x = work.right - Scale(8) - width;
        }
        if (x < work.left + Scale(8)) {
            x = work.left + Scale(8);
        }

        if (y + height > work.bottom - Scale(8)) {
            y = cursor.y - height - Scale(12);
        }
        if (y < work.top + Scale(8)) {
            y = work.top + Scale(8);
        }
    }

    SetWindowPos(
        g_nameTooltip, HWND_TOPMOST, x, y, width, height,
        SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);

    ApplyNameTooltipWindowStyle();
    InvalidateRect(g_nameTooltip, nullptr, FALSE);
    UpdateWindow(g_nameTooltip);
}

LRESULT CALLBACK NameTooltipProc(HWND window, UINT message,
                                 WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(window, &paint);
            PaintNameTooltip(window, dc);
            EndPaint(window, &paint);
            return 0;
        }

        case WM_PRINTCLIENT:
            if (reinterpret_cast<HDC>(wParam)) {
                PaintNameTooltip(window, reinterpret_cast<HDC>(wParam));
            }
            return 0;
    }

    return DefWindowProcW(window, message, wParam, lParam);
}

bool EnsureNameTooltip(HWND owner) {
    if (!g_nameTooltip) {
        g_nameTooltip = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            NAME_TOOLTIP_CLASS, L"", WS_POPUP,
            0, 0, 1, 1, owner, nullptr, GetModuleHandleW(nullptr), nullptr);
    }
    return g_nameTooltip != nullptr;
}

void ShowNameTooltip(HWND window) {
    KillTimer(window, TIMER_NAME_TOOLTIP);

    POINT point{};
    if (!GetCursorPos(&point) || WindowFromPoint(point) != window) {
        CancelNameTooltip(window);
        return;
    }

    POINT clientPoint = point;
    ScreenToClient(window, &clientPoint);
    UpdateNameTooltip(window, clientPoint);

    if (!g_nameTooltipClipped) return;

    ULONGLONG elapsed = GetTickCount64() - g_nameTooltipSince;
    if (elapsed < NAME_TOOLTIP_DELAY) {
        SetTimer(window, TIMER_NAME_TOOLTIP,
                 NAME_TOOLTIP_DELAY - static_cast<UINT>(elapsed), nullptr);
        return;
    }

    if (EnsureNameTooltip(window)) PositionNameTooltip(point);
}

COLORREF MixColor(COLORREF from, COLORREF to, float amount) {
    amount = ClampVolume(amount);
    return RGB(
        static_cast<int>(GetRValue(from) + (GetRValue(to) - GetRValue(from)) * amount),
        static_cast<int>(GetGValue(from) + (GetGValue(to) - GetGValue(from)) * amount),
        static_cast<int>(GetBValue(from) + (GetBValue(to) - GetBValue(from)) * amount));
}

COLORREF IconColor() {
    return g_lightTheme
        ? MixColor(g_theme.text, g_theme.secondaryText, 0.35f)
        : g_theme.secondaryText;
}

// Share of the text color laid over a hovered surface. A highlight that reads
// well on an opaque background all but disappears on a translucent one, so it
// grows stronger as the background opacity drops.
float HoverStrength() {
    float opacity = g_settings.backgroundOpacity < 100 && !g_transparencyFailed
        ? g_settings.backgroundOpacity / 100.0f : 1.0f;
    float opaque = g_lightTheme ? 0.055f : 0.05f;
    float clear = g_lightTheme ? 0.11f : 0.085f;
    return clear + (opaque - clear) * opacity;
}

// Resolves a surface color for the current paint pass: the base color at the
// background opacity, with `highlight` (0 for none, 1 for a full hover) laid
// over it at a strength that does not fade with the background.
COLORREF SurfaceColor(COLORREF base, float highlight) {
    if (g_paintMatte >= 0) {
        base = MixColor(g_paintMatte ? RGB(255, 255, 255) : RGB(0, 0, 0),
                        base, g_settings.backgroundOpacity / 100.0f);
    }
    return highlight > 0.0f
        ? MixColor(base, g_theme.text, HoverStrength() * highlight) : base;
}

void DrawSurface(HDC dc, const RECT& rect, int radius, COLORREF color,
                 float highlight);

void AddRoundedRect(Gdiplus::GraphicsPath& path, float x, float y, float width,
                    float height, float radius) {
    float diameter = std::min({2.0f * radius, width, height});
    if (diameter <= 0.0f) {
        path.AddRectangle(Gdiplus::RectF(x, y, width, height));
        return;
    }
    path.AddArc(x, y, diameter, diameter, 180.0f, 90.0f);
    path.AddArc(x + width - diameter, y, diameter, diameter, 270.0f, 90.0f);
    path.AddArc(x + width - diameter, y + height - diameter, diameter, diameter, 0.0f, 90.0f);
    path.AddArc(x, y + height - diameter, diameter, diameter, 90.0f, 90.0f);
    path.CloseFigure();
}

// The background of a window drawn with per-pixel transparency, over the
// matte, with its smoothed corners. Its border is like the one Windows draws:
// Fluent's surface stroke, a 40% overlay of a mid gray. It is as translucent
// as the background.
void DrawWindowSurface(HDC dc, const RECT& client) {
    if (!g_gdiplusToken) {
        DrawSurface(dc, client, WindowCornerDiameter(), g_theme.background, 0.0f);
        return;
    }
    Gdiplus::Graphics graphics(dc);
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    auto brush = [](COLORREF color) {
        return Gdiplus::SolidBrush(
            Gdiplus::Color(255, GetRValue(color), GetGValue(color), GetBValue(color)));
    };
    float width = static_cast<float>(client.right - client.left);
    float height = static_cast<float>(client.bottom - client.top);
    float radius = WindowCornerRadius() * g_dpi / 96.0f;
    float inset = 0.0f;
    if (DrawsOwnBorder()) {
        Gdiplus::GraphicsPath outline;
        AddRoundedRect(outline, 0.0f, 0.0f, width, height, radius);
        auto stroke = brush(SurfaceColor(MixColor(g_theme.background, RGB(117, 117, 117), 0.4f),
                                         0.0f));
        graphics.FillPath(&stroke, &outline);
        inset = 1.0f;
    }
    Gdiplus::GraphicsPath surface;
    AddRoundedRect(surface, inset, inset, width - 2.0f * inset, height - 2.0f * inset,
                   radius - inset);
    auto fill = brush(SurfaceColor(g_theme.background, 0.0f));
    graphics.FillPath(&fill, &surface);
}

void DrawSurface(HDC dc, const RECT& rect, int radius, COLORREF color,
                 float highlight = 0.0f) {
    DrawRoundedRect(dc, rect, radius, SurfaceColor(color, highlight));
}

float EaseTowards(float current, float target, float speed) {
    if (!g_motionEnabled) {
        return target;
    }
    float next = current + (target - current) *
        (1.0f - std::exp(-speed * g_frameSeconds));
    return std::abs(target - next) < 0.001f ? target : next;
}

void DrawSlider(HDC dc, const RECT& rect, float volume, float peak,
                bool muted, float thumbDot, ThumbState thumbState) {
    std::optional<Gdiplus::Graphics> graphics;
    if (g_gdiplusToken) {
        graphics.emplace(dc);
        if (graphics->GetLastStatus() != Gdiplus::Ok ||
            graphics->SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias) != Gdiplus::Ok ||
            graphics->SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf) != Gdiplus::Ok) {
            graphics.reset();
        }
    }

    auto capsule = [&](float x, float y, float width, float height, COLORREF color,
                       BYTE alpha = 255) {
        if (width <= 0.0f || height <= 0.0f) return;
        float diameter = std::min(width, height);
        if (!graphics && alpha < 255) {
            // GDI cannot blend, so approximate against the mixer background.
            color = MixColor(g_theme.background, color, alpha / 255.0f);
        }
        if (graphics) {
            Gdiplus::GraphicsPath path;
            path.AddArc(x, y, diameter, diameter, 180.0f, 90.0f);
            path.AddArc(x + width - diameter, y, diameter, diameter, 270.0f, 90.0f);
            path.AddArc(x + width - diameter, y + height - diameter,
                        diameter, diameter, 0.0f, 90.0f);
            path.AddArc(x, y + height - diameter, diameter, diameter, 90.0f, 90.0f);
            path.CloseFigure();
            Gdiplus::SolidBrush brush(Gdiplus::Color(
                alpha, GetRValue(color), GetGValue(color), GetBValue(color)));
            graphics->FillPath(&brush, &path);
        } else {
            RECT bounds = {static_cast<LONG>(std::lround(x)),
                           static_cast<LONG>(std::lround(y)),
                           static_cast<LONG>(std::lround(x + width)),
                           static_cast<LONG>(std::lround(y + height))};
            DrawRoundedRect(dc, bounds, std::max(1, static_cast<int>(std::lround(diameter))),
                            color);
        }
    };

    float density = g_dpi / 96.0f;
    float centerY = (rect.top + rect.bottom) * 0.5f;
    float left = static_cast<float>(rect.left);
    float width = static_cast<float>(rect.right - rect.left);
    if (width <= 0.0f) return;
    bool windows10 = IsWindows10Style();
    float thumbDiameter = SliderThumbWidth();
    float thumbHeight = SliderThumbHeight();
    float thumbRadius = thumbDiameter * 0.5f;
    float trackHeight = (windows10 ? 2.0f : 4.0f) * density;
    float trackTop = centerY - trackHeight * 0.5f;
    float thumbX = SliderThumbCenter(rect, volume);

    // The native rail is a translucent overlay rather than a fixed gray, so
    // it adapts to whatever is behind it. A muted row dims both parts of the
    // rail, like a disabled native slider, with the filled part still distinct.
    // The Windows 10 rail is fainter and brightens under the pointer.
    COLORREF overlay = g_lightTheme ? RGB(0, 0, 0) : RGB(255, 255, 255);
    BYTE railAlpha = muted ? (g_lightTheme ? 0x51 : 0x3F)
                           : (g_lightTheme ? 0x72 : 0x8B);
    if (windows10) {
        railAlpha = muted ? 0x33 : thumbState == ThumbState::Hover ? 0x99 : 0x66;
    }
    COLORREF activeTrack = muted ? g_theme.muted : g_theme.sliderFill;
    capsule(left, trackTop, width, trackHeight, overlay, railAlpha);
    capsule(left, trackTop, thumbX - left, trackHeight, activeTrack);

    if (!muted && peak > 0.01f) {
        // Compact rows have no room below the thumb, so their meter runs
        // directly under the rail and passes behind the thumb.
        float meterTop = IsCompact() ? trackTop + trackHeight + density
                                     : centerY + thumbHeight * 0.5f + density;
        capsule(left, meterTop, width * ClampVolume(peak),
                (IsCompact() ? 2.0f : 3.0f) * density,
                MixColor(g_theme.sliderFill, g_theme.text, 0.15f));
    }

    if (windows10) {
        // The Windows 10 thumb is a flat bar in the accent color. It turns
        // near-white (near-black in the light theme) under the pointer, and
        // gray while it is held.
        COLORREF thumb = activeTrack;
        if (!muted && thumbState == ThumbState::Hover) {
            thumb = g_lightTheme ? RGB(23, 23, 23) : RGB(242, 242, 242);
        } else if (!muted && thumbState == ThumbState::Pressed) {
            thumb = g_lightTheme ? RGB(204, 204, 204) : RGB(118, 118, 118);
        }
        capsule(thumbX - thumbRadius, centerY - thumbHeight * 0.5f,
                thumbDiameter, thumbHeight, thumb);
        return;
    }

    // The outer thumb is a solid control surface, so it stays opaque at any
    // background opacity. Only the accent dot reacts to the pointer. Its 1px
    // border is a faint overlay that is slightly stronger along one edge.
    float surfaceDiameter = thumbDiameter - 2.0f * density;
    if (graphics) {
        float top = centerY - thumbRadius;
        BYTE red = GetRValue(overlay), green = GetGValue(overlay),
             blue = GetBValue(overlay);
        Gdiplus::LinearGradientBrush border(
            Gdiplus::PointF(0.0f, top - 1.0f),
            Gdiplus::PointF(0.0f, top + thumbDiameter + 1.0f),
            Gdiplus::Color(g_lightTheme ? 0x0F : 0x18, red, green, blue),
            Gdiplus::Color(g_lightTheme ? 0x29 : 0x12, red, green, blue));
        Gdiplus::GraphicsPath ring; // Alternate fill leaves the middle empty.
        ring.AddEllipse(thumbX - thumbRadius, top, thumbDiameter, thumbDiameter);
        ring.AddEllipse(thumbX - surfaceDiameter * 0.5f,
                        centerY - surfaceDiameter * 0.5f,
                        surfaceDiameter, surfaceDiameter);
        graphics->FillPath(&border, &ring);
    }
    capsule(thumbX - surfaceDiameter * 0.5f, centerY - surfaceDiameter * 0.5f,
            surfaceDiameter, surfaceDiameter, g_theme.thumb);
    float dotDiameter = thumbDiameter * 0.6f * thumbDot;
    capsule(thumbX - dotDiameter * 0.5f, centerY - dotDiameter * 0.5f,
            dotDiameter, dotDiameter, activeTrack);
}

// 0 muted, 1 silent, 2 low, 3 medium, 4 high. Same thresholds as the speaker
// icon in the Windows volume flyout.
int VolumeLevel(float volume, bool muted) {
    if (muted) return 0;
    int percent = static_cast<int>(volume * 100.0f + 0.5f);
    return percent == 0 ? 1 : percent < 33 ? 2 : percent < 66 ? 3 : 4;
}

PCWSTR VolumeGlyph(float volume, bool muted) {
    static constexpr PCWSTR GLYPHS[] = {L"\uE74F", L"\uE992", L"\uE993", L"\uE994", L"\uE995"};
    return GLYPHS[VolumeLevel(volume, muted)];
}

// rowColor and rowHighlight describe the row surface behind the button.
void DrawMuteButton(HDC dc, int visibleRow, int clientWidth, bool muted,
                    float volume, COLORREF rowColor, float rowHighlight) {
    RECT button = MuteRectForRow(visibleRow, clientWidth);
    if (IsRectEmpty(&button)) return;
    if (muted) {
        DrawSurface(dc, button, SurfaceRadius(8), rowColor, rowHighlight + 1.0f);
    }
    DrawLabel(dc, VolumeGlyph(volume, muted), button, g_symbolFont,
              muted ? g_theme.accent : IconColor(),
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

DWORD RecoverPixelAlpha(DWORD black, DWORD white);

// Draws an icon gray and faded, like a disabled one. It is drawn on black and
// on white to find its transparency, then turned gray and blended in.
void DrawMutedIcon(HDC dc, int x, int y, HICON icon, int size) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* blackBits = nullptr;
    void* whiteBits = nullptr;
    HBITMAP black = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &blackBits, nullptr, 0);
    HBITMAP white = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &whiteBits, nullptr, 0);
    HDC memory = CreateCompatibleDC(dc);
    bool drawn = false;
    if (black && white && blackBits && whiteBits && memory) {
        RECT all{0, 0, size, size};
        HGDIOBJ previous = SelectObject(memory, white);
        FillSolidRect(memory, all, RGB(255, 255, 255));
        DrawIconEx(memory, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);
        SelectObject(memory, black);
        FillSolidRect(memory, all, RGB(0, 0, 0));
        DrawIconEx(memory, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);
        GdiFlush();
        auto* pixels = static_cast<DWORD*>(blackBits);
        auto* onWhite = static_cast<const DWORD*>(whiteBits);
        for (int i = 0; i < size * size; ++i) {
            DWORD pixel = RecoverPixelAlpha(pixels[i], onWhite[i]);
            DWORD alpha = pixel >> 24;
            DWORD gray = (((pixel >> 16) & 255) * 77 + ((pixel >> 8) & 255) * 150 +
                          (pixel & 255) * 29) >> 8;
            gray = std::min(gray, alpha);
            pixels[i] = (alpha << 24) | (gray << 16) | (gray << 8) | gray;
        }
        // Light gray icons fade into a light background sooner.
        BLENDFUNCTION blend{AC_SRC_OVER, 0, static_cast<BYTE>(g_lightTheme ? 180 : 140),
                            AC_SRC_ALPHA};
        drawn = AlphaBlend(dc, x, y, size, size, memory, 0, 0, size, size, blend) != FALSE;
        SelectObject(memory, previous);
    }
    if (memory) DeleteDC(memory);
    if (black) DeleteObject(black);
    if (white) DeleteObject(white);
    if (!drawn) DrawIconEx(dc, x, y, icon, size, size, 0, nullptr, DI_NORMAL);
}

// The mute mark over the bottom-right corner of an app icon: an accent disc,
// set apart from the icon by a ring of the row surface behind it.
void DrawMuteBadge(HDC dc, const RECT& iconTile, COLORREF rowColor, float rowHighlight) {
    int size = Scale(IsCompact() ? 18 : 20);
    int overhang = Scale(4);
    RECT ring = {iconTile.right + overhang - size, iconTile.bottom + overhang - size,
                 iconTile.right + overhang, iconTile.bottom + overhang};
    RECT disc = ring;
    InflateRect(&disc, -Scale(2), -Scale(2));
    COLORREF ringColor = SurfaceColor(rowColor, rowHighlight);
    COLORREF accent = g_theme.accent;
    int luma = (GetRValue(accent) * 299 + GetGValue(accent) * 587 + GetBValue(accent) * 114) / 1000;
    COLORREF glyph = luma > 150 ? RGB(0, 0, 0) : RGB(255, 255, 255);

    bool drawn = false;
    if (!IsWindows10Style() && g_gdiplusToken) {
        Gdiplus::Graphics graphics(dc);
        if (graphics.GetLastStatus() == Gdiplus::Ok) {
            graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
            for (auto [rect, color] : {std::pair{ring, ringColor}, std::pair{disc, accent}}) {
                Gdiplus::SolidBrush brush(Gdiplus::Color(
                    255, GetRValue(color), GetGValue(color), GetBValue(color)));
                graphics.FillEllipse(&brush, static_cast<float>(rect.left),
                                     static_cast<float>(rect.top),
                                     static_cast<float>(rect.right - rect.left),
                                     static_cast<float>(rect.bottom - rect.top));
            }
            drawn = true;
        }
    }
    if (!drawn) {
        DrawRoundedRect(dc, ring, Radius(IsCompact() ? 18 : 20), ringColor);
        DrawRoundedRect(dc, disc, Radius(IsCompact() ? 14 : 16), accent);
    }
    DrawLabel(dc, L"\uE74F", disc, g_badgeFont, glyph,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void DrawAudioRow(HDC dc, int visibleRow, int dataRow, int clientWidth) {
    int top = RowTop(visibleRow);
    bool master = dataRow == DRAG_MASTER;
    std::wstring name;
    float volume;
    float peak = 0.0f;
    bool muted;
    HICON icon = nullptr;

    if (master) {
        name = g_endpointVolume ? L"Master volume" : L"Output unavailable";
        if (g_paintMatte != 1) {
            g_masterPaintVolume = GetMasterVolume();
            g_masterPaintMuted = GetMasterMuted();
        }
        volume = g_masterPaintVolume;
        muted = g_masterPaintMuted;
        icon = g_masterIcon;
    } else {
        const AppSession& app = (*g_apps)[dataRow];
        name = app.name;
        volume = app.volume;
        muted = app.muted;
        if (g_paintMatte != 1) peak = GetAppPeak(app);
        icon = app.icon;
    }

    std::wstring visualKey = master ? L"master" :
        L"app:" + std::to_wstring((*g_apps)[dataRow].processId) + L":" + name;
    RowVisual& visual = g_rowVisuals[visualKey];
    if (!visual.initialized) {
        visual.volume = volume;
        visual.initialized = true;
    }
    if (g_paintMatte != 1) {
        float targetHover = g_hoverRow == dataRow ? 1.0f : 0.0f;
        // The accent dot grows while the pointer is over the thumb and shrinks
        // while the thumb is held. Test against the thumb as it is drawn, so
        // the state stays right when the volume changes under a still pointer.
        visual.thumbState = ThumbState::Rest;
        if (g_dragRow == dataRow) {
            visual.thumbState = ThumbState::Pressed;
        } else if (g_dragRow == DRAG_NONE && g_hoverRow == dataRow &&
                   SliderThumbContains(SliderRectForRow(visibleRow, clientWidth),
                                       visual.volume, g_pointer)) {
            visual.thumbState = ThumbState::Hover;
        }
        float targetThumbDot =
            visual.thumbState == ThumbState::Pressed ? THUMB_DOT_PRESSED :
            visual.thumbState == ThumbState::Hover ? THUMB_DOT_HOVER : THUMB_DOT_REST;
        g_frameAnimating |= std::abs(visual.hover - targetHover) >= 0.001f ||
                            std::abs(visual.volume - volume) >= 0.001f ||
                            std::abs(visual.thumbDot - targetThumbDot) >= 0.001f;
        visual.thumbDot = EaseTowards(visual.thumbDot, targetThumbDot, 18.0f);
        g_frameHasAudio |= peak > 0.005f || visual.peak > 0.005f;
        visual.hover = EaseTowards(visual.hover, g_hoverRow == dataRow ? 1.0f : 0.0f, 18.0f);
        visual.volume = g_dragRow == dataRow ? volume : EaseTowards(visual.volume, volume, 22.0f);
        visual.peak = EaseTowards(visual.peak, peak, peak > visual.peak ? 35.0f : 8.0f);
    }
    // In the Windows 10 style, rows reach from edge to edge, as in its lists.
    int rowInset = IsWindows10Style() ? 0 : Edge();
    RECT rowRect = {rowInset, top, clientWidth - rowInset, top + RowHeight() - Scale(2)};
    COLORREF base = master ? g_theme.panel : g_theme.background;
    DrawSurface(dc, rowRect, SurfaceRadius(16), base, visual.hover);

    if (g_settings.keyboardControls && g_selectedRow == dataRow) {
        RECT marker{rowInset + Scale(2), top + Scale(12), rowInset + Scale(5),
                    top + RowHeight() - Scale(14)};
        DrawRoundedRect(dc, marker, Radius(3), g_theme.accent);
    }

    RECT iconTile = IconTileRectForRow(visibleRow);
    bool iconHovered = g_settings.muteWithIcon && g_hoverIcon && g_hoverRow == dataRow;
    DrawSurface(dc, iconTile, SurfaceRadius(10),
                    master ? g_theme.background : g_theme.panel, iconHovered ? 1.5f : 0.0f);
    // The master icon shows its own mute mark. A muted app's icon turns gray,
    // and gets a badge when there are no mute buttons.
    bool mutedApp = muted && !master;
    if (icon) {
        int iconSize = Scale(24);
        int iconX = iconTile.left + (iconTile.right - iconTile.left - iconSize) / 2;
        int iconY = iconTile.top + (iconTile.bottom - iconTile.top - iconSize) / 2;
        if (mutedApp) {
            DrawMutedIcon(dc, iconX, iconY, icon, iconSize);
        } else {
            DrawIconEx(dc, iconX, iconY, icon, iconSize, iconSize, 0, nullptr, DI_NORMAL);
        }
    } else {
        DrawLabel(dc, L"\uE8D6", iconTile, g_symbolFont, IconColor(),
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    if (mutedApp && g_settings.muteWithIcon) {
        DrawMuteBadge(dc, iconTile, base, visual.hover);
    }

    RECT nameRect = NameRectForRow(visibleRow, clientWidth);
    DrawLabel(dc, name, nameRect, g_bodyFont, g_theme.text,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    WCHAR percent[16];
    swprintf_s(percent, L"%d%%",
               static_cast<int>(volume * 100.0f + 0.5f));
    RECT percentRect = PercentRectForRow(visibleRow, clientWidth);
    // The percentages have a cache of their own: there are only 101 of them,
    // so even a slider being dragged soon finds its label already drawn.
    DrawLabel(dc, percent, percentRect, g_bodyFont,
              muted ? g_theme.secondaryText : g_theme.text,
              DT_RIGHT | DT_VCENTER | DT_SINGLELINE, /*percentage=*/true);

    // In compact mode the thumb can reach the mute button's highlight, so the
    // slider is drawn on top of it.
    DrawMuteButton(dc, visibleRow, clientWidth, muted, volume, base, visual.hover);
    DrawSlider(dc, SliderRectForRow(visibleRow, clientWidth), visual.volume,
               visual.peak, muted, visual.thumbDot, visual.thumbState);
    if (!master) {
        RECT pin = PinRectForRow(visibleRow, clientWidth);
        bool pinned = (*g_apps)[dataRow].pinned;
        DrawLabel(dc, pinned ? L"\uE840" : L"\uE718", pin, g_symbolFont,
                  pinned ? g_theme.accent : IconColor(),
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
}

void RenderMixerContents(HDC dc, const RECT& client) {
    if (g_paintMatte >= 0) {
        FillSolidRect(dc, client, g_paintMatte ? RGB(255, 255, 255) : RGB(0, 0, 0));
        DrawWindowSurface(dc, client);
        // Rows reach the window's edges in the Windows 10 style. They must
        // not cover the border.
        if (DrawsOwnBorder()) {
            IntersectClipRect(dc, 1, 1, client.right - 1, client.bottom - 1);
        }
    } else {
        FillSolidRect(dc, client, g_theme.background);
    }

    if (!IsCompact()) {
        DrawLabel(dc, L"Volume mixer", TitleRect(client.right), g_titleFont,
                  g_theme.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }

    RECT pickerRect = OutputPickerRect(client.right);
    // Drawn like the current output in the list below it, with the same
    // corners, shading, icon and indent.
    DrawSurface(dc, pickerRect, SurfaceRadius(8), g_theme.background,
                g_outputHovered || g_outputMenuOpen ? 1.0f : 0.6f);
    RECT deviceIconRect = {pickerRect.left + Scale(4), pickerRect.top,
                           pickerRect.left + Scale(30), pickerRect.bottom};
    DrawLabel(dc, g_endpointName.empty() ? L"\uE7F5" : g_endpointGlyph, deviceIconRect,
              g_symbolFont, g_theme.text, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    RECT deviceNameRect = DeviceNameRect(client.right);
    DrawLabel(dc, g_endpointName.empty() ? L"No output device" : g_endpointName,
              deviceNameRect, g_bodyFont, g_theme.text,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    RECT arrowRect = {pickerRect.right - Scale(30), pickerRect.top,
                      pickerRect.right - Scale(8), pickerRect.bottom};
    DrawLabel(dc, g_outputMenuOpen ? L"\uE70E" : L"\uE70D", arrowRect, g_symbolFont, IconColor(),
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    RECT closeRect = CloseButtonRect(client.right);
    if (g_settings.closeButton) {
        if (g_paintMatte != 1) {
            g_frameAnimating |= std::abs(g_closeHoverAmount -
                                         (g_closeHovered ? 1.0f : 0.0f)) >= 0.001f;
            g_closeHoverAmount =
                EaseTowards(g_closeHoverAmount, g_closeHovered ? 1.0f : 0.0f, 18.0f);
        }
        DrawSurface(dc, closeRect, SurfaceRadius(8), g_theme.background, g_closeHoverAmount);
        DrawLabel(dc, L"\uE8BB", closeRect, g_symbolFont, IconColor(),
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    if (!g_audioAvailable) {
        RECT message = {Scale(24), HeaderHeight() + Scale(30),
                        client.right - Scale(24), client.bottom - Scale(20)};
        DrawLabel(dc, L"No output device or app sessions to control.", message,
                  g_bodyFont, g_theme.secondaryText,
                  DT_CENTER | DT_VCENTER | DT_WORDBREAK);
    } else {
        DrawAudioRow(dc, 0, DRAG_MASTER, client.right);

        // Halfway between the master row's surface, which ends 2 pixels short
        // of the next row, and the first app row. Drawn like a hover
        // highlight, twice as strong: a shade of the background that is as
        // translucent as the background is.
        int middle = (HeaderHeight() + RowHeight() - Scale(2) + RowTop(1)) / 2;
        RECT line = {Edge() + Scale(12) - SideTrim(), middle, client.right - Edge() - Scale(12) + SideTrim(),
                     middle + std::max(1, Scale(1))};
        FillSolidRect(dc, line, SurfaceColor(g_theme.background, 2.0f));

        if (g_apps->empty()) {
            RECT empty = {Scale(24), RowTop(1) + Scale(8),
                          client.right - Scale(24), client.bottom - Scale(12)};
            DrawLabel(dc, g_settings.showAllSessions
                              ? L"No applications have a playback session."
                              : L"No apps yet. Play audio in an app to add it.",
                      empty, g_bodyFont, g_theme.secondaryText,
                      DT_CENTER | DT_VCENTER | DT_WORDBREAK);
        } else {
            int count = VisibleAppCount();
            for (int i = 0; i < count; i++) {
                DrawAudioRow(dc, i + 1, g_scrollRow + i, client.right);
            }
        }
    }

    if (PageCount() > 1) {
        for (bool next : {false, true}) {
            RECT button = PageButtonRect(next, client);
            bool hovered = g_hoverPageButton == (next ? 1 : 0);
            DrawRoundedRect(dc, button, SurfaceRadius(8), hovered
                ? MixColor(g_theme.panel, g_theme.text, HoverStrength())
                : g_theme.panel);
            DrawLabel(dc, next ? L"Next" : L"Previous", button, g_smallFont,
                      g_theme.text, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
        RECT previousButton = PageButtonRect(false, client);
        RECT counter = {Scale(128), previousButton.top,
                        client.right - Scale(128), previousButton.bottom};
        std::wstring text = L"Page " + std::to_wstring(g_scrollRow / PageSize() + 1) +
                            L" of " + std::to_wstring(PageCount());
        DrawLabel(dc, text, counter, g_smallFont, g_theme.secondaryText,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    SelectClipRgn(dc, nullptr);
}

struct PixelBuffer {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    DWORD* pixels = nullptr;
    int width = 0, height = 0;
    void Reset() {
        if (dc && previous) SelectObject(dc, previous);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
        dc = nullptr; bitmap = nullptr; previous = nullptr; pixels = nullptr;
        width = height = 0;
    }
    bool Ensure(int w, int h) {
        if (dc && width == w && height == h) return true;
        Reset();
        if (w <= 0 || h <= 0) return false;
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        dc = CreateCompatibleDC(nullptr);
        if (!bitmap || !bits || !dc) { Reset(); return false; }
        previous = SelectObject(dc, bitmap);
        if (!previous || previous == HGDI_ERROR) { previous = nullptr; Reset(); return false; }
        pixels = static_cast<DWORD*>(bits);
        width = w; height = h;
        return true;
    }
};
PixelBuffer g_blackFrame, g_whiteFrame;

DWORD RecoverPixelAlpha(DWORD black, DWORD white) {
    // Only surfaces differ between the two mattes. Opaque content such as
    // text, icons and fully covered edge pixels comes out identical, and for
    // those the formula below gives alpha 255 and the black-matte color. Most
    // pixels are like that, so return the result directly.
    if ((black & 0x00FFFFFFu) == (white & 0x00FFFFFFu)) {
        return 0xFF000000u | (black & 0x00FFFFFFu);
    }
    int transparency = 0;
    for (int shift : {0, 8, 16}) {
        int difference = static_cast<int>((white >> shift) & 255) -
                         static_cast<int>((black >> shift) & 255);
        transparency = std::max(transparency, difference);
    }
    DWORD alpha = 255 - ClampInt(transparency, 0, 255);
    DWORD result = alpha << 24;
    for (int shift : {0, 8, 16}) {
        result |= std::min<DWORD>((black >> shift) & 255UL, alpha) << shift;
    }
    return result;
}

// Drawing the mixer is what a frame costs; moving a drawn frame is nearly
// free. A closing flyout therefore keeps the picture it has, and an opening
// one redraws only as often as the level meters update.
bool CanReuseTransparentFrame(const RECT& client, ULONGLONG now) {
    return g_frameRenderTime && !g_openWarmup && g_blackFrame.dc &&
        g_blackFrame.width == client.right && g_blackFrame.height == client.bottom &&
        (g_closeTime || (g_openTime && now - g_frameRenderTime < 33000));
}

bool PaintTransparentMixer(HWND window, const RECT& client, ULONGLONG now,
                           bool reuse = false) {
    if (!reuse) {
        g_frameRenderTime = 0;
        if (!g_blackFrame.Ensure(client.right, client.bottom) ||
            !g_whiteFrame.Ensure(client.right, client.bottom)) return false;
        // GDI does not preserve alpha. Draw the same scene against black and
        // white mattes to recover per-pixel coverage, including antialiased
        // text/icons. Only surfaces use backgroundOpacity; foreground
        // primitives stay opaque.
        g_paintMatte = 0;
        RenderMixerContents(g_blackFrame.dc, client);
        g_paintMatte = 1;
        RenderMixerContents(g_whiteFrame.dc, client);
        g_paintMatte = -1;
        GdiFlush();
        size_t count = static_cast<size_t>(client.right) * client.bottom;
        for (size_t i = 0; i < count; ++i) {
            g_blackFrame.pixels[i] = RecoverPixelAlpha(g_blackFrame.pixels[i],
                                                       g_whiteFrame.pixels[i]);
        }
        g_frameRenderTime = now;
    }
    POINT origin{};
    SIZE size{client.right, client.bottom};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!g_openTime && !g_closeTime) {
        BOOL drawn = UpdateLayeredWindow(window, nullptr, nullptr, &size, g_blackFrame.dc,
                                         &origin, 0, &blend, ULW_ALPHA);
        SyncCornerBackdrop(Flyout::Mixer, window);
        return drawn != FALSE;
    }
    // Opening or closing: the frame also moves the window and fades it.
    FlyoutFrame frame = FlyoutFrameAt(now);
    RECT bounds = FlyoutBounds(frame.offset, &origin);
    POINT position{bounds.left, bounds.top};
    size = {bounds.right - bounds.left, bounds.bottom - bounds.top};
    // The first frame after opening stays invisible; see PaceAnimation.
    blend.SourceConstantAlpha = g_openWarmup
        ? 0 : static_cast<BYTE>(255.0f * ClampVolume(frame.opacity));
    BOOL result = UpdateLayeredWindow(window, nullptr, &position, &size, g_blackFrame.dc,
                                     &origin, 0, &blend, ULW_ALPHA);
    if (CornerBackdrop* backdrop = CornerBackdropFor(Flyout::Mixer, window)) {
        PlaceCornerBackdrop(*backdrop, window, bounds, origin, {client.right, client.bottom},
                            blend.SourceConstantAlpha / 255.0f);
    }
    g_slideOffset = frame.offset;
    g_fadeOpacity = frame.opacity;
    if (g_openTime && frame.finished && !g_openWarmup) SettleFlyout(window);
    return result != FALSE;
}

void PaintMixer(HWND hWnd) {
    ULONGLONG now = AnimationClock();
    if (g_openWarmup && g_openTime) g_openTime = now;
    if (g_closeTime && FlyoutFrameAt(now).finished) {
        ValidateRect(hWnd, nullptr);
        CompleteHide(hWnd);
        return;
    }
    bool transparent = LayeredMixer();
    if (transparent) {
        RECT content = MixerContentRect(hWnd);
        if (CanReuseTransparentFrame(content, now) &&
            PaintTransparentMixer(hWnd, content, now, true)) {
            ValidateRect(hWnd, nullptr);
            RunQueuedClose(hWnd);
            PaceAnimation(hWnd);
            return;
        }
    }
    g_frameAnimating = false;
    g_frameHasAudio = false;
    g_frameSeconds = g_lastPaintTime
        ? std::min(0.05f, static_cast<float>(now - g_lastPaintTime) / 1000000.0f)
        : 0.016f;
    g_lastPaintTime = now;
    if (g_rowVisuals.size() > 256) g_rowVisuals.clear();
    POINT origin{};
    bool arrived = false;
    if (!transparent && (g_openTime || g_closeTime)) {
        // An opaque flyout is an ordinary window: it slides by being moved,
        // and it cannot fade.
        FlyoutFrame frame = FlyoutFrameAt(now);
        origin = PlaceFlyoutFrame(hWnd, frame);
        arrived = g_openTime && frame.finished && !g_openWarmup;
    }
    PAINTSTRUCT paint;
    HDC windowDc = BeginPaint(hWnd, &paint);
    RECT client = MixerContentRect(hWnd);
    if (client.right <= 0 || client.bottom <= 0) { EndPaint(hWnd, &paint); return; }
    if (transparent) {
        if (PaintTransparentMixer(hWnd, client, now)) {
            UpdatePaintTimer(hWnd);
            EndPaint(hWnd, &paint);
            RunQueuedClose(hWnd);
            PaceAnimation(hWnd);
            return;
        }
        Wh_Log(L"Mixer: transparent rendering failed, using opaque background, error %lu", GetLastError());
        g_transparencyFailed = true;
        ApplyTransparencyStyle(hWnd);
        ApplyWindowFrame(hWnd);
    }
    HideCornerBackdrop(Flyout::Mixer);
    g_paintMatte = -1;
    HDC dc = CreateCompatibleDC(windowDc);
    HBITMAP bitmap = CreateCompatibleBitmap(windowDc, client.right, client.bottom);
    if (!dc || !bitmap) {
        if (dc) DeleteDC(dc);
        if (bitmap) DeleteObject(bitmap);
        EndPaint(hWnd, &paint);
        return;
    }
    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
    RenderMixerContents(dc, client);
    BitBlt(windowDc, 0, 0, client.right - origin.x, client.bottom - origin.y, dc,
           origin.x, origin.y, SRCCOPY);
    SelectObject(dc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(dc);
    UpdatePaintTimer(hWnd);
    EndPaint(hWnd, &paint);
    if (arrived) SettleFlyout(hWnd);
    RunQueuedClose(hWnd);
    PaceAnimation(hWnd);
}

void ResizeMixer(HWND hWnd) {
    // A sliding flyout takes its size from PositionMixer with its next frame.
    if (g_openTime || g_closeTime) return;
    RECT windowRect;
    GetWindowRect(hWnd, &windowRect);
    SetWindowPos(hWnd, nullptr, windowRect.left, windowRect.top, PopupWidth(),
                 PopupHeight(), SWP_NOZORDER | SWP_NOACTIVATE);
}

bool GetTrayIconRect(RECT* rect) {
    NOTIFYICONIDENTIFIER identifier = {};
    identifier.cbSize = sizeof(identifier);
    identifier.hWnd = g_hWnd.load();
    identifier.uID = TRAY_ICON_ID;
    if (g_trayUsesGuid) identifier.guidItem = MIXER_TRAY_GUID;
    return SUCCEEDED(Shell_NotifyIconGetRect(&identifier, rect));
}

void PositionMixer(HWND hWnd) {
    RECT anchor = {};
    if (!GetTrayIconRect(&anchor)) {
        POINT cursor = {};
        GetCursorPos(&cursor);
        anchor = {cursor.x, cursor.y, cursor.x + 1, cursor.y + 1};
    }

    HMONITOR monitor = MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info = {sizeof(info)};
    GetMonitorInfoW(monitor, &info);

    // The taskbar flyouts of Windows 10 sit directly on the taskbar. Those of
    // Windows 11 keep the same gap from the screen's edge as from the taskbar.
    int gap = IsWindows10Style() ? 0 : Scale(12);
    g_availableAppRows = AppRowsForHeight(info.rcWork.bottom - info.rcWork.top - 2 * gap);
    ClampPageOffset();
    int width = PopupWidth();
    int height = PopupHeight();
    int x = (anchor.left + anchor.right - width) / 2;
    int y = anchor.top - height - gap;

    if (y < info.rcWork.top) {
        y = anchor.bottom + gap;
    }
    x = ClampInt(x, info.rcWork.left + gap,
                 std::max<int>(info.rcWork.left + gap, info.rcWork.right - width - gap));
    y = ClampInt(y, info.rcWork.top, std::max(info.rcWork.top, info.rcWork.bottom - height));

    // The flyout slides out from the taskbar's edge and is cut off there, so
    // that nothing of it shows over or through the taskbar. Where the tray
    // icon is not in a taskbar that takes up screen space (the taskbar hides
    // itself, or the icon is in the overflow), that edge is the icon's own.
    g_restRect = {x, y, x + width, y + height};
    g_slideFromAbove = y + height / 2 > (anchor.top + anchor.bottom) / 2;
    int edge = g_slideFromAbove
        ? std::max<int>(info.rcWork.top, std::min<int>(y, anchor.bottom))
        : std::min<int>(info.rcWork.bottom, std::max<int>(y + height, anchor.top));
    g_slideClip = {LONG_MIN / 2, LONG_MIN / 2, LONG_MAX / 2, LONG_MAX / 2};
    (g_slideFromAbove ? g_slideClip.top : g_slideClip.bottom) = edge;
    // A closed flyout is past that edge: all of it in the Windows 11 style, a
    // short way in the Windows 10 style. Windows cannot round the corners of
    // a window only a few pixels tall, so a strip of the flyout stays put.
    int hidden = g_slideFromAbove ? y + height - edge : edge - y;
    int travel = IsWindows10Style() ? Scale(50) : hidden;
    g_slideTravel = std::max(std::min(travel, hidden - Scale(20)), 0);
    // While the flyout slides, each frame puts the window where it belongs.
    if (g_openTime || g_closeTime) return;

    RECT current = {};
    if (!GetWindowRect(hWnd, &current) || current.left != x || current.top != y ||
        current.right - current.left != width || current.bottom - current.top != height) {
        SetWindowPos(hWnd, HWND_TOPMOST, x, y, width, height,
                     SWP_NOOWNERZORDER | SWP_NOACTIVATE);
    }
}

// Windows shows notifications in a layer above every window but its own, so
// they would cover the mixer. Quick Settings, which is in that layer, covers
// them instead. While the mixer is open, a notification over it is moved off
// screen, and moved back once the mixer has closed.
//
// Windows reuses a notification's window: it places it for each new
// notification, and shrinks it away when one ends. One that Windows has
// placed again in the meantime is left where Windows put it.
constexpr int NOTIFICATION_AWAY = -32000;

struct MovedNotification {
    HWND window;
    POINT home;
};
std::vector<MovedNotification> g_movedNotifications;
HWINEVENTHOOK g_notificationHook;
DWORD g_notificationProcessId;  // ShellExperienceHost of this session.

// The title Windows gives a notification's window, in the display language.
// Other windows of the process, such as Quick Settings and the clock, open
// in the same corner and must stay where they are.
const std::wstring& NotificationTitle() {
    static const std::wstring title = [] {
        WCHAR windows[MAX_PATH] = {};
        GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
        std::wstring source = L"@{" + std::wstring(windows) +
            L"\\SystemResources\\Windows.UI.ShellCommon\\Windows.UI.ShellCommon.pri"
            L"? ms-resource:///ActionCenter/AC_ToastCenter_Title}";
        WCHAR text[256] = {};
        if (SUCCEEDED(SHLoadIndirectString(source.c_str(), text, ARRAYSIZE(text), nullptr)) &&
            text[0]) {
            return std::wstring(text);
        }
        return std::wstring(L"New notification");
    }();
    return title;
}

bool IsNotificationWindow(HWND window) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (!processId || processId != g_notificationProcessId) return false;
    WCHAR className[32] = {};
    if (!GetClassNameW(window, className, ARRAYSIZE(className)) ||
        wcscmp(className, L"Windows.UI.Core.CoreWindow") != 0) {
        return false;
    }
    // Reads the title without sending a message, which could wait on a busy
    // process.
    WCHAR title[128] = {};
    InternalGetWindowText(window, title, ARRAYSIZE(title));
    return NotificationTitle() == title;
}

DWORD FindNotificationProcess() {
    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session)) return 0;
    DWORD found = 0;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W entry = {sizeof(entry)};
    for (BOOL more = Process32FirstW(snapshot, &entry); more && !found;
         more = Process32NextW(snapshot, &entry)) {
        DWORD processSession = 0;
        if (_wcsicmp(entry.szExeFile, L"ShellExperienceHost.exe") == 0 &&
            ProcessIdToSessionId(entry.th32ProcessID, &processSession) &&
            processSession == session) {
            found = entry.th32ProcessID;
        }
    }
    CloseHandle(snapshot);
    return found;
}

// Moves another process's window without waiting for it, so a busy shell
// cannot hold up the mixer.
constexpr UINT NOTIFICATION_MOVE_FLAGS = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                                         SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS;

void KeepNotificationAway(HWND window) {
    RECT rect;
    if (!IsWindowVisible(window) || !GetWindowRect(window, &rect)) return;
    auto moved = std::find_if(g_movedNotifications.begin(), g_movedNotifications.end(),
                              [&](const MovedNotification& item) { return item.window == window; });
    if (moved != g_movedNotifications.end()) {
        if (rect.left == NOTIFICATION_AWAY && rect.top == NOTIFICATION_AWAY) return;
        g_movedNotifications.erase(moved); // Windows has placed it again.
    }
    RECT overlap;
    if (!IntersectRect(&overlap, &rect, &g_restRect) || !IsNotificationWindow(window)) return;
    if (SetWindowPos(window, nullptr, NOTIFICATION_AWAY, NOTIFICATION_AWAY, 0, 0,
                     NOTIFICATION_MOVE_FLAGS)) {
        g_movedNotifications.push_back({window, {rect.left, rect.top}});
    }
}

void CALLBACK NotificationEvent(HWINEVENTHOOK, DWORD event, HWND window, LONG object,
                                LONG child, DWORD, DWORD) {
    if ((event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_LOCATIONCHANGE) && window &&
        object == OBJID_WINDOW && child == CHILDID_SELF &&
        GetAncestor(window, GA_ROOT) == window) {
        KeepNotificationAway(window);
    }
}

void KeepNotificationsAway() {
    if (!g_settings.moveNotifications) return;
    // Only the notifications' own process is watched: watching every
    // process would also report each move of the pointer.
    if (!g_notificationHook) {
        g_notificationProcessId = FindNotificationProcess();
        if (!g_notificationProcessId) return;
        g_notificationHook = SetWinEventHook(
            EVENT_OBJECT_SHOW, EVENT_OBJECT_LOCATIONCHANGE, nullptr, NotificationEvent,
            g_notificationProcessId, 0, WINEVENT_OUTOFCONTEXT);
    }
    // Notifications showing already. They are not listed with other windows,
    // but can be found under the mixer.
    int step = Scale(40);
    for (int y = g_restRect.top + step / 2; y < g_restRect.bottom; y += step) {
        for (int x = g_restRect.left + step / 2; x < g_restRect.right; x += step) {
            HWND window = GetAncestor(WindowFromPoint({x, y}), GA_ROOT);
            if (window && window != g_hWnd.load()) KeepNotificationAway(window);
        }
    }
}

void ReturnNotifications() {
    if (g_notificationHook) {
        UnhookWinEvent(g_notificationHook);
        g_notificationHook = nullptr;
    }
    for (const MovedNotification& moved : g_movedNotifications) {
        RECT rect;
        if (IsWindow(moved.window) && GetWindowRect(moved.window, &rect) &&
            rect.left == NOTIFICATION_AWAY && rect.top == NOTIFICATION_AWAY) {
            SetWindowPos(moved.window, nullptr, moved.home.x, moved.home.y, 0, 0,
                         NOTIFICATION_MOVE_FLAGS);
        }
    }
    g_movedNotifications.clear();
}

// UI-thread only. Failed initial activation is not focus loss: remember the
// actual foreground window, even if it is an external fullscreen window. A
// later change to another foreground window is a separate dismissal reason.
struct ForegroundSwitchState {
    HWND baseline = nullptr;
    ULONGLONG settleUntil = 0;

    void Start(HWND current, ULONGLONG now) {
        baseline = current;
        settleUntil = now + FOREGROUND_OPEN_GRACE_MS;
    }

    bool Observe(HWND current, HWND owner, ULONGLONG now,
                 bool busy, bool trayInteraction) {
        if (!current) return false; // Windows can temporarily report no foreground.
        if (now < settleUntil || current == owner || trayInteraction) {
            baseline = current;
            return false;
        }
        if (busy) return false; // Defer, rather than forget, an external switch.
        if (!baseline) {
            baseline = current;
            return false;
        }
        return current != baseline;
    }
};

ForegroundSwitchState g_foregroundSwitch;
bool g_foregroundSwitchWatching;

HWND MixerForegroundIdentity(HWND owner) {
    HWND foreground = GetForegroundWindow();
    if (!foreground) return nullptr;
    if (foreground == owner || IsChild(owner, foreground) ||
        GetAncestor(foreground, GA_ROOTOWNER) == owner) {
        return owner;
    }
    // Keep external top-level windows distinct, including owned application
    // dialogs and shell surfaces such as Start. Never activate them ourselves.
    HWND root = GetAncestor(foreground, GA_ROOT);
    return root ? root : foreground;
}

void SetForegroundSwitchWatch(HWND window, bool enabled) {
    KillTimer(window, TIMER_FOREGROUND_SWITCH);
    g_foregroundSwitchWatching = false;
    g_foregroundSwitch = {};
    if (!enabled || !MixerOpen(window) || g_closeQueued) return;
    g_foregroundSwitch.Start(MixerForegroundIdentity(window), GetTickCount64());
    g_foregroundSwitchWatching = SetTimer(window, TIMER_FOREGROUND_SWITCH,
                                           FOREGROUND_SWITCH_INTERVAL, nullptr) != 0;
    if (!g_foregroundSwitchWatching) {
        Wh_Log(L"Mixer: app-switch timer unavailable, error %lu", GetLastError());
    }
}

void RememberTrayPress(HWND hWnd);

bool ForegroundSwitchTrayInteraction(HWND window, ULONGLONG now) {
    // Preserve the icon's existing down/up toggle even if Explorer gains
    // foreground first. A bounded grace avoids treating stale presses as active.
    if (g_trayPressKnown && now - g_trayPressTime < FOREGROUND_TRAY_GRACE_MS) {
        return true;
    }
    bool left = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    bool other = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0 ||
                 (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
    if (!left && !other) return false;
    POINT cursor{};
    RECT icon{};
    if (!GetCursorPos(&cursor) || !GetTrayIconRect(&icon) || !PtInRect(&icon, cursor)) {
        return false;
    }
    if (left && (!g_trayPressKnown || now - g_trayPressTime >= FOREGROUND_TRAY_GRACE_MS)) {
        RememberTrayPress(window);
    }
    return true;
}

void CheckForegroundSwitch(HWND window) {
    if (!g_foregroundSwitchWatching || !g_settings.closeOnAppSwitch ||
        !MixerOpen(window) || g_closeQueued) return;
    if (g_showingMixer || g_showRequestPending) return;

    HWND current = MixerForegroundIdentity(window);
    ULONGLONG now = GetTickCount64();
    bool busy = g_sourceMenuOpen || g_outputMenuOpen || g_trayContextMenuOpen ||
                g_volumeEntry || g_dragRow != DRAG_NONE || GetCapture() == window;
    bool trayInteraction = current && current != window &&
        current != g_foregroundSwitch.baseline && !busy &&
        ForegroundSwitchTrayInteraction(window, now);
    if (g_foregroundSwitch.Observe(current, window, now, busy, trayInteraction)) {
        Wh_Log(L"Mixer: closing after foreground window switch");
        HideMixer(window);
    }
}

void ShowMixer(HWND hWnd) {
    if (g_showingMixer) {
        return;
    }
    g_showingMixer = true;
    KillTimer(hWnd, TIMER_CHECK_FOCUS);
    HideVolumeIndicator(hWnd);
    g_closeQueued = false;
    bool opening = !MixerOpen(hWnd);
    bool turning = false;
    if (opening) {
        SelectRow(DRAG_MASTER);
        RefreshAudioSessions(hWnd, true);
        UpdateMotionPreference(hWnd);
        // A flyout that is still closing turns around where it is.
        turning = g_closeTime != 0;
        g_closeTime = 0;
        g_openTime = g_motionEnabled ? AnimationClock() : 0;
        g_openWarmup = g_openTime && !turning;
        KillTimer(hWnd, TIMER_TRIM);
        g_pacedSince = 0;
        g_lastPaintTime = 0;
        g_hoverRow = DRAG_NONE;
        g_closeHovered = false;
        g_closeHoverAmount = 0;
        g_rowVisuals.clear();
    }
    PositionMixer(hWnd);
    KeepNotificationsAway();
    if (opening && g_openTime) {
        g_slideStart = turning ? g_slideOffset : static_cast<float>(g_slideTravel);
        g_fadeStart = turning ? g_fadeOpacity : IsWindows10Style() ? 0.8f : 1.0f;
    }
    if (opening && LayeredMixer()) {
        // A hidden layered window keeps its last frame, and its backdrop
        // effect appears the moment the window is shown. Present the first
        // frame before showing the window, which is fully transparent when
        // animating, so neither can flash in the final position ahead of the
        // opening animation.
        RECT client = MixerContentRect(hWnd);
        if (client.right > 0 && client.bottom > 0) {
            PaintTransparentMixer(hWnd, client, g_openTime);
        }
    } else if (opening && g_openTime) {
        PlaceFlyoutFrame(hWnd, FlyoutFrameAt(g_openTime));
    }
    ShowWindow(hWnd, SW_SHOWNORMAL);
    SetOutsideClickWatch(g_settings.closeOnOutsideClick);
    SetTimer(hWnd, TIMER_REFRESH, 1000, nullptr);
    SetPaintTimer(hWnd, g_motionEnabled ? 16 : 80);
    BOOL foreground = SetForegroundWindow(hWnd);
    if (foreground) {
        SetFocus(hWnd);
    } else if (g_settings.closeWhenFocusIsLost) {
        SetTimer(hWnd, TIMER_CHECK_FOCUS, 150, nullptr);
    }
    InvalidateRect(hWnd, nullptr, FALSE);
    UpdateWindow(hWnd);
    g_showingMixer = false;
    SetForegroundSwitchWatch(hWnd, g_settings.closeOnAppSwitch);
    Wh_Log(L"Mixer: popup shown, foreground request=%d", foreground);
}

void QueueMixerAction(HWND hWnd, bool close) {
    KillTimer(hWnd, TIMER_CHECK_FOCUS);
    if (!g_showRequestPending) {
        g_showRequestPending = true;
        g_closeRequestPending = close;
        // Return to the shell callback before showing/activating the popup.
        if (!PostMessageW(hWnd, WM_APP_SHOW_MIXER, 0, 0)) {
            g_showRequestPending = false;
            Wh_Log(L"Mixer: could not queue popup, error %lu", GetLastError());
        }
    }
}

void QueueShowMixer(HWND hWnd) {
    QueueMixerAction(hWnd, false);
}

void RememberTrayPress(HWND hWnd) {
    g_trayPressKnown = true;
    g_trayPressWasVisible = MixerOpen(hWnd);
    g_trayPressTime = GetTickCount64();
}

void QueueTrayToggle(HWND hWnd, bool keyboard) {
    // The taskbar can take focus and dismiss the popup before mouse-up.
    // Use its visibility at mouse-down, so a closing click cannot reopen it.
    bool close = !keyboard && g_trayPressKnown
        ? g_trayPressWasVisible : MixerOpen(hWnd);
    g_trayPressKnown = false;
    // Like the taskbar's own flyouts, the mixer finishes opening or closing
    // before the icon toggles it again.
    if (g_openTime || g_closeTime) {
        if (g_openTime) {
            // Pressing the icon took the focus away. Take it back, or the
            // mixer would close for having lost it.
            KillTimer(hWnd, TIMER_CHECK_FOCUS);
            if (SetForegroundWindow(hWnd)) {
                SetFocus(hWnd);
            } else if (g_settings.closeWhenFocusIsLost) {
                SetTimer(hWnd, TIMER_CHECK_FOCUS, 150, nullptr);
            }
        }
        return;
    }
    QueueMixerAction(hWnd, close);
}

// Frees what only an open mixer needs: its frame buffers and drawn text.
void TrimMixerMemory() {
    g_blackFrame.Reset();
    g_whiteFrame.Reset();
    ClearTextCache();
}

// Takes the flyout off screen, once any closing animation has run.
void CompleteHide(HWND hWnd) {
    SetForegroundSwitchWatch(hWnd, false);
    SetOutsideClickWatch(false);
    KillTimer(hWnd, TIMER_METERS);
    g_paintTimerInterval = 0;
    g_openTime = 0;
    g_closeTime = 0;
    g_openWarmup = false;
    g_closeQueued = false;
    ShowWindow(hWnd, SW_HIDE);
    RestFlyoutWindow(hWnd);
    ReturnNotifications();
    // Reopening soon is much cheaper with the buffers and text still at
    // hand, so keep them for a little while.
    if (!SetTimer(hWnd, TIMER_TRIM, 10000, nullptr)) TrimMixerMemory();
}

void HideMixer(HWND hWnd) {
    SetForegroundSwitchWatch(hWnd, false);
    SetOutsideClickWatch(false);
    FinishVolumeEntry(hWnd, false, false);
    CancelNameTooltip(hWnd);
    g_showRequestPending = false;
    KillTimer(hWnd, TIMER_CHECK_FOCUS);
    KillTimer(hWnd, TIMER_REFRESH);
    g_dragRow = DRAG_NONE;
    if (GetCapture() == hWnd) {
        ReleaseCapture();
    }
    if (g_closeTime) return; // Already on its way out.
    // Nothing of a flyout that has yet to show its first frame can be seen,
    // and the taskbar flyouts of Windows 10 close without an animation.
    if (!g_motionEnabled || !IsWindowVisible(hWnd) || g_openWarmup ||
        IsWindows10Style()) {
        CompleteHide(hWnd);
        return;
    }
    // A flyout that is still opening closes once it has arrived.
    if (g_openTime) {
        g_closeQueued = true;
        return;
    }
    g_slideStart = 0.0f;
    g_fadeStart = 1.0f;
    g_closeTime = AnimationClock();
    g_pacedSince = 0;
    SetPaintTimer(hWnd, 16);
    InvalidateRect(hWnd, nullptr, FALSE);
}

enum class TrayAction { None, Open, Menu, ToggleMute };

TrayAction GetTrayAction(UINT event, bool version4) {
    if (event == WM_MBUTTONUP) {
        return TrayAction::ToggleMute;
    }
    if (version4) {
        if (event == NIN_SELECT || event == NIN_KEYSELECT) {
            return TrayAction::Open;
        }
        if (event == WM_CONTEXTMENU) {
            return TrayAction::Menu;
        }
    } else {
        if (event == WM_LBUTTONUP) {
            return TrayAction::Open;
        }
        if (event == WM_RBUTTONUP) {
            return TrayAction::Menu;
        }
    }
    return TrayAction::None;
}

void AddTrayIcon(HWND hWnd) {
    // Windows also announces a new taskbar when the old one's icons have
    // survived, such as after a display scaling change. Adding the icon again
    // then fails, and the fallback below would add a second icon under the
    // other identity. Remove whatever is registered first; this also clears
    // an icon left behind by an instance that did not exit cleanly.
    NOTIFYICONDATAW stale = {};
    stale.cbSize = sizeof(stale);
    stale.hWnd = hWnd;
    stale.uID = TRAY_ICON_ID;
    Shell_NotifyIconW(NIM_DELETE, &stale);
    stale.uFlags = NIF_GUID;
    stale.guidItem = MIXER_TRAY_GUID;
    Shell_NotifyIconW(NIM_DELETE, &stale);

    g_trayVersion4 = false;
    g_trayUsesGuid = true;
    NOTIFYICONDATAW data = {};
    data.cbSize = sizeof(data);
    data.hWnd = hWnd;
    data.uID = TRAY_ICON_ID;
    data.guidItem = MIXER_TRAY_GUID;
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_GUID | NIF_SHOWTIP;
    data.uCallbackMessage = WM_APP_TRAY;
    data.hIcon = g_trayIcon;
    wcscpy_s(data.szTip, g_trayTip.empty() ? L"Better Volume Mixer" : g_trayTip.c_str());
    if (!Shell_NotifyIconW(NIM_ADD, &data)) {
        // A GUID can remain associated with an earlier Windhawk executable path.
        // Keep the same identity mode for all later operations on this icon.
        data.uFlags &= ~NIF_GUID;
        data.guidItem = {};
        g_trayUsesGuid = false;
        if (!Shell_NotifyIconW(NIM_ADD, &data)) {
            Wh_Log(L"Mixer: tray icon registration failed");
            return;
        }
        Wh_Log(L"Mixer: tray icon registered using window/ID fallback");
    }
    Wh_Log(L"Mixer: tray icon registered");

    data.uVersion = NOTIFYICON_VERSION_4;
    g_trayVersion4 = Shell_NotifyIconW(NIM_SETVERSION, &data) != FALSE;
    if (!g_trayVersion4) {
        Wh_Log(L"Mixer: tray icon version negotiation failed");
    }
    Wh_Log(L"Mixer: tray callback mode=%s", g_trayVersion4 ? L"v4" : L"legacy");
}

void RemoveTrayIcon(HWND hWnd) {
    NOTIFYICONDATAW data = {};
    data.cbSize = sizeof(data);
    data.hWnd = hWnd;
    data.uID = TRAY_ICON_ID;
    data.uFlags = g_trayUsesGuid ? NIF_GUID : 0;
    if (g_trayUsesGuid) data.guidItem = MIXER_TRAY_GUID;
    Shell_NotifyIconW(NIM_DELETE, &data);
}

// While the mixer is closed, changing master volume from the tray icon shows
// the result in a small indicator above the icon, which soon goes away again.
PixelBuffer g_indicatorBlack, g_indicatorWhite;

void DrawVolumeIndicator(HDC dc, const RECT& client, float volume, bool muted) {
    if (g_paintMatte >= 0) {
        FillSolidRect(dc, client, g_paintMatte ? RGB(255, 255, 255) : RGB(0, 0, 0));
        DrawWindowSurface(dc, client);
    } else {
        FillSolidRect(dc, client, g_theme.background);
    }
    RECT glyph{Scale(12), 0, Scale(40), client.bottom};
    DrawLabel(dc, VolumeGlyph(volume, muted), glyph, g_symbolFont, IconColor(),
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    WCHAR percent[16];
    swprintf_s(percent, L"%d%%", static_cast<int>(volume * 100.0f + 0.5f));
    RECT text{client.right - Scale(58), 0, client.right - Scale(14), client.bottom};
    DrawLabel(dc, percent, text, g_bodyFont, muted ? g_theme.secondaryText : g_theme.text,
              DT_RIGHT | DT_VCENTER | DT_SINGLELINE, /*percentage=*/true);
    int middle = client.bottom / 2;
    RECT rail{Scale(50), middle - Scale(2), client.right - Scale(68), middle + Scale(2)};
    DrawRoundedRect(dc, rail, Radius(2), MixColor(g_theme.background, g_theme.text, 0.3f));
    RECT fill = rail;
    fill.right = rail.left + static_cast<int>(std::lround((rail.right - rail.left) * volume));
    if (fill.right > fill.left) {
        DrawRoundedRect(dc, fill, Radius(2), muted ? g_theme.muted : g_theme.sliderFill);
    }
}

// Draws a popup the way the mixer is drawn: against black and against white
// to recover its translucency, or opaque. Then puts it on screen.
template <typename Draw>
void PaintLayeredPopup(HWND window, PixelBuffer& blackBuffer, PixelBuffer& whiteBuffer,
                       int width, int height, Draw draw) {
    if (!blackBuffer.Ensure(width, height) || !whiteBuffer.Ensure(width, height)) return;
    RECT client{0, 0, width, height};
    bool transparent = LayeredMixer();
    g_paintMatte = transparent ? 0 : -1;
    draw(blackBuffer.dc, client);
    if (transparent) {
        g_paintMatte = 1;
        draw(whiteBuffer.dc, client);
    }
    g_paintMatte = -1;
    GdiFlush();
    size_t count = static_cast<size_t>(width) * height;
    for (size_t i = 0; i < count; ++i) {
        DWORD black = blackBuffer.pixels[i];
        blackBuffer.pixels[i] = transparent
            ? RecoverPixelAlpha(black, whiteBuffer.pixels[i])
            : 0xFF000000u | (black & 0x00FFFFFFu);
    }
    POINT origin{};
    SIZE size{width, height};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(window, nullptr, nullptr, &size, blackBuffer.dc, &origin, 0, &blend,
                        ULW_ALPHA);
    SyncCornerBackdrop(window == g_volumeIndicator ? Flyout::Indicator : Flyout::List, window);
}

void PaintVolumeIndicator(int width, int height) {
    float volume = GetMasterVolume();
    bool muted = GetMasterMuted();
    PaintLayeredPopup(g_volumeIndicator, g_indicatorBlack, g_indicatorWhite, width, height,
                      [&](HDC dc, const RECT& client) {
                          DrawVolumeIndicator(dc, client, volume, muted);
                      });
}

void HideVolumeIndicator(HWND owner) {
    KillTimer(owner, TIMER_VOLUME_INDICATOR);
    if (g_volumeIndicator && IsWindowVisible(g_volumeIndicator)) {
        ShowWindow(g_volumeIndicator, SW_HIDE);
    }
}

void ShowVolumeIndicator(HWND owner) {
    if (IsWindowVisible(owner)) return; // The mixer itself shows the volume.
    RECT anchor{};
    if (!GetTrayIconRect(&anchor)) return;
    if (!g_volumeIndicator) {
        g_volumeIndicator = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED |
                WS_EX_TRANSPARENT,
            VOLUME_INDICATOR_CLASS, L"", WS_POPUP, 0, 0, 1, 1, owner, nullptr,
            GetModuleHandleW(nullptr), nullptr);
        if (!g_volumeIndicator) return;
    }
    // Placed like the mixer: above the icon, or below it on a top taskbar.
    MONITORINFO info = {sizeof(info)};
    GetMonitorInfoW(MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST), &info);
    int width = Scale(220), height = Scale(48);
    int gap = IsWindows10Style() ? 0 : Scale(12);
    int x = (anchor.left + anchor.right - width) / 2;
    int y = anchor.top - height - gap;
    if (y < info.rcWork.top) y = anchor.bottom + gap;
    x = ClampInt(x, info.rcWork.left + gap,
                 std::max<int>(info.rcWork.left + gap, info.rcWork.right - width - gap));
    y = ClampInt(y, info.rcWork.top, std::max(info.rcWork.top, info.rcWork.bottom - height));
    SetWindowPos(g_volumeIndicator, HWND_TOPMOST, x, y, width, height,
                 SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    ApplyWindowFrame(g_volumeIndicator);
    ApplyBackdropBlur(g_volumeIndicator);
    PaintVolumeIndicator(width, height);
    if (!IsWindowVisible(g_volumeIndicator)) {
        ShowWindow(g_volumeIndicator, SW_SHOWNOACTIVATE);
    }
    SetTimer(owner, TIMER_VOLUME_INDICATOR, VOLUME_INDICATOR_TIME, nullptr);
}

LRESULT CALLBACK VolumeIndicatorProc(HWND window, UINT message, WPARAM wParam,
                                     LPARAM lParam) {
    if (message == WM_WINDOWPOSCHANGED) SyncCornerBackdrop(Flyout::Indicator, window);
    if (message == WM_DESTROY) HideCornerBackdrop(Flyout::Indicator);
    if (message == WM_NCHITTEST) return HTTRANSPARENT;
    if (message == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(window, message, wParam, lParam);
}

// Tray icons get no mouse-wheel messages. While the pointer is over the icon,
// watch the mouse through a low-level hook instead, which works whatever has
// the focus and leaves the wheel working as usual everywhere else. Hooking
// only then keeps every move of the mouse from waking the mixer up.
//
// Windows holds up the mouse input of the whole system until a low-level hook
// returns, and calls it on the thread that set it. So the hook lives on a
// thread that does nothing else, never waiting for the UI thread while it
// paints a frame or refreshes the sessions.
//
// The taskbar reports the pointer moving onto the icon, but not always, so a
// slow timer also watches for it. Once armed, the hook itself notices the
// pointer leaving. Both test against a cached rect of the icon; the taskbar
// is asked for it again only when it may have changed.
constexpr UINT WM_TRAY_HOOK_ARM = WM_APP + 1; // Thread message. wParam: 1 arm, 0 disarm.
constexpr UINT WM_TRAY_HOOK_OUTSIDE = WM_APP + 2; // Reconcile the outside-click hook.
// Zero means inactive. Each open interval gets a new token so delayed clicks
// from a previous popup cannot close a newly opened one.
std::atomic<UINT_PTR> g_outsideClickEpoch{0};
UINT_PTR g_nextOutsideClickEpoch; // UI thread only.
constexpr ULONGLONG TRAY_RECT_LIFETIME = 5000;

SRWLOCK g_trayIconRectLock = SRWLOCK_INIT;
RECT g_trayIconRect{};         // Read by the hook thread, under the lock.
ULONGLONG g_trayIconRectTime;  // When the rect was last asked for.
HANDLE g_trayHookThread;
DWORD g_trayHookThreadId;

void ForgetTrayIconRect() {
    g_trayIconRectTime = 0;
}

// The taskbar says the pointer is over the icon when it reports a move, so a
// rect that does not hold the pointer then may be out of date.
bool PointerOverTrayIcon(bool taskbarSaysOver) {
    POINT cursor{};
    if (!GetCursorPos(&cursor)) return false;
    AcquireSRWLockShared(&g_trayIconRectLock);
    RECT rect = g_trayIconRect;
    ReleaseSRWLockShared(&g_trayIconRectLock);
    ULONGLONG now = GetTickCount64();
    ULONGLONG age = now - g_trayIconRectTime;
    if (!g_trayIconRectTime || age > TRAY_RECT_LIFETIME ||
        (taskbarSaysOver && !PtInRect(&rect, cursor) && age > 100)) {
        if (!GetTrayIconRect(&rect)) SetRectEmpty(&rect);
        AcquireSRWLockExclusive(&g_trayIconRectLock);
        g_trayIconRect = rect;
        ReleaseSRWLockExclusive(&g_trayIconRectLock);
        g_trayIconRectTime = now;
    }
    return PtInRect(&rect, cursor);
}

// Runs on the hook thread, so it only looks at the pointer and posts.
LRESULT CALLBACK TrayWheelHook(int code, WPARAM message, LPARAM data) {
    if (code == HC_ACTION && (message == WM_MOUSEMOVE || message == WM_MOUSEWHEEL)) {
        auto* mouse = reinterpret_cast<const MSLLHOOKSTRUCT*>(data);
        AcquireSRWLockShared(&g_trayIconRectLock);
        bool over = PtInRect(&g_trayIconRect, mouse->pt);
        ReleaseSRWLockShared(&g_trayIconRectLock);
        if (!over) {
            PostThreadMessageW(GetCurrentThreadId(), WM_TRAY_HOOK_ARM, 0, 0);
        } else if (message == WM_MOUSEWHEEL) {
            if (HWND window = g_hWnd.load()) {
                PostMessageW(window, WM_APP_TRAY_WHEEL,
                             static_cast<WPARAM>(static_cast<SHORT>(HIWORD(mouse->mouseData))),
                             0);
            }
        }
    }
    return CallNextHookEx(nullptr, code, message, data);
}

// This observer runs on the existing dedicated hook thread. It never changes
// or consumes the input, never waits on the UI, and posts only button-downs.
LRESULT CALLBACK OutsideClickHook(int code, WPARAM message, LPARAM data) {
    if (code == HC_ACTION &&
        (message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN ||
         message == WM_MBUTTONDOWN || message == WM_XBUTTONDOWN)) {
        UINT_PTR epoch = g_outsideClickEpoch.load();
        if (epoch) {
            auto* mouse = reinterpret_cast<const MSLLHOOKSTRUCT*>(data);
            if (HWND window = g_hWnd.load()) {
                PostMessageW(window, WM_APP_OUTSIDE_CLICK,
                             static_cast<WPARAM>(epoch),
                             MAKELPARAM(mouse->pt.x, mouse->pt.y));
            }
        }
    }
    return CallNextHookEx(nullptr, code, message, data);
}

DWORD WINAPI TrayHookThreadProc(LPVOID readyEvent) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG message;
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // Create the queue.
    SetEvent(static_cast<HANDLE>(readyEvent));
    HHOOK hook = nullptr;
    HHOOK outsideHook = nullptr;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (message.message == WM_TRAY_HOOK_OUTSIDE) {
            if (g_outsideClickEpoch.load() && !outsideHook) {
                outsideHook = SetWindowsHookExW(WH_MOUSE_LL, OutsideClickHook,
                                               GetModuleHandleW(nullptr), 0);
                if (!outsideHook) {
                    Wh_Log(L"Mixer: outside-click hook unavailable, error %lu", GetLastError());
                }
            } else if (!g_outsideClickEpoch.load() && outsideHook) {
                UnhookWindowsHookEx(outsideHook);
                outsideHook = nullptr;
            }
            continue;
        }
        if (message.message != WM_TRAY_HOOK_ARM) continue;
        if (message.wParam && !hook) {
            hook = SetWindowsHookExW(WH_MOUSE_LL, TrayWheelHook, GetModuleHandleW(nullptr), 0);
            if (hook) {
                g_trayWheelArmed = true;
                Wh_Log(L"Mixer: pointer over the tray icon, listening to the wheel");
            } else {
                Wh_Log(L"Mixer: tray icon scrolling unavailable, error %lu", GetLastError());
            }
        } else if (!message.wParam && hook) {
            UnhookWindowsHookEx(hook);
            hook = nullptr;
            g_trayWheelArmed = false;
            Wh_Log(L"Mixer: pointer left the tray icon");
        }
    }
    if (outsideHook) UnhookWindowsHookEx(outsideHook);
    if (hook) UnhookWindowsHookEx(hook);
    g_trayWheelArmed = false;
    return 0;
}

void StartTrayHookThread() {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) return;
    g_trayHookThread = CreateThread(nullptr, 0, TrayHookThreadProc, ready, 0, &g_trayHookThreadId);
    if (g_trayHookThread) {
        WaitForSingleObject(ready, INFINITE);
    } else {
        g_trayHookThreadId = 0;
        Wh_Log(L"Mixer: tray icon scrolling unavailable, error %lu", GetLastError());
    }
    CloseHandle(ready);
}

void StopTrayHookThread() {
    if (!g_trayHookThread) return;
    PostThreadMessageW(g_trayHookThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_trayHookThread, INFINITE);
    CloseHandle(g_trayHookThread);
    g_trayHookThread = nullptr;
    g_trayHookThreadId = 0;
}

// UI thread only. The thread message reconciles against the latest state,
// including quick hide/reopen and settings changes.
void SetOutsideClickWatch(bool enabled) {
    if (!enabled) {
        if (!g_outsideClickEpoch.exchange(0)) return;
    } else {
        if (!g_trayHookThreadId) return;
        if (!g_outsideClickEpoch.load()) {
            if (++g_nextOutsideClickEpoch == 0) ++g_nextOutsideClickEpoch;
            g_outsideClickEpoch.store(g_nextOutsideClickEpoch);
        }
    }
    if (g_trayHookThreadId && !PostThreadMessageW(g_trayHookThreadId,
            WM_TRAY_HOOK_OUTSIDE, 0, 0)) {
        Wh_Log(L"Mixer: could not update outside-click hook, error %lu", GetLastError());
        if (enabled) g_outsideClickEpoch.store(0);
    }
}

// Resolve window ownership on the UI thread, not in the low-level hook.
// In particular, do not dismiss on the tray icon: its down/up callbacks must
// finish the existing toggle, or a close click could accidentally reopen it.
void HandleOutsideClick(HWND window, UINT_PTR epoch, POINT point) {
    if (!epoch || epoch != g_outsideClickEpoch.load() ||
        !g_settings.closeOnOutsideClick || !MixerOpen(window) ||
        g_closeQueued || g_showingMixer || g_showRequestPending ||
        g_sourceMenuOpen || g_dragRow != DRAG_NONE || GetCapture() == window) return;

    HWND hit = WindowFromPoint(point);
    if (hit && (hit == window || IsChild(window, hit) ||
                GetAncestor(hit, GA_ROOTOWNER) == window)) return;

    RECT icon{};
    if (!GetTrayIconRect(&icon)) {
        AcquireSRWLockShared(&g_trayIconRectLock);
        icon = g_trayIconRect;
        ReleaseSRWLockShared(&g_trayIconRectLock);
    }
    if (PtInRect(&icon, point)) return;

    Wh_Log(L"Mixer: closing after outside click");
    HideMixer(window);
}

void ArmTrayWheel() {
    if (g_trayWheelArmed || !g_trayHookThreadId) return;
    g_trayWheelRemainder = 0;
    PostThreadMessageW(g_trayHookThreadId, WM_TRAY_HOOK_ARM, 1, 0);
}

void DisarmTrayWheel() {
    if (g_trayHookThreadId) PostThreadMessageW(g_trayHookThreadId, WM_TRAY_HOOK_ARM, 0, 0);
}

// Runs on TIMER_TRAY_WATCH, for the moves onto the icon the taskbar misses.
void WatchTrayPointer() {
    if (!g_trayWheelArmed && PointerOverTrayIcon(false)) ArmTrayWheel();
}

// Changes master volume by the mouse-wheel step for each notch. High-resolution
// wheels report fractions of a notch, which add up.
void ScrollMasterVolume(HWND hWnd, int delta) {
    g_trayWheelRemainder += delta;
    int notches = g_trayWheelRemainder / WHEEL_DELTA;
    if (!notches) return;
    g_trayWheelRemainder -= notches * WHEEL_DELTA;
    SetRowVolume(DRAG_MASTER,
                 GetMasterVolume() + notches * g_settings.volumeStep / 100.0f);
    PlayVolumeSound(DRAG_MASTER, VolumeInput::Wheel);
    if (IsWindowVisible(hWnd)) {
        InvalidateRect(hWnd, nullptr, FALSE);
    } else {
        ShowVolumeIndicator(hWnd);
    }
}

bool SpeakerShapeContains(float x, float y, bool includeWaves = true) {
    constexpr float points[][2] = {
        {1.5f, 5.5f}, {4.5f, 5.5f}, {8.0f, 2.5f},
        {8.0f, 13.5f}, {4.5f, 10.5f}, {1.5f, 10.5f}};
    bool inside = false;
    for (int i = 0, j = 5; i < 6; j = i++) {
        if ((points[i][1] > y) != (points[j][1] > y) &&
            x < (points[j][0] - points[i][0]) * (y - points[i][1]) /
                    (points[j][1] - points[i][1]) + points[i][0]) {
            inside = !inside;
        }
    }
    if (inside || !includeWaves) return inside;
    float dx = x - 6.8f, dy = y - 8.0f;
    float radius = std::sqrt(dx * dx + dy * dy);
    bool inner = dx > 2.2f && std::abs(dy) < 2.8f &&
                 std::abs(radius - 3.8f) < 0.65f;
    bool outer = dx > 3.8f && std::abs(dy) < 5.6f &&
                 std::abs(radius - 6.6f) < 0.65f;
    return inner || outer;
}

bool SpeakerMuteMarkContains(float x, float y) {
    auto segmentDistance = [](float px, float py, float ax, float ay,
                              float bx, float by) {
        float vx = bx - ax;
        float vy = by - ay;
        float wx = px - ax;
        float wy = py - ay;
        float lengthSquared = vx * vx + vy * vy;
        float t = lengthSquared > 0.0f
            ? std::max(0.0f, std::min(1.0f,
                  (wx * vx + wy * vy) / lengthSquared))
            : 0.0f;
        float dx = px - (ax + t * vx);
        float dy = py - (ay + t * vy);
        return std::sqrt(dx * dx + dy * dy);
    };

    constexpr float thickness = 0.8f;
    return segmentDistance(x, y, 10.0f, 6.0f, 14.0f, 10.0f) < thickness ||
           segmentDistance(x, y, 10.0f, 10.0f, 14.0f, 6.0f) < thickness;
}

HICON CreateSpeakerIcon(int pixels, COLORREF color, float shapeScale = 1.0f,
                        bool softenEdges = false, bool muted = false) {
    pixels = ClampInt(pixels, 16, 256);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = pixels;
    info.bmiHeader.biHeight = -pixels;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap) DeleteObject(bitmap);
        return nullptr;
    }
    auto output = static_cast<DWORD*>(bits);
    const int samples = softenEdges ? 12 : 8;
    const float sampleSpan = softenEdges ? 1.35f : 1.0f;
    for (int y = 0; y < pixels; ++y) {
        for (int x = 0; x < pixels; ++x) {
            int covered = 0;
            for (int sy = 0; sy < samples; ++sy) {
                for (int sx = 0; sx < samples; ++sx) {
                    float offsetX = ((sx + 0.5f) / samples - 0.5f) * sampleSpan;
                    float offsetY = ((sy + 0.5f) / samples - 0.5f) * sampleSpan;
                    float designX = (x + 0.5f + offsetX) * 16.0f / pixels;
                    float designY = (y + 0.5f + offsetY) * 16.0f / pixels;
                    float shapeX = 8.0f + (designX - 8.0f) / shapeScale;
                    float shapeY = 8.0f + (designY - 8.0f) / shapeScale;
                    bool inside = SpeakerShapeContains(shapeX, shapeY, !muted);
                    if (muted && SpeakerMuteMarkContains(shapeX, shapeY)) {
                        inside = true;
                    }
                    covered += inside;
                }
            }
            DWORD alpha = (covered * 255 + samples * samples / 2) / (samples * samples);
            output[y * pixels + x] = (alpha << 24) |
                ((GetRValue(color) * alpha / 255) << 16) |
                ((GetGValue(color) * alpha / 255) << 8) |
                (GetBValue(color) * alpha / 255);
        }
    }
    std::vector<BYTE> maskBits(((pixels + 15) / 16) * 2 * pixels, 0);
    HBITMAP mask = CreateBitmap(pixels, pixels, 1, 1, maskBits.data());
    HICON icon = nullptr;
    if (mask) {
        ICONINFO iconInfo{};
        iconInfo.fIcon = TRUE;
        iconInfo.hbmColor = bitmap;
        iconInfo.hbmMask = mask;
        icon = CreateIconIndirect(&iconInfo);
        DeleteObject(mask);
    }
    DeleteObject(bitmap);
    return icon;
}

HICON LoadMixerIcon(int pixels, bool tray = false, bool muted = false) {
    COLORREF color = g_theme.text;
    if (tray) {
        DWORD light = 0, size = sizeof(light);
        RegGetValueW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
        color = light ? RGB(30, 32, 36) : RGB(248, 249, 252);
    }
    if (HICON icon = CreateSpeakerIcon(pixels, color, tray ? 1.12f : 1.0f, !tray, muted)) {
        return icon;
    }
    WCHAR systemDirectory[MAX_PATH];
    UINT length = GetSystemDirectoryW(systemDirectory, ARRAYSIZE(systemDirectory));
    if (length && length < ARRAYSIZE(systemDirectory)) {
        std::wstring path(systemDirectory, length);
        path += L"\\SndVol.exe";
        if (HICON icon = ExtractSizedIcon(path, pixels)) {
            return icon;
        }
    }
    return static_cast<HICON>(LoadImageW(nullptr, IDI_APPLICATION, IMAGE_ICON,
                                         pixels, pixels, 0));
}

// Tabular figures give every digit the same width, so numbers with the same
// count of digits take the same space.
IDWriteTextLayout* CreateNumberLayout(IDWriteFactory* dwrite, IDWriteTextFormat* format,
                                      IDWriteTypography* typography, const std::wstring& text,
                                      float side, float size) {
    IDWriteTextLayout* layout = nullptr;
    UINT32 length = static_cast<UINT32>(text.size());
    if (FAILED(dwrite->CreateTextLayout(text.c_str(), length, format, side, side, &layout))) {
        return nullptr;
    }
    layout->SetFontSize(size, {0, length});
    if (typography) layout->SetTypography(typography, {0, length});
    return layout;
}

// The ink box that any number with this many digits can cover, from the
// overhangs: how far the ink reaches past the layout box, which is negative
// where it stops short. Sizing by this rather than by the number shown keeps
// a 40 as large as a 35.
bool MeasureDigits(IDWriteFactory* dwrite, IDWriteTextFormat* format,
                   IDWriteTypography* typography, size_t digits, float side, float size,
                   D2D1_RECT_F* bounds) {
    // Starts inside out, so the first digit sets every edge.
    *bounds = {side * 2.0f, side * 2.0f, -side, -side};
    for (WCHAR digit = L'0'; digit <= L'9'; ++digit) {
        IDWriteTextLayout* layout = CreateNumberLayout(
            dwrite, format, typography, std::wstring(digits, digit), side, size);
        if (!layout) return false;
        DWRITE_OVERHANG_METRICS ink{};
        HRESULT result = layout->GetOverhangMetrics(&ink);
        layout->Release();
        if (FAILED(result)) return false;
        bounds->left = std::min(bounds->left, -ink.left);
        bounds->top = std::min(bounds->top, -ink.top);
        bounds->right = std::max(bounds->right, side + ink.right);
        bounds->bottom = std::max(bounds->bottom, side + ink.bottom);
    }
    return bounds->right > bounds->left && bounds->bottom > bounds->top;
}

// A volume glyph fills the square at regular weight, which matches the
// Windows 11 wifi icon nearly pixel for pixel. A number uses the taskbar
// clock's font. Tray icons can't be larger than the small-icon size, so it
// is made as large as the widest digits allow, then scaled by the setting.
void DrawIconText(ID2D1RenderTarget* target, IDWriteFactory* dwrite, ID2D1Brush* brush,
                  PCWSTR text, bool number, float side) {
    IDWriteTextFormat* format = nullptr;
    PCWSTR face = !number ? g_symbolFace
                  : g_settings.windows10Style ? L"Segoe UI" : L"Segoe UI Variable Text";
    if (FAILED(dwrite->CreateTextFormat(
            face, nullptr, number ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, side, L"", &format))) {
        return;
    }
    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    if (!number) {
        target->DrawText(text, static_cast<UINT32>(wcslen(text)), format,
                         D2D1::RectF(0.0f, 0.0f, side, side), brush,
                         D2D1_DRAW_TEXT_OPTIONS_NO_SNAP);
        format->Release();
        return;
    }

    IDWriteTypography* typography = nullptr;
    if (SUCCEEDED(dwrite->CreateTypography(&typography))) {
        typography->AddFontFeature({DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
    }
    // A single digit is sized like two, so 5 is no larger than 50.
    size_t digits = std::max<size_t>(2, wcslen(text));
    D2D1_RECT_F ink;
    if (MeasureDigits(dwrite, format, typography, digits, side, side, &ink)) {
        float fit = std::min({1.0f, side / (ink.right - ink.left),
                              side / (ink.bottom - ink.top)});
        float size = side * fit * g_settings.trayNumberSize / 100.0f;
        IDWriteTextLayout* layout = nullptr;
        if (MeasureDigits(dwrite, format, typography, digits, side, size, &ink) &&
            (layout = CreateNumberLayout(dwrite, format, typography, text, side, size))) {
            // Whole pixels vertically keep the tops and bottoms of the digits
            // sharp.
            D2D1_POINT_2F origin{
                (side - (ink.right - ink.left)) / 2.0f - ink.left,
                std::round((side - (ink.bottom - ink.top)) / 2.0f - ink.top)};
            target->DrawTextLayout(origin, layout, brush, D2D1_DRAW_TEXT_OPTIONS_NO_SNAP);
            layout->Release();
        }
    }
    if (typography) typography->Release();
    format->Release();
}

// Draws text as an icon the way the taskbar draws its own icons: with
// DirectWrite and grayscale antialiasing. With `faintWaves`, a volume glyph
// also gets the sound waves it doesn't use, at the taskbar's 20% opacity.
HICON CreateGlyphIcon(int pixels, PCWSTR text, COLORREF color, bool number = false,
                      bool faintWaves = false) {
    // Created once and kept for the life of the process.
    static ID2D1Factory* d2d = [] {
        ID2D1Factory* factory = nullptr;
        D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &factory);
        return factory;
    }();
    static IDWriteFactory* dwrite = [] {
        IDWriteFactory* factory = nullptr;
        DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                            reinterpret_cast<IUnknown**>(&factory));
        return factory;
    }();
    if (!d2d || !dwrite) return nullptr;

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = pixels;
    info.bmiHeader.biHeight = -pixels;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    HDC dc = CreateCompatibleDC(nullptr);
    if (!bitmap || !bits || !dc) {
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
        return nullptr;
    }
    HGDIOBJ previous = SelectObject(dc, bitmap);

    // White on black: the brightness of each pixel is the glyph's coverage.
    bool drawn = false;
    ID2D1DCRenderTarget* target = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    // Drawn without the graphics card, which would take tens of megabytes for
    // the same pixels.
    D2D1_RENDER_TARGET_PROPERTIES properties = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96.0f, 96.0f);
    RECT area{0, 0, pixels, pixels};
    if (SUCCEEDED(d2d->CreateDCRenderTarget(&properties, &target)) &&
        SUCCEEDED(target->BindDC(dc, &area)) &&
        SUCCEEDED(target->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f), &brush))) {
        target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        target->BeginDraw();
        target->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f));
        float side = static_cast<float>(pixels);
        if (faintWaves) {
            // The waves are in the right half. The speaker is left out, or its
            // edges would come out heavier.
            target->PushAxisAlignedClip(D2D1::RectF(side / 2.0f, 0.0f, side, side),
                                        D2D1_ANTIALIAS_MODE_ALIASED);
            brush->SetOpacity(0.2f);
            DrawIconText(target, dwrite, brush, L"\uE995", false, side);
            brush->SetOpacity(1.0f);
            target->PopAxisAlignedClip();
        }
        DrawIconText(target, dwrite, brush, text, number, side);
        drawn = SUCCEEDED(target->EndDraw());
    }
    if (brush) brush->Release();
    if (target) target->Release();
    SelectObject(dc, previous);
    DeleteDC(dc);
    if (!drawn) {
        DeleteObject(bitmap);
        return nullptr;
    }

    DWORD ink = (static_cast<DWORD>(GetRValue(color)) << 16) |
                (static_cast<DWORD>(GetGValue(color)) << 8) | GetBValue(color);
    auto pixelsOut = static_cast<DWORD*>(bits);
    for (size_t i = 0; i < static_cast<size_t>(pixels) * pixels; ++i) {
        DWORD p = pixelsOut[i];
        DWORD coverage = std::max({(p >> 16) & 255u, (p >> 8) & 255u, p & 255u});
        pixelsOut[i] = (coverage << 24) | ink;
    }
    std::vector<BYTE> maskBits(((pixels + 15) / 16) * 2 * pixels, 0);
    HBITMAP mask = CreateBitmap(pixels, pixels, 1, 1, maskBits.data());
    HICON icon = nullptr;
    if (mask) {
        ICONINFO iconInfo{};
        iconInfo.fIcon = TRUE;
        iconInfo.hbmColor = bitmap;
        iconInfo.hbmMask = mask;
        icon = CreateIconIndirect(&iconInfo);
        DeleteObject(mask);
    }
    DeleteObject(bitmap);
    return icon;
}

int VolumePercent(float volume) {
    return static_cast<int>(volume * 100.0f + 0.5f);
}

// Removes the spaces and the one pair of quotes around a pasted path, as
// "Copy as path" adds, and expands variables such as %USERPROFILE%.
std::wstring CustomTrayIconPath(const std::wstring& setting) {
    std::wstring path = TrimSetting(setting.c_str());
    if (path.size() >= 2 && path.front() == L'"' && path.back() == L'"') {
        path = TrimSetting(path.substr(1, path.size() - 2).c_str());
    }
    if (path.find(L'%') != std::wstring::npos) {
        DWORD length = ExpandEnvironmentStringsW(path.c_str(), nullptr, 0);
        std::wstring expanded(length, L'\0');
        if (length && ExpandEnvironmentStringsW(path.c_str(), expanded.data(), length) == length) {
            expanded.resize(length - 1);
            path = std::move(expanded);
        }
    }
    return path;
}

// A square 32-bit top-down bitmap to draw an icon into, and its pixels.
HBITMAP CreateIconBitmap(int pixels, DWORD** bits) {
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), pixels, -pixels, 1, 32, BI_RGB};
    void* memory = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &memory, nullptr, 0);
    *bits = static_cast<DWORD*>(memory);
    if (bitmap && !memory) {
        DeleteObject(bitmap);
        return nullptr;
    }
    return bitmap;
}

// An icon of a bitmap from CreateIconBitmap, in straight (not premultiplied)
// alpha as icons take it. Null when every pixel is transparent. The bitmap
// stays the caller's.
HICON IconFromColorBitmap(HBITMAP bitmap, const DWORD* bits, int pixels) {
    GdiFlush();
    if (std::none_of(bits, bits + static_cast<size_t>(pixels) * pixels,
                     [](DWORD value) { return (value >> 24) != 0; })) {
        return nullptr;
    }
    std::vector<BYTE> maskBits(((pixels + 15) / 16) * 2 * pixels, 0);
    HBITMAP mask = CreateBitmap(pixels, pixels, 1, 1, maskBits.data());
    if (!mask) return nullptr;
    ICONINFO iconInfo{};
    iconInfo.fIcon = TRUE;
    iconInfo.hbmColor = bitmap;
    iconInfo.hbmMask = mask;
    HICON icon = CreateIconIndirect(&iconInfo);
    DeleteObject(mask);
    return icon;
}

// Draws an SVG with Direct2D, which Windows 10 1703 and later have, scaled
// to fit the square and centered. The SVG is laid out at its own size, or
// the icon's when it gives none, and then scaled: Direct2D does not change
// the attributes of a loaded SVG reliably, so the file is left as it is.
HICON LoadSvgIcon(const std::wstring& path, int pixels) {
    IStream* stream = nullptr;
    if (FAILED(SHCreateStreamOnFileEx(path.c_str(), STGM_READ | STGM_SHARE_DENY_NONE,
                                      FILE_ATTRIBUTE_NORMAL, FALSE, nullptr, &stream))) {
        return nullptr;
    }
    DWORD* bits = nullptr;
    HBITMAP bitmap = CreateIconBitmap(pixels, &bits);
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ previous = dc && bitmap ? SelectObject(dc, bitmap) : nullptr;
    ID2D1Factory* factory = nullptr;
    ID2D1DCRenderTarget* target = nullptr;
    ID2D1DeviceContext5* context = nullptr;
    ID2D1SvgDocument* document = nullptr;
    ID2D1SvgElement* root = nullptr;
    bool drawn = false;
    float side = static_cast<float>(pixels);
    // Drawn without the graphics card: starting that up for every icon takes far
    // longer than the drawing, and tens of megabytes.
    D2D1_RENDER_TARGET_PROPERTIES properties = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    RECT area{0, 0, pixels, pixels};
    if (previous &&
        SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &factory)) &&
        SUCCEEDED(factory->CreateDCRenderTarget(&properties, &target)) &&
        SUCCEEDED(target->BindDC(dc, &area)) &&
        SUCCEEDED(target->QueryInterface(__uuidof(ID2D1DeviceContext5),
                                         reinterpret_cast<void**>(&context))) &&
        SUCCEEDED(context->CreateSvgDocument(stream, D2D1::SizeF(side, side), &document))) {
        // The size the SVG asks for, in pixels. A viewBox maps into it.
        float width = side, height = side;
        document->GetRoot(&root);
        D2D1_SVG_LENGTH length{};
        if (root &&
            SUCCEEDED(root->GetAttributeValue(L"width", D2D1_SVG_ATTRIBUTE_POD_TYPE_LENGTH,
                                              &length, sizeof(length))) &&
            length.units == D2D1_SVG_LENGTH_UNITS_NUMBER && length.value > 0.0f) {
            width = length.value;
        }
        if (root &&
            SUCCEEDED(root->GetAttributeValue(L"height", D2D1_SVG_ATTRIBUTE_POD_TYPE_LENGTH,
                                              &length, sizeof(length))) &&
            length.units == D2D1_SVG_LENGTH_UNITS_NUMBER && length.value > 0.0f) {
            height = length.value;
        }
        float scale = std::min(side / width, side / height);
        document->SetViewportSize(D2D1::SizeF(width, height));
        target->BeginDraw();
        target->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
        target->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale) *
                             D2D1::Matrix3x2F::Translation((side - width * scale) / 2.0f,
                                                           (side - height * scale) / 2.0f));
        context->DrawSvgDocument(document);
        drawn = SUCCEEDED(target->EndDraw());
    }
    if (root) root->Release();
    if (document) document->Release();
    if (context) context->Release();
    if (target) target->Release();
    if (factory) factory->Release();
    stream->Release();
    if (previous) SelectObject(dc, previous);
    if (dc) DeleteDC(dc);
    HICON icon = nullptr;
    if (drawn) {
        // Direct2D draws premultiplied colors; icons take straight ones.
        GdiFlush();
        for (size_t i = 0; i < static_cast<size_t>(pixels) * pixels; ++i) {
            DWORD alpha = bits[i] >> 24;
            if (!alpha || alpha == 255) continue;
            auto straight = [&](int shift) {
                return std::min<DWORD>(255, (((bits[i] >> shift) & 255) * 255 + alpha / 2) /
                                                alpha) << shift;
            };
            bits[i] = (alpha << 24) | straight(16) | straight(8) | straight(0);
        }
        icon = IconFromColorBitmap(bitmap, bits, pixels);
    }
    if (bitmap) DeleteObject(bitmap);
    return icon;
}

// Any other image GDI+ reads, such as PNG, JPEG, BMP or GIF, scaled to fit
// the square and centered.
HICON LoadPictureIcon(const std::wstring& path, int pixels) {
    if (!g_gdiplusToken) return nullptr;
    Gdiplus::Bitmap source(path.c_str());
    UINT width = source.GetWidth(), height = source.GetHeight();
    if (source.GetLastStatus() != Gdiplus::Ok || !width || !height) return nullptr;
    DWORD* bits = nullptr;
    HBITMAP bitmap = CreateIconBitmap(pixels, &bits);
    if (!bitmap) return nullptr;
    bool drawn = false;
    {
        // GDI+ draws into the bitmap's own pixels, in straight alpha.
        Gdiplus::Bitmap square(pixels, pixels, pixels * 4, PixelFormat32bppARGB,
                               reinterpret_cast<BYTE*>(bits));
        Gdiplus::Graphics graphics(&square);
        graphics.Clear(Gdiplus::Color(0, 0, 0, 0));
        graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        float scale = std::min(static_cast<float>(pixels) / width,
                               static_cast<float>(pixels) / height);
        float drawnWidth = width * scale, drawnHeight = height * scale;
        // Without this, the scaling fades the picture's edges.
        Gdiplus::ImageAttributes edges;
        edges.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
        drawn = graphics.DrawImage(&source,
                    Gdiplus::RectF((pixels - drawnWidth) / 2.0f, (pixels - drawnHeight) / 2.0f,
                                   drawnWidth, drawnHeight),
                    0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height),
                    Gdiplus::UnitPixel, &edges) == Gdiplus::Ok;
        graphics.Flush(Gdiplus::FlushIntentionSync);
    }
    HICON icon = drawn ? IconFromColorBitmap(bitmap, bits, pixels) : nullptr;
    DeleteObject(bitmap);
    return icon;
}

// The user's own tray icon, `pixels` square, or null when the file can't be
// used. Icon files hold sizes of their own; Windows picks the closest.
HICON LoadCustomTrayIcon(const std::wstring& path, int pixels) {
    if (path.empty()) return nullptr;
    PCWSTR extension = PathFindExtensionW(path.c_str());
    if (_wcsicmp(extension, L".ico") == 0) {
        return static_cast<HICON>(LoadImageW(nullptr, path.c_str(), IMAGE_ICON, pixels, pixels,
                                             LR_LOADFROMFILE));
    }
    if (_wcsicmp(extension, L".svg") == 0) return LoadSvgIcon(path, pixels);
    return LoadPictureIcon(path, pixels);
}

// The icon for a volume level from a folder of them, or null. A level without
// a usable icon takes the closest one, the louder of two. Muted has no
// stand-in, as any other icon would look like there is sound; for the same
// reason, zero only stands for itself.
HICON LoadTrayIconFromFolder(const std::wstring& folder, int pixels, int level) {
    static constexpr PCWSTR NAMES[] = {L"muted", L"zero", L"low", L"medium", L"high"};
    static constexpr PCWSTR EXTENSIONS[] = {L".ico", L".svg", L".png", L".bmp",
                                            L".gif", L".jpg", L".jpeg"};
    static constexpr int CHOICES[5][4] = {
        {0, 0, 0, 0}, {1, 2, 3, 4}, {2, 3, 4, 4}, {3, 4, 2, 2}, {4, 3, 2, 2}};
    for (int choice : CHOICES[level]) {
        for (PCWSTR extension : EXTENSIONS) {
            std::wstring path = folder + L"\\" + NAMES[choice] + extension;
            if (!PathFileExistsW(path.c_str())) continue;
            if (HICON icon = LoadCustomTrayIcon(path, pixels)) return icon;
        }
    }
    return nullptr;
}

// The custom tray icon at this size and volume level, loaded again only when
// the path, the size or, for a folder, the level changed. A file that can't be
// used is tried once, not on every update.
HICON CustomTrayIcon(int pixels, int level) {
    if (g_settings.customTrayIcon.empty()) {
        if (g_customTrayIcon) DestroyIcon(g_customTrayIcon);
        g_customTrayIcon = nullptr;
        g_customTrayIconKey.clear();
        return nullptr;
    }
    bool folder = PathIsDirectoryW(g_settings.customTrayIcon.c_str());
    std::wstring key = g_settings.customTrayIcon + L"|" + std::to_wstring(pixels);
    if (folder) key += L"|" + std::to_wstring(level);
    if (key != g_customTrayIconKey) {
        if (g_customTrayIcon) DestroyIcon(g_customTrayIcon);
        g_customTrayIcon =
            folder ? LoadTrayIconFromFolder(g_settings.customTrayIcon, pixels, level)
                   : LoadCustomTrayIcon(g_settings.customTrayIcon, pixels);
        g_customTrayIconKey = std::move(key);
        if (!g_customTrayIcon) {
            Wh_Log(L"Mixer: custom tray icon '%s' could not be used; showing the volume icon",
                   g_settings.customTrayIcon.c_str());
        }
    }
    return g_customTrayIcon;
}

// The volume icon in SndVolSSO.dll, in `color`. It is drawn for each size, so
// its lines stay thin and sharp at 125% and 150% scaling, where the glyph of
// the icon font turns out heavier. Null when Windows doesn't have the icon.
HICON LoadThinVolumeIcon(int pixels, COLORREF color, float volume, bool muted) {
    HMODULE module = LoadLibraryExW(L"SndVolSSO.dll", nullptr,
                                    LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE |
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return nullptr;
    // Icons 120 to 124 are the five levels, in order.
    HICON original = static_cast<HICON>(
        LoadImageW(module, MAKEINTRESOURCEW(120 + VolumeLevel(volume, muted)), IMAGE_ICON,
                   pixels, pixels, 0));
    FreeLibrary(module);
    if (!original) return nullptr;

    // The icon is white. Keep its transparency and give every pixel the color,
    // in straight alpha as icons take it.
    HICON icon = nullptr;
    ICONINFO parts{};
    if (GetIconInfo(original, &parts)) {
        BITMAP size{};
        DWORD* bits = nullptr;
        HBITMAP bitmap = CreateIconBitmap(pixels, &bits);
        HDC dc = CreateCompatibleDC(nullptr);
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), pixels, -pixels, 1, 32, BI_RGB};
        if (bitmap && dc && parts.hbmColor &&
            GetObjectW(parts.hbmColor, sizeof(size), &size) && size.bmWidth == pixels &&
            size.bmHeight == pixels && size.bmBitsPixel == 32 &&
            GetDIBits(dc, parts.hbmColor, 0, pixels, bits, &info, DIB_RGB_COLORS) == pixels) {
            DWORD ink = (static_cast<DWORD>(GetRValue(color)) << 16) |
                        (static_cast<DWORD>(GetGValue(color)) << 8) | GetBValue(color);
            for (size_t i = 0; i < static_cast<size_t>(pixels) * pixels; ++i) {
                DWORD alpha = bits[i] & 0xFF000000u;
                bits[i] = alpha ? alpha | ink : 0;
            }
            icon = IconFromColorBitmap(bitmap, bits, pixels);
        }
        if (dc) DeleteDC(dc);
        if (bitmap) DeleteObject(bitmap);
        if (parts.hbmColor) DeleteObject(parts.hbmColor);
        if (parts.hbmMask) DeleteObject(parts.hbmMask);
    }
    DestroyIcon(original);
    return icon;
}

// The tray icon shows the volume level like the Windows volume icon does:
// muted, silent, low, medium or high. By default it is the icon font's glyph,
// which the Windows 11 taskbar shows too. In percentage mode it shows the
// number instead, and the mute icon while muted.
HICON CreateVolumeIcon(int pixels, COLORREF color, float volume, bool muted) {
    if (g_settings.trayPercent && !muted) {
        WCHAR number[8];
        swprintf_s(number, L"%d", VolumePercent(volume));
        return CreateGlyphIcon(pixels, number, color, true);
    }
    if (g_settings.trayThinIcon) {
        if (HICON icon = LoadThinVolumeIcon(pixels, color, volume, muted)) return icon;
    }
    return CreateGlyphIcon(pixels, VolumeGlyph(volume, muted), color, false, !muted);
}

HICON CreateTrayIcon(float volume, bool muted) {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    UINT trayDpi = taskbar ? GetDpiForWindow(taskbar) : 96;
    if (!trayDpi) trayDpi = 96;
    int pixels = std::max(16, GetSystemMetricsForDpi(SM_CXSMICON, trayDpi));
    if (HICON custom = CustomTrayIcon(pixels, VolumeLevel(volume, muted))) {
        if (HICON copy = CopyIcon(custom)) return copy;
    }
    DWORD light = 0, size = sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
    COLORREF color = light ? RGB(30, 32, 36) : RGB(248, 249, 252);
    HICON icon = CreateVolumeIcon(pixels, color, volume, muted);
    return icon ? icon : LoadMixerIcon(pixels, true, muted);
}

// The tooltip reads like the Windows volume icon's: "Speakers: 47%".
std::wstring TrayTip(float volume, bool muted) {
    WCHAR level[16];
    if (muted) {
        wcscpy_s(level, L"Muted");
    } else {
        swprintf_s(level, L"%d%%", VolumePercent(volume));
    }
    std::wstring device = g_endpointName.empty() ? L"Volume" : g_endpointName;
    // szTip holds 127 characters.
    size_t room = 127 - 2 - wcslen(level);
    if (device.size() > room) device = device.substr(0, room - 3) + L"...";
    return device + L": " + level;
}

// Replaces the tray icon when one is given, and the tooltip when it changed.
void SetTrayIcon(HWND hWnd, HICON tray, const std::wstring& tip) {
    bool tipChanged = tip != g_trayTip;
    if (!tray && !tipChanged) return;
    if (g_hWnd.load() == hWnd) {
        NOTIFYICONDATAW data = {};
        data.cbSize = sizeof(data);
        data.hWnd = hWnd;
        data.uID = TRAY_ICON_ID;
        if (g_trayUsesGuid) data.guidItem = MIXER_TRAY_GUID;
        data.uFlags = g_trayUsesGuid ? NIF_GUID : 0;
        if (tray) {
            data.uFlags |= NIF_ICON;
            data.hIcon = tray;
        }
        if (tipChanged) {
            data.uFlags |= NIF_TIP | NIF_SHOWTIP;
            wcscpy_s(data.szTip, tip.c_str());
        }
        if (!Shell_NotifyIconW(NIM_MODIFY, &data)) {
            Wh_Log(L"Mixer: tray icon update failed");
        }
    }
    g_trayTip = tip;
    if (!tray) return;
    if (g_trayIcon) DestroyIcon(g_trayIcon);
    g_trayIcon = tray;
}

void RefreshIconSizes(HWND hWnd) {
    bool muted = GetMasterMuted();
    float volume = GetMasterVolume();
    SetTrayIcon(hWnd, CreateTrayIcon(volume, muted), TrayTip(volume, muted));
    g_trayIconGlyph = VolumeGlyph(volume, muted);
    g_trayIconPercent = VolumePercent(volume);
    HICON master = LoadMixerIcon(Scale(24), false, muted);
    if (master) {
        if (g_masterIcon) {
            DestroyIcon(g_masterIcon);
        }
        g_masterIcon = master;
    }
    g_masterIconMuted = muted;
    for (auto& app : *g_apps) {
        if (app.icon) {
            DestroyIcon(app.icon);
        }
        app.icon = GetExecutableIcon(app.executablePath);
    }
}

// Whether the tray icon has to change for this volume: at another level, or in
// percentage mode at another number. A custom icon never shows the number.
bool TrayIconOutdated(PCWSTR glyph, int percent) {
    return !g_trayIconGlyph || wcscmp(glyph, g_trayIconGlyph) != 0 ||
           (g_settings.trayPercent && !g_customTrayIcon && percent != g_trayIconPercent);
}

// Called on every change of master volume, so it redraws only what changed:
// the tray icon when the volume crosses into another level (or, in percentage
// mode, changes by a whole percent), the master row icon when mute changes.
void RefreshMasterIcons(HWND hWnd, bool force) {
    bool muted = GetMasterMuted();
    float volume = GetMasterVolume();
    PCWSTR glyph = VolumeGlyph(volume, muted);
    int percent = VolumePercent(volume);
    bool changed = TrayIconOutdated(glyph, percent);
    SetTrayIcon(hWnd, force || changed ? CreateTrayIcon(volume, muted) : nullptr,
                TrayTip(volume, muted));
    g_trayIconGlyph = glyph;
    g_trayIconPercent = percent;
    if (!force && muted == g_masterIconMuted) {
        return;
    }

    HICON master = LoadMixerIcon(Scale(24), false, muted);
    if (master) {
        if (g_masterIcon) DestroyIcon(g_masterIcon);
        g_masterIcon = master;
    }
    g_masterIconMuted = muted;
}

std::wstring ProcessNameFromPath(const std::wstring& path) {
    size_t separator = path.find_last_of(L"\\/");
    return separator == std::wstring::npos ? path : path.substr(separator + 1);
}

bool CopyProcessName(HWND owner, const std::wstring& name) {
    if (name.empty()) return false;
    SIZE_T bytes = (name.size() + 1) * sizeof(wchar_t);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!memory) return false;

    auto* text = static_cast<wchar_t*>(GlobalLock(memory));
    if (!text) {
        GlobalFree(memory);
        return false;
    }

    std::wmemcpy(text, name.c_str(), name.size() + 1);
    GlobalUnlock(memory);

    if (!OpenClipboard(owner)) {
        GlobalFree(memory);
        return false;
    }

    bool copied = EmptyClipboard() &&
                  SetClipboardData(CF_UNICODETEXT, memory);
    CloseClipboard();

    if (!copied) GlobalFree(memory);
    return copied;
}

void RefreshSourceList(HWND window) {
    CancelNameTooltip(window);
    g_hoverRow = DRAG_NONE;
    RefreshAudioSessions(window);
    g_rowVisuals.clear();
    ResizeMixer(window);
    if (IsWindowVisible(window)) PositionMixer(window);
    InvalidateRect(window, nullptr, FALSE);
}

void ShowSourceMenu(HWND window, int row, POINT screenPoint) {
    if (g_sourceMenuOpen || g_outputMenuOpen || g_dragRow != DRAG_NONE ||
        row < 0 || row >= static_cast<int>(g_apps->size())) {
        return;
    }

    const std::wstring key = (*g_apps)[row].pinKey;
    const std::wstring processName =
        ProcessNameFromPath((*g_apps)[row].executablePath);

    FinishVolumeEntry(window, false, false);
    CancelNameTooltip(window);
    SelectRow(row);

    HMENU menu = CreatePopupMenu();
    if (!menu) return;

    AppendMenuW(menu,
                MF_STRING | (processName.empty() ? MF_GRAYED : 0),
                MENU_SOURCE_COPY_PROCESS,
                L"Copy process name");
    AppendMenuW(menu, MF_STRING, MENU_SOURCE_HIDE, L"Hide temporarily");

    g_sourceMenuOpen = true;
    SetOutsideClickWatch(false);
    KillTimer(window, TIMER_CHECK_FOCUS);
    SetForegroundWindow(window);

    UINT command = TrackPopupMenu(
        menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
        screenPoint.x, screenPoint.y, 0, window, nullptr);

    DestroyMenu(menu);

    if (IsWindow(window)) {
        if (command == MENU_SOURCE_COPY_PROCESS && !processName.empty()) {
            if (!CopyProcessName(window, processName)) {
                Wh_Log(L"Mixer: could not copy the process name to the clipboard");
                MessageBoxW(window,
                            L"Could not copy the process name. Please try again.",
                            L"Better Volume Mixer",
                            MB_OK | MB_ICONWARNING);
            }
        } else if (command == MENU_SOURCE_HIDE) {
            g_temporarilyHiddenSources.insert(key);
        }
    }

    g_sourceMenuOpen = false;
    if (g_pendingDefaultOutputChange) {
        g_pendingDefaultOutputChange = false;
        PostMessageW(window, WM_APP_DEFAULT_OUTPUT_CHANGED, 0, 0);
    }
    if (!IsWindow(window)) return;
    SetOutsideClickWatch(g_settings.closeOnOutsideClick && MixerOpen(window));

    if (command == MENU_SOURCE_HIDE) {
        RefreshSourceList(window);
    }

    PostMessageW(window, WM_NULL, 0, 0);
    InvalidateRect(window, nullptr, FALSE);

    if (g_settings.closeWhenFocusIsLost && IsWindowVisible(window)) {
        SetTimer(window, TIMER_CHECK_FOCUS, 150, nullptr);
    }
}

void OpenClassicSound(HWND owner) {
    wchar_t directory[MAX_PATH];
    UINT length = GetSystemDirectoryW(directory, ARRAYSIZE(directory));
    if (!length || length >= ARRAYSIZE(directory)) {
        Wh_Log(L"Mixer: could not locate the Windows system directory");
        return;
    }

    std::wstring control =
        std::wstring(directory, length) + L"\\control.exe";
    HINSTANCE result = ShellExecuteW(
        owner, L"open", control.c_str(), L"/name Microsoft.Sound",
        nullptr, SW_SHOWNORMAL);

    if (reinterpret_cast<INT_PTR>(result) <= 32) {
        Wh_Log(L"Mixer: could not open the classic Sound control panel");
        MessageBoxW(owner,
                    L"Windows could not open the Sound control panel.",
                    L"Better Volume Mixer",
                    MB_OK | MB_ICONWARNING);
    }
}

void OpenSystemPage(PCWSTR uri) {
    ShellExecuteW(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL);
}

// The strip of the screen that the taskbar takes up, if `point` is in it.
// `horizontal` tells whether that strip runs along the top or bottom edge.
bool TaskbarStripAt(POINT point, RECT* strip, bool* horizontal) {
    MONITORINFO info = {sizeof(info)};
    if (!GetMonitorInfoW(MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST), &info)) {
        return false;
    }
    *strip = info.rcMonitor;
    *horizontal = point.y >= info.rcWork.bottom || point.y < info.rcWork.top;
    if (point.y >= info.rcWork.bottom) {
        strip->top = info.rcWork.bottom;
    } else if (point.y < info.rcWork.top) {
        strip->bottom = info.rcWork.top;
    } else if (point.x >= info.rcWork.right) {
        strip->left = info.rcWork.right;
    } else if (point.x < info.rcWork.left) {
        strip->right = info.rcWork.left;
    } else {
        return false;
    }
    return true;
}

void ShowTrayMenu(HWND hWnd, int x, int y) {
    if (g_sourceMenuOpen || g_outputMenuOpen) return;

    HMENU menu = CreatePopupMenu();
    if (!menu) return;

    AppendMenuW(menu, MF_STRING,
                MENU_REFRESH, L"Refresh applications");

    if (!g_temporarilyHiddenSources.empty()) {
        AppendMenuW(menu, MF_STRING,
                    MENU_RESTORE_HIDDEN,
                    L"Restore temporarily hidden sources");
    }

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING,
                MENU_SOUND_SETTINGS, L"Sound settings");
    AppendMenuW(menu, MF_STRING,
                MENU_WINDOWS_MIXER, L"Windows volume mixer");
    AppendMenuW(menu, MF_STRING,
                MENU_CLASSIC_SOUND,
                L"Sound control panel");

    // Keep the menu clear of the taskbar. While the Start menu is open,
    // Windows draws the taskbar in front of menus, which would hide the part
    // of the menu that overlaps it.
    TPMPARAMS avoid = {sizeof(avoid)};
    bool horizontal = true;
    bool onTaskbar = TaskbarStripAt({x, y}, &avoid.rcExclude, &horizontal);
    UINT flags = TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON;
    if (onTaskbar) flags |= horizontal ? TPM_VERTICAL : TPM_HORIZONTAL;

    g_trayContextMenuOpen = true;
    SetOutsideClickWatch(false);
    SetForegroundWindow(hWnd);
    UINT command = static_cast<UINT>(TrackPopupMenuEx(
        menu, flags, x, y, hWnd, onTaskbar ? &avoid : nullptr));

    PostMessageW(hWnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
    g_trayContextMenuOpen = false;
    if (IsWindow(hWnd)) {
        SetOutsideClickWatch(g_settings.closeOnOutsideClick && MixerOpen(hWnd));
    }

    if (g_pendingDefaultOutputChange) {
        g_pendingDefaultOutputChange = false;
        PostMessageW(hWnd, WM_APP_DEFAULT_OUTPUT_CHANGED, 0, 0);
    }

    switch (command) {
        case MENU_OPEN:
            QueueShowMixer(hWnd);
            break;

        case MENU_REFRESH:
            RefreshAudioSessions(hWnd, true);
            if (IsWindowVisible(hWnd)) {
                ResizeMixer(hWnd);
                PositionMixer(hWnd);
            }
            break;

        case MENU_SOUND_SETTINGS:
            OpenSystemPage(L"ms-settings:sound");
            break;

        case MENU_CLASSIC_SOUND:
            OpenClassicSound(hWnd);
            break;

        case MENU_WINDOWS_MIXER:
            OpenSystemPage(L"ms-settings:apps-volume");
            break;

        case MENU_RESTORE_HIDDEN:
            g_temporarilyHiddenSources.clear();
            RefreshSourceList(hWnd);
            break;
    }
}

// Default-output switching uses the undocumented Windows shell policy interface.
static const CLSID kCLSID_PolicyConfigClient = {
    0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
static const IID kIID_IPolicyConfig = {
    0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};

struct DeviceShareModeOpaque;

// The undocumented interface used by the sound applet to change the default
// endpoint. Only SetDefaultEndpoint is called, the other methods are declared
// just to keep the vtable layout correct.
struct IPolicyConfig : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, WAVEFORMATEX*, WAVEFORMATEX*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, PINT64, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, DeviceShareModeOpaque*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, DeviceShareModeOpaque*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR deviceId, ERole role) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

struct OutputDevice {
    std::wstring id;
    std::wstring name;
    PCWSTR glyph;
};

// The icon for the kind of device, as in the Windows sound output list:
// headphones, a headset, a phone, a display, or speakers.
PCWSTR ReadEndpointGlyph(IMMDevice* device) {
    PCWSTR glyph = L"\uE7F5";
    IPropertyStore* store = nullptr;
    if (FAILED(device->OpenPropertyStore(STGM_READ, &store)) || !store) return glyph;
    PROPVARIANT value;
    PropVariantInit(&value);
    if (SUCCEEDED(store->GetValue(kEndpointFormFactor, &value)) && value.vt == VT_UI4) {
        if (value.ulVal == Headphones) {
            glyph = L"\uE7F6";
        } else if (value.ulVal == Headset) {
            glyph = L"\uE95B";
        } else if (value.ulVal == Handset) {
            glyph = L"\uE717";
        } else if (value.ulVal == DigitalAudioDisplayDevice) {
            glyph = L"\uE7F4";  // Over HDMI or DisplayPort.
        }
    }
    PropVariantClear(&value);
    store->Release();
    return glyph;
}

HRESULT SetPlaybackOutput(const std::wstring& id) {
    IPolicyConfig* policy = nullptr;
    HRESULT result = CoCreateInstance(kCLSID_PolicyConfigClient, nullptr, CLSCTX_INPROC_SERVER,
                                      kIID_IPolicyConfig, reinterpret_cast<void**>(&policy));
    if (SUCCEEDED(result)) {
        // The communications output is preserved unless the settings ask to
        // switch all audio.
        result = policy->SetDefaultEndpoint(id.c_str(), eMultimedia);
        if (SUCCEEDED(result)) result = policy->SetDefaultEndpoint(id.c_str(), eConsole);
        if (SUCCEEDED(result) && g_settings.switchCommunicationsOutput) {
            result = policy->SetDefaultEndpoint(id.c_str(), eCommunications);
        }
        policy->Release();
    }
    return result;
}

// The list of outputs under the picker, laid out like the Windows sound
// output list: long names wrap onto a second line, and the list scrolls by
// pixels. Its window never takes the focus, so the mixer stays active and
// keeps the keyboard.
struct OutputList {
    HWND window = nullptr;
    const std::vector<OutputDevice>* outputs = nullptr;
    PCWSTR message = nullptr;  // Shown in place of an empty list.
    int current = -1;          // The default output.
    int hover = -1;            // Under the pointer.
    int focus = -1;            // Chosen with the arrow keys.
    int scroll = 0;            // How far the list is scrolled, in pixels.
    int scrollTarget = 0;      // Where it is scrolling to.
    float scrollExact = 0.0f;
    int drag = -1;             // Where the scroll bar's thumb is held, or -1.
    bool barHot = false;       // The pointer is over the scroll bar.
    float barHover = 0.0f;     // How far the thumb has widened.
    bool animating = false;
    ULONGLONG lastStep = 0;
    int viewport = 0;          // Height of the area the items show in.
    int content = 0;           // Height of all the items together.
    int lineHeight = 0;        // Of the body font.
    std::vector<int> tops;     // Where each item starts within the content.
    std::vector<int> heights;
    std::vector<int> lines;    // Lines each name needs; over 2 is cut short.
    bool tracking = false;
};
OutputList g_outputList;
PixelBuffer g_outputListBlack, g_outputListWhite;

int OutputListPadding() {
    return Scale(4);
}

int OutputItemGap() {
    return Scale(4);
}

int OutputCount() {
    return static_cast<int>(g_outputList.outputs->size());
}

// One line is 32 pixels tall; a second line adds its own height.
int OutputItemHeight(int lines) {
    return std::max(Scale(32), Scale(12) + std::min(lines, 2) * g_outputList.lineHeight);
}

RECT OutputItemRect(int index, int width) {
    int padding = OutputListPadding();
    int top = padding + g_outputList.tops[index] - g_outputList.scroll;
    return {padding, top, width - padding, top + g_outputList.heights[index]};
}

RECT OutputNameRect(int index, int width) {
    RECT item = OutputItemRect(index, width);
    RECT name{item.left + Scale(34), item.top, item.right - Scale(12), item.bottom};
    if (g_outputList.lines[index] > 1) {
        // Exactly two lines tall, so a third never shows in part.
        int height = 2 * g_outputList.lineHeight + 1;
        name.top = (item.top + item.bottom - height) / 2;
        name.bottom = name.top + height;
    }
    return name;
}

int OutputNameWidth(int listWidth) {
    return listWidth - 2 * OutputListPadding() - Scale(34) - Scale(12);
}

// How many lines `text` takes in the body font when wrapped to `width`.
// Measured the way DrawSmoothLabel draws, supersampled. Also gives the
// height of one line.
int CountWrappedLines(HWND window, const std::wstring& text, int width, int* lineHeight) {
    if (g_bodyTypography && g_bodyTypography->GetLastStatus() == Gdiplus::Ok) {
        Gdiplus::Bitmap bitmap(1, 1, PixelFormat32bppARGB);
        Gdiplus::Graphics graphics(&bitmap);
        graphics.SetPageUnit(Gdiplus::UnitPixel);
        graphics.ScaleTransform(static_cast<float>(TEXT_SUPERSAMPLE),
                                static_cast<float>(TEXT_SUPERSAMPLE));
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        Gdiplus::StringFormat layout(Gdiplus::StringFormat::GenericTypographic());
        layout.SetFormatFlags(Gdiplus::StringFormatFlagsNoFitBlackBox);
        layout.SetTrimming(Gdiplus::StringTrimmingNone);
        Gdiplus::RectF line{};
        Gdiplus::RectF bounds{};
        INT fitted = 0, lines = 0;
        if (graphics.MeasureString(L"Ag", 2, g_bodyTypography, Gdiplus::PointF(0.0f, 0.0f),
                                   &layout, &line) == Gdiplus::Ok &&
            graphics.MeasureString(text.c_str(), static_cast<int>(text.size()),
                                   g_bodyTypography,
                                   Gdiplus::RectF(0.0f, 0.0f, static_cast<float>(width),
                                                  100000.0f),
                                   &layout, &bounds, &fitted, &lines) == Gdiplus::Ok) {
            *lineHeight = static_cast<int>(std::ceil(line.Height));
            return std::max(1, static_cast<int>(lines));
        }
    }
    int result = 1;
    *lineHeight = Scale(19);
    HDC dc = GetDC(window);
    if (!dc) return result;
    HGDIOBJ oldFont = SelectObject(dc, g_bodyFont);
    TEXTMETRICW metrics{};
    if (GetTextMetricsW(dc, &metrics) && metrics.tmHeight > 0) {
        *lineHeight = metrics.tmHeight;
        RECT measured{0, 0, width, 0};
        DrawTextW(dc, text.c_str(), -1, &measured, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        result = std::max<int>(1, (measured.bottom + metrics.tmHeight - 1) / metrics.tmHeight);
    }
    SelectObject(dc, oldFont);
    ReleaseDC(window, dc);
    return result;
}

// Lays out the items and works out the height of all of them together.
void LayOutOutputs(HWND owner, int listWidth) {
    int lineHeight = Scale(19);
    for (const OutputDevice& output : *g_outputList.outputs) {
        g_outputList.lines.push_back(
            CountWrappedLines(owner, output.name, OutputNameWidth(listWidth), &lineHeight));
    }
    g_outputList.lineHeight = lineHeight;
    int top = 0;
    for (int lines : g_outputList.lines) {
        g_outputList.tops.push_back(top);
        g_outputList.heights.push_back(OutputItemHeight(lines));
        top += g_outputList.heights.back() + OutputItemGap();
    }
    g_outputList.content = g_outputList.tops.empty() ? Scale(32) : top - OutputItemGap();
}

// Tall enough for the setting's number of outputs wherever the list is
// scrolled to. Two-line names make some outputs taller than others.
int OutputListWantedHeight() {
    int count = OutputCount();
    int shown = g_settings.maxVisibleOutputs;
    if (count <= shown) return g_outputList.content;
    int tallest = 0;
    for (int i = 0; i + shown <= count; ++i) {
        int last = i + shown - 1;
        tallest = std::max(tallest, g_outputList.tops[last] + g_outputList.heights[last] -
                                        g_outputList.tops[i]);
    }
    return tallest;
}

int OutputItemAt(POINT point, int width) {
    int padding = OutputListPadding();
    if (point.x < padding || point.x >= width - padding || point.y < padding ||
        point.y >= padding + g_outputList.viewport) {
        return -1;
    }
    int y = point.y - padding + g_outputList.scroll;
    for (size_t i = 0; i < g_outputList.tops.size(); ++i) {
        if (y >= g_outputList.tops[i] && y < g_outputList.tops[i] + g_outputList.heights[i]) {
            return static_cast<int>(i);
        }
    }
    return -1;  // In the gap between two items.
}

int MaxOutputScroll() {
    return std::max(0, g_outputList.content - g_outputList.viewport);
}

// To the right of the items, the width of the widened thumb and its margin.
// Empty when everything fits.
RECT OutputScrollTrack(int width) {
    if (!MaxOutputScroll()) return {};
    int padding = OutputListPadding();
    return {width - Scale(11), padding, width, padding + g_outputList.viewport};
}

RECT OutputScrollThumb(int width) {
    RECT track = OutputScrollTrack(width);
    if (IsRectEmpty(&track)) return {};
    int view = g_outputList.viewport;
    int thumb = std::max(Scale(24), MulDiv(view, view, g_outputList.content));
    int top = track.top + MulDiv(view - thumb, g_outputList.scroll, MaxOutputScroll());
    return {track.left, top, track.right, top + thumb};
}

void StartOutputAnimation() {
    if (g_outputList.animating || !g_outputList.window) return;
    g_outputList.lastStep = AnimationClock();
    g_outputList.animating =
        SetTimer(g_outputList.window, TIMER_OUTPUT_SCROLL, 15, nullptr) != 0;
}

// Scrolls smoothly over several frames, like the Wireless Quick Settings list.
void ScrollOutputList(int offset) {
    offset = ClampInt(offset, 0, MaxOutputScroll());
    if (offset == g_outputList.scrollTarget) return;
    g_outputList.scrollTarget = offset;
    StartOutputAnimation();
}

// Scrolls just far enough to show the whole item: smoothly, or at once when
// the list opens.
void RevealOutput(int index, bool smooth) {
    int target = g_outputList.scrollTarget;
    int top = g_outputList.tops[index];
    int bottom = top + g_outputList.heights[index];
    if (top < target) {
        target = top;
    } else if (bottom > target + g_outputList.viewport) {
        target = bottom - g_outputList.viewport;
    }
    target = ClampInt(target, 0, MaxOutputScroll());
    if (smooth) {
        ScrollOutputList(target);
    } else {
        g_outputList.scroll = g_outputList.scrollTarget = target;
        g_outputList.scrollExact = static_cast<float>(target);
    }
}

// The icons and names line up with those of the picker above.
void DrawOutputList(HDC dc, const RECT& client) {
    if (g_paintMatte >= 0) {
        FillSolidRect(dc, client, g_paintMatte ? RGB(255, 255, 255) : RGB(0, 0, 0));
        DrawWindowSurface(dc, client);
    } else {
        FillSolidRect(dc, client, g_theme.background);
    }
    int padding = OutputListPadding();
    if (g_outputList.outputs->empty()) {
        RECT text{padding + Scale(34), padding, client.right - padding - Scale(12),
                  padding + g_outputList.viewport};
        DrawLabel(dc, g_outputList.message, text, g_bodyFont, g_theme.secondaryText,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        return;
    }
    // Items scrolled partly out of view are cut off at the list's padding.
    IntersectClipRect(dc, 0, padding, client.right, padding + g_outputList.viewport);
    for (int i = 0; i < OutputCount(); ++i) {
        RECT item = OutputItemRect(i, client.right);
        if (item.bottom <= padding || item.top >= padding + g_outputList.viewport) continue;
        const OutputDevice& output = (*g_outputList.outputs)[i];
        bool current = i == g_outputList.current;
        bool lit = i == g_outputList.hover || i == g_outputList.focus;
        if (lit || current) {
            DrawSurface(dc, item, SurfaceRadius(8), g_theme.background, lit ? 1.0f : 0.6f);
        }
        if (current) {
            int middle = (item.top + item.bottom) / 2;
            RECT bar{item.left, middle - Scale(8), item.left + Scale(3), middle + Scale(8)};
            DrawRoundedRect(dc, bar, Radius(3), g_theme.accent);
        }
        RECT icon{item.left + Scale(4), item.top, item.left + Scale(30), item.bottom};
        DrawLabel(dc, output.glyph, icon, g_symbolFont, g_theme.text,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        UINT wrap = g_outputList.lines[i] > 1 ? DT_WORDBREAK : DT_SINGLELINE;
        DrawLabel(dc, output.name, OutputNameRect(i, client.right), g_bodyFont, g_theme.text,
                  DT_LEFT | DT_VCENTER | DT_END_ELLIPSIS | wrap);
    }
    SelectClipRgn(dc, nullptr);
    RECT thumb = OutputScrollThumb(client.right);
    if (!IsRectEmpty(&thumb)) {
        // Thin until the pointer is on it, as in Windows.
        bool held = g_outputList.drag >= 0;
        thumb.right -= Scale(3);
        thumb.left = thumb.right - Scale(2) -
                     static_cast<int>(Scale(3) * g_outputList.barHover);
        DrawRoundedRect(dc, thumb, Radius(3), MixColor(g_theme.secondaryText,
                        g_theme.background, held ? 0.1f : 0.35f));
    }
}

void PaintOutputList() {
    RECT rect;
    if (!g_outputList.window || !GetWindowRect(g_outputList.window, &rect)) return;
    PaintLayeredPopup(g_outputList.window, g_outputListBlack, g_outputListWhite,
                      rect.right - rect.left, rect.bottom - rect.top, DrawOutputList);
}

// A name too long for two lines shows in full in the mixer's name tooltip,
// after the same delay.
void UpdateOutputTooltip() {
    HWND list = g_outputList.window;
    CancelNameTooltip(list);
    int index = g_outputList.hover;
    if (index < 0 || g_outputList.lines[index] <= 2) return;
    g_nameTooltipText = (*g_outputList.outputs)[index].name;
    g_nameTooltipClipped = true;
    SetTimer(list, TIMER_NAME_TOOLTIP, NAME_TOOLTIP_DELAY, nullptr);
}

void StepOutputAnimation();

LRESULT CALLBACK OutputListProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_WINDOWPOSCHANGED) SyncCornerBackdrop(Flyout::List, window);
    if (message == WM_DESTROY) HideCornerBackdrop(Flyout::List);
    if (message == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (message == WM_TIMER && wParam == TIMER_OUTPUT_SCROLL) {
        if (g_outputList.window == window) StepOutputAnimation();
        return 0;
    }
    if (message == WM_TIMER && wParam == TIMER_NAME_TOOLTIP) {
        KillTimer(window, TIMER_NAME_TOOLTIP);
        POINT cursor{};
        if (g_nameTooltipClipped && GetCursorPos(&cursor) &&
            EnsureNameTooltip(GetWindow(window, GW_OWNER))) {
            PositionNameTooltip(cursor);
        }
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

void SetOutputHover(int index) {
    if (g_outputList.hover == index) return;
    g_outputList.hover = index;
    UpdateOutputTooltip();
    PaintOutputList();
}

// Moves the list one frame towards its scroll target, and the thumb towards
// its width. Runs on TIMER_OUTPUT_SCROLL until both arrive.
void StepOutputAnimation() {
    ULONGLONG now = AnimationClock();
    float seconds = std::min(0.05f, (now - g_outputList.lastStep) / 1000000.0f);
    g_outputList.lastStep = now;
    auto ease = [&](float current, float target, float speed) {
        if (!g_motionEnabled) return target;
        return current + (target - current) * (1.0f - std::exp(-speed * seconds));
    };

    if (g_outputList.scroll != g_outputList.scrollTarget) {
        if (std::lround(g_outputList.scrollExact) != g_outputList.scroll) {
            g_outputList.scrollExact = static_cast<float>(g_outputList.scroll);
        }
        float target = static_cast<float>(g_outputList.scrollTarget);
        g_outputList.scrollExact = ease(g_outputList.scrollExact, target, 16.0f);
        if (std::abs(g_outputList.scrollExact - target) < 0.5f) {
            g_outputList.scrollExact = target;
        }
        g_outputList.scroll = static_cast<int>(std::lround(g_outputList.scrollExact));
        // A different output is under the pointer now. Arrow keys keep their
        // own highlight.
        if (g_outputList.focus < 0 && g_outputList.drag < 0) {
            POINT cursor{};
            GetCursorPos(&cursor);
            ScreenToClient(g_outputList.window, &cursor);
            RECT client;
            GetClientRect(g_outputList.window, &client);
            int hover = g_outputList.barHot ? -1 : OutputItemAt(cursor, client.right);
            if (hover != g_outputList.hover) {
                g_outputList.hover = hover;
                UpdateOutputTooltip();
            }
        }
    }

    float wide = g_outputList.barHot || g_outputList.drag >= 0 ? 1.0f : 0.0f;
    g_outputList.barHover = ease(g_outputList.barHover, wide, 18.0f);
    if (std::abs(g_outputList.barHover - wide) < 0.001f) g_outputList.barHover = wide;

    PaintOutputList();
    if (g_outputList.scroll == g_outputList.scrollTarget && g_outputList.barHover == wide) {
        KillTimer(g_outputList.window, TIMER_OUTPUT_SCROLL);
        g_outputList.animating = false;
    }
}

// Keeps the same spot of the thumb under the pointer, without animation.
void DragOutputScrollBar(int pointerY) {
    RECT client;
    GetClientRect(g_outputList.window, &client);
    RECT thumb = OutputScrollThumb(client.right);
    int room = g_outputList.viewport - (thumb.bottom - thumb.top);
    if (room <= 0) return;
    int position = MulDiv(pointerY - g_outputList.drag - OutputListPadding(),
                          MaxOutputScroll(), room);
    position = ClampInt(position, 0, MaxOutputScroll());
    g_outputList.scroll = g_outputList.scrollTarget = position;
    g_outputList.scrollExact = static_cast<float>(position);
    PaintOutputList();
}

// Starts dragging the thumb. If the press is beside it, the thumb moves to
// the pointer first.
void PressOutputScrollBar(int pointerY) {
    RECT client;
    GetClientRect(g_outputList.window, &client);
    RECT thumb = OutputScrollThumb(client.right);
    bool onThumb = pointerY >= thumb.top && pointerY < thumb.bottom;
    g_outputList.drag = onThumb ? pointerY - thumb.top : (thumb.bottom - thumb.top) / 2;
    SetCapture(g_outputList.window);
    SetOutputHover(-1);
    DragOutputScrollBar(pointerY);
    StartOutputAnimation();
}

void FocusOutput(int index) {
    if (g_outputList.outputs->empty()) return;
    index = ClampInt(index, 0, OutputCount() - 1);
    g_outputList.focus = index;
    g_outputList.hover = -1;
    UpdateOutputTooltip();
    RevealOutput(index, true);
    PaintOutputList();
}

// Runs the list the way a menu runs, until an output is chosen (its index is
// returned) or the list is dismissed (-1).
int RunOutputList(HWND owner, const std::vector<OutputDevice>& outputs, int current,
                  PCWSTR message) {
    RECT client;
    GetClientRect(owner, &client);
    // The items line up with the picker, so the window reaches past it on
    // both sides by the list's padding.
    RECT picker = OutputPickerRect(client.right);
    InflateRect(&picker, OutputListPadding(), 0);
    MapWindowPoints(owner, nullptr, reinterpret_cast<POINT*>(&picker), 2);
    MONITORINFO info = {sizeof(info)};
    GetMonitorInfoW(MonitorFromRect(&picker, MONITOR_DEFAULTTONEAREST), &info);

    g_outputList = {};
    g_outputList.outputs = &outputs;
    g_outputList.message = message;
    g_outputList.current = current;
    int width = picker.right - picker.left;
    LayOutOutputs(owner, width);

    // Below the picker, or above it when there is more room there.
    int gap = Scale(4), padding = OutputListPadding();
    int below = info.rcWork.bottom - picker.bottom - gap;
    int above = picker.top - gap - info.rcWork.top;
    int wanted = OutputListWantedHeight();
    bool down = below >= 2 * padding + wanted || below >= above;
    int room = (down ? below : above) - 2 * padding;
    g_outputList.viewport = std::min(wanted, std::max(Scale(32), room));
    int height = 2 * padding + g_outputList.viewport;
    int y = down ? picker.bottom + gap : picker.top - gap - height;
    if (current >= 0) RevealOutput(current, false);
    g_outputList.window = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        OUTPUT_LIST_CLASS, L"", WS_POPUP, picker.left, y, width, height, owner, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!g_outputList.window) {
        Wh_Log(L"Mixer: output list unavailable, error %lu", GetLastError());
        g_outputList = {};
        return -1;
    }
    HWND list = g_outputList.window;
    ApplyWindowFrame(list);
    ApplyBackdropBlur(list);
    PaintOutputList();
    ShowWindow(list, SW_SHOWNOACTIVATE);

    int chosen = -1;
    bool done = false;
    RECT ownerAt{};
    GetWindowRect(owner, &ownerAt);
    MSG msg;
    while (!done && IsWindowVisible(owner) && !g_closeTime &&
           GetForegroundWindow() == owner) {
        // The mixer moves when it grows or shrinks, as apps start or stop
        // playing. The list goes with the picker.
        RECT ownerNow{};
        if (GetWindowRect(owner, &ownerNow) &&
            (ownerNow.left != ownerAt.left || ownerNow.top != ownerAt.top)) {
            RECT listRect{};
            GetWindowRect(list, &listRect);
            SetWindowPos(list, nullptr, listRect.left + ownerNow.left - ownerAt.left,
                         listRect.top + ownerNow.top - ownerAt.top, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            ownerAt = ownerNow;
        }
        BOOL result = GetMessageW(&msg, nullptr, 0, 0);
        if (result <= 0) {
            if (result == 0) PostQuitMessage(static_cast<int>(msg.wParam));
            break;
        }
        POINT point{GET_X_LPARAM(msg.lParam), GET_Y_LPARAM(msg.lParam)};
        switch (msg.message) {
            case WM_MOUSEMOVE:
                if (msg.hwnd != list) break;
                if (!g_outputList.tracking) {
                    TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, list, 0};
                    g_outputList.tracking = TrackMouseEvent(&track) != FALSE;
                }
                if (g_outputList.drag >= 0) {
                    DragOutputScrollBar(point.y);
                    continue;
                }
                {
                    RECT track = OutputScrollTrack(width);
                    bool hot = PtInRect(&track, point) != FALSE;
                    if (hot != g_outputList.barHot) {
                        g_outputList.barHot = hot;
                        StartOutputAnimation();
                    }
                    g_outputList.focus = -1;
                    SetOutputHover(hot ? -1 : OutputItemAt(point, width));
                }
                continue;
            case WM_MOUSELEAVE:
                if (msg.hwnd != list) break;
                g_outputList.tracking = false;
                if (g_outputList.drag < 0 && g_outputList.barHot) {
                    g_outputList.barHot = false;
                    StartOutputAnimation();
                }
                SetOutputHover(-1);
                continue;
            case WM_LBUTTONDOWN:
            case WM_LBUTTONDBLCLK:
            case WM_RBUTTONDOWN:
            case WM_MBUTTONDOWN:
                if (msg.hwnd == list) {
                    // An output is chosen on release.
                    RECT track = OutputScrollTrack(width);
                    if ((msg.message == WM_LBUTTONDOWN || msg.message == WM_LBUTTONDBLCLK) &&
                        PtInRect(&track, point)) {
                        PressOutputScrollBar(point.y);
                    }
                    continue;
                }
                // A click anywhere else closes the list. One on the picker
                // does only that; any other click on the mixer goes on to it.
                done = true;
                if (msg.hwnd == owner) {
                    RECT box = OutputPickerRect(client.right);
                    if (!PtInRect(&box, point)) {
                        PostMessageW(owner, msg.message, msg.wParam, msg.lParam);
                    }
                }
                continue;
            case WM_LBUTTONUP:
                if (msg.hwnd != list) break;
                if (g_outputList.drag >= 0) {
                    g_outputList.drag = -1;
                    ReleaseCapture();
                    RECT track = OutputScrollTrack(width);
                    g_outputList.barHot = PtInRect(&track, point) != FALSE;
                    StartOutputAnimation();
                    continue;
                }
                chosen = OutputItemAt(point, width);
                done = chosen >= 0;
                continue;
            case WM_MOUSEWHEEL:
                if (g_outputList.drag < 0) {
                    ScrollOutputList(g_outputList.scrollTarget -
                                     MulDiv(GET_WHEEL_DELTA_WPARAM(msg.wParam), Scale(48),
                                            WHEEL_DELTA));
                }
                continue;
            case WM_SYSKEYDOWN:
                done = true;
                continue;
            case WM_KEYDOWN: {
                int at = g_outputList.focus >= 0 ? g_outputList.focus
                    : g_outputList.hover >= 0 ? g_outputList.hover : -1;
                switch (msg.wParam) {
                    case VK_UP:
                        FocusOutput(at >= 0 ? at - 1 : current >= 0 ? current : OutputCount() - 1);
                        break;
                    case VK_DOWN:
                        FocusOutput(at >= 0 ? at + 1 : current >= 0 ? current : 0);
                        break;
                    case VK_HOME:
                        FocusOutput(0);
                        break;
                    case VK_END:
                        FocusOutput(OutputCount() - 1);
                        break;
                    case VK_PRIOR:
                    case VK_NEXT:
                        ScrollOutputList(g_outputList.scrollTarget +
                                         (msg.wParam == VK_NEXT ? 1 : -1) *
                                             g_outputList.viewport);
                        break;
                    case VK_RETURN:
                    case VK_SPACE:
                        chosen = at;
                        done = true;
                        break;
                    case VK_ESCAPE:
                    case VK_TAB:
                        done = true;
                        break;
                }
                continue;
            }
            case WM_CHAR:
            case WM_SYSCHAR:
                continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_outputList.drag >= 0 && GetCapture() == list) ReleaseCapture();
    CancelNameTooltip(list);
    DestroyWindow(list);
    g_outputList = {};
    g_outputListBlack.Reset();
    g_outputListWhite.Reset();
    return chosen;
}

void ShowOutputPicker(HWND window) {
    CancelNameTooltip(window);
    if (g_outputMenuOpen || g_dragRow != DRAG_NONE) return;
    g_outputMenuOpen = true;
    KillTimer(window, TIMER_CHECK_FOCUS);
    std::vector<OutputDevice> outputs;
    std::wstring currentId;
    std::wstring communicationsId;
    IMMDeviceEnumerator* enumerator = nullptr;
    HRESULT result = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
        CLSCTX_INPROC_SERVER, __uuidof(IMMDeviceEnumerator),
        reinterpret_cast<void**>(&enumerator));
    if (SUCCEEDED(result)) {
        IMMDevice* current = nullptr;
        if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &current))) {
            LPWSTR id = nullptr;
            if (SUCCEEDED(current->GetId(&id)) && id) {
                currentId = id; CoTaskMemFree(id);
            }
            current->Release();
        }
        if (g_settings.switchCommunicationsOutput) {
            IMMDevice* communications = nullptr;
            if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eCommunications,
                &communications))) {
                LPWSTR id = nullptr;
                if (SUCCEEDED(communications->GetId(&id)) && id) {
                    communicationsId = id;
                    CoTaskMemFree(id);
                }
                communications->Release();
            }
        }
        IMMDeviceCollection* collection = nullptr;
        result = enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &collection);
        if (SUCCEEDED(result)) {
            UINT count = 0; collection->GetCount(&count);
            for (UINT i = 0; i < count; ++i) {
                IMMDevice* device = nullptr;
                if (FAILED(collection->Item(i, &device))) continue;
                LPWSTR id = nullptr;
                if (SUCCEEDED(device->GetId(&id)) && id) {
                    outputs.push_back({id, ReadEndpointName(device), ReadEndpointGlyph(device)});
                    CoTaskMemFree(id);
                }
                device->Release();
            }
            collection->Release();
        }
        enumerator->Release();
    }
    std::sort(outputs.begin(), outputs.end(), [](const auto& a, const auto& b) {
        int order = _wcsicmp(a.name.c_str(), b.name.c_str());
        return order ? order < 0 : a.id < b.id;
    });
    int current = -1;
    for (size_t i = 0; i < outputs.size(); ++i) {
        if (outputs[i].id == currentId) current = static_cast<int>(i);
    }
    SetForegroundWindow(window);
    InvalidateRect(window, nullptr, FALSE);  // The picker's arrow turns up.
    int selected = RunOutputList(window, outputs, current,
        FAILED(result) ? L"Could not load audio outputs" : L"No available audio outputs");
    if (!IsWindow(window)) {
        g_outputMenuOpen = false;
        return;
    }
    bool communicationsDiffer = g_settings.switchCommunicationsOutput && selected >= 0 && outputs[selected].id != communicationsId;
    // The list marks the multimedia output as current. When switching all
    // audio, choosing it again still moves the communications output to it.
    if (selected >= 0 && (selected != current || communicationsDiffer)) {
        result = SetPlaybackOutput(outputs[selected].id);
        if (FAILED(result)) {
            Wh_Log(L"Mixer: output switch failed: 0x%08lX", static_cast<unsigned long>(result));
            MessageBoxW(window, L"Windows could not fully switch the audio output. The device may have disconnected."
                        L"\n\nYou can also select an output in Windows Sound settings.",
                        L"Better Volume Mixer", MB_OK | MB_ICONWARNING);
        }
        SelectRow(DRAG_MASTER);
        RefreshAudioSessions(window, true);
        g_scrollRow = 0;
        g_rowVisuals.clear();
        PositionMixer(window);
    }
    g_outputMenuOpen = false;
    if (g_pendingDefaultOutputChange) {
        g_pendingDefaultOutputChange = false;
        PostMessageW(window, WM_APP_DEFAULT_OUTPUT_CHANGED, 0, 0);
    }
    InvalidateRect(window, nullptr, FALSE);
    if (g_settings.closeWhenFocusIsLost && IsWindowVisible(window))
        SetTimer(window, TIMER_CHECK_FOCUS, 150, nullptr);
}

void HandlePointerMove(HWND hWnd, POINT point) {
    UpdateNameTooltip(hWnd, point);
    RECT client;
    GetClientRect(hWnd, &client);
    RECT closeRect = CloseButtonRect(client.right);
    RECT pickerRect = OutputPickerRect(client.right);
    bool outputHovered = PtInRect(&pickerRect, point) != FALSE;
    if (outputHovered != g_outputHovered) {
        g_outputHovered = outputHovered;
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    bool closeHovered = PtInRect(&closeRect, point) != FALSE;
    int pageHovered = -1;
    if (PageCount() > 1) {
        for (bool next : {false, true}) {
            RECT button = PageButtonRect(next, client);
            if (PtInRect(&button, point)) pageHovered = next ? 1 : 0;
        }
    }
    if (pageHovered != g_hoverPageButton) {
        g_hoverPageButton = pageHovered;
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    if (closeHovered != g_closeHovered) {
        g_closeHovered = closeHovered;
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    int row = RowFromPoint(point);
    bool thumbHovered = false;
    bool iconHovered = false;
    if (row != DRAG_NONE) {
        RECT slider = SliderRectForRow(VisibleRowForDataRow(row), client.right);
        float volume = row == DRAG_MASTER ? g_masterPaintVolume
                                          : (*g_apps)[row].volume;
        thumbHovered = SliderThumbContains(slider, volume, point);
        RECT icon = IconTileRectForRow(VisibleRowForDataRow(row));
        iconHovered = g_settings.muteWithIcon && g_dragRow == DRAG_NONE &&
                      PtInRect(&icon, point);
    }
    g_pointer = point;
    if (row != g_hoverRow || thumbHovered != g_hoverThumb || iconHovered != g_hoverIcon) {
        g_hoverRow = row;
        g_hoverThumb = thumbHovered;
        g_hoverIcon = iconHovered;
        InvalidateRect(hWnd, nullptr, FALSE);
    }

    if (!g_mouseTracking) {
        TRACKMOUSEEVENT tracking = {sizeof(tracking), TME_LEAVE, hWnd, 0};
        TrackMouseEvent(&tracking);
        g_mouseTracking = true;
    }

    if (g_dragRow != DRAG_NONE && (GetKeyState(VK_LBUTTON) & 0x8000)) {
        ApplyVolumeFromPoint(hWnd, g_dragRow, point.x);
    }
}

LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam,
                            LPARAM lParam) {
    // While the flyout opens or closes, painting places its backdrop.
    if (message == WM_WINDOWPOSCHANGED && !g_openTime && !g_closeTime) {
        SyncCornerBackdrop(Flyout::Mixer, hWnd);
    }
    if (message == g_taskbarCreatedMessage && g_taskbarCreatedMessage) {
        ForgetTrayIconRect();
        AddTrayIcon(hWnd);
        // The new taskbar can have another size; a custom icon is loaded again.
        g_customTrayIconKey.clear();
        RefreshMasterIcons(hWnd, true);
        return 0;
    }

    // A flyout on its way out no longer reacts to input. One that is still
    // on its way in is put in place first, and takes a click where the
    // pointer then is over it.
    if (g_closeTime) {
        if ((message >= WM_MOUSEFIRST && message <= WM_MOUSELAST) ||
            (message >= WM_KEYFIRST && message <= WM_KEYLAST) ||
            message == WM_CONTEXTMENU) {
            return 0;
        }
    } else if (g_openTime && (message == WM_LBUTTONDOWN || message == WM_MBUTTONDOWN ||
                              message == WM_MOUSEWHEEL || message == WM_CONTEXTMENU)) {
        SettleFlyout(hWnd);
        if (message == WM_LBUTTONDOWN || message == WM_MBUTTONDOWN) {
            DWORD position = GetMessagePos();
            POINT point = {GET_X_LPARAM(position), GET_Y_LPARAM(position)};
            ScreenToClient(hWnd, &point);
            lParam = MAKELPARAM(point.x, point.y);
        }
    }

    switch (message) {
        case WM_CREATE: {
            Gdiplus::GdiplusStartupInput startup;
            if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &startup, nullptr) != Gdiplus::Ok) {
                g_gdiplusToken = 0;
                Wh_Log(L"Mixer: typography initialization failed; using GDI text");
            }
            CreateFonts(hWnd);
            UpdateTheme();

            // Bind the master endpoint before anything queries its mute state.
            // This registers the IAudioEndpointVolumeCallback immediately so
            // the tray icon and middle-click mute stay accurate even while the
            // mixer is hidden.
            BindDefaultEndpointVolume(hWnd);

            RefreshIconSizes(hWnd);
            ApplyTransparencyStyle(hWnd);
            ApplyWindowFrame(hWnd);
            if (HasDefaultVolumeRules()) {
                RefreshAudioSessions(hWnd);
                StartDefaultVolumeNotifications(hWnd);
            }
            RefreshMasterIcons(hWnd, true);

            // Watch for default-output changes for as long as the window
            // exists, so tray mute controls always target the current device.
            // The notifications reach this UI thread as a window message.
            IMMDeviceEnumerator* uiEnumerator = nullptr;
            if (SUCCEEDED(CoCreateInstance(
                    __uuidof(MMDeviceEnumerator), nullptr,
                    CLSCTX_INPROC_SERVER, __uuidof(IMMDeviceEnumerator),
                    reinterpret_cast<void**>(&uiEnumerator))) &&
                uiEnumerator) {
                auto* uiNotification = new EndpointNotification(nullptr);
                uiNotification->SetWindow(hWnd);
                if (SUCCEEDED(uiEnumerator->RegisterEndpointNotificationCallback(
                        uiNotification))) {
                    g_uiDeviceEnumerator = uiEnumerator;
                    g_uiEndpointNotification = uiNotification;
                } else {
                    Wh_Log(L"Mixer: default output notification registration failed");
                    uiNotification->Release();
                    uiEnumerator->Release();
                }
            }
            return 0;
        }

        case WM_APP_TRAY: {
            UINT event = g_trayVersion4 ? LOWORD(lParam)
                                        : static_cast<UINT>(lParam);
            if (event == WM_LBUTTONDOWN || event == WM_LBUTTONDBLCLK) {
                RememberTrayPress(hWnd);
            }
            if (event == WM_MOUSEMOVE && !g_trayWheelArmed && PointerOverTrayIcon(true)) {
                ArmTrayWheel();
            }
            TrayAction action = GetTrayAction(event, g_trayVersion4);
            if (action != TrayAction::None) {
                Wh_Log(L"Mixer: tray action event=0x%X", event);
            }
            if (action == TrayAction::ToggleMute) {
                ToggleRowMute(DRAG_MASTER);
                InvalidateRect(hWnd, nullptr, FALSE);
                ShowVolumeIndicator(hWnd);
            } else if (action == TrayAction::Open) {
                QueueTrayToggle(hWnd, event == NIN_KEYSELECT);
            } else if (action == TrayAction::Menu) {
                g_trayPressKnown = false;
                // The tray callback's WM_CONTEXTMENU coordinates are not
                // reliable. Anchor keyboard menus at the icon and others at
                // the cursor.
                POINT cursor = {};
                GetCursorPos(&cursor);
                RECT iconRect = {};
                if (GetKeyState(VK_RBUTTON) >= 0 && GetTrayIconRect(&iconRect)) {
                    cursor = {iconRect.left, iconRect.bottom};
                }
                ShowTrayMenu(hWnd, cursor.x, cursor.y);
            }
            return 0;
        }

        case WM_APP_SHOW_MIXER:
            if (g_showRequestPending) {
                g_showRequestPending = false;
                if (g_closeRequestPending) {
                    HideMixer(hWnd);
                } else {
                    ShowMixer(hWnd);
                }
            }
            return 0;

        case WM_APP_OUTSIDE_CLICK:
            HandleOutsideClick(hWnd, static_cast<UINT_PTR>(wParam),
                               {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
            return 0;

        case WM_APP_FINISH_VOLUME_ENTRY:
            if (g_volumeEntry && static_cast<ULONG_PTR>(lParam) == g_volumeEntryGeneration) {
                FinishVolumeEntry(hWnd, wParam != 0, wParam != 0);
            }
            return 0;

        case WM_APP_AUDIO_CHANGED:
            g_audioUiRefreshPosted.store(false);
            if (MixerOpen(hWnd)) {
                RefreshAudioSessions(hWnd);
                PositionMixer(hWnd);
                POINT point{};
                if (GetCursorPos(&point)) {
                    ScreenToClient(hWnd, &point);
                    UpdateNameTooltip(hWnd, point);
                }
            }
            return 0;

        case WM_APP_MASTER_STATE_CHANGED:
            RefreshMasterIcons(hWnd);
            return 0;

        case WM_APP_DEFAULT_OUTPUT_CHANGED: {
            // A popup menu's modal loop delivers this message while the menu
            // is on screen. Shell_NotifyIconW (via RefreshMasterIcons) talks
            // to the taskbar and can demote the popup inside the topmost
            // band; the STA COM calls in BindDefaultEndpointVolume re-enter
            // the menu's message pump. Defer the whole update until the menu
            // closes and re-post the message from the menu paths below.
            if (g_sourceMenuOpen || g_outputMenuOpen) {
                g_pendingDefaultOutputChange = true;
                return 0;
            }
            bool canRefresh =
                MixerOpen(hWnd) && g_dragRow == DRAG_NONE &&
                !g_volumeEntry;
            if (canRefresh) {
                RefreshAudioSessions(hWnd);
                PositionMixer(hWnd);
            } else {
                BindDefaultEndpointVolume(hWnd);
            }
            RefreshMasterIcons(hWnd, true);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }

        case WM_APP_RELOAD_SETTINGS:
            FinishFlyoutMotion(hWnd);
            FinishVolumeEntry(hWnd, false, false);
            CancelNameTooltip(hWnd);
            SelectRow(DRAG_MASTER);
            StopDefaultVolumeNotifications();
            LoadSettings();
            SetOutsideClickWatch(g_settings.closeOnOutsideClick && MixerOpen(hWnd) &&
                                 !g_sourceMenuOpen && !g_trayContextMenuOpen);
            CreateFonts(hWnd);  // The visual style selects the font families.
            if (!g_settings.moveNotifications) {
                ReturnNotifications();
            } else if (IsWindowVisible(hWnd)) {
                KeepNotificationsAway();
            }
            if (IsWindowVisible(hWnd)) {
                SetTimer(hWnd, TIMER_REFRESH, 1000, nullptr);
            } else {
                KillTimer(hWnd, TIMER_REFRESH);
            }
            StartDefaultVolumeNotifications(hWnd);
            g_transparencyFailed = false;
            // The frosted glass backdrop is tinted with the theme color.
            UpdateTheme();
            ApplyTransparencyStyle(hWnd);
            ApplyWindowFrame(hWnd);
            UpdateMotionPreference(hWnd);
            RefreshIconSizes(hWnd);
            RefreshAudioSessions(hWnd);
            ResizeMixer(hWnd);
            if (IsWindowVisible(hWnd)) {
                PositionMixer(hWnd);
            }
            SetForegroundSwitchWatch(hWnd, g_settings.closeOnAppSwitch);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_TIMER:
            if (wParam == TIMER_NAME_TOOLTIP) {
                ShowNameTooltip(hWnd);
                return 0;
            }
            if (wParam == TIMER_VOLUME_INDICATOR) {
                HideVolumeIndicator(hWnd);
                return 0;
            }
            if (wParam == TIMER_VOLUME_SOUND) {
                KillTimer(hWnd, TIMER_VOLUME_SOUND);
                MessageBeep(MB_OK);
                return 0;
            }
            if (wParam == TIMER_TRAY_WATCH) {
                WatchTrayPointer();
                return 0;
            }
            if (wParam == TIMER_TRIM) {
                KillTimer(hWnd, TIMER_TRIM);
                if (!IsWindowVisible(hWnd)) TrimMixerMemory();
                return 0;
            }
            if (wParam == TIMER_FOREGROUND_SWITCH) {
                CheckForegroundSwitch(hWnd);
                return 0;
            }
            if (wParam == TIMER_CHECK_FOCUS) {
                KillTimer(hWnd, TIMER_CHECK_FOCUS);
                HWND foreground = GetForegroundWindow();
                bool mixerOwnsFocus = foreground == hWnd ||
                    (foreground && GetAncestor(foreground, GA_ROOTOWNER) == hWnd);
                if (!g_showingMixer && !g_showRequestPending && !g_outputMenuOpen &&
                    !g_sourceMenuOpen && g_settings.closeWhenFocusIsLost && MixerOpen(hWnd) &&
                    !mixerOwnsFocus && GetCapture() != hWnd) {
                    Wh_Log(L"Mixer: closing after confirmed focus loss");
                    HideMixer(hWnd);
                }
                return 0;
            }
            if (wParam == TIMER_METERS && IsWindowVisible(hWnd)) {
                // Paint messages drive the opening and closing animations.
                // Should they ever stop coming, do not leave the flyout
                // stranded half way.
                ULONGLONG sliding = g_closeTime ? g_closeTime : g_openTime;
                if (sliding && AnimationClock() - sliding > 1000000) {
                    FinishFlyoutMotion(hWnd);
                }
                InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            if (wParam == TIMER_REFRESH) {
                // KillTimer doesn't remove a timer message already in the queue.
                if (MixerOpen(hWnd)) {
                    RefreshAudioSessions(hWnd);
                    PositionMixer(hWnd);
                    POINT point{};
                    if (GetCursorPos(&point)) {
                        ScreenToClient(hWnd, &point);
                        UpdateNameTooltip(hWnd, point);
                    }
                }
                return 0;
            }
            break;

        case WM_PAINT:
            if (IsWindowVisible(hWnd)) {
                PaintMixer(hWnd);
            } else {
                ValidateRect(hWnd, nullptr);
            }
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_MOUSEMOVE: {
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            HandlePointerMove(hWnd, point);
            return 0;
        }

        // The hook only sends the wheel while the pointer is on the icon.
        case WM_APP_TRAY_WHEEL:
            ScrollMasterVolume(hWnd, static_cast<SHORT>(wParam));
            return 0;

        case WM_MOUSELEAVE:
            if (!g_outputMenuOpen) CancelNameTooltip(hWnd);
            g_outputHovered = false;
            g_mouseTracking = false;
            g_hoverRow = DRAG_NONE;
            g_hoverThumb = false;
            g_hoverIcon = false;
            g_closeHovered = false;
            g_hoverPageButton = -1;
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_LBUTTONDOWN: {
            CancelNameTooltip(hWnd);
            FinishVolumeEntry(hWnd, false, false);
            SetFocus(hWnd);
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            RECT client;
            GetClientRect(hWnd, &client);

            RECT closeRect = CloseButtonRect(client.right);
            if (PtInRect(&closeRect, point)) {
                HideMixer(hWnd);
                return 0;
            }

            RECT pickerRect = OutputPickerRect(client.right);
            if (PtInRect(&pickerRect, point)) {
                ShowOutputPicker(hWnd);
                return 0;
            }
            if (PageCount() > 1) {
                for (bool next : {false, true}) {
                    RECT button = PageButtonRect(next, client);
                    if (PtInRect(&button, point)) {
                        ChangePage(hWnd, next ? 1 : -1);
                        return 0;
                    }
                }
            }

            int row = RowFromPoint(point);
            if (row == DRAG_NONE) {
                return 0;
            }
            SelectRow(row);
            InvalidateRect(hWnd, nullptr, FALSE);
            int visibleRow = VisibleRowForDataRow(row);
            RECT percentRect = PercentRectForRow(visibleRow, client.right);
            if (g_settings.exactVolumeEntry && PtInRect(&percentRect, point)) {
                BeginVolumeEntry(hWnd, row);
                return 0;
            }
            RECT pinRect = PinRectForRow(visibleRow, client.right);
            if (row >= 0 && PtInRect(&pinRect, point)) {
                ToggleSourcePin(hWnd, row);
                return 0;
            }
            RECT muteRect = g_settings.muteWithIcon ? IconTileRectForRow(visibleRow)
                                                    : MuteRectForRow(visibleRow, client.right);
            if (PtInRect(&muteRect, point)) {
                ToggleRowMute(row);
                InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }

            RECT sliderRect = SliderHitRect(visibleRow, client.right);
            if (PtInRect(&sliderRect, point)) {
                g_dragRow = row;
                SetCapture(hWnd);
                ApplyVolumeFromPoint(hWnd, row, point.x);
            }
            return 0;
        }

        case WM_CONTEXTMENU: {
            if (reinterpret_cast<HWND>(wParam) != hWnd) break;

            POINT screenPoint{
                GET_X_LPARAM(lParam),
                GET_Y_LPARAM(lParam)
            };
            int row;

            if (screenPoint.x == -1 && screenPoint.y == -1) {
                row = g_selectedRow;
                if (row < g_scrollRow ||
                    row >= g_scrollRow + VisibleAppCount()) {
                    return 0;
                }

                RECT client{};
                GetClientRect(hWnd, &client);
                RECT name =
                    NameRectForRow(VisibleRowForDataRow(row), client.right);
                screenPoint = {name.left, name.bottom};
                ClientToScreen(hWnd, &screenPoint);
            } else {
                POINT clientPoint = screenPoint;
                ScreenToClient(hWnd, &clientPoint);

                RECT client{};
                GetClientRect(hWnd, &client);
                if (!PtInRect(&client, clientPoint)) return 0;

                row = RowFromPoint(clientPoint);
            }

            ShowSourceMenu(hWnd, row, screenPoint);
            return 0;
        }

        case WM_MBUTTONDOWN: {
            CancelNameTooltip(hWnd);
            if (g_dragRow != DRAG_NONE) return 0;
            FinishVolumeEntry(hWnd, false, false);
            int row = RowFromPoint({GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
            if (row != DRAG_NONE) {
                SelectRow(row);
                ToggleRowMute(row);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONUP:
            if (g_dragRow != DRAG_NONE) {
                int row = g_dragRow;
                g_dragRow = DRAG_NONE;
                ReleaseCapture();
                PlayVolumeSound(row, VolumeInput::Release);
            }
            return 0;

        case WM_CAPTURECHANGED:
            g_dragRow = DRAG_NONE;
            return 0;

        case WM_MOUSEWHEEL: {
            if (g_volumeEntry || g_dragRow != DRAG_NONE) return 0;
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hWnd, &point);
            RECT client;
            GetClientRect(hWnd, &client);
            if (!PtInRect(&client, point)) return 0;
            int row = RowFromPoint(point);

            int notches = GET_WHEEL_DELTA_WPARAM(wParam) / WHEEL_DELTA;
            if (row != DRAG_NONE && notches) {
                float current = row == DRAG_MASTER ? GetMasterVolume()
                                                   : (*g_apps)[row].volume;
                SetRowVolume(row, current + notches *
                                              g_settings.volumeStep / 100.0f);
                PlayVolumeSound(row, VolumeInput::Wheel);
                InvalidateRect(hWnd, nullptr, FALSE);
            } else if (!g_apps->empty() && notches) {
                ChangePage(hWnd, -notches);
            }
            return 0;
        }

        case WM_KEYDOWN:
            if (HandleRowKey(hWnd, wParam, lParam)) return 0;
            if (wParam == VK_ESCAPE) {
                HideMixer(hWnd);
                return 0;
            }
            if (wParam == VK_PRIOR || wParam == VK_NEXT) {
                ChangePage(hWnd, wParam == VK_NEXT ? 1 : -1);
                return 0;
            }
            break;

        case WM_ACTIVATE:
            // The output list closes with the focus; make sure it hears of it.
            if (LOWORD(wParam) == WA_INACTIVE && g_outputList.window) {
                PostMessageW(hWnd, WM_NULL, 0, 0);
            }
            if (LOWORD(wParam) != WA_INACTIVE) {
                KillTimer(hWnd, TIMER_CHECK_FOCUS);
            } else if (!g_showingMixer && !g_showRequestPending && !g_outputMenuOpen && !g_sourceMenuOpen &&
                g_settings.closeWhenFocusIsLost && MixerOpen(hWnd)) {
                // Activation can arrive before the tray's mouse-down callback,
                // so note a press on the icon here as well.
                POINT cursor = {};
                RECT iconRect = {};
                if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) &&
                    GetCursorPos(&cursor) && GetTrayIconRect(&iconRect) &&
                    PtInRect(&iconRect, cursor)) {
                    RememberTrayPress(hWnd);
                }
                // Do not hide inside a synchronous activation transition.
                // Recheck the actual foreground window after the shell settles.
                SetTimer(hWnd, TIMER_CHECK_FOCUS, 150, nullptr);
            }
            break;

        case WM_DWMCOLORIZATIONCOLORCHANGED:
            // The slider and other accent-colored controls use g_theme.accent.
            // Refresh it immediately when Windows changes the system accent,
            // even when the mixer itself is forced to the light or dark theme.
            UpdateTheme();
            if (g_settings.accentBackground) {
                // The background can change too, and with it the frosted
                // glass tint and the text color of the master icon.
                ApplyBackdropBlur(hWnd);
                RefreshMasterIcons(hWnd, true);
            }
            InvalidateRect(hWnd, nullptr, FALSE);
            break;

        case WM_SETTINGCHANGE: {
            UpdateMotionPreference(hWnd);
            bool immersiveColorChanged =
                lParam && wcscmp(reinterpret_cast<PCWSTR>(lParam),
                                 L"ImmersiveColorSet") == 0;
            if (g_settings.theme == L"system" || immersiveColorChanged) {
                UpdateTheme();
                ApplyBackdropBlur(hWnd);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            if (immersiveColorChanged) {
                RefreshIconSizes(hWnd);
            }
            break;
        }

        case WM_DISPLAYCHANGE:
            FinishVolumeEntry(hWnd, false, false);
            CancelNameTooltip(hWnd);
            RefreshIconSizes(hWnd);
            InvalidateRect(hWnd, nullptr, FALSE);
            break;

        case WM_DPICHANGED: {
            FinishFlyoutMotion(hWnd);
            FinishVolumeEntry(hWnd, false, false);
            CancelNameTooltip(hWnd);
            g_dpi = HIWORD(wParam);
            CreateFonts(hWnd);
            RefreshIconSizes(hWnd);
            RECT* suggested = reinterpret_cast<RECT*>(lParam);
            SetWindowPos(hWnd, nullptr, suggested->left, suggested->top,
                         PopupWidth(), PopupHeight(),
                         SWP_NOZORDER | SWP_NOACTIVATE);
            PositionMixer(hWnd);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }

        case WM_DESTROY:
            SetForegroundSwitchWatch(hWnd, false);
            SetOutsideClickWatch(false);
            FinishVolumeEntry(hWnd, false, false);
            CancelNameTooltip(hWnd);
            StopDefaultVolumeNotifications();

            if (g_uiDeviceEnumerator && g_uiEndpointNotification) {
                g_uiDeviceEnumerator->UnregisterEndpointNotificationCallback(
                    g_uiEndpointNotification);
            }
            if (g_uiEndpointNotification) {
                g_uiEndpointNotification->Release();
                g_uiEndpointNotification = nullptr;
            }
            if (g_uiDeviceEnumerator) {
                g_uiDeviceEnumerator->Release();
                g_uiDeviceEnumerator = nullptr;
            }

            if (g_nameTooltip) {
                DestroyWindow(g_nameTooltip);
                g_nameTooltip = nullptr;
            }
            KillTimer(hWnd, TIMER_VOLUME_INDICATOR);
            if (g_volumeIndicator) {
                DestroyWindow(g_volumeIndicator);
                g_volumeIndicator = nullptr;
            }
            g_indicatorBlack.Reset();
            g_indicatorWhite.Reset();
            g_blackFrame.Reset();
            g_whiteFrame.Reset();
            KillTimer(hWnd, TIMER_METERS);
            KillTimer(hWnd, TIMER_REFRESH);
            KillTimer(hWnd, TIMER_CHECK_FOCUS);
            KillTimer(hWnd, TIMER_TRIM);
            g_showRequestPending = false;
            g_openTime = 0;
            g_closeTime = 0;
            g_closeQueued = false;
            KillTimer(hWnd, TIMER_TRAY_WATCH);
            DisarmTrayWheel();
            ReturnNotifications();
            RemoveTrayIcon(hWnd);
            ReleaseAudioData();
            g_activatedSessions.clear();
            g_liveSessions.clear();
            g_temporarilyHiddenSources.clear();
            AcquireSRWLockExclusive(&g_defaultVolumeLock);
            g_appliedDefaultVolumes.clear();
            ReleaseSRWLockExclusive(&g_defaultVolumeLock);
            g_liveDefaultSessions.clear();
            g_rowVisuals.clear();
            ClearIconCache();
            if (g_masterIcon) {
                DestroyIcon(g_masterIcon);
                g_masterIcon = nullptr;
            }
            if (g_customTrayIcon) {
                DestroyIcon(g_customTrayIcon);
                g_customTrayIcon = nullptr;
            }
            g_customTrayIconKey.clear();
            DeleteFonts();
            if (g_gdiplusToken) {
                Gdiplus::GdiplusShutdown(g_gdiplusToken);
                g_gdiplusToken = 0;
            }
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hWnd, message, wParam, lParam);
}

constexpr PCWSTR WINDOW_CLASS_NAME = L"WindhawkBetterTaskbarVolumeMixer";

DWORD WINAPI ThreadProc(LPVOID) {
    Wh_Log(L"Mixer: UI thread started, PID=%lu", GetCurrentProcessId());
    if (!SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) {
        Wh_Log(L"Mixer: per-monitor DPI setup failed, error %lu", GetLastError());
    }
    HRESULT comResult = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    Wh_Log(L"Mixer: COM initialization result=0x%08lX",
           static_cast<unsigned long>(comResult));
    if (FAILED(comResult)) {
        SetEvent(g_windowReadyEvent);
        return 1;
    }

    g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    // No CS_DROPSHADOW: that shadow stays behind when the flyout slides open,
    // and Windows 11 gives a rounded window a shadow of its own.
    windowClass.style = CS_DBLCLKS;
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = GetModuleHandleW(nullptr);
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.lpszClassName = WINDOW_CLASS_NAME;

    if (!RegisterClassExW(&windowClass)) {
        Wh_Log(L"RegisterClassExW failed, error %u", GetLastError());
        SetEvent(g_windowReadyEvent);
        if (g_trayIcon) {
            DestroyIcon(g_trayIcon);
            g_trayIcon = nullptr;
        }
        if (SUCCEEDED(comResult)) {
            CoUninitialize();
        }
        return 1;
    }

    WNDCLASSEXW entryClass{};
    entryClass.cbSize = sizeof(entryClass);
    entryClass.lpfnWndProc = VolumeEntryProc;
    entryClass.hInstance = windowClass.hInstance;
    entryClass.hCursor = LoadCursorW(nullptr, IDC_IBEAM);
    entryClass.lpszClassName = VOLUME_ENTRY_CLASS;
    if (!RegisterClassExW(&entryClass)) {
        UnregisterClassW(WINDOW_CLASS_NAME, windowClass.hInstance);
        SetEvent(g_windowReadyEvent);
        CoUninitialize();
        return 1;
    }

    WNDCLASSEXW tooltipClass{};
    tooltipClass.cbSize = sizeof(tooltipClass);
    tooltipClass.lpfnWndProc = NameTooltipProc;
    tooltipClass.hInstance = windowClass.hInstance;
    tooltipClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    tooltipClass.lpszClassName = NAME_TOOLTIP_CLASS;
    if (!RegisterClassExW(&tooltipClass)) {
        UnregisterClassW(VOLUME_ENTRY_CLASS, windowClass.hInstance);
        UnregisterClassW(WINDOW_CLASS_NAME, windowClass.hInstance);
        SetEvent(g_windowReadyEvent);
        CoUninitialize();
        return 1;
    }

    // Without its class, the volume indicator never shows.
    WNDCLASSEXW indicatorClass{};
    indicatorClass.cbSize = sizeof(indicatorClass);
    indicatorClass.lpfnWndProc = VolumeIndicatorProc;
    indicatorClass.hInstance = windowClass.hInstance;
    indicatorClass.lpszClassName = VOLUME_INDICATOR_CLASS;
    if (!RegisterClassExW(&indicatorClass)) {
        Wh_Log(L"Mixer: volume indicator unavailable, error %lu", GetLastError());
    }

    // Without its class, the output picker opens no list.
    WNDCLASSEXW outputListClass{};
    outputListClass.cbSize = sizeof(outputListClass);
    outputListClass.lpfnWndProc = OutputListProc;
    outputListClass.hInstance = windowClass.hInstance;
    outputListClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    outputListClass.lpszClassName = OUTPUT_LIST_CLASS;
    if (!RegisterClassExW(&outputListClass)) {
        Wh_Log(L"Mixer: output list unavailable, error %lu", GetLastError());
    }

    HWND hWnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST, WINDOW_CLASS_NAME, L"Volume mixer",
        WS_POPUP, 0, 0, 420, 400, nullptr, nullptr, windowClass.hInstance,
        nullptr);
    if (!hWnd) {
        Wh_Log(L"CreateWindowExW failed, error %u", GetLastError());
        UnregisterClassW(OUTPUT_LIST_CLASS, windowClass.hInstance);
        UnregisterClassW(VOLUME_INDICATOR_CLASS, windowClass.hInstance);
        UnregisterClassW(NAME_TOOLTIP_CLASS, windowClass.hInstance);
        UnregisterClassW(VOLUME_ENTRY_CLASS, windowClass.hInstance);
        UnregisterClassW(WINDOW_CLASS_NAME, windowClass.hInstance);
        SetEvent(g_windowReadyEvent);
        if (g_trayIcon) {
            DestroyIcon(g_trayIcon);
            g_trayIcon = nullptr;
        }
        if (SUCCEEDED(comResult)) {
            CoUninitialize();
        }
        return 1;
    }

    g_hWnd.store(hWnd);
    Wh_Log(L"Mixer: window created, HWND=%p", static_cast<void*>(hWnd));
    AddTrayIcon(hWnd);
    StartTrayHookThread();
    SetTimer(hWnd, TIMER_TRAY_WATCH, 500, nullptr);
    SetEvent(g_windowReadyEvent);

    MSG message;
    BOOL result;
    while ((result = GetMessageW(&message, nullptr, 0, 0)) != 0) {
        if (result == -1) {
            Wh_Log(L"Mixer: GetMessage failed, error %lu", GetLastError());
            break;
        }
        if (message.hwnd == g_volumeEdit && message.message == WM_KEYDOWN) {
            if (message.wParam == VK_RETURN || message.wParam == VK_ESCAPE) {
                FinishVolumeEntry(hWnd, message.wParam == VK_RETURN, true);
                continue;
            }
            if (message.wParam == 'A' && (GetKeyState(VK_CONTROL) & 0x8000)) {
                SendMessageW(g_volumeEdit, EM_SETSEL, 0, -1);
                continue;
            }
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    if (IsWindow(hWnd)) DestroyWindow(hWnd);
    g_hWnd.store(nullptr);
    FreeCornerBackdrops();
    StopTrayHookThread();
    g_apps.reset();
    UnregisterClassW(OUTPUT_LIST_CLASS, windowClass.hInstance);
    UnregisterClassW(VOLUME_INDICATOR_CLASS, windowClass.hInstance);
    UnregisterClassW(NAME_TOOLTIP_CLASS, windowClass.hInstance);
    UnregisterClassW(VOLUME_ENTRY_CLASS, windowClass.hInstance);
    UnregisterClassW(WINDOW_CLASS_NAME, windowClass.hInstance);
    if (g_trayIcon) {
        DestroyIcon(g_trayIcon);
        g_trayIcon = nullptr;
    }

    if (SUCCEEDED(comResult)) {
        CoUninitialize();
    }
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    Wh_Log(L"Mixer: initializing tool");
    LoadSettings();

    g_windowReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_windowReadyEvent) {
        Wh_Log(L"Mixer: CreateEvent failed, error %lu", GetLastError());
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"Mixer: CreateThread failed, error %lu", GetLastError());
        CloseHandle(g_windowReadyEvent);
        g_windowReadyEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_windowReadyEvent) {
        WaitForSingleObject(g_windowReadyEvent, 5000);
    }
    if (HWND hWnd = g_hWnd.load()) {
        PostMessageW(hWnd, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    if (g_windowReadyEvent) {
        WaitForSingleObject(g_windowReadyEvent, 5000);
    }
    if (HWND hWnd = g_hWnd.load()) {
        PostMessageW(hWnd, WM_CLOSE, 0, 0);
    }
    if (g_thread) {
        DWORD result = WaitForSingleObject(g_thread, 5000);
        if (result != WAIT_OBJECT_0) {
            // The caller immediately exits this dedicated tool process. Keep
            // handles alive until then: the UI thread might still use them.
            Wh_Log(L"Mixer: UI shutdown did not complete; exiting the dedicated tool process");
            return;
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_windowReadyEvent) {
        CloseHandle(g_windowReadyEvent);
        g_windowReadyEvent = nullptr;
    }
}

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
