// ==WindhawkMod==
// @id              animated-dynamic-cursor
// @name            Animated Dynamic Cursor
// @description     Replaces the static mouse cursor with a physically simulated, animated cursor that swings, wobbles, squashes and bounces around its hotspot, with optional playful extras
// @version         1.18.0
// @author          Deepma1ya
// @github          https://github.com/Deepma1ya
// @license         MIT
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -ldwmapi -lgdi32 -luser32 -lshell32 -lshcore -lwtsapi32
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
  spin around the hotspot.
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
* **Fun extras (all off by default)** - optional toys, each with its own switch:
  * **Idle breathing and nap** - after a few seconds of stillness the cursor
    breathes slowly, then settles into a sleepy tilt. Moving the mouse wakes it
    with a little pop. The render loop goes back to sleep once it has settled.
  * **Dizzy spin** - move the mouse in fast circles and the cursor winds up into a
    wobbling spin, then unwinds with a jelly wobble when you stop.
  * **Heavy drag** - while a button is held and you drag, the cursor leans and
    stretches as if it were carrying something heavy, then bounces back on release.
  * **Hold to charge** - press and hold without moving and the cursor slowly
    shrinks and tenses up like winding a spring. On release it springs out with
    a pop and a small sparkle burst; a longer hold gives a bigger release.
  * **Floating shadow** - a soft low-resolution blurred shadow under the cursor
    that gives it depth. It drifts away and softens while you move fast, as if
    the cursor is lifting off the screen, and tightens when you press down.
  * **Sparkles on clicks** - a few small, flat, solid confetti shapes (dots, rounded
    stars, dashes and rings) pop out when you left-click or right-click.
  * **Sparkles everywhere else** - the same confetti for everything except clicks:
    when you slam the pointer hard into the edge of the screen, when the dizzy
    spin ends and during the idle antics. Independent of the click
    sparkles, so you can have either one, both or neither.
  * **Idle antics** - when you leave the mouse alone the cursor starts playing near
    the real pointer: it floats around, looks about, hops, twirls, plays peek-a-boo,
    dances, orbits, stretches, zooms about and pokes at things. It can also turn
    into a rocket and fly a figure of eight, race after a butterfly
    or a little bird (which gets scared, flies a different random path every time
    and, if you interrupt, flies off into the distance and fades away; the pointer
    turns to point where it is going and wags its tail as it chases), sneeze, blow bubbles, or curl up for a nap with
    little Zs and a breathing sleep (with a gently twitching tail) until a bird or butterfly comes
    to wake it (or you move the mouse). Touch the mouse and
    it flies back to the real position in a little hurry; clicking delivers the
    click at the real pointer and brings it back almost at once. It plays for about
    two minutes, then settles down until you use the mouse again. It animates every
    frame while playing, so it uses more power than the still pointer.
* **Pointer size** - the animated pointer follows Windows' own pointer size setting
  (Settings > Accessibility > Mouse pointer and touch), on every monitor scaling.
* **Hiding the real pointer** - by default the real pointer is hidden with the
  Magnification API. On Windows builds where that API stops working (a second,
  native pointer appears next to the animated one: Windows 11 build 26300 and
  newer) the mod also swaps the standard Windows pointers (arrow, hand, text,
  resize, move, busy, ...) for an invisible one while the animated pointer is
  showing. The setting "Hiding the real pointer" can force that swap on every build
  ("Always swap"), which also keeps screen sharing, streaming and recording tools
  from drawing the real pointer on top of the animated one, or turn it off
  ("Magnification API only"). Pointers that apps or games draw themselves are not
  swapped. The normal pointers are put back whenever the animated pointer stops, on
  unload, after a crash and if the mod's process is ended (see Troubleshooting).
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
  (a few checks per second) only catches cursor shape changes that happen
  without movement.

## How it works

The mod runs as a Windhawk *tool mod* in its own `windhawk.exe` process: the
Raw Input mouse reader, the Magnification API and the physics / drawing loop all
live there, so nothing here can hang or crash `explorer.exe`. The only thing that needs
`explorer.exe` is creating a window in the UIAccess band (above Start, Search and
the notification center), so inside `explorer.exe` the mod just creates that
window and pumps its messages. The tool process draws into it. If that window
does not exist, the tool process falls back to its own topmost window.

## Troubleshooting

* **Cursor reverts to native over Task Manager or elevated overlays** - if a
  higher-privilege opaque window sits above the overlay band, the mod
  automatically restores the native cursor while hovering over it so your cursor
  never vanishes.
* **Two pointers at once (a native one next to the animated one)** - on Windows 11
  build 26300 and newer the Magnification API stops hiding the real pointer. The
  default "Automatic" mode handles it by swapping the system pointers for an
  invisible one; if you see it on another build, set "Hiding the real pointer" to
  "Always swap the system pointers". (Diagnosed and first worked around by a user
  in windhawk-mods issue #9054.)
* **Pointer looks wrong or missing while the system pointers are swapped** - set
  "Hiding the real pointer" to "Magnification API only", or disable the mod. The
  normal pointers are restored automatically in every case the mod can detect; if
  they are ever not,
  open Settings > Bluetooth & devices > Mouse > Additional mouse settings >
  Pointers and press Apply, or sign out and back in.
* **Animation stops after the mod's process was ended** - the mod runs in its own
  `windhawk.exe -tool-mod` process. If that process is crashed or ended from Task
  Manager, Windows gives you the normal pointer back, but nothing restarts the
  animation. Disable and re-enable the mod in Windhawk to start it again.
* **Good to know** - the animated cursor is a real window composited by the
  desktop, so it can trail the hardware pointer by about a frame, and it shows up in
  screenshots and recordings that normally leave the pointer out. (See
  "Hiding the real pointer" for the opposite problem: capture tools drawing the
  real pointer on top of it.)
* **Other cursor mods** - this mod includes its own motion blur and shake-to-find.
  Do not run it together with Cursor Motion Blur, Pointer Afterimage Motion Blur,
  Shake to Find Cursor or the macOS magnifying cursor mod: two mods hiding the
  native pointer and drawing their own will fight each other. When system pointer
  swapping is active (Automatic on Windows 11 build 26300+, or Always swap), it
  also reloads the registry cursor scheme on restore, so it can conflict with
  Language Cursor, Extra Dim, Mouse Cursor Themes, Cursor auto-hide and Cursor
  Theme Sync.

## Credits

The fix for the double pointer on Windows 11 build 26300 and newer is based on the
diagnosis and the working approach (swapping the system pointers for an invisible
one) shared by a user in
[windhawk-mods issue #9054](https://github.com/ramensoftware/windhawk-mods/issues/9054).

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
- idleNap: false
  $name: Idle breathing and nap
  $description: After the AFK time (see "Time until AFK animations start") the cursor breathes slowly, then settles into a sleepy tilt. Moving the mouse wakes it with a little pop.
- dizzySpin: false
  $name: Dizzy spin
  $description: Moving the mouse in fast circles winds the cursor up into a wobbling spin. When you stop it unwinds with a jelly wobble. Ignored while a mouse button is held.
- heavyDrag: false
  $name: Heavy drag
  $description: While a mouse button is held and you drag, the cursor leans and stretches as if carrying something heavy, then bounces back on release.
- holdToCharge: false
  $name: Hold to charge
  $description: Press and hold a mouse button without moving and the cursor slowly shrinks and tenses up like winding a spring. Releasing springs it out with a pop and a small sparkle burst; a longer hold gives a bigger release.
- floatingShadow: false
  $name: Floating shadow
  $description: Adds a soft shadow under the cursor that gives it depth. It drifts away and softens when moving fast, as if lifting off the screen, and tightens when you press down.
- sparklePop: false
  $name: Sparkles on clicks
  $description: A few small, flat, solid confetti shapes (dots, rounded stars, dashes and rings) pop out when you left-click or right-click.
- sparkleElsewhere: false
  $name: Sparkles everywhere else
  $description: The same confetti shapes for everything except clicks - when you slam the pointer hard into the edge of the screen, when the dizzy spin ends, and during the idle antics (twirls, landings, peek-a-boo, ta-da and so on). Works on its own, so you can have these without the click sparkles.
- idleAntics: false
  $name: Idle antics (playful)
  $description: When you leave the mouse alone the cursor plays by itself close to the real pointer (floating, looking around, hopping, twirling, peek-a-boo, dancing, flying as a rocket, chasing a butterfly or a bird, napping with little Zs, sneezing, blowing bubbles and more). Touch the mouse and it flies back to the real position in a little hurry; a click brings it back almost instantly. It plays for about two minutes, then rests until you use the mouse again. It animates every frame while playing, so it uses a little more power than the still pointer.
- anticsDistance: 70
  $name: Idle antics - how far it wanders (pixels)
  $description: How far from the real pointer the cursor goes while playing. Small values keep it close. (When it chases a bird or butterfly it needs more room and ranges about twice as far.)
- afkDelay: 4
  $name: Time until AFK animations start (seconds)
  $description: How long the mouse must be left alone before the idle animations begin (the idle antics, and the idle breathing and nap).
- pointerHiding: auto
  $name: Hiding the real pointer
  $description: How the real Windows pointer is hidden while the animated pointer is showing. Automatic uses the Magnification API and, on Windows builds where that API stops hiding the pointer (a second, native pointer appears next to the animated one - Windows 11 build 26300 and newer), also swaps the system pointers for an invisible one. "Always swap" does the swap on every Windows build and also hides the real pointer from screen sharing, streaming and recording tools, which otherwise draw it on top of the animated one. The swapped pointers are put back whenever the animated pointer stops, on unload, after a crash and if the mod's process is ended. Pointers that apps or games draw themselves are not swapped.
  $options:
  - auto: Automatic (recommended)
  - magnification: Magnification API only
  - swap: Always swap the system pointers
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
  $name: Cursor switch buoyant pop (%)
  $description: Adds extra buoyant pop and stretch around the pinned hotspot when switching shapes (0 to 300). The cursor tip always stays locked to the real click position.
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
#include <shellscalingapi.h>
#include <sddl.h>
#include <wtsapi32.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <array>
#include <vector>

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
constexpr ULONGLONG kAniFrameMs = 50;           // animated cursor frame time
constexpr int kMaxAniFrames = 48;
constexpr ULONGLONG kMaxAniCaptureMs = 15;      // cap capture time so cursor switches never hitch
constexpr int kImageMargin = 2;                 // transparent padding around cursor images
constexpr uint32_t kRingSize = 256;             // must be a power of two
constexpr int kMaxBlurTaps = 128;               // max motion blur sub-samples per frame (<=1px spacing to 128px)
constexpr int kRapidSwitchThreshold = 5;        // switches/sec threshold to suppress switch pop
constexpr ULONGLONG kFadeMs = 135;              // shape cross-fade duration
constexpr ULONGLONG kAppearMs = 175;            // appear fade-in duration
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
constexpr DWORD kIdleLongWaitMs = 250;           // the same after a couple of seconds of stillness (fewer wake-ups)
constexpr ULONGLONG kIdleLongAfterMs = 2000;
constexpr DWORD kInactiveWaitMs = 100;           // overlay inactive (pointer hidden, cooldown): wake-event timeout
constexpr DWORD kPausedWaitMs = 250;             // paused for a fullscreen app: wake-event timeout
constexpr double kInactiveMinPeriodSec = 0.016;  // never spin faster than ~60 Hz while inactive

// Fun extras
constexpr ULONGLONG kNapBreatheMs = 6000;        // it breathes this long, then settles into the sleepy tilt
constexpr float kNapTilt = 0.20f;                // sleepy tilt (radians)
constexpr DWORD kNapTickMs = 33;                 // render tick while only the breathing / nap settle runs
constexpr int kMaxSparkles = 64;

// Hide the real pointer from screen capture
constexpr ULONGLONG kBlankDelayMs = 600;         // initial wait before swapping system pointers
constexpr ULONGLONG kBlankQuickDelayMs = 200;    // shorter wait once pictures are already cached
constexpr ULONGLONG kBlankRestoreCooldownMs = 2000;
constexpr ULONGLONG kBlankQuickCooldownMs = 800;
constexpr ULONGLONG kBlankRetryMs = 30000;       // after a failed attempt, leave the pointers alone this long

// Idle antics
constexpr int kActCount = 17;
constexpr ULONGLONG kAnticsMaxMs = 120000;       // plays this long, then settles down until the mouse is used again
enum { AP_HOME = 0, AP_PLAY, AP_RETURN, AP_SETTLE };

#define OVERLAY_CLASS L"AnimatedDynamicCursorOverlay"
#define BAND_CLASS L"AnimatedDynamicCursorBand"
#define INPUT_CLASS L"AnimatedDynamicCursorInput"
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
// Quintic smootherstep (C2 continuous: zero velocity and zero acceleration snap at both ends).
static inline float Smooth01(float t) {
    t = ClampF(t, 0.0f, 1.0f);
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}
static inline float EaseOutBackSoft(float t, float c1 = 1.9f) {
    t = ClampF(t, 0.0f, 1.0f);
    const float c3 = c1 + 1.0f;
    const float v = t - 1.0f;
    return 1.0f + c3 * v * v * v + c1 * v * v;
}
static inline float EaseOutCubic(float t) {
    t = ClampF(t, 0.0f, 1.0f);
    const float v = 1.0f - t;
    return 1.0f - v * v * v;
}
// Sub-stepped second-order damped spring for organic inertia, anticipation, and smooth settling.
// NaN/Inf safe: sanitizes corrupted states cleanly to the target.
static inline void SpringStep(float& x, float& v, float target, float w, float z, float dt,
                              float maxV = 1e6f) {
    if (!std::isfinite(target)) target = 0.0f;
    if (!std::isfinite(x) || !std::isfinite(v)) {
        x = target;
        v = 0.0f;
        return;
    }
    if (!std::isfinite(dt) || dt <= 0.0f || !std::isfinite(w) || w <= 0.0f || !std::isfinite(z)) return;
    const int n = ClampI((int)ceilf(dt / 0.004f), 1, 25);
    const float h = dt / (float)n;
    const float k = w * w;
    const float c = 2.0f * z * w;
    for (int i = 0; i < n; ++i) {
        v = ClampF(v + ((target - x) * k - v * c) * h, -maxV, maxV);
        x += v * h;
    }
    if (!std::isfinite(x) || !std::isfinite(v)) {
        x = target;
        v = 0.0f;
    }
}
static inline void SpringStep2(Vec2& p, Vec2& v, Vec2 target, float w, float z, float dt) {
    SpringStep(p.x, v.x, target.x, w, z, dt);
    SpringStep(p.y, v.y, target.y, w, z, dt);
}
// Cute breathing curve: rounded gentle inhale, softer lingering exhale (never linear or mechanical).
static inline float BreathWave(float phase) {
    const float s = 0.5f + 0.5f * sinf(phase);
    return (powf(s, 1.35f) - 0.44f) * 1.95f;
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
    float b = 0.0f;
    float g = 0.0f;
    float r = 0.0f;
    float a = 0.0f;
};

static const float* SrgbToLinLut() {
    static const auto lut = []() {
        std::array<float, 256> t = {};
        for (int i = 0; i < 256; ++i) {
            const float x = (float)i / 255.0f;
            t[i] = (x <= 0.04045f) ? (x / 12.92f) : powf((x + 0.055f) / 1.055f, 2.4f);
        }
        return t;
    }();
    return lut.data();
}

static inline float LinToSrgbFast(float x) {
    static const auto lut = []() {
        std::array<float, 4097> t = {};
        for (int i = 0; i <= 4096; ++i) {
            const float c = (float)i / 4096.0f;
            t[i] = (c <= 0.0031308f) ? (12.92f * c) : (1.055f * powf(c, 1.0f / 2.4f) - 0.055f);
        }
        return t;
    }();
    if (x <= 0.0f) return 0.0f;
    if (x <= 0.0031308f) return 12.92f * x;
    if (x >= 1.0f) return 1.0f;
    const float f = x * 4096.0f;
    const int i = (int)f;
    const float t = f - (float)i;
    return lut[i] + (lut[i + 1] - lut[i]) * t;
}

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
    bool idleNap = false;
    bool dizzySpin = false;
    bool heavyDrag = false;
    bool holdToCharge = false;
    bool floatingShadow = false;
    bool sparklePop = false;        // sparkles on left / right clicks
    bool sparkleElsewhere = false;  // sparkles for everything else (dizzy spin end, idle antics)
    int pointerHiding = 0;  // 0 automatic, 1 Magnification API only, 2 always swap the system pointers
    bool idleAntics = false;
    float anticsDist = 70.0f;
    ULONGLONG afkDelayMs = 4000;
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
    s.idleNap = Wh_GetIntSetting(L"idleNap") != 0;
    s.dizzySpin = Wh_GetIntSetting(L"dizzySpin") != 0;
    s.heavyDrag = Wh_GetIntSetting(L"heavyDrag") != 0;
    s.holdToCharge = Wh_GetIntSetting(L"holdToCharge") != 0;
    s.floatingShadow = Wh_GetIntSetting(L"floatingShadow") != 0;
    s.sparklePop = Wh_GetIntSetting(L"sparklePop") != 0;
    s.sparkleElsewhere = Wh_GetIntSetting(L"sparkleElsewhere") != 0;
    PCWSTR mode = Wh_GetStringSetting(L"pointerHiding");
    s.pointerHiding = !wcscmp(mode, L"swap") ? 2 : (!wcscmp(mode, L"magnification") ? 1 : 0);
    Wh_FreeStringSetting(mode);
    s.idleAntics = Wh_GetIntSetting(L"idleAntics") != 0;
    s.anticsDist = (float)ReadInt(L"anticsDistance", 30, 160);
    s.afkDelayMs = (ULONGLONG)ReadInt(L"afkDelay", 1, 600) * 1000;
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
static std::atomic<bool> g_displayDirty{false};
static std::atomic<bool> g_themeDirty{false};
static std::atomic<bool> g_spiSetCursors{false};

static HANDLE g_wakeEvent = nullptr;              // auto-reset, wakes the render loop from idle sleep
static std::atomic<bool> g_renderIdle{false};

// Called from the input thread. Cheap no-op unless the render loop is actually sleeping.
static inline void WakeRender() {
    if (g_renderIdle.load(std::memory_order_relaxed) && g_wakeEvent) SetEvent(g_wakeEvent);
}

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
                        if (flags & RI_MOUSE_LEFT_BUTTON_DOWN)   PushEvent(EV_BTN_DOWN, 0, 0);
                        if (flags & RI_MOUSE_LEFT_BUTTON_UP)     PushEvent(EV_BTN_UP, 0, 0);
                        if (flags & RI_MOUSE_RIGHT_BUTTON_DOWN)  PushEvent(EV_BTN_DOWN, 1, 0);
                        if (flags & RI_MOUSE_RIGHT_BUTTON_UP)    PushEvent(EV_BTN_UP, 1, 0);
                        if (flags & RI_MOUSE_MIDDLE_BUTTON_DOWN) PushEvent(EV_BTN_DOWN, 2, 0);
                        if (flags & RI_MOUSE_MIDDLE_BUTTON_UP)   PushEvent(EV_BTN_UP, 2, 0);
                        if (flags & (RI_MOUSE_BUTTON_4_DOWN | RI_MOUSE_BUTTON_5_DOWN)) {
                            PushEvent(EV_BTN_DOWN, 3, 0);
                        }
                        if (flags & (RI_MOUSE_BUTTON_4_UP | RI_MOUSE_BUTTON_5_UP)) {
                            PushEvent(EV_BTN_UP, 3, 0);
                        }
                        if (flags & RI_MOUSE_WHEEL) {
                            const int16_t d = (int16_t)ri->data.mouse.usButtonData;
                            if (d != 0) PushEvent(EV_WHEEL, 0, d);
                        }
                        if (flags & RI_MOUSE_HWHEEL) {
                            const int16_t d = (int16_t)ri->data.mouse.usButtonData;
                            if (d != 0) PushEvent(EV_HWHEEL, 0, d);
                        }
                    }
                }
            }
            return 0;
        }
        case WM_POWERBROADCAST:  // raw input registrations can be lost across suspend and across a session lock
            if (wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMESUSPEND) RegisterRawMouseInput(hwnd);
            return TRUE;
        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_UNLOCK || wParam == WTS_CONSOLE_CONNECT) RegisterRawMouseInput(hwnd);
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
    float tailx = 0.0f, taily = 16.0f; // exact tail end pixel relative to hotspot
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
static bool BuildCursorImageAt(HCURSOR cur, CursorImage& img, bool quick) {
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

    // Locate the actual tip of the tail (centroid of visible pixels farthest along the body axis).
    Vec2 tailAxis = {img.comx, img.comy};
    float taLen = Len(tailAxis);
    if (taLen < 1.0f) {
        tailAxis = {0.0f, 1.0f};
    } else {
        tailAxis = tailAxis * (1.0f / taLen);
    }
    float maxProj = -1e9f;
    for (int y = 0; y < img.h; ++y) {
        for (int x = 0; x < img.w; ++x) {
            if ((f0r[(size_t)y * img.w + x] >> 24) > 64) {
                const float proj = ((float)x - img.hx) * tailAxis.x + ((float)y - img.hy) * tailAxis.y;
                if (proj > maxProj) maxProj = proj;
            }
        }
    }
    if (maxProj > 1.0f) {
        const float band = ClampF(img.radius * 0.08f, 2.5f, 6.0f);
        double tsA = 0.0, tsx = 0.0, tsy = 0.0;
        for (int y = 0; y < img.h; ++y) {
            for (int x = 0; x < img.w; ++x) {
                const uint32_t a = f0r[(size_t)y * img.w + x] >> 24;
                if (a > 64) {
                    const float dx = (float)x - img.hx;
                    const float dy = (float)y - img.hy;
                    const float proj = dx * tailAxis.x + dy * tailAxis.y;
                    if (proj >= maxProj - band) {
                        tsA += a;
                        tsx += (double)a * dx;
                        tsy += (double)a * dy;
                    }
                }
            }
        }
        if (tsA > 0.0) {
            img.tailx = (float)(tsx / tsA);
            img.taily = (float)(tsy / tsA);
        } else {
            img.tailx = tailAxis.x * maxProj;
            img.taily = tailAxis.y * maxProj;
        }
    } else {
        img.tailx = img.comx * 1.4f;
        img.taily = (img.comy != 0.0f ? img.comy * 1.4f : 12.0f);
    }
    return true;
}

// ---- DPI awareness & pointer size -------------------------------------------------------------------------------
// Keep the tool process in Per-Monitor DPI Aware V2 so coordinates, monitor rects, UpdateLayeredWindow, and
// SM_CXCURSOR match explorer.exe's band window and Windows' own scaling on every monitor.

static void SetCurrentThreadPerMonitorDpiAware() {
    using SetThreadDpiCtx_t = DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    auto fn = user32 ? (SetThreadDpiCtx_t)GetProcAddress(user32, "SetThreadDpiAwarenessContext") : nullptr;
    if (!fn) return;
#ifdef DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
    if (fn(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) return;
#endif
    fn((DPI_AWARENESS_CONTEXT)-4);
}

static void EnablePerMonitorDpiAwareness() {
    using SetProcDpiCtx_t = BOOL(WINAPI*)(DPI_AWARENESS_CONTEXT);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    auto fn = user32 ? (SetProcDpiCtx_t)GetProcAddress(user32, "SetProcessDpiAwarenessContext") : nullptr;
    if (fn) {
#ifdef DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
        if (fn(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) return;
#endif
        if (fn((DPI_AWARENESS_CONTEXT)-4)) return;
    }
    SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE);
}

static UINT MonitorDpiAt(int x, int y) {
    POINT pt = {x, y};
    UINT dpi = 96, dpiY = 96;
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!mon || FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dpiY)) || dpi == 0) {
        dpi = 96;
    }
    return dpi;
}

static UINT MonitorDpiAtCursor() {
    POINT pt = {0, 0};
    GetCursorPos(&pt);
    return MonitorDpiAt(pt.x, pt.y);
}

// Settings > Accessibility > Mouse pointer and touch can make the pointer bigger (registry CursorBaseSize: 32 px at size 1, 16 px
// more per step, up to 256 px). The handles Windows hands out for the standard pointers can stay at the smallest size (or the
// previous monitor's size), so a picture taken from them would look too small or too big. The standard pointers are therefore
// loaded again at the real size for the current monitor DPI, from the user's own cursor scheme where it names a file.
// (Pointers that apps draw themselves are used as they are.)

static int PointerBaseSize() {
    DWORD size = 0, len = sizeof(size);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", L"CursorBaseSize", RRF_RT_REG_DWORD, nullptr, &size, &len) ==
            ERROR_SUCCESS && size >= 32 && size <= 256)
        return (int)size;
    return 32;
}

// The size in pixels Windows draws the standard pointers at for `dpi` and `baseSize`. Windows scales the pointer in
// steps with the monitor's scaling (x1 at 100-125%, x1.5 at 150-175%, x2 at 200-250%, x3 at 300%): SM_CXCURSOR for
// that DPI is the size-1 pointer.
static int PointerPxForDpi(UINT dpi, int baseSize) {
    if (dpi == 0) dpi = 96;
    if (baseSize < 32) baseSize = 32;
    int sm = GetSystemMetricsForDpi(SM_CXCURSOR, dpi);
    if (sm <= 0) sm = MulDiv(32, (int)dpi, 96);
    return ClampI(MulDiv(baseSize, sm, 32), 16, 512);
}

static const struct { UINT id; const wchar_t* name; } kStdCursors[] = {
    {32512, L"Arrow"},    {32513, L"IBeam"},    {32514, L"Wait"},     {32515, L"Crosshair"}, {32516, L"UpArrow"},
    {32642, L"SizeNWSE"}, {32643, L"SizeNESW"}, {32644, L"SizeWE"},   {32645, L"SizeNS"},    {32646, L"SizeAll"},
    {32648, L"No"},       {32649, L"Hand"},     {32650, L"AppStarting"}, {32651, L"Help"},   {32671, L"Pin"},
    {32672, L"Person"}};

struct SizedCursor {
    HCURSOR src = nullptr;
    int size = 0;
    HCURSOR sized = nullptr;
};
static std::vector<SizedCursor> g_sizedCursors;  // render thread only

static void ClearSizedCursors() {
    for (auto& e : g_sizedCursors) {
        if (e.sized) DestroyCursor(e.sized);
    }
    g_sizedCursors.clear();
}

static int CursorWidth(HCURSOR cur) {
    ICONINFO ii = {};
    if (!GetIconInfo(cur, &ii)) return 0;
    BITMAP bm = {};
    int w = 0;
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm)) w = bm.bmWidth;
    else if (ii.hbmMask && GetObjectW(ii.hbmMask, sizeof(bm), &bm)) w = bm.bmWidth;
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return w;
}

static HCURSOR LoadStandardPointer(UINT id, const wchar_t* regName, int size, bool fileOnly = false) {
    WCHAR raw[MAX_PATH], path[MAX_PATH];
    DWORD len = sizeof(raw);
    HANDLE loaded = nullptr;
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", regName,
                     RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND, nullptr, raw, &len) ==
            ERROR_SUCCESS &&
        raw[0]) {
        const DWORD n = ExpandEnvironmentStringsW(raw, path, MAX_PATH);
        if (n > 0 && n <= MAX_PATH) loaded = LoadImageW(nullptr, path, IMAGE_CURSOR, size, size, LR_LOADFROMFILE);
    }
    if (!loaded && !fileOnly) loaded = LoadImageW(nullptr, MAKEINTRESOURCEW(id), IMAGE_CURSOR, size, size, 0);
    return (HCURSOR)loaded;
}

// The standard pointer `h` at the exact requested pixel size `want` (both scaling up and scaling down), or nullptr if
// it is not a standard pointer, already matches `want`, or cannot be loaded (then the handle itself is used).
// Keyed by `(src, want)` so crossing mixed-DPI monitors never destroys/reloads cached handles.
static HCURSOR StandardPointerAtSize(HCURSOR h, int curW, int want, bool fileOnly = false) {
    for (const auto& c : kStdCursors) {
        if (LoadCursorW(nullptr, MAKEINTRESOURCEW(c.id)) != h) continue;
        if (!fileOnly && abs(want - curW) <= 1) return nullptr;
        for (auto& e : g_sizedCursors) {
            if (e.src != h || e.size != want) continue;
            if (!e.sized) e.sized = LoadStandardPointer(c.id, c.name, want, fileOnly);
            return e.sized;
        }
        HCURSOR loaded = LoadStandardPointer(c.id, c.name, want, fileOnly);
        if (!loaded) return nullptr;
        SizedCursor made;
        made.src = h;
        made.size = want;
        made.sized = loaded;
        g_sizedCursors.push_back(made);
        return made.sized;
    }
    return nullptr;
}

static bool BuildCursorImage(HCURSOR cur, CursorImage& img, bool quick = false, int targetPx = 0,
                             bool fileOnly = false) {
    if (targetPx <= 0) targetPx = PointerPxForDpi(MonitorDpiAtCursor(), PointerBaseSize());
    const int curW = CursorWidth(cur);
    if (fileOnly) {
        HCURSOR sized = StandardPointerAtSize(cur, curW, targetPx, true);
        return sized ? BuildCursorImageAt(sized, img, quick) : false;
    }
    if (curW > 0) {
        if (HCURSOR sized = StandardPointerAtSize(cur, curW, targetPx, false)) {
            if (BuildCursorImageAt(sized, img, quick)) return true;
        }
    }
    return BuildCursorImageAt(cur, img, quick);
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
// Magnification API (loaded on demand, and reloadable after a failure)
// ---------------------------------------------------------------------------

// True while the system pointers are swapped for the invisible one (read by the crash filter).
static std::atomic<bool> g_blankActive{false};

static void ReloadCursors() { SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0); }

// The Windows build number (22621, 26100, ...), 0 if unknown.
static DWORD g_osBuild = 0;
static DWORD OsBuildNumber() {
    using RtlGetVersion_t = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto fn = ntdll ? (RtlGetVersion_t)GetProcAddress(ntdll, "RtlGetVersion") : nullptr;
    RTL_OSVERSIONINFOW vi = {};
    vi.dwOSVersionInfoSize = sizeof(vi);
    return (fn && fn(&vi) == 0) ? vi.dwBuildNumber : 0;
}
// From this build on the Magnification API stops hiding the real pointer (while still reporting success), so a second,
// native pointer shows next to the animated one. See windhawk-mods issue #9054.
constexpr DWORD kMagnificationBrokenBuild = 26300;

// The same fact kept in the mod's storage: if the process is ended while the pointers are swapped, whoever
// notices (the explorer.exe side, or the next start of the mod) knows to put them back, and otherwise leaves the
// user's cursor scheme alone. Per user, as the storage is shared by everyone signed in on the machine.
static WCHAR g_hiddenKey[256] = L"cursorsHidden";

static void BuildHiddenKey() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return;
    alignas(TOKEN_USER) BYTE buf[SECURITY_MAX_SID_SIZE + sizeof(TOKEN_USER)];
    DWORD len;
    LPWSTR sid;
    if (GetTokenInformation(token, TokenUser, buf, sizeof(buf), &len) &&
        ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &sid)) {
        swprintf_s(g_hiddenKey, L"cursorsHidden_%s", sid);
        LocalFree(sid);
    }
    CloseHandle(token);
}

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
        case WM_DPICHANGED:
            g_displayDirty.store(true);
            break;
        case WM_SETTINGCHANGE:
            g_displayDirty.store(true);
            if (wParam == SPI_SETCURSORS) {
                g_themeDirty.store(true);
                g_spiSetCursors.store(true);
            }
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

// One flat piece of a creature (bird, butterfly), in canvas pixels.
struct CrPart {
    int type = 0;  // 0 ellipse, 1 capsule (half-length a, radius b), 2 triangle (x[], y[])
    float cx = 0.0f, cy = 0.0f, rot = 0.0f, a = 1.0f, b = 1.0f;
    float x[3] = {0.0f, 0.0f, 0.0f}, y[3] = {0.0f, 0.0f, 0.0f};
    uint8_t r = 255, g = 255, bl = 255;
};
enum { CR_NONE = 0, CR_ARRIVE, CR_HOVER, CR_COME, CR_FLEE, CR_LEAVE };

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

    CursorImagePtr GetCursorImage(HCURSOR cur, ULONGLONG now, int targetPx);
    CursorImagePtr BuildImage(HCURSOR cur, int targetPx, bool fileOnly = false);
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
                     Vec2 blurVec, float blurDTheta, float blurCurvAng, bool blurActive);
    void BlendFade(const CursorImage& old, const std::vector<uint32_t>& src, const Mat2& A, Vec2 offset,
                   float t);
    void ApplyFloatingShadow();
    bool PresentOverlay(int ix, int iy, BYTE alpha);
    void FlushEvents();
    float Rand01();
    void SpawnSparkles(Vec2 origin, int count, float speed, bool ring, Vec2 dir = Vec2(), float spread = 0.0f);
    struct Sparkle;
    Sparkle* NewParticle();
    void EmitParticle(Vec2 p, Vec2 v, int shape, float size, float life, uint8_t r, uint8_t g, uint8_t b, float spin,
                      float grav, float dragK, float sway, bool instant = false);
    // creatures (a bird or a butterfly that the cursor chases, or that wakes it up)
    void CrSpawn(int kind, int mode, Vec2 start, Vec2 home, Vec2 anchor, float rc);
    void CrFlee();
    Vec2 CrTrail(float delay) const;
    void CrLeave();
    void UpdateCreature(float dt, Vec2 cursorW);
    void DrawCreature(int vix, int viy);
    void FillPart(const CrPart& p, float alpha);
    Vec2 ClampWorld(Vec2 anchor, Vec2 w) const;
    void UpdateBlank(ULONGLONG nowMs);
    void ApplyBlank(ULONGLONG nowMs);
    void RestoreCursors();
    struct AnticOut {
        Vec2 tgt = {0.0f, 0.0f};  // where the cursor wants to be, relative to the real pointer (pixels)
        float rot = 0.0f, scl = 1.0f, str = 0.0f;
        float stiff = 1.0f;       // how eagerly it follows (1 = floaty)
        float rotStiff = 0.0f;    // how eagerly the rotation follows (0 = the default)
        float wag = 0.0f;         // tail wag amplitude (0..1): only the tail end sways, the tip and head stay put
        float wagHz = 5.0f;       // how fast the tail wags
        float jolt = 0.0f;        // quick direct rotation of the whole pointer (a rumble, a daze), not smoothed
        float faceMove = 0.0f;    // 0..1: how strongly the pointer tip aligns along its movement direction
        bool wrapRot = false;     // shortest-arc wrapping toward o.rot
    };
    void StartAct();
    void EvalAct(AnticOut& o, Vec2 virt, float R);
    void Pop(float dip, float vel);
    void Squash(Vec2 axis, float amt);
    Vec2 ClampAntic(int ix, int iy, Vec2 off) const;
    bool UpdateSparkles(float dt);
    void DrawSparkles(int ix, int iy);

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
    std::vector<AccumPx> m_linSrcBuf;  // tight bbox premultiplied linear-light source with 1px zero border
    float m_prevBlurAng = 0.0f;
    float m_blurTurnRate = 0.0f;
    bool m_prevBlurAngValid = false;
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

    LARGE_INTEGER m_freq = {};
    double m_lastT = 0.0;
    double m_deadline = 0.0;
    HANDLE m_timer = nullptr;

    std::vector<RECT> m_monitors;
    ULONGLONG m_tMon = 0, m_tSys = 0, m_tEnv = 0, m_tTop = 0, m_tOcc = 0, m_tDpi = 0, m_tMonDpi = 0;
    UINT m_lastDpi = 96;
    float m_dpiScale = 1.0f;
    int m_basePointerSize = 32;
    int m_lastPointerPx = 0;
    int m_lastStablePx = 0;
    bool m_paused = false;
    bool m_occluded = false;
    HWND m_lastBlocker = nullptr;

    HCURSOR m_hArrow = nullptr, m_hIbeam = nullptr, m_hSizeNS = nullptr, m_hSizeWE = nullptr,
            m_hSizeNWSE = nullptr, m_hSizeNESW = nullptr, m_hSizeAll = nullptr,
            m_hHand = nullptr, m_hWait = nullptr, m_hAppStarting = nullptr,
            m_hCross = nullptr, m_hNo = nullptr, m_hHelp = nullptr,
            m_hUpArrow = nullptr, m_hPin = nullptr, m_hPerson = nullptr;

    struct CacheKey {
        HCURSOR h = nullptr;
        int px = 0;
        bool operator==(const CacheKey& o) const { return h == o.h && px == o.px; }
    };
    struct CacheKeyHash {
        size_t operator()(const CacheKey& k) const {
            size_t x = (size_t)(uintptr_t)k.h;
            x ^= (size_t)(uint32_t)k.px + 0x9e3779b97f4a7c15ULL + (x << 6) + (x >> 2);
            return x;
        }
    };
    std::unordered_map<CacheKey, CacheEntry, CacheKeyHash> m_cache;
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

    float m_specStretch = 0.0f, m_specStretchV = 0.0f;
    float m_holdBlend = 0.0f, m_holdBlendV = 0.0f;
    float m_waitPhase = 0.0f;
    float m_shakeAmp = 0.0f, m_shakePhase = 0.0f;
    float m_appearSign = 1.0f;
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
    float m_press = 0.0f, m_pressV = 0.0f;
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

    // --- fun extras ---
    DWORD m_idleTimeoutMs = kIdleWaitMs;
    ULONGLONG m_lastActivityMs = 0;
    float m_breathAmp = 0.0f, m_breathAmpV = 0.0f, m_breathPhase = 0.0f;
    float m_napBlend = 0.0f, m_napBlendV = 0.0f;
    bool m_napEngaged = false;
    float m_napWakeSign = 1.0f;
    float m_dizzyA = 0.0f, m_dizzyW = 0.0f, m_dizzyPhase = 0.0f, m_dizzyDir = 1.0f;
    bool m_dizzyOn = false;
    float m_circAcc = 0.0f;
    Vec2 m_cCenter, m_cRelPrev;
    bool m_cInit = false, m_cRelValid = false;
    ULONGLONG m_lastCircleMs = 0;
    float m_dragBlend = 0.0f, m_dragBlendV = 0.0f;
    float m_dragLean = 0.0f, m_dragLeanV = 0.0f, m_dragPeak = 0.0f;
    bool m_dragActive = false;
    Vec2 m_dragDir = {1.0f, 0.0f};
    struct Sparkle {
        float x = 0.0f, y = 0.0f, vx = 0.0f, vy = 0.0f;  // screen coordinates, so sparkles stay put while the cursor moves on
        float life = 0.0f, maxLife = 1.0f;
        float size = 2.0f;   // radius (dot, star, ring) or half-length (dash)
        float thick = 1.1f;  // dash half-width
        float rot = 0.0f, spin = 0.0f;
        float grav = 220.0f, dragK = 2.0f;  // px/s^2 (negative floats up) and drag per second
        float sway = 0.0f, phase = 0.0f;    // sideways drift (px/s)
        uint8_t shape = 0;   // 0 dot, 1 rounded star, 2 dash, 3 ring, 4 heart, 5 letter Z
        uint8_t r = 255, g = 255, b = 255;
        uint8_t instant = 0; // 1 = starts visible on frame 0 (tail trails stay glued to the tail)
    };
    Sparkle m_spark[kMaxSparkles];
    bool m_hadSparkles = false;
    uint32_t m_rng = 0x9E3779B9u;

    // --- idle antics ---
    int m_apPhase = AP_HOME;
    Vec2 m_aOff = {0.0f, 0.0f}, m_aVel = {0.0f, 0.0f};  // where the cursor is relative to the real pointer, and how fast it moves
    float m_aRot = 0.0f, m_aRotV = 0.0f, m_aScl = 1.0f, m_aSclV = 0.0f;
    float m_aStr = 0.0f, m_aStrV = 0.0f;
    Vec2 m_aDir = {1.0f, 0.0f};
    float m_aMotionStr = 0.0f, m_aMotionStrV = 0.0f, m_aTime = 0.0f;
    float m_aOmegaCur = 5.5f, m_aZetaCur = 0.70f, m_aRotWCur = 12.0f;
    int m_actId = -1;
    float m_actT = 0.0f, m_actDur = 1.0f, m_actSgn = 1.0f, m_actAng = 0.0f;
    uint32_t m_actFired = 0;
    Vec2 m_actP0 = {1.0f, 0.0f}, m_actP1 = {-1.0f, 0.0f};
    int m_bag[kActCount] = {};
    int m_bagPos = kActCount;
    bool m_retSnap = false;
    float m_retDist = 0.0f;
    Vec2 m_retDir = {1.0f, 0.0f};

    // tail wag and movement-aligned heading
    float m_aWagAmp = 0.0f, m_aWagAmpV = 0.0f, m_aWagPhase = 0.0f;
    float m_tailAmp = 0.0f, m_tailPhase = 0.0f, m_tailLen = 24.0f;  // read by the rasterizer
    Vec2 m_tailDir = {0.5f, 0.85f};
    Vec2 m_aMoveVel = {0.0f, 0.0f};
    float m_aMoveAng = 0.0f;
    bool m_aMoveAngValid = false;
    float m_leverAngle = -2.0f;  // from the pointer's body towards its tip (for pointing the tip forward)

    // --- hold to charge ---
    bool m_chargePressed = false;
    bool m_chargeCancelled = false;
    Vec2 m_chargeAnchor = {0.0f, 0.0f};
    float m_chargeHeld = 0.0f;
    float m_charge = 0.0f, m_chargeV = 0.0f;
    float m_chargePhase = 0.0f;

    // --- floating shadow ---
    float m_shLift = 0.0f, m_shLiftV = 0.0f;
    Vec2 m_shLag = {0.0f, 0.0f}, m_shLagV = {0.0f, 0.0f};
    Vec2 m_shOff = {2.5f, 4.0f};
    float m_shSigma = 2.4f;
    float m_shAlpha = 0.34f;
    bool m_shWasOn = false;
    std::vector<float> m_shSrc, m_shTmp, m_shDst;
    float m_shKern[17] = {};
    float m_shKernSig = -1.0f;
    int m_shKernRad = 0;

    // --- creature ---
    bool m_crOn = false;
    int m_crKind = 0, m_crMode = CR_NONE, m_crVar = 0;  // kind: 0 bird, 1 butterfly
    float m_crT = 0.0f, m_crHeading = 0.0f, m_crSpeed = 0.0f, m_crAlpha = 0.0f, m_crScale = 1.0f, m_crPhase = 0.0f;
    float m_crFace = 1.0f, m_crFaceS = 1.0f, m_crFaceSV = 0.0f;
    float m_crTilt = 0.0f, m_crTiltV = 0.0f, m_crAlert = 0.0f, m_crAlertPop = 0.0f, m_crAlertPopV = 0.0f;
    float m_crBlinkT = 2.4f, m_crBlink = 0.0f;
    float m_crRc = 90.0f;
    Vec2 m_crW = {0.0f, 0.0f}, m_crV = {0.0f, 0.0f}, m_crHome = {0.0f, 0.0f}, m_crAnchor = {0.0f, 0.0f};
    Vec2 m_crTr[128];       // where the creature has been (for a chaser to follow)
    float m_crTrT[128] = {};
    int m_crTrHead = 0;
    float m_crClock = 0.0f;
    int m_crStyle = 0;                                   // flight style: 0 darter, 1 swooper, 2 flutterer, 3 looper
    float m_crSeed = 0.0f, m_crNextDart = 0.0f, m_crDartOff = 0.0f, m_crBurst = 0.0f, m_crLoopT = 0.0f, m_crLoopDir = 1.0f;
    bool m_crDartFlag = false;                           // set when it darts, so the chaser can react
    float m_crEdgeHead = 0.0f, m_crEdgeT = 0.0f, m_crEdgeCool = 0.0f;  // the one fixed turn it makes at the edge of its area
    float m_fxT[4] = {0.0f, 0.0f, 0.0f, 0.0f};           // timers for the chase's extra effects
    uint8_t m_fxTail = 0;  // bitmask emitted after computing the exact frame tailWorld (1 sputter, 2 exhaust, 4 pounce, 8 streak)
    int m_extraHalf = 0;
    ULONGLONG m_extraStamp = 0;

    // --- hiding the real pointer from screen capture ---
    bool m_blankActive = false;                 // the system pointers are swapped for the invisible one
    bool m_blankEverSwapped = false;
    ULONGLONG m_blankSuppressUntil = 0;
    ULONGLONG m_lastRestoreMs = 0;              // never swap again within a moment of restoring (no churn, whatever the cause)
    std::unordered_set<HCURSOR> m_blanked;      // handles whose pictures were saved first; never re-read while swapped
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
    {
        LARGE_INTEGER seed = {};
        QueryPerformanceCounter(&seed);
        const uint32_t s = (uint32_t)(seed.QuadPart ^ (seed.QuadPart >> 32) ^ GetTickCount64());
        m_rng = s ? s : 0x9E3779B9u;
    }

    m_hinst = (HINSTANCE)&__ImageBase;

    RefreshSysCursors();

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

    m_timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!m_timer) m_timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);

    const bool magLoaded = m_mag.Load();
    if (!magLoaded) {
        m_needMagReload = true;
        m_cooldownUntilMs = GetTickCount64() + 2000;
        Wh_Log(L"Magnification API unavailable at startup; will retry automatically.");
    }

    Wh_Log(L"Overlay ready (band window: %d, Magnification: %d)", m_band ? 1 : 0, magLoaded ? 1 : 0);

    RefreshMonitors();
    m_basePointerSize = PointerBaseSize();
    {
        POINT initPt = {0, 0};
        GetCursorPos(&initPt);
        m_lastDpi = MonitorDpiAt(initPt.x, initPt.y);
        m_dpiScale = ClampF((float)m_lastDpi / 96.0f, 0.5f, 4.0f);
        m_lastPointerPx = PointerPxForDpi(m_lastDpi, m_basePointerSize);
        m_lastStablePx = m_lastPointerPx;
    }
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
    m_hUpArrow = LoadCursorW(nullptr, IDC_UPARROW);
    m_hPin = LoadCursorW(nullptr, MAKEINTRESOURCEW(32671));
    m_hPerson = LoadCursorW(nullptr, MAKEINTRESOURCEW(32672));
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
                 h == m_hWait || h == m_hAppStarting || h == m_hCross || h == m_hNo ||
                 h == m_hHelp || h == m_hUpArrow || h == m_hPin || h == m_hPerson);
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
        if (!p) {
            QUERY_USER_NOTIFICATION_STATE state;
            if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
                (state == QUNS_RUNNING_D3D_FULL_SCREEN || state == QUNS_PRESENTATION_MODE)) {
                p = true;
            }
        }
    }
    m_paused = p;
}

void Engine::ClearCursorCache() {
    ClearSizedCursors();  // the user's pointer size, DPI or scheme may have changed
    RestoreCursors();  // the saved pictures are about to go: the real pointers must be readable again first
    m_cache.clear();
    m_byContent.clear();
    m_curHandle = nullptr;
    m_curImg.reset();
    m_curContentId = 0;
    m_stableInit = false;
    m_stableKey = 0;
    m_stableHandle = nullptr;
    m_lastStablePx = 0;
    m_histCount = 0;
    m_forceRaster = true;
}

void Engine::Periodic(ULONGLONG nowMs) {
    if (g_spiSetCursors.exchange(false) && m_blankActive) {
        // An external SPI_SETCURSORS (Settings / Mouse Properties) already restored the system pointers.
        // Drop our stale swap bookkeeping without a redundant reload so UpdateBlank re-swaps with fresh pictures.
        m_blankActive = false;
        g_blankActive.store(false);
        m_blanked.clear();
        m_lastRestoreMs = 0;
        Wh_SetIntValue(g_hiddenKey, 0);
        g_themeDirty.store(true);
    }
    if (g_themeDirty.exchange(false)) {
        RefreshSysCursors();
        m_basePointerSize = PointerBaseSize();
        ClearCursorCache();
        RefreshMonitors();
        m_tMon = nowMs;
    }
    if (nowMs - m_tDpi > 1000) {
        const int base = PointerBaseSize();
        if (base != m_basePointerSize) {
            m_basePointerSize = base;
            ClearCursorCache();
        }
        m_tDpi = nowMs;
    }
    UpdateBlank(nowMs);
    // The blur / cross-fade / shadow scratch buffers are hand-back candidates after a while at rest.
    if (!m_wasBlurred && !m_fadeImg && nowMs - m_lastMoveMs > 5000 &&
        (m_tempBuf.capacity() || m_accumBuf.capacity() || m_linSrcBuf.capacity() || m_fadeBuf.capacity())) {
        std::vector<uint32_t>().swap(m_tempBuf);
        std::vector<AccumPx>().swap(m_accumBuf);
        std::vector<AccumPx>().swap(m_linSrcBuf);
        std::vector<uint32_t>().swap(m_fadeBuf);
    }
    if ((!m_S.floatingShadow || nowMs - m_lastMoveMs > 5000) &&
        (m_shSrc.capacity() || m_shTmp.capacity() || m_shDst.capacity())) {
        std::vector<float>().swap(m_shSrc);
        std::vector<float>().swap(m_shTmp);
        std::vector<float>().swap(m_shDst);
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

    auto isProtected = [&](const CacheKey& k) {
        return k.h == keep || k.h == m_curHandle || k.h == m_stableHandle || IsSystemCursor(k.h);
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
CursorImagePtr Engine::BuildImage(HCURSOR cur, int targetPx, bool fileOnly) {
    CursorImage probe;
    if (!BuildCursorImage(cur, probe, true, targetPx, fileOnly)) return nullptr;
    if (CursorImagePtr sp = FindByContent(probe)) return sp;

    CursorImage full;
    if (!BuildCursorImage(cur, full, false, targetPx, fileOnly)) return nullptr;
    CursorImagePtr sp = std::make_shared<CursorImage>(std::move(full));
    m_byContent[sp->contentId] = sp;
    return sp;
}

CursorImagePtr Engine::GetCursorImage(HCURSOR cur, ULONGLONG now, int targetPx) {
    if (!cur) return nullptr;
    if (targetPx <= 0) targetPx = PointerPxForDpi(MonitorDpiAtCursor(), m_basePointerSize);
    const CacheKey key = {cur, targetPx};
    auto it = m_cache.find(key);
    if (it == m_cache.end()) {
        CursorImagePtr built;
        if (m_blankActive && m_blanked.count(cur)) {
            // Try loading from the scheme file first (unaffected by SetSystemCursor). Only restore if built-in.
            built = BuildImage(cur, targetPx, true);
            if (!built) {
                RestoreCursors();
                built = BuildImage(cur, targetPx, false);
            }
        } else {
            built = BuildImage(cur, targetPx, false);
        }
        CacheEntry e;
        e.builtTick = e.lastUse = e.retryTick = now;
        e.img = built;
        e.fails = e.img ? 0 : 1;
        it = m_cache.emplace(key, std::move(e)).first;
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
        if (now - e.builtTick > revalMs && !(m_blankActive && m_blanked.count(cur))) {
            e.builtTick = now;
            if (CursorImagePtr p = BuildImage(cur, targetPx, false)) e.img = std::move(p);
        }
    } else if (now - e.retryTick >= RetryDelayMs(e.fails)) {
        // A failed capture is usually transient (the app destroyed or is still creating the cursor):
        // retry quickly at first, then back off.
        e.retryTick = now;
        const bool swapped = m_blankActive && m_blanked.count(cur);
        if (CursorImagePtr p = BuildImage(cur, targetPx, swapped)) {
            e.img = std::move(p);
            e.builtTick = now;
            e.fails = 0;
        } else if (e.fails < 16) {
            ++e.fails;
        }
    }
    return e.img;
}

// ---- hiding the real pointer from screen capture -------------------------------------------------
// Screen capture tools draw the real pointer themselves, whether or not Magnification hides it on screen, so they
// show it on top of the overlay. While the overlay is up (and this is switched on), the standard system pointers are
// swapped for an invisible one: capture tools then draw nothing, and the overlay shows the picture saved before.
// Pointers that apps draw themselves are left alone (the Magnification API still hides those).

// Puts the user's own pointers back. Safe to call at any time.
void Engine::RestoreCursors() {
    if (!m_blankActive) return;
    ReloadCursors();
    m_blankActive = false;
    g_blankActive.store(false);
    m_blanked.clear();
    m_lastRestoreMs = GetTickCount64();
    Wh_SetIntValue(g_hiddenKey, 0);
}

void Engine::ApplyBlank(ULONGLONG nowMs) {
    // Capture standard pointers for every distinct monitor DPI so moving across monitors never needs to restore.
    std::vector<int> pxList;
    auto addPx = [&](int px) {
        if (px <= 0) return;
        for (int existing : pxList) {
            if (existing == px) return;
        }
        pxList.push_back(px);
    };
    addPx(m_lastPointerPx > 0 ? m_lastPointerPx : PointerPxForDpi(MonitorDpiAtCursor(), m_basePointerSize));
    for (const RECT& r : m_monitors) {
        const UINT d = MonitorDpiAt((r.left + r.right) / 2, (r.top + r.bottom) / 2);
        addPx(PointerPxForDpi(d, m_basePointerSize));
    }

    // The pictures first: once swapped, a pointer can't be read any more (the handle stays, its picture changes).
    // Iterate kStdCursors directly so the swap list never drifts from the pointer-size table.
    std::vector<std::pair<UINT, HCURSOR>> todo;
    for (const auto& c : kStdCursors) {
        HCURSOR h = LoadCursorW(nullptr, MAKEINTRESOURCEW(c.id));
        if (!h) continue;
        bool ok = false;
        for (int px : pxList) {
            CursorImagePtr img = GetCursorImage(h, nowMs, px);
            if (img && !img->blank && !img->frames.empty()) ok = true;
        }
        if (ok) todo.emplace_back(c.id, h);
    }
    if (todo.empty()) {
        m_blankSuppressUntil = nowMs + kBlankRetryMs;
        Wh_Log(L"No system pointer could be saved; leaving the pointers alone");
        return;
    }

    BYTE andMask[128], xorMask[128];
    memset(andMask, 0xFF, sizeof(andMask));
    memset(xorMask, 0, sizeof(xorMask));

    // Flag first, so that if this process is ended half-way the pointers are still put back.
    Wh_SetIntValue(g_hiddenKey, 1);
    m_blankActive = true;
    g_blankActive.store(true);
    for (const auto& t : todo) {
        HCURSOR c = CreateCursor(nullptr, 0, 0, 32, 32, andMask, xorMask);
        if (c && !SetSystemCursor(c, t.first)) DestroyCursor(c);  // on success the system owns it
    }

    // The pictures were saved under these handles; if Windows handed out different ones, the saved pictures
    // would not match what is on screen. Back out and do not try again for a while.
    for (const auto& t : todo) {
        if (LoadCursorW(nullptr, MAKEINTRESOURCEW(t.first)) != t.second) {
            Wh_Log(L"System pointer handle changed after swapping; giving up on hiding the real pointer");
            RestoreCursors();
            m_blankSuppressUntil = nowMs + 10 * kBlankRetryMs;
            return;
        }
    }
    for (const auto& t : todo) m_blanked.insert(t.second);
    m_blankEverSwapped = true;
}

// Swaps when the overlay has been up a moment (so brief flickers cause no churn), and puts the pointers back as
// soon as any condition no longer holds. Without the band window there is no watcher in explorer.exe to restore
// them if this process is ended, so it never swaps then.
void Engine::UpdateBlank(ULONGLONG nowMs) {
    const bool bandOk = m_band && m_target == m_band && m_bandWatched == m_band;
    const bool swapWanted = m_S.pointerHiding == 2 || (m_S.pointerHiding == 0 && g_osBuild >= kMagnificationBrokenBuild);
    const bool allowed = swapWanted && m_nativeHidden && bandOk;
    if (m_blankActive && !allowed) {
        RestoreCursors();
    } else if (!m_blankActive && allowed) {
        const bool quick = m_blankEverSwapped && !m_cache.empty();
        const ULONGLONG delayMs = quick ? kBlankQuickDelayMs : kBlankDelayMs;
        const ULONGLONG coolMs = quick ? kBlankQuickCooldownMs : kBlankRestoreCooldownMs;
        if (nowMs - m_hiddenAtMs >= delayMs && (m_lastRestoreMs == 0 || nowMs - m_lastRestoreMs >= coolMs) &&
            nowMs >= m_blankSuppressUntil) {
            ApplyBlank(nowMs);
        }
    }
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
    m_linSrcBuf.clear();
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
    if (!dst || m_canvasSize <= 0 || img.w <= 0 || img.h <= 0 || src.empty()) {
        outX0 = outY0 = 0;
        outX1 = outY1 = -1;
        return 0;
    }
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
    // the tail bend moves pixels sideways by at most m_tailAmp
    const bool tailOn = fabsf(m_tailAmp) > 0.02f && m_tailLen >= 1.0f;
    const float tailPad = tailOn ? fabsf(m_tailAmp) * Len({A.a, A.c}) + 2.0f : 0.0f;
    int x0 = ClampI((int)floorf(cx + minX - tailPad) - 1, 0, size - 1);
    int x1 = ClampI((int)ceilf(cx + 1.0f + maxX + tailPad) + 1, 0, size - 1);
    int y0 = ClampI((int)floorf(cy + minY - tailPad) - 1, 0, size - 1);
    int y1 = ClampI((int)ceilf(cy + 1.0f + maxY + tailPad) + 1, 0, size - 1);

    int tMinX = size, tMinY = size, tMaxX = -1, tMaxY = -1;
    size_t visiblePx = 0;
    const uint32_t* px = src.data();
    for (int y = y0; y <= y1; ++y) {
        const float dy = (float)(y - half) - offset.y;
        uint32_t* row = dst + (size_t)y * size;
        for (int x = x0; x <= x1; ++x) {
            const float dx = (float)(x - half) - offset.x;
            float sx = Ai.a * dx + Ai.b * dy;  // where this pixel comes from, relative to the hotspot
            float sy = Ai.c * dx + Ai.d * dy;
            if (tailOn) {
                // Tail wag: past the first quarter of the pointer's length the picture is shifted sideways by a
                // travelling wave that grows towards the end. The tip and the head do not move at all.
                const float along = sx * m_tailDir.x + sy * m_tailDir.y;
                const float g = (along - 0.25f * m_tailLen) / (0.75f * m_tailLen);
                if (g > 0.0f) {
                    const float gg = fminf(g, 1.4f);
                    const float perp = -sx * m_tailDir.y + sy * m_tailDir.x;
                    const float p2 = perp - m_tailAmp * gg * gg * sinf(m_tailPhase - 1.7f * gg);
                    sx = along * m_tailDir.x - p2 * m_tailDir.y;
                    sy = along * m_tailDir.y + p2 * m_tailDir.x;
                }
            }
            const float u = Hx + sx - 0.5f;
            const float v = Hy + sy - 0.5f;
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
                         Vec2 blurVec, float blurDTheta, float blurCurvAng, bool blurActive) {
    const float maxOff = ClampF(48.0f * m_dpiScale, 48.0f, 160.0f);
    offset.x = ClampF(offset.x, -maxOff, maxOff);
    offset.y = ClampF(offset.y, -maxOff, maxOff);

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
    const float linLen = Len(blurVec);
    const float maxDisp = linLen + fabsf(blurDTheta) * maxR;

    if (maxDisp < 0.75f) {
        memcpy(m_bits, m_tempBuf.data(), totalPx * 4);
        m_box[0] = bx0;
        m_box[1] = by0;
        m_box[2] = bx1;
        m_box[3] = by1;
        return baseVisible;
    }

    // Convert the tight cursor bounding box once into premultiplied linear light with a 1px zero border.
    // This keeps sampling L1-cache resident, eliminates muddy sRGB halos, and avoids inner-loop bounds checks.
    const int bw = bx1 - bx0 + 1;
    const int bh = by1 - by0 + 1;
    const int lw = bw + 2;
    const int lh = bh + 2;
    const size_t linTotal = (size_t)lw * (size_t)lh;
    if (m_linSrcBuf.size() < linTotal) m_linSrcBuf.resize(linTotal + 256);
    std::fill_n(m_linSrcBuf.data(), linTotal, AccumPx{});

    const float* srgbLut = SrgbToLinLut();
    const uint32_t* temp = m_tempBuf.data();
    for (int y = by0; y <= by1; ++y) {
        const uint32_t* srcRow = temp + (size_t)y * size;
        AccumPx* dstRow = m_linSrcBuf.data() + (size_t)(y - by0 + 1) * lw + 1;
        for (int x = bx0; x <= bx1; ++x) {
            const uint32_t px = srcRow[x];
            const uint32_t a = px >> 24;
            if (a == 0u) continue;
            const float af = (float)a * (1.0f / 255.0f);
            const float invA = 255.0f / (float)a;
            const uint32_t rb = MinU32(px & 255u, a);
            const uint32_t rg = MinU32((px >> 8) & 255u, a);
            const uint32_t rr = MinU32((px >> 16) & 255u, a);
            dstRow[x - bx0] = {
                srgbLut[ClampI((int)((float)rb * invA + 0.5f), 0, 255)] * af,
                srgbLut[ClampI((int)((float)rg * invA + 0.5f), 0, 255)] * af,
                srgbLut[ClampI((int)((float)rr * invA + 0.5f), 0, 255)] * af,
                af,
            };
        }
    }

    const int tapCount = ClampI((int)ceilf(maxDisp * 1.25f), 8, kMaxBlurTaps);

    struct BlurTap {
        float c, s;
        float bxT, byT;
        int tx0, ty0, tx1, ty1;
        float wk;
    };
    BlurTap taps[kMaxBlurTaps];

    const bool curved = linLen > 0.5f && fabsf(blurCurvAng) >= 0.02f;
    const Vec2 uDir = curved ? (blurVec * (1.0f / linLen)) : Vec2{1.0f, 0.0f};
    const Vec2 pDir = {-uDir.y, uDir.x};
    const float invCurv = curved ? (linLen / blurCurvAng) : 0.0f;

    const float duCorners[4] = {(float)bx0 - cx, (float)bx1 - cx, (float)bx0 - cx, (float)bx1 - cx};
    const float dvCorners[4] = {(float)by0 - cy, (float)by0 - cy, (float)by1 - cy, (float)by1 - cy};

    int ux0 = bx0, uy0 = by0, ux1 = bx1, uy1 = by1;
    float sumW = 0.0f;

    for (int k = 0; k < tapCount; ++k) {
        const float t = ((float)k + 0.5f) / (float)tapCount;
        const float ang = blurDTheta * t;
        const float c = cosf(ang);
        const float s = sinf(ang);
        float bxT, byT;
        if (curved) {
            // Exact circular-arc integral matching the cursor's smoothed heading turn rate.
            const float phi = blurCurvAng * t;
            const float along = sinf(phi) * invCurv;
            const float perp = -(1.0f - cosf(phi)) * invCurv;
            bxT = uDir.x * along + pDir.x * perp;
            byT = uDir.y * along + pDir.y * perp;
        } else {
            bxT = blurVec.x * t;
            byT = blurVec.y * t;
        }

        float fMinX = 1e9f, fMinY = 1e9f, fMaxX = -1e9f, fMaxY = -1e9f;
        for (int ci = 0; ci < 4; ++ci) {
            const float px = cx + c * duCorners[ci] + s * dvCorners[ci] - bxT;
            const float py = cy - s * duCorners[ci] + c * dvCorners[ci] - byT;
            if (px < fMinX) fMinX = px;
            if (px > fMaxX) fMaxX = px;
            if (py < fMinY) fMinY = py;
            if (py > fMaxY) fMaxY = py;
        }

        // Smooth leading-weighted shutter curve: richest near t = 0, zero value & slope at t = 1.
        const float wk = powf(1.0f - t, 1.55f) * (1.0f + 0.90f * expf(-5.0f * t));
        BlurTap& tap = taps[k];
        tap.c = c;
        tap.s = s;
        tap.bxT = bxT;
        tap.byT = byT;
        tap.tx0 = ClampI((int)floorf(fMinX) - 1, 0, size - 1);
        tap.tx1 = ClampI((int)ceilf(fMaxX) + 1, 0, size - 1);
        tap.ty0 = ClampI((int)floorf(fMinY) - 1, 0, size - 1);
        tap.ty1 = ClampI((int)ceilf(fMaxY) + 1, 0, size - 1);
        tap.wk = wk;
        sumW += wk;

        ux0 = MinI(ux0, tap.tx0);
        uy0 = MinI(uy0, tap.ty0);
        ux1 = MaxI(ux1, tap.tx1);
        uy1 = MaxI(uy1, tap.ty1);
    }

    if (sumW <= 1e-6f) {
        memcpy(m_bits, m_tempBuf.data(), totalPx * 4);
        m_box[0] = bx0;
        m_box[1] = by0;
        m_box[2] = bx1;
        m_box[3] = by1;
        return baseVisible;
    }

    m_box[0] = ux0;
    m_box[1] = uy0;
    m_box[2] = ux1;
    m_box[3] = uy1;

    const size_t rowLen = (size_t)(ux1 - ux0 + 1);
    for (int y = uy0; y <= uy1; ++y) {
        std::fill_n(m_accumBuf.data() + (size_t)y * size + ux0, rowLen, AccumPx{});
    }
    memset(m_bits, 0, totalPx * 4);

    const AccumPx* linSrc = m_linSrcBuf.data();
    const float linOriginX = cx - (float)bx0 + 1.0f;
    const float linOriginY = cy - (float)by0 + 1.0f;
    const int maxIu = lw - 2;
    const int maxIv = lh - 2;

    for (int k = 0; k < tapCount; ++k) {
        const BlurTap& tap = taps[k];
        const float wk = tap.wk;
        const float tc = tap.c;
        const float ts = tap.s;
        const float dxStart = (float)tap.tx0 - cx + tap.bxT;

        for (int y = tap.ty0; y <= tap.ty1; ++y) {
            const float dy = (float)y - cy + tap.byT;
            float lu = linOriginX + tc * dxStart - ts * dy;
            float lv = linOriginY + ts * dxStart + tc * dy;
            AccumPx* accRow = m_accumBuf.data() + (size_t)y * size;

            for (int x = tap.tx0; x <= tap.tx1; ++x, lu += tc, lv += ts) {
                if (lu < 0.0f || lv < 0.0f) continue;
                const int iu = (int)lu;
                const int iv = (int)lv;
                if (iu > maxIu || iv > maxIv) continue;

                const AccumPx* r0 = linSrc + (size_t)iv * lw + iu;
                const AccumPx* r1 = r0 + lw;
                const float a00 = r0[0].a, a10 = r0[1].a, a01 = r1[0].a, a11 = r1[1].a;
                if (a00 + a10 + a01 + a11 == 0.0f) continue;

                const float fx = lu - (float)iu;
                const float fy = lv - (float)iv;
                const float w11 = fx * fy * wk;
                const float w10 = fx * (1.0f - fy) * wk;
                const float w01 = (1.0f - fx) * fy * wk;
                const float w00 = (1.0f - fx) * (1.0f - fy) * wk;

                AccumPx& acc = accRow[x];
                acc.b += r0[0].b * w00 + r0[1].b * w10 + r1[0].b * w01 + r1[1].b * w11;
                acc.g += r0[0].g * w00 + r0[1].g * w10 + r1[0].g * w01 + r1[1].g * w11;
                acc.r += r0[0].r * w00 + r0[1].r * w10 + r1[0].r * w01 + r1[1].r * w11;
                acc.a += a00 * w00 + a10 * w10 + a01 * w01 + a11 * w11;
            }
        }
    }

    // Gentle leading-edge clarity merged seamlessly into a filmic exponential shoulder on the shutter integral:
    // eliminates the stamped double-exposure ghost edge and keeps thin tips readable while tails fade to nothing.
    const float amtNorm = ClampF((m_S.motionBlurAmount - 0.5f) / 2.5f, 0.0f, 1.0f);
    const float targetHeadAlpha = LerpF(0.32f, 0.14f, amtNorm);
    const float headAlpha = LerpF(1.0f, targetHeadAlpha, Smooth01((maxDisp - 0.75f) / 14.0f));
    const float amtBoost = ClampF(m_S.motionBlurAmount, 0.5f, 2.5f);
    const float shutterE = LerpF(0.45f, 1.85f + 0.55f * (amtBoost - 1.0f), Smooth01((maxDisp - 1.5f) / 26.0f));
    const float expNorm = 1.0f / (1.0f - expf(-shutterE));
    const float invSumW = 1.0f / sumW;

    size_t visiblePx = 0;
    for (int y = uy0; y <= uy1; ++y) {
        const size_t rowOff = (size_t)y * size;
        const AccumPx* accRow = m_accumBuf.data() + rowOff;
        uint32_t* outRow = m_bits + rowOff;
        const bool inHeadY = (y >= by0 && y <= by1);
        const AccumPx* headLinRow = inHeadY ? (linSrc + (size_t)(y - by0 + 1) * lw + 1) : nullptr;

        for (int x = ux0; x <= ux1; ++x) {
            const AccumPx& acc = accRow[x];
            const bool inHead = inHeadY && (x >= bx0 && x <= bx1);
            const AccumPx headLin = inHead ? headLinRow[x - bx0] : AccumPx{};
            if (headLin.a == 0.0f && acc.a == 0.0f) continue;

            const float rawA = ClampF(acc.a * invSumW, 0.0f, 1.0f);
            float tb = 0.0f, tg = 0.0f, tr = 0.0f, ta = 0.0f;
            if (rawA > 1e-5f) {
                ta = (1.0f - expf(-shutterE * rawA)) * expNorm;
                const float scale = ta / rawA;
                tb = acc.b * invSumW * scale;
                tg = acc.g * invSumW * scale;
                tr = acc.r * invSumW * scale;
            }

            const float ha = headLin.a * headAlpha;
            const float invHa = 1.0f - ha;
            const float outAf = ClampF(ha + ta * invHa, 0.0f, 1.0f);
            const uint32_t outA = (uint32_t)ClampI((int)(outAf * 255.0f + 0.5f), 0, 255);
            if (outA == 0u) continue;

            const float invOutA = 1.0f / MaxF(outAf, 1e-5f);
            const float outLr = ClampF((headLin.r * headAlpha + tr * invHa) * invOutA, 0.0f, 1.0f);
            const float outLg = ClampF((headLin.g * headAlpha + tg * invHa) * invOutA, 0.0f, 1.0f);
            const float outLb = ClampF((headLin.b * headAlpha + tb * invHa) * invOutA, 0.0f, 1.0f);

            const float outAlphaScale = outAf * 255.0f;
            const uint32_t outR = (uint32_t)ClampI((int)(LinToSrgbFast(outLr) * outAlphaScale + 0.5f), 0, (int)outA);
            const uint32_t outG = (uint32_t)ClampI((int)(LinToSrgbFast(outLg) * outAlphaScale + 0.5f), 0, (int)outA);
            const uint32_t outB = (uint32_t)ClampI((int)(LinToSrgbFast(outLb) * outAlphaScale + 0.5f), 0, (int)outA);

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
    const float maxOff = ClampF(48.0f * m_dpiScale, 48.0f, 160.0f);
    offset.x = ClampF(offset.x, -maxOff, maxOff);
    offset.y = ClampF(offset.y, -maxOff, maxOff);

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
    m_box[0] = x0;
    m_box[1] = y0;
    m_box[2] = x1;
    m_box[3] = y1;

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

// Cheap soft drop shadow drawn behind the already-rasterized cursor silhouette.
// Downsamples only the tight alpha bounding box (keeping thin I-beams/crosshairs visible), runs a continuous
// separable Gaussian blur on the small grid, and composites black shadow coverage under m_bits.
void Engine::ApplyFloatingShadow() {
    if (!m_bits || m_canvasSize <= 0 || m_shAlpha <= 0.004f || m_box[2] < m_box[0] || m_box[3] < m_box[1]) return;
    const int size = m_canvasSize;
    const int bx0 = ClampI(m_box[0], 0, size - 1);
    const int by0 = ClampI(m_box[1], 0, size - 1);
    const int bx1 = ClampI(m_box[2], 0, size - 1);
    const int by1 = ClampI(m_box[3], 0, size - 1);
    const int bw = bx1 - bx0 + 1;
    const int bh = by1 - by0 + 1;
    if (bw <= 0 || bh <= 0) return;

    const int ds = ClampI((int)ceilf(MaxF((float)bw, (float)bh) / 32.0f), 2, 12);
    const float lowSig = ClampF(m_shSigma / (float)ds, 0.35f, 4.0f);
    const int kRad = ClampI((int)ceilf(lowSig * 2.3f), 1, 8);
    const int pad = kRad + 1;

    const int gx0 = bx0 / ds - pad;
    const int gy0 = by0 / ds - pad;
    const int gx1 = bx1 / ds + pad;
    const int gy1 = by1 / ds + pad;
    const int lw = gx1 - gx0 + 1;
    const int lh = gy1 - gy0 + 1;
    if (lw <= 0 || lh <= 0 || lw > 128 || lh > 128) return;

    const size_t nCells = (size_t)lw * (size_t)lh;
    m_shSrc.assign(nCells, 0.0f);
    m_shTmp.assign(nCells, 0.0f);
    m_shDst.assign(nCells, 0.0f);

    int minCx = lw, maxCx = -1, minCy = lh, maxCy = -1;
    const int dsArea = ds * ds;
    for (int cy = pad; cy < lh - pad; ++cy) {
        const int sy0 = MaxI((gy0 + cy) * ds, by0);
        const int sy1 = MinI((gy0 + cy + 1) * ds - 1, by1);
        if (sy0 > sy1) continue;
        for (int cx = pad; cx < lw - pad; ++cx) {
            const int sx0 = MaxI((gx0 + cx) * ds, bx0);
            const int sx1 = MinI((gx0 + cx + 1) * ds - 1, bx1);
            if (sx0 > sx1) continue;
            uint32_t sumA = 0, maxA = 0;
            for (int y = sy0; y <= sy1; ++y) {
                const uint32_t* row = m_bits + (size_t)y * size;
                for (int x = sx0; x <= sx1; ++x) {
                    const uint32_t a = row[x] >> 24;
                    sumA += a;
                    if (a > maxA) maxA = a;
                }
            }
            if (maxA > 0) {
                const float avgA = (float)sumA / (float)dsArea;
                // Blend a little max alpha so 1px I-beams and crosshairs cast a clean delicate shadow.
                const float cellA = (avgA * 0.75f + (float)maxA * 0.25f) * (1.0f / 255.0f);
                m_shSrc[(size_t)cy * lw + cx] = cellA;
                if (cx < minCx) minCx = cx;
                if (cx > maxCx) maxCx = cx;
                if (cy < minCy) minCy = cy;
                if (cy > maxCy) maxCy = cy;
            }
        }
    }
    if (maxCx < minCx || maxCy < minCy) return;

    // Cache the 1D Gaussian kernel until sigma/radius actually changes.
    if (kRad != m_shKernRad || fabsf(lowSig - m_shKernSig) > 0.005f) {
        const float inv2s2 = 1.0f / (2.0f * lowSig * lowSig);
        float kSum = 0.0f;
        for (int i = -kRad; i <= kRad; ++i) {
            const float w = expf(-(float)(i * i) * inv2s2);
            m_shKern[i + kRad] = w;
            kSum += w;
        }
        const float invKSum = 1.0f / kSum;
        for (int i = 0; i <= 2 * kRad; ++i) m_shKern[i] *= invKSum;
        m_shKernRad = kRad;
        m_shKernSig = lowSig;
    }

    const int hx0 = MaxI(0, minCx - kRad);
    const int hx1 = MinI(lw - 1, maxCx + kRad);
    const int vy0 = MaxI(0, minCy - kRad);
    const int vy1 = MinI(lh - 1, maxCy + kRad);

    // Horizontal pass (tight non-empty span only)
    for (int y = minCy; y <= maxCy; ++y) {
        const float* sRow = m_shSrc.data() + (size_t)y * lw;
        float* tRow = m_shTmp.data() + (size_t)y * lw;
        for (int x = hx0; x <= hx1; ++x) {
            float acc = 0.0f;
            const int k0 = MaxI(-kRad, minCx - x);
            const int k1 = MinI(kRad, maxCx - x);
            for (int k = k0; k <= k1; ++k) {
                acc += sRow[x + k] * m_shKern[k + kRad];
            }
            tRow[x] = acc;
        }
    }

    // Vertical pass (tight non-empty span only)
    for (int y = vy0; y <= vy1; ++y) {
        float* dRow = m_shDst.data() + (size_t)y * lw;
        const int k0 = MaxI(-kRad, minCy - y);
        const int k1 = MinI(kRad, maxCy - y);
        for (int x = hx0; x <= hx1; ++x) {
            float acc = 0.0f;
            for (int k = k0; k <= k1; ++k) {
                acc += m_shTmp[(size_t)(y + k) * lw + x] * m_shKern[k + kRad];
            }
            dRow[x] = acc;
        }
    }

    const int blurPadPx = (int)ceilf((float)pad * (float)ds) + 2;
    const int dx0 = ClampI((int)floorf((float)bx0 + m_shOff.x) - blurPadPx, 0, size - 1);
    const int dx1 = ClampI((int)ceilf((float)bx1 + m_shOff.x) + blurPadPx, 0, size - 1);
    const int dy0 = ClampI((int)floorf((float)by0 + m_shOff.y) - blurPadPx, 0, size - 1);
    const int dy1 = ClampI((int)ceilf((float)by1 + m_shOff.y) + blurPadPx, 0, size - 1);
    const float invDs = 1.0f / (float)ds;
    const float shScale = m_shAlpha * 255.0f;
    const float maxU = (float)(lw - 1);
    const float maxV = (float)(lh - 1);

    for (int y = dy0; y <= dy1; ++y) {
        const float v = ((float)y + 0.5f - m_shOff.y) * invDs - 0.5f - (float)gy0;
        if (v < -1.0f || v > maxV + 1.0f) continue;
        const int y0 = ClampI((int)floorf(v), 0, lh - 1);
        const int y1 = MinI(y0 + 1, lh - 1);
        const float fy = ClampF(v - (float)y0, 0.0f, 1.0f);
        const float* r0 = m_shDst.data() + (size_t)y0 * lw;
        const float* r1 = m_shDst.data() + (size_t)y1 * lw;
        uint32_t* outRow = m_bits + (size_t)y * size;

        for (int x = dx0; x <= dx1; ++x) {
            const float u = ((float)x + 0.5f - m_shOff.x) * invDs - 0.5f - (float)gx0;
            if (u < -1.0f || u > maxU + 1.0f) continue;
            const int x0 = ClampI((int)floorf(u), 0, lw - 1);
            const int x1 = MinI(x0 + 1, lw - 1);
            const float fx = ClampF(u - (float)x0, 0.0f, 1.0f);

            const float top = r0[x0] + (r0[x1] - r0[x0]) * fx;
            const float bot = r1[x0] + (r1[x1] - r1[x0]) * fx;
            const float cov = top + (bot - top) * fy;
            if (cov <= 0.002f) continue;

            const uint32_t sa = (uint32_t)ClampI((int)(cov * shScale + 0.5f), 0, 255);
            if (sa == 0u) continue;
            const uint32_t px = outRow[x];
            const uint32_t fa = px >> 24;
            if (fa == 255u) continue;
            // Premultiplied black shadow behind cursor pixel leaves RGB unchanged.
            const uint32_t outA = fa + (sa * (255u - fa) + 127u) / 255u;
            outRow[x] = (MinU32(outA, 255u) << 24) | (px & 0x00FFFFFFu);
        }
    }
}

// ---- native cursor visibility --------------------------------------------------

bool Engine::SetNativeHidden(bool hide) {
    if (hide == m_nativeHidden) return true;
    if (!hide) RestoreCursors();  // the real pointer comes back: it must not be the invisible one
    if (!m_mag.initialized || !m_mag.show) return !hide;
    const BOOL ok = m_mag.show(hide ? FALSE : TRUE);
    if (ok) {
        m_nativeHidden = hide;
        if (hide) m_hiddenAtMs = GetTickCount64();
        return true;
    }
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
    m_switchTimeCount = 0;
    m_switchTimeHead = 0;
    m_rapidSwitch = false;
    m_specStretch = m_specStretchV = 0.0f;
    m_holdBlend = m_holdBlendV = 0.0f;
    m_shakeAmp = 0.0f;
    m_scrape = Vec2();
    m_velF = m_accF = m_peakVel = Vec2();
    m_accum = 0.0f;
    m_prevBlurAng = 0.0f;
    m_blurTurnRate = 0.0f;
    m_prevBlurAngValid = false;
    m_wasBlurred = false;
    m_press = m_pressV = 0.0f;
    m_jellyArmed = false;
    m_jellyPeak = 0.0f;
    m_turnX = AxisTurn();
    m_turnY = AxisTurn();
    m_turnCount = 0;
    m_turnHead = 0;
    m_shakeOn = false;
    m_shakeS = m_shakeV = 0.0f;
    m_breathAmp = m_breathAmpV = m_breathPhase = 0.0f;
    m_napBlend = m_napBlendV = 0.0f;
    m_napEngaged = false;
    m_dizzyA = m_dizzyW = 0.0f;
    m_dizzyOn = false;
    m_circAcc = 0.0f;
    m_cRelValid = false;
    m_dragBlend = m_dragBlendV = m_dragLean = m_dragLeanV = m_dragPeak = 0.0f;
    m_dragActive = false;
    for (int i = 0; i < kMaxSparkles; ++i) m_spark[i].life = 0.0f;
    m_hadSparkles = false;
    m_apPhase = AP_HOME;
    m_aOff = {0.0f, 0.0f};
    m_aVel = {0.0f, 0.0f};
    m_aRot = m_aRotV = m_aSclV = m_aStr = m_aStrV = m_aMotionStr = m_aMotionStrV = 0.0f;
    m_aScl = 1.0f;
    m_aOmegaCur = 5.5f;
    m_aZetaCur = 0.70f;
    m_aRotWCur = 12.0f;
    m_aWagAmp = m_aWagAmpV = 0.0f;
    m_tailAmp = 0.0f;
    m_aMoveVel = {0.0f, 0.0f};
    m_aMoveAng = 0.0f;
    m_aMoveAngValid = false;
    m_chargePressed = false;
    m_chargeCancelled = false;
    m_chargeAnchor = {0.0f, 0.0f};
    m_chargeHeld = 0.0f;
    m_charge = m_chargeV = 0.0f;
    m_chargePhase = 0.0f;
    m_shLift = m_shLiftV = 0.0f;
    m_shLag = m_shLagV = {0.0f, 0.0f};
    m_shOff = {2.5f * m_dpiScale, 4.0f * m_dpiScale};
    m_shSigma = 2.4f * m_dpiScale;
    m_shAlpha = 0.34f;
    m_crFaceSV = m_crTiltV = m_crAlertPop = m_crAlertPopV = 0.0f;
    m_crBlinkT = 2.4f;
    m_crBlink = 0.0f;
    m_actId = -1;
    m_crOn = false;
    m_crMode = CR_NONE;
    m_fxTail = 0;
    m_extraHalf = 0;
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
    Wh_Log(L"Pausing for %llu ms: %ls", (unsigned long long)durationMs, reason);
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
        if (special && kind == CursorKind::Hand) {
            cMult = 1.35f;
            if (!m_rapidSwitch && live > 0.01f) {
                m_morphAxis = {0.22f, 0.975f};
                m_morphV = ClampF(m_morphV - 2.8f * clickGain * swSpd, -35.0f, 35.0f);
                m_popV = ClampF(m_popV + 2.2f * clickGain * swSpd, -35.0f, 35.0f);
            }
        } else if (special && kind == CursorKind::No) {
            m_shakeAmp = ClampF(m_shakeAmp + 7.5f * clickGain, 0.0f, 11.0f);
            m_shakePhase = 0.0f;
            cMult = 1.25f;
        } else if (special && kind == CursorKind::Cross) {
            if (!m_rapidSwitch && live > 0.01f) {
                m_popV = ClampF(m_popV - 2.8f * clickGain * swSpd, -35.0f, 35.0f);
            }
            m_omega += kickSign * 1.6f * clickGain;
            cMult = 1.2f;
        } else if (special && kind == CursorKind::IBeam && live > 0.01f && !m_rapidSwitch) {
            m_morphAxis = {0.0f, 1.0f};
            m_morphV = ClampF(m_morphV - 3.6f * clickGain * swSpd, -35.0f, 35.0f);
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

// ---- sparkles -----------------------------------------------------------------------

float Engine::Rand01() {
    m_rng ^= m_rng << 13;
    m_rng ^= m_rng >> 17;
    m_rng ^= m_rng << 5;
    return (float)(m_rng & 0xFFFFFFu) / 16777216.0f;
}

// Particles are flat, solid, single-colour shapes - round dots, rounded four-point stars, short rounded dashes
// (confetti), small rings, hearts and the letter Z. They pop in with a little overshoot and shrink away; they never
// fade.
static inline Vec2 DirOf(float a) { return {cosf(a), sinf(a)}; }

// Source-over of one flat colour with coverage `a` (0..255) onto a premultiplied ARGB pixel.
static inline void BlendOver(uint32_t& d, uint32_t a, uint32_t r, uint32_t g, uint32_t b) {
    const uint32_t inv = 255u - a;
    const uint32_t oa = a + (d >> 24) * inv / 255u;
    const uint32_t orr = r * a / 255u + ((d >> 16) & 255u) * inv / 255u;
    const uint32_t og = g * a / 255u + ((d >> 8) & 255u) * inv / 255u;
    const uint32_t ob = b * a / 255u + (d & 255u) * inv / 255u;
    d = (MinU32(oa, 255u) << 24) | (MinU32(orr, 255u) << 16) | (MinU32(og, 255u) << 8) | MinU32(ob, 255u);
}

static inline float EaseOutBack(float u) {
    return EaseOutBackSoft(u, 2.15f);
}

Engine::Sparkle* Engine::NewParticle() {
    int slot = -1;
    float lowest = 1e9f;
    for (int k = 0; k < kMaxSparkles; ++k) {
        if (m_spark[k].life <= 0.0f) {
            slot = k;
            break;
        }
        if (m_spark[k].life < lowest) {
            lowest = m_spark[k].life;
            slot = k;
        }
    }
    if (slot < 0) return nullptr;
    m_spark[slot] = Sparkle();
    m_spark[slot].phase = Rand01() * 6.2831853f;
    return &m_spark[slot];
}

void Engine::EmitParticle(Vec2 pos, Vec2 v, int shape, float size, float life, uint8_t r, uint8_t g, uint8_t b,
                          float spin, float grav, float dragK, float sway, bool instant) {
    Sparkle* p = NewParticle();
    if (!p) return;
    const float ds = m_dpiScale;
    p->x = pos.x;
    p->y = pos.y;
    p->vx = v.x * ds;
    p->vy = v.y * ds;
    p->shape = (uint8_t)shape;
    p->size = size * ds;
    p->thick = 1.1f * ds;
    p->maxLife = p->life = life;
    p->r = r;
    p->g = g;
    p->b = b;
    p->spin = spin;
    p->rot = (shape == 5) ? (Rand01() - 0.5f) * 0.5f : Rand01() * 6.2831853f;
    p->grav = grav * ds;
    p->dragK = dragK;
    p->sway = sway * ds;
    p->instant = instant ? 1 : 0;
}

void Engine::SpawnSparkles(Vec2 origin, int count, float speed, bool ring, Vec2 dir, float spread) {
    static const uint8_t kPalette[6][3] = {{255, 107, 129}, {255, 196, 46}, {46, 214, 166},
                                           {66, 170, 255}, {152, 118, 255}, {255, 150, 60}};
    // star, dot, dash, star, dot, ring, dash, dot: any small burst has variety
    static const uint8_t kShapes[8] = {1, 0, 2, 1, 0, 3, 2, 0};
    const float ds = m_dpiScale;
    count = count * 2 / 3;  // keep it minimal
    if (count < 1) count = 1;
    const bool directed = Len(dir) > 0.01f;
    const float dirAng = directed ? atan2f(dir.y, dir.x) : 0.0f;
    const int off = ClampI((int)(Rand01() * 8.0f), 0, 7);
    for (int i = 0; i < count; ++i) {
        Sparkle* p = NewParticle();
        if (!p) return;
        float ang;
        if (directed) {
            ang = dirAng + (Rand01() * 2.0f - 1.0f) * spread;
        } else if (ring) {
            ang = ((float)i + Rand01() * 0.6f) * (2.0f * kPi / (float)count);
        } else {
            ang = Rand01() * 2.0f * kPi;
        }
        const float spd = (ring ? 150.0f + Rand01() * 90.0f : 110.0f + Rand01() * 190.0f) * speed * ds;
        p->shape = kShapes[(off + i) & 7];
        p->x = origin.x;
        p->y = origin.y;
        p->vx = cosf(ang) * spd;
        p->vy = sinf(ang) * spd - (directed ? 0.0f : 60.0f * ds);  // a little upward kick
        p->grav = 220.0f * ds;
        p->maxLife = p->life = 0.55f + Rand01() * 0.35f;
        switch (p->shape) {
            case 0: p->size = (1.7f + Rand01() * 1.3f) * ds; break;   // dot radius
            case 1: p->size = (3.4f + Rand01() * 2.0f) * ds; break;   // star radius
            case 2: p->size = (2.6f + Rand01() * 1.8f) * ds; break;   // dash half-length
            default: p->size = (2.4f + Rand01() * 1.4f) * ds; break;  // ring radius
        }
        p->thick = (1.0f + Rand01() * 0.35f) * ds;
        p->rot = Rand01() * 2.0f * kPi;
        p->spin = (Rand01() < 0.5f ? -1.0f : 1.0f) * (5.0f + Rand01() * 6.0f);
        const uint8_t* col = kPalette[ClampI((int)(Rand01() * 6.0f), 0, 5)];
        p->r = col[0];
        p->g = col[1];
        p->b = col[2];
    }
}

// Moves the particles; returns true while any is alive.
bool Engine::UpdateSparkles(float dt) {
    bool alive = false;
    for (int k = 0; k < kMaxSparkles; ++k) {
        Sparkle& p = m_spark[k];
        if (p.life <= 0.0f) continue;
        p.life -= dt;
        if (p.life <= 0.0f) {
            p.life = 0.0f;
            continue;
        }
        const float age = p.maxLife - p.life;
        const float drag = expf(-p.dragK * dt);
        p.x += p.vx * dt + (p.sway != 0.0f ? sinf(age * 4.5f + p.phase) * p.sway * dt : 0.0f);
        p.y += p.vy * dt;
        p.vy += p.grav * dt;
        p.vx *= drag;
        p.vy *= drag;
        p.rot += p.spin * dt;
        p.spin *= expf(-1.25f * dt);  // spin briskly on pop, then tumble gently
        alive = true;
    }
    return alive;
}

// Draws the particles over what is already on the canvas. Each shape is a plain inside / outside test, sampled
// 4x4 per pixel, so the edges are smooth and the inside is always fully solid. The canvas is centred on the
// cursor, so a particle at screen position p sits at canvas position p - cursor + half.
void Engine::DrawSparkles(int ix, int iy) {
    if (!m_bits || m_canvasSize <= 0) return;
    const int size = m_canvasSize;
    const int half = size / 2;
    for (int k = 0; k < kMaxSparkles; ++k) {
        const Sparkle& p = m_spark[k];
        if (p.life <= 0.0f) continue;
        const float age = p.maxLife - p.life;
        const float f = age / p.maxLife;
        // bouncy pop-in (or visible immediately for tail trails), tiny bloop puff before quintic shrink-out
        const float outU = (f > 0.58f) ? (f - 0.58f) / 0.42f : 0.0f;
        const float bloop = (f > 0.50f && f < 0.72f) ? (1.0f + 0.12f * sinf(kPi * (f - 0.50f) / 0.22f)) : 1.0f;
        const float inSc = p.instant ? (0.72f + 0.28f * EaseOutBackSoft(age / 0.09f, 1.8f))
                                     : EaseOutBack(age / 0.14f);
        const float sc = inSc * bloop * (f > 0.58f ? 1.0f - Smooth01(outU) : 1.0f);
        if (sc < 0.04f) continue;

        float R = p.size * sc, hl = 0.0f, w = 0.0f, rot = p.rot, bound = R;
        if (R < 0.15f) continue;
        if (p.shape == 1) R *= 1.0f + 0.14f * sinf(age * 13.0f + (float)k);          // joyful twinkle pulse
        if (p.shape == 3) R *= 0.78f + 0.58f * EaseOutCubic(f);                     // expanding soft bubble ring
        if (p.shape == 4) {                                                         // cute heartbeat double-thump
            const float hb = sinf(age * 11.0f + p.phase);
            R *= 1.0f + 0.12f * hb * hb;
        }
        if (p.shape == 5) R *= 0.85f + 0.35f * EaseOutCubic(f);                     // sleepy Z billows slightly as it rises
        if (p.shape == 2) {
            const float spd = sqrtf(p.vx * p.vx + p.vy * p.vy);
            if (spd > 8.0f) rot = atan2f(p.vy, p.vx);                         // lines follow their flight...
            hl = p.size * (0.85f + 0.95f * Smooth01(spd / 320.0f)) * sc;      // ...and stretch smoothly with speed
            w = fmaxf(p.thick * sc, 0.45f);
            bound = hl + w;
        } else if (p.shape == 4) {
            bound = R * 1.3f;
        } else if (p.shape == 5) {
            bound = R * 1.5f;
        }
        const float cx = p.x - (float)ix + (float)half;
        const float cy = p.y - (float)iy + (float)half;
        if (cx < -bound - 2.0f || cy < -bound - 2.0f || cx > (float)size + bound + 2.0f || cy > (float)size + bound + 2.0f) continue;
        const int x0 = ClampI((int)floorf(cx - bound - 1.0f), 0, size - 1);
        const int x1 = ClampI((int)ceilf(cx + bound + 1.0f), 0, size - 1);
        const int y0 = ClampI((int)floorf(cy - bound - 1.0f), 0, size - 1);
        const int y1 = ClampI((int)ceilf(cy + bound + 1.0f), 0, size - 1);
        const float ca = cosf(rot), sa = sinf(rot);
        const float R2 = R * R, hole2 = (0.55f * R) * (0.55f * R);
        const float ia2 = 1.0f / (R * R), ib2 = 1.0f / ((0.34f * R) * (0.34f * R));  // star: two crossed thin ellipses
        const float w2 = w * w;
        const float hs = R / 1.25f;                // heart unit
        const float zw2 = (0.30f * R) * (0.30f * R);  // letter Z stroke
        if (p.shape == 0 || p.shape == 3) {
            // Dots and rings: the edge is a plain distance, so one sample per pixel gives the exact coverage.
            const float hole = 0.55f * R;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * size;
                const float dy = (float)y + 0.5f - cy;
                for (int x = x0; x <= x1; ++x) {
                    const float dx = (float)x + 0.5f - cx;
                    const float d = sqrtf(dx * dx + dy * dy);
                    float cov = ClampF(R + 0.5f - d, 0.0f, 1.0f);
                    if (p.shape == 3) cov = fminf(cov, ClampF(d - hole + 0.5f, 0.0f, 1.0f));
                    const uint32_t a = (uint32_t)(cov * 255.0f + 0.5f);
                    if (a != 0) BlendOver(row[x], a, p.r, p.g, p.b);
                }
            }
            continue;
        }
        for (int y = y0; y <= y1; ++y) {
            uint32_t* row = m_bits + (size_t)y * size;
            for (int x = x0; x <= x1; ++x) {
                int n = 0;
                for (int sy = 0; sy < 4; ++sy) {
                    for (int sx = 0; sx < 4; ++sx) {
                        const float px = (float)x + ((float)sx + 0.5f) * 0.25f - cx;
                        const float py = (float)y + ((float)sy + 0.5f) * 0.25f - cy;
                        const float lx = ca * px + sa * py;
                        const float ly = -sa * px + ca * py;
                        bool in;
                        switch (p.shape) {
                            case 0: in = lx * lx + ly * ly < R2; break;
                            case 1: in = (lx * lx * ia2 + ly * ly * ib2 < 1.0f) || (ly * ly * ia2 + lx * lx * ib2 < 1.0f); break;
                            case 2: {
                                const float dx = fmaxf(fabsf(lx) - hl, 0.0f);
                                in = dx * dx + ly * ly < w2;
                                break;
                            }
                            case 4: {  // heart: (x^2 + y^2 - 1)^3 - x^2 y^3 < 0
                                const float hx = lx / hs, hy = -ly / hs + 0.08f;
                                const float q = hx * hx + hy * hy - 1.0f;
                                in = q * q * q - hx * hx * hy * hy * hy < 0.0f;
                                break;
                            }
                            case 5: {  // letter Z: two bars and a diagonal, all with rounded ends
                                float best = 1e9f;
                                const float segs[3][4] = {{-R, -R, R, -R}, {R, -R, -R, R}, {-R, R, R, R}};
                                for (int sgi = 0; sgi < 3; ++sgi) {
                                    const float ax = segs[sgi][0], ay = segs[sgi][1];
                                    const float vx = segs[sgi][2] - ax, vy = segs[sgi][3] - ay;
                                    const float tt = ClampF(((lx - ax) * vx + (ly - ay) * vy) / (vx * vx + vy * vy), 0.0f, 1.0f);
                                    const float ddx = lx - (ax + vx * tt), ddy = ly - (ay + vy * tt);
                                    best = fminf(best, ddx * ddx + ddy * ddy);
                                }
                                in = best < zw2;
                                break;
                            }
                            default: {
                                const float d2 = lx * lx + ly * ly;
                                in = d2 < R2 && d2 > hole2;
                                break;
                            }
                        }
                        n += in ? 1 : 0;
                    }
                }
                if (n == 0) continue;
                BlendOver(row[x], (uint32_t)(n * 255 / 16), p.r, p.g, p.b);
            }
        }
    }
}

// ---- creatures: a little bird or butterfly --------------------------------------------------------------
// They live in screen coordinates (so they stay put while the cursor moves), steer with a limited turn rate (so
// every path is smooth) and, when sent away, shrink and fade as if they had flown off into the distance.

// Smooth random numbers: value noise in one dimension.
static inline float Hash01(int n) {
    uint32_t x = (uint32_t)n * 747796405u + 2891336453u;
    x = ((x >> ((x >> 28) + 4u)) ^ x) * 277803737u;
    x = (x >> 22) ^ x;
    return (float)(x & 0xFFFFFFu) / 16777216.0f;
}
static inline float VNoise(float x) {
    const float f = floorf(x);
    const int i = (int)f;
    const float u = x - f, w = u * u * (3.0f - 2.0f * u);
    return Hash01(i) + (Hash01(i + 1) - Hash01(i)) * w;
}

static inline float WrapPi(float a) {
    while (a > kPi) a -= 2.0f * kPi;
    while (a < -kPi) a += 2.0f * kPi;
    return a;
}

Vec2 Engine::ClampWorld(Vec2 anchor, Vec2 w) const {
    return anchor + ClampAntic((int)anchor.x, (int)anchor.y, w - anchor);
}

// mode: CR_ARRIVE (flies in and settles at `home`) or CR_COME (flies in slowly towards a `home` that is updated
// every frame).
void Engine::CrSpawn(int kind, int mode, Vec2 start, Vec2 home, Vec2 anchor, float rc) {
    m_crOn = true;
    m_crKind = kind;
    m_crVar = ClampI((int)(Rand01() * 3.0f), 0, 2);
    m_crMode = mode;
    m_crT = 0.0f;
    m_crW = start;
    m_crV = {0.0f, 0.0f};
    m_crHome = home;
    m_crAnchor = anchor;
    m_crRc = rc;
    m_crAlpha = 0.0f;
    m_crScale = 0.3f;
    m_crHeading = atan2f(home.y - start.y, home.x - start.x);
    m_crSpeed = 0.0f;
    m_crPhase = Rand01() * 6.2831853f;
    m_crFace = (home.x >= start.x) ? 1.0f : -1.0f;
    m_crFaceS = m_crFace;
    m_crFaceSV = 0.0f;
    m_crTilt = 0.0f;
    m_crTiltV = 0.0f;
    m_crAlert = 0.0f;
    m_crAlertPop = 0.0f;
    m_crAlertPopV = 0.0f;
    m_crBlinkT = 1.6f + Rand01() * 2.2f;
    m_crBlink = 0.0f;
}

// Where the creature was `delay` seconds ago: a chaser that heads for this point runs along its path, behind it.
Vec2 Engine::CrTrail(float delay) const {
    const float want = m_crClock - delay;
    int i = m_crTrHead;
    for (int k = 0; k < 127; ++k) {
        const int j = (i - 1) & 127;
        if (m_crTrT[j] <= want) {
            const float span = m_crTrT[i] - m_crTrT[j];
            const float u = span > 1e-6f ? (want - m_crTrT[j]) / span : 0.0f;
            return m_crTr[j] + (m_crTr[i] - m_crTr[j]) * u;
        }
        i = j;
    }
    return m_crTr[(m_crTrHead + 1) & 127];
}

void Engine::CrFlee() {
    if (!m_crOn || m_crMode == CR_LEAVE) return;
    for (int i = 0; i < 128; ++i) {  // start the trail at where it is now
        m_crTr[i] = m_crW;
        m_crTrT[i] = m_crClock - (float)(128 - i) * 0.007f;
    }
    m_crTrHead = 127;
    m_crMode = CR_FLEE;
    m_crT = 0.0f;
    m_crAlert = 0.7f;  // the "!"
    m_crSpeed = 60.0f;
    m_crStyle = ClampI((int)(Rand01() * 4.0f), 0, 3);  // a different kind of flight every time
    m_crSeed = Rand01() * 20.0f;
    m_crNextDart = 0.0f;
    m_crDartOff = 0.0f;
    m_crBurst = 0.6f;
    m_crLoopT = 0.0f;
    m_crDartFlag = false;
    m_crEdgeT = m_crEdgeCool = 0.0f;
}

// Sent away: it flies off, shrinking and fading, so it looks like it has gone far.
void Engine::CrLeave() {
    if (!m_crOn || m_crMode == CR_LEAVE) return;
    if (m_crMode != CR_FLEE) m_crHeading = atan2f(m_crV.y, m_crV.x);
    if (Len(m_crV) < 5.0f) m_crHeading = -0.5f * kPi + (Rand01() - 0.5f);
    m_crMode = CR_LEAVE;
    m_crT = 0.0f;
    m_crSpeed = fmaxf(Len(m_crV), 70.0f);
}

void Engine::UpdateCreature(float dt, Vec2 cursorW) {
    if (!m_crOn) return;
    m_crT += dt;
    const bool bird = m_crKind == 0;
    const bool flee = m_crMode == CR_FLEE;
    m_crPhase += dt * 2.0f * kPi * ((bird ? 9.0f : 5.5f) + (flee || m_crMode == CR_LEAVE ? (bird ? 3.0f : 2.5f) : 0.0f));
    if (m_crPhase > 200.0f) m_crPhase -= 200.0f * (float)(int)(m_crPhase / 200.0f);
    if (m_crAlert > 0.0f) m_crAlert -= dt;
    SpringStep(m_crAlertPop, m_crAlertPopV, m_crAlert > 0.0f ? 1.0f : 0.0f, 22.0f, m_crAlert > 0.0f ? 0.45f : 0.72f, dt);
    if (m_crAlert <= 0.0f && fabsf(m_crAlertPop) < 0.01f && fabsf(m_crAlertPopV) < 0.05f) {
        m_crAlertPop = 0.0f;
        m_crAlertPopV = 0.0f;
    }

    // Cute periodic eye blink (bird only, skipped while startled).
    if (bird && m_crMode != CR_FLEE && m_crAlert <= 0.0f) {
        m_crBlinkT -= dt;
        if (m_crBlinkT <= 0.0f) {
            m_crBlinkT = 2.0f + Rand01() * 2.4f;
        }
        m_crBlink = (m_crBlinkT < 0.14f) ? sinf(kPi * (m_crBlinkT / 0.14f)) : 0.0f;
    } else {
        m_crBlink = 0.0f;
    }

    auto spring = [&](Vec2 target, float w, float z) {
        SpringStep2(m_crW, m_crV, target, w, z, dt);
    };

    switch (m_crMode) {
        case CR_ARRIVE: {
            spring(m_crHome, 3.8f, 0.78f);
            m_crAlpha = Smooth01(m_crT / 0.50f);
            m_crScale = 0.30f + 0.70f * EaseOutBackSoft(m_crT / 0.85f, 1.65f);
            if (m_crT > 1.0f) m_crMode = CR_HOVER;
            break;
        }
        case CR_COME: {
            spring(m_crHome, 2.8f, 0.82f);
            m_crAlpha = Smooth01(m_crT / 0.70f);
            m_crScale = 0.30f + 0.70f * EaseOutBackSoft(m_crT / 1.15f, 1.35f);
            break;
        }
        case CR_HOVER: {
            Vec2 wob = bird ? Vec2{sinf(1.3f * m_crT) * 3.5f + sinf(2.7f * m_crT) * 1.2f,
                                   sinf(2.1f * m_crT) * 3.0f + cosf(3.4f * m_crT) * 0.9f}
                            : Vec2{cosf(0.95f * m_crT) * 12.0f, sinf(1.9f * m_crT) * 6.5f + sinf(0.85f * m_crT) * 4.0f};
            spring(m_crHome + wob * m_dpiScale, 4.8f, 0.72f);
            m_crAlpha = 1.0f;
            m_crScale = 1.0f + 0.03f * sinf(m_crT * 3.2f);
            break;
        }
        case CR_FLEE: {
            // Runs from the cursor along a path that is never the same twice. Each chase picks one of four flight
            // styles, all steered by smooth random numbers, so it darts, swoops, flutters or loops about instead of
            // going round in circles; the turn rate is limited, so every path is smooth.
            const Vec2 away = m_crW - cursorW;
            const float dist = Len(away);
            const float awayAng = dist > 1.0f ? atan2f(away.y, away.x) : m_crHeading;
            const float T = m_crT;
            const float close = 1.0f - Smooth01((dist - 30.0f * m_dpiScale) / (70.0f * m_dpiScale));  // 1 when the cursor is right behind it
            float rate = 0.0f, maxTurn = 4.5f, speedMul = 1.0f;  // rate: how fast it wants to turn (rad/s)
            bool looping = false;
            switch (m_crStyle) {
                case 0:  // darter: straight dashes, then a sudden turn to a new heading
                    if (T >= m_crNextDart) {
                        m_crDartOff = m_crHeading + (Rand01() < 0.5f ? -1.0f : 1.0f) * (0.8f + Rand01() * 1.6f);  // an absolute heading
                        m_crNextDart = T + 0.35f + Rand01() * 0.55f;
                        m_crBurst = 0.7f;
                        m_crDartFlag = true;
                    }
                    rate = 9.0f * WrapPi(m_crDartOff - m_crHeading);
                    maxTurn = 8.5f;
                    break;
                case 1:  // swooper: S-shaped arcs whose curvature keeps changing sign
                    rate = 2.8f * sinf(1.9f * T + m_crSeed) + 1.5f * sinf(3.3f * T + 2.0f * m_crSeed);
                    break;
                case 2:  // flutterer: wobbly, never straight for long, with surges and lulls
                    rate = 5.0f * (VNoise(T * 2.1f + m_crSeed) * 2.0f - 1.0f) + 1.2f * sinf(5.1f * T + m_crSeed);
                    maxTurn = 6.0f;
                    speedMul = 0.8f + 0.5f * VNoise(T * 1.6f + m_crSeed * 1.3f);
                    break;
                default:  // looper: swoops, and now and then throws in a tight loop
                    rate = 2.4f * sinf(1.7f * T + m_crSeed) + 1.4f * sinf(2.9f * T + 3.0f * m_crSeed);
                    if (m_crLoopT > 0.0f) {
                        m_crLoopT -= dt;
                        looping = true;
                    } else if (Rand01() < dt * 0.4f) {
                        m_crLoopT = 0.5f;
                        m_crLoopDir = Rand01() < 0.5f ? -1.0f : 1.0f;
                    }
                    break;
            }
            // it bolts away when the cursor is close behind or ahead of it...
            rate += 2.2f * close * WrapPi(awayAng - m_crHeading);
            // ...and at the edge of its area it makes one decisive turn to a fresh heading pointing back inside, with
            // some scatter, then flies free again. (Steering continuously at the middle instead makes it spiral round
            // it in a circle; one fixed target does not.)
            const Vec2 toA = m_crAnchor - m_crW;
            const float dA = Len(toA);
            const Vec2 pred = m_crW + DirOf(m_crHeading) * (m_crSpeed * 0.3f);
            m_crEdgeCool -= dt;
            if (m_crEdgeT > 0.0f) {
                m_crEdgeT -= dt;
                const float err = WrapPi(m_crEdgeHead - m_crHeading);
                rate = 9.0f * err;
                maxTurn = 9.0f;
                looping = false;
                if (fabsf(err) < 0.12f) m_crEdgeT = 0.0f;
            } else if (dA > 1.0f && ((m_crEdgeCool <= 0.0f && Len(pred - m_crAnchor) > 0.85f * m_crRc) || dA > m_crRc)) {
                m_crEdgeHead = atan2f(toA.y, toA.x) + (Rand01() - 0.5f) * 1.5f;
                m_crEdgeT = 0.8f;
                m_crEdgeCool = 0.7f;
            }
            if (looping) {
                m_crHeading += m_crLoopDir * 7.5f * dt;
            } else {
                m_crHeading += ClampF(rate, -maxTurn, maxTurn) * dt;
            }
            m_crBurst = fmaxf(0.0f, m_crBurst - dt * 1.6f);
            const float targetSpeed = ((bird ? 185.0f : 145.0f) * speedMul * (1.0f + 0.55f * m_crBurst) + close * 50.0f) * m_dpiScale;
            m_crSpeed += (targetSpeed - m_crSpeed) * (1.0f - expf(-dt / 0.18f));
            m_crV = DirOf(m_crHeading) * m_crSpeed;
            if (!bird) m_crV = m_crV + Vec2{-sinf(m_crHeading), cosf(m_crHeading)} * (sinf(m_crPhase * 0.5f) * 22.0f * m_dpiScale);
            m_crW = ClampWorld(m_crAnchor, m_crW + m_crV * dt);
            {   // a soft wall: never much further out than its area
                const Vec2 fromA = m_crW - m_crAnchor;
                const float dd = Len(fromA);
                if (dd > m_crRc * 1.05f) {  // (it should never get here) turn it round rather than let it slide
                    m_crW = m_crAnchor + fromA * (m_crRc * 1.05f / dd);
                    m_crHeading = atan2f(-fromA.y, -fromA.x);
                }
            }
            m_crAlpha = 1.0f;
            m_crScale = 1.0f;
            break;
        }
        case CR_LEAVE: {
            const float flutter = sinf(m_crT * 7.5f) * 35.0f * m_dpiScale * (1.0f - Smooth01(m_crT / 1.1f));
            m_crSpeed += (290.0f * m_dpiScale - m_crSpeed) * (1.0f - expf(-dt / 0.35f));
            m_crV = DirOf(m_crHeading) * m_crSpeed + Vec2{-sinf(m_crHeading), cosf(m_crHeading)} * flutter;
            if (!bird) m_crV.y -= 42.0f * m_dpiScale;  // butterflies flutter gently upward
            m_crW = m_crW + m_crV * dt;
            m_crScale = 1.0f - 0.80f * Smooth01(m_crT / 1.15f);
            m_crAlpha = 1.0f - Smooth01((m_crT - 0.25f) / 0.85f);
            if (m_crT > 1.2f) {
                m_crOn = false;
                m_crMode = CR_NONE;
            }
            break;
        }
        default: m_crOn = false; break;
    }

    // facing flips smoothly with a playful squash-flip bounce, and it tilts dynamically into its motion & flap
    if (m_crV.x > 8.0f * m_dpiScale) m_crFace = 1.0f;
    else if (m_crV.x < -8.0f * m_dpiScale) m_crFace = -1.0f;
    SpringStep(m_crFaceS, m_crFaceSV, m_crFace, 16.0f, 0.58f, dt);
    const float flapTilt = bird ? 0.06f * sinf(m_crPhase) : 0.08f * sinf(m_crPhase * 0.5f);
    const float tiltT = (bird ? ClampF(m_crV.y / (250.0f * m_dpiScale), -1.0f, 1.0f) * 0.38f
                              : ClampF(m_crV.x / (260.0f * m_dpiScale), -1.0f, 1.0f) * 0.38f) + flapTilt;
    SpringStep(m_crTilt, m_crTiltV, tiltT, 11.0f, 0.62f, dt);

    m_crHeading = WrapPi(m_crHeading);
    m_crClock += dt;
    m_crTrHead = (m_crTrHead + 1) & 127;
    m_crTr[m_crTrHead] = m_crW;
    m_crTrT[m_crTrHead] = m_crClock;
}

// Flat solid piece, sampled 4x4 per pixel; `alpha` is only below 1 while a creature fades into the distance.
void Engine::FillPart(const CrPart& p, float alpha) {
    if (!m_bits || m_canvasSize <= 0 || alpha <= 0.002f) return;
    if (p.type != 2 && (p.a <= 1e-4f || p.b <= 1e-4f)) return;
    const int size = m_canvasSize;
    float bx0, bx1, by0, by1;
    if (p.type == 2) {
        bx0 = fminf(p.x[0], fminf(p.x[1], p.x[2]));
        bx1 = fmaxf(p.x[0], fmaxf(p.x[1], p.x[2]));
        by0 = fminf(p.y[0], fminf(p.y[1], p.y[2]));
        by1 = fmaxf(p.y[0], fmaxf(p.y[1], p.y[2]));
    } else {
        const float B = p.type == 1 ? p.a + p.b : fmaxf(p.a, p.b);
        bx0 = p.cx - B;
        bx1 = p.cx + B;
        by0 = p.cy - B;
        by1 = p.cy + B;
    }
    if (bx1 < 0.0f || by1 < 0.0f || bx0 > (float)size || by0 > (float)size) return;
    const int x0 = ClampI((int)floorf(bx0 - 1.0f), 0, size - 1), x1 = ClampI((int)ceilf(bx1 + 1.0f), 0, size - 1);
    const int y0 = ClampI((int)floorf(by0 - 1.0f), 0, size - 1), y1 = ClampI((int)ceilf(by1 + 1.0f), 0, size - 1);
    const float ca = cosf(p.rot), sa = sinf(p.rot);
    const float ia2 = 1.0f / (p.a * p.a), ib2 = 1.0f / (p.b * p.b), b2 = p.b * p.b;
    for (int y = y0; y <= y1; ++y) {
        uint32_t* row = m_bits + (size_t)y * size;
        for (int x = x0; x <= x1; ++x) {
            int n = 0;
            for (int sy = 0; sy < 4; ++sy) {
                for (int sx = 0; sx < 4; ++sx) {
                    const float qx = (float)x + ((float)sx + 0.5f) * 0.25f;
                    const float qy = (float)y + ((float)sy + 0.5f) * 0.25f;
                    bool in;
                    if (p.type == 2) {
                        const float d1 = (qx - p.x[1]) * (p.y[0] - p.y[1]) - (p.x[0] - p.x[1]) * (qy - p.y[1]);
                        const float d2 = (qx - p.x[2]) * (p.y[1] - p.y[2]) - (p.x[1] - p.x[2]) * (qy - p.y[2]);
                        const float d3 = (qx - p.x[0]) * (p.y[2] - p.y[0]) - (p.x[2] - p.x[0]) * (qy - p.y[0]);
                        const bool neg = d1 < 0.0f || d2 < 0.0f || d3 < 0.0f;
                        const bool pos = d1 > 0.0f || d2 > 0.0f || d3 > 0.0f;
                        in = !(neg && pos);
                    } else {
                        const float px = qx - p.cx, py = qy - p.cy;
                        const float lx = ca * px + sa * py;
                        const float ly = -sa * px + ca * py;
                        if (p.type == 0) {
                            in = lx * lx * ia2 + ly * ly * ib2 < 1.0f;
                        } else {
                            const float dx = fmaxf(fabsf(lx) - p.a, 0.0f);
                            in = dx * dx + ly * ly < b2;
                        }
                    }
                    n += in ? 1 : 0;
                }
            }
            if (n == 0) continue;
            const uint32_t a = (uint32_t)((float)n * 255.0f / 16.0f * alpha + 0.5f);
            if (a == 0) continue;
            BlendOver(row[x], a, p.r, p.g, p.bl);
        }
    }
}

void Engine::DrawCreature(int vix, int viy) {
    if (!m_crOn) return;
    const float alpha = ClampF(m_crAlpha, 0.0f, 1.0f);
    const float sc = m_crScale * 1.2f * m_dpiScale;
    if (alpha < 0.02f || sc < 0.05f) return;
    const int half = m_canvasSize / 2;
    const float bx = m_crW.x - (float)vix + (float)half;
    const float by = m_crW.y - (float)viy + (float)half;
    const float fx = m_crFaceS;
    const float tilt = m_crTilt * (fx >= 0.0f ? 1.0f : -1.0f);
    const float ct = cosf(tilt), st = sinf(tilt);
    const bool bird = m_crKind == 0;
    const float flap = sinf(m_crPhase);
    const float bob = bird ? -1.1f * fabsf(flap) : 1.6f * sinf(m_crPhase * 0.5f);
    auto at = [&](float lx, float ly, float& ox, float& oy) {
        const float mx = lx * fx * sc, my = (ly + bob) * sc;
        ox = bx + ct * mx - st * my;
        oy = by + st * mx + ct * my;
    };
    auto fill = [&](int type, float lx, float ly, float rotL, float a, float b, const uint8_t* c) {
        CrPart p;
        p.type = type;
        at(lx, ly, p.cx, p.cy);
        p.rot = tilt + (fx >= 0.0f ? rotL : -rotL);
        p.a = fmaxf(a * sc, 0.2f);
        p.b = fmaxf(b * sc, 0.2f);
        p.r = c[0];
        p.g = c[1];
        p.bl = c[2];
        FillPart(p, alpha);
    };
    auto tri = [&](float x1, float y1, float x2, float y2, float x3, float y3, const uint8_t* c) {
        CrPart p;
        p.type = 2;
        at(x1, y1, p.x[0], p.y[0]);
        at(x2, y2, p.x[1], p.y[1]);
        at(x3, y3, p.x[2], p.y[2]);
        p.r = c[0];
        p.g = c[1];
        p.bl = c[2];
        FillPart(p, alpha);
    };

    if (bird) {
        static const uint8_t kBody[3][3] = {{66, 170, 255}, {255, 208, 70}, {255, 120, 130}};
        static const uint8_t kWing[3][3] = {{34, 128, 235}, {255, 168, 40}, {232, 76, 100}};
        static const uint8_t kBeak[3] = {255, 140, 50}, kEye[3] = {40, 40, 56}, kWhite[3] = {255, 255, 255};
        static const uint8_t kBlush[3] = {255, 140, 150}, kAlert[3] = {255, 80, 90};
        const uint8_t* body = kBody[m_crVar];
        const uint8_t* wing = kWing[m_crVar];
        const float bSq = 1.0f + 0.06f * flap;                                    // plush squash & stretch with wingbeat
        const float tailWag = 0.8f * sinf(m_crPhase * 0.5f + 0.6f);
        tri(-5.0f, 0.0f, -10.4f, -2.6f + tailWag, -9.8f, 3.0f + tailWag, wing);   // bouncy tail
        fill(0, -1.0f, -5.8f - 0.3f * flap, -0.55f + 0.25f * flap, 2.0f, 1.15f, wing);  // cute head tuft
        fill(0, 0.2f, -6.2f - 0.25f * flap, -0.25f + 0.20f * flap, 1.5f, 0.95f, body);
        fill(0, 0.0f, 0.0f, 0.0f, 6.4f / sqrtf(bSq), 5.7f * bSq, body);           // plump bouncy body
        fill(0, -1.2f, 0.9f + 1.0f * flap, -0.35f - 1.02f * flap, 4.4f, 2.6f, wing);  // flapping wing
        tri(5.4f, -0.9f, 9.7f, 0.5f + 0.25f * flap, 5.4f, 2.0f, kBeak);           // cheerful beak
        fill(0, 1.3f, 2.1f, 0.0f, 1.5f, 1.2f, kBlush);                            // rosy cheek
        const bool scared = m_crMode == CR_FLEE || m_crAlert > 0.0f;
        if (scared) {
            const float jit = 0.28f * sinf(m_crT * 42.0f);
            fill(0, 2.7f, -1.7f, 0.0f, 2.3f, 2.3f, kWhite);                       // wide startled eye
            fill(0, 3.0f + jit, -1.6f + 0.2f * cosf(m_crT * 37.0f), 0.0f, 1.1f, 1.1f, kEye);
        } else if (m_crBlink > 0.25f) {
            fill(1, 2.7f, -1.6f, 0.0f, 1.1f, 0.35f, kEye);                        // cute blink!
        } else {
            fill(0, 2.7f, -1.7f, 0.0f, 1.25f, 1.25f, kEye);
            fill(0, 3.15f, -2.15f, 0.0f, 0.48f, 0.48f, kWhite);
        }
        if (m_crAlertPop > 0.03f) {                                               // bouncy comic "!"
            const float ap = MaxF(m_crAlertPop, 0.0f);
            const float jg = 0.14f * sinf(m_crT * 28.0f) * ap;
            fill(1, 0.0f, -14.2f - 2.0f * (ap - 1.0f), 1.5707963f + jg, 2.6f * ap, 1.15f * ap, kAlert);
            fill(0, 0.0f, -9.4f, 0.0f, 1.25f * ap, 1.25f * ap, kAlert);
        }
    } else {
        static const uint8_t kUp[3][3] = {{255, 128, 170}, {66, 170, 255}, {152, 118, 255}};
        static const uint8_t kLow[3][3] = {{255, 196, 46}, {46, 214, 166}, {255, 150, 60}};
        static const uint8_t kBodyC[3] = {70, 60, 100}, kAlert[3] = {255, 80, 90};
        // Hind wings trail fore wings slightly for a soft, fluttering ripple.
        const float flUp = 0.36f + 0.64f * (0.5f + 0.5f * cosf(m_crPhase));
        const float flLo = 0.40f + 0.60f * (0.5f + 0.5f * cosf(m_crPhase - 0.42f));
        for (int side = -1; side <= 1; side += 2) {
            const float sd = (float)side;
            fill(0, sd * 3.5f * flLo, 2.8f, 0.45f * sd, 3.9f * flLo, 3.1f, kLow[m_crVar]);
            fill(0, sd * 4.7f * flUp, -2.6f, -0.5f * sd, 5.5f * flUp, 4.1f, kUp[m_crVar]);
        }
        fill(1, 0.0f, 0.6f, 1.5707963f, 3.6f, 1.25f, kBodyC);                     // body
        fill(0, 0.0f, -4.5f, 0.0f, 1.65f, 1.65f, kBodyC);                         // cute head
        for (int side = -1; side <= 1; side += 2) {                               // antennae with bobbing tips
            const float sd = (float)side;
            const float antBob = 0.14f * sinf(m_crPhase + sd * 0.5f);
            fill(1, sd * 1.7f, -7.4f, -1.1f * sd + antBob, 2.2f, 0.42f, kBodyC);
            fill(0, sd * (2.75f + 0.25f * sinf(m_crPhase)), -9.2f + 0.2f * flap, 0.0f, 0.72f, 0.72f, kBodyC);
        }
        if (m_crAlertPop > 0.03f) {
            const float ap = MaxF(m_crAlertPop, 0.0f);
            const float jg = 0.14f * sinf(m_crT * 28.0f) * ap;
            fill(1, 0.0f, -15.2f - 2.0f * (ap - 1.0f), 1.5707963f + jg, 2.6f * ap, 1.15f * ap, kAlert);
            fill(0, 0.0f, -10.4f, 0.0f, 1.25f * ap, 1.25f * ap, kAlert);
        }
    }
}

// ---- idle antics ---------------------------------------------------------------------
// When the mouse has been left alone, the cursor plays near the real pointer. Every motion is a spring chasing a
// smooth target, so everything glides, anticipates, overshoots a little and settles. Seventeen playful acts (act 10
// uses the calm-sway default) play from a shuffled bag so all of them come round before any repeats. The moment the
// mouse is touched the cursor flies back to the real pointer in a hurry; a click brings it back almost at once.

static const float kActDur[kActCount] = {4.2f, 3.8f, 2.6f, 2.2f, 4.0f, 2.8f, 4.0f, 3.4f, 3.2f, 3.6f, 3.2f,
                                         5.6f, 8.2f, 8.2f, 13.0f, 3.8f, 4.6f};


// Smooth 0 -> 1 -> 0 window: rises over `ramp` seconds from `a`, falls over `ramp` seconds from `b`.
static inline float Window(float t, float a, float b, float ramp) {
    return Smooth01((t - a) / ramp) * (1.0f - Smooth01((t - b) / ramp));
}

void Engine::Pop(float dip, float vel) {
    if (m_rapidSwitch) return;
    m_popX = ClampF(m_popX - dip, -0.45f, 0.90f);
    m_popV = ClampF(m_popV + vel, -35.0f, 35.0f);
}

// Positive `amt` squashes along `axis` (and it bounces back); negative stretches.
void Engine::Squash(Vec2 axis, float amt) {
    if (m_rapidSwitch) return;
    m_morphAxis = axis;
    m_morphV = ClampF(m_morphV - amt, -35.0f, 35.0f);
}

// Keeps the cursor on the monitor the real pointer is on (and never pushes it away from a pointer at the edge).
Vec2 Engine::ClampAntic(int ix, int iy, Vec2 off) const {
    const float margin = 20.0f * m_dpiScale;
    for (size_t i = 0; i < m_monitors.size(); ++i) {
        const RECT& r = m_monitors[i];
        if (ix < r.left || ix >= r.right || iy < r.top || iy >= r.bottom) continue;
        off.x = ClampF(off.x, fminf(0.0f, (float)(r.left - ix) + margin), fmaxf(0.0f, (float)(r.right - ix) - margin));
        off.y = ClampF(off.y, fminf(0.0f, (float)(r.top - iy) + margin), fmaxf(0.0f, (float)(r.bottom - iy) - margin));
        break;
    }
    return off;
}

void Engine::StartAct() {
    if (m_crOn && m_crMode != CR_LEAVE) CrLeave();
    m_fxT[0] = m_fxT[1] = m_fxT[2] = m_fxT[3] = 0.0f;
    if (m_bagPos >= kActCount) {
        for (int i = 0; i < kActCount; ++i) m_bag[i] = i;
        for (int i = kActCount - 1; i > 0; --i) {
            const int j = ClampI((int)(Rand01() * (float)(i + 1)), 0, i);
            const int tmp = m_bag[i];
            m_bag[i] = m_bag[j];
            m_bag[j] = tmp;
        }
        if (m_bag[0] == m_actId) {  // never the same act twice in a row
            const int tmp = m_bag[0];
            m_bag[0] = m_bag[1];
            m_bag[1] = tmp;
        }
        m_bagPos = 0;
    }
    m_actId = m_bag[m_bagPos++];
    m_actT = 0.0f;
    m_actDur = kActDur[m_actId];
    m_actFired = 0;
    m_actSgn = Rand01() < 0.5f ? -1.0f : 1.0f;
    m_actAng = Rand01() * 2.0f * kPi;
    m_actP0 = DirOf(m_actAng);
    m_actP1 = DirOf(m_actAng + m_actSgn * (2.0f + Rand01() * 0.8f));
}

// Where the current act wants the cursor at time m_actT. `virt` is where the cursor is on screen now (for sparkles).
void Engine::EvalAct(AnticOut& o, Vec2 virt, float R) {
    const float t = m_actT;
    const float sg = m_actSgn;
    const bool spk = m_S.sparkleElsewhere;
    auto once = [&](int bit, bool cond) {
        if (!cond || (m_actFired & (1u << bit))) return false;
        m_actFired |= 1u << bit;
        return true;
    };
    switch (m_actId) {
        case 0: {  // float: a dreamy lazy figure of eight, nose leading along the glide
            const float env = Smooth01(t / 0.55f) * (1.0f - Smooth01((t - 3.65f) / 0.55f));
            o.tgt = Vec2{sinf(0.9f * t + m_actAng), 0.72f * sinf(1.35f * t + 2.1f * m_actAng)} * (R * 0.56f * env);
            o.rot = 0.0f;
            o.scl = 1.0f + 0.032f * BreathWave(1.8f * t) * env;
            o.stiff = 0.72f;
            o.rotStiff = 10.0f;
            o.faceMove = 1.0f;
            o.wrapRot = true;
            o.wag = 0.34f * env;
            o.wagHz = 2.1f;
            break;
        }
        case 1: {  // look around: inquisitive perks to one side, then the other, with a curious double-tilt
            const float wA = Window(t, 0.15f, 1.45f, 0.40f), wB = Window(t, 1.75f, 3.05f, 0.40f);
            const Vec2 lookDir = m_actP0 * wA + m_actP1 * wB;
            const float lookLen = Len(lookDir);
            const float perkWob = 0.09f * sinf(9.0f * (t - 0.35f)) * wA + 0.09f * sinf(9.0f * (t - 1.95f)) * wB;
            o.tgt = lookDir * (R * 0.32f);
            if (lookLen > 0.06f) {
                o.rot = WrapPi(atan2f(lookDir.y, lookDir.x) - m_leverAngle) * Smooth01(lookLen) + perkWob;
            }
            o.scl = 1.0f + 0.09f * (wA + wB);
            o.wag = 0.38f * (wA + wB);
            o.wagHz = 3.8f;
            o.rotStiff = 12.5f;
            o.faceMove = 0.65f;
            o.wrapRot = true;
            if (once(0, t >= 0.2f)) Pop(0.08f, 1.8f);
            if (once(1, t >= 1.8f)) Pop(0.08f, 1.8f);
            break;
        }
        case 2: {  // hop: three bouncy side-hops with crouch anticipation, floaty hang time, and happy tail wag
            const float T = 0.72f;
            const int n = (int)floorf(t / T);
            static const float hs[3] = {1.05f, 0.78f, 0.50f};
            if (n < 3) {
                const float u = t / T - (float)n;
                const float hopSg = (n & 1) ? -sg : sg;
                const float crouch = Window(u, 0.0f, 0.16f, 0.08f);
                const float airU = ClampF((u - 0.14f) / 0.74f, 0.0f, 1.0f);
                // Smooth asymmetric arc (snappy lift-off, floaty peak, brisk drop — never a stiff linear V).
                const float arc = (u > 0.14f && u < 0.88f) ? powf(sinf(kPi * airU), 0.78f) : 0.0f;
                const float hopH = ClampF(R * 0.34f, 14.0f * m_dpiScale, 38.0f * m_dpiScale) * hs[n];
                o.tgt = Vec2{hopSg * R * 0.14f * Smooth01(airU) * (1.0f - 0.35f * (float)n),
                             -hopH * arc + 4.0f * m_dpiScale * crouch};
                o.scl = 1.0f - 0.10f * crouch + 0.05f * arc;
                o.str = -0.18f * crouch + 0.14f * sinf(kPi * airU) * (u > 0.14f && u < 0.88f ? 1.0f : 0.0f);
                o.rot = 0.18f * hopSg * sinf(kPi * (airU - 0.15f)) * (u > 0.14f && u < 0.88f ? 1.0f : 0.0f);
                o.wag = 0.45f * arc;
                o.wagHz = 5.5f;
                if (once(10 + n, u >= 0.14f)) {
                    Squash({0.0f, 1.0f}, -2.4f);
                    Pop(0.05f, 1.5f);
                }
            }
            o.stiff = 3.2f;
            o.rotStiff = 14.0f;
            o.faceMove = 0.85f;
            o.wrapRot = true;
            for (int k = 0; k < 3; ++k) {
                if (once(k, t >= ((float)k + 0.88f) * T)) {
                    Squash({0.0f, 1.0f}, 3.0f - 0.5f * (float)k);
                    if (k == 2 && spk) SpawnSparkles(virt, 6, 0.8f, true);
                }
            }
            break;
        }
        case 3: {  // twirl: cheeky deep crouch, joyful high leap, silky 360 spin, bouncy landing & wag
            const float crouch = Window(t, 0.0f, 0.28f, 0.12f);
            const float airU = ClampF((t - 0.28f) / 1.05f, 0.0f, 1.0f);
            const float air = (t > 0.28f && t < 1.33f) ? powf(sinf(kPi * airU), 0.78f) : 0.0f;
            o.tgt = Vec2{0.0f, -R * 0.34f * air + 5.0f * m_dpiScale * crouch};
            o.scl = 1.0f - 0.15f * crouch + 0.07f * air;
            o.str = -0.18f * crouch + 0.12f * air;
            o.rot = sg * 2.0f * kPi * Smooth01(airU);
            o.wag = 0.55f * air + 0.45f * Window(t, 1.35f, 1.95f, 0.15f);
            o.wagHz = 6.0f;
            o.stiff = 2.6f;
            o.rotStiff = 15.0f;
            if (once(1, t >= 0.28f)) Pop(0.06f, 2.0f);
            if (once(0, t >= 1.33f)) {
                Squash({0.0f, 1.0f}, 3.4f);
                Pop(0.10f, 2.6f);
                if (spk) SpawnSparkles(virt, 11, 1.05f, true);
            }
            break;
        }
        case 4: {  // peek-a-boo: ducks away shyly, does a cheeky double-peek with a big silly wag
            const float hide = Window(t, 0.10f, 1.55f, 0.45f);
            const float peek1 = Window(t, 1.55f, 2.25f, 0.26f);
            const float peek2 = Window(t, 2.40f, 3.45f, 0.28f);
            const float peekWob = 0.18f * sinf(10.0f * (t - 2.45f)) * peek2;
            o.tgt = Vec2{sg * R * 0.96f, R * 0.12f} * hide +
                    Vec2{sg * R * 0.58f, -R * 0.06f} * peek1 +
                    Vec2{sg * R * 0.40f, -R * 0.14f} * peek2;
            o.scl = 1.0f - 0.24f * hide + 0.07f * peek1 + 0.14f * peek2;
            o.rot = 0.48f * sg * hide - 0.28f * sg * peek1 - 0.34f * sg * peek2 + peekWob;
            o.wag = 0.80f * peek2;
            o.wagHz = 6.5f;
            o.stiff = 1.35f;
            o.rotStiff = 13.5f;
            o.faceMove = 0.82f;
            o.wrapRot = true;
            if (once(0, t >= 1.58f)) Pop(0.08f, 2.0f);
            if (once(1, t >= 2.42f)) {
                Pop(0.13f, 3.0f);
                Squash({0.0f, 1.0f}, -2.4f);
                if (spk) SpawnSparkles(virt, 6, 0.8f, true);
            }
            break;
        }
        case 5: {  // dance: goofy bouncy groove with double-time hips, finishing in a joyful ta-da hop
            const float env = Smooth01(t / 0.28f) * (1.0f - Smooth01((t - 2.15f) / 0.38f));
            const float beat = 2.0f * kPi * 2.2f * t;
            const float exc = 1.0f + 0.35f * Smooth01(t / 2.0f);
            const float tada = Window(t, 2.12f, 2.58f, 0.16f);
            o.rot = 0.36f * sinf(beat) * env * exc + 0.12f * sg * tada;
            o.scl = 1.0f + 0.07f * sinf(2.0f * beat) * env + 0.12f * tada;
            o.str = 0.10f * sinf(2.0f * beat - 0.4f) * env + 0.16f * tada;
            o.tgt = Vec2{R * 0.15f * sinf(beat + 0.45f * kPi) * env,
                         -R * 0.11f * (0.5f + 0.5f * sinf(2.0f * beat)) * env - R * 0.24f * tada};
            o.stiff = 2.4f;
            o.rotStiff = 15.0f;
            o.wag = 0.90f * env + 0.65f * tada;
            o.wagHz = 6.5f;
            if (once(0, t >= 2.18f)) {
                Pop(0.15f, 3.6f);
                Squash({0.0f, 1.0f}, -2.8f);
                if (spk) SpawnSparkles(virt, 10, 1.05f, true);
            }
            break;
        }
        case 6: {  // orbit: swooping flower-petal orbit nose-first with gentle speed & radius breathing
            const float env = Smooth01(t / 0.55f) * (1.0f - Smooth01((t - 3.40f) / 0.60f));
            const float a = m_actAng + sg * (2.18f * t + 0.25f * sinf(2.6f * t));
            const float rad = R * (0.58f + 0.16f * sinf(3.3f * t)) * env;
            o.tgt = DirOf(a) * rad;
            o.rot = 0.0f;
            o.wag = 0.42f * env;
            o.wagHz = 4.2f;
            o.stiff = 1.65f;
            o.rotStiff = 15.0f;
            o.faceMove = 1.0f;
            o.wrapRot = true;
            break;
        }
        case 7: {  // stretch: crouch anticipation, luxurious yawn-tiptoe stretch, then smooth wet-dog shake
            const float prep = Window(t, 0.0f, 0.35f, 0.14f);
            const float w = Window(t, 0.32f, 1.85f, 0.60f);
            const float shakeEnv = (t > 2.10f) ? expf(-(t - 2.10f) / 0.38f) * Smooth01((t - 2.10f) / 0.08f) : 0.0f;
            o.str = -0.14f * prep + 0.34f * w;
            o.scl = 1.0f - 0.06f * prep + 0.06f * w;
            o.tgt = Vec2{0.0f, 4.0f * m_dpiScale * prep - R * 0.18f * w};
            o.rot = -0.12f * w + 0.26f * sinf(2.0f * kPi * 5.2f * (t - 2.10f)) * shakeEnv;
            o.wag = 0.90f * shakeEnv;
            o.wagHz = 9.0f;
            o.rotStiff = 18.0f;
            if (once(0, t >= 1.95f)) Pop(0.06f, 1.4f);
            break;
        }
        case 8: {  // zoomies: silly cat-wiggle wind-up, then three ultra-snappy rocket dashes with bouncy skids
            const float a1 = m_actAng, a2 = m_actAng + sg * 2.5f, a3 = m_actAng + sg * 4.6f;
            o.stiff = 4.5f;
            o.wrapRot = true;
            if (t < 0.55f) {
                const float k = Smooth01(t / 0.45f);
                const float wig = sinf(2.0f * kPi * 7.5f * t) * Smooth01(t / 0.15f);
                o.scl = 1.0f - 0.12f * k;
                o.str = -0.14f * k;
                o.tgt = DirOf(a1) * (-5.0f * m_dpiScale * k) + Vec2{-sinf(a1), cosf(a1)} * (2.6f * m_dpiScale * wig * k);
                o.rot = WrapPi(a1 - m_leverAngle) * Smooth01(t / 0.32f);
                o.jolt = 0.06f * k * wig;
                o.wag = 0.85f * k;
                o.wagHz = 9.5f;
                o.rotStiff = 15.0f;
            } else if (t < 1.12f) {
                o.tgt = DirOf(a1) * (R * 0.96f);
                o.rot = WrapPi(a1 - m_leverAngle);
                o.rotStiff = 22.0f;
                o.faceMove = 1.0f;
            } else if (t < 1.72f) {
                o.tgt = DirOf(a2) * (R * 0.88f);
                o.rot = WrapPi(a2 - m_leverAngle);
                o.rotStiff = 22.0f;
                o.faceMove = 1.0f;
            } else if (t < 2.32f) {
                o.tgt = DirOf(a3) * (R * 0.72f);
                o.rot = WrapPi(a3 - m_leverAngle);
                o.rotStiff = 22.0f;
                o.faceMove = 1.0f;
            } else {
                o.tgt = DirOf(a1) * (R * 0.12f * (1.0f - Smooth01((t - 2.32f) / 0.80f)));
                o.stiff = 1.6f;
                o.rotStiff = 14.0f;
                o.faceMove = 0.85f;
                o.wag = 0.35f * (1.0f - Smooth01((t - 2.35f) / 0.65f));
                o.wagHz = 4.0f;
            }
            const float starts[3] = {0.55f, 1.12f, 1.72f};
            const float angs[3] = {a1, a2, a3};
            for (int k = 0; k < 3; ++k) {
                if (once(k, t >= starts[k])) {
                    Squash(DirOf(angs[k]), -2.8f);  // juicy launch stretch
                    Pop(0.05f, 1.4f);
                }
                if (once(3 + k, t >= starts[k] + 0.34f)) {
                    Squash(DirOf(angs[k]), 3.2f);   // bouncy arrival squish
                    if (spk) SpawnSparkles(virt, 4, 0.7f, false);
                }
            }
            break;
        }
        case 9: {  // curious poke: cheeky head-tilt creep, smooth boop-boop lunges, tiny startled recoil hop
            const Vec2 d = DirOf(m_actAng);
            const float creep = Smooth01((t - 0.15f) / 1.25f) * (1.0f - Smooth01((t - 2.55f) / 0.85f));
            const float poke1 = Window(t, 1.52f, 1.88f, 0.14f);
            const float poke2 = Window(t, 2.02f, 2.38f, 0.14f);
            const float recoil = Window(t, 2.40f, 2.75f, 0.14f);
            const float reach = 0.45f * creep + 0.42f * poke1 + 0.48f * poke2 - 0.22f * recoil;
            o.tgt = d * (R * reach) + Vec2{0.0f, -6.0f * m_dpiScale * recoil};
            const float aimEnv = Smooth01(t / 0.42f) * (1.0f - Smooth01((t - 2.65f) / 0.55f));
            const float tilt = 0.22f * sinf(t * 4.5f) * Window(t, 0.3f, 1.45f, 0.3f);
            o.rot = WrapPi(m_actAng - m_leverAngle) * aimEnv + tilt;
            o.scl = 1.0f + 0.06f * (poke1 + poke2) + 0.08f * recoil;
            o.wag = 0.45f * Window(t, 0.5f, 1.5f, 0.3f);
            o.wagHz = 3.6f;
            o.rotStiff = 15.0f;
            o.wrapRot = true;
            o.faceMove = (t >= 2.60f) ? 0.9f : 0.0f;
            o.stiff = (t >= 1.50f && t < 2.55f) ? 4.2f : 1.15f;
            if (once(0, t >= 1.56f)) {
                Squash(d, -2.5f);
                Pop(0.05f, 1.2f);
            }
            if (once(1, t >= 2.06f)) {
                Squash(d, -2.7f);
                Pop(0.06f, 1.4f);
            }
            if (once(2, t >= 2.48f)) {
                Pop(0.10f, 2.4f);
                if (spk) SpawnSparkles(virt + d * (6.0f * m_dpiScale), 5, 0.85f, false);
            }
            break;
        }
        case 11: {  // rocket: comic countdown sputter, blasts off with cute exhaust puffs, figure-8 flight, bouncy landing
            const float tLift = 0.95f, tLand = 4.35f;
            float heading = -0.5f * kPi;  // up
            o.rotStiff = 16.0f;
            o.wrapRot = true;
            if (t < tLift) {
                const float k = Smooth01(t / tLift);
                o.rot = WrapPi(heading - m_leverAngle) * Smooth01(t / 0.42f);
                o.jolt = 0.055f * k * k * (sinf(2.0f * kPi * 17.0f * t) + 0.4f * sinf(2.0f * kPi * 26.0f * t));
                o.scl = 1.0f - 0.10f * k;
                o.str = -0.10f * k;
                if (t > 0.35f && t >= m_fxT[0]) {
                    m_fxT[0] = t + 0.08f;
                    m_fxTail |= 1;  // emitted from the cursor's exact rendered tail tip
                }
            } else if (t < tLand) {
                const float u = (t - tLift) * (2.0f * kPi / 3.4f);
                const float env = Smooth01((t - tLift) / 0.52f);
                heading = atan2f(-cosf(u), 1.1f * cosf(2.0f * u));
                o.tgt = Vec2{0.55f * sinf(2.0f * u), -sinf(u)} * (R * 0.92f * env);
                o.rot = WrapPi(heading - m_leverAngle);
                o.rotStiff = 18.0f;
                o.faceMove = 0.85f;
                o.stiff = 3.6f;
                if (once(0, true)) {  // lift-off!
                    Squash(DirOf(heading), -3.4f);
                    Pop(0.08f, 2.2f);
                }
                if (t >= m_fxT[0]) {
                    m_fxT[0] = t + 0.032f;
                    m_fxTail |= 2;  // exhaust flame emitted from exact rendered tail tip
                }
            } else {
                const float hopU = ClampF((t - tLand) / 0.35f, 0.0f, 1.0f);
                o.tgt = Vec2{0.0f, -8.0f * m_dpiScale * sinf(kPi * hopU) * (1.0f - hopU)};
                o.stiff = 2.2f;
                o.rotStiff = 10.0f;
                o.wag = 0.45f * Window(t, tLand, tLand + 0.8f, 0.18f);
                o.wagHz = 5.5f;
                if (once(1, true)) {
                    Squash({0.0f, 1.0f}, 3.4f);
                    Pop(0.10f, 2.5f);
                    if (spk) SpawnSparkles(virt, 9, 1.05f, true);
                }
            }
            break;
        }
        case 12:
        case 13: {  // chase: spots a butterfly (12) or a bird (13), double-take, cat butt-wiggle, bounds after it
            const int kind = (m_actId == 13) ? 0 : 1;
            const Vec2 real = virt - m_aOff;
            const float rc = ClampF(R * 2.0f, 90.0f * m_dpiScale, 220.0f * m_dpiScale);  // a chase needs room to run and to turn
            const float tEnd = 6.0f;
            if (once(0, true)) {
                CrSpawn(kind, CR_ARRIVE, real + m_actP0 * (rc + 60.0f * m_dpiScale), real + DirOf(m_actAng + sg * 0.7f) * (rc * 0.55f), real, rc);
            }
            const Vec2 toC = m_crW - virt;
            const float dC = Len(toC);
            const Vec2 dirC = dC > 1.0f ? toC * (1.0f / dC) : Vec2{1.0f, 0.0f};
            const float aimC = WrapPi(atan2f(dirC.y, dirC.x) - m_leverAngle);
            if (t < 1.0f) {
                const float look = Smooth01((t - 0.42f) / 0.42f);
                o.rot = aimC * look;
                o.rotStiff = 13.0f;
                o.wrapRot = true;
                o.scl = 1.0f + 0.08f * look;
                o.wag = 0.25f * look;
                o.wagHz = 3.5f;
                if (once(1, t >= 0.55f)) {
                    Pop(0.09f, 2.2f);
                    Squash({0.0f, 1.0f}, -1.6f);  // cute startled double-take
                }
            } else if (t < 1.75f) {  // crouches and butt-wiggles faster and faster like a cat ready to pounce
                const float k = Smooth01((t - 1.0f) / 0.34f);
                const float ramp = Smooth01((t - 1.0f) / 0.75f);
                o.scl = 1.0f - 0.13f * k;
                o.str = -0.14f * k;
                o.rot = aimC + 0.06f * ramp * sinf(2.0f * kPi * 7.0f * t);
                o.rotStiff = 17.0f;
                o.wrapRot = true;
                o.wag = 0.85f * Smooth01((t - 1.0f) / 0.35f);
                o.wagHz = 4.5f + 5.5f * ramp;
                o.tgt = dirC * (-4.5f * m_dpiScale * k) + Vec2{-dirC.y, dirC.x} * (2.2f * m_dpiScale * ramp * sinf(2.0f * kPi * 6.5f * t));
            } else if (t < tEnd) {  // the chase: smooth bounding gallop pointing along its path, wagging its tail
                if (once(2, true)) {
                    Squash(dirC, -3.4f);
                    Pop(0.06f, 1.6f);
                    CrFlee();
                    m_fxTail |= 4;  // cute puff of dust right behind the tail on pounce
                    if (spk) SpawnSparkles(virt, 5, 0.75f, false);
                }
                Vec2 chasePt = (m_crOn && m_crMode == CR_FLEE) ? CrTrail(0.13f) : (m_crOn ? m_crW : real);
                const Vec2 gapV = chasePt - m_crW;
                const float gl = Len(gapV);
                const float minGap = 22.0f * m_dpiScale;
                if (gl < minGap) {
                    const Vec2 back = gl > 0.5f ? gapV * (1.0f / gl) : DirOf(m_crHeading + kPi);
                    chasePt = m_crW + back * minGap;
                }
                // Rounded sinusoidal gallop wave instead of sharp V-cusp fabs(sin).
                const float gallop = 0.5f - 0.5f * cosf(2.0f * kPi * 3.1f * t);
                o.tgt = (chasePt - real) + Vec2{0.0f, -4.2f * m_dpiScale * gallop};
                o.rot = aimC;
                o.rotStiff = 20.0f;
                o.faceMove = 1.0f;
                o.wrapRot = true;
                o.wag = 0.65f;
                o.wagHz = 6.2f;
                o.scl = 1.0f + 0.045f * sinf(2.0f * kPi * 3.1f * t);
                o.stiff = 5.0f;
                m_crDartFlag = false;
                const float sp = Len(m_aVel);
                if (sp > 210.0f * m_dpiScale && t >= m_fxT[0]) {  // speed streaks right behind the tail
                    m_fxT[0] = t + 0.038f;
                    m_fxTail |= 8;
                }
                if (m_crOn && m_crMode == CR_FLEE && Len(m_crW - virt) < 36.0f * m_dpiScale && t >= m_fxT[3]) {  // a near miss
                    m_fxT[3] = t + 0.14f;
                    if (kind == 0) {  // a feather
                        static const uint8_t kFeather[3][3] = {{66, 170, 255}, {255, 208, 70}, {255, 120, 130}};
                        const uint8_t* c = kFeather[m_crVar];
                        EmitParticle(m_crW, Vec2{(Rand01() - 0.5f) * 50.0f, -10.0f + Rand01() * 20.0f}, 2, 3.0f, 0.9f, c[0], c[1], c[2],
                                     (Rand01() - 0.5f) * 6.0f, 40.0f, 1.2f, 14.0f);
                    } else {  // pollen
                        EmitParticle(m_crW, Vec2{(Rand01() - 0.5f) * 40.0f, (Rand01() - 0.5f) * 30.0f}, 0, 1.4f + Rand01() * 0.5f, 0.7f,
                                     255, 226, 120, 0.0f, -10.0f, 1.0f, 8.0f);
                    }
                }
            } else {  // it got away: the creature flies off, the cursor slumps & pants with a tiny sigh puff
                if (once(3, true)) {
                    CrLeave();
                    m_actP1 = m_aOff;
                }
                const float tt = t - tEnd;
                const float pantEnv = expf(-tt / 1.4f);
                o.tgt = m_actP1 + Vec2{0.0f, 4.0f * m_dpiScale * Smooth01(tt / 0.35f)};
                o.scl = 1.0f - 0.03f * Smooth01(tt / 0.4f) + 0.06f * BreathWave(2.0f * kPi * 3.8f * tt) * pantEnv;
                o.str = -0.08f * Smooth01(tt / 0.4f);
                o.rot = 0.20f * Smooth01(tt / 0.42f);
                o.rotStiff = 8.0f;
                o.wrapRot = true;
                o.wag = 0.28f * pantEnv;
                o.wagHz = 2.4f;
                if (once(4, t >= tEnd + 0.22f)) {
                    Pop(0.08f, 1.8f);
                    EmitParticle(virt + Vec2{8.0f * m_dpiScale, -4.0f * m_dpiScale}, Vec2{22.0f, -18.0f}, 3, 3.2f, 0.75f,
                                 205, 218, 240, 0.0f, -10.0f, 1.2f, 8.0f);
                    if (spk) SpawnSparkles(virt, 4, 0.8f, false);
                }
            }
            break;
        }
        case 14: {  // sleep: cozy yawn, curls up with organic breathing & snores until a creature pecks it awake
            const Vec2 real = virt - m_aOff;
            const float rc = ClampF(R * 0.9f, 45.0f * m_dpiScale, 120.0f * m_dpiScale);
            const float breathe = BreathWave(2.0f * kPi * 0.32f * t);
            const float wakeT = 10.0f;
            const float fall = Smooth01((t - 1.15f) / 1.25f) * (1.0f - Smooth01((t - wakeT) / 0.22f));
            const float yawn = Window(t, 0.12f, 0.95f, 0.40f);
            o.str = 0.24f * yawn - 0.14f * fall + 0.030f * breathe * fall;
            o.scl = 1.0f + 0.045f * yawn - 0.035f * fall + 0.038f * breathe * fall;
            o.rot = 0.56f * fall + 0.045f * breathe * fall - 0.14f * yawn;
            o.wrapRot = true;
            o.tgt = Vec2{0.0f, R * 0.07f * fall - 3.0f * m_dpiScale * yawn};
            o.stiff = 0.9f;
            const float dream = Window(t, 5.2f, 6.2f, 0.22f) + Window(t, 8.0f, 8.9f, 0.22f);
            o.wag = 0.52f * dream * fall;
            o.wagHz = 3.6f;
            for (int i = 0; i < 4; ++i) {  // Z z Z z, drifting up sleepily
                if (once(10 + i, t >= 2.8f + 1.5f * (float)i)) {
                    EmitParticle(virt + Vec2{12.0f * m_dpiScale, -10.0f * m_dpiScale}, Vec2{14.0f, -26.0f}, 5, 3.0f + 0.9f * (float)(i % 3), 2.3f, 120, 170, 255,
                                 0.4f, 0.0f, 0.5f, 12.0f);
                }
            }
            // a bird or butterfly flies over to wake it
            if (once(20, t >= 7.4f)) CrSpawn(sg > 0.0f ? 0 : 1, CR_COME, real + m_actP0 * (rc + 90.0f * m_dpiScale), real + Vec2{-24.0f * m_dpiScale, -30.0f * m_dpiScale}, real, rc);
            if (m_crOn && m_crMode == CR_COME) m_crHome = virt + Vec2{-24.0f * m_dpiScale, -30.0f * m_dpiScale};
            if (once(21, t >= wakeT)) {  // a peck: startled happy jump!
                Pop(0.18f, 4.4f);
                Squash({0.0f, 1.0f}, -3.4f);
                if (m_crOn) {
                    m_crMode = CR_HOVER;
                    m_crV.y -= 105.0f * m_dpiScale;  // cheerful hop
                }
                for (int i = 0; i < 3; ++i) {
                    EmitParticle(virt + Vec2{((float)i - 1.0f) * 8.0f * m_dpiScale, -10.0f * m_dpiScale},
                                 Vec2{((float)i - 1.0f) * 20.0f, -46.0f - (float)(i & 1) * 14.0f}, 4,
                                 3.2f + 0.8f * (float)(i == 1), 1.45f, 255, 107, 129, 0.0f, -14.0f, 0.8f, 10.0f);
                }
                if (spk) SpawnSparkles(virt, 9, 1.05f, true);
            }
            if (t > wakeT) {  // happy startled hop + double tail wag
                o.tgt = o.tgt + Vec2{0.0f, -12.0f * m_dpiScale * Window(t, wakeT, wakeT + 0.45f, 0.16f)};
                o.wag = 0.85f * Window(t, wakeT + 0.05f, wakeT + 1.65f, 0.18f);
                o.wagHz = 6.2f;
            }
            if (once(22, t >= 11.8f)) CrLeave();
            break;
        }
        case 15: {  // sneeze: escalating a-a-a... puffy swell... CHOO! with smooth exponential shiver
            const Vec2 d = DirOf(m_actAng);
            const float build = Smooth01((t - 0.1f) / 1.15f) * (1.0f - Smooth01((t - 1.32f) / 0.07f));
            const float aaa = 0.07f * (Window(t, 0.35f, 0.60f, 0.12f) + 1.5f * Window(t, 0.82f, 1.10f, 0.12f));
            o.rot = -0.34f * build + 0.50f * Window(t, 1.35f, 1.56f, 0.07f) - aaa;
            o.scl = 1.0f + 0.10f * build;
            o.str = 0.24f * build - 0.14f * Window(t, 1.35f, 1.55f, 0.06f);
            if (once(0, t >= 0.42f)) Pop(0.05f, 1.2f);
            if (once(1, t >= 0.88f)) Pop(0.07f, 1.6f);
            if (once(2, t >= 1.35f)) {  // CHOO!
                Squash(d, 3.6f);
                Pop(0.16f, 3.6f);
                for (int i = 0; i < 9; ++i) {
                    const Vec2 v = DirOf(m_actAng + (Rand01() - 0.5f) * 0.95f) * (155.0f + Rand01() * 185.0f);
                    EmitParticle(virt + d * (6.0f * m_dpiScale), v, i >= 6 ? 3 : 0, i >= 6 ? 2.6f : 1.5f + Rand01() * 1.4f, 0.55f + Rand01() * 0.32f,
                                 140, 210, 255, 0.0f, 250.0f, 1.6f, 0.0f);
                }
            }
            const float recoil = (t >= 1.35f) ? expf(-(t - 1.35f) / 0.36f) : 0.0f;
            o.tgt = (t >= 1.35f) ? d * (-R * 0.38f * recoil) : d * (-R * 0.06f * build);
            o.stiff = (t >= 1.35f && t < 1.8f) ? 5.0f : 1.1f;
            const float shiv = (t > 1.55f) ? expf(-(t - 1.55f) / 0.42f) * Smooth01((t - 1.55f) / 0.08f) : 0.0f;
            o.jolt = 0.12f * sinf(2.0f * kPi * 5.8f * (t - 1.55f)) * shiv;
            if (once(3, t >= 2.55f)) {
                Pop(0.05f, 1.4f);  // cute little after-sniff!
                Squash({0.0f, 1.0f}, -1.4f);
            }
            break;
        }
        case 16: {  // blows bubbles: cute cheek-puff inhale before every single bubble
            static const uint8_t kB[3][3] = {{120, 200, 255}, {255, 150, 200}, {110, 225, 180}};
            float puff = 0.0f;
            for (int i = 0; i < 5; ++i) {
                const float bt = 0.80f + 0.56f * (float)i;
                puff += Window(t, bt - 0.30f, bt, 0.14f);
            }
            o.scl = 1.0f + 0.09f * ClampF(puff, 0.0f, 1.0f);
            o.str = -0.06f * ClampF(puff, 0.0f, 1.0f);
            o.rot = 0.11f * sinf(2.3f * t) + 0.08f * ClampF(puff, 0.0f, 1.0f);
            o.wag = 0.25f;
            o.wagHz = 2.6f;
            o.rotStiff = 8.5f;
            o.faceMove = 0.6f;
            o.wrapRot = true;
            o.tgt = Vec2{sinf(1.2f * t), 0.45f * sinf(1.7f * t)} * (R * 0.13f);
            for (int i = 0; i < 5; ++i) {
                if (once(i, t >= 0.80f + 0.56f * (float)i)) {
                    Pop(0.08f, 1.8f);
                    Squash({1.0f, 0.0f}, -1.6f);
                    const uint8_t* c = kB[i % 3];
                    EmitParticle(virt + Vec2{9.0f * m_dpiScale, -6.0f * m_dpiScale},
                                 Vec2{20.0f + Rand01() * 22.0f, -34.0f - Rand01() * 24.0f}, 3,
                                 4.4f + Rand01() * 3.8f, 2.1f + Rand01() * 0.7f, c[0], c[1], c[2],
                                 0.0f, -10.0f, 0.65f, 14.0f);
                }
            }
            break;
        }
        default: {  // calm sway: a cozy quiet moment with organic breathing and gentle tail swish
            o.tgt = Vec2{sinf(1.3f * t), 0.55f * sinf(0.87f * t + 0.4f)} * (R * 0.13f);
            o.rot = 0.16f * sinf(1.3f * t + 0.5f);
            o.rotStiff = 8.0f;
            o.faceMove = 0.6f;
            o.wrapRot = true;
            o.scl = 1.0f + 0.036f * BreathWave(2.0f * kPi * 0.45f * t);
            o.stiff = 0.8f;
            o.wag = 0.34f;
            o.wagHz = 2.1f;
            break;
        }
    }
}

// ---- per frame -------------------------------------------------------------------

void Engine::Frame(float dt, ULONGLONG nowMs) {
    m_idleHint = false;
    m_idleTimeoutMs = kIdleWaitMs;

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
            Wh_Log(L"Magnification API reloaded.");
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

    // ---- live monitor DPI & Windows pointer size ----
    if (!m_active || ix != m_lastIx || iy != m_lastIy || nowMs - m_tMonDpi > 250) {
        m_tMonDpi = nowMs;
        const UINT curDpi = MonitorDpiAt(ix, iy);
        if (curDpi != m_lastDpi) {
            m_lastDpi = curDpi;
            m_dpiScale = ClampF((float)curDpi / 96.0f, 0.5f, 4.0f);
            RefreshMonitors();
            m_tMon = nowMs;
            m_forceRaster = true;
        }
    }
    const int curWantPx = PointerPxForDpi(m_lastDpi, m_basePointerSize);
    const bool dpiPxChanged = (m_lastPointerPx != 0 && curWantPx != m_lastPointerPx);
    if (dpiPxChanged) {
        m_lastPointerPx = curWantPx;
        m_forceRaster = true;
        m_fadeImg.reset();
    }

    // ---- what is the system showing, after filtering out flicker? ----
    // Cursors are keyed by (picture, target DPI pixel size), so apps that re-create the same cursor on every
    // mouse move do not look like a change, while moving across mixed-DPI monitors updates size immediately.
    const HCURSOR obsHandle = showing ? ci.hCursor : nullptr;
    uint64_t obsKey = 0;
    if (obsHandle) {
        CursorImagePtr obsImg = GetCursorImage(obsHandle, nowMs, curWantPx);
        obsKey = obsImg ? obsImg->contentId : (0x8000000000000000ULL ^ (uint64_t)(uintptr_t)obsHandle);
    }
    const bool stablePxChanged = (m_lastStablePx != 0 && curWantPx != m_lastStablePx);
    if (stablePxChanged) m_stableInit = false;  // bypass debounce when DPI size changes
    bool pending = false;
    const uint64_t stableKey = ResolveStable(nowMs, obsKey, obsHandle, pending);
    m_lastStablePx = curWantPx;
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
            m_lastBlocker = blocker;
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
    CursorImagePtr img = GetCursorImage(stable, nowMs, curWantPx);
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
        m_lastActivityMs = nowMs;
        m_cInit = false;
        m_prevValid = false;
        m_forceRaster = true;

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
            m_appearSign = -m_appearSign;
            m_popX = -0.34f;
            m_popV = 6.2f;
            m_omega = ClampF(m_omega + m_appearSign * 2.8f, -55.0f, 55.0f);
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
    m_leverAngle = atan2f(-r0.y, -r0.x);  // from the body back towards the tip: the way the pointer "points"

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
    // pixels (apps that re-create their cursor on every mouse move) or a DPI resize is deliberately not a switch.
    const bool dpiSizeSwap = dpiPxChanged || stablePxChanged;
    const bool handleSwitched = (m_curImg != nullptr) && !dpiSizeSwap && (contentChanged || kind != prevKind);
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
            float floatBoost = 1.0f;
            float tiltKick = 3.8f;
            Vec2 axis = d0;

            if (kind == CursorKind::IBeam) {
                // Typing cursor: sleek vertical stretch + buoyant pop around the pinned caret point.
                axis = {0.0f, 1.0f};
                popStart = -0.22f;
                popBoost = 6.6f;
                morphStart = -0.20f;
                morphBoost = 6.6f;
                floatBoost = 1.2f;
                tiltKick = 4.2f;
            } else if (kind == CursorKind::Hand) {
                // Link pointer: extra-lively bouncy stretch & pop around the exact fingertip.
                axis = {0.22f, 0.975f};
                popStart = -0.22f;
                popBoost = 7.2f;
                morphStart = -0.16f;
                morphBoost = 5.8f;
                floatBoost = 1.25f;
                tiltKick = 5.2f;
            } else if (IsResizeKind(kind)) {
                // Resize arrows: elastic accordion pop along the resize direction.
                axis = ResizeAxis(kind);
                popStart = -0.18f;
                popBoost = 6.2f;
                morphStart = -0.22f;
                morphBoost = 6.8f;
                floatBoost = 0.85f;
                tiltKick = 3.2f;
            } else if (kind == CursorKind::SizeAll) {
                axis = {0.0f, 1.0f};
                popStart = -0.22f;
                popBoost = 6.8f;
                morphStart = -0.14f;
                morphBoost = 4.6f;
                floatBoost = 1.1f;
                tiltKick = 3.8f;
            } else if (kind == CursorKind::No) {
                axis = {1.0f, 0.0f};
                popStart = -0.18f;
                popBoost = 6.2f;
                morphStart = -0.14f;
                morphBoost = 5.2f;
                floatBoost = 0.9f;
                tiltKick = 5.0f;
            } else if (kind == CursorKind::Cross) {
                axis = {0.0f, 1.0f};
                popStart = -0.20f;
                popBoost = 6.0f;
                morphStart = -0.12f;
                morphBoost = 4.5f;
                floatBoost = 0.9f;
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
                // Keep the tip pinned 1:1 to the real hotspot: route buoyant float energy into pop & stretch.
                const float fAdd = MinF(effSwFloat, 2.5f) * floatBoost * swSpd * jitterScale;
                m_popV = ClampF(m_popV + 1.8f * fAdd, -35.0f, 35.0f);
                m_morphV = ClampF(m_morphV + 1.4f * fAdd, -35.0f, 35.0f);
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
            fadeT = Smooth01(e);  // start smoothly from 0 with quintic C2 easing (no frame-0 jump)
        }
    }

    // ---- canvas padding inputs (also cap how big shake-to-find may grow) ----
    const float imgRadius = MaxF(img->radius, fadeActive ? m_fadeImg->radius : 0.0f);
    const float dpiBlurScale = ClampF(m_dpiScale, 1.0f, 1.5f);
    const int blurPad = (m_S.motionBlur && m_S.motionBlurAmount > 0.001f)
                            ? (int)ceilf(ClampF(48.0f * m_S.motionBlurAmount * dpiBlurScale, 0.0f, 128.0f))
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

    // Smooth spring hold blend for grab/resize/crosshair interactions.
    const float holdTarget = leftHeld ? 1.0f : 0.0f;
    SpringStep(m_holdBlend, m_holdBlendV, holdTarget, 18.0f, holdTarget > m_holdBlend ? 0.65f : 0.58f, dt);
    if (holdTarget == 0.0f && fabsf(m_holdBlend) < 0.002f && fabsf(m_holdBlendV) < 0.02f) {
        m_holdBlend = 0.0f;
        m_holdBlendV = 0.0f;
    } else if (holdTarget == 1.0f && fabsf(m_holdBlend - 1.0f) < 0.002f && fabsf(m_holdBlendV) < 0.02f) {
        m_holdBlend = 1.0f;
        m_holdBlendV = 0.0f;
    }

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
                if (vn > 1300.0f && m_S.sparkleElsewhere && live > 0.01f) {
                    // slammed into the edge of the screen: a burst of confetti bounces back off it
                    SpawnSparkles(pos, 6 + (int)ClampF((vn - 1300.0f) / 600.0f, 0.0f, 6.0f), 0.8f + ClampF(vn / 5000.0f, 0.0f, 0.9f),
                                  false, n * -1.0f, 0.95f);
                }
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
                    if (m_S.sparklePop && ev.button < 2 && live > 0.01f) SpawnSparkles(pos, 7, 1.0f, false);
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
                    if (isDown && m_S.sparklePop && b < 2 && live > 0.01f) SpawnSparkles(pos, 7, 1.0f, false);
                }
            }
        }
    }

    // ---- press depth: buoyant spring sinks smoothly while held and rebounds playfully on release ----
    {
        const bool down = m_pollBtnDown[0] || m_pollBtnDown[1];
        const bool pressKind = kind == CursorKind::Normal || kind == CursorKind::Hand || kind == CursorKind::No;
        const float target = (down && pressKind) ? 1.0f : 0.0f;
        const float pw = target > m_press ? 22.0f : 17.0f;
        const float pz = target > m_press ? 0.64f : 0.48f;  // firm settle on press, cute elastic rebound on release
        SpringStep(m_press, m_pressV, target, pw, pz, dt, 24.0f);
        m_press = ClampF(m_press, -0.35f, 1.25f);
        if (target == 0.0f && fabsf(m_press) < 0.002f && fabsf(m_pressV) < 0.03f) {
            m_press = 0.0f;
            m_pressV = 0.0f;
        } else if (target == 1.0f && fabsf(m_press - 1.0f) < 0.002f && fabsf(m_pressV) < 0.03f) {
            m_press = 1.0f;
            m_pressV = 0.0f;
        }
    }
    const float pressGain = ClampF(m_S.pressDepth * live, 0.0f, 2.0f);

    // ---- shake to find: quick back-and-forth wiggles make the cursor swell so it is easy to spot ----
    if (m_S.shakeToFind && !m_dizzyOn) {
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
        m_turnCount = 0;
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

    // ---- fun extras (every one of these is opt-in) ----
    float funAngle = 0.0f;       // extra visual rotation around the hotspot (the tip never moves)
    float funScale = 1.0f;       // extra visual scale around the hotspot
    float dragStretchE = 0.0f;   // extra stretch along the travel direction
    float dragTorqueMul = 1.0f;  // heavier pendulum swing while dragging
    float chargeSquash = 0.0f;   // axial compression while holding to charge
    bool funAnimating = false;   // dizzy spin, heavy drag, hold-to-charge or idle antics is changing the picture
    int vix = ix, viy = iy;      // where the cursor is drawn (differs from the real pointer only during idle antics)
    Vec2 aFrac = {0.0f, 0.0f};   // sub-pixel part of that, drawn by the rasterizer so slow floating stays smooth
    bool napAnimating = false;   // only the breathing / nap settle is running (slow tick is enough)
    const bool sparkAlive = UpdateSparkles(dt);
    {
        const bool anyDownNow = m_pollBtnDown[0] || m_pollBtnDown[1] || m_pollBtnDown[2];
        const float spdNow = Len(m_velF);
        bool activity = ix != m_lastIx || iy != m_lastIy || anyDownNow;
        for (int b = 0; b < 3; ++b) {
            if (m_lastBtnEventMs[b] != 0 && nowMs - m_lastBtnEventMs[b] < 300) activity = true;
        }
        if (m_lastScrollMs != 0 && nowMs - m_lastScrollMs < 300) activity = true;
        if (activity) m_lastActivityMs = nowMs;

        m_tailAmp = 0.0f;
        m_fxTail = 0;

        // -- idle antics: left alone, the cursor plays near the pointer; touch the mouse and it flies back --
        bool anticsOwnsIdle = false;
        if (m_S.idleAntics && live > 0.01f) {
            const bool kindOk = kind == CursorKind::Normal || kind == CursorKind::Hand;
            const ULONGLONG still = nowMs - m_lastActivityMs;
            bool urgent = anyDownNow || (m_lastScrollMs != 0 && nowMs - m_lastScrollMs < 300);
            for (int b = 0; b < 3; ++b) {
                if (m_lastBtnEventMs[b] != 0 && nowMs - m_lastBtnEventMs[b] < 300) urgent = true;
            }
            const float R = m_S.anticsDist * m_dpiScale;
            anticsOwnsIdle = kindOk && still < m_S.afkDelayMs + kAnticsMaxMs;

            // transitions
            if (activity || !kindOk) {
                if (m_apPhase == AP_PLAY || m_apPhase == AP_SETTLE) {
                    m_apPhase = AP_RETURN;
                    if (m_crOn && m_crMode != CR_LEAVE) CrLeave();  // the creature flies off and fades
                    if (m_actId == 14 && m_actT > 2.0f && m_actT < 10.0f) Pop(0.14f, 3.2f);  // startled awake
                    m_retDist = Len(m_aOff);
                    if (m_retDist > 8.0f * m_dpiScale) {
                        m_retDir = m_aOff * (-1.0f / m_retDist);
                        Squash(m_retDir, -2.4f * ClampF(m_retDist / R, 0.2f, 1.0f));  // stretches along the flight
                        if (m_S.sparkleElsewhere) SpawnSparkles(pos + m_aOff, 3, 0.5f, false);
                    }
                }
                if (m_apPhase == AP_RETURN) m_retSnap = urgent;
            } else if (m_apPhase == AP_HOME && still >= m_S.afkDelayMs && still < m_S.afkDelayMs + kAnticsMaxMs) {
                m_apPhase = AP_PLAY;
                m_aTime = 0.0f;
                StartAct();
                Pop(0.05f, 1.2f);
            } else if (m_apPhase == AP_PLAY && still >= m_S.afkDelayMs + kAnticsMaxMs) {
                m_apPhase = AP_SETTLE;  // time for a rest
                if (m_crOn && m_crMode != CR_LEAVE) CrLeave();
            }

            // targets and spring stiffness for this phase (slewed smoothly so act changes never jerk)
            AnticOut o;
            float tgtOmega = 5.5f, tgtZeta = 0.66f, tgtRotW = 12.0f;
            if (m_apPhase == AP_PLAY) {
                m_aTime += dt;
                if (m_actId < 0 || m_actT >= m_actDur) StartAct();
                m_actT += dt;
                EvalAct(o, pos + m_aOff, R);
                // organic layered idle float underneath everything (non-commensurate frequencies)
                o.tgt = o.tgt + Vec2{sinf(1.73f * m_aTime + 1.0f) * 0.75f + sinf(2.91f * m_aTime) * 0.25f,
                                     sinf(2.27f * m_aTime) * 0.75f + cosf(1.31f * m_aTime) * 0.25f} * (R * 0.042f);
                o.rot += 0.035f * sinf(1.13f * m_aTime);
                o.tgt = ClampAntic(ix, iy, o.tgt);
                tgtOmega = 5.5f * o.stiff;
                if (o.rotStiff > 0.0f) tgtRotW = o.rotStiff;
            } else if (m_apPhase == AP_RETURN) {
                // in a hurry (playful overshoot), or nearly instantly when a button is involved
                tgtOmega = m_retSnap ? 55.0f : 19.5f;
                tgtZeta = m_retSnap ? 1.0f : 0.52f;
                tgtRotW = m_retSnap ? 40.0f : 24.0f;
                o.faceMove = m_retSnap ? 0.0f : 1.0f;
                o.wrapRot = true;
            } else if (m_apPhase == AP_SETTLE) {
                tgtOmega = 3.2f;
                tgtZeta = 0.92f;
                tgtRotW = 7.5f;
                o.faceMove = 0.5f;
                o.wrapRot = true;
            }
            const float slewK = 1.0f - expf(-dt / (m_apPhase == AP_RETURN ? 0.02f : 0.14f));
            m_aOmegaCur += (tgtOmega - m_aOmegaCur) * slewK;
            m_aZetaCur += (tgtZeta - m_aZetaCur) * slewK;
            m_aRotWCur += (tgtRotW - m_aRotWCur) * slewK;
            const float omega = m_aOmegaCur, zeta = m_aZetaCur, rotW = m_aRotWCur;

            const bool engaged = m_apPhase != AP_HOME || m_aOff.x != 0.0f || m_aOff.y != 0.0f || m_aVel.x != 0.0f ||
                                 m_aVel.y != 0.0f || m_aRot != 0.0f || m_aRotV != 0.0f || m_aScl != 1.0f ||
                                 m_aSclV != 0.0f || m_aStr != 0.0f || m_aStrV != 0.0f ||
                                 m_aMotionStr != 0.0f || m_aMotionStrV != 0.0f ||
                                 m_aWagAmp != 0.0f || m_aWagAmpV != 0.0f;
            if (engaged) {
                // Smooth the velocity used for pointing so tiny bob/hop oscillations don't jitter the nose.
                const float hAlpha = 1.0f - expf(-dt / 0.035f);
                m_aMoveVel = m_aMoveVel + (m_aVel - m_aMoveVel) * hAlpha;
                const float mvSpd = Len(m_aMoveVel);
                const float vLo = (m_apPhase == AP_RETURN) ? (18.0f * m_dpiScale) : MaxF(10.0f * m_dpiScale, R * 0.14f);
                const float vSpan = (m_apPhase == AP_RETURN) ? (55.0f * m_dpiScale) : MaxF(28.0f * m_dpiScale, R * 0.45f);
                if (mvSpd > vLo * 0.6f) {
                    const float tgtAng = atan2f(m_aMoveVel.y, m_aMoveVel.x);
                    if (!m_aMoveAngValid) {
                        m_aMoveAng = tgtAng;
                        m_aMoveAngValid = true;
                    } else {
                        m_aMoveAng += WrapPi(tgtAng - m_aMoveAng) * (1.0f - expf(-dt / 0.030f));
                    }
                }
                const float faceBlend = (m_aMoveAngValid && o.faceMove > 0.0f)
                                            ? o.faceMove * Smooth01((mvSpd - vLo) / vSpan)
                                            : 0.0f;
                float rotTarget = o.rot;
                if (o.wrapRot || faceBlend > 0.001f) {
                    float rawT = o.rot;
                    if (m_aMoveAngValid && faceBlend > 0.001f) {
                        const float moveT = o.rot + WrapPi((m_aMoveAng - m_leverAngle) - o.rot);
                        rawT = o.rot + (moveT - o.rot) * faceBlend;
                    }
                    rotTarget = m_aRot + WrapPi(rawT - m_aRot);
                }

                const float rotZeta = faceBlend > 0.15f ? 0.58f : 0.64f;
                SpringStep2(m_aOff, m_aVel, o.tgt, omega, zeta, dt);
                SpringStep(m_aRot, m_aRotV, rotTarget, rotW, rotZeta, dt);
                SpringStep(m_aScl, m_aSclV, o.scl, 14.5f, 0.54f, dt);

                // a full turn is the same picture: when an unwrapped spin target jumps back from 2*pi to 0, don't unwind
                if (!o.wrapRot && faceBlend <= 0.001f) {
                    if (m_aRot - o.rot > kPi) m_aRot -= 2.0f * kPi;
                    else if (m_aRot - o.rot < -kPi) m_aRot += 2.0f * kPi;
                }
                SpringStep(m_aStr, m_aStrV, o.str, 13.0f, 0.58f, dt);
                m_aStr = ClampF(m_aStr, -0.35f, 0.55f);

                // stretch along the motion direction with elastic follow-through
                const float sp = Len(m_aVel);
                if (sp > 40.0f * m_dpiScale) {
                    const float w = 1.0f - expf(-dt / 0.055f);
                    const Vec2 nd = m_aDir * (1.0f - w) + m_aVel * (w / sp);
                    const float nl = Len(nd);
                    if (nl > 1e-4f) m_aDir = nd * (1.0f / nl);
                }
                const float mStrT = 0.34f * Smooth01((sp - 55.0f * m_dpiScale) / (580.0f * m_dpiScale));
                SpringStep(m_aMotionStr, m_aMotionStrV, mStrT, 15.0f, 0.58f, dt);
                m_aMotionStr = ClampF(m_aMotionStr, -0.15f, 0.50f);
                funAngle += m_aRot + ClampF(m_aVel.x / (800.0f * m_dpiScale), -1.0f, 1.0f) * 0.26f * (1.0f - faceBlend) + o.jolt;
                funScale *= m_aScl;

                // tail wag: spring-eased wave amplitude along the tail only
                SpringStep(m_aWagAmp, m_aWagAmpV, o.wag, 12.0f, 0.62f, dt);
                m_aWagAmp = ClampF(m_aWagAmp, 0.0f, 1.35f);
                m_aWagPhase += 2.0f * kPi * o.wagHz * dt;
                if (m_aWagPhase > 2.0f * kPi) m_aWagPhase -= 2.0f * kPi * floorf(m_aWagPhase / (2.0f * kPi));
                m_tailAmp = m_aWagAmp * 3.2f * m_dpiScale;
                m_tailPhase = m_aWagPhase;

                // arrived
                if ((m_apPhase == AP_RETURN || m_apPhase == AP_SETTLE) && Len(m_aOff) < 1.2f * m_dpiScale && Len(m_aVel) < 80.0f * m_dpiScale) {
                    const bool hurried = m_apPhase == AP_RETURN && !m_retSnap && m_retDist > 24.0f * m_dpiScale;
                    m_aOff = {0.0f, 0.0f};
                    m_aVel = {0.0f, 0.0f};
                    m_aMoveVel = {0.0f, 0.0f};
                    m_aMoveAngValid = false;
                    m_apPhase = AP_HOME;
                    if (hurried) {  // skids to a stop on the pointer
                        Squash(m_retDir, 2.6f);
                        Pop(0.08f, 2.0f);
                    }
                }
                if (m_apPhase == AP_HOME) {  // tidy up the tiny remainders
                    m_aRot = WrapPi(m_aRot);
                    if (fabsf(m_aRot) < 0.003f && fabsf(m_aRotV) < 0.05f) m_aRot = m_aRotV = 0.0f;
                    if (fabsf(m_aScl - 1.0f) < 0.002f && fabsf(m_aSclV) < 0.05f) {
                        m_aScl = 1.0f;
                        m_aSclV = 0.0f;
                    }
                    if (fabsf(m_aStr) < 0.002f && fabsf(m_aStrV) < 0.03f) m_aStr = m_aStrV = 0.0f;
                    if (fabsf(m_aMotionStr) < 0.002f && fabsf(m_aMotionStrV) < 0.03f) m_aMotionStr = m_aMotionStrV = 0.0f;
                    if (fabsf(m_aWagAmp) < 0.004f && fabsf(m_aWagAmpV) < 0.03f) m_aWagAmp = m_aWagAmpV = 0.0f;
                    m_aMoveVel = {0.0f, 0.0f};
                    m_aMoveAngValid = false;
                }
                const Vec2 rounded = {floorf(m_aOff.x + 0.5f), floorf(m_aOff.y + 0.5f)};
                vix = ix + (int)rounded.x;
                viy = iy + (int)rounded.y;
                aFrac = m_aOff - rounded;
                funAnimating = true;
            }
        } else if (m_apPhase != AP_HOME || m_aOff.x != 0.0f || m_aOff.y != 0.0f || m_aRot != 0.0f || m_aScl != 1.0f ||
                   m_aStr != 0.0f || m_aMotionStr != 0.0f || m_aWagAmp != 0.0f) {
            m_apPhase = AP_HOME;
            m_aOff = {0.0f, 0.0f};
            m_aVel = {0.0f, 0.0f};
            m_aMoveVel = {0.0f, 0.0f};
            m_aMoveAngValid = false;
            m_aRot = m_aRotV = m_aSclV = m_aStr = m_aStrV = m_aMotionStr = m_aMotionStrV = 0.0f;
            m_aScl = 1.0f;
            m_aWagAmp = m_aWagAmpV = 0.0f;
            m_forceRaster = true;
        }

        // creatures keep going after the act that called them (a bird flying away is never cut off), and only
        // fly off if antics are switched off
        if (!m_S.idleAntics && m_crOn && m_crMode != CR_LEAVE) CrLeave();
        if (m_crOn) {
            UpdateCreature(dt, pos + m_aOff);
            funAnimating = true;
        }

        // -- idle breathing and nap --
        if (m_S.idleNap && live > 0.01f) {
            const ULONGLONG still = nowMs - m_lastActivityMs;
            const bool tiltKind = kind == CursorKind::Normal || kind == CursorKind::Hand;
            float breathTarget = 0.0f, napTarget = 0.0f;
            if (!activity && !m_appearing && !anticsOwnsIdle && still >= m_S.afkDelayMs) {
                if (still < m_S.afkDelayMs + kNapBreatheMs) {
                    breathTarget = 1.0f;
                } else if (tiltKind) {
                    napTarget = 1.0f;
                }
            }
            if (!activity && (m_breathAmp > 0.1f || m_napBlend > 0.1f)) m_napEngaged = true;
            if (activity && m_napEngaged) {
                // Perk up with a cute pop and alternating greeting tilt wiggle.
                m_napEngaged = false;
                m_napWakeSign = -m_napWakeSign;
                if (!m_rapidSwitch) {
                    m_popX = ClampF(m_popX - 0.24f * live, -0.45f, 0.90f);
                    m_popV = ClampF(m_popV + 4.8f * live, -35.0f, 35.0f);
                    m_omega = ClampF(m_omega + m_napWakeSign * 3.6f * live, -55.0f, 55.0f);
                }
            }
            const float bw = activity ? 12.0f : (breathTarget > m_breathAmp ? 3.2f : 4.2f);
            const float nw = activity ? 13.0f : (napTarget > m_napBlend ? 3.8f : 5.2f);
            SpringStep(m_breathAmp, m_breathAmpV, breathTarget, bw, activity ? 0.78f : 0.85f, dt);
            SpringStep(m_napBlend, m_napBlendV, napTarget, nw, activity ? 0.65f : 0.68f, dt);
            if (breathTarget == 0.0f && fabsf(m_breathAmp) < 0.004f && fabsf(m_breathAmpV) < 0.02f) {
                m_breathAmp = m_breathAmpV = 0.0f;
            }
            if (napTarget == 0.0f && fabsf(m_napBlend) < 0.004f && fabsf(m_napBlendV) < 0.02f) {
                m_napBlend = m_napBlendV = 0.0f;
            }
            if (napTarget == 1.0f && fabsf(m_napBlend - 1.0f) < 0.004f && fabsf(m_napBlendV) < 0.02f) {
                m_napBlend = 1.0f;
                m_napBlendV = 0.0f;
            }
            if (m_breathAmp > 0.0f) {
                m_breathPhase += dt * (2.0f * kPi / 3.4f);
                if (m_breathPhase > 2.0f * kPi) m_breathPhase -= 2.0f * kPi;
            } else {
                m_breathPhase = 0.0f;
            }
            const float bWave = BreathWave(m_breathPhase);
            funScale *= 1.0f + 0.042f * MaxF(m_breathAmp, 0.0f) * bWave - 0.035f * m_napBlend;
            funAngle += m_napBlend * kNapTilt + 0.03f * MaxF(m_breathAmp, 0.0f) * bWave;
            napAnimating = m_breathAmp > 0.0f || (m_napBlend != 0.0f && m_napBlend != 1.0f) ||
                           m_breathAmpV != 0.0f || m_napBlendV != 0.0f;
        } else if (m_breathAmp != 0.0f || m_napBlend != 0.0f || m_breathAmpV != 0.0f || m_napBlendV != 0.0f) {
            m_breathAmp = m_breathAmpV = m_napBlend = m_napBlendV = 0.0f;
            m_napEngaged = false;
            m_forceRaster = true;
        }

        // -- dizzy spin: fast circles wind the cursor up; stopping unwinds it with a jelly wobble --
        if (m_S.dizzySpin && live > 0.01f) {
            if (anyDownNow || firstSample) {
                // Dragging or drawing is never a circle gesture.
                m_circAcc = 0.0f;
                m_cRelValid = false;
                m_cInit = false;
                if (m_dizzyOn) m_lastCircleMs = 0;
            } else {
                if (!m_cInit) {
                    m_cCenter = pos;
                    m_cInit = true;
                    m_cRelValid = false;
                }
                m_cCenter = m_cCenter + (pos - m_cCenter) * (1.0f - expf(-dt / 0.30f));
                const Vec2 rel = pos - m_cCenter;
                float dth = 0.0f;
                if (Len(rel) > 18.0f && spdNow > 450.0f) {
                    if (m_cRelValid) {
                        const float cr = m_cRelPrev.x * rel.y - m_cRelPrev.y * rel.x;
                        const float dotv = Dot(m_cRelPrev, rel);
                        dth = atan2f(cr, dotv);
                        if (fabsf(dth) > 1.2f) dth = 0.0f;
                    }
                    m_cRelPrev = rel;
                    m_cRelValid = true;
                } else {
                    m_cRelValid = false;
                }
                m_circAcc = ClampF(m_circAcc * expf(-dt / 0.9f) + dth, -40.0f, 40.0f);
                if (fabsf(dth) > 4.0f * dt && (dth > 0.0f) == (m_circAcc > 0.0f)) m_lastCircleMs = nowMs;
                if (!m_dizzyOn && fabsf(m_circAcc) > 6.5f) {
                    m_dizzyOn = true;
                    m_dizzyDir = m_circAcc > 0.0f ? 1.0f : -1.0f;
                    m_lastCircleMs = nowMs;
                }
            }
            if (m_dizzyOn && (anyDownNow || nowMs - m_lastCircleMs > 260)) {
                m_dizzyOn = false;
                m_circAcc = 0.0f;
                m_cRelValid = false;
                if (fabsf(m_dizzyW) > 4.0f) {
                    if (!m_rapidSwitch) {
                        m_morphAxis = {1.0f, 0.0f};
                        m_morphV = ClampF(m_morphV - 3.0f * swSpd * live, -35.0f, 35.0f);
                    }
                    if (m_S.sparkleElsewhere) SpawnSparkles(pos, 12, 1.0f, true);
                }
            }

            const float wMax = 13.0f * live;
            if (m_dizzyOn) {
                m_dizzyW += (m_dizzyDir * wMax - m_dizzyW) * (1.0f - expf(-dt / 0.35f));
                m_dizzyA += m_dizzyW * dt;
            } else if (fabsf(m_dizzyW) > 6.0f) {
                m_dizzyW *= expf(-dt / 0.45f);
                m_dizzyA += m_dizzyW * dt;
            } else if (m_dizzyW != 0.0f || m_dizzyA != 0.0f) {
                // Spring back upright with a jelly wobble.
                const float kSpin = 90.0f;
                const float cSpin = 2.0f * 0.35f * sqrtf(kSpin);
                const int n = ClampI((int)ceilf(dt / 0.004f), 1, 25);
                const float h = dt / (float)n;
                for (int i = 0; i < n; ++i) {
                    m_dizzyW += (-kSpin * m_dizzyA - cSpin * m_dizzyW) * h;
                    m_dizzyA += m_dizzyW * h;
                }
                if (fabsf(m_dizzyA) < 0.002f && fabsf(m_dizzyW) < 0.05f) m_dizzyA = m_dizzyW = 0.0f;
            }
            while (m_dizzyA > kPi) m_dizzyA -= 2.0f * kPi;
            while (m_dizzyA < -kPi) m_dizzyA += 2.0f * kPi;
            m_dizzyPhase += dt * 11.0f;
            if (m_dizzyPhase > 2.0f * kPi) m_dizzyPhase -= 2.0f * kPi;
            const float dizzyAmt = Smooth01(fabsf(m_dizzyW) / 13.0f);
            // Keep the dizzy jelly pulse centered strictly on the hotspot (no tip translation).
            funScale *= 1.0f + 0.095f * dizzyAmt * sinf(m_dizzyPhase);
            funAngle += m_dizzyA;
            if (m_dizzyOn || m_dizzyW != 0.0f || m_dizzyA != 0.0f) funAnimating = true;
        } else if (m_dizzyOn || m_dizzyW != 0.0f || m_dizzyA != 0.0f) {
            m_dizzyOn = false;
            m_dizzyW = m_dizzyA = 0.0f;
            m_circAcc = 0.0f;
            m_forceRaster = true;
        }

        // -- heavy drag: weighty spring lean and stretch while carrying something, bouncy recoil on release --
        if (m_S.heavyDrag && live > 0.01f) {
            const bool dragKind = kind == CursorKind::Normal || kind == CursorKind::Hand || kind == CursorKind::SizeAll;
            const bool btn = m_pollBtnDown[0] || m_pollBtnDown[1];
            const float tgt = (btn && dragKind && !m_shakeOn) ? Smooth01((spdNow - 90.0f) / 700.0f) : 0.0f;
            SpringStep(m_dragBlend, m_dragBlendV, tgt, tgt > m_dragBlend ? 11.0f : 14.0f, 0.68f, dt);
            m_dragBlend = ClampF(m_dragBlend, 0.0f, 1.15f);
            if (tgt == 0.0f && m_dragBlend < 0.003f && fabsf(m_dragBlendV) < 0.02f) {
                m_dragBlend = m_dragBlendV = 0.0f;
            }
            if (m_dragBlend > 0.3f) {
                m_dragActive = true;
                if (spdNow > 200.0f) m_dragDir = m_velF * (1.0f / spdNow);
                m_dragPeak = MaxF(m_dragPeak, spdNow);
            }
            if (m_dragActive && !btn) {
                const float strength = ClampF(m_dragPeak / 2000.0f, 0.3f, 1.0f) * live;
                if (!m_rapidSwitch) {
                    m_morphAxis = m_dragDir;
                    m_morphV = ClampF(m_morphV - 3.8f * strength * swSpd, -35.0f, 35.0f);
                }
                m_clickV = ClampF(m_clickV + 2.8f * strength, -28.0f, 28.0f);
                m_dragActive = false;
                m_dragPeak = 0.0f;
            }
            const float leanTarget = ClampF(m_velF.x / 2500.0f, -1.0f, 1.0f) * 0.40f * m_dragBlend;
            SpringStep(m_dragLean, m_dragLeanV, leanTarget, 15.0f, 0.56f, dt);
            if (leanTarget == 0.0f && fabsf(m_dragLean) < 0.002f && fabsf(m_dragLeanV) < 0.02f) {
                m_dragLean = m_dragLeanV = 0.0f;
            }
            funAngle += m_dragLean;
            dragStretchE = 0.32f * m_dragBlend * Smooth01((spdNow - 90.0f) / 1200.0f) * live;
            dragTorqueMul = 1.0f + 1.25f * m_dragBlend;
            if (m_dragBlend != 0.0f || m_dragLean != 0.0f || m_dragBlendV != 0.0f || m_dragLeanV != 0.0f) funAnimating = true;
        } else if (m_dragBlend != 0.0f || m_dragLean != 0.0f || m_dragBlendV != 0.0f || m_dragLeanV != 0.0f) {
            m_dragBlend = m_dragBlendV = m_dragLean = m_dragLeanV = m_dragPeak = 0.0f;
            m_dragActive = false;
            m_forceRaster = true;
        }

        // -- hold to charge: press and hold without moving to wind up; release for a pop + hop + sparkles --
        if (m_S.holdToCharge && live > 0.01f) {
            const bool btn = m_pollBtnDown[0] || m_pollBtnDown[1];
            const bool chargeKind = kind == CursorKind::Normal || kind == CursorKind::Hand || kind == CursorKind::Cross || kind == CursorKind::No;
            if (btn && !m_chargePressed) {
                m_chargePressed = true;
                m_chargeCancelled = !chargeKind || m_shakeOn || m_dizzyOn;
                m_chargeAnchor = pos;
                m_chargeHeld = 0.0f;
            } else if (btn && m_chargePressed) {
                if (!m_chargeCancelled && (Len(pos - m_chargeAnchor) > 8.0f * m_dpiScale || m_shakeOn || m_dizzyOn || !chargeKind)) {
                    m_chargeCancelled = true;
                }
                if (!m_chargeCancelled) {
                    m_chargeHeld += dt;
                    const float target = (m_chargeHeld > 0.20f) ? (1.0f - expf(-(m_chargeHeld - 0.20f) / 0.55f)) : 0.0f;
                    SpringStep(m_charge, m_chargeV, target, 14.0f, 0.72f, dt);
                    m_charge = ClampF(m_charge, 0.0f, 1.0f);
                    if (m_charge > 0.001f) {
                        m_chargePhase += dt * 2.0f * kPi * (14.0f + 16.0f * m_charge);
                        if (m_chargePhase > 200.0f) m_chargePhase -= 200.0f * floorf(m_chargePhase / 200.0f);
                    }
                } else {
                    SpringStep(m_charge, m_chargeV, 0.0f, 14.0f, 0.78f, dt);
                    if (m_charge < 0.003f && fabsf(m_chargeV) < 0.03f) {
                        m_charge = m_chargeV = 0.0f;
                    }
                }
            } else if (!btn && m_chargePressed) {
                m_chargePressed = false;
                if (!m_chargeCancelled && m_charge > 0.06f && !m_rapidSwitch) {
                    const float lvl = m_charge;
                    // Seamless handoff from compressed charge size into hotspot-pinned elastic pop & morph!
                    m_popX = ClampF(m_popX - 0.25f * lvl, -0.45f, 0.90f);
                    m_popV = ClampF(m_popV + (6.5f + 15.0f * lvl) * swSpd * live, -38.0f, 38.0f);
                    m_morphAxis = d0;
                    m_morphX = ClampF(m_morphX - 0.15f * lvl, -0.50f, 1.10f);
                    m_morphV = ClampF(m_morphV + (3.8f + 7.8f * lvl) * swSpd * live, -38.0f, 38.0f);
                    m_omega = ClampF(m_omega + (Rand01() < 0.5f ? -1.0f : 1.0f) * (2.4f + 5.0f * lvl) * live, -55.0f, 55.0f);
                    SpawnSparkles(pos, 5 + (int)(lvl * 11.0f + 0.5f), 0.72f + 0.90f * lvl, true);
                }
                m_charge = m_chargeV = 0.0f;
                m_chargeHeld = 0.0f;
                m_chargeCancelled = false;
            }
            if (m_charge > 0.001f) {
                // Keep the tip pinned strictly to the hotspot: express tension via rotation & squash shiver.
                const float puff = Window(m_chargeHeld, 0.14f, 0.34f, 0.10f) * 0.045f;
                const float pulse = 0.018f * m_charge * sinf(m_chargePhase * 0.24f);
                const float tremor = Smooth01((m_charge - 0.10f) / 0.55f);
                const float shiv = (sinf(m_chargePhase) * 0.72f + cosf(m_chargePhase * 1.79f) * 0.28f) * tremor;
                funScale *= 1.0f + puff - 0.25f * m_charge + pulse + 0.022f * shiv;
                chargeSquash = 0.15f * m_charge + 0.025f * (sinf(m_chargePhase * 1.37f) * tremor);
                funAngle += (sinf(m_chargePhase * 0.83f) * 0.7f + cosf(m_chargePhase * 1.41f) * 0.3f) * 0.088f * tremor;
                funAnimating = true;
            }
        } else if (m_chargePressed || m_charge > 0.0f || m_chargeV != 0.0f || m_chargeHeld > 0.0f) {
            m_chargePressed = false;
            m_chargeCancelled = false;
            m_charge = m_chargeV = 0.0f;
            m_chargeHeld = 0.0f;
            m_forceRaster = true;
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
    const float dragGain = m_S.physicsStrength * liveFactor * kDragScale * torqueMult * dragTorqueMul;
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
    SpringStep(m_specStretch, m_specStretchV, specAxisStretchTarget, 17.0f, 0.56f, dt);
    m_specStretch = ClampF(m_specStretch, -0.25f, 0.75f);
    if (fabsf(m_specStretch) < 0.001f && fabsf(m_specStretchV) < 0.02f && specAxisStretchTarget == 0.0f) {
        m_specStretch = m_specStretchV = 0.0f;
    }

    if (m_shakeAmp > 0.0f) {
        m_shakePhase += dt * 50.0f;
        m_shakeAmp *= expf(-dt / 0.105f);
        funAngle += sinf(m_shakePhase) * 0.042f * m_shakeAmp;  // head-shake "nope!" strictly around the hotspot
        if (m_shakeAmp < 0.10f) m_shakeAmp = 0.0f;
    }

    // When switching rapidly (>5/sec), smoothly damp pop/morph instead of hard-zeroing velocities.
    if (m_rapidSwitch) {
        const float settle = expf(-dt / 0.025f);
        m_popX *= settle;
        m_popV *= settle;
        m_morphX *= settle;
        m_morphV *= settle;
        if (fabsf(m_popX) < 0.004f && fabsf(m_popV) < 0.05f) m_popX = m_popV = 0.0f;
        if (fabsf(m_morphX) < 0.004f && fabsf(m_morphV) < 0.05f) m_morphX = m_morphV = 0.0f;
    }

    // ---- fixed-step integration ----
    m_accum += MinF(dt, 0.05f);
    int steps = 0;
    const float bumpW0 = sqrtf(kBumpStiffness);
    const float popK = kPopStiffness * swSpd * swSpd;
    const float morphK = kMorphStiffness * swSpd * swSpd;
    const float popW0 = sqrtf(popK);
    const float morphW0 = sqrtf(morphK);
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
    if (!m_shakeOn && fabsf(m_shakeS) < 0.003f && fabsf(m_shakeV) < 0.05f) {
        m_shakeS = 0.0f;
        m_shakeV = 0.0f;
    }

    // ---- motion blur vector, curved arc & rotational sweep ----
    Vec2 blurVec = {0.0f, 0.0f};
    float blurDTheta = 0.0f;
    float blurCurvAng = 0.0f;
    bool blurActive = false;

    if (firstSample) {
        m_prevBlurAngValid = false;
        m_blurTurnRate = 0.0f;
    }

    if (m_S.motionBlur && m_S.motionBlurAmount > 0.001f) {
        const float blurGain = m_S.motionBlurAmount * live;
        if (blurGain > 0.001f) {
            const bool anticSnap = (m_apPhase == AP_RETURN && m_retSnap);
            const Vec2 visualVel = m_velF + m_bumpVel * 0.7f + (anticSnap ? Vec2{0.0f, 0.0f} : (m_aVel * 0.60f));
            const float vMag = Len(visualVel);
            const float turnLo = 240.0f * ClampF(m_dpiScale, 0.85f, 1.75f);
            if (vMag > turnLo) {
                const float velAng = atan2f(visualVel.y, visualVel.x);
                if (m_prevBlurAngValid) {
                    const float instRate = ClampF(WrapPi(velAng - m_prevBlurAng) / MaxF(dt, 1e-3f), -22.0f, 22.0f);
                    m_blurTurnRate += (instRate - m_blurTurnRate) * (1.0f - expf(-dt / 0.022f));
                } else {
                    m_blurTurnRate = 0.0f;
                    m_prevBlurAngValid = true;
                }
                m_prevBlurAng = velAng;
            } else {
                m_blurTurnRate *= expf(-dt / 0.025f);
                if (vMag < turnLo * 0.5f) m_prevBlurAngValid = false;
            }

            const float vThresh = 140.0f * ClampF(m_dpiScale, 0.85f, 1.75f);
            if (vMag > vThresh) {
                const float maxLinPx = ClampF(48.0f * blurGain * dpiBlurScale, 0.0f, 128.0f);
                const float rawLin = (vMag - vThresh) * 0.019f * blurGain;
                const float linLen = maxLinPx > 0.1f ? (maxLinPx * tanhf(rawLin / maxLinPx)) : 0.0f;
                if (linLen > 0.5f) {
                    blurVec = visualVel * (linLen / vMag);
                    const float effTau = linLen / MaxF(vMag, 1.0f);
                    const float curvFade = Smooth01((vMag - 260.0f * ClampF(m_dpiScale, 0.85f, 1.75f)) /
                                                    (480.0f * ClampF(m_dpiScale, 0.85f, 1.75f)));
                    blurCurvAng = ClampF(m_blurTurnRate * effTau * 1.10f, -0.95f, 0.95f) * curvFade;
                }
            }

            const float omegaVis = m_omega + m_dizzyW + (anticSnap ? 0.0f : (m_aRotV * 0.65f));
            const float absOmega = fabsf(omegaVis);
            if (absOmega > 2.5f) {
                const float effOmega = (omegaVis > 0.0f) ? (absOmega - 2.5f) : -(absOmega - 2.5f);
                const float maxAng = ClampF(0.55f * blurGain, 0.0f, 1.35f);
                const float rawAng = effOmega * 0.022f * blurGain;
                if (maxAng > 0.01f) {
                    blurDTheta = maxAng * tanhf(rawAng / maxAng);
                }
            }

            if (Len(blurVec) + fabsf(blurDTheta) * img->radius >= 0.75f) {
                blurActive = true;
            }
        } else {
            m_blurTurnRate = 0.0f;
            m_prevBlurAngValid = false;
        }
    } else {
        m_blurTurnRate = 0.0f;
        m_prevBlurAngValid = false;
    }

    // ---- deformation ----
    const float stretchE = m_S.squashStretch * 0.42f * Smooth01((speed - 220.0f) / 3200.0f) * live + dragStretchE;
    const Vec2 u = speed > 1e-3f ? Vec2{m_velF.x / speed, m_velF.y / speed} : Vec2{1.0f, 0.0f};
    const float sa = ClampF(1.0f + stretchE, 0.45f, 1.85f);
    const float sp = 1.0f / sqrtf(sa);
    const float cc = ClampF(m_clickX, -0.45f, 0.55f);
    const float wx = ClampF(m_wallX, -0.35f, 0.48f);
    const float pressScale = 1.0f - 0.07f * m_press * pressGain;
    const float uScale = ClampF(specUniformScale + m_popX, 0.50f, 1.95f) * pressScale * (1.0f + m_shakeS) * funScale;
    const float morphAlong = ClampF(1.0f + m_morphX, 0.50f, 2.15f);
    const float morphPerp = 1.0f / powf(morphAlong, 0.58f);
    const float specAlong = ClampF(1.0f + m_specStretch, 0.75f, 1.65f);
    const float specPerp = 1.0f / sqrtf(specAlong);

    // Only screen-edge rebound (m_bumpPos) and idle antics (aFrac) may offset the hotspot.
    Vec2 visualOffset = {m_bumpPos.x + aFrac.x, m_bumpPos.y + aFrac.y};

    // ---- floating shadow physics (buoyant 2nd-order springs + nonlinear eased curves) ----
    bool shSettling = false;
    if (m_S.floatingShadow != m_shWasOn) {
        m_shWasOn = m_S.floatingShadow;
        m_forceRaster = true;
    }
    if (m_S.floatingShadow) {
        float liftT = Smooth01((speed - 90.0f) / 1800.0f);
        const float anticSpd = Len(m_aVel);
        if (anticSpd > 1.0f) {
            liftT = MaxF(liftT, Smooth01((anticSpd - 45.0f * m_dpiScale) / (450.0f * m_dpiScale)));
        }
        if (m_popX > 0.04f) {
            liftT = MaxF(liftT, Smooth01((m_popX - 0.04f) / 0.42f) * 0.65f);
        }
        const float shW = liftT > m_shLift ? 12.0f : 8.2f;
        const float shZ = liftT > m_shLift ? 0.62f : 0.72f;
        SpringStep(m_shLift, m_shLiftV, liftT, shW, shZ, dt);
        m_shLift = ClampF(m_shLift, -0.25f, 1.35f);
        if (liftT == 0.0f && fabsf(m_shLift) < 0.004f && fabsf(m_shLiftV) < 0.02f) {
            m_shLift = m_shLiftV = 0.0f;
        }

        const Vec2 lagT = (speed > 60.0f)
                              ? (m_velF * (-1.0f / speed)) * (4.8f * m_dpiScale * Smooth01((speed - 60.0f) / 1600.0f))
                              : Vec2{0.0f, 0.0f};
        SpringStep2(m_shLag, m_shLagV, lagT, 11.5f, 0.62f, dt);
        if (lagT.x == 0.0f && lagT.y == 0.0f && Len(m_shLag) < 0.08f && Len(m_shLagV) < 0.8f) {
            m_shLag = m_shLagV = {0.0f, 0.0f};
        }

        const float pressAmt = ClampF(MaxF(m_press, m_charge * 1.15f), -0.35f, 1.15f);
        const float h = ClampF(m_shLift - 0.55f * pressAmt, -0.60f, 1.30f);
        float offX, offY, sig, alp;
        if (h >= 0.0f) {
            const float eh = Smooth01(MinF(h, 1.0f)) + MaxF(0.0f, h - 1.0f) * 0.65f;
            offX = LerpF(2.5f, 8.8f, eh);
            offY = LerpF(4.0f, 13.5f, eh);
            sig = LerpF(2.4f, 6.4f, eh);
            alp = LerpF(0.34f, 0.20f, Smooth01(MinF(h, 1.0f)));
        } else {
            const float p = Smooth01(ClampF(-h / 0.55f, 0.0f, 1.0f));
            offX = LerpF(2.5f, 0.85f, p);
            offY = LerpF(4.0f, 1.35f, p);
            sig = LerpF(2.4f, 0.92f, p);
            alp = LerpF(0.34f, 0.48f, p);
        }
        const float maxShOff = 28.0f * m_dpiScale;
        m_shOff.x = ClampF(offX * m_dpiScale + m_shLag.x, -maxShOff, maxShOff);
        m_shOff.y = ClampF(offY * m_dpiScale + m_shLag.y, -maxShOff, maxShOff);
        m_shSigma = ClampF(sig * m_dpiScale, 0.6f, 20.0f);
        m_shAlpha = alp;
        shSettling = m_shLift != 0.0f || m_shLiftV != 0.0f || m_shLag.x != 0.0f || m_shLag.y != 0.0f ||
                     m_shLagV.x != 0.0f || m_shLagV.y != 0.0f;
    } else if (m_shLift != 0.0f || m_shLag.x != 0.0f || m_shLag.y != 0.0f ||
               m_shLiftV != 0.0f || m_shLagV.x != 0.0f || m_shLagV.y != 0.0f) {
        m_shLift = m_shLiftV = 0.0f;
        m_shLag = m_shLagV = {0.0f, 0.0f};
    }

    // ---- appear fade-in (layered-window constant alpha, creamy quintic curve) ----
    BYTE alpha = 255;
    if (m_appearing) {
        const float p = (float)(nowMs - m_appearStartMs) / (float)kAppearMs;
        if (p >= 1.0f) {
            m_appearing = false;
        } else {
            alpha = (BYTE)ClampI((int)(255.0f * (0.15f + 0.85f * Smooth01(p)) + 0.5f), 0, 255);
        }
    }

    const bool waitPulseActive = (special && m_S.busyCursorSpin && kind == CursorKind::Wait && live > 0.01f);
    const bool blurNeedsUpdate = blurActive || m_wasBlurred;
    const bool sparkNeedsUpdate = sparkAlive || m_hadSparkles;
    m_hadSparkles = sparkAlive;
    const bool movingOther = m_theta != 0.0f || m_omega != 0.0f || m_clickX != 0.0f || m_clickV != 0.0f ||
                        m_wallX != 0.0f || m_wallV != 0.0f || stretchE > 0.0005f ||
                        m_bumpPos.x != 0.0f || m_bumpPos.y != 0.0f || m_bumpVel.x != 0.0f ||
                        m_bumpVel.y != 0.0f || m_popX != 0.0f || m_popV != 0.0f ||
                        m_morphX != 0.0f || m_morphV != 0.0f ||
                        m_specStretch != 0.0f || m_specStretchV != 0.0f ||
                        (m_holdBlend != 0.0f && m_holdBlend != 1.0f) || m_holdBlendV != 0.0f ||
                        m_shakeAmp != 0.0f ||
                        fabsf(specUniformScale - 1.0f) > 0.001f || waitPulseActive || blurNeedsUpdate ||
                        (m_press != 0.0f && m_press != 1.0f) || m_pressV != 0.0f ||
                        m_shakeOn || m_shakeS != 0.0f || m_shakeV != 0.0f || fadeActive || m_appearing ||
                        funAnimating || sparkNeedsUpdate || shSettling;
    const bool moving = movingOther || napAnimating;

    // ---- canvas size (extra room for rebound bumps, stretched cursors, switch pops, motion blur, shadow and the
    //      shake-to-find swell; the big envelope is used only while shaking so normal frames stay cheap) ----
    const int shadowPad = m_S.floatingShadow
                              ? MaxI((int)ceilf(MaxF(fabsf(m_shOff.x), fabsf(m_shOff.y)) + m_shSigma * 2.5f + 4.0f),
                                     (int)ceilf(20.0f * m_dpiScale))
                              : 0;
    const bool bigEnv = m_shakeOn || fabsf(m_shakeS) > 0.01f || fabsf(m_shakeV) > 0.1f;
    const float envMul = bigEnv ? MaxF(2.2f, shakeMaxFit * 1.25f + 0.3f) : 2.2f;
    int half = ((int)ceilf(imgRadius * envMul) + (int)ceilf(38.0f * m_dpiScale) + blurPad + switchPad + shadowPad + 15) / 16 * 16;
    {
        // room for a creature and for particles that have drifted away from the cursor (held a while, so the canvas
        // is not re-created every frame)
        float reach = 0.0f;
        if (m_crOn) reach = Len(m_crW - Vec2{(float)vix, (float)viy}) + 30.0f;
        for (int k = 0; k < kMaxSparkles; ++k) {
            if (m_spark[k].life > 0.0f) reach = fmaxf(reach, Len(Vec2{m_spark[k].x - (float)vix, m_spark[k].y - (float)viy}) + 12.0f);
        }
        const int extra = (int)ceilf(reach / 16.0f) * 16;
        if (extra >= m_extraHalf) {
            m_extraHalf = extra;
            m_extraStamp = nowMs;
        } else if (nowMs - m_extraStamp > 2000) {
            m_extraHalf = extra;
        }
        half = ClampI(MaxI(half, m_extraHalf), 112, 512);  // (the biggest pointer sizes need the room)
    }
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
        const float c = cosf(m_theta + funAngle), s = sinf(m_theta + funAngle);
        const Mat2 R = {c, -s, s, c};
        const Mat2 S_pop = {uScale, 0.0f, 0.0f, uScale};
        const Mat2 S_morph = AxisScale(m_morphAxis, morphAlong, morphPerp);
        const Mat2 S_spec = AxisScale(specAxis, specAlong, specPerp);
        const Mat2 C = AxisScale(d0, 1.0f - cc, 1.0f + 0.45f * cc);
        const Mat2 Wv = AxisScale(u, sa, sp);
        const Mat2 Ww = AxisScale(m_wallN, 1.0f - wx, 1.0f + 0.5f * wx);
        const Mat2 S_ant = Mul(AxisScale({0.0f, 1.0f}, 1.0f + m_aStr, 1.0f / sqrtf(1.0f + m_aStr)),
                               AxisScale(m_aDir, 1.0f + m_aMotionStr, 1.0f / sqrtf(1.0f + m_aMotionStr)));
        const Mat2 S_chg = AxisScale(d0, 1.0f - chargeSquash, 1.0f + 0.55f * chargeSquash);
        const Mat2 A = Mul(Ww, Mul(S_ant, Mul(Wv, Mul(R, Mul(C, Mul(S_spec, Mul(S_morph, Mul(S_pop, S_chg))))))));
        m_tailDir = d0;
        m_tailLen = MaxF(len0 * 1.8f, 16.0f);

        size_t visiblePx = Rasterize(*img, img->frames[frameIdx], A, visualOffset,
                                     blurVec, blurDTheta, blurCurvAng, blurActive);
        if (fadeActive && m_fadeImg && visiblePx >= 2) {
            const float tailKeep = m_tailAmp;  // the old picture fades out without the wag
            m_tailAmp = 0.0f;
            BlendFade(*m_fadeImg, m_fadeImg->frames[m_fadeFrame], A, visualOffset, fadeT);
            m_tailAmp = tailKeep;
        }
        if (visiblePx < 2) {
            ResetDynamics();
            blurActive = false;
            visiblePx = Rasterize(*img, img->frames[frameIdx], {1.0f, 0.0f, 0.0f, 1.0f}, Vec2(),
                                  Vec2(), 0.0f, 0.0f, false);
        }
        if (m_S.floatingShadow && visiblePx >= 2) ApplyFloatingShadow();
        bool emittedTrail = false;
        if (m_fxTail && visiblePx >= 2) {
            // Forward-transform the cursor's actual tail end through the exact current-frame matrix & tail wag.
            Vec2 tailSrc = {img->tailx, img->taily};
            const bool tailOn = fabsf(m_tailAmp) > 0.02f && m_tailLen >= 1.0f;
            if (tailOn) {
                const float along = tailSrc.x * m_tailDir.x + tailSrc.y * m_tailDir.y;
                const float g = (along - 0.25f * m_tailLen) / (0.75f * m_tailLen);
                if (g > 0.0f) {
                    const float gg = fminf(g, 1.4f);
                    const float perp = -tailSrc.x * m_tailDir.y + tailSrc.y * m_tailDir.x;
                    const float p2 = perp + m_tailAmp * gg * gg * sinf(m_tailPhase - 1.7f * gg);
                    tailSrc.x = along * m_tailDir.x - p2 * m_tailDir.y;
                    tailSrc.y = along * m_tailDir.y + p2 * m_tailDir.x;
                }
            }
            Mat2 Ause = A;
            if (!IsFiniteMat2(Ause)) Ause = {1.0f, 0.0f, 0.0f, 1.0f};
            const float detA = Ause.a * Ause.d - Ause.b * Ause.c;
            if (!std::isfinite(detA) || fabsf(detA) < 1e-3f) Ause = {1.0f, 0.0f, 0.0f, 1.0f};
            const Vec2 tailOff = {Ause.a * tailSrc.x + Ause.b * tailSrc.y, Ause.c * tailSrc.x + Ause.d * tailSrc.y};
            const float maxOff = ClampF(48.0f * m_dpiScale, 48.0f, 160.0f);
            const Vec2 effOffset = {ClampF(visualOffset.x, -maxOff, maxOff), ClampF(visualOffset.y, -maxOff, maxOff)};
            const Vec2 tailWorld = {(float)vix + effOffset.x + tailOff.x, (float)viy + effOffset.y + tailOff.y};
            Vec2 tailDirScr = tailOff;
            float tdLen = Len(tailDirScr);
            if (tdLen > 1.0f) {
                tailDirScr = tailDirScr * (1.0f / tdLen);
            } else {
                tailDirScr = {Ause.a * d0.x + Ause.b * d0.y, Ause.c * d0.x + Ause.d * d0.y};
                tdLen = Len(tailDirScr);
                tailDirScr = (tdLen > 1e-3f) ? (tailDirScr * (1.0f / tdLen)) : Vec2{0.0f, 1.0f};
            }
            const Vec2 tailPerp = {-tailDirScr.y, tailDirScr.x};
            if (m_fxTail & 1) {  // rocket countdown sputter
                EmitParticle(tailWorld + tailPerp * ((Rand01() - 0.5f) * 3.0f * m_dpiScale),
                             tailDirScr * (45.0f + Rand01() * 30.0f) + tailPerp * ((Rand01() - 0.5f) * 26.0f), 0,
                             1.9f + Rand01() * 1.3f, 0.38f + Rand01() * 0.16f, 255, 224, 180, 0.0f, -20.0f, 2.6f, 8.0f,
                             true);
            }
            if (m_fxTail & 2) {  // rocket flight exhaust flame
                const bool hot = Rand01() < 0.55f;
                EmitParticle(tailWorld + tailPerp * ((Rand01() - 0.5f) * 2.5f * m_dpiScale),
                             tailDirScr * (65.0f + Rand01() * 55.0f) + tailPerp * ((Rand01() - 0.5f) * 24.0f), 0,
                             2.0f + Rand01() * 1.5f, 0.26f + Rand01() * 0.12f, 255, hot ? 186 : 120, hot ? 64 : 60,
                             0.0f, -15.0f, 2.8f, 0.0f, true);
            }
            if (m_fxTail & 4) {  // chase pounce dust burst
                for (int i = 0; i < 4; ++i) {
                    EmitParticle(tailWorld + tailPerp * ((Rand01() - 0.5f) * 5.0f * m_dpiScale),
                                 tailDirScr * (35.0f + Rand01() * 50.0f) + tailPerp * ((Rand01() - 0.5f) * 60.0f), 0,
                                 2.2f + Rand01() * 1.5f, 0.40f + Rand01() * 0.20f, 200, 206, 220, 0.0f, 18.0f, 3.0f,
                                 0.0f, true);
                }
            }
            if (m_fxTail & 8) {  // chase speed streaks
                EmitParticle(tailWorld + tailDirScr * (2.0f * m_dpiScale) +
                                 tailPerp * ((Rand01() - 0.5f) * 4.0f * m_dpiScale),
                             tailDirScr * (42.0f + Rand01() * 28.0f), 2, 3.2f, 0.20f + Rand01() * 0.08f, 120, 170, 255,
                             0.0f, 0.0f, 1.5f, 0.0f, true);
            }
            emittedTrail = true;
            m_hadSparkles = true;
        }
        m_fxTail = 0;
        DrawCreature(vix, viy);
        if (sparkAlive || emittedTrail) DrawSparkles(vix, viy);
        m_wasBlurred = blurActive;
        m_lastVisiblePx = visiblePx;
        m_forceRaster = false;
    }
    m_fxTail = 0;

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
        if (!PresentOverlay(vix, viy, alpha)) {
            const DWORD err = GetLastError();
            Wh_Log(L"UpdateLayeredWindow failed, error %lu", err);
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
    m_idleHint = m_S.idleSaver && m_visible && !movingOther && !posChanged && !frameChanged && !pending &&
                 !m_appearing && !fadeActive && alpha == 255 &&
                 !m_occluded && m_graceStartMs == 0 && m_cooldownUntilMs == 0 &&
                 img->frames.size() <= 1 && nowMs - m_lastMoveMs >= kIdleAfterMs;
    // Only the breathing / nap settle is running: a slow tick is plenty.
    if (napAnimating) {
        m_idleTimeoutMs = kNapTickMs;
    } else if (m_idleHint && nowMs - m_lastMoveMs > kIdleLongAfterMs) {
        m_idleTimeoutMs = kIdleLongWaitMs;
    }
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
        if (!std::isfinite(dt) || dt < 1e-4f) dt = 1e-4f;

        const ULONGLONG ms = GetTickCount64();
        SyncSettings();
        Periodic(ms);
        Frame(dt, ms);
        if (m_idleHint) {
            WaitForWork(m_idleTimeoutMs, true);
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

    RestoreCursors();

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

// Reads the mouse through Raw Input only (no system-wide hook): clicks and scrolling feed the physics, and every
// movement wakes the render loop from its idle sleep. Button polling in the render loop covers anything Raw Input
// does not deliver.
static DWORD WINAPI InputThreadProc(LPVOID) {
    SetCurrentThreadPerMonitorDpiAware();
    const HINSTANCE inst = (HINSTANCE)&__ImageBase;
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = InputWndProc;
    wc.hInstance = inst;
    wc.lpszClassName = INPUT_CLASS;
    const ATOM atom = RegisterClassExW(&wc);
    HWND inHwnd = atom ? CreateWindowExW(0, INPUT_CLASS, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, inst, nullptr) : nullptr;

    // Message-only windows get no WM_POWERBROADCAST broadcasts; ask for suspend/resume explicitly.
    HPOWERNOTIFY powerNotify = inHwnd ? RegisterSuspendResumeNotification(inHwnd, DEVICE_NOTIFY_WINDOW_HANDLE) : nullptr;
    const bool wtsOk = inHwnd && WTSRegisterSessionNotification(inHwnd, NOTIFY_FOR_THIS_SESSION);
    const bool rawOk = inHwnd && RegisterRawMouseInput(inHwnd);
    if (!rawOk) {
        Wh_Log(L"Raw Input registration failed (%lu): clicks are read by polling only and scrolling is not noticed.",
               GetLastError());
    }

    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // creates this thread's message queue
    if (g_inputReady) SetEvent(g_inputReady);
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (rawOk) UnregisterRawMouseInput();
    if (powerNotify) UnregisterSuspendResumeNotification(powerNotify);
    if (wtsOk) WTSUnRegisterSessionNotification(inHwnd);
    if (inHwnd) DestroyWindow(inHwnd);
    if (atom) UnregisterClassW(INPUT_CLASS, inst);
    return 0;
}

// If this process dies with an unhandled exception while the native pointer is hidden, show it again.
// (A kill from Task Manager cannot be caught; the next start of the mod restores the pointer instead.)
static LPTOP_LEVEL_EXCEPTION_FILTER g_prevFilter = nullptr;

static LONG WINAPI CrashFilter(EXCEPTION_POINTERS* e) {
    if (auto show = g_magShowFn.load()) show(TRUE);
    if (g_blankActive.load()) ReloadCursors();  // the stored flag stays set, so the next start checks again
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
    SetCurrentThreadPerMonitorDpiAware();
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);

    g_inputReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_inputThread = CreateThread(nullptr, 0, InputThreadProc, nullptr, 0, &g_inputThreadId);
    if (g_inputThread && g_inputReady) WaitForSingleObject(g_inputReady, 3000);

    {
        Engine* engine = new Engine();
        EngineGuard guard = {engine};
        if (engine->Init()) {
            Wh_Log(L"Animated Dynamic Cursor running.");
            engine->Run();
        } else {
            Wh_Log(L"Animated Dynamic Cursor failed to initialise.");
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
    EnablePerMonitorDpiAwareness();
    Wh_Log(L"Init");
    g_osBuild = OsBuildNumber();
    BuildHiddenKey();
    if (Wh_GetIntValue(g_hiddenKey, 0)) {  // an earlier run was ended while the real pointers were swapped
        Wh_Log(L"Restoring the system pointers after an earlier run");
        ReloadCursors();
        Wh_SetIntValue(g_hiddenKey, 0);
    }
    g_prevFilter = SetUnhandledExceptionFilter(CrashFilter);
    InitializeCriticalSection(&g_settingsCs);
    g_settingsCsReady = true;
    {
        Settings s;
        LoadSettings(s);
        g_shared = s;
    }
    Wh_Log(L"Windows build %lu; the real pointer is hidden with %ls", g_osBuild,
           g_shared.pointerHiding == 2 ? L"the Magnification API and swapped system pointers"
           : g_shared.pointerHiding == 1 ? L"the Magnification API only"
           : g_osBuild >= kMagnificationBrokenBuild ? L"the Magnification API and swapped system pointers (this build needs it)"
                                                    : L"the Magnification API");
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
    if (g_blankActive.load()) {  // never leave the user with invisible pointers
        ReloadCursors();
        g_blankActive.store(false);
        Wh_SetIntValue(g_hiddenKey, 0);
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
            if (Wh_GetIntValue(g_hiddenKey, 0)) {  // it was ended while the real pointers were swapped: put them back now
                Wh_Log(L"The mod's process ended while hiding the pointers: restoring them");
                ReloadCursors();
                Wh_SetIntValue(g_hiddenKey, 0);
            }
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
        BuildHiddenKey();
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
