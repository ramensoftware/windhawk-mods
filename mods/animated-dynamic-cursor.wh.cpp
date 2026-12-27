// ==WindhawkMod==
// @id              animated-dynamic-cursor
// @name            Animated Dynamic Cursor
// @description     Replaces the static mouse cursor with a physically simulated, animated cursor that swings, wobbles, squashes, bounces, shakes-to-find and cross-fades around its hotspot.
// @version         1.9.1
// @author          Deepma1ya
// @github          https://github.com/Deepma1ya
// @license         MIT
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -ldwmapi -lgdi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Animated Dynamic Cursor

![Animated Dynamic Cursor in Notepad](https://raw.githubusercontent.com/Deepma1ya/animated-dynamic-cursor/main/assets/demo.gif)

Turns the Windows mouse pointer into a responsive physics toy while keeping it
100% accurate for clicking, dragging and precision work.

* The **tip (hotspot) of the cursor is always locked 1:1 to the real cursor
  position**. Only the body of the cursor swings, wobbles and deforms around
  that tip.
* The cursor is **mirrored live**: whatever cursor Windows is currently showing
  (arrow, hand, busy ring, I-beam, resize, custom themes) is captured, cached
  and animated.
* **Pendulum swing & trail** - quick starts make the tail lag behind, gliding
  adds subtle aerodynamic sway, and sudden stops whip the body forward with
  momentum before settling with an elastic wobble.
* **Customizable floaty stretchy cursor morphs** - changing cursor shapes (such
  as normal to typing I-beam, hand, or resize) triggers an elastic
  squash-and-stretch pop with a gentle buoyant float, with adjustable intensity,
  float height, and speed.
* **Motion blur** - optional directional and rotational motion blur streaks
  smoothly behind fast flicks, edge rebounds, and wheel spins while keeping the
  cursor tip readable.
* **Screen edge bump & squash** - hitting a monitor edge physically bounces the
  cursor inward with a springy wall bonk and squash; dragging along an edge
  tilts it. Works on multi-monitor layouts.
* **Special cursor personalities** - resize arrows stretch like an elastic
  accordion, link hands poke and pop, busy rings optionally spin like a fidget
  spinner, crosshairs focus when held, and forbidden cursors shake "no" on click.
* **Click recoil & scroll nudge** - left / right / middle clicks squash and kick
  the cursor; the scroll wheel gives any cursor a playful rotational nudge and
  spin around the hotspot backed by both a self-healing mouse hook and Raw Input.
* **Squash and stretch** - fast flicks stretch the cursor along the movement
  direction.
* **Flicker-free with apps that swap cursors** - the mirrored cursor is
  identified by its pixels, not its handle, and debounced. Apps such as
  Paint that re-create or briefly flip the cursor while you draw no longer make
  it flicker, and brief hidden / blank / covered moments never flash the native
  cursor.
* **Shake to find** (off by default) - wiggle the mouse quickly back and forth and the cursor
  springs up to a big size so you can spot it, then eases back down. The hotspot
  never moves, and the gesture is ignored while any mouse button is held.
* **Jelly stop** - stopping abruptly after a fast flick makes the cursor squash
  along its direction of travel and wobble back like jelly.
* **Press depth & double-click pulse** - the cursor sinks slightly while a button
  is held and springs back on release; a quick second click adds an extra punch.
* **Smooth shape transitions** - changing cursor shapes cross-fades the old
  picture into the new one instead of swapping instantly.
* **Appear animation** - when the cursor comes back after being hidden (for
  example while typing) or when the mod starts, it pops in with a soft fade and a
  small bounce.
* **Low-power idle** - while the cursor is perfectly still the render loop
  blocks on an event and wakes instantly on any mouse input. A slow timeout
  (about 7 checks per second) only catches cursor shape changes that happen
  without movement.

## How it works

The mod runs as a Windhawk *tool mod* in its own `windhawk.exe` process: the
input hooks, Raw Input, Magnification API and the physics / drawing loop all live
there, so nothing here can hang or crash `explorer.exe`. The only thing that needs
`explorer.exe` is creating a window in the UIAccess band (above Start, Search and
the notification center), so inside `explorer.exe` the mod just creates that
window and pumps its messages. The tool process draws into it. If that window
does not exist, the tool process falls back to its own topmost window.

## Troubleshooting

* **Cursor reverts to native over Task Manager or elevated overlays** - if a
  higher-privilege opaque window sits above the overlay band, the mod
  automatically restores the native cursor while hovering over it so your cursor
  never vanishes.
* **Animation stops after the mod's process was ended** - the mod runs in its own
  `windhawk.exe -tool-mod` process. If that process is crashed or ended from Task
  Manager, Windows gives you the normal pointer back, but nothing restarts the
  animation. Disable and re-enable the mod in Windhawk to start it again.
* **Other cursor mods** - this mod includes its own motion blur and shake-to-find.
  Do not run it together with Cursor Motion Blur, Pointer Afterimage Motion Blur,
  Shake to Find Cursor or the macOS magnifying cursor mod: two mods hiding the
  native pointer and drawing their own will fight each other.

## Credits

The demo recording uses the [Windows 11 Tail Cursor Concept](https://www.deviantart.com/jepricreations/art/Windows-11-Tail-Cursor-Concept-Free-962242647)
by [jepriCreations](https://www.deviantart.com/jepricreations) (CC BY-NC-ND 3.0).
The cursor art is not bundled with the mod - the mod mirrors whatever cursor Windows
is currently showing, so it works with any cursor set.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- shakeToFind: false
  $name: Shake to find
  $description: Quickly wiggling the mouse back and forth temporarily enlarges the cursor so it is easy to spot. The hotspot never moves.
- physicsStrength: 100
  $name: Physics strength (%)
  $description: How strongly mouse movement and acceleration swing the cursor body. 100 is the default, 0 disables swinging.
- inertia: 400
  $name: Inertia / mass (%)
  $description: Moment of inertia of the cursor body. Higher values feel heavier and lazier, lower values feel snappier.
- springStiffness: 150
  $name: Spring stiffness (%)
  $description: How fast the cursor snaps back upright.
- damping: 55
  $name: Damping (%)
  $description: Damping ratio in percent. 10 is very bouncy, 100 is critically damped (smooth, no wobble).
- maxAngleDegrees: 180
  $name: Maximum swing angle (degrees)
  $description: Clamps the swing angle. Use 180 or more to allow the cursor to spin freely.
- edgeBounceIntensity: 50
  $name: Screen edge bounce intensity (%)
  $description: Strength of the rebound bump, squash and scrape effects at monitor edges. 0 disables them.
- clickRecoilIntensity: 100
  $name: Click recoil intensity (%)
  $description: Strength of the squash and kick on mouse clicks. 0 disables it.
- squashStretchAmount: 100
  $name: Squash and stretch amount (%)
  $description: Velocity based stretching along the movement direction. 0 disables it.
- scrollNudge: 150
  $name: Scroll wheel nudge (%)
  $description: Strength of the wobble when the mouse wheel is turned. 0 disables it.
- motionBlur: true
  $name: Motion blur
  $description: Adds smooth directional and rotational motion blur when the cursor moves or spins quickly.
- motionBlurAmount: 100
  $name: Motion blur intensity (%)
  $description: Controls the length and strength of the motion blur trail (0 to 300). 100 is the default.
- targetFps: 0
  $name: Target FPS (0 = match display refresh)
  $description: 0 syncs to the display refresh rate through DWM. Otherwise a fixed rate from 30 to 360.
- disableInFullscreen: true
  $name: Pause in fullscreen apps and games
  $description: Hide the overlay and show the native cursor while a fullscreen game, video or presentation is active.
- specialCursorEffects: true
  $name: Special cursor animations
  $description: Adds unique animations for resize arrows, hand pointers, crosshairs, forbidden cursors, and cursor switches.
- busyCursorSpin: false
  $name: Busy cursor spin effect
  $description: Nudges and spins the cursor like a fidget spinner when Windows is busy (Wait / AppStarting). Off by default.
- cursorSwitchIntensity: 50
  $name: Cursor switch pop & stretch intensity (%)
  $description: Strength of the floaty, stretchy pop animation when the cursor changes shape (0 to 300). 0 disables it, 50 is the default.
- cursorSwitchFloat: 100
  $name: Cursor switch float height (%)
  $description: How much the cursor floats upward when switching shapes (0 to 300). 0 keeps it flat with no vertical hop.
- cursorSwitchSpeed: 100
  $name: Cursor switch animation speed (%)
  $description: How fast the cursor switch animation plays (30 to 250). Lower values are slower and floatier, higher values are snappier.
- shapeCrossfade: true
  $name: Smooth shape transitions
  $description: Cross-fades the old cursor picture into the new one when the shape changes instead of swapping instantly.
- appearAnimation: true
  $name: Appear animation
  $description: The cursor pops in with a soft fade and a small bounce when it comes back after being hidden (for example while typing) and when the mod starts.
- pressDepth: 100
  $name: Press depth (%)
  $description: How much the cursor sinks while a mouse button is held, springing back on release. 0 disables it.
- stopJelly: 100
  $name: Jelly stop (%)
  $description: Elastic squash-and-wobble when you stop the cursor abruptly after a fast flick (0 to 300). 0 disables it.
- shakeToFindSize: 250
  $name: Shake to find size (%)
  $description: How large the cursor grows while shaking (150 to 400). Very large cursors are limited automatically to fit the overlay.
- subtleModeForTextCursor: false
  $name: Subtle mode for text and resize cursors
  $description: Reduces physics and animations on I-beam and resize cursors so text selection and window resizing feel calm.
- subtleModeReduction: 90
  $name: Subtle mode animation reduction (%)
  $description: How much to reduce animations on text and resize cursors when subtle mode is enabled (0 to 100). 90 reduces animation by 90%, 100 stops it completely.
- cursorStabilizer: true
  $name: Stabilize flickering cursors
  $description: Ignores cursor changes shorter than a couple of frames (apps like Paint swap cursors rapidly while drawing) and keeps the overlay steady through brief hidden, blank or covered moments instead of flashing the native cursor. Turn off to follow every change instantly.
- idleSaver: true
  $name: Low-power idle mode
  $description: While the cursor is perfectly still the render loop sleeps until mouse input arrives (with a slow timeout to catch shape changes). Any mouse movement, click or scroll wakes it instantly.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>

#ifndef CURSOR_SUPPRESSED
#define CURSOR_SUPPRESSED 0x00000002
#endif

#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif

#ifndef RI_MOUSE_HWHEEL
#define RI_MOUSE_HWHEEL 0x0800
#endif

#ifndef WM_WTSSESSION_CHANGE
#define WM_WTSSESSION_CHANGE 0x02B1
#endif

#ifndef WTS_SESSION_UNLOCK
#define WTS_SESSION_UNLOCK 0x8
#endif

#ifndef WTS_CONSOLE_CONNECT
#define WTS_CONSOLE_CONNECT 0x1
#endif

#ifndef NOTIFY_FOR_THIS_SESSION
#define NOTIFY_FOR_THIS_SESSION 0
#endif

#ifndef WM_POWERBROADCAST
#define WM_POWERBROADCAST 0x0218
#endif

#ifndef PBT_APMRESUMEAUTOMATIC
#define PBT_APMRESUMEAUTOMATIC 0x0012
#endif

#ifndef PBT_APMRESUMESUSPEND
#define PBT_APMRESUMESUSPEND 0x0007
#endif

extern "C" IMAGE_DOS_HEADER __ImageBase;  // this mod's module

namespace {

// ---------------------------------------------------------------------------
// Constants
// ---------------------------------------------------------------------------

constexpr float kPi = 3.14159265358979323846f;
constexpr float kFixedStep = 1.0f / 480.0f;     // physics sub-step
constexpr float kTorqueScale = 0.48f;           // acceleration -> torque gain
constexpr float kDragScale = 0.018f;            // steady velocity -> aerodynamic sway gain
constexpr float kAccelDeadzone = 900.0f;        // px/s^2, kills mouse quantisation jitter
constexpr float kClickStiffness = 950.0f;       // click squash spring (w0^2)
constexpr float kWallStiffness = 1450.0f;       // wall squash spring (w0^2)
constexpr float kBumpStiffness = 540.0f;        // screen-edge rebound spring (w0^2)
constexpr float kPopStiffness = 260.0f;         // cursor-switch floaty scale pop spring (w0^2)
constexpr float kMorphStiffness = 210.0f;       // cursor-switch elastic stretch spring (w0^2)
constexpr float kFloatStiffness = 145.0f;       // cursor-switch buoyant hover hop spring (w0^2)
constexpr ULONGLONG kAniFrameMs = 50;           // animated cursor frame time
constexpr int kMaxAniFrames = 48;
constexpr ULONGLONG kMaxAniCaptureMs = 15;      // cap capture time so cursor switches never hitch
constexpr int kImageMargin = 2;                 // transparent padding around cursor images
constexpr uint32_t kRingSize = 256;             // must be a power of two
constexpr int kMaxBlurTaps = 64;                // max motion blur sub-samples per frame
constexpr int kRapidSwitchThreshold = 5;        // switches/sec threshold to suppress switch pop
constexpr ULONGLONG kFadeMs = 110;              // shape cross-fade duration
constexpr ULONGLONG kAppearMs = 130;            // appear fade-in duration
constexpr ULONGLONG kAppearMinHiddenMs = 400;   // cursor must have been hidden this long to re-trigger "appear"
constexpr float kShakeStiffness = 230.0f;       // shake-to-find scale spring (w0^2)
constexpr int kTurnCap = 8;                     // direction-reversal history length
constexpr int kShakeTurns = 5;                  // reversals needed inside the window to count as a shake
constexpr ULONGLONG kShakeWindowMs = 900;
constexpr ULONGLONG kShakeHoldMs = 450;         // stay enlarged this long after the last reversal

// Stability layer (see Engine::ResolveStable and Engine::InGrace).
constexpr ULONGLONG kShapeDebounceMs = 24;       // a new cursor must persist this long before we follow it
constexpr ULONGLONG kHideDebounceMs = 80;        // "no cursor" must persist this long before the native one returns
constexpr ULONGLONG kVoteWindowMs = 160;         // window used to pick the dominant cursor when an app oscillates
constexpr ULONGLONG kOccludeGraceMs = 60;        // keep the overlay through brief occlusion blips
constexpr ULONGLONG kBlankGraceMs = 50;          // ... through brief blank cursors
constexpr ULONGLONG kUnbuildableGraceMs = 120;   // ... and while a new cursor cannot be captured yet
constexpr ULONGLONG kCustomRevalidateMs = 3000;  // cheap check that an app cursor handle still looks the same
constexpr ULONGLONG kSystemRevalidateMs = 500;   // same check for system cursors (other mods can swap their picture)
constexpr ULONGLONG kBandRetryMs = 10000;        // retry explorer's band window this long after it failed
constexpr size_t kCacheByteBudget = 48u * 1024u * 1024u;
constexpr int kHistCap = 16;                     // cursor sample history length
constexpr ULONGLONG kIdleAfterMs = 300;          // still for this long -> low-power idle
constexpr DWORD kIdleWaitMs = 150;               // at rest: slow timeout, only catches shape changes without movement
constexpr DWORD kInactiveWaitMs = 100;           // overlay inactive (pointer hidden, cooldown): wake-event timeout
constexpr DWORD kPausedWaitMs = 250;             // paused for a fullscreen app: wake-event timeout
constexpr double kInactiveMinPeriodSec = 0.016;  // never spin faster than ~60 Hz while inactive

#define OVERLAY_CLASS L"AnimatedDynamicCursorOverlay"
#define BAND_CLASS L"AnimatedDynamicCursorBand"
#define WM_APP_WATCH (WM_APP + 2)  // to explorer's band window: wParam = tool process id to watch

enum class CursorKind : uint8_t {
    Normal = 0,
    Hand,
    IBeam,
    ResizeNS,
    ResizeWE,
    ResizeNWSE,
    ResizeNESW,
    SizeAll,
    Wait,
    Cross,
    No,
};

// ---------------------------------------------------------------------------
// Small math helpers (NaN-safe, no std::min/max macro clashes)
// ---------------------------------------------------------------------------

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

static inline Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
static inline Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
static inline Vec2 operator*(Vec2 a, float s) { return {a.x * s, a.y * s}; }
static inline float Dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
static inline float Len(Vec2 a) { return sqrtf(a.x * a.x + a.y * a.y); }

static inline float MinF(float a, float b) { return a < b ? a : b; }
static inline float MaxF(float a, float b) { return a > b ? a : b; }
static inline int MinI(int a, int b) { return a < b ? a : b; }
static inline int MaxI(int a, int b) { return a > b ? a : b; }
static inline uint32_t MinU32(uint32_t a, uint32_t b) { return a < b ? a : b; }
static inline int ClampI(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline float ClampF(float v, float lo, float hi) {
    if (!std::isfinite(v)) return (lo <= 0.0f && hi >= 0.0f) ? 0.0f : lo;
    return v < lo ? lo : (v > hi ? hi : v);
}
static inline float LerpF(float a, float b, float t) { return a + (b - a) * t; }
static inline float Smooth01(float t) {
    t = ClampF(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

struct Mat2 {
    float a = 1.0f, b = 0.0f, c = 0.0f, d = 1.0f;  // [a b; c d]
};

static inline bool IsFiniteMat2(const Mat2& m) {
    return std::isfinite(m.a) && std::isfinite(m.b) && std::isfinite(m.c) && std::isfinite(m.d);
}

static inline Mat2 Mul(const Mat2& x, const Mat2& y) {
    return {x.a * y.a + x.b * y.c, x.a * y.b + x.b * y.d,
            x.c * y.a + x.d * y.c, x.c * y.b + x.d * y.d};
}

// Scale by `along` in direction dir (unit vector) and by `perp` perpendicular to it.
static inline Mat2 AxisScale(Vec2 dir, float along, float perp) {
    const float k = along - perp;
    return {perp + k * dir.x * dir.x, k * dir.x * dir.y,
            k * dir.x * dir.y, perp + k * dir.y * dir.y};
}

static inline bool IsResizeKind(CursorKind k) {
    return k == CursorKind::ResizeNS || k == CursorKind::ResizeWE ||
           k == CursorKind::ResizeNWSE || k == CursorKind::ResizeNESW;
}

static inline Vec2 ResizeAxis(CursorKind k) {
    constexpr float kInvSqrt2 = 0.70710678f;
    switch (k) {
        case CursorKind::ResizeNS:   return {0.0f, 1.0f};
        case CursorKind::ResizeWE:   return {1.0f, 0.0f};
        case CursorKind::ResizeNWSE: return {kInvSqrt2, kInvSqrt2};
        case CursorKind::ResizeNESW: return {kInvSqrt2, -kInvSqrt2};
        default:                     return {1.0f, 0.0f};
    }
}

// Direction-reversal detector for one axis (used by shake-to-find). A "turn" is counted when the
// cursor travels back by at least `thr` pixels after reaching an extreme, so tiny jitters never count.
struct AxisTurn {
    float ext = 0.0f;
    int dir = 0;
    bool init = false;
};

static inline bool UpdateTurn(AxisTurn& t, float p, float thr) {
    if (!t.init) {
        t.init = true;
        t.ext = p;
        t.dir = 0;
        return false;
    }
    if (t.dir == 0) {
        if (p > t.ext + thr) {
            t.dir = 1;
            t.ext = p;
        } else if (p < t.ext - thr) {
            t.dir = -1;
            t.ext = p;
        }
        return false;
    }
    if (t.dir > 0) {
        if (p > t.ext) {
            t.ext = p;
        } else if (p < t.ext - thr) {
            t.dir = -1;
            t.ext = p;
            return true;
        }
    } else {
        if (p < t.ext) {
            t.ext = p;
        } else if (p > t.ext + thr) {
            t.dir = 1;
            t.ext = p;
            return true;
        }
    }
    return false;
}

struct AccumPx {
    uint32_t b = 0;
    uint32_t g = 0;
    uint32_t r = 0;
    uint32_t a = 0;
};

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

struct Settings {
    float physicsStrength = 1.0f;
    float inertia = 4.0f;
    float springStiffness = 1.5f;
    float damping = 0.55f;
    float maxAngleRad = 180.0f * kPi / 180.0f;
    bool unlimitedAngle = true;
    float edgeBounce = 0.5f;
    float clickRecoil = 1.0f;
    float squashStretch = 1.0f;
    float scrollNudge = 1.5f;
    bool motionBlur = true;
    float motionBlurAmount = 1.0f;
    int targetFps = 0;
    bool disableInFullscreen = true;
    bool specialCursorEffects = true;
    bool busyCursorSpin = false;
    float cursorSwitchIntensity = 0.5f;
    float cursorSwitchFloat = 1.0f;
    float cursorSwitchSpeed = 1.0f;
    bool subtleText = false;
    float subtleReduction = 0.90f;
    bool stabilizer = true;
    bool idleSaver = true;
    bool shapeFade = true;
    bool appearAnim = true;
    float pressDepth = 1.0f;
    float stopJelly = 1.0f;
    bool shakeToFind = false;
    float shakeSize = 2.5f;
};

static int ReadInt(PCWSTR name, int lo, int hi) {
    int v = Wh_GetIntSetting(name);
    if (v < lo) v = lo;
    if (v > hi) v = hi;
    return v;
}

static void LoadSettings(Settings& s) {
    s.physicsStrength = ReadInt(L"physicsStrength", 0, 500) / 100.0f;
    s.inertia = ReadInt(L"inertia", 20, 600) / 100.0f;
    s.springStiffness = ReadInt(L"springStiffness", 10, 600) / 100.0f;
    s.damping = ReadInt(L"damping", 3, 200) / 100.0f;
    const int deg = ReadInt(L"maxAngleDegrees", 5, 360);
    s.unlimitedAngle = deg >= 180;
    s.maxAngleRad = (float)deg * kPi / 180.0f;
    s.edgeBounce = ReadInt(L"edgeBounceIntensity", 0, 400) / 100.0f;
    s.clickRecoil = ReadInt(L"clickRecoilIntensity", 0, 400) / 100.0f;
    s.squashStretch = ReadInt(L"squashStretchAmount", 0, 300) / 100.0f;
    s.scrollNudge = ReadInt(L"scrollNudge", 0, 400) / 100.0f;
    s.motionBlur = Wh_GetIntSetting(L"motionBlur") != 0;
    s.motionBlurAmount = ReadInt(L"motionBlurAmount", 0, 300) / 100.0f;
    int fps = ReadInt(L"targetFps", 0, 360);
    if (fps != 0 && fps < 30) fps = 30;
    s.targetFps = fps;
    s.disableInFullscreen = Wh_GetIntSetting(L"disableInFullscreen") != 0;
    s.specialCursorEffects = Wh_GetIntSetting(L"specialCursorEffects") != 0;
    s.busyCursorSpin = Wh_GetIntSetting(L"busyCursorSpin") != 0;
    s.cursorSwitchIntensity = ReadInt(L"cursorSwitchIntensity", 0, 300) / 100.0f;
    s.cursorSwitchFloat = ReadInt(L"cursorSwitchFloat", 0, 300) / 100.0f;
    s.cursorSwitchSpeed = ReadInt(L"cursorSwitchSpeed", 30, 250) / 100.0f;
    s.subtleText = Wh_GetIntSetting(L"subtleModeForTextCursor") != 0;
    s.subtleReduction = ReadInt(L"subtleModeReduction", 0, 100) / 100.0f;
    s.stabilizer = Wh_GetIntSetting(L"cursorStabilizer") != 0;
    s.idleSaver = Wh_GetIntSetting(L"idleSaver") != 0;
    s.shapeFade = Wh_GetIntSetting(L"shapeCrossfade") != 0;
    s.appearAnim = Wh_GetIntSetting(L"appearAnimation") != 0;
    s.pressDepth = ReadInt(L"pressDepth", 0, 200) / 100.0f;
    s.stopJelly = ReadInt(L"stopJelly", 0, 300) / 100.0f;
    s.shakeToFind = Wh_GetIntSetting(L"shakeToFind") != 0;
    s.shakeSize = ReadInt(L"shakeToFindSize", 150, 400) / 100.0f;
}

// ---------------------------------------------------------------------------
// Globals shared between threads
// ---------------------------------------------------------------------------

static CRITICAL_SECTION g_settingsCs;
static bool g_settingsCsReady = false;
static Settings g_shared;
static std::atomic<int> g_settingsVer{0};

static HANDLE g_stopEvent = nullptr;
static HANDLE g_renderThread = nullptr;
static HANDLE g_inputThread = nullptr;
static HANDLE g_inputReady = nullptr;
static DWORD g_inputThreadId = 0;
static HHOOK g_mouseHook = nullptr;
static std::atomic<bool> g_displayDirty{false};
static std::atomic<bool> g_themeDirty{false};

static HANDLE g_wakeEvent = nullptr;              // auto-reset, wakes the render loop from idle sleep
static std::atomic<bool> g_renderIdle{false};

// Called from the input thread. Cheap no-op unless the render loop is actually sleeping.
static inline void WakeRender() {
    if (g_renderIdle.load(std::memory_order_relaxed) && g_wakeEvent) SetEvent(g_wakeEvent);
}

static int g_diagBudget = 120;  // render thread only
#define DIAG(...)                        \
    do {                                 \
        if (g_diagBudget > 0) {          \
            --g_diagBudget;              \
            Wh_Log(__VA_ARGS__);         \
        }                                \
    } while (0)

// ---------------------------------------------------------------------------
// Input events (producer: input thread, consumer: render thread)
// ---------------------------------------------------------------------------

enum EventType : uint8_t { EV_BTN_DOWN = 1, EV_BTN_UP = 2, EV_WHEEL = 3, EV_HWHEEL = 4 };

struct InputEvent {
    uint8_t type;
    uint8_t button;  // 0 left, 1 right, 2 middle, 3 other
    int16_t delta;
};

static InputEvent g_ring[kRingSize];
static std::atomic<uint32_t> g_ringHead{0};
static std::atomic<uint32_t> g_ringTail{0};

static void PushEvent(uint8_t type, uint8_t button, int16_t delta) {
    const uint32_t head = g_ringHead.load(std::memory_order_relaxed);
    const uint32_t tail = g_ringTail.load(std::memory_order_acquire);
    if (head - tail >= kRingSize) return;
    g_ring[head & (kRingSize - 1)] = {type, button, delta};
    g_ringHead.store(head + 1, std::memory_order_release);
    WakeRender();
}

static bool PopEvent(InputEvent& e) {
    const uint32_t tail = g_ringTail.load(std::memory_order_relaxed);
    const uint32_t head = g_ringHead.load(std::memory_order_acquire);
    if (tail == head) return false;
    e = g_ring[tail & (kRingSize - 1)];
    g_ringTail.store(tail + 1, std::memory_order_release);
    return true;
}

// Input-thread-only state for WH_MOUSE_LL + Raw Input deduplication & auto-rehook
struct SeenEvent {
    uint8_t type = 0;
    uint8_t button = 0;
    int16_t delta = 0;
    ULONGLONG tick = 0;
    bool valid = false;
};

constexpr int kSeenCap = 16;
static SeenEvent g_seenHook[kSeenCap];
static SeenEvent g_seenRaw[kSeenCap];
static int g_seenHookNext = 0;
static int g_seenRawNext = 0;
static int g_hookMissCount = 0;
static ULONGLONG g_lastRehookMs = 0;
static HINSTANCE g_inputHinst = nullptr;

static bool ConsumeSeen(SeenEvent* buf, uint8_t type, uint8_t button, int16_t delta, ULONGLONG now) {
    int bestIdx = -1;
    ULONGLONG bestTick = ~0ULL;
    for (int i = 0; i < kSeenCap; ++i) {
        if (!buf[i].valid) continue;
        if (now - buf[i].tick > 35) {
            buf[i].valid = false;
            continue;
        }
        if (buf[i].type == type && buf[i].button == button && buf[i].delta == delta) {
            if (buf[i].tick < bestTick) {
                bestTick = buf[i].tick;
                bestIdx = i;
            }
        }
    }
    if (bestIdx >= 0) {
        buf[bestIdx].valid = false;
        return true;
    }
    return false;
}

static void RecordSeen(SeenEvent* buf, int& nextIdx, uint8_t type, uint8_t button, int16_t delta, ULONGLONG now) {
    buf[nextIdx] = {type, button, delta, now, true};
    nextIdx = (nextIdx + 1) & (kSeenCap - 1);
}

static LRESULT CALLBACK MouseLLProc(int nCode, WPARAM wParam, LPARAM lParam);

static void ReinstallMouseHook(ULONGLONG now, bool force) {
    if (!force && now - g_lastRehookMs < 2000) return;
    g_lastRehookMs = now;
    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseLLProc, g_inputHinst, 0);
    if (!g_mouseHook) {
        g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseLLProc, GetModuleHandleW(nullptr), 0);
    }
    g_hookMissCount = 0;
}

static void EmitInputFromHook(uint8_t type, uint8_t button, int16_t delta) {
    const ULONGLONG now = GetTickCount64();
    g_hookMissCount = 0;
    if (ConsumeSeen(g_seenRaw, type, button, delta, now)) return;
    RecordSeen(g_seenHook, g_seenHookNext, type, button, delta, now);
    PushEvent(type, button, delta);
}

static void EmitInputFromRaw(uint8_t type, uint8_t button, int16_t delta) {
    const ULONGLONG now = GetTickCount64();
    if (ConsumeSeen(g_seenHook, type, button, delta, now)) {
        g_hookMissCount = 0;
        return;
    }
    RecordSeen(g_seenRaw, g_seenRawNext, type, button, delta, now);
    PushEvent(type, button, delta);
    if (++g_hookMissCount >= 2) {
        ReinstallMouseHook(now, false);
    }
}

static LRESULT CALLBACK MouseLLProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && lParam) {
        const MSLLHOOKSTRUCT* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        switch (wParam) {
            case WM_MOUSEMOVE: WakeRender(); break;
            case WM_LBUTTONDOWN: EmitInputFromHook(EV_BTN_DOWN, 0, 0); break;
            case WM_LBUTTONUP:   EmitInputFromHook(EV_BTN_UP, 0, 0); break;
            case WM_RBUTTONDOWN: EmitInputFromHook(EV_BTN_DOWN, 1, 0); break;
            case WM_RBUTTONUP:   EmitInputFromHook(EV_BTN_UP, 1, 0); break;
            case WM_MBUTTONDOWN: EmitInputFromHook(EV_BTN_DOWN, 2, 0); break;
            case WM_MBUTTONUP:   EmitInputFromHook(EV_BTN_UP, 2, 0); break;
            case WM_XBUTTONDOWN: EmitInputFromHook(EV_BTN_DOWN, 3, 0); break;
            case WM_XBUTTONUP:   EmitInputFromHook(EV_BTN_UP, 3, 0); break;
            case WM_MOUSEWHEEL: {
                const int16_t d = (int16_t)GET_WHEEL_DELTA_WPARAM(ms->mouseData);
                if (d != 0) EmitInputFromHook(EV_WHEEL, 0, d);
                break;
            }
            case WM_MOUSEHWHEEL: {
                const int16_t d = (int16_t)GET_WHEEL_DELTA_WPARAM(ms->mouseData);
                if (d != 0) EmitInputFromHook(EV_HWHEEL, 0, d);
                break;
            }
            default: break;
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static void UnregisterRawMouseInput() {
    RAWINPUTDEVICE rid = {};
    rid.usUsagePage = 0x01;
    rid.usUsage = 0x02;
    rid.dwFlags = RIDEV_REMOVE;
    rid.hwndTarget = nullptr;
    RegisterRawInputDevices(&rid, 1, sizeof(rid));
}

static bool RegisterRawMouseInput(HWND hwnd) {
    RAWINPUTDEVICE rid = {};
    rid.usUsagePage = 0x01;  // HID_USAGE_PAGE_GENERIC
    rid.usUsage = 0x02;      // HID_USAGE_GENERIC_MOUSE
    rid.dwFlags = RIDEV_INPUTSINK;
    rid.hwndTarget = hwnd;
    return RegisterRawInputDevices(&rid, 1, sizeof(rid)) != FALSE;
}

static LRESULT CALLBACK InputWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_INPUT: {
            UINT sz = 0;
            if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, nullptr, &sz,
                                sizeof(RAWINPUTHEADER)) == 0 &&
                sz > 0 && sz <= 128) {
                alignas(8) uint8_t buf[128];
                if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, buf, &sz,
                                    sizeof(RAWINPUTHEADER)) == sz) {
                    const RAWINPUT* ri = reinterpret_cast<const RAWINPUT*>(buf);
                    if (ri->header.dwType == RIM_TYPEMOUSE) {
                        const USHORT flags = ri->data.mouse.usButtonFlags;
                        if (ri->data.mouse.lLastX != 0 || ri->data.mouse.lLastY != 0) WakeRender();
                        if (flags & RI_MOUSE_LEFT_BUTTON_DOWN)   EmitInputFromRaw(EV_BTN_DOWN, 0, 0);
                        if (flags & RI_MOUSE_LEFT_BUTTON_UP)     EmitInputFromRaw(EV_BTN_UP, 0, 0);
                        if (flags & RI_MOUSE_RIGHT_BUTTON_DOWN)  EmitInputFromRaw(EV_BTN_DOWN, 1, 0);
                        if (flags & RI_MOUSE_RIGHT_BUTTON_UP)    EmitInputFromRaw(EV_BTN_UP, 1, 0);
                        if (flags & RI_MOUSE_MIDDLE_BUTTON_DOWN) EmitInputFromRaw(EV_BTN_DOWN, 2, 0);
                        if (flags & RI_MOUSE_MIDDLE_BUTTON_UP)   EmitInputFromRaw(EV_BTN_UP, 2, 0);
                        if (flags & (RI_MOUSE_BUTTON_4_DOWN | RI_MOUSE_BUTTON_5_DOWN)) {
                            EmitInputFromRaw(EV_BTN_DOWN, 3, 0);
                        }
                        if (flags & (RI_MOUSE_BUTTON_4_UP | RI_MOUSE_BUTTON_5_UP)) {
                            EmitInputFromRaw(EV_BTN_UP, 3, 0);
                        }
                        if (flags & RI_MOUSE_WHEEL) {
                            const int16_t d = (int16_t)ri->data.mouse.usButtonData;
                            if (d != 0) EmitInputFromRaw(EV_WHEEL, 0, d);
                        }
                        if (flags & RI_MOUSE_HWHEEL) {
                            const int16_t d = (int16_t)ri->data.mouse.usButtonData;
                            if (d != 0) EmitInputFromRaw(EV_HWHEEL, 0, d);
                        }
                    }
                }
            }
            return 0;
        }
        case WM_POWERBROADCAST:
            if (wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMESUSPEND) {
                RegisterRawMouseInput(hwnd);
                ReinstallMouseHook(GetTickCount64(), true);
            }
            return TRUE;
        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_UNLOCK || wParam == WTS_CONSOLE_CONNECT) {
                RegisterRawMouseInput(hwnd);
                ReinstallMouseHook(GetTickCount64(), true);
            }
            return 0;
        case WM_TIMER:
            if (wParam == 1 && !g_mouseHook) {
                ReinstallMouseHook(GetTickCount64(), false);
            }
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Cursor image capture and cache
// ---------------------------------------------------------------------------

// Immutable once built. Shared between every HCURSOR handle with identical pixels, so apps that
// re-create their cursor constantly (new handle, same picture) look like one steady cursor.
struct CursorImage {
    int w = 0, h = 0;               // padded image size
    float hx = 0.0f, hy = 0.0f;     // hotspot pixel index inside the padded image
    float comx = 0.0f, comy = 0.0f; // alpha centroid relative to hotspot
    float radius = 8.0f;            // max distance from hotspot to any visible pixel
    bool blank = false;
    bool direct = false;
    uint64_t contentId = 0;         // hash of size, hotspot and first frame
    std::vector<std::vector<uint32_t>> frames;  // premultiplied ARGB

    size_t Bytes() const {
        size_t n = sizeof(*this);
        for (size_t i = 0; i < frames.size(); ++i) n += frames[i].size() * sizeof(uint32_t);
        return n;
    }
};
using CursorImagePtr = std::shared_ptr<CursorImage>;

// Per-HCURSOR bookkeeping.
struct CacheEntry {
    CursorImagePtr img;       // null while this handle cannot be read
    ULONGLONG builtTick = 0;
    ULONGLONG lastUse = 0;
    ULONGLONG retryTick = 0;
    int fails = 0;
};

static uint64_t HashImageContent(const CursorImage& img) {
    uint64_t h = 1469598103934665603ULL;
    auto mix = [&h](uint64_t v) {
        h ^= v;
        h *= 1099511628211ULL;
    };
    mix((uint64_t)img.w);
    mix((uint64_t)img.h);
    mix((uint64_t)(int)img.hx);
    mix((uint64_t)(int)img.hy);
    if (!img.frames.empty()) {
        const std::vector<uint32_t>& f = img.frames[0];
        for (size_t i = 0; i < f.size(); ++i) mix(f[i]);
    }
    return h;
}

static size_t CountVisible(const std::vector<uint32_t>& f) {
    size_t n = 0;
    for (size_t i = 0; i < f.size(); ++i) {
        if ((f[i] >> 24) > 16) ++n;
    }
    return n;
}

static void OutlineInverted(std::vector<uint32_t>& out, const std::vector<uint8_t>& inverted, int W, int H) {
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            const size_t idx = (size_t)y * W + x;
            if (inverted[idx] || (out[idx] >> 24) != 0) continue;
            bool touches = false;
            for (int oy = -1; oy <= 1 && !touches; ++oy) {
                for (int ox = -1; ox <= 1; ++ox) {
                    const int nx = x + ox, ny = y + oy;
                    if (nx < 0 || ny < 0 || nx >= W || ny >= H) continue;
                    if (inverted[(size_t)ny * W + nx]) {
                        touches = true;
                        break;
                    }
                }
            }
            if (touches) out[idx] = 0xE0000000u;
        }
    }
}

struct CaptureSurface {
    HDC dc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBmp = nullptr;
    void* bits = nullptr;
    int W = 0, H = 0;
    std::vector<uint32_t> bufBlack, bufWhite;  // scratch reused between captures (no per-frame allocation)

    bool Init(int w, int h) {
        W = w;
        H = h;
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = W;
        bi.bmiHeader.biHeight = -H;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        dc = CreateCompatibleDC(nullptr);
        if (!dc) return false;
        dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib || !bits) {
            Cleanup();
            return false;
        }
        oldBmp = SelectObject(dc, dib);
        return true;
    }

    void Cleanup() {
        if (dc && oldBmp) SelectObject(dc, oldBmp);
        if (dib) DeleteObject(dib);
        if (dc) DeleteDC(dc);
        dc = nullptr;
        dib = nullptr;
        oldBmp = nullptr;
        bits = nullptr;
    }

    ~CaptureSurface() { Cleanup(); }
};

static bool RenderCursorFrame(CaptureSurface& surf, HCURSOR cur, int step, int cw, int ch, int margin,
                              std::vector<uint32_t>& out) {
    const int W = surf.W;
    const int H = surf.H;
    const size_t count = (size_t)W * (size_t)H;
    const size_t bytes = count * 4;

    std::vector<uint32_t>& onBlack = surf.bufBlack;
    std::vector<uint32_t>& onWhite = surf.bufWhite;
    onBlack.resize(count);
    onWhite.resize(count);

    memset(surf.bits, 0x00, bytes);
    const BOOL ok1 = DrawIconEx(surf.dc, margin, margin, cur, cw, ch, (UINT)step, nullptr, DI_NORMAL);
    GdiFlush();
    memcpy(onBlack.data(), surf.bits, bytes);

    memset(surf.bits, 0xFF, bytes);
    const BOOL ok2 = DrawIconEx(surf.dc, margin, margin, cur, cw, ch, (UINT)step, nullptr, DI_NORMAL);
    GdiFlush();
    memcpy(onWhite.data(), surf.bits, bytes);

    if (!ok1 || !ok2) return false;

    out.assign(count, 0);
    std::vector<uint8_t> inverted(count, 0);
    bool anyInverted = false;

    for (size_t i = 0; i < count; ++i) {
        const uint32_t b = onBlack[i];
        const uint32_t w = onWhite[i];
        int pb = (int)(b & 255), pg = (int)((b >> 8) & 255), pr = (int)((b >> 16) & 255);
        const int wb = (int)(w & 255), wg = (int)((w >> 8) & 255), wr = (int)((w >> 16) & 255);
        int diff = ((wr - pr) + (wg - pg) + (wb - pb)) / 3;
        if (diff < -48) {
            inverted[i] = 1;
            anyInverted = true;
            out[i] = 0xFFFFFFFFu;
            continue;
        }
        if (diff < 0) diff = 0;
        const int a = 255 - diff;
        if (a <= 2) {
            out[i] = 0;
            continue;
        }
        if (pr > a) pr = a;
        if (pg > a) pg = a;
        if (pb > a) pb = a;
        out[i] = ((uint32_t)a << 24) | ((uint32_t)pr << 16) | ((uint32_t)pg << 8) | (uint32_t)pb;
    }

    if (anyInverted) OutlineInverted(out, inverted, W, H);
    return true;
}

static bool DirectCapture(HBITMAP hbmColor, HBITMAP hbmMask, int cw, int ch, int margin,
                          std::vector<uint32_t>& out) {
    const int W = cw + 2 * margin;
    const int H = ch + 2 * margin;
    out.assign((size_t)W * (size_t)H, 0);
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return false;

    const size_t n = (size_t)cw * (size_t)ch;
    std::vector<uint32_t> color(n, 0), andMask(n, 0), xorMask;
    bool haveColor = false, haveMask = false, anyAlpha = false;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    if (hbmColor) {
        bi.bmiHeader.biWidth = cw;
        bi.bmiHeader.biHeight = -ch;
        haveColor = GetDIBits(dc, hbmColor, 0, (UINT)ch, color.data(), &bi, DIB_RGB_COLORS) == ch;
        if (haveColor) {
            for (size_t i = 0; i < n; ++i) {
                if (color[i] >> 24) {
                    anyAlpha = true;
                    break;
                }
            }
        }
    }
    if (hbmMask) {
        BITMAP mb = {};
        if (GetObjectW(hbmMask, sizeof(mb), &mb) && mb.bmWidth > 0 && mb.bmHeight >= ch) {
            const int mw = mb.bmWidth;
            const int mh = mb.bmHeight;
            std::vector<uint32_t> mm((size_t)mw * (size_t)mh, 0);
            bi.bmiHeader.biWidth = mw;
            bi.bmiHeader.biHeight = -mh;
            if (GetDIBits(dc, hbmMask, 0, (UINT)mh, mm.data(), &bi, DIB_RGB_COLORS) == mh) {
                haveMask = true;
                const int copyW = MinI(cw, mw);
                for (int y = 0; y < ch; ++y) {
                    for (int x = 0; x < copyW; ++x) {
                        andMask[(size_t)y * cw + x] = mm[(size_t)y * mw + x];
                    }
                }
                if (!hbmColor && mh >= 2 * ch) {
                    xorMask.assign(n, 0);
                    for (int y = 0; y < ch; ++y) {
                        for (int x = 0; x < copyW; ++x) {
                            xorMask[(size_t)y * cw + x] = mm[(size_t)(y + ch) * mw + x];
                        }
                    }
                }
            }
        }
    }
    DeleteDC(dc);
    if (!haveColor && xorMask.empty()) return false;

    std::vector<uint8_t> inverted((size_t)W * (size_t)H, 0);
    bool anyInverted = false;

    for (int y = 0; y < ch; ++y) {
        for (int x = 0; x < cw; ++x) {
            const size_t i = (size_t)y * cw + x;
            const size_t dstIdx = (size_t)(y + margin) * W + (size_t)(x + margin);
            uint32_t px = 0;
            if (haveColor && anyAlpha) {
                const uint32_t c = color[i];
                const uint32_t a = c >> 24;
                if (a) {
                    const uint32_t r = ((c >> 16) & 255u) * a / 255u;
                    const uint32_t g = ((c >> 8) & 255u) * a / 255u;
                    const uint32_t b = (c & 255u) * a / 255u;
                    px = (a << 24) | (r << 16) | (g << 8) | b;
                }
            } else {
                const bool andBit = haveMask ? ((andMask[i] & 0xFFu) != 0) : false;
                uint32_t rgb = 0;
                if (haveColor) rgb = color[i] & 0xFFFFFFu;
                else if (!xorMask.empty()) rgb = xorMask[i] & 0xFFFFFFu;
                if (!andBit) {
                    px = 0xFF000000u | rgb;
                } else if (rgb != 0) {
                    px = 0xFFFFFFFFu;
                    inverted[dstIdx] = 1;
                    anyInverted = true;
                }
            }
            out[dstIdx] = px;
        }
    }
    if (anyInverted) OutlineInverted(out, inverted, W, H);
    return true;
}

// quick = capture only the first frame and fill contentId (cheap; used to identify a handle).
static bool BuildCursorImage(HCURSOR cur, CursorImage& img, bool quick = false) {
    const ULONGLONG startMs = GetTickCount64();

    ICONINFO ii = {};
    if (!GetIconInfo(cur, &ii)) return false;

    int cw = 0, ch = 0;
    BITMAP bm = {};
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm)) {
        cw = bm.bmWidth;
        ch = bm.bmHeight;
    } else if (ii.hbmMask && GetObjectW(ii.hbmMask, sizeof(bm), &bm)) {
        cw = bm.bmWidth;
        ch = bm.bmHeight / 2;
    }

    if (cw <= 0 || ch <= 0 || cw > 512 || ch > 512) {
        if (ii.hbmColor) DeleteObject(ii.hbmColor);
        if (ii.hbmMask) DeleteObject(ii.hbmMask);
        return false;
    }

    const int hotX = ClampI((int)ii.xHotspot, 0, cw - 1);
    const int hotY = ClampI((int)ii.yHotspot, 0, ch - 1);

    CaptureSurface surf;
    const bool surfOk = surf.Init(cw + 2 * kImageMargin, ch + 2 * kImageMargin);

    std::vector<uint32_t> f0;
    bool haveF0 = false, usedDirect = false;
    if (surfOk) {
        haveF0 = RenderCursorFrame(surf, cur, 0, cw, ch, kImageMargin, f0);
    }
    if (!haveF0 || CountVisible(f0) < 4) {
        std::vector<uint32_t> d;
        if (DirectCapture(ii.hbmColor, ii.hbmMask, cw, ch, kImageMargin, d) && CountVisible(d) >= 4) {
            f0 = std::move(d);
            haveF0 = true;
            usedDirect = true;
        }
    }
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    if (!haveF0) return false;

    img.frames.clear();
    img.frames.push_back(std::move(f0));
    img.direct = usedDirect;
    img.blank = CountVisible(img.frames[0]) < 2;

    img.w = cw + 2 * kImageMargin;
    img.h = ch + 2 * kImageMargin;
    img.hx = (float)(hotX + kImageMargin);
    img.hy = (float)(hotY + kImageMargin);
    img.contentId = HashImageContent(img);
    if (quick) return true;

    bool animated = false;
    if (!usedDirect && surfOk && !img.blank) {
        std::vector<uint32_t> f1, f2;
        if (RenderCursorFrame(surf, cur, 1, cw, ch, kImageMargin, f1) && f1 != img.frames[0]) {
            animated = true;
        } else if (RenderCursorFrame(surf, cur, 2, cw, ch, kImageMargin, f2) && f2 != img.frames[0]) {
            animated = true;
        }
    }
    if (animated) {
        for (int step = 1; step < kMaxAniFrames; ++step) {
            if (GetTickCount64() - startMs > kMaxAniCaptureMs) break;
            std::vector<uint32_t> f;
            if (!RenderCursorFrame(surf, cur, step, cw, ch, kImageMargin, f)) break;
            if (step >= 2 && f == img.frames[0]) break;
            if (CountVisible(f) < 2) break;
            img.frames.push_back(std::move(f));
        }
    }


    double sumA = 0.0, sx = 0.0, sy = 0.0;
    float radius = 0.0f;
    const std::vector<uint32_t>& f0r = img.frames[0];
    for (int y = 0; y < img.h; ++y) {
        for (int x = 0; x < img.w; ++x) {
            const uint32_t a = f0r[(size_t)y * img.w + x] >> 24;
            if (a > 32) {
                sumA += a;
                sx += (double)a * (x - img.hx);
                sy += (double)a * (y - img.hy);
            }
        }
    }
    for (size_t fi = 0; fi < img.frames.size(); ++fi) {
        for (int y = 0; y < img.h; ++y) {
            for (int x = 0; x < img.w; ++x) {
                if ((img.frames[fi][(size_t)y * img.w + x] >> 24) > 8) {
                    const float dx = (float)x - img.hx;
                    const float dy = (float)y - img.hy;
                    const float d = sqrtf(dx * dx + dy * dy);
                    if (d > radius) radius = d;
                }
            }
        }
    }
    if (sumA > 0.0) {
        img.comx = (float)(sx / sumA);
        img.comy = (float)(sy / sumA);
    } else {
        img.comx = 0.0f;
        img.comy = 0.0f;
    }
    img.radius = radius < 8.0f ? 8.0f : radius + 1.5f;
    return true;
}

// ---------------------------------------------------------------------------
// Bilinear sampling of premultiplied ARGB
// ---------------------------------------------------------------------------

static inline uint32_t Fetch(const uint32_t* p, int w, int h, int x, int y) {
    return (x < 0 || y < 0 || x >= w || y >= h) ? 0u : p[(size_t)y * w + x];
}

static inline uint32_t SampleBilinear(const uint32_t* p, int w, int h, float u, float v) {
    const int x0 = (int)floorf(u);
    const int y0 = (int)floorf(v);
    const float fx = u - (float)x0;
    const float fy = v - (float)y0;
    const uint32_t c00 = Fetch(p, w, h, x0, y0);
    if (fx < 0.002f && fy < 0.002f) return c00;
    const uint32_t c10 = Fetch(p, w, h, x0 + 1, y0);
    const uint32_t c01 = Fetch(p, w, h, x0, y0 + 1);
    const uint32_t c11 = Fetch(p, w, h, x0 + 1, y0 + 1);
    const uint32_t w11 = (uint32_t)(fx * fy * 256.0f + 0.5f);
    const uint32_t w10 = (uint32_t)(fx * (1.0f - fy) * 256.0f + 0.5f);
    const uint32_t w01 = (uint32_t)((1.0f - fx) * fy * 256.0f + 0.5f);
    uint32_t sum = w11 + w10 + w01;
    if (sum > 256) sum = 256;
    const uint32_t w00 = 256 - sum;
    uint32_t out = 0;
    for (int sh = 0; sh < 32; sh += 8) {
        uint32_t c = (((c00 >> sh) & 255u) * w00 + ((c10 >> sh) & 255u) * w10 +
                      ((c01 >> sh) & 255u) * w01 + ((c11 >> sh) & 255u) * w11 + 128u) >> 8;
        if (c > 255u) c = 255u;
        out |= c << sh;
    }
    return out;
}

// ---------------------------------------------------------------------------
// Dynamic APIs (Magnification, DPI, Z-Order Window Bands, WTS Session)
// ---------------------------------------------------------------------------

// MagShowSystemCursor, published for the crash filter (null while Magnification is not loaded).
static std::atomic<BOOL(WINAPI*)(BOOL)> g_magShowFn{nullptr};

struct MagApi {
    HMODULE mod = nullptr;
    BOOL(WINAPI* init)() = nullptr;
    BOOL(WINAPI* uninit)() = nullptr;
    BOOL(WINAPI* show)(BOOL) = nullptr;
    bool initialized = false;

    bool Load() {
        mod = LoadLibraryExW(L"magnification.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!mod) return false;
        init = (decltype(init))GetProcAddress(mod, "MagInitialize");
        uninit = (decltype(uninit))GetProcAddress(mod, "MagUninitialize");
        show = (decltype(show))GetProcAddress(mod, "MagShowSystemCursor");
        if (!init || !uninit || !show) return false;
        initialized = init() != FALSE;
        if (initialized) {
            // An instance that was killed while the pointer was hidden cannot show it again; do it now,
            // before this instance hides anything.
            show(TRUE);
            g_magShowFn.store(show);
        }
        return initialized;
    }

    void Unload() {
        if (initialized && show) show(TRUE);
        g_magShowFn.store(nullptr);
        if (initialized && uninit) uninit();
        initialized = false;
        if (mod) FreeLibrary(mod);
        mod = nullptr;
        init = nullptr;
        uninit = nullptr;
        show = nullptr;
    }

    bool Reload() {
        Unload();
        return Load();
    }
};

typedef HRESULT(WINAPI* PFN_SHQueryUserNotificationState)(int*);
typedef void*(WINAPI* PFN_SetThreadDpiAwarenessContext)(void*);
typedef HWND(WINAPI* PFN_CreateWindowInBand)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int,
                                             HWND, HMENU, HINSTANCE, LPVOID, DWORD);
typedef BOOL(WINAPI* PFN_WTSRegisterSessionNotification)(HWND, DWORD);
typedef BOOL(WINAPI* PFN_WTSUnRegisterSessionNotification)(HWND);

// ---------------------------------------------------------------------------
// Overlay window procedure
// ---------------------------------------------------------------------------

static LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_DISPLAYCHANGE:
            g_displayDirty.store(true);
            break;
        case WM_DPICHANGED:
        case WM_SETTINGCHANGE:
            g_displayDirty.store(true);
            g_themeDirty.store(true);
            break;
        default:
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static BOOL CALLBACK MonitorEnumProc(HMONITOR, HDC, LPRECT rc, LPARAM lp) {
    reinterpret_cast<std::vector<RECT>*>(lp)->push_back(*rc);
    return TRUE;
}

static bool IsNonOccludingWindowClass(HWND w) {
    wchar_t cls[80] = {};
    if (!GetClassNameW(w, cls, 80)) return true;
    return wcscmp(cls, L"Progman") == 0 ||
           wcscmp(cls, L"WorkerW") == 0 ||
           wcscmp(cls, L"EdgeUiInputTopWndClass") == 0 ||
           wcscmp(cls, L"EdgeUiInputWndClass") == 0 ||
           wcscmp(cls, L"DummyDWMListenerWindow") == 0 ||
           wcscmp(cls, L"ForegroundStaging") == 0 ||
           wcscmp(cls, L"ApplicationManager_ImmersiveShellWindow") == 0 ||
           wcscmp(cls, L"ApplicationManager_DesktopShellWindow") == 0 ||
           wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
           wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
           wcscmp(cls, L"Shell_InputSwitchTopLevelWindow") == 0 ||
           wcscmp(cls, L"TaskListThumbnailWnd") == 0 ||
           wcscmp(cls, L"tooltips_class32") == 0 ||
           wcscmp(cls, L"SysShadow") == 0;
}

// The overlay window explorer.exe created in the UIAccess / system tools band (above Start, Search and the
// notification center), looked up afresh each time so a reused handle is never drawn into.
static HWND FindBandWindow(HWND failed) {
    DWORD shellPid = 0;
    if (HWND sh = GetShellWindow()) GetWindowThreadProcessId(sh, &shellPid);
    for (HWND b = FindWindowExW(nullptr, nullptr, BAND_CLASS, nullptr); b;
         b = FindWindowExW(nullptr, b, BAND_CLASS, nullptr)) {
        DWORD owner = 0;
        if (b != failed && GetWindowThreadProcessId(b, &owner) && (!shellPid || owner == shellPid)) return b;
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// The engine: overlay window, physics and rendering (lives on the render thread)
// ---------------------------------------------------------------------------

class Engine {
public:
    bool Init();
    void Run();
    void Shutdown();

private:
    void SyncSettings();
    void Periodic(ULONGLONG nowMs);
    void RefreshMonitors();
    void RefreshSysCursors();
    void UpdatePaused();
    bool IsFullscreenAppActive();
    CursorKind ClassifyCursor(HCURSOR h) const;
    bool IsSubtleCursor(HCURSOR h) const;
    bool IsSystemCursor(HCURSOR h) const;
    bool InsideAll(int x, int y, const RECT* clip) const;
    bool IsOccludedAt(int ix, int iy, HWND* outBlocker = nullptr) const;
    void ClearCursorCache();

    CursorImagePtr GetCursorImage(HCURSOR cur, ULONGLONG now);
    CursorImagePtr BuildImage(HCURSOR cur);
    CursorImagePtr FindByContent(const CursorImage& probe);
    void TrimCache(HCURSOR keep, ULONGLONG now);

    uint64_t ResolveStable(ULONGLONG now, uint64_t obsKey, HCURSOR obsHandle, bool& pending);
    bool InGrace(ULONGLONG now, ULONGLONG graceMs);
    void ClearGrace();

    void ApplyButtonEvent(bool down, uint8_t button, CursorKind kind, bool special, float live, float clickGain);
    void Frame(float dt, ULONGLONG nowMs);
    void Deactivate();
    void SoftDeactivate();
    void ResetDynamics();
    void EnterCooldown(ULONGLONG nowMs, ULONGLONG durationMs, bool reloadMag, const wchar_t* reason);
    bool SetNativeHidden(bool hide);
    bool EnsureCanvas(int size);
    void DestroyCanvas();
    size_t RasterizeToBuffer(uint32_t* dst, const CursorImage& img, const std::vector<uint32_t>& src,
                             const Mat2& Ain, Vec2 offset, int& outX0, int& outY0, int& outX1, int& outY1);
    size_t Rasterize(const CursorImage& img, const std::vector<uint32_t>& src, const Mat2& A, Vec2 offset,
                     Vec2 blurVec, float blurDTheta, bool blurActive);
    void BlendFade(const CursorImage& old, const std::vector<uint32_t>& src, const Mat2& A, Vec2 offset,
                   float t);
    bool PresentOverlay(int ix, int iy, BYTE alpha);
    void FlushEvents();

    double NowSec() const;
    void SleepSeconds(double sec);
    void WaitNextFrame();
    void WaitForWork(DWORD timeoutMs, bool checkMoved);
    void ResolveTarget();
    void HideTarget();
    void RaiseTarget();
    void ShowTarget();
    DWORD AsyncFlag() const { return (m_target && m_target == m_band) ? SWP_ASYNCWINDOWPOS : 0; }
    void PumpMessages();

    // --- state ---
    Settings m_S;
    int m_settingsVer = -1;
    bool m_down = false;

    HINSTANCE m_hinst = nullptr;
    wchar_t m_className[64] = {};
    HWND m_hwnd = nullptr;     // this process's own fallback overlay window
    HWND m_band = nullptr;     // explorer.exe's band window, when it exists
    HWND m_target = nullptr;   // the window frames are drawn into: m_band, else m_hwnd
    HWND m_bandFailed = nullptr;
    ULONGLONG m_bandFailedMs = 0;
    HWND m_bandWatched = nullptr;
    ULONGLONG m_tBand = 0;
    ATOM m_class = 0;
    HDC m_memDc = nullptr;
    HBITMAP m_dib = nullptr;
    HGDIOBJ m_stockBmp = nullptr;
    uint32_t* m_bits = nullptr;
    int m_canvasSize = 0;
    bool m_visible = false;
    size_t m_lastVisiblePx = 0;

    // motion blur scratch buffers (allocated lazily when blur is active)
    std::vector<uint32_t> m_tempBuf;
    std::vector<AccumPx> m_accumBuf;
    bool m_wasBlurred = false;

    MagApi m_mag;
    bool m_nativeHidden = false;
    bool m_softHidden = false;  // overlay hidden (typing / app hid the pointer) but the native cursor stays suppressed
    int m_softX = 0, m_softY = 0;
    ULONGLONG m_hiddenAtMs = 0;
    ULONGLONG m_cooldownUntilMs = 0;
    bool m_needMagReload = false;
    int m_selfVanishStrikes = 0;
    int m_arrowBlankStrikes = 0;
    int m_presentFails = 0;
    bool m_logRaster = false;

    LARGE_INTEGER m_freq = {};
    double m_lastT = 0.0;
    double m_deadline = 0.0;
    HANDLE m_timer = nullptr;

    std::vector<RECT> m_monitors;
    ULONGLONG m_tMon = 0, m_tSys = 0, m_tEnv = 0, m_tTop = 0, m_tOcc = 0;
    bool m_paused = false;
    bool m_occluded = false;
    HWND m_lastBlocker = nullptr;
    PFN_SHQueryUserNotificationState m_quns = nullptr;

    HCURSOR m_hArrow = nullptr, m_hIbeam = nullptr, m_hSizeNS = nullptr, m_hSizeWE = nullptr,
            m_hSizeNWSE = nullptr, m_hSizeNESW = nullptr, m_hSizeAll = nullptr,
            m_hHand = nullptr, m_hWait = nullptr, m_hAppStarting = nullptr,
            m_hCross = nullptr, m_hNo = nullptr, m_hHelp = nullptr;

    std::unordered_map<HCURSOR, CacheEntry> m_cache;
    std::unordered_map<uint64_t, std::weak_ptr<CursorImage>> m_byContent;  // identical pixels -> one image

    // active tracking
    bool m_active = false;
    bool m_prevValid = false;
    bool m_forceRaster = true;
    HCURSOR m_curHandle = nullptr;
    CursorImagePtr m_curImg;
    uint64_t m_curContentId = 0;
    ULONGLONG m_aniStart = 0;
    size_t m_lastFrameIdx = 0;
    int m_lastIx = 0, m_lastIy = 0;

    // physics
    Vec2 m_prevPos, m_velF, m_accF, m_peakVel;
    float m_theta = 0.0f, m_omega = 0.0f;
    float m_clickX = 0.0f, m_clickV = 0.0f;
    float m_wallX = 0.0f, m_wallV = 0.0f;
    Vec2 m_wallN = {1.0f, 0.0f};
    Vec2 m_scrape;
    bool m_contact[4] = {false, false, false, false};

    // scroll-driven spin state (allows all cursors to nudge & spin freely when scrolled)
    bool m_scrollSpin = false;
    ULONGLONG m_lastScrollMs = 0;

    // screen-edge rebound bump & floaty stretchy cursor-switch animations
    Vec2 m_bumpPos, m_bumpVel;
    float m_popX = 0.0f, m_popV = 0.0f;
    float m_morphX = 0.0f, m_morphV = 0.0f;
    Vec2 m_morphAxis = {0.0f, 1.0f};
    float m_floatY = 0.0f, m_floatV = 0.0f;
    ULONGLONG m_lastSwitchMs = 0;
    float m_switchSign = 1.0f;

    // rapid cursor-switch rate tracker (sliding 1-second window)
    static constexpr int kSwitchHistCap = 32;
    ULONGLONG m_switchTimes[kSwitchHistCap] = {};
    int m_switchTimeCount = 0;
    int m_switchTimeHead = 0;
    bool m_rapidSwitch = false;

    // fallback button polling (ensures clicks still work over elevated UIPI windows)
    bool m_pollBtnDown[3] = {false, false, false};
    ULONGLONG m_lastBtnEventMs[3] = {0, 0, 0};

    float m_specStretch = 0.0f;
    float m_holdBlend = 0.0f;
    float m_waitPhase = 0.0f;
    float m_shakeAmp = 0.0f, m_shakePhase = 0.0f;
    float m_live = 1.0f;
    float m_accum = 0.0f;

    // --- stability layer ---
    struct KeySample {
        ULONGLONG t;
        uint64_t key;     // 0 = hidden, otherwise image content id (or handle bits if unreadable)
        HCURSOR h;
    };
    KeySample m_hist[kHistCap] = {};
    int m_histHead = 0, m_histCount = 0;
    bool m_stableInit = false;
    uint64_t m_stableKey = 0;
    HCURSOR m_stableHandle = nullptr;
    ULONGLONG m_graceStartMs = 0;
    bool m_graceExpired = false;
    ULONGLONG m_tRaise = 0;
    ULONGLONG m_lastMoveMs = 0;
    bool m_idleHint = false;

    // --- shape cross-fade (old picture melts into the new one) ---
    CursorImagePtr m_fadeImg;
    size_t m_fadeFrame = 0;
    ULONGLONG m_fadeStartMs = 0;
    std::vector<uint32_t> m_fadeBuf;
    int m_box[4] = {0, 0, -1, -1};  // bounding box of the last rasterized frame (x0, y0, x1, y1)

    // --- appear animation ---
    bool m_everShown = false;
    bool m_hidSeen = false;
    ULONGLONG m_hidSinceMs = 0, m_hidLastMs = 0;
    bool m_appearing = false;
    ULONGLONG m_appearStartMs = 0;
    BYTE m_lastAlpha = 255;

    // --- press depth / double-click ---
    float m_press = 0.0f;
    ULONGLONG m_lastDownMs[4] = {0, 0, 0, 0};

    // --- jelly stop ---
    bool m_jellyArmed = false;
    float m_jellyPeak = 0.0f;
    Vec2 m_jellyDir = {1.0f, 0.0f};
    ULONGLONG m_lastJellyMs = 0;

    // --- shake to find ---
    AxisTurn m_turnX, m_turnY;
    ULONGLONG m_turnTimes[kTurnCap] = {};
    int m_turnCount = 0, m_turnHead = 0;
    ULONGLONG m_lastTurnMs = 0;
    bool m_shakeOn = false;
    float m_shakeS = 0.0f, m_shakeV = 0.0f;  // enlargement above 1.0x and its velocity
};

// ---- timing ---------------------------------------------------------------

double Engine::NowSec() const {
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)m_freq.QuadPart;
}

void Engine::SleepSeconds(double sec) {
    if (sec <= 0.0) return;
    if (m_timer) {
        LARGE_INTEGER due;
        due.QuadPart = -(LONGLONG)(sec * 1e7);
        if (due.QuadPart > -1) due.QuadPart = -1;
        if (SetWaitableTimer(m_timer, &due, 0, nullptr, nullptr, FALSE)) {
            HANDLE h[2] = {g_stopEvent, m_timer};
            WaitForMultipleObjects(2, h, FALSE, INFINITE);
            return;
        }
    }
    WaitForSingleObject(g_stopEvent, (DWORD)(sec * 1000.0 + 0.5));
}

void Engine::WaitNextFrame() {
    if (!m_active) {
        // Overlay inactive (pointer hidden, cooldown, paused): block on the wake event instead of polling.
        WaitForWork(m_paused ? kPausedWaitMs : kInactiveWaitMs, false);
        // A fast mouse can signal the wake event up to 1000 times a second; don't spin faster than ~60 Hz.
        const double since = NowSec() - m_lastT;
        if (since < kInactiveMinPeriodSec) {
            WaitForSingleObject(g_stopEvent, (DWORD)((kInactiveMinPeriodSec - since) * 1000.0 + 1.0));
        }
        m_deadline = NowSec();
        return;
    }
    if (m_S.targetFps <= 0) {
        const HRESULT hr = DwmFlush();
        if (FAILED(hr)) {
            SleepSeconds(1.0 / 120.0);
            return;
        }
        const double since = NowSec() - m_lastT;
        if (since < 0.001) SleepSeconds(0.001 - since);
        return;
    }
    const double period = 1.0 / (double)m_S.targetFps;
    m_deadline += period;
    const double now = NowSec();
    if (m_deadline < now - 3.0 * period) m_deadline = now;
    const double remaining = m_deadline - now;
    if (remaining > 0.0) SleepSeconds(remaining);
}

// Blocks until the stop event, the wake event (the input thread signals it on every mouse move, click and
// scroll), a window message, or `timeoutMs`. The timeout is only a safety net for changes that arrive without
// input (a cursor shape change, the paused state). `checkMoved` is for the at-rest case, where the overlay
// already sits at the cursor: it skips the wait if the cursor moved or an event is queued while the idle flag
// was being published.
void Engine::WaitForWork(DWORD timeoutMs, bool checkMoved) {
    g_renderIdle.store(true, std::memory_order_seq_cst);

    bool skip = false;
    if (checkMoved) {
        POINT p = {};
        const bool moved = GetCursorPos(&p) && (p.x != m_lastIx || p.y != m_lastIy);
        const bool queued = g_ringHead.load(std::memory_order_acquire) != g_ringTail.load(std::memory_order_acquire);
        skip = moved || queued;
    }
    if (!skip) {
        HANDLE h[2] = {g_stopEvent, g_wakeEvent};
        const DWORD n = g_wakeEvent ? 2 : 1;
        // MsgWait so the overlay window's own messages (display change, DPI) are never left waiting.
        MsgWaitForMultipleObjectsEx(n, h, timeoutMs, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
    }
    g_renderIdle.store(false, std::memory_order_relaxed);
    m_deadline = NowSec();
}

void Engine::PumpMessages() {
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

// ---- setup ----------------------------------------------------------------

bool Engine::Init() {
    QueryPerformanceFrequency(&m_freq);

    m_hinst = (HINSTANCE)&__ImageBase;

    RefreshSysCursors();

    HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    if (!shell32) shell32 = LoadLibraryW(L"shell32.dll");
    if (shell32) {
        m_quns = (PFN_SHQueryUserNotificationState)GetProcAddress(shell32, "SHQueryUserNotificationState");
    }

    lstrcpynW(m_className, OVERLAY_CLASS, 64);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = m_hinst;
    wc.lpszClassName = m_className;
    m_class = RegisterClassExW(&wc);
    if (!m_class) {
        Wh_Log(L"RegisterClassExW failed (%lu)", GetLastError());
        return false;
    }

    const DWORD exStyle =
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;

    // Fallback overlay window of this process. It stays hidden while explorer.exe's band window (above Start,
    // Search and the notification center) exists; see ResolveTarget().
    m_hwnd = CreateWindowExW(exStyle, m_className, L"Animated Dynamic Cursor Overlay", WS_POPUP,
                             0, 0, 1, 1, nullptr, nullptr, m_hinst, nullptr);
    if (!m_hwnd) {
        Wh_Log(L"Overlay window creation failed (%lu)", GetLastError());
        return false;
    }
    m_target = m_hwnd;
    ResolveTarget();

    m_memDc = CreateCompatibleDC(nullptr);
    if (!m_memDc) return false;

    m_timer = CreateWaitableTimerExW(nullptr, nullptr, 0x00000002 /*HIGH_RESOLUTION*/, TIMER_ALL_ACCESS);
    if (!m_timer) m_timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);

    const bool magLoaded = m_mag.Load();
    if (!magLoaded) {
        m_needMagReload = true;
        m_cooldownUntilMs = GetTickCount64() + 2000;
        Wh_Log(L"Magnification API unavailable at startup; will retry automatically.");
    }

    DIAG(L"Init: hwnd=%llx band=%llx mag=%d",
         (unsigned long long)(uintptr_t)m_hwnd, (unsigned long long)(uintptr_t)m_band, magLoaded ? 1 : 0);

    RefreshMonitors();
    SyncSettings();
    m_lastT = NowSec();
    m_deadline = m_lastT;
    return true;
}

// Picks the window frames are drawn into: explorer.exe's band window if there is one, else our own window.
void Engine::ResolveTarget() {
    // A failure streak (a display change, say) must not keep the overlay below Start for good.
    if (m_bandFailed && GetTickCount64() - m_bandFailedMs > kBandRetryMs) m_bandFailed = nullptr;
    HWND band = FindBandWindow(m_bandFailed);
    if (band != m_band || !m_target) {
        if (m_visible) {
            HideTarget();
            m_visible = false;
        }
        m_band = band;
        m_target = band ? band : m_hwnd;
        m_bandWatched = nullptr;
    }
    // explorer hides its window as soon as this process ends, however it ends, so a crashed or killed mod
    // never leaves its last frame on screen.
    if (m_band && m_band != m_bandWatched) {
        PostMessageW(m_band, WM_APP_WATCH, GetCurrentProcessId(), 0);
        m_bandWatched = m_band;
    }
}

// The band window belongs to explorer.exe, so none of these may wait for it to answer: async positioning.
void Engine::HideTarget() {
    if (!m_target) return;
    SetWindowPos(m_target, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_HIDEWINDOW | AsyncFlag());
}

void Engine::RaiseTarget() {
    if (!m_target) return;
    SetWindowPos(m_target, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | AsyncFlag());
}

// Position and size are set by UpdateLayeredWindow, so showing never carries a (possibly stale) rectangle.
void Engine::ShowTarget() {
    if (!m_target) return;
    SetWindowPos(m_target, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW | AsyncFlag());
}

void Engine::SyncSettings() {
    const int v = g_settingsVer.load(std::memory_order_acquire);
    if (v == m_settingsVer) return;
    if (g_settingsCsReady) {
        EnterCriticalSection(&g_settingsCs);
        m_S = g_shared;
        LeaveCriticalSection(&g_settingsCs);
    }
    m_settingsVer = v;
    m_cooldownUntilMs = 0;
    m_arrowBlankStrikes = 0;
    m_selfVanishStrikes = 0;
    m_presentFails = 0;
    m_forceRaster = true;
    m_deadline = NowSec();
    m_tEnv = 0;
}

void Engine::RefreshMonitors() {
    std::vector<RECT> list;
    EnumDisplayMonitors(nullptr, nullptr, MonitorEnumProc, reinterpret_cast<LPARAM>(&list));
    if (!list.empty()) m_monitors.swap(list);
}

void Engine::RefreshSysCursors() {
    m_hArrow = LoadCursorW(nullptr, IDC_ARROW);
    m_hIbeam = LoadCursorW(nullptr, IDC_IBEAM);
    m_hSizeNS = LoadCursorW(nullptr, IDC_SIZENS);
    m_hSizeWE = LoadCursorW(nullptr, IDC_SIZEWE);
    m_hSizeNWSE = LoadCursorW(nullptr, IDC_SIZENWSE);
    m_hSizeNESW = LoadCursorW(nullptr, IDC_SIZENESW);
    m_hSizeAll = LoadCursorW(nullptr, IDC_SIZEALL);
    m_hHand = LoadCursorW(nullptr, IDC_HAND);
    m_hWait = LoadCursorW(nullptr, IDC_WAIT);
    m_hAppStarting = LoadCursorW(nullptr, IDC_APPSTARTING);
    m_hCross = LoadCursorW(nullptr, IDC_CROSS);
    m_hNo = LoadCursorW(nullptr, IDC_NO);
    m_hHelp = LoadCursorW(nullptr, IDC_HELP);
}

CursorKind Engine::ClassifyCursor(HCURSOR h) const {
    if (!h) return CursorKind::Normal;
    if (h == m_hHand) return CursorKind::Hand;
    if (h == m_hIbeam) return CursorKind::IBeam;
    if (h == m_hSizeNS) return CursorKind::ResizeNS;
    if (h == m_hSizeWE) return CursorKind::ResizeWE;
    if (h == m_hSizeNWSE) return CursorKind::ResizeNWSE;
    if (h == m_hSizeNESW) return CursorKind::ResizeNESW;
    if (h == m_hSizeAll) return CursorKind::SizeAll;
    if (h == m_hWait || h == m_hAppStarting) return CursorKind::Wait;
    if (h == m_hCross) return CursorKind::Cross;
    if (h == m_hNo) return CursorKind::No;
    return CursorKind::Normal;
}

bool Engine::IsSubtleCursor(HCURSOR h) const {
    return h && (h == m_hIbeam || h == m_hSizeNS || h == m_hSizeWE || h == m_hSizeNWSE ||
                 h == m_hSizeNESW || h == m_hSizeAll);
}

bool Engine::IsSystemCursor(HCURSOR h) const {
    return h && (h == m_hArrow || h == m_hIbeam || h == m_hSizeNS || h == m_hSizeWE ||
                 h == m_hSizeNWSE || h == m_hSizeNESW || h == m_hSizeAll || h == m_hHand ||
                 h == m_hWait || h == m_hAppStarting || h == m_hCross || h == m_hNo || h == m_hHelp);
}

bool Engine::InsideAll(int x, int y, const RECT* clip) const {
    if (clip && (x < clip->left || x >= clip->right || y < clip->top || y >= clip->bottom)) return false;
    for (size_t i = 0; i < m_monitors.size(); ++i) {
        const RECT& r = m_monitors[i];
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom) return true;
    }
    return false;
}

bool Engine::IsOccludedAt(int ix, int iy, HWND* outBlocker) const {
    if (outBlocker) *outBlocker = nullptr;
    if (!m_target) return true;

    int checked = 0;
    for (HWND w = GetWindow(m_target, GW_HWNDPREV); w && checked < 64;
         w = GetWindow(w, GW_HWNDPREV), ++checked) {
        if (!IsWindowVisible(w) || IsIconic(w)) continue;
        const LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);

        if (ex & WS_EX_TRANSPARENT) continue;
        if (ex & WS_EX_NOREDIRECTIONBITMAP) continue;
        if ((ex & (WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW)) == (WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW)) {
            continue;
        }
        if (ex & WS_EX_LAYERED) {
            BYTE alpha = 255;
            DWORD flags = 0;
            if (GetLayeredWindowAttributes(w, nullptr, &alpha, &flags) &&
                (flags & LWA_ALPHA) && alpha < 16) {
                continue;
            }
        }

        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
            continue;
        }
        if (IsNonOccludingWindowClass(w)) continue;

        RECT wr = {};
        if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &wr, sizeof(wr)))) {
            if (!GetWindowRect(w, &wr)) continue;
        }
        if (wr.right - wr.left < 8 || wr.bottom - wr.top < 8) continue;

        if (ix >= wr.left && ix < wr.right && iy >= wr.top && iy < wr.bottom) {
            if (outBlocker) *outBlocker = w;
            return true;
        }
    }
    return false;
}

bool Engine::IsFullscreenAppActive() {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == GetDesktopWindow() || fg == GetShellWindow()) return false;
    wchar_t cls[64] = {};
    GetClassNameW(fg, cls, 64);
    if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
        wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
        return false;
    }

    RECT r = {};
    if (FAILED(DwmGetWindowAttribute(fg, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r)))) {
        if (!GetWindowRect(fg, &r)) return false;
    }
    HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) return false;

    const bool coversMonitor =
        r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top &&
        r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
    if (!coversMonitor) return false;

    const LONG style = GetWindowLongW(fg, GWL_STYLE);
    if ((style & WS_CAPTION) != WS_CAPTION) return true;
    return false;
}

void Engine::UpdatePaused() {
    bool p = false;
    if (m_S.disableInFullscreen) {
        p = IsFullscreenAppActive();
        if (!p && m_quns) {
            int state = 0;
            if (SUCCEEDED(m_quns(&state)) && (state == 3 || state == 4)) p = true;
        }
    }
    m_paused = p;
}

void Engine::ClearCursorCache() {
    m_cache.clear();
    m_byContent.clear();
    m_curHandle = nullptr;
    m_curImg.reset();
    m_curContentId = 0;
    m_stableInit = false;
    m_stableKey = 0;
    m_stableHandle = nullptr;
    m_histCount = 0;
    m_forceRaster = true;
}

void Engine::Periodic(ULONGLONG nowMs) {
    if (g_themeDirty.exchange(false)) {
        RefreshSysCursors();
        ClearCursorCache();
    }
    if (g_displayDirty.exchange(false) || nowMs - m_tMon > 1500) {
        RefreshMonitors();
        m_tMon = nowMs;
    }
    if (nowMs - m_tSys > 2000) {
        RefreshSysCursors();
        m_tSys = nowMs;
    }
    if (nowMs - m_tEnv > 250) {
        UpdatePaused();
        m_tEnv = nowMs;
    }
    if (nowMs - m_tBand > (m_band ? 1000 : 500)) {
        ResolveTarget();
        m_tBand = nowMs;
    }
    if (m_visible && nowMs - m_tTop > 300) {
        // Only touch the z-order when something actually sits above the overlay.
        if (GetWindow(m_target, GW_HWNDPREV)) RaiseTarget();
        m_tTop = nowMs;
    }
}

// ---- cursor cache -----------------------------------------------------------

// ---- stability layer ---------------------------------------------------------------

// Debounces what the system reports. Apps like Paint can flip the cursor for a frame or two, re-create
// it on every mouse move, or briefly report "no cursor". We only follow a change once it has persisted
// (or once it clearly dominates an oscillation), and we identify cursors by picture, so a new handle
// with the same pixels is not a change at all.
uint64_t Engine::ResolveStable(ULONGLONG now, uint64_t obsKey, HCURSOR obsHandle, bool& pending) {
    pending = false;
    m_hist[m_histHead] = {now, obsKey, obsHandle};
    m_histHead = (m_histHead + 1) % kHistCap;
    if (m_histCount < kHistCap) ++m_histCount;

    // First sample, stabilizer off, cursor re-appearing (never delay that) or no change at all.
    if (!m_stableInit || !m_S.stabilizer || m_stableKey == 0 || obsKey == m_stableKey) {
        m_stableInit = true;
        m_stableKey = obsKey;
        m_stableHandle = obsHandle;
        return m_stableKey;
    }

    // How long has the new state been continuously observed?
    int run = 0;
    ULONGLONG runStart = now;
    for (int i = 0; i < m_histCount; ++i) {
        const KeySample& s = m_hist[(m_histHead + kHistCap - 1 - i) % kHistCap];
        if (s.key != obsKey) break;
        ++run;
        runStart = s.t;
    }
    const ULONGLONG need = obsKey ? kShapeDebounceMs : kHideDebounceMs;
    if (run >= 2 && now - runStart >= need) {
        m_stableKey = obsKey;
        m_stableHandle = obsHandle;
        return m_stableKey;
    }

    // The app is flipping back and forth: settle on whichever state dominates the recent window.
    uint64_t cand[kHistCap];
    HCURSOR candH[kHistCap];
    int cnt[kHistCap];
    int nc = 0, total = 0;
    for (int i = 0; i < m_histCount; ++i) {
        const KeySample& s = m_hist[(m_histHead + kHistCap - 1 - i) % kHistCap];
        if (now - s.t > kVoteWindowMs) break;
        ++total;
        int k = 0;
        while (k < nc && cand[k] != s.key) ++k;
        if (k == nc) {
            cand[nc] = s.key;
            candH[nc] = s.h;  // newest handle for this picture
            cnt[nc] = 0;
            ++nc;
        }
        ++cnt[k];
    }
    if (total >= 6) {
        int bi = 0;
        for (int k = 1; k < nc; ++k) {
            if (cnt[k] > cnt[bi]) bi = k;
        }
        if (cand[bi] != m_stableKey && cnt[bi] * 100 >= total * 60) {
            m_stableKey = cand[bi];
            m_stableHandle = candH[bi];
            return m_stableKey;
        }
    }

    pending = true;
    return m_stableKey;
}

// Brief transient states (occluded, blank cursor, unreadable cursor) keep the overlay up for a short
// grace period instead of flashing the native cursor. Once it expires we stay on the native cursor until
// a good frame clears the latch, so there is never an on/off cycle.
bool Engine::InGrace(ULONGLONG now, ULONGLONG graceMs) {
    if (!m_S.stabilizer || !m_active || !m_visible || graceMs == 0 || m_graceExpired) return false;
    if (m_graceStartMs == 0) m_graceStartMs = now;
    if (now - m_graceStartMs < graceMs) return true;
    m_graceExpired = true;
    return false;
}

void Engine::ClearGrace() {
    m_graceStartMs = 0;
    m_graceExpired = false;
}

// ---- cursor cache -----------------------------------------------------------

static ULONGLONG RetryDelayMs(int fails) {
    static const ULONGLONG kDelays[] = {0, 8, 16, 32, 64, 128, 256, 512, 1000};
    const int n = (int)(sizeof(kDelays) / sizeof(kDelays[0]));
    return kDelays[fails < 0 ? 0 : (fails >= n ? n - 1 : fails)];
}

void Engine::TrimCache(HCURSOR keep, ULONGLONG now) {
    size_t bytes = 0;
    for (auto it = m_byContent.begin(); it != m_byContent.end();) {
        CursorImagePtr sp = it->second.lock();
        if (!sp) {
            it = m_byContent.erase(it);
            continue;
        }
        bytes += sp->Bytes();
        ++it;
    }
    if (m_cache.size() <= 64 && bytes <= kCacheByteBudget) return;

    auto isProtected = [&](HCURSOR h) {
        return h == keep || h == m_curHandle || h == m_stableHandle || IsSystemCursor(h);
    };
    for (auto it = m_cache.begin(); it != m_cache.end();) {
        if (!isProtected(it->first) && now - it->second.lastUse > 1500) {
            it = m_cache.erase(it);
        } else {
            ++it;
        }
    }
    if (m_cache.size() > 160 || bytes > kCacheByteBudget) {
        for (auto it = m_cache.begin(); it != m_cache.end();) {
            if (!isProtected(it->first)) {
                it = m_cache.erase(it);
            } else {
                ++it;
            }
        }
    }
}

CursorImagePtr Engine::FindByContent(const CursorImage& probe) {
    auto it = m_byContent.find(probe.contentId);
    if (it == m_byContent.end()) return nullptr;
    CursorImagePtr sp = it->second.lock();
    if (!sp) return nullptr;
    if (sp->w != probe.w || sp->h != probe.h || sp->hx != probe.hx || sp->hy != probe.hy ||
        sp->frames.empty() || probe.frames.empty() || sp->frames[0] != probe.frames[0]) {
        return nullptr;
    }
    return sp;
}

// Identify the handle by a cheap first-frame capture. If we already know that picture, reuse it;
// only a genuinely new picture pays for the full (animated) capture.
CursorImagePtr Engine::BuildImage(HCURSOR cur) {
    CursorImage probe;
    if (!BuildCursorImage(cur, probe, true)) return nullptr;
    if (CursorImagePtr sp = FindByContent(probe)) return sp;

    CursorImage full;
    if (!BuildCursorImage(cur, full, false)) return nullptr;
    CursorImagePtr sp = std::make_shared<CursorImage>(std::move(full));
    m_byContent[sp->contentId] = sp;
    DIAG(L"Cursor built: handle=%llx size=%dx%d hot=%d,%d frames=%d blank=%d direct=%d",
         (unsigned long long)(uintptr_t)cur, sp->w, sp->h, (int)sp->hx, (int)sp->hy,
         (int)sp->frames.size(), sp->blank ? 1 : 0, sp->direct ? 1 : 0);
    return sp;
}

CursorImagePtr Engine::GetCursorImage(HCURSOR cur, ULONGLONG now) {
    if (!cur) return nullptr;
    auto it = m_cache.find(cur);
    if (it == m_cache.end()) {
        CacheEntry e;
        e.builtTick = e.lastUse = e.retryTick = now;
        e.img = BuildImage(cur);
        e.fails = e.img ? 0 : 1;
        if (!e.img) DIAG(L"Cursor capture failed (will retry): handle=%llx", (unsigned long long)(uintptr_t)cur);
        it = m_cache.emplace(cur, std::move(e)).first;
        CursorImagePtr result = it->second.img;
        TrimCache(cur, now);
        return result;
    }

    CacheEntry& e = it->second;
    e.lastUse = now;
    if (e.img) {
        // A cheap first-frame re-check now and then. App cursors: a handle may be recycled for a different
        // picture. System cursors: SetSystemCursor (other cursor mods) swaps the picture but keeps the handle.
        const ULONGLONG revalMs = IsSystemCursor(cur) ? kSystemRevalidateMs : kCustomRevalidateMs;
        if (now - e.builtTick > revalMs) {
            e.builtTick = now;
            if (CursorImagePtr p = BuildImage(cur)) e.img = std::move(p);
        }
    } else if (now - e.retryTick >= RetryDelayMs(e.fails)) {
        // A failed capture is usually transient (the app destroyed or is still creating the cursor):
        // retry quickly at first, then back off.
        e.retryTick = now;
        if (CursorImagePtr p = BuildImage(cur)) {
            e.img = std::move(p);
            e.builtTick = now;
            e.fails = 0;
        } else if (e.fails < 16) {
            ++e.fails;
        }
    }
    return e.img;
}

// ---- canvas / rendering ------------------------------------------------------

void Engine::DestroyCanvas() {
    if (m_dib) {
        if (m_memDc && m_stockBmp) SelectObject(m_memDc, m_stockBmp);
        DeleteObject(m_dib);
        m_dib = nullptr;
        m_bits = nullptr;
    }
    m_tempBuf.clear();
    m_accumBuf.clear();
    m_canvasSize = 0;
    m_forceRaster = true;
}

bool Engine::EnsureCanvas(int size) {
    if (m_dib && m_canvasSize == size && m_bits) return true;

    DestroyCanvas();

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(m_memDc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        return false;
    }
    HGDIOBJ prev = SelectObject(m_memDc, dib);
    if (!m_stockBmp) m_stockBmp = prev;
    m_dib = dib;
    m_bits = reinterpret_cast<uint32_t*>(bits);
    m_canvasSize = size;
    m_forceRaster = true;
    return true;
}

size_t Engine::RasterizeToBuffer(uint32_t* dst, const CursorImage& img, const std::vector<uint32_t>& src,
                                 const Mat2& Ain, Vec2 offset,
                                 int& outX0, int& outY0, int& outX1, int& outY1) {
    const int size = m_canvasSize;
    const int half = size / 2;
    memset(dst, 0, (size_t)size * (size_t)size * 4);

    Mat2 A = Ain;
    if (!IsFiniteMat2(A)) A = {1.0f, 0.0f, 0.0f, 1.0f};
    float det = A.a * A.d - A.b * A.c;
    if (!std::isfinite(det) || fabsf(det) < 1e-3f) {
        A = {1.0f, 0.0f, 0.0f, 1.0f};
        det = 1.0f;
    }
    const float invDet = 1.0f / det;
    const Mat2 Ai = {A.d * invDet, -A.b * invDet, -A.c * invDet, A.a * invDet};

    const float Hx = img.hx + 0.5f;
    const float Hy = img.hy + 0.5f;

    const float cxs[4] = {0.0f - Hx, (float)img.w - Hx, 0.0f - Hx, (float)img.w - Hx};
    const float cys[4] = {0.0f - Hy, 0.0f - Hy, (float)img.h - Hy, (float)img.h - Hy};
    float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
    for (int i = 0; i < 4; ++i) {
        const float ox = A.a * cxs[i] + A.b * cys[i];
        const float oy = A.c * cxs[i] + A.d * cys[i];
        if (ox < minX) minX = ox;
        if (ox > maxX) maxX = ox;
        if (oy < minY) minY = oy;
        if (oy > maxY) maxY = oy;
    }
    const float cx = (float)half + offset.x;
    const float cy = (float)half + offset.y;
    int x0 = ClampI((int)floorf(cx + minX) - 1, 0, size - 1);
    int x1 = ClampI((int)ceilf(cx + 1.0f + maxX) + 1, 0, size - 1);
    int y0 = ClampI((int)floorf(cy + minY) - 1, 0, size - 1);
    int y1 = ClampI((int)ceilf(cy + 1.0f + maxY) + 1, 0, size - 1);

    int tMinX = size, tMinY = size, tMaxX = -1, tMaxY = -1;
    size_t visiblePx = 0;
    const uint32_t* px = src.data();
    for (int y = y0; y <= y1; ++y) {
        const float dy = (float)(y - half) - offset.y;
        uint32_t* row = dst + (size_t)y * size;
        for (int x = x0; x <= x1; ++x) {
            const float dx = (float)(x - half) - offset.x;
            const float u = Hx + Ai.a * dx + Ai.b * dy - 0.5f;
            const float v = Hy + Ai.c * dx + Ai.d * dy - 0.5f;
            if (u <= -1.0f || v <= -1.0f || u >= (float)img.w || v >= (float)img.h) continue;
            const uint32_t sample = SampleBilinear(px, img.w, img.h, u, v);
            if (!sample) continue;
            row[x] = sample;
            if (x < tMinX) tMinX = x;
            if (x > tMaxX) tMaxX = x;
            if (y < tMinY) tMinY = y;
            if (y > tMaxY) tMaxY = y;
            if ((sample >> 24) > 16) ++visiblePx;
        }
    }

    if (tMaxX >= tMinX && tMaxY >= tMinY) {
        outX0 = tMinX;
        outY0 = tMinY;
        outX1 = tMaxX;
        outY1 = tMaxY;
    } else {
        outX0 = x0;
        outY0 = y0;
        outX1 = x1;
        outY1 = y1;
    }
    return visiblePx;
}

size_t Engine::Rasterize(const CursorImage& img, const std::vector<uint32_t>& src, const Mat2& Ain, Vec2 offset,
                         Vec2 blurVec, float blurDTheta, bool blurActive) {
    offset.x = ClampF(offset.x, -48.0f, 48.0f);
    offset.y = ClampF(offset.y, -48.0f, 48.0f);

    int bx0 = 0, by0 = 0, bx1 = 0, by1 = 0;
    if (!blurActive) {
        const size_t vis = RasterizeToBuffer(m_bits, img, src, Ain, offset, bx0, by0, bx1, by1);
        m_box[0] = bx0;
        m_box[1] = by0;
        m_box[2] = bx1;
        m_box[3] = by1;
        return vis;
    }

    const int size = m_canvasSize;
    const size_t totalPx = (size_t)size * (size_t)size;
    if (m_tempBuf.size() != totalPx) m_tempBuf.resize(totalPx, 0);
    if (m_accumBuf.size() != totalPx) m_accumBuf.resize(totalPx);

    const size_t baseVisible = RasterizeToBuffer(m_tempBuf.data(), img, src, Ain, offset, bx0, by0, bx1, by1);
    if (baseVisible < 2) {
        memset(m_bits, 0, totalPx * 4);
        m_box[0] = 0;
        m_box[1] = 0;
        m_box[2] = -1;
        m_box[3] = -1;
        return baseVisible;
    }

    const int half = size / 2;
    const float cx = (float)half + offset.x;
    const float cy = (float)half + offset.y;

    const float cornerRx = MaxF(fabsf((float)bx0 - cx), fabsf((float)bx1 - cx));
    const float cornerRy = MaxF(fabsf((float)by0 - cy), fabsf((float)by1 - cy));
    const float maxR = sqrtf(cornerRx * cornerRx + cornerRy * cornerRy);
    const float maxDisp = Len(blurVec) + fabsf(blurDTheta) * maxR;

    if (maxDisp < 0.75f) {
        memcpy(m_bits, m_tempBuf.data(), totalPx * 4);
        m_box[0] = bx0;
        m_box[1] = by0;
        m_box[2] = bx1;
        m_box[3] = by1;
        return baseVisible;
    }

    const int tapCount = ClampI((int)ceilf(maxDisp * 1.15f), 4, kMaxBlurTaps);

    struct BlurTap {
        float c, s;
        float bxT, byT;
        int tx0, ty0, tx1, ty1;
        uint32_t wk;
    };
    BlurTap taps[kMaxBlurTaps];

    const float duCorners[4] = {(float)bx0 - cx, (float)bx1 - cx, (float)bx0 - cx, (float)bx1 - cx};
    const float dvCorners[4] = {(float)by0 - cy, (float)by0 - cy, (float)by1 - cy, (float)by1 - cy};

    int ux0 = bx0, uy0 = by0, ux1 = bx1, uy1 = by1;
    uint32_t sumW = 0;

    for (int k = 0; k < tapCount; ++k) {
        const float t = ((float)k + 0.5f) / (float)tapCount;
        const float ang = blurDTheta * t;
        const float c = cosf(ang);
        const float s = sinf(ang);
        const float bxT = blurVec.x * t;
        const float byT = blurVec.y * t;

        float fMinX = 1e9f, fMinY = 1e9f, fMaxX = -1e9f, fMaxY = -1e9f;
        for (int ci = 0; ci < 4; ++ci) {
            const float px = cx + c * duCorners[ci] + s * dvCorners[ci] - bxT;
            const float py = cy - s * duCorners[ci] + c * dvCorners[ci] - byT;
            if (px < fMinX) fMinX = px;
            if (px > fMaxX) fMaxX = px;
            if (py < fMinY) fMinY = py;
            if (py > fMaxY) fMaxY = py;
        }

        BlurTap& tap = taps[k];
        tap.c = c;
        tap.s = s;
        tap.bxT = bxT;
        tap.byT = byT;
        tap.tx0 = ClampI((int)floorf(fMinX) - 1, 0, size - 1);
        tap.tx1 = ClampI((int)ceilf(fMaxX) + 1, 0, size - 1);
        tap.ty0 = ClampI((int)floorf(fMinY) - 1, 0, size - 1);
        tap.ty1 = ClampI((int)ceilf(fMaxY) + 1, 0, size - 1);
        tap.wk = (uint32_t)ClampI((int)(powf(1.0f - t, 1.35f) * 1024.0f + 0.5f), 1, 1024);
        sumW += tap.wk;

        ux0 = MinI(ux0, tap.tx0);
        uy0 = MinI(uy0, tap.ty0);
        ux1 = MaxI(ux1, tap.tx1);
        uy1 = MaxI(uy1, tap.ty1);
    }

    m_box[0] = ux0;
    m_box[1] = uy0;
    m_box[2] = ux1;
    m_box[3] = uy1;

    const size_t rowSpan = (size_t)(ux1 - ux0 + 1) * sizeof(AccumPx);
    for (int y = uy0; y <= uy1; ++y) {
        memset(m_accumBuf.data() + (size_t)y * size + ux0, 0, rowSpan);
    }
    memset(m_bits, 0, totalPx * 4);

    const uint32_t* temp = m_tempBuf.data();
    const int minU = bx0 - 1;
    const int maxU = bx1;
    const int minV = by0 - 1;
    const int maxV = by1;

    for (int k = 0; k < tapCount; ++k) {
        const BlurTap& tap = taps[k];
        const int32_t duFix = (int32_t)(tap.c * 65536.0f);
        const int32_t dvFix = (int32_t)(tap.s * 65536.0f);
        const uint32_t wk = tap.wk;
        const float dxStart = (float)tap.tx0 - cx + tap.bxT;

        for (int y = tap.ty0; y <= tap.ty1; ++y) {
            const float dy = (float)y - cy + tap.byT;
            int32_t uFix = (int32_t)((cx + tap.c * dxStart - tap.s * dy) * 65536.0f);
            int32_t vFix = (int32_t)((cy + tap.s * dxStart + tap.c * dy) * 65536.0f);
            AccumPx* accRow = m_accumBuf.data() + (size_t)y * size;

            for (int x = tap.tx0; x <= tap.tx1; ++x, uFix += duFix, vFix += dvFix) {
                const int iu = uFix >> 16;
                const int iv = vFix >> 16;
                if (iu < minU || iu > maxU || iv < minV || iv > maxV) continue;

                const uint32_t c00 = Fetch(temp, size, size, iu, iv);
                const uint32_t c10 = Fetch(temp, size, size, iu + 1, iv);
                const uint32_t c01 = Fetch(temp, size, size, iu, iv + 1);
                const uint32_t c11 = Fetch(temp, size, size, iu + 1, iv + 1);
                if ((c00 | c10 | c01 | c11) == 0u) continue;

                const uint32_t fx = (uint32_t)((uFix >> 8) & 255);
                const uint32_t fy = (uint32_t)((vFix >> 8) & 255);
                const uint32_t w11 = (fx * fy + 128u) >> 8;
                const uint32_t w10 = (fx * (256u - fy) + 128u) >> 8;
                const uint32_t w01 = ((256u - fx) * fy + 128u) >> 8;
                const uint32_t w00 = 256u - MinU32(w11 + w10 + w01, 256u);

                const uint32_t pb = ((c00 & 255u) * w00 + (c10 & 255u) * w10 +
                                     (c01 & 255u) * w01 + (c11 & 255u) * w11 + 128u) >> 8;
                const uint32_t pg = (((c00 >> 8) & 255u) * w00 + ((c10 >> 8) & 255u) * w10 +
                                     ((c01 >> 8) & 255u) * w01 + ((c11 >> 8) & 255u) * w11 + 128u) >> 8;
                const uint32_t pr = (((c00 >> 16) & 255u) * w00 + ((c10 >> 16) & 255u) * w10 +
                                     ((c01 >> 16) & 255u) * w01 + ((c11 >> 16) & 255u) * w11 + 128u) >> 8;
                const uint32_t pa = ((c00 >> 24) * w00 + (c10 >> 24) * w10 +
                                     (c01 >> 24) * w01 + (c11 >> 24) * w11 + 128u) >> 8;

                AccumPx& acc = accRow[x];
                acc.b += pb * wk;
                acc.g += pg * wk;
                acc.r += pr * wk;
                acc.a += pa * wk;
            }
        }
    }

    const float targetHeadAlpha = LerpF(0.70f, 0.45f, ClampF((m_S.motionBlurAmount - 0.5f) / 2.5f, 0.0f, 1.0f));
    const float headAlpha = LerpF(1.0f, targetHeadAlpha, Smooth01((maxDisp - 0.75f) / 10.0f));
    const float trailBoost = LerpF(1.0f, 1.22f, Smooth01((maxDisp - 2.0f) / 24.0f));
    const float invSumW = trailBoost / (float)sumW;

    size_t visiblePx = 0;
    for (int y = uy0; y <= uy1; ++y) {
        const size_t rowOff = (size_t)y * size;
        const AccumPx* accRow = m_accumBuf.data() + rowOff;
        const uint32_t* headRow = temp + rowOff;
        uint32_t* outRow = m_bits + rowOff;

        for (int x = ux0; x <= ux1; ++x) {
            const uint32_t headPx = headRow[x];
            const AccumPx& acc = accRow[x];
            if (headPx == 0u && acc.a == 0u) continue;

            float tb = (float)acc.b * invSumW;
            float tg = (float)acc.g * invSumW;
            float tr = (float)acc.r * invSumW;
            float ta = (float)acc.a * invSumW;
            if (ta > 255.0f) {
                const float s = 255.0f / ta;
                tb *= s;
                tg *= s;
                tr *= s;
                ta = 255.0f;
            }

            const float hb = (float)(headPx & 255u) * headAlpha;
            const float hg = (float)((headPx >> 8) & 255u) * headAlpha;
            const float hr = (float)((headPx >> 16) & 255u) * headAlpha;
            const float ha = (float)(headPx >> 24) * headAlpha;

            const float invHa = 1.0f - ha * (1.0f / 255.0f);
            const uint32_t outA = (uint32_t)ClampI((int)(ha + ta * invHa + 0.5f), 0, 255);
            if (outA == 0u) continue;
            const uint32_t outR = (uint32_t)ClampI((int)(hr + tr * invHa + 0.5f), 0, (int)outA);
            const uint32_t outG = (uint32_t)ClampI((int)(hg + tg * invHa + 0.5f), 0, (int)outA);
            const uint32_t outB = (uint32_t)ClampI((int)(hb + tb * invHa + 0.5f), 0, (int)outA);

            outRow[x] = (outA << 24) | (outR << 16) | (outG << 8) | outB;
            if (outA > 16u) ++visiblePx;
        }
    }

    return visiblePx;
}

bool Engine::PresentOverlay(int ix, int iy, BYTE alpha) {
    const int half = m_canvasSize / 2;
    POINT dst = {ix - half, iy - half};
    SIZE sz = {m_canvasSize, m_canvasSize};
    POINT srcPt = {0, 0};
    BLENDFUNCTION bf = {};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = alpha;
    bf.AlphaFormat = AC_SRC_ALPHA;
    GdiFlush();
    return UpdateLayeredWindow(m_target, nullptr, &dst, &sz, m_memDc, &srcPt, 0, &bf, ULW_ALPHA) != FALSE;
}

// Blend the previous cursor picture (rasterized with the same transform, so the hotspot stays locked)
// under the freshly rasterized one. `t` is how far the new picture has come in (0 = all old, 1 = all new).
void Engine::BlendFade(const CursorImage& old, const std::vector<uint32_t>& src, const Mat2& A, Vec2 offset,
                       float t) {
    const int size = m_canvasSize;
    const size_t total = (size_t)size * (size_t)size;
    if (m_fadeBuf.size() != total) m_fadeBuf.resize(total);
    offset.x = ClampF(offset.x, -48.0f, 48.0f);
    offset.y = ClampF(offset.y, -48.0f, 48.0f);

    int x0 = 0, y0 = 0, x1 = -1, y1 = -1;
    RasterizeToBuffer(m_fadeBuf.data(), old, src, A, offset, x0, y0, x1, y1);
    if (m_box[2] >= m_box[0] && m_box[3] >= m_box[1]) {
        x0 = MinI(x0, m_box[0]);
        y0 = MinI(y0, m_box[1]);
        x1 = MaxI(x1, m_box[2]);
        y1 = MaxI(y1, m_box[3]);
    }
    x0 = ClampI(x0, 0, size - 1);
    y0 = ClampI(y0, 0, size - 1);
    x1 = ClampI(x1, 0, size - 1);
    y1 = ClampI(y1, 0, size - 1);

    const uint32_t tn = (uint32_t)ClampI((int)(t * 256.0f + 0.5f), 0, 256);
    const uint32_t to = 256u - tn;

    for (int y = y0; y <= y1; ++y) {
        uint32_t* row = m_bits + (size_t)y * size;
        const uint32_t* orow = m_fadeBuf.data() + (size_t)y * size;
        for (int x = x0; x <= x1; ++x) {
            const uint32_t n = row[x];
            const uint32_t o = orow[x];
            if ((n | o) == 0u) continue;

            const uint32_t nb = ((n & 255u) * tn) >> 8;
            const uint32_t ng = (((n >> 8) & 255u) * tn) >> 8;
            const uint32_t nr = (((n >> 16) & 255u) * tn) >> 8;
            const uint32_t na = ((n >> 24) * tn) >> 8;

            // the old picture fades out and also steps aside wherever the new one already covers it
            const uint32_t wo = (to * (255u - na)) / 255u;
            const uint32_t ob = ((o & 255u) * wo) >> 8;
            const uint32_t og = (((o >> 8) & 255u) * wo) >> 8;
            const uint32_t orr = (((o >> 16) & 255u) * wo) >> 8;
            const uint32_t oa = ((o >> 24) * wo) >> 8;

            row[x] = (MinU32(na + oa, 255u) << 24) | (MinU32(nr + orr, 255u) << 16) |
                     (MinU32(ng + og, 255u) << 8) | MinU32(nb + ob, 255u);
        }
    }
}

// ---- native cursor visibility --------------------------------------------------

bool Engine::SetNativeHidden(bool hide) {
    if (hide == m_nativeHidden) return true;
    if (!m_mag.initialized || !m_mag.show) return !hide;
    const BOOL ok = m_mag.show(hide ? FALSE : TRUE);
    if (ok) {
        m_nativeHidden = hide;
        if (hide) m_hiddenAtMs = GetTickCount64();
        return true;
    }
    DIAG(L"MagShowSystemCursor(%d) failed, error %lu", hide ? 0 : 1, GetLastError());
    return false;
}

void Engine::ResetDynamics() {
    m_theta = m_omega = 0.0f;
    m_clickX = m_clickV = 0.0f;
    m_wallX = m_wallV = 0.0f;
    m_bumpPos = m_bumpVel = Vec2();
    m_scrollSpin = false;
    m_lastScrollMs = 0;
    m_popX = m_popV = 0.0f;
    m_morphX = m_morphV = 0.0f;
    m_morphAxis = {0.0f, 1.0f};
    m_floatY = m_floatV = 0.0f;
    m_switchTimeCount = 0;
    m_switchTimeHead = 0;
    m_rapidSwitch = false;
    m_specStretch = 0.0f;
    m_holdBlend = 0.0f;
    m_shakeAmp = 0.0f;
    m_scrape = Vec2();
    m_velF = m_accF = m_peakVel = Vec2();
    m_accum = 0.0f;
    m_wasBlurred = false;
    m_press = 0.0f;
    m_jellyArmed = false;
    m_jellyPeak = 0.0f;
    m_turnX = AxisTurn();
    m_turnY = AxisTurn();
    m_turnCount = 0;
    m_turnHead = 0;
    m_shakeOn = false;
    m_shakeS = m_shakeV = 0.0f;
    m_fadeImg.reset();
    m_appearing = false;
    for (int i = 0; i < 4; ++i) m_contact[i] = false;
    for (int i = 0; i < 3; ++i) {
        m_pollBtnDown[i] = (GetAsyncKeyState(i == 0 ? VK_LBUTTON : (i == 1 ? VK_RBUTTON : VK_MBUTTON)) & 0x8000) != 0;
    }
}

// Hides the overlay but deliberately leaves the native cursor suppressed. Used when the pointer itself is
// hidden (e.g. "Hide pointer while typing"): handing the real cursor back at that moment makes it flash
// for a frame or two when the pointer returns, before the overlay can take over again.
void Engine::SoftDeactivate() {
    m_softHidden = true;
    if (m_visible) {
        HideTarget();
        m_visible = false;
    }
    if (m_active) {
        m_active = false;
        m_prevValid = false;
        ResetDynamics();
    }
}

void Engine::Deactivate() {
    m_softHidden = false;
    if (m_nativeHidden) SetNativeHidden(false);
    if (m_visible) {
        HideTarget();
        m_visible = false;
    }
    if (m_active) {
        m_active = false;
        m_prevValid = false;
        ResetDynamics();
    }
}

void Engine::EnterCooldown(ULONGLONG nowMs, ULONGLONG durationMs, bool reloadMag, const wchar_t* reason) {
    DIAG(L"Temporary pause (%llu ms): %ls", (unsigned long long)durationMs, reason);
    Deactivate();
    m_cooldownUntilMs = nowMs + durationMs;
    if (reloadMag) m_needMagReload = true;
}

void Engine::FlushEvents() {
    InputEvent e;
    while (PopEvent(e)) {
    }
}

void Engine::ApplyButtonEvent(bool down, uint8_t button, CursorKind kind, bool special,
                              float live, float clickGain) {
    if (clickGain <= 0.001f) return;
    const float kickSign = button == 1 ? -3.0f : (button == 0 ? 3.0f : 1.8f);
    const float swSpd = m_S.cursorSwitchSpeed;
    if (down) {
        float cMult = 1.0f;
        // A quick second press of the same button gets an extra punch (double-click pulse).
        if (button < 4) {
            const ULONGLONG nowT = GetTickCount64();
            const ULONGLONG gap = nowT - m_lastDownMs[button];
            if (m_lastDownMs[button] != 0 && gap > 40 && gap < 380) {
                m_clickV += 4.0f * clickGain;
                m_omega -= kickSign * 0.5f * clickGain;
                if (!m_rapidSwitch && live > 0.01f) {
                    m_popV = ClampF(m_popV + 2.4f * clickGain * swSpd, -35.0f, 35.0f);
                }
            }
            m_lastDownMs[button] = nowT;
        }
        // Settle any lingering switch-float cleanly when clicking.
        m_floatY *= 0.45f;
        m_floatV *= 0.45f;

        if (special && kind == CursorKind::Hand) {
            cMult = 1.35f;
            m_bumpVel.y += 140.0f * clickGain;
        } else if (special && kind == CursorKind::No) {
            m_shakeAmp = ClampF(m_shakeAmp + 7.5f * clickGain, 0.0f, 11.0f);
            m_shakePhase = 0.0f;
            cMult = 1.25f;
        } else if (special && kind == CursorKind::Cross) {
            m_bumpVel.y -= 130.0f * clickGain;
            m_omega += kickSign * 1.6f * clickGain;
            cMult = 1.2f;
        } else if (special && kind == CursorKind::IBeam && live > 0.01f && !m_rapidSwitch) {
            m_bumpVel.y += 110.0f * clickGain;
            m_morphAxis = {0.0f, 1.0f};
            m_morphV = ClampF(m_morphV - 3.2f * clickGain * swSpd, -35.0f, 35.0f);
        } else if (special && IsResizeKind(kind) && live > 0.01f && !m_rapidSwitch) {
            m_popV = ClampF(m_popV + 3.2f * clickGain * swSpd, -35.0f, 35.0f);
        }
        m_clickV += 9.5f * clickGain * cMult;
        m_omega += kickSign * clickGain;
    } else {
        m_clickV -= 3.5f * clickGain;
        m_omega -= kickSign * 0.45f * clickGain;
        if (special && (IsResizeKind(kind) || kind == CursorKind::SizeAll) && live > 0.01f && !m_rapidSwitch) {
            m_popV = ClampF(m_popV - 3.6f * clickGain * swSpd, -35.0f, 35.0f);
        }
    }
    m_omega = ClampF(m_omega, -55.0f, 55.0f);
    m_clickV = ClampF(m_clickV, -28.0f, 28.0f);
}

// ---- per frame -------------------------------------------------------------------

void Engine::Frame(float dt, ULONGLONG nowMs) {
    m_idleHint = false;

    if (m_cooldownUntilMs != 0) {
        if (nowMs < m_cooldownUntilMs) {
            Deactivate();
            FlushEvents();
            return;
        }
        m_cooldownUntilMs = 0;
        m_selfVanishStrikes = 0;
        m_arrowBlankStrikes = 0;
        m_presentFails = 0;
        if (m_needMagReload || !m_mag.initialized) {
            m_needMagReload = false;
            if (!m_mag.Reload()) {
                m_cooldownUntilMs = nowMs + 3000;
                m_needMagReload = true;
                return;
            }
            DIAG(L"Magnification API reloaded and active.");
        }
    }

    CURSORINFO ci = {};
    ci.cbSize = sizeof(ci);
    const bool gotInfo = GetCursorInfo(&ci) != FALSE;
    const bool showing = gotInfo && (ci.flags & CURSOR_SHOWING) != 0 &&
                         (ci.flags & CURSOR_SUPPRESSED) == 0 && ci.hCursor != nullptr;

    if (m_paused) {
        m_stableInit = false;
        Deactivate();
        FlushEvents();
        return;
    }

    if (!showing && m_nativeHidden && nowMs - m_hiddenAtMs < 120) {
        if (++m_selfVanishStrikes >= 6) {
            EnterCooldown(nowMs, 1500, true, L"cursor visibility feedback loop");
            FlushEvents();
            return;
        }
    }
    if (m_nativeHidden && nowMs - m_hiddenAtMs >= 150) m_selfVanishStrikes = 0;
    if (m_nativeHidden && nowMs - m_hiddenAtMs >= 400) m_arrowBlankStrikes = 0;

    POINT pt = {m_lastIx, m_lastIy};
    if (gotInfo) {
        pt = ci.ptScreenPos;
    } else {
        GetCursorPos(&pt);
    }
    const int ix = pt.x;
    const int iy = pt.y;

    // ---- what is the system showing, after filtering out flicker? ----
    // Cursors are keyed by picture (not handle), so apps that re-create the same cursor on every
    // mouse move do not look like a change.
    const HCURSOR obsHandle = showing ? ci.hCursor : nullptr;
    uint64_t obsKey = 0;
    if (obsHandle) {
        CursorImagePtr obsImg = GetCursorImage(obsHandle, nowMs);
        obsKey = obsImg ? obsImg->contentId : (0x8000000000000000ULL ^ (uint64_t)(uintptr_t)obsHandle);
    }
    bool pending = false;
    const uint64_t stableKey = ResolveStable(nowMs, obsKey, obsHandle, pending);
    const HCURSOR stable = stableKey ? m_stableHandle : nullptr;
    if (!stable) {
        // Confirmed hidden: the debounce already waited out brief hide/show blips.
        if (!m_hidSeen) {
            m_hidSeen = true;
            m_hidSinceMs = nowMs;
        }
        m_hidLastMs = nowMs;
        // Typing hides the pointer until the mouse moves. Keep the native cursor suppressed in that case so
        // it cannot flash when the pointer comes back. If the mouse moves and the pointer is STILL not
        // showing, it was not a typing-hide, so give the native cursor back as before (safety net).
        if (m_nativeHidden && gotInfo) {
            if (!m_softHidden) {
                m_softX = ix;
                m_softY = iy;
            }
            if (ix == m_softX && iy == m_softY) {
                SoftDeactivate();
                FlushEvents();
                return;
            }
        }
        Deactivate();
        FlushEvents();
        return;
    }

    // ---- covered by a window above the overlay band? ----
    if (nowMs - m_tOcc > (ULONGLONG)(m_occluded ? 33 : 100) ||
        (m_occluded && (ix != m_lastIx || iy != m_lastIy))) {
        m_tOcc = nowMs;
        HWND blocker = nullptr;
        bool occ = IsOccludedAt(ix, iy, &blocker);
        if (occ && nowMs - m_tRaise > 250) {
            m_tRaise = nowMs;
            RaiseTarget();
            occ = IsOccludedAt(ix, iy, &blocker);
        }
        if (occ) {
            m_occluded = true;
            if (blocker != m_lastBlocker) {
                m_lastBlocker = blocker;
                wchar_t bcls[64] = {};
                if (blocker) GetClassNameW(blocker, bcls, 64);
                DIAG(L"Temporarily occluded by window class=%ls", bcls);
            }
        } else {
            m_occluded = false;
            m_lastBlocker = nullptr;
        }
    }
    if (m_occluded) {
        if (InGrace(nowMs, kOccludeGraceMs)) return;
        Deactivate();
        FlushEvents();
        return;
    }

    // ---- pick the image to draw ----
    HCURSOR useHandle = stable;
    CursorImagePtr img = GetCursorImage(stable, nowMs);
    if (!img) {
        // Not mirrorable (yet): a brand-new handle whose first capture failed, or a cursor DrawIconEx
        // cannot read. Keep the previous picture for a moment; if it stays unreadable give the real
        // cursor back instead of guessing.
        if (m_curImg && !m_curImg->blank && InGrace(nowMs, kUnbuildableGraceMs)) {
            img = m_curImg;
            useHandle = m_curHandle;
        } else {
            Deactivate();
            FlushEvents();
            return;
        }
    } else if (img->blank) {
        if (stable == m_hArrow && m_nativeHidden && nowMs - m_hiddenAtMs < 400 &&
            ++m_arrowBlankStrikes >= 4) {
            EnterCooldown(nowMs, 1500, true, L"arrow cursor turned blank after hide");
            FlushEvents();
            return;
        }
        // Apps that draw their own cursor use blank ones; a short blank blip must not flash the native one.
        if (m_curImg && !m_curImg->blank && InGrace(nowMs, kBlankGraceMs)) {
            img = m_curImg;
            useHandle = m_curHandle;
        } else {
            Deactivate();
            FlushEvents();
            return;
        }
    } else {
        ClearGrace();
    }

    const Vec2 pos = {(float)ix, (float)iy};
    const CursorKind kind = ClassifyCursor(useHandle);
    const bool special = m_S.specialCursorEffects;
    const bool leftHeld = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;

    if (!m_active) {
        m_active = true;
        m_softHidden = false;
        ResetDynamics();
        m_prevValid = false;
        m_forceRaster = true;
        m_logRaster = true;

        // A cursor that changed while the overlay was away is not a "switch" worth animating.
        m_curImg.reset();
        m_curHandle = nullptr;
        m_curContentId = 0;

        // Pop in after the cursor was hidden for a while (typing) and on the very first appearance.
        const bool hiddenLong = m_hidSeen && (m_hidLastMs - m_hidSinceMs >= kAppearMinHiddenMs);
        m_hidSeen = false;
        if (m_S.appearAnim && (!m_everShown || hiddenLong)) {
            m_appearing = true;
            m_appearStartMs = nowMs;
            m_popX = -0.30f;
            m_popV = 4.5f;
        }
        m_everShown = true;
    }

    // Lever arm of the body relative to the hotspot pivot.
    Vec2 r0 = {img->comx, img->comy};
    float len0 = Len(r0);
    if (len0 < 10.0f) {
        r0.y = (r0.y >= 0.0f) ? (r0.y + 12.0f) : (r0.y - 12.0f);
        len0 = Len(r0);
    }
    const Vec2 d0 = {r0.x / len0, r0.y / len0};
    const float rg = MaxF(7.0f, 0.28f * img->radius);
    const float L2 = len0 * len0 + rg * rg;

    const float subtleKeep = (m_S.subtleText && IsSubtleCursor(useHandle))
                                 ? ClampF(1.0f - m_S.subtleReduction, 0.0f, 1.0f)
                                 : 1.0f;
    const float swInt = m_S.cursorSwitchIntensity;
    const float swFloat = ClampF(swInt * m_S.cursorSwitchFloat, 0.0f, 4.0f);
    const float swSpd = m_S.cursorSwitchSpeed;

    // ---- track cursor switch rate over the last 1 second ----
    const CursorKind prevKind = ClassifyCursor(m_curHandle);
    const bool contentChanged = !m_curImg || img->contentId != m_curContentId;
    const bool cursorChanged = (useHandle != m_curHandle || img != m_curImg);
    // A "switch" is a logical change of what the cursor looks like or means. A new HCURSOR with identical
    // pixels (apps that re-create their cursor on every mouse move) is deliberately not a switch.
    const bool handleSwitched = (m_curImg != nullptr) && (contentChanged || kind != prevKind);
    if (handleSwitched) {
        m_switchTimes[m_switchTimeHead] = nowMs;
        m_switchTimeHead = (m_switchTimeHead + 1) % kSwitchHistCap;
        if (m_switchTimeCount < kSwitchHistCap) ++m_switchTimeCount;
    }
    {
        int switchesLastSec = 0;
        for (int i = 0; i < m_switchTimeCount; ++i) {
            if (nowMs - m_switchTimes[i] <= 1000) {
                ++switchesLastSec;
            }
        }
        if (!m_rapidSwitch && switchesLastSec > kRapidSwitchThreshold) {
            m_rapidSwitch = true;
        } else if (m_rapidSwitch && switchesLastSec < kRapidSwitchThreshold) {
            m_rapidSwitch = false;
        }
    }

    // ---- customizable floaty, stretchy pop animation on cursor shape switch ----
    if (cursorChanged) {
        const CursorImagePtr oldImg = m_curImg;
        const size_t oldFrame = m_lastFrameIdx;
        m_curHandle = useHandle;
        m_curImg = img;
        if (contentChanged) {
            m_curContentId = img->contentId;
            m_aniStart = nowMs;
        }
        m_forceRaster = true;

        if (contentChanged && handleSwitched && m_S.shapeFade && !m_rapidSwitch && oldImg &&
            !oldImg->blank && !img->blank && !oldImg->frames.empty()) {
            m_fadeImg = oldImg;
            m_fadeFrame = oldFrame < oldImg->frames.size() ? oldFrame : 0;
            m_fadeStartMs = nowMs;
        }

        const float effSwInt = swInt * subtleKeep;
        const float effSwFloat = swFloat * subtleKeep;
        const bool suppressBusySwitch =
            !m_S.busyCursorSpin &&
            (kind == CursorKind::Wait || (prevKind == CursorKind::Wait && kind == CursorKind::Normal));

        if (handleSwitched && !suppressBusySwitch && !m_rapidSwitch && special && effSwInt > 0.001f) {
            const float jitterScale = (nowMs - m_lastSwitchMs < 45) ? 0.42f : 1.0f;
            m_lastSwitchMs = nowMs;

            float popStart = -0.20f;
            float popBoost = 5.8f;
            float morphStart = -0.15f;
            float morphBoost = 5.2f;
            float floatHop = -70.0f;
            float tiltKick = 3.8f;
            Vec2 axis = d0;

            if (kind == CursorKind::IBeam) {
                // Typing cursor: sleek vertical stretch + buoyant floaty pop.
                axis = {0.0f, 1.0f};
                popStart = -0.22f;
                popBoost = 6.6f;
                morphStart = -0.20f;
                morphBoost = 6.6f;
                floatHop = -84.0f;
                tiltKick = 4.2f;
            } else if (kind == CursorKind::Hand) {
                // Link pointer: extra-lively bouncy stretch & hop.
                axis = {0.22f, 0.975f};
                popStart = -0.22f;
                popBoost = 7.2f;
                morphStart = -0.16f;
                morphBoost = 5.8f;
                floatHop = -88.0f;
                tiltKick = 5.2f;
            } else if (IsResizeKind(kind)) {
                // Resize arrows: elastic accordion pop along the resize direction.
                axis = ResizeAxis(kind);
                popStart = -0.18f;
                popBoost = 6.2f;
                morphStart = -0.22f;
                morphBoost = 6.8f;
                floatHop = -60.0f;
                tiltKick = 3.2f;
            } else if (kind == CursorKind::SizeAll) {
                axis = {0.0f, 1.0f};
                popStart = -0.22f;
                popBoost = 6.8f;
                morphStart = -0.14f;
                morphBoost = 4.6f;
                floatHop = -76.0f;
                tiltKick = 3.8f;
            } else if (kind == CursorKind::No) {
                axis = {1.0f, 0.0f};
                popStart = -0.18f;
                popBoost = 6.2f;
                morphStart = -0.14f;
                morphBoost = 5.2f;
                floatHop = -62.0f;
                tiltKick = 5.0f;
            } else if (kind == CursorKind::Cross) {
                axis = {0.0f, 1.0f};
                popStart = -0.20f;
                popBoost = 6.0f;
                morphStart = -0.12f;
                morphBoost = 4.5f;
                floatHop = -64.0f;
                tiltKick = 3.0f;
            }

            if (fabsf(m_velF.x) > 80.0f) {
                m_switchSign = (m_velF.x >= 0.0f) ? 1.0f : -1.0f;
            } else {
                m_switchSign = -m_switchSign;
            }

            const float startScale = MinF(effSwInt, 1.8f);
            m_morphAxis = axis;
            m_popX = ClampF(LerpF(m_popX, popStart * startScale, 0.75f * jitterScale), -0.45f, 0.90f);
            m_popV = ClampF(m_popV * 0.35f + popBoost * effSwInt * swSpd * jitterScale, -35.0f, 35.0f);
            m_morphX = ClampF(LerpF(m_morphX, morphStart * startScale, 0.75f * jitterScale), -0.50f, 1.10f);
            m_morphV = ClampF(m_morphV * 0.35f + morphBoost * effSwInt * swSpd * jitterScale, -35.0f, 35.0f);
            if (effSwFloat > 0.001f) {
                m_floatY = ClampF(m_floatY + 1.8f * MinF(effSwFloat, 2.0f) * jitterScale, -28.0f, 18.0f);
                m_floatV = ClampF(m_floatV * 0.35f + floatHop * effSwFloat * swSpd * jitterScale, -520.0f, 520.0f);
            }
            m_omega = ClampF(m_omega + m_switchSign * tiltKick * effSwInt * jitterScale, -55.0f, 55.0f);
        }
    }

    // ---- cross-fade progress (old shape melts into the new one) ----
    bool fadeActive = false;
    float fadeT = 1.0f;
    if (m_fadeImg) {
        const float dur = (float)kFadeMs / ClampF(swSpd, 0.4f, 2.5f);
        const float e = (float)(nowMs - m_fadeStartMs) / dur;
        if (e >= 1.0f || m_rapidSwitch || !m_S.shapeFade) {
            m_fadeImg.reset();
            m_forceRaster = true;  // one last clean frame without the old picture
        } else {
            fadeActive = true;
            fadeT = Smooth01(0.15f + 0.85f * e);
        }
    }

    // ---- canvas padding inputs (also cap how big shake-to-find may grow) ----
    const float imgRadius = MaxF(img->radius, fadeActive ? m_fadeImg->radius : 0.0f);
    const int blurPad = (m_S.motionBlur && m_S.motionBlurAmount > 0.001f)
                            ? (int)ceilf(ClampF(48.0f * m_S.motionBlurAmount, 0.0f, 128.0f))
                            : 0;
    const float switchExtra = special
                                  ? MaxF(0.0f, swInt - 1.0f) * 18.0f + MaxF(0.0f, swFloat - 1.0f) * 10.0f
                                  : 0.0f;
    const int switchPad = (int)ceilf(ClampF(switchExtra, 0.0f, 48.0f));
    float shakeMaxFit = 1.0f;
    {
        const float room = (float)(384 - 53 - blurPad - switchPad);
        const float fit = (room / imgRadius - 0.3f) / 1.25f;
        shakeMaxFit = ClampF(MinF(m_S.shakeSize, fit), 1.0f, 4.0f);
    }

    // Smooth hold blend for grab/resize/crosshair interactions.
    const float holdTarget = leftHeld ? 1.0f : 0.0f;
    m_holdBlend += (holdTarget - m_holdBlend) * (1.0f - expf(-dt / 0.055f));

    // Subtle mode for I-beam / resize cursors (scaled by subtleModeReduction).
    const float liveTarget = subtleKeep;
    m_live += (liveTarget - m_live) * (1.0f - expf(-dt / 0.08f));
    if (fabsf(m_live - liveTarget) < 0.001f) m_live = liveTarget;
    const float live = m_live;

    // ---- velocity / acceleration / peak impact speed ----
    const bool firstSample = !m_prevValid;
    if (firstSample) {
        m_prevPos = pos;
        m_velF = Vec2();
        m_accF = Vec2();
        m_peakVel = Vec2();
        m_prevValid = true;
    }
    const Vec2 prevVelF = m_velF;
    {
        const Vec2 vraw = (pos - m_prevPos) * (1.0f / dt);
        m_velF = m_velF + (vraw - m_velF) * (1.0f - expf(-dt / 0.014f));
        const Vec2 araw = (m_velF - prevVelF) * (1.0f / dt);
        m_accF = m_accF + (araw - m_accF) * (1.0f - expf(-dt / 0.009f));

        const float decay = expf(-dt / 0.065f);
        m_peakVel.x = (fabsf(m_velF.x) > fabsf(m_peakVel.x * decay)) ? m_velF.x : (m_peakVel.x * decay);
        m_peakVel.y = (fabsf(m_velF.y) > fabsf(m_peakVel.y * decay)) ? m_velF.y : (m_peakVel.y * decay);
    }
    m_prevPos = pos;

    Vec2 aEff = {0.0f, 0.0f};
    {
        const float am = Len(m_accF);
        if (am > kAccelDeadzone) aEff = m_accF * ((am - kAccelDeadzone) / am);
        const float ae = Len(aEff);
        if (ae > 180000.0f) aEff = aEff * (180000.0f / ae);
    }

    const float clickGain = live * m_S.clickRecoil;
    const float edgeGain = live * m_S.edgeBounce;
    const float scrollGain = live * m_S.scrollNudge;

    // ---- screen edge contact / physical rebound bump ----
    {
        static const int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        RECT clip = {};
        const bool haveClip = GetClipCursor(&clip) != FALSE;
        const float c = cosf(m_theta), s = sinf(m_theta);
        const Vec2 r = {r0.x * c - r0.y * s, r0.x * s + r0.y * c};
        Vec2 scrapeTarget = {0.0f, 0.0f};

        for (int i = 0; i < 4; ++i) {
            const Vec2 n = {(float)dirs[i][0], (float)dirs[i][1]};
            const bool contact = !InsideAll(ix + dirs[i][0], iy + dirs[i][1], haveClip ? &clip : nullptr);
            if (contact && !m_contact[i] && !firstSample) {
                const float vn = ClampF(MaxF(Dot(m_peakVel, n), MaxF(Dot(prevVelF, n), Dot(m_velF, n))),
                                        0.0f, 7000.0f);
                if (vn > 160.0f && edgeGain > 0.01f) {
                    const float imp = ClampF((vn - 120.0f) / 1400.0f, 0.18f, 1.55f) * edgeGain;

                    m_bumpVel = m_bumpVel - n * (920.0f * imp);

                    float cross = r.x * (vn * n.y) - r.y * (vn * n.x);
                    if (fabsf(cross) < 4000.0f) {
                        const float tang = m_velF.x * (-n.y) + m_velF.y * n.x;
                        cross += (tang >= 0.0f ? 4500.0f : -4500.0f);
                    }
                    m_omega += edgeGain * 0.12f * (cross / L2);

                    m_wallN = n;
                    m_wallV += ClampF(vn / 1400.0f, 0.22f, 1.5f) * 18.0f * edgeGain;
                }
            }
            m_contact[i] = contact;
            if (contact) {
                const Vec2 vt = m_velF - n * Dot(m_velF, n);
                const float st = Len(vt);
                if (st > 120.0f) {
                    scrapeTarget = scrapeTarget + vt * (ClampF(st / 1000.0f, 0.0f, 1.0f) / st);
                }
            }
        }
        m_scrape = m_scrape + (scrapeTarget - m_scrape) * (1.0f - expf(-dt / 0.045f));
    }
    const Vec2 aTot = aEff + m_scrape * (7500.0f * edgeGain);

    // ---- queued input events (clicks, scrolling from both hook and Raw Input) ----
    {
        InputEvent ev;
        while (PopEvent(ev)) {
            switch (ev.type) {
                case EV_BTN_DOWN:
                    if (ev.button < 3) {
                        m_pollBtnDown[ev.button] = true;
                        m_lastBtnEventMs[ev.button] = nowMs;
                    }
                    ApplyButtonEvent(true, ev.button, kind, special, live, clickGain);
                    break;
                case EV_BTN_UP:
                    if (ev.button < 3) {
                        m_pollBtnDown[ev.button] = false;
                        m_lastBtnEventMs[ev.button] = nowMs;
                    }
                    ApplyButtonEvent(false, ev.button, kind, special, live, clickGain);
                    break;
                case EV_WHEEL: {
                    if (scrollGain > 0.001f && ev.delta != 0) {
                        const float rawNotches = (float)ev.delta / 120.0f;
                        const float shaped = (rawNotches >= 0.0f ? 1.0f : -1.0f) *
                                             powf(ClampF(fabsf(rawNotches), 0.05f, 4.0f), 0.72f);
                        const float wheelMult =
                            (special && m_S.busyCursorSpin && kind == CursorKind::Wait) ? 2.4f : 1.0f;
                        // Rotate and stretch around the hotspot without shifting the anchor point.
                        m_scrollSpin = true;
                        m_lastScrollMs = nowMs;
                        m_omega = ClampF(m_omega - shaped * 4.2f * wheelMult * scrollGain, -55.0f, 55.0f);
                        if (!m_rapidSwitch) {
                            m_morphAxis = {0.0f, 1.0f};
                            m_morphV = ClampF(m_morphV + fabsf(shaped) * 1.4f * MinF(scrollGain, 2.5f) * swSpd,
                                              -35.0f, 35.0f);
                        }
                    }
                    break;
                }
                case EV_HWHEEL: {
                    if (scrollGain > 0.001f && ev.delta != 0) {
                        const float rawNotches = (float)ev.delta / 120.0f;
                        const float shaped = (rawNotches >= 0.0f ? 1.0f : -1.0f) *
                                             powf(ClampF(fabsf(rawNotches), 0.05f, 4.0f), 0.72f);
                        // Rotate and stretch horizontally around the hotspot without shifting the anchor point.
                        m_scrollSpin = true;
                        m_lastScrollMs = nowMs;
                        m_omega = ClampF(m_omega + shaped * 3.4f * scrollGain, -55.0f, 55.0f);
                        if (!m_rapidSwitch) {
                            m_morphAxis = {1.0f, 0.0f};
                            m_morphV = ClampF(m_morphV + fabsf(shaped) * 1.2f * MinF(scrollGain, 2.5f) * swSpd,
                                              -35.0f, 35.0f);
                        }
                    }
                    break;
                }
                default:
                    break;
            }
        }
    }

    // ---- polling fallback for clicks (covers elevated windows / UIPI gaps) ----
    if (!firstSample) {
        static const int kBtnVk[3] = {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON};
        for (int b = 0; b < 3; ++b) {
            const bool isDown = (GetAsyncKeyState(kBtnVk[b]) & 0x8000) != 0;
            if (isDown != m_pollBtnDown[b]) {
                m_pollBtnDown[b] = isDown;
                if (nowMs - m_lastBtnEventMs[b] > 45) {
                    ApplyButtonEvent(isDown, (uint8_t)b, kind, special, live, clickGain);
                }
            }
        }
    }

    // ---- press depth: the cursor sinks while a button is held and springs back on release ----
    {
        const bool down = m_pollBtnDown[0] || m_pollBtnDown[1];
        const bool pressKind = kind == CursorKind::Normal || kind == CursorKind::Hand || kind == CursorKind::No;
        const float target = (down && pressKind) ? 1.0f : 0.0f;
        const float tau = target > m_press ? 0.040f : 0.085f;
        m_press += (target - m_press) * (1.0f - expf(-dt / tau));
        if (target == 0.0f && m_press < 0.003f) m_press = 0.0f;
        if (target == 1.0f && m_press > 0.997f) m_press = 1.0f;
    }
    const float pressGain = ClampF(m_S.pressDepth * live, 0.0f, 2.0f);

    // ---- shake to find: quick back-and-forth wiggles make the cursor swell so it is easy to spot ----
    if (m_S.shakeToFind) {
        if (!firstSample) {
            const bool anyDown = m_pollBtnDown[0] || m_pollBtnDown[1] || m_pollBtnDown[2];
            if (anyDown) {
                // Dragging, drawing or selecting: never treat that as a shake.
                m_turnX = AxisTurn();
                m_turnY = AxisTurn();
                m_turnCount = 0;
                m_shakeOn = false;
            } else {
                const float thr = ClampF(img->radius * 1.6f, 60.0f, 140.0f);
                const bool tx = UpdateTurn(m_turnX, pos.x, thr);
                const bool ty = UpdateTurn(m_turnY, pos.y, thr);
                if (tx || ty) {
                    m_turnTimes[m_turnHead] = nowMs;
                    m_turnHead = (m_turnHead + 1) % kTurnCap;
                    if (m_turnCount < kTurnCap) ++m_turnCount;
                    m_lastTurnMs = nowMs;
                }
                int recent = 0;
                for (int i = 0; i < m_turnCount; ++i) {
                    if (nowMs - m_turnTimes[i] <= kShakeWindowMs) ++recent;
                }
                if (!m_shakeOn && recent >= kShakeTurns) {
                    m_shakeOn = true;
                } else if (m_shakeOn && nowMs - m_lastTurnMs > kShakeHoldMs) {
                    m_shakeOn = false;
                    m_turnCount = 0;
                }
            }
        }
    } else {
        m_shakeOn = false;
    }

    // ---- jelly stop: an abrupt halt after a fast flick squashes along the travel direction ----
    {
        const float spd = Len(m_velF);
        const float jelly = m_S.stopJelly * live;
        if (jelly > 0.01f && !firstSample) {
            if (spd > m_jellyPeak) {
                m_jellyPeak = spd;
            } else {
                m_jellyPeak = MaxF(spd, m_jellyPeak * expf(-dt / 0.12f));
            }
            if (spd > 1500.0f && spd > 0.8f * m_jellyPeak) {
                m_jellyArmed = true;
                m_jellyDir = m_velF * (1.0f / spd);
            }
            if (m_jellyArmed) {
                if (spd < 0.3f * m_jellyPeak) {
                    const bool atEdge = m_contact[0] || m_contact[1] || m_contact[2] || m_contact[3];
                    if (m_jellyPeak > 1100.0f && !atEdge && !m_rapidSwitch && fabsf(m_morphX) < 0.05f &&
                        nowMs - m_lastJellyMs > 140) {
                        const float strength = ClampF((m_jellyPeak - 900.0f) / 3400.0f, 0.12f, 1.0f);
                        m_morphAxis = m_jellyDir;
                        m_morphV = ClampF(m_morphV - 4.0f * strength * jelly * swSpd, -35.0f, 35.0f);
                        m_lastJellyMs = nowMs;
                    }
                    m_jellyArmed = false;
                } else if (spd < 250.0f) {
                    m_jellyArmed = false;
                }
            }
        } else {
            m_jellyArmed = false;
            m_jellyPeak = 0.0f;
        }
    }

    // ---- per-cursor physics tuning ----
    float stiffMult = 1.0f;
    float dampMult = 1.0f;
    float torqueMult = 1.0f;
    float maxAngleCap = kPi;

    if (special && live > 0.01f) {
        switch (kind) {
            case CursorKind::Wait:
                if (m_S.busyCursorSpin) {
                    stiffMult = 0.25f;
                    dampMult = 0.35f;
                    torqueMult = 1.65f;
                }
                break;
            case CursorKind::IBeam:
                stiffMult = 1.15f;
                dampMult = 0.95f;
                torqueMult = 0.78f;
                maxAngleCap = 30.0f * kPi / 180.0f;
                break;
            case CursorKind::ResizeNS:
            case CursorKind::ResizeWE:
            case CursorKind::ResizeNWSE:
            case CursorKind::ResizeNESW:
                stiffMult = 1.35f;
                dampMult = 1.05f;
                torqueMult = 0.68f;
                maxAngleCap = 30.0f * kPi / 180.0f;
                break;
            case CursorKind::Hand:
                torqueMult = 1.20f;
                break;
            case CursorKind::Cross:
                stiffMult = 1.55f;
                dampMult = 1.05f;
                torqueMult = 0.75f;
                maxAngleCap = 35.0f * kPi / 180.0f;
                break;
            default:
                break;
        }
    }

    const bool normalAllowWrap = m_S.unlimitedAngle && maxAngleCap >= (kPi - 0.01f);
    const float normalEffMax = MinF(normalAllowWrap ? kPi : m_S.maxAngleRad, maxAngleCap) * live;

    // While scroll-spinning, allow any cursor to swing and spin freely just like the normal pointer.
    if (m_scrollSpin) {
        stiffMult = MinF(stiffMult, 1.0f);
        dampMult = MinF(dampMult, 1.0f);
    }
    const float effAngleCap = m_scrollSpin ? kPi : maxAngleCap;

    const float I = m_S.inertia;
    const float w0sq = (210.0f * m_S.springStiffness * stiffMult) / I;
    const float w0 = sqrtf(w0sq);
    const float zeta = ClampF(m_S.damping * dampMult, 0.03f, 2.5f);
    const float liveFactor = live;
    const float torqueGain = m_S.physicsStrength * liveFactor * kTorqueScale * torqueMult;
    const float dragGain = m_S.physicsStrength * liveFactor * kDragScale * torqueMult;
    const bool allowWrap = m_S.unlimitedAngle && effAngleCap >= (kPi - 0.01f);
    const float baseMax = MinF(allowWrap ? kPi : m_S.maxAngleRad, effAngleCap);
    const float effMax = baseMax * live;
    const bool wrapAngle = allowWrap && (m_scrollSpin ? (live > 0.01f) : (live > 0.98f));

    // ---- special cursor continuous effects ----
    float specAxisStretchTarget = 0.0f;
    Vec2 specAxis = {1.0f, 0.0f};
    float specUniformScale = 1.0f;

    if (special && live > 0.01f) {
        if (IsResizeKind(kind)) {
            specAxis = ResizeAxis(kind);
            const float vAlong = fabsf(Dot(m_velF, specAxis));
            const float motionStretch = 0.40f * Smooth01((vAlong - 70.0f) / 1400.0f);
            const float grabStretch = 0.20f * m_holdBlend;
            specAxisStretchTarget = (motionStretch + grabStretch) * live;
        } else if (kind == CursorKind::SizeAll) {
            specUniformScale += 0.16f * m_holdBlend * live;
        } else if (kind == CursorKind::Cross) {
            specUniformScale -= 0.14f * m_holdBlend * live;
        } else if (kind == CursorKind::Wait && m_S.busyCursorSpin) {
            m_waitPhase += dt * 5.2f;
            if (m_waitPhase > 2.0f * kPi) m_waitPhase -= 2.0f * kPi;
            specUniformScale += 0.06f * sinf(m_waitPhase) * live;
        }
    }
    m_specStretch += (specAxisStretchTarget - m_specStretch) * (1.0f - expf(-dt / 0.05f));
    if (fabsf(m_specStretch) < 0.001f && specAxisStretchTarget == 0.0f) m_specStretch = 0.0f;

    if (m_shakeAmp > 0.0f) {
        m_shakePhase += dt * 52.0f;
        m_shakeAmp *= expf(-dt / 0.095f);
        if (m_shakeAmp < 0.12f) m_shakeAmp = 0.0f;
    }

    // When switching rapidly (>5/sec), settle switch pop/morph/float straight back to neutral.
    if (m_rapidSwitch) {
        const float settle = expf(-dt / 0.025f);
        m_popX *= settle;
        m_popV = 0.0f;
        m_morphX *= settle;
        m_morphV = 0.0f;
        m_floatY *= settle;
        m_floatV = 0.0f;
        if (fabsf(m_popX) < 0.004f) m_popX = 0.0f;
        if (fabsf(m_morphX) < 0.004f) m_morphX = 0.0f;
        if (fabsf(m_floatY) < 0.08f) m_floatY = 0.0f;
    }

    // ---- fixed-step integration ----
    m_accum += MinF(dt, 0.05f);
    int steps = 0;
    const float bumpW0 = sqrtf(kBumpStiffness);
    const float popK = kPopStiffness * swSpd * swSpd;
    const float morphK = kMorphStiffness * swSpd * swSpd;
    const float floatK = kFloatStiffness * swSpd * swSpd;
    const float popW0 = sqrtf(popK);
    const float morphW0 = sqrtf(morphK);
    const float floatW0 = sqrtf(floatK);
    static const int kEdgeDirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    const float shakeTargetS = m_shakeOn ? (shakeMaxFit - 1.0f) : 0.0f;
    const float shakeCeil = shakeMaxFit - 1.0f + 0.35f;
    const float shakeW0 = sqrtf(kShakeStiffness);
    const float shakeZeta = m_shakeOn ? 0.42f : 0.70f;  // springy swell, calmer return

    while (m_accum >= kFixedStep && steps < 64) {
        const float h = kFixedStep;
        const float c = cosf(m_theta), s = sinf(m_theta);
        const Vec2 r = {r0.x * c - r0.y * s, r0.x * s + r0.y * c};

        const float tqAccel = -(r.x * aTot.y - r.y * aTot.x) / L2;
        const float tqDrag = -(r.x * m_velF.y - r.y * m_velF.x) / L2;
        const float restoring = wrapAngle ? (-w0sq * sinf(m_theta)) : (-w0sq * m_theta);
        const float alpha = (torqueGain * tqAccel + dragGain * tqDrag) / I +
                            restoring - 2.0f * zeta * w0 * m_omega;

        m_omega = ClampF(m_omega + alpha * h, -60.0f, 60.0f);
        m_theta += m_omega * h;

        if (wrapAngle) {
            if (m_theta > kPi) m_theta -= 2.0f * kPi;
            else if (m_theta < -kPi) m_theta += 2.0f * kPi;
        } else if (effMax < 0.001f) {
            m_theta = 0.0f;
            m_omega = 0.0f;
        } else if (m_theta > effMax) {
            m_theta = effMax;
            if (m_omega > 0.0f) m_omega *= -0.35f;
        } else if (m_theta < -effMax) {
            m_theta = -effMax;
            if (m_omega < 0.0f) m_omega *= -0.35f;
        }

        const float ca = -kClickStiffness * m_clickX - 2.0f * 0.22f * sqrtf(kClickStiffness) * m_clickV;
        m_clickV = ClampF(m_clickV + ca * h, -30.0f, 30.0f);
        m_clickX = ClampF(m_clickX + m_clickV * h, -0.8f, 0.8f);

        const float wa = -kWallStiffness * m_wallX - 2.0f * 0.22f * sqrtf(kWallStiffness) * m_wallV;
        m_wallV = ClampF(m_wallV + wa * h, -30.0f, 30.0f);
        m_wallX = ClampF(m_wallX + m_wallV * h, -0.8f, 0.8f);

        // Screen-edge physical rebound spring with elastic wall reflection.
        const Vec2 ba = m_bumpPos * (-kBumpStiffness) - m_bumpVel * (2.0f * 0.26f * bumpW0);
        m_bumpVel.x = ClampF(m_bumpVel.x + ba.x * h, -1600.0f, 1600.0f);
        m_bumpVel.y = ClampF(m_bumpVel.y + ba.y * h, -1600.0f, 1600.0f);
        m_bumpPos.x = ClampF(m_bumpPos.x + m_bumpVel.x * h, -26.0f, 26.0f);
        m_bumpPos.y = ClampF(m_bumpPos.y + m_bumpVel.y * h, -26.0f, 26.0f);

        for (int i = 0; i < 4; ++i) {
            if (!m_contact[i]) continue;
            const Vec2 n = {(float)kEdgeDirs[i][0], (float)kEdgeDirs[i][1]};
            const float intoWall = Dot(m_bumpPos, n);
            if (intoWall > 0.0f) {
                m_bumpPos = m_bumpPos - n * intoWall;
                const float vnWall = Dot(m_bumpVel, n);
                if (vnWall > 0.0f) {
                    m_bumpVel = m_bumpVel - n * (1.42f * vnWall);
                    if (vnWall > 55.0f) {
                        m_wallN = n;
                        m_wallV += ClampF(vnWall / 450.0f, 0.0f, 0.8f) * 6.0f;
                    }
                }
            }
        }

        if (!m_rapidSwitch) {
            // Floaty scale pop spring
            const float pa = -popK * m_popX - 2.0f * 0.21f * popW0 * m_popV;
            m_popV = ClampF(m_popV + pa * h, -38.0f, 38.0f);
            m_popX = ClampF(m_popX + m_popV * h, -0.45f, 0.90f);

            // Elastic squash-and-stretch morph spring
            const float ma = -morphK * m_morphX - 2.0f * 0.20f * morphW0 * m_morphV;
            m_morphV = ClampF(m_morphV + ma * h, -38.0f, 38.0f);
            m_morphX = ClampF(m_morphX + m_morphV * h, -0.50f, 1.10f);

            // Buoyant floaty hop spring
            const float fa = -floatK * m_floatY - 2.0f * 0.28f * floatW0 * m_floatV;
            m_floatV = ClampF(m_floatV + fa * h, -560.0f, 560.0f);
            m_floatY = ClampF(m_floatY + m_floatV * h, -28.0f, 18.0f);
        }

        // Shake-to-find swell spring
        const float shA = -kShakeStiffness * (m_shakeS - shakeTargetS) - 2.0f * shakeZeta * shakeW0 * m_shakeV;
        m_shakeV = ClampF(m_shakeV + shA * h, -40.0f, 40.0f);
        m_shakeS = ClampF(m_shakeS + m_shakeV * h, -0.35f, shakeCeil);

        m_accum -= h;
        ++steps;
    }
    if (steps >= 64) m_accum = 0.0f;

    // Release scroll-spin mode smoothly once the cursor settles back within its normal tilt range.
    if (m_scrollSpin && ((nowMs - m_lastScrollMs > 250 &&
                          fabsf(m_theta) <= normalEffMax + 0.001f && fabsf(m_omega) < 2.0f) ||
                         (live <= 0.01f && fabsf(m_theta) < 0.001f && fabsf(m_omega) < 0.05f))) {
        m_scrollSpin = false;
    }

    // Snap cleanly to rest so idle cursors stay crisp and zero-CPU.
    const float speed = Len(m_velF);
    if (Len(aTot) < 350.0f && speed < 40.0f && fabsf(m_theta) < 0.0008f && fabsf(m_omega) < 0.03f) {
        m_theta = 0.0f;
        m_omega = 0.0f;
    }
    if (fabsf(m_clickX) < 0.002f && fabsf(m_clickV) < 0.03f) {
        m_clickX = 0.0f;
        m_clickV = 0.0f;
    }
    if (fabsf(m_wallX) < 0.002f && fabsf(m_wallV) < 0.03f) {
        m_wallX = 0.0f;
        m_wallV = 0.0f;
    }
    if (Len(m_bumpPos) < 0.08f && Len(m_bumpVel) < 2.0f) {
        m_bumpPos = Vec2();
        m_bumpVel = Vec2();
    }
    if (fabsf(m_popX) < 0.0015f && fabsf(m_popV) < 0.02f) {
        m_popX = 0.0f;
        m_popV = 0.0f;
    }
    if (fabsf(m_morphX) < 0.0015f && fabsf(m_morphV) < 0.02f) {
        m_morphX = 0.0f;
        m_morphV = 0.0f;
    }
    if (fabsf(m_floatY) < 0.06f && fabsf(m_floatV) < 1.5f) {
        m_floatY = 0.0f;
        m_floatV = 0.0f;
    }
    if (!m_shakeOn && fabsf(m_shakeS) < 0.003f && fabsf(m_shakeV) < 0.05f) {
        m_shakeS = 0.0f;
        m_shakeV = 0.0f;
    }

    // ---- motion blur vector & rotational sweep ----
    Vec2 blurVec = {0.0f, 0.0f};
    float blurDTheta = 0.0f;
    bool blurActive = false;

    if (m_S.motionBlur && m_S.motionBlurAmount > 0.001f) {
        const float blurGain = m_S.motionBlurAmount * live;
        if (blurGain > 0.001f) {
            const Vec2 visualVel = m_velF + m_bumpVel * 0.7f;
            const float vMag = Len(visualVel);
            if (vMag > 140.0f) {
                const float maxLinPx = ClampF(48.0f * blurGain, 0.0f, 128.0f);
                const float rawLin = (vMag - 140.0f) * 0.020f * blurGain;
                const float linLen = maxLinPx > 0.1f ? (maxLinPx * tanhf(rawLin / maxLinPx)) : 0.0f;
                if (linLen > 0.5f) {
                    blurVec = visualVel * (linLen / vMag);
                }
            }

            const float absOmega = fabsf(m_omega);
            if (absOmega > 2.5f) {
                const float effOmega = (m_omega > 0.0f) ? (absOmega - 2.5f) : -(absOmega - 2.5f);
                const float maxAng = ClampF(0.55f * blurGain, 0.0f, 1.35f);
                const float rawAng = effOmega * 0.022f * blurGain;
                if (maxAng > 0.01f) {
                    blurDTheta = maxAng * tanhf(rawAng / maxAng);
                }
            }

            if (Len(blurVec) + fabsf(blurDTheta) * img->radius >= 0.75f) {
                blurActive = true;
            }
        }
    }

    // ---- deformation ----
    const float stretchE = m_S.squashStretch * 0.42f * Smooth01((speed - 220.0f) / 3200.0f) * live;
    const Vec2 u = speed > 1e-3f ? Vec2{m_velF.x / speed, m_velF.y / speed} : Vec2{1.0f, 0.0f};
    const float sa = ClampF(1.0f + stretchE, 0.45f, 1.85f);
    const float sp = 1.0f / sqrtf(sa);
    const float cc = ClampF(m_clickX, -0.45f, 0.55f);
    const float wx = ClampF(m_wallX, -0.35f, 0.48f);
    const float pressScale = 1.0f - 0.07f * m_press * pressGain;
    const float uScale = ClampF(specUniformScale + m_popX, 0.50f, 1.95f) * pressScale * (1.0f + m_shakeS);
    const float morphAlong = ClampF(1.0f + m_morphX, 0.50f, 2.15f);
    const float morphPerp = 1.0f / powf(morphAlong, 0.58f);
    const float specAlong = ClampF(1.0f + m_specStretch, 0.75f, 1.65f);
    const float specPerp = 1.0f / sqrtf(specAlong);

    Vec2 visualOffset = {m_bumpPos.x, m_bumpPos.y + m_floatY};
    if (m_shakeAmp > 0.0f) {
        visualOffset.x += sinf(m_shakePhase) * m_shakeAmp;
    }

    // ---- appear fade-in (layered-window constant alpha) ----
    BYTE alpha = 255;
    if (m_appearing) {
        const float p = (float)(nowMs - m_appearStartMs) / (float)kAppearMs;
        if (p >= 1.0f) {
            m_appearing = false;
        } else {
            alpha = (BYTE)ClampI((int)(255.0f * (0.45f + 0.55f * Smooth01(p)) + 0.5f), 0, 255);
        }
    }

    const bool waitPulseActive = (special && m_S.busyCursorSpin && kind == CursorKind::Wait && live > 0.01f);
    const bool blurNeedsUpdate = blurActive || m_wasBlurred;
    const bool moving = m_theta != 0.0f || m_omega != 0.0f || m_clickX != 0.0f || m_clickV != 0.0f ||
                        m_wallX != 0.0f || m_wallV != 0.0f || stretchE > 0.0005f ||
                        m_bumpPos.x != 0.0f || m_bumpPos.y != 0.0f || m_bumpVel.x != 0.0f ||
                        m_bumpVel.y != 0.0f || m_popX != 0.0f || m_popV != 0.0f ||
                        m_morphX != 0.0f || m_morphV != 0.0f ||
                        m_floatY != 0.0f || m_floatV != 0.0f ||
                        m_specStretch != 0.0f || m_shakeAmp != 0.0f ||
                        fabsf(specUniformScale - 1.0f) > 0.001f || waitPulseActive || blurNeedsUpdate ||
                        (m_press != 0.0f && m_press != 1.0f) || m_shakeOn || m_shakeS != 0.0f ||
                        m_shakeV != 0.0f || fadeActive || m_appearing;

    // ---- canvas size (extra room for rebound bumps, stretched cursors, switch pops, motion blur and the
    //      shake-to-find swell; the big envelope is used only while shaking so normal frames stay cheap) ----
    const bool bigEnv = m_shakeOn || fabsf(m_shakeS) > 0.01f || fabsf(m_shakeV) > 0.1f;
    const float envMul = bigEnv ? MaxF(2.2f, shakeMaxFit * 1.25f + 0.3f) : 2.2f;
    int half = ((int)ceilf(imgRadius * envMul) + 38 + blurPad + switchPad + 15) / 16 * 16;
    half = ClampI(half, 112, 384);
    const int canvas = half * 2;
    if (!EnsureCanvas(canvas)) {
        EnterCooldown(nowMs, 1000, false, L"failed to allocate DIB canvas");
        return;
    }

    const size_t frameIdx = img->frames.size() > 1
                                ? (size_t)((nowMs - m_aniStart) / kAniFrameMs) % img->frames.size()
                                : 0;
    const bool frameChanged = frameIdx != m_lastFrameIdx;
    const bool posChanged = ix != m_lastIx || iy != m_lastIy;
    if (posChanged) m_lastMoveMs = nowMs;

    const bool needRaster = m_forceRaster || moving || frameChanged;
    bool needPresent = needRaster || posChanged || !m_visible || alpha != m_lastAlpha;

    if (needRaster) {
        const float c = cosf(m_theta), s = sinf(m_theta);
        const Mat2 R = {c, -s, s, c};
        const Mat2 S_pop = {uScale, 0.0f, 0.0f, uScale};
        const Mat2 S_morph = AxisScale(m_morphAxis, morphAlong, morphPerp);
        const Mat2 S_spec = AxisScale(specAxis, specAlong, specPerp);
        const Mat2 C = AxisScale(d0, 1.0f - cc, 1.0f + 0.45f * cc);
        const Mat2 Wv = AxisScale(u, sa, sp);
        const Mat2 Ww = AxisScale(m_wallN, 1.0f - wx, 1.0f + 0.5f * wx);
        const Mat2 A = Mul(Ww, Mul(Wv, Mul(R, Mul(C, Mul(S_spec, Mul(S_morph, S_pop))))));

        size_t visiblePx = Rasterize(*img, img->frames[frameIdx], A, visualOffset,
                                     blurVec, blurDTheta, blurActive);
        if (fadeActive && m_fadeImg && visiblePx >= 2) {
            BlendFade(*m_fadeImg, m_fadeImg->frames[m_fadeFrame], A, visualOffset, fadeT);
        }
        if (visiblePx < 2) {
            ResetDynamics();
            blurActive = false;
            visiblePx = Rasterize(*img, img->frames[frameIdx], {1.0f, 0.0f, 0.0f, 1.0f}, Vec2(),
                                  Vec2(), 0.0f, false);
        }
        m_wasBlurred = blurActive;
        m_lastVisiblePx = visiblePx;
        m_forceRaster = false;
        if (m_logRaster) {
            m_logRaster = false;
            DIAG(L"Overlay active: canvas=%d visiblePx=%d image=%dx%d hot=%d,%d band=%lu direct=%d",
                 m_canvasSize, (int)visiblePx, img->w, img->h, (int)img->hx, (int)img->hy,
                 (m_target == m_band) ? 1UL : 0UL, img->direct ? 1 : 0);
        }
    }

    if (m_lastVisiblePx < 2) {
        Deactivate();
        return;
    }

    if (!m_visible) {
        ShowTarget();
        m_visible = true;
        m_tTop = nowMs;
        needPresent = true;
    }

    if (needPresent) {
        if (!PresentOverlay(ix, iy, alpha)) {
            const DWORD err = GetLastError();
            DIAG(L"UpdateLayeredWindow failed, error %lu", err);
            if (m_band && m_target == m_band && m_presentFails >= 2) {
                // explorer's window cannot be drawn into: use our own window instead.
                m_bandFailed = m_band;
                m_bandFailedMs = GetTickCount64();
                ResolveTarget();
                m_presentFails = 0;
                return;
            }
            if (++m_presentFails >= 8) {
                DestroyCanvas();
                EnterCooldown(nowMs, 1000, false, L"UpdateLayeredWindow failed repeatedly");
            }
            return;
        }
        m_presentFails = 0;
        m_lastAlpha = alpha;
        m_lastIx = ix;
        m_lastIy = iy;
        m_lastFrameIdx = frameIdx;
    }

    if (!m_nativeHidden && IsWindowVisible(m_target) && m_lastVisiblePx >= 2) {
        if (!SetNativeHidden(true)) {
            EnterCooldown(nowMs, 1500, true, L"MagShowSystemCursor(FALSE) failed");
        }
    }

    // Low-power idle: nothing is moving, animating, pending or held, so let the render loop sleep until
    // the input thread wakes it (or the idle poll period elapses to catch cursor shape changes).
    m_idleHint = m_S.idleSaver && m_visible && !moving && !posChanged && !frameChanged && !pending &&
                 !m_appearing && !fadeActive && alpha == 255 &&
                 !m_occluded && m_graceStartMs == 0 && m_cooldownUntilMs == 0 &&
                 img->frames.size() <= 1 && nowMs - m_lastMoveMs >= kIdleAfterMs;
}

// ---- main loop --------------------------------------------------------------------

void Engine::Run() {
    m_lastT = NowSec();
    m_deadline = m_lastT;
    for (;;) {
        if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) break;

        PumpMessages();

        const double now = NowSec();
        float dt = (float)(now - m_lastT);
        m_lastT = now;
        if (dt > 0.1f) {
            dt = 1.0f / 60.0f;
            m_prevValid = false;
        }
        if (dt < 1e-4f) dt = 1e-4f;

        const ULONGLONG ms = GetTickCount64();
        SyncSettings();
        Periodic(ms);
        Frame(dt, ms);
        if (m_idleHint) {
            WaitForWork(kIdleWaitMs, true);
        } else {
            g_renderIdle.store(false, std::memory_order_relaxed);
            WaitNextFrame();
        }
    }
    g_renderIdle.store(false, std::memory_order_relaxed);
}

void Engine::Shutdown() {
    if (m_down) return;
    m_down = true;

    Deactivate();
    if (m_mag.initialized && m_mag.show) m_mag.show(TRUE);
    m_nativeHidden = false;
    m_mag.Unload();

    DestroyCanvas();
    if (m_memDc) {
        DeleteDC(m_memDc);
        m_memDc = nullptr;
    }
    if (m_hwnd) {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }
    if (m_class) {
        UnregisterClassW(m_className, m_hinst);
        m_class = 0;
    }
    if (m_timer) {
        CloseHandle(m_timer);
        m_timer = nullptr;
    }
    m_cache.clear();
    m_byContent.clear();
    m_curImg.reset();
    m_fadeImg.reset();
}

// ---------------------------------------------------------------------------
// Threads
// ---------------------------------------------------------------------------

static DWORD WINAPI InputThreadProc(LPVOID) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);

    g_inputHinst = (HINSTANCE)&__ImageBase;

    for (int i = 0; i < kSeenCap; ++i) {
        g_seenHook[i].valid = false;
        g_seenRaw[i].valid = false;
    }
    g_seenHookNext = 0;
    g_seenRawNext = 0;
    g_hookMissCount = 0;
    g_lastRehookMs = 0;

    wchar_t inCls[64] = {};
    wsprintfW(inCls, L"WhPhysicsCursorInput_%08X_%08X", GetCurrentProcessId(), GetTickCount());
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = InputWndProc;
    wc.hInstance = g_inputHinst;
    wc.lpszClassName = inCls;
    ATOM atom = RegisterClassExW(&wc);

    HWND inHwnd = nullptr;
    if (atom) {
        inHwnd = CreateWindowExW(0, inCls, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, g_inputHinst, nullptr);
    }

    // Message-only windows get no WM_POWERBROADCAST broadcasts; ask for suspend/resume explicitly.
    HPOWERNOTIFY powerNotify = inHwnd ? RegisterSuspendResumeNotification(inHwnd, DEVICE_NOTIFY_WINDOW_HANDLE) : nullptr;

    bool rawOk = false;
    if (inHwnd) {
        rawOk = RegisterRawMouseInput(inHwnd);
        SetTimer(inHwnd, 1, 5000, nullptr);
    }

    HMODULE wtsMod = LoadLibraryExW(L"wtsapi32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    PFN_WTSRegisterSessionNotification wtsReg = nullptr;
    PFN_WTSUnRegisterSessionNotification wtsUnreg = nullptr;
    bool wtsRegistered = false;
    if (wtsMod && inHwnd) {
        wtsReg = (PFN_WTSRegisterSessionNotification)GetProcAddress(wtsMod, "WTSRegisterSessionNotification");
        wtsUnreg = (PFN_WTSUnRegisterSessionNotification)GetProcAddress(wtsMod, "WTSUnRegisterSessionNotification");
        if (wtsReg && wtsReg(inHwnd, NOTIFY_FOR_THIS_SESSION)) {
            wtsRegistered = true;
        }
    }

    ReinstallMouseHook(GetTickCount64(), true);
    if (!g_mouseHook && !rawOk) {
        Wh_Log(L"Both WH_MOUSE_LL and Raw Input failed (%lu); click and scroll reactions disabled.",
               GetLastError());
    }

    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    if (g_inputReady) SetEvent(g_inputReady);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    if (rawOk) UnregisterRawMouseInput();
    if (powerNotify) UnregisterSuspendResumeNotification(powerNotify);
    if (inHwnd) {
        KillTimer(inHwnd, 1);
        if (wtsRegistered && wtsUnreg) wtsUnreg(inHwnd);
        DestroyWindow(inHwnd);
    }
    if (wtsMod) FreeLibrary(wtsMod);
    if (atom) UnregisterClassW(inCls, g_inputHinst);
    return 0;
}

// If this process dies with an unhandled exception while the native pointer is hidden, show it again.
// (A kill from Task Manager cannot be caught; the next start of the mod restores the pointer instead.)
static LPTOP_LEVEL_EXCEPTION_FILTER g_prevFilter = nullptr;

static LONG WINAPI CrashFilter(EXCEPTION_POINTERS* e) {
    if (auto show = g_magShowFn.load()) show(TRUE);
    return g_prevFilter ? g_prevFilter(e) : EXCEPTION_CONTINUE_SEARCH;
}

struct EngineGuard {
    Engine* e;
    ~EngineGuard() {
        if (e) {
            e->Shutdown();
            delete e;
        }
    }
};

static DWORD WINAPI RenderThreadProc(LPVOID) {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        auto setCtx = (PFN_SetThreadDpiAwarenessContext)GetProcAddress(user32, "SetThreadDpiAwarenessContext");
        if (setCtx) setCtx((void*)(intptr_t)-4);  // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
    }
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);

    g_inputReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_inputThread = CreateThread(nullptr, 0, InputThreadProc, nullptr, 0, &g_inputThreadId);
    if (g_inputThread && g_inputReady) WaitForSingleObject(g_inputReady, 3000);

    {
        Engine* engine = new Engine();
        EngineGuard guard = {engine};
        if (engine->Init()) {
            Wh_Log(L"Physics Cursor running.");
            engine->Run();
        } else {
            Wh_Log(L"Physics Cursor failed to initialise.");
        }
    }

    if (g_inputThread) {
        // Retry: the input thread's message queue may not exist yet. It never sends messages to this
        // thread, so waiting for it without a timeout cannot deadlock, and it must be gone before the
        // mod's code is unmapped.
        while (WaitForSingleObject(g_inputThread, 0) == WAIT_TIMEOUT &&
               !PostThreadMessageW(g_inputThreadId, WM_QUIT, 0, 0)) {
            Sleep(50);
        }
        WaitForSingleObject(g_inputThread, INFINITE);
        CloseHandle(g_inputThread);
        g_inputThread = nullptr;
    }
    if (g_inputReady) {
        CloseHandle(g_inputReady);
        g_inputReady = nullptr;
    }
    return 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// Tool-mod body (runs in the dedicated windhawk.exe process)
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Init");
    g_prevFilter = SetUnhandledExceptionFilter(CrashFilter);
    InitializeCriticalSection(&g_settingsCs);
    g_settingsCsReady = true;
    {
        Settings s;
        LoadSettings(s);
        g_shared = s;
    }
    g_settingsVer.store(0);
    g_ringHead.store(0);
    g_ringTail.store(0);

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);  // optional: without it idle mode just uses the timeout

    g_renderThread = CreateThread(nullptr, 0, RenderThreadProc, nullptr, 0, nullptr);
    if (!g_renderThread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        if (g_wakeEvent) {
            CloseHandle(g_wakeEvent);
            g_wakeEvent = nullptr;
        }
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (!g_settingsCsReady) return;
    Settings s;
    LoadSettings(s);
    EnterCriticalSection(&g_settingsCs);
    g_shared = s;
    LeaveCriticalSection(&g_settingsCs);
    g_settingsVer.fetch_add(1, std::memory_order_release);
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninit");
    // Wait for the render thread without a timeout: returning while it still runs would let Windhawk unmap
    // this code under it. The render thread never sends messages to this thread, so this cannot deadlock.
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_renderThread) {
        WaitForSingleObject(g_renderThread, INFINITE);
        CloseHandle(g_renderThread);
        g_renderThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }
    if (g_settingsCsReady) {
        DeleteCriticalSection(&g_settingsCs);
        g_settingsCsReady = false;
    }
    SetUnhandledExceptionFilter(g_prevFilter);
}

// ---------------------------------------------------------------------------
// explorer.exe: a window above the Start menu
// ---------------------------------------------------------------------------
// Windows lets only some of its own processes put a window above the Start menu, Search and the notification
// center, and explorer.exe is one of them. In explorer.exe the mod only creates that window (in the UIAccess
// band, or the system tools band) and runs its message loop. The mod's own process finds it and draws into it
// with UpdateLayeredWindow. Nothing else runs in explorer.exe: no hooks, no raw input, no timers.

static HANDLE g_bandThread;
static DWORD g_bandThreadId;

static DWORD WINAPI BandThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);  // the tool process draws in pixels
    HINSTANCE inst = (HINSTANCE)&__ImageBase;
    WNDCLASSW wc = {};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = inst;
    wc.lpszClassName = BAND_CLASS;
    RegisterClassW(&wc);

    using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                               HINSTANCE, LPVOID, DWORD);
    auto createInBand = (CreateWindowInBand_t)GetProcAddress(GetModuleHandleW(L"user32.dll"), "CreateWindowInBand");
    HWND w = nullptr;
    static const DWORD bands[] = {2, 16};  // ZBID_UIACCESS, ZBID_SYSTEM_TOOLS
    for (DWORD band : bands) {
        if (!createInBand) break;
        w = createInBand(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                         BAND_CLASS, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, inst, nullptr, band);
        Wh_Log(L"CreateWindowInBand(%lu): %p (%lu)", band, w, w ? 0 : GetLastError());
        if (w) break;
    }

    // The tool process tells this window which process it is; when that process ends, however it ends,
    // the window hides.
    HANDLE watched = nullptr;
    for (bool quit = !w; !quit;) {
        if (MsgWaitForMultipleObjects(watched ? 1 : 0, watched ? &watched : nullptr, FALSE, INFINITE, QS_ALLINPUT) ==
                WAIT_OBJECT_0 &&
            watched) {
            ShowWindow(w, SW_HIDE);
            CloseHandle(watched);
            watched = nullptr;
            continue;
        }
        MSG m;
        while (!quit && PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) {
                quit = true;
            } else if (m.message == WM_APP_WATCH && m.hwnd == w) {
                // only a process that owns the mod's own overlay window
                DWORD pid = (DWORD)m.wParam, owner;
                for (HWND t = FindWindowExW(nullptr, nullptr, OVERLAY_CLASS, nullptr); t;
                     t = FindWindowExW(nullptr, t, OVERLAY_CLASS, nullptr)) {
                    if (!GetWindowThreadProcessId(t, &owner) || owner != pid) continue;
                    if (HANDLE h = OpenProcess(SYNCHRONIZE, FALSE, pid)) {
                        if (watched) CloseHandle(watched);
                        watched = h;
                    }
                    break;
                }
            } else {
                DispatchMessageW(&m);
            }
        }
    }
    if (watched) CloseHandle(watched);
    if (w) DestroyWindow(w);
    UnregisterClassW(BAND_CLASS, inst);
    return 0;
}

// Only the shell's explorer.exe makes the window: not folder windows in processes of their own, and not the
// brief ones that hand a path to the shell. Once the desktop exists, its owner is the shell; while explorer is
// starting there is none yet, and the command line tells.
static bool IsShellExplorer() {
    if (HWND shell = GetShellWindow()) {
        DWORD owner = 0;
        GetWindowThreadProcessId(shell, &owner);
        return owner == GetCurrentProcessId();
    }
    WCHAR cmd[1024];
    wcsncpy_s(cmd, GetCommandLineW(), _TRUNCATE);
    _wcslwr_s(cmd);
    return !wcsstr(cmd, L"/factory") && !wcsstr(cmd, L"/separate") && !wcsstr(cmd, L"-embedding");
}

static void StopBandThread() {
    if (!g_bandThread) return;
    do PostThreadMessageW(g_bandThreadId, WM_QUIT, 0, 0);  // again while its message queue may not exist yet
    while (WaitForSingleObject(g_bandThread, 50) == WAIT_TIMEOUT);
    CloseHandle(g_bandThread);
    g_bandThread = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process. explorer.exe is
// only used to host the overlay window (see above).
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;
bool g_isExplorer;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    WCHAR exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, ARRAYSIZE(exe));
    const WCHAR* name = wcsrchr(exe, L'\\');
    if (name && !_wcsicmp(name + 1, L"explorer.exe")) {
        if (!IsShellExplorer()) return FALSE;
        g_isExplorer = true;
        g_bandThread = CreateThread(nullptr, 0, BandThread, nullptr, 0, &g_bandThreadId);
        return g_bandThread != nullptr;
    }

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
    if (g_isToolModProcessLauncher || g_isExplorer) {
        return;
    }

    WhTool_ModSettingsChanged();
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
