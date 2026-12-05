// ==WindhawkMod==
// @id              kde-style-hot-corners
// @name            KDE-Style Hot Corners
// @description     Trigger actions with animated indicators by resting the pointer in screen corners, inspired by KDE Plasma
// @version         1.5.0
// @author          Soham
// @github          https://github.com/Soham-Barate
// @homepage        https://github.com/Soham-Barate/kde-style-hot-corners
// @license         MIT
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -luser32 -lgdi32 -lshell32 -lole32 -loleaut32 -luuid -lshcore
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# KDE-Style Hot Corners

![KDE-Style Hot Corners Preview](https://raw.githubusercontent.com/Soham-Barate/kde-style-hot-corners/main/images/demo.gif)

Move the pointer into a screen corner and keep it there for a short delay to
run an action, like KDE Plasma's screen edges, but **corners only**.

## Why a separate mod

Unlike general corner/edge managers such as *Win-X Hot Corners*, this mod is
focused specifically on KDE Plasma-style corner dwell feedback:

* **17 procedural per-pixel alpha dwell animations** (plus **Random**) rendered
  with two-colour gradients, smooth fade-in, and smooth early-exit dissolve.
* **Lightweight corner-only setup** with bezel/underscan tolerance (`edgeTolerance`),
  edge inset (`edgeInset`), and built-in media/volume-step actions.
* **Dedicated background process** (`windhawk.exe`) with cursor polling (no
  `WH_MOUSE_LL` hook), paired with a minimal `explorer.exe` z-band host only
  when drawing above the Windows 11 taskbar.

## Animations

Pick the dwell animation under *Indicator animation*. Every animation blends
from the primary into the secondary colour, fades in smoothly and dissolves
smoothly if you leave the corner early.

* **Aurora**, **Neon edge trace**, **Glass orb**, **Orbit**, **Bloom**
* **Spiral** (turning galaxy arms), **Radar** (sweep with blips),
  **Liquid** (rising wavy fill), **Stars** (twinkling four-point stars),
  **Meteor** (streaks falling into the corner)
* **Ripple**, **Glow**, **Ring**, **Page fold**, **Plasma**, **Pulse**, **Grow**
* **Random** picks one of the first fifteen each time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- blockFullscreen: true
  $name: Block in fullscreen apps and games
  $description: Ignore corners while a fullscreen app, game or presentation is in front.
- ignoreWhileButtonHeld: true
  $name: Ignore while a mouse button is held
  $description: Prevents triggers while dragging windows or files into a corner.
- skipSharedMonitorEdges: true
  $name: Ignore corners shared with another monitor
  $description: In multi-monitor setups the pointer slides through these corners, so only outer corners trigger.
- primaryMonitorOnly: false
  $name: Primary monitor only
- triggerOverTaskbar: true
  $name: Trigger corners over the taskbar
  $description: On = bottom (or side) corners also fire when they sit on top of the taskbar, with auto-hide on or off. Off = a visible, non-auto-hide taskbar blocks those corners.
- edgeInset: 0
  $name: Edge inset (logical px)
  $description: Shifts hot zones inward from the screen edge (0-20). 0 = zone at edge. Increase only if pushing to the physical edge triggers an OS gesture you want to avoid.
- edgeTolerance: 8
  $name: Edge tolerance (logical px)
  $description: Extra forgiving band around each corner (0-100). Applied on both sides of the hot zone, including outside the monitor rect, which fixes laptop bezels and underscan where the cursor stops short of the physical corner. Raise if the corner still doesn't fire at the edge; lower if it fires too eagerly.
- drawAboveTaskbar: true
  $name: Draw animation above the taskbar
  $description: Creates the animation window in the same z-order band as the taskbar so it is not hidden behind it. Turn off if it causes any problem (turning it off unloads the Explorer band host).
- showIndicator: true
  $name: Show dwell indicator
  $description: Animation shown in the corner while you wait. Shown only when the delay is 150 ms or more.
- indicatorStyle: aurora
  $name: Indicator animation
  $options:
  - aurora: Aurora (flowing curtains of light)
  - neon: Neon edge trace (light racing along the edges)
  - orb: Glass orb (springy bubble)
  - orbit: Orbit (comets circling the corner)
  - bloom: Bloom (rotating petals)
  - ripple: Ripple (expanding rings)
  - glow: Glow (breathing soft light)
  - ring: Ring (sweeping progress arc)
  - fold: Page fold (curling corner)
  - spiral: Spiral (turning galaxy arms)
  - radar: Radar (sweep with blips)
  - liquid: Liquid (rising wavy fill)
  - stars: Stars (twinkling four-point stars)
  - meteor: Meteor (streaks falling into the corner)
  - plasma: Plasma (classic KDE edge glow)
  - pulse: Pulse (heartbeat disc)
  - grow: Grow (quarter circle)
  - random: Random each time
- indicatorSize: 128
  $name: Indicator size (px, logical)
- indicatorColor: "#3DAEE9"
  $name: Indicator color (#RRGGBB)
- indicatorColor2: "#B58CFF"
  $name: Secondary indicator color (#RRGGBB)
  $description: Animations blend from the main color into this one. Set it equal to the main color for a single solid color.
- indicatorOpacity: 70
  $name: Indicator opacity (10-100)
- processExclusions: [""]
  $name: Excluded processes
  $description: Corners are disabled while one of these is the foreground app, e.g. game.exe
- classExclusions: [""]
  $name: Excluded window classes
  $description: Corners are disabled while a window with one of these class names is in the foreground.
- topLeft:
  - enabled: true
    $name: Enabled
  - action: taskView
    $name: Action
    $options:
    - none: Do nothing
    - showDesktop: Show desktop (Win+D)
    - taskView: Task View (Win+Tab)
    - nextDesktop: Next virtual desktop
    - prevDesktop: Previous virtual desktop
    - newDesktop: New virtual desktop
    - closeDesktop: Close current virtual desktop
    - minimizeAll: Minimize all windows (Win+M)
    - restoreAll: Restore minimized windows (Win+Shift+M)
    - minimizeActive: Minimize active window
    - toggleMaximize: Maximize or restore active window
    - launch: Launch app or command
    - startMenu: Open Start menu
    - lockPc: Lock PC
    - volumeUp: Volume up
    - volumeDown: Volume down
    - volumeMute: Mute or unmute
    - playPause: Media play or pause
    - nextTrack: Next track
    - prevTrack: Previous track
    - shortcut: Custom keyboard shortcut
    - quickSettings: Quick Settings (Win+A)
    - notifications: Notification center (Win+N)
    - search: Search (Win+S)
    - widgets: Widgets (Win+W)
    - snip: Screenshot snip (Win+Shift+S)
    - runDialog: Run dialog (Win+R)
    - fileExplorer: File Explorer (Win+E)
  - delay: 300
    $name: Activation delay (ms)
  - size: 8
    $name: Trigger area size (logical px)
    $description: Side of the square hot zone at the corner. DPI-scaled automatically. Combined with edge tolerance, the effective zone is roughly (size + 2*edgeTolerance) wide.
  - cooldown: 1000
    $name: Cooldown (ms)
  - command: ""
    $name: Command (Launch action)
    $description: App, URL or command line. Quote paths that contain spaces.
  - shortcut: "Ctrl+Alt+Left"
    $name: Shortcut (Custom shortcut action)
  - volumeSteps: 5
    $name: Volume steps (volume actions)
  $name: Top-left corner
- topRight:
  - enabled: true
    $name: Enabled
  - action: showDesktop
    $name: Action
    $options:
    - none: Do nothing
    - showDesktop: Show desktop (Win+D)
    - taskView: Task View (Win+Tab)
    - nextDesktop: Next virtual desktop
    - prevDesktop: Previous virtual desktop
    - newDesktop: New virtual desktop
    - closeDesktop: Close current virtual desktop
    - minimizeAll: Minimize all windows (Win+M)
    - restoreAll: Restore minimized windows (Win+Shift+M)
    - minimizeActive: Minimize active window
    - toggleMaximize: Maximize or restore active window
    - launch: Launch app or command
    - startMenu: Open Start menu
    - lockPc: Lock PC
    - volumeUp: Volume up
    - volumeDown: Volume down
    - volumeMute: Mute or unmute
    - playPause: Media play or pause
    - nextTrack: Next track
    - prevTrack: Previous track
    - shortcut: Custom keyboard shortcut
    - quickSettings: Quick Settings (Win+A)
    - notifications: Notification center (Win+N)
    - search: Search (Win+S)
    - widgets: Widgets (Win+W)
    - snip: Screenshot snip (Win+Shift+S)
    - runDialog: Run dialog (Win+R)
    - fileExplorer: File Explorer (Win+E)
  - delay: 300
    $name: Activation delay (ms)
  - size: 8
    $name: Trigger area size (logical px)
  - cooldown: 1000
    $name: Cooldown (ms)
  - command: ""
    $name: Command (Launch action)
  - shortcut: "Ctrl+Alt+Left"
    $name: Shortcut (Custom shortcut action)
  - volumeSteps: 5
    $name: Volume steps (volume actions)
  $name: Top-right corner
- bottomLeft:
  - enabled: false
    $name: Enabled
  - action: none
    $name: Action
    $options:
    - none: Do nothing
    - showDesktop: Show desktop (Win+D)
    - taskView: Task View (Win+Tab)
    - nextDesktop: Next virtual desktop
    - prevDesktop: Previous virtual desktop
    - newDesktop: New virtual desktop
    - closeDesktop: Close current virtual desktop
    - minimizeAll: Minimize all windows (Win+M)
    - restoreAll: Restore minimized windows (Win+Shift+M)
    - minimizeActive: Minimize active window
    - toggleMaximize: Maximize or restore active window
    - launch: Launch app or command
    - startMenu: Open Start menu
    - lockPc: Lock PC
    - volumeUp: Volume up
    - volumeDown: Volume down
    - volumeMute: Mute or unmute
    - playPause: Media play or pause
    - nextTrack: Next track
    - prevTrack: Previous track
    - shortcut: Custom keyboard shortcut
    - quickSettings: Quick Settings (Win+A)
    - notifications: Notification center (Win+N)
    - search: Search (Win+S)
    - widgets: Widgets (Win+W)
    - snip: Screenshot snip (Win+Shift+S)
    - runDialog: Run dialog (Win+R)
    - fileExplorer: File Explorer (Win+E)
  - delay: 300
    $name: Activation delay (ms)
  - size: 8
    $name: Trigger area size (logical px)
  - cooldown: 1000
    $name: Cooldown (ms)
  - command: ""
    $name: Command (Launch action)
  - shortcut: "Ctrl+Alt+Left"
    $name: Shortcut (Custom shortcut action)
  - volumeSteps: 5
    $name: Volume steps (volume actions)
  $name: Bottom-left corner
- bottomRight:
  - enabled: false
    $name: Enabled
  - action: none
    $name: Action
    $options:
    - none: Do nothing
    - showDesktop: Show desktop (Win+D)
    - taskView: Task View (Win+Tab)
    - nextDesktop: Next virtual desktop
    - prevDesktop: Previous virtual desktop
    - newDesktop: New virtual desktop
    - closeDesktop: Close current virtual desktop
    - minimizeAll: Minimize all windows (Win+M)
    - restoreAll: Restore minimized windows (Win+Shift+M)
    - minimizeActive: Minimize active window
    - toggleMaximize: Maximize or restore active window
    - launch: Launch app or command
    - startMenu: Open Start menu
    - lockPc: Lock PC
    - volumeUp: Volume up
    - volumeDown: Volume down
    - volumeMute: Mute or unmute
    - playPause: Media play or pause
    - nextTrack: Next track
    - prevTrack: Previous track
    - shortcut: Custom keyboard shortcut
    - quickSettings: Quick Settings (Win+A)
    - notifications: Notification center (Win+N)
    - search: Search (Win+S)
    - widgets: Widgets (Win+W)
    - snip: Screenshot snip (Win+Shift+S)
    - runDialog: Run dialog (Win+R)
    - fileExplorer: File Explorer (Win+E)
  - delay: 300
    $name: Activation delay (ms)
  - size: 8
    $name: Trigger area size (logical px)
  - cooldown: 1000
    $name: Cooldown (ms)
  - command: ""
    $name: Command (Launch action)
  - shortcut: "Ctrl+Alt+Left"
    $name: Shortcut (Custom shortcut action)
  - volumeSteps: 5
    $name: Volume steps (volume actions)
  $name: Bottom-right corner
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <exdisp.h>
#include <objbase.h>
#include <servprov.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shldisp.h>
#include <shlobj.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <cwctype>
#include <cstdlib>

#include <string>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Types and state
// ---------------------------------------------------------------------------

enum Action {
    ACT_NONE, ACT_SHOW_DESKTOP, ACT_TASK_VIEW, ACT_NEXT_DESKTOP, ACT_PREV_DESKTOP,
    ACT_NEW_DESKTOP, ACT_CLOSE_DESKTOP, ACT_MINIMIZE_ALL, ACT_RESTORE_ALL,
    ACT_MINIMIZE_ACTIVE, ACT_TOGGLE_MAXIMIZE, ACT_LAUNCH, ACT_START, ACT_LOCK,
    ACT_VOL_UP, ACT_VOL_DOWN, ACT_VOL_MUTE, ACT_PLAY_PAUSE, ACT_NEXT_TRACK,
    ACT_PREV_TRACK, ACT_SHORTCUT, ACT_QUICK_SETTINGS, ACT_NOTIFICATIONS,
    ACT_SEARCH, ACT_WIDGETS, ACT_SNIP, ACT_RUN, ACT_EXPLORER,
};

struct ActionName { PCWSTR id; Action action; };
const ActionName kActionNames[] = {
    {L"none", ACT_NONE}, {L"showDesktop", ACT_SHOW_DESKTOP}, {L"taskView", ACT_TASK_VIEW},
    {L"nextDesktop", ACT_NEXT_DESKTOP}, {L"prevDesktop", ACT_PREV_DESKTOP},
    {L"newDesktop", ACT_NEW_DESKTOP}, {L"closeDesktop", ACT_CLOSE_DESKTOP},
    {L"minimizeAll", ACT_MINIMIZE_ALL}, {L"restoreAll", ACT_RESTORE_ALL},
    {L"minimizeActive", ACT_MINIMIZE_ACTIVE}, {L"toggleMaximize", ACT_TOGGLE_MAXIMIZE},
    {L"launch", ACT_LAUNCH}, {L"startMenu", ACT_START}, {L"lockPc", ACT_LOCK},
    {L"volumeUp", ACT_VOL_UP}, {L"volumeDown", ACT_VOL_DOWN}, {L"volumeMute", ACT_VOL_MUTE},
    {L"playPause", ACT_PLAY_PAUSE}, {L"nextTrack", ACT_NEXT_TRACK}, {L"prevTrack", ACT_PREV_TRACK},
    {L"shortcut", ACT_SHORTCUT}, {L"quickSettings", ACT_QUICK_SETTINGS},
    {L"notifications", ACT_NOTIFICATIONS}, {L"search", ACT_SEARCH}, {L"widgets", ACT_WIDGETS},
    {L"snip", ACT_SNIP}, {L"runDialog", ACT_RUN}, {L"fileExplorer", ACT_EXPLORER},
};

const PCWSTR kCornerKeys[4] = {L"topLeft", L"topRight", L"bottomLeft", L"bottomRight"};

struct Shortcut {
    std::vector<WORD> mods;
    WORD vk = 0;
    bool ok = false;
};

struct CornerCfg {
    bool enabled = false;
    Action action = ACT_NONE;
    int delay = 300;
    int size = 8;
    int cooldown = 1000;
    int volumeSteps = 5;
    std::wstring command;
    Shortcut shortcut;
};

struct MonInfo {
    HMONITOR h;
    RECT rc;
    bool primary;
    bool shared[4];
    UINT dpi;
};

constexpr UINT WM_APP_RELOAD     = WM_APP + 2;
constexpr UINT WM_APP_QUIT       = WM_APP + 3;
constexpr UINT WM_APP_BAND_WATCH = WM_APP + 4;
constexpr UINT_PTR TIMER_DWELL = 1;
constexpr UINT_PTR TIMER_ANIM  = 2;
constexpr UINT_PTR TIMER_POLL  = 3;
const wchar_t kMainClass[] = L"WindhawkKdeHotCornersMsg";
const wchar_t kIndClass[]  = L"WindhawkKdeHotCornersInd";
const wchar_t kBandClass[] = L"WindhawkKdeHotCornersBand";

constexpr LONG kFullscreenCoverTolerancePx = 2;

enum IndStyle {
    IND_AURORA, IND_NEON, IND_ORB, IND_ORBIT, IND_BLOOM, IND_SPIRAL, IND_RADAR, IND_LIQUID,
    IND_STARS, IND_METEOR, IND_RIPPLE, IND_GLOW, IND_RING, IND_FOLD, IND_PLASMA,
    IND_PULSE, IND_GROW, IND_RANDOM,
};
constexpr int kRandomPool = 15;     // RANDOM picks from the first 15 styles (everything but pulse/grow)
constexpr int kFadeMs = 220;        // length of the dissolve when the pointer leaves early

struct StyleName { PCWSTR id; IndStyle style; };
const StyleName kStyleNames[] = {
    {L"aurora", IND_AURORA}, {L"neon", IND_NEON}, {L"orb", IND_ORB}, {L"orbit", IND_ORBIT},
    {L"bloom", IND_BLOOM}, {L"spiral", IND_SPIRAL}, {L"radar", IND_RADAR}, {L"liquid", IND_LIQUID},
    {L"stars", IND_STARS}, {L"meteor", IND_METEOR}, {L"ripple", IND_RIPPLE}, {L"glow", IND_GLOW},
    {L"ring", IND_RING}, {L"fold", IND_FOLD}, {L"plasma", IND_PLASMA}, {L"pulse", IND_PULSE},
    {L"grow", IND_GROW}, {L"random", IND_RANDOM},
};

struct CornerPolar {
    double d;
    double ang;
};

struct State {
    HANDLE thread = nullptr;
    HANDLE ready = nullptr;
    HWND hwnd = nullptr;
    HWND indicator = nullptr;
    HWND bandHwnd = nullptr;
    HWND failedBand = nullptr;
    HWND watchedBand = nullptr;
    HWND drawHwnd = nullptr;
    bool drawShown = false;
    ULONGLONG lastBandLookup = 0;
    ULONGLONG failedBandAt = 0;
    ULONGLONG lastTopmostTick = 0;
    bool pollActive = false;
    bool prevButtonDown = false;

    CornerCfg corners[4];
    bool blockFullscreen = true;
    bool ignoreButtons = true;
    bool skipShared = true;
    bool primaryOnly = false;
    bool skipTaskbar = true;
    bool drawAboveTaskbar = true;
    bool showIndicator = true;
    int indSize = 128;
    int indOpacity = 70;
    int edgeInset = 0;
    int edgeTolerance = 8;
    int indStyle = IND_AURORA;      // configured style
    int indStyleCur = IND_AURORA;   // style used for the current animation
    bool fading = false;            // dissolving after the pointer left early
    ULONGLONG fadeStart = 0;
    double fadeT = 0.0;             // animation time frozen at the start of the dissolve
    double fadeRaw = 0.0;           // progress frozen at the start of the dissolve
    bool indVisible = false;
    COLORREF indColor2 = RGB(0xB5, 0x8C, 0xFF);
    int indMon = -1;
    COLORREF indColor = RGB(0x3D, 0xAE, 0xE9);
    std::vector<std::wstring> procExcl;
    std::vector<std::wstring> classExcl;

    std::vector<MonInfo> mons;
    int curCorner = -1;
    int curMon = -1;
    bool done = false;
    bool pending = false;
    int pendingCorner = -1;
    int pendingDelay = 0;
    ULONGLONG pendingStart = 0;
    int indCorner = 0;
    ULONGLONG lastFire[4] = {};
    bool hasFired[4] = {};

    HDC indDC = nullptr;
    HGDIOBJ indOldBmp = nullptr;
    HBITMAP indBmp = nullptr;
    void* indBits = nullptr;
    int indDibSize = 0;
    POINT indPos = {0, 0};
    int lutSize = 0;
    std::vector<CornerPolar> lut;

    ULONGLONG lastNearMissLog = 0;
};

State G;

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

int Clamp(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return L"";
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

std::wstring Lower(std::wstring s) {
    for (auto& ch : s) ch = (wchar_t)towlower(ch);
    return s;
}

int GetCornerInt(PCWSTR corner, PCWSTR field) {
    std::wstring k = std::wstring(corner) + L"." + field;
    return Wh_GetIntSetting(k.c_str());
}

std::wstring GetCornerStr(PCWSTR corner, PCWSTR field) {
    return WindhawkUtils::StringSetting::make(L"%s.%s", corner, field).get();
}

void LoadList(PCWSTR fmt, std::vector<std::wstring>& out) {
    out.clear();
    for (int i = 0;; i++) {
        auto s = WindhawkUtils::StringSetting::make(fmt, i);
        std::wstring v = Trim(s.get());
        if (v.empty()) break;
        out.push_back(Lower(v));
    }
}

bool InList(const std::vector<std::wstring>& list, const std::wstring& lowered) {
    for (const auto& s : list) if (s == lowered) return true;
    return false;
}

// ---------------------------------------------------------------------------
// Shortcuts
// ---------------------------------------------------------------------------

WORD NamedKey(const std::wstring& t) {
    struct E { PCWSTR n; WORD vk; };
    static const E tbl[] = {
        {L"enter", VK_RETURN}, {L"return", VK_RETURN}, {L"esc", VK_ESCAPE}, {L"escape", VK_ESCAPE},
        {L"tab", VK_TAB}, {L"space", VK_SPACE}, {L"backspace", VK_BACK}, {L"delete", VK_DELETE},
        {L"del", VK_DELETE}, {L"insert", VK_INSERT}, {L"ins", VK_INSERT}, {L"home", VK_HOME},
        {L"end", VK_END}, {L"pageup", VK_PRIOR}, {L"pgup", VK_PRIOR}, {L"pagedown", VK_NEXT},
        {L"pgdn", VK_NEXT}, {L"left", VK_LEFT}, {L"right", VK_RIGHT}, {L"up", VK_UP},
        {L"down", VK_DOWN}, {L"printscreen", VK_SNAPSHOT}, {L"prtsc", VK_SNAPSHOT},
        {L"apps", VK_APPS}, {L"plus", VK_OEM_PLUS}, {L"minus", VK_OEM_MINUS},
        {L"comma", VK_OEM_COMMA}, {L"period", VK_OEM_PERIOD}, {L"pause", VK_PAUSE},
        {L"volumeup", VK_VOLUME_UP}, {L"volumedown", VK_VOLUME_DOWN},
        {L"volumemute", VK_VOLUME_MUTE}, {L"playpause", VK_MEDIA_PLAY_PAUSE},
        {L"nexttrack", VK_MEDIA_NEXT_TRACK}, {L"prevtrack", VK_MEDIA_PREV_TRACK},
    };
    for (const auto& e : tbl) if (t == e.n) return e.vk;
    if (t.size() >= 2 && t[0] == L'f') {
        int n = 0; bool digits = true;
        for (size_t i = 1; i < t.size(); i++) {
            if (t[i] < L'0' || t[i] > L'9') { digits = false; break; }
            n = n * 10 + (t[i] - L'0');
        }
        if (digits && n >= 1 && n <= 24) return (WORD)(VK_F1 + n - 1);
    }
    if (t.size() == 1) {
        wchar_t c = t[0];
        if (c >= L'a' && c <= L'z') return (WORD)(c - L'a' + L'A');
        if (c >= L'0' && c <= L'9') return (WORD)c;
        SHORT r = VkKeyScanW(c);
        if (r != -1) return (WORD)(r & 0xFF);
    }
    return 0;
}

bool ParseShortcut(const std::wstring& text, Shortcut& out) {
    out = Shortcut();
    std::vector<std::wstring> toks;
    size_t start = 0;
    while (true) {
        size_t p = text.find(L'+', start);
        toks.push_back(Lower(Trim(text.substr(start, p == std::wstring::npos ? p : p - start))));
        if (p == std::wstring::npos) break;
        start = p + 1;
    }
    for (size_t i = 0; i < toks.size(); i++) {
        const std::wstring& t = toks[i];
        if (t.empty()) return false;
        bool last = (i + 1 == toks.size());
        if (t == L"ctrl" || t == L"control") out.mods.push_back(VK_CONTROL);
        else if (t == L"alt") out.mods.push_back(VK_MENU);
        else if (t == L"shift") out.mods.push_back(VK_SHIFT);
        else if (t == L"win" || t == L"windows" || t == L"super" || t == L"meta") out.mods.push_back(VK_LWIN);
        else if (last) { out.vk = NamedKey(t); if (!out.vk) return false; }
        else return false;
    }
    out.ok = out.vk != 0;
    return out.ok;
}

bool IsExtendedVk(WORD vk) {
    switch (vk) {
        case VK_LEFT: case VK_RIGHT: case VK_UP: case VK_DOWN:
        case VK_PRIOR: case VK_NEXT: case VK_HOME: case VK_END:
        case VK_INSERT: case VK_DELETE: case VK_APPS: case VK_LWIN: case VK_RWIN:
            return true;
    }
    return false;
}

void SendChord(const std::vector<WORD>& mods, WORD vk) {
    std::vector<INPUT> in;
    in.reserve(mods.size() * 2 + 2);
    auto add = [&](WORD k, bool up) {
        INPUT i = {};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = k;
        i.ki.wScan = (WORD)MapVirtualKeyW(k, MAPVK_VK_TO_VSC);
        i.ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) | (IsExtendedVk(k) ? KEYEVENTF_EXTENDEDKEY : 0);
        in.push_back(i);
    };
    for (WORD m : mods) add(m, false);
    if (vk) { add(vk, false); add(vk, true); }
    for (size_t i = mods.size(); i-- > 0;) add(mods[i], true);
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

bool ModifiersHeld() {
    const int keys[] = {VK_SHIFT, VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN};
    for (int k : keys) if (GetAsyncKeyState(k) & 0x8000) return true;
    return false;
}

bool ButtonHeld() {
    const int keys[] = {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1, VK_XBUTTON2};
    for (int k : keys) if (GetAsyncKeyState(k) & 0x8000) return true;
    return false;
}

// ---------------------------------------------------------------------------
// Window / process inspection
// ---------------------------------------------------------------------------

bool IsShellClass(PCWSTR cls) {
    static const PCWSTR names[] = {
        L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
        L"MultitaskingViewFrame", L"XamlExplorerHostIslandWindow",
        L"Windows.UI.Core.CoreWindow", L"ForegroundStaging",
    };
    for (PCWSTR n : names) if (wcscmp(cls, n) == 0) return true;
    return false;
}

std::wstring ProcessNameOfWindow(HWND w) {
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return L"";
    wchar_t buf[MAX_PATH];
    DWORD n = MAX_PATH;
    std::wstring r;
    if (QueryFullProcessImageNameW(h, 0, buf, &n)) {
        const wchar_t* b = wcsrchr(buf, L'\\');
        r = b ? b + 1 : buf;
    }
    CloseHandle(h);
    return r;
}

bool FullscreenBlocking(const RECT& mon) {
    HWND fg = GetForegroundWindow();
    if (!fg || !IsWindowVisible(fg) || IsIconic(fg) || IsZoomed(fg)) return false;
    wchar_t cls[128];
    if (!GetClassNameW(fg, cls, 128) || IsShellClass(cls)) return false;

    // A window with a title bar is an ordinary windowed app, however large it is
    // (its rect also includes invisible resize borders). Never treat it as fullscreen.
    if ((GetWindowLongPtrW(fg, GWL_STYLE) & WS_CAPTION) == WS_CAPTION) return false;

    RECT wr;
    if (GetWindowRect(fg, &wr)) {
        const LONG t = kFullscreenCoverTolerancePx;
        if (wr.left <= mon.left + t && wr.top <= mon.top + t &&
            wr.right >= mon.right - t && wr.bottom >= mon.bottom - t)
            return true;
    }

    // Exclusive fullscreen may not report an exact monitor-sized rect, so for windows
    // without a title bar also trust the shell's D3D-fullscreen flag.
    QUERY_USER_NOTIFICATION_STATE st;
    return SUCCEEDED(SHQueryUserNotificationState(&st)) && st == QUNS_RUNNING_D3D_FULL_SCREEN;
}
bool ForegroundExcluded() {
    if (G.procExcl.empty() && G.classExcl.empty()) return false;
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    if (!G.classExcl.empty()) {
        wchar_t cls[128];
        if (GetClassNameW(fg, cls, 128) && InList(G.classExcl, Lower(cls))) return true;
    }
    if (!G.procExcl.empty() && InList(G.procExcl, Lower(ProcessNameOfWindow(fg)))) return true;
    return false;
}

bool VisibleTaskbarAt(POINT pt) {
    APPBARDATA abd = {};
    abd.cbSize = sizeof(abd);
    if (SHAppBarMessage(ABM_GETSTATE, &abd) & ABS_AUTOHIDE) return false;
    HWND h = WindowFromPoint(pt);
    if (!h) return false;
    HWND root = GetAncestor(h, GA_ROOT);
    wchar_t cls[64];
    if (!GetClassNameW(root ? root : h, cls, 64)) return false;
    return wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0;
}

// ---------------------------------------------------------------------------
// Monitors
// ---------------------------------------------------------------------------

UINT MonitorDpi(HMONITOR hm) {
    UINT x = 0, y = 0;
    if (SUCCEEDED(GetDpiForMonitor(hm, MDT_EFFECTIVE_DPI, &x, &y)) && x >= 72 && x <= 480) {
        return x;
    }

    HDC hdc = GetDC(nullptr);
    if (hdc) {
        int dpi = GetDeviceCaps(hdc, LOGPIXELSX);
        ReleaseDC(nullptr, hdc);
        if (dpi >= 72 && dpi <= 480) return (UINT)dpi;
    }
    return 96;
}

BOOL CALLBACK EnumMonProc(HMONITOR hm, HDC, LPRECT, LPARAM lp) {
    auto* v = reinterpret_cast<std::vector<MonInfo>*>(lp);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hm, &mi)) return TRUE;
    MonInfo m = {};
    m.h = hm;
    m.rc = mi.rcMonitor;
    m.primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
    m.dpi = MonitorDpi(hm);
    v->push_back(m);
    return TRUE;
}

bool OnAnyMonitor(LONG x, LONG y) {
    POINT p = {x, y};
    return MonitorFromPoint(p, MONITOR_DEFAULTTONULL) != nullptr;
}

void RebuildMonitors() {
    G.mons.clear();
    EnumDisplayMonitors(nullptr, nullptr, EnumMonProc, reinterpret_cast<LPARAM>(&G.mons));
    for (auto& m : G.mons) {
        const RECT& r = m.rc;
        m.shared[0] = OnAnyMonitor(r.left - 1, r.top) || OnAnyMonitor(r.left, r.top - 1) ||
                      OnAnyMonitor(r.left - 1, r.top - 1);
        m.shared[1] = OnAnyMonitor(r.right, r.top) || OnAnyMonitor(r.right - 1, r.top - 1) ||
                      OnAnyMonitor(r.right, r.top - 1);
        m.shared[2] = OnAnyMonitor(r.left - 1, r.bottom - 1) || OnAnyMonitor(r.left, r.bottom) ||
                      OnAnyMonitor(r.left - 1, r.bottom);
        m.shared[3] = OnAnyMonitor(r.right, r.bottom - 1) || OnAnyMonitor(r.right - 1, r.bottom) ||
                      OnAnyMonitor(r.right, r.bottom);
    }

    for (size_t i = 0; i < G.mons.size(); i++) {
        const MonInfo& m = G.mons[i];
        Wh_Log(L"monitor %u: rc=(%ld,%ld)-(%ld,%ld) size=%ldx%ld dpi=%u primary=%d "
               L"shared=[%d,%d,%d,%d]",
               (unsigned)i, m.rc.left, m.rc.top, m.rc.right, m.rc.bottom,
               m.rc.right - m.rc.left, m.rc.bottom - m.rc.top,
               m.dpi, (int)m.primary,
               (int)m.shared[0], (int)m.shared[1], (int)m.shared[2], (int)m.shared[3]);
    }

    G.curCorner = G.curMon = -1;
}

// ---------------------------------------------------------------------------
// Indicator
// ---------------------------------------------------------------------------

void ReleaseIndicatorDib() {
    if (G.indBmp) {
        if (G.indDC && G.indOldBmp) SelectObject(G.indDC, G.indOldBmp);
        DeleteObject(G.indBmp);
    }
    G.indBmp = nullptr;
    G.indBits = nullptr;
    G.indOldBmp = nullptr;
    G.indDibSize = 0;
}

void EnsureIndicatorDib(int size) {
    if (G.indBmp && G.indDibSize == size) return;
    ReleaseIndicatorDib();
    if (!G.indDC) G.indDC = CreateCompatibleDC(nullptr);
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size;
    bmi.bmiHeader.biHeight = -size;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    G.indBmp = CreateDIBSection(G.indDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (G.indBmp) {
        G.indBits = bits;
        G.indOldBmp = SelectObject(G.indDC, G.indBmp);
        G.indDibSize = size;
    } else {
        Wh_Log(L"CreateDIBSection failed");
        G.indDibSize = 0;
    }
}

static inline double EaseOutCubic(double x) {
    double inv = 1.0 - x;
    return 1.0 - inv * inv * inv;
}

static inline double Clamp01(double v) { return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v); }
static inline double Max2(double a, double b) { return a > b ? a : b; }
static inline double Mix(double a, double b, double u) { return a + (b - a) * u; }
static inline double EaseOutBack(double x) {
    const double c1 = 1.70158, c3 = c1 + 1.0;
    const double u = x - 1.0;
    return 1.0 + c3 * u * u * u + c1 * u * u;
}

void EnsureCornerLut(int size) {
    if (G.lutSize == size && G.lut.size() == (size_t)size * size) return;
    G.lut.resize((size_t)size * size);
    for (int ry = 0; ry < size; ry++) {
        const double dy = ry + 0.5;
        CornerPolar* row = G.lut.data() + (size_t)ry * size;
        for (int rx = 0; rx < size; rx++) {
            const double dx = rx + 0.5;
            row[rx].d = sqrt(dx * dx + dy * dy);
            row[rx].ang = atan2(dy, dx);
        }
    }
    G.lutSize = size;
}

// Renders one animation frame into the DIB. Everything is drawn in "corner space":
// dx/dy are inward distances from the screen corner and `ang` runs from 0 (along the
// horizontal edge) to PI/2 (along the vertical edge), so one formula serves all four
// corners. Each style yields coverage `a` (0..1), a brightness `lum` and a gradient
// position `u` that blends the primary colour into the secondary colour.
void RenderIndicator(int size) {
    if (size <= 0) return;
    EnsureIndicatorDib(size);
    if (!G.indBits || !G.indDC) return;
    EnsureCornerLut(size);

    uint32_t* px = (uint32_t*)G.indBits;
    memset(px, 0, (size_t)size * size * 4);

    const double TAU = 6.283185307179586;
    const double HALF_PI = 1.5707963267948966;
    const ULONGLONG now = GetTickCount64();

    double t = 0.0;        // ms since this animation started
    double raw = 1.0;      // linear progress 0..1
    double fadeOut = 1.0;  // 1 -> 0 while the indicator dissolves after you leave
    if (G.fading) {
        const double fe = (double)(now - G.fadeStart);
        t = G.fadeT + fe;
        raw = G.fadeRaw;
        fadeOut = 1.0 - Clamp01(fe / (double)kFadeMs);
        fadeOut *= fadeOut;
    } else if (G.pending && G.pendingDelay > 0) {
        t = (double)(now - G.pendingStart);
        raw = Clamp01(t / (double)G.pendingDelay);
    }
    const double p = EaseOutCubic(raw);
    const double fadeIn = Clamp01(t / 160.0);
    const double R = size * 0.98;
    const double th = size * 0.07 < 2.0 ? 2.0 : size * 0.07;
    const int style = G.indStyleCur;

    const bool flipX = (G.indCorner & 1) != 0;
    const bool flipY = (G.indCorner >> 1) != 0;

    const double r1 = GetRValue(G.indColor),  g1 = GetGValue(G.indColor),  b1 = GetBValue(G.indColor);
    const double r2 = GetRValue(G.indColor2), g2 = GetGValue(G.indColor2), b2 = GetBValue(G.indColor2);
    const double baseA = G.indOpacity / 100.0;

    // Ripple: three rings travelling outwards, offset by a third of a cycle.
    double rippleR[3], rippleA[3];
    for (int k = 0; k < 3; k++) {
        double ph = fmod(t / 750.0 + k / 3.0, 1.0);
        rippleR[k] = R * (0.12 + 0.88 * ph);
        rippleA[k] = 1.0 - ph;
    }
    const double rippleHalf = (th * 0.45 < 1.2) ? 1.2 : th * 0.45;

    // Orbit: three comets on concentric arcs, alternating direction.
    const double orbitFrac[3]  = {0.32, 0.54, 0.78};
    const double orbitSpeed[3] = {0.0040, -0.0029, 0.0021};   // rad per ms
    const double trailLen = 1.3;
    const double orbitW = th * 0.28 < 1.2 ? 1.2 : th * 0.28;
    const double sparkS = th * 0.4 < 2.2 ? 2.2 : th * 0.4;
    double orbitR[3], orbitPhi[3];
    for (int k = 0; k < 3; k++) {
        orbitR[k] = R * orbitFrac[k] * (0.4 + 0.6 * p);
        orbitPhi[k] = fmod(fabs(orbitSpeed[k]) * t + k * 1.3, HALF_PI + trailLen);
    }

    // Stars: a fixed scatter of four-point stars that twinkle in one by one.
    const int kStars = 8;
    double starX[8], starY[8], starSz[8], starSc[8];
    for (int i = 0; i < kStars; i++) {
        const double sa = HALF_PI * fmod(i * 0.618034 + 0.11, 1.0);
        const double sr = R * (0.22 + 0.68 * fmod(i * 0.41421 + 0.17, 1.0));
        starX[i] = sr * cos(sa);
        starY[i] = sr * sin(sa);
        starSz[i] = th * (1.3 + 1.6 * fmod(i * 0.37, 1.0));
        starSc[i] = Clamp01(p * 1.6 - i * 0.09) * (0.65 + 0.35 * sin(t * 0.0065 + i * 2.3));
    }

    // Radar: the sweep angle and three blips that light up as the beam passes.
    const double radarSpan = 0.95;
    const double radarScale = 0.5 + 0.5 * p;
    const double radarPsi = fmod(t * 0.0028, HALF_PI + radarSpan);
    const double blipAng[3] = {0.35, 0.95, 1.30};
    const double blipRad[3] = {0.45, 0.72, 0.30};
    double blipX[3], blipY[3];
    for (int k = 0; k < 3; k++) {
        blipX[k] = R * blipRad[k] * radarScale * cos(blipAng[k]);
        blipY[k] = R * blipRad[k] * radarScale * sin(blipAng[k]);
    }

    // Liquid: three bubbles rising through the fill.
    double bubX[3], bubY[3], bubR[3], bubA[3];
    for (int k = 0; k < 3; k++) {
        const double ph = fmod(t / 1500.0 + k * 0.37, 1.0);
        const double ba = (k + 0.6) * 0.42;
        const double rb = R * 0.81 * p * ph;
        bubX[k] = rb * cos(ba);
        bubY[k] = rb * sin(ba);
        bubR[k] = th * (0.3 + 0.15 * k);
        bubA[k] = (1.0 - ph) * 0.8;
    }

    for (int y = 0; y < size; y++) {
        const int ry = flipY ? (size - 1 - y) : y;
        const double dy = ry + 0.5;
        const CornerPolar* lutRow = G.lut.data() + (size_t)ry * size;
        uint32_t* row = px + (size_t)y * size;
        for (int x = 0; x < size; x++) {
            const int rx = flipX ? (size - 1 - x) : x;
            const double dx = rx + 0.5;
            const double d = lutRow[rx].d;
            if (d > R + 4.0 && style != IND_FOLD) continue;
            const double ang = lutRow[rx].ang;
            double a = 0.0, lum = 1.0, u = 0.0;

            switch (style) {
            case IND_AURORA: {
                // Flowing curtains of light fanning out of the corner.
                const double dn = d / R;
                const double reach = 0.6 + 0.4 * p;
                if (dn > reach) continue;
                const double f = 1.0 - dn / reach;
                const double env = f * sqrt(f);
                const double w1 = 0.5 + 0.5 * sin(ang * 7.0 + 2.2 * sin(dn * 5.5 - t * 0.0021) - t * 0.0024);
                const double w2 = 0.5 + 0.5 * sin(ang * 4.0 - dn * 4.0 + t * 0.0017);
                const double bands = Clamp01((w1 * 0.65 + w2 * 0.35) * 1.5 - 0.25);
                const double edge = (exp(-dx / (R * 0.05)) + exp(-dy / (R * 0.05))) * 0.4 * f;
                const double core = exp(-dn * 5.0);
                a = env * (0.25 + 0.95 * bands) * (0.5 + 0.5 * p) + edge * p + core * 0.6 * p;
                u = 0.5 + 0.5 * sin(ang * 2.0 + dn * 3.0 - t * 0.0016);
                lum = 0.95 + 0.4 * bands;
                break;
            }

            case IND_NEON: {
                // Glowing light lines that race out along both screen edges.
                const double len = R * (0.15 + 0.85 * p);
                const double off = 2.0 + th * 0.15;
                double best = 0.0, bu = 0.0;
                for (int e = 0; e < 2; e++) {
                    const double along = e ? dy : dx;
                    const double across = (e ? dx : dy) - off;
                    if (along > len + th * 3.0) continue;
                    const double prof = 0.9 * Clamp01(2.0 - fabs(across)) + 0.6 * exp(-fabs(across) / (th * 1.1));
                    double tail = 0.3 + 0.7 * Clamp01(1.0 - along / (len + 1e-6));
                    tail *= 1.0 + 0.18 * sin(along * 0.16 - t * 0.011);
                    const double endMask = Clamp01((len - along) / (th * 1.5) + 0.5);
                    double v = prof * tail * endMask;
                    const double ds2 = (along - len) * (along - len) + across * across;
                    v += 0.9 * exp(-ds2 / (2.0 * sparkS * sparkS));
                    if (v > best) { best = v; bu = along / R; }
                }
                const double bloom = exp(-d / (R * 0.28)) * 0.35 * p;
                a = best + bloom;
                u = bu;
                lum = 1.0 + 0.3 * Clamp01(best - 0.6);
                break;
            }

            case IND_ORB: {
                // A glass bubble that springs into the corner.
                const double r = R * 0.64 * EaseOutBack(raw) * (1.0 + 0.018 * sin(t * TAU / 1100.0));
                if (r < 0.5) continue;
                const double q = d / r;
                if (q > 1.7) continue;
                if (d <= r) {
                    const double fres = pow(q, 5.0);
                    const double rim = Clamp01(1.5 - fabs(d - r));
                    const double hx = r * 0.42, hy = r * 0.42, hs = r * 0.13;
                    const double hd2 = (dx - hx) * (dx - hx) + (dy - hy) * (dy - hy);
                    const double spec = exp(-hd2 / (2.0 * hs * hs));
                    const double ring2 = Clamp01(1.0 - fabs(d - r * 0.8) / 1.5) * 0.18;
                    a = 0.14 + 0.12 * (1.0 - q) + 0.40 * fres + 0.85 * rim + 0.9 * spec + ring2;
                    u = q;
                    lum = 1.0 + 0.5 * spec + 0.2 * rim;
                } else {
                    a = exp(-(d - r) / (th * 1.8)) * 0.30;
                    u = 1.0;
                }
                break;
            }

            case IND_ORBIT: {
                // Comets circling the corner on thin arcs.
                double v = 0.0, vu = 0.0;
                for (int k = 0; k < 3; k++) {
                    const double rk = orbitR[k];
                    const double dd = fabs(d - rk);
                    if (dd > orbitW + th * 1.6) continue;
                    const double aa = orbitSpeed[k] > 0 ? ang : HALF_PI - ang;
                    const double delta = orbitPhi[k] - aa;          // distance behind the head
                    const double line = Clamp01(orbitW + 0.5 - dd);
                    double val = line * 0.14;                       // faint track
                    if (delta >= 0.0 && delta < trailLen) {
                        const double fall = 1.0 - delta / trailLen;
                        val = Max2(val, line * fall * sqrt(fall));
                    }
                    if (fabs(delta) < 0.5) {
                        const double arc = delta * rk;
                        val = Max2(val, exp(-(arc * arc + dd * dd) / (2.0 * sparkS * sparkS)));
                    }
                    if (val > v) { v = val; vu = k / 2.0; }
                }
                const double cs = R * 0.05;
                v += exp(-d * d / (2.0 * cs * cs)) * 0.6 * p;
                a = v;
                u = vu;
                lum = 1.0 + 0.2 * Clamp01(v - 0.7);
                break;
            }

            case IND_BLOOM: {
                // Two counter-rotating layers of petals opening out of the corner.
                const double rot = t * 0.00055;
                const double open = R * (0.18 + 0.82 * p);
                const double lobe = 0.5 + 0.5 * cos(12.0 * (ang - 0.2618 - rot));
                const double rp = open * (0.42 + 0.58 * pow(lobe, 0.9));
                const double lobe2 = 0.5 + 0.5 * cos(12.0 * (ang - 0.5236 + rot * 1.3));
                const double rp2 = open * 0.55 * (0.42 + 0.58 * pow(lobe2, 0.9));
                double v = 0.0, outline = 0.0;
                if (d < rp + 1.5) {
                    outline = Clamp01(1.3 - fabs(d - rp)) * 0.85;
                    v = Clamp01(rp - d + 0.5) * (0.16 + 0.40 * (1.0 - d / rp)) + outline;
                }
                if (d < rp2 + 1.5) {
                    const double o2 = Clamp01(1.3 - fabs(d - rp2)) * 0.7;
                    v = Max2(v, Clamp01(rp2 - d + 0.5) * (0.20 + 0.40 * (1.0 - d / rp2)) + o2);
                }
                a = v;
                u = Clamp01(d / R);
                lum = 1.0 + 0.25 * outline;
                break;
            }

            case IND_GROW: {
                // Distinct final pose: a filled quarter-disc with a bright gradient
                // rim and a soft inner glow. NOT a bare arc, and NOT a thin ring.
                const double rad = R * p;
                if (rad < 0.5) continue;
                const double q = d / rad;
                const double rim = Clamp01(1.6 - fabs(d - rad));          // edge band
                const double body = Clamp01(rad - d + 0.5);               // inside fill
                const double core = exp(-d / (R * 0.16)) * 0.55;          // soft centre glow
                a = body * (0.30 + 0.30 * (1.0 - q)) + rim * 0.9 + core * p;
                u = Clamp01(q);                                           // radial gradient
                lum = 1.0 + 0.35 * rim + 0.15 * (1.0 - q);
                break;
            }

            case IND_PLASMA: {
                // Classic KDE Plasma screen-edge glow: a soft, diffuse radial bloom
                // out of the corner, thin bright highlights hugging both edges, a
                // bright corner core and a gentle breathing pulse. No hard outlines.
                const double breathe = 0.90 + 0.10 * sin(t * TAU / 1000.0);

                // Soft radial bloom fanning out of the corner, growing with progress.
                const double bloomR = R * (0.42 + 0.58 * p);
                const double bloom = exp(-(d * d) / (2.0 * bloomR * bloomR * 0.30));

                // Wider, fainter halo that fades in over the dwell.
                const double haloR = R * (0.60 + 0.40 * p);
                const double halo = exp(-(d * d) / (2.0 * haloR * haloR * 0.28)) * 0.32 * p;

                // Thin, bright highlight lines running along both screen edges.
                const double edgeW = th * (0.9 + 0.6 * p);
                const double along = exp(-d / (R * 0.60));
                const double edgeX = exp(-dy / edgeW) * along;   // horizontal edge highlight
                const double edgeY = exp(-dx / edgeW) * along;   // vertical edge highlight
                const double edge = (edgeX + edgeY) * (0.55 + 0.45 * p);

                // Very bright core right in the corner.
                const double core = exp(-d / (R * 0.10)) * (0.70 + 0.30 * p);

                // One soft outward confirm pulse early in the dwell.
                double wave = 0.0;
                if (raw < 0.85) {
                    const double ph = raw / 0.85;
                    const double wr = R * (0.12 + 0.88 * EaseOutCubic(ph));
                    const double dw = fabs(d - wr);
                    wave = Clamp01(1.0 - dw / (R * 0.16)) * (1.0 - ph) * 0.45;
                }

                a = bloom * 0.50 * breathe + halo + edge * 0.9 + core * 0.8 + wave;
                u = Clamp01(0.45 * (d / (bloomR + 1e-6)) + 0.55 * (ang / HALF_PI));
                lum = 1.0 + 0.45 * edge + 0.25 * core + 0.20 * wave;
                break;
            }

            case IND_GLOW: {
                const double breathe = 0.88 + 0.12 * sin(t * TAU / 900.0);
                const double Rg = R * (0.55 + 0.45 * p);
                const double g = 1.0 - d / Rg;
                if (g <= 0.0) continue;
                a = g * g * (0.45 + 0.55 * p) * breathe;
                u = Clamp01(d / Rg);
                lum = 1.0 + 0.25 * g;
                break;
            }

            case IND_SPIRAL: {
                // Slowly turning spiral arms of light, like a galaxy.
                const double dn = d / R;
                const double reach = 0.55 + 0.45 * p;
                if (dn > reach) continue;
                const double f = 1.0 - dn / reach;
                const double env = pow(f, 0.8);
                const double ph = 6.0 * ang + 4.2 * log(d + 6.0) - t * 0.0034;
                const double arms = pow(0.5 + 0.5 * cos(ph), 1.8);
                const double core = exp(-dn * 7.0) * 0.9 * p;
                a = env * (0.12 + 1.2 * arms) * (0.5 + 0.5 * p) + core;
                u = dn * 1.1 + 0.25 * sin(ph);
                lum = 0.95 + 0.45 * arms;
                break;
            }

            case IND_RADAR: {
                // A sweep beam crossing faint range rings and lighting up blips.
                const double Rr = R * radarScale;
                if (d > Rr + 2.0) continue;
                double rings = 0.0;
                for (int k = 1; k <= 3; k++)
                    rings = Max2(rings, Clamp01(1.0 - fabs(d - R * 0.33 * k * radarScale)) * 0.22);
                const double delta = radarPsi - ang;
                double beam = 0.0;
                if (delta >= 0.0 && delta < radarSpan) {
                    const double q2 = 1.0 - delta / radarSpan;
                    beam = q2 * q2 * 0.6;
                }
                const double lead = Clamp01(1.5 - fabs(delta * d)) * 0.9;
                double blip = 0.0;
                for (int k = 0; k < 3; k++) {
                    const double bd = radarPsi - blipAng[k];
                    if (bd < 0.0 || bd >= 2.4) continue;
                    const double ddx = dx - blipX[k], ddy = dy - blipY[k];
                    blip = Max2(blip, Clamp01(th * 0.45 + 0.5 - sqrt(ddx * ddx + ddy * ddy)) * exp(-bd * 2.2));
                }
                a = Max2(Max2(rings, beam), Max2(lead, blip));
                u = Clamp01(d / R);
                lum = 1.0 + 0.3 * lead;
                break;
            }

            case IND_LIQUID: {
                // Liquid rising out of the corner with a rippling surface and a few bubbles.
                const double wamp = R * 0.028 * (1.0 - 0.4 * p);
                const double surf = R * 0.9 * p + wamp * sin(ang * 6.0 - t * 0.006) +
                                    0.6 * wamp * sin(ang * 3.2 + t * 0.0035);
                if (surf < 1.0) continue;
                const double dd = d - surf;
                if (dd > 3.0) continue;
                double body = 0.0;
                if (dd < 0.5) {
                    const double q = d / surf;
                    body = Clamp01(0.5 - dd) * (0.20 + 0.28 * q * q);
                }
                const double line = Clamp01(1.4 - fabs(dd)) * 0.9;
                const double glint = Clamp01(1.2 - fabs(dd + th * 0.9)) * 0.35 *
                                     (0.5 + 0.5 * sin(ang * 3.0 - t * 0.004));
                double bub = 0.0;
                if (dd < 0.0) {
                    for (int k = 0; k < 3; k++) {
                        const double ddx = dx - bubX[k], ddy = dy - bubY[k];
                        bub = Max2(bub, Clamp01(1.1 - fabs(sqrt(ddx * ddx + ddy * ddy) - bubR[k])) * bubA[k]);
                    }
                }
                a = body + line + glint + bub;
                u = Clamp01(d / surf);
                lum = 1.0 + 0.3 * line;
                break;
            }

            case IND_STARS: {
                // Four-point stars that twinkle into view.
                double v = 0.0;
                for (int i = 0; i < kStars; i++) {
                    if (starSc[i] <= 0.01) continue;
                    const double sz = starSz[i] * starSc[i];
                    const double sx = dx - starX[i], sy = dy - starY[i];
                    const double ax = fabs(sx), ay = fabs(sy);
                    if (ax > sz * 2.6 || ay > sz * 2.6) continue;
                    const double arm = exp(-ax / (sz * 0.08)) * exp(-ay / (sz * 0.85)) +
                                       exp(-ay / (sz * 0.08)) * exp(-ax / (sz * 0.85));
                    const double core = exp(-(sx * sx + sy * sy) / (2.0 * sz * sz * 0.06));
                    v = Max2(v, Max2(arm * 0.85, core));
                }
                if (v <= 0.003) continue;
                a = v;
                u = Clamp01(d / R);
                lum = 1.0 + 0.3 * Clamp01(v - 0.7);
                break;
            }

            case IND_METEOR: {
                // Meteors streaking in towards the corner along evenly spaced paths.
                const double sec = HALF_PI / 6.0;
                const double idx = floor(ang / sec);
                const double angm = (idx + 0.5) * sec + 0.07 * sin(idx * 3.1 + 1.0);
                const double perp = d * fabs(sin(ang - angm));
                const double ph = fmod(t / 1100.0 + idx * 0.37, 1.0);
                const double rh = R * (1.05 - 0.95 * ph);
                const double Lt = R * 0.38;
                const double s = d - rh;
                double v = 0.0;
                if (s >= 0.0 && s < Lt) {
                    const double tl = 1.0 - s / Lt;
                    v = Clamp01(1.5 - perp) * tl * tl + 0.18 * exp(-perp / (th * 0.8)) * tl;
                }
                v = Max2(v, exp(-(s * s + perp * perp) / (2.0 * sparkS * sparkS)));
                v *= Clamp01(ph / 0.1) * Clamp01((1.0 - ph) / 0.12);
                const double cs = R * 0.05;
                v += exp(-d * d / (2.0 * cs * cs)) * 0.5 * p;
                a = v;
                u = Clamp01(d / R);
                lum = 1.0 + 0.25 * Clamp01(v - 0.7);
                break;
            }

            case IND_RIPPLE: {
                for (int k = 0; k < 3; k++) {
                    double ra = Clamp01(rippleHalf + 0.5 - fabs(d - rippleR[k])) * rippleA[k];
                    if (ra > a) a = ra;
                }
                double core = Clamp01(R * 0.16 * (0.4 + 0.6 * p) + 0.5 - d);
                if (core > a) a = core;
                u = Clamp01(d / R);
                break;
            }

            case IND_RING: {
                // Distinct final pose: a completed glowing ring with a bright head
                // spark and a soft inner fill — clearly different from GROW's disc.
                const double Rr = R * 0.62;
                const double half = th * 0.5;
                const double dd = fabs(d - Rr);
                // faint inner disc so it never looks like a bare arc
                a = Clamp01(Rr - half + 0.5 - d) * 0.10 * raw;
                if (dd < half + 1.0) {
                    const double cov = Clamp01(half + 0.5 - dd);
                    const double sweep = raw * HALF_PI;
                    const double edge = Clamp01((sweep - ang) * Rr + 0.5);
                    const double v = cov * (0.20 + 0.80 * edge);
                    if (v > a) a = v;
                }
                // head spark at the sweep end
                if (raw > 0.02 && raw < 0.995) {
                    const double headA = raw * HALF_PI;
                    const double hx2 = Rr * cos(headA), hy2 = Rr * sin(headA);
                    const double hs2 = (dx - hx2) * (dx - hx2) + (dy - hy2) * (dy - hy2);
                    const double spark = exp(-hs2 / (2.0 * sparkS * sparkS)) * 0.9;
                    if (spark > a) a = spark;
                }
                // full ring highlight once complete
                if (raw > 0.98 && dd < half + 1.0) {
                    const double cov2 = Clamp01(half + 0.5 - dd);
                    const double full = cov2 * 0.9 * (raw - 0.98) / 0.02;
                    if (full > a) a = full;
                }
                u = Clamp01(ang / HALF_PI);
                lum = 1.0 + 0.4 * Clamp01(a - 0.7);
                break;
            }

            case IND_FOLD: {
                const double s2 = dx + dy;
                const double L = R * 0.85 * p;
                if (L < 0.5) continue;
                const double distLine = (L - s2) / 1.41421356;
                if (distLine > -0.5) {
                    a = Clamp01(distLine + 0.5);
                    const double k = Clamp01(1.0 - (L - s2) / L);
                    lum = 0.65 + 0.45 * k;
                    u = k;
                } else {
                    const double sd = -distLine, sw = R * 0.22;
                    if (sd >= sw) continue;
                    const double q = 1.0 - sd / sw;
                    a = q * q * 0.45;
                    lum = 0.0;
                }
                break;
            }

            case IND_PULSE: {
                const double beat = 1.0 + 0.14 * sin(t * TAU / 520.0);
                const double r = R * (0.28 + 0.42 * p) * beat;
                a = Clamp01(r + 0.5 - d) * (0.4 + 0.6 * p);
                const double halo = Clamp01(1.0 - fabs(d - r * 1.3) / (th * 1.2)) * 0.4;
                if (halo > a) a = halo;
                u = Clamp01(d / R);
                break;
            }

            default:
                continue;
            }

            const BYTE alpha = (BYTE)(Clamp01(baseA * a * fadeIn * fadeOut) * 255.0 + 0.5);
            if (!alpha) continue;
            u = Clamp01(u);
            const double cr = Mix(r1, r2, u) * lum;
            const double cg = Mix(g1, g2, u) * lum;
            const double cb = Mix(b1, b2, u) * lum;
            const uint32_t R8 = (uint32_t)(cr > 255.0 ? 255.0 : cr + 0.5);
            const uint32_t G8 = (uint32_t)(cg > 255.0 ? 255.0 : cg + 0.5);
            const uint32_t B8 = (uint32_t)(cb > 255.0 ? 255.0 : cb + 0.5);
            // 32-bit DIB is 0xAARRGGBB and UpdateLayeredWindow wants premultiplied colour.
            const uint32_t pr = (R8 * alpha + 127) / 255;
            const uint32_t pg = (G8 * alpha + 127) / 255;
            const uint32_t pb = (B8 * alpha + 127) / 255;
            row[x] = ((uint32_t)alpha << 24) | (pr << 16) | (pg << 8) | pb;
        }
    }
    GdiFlush();
}

bool IsShellBandWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    HWND shell = GetShellWindow();
    if (!shell) return true;
    DWORD owner = 0, shellPid = 0;
    if (!GetWindowThreadProcessId(hwnd, &owner) || !owner) return false;
    GetWindowThreadProcessId(shell, &shellPid);
    return owner == shellPid;
}

HWND FindBandWindow() {
    if (G.failedBand && !IsWindow(G.failedBand)) G.failedBand = nullptr;
    if (G.watchedBand && !IsWindow(G.watchedBand)) G.watchedBand = nullptr;
    for (HWND hwnd = FindWindowExW(nullptr, nullptr, kBandClass, nullptr);
         hwnd; hwnd = FindWindowExW(nullptr, hwnd, kBandClass, nullptr)) {
        if (hwnd == G.failedBand || !IsShellBandWindow(hwnd)) continue;
        return hwnd;
    }
    return nullptr;
}

HWND ResolveDrawTarget() {
    if (!G.drawAboveTaskbar) return G.indicator;
    if (G.bandHwnd && G.bandHwnd != G.failedBand && IsShellBandWindow(G.bandHwnd)) {
        return G.bandHwnd;
    }
    ULONGLONG now = GetTickCount64();
    if (now - G.lastBandLookup < 1000) return G.indicator;
    G.lastBandLookup = now;
    if (G.failedBand && now - G.failedBandAt >= 30000) {
        G.failedBand = nullptr;
        G.failedBandAt = 0;
    }
    G.bandHwnd = FindBandWindow();
    if (!G.bandHwnd) return G.indicator;
    if (G.watchedBand != G.bandHwnd) {
        if (PostMessageW(G.bandHwnd, WM_APP_BAND_WATCH, (WPARAM)GetCurrentProcessId(), 0)) {
            G.watchedBand = G.bandHwnd;
        }
    }
    return G.bandHwnd;
}

void ShowWindowTarget(HWND hwnd, bool show, bool raiseTopmost) {
    if (!hwnd) return;
    if (hwnd == G.indicator) {
        UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                     (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW) |
                     (raiseTopmost ? 0 : SWP_NOZORDER);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, flags);
    } else {
        UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS |
                     (show ? SWP_SHOWWINDOW : (SWP_HIDEWINDOW | SWP_NOZORDER)) |
                     (raiseTopmost ? 0 : SWP_NOZORDER);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, flags);
    }
}

void SwitchDrawTarget(HWND target) {
    if (!target || target == G.drawHwnd) return;
    HWND old = G.drawHwnd;
    G.drawHwnd = target;
    G.drawShown = false;
    if (old) ShowWindowTarget(old, false, false);
}

void PushIndicatorToScreen(bool raiseTopmost) {
    if (!G.indicator || !G.indDC || G.indDibSize <= 0) return;
    POINT src = {0, 0};
    SIZE sz = {G.indDibSize, G.indDibSize};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

    HWND target = ResolveDrawTarget();
    BOOL ok = target ? UpdateLayeredWindow(target, nullptr, &G.indPos, &sz, G.indDC, &src, 0, &bf, ULW_ALPHA) : FALSE;
    if (!ok && target && target != G.indicator) {
        Wh_Log(L"Drawing in explorer band window failed (%u), falling back to overlay", GetLastError());
        G.failedBand = target;
        G.failedBandAt = GetTickCount64();
        G.bandHwnd = nullptr;
        target = G.indicator;
        ok = UpdateLayeredWindow(target, nullptr, &G.indPos, &sz, G.indDC, &src, 0, &bf, ULW_ALPHA);
    }
    if (ok && target) {
        SwitchDrawTarget(target);
        if (!G.drawShown || raiseTopmost) {
            ShowWindowTarget(target, true, raiseTopmost);
            G.drawShown = true;
            if (raiseTopmost) G.lastTopmostTick = GetTickCount64();
        }
    }
}

struct IndicatorLayout { int pixelSize; LONG insetPx; };

IndicatorLayout ComputeIndicatorLayout(const MonInfo& mi) {
    IndicatorLayout L{};
    L.pixelSize = (int)((LONGLONG)G.indSize * mi.dpi / 96);
    if (L.pixelSize < 16) L.pixelSize = 16;
    if (L.pixelSize > 400) L.pixelSize = 400;
    L.insetPx = (LONG)((LONGLONG)G.edgeInset * mi.dpi / 96);
    if (L.insetPx < 0) L.insetPx = 0;
    return L;
}

void PlaceIndicator(const MonInfo& mi, int corner, int pixelSize, LONG insetPx) {
    G.indPos.x = (corner & 1) ? mi.rc.right - pixelSize - insetPx : mi.rc.left + insetPx;
    G.indPos.y = (corner >> 1) ? mi.rc.bottom - pixelSize - insetPx : mi.rc.top + insetPx;
}

void ShowIndicator(int corner, int mon) {
    if (!G.indicator || mon < 0 || mon >= (int)G.mons.size()) return;
    const MonInfo& mi = G.mons[mon];
    IndicatorLayout L = ComputeIndicatorLayout(mi);
    G.indCorner = corner;
    G.indMon = mon;
    G.fading = false;
    G.indVisible = true;
    RenderIndicator(L.pixelSize);
    PlaceIndicator(mi, corner, L.pixelSize, L.insetPx);
    PushIndicatorToScreen(true);
    SetTimer(G.hwnd, TIMER_ANIM, 15, nullptr);
}

void UpdateIndicator() {
    if (G.indMon < 0 || G.indMon >= (int)G.mons.size()) return;
    const MonInfo& mi = G.mons[G.indMon];
    IndicatorLayout L = ComputeIndicatorLayout(mi);
    PlaceIndicator(mi, G.indCorner, L.pixelSize, L.insetPx);
    RenderIndicator(L.pixelSize);
    const bool raiseTopmost = (GetTickCount64() - G.lastTopmostTick) >= 250;
    PushIndicatorToScreen(raiseTopmost);
}

void HideIndicator() {
    if (G.drawHwnd) ShowWindowTarget(G.drawHwnd, false, false);
    if (G.indicator && G.drawHwnd != G.indicator) ShowWindowTarget(G.indicator, false, false);
    G.drawShown = false;
    G.indVisible = false;
    G.fading = false;
}

// Cancels a running dwell. If the indicator is on screen it dissolves smoothly
// instead of vanishing.
void CancelDwell() {
    if (G.hwnd) KillTimer(G.hwnd, TIMER_DWELL);
    if (G.pending && G.indVisible && G.hwnd) {
        const ULONGLONG now = GetTickCount64();
        const double t = (double)(now - G.pendingStart);
        G.fadeT = t;
        G.fadeRaw = G.pendingDelay > 0 ? Clamp01(t / (double)G.pendingDelay) : 1.0;
        G.fadeStart = now;
        G.fading = true;          // the animation timer keeps running until it ends
    } else {
        if (G.hwnd) KillTimer(G.hwnd, TIMER_ANIM);
        HideIndicator();
    }
    G.pending = false;
}

// Hard stop of every animation (settings reload, display change, shutdown).
void StopAllAnimations() {
    G.fading = false;
    G.pending = false;
    if (G.hwnd) {
        KillTimer(G.hwnd, TIMER_DWELL);
        KillTimer(G.hwnd, TIMER_ANIM);
    }
    HideIndicator();
}

LRESULT CALLBACK IndicatorProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_ERASEBKGND: return 1;
        case WM_NCHITTEST: return HTTRANSPARENT;
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(h, &ps);
            EndPaint(h, &ps);
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

// ---------------------------------------------------------------------------
// Actions
// ---------------------------------------------------------------------------

template <typename T>
struct ComPtr {
    T* p = nullptr;
    ComPtr() = default;
    ~ComPtr() { if (p) p->Release(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    T** put() { if (p) { p->Release(); p = nullptr; } return &p; }
    T* operator->() const { return p; }
    explicit operator bool() const { return p != nullptr; }
};

std::wstring ReplaceEnvVarI(std::wstring s, const wchar_t* from, const wchar_t* to) {
    std::wstring low = Lower(s);
    std::wstring needle = Lower(from);
    size_t pos = 0;
    while ((pos = low.find(needle, pos)) != std::wstring::npos) {
        s.replace(pos, needle.size(), to);
        low.replace(pos, needle.size(), to);
        pos += wcslen(to);
    }
    return s;
}

bool ShellExecuteViaExplorer(const std::wstring& target, const std::wstring& arguments) {
    ComPtr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_IShellWindows, reinterpret_cast<void**>(windows.put()))) ||
        !windows) {
        return false;
    }

    VARIANT empty;
    VariantInit(&empty);
    long found = 0;
    ComPtr<IDispatch> desktop;
    if (windows->FindWindowSW(&empty, &empty, SWC_DESKTOP, &found,
                              SWFO_NEEDDISPATCH, desktop.put()) != S_OK || !desktop) {
        return false;
    }

    ComPtr<IServiceProvider> provider;
    ComPtr<IShellBrowser> browser;
    ComPtr<IShellView> view;
    ComPtr<IDispatch> background;
    ComPtr<IShellFolderViewDual> folderView;
    ComPtr<IDispatch> application;
    ComPtr<IShellDispatch2> shell;

    if (FAILED(desktop->QueryInterface(IID_IServiceProvider, reinterpret_cast<void**>(provider.put()))) ||
        !provider ||
        FAILED(provider->QueryService(SID_STopLevelBrowser, IID_IShellBrowser,
                                      reinterpret_cast<void**>(browser.put()))) ||
        !browser ||
        FAILED(browser->QueryActiveShellView(view.put())) || !view ||
        FAILED(view->GetItemObject(SVGIO_BACKGROUND, IID_IDispatch,
                                   reinterpret_cast<void**>(background.put()))) ||
        !background ||
        FAILED(background->QueryInterface(IID_IShellFolderViewDual,
                                          reinterpret_cast<void**>(folderView.put()))) ||
        !folderView ||
        FAILED(folderView->get_Application(application.put())) || !application ||
        FAILED(application->QueryInterface(IID_IShellDispatch2,
                                           reinterpret_cast<void**>(shell.put()))) ||
        !shell) {
        return false;
    }

    BSTR file = SysAllocString(target.c_str());
    VARIANT args;
    VariantInit(&args);
    if (!arguments.empty()) {
        args.vt = VT_BSTR;
        args.bstrVal = SysAllocString(arguments.c_str());
        if (!args.bstrVal) {
            SysFreeString(file);
            return false;
        }
    }
    VARIANT show;
    VariantInit(&show);
    show.vt = VT_I4;
    show.lVal = SW_SHOWNORMAL;

    DWORD explorerPid = 0;
    if (HWND sh = GetShellWindow()) {
        GetWindowThreadProcessId(sh, &explorerPid);
        if (explorerPid) AllowSetForegroundWindow(explorerPid);
    }

    HRESULT hr = file ? shell->ShellExecute(file, args, empty, empty, show) : E_OUTOFMEMORY;
    SysFreeString(file);
    VariantClear(&args);
    return SUCCEEDED(hr);
}

void RunCommand(const std::wstring& raw) {
    std::wstring cmd = Trim(raw);
    if (cmd.empty()) return;

    BOOL wow64 = FALSE;
    if (IsWow64Process(GetCurrentProcess(), &wow64) && wow64) {
        cmd = ReplaceEnvVarI(cmd, L"%ProgramFiles%", L"%ProgramW6432%");
        cmd = ReplaceEnvVarI(cmd, L"%CommonProgramFiles%", L"%CommonProgramW6432%");
    }

    wchar_t exp[4096];
    DWORD n = ExpandEnvironmentStringsW(cmd.c_str(), exp, ARRAYSIZE(exp));
    if (n > 0 && n <= ARRAYSIZE(exp)) cmd = exp;

    std::wstring file, args;
    if (cmd[0] == L'"') {
        size_t e = cmd.find(L'"', 1);
        if (e == std::wstring::npos) file = cmd.substr(1);
        else { file = cmd.substr(1, e - 1); args = Trim(cmd.substr(e + 1)); }
    } else {
        size_t sp = cmd.find(L' ');
        file = cmd.substr(0, sp);
        if (sp != std::wstring::npos) args = Trim(cmd.substr(sp + 1));
    }

    if (!ShellExecuteViaExplorer(file, args)) {
        ShellExecuteW(nullptr, L"open", file.c_str(), args.empty() ? nullptr : args.c_str(),
                      nullptr, SW_SHOWNORMAL);
    }
}

void ForegroundSysCommand(bool toggleMax) {
    HWND fg = GetForegroundWindow();
    if (!fg) return;
    wchar_t cls[128];
    if (!GetClassNameW(fg, cls, 128) || IsShellClass(cls)) return;
    if (toggleMax) {
        if (!(GetWindowLongPtrW(fg, GWL_STYLE) & WS_MAXIMIZEBOX)) return;
        PostMessageW(fg, WM_SYSCOMMAND, IsZoomed(fg) ? SC_RESTORE : SC_MAXIMIZE, 0);
    } else {
        PostMessageW(fg, WM_SYSCOMMAND, SC_MINIMIZE, 0);
    }
}

void TapStartMenu() {
    INPUT in[2] = {};
    for (int i = 0; i < 2; i++) {
        in[i].type = INPUT_KEYBOARD;
        in[i].ki.wVk = VK_LWIN;
        in[i].ki.wScan = (WORD)MapVirtualKeyW(VK_LWIN, MAPVK_VK_TO_VSC);
        in[i].ki.dwFlags = KEYEVENTF_EXTENDEDKEY | (i ? KEYEVENTF_KEYUP : 0);
    }
    SendInput(1, &in[0], sizeof(INPUT));
    Sleep(30);
    SendInput(1, &in[1], sizeof(INPUT));
}

void ExecuteAction(const CornerCfg& c) {
    bool keyAction = c.action != ACT_NONE && c.action != ACT_LAUNCH && c.action != ACT_LOCK &&
                     c.action != ACT_MINIMIZE_ACTIVE && c.action != ACT_TOGGLE_MAXIMIZE;
    if (keyAction && ModifiersHeld()) return;

    switch (c.action) {
        case ACT_SHOW_DESKTOP: SendChord({VK_LWIN}, 'D'); break;
        case ACT_TASK_VIEW: SendChord({VK_LWIN}, VK_TAB); break;
        case ACT_NEXT_DESKTOP: SendChord({VK_LWIN, VK_CONTROL}, VK_RIGHT); break;
        case ACT_PREV_DESKTOP: SendChord({VK_LWIN, VK_CONTROL}, VK_LEFT); break;
        case ACT_NEW_DESKTOP: SendChord({VK_LWIN, VK_CONTROL}, 'D'); break;
        case ACT_CLOSE_DESKTOP: SendChord({VK_LWIN, VK_CONTROL}, VK_F4); break;
        case ACT_MINIMIZE_ALL: SendChord({VK_LWIN}, 'M'); break;
        case ACT_RESTORE_ALL: SendChord({VK_LWIN, VK_SHIFT}, 'M'); break;
        case ACT_MINIMIZE_ACTIVE: ForegroundSysCommand(false); break;
        case ACT_TOGGLE_MAXIMIZE: ForegroundSysCommand(true); break;
        case ACT_LAUNCH: RunCommand(c.command); break;
        case ACT_START: TapStartMenu(); break;
        case ACT_LOCK: LockWorkStation(); break;
        case ACT_VOL_UP:
            for (int i = 0; i < c.volumeSteps; i++) SendChord({}, VK_VOLUME_UP);
            break;
        case ACT_VOL_DOWN:
            for (int i = 0; i < c.volumeSteps; i++) SendChord({}, VK_VOLUME_DOWN);
            break;
        case ACT_VOL_MUTE: SendChord({}, VK_VOLUME_MUTE); break;
        case ACT_PLAY_PAUSE: SendChord({}, VK_MEDIA_PLAY_PAUSE); break;
        case ACT_NEXT_TRACK: SendChord({}, VK_MEDIA_NEXT_TRACK); break;
        case ACT_PREV_TRACK: SendChord({}, VK_MEDIA_PREV_TRACK); break;
        case ACT_SHORTCUT:
            if (c.shortcut.ok) SendChord(c.shortcut.mods, c.shortcut.vk);
            break;
        case ACT_QUICK_SETTINGS: SendChord({VK_LWIN}, 'A'); break;
        case ACT_NOTIFICATIONS: SendChord({VK_LWIN}, 'N'); break;
        case ACT_SEARCH: SendChord({VK_LWIN}, 'S'); break;
        case ACT_WIDGETS: SendChord({VK_LWIN}, 'W'); break;
        case ACT_SNIP: SendChord({VK_LWIN, VK_SHIFT}, 'S'); break;
        case ACT_RUN: SendChord({VK_LWIN}, 'R'); break;
        case ACT_EXPLORER: SendChord({VK_LWIN}, 'E'); break;
        default: break;
    }
}

void FireCorner(int c) {
    CornerCfg& cc = G.corners[c];
    ULONGLONG now = GetTickCount64();
    if (cc.cooldown > 0 && G.hasFired[c] && now - G.lastFire[c] < (ULONGLONG)cc.cooldown) {
        Wh_Log(L"corner %d skipped (cooldown)", c);
        return;
    }
    POINT pt;
    GetCursorPos(&pt);
    Wh_Log(L"corner %d fired at (%ld,%ld) action=%d", c, pt.x, pt.y, (int)cc.action);
    G.hasFired[c] = true;
    G.lastFire[c] = now;
    ExecuteAction(cc);
}

// ---------------------------------------------------------------------------
// Zone tracking
// ---------------------------------------------------------------------------

// Robust corner hit test.
//
// For each monitor, work in signed-distance space from the inner corner of the
// hot zone:
//   dx = signed distance along X (0 at the physical edge if inset==0,
//        positive inward, can be negative if the cursor reports a coordinate
//        just outside the monitor rect, e.g. due to a bezel/underscan band)
//   dy = same on Y
//
// Trigger condition:
//   inset - loTol <= dx < inset + size + tol + (inCorner ? size : 0)
//   and same for dy.
//
// Where:
//   loTol   = tol when inset==0 (accept cursor slightly outside the monitor),
//             else 0 (respect the user's inset - don't trigger at the edge).
//   inCorner provides hysteresis so jitter near the far boundary doesn't
//   cancel the dwell timer once the pointer is in.
bool HitTest(POINT pt, int& corner, int& mon) {
    corner = mon = -1;

    HMONITOR cursorMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!cursorMon) return false;

    for (size_t m = 0; m < G.mons.size(); m++) {
        const MonInfo& mi = G.mons[m];
        if (mi.h != cursorMon) continue;
        if (G.primaryOnly && !mi.primary) return false;

        const RECT& r = mi.rc;
        for (int c = 0; c < 4; c++) {
            const CornerCfg& cc = G.corners[c];
            if (!cc.enabled || cc.action == ACT_NONE) continue;
            if (G.skipShared && mi.shared[c]) continue;

            LONG size = (LONG)((LONGLONG)cc.size * mi.dpi / 96);
            if (size < 1) size = 1;
            LONG inset = (LONG)((LONGLONG)G.edgeInset * mi.dpi / 96);
            if (inset < 0) inset = 0;
            LONG tol = (LONG)((LONGLONG)G.edgeTolerance * mi.dpi / 96);
            if (tol < 0) tol = 0;

            LONG dx = (c & 1) ? (r.right - 1 - pt.x) : (pt.x - r.left);
            LONG dy = (c >> 1) ? (r.bottom - 1 - pt.y) : (pt.y - r.top);

            bool inCorner = (G.curCorner == c && G.curMon == (int)m);

            // Lower bound: allow slight negative dx/dy (outside the monitor)
            // only when inset==0, since the user wants edge activation there.
            LONG lo = (inset == 0) ? -tol : inset;
            // Upper bound: hot zone + tolerance, plus a bit more for hysteresis.
            LONG hi = inset + size + tol + (inCorner ? size : 0);

            if (dx >= lo && dx < hi && dy >= lo && dy < hi) {
                corner = c;
                mon = (int)m;
                return true;
            }
        }
        return false;
    }
    return false;
}

void LogNearMiss(POINT pt) {
    ULONGLONG now = GetTickCount64();
    if (now - G.lastNearMissLog < 500) return;
    HMONITOR cursorMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!cursorMon) return;
    for (size_t i = 0; i < G.mons.size(); i++) {
        const MonInfo& mi = G.mons[i];
        if (mi.h != cursorMon) continue;
        LONG dL = pt.x - mi.rc.left;
        LONG dT = pt.y - mi.rc.top;
        LONG dR = mi.rc.right - 1 - pt.x;
        LONG dB = mi.rc.bottom - 1 - pt.y;
        LONG minD = dL;
        if (dT < minD) minD = dT;
        if (dR < minD) minD = dR;
        if (dB < minD) minD = dB;
        if (minD < 40) {
            Wh_Log(L"near-miss mon=%u cursor=(%ld,%ld) edges L=%ld T=%ld R=%ld B=%ld "
                   L"size=%d inset=%d tol=%d",
                   (unsigned)i, pt.x, pt.y, dL, dT, dR, dB,
                   G.corners[0].size, G.edgeInset, G.edgeTolerance);
            G.lastNearMissLog = now;
        }
        break;
    }
}

void OnEnter(int c, int m) {
    if (c != G.curCorner || m != G.curMon || G.done) return;
    if (m < 0 || m >= (int)G.mons.size()) return;
    G.mons[m].dpi = MonitorDpi(G.mons[m].h);
    CornerCfg& cc = G.corners[c];
    POINT pt;
    GetCursorPos(&pt);

    bool blockedButtons    = G.ignoreButtons && ButtonHeld();
    bool blockedFullscreen = G.blockFullscreen && FullscreenBlocking(G.mons[m].rc);
    bool blockedExcluded   = ForegroundExcluded();
    bool blockedTaskbar    = G.skipTaskbar && VisibleTaskbarAt(pt);
    if (blockedButtons || blockedFullscreen || blockedExcluded || blockedTaskbar) {
        HWND fg = GetForegroundWindow();
        wchar_t fgCls[128] = L"";
        if (fg) GetClassNameW(fg, fgCls, 128);
        Wh_Log(L"corner %d detected but blocked: buttons=%d fullscreen=%d excluded=%d taskbar=%d fg=%s [%s]",
               c, blockedButtons, blockedFullscreen, blockedExcluded, blockedTaskbar,
               fg ? ProcessNameOfWindow(fg).c_str() : L"", fgCls);
        G.done = true;
        return;
    }
    if (cc.delay <= 0) {
        G.done = true;
        FireCorner(c);
        return;
    }
    G.pending = true;
    G.pendingCorner = c;
    G.pendingDelay = cc.delay;
    G.pendingStart = GetTickCount64();
    SetTimer(G.hwnd, TIMER_DWELL, (UINT)cc.delay, nullptr);
    if (G.showIndicator && cc.delay >= 150) {
        G.indStyleCur = (G.indStyle == IND_RANDOM) ? (int)(GetTickCount64() % kRandomPool) : G.indStyle;
        ShowIndicator(c, m);
    }
}

void OnMove(POINT pt) {
    int c, m;
    HitTest(pt, c, m);
    if (c < 0) LogNearMiss(pt);
    if (c == G.curCorner && m == G.curMon) return;
    if (G.curCorner >= 0) CancelDwell();
    G.curCorner = c;
    G.curMon = m;
    G.done = false;
    if (c >= 0) OnEnter(c, m);
}

void OnPollTick() {
    bool btn = ButtonHeld();
    if (btn && !G.prevButtonDown && G.curCorner >= 0) {
        CancelDwell();
        G.done = true;
    }
    G.prevButtonDown = btn;
    POINT pt;
    if (GetCursorPos(&pt)) {
        OnMove(pt);
    }
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

Action ParseAction(const std::wstring& id) {
    for (const auto& a : kActionNames) if (id == a.id) return a.action;
    return ACT_NONE;
}

COLORREF ParseColor(const std::wstring& s, COLORREF def) {
    std::wstring t = Trim(s);
    if (!t.empty() && t[0] == L'#') t = t.substr(1);
    if (t.size() != 6) return def;
    wchar_t* end = nullptr;
    unsigned long v = wcstoul(t.c_str(), &end, 16);
    if (!end || *end) return def;
    return RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
}

void LoadSettings() {
    G.blockFullscreen = Wh_GetIntSetting(L"blockFullscreen") != 0;
    G.ignoreButtons = Wh_GetIntSetting(L"ignoreWhileButtonHeld") != 0;
    G.skipShared = Wh_GetIntSetting(L"skipSharedMonitorEdges") != 0;
    G.primaryOnly = Wh_GetIntSetting(L"primaryMonitorOnly") != 0;
    G.skipTaskbar = Wh_GetIntSetting(L"triggerOverTaskbar") == 0;
    G.drawAboveTaskbar = Wh_GetIntSetting(L"drawAboveTaskbar") != 0;
    {
        auto sv = WindhawkUtils::StringSetting::make(L"indicatorStyle");
        std::wstring st = Lower(sv.get());
        G.indStyle = IND_AURORA;
        for (const auto& sn : kStyleNames)
            if (st == sn.id) G.indStyle = sn.style;
        G.indStyleCur = G.indStyle == IND_RANDOM ? IND_AURORA : G.indStyle;
    }
    G.showIndicator = Wh_GetIntSetting(L"showIndicator") != 0;
    G.indSize = Clamp(Wh_GetIntSetting(L"indicatorSize"), 16, 300);
    G.indOpacity = Clamp(Wh_GetIntSetting(L"indicatorOpacity"), 10, 100);
    G.edgeInset = Clamp(Wh_GetIntSetting(L"edgeInset"), 0, 20);
    G.edgeTolerance = Clamp(Wh_GetIntSetting(L"edgeTolerance"), 0, 100);
    G.indColor = ParseColor(
        WindhawkUtils::StringSetting::make(L"indicatorColor").get(),
        RGB(0x3D, 0xAE, 0xE9));
    G.indColor2 = ParseColor(
        WindhawkUtils::StringSetting::make(L"indicatorColor2").get(),
        RGB(0xB5, 0x8C, 0xFF));
    LoadList(L"processExclusions[%d]", G.procExcl);
    LoadList(L"classExclusions[%d]", G.classExcl);

    for (int c = 0; c < 4; c++) {
        PCWSTR k = kCornerKeys[c];
        CornerCfg& cc = G.corners[c];
        cc.enabled = GetCornerInt(k, L"enabled") != 0;
        cc.action = ParseAction(GetCornerStr(k, L"action"));
        cc.delay = Clamp(GetCornerInt(k, L"delay"), 0, 5000);
        cc.size = Clamp(GetCornerInt(k, L"size"), 1, 200);
        cc.cooldown = Clamp(GetCornerInt(k, L"cooldown"), 0, 60000);
        cc.volumeSteps = Clamp(GetCornerInt(k, L"volumeSteps"), 1, 25);
        cc.command = GetCornerStr(k, L"command");
        cc.shortcut = Shortcut();
        if (cc.action == ACT_SHORTCUT && !ParseShortcut(GetCornerStr(k, L"shortcut"), cc.shortcut)) {
            Wh_Log(L"Invalid shortcut for corner %s", k);
        }
    }

    for (int c = 0; c < 4; c++) {
        Wh_Log(L"corner %s: enabled=%d action=%d delay=%d size=%d cooldown=%d",
               kCornerKeys[c], G.corners[c].enabled, (int)G.corners[c].action,
               G.corners[c].delay, G.corners[c].size, G.corners[c].cooldown);
    }
    Wh_Log(L"options: blockFullscreen=%d ignoreButtons=%d skipShared=%d primaryOnly=%d "
           L"skipTaskbar=%d drawAboveTaskbar=%d showIndicator=%d indSize=%d indOpacity=%d "
           L"edgeInset=%d edgeTolerance=%d style=%d",
           G.blockFullscreen, G.ignoreButtons, G.skipShared, G.primaryOnly,
           G.skipTaskbar, G.drawAboveTaskbar, G.showIndicator, G.indSize, G.indOpacity,
           G.edgeInset, G.edgeTolerance, G.indStyle);
}

void ApplyPollState() {
    bool need = false;
    for (const auto& c : G.corners) {
        if (c.enabled && c.action != ACT_NONE) need = true;
    }
    if (need && !G.pollActive && G.hwnd) {
        G.prevButtonDown = ButtonHeld();
        G.pollActive = SetTimer(G.hwnd, TIMER_POLL, 16, nullptr) != 0;
        if (!G.pollActive) Wh_Log(L"SetTimer(TIMER_POLL) failed: %u", GetLastError());
    } else if (!need && G.pollActive && G.hwnd) {
        KillTimer(G.hwnd, TIMER_POLL);
        G.pollActive = false;
    }
    Wh_Log(L"cursor polling %s (need=%d)", G.pollActive ? L"active" : L"inactive", need);
}

// ---------------------------------------------------------------------------
// Worker thread (runs in dedicated windhawk.exe tool-mod process)
// ---------------------------------------------------------------------------

LRESULT CALLBACK MainProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER:
            if (w == TIMER_POLL) {
                OnPollTick();
            } else if (w == TIMER_DWELL) {
                KillTimer(h, TIMER_DWELL);
                const bool fire = G.pending && G.curCorner == G.pendingCorner && !G.done;
                G.pending = false;
                if (fire) {
                    G.done = true;
                    FireCorner(G.pendingCorner);
                }
                KillTimer(h, TIMER_ANIM);
                HideIndicator();
            } else if (w == TIMER_ANIM) {
                if (G.fading) {
                    if (GetTickCount64() - G.fadeStart >= (ULONGLONG)kFadeMs) {
                        KillTimer(h, TIMER_ANIM);
                        HideIndicator();
                    } else {
                        UpdateIndicator();
                    }
                } else if (G.pending) {
                    UpdateIndicator();
                } else {
                    KillTimer(h, TIMER_ANIM);
                }
            }
            return 0;
        case WM_DISPLAYCHANGE:
            StopAllAnimations();
            RebuildMonitors();
            return 0;
        case WM_APP_RELOAD: {
            StopAllAnimations();
            int oldInd = G.indSize;
            LoadSettings();
            if (!G.drawAboveTaskbar) {
                G.bandHwnd = nullptr;
                G.watchedBand = nullptr;
                G.drawHwnd = G.indicator;
            }
            if (oldInd != G.indSize) ReleaseIndicatorDib();
            RebuildMonitors();
            ApplyPollState();
            G.curCorner = G.curMon = -1;
            return 0;
        }
        case WM_APP_QUIT:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

DWORD WINAPI WorkerThread(LPVOID) {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HINSTANCE hi = GetModuleHandleW(nullptr);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = MainProc;
    wc.hInstance = hi;
    wc.lpszClassName = kMainClass;
    bool mainReg = RegisterClassW(&wc) != 0;
    if (!mainReg) Wh_Log(L"RegisterClassW(MainClass) failed: %u", GetLastError());

    WNDCLASSW ic = {};
    ic.lpfnWndProc = IndicatorProc;
    ic.hInstance = hi;
    ic.lpszClassName = kIndClass;
    bool indReg = RegisterClassW(&ic) != 0;
    if (!indReg) Wh_Log(L"RegisterClassW(IndClass) failed: %u", GetLastError());

    if (!mainReg || !indReg) {
        if (indReg) UnregisterClassW(kIndClass, hi);
        if (mainReg) UnregisterClassW(kMainClass, hi);
        SetEvent(G.ready);
        if (SUCCEEDED(hrCom)) CoUninitialize();
        return 0;
    }

    const DWORD ex = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST |
                     WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
    G.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kMainClass, L"", WS_POPUP, 0, 0, 0, 0,
                             nullptr, nullptr, hi, nullptr);
    G.indicator = CreateWindowExW(ex, kIndClass, L"", WS_POPUP, 0, 0, 0, 0,
                                  nullptr, nullptr, hi, nullptr);
    G.drawHwnd = G.indicator;

    if (G.hwnd && G.indicator) {
        LoadSettings();
        RebuildMonitors();
        ApplyPollState();
        SetEvent(G.ready);

        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    } else {
        Wh_Log(L"Window creation failed: %u", GetLastError());
        SetEvent(G.ready);
    }

    StopAllAnimations();
    if (G.pollActive && G.hwnd) {
        KillTimer(G.hwnd, TIMER_POLL);
        G.pollActive = false;
    }
    if (G.indicator) { DestroyWindow(G.indicator); G.indicator = nullptr; }
    if (G.hwnd) { DestroyWindow(G.hwnd); G.hwnd = nullptr; }
    G.drawHwnd = nullptr;
    ReleaseIndicatorDib();
    G.lut.clear();
    G.lutSize = 0;
    if (G.indDC) { DeleteDC(G.indDC); G.indDC = nullptr; }
    UnregisterClassW(kIndClass, hi);
    UnregisterClassW(kMainClass, hi);
    if (SUCCEEDED(hrCom)) CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Explorer z-band host (only runs in shell explorer.exe when drawAboveTaskbar=1)
// ---------------------------------------------------------------------------

typedef BOOL(WINAPI* GetWindowBandFn)(HWND, PDWORD);
typedef HWND(WINAPI* CreateWindowInBandFn)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int,
                                           HWND, HMENU, HINSTANCE, LPVOID, DWORD);

bool IsShellExplorer() {
    if (HWND shell = GetShellWindow()) {
        DWORD owner = 0;
        GetWindowThreadProcessId(shell, &owner);
        return owner == GetCurrentProcessId();
    }
    WCHAR cmd[1024];
    wcsncpy_s(cmd, GetCommandLineW(), _TRUNCATE);
    CharLowerBuffW(cmd, (DWORD)wcslen(cmd));
    return !wcsstr(cmd, L"/factory") && !wcsstr(cmd, L"/separate") &&
           !wcsstr(cmd, L"-embedding");
}

bool IsHotCornersOverlay(HWND hwnd) {
    if (!(GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT)) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) return false;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    BOOL ok = QueryFullProcessImageNameW(process, 0, path, &size);
    CloseHandle(process);
    if (!ok) return false;
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    return lstrcmpiW(name, L"windhawk.exe") == 0 ||
           lstrcmpiW(name, L"windhawk-mod.exe") == 0 ||
           lstrcmpiW(name, L"windhawk-mod-uiaccess.exe") == 0 ||
           lstrcmpiW(name, L"windhawk-mod-elevated.exe") == 0;
}

HWND CreateExplorerBandWindow(HINSTANCE hi) {
    const DWORD ex = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST |
                     WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
    HMODULE u32 = GetModuleHandleW(L"user32.dll");
    auto createInBand = u32 ? reinterpret_cast<CreateWindowInBandFn>(
        reinterpret_cast<void*>(GetProcAddress(u32, "CreateWindowInBand"))) : nullptr;
    auto getBand = u32 ? reinterpret_cast<GetWindowBandFn>(
        reinterpret_cast<void*>(GetProcAddress(u32, "GetWindowBand"))) : nullptr;

    if (!createInBand) {
        Wh_Log(L"CreateWindowInBand not available");
        return nullptr;
    }

    DWORD bands[3];
    int n = 0;
    DWORD tb = 0;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (tray && getBand && getBand(tray, &tb)) {
        Wh_Log(L"taskbar z-band = %u", (unsigned)tb);
        if (tb > 1) bands[n++] = tb;
    }
    bands[n++] = 16;   // ZBID_SYSTEM_TOOLS
    bands[n++] = 2;    // ZBID_UIACCESS
    for (int i = 0; i < n; i++) {
        bool dup = false;
        for (int j = 0; j < i; j++) if (bands[j] == bands[i]) dup = true;
        if (dup) continue;
        HWND h = createInBand(ex, kBandClass, L"", WS_POPUP, 0, 0, 1, 1,
                              nullptr, nullptr, hi, nullptr, bands[i]);
        if (h) {
            Wh_Log(L"band window created in z-band %u", (unsigned)bands[i]);
            return h;
        }
        Wh_Log(L"CreateWindowInBand(%u) failed: %u", (unsigned)bands[i], GetLastError());
    }
    return nullptr;
}

extern "C" IMAGE_DOS_HEADER __ImageBase;

HANDLE g_bandThread = nullptr;
DWORD g_bandThreadId = 0;

DWORD WINAPI BandThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HINSTANCE hi = reinterpret_cast<HINSTANCE>(&__ImageBase);

    WNDCLASSW bc = {};
    bc.lpfnWndProc = DefWindowProcW;
    bc.hInstance = hi;
    bc.lpszClassName = kBandClass;
    if (!RegisterClassW(&bc)) {
        Wh_Log(L"RegisterClassW(BandClass) failed: %u", GetLastError());
        return 0;
    }

    HWND hwnd = CreateExplorerBandWindow(hi);
    HANDLE watched = nullptr;
    for (bool quit = !hwnd; !quit;) {
        if (MsgWaitForMultipleObjects(watched ? 1 : 0, &watched, FALSE,
                                      INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 &&
            watched) {
            ShowWindow(hwnd, SW_HIDE);
            CloseHandle(watched);
            watched = nullptr;
            continue;
        }

        MSG msg;
        while (!quit && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
            } else if (msg.message == WM_APP_BAND_WATCH && msg.hwnd == hwnd) {
                DWORD pid = (DWORD)msg.wParam;
                bool ownsOverlay = false;
                for (HWND t = FindWindowExW(nullptr, nullptr, kIndClass, nullptr);
                     t; t = FindWindowExW(nullptr, t, kIndClass, nullptr)) {
                    DWORD owner = 0;
                    if (!GetWindowThreadProcessId(t, &owner) || owner != pid) continue;
                    if (IsHotCornersOverlay(t)) {
                        ownsOverlay = true;
                        break;
                    }
                }
                if (ownsOverlay) {
                    if (HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, pid)) {
                        if (watched) CloseHandle(watched);
                        watched = process;
                    }
                }
            } else {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
    }

    if (watched) CloseHandle(watched);
    if (hwnd) DestroyWindow(hwnd);
    UnregisterClassW(kBandClass, hi);
    return 0;
}

void StopBandThread() {
    if (!g_bandThread) return;
    do {
        PostThreadMessageW(g_bandThreadId, WM_QUIT, 0, 0);
    } while (WaitForSingleObject(g_bandThread, 50) == WAIT_TIMEOUT);
    CloseHandle(g_bandThread);
    g_bandThread = nullptr;
    g_bandThreadId = 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// Tool mod callbacks & Windhawk lifecycle
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    G.ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!G.ready) {
        Wh_Log(L"CreateEventW failed: %u", GetLastError());
        return FALSE;
    }
    G.thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!G.thread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        CloseHandle(G.ready);
        G.ready = nullptr;
        return FALSE;
    }
    WaitForSingleObject(G.ready, INFINITE);
    if (!G.hwnd || !G.indicator) {
        WaitForSingleObject(G.thread, INFINITE);
        CloseHandle(G.thread);
        G.thread = nullptr;
        CloseHandle(G.ready);
        G.ready = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (G.hwnd) PostMessageW(G.hwnd, WM_APP_RELOAD, 0, 0);
}

void WhTool_ModUninit() {
    if (G.thread) {
        if (G.ready) WaitForSingleObject(G.ready, INFINITE);
        if (G.hwnd) PostMessageW(G.hwnd, WM_APP_QUIT, 0, 0);
        WaitForSingleObject(G.thread, INFINITE);
        CloseHandle(G.thread);
        G.thread = nullptr;
    }
    if (G.ready) {
        CloseHandle(G.ready);
        G.ready = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;
bool g_isExplorer;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    WCHAR exePath[MAX_PATH];
    if (GetModuleFileNameW(nullptr, exePath, ARRAYSIZE(exePath))) {
        const WCHAR* name = wcsrchr(exePath, L'\\');
        if (name && lstrcmpiW(name + 1, L"explorer.exe") == 0) {
            if (!IsShellExplorer() || !Wh_GetIntSetting(L"drawAboveTaskbar")) {
                return FALSE;
            }
            g_isExplorer = true;
            g_bandThread = CreateThread(nullptr, 0, BandThread, nullptr, 0, &g_bandThreadId);
            if (!g_bandThread) {
                Wh_Log(L"CreateThread failed: %u", GetLastError());
                g_isExplorer = false;
                return FALSE;
            }
            return TRUE;
        }
    }

    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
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

        IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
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
    switch (GetModuleFileName(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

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
    auto pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si = {};
    si.cb = sizeof(STARTUPINFO);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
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

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    if (bReload) {
        *bReload = FALSE;
    }

    if (g_isExplorer) {
        if (bReload) {
            *bReload = !Wh_GetIntSetting(L"drawAboveTaskbar");
        }
        return TRUE;
    }

    if (g_isToolModProcessLauncher) {
        return TRUE;
    }

    WhTool_ModSettingsChanged();
    return TRUE;
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        StopBandThread();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
