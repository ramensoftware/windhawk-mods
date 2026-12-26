// ==WindhawkMod==
// @id              glass-desktop-widgets
// @name            Glass Desktop Widgets
// @description     macOS-style frosted glass desktop widgets: volume, battery alarms, calendar, to-do list, music player, playback controls, sunrise/sunset, moon, clocks, CPU/RAM, storage, data usage, top apps, power button, and internet speed in the taskbar clock
// @version         1.0
// @author          Rikkap
// @github          https://github.com/mercyblack011
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lgdiplus -ldwmapi -lgdi32 -luser32 -lshell32 -ladvapi32 -liphlpapi -lshcore -lcomdlg32 -lruntimeobject -lwinmm -lversion -lpdh -lpowrprof -lshlwapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Glass Desktop Widgets

![Glass Desktop Widgets](https://raw.githubusercontent.com/mercyblack011/glass-desktop-widgets/main/images/desktop.png)

Premium, macOS-style frosted glass widgets that live on your desktop.

The glass is rendered by the mod itself: your wallpaper is blurred, toned with
a smoky tint and clipped to perfectly anti-aliased rounded corners, with a thin
light rim, a soft drop shadow and the widget's label underneath.

## Widgets
| Widget | What it does |
|---|---|
| **Switches** | Volume slider (drag or scroll), sound settings button, mute toggle |
| **Battery** | Ring gauge + percentage, lightning bolt when plugged in, red when low. **Alarms:** rings when charging reaches your unplug level and when the battery drops to your plug-in level |
| **Calendar** | Month grid with today highlighted + to-do list. Click a to-do to tick it, scroll to change month, click the weekday row to go back to today |
| **Sunset / Sunrise** | Sun-path curve with the sun's live position and next sunset/sunrise time |
| **Moon** | Procedurally rendered moon showing the real current phase |
| **Clock** | Analog clock with a smooth second hand |
| **System** | Live CPU and RAM rings |
| **Storage** | Used / free space for your fixed drives |
| **Top apps** | The 5 apps that used the most internet today, with icons and usage bars (same records as Settings > Data usage) |
| **Power** | One-click power button: shut down, restart, sleep, hibernate, lock, sign out or screen off (chosen in settings). Right-click for the other actions |
| **To-do list** | Your own task list: + adds a task, click a task to tick it, right-click to delete or clear completed |
| **Music player** | Album art, title, artist, progress and previous / play-pause / next for whatever is playing (Spotify, browsers, VLC...) |
| **Playback** | Compact play-pause / previous / next card over the album art |
| **Network** | Live download / upload speed, sparkline, and today's real data usage (same source as Settings > Data usage, updated every second) |

## Using it
- **Drag** a widget to move it (positions are remembered, snaps to a 10 px grid).
- **Layout: Auto-arrange** packs the visible widgets into a neat grid (the text
  clock goes top-right) and keeps them fixed. **Lock positions** stops dragging
  in manual mode. Right-click > *Auto-arrange now* tidies a manual layout.
- **Right-click** for: lock positions, reset layout, hide widget, show hidden widgets, refresh.
- In *Pinned to desktop* mode the widgets are attached to the desktop itself:
  they sit on the wallpaper below your windows and stay visible on **Win+D**
  (Show desktop). They come back automatically after a restart or if Explorer
  rebuilds the desktop.

## Taskbar speed meter
Shows live upload and download speed on the taskbar, using the same Windows
performance counters as Task Manager. By default it goes **inside the taskbar
clock**, e.g. `🔼 0.00 MB/s | Dec 26 2026` over `🔽 0.00 MB/s | 12:10:05 AM`.
Both clock lines can be edited with `%up%`, `%down%`, `%total%`, `%date%` and
`%time%`. To update every second, the mod turns on Windows' "Show seconds in
system tray clock" setting while this mode is on (and restores it afterwards).

**Turn off Taskbar Clock Customization's speed lines (or that mod) when using
this**, otherwise both mods change the same clock text.

## Battery alarms
- **Unplug alarm:** rings when the charger is connected and the battery reaches
  the level you set (default 100%). Stops by itself when you unplug.
- **Plug-in alarm:** rings when running on battery and it drops to the level
  you set (default 20%). Stops by itself when you plug in.
- Click the battery widget, or **OK** on the pop-up, to silence it. It won't
  ring again for the same event until the situation changes.
- Pick a built-in Windows alarm sound or your own .wav / .mp3 in settings, or
  right-click the battery widget > *Choose alarm sound...* / *Test alarm sound*.

## Tips
- Set **Latitude / Longitude** for correct sunrise/sunset times.
- **Text clock fonts:** right-click the text clock > *Choose weekday font...*
  and pick the font file (e.g. Anurati .otf). The mod installs it for your
  user and applies it immediately. Same for the date / time font (Quicksand Bold).
- The glass shows your blurred *wallpaper* (like macOS desktop widgets). It
  follows wallpaper and slideshow changes automatically.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- widgets:
  - switches: true
    $name: Switches (volume)
  - battery: true
    $name: Battery
  - calendar: true
    $name: Calendar + to-do
  - sun: true
    $name: Sunset / sunrise
  - moon: true
    $name: Moon phase
  - clock: true
    $name: Analog clock
  - system: true
    $name: System (CPU / RAM)
  - storage: true
    $name: Storage
  - network: true
    $name: Network speed
  - textClock: true
    $name: Text clock (big spaced weekday)
  - topApps: true
    $name: Top 5 apps using the internet
  - power: true
    $name: Power button
  - todoList: true
    $name: To-do list
  - music: true
    $name: Music player (album art + controls)
  - playback: true
    $name: Playback controls (compact)
  $name: Widgets to show
- layout: manual
  $name: Layout
  $options:
  - manual: Manual (drag widgets anywhere)
  - auto: Auto-arrange (neat grid, re-arranges itself)
- lockPositions: false
  $name: Lock positions (widgets can't be dragged)
- textClockStyle:
  - size: 64
    $name: Size
    $description: Height of the weekday letters in pixels (e.g. 40 small, 64 default, 110 huge)
  - color: "#FFFFFF"
    $name: Weekday colour
    $description: Hex colour, e.g. #FFFFFF, #A8C7FF, or #B3FFFFFF for 70% opacity
  - detailColor: "#FFFFFF"
    $name: Date and time colour
  - letterSpacing: 55
    $name: Letter spacing (% of size)
  - font: Anurati
    $name: Weekday font
    $description: Font name (e.g. Anurati) or the full path to a .ttf/.otf file, e.g. C:\Fonts\Anurati-Regular.otf. Falls back to Bahnschrift Light
  - detailFont: Quicksand
    $name: Date / time font
    $description: Font name (e.g. Quicksand) or the full path to a .ttf file. Falls back to Bahnschrift SemiBold
  - showDate: true
    $name: Show date
  - showTime: true
    $name: Show time
  - showSeconds: false
    $name: Show seconds
  - shadow: true
    $name: Soft text shadow
  $name: Text clock style
- powerButton:
  - action: shutdown
    $name: What the power button does
    $description: Runs immediately when you click it, without asking
    $options:
    - shutdown: Shut down
    - restart: Restart
    - sleep: Sleep
    - hibernate: Hibernate
    - lock: Lock
    - signout: Sign out
    - screenoff: Turn off the screen
  - color: auto
    $name: Button colour
    $description: '"auto" matches the widget theme (white on dark glass), "action" uses a colour per action (red shut down, blue sleep...), or any hex colour like #FFFFFF, #A8C7FF, #CCFF6B6B'
  - confirm: false
    $name: Ask before running
    $description: Leave off to run the action straight away on click
  $name: Power button
- speedMeter:
  - enabled: true
    $name: Show internet speed on the taskbar
  - position: clock
    $name: Position
    $options:
    - clock: Inside the taskbar clock
    - tray: Separate, next to the tray icons
    - left: Separate, left end of the taskbar
  - clockTopLine: "\U0001F53C %up% | %date%"
    $name: Clock top line
    $description: 'Used with "Inside the taskbar clock". Patterns: %up% %down% %total% %date% %time%'
  - clockBottomLine: "\U0001F53D %down% | %time%"
    $name: Clock bottom line
  - clockDateFormat: "MMM dd yyyy"
    $name: Clock date format (%date%)
    $description: e.g. MMM dd yyyy, ddd dd MMM, dd/MM/yyyy
  - clockTimeFormat: "hh':'mm':'ss tt"
    $name: Clock time format (%time%)
    $description: e.g. hh':'mm':'ss tt (12-hour), HH':'mm':'ss (24-hour), h':'mm tt
  - clockEverySecond: true
    $name: Update the clock every second
    $description: Turns on Windows' "Show seconds in system tray clock" while the speed is shown in the clock
  - format: mbs
    $name: Speed format
    $options:
    - mbs: MB/s
    - mbsDynamic: MB/s or KB/s (dynamic)
    - mbits: Mbit/s
    - mbitsDynamic: Mbit/s or Kbit/s (dynamic)
  - fontSize: 12
    $name: Font size
  - textColor: auto
    $name: Text colour
    $description: '"auto" follows the taskbar theme, or a hex colour like #FFFFFF'
  - arrowColor: "#4CC2FF"
    $name: Arrow colour
  - offset: 0
    $name: Move left / right (pixels)
    $description: Negative moves it left, positive moves it right
  $name: Taskbar speed meter
- batteryAlarm:
  - enabled: true
    $name: Battery alarms on
  - fullLevel: 100
    $name: Unplug alarm at (%)
    $description: Rings when charging reaches this level, e.g. 80 or 100
  - lowLevel: 20
    $name: Plug-in alarm at (%)
    $description: Rings when the battery drops to this level, e.g. 15 or 20
  - sound: alarm1
    $name: Alarm sound
    $options:
    - alarm1: Alarm 1
    - alarm2: Alarm 2
    - alarm3: Alarm 3
    - alarm4: Alarm 4
    - alarm5: Alarm 5
    - ring1: Ring 1
    - ring2: Ring 2
    - ring3: Ring 3
    - custom: Custom sound file
  - customSound: ""
    $name: Custom sound file
    $description: Full path to a .wav or .mp3 file (used when Alarm sound is "Custom"). You can also right-click the battery widget > Choose alarm sound...
  - volume: 80
    $name: Alarm volume (0-100)
  - popup: true
    $name: Show a pop-up message (OK stops the alarm)
  $name: Battery alarm
- todos:
  - Do the Laundry
  $name: To-do items
  $description: Shown in the calendar widget (up to 5). Click an item on the widget to tick it off.
- latitude: "6.9271"
  $name: Latitude
  $description: Decimal degrees, north positive. Used for sunrise/sunset (e.g. 51.5072 for London)
- longitude: "79.8612"
  $name: Longitude
  $description: Decimal degrees, east positive (e.g. -0.1276 for London)
- use24Hour: true
  $name: 24-hour time
- weekStartsOnMonday: false
  $name: Week starts on Monday
- clockSeconds: true
  $name: Clock second hand
- glass: frosted
  $name: Glass style
  $options:
  - frosted: Frosted (smoky, like macOS)
  - clear: Clear (more wallpaper colour)
  - solid: Solid
- theme: dark
  $name: Theme
  $options:
  - dark: Dark
  - light: Light
  - auto: Follow Windows
- tintOpacity: 62
  $name: Glass tint (0-100)
  $description: Higher = darker / more opaque glass
- blurStrength: 70
  $name: Blur strength (0-100)
- cornerRadius: 22
  $name: Corner radius
- shadow: true
  $name: Drop shadow
- scale: 100
  $name: Size (%)
- zOrder: desktop
  $name: Layer
  $options:
  - desktop: Pinned to desktop (stays on Win+D)
  - normal: Normal window
  - topmost: Always on top
- showLabels: true
  $name: Show labels under widgets
- snapToGrid: true
  $name: Snap to grid while dragging
- originX: 40
  $name: Default layout X
- originY: 40
  $name: Default layout Y
- spacing: 22
  $name: Spacing between widgets
- fontFamily: ""
  $name: Custom font (optional)
  $description: Leave empty for Segoe UI Variable
*/
// ==/WindhawkModSettings==

#include <windowsx.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <commdlg.h>
#include <mmsystem.h>
#include <shobjidl.h>
#include <shellscalingapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#include <winsock2.h>
#pragma clang diagnostic pop
#include <ws2ipdef.h>
#include <iphlpapi.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <powrprof.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <shlwapi.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <atomic>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>

using namespace Gdiplus;

// ---------------------------------------------------------------------------
// Constants / types
// ---------------------------------------------------------------------------

static const float kPi = 3.14159265358979f;
static const double kSynodic = 29.530588853;

enum {
    WK_SWITCHES, WK_BATTERY, WK_CALENDAR, WK_SUN, WK_MOON,
    WK_CLOCK, WK_SYSTEM, WK_STORAGE, WK_NETWORK, WK_TEXTCLOCK, WK_TOPAPPS, WK_POWER, WK_TODOLIST, WK_MUSIC, WK_PLAYBACK, WK_COUNT
};
enum { GL_FROSTED, GL_CLEAR, GL_SOLID };
enum { Z_DESKTOP, Z_NORMAL, Z_TOPMOST };
enum { TH_AUTO, TH_DARK, TH_LIGHT };
enum { HIT_OUTSIDE = -2, HIT_SLIDER = 1, HIT_SPEAKER = 2, HIT_MUTE = 3,
       HIT_CALHDR = 4, HIT_POWER = 5, HIT_TODO_ADD = 6, HIT_TODO = 10,
       HIT_TASK = 30, HIT_PREV = 60, HIT_PLAY = 61, HIT_NEXT = 62 };

static const int kTodoRows = 5;

#define WM_APP_EXIT    (WM_APP + 1)
#define WM_APP_RELOAD  (WM_APP + 2)
#define WM_APP_REBUILD (WM_APP + 3)
#define WM_APP_THEME   (WM_APP + 4)
#define WM_APP_WALL    (WM_APP + 5)
#define WM_APP_RENDER  (WM_APP + 6)
#define TIMER_TICK   1
#define TIMER_ZORDER 2
#define TIMER_SOUNDTEST 3
#define WM_APP_ALARMOFF (WM_APP + 7)

static const DWORD kDwmExcludedFromPeek = 12;
static const DWORD kDwmCloaked = 14;

static const wchar_t kCardClass[] = L"WH_GlassWidgetCard";
static const wchar_t kCtrlClass[] = L"WH_GlassWidgetCtrl";

static const GUID kCLSID_MMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
static const GUID kIID_IMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
static const GUID kIID_IAudioEndpointVolume = {
    0x5CDF2C82, 0x841E, 0x4546, {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A}};
static const GUID kCLSID_DesktopWallpaper = {
    0xC2CF3110, 0x460E, 0x4FC1, {0xB9, 0xD0, 0x8A, 0x1C, 0x0C, 0x9C, 0xC4, 0xBD}};
static const GUID kIID_IDesktopWallpaper = {
    0xB92B56A9, 0x8B55, 0x4E14, {0x9A, 0x89, 0x01, 0x99, 0xBB, 0xB6, 0xF9, 0x3B}};

struct Settings {
    bool show[WK_COUNT];
    std::vector<std::wstring> todos;
    double lat, lon;
    bool use24h, weekMonday, showLabels, snap, clockSeconds, shadow;
    bool autoArrange, lockSetting;
    float tcSize;
    Color tcDay, tcSub;
    std::wstring tcFont, tcSubFont;
    int tcSpacing;
    bool tcDate, tcTime, tcSeconds, tcShadow;
    bool alarmOn, alarmPopup;
    int alarmFull, alarmLow, alarmVolume;
    std::wstring alarmSound, alarmCustom;
    bool spdOn, spdLeft, spdClock, spdEverySecond;
    int powerAction;  // 0 shutdown 1 restart 2 sleep 3 hibernate 4 lock 5 signout 6 screen off
    std::wstring powerColor;
    bool powerConfirm;
    std::wstring clockTop, clockBottom, clockDateFmt, clockTimeFmt;
    int spdFormat, spdFontSize, spdOffset;  // format: 0 MB/s, 1 dyn, 2 Mbit, 3 dyn
    std::wstring spdTextColor, spdArrowColor;
    int glass, theme, tint, blur, radius, scalePct, zorder;
    int originX, originY, spacing;
    std::wstring font;
};

struct HitRect {
    int id;
    RectF r;
};

struct Widget {
    int kind = 0;
    HWND hwnd = nullptr;
    POINT cardPos{};  // top-left of the glass card, screen pixels
    float wDip = 150, hDip = 150, scale = 1;
    std::wstring labelText;
    int hover = -1, pressed = -1;
    bool tracking = false, sliding = false, mouseDown = false, dragging = false;
    bool renderPending = false;
    HWND parent = nullptr;  // desktop window when pinned to the desktop
    POINT lastPos{INT_MIN, INT_MIN};
    HBITMAP frame = nullptr;  // pinned mode: finished opaque frame for WM_PAINT
    SIZE lastSize{0, 0};
    POINT downScreen{}, dragOff{};
    std::vector<HitRect> hits;
};

struct Palette {
    Color text, textDim, textFaint, glossTop, glossBottom, rimTop, rimBottom,
        control, controlHover, fill, onFill, active, onActive, shade, todayBg,
        curveHi, curveLo, horizon, track, tint;
};

struct AudioState {
    float level = 0;
    bool muted = false, ok = false;
};
struct BatteryState {
    int pct = 100;
    bool ac = true, present = false;
};
struct SysState {
    int cpu = 0, ram = 0;
    double ramUsedGB = 0, ramTotalGB = 0;
};
struct DriveInfo {
    wchar_t letter;
    double usedGB, totalGB;
};
static const int kNetHist = 40;
struct NetState {
    double down = 0, up = 0;
    double histDown[kNetHist] = {}, histUp[kNetHist] = {};
    ULONG64 lastIn = 0, lastOut = 0;
    DWORD lastTick = 0;
    bool primed = false;
    // Today's usage = Windows data-usage records (base) + live bytes since then.
    ULONG64 baseRx = 0, baseTx = 0;    // shown total when the last record arrived
    ULONG64 liveRx = 0, liveTx = 0;    // counted live since that moment
    int day = -1;
};
// Written by the data-usage worker thread, read by the widget thread.
static std::atomic<ULONG64> g_usageRx{0}, g_usageTx{0};
static std::atomic<int> g_usageDay{-1};
static std::atomic<bool> g_usageFresh{false}, g_usageOk{false};
static HANDLE g_usageThread, g_usageWake;
struct AppUsage {
    std::wstring name, path;  // path is empty for Store apps
    ULONG64 bytes = 0;
};
static SRWLOCK g_appsLock = SRWLOCK_INIT;
static std::vector<AppUsage> g_appsPending;  // written by the worker (under lock)
static std::atomic<bool> g_appsFresh{false};
static std::vector<AppUsage> g_apps;         // widget thread copy
struct IconEntry {
    std::wstring path;
    std::unique_ptr<Bitmap> bmp;
};
static std::vector<IconEntry> g_appIcons;
// Current internet connection (worker writes, widget thread reads)
enum { CONN_NONE, CONN_WIFI, CONN_ETHERNET, CONN_CELL };
static SRWLOCK g_connLock = SRWLOCK_INIT;
static std::wstring g_connName = L"";
static std::atomic<int> g_connType{CONN_NONE};
static std::atomic<bool> g_connFresh{false};
struct MonWall {
    RECT rc;
    float factor;
    std::unique_ptr<Bitmap> img;    // downscaled + blurred (the glass)
    std::unique_ptr<Bitmap> sharp;  // full resolution (what's behind the widget)
};

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

static Settings g_s;
static std::vector<std::unique_ptr<Widget>> g_widgets;
static HINSTANCE g_hInst;
static HANDLE g_thread, g_exitEvent, g_mutex;
static std::atomic<HWND> g_ctrl{nullptr};
static ULONG_PTR g_gdipToken;
static HWINEVENTHOOK g_fgHook;
static bool g_dark = true, g_showDesktop = false, g_locked = false;
static int g_monthOffset = 0;
static unsigned g_todoDone = 0;
static AudioState g_audio;
static BatteryState g_batt;
static SysState g_sys;
static std::vector<DriveInfo> g_drives;
static NetState g_net;
static ULONGLONG g_cpuIdle = 0, g_cpuTotal = 0;
static int g_lastMinute = -1, g_lastDay = -1, g_tickCount = 0;
static IMMDeviceEnumerator* g_devEnum;
static std::unique_ptr<Bitmap> g_moonBmp;
static int g_moonKey = -1, g_moonPx = 0;
static bool g_moonSouth = false;
static std::vector<MonWall> g_walls;
static std::wstring g_wallSig;
// Battery alarm: 0 = quiet, 1 = unplug (charged), 2 = plug in (low)
static int g_alarm = 0;
static bool g_armFull = true, g_armLow = true, g_soundOpen = false, g_soundTest = false;
static HANDLE g_alarmBoxThread;
static int g_alarmGen = 0;
static const wchar_t kAlarmTitle[] = L"Battery alarm";

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

static inline float Minf(float a, float b) { return a < b ? a : b; }
static inline float Maxf(float a, float b) { return a > b ? a : b; }
static inline float Clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
static inline int Clampi(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
static inline float Smooth(float e0, float e1, float x) {
    float t = Clampf((x - e0) / (e1 - e0), 0, 1);
    return t * t * (3 - 2 * t);
}
static inline Color A(const Color& c, BYTE a) {
    return Color(a, c.GetR(), c.GetG(), c.GetB());
}

static std::wstring GetStr(PCWSTR name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring r = v ? v : L"";
    Wh_FreeStringSetting(v);
    return r;
}

static Color ParseColor(std::wstring h, const Color& def) {
    std::wstring t;
    for (wchar_t c : h)
        if (c != L'#' && c != L' ')
            t += c;
    if (t.size() == 6)
        t = L"FF" + t;
    if (t.size() != 8)
        return def;
    wchar_t* end = nullptr;
    unsigned long v = wcstoul(t.c_str(), &end, 16);
    if (!end || *end)
        return def;
    return Color((BYTE)(v >> 24), (BYTE)(v >> 16), (BYTE)(v >> 8), (BYTE)v);
}

static bool IsLocked();
static HWND DesktopTop();

static void AddRoundRect(GraphicsPath& p, const RectF& r, float rad) {
    if (rad <= 0.01f) {
        p.AddRectangle(r);
        return;
    }
    float d = Minf(rad * 2, Minf(r.Width, r.Height));
    p.AddArc(r.X, r.Y, d, d, 180, 90);
    p.AddArc(r.GetRight() - d, r.Y, d, d, 270, 90);
    p.AddArc(r.GetRight() - d, r.GetBottom() - d, d, d, 0, 90);
    p.AddArc(r.X, r.GetBottom() - d, d, d, 90, 90);
    p.CloseFigure();
}

static void FillRound(Graphics& g, const RectF& r, float rad, const Color& c) {
    GraphicsPath p;
    AddRoundRect(p, r, rad);
    SolidBrush b(c);
    g.FillPath(&b, &p);
}

static void PaintText(Graphics& g, const std::wstring& s, Font* f,
                      const Color& c, const RectF& r,
                      StringAlignment h = StringAlignmentNear,
                      StringAlignment v = StringAlignmentCenter) {
    StringFormat sf(StringFormatFlagsNoWrap);
    sf.SetAlignment(h);
    sf.SetLineAlignment(v);
    sf.SetTrimming(StringTrimmingEllipsisCharacter);
    SolidBrush b(c);
    g.DrawString(s.c_str(), (INT)s.size(), f, r, &sf, &b);
}

static float MeasureW(Graphics& g, const std::wstring& s, Font* f) {
    RectF box;
    StringFormat sf(StringFormatFlagsNoWrap);
    g.MeasureString(s.c_str(), (INT)s.size(), f, PointF(0, 0), &sf, &box);
    return box.Width;
}

static std::unique_ptr<Font> MakeFont(std::initializer_list<const wchar_t*> names,
                                      float size, int style = FontStyleRegular) {
    if (!g_s.font.empty()) {
        FontFamily ff(g_s.font.c_str());
        if (ff.IsAvailable())
            return std::make_unique<Font>(&ff, size, style, UnitPixel);
    }
    for (auto n : names) {
        FontFamily ff(n);
        if (ff.IsAvailable())
            return std::make_unique<Font>(&ff, size, style, UnitPixel);
    }
    return std::make_unique<Font>(L"Segoe UI", size, style, UnitPixel);
}
static std::unique_ptr<Font> FontRegular(float s, int st = FontStyleRegular) {
    return MakeFont({L"Segoe UI Variable Text", L"Segoe UI"}, s, st);
}
static std::unique_ptr<Font> FontSemibold(float s) {
    return MakeFont({L"Segoe UI Variable Text Semibold", L"Segoe UI Semibold",
                     L"Segoe UI"}, s);
}
static std::unique_ptr<Font> FontDisplay(float s) {
    return MakeFont({L"Segoe UI Variable Display", L"Segoe UI"}, s);
}
static std::unique_ptr<Font> FontLight(float s) {
    return MakeFont({L"Segoe UI Variable Display Light", L"Segoe UI Light",
                     L"Segoe UI"}, s);
}
static std::unique_ptr<Font> FontIcon(float s) {
    for (auto n : {L"Segoe Fluent Icons", L"Segoe MDL2 Assets"}) {
        FontFamily ff(n);
        if (ff.IsAvailable())
            return std::make_unique<Font>(&ff, s, FontStyleRegular, UnitPixel);
    }
    return std::make_unique<Font>(L"Segoe MDL2 Assets", s, FontStyleRegular,
                                  UnitPixel);
}
static std::wstring Glyph(wchar_t c) { return std::wstring(1, c); }

static void SetupGraphics(Graphics& g) {
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    g.SetCompositingQuality(CompositingQualityHighQuality);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
}

static bool SystemIsDark() {
    DWORD v = 1, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v,
                     &sz) == ERROR_SUCCESS)
        return v == 0;
    return true;
}

static Palette MakePalette(bool dark) {
    Palette p;
    if (dark) {
        p.text = Color(245, 255, 255, 255);
        p.textDim = Color(160, 235, 235, 240);
        p.textFaint = Color(62, 235, 235, 240);
        p.glossTop = Color(22, 255, 255, 255);
        p.glossBottom = Color(0, 255, 255, 255);
        p.rimTop = Color(125, 255, 255, 255);
        p.rimBottom = Color(70, 255, 255, 255);
        p.control = Color(36, 255, 255, 255);
        p.controlHover = Color(58, 255, 255, 255);
        p.fill = Color(120, 235, 235, 240);
        p.onFill = Color(235, 24, 24, 28);
        p.active = Color(235, 242, 242, 246);
        p.onActive = Color(255, 28, 28, 32);
        p.shade = Color(50, 0, 0, 0);
        p.todayBg = Color(95, 255, 255, 255);
        p.curveHi = Color(120, 255, 255, 255);
        p.curveLo = Color(50, 255, 255, 255);
        p.horizon = Color(55, 255, 255, 255);
        p.track = Color(60, 255, 255, 255);
        p.tint = Color(255, 36, 36, 42);
    } else {
        p.text = Color(240, 20, 20, 26);
        p.textDim = Color(160, 20, 20, 26);
        p.textFaint = Color(66, 20, 20, 26);
        p.glossTop = Color(90, 255, 255, 255);
        p.glossBottom = Color(10, 255, 255, 255);
        p.rimTop = Color(230, 255, 255, 255);
        p.rimBottom = Color(120, 255, 255, 255);
        p.control = Color(22, 0, 0, 0);
        p.controlHover = Color(38, 0, 0, 0);
        p.fill = Color(250, 255, 255, 255);
        p.onFill = Color(235, 24, 24, 28);
        p.active = Color(235, 36, 36, 42);
        p.onActive = Color(255, 255, 255, 255);
        p.shade = Color(20, 0, 0, 0);
        p.todayBg = Color(48, 0, 0, 0);
        p.curveHi = Color(140, 20, 20, 26);
        p.curveLo = Color(55, 20, 20, 26);
        p.horizon = Color(55, 20, 20, 26);
        p.track = Color(45, 0, 0, 0);
        p.tint = Color(255, 244, 244, 248);
    }
    return p;
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

static void LoadSettings() {
    static const wchar_t* keys[WK_COUNT] = {
        L"widgets.switches", L"widgets.battery", L"widgets.calendar",
        L"widgets.sun",      L"widgets.moon",    L"widgets.clock",
        L"widgets.system",   L"widgets.storage", L"widgets.network",
        L"widgets.textClock", L"widgets.topApps", L"widgets.power",
        L"widgets.todoList",  L"widgets.music",   L"widgets.playback"};
    for (int i = 0; i < WK_COUNT; i++)
        g_s.show[i] = Wh_GetIntSetting(keys[i]) != 0;

    g_s.todos.clear();
    for (int i = 0; i < 20; i++) {
        PCWSTR v = Wh_GetStringSetting(L"todos[%d]", i);
        std::wstring s = v ? v : L"";
        Wh_FreeStringSetting(v);
        if (s.empty())
            break;
        g_s.todos.push_back(s);
    }

    g_s.lat = _wtof(GetStr(L"latitude").c_str());
    g_s.lon = _wtof(GetStr(L"longitude").c_str());
    g_s.use24h = Wh_GetIntSetting(L"use24Hour") != 0;
    g_s.weekMonday = Wh_GetIntSetting(L"weekStartsOnMonday") != 0;
    g_s.clockSeconds = Wh_GetIntSetting(L"clockSeconds") != 0;
    g_s.showLabels = Wh_GetIntSetting(L"showLabels") != 0;
    g_s.snap = Wh_GetIntSetting(L"snapToGrid") != 0;
    g_s.shadow = Wh_GetIntSetting(L"shadow") != 0;
    g_s.autoArrange = GetStr(L"layout") == L"auto";
    g_s.lockSetting = Wh_GetIntSetting(L"lockPositions") != 0;

    int tcs = Wh_GetIntSetting(L"textClockStyle.size");
    g_s.tcSize = (float)Clampi(tcs <= 0 ? 64 : tcs, 12, 400);
    g_s.tcDay = ParseColor(GetStr(L"textClockStyle.color"), Color(255, 255, 255, 255));
    g_s.tcSub = ParseColor(GetStr(L"textClockStyle.detailColor"), Color(255, 255, 255, 255));
    g_s.tcFont = GetStr(L"textClockStyle.font");
    g_s.tcSubFont = GetStr(L"textClockStyle.detailFont");
    g_s.tcSpacing = Clampi(Wh_GetIntSetting(L"textClockStyle.letterSpacing"), 0, 300);
    g_s.tcDate = Wh_GetIntSetting(L"textClockStyle.showDate") != 0;
    g_s.tcTime = Wh_GetIntSetting(L"textClockStyle.showTime") != 0;
    g_s.tcSeconds = Wh_GetIntSetting(L"textClockStyle.showSeconds") != 0;
    g_s.tcShadow = Wh_GetIntSetting(L"textClockStyle.shadow") != 0;
    {
        std::wstring a = GetStr(L"powerButton.action");
        static const wchar_t* names[] = {L"shutdown", L"restart", L"sleep", L"hibernate",
                                         L"lock", L"signout", L"screenoff"};
        g_s.powerAction = 0;
        for (int i = 0; i < 7; i++)
            if (a == names[i])
                g_s.powerAction = i;
        g_s.powerConfirm = Wh_GetIntSetting(L"powerButton.confirm") != 0;
        g_s.powerColor = GetStr(L"powerButton.color");
    }
    g_s.spdOn = Wh_GetIntSetting(L"speedMeter.enabled") != 0;
    {
        std::wstring pos = GetStr(L"speedMeter.position");
        g_s.spdLeft = pos == L"left";
        g_s.spdClock = pos.empty() || pos == L"clock";
    }
    g_s.clockTop = GetStr(L"speedMeter.clockTopLine");
    g_s.clockBottom = GetStr(L"speedMeter.clockBottomLine");
    g_s.clockDateFmt = GetStr(L"speedMeter.clockDateFormat");
    g_s.clockTimeFmt = GetStr(L"speedMeter.clockTimeFormat");
    g_s.spdEverySecond = Wh_GetIntSetting(L"speedMeter.clockEverySecond") != 0;
    {
        std::wstring f = GetStr(L"speedMeter.format");
        g_s.spdFormat = f == L"mbsDynamic" ? 1 : f == L"mbits" ? 2 : f == L"mbitsDynamic" ? 3 : 0;
    }
    g_s.spdFontSize = Clampi(Wh_GetIntSetting(L"speedMeter.fontSize"), 0, 40);
    if (g_s.spdFontSize < 6)
        g_s.spdFontSize = 12;
    g_s.spdOffset = Clampi(Wh_GetIntSetting(L"speedMeter.offset"), -3000, 3000);
    g_s.spdTextColor = GetStr(L"speedMeter.textColor");
    g_s.spdArrowColor = GetStr(L"speedMeter.arrowColor");
    g_s.alarmOn = Wh_GetIntSetting(L"batteryAlarm.enabled") != 0;
    g_s.alarmFull = Clampi(Wh_GetIntSetting(L"batteryAlarm.fullLevel"), 1, 100);
    g_s.alarmLow = Clampi(Wh_GetIntSetting(L"batteryAlarm.lowLevel"), 0, 99);
    g_s.alarmVolume = Clampi(Wh_GetIntSetting(L"batteryAlarm.volume"), 0, 100);
    g_s.alarmPopup = Wh_GetIntSetting(L"batteryAlarm.popup") != 0;
    g_s.alarmSound = GetStr(L"batteryAlarm.sound");
    g_s.alarmCustom = GetStr(L"batteryAlarm.customSound");

    std::wstring b = GetStr(L"glass");
    g_s.glass = b == L"clear" ? GL_CLEAR : b == L"solid" ? GL_SOLID : GL_FROSTED;
    std::wstring t = GetStr(L"theme");
    g_s.theme = t == L"auto" ? TH_AUTO : t == L"light" ? TH_LIGHT : TH_DARK;
    g_s.tint = Clampi(Wh_GetIntSetting(L"tintOpacity"), 0, 100);
    g_s.blur = Clampi(Wh_GetIntSetting(L"blurStrength"), 0, 100);
    g_s.radius = Clampi(Wh_GetIntSetting(L"cornerRadius"), 0, 60);
    g_s.scalePct = Wh_GetIntSetting(L"scale");
    if (g_s.scalePct <= 0)
        g_s.scalePct = 100;
    g_s.scalePct = Clampi(g_s.scalePct, 50, 300);
    std::wstring z = GetStr(L"zOrder");
    g_s.zorder = z == L"normal" ? Z_NORMAL : z == L"topmost" ? Z_TOPMOST : Z_DESKTOP;
    g_s.originX = Clampi(Wh_GetIntSetting(L"originX"), -5000, 10000);
    g_s.originY = Clampi(Wh_GetIntSetting(L"originY"), -5000, 10000);
    g_s.spacing = Clampi(Wh_GetIntSetting(L"spacing"), 0, 200);
    g_s.font = GetStr(L"fontFamily");

    g_locked = Wh_GetIntValue(L"locked", 0) != 0;

    // Reset ticked to-dos when the list itself changes.
    unsigned h = 2166136261u;
    for (auto& s : g_s.todos) {
        for (wchar_t ch : s)
            h = (h ^ ch) * 16777619u;
        h = (h ^ 0xFFFF) * 16777619u;
    }
    if ((unsigned)Wh_GetIntValue(L"todoHash", 0) != h) {
        Wh_SetIntValue(L"todoHash", (int)h);
        Wh_SetIntValue(L"todoDone", 0);
    }
    g_todoDone = (unsigned)Wh_GetIntValue(L"todoDone", 0);
}

static void UpdateTheme() {
    g_dark = g_s.theme == TH_DARK ? true
           : g_s.theme == TH_LIGHT ? false : SystemIsDark();
}

// ---------------------------------------------------------------------------
// Wallpaper glass source: each monitor's wallpaper, downscaled + blurred
// ---------------------------------------------------------------------------

static void BoxPass(const BYTE* src, BYTE* dst, int n, int lines, int step,
                    int lineStep, int r) {
    int div = 2 * r + 1;
    for (int l = 0; l < lines; l++) {
        const BYTE* s = src + (size_t)l * lineStep;
        BYTE* d = dst + (size_t)l * lineStep;
        int acc[4] = {0, 0, 0, 0};
        for (int i = -r; i <= r; i++) {
            int k = Clampi(i, 0, n - 1);
            for (int c = 0; c < 4; c++)
                acc[c] += s[k * step + c];
        }
        for (int i = 0; i < n; i++) {
            for (int c = 0; c < 4; c++)
                d[i * step + c] = (BYTE)(acc[c] / div);
            int add = Clampi(i + r + 1, 0, n - 1), rem = Clampi(i - r, 0, n - 1);
            for (int c = 0; c < 4; c++)
                acc[c] += s[add * step + c] - s[rem * step + c];
        }
    }
}

static void BlurAndTone(Bitmap* bmp, int r, float sat) {
    int w = (int)bmp->GetWidth(), h = (int)bmp->GetHeight();
    BitmapData bd;
    Rect rr(0, 0, w, h);
    if (bmp->LockBits(&rr, ImageLockModeRead | ImageLockModeWrite,
                      PixelFormat32bppPARGB, &bd) != Ok)
        return;
    int stride = bd.Stride;
    std::vector<BYTE> a((size_t)stride * h), b((size_t)stride * h);
    memcpy(a.data(), bd.Scan0, a.size());
    if (r > 0) {
        for (int pass = 0; pass < 3; pass++) {
            BoxPass(a.data(), b.data(), w, h, 4, stride, r);  // horizontal
            BoxPass(b.data(), a.data(), h, w, stride, 4, r);  // vertical
        }
    }
    for (int y = 0; y < h; y++) {
        BYTE* p = a.data() + (size_t)y * stride;
        for (int x = 0; x < w; x++, p += 4) {
            float B = p[0], G = p[1], R = p[2];
            float l = 0.299f * R + 0.587f * G + 0.114f * B;
            p[0] = (BYTE)Clampf(l + (B - l) * sat, 0, 255);
            p[1] = (BYTE)Clampf(l + (G - l) * sat, 0, 255);
            p[2] = (BYTE)Clampf(l + (R - l) * sat, 0, 255);
            p[3] = 255;
        }
    }
    memcpy(bd.Scan0, a.data(), a.size());
    bmp->UnlockBits(&bd);
}

static std::unique_ptr<Bitmap> RenderMonitorWall(const RECT& mon, const RECT& virt,
                                                 const std::wstring& path, int pos,
                                                 COLORREF bg, float f, bool blur = true) {
    int mw = mon.right - mon.left, mh = mon.bottom - mon.top;
    int sw = (int)ceilf(mw / f), sh = (int)ceilf(mh / f);
    if (sw < 1 || sh < 1)
        return nullptr;
    auto out = std::make_unique<Bitmap>(sw, sh, PixelFormat32bppPARGB);
    {
        Graphics g(out.get());
        g.Clear(Color(255, GetRValue(bg), GetGValue(bg), GetBValue(bg)));
        g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        if (!path.empty()) {
            Bitmap src(path.c_str());
            if (src.GetLastStatus() == Ok && src.GetWidth() > 0 && src.GetHeight() > 0) {
                float iw = (float)src.GetWidth(), ih = (float)src.GetHeight();
                RectF area(0, 0, (float)mw, (float)mh);
                if (pos == DWPOS_SPAN)
                    area = RectF((float)(virt.left - mon.left), (float)(virt.top - mon.top),
                                 (float)(virt.right - virt.left),
                                 (float)(virt.bottom - virt.top));
                g.ScaleTransform(1 / f, 1 / f);
                if (pos == DWPOS_TILE) {
                    for (float y = 0; y < mh; y += ih)
                        for (float x = 0; x < mw; x += iw)
                            g.DrawImage(&src, RectF(x, y, iw, ih));
                } else {
                    RectF dst = area;
                    if (pos == DWPOS_CENTER) {
                        dst = RectF(area.X + (area.Width - iw) / 2,
                                    area.Y + (area.Height - ih) / 2, iw, ih);
                    } else if (pos == DWPOS_FIT || pos == DWPOS_FILL || pos == DWPOS_SPAN) {
                        float sc = pos == DWPOS_FIT
                                       ? Minf(area.Width / iw, area.Height / ih)
                                       : Maxf(area.Width / iw, area.Height / ih);
                        dst = RectF(area.X + (area.Width - iw * sc) / 2,
                                    area.Y + (area.Height - ih * sc) / 2, iw * sc, ih * sc);
                    }
                    g.DrawImage(&src, dst);
                }
            }
        }
    }
    if (!blur)
        return out;
    int r = g_s.glass == GL_CLEAR ? 1 + g_s.blur / 25 : 1 + g_s.blur / 11;
    BlurAndTone(out.get(), r, g_s.glass == GL_CLEAR ? 1.25f : 1.05f);
    return out;
}

static std::wstring FileStamp(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA fa;
    if (path.empty() || !GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa))
        return L"-";
    wchar_t buf[64];
    wsprintfW(buf, L"%lu.%lu.%lu", fa.ftLastWriteTime.dwHighDateTime,
              fa.ftLastWriteTime.dwLowDateTime, fa.nFileSizeLow);
    return buf;
}

struct WallSource {
    RECT rc;
    std::wstring path;
};

// Returns wallpaper sources per monitor plus a signature to detect changes.
static std::wstring QueryWallpapers(std::vector<WallSource>& out, int& pos,
                                    COLORREF& bg) {
    out.clear();
    pos = DWPOS_FILL;
    bg = RGB(0, 0, 0);
    IDesktopWallpaper* dw = nullptr;
    if (SUCCEEDED(CoCreateInstance(kCLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   kIID_IDesktopWallpaper, (void**)&dw)) && dw) {
        DESKTOP_WALLPAPER_POSITION p;
        if (SUCCEEDED(dw->GetPosition(&p)))
            pos = p;
        dw->GetBackgroundColor(&bg);
        UINT n = 0;
        dw->GetMonitorDevicePathCount(&n);
        for (UINT i = 0; i < n; i++) {
            LPWSTR id = nullptr;
            if (FAILED(dw->GetMonitorDevicePathAt(i, &id)) || !id)
                continue;
            RECT rc;
            if (SUCCEEDED(dw->GetMonitorRECT(id, &rc))) {
                LPWSTR wp = nullptr;
                dw->GetWallpaper(id, &wp);
                out.push_back({rc, wp ? wp : L""});
                if (wp)
                    CoTaskMemFree(wp);
            }
            CoTaskMemFree(id);
        }
        dw->Release();
    }
    wchar_t spi[MAX_PATH] = {0};
    SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, spi, 0);
    if (out.empty()) {
        RECT rc{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
        out.push_back({rc, spi});
    }
    for (auto& s : out)
        if (s.path.empty() || GetFileAttributesW(s.path.c_str()) == INVALID_FILE_ATTRIBUTES)
            s.path = spi;
    std::wstring sig;
    wchar_t buf[96];
    wsprintfW(buf, L"%d|%lu|%d|%d|%d|%d|", pos, bg, g_s.glass, g_s.blur, g_s.zorder,
              (int)out.size());
    sig += buf;
    for (auto& s : out) {
        wsprintfW(buf, L"%ld,%ld,%ld,%ld|", s.rc.left, s.rc.top, s.rc.right, s.rc.bottom);
        sig += buf + s.path + L"|" + FileStamp(s.path) + L"|";
    }
    return sig;
}

// Reloads wallpapers if anything changed. Returns true when reloaded.
static bool LoadWallpapers(bool force) {
    std::vector<WallSource> src;
    int pos;
    COLORREF bg;
    std::wstring sig = QueryWallpapers(src, pos, bg);
    if (!force && sig == g_wallSig && !g_walls.empty())
        return false;
    g_wallSig = sig;
    g_walls.clear();
    RECT virt = src[0].rc;
    for (auto& s : src)
        UnionRect(&virt, &virt, &s.rc);
    for (auto& s : src) {
        MonWall mw;
        mw.rc = s.rc;
        mw.factor = 4.f;
        mw.img = RenderMonitorWall(s.rc, virt, s.path, pos, bg, mw.factor);
        if (g_s.zorder == Z_DESKTOP)
            mw.sharp = RenderMonitorWall(s.rc, virt, s.path, pos, bg, 1.f, false);
        if (mw.img)
            g_walls.push_back(std::move(mw));
    }
    return true;
}

// Blurred wallpaper behind a card, cw x ch device pixels.
static Palette MakePalette(bool dark);

// Tint + diagonal sheen, computed per pixel in float with dithering (no banding).
static void ToneGlass(Bitmap* bmp, const Palette& P) {
    int w = (int)bmp->GetWidth(), h = (int)bmp->GetHeight();
    BitmapData bd;
    Rect rr(0, 0, w, h);
    if (bmp->LockBits(&rr, ImageLockModeRead | ImageLockModeWrite,
                      PixelFormat32bppPARGB, &bd) != Ok)
        return;
    float k = g_s.glass == GL_CLEAR ? 0.55f : 1.f;
    float ta = Clampf(g_s.tint / 100.f * k, 0, 1);
    float tr = P.tint.GetR(), tg = P.tint.GetG(), tb = P.tint.GetB();
    float g0 = P.glossTop.GetA() / 255.f, g1 = P.glossBottom.GetA() / 255.f;
    float gr = P.glossTop.GetR(), gg = P.glossTop.GetG(), gb = P.glossTop.GetB();
    for (int y = 0; y < h; y++) {
        BYTE* p = (BYTE*)bd.Scan0 + (size_t)y * bd.Stride;
        for (int x = 0; x < w; x++, p += 4) {
            float t = Clampf((x / (float)w * 0.6f + y / (float)h * 0.4f), 0, 1);
            float ga = g0 + (g1 - g0) * t;
            float d = (((x * 73856093u) ^ (y * 19349663u)) % 1000u) / 1000.f - 0.5f;
            float b = p[0] * (1 - ta) + tb * ta, gch = p[1] * (1 - ta) + tg * ta,
                  r = p[2] * (1 - ta) + tr * ta;
            b = b * (1 - ga) + gb * ga + d;
            gch = gch * (1 - ga) + gg * ga + d;
            r = r * (1 - ga) + gr * ga + d;
            p[0] = (BYTE)Clampf(b + 0.5f, 0, 255);
            p[1] = (BYTE)Clampf(gch + 0.5f, 0, 255);
            p[2] = (BYTE)Clampf(r + 0.5f, 0, 255);
            p[3] = 255;
        }
    }
    bmp->UnlockBits(&bd);
}

static std::unique_ptr<Bitmap> MakeBackdrop(const RECT& card, int cw, int ch) {
    if (g_walls.empty() || cw <= 0 || ch <= 0)
        return nullptr;
    POINT c{(card.left + card.right) / 2, (card.top + card.bottom) / 2};
    MonWall* mw = &g_walls[0];
    for (auto& m : g_walls)
        if (PtInRect(&m.rc, c))
            mw = &m;
    auto bmp = std::make_unique<Bitmap>(cw, ch, PixelFormat32bppPARGB);
    Graphics g(bmp.get());
    g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    ImageAttributes ia;
    ia.SetWrapMode(WrapModeTileFlipXY);
    float f = mw->factor;
    g.DrawImage(mw->img.get(), RectF(0, 0, (float)cw, (float)ch),
                (card.left - mw->rc.left) / f, (card.top - mw->rc.top) / f,
                (card.right - card.left) / f, (card.bottom - card.top) / f, UnitPixel,
                &ia);
    return bmp;
}

// ---------------------------------------------------------------------------
// Data sources
// ---------------------------------------------------------------------------

static IAudioEndpointVolume* AcquireVolume() {
    if (!g_devEnum &&
        FAILED(CoCreateInstance(kCLSID_MMDeviceEnumerator, nullptr,
                                CLSCTX_INPROC_SERVER, kIID_IMMDeviceEnumerator,
                                (void**)&g_devEnum)))
        return nullptr;
    IMMDevice* dev = nullptr;
    if (FAILED(g_devEnum->GetDefaultAudioEndpoint(eRender, eMultimedia, &dev)))
        return nullptr;
    IAudioEndpointVolume* vol = nullptr;
    dev->Activate(kIID_IAudioEndpointVolume, CLSCTX_INPROC_SERVER, nullptr,
                  (void**)&vol);
    dev->Release();
    return vol;
}

static bool ReadAudio() {
    AudioState n;
    if (IAudioEndpointVolume* v = AcquireVolume()) {
        BOOL m = FALSE;
        if (SUCCEEDED(v->GetMasterVolumeLevelScalar(&n.level)) &&
            SUCCEEDED(v->GetMute(&m))) {
            n.muted = m != FALSE;
            n.ok = true;
        }
        v->Release();
    }
    bool changed = n.ok != g_audio.ok || n.muted != g_audio.muted ||
                   fabsf(n.level - g_audio.level) > 0.004f;
    g_audio = n;
    return changed;
}

static void SetVolume(float lvl) {
    lvl = Clampf(lvl, 0, 1);
    if (IAudioEndpointVolume* v = AcquireVolume()) {
        v->SetMasterVolumeLevelScalar(lvl, nullptr);
        if (lvl > 0)
            v->SetMute(FALSE, nullptr);
        v->Release();
    }
}

static void ToggleMute() {
    if (IAudioEndpointVolume* v = AcquireVolume()) {
        BOOL m = FALSE;
        v->GetMute(&m);
        v->SetMute(!m, nullptr);
        v->Release();
    }
}

static bool ReadBattery() {
    SYSTEM_POWER_STATUS ps{};
    BatteryState n;
    if (GetSystemPowerStatus(&ps)) {
        n.present = !(ps.BatteryFlag & 128) && ps.BatteryFlag != 255;
        n.pct = ps.BatteryLifePercent == 255 ? 100 : ps.BatteryLifePercent;
        n.ac = ps.ACLineStatus == 1;
    }
    bool changed = n.pct != g_batt.pct || n.ac != g_batt.ac ||
                   n.present != g_batt.present;
    g_batt = n;
    return changed;
}

static ULONGLONG FtToU(const FILETIME& f) {
    return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime;
}

static bool ReadSystem() {
    SysState n = g_sys;
    FILETIME fi, fk, fu;
    if (GetSystemTimes(&fi, &fk, &fu)) {
        ULONGLONG idle = FtToU(fi), total = FtToU(fk) + FtToU(fu);
        if (g_cpuTotal && total > g_cpuTotal) {
            double di = (double)(idle - g_cpuIdle), dt = (double)(total - g_cpuTotal);
            n.cpu = Clampi((int)lround((1.0 - di / dt) * 100), 0, 100);
        }
        g_cpuIdle = idle;
        g_cpuTotal = total;
    }
    MEMORYSTATUSEX ms;
    ms.dwLength = sizeof(ms);
    if (GlobalMemoryStatusEx(&ms)) {
        n.ram = (int)ms.dwMemoryLoad;
        n.ramTotalGB = ms.ullTotalPhys / 1073741824.0;
        n.ramUsedGB = (ms.ullTotalPhys - ms.ullAvailPhys) / 1073741824.0;
    }
    bool changed = n.cpu != g_sys.cpu || n.ram != g_sys.ram;
    g_sys = n;
    return changed;
}

static void ReadDrives() {
    g_drives.clear();
    DWORD mask = GetLogicalDrives();
    for (int i = 0; i < 26 && g_drives.size() < 3; i++) {
        if (!(mask & (1u << i)))
            continue;
        wchar_t root[] = {(wchar_t)(L'A' + i), L':', L'\\', 0};
        if (GetDriveTypeW(root) != DRIVE_FIXED)
            continue;
        ULARGE_INTEGER freeU, total, freeT;
        if (!GetDiskFreeSpaceExW(root, &freeU, &total, &freeT) || !total.QuadPart)
            continue;
        g_drives.push_back({root[0], (total.QuadPart - freeT.QuadPart) / 1073741824.0,
                            total.QuadPart / 1073741824.0});
    }
}

struct IfCounter {
    ULONG64 luid, in, out;
};
static std::vector<IfCounter> g_ifPrev;

static void ReadNetwork() {
    PMIB_IF_TABLE2 table = nullptr;
    if (GetIfTable2(&table) != NO_ERROR || !table)
        return;
    DWORD now = GetTickCount();
    double secs = g_net.primed && now > g_net.lastTick ? (now - g_net.lastTick) / 1000.0 : 0;
    // Anything above 10 Gbit/s per adapter is a counter glitch, not traffic.
    double cap = 1.25e9 * (secs > 0 ? secs : 1) + 1e6;
    ULONG64 in = 0, out = 0, dIn = 0, dOut = 0;
    std::vector<IfCounter> cur;
    for (ULONG i = 0; i < table->NumEntries; i++) {
        const MIB_IF_ROW2& r = table->Table[i];
        if (!r.InterfaceAndOperStatusFlags.HardwareInterface ||
            r.InterfaceAndOperStatusFlags.FilterInterface ||
            r.OperStatus != IfOperStatusUp ||
            r.Type == IF_TYPE_SOFTWARE_LOOPBACK)
            continue;
        in += r.InOctets;
        out += r.OutOctets;
        IfCounter c{r.InterfaceLuid.Value, r.InOctets, r.OutOctets};
        // Only count growth of an adapter we already saw last time. An adapter that
        // just connected (or reconnected) brings its whole since-boot total with it,
        // which must not be added as "today's" traffic.
        for (auto& p : g_ifPrev) {
            if (p.luid != c.luid)
                continue;
            if (c.in >= p.in && c.in - p.in < cap)
                dIn += c.in - p.in;
            if (c.out >= p.out && c.out - p.out < cap)
                dOut += c.out - p.out;
            break;
        }
        cur.push_back(c);
    }
    FreeMibTable(table);
    g_ifPrev = std::move(cur);
    if (g_net.primed && secs > 0) {
        g_net.down = dIn / secs;
        g_net.up = dOut / secs;
        g_net.liveRx += dIn;
        g_net.liveTx += dOut;
        for (int i = 0; i < kNetHist - 1; i++) {
            g_net.histDown[i] = g_net.histDown[i + 1];
            g_net.histUp[i] = g_net.histUp[i + 1];
        }
        g_net.histDown[kNetHist - 1] = g_net.down;
        g_net.histUp[kNetHist - 1] = g_net.up;
    }
    g_net.lastIn = in;
    g_net.lastOut = out;
    g_net.lastTick = now;
    g_net.primed = true;
}

// Queries Windows' own data-usage records (what Settings > Network > Data usage
// shows) for today, summed over every connection (Ethernet, Wi-Fi, mobile...).
// Runs on its own MTA thread because the WinRT call is blocking.
static bool QueryTodayUsage(ULONG64& rx, ULONG64& tx, int& day) {
    using namespace winrt::Windows::Networking::Connectivity;
    SYSTEMTIME st;
    GetLocalTime(&st);
    day = st.wYear * 10000 + st.wMonth * 100 + st.wDay;
    st.wHour = st.wMinute = st.wSecond = st.wMilliseconds = 0;
    FILETIME lft, uft;
    SystemTimeToFileTime(&st, &lft);
    LocalFileTimeToFileTime(&lft, &uft);
    winrt::Windows::Foundation::DateTime start{winrt::Windows::Foundation::TimeSpan{
        (int64_t)(((uint64_t)uft.dwHighDateTime << 32) | uft.dwLowDateTime)}};
    NetworkUsageStates states;
    states.Roaming = TriStates::DoNotCare;
    states.Shared = TriStates::DoNotCare;
    rx = tx = 0;
    try {
        auto now = winrt::clock::now();
        for (auto const& prof : NetworkInformation::GetConnectionProfiles()) {
            try {
                auto usage = prof.GetNetworkUsageAsync(start, now,
                                                       DataUsageGranularity::Total, states)
                                 .get();
                for (auto const& u : usage) {
                    rx += u.BytesReceived();
                    tx += u.BytesSent();
                }
            } catch (...) {
            }
        }
        return true;
    } catch (...) {
        return false;
    }
}

// "\device\harddiskvolume2\x\y.exe" -> "c:\x\y.exe"
static std::wstring DevicePathToDos(const std::wstring& dev) {
    std::wstring low = dev;
    CharLowerBuffW(&low[0], (DWORD)low.size());
    for (wchar_t d = L'A'; d <= L'Z'; d++) {
        wchar_t drive[3] = {d, L':', 0}, target[MAX_PATH];
        if (!QueryDosDeviceW(drive, target, MAX_PATH))
            continue;
        std::wstring t = target;
        CharLowerBuffW(&t[0], (DWORD)t.size());
        t += L"\\";
        if (low.compare(0, t.size(), t) == 0)
            return std::wstring(drive) + L"\\" + dev.substr(t.size());
    }
    return L"";
}

static std::wstring FileDescription(const std::wstring& path) {
    DWORD h = 0, size = GetFileVersionInfoSizeW(path.c_str(), &h);
    if (!size)
        return L"";
    std::vector<BYTE> data(size);
    if (!GetFileVersionInfoW(path.c_str(), 0, size, data.data()))
        return L"";
    struct LangCp { WORD lang, cp; }* tr = nullptr;
    UINT len = 0;
    std::vector<std::wstring> keys;
    if (VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation", (void**)&tr, &len) &&
        len >= sizeof(LangCp)) {
        wchar_t k[64];
        wsprintfW(k, L"\\StringFileInfo\\%04x%04x\\", tr->lang, tr->cp);
        keys.push_back(k);
    }
    keys.push_back(L"\\StringFileInfo\\040904b0\\");
    keys.push_back(L"\\StringFileInfo\\040904e4\\");
    for (const wchar_t* field : {L"FileDescription", L"ProductName"}) {
        for (auto& k : keys) {
            wchar_t* v = nullptr;
            if (VerQueryValueW(data.data(), (k + field).c_str(), (void**)&v, &len) && v &&
                len > 1 && v[0])
                return v;
        }
    }
    return L"";
}

// Friendly app name from a data-usage attribution id.
static void ResolveApp(const std::wstring& id, std::wstring& name, std::wstring& path) {
    name.clear();
    path.clear();
    if (id.size() > 8 && (id[0] == L'\\' || id[1] == L':')) {
        path = id[0] == L'\\' ? DevicePathToDos(id) : id;
        if (!path.empty())
            name = FileDescription(path);
        if (name.empty()) {
            size_t sl = id.find_last_of(L"\\/");
            name = id.substr(sl == std::wstring::npos ? 0 : sl + 1);
            if (name.size() > 4 && !lstrcmpiW(name.c_str() + name.size() - 4, L".exe"))
                name.resize(name.size() - 4);
            if (!name.empty())
                name[0] = towupper(name[0]);
        }
        return;
    }
    // Store app: "Publisher.AppName_hash" -> "App Name"
    std::wstring n = id;
    size_t us = n.find(L'_');
    if (us != std::wstring::npos)
        n.resize(us);
    size_t dot = n.find_last_of(L'.');
    if (dot != std::wstring::npos && dot + 1 < n.size())
        n = n.substr(dot + 1);
    for (size_t i = 1; i < n.size(); i++)
        if (IsCharUpperW(n[i]) && IsCharLowerW(n[i - 1]))
            n.insert(i++, 1, L' ');
    name = n.empty() ? id : n;
}

static void QueryTopApps() {
    using namespace winrt::Windows::Networking::Connectivity;
    SYSTEMTIME st;
    GetLocalTime(&st);
    st.wHour = st.wMinute = st.wSecond = st.wMilliseconds = 0;
    FILETIME lft, uft;
    SystemTimeToFileTime(&st, &lft);
    LocalFileTimeToFileTime(&lft, &uft);
    winrt::Windows::Foundation::DateTime start{winrt::Windows::Foundation::TimeSpan{
        (int64_t)(((uint64_t)uft.dwHighDateTime << 32) | uft.dwLowDateTime)}};
    NetworkUsageStates states;
    states.Roaming = TriStates::DoNotCare;
    states.Shared = TriStates::DoNotCare;
    std::vector<std::pair<std::wstring, ULONG64>> byId;
    try {
        auto now = winrt::clock::now();
        for (auto const& prof : NetworkInformation::GetConnectionProfiles()) {
            try {
                auto list = prof.GetAttributedNetworkUsageAsync(start, now, states).get();
                for (auto const& a : list) {
                    std::wstring id(a.AttributionId());
                    ULONG64 b = a.BytesReceived() + a.BytesSent();
                    bool found = false;
                    for (auto& e : byId)
                        if (e.first == id) {
                            e.second += b;
                            found = true;
                            break;
                        }
                    if (!found)
                        byId.push_back({id, b});
                }
            } catch (...) {
            }
        }
    } catch (...) {
        return;
    }
    // Merge entries that resolve to the same app name (e.g. two copies of an app).
    std::vector<AppUsage> apps;
    for (auto& e : byId) {
        AppUsage a;
        ResolveApp(e.first, a.name, a.path);
        a.bytes = e.second;
        bool merged = false;
        for (auto& x : apps)
            if (!lstrcmpiW(x.name.c_str(), a.name.c_str())) {
                x.bytes += a.bytes;
                if (x.path.empty())
                    x.path = a.path;
                merged = true;
                break;
            }
        if (!merged)
            apps.push_back(a);
    }
    std::sort(apps.begin(), apps.end(),
              [](const AppUsage& a, const AppUsage& b) { return a.bytes > b.bytes; });
    if (apps.size() > 5)
        apps.resize(5);
    AcquireSRWLockExclusive(&g_appsLock);
    g_appsPending = std::move(apps);
    ReleaseSRWLockExclusive(&g_appsLock);
    g_appsFresh = true;
}

// Which network carries the internet right now: Wi-Fi name, Ethernet or mobile.
static void QueryConnection() {
    using namespace winrt::Windows::Networking::Connectivity;
    int type = CONN_NONE;
    std::wstring name = L"Offline";
    try {
        auto prof = NetworkInformation::GetInternetConnectionProfile();
        if (prof) {
            if (prof.IsWlanConnectionProfile()) {
                type = CONN_WIFI;
                name = std::wstring(prof.WlanConnectionProfileDetails().GetConnectedSsid());
                if (name.empty())
                    name = prof.ProfileName();
            } else if (prof.IsWwanConnectionProfile()) {
                type = CONN_CELL;
                name = prof.ProfileName();
                if (name.empty())
                    name = L"Mobile";
            } else {
                type = CONN_ETHERNET;
                name = L"Ethernet";
            }
        }
    } catch (...) {
        return;
    }
    AcquireSRWLockExclusive(&g_connLock);
    bool changed = name != g_connName || type != g_connType;
    g_connName = name;
    ReleaseSRWLockExclusive(&g_connLock);
    g_connType = type;
    if (changed)
        g_connFresh = true;
}

static DWORD WINAPI UsageThread(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    HANDLE waits[2] = {g_exitEvent, g_usageWake};
    bool refresh = true;
    for (int n = 0;; n++) {
        QueryConnection();  // every 10 s, so network switches show quickly
        // Windows writes its usage records every few minutes; re-read once a minute.
        if (refresh || n % 6 == 0) {
            ULONG64 rx, tx;
            int day;
            if (QueryTodayUsage(rx, tx, day)) {
                g_usageRx = rx;
                g_usageTx = tx;
                g_usageDay = day;
                g_usageOk = true;
                g_usageFresh = true;
            }
            QueryTopApps();
            refresh = false;
        }
        DWORD r = WaitForMultipleObjects(2, waits, FALSE, 10000);
        if (r == WAIT_OBJECT_0)
            break;
        if (r == WAIT_OBJECT_0 + 1)
            refresh = true;
    }
    winrt::uninit_apartment();
    return 0;
}

// Merges a new data-usage record with what we counted live, so the total is
// always current and never double counts or jumps backwards.
static void TakeApps() {
    if (!g_appsFresh.exchange(false))
        return;
    AcquireSRWLockShared(&g_appsLock);
    g_apps = g_appsPending;
    ReleaseSRWLockShared(&g_appsLock);
}

static void MergeUsage() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    int today = st.wYear * 10000 + st.wMonth * 100 + st.wDay;
    if (g_net.day != today) {  // midnight: start a new day
        g_net.day = today;
        g_net.baseRx = g_net.baseTx = g_net.liveRx = g_net.liveTx = 0;
        if (g_usageWake)
            SetEvent(g_usageWake);
    }
    if (g_usageFresh.exchange(false) && g_usageDay == today) {
        ULONG64 shownRx = g_net.baseRx + g_net.liveRx, shownTx = g_net.baseTx + g_net.liveTx;
        ULONG64 rx = g_usageRx, tx = g_usageTx;
        g_net.baseRx = rx > shownRx ? rx : shownRx;
        g_net.baseTx = tx > shownTx ? tx : shownTx;
        g_net.liveRx = g_net.liveTx = 0;
    }
}

static std::wstring FormatBytes(ULONG64 b) {
    wchar_t buf[32];
    double v = (double)b;
    if (v < 1024) {
        wsprintfW(buf, L"%d B", (int)b);
    } else if (v < 1024.0 * 1024) {
        wsprintfW(buf, L"%d KB", (int)lround(v / 1024));
    } else if (v < 1024.0 * 1024 * 1024) {
        double mb = v / 1048576;
        int t = (int)lround(mb * 10);
        if (mb >= 100) wsprintfW(buf, L"%d MB", (int)lround(mb));
        else wsprintfW(buf, L"%d.%d MB", t / 10, t % 10);
    } else {
        double gb = v / 1073741824;
        int t = (int)lround(gb * 100);
        if (gb >= 10) wsprintfW(buf, L"%d.%d GB", t / 100, (t % 100) / 10);
        else wsprintfW(buf, L"%d.%02d GB", t / 100, t % 100);
    }
    return buf;
}


static std::wstring FormatGB(double gb) {
    wchar_t buf[32];
    if (gb >= 1000) {
        int t = (int)lround(gb / 1024 * 10);
        wsprintfW(buf, L"%d.%d TB", t / 10, t % 10);
    } else {
        wsprintfW(buf, L"%d GB", (int)lround(gb));
    }
    return buf;
}

// --- Time / calendar -------------------------------------------------------

static int Dow(int y, int m, int d) {  // 0 = Sunday
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (m < 3)
        y--;
    return (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
}
static int DaysIn(int y, int m) {
    static const int dm[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0))
        return 29;
    return dm[m - 1];
}
static void DisplayedMonth(int& y, int& m) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    y = st.wYear;
    m = st.wMonth + g_monthOffset;
    while (m < 1) { m += 12; y--; }
    while (m > 12) { m -= 12; y++; }
}
static std::wstring MonthYear(int y, int m) {
    SYSTEMTIME st{};
    st.wYear = (WORD)y;
    st.wMonth = (WORD)m;
    st.wDay = 1;
    wchar_t buf[64];
    if (GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"MMMM yyyy", buf, 64,
                        nullptr))
        return buf;
    static const wchar_t* names[] = {L"January", L"February", L"March",
        L"April", L"May", L"June", L"July", L"August", L"September",
        L"October", L"November", L"December"};
    wsprintfW(buf, L"%s %d", names[m - 1], y);
    return buf;
}
static std::wstring WeekdayName() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t buf[64];
    if (GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"dddd", buf, 64, nullptr))
        return buf;
    return L"Clock";
}
static std::wstring DayLetter(int sundayBasedDow) {
    int idx = sundayBasedDow == 0 ? 6 : sundayBasedDow - 1;
    wchar_t buf[16] = {0};
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SSHORTESTDAYNAME1 + idx,
                        buf, 16) && buf[0]) {
        wchar_t c[2] = {buf[0], 0};
        CharUpperW(c);
        return c;
    }
    static const wchar_t* d = L"SMTWTFS";
    return std::wstring(1, d[sundayBasedDow]);
}

static std::wstring FormatTime(double hours) {
    int mins = ((int)lround(hours * 60) % 1440 + 1440) % 1440;
    int hh = mins / 60, mm = mins % 60;
    wchar_t buf[32];
    if (g_s.use24h)
        wsprintfW(buf, L"%d:%02d", hh, mm);
    else
        wsprintfW(buf, L"%d:%02d %s", hh % 12 == 0 ? 12 : hh % 12, mm,
                  hh < 12 ? L"AM" : L"PM");
    return buf;
}

static double TzOffsetHours() {
    TIME_ZONE_INFORMATION tzi;
    DWORD r = GetTimeZoneInformation(&tzi);
    LONG bias = tzi.Bias;
    if (r == TIME_ZONE_ID_DAYLIGHT)
        bias += tzi.DaylightBias;
    else if (r == TIME_ZONE_ID_STANDARD)
        bias += tzi.StandardBias;
    return -bias / 60.0;
}

// NOAA sunrise/sunset. Returns 0 ok, 1 sun never rises, 2 sun never sets.
static int SunCalc(int year, int month, int day, double lat, double lon,
                   double tz, double& rise, double& set) {
    auto rad = [](double d) { return d * kPi / 180.0; };
    auto deg = [](double r) { return r * 180.0 / kPi; };
    auto n360 = [](double v) { v = fmod(v, 360.0); return v < 0 ? v + 360 : v; };
    int N1 = 275 * month / 9, N2 = (month + 9) / 12;
    int N3 = 1 + (year - 4 * (year / 4) + 2) / 3;
    int N = N1 - N2 * N3 + day - 30;
    double lngHour = lon / 15.0;
    auto calc = [&](bool isRise, double& out) -> int {
        double t = N + ((isRise ? 6.0 : 18.0) - lngHour) / 24.0;
        double M = 0.9856 * t - 3.289;
        double L = n360(M + 1.916 * sin(rad(M)) + 0.020 * sin(rad(2 * M)) + 282.634);
        double RA = n360(deg(atan(0.91764 * tan(rad(L)))));
        RA += floor(L / 90) * 90 - floor(RA / 90) * 90;
        RA /= 15;
        double sinDec = 0.39782 * sin(rad(L));
        double cosDec = cos(asin(sinDec));
        double cosH = (cos(rad(90.833)) - sinDec * sin(rad(lat))) /
                      (cosDec * cos(rad(lat)));
        if (cosH > 1) return 1;
        if (cosH < -1) return 2;
        double H = (isRise ? 360 - deg(acos(cosH)) : deg(acos(cosH))) / 15;
        double T = H + RA - 0.06571 * t - 6.622;
        double UT = fmod(T - lngHour + 48, 24);
        out = fmod(UT + tz + 48, 24);
        return 0;
    };
    int a = calc(true, rise);
    if (a) return a;
    return calc(false, set);
}

struct SunInfo {
    int status;
    double rise, set, riseNext, now;
    bool isDay;
};

static SunInfo GetSunInfo() {
    SunInfo si{};
    SYSTEMTIME st;
    GetLocalTime(&st);
    si.now = st.wHour + st.wMinute / 60.0 + st.wSecond / 3600.0;
    double tz = TzOffsetHours();
    si.status = SunCalc(st.wYear, st.wMonth, st.wDay, g_s.lat, g_s.lon, tz,
                        si.rise, si.set);
    FILETIME ft;
    SystemTimeToFileTime(&st, &ft);
    ULARGE_INTEGER u;
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    u.QuadPart += 864000000000ULL;
    ft.dwLowDateTime = u.LowPart;
    ft.dwHighDateTime = u.HighPart;
    SYSTEMTIME tm;
    FileTimeToSystemTime(&ft, &tm);
    double r2 = 0, s2 = 0;
    int st2 = SunCalc(tm.wYear, tm.wMonth, tm.wDay, g_s.lat, g_s.lon, tz, r2, s2);
    si.riseNext = (si.now < si.rise || st2 != 0) ? si.rise : r2;
    if (si.status == 0) {
        if (si.rise < si.set)
            si.isDay = si.now >= si.rise && si.now < si.set;
        else
            si.isDay = si.now >= si.rise || si.now < si.set;
    } else {
        si.isDay = si.status == 2;
    }
    return si;
}

// --- Moon ------------------------------------------------------------------

static double MoonAge() {
    FILETIME now, ep;
    GetSystemTimeAsFileTime(&now);
    SYSTEMTIME e = {2000, 1, 0, 6, 18, 14, 0, 0};
    SystemTimeToFileTime(&e, &ep);
    double days = (double)((long long)(FtToU(now) - FtToU(ep))) / 864000000000.0;
    double age = fmod(days, kSynodic);
    return age < 0 ? age + kSynodic : age;
}

static const wchar_t* MoonPhaseName(double age) {
    if (age < 1.84) return L"New Moon";
    if (age < 5.53) return L"Waxing Crescent";
    if (age < 9.22) return L"First Quarter";
    if (age < 12.91) return L"Waxing Gibbous";
    if (age < 16.61) return L"Full Moon";
    if (age < 20.30) return L"Waning Gibbous";
    if (age < 23.99) return L"Last Quarter";
    if (age < 27.68) return L"Waning Crescent";
    return L"New Moon";
}

static float Hash2(int x, int y) {
    unsigned h = (unsigned)x * 374761393u + (unsigned)y * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return (h & 0xFFFFFF) / 16777215.0f;
}
static float VNoise(float x, float y) {
    int xi = (int)floorf(x), yi = (int)floorf(y);
    float fx = x - xi, fy = y - yi;
    float u = fx * fx * (3 - 2 * fx), v = fy * fy * (3 - 2 * fy);
    float a = Hash2(xi, yi), b = Hash2(xi + 1, yi), c = Hash2(xi, yi + 1),
          d = Hash2(xi + 1, yi + 1);
    return a + (b - a) * u + (c - a) * v + (a - b - c + d) * u * v;
}
static float Fbm(float x, float y) {
    float s = 0, a = 0.5f, f = 1;
    for (int i = 0; i < 5; i++) {
        s += a * VNoise(x * f, y * f);
        f *= 2.03f;
        a *= 0.5f;
    }
    return s;
}

struct Blob { float x, y, r, a; };
static const Blob kMaria[] = {
    {-0.38f, -0.30f, 0.30f, 0.42f}, {-0.62f, 0.02f, 0.34f, 0.36f},
    {0.12f, -0.40f, 0.18f, 0.40f},  {0.30f, -0.08f, 0.22f, 0.38f},
    {0.66f, -0.30f, 0.11f, 0.42f},  {0.52f, 0.18f, 0.15f, 0.32f},
    {0.30f, 0.30f, 0.10f, 0.30f},   {-0.20f, 0.36f, 0.17f, 0.28f},
    {-0.42f, 0.42f, 0.14f, 0.26f},  {-0.05f, -0.62f, 0.20f, 0.22f},
    {-0.05f, 0.05f, 0.12f, 0.18f},
};

static float MoonAlbedo(float x, float y) {
    float v = 0.86f;
    float warp = 0.7f + Fbm(x * 4 + 11, y * 4 + 7) * 0.48f;
    float dark = 0;
    for (auto& b : kMaria) {
        float dx = x - b.x, dy = y - b.y;
        float d2 = (dx * dx + dy * dy) / (b.r * b.r) * warp;
        dark += b.a * 0.62f * expf(-d2 * d2 * 0.9f);
    }
    v -= Minf(dark, 0.32f);
    v += (Fbm(x * 7 + 3, y * 7 + 5) - 0.5f) * 0.12f;
    v += (Fbm(x * 22, y * 22) - 0.5f) * 0.07f;
    for (int i = 0; i < 18; i++) {
        float cx = Hash2(i, 1) * 1.8f - 0.9f, cy = Hash2(i, 2) * 1.8f - 0.9f;
        float r = 0.03f + Hash2(i, 3) * 0.07f;
        float dx = x - cx, dy = y - cy;
        float d = sqrtf(dx * dx + dy * dy) / r;
        if (d < 1.6f) {
            if (d < 1) v -= 0.04f * (1 - d * d);
            float e = (d - 1) / 0.18f;
            v += 0.07f * expf(-e * e);
        }
    }
    {  // Tycho with rays
        float dx = x + 0.12f, dy = y - 0.74f, d2 = dx * dx + dy * dy;
        v += 0.28f * expf(-d2 / 0.0012f);
        float ang = atan2f(dy, dx);
        v += 0.10f * powf(fabsf(sinf(ang * 7.f + 0.6f)), 30.f) * expf(-sqrtf(d2) * 2.2f);
    }
    {  // Copernicus
        float dx = x + 0.28f, dy = y + 0.12f;
        v += 0.16f * expf(-(dx * dx + dy * dy) / 0.0015f);
    }
    return Clampf(v, 0.05f, 1.0f);
}

static Bitmap* GetMoonBitmap(int size, double age, bool south) {
    int key = (int)(age * 20);
    if (g_moonBmp && g_moonKey == key && g_moonPx == size && g_moonSouth == south)
        return g_moonBmp.get();
    auto bmp = std::make_unique<Bitmap>(size, size, PixelFormat32bppPARGB);
    BitmapData bd;
    Rect rr(0, 0, size, size);
    if (bmp->LockBits(&rr, ImageLockModeWrite, PixelFormat32bppPARGB, &bd) != Ok)
        return nullptr;
    float th = 2 * kPi * (float)(age / kSynodic);
    float Lx = sinf(th) * (south ? -1.f : 1.f), Lz = -cosf(th);
    float R = size / 2.f;
    for (int y = 0; y < size; y++) {
        DWORD* row = (DWORD*)((BYTE*)bd.Scan0 + y * bd.Stride);
        for (int x = 0; x < size; x++) {
            float nx = (x + 0.5f - R) / R, ny = (y + 0.5f - R) / R;
            float rr2 = nx * nx + ny * ny;
            float alpha = Clampf((1 - sqrtf(rr2)) * R + 0.5f, 0, 1);
            if (alpha <= 0) {
                row[x] = 0;
                continue;
            }
            float z = sqrtf(Maxf(0, 1 - rr2));
            float tx = south ? -nx : nx, ty = south ? -ny : ny;
            float alb = MoonAlbedo(tx, ty);
            float dot = Lx * nx + Lz * z;
            float lit = Smooth(-0.04f, 0.10f, dot) * (0.55f + 0.45f * sqrtf(Maxf(dot, 0)));
            float c = Clampf(alb * (lit + 0.035f), 0, 1);
            BYTE a8 = (BYTE)(alpha * 255);
            BYTE r8 = (BYTE)(c * 255 * alpha), g8 = (BYTE)(c * 250 * alpha),
                 b8 = (BYTE)(c * 242 * alpha);
            row[x] = ((DWORD)a8 << 24) | ((DWORD)r8 << 16) | ((DWORD)g8 << 8) | b8;
        }
    }
    bmp->UnlockBits(&bd);
    g_moonBmp = std::move(bmp);
    g_moonKey = key;
    g_moonPx = size;
    g_moonSouth = south;
    return g_moonBmp.get();
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------

static float ShadowMarginDip() { return g_s.shadow ? 26.f : 3.f; }
static float LabelAreaDip() { return g_s.showLabels ? 26.f : 0.f; }
static float BottomMarginDip() { return Maxf(ShadowMarginDip(), LabelAreaDip() + 6); }

// ---------------------------------------------------------------------------
// Text clock: big letter-spaced weekday, date and time, no glass card.
// Drawn with GDI so every font Windows supports works (including .otf/CFF
// fonts like Anurati), then converted to an alpha mask and coloured.
// ---------------------------------------------------------------------------

struct FontSpec {
    std::wstring face;
    int weight = FW_NORMAL;
};
static std::vector<std::wstring> g_privateFonts;
static std::vector<std::pair<std::wstring, FontSpec>> g_fontCache;

static std::wstring StoredStr(PCWSTR name) {
    wchar_t buf[1024] = L"";
    Wh_GetStringValue(name, buf, 1024);
    return buf;
}

static bool IsFontPath(const std::wstring& n) {
    if (n.size() < 5)
        return false;
    std::wstring ext = n.substr(n.size() - 4);
    CharLowerW(&ext[0]);
    return ext == L".ttf" || ext == L".otf" || ext == L".ttc" ||
           n.find(L'\\') != std::wstring::npos;
}

// Reads the family (name ID 1) and style (name ID 2) from a TTF/OTF/TTC file.
static bool ReadFontNames(const std::wstring& path, std::wstring& family,
                          std::wstring& sub) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    DWORD size = GetFileSize(h, nullptr);
    std::vector<BYTE> d;
    if (size != INVALID_FILE_SIZE && size > 12 && size < 64u * 1024 * 1024) {
        d.resize(size);
        DWORD rd = 0;
        if (!ReadFile(h, d.data(), size, &rd, nullptr) || rd != size)
            d.clear();
    }
    CloseHandle(h);
    size_t n = d.size();
    if (!n)
        return false;
    auto U16 = [&](size_t o) -> unsigned {
        return o + 2 <= n ? (unsigned)((d[o] << 8) | d[o + 1]) : 0;
    };
    auto U32 = [&](size_t o) -> unsigned {
        return o + 4 <= n ? ((unsigned)d[o] << 24) | ((unsigned)d[o + 1] << 16) |
                                ((unsigned)d[o + 2] << 8) | d[o + 3]
                          : 0;
    };
    size_t off = 0;
    if (U32(0) == 0x74746366)  // 'ttcf': use the first font
        off = U32(12);
    unsigned num = U16(off + 4);
    size_t noff = 0;
    for (unsigned i = 0; i < num; i++) {
        size_t r = off + 12 + 16 * (size_t)i;
        if (U32(r) == 0x6E616D65) {  // 'name'
            noff = U32(r + 8);
            break;
        }
    }
    if (!noff)
        return false;
    unsigned cnt = U16(noff + 2);
    size_t strOff = noff + U16(noff + 4);
    auto get = [&](unsigned id) -> std::wstring {
        std::wstring best;
        int bestScore = -1;
        for (unsigned i = 0; i < cnt; i++) {
            size_t r = noff + 6 + 12 * (size_t)i;
            unsigned plat = U16(r), lang = U16(r + 4), nid = U16(r + 6),
                     len = U16(r + 8), so = U16(r + 10);
            if (nid != id || plat != 3)
                continue;
            int score = lang == 0x409 ? 2 : 1;
            if (score <= bestScore)
                continue;
            std::wstring str;
            size_t pos = strOff + so;
            for (unsigned k = 0; k + 1 < len && pos + k + 1 < n; k += 2)
                str += (wchar_t)((d[pos + k] << 8) | d[pos + k + 1]);
            best = str;
            bestScore = score;
        }
        return best;
    };
    family = get(1);
    sub = get(2);
    return !family.empty();
}

static int CALLBACK EnumFamProc(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM lp) {
    *(bool*)lp = true;
    return 0;
}
static bool GdiFontExists(const std::wstring& face) {
    if (face.empty() || face.size() >= LF_FACESIZE)
        return false;
    LOGFONTW lf{};
    lf.lfCharSet = DEFAULT_CHARSET;
    lstrcpynW(lf.lfFaceName, face.c_str(), LF_FACESIZE);
    bool found = false;
    HDC dc = GetDC(nullptr);
    EnumFontFamiliesExW(dc, &lf, (FONTENUMPROCW)EnumFamProc, (LPARAM)&found, 0);
    ReleaseDC(nullptr, dc);
    return found;
}

static bool SpecFromFile(const std::wstring& raw, FontSpec& out) {
    std::wstring p = raw;
    if (p.size() > 1 && p.front() == L'"' && p.back() == L'"')
        p = p.substr(1, p.size() - 2);
    wchar_t full[MAX_PATH * 2];
    if (!ExpandEnvironmentStringsW(p.c_str(), full, MAX_PATH * 2) ||
        GetFileAttributesW(full) == INVALID_FILE_ATTRIBUTES)
        return false;
    std::wstring fam, sub;
    if (!ReadFontNames(full, fam, sub))
        return false;
    bool loaded = false;
    for (auto& f : g_privateFonts)
        loaded = loaded || !lstrcmpiW(f.c_str(), full);
    if (!loaded) {
        if (!AddFontResourceExW(full, FR_PRIVATE, nullptr))
            return false;
        g_privateFonts.push_back(full);
    }
    out.face = fam;
    out.weight = sub.find(L"Bold") != std::wstring::npos ? FW_BOLD : FW_NORMAL;
    return true;
}

static bool ResolveFont(const std::wstring& name, int weight, FontSpec& out) {
    if (name.empty())
        return false;
    wchar_t key[16];
    wsprintfW(key, L"|%d", weight);
    std::wstring k = name + key;
    for (auto& c : g_fontCache)
        if (c.first == k) {
            out = c.second;
            return true;
        }
    FontSpec f;
    bool ok = false;
    if (IsFontPath(name)) {
        ok = SpecFromFile(name, f);
    } else if (GdiFontExists(name)) {
        f.face = name;
        f.weight = weight;
        ok = true;
    } else if (name.size() > 5 && name.compare(name.size() - 5, 5, L" Bold") == 0 &&
               GdiFontExists(name.substr(0, name.size() - 5))) {
        f.face = name.substr(0, name.size() - 5);
        f.weight = FW_BOLD;
        ok = true;
    } else if (weight >= FW_BOLD && GdiFontExists(name + L" Bold")) {
        // Static fonts often register their bold face as its own family,
        // e.g. "Quicksand Bold" instead of "Quicksand" + bold weight.
        f.face = name + L" Bold";
        f.weight = FW_NORMAL;
        ok = true;
    }
    if (ok) {
        g_fontCache.push_back({k, f});
        out = f;
    }
    return ok;
}

static float TcSubSize() { return Maxf(11.f, g_s.tcSize * 0.24f); }
static FontSpec TcDayFont() {
    FontSpec f;
    if (ResolveFont(StoredStr(L"tcDayFontFile"), FW_NORMAL, f) ||
        ResolveFont(g_s.tcFont, FW_NORMAL, f) || ResolveFont(L"Anurati", FW_NORMAL, f) ||
        ResolveFont(L"Bahnschrift Light", FW_NORMAL, f) ||
        ResolveFont(L"Bahnschrift", FW_LIGHT, f))
        return f;
    f.face = L"Segoe UI Light";
    return f;
}
static FontSpec TcSubFont() {
    FontSpec f;
    if (ResolveFont(StoredStr(L"tcSubFontFile"), FW_BOLD, f) ||
        ResolveFont(g_s.tcSubFont, FW_BOLD, f) || ResolveFont(L"Quicksand", FW_BOLD, f) ||
        ResolveFont(L"Bahnschrift SemiBold", FW_NORMAL, f))
        return f;
    f.face = L"Segoe UI Semibold";
    return f;
}

static std::wstring TcDay(const SYSTEMTIME& st) {
    wchar_t b[64] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"dddd", b, 64, nullptr);
    CharUpperW(b);
    return b;
}
static std::wstring TcDate(const SYSTEMTIME& st) {
    wchar_t b[96] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"d MMMM, yyyy", b, 96, nullptr);
    CharUpperW(b);
    return std::wstring(b) + L".";
}
static std::wstring TcTime(const SYSTEMTIME& st) {
    wchar_t b[48];
    int h = st.wHour;
    const wchar_t* ap = L"";
    if (!g_s.use24h) {
        ap = h < 12 ? L" AM" : L" PM";
        h = h % 12 == 0 ? 12 : h % 12;
    }
    if (g_s.tcSeconds)
        wsprintfW(b, L"- %02d:%02d:%02d%s -", h, st.wMinute, st.wSecond, ap);
    else
        wsprintfW(b, L"- %02d:%02d%s -", h, st.wMinute, ap);
    return b;
}

static HFONT MakeHFont(const FontSpec& f, float px) {
    return CreateFontW(-(int)lroundf(px), 0, 0, 0, f.weight, 0, 0, 0, DEFAULT_CHARSET,
                       OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                       DEFAULT_PITCH | FF_DONTCARE, f.face.c_str());
}

// Width (without trailing spacing) and line height, in the same units as px.
static SIZE MeasureLine(const std::wstring& t, const FontSpec& f, float px, float sp) {
    HDC dc = CreateCompatibleDC(nullptr);
    HFONT hf = MakeHFont(f, px);
    HGDIOBJ old = SelectObject(dc, hf);
    int extra = (int)lroundf(sp);
    SetTextCharacterExtra(dc, extra);
    SIZE sz{0, 0};
    GetTextExtentPoint32W(dc, t.c_str(), (int)t.size(), &sz);
    TEXTMETRICW tm;
    GetTextMetricsW(dc, &tm);
    sz.cx = sz.cx - extra < 0 ? 0 : sz.cx - extra;
    sz.cy = tm.tmHeight;
    SelectObject(dc, old);
    DeleteObject(hf);
    DeleteDC(dc);
    return sz;
}

struct TextLine {
    std::unique_ptr<Bitmap> bmp;
    int pad = 0, textW = 0;
};

static TextLine RenderLine(const std::wstring& t, const FontSpec& f, float px, float sp,
                           const Color& c, bool shadow) {
    TextLine L;
    SIZE sz = MeasureLine(t, f, px, sp);
    L.textW = sz.cx;
    L.pad = (int)ceilf(px * 0.15f) + 4;
    int W = sz.cx + 2 * L.pad, H = sz.cy + 2 * L.pad;
    if (W <= 0 || H <= 0)
        return L;
    HDC dc = CreateCompatibleDC(nullptr);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP hb = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hb) {
        DeleteDC(dc);
        return L;
    }
    HGDIOBJ oldB = SelectObject(dc, hb);
    ZeroMemory(bits, (size_t)W * H * 4);
    HFONT hf = MakeHFont(f, px);
    HGDIOBJ oldF = SelectObject(dc, hf);
    SetTextCharacterExtra(dc, (int)lroundf(sp));
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    TextOutW(dc, L.pad, L.pad, t.c_str(), (int)t.size());
    GdiFlush();

    std::vector<BYTE> m((size_t)W * H);
    const BYTE* src = (const BYTE*)bits;
    for (size_t i = 0; i < m.size(); i++) {
        BYTE b = src[i * 4], g = src[i * 4 + 1], r = src[i * 4 + 2];
        m[i] = r > g ? (r > b ? r : b) : (g > b ? g : b);
    }
    SelectObject(dc, oldF);
    DeleteObject(hf);
    SelectObject(dc, oldB);
    DeleteObject(hb);
    DeleteDC(dc);

    L.bmp = std::make_unique<Bitmap>(W, H, PixelFormat32bppPARGB);
    BitmapData bd;
    Rect rr(0, 0, W, H);
    if (L.bmp->LockBits(&rr, ImageLockModeWrite, PixelFormat32bppPARGB, &bd) != Ok)
        return L;
    float ca = c.GetA() / 255.f;
    int o = shadow ? (int)Maxf(1.f, roundf(px * 0.025f)) : 0;
    auto M = [&](int x, int y) -> float {
        if (x < 0 || y < 0 || x >= W || y >= H) return 0.f;
        return m[(size_t)y * W + x] / 255.f;
    };
    for (int y = 0; y < H; y++) {
        DWORD* row = (DWORD*)((BYTE*)bd.Scan0 + y * bd.Stride);
        for (int x = 0; x < W; x++) {
            float at = M(x, y) * ca;
            float ash = 0;
            if (shadow) {
                float a1 = M(x - (o + 1) / 2, y - o) * ca * 0.35f;
                float a2 = M(x - o, y - 2 * o) * ca * 0.18f;
                ash = 1 - (1 - a1) * (1 - a2);
            }
            float A = at + ash * (1 - at);
            BYTE a8 = (BYTE)(A * 255 + 0.5f);
            BYTE r8 = (BYTE)(c.GetR() * at + 0.5f), g8 = (BYTE)(c.GetG() * at + 0.5f),
                 b8 = (BYTE)(c.GetB() * at + 0.5f);
            row[x] = ((DWORD)a8 << 24) | ((DWORD)r8 << 16) | ((DWORD)g8 << 8) | b8;
        }
    }
    L.bmp->UnlockBits(&bd);
    return L;
}

struct TcLayout {
    float dayY, dateY, timeY, w, h;
};

static TcLayout TcMeasure() {
    FontSpec fd = TcDayFont(), fs = TcSubFont();
    float sub = TcSubSize();
    float sp = g_s.tcSize * g_s.tcSpacing / 100.f, ss = sub * 0.12f;
    float maxW = 0;
    SYSTEMTIME st{};
    st.wYear = 2026;
    st.wMonth = 12;
    for (int d = 20; d < 27; d++) {  // every weekday, so the width never jumps
        st.wDay = (WORD)d;
        maxW = Maxf(maxW, (float)MeasureLine(TcDay(st), fd, g_s.tcSize, sp).cx);
    }
    st.wMonth = 9;
    st.wDay = 28;
    if (g_s.tcDate)
        maxW = Maxf(maxW, (float)MeasureLine(TcDate(st) + L"  ", fs, sub, ss).cx);
    float dayH = (float)MeasureLine(L"A", fd, g_s.tcSize, 0).cy;
    float subH = (float)MeasureLine(L"A", fs, sub, 0).cy;
    TcLayout L;
    L.dayY = 4;
    float y = L.dayY + dayH;
    L.dateY = y + g_s.tcSize * 0.05f;
    if (g_s.tcDate)
        y = L.dateY + subH;
    L.timeY = y + sub * 0.6f;
    if (g_s.tcTime)
        y = L.timeY + subH;
    L.w = maxW + 24;
    L.h = y + 6;
    return L;
}

static void TextClockSize(float& w, float& h) {
    TcLayout L = TcMeasure();
    w = L.w;
    h = L.h;
}

static void DrawTextClock(Graphics& g, Widget* w) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    TcLayout L = TcMeasure();
    FontSpec fd = TcDayFont(), fs = TcSubFont();
    float s = w->scale, cx = w->wDip / 2, sub = TcSubSize();
    GraphicsState gs = g.Save();
    g.SetInterpolationMode(InterpolationModeNearestNeighbor);
    auto line = [&](const std::wstring& t, const FontSpec& f, float size, float sp,
                    const Color& c, float y) {
        TextLine T = RenderLine(t, f, size * s, sp * s, c, g_s.tcShadow);
        if (!T.bmp)
            return;
        float bw = (float)T.bmp->GetWidth(), bh = (float)T.bmp->GetHeight();
        float x = cx - T.textW / s / 2 - T.pad / s;
        g.DrawImage(T.bmp.get(), RectF(x, y - T.pad / s, bw / s, bh / s));
    };
    line(TcDay(st), fd, g_s.tcSize, g_s.tcSize * g_s.tcSpacing / 100.f, g_s.tcDay, L.dayY);
    if (g_s.tcDate)
        line(TcDate(st), fs, sub, sub * 0.12f, g_s.tcSub, L.dateY);
    if (g_s.tcTime)
        line(TcTime(st), fs, sub, sub * 0.12f, g_s.tcSub, L.timeY);
    g.Restore(gs);
}

// Copies a font into the user's font folder, registers it and loads it now.
static std::wstring InstallFontForUser(const std::wstring& src, const std::wstring& fam,
                                       const std::wstring& sub) {
    wchar_t dir[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Microsoft\\Windows\\Fonts", dir,
                                   MAX_PATH))
        return L"";
    CreateDirectoryW(dir, nullptr);
    const wchar_t* name = wcsrchr(src.c_str(), L'\\');
    name = name ? name + 1 : src.c_str();
    std::wstring dest = std::wstring(dir) + L"\\" + name;
    if (lstrcmpiW(dest.c_str(), src.c_str()) != 0 &&
        !CopyFileW(src.c_str(), dest.c_str(), FALSE) &&
        GetFileAttributesW(dest.c_str()) == INVALID_FILE_ATTRIBUTES)
        return L"";
    std::wstring val = fam;
    if (!sub.empty() && lstrcmpiW(sub.c_str(), L"Regular") != 0)
        val += L" " + sub;
    std::wstring ext = dest.size() > 4 ? dest.substr(dest.size() - 4) : L"";
    CharLowerW(&ext[0]);
    val += ext == L".otf" ? L" (OpenType)" : L" (TrueType)";
    RegSetKeyValueW(HKEY_CURRENT_USER,
                    L"Software\\Microsoft\\Windows NT\\CurrentVersion\\Fonts",
                    val.c_str(), REG_SZ, dest.c_str(),
                    (DWORD)((dest.size() + 1) * sizeof(wchar_t)));
    AddFontResourceW(dest.c_str());
    PostMessageW(HWND_BROADCAST, WM_FONTCHANGE, 0, 0);
    return dest;
}

static void PickAndInstallFont(Widget* w, bool day) {
    wchar_t file[MAX_PATH] = L"";
    OPENFILENAMEW ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = w->hwnd;
    ofn.lpstrFilter = L"Font files (*.ttf; *.otf)\0*.ttf;*.otf;*.ttc\0All files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = day ? L"Choose the weekday font (e.g. Anurati)"
                         : L"Choose the date / time font (e.g. Quicksand-Bold)";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&ofn))
        return;
    std::wstring fam, sub;
    if (!ReadFontNames(file, fam, sub)) {
        MessageBoxW(nullptr, L"That file doesn't look like a font (.ttf or .otf).",
                    L"Glass Desktop Widgets", MB_OK | MB_ICONWARNING | MB_SETFOREGROUND);
        return;
    }
    std::wstring installed = InstallFontForUser(file, fam, sub);
    Wh_SetStringValue(day ? L"tcDayFontFile" : L"tcSubFontFile",
                      installed.empty() ? file : installed.c_str());
    g_fontCache.clear();
    std::wstring msg = L"\"" + fam + (sub.empty() ? L"" : L" " + sub) + L"\" is " +
                       (installed.empty() ? L"now used" : L"installed and now used") +
                       L" for the " + (day ? L"weekday." : L"date and time.");
    MessageBoxW(nullptr, msg.c_str(), L"Glass Desktop Widgets",
                MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
    HWND c = g_ctrl;
    if (c)
        PostMessageW(c, WM_APP_REBUILD, 0, 0);
}

// To-do list geometry (the widget is two grid rows tall).
static const float kTaskTop = 56, kTaskRowH = 24;
static const int kMaxTaskRows = 20;
static float RowHeightDip() { return 150.f + LabelAreaDip() + g_s.spacing; }
static int TaskRows(Widget* w) {
    int n = (int)((w->hDip - kTaskTop - 22) / kTaskRowH);
    return n < 1 ? 1 : n > kMaxTaskRows ? kMaxTaskRows : n;
}

static void BaseSize(int kind, float& w, float& h) {
    if (kind == WK_TEXTCLOCK) {
        TextClockSize(w, h);
        return;
    }
    if (kind == WK_POWER) {  // just a small round button
        w = h = 64.f;
        return;
    }
    w = (kind == WK_CALENDAR || kind == WK_TOPAPPS || kind == WK_MUSIC || kind == WK_TODOLIST)
            ? 300.f + g_s.spacing
            : 150.f;
    h = kind == WK_TODOLIST ? 150.f + RowHeightDip() : 150.f;
}

static float CalGridX(Widget* w) { return w->wDip - 14 - 7 * 21.f; }

static void BuildHits(Widget* w) {
    w->hits.clear();
    if (w->kind == WK_SWITCHES) {
        w->hits.push_back({HIT_SLIDER, RectF(14, 14, 56, 122)});
        w->hits.push_back({HIT_SPEAKER, RectF(84, 16, 52, 52)});
        w->hits.push_back({HIT_MUTE, RectF(84, 82, 52, 52)});
    } else if (w->kind == WK_TODOLIST) {
        w->hits.push_back({HIT_TODO_ADD, RectF(w->wDip - 44, 8, 34, 32)});
        for (int i = 0; i < TaskRows(w); i++)
            w->hits.push_back({HIT_TASK + i, RectF(10, kTaskTop + i * kTaskRowH, w->wDip - 20,
                                                   kTaskRowH)});
    } else if (w->kind == WK_MUSIC) {
        float cx = 150 + (w->wDip - 150 - 16) / 2;
        w->hits.push_back({HIT_PREV, RectF(cx - 60, 106, 36, 34)});
        w->hits.push_back({HIT_PLAY, RectF(cx - 20, 104, 40, 38)});
        w->hits.push_back({HIT_NEXT, RectF(cx + 24, 106, 36, 34)});
    } else if (w->kind == WK_PLAYBACK) {
        w->hits.push_back({HIT_PREV, RectF(14, 66, 34, 34)});
        w->hits.push_back({HIT_PLAY, RectF(49, 57, 52, 52)});
        w->hits.push_back({HIT_NEXT, RectF(102, 66, 34, 34)});
    } else if (w->kind == WK_POWER) {
        w->hits.push_back({HIT_POWER, RectF(0, 0, 64, 64)});
    } else if (w->kind == WK_CALENDAR) {
        float gx = CalGridX(w);
        w->hits.push_back({HIT_CALHDR, RectF(gx, 10, 7 * 21.f, 20)});
        int n = (int)g_s.todos.size();
        for (int i = 0; i < n && i < kTodoRows; i++)
            w->hits.push_back({HIT_TODO + i, RectF(12, 38 + i * 20.f, gx - 22, 20)});
    }
}

static int HitTest(Widget* w, const PointF& p) {
    if (p.X < 0 || p.Y < 0 || p.X > w->wDip || p.Y > w->hDip)
        return HIT_OUTSIDE;
    for (auto& h : w->hits)
        if (h.r.Contains(p))
            return h.id;
    return -1;
}

static PointF CardPoint(Widget* w, LPARAM lp) {
    float m = (float)lroundf(ShadowMarginDip() * w->scale);
    return PointF((GET_X_LPARAM(lp) - m) / w->scale, (GET_Y_LPARAM(lp) - m) / w->scale);
}

static float ScaleAt(POINT pt) {
    UINT dx = 96, dy = 96;
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy)))
        dx = GetDpiForSystem();
    return dx / 96.f * g_s.scalePct / 100.f;
}

static bool IsHiddenByUser(int kind) {
    wchar_t n[32];
    wsprintfW(n, L"hidden%d", kind);
    return Wh_GetIntValue(n, 0) != 0;
}
static bool IsShown(int kind) { return g_s.show[kind] && !IsHiddenByUser(kind); }

// Packs the visible widgets into 2-column panels that flow left to right,
// wrapping before the bottom of the work area. The text clock goes top-right.
static POINT AutoPos(int kind) {
    RECT wa;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    float sc = GetDpiForSystem() / 96.f * g_s.scalePct / 100.f;
    float colW = 150.f + g_s.spacing;
    float rowH = 150.f + LabelAreaDip() + g_s.spacing;
    float maxH = (wa.bottom - wa.top) / sc - 2 * g_s.originY;

    if (kind == WK_TEXTCLOCK) {
        float w, h;
        TextClockSize(w, h);
        return {wa.right - (LONG)lroundf((g_s.originX + w) * sc),
                wa.top + (LONG)lroundf(g_s.originY * sc)};
    }
    float panelX = 0;
    int col = 0, row = 0;
    for (int k = 0; k < WK_COUNT; k++) {
        if (k == WK_TEXTCLOCK || !IsShown(k))
            continue;
        int span = (k == WK_CALENDAR || k == WK_TOPAPPS || k == WK_MUSIC || k == WK_TODOLIST)
                       ? 2 : 1;
        int rows = k == WK_TODOLIST ? 2 : 1;
        if (col + span > 2) {
            col = 0;
            row++;
        }
        if (row > 0 && (row + rows) * rowH - g_s.spacing > maxH) {
            panelX += 2 * colW;
            row = 0;
            col = 0;
        }
        if (k == kind)
            return {wa.left + (LONG)lroundf((g_s.originX + panelX + col * colW) * sc),
                    wa.top + (LONG)lroundf((g_s.originY + row * rowH) * sc)};
        col += span;
        if (col >= 2) {
            col = 0;
            row += rows;
        }
    }
    return {wa.left + (LONG)lroundf(g_s.originX * sc), wa.top + (LONG)lroundf(g_s.originY * sc)};
}

static POINT InitialPos(int kind) {
    if (!g_s.autoArrange) {
        wchar_t nx[32], ny[32];
        wsprintfW(nx, L"card%dx", kind);
        wsprintfW(ny, L"card%dy", kind);
        int x = Wh_GetIntValue(nx, INT_MIN), y = Wh_GetIntValue(ny, INT_MIN);
        if (x != INT_MIN && y != INT_MIN) {
            POINT c{x + 20, y + 20};
            if (MonitorFromPoint(c, MONITOR_DEFAULTTONULL))
                return {x, y};
        }
    }
    return AutoPos(kind);
}

static bool IsLocked() { return g_locked || g_s.lockSetting || g_s.autoArrange; }

static void SavePos(Widget* w) {
    wchar_t n[32];
    wsprintfW(n, L"card%dx", w->kind);
    Wh_SetIntValue(n, w->cardPos.x);
    wsprintfW(n, L"card%dy", w->kind);
    Wh_SetIntValue(n, w->cardPos.y);
}

static std::wstring ComputeLabel(Widget* w) {
    switch (w->kind) {
        case WK_SWITCHES: return L"Switches";
        case WK_BATTERY:
            return g_alarm == 1 ? L"Unplug the charger" : g_alarm == 2 ? L"Plug in the charger"
                                                                       : L"Battery";
        case WK_CALENDAR: {
            int y, m;
            DisplayedMonth(y, m);
            return MonthYear(y, m);
        }
        case WK_SUN: {
            SunInfo si = GetSunInfo();
            if (si.status == 1) return L"Polar Night";
            if (si.status == 2) return L"Midnight Sun";
            return si.isDay ? L"Sunset" : L"Sunrise";
        }
        case WK_MOON: return MoonPhaseName(MoonAge());
        case WK_CLOCK: return WeekdayName();
        case WK_SYSTEM: return L"System";
        case WK_STORAGE: return L"Storage";
        case WK_NETWORK: return L"Network";
        case WK_TEXTCLOCK: return L"";
        case WK_TOPAPPS: return L"Top apps";
        case WK_POWER: return L"";  // the button has no label
        case WK_TODOLIST: return L"To-do";
        case WK_MUSIC: return L"Music";
        case WK_PLAYBACK: return L"Playback";
    }
    return L"";
}

// ---------------------------------------------------------------------------
// Widget content
// ---------------------------------------------------------------------------

static void DrawRing(Graphics& g, const RectF& ring, float width, float pct,
                     const Color& track, const Color& prog, float gap = 0) {
    float start = -90 + gap / 2, total = 360 - gap;
    Pen tp(track, width);
    if (gap > 0) {
        tp.SetStartCap(LineCapRound);
        tp.SetEndCap(LineCapRound);
    }
    g.DrawArc(&tp, ring, start, total);
    float sweep = total * Clampf(pct, 0, 1);
    if (sweep > 0.5f) {
        Pen pp(prog, width);
        pp.SetStartCap(LineCapRound);
        pp.SetEndCap(LineCapRound);
        if (sweep >= 359.5f)
            g.DrawEllipse(&pp, ring);
        else
            g.DrawArc(&pp, ring, start, sweep);
    }
}

static void DrawSwitches(Graphics& g, Widget* w, const Palette& P) {
    RectF sl(14, 14, 56, 122);
    GraphicsPath pill;
    AddRoundRect(pill, sl, 28);
    bool hot = w->hover == HIT_SLIDER || w->sliding;
    SolidBrush tb(hot ? P.controlHover : P.control);
    g.FillPath(&tb, &pill);

    float lvl = g_audio.ok ? (g_audio.muted ? 0 : g_audio.level) : 0;
    float fh = sl.Height * lvl;
    if (fh > 0.5f) {
        g.SetClip(&pill, CombineModeReplace);
        SolidBrush fb(P.fill);
        g.FillRectangle(&fb, sl.X, sl.GetBottom() - fh, sl.Width, fh);
        g.ResetClip();
        // keep the pill edge anti-aliased after the hard clip
        Pen edge(hot ? P.controlHover : P.control, 0.8f);
        g.DrawPath(&edge, &pill);
    }

    wchar_t gl = (!g_audio.ok || g_audio.muted) ? 0xE74F
               : lvl <= 0.001f ? 0xE992 : lvl < 0.34f ? 0xE993
               : lvl < 0.67f ? 0xE994 : 0xE995;
    RectF ic(sl.X, sl.GetBottom() - 44, sl.Width, 34);
    bool onFill = (sl.GetBottom() - fh) <= ic.Y + ic.Height / 2;
    auto icon = FontIcon(17);
    PaintText(g, Glyph(gl), icon.get(), onFill ? P.onFill : P.text, ic,
              StringAlignmentCenter, StringAlignmentCenter);

    if (hot && g_audio.ok) {
        wchar_t buf[8];
        wsprintfW(buf, L"%d", (int)lround(lvl * 100));
        auto f = FontSemibold(11.5f);
        bool topOnFill = (sl.GetBottom() - fh) <= sl.Y + 22;
        PaintText(g, buf, f.get(), topOnFill ? P.onFill : P.textDim,
                  RectF(sl.X, sl.Y + 8, sl.Width, 18), StringAlignmentCenter);
    }

    auto icon2 = FontIcon(20);
    auto btn = [&](RectF r, int id, wchar_t glyph, bool on) {
        GraphicsPath c;
        c.AddEllipse(r);
        SolidBrush b(on ? P.active : (w->hover == id ? P.controlHover : P.control));
        g.FillPath(&b, &c);
        PaintText(g, Glyph(glyph), icon2.get(), on ? P.onActive : P.text, r,
                  StringAlignmentCenter, StringAlignmentCenter);
    };
    btn(RectF(84, 16, 52, 52), HIT_SPEAKER, 0xE7F5, false);
    btn(RectF(84, 82, 52, 52), HIT_MUTE, 0xE74F, g_audio.muted);
}

static void DrawBattery(Graphics& g, Widget* w, const Palette& P) {
    RectF ring(17, 17, 56, 56);
    bool low = g_batt.present && !g_batt.ac && g_batt.pct <= 20;
    Color prog = low ? Color(255, 255, 69, 58) : A(P.text, 255);
    if (g_alarm == 1)
        prog = Color(255, 52, 199, 89);
    else if (g_alarm == 2)
        prog = Color(255, 255, 69, 58);
    float gap = g_batt.ac ? 44.f : 0.f;
    DrawRing(g, ring, 5.5f, g_batt.pct / 100.f, P.track, prog, gap);

    auto icon = FontIcon(24);
    PaintText(g, Glyph(0xE7F8), icon.get(), P.text, ring, StringAlignmentCenter,
              StringAlignmentCenter);
    if (g_batt.ac) {
        auto bolt = FontIcon(14);
        PaintText(g, Glyph(0xE945), bolt.get(), P.text,
                  RectF(ring.X + ring.Width / 2 - 10, ring.Y - 10, 20, 20),
                  StringAlignmentCenter, StringAlignmentCenter);
    }

    wchar_t buf[16];
    if (g_batt.present)
        wsprintfW(buf, L"%d%%", g_batt.pct);
    else
        lstrcpyW(buf, L"AC");
    auto big = FontLight(44);
    PaintText(g, buf, big.get(), (low && !g_alarm) ? prog : P.text,
              RectF(11, 84, w->wDip - 14, 56));
}

static void DrawCalendar(Graphics& g, Widget* w, const Palette& P) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    int y, m;
    DisplayedMonth(y, m);
    float gx = CalGridX(w), cw = 21.f, ch = 18.5f, gy = 14.f;

    SolidBrush bar(P.text);
    g.FillRectangle(&bar, 16.f, 17.5f, 1.5f, 13.f);
    auto fHead = FontSemibold(13.5f);
    PaintText(g, L"Today", fHead.get(), P.text, RectF(22, 13, gx - 30, 22));
    auto fTodo = FontRegular(13);
    auto fDone = FontRegular(13, FontStyleStrikeout);
    for (int i = 0; i < kTodoRows; i++) {
        RectF r(16, 38 + i * 20.f, gx - 26, 20);
        if (i < (int)g_s.todos.size()) {
            bool done = (g_todoDone >> i) & 1;
            if (w->hover == HIT_TODO + i)
                FillRound(g, RectF(r.X - 5, r.Y + 1, r.Width + 8, r.Height - 2), 6,
                          P.control);
            PaintText(g, g_s.todos[i], done ? fDone.get() : fTodo.get(),
                      done ? P.textFaint : P.textDim, r);
        } else {
            PaintText(g, L"-", fTodo.get(), P.textDim, r);
        }
    }

    auto fHdr = FontSemibold(10.5f);
    auto fDay = FontSemibold(10.5f);
    for (int c = 0; c < 7; c++) {
        int dow = g_s.weekMonday ? (c + 1) % 7 : c;
        PaintText(g, DayLetter(dow), fHdr.get(),
                  w->hover == HIT_CALHDR ? P.textDim : P.text,
                  RectF(gx + c * cw, gy, cw, 14), StringAlignmentCenter);
    }
    int first = Dow(y, m, 1);
    int startCol = g_s.weekMonday ? (first + 6) % 7 : first;
    int dim = DaysIn(y, m);
    int py = m == 1 ? y - 1 : y, pm = m == 1 ? 12 : m - 1;
    int pdim = DaysIn(py, pm);
    for (int i = 0; i < 42; i++) {
        int col = i % 7, row = i / 7;
        int d = i - startCol + 1;
        bool inM = d >= 1 && d <= dim;
        int shown = d < 1 ? pdim + d : d > dim ? d - dim : d;
        bool weekend = g_s.weekMonday ? col >= 5 : (col == 0 || col == 6);
        bool today = inM && y == now.wYear && m == now.wMonth && d == now.wDay;
        RectF cell(gx + col * cw, gy + 18 + row * ch, cw, ch);
        if (today)
            FillRound(g, RectF(cell.X + 2, cell.Y + 1.5f, cell.Width - 4, cell.Height - 3),
                      3, P.todayBg);
        Color c = !inM ? P.textFaint : (weekend && !today) ? P.textDim : P.text;
        wchar_t buf[4];
        wsprintfW(buf, L"%d", shown);
        PaintText(g, buf, fDay.get(), c, cell, StringAlignmentCenter);
    }
}

static void DrawSun(Graphics& g, Widget* w, const Palette& P) {
    SunInfo si = GetSunInfo();
    float W = w->wDip, H = w->hDip, hy = 104;
    SolidBrush shade(P.shade);
    g.FillRectangle(&shade, 0.f, hy, W, H - hy);

    double dayLen = si.status == 0 ? fmod(si.set - si.rise + 24, 24)
                  : si.status == 2 ? 24 : 0;
    double noon = si.status == 0 ? fmod(si.rise + dayLen / 2, 24) : 12;
    double vh = cos(kPi * dayLen / 24);
    double k = (hy - 42) / (1 - vh < 0.25 ? 0.25 : 1 - vh);
    auto Y = [&](double t) {
        double v = cos(2 * kPi * (t - noon) / 24);
        return (float)(hy - (v - vh) * k);
    };
    std::vector<PointF> pts;
    for (float x = -2; x <= W + 2; x += 2)
        pts.push_back(PointF(x, Y(x / W * 24)));

    Pen hi(P.curveHi, 1.3f), lo(P.curveLo, 1.1f);
    {
        GraphicsState st = g.Save();
        g.SetClip(RectF(-1, -1, W + 2, hy + 1), CombineModeIntersect);
        g.DrawLines(&hi, pts.data(), (INT)pts.size());
        g.Restore(st);
        st = g.Save();
        g.SetClip(RectF(-1, hy, W + 2, H - hy + 1), CombineModeIntersect);
        g.DrawLines(&lo, pts.data(), (INT)pts.size());
        g.Restore(st);
    }
    Pen hz(P.horizon, 1.f);
    g.DrawLine(&hz, 0.f, hy, W, hy);

    float sx = (float)(si.now / 24 * W), sy = Y(si.now);
    bool up = sy <= hy;
    Color sunC = g_dark ? Color(255, 255, 255, 255) : Color(255, 255, 196, 80);
    for (int i = 0; i < 2; i++) {
        float rr = i == 0 ? 34.f : 16.f;
        GraphicsPath gp;
        gp.AddEllipse(sx - rr, sy - rr, 2 * rr, 2 * rr);
        PathGradientBrush pg(&gp);
        pg.SetCenterColor(A(sunC, (BYTE)((i == 0 ? 120 : 170) * (up ? 1 : 0.35f))));
        Color sur = A(sunC, 0);
        INT n = 1;
        pg.SetSurroundColors(&sur, &n);
        g.FillPath(&pg, &gp);
    }
    SolidBrush core(A(sunC, up ? 255 : 110));
    g.FillEllipse(&core, sx - 6.5f, sy - 6.5f, 13.f, 13.f);

    std::wstring top, bottom;
    wchar_t arrow = 0;
    if (si.status == 0) {
        top = FormatTime(si.isDay ? si.set : si.riseNext);
        bottom = FormatTime(si.isDay ? si.rise : si.set);
        arrow = si.isDay ? 0xE74B : 0xE74A;
    } else {
        top = L"\x2014";
    }
    auto fTop = FontDisplay(g_s.use24h ? 24.f : 20.f);
    auto fArr = FontIcon(13);
    float tw = MeasureW(g, top, fTop.get());
    float total = tw + (arrow ? 22 : 0);
    float x0 = (W - total) / 2;
    PaintText(g, top, fTop.get(), P.text, RectF(x0, 8, tw + 4, 34));
    if (arrow)
        PaintText(g, Glyph(arrow), fArr.get(), P.text, RectF(x0 + tw + 6, 8, 16, 34),
                  StringAlignmentCenter);
    if (!bottom.empty()) {
        auto fb = FontRegular(16);
        PaintText(g, bottom, fb.get(), P.textDim, RectF(0, hy + 8, W, 30),
                  StringAlignmentCenter);
    }
}

static void DrawMoon(Graphics& g, Widget* w) {
    double age = MoonAge();
    bool south = g_s.lat < 0;
    float D = 86, cx = w->wDip / 2, cy = w->hDip / 2;
    float frac = (float)((1 - cos(2 * kPi * age / kSynodic)) / 2);
    {
        GraphicsPath gp;
        gp.AddEllipse(cx - D * 0.9f, cy - D * 0.9f, D * 1.8f, D * 1.8f);
        PathGradientBrush pg(&gp);
        pg.SetCenterColor(Color((BYTE)(40 * frac), 220, 225, 235));
        Color sur(0, 220, 225, 235);
        INT n = 1;
        pg.SetSurroundColors(&sur, &n);
        g.FillPath(&pg, &gp);
    }
    if (Bitmap* bmp = GetMoonBitmap((int)lroundf(D * w->scale), age, south))
        g.DrawImage(bmp, RectF(cx - D / 2, cy - D / 2, D, D));
}

static void DrawClock(Graphics& g, Widget* w, const Palette& P) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    float cx = w->wDip / 2, cy = w->hDip / 2, R = 63;
    {
        GraphicsPath face;
        face.AddEllipse(cx - R, cy - R, 2 * R, 2 * R);
        SolidBrush fb(g_dark ? Color(70, 0, 0, 0) : Color(160, 255, 255, 255));
        g.FillPath(&fb, &face);
        Pen rim(A(P.text, 35), 1.f);
        g.DrawPath(&rim, &face);
    }
    for (int i = 0; i < 60; i++) {
        float a = i * 6 * kPi / 180;
        bool hour = i % 5 == 0;
        if (hour && i % 15 == 0)
            continue;
        float r1 = R - 5, r2 = hour ? R - 11 : R - 8;
        Pen tp(hour ? A(P.text, 210) : A(P.text, 70), hour ? 1.6f : 0.8f);
        tp.SetStartCap(LineCapRound);
        tp.SetEndCap(LineCapRound);
        g.DrawLine(&tp, cx + sinf(a) * r1, cy - cosf(a) * r1, cx + sinf(a) * r2,
                   cy - cosf(a) * r2);
    }
    auto fNum = FontSemibold(14);
    const wchar_t* nums[] = {L"12", L"3", L"6", L"9"};
    for (int i = 0; i < 4; i++) {
        float a = i * 90 * kPi / 180, r = R - 16;
        PaintText(g, nums[i], fNum.get(), P.text,
                  RectF(cx + sinf(a) * r - 12, cy - cosf(a) * r - 9, 24, 18),
                  StringAlignmentCenter);
    }
    float sec = st.wSecond + (g_s.clockSeconds ? st.wMilliseconds / 1000.f : 0);
    float minute = st.wMinute + sec / 60.f;
    float hour = (st.wHour % 12) + minute / 60.f;
    auto hand = [&](float angDeg, float len, float back, float width, const Color& c) {
        float a = angDeg * kPi / 180;
        Pen p(c, width);
        p.SetStartCap(LineCapRound);
        p.SetEndCap(LineCapRound);
        g.DrawLine(&p, cx - sinf(a) * back, cy + cosf(a) * back, cx + sinf(a) * len,
                   cy - cosf(a) * len);
    };
    Color handC = A(P.text, 255);
    hand(hour * 30, R * 0.5f, 6, 4.5f, handC);
    hand(minute * 6, R * 0.76f, 6, 3.0f, handC);
    Color secC(255, 255, 149, 0);
    if (g_s.clockSeconds)
        hand(sec * 6, R * 0.84f, 13, 1.3f, secC);
    SolidBrush hub(g_s.clockSeconds ? secC : handC);
    g.FillEllipse(&hub, cx - 3.5f, cy - 3.5f, 7.f, 7.f);
    SolidBrush hub2(g_dark ? Color(255, 30, 30, 36) : Color(255, 255, 255, 255));
    g.FillEllipse(&hub2, cx - 1.3f, cy - 1.3f, 2.6f, 2.6f);
}

static void DrawSystem(Graphics& g, Widget* w, const Palette& P) {
    auto fPct = FontRegular(16);
    auto fCap = FontRegular(11.5f);
    auto ringFor = [&](float x, int pct, const wchar_t* cap) {
        RectF ring(x, 18, 54, 54);
        Color prog = pct >= 90 ? Color(255, 255, 69, 58)
                   : pct >= 70 ? Color(255, 255, 159, 10) : A(P.text, 255);
        DrawRing(g, ring, 6.f, pct / 100.f, P.track, prog);
        wchar_t buf[8];
        wsprintfW(buf, L"%d", pct);
        PaintText(g, buf, fPct.get(), P.text, ring, StringAlignmentCenter,
                  StringAlignmentCenter);
        PaintText(g, cap, fCap.get(), P.textDim, RectF(x - 8, 77, 70, 16),
                  StringAlignmentCenter);
    };
    ringFor(15, g_sys.cpu, L"CPU %");
    ringFor(81, g_sys.ram, L"RAM %");
    wchar_t buf[64];
    int u = (int)lround(g_sys.ramUsedGB * 10), t = (int)lround(g_sys.ramTotalGB);
    wsprintfW(buf, L"%d.%d / %d GB", u / 10, u % 10, t);
    auto fInfo = FontRegular(12.5f);
    PaintText(g, buf, fInfo.get(), P.textDim, RectF(0, 104, w->wDip, 18),
              StringAlignmentCenter);
    auto fIc = FontIcon(12);
    PaintText(g, Glyph(0xE950), fIc.get(), P.textFaint, RectF(0, 122, w->wDip, 16),
              StringAlignmentCenter);
}

static void DrawStorage(Graphics& g, Widget* w, const Palette& P) {
    auto fName = FontSemibold(13);
    auto fInfo = FontRegular(11.5f);
    auto ic = FontIcon(14);
    float y = 16;
    float rowH = g_drives.size() <= 1 ? 60.f : g_drives.size() == 2 ? 62.f : 42.f;
    if (g_drives.empty())
        PaintText(g, L"No drives", fName.get(), P.textDim, RectF(0, 0, w->wDip, w->hDip),
                  StringAlignmentCenter);
    for (auto& d : g_drives) {
        wchar_t name[16];
        wsprintfW(name, L"%c:", d.letter);
        PaintText(g, Glyph(0xEDA2), ic.get(), P.textDim, RectF(14, y, 18, 18));
        PaintText(g, name, fName.get(), P.text, RectF(35, y, 40, 18));
        std::wstring freeStr = FormatGB(d.totalGB - d.usedGB) + L" free";
        PaintText(g, freeStr, fInfo.get(), P.textDim, RectF(60, y, w->wDip - 74, 18),
                  StringAlignmentFar);
        float pct = (float)(d.usedGB / d.totalGB);
        RectF bar(14, y + 22, w->wDip - 28, 6);
        FillRound(g, bar, 3, P.track);
        Color c = pct >= 0.9f ? Color(255, 255, 69, 58) : A(P.text, 235);
        if (pct > 0.01f)
            FillRound(g, RectF(bar.X, bar.Y, Maxf(6, bar.Width * pct), bar.Height), 3, c);
        if (g_drives.size() <= 2) {
            std::wstring s = FormatGB(d.usedGB) + L" of " + FormatGB(d.totalGB);
            PaintText(g, s, fInfo.get(), P.textFaint, RectF(14, y + 31, w->wDip - 28, 16));
        }
        y += rowH;
    }
}

static void DrawNetwork(Graphics& g, Widget* w, const Palette& P) {
    float W = w->wDip;
    auto fHdr = FontSemibold(10.5f);
    auto fIc = FontIcon(15);
    auto fCap = FontRegular(12);
    Color accent = g_dark ? Color(255, 120, 200, 255) : Color(255, 0, 122, 255);

    PaintText(g, L"TODAY", fHdr.get(), P.textDim,
              RectF(15, 11, W - 30, 16));

    // Connection source at the top right: Wi-Fi name / Ethernet / mobile
    {
        AcquireSRWLockShared(&g_connLock);
        std::wstring conn = g_connName;
        ReleaseSRWLockShared(&g_connLock);
        int type = g_connType;
        if (!conn.empty()) {
            wchar_t glyph = type == CONN_WIFI ? 0xE701 : type == CONN_ETHERNET ? 0xE839
                          : type == CONN_CELL ? 0xEC3B : 0xF384;
            auto fConn = FontSemibold(10.5f);
            auto fConnIc = FontIcon(11);
            float maxW = W - 72;
            float tw = Minf(MeasureW(g, conn, fConn.get()), maxW);
            float right = W - 14;
            Color cc = type == CONN_NONE ? Color(255, 255, 69, 58) : P.textDim;
            PaintText(g, conn, fConn.get(), cc, RectF(right - tw - 2, 11, tw + 4, 16),
                      StringAlignmentFar);
            PaintText(g, Glyph(glyph), fConnIc.get(), cc,
                      RectF(right - tw - 19, 11, 15, 16), StringAlignmentCenter);
        }
    }

    // Network icon
    RectF dot(W / 2 - 15, 28, 30, 30);
    GraphicsPath cp;
    cp.AddEllipse(dot);
    SolidBrush bg(A(accent, 46));
    g.FillPath(&bg, &cp);
    PaintText(g, Glyph(0xE8AB), fIc.get(), accent, dot, StringAlignmentCenter,
              StringAlignmentCenter);  // up/down arrows

    // Total = downloaded + uploaded today
    ULONG64 total = g_net.baseRx + g_net.liveRx + g_net.baseTx + g_net.liveTx;
    std::wstring v = FormatBytes(total);
    float size = 30;
    auto f = FontDisplay(size);
    while (size > 16 && MeasureW(g, v, f.get()) > W - 20) {
        size -= 1;
        f = FontDisplay(size);
    }
    PaintText(g, v, f.get(), P.text, RectF(0, 60, W, 38), StringAlignmentCenter);
    PaintText(g, L"Total data used", fCap.get(), P.textDim, RectF(0, 95, W, 16),
              StringAlignmentCenter);

    // Small breakdown: downloaded / uploaded
    auto fSm = FontRegular(11);
    auto fSmIc = FontIcon(10);
    Color downC = g_dark ? Color(255, 120, 200, 255) : Color(255, 0, 122, 255);
    Color upC = g_dark ? Color(255, 255, 170, 60) : Color(255, 220, 110, 0);
    std::wstring dn = FormatBytes(g_net.baseRx + g_net.liveRx);
    std::wstring upS = FormatBytes(g_net.baseTx + g_net.liveTx);
    float wd = MeasureW(g, dn, fSm.get()), wu = MeasureW(g, upS, fSm.get());
    float gap = 12, ic = 13, totalW = ic + wd + gap + ic + wu;
    float x = (W - totalW) / 2, y = 120;
    PaintText(g, Glyph(0xE896), fSmIc.get(), downC, RectF(x, y, ic, 16));
    PaintText(g, dn, fSm.get(), P.textDim, RectF(x + ic, y, wd + 4, 16));
    x += ic + wd + gap;
    PaintText(g, Glyph(0xE898), fSmIc.get(), upC, RectF(x, y, ic, 16));
    PaintText(g, upS, fSm.get(), P.textDim, RectF(x + ic, y, wu + 4, 16));
}

// App icon with real alpha (Bitmap::FromHICON drops transparency).
static std::unique_ptr<Bitmap> IconToBitmap(HICON icon) {
    ICONINFO ii;
    if (!GetIconInfo(icon, &ii))
        return nullptr;
    std::unique_ptr<Bitmap> out;
    BITMAP bm;
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm) && bm.bmWidth > 0) {
        int w = bm.bmWidth, h = bm.bmHeight;
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        std::vector<DWORD> px((size_t)w * h);
        HDC dc = GetDC(nullptr);
        GetDIBits(dc, ii.hbmColor, 0, h, px.data(), &bi, DIB_RGB_COLORS);
        bool hasAlpha = false;
        for (DWORD v : px)
            if (v >> 24) {
                hasAlpha = true;
                break;
            }
        if (!hasAlpha && ii.hbmMask) {  // old-style icon: use the AND mask
            std::vector<DWORD> mask((size_t)w * h);
            GetDIBits(dc, ii.hbmMask, 0, h, mask.data(), &bi, DIB_RGB_COLORS);
            for (size_t i = 0; i < px.size(); i++)
                px[i] = (mask[i] & 0xFFFFFF) ? 0 : (px[i] | 0xFF000000);
        }
        ReleaseDC(nullptr, dc);
        out = std::make_unique<Bitmap>(w, h, PixelFormat32bppPARGB);
        BitmapData bd;
        Rect rr(0, 0, w, h);
        if (out->LockBits(&rr, ImageLockModeWrite, PixelFormat32bppPARGB, &bd) == Ok) {
            for (int y = 0; y < h; y++) {
                DWORD* row = (DWORD*)((BYTE*)bd.Scan0 + y * bd.Stride);
                for (int x = 0; x < w; x++) {
                    DWORD v = px[(size_t)y * w + x];
                    unsigned a = v >> 24;
                    unsigned r = ((v >> 16) & 255) * a / 255, g = ((v >> 8) & 255) * a / 255,
                             b = (v & 255) * a / 255;
                    row[x] = (a << 24) | (r << 16) | (g << 8) | b;
                }
            }
            out->UnlockBits(&bd);
        }
    }
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return out;
}

static Bitmap* AppIcon(const std::wstring& path) {
    if (path.empty())
        return nullptr;
    for (auto& e : g_appIcons)
        if (e.path == path)
            return e.bmp.get();
    IconEntry e;
    e.path = path;
    SHFILEINFOW sfi{};
    if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON) &&
        sfi.hIcon) {
        e.bmp = IconToBitmap(sfi.hIcon);
        DestroyIcon(sfi.hIcon);
    }
    if (g_appIcons.size() > 40)
        g_appIcons.clear();
    g_appIcons.push_back(std::move(e));
    return g_appIcons.back().bmp.get();
}

static Color PowerColor(int action) {
    switch (action) {
        case 0: return Color(255, 255, 69, 58);    // shut down: red
        case 1: return Color(255, 255, 159, 10);   // restart: orange
        case 2: return Color(255, 100, 170, 255);  // sleep: blue
        case 3: return Color(255, 175, 130, 255);  // hibernate: purple
        case 4: return Color(255, 52, 199, 89);    // lock: green
        case 5: return Color(255, 255, 214, 10);   // sign out: yellow
        default: return Color(255, 200, 200, 210); // screen off: grey
    }
}

// ---------------------------------------------------------------------------
// Now playing (Windows media sessions: Spotify, browsers, VLC, ...)
// ---------------------------------------------------------------------------

static void Invalidate(Widget* w);

// Where the now-playing info comes from.
enum { SRC_NONE, SRC_SMTC, SRC_AIMP, SRC_TITLE };

struct MediaState {
    bool has = false, playing = false, knowsState = true;
    std::wstring title, artist, app;
    std::wstring iconPath;    // player exe, used as artwork when there is no cover
    double pos = 0, dur = 0;  // seconds (dur 0 = unknown)
    DWORD stamp = 0;          // GetTickCount() when pos was read
    int src = SRC_NONE;
};
static SRWLOCK g_mediaLock = SRWLOCK_INIT;
static MediaState g_mediaPending;
static std::vector<BYTE> g_artPending;  // encoded image (from Windows media)
static HBITMAP g_artHbmPending;          // or a decoded bitmap (from a music file)
static bool g_artPendingChanged = false;
static Bitmap* AppIcon(const std::wstring& path);
static std::atomic<bool> g_mediaFresh{false};
static std::atomic<int> g_mediaCmd{0};  // 1 prev, 2 play/pause, 3 next
static HANDLE g_mediaThread, g_mediaWake;
static MediaState g_media;  // widget thread copy
static std::unique_ptr<Bitmap> g_art;

static std::wstring PrettyAppName(std::wstring id) {
    size_t bang = id.find(L'!');
    if (bang != std::wstring::npos)
        id = id.substr(bang + 1);
    size_t sl = id.find_last_of(L"\\/");
    if (sl != std::wstring::npos)
        id = id.substr(sl + 1);
    if (id.size() > 4 && !lstrcmpiW(id.c_str() + id.size() - 4, L".exe"))
        id.resize(id.size() - 4);
    if (!lstrcmpiW(id.c_str(), L"msedge") || !lstrcmpiW(id.c_str(), L"MSEdge")) return L"Edge";
    if (!lstrcmpiW(id.c_str(), L"chrome")) return L"Chrome";
    if (!lstrcmpiW(id.c_str(), L"firefox") || id == L"308046B0AF4A39CB") return L"Firefox";
    if (!lstrcmpiW(id.c_str(), L"brave")) return L"Brave";
    if (!id.empty())
        id[0] = towupper(id[0]);
    return id;
}

static double MediaPosNow();

// Runs an async WinRT call but gives up after `ms` (some apps never answer).
template <typename Op>
static auto AwaitFor(Op op, int ms) {
    if (op.wait_for(std::chrono::milliseconds(ms)) !=
        winrt::Windows::Foundation::AsyncStatus::Completed) {
        try { op.Cancel(); } catch (...) {}
        throw winrt::hresult_error(E_ABORT);
    }
    return op.GetResults();
}

static std::wstring ProcessPathOf(HWND h) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    std::wstring out;
    if (HANDLE ph = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t buf[MAX_PATH];
        DWORD n = MAX_PATH;
        if (QueryFullProcessImageNameW(ph, 0, buf, &n))
            out.assign(buf, n);
        CloseHandle(ph);
    }
    return out;
}

static std::wstring BaseNameLower(const std::wstring& path) {
    size_t sl = path.find_last_of(L"\\/");
    std::wstring n = sl == std::wstring::npos ? path : path.substr(sl + 1);
    CharLowerBuffW(&n[0], (DWORD)n.size());
    return n;
}

// Cover art embedded in a music file, via the Windows thumbnail system.
static HBITMAP FileCoverArt(const std::wstring& path) {
    IShellItemImageFactory* f = nullptr;
    HBITMAP hb = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                              __uuidof(IShellItemImageFactory), (void**)&f)) &&
        f) {
        SIZE sz{300, 300};
        if (FAILED(f->GetImage(sz, SIIGBF_THUMBNAILONLY | SIIGBF_BIGGERSIZEOK, &hb)))
            hb = nullptr;
        f->Release();
    }
    return hb;
}

// ---- AIMP: official remote interface (window "AIMP2_RemoteInfo" + shared memory)
static const UINT WM_AIMP_COMMAND = WM_USER + 0x75, WM_AIMP_PROPERTY = WM_USER + 0x77;
enum { AIMP_CMD_PLAYPAUSE = 14, AIMP_CMD_NEXT = 17, AIMP_CMD_PREV = 18 };

static bool QueryAimp(MediaState& st, std::wstring& filePath, HWND& hwnd) {
    hwnd = FindWindowW(L"AIMP2_RemoteInfo", nullptr);
    if (!hwnd)
        return false;
    auto prop = [&](WPARAM id) -> LRESULT {
        DWORD_PTR r = 0;
        SendMessageTimeoutW(hwnd, WM_AIMP_PROPERTY, id, 0, SMTO_ABORTIFHUNG, 300, &r);
        return (LRESULT)r;
    };
    LRESULT state = prop(0x40);  // 0 stopped, 1 paused, 2 playing
    HANDLE map = OpenFileMappingW(FILE_MAP_READ, FALSE, L"AIMP2_RemoteInfo");
    if (!map)
        return false;
    const BYTE* v = (const BYTE*)MapViewOfFile(map, FILE_MAP_READ, 0, 0, 2048);
    bool ok = false;
    if (v) {
        DWORD hdr = *(const DWORD*)v;
        if (hdr < 64 || hdr > 512)
            hdr = 88;
        const DWORD* lens = (const DWORD*)(v + 40);  // album, artist, date, file, genre, title
        size_t off = hdr;
        std::wstring fields[6];
        for (int i = 0; i < 6; i++) {
            size_t bytes = (size_t)lens[i] * 2;
            if (lens[i] > 1000 || off + bytes > 2048)
                break;
            fields[i].assign((const wchar_t*)(v + off), lens[i]);
            off += bytes;
        }
        UnmapViewOfFile(v);
        if (!fields[5].empty() || !fields[3].empty()) {
            st.title = fields[5];
            if (st.title.empty()) {  // fall back to the file name
                size_t sl = fields[3].find_last_of(L"\\/");
                st.title = fields[3].substr(sl == std::wstring::npos ? 0 : sl + 1);
            }
            st.artist = fields[1];
            filePath = fields[3];
            ok = true;
        }
    }
    CloseHandle(map);
    if (!ok || state == 0)
        return false;  // stopped or nothing loaded
    st.has = true;
    st.playing = state == 2;
    st.app = L"AIMP";
    st.pos = prop(0x20) / 1000.0;
    st.dur = prop(0x30) / 1000.0;
    st.src = SRC_AIMP;
    st.iconPath = ProcessPathOf(hwnd);
    return true;
}

// ---- Players without any API: read the song from the window title.
struct TitlePlayer {
    const wchar_t* exe;
    const wchar_t* name;
    const wchar_t* suffix;  // text the player appends to the title
};
static const TitlePlayer kTitlePlayers[] = {
    {L"spotify.exe", L"Spotify", L""},  // no suffix to strip
    {L"vlc.exe", L"VLC", L" - VLC media player"},
    {L"foobar2000.exe", L"foobar2000", L" [foobar2000"},
    {L"winamp.exe", L"Winamp", L" - Winamp"},
    {L"musicbee.exe", L"MusicBee", L" - MusicBee"},
    {L"potplayermini64.exe", L"PotPlayer", L" - PotPlayer"},
    {L"potplayermini.exe", L"PotPlayer", L" - PotPlayer"},
    {L"potplayer64.exe", L"PotPlayer", L" - PotPlayer"},
    {L"mpc-hc64.exe", L"MPC-HC", L" - MPC-HC"},
    {L"mpc-hc.exe", L"MPC-HC", L" - MPC-HC"},
    {L"mpc-be64.exe", L"MPC-BE", L" - MPC-BE"},
    {L"kmplayer.exe", L"KMPlayer", L" - KMPlayer"},
    {L"gom.exe", L"GOM Player", L" - GOM Player"},
    {L"mediamonkey.exe", L"MediaMonkey", L" - MediaMonkey"},
    {L"clementine.exe", L"Clementine", L" - Clementine"},
    {L"strawberry.exe", L"Strawberry", L" - Strawberry"},
};

struct TitleFind {
    MediaState st;
    HWND hwnd = nullptr;
};

static BOOL CALLBACK FindTitlePlayerProc(HWND h, LPARAM lp) {
    auto* tf = (TitleFind*)lp;
    if (!IsWindowVisible(h) && !IsIconic(h))
        return TRUE;
    if (GetWindow(h, GW_OWNER))
        return TRUE;
    wchar_t title[512];
    int n = GetWindowTextW(h, title, 512);
    if (n <= 0)
        return TRUE;
    std::wstring path = ProcessPathOf(h);
    std::wstring exe = BaseNameLower(path);
    for (auto& tp : kTitlePlayers) {
        if (exe != tp.exe)
            continue;
        std::wstring t(title, n);
        bool stopped = t.find(L"[Stopped]") != std::wstring::npos;
        bool paused = t.find(L"[Paused]") != std::wstring::npos;
        size_t suf = t.find(tp.suffix);
        if (suf != std::wstring::npos)
            t.resize(suf);
        if (exe == L"winamp.exe") {  // "12. Artist - Title"
            size_t dot = t.find(L". ");
            if (dot != std::wstring::npos && dot < 6)
                t = t.substr(dot + 2);
        }
        while (!t.empty() && iswspace(t.back())) t.pop_back();
        if (t.empty() || stopped || !lstrcmpiW(t.c_str(), tp.name) ||
            !_wcsnicmp(t.c_str(), tp.name, wcslen(tp.name)))
            return TRUE;  // idle window, keep looking
        size_t dash = t.find(L" - ");
        if (dash != std::wstring::npos) {
            tf->st.artist = t.substr(0, dash);
            tf->st.title = t.substr(dash + 3);
        } else {
            tf->st.title = t;
        }
        tf->st.has = true;
        tf->st.playing = !paused;
        tf->st.knowsState = paused;  // title only tells us when it is paused
        tf->st.app = tp.name;
        tf->st.iconPath = path;
        tf->st.src = SRC_TITLE;
        tf->hwnd = h;
        return FALSE;
    }
    return TRUE;
}

static DWORD WINAPI MediaThread(LPVOID) {
    using namespace winrt::Windows::Media::Control;
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    std::wstring lastTrack;
    int artTries = 0, lastSrc = SRC_NONE, shownSrc = SRC_NONE;
    HWND aimpWnd = nullptr, titleWnd = nullptr;
    HANDLE waits[2] = {g_exitEvent, g_mediaWake};
    for (int loop = 0;; loop++) {
        MediaState smtc, aimp;
        GlobalSystemMediaTransportControlsSession ses{nullptr};
        GlobalSystemMediaTransportControlsSessionMediaProperties props{nullptr};
        // 1. Commands for whatever is currently shown.
        int cmd = g_mediaCmd.exchange(0);
        try {
            if (!mgr)
                mgr = AwaitFor(GlobalSystemMediaTransportControlsSessionManager::RequestAsync(),
                               3000);
            ses = mgr.GetCurrentSession();
            if (cmd && shownSrc == SRC_SMTC && ses) {
                if (cmd == 1) AwaitFor(ses.TrySkipPreviousAsync(), 1500);
                else if (cmd == 2) AwaitFor(ses.TryTogglePlayPauseAsync(), 1500);
                else if (cmd == 3) AwaitFor(ses.TrySkipNextAsync(), 1500);
                cmd = 0;
            }
        } catch (...) {
            if (!ses)
                mgr = nullptr;
        }
        if (cmd && shownSrc == SRC_AIMP && aimpWnd) {
            DWORD_PTR r;
            WPARAM c = cmd == 1 ? AIMP_CMD_PREV : cmd == 2 ? AIMP_CMD_PLAYPAUSE : AIMP_CMD_NEXT;
            SendMessageTimeoutW(aimpWnd, WM_AIMP_COMMAND, c, 0, SMTO_ABORTIFHUNG, 500, &r);
        } else if (cmd && shownSrc == SRC_TITLE && titleWnd) {
            WORD ac = cmd == 1 ? APPCOMMAND_MEDIA_PREVIOUSTRACK
                    : cmd == 2 ? APPCOMMAND_MEDIA_PLAY_PAUSE : APPCOMMAND_MEDIA_NEXTTRACK;
            PostMessageW(titleWnd, WM_APPCOMMAND, (WPARAM)titleWnd, MAKELPARAM(0, ac));
        }

        // 2. Windows media session (Spotify, browsers, Media Player, ...)
        try {
            if (ses) {
                props = AwaitFor(ses.TryGetMediaPropertiesAsync(), 2000);
                auto pb = ses.GetPlaybackInfo();
                auto tl = ses.GetTimelineProperties();
                smtc.has = true;
                smtc.src = SRC_SMTC;
                smtc.title = props.Title();
                smtc.artist = props.Artist();
                smtc.app = PrettyAppName(std::wstring(ses.SourceAppUserModelId()));
                auto status = pb.PlaybackStatus();
                smtc.playing =
                    status == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                if (status == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Stopped ||
                    status == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Closed)
                    smtc.has = !smtc.title.empty();
                smtc.dur = (tl.EndTime() - tl.StartTime()).count() / 1e7;
                smtc.pos = (tl.Position() - tl.StartTime()).count() / 1e7;
                if (smtc.playing) {
                    double since = (winrt::clock::now() - tl.LastUpdatedTime()).count() / 1e7;
                    if (since > 0 && since < 3600)
                        smtc.pos += since;
                }
                if (smtc.dur > 0 && smtc.pos > smtc.dur)
                    smtc.pos = smtc.dur;
            }
        } catch (...) {
        }

        // 3. AIMP and players that only expose a window title.
        std::wstring aimpFile;
        bool haveAimp = QueryAimp(aimp, aimpFile, aimpWnd);
        TitleFind tf;
        EnumWindows(FindTitlePlayerProc, (LPARAM)&tf);
        titleWnd = tf.hwnd;

        // 4. Pick a source: whatever is playing; otherwise the one that played last.
        MediaState st;
        if (smtc.has && smtc.playing) st = smtc;
        else if (haveAimp && aimp.playing) st = aimp;
        else if (tf.st.has && tf.st.playing && !tf.st.knowsState) st = tf.st;
        else if (lastSrc == SRC_AIMP && haveAimp) st = aimp;
        else if (lastSrc == SRC_TITLE && tf.st.has) st = tf.st;
        else if (smtc.has) st = smtc;
        else if (haveAimp) st = aimp;
        else if (tf.st.has) st = tf.st;
        if (st.has && st.playing)
            lastSrc = st.src;
        shownSrc = st.src;

        // 5. Artwork: retry until the app provides it (it often arrives late).
        std::vector<BYTE> art;
        HBITMAP artHbm = nullptr;
        bool artChanged = false;
        std::wstring key = st.has ? st.title + L"|" + st.artist + L"|" + st.app : L"";
        if (key != lastTrack) {
            lastTrack = key;
            artTries = 0;
            artChanged = true;  // clear old art right away
        }
        bool wantArt = st.has && (artChanged || (artTries > 0 && artTries < 12) ||
                                  (artTries >= 12 && loop % 10 == 0 && artTries < 40));
        if (wantArt && st.src == SRC_SMTC && props) {
            artTries++;
            try {
                if (auto thumb = props.Thumbnail()) {
                    auto stream = AwaitFor(thumb.OpenReadAsync(), 2000);
                    uint32_t size = (uint32_t)stream.Size();
                    if (size && size < 16u * 1024 * 1024) {
                        winrt::Windows::Storage::Streams::DataReader rd(stream);
                        AwaitFor(rd.LoadAsync(size), 2000);
                        art.resize(size);
                        rd.ReadBytes(art);
                    }
                }
            } catch (...) {
                art.clear();
            }
            if (!art.empty()) {
                artChanged = true;
                artTries = 1000;  // got it
            }
        } else if (wantArt && st.src == SRC_AIMP && !aimpFile.empty()) {
            artTries = 1000;  // one try per song
            artHbm = FileCoverArt(aimpFile);
            artChanged = true;
        } else if (artChanged) {
            artTries = 1000;
        }

        st.stamp = GetTickCount();
        AcquireSRWLockExclusive(&g_mediaLock);
        g_mediaPending = st;
        if (artChanged) {
            g_artPending = std::move(art);
            if (g_artHbmPending)
                DeleteObject(g_artHbmPending);
            g_artHbmPending = artHbm;
            g_artPendingChanged = true;
        } else if (artHbm) {
            DeleteObject(artHbm);
        }
        ReleaseSRWLockExclusive(&g_mediaLock);
        g_mediaFresh = true;

        if (WaitForMultipleObjects(2, waits, FALSE, 1000) == WAIT_OBJECT_0)
            break;
    }
    AcquireSRWLockExclusive(&g_mediaLock);
    if (g_artHbmPending)
        DeleteObject(g_artHbmPending);
    g_artHbmPending = nullptr;
    ReleaseSRWLockExclusive(&g_mediaLock);
    winrt::uninit_apartment();
    return 0;
}

static void MediaCommand(int cmd) {
    g_mediaCmd = cmd;
    if (cmd == 2) {  // feel instant: flip the icon now
        g_media.pos = MediaPosNow();
        g_media.playing = !g_media.playing;
        g_media.stamp = GetTickCount();
    }
    if (g_mediaWake)
        SetEvent(g_mediaWake);
}

static bool TakeMedia() {
    if (!g_mediaFresh.exchange(false))
        return false;
    std::vector<BYTE> art;
    HBITMAP hbm = nullptr;
    bool artChanged;
    AcquireSRWLockExclusive(&g_mediaLock);
    g_media = g_mediaPending;
    artChanged = g_artPendingChanged;
    if (artChanged) {
        art.swap(g_artPending);
        hbm = g_artHbmPending;
        g_artHbmPending = nullptr;
    }
    g_artPendingChanged = false;
    ReleaseSRWLockExclusive(&g_mediaLock);
    if (artChanged) {
        g_art.reset();
        if (!art.empty()) {
            if (IStream* st = SHCreateMemStream(art.data(), (UINT)art.size())) {
                auto b = std::make_unique<Bitmap>(st);
                if (b->GetLastStatus() == Ok && b->GetWidth() > 0)
                    g_art = std::move(b);
                st->Release();
            }
        } else if (hbm) {
            // Copy the pixels ourselves and make them opaque: thumbnail bitmaps often
            // carry a zero alpha channel, which would draw the cover see-through.
            BITMAP bm{};
            if (GetObjectW(hbm, sizeof(bm), &bm) && bm.bmWidth > 0 && bm.bmHeight > 0) {
                int w = bm.bmWidth, h = abs(bm.bmHeight);
                BITMAPINFO bi{};
                bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bi.bmiHeader.biWidth = w;
                bi.bmiHeader.biHeight = -h;
                bi.bmiHeader.biPlanes = 1;
                bi.bmiHeader.biBitCount = 32;
                bi.bmiHeader.biCompression = BI_RGB;
                auto out = std::make_unique<Bitmap>(w, h, PixelFormat32bppARGB);
                BitmapData bd;
                Rect rr(0, 0, w, h);
                if (out->LockBits(&rr, ImageLockModeWrite, PixelFormat32bppARGB, &bd) == Ok) {
                    std::vector<DWORD> px((size_t)w * h);
                    HDC dc = GetDC(nullptr);
                    GetDIBits(dc, hbm, 0, h, px.data(), &bi, DIB_RGB_COLORS);
                    ReleaseDC(nullptr, dc);
                    for (int y = 0; y < h; y++) {
                        DWORD* row = (DWORD*)((BYTE*)bd.Scan0 + y * bd.Stride);
                        for (int x = 0; x < w; x++)
                            row[x] = px[(size_t)y * w + x] | 0xFF000000;
                    }
                    out->UnlockBits(&bd);
                    g_art = std::move(out);
                }
            }
        }
        if (hbm)
            DeleteObject(hbm);
    }
    return true;
}

static double MediaPos();
static double MediaPosNow() { return MediaPos(); }

static double MediaPos() {
    double p = g_media.pos;
    if (g_media.playing)
        p += (GetTickCount() - g_media.stamp) / 1000.0;
    if (g_media.dur > 0 && p > g_media.dur)
        p = g_media.dur;
    return p < 0 ? 0 : p;
}

static std::wstring FormatDuration(double sec) {
    int s = (int)sec, h = s / 3600, m = (s / 60) % 60;
    wchar_t b[32];
    if (h)
        wsprintfW(b, L"%d:%02d:%02d", h, m, s % 60);
    else
        wsprintfW(b, L"%d:%02d", m, s % 60);
    return b;
}

// Album art cropped to fill `r`, with rounded corners.
static void DrawArt(Graphics& g, const RectF& r, float rad, const Palette& P) {
    GraphicsPath path;
    AddRoundRect(path, r, rad);
    if (g_art) {
        float iw = (float)g_art->GetWidth(), ih = (float)g_art->GetHeight();
        float sc = Maxf(r.Width / iw, r.Height / ih);
        float sw = r.Width / sc, sh = r.Height / sc;
        GraphicsState st = g.Save();
        g.SetClip(&path, CombineModeIntersect);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.DrawImage(g_art.get(), r, (iw - sw) / 2, (ih - sh) / 2, sw, sh, UnitPixel);
        g.Restore(st);
        Pen edge(Color(40, 255, 255, 255), 0.8f);
        g.DrawPath(&edge, &path);
    } else {
        SolidBrush b(P.control);
        g.FillPath(&b, &path);
        Bitmap* icon = g_media.has ? AppIcon(g_media.iconPath) : nullptr;
        if (icon) {
            float d = r.Width * 0.42f;
            g.DrawImage(icon, RectF(r.X + (r.Width - d) / 2, r.Y + (r.Height - d) / 2, d, d));
        } else {
            auto ic = FontIcon(r.Width * 0.32f);
            PaintText(g, Glyph(0xEC4F), ic.get(), P.textFaint, r, StringAlignmentCenter,
                      StringAlignmentCenter);
        }
    }
}

static void DrawMediaButton(Graphics& g, Widget* w, int id, const RectF& r, wchar_t glyph,
                            float size, const Color& fg, bool filled, const Color& fill) {
    bool hot = w->hover == id;
    float d = Minf(r.Width, r.Height);
    RectF c(r.X + (r.Width - d) / 2, r.Y + (r.Height - d) / 2, d, d);
    if (filled) {
        SolidBrush b(fill);
        g.FillEllipse(&b, c);
    } else if (hot) {
        SolidBrush b(Color(40, 255, 255, 255));
        g.FillEllipse(&b, c);
    }
    auto f = FontIcon(size);
    PaintText(g, Glyph(glyph), f.get(), fg, c, StringAlignmentCenter, StringAlignmentCenter);
}

static void DrawMusic(Graphics& g, Widget* w, const Palette& P) {
    float W = w->wDip;
    DrawArt(g, RectF(14, 14, 122, 122), 12, P);
    float x0 = 150, cw = W - x0 - 16;
    auto fApp = FontSemibold(10);
    auto fTitle = FontSemibold(15);
    auto fArtist = FontRegular(12.5f);
    auto fTime = FontRegular(10.5f);
    std::wstring app = g_media.app;
    CharUpperW(&app[0]);
    PaintText(g, g_media.has ? app : L"MUSIC", fApp.get(), P.textFaint, RectF(x0, 14, cw, 16));
    PaintText(g, g_media.has && !g_media.title.empty() ? g_media.title : L"Not playing",
              fTitle.get(), P.text, RectF(x0, 30, cw, 22));
    PaintText(g, g_media.has ? g_media.artist : L"Play something in any app", fArtist.get(),
              P.textDim, RectF(x0, 52, cw, 18));
    // progress
    double pos = MediaPos(), dur = g_media.dur;
    RectF track(x0, 82, cw, 4);
    FillRound(g, track, 2, P.track);
    if (dur > 0)
        FillRound(g, RectF(track.X, track.Y, Maxf(4, track.Width * (float)(pos / dur)), 4), 2,
                  A(P.text, 230));
    if (dur > 0) {
        PaintText(g, FormatDuration(pos), fTime.get(), P.textFaint, RectF(x0, 88, 60, 14));
        PaintText(g, FormatDuration(dur), fTime.get(), P.textFaint,
                  RectF(x0 + cw - 60, 88, 60, 14), StringAlignmentFar);
    }
    // controls
    float cx = x0 + cw / 2;
    Color fg = g_media.has ? A(P.text, 255) : P.textFaint;
    DrawMediaButton(g, w, HIT_PREV, RectF(cx - 60, 106, 36, 34), 0xE892, 15, fg, false, fg);
    DrawMediaButton(g, w, HIT_PLAY, RectF(cx - 20, 104, 40, 38), g_media.playing ? 0xE769 : 0xE768,
                    18, P.onActive, true, g_media.has ? P.active : P.control);
    DrawMediaButton(g, w, HIT_NEXT, RectF(cx + 24, 106, 36, 34), 0xE893, 15, fg, false, fg);
}

static void DrawPlayback(Graphics& g, Widget* w, const Palette& P) {
    float W = w->wDip, H = w->hDip;
    if (g_art) {  // album art fills the card, darkened for legibility
        DrawArt(g, RectF(0, 0, W, H), 0, P);
        // Gamma-correct ("high quality") blending makes black overlays look washed out;
        // blend this one directly so the art is properly darkened behind the text.
        CompositingQuality cq = g.GetCompositingQuality();
        g.SetCompositingQuality(CompositingQualityAssumeLinear);
        LinearGradientBrush shade(RectF(0, -1, W, H + 2), Color(165, 0, 0, 0),
                                  Color(215, 0, 0, 0), LinearGradientModeVertical);
        g.FillRectangle(&shade, 0.f, 0.f, W, H);
        g.SetCompositingQuality(cq);
    }
    if (!g_art && g_media.has) {
        if (Bitmap* icon = AppIcon(g_media.iconPath))
            g.DrawImage(icon, RectF(W - 34, 12, 20, 20));
    }
    Color text = g_art ? Color(250, 255, 255, 255) : P.text;
    Color dim = g_art ? Color(190, 255, 255, 255) : P.textDim;
    auto fTitle = FontSemibold(13);
    auto fArtist = FontRegular(11.5f);
    PaintText(g, g_media.has && !g_media.title.empty() ? g_media.title : L"Not playing",
              fTitle.get(), text, RectF(14, 12, W - (g_art ? 28 : 52), 20));
    PaintText(g, g_media.has ? g_media.artist : L"No media", fArtist.get(), dim,
              RectF(14, 31, W - (g_art ? 28 : 52), 16));
    Color fg = g_media.has ? text : (g_art ? dim : P.textFaint);
    DrawMediaButton(g, w, HIT_PREV, RectF(14, 66, 34, 34), 0xE892, 15, fg, false, fg);
    DrawMediaButton(g, w, HIT_PLAY, RectF(49, 57, 52, 52), g_media.playing ? 0xE769 : 0xE768, 22,
                    g_art ? Color(255, 20, 20, 24) : P.onActive, true,
                    g_art ? Color(240, 255, 255, 255) : (g_media.has ? P.active : P.control));
    DrawMediaButton(g, w, HIT_NEXT, RectF(102, 66, 34, 34), 0xE893, 15, fg, false, fg);
    double dur = g_media.dur;
    RectF track(14, 126, W - 28, 3);
    FillRound(g, track, 1.5f, g_art ? Color(70, 255, 255, 255) : P.track);
    if (dur > 0)
        FillRound(g, RectF(track.X, track.Y, Maxf(3, track.Width * (float)(MediaPos() / dur)), 3),
                  1.5f, text);
}

// ---------------------------------------------------------------------------
// To-do list (stored with the mod, edited from the widget)
// ---------------------------------------------------------------------------

struct Task {
    bool done;
    std::wstring text;
};

static std::vector<Task> g_tasks;
static bool g_tasksLoaded = false;
static int g_menuTask = -1;

static void LoadTasks() {
    g_tasks.clear();
    wchar_t buf[8192] = L"";
    Wh_GetStringValue(L"todoItems", buf, 8192);
    std::wstring all = buf;
    size_t a = 0;
    while (a < all.size()) {
        size_t e = all.find(L'\n', a);
        if (e == std::wstring::npos)
            e = all.size();
        std::wstring line = all.substr(a, e - a);
        if (line.size() >= 2 && line[1] == L'|')
            g_tasks.push_back({line[0] == L'1', line.substr(2)});
        a = e + 1;
    }
    g_tasksLoaded = true;
}

static void SaveTasks() {
    std::wstring all;
    for (auto& t : g_tasks) {
        all += t.done ? L"1|" : L"0|";
        all += t.text;
        all += L'\n';
    }
    if (all.size() > 8000)
        all.resize(8000);
    Wh_SetStringValue(L"todoItems", all.c_str());
}

// Small modal text box for typing a new task.
struct InputState {
    HWND edit = nullptr;
    bool done = false, ok = false;
    std::wstring text;
};

static LRESULT CALLBACK InputProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    auto* st = (InputState*)GetWindowLongPtrW(h, GWLP_USERDATA);
    switch (msg) {
        case WM_COMMAND:
            if (st && (LOWORD(wp) == IDOK || LOWORD(wp) == IDCANCEL)) {
                if (LOWORD(wp) == IDOK) {
                    int n = GetWindowTextLengthW(st->edit);
                    std::wstring t(n + 1, L'\0');
                    GetWindowTextW(st->edit, &t[0], n + 1);
                    t.resize(n);
                    st->text = t;
                    st->ok = true;
                }
                st->done = true;
                return 0;
            }
            break;
        case WM_CLOSE:
            if (st)
                st->done = true;
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE && st)  // clicked elsewhere: cancel
                st->done = true;
            break;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static std::wstring InputBox(const wchar_t* title, const wchar_t* prompt) {
    static bool reg = false;
    if (!reg) {
        WNDCLASSEXW wc;
        ZeroMemory(&wc, sizeof(wc));
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = InputProc;
        wc.hInstance = g_hInst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wc.lpszClassName = L"WH_GlassInput";
        RegisterClassExW(&wc);
        reg = true;
    }
    POINT pt;
    GetCursorPos(&pt);
    UINT dpi = 96;
    UINT dy;
    GetDpiForMonitor(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), MDT_EFFECTIVE_DPI, &dpi, &dy);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    InputState st;
    HWND h = CreateWindowExW(WS_EX_TOPMOST | WS_EX_DLGMODALFRAME, L"WH_GlassInput", title,
                             WS_POPUP | WS_CAPTION | WS_SYSMENU, pt.x - S(170), pt.y - S(40),
                             S(340), S(140), nullptr, nullptr, g_hInst, nullptr);
    if (!h)
        return L"";
    SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)&st);
    HFONT font = CreateFontW(-S(14), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                             CLEARTYPE_QUALITY, 0, L"Segoe UI");
    HWND lbl = CreateWindowExW(0, L"STATIC", prompt, WS_CHILD | WS_VISIBLE, S(14), S(10), S(300),
                               S(20), h, nullptr, g_hInst, nullptr);
    st.edit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                              WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, S(14), S(34),
                              S(296), S(26), h, nullptr, g_hInst, nullptr);
    HWND ok = CreateWindowExW(0, L"BUTTON", L"Add", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                              S(140), S(70), S(80), S(28), h, (HMENU)IDOK, g_hInst, nullptr);
    HWND cancel = CreateWindowExW(0, L"BUTTON", L"Cancel", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                                  S(230), S(70), S(80), S(28), h, (HMENU)IDCANCEL, g_hInst, nullptr);
    for (HWND c : {lbl, st.edit, ok, cancel})
        SendMessageW(c, WM_SETFONT, (WPARAM)font, TRUE);
    SendMessageW(st.edit, EM_SETLIMITTEXT, 200, 0);
    ShowWindow(h, SW_SHOW);
    SetForegroundWindow(h);
    SetFocus(st.edit);
    MSG msg;
    while (!st.done && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
            st.done = true;
            break;
        }
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_RETURN) {
            SendMessageW(h, WM_COMMAND, IDOK, 0);
            continue;
        }
        if (!IsDialogMessageW(h, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (msg.message == WM_QUIT)
        PostQuitMessage((int)msg.wParam);  // keep the thread's quit request
    SetWindowLongPtrW(h, GWLP_USERDATA, 0);
    DestroyWindow(h);
    DeleteObject(font);
    if (!st.ok)
        return L"";
    // trim
    std::wstring t = st.text;
    while (!t.empty() && iswspace(t.back())) t.pop_back();
    size_t f = 0;
    while (f < t.size() && iswspace(t[f])) f++;
    return t.substr(f);
}

static void AddTaskInteractive(Widget* w) {
    std::wstring t = InputBox(L"New task", L"What do you need to do?");
    if (t.empty())
        return;
    if (!g_tasksLoaded)
        LoadTasks();
    g_tasks.push_back({false, t});
    SaveTasks();
    Invalidate(w);
}

static void DrawTodoList(Graphics& g, Widget* w, const Palette& P) {
    if (!g_tasksLoaded)
        LoadTasks();
    float W = w->wDip, H = w->hDip;
    auto fHead = FontSemibold(17);
    auto fItem = FontRegular(14);
    auto fDone = FontRegular(14, FontStyleStrikeout);
    auto fSmall = FontRegular(12);
    auto ic = FontIcon(13);
    auto icSm = FontIcon(9);
    int done = 0;
    for (auto& t : g_tasks)
        done += t.done;
    PaintText(g, L"To-do", fHead.get(), P.text, RectF(18, 12, 120, 28));
    if (!g_tasks.empty()) {
        wchar_t c[32];
        wsprintfW(c, L"%d of %d done", done, (int)g_tasks.size());
        float tw = MeasureW(g, L"To-do", fHead.get());
        PaintText(g, c, fSmall.get(), P.textDim, RectF(18 + tw + 8, 14, W - tw - 80, 26));
        // progress bar under the header
        RectF bar(18, 46, W - 36, 3);
        FillRound(g, bar, 1.5f, P.track);
        if (done)
            FillRound(g, RectF(bar.X, bar.Y, Maxf(3, bar.Width * done / g_tasks.size()), 3),
                      1.5f, A(P.text, 220));
    }
    // + button
    RectF add(W - 42, 10, 28, 28);
    SolidBrush ab(w->hover == HIT_TODO_ADD ? P.controlHover : P.control);
    g.FillEllipse(&ab, add);
    PaintText(g, Glyph(0xE710), ic.get(), P.text, add, StringAlignmentCenter, StringAlignmentCenter);

    if (g_tasks.empty()) {
        auto big = FontIcon(30);
        PaintText(g, Glyph(0xE9D5), big.get(), P.textFaint, RectF(0, H / 2 - 50, W, 40),
                  StringAlignmentCenter);
        PaintText(g, L"No tasks yet. Tap + to add one.", fSmall.get(), P.textDim,
                  RectF(0, H / 2 - 6, W, 24), StringAlignmentCenter);
        return;
    }
    int rows = TaskRows(w);
    int shown = (int)g_tasks.size() > rows ? rows - 1 : (int)g_tasks.size();
    for (int i = 0; i < shown; i++) {
        const Task& t = g_tasks[i];
        float y = kTaskTop + i * kTaskRowH;
        if (w->hover == HIT_TASK + i)
            FillRound(g, RectF(10, y + 1, W - 20, kTaskRowH - 2), 7, P.control);
        RectF box(20, y + (kTaskRowH - 15) / 2, 15, 15);
        if (t.done) {
            SolidBrush fb(A(P.text, 210));
            g.FillEllipse(&fb, box);
            PaintText(g, Glyph(0xE73E), icSm.get(), P.onActive, box, StringAlignmentCenter,
                      StringAlignmentCenter);
        } else {
            Pen pb(A(P.text, 150), 1.3f);
            g.DrawEllipse(&pb, box);
        }
        PaintText(g, t.text, t.done ? fDone.get() : fItem.get(), t.done ? P.textFaint : P.text,
                  RectF(44, y, W - 58, kTaskRowH));
    }
    if ((int)g_tasks.size() > shown) {
        wchar_t more[48];
        wsprintfW(more, L"+%d more  \x00B7  right-click > Clear completed",
                  (int)g_tasks.size() - shown);
        PaintText(g, more, fSmall.get(), P.textFaint,
                  RectF(44, kTaskTop + shown * kTaskRowH, W - 58, kTaskRowH));
    }
}

static void DrawPower(Graphics& g, Widget* w, const Palette& P) {
    float W = w->wDip, cx = W / 2, cy = w->hDip / 2;
    bool hot = w->hover == HIT_POWER;
    const std::wstring& pc = g_s.powerColor;
    Color c = (pc.empty() || pc == L"auto") ? A(P.text, 255)
            : pc == L"action"               ? PowerColor(g_s.powerAction)
                                            : ParseColor(pc, A(P.text, 255));
    // Plain frosted glass behind the icon; only a faint lift on hover.
    if (hot) {
        SolidBrush lift(g_dark ? Color(22, 255, 255, 255) : Color(40, 255, 255, 255));
        g.FillEllipse(&lift, 0.f, 0.f, W, W);
    }
    // symbol
    float sr = W * 0.2f;
    if (g_s.powerAction == 4) {  // lock: padlock
        RectF body(cx - sr * 0.85f, cy - sr * 0.1f, sr * 1.7f, sr * 1.25f);
        FillRound(g, body, 3, A(c, 255));
        Pen shackle(A(c, 255), 2.6f);
        g.DrawArc(&shackle, RectF(cx - sr * 0.55f, cy - sr * 0.95f, sr * 1.1f, sr * 1.3f),
                  180, 180);
        g.DrawLine(&shackle, cx - sr * 0.55f, cy - sr * 0.3f, cx - sr * 0.55f, cy - sr * 0.1f);
        g.DrawLine(&shackle, cx + sr * 0.55f, cy - sr * 0.3f, cx + sr * 0.55f, cy - sr * 0.1f);
    } else {
        Pen sym(A(c, 255), 3.f);
        sym.SetStartCap(LineCapRound);
        sym.SetEndCap(LineCapRound);
        g.DrawArc(&sym, RectF(cx - sr, cy - sr + 1, 2 * sr, 2 * sr), -60, 300);
        g.DrawLine(&sym, cx, cy - sr * 1.25f + 1, cx, cy - sr * 0.1f + 1);
    }
}

static void DrawTopApps(Graphics& g, Widget* w, const Palette& P) {
    float W = w->wDip;
    auto fHdr = FontSemibold(10.5f);
    auto fName = FontRegular(12.5f);
    auto fVal = FontSemibold(12);
    auto fLetter = FontSemibold(10);
    Color accent = g_dark ? Color(255, 120, 200, 255) : Color(255, 0, 122, 255);
    PaintText(g, L"TOP APPS \x00B7 TODAY", fHdr.get(), P.textDim, RectF(16, 10, W - 32, 16));
    if (g_apps.empty()) {
        PaintText(g, g_usageOk ? L"No data yet" : L"Waiting for Windows data usage...",
                  fName.get(), P.textDim, RectF(0, 30, W, 110), StringAlignmentCenter);
        return;
    }
    ULONG64 top = g_apps[0].bytes ? g_apps[0].bytes : 1;
    static const Color kTints[] = {Color(255, 10, 132, 255), Color(255, 94, 92, 230),
                                   Color(255, 48, 176, 199), Color(255, 255, 159, 10),
                                   Color(255, 255, 55, 95)};
    float rowH = 22.5f, y0 = 31;
    float barX = W * 0.52f, valW = 58, barW = W - barX - valW - 18;
    for (size_t i = 0; i < g_apps.size() && i < 5; i++) {
        const AppUsage& a = g_apps[i];
        float y = y0 + i * rowH;
        RectF iconR(16, y + 2.5f, 17, 17);
        if (Bitmap* ic = AppIcon(a.path)) {
            g.DrawImage(ic, iconR);
        } else {  // letter badge for Store apps / missing icons
            FillRound(g, iconR, 5, kTints[i % 5]);
            std::wstring l(1, a.name.empty() ? L'?' : a.name[0]);
            PaintText(g, l, fLetter.get(), Color(255, 255, 255, 255), iconR,
                      StringAlignmentCenter, StringAlignmentCenter);
        }
        PaintText(g, a.name, fName.get(), P.text, RectF(40, y, barX - 48, rowH));
        RectF track(barX, y + rowH / 2 - 2.5f, barW, 5);
        FillRound(g, track, 2.5f, P.track);
        float f = Clampf((float)a.bytes / (float)top, 0.03f, 1.f);
        FillRound(g, RectF(track.X, track.Y, Maxf(5, track.Width * f), track.Height), 2.5f,
                  A(accent, (BYTE)(255 - i * 30)));
        PaintText(g, FormatBytes(a.bytes), fVal.get(), P.textDim,
                  RectF(W - valW - 14, y, valW, rowH), StringAlignmentFar);
    }
}

// ---------------------------------------------------------------------------
// Composition: shadow + glass + content + rim + label  ->  one ARGB bitmap
// ---------------------------------------------------------------------------

// Draws a widget into g. World coordinates: card origin at (0,0), DIP units.
// cardScreen is the card's rectangle on screen (device pixels).
static void ComposeWidget(Graphics& g, Widget* w, const RECT& cardScreen) {
    if (w->kind == WK_TEXTCLOCK) {
        DrawTextClock(g, w);
        return;
    }
    Palette P = MakePalette(g_dark);
    float W = w->wDip, H = w->hDip, s = w->scale;
    float rad = w->kind == WK_POWER ? Minf(W, H) / 2 : Minf((float)g_s.radius, Minf(W, H) / 2);
    RectF r(0, 0, W, H);

    // Soft drop shadow (stacked feathered rounded rects)
    if (g_s.shadow) {
        const int N = 14;
        for (int i = N; i >= 1; i--) {
            float e = i * 1.5f;
            float a = (g_dark ? 7.5f : 5.0f) * (1.f - (float)i / (N + 1));
            FillRound(g, RectF(-e, -e + 5, W + 2 * e, H + 2 * e), rad + e,
                      Color((BYTE)(a + 0.5f), 0, 0, 0));
        }
        FillRound(g, RectF(-0.5f, 0.5f, W + 1, H + 1), rad + 0.5f, Color(40, 0, 0, 0));
    }

    GraphicsPath path;
    AddRoundRect(path, r, rad);

    // Glass body
    int cw = cardScreen.right - cardScreen.left, ch = cardScreen.bottom - cardScreen.top;
    std::unique_ptr<Bitmap> bg;
    if (g_s.glass != GL_SOLID)
        bg = MakeBackdrop(cardScreen, cw, ch);
    if (!bg && cw > 0 && ch > 0) {  // solid glass: flat tint
        bg = std::make_unique<Bitmap>(cw, ch, PixelFormat32bppPARGB);
        Graphics bgG(bg.get());
        bgG.Clear(A(P.tint, 255));
    }
    if (bg) {
        ToneGlass(bg.get(), P);
        TextureBrush tb(bg.get(), WrapModeClamp);
        tb.ScaleTransform(1.f / s, 1.f / s);
        g.FillPath(&tb, &path);
    }
    if (w->kind == WK_BATTERY && g_alarm) {  // pulsing alert tint
        BYTE a = (g_tickCount & 1) ? 70 : 30;
        SolidBrush alert(g_alarm == 1 ? Color(a, 52, 199, 89) : Color(a, 255, 69, 58));
        g.FillPath(&alert, &path);
    }
    if (w->kind == WK_MOON) {
        SolidBrush night(Color(g_dark ? 120 : 200, 6, 6, 10));
        g.FillPath(&night, &path);
    }

    // Content
    switch (w->kind) {
        case WK_SWITCHES: DrawSwitches(g, w, P); break;
        case WK_BATTERY: DrawBattery(g, w, P); break;
        case WK_CALENDAR: DrawCalendar(g, w, P); break;
        case WK_SUN: {
            GraphicsState st = g.Save();
            g.SetClip(&path, CombineModeIntersect);
            DrawSun(g, w, P);
            g.Restore(st);
            break;
        }
        case WK_MOON: DrawMoon(g, w); break;
        case WK_CLOCK: DrawClock(g, w, P); break;
        case WK_SYSTEM: DrawSystem(g, w, P); break;
        case WK_STORAGE: DrawStorage(g, w, P); break;
        case WK_NETWORK: DrawNetwork(g, w, P); break;
        case WK_TOPAPPS: DrawTopApps(g, w, P); break;
        case WK_POWER: DrawPower(g, w, P); break;
        case WK_TODOLIST: DrawTodoList(g, w, P); break;
        case WK_MUSIC: DrawMusic(g, w, P); break;
        case WK_PLAYBACK: {
            GraphicsState st = g.Save();
            g.SetClip(&path, CombineModeIntersect);
            DrawPlayback(g, w, P);
            g.Restore(st);
            break;
        }
    }

    // Rim: dark hairline outside, light glass edge inside
    float px = 1.f / s;
    {
        Pen outer(Color(g_dark ? 70 : 35, 0, 0, 0), px);
        GraphicsPath op;
        AddRoundRect(op, RectF(-px * 0.5f, -px * 0.5f, W + px, H + px), rad + px * 0.5f);
        g.DrawPath(&outer, &op);
        LinearGradientBrush rb(PointF(-2, -2), PointF(W * 0.35f + 2, H + 2), P.rimTop,
                               P.rimBottom);
        rb.SetWrapMode(WrapModeTileFlipXY);
        Pen inner(&rb, px * 1.2f);
        GraphicsPath ip;
        AddRoundRect(ip, RectF(px * 0.6f, px * 0.6f, W - px * 1.2f, H - px * 1.2f),
                     Maxf(0, rad - px * 0.6f));
        g.DrawPath(&inner, &ip);
    }

    // Label
    if (g_s.showLabels && !w->labelText.empty()) {
        auto f = MakeFont({L"Segoe UI"}, 13.f);
        float M = ShadowMarginDip();
        RectF lr(-M, H + 5, W + 2 * M, 20);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);
        for (int i = 0; i < 4; i++) {
            static const float off[4][2] = {{0, 1.2f}, {0.8f, 0.8f}, {-0.8f, 0.8f}, {0, 0}};
            RectF sr = lr;
            sr.X += off[i][0];
            sr.Y += off[i][1];
            PaintText(g, w->labelText, f.get(), Color(i == 3 ? 60 : 70, 0, 0, 0), sr,
                      StringAlignmentCenter);
        }
        PaintText(g, w->labelText, f.get(), Color(250, 255, 255, 255), lr,
                  StringAlignmentCenter);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    }
}

static void WindowExtent(Widget* w, int& mpx, int& winW, int& winH) {
    float s = w->scale;
    mpx = (int)lroundf(ShadowMarginDip() * s);
    winW = (int)lroundf(w->wDip * s) + 2 * mpx;
    winH = (int)lroundf(w->hDip * s) + mpx + (int)lroundf(BottomMarginDip() * s);
}

static const DWORD kKeyPixel = 0x00010001;  // RGB(1,0,1): see-through colour key
static const COLORREF kKeyColor = RGB(1, 0, 1);

// Turns a premultiplied ARGB frame into an opaque one: partially transparent
// pixels (shadow, soft edges, label) are blended over the wallpaper behind the
// window, fully transparent ones become the colour key.
static void BlendOverWallpaper(POINT dst, int W, int H, DWORD* px) {
    std::vector<DWORD> bg((size_t)W * H, 0);
    MonWall* mw = nullptr;
    POINT c{dst.x + W / 2, dst.y + H / 2};
    for (auto& m : g_walls)
        if (!mw || PtInRect(&m.rc, c))
            mw = &m;
    if (mw && (mw->sharp || mw->img)) {
        Bitmap tmp(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)bg.data());
        Graphics g(&tmp);
        ImageAttributes ia;
        ia.SetWrapMode(WrapModeTileFlipXY);
        if (mw->sharp) {
            g.SetInterpolationMode(InterpolationModeNearestNeighbor);
            g.DrawImage(mw->sharp.get(), RectF(0, 0, (REAL)W, (REAL)H),
                        (REAL)(dst.x - mw->rc.left), (REAL)(dst.y - mw->rc.top), (REAL)W,
                        (REAL)H, UnitPixel, &ia);
        } else {
            g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
            float f = mw->factor;
            g.DrawImage(mw->img.get(), RectF(0, 0, (REAL)W, (REAL)H),
                        (dst.x - mw->rc.left) / f, (dst.y - mw->rc.top) / f, W / f, H / f,
                        UnitPixel, &ia);
        }
    }
    for (size_t i = 0; i < bg.size(); i++) {
        DWORD s = px[i];
        unsigned a = s >> 24;
        if (a == 0) {
            px[i] = kKeyPixel;
            continue;
        }
        DWORD b = bg[i];
        unsigned inv = 255 - a;
        unsigned r = ((s >> 16) & 255) + (((b >> 16) & 255) * inv + 127) / 255;
        unsigned g = ((s >> 8) & 255) + (((b >> 8) & 255) * inv + 127) / 255;
        unsigned bl = (s & 255) + ((b & 255) * inv + 127) / 255;
        if (r > 255) r = 255;
        if (g > 255) g = 255;
        if (bl > 255) bl = 255;
        DWORD o = (r << 16) | (g << 8) | bl;
        if (o == kKeyPixel)
            o = 0x00010101;  // never collide with the key
        px[i] = o;
    }
}

static void RenderWidget(Widget* w) {
    w->renderPending = false;
    if (!w->hwnd)
        return;
    w->scale = ScaleAt(w->cardPos);
    int mpx, W, H;
    WindowExtent(w, mpx, W, H);
    RECT card{w->cardPos.x, w->cardPos.y, w->cardPos.x + (int)lroundf(w->wDip * w->scale),
              w->cardPos.y + (int)lroundf(w->hDip * w->scale)};

    HDC screen = GetDC(nullptr);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bmp) {
        HDC mem = CreateCompatibleDC(screen);
        HGDIOBJ old = SelectObject(mem, bmp);
        ZeroMemory(bits, (size_t)W * H * 4);
        {
            Bitmap surf(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)bits);
            Graphics g(&surf);
            SetupGraphics(g);
            g.ScaleTransform(w->scale, w->scale);
            g.TranslateTransform(mpx / w->scale, mpx / w->scale);
            ComposeWidget(g, w, card);
        }
        POINT dst{w->cardPos.x - mpx, w->cardPos.y - mpx};
        SIZE sz{W, H};
        POINT src{0, 0};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        if (w->parent) {
            // Windows 11 24H2 only displays classic layered children of the desktop,
            // so blend the widget over a pixel-exact copy of the wallpaper and mark
            // fully transparent pixels with the colour key (they show the desktop).
            SelectObject(mem, old);
            BlendOverWallpaper(dst, W, H, (DWORD*)bits);
            POINT cp = dst;
            MapWindowPoints(HWND_DESKTOP, w->parent, &cp, 1);
            if (cp.x != w->lastPos.x || cp.y != w->lastPos.y || W != w->lastSize.cx ||
                H != w->lastSize.cy) {
                SetWindowPos(w->hwnd, nullptr, cp.x, cp.y, W, H,
                             SWP_NOZORDER | SWP_NOACTIVATE);
                w->lastPos = cp;
                w->lastSize = sz;
            }
            if (w->frame)
                DeleteObject(w->frame);
            w->frame = bmp;
            bmp = nullptr;  // owned by the widget now
            InvalidateRect(w->hwnd, nullptr, FALSE);
            DeleteDC(mem);
            ReleaseDC(nullptr, screen);
            return;
        } else {
            UpdateLayeredWindow(w->hwnd, screen, &dst, &sz, mem, &src, 0, &bf, ULW_ALPHA);
        }
        SelectObject(mem, old);
        DeleteDC(mem);
        DeleteObject(bmp);
    }
    ReleaseDC(nullptr, screen);
}

static void Invalidate(Widget* w) {
    if (w && w->hwnd && !w->renderPending) {
        w->renderPending = true;
        PostMessageW(w->hwnd, WM_APP_RENDER, 0, 0);
    }
}
static Widget* FindKind(int k) {
    for (auto& w : g_widgets)
        if (w->kind == k)
            return w.get();
    return nullptr;
}
static void InvalidateKind(int k) { Invalidate(FindKind(k)); }
static void InvalidateAll() {
    for (auto& w : g_widgets)
        Invalidate(w.get());
}

static void RefreshLabels() {
    for (auto& w : g_widgets) {
        std::wstring nl = ComputeLabel(w.get());
        if (nl != w->labelText) {
            w->labelText = nl;
            Invalidate(w.get());
        }
    }
}

// ---------------------------------------------------------------------------
// Z-order: sit just above the desktop, pop up on Win+D
// ---------------------------------------------------------------------------

static bool IsOurWindow(HWND h) {
    wchar_t c[64] = {0};
    GetClassNameW(h, c, 64);
    return !lstrcmpW(c, kCardClass);
}
static bool IsDesktopClass(HWND h) {
    wchar_t c[64] = {0};
    GetClassNameW(h, c, 64);
    return !lstrcmpW(c, L"Progman") || !lstrcmpW(c, L"WorkerW");
}

static BOOL CALLBACK FindWorkerProc(HWND h, LPARAM lp) {
    wchar_t c[32] = {0};
    GetClassNameW(h, c, 32);
    if (!lstrcmpW(c, L"WorkerW") &&
        FindWindowExW(h, nullptr, L"SHELLDLL_DefView", nullptr)) {
        *(HWND*)lp = h;
        return FALSE;
    }
    return TRUE;
}

static HWND DesktopTop() {
    HWND p = FindWindowW(L"Progman", nullptr);
    if (p && FindWindowExW(p, nullptr, L"SHELLDLL_DefView", nullptr))
        return p;
    HWND found = nullptr;
    EnumWindows(FindWorkerProc, (LPARAM)&found);
    return found ? found : p;
}

static void AdjustZ(HWND hwnd, WINDOWPOS* wp) {
    if (g_s.zorder != Z_DESKTOP || g_showDesktop || (wp->flags & SWP_NOZORDER) ||
        (GetWindowLongW(hwnd, GWL_STYLE) & WS_CHILD))
        return;
    HWND desk = DesktopTop();
    if (!desk)
        return;
    HWND prev = GetWindow(desk, GW_HWNDPREV);
    if (prev == hwnd) {
        wp->flags |= SWP_NOZORDER;
        return;
    }
    wp->hwndInsertAfter = prev ? prev : HWND_TOP;
}

static void EvaluateDesktop() {
    if (g_s.zorder != Z_DESKTOP || g_widgets.empty())
        return;
    for (auto& w : g_widgets)
        if (w->parent)
            return;  // pinned to the desktop: Win+D shows them automatically
    HWND desk = DesktopTop();
    if (!desk)
        return;
    bool showDesk = false;
    for (HWND h = GetTopWindow(nullptr); h; h = GetWindow(h, GW_HWNDNEXT)) {
        if (h == desk || (IsWindowVisible(h) && IsDesktopClass(h))) {
            showDesk = true;
            break;
        }
        if (!IsWindowVisible(h) || IsIconic(h) || IsOurWindow(h))
            continue;
        LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
        if ((ex & WS_EX_TOPMOST) || (ex & WS_EX_TOOLWINDOW))
            continue;
        DWORD cloaked = 0;
        DwmGetWindowAttribute(h, kDwmCloaked, &cloaked, sizeof(cloaked));
        if (cloaked)
            continue;
        RECT r;
        GetWindowRect(h, &r);
        if (r.right - r.left <= 1 || r.bottom - r.top <= 1)
            continue;
        break;
    }
    if (showDesk != g_showDesktop) {
        g_showDesktop = showDesk;
        for (auto& w : g_widgets)
            SetWindowPos(w->hwnd, showDesk ? HWND_TOP : HWND_BOTTOM, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

static void CALLBACK ForegroundProc(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    HWND c = g_ctrl;
    if (c)
        SetTimer(c, TIMER_ZORDER, 150, nullptr);
}

// ---------------------------------------------------------------------------
// Interaction
// ---------------------------------------------------------------------------

static void OpenUri(const wchar_t* uri) {
    ShellExecuteW(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL);
}

static void SetVolumeFromY(Widget* w, float y) {
    SetVolume((126.f - y) / 108.f);
    ReadAudio();
    RenderWidget(w);
}

// ---------------------------------------------------------------------------
// Battery alarm
// ---------------------------------------------------------------------------

static std::wstring AlarmSoundPath() {
    std::wstring picked = StoredStr(L"alarmSoundFile");
    if (!picked.empty() && GetFileAttributesW(picked.c_str()) != INVALID_FILE_ATTRIBUTES)
        return picked;
    if (g_s.alarmSound == L"custom" && !g_s.alarmCustom.empty()) {
        std::wstring c = g_s.alarmCustom;
        if (c.size() > 1 && c.front() == L'"' && c.back() == L'"')
            c = c.substr(1, c.size() - 2);
        if (GetFileAttributesW(c.c_str()) != INVALID_FILE_ATTRIBUTES)
            return c;
    }
    const wchar_t* file = L"Alarm01.wav";
    const std::wstring& n = g_s.alarmSound;
    if (n == L"alarm2") file = L"Alarm02.wav";
    else if (n == L"alarm3") file = L"Alarm03.wav";
    else if (n == L"alarm4") file = L"Alarm04.wav";
    else if (n == L"alarm5") file = L"Alarm05.wav";
    else if (n == L"ring1") file = L"Ring01.wav";
    else if (n == L"ring2") file = L"Ring02.wav";
    else if (n == L"ring3") file = L"Ring03.wav";
    wchar_t win[MAX_PATH];
    GetWindowsDirectoryW(win, MAX_PATH);
    return std::wstring(win) + L"\\Media\\" + file;
}

static void StopSound() {
    if (g_soundOpen) {
        mciSendStringW(L"stop gdwAlarm", nullptr, 0, nullptr);
        mciSendStringW(L"close gdwAlarm", nullptr, 0, nullptr);
        g_soundOpen = false;
    }
    PlaySoundW(nullptr, nullptr, 0);
}

// Loops the alarm sound until StopSound().
static void StartSound() {
    StopSound();
    std::wstring path = AlarmSoundPath();
    if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) {
        std::wstring cmd = L"open \"" + path + L"\" type mpegvideo alias gdwAlarm";
        if (mciSendStringW(cmd.c_str(), nullptr, 0, nullptr) == 0) {
            g_soundOpen = true;
            wchar_t v[64];
            wsprintfW(v, L"setaudio gdwAlarm volume to %d", g_s.alarmVolume * 10);
            mciSendStringW(v, nullptr, 0, nullptr);
            if (mciSendStringW(L"play gdwAlarm repeat", nullptr, 0, nullptr) == 0)
                return;
            StopSound();
        }
    }
    PlaySoundW(L"SystemExclamation", nullptr, SND_ALIAS | SND_ASYNC | SND_LOOP);
}

struct AlarmBoxArgs {
    std::wstring msg;
    int gen;
};

static DWORD WINAPI AlarmBoxThread(LPVOID p) {
    AlarmBoxArgs* a = (AlarmBoxArgs*)p;
    MessageBoxW(nullptr, a->msg.c_str(), kAlarmTitle,
                MB_OK | MB_ICONINFORMATION | MB_TOPMOST | MB_SETFOREGROUND);
    HWND c = g_ctrl;
    if (c)
        PostMessageW(c, WM_APP_ALARMOFF, (WPARAM)a->gen, 0);
    delete a;
    return 0;
}

static void CloseAlarmBox() {
    for (int i = 0; i < 5; i++) {
        HWND h = FindWindowW(L"#32770", kAlarmTitle);
        if (!h)
            break;
        PostMessageW(h, WM_CLOSE, 0, 0);
        Sleep(20);
    }
    if (g_alarmBoxThread) {
        WaitForSingleObject(g_alarmBoxThread, 2000);
        CloseHandle(g_alarmBoxThread);
        g_alarmBoxThread = nullptr;
    }
}

static void StartAlarm(int kind) {
    CloseAlarmBox();
    g_alarm = kind;
    g_alarmGen++;
    if (kind == 1)
        g_armFull = false;  // don't ring again until unplugged / level drops
    else
        g_armLow = false;   // don't ring again until plugged in / level rises
    g_soundTest = false;
    StartSound();
    if (g_s.alarmPopup) {
        wchar_t buf[256];
        if (kind == 1)
            wsprintfW(buf, L"Battery is charged to %d%%.\n\nUnplug the charger.\n\n"
                           L"(The alarm stops when you unplug or press OK.)", g_batt.pct);
        else
            wsprintfW(buf, L"Battery is low: %d%%.\n\nPlug in the charger.\n\n"
                           L"(The alarm stops when you plug in or press OK.)", g_batt.pct);
        g_alarmBoxThread = CreateThread(nullptr, 0, AlarmBoxThread,
                                        new AlarmBoxArgs{buf, g_alarmGen}, 0, nullptr);
    }
    Wh_Log(L"Battery alarm %d at %d%%", kind, g_batt.pct);
    RefreshLabels();
    InvalidateKind(WK_BATTERY);
}

static void StopAlarm() {
    if (!g_alarm)
        return;
    g_alarm = 0;
    StopSound();
    CloseAlarmBox();
    RefreshLabels();
    InvalidateKind(WK_BATTERY);
}

static void CheckAlarm() {
    if (!g_s.alarmOn || !g_batt.present) {
        StopAlarm();
        return;
    }
    int pct = g_batt.pct;
    bool ac = g_batt.ac;
    if (!ac || pct < g_s.alarmFull - 2)
        g_armFull = true;
    if (ac || pct > g_s.alarmLow + 2)
        g_armLow = true;
    if ((g_alarm == 1 && !ac) || (g_alarm == 2 && ac))
        StopAlarm();  // the user did what the alarm asked
    if (!g_alarm) {
        if (ac && pct >= g_s.alarmFull && g_armFull)
            StartAlarm(1);
        else if (!ac && pct <= g_s.alarmLow && g_armLow)
            StartAlarm(2);
    }
    if (g_alarm)
        InvalidateKind(WK_BATTERY);  // keep the alert pulsing
}

static void TestAlarmSound() {
    if (g_alarm)
        return;
    StartSound();
    g_soundTest = true;
    HWND c = g_ctrl;
    if (c)
        SetTimer(c, TIMER_SOUNDTEST, 6000, nullptr);
}

static void PickAlarmSound(Widget* w) {
    wchar_t file[MAX_PATH] = L"";
    OPENFILENAMEW ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = w->hwnd;
    ofn.lpstrFilter = L"Sounds (*.wav; *.mp3; *.wma; *.m4a)\0*.wav;*.mp3;*.wma;*.m4a\0"
                      L"All files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = L"Choose the battery alarm sound";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&ofn))
        return;
    Wh_SetStringValue(L"alarmSoundFile", file);
    TestAlarmSound();
}

static bool EnableShutdownPrivilege() {
    HANDLE tok;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &tok))
        return false;
    TOKEN_PRIVILEGES tp{};
    tp.PrivilegeCount = 1;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    bool ok = LookupPrivilegeValueW(nullptr, SE_SHUTDOWN_NAME, &tp.Privileges[0].Luid) &&
              AdjustTokenPrivileges(tok, FALSE, &tp, 0, nullptr, nullptr) &&
              GetLastError() == ERROR_SUCCESS;
    CloseHandle(tok);
    return ok;
}

static void RunHidden(const wchar_t* args) {
    wchar_t sys[MAX_PATH];
    GetSystemDirectoryW(sys, MAX_PATH);
    std::wstring cmd = std::wstring(L"\"") + sys + L"\\shutdown.exe\" " + args;
    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr,
                       nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

static DWORD WINAPI SuspendThreadProc(LPVOID p) {
    BOOLEAN hibernate = p != nullptr;
    EnableShutdownPrivilege();
    if (!SetSuspendState(hibernate, FALSE, FALSE) && hibernate)
        MessageBoxW(nullptr,
                    L"Hibernate is turned off on this PC.\n\nTo turn it on, run this in an "
                    L"administrator terminal:\n\npowercfg /hibernate on",
                    L"Power button", MB_OK | MB_ICONWARNING | MB_SETFOREGROUND);
    return 0;
}

static void RunPowerAction(int action) {
    static const wchar_t* names[] = {L"shut down", L"restart", L"sleep", L"hibernate",
                                     L"lock", L"sign out", L"turn off the screen"};
    action = Clampi(action, 0, 6);
    if (g_s.powerConfirm) {
        std::wstring q = std::wstring(L"Do you want to ") + names[action] + L" now?";
        if (MessageBoxW(nullptr, q.c_str(), L"Power button",
                        MB_YESNO | MB_ICONQUESTION | MB_SETFOREGROUND | MB_TOPMOST) != IDYES)
            return;
    }
    Wh_Log(L"Power button: %s", names[action]);
    switch (action) {
        case 0: RunHidden(L"/s /t 0"); break;
        case 1: RunHidden(L"/r /t 0"); break;
        case 2: CloseHandle(CreateThread(nullptr, 0, SuspendThreadProc, nullptr, 0, nullptr)); break;
        case 3: CloseHandle(CreateThread(nullptr, 0, SuspendThreadProc, (LPVOID)1, 0, nullptr)); break;
        case 4: LockWorkStation(); break;
        case 5: ExitWindowsEx(EWX_LOGOFF, SHTDN_REASON_FLAG_PLANNED); break;
        case 6: PostMessageW(HWND_BROADCAST, WM_SYSCOMMAND, SC_MONITORPOWER, 2); break;
    }
}

static void DoAction(Widget* w, int id) {
    switch (id) {
        case HIT_POWER: RunPowerAction(g_s.powerAction); return;
        case HIT_PREV: MediaCommand(1); InvalidateKind(WK_MUSIC); InvalidateKind(WK_PLAYBACK); return;
        case HIT_PLAY: MediaCommand(2); InvalidateKind(WK_MUSIC); InvalidateKind(WK_PLAYBACK); return;
        case HIT_NEXT: MediaCommand(3); InvalidateKind(WK_MUSIC); InvalidateKind(WK_PLAYBACK); return;
        case HIT_TODO_ADD: AddTaskInteractive(w); return;
        case HIT_SPEAKER: OpenUri(L"ms-settings:sound"); return;
        case HIT_MUTE:
            ToggleMute();
            ReadAudio();
            Invalidate(w);
            return;
        case HIT_CALHDR:
            g_monthOffset = 0;
            RefreshLabels();
            Invalidate(w);
            return;
    }
    if (id >= HIT_TASK && id < HIT_TASK + kMaxTaskRows) {
        int i = id - HIT_TASK;
        if (!g_tasksLoaded)
            LoadTasks();
        if (i < (int)g_tasks.size()) {
            g_tasks[i].done = !g_tasks[i].done;
            SaveTasks();
            Invalidate(w);
        } else {
            AddTaskInteractive(w);  // click an empty row to add
        }
        return;
    }
    if (id >= HIT_TODO && id < HIT_TODO + kTodoRows) {
        g_todoDone ^= 1u << (id - HIT_TODO);
        Wh_SetIntValue(L"todoDone", (int)g_todoDone);
        Invalidate(w);
        return;
    }
    if (id == -1) {
        switch (w->kind) {
            case WK_BATTERY:
                if (g_alarm)
                    StopAlarm();
                else if (g_soundTest)
                    StopSound(), g_soundTest = false;
                else
                    OpenUri(L"ms-settings:batterysaver");
                break;
            case WK_STORAGE: OpenUri(L"ms-settings:storagesense"); break;
            case WK_NETWORK: OpenUri(L"ms-settings:network-status"); break;
            case WK_TOPAPPS: OpenUri(L"ms-settings:datausage"); break;
            case WK_SYSTEM: ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr,
                                          nullptr, SW_SHOWNORMAL); break;
            case WK_CLOCK:
            case WK_TEXTCLOCK: OpenUri(L"ms-settings:dateandtime"); break;
        }
    }
}

static void ShowMenu(Widget* w) {
    HMENU m = CreatePopupMenu();
    bool forced = g_s.lockSetting || g_s.autoArrange;
    AppendMenuW(m, MF_STRING | (IsLocked() ? MF_CHECKED : 0) | (forced ? MF_GRAYED : 0), 1,
                g_s.autoArrange ? L"Locked (auto-arrange is on)" : L"Lock widget positions");
    AppendMenuW(m, MF_STRING, 2, L"Auto-arrange now");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    if (w->kind == WK_SWITCHES)
        AppendMenuW(m, MF_STRING, 10, L"Sound settings");
    if (w->kind == WK_BATTERY)
        AppendMenuW(m, MF_STRING, 11, L"Power && battery settings");
    if (w->kind == WK_BATTERY) {
        if (g_alarm)
            AppendMenuW(m, MF_STRING, 30, L"Stop alarm");
        AppendMenuW(m, MF_STRING, 31, g_soundTest ? L"Stop test sound" : L"Test alarm sound");
        AppendMenuW(m, MF_STRING, 32, L"Choose alarm sound...");
        if (!StoredStr(L"alarmSoundFile").empty())
            AppendMenuW(m, MF_STRING, 33, L"Use alarm sound from settings");
    }
    if (w->kind == WK_CALENDAR || w->kind == WK_CLOCK)
        AppendMenuW(m, MF_STRING, 12, L"Date && time settings");
    if (w->kind == WK_CALENDAR)
        AppendMenuW(m, MF_STRING, 13, L"Go to today");
    if (w->kind == WK_SYSTEM)
        AppendMenuW(m, MF_STRING, 14, L"Open Task Manager");
    if (w->kind == WK_TODOLIST) {
        if (!g_tasksLoaded)
            LoadTasks();
        AppendMenuW(m, MF_STRING, 50, L"Add task...");
        if (g_menuTask >= 0 && g_menuTask < (int)g_tasks.size())
            AppendMenuW(m, MF_STRING, 51, L"Delete this task");
        AppendMenuW(m, MF_STRING, 52, L"Clear completed tasks");
        AppendMenuW(m, MF_STRING, 53, L"Delete all tasks");
    }
    if (w->kind == WK_MUSIC || w->kind == WK_PLAYBACK)
        AppendMenuW(m, MF_STRING, 54, L"Sound settings");
    if (w->kind == WK_POWER) {
        static const wchar_t* acts[] = {L"Shut down now", L"Restart now", L"Sleep now",
                                        L"Hibernate now", L"Lock now", L"Sign out now",
                                        L"Turn off the screen now"};
        for (int i = 0; i < 7; i++)
            AppendMenuW(m, MF_STRING, 40 + i, acts[i]);
    }
    if (w->kind == WK_TEXTCLOCK) {
        AppendMenuW(m, MF_STRING, 20, L"Choose weekday font...  (installs it)");
        AppendMenuW(m, MF_STRING, 21, L"Choose date / time font...  (installs it)");
        AppendMenuW(m, MF_STRING, 22, L"Use default fonts");
    }
    AppendMenuW(m, MF_STRING, 5, L"Refresh");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 3, L"Hide this widget");
    AppendMenuW(m, MF_STRING, 4, L"Show all hidden widgets");
    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(w->hwnd);
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY,
                             pt.x, pt.y, 0, w->hwnd, nullptr);
    PostMessageW(w->hwnd, WM_NULL, 0, 0);
    DestroyMenu(m);
    HWND ctrl = g_ctrl;
    wchar_t n[32];
    switch (cmd) {
        case 1:
            g_locked = !g_locked;
            Wh_SetIntValue(L"locked", g_locked ? 1 : 0);
            break;
        case 2:
            for (int k = 0; k < WK_COUNT; k++) {
                wsprintfW(n, L"card%dx", k);
                Wh_DeleteValue(n);
                wsprintfW(n, L"card%dy", k);
                Wh_DeleteValue(n);
            }
            if (ctrl) PostMessageW(ctrl, WM_APP_REBUILD, 0, 0);
            break;
        case 3:
            wsprintfW(n, L"hidden%d", w->kind);
            Wh_SetIntValue(n, 1);
            if (ctrl) PostMessageW(ctrl, WM_APP_REBUILD, 0, 0);
            break;
        case 4:
            for (int k = 0; k < WK_COUNT; k++) {
                wsprintfW(n, L"hidden%d", k);
                Wh_DeleteValue(n);
            }
            if (ctrl) PostMessageW(ctrl, WM_APP_REBUILD, 0, 0);
            break;
        case 5:
            if (ctrl) PostMessageW(ctrl, WM_APP_WALL, 1, 0);
            break;
        case 10: OpenUri(L"ms-settings:sound"); break;
        case 11: OpenUri(L"ms-settings:batterysaver"); break;
        case 30: StopAlarm(); break;
        case 31:
            if (g_soundTest) {
                StopSound();
                g_soundTest = false;
            } else {
                TestAlarmSound();
            }
            break;
        case 32: PickAlarmSound(w); break;
        case 50: AddTaskInteractive(w); break;
        case 51:
            if (g_menuTask >= 0 && g_menuTask < (int)g_tasks.size()) {
                g_tasks.erase(g_tasks.begin() + g_menuTask);
                SaveTasks();
                Invalidate(w);
            }
            break;
        case 52:
            g_tasks.erase(std::remove_if(g_tasks.begin(), g_tasks.end(),
                                         [](const Task& t) { return t.done; }),
                          g_tasks.end());
            SaveTasks();
            Invalidate(w);
            break;
        case 53:
            g_tasks.clear();
            SaveTasks();
            Invalidate(w);
            break;
        case 54: OpenUri(L"ms-settings:sound"); break;
        case 40: case 41: case 42: case 43: case 44: case 45: case 46:
            RunPowerAction(cmd - 40);
            break;
        case 33:
            Wh_DeleteValue(L"alarmSoundFile");
            TestAlarmSound();
            break;
        case 12: OpenUri(L"ms-settings:dateandtime"); break;
        case 13:
            g_monthOffset = 0;
            RefreshLabels();
            Invalidate(w);
            break;
        case 14: DoAction(w, -1); break;
        case 20: PickAndInstallFont(w, true); break;
        case 21: PickAndInstallFont(w, false); break;
        case 22:
            Wh_DeleteValue(L"tcDayFontFile");
            Wh_DeleteValue(L"tcSubFontFile");
            g_fontCache.clear();
            if (ctrl) PostMessageW(ctrl, WM_APP_REBUILD, 0, 0);
            break;
    }
}

static LRESULT CALLBACK CardProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto cs = (CREATESTRUCTW*)lp;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    Widget* w = (Widget*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    if (!w)
        return DefWindowProcW(hwnd, msg, wp, lp);

    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            if (w->frame) {
                HDC mem = CreateCompatibleDC(dc);
                HGDIOBJ old = SelectObject(mem, w->frame);
                BitBlt(dc, 0, 0, w->lastSize.cx, w->lastSize.cy, mem, 0, 0, SRCCOPY);
                SelectObject(mem, old);
                DeleteDC(mem);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_APP_RENDER:
            if (w->renderPending)
                RenderWidget(w);
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_WINDOWPOSCHANGING:
            AdjustZ(hwnd, (WINDOWPOS*)lp);
            break;
        case WM_DPICHANGED:
            Invalidate(w);  // scale is recomputed from the card position
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                bool clickable = w->hover >= 0 ||
                                 (w->hover == -1 && w->kind != WK_SWITCHES &&
                                  w->kind != WK_CALENDAR && w->kind != WK_SUN &&
                                  w->kind != WK_MOON);
                SetCursor(LoadCursorW(nullptr, w->dragging ? IDC_SIZEALL
                                               : clickable ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;
        case WM_MOUSEMOVE: {
            if (!w->tracking) {
                TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&t);
                w->tracking = true;
            }
            PointF p = CardPoint(w, lp);
            if (w->sliding) {
                SetVolumeFromY(w, p.Y);
                return 0;
            }
            if (w->mouseDown && !IsLocked()) {
                POINT c;
                GetCursorPos(&c);
                if (!w->dragging && (abs(c.x - w->downScreen.x) > 4 ||
                                     abs(c.y - w->downScreen.y) > 4))
                    w->dragging = true;
                if (w->dragging) {
                    int x = c.x - w->dragOff.x, y = c.y - w->dragOff.y;
                    if (g_s.snap) {
                        int gs = (int)lroundf(10 * w->scale);
                        if (gs < 1) gs = 1;
                        x = (int)lround((double)x / gs) * gs;
                        y = (int)lround((double)y / gs) * gs;
                    }
                    if (x != w->cardPos.x || y != w->cardPos.y) {
                        w->cardPos = {x, y};
                        RenderWidget(w);  // re-samples the glass at the new spot
                    }
                }
                return 0;
            }
            int h = HitTest(w, p);
            if (h != w->hover) {
                w->hover = h;
                Invalidate(w);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            w->tracking = false;
            if (w->hover != -1) {
                w->hover = -1;
                Invalidate(w);
            }
            return 0;
        case WM_LBUTTONDOWN: {
            PointF p = CardPoint(w, lp);
            int h = HitTest(w, p);
            if (h == HIT_OUTSIDE)
                return 0;
            SetCapture(hwnd);
            w->mouseDown = true;
            w->dragging = false;
            GetCursorPos(&w->downScreen);
            w->dragOff = {w->downScreen.x - w->cardPos.x, w->downScreen.y - w->cardPos.y};
            w->pressed = h;
            if (w->kind == WK_SWITCHES && h == HIT_SLIDER) {
                w->sliding = true;
                SetVolumeFromY(w, p.Y);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            PointF p = CardPoint(w, lp);
            bool wasDrag = w->dragging, wasSlide = w->sliding, wasDown = w->mouseDown;
            int pressed = w->pressed;
            w->mouseDown = w->dragging = w->sliding = false;
            w->pressed = -1;
            ReleaseCapture();
            if (wasDrag) {
                SavePos(w);
                return 0;
            }
            if (wasSlide || !wasDown)
                return 0;
            if (HitTest(w, p) == pressed)
                DoAction(w, pressed);
            Invalidate(w);
            return 0;
        }
        case WM_CAPTURECHANGED:
            if (w->dragging)
                SavePos(w);
            w->mouseDown = w->dragging = w->sliding = false;
            return 0;
        case WM_MOUSEWHEEL: {
            float notches = GET_WHEEL_DELTA_WPARAM(wp) / 120.f;
            if (w->kind == WK_SWITCHES) {
                SetVolume(g_audio.level + 0.02f * notches);
                ReadAudio();
                RenderWidget(w);
            } else if (w->kind == WK_CALENDAR) {
                g_monthOffset += notches > 0 ? -1 : 1;
                RefreshLabels();
                Invalidate(w);
            }
            return 0;
        }
        case WM_RBUTTONUP: {
            int h = HitTest(w, CardPoint(w, lp));
            g_menuTask = (h >= HIT_TASK && h < HIT_TASK + kMaxTaskRows) ? h - HIT_TASK : -1;
            if (h != HIT_OUTSIDE)
                ShowMenu(w);
            return 0;
        }
        case WM_SETTINGCHANGE: {
            HWND c = g_ctrl;
            if (!c) break;
            if (wp == SPI_SETDESKWALLPAPER)
                PostMessageW(c, WM_APP_WALL, 0, 0);
            else if (lp && !lstrcmpW((LPCWSTR)lp, L"ImmersiveColorSet"))
                PostMessageW(c, WM_APP_THEME, 0, 0);
            break;
        }
        case WM_DISPLAYCHANGE: {
            HWND c = g_ctrl;
            if (c) PostMessageW(c, WM_APP_WALL, 0, 1);
            break;
        }
        case WM_FONTCHANGE:
            if (w->kind == WK_TEXTCLOCK) {
                g_fontCache.clear();
                HWND c = g_ctrl;
                if (c) PostMessageW(c, WM_APP_REBUILD, 0, 0);
            }
            break;
        case WM_POWERBROADCAST:
            if (ReadBattery())
                InvalidateKind(WK_BATTERY);
            break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Widget lifetime
// ---------------------------------------------------------------------------

static void CreateWidget(int kind) {
    auto w = std::make_unique<Widget>();
    w->kind = kind;
    BaseSize(kind, w->wDip, w->hDip);
    w->cardPos = InitialPos(kind);
    w->scale = ScaleAt(w->cardPos);
    int mpx, W, H;
    WindowExtent(w.get(), mpx, W, H);
    HWND desk = g_s.zorder == Z_DESKTOP ? DesktopTop() : nullptr;
    HWND h = nullptr;
    if (desk) {
        // A layered child of the desktop window: it is part of the desktop, so
        // "Show desktop" (Win+D) and minimize-all leave it visible.
        POINT cp{w->cardPos.x - mpx, w->cardPos.y - mpx};
        MapWindowPoints(HWND_DESKTOP, desk, &cp, 1);
        h = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE, kCardClass,
                            L"Glass Widget", WS_CHILD | WS_CLIPSIBLINGS, cp.x, cp.y, W,
                            H, desk, nullptr, g_hInst, w.get());
        if (h) {
            w->parent = desk;
            SetLayeredWindowAttributes(h, kKeyColor, 255, LWA_COLORKEY | LWA_ALPHA);
        }
    }
    if (!h) {
        DWORD ex = WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                   (g_s.zorder == Z_TOPMOST ? WS_EX_TOPMOST : 0);
        h = CreateWindowExW(ex, kCardClass, L"Glass Widget", WS_POPUP,
                            w->cardPos.x - mpx, w->cardPos.y - mpx, W, H, nullptr,
                            nullptr, g_hInst, w.get());
    }
    if (!h)
        return;
    w->hwnd = h;
    Widget* raw = w.get();
    g_widgets.push_back(std::move(w));
    BOOL t = TRUE;
    DwmSetWindowAttribute(h, kDwmExcludedFromPeek, &t, sizeof(t));
    BuildHits(raw);
    raw->labelText = ComputeLabel(raw);
    RenderWidget(raw);
    ShowWindow(h, SW_SHOWNOACTIVATE);
    if (raw->parent)
        SetWindowPos(h, HWND_TOP, 0, 0, 0, 0,  // above the icon layer
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    else if (g_s.zorder == Z_DESKTOP)
        SetWindowPos(h, HWND_BOTTOM, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

// ---------------------------------------------------------------------------
// Taskbar speed meter
// ---------------------------------------------------------------------------

static const wchar_t kSpeedClass[] = L"WH_GlassSpeedMeter";
static HWND g_speedWnd;
static PDH_HQUERY g_pdhQuery;
static PDH_HCOUNTER g_pdhRx, g_pdhTx;
static std::atomic<double> g_spdRx{0}, g_spdTx{0};

static void SpeedCountersInit() {
    if (g_pdhQuery)
        return;
    if (PdhOpenQueryW(nullptr, 0, &g_pdhQuery) != ERROR_SUCCESS) {
        g_pdhQuery = nullptr;
        return;
    }
    // Same counters Task Manager and Resource Monitor use, summed over adapters.
    if (PdhAddEnglishCounterW(g_pdhQuery, L"\\Network Interface(*)\\Bytes Received/sec", 0,
                              &g_pdhRx) != ERROR_SUCCESS)
        g_pdhRx = nullptr;
    if (PdhAddEnglishCounterW(g_pdhQuery, L"\\Network Interface(*)\\Bytes Sent/sec", 0,
                              &g_pdhTx) != ERROR_SUCCESS)
        g_pdhTx = nullptr;
    PdhCollectQueryData(g_pdhQuery);
}

static void SpeedCountersUninit() {
    if (g_pdhQuery)
        PdhCloseQuery(g_pdhQuery);
    g_pdhQuery = nullptr;
    g_pdhRx = g_pdhTx = nullptr;
}

static double SumCounter(PDH_HCOUNTER c) {
    if (!c)
        return 0;
    DWORD size = 0, count = 0;
    PDH_STATUS st = PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE, &size, &count, nullptr);
    if (st != (PDH_STATUS)PDH_MORE_DATA || !size)
        return 0;
    std::vector<BYTE> buf(size);
    auto* items = (PDH_FMT_COUNTERVALUE_ITEM_W*)buf.data();
    if (PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE, &size, &count, items) != ERROR_SUCCESS)
        return 0;
    double sum = 0;
    for (DWORD i = 0; i < count; i++)
        if (items[i].FmtValue.CStatus == PDH_CSTATUS_VALID_DATA ||
            items[i].FmtValue.CStatus == PDH_CSTATUS_NEW_DATA)
            sum += items[i].FmtValue.doubleValue;
    return sum;
}

static void SampleSpeed() {
    SpeedCountersInit();
    if (g_pdhQuery && PdhCollectQueryData(g_pdhQuery) == ERROR_SUCCESS) {
        g_spdRx = SumCounter(g_pdhRx);
        g_spdTx = SumCounter(g_pdhTx);
    } else {  // fall back to the adapter counters
        g_spdRx = g_net.down;
        g_spdTx = g_net.up;
    }
}

// "0.00 MB/s", "12.5 MB/s", "123 MB/s" (constant width under 1000), like the
// taskbar clock mods do.
static std::wstring FormatRate(double bytesPerSec) {
    double v;
    const wchar_t* unit;
    switch (g_s.spdFormat) {
        case 1:
            if (bytesPerSec / 1024 < 1000) { v = bytesPerSec / 1024; unit = L" KB/s"; }
            else { v = bytesPerSec / 1048576; unit = L" MB/s"; }
            break;
        case 2: v = bytesPerSec * 8 / 1e6; unit = L" Mbit/s"; break;
        case 3:
            if (bytesPerSec * 8 / 1e3 < 1000) { v = bytesPerSec * 8 / 1e3; unit = L" Kbit/s"; }
            else { v = bytesPerSec * 8 / 1e6; unit = L" Mbit/s"; }
            break;
        default: v = bytesPerSec / 1048576; unit = L" MB/s"; break;
    }
    wchar_t buf[48];
    if (v < 10) {
        int t = (int)lround(v * 100);
        wsprintfW(buf, L"%d.%02d%s", t / 100, t % 100, unit);
    } else if (v < 100) {
        int t = (int)lround(v * 10);
        wsprintfW(buf, L"%d.%d%s", t / 10, t % 10, unit);
    } else {
        wsprintfW(buf, L"%d%s", (int)lround(v), unit);
    }
    return buf;
}

static bool TaskbarIsLight() {
    DWORD v = 0, sz = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz);
    return v != 0;
}

static void HideSpeedMeter() {
    if (g_speedWnd && IsWindowVisible(g_speedWnd))
        ShowWindow(g_speedWnd, SW_HIDE);
}

static void UpdateSpeedMeter() {
    if (!g_speedWnd)
        return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray || !IsWindowVisible(tray)) {
        HideSpeedMeter();
        return;
    }
    RECT tr;
    GetWindowRect(tray, &tr);
    int th = tr.bottom - tr.top, tw = tr.right - tr.left;
    HMONITOR mon = MonitorFromWindow(tray, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    RECT vis;
    IntersectRect(&vis, &tr, &mi.rcMonitor);
    // Vertical taskbar, or auto-hidden (slid off screen): don't show.
    if (th > tw || vis.bottom - vis.top < th / 2) {
        HideSpeedMeter();
        return;
    }
    // A full-screen app (game, video) is in front: get out of its way.
    HWND fg = GetForegroundWindow();
    if (fg && fg != tray && !IsDesktopClass(fg) && fg != g_speedWnd) {
        RECT fr;
        GetWindowRect(fg, &fr);
        if (MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST) == mon &&
            fr.left <= mi.rcMonitor.left && fr.top <= mi.rcMonitor.top &&
            fr.right >= mi.rcMonitor.right && fr.bottom >= mi.rcMonitor.bottom) {
            HideSpeedMeter();
            return;
        }
    }

    float s = GetDpiForWindow(tray) / 96.f;
    bool light = TaskbarIsLight();
    Color textC = (g_s.spdTextColor.empty() || g_s.spdTextColor == L"auto")
                      ? (light ? Color(255, 20, 20, 24) : Color(255, 255, 255, 255))
                      : ParseColor(g_s.spdTextColor, Color(255, 255, 255, 255));
    Color arrowC = ParseColor(g_s.spdArrowColor, Color(255, 76, 194, 255));

    float fontPx = g_s.spdFontSize * s;
    std::unique_ptr<Font> font;
    {
        FontFamily ff(L"Segoe UI Variable Text");
        font = ff.IsAvailable() ? std::make_unique<Font>(&ff, fontPx, FontStyleRegular, UnitPixel)
                                : std::make_unique<Font>(L"Segoe UI", fontPx, FontStyleRegular,
                                                         UnitPixel);
    }
    std::wstring up = FormatRate(g_spdTx), dn = FormatRate(g_spdRx);

    // Fixed width (widest possible value) so the meter never jiggles.
    Bitmap probe(1, 1, PixelFormat32bppPARGB);
    Graphics pg(&probe);
    pg.SetTextRenderingHint(TextRenderingHintAntiAlias);
    std::wstring widest = g_s.spdFormat >= 2 ? L"888.8 Kbit/s" : L"888.8 KB/s";
    float aw = fontPx * 0.8f;  // arrow column
    float vw = MeasureW(pg, widest, font.get());
    int W = (int)ceilf(aw + vw + 10 * s), H = th;

    int x;
    if (g_s.spdLeft) {
        x = tr.left + (int)lroundf(12 * s);
    } else {
        HWND notify = FindWindowExW(tray, nullptr, L"TrayNotifyWnd", nullptr);
        RECT nr;
        int right = notify && GetWindowRect(notify, &nr) ? nr.left - (int)lroundf(4 * s)
                                                         : tr.right - (int)lroundf(260 * s);
        x = right - W;
    }
    x += (int)lroundf(g_s.spdOffset * s);
    int y = tr.top;

    HDC screen = GetDC(nullptr);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bmp) {
        HDC mem = CreateCompatibleDC(screen);
        HGDIOBJ old = SelectObject(mem, bmp);
        ZeroMemory(bits, (size_t)W * H * 4);
        {
            Bitmap surf(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)bits);
            Graphics g(&surf);
            g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            float lineH = fontPx * 1.38f;
            float top = (H - 2 * lineH) / 2;
            float pad = 4 * s;
            // Arrows drawn as shapes: not every font has the triangle glyphs.
            auto tri = [&](float cy, bool upward) {
                float h = fontPx * 0.52f, w = fontPx * 0.62f, cx = pad + aw / 2;
                PointF pts[3];
                if (upward) {
                    pts[0] = PointF(cx, cy - h / 2);
                    pts[1] = PointF(cx + w / 2, cy + h / 2);
                    pts[2] = PointF(cx - w / 2, cy + h / 2);
                } else {
                    pts[0] = PointF(cx - w / 2, cy - h / 2);
                    pts[1] = PointF(cx + w / 2, cy - h / 2);
                    pts[2] = PointF(cx, cy + h / 2);
                }
                SolidBrush b(arrowC);
                g.FillPolygon(&b, pts, 3);
            };
            tri(top + lineH * 0.52f, true);
            tri(top + lineH * 1.52f, false);
            PaintText(g, up, font.get(), textC, RectF(pad + aw + 3 * s, top, vw + 4, lineH));
            PaintText(g, dn, font.get(), textC,
                      RectF(pad + aw + 3 * s, top + lineH, vw + 4, lineH));
        }
        POINT dst{x, y}, src{0, 0};
        SIZE sz{W, H};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_speedWnd, screen, &dst, &sz, mem, &src, 0, &bf, ULW_ALPHA);
        SelectObject(mem, old);
        DeleteDC(mem);
        DeleteObject(bmp);
    }
    ReleaseDC(nullptr, screen);
    // The taskbar raises itself when clicked; stay on top of it.
    SetWindowPos(g_speedWnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

// ---- Speed inside the taskbar clock ---------------------------------------
// The Windows 11 clock (SystemTray.dll) builds its two lines with
// GetTimeFormatEx (top) and GetDateFormatEx (bottom). We hook both and, when the
// call comes from the clock, return our own lines instead.

using GetTimeFormatEx_t = decltype(&GetTimeFormatEx);
using GetDateFormatEx_t = decltype(&GetDateFormatEx);
static GetTimeFormatEx_t GetTimeFormatEx_Orig;
static GetDateFormatEx_t GetDateFormatEx_Orig;
static std::atomic<bool> g_clockActive{false};
static SRWLOCK g_clockFmtLock = SRWLOCK_INIT;
static std::wstring g_clockTopS, g_clockBottomS, g_clockDateS, g_clockTimeS;  // under lock

static bool CalledFromClock(void* ret) {
    static HMODULE known[4] = {};
    HMODULE m = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)ret, &m) || !m)
        return false;
    for (HMODULE k : known)
        if (k == m)
            return true;
    for (const wchar_t* name : {L"SystemTray.dll", L"Taskbar.View.dll", L"ExplorerExtensions.dll"}) {
        if (GetModuleHandleW(name) == m) {
            for (HMODULE& k : known)
                if (!k) {
                    k = m;
                    break;
                }
            return true;
        }
    }
    return false;
}

static std::wstring ExpandClockLine(const std::wstring& pattern, const SYSTEMTIME* t,
                                    const std::wstring& dateFmt, const std::wstring& timeFmt) {
    std::wstring out;
    for (size_t i = 0; i < pattern.size();) {
        auto tok = [&](const wchar_t* k) {
            size_t n = wcslen(k);
            if (pattern.compare(i, n, k) == 0) {
                i += n;
                return true;
            }
            return false;
        };
        if (pattern[i] == L'%') {
            if (tok(L"%up%")) { out += FormatRate(g_spdTx); continue; }
            if (tok(L"%down%")) { out += FormatRate(g_spdRx); continue; }
            if (tok(L"%total%")) { out += FormatRate(g_spdTx + g_spdRx); continue; }
            if (tok(L"%date%")) {
                wchar_t b[128] = L"";
                GetDateFormatEx_Orig(LOCALE_NAME_USER_DEFAULT, 0, t,
                                     dateFmt.empty() ? nullptr : dateFmt.c_str(), b, 128, nullptr);
                out += b;
                continue;
            }
            if (tok(L"%time%")) {
                wchar_t b[128] = L"";
                GetTimeFormatEx_Orig(LOCALE_NAME_USER_DEFAULT, 0, t,
                                     timeFmt.empty() ? nullptr : timeFmt.c_str(), b, 128);
                out += b;
                continue;
            }
        }
        out += pattern[i++];
    }
    return out;
}

static int WriteClockText(const std::wstring& text, LPWSTR out, int cch) {
    if (cch <= 0)
        return (int)text.size() + 1;  // size query
    int n = (int)text.size() < cch - 1 ? (int)text.size() : cch - 1;
    memcpy(out, text.c_str(), n * sizeof(wchar_t));
    out[n] = 0;
    return n + 1;
}

static int WINAPI GetTimeFormatEx_Hook(LPCWSTR loc, DWORD flags, const SYSTEMTIME* t,
                                       LPCWSTR fmt, LPWSTR out, int cch) {
    if (g_clockActive && CalledFromClock(__builtin_return_address(0))) {
        SYSTEMTIME now;
        if (!t) {
            GetLocalTime(&now);
            t = &now;
        }
        AcquireSRWLockShared(&g_clockFmtLock);
        std::wstring line = ExpandClockLine(g_clockTopS, t, g_clockDateS, g_clockTimeS);
        ReleaseSRWLockShared(&g_clockFmtLock);
        return WriteClockText(line, out, cch);
    }
    return GetTimeFormatEx_Orig(loc, flags, t, fmt, out, cch);
}

static int WINAPI GetDateFormatEx_Hook(LPCWSTR loc, DWORD flags, const SYSTEMTIME* t,
                                       LPCWSTR fmt, LPWSTR out, int cch, LPCWSTR cal) {
    // Long dates are the tooltip/flyout; leave those alone.
    if (g_clockActive && !(flags & DATE_LONGDATE) &&
        CalledFromClock(__builtin_return_address(0))) {
        SYSTEMTIME now;
        if (!t) {
            GetLocalTime(&now);
            t = &now;
        }
        AcquireSRWLockShared(&g_clockFmtLock);
        std::wstring line = ExpandClockLine(g_clockBottomS, t, g_clockDateS, g_clockTimeS);
        ReleaseSRWLockShared(&g_clockFmtLock);
        return WriteClockText(line, out, cch);
    }
    return GetDateFormatEx_Orig(loc, flags, t, fmt, out, cch, cal);
}

// Nudges the taskbar to redraw its clock now (it watches this key).
static void RefreshTaskbarClock() {
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\TimeDate\\AdditionalClocks", 0,
                      KEY_WRITE, &k) == ERROR_SUCCESS) {
        const wchar_t name[] = L"_temp_glass_desktop_widgets";
        RegSetValueExW(k, name, 0, REG_SZ, (const BYTE*)L"", sizeof(wchar_t));
        RegDeleteValueW(k, name);
        RegCloseKey(k);
    }
}

static const wchar_t kAdvancedKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";

static void SetClockSeconds(bool on) {
    DWORD v = on ? 1 : 0;
    RegSetKeyValueW(HKEY_CURRENT_USER, kAdvancedKey, L"ShowSecondsInSystemClock", REG_DWORD,
                    &v, sizeof(v));
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"TraySettings",
                        SMTO_ABORTIFHUNG, 200, nullptr);
}

// Turns Windows' seconds-in-clock on while we need it, remembering the user's
// own value so it can be put back.
static void ApplyClockSeconds(bool want) {
    bool changedByUs = Wh_GetIntValue(L"clockSecondsChanged", 0) != 0;
    if (want && !changedByUs) {
        DWORD cur = 0, sz = sizeof(cur);
        if (RegGetValueW(HKEY_CURRENT_USER, kAdvancedKey, L"ShowSecondsInSystemClock",
                         RRF_RT_REG_DWORD, nullptr, &cur, &sz) != ERROR_SUCCESS)
            cur = 0;
        if (cur != 1) {
            Wh_SetIntValue(L"clockSecondsChanged", 1);
            SetClockSeconds(true);
        }
    } else if (!want && changedByUs) {
        Wh_DeleteValue(L"clockSecondsChanged");
        SetClockSeconds(false);
    }
}

static void ApplyClockMode() {
    bool on = g_s.spdOn && g_s.spdClock && GetTimeFormatEx_Orig && GetDateFormatEx_Orig;
    AcquireSRWLockExclusive(&g_clockFmtLock);
    g_clockTopS = g_s.clockTop;
    g_clockBottomS = g_s.clockBottom;
    g_clockDateS = g_s.clockDateFmt.empty() ? L"MMM dd yyyy" : g_s.clockDateFmt;
    g_clockTimeS = g_s.clockTimeFmt.empty() ? L"hh':'mm':'ss tt" : g_s.clockTimeFmt;
    ReleaseSRWLockExclusive(&g_clockFmtLock);
    bool was = g_clockActive.exchange(on);
    ApplyClockSeconds(on && g_s.spdEverySecond);
    if (was || on)
        RefreshTaskbarClock();
}

static LRESULT CALLBACK SpeedProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCHITTEST)
        return HTTRANSPARENT;
    if (msg == WM_MOUSEACTIVATE)
        return MA_NOACTIVATE;
    if (msg == WM_SETTINGCHANGE || msg == WM_DISPLAYCHANGE)
        UpdateSpeedMeter();
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void CreateSpeedMeter() {
    ApplyClockMode();
    if (g_s.spdOn)
        SpeedCountersInit();
    if (!g_s.spdOn || g_s.spdClock || g_speedWnd)
        return;
    SpeedCountersInit();
    g_speedWnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
                                     WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                                 kSpeedClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                 g_hInst, nullptr);
    UpdateSpeedMeter();
}

static void DestroySpeedMeter() {
    if (g_speedWnd)
        DestroyWindow(g_speedWnd);
    g_speedWnd = nullptr;
}

static void DestroyWidgets() {
    for (auto& w : g_widgets) {
        if (w->hwnd)
            DestroyWindow(w->hwnd);
        if (w->frame)
            DeleteObject(w->frame);
        w->frame = nullptr;
    }
    g_widgets.clear();
}

static void CreateWidgets() {
    g_showDesktop = false;
    for (int k = 0; k < WK_COUNT; k++)
        if (IsShown(k))
            CreateWidget(k);
    EvaluateDesktop();
}

static void Rebuild() {
    DestroyWidgets();
    DestroySpeedMeter();
    UpdateTheme();
    CreateWidgets();
    CreateSpeedMeter();
}

static void Rebuild();

// True when widgets should be pinned but aren't attached to the live desktop.
static bool NeedsRepin() {
    if (g_s.zorder != Z_DESKTOP)
        return false;
    HWND desk = DesktopTop();
    if (!desk || !IsWindowVisible(desk))
        return false;
    for (auto& w : g_widgets)
        if (!IsWindow(w->hwnd) || w->parent != desk)
            return true;
    return false;
}

static void Tick() {
    g_tickCount++;
    if (g_tickCount % 3 == 0 && NeedsRepin()) {
        Wh_Log(L"Desktop changed, re-pinning widgets");
        LoadWallpapers(true);
        Rebuild();
        return;
    }
    if (FindKind(WK_SWITCHES) && ReadAudio())
        InvalidateKind(WK_SWITCHES);
    if ((g_s.alarmOn || g_tickCount % 5 == 0) && ReadBattery())
        InvalidateKind(WK_BATTERY);
    CheckAlarm();
    if (FindKind(WK_SYSTEM) && ReadSystem())
        InvalidateKind(WK_SYSTEM);
    if (TakeMedia() || g_media.playing) {
        InvalidateKind(WK_MUSIC);
        InvalidateKind(WK_PLAYBACK);
    }
    if (g_appsFresh) {
        TakeApps();
        InvalidateKind(WK_TOPAPPS);
    }
    if (g_connFresh.exchange(false))
        InvalidateKind(WK_NETWORK);
    if (FindKind(WK_NETWORK)) {
        ReadNetwork();
        MergeUsage();
        InvalidateKind(WK_NETWORK);
    }
    if (FindKind(WK_STORAGE) && g_tickCount % 30 == 0) {
        ReadDrives();
        InvalidateKind(WK_STORAGE);
    }
    InvalidateKind(WK_CLOCK);
    if (g_s.spdOn) {
        SampleSpeed();
        if (g_speedWnd)
            UpdateSpeedMeter();
    }
    if (g_s.tcSeconds)
        InvalidateKind(WK_TEXTCLOCK);
    if (g_tickCount % 20 == 0 && LoadWallpapers(false))
        InvalidateAll();

    SYSTEMTIME st;
    GetLocalTime(&st);
    int minute = st.wHour * 60 + st.wMinute;
    if (minute != g_lastMinute) {
        g_lastMinute = minute;
        if (st.wDay != g_lastDay) {
            g_lastDay = st.wDay;
            g_monthOffset = 0;
            InvalidateKind(WK_CALENDAR);
        }
        InvalidateKind(WK_SUN);
        InvalidateKind(WK_MOON);
        InvalidateKind(WK_TEXTCLOCK);
        RefreshLabels();
    }
    EvaluateDesktop();
}

static LRESULT CALLBACK CtrlProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_TIMER:
            if (wp == TIMER_TICK) {
                Tick();
            } else if (wp == TIMER_SOUNDTEST) {
                KillTimer(hwnd, TIMER_SOUNDTEST);
                if (g_soundTest && !g_alarm) {
                    StopSound();
                    g_soundTest = false;
                }
            } else if (wp == TIMER_ZORDER) {
                KillTimer(hwnd, TIMER_ZORDER);
                EvaluateDesktop();
            }
            return 0;
        case WM_APP_EXIT:
            PostQuitMessage(0);
            return 0;
        case WM_APP_RELOAD:
            LoadSettings();
            g_fontCache.clear();
            g_moonBmp.reset();
            LoadWallpapers(true);
            Rebuild();
            return 0;
        case WM_APP_REBUILD:
            Rebuild();
            return 0;
        case WM_APP_THEME:
            UpdateTheme();
            InvalidateAll();
            return 0;
        case WM_APP_ALARMOFF:
            if (g_alarm && (int)wp == g_alarmGen) {  // OK pressed on the pop-up
                g_alarm = 0;
                StopSound();
                RefreshLabels();
                InvalidateKind(WK_BATTERY);
            }
            return 0;
        case WM_APP_WALL:
            LoadWallpapers(wp != 0);
            if (g_s.autoArrange && lp)
                Rebuild();
            else
                InvalidateAll();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Thread
// ---------------------------------------------------------------------------

static DWORD WINAPI WidgetThread(LPVOID) {
    for (;;) {
        if (WaitForSingleObject(g_exitEvent, 0) == WAIT_OBJECT_0)
            return 0;
        HWND shell = GetShellWindow();
        if (shell) {
            DWORD pid = 0;
            GetWindowThreadProcessId(shell, &pid);
            if (pid != GetCurrentProcessId())
                return 0;
            break;
        }
        WaitForSingleObject(g_exitEvent, 500);
    }
    g_mutex = CreateMutexW(nullptr, FALSE, L"Local\\WH_GlassDesktopWidgets");
    if (!g_mutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (g_mutex) CloseHandle(g_mutex);
        g_mutex = nullptr;
        return 0;
    }

    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    GdiplusStartupInput gin;
    GdiplusStartup(&g_gdipToken, &gin, nullptr);

    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.hInstance = g_hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpfnWndProc = CardProc;
    wc.lpszClassName = kCardClass;
    RegisterClassExW(&wc);
    wc.lpfnWndProc = SpeedProc;
    wc.lpszClassName = kSpeedClass;
    RegisterClassExW(&wc);
    wc.lpfnWndProc = CtrlProc;
    wc.lpszClassName = kCtrlClass;
    RegisterClassExW(&wc);

    HWND ctrl = CreateWindowExW(0, kCtrlClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                nullptr, g_hInst, nullptr);
    g_ctrl = ctrl;

    if (ctrl && WaitForSingleObject(g_exitEvent, 0) != WAIT_OBJECT_0) {
        LoadSettings();
        UpdateTheme();
        if (g_s.zorder == Z_DESKTOP) {
            for (int i = 0; i < 120; i++) {
                HWND d = DesktopTop();
                if (d && IsWindowVisible(d))
                    break;
                if (WaitForSingleObject(g_exitEvent, 500) == WAIT_OBJECT_0)
                    break;
            }
        }
        LoadWallpapers(true);
        ReadAudio();
        ReadBattery();
        ReadSystem();
        ReadDrives();
        ReadNetwork();
        g_usageWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        g_usageThread = CreateThread(nullptr, 0, UsageThread, nullptr, 0, nullptr);
        g_mediaWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        g_mediaThread = CreateThread(nullptr, 0, MediaThread, nullptr, 0, nullptr);
        MergeUsage();
        CreateWidgets();
        CreateSpeedMeter();
        SetTimer(ctrl, TIMER_TICK, 1000, nullptr);
        g_fgHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                                   nullptr, ForegroundProc, 0, 0,
                                   WINEVENT_OUTOFCONTEXT);
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    g_alarm = 0;
    StopSound();
    CloseAlarmBox();
    if (g_mediaThread) {
        SetEvent(g_exitEvent);
        WaitForSingleObject(g_mediaThread, 10000);
        CloseHandle(g_mediaThread);
        g_mediaThread = nullptr;
    }
    if (g_mediaWake) {
        CloseHandle(g_mediaWake);
        g_mediaWake = nullptr;
    }
    g_art.reset();
    if (g_usageThread) {
        SetEvent(g_exitEvent);
        WaitForSingleObject(g_usageThread, 10000);
        CloseHandle(g_usageThread);
        g_usageThread = nullptr;
    }
    if (g_usageWake) {
        CloseHandle(g_usageWake);
        g_usageWake = nullptr;
    }
    if (g_fgHook) UnhookWinEvent(g_fgHook);
    g_fgHook = nullptr;
    DestroyWidgets();
    DestroySpeedMeter();
    SpeedCountersUninit();
    g_clockActive = false;
    ApplyClockSeconds(false);
    RefreshTaskbarClock();
    UnregisterClassW(kSpeedClass, g_hInst);
    g_moonBmp.reset();
    g_appIcons.clear();
    g_walls.clear();
    for (auto& f : g_privateFonts)
        RemoveFontResourceExW(f.c_str(), FR_PRIVATE, nullptr);
    g_privateFonts.clear();
    g_fontCache.clear();
    g_ctrl = nullptr;
    if (ctrl) DestroyWindow(ctrl);
    UnregisterClassW(kCardClass, g_hInst);
    UnregisterClassW(kCtrlClass, g_hInst);
    if (g_devEnum) {
        g_devEnum->Release();
        g_devEnum = nullptr;
    }
    GdiplusShutdown(g_gdipToken);
    CoUninitialize();
    if (g_mutex) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Glass Desktop Widgets: init");
    if (HMODULE kb = GetModuleHandleW(L"kernelbase.dll")) {
        void* pTime = (void*)GetProcAddress(kb, "GetTimeFormatEx");
        void* pDate = (void*)GetProcAddress(kb, "GetDateFormatEx");
        if (pTime && pDate) {
            Wh_SetFunctionHook(pTime, (void*)GetTimeFormatEx_Hook, (void**)&GetTimeFormatEx_Orig);
            Wh_SetFunctionHook(pDate, (void*)GetDateFormatEx_Hook, (void**)&GetDateFormatEx_Orig);
        }
    }
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&Wh_ModInit, (HMODULE*)&g_hInst);
    g_exitEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, WidgetThread, nullptr, 0, nullptr);
    return g_thread != nullptr;
}

void Wh_ModUninit() {
    Wh_Log(L"Glass Desktop Widgets: uninit");
    SetEvent(g_exitEvent);
    if (g_thread) {
        while (WaitForSingleObject(g_thread, 100) == WAIT_TIMEOUT) {
            HWND c = g_ctrl;
            if (c) PostMessageW(c, WM_APP_EXIT, 0, 0);
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    CloseHandle(g_exitEvent);
    g_exitEvent = nullptr;
}

void Wh_ModSettingsChanged() {
    HWND c = g_ctrl;
    if (c) PostMessageW(c, WM_APP_RELOAD, 0, 0);
}
